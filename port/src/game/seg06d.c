/* INSPACE.EXE segment 6 (selector 1028): 6:1c72-6:5d58, one source file. */
#include "game.h"

/* 6:2dba */
void fn_06_2dba(int16_t mode)
{
    int16_t a = 0;
    int16_t b = 0;

    switch (mode) {
    case 0:
        a = b = 0;
        break;
    case 1:
        a = SW_SHOW;
        b = SW_HIDE;
        break;
    case 2:
        a = SW_HIDE;
        b = SW_SHOW;
        break;
    }
    ShowWindow(GetDlgItem(nav_window, 0x8c), a);
    ShowWindow(GetDlgItem(nav_window, 0x8d), a);
    ShowWindow(GetDlgItem(nav_window, 0x8e), a);
    ShowWindow(GetDlgItem(nav_window, 0x8f), a);
    ShowWindow(GetDlgItem(nav_window, 0x90), a);
    ShowWindow(GetDlgItem(nav_window, 0x93), b);
    ShowWindow(GetDlgItem(nav_window, 0x91), b);
    ShowWindow(GetDlgItem(nav_window, 0x92), b);
    ShowWindow(GetDlgItem(nav_window, 0x94), b);
}

/* Opens the navigation window, or shows it if it already exists [inferred]. */
/* 6:1c72 */
void open_nav_window(int16_t a)
{
    DWORD style;
    char title[80];

    g_0d24 = 1;
    if (!IsWindow(nav_window)) {
        g_0d20 = a;
        g_94b4 = g_0d1c;
        g_0d18[0] = g_94ac + 'C';
        nav_window_rect.left = GetPrivateProfileInt(app_name, "NavLeft", 30, ini_name);
        nav_window_rect.top = GetPrivateProfileInt(app_name, "NavTop", 30, ini_name);
        nav_window_rect.right = GetPrivateProfileInt(app_name, "NavRight", 560, ini_name);
        nav_window_rect.bottom = GetPrivateProfileInt(app_name, "NavBottom", 350, ini_name);
        LoadString(lang_module, 0x85c, title, 70);
        CreateWindow("IS_NAV", title, style = 0x10cc0000L,
                     nav_window_rect.left, nav_window_rect.top, nav_window_rect.right, nav_window_rect.bottom,
                     main_window, 0, app_instance, NULL);
        if (main_dc && game_state != 2)
            PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
        if (play_mode && !flow_interactive)
            fn_06_1e68(1);
    } else
        ShowWindow(nav_window, SW_SHOW);
}

/* 6:1d9a */
void fn_06_1d9a(void)
{
    char str[100];
    char buf[80];

    play_music(-1, 1);
    LoadString(lang_module, 0x85d, str, 100);
    describe_drive(g_94ac, buf);
    lstrcat(str, buf);
    lstrcat(str, "...");
    draw_letters(0, 6, RGB(0, 255, 0), LO16(view_size) / 2, client_height / 2 - 40, str);
    if (!flow_interactive) {
        LoadString(lang_module, 0x85e, str, 100);
        draw_letters(0, 6, RGB(0, 255, 0), LO16(view_size) / 2, client_height / 2, str);
    }
}

/* 6:1e68 */
void fn_06_1e68(int16_t start)
{
    char buf[100];
    int16_t r;

    if (start)
        g_1c34 = GetCurrentTime() + 1200;
    g_0d26 = 0;
    if ((DWORD)g_1c34 < now_ms) {
        g_1c34 = now_ms + 600;
        if (!fn_06_301a()) {
            if (g_94b6 > g_94b4) {
                if ((r = fn_06_5260(buf)) == 1)
                    fn_06_4f46();
                g_94b4++;
                SendMessage(GetDlgItem(nav_window, 0x65), 0x407, g_94b4, 0L);
                fn_06_5318();
            } else
                g_0d26 = 1;
        }
        if ((int16_t)(g_94b6 - 1) <= g_94b4)
            g_0d26 = 1;
    }
}

/* Saves the navigation window position and closes it [inferred]. */
/* 6:2ebc */
void fn_06_2ebc(void)
{
    char buf[10];
    int16_t i;

    if (nav_window) {
        g_1d40 = GetCurrentTime() + 1000;
        int_to_str(nav_window_rect.left, buf);
        WritePrivateProfileString(app_name, "NavLeft", buf, ini_name);
        int_to_str(nav_window_rect.right - nav_window_rect.left, buf);
        WritePrivateProfileString(app_name, "NavRight", buf, ini_name);
        int_to_str(nav_window_rect.top, buf);
        WritePrivateProfileString(app_name, "NavTop", buf, ini_name);
        int_to_str(nav_window_rect.bottom - nav_window_rect.top, buf);
        WritePrivateProfileString(app_name, "NavBottom", buf, ini_name);
        for (i = 0; i < 2; i++) {
            if (g_6aec[i]) {
                DeleteObject(g_6aec[i]);
                g_6aec[i] = 0;
            }
        }
        if (g_94ba) {
            DeleteObject(g_94ba);
            g_94ba = 0;
        }
        if (!shut_down_done) {
            free_sound_waves();
            EnableWindow(main_window, TRUE);
        }
        if (nav_window) {
            DestroyWindow(nav_window);
            nav_window = 0;
        }
        if (!shut_down_done) {
            ShowWindow(main_window, SW_SHOW);
            SetActiveWindow(main_window);
        }
    }
}

/* Reads the race/duel settings for the chosen track and adds the track to
 * the track list [inferred]. */
/* near-match 84%: 6:301a (only difference: the three identical
 * "g_9ea0 = 10" blocks are cross-jumped into the rand() switch's copy; the
 * game keeps the RaceLaps dialog switch's copy. Case orders, if/else forms
 * and default placement tried without effect) */
