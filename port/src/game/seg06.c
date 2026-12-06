/* INSPACE.EXE segment 6 (selector 1028): 6:0000-6:12b6, one source file
 * (6:12b6-6:1c72 is in seg06c.c, 6:1c72-6:5d58 in seg06d.c, the rest,
 * compiled with /G2, in seg06b.c). */
#include "game.h"

/* Reads the window layout settings from the INI file [inferred]. */
/* 6:0000 */
void read_window_layout(void)
{
    int16_t d;
    int16_t h;
    int16_t w;

    full_screen = get_ini_int("Full", 1);
    main_window_rect.left = GetPrivateProfileInt(app_name, "ShowLeft", 0, ini_name);
    main_window_rect.top = GetPrivateProfileInt(app_name, "ShowTop", 0, ini_name);
    main_window_rect.right = GetPrivateProfileInt(app_name, "ShowRight", 0, ini_name);
    main_window_rect.bottom = GetPrivateProfileInt(app_name, "ShowBottom", 0, ini_name);
    if (main_window_rect.right <= 0) {
        w = (int16_t)(GetSystemMetrics(SM_CXSCREEN) * 4) / 5;
        h = (int16_t)(GetSystemMetrics(SM_CYSCREEN) * 4) / 5;
        main_window_rect.left = (int16_t)(GetSystemMetrics(SM_CXSCREEN) - w) / 2;
        main_window_rect.top = (int16_t)(GetSystemMetrics(SM_CYSCREEN) - h) / 2;
        main_window_rect.right = w + main_window_rect.left;
        main_window_rect.bottom = h + main_window_rect.top;
    }
    if ((d = GetSystemMetrics(SM_CXSCREEN) - main_window_rect.right) < 0) {
        main_window_rect.right += d;
        main_window_rect.left += d;
    }
    if ((d = GetSystemMetrics(SM_CYSCREEN) - main_window_rect.bottom) < 0) {
        main_window_rect.bottom += d;
        main_window_rect.bottom += d;
    }
    icon_window_on = GetPrivateProfileInt(app_name, "IconWnd", 1, ini_name);
    icon_half_scale = GetPrivateProfileInt(app_name, "VScale", 0, ini_name);
    smart_window_on = GetPrivateProfileInt(app_name, "SmWnd", 0, ini_name);
    smart_half_scale = GetPrivateProfileInt(app_name, "SScale", 0, ini_name);
    ini_show_launch = GetPrivateProfileInt(app_name, "ShowLaunch", 2, ini_name);
    menu_bar_on = GetPrivateProfileInt(app_name, "Menu", 0, ini_name);
    radar_left = GetPrivateProfileInt(app_name, "RadarLeft", 0, ini_name);
    radar_top = GetPrivateProfileInt(app_name, "RadarTop", 0, ini_name);
    watch_left = GetPrivateProfileInt(app_name, "WatchLeft", 0, ini_name);
    watch_top = GetPrivateProfileInt(app_name, "WatchTop", 0, ini_name);
    watch_right = GetPrivateProfileInt(app_name, "WatchRight", watch_left + 280, ini_name);
    icon_window_rect.left = GetPrivateProfileInt(app_name, "IconLeft", GetSystemMetrics(SM_CXSCREEN) - 48, ini_name);
    if ((int16_t)(GetSystemMetrics(SM_CXSCREEN) - 10) < icon_window_rect.left)
        icon_window_rect.left = GetSystemMetrics(SM_CXSCREEN) - 10;
    icon_window_rect.top = GetPrivateProfileInt(app_name, "IconTop", 0, ini_name);
    smart_left = GetPrivateProfileInt(app_name, "SmLeft", 0, ini_name);
    if ((int16_t)(GetSystemMetrics(SM_CXSCREEN) - 10) < smart_left)
        smart_left = GetSystemMetrics(SM_CXSCREEN) - 10;
    smart_top = GetPrivateProfileInt(app_name, "SmTop", 0, ini_name);
    help_left = GetPrivateProfileInt(app_name, "HelpLeft", 0, ini_name);
    help_top = GetPrivateProfileInt(app_name, "HelpTop", 0, ini_name);
}

