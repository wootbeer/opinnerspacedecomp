/* INSPACE.EXE segment 9 (selector 1040). */
#include "game.h"

int port_defenders_per_icon(int count, int wave);

COLORREF theme_heading(int shadow);

/* g_05a0 is declared long in inspace.h; read here as two ints (world
 * width and height [inferred]). */
                                       
                                       

/* Starts a wave: resets per-wave state, picks the wave's script
 * resource and builds the world map bitmap [inferred]. */
/* 9:5cca */
void fn_09_5cca(void)
{
    int16_t i;
    int16_t n;

    fn_09_8908();
    ShowWindow(main_window, SW_SHOW);
    PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
    if (flow_interactive)
        SetCursorPos(g_1d48, client_height);
    fn_02_0ba4();
    game_state = 3;
    update_main_menu();
    g_93b0 = 0;
    g_8710 = g_8714 = 0;
    fn_09_22b4(g_9e5b = 1);
    object_records[7][0].f_18 = 1;
    g_9e49 = 10;
    ambulance_ship = -1;
    g_1e88 = 0;
    fn_10_5b30();
    fn_09_0b2a();
    fn_10_506c();
    for (i = 0; i < 8; i++)
        fn_07_233c(0, i, 0);
    for (i = 0; i < 4; i++)
        g_8e34[i] = -1;
    rescale_surface(13, -1, -1, -1);
    fn_09_94ba();
    g_9496 = 1;
    for (i = n = g_9434 = dissolve_active_count = g_9146 = g_1016 = g_951a = g_965e
             = g_913c = g_913a = g_9666 = subgame_active = g_93a6 = g_666c = 0;
         i < 8; i++) {
        g_938a[i] = -1;
        g_9392[i] = 0;
        g_937a[i] = 0;
        if (object_records[0][i].f_18 == 0)
            n++;
    }
    g_0992 += n * 4;
    for (i = 0; i < 8; i++)
        g_8680[i] = -1;
    g_9680 = g_9682 = 0;
    g_8e00 = g_8e04 = 0;
    wave_number++;
    fn_09_6624();
    wave_number--;
    if (n != 0) {
        if ((int16_t)(n * g_932e * 4 + g_0992) > (int16_t)(g_932a + 10))
            g_932e = max(0, (int16_t)(g_932a - g_0992 + 20) / (int16_t)(n * 4));
    } else
        g_932e = 0;
    if (ini_complex == 0)
        g_932e = min(g_932e, 1);
    else if (ini_complex == 1)
        g_932e = min(g_932e, 2);
    g_932e = port_defenders_per_icon(g_932e, wave_number + 1);
    g_0992 += n * g_932e * 4;
    object_counts[2] = g_932e * 8;
    if (in_demons_gate) {
        g_93b4 = LoadResource(lang_module, FindResource(lang_module, MAKEINTRESOURCE(0x66), MAKEINTRESOURCE(5000)));
        briefing_text = LockResource(g_93b4);
    } else if (race_mode) {
        g_93b4 = LoadResource(lang_module, FindResource(lang_module, MAKEINTRESOURCE(0x67), MAKEINTRESOURCE(5000)));
        briefing_text = LockResource(g_93b4);
    } else if (duel_mode) {
        g_93b4 = LoadResource(lang_module, FindResource(lang_module, MAKEINTRESOURCE(0x68), MAKEINTRESOURCE(5000)));
        briefing_text = LockResource(g_93b4);
    } else if (wave_number == 0) {
        g_93b4 = LoadResource(lang_module, FindResource(lang_module, MAKEINTRESOURCE(0x65), MAKEINTRESOURCE(5000)));
        briefing_text = LockResource(g_93b4);
    } else {
        g_93a8 = GlobalAlloc(GHND, 2000);
        briefing_text = GlobalLock(g_93a8);
        fn_09_91b0();
    }
    if (g_93d0) {
        SelectObject(g_93d0, g_93ca);
        if (game_palette)
            SelectPalette(g_93d0, g_93d2, 0);
        DeleteDC(g_93d0);
        DeleteObject(g_93c8);
        g_93c8 = g_93d0 = 0;
    }
    wave_number++;
    if (g_9320 == 6) {
        g_93c8 = world_map(g_0a72, g_0a74, 0, g_9322, -1, -1, 0);
        g_93d0 = CreateCompatibleDC(main_dc);
        g_93ca = SelectObject(g_93d0, g_93c8);
        if (game_palette)
            g_93d2 = SelectPalette(g_93d0, (HPALETTE)game_palette, 0);
        if (g_94a8 == 0)
            for (i = 0; i < g_9ebc[g_9322]; i++)
                world_map(g_0a72, g_0a74, 0, g_9322, 8, g_9eb9[g_9322] + g_9318 * 2 + i, 0);
        BitBlt(radar_dc, 0, 0, g_0a72, g_0a74, g_93d0, 0, 0, SRCCOPY);
        if (flow_interactive)
            play_mode = 0;
        g_94ca = wave_number;
    }
    if (in_demons_gate && flow_interactive)
        play_mode = 0;
    draw_briefing_panel_with_esc_prompt(1);
}

/* Starts a race wave: start positions (or random free spots) for the
 * racers, the weapon-pickup chance g_913e and the player's tables
 * [inferred]. */