int16_t fn_06_301a(void)
{
    int16_t i;
    int16_t r;
    int16_t sel;
    char path[200];
    char str[40];
    char path2[120];

    if (!g_0d20)
        return 0;
    if (game_state == 1)
        return 0;
    lstrcpy(g_38c8, g_6990);
    in_demons_gate = 0;
    lstrcpy(path, g_6990);
    path[lstrlen(path) - 1] = 0;
    lstrcpy(path2, path);
    LoadString(lang_module, 0x2f8, str, 40);
    if (str_ends_with(path, str)) {
        if (!flow_interactive)
            return 0;
        lstrcpy(path, g_6990);
        path[1] = ' ';
        if ((r = fn_06_3f4c(path)) == 3)
            return in_demons_gate = 0;
        in_demons_gate = 1;
        lstrcpy(g_38c8, str);
        lstrcpy(g_6990, str);
    } else {
        in_demons_gate = 0;
        if (!race_mode) {
            LoadString(lang_module, 0x2e3, str, 40);
            if (str_ends_with(path, str)) {
                if (!g_0e32 || (g_90f8 && demo_type == 0x209)) {
                    race_mode = 2;
                    if (!flow_interactive)
                        g_0e32 = 1;
                }
            }
        }
        if (!duel_mode) {
            LoadString(lang_module, 0x2e0, str, 40);
            if (str_ends_with(path, str)) {
                if (!g_0e32 || (g_90f8 && demo_type == 0x20a)) {
                    duel_mode = 2;
                    if (!flow_interactive)
                        g_0e32 = 1;
                }
            }
        }
        if (!race_mode && !duel_mode)
            g_0e32 = 0;
        else {
            lstrcpy(path, g_6990);
            path[1] = ' ';
            if ((r = fn_06_3f4c(path)) == 3) {
                race_mode = duel_mode = 0;
                return 0;
            }
        }
        if (race_mode) {
            if (g_90f8 && g_8e5e) {
                int16_t k;

                if ((sel = GetPrivateProfileInt(app_name, "DRacers", 0, ini_name)) == 0)
                    race_mode = 1;
                else
                    race_mode = sel + 1;
                g_94a8 = GetPrivateProfileInt(app_name, "DDiff", 0, ini_name);
                g_94aa = 2;
                if ((k = GetPrivateProfileInt(app_name, "DLaps", 0, ini_name)) == 0) {
                    switch (k = rand() % 7) {
                    case 4:
                        race_laps = 1;
                        break;
                    case 5:
                        race_laps = 10;
                        break;
                    default:
                        race_laps = 5;
                        break;
                    }
                } else
                    switch (k) {
                    case 1:
                        race_laps = 1;
                        break;
                    case 2:
                        race_laps = 5;
                        break;
                    case 3:
                        race_laps = 10;
                        break;
                    }
            } else {
                sel = SendMessage(GetDlgItem(nav_window, 0x8d), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "Racers", str, ini_name);
                if (sel == 0)
                    race_mode = 1;
                else
                    race_mode = sel + 1;
                sel = SendMessage(GetDlgItem(nav_window, 0x8e), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "RaceDiff", str, ini_name);
                g_94a8 = sel;
                sel = SendMessage(GetDlgItem(nav_window, 0x90), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "RaceOpp", str, ini_name);
                g_94aa = sel;
                sel = SendMessage(GetDlgItem(nav_window, 0x8f), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "RaceLaps", str, ini_name);
                switch (sel) {
                case 0:
                    race_laps = 1;
                    break;
                case 1:
                    race_laps = 5;
                    break;
                case 2:
                    race_laps = 10;
                    break;
                }
            }
            LoadString(lang_module, 0x2e3, str, 40);
            path2[lstrlen(path2) - lstrlen(str)] = 0;
            for (i = 0; i < 3; i++) {
                LoadString(lang_module, 0x2e4 + i, str, 40);
                if (str_ends_with(path2, str)) {
                    race_mode += i << 2;
                    lstrcpy(g_38c8, str);
                    lstrcpy(g_6990, str);
                }
            }
        } else if (duel_mode) {
            if (g_90f8) {
                g_94a8 = GetPrivateProfileInt(app_name, "DuelDiff", 0, ini_name);
                duel_mode = g_94aa = 2;
            } else {
                sel = SendMessage(GetDlgItem(nav_window, 0x91), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "Duelers", str, ini_name);
                duel_mode = sel + 2;
                sel = SendMessage(GetDlgItem(nav_window, 0x92), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "DuelDiff", str, ini_name);
                g_94a8 = sel;
                sel = SendMessage(GetDlgItem(nav_window, 0x94), CB_GETCURSEL, 0, 0L);
                int_to_str(sel, str);
                WritePrivateProfileString(app_name, "DuelOpp", str, ini_name);
                g_94aa = sel;
            }
            LoadString(lang_module, 0x2e0, str, 40);
            path2[lstrlen(path2) - lstrlen(str)] = 0;
            for (i = 0; i < 1; i++) {
                LoadString(lang_module, 0x2ee + i, str, 40);
                if (str_ends_with(path2, str)) {
                    duel_mode += i << 2;
                    lstrcpy(g_38c8, str);
                    lstrcpy(g_6990, str);
                }
            }
        } else {
            if (!dir_has_exe(g_38c8))
                return 0;
            if ((r = fn_06_3f4c(g_6990)) >= 2)
                return 0;
        }
    }
    g_0d1c = g_94b4;
    if (!wave_number || g_92e4)
        g_968e = g_13de = 1;
    else {
        g_1e74 = 0;
        g_1e70 = now_ms;
    }
    g_94b0 = 1;
    for (i = 0; i < dir_record_count; i++) {
        if (!lstrcmp(dir_records[i].dir_path, g_6990)) {
            g_94b0 = 0;
            cur_dir_record = i;
            break;
        }
    }
    if (g_94b0) {
        if (!dir_record_count) {
            if (!(dir_records_handle = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x297L)))
                return 0;
            if (!(dir_records = (REC_297 *)GlobalLock(dir_records_handle))) {
                GlobalFree(dir_records_handle);
                return 0;
            }
            dir_record_count = 1;
        } else {
            dir_record_count++;
            GlobalUnlock(dir_records_handle);
            dir_records_handle = GlobalReAlloc(dir_records_handle, (int32_t)dir_record_count * 0x297, GMEM_MOVEABLE | GMEM_ZEROINIT);
            dir_records = (REC_297 *)GlobalLock(dir_records_handle);
        }
        lstrcpy(dir_records[dir_record_count - 1].dir_path, g_6990);
        cur_dir_record = dir_record_count - 1;
        for (i = 0; i < 8; i++)
            dir_records[cur_dir_record].f_1c0[i] = -1;
    }
    fn_06_2ebc();
    return 1;
}

/* 6:4118 */
void append_three_digits(char *s, int16_t a, int16_t b, int16_t c)
{
    int16_t n;

    lstrcat(s, "0");
    n = lstrlen(s);
    s[n - 1] += a;
    lstrcat(s, "0");
    n = lstrlen(s);
    s[n - 1] += b;
    lstrcat(s, "0");
    n = lstrlen(s);
    s[n - 1] += c;
}

/* Nonzero when the directory holds no .exe file [inferred]. */
/* Draws the icon of program dir\\name into the 32x32 bitmap g_94ba
 * [inferred]. */
/* 6:4368 */
void fn_06_4368(char *dir, char *name)
{
    HICON icon;
    HDC saved;
    HDC memdc;
    HGDIOBJ old;
    HPALETTE pal = 0;
    int16_t rel;
    char path[130];
    int16_t n;
    int16_t res;

    rel = 0;
    saved = main_dc;
    if (!saved) {
        rel = 1;
        main_dc = GetDC(nav_window);
    }
    if (game_palette)
        pal = SelectPalette(main_dc, game_palette, 0);
    lstrcpy(path, dir);
    res = 0;
    if (lstrlen(path) == 1) {
        switch (path[0]) {
        case 'R':
            res = 0x6a;
            break;
        case 'S':
            res = 0x69;
            break;
        case 'D':
            res = 0x6b;
            break;
        }
    }
    if (!path[0] || path[lstrlen(path) - 1] != '\\')
        lstrcat(path, "\\");
    lstrcat(path, name);
    n = (int16_t)ExtractIcon(app_instance, path, -1);
    if (*name)
        n = n < 1 ? 1 : n;
    g_94a6 += n;
    if (!g_94c0) {
        if (*name)
            icon = ExtractIcon(app_instance, path, 0);
        else if (res)
            icon = LoadIcon(ispace_dll, MAKEINTRESOURCE(res));
        else
            icon = 0;
        if (icon > 1 || !*name || !g_94c2) {
            if (icon > 1 || !*name)
                g_94c0 = 1;
            memdc = CreateCompatibleDC(main_dc);
            if (!g_94ba)
                g_94ba = CreateCompatibleBitmap(main_dc, 32, 32);
            old = SelectObject(memdc, g_94ba);
            if (!g_94c2 || icon > 1)
                PatBlt(memdc, 0, 0, 32, 32, BLACKNESS);
            if (icon > 1)
                DrawIcon(memdc, 0, 0, icon);
            if (icon < 2 && g_94a6 && !g_94c2)
                fn_09_0352(memdc, 0, 0, 32, 0, name);
            g_94c2 = 1;
            SelectObject(memdc, old);
            DeleteDC(memdc);
            if (icon > 1)
                DestroyIcon(icon);
        }
    }
    if (pal)
        SelectPalette(main_dc, pal, 0);
    if (rel)
        ReleaseDC(nav_window, main_dc);
    main_dc = saved;
}

