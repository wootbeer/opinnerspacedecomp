/* The looks (theme.h): Windows 3.1's, as the port drew it before
 * themes; Modern, flat; and Game, dark like the game's own panels; all in
 * the 20 static colours that every game palette keeps (port/NOTES-port.md
 * "Themes"). */
#include <SDL3/SDL_stdinc.h>
#include <math.h>

#include "theme.h"
#include "user.h"

/* Static colours (gdi.c's system palette). */
#define BLACK RGB(0, 0, 0)
#define WHITE RGB(255, 255, 255)
#define NAVY RGB(0, 0, 128)
#define TEAL RGB(0, 128, 128)
#define SKY RGB(166, 202, 240)
#define CREAM RGB(255, 251, 240)
#define SILVER RGB(192, 192, 192)
#define MID_GRAY RGB(160, 160, 164)
#define GRAY RGB(128, 128, 128)
#define RED RGB(255, 0, 0)
#define YELLOW RGB(255, 255, 0)
#define BLUE RGB(0, 0, 255)
#define CYAN RGB(0, 255, 255)
/* The game's headings (9:8bec): dark gray with a white shadow. */
#define HEADING PALETTERGB(0x5a, 0x5a, 0x5a)
#define HEADING_SHADOW PALETTERGB(0xff, 0xff, 0xff)
#define ICON 32                 /* message box icons are 32x32 */

static void fill(HDC dc, int l, int t, int r, int b, int role)
{
    ctl_fill(dc, l, t, r, b, theme_color(role));
}

static void outline(HDC dc, int l, int t, int r, int b, COLORREF c)
{
    ctl_fill(dc, l, t, r, t + 1, c);
    ctl_fill(dc, l, b - 1, r, b, c);
    ctl_fill(dc, l, t + 1, l + 1, b - 1, c);
    ctl_fill(dc, r - 1, t + 1, r, b - 1, c);
}

/* Message box icons, drawn from shapes in rows of pixels and small
 * letter maps ('#' is ink), the same in both themes but for colours and
 * the shape behind the sign. */

static void letter(HDC dc, int x, int y, const char *const *rows, int n, COLORREF c)
{
    int i, j, k;

    for (j = 0; j < n; j++)
        for (i = 0; rows[j][i]; i = k) {
            for (k = i; rows[j][k] == rows[j][i]; k++)
                ;
            if (rows[j][i] == '#')
                ctl_fill(dc, x + i, y + j, x + k, y + j + 1, c);
        }
}