/* 9:60bc */
void fn_09_60bc(void)
{
    int16_t i;
    int16_t t;
    int16_t j;
    int16_t cls;
    int16_t music;
    RECT r1;
    RECT r2;
    RECT r3;
    int16_t hit;
    char buf[20];
    int16_t chance;
    int16_t cnt;
    int16_t w;

    fn_09_699e();
    lstrcpy(g_8630, "");
    ShowWindow(main_window, SW_SHOW);
    PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
    game_state = 1;
    info_mode = 2;
    g_9e49 = 10;
    g_93a4 = 0;
    fn_08_190e();
    fn_13_2dcc();
    g_a197 = 0;
    g_913e = 0;
    if (g_9334 > 4 && in_demons_gate == 0 && g_9320 != 6 && g_9320 != 7 && registration_state != 0 && registration_state != 3
        && ((int16_t)(g_0992 + 30) < g_932a || (int16_t)(wave_number - g_93ac) > 15)) {
        for (i = cnt = 0; i < smarts[main_ship].weapon_count; i++) {
            w = smarts[main_ship].weapon[i];
            if (w == 0x18 || w == 0x19 || w == 0x17 || w == 0x16)
                cnt++;
            if (w == 0x1a)
                cnt += 2;
        }
        if ((int16_t)(wave_number - g_93ac) > 4 && cnt < 4) {
            chance = ((wave_number - g_93ac - 3) * 2 + g_9334) * 2;
            for (i = 1; i <= smarts[main_ship].weapon_count; i++)
                if (smarts[main_ship].weapon[i] >= 0x16 && smarts[main_ship].weapon[i] <= 0x1a)
                    chance = (int16_t)(chance * 4) / 5;
            if (rand() % 100 < chance)
                g_913e = 1;
        }
    }
    for (i = 0; i <= last_smart; i++) {
        object_records[14][i].screen_pos.y = -100;
        hit = 0;
        if (g_94b0 == 0) {
            for (t = 0; t <= 8; t++)
                if (i != main_ship && dir_records[cur_dir_record].f_1c0[t] == smarts[i].pilot)
                    hit = 1;
        }
        if (hit != 0 && g_9320 != 6) {
            do {
                object_records[14][i].pos.x = rand() % (LO16(map_size)) * 8;
                object_records[14][i].pos.y = rand() % (HI16(map_size)) * 8;
                SetRect(&r1, object_records[14][i].pos.x, object_records[14][i].pos.y,
                        object_records[14][i].pos.x + object_records[14][i].world_size, object_records[14][i].pos.y + object_records[14][i].world_size);
                for (t = hit = 0; t < 14; t++)
                    for (j = 0; j < (&object_live_counts[0])[t]; j++) {
                        SetRect(&r2, object_records[t][j].pos.x, object_records[t][j].pos.y,
                                object_records[t][j].pos.x + object_records[t][j].world_size,
                                object_records[t][j].pos.y + object_records[t][j].world_size);
                        if (IntersectRect(&r3, &r1, &r2))
                            hit = 1;
                    }
            } while (hit);
            object_records[14][i].f_18 = 0;
            object_records[14][i].vx = rand() % 60 - 30;
            object_records[14][i].vy = rand() % 60 - 30;
            smarts[i].f_088 = GetCurrentTime();
        } else {
            object_records[14][i].pos.x = -1000;
            object_records[14][i].pos.y = (-10 - i) * 100;
            if (i == main_ship) {
                object_records[14][i].pos = object_records[12][0].pos;
                fn_08_0000();
            }
            object_records[14][i].f_18 = 100;
            smarts[i].f_088 = GetCurrentTime() + (int32_t)i * 500000;
            object_records[14][i].vx = 0;
            object_records[14][i].vy = -30;
        }
        if (ship_classes[smarts[i].cls].team != 7 || smarts[i].enemy_attitude != 0)
            smarts[i].f_0cd = -1;
    }
    fn_08_4d94((int32_t *)&smarts[main_ship].f_088, (int32_t *)&smarts[0].f_088);
    fn_03_045a(2);
    fn_11_3cc2(main_ship);
    info_mode = 2;
    g_9648 = 0;
    if (wave_number <= 1) {
        for (i = 0; i < 2; i++)
            (&smarts[main_ship].friend_attitude)[i] = 2;
        smarts[main_ship].destroyed = smarts[main_ship].captured = 0;
    }
    if (g_9320 == 7)
        g_6670[0].f_1a = 0;
    g_9370 = smarts[main_ship].captured;
    g_9372 = smarts[main_ship].destroyed;
    for (i = g_964c = g_934e = 0; i < 2; i++)
        g_9374[i] = (&smarts[main_ship].friend_attitude)[i];
    cls = ship_classes[smarts[main_ship].cls].team;
    for (i = 0; i < 8; i++)
        g_9350[i] = team_relations[i][cls];
    for (i = 0; i < 8; i++)
        g_9360[i] = attitude_to(i, main_ship);
    g_93b6 = -1;
    if (race_mode)
        music = 3;
    else if (in_demons_gate)
        music = 7;
    else if (duel_mode)
        music = 7;
    else
        music = 1;
    play_music(music, 1);
    debug_print("start wave iMainSmart = ");
    int_to_str(main_ship, buf);
    debug_print(buf);
    debug_print("\n\r");
}

/* 9:699e */
void fn_09_699e(void)
{
    if (g_93b4) {
        if (briefing_text) {
            GlobalUnlock(g_93b4);
            briefing_text = 0;
        }
        FreeResource(g_93b4);
        g_93b4 = 0;
    } else if (g_93a8) {
        if (briefing_text) {
            GlobalUnlock(g_93a8);
            briefing_text = 0;
        }
        GlobalFree(g_93a8);
        g_93a8 = 0;
    }
}

/* 9:6a12 */
void draw_game_over(void)
{
    char buf[80];

    if (flow_interactive == 0)
        return;
    load_lang_string(0x145, buf);
    draw_letters(0, 6, 0x020080ffL, LO16(view_size) / 2, client_height / 2 - 175, buf);
    format_string(buf, 0x9e4, 1, wave_number);
    draw_letters(0, 0, 0x8000L, LO16(view_size) / 2 - 240, client_height / 2 - 115, buf);
    format_string(buf, 0x9e5, 1);
    draw_letters(0, 0, 0x8000L, LO16(view_size) / 2 - 240, client_height / 2 - 85, buf);
    format_string(buf, 0x9e6, 1, smarts[main_ship].captured);
    draw_letters(0, 2, 0x8000L, LO16(view_size) / 2 + 124, client_height / 2 - 85, buf);
    format_string(buf, 0x9e7, 1, smarts[main_ship].destroyed);
    draw_letters(0, 2, 0x8000L, LO16(view_size) / 2 + 124, client_height / 2 - 55, buf);
    format_string(buf, 0x9e8, 1, game_score);
    draw_letters(0, 6, 0xffL, LO16(view_size) / 2, client_height / 2 + 65, buf);
}

/* 9:6bc2 */
void fn_09_6bc2(void)
{
    int16_t i;
    int16_t j;

    play_music(-1, 1);
    g_1e74 = 0;
    if (g_9320 == 6) {
        for (i = 0; i <= last_smart; i++) {
            if (smarts[i].goal.a == 0 && i != main_ship) {
                for (j = 0; j < object_live_counts[0]; j++) {
                    if (object_records[0][j].f_18 == 0) {
                        smarts[i].resources += (int16_t)(object_records[0][j].damage * -90) / 210 + 100;
                        smarts[i].captured++;
                        count_icon(j, 1);
                    }
                }
            }
        }
    }
    if (g_93a4) {
        game_state = 8;
        g_929c = 0;
        fn_16_6928(0);
        g_9346 = -1;
        for (i = 0; i <= last_smart; i++) {
            if (ship_classes[smarts[i].cls].team == 7 && smarts[i].enemy_attitude == 0
                && smarts[i].f_056 == main_ship)
                smarts[i].flag = 0;
        }
    } else
        fn_09_6cc4(0);
}

/* 9:6cc4 */
void fn_09_6cc4(int16_t flag)
{
    int16_t i;
    int16_t j;

    free_sound_waves();
    child_windows_cmd(1);
    g_1e74 = 0;
    game_state = 2;
    g_92e4 = 0;
    if (g_9320 == 6)
        refuel_ships();
    if (g_92e0) {
        GlobalUnlock(g_92e0);
        g_3d4c = 0;
        GlobalFree(g_92e0);
        g_92e0 = 0;
    }
    fn_09_1092();
    for (i = 0; i <= 14; i++)
        for (j = 0; j < object_counts[i]; j++)
            free_object_mem_dc(i, j);
    destroy_panel_windows();
    fn_07_49b6();
    PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
    g_93b2 = g_9332;
    fn_09_2828();
    fn_06_7266();
    g_94c4 = 1;
    g_9330 = 0;
    if (flag)
        draw_debriefing(1);
}