/* Lists the files matching mask in dir into list box 0x6b; returns their
 * count [inferred]. */
/* 6:420a */
int16_t fn_06_420a(char *dir, char *mask)
{
    struct find_t ft;
    int16_t r;
    int16_t n;
    int16_t flag;
    char path[120];
    char line[100];

    flag = 0;
    lstrcpy(path, dir);
    if (!path[0] || path[lstrlen(path) - 1] != '\\')
        lstrcat(path, "\\");
    lstrcat(path, mask);
    r = _dos_findfirst(path, 0, (struct _find_t *)&ft);
    if (r)
        return 0;
    n = 1;
    fn_06_4368(dir, ft.name);
    lstrcpy(line, "");
    lstrcat(line, ft.name);
    lstrcat(line, " ");
    lstrcat(line, "0");
    line[lstrlen(line) - 1] += flag;
    SendMessage(GetDlgItem(nav_window, 0x6b), LB_ADDSTRING, 0, (LPARAM)(LPSTR)line);
    while (_dos_findnext((struct _find_t *)&ft) == 0) {
        n++;
        fn_06_4368(dir, ft.name);
        lstrcpy(line, "");
        lstrcat(line, ft.name);
        lstrcat(line, " ");
        lstrcat(line, "0");
        line[lstrlen(line) - 1] += flag;
        SendMessage(GetDlgItem(nav_window, 0x6b), LB_ADDSTRING, 0, (LPARAM)(LPSTR)line);
    }
    return n;
}

/* Classifies the directory dir: 3 = a game directory, 2/1 = in the list
 * of known directories, 0 = other [inferred]. */
/* 6:3f4c */
int16_t fn_06_3f4c(char *path)
{
    int16_t i;
    int16_t r;
    char dir[110];
    char s1[60];
    char s2[40];

    lstrcpy(dir, path);
    if (dir[lstrlen(dir) - 1] != '\\')
        lstrcat(dir, "\\");
    r = 0;
    if (!registration_state && flow_interactive) {
        LoadString(lang_module, 0x2e4, s1, 40);
        LoadString(lang_module, 0x2e3, s2, 40);
        lstrcat(s2, "\\");
        lstrcat(s1, s2);
        if (str_ends_with(dir, s2)) {
            r = 3;
            if (str_ends_with(dir, s1))
                r = 0;
        }
        LoadString(lang_module, 0x2e0, s2, 40);
        lstrcat(s2, "\\");
        if (str_ends_with(dir, s2))
            r = 3;
        if (r == 3)
            return 3;
    }
    if (registration_state != -1 && registration_state != 2) {
        LoadString(lang_module, 0x2f8, s2, 40);
        lstrcat(s2, "\\");
        if (str_ends_with(dir, s2))
            r = 3;
        if (r == 3)
            return 3;
    }
    for (i = 0; i < dir_record_count; i++) {
        if (!lstrcmp(dir_records[i].dir_path, dir)) {
            if (dir_records[i].f_1d0 == 2)
                r = 2;
            else
                r = 1;
            break;
        }
    }
    return r;
}

/* 6:4190 */
int16_t dir_has_exe(char *dir)
{
    struct find_t ft;
    int16_t r;
    char path[120];

    lstrcpy(path, dir);
    if (!path[0] || path[lstrlen(path) - 1] != '\\')
        lstrcat(path, "\\");
    lstrcat(path, "*.exe");
    r = _dos_findfirst(path, 0, (struct _find_t *)&ft);
    if (r)
        return 0;
    return 1;
}

/* 6:45be */
int16_t fn_06_45be(char *dir)
{
    int16_t root;

    if (lstrcmp("C:\\", dir) == 0)
        root = 1;
    else
        root = 0;
    if (dir[lstrlen(dir) - 1] != '\\')
        lstrcat(dir, "\\");
    if (dir_has_exe(dir))
        return 1;
    if (root)
        return 0;
    if (!fn_06_4748(dir))
        return 0;
    if (fn_06_4650(dir))
        return 1;
    return 0;
}

/* Nonzero when some subdirectory of dir holds an .exe file [inferred]. */
/* 6:4650 */
int16_t fn_06_4650(char *dir)
{
    struct find_t ft;
    char path[120];

    if (dir[lstrlen(dir) - 1] != '\\')
        lstrcat(dir, "\\");
    lstrcpy(path, dir);
    lstrcat(path, "*.*");
    _dos_findfirst(path, _A_RDONLY | _A_SYSTEM | _A_SUBDIR, (struct _find_t *)&ft);
    if ((ft.attrib & _A_SUBDIR) && ft.name[0] != '.') {
        lstrcpy(path, dir);
        lstrcat(path, ft.name);
        if (dir_has_exe(path))
            return 1;
    }
    while (_dos_findnext((struct _find_t *)&ft) == 0) {
        if ((ft.attrib & _A_SUBDIR) && ft.name[0] != '.') {
            lstrcpy(path, dir);
            lstrcat(path, ft.name);
            if (dir_has_exe(path))
                return 1;
        }
    }
    return 0;
}

/* Nonzero when dir has a subdirectory [inferred]. */
/* 6:4748 */
int16_t fn_06_4748(char *dir)
{
    struct find_t ft;
    int16_t r;
    char path[120];

    lstrcpy(path, dir);
    if (!path[0] || path[lstrlen(path) - 1] != '\\')
        lstrcat(path, "\\");
    lstrcat(path, "*.*");
    r = _dos_findfirst(path, _A_RDONLY | _A_SYSTEM | _A_SUBDIR, (struct _find_t *)&ft);
    if (r == 0 && (ft.attrib & _A_SUBDIR) && ft.name[0] != '.')
        return 1;
    while (_dos_findnext((struct _find_t *)&ft) == 0) {
        if ((ft.attrib & _A_SUBDIR) && ft.name[0] != '.')
            return 1;
    }
    return 0;
}

/* Draws the bottom panel of the navigation window [inferred]. */
/* 6:5b4c */
void fn_06_5b4c(HDC hdc, int16_t frame)
{
    int16_t rel;
    HPALETTE pal = 0;
    RECT rc;
    HDC saved;
    HDC memdc;
    HGDIOBJ old;
    POINT pt;

    GetClientRect(nav_window, &rc);
    rel = 0;
    if (!hdc) {
        rel = 1;
        hdc = GetDC(nav_window);
    }
    saved = main_dc;
    main_dc = hdc;
    if (game_palette)
        pal = SelectPalette(main_dc, game_palette, 0);
    draw_bevel_frame(-1, rc.left, rc.bottom - 25, rc.right, rc.bottom);
    change_case(g_6a24, 3);
    draw_arial_text(main_dc, 5, rc.bottom - 20, 14, 0, 0, g_6a24);
    pt.y = 0x55;
    pt.x = rc.right - 0x60;
    if (frame) {
        draw_bevel_frame(4, pt.x, 0x55, pt.x + 0x48, 0x9d);
        PatBlt(main_dc, pt.x + 4, pt.y + 4, 64, 64, BLACKNESS);
    }
    memdc = CreateCompatibleDC(main_dc);
    old = SelectObject(memdc, g_94ba);
    StretchBlt(main_dc, pt.x + 4, pt.y + 4, 64, 64, memdc, 0, 0, 32, 32, SRCCOPY);
    SelectObject(memdc, old);
    DeleteDC(memdc);
    if (pal)
        SelectPalette(main_dc, pal, 0);
    if (rel)
        ReleaseDC(nav_window, main_dc);
    main_dc = saved;
}