/* Writes the window layout settings that changed to the INI file
 * [inferred]. */
/* 6:033e */
void write_window_layout(void)
{
    char buf[12];

    SetCursor(LoadCursor(0, IDC_WAIT));
    int_to_str(full_screen, buf);
    WritePrivateProfileString(app_name, "Full", buf, ini_name);
    int_to_str(menu_bar_on, buf);
    WritePrivateProfileString(app_name, "Menu", buf, ini_name);
    if (g_012a) {
        int_to_str(radar_left, buf);
        WritePrivateProfileString(app_name, "RadarLeft", buf, ini_name);
        int_to_str(radar_top, buf);
        WritePrivateProfileString(app_name, "RadarTop", buf, ini_name);
    }
    if (watch_window_moved) {
        int_to_str(watch_left, buf);
        WritePrivateProfileString(app_name, "WatchLeft", buf, ini_name);
        int_to_str(watch_right, buf);
        WritePrivateProfileString(app_name, "WatchRight", buf, ini_name);
        int_to_str(watch_top, buf);
        WritePrivateProfileString(app_name, "WatchTop", buf, ini_name);
    }
    int_to_str(icon_window_on, buf);
    WritePrivateProfileString(app_name, "IconWnd", buf, ini_name);
    int_to_str(icon_half_scale, buf);
    WritePrivateProfileString(app_name, "VScale", buf, ini_name);
    int_to_str(smart_window_on, buf);
    WritePrivateProfileString(app_name, "SmWnd", buf, ini_name);
    int_to_str(smart_half_scale, buf);
    WritePrivateProfileString(app_name, "SScale", buf, ini_name);
    if (icon_window_moved) {
        int_to_str(icon_window_rect.left, buf);
        WritePrivateProfileString(app_name, "IconLeft", buf, ini_name);
        int_to_str(icon_window_rect.top, buf);
        WritePrivateProfileString(app_name, "IconTop", buf, ini_name);
    }
    if (smart_window_moved) {
        int_to_str(smart_left, buf);
        WritePrivateProfileString(app_name, "SmLeft", buf, ini_name);
        int_to_str(smart_top, buf);
        WritePrivateProfileString(app_name, "SmTop", buf, ini_name);
    }
    if (help_window_moved) {
        int_to_str(help_left, buf);
        WritePrivateProfileString(app_name, "HelpLeft", buf, ini_name);
        int_to_str(help_top, buf);
        WritePrivateProfileString(app_name, "HelpTop", buf, ini_name);
    }
    if (main_window_moved) {
        int_to_str(main_window_rect.left, buf);
        WritePrivateProfileString(app_name, "ShowLeft", buf, ini_name);
        int_to_str(main_window_rect.right, buf);
        WritePrivateProfileString(app_name, "ShowRight", buf, ini_name);
        int_to_str(main_window_rect.top, buf);
        WritePrivateProfileString(app_name, "ShowTop", buf, ini_name);
        int_to_str(main_window_rect.bottom, buf);
        WritePrivateProfileString(app_name, "ShowBottom", buf, ini_name);
    }
    SetCursor(LoadCursor(0, IDC_ARROW));
    smart_window_moved = icon_window_moved = watch_window_moved = g_012a = g_012c = main_window_moved = help_window_moved = 0;
}

/* 6:02ca */
void fn_06_02ca(void)
{
    SetClassWord(main_window, GCW_HICON, LoadIcon(app_instance, "GAME"));
    ini_aux = GetPrivateProfileInt(app_name, "Aux", 0, ini_name);
    if (!g_90f8)
        g_8f70 = GetPrivateProfileInt(app_name, "QuickIntro", 0, ini_name);
    ini_rate = GetPrivateProfileInt(app_name, "Rate", 0, ini_name);
}

/* Reads the paths from INSPACE.INI; runs GRMSETUP.EXE when the INI is
 * missing, or regenerates it [inferred]. */
