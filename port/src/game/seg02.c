/* INSPACE.EXE segment 2 (selector 1008), 2:0000-1ac8 (one source file;
 * 2:1ac8-end is seg02b.c). */
#include "game.h"

int wnd_double_click_sizes(void);

/* The program's entry point (called by the C runtime start-up): sets up,
 * then runs the message loop; while the game runs (g_8f68, an inactive
 * modeless dialog g_0d1e, or g_9460) it polls with PeekMessage and calls
 * fn_02_1c08 when idle. Centres the cursor horizontally only, at the
 * bottom edge [sic]; passes an uninitialised 26-byte block to
 * fn_06_12b6 [sic]. */
/* 2:0000 */
int16_t WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR cmd, int16_t show)
{
    WNDCLASS s = {0};
    MSG msg;
    int16_t handled;
    HACCEL acc;
    char buf[20];
    (void)show;

    lstrcpy(app_name, "Inner Space");
    lstrcpy(command_line, cmd);
    change_case(command_line, 1);
    SetCursorPos(GetSystemMetrics(SM_CXSCREEN) / 2, GetSystemMetrics(SM_CYSCREEN));
    GetCursorPos((POINT *)&g_1d48);
    if (!init_instance(hInst, hPrev, s)) {
        free_dlls(0);
        return 0;
    }
    load_ctl3d();
    if (ctl3d_module) {
        ctl3d_register_proc(app_instance);
        ctl3d_auto_subclass_proc(app_instance);
    }
    check_command_line();
    g_1d3c = GetCurrentTime();
    acc = LoadAccelerators(lang_module, "MainAccel");
    handled = 0;
    while (g_0018) {
        if (game_active || (nav_window && !flow_interactive) || help_window) {
            g_0018 = 1;
            if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
                if (msg.message != WM_QUIT)
                    goto dispatch;
                break;
            }
            if (game_state == 1) {
                debug_print("GMAIN iMainSmart = ");
                int_to_str(main_ship, buf);
                debug_print(buf);
                debug_print("\n\r");
            }
            if (g_8f66 && (game_active || (nav_window && !flow_interactive) || help_window))
                game_frame();
            continue;
        } else {
            g_0018 = GetMessage(&msg, 0, 0, 0);
        }
dispatch:
        handled = 0;
        if (GetActiveWindow() == (uint16_t)main_window)
            handled = TranslateAccelerator(main_window, acc, &msg);
        if (!handled) {
            if (help_window && IsDialogMessage(help_window, &msg))
                continue;
            if (nav_window && IsDialogMessage(nav_window, &msg))
                continue;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    if (ctl3d_module)
        ctl3d_unregister_proc(app_instance);
    free_ctl3d();
    return msg.wParam;
}

/* 2:094c */
int16_t load_msg_string(UINT id)
{
    return LoadString(lang_module, id, msg_buf, 249);
}

/* 2:1a5a */
int16_t call_ctl3d_ctl_color_ex(int16_t a, int16_t b, int32_t c)
{
    return ctl3d_ctl_color_ex_proc(a, b, c);
}

/* 2:1a7a */
int16_t call_ctl3d_subclass_ctl(int16_t a)
{
    if (ctl3d_module)
        return ctl3d_subclass_ctl_proc(a);
    return 0;
}

/* 2:1a9e */
void free_ctl3d(void)
{

    if (ctl3d_module) {
        FreeLibrary(ctl3d_module);
        ctl3d_module = 0;
    }
}

/* 2:11c0 */
void main_on_move(void)
{
    if (!IsIconic(main_window)) {
        if (!full_screen)
            GetWindowRect(main_window, (RECT *)&main_window_rect);
        main_window_moved = 1;
    }
}

/* 2:084c */
void fn_02_084c(int16_t id)
{
    switch (id) {
    case 0x9fa:
        g_8f70 = g_8e5e = 0;
        break;
    case 0x9f0:
        g_8f70 = g_8e5e = 1;
        break;
    }
    g_90f8 = 1;
    g_1d40 = GetCurrentTime();
}

/* 2:09c4 */
void pause_game(void)
{
    char buf[80];

    g_0592 = 2;
    game_active = 0;
    LoadString(lang_module, 0x7fc, buf, 80);
    SetWindowText(main_window, buf);
}

/* 2:18b8 */
int16_t fn_02_18b8(int16_t a)
{
    int16_t v;
    int16_t r;

    v = a;
    if (!flow_interactive)
        v = 0;
    switch (game_state) {
    case 0:
    case 4:
    case 5:
        v = 0;
        break;
    }
    if (v == 0)
        r = 0x401;
    else
        r = 0x400;
    return r;
}

/* 2:0970 */
void fn_02_0970(void)
{
    if (!game_state && g_95b8 >= 4 && g_95b8 < 6)
        g_8f64 = 1;
    if (game_state == 6 || game_state == 8)
        g_8f64 = 1;
    if (g_8f64)
        fn_11_0afe();
    else
        g_8f64 = 1;
}

/* 2:134c */
void show_popup_menu(int16_t unused, POINT pt)
{
    HMENU hm;
    HMENU hs;
    (void)unused;

    hm = LoadMenu(lang_module, "PopupMenu");
    if (hm) {
        hs = GetSubMenu(hm, 0);
        ClientToScreen(main_window, &pt);
        TrackPopupMenu(hs, 0, pt.x, pt.y, 0, main_window, NULL);
        DestroyMenu(hm);
    }
}

/* 2:16a2 */
void load_main_menu(void)
{
    if (menu_bar_on)
        SetWindowWord(main_window, -12, 0);
    update_main_menu();
    if (main_menu)
        DestroyMenu(main_menu);
    if (play_mode)
        main_menu = LoadMenu(lang_module, MAKEINTRESOURCE(0x66));
    else
        main_menu = LoadMenu(lang_module, MAKEINTRESOURCE(0x65));
    if (menu_bar_on)
        SetMenu(main_window, main_menu);
}

/* Enables or greys the menu items (flags from fn_02_18b8) to match the
 * game state; the menu bar has one more popup when g_9134 is set. */
/* 2:170e */
void update_main_menu(void)
{
    HMENU m;
    UINT fl;
    int16_t n;
    int16_t i;
    int16_t cnt;
    int16_t base;

    if (menu_bar_on) {
        if (!play_mode)
            base = 0;
        else
            base = 1;
        fl = fn_02_18b8(g_95fa);
        m = GetSubMenu(main_menu, base + 1);
        n = GetMenuItemCount(m);
        for (i = 0; i < n; i++)
            EnableMenuItem(m, i, fl);
        m = GetSubMenu(main_menu, base + 3);
        EnableMenuItem(m, 1, fl);
        EnableMenuItem(m, 2, fl);
        for (i = cnt = 0; i < object_live_counts[2]; i++)
            if (g_52ec[i].f_18.a == 14 && g_52ec[i].f_18.b == main_ship) {
                cnt++;
                break;
            }
        fl = fn_02_18b8(cnt);
        m = GetSubMenu(main_menu, base + 2);
        n = GetMenuItemCount(m);
        for (i = 0; i < n; i++)
            EnableMenuItem(m, i, fl);
        fl = fn_02_18b8(g_91fc);
        EnableMenuItem(GetSubMenu(main_menu, base + 3), 3, fl);
        fl = fn_02_18b8(1);
        m = GetSubMenu(main_menu, 0);
        EnableMenuItem(m, 0, fl);
        EnableMenuItem(m, 3, fl);
        if (!flow_interactive) {
            m = GetSubMenu(main_menu, base);
            n = GetMenuItemCount(m);
            for (i = 0; i < n; i++)
                EnableMenuItem(m, i, fl);
        }
    }
}

/* 2:0a06 */
void unpause_game(void)
{
    BYTE ks[256];
    char buf[80];

    GetKeyboardState(ks);
    ks[VK_CONTROL] &= 0x7f;
    ks[VK_SHIFT] &= 0x7f;
    ks[VK_SPACE] &= 0x7f;
    ks[VK_MENU] &= 0x7f;
    ks[VK_CAPITAL] &= 0x7f;
    SetKeyboardState(ks);
    LoadString(lang_module, 0x921, buf, 80);
    SetWindowText(main_window, buf);
    game_active = 1;
}

/* 2:0fc4 */
void enter_full_screen(void)
{
    int32_t style;

    full_screen = 1;
    style = GetWindowLong(main_window, GWL_STYLE);
    style &= ~WS_OVERLAPPEDWINDOW;
    SetWindowLong(main_window, GWL_STYLE, style);
    MoveWindow(main_window, 0, 0, GetSystemMetrics(SM_CXSCREEN),
               GetSystemMetrics(SM_CYSCREEN), TRUE);
    if (get_ini_int("OnTop", 1))
        SetWindowPos(main_window, (HWND)-1, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
}

/* 2:190a */
void show_help(DWORD ctx)
{
    char path[130];
    int16_t cmd;

    if (ctx == 0)
        cmd = HELP_INDEX;
    else
        cmd = HELP_CONTEXT;
    lstrcpy(path, game_dir);
    GetPrivateProfileString(app_name, "Language", "", msg_buf, 5, ini_name);
    lstrcat(path, msg_buf);
    lstrcat(path, "_HELP.HLP");
    WinHelp(main_window, path, cmd, ctx);
}

/* 2:088e */
void open_help_window(void)
{
    int16_t x;
    char buf[80];

    if (info_window_210 && !help_window) {
        x = LO16(view_size) - 80;
        x = x < 640 ? 640 : x;
        x = x > 760 ? 760 : x;
        g_1dc8 = x + help_left;
        g_1dca = GetSystemMetrics(SM_CYCAPTION) + help_top + 345;
        play_music(-2, 0);
        LoadString(lang_module, 0x886, buf, 80);
        CreateWindow("IS_HELP", buf, WS_VISIBLE | WS_CAPTION | WS_SYSMENU,
                     help_left, help_top, x, GetSystemMetrics(SM_CYCAPTION) + 345,
                     main_window, 0, app_instance, NULL);
        SetWindowPos(help_window, (HWND)-1, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
    }
}

/* 2:1994 */
void load_ctl3d(void)
{
    char path[120];
    OFSTRUCT of;

    if (!ctl3d_module) {
        GetWindowsDirectory(path, 110);
        lstrcat(path, "\\CTL3D.DLL");
        if (OpenFile(path, &of, OF_EXIST) != HFILE_ERROR) {
            ctl3d_module = LoadLibrary(path);
            if (ctl3d_module) {
                ctl3d_register_proc = (void (*)(HINSTANCE))(void (*)(void))GetProcAddress(ctl3d_module, g_0078);
                ctl3d_auto_subclass_proc = (void (*)(HINSTANCE))(void (*)(void))GetProcAddress(ctl3d_module, g_007a);
                ctl3d_unregister_proc = (void (*)(HINSTANCE))(void (*)(void))GetProcAddress(ctl3d_module, g_007c);
                ctl3d_subclass_ctl_proc = (int16_t (*)(int16_t))(void (*)(void))GetProcAddress(ctl3d_module, g_007e);
                ctl3d_ctl_color_ex_proc = (int16_t (*)(int16_t, int16_t, int32_t))(void (*)(void))GetProcAddress(ctl3d_module, g_0080);
            }
        }
    }
}

/* Sets the play-view rectangle g_1d30 and its clip region g_0012; g_1d28
 * is a status strip [inferred]. */
/* 2:0ca4 */
void fn_02_0ca4(void)
{
    int16_t t;
    int16_t l;
    int16_t b;
    int16_t u;

    if (border_on) {
        u = (0x3a - LO16(view_size) % 0x3a) / 2;
        l = 0x4e - u;
        t = 0x4e;
        g_1d28.left = l;
        g_1d28.right = LO16(view_size) - l * 2;
        g_1d28.top = HI16(view_size) - 0x28;
        g_1d28.bottom = b = 20;
    } else {
        b = l = t = 0;
        g_1d28.left = 0;
        g_1d28.right = LO16(view_size);
        g_1d28.top = client_height - 0x69;
        g_1d28.bottom = 20;
    }
    if (play_mode)
        b += 20;
    if (view_clip_rgn) {
        DeleteObject(view_clip_rgn);
        view_clip_rgn = 0;
    }
    SetRect((RECT *)&g_1d30, l, t, LO16(view_size) - l, HI16(view_size) - b);
    view_clip_rgn = CreateRectRgn(g_1d30.left, g_1d30.top, g_1d30.right, g_1d30.bottom);
}

/* Re-measures the main window after a resize [inferred], clears the
 * play area and the bottom strip, and repaints. */
/* 2:0ba4 */
void fn_02_0ba4(void)
{
    RECT rc;

    g_1038 = 0;
    GetClientRect(main_window, &rc);
    LO16(view_size) = rc.right < GetSystemMetrics(SM_CXSCREEN) ? rc.right : GetSystemMetrics(SM_CXSCREEN);
    client_height = rc.bottom < GetSystemMetrics(SM_CYSCREEN) ? rc.bottom : GetSystemMetrics(SM_CYSCREEN);
    g_0a70 = 0x55;
    HI16(view_size) = client_height - 0x55;
    PatBlt(main_dc, object_records[14][main_ship].screen_pos.x - 20, object_records[14][main_ship].screen_pos.y - 20,
           object_records[14][main_ship].size + 40, object_records[14][main_ship].size + 40, BLACKNESS);
    center_main_ship();
    fn_07_1208();
    g_8e58 = 0;
    g_8e5a = client_height - 0x55;
    fn_02_0ca4();
    if (border_on)
        PatBlt(main_dc, g_1d28.left, g_1d28.top, g_1d28.right, g_1d28.bottom, BLACKNESS);
    else
        PatBlt(main_dc, 0, 0, LO16(view_size), HI16(view_size), BLACKNESS);
    PostMessage(main_window, WM_PAINT, 0, 0L);
}

/* Timer tick [inferred]: handles a pending g_001c request, wiggles the
 * mouse in attract mode every 20 s, and follows activation changes. */
/* 2:11f8 */
void main_on_timer(void)
{
    HWND act;
    HTASK task;

    if (g_001c) {
        main_window_moved = g_001c = 0;
        if (g_8f6e)
            PostMessage(main_window, 0x8e2, 0, 0L);
        PostMessage(main_window, 0x914, 0, 0L);
        g_001e = 1;
        return;
    }
    if (!flow_interactive && GetCurrentTime() > g_1d44 + 20000 &&
        GetCurrentTime() > g_1d3c + 10000) {
        g_1d44 = GetCurrentTime();
        if (++g_8f62 > 2)
            g_8f62 = 0;
        SetCursorPos(g_1d48 + g_8f62 - 1, g_1d4a);
    }
    if (g_8f66) {
        act = GetActiveWindow();
        task = GetWindowTask(main_window);
        if (GetWindowTask(act) != task) {
            if (g_8e5c)
                sound_focus_lost();
        } else if (!g_8e5c && !IsIconic(main_window))
            sound_focus_back();
        if (act != (uint16_t)main_window && act != graphics_wait_dialog && act != nav_window) {
            if (game_active)
                pause_game();
        } else if (!game_active && !IsIconic(main_window))
            unpause_game();
    }
}

/* Click at (x, y) on the bottom panel [inferred]: three buttons set
 * g_93c6 (6, 2, 5) and call fn_02_088e; else, with g_001e set, restores
 * the normal window frame or calls fn_02_0fc4. */
/* 2:1046 */
void fn_02_1046(int16_t x, int16_t y)
{
    LONG style;
    POINT pt;
    RECT rc;

    pt.x = x;
    pt.y = y;
    SetRect(&rc, LO16(view_size) / 2 - 43, g_8e5a + 7, LO16(view_size) / 2 + 43, client_height - 3);
    if (info_window_210 && PtInRect(&rc, pt)) {
        play_sound(0x6e);
        play_sound(0x13);
        g_93c6 = 6;
        open_help_window();
        return;
    }
    SetRect(&rc, g_93c0, g_8e5a + 24, g_93c0 + 84, client_height - 2);
    if (info_window_210 && PtInRect(&rc, pt)) {
        g_93c6 = 2;
        open_help_window();
        return;
    }
    SetRect(&rc, 0, g_8e5a + 5, g_93ba - 1, client_height - 2);
    if (info_window_210 && PtInRect(&rc, pt)) {
        play_sound(0x6e);
        play_sound(0x13);
        g_93c6 = 5;
        open_help_window();
        return;
    }
    if (g_001e && wnd_double_click_sizes()) {
        if (full_screen) {
            style = GetWindowLong(main_window, GWL_STYLE);
            style |= WS_OVERLAPPEDWINDOW;
            SetWindowLong(main_window, GWL_STYLE, style);
            SetWindowPos(main_window, (HWND)-2, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
            PostMessage(main_window, WM_SYSCOMMAND, SC_RESTORE, 0L);
            full_screen = 0;
        } else
            enter_full_screen();
    }
}

/* Sizes the play area to the window (or, maximised without a full-screen
 * window, to the screen) [inferred]. */
/* 2:0a74 */
void main_on_size(UINT type, LPARAM lp)
{
    int16_t h;
    int16_t w;
    RECT r;
    (void)type;

    if (IsIconic(main_window))
        return;
    GetWindowRect(main_window, &r);
    w = r.right - r.left;
    h = r.bottom - r.top;
    if (full_screen && (r.left != 0 || r.top != 0 || GetSystemMetrics(SM_CXSCREEN) != w
                   || GetSystemMetrics(SM_CYSCREEN) != h)) {
        MoveWindow(main_window, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), 1);
    } else {
        LO16(view_size) = (uint16_t)GetSystemMetrics(SM_CXSCREEN) < LOWORD(lp) ? GetSystemMetrics(SM_CXSCREEN) : LOWORD(lp);
        client_height = HI16(view_size) = (uint16_t)GetSystemMetrics(SM_CYSCREEN) < HIWORD(lp) ? GetSystemMetrics(SM_CYSCREEN) : HIWORD(lp);
        HI16(view_size) -= g_0a70;
    }
    g_8e58 = 0;
    g_8e5a = client_height - 0x55;
    fn_02_0ca4();
    g_8f76 = g_8f78;
    if (g_001e)
        g_8f64 = 1;
    if (!full_screen) {
        main_window_moved = 1;
        GetWindowRect(main_window, (RECT *)&main_window_rect);
    }
    if (subgame_active && game_state == 1)
        fn_18_270e(LO16(view_size), client_height);
}

/* WM_SYSCOMMAND handler [inferred]: 0x60 toggles the menu bar (system menu
 * item), 0xc0 posts a command, SC_CLOSE asks to quit (fn_10_82a2(5)).
 * Returns 0 when handled, 1 to pass it on; the 0x60 case returns no value
 * [sic]. */
/* 2:0d78 */
int16_t main_on_syscommand(UINT wParam)
{
    DWORD t;
    UINT cmd;
    char buf[80];
    int16_t r;
    HMENU hm;

    switch (cmd = wParam & 0xfff0) {
    case SC_CLOSE:
        play_sound(0x6e);
        play_sound(rand() % 3 + 11);
        t = GetCurrentTime() + 450;
        do
            { }
        while (GetCurrentTime() < t);
        play_sound_at(0x50, 0, 0, 0);
        g_001a = 1;
        r = run_ispace_dialog(5);
        if (r) {
            if (r == 1) {
                if (registration_state == 0 || registration_state == 1) {
                    game_state = 9;
                    run_ispace_dialog(12);
                }
                fn_10_87de();
                DestroyWindow(main_window);
            }
            if (r == 0x251) {
                if (game_state == 2)
                    fn_10_8568(-1);
                else
                    fn_10_8568(1);
            }
        } else
            g_001a = 0;
        return 0;
    case SC_MINIMIZE:
        pause_game();
        /* fall through */
    default:
        return 1;
    case SC_MAXIMIZE:
        if (g_001e)
            enter_full_screen();
        return 1;
    case SC_RESTORE:
        MoveWindow(main_window, main_window_rect.left, main_window_rect.top, main_window_rect.right - main_window_rect.left,
                   main_window_rect.bottom - main_window_rect.top, game_active = 1);
        if (!g_0014) {
            g_0014 = GetSystemMenu(main_window, 0);
            AppendMenu(g_0014, MF_SEPARATOR, 0, 0L);
            LoadString(lang_module, 0x888, buf, 80);
            AppendMenu(g_0014, 0, 0x60, buf);
            if (menu_bar_on)
                CheckMenuItem(g_0014, 0x60, MF_CHECKED);
            DrawMenuBar(main_window);
        }
        if (full_screen)
            enter_full_screen();
        if (g_8f66) {
            LoadString(lang_module, 0x921, buf, 80);
            SetWindowText(main_window, buf);
        }
        return 1;
    case 0x60:
        hm = GetSystemMenu(main_window, 0);
        if ((menu_bar_on = !menu_bar_on)) {
            SetWindowWord(main_window, GWW_ID, main_menu);
            CheckMenuItem(hm, 0x60, MF_CHECKED);
        } else {
            SetWindowWord(main_window, GWW_ID, 0);
            CheckMenuItem(hm, 0x60, MF_UNCHECKED);
        }
        DrawMenuBar(main_window);
        break;
    case 0xc0:
        PostMessage(main_window, WM_COMMAND, 0xc0, 0L);
        return 0;
    }
    return 0;
}

/* WM_COMMAND handler [inferred]: menu and accelerator ids are mostly
 * re-posted as key messages (WM_KEYUP 0x101, or the game's 0x99b/0x99e). */
/* 2:13b2 */
void main_on_command(UINT id, LPARAM lParam)
{
    int32_t l;
    (void)lParam;

    switch (id) {
    case 0x74:
    case 0x1eb:
        PostMessage(main_window, 0x99b, 0x49, 0L);
        break;
    case 0x191:
        PostMessage(main_window, 0x99b, 0x6b, 0L);
        break;
    case 0x19b:
        PostMessage(main_window, 0x99b, 0x6d, 0L);
        break;
    case 0x75:
        PostMessage(main_window, WM_KEYUP, 0x57, 0L);
        break;
    case 0x76:
    case 0x1d7:
        PostMessage(main_window, 0x99b, 0x52, 0L);
        break;
    case 0x1b9:
        PostMessage(main_window, 0x99b, 0x41, 0L);
        break;
    case 0x1c3:
        PostMessage(main_window, 0x99b, 0x48, 0L);
        break;
    case 0x1cd:
        PostMessage(main_window, 0x99b, 0x45, 0L);
        break;
    case 0x1e1:
        PostMessage(main_window, 0x99b, 0x57, 0L);
        break;
    case 0x7c:
        PostMessage(main_window, 0x99e, 0x51, 0L);
        break;
    case 0x7d:
        PostMessage(main_window, 0x99e, 0x41, 0L);
        break;
    case 0x7e:
        PostMessage(main_window, 0x99e, 0x44, 0L);
        break;
    case 0x7f:
        PostMessage(main_window, 0x99e, 0x47, 0L);
        break;
    case 0x80:
        PostMessage(main_window, 0x99e, 0x53, 0L);
        break;
    case 0x81:
        PostMessage(main_window, 0x99e, 0x45, 0L);
        break;
    case 0x82:
        PostMessage(main_window, 0x99e, 0x48, 0L);
        break;
    case 0x73:
        PostMessage(main_window, 0x99e, 0x46, 0L);
        break;
    case 0x19c:
        if (full_screen) {
            l = GetWindowLong(main_window, GWL_STYLE);
            SetWindowLong(main_window, GWL_STYLE, l |= WS_OVERLAPPEDWINDOW);
        }
        PostMessage(main_window, WM_SYSCOMMAND, SC_MINIMIZE, 0L);
        break;
    case 0xe0:
        PostMessage(main_window, 0x8e2, 0, 0L);
        break;
    case 0x68:
    case 0xc0:
        fn_10_7f18();
        break;
    case 0x67:
        PostMessage(main_window, WM_KEYUP, 0x1b, 0L);
        break;
    case 0x69:
        PostMessage(main_window, WM_KEYUP, 0x7b, 0L);
        break;
    case 0x6a:
    case 0xb0:
        PostMessage(main_window, WM_SYSCOMMAND, SC_CLOSE, 0L);
        break;
    case 0x6b:
    case 0x1a6:
        if (game_state == 1)
            fn_10_8568(2);
        else if (game_state == 2)
            fn_10_8568(0);
        break;
    case 0x6c:
        PostMessage(main_window, WM_KEYUP, 0x51, 0L);
        break;
    case 0x6d:
        PostMessage(main_window, WM_KEYUP, 0x41, 0L);
        break;
    case 0x6e:
        PostMessage(main_window, WM_KEYUP, 0x44, 0L);
        break;
    case 0x6f:
        PostMessage(main_window, WM_KEYUP, 0x47, 0L);
        break;
    case 0x70:
        PostMessage(main_window, WM_KEYUP, 0x53, 0L);
        break;
    case 0x71:
        PostMessage(main_window, WM_KEYUP, 0x45, 0L);
        break;
    case 0xf0:
        if (info_window_210) {
            g_93c6 = 4;
            open_help_window();
        } else
            show_help(0L);
        break;
    case 0xca:
    case 0x100:
        show_help(0L);
        break;
    case 0xc9:
        show_help(0x1cL);
        break;
    case 0xcb:
        show_help(5L);
        break;
    case 0x77:
        g_93c6 = 4;
        open_help_window();
        break;
    case 0x78:
        g_93c6 = 5;
        open_help_window();
        break;
    case 0x79:
        g_93c6 = 6;
        open_help_window();
        break;
    case 0x7a:
        g_93c6 = 1;
        open_help_window();
        break;
    case 0x7b:
        g_93c6 = 0;
        open_help_window();
        break;
    }
}

/* The main window procedure [inferred]. With g_90f4 == 1 it traces every
 * message to the debugger ("WndProc iMainSmart = "). */
/* 2:0224 */
LONG main_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    int16_t r;
    MINMAXINFO *mm;
    HPALETTE old = 0;
    char buf[30];
    int16_t flag;

    if (game_state == 1) {
        debug_print("WndProc iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print(": Message is ");
        int_to_str(msg, buf);
        debug_print(buf);
        debug_print("\n\r");
    }
    switch (msg) {
    case WM_CREATE:
        main_window = hwnd;
        main_on_create();
        g_001c = 1;
        break;
    case WM_GETMINMAXINFO:
        mm = (MINMAXINFO *)lParam;
        if (g_0022) {
            mm->ptMinTrackSize.x = 600;
            mm->ptMinTrackSize.y = 400;
        } else {
            RECT rc;

            GetWindowRect(main_window, &rc);
            mm->ptMinTrackSize.x = mm->ptMaxTrackSize.x = rc.right - rc.left;
            mm->ptMinTrackSize.y = mm->ptMaxTrackSize.y = rc.bottom - rc.top;
        }
        break;
    case WM_SIZE:
        main_on_size(wParam, lParam);
        /* fall through */
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    case 0x9cf:
        destroy_game_palette();
        main_dc = GetDC(main_window);
        create_game_palette();
        old = SelectPalette(main_dc, game_palette, 0);
        select_palette_sets(0x20008L);
        SelectPalette(main_dc, old, 0);
        ReleaseDC(main_window, main_dc);
        PostMessage(main_window, 0x9d0, main_dc = 0, 0L);   /* g_13dc is an HDC */
        break;
    case 0x9d0:
        g_8f66 = 1;
        fn_06_1b3c();
        break;
    case 0xa04:
        play_music(wParam, 0);
        break;
    case 0x9f0:
    case 0x9fa:
        fn_02_084c(msg);
        break;
    case 0x9a0:
        open_watch_window();
        break;
    case 0x9a5:
        load_main_menu();
        break;
    case 0x9aa:
        if (icon_window) {
            icon_window_on = 0;
            close_icon_window();
        } else {
            icon_window_on = 1;
            open_icon_window();
        }
        break;
    case 0x9b4:
        if (smart_window) {
            smart_window_on = 0;
            close_smart_window();
        } else {
            smart_window_on = 1;
            open_smart_window();
        }
        break;
    case 0x991:
        play_sound(0x6e);
        play_sound(0x13);
        r = run_ispace_dialog(7);
        if (r) {
            if (r == 0x251)
                fn_10_8568(3);
            g_8f6c = 1;
        }
        break;
    case WM_PALETTECHANGED:
        if (game_palette && wParam != hwnd) {
            HDC hdc;
            HPALETTE op = 0;

            hdc = GetDC(hwnd);
            op = SelectPalette(hdc, game_palette, 0);
            RealizePalette(hdc);
            UpdateColors(hdc);
            if (op)
                SelectPalette(hdc, op, 0);
            ReleaseDC(hwnd, hdc);
            hdc = 0;
        }
        break;
    case WM_QUERYNEWPALETTE:
        if (game_palette) {
            HDC hdc;
            HPALETTE op = 0;

            hdc = GetDC(hwnd);
            op = SelectPalette(hdc, game_palette, 0);
            RealizePalette(hdc);
            InvalidateRect(hwnd, NULL, 1);
            UpdateWindow(hwnd);
            if (op)
                SelectPalette(hdc, op, 0);
            ReleaseDC(hwnd, hdc);
            hdc = 0;
            return 1L;
        }
        break;
    case WM_SYSCOMMAND:
        if (main_on_syscommand(wParam))
            return DefWindowProc(hwnd, msg, wParam, lParam);
        break;
    case WM_COMMAND:
        if (g_1212)
            main_on_command(wParam, lParam);
        break;
    case WM_LBUTTONDBLCLK:
        if (g_1212 && g_0022)
            fn_02_1046(LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_LBUTTONDOWN:
        fn_16_638a(wParam, lParam, 0);
        break;
    case WM_RBUTTONDOWN:
        if (g_1212)
            show_popup_menu(main_window, MAKEPOINT(lParam));
        break;
    case WM_VSCROLL:
        fn_11_7798(wParam, lParam);
        break;
    case WM_MOUSEMOVE:
        flag = 0;
        if (g_8e5e) {
            int16_t dx;
            int16_t dy;

            dx = abs_int16(g_1d48 - LOWORD(lParam));
            dy = abs_int16(g_1d4a - HIWORD(lParam));
            if (dx > 6 || (dy > 6 && dx > 2))
                flag = 1;
            if (g_0d24)
                flag = 0;
        }
        if (!flag)
            return DefWindowProc(hwnd, msg, wParam, lParam);
        /* fall through */
    case WM_KEYDOWN:
    case WM_KEYUP:
    case 0x3a0:
    case 0x3b5:
    case 0x3b7:
    case 0x99b:
    case 0x99e:
    case 0x9c5:
        if (g_90f8 && g_8e5e) {
            if (GetCurrentTime() > g_1d3c + 4000)
                DestroyWindow(main_window);
            break;
        }
        if (!g_1212 || !game_active || g_3b94 > now_ms)
            break;
        if (g_968c) {    /* not volatile here */
            fn_11_6aa8(g_8e62 = msg, wParam, lParam);
            break;
        }
        g_8e60 = 1;
        g_8e62 = msg;
        g_8e64 = wParam;
        g_1d38 = lParam;
        game_frame();
        break;
    case 0x978:
        fn_02_0970();
        break;
    case WM_PAINT:
        if (g_001e) {
            if (game_state == 1 || game_state == 7)
                fn_02_0970();
            else
                PostMessage(main_window, 0x978, 0, 0L);
        }
        return DefWindowProc(hwnd, msg, wParam, lParam);
    case 0x914:
        ShowWindow(main_window, SW_SHOWNORMAL);
        SetActiveWindow(main_window);
        break;
    case WM_SETFOCUS:
        if (IsIconic(main_window) == 0 && game_active == 0)
            unpause_game();
        break;
    case WM_TIMER:
        main_on_timer();
        break;
    case WM_MOVE:
        main_on_move();
        return 0L;
    case WM_ENDSESSION:
        if (wParam)
            shut_down();
        return DefWindowProc(hwnd, msg, wParam, lParam);
    case WM_DESTROY:
        shut_down();
        PostQuitMessage(0);
        break;
    }
    if (game_state == 1) {
        debug_print("WndProc 2 iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
    }
    return 0L;
}