/* 6:5cbc */
int16_t fn_06_5cbc(int16_t i, char *s)
{
    int16_t k;
    int16_t d;

    SendMessage(GetDlgItem(nav_window, 0x6b), 0x40a, i, (LPARAM)s);
    d = s[lstrlen(s) - 1] - '0';
    for (k = 0; k < 2; k++)
        s[lstrlen(s) - 1] = 0;
    if (s[0] == ' ')
        for (k = 0; k < lstrlen(s); k++)
            s[k] = s[k + 1];
    return d;
}

/* Owner-draw paint of a directory tree item (list box 0x65): indent by
 * depth, tree lines, folder icon, name [inferred]. */
/* count and buf2 are block-scoped: their slots go after CL's temporary for
 * the `buf[lstrlen(buf) - 1] = 0` store, which then shares a slot. */
/* 6:49c0 */
void fn_06_49c0(DRAWITEMSTRUCT *dis)
{
    RECT rc;
    RECT rc2;
    HBRUSH brush;
    HGDIOBJ oldfont;
    HDC memdc;
    HGDIOBJ oldbmp;
    char buf[80];
    COLORREF oldcolor;
    int16_t k;
    int16_t c2;
    int16_t c1;
    int16_t x;
    int16_t sx;
    int16_t sx0;
    int16_t depth;
    int16_t flag2;
    int16_t flag1;
    int16_t d2;

    oldcolor = GetTextColor(dis->hDC);
    memdc = CreateCompatibleDC(dis->hDC);
    oldbmp = SelectObject(memdc, g_6aec[0]);
    CopyRect(&rc, &dis->rcItem);
    CopyRect(&rc2, &dis->rcItem);
    SendMessage(dis->hwndItem, 0x40a, dis->itemID, (LPARAM)(LPSTR)buf);
    sx0 = 90;
    depth = buf[lstrlen(buf) - 3] - '0';
    x = depth * 16 - 6;
    if (dis->itemID == 0)
        for (k = x = sx = 0; k < lstrlen(buf); k++)
            buf[k] = buf[k + 1];
    c1 = buf[lstrlen(buf) - 2] - '0';
    c2 = buf[lstrlen(buf) - 1] - '0';
    for (k = 0; k < 3; k++)
        buf[lstrlen(buf) - 1] = 0;
    switch (c1) {
    case 0:
    case 2:
        sx = 0;
        break;
    case 1:
        sx = 15;
        break;
    }
    switch (c2) {
    case 0:
        break;
    case 1:
        sx += 30;
        break;
    case 2:
        sx += 60;
        break;
    case 3:
        sx += 105;
        break;
    }
    rc2.left += x;
    brush = CreateSolidBrush(GetSysColor(COLOR_WINDOW));
    FillRect(dis->hDC, &rc, brush);
    DeleteObject(brush);
    if (dis->itemState & ODS_SELECTED) {
        brush = CreateSolidBrush(GetSysColor(COLOR_HIGHLIGHT));
        FillRect(dis->hDC, &rc2, brush);
        DeleteObject(brush);
    }
    oldfont = SelectObject(dis->hDC, arial_font);
    if (dis->itemID) {
        int16_t count;

        flag2 = flag1 = 0;
        count = (int16_t)SendMessage(dis->hwndItem, 0x40c, 0, 0L);
        if (dis->itemID >= (uint16_t)(count - 1)) {
            flag2 = 1;
            flag1 = 1;
        } else if (depth > 1) {
            char buf2[80];

            SendMessage(dis->hwndItem, 0x40a, dis->itemID + 1, (LPARAM)(LPSTR)buf2);
            d2 = buf2[lstrlen(buf2) - 3] - '0';
            if (d2 != depth)
                flag1 = 1;
        }
        MoveTo(dis->hDC, rc.left + 4, rc.top);
        if (flag2)
            LineTo(dis->hDC, rc.left + 4, rc.top + 6);
        else
            LineTo(dis->hDC, rc.left + 4, rc.bottom);
        if (depth) {
            MoveTo(dis->hDC, depth * 14 + rc.left - 10, rc.top);
            if (flag1)
                LineTo(dis->hDC, depth * 14 + rc.left - 10, rc.top + 6);
            else
                LineTo(dis->hDC, depth * 14 + rc.left - 10, rc.bottom);
            MoveTo(dis->hDC, depth * 14 + rc.left - 10, rc.top + 6);
            LineTo(dis->hDC, depth * 14 + rc.left - 5, rc.top + 6);
        }
    }
    BitBlt(dis->hDC, x + rc.left + 1, rc.top + 1, 15, 11, memdc, sx0, 0, SRCAND);
    BitBlt(dis->hDC, x + rc.left + 1, rc.top + 1, 15, 11, memdc, sx, 0, SRCPAINT);
    if (dis->itemState & ODS_SELECTED)
        SetTextColor(dis->hDC, GetSysColor(COLOR_HIGHLIGHTTEXT));
    else
        SetTextColor(dis->hDC, GetSysColor(COLOR_WINDOWTEXT));
    SetBkMode(dis->hDC, TRANSPARENT);
    change_case(buf, 0);
    k = lstrlen(buf);
    TextOut(dis->hDC, x + rc.left + 18, rc.top, buf, lstrlen(buf));
    SelectObject(dis->hDC, oldfont);
    SelectObject(memdc, oldbmp);
    DeleteDC(memdc);
    SetTextColor(dis->hDC, oldcolor);
}

/* Owner-draw list item paint [inferred]. */
/* 6:47e8 */
void fn_06_47e8(DRAWITEMSTRUCT *dis)
{
    RECT rc;
    HBRUSH brush;
    HGDIOBJ oldfont;
    HDC memdc;
    HGDIOBJ oldbmp;
    char buf[80];
    int16_t kind;
    COLORREF oldcolor;

    if (dis->CtlID == 0x65) {
        fn_06_49c0(dis);
        return;
    }
    oldcolor = GetTextColor(dis->hDC);
    memdc = CreateCompatibleDC(dis->hDC);
    oldbmp = SelectObject(memdc, g_6aec[1]);
    CopyRect(&rc, &dis->rcItem);
    if (dis->itemState & ODS_SELECTED)
        brush = CreateSolidBrush(GetSysColor(COLOR_HIGHLIGHT));
    else
        brush = CreateSolidBrush(GetSysColor(COLOR_WINDOW));
    kind = fn_06_5cbc(dis->itemID, buf);
    FillRect(dis->hDC, &rc, brush);
    oldfont = SelectObject(dis->hDC, arial_font);
    BitBlt(dis->hDC, rc.left + 1, rc.top + 1, 11, 12, memdc, 22, 0, SRCAND);
    switch (kind) {
    case 1:
        SetTextColor(dis->hDC, RGB(0, 0, 255));
        break;
    case 2:
        SetTextColor(dis->hDC, RGB(255, 0, 0));
        break;
    }
    BitBlt(dis->hDC, rc.left + 1, rc.top + 1, 11, 12, memdc, 0, 0, SRCPAINT);
    if (dis->itemState & ODS_SELECTED)
        SetTextColor(dis->hDC, GetSysColor(COLOR_HIGHLIGHTTEXT));
    else
        SetTextColor(dis->hDC, GetSysColor(COLOR_WINDOWTEXT));
    SetBkMode(dis->hDC, TRANSPARENT);
    change_case(buf, 0);
    TextOut(dis->hDC, rc.left + 15, rc.top, buf, lstrlen(buf));
    SelectObject(dis->hDC, oldfont);
    DeleteObject(brush);
    SelectObject(memdc, oldbmp);
    DeleteDC(memdc);
    SetTextColor(dis->hDC, oldcolor);
}

