/* INSPACE.EXE segment 2 (selector 1008), 2:1ac8-end: a second source
 * file (2:0000 far-calls 2:1c08). Declarations copied from seg02.c. */
#include "game.h"

/* Measures the main window's client area (clipped to the screen) into
 * g_90ea x g_0010, sets the clip region g_0012, seeds rand and runs
 * fn_10_0000 with the window DC in g_13dc. */
/* 2:1ac8 */
int16_t fn_02_1ac8(void)
{
    int16_t r;
    RECT rc;

    main_dc = GetDC(main_window);
    GetClientRect(main_window, &rc);
    LO16(view_size) = rc.right < GetSystemMetrics(SM_CXSCREEN) ? rc.right : GetSystemMetrics(SM_CXSCREEN);
    client_height = rc.bottom < GetSystemMetrics(SM_CYSCREEN) ? rc.bottom : GetSystemMetrics(SM_CYSCREEN);
    HI16(view_size) = client_height - g_0a70;
    g_8e58 = 0;
    g_8e5a = client_height - 0x55;
    if (view_clip_rgn) {
        DeleteObject(view_clip_rgn);
        view_clip_rgn = 0;
    }
    view_clip_rgn = CreateRectRgn(0, 0, LO16(view_size), HI16(view_size));
    srand(GetCurrentTime());
    r = fn_10_0000();
    ReleaseDC(main_window, main_dc);
    main_dc = 0;
    return r;
}

/* 2:1b96 */
void fn_02_1b96(void)
{
    HPALETTE old = 0;

    main_dc = GetDC(main_window);
    if (game_palette) {
        old = SelectPalette(main_dc, game_palette, 0);
        RealizePalette(main_dc);
    }
    if (game_state == 1)
        fn_09_0c06();
    if (old)
        SelectPalette(main_dc, old, 0);
    ReleaseDC(main_window, main_dc);
    main_dc = 0;
}

/* Draws one game frame [inferred] into the window DC (the pop-up g_9460
 * when open), with debug traces of g_9646 ("iMainSmart") in mode 1. */
/* 2:1c08 */
void game_frame(void)
{
    HPALETTE pal = 0;
    char buf[20];
    HWND hwnd;

    if (game_state == 1) {
        debug_print("GameFrame 2 iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
    }
    hwnd = help_window ? help_window : main_window;
    if (g_13de) {
        fn_02_1d58();
        return;
    }
    g_968c = 1;
    main_dc = GetDC(hwnd);
    if (game_palette)
        pal = SelectPalette(main_dc, game_palette, 0);
    if (game_state == 1) {
        debug_print("GameFrame 3 iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
    }
    if (help_window)
        fn_17_60d8();
    else
        do_frame();
    if (game_state == 1) {
        debug_print("GameFrame 1 iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
    }
    if (pal)
        SelectPalette(main_dc, pal, 0);
    ReleaseDC(hwnd, main_dc);
    main_dc = 0;
    g_968c = 0;
}

/* 2:1d58 */
void fn_02_1d58(void)
{

    main_dc = GetDC(main_window);
    SelectClipRgn(main_dc, view_clip_rgn);
    fn_10_01fe();
    ReleaseDC(main_window, main_dc);
    main_dc = 0;
    if (view_clip_rgn) {
        DeleteObject(view_clip_rgn);
        view_clip_rgn = 0;
    }
    if (g_13de) {
        g_13de = 0;
        game_state = g_968e;
        if (fn_02_1ac8())
            fn_02_1b96();
    }
}