/* 9:6db0 */
void refuel_ships(void)
{
    int16_t i;

    for (i = 0; i <= last_smart; i++)
        smarts[i].fuel = ship_classes[smarts[i].cls].fuel_max;
}

/* 9:6dec */
void draw_debriefing(int16_t force)
{
    char buf[140];
    int16_t r = 0;
    int16_t left;
    int16_t right;
    int16_t clip;

    clip = 0;
    if (flow_interactive == 0 || g_1e70 == now_ms)
        return;
    if (force || text_buf == 0) {
        SetRect((RECT *)&g_6084, LO16(view_size) / 2 - 290, client_height / 2 - 173, LO16(view_size) / 2 + 290, client_height / 2 + 173);
        left = max((int16_t)(g_6084.left - 6), 0);
        right = min((int16_t)(g_6084.right + 6), LO16(view_size));
        draw_bevel_frame(2, g_6084.left - 6, g_6084.top - 15, g_6084.right + 6, g_6084.bottom + 6);
        draw_bevel_frame(-1, left, g_6084.top - 15, right, g_6084.top + 10);
        format_string(buf, 0xbbb, 1, wave_number);
        draw_arial_text(main_dc, left + 5, g_6084.top - 13, 22, 10, 0, buf);
        load_lang_string(0x8be, buf);
        draw_arial_text(main_dc, right - 7, g_6084.top - 6, 14, 0, 2, buf);
        g_5000 = g_6084.left + 14;
        g_5002 = g_6084.top + 18;
        if (g_93ae) {
            DeleteObject(g_93ae);
            g_93ae = 0;
        }
        g_93ae = CreateRectRgn(g_6084.left, g_5002, g_6084.right, g_6084.bottom);
        clip = 1;
        SelectClipRgn(main_dc, g_93ae);
        if (text_buf == 0)
            fn_17_30b0(11, 3500L);
        else
            fn_17_2c5a(1, 1);
    }
    if (clip == 0)
        SelectClipRgn(main_dc, g_93ae);
    if (text_buf)
        r = fn_17_2c5a(0, 0);
    if (play_mode && r == 1)
        g_1e74 = now_ms + 3000;
}

