/* Pixel operations: raster-op blits, fills, lines and shapes, on bitmaps
 * of palette indices (as on a 256-colour display) or monochrome 0/1. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "gdi.h"
#include "seethrough.h"

#define PATAND_CODE 0xa0        /* dest AND pattern: the fireball trail's fade */

/* The ternary raster operation (the high word's low byte of a ROP code)
 * applied bit by bit to pattern, source and destination pixel values. */

static uint8_t rop3(unsigned code, uint8_t p, uint8_t s, uint8_t d)
{
    uint8_t r = 0;
    int i;

    switch (code) {
    case 0x00: return 0;
    case 0xcc: return s;
    case 0xf0: return p;
    case 0x88: return s & d;
    case 0xee: return s | d;
    case 0x66: return s ^ d;
    case 0xff: return 0xff;
    default: break;
    }
    for (i = 0; i < 8; i++)
        if (code >> i & 1)
            r |= (uint8_t)((i & 4 ? p : ~p) & (i & 2 ? s : ~s) & (i & 1 ? d : ~d));
    return r;
}

/* The brush's pixel at each place of its 8x8 pattern, (x & 7) + 8 * (y & 7). */
static void brush_pixels(const Dc *d, const Brush *b, uint8_t out[64])
{
    uint8_t on, off;
    int i;

    if (!b || b->null) {
        memset(out, 0, 64);
        return;
    }
    if (!b->has_pattern || (b->dithered && dc_bmp(d)->mono)) {
        memset(out, gdi_pixel_of(d, b->color), 64);
        return;
    }
    if (!b->pattern_mono) {
        memcpy(out, b->pattern, 64);
        return;
    }
    on = gdi_pixel_of(d, d->bk);
    off = gdi_pixel_of(d, d->text);
    for (i = 0; i < 64; i++)
        out[i] = b->pattern[i] ? on : off;
}

/* Source pixel values converted to the destination's format, or NULL when
 * both are the same: monochrome 1 is the background colour and 0 the text
 * colour; a colour is 1 in monochrome if it is the source's background. */
static const uint8_t *conversion(const Dc *d, const Bmp *db, const Dc *s, const Bmp *sb, uint8_t map[256])
{
    uint8_t bk, text;
    int v;

    if (sb->mono == db->mono)
        return NULL;
    if (sb->mono) {
        bk = gdi_pixel_of(d, d->bk);
        text = gdi_pixel_of(d, d->text);
        for (v = 0; v < 256; v++)
            map[v] = v ? bk : text;
    } else {
        bk = gdi_pixel_of(s, s->bk);
        for (v = 0; v < 256; v++)
            map[v] = v == bk;
    }
    return map;
}

/* Shrinking merges the source pixels that fall on one destination pixel
 * as the stretch mode says: BLACKONWHITE ANDs them, WHITEONBLACK ORs them
 * and COLORONCOLOR keeps the first. */
static uint8_t merge(int mode, uint8_t a, uint8_t b)
{
    switch (mode) {
    case BLACKONWHITE: return (uint8_t)(a & b);
    case WHITEONBLACK: return (uint8_t)(a | b);
    default: return a;
    }
}

/* The source span [*a, *b) for destination step k of n over m source
 * pixels; one pixel unless shrinking with a merging mode. */
static void span(int k, int n, int m, int merging, int *a, int *b)
{
    *a = (int)((long)k * m / n);
    *b = merging ? (int)((long)(k + 1) * m / n) : *a + 1;
    if (*b <= *a)
        *b = *a + 1;
}

/* One run of n pixels of an unscaled blit: rop3 on whole rows for the
 * codes the game and the windows use most.  pat is the brush's row, k the
 * run's place in it; src is NULL without a source. */
