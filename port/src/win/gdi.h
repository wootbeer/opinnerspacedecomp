/* GDI objects (gdi.c) and their pixel operations (draw.c).  Bitmaps hold
 * one byte per pixel: a palette index, or 0/1 for monochrome. */
#ifndef GDI_H
#define GDI_H

#include "winrt.h"

typedef struct {
    int w, h, mono;
    uint8_t *px;
    int owned;
} Bmp;

typedef struct {
    int n;
    PALETTEENTRY e[256];
} Pal;

typedef struct {
    int null;
    COLORREF color;
    int has_pattern, pattern_mono;
    int dithered;                       /* an RGB colour on the 8-bit display */
    uint8_t pattern[64];
} Brush;

typedef struct {
    int null;
    int width;
    COLORREF color;
} Pen;

typedef struct {
    int16_t height, width, weight;
    int italic;
    char face[32];
} Font;

typedef struct {
    RECT r;
} Rgn;

typedef struct {
    HWND hwnd;              /* window DC (0 for memory DCs) */
    HBITMAP bmp;
    HPALETTE pal;
    HBRUSH brush;
    HPEN pen;
    HFONT font;
    COLORREF text, bk;
    int bkmode, stretch_mode;
    UINT align;
    int ox, oy;             /* device origin in the bitmap */
    POINT org;              /* window origin (SetWindowOrg) */
    RECT clip;              /* in bitmap pixels */
    POINT pos;              /* current position */
    int nonclient;          /* GetWindowDC: origin at the window, not its client area */
    uint32_t zgen;          /* windows' stacking when excl and hidden were taken */
    int hidden;             /* a window DC's window (or a parent) not shown: draws nothing */
    int nexcl;
    RECT excl[8];           /* popups above a window DC's window */
} Dc;

/* Logical coordinates to pixels of the DC's bitmap. */
#define DX(dc, px) ((px) - (dc)->org.x + (dc)->ox)
#define DY(dc, py) ((py) - (dc)->org.y + (dc)->oy)

Dc *dc_get(HDC h);
Bmp *dc_bmp(const Dc *d);
/* The bitmap d draws into; drawing on the screen marks it changed. */
Bmp *dc_target(const Dc *d);
/* Counts the drawing on the screen (dc_target() calls for it). */
uint32_t gdi_screen_drawn(void);
HBITMAP gdi_new_bitmap(int w, int h, int mono);
HBITMAP gdi_bitmap_from_dib(const uint8_t *dib, uint32_t size);
HPALETTE gdi_new_palette(const PALETTEENTRY *e, int n);

/* Device pixel (x, y) may be drawn: inside the clip and, for a window
 * DC, not under a popup above its window. */
int gdi_drawable(Dc *d, int x, int y);
/* The next pixels of row y from *x on, before end, that can be drawn on:
 * *x their start, the result how many (0: none left). */
int gdi_drawable_run(Dc *d, int *x, int end, int y);

/* A COLORREF as a pixel value in d's bitmap. */
uint8_t gdi_pixel_of(const Dc *d, COLORREF c);

/* Raster operations on device pixels (draw.c). */
void draw_blit(Dc *d, int x, int y, int w, int h, Dc *s, int sx, int sy, int sw, int sh, DWORD rop);
void draw_fill(Dc *d, const RECT *r, HBRUSH brush, DWORD rop);

#endif