/* Owner-draw list item focus [inferred]. */
/* 6:4e04 */
void fn_06_4e04(DRAWITEMSTRUCT *dis)
{
    RECT rc;
    char buf[100];
    int16_t d;
    int16_t x;

    CopyRect(&rc, &dis->rcItem);
    if (dis->CtlID == 0x65) {
        if (dis->itemID == 0)
            x = 0;
        else {
            SendMessage(dis->hwndItem, 0x40a, dis->itemID, (LPARAM)(LPSTR)buf);
            d = buf[lstrlen(buf) - 3] - '0';
            x = d * 16 - 6;
        }
        rc.left += x;
    }
    if (dis->itemID == 0xffff || (dis->itemState & ODS_FOCUS))
        DrawFocusRect(dis->hDC, &rc);
    else
        fn_06_4ea8(dis);
}

/* 6:4ea8 */
void fn_06_4ea8(DRAWITEMSTRUCT *dis)
{
    RECT rc;
    char buf[100];
    int16_t d;
    int16_t x;

    fn_06_47e8(dis);
    CopyRect(&rc, &dis->rcItem);
    if (dis->CtlID == 0x65) {
        if (dis->itemID == 0)
            x = 0;
        else {
            SendMessage(dis->hwndItem, 0x40a, dis->itemID, (LPARAM)(LPSTR)buf);
            d = buf[lstrlen(buf) - 3] - '0';
            x = d * 16 - 6;
        }
        rc.left += x;
    }
    if (dis->itemState & ODS_FOCUS)
        DrawFocusRect(dis->hDC, &rc);
}

/* Marks the selected tree entry with '1' and removes its deeper
 * children [inferred: collapses a directory]. */
/* 6:511c */
void fn_06_511c(void)
{
    int16_t i;
    int16_t sel;
    int16_t depth;
    int16_t d;
    int16_t count;
    char buf[114];
    HWND hwnd;

    hwnd = GetDlgItem(nav_window, 0x65);
    SendMessage(hwnd, WM_SETREDRAW, 0, 0L);
    sel = (int16_t)SendMessage(hwnd, LB_GETCURSEL, 0, 0L);
    SendMessage(hwnd, LB_GETTEXT, sel, (LPARAM)(LPSTR)buf);
    buf[lstrlen(buf) - 2] = '1';
    SendMessage(hwnd, LB_DELETESTRING, sel, 0L);
    SendMessage(hwnd, LB_INSERTSTRING, sel, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, LB_SETCURSEL, sel, 0L);
    depth = buf[lstrlen(buf) - 3] - '0';
    count = (int16_t)SendMessage(hwnd, LB_GETCOUNT, 0, 0L);
    sel++;
    for (i = sel; i < count; i++) {
        SendMessage(hwnd, LB_GETTEXT, sel, (LPARAM)(LPSTR)buf);
        d = buf[lstrlen(buf) - 3] - '0';
        if (d <= depth)
            break;
        SendMessage(hwnd, LB_DELETESTRING, sel, 0L);
    }
    SendMessage(hwnd, WM_SETREDRAW, 1, 0L);
}

/* Expands the selected tree entry: marks it with '2' and inserts its
 * subdirectories below it; returns 1 if any were added [inferred]. */
/* 6:4f46 */
int16_t fn_06_4f46(void)
{
    int16_t sel;
    int16_t depth;
    int16_t a;
    int16_t b;
    int16_t old;
    char buf[110];
    HWND hwnd;

    old = g_94b6;
    hwnd = GetDlgItem(nav_window, 0x65);
    SendMessage(hwnd, WM_SETREDRAW, 0, 0L);
    sel = (int16_t)SendMessage(hwnd, LB_GETCURSEL, 0, 0L);
    SendMessage(hwnd, LB_GETTEXT, sel, (LPARAM)(LPSTR)buf);
    buf[lstrlen(buf) - 2] = '2';
    SendMessage(hwnd, LB_DELETESTRING, sel, 0L);
    SendMessage(hwnd, LB_INSERTSTRING, sel, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, LB_SETCURSEL, sel, 0L);
    depth = buf[lstrlen(buf) - 3] - '0';
    sel++;
    lstrcpy(buf, g_6990);
    lstrcat(buf, "*.*");
    _dos_findfirst(buf, _A_RDONLY | _A_SYSTEM | _A_SUBDIR, (struct _find_t *)&g_69f8);
    do {
        if ((g_69f8.attrib & _A_SUBDIR) && g_69f8.name[0] != '.') {
            lstrcpy(buf, g_6990);
            lstrcat(buf, g_69f8.name);
            if (fn_06_45be(buf)) {
                a = 0;
                if (fn_06_4748(buf) && fn_06_4650(buf))
                    a = 1;
                b = fn_06_3f4c(buf);
                lstrcpy(buf, g_69f8.name);
                append_three_digits(buf, depth + 1, a, b);
                SendMessage(hwnd, LB_INSERTSTRING, sel, (LPARAM)(LPSTR)buf);
                g_94b6++;
            }
        }
    } while (_dos_findnext((struct _find_t *)&g_69f8) == 0);
    SendMessage(hwnd, WM_SETREDRAW, 1, 0L);
    if (old < g_94b6)
        return 1;
    return 0;
}

/* 6:5260 */
int16_t fn_06_5260(char *s)
{
    int16_t k;
    int16_t sel;
    int16_t d;

    sel = (int16_t)SendMessage(GetDlgItem(nav_window, 0x65), 0x409, 0, 0L);
    if (sel == 0) {
        lstrcpy(s, "C:\\");
        d = s[lstrlen(s) - 2] - '0';
    } else {
        SendMessage(GetDlgItem(nav_window, 0x65), 0x40a, sel, (LPARAM)s);
        d = s[lstrlen(s) - 2] - '0';
        for (k = 0; k < 3; k++)
            s[lstrlen(s) - 1] = 0;
    }
    return d;
}

/* Builds the path of the selected tree entry into g_6990 and refills
 * the file list [inferred]. */
/* 6:5318 */
void fn_06_5318(void)
{
    char buf[100];
    char tmp[100];
    char path[100];
    int16_t lvl;
    int16_t d;
    int16_t i;
    int16_t k;
    int16_t sel;
    int16_t depth;
    int16_t dd;
    int16_t found;

    SendMessage(GetDlgItem(nav_window, 0x6b), WM_SETREDRAW, 0, 0L);
    SendMessage(GetDlgItem(nav_window, 0x6b), LB_RESETCONTENT, 0, (LPARAM)(LPSTR)"");
    fn_06_5260(path);
    sel = (int16_t)SendMessage(GetDlgItem(nav_window, 0x65), LB_GETCURSEL, 0, 0L);
    SendMessage(GetDlgItem(nav_window, 0x65), LB_GETTEXT, sel, (LPARAM)(LPSTR)buf);
    depth = buf[lstrlen(buf) - 3] - '0';
    if (depth > 1 && sel != 0) {
        d = depth;
        i = sel - 1;
        for (lvl = 1; lvl < d; lvl++) {
            found = 0;
            do {
                SendMessage(GetDlgItem(nav_window, 0x65), LB_GETTEXT, i, (LPARAM)(LPSTR)buf);
                dd = buf[lstrlen(buf) - 3] - '0';
                if ((int16_t)(depth - dd) == lvl) {
                    for (k = 0; k < 3; k++)
                        buf[lstrlen(buf) - 1] = 0;
                    lstrcat(buf, "\\");
                    lstrcpy(tmp, buf);
                    lstrcat(tmp, path);
                    lstrcpy(path, tmp);
                    found = 1;
                }
                i--;
            } while (!found);
        }
    }
    if (!sel)
        lstrcpy(g_6990, path);
    else {
        lstrcpy(g_6990, g_0d18);
        lstrcat(g_6990, path);
        lstrcat(g_6990, "\\");
    }
    fn_06_5524();
    SendMessage(GetDlgItem(nav_window, 0x6b), WM_SETREDRAW, 1, 0L);
    SetFocus(GetDlgItem(nav_window, 0x65));
}