/* Builds the end-of-race / end-of-level report text in g_6078 [inferred]. */
/* 9:6fee */
void fn_09_6fee(void)
{
    /* pad_* are unused slots in the original frame. */
    int16_t i;
    int16_t j;
    int16_t k;
    int16_t diff;
    int16_t dx;
    int16_t dy;
    int16_t best[2];
    int16_t val[2];
    int16_t cls;
    int16_t count;
    int16_t idx[3];
    int16_t score[3];
    int16_t nfound;
    int16_t rank[3];
    int16_t used[8];
    int16_t count2;
    int16_t n;
    int16_t d;
    int16_t c;
    int16_t b;
    int16_t a;
    char buf[100];
    char buf2[10];
    int16_t show;
    int16_t flag2;
    int16_t cnt[2];
    int16_t best2[2];
    int16_t f3;
    int16_t has[8];
    WORD mins[4][2];
    int16_t v;
    int16_t order[4];
    int16_t k3 = 0;
    int16_t n4;
    int16_t flag4;
    (void)rank;

    lstrcpy(text_buf, "");
    cls = ship_classes[smarts[main_ship].cls].team;
    dx = smarts[main_ship].captured - g_9370;
    dy = smarts[main_ship].destroyed - g_9372;
    if (g_38c8[1] != ':' && g_9320 == 6) {
        append_text_string(0x8bf);
        show = 1;
    } else if (g_38c8[1] != ':' && g_9320 == 7) {
        append_text_string(0x862);
        show = 0;
    } else {
        append_text_string(0x13e);
        show = 0;
        if (g_9320 == 6)
            show = 1;
    }
    append_text_string(0x221);
    lstrcat(text_buf, g_38c8);
    append_text_newline(1);
    format_string(text_buf, 0xbbc, 0, race_mode == 0, game_score);
    if (g_38c8[1] == ':' && g_9320 != 6) {
        v = g_94a6 - dir_records[cur_dir_record].icons_destroyed - dir_records[cur_dir_record].icons_captured;
        if (dir_records[cur_dir_record].f_1d0 == 2) {
            format_string(text_buf, 0xbbd, 0, (LPSTR)g_38c8, (LPSTR)player_name, g_94a6 > 20,
                       g_94a6 < 50, 0x8c2, 0x8c3);
            format_string(text_buf, 0xbbe, 0, g_94a6 > 1, g_94a6, 0x9d3, dir_records[cur_dir_record].icons_captured,
                       0x9ca, dir_records[cur_dir_record].icons_destroyed, 0x9ca);
        } else {
            format_string(text_buf, 0xbbf, 0, dir_records[cur_dir_record].icons_captured, 0x9cb, dir_records[cur_dir_record].icons_destroyed,
                       0x9cb, v == 1, 0x9cd, 0x9cc, v, 0x9d3);
        }
        append_text_newline(1);
        append_text_newline(1);
    }
    if (show) {
        DWORD ldiff;
        DWORD times[4];
        int16_t flag5;
        char buf3[60];

        n4 = (int16_t)(race_mode - 1) % 4;
        load_race_records(g_9322);
        switch (race_laps) {
        case 1:
            k3 = 0;
            break;
        case 5:
            k3 = 1;
            break;
        case 10:
            k3 = 2;
            break;
        }
        n = update_race_record(g_9322, main_ship, 0, k3, 1);
        for (i = 0; i <= n4; i++) {
            order[i] = i;
            if (object_records[14][i].f_51 == 2)
                times[i] = g_9e60[i];
            else
                times[i] = frame_count - g_9e60[i];
        }
        for (i = 0; i <= n4; i++)
            for (j = 0; j <= (int16_t)(n4 - i - 1); j++)
                if (times[order[j]] > times[order[j + 1]])
                    swap16(&order[j], &order[j + 1]);
        for (i = 0; i <= n4; i++) {
            if (ship_classes[smarts[i].cls].team != 7) {
                if (object_records[14][order[i]].f_51 == 2) {
                    format_race_time(0, g_9e60[order[i]], buf);
                    lstrcat(text_buf, buf);
                    lstrcat(text_buf, "- ");
                    format_ordinal(i + 1, buf);
                    lstrcat(text_buf, buf);
                    append_text_string(0x8c9);
                } else {
                    format_race_time(0, frame_count - g_9e60[order[i]], buf);
                    lstrcat(text_buf, buf);
                    lstrcat(text_buf, "- ");
                    append_text_string(0x8ca);
                }
                object_name(0, 14, order[i], buf, 0);
                lstrcat(text_buf, buf);
                if (order[i] == main_ship)
                    append_text_string(0x8a6);
                lstrcat(text_buf, "\t350");
                append_text_string(0x896);
                format_race_time(1, g_9e90[order[i]], buf);
                lstrcat(text_buf, buf);
                append_text_newline(0);
            }
        }
        append_text_newline(1);
        i = mins[3][0] = mins[3][1] = mins[2][0] = mins[2][1] = mins[1][0] = mins[1][1] =
            mins[0][0] = mins[0][1] = 0;
        for (; i < (int16_t)race_record_count; i++)
            for (j = 0; j < 2; j++) {
                if (k3 > 0 && race_records[i].best_times[k3][j] &&
                    (race_records[i].best_times[k3][j] < mins[0][j] || mins[0][j] == 0))
                    mins[0][j] = race_records[i].best_times[k3][j];
                if (race_records[i].best_times[0][j] &&
                    (race_records[i].best_times[0][j] < mins[1][j] || mins[1][j] == 0))
                    mins[1][j] = race_records[i].best_times[0][j];
            }
        for (j = 0; j < 2; j++) {
            if (k3 > 0)
                mins[2][j] = race_records[n].best_times[k3][j];
            mins[3][j] = race_records[n].best_times[0][j];
        }
        for (i = 0; i <= n4; i++) {
            if (i == main_ship && flow_interactive != 0)
                flag4 = 0;
            else
                flag4 = 1;
            if (object_records[14][i].f_51 != 0) {
                if (k3 > 0) {
                    update_race_record(g_9322, i, min(g_9e60[i], 0xfa00), k3, 1);
                    if (!flag4)
                        update_race_record(g_9322, i, min(g_9e60[i], 0xfa00), k3, 0);
                }
                update_race_record(g_9322, i, min(g_9e90[i], 0xfa00), 0, 1);
                if (!flag4)
                    update_race_record(g_9322, i, min(g_9e90[i], 0xfa00), 0, 0);
            }
        }
        append_text_string(0x8d0);
        append_text_newline(1);
        if (k3 > 0) {
            append_text_string(0x8cf);
            append_text_string(0x8cc);
            int_to_str(race_laps, buf2);
            lstrcat(text_buf, buf2);
            append_text_string(0x8cb);
            lstrcat(text_buf, "S):\t350");
            format_race_time(0, mins[0][1], buf);
            lstrcat(text_buf, buf);
            lstrcat(text_buf, "\t435");
            format_race_time(0, mins[0][0], buf);
            lstrcat(text_buf, buf);
            append_text_newline(1);
            object_name(0, 14, main_ship, buf, 0);
            lstrcat(text_buf, buf);
            append_text_string(0x8cc);
            lstrcat(text_buf, buf2);
            append_text_string(0x8cb);
            lstrcat(text_buf, "S):\t350");
            format_race_time(0, mins[2][1], buf);
            lstrcat(text_buf, buf);
            lstrcat(text_buf, "\t435");
            format_race_time(0, mins[2][0], buf);
            lstrcat(text_buf, buf);
            append_text_newline(1);
        }
        append_text_string(0x8cf);
        append_text_string(0x8cd);
        append_text_string(0x221);
        lstrcat(text_buf, "\t350");
        format_race_time(0, mins[1][1], buf);
        lstrcat(text_buf, buf);
        lstrcat(text_buf, "\t435");
        format_race_time(0, mins[1][0], buf);
        lstrcat(text_buf, buf);
        append_text_newline(1);
        object_name(0, 14, main_ship, buf, 0);
        lstrcat(text_buf, buf);
        append_text_string(0x8cd);
        append_text_string(0x221);
        lstrcat(text_buf, "\t350");
        format_race_time(0, mins[3][1], buf);
        lstrcat(text_buf, buf);
        lstrcat(text_buf, "\t435");
        format_race_time(0, mins[3][0], buf);
        lstrcat(text_buf, buf);
        append_text_newline(1);
        append_text_newline(1);
        if (n4 != 0 && object_records[14][main_ship].f_51 == 2) {
            flag5 = 0;
            if (order[0] == main_ship) {
                if (object_records[14][order[1]].f_51 == 2) {
                    ldiff = g_9e60[order[1]] - g_9e60[order[0]];
                    format_race_time(1, ldiff, buf);
                    object_name(0, 14, order[1], buf3, 0);
                    flag5 = 1;
                }
                format_string(text_buf, 0xbc0, 0, (LPSTR)player_name, flag5, (LPSTR)buf3, (LPSTR)buf);
            } else {
                ldiff = g_9e60[main_ship] - g_9e60[order[0]];
                format_race_time(1, ldiff, buf);
                object_name(0, 14, order[0], buf3, 0);
                format_string(text_buf, 0xbc1, 0, (LPSTR)buf3, (LPSTR)buf);
            }
        }
        if (object_records[14][main_ship].f_51 == 2) {
            i = mins[3][0] = mins[3][1] = mins[2][0] = mins[2][1] = mins[1][0] = mins[1][1] =
                mins[0][0] = mins[0][1] = 0;
            for (; i < (int16_t)race_record_count; i++)
                for (j = 0; j < 2; j++) {
                    if (k3 > 0 && race_records[i].best_times[k3][j] &&
                        (race_records[i].best_times[k3][j] < mins[0][j] || mins[0][j] == 0))
                        mins[0][j] = race_records[i].best_times[k3][j];
                    if (race_records[i].best_times[0][j] &&
                        (race_records[i].best_times[0][j] < mins[1][j] || mins[1][j] == 0))
                        mins[1][j] = race_records[i].best_times[0][j];
                }
            for (j = 0; j < 2; j++) {
                if (k3 > 0)
                    mins[2][j] = race_records[n].best_times[k3][j];
                mins[3][j] = race_records[n].best_times[0][j];
            }
            a = b = d = 0;
            if (k3 > 0) {
                if (g_9e60[main_ship] <= (uint32_t)mins[0][1]) {
                    a = 1;
                    d++;
                } else if (g_9e60[main_ship] <= (uint32_t)mins[0][0]) {
                    a = 1;
                    b = 1;
                    d++;
                }
                if (g_9e60[main_ship] <= (uint32_t)mins[2][1])
                    d++;
                else if (g_9e60[main_ship] <= (uint32_t)mins[2][0]) {
                    b = 1;
                    d++;
                }
                if (d != 0) {
                    if (a != 0)
                        LoadString(lang_module, 0x8d7, buf, 40);
                    else {
                        object_name(0, 14, main_ship, buf, 0);
                        lstrcat(buf, "S!  ");
                    }
                    format_string(text_buf, 0xbc7, 0, race_laps, b, (LPSTR)buf);
                }
            }
            a = b = c = 0;
            if (g_9e90[main_ship] <= (uint32_t)mins[1][1]) {
                a = 1;
                c++;
            } else if (g_9e90[main_ship] <= (uint32_t)mins[1][0]) {
                a = 1;
                b = 1;
                c++;
            }
            if (g_9e90[main_ship] <= (uint32_t)mins[3][1])
                c++;
            else if (g_9e90[main_ship] <= (uint32_t)mins[3][0]) {
                b = 1;
                c++;
            }
            if (c != 0) {
                if (a != 0)
                    LoadString(lang_module, 0x8d7, buf, 40);
                else {
                    object_name(0, 14, main_ship, buf, 0);
                    lstrcat(buf, "S!  ");
                }
                format_string(text_buf, 0xbc8, 0, d, b, (LPSTR)buf);
            }
        } else if (object_records[14][main_ship].f_51 == 0)
            append_text_string(0x8db);
        save_race_records(g_9322);
        free_race_records();
    } else {

        format_string(text_buf, 0xbc2, 0, g_9320 == 7, 0x366, 0x7cd, g_934e >= 60, g_934e / 60,
                   0x9ce, g_934e - g_934e / 60 * 60, 0x9cf);
        if (g_9320 == 7) {
            format_string(text_buf, 0xbc3, 0);
            format_string(text_buf, 0xbca, 0, g_9680, 0x9d0, g_8e00, g_9682, 0x9d1, g_8e04);
            if (g_8e00 / last_smart < g_8e04 * 3 / 4) {
                append_text_string(0x7cb);
                f3 = 0;
            } else if (g_8e00 / last_smart > g_8e04 * 6) {
                if (last_smart == 1)
                    append_text_string(0x7c3);
                else
                    append_text_string(0x7c4);
                f3 = 1;
            } else if (g_8e00 / last_smart > g_8e04 * 3) {
                if (last_smart == 1)
                    append_text_string(0x7c1);
                else
                    append_text_string(0x7c2);
                f3 = 1;
            } else if (g_8e00 / last_smart > g_8e04 * 3 / 2) {
                if (last_smart == 1)
                    append_text_string(0x7bf);
                else
                    append_text_string(0x7c0);
                f3 = 1;
            } else {
                append_text_string(0x7cc);
                f3 = 0;
            }
            if (smarts[main_ship].system_pct[0] < 40)
                append_text_string(f3 + 0x646);
            else if (smarts[main_ship].system_pct[0] < 70)
                append_text_string(f3 + 0x648);
            else
                append_text_string(f3 + 0x64a);
            return;
        }
        format_string(text_buf, 0xbc4, 0, dx, dx, 0x9d3, dy, dy, 0x9d3, dx == 0 && dy == 0);
        for (i = 0; i < 8; i++)
            used[i] = -1;
        for (j = f3 = count2 = 0; j <= last_smart; j++)
            if (ship_classes[smarts[j].cls].team == 7 && object_records[14][j].f_18 != 100) {
                f3 = 1;
                break;
            }
        if (f3) {
            for (i = 0; i < 3; i++)
                if (g_4eec[7][i] == player_pilot && g_4fd0[7][i] == wave_number)
                    count2++;
            if (count2) {
                get_team_name(7, buf);
                format_string(text_buf, 0xbc5, 0, buf);
            }
        }
        for (i = count2 = 0; i <= last_smart; i++) {
            if (ship_classes[smarts[i].cls].team != 7 && smarts[i].flag == 0) {
                object_name(0, 14, i, buf, 1);
                format_string(text_buf, 0xbc6, 0, ship_classes[smarts[i].cls].team == cls, (LPSTR)buf,
                           ship_classes[smarts[i].cls].team == cls);
                /* The three copies of the lstrcat tail are merged by the
                 * compiler; one shared tail (join or goto) gives other code. */
                if (smarts[i].f_006 != 14 || smarts[i].f_008 != i) {
                    char buf3[60];

                    LoadString(lang_module, 0x36f, buf, 40);
                    if (smarts[i].f_006 == 14) {
                        if (smarts[i].f_008 == main_ship) {
                            LoadString(lang_module, 0x375, buf3, 40);
                            lstrcat(buf, buf3);
                            lstrcat(buf, g_09ee);
                            lstrcat(text_buf, buf);
                            continue;
                        }
                        object_name(1, smarts[i].f_006, smarts[i].f_008, buf3, 1);
                        lstrcat(buf, buf3);
                        lstrcat(buf, g_09ee);
                        lstrcat(text_buf, buf);
                        continue;
                    }
                    object_name(1, smarts[i].f_006, smarts[i].f_008, buf3, 2);
                    lstrcat(buf, buf3);
                    lstrcat(buf, g_09ee);
                    lstrcat(text_buf, buf);
                    continue;
                }
                append_text_string(rand() % 3 + 0x907);
                lstrcat(text_buf, g_09ee);
            }
        }
        idx[0] = idx[1] = idx[2] = -1;
        for (k = nfound = 0; k < 3; k++)
            for (i = score[k] = 0; i <= last_smart; i++) {
                int16_t sum;
                int16_t ok;

                if (i != main_ship && ship_classes[smarts[i].cls].team != 7) {
                    for (j = sum = 0; j < 8; j++)
                        sum += smarts[i].f_0f6[main_ship][j];
                    if (score[k] < sum && i != idx[0] && i != idx[1] &&
                        smarts[i].f_0ee[main_ship] != 3 && smarts[i].f_0ee[main_ship] != 0) {
                        ok = 1;
                        for (j = 0; j < 8; j++)
                            if (used[j] == i)
                                ok = 0;
                        if (ok) {
                            score[k] = sum;
                            idx[k] = i;
                            nfound = k + 1;
                        }
                    }
                }
            }
        if (nfound) {
            for (i = 0; i < nfound; i++) {
                char buf3[60];
                int16_t strid = 0;

                switch (smarts[idx[i]].f_0ee[main_ship]) {
                case 8:
                    strid = 0x385;
                    break;
                case 7:
                    strid = 0x38b;
                    break;
                case 5:
                    strid = 0x386;
                    break;
                case 1:
                    if (smarts[idx[i]].flag == 0 && smarts[idx[i]].f_006 == 14 &&
                        smarts[idx[i]].f_008 == main_ship)
                        strid = 0x37d;
                    else
                        strid = 0x384;
                    break;
                case 2:
                    strid = 0x38a;
                    break;
                case 3:
                    strid = 0x387;
                    break;
                case 4:
                    strid = 0x388;
                    break;
                case 6:
                    strid = 0x389;
                    break;
                }
                object_name(0, 14, idx[i], buf, 1);
                get_team_name(ship_classes[smarts[idx[i]].cls].team, buf3);
                format_string(text_buf, 0xbc9, 0, strid, ship_classes[smarts[idx[i]].cls].team == cls,
                           (LPSTR)buf, ship_classes[smarts[idx[i]].cls].team != cls, (LPSTR)buf3);
                if ((smarts[idx[i]].relations + 8)[main_ship] > 5)
                    fn_09_8838(idx[i]);
            }
        }
        append_text_newline(1);
        append_text_newline(1);
        for (i = 0; i < 2; i++) {
            val[i] = 0;
            best[i] = -1;
        }
        for (i = 0; i < 8; i++)
            for (j = has[i] = 0; j <= last_smart; j++)
                if (ship_classes[smarts[j].cls].team == i)
                    has[i] = 1;
        cls = ship_classes[smarts[main_ship].cls].team;
        for (j = count = 0; j < 2; j++)
            for (i = 0; i < 8; i++) {
                if (i != cls && has[i] && (j == 0 || best[0] != i)) {
                    diff = team_relations[i][cls] - g_9350[i];
                    if (team_relations[i][cls] < -250)
                        rank[j] = 4;
                    else if (team_relations[i][cls] < -80)
                        rank[j] = 3;
                    else if (team_relations[i][cls] < 80)
                        rank[j] = 2;
                    else if (team_relations[i][cls] < 250)
                        rank[j] = 1;
                    else
                        rank[j] = 0;
                    for (k = cnt[j] = 0; k < 3; k++)
                        if (g_4eec[i][k] == player_pilot && g_4fd0[i][k] == wave_number)
                            cnt[j]++;
                    if (abs_int16(diff - cnt[j] * 50) > abs_int16(val[j]) || cnt[j] != 0) {
                        best2[j] = cnt[j];
                        val[j] = diff;
                        best[j] = i;
                        count++;
                    }
                }
            }
        if (count) {
            append_text_string(0x9d2);
            get_team_name(best[0], buf);
            lstrcat(text_buf, buf);
            if (count > 1 && ((val[0] < 0 && val[1] < 0) || (val[0] > 0 && val[1] > 0) ||
                              (best2[0] != 0 && best2[1] == best2[0]))) {
                flag2 = 1;
                lstrcat(text_buf, " ");
                append_text_string(0x31b);
                append_text_string(0x9d2);
                get_team_name(best[1], buf);
                lstrcat(text_buf, buf);
            } else
                flag2 = 0;
            if (best2[0] != 0) {
                append_text_string(0x395);
                if (best2[0] == 2)
                    append_text_string(0x396);
                else if (best2[0] > 2)
                    append_text_string(0x397);
                append_text_string(0x374);
            } else {
                append_text_string(0x31e);
                if (val[0] < 0)
                    append_text_string(0x36e);
                else
                    append_text_string(0x31f);
                append_text_string(0xf8);
            }
            if (!flag2 && count > 1) {
                lstrcat(text_buf, " ");
                append_text_string(0x31b);
                append_text_string(0x9d2);
                get_team_name(best[1], buf);
                lstrcat(text_buf, buf);
                if (best2[1] != 0) {
                    if (best2[1] == 2)
                        append_text_string(0x396);
                    else if (best2[1] > 2)
                        append_text_string(0x397);
                    append_text_string(0x374);
                } else {
                    append_text_string(0x31e);
                    if (val[1] < 0)
                        append_text_string(0x36e);
                    else
                        append_text_string(0x31f);
                    append_text_string(0xf8);
                }
            }
            lstrcat(text_buf, g_09ee);
        } else
            append_text_string(0x315);
        if (g_93b6 != -1) {
            append_text_newline(1);
            append_text_newline(1);
            object_name(1, 14, smart_of_pilot(g_93b6, last_smart), buf, 1);
            lstrcat(text_buf, buf);
            append_text_string(0x275);
        }
    }
}