/* 6:06d8 */
int16_t read_ini_paths(char *exe)
{
    int16_t i;
    char path[140];
    OFSTRUCT of;

    lstrcpy(ini_name, "INSPACE.INI");
    GetPrivateProfileString(app_name, "Path", "", game_dir, 109, ini_name);
    GetPrivateProfileString(app_name, "LocalPath", "", local_dir, 109, ini_name);
    for (i = lstrlen(exe) - 1; i > 0; i--) {
        if (exe[i] == '\\')
            break;
        exe[i] = 0;
    }
    GetWindowsDirectory(path, 110);
    lstrcat(path, "\\");
    lstrcat(path, ini_name);
    if (OpenFile(path, &of, OF_EXIST) == -1) {
        lstrcpy(path, exe);
        lstrcat(path, "GRMSETUP.EXE");
        if (OpenFile(path, &of, OF_EXIST) != -1) {
            WinExec(path, SW_SHOW);
            return 0;
        }
    }
    if (!game_dir[0]) {
        MessageBox(main_window, "Some game settings are missing. Will attempt to regenerate INSPACE.INI. For best results, reinstall from installer.",
                   app_name, MB_ICONEXCLAMATION);
        lstrcpy(game_dir, exe);
        WritePrivateProfileString(app_name, "Path", game_dir, ini_name);
        lstrcpy(path, game_dir);
        lstrcpy(local_dir, game_dir);
        WritePrivateProfileString(app_name, "LocalPath", local_dir, ini_name);
        lstrcat(path, "SHIPS\\");
        WritePrivateProfileString(app_name, "ShipPath", path, ini_name);
        lstrcpy(path, game_dir);
        lstrcat(path, "SOUNDS\\");
        WritePrivateProfileString(app_name, "SndPath", path, ini_name);
        lstrcpy(path, game_dir);
        lstrcat(path, "GAMES\\");
        WritePrivateProfileString(app_name, "RacePath", path, ini_name);
        WritePrivateProfileString(app_name, "Dead", "RETIRED", ini_name);
        WritePrivateProfileString(app_name, "Games", "GAMES", ini_name);
        WritePrivateProfileString(app_name, "Language", "ENG", ini_name);
        WritePrivateProfileString(app_name, "MainShip", "TRANSFORMER", ini_name);
        WritePrivateProfileString(app_name, "ThePlayer", "your name", ini_name);
    }
    if (game_dir[lstrlen(game_dir) - 1] != '\\')
        lstrcat(game_dir, "\\");
    GetPrivateProfileString(app_name, "Dead", "", dead_dir, 11, ini_name);
    lstrcat(dead_dir, "\\");
    GetPrivateProfileString(app_name, "Games", "", games_dir, 11, ini_name);
    lstrcat(games_dir, "\\");
    GetPrivateProfileString(app_name, "RacePath", "", race_dir, 109, ini_name);
    if (race_dir[lstrlen(race_dir) - 1] != '\\')
        lstrcat(race_dir, "\\");
    return 1;
}

/* 6:09f8 */
int16_t start_main_timer(void)
{
    if (!SetTimer(main_window, 1, 1000, NULL)) {
        load_msg_string(0x844);
        MessageBox(main_window, msg_buf, app_name, MB_ICONEXCLAMATION);
        PostMessage(main_window, WM_DESTROY, 0, 0L);
        return 0;
    }
    SetClassWord(main_window, GCW_HICON, LoadIcon(app_instance, "GAME"));
    return 1;
}

/* 6:0a6c */
void fn_06_0a6c(void)
{
    char buf[10];

    g_8ffc = game_speed;
    if (g_8ffc > 1200)
        g_9004 = g_8ffc / 50;
    else if (g_8ffc > 850)
        g_9004 = g_8ffc / 150;
    else
        g_9004 = 0;
    g_9002 = g_9004;
    g_9006 = 10;
    if (g_8ffc > 360)
        g_9006 = g_8ffc / 38;
    else
        g_9006 = 7;
    g_9006 = min(g_9006, 10);
    g_9006 = max(g_9006, 7);
    read_game_settings();
    display_size = GetPrivateProfileInt(app_name, "Size", 1, ini_name);
    view_shift = 4 - display_size;
    g_9152 = g_9154;
    int_to_str(g_8ffc, buf);
    WritePrivateProfileString(app_name, "Calibrate", buf, ini_name);
}