static void blit_run(unsigned code, uint8_t *dst, const uint8_t *src, const uint8_t *pat, int k, int n, uint8_t mask)
{
    int i;

    if (code == 0xf0 && !memcmp(pat, pat + 1, 7)) {
        memset(dst, pat[0] & mask, (size_t)n);
    } else if (src && code == 0xcc && mask == 0xff) {
        memcpy(dst, src, (size_t)n);
    } else if (src && code == 0x88) {
        for (i = 0; i < n; i++)
            dst[i] = dst[i] & src[i] & mask;
    } else if (src && code == 0xee) {
        for (i = 0; i < n; i++)
            dst[i] = (dst[i] | src[i]) & mask;
    } else {
        for (i = 0; i < n; i++)
            dst[i] = rop3(code, pat[(k + i) & 7], src ? src[i] : 0, dst[i]) & mask;
    }
}

void draw_blit(Dc *d, int x, int y, int w, int h, Dc *s, int sx, int sy, int sw, int sh, DWORD rop)
{
    Bmp *db = dc_target(d), *sb = s ? dc_bmp(s) : NULL;
    const Brush *br = handle_get(d->brush, H_BRUSH);
    unsigned code = rop >> 16 & 0xff;
    int aw = abs(w), ah = abs(h), asw = abs(sw), ash = abs(sh);
    int x0 = w < 0 ? x + w + 1 : x, y0 = h < 0 ? y + h + 1 : y;
    int sx0 = sw < 0 ? sx + sw + 1 : sx, sy0 = sh < 0 ? sy + sh + 1 : sy;
    int mx = (w < 0) != (sw < 0), my = (h < 0) != (sh < 0);
    const uint8_t *spx = sb ? sb->px : NULL;
    uint8_t *copy = NULL;
    uint8_t pattern[64], map[256];
    const uint8_t *conv;
    int merging = d->stretch_mode == BLACKONWHITE || d->stretch_mode == WHITEONBLACK;
    int seen, runs;
    int i, j;
    uint8_t mask;

    if (!db || !aw || !ah || (s && (!sb || !asw || !ash)))
        return;
    /* Within one bitmap the source is read as it was before the blit,
     * however the rectangles overlap, as Windows does. */
    if (sb == db) {
        size_t n = (size_t)db->w * db->h;
        if (!(copy = malloc(n)))
            return;
        memcpy(copy, db->px, n);
        spx = copy;
    }
    mask = db->mono ? 1 : 0xff;
    seen = seethrough_on(db->px);
    brush_pixels(d, br, pattern);
    conv = sb ? conversion(d, db, s, sb, map) : NULL;
    /* Whole rows, when nothing is converted, scaled, mirrored, read from
     * outside the source or kept by see-through. */
    runs = !seen && (!sb || (!conv && aw == asw && ah == ash && !mx && !my && sx0 >= 0 && sy0 >= 0
                             && sx0 + aw <= sb->w && sy0 + ah <= sb->h));
    for (j = 0; j < ah; j++) {
        int ty = y0 + j, ya = 0, yb = 0;
        const uint8_t *prow = pattern + 8 * ((ty - d->oy) & 7);
        uint8_t *row;
        if (ty < d->clip.top || ty >= d->clip.bottom)
            continue;
        row = db->px + (size_t)ty * db->w;
        if (runs) {
            const uint8_t *from = sb ? spx + (size_t)(sy0 + j) * sb->w + sx0 : NULL;
            int tx = x0, n;
            for (; (n = gdi_drawable_run(d, &tx, x0 + aw, ty)) > 0; tx += n)
                blit_run(code, row + tx, from ? from + (tx - x0) : NULL, prow, (tx - d->ox) & 7, n, mask);
            continue;
        }
        if (sb)
            span(j, ah, ash, merging && ash > ah, &ya, &yb);
        for (i = 0; i < aw; i++) {
            int tx = x0 + i;
            uint8_t sv = 0, pv, v;
            if (!gdi_drawable(d, tx, ty))
                continue;
            if (sb) {
                int xa, xb, u, v, first = 1;
                span(i, aw, asw, merging && asw > aw, &xa, &xb);
                for (v = ya; v < yb; v++)
                    for (u = xa; u < xb; u++) {
                        int sxx = sx0 + (mx ? asw - 1 - u : u), syy = sy0 + (my ? ash - 1 - v : v);
                        uint8_t q;
                        if (sxx < 0 || sxx >= sb->w || syy < 0 || syy >= sb->h)
                            continue;
                        q = spx[(size_t)syy * sb->w + sxx];
                        q = conv ? conv[q] : q;
                        sv = first ? q : merge(d->stretch_mode, sv, q);
                        first = 0;
                    }
            }
            pv = prow[(tx - d->ox) & 7];
            v = rop3(code, pv, sv, row[tx]) & mask;
            if (seen && seethrough_keeps((size_t)ty * db->w + tx, row[tx], v, code == PATAND_CODE, sb != NULL))
                continue;
            row[tx] = v;
        }
    }
    free(copy);
}

