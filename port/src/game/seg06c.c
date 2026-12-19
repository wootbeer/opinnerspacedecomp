/* INSPACE.EXE segment 6 (selector 1028): 6:12b6-6:1c72, one source file. */
#include "game.h"

HBRUSH theme_face_brush(void);

/* Program initialisation: single-instance check, timers, window classes,
 * display capabilities. wc is a by-value parameter used as a local; WinMain
 * passes an uninitialised block [sic]. */
/* 6:12b6 */
int16_t init_instance(HINSTANCE hInst, HINSTANCE hPrev, WNDCLASS wc)
{
    int16_t i;
    int16_t bits;
    int16_t planes;
    int16_t res;
    HDC dc;
    TIMECAPS tc;
    char exe[120];
    char ver[80];
    char text[140];
    char title[30];

    if (hPrev) {
        GetInstanceData(hPrev, (BYTE *)&main_window, 2);
        if (IsWindow(main_window)) {
            check_command_line();
            PostMessage(main_window, WM_SYSCOMMAND, SC_MAXIMIZE, 0L);
        } else
            MessageBox(g_90fc, "Another version of game already running.", app_name, MB_ICONEXCLAMATION);
        return 0;
    }
    GetModuleFileName(hInst, exe, 99);
    if (exe[0] < 123 && exe[0] > 96)
        exe[0] -= 32;
    g_912e = 0;
    if (timeGetDevCaps(&tc, 4) == 0 && tc.wPeriodMin < 3)
        g_912e = 1;
    for (i = 40; i >= 8 && !SetMessageQueue(i); i--)
        { }
    if (i < 16) {
        MessageBox(g_90fc, "Insufficient memory to run game!", app_name, MB_ICONEXCLAMATION);
        return 0;
    }
    if (!SetTimer(g_90fc, 1, 1000, NULL)) {
        MessageBox(g_90fc, "All timers used. Can't run game.", app_name, MB_ICONEXCLAMATION);
        return 0;
    }
    KillTimer(main_window, 1);
    app_instance = hInst;
    if (!read_ini_paths(exe))
        return 0;
    if (!load_dlls()) {
        free_dlls(1);
        return 0;
    }
    if (check_registration(1) == -10)
        return 0;
    ini_ignore_res = GetPrivateProfileInt(app_name, "IgnoreRes", 0, ini_name);
    if ((res = GetFreeSystemResources(GFSR_GDIRESOURCES)) < 30) {
        format_string(text, 0xbe2, 0, res);
        format_string(title, 0x9ed, 0);
        if ((i = MessageBox(main_window, text, title, MB_YESNO | MB_ICONEXCLAMATION)) == IDYES)
            return 0;
    }
    if (!alloc_object_records())
        return 0;
    read_window_layout();

    wc.style = 0x300b;
    wc.lpfnWndProc = main_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, "GAME");
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = app_name;
    if (!RegisterClass(&wc))
        return 0;

    wc.style = 3;
    wc.lpfnWndProc = watch_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, "GAME");
    wc.hCursor = 0;
    wc.hbrBackground = GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "IS_WATCH";
    if (!RegisterClass(&wc))
        return 0;

    wc.style = 3;
    wc.lpfnWndProc = icon_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, "GAME");
    wc.hCursor = 0;
    wc.hbrBackground = GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "IS_ICON";
    if (!RegisterClass(&wc))
        return 0;

    wc.style = 3;
    wc.lpfnWndProc = smart_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, "GAME");
    wc.hCursor = 0;
    wc.hbrBackground = GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "IS_SMART";
    if (!RegisterClass(&wc))
        return 0;

    wc.style = 0xb;
    wc.lpfnWndProc = nav_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, "GAME");
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = theme_face_brush();
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "IS_NAV";
    if (!RegisterClass(&wc))
        return 0;

    wc.style = 3;
    wc.lpfnWndProc = help_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, "GAME");
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "IS_HELP";
    if (!RegisterClass(&wc))
        return 0;

    wc.style = 0xb;
    wc.lpfnWndProc = info_wnd_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = 0;
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "IS_INFO";
    if (!RegisterClass(&wc))
        return 0;

    dc = CreateDC("DISPLAY", NULL, NULL, NULL);
    screen_horzres = GetDeviceCaps(dc, HORZRES);
    screen_vertres = GetDeviceCaps(dc, VERTRES);
    bits = GetDeviceCaps(dc, BITSPIXEL);
    planes = GetDeviceCaps(dc, PLANES);
    color_bits = max(planes, bits);
    if (color_bits >= 8)
        colors_256 = 1;
    else
        colors_256 = 0;
    g_90f2 = (GetDeviceCaps(dc, 94) & 1) != 0;
    DeleteDC(dc);
    create_main_window();
    LoadString(lang_module, 0xb54, g_94e4, 40);
    LoadString(lang_module, 0xb55, g_94fa, 40);
    LoadString(lang_module, 0xb56, ver, 10);
    if (ver[0] == '2')
        g_967a = 1;
    else
        g_967a = 0;
    return 1;
}

/* 6:1b3c */
void fn_06_1b3c(void)
{
    if (g_8f66 && fn_02_1ac8())
        fn_02_1b96();
}