/* Reads the game settings from the INI file [inferred]. */
/* 6:0b3e */
void read_game_settings(void)
{
    int16_t i;
    int16_t r;
    int16_t x;
    int16_t border;
    int16_t menu;
    char key[148];
    char num[20];

    game_speed = GetPrivateProfileInt(app_name, "GameSpeed", 20000, ini_name);
    if (game_speed == 20000)
        game_speed = g_8ffc;
    frame_rate = GetPrivateProfileInt(app_name, "FrameRateSet", 36, ini_name);
    g_059e = frame_rate / 4;
    frame_ms = 1000 / frame_rate;
    i = 10000 / frame_rate;
    r = i % 10;
    if (r > 4)
        frame_ms++;
    frame_min_ms = frame_ms - 1;
    for (i = 0; i < 4; i++) {
        lstrcpy(key, "JBtn");
        int_to_str(i, num);
        lstrcat(key, num);
        joystick_button_settings[i] = GetPrivateProfileInt(app_name, key, i, ini_name);
    }
    joystick_on = GetPrivateProfileInt(app_name, "JoyStick", 0, ini_name);
    ini_quick = GetPrivateProfileInt(app_name, "Quick", 0, ini_name);
    detail_level = GetPrivateProfileInt(app_name, "Detail", 3, ini_name);
    ini_enhance = GetPrivateProfileInt(app_name, "Enhance", 1, ini_name);
    ini_mix_channels = GetPrivateProfileInt(app_name, "MixChannels", x = 1, ini_name);
    if (!g_90f8)
        g_8f70 = GetPrivateProfileInt(app_name, "QuickIntro", 0, ini_name);
    ini_bad_video = GetPrivateProfileInt(app_name, "BadVideo", 1, ini_name);
    fn_06_11ec();
    ini_braking = GetPrivateProfileInt(app_name, "Braking", 0, ini_name);
    ini_ship_anim = GetPrivateProfileInt(app_name, "ShipAnim", 1, ini_name);
    border = GetPrivateProfileInt(app_name, "Border", 1, ini_name);
    menu = GetPrivateProfileInt(app_name, "Menu", 0, ini_name);
    if (border != border_on || menu != menu_bar_on) {
        border_on = border;
        if ((menu_bar_on = menu))
            SetWindowWord(main_window, GWW_ID, main_menu);
        else
            SetWindowWord(main_window, GWW_ID, 0);
        DrawMenuBar(main_window);
        g_1d4a = 0x244;
        g_1038 = 1;
        PostMessage(main_window, WM_PAINT, 0, 0L);
    }
    fn_06_0daa();
}

/* 6:0daa */
void fn_06_0daa(void)
{
    int16_t v;

    if (g_8ffc > 600) {
        g_1df4 = 120;
        g_8f76 = game_speed / 28;
    } else if (g_8ffc > 500) {
        g_1df4 = 130;
        g_8f76 = game_speed / 80;
    } else if (g_8ffc > 250) {
        g_1df4 = 140;
        g_8f76 = game_speed / 80;
    } else {
        g_1df4 = 150;
        g_8f76 = 0;
    }
    g_9008 = min(game_speed / 65, 26);
    g_9008 = max(g_9008, 11);
    g_9008 = 4;
    switch (detail_level) {
    case 0:
        g_9154 = 4;
        g_8ffe = 3;
        break;
    case 1:
        g_9154 = 7;
        g_8ffe = 2;
        break;
    case 2:
        g_9154 = 13;
        g_8ffe = 1;
        break;
    case 3:
        g_9154 = 18;
        g_8ffe = 1;
        break;
    }
    v = GetPrivateProfileInt(app_name, "Bright", 0, ini_name);
    if (v)
        g_9154--;
    if (v != g_8ff2) {
        g_8ff2 = v;
        fn_10_4dfe();
    }
    g_8f78 = g_8f76;
}