/* Shows the description of the selected directory (special racing, duel
 * and scenario folders or a program folder) in the text g_6a24 and enables
 * the OK button [inferred]. */
/* 6:5524 */
void fn_06_5524(void)
{
    int16_t i;
    int16_t nexe;
    int16_t idx;
    int16_t ndll;
    int16_t notfound;
    int16_t race;
    int16_t duel;
    char buf[400];
    char str[60];

    g_94c2 = g_94c0 = g_94a6 = 0;
    lstrcpy(g_6a24, "");
    notfound = 1;
    for (i = 0; i < dir_record_count; i++)
        if (!lstrcmp(dir_records[i].dir_path, g_6990)) {
            idx = i;
            notfound = 0;
            break;
        }
    lstrcpy(buf, g_6990);
    buf[lstrlen(buf) - 1] = 0;
    LoadString(lang_module, 0x2f8, str, 40);
    if (str_ends_with(buf, str)) {
        int16_t r;
        char path[100];

        fn_06_2dba(0);
        LoadString(lang_module, 0x2f9, buf, 40);
        lstrcat(buf, " ");
        lstrcpy(path, g_6990);
        path[1] = ' ';
        if ((r = fn_06_3f4c(path)) == 3)
            LoadString(lang_module, 0x913, str, 60);
        else
            LoadString(lang_module, 0x2fa, str, 40);
        lstrcat(buf, str);
        lstrcpy(g_6a24, buf);
        fn_06_4368("S", "");
        fn_06_5b4c(0, 0);
        EnableWindow(GetDlgItem(nav_window, 1), 1);
    } else {
        duel = race = 0;
        LoadString(lang_module, 0x2e3, str, 40);
        if (str_ends_with(buf, str))
            race = 1;
        if (race) {
            int16_t r;
            char path[100];

            fn_06_2dba(1);
            LoadString(lang_module, 0x2fb, buf, 40);
            lstrcat(buf, g_09ee);
            lstrcpy(path, g_6990);
            path[1] = ' ';
            if ((r = fn_06_3f4c(path)) == 3)
                LoadString(lang_module, 0x913, str, 60);
            else
                LoadString(lang_module, 0x2fc, str, 40);
            lstrcat(buf, str);
            lstrcpy(g_6a24, buf);
            fn_06_4368("R", "");
            fn_06_5b4c(0, 0);
            EnableWindow(GetDlgItem(nav_window, 1), 1);
        } else {
            LoadString(lang_module, 0x2e0, str, 40);
            if (str_ends_with(buf, str))
                duel = 1;
            if (duel) {
                int16_t r;
                char path[100];

                fn_06_2dba(2);
                LoadString(lang_module, 0x2fe, buf, 40);
                lstrcat(buf, g_09ee);
                lstrcpy(path, g_6990);
                path[1] = ' ';
                if ((r = fn_06_3f4c(path)) == 3)
                    LoadString(lang_module, 0x913, str, 60);
                else
                    LoadString(lang_module, 0x2ff, str, 40);
                lstrcat(buf, str);
                lstrcpy(g_6a24, buf);
                fn_06_4368("D", "");
                fn_06_5b4c(0, 0);
                EnableWindow(GetDlgItem(nav_window, 1), 1);
            } else {
                fn_06_2dba(0);
                nexe = fn_06_420a(g_6990, "*.exe");
                ndll = fn_06_420a(g_6990, "*.dll");
                fn_06_4368("", "");
                if (nexe == 0) {
                    char tmp[100];
                    int16_t r;

                    LoadString(lang_module, 0x3aa, str, 60);
                    lstrcpy(buf, str);
                    LoadString(lang_module, 0x3ae, str, 60);
                    lstrcat(buf, str);
                    lstrcat(buf, g_09ee);
                    LoadString(lang_module, 0x3ab, str, 60);
                    lstrcat(buf, str);
                    lstrcpy(g_6a24, buf);
                    fn_06_5b4c(0, 0);
                    /* tmp receives the selected list entry */
                    if ((r = fn_06_5260(tmp)) == 1 || r == 2)
                        return;
                    EnableWindow(GetDlgItem(nav_window, 1), 0);
                } else {
                    nexe += ndll;
                    if (!notfound && (dir_records[idx].f_1d0 == 2 ||
                                      (int16_t)(dir_records[idx].icons_destroyed + dir_records[idx].icons_captured) > g_94a6)) {
                        LoadString(lang_module, 0x2fd, buf, 400);
                        lstrcat(buf, g_09ee);
                        if (dir_records[idx].f_1d0 != 2) {
                            HWND h;
                            int16_t k;
                            char text[120];

                            h = GetDlgItem(nav_window, 0x65);
                            dir_records[idx].f_1d0 = 2;
                            SendMessage(h, LB_GETTEXT, k = (int16_t)SendMessage(h, LB_GETCURSEL, 0, 0L),
                                        (LPARAM)(LPSTR)text);
                            text[lstrlen(text) - 1] = '2';
                            SendMessage(h, LB_DELETESTRING, k, 0L);
                            SendMessage(h, LB_INSERTSTRING, k, (LPARAM)(LPSTR)text);
                        }
                        EnableWindow(GetDlgItem(nav_window, 1), 0);
                    } else {
                        EnableWindow(GetDlgItem(nav_window, 1), 1);
                        format_string(buf, 0xbd4, 1, g_94a6 == 1, 0x808, 0x807, g_94a6, 0x9d3,
                                   nexe, 0x3ad);
                    }
                    if (notfound) {
                        LoadString(lang_module, 0x3af, str, 60);
                        lstrcat(buf, str);
                        lstrcat(buf, g_09ee);
                    } else
                        format_string(buf, 0xbd5, 0, dir_records[idx].icons_captured, 0x9ca,
                                   dir_records[idx].icons_destroyed, 0x9ca);
                    lstrcpy(g_6a24, buf);
                    fn_06_5b4c(0, 0);
                }
            }
        }
    }
}