/* 9:8838 */
void fn_09_8838(int16_t n)
{
    char buf[50];

    if (smarts[n].flag) {
        object_name(0, 14, n, buf, 1);
        lstrcat(text_buf, buf);
        if (smarts[n].f_0ee[main_ship] <= 5)
            append_text_string(0x372);
        else
            append_text_string(0x371);
        lstrcat(text_buf, ". ");
    }
}

/* 9:88ba */
int16_t abs_int16(int16_t x)
{
    if (x >= 0)
        return x;
    return -x;
}

/* 9:88dc */
int32_t abs32(int32_t x)
{
    if (x >= 0)
        return x;
    return -x;
}

/* 9:8908 */
void fn_09_8908(void)
{
    free_text_buf();
    if (g_93ae) {
        DeleteObject(g_93ae);
        g_93ae = 0;
    }
}

/* 9:8934 */
void draw_briefing_panel_with_esc_prompt(int16_t a)
{
    char buf[120];
    int16_t left;
    int16_t right;
    int16_t y;
    int16_t h;
    int16_t w;

    if (LO16(view_size) < 640)
        w = LO16(view_size) + 20;
    else
        w = min((int16_t)(LO16(view_size) - 20), 620);
    if (client_height < 440)
        h = client_height + 20;
    else
        h = min((int16_t)(client_height - 20), 460);
    g_6084.left = LO16(view_size) / 2 - w / 2;
    g_6084.right = g_6084.left + w;
    g_6084.top = client_height / 2 - h / 2;
    g_6084.bottom = g_6084.top + h - 180;
    if (client_height > 400)
        g_6084.top = max(g_6084.top, 15);
    g_607c.left = LO16(view_size) / 2 - w / 2;
    g_607c.right = g_607c.left + w;
    g_607c.top = g_6084.bottom;
    g_607c.bottom = g_607c.top + 180;
    left = max(g_6084.left, 0);
    right = min(g_6084.right, LO16(view_size));
    if (g_8f70 == 0 && g_90f8 == 0) {
        draw_bevel_frame(2, g_6084.left, g_6084.top - 15, g_6084.right, g_607c.bottom);
        draw_bevel_frame(-1, left, g_6084.top - 15, right, g_6084.top + 10);
        draw_bevel_frame(-1, left, g_607c.top + 20, right, g_607c.top + 40);
        format_string(buf, 0x9e9, 1, wave_number);
        draw_arial_text(main_dc, left + 5, g_6084.top - 13, 22, 10, 0, buf);
        load_lang_string(0x8dc, buf);
        draw_arial_text(main_dc, right - 7, g_6084.top - 6, 14, 0, 2, buf);
        y = g_607c.top + 22;
        lstrcpy(buf, g_38c8);
        draw_arial_text(main_dc, left + 5, y, 15, 8, 0, buf);
        if (g_91fe) {
            format_string(buf, 0x90c, 1, g_91fe, 0x9d3);
            draw_arial_text(main_dc, right - 5, y, 15, 8, 2, buf);
        }
    }
    g_6084.left += 6;
    g_6084.right -= 6;
    g_6084.top += 11;
    g_6084.bottom = g_607c.top + 9;
    if (g_93ae) {
        DeleteObject(g_93ae);
        g_93ae = 0;
    }
    g_93ae = CreateRectRgn(g_6084.left, g_6084.top, g_6084.right, g_6084.bottom);
    g_93aa = 0;
    fn_17_0000(a == 0, 1);
}