/* 6:0eb8 */
void long_to_str(int32_t v, char *buf)
{
    buf[0] = 0;
    if (v < 0) {
        lstrcpy(buf, "-");
        v = -v;
    }
    append_digits(v, buf);
}

/* 6:0ef8 */
void ulong_to_str(uint32_t v, char *buf)
{
    buf[0] = 0;
    append_digits(v, buf);
}

/* 6:10aa */
void fn_06_10aa(uint16_t v, char *buf)
{
    buf[0] = 0;
    append_digits(v, buf);
}

/* 6:0f1a */
void int_to_str(int16_t v, char *buf)
{
    buf[0] = 0;
    if (v < 0) {
        lstrcpy(buf, "-");
        v = -v;
    }
    append_digits(v, buf);
}

/* Formats v / div as "int.frac", the fraction cut to width digits [inferred]. */
/* Long version of fn_06_1010 [inferred]. */
/* 6:0f54 */
void long_fixed_to_str(int32_t v, int16_t div, int16_t width, char *buf)
{
    char tmp[16];
    int32_t r;

    buf[0] = 0;
    if (v < 0) {
        lstrcpy(buf, "-");
        v = -v;
    }
    tmp[0] = 0;
    append_digits(v / div, tmp);
    lstrcat(buf, tmp);
    lstrcat(buf, ".");
    tmp[0] = 0;
    r = v % div;
    append_digits(r, tmp);
    tmp[width] = 0;
    lstrcat(buf, tmp);
}

/* 6:1010 */
void fixed_to_str(int16_t v, int16_t div, int16_t width, char *buf)
{
    char tmp[16];
    int16_t r;

    buf[0] = 0;
    if (v < 0) {
        lstrcpy(buf, "-");
        v = -v;
    }
    tmp[0] = 0;
    append_digits(v / div, tmp);
    lstrcat(buf, tmp);
    lstrcat(buf, ".");
    tmp[0] = 0;
    r = v % div;
    append_digits(r, tmp);
    tmp[width] = 0;
    lstrcat(buf, tmp);
}

/* Appends the decimal digits of v to buf (after a "-" already there).
 * Quirk: exactly 1000000000 counts as 9 digits. [inferred] */
/* 6:10ce */
void append_digits(uint32_t v, char *buf)
{
    int16_t i;
    int16_t pos;
    int16_t n;
    int16_t off;

    if (buf[0])
        off = 1;
    else
        off = 0;
    if (v > 1000000000)
        n = 10;
    else if (v >= 100000000)
        n = 9;
    else if (v >= 10000000)
        n = 8;
    else if (v >= 1000000)
        n = 7;
    else if (v >= 100000)
        n = 6;
    else if (v >= 10000)
        n = 5;
    else if (v >= 1000)
        n = 4;
    else if (v >= 100)
        n = 3;
    else if (v >= 10)
        n = 2;
    else
        n = 1;
    buf[off + n] = 0;
    pos = n + off - 1;
    for (i = 0; i < n; i++, pos--) {
        buf[pos] = (char)(v % 10) + '0';
        v /= 10;
    }
}

/* 6:11ec */
void fn_06_11ec(void)
{
    ini_complex = GetPrivateProfileInt(app_name, "Complex", 0, ini_name);
    switch (ini_complex) {
    case 0:
        g_932a = 130;
        g_9000 = 0;
        break;
    case 1:
        g_932a = 220;
        g_9000 = 0;
        break;
    case 2:
        g_932a = 310;
        g_9000 = 1;
        break;
    case 3:
        g_932a = 420;
        g_9000 = 2;
        break;
    case 4:
        g_932a = 2000;
        g_9000 = 2;
        break;
    }
    if (wave_number < 10)
        g_932a = min(g_932a / 2 + (int16_t)(wave_number * g_932a) / 20, g_932a);
}

/* 6:1290 */
int16_t get_ini_int(LPCSTR key, int16_t def)
{
    return GetPrivateProfileInt(app_name, key, def, ini_name);
}