/* Window procedure of the load/save dialog window [inferred]. */
/* 6:1f22 */
LRESULT nav_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;
    HDC hdc;
    int16_t y;
    RECT rc;
    DRAWITEMSTRUCT *dis;
    UINT cmd;
    int16_t r;
    MINMAXINFO *mm;
    TEXTMETRIC tm;
    HDC dc;
    HGDIOBJ oldfont;

    switch (msg) {
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    case WM_CREATE:
        nav_window = hwnd;
        fn_06_23d4();
        break;
    case WM_DRAWITEM:
        dis = (DRAWITEMSTRUCT *)lParam;
        if (dis->itemID == 0xffff)
            fn_06_4e04(dis);
        else
            switch (dis->itemAction) {
            case ODA_DRAWENTIRE:
                fn_06_4ea8(dis);
                break;
            case ODA_SELECT:
                fn_06_47e8(dis);
                break;
            case ODA_FOCUS:
                fn_06_4e04(dis);
                break;
            }
        return 1;
    case WM_MEASUREITEM: {
        MEASUREITEMSTRUCT *mis;

        dc = GetDC(main_window);
        oldfont = SelectObject(dc, arial_font);
        GetTextMetrics(dc, &tm);
        SelectObject(dc, oldfont);
        ReleaseDC(main_window, dc);
        (mis = (MEASUREITEMSTRUCT *)lParam)->itemHeight =
            max((int16_t)(tm.tmHeight + tm.tmExternalLeading + 3), 14);
        break;
    }
    case WM_CTLCOLOR:
        if (ctl3d_module && (r = call_ctl3d_ctl_color_ex(msg, wParam, lParam)) != 0)
            return (UINT)r;
        return DefWindowProc(hwnd, msg, wParam, lParam);
    case WM_GETMINMAXINFO:
        mm = (MINMAXINFO *)lParam;
        mm->ptMinTrackSize.x = 560;
        mm->ptMinTrackSize.y = 350;
        break;
    case WM_SIZE:
        GetWindowRect(nav_window, (RECT *)&nav_window_rect);
        GetClientRect(nav_window, &rc);
        MoveWindow(GetDlgItem(nav_window, 1), rc.right - 105, 5, 90, 26, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x70), rc.right - 105, 40, 90, 26, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x65), 0, 0, 160, rc.bottom - 26, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x6b), 164, 0, rc.right - 284, rc.bottom - 26, TRUE);
        y = rc.bottom - 155;
        MoveWindow(GetDlgItem(nav_window, 0x8c), rc.right - 110, y, 102, 122, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x93), rc.right - 110, y, 102, 122, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x8d), rc.right - 97, y + 18, 80, g_94b8 * 4 + 30, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x91), rc.right - 99, y + 18, 83, (g_94b8 + 10) * 3, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x8e), rc.right - 97, y + 43, 80, (g_94b8 + 10) * 3, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x92), rc.right - 99, y + 43, 83, (g_94b8 + 10) * 3, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x8f), rc.right - 97, y + 68, 80, (g_94b8 + 10) * 3, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x90), rc.right - 97, y + 93, 80, (g_94b8 + 5) * 6, TRUE);
        MoveWindow(GetDlgItem(nav_window, 0x94), rc.right - 99, y + 68, 83, (g_94b8 + 5) * 6, TRUE);
        break;
    case WM_MOVE:
        GetWindowRect(nav_window, (RECT *)&nav_window_rect);
        break;
    case WM_PAINT:
        InvalidateRect(hwnd, NULL, TRUE);
        GetClientRect(hwnd, &rc);
        fn_06_5b4c(hdc = BeginPaint(hwnd, &ps), 1);
        EndPaint(hwnd, &ps);
        break;
    case WM_COMMAND: {
        int16_t res;

        switch (wParam) {
        case 0x65:
            if (HIWORD(lParam) == 2) {
                char buf[100];

                res = fn_06_5260(buf);
                if (res == 1)
                    fn_06_4f46();
                else if (res == 2)
                    fn_06_511c();
            } else if (HIWORD(lParam) == 1) {
                int16_t v;

                v = (int16_t)SendMessage(GetDlgItem(nav_window, 0x65), 0x409, 0, 0L);
                if (v != g_94b4) {
                    g_94b4 = v;
                    fn_06_5318();
                }
            }
            break;
        case 0x70:
            show_help(5L);
            break;
        case IDOK:
            if (!fn_06_301a()) {
                char buf[100];

                res = fn_06_5260(buf);
                if (res == 1)
                    fn_06_4f46();
                else if (res == 2)
                    fn_06_511c();
            }
            break;
        }
        break;
    }
    case WM_SYSCOMMAND:
        switch (cmd = wParam & 0xfff0) {
        case SC_CLOSE:
            PostMessage(main_window, WM_SYSCOMMAND, SC_CLOSE, 0L);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;
    }
    return 0;
}