void draw_fill(Dc *d, const RECT *r, HBRUSH brush, DWORD rop)
{
    HBRUSH old = d->brush;

    d->brush = brush;
    draw_blit(d, r->left - d->org.x + d->ox, r->top - d->org.y + d->oy,
              r->right - r->left, r->bottom - r->top, NULL, 0, 0, 0, 0, rop);
    d->brush = old;
}

BOOL BitBlt(HDC hd, int16_t x, int16_t y, int16_t w, int16_t h, HDC hs, int16_t sx, int16_t sy, DWORD rop)
{
    Dc *d = dc_get(hd), *s = dc_get(hs);
    unsigned code = rop >> 16 & 0xff;
    int uses_src = (code >> 2 & 0x33) != (code & 0x33);

    if (!d || (uses_src && !s))
        return 0;
    draw_blit(d, DX(d, x), DY(d, y), w, h, uses_src ? s : NULL,
              s ? DX(s, sx) : 0, s ? DY(s, sy) : 0, w, h, rop);
    return 1;
}

BOOL StretchBlt(HDC hd, int16_t x, int16_t y, int16_t w, int16_t h, HDC hs, int16_t sx, int16_t sy,
                int16_t sw, int16_t sh, DWORD rop)
{
    Dc *d = dc_get(hd), *s = dc_get(hs);

    if (!d || !s)
        return 0;
    draw_blit(d, DX(d, x), DY(d, y), w, h, s, DX(s, sx), DY(s, sy), sw, sh, rop);
    return 1;
}

BOOL PatBlt(HDC hd, int16_t x, int16_t y, int16_t w, int16_t h, DWORD rop)
{
    Dc *d = dc_get(hd);

    if (!d)
        return 0;
    draw_blit(d, DX(d, x), DY(d, y), w, h, NULL, 0, 0, 0, 0, rop);
    return 1;
}

int16_t FillRect(HDC hd, const RECT *r, HBRUSH brush)
{
    Dc *d = dc_get(hd);

    if (!d)
        return 0;
    draw_fill(d, r, brush, PATCOPY);
    return 1;
}

int16_t FrameRect(HDC hd, const RECT *r, HBRUSH brush)
{
    Dc *d = dc_get(hd);
    RECT e;

    if (!d)
        return 0;
    SetRect(&e, r->left, r->top, r->right, r->top + 1);
    draw_fill(d, &e, brush, PATCOPY);
    SetRect(&e, r->left, r->bottom - 1, r->right, r->bottom);
    draw_fill(d, &e, brush, PATCOPY);
    SetRect(&e, r->left, r->top, r->left + 1, r->bottom);
    draw_fill(d, &e, brush, PATCOPY);
    SetRect(&e, r->right - 1, r->top, r->right, r->bottom);
    draw_fill(d, &e, brush, PATCOPY);
    return 1;
}

/* Inverts every other pixel of the logical rectangle, those whose
 * coordinates add up to an even number [uncertain: the phase of
 * Windows 3.1's gray pattern]. */
static void invert_dots(Dc *d, int l, int t, int r, int b)
{
    Bmp *bm = dc_target(d);
    int x, y;

    for (y = t; bm && y < b; y++)
        for (x = l; x < r; x++)
            if (!((x + y) & 1) && gdi_drawable(d, DX(d, x), DY(d, y)))
                bm->px[(size_t)DY(d, y) * bm->w + DX(d, x)] ^= bm->mono ? 1 : 0xff;
}