/* Creates the main window [inferred]. */
/* 6:17e0 */
void create_main_window(void)
{
    HMENU menu;
    char title[40];
    int16_t h;
    int16_t w;
    int16_t y;
    int16_t x;
    DWORD style;

    main_menu = LoadMenu(lang_module, MAKEINTRESOURCE(0x65));
    if (menu_bar_on)
        menu = main_menu;
    else
        menu = 0;
    style = WS_POPUP;
    if (!full_screen) {
        style = WS_POPUP | WS_OVERLAPPEDWINDOW;
        x = main_window_rect.left;
        w = main_window_rect.right - x;
        y = main_window_rect.top;
        h = main_window_rect.bottom - y;
    } else {
        x = y = 0;
        w = GetSystemMetrics(SM_CXSCREEN);
        h = GetSystemMetrics(SM_CYSCREEN);
    }
    if (!registration_state)
        LoadString(lang_module, 0x922, title, 40);
    else
        LoadString(lang_module, 0x921, title, 40);
    CreateWindow(app_name, title, style, x, y, w, h, 0, menu, app_instance, NULL);
    if (full_screen && get_ini_int("OnTop", 1))
        SetWindowPos(main_window, (HWND)-1, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
}

/* 6:18e0 */
void main_on_create(void)
{
    fn_06_190c();
    shut_down_done = game_state = 0;
    PostMessage(main_window, 0x9cf, 0, 0L);
}

/* The label (no goto) resets CL's register tracking: the game stores the
 * 0 and pushes the zeros as immediates; the dead store `height = 14`
 * gives `mov ax,14; push ax`. */
/* 6:190c */
void fn_06_190c(void)
{
    int16_t height;
    HPALETTE old = 0;
    (void)height;

    main_dc = GetDC(main_window);
    create_game_palette();
    old = SelectPalette(main_dc, game_palette, 0);
    select_palette_sets(MAKELONG(-1000, 2));
    SelectPalette(main_dc, old, 0);
    ReleaseDC(main_window, main_dc);
    main_dc = 0;
    height = 14;
    arial_font = CreateFont(14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, PROOF_QUALITY,
                        VARIABLE_PITCH | FF_SWISS, "Arial");
    g_912c = load_dll_bitmap("ALPHABET");
    fn_06_02ca();
    if (!start_main_timer())
        PostQuitMessage(0);
}

/* 6:19bc */
void shut_down(void)
{

    if (!shut_down_done) {
        shut_down_done = 1;
        fn_06_2ebc();
        fn_02_1d58();
        fn_10_022e(1);
        if (view_clip_rgn) {
            DeleteObject(view_clip_rgn);
            view_clip_rgn = 0;
        }
        if (main_window)
            SetMenu(main_window, 0);
        if (main_menu) {
            DestroyMenu(main_menu);
            main_menu = 0;
        }
        fn_10_0330();
        write_window_layout();
        KillTimer(main_window, 1);
        if (arial_font) {
            DeleteObject(arial_font);
            arial_font = 0;
        }
        destroy_game_palette();
        free_dlls(0);
    }
}

/* 6:1b62 */
int16_t alloc_object_records(void)
{
    int16_t i;

    for (i = 0; i <= 14; i++) {
        if ((object_record_handles[i] = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 10 * (int32_t)sizeof *object_records[0])) == 0)
            return 0;
        if ((object_records[i] = GlobalLock(object_record_handles[i])) == 0) {
            GlobalFree(object_record_handles[i]);
            return 0;
        }
    }
    dir_record_count = 0;
    if ((g_912a = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 8L)) == 0)
        return 0;
    if ((joystick_reading = GlobalLock(g_912a)) == 0) {
        GlobalFree(g_912a);
        return 0;
    }
    return 1;
}

/* 6:1c0c */
int16_t check_command_line(void)
{
    g_90f8 = 0;
    if (lstrcmp(command_line, "DEMO") == 0) {
        g_90f8 = 1;
        PostMessage(main_window, 0x9f0, 0, 0L);
    }
    if (lstrcmp(command_line, "PLAY") == 0) {
        g_90f8 = 1;
        PostMessage(main_window, 0x9fa, 0, 0L);
    }
    return g_90f8;
}

/* Appends three digits to s, as '0' plus each value [inferred]. */

/* Nonzero when size bytes can be allocated, after compacting and
 * trying in 15000-byte blocks [inferred]. */
/* 6:1a68 */
int16_t fn_06_1a68(DWORD size)
{
    int16_t i;
    int16_t j;
    int16_t n;
    HGLOBAL h[20];

    for (i = 0; i < 10; i++)
        h[i] = 0;
    if ((h[0] = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, size)) != 0) {
        GlobalFree(h[0]);
        return 1;
    }
    GlobalCompact(-1L);
    GlobalCompact(0L);
    n = (int16_t)(size / 15000);
    if (n > 20)
        n = 20;
    for (i = 0; i < n; i++)
        if ((h[i] = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 15000L)) == 0)
            break;
    for (j = 0; j < n; j++)
        if (h[j])
            GlobalFree(h[j]);
    if (i == n)
        return 1;
    return 0;
}