static const char *const question_mark[] = {
    "...####...", ".########.", "###....###", "###....###", ".......###", "......###.", ".....###..",
    "....###...", "....###...", "....###...", "..........", "..........", "....###...", "....###...",
    "....###...",
};
static const char *const exclamation_mark[] = {
    ".##.", "####", "####", "####", "####", "####", "####", ".##.", ".##.", ".##.", "....", "....",
    ".##.", "####", ".##.",
};
static const char *const info_i[] = {
    "..###..", "..###..", "..###..", ".......", ".......", "#####..", "..###..", "..###..", "..###..",
    "..###..", "..###..", "..###..", "#######",
};
static const char *const stop_letters[4][7] = {
    {".####", "#....", "#....", ".###.", "....#", "....#", "####."},
    {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."},
    {".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."},
    {"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."},
};

/* The sign of kind 2-4 (?, !, i) centred in the icon at (x, y). */
static void sign(HDC dc, int kind, int x, int y, COLORREF c)
{
    switch (kind) {
    case 2:
        letter(dc, x + 11, y + 8, question_mark, (int)SDL_arraysize(question_mark), c);
        break;
    case 3:
        letter(dc, x + 14, y + 9, exclamation_mark, (int)SDL_arraysize(exclamation_mark), c);
        break;
    case 4:
        letter(dc, x + 13, y + 9, info_i, (int)SDL_arraysize(info_i), c);
        break;
    }
}

/* A disc filling the icon, less inset pixels all round. */
static void disc(HDC dc, int x, int y, int inset, COLORREF c)
{
    double r = ICON / 2.0 - inset;
    int j;

    for (j = inset; j < ICON - inset; j++) {
        double dy = j + 0.5 - ICON / 2.0;
        int half = (int)(sqrt(r * r - dy * dy) + 0.5);
        ctl_fill(dc, x + ICON / 2 - half, y + j, x + ICON / 2 + half, y + j + 1, c);
    }
}

/* A stop sign's octagon (corners cut 9 pixels), less inset all round. */
static void octagon(HDC dc, int x, int y, int inset, COLORREF c)
{
    int j;

    for (j = inset; j < ICON - inset; j++) {
        int in = SDL_max(inset, 9 + inset * 141 / 100 - SDL_min(j, ICON - 1 - j));
        ctl_fill(dc, x + in, y + j, x + ICON - in, y + j + 1, c);
    }
}

/* A warning triangle, point up, less inset at the sides. */
static void triangle(HDC dc, int x, int y, int inset, COLORREF c)
{
    int j;

    for (j = 2 + inset * 2; j < ICON - 2 - inset; j++) {
        int half = 1 + (j - 2) * 15 / 27 - inset;
        ctl_fill(dc, x + ICON / 2 - half, y + j, x + ICON / 2 + half, y + j + 1, c);
    }
}

/* Windows 3.1: a red stop sign with a white rim and "STOP"; a white disc
 * with a black "?" or "!" or a blue "i" (the pictures of Windows 3.1's
 * USER.EXE drawn anew [uncertain: their exact pixels]). */
static void w31_icon(HDC dc, int kind, int x, int y)
{
    int i;

    if (kind == 1) {
        octagon(dc, x, y, 0, BLACK);
        octagon(dc, x, y, 1, WHITE);
        octagon(dc, x, y, 3, RED);
        for (i = 0; i < 4; i++)
            letter(dc, x + 5 + 6 * i, y + 12, stop_letters[i], 7, WHITE);
        return;
    }
    disc(dc, x, y, 0, BLACK);
    disc(dc, x, y, 1, WHITE);
    sign(dc, kind, x, y, kind == 4 ? BLUE : BLACK);
}

/* Windows 3.1. */

/* A raised 3-D face: highlight on the top and left, two lines of
 * shadow on the bottom and right (one when thin). */
static void bevel(HDC dc, int l, int t, int r, int b, int thin)
{
    fill(dc, l, t, r, b, COLOR_BTNFACE);
    fill(dc, l, t, r - 1, t + 1, COLOR_BTNHIGHLIGHT);
    fill(dc, l, t, l + 1, b - 1, COLOR_BTNHIGHLIGHT);
    fill(dc, l, b - 1, r, b, COLOR_BTNSHADOW);
    fill(dc, r - 1, t, r, b, COLOR_BTNSHADOW);
    if (!thin) {
        fill(dc, l + 1, b - 2, r - 1, b - 1, COLOR_BTNSHADOW);
        fill(dc, r - 2, t + 1, r - 1, b - 1, COLOR_BTNSHADOW);
    }
}

/* A black outline; a sizing border (border colour, a mark across it
 * notch pixels in from each corner) or a dialog frame (caption colour)
 * with a black line inside. */
static void w31_frame(HDC dc, int wd, int ht, int b, int notch, int sizing, int on)
{
    COLORREF c = GetSysColor(sizing ? (on ? COLOR_ACTIVEBORDER : COLOR_INACTIVEBORDER)
                                    : (on ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION));
    COLORREF black = GetSysColor(COLOR_WINDOWFRAME);

    if (b > 1) {
        ctl_fill(dc, 0, 0, wd, b, c);
        ctl_fill(dc, 0, ht - b, wd, ht, c);
        ctl_fill(dc, 0, b, b, ht - b, c);
        ctl_fill(dc, wd - b, b, wd, ht - b, c);
        if (sizing) {
            ctl_fill(dc, notch, 0, notch + 1, b, black);
            ctl_fill(dc, wd - 1 - notch, 0, wd - notch, b, black);
            ctl_fill(dc, notch, ht - b, notch + 1, ht, black);
            ctl_fill(dc, wd - 1 - notch, ht - b, wd - notch, ht, black);
            ctl_fill(dc, 0, notch, b, notch + 1, black);
            ctl_fill(dc, 0, ht - 1 - notch, b, ht - notch, black);
            ctl_fill(dc, wd - b, notch, wd, notch + 1, black);
            ctl_fill(dc, wd - b, ht - 1 - notch, wd, ht - notch, black);
        }
        outline(dc, b - 1, b - 1, wd - b + 1, ht - b + 1, black);
    }
    if (b > 0)
        outline(dc, 0, 0, wd, ht, black);
}

static void caption_band(HDC dc, const RECT *r, int on)
{
    fill(dc, r->left, r->top, r->right, r->bottom, on ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION);
}

static void w31_caption(HDC dc, const RECT *r, int on)
{
    caption_band(dc, r, on);
    fill(dc, r->left - 1, r->bottom, r->right + 1, r->bottom + 1, COLOR_WINDOWFRAME);
}

static void w31_title(HDC dc, const RECT *r, int left, const char *s, int on)
{
    SetTextColor(dc, GetSysColor(on ? COLOR_CAPTIONTEXT : COLOR_INACTIVECAPTIONTEXT));
    SetTextAlign(dc, TA_CENTER);
    TextOut(dc, (int16_t)((left + r->right) / 2), (int16_t)(r->top + 2), s, (int16_t)SDL_strlen(s));
    SetTextAlign(dc, TA_LEFT);
}

/* A gray square with a bar like a space bar, a black line on its right;
 * inverted while its menu is selected [uncertain: the bar's pixels]. */
static void w31_sysbox(HDC dc, int l, int t, int w, int b, int on, int pressed)
{
    (void)on;
    fill(dc, l, t, l + w, b, COLOR_BTNFACE);
    fill(dc, l + w, t, l + w + 1, b, COLOR_WINDOWFRAME);
    fill(dc, l + 3, t + 7, l + 15, t + 11, COLOR_WINDOWFRAME);
    fill(dc, l + 4, t + 8, l + 14, t + 10, COLOR_BTNHIGHLIGHT);
    fill(dc, l + 4, t + 11, l + 16, t + 12, COLOR_BTNSHADOW);
    fill(dc, l + 15, t + 8, l + 16, t + 11, COLOR_BTNSHADOW);
    if (pressed)
        PatBlt(dc, (int16_t)l, (int16_t)t, (int16_t)w, (int16_t)(b - t), DSTINVERT);
}

/* A push button's outline: a rectangle without its corners. */
static void rim(HDC dc, int wd, int ht, COLORREF c)
{
    ctl_fill(dc, 1, 0, wd - 1, 1, c);
    ctl_fill(dc, 1, ht - 1, wd - 1, ht, c);
    ctl_fill(dc, 0, 1, 1, ht - 1, c);
    ctl_fill(dc, wd - 1, 1, wd, ht - 1, c);
}

/* A black outline without its corners (two lines for the default
 * button), a raised face (pressed: flat, shadow on the top and left). */
static void w31_button(HDC dc, int wd, int ht, int state)
{
    int d = (state & TS_DEFAULT) != 0;

    rim(dc, wd, ht, 0);
    if (d)
        outline(dc, 1, 1, wd - 1, ht - 1, 0);
    if (state & TS_PRESSED) {
        fill(dc, 1 + d, 1 + d, wd - 1 - d, ht - 1 - d, COLOR_BTNFACE);
        fill(dc, 1 + d, 1 + d, wd - 1 - d, 2 + d, COLOR_BTNSHADOW);
        fill(dc, 1 + d, 1 + d, 2 + d, ht - 1 - d, COLOR_BTNSHADOW);
    } else {
        bevel(dc, 1 + d, 1 + d, wd - 1 - d, ht - 1 - d, 0);
    }
}

/* A black frame (two while pressed), white inside, a cross when checked. */
static void w31_check(HDC dc, int y, int size, int state)
{
    int k = state & TS_PRESSED ? 2 : 1;

    fill(dc, 0, y, size, y + size, COLOR_WINDOWFRAME);
    fill(dc, k, y + k, size - k, y + size - k, COLOR_WINDOW);
    if (state & TS_CHECKED)
        for (k = 2; k < size - 2; k++) {
            fill(dc, k, y + k, k + 1, y + k + 1, COLOR_WINDOWFRAME);
            fill(dc, size - 1 - k, y + k, size - k, y + k + 1, COLOR_WINDOWFRAME);
        }
}

static void w31_bar_button(HDC dc, int l, int t, int r, int b, int pressed)
{
    if (pressed) {
        fill(dc, l, t, r, b, COLOR_BTNFACE);
        fill(dc, l, t, r, t + 1, COLOR_BTNSHADOW);
        fill(dc, l, t, l + 1, b, COLOR_BTNSHADOW);
    } else {
        bevel(dc, l, t, r, b, 1);
    }
}

static void w31_thumb(HDC dc, int l, int t, int r, int b)
{
    bevel(dc, l, t, r, b, 1);
}

/* Modern: flat faces, 1-pixel gray lines, the sky blue static colour as
 * the accent (caption, selection, hover), navy for focus and checks. */

static void modern_frame(HDC dc, int wd, int ht, int b, int notch, int sizing, int on)
{
    (void)notch;
    if (b > 1) {
        COLORREF c = GetSysColor(sizing ? (on ? COLOR_ACTIVEBORDER : COLOR_INACTIVEBORDER)
                                        : (on ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION));
        ctl_fill(dc, 0, 0, wd, b, c);
        ctl_fill(dc, 0, ht - b, wd, ht, c);
        ctl_fill(dc, 0, b, b, ht - b, c);
        ctl_fill(dc, wd - b, b, wd, ht - b, c);
    }
    if (b > 0)
        outline(dc, 0, 0, wd, ht, theme_color(TC_LINE));
}

/* The band and the line under it in the caption colour. */
static void modern_caption(HDC dc, const RECT *r, int on)
{
    fill(dc, r->left - 1, r->top, r->right + 1, r->bottom + 1, on ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION);
}

/* A title at (x, y), in capitals where the theme says. */
static void title_text(HDC dc, int x, int y, const char *s)
{
    char caps[128];
    size_t i;

    if (!theme()->caps) {
        TextOut(dc, (int16_t)x, (int16_t)y, s, (int16_t)SDL_strlen(s));
        return;
    }
    for (i = 0; s[i] && i < sizeof caps - 1; i++)
        caps[i] = (char)SDL_toupper((unsigned char)s[i]);
    TextOut(dc, (int16_t)x, (int16_t)y, caps, (int16_t)i);
}

static void modern_title(HDC dc, const RECT *r, int left, const char *s, int on)
{
    SetTextColor(dc, GetSysColor(on ? COLOR_CAPTIONTEXT : COLOR_INACTIVECAPTIONTEXT));
    title_text(dc, left + 4, r->top + 2, s);
}

/* Three short lines on the caption (gray while its menu is open). */
static void modern_sysbox(HDC dc, int l, int t, int w, int b, int on, int pressed)
{
    int y;

    fill(dc, l, t, l + w + 1, b, pressed ? COLOR_BTNSHADOW : on ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION);
    for (y = t + 5; y < t + 14; y += 4)
        fill(dc, l + 4, y, l + w - 3, y + 1, COLOR_BTNTEXT);
}

/* A 1-pixel outline without its corners (navy for the default button,
 * two navy lines for the focused one), white face; sky blue under the
 * mouse and while pressed. */
static void modern_button(HDC dc, int wd, int ht, int state)
{
    COLORREF line = state & (TS_DEFAULT | TS_FOCUS | TS_PRESSED) ? NAVY : theme_color(TC_LINE);

    fill(dc, 1, 1, wd - 1, ht - 1, state & (TS_HOT | TS_PRESSED) ? COLOR_HIGHLIGHT : COLOR_WINDOW);
    rim(dc, wd, ht, line);
    if (state & TS_FOCUS)
        outline(dc, 1, 1, wd - 1, ht - 1, line);
}

/* A gray square (navy when focused), white inside, sky blue while
 * pressed; checked: navy with a white check mark. */
static void modern_check(HDC dc, int y, int size, int state)
{
    static const int8_t mark[][2] = {{3, 6}, {4, 7}, {5, 8}, {6, 7}, {7, 6}, {8, 5}, {9, 4}};
    size_t i;

    outline(dc, 0, y, size, y + size, state & (TS_FOCUS | TS_CHECKED) ? NAVY : theme_color(TC_LINE));
    ctl_fill(dc, 1, y + 1, size - 1, y + size - 1,
             state & TS_CHECKED ? NAVY : state & TS_PRESSED ? SKY : WHITE);
    if (state & TS_CHECKED)
        for (i = 0; i < SDL_arraysize(mark); i++)
            ctl_fill(dc, mark[i][0], y + mark[i][1], mark[i][0] + 1, y + mark[i][1] + 2, WHITE);
}

static void modern_bar_button(HDC dc, int l, int t, int r, int b, int pressed)
{
    fill(dc, l, t, r, b, pressed ? COLOR_HIGHLIGHT : COLOR_SCROLLBAR);
}

static void modern_thumb(HDC dc, int l, int t, int r, int b)
{
    fill(dc, l, t, r, b, COLOR_BTNSHADOW);
}

/* Flat: a red disc with a white cross, a navy disc with a white "?" or
 * "i", a yellow triangle with a black "!". */
static void modern_icon(HDC dc, int kind, int x, int y)
{
    int i;

    switch (kind) {
    case 1:
        disc(dc, x, y, 0, RED);
        for (i = 0; i < 14; i++) {
            ctl_fill(dc, x + 8 + i, y + 9 + i, x + 11 + i, y + 10 + i, WHITE);
            ctl_fill(dc, x + 21 - i, y + 9 + i, x + 24 - i, y + 10 + i, WHITE);
        }
        break;
    case 3:
        triangle(dc, x, y, 0, GRAY);
        triangle(dc, x, y, 1, YELLOW);
        sign(dc, kind, x, y + 3, BLACK);
        break;
    default:
        disc(dc, x, y, 0, NAVY);
        sign(dc, kind, x, y, WHITE);
        break;
    }
}

/* Focus shows in the control itself (borders, the selection colour). */
static void modern_focus(HDC dc, const RECT *r)
{
    (void)dc;
    (void)r;
}

/* Game: black faces and teal lines like the game's panels, cyan corner
 * marks on window frames, yellow capitals for titles, navy under the
 * mouse and teal while pressed. */

#define MARK 6                  /* a frame corner mark's arms */

static void hud_frame(HDC dc, int wd, int ht, int b, int notch, int sizing, int on)
{
    static const int8_t corner[4][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    COLORREF c = on ? CYAN : TEAL;
    size_t i;

    (void)notch;
    (void)sizing;
    if (b > 1) {
        ctl_fill(dc, 0, 0, wd, b, BLACK);
        ctl_fill(dc, 0, ht - b, wd, ht, BLACK);
        ctl_fill(dc, 0, b, b, ht - b, BLACK);
        ctl_fill(dc, wd - b, b, wd, ht - b, BLACK);
    }
    if (b <= 0)
        return;
    outline(dc, 0, 0, wd, ht, TEAL);
    if (b < 2)
        return;
    for (i = 0; i < SDL_arraysize(corner); i++) {
        int x = corner[i][0] ? wd - MARK : 0, y = corner[i][1] ? ht - 2 : 0;
        int vx = corner[i][0] ? wd - 2 : 0, vy = corner[i][1] ? ht - MARK : 0;
        ctl_fill(dc, x, y, x + MARK, y + 2, c);
        ctl_fill(dc, vx, vy, vx + 2, vy + MARK, c);
    }
}

/* Black, a teal line under it (cyan while active). */
static void hud_caption(HDC dc, const RECT *r, int on)
{
    ctl_fill(dc, r->left - 1, r->top, r->right + 1, r->bottom, BLACK);
    ctl_fill(dc, r->left - 1, r->bottom, r->right + 1, r->bottom + 1, on ? CYAN : TEAL);
}


static void hud_sysbox(HDC dc, int l, int t, int w, int b, int on, int pressed)
{
    int y;

    ctl_fill(dc, l, t, l + w + 1, b, pressed ? TEAL : BLACK);
    for (y = t + 5; y < t + 14; y += 4)
        ctl_fill(dc, l + 4, y, l + w - 3, y + 1, on ? CYAN : TEAL);
}

/* An outlined plate: teal, cyan for the default and focused buttons (two
 * lines when focused); navy under the mouse, teal while pressed. */
static void hud_button(HDC dc, int wd, int ht, int state)
{
    COLORREF line = state & (TS_DEFAULT | TS_FOCUS | TS_PRESSED) ? CYAN : TEAL;

    ctl_fill(dc, 1, 1, wd - 1, ht - 1, state & TS_PRESSED ? TEAL : state & TS_HOT ? NAVY : BLACK);
    rim(dc, wd, ht, line);
    if (state & TS_FOCUS)
        outline(dc, 1, 1, wd - 1, ht - 1, line);
}

/* A teal square (cyan when focused), black inside, navy while pressed;
 * checked: a cyan square inside. */
static void hud_check(HDC dc, int y, int size, int state)
{
    outline(dc, 0, y, size, y + size, state & TS_FOCUS ? CYAN : TEAL);
    ctl_fill(dc, 1, y + 1, size - 1, y + size - 1, state & TS_PRESSED ? NAVY : BLACK);
    if (state & TS_CHECKED)
        ctl_fill(dc, 3, y + 3, size - 3, y + size - 3, CYAN);
}

static void hud_bar_button(HDC dc, int l, int t, int r, int b, int pressed)
{
    ctl_fill(dc, l, t, r, b, pressed ? TEAL : BLACK);
    outline(dc, l, t, r, b, TEAL);
}

static void hud_thumb(HDC dc, int l, int t, int r, int b)
{
    ctl_fill(dc, l, t, r, b, TEAL);
}

/* The game's bevels as two teal lines with black between, depth apart;
 * a filled one (a title or status band) teal inside. */
static void hud_bevel(HDC dc, int depth, int fill, int l, int t, int r, int b)
{
    int in = depth + 2;

    outline(dc, l, t, r + 1, b + 1, TEAL);
    if (fill) {
        ctl_fill(dc, l + 1, t + 1, r, b, BLACK);
        return;
    }
    outline(dc, l + 1, t + 1, r, b, BLACK);
    if (r - l > 2 * in && b - t > 2 * in) {
        ctl_fill(dc, l + 2, t + 2, r - 1, t + in, BLACK);
        ctl_fill(dc, l + 2, b - in + 1, r - 1, b - 1, BLACK);
        ctl_fill(dc, l + 2, t + in, l + in, b - in + 1, BLACK);
        ctl_fill(dc, r - in + 1, t + in, r - 1, b - in + 1, BLACK);
        outline(dc, l + in, t + in, r - in + 1, b - in + 1, TEAL);
    }
}

/* The HUD's boxes black with a teal outline; kind 0 (a black box with a
 * shadow) the shadow only. */
static void hud_box(HDC dc, int kind, int l, int t, int r, int b)
{
    ctl_fill(dc, l, t, r + 1, b + 1, BLACK);
    if (kind == 0) {
        ctl_fill(dc, r, t, r + 1, b + 1, TEAL);
        ctl_fill(dc, l, b, r, b + 1, TEAL);
    } else
        outline(dc, l, t, r + 1, b + 1, TEAL);
}

/* The riveted metal plates black with teal rivets; the systems' names
 * (black, embossed white, on silver) cyan on black. */
static const Recolor hud_art[] = {
    {"METAL", GRAY, BLACK},
    {"METAL", SILVER, TEAL},
    {"METAL", BLACK, NAVY},
    {"SYSTEMS", SILVER, BLACK},
    {"SYSTEMS", BLACK, CYAN},
    {"SYSTEMS", WHITE, TEAL},
    {NULL, 0, 0},
};

/* Modern's signs on the game's colours: a red disc with a white cross, a
 * teal disc with a white "?" or "i", a yellow triangle with a black "!". */
static void hud_icon(HDC dc, int kind, int x, int y)
{
    if (kind == 1 || kind == 3) {
        modern_icon(dc, kind, x, y);
        return;
    }
    disc(dc, x, y, 0, TEAL);
    sign(dc, kind, x, y, WHITE);
}

static const Theme win31 = {
    "Win31",
    {
        SILVER, TEAL, NAVY, WHITE, WHITE, WHITE, BLACK, BLACK, BLACK, WHITE, SILVER, SILVER, WHITE, NAVY, WHITE,
        SILVER, GRAY, GRAY, BLACK, BLACK, WHITE,
        WHITE, BLACK, BLACK, BLACK, BLACK, GRAY, SILVER, SILVER, HEADING, HEADING_SHADOW, SILVER, SILVER,
    },
    0, 1, 1, 0,
    w31_frame, w31_caption, w31_title, w31_sysbox, w31_button, w31_check, w31_bar_button, w31_thumb,
    DrawFocusRect, w31_icon, NULL, NULL, NULL,
};

static const Theme modern = {
    "Modern",
    {
        WHITE, TEAL, SKY, CREAM, WHITE, WHITE, MID_GRAY, BLACK, BLACK, BLACK, SKY, CREAM, WHITE, SKY, BLACK,
        CREAM, MID_GRAY, GRAY, BLACK, GRAY, WHITE,
        CREAM, MID_GRAY, MID_GRAY, GRAY, BLACK, MID_GRAY, CREAM, SILVER, HEADING, HEADING_SHADOW, SILVER, SILVER,
    },
    1, 0, -1, 0,
    modern_frame, modern_caption, modern_title, modern_sysbox, modern_button, modern_check, modern_bar_button,
    modern_thumb, modern_focus, modern_icon, NULL, NULL, NULL,
};

static const Theme game = {
    "Game",
    {
        BLACK, BLACK, BLACK, BLACK, BLACK, BLACK, TEAL, WHITE, WHITE, YELLOW, BLACK, BLACK, BLACK, TEAL, WHITE,
        BLACK, TEAL, GRAY, CYAN, GRAY, CYAN,
        BLACK, TEAL, TEAL, CYAN, BLACK, TEAL, YELLOW, BLACK, YELLOW, BLACK, TEAL, BLACK,
    },
    1, 0, -1, 1,
    hud_frame, hud_caption, modern_title, hud_sysbox, hud_button, hud_check, hud_bar_button, hud_thumb,
    modern_focus, hud_icon, hud_bevel, hud_box, hud_art,
};

static const Theme *const themes[] = {&modern, &win31, &game};

void theme_panel(HDC dc, int wd, int ht, const RECT *inside, const RECT *caption, const char *title)
{
    fill(dc, 0, 0, wd, inside->top, TC_PANEL);
    fill(dc, 0, inside->bottom, wd, ht, TC_PANEL);
    fill(dc, 0, inside->top, inside->left, inside->bottom, TC_PANEL);
    fill(dc, inside->right, inside->top, wd, inside->bottom, TC_PANEL);
    outline(dc, 0, 0, wd, ht, theme_color(TC_PANEL_LINE));
    if (caption->bottom <= caption->top)
        return;
    fill(dc, 1, caption->bottom, wd - 1, caption->bottom + 1, TC_PANEL_LINE);
    SetTextColor(dc, theme_color(TC_PANEL_TEXT));
    title_text(dc, caption->left + 4, caption->top + 2, title);
}

void theme_close_box(HDC dc, const RECT *r, int pressed)
{
    int x = (r->left + r->right) / 2 - 5, y = (r->top + r->bottom) / 2 - 4, i;
    int cross = pressed ? TC_PANEL : TC_PANEL_TEXT;

    fill(dc, r->left, r->top, r->right, r->bottom, pressed ? TC_PANEL_TEXT : TC_PANEL);
    fill(dc, r->left - 1, r->top, r->left, r->bottom, TC_PANEL_LINE);
    for (i = 0; i < 9; i++) {
        fill(dc, x + i, y + i, x + i + 2, y + i + 1, cross);
        fill(dc, x + 8 - i, y + i, x + 10 - i, y + i + 1, cross);
    }
}

static const Theme *current;

int theme_load(void)
{
    char value[16] = "";
    const Theme *was = current;
    size_t i;


    port_setting("Theme", value, sizeof value);
    current = themes[0];
    for (i = 0; i < SDL_arraysize(themes); i++)
        if (!SDL_strcasecmp(value, themes[i]->name))
            current = themes[i];
    return was != current;
}

const Theme *theme(void)
{
    if (!current)
        theme_load();
    return current;
}

COLORREF theme_color(int role)
{
    return role >= 0 && role < TC_COUNT ? theme()->color[role] : BLACK;
}

static HBRUSH made[SDL_arraysize(themes)][TC_COUNT];

HBRUSH theme_brush(int role)
{
    HBRUSH *b;
    size_t t = 0;

    if (role < 0 || role >= TC_COUNT)
        return GetStockObject(BLACK_BRUSH);
    while (t < SDL_arraysize(themes) - 1 && themes[t] != theme())
        t++;
    b = &made[t][role];
    if (!*b)
        *b = CreateSolidBrush(theme_color(role));
    return *b;
}

HBRUSH theme_current_brush(HBRUSH b)
{
    size_t t;
    int role;

    for (t = 0; b && t < SDL_arraysize(themes); t++)
        for (role = 0; role < TC_COUNT; role++)
            if (made[t][role] == b)
                return theme_brush(role);
    return b;
}

HBRUSH theme_face_brush(void)
{
    return theme_brush(TC_FACE);
}

int theme_bevel(HDC dc, int c, int l, int t, int r, int b)
{
    if (!theme()->bevel)
        return 0;
    theme()->bevel(dc, c == -1 ? 2 : c, c == -1, l, t, r, b);
    return 1;
}

int theme_box(HDC dc, int kind, int l, int t, int r, int b)
{
    if (!theme()->box)
        return 0;
    theme()->box(dc, kind, l, t, r, b);
    return 1;
}

COLORREF theme_recolor(const char *bitmap, COLORREF c)
{
    const Recolor *r;

    for (r = theme()->recolor; r && r->bitmap; r++)
        if (!SDL_strcasecmp(r->bitmap, bitmap) && r->from == c)
            return r->to;
    return c;
}

int theme_recolors(const char *bitmap)
{
    const Recolor *r;

    for (r = theme()->recolor; r && r->bitmap; r++)
        if (!SDL_strcasecmp(r->bitmap, bitmap))
            return 1;
    return 0;
}

COLORREF theme_heading(int shadow)
{
    return theme_color(shadow ? TC_HEADING_SHADOW : TC_HEADING);
}

COLORREF theme_hud_line(void)
{
    return theme_color(TC_HUD_LINE);
}

HBRUSH theme_hud_face_brush(void)
{
    return theme_brush(TC_HUD_FACE);
}