/* The focus rectangle: a dotted frame, inverted. */
void DrawFocusRect(HDC hd, const RECT *r)
{
    Dc *d = dc_get(hd);

    if (!d)
        return;
    invert_dots(d, r->left, r->top, r->right, r->top + 1);
    invert_dots(d, r->left, r->bottom - 1, r->right, r->bottom);
    invert_dots(d, r->left, r->top + 1, r->left + 1, r->bottom - 1);
    invert_dots(d, r->right - 1, r->top + 1, r->right, r->bottom - 1);
}

static void put(Dc *d, int x, int y, uint8_t v)
{
    Bmp *b = dc_target(d);

    x = DX(d, x);
    y = DY(d, y);
    if (b && gdi_drawable(d, x, y))
        b->px[(size_t)y * b->w + x] = v;
}

COLORREF SetPixel(HDC hd, int16_t x, int16_t y, COLORREF c)
{
    Dc *d = dc_get(hd);

    if (d)
        put(d, x, y, gdi_pixel_of(d, c));
    return c;
}

COLORREF GetPixel(HDC hd, int16_t x, int16_t y)
{
    Dc *d = dc_get(hd);
    Bmp *b = d ? dc_bmp(d) : NULL;
    int px, py;

    if (!b)
        return (COLORREF)-1;
    px = DX(d, x);
    py = DY(d, y);
    if (px < 0 || py < 0 || px >= b->w || py >= b->h)
        return (COLORREF)-1;
    if (b->mono)
        return b->px[(size_t)py * b->w + px] ? RGB(255, 255, 255) : 0;
    return PALETTEINDEX(b->px[(size_t)py * b->w + px]);
}

/* One point of a line: a pen w pixels wide covers a w x w square around
 * it. */
static void pen_dot(Dc *d, int x, int y, int w, uint8_t v)
{
    int i, j;

    for (j = 0; j < w; j++)
        for (i = 0; i < w; i++)
            put(d, x - w / 2 + i, y - w / 2 + j, v);
}

/* Lines exclude their end point, as in GDI, unless the pen is wider
 * than a pixel (Windows 3.1 drew those as polygons with round ends). */
static void line(Dc *d, int x0, int y0, int x1, int y1)
{
    const Pen *p = handle_get(d->pen, H_PEN);
    int dx = abs(x1 - x0), dy = -abs(y1 - y0);
    int stx = x0 < x1 ? 1 : -1, sty = y0 < y1 ? 1 : -1, err = dx + dy, w;
    uint8_t v;

    if (!p || p->null)
        return;
    v = gdi_pixel_of(d, p->color);
    w = p->width > 1 ? p->width : 1;
    while (x0 != x1 || y0 != y1) {
        int e2 = 2 * err;
        pen_dot(d, x0, y0, w, v);
        if (e2 >= dy) {
            err += dy;
            x0 += stx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sty;
        }
    }
    if (w > 1)
        pen_dot(d, x1, y1, w, v);
}

DWORD MoveTo(HDC hd, int16_t x, int16_t y)
{
    Dc *d = dc_get(hd);
    DWORD old;

    if (!d)
        return 0;
    old = MAKELONG(d->pos.x, d->pos.y);
    d->pos.x = x;
    d->pos.y = y;
    return old;
}

DWORD GetCurrentPosition(HDC hd)
{
    Dc *d = dc_get(hd);

    return d ? MAKELONG(d->pos.x, d->pos.y) : 0;
}

BOOL LineTo(HDC hd, int16_t x, int16_t y)
{
    Dc *d = dc_get(hd);

    if (!d)
        return 0;
    line(d, d->pos.x, d->pos.y, x, y);
    d->pos.x = x;
    d->pos.y = y;
    return 1;
}

BOOL Rectangle(HDC hd, int16_t l, int16_t t, int16_t r, int16_t b)
{
    Dc *d = dc_get(hd);
    RECT in;

    if (!d)
        return 0;
    SetRect(&in, l + 1, t + 1, r - 1, b - 1);
    if (in.right > in.left && in.bottom > in.top)
        draw_fill(d, &in, d->brush, PATCOPY);
    line(d, l, t, r - 1, t);
    line(d, r - 1, t, r - 1, b - 1);
    line(d, r - 1, b - 1, l, b - 1);
    line(d, l, b - 1, l, t);
    return 1;
}