/* 9:8bec */
void draw_arial_text(HDC hdc, int16_t x, int16_t y, int16_t size, int16_t width, UINT align, LPSTR s)
{
    HFONT old;
    HFONT font;
    COLORREF text;
    COLORREF bk;
    int16_t shadow;

    shadow = 1;
    if (size == 13) {
        size = 14;
        shadow = 0;
    }
    if (size < 14)
        shadow = 0;
    old = SelectObject(hdc, font = CreateFont(size, width, 0, 0, 600, 0, 0, 0, 0, 0, 0,
                                              2, 0x22, "Arial"));
    bk = SetBkColor(hdc, RGB(0, 0, 0));
    SetBkMode(hdc, TRANSPARENT);
    SetTextAlign(hdc, align);
    if (shadow) {
        text = SetTextColor(hdc, theme_heading(1));
        TextOut(hdc, x + 2, y + 2, s, lstrlen(s));
    }
    text = SetTextColor(hdc, theme_heading(0));
    TextOut(hdc, x, y, s, lstrlen(s));
    SetBkColor(hdc, bk);
    SetTextColor(hdc, text);
    SelectObject(hdc, old);
    if (font)
        DeleteObject(font);
}

/* Types the briefing text g_4fcc one character per call (all of it with
 * quiet), wrapping words at the panel edge; returns 1 when the text has
 * ended [inferred]. */
