/* INSPACE.EXE segment 7 (selector 1030), first source file: 7:0000-7:2206
 * (files.tsv group 13). */
#include "game.h"

static unsigned char dissolve_map[4][0x800];

void seethrough_step(void);

void tween_step(void);

/* Main per-tick dispatcher on the game state g_90f4 [inferred].
 * Remaining difference: the original places the flow_interactive arm of
 * the g_1e80 timer test (9134 clamp, g_1e84 = g_1e50 / fn_09_6bc2) after
 * the g_1e84 block instead of right after the other arm; no source form
 * tried (if/else, gotos, if (0) blocks, while/break) reproduces it.
 * The `goto ret` exits of cases 6, 8, 9 and of case 0's last call are
 * layout-only: they make CL keep case 0's `pop bx; jmp` tail as the
 * shared copy, as the original does. */
/* near-match 48%: 7:0000 (one block placed differently, same instructions) */
void do_frame(void)
{
    int16_t i;
    int16_t j;
    int16_t skip;
    char buf[34];
    int16_t res;
    char text[144];
    char title[30];

    if (g_001a) {
    ret:                        /* layout-only, see above */
        return;
    }
    g_0022 = 1;
    now_ms = GetCurrentTime();
    if (now_ms > g_1e54 && !ini_ignore_res) {
        res = GetFreeSystemResources(GFSR_GDIRESOURCES);
        if (res <= 10 && g_058e) {
            format_string(text, 0xbe3, 1, res);
            format_string(title, 0x9ed, 1);
            MessageBox(main_window, text, title, MB_ICONEXCLAMATION);
            g_058e = 0;
        } else if (res > 40)
            g_058e = 1;
        g_1e54 += 5000;
    }
    if (g_912e)
        g_2214 = timeGetTime();
    if (g_965e && !g_913a)
        fn_16_619e();
    if (g_8f6c) {
        g_13de = 1;
        g_8f6c = 0;
        g_968e = 0;
        g_1e84 = 0;
        g_1e80 = 0;
        game_over();
    }
    switch (game_state) {
    case 6:
        g_0022 = 0;
        if (g_8e62)
            fn_11_785e(g_8e62, g_8e64, g_1d38);
        skip = 0;
        if (g_952c && g_9530 == 1 && g_912e) {
            if (g_2218 + frame_ms < g_2214)
                g_9144 = g_9004;
            else if (g_2218 + frame_min_ms > g_2214)
                skip = 1;
        }
        g_9144++;
        if (skip)
            goto ret;
        if (g_9144 < g_9004)
            goto ret;
        fn_07_2206();
        g_2218 = g_2214;
        g_9144 = 0;
        fn_16_0cfe(0);
        goto ret;
    case 8:
        g_0022 = 0;
        g_9144++;
        if (g_9144 < g_9004)
            goto ret;
        fn_07_2206();
        g_9144 = 0;
        fn_16_6928(0);
        goto ret;
    case 9:
        g_0022 = 0;
        if (g_1e84 && g_1e84 <= now_ms) {
            g_1e84 = 0;
            start_champions_screen();
            goto ret;
        }
        g_9144++;
        if (g_9144 < g_9004)
            goto ret;
        fn_07_2206();
        g_9144 = 0;
        fn_16_7210();
        goto ret;
    case 0:
        if (g_9294)
            g_0022 = 0;
        if (g_8e62)
            fn_11_7902(g_8e62, g_8e64, g_1d38);
        if (nav_window && play_mode && !flow_interactive) {
            fn_06_1e68(0);
            return;
        }
        skip = 0;
        if (g_912e && g_1212) {
            if (g_2218 + 14 < g_2214)
                g_9144 = g_9004;
            else if (g_2218 + 13 > g_2214)
                skip = 1;
        }
        g_9144++;
        if (skip)
            return;
        if (g_9144 < g_9004)
            return;
        if (g_1212)
            fn_07_2206();
        g_2218 = g_2214;
        g_9144 = 0;
        fn_15_5962(0);
        goto ret;
    case 3:
        if (g_05ac && g_05ac <= now_ms) {
            g_05ac = 0;
            fn_09_60bc();
            debug_print("iMainSmart = ");
            int_to_str(main_ship, buf);
            debug_print(buf);
            debug_print("\n\r");
            return;
        }
        if (g_8e62)
            fn_11_7bbc(g_8e62, g_8e64, g_1d38);
        g_9144++;
        if (g_9144 < g_9004)
            return;
        fn_07_2206();
        g_9144 = 0;
        fn_17_0000(0, 0);
        return;
    case 2:
        if (nav_window && !flow_interactive) {
            fn_06_1e68(0);
            return;
        }
        if (g_1e70 && g_1e70 <= now_ms) {
            g_1e70 = 0;
            fn_09_5cca();
            return;
        }
        if (g_1e74 && g_1e74 <= now_ms) {
            open_nav_window(1);
            return;
        }
        if (g_8e62)
            fn_11_7b7a(g_8e62, g_8e64, g_1d38);
        g_9144++;
        if (g_9144 < g_9004)
            return;
        fn_07_2206();
        g_9144 = 0;
        draw_debriefing(0);
        return;
    case 4:
        if (g_1e78 <= now_ms) {
            g_13de = 1;
            g_968e = 0;
            return;
        }
        if (g_8e62)
            fn_11_78bc(g_8e62, g_8e64, g_1d38);
        return;
    case 5:
        if (g_1e7c <= now_ms) {
            game_over();
            fn_06_626c();
            g_001a = 0;
            g_13de = 1;
            g_968e = 4;
            return;
        }
        if (g_8e62)
            fn_11_7b30(g_8e62, g_8e64, g_1d38);
        g_9144++;
        if (g_9144 < g_9002)
            return;
        g_9144 = 0;
        fireworks_step(0);
        return;
    }
    debug_print("Frame iMainSmart = ");
    int_to_str(main_ship, buf);
    debug_print(buf);
    debug_print("\n\r");
    if (g_8e60) {
        SelectClipRgn(main_dc, view_clip_rgn);
        if (g_8e62)
            fn_11_6aa8(g_8e62, g_8e64, g_1d38);
        g_8e60 = 0;
        return;
    }
    debug_print("Before Timer iMainSmart = ");
    int_to_str(main_ship, buf);
    debug_print(buf);
    debug_print("\n\r");
    skip = 0;
    if (g_912e) {
        if (g_2218 + frame_ms < g_2214)
            g_9144 = g_8f76;
        else if (g_2218 + frame_min_ms > g_2214)
            skip = 1;
    }
    g_9144++;
    if (!subgame_active) {
        debug_print("AMB? iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
        if (g_1e88 && g_1e88 <= now_ms) {
            g_1e88 = 0;
            if (main_ship == ambulance_ship && !g_951a) {
                game_state = 6;
                g_914a = 0;
                fn_16_0cfe(1);
                return;
            }
            fn_16_32a0();
        }
        if (g_1e80 && g_1e80 <= now_ms) {
            if (!flow_interactive) {
                if (dir_records[cur_dir_record].f_1d0 == 2 && g_0d26)
                    delete_demo_game();
                if (g_93a4) {
                    game_state = 8;
                    g_929c = 0;
                    fn_16_6928(1);
                    return;
                }
                fn_09_2828();
                if (smarts[main_ship].flag && !g_9516)
                    save_game(0, 0);
                game_over();
                g_13de = 1;
                g_968e = 0;
            } else {
                if (play_mode > 1)
                    play_mode = 1;
                if (smarts[main_ship].flag)
                    fn_09_6bc2();
                else
                    g_1e84 = now_ms;
            }
            g_1e80 = 0;
            return;
        }
        if (g_1e84 && g_1e84 <= now_ms) {
            if (!registration_state)
                message_box_ids(main_window, 0x918, 0x919);
            g_1e84 = 0;
            start_champions_screen();
            return;
        }
        if (g_05b4 && !flow_interactive && g_05b4 <= now_ms && g_9320 != 7) {
            smarts[main_ship].f_052 = 10;
            smarts[main_ship].f_0ed = 1;
        }
        if (g_05b0 && g_05b0 <= now_ms) {
            g_05b0 = 0;
            game_over();
            return;
        }
        debug_print("Change Clip? iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
        if (g_1038)
            fn_02_0ba4();
        debug_print("Change Persp? iMainSmart = ");
        int_to_str(main_ship, buf);
        debug_print(buf);
        debug_print("\n\r");
        if (g_1032)
            switch_main_ship();
        if (g_058c && !g_951a && g_05bc < now_ms)
            fn_07_1f38();
        if (g_9138 || (g_9144 >= g_8f76 && g_8f76) || (!g_8f76 && g_05a8 % 3 == 0)) {
            g_9138 = 0;
            fn_11_1bcc();
            fn_11_0894();
            fn_11_3396();
        }
        SelectClipRgn(main_dc, view_clip_rgn);
        if (g_8e62)
            fn_11_6aa8(g_8e62, g_8e64, g_1d38);
        if (g_001a)
            return;
        if (!object_records[14][main_ship].f_18)
            fn_11_4db0();
        if (g_1048) {
            if (now_ms >= g_1e6c && object_counts[2]) {
                g_1e6c = now_ms + 10000;
                fn_08_9464();
                g_914e = 0;
            }
            if (g_1e6c - 500 <= now_ms && !g_914e)
                fn_08_9564();
        }
        if (!object_records[ship_type][main_ship].f_18) {
            if (now_ms >= g_05a4)
                g_05a4 = now_ms + 50;
            if (g_05b8 < now_ms) {
                g_05b8 = now_ms + 10000;
                fn_07_2128();
            }
        }
        if (skip)
            return;
        if (g_9144 >= g_8f76) {
            for (j = g_9136 = 0; j < 5; j++) {
                for (i = 0; i < (int16_t)(g_0598 + g_0594); i++)
                    g_9136 = fn_08_3aec(i, j);
                g_05cc++;
            }
            if (g_9430 > 0)
                for (i = 0; i <= g_9434; i++)
                    fn_08_3fbe(i);
            fn_07_375a();
        }
    } else {
        if (g_8e62)
            fn_11_6aa8(g_8e62, g_8e64, g_1d38);
        if (g_001a)
            return;
        if (skip)
            return;
    }
    if (g_9144 < g_8f76)
        return;
    g_2218 = g_2214;
    g_9144 = 0;
    g_9142++;
    if (g_9142 > 54)
        g_9142 = 0;
    if (frame_rate > 1000)
        g_8f76 = 0;
    else {
        g_914c++;
        if (now_ms > g_1e64) {
            if (!g_0592 && ((int16_t)(g_059e + 1) < g_914c || (int16_t)(g_059e - 1) > g_914c)) {
                if (g_914c > g_059e && !g_8f76)
                    g_8f76 = 1;
                g_8f76 = (int16_t)(g_914c * g_8f76) / g_059e;
            }
            g_1e64 = now_ms + 250;
            g_914c = 0;
        }
    }
    g_0586++;
    if (now_ms > g_1e8c) {
        g_1e8c = now_ms + 1000;
        if (!g_0592 && frame_rate < 1000 && (int16_t)(frame_rate + 9) > g_0586 && (int16_t)(frame_rate - 9) < g_0586) {
            if (frame_rate < g_0586 && !g_8f76)
                g_8f76 = 1;
            g_8f76 = (int16_t)(g_8f76 * g_0586) / frame_rate;
        }
        if (g_0592)
            g_0592--;
        g_059a = g_0586;
        if (info_mode == 4)
            PostMessage(info_window_210, WM_PAINT, 0, 0L);
        g_0586 = 0;
    }
    g_17b6++;
    if (g_17b6 >= 8)
        for (i = g_17b6 = 0; i <= last_smart; i++)
            if (smarts[i].f_060)
                smarts[i].f_060--;
    g_05a8++;
    frame_count++;
    if (joystick_on) {
        if (g_2388 < now_ms) {
            g_2388 = now_ms + 50;
            fn_11_72b2();
        }
        fn_11_7504();
    }
    if (subgame_active) {
        fn_16_64fa();
        return;
    }
    if (g_103c) {
        fn_10_7f88();
        g_103c = 0;
    }
    seethrough_step();
    tween_step();
    fn_08_158a(0);
    fn_08_0000();
    if (g_9140)
        fn_07_1d0c();
    g_9146 = 0;
    fn_08_4e14();
    if (message_end_ms && now_ms > message_end_ms) {
        message_end_ms = 0;
        if (g_9608)
            show_ship_message(main_ship, 14, smarts[main_ship].f_058, 2);
        else
            set_info_mode(2);
    }
    fn_12_3778();
    for (i = 0; i < object_live_counts[0]; i++)
        if (object_records[0][i].f_51)
            fn_07_3a42(i);
    if (g_17b8 < now_ms) {
        g_17b8 = now_ms + 280;
        if (info_mode == 2)
            fn_13_24aa(0);
        else if (info_mode == 3)
            fn_13_24aa(1);
        if (watch_window)
            fn_13_24aa(2);
    }
    if (!object_records[7]->f_18)
        fn_16_00a2();
    else if (now_ms > g_6da8 && g_6da8 && fn_16_33a2())
        fn_16_3306();
    g_05d2 = !g_05d2;
    if (g_1016)
        fn_11_a9ea(1);
    fn_10_7b48();
    if (g_9320 == 6)
        fn_12_4d8e();
    if (g_913a || g_913c)
        fn_18_0d94();
    fn_13_0000();
    fn_07_3bae();
    fn_12_532c();
    fn_12_633e();
    fn_08_8256();
    fn_07_309c();
    fn_07_32d0();
    fn_07_40c4();
    fn_12_0000();
    fn_06_73f6();
    update_rockets();
    if (g_9456 > 0)
        fn_07_5e04();
    fn_12_3148();
    fn_12_6b1e();
    if (g_9600)
        fn_12_0ae4();
    fn_12_3e98(0);
    if (g_2384 < now_ms && !duel_mode && !race_mode && !in_demons_gate && !subgame_active)
        fn_13_ba04();
    if (frame_count % 300 == 0)
        fn_13_b93a();
    if ((hazards_ship_redraw_pending || g_0588 || smarts[main_ship].f_0eb) && !g_951a) {
        if (!g_238c)
            fn_07_1208();
    } else if (smarts[main_ship].f_156 <= now_ms) {
        if (!g_951a) {
            smarts[main_ship].f_156 = now_ms + 1500;
            fn_13_6716(main_ship);
            if (g_913e)
                fn_18_5cec();
            if (!g_6da8 && ambulance_ship >= 0 && g_9e49 >= 0 && g_9e49 < 9
                && (g_9e49 >= 6 || (!g_1e88 && object_records[7]->f_18)))
                g_6da8 = 1;
            for (i = 0; i <= last_smart; i++)
                if (smarts[i].f_0eb && !object_records[14][i].dissolve_state)
                    smarts[i].f_0eb = 0;
            if (g_9320 == 7)
                fn_12_515e();
            if (in_demons_gate && flow_interactive) {
                play_mode = 0;
                if (g_94b2 && !last_smart && frame_count > 100) {
                    fn_13_adbe(main_ship, 0x13, 0xb4);
                    for (i = 1; i < smarts[main_ship].weapon_count; i++)
                        if (smarts[main_ship].weapon[i] < 0x16)
                            give_weapon(1, smarts[main_ship].weapon[i]);
                    smarts[1].f_00a = smarts[1].f_024 = smarts[main_ship].f_00a;
                }
            }
            if (!play_mode) {
                fn_04_59bc();
                smarts[main_ship].goal.a = smarts[main_ship].f_006;
                smarts[main_ship].goal.b = smarts[main_ship].f_008;
                smarts[main_ship].f_038 = smarts[main_ship].f_036;
                smarts[main_ship].f_03c = smarts[main_ship].f_03a;
                if (smarts[main_ship].goal.a == 9 && smarts[main_ship].f_038 == 1)
                    g_8714 = frame_count;
                if (smarts[main_ship].f_038 == 1
                    && (smarts[main_ship].f_052 == 1 || smarts[main_ship].f_052 == 5)
                    && !object_records[14][smarts[main_ship].f_056].f_18) {
                    if (smarts[main_ship].goal.a == 14) {
                        if (smarts[smarts[main_ship].goal.b].f_038 == 1
                            && smarts[smarts[main_ship].goal.b].goal.a == 14
                            && smarts[smarts[main_ship].goal.b].goal.b == smarts[main_ship].f_056)
                            fn_13_7b40(smarts[main_ship].f_056);
                    }
                } else if (smarts[main_ship].goal.a == 14 && smarts[main_ship].f_038 == 1
                    && smarts[smarts[main_ship].goal.b].f_038 == 1
                    && smarts[smarts[main_ship].goal.b].goal.a == 14
                    && smarts[smarts[main_ship].goal.b].goal.b != main_ship) {
                    g_0596++;
                    if (g_0596 > 1) {
                        change_relations(smarts[smarts[main_ship].goal.b].goal.b, main_ship,
                            (10 - min((smarts[smarts[main_ship].goal.b].f_0f6[0] + 7)[main_ship * 9], 10)) * 2,
                            (10 - min((smarts[smarts[main_ship].goal.b].f_0f6[0] + 7)[main_ship * 9], 10)) * 5,
                            0, 7);
                        g_0596 = -4;
                    }
                } else if (smarts[main_ship].goal.a != 14 || smarts[main_ship].f_038 == 1)
                    g_0596 = 0;
                if ((smarts[main_ship].goal.a == 0 || smarts[main_ship].goal.a == 4 || smarts[main_ship].goal.a == 11)
                    && smarts[main_ship].f_038 == 2)
                    fn_04_6700(main_ship);
            }
            fn_08_9ab8();
            fn_13_3302();
            for (i = 0; i <= ship_type; i++)
                if (object_live_counts[i] < 0 || object_counts[i] < object_live_counts[i])
                    object_live_counts[i] = object_counts[i];
            for (i = 0; i <= last_smart; i++) {
                if (i != main_ship && smarts[i].f_0c2[main_ship] > 0 && smarts[i].f_0c2[main_ship] < 20
                    && frame_count / 10 - smarts[i].f_044[0] > 60) {
                    smarts[i].f_0c2[main_ship]--;
                    smarts[main_ship].f_13e[i] = smarts[i].f_13e[main_ship] = 0;
                }
                if (object_records[ship_type][i].f_18 == 1 && ship_classes[smarts[i].cls].team == 7
                    && smarts[i].enemy_attitude == 1) {
                    object_records[ship_type][i].f_18 = 100;
                    smarts[i].flag = 1;
                }
            }
            fn_04_7e2a();
            fn_04_83ae();
            fn_08_9b4e();
        }
        fn_13_2f30(main_ship);
    }
    if (dissolve_active_count > 0)
        fn_07_158e();
    fn_13_447a();
}

/* 7:119c */
void set_info_mode(int16_t a)
{
    info_mode = a;
    if (info_window_210)
        PostMessage(info_window_210, WM_PAINT, 0, 0L);
}

/* 7:11cc */
void center_main_ship(void)
{
    object_records[14][main_ship].screen_pos.x = LO16(view_size) / 2;
    object_records[14][main_ship].screen_pos.y = HI16(view_size) / 2;
}

/* Updates the player ship sprite frame [inferred]. */
/* 7:1208 */
void fn_07_1208(void)
{
    int16_t v;
    int16_t idx;
    int16_t i;
    int16_t w;
    int16_t h;
    int16_t mode;

    if (game_state != 1 || object_records[14][main_ship].f_18 != 0 || g_951a || subgame_active)
        return;
    if (g_9e49 >= 3 && g_9e49 <= 6 && main_ship == ambulance_ship)
        return;
    if (!g_3a38[0])
        return;
    if (!smarts[main_ship].flag)
        for (i = 0; i <= g_9434; i++)
            if (g_1e90[i].f_06 == 14 && g_1e90[i].f_08 == main_ship && g_1e90[i].f_00 > 0
                && g_1e90[i].f_00 < 9)
                return;
    idx = main_ship;
    w = object_records[14][idx].size;
    h = object_records[14][idx].frame_gap;
    SetRect((RECT *)&g_1e5c, object_records[14][idx].screen_pos.x + 2, object_records[14][idx].screen_pos.y + 2,
            object_records[14][idx].screen_pos.x + w - 2, object_records[14][idx].screen_pos.y + w - 2);
    mode = smarts[idx].f_010;
    v = (smarts[idx].f_0e4 ? idx : smarts[idx].f_050) + 40;
    if (mode == 0 || mode == 7)
        object_records[14][main_ship].src_x = object_records[14][main_ship].heading * (h + w) + h;
    else
        object_records[14][main_ship].src_x = w * 16 + h * 17;
    if (mode > 3)
        object_records[14][main_ship].src_y = h * 2 + w;
    else if (smarts[idx].has_shield)
        object_records[14][main_ship].src_y = h;
    draw_object((char)main_ship | 0xe00, 1, surface_dcs[v], 0);
    hazards_ship_redraw_pending = 0;
}

/* Starts a dissolve effect on an object [inferred]. */
/* 7:13b2 */
void start_dissolve(char kind, int16_t type, int16_t idx)
{
    int16_t i;
    int16_t j;
    int16_t sq;
    int16_t r = 0;
    int16_t found;

    if (type < 0)
        MessageBeep(0);
    if (type <= 14) {
        if (object_records[type][idx].dissolve_state > 0)
            return;
        play_sound_at(0x27, type, idx, 1);
    }
    found = 0;
    if (type <= 14) {
        if (object_records[type][idx].size % ((int16_t)(2 << display_size) >> 1) == 0)
            r = 0;
        else
            r = 1;
        r += object_records[type][idx].size >> display_size;
    } else if (type == 20)
        r = g_92a4 / 8;
    else if (type >= 21)
        r = 24;
    sq = r * r;
    for (i = 0; i < 4; i++) {
        if (dissolves[i].type != -1)
            continue;
        if (type <= 14)
            object_records[type][idx].dissolve_state = kind;
        dissolves[i].type = type;
        dissolves[i].idx = idx;
        dissolves[i].sq = sq;
        dissolves[i].f_58 = 0;
        dissolves[i].r = r;
        if (type == 14)
            smarts[idx].f_0eb = 1;
        for (j = 0; j < (int16_t)sizeof dissolve_map[i]; j++)
            dissolve_map[i][j] = 0;
        found = 1;
        dissolve_active_count++;
        if (kind == 2 && dissolves[i].type <= 14)
            PatBlt(object_records[dissolves[i].type][dissolves[i].idx].mem_dc, 0, 0,
                   object_records[dissolves[i].type][dissolves[i].idx].frame_gap * 2
                       + object_records[dissolves[i].type][dissolves[i].idx].size,
                   object_records[dissolves[i].type][dissolves[i].idx].frame_gap * 2
                       + object_records[dissolves[i].type][dissolves[i].idx].size,
                   BLACKNESS);
        break;
    }
    if (!found && type <= 14)
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
               object_records[type][idx].size, object_records[type][idx].size, BLACKNESS);
}

/* Advances the active dissolves by a few pixels each [inferred]. */
                                                     
/* 7:158e */
void fn_07_158e(void)
{
    int16_t i;
    int16_t j;
    int16_t pix;
    int16_t y = 0;
    int16_t x = 0;
    int16_t k;
    int16_t bit;
    int16_t ok;
    char mask;
    int16_t n = 0;

    for (i = 0; i < 4; i++) {
        if (dissolves[i].type != -1) {
            if (dissolves[i].type <= 14)
                n = 10;
            else if (dissolves[i].type == 20)
                n = dissolves[i].sq / 9;
            else if (dissolves[i].type >= 21)
                n = 5;
            for (j = 0; j < n; j++) {
                do {
                    pix = rand() % dissolves[i].sq;
                    k = pix >> 3;
                    bit = pix & 7;
                    mask = 1 << bit;
                    ok = !(mask & dissolve_map[i][k]);
                } while (!ok);
                dissolve_map[i][k] |= mask;
                dissolves[i].f_58++;
                if (dissolves[i].type <= 14) {
                    x = pix % dissolves[i].r << display_size;
                    y = pix / dissolves[i].r << display_size;
                } else if (dissolves[i].type == 20) {
                    x = pix % dissolves[i].r << 3;
                    y = pix / dissolves[i].r << 3;
                } else if (dissolves[i].type == 21) {
                    x = (int32_t)(pix % dissolves[i].r) * LO16(view_size) / dissolves[i].r;
                    y = (int32_t)(pix / dissolves[i].r) * HI16(view_size) / dissolves[i].r;
                } else if (dissolves[i].type == 22) {
                    x = (int32_t)(pix % dissolves[i].r) * LO16(view_size) / dissolves[i].r / 2;
                    y = (int32_t)(pix / dissolves[i].r) * HI16(view_size) / dissolves[i].r / 2;
                } else if (dissolves[i].type == 23) {
                    x = (int32_t)(pix % dissolves[i].r) * LO16(view_size) / dissolves[i].r / 2 + LO16(view_size) / 2;
                    y = (int32_t)(pix / dissolves[i].r) * HI16(view_size) / dissolves[i].r / 2;
                } else if (dissolves[i].type == 24) {
                    x = (int32_t)(pix % dissolves[i].r) * LO16(view_size) / dissolves[i].r / 2 + LO16(view_size) / 2;
                    y = (int32_t)(pix / dissolves[i].r) * HI16(view_size) / dissolves[i].r / 2 + HI16(view_size) / 2;
                } else if (dissolves[i].type == 25) {
                    x = (int32_t)(pix % dissolves[i].r) * LO16(view_size) / dissolves[i].r / 2;
                    y = (int32_t)(pix / dissolves[i].r) * HI16(view_size) / dissolves[i].r / 2 + HI16(view_size) / 2;
                }
                if (dissolves[i].f_58 >= dissolves[i].sq) {
                    if (dissolves[i].type <= 14) {
                        if (object_records[dissolves[i].type][dissolves[i].idx].dissolve_state == 1) {
                            PatBlt(main_dc, object_records[dissolves[i].type][dissolves[i].idx].screen_pos.x, object_records[dissolves[i].type][dissolves[i].idx].screen_pos.y, object_records[dissolves[i].type][dissolves[i].idx].size, object_records[dissolves[i].type][dissolves[i].idx].size,
                                   BLACKNESS);
                            if (dissolves[i].type == 14 && smarts[dissolves[i].idx].system_pct[4] == 2) {
                                object_records[dissolves[i].type][dissolves[i].idx].dissolve_state = -2;
                                if (play_mode && smarts[main_ship].goal.a == dissolves[i].type
                                    && smarts[main_ship].goal.b == dissolves[i].idx
                                    && smarts[main_ship].f_038 == 1) {
                                    g_05c0 = now_ms + 1200;
                                    format_string(g_8630, 0x58e, g_058c = 1);
                                }
                            } else {
                                object_records[dissolves[i].type][dissolves[i].idx].f_18 = 1;
                                fn_07_65aa(dissolves[i].type, dissolves[i].idx);
                                if (dissolves[i].type != 14 && dissolves[i].type != 6
                                    && dissolves[i].type != 7 && dissolves[i].type != 2)
                                    for (j = 0; j < 8 && frame_count / 10 - g_937a[j] < 20; j++) {
                                        if (g_938a[j] == dissolves[i].type && g_9392[j] == dissolves[i].idx) {
                                            play_sound_at(0x73, dissolves[i].type, dissolves[i].idx, 1);
                                            show_ship_message(main_ship, 7, 0, 0x70);
                                            game_score += 800;
                                            break;
                                        }
                                    }
                                if (dissolves[i].type == 6) {
                                    g_6670[dissolves[i].idx + 4].r.right = weapon_types[g_6670[dissolves[i].idx + 4].f_04.x].lifetime;
                                    g_6670[dissolves[i].idx + 4].f_04.x = -1;
                                    object_records[dissolves[i].type][dissolves[i].idx].dissolve_state = 0;
                                } else {
                                    object_records[dissolves[i].type][dissolves[i].idx].dissolve_state = -1;
                                    fn_12_3778();
                                }
                                free_object_mem_dc(dissolves[i].type, dissolves[i].idx);
                                trim_live_count(dissolves[i].type);  /* sic: 2 args */
                                update_main_menu();
                            }
                        } else {
                            if (object_records[dissolves[i].type][dissolves[i].idx].on_screen)
                                BitBlt(main_dc, object_records[dissolves[i].type][dissolves[i].idx].screen_pos.x, object_records[dissolves[i].type][dissolves[i].idx].screen_pos.y, object_records[dissolves[i].type][dissolves[i].idx].size, object_records[dissolves[i].type][dissolves[i].idx].size,
                                       object_records[dissolves[i].type][dissolves[i].idx].mem_dc,
                                       (object_records[dissolves[i].type][dissolves[i].idx].size + object_records[dissolves[i].type][dissolves[i].idx].frame_gap) * object_records[dissolves[i].type][dissolves[i].idx].heading + object_records[dissolves[i].type][dissolves[i].idx].frame_gap,
                                       object_records[dissolves[i].type][dissolves[i].idx].frame_gap, SRCCOPY);
                            object_records[dissolves[i].type][dissolves[i].idx].dissolve_state = 0;
                            if (dissolves[i].type == 14 && dissolves[i].idx == main_ship
                                && smarts[main_ship].system_pct[4] != 2)
                                play_sound_at(0x65, 0, 0, 0);
                            free_object_mem_dc(dissolves[i].type, dissolves[i].idx);
                        }
                        if (dissolves[i].type == 14) {
                            smarts[dissolves[i].idx].f_0eb = 0;
                            update_main_menu();
                        }
                        dissolves[i].type = -1;
                        dissolve_active_count--;
                        return;
                    } else if (dissolves[i].type == 20) {
                        PatBlt(g_929e, 0, 0, g_92a4, g_92a4, BLACKNESS);
                        dissolves[i].type = -1;
                        dissolve_active_count--;
                        return;
                    } else if (dissolves[i].type >= 21) {
                        dissolves[i].type = -1;
                        dissolve_active_count--;
                        return;
                    }
                } else if (dissolves[i].type <= 14) {
                    if (object_records[dissolves[i].type][dissolves[i].idx].dissolve_state == 1)
                        PatBlt(object_records[dissolves[i].type][dissolves[i].idx].mem_dc, x + object_records[dissolves[i].type][dissolves[i].idx].frame_gap, y + object_records[dissolves[i].type][dissolves[i].idx].frame_gap,
                               (int16_t)(2 << display_size) >> 1, (int16_t)(2 << display_size) >> 1, BLACKNESS);
                    else
                        BitBlt(object_records[dissolves[i].type][dissolves[i].idx].mem_dc, x + object_records[dissolves[i].type][dissolves[i].idx].frame_gap, y + object_records[dissolves[i].type][dissolves[i].idx].frame_gap,
                               (int16_t)(2 << display_size) >> 1, (int16_t)(2 << display_size) >> 1, object_records[dissolves[i].type][dissolves[i].idx].sprite_dc,
                               (object_records[dissolves[i].type][dissolves[i].idx].size + object_records[dissolves[i].type][dissolves[i].idx].frame_gap) * object_records[dissolves[i].type][dissolves[i].idx].heading + object_records[dissolves[i].type][dissolves[i].idx].frame_gap + x,
                               y + object_records[dissolves[i].type][dissolves[i].idx].frame_gap, SRCCOPY);
                } else if (dissolves[i].type == 20)
                    PatBlt(g_929e, x, y, 8, 8, BLACKNESS);
                else if (dissolves[i].type == 21)
                    BitBlt(main_dc, x, y, LO16(view_size) / dissolves[i].r + 1, HI16(view_size) / dissolves[i].r + 1,
                           g_9580, x, y, SRCCOPY);
                else if (dissolves[i].type > 21)
                    BitBlt(main_dc, x, y, LO16(view_size) / dissolves[i].r / 2 + 1,
                           HI16(view_size) / dissolves[i].r / 2 + 1, g_9580, x, y, SRCCOPY);
            }
        }
    }
}

/* Respawns ships waiting in state 100 after their timer runs out [inferred].
 * The redundant `j <= g_9316` test reproduces the extra jg. */
/* 7:1d0c */
void fn_07_1d0c(void)
{
    int16_t i;
    int16_t t;
    int16_t j;
    int16_t r;

    if (object_records[14][main_ship].f_18 == 100)
        fn_07_1208();
    for (i = 0; i <= last_smart; i++) {
        if (smarts[i].f_088 < now_ms) {
            t = ship_classes[smarts[i].cls].team;
            for (j = i + 1; j <= last_smart; j++)
                if (j <= last_smart && object_records[14][i].f_18 == 100 && object_records[14][j].f_18 == 100) {
                    smarts[j].f_088 = now_ms + 5000;
                    break;
                }
            if (object_records[14][i].f_18 == 100 && (t != 7 || smarts[i].enemy_attitude != 1)) {
                r = rand() % g_9318;
                if (i == main_ship)
                    r = 0;
                object_records[14][i].pos = object_records[8][r * 2].pos;
                object_records[14][i].pos.x += (int16_t)(object_records[8][r * 2 + 1].pos.x - object_records[8][r * 2].pos.x) / 2
                                   - object_records[14][i].world_size / 2 + object_records[8]->world_size / 2;
                object_records[14][i].f_18 = 0;
                if (i == main_ship)
                    ship_classes[smarts[i].cls].f_42 = 1;
                fn_08_0000();
                play_sound_at(0x27, 14, i, 1);
                create_object_mem_dc(14, i);
                start_dissolve(2, 14, i);
                for (j = g_9140 = 0; j <= last_smart; j++)
                    if (object_records[14][j].f_18 == 100 && smarts[j].flag)
                        g_9140 = 1;
                if (!g_9140 && g_9320 == 7)
                    g_6670[0].f_1a = 1;
                if ((race_mode || duel_mode) && i != main_ship)
                    fn_13_563c(0, 0);
                return;
            }
        }
    }
}

/* 7:1f38 */
void fn_07_1f38(void)
{
    HFONT oldfont;
    HFONT font;
    COLORREF textcol;
    COLORREF bkcol;

    if (play_mode == 1 && g_058c) {
        font = CreateFont(14, 9, g_058c = 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0x22, "Arial");
        oldfont = SelectObject(main_dc, font);
        bkcol = SetBkColor(main_dc, 0L);
        SetBkMode(main_dc, OPAQUE);
        SetTextAlign(main_dc, 0);
        textcol = SetTextColor(main_dc, PALETTERGB(0, 0xff, 0xff));
        PatBlt(main_dc, g_1d28.left + 10, g_1d28.top, g_1d28.right - 10, g_1d28.bottom,
               BLACKNESS);
        g_1d28.bottom += g_1d28.top;
        g_1d28.right += g_1d28.left;
        load_msg_string(0x929);
        lstrcat(msg_buf, g_8630);
        ExtTextOut(main_dc, g_1d28.left + 10, g_1d28.top, ETO_CLIPPED, &g_1d28,
                   msg_buf, lstrlen(msg_buf), NULL);
        g_1d28.bottom -= g_1d28.top;
        g_1d28.right -= g_1d28.left;
        SetBkColor(main_dc, bkcol);
        SetTextColor(main_dc, textcol);
        SelectObject(main_dc, oldfont);
        if (font)
            DeleteObject(font);
    }
}

/* 7:2080 */
void trim_live_count(int16_t t)
{
    int16_t i;

    if (t == 1 || t == 2 || t == 7 || t == 5 || t == 11 || t == 9
        || t == 10 || t == 4 || t == 6 || t == 8 || t == 19) {
        for (i = object_counts[t]; i > 0; i--)
            if (object_records[t][i - 1].f_18 == 0 || object_records[t][i - 1].f_51 != 0) {
                object_live_counts[t] = i;
                break;
            }
        if (i == 0)
            object_live_counts[t] = 0;
    }
}

/* 7:2128 */
void fn_07_2128(void)
{
    int16_t i;

    if (last_smart == 0) {
        g_9432 -= max(g_9432 / 50, 2);
        if (g_9432 < 0)
            g_9432 = 0;
        return;
    }
    for (i = 0; i < last_smart; i++)
        if (smarts[i].goal.a == 14 && smarts[i].goal.b == main_ship && smarts[i].f_038 == 1) {
            g_9432 -= max(g_9432 / 18, 4);
            if (g_9432 < 0)
                g_9432 = 0;
            if (g_8e28 + 15000 < now_ms) {
                g_9432 -= max(g_9432 / 14, 4);
                if (g_9432 < 0)
                    g_9432 = 0;
            }
            return;
        }
    g_9432 -= max(g_9432 / 40, 3);
    if (g_9432 < 0)
        g_9432 = 0;
    if (g_8e28 + 15000 < now_ms) {
        g_9432 -= max(g_9432 / 36, 2);
        if (g_9432 < 0)
            g_9432 = 0;
    }
}

/* Frame-rate bookkeeping [inferred]: counts frames per 250 ms and per
 * second and rescales g_9004 when off target. */
/* 7:2206 */
void fn_07_2206(void)
{
    int16_t a;
    int16_t b;

    if (game_state == 6 && g_952c && g_9530 == 1) {
        b = g_6da4->f_2a;
        a = b / 4;
    } else if (game_state == 6 && g_914a == 1 && g_92a2 == 0) {
        a = 8;
        b = 32;
    } else {
        a = 18;
        b = 72;
    }
    g_914c++;
    if (now_ms > g_1e64) {
        if ((int16_t)(a + 1) < g_914c || (int16_t)(a - 1) > g_914c) {
            if (g_914c > a && g_9004 == 0)
                g_9004 = 1;
            g_9004 = (int16_t)(g_914c * g_9004) / a;
        }
        g_1e64 = now_ms + 250;
        g_914c = 0;
    }
    g_0586++;
    if (now_ms > g_1e8c) {
        g_1e8c = now_ms + 1000;
        if ((int16_t)(b + 9) > g_0586 && (int16_t)(b - 9) < g_0586) {
            if (b < g_0586 && g_9004 == 0)
                g_9004 = 1;
            g_9004 = (int16_t)(g_9004 * g_0586) / b;
        }
        if (g_0592)
            g_0592--;
        g_059a = g_0586;
        g_0586 = 0;
    }
}