/* Fills the polygon (alternate rule) with the brush, then outlines it. */
BOOL Polygon(HDC hd, const POINT *pts, int16_t n)
{
    Dc *d = dc_get(hd);
    int i, j, y, ymin, ymax;

    if (!d || n < 2)
        return 0;
    ymin = ymax = pts[0].y;
    for (i = 1; i < n; i++) {
        if (pts[i].y < ymin)
            ymin = pts[i].y;
        if (pts[i].y > ymax)
            ymax = pts[i].y;
    }
    for (y = ymin; y < ymax; y++) {
        int xs[64], k = 0;
        for (i = 0, j = n - 1; i < n; j = i++) {
            int ya = pts[j].y, yb = pts[i].y;
            if ((ya <= y && yb > y) || (yb <= y && ya > y)) {
                if (k < 64)
                    xs[k++] = pts[j].x + (int)((long)(y - ya) * (pts[i].x - pts[j].x) / (yb - ya));
            }
        }
        for (i = 1; i < k; i++)
            for (j = i; j > 0 && xs[j - 1] > xs[j]; j--) {
                int t = xs[j];
                xs[j] = xs[j - 1];
                xs[j - 1] = t;
            }
        for (i = 0; i + 1 < k; i += 2) {
            RECT r;
            SetRect(&r, (int16_t)xs[i], (int16_t)y, (int16_t)xs[i + 1], (int16_t)(y + 1));
            draw_fill(d, &r, d->brush, PATCOPY);
        }
    }
    for (i = 0, j = n - 1; i < n; j = i++)
        line(d, pts[j].x, pts[j].y, pts[i].x, pts[i].y);
    return 1;
}

BOOL Ellipse(HDC hd, int16_t l, int16_t t, int16_t r, int16_t b)
{
    Dc *d = dc_get(hd);
    const Pen *p;
    long b2;
    int y, cx2 = l + r - 1, cy2 = t + b - 1;

    if (!d || r - l < 1 || b - t < 1)
        return 0;
    p = handle_get(d->pen, H_PEN);
    b2 = (long)(b - t) * (b - t);
    for (y = t; y < b; y++) {
        long dy = 2 * y - cy2;
        double half = (r - l) / 2.0 * sqrt(1.0 - (double)dy * dy / (double)b2);
        int x0 = (int)(cx2 / 2.0 - half + 0.5), x1 = (int)(cx2 / 2.0 + half + 0.5);
        RECT row;
        SetRect(&row, (int16_t)x0, (int16_t)y, (int16_t)(x1 + 1), (int16_t)(y + 1));
        draw_fill(d, &row, d->brush, PATCOPY);
        if (p && !p->null) {
            put(d, x0, y, gdi_pixel_of(d, p->color));
            put(d, x1, y, gdi_pixel_of(d, p->color));
        }
    }
    return 1;
}

BOOL ScrollDC(HDC hd, int16_t dx, int16_t dy, const RECT *scroll, const RECT *clip, HRGN upd, RECT *out)
{
    Dc *d = dc_get(hd);
    HDC tmp;
    Dc *t;
    HBITMAP bm, old;
    int w, h;

    (void)clip;
    (void)upd;
    if (!d || !scroll)
        return 0;
    w = scroll->right - scroll->left;
    h = scroll->bottom - scroll->top;
    tmp = CreateCompatibleDC(hd);
    bm = gdi_new_bitmap(w, h, dc_bmp(d)->mono);
    old = SelectObject(tmp, bm);
    t = dc_get(tmp);
    draw_blit(t, 0, 0, w, h, d, DX(d, scroll->left), DY(d, scroll->top), w, h, SRCCOPY);
    draw_blit(d, DX(d, scroll->left + dx), DY(d, scroll->top + dy), w, h, t, 0, 0, w, h, SRCCOPY);
    SelectObject(tmp, old);
    DeleteObject(bm);
    DeleteDC(tmp);
    if (out)
        SetRect(out, 0, 0, 0, 0);
    return 1;
}