/* Creates the child controls of the load/save dialog window [inferred]. */
/* 6:23d4 */
void fn_06_23d4(void)
{
    int16_t h;
    int16_t sel;
    RECT rc;
    HWND hwnd;
    HDC hdc;
    char test[] = "Test";
    char buf[40];
    HGDIOBJ oldfont;

    EnableWindow(main_window, FALSE);
    if (!g_6aec[0])
        g_6aec[0] = load_dll_bitmap("FLDR");
    if (!g_6aec[1])
        g_6aec[1] = load_dll_bitmap("FILES");
    GetClientRect(nav_window, &rc);

    LoadString(lang_module, 0x85f, buf, 40);
    hwnd = CreateWindow("button", buf, 0x50030000L, rc.right - 90, 15, 90, 26,
                        nav_window, (HMENU)1, app_instance, NULL);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x860, buf, 40);
    hwnd = CreateWindow("button", buf, 0x50010000L, rc.right - 90, 51, 90, 26,
                        nav_window, (HMENU)0x70, app_instance, NULL);
    call_ctl3d_subclass_ctl(hwnd);
    hwnd = CreateWindow("listbox", "", 0x50b30153L, 0, 0, 160, rc.bottom - 26,
                        nav_window, (HMENU)0x65, app_instance, NULL);
    SendMessage(GetDlgItem(nav_window, 0x65), 0x415, 200, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    hwnd = CreateWindow("listbox", "", 0x50a30b53L, 164, 0, rc.right - 264, rc.bottom - 26,
                        nav_window, (HMENU)0x6b, app_instance, NULL);
    SendMessage(GetDlgItem(nav_window, 0x6b), 0x416, 95, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x861, buf, 40);
    hwnd = CreateWindow("button", buf, 0x50000007L, rc.right - 90, 120, 90, 40,
                        nav_window, (HMENU)0x8c, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 1L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x862, buf, 40);
    hwnd = CreateWindow("button", buf, 0x50000007L, rc.right - 90, 120, 90, 40,
                        nav_window, (HMENU)0x93, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 1L);
    call_ctl3d_subclass_ctl(hwnd);

    hdc = GetDC(nav_window);
    oldfont = SelectObject(hdc, arial_font);
    h = HIWORD(GetTextExtent(hdc, test, 4));
    SelectObject(hdc, oldfont);
    ReleaseDC(main_window, hdc);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 120, 60,
                        ((g_94b8 = h) + 10) * 3, nav_window, (HMENU)0x8d, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x863, buf, 40);
    /* the game stores the 0 into the hdc slot here [sic] */
    SendMessage(hwnd, CB_ADDSTRING, hdc = 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x864, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x865, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x866, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "Racers", 1, ini_name), 0L);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 120, 60,
                        (g_94b8 + 10) * 3, nav_window, (HMENU)0x91, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x867, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x868, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x869, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "Duelers", 0, ini_name), 0L);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 150, 60,
                        (g_94b8 + 10) * 3, nav_window, (HMENU)0x8e, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x86a, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x86b, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x86c, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "RaceDiff", 0, ini_name), 0L);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 150, 60,
                        (g_94b8 + 10) * 3, nav_window, (HMENU)0x92, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x86a, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x86b, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x86c, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "DuelDiff", 0, ini_name), 0L);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 180, 60,
                        (g_94b8 + 10) * 3, nav_window, (HMENU)0x8f, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x86d, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x86e, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x86f, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "RaceLaps", 1, ini_name), 0L);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 180, 60,
                        (g_94b8 + 5) * 6, nav_window, (HMENU)0x90, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x870, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x871, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x872, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x873, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x874, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x875, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "RaceOpp", 2, ini_name), 0L);

    hwnd = CreateWindow("combobox", "", 0x50210003L, rc.right - 60, 180, 60,
                        (g_94b8 + 5) * 6, nav_window, (HMENU)0x94, app_instance, NULL);
    SendMessage(hwnd, WM_SETFONT, arial_font, 0L);
    call_ctl3d_subclass_ctl(hwnd);
    LoadString(lang_module, 0x876, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x877, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x872, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x873, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x878, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    LoadString(lang_module, 0x879, buf, 40);
    SendMessage(hwnd, CB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    SendMessage(hwnd, CB_SETCURSEL, sel = GetPrivateProfileInt(app_name, "DuelOpp", 2, ini_name), 0L);

    fn_06_37ca();
    fn_06_5318();
    if (g_0d20) {
        play_sound(0x6e);
        play_sound(0x4d);
    }
}

/* Fills the drive/track list box of the load window [inferred]. */
/* 6:37ca */
void fn_06_37ca(void)
{
    int16_t i;
    int16_t j;
    int16_t n;
    int16_t a;
    int16_t b;
    int16_t cnt;
    int16_t lim;
    char buf[110];
    char s[110];
    HWND list;
    int16_t found;

    duel_mode = race_mode = 0;
    ini_tree = GetPrivateProfileInt(app_name, "Tree", 0, ini_name);
    if (registration_state != -1 && registration_state != 2)
        g_94b2 = 0;
    else
        g_94b2 = 1;
    g_94b6 = 0;
    list = GetDlgItem(nav_window, 0x65);
    SendMessage(list, WM_SETREDRAW, 0, 0L);
    SendMessage(list, LB_RESETCONTENT, 0, (LPARAM)(LPSTR)"");
    lstrcpy(buf, "");
    lstrcat(buf, g_0d18);
    found = fn_06_45be(buf);
    a = 0;
    if (fn_06_4748(buf) && fn_06_4650(buf))
        a = 1;
    if (!found)
        b = 2;
    else
        b = fn_06_3f4c(buf);
    if (b < 2)
        g_94b2 = 0;
    append_three_digits(buf, 1, a, b);
    lstrcpy(s, " ");
    lstrcat(s, buf);
    SendMessage(list, LB_ADDSTRING, 0, (LPARAM)(LPSTR)s);
    g_94b6++;
    lstrcpy(buf, g_0d18);
    lstrcat(buf, "*.*");
    _dos_findfirst(buf, _A_RDONLY | _A_SYSTEM | _A_SUBDIR, (struct _find_t *)&g_69f8);
    do {
        if ((g_69f8.attrib & _A_SUBDIR) && g_69f8.name[0] != '.') {
            lstrcpy(buf, g_0d18);
            lstrcat(buf, g_69f8.name);
            if (!ini_tree || fn_06_45be(buf)) {
                a = 0;
                if (fn_06_4748(buf) && (!ini_tree || fn_06_4650(buf)))
                    a = 1;
                if ((b = fn_06_3f4c(buf)) < 2)
                    g_94b2 = 0;
                lstrcpy(buf, g_69f8.name);
                append_three_digits(buf, 1, a, b);
                SendMessage(list, LB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
                g_94b6++;
            }
        }
    } while (!_dos_findnext((struct _find_t *)&g_69f8));
    LoadString(lang_module, 0x2f8, buf, 40);
    b = a = 0;
    if (registration_state != -1 && registration_state != 2)
        b = 3;
    append_three_digits(buf, 1, a, b);
    SendMessage(list, LB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
    g_94b6++;
    if (registration_state == 3)
        lim = 1;
    else
        lim = 3;
    for (i = 0; i < lim; i++) {
        LoadString(lang_module, 0x2e4 + i, s, 40);
        lstrcpy(buf, s);
        LoadString(lang_module, 0x2e3, s, 40);
        lstrcat(buf, s);
        b = a = 0;
        if (!registration_state && i > 0 && flow_interactive)
            b = 3;
        append_three_digits(buf, 1, a, b);
        SendMessage(list, LB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
        g_94b6++;
    }
    for (i = 0; i < 1; i++) {
        LoadString(lang_module, 0x2ee + i, s, 40);
        lstrcpy(buf, s);
        LoadString(lang_module, 0x2e0, s, 40);
        lstrcat(buf, s);
        b = a = 0;
        if (!registration_state && flow_interactive)
            b = 3;
        append_three_digits(buf, 1, a, b);
        SendMessage(list, LB_ADDSTRING, 0, (LPARAM)(LPSTR)buf);
        g_94b6++;
    }
    SendMessage(list, WM_SETREDRAW, 1, 0L);
    cnt = 0;
    if (wave_number) {
        lstrcpy(g_6990, dir_records[cur_dir_record].dir_path);
        if (g_6990[1] != ':') {
            lstrcpy(s, g_6990);
            lstrcpy(g_6990, g_0d18);
            lstrcat(g_6990, s);
        }
    } else {
        g_94be = 0;
        if (g_90f8) {
            switch (demo_type) {
            case 0x208:
                lstrcpy(g_6990, g_0d18);
                break;
            case 0x209:
            case 0x20a:
                g_94be = 1;
                break;
            }
            if (g_94be) {
                GetPrivateProfileString(app_name, "Track", "", g_6990, 0x6d, ini_name);
                switch (demo_type) {
                case 0x209:
                    for (i = 0; i < 3; i++) {
                        LoadString(lang_module, 0x2e4 + i, s, 40);
                        if (!lstrcmp(s, g_6990))
                            race_mode = (i << 2) + 1;
                    }
                    break;
                case 0x20a:
                    lstrcpy(g_6990, "Dodge City");
                    for (i = 0; i < 1; i++) {
                        LoadString(lang_module, 0x2ee + i, s, 40);
                        if (!lstrcmp(s, g_6990))
                            duel_mode = (i << 2) + 1;
                    }
                    break;
                }
                switch (demo_type) {
                case 0x209:
                    LoadString(lang_module, 0x2e3, s, 40);
                    break;
                case 0x20a:
                    LoadString(lang_module, 0x2e0, s, 40);
                    break;
                }
                lstrcat(g_6990, s);
                lstrcpy(buf, g_6990);
            }
        } else
            lstrcpy(g_6990, g_0d18);
    }
    if (lstrlen(g_6990) < 4) {
        if (!flow_interactive)
            g_94b4 = 0;
        else
            g_94b4 = 1;
    } else {
        if (!g_94be) {
            for (j = 0, i = 3; i < lstrlen(g_6990); j++, i++) {
                if (!cnt)
                    buf[j] = g_6990[i];
                if (g_6990[i] == '\\') {
                    if (!cnt)
                        buf[j] = 0;
                    cnt++;
                }
            }
            buf[j] = 0;
        }
        g_94b4 = SendMessage(list, LB_FINDSTRINGEXACT, -1, (LPARAM)(LPSTR)buf);
        if (g_94b4 == -1)
            g_94b4 = SendMessage(list, LB_FINDSTRING, -1, (LPARAM)(LPSTR)buf);
        if (g_94b4 < 0) {
            g_94b4 = 0;
            lstrcat(g_6990, g_0d18);
        }
    }
    SendMessage(list, LB_SETCURSEL, g_94b4, 0L);
    if (cnt > 1) {
        lstrcpy(s, g_6990);
        j = n = 0;
        for (i = 3; i < lstrlen(s); i++) {
            if ((g_6990[i] = buf[j] = s[i]) == '\\') {
                g_6990[i + 1] = buf[j] = 0;
                if (n) {
                    g_94b4 = SendMessage(list, LB_FINDSTRINGEXACT, g_94b4, (LPARAM)(LPSTR)buf);
                    if (g_94b4 == -1)
                        g_94b4 = SendMessage(list, LB_FINDSTRING, -1, (LPARAM)(LPSTR)buf);
                    SendMessage(list, LB_SETCURSEL, g_94b4, 0L);
                }
                n++;
                if ((a = fn_06_5260(buf)) == 1)
                    fn_06_4f46();
                j = 0;
            } else
                j++;
        }
        lstrcpy(g_6990, s);
    }
}