/* 9:8d18 */
int16_t fn_09_8d18(int16_t init, int16_t quiet)
{
    HFONT oldfont;
    HFONT font;
    DWORD oldtext;
    DWORD oldbk;
    char buf[54];
    int16_t k;
    int16_t steps;
    int16_t h;
    int16_t margin;
    int16_t p;
    int16_t n;
    int16_t w;

    if (help_window)
        return 1;
    steps = 2;
    if (init) {
        g_1830.x = g_607c.left + 25;
        g_1830.y = g_607c.top + 55;
        if (!quiet)
            fn_15_84b0(g_1830.x + 10, g_1830.y + 10);
        g_183c = now_ms + 500;
        g_183a = g_1838 = g_0a5a = 0;
        return 0;
    }
    if (!quiet) {
        if (g_183c > now_ms)
            return g_0a5a;
        g_183c = now_ms + 50;
    } else {
        steps = 2000;
        PatBlt(main_dc, g_607c.left + 6, g_607c.top + 55, g_607c.right - g_607c.left - 12,
               g_607c.bottom - g_607c.top - 61, BLACKNESS);
    }
    if (g_0a5a) {
        g_183c = now_ms + 400;
        if (g_0a5c) {
            h = SelectObject(main_dc, CreateSolidBrush(RGB(255, 255, 0)));
            PatBlt(main_dc, g_1830.x + 4, g_1830.y + 2, 12, 15, PATCOPY);
            DeleteObject(SelectObject(main_dc, h));
        } else
            PatBlt(main_dc, g_1830.x + 4, g_1830.y + 2, 12, 15, BLACKNESS);
        g_0a5c = !g_0a5c;
        return g_0a5a;
    }
    font = CreateFont(17, 11, 0, 0, 520, 0, 0, 0, 0, 0, 0, PROOF_QUALITY,
                      VARIABLE_PITCH | FF_SWISS, "Arial");
    oldfont = SelectObject(main_dc, font);
    oldbk = SetBkColor(main_dc, 0);
    SetBkMode(main_dc, TRANSPARENT);
    SetTextAlign(main_dc, 0);
    oldtext = SetTextColor(main_dc, RGB(255, 255, 0));
    for (k = 0; k < steps; k++) {
        h = 0;
        if (briefing_text[g_1838] == ' ') {
            n = 0;
            p = g_1838;
            do
                buf[++n] = briefing_text[++p];
            while (briefing_text[p] != 0 && briefing_text[p] != ' ' && briefing_text[p] != 13);
            buf[n + 1] = 0;
            w = GetTextExtent(main_dc, buf, n) + g_1830.x;
            if (n > 5)
                margin = 9;
            else
                margin = 22;
            if ((int16_t)(g_6084.right - margin) < w)
                h = 1;
        }
        if (briefing_text[g_1838] == 13 || h) {
            g_1830.x = g_607c.left + 25;
            g_1830.y += 25;
            if (briefing_text[g_1838] == 13)
                g_1838++;
        } else {
            if (g_1838 != 0)
                PatBlt(main_dc, g_1834.x + 4, g_1834.y + 2, 12, 15, BLACKNESS);
            TextOut(main_dc, g_1830.x, g_1830.y, briefing_text + g_1838, 1);
            g_1830.x += GetTextExtent(main_dc, briefing_text + g_1838, 1);
            if (!quiet) {
                w = SelectObject(main_dc, CreateSolidBrush(RGB(255, 255, 0)));
                PatBlt(main_dc, g_1830.x + 4, g_1830.y + 2, 12, 15, PATCOPY);
                DeleteObject(SelectObject(main_dc, w));
            }
            g_1834 = g_1830;
        }
        g_1838++;
        if (!quiet)
            play_sound_at(0x2b, g_1834.x, g_1834.y, 4);
        if (briefing_text[g_1838] == 13 && briefing_text[g_1838 - 1] == 10) {
            g_183c = now_ms + 2000;
            break;
        }
        if (briefing_text[g_1838] == 0) {
            g_0a5a = 1;
            break;
        }
    }
    SetBkColor(main_dc, oldbk);
    SetTextColor(main_dc, oldtext);
    SelectObject(main_dc, oldfont);
    if (font) {
        DeleteObject(font);
        font = 0;
    }
    return g_0a5a;
}

/* 9:90fe */
BOOL graphics_wait_dlg_proc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    RECT r;
    int16_t w;
    int16_t h;
    char buf[80];
    (void)wParam;
    (void)lParam;

    switch (msg) {
    case WM_INITDIALOG:
        GetWindowRect(hDlg, &r);
        w = r.right - r.left;
        h = r.bottom - r.top;
        if (g_9518) {
            load_lang_string(0x8dd, buf);
            SetWindowText(GetDlgItem(hDlg, 0x72), buf);
        }
        MoveWindow(hDlg, GetSystemMetrics(SM_CXSCREEN) / 2 - w / 2,
                   GetSystemMetrics(SM_CYSCREEN) / 2 - h / 2, w, h, TRUE);
        break;
    }
    return FALSE;
}

/* 9:94ba */
void fn_09_94ba(void)
{
    int16_t i;

    for (i = 0; i < 8; i++) {
        if ((dir_records[cur_dir_record].f_1c0 + 8)[i])
            fn_07_2512(i, (dir_records[cur_dir_record].f_1c0 + 8)[i] - 1);
        if ((dir_records[cur_dir_record].f_1c0 + 8)[i] == 2)
            object_records[0][i].f_2f = (char)0x9c;
        if (g_9320 == 2 && (g_9334 == 0 || rand() % 3 == 0))
            fn_07_2512(i, 0);
    }
}

/* 9:955c */
int16_t load_lang_string(UINT id, LPSTR buf)
{
    return LoadString(lang_module, id, buf, 160);
}

/* 9:9580 */
void append_lang_string(UINT id, LPSTR dst)
{
    char buf[200];

    LoadString(lang_module, id, buf, 199);
    lstrcat(dst, buf);
}

/* 9:95ba */
void append_text_string(UINT id)
{
    char buf[200];

    LoadString(lang_module, id, buf, 199);
    lstrcat(text_buf, buf);
}

/* 9:95f4 */
void load_ambulance_line(UINT id)
{

    LoadString(lang_module, id, ambulance_line, 90);
}

/* 9:961a */
void fn_09_961a(UINT id)
{
    char buf[100];

    LoadString(lang_module, id, buf, 90);
    lstrcat(ambulance_line, buf);
}

