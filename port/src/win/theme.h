/* The look of windows, dialogs and controls (theme.c): Windows 3.1's
 * (1994's) or Modern, INI [Port] Theme=.  A theme is a table of colours
 * (GetSysColor's 21 and the roles below) and a few drawing functions for
 * the parts whose shape differs; the controls keep their 1994 sizes and
 * ask the theme how to draw them. */
#ifndef THEME_H
#define THEME_H

#include "winrt.h"

/* Colour roles after GetSysColor's 0..20. */
enum {
    TC_DIALOG = 21,     /* dialog and static backgrounds (DefWindowProc's WM_CTLCOLOR) */
    TC_LINE,            /* control outlines: buttons, combo and check boxes, groups, borders, popups */
    TC_BAR_LINE,        /* scroll bar outlines */
    TC_GLYPH,           /* arrows on scroll bars and combo boxes */
    TC_PANEL,           /* a panel's border and caption band (Interface=Modern) */
    TC_PANEL_LINE,      /* its outline and the line under the caption */
    TC_PANEL_TEXT,      /* its title */
    TC_FACE,            /* the game's light gray windows (the Navigation window's class brush) */
    TC_HEADING,         /* the game's headings on its bands (9:8bec) */
    TC_HEADING_SHADOW,  /* and their shadow */
    TC_HUD_LINE,        /* the HUD's top line and the score's edge (11:0afe) */
    TC_HUD_FACE,        /* the HUD boxes' face where the HUD fills it (LTGRAY_BRUSH) */
    TC_COUNT
};

/* Push button and check box states. */
#define TS_DEFAULT 1
#define TS_PRESSED 2
#define TS_FOCUS 4
#define TS_HOT 8        /* under the mouse */
#define TS_CHECKED 16

/* In the game's picture bitmap, colour from becomes to. */
typedef struct {
    const char *bitmap;
    COLORREF from, to;
} Recolor;

typedef struct {
    const char *name;               /* INI value */
    COLORREF color[TC_COUNT];
    int hover;                      /* push buttons show the mouse over them */
    int press_shift;                /* a pressed button's label moves right and down */
    /* From a CBS_DROPDOWN combo box's field to its arrow button: pixels
     * of dialog between their frames, -1 for one shared line. */
    int combo_gap;
    int caps;                       /* titles in capitals */
    /* A window's border b pixels wide (1: WS_BORDER), notch: the sizing
     * border's marks from each corner. */
    void (*frame)(HDC dc, int wd, int ht, int b, int notch, int sizing, int on);
    /* The caption band r and the line under it; the title, from left. */
    void (*caption)(HDC dc, const RECT *r, int on);
    void (*title)(HDC dc, const RECT *r, int left, const char *s, int on);
    void (*sysbox)(HDC dc, int l, int t, int w, int b, int on, int pressed);
    /* A push button's outline and face, wd x ht. */
    void (*button)(HDC dc, int wd, int ht, int state);
    /* A check box's square at (0, y), size pixels. */
    void (*check)(HDC dc, int y, int size, int state);
    /* Scroll bar and combo box arrow buttons, and thumbs. */
    void (*bar_button)(HDC dc, int l, int t, int r, int b, int pressed);
    void (*thumb)(HDC dc, int l, int t, int r, int b);
    /* The focus around a label or a list item. */
    void (*focus)(HDC dc, const RECT *r);
    /* A message box icon, 32x32 at (x, y): kind is MB_ICONHAND >> 4 (1),
     * QUESTION (2), EXCLAMATION (3) or ASTERISK (4). */
    void (*icon)(HDC dc, int kind, int x, int y);
    /* The game's bevelled frame (11:1774) from (l, t) to (r, b) inclusive,
     * depth pixels deep, its inside filled when fill; NULL: the game's own. */
    void (*bevel)(HDC dc, int depth, int fill, int l, int t, int r, int b);
    /* ISPACE.DLL's box (ordinal 34) of kind 0-3 from (l, t) to (r, b)
     * inclusive; NULL: the DLL's own. */
    void (*box)(HDC dc, int kind, int l, int t, int r, int b);
    const Recolor *recolor;         /* ends with a NULL bitmap; NULL: none */
} Theme;

const Theme *theme(void);
COLORREF theme_color(int role);
HBRUSH theme_brush(int role);       /* made once per theme, not to delete */
/* b, or when it is a theme's brush the same role's in this theme (a
 * window's class brush made before the theme changed). */
HBRUSH theme_current_brush(HBRUSH b);
HBRUSH theme_face_brush(void);      /* theme_brush(TC_FACE), for the game's code */
COLORREF theme_heading(int shadow); /* TC_HEADING or TC_HEADING_SHADOW, for the game's code */
COLORREF theme_hud_line(void);      /* TC_HUD_LINE, for the game's code */
HBRUSH theme_hud_face_brush(void);  /* theme_brush(TC_HUD_FACE), for the game's code */
/* A game window as a panel (Interface=Modern), wd x ht: the band around
 * inside, an outline, the line under caption and title in it (none when
 * caption is empty), in the selected font. */
void theme_panel(HDC dc, int wd, int ht, const RECT *inside, const RECT *caption, const char *title);
/* A panel's close box r: a cross on the caption band, in the title's
 * colour; the other way round while pressed. */
void theme_close_box(HDC dc, const RECT *r, int pressed);
/* 11:1774's frame (c: its depth, -1 for a filled one of depth 2) drawn
 * by the theme; 0 when the theme leaves it to the game. */
int theme_bevel(HDC dc, int c, int l, int t, int r, int b);
/* Ordinal 34's box drawn by the theme; 0 when the theme leaves it to the DLL. */
int theme_box(HDC dc, int kind, int l, int t, int r, int b);
/* Colour c of the game's bitmap named bitmap in this theme; 1 when the
 * theme changes any of that bitmap's colours. */
COLORREF theme_recolor(const char *bitmap, COLORREF c);
int theme_recolors(const char *bitmap);
/* Reads INI [Port] Theme (Modern unless Win31); 1 when it changed. */
int theme_load(void);

#endif