/* Resets the race/session state and builds the level objects [inferred]. */
/* 9:6624 */
void fn_09_6624(void)
{
    int16_t i;
    int16_t j;

    if (g_93b0)
        return;
    g_93b0 = 1;
    if (graphics_wait_dialog) {
        g_8f64 = 0;
        DestroyWindow(graphics_wait_dialog);
        graphics_wait_dialog = 0;
    }
    if (game_state != 3 && graphics_wait_dialog == 0)
        graphics_wait_dialog = CreateDialog(lang_module, MAKEINTRESOURCE(0x65), (HWND)main_window, graphics_wait_dlg_proc);
    g_5014 = frame_count = 0;
    g_9510 = 0x65;
    for (i = 0; i < object_counts[6]; i++) {
        g_6670[i + 4].r.right = 0x191;
        object_records[6][i].f_18 = 1;
    }
    for (i = 0; i < object_counts[10]; i++) {
        object_records[10][i].f_18 = 1;
        g_65cc[i].f_04 = g_65cc[i].f_00 = -1;
    }
    for (i = 0; i < 4; i++)
        dissolves[i].type = -1;
    g_9430 = g_9456 = 0;
    for (i = 0; i < 9; i++) {
        gun_shots[i].z[1][5] = -1;
        gun_shots[i].z[1][4] = 50;
    }
    for (i = 0; i < 45; i++)
        g_1e90[i].f_00 = -1;
    for (i = 0; i < 20; i++)
        g_58bc[i].f_10 = -1;
    for (i = 0; i < object_counts[6]; i++)
        g_6670[i + 4].f_04.x = -1;
    for (i = 0; i < object_counts[g_9328]; i++) {
        g_5a4c[i].f_00 = -1;
        object_records[g_9328][i].f_18 = 1;
    }
    for (i = 0; i < 10; i++)
        for (j = 0; j < 4; j++) {
            g_5b28[i][j].f_0c = 0;
            g_5b28[i][j].q.y = -100;
            g_5b28[i][j].q.x = -100;
        }
    g_9e49 = 10;
    g_9492 = g_9494 = 1;
    for (i = 0; i < object_live_counts[3]; i++)
        fn_10_0864(i);
    for (i = 0; i < object_live_counts[9]; i++)
        fn_10_0a26(i);
    g_9600 = 1;
    for (i = 0; i < object_live_counts[4]; i++)
        fn_09_0df6(i);
    fn_09_10d4();
    now_ms = GetCurrentTime();
    g_9e45 = g_9e4b = g_9e5b = 0;
    g_9e49 = 10;
    object_records[7][0].f_18 = 1;
    object_live_counts[7] = 0;
    load_master_shp();
    fn_14_0000(-1);
    free_master_files();
    g_9140 = 1;
    for (i = 0; i <= 14; i++)
        for (j = 0; j < object_counts[i]; j++) {
            object_records[i][j].src_y = object_records[i][j].frame_gap;
            object_records[i][j].dissolve_state = 0;
            object_records[i][j].tether_type = -1;
            object_records[i][j].f_36 = -1;
        }
    if (g_9320 == 6) {
        refuel_ships();
        play_sound_at(0x4f, 0, 0, 5);
        play_sound_at(0x28, 0, 0, 5);
        play_sound_at(0x42, 0, 0, 5);
    }
    g_1e6c = now_ms + 10000;
    g_6da8 = 0;
    if (wave_number == 1 || g_92e4 != 0) {
        fn_11_ae94();
        fn_11_2f8c();
    }
    g_8e2c = 0;
    if (graphics_wait_dialog) {
        g_8f64 = 0;
        DestroyWindow(graphics_wait_dialog);
        graphics_wait_dialog = 0;
    }
    g_9378 = play_mode;
    g_103a = g_92e4 = 0;
}

/* Builds the generated briefing text in g_4fcc: mission intro, up to three
 * objectives and the count of hostile racers [inferred]. */
/* 9:91b0 */
void fn_09_91b0(void)
{
    int16_t hostile;
    int16_t best[3];
    int16_t pick[3];
    int16_t count;
    int16_t i;
    int16_t j;
    int16_t saved;
    int16_t v;
    int16_t kind[3];
    int16_t arg[3];
    int16_t ok;

    lstrcpy((LPSTR)briefing_text, "");
    switch (g_9320) {
    case 0:
        append_lang_string(0x4a5, (LPSTR)briefing_text);
        break;
    case 2:
        if (object_records[0][0].f_53 == 2)
            append_lang_string(0x7ce, (LPSTR)briefing_text);
        else
            append_lang_string(0x4a6, (LPSTR)briefing_text);
        break;
    case 4:
        append_lang_string(0x4a7, (LPSTR)briefing_text);
        break;
    case 3:
        append_lang_string(0x4a8, (LPSTR)briefing_text);
        break;
    case 5:
        append_lang_string(0x4a9, (LPSTR)briefing_text);
        break;
    }
    if (g_9320 != -1)
        lstrcat((LPSTR)briefing_text, " ");
    saved = g_933a[0];
    g_933c += saved;
    for (i = g_933a[0] = 0; i < 3; i++) {
        best[i] = 0;
        pick[i] = -1;
    }
    for (j = count = 0; j < 3; j++) {
        for (i = 0; i < 6; i++) {
            ok = 1;
            if (j > 0) {
                if (i == pick[0])
                    ok = 0;
                if (j > 1 && i == pick[1])
                    ok = 0;
            }
            switch (i) {
            case 4:
                v = g_4ee0[0];
                break;
            default:
                v = g_933a[i];
                break;
            case 5:
                v = g_4ee0[1];
                break;
            case 1:
                v = 0;
                break;
            }
            if (ok && best[j] < v) {
                count = j + 1;
                pick[j] = i;
                best[j] = v;
            }
        }
    }
    if (count < 3) {
        if (g_933c > 15 || (count == 0 && g_933c > 0)) {
            count++;
            pick[count - 1] = 1;
        }
    } else if (pick[count - 1] != 3 && best[count - 1] < g_933c && g_933c > 15)
        pick[count - 1] = 1;
    for (i = 0; i < 3; i++)
        kind[i] = 0;
    for (i = 0; i < count; i++) {
        switch (pick[i]) {
        case 1:
            kind[i] = 3;
            arg[i] = 0;
            break;
        case 2:
            kind[i] = 8;
            arg[i] = g_9318 * 2;
            break;
        case 3:
            kind[i] = 9;
            arg[i] = 0;
            break;
        case 4:
            kind[i] = 8;
            arg[i] = g_9318 * 2 + g_933e;
            break;
        case 5:
            kind[i] = 8;
            arg[i] = g_9318 * 2 + g_4ee6 + g_4ee4 + g_4ee0[0];
            break;
        }
    }
    if (kind[2] == 0 && kind[1] == 0 && kind[0] == 0)
        append_lang_string(0x4a5, (LPSTR)briefing_text);
    else
        format_string((LPSTR)briefing_text, 0xbdc, 0, kind[2], kind[2], arg[2], 7, kind[1], kind[1], arg[1], 7,
                   kind[0], kind[0], arg[0], 7);
    g_933a[0] = saved;
    g_933c -= saved;
    for (i = hostile = 0; i <= last_smart; i++)
        if ((smarts[i].relations + 8)[main_ship] && smarts[i].f_0ee[main_ship] <= 5)
            hostile++;
    if (hostile)
        format_string((LPSTR)briefing_text, 0xbdd, 0, hostile, 0x9ea);
}
