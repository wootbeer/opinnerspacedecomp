/* INSPACE.EXE segment 4 (selector 1018). */
#include "game.h"

/* g_05a0 is declared long in inspace.h; this code reads its two words
 * separately (world width and height [inferred]). */
                                       
                                       

/* DS:66e4: a word 4 bytes before each g_66e8 record [inferred] */
                                           

/* word 0x0e bytes below each class record [inferred] */
                                           

/* 4:0000 */
void fn_04_0000(int16_t n)
{
    if (object_records[14][n].f_26 && g_238c == 0)
        fn_07_1208();
    if (smarts[n].f_012) {
        object_records[14][n].heading += smarts[n].f_012;
        if (object_records[14][n].heading > 15)
            object_records[14][n].heading = 0;
        if (object_records[14][n].heading < 0)
            object_records[14][n].heading = 15;
        fn_07_1208();
    }
}

/* 4:2da2 */
void fn_04_2da2(void)
{
    int16_t v;
    int16_t i;

    g_9eb5 = 1;
    for (i = 0; i <= last_smart; i++) {
        if (object_records[14][i].f_18 != 0)
            continue;
        if (smarts[i].f_0da < 0)
            v = -1 - smarts[i].f_0da;
        else
            v = smarts[i].f_0da;
        if (v < race_laps)
            g_9eb5 = 0;
    }
    if ((int16_t)(smarts[main_ship].f_0da - race_laps) == 1)
        g_9eb5 = 1;
    else {
        if (g_9684 == 1) {
            play_sound(0x74);
            if (g_91fc) {
                show_ship_message(main_ship, 7, 0, 0xba);
                g_967c++;
            }
        } else {
            play_sound(0x42);
            if (g_91fc)
                show_ship_message(main_ship, 7, 0, 0xbb);
        }
        g_9e60[main_ship] = frame_count - g_9e60[main_ship];
        if (g_91fc)
            g_9eb5 = 1;
        if (g_9684 == 1 && last_smart != 0) {
            g_5078 += (int16_t)(((9 - g_94aa) * last_smart + (g_94a8 + 5) * 4) * 500);
            game_score += (int16_t)(((9 - g_94aa) * last_smart + (g_94a8 + 5) * 4) * 500);
        } else if (g_9684 == 2 && last_smart > 1) {
            g_5078 += (int16_t)((g_94a8 + 8) * 500 + (8 - g_94aa) * last_smart * 200);
            game_score += (int16_t)((g_94a8 + 8) * 500 + (8 - g_94aa) * last_smart * 200);
        }
    }
    if (g_9eb5) {
        play_sound(20);
        race_radar_background(0);
        for (i = g_9318 * 2; i < (int16_t)(g_9318 * 2 + g_9ea2 + g_9ea4); i++)
            fn_12_3e98(i);
        for (i = 0; i <= last_smart; i++) {
            smarts[i].f_148 = -2;
            smarts[i].goal.a = 12;
            smarts[i].goal.b = 0;
            smarts[i].f_03c = smarts[i].f_038 = 2;
            if (object_records[14][i].f_51 == 0)
                object_records[14][i].f_51 = 1;
        }
    }
    object_records[14][main_ship].f_51 = 2;
}

/* Per-frame order and target update for racer n [inferred]. */
/* 4:0078 */
void fn_04_0078(int16_t n)
{
    int16_t r;
    int16_t i;
    int16_t a;
    int16_t b;
    int16_t dist;
    POINT pos;
    int16_t type;
    int16_t idx;
    int16_t flag;

    if (g_9320 == 6 && g_9eb5 == 0)
        return;
    smarts[n].f_061 = 0;
    if (ship_classes[smarts[n].cls].team == 7 && smarts[n].goal.a == 14
        && ship_classes[smarts[smarts[n].goal.b].cls].team == 7) {
        smarts[n].goal.b = 0;
        smarts[n].goal.a = 0;
        smarts[n].f_094 = 0;
        smarts[n].f_052 = smarts[n].f_054 = smarts[n].f_056 = 0;
    }
    if (smarts[n].goal.a == 14 && smarts[smarts[n].goal.b].flag == 0)
        smarts[n].f_094 = 0;
    if (play_mode >= 2 && n == main_ship && g_8690 < now_ms && smarts[main_ship].system_pct[0] < 40)
        smarts[main_ship].f_094 = 0;
    if (smarts[n].f_038 == 1 && smarts[n].goal.a == 14 && g_8680[smarts[n].goal.b] == n
        && ship_classes[smarts[n].cls].team != 7) {
        smarts[n].f_052 = 0;
        smarts[n].f_094 = 0;
    }
    if (in_demons_gate != 0) {
        if (object_records[14][main_ship].f_54 == 0 && smarts[n].system_pct[0] < 60) {
            show_ship_message(main_ship, 14, 1, 0xb7);
            smarts[1].goal.a = 12;
            smarts[1].f_038 = 2;
            smarts[1].goal.b = 0;
            smarts[1].f_052 = 0;
        } else if (object_records[14][main_ship].f_54 != 0 && smarts[1].fuel == 0) {
            if (g_8e30 < now_ms) {
                object_records[14][main_ship].f_54 = 0;
                smarts[1].fuel = ship_classes[smarts[1].cls].fuel_max;
                show_ship_message(main_ship, 14, 1, 0xb7);
                smarts[1].goal.a = 12;
                smarts[1].f_038 = 2;
                smarts[1].goal.b = 0;
                smarts[1].f_052 = 0;
            }
            if (g_8e30 - 13000 < now_ms && smarts[1].f_000 == 0) {
                show_ship_message(main_ship, 14, 1, 0xb6);
                smarts[1].f_000 = 1;
            }
        }
    }
    if (g_9320 == 7 && (!flow_interactive || n != main_ship)
        && (smarts[n].f_052 != 4 || smarts[n].goal.a != 14)
        && (smarts[n].goal.a != 4 || object_records[smarts[n].goal.a][smarts[n].goal.b].f_18 != 0)) {
        smarts[n].f_052 = 4;
        if (object_records[smarts[n].f_054][smarts[n].f_056].f_18 == 1 && n == main_ship) {
            for (i = 0; i <= last_smart; i++)
                if (i != n && object_records[14][i].f_18 != 1 && smarts[i].flag != 0) {
                    smarts[n].f_056 = i;
                    break;
                }
            if (i == (int16_t)(last_smart + 1) && smarts[n].goal.a != 12) {
                if (smarts[n].goal.a != 12)        /* sic: tested twice */
                    show_ship_message(main_ship, 14, n, 0xb7);
                smarts[n].goal.a = 12;
                smarts[n].goal.b = 0;
                smarts[n].f_038 = 2;
                smarts[n].f_052 = 0;
            }
        } else {
            smarts[n].goal.a = smarts[n].f_054;
            smarts[n].goal.b = smarts[n].f_056;
            smarts[n].f_038 = 1;
            smarts[n].f_03c = 2;
        }
    }
    if (g_9320 == 6 && smarts[n].goal.a != 12 && ship_classes[smarts[n].cls].team != 7)
        smarts[n].f_094 = now_ms;
    if (smarts[n].f_094 < now_ms || object_records[smarts[n].goal.a][smarts[n].goal.b].f_18 != 0) {
        if (object_records[smarts[n].goal.a][smarts[n].goal.b].f_18 != 0 && smarts[n].f_052 != 0
            && smarts[n].f_052 != 7 && smarts[n].f_054 != -1
            && object_records[smarts[n].f_054][smarts[n].f_056].f_18 != 0) {
            if (g_9320 == 7) {
                if (object_records[smarts[n].goal.a][smarts[n].goal.b].f_18 != 1)
                    goto skip;
                for (i = 0; i <= last_smart; i++)
                    if (i != n && object_records[14][i].f_18 != 1) {
                        smarts[n].f_056 = i;
                        break;
                    }
                if (i != (int16_t)(last_smart + 1))
                    goto skip;
            }
            smarts[n].f_052 = 0;
        }
    skip:
        if (n == main_ship && play_mode >= 2) {
            switch (play_mode) {
            case 2:
                play_mode = 0;
                flow_interactive = 1;
                break;
            case 3:
                play_mode = 1;
                flow_interactive = 1;
                break;
            case 4:
                play_mode = 1;
                break;
            }
            g_8690 = 0;
            show_ship_message(main_ship, 7, 0, 0xa4);
        }
        if (fn_04_702e(n) == 0
            && (!fn_13_371c(smarts[n].goal.a, smarts[n].goal.b) || smarts[n].f_03c != 2
                || smarts[n].f_038 != 2 || (n == main_ship && flow_interactive)
                || ship_classes[smarts[n].cls].team == 7)) {
            fn_13_7ba2(n);
            if (smarts[n].f_09c == 1)
                smarts[n].f_09c = now_ms + 5000;
            if (smarts[n].f_038 != 4 && (g_9320 != 6 || ship_classes[smarts[n].cls].team == 7)) {
                if (smarts[n].f_052 < 1 && (n != main_ship || play_mode == 0 || !flow_interactive)) {
                    smarts[n].f_0ed = 0;
                    if (smarts[n].f_036 != 4)
                        fn_04_2f98(n, 1);
                    fn_04_485c(n, -1);
                } else
                    fn_13_6900(n);
                if (smarts[n].f_006 < 0) {
                    smarts[n].f_008 = 0;
                    smarts[n].f_006 = 0;
                }
                if (n == main_ship && !flow_interactive
                    && fn_03_0000(smarts[n].f_006, smarts[n].f_008)) {
                    g_0a62 = 1;
                    set_target(n, smarts[n].f_006, smarts[n].f_008);
                }
                if (g_9320 != 6) {
                    if (((smarts[n].f_052 != 3 && smarts[n].f_052 != 4) || g_9320 == 7)
                        && (n != main_ship || play_mode == 0 || !flow_interactive))
                        fn_04_4d00(n);
                    else
                        fn_13_a65a();
                }
                if (smarts[n].f_006 != smarts[n].goal.a || smarts[n].f_008 != smarts[n].goal.b
                    || smarts[n].f_036 != smarts[n].f_038 || smarts[n].f_03a != smarts[n].f_03c) {
                    smarts[n].f_0a4 = smarts[n].f_0a8 = now_ms;
                    smarts[n].goal.a = smarts[n].f_006;
                    smarts[n].goal.b = smarts[n].f_008;
                    smarts[n].f_038 = smarts[n].f_036;
                    smarts[n].f_03c = smarts[n].f_03a;
                }
            }
            if (ship_classes[smarts[n].cls].team == 7 && smarts[n].f_052 < 20
                && smarts[n].goal.a != 11 && smarts[n].goal.a != 12 && smarts[n].goal.a != 4) {
                smarts[n].f_052 = 22;
                if (smarts[n].f_0cd >= 0 && smarts[n].enemy_attitude < 2) {
                    if (smarts[(int)smarts[n].f_0cd].flag == 0) {
                        show_ship_message(main_ship, 14, n, 0xb7);
                        smarts[n].f_006 = 12;
                        smarts[n].f_008 = 0;
                        smarts[n].f_036 = 2;
                        smarts[n].f_03a = 2;
                    } else {
                        smarts[n].f_054 = 14;
                        smarts[n].f_056 = smarts[n].f_0cd;
                    }
                } else if (smarts[n].goal.a == 14 || smarts[n].enemy_attitude == 0) {
                    smarts[n].f_054 = 14;
                    smarts[n].f_056 = smarts[n].goal.b;
                    if (smarts[n].enemy_attitude == 0)
                        smarts[n].f_052 = 23;
                } else if (smarts[n].f_054 == 14) {
                    if (smarts[n].enemy_attitude == 0)
                        smarts[n].f_052 = 23;
                    else if (smarts[n].enemy_attitude == 1)
                        smarts[n].f_052 = 22;
                    else
                        smarts[n].f_052 = 20;
                } else
                    smarts[n].f_052 = 20;
                smarts[n].f_0ed = 2;
                smarts[n].f_058 = n;
                smarts[n].f_094 = now_ms;
                smarts[n].f_038 = 3;
                fn_13_6900(n);
            }
        } else {
            if (fn_13_371c(smarts[n].goal.a, smarts[n].goal.b) == 2)
                fn_13_3678(n);
            set_target(n, smarts[n].goal.a, smarts[n].goal.b);
            smarts[n].f_094 = now_ms + 3000;
        }
        fn_04_79ae(n);
    }
    smarts[n].f_030++;
    if (play_mode != 2)
        fn_04_4fc8(n);
    type = smarts[n].f_006;
    idx = smarts[n].f_008;
    if (type == 14 && smarts[idx].cloaked && in_demons_gate == 0)
        pos = smarts[idx].last_seen_pos;
    else
        pos = object_records[type][idx].pos;
    dist = map_distance(&a, &b, object_records[14][n].pos, pos);
    if (smarts[n].f_038 == 4) {
        if (dist < 400 && type == 14 && smarts[n].goal.a == type && smarts[n].goal.b == idx
            && (n != ambulance_ship || g_9e49 < 1 || g_9e49 > 6)) {
            if (smarts[n].f_0ca <= 0)
                fn_04_5654(n);
            smarts[n].f_0ca += 4 - detail_level;
            if (dist < 100)
                fn_11_5ab6(n, 2);
        }
        smarts[n].f_061 = 1;
        smarts[n].f_03a = 5;
    }
    if (n == ambulance_ship && g_9e49 >= 1 && g_9e49 <= 6)
        return;
    if (smarts[n].f_05f == 2 && smarts[n].f_038 != 4) {
        if (smarts[n].f_038 == 1) {
            if (dist < 160) {
                flag = 1;
                for (i = 0; i < object_live_counts[6]; i++)
                    if (object_records[6][i].f_18 == 0 && g_6670[i + 4].r.left == 14 && g_6670[i + 4].r.top == n)
                        flag = 0;
                if (flag) {
                    smarts[n].f_03a = 5;
                    smarts[n].f_03c = 5;
                    smarts[n].f_0ca = 0;
                } else {
                    smarts[n].f_03a = 2;
                    smarts[n].f_03c = 2;
                }
            } else if (dist > 210) {
                smarts[n].f_03a = 2;
                smarts[n].f_03c = 2;
            } else if (smarts[n].f_03c == 5)
                smarts[n].f_03a = 5;
        } else
            smarts[n].f_05f = 0;
    }
    smarts[n].f_0ca = smarts[n].f_0ca - 1 < 0 ? 0 : smarts[n].f_0ca - 1;
    smarts[n].f_0cc = smarts[n].f_0cc - 1 < 0 ? 0 : smarts[n].f_0cc - 1;
    smarts[n].f_0d4 = (int16_t)(smarts[n].f_0d4 - 1) < 0 ? 0 : smarts[n].f_0d4 - 1;
    if (smarts[n].f_036 == 1) {
        if (dist < 400 && (detail_level > 1 || object_records[14][n].on_screen != 0)) {
            if (n != main_ship && smarts[n].f_0a4 + 19000 < now_ms
                && (smarts[n].f_052 == 0
                    || (smarts[n].f_098 < now_ms && smarts[n].f_052 != 4
                        && smarts[n].f_052 != 1 && smarts[n].f_052 != 23))) {
                if (smarts[n].goal.a == 14)
                    smarts[n].f_0c2[smarts[n].goal.b] = -1;
                smarts[n].f_094 = 0;
                smarts[n].f_052 = -1;
                fn_04_2f98(n, 1);
                smarts[n].f_0a4 = smarts[n].f_0a8 = now_ms;
                smarts[n].goal.a = smarts[n].f_006;
                smarts[n].goal.b = smarts[n].f_008;
                smarts[n].f_038 = smarts[n].f_036;
                smarts[n].f_03c = smarts[n].f_03a;
            }
            r = 0;
            if (smarts[n].f_0ca <= 0 && object_records[14][n].on_screen != 0)
                r = fn_04_5654(n);
            if (smarts[n].f_03a == 2 && r == 0 && smarts[n].f_0cc <= 0
                && (type != 0 || smarts[n].weapon[smarts[n].weapon_sel] != 5))
                fn_11_4e0a(n);
        } else if (smarts[n].fuel > 150 && dist > 700) {
            fn_11_5ab6(n, 2);
            smarts[n].f_061 = 1;
        }
    }
}

/* Current waypoint record of racer n [inferred]. */
                                                         

/* Race AI: steer racer n along the track's waypoints [inferred]. */
/* 4:144c */
void fn_04_144c(int16_t n, int16_t flag)
{
    POINT pos;
    POINT d1;
    POINT wp;
    POINT vel;
    POINT next;
    POINT prev;
    POINT d2;
    int32_t dist2;
    int32_t spd;
    int32_t dist;
    int32_t r1;
    int32_t r3;
    int32_t r2;
    int16_t i;
    int16_t turn;

    if (smarts[n].f_148 < 0) {
        if (smarts[n].f_148 == -2) {
            if (smarts[n].goal.a == 0) {
                if (object_records[0][smarts[n].goal.b].f_18) {
                    for (i = 0; i < object_live_counts[0]; i++)
                        if (object_records[0][i].f_18 == 0) {
                            smarts[n].goal.b = i;
                            break;
                        }
                    if (object_records[0][smarts[n].goal.b].f_18) {
                        smarts[n].goal.a = 12;
                        smarts[n].goal.b = 0;
                    }
                }
            } else {
                smarts[n].goal.a = 12;
                smarts[n].goal.b = 0;
            }
            smarts[n].f_038 = 2;
            smarts[n].f_03c = 2;
            return;
        }
        smarts[n].f_148 = 0;
        smarts[n].f_0da = 0;
    }
    pos = world_to_screen(object_records[14][n].pos);
    pos.x += object_records[14][n].size / 2;
    pos.y += object_records[14][n].size / 2;
    if (g_8e34[n] != -1)
        wp = world_to_screen(object_records[4][g_8e34[n]].pos);
    else
        wp = world_to_screen(object_records[8][smarts[n].f_148 + g_9318 * 2].pos);
    wp.x += 7 << display_size;
    wp.y += 7 << display_size;
    if (smarts[n].f_148 < (int16_t)(g_9ea2 - 1))
        next = world_to_screen(object_records[8][smarts[n].f_148 + g_9318 * 2 + 1].pos);
    else
        next = world_to_screen(object_records[8][g_9318 * 2].pos);
    if (smarts[n].f_148 > 0)
        prev = world_to_screen(object_records[8][smarts[n].f_148 + g_9318 * 2 - 1].pos);
    else
        prev = world_to_screen(object_records[8][g_9318 * 2 + g_9ea2 - 1].pos);
    vel = VIEW(POINT_u, object_records[14][n].vx, 0);
    g_8e48[n] = dist = approx_hypot(d1.x = (int16_t)((pos.x - wp.x) * 2) >> display_size,
                                  d1.y = (int16_t)((pos.y - wp.y) * 2) >> display_size);
    spd = approx_hypot(vel.x, vel.y);
    r1 = -((((int32_t)vel.x * d1.x + (int32_t)vel.y * d1.y) << 7) / (dist * spd));
    r2 = (((int32_t)vel.y * d1.x - (int32_t)vel.x * d1.y) << 7) / (dist * spd);
    turn = 0;
    if (flag) {
        if (g_9eb4) {
            if ((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && r2 < 0) || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && r2 > 0)) {
                /* both arms equal: CL drops the test but keeps the
                 * operand's (dead) computation, as the game does */
                if (dist < (spd + 250) * 2)
                    turn = 2;
                else
                    turn = 2;
                if ((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && r2 < -35) || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && r2 > 35))
                    turn = 3;
                if (((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && dist / -7 + 5 > r2) || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && dist / 7 - 5 < r2))
                    && dist < 400) {
                    turn = 4;
                    object_records[14][n].vx = (int16_t)(object_records[14][n].vx * 5) / 6;
                    object_records[14][n].vy = (int16_t)(object_records[14][n].vy * 5) / 6;
                }
            } else {
                turn = 0;
                if (((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && 1000 / dist + (int16_t)(g_8e3c[n] * 6) + 14 > r2)
                     || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && -1000 / dist - (int16_t)(g_8e3c[n] * 6) - 14 < r2)) && dist < 800)
                    turn = 2;
                else if (((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && (int16_t)(g_8e3c[n] * 6 + 40) > r2)
                          || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && (int16_t)(-40 - g_8e3c[n] * 6) < r2)) && dist < 1000)
                    turn = 1;
                if (((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && (int16_t)(g_8e3c[n] * 6 + 52) < r2)
                     || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && (int16_t)(-52 - g_8e3c[n] * 6) > r2)) && dist > 70)
                    turn = -1;
                if (((!object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && (int16_t)(g_8e3c[n] * 6 + 65) < r2)
                     || (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52 && (int16_t)(-65 - g_8e3c[n] * 6) > r2)) && dist > 70)
                    turn = -2;
            }
        }
        if (dist / 4 - (int16_t)(g_8e3c[n] * 7) + 80 < r1 && 140 - spd / 2 > dist && g_8e34[n] == -1) {
            if (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52)
                smarts[n].f_03c = 3;
            else
                smarts[n].f_03c = 4;
            smarts[n].f_149 = 0;
        } else {
            if (turn) {             /* f3c in both arms: shared tail */
                smarts[n].f_149 = turn;
                smarts[n].f_03c = 2;
            } else {
                smarts[n].f_149 = 0;
                smarts[n].f_03c = 2;
            }
        }
        if (g_8e34[n] != -1) {
            wp = world_to_screen(object_records[8][smarts[n].f_148 + g_9318 * 2].pos);
            g_8e48[n] = dist = approx_hypot(d1.x = (int16_t)((pos.x - wp.x) * 2) >> display_size,
                                          d1.y = (int16_t)((pos.y - wp.y) * 2) >> display_size);
            if (object_records[4][g_8e34[n]].f_18)
                g_8e34[n] = -1;
            if (r1 < 0 && (int32_t)smarts[n].fuel * 100 / ship_classes[smarts[n].cls].fuel_max > 20)
                g_8e34[n] = -1;
        }
        if (g_8e34[n] != -1) {
            smarts[n].goal.a = 4;
            smarts[n].goal.b = g_8e34[n];
        } else {
            smarts[n].goal.a = 8;
            smarts[n].goal.b = smarts[n].f_148 + g_9318 * 2;
        }
        smarts[n].f_038 = 2;
        if (spd / 3 - (int16_t)(g_8e3c[n] * 5) + 37 < r1 && smarts[n].f_03c == 2
            && (int16_t)(g_8e3c[n] * 15 + 130) > dist && g_8e34[n] == -1)
            smarts[n].f_038 = 5;
    }
    if ((dist < 350 || rand() % 5 == 0) && g_8e34[n] == -1) {
        dist2 = approx_hypot(d2.x = (int16_t)((prev.x - wp.x) * 2) >> display_size,
                           d2.y = (int16_t)((prev.y - wp.y) * 2) >> display_size);
        r1 = (((int32_t)d2.x * d1.x + (int32_t)d2.y * d1.y) << 7) / (dist * dist2);
        if (r1 < (int16_t)(g_8e3c[n] - 2)) {
            dist2 = approx_hypot(d2.x = (int16_t)((next.x - wp.x) * 2) >> display_size,
                               d2.y = (int16_t)((next.y - wp.y) * 2) >> display_size);
            r3 = (((int32_t)d2.x * d1.x + (int32_t)d2.y * d1.y) << 7) / (dist * dist2);
            r2 = (((int32_t)d2.y * d1.x - (int32_t)d2.x * d1.y) << 7) / (dist * dist2);
            if (r3 > spd / -24 + r1 - 2) {
                play_sound_at(2, 8, smarts[n].f_148 + g_9318 * 2, 1);
                if (object_records[14][n].f_51 == 0) {
                    int16_t v;

                    if (smarts[n].f_0da < 0)
                        v = -1 - smarts[n].f_0da;
                    else
                        v = smarts[n].f_0da;
                    g_3d4c[(n * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1] = frame_count;
                    if (n == main_ship) {
                        for (i = 0; i <= last_smart; i++)
                            if (object_records[14][i].f_18 == 0 && i != n
                                && g_3d4c[(i * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1] != 0)
                                g_8e08[i] = g_3d4c[(i * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1]
                                    - g_3d4c[(n * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1];
                            else if (g_8e08[i] < 0)
                                g_8e08[i] = 50000;
                    } else if (g_3d4c[(main_ship * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1] != 0)
                        g_8e08[n] = g_3d4c[(n * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1]
                            - g_3d4c[(main_ship * race_laps + v) * g_9ea2 + smarts[n].f_148 + 1];
                    else if (g_8e08[n] > 0)
                        g_8e08[n] = -50000;
                    if (flow_interactive == 0)
                        g_8e3c[n] = 0;
                    else if (g_8e08[n] < -210)
                        g_8e3c[n] = g_9348 + 3;
                    else if (g_8e08[n] < -90)
                        g_8e3c[n] = g_9348 + 2;
                    else if (g_8e08[n] < -10)
                        g_8e3c[n] = g_9348 + 1;
                    else if (g_8e08[n] > 40)
                        g_8e3c[n] = g_9348 - 1;
                    else if (g_8e08[n] > 100)
                        g_8e3c[n] = (int16_t)(g_9348 - 2) < 0 ? 0 : g_9348 - 2;
                    else
                        g_8e3c[n] = g_9348;
                }
                if (smarts[n].f_148 < (int16_t)(g_9ea2 - 1)) {
                    smarts[n].f_148++;
                    smarts[n].goal.a = 8;
                    smarts[n].goal.b = smarts[n].f_148 + g_9318 * 2;
                } else {
                    smarts[n].f_148 = 0;
                    smarts[n].goal.a = 8;
                    smarts[n].goal.b = g_9318 * 2;
                    smarts[n].f_0da = -1 - smarts[n].f_0da;
                }
                dist = approx_hypot(d1.x = (int16_t)((pos.x - next.x) * 2) >> display_size,
                                  d1.y = (int16_t)((pos.y - next.y) * 2) >> display_size);
                if ((int16_t)(g_8e3c[n] * 40 + 700) < dist
                    && (int16_t)((int32_t)smarts[n].fuel * 100 / ship_classes[smarts[n].cls].fuel_max) > rand() % 110) {
                    dist = approx_hypot(d1.x = (int16_t)((wp.x - pos.x) * 2) >> display_size,
                                      d1.y = (int16_t)((wp.y - pos.y) * 2) >> display_size);
                    r1 = ((int32_t)heading_vectors[object_records[14][n].heading].y * d1.y
                          + (int32_t)heading_vectors[object_records[14][n].heading].x * d1.x) * 10 / (dist * 8 / 5);
                    r3 = ((int32_t)object_records[14][n].vy * d1.y + (int32_t)object_records[14][n].vx * d1.x) * 10
                         / (dist * spd / 10);
                    if (object_records[14][n].f_51 == 0 && smarts[n].fuel > 200
                        && r1 < (int16_t)((8 - g_8e3c[n]) * 7) && r3 < (int16_t)(38 - g_8e3c[n] * 5))
                        fn_11_5ab6(n, 2);
                }
                g_8e34[n] = -1;
                if ((int32_t)smarts[n].fuel * 100 / ship_classes[smarts[n].cls].fuel_max < rand() % 27 + 20)
                    for (i = 0; i < g_9ebf[g_9322]; i++)
                        if (object_records[4][i].f_18 == 0
                            && g_9ec2[g_9322][g_9eb9[g_9322] + g_9ebc[g_9322] + i] == smarts[n].f_148)
                            g_8e34[n] = i;
            }
            g_1cca[n] = r2;
        }
    }
    if (n == main_ship && object_records[14][n].f_51 && frame_count - g_9e70[n] > 600)
        smarts[n].f_0da = -1 - race_laps;
    if (smarts[n].f_0da < 0) {
        if ((int16_t)(object_records[14][n].pos.x + object_records[14][n].world_size) > (int16_t)(object_records[12][1].pos.x + 350)
            && object_records[14][n].pos.x < (int16_t)(object_records[12][1].pos.x + 2000)
            && (int16_t)(object_records[14][n].pos.y + object_records[14][n].world_size) > g_9ea8[g_9322].x
            && object_records[14][n].pos.y < g_9ea8[g_9322].y
            && (object_records[14][n].vx > 0 || (int16_t)(smarts[n].f_0da + race_laps) == -1)) {
            play_sound_at(0x72, 14, n, 1);
            if (object_records[14][n].f_51 == 0) {
                g_9e80[n] = g_9e70[n];
                g_9e70[n] = frame_count;
                if (g_9e90[n] == 0 || frame_count - g_9e80[n] < g_9e90[n])
                    g_9e90[n] = g_9e70[n] - g_9e80[n];
            }
            smarts[n].f_0da = -smarts[n].f_0da;
            if (smarts[n].f_0da >= race_laps && g_9eb5 == 0) {
                g_9eb5 = 1;
                for (i = 0; i <= last_smart; i++)
                    if (object_records[14][i].f_18 == 0) {
                        int16_t v;

                        if (smarts[i].f_0da < 0)
                            v = -1 - smarts[i].f_0da;
                        else
                            v = smarts[i].f_0da;
                        if (v < race_laps)
                            g_9eb5 = 0;
                    }
                if (n == main_ship) {
                    if ((int16_t)(smarts[n].f_0da - race_laps) == 1)
                        g_9eb5 = 1;
                    else {
                        if (g_9684 == 1)
                            play_sound(0x74);
                        else
                            play_sound(0x42);
                        g_9e60[n] = frame_count - g_9e60[n];
                    }
                } else if (smarts[n].f_0da == race_laps) {
                    play_sound(0x69);
                    play_sound_at(0x42, 14, n, 1);
                    g_9e60[n] = frame_count - g_9e60[n];
                }
                if (g_91fc) {
                    smarts[n].f_148 = -2;
                    smarts[n].goal.a = 0;
                    smarts[n].goal.b = 0;
                    smarts[n].f_038 = 2;
                    smarts[n].f_03c = 2;
                    g_9eb5 = 1;
                }
                object_records[14][n].f_51 = 2;
                if (g_9eb5) {
                    play_sound(0x14);
                    race_radar_background(0);
                    for (i = g_9318 * 2; i < (int16_t)(g_9318 * 2 + g_9ea2 + g_9ea4); i++)
                        fn_12_3e98(i);
                    for (i = 0; i <= last_smart; i++)
                        if (i != n || smarts[i].goal.a != 0) {
                            smarts[i].f_148 = -2;
                            smarts[i].goal.a = 12;
                            smarts[i].goal.b = 0;
                            smarts[i].f_038 = 2;
                            smarts[i].f_03c = 2;
                            if (object_records[14][i].f_51 == 0)
                                object_records[14][i].f_51 = 1;
                        }
                }
            }
        }
    }
    smarts[n].f_094 = now_ms + 60;
}

/* Chooses racer n's next target: another racer, a pickup or object, or
 * the checkpoint route (f06/f08 = target type/index, f36 = mode)
 * [inferred]. k is unused. */
/* 4:2f98 */
void fn_04_2f98(int16_t n, int16_t k)
{
    int16_t t;
    int16_t i;
    int16_t j;
    int16_t a;
    int16_t b;
    int16_t ratio;
    int16_t rel;
    int16_t cls;
    int16_t arr[8];
    int32_t best1;
    int32_t best2;
    int32_t best4;
    int32_t best3;
    int32_t sc;
    int32_t c[4];
    int32_t best5;
    int16_t sel1;
    int16_t sel2;
    int16_t sel4t;
    int16_t sel4i;
    int16_t sel3t;
    int16_t sel3i;
    int16_t sel5;
    int16_t sel6;
    int16_t first;
    int16_t ok;
    (void)k;

    if (smarts[n].f_052 == -1) {
        first = 1;
        smarts[n].f_052 = 0;
    } else
        first = 0;
    smarts[n].f_094 = now_ms + 3000;
    cls = ship_classes[smarts[n].cls].team;
    if (object_records[7][0].f_18 == 0 && n == ambulance_ship) {
        smarts[n].f_052 = 7;
        smarts[n].f_098 = now_ms + 10000;
        smarts[n].f_058 = n;
        smarts[n].f_09c = now_ms + 5000;
        smarts[n].f_0ed = 0;
        return;
    }
    if (cls == 7) {
        do {                    /* break = the out-of-line block after it */
            if (smarts[n].enemy_attitude < 2) {
                if (smarts[n].f_054 == 14 && g_913c == 0 && g_913a == 0)
                    break;
                if (smarts[n].enemy_attitude == 1)
                    smarts[n].f_052 = 0x16;
                else
                    smarts[n].f_052 = 0x17;
                smarts[n].f_054 = 14;
                if (smarts[n].f_0cd >= 0)
                    smarts[n].f_056 = smarts[n].f_0cd;
                else if (smarts[n].f_056 < 0 || smarts[n].f_056 > last_smart) {
                    smarts[n].f_056 = main_ship;
                    smarts[n].f_052 = 0x14;
                }
                smarts[n].f_0ed = 1;
                return;
            }
            if (smarts[n].goal.a != 11 || object_records[11][smarts[n].goal.b].f_18) {
                smarts[n].f_052 = 0x14;
                return;
            }
            smarts[n].f_006 = 11;
            smarts[n].f_008 = 0;
            smarts[n].f_036 = 2;
            smarts[n].f_03a = 2;
            fn_04_6700(n);
            return;
        } while (0);
        show_ship_message(main_ship, 14, n, 0xb7);
        smarts[n].f_006 = 12;
        smarts[n].f_008 = 0;
        smarts[n].f_036 = 2;
        smarts[n].f_03a = 2;
        return;
    }
    best2 = best1 = 80000;
    sel1 = -1;
    sel2 = -1;
    for (i = 0; i <= last_smart; i++) {
        arr[i] = rand() % 2 + 1;
        arr[i] -= smarts[n].enemy_attitude;
        if (first && smarts[n].goal.a == 14 && smarts[n].goal.b == i)
            ok = 0;
        else
            ok = 1;
        if (object_records[14][i].f_18 == 0 && smarts[i].flag && i != n && ok) {
            sc = (int16_t)(map_distance(&a, &b, object_records[14][i].pos, object_records[14][n].pos) + 300);
            if (sc < 250)
                arr[i]++;
            ratio = strength_ratio(n, i);
            rel = attitude_to(n, i);
            if (i == main_ship)
                sc -= sc >> 2;
            if (abs_int16(rel) > 160)
                sc -= sc >> 2;
            arr[i] -= rel / 100;
            if ((smarts[n].relations + 8)[i] > 3) {
                sc -= sc >> 2;
                arr[i]++;
            }
            if (n == main_ship)
                arr[i]++;
            if (smarts[n].goal.a == 14 && smarts[n].goal.b == i) {
                if (smarts[n].f_038 == 1) {
                    sc >>= 1;
                    arr[i] += 2;
                    if (smarts[n].f_146 == 8) {
                        arr[i] += 2;
                        sc = min(sc >> 3, 70);
                    }
                } else {
                    arr[i]++;
                    sc -= sc >> 2;
                }
            }
            if (smarts[i].goal.a == 14 && smarts[i].goal.b == n) {
                if (smarts[i].f_038 == 1) {
                    if (smarts[n].f_13e[i] < -2)
                        sc *= -(smarts[n].f_13e[i] / 2);
                    else {
                        sc >>= 1;
                        arr[i] += 2;
                        rel -= 300;
                    }
                } else {
                    arr[i]++;
                    sc >>= 1;
                }
            }
            if (smarts[n].f_0c2[i] == -1)
                sc = (sc + 1000) * 5;
            else if (smarts[n].f_0c2[i] > 0 && smarts[n].f_0c2[i] < 9) {
                sc = sc * (9 - smarts[n].f_0c2[i]) / 10;
                arr[i] += smarts[n].f_0c2[i] / 2;
            }
            if ((smarts[n].friend_attitude - 1) * 50 < rel || (cls == 4 && rel > -100)
                || ship_classes[smarts[i].cls].team == cls) {
                if (smarts[i].f_038 == 1) {
                    sc >>= 1;
                    if (smarts[i].goal.a == smarts[n].goal.a && smarts[i].goal.b == smarts[n].goal.b)
                        sc = sc * 2 / 3;
                }
                sc = sc * (smarts[n].friend_attitude * 3 + 4) / 6;
                if (cls == 4)
                    sc -= sc >> 2;
                if (sc < best1) {
                    best1 = sc;
                    sel1 = i;
                }
            } else {
                sc = sc * ((smarts[n].enemy_attitude + 2) * 2) / 6;
                arr[i] -= smarts[n].enemy_attitude;
                if (ratio > 300 || ratio < 50) {
                    sc = (sc + 100) * 2;
                    arr[i]--;
                }
                if (g_8680[i] == n)
                    sc += 100000;
                if (ratio < 25 || smarts[n].system_pct[0] < 40) {
                    sc = (sc + 150) * 2;
                    arr[i] -= 2;
                }
                if (cls == 2 || cls == 4 || cls == 5) {
                    sc = (sc + 500) * 2;
                    arr[i] -= 2;
                }
                if (cls == 3 || cls == 6) {
                    sc -= sc >> 2;
                    arr[i]++;
                    if (cls == 3) {
                        if (smarts[i].resources > 250)
                            sc -= sc >> 2;
                        if (smarts[n].f_0cd == i)
                            sc += sc / -3;
                    }
                }
                if (cls == 1 && ship_classes[smarts[i].cls].team == 2) {
                    sc /= 2;
                    arr[i] += 2;
                }
                if (smarts[n].f_0ee[i] > 5)
                    sc += 80000;
                if (smarts[i].cloaked)
                    sc <<= 2;
                if (smarts[n].goal.a == 14 && smarts[n].goal.b == i)
                    sc = sc * 2 / 3;
                if (sc < best2) {
                    best2 = sc;
                    sel2 = i;
                }
            }
        }
    }
    best4 = best3 = 80000;
    sel4t = sel4i = sel3t = sel3i = -1;
    for (t = 0; t < 14; t++)
        if (t == 0 || t == 3 || t == 4 || t == 9 || t == 11 || t == 8)
            for (i = 0; i < object_live_counts[t]; i++) {
                if (first && smarts[n].goal.a == t && smarts[n].goal.b == i)
                    ok = 0;
                else
                    ok = 1;
                if (object_records[t][i].f_18 == 0 && ok) {
                    sc = (int16_t)(map_distance(&a, &b, object_records[t][i].pos, object_records[14][n].pos) + 300);
                    if (smarts[n].goal.a == t && smarts[n].goal.b == i)
                        sc = max(1, sc - 100) * 2 / 3;
                    switch (t) {
                    case 3:
                        sc = (sc + 450) << 2;
                        break;
                    case 8:
                        if ((int16_t)(g_9318 * 2) > i)
                            sc = (sc + 1500) << 3;
                        else if (g_3d50[t].f_1c != 2)
                            sc = (sc + 350) * 2;
                        else if (g_3d50[t].f_0a == -3)
                            sc = (sc + 2500) << 3;
                        break;
                    case 0:
                    case 4:
                    case 11:
                        if (t == 0) {
                            if (object_records[0][i].f_54 && smarts[n].system_pct[0] < 50)
                                sc = (sc + 200) * 2;
                            if (g_9000 > 1)
                                sc -= sc / 4;
                        } else if (t == 11) {
                            if (g_8560[i].f_00 == 3 || g_9320 == 7) {
                                if (g_8680[g_8560[i].f_0a] == n)
                                    sc /= 5;
                                if (cls == 3)
                                    sc = sc / 3;
                            } else if (cls == 3)
                                sc = sc / 3;
                            else
                                sc = sc * 3;
                        } else if (smarts[n].fuel > 200) {
                            sc <<= 2;
                            if ((int16_t)(ship_classes[smarts[n].cls].fuel_max - 100) < smarts[n].fuel)
                                sc += 80000;
                        } else if (smarts[n].fuel < 150)
                            sc >>= 3;
                        if (object_records[t][i].f_53 == 1) {
                            if (cls == 2 || cls == 5)
                                sc >>= 2;
                            if (cls == 6)
                                sc -= sc >> 2;
                            if (g_9000 < 2 && n != main_ship) {
                                if (t == 0)
                                    sc = (sc - (int16_t)(g_967e * 5) + 300) * 100 / max(10, g_967e);
                                else
                                    sc = sc * max(10, g_967e) / 100;
                            }
                            for (j = 0; j <= last_smart; j++)
                                if (j != n && smarts[j].f_148 == t && smarts[j].f_149 == i
                                    && smarts[j].flag && object_records[14][j].f_18 == 0 && cls != 6
                                    && (ship_classes[smarts[j].cls].team == cls || attitude_to(n, j) > -200)) {
                                    sc = (800 > attitude_to(n, j) + sc + 300 ? 800 : attitude_to(n, j) + sc + 300)
                                         * ((6 - smarts[n].friend_attitude) * 2);
                                    if (attitude_to(n, j) > 100)
                                        sc += 80000;
                                }
                            if (sc < best4) {
                                best4 = sc;
                                sel4t = t;
                                sel4i = i;
                            }
                        }
                        break;
                    }
                    if (object_records[t][i].f_53 != 1) {
                        sc += 100;
                        if (n != main_ship)
                            sc = sc * max(10, g_967e) / 100;
                        else
                            sc = (sc + 400) * 2;
                        sc = sc * ((smarts[n].enemy_attitude + 2) * 2) / 6;
                        if (cls == 6)
                            sc -= sc >> 2;
                        else if (cls == 2)
                            sc += sc >> 1;
                        if ((smarts[n].enemy_attitude + 6) * 5 > smarts[n].system_pct[0]
                            || (int32_t)smarts[n].resources + smarts[n].credit <= 200) {
                            if (t == 0)
                                sc *= 3;
                            else if ((int16_t)((9 - g_9334) * 20) < (int16_t)(g_967e * 2))
                                sc += 80000;
                            else
                                sc <<= 2;
                        }
                        if (sc < best3) {
                            best3 = sc;
                            sel3t = t;
                            sel3i = i;
                        }
                    }
                }
            }
    best1 += best1 >> 2;
    sel5 = -1;
    for (t = 0; t <= last_smart; t++)
        if (object_records[14][t].f_18 == 0 && smarts[t].flag && t != n && t != sel1 && smarts[t].f_038 == 1
            && smarts[t].goal.a == 14 && smarts[t].goal.b == sel1 && g_8680[t] != n) {
            sel5 = t;
            if (strength_ratio(sel1, t) < 60)
                best1 >>= 2;
            else
                best1 -= best1 >> 2;
            if (ship_classes[smarts[sel5].cls].team == cls)
                best1 += 80000;
            if (ship_classes[smarts[sel5].cls].team == cls || (int16_t)(attitude_to(n, sel5) + 100) > attitude_to(n, sel1))
                best1 += 80000;
            if ((smarts[n].friend_attitude + 3) * 10 > smarts[n].system_pct[0])
                best1 += 80000;
            if ((int32_t)smarts[n].resources + smarts[n].credit < -50 && smarts[n].enemy_attitude > 0 && smarts[n].system_pct[0] < 65)
                best1 += 80000;
            if (cls == 4)
                best1 -= best1 >> 2;
        }
    c[0] = best1;
    c[1] = best2;
    c[2] = best4;
    c[3] = best3;
    if (c[0] > 20000 && c[1] > 20000 && c[2] > 20000) {
        c[0] = c[1] = c[2] = c[3] = 90000;
        for (t = 0; t < object_live_counts[0]; t++)
            if (object_records[0][t].f_18 == 0) {
                if (object_records[0][t].f_53 == 1)
                    c[2] = 100;
                else
                    c[3] = 100;
                break;
            }
    }
    best5 = 80000;
    sel6 = -1;
    for (t = 0; t < 4; t++)
        if (c[t] < best5) {
            best5 = c[t];
            sel6 = t;
        }
    if (sel6 == 0 && sel1 != -1) {
        if (sel5 != -1 && strength_ratio(n, sel5) > smarts[n].friend_attitude * 32
            && smarts[n].f_0c2[sel5] != -1
            && !(first && smarts[n].goal.a == 14 && smarts[n].goal.b == sel5)) {
            smarts[n].f_006 = 14;
            smarts[n].f_008 = sel5;
            smarts[n].f_036 = 1;
            smarts[n].f_03a = 2;
            if (sel1 == main_ship)
                fn_04_474c(n, 14, sel5, 5);
            fn_04_8346(n, 14, sel5, 1);
            return;
        }
        if (smarts[sel1].f_038 == 1
            && (smarts[sel1].goal.a != 14
                || (ship_classes[smarts[smarts[sel1].goal.b].cls].team != cls
                   && (int16_t)(attitude_to(n, smarts[sel1].goal.b) + 100) < attitude_to(n, sel1)))
            && smarts[n].system_pct[0] > 35
            && object_records[smarts[sel1].goal.a][smarts[sel1].goal.b].f_18 == 0
            && !(first && smarts[sel1].goal.a == smarts[n].goal.a && smarts[sel1].goal.b == smarts[n].goal.b)
            && (n != main_ship || (smarts[sel1].goal.a != 3 && smarts[sel1].goal.a != 8)
                || (smarts[sel1].goal.a == smarts[n].goal.a && smarts[sel1].goal.b == smarts[n].goal.b)
                || rand() % 30 == 2)) {
            smarts[n].f_006 = smarts[sel1].goal.a;
            smarts[n].f_008 = smarts[sel1].goal.b;
            smarts[n].f_036 = 1;
            smarts[n].f_03a = 2;
            if (sel1 == main_ship)
                fn_04_474c(n, smarts[sel1].goal.a, smarts[sel1].goal.b, 2);
            if (fn_04_8346(n, smarts[n].f_006, smarts[n].f_008, 2))
                return;
        }
        if (c[2] < 80000
            && ((int16_t)(rand() % 30 + g_967e * 2) > (int16_t)(190 - g_9334 * 20) || n == main_ship || g_9000 == 2
                || (smarts[n].goal.a == 0 && smarts[n].f_038 == 2)))
            sel6 = 2;
        else
            goto d1;
    }
d0:
    if (sel6 == 1 && sel2 != -1) {
        if (rand() % 3 + 1 < arr[sel2] && (smarts[n].enemy_attitude + 2) * 10 < smarts[n].system_pct[0]
            && (int32_t)smarts[n].resources + smarts[n].credit > -50) {
            smarts[n].f_006 = 14;
            smarts[n].f_008 = sel2;
            smarts[n].f_036 = 1;
            smarts[n].f_03a = 2;
            set_target(n, 14, sel2);
            if (cls == 3 && smarts[sel2].resources > 400) {
                smarts[n].f_054 = 14;
                smarts[n].f_056 = sel2;
                smarts[n].f_0cd = sel2;
                fn_04_8346(n, 14, sel2, 13);
                smarts[n].f_052 = 4;
                smarts[n].f_098 = now_ms + 30000;
                smarts[n].f_058 = n;
                g_8e00 = g_8e04 = g_9680 = g_9682 = smarts[n].f_0ed = 0;
                show_ship_message(sel2, 14, n, 0x67);
                smarts[n].f_094 = now_ms + 500;
                return;
            /* Reached only by `goto d1`; CL places it after the block
             * above [layout-only, inferred: the original may have used
             * plain gotos, which make CL 8.00c crash here (C1001)]. */
            if (0) {
d1:
                if (c[2] < 80000
                    && ((smarts[n].enemy_attitude + 6) * 5 > smarts[n].system_pct[0]
                        || (int32_t)smarts[n].resources + smarts[n].credit <= 200))
                    sel6 = 2;
                else if (c[3] < 80000)
                    sel6 = 3;
                else if (c[1] < 80000)
                    sel6 = 1;
                else if (c[2] < 80000)
                    sel6 = 2;
                else {
                    best5 = 30000;
                    for (t = 0; t < (int16_t)(g_9318 * 2); t += 2) {
                        sc = map_distance(&a, &b, object_records[14][n].pos, object_records[12][t].pos);
                        if (sc < best5) {
                            fn_13_9ae8(n);
                            best5 = sc;
                            show_ship_message(main_ship, 14, n, 0xb7);
                            smarts[n].f_006 = 12;
                            smarts[n].f_008 = t;
                            smarts[n].f_036 = 2;
                            smarts[n].f_03a = 2;
                        }
                    }
                    return;
                }
                goto d0;
            }
            }
            fn_04_8346(n, 14, sel2, 3);
            return;
        }
        if (c[2] < 80000
            && ((int16_t)((9 - g_9334) * 20) < (int16_t)(g_967e * 2) || n == main_ship || g_9000 == 2 || c[3] >= 80000))
            sel6 = 2;
        else if (c[3] < 80000)
            sel6 = 3;
    }
    if (sel6 == 2) {
        if (sel4t != -1 && sel4i != -1) {
            if ((cls == 6 || smarts[n].enemy_attitude < 1) && cls == 4
                && (smarts[n].enemy_attitude + 2) * 150 + rand() % 600 < (int32_t)smarts[n].resources + smarts[n].credit
                && smarts[n].system_pct[0] > 50) {
                smarts[n].f_006 = sel4t;
                smarts[n].f_008 = sel4i;
                smarts[n].f_036 = 1;
                smarts[n].f_03a = 2;
                fn_04_8346(n, sel4t, sel4i, 4);
                return;
            }
            fn_13_9ae8(n);
            if (smarts[n].system_pct[0] < 40 && sel4t == 0 && object_records[0][sel4i].f_54) {
                set_target(n, sel4t, sel4i);
                fn_13_9ce0(n);
                if (c[1] < 20000) {
                    smarts[n].f_006 = 14;
                    smarts[n].f_008 = sel2;
                    smarts[n].f_036 = 3;
                    smarts[n].f_03a = 2;
                    return;
                }
                if (c[0] < 20000) {
                    smarts[n].f_006 = 14;
                    smarts[n].f_008 = sel1;
                    smarts[n].f_036 = 3;
                    smarts[n].f_03a = 2;
                    return;
                }
            }
            smarts[n].f_006 = sel4t;
            smarts[n].f_008 = sel4i;
            smarts[n].f_036 = 2;
            if ((int16_t)((9 - g_9334) * 20) > (int16_t)(g_967e * 2) && n != main_ship && g_9000 < 2)
                smarts[n].f_036 = 3;
            smarts[n].f_03a = 2;
            if (sel4t == 0 && object_records[0][sel4i].f_2f < 0) {
                smarts[n].f_036 = 1;
                fn_04_6e70(n);
            }
            fn_04_6700(n);
            return;
        }
    }
    if (sel6 == 3) {
        if (n != main_ship || !flow_interactive || (best3 < 600 && smarts[n].system_pct[0] > 45)
            || best4 < 80000 || sel3t == 0 || sel3t == 9 || sel3t == 2) {
            if (sel3t != -1 && sel3i != -1 && sel3t <= 14) {
                if ((cls == 6 || rand() % (smarts[n].enemy_attitude + 2) < 2 || smarts[n].f_036 == 1
                     || (sel3t != 3 && sel3t != 8))
                    && (smarts[n].enemy_attitude + 2) * 10 < smarts[n].system_pct[0]) {
                    smarts[n].f_006 = sel3t;
                    smarts[n].f_008 = sel3i;
                    smarts[n].f_036 = 1;
                    smarts[n].f_03a = 2;
                    fn_04_8346(n, sel3t, sel3i, 5);
                    return;
                }
                if (frame_count < 1200 && best4 < 40000 && (best1 < 10000 || best2 < 10000)) {
                    fn_13_9ae8(n);
                    smarts[n].f_006 = sel3t;
                    smarts[n].f_008 = sel3i;
                    smarts[n].f_036 = 3;
                    smarts[n].f_03a = 2;
                    return;
                }
            }
        }
    }
    best5 = 20000;
    if (frame_count > 800 || (smarts[n].f_006 == 8 && smarts[n].f_008 == 0 && smarts[n].f_036 == 3)) {
        for (t = 0; t < (int16_t)(g_9318 * 2); t += 2) {
            sc = map_distance(&a, &b, object_records[14][n].pos, object_records[12][t].pos);
            if (sc < best5) {
                best5 = sc;
                show_ship_message(main_ship, 14, n, 0xb7);
                smarts[n].f_006 = 12;
                smarts[n].f_008 = t;
                smarts[n].f_036 = 2;
                smarts[n].f_03a = 2;
            }
        }
    } else {
        if (smarts[n].f_036)      /* empty: leaves the dead imul [layout-only] */
            { }
        smarts[n].f_098 = now_ms + 3000;
        smarts[n].f_058 = n;
        smarts[n].f_006 = 8;
        smarts[n].f_008 = 0;
        smarts[n].f_036 = 3;
        smarts[n].f_03a = 2;
    }
}

/* Per-frame steering of racer n toward its current target [inferred]. */
/* 4:0bde */
void fn_04_0bde(int16_t n)
{
    int16_t d;
    int16_t a;
    int16_t b;
    int16_t kind;
    int16_t idx;
    int16_t old;
    int16_t i;
    int16_t mode;
    int16_t same;
    int16_t ok;
    POINT tgt;
    POINT scr;
    RECT r1;
    RECT r2;
    RECT r3;

    if (n == ambulance_ship && g_9e49 >= 1 && g_9e49 <= 6)
        return;
    g_1cb8[n]++;
    ok = 1;
    if (g_9320 == 6 && (g_9eb5 == 0 || smarts[n].goal.a == 0)) {
        fn_04_144c(n, detail_level > 0 || g_1cb8[n] & 1);
        smarts[n].f_006 = smarts[n].goal.a;
        smarts[n].f_008 = smarts[n].goal.b;
        smarts[n].f_03a = smarts[n].f_03c;
        smarts[n].f_036 = smarts[n].f_038;
        if (play_mode != 2)
            fn_04_4fc8(n);
    }
    if (smarts[n].f_036 == 1 || smarts[n].f_006 != smarts[n].goal.a || smarts[n].f_008 != smarts[n].goal.b)
        same = 0;
    else
        same = 1;
    kind = smarts[n].f_006;
    idx = smarts[n].f_008;
    if (kind == -1)
        fn_04_0078(n);
    if (kind == 14 && smarts[idx].cloaked) {
        tgt.x = smarts[idx].last_seen_pos.x;
        tgt.y = smarts[idx].last_seen_pos.y;
    } else if (kind == 12 && !(idx & 1) && object_records[14][n].on_screen && object_records[8][idx].on_screen
               && object_records[8][idx].screen_pos.y < object_records[14][n].screen_pos.y) {
        tgt.y = object_records[kind][idx].pos.y - 400;
        scr = world_to_screen(object_records[12][idx].pos);
        if (object_records[14][n].screen_pos.x > scr.x)
            tgt.x = object_records[kind][idx].pos.x + 1400;
        else
            tgt.x = object_records[kind][idx].pos.x - 1400;
        if (tgt.x < 0)
            tgt.x += (LO16(map_size)) * 8;
        else if (tgt.x > (int16_t)((LO16(map_size)) * 8))
            tgt.x -= (LO16(map_size)) * 8;
    } else
        tgt = object_records[kind][idx].pos;
    d = map_distance(&a, &b, object_records[14][n].pos, tgt);
    if (smarts[n].f_036 != 2 && d < 220) {
        if ((kind == 14 && smarts[n].f_052 == 5) || smarts[n].f_052 == 20)
            smarts[n].f_03a = 7;
        else if ((kind == 9 && d < 180 && smarts[n].goal.a == 9 && smarts[n].f_036 == 1)
                 || (kind == 14 && smarts[idx].f_006 == 14 && smarts[idx].f_008 == n
                    && (abs_int16(object_records[14][n].vx) > 34 || abs_int16(object_records[14][n].vy) > 34))) {
            fn_11_5ab6(n, 5);
            ok = 0;
        }
    }
    if (smarts[n].f_036 == 1 && d > 100 && detail_level > 1
        && ((int32_t)object_records[14][n].vy * b + (int32_t)object_records[14][n].vx * a) / d < -50) {
        fn_11_5ab6(n, 5);
        ok = 0;
    }
    mode = smarts[n].f_03a;
    if (mode == 7) {
        mode = 3;
        smarts[n].f_03a = 2;
    }
    if (g_9320 == 6 && (smarts[n].f_03a == 3 || smarts[n].f_03a == 4) && g_9eb5 == 0) {
        smarts[n].f_006 = kind = smarts[n].goal.a;
        smarts[n].f_008 = idx = smarts[n].goal.b;
        if (smarts[n].f_03a == 3) {
            if (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52)
                smarts[n].f_149 += 2;
            else
                smarts[n].f_149 -= 2;
        } else if (smarts[n].f_03a == 4) {
            if (object_records[8][smarts[n].f_148 + g_9318 * 2].f_52)
                smarts[n].f_149 -= 2;
            else
                smarts[n].f_149 += 2;
        }
        smarts[n].f_036 = smarts[n].f_03a = mode = 2;
        smarts[n].f_061 = 1;
        tgt = object_records[kind][idx].pos;
    }
    old = object_records[14][n].heading;
    object_records[14][n].heading = steer_toward_direction(object_records[14][n].pos.y, object_records[14][n].pos.x,
                                               tgt.y, tgt.x, object_records[14][n].heading, mode, n,
                                               kind, idx, same);
    if (object_records[14][n].heading != old)
        fn_13_6716(n);
    if ((object_records[14][n].heading == old || (int16_t)(object_records[14][n].heading - old) == 1 || (int16_t)(object_records[14][n].heading - old) == -1
         || (g_9320 == 6 && smarts[n].f_03c == 2 && abs_int16(smarts[n].f_149 < 5) && g_9eb5 == 0))
        && smarts[n].f_038 != 5 && ok) {
        if (g_9320 != 6 || smarts[n].f_061 || g_9eb5)
            fn_11_5ab6(n, 1);
        else
            fn_11_5ab6(n, 6);
    } else if (smarts[n].f_03a == 3 || smarts[n].f_03a == 4) {
        fn_11_5ab6(n, 1);
        smarts[n].f_061 = 1;
    } else {
        fn_11_5ab6(n, 6);
        if (g_9320 == 6) {
            if (g_8e3c[n] < 2)
                smarts[n].f_016 = smarts[n].f_014 / 3;
            else if (g_8e3c[n] < 4)
                smarts[n].f_016 = smarts[n].f_014 / 2;
        }
    }
    if (smarts[n].f_03a == 3 || smarts[n].f_03a == 4)
        smarts[n].f_016 = smarts[n].f_014 / 3;
    if (smarts[n].f_03a == 5 && d < 70 && ok)
        fn_11_5ab6(n, 2);
    if (smarts[n].f_03a == 2 && smarts[n].f_036 == 2) {
        if (!(smarts[n].f_030 & 1) && g_932e > 1 && d < 220 && smarts[n].fuel > 200
            && object_records[14][n].heading == old && kind == 0)
            fn_11_5ab6(n, 2);
        else if (((d > 800 && smarts[n].system_pct[0] > 50 && smarts[n].fuel > 200 && ok)
                  || (g_9320 == 6 && d > 500 && object_records[14][n].f_51 == 0 && smarts[n].fuel > 200))
                 && object_records[14][n].heading == old) {
            if ((rand() % 18 == 0 && g_9320 != 6)
                || (g_9320 == 6 && object_records[14][n].f_51 == 0 && (!(rand() & 7) || smarts[n].f_149 > 2)))
                fn_11_5ab6(n, 2);
            smarts[n].f_061 = 1;
        } else if (d < 400 && d > 80 && detail_level > 1) {
            if (object_records[kind][idx].f_53 && (object_records[kind][idx].f_54 == 0 || kind == 4))
                for (i = 1; i < smarts[n].weapon_count; i++)
                    if (smarts[n].weapon[i] == 2) {
                        if (object_records[14][n].f_36 != 10 && object_records[14][n].f_36 != smarts[n].goal.a
                            && (kind != 0 || (int32_t)smarts[n].resources + smarts[n].credit >= 400)
                            && (kind != 4 || (int16_t)(ship_classes[smarts[n].cls].fuel_max - 50) >= smarts[n].fuel))
                            fn_04_584c(i, n, 0);
                        break;
                    }
        } else if (play_mode == 2 && d < 100)
            fn_11_5ab6(n, 2);
        if (object_records[14][n].on_screen == 0) {
            SetRect(&r1, object_records[kind][idx].pos.x - 0x90, object_records[kind][idx].pos.y - 0x90,
                    object_records[kind][idx].pos.x + 0x180, object_records[kind][idx].pos.y + 0x180);
            SetRect(&r2, object_records[14][n].pos.x, object_records[14][n].pos.y,
                    object_records[14][n].pos.x + object_records[14][n].world_size, object_records[14][n].pos.y + object_records[14][n].world_size);
            if (IntersectRect(&r3, &r1, &r2))
                fn_13_16ac(n, kind << 8 | (char)idx);
        }
    }
}

/* Race checkpoint progress for the player's ship [inferred]. */
/* 4:277a */
void fn_04_277a(void)
{
    POINT pos;
    POINT d1;
    POINT d2;
    POINT save;
    int16_t i;
    int32_t dist2;
    int32_t dist;
    int32_t r1;
    int32_t r2;
    int32_t r3;

    if (g_9eb5 == 1)
        return;
    if (smarts[main_ship].f_148 < 0) {
        smarts[main_ship].f_148 = 0;
        smarts[main_ship].f_0da = 0;
    }
    save.x = view_origin_x;
    save.y = view_origin_y;
    view_origin_x = (int16_t)(object_records[8][smarts[main_ship].f_148 + g_9318 * 2].pos.x - (LO16(view_size) << (view_shift - 1)));
    view_origin_y = (int16_t)(object_records[8][smarts[main_ship].f_148 + g_9318 * 2].pos.y - (HI16(view_size) << (view_shift - 1)));
    pos = world_to_screen(object_records[14][main_ship].pos);
    g_1cea = world_to_screen(object_records[8][smarts[main_ship].f_148 + g_9318 * 2].pos);
    if (smarts[main_ship].f_148 < (int16_t)(g_9ea2 - 1))
        g_1cee = world_to_screen(object_records[8][smarts[main_ship].f_148 + g_9318 * 2 + 1].pos);
    else
        g_1cee = world_to_screen(object_records[8][g_9318 * 2].pos);
    if (smarts[main_ship].f_148 > 0)
        g_1cf2 = world_to_screen(object_records[8][smarts[main_ship].f_148 + g_9318 * 2 - 1].pos);
    else
        g_1cf2 = world_to_screen(object_records[8][g_9318 * 2 + g_9ea2 - 1].pos);
    g_8e48[main_ship] = dist = approx_hypot(d1.x = (int16_t)((pos.x - g_1cea.x) * 2) >> display_size,
                                       d1.y = (int16_t)((pos.y - g_1cea.y) * 2) >> display_size);
    if (dist < 350 || rand() % 5 == 0) {
        dist2 = approx_hypot(d2.x = (int16_t)((g_1cf2.x - g_1cea.x) * 2) >> display_size,
                           d2.y = (int16_t)((g_1cf2.y - g_1cea.y) * 2) >> display_size);
        r1 = (((int32_t)d2.x * d1.x + (int32_t)d2.y * d1.y) << 7) / (dist * dist2);
        if (r1 < 0) {
            dist2 = approx_hypot(d2.x = (int16_t)((g_1cee.x - g_1cea.x) * 2) >> display_size,
                               d2.y = (int16_t)((g_1cee.y - g_1cea.y) * 2) >> display_size);
            r2 = (((int32_t)d2.x * d1.x + (int32_t)d2.y * d1.y) << 7) / (dist * dist2);
            r3 = (((int32_t)d2.y * d1.x - (int32_t)d2.x * d1.y) << 7) / (dist * dist2);
            if (r2 > r1) {
                play_sound(2);
                if (object_records[14][main_ship].f_51 == 0) {
                    int16_t v;

                    if (smarts[main_ship].f_0da < 0)
                        v = -1 - smarts[main_ship].f_0da;
                    else
                        v = smarts[main_ship].f_0da;
                    g_3d4c[(main_ship * race_laps + v) * g_9ea2 + smarts[main_ship].f_148 + 1] = frame_count;
                    for (i = 0; i <= last_smart; i++)
                        if (object_records[14][i].f_18 == 0 && i != main_ship
                            && g_3d4c[(i * race_laps + v) * g_9ea2 + smarts[main_ship].f_148 + 1] != 0)
                            g_8e08[i] = g_3d4c[(i * race_laps + v) * g_9ea2 + smarts[main_ship].f_148 + 1]
                                - g_3d4c[(main_ship * race_laps + v) * g_9ea2 + smarts[main_ship].f_148 + 1];
                        else if (g_8e08[i] < 0)
                            g_8e08[i] = 50000;
                    if (smarts[main_ship].f_148 < (int16_t)(g_9ea2 - 1))
                        smarts[main_ship].f_148++;
                    else {
                        smarts[main_ship].f_148 = 0;
                        smarts[main_ship].f_0da = -1 - smarts[main_ship].f_0da;
                    }
                }
            }
            g_1d02 = r3;
        }
    }
    if (object_records[14][main_ship].f_51 && frame_count - g_9e70[main_ship] > 600 && g_9eb5 == 0)
        smarts[main_ship].f_0da = -1 - race_laps;
    if (smarts[main_ship].f_0da < 0) {
        if ((int16_t)(object_records[14][main_ship].pos.x + object_records[14][main_ship].world_size) > (int16_t)(object_records[12][1].pos.x + 350)
            && object_records[14][main_ship].pos.x < (int16_t)(object_records[12][1].pos.x + 2000)
            && (int16_t)(object_records[14][main_ship].pos.y + object_records[14][main_ship].world_size) > g_9ea8[g_9322].x
            && object_records[14][main_ship].pos.y < g_9ea8[g_9322].y
            && (object_records[14][main_ship].vx > 0 || (int16_t)(smarts[main_ship].f_0da + race_laps) == -1)) {
            play_sound(0x72);
            if (object_records[14][main_ship].f_51 == 0) {
                g_9e80[main_ship] = g_9e70[main_ship];
                g_9e70[main_ship] = frame_count;
                if (g_9e90[main_ship] == 0 || frame_count - g_9e80[main_ship] < g_9e90[main_ship])
                    g_9e90[main_ship] = g_9e70[main_ship] - g_9e80[main_ship];
            }
            smarts[main_ship].f_0da = -smarts[main_ship].f_0da;
            if ((int16_t)(smarts[main_ship].f_0da - race_laps) == -1)
                play_sound(0x4f);
            if (smarts[main_ship].f_0da >= race_laps && g_9eb5 == 0)
                fn_04_2da2();
        }
    }
    view_origin_x = save.x;
    view_origin_y = save.y;
}

/* Racer n reports what hit it (event ev, attacker kind/m) [inferred]. */
/* 4:474c */
void fn_04_474c(int16_t n, int16_t kind, int16_t m, int16_t ev)
{
    if (g_1d06 > now_ms || object_records[14][n].on_screen == 0)
        return;
    g_1d06 = now_ms + 20000;
    if (ev == 5)
        show_ship_message(main_ship, 14, n, 0xa5);
    else if (ev == 2) {
        if (kind == 3 || kind == 8 || kind == 1)
            show_ship_message(main_ship, 14, n, 0xa6);
        else if (kind == 9)
            show_ship_message(main_ship, 14, n, 0xa7);
        else if (kind == 0 && object_records[0][m].f_53 == 1)
            show_ship_message(main_ship, 14, n, 0xa8);
        else if (kind == 0)
            show_ship_message(main_ship, 14, n, 0xa9);
        else if (kind == 2)
            show_ship_message(main_ship, 14, n, 0xaa);
        else if (kind == 14 && attitude_to(n, m) < 0 && ship_classes[smarts[m].cls].team == 3)
            show_ship_message(main_ship, 14, n, 0xad);
        else if (kind == 14 && attitude_to(n, m) < 0)
            show_ship_message(main_ship, 14, n, 0xab);
        else if (kind == 14)
            show_ship_message(main_ship, 14, n, 0xac);
    }
}

/* Picks ship n's current target and its approach side [inferred]. */
/* 4:4fc8 */
void fn_04_4fc8(int16_t n)
{
    int16_t d;
    int16_t a;
    int16_t b;
    int16_t best;
    int16_t sel = 0;
    int16_t i;
    int32_t dx;
    int32_t dy;
    int32_t ex;
    int32_t ey;
    int32_t c;
    int32_t v;
    int16_t changed;
    RECT rc2;
    RECT rc;
    (void)changed;

    changed = 1;
    if (object_records[14][n].on_screen == 0) {
        smarts[n].f_006 = smarts[n].goal.a;
        smarts[n].f_008 = smarts[n].goal.b;
        smarts[n].f_036 = smarts[n].f_038;
        smarts[n].f_03a = smarts[n].f_03c;
    } else {
        v = fn_13_1076(14, n);
        if (v != -1) {
            if (HIBYTE(v) == smarts[n].f_006 && LOBYTE(v) == smarts[n].f_008)
                changed = 0;
            smarts[n].f_006 = HIBYTE(v);
            smarts[n].f_008 = LOBYTE(v);
            smarts[n].f_036 = 3;
            if (HIBYTE(v) == 8 && g_3d50[LOBYTE(v)].f_0a == -3)
                smarts[n].f_03a = 5;
            else if (smarts[n].goal.a == 12 && smarts[n].f_038 == 2 && HIBYTE(v) == 8
                     && LOBYTE(v) < (int16_t)(g_9318 * 2)) {
                if (!(LOBYTE(v) & 1))
                    smarts[n].f_03a = 4;
                else
                    smarts[n].f_03a = 3;
            } else {
                dx = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].pos.x - object_records[14][n].pos.x);
                dy = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].pos.y - object_records[14][n].pos.y);
                ex = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].vx - object_records[14][n].vx);
                ey = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].vy - object_records[14][n].vy);
                if ((c = dx * ey - dy * ex) > 0)
                    smarts[n].f_03a = 4;
                else
                    smarts[n].f_03a = 3;
            }
        } else {
            best = 350;
            for (i = 0; i < object_live_counts[9]; i++)
                if (object_records[9][i].f_18 == 0 && object_records[9][i].on_screen != 0
                    && (smarts[n].goal.a != 9 || smarts[n].goal.b != i)) {
                    d = map_distance(&a, &b, object_records[14][n].pos, object_records[9][i].pos);
                    if (d < best) {
                        best = d;
                        sel = i;
                    }
                }
            if (best < 250) {
                smarts[n].f_006 = 9;
                smarts[n].f_008 = sel;
                smarts[n].f_036 = 3;
                dx = (int16_t)(object_records[9][sel].pos.x - object_records[14][n].pos.x);
                dy = (int16_t)(object_records[9][sel].pos.y - object_records[14][n].pos.y);
                ex = (int16_t)(object_records[9][sel].vx - object_records[14][n].vx);
                ey = (int16_t)(object_records[9][sel].vy - object_records[14][n].vy);
                if ((c = dx * ey - dy * ex) > 0)
                    smarts[n].f_03a = 4;
                else
                    smarts[n].f_03a = 3;
                best = 20000;
            } else
                best = 18888;
            for (i = 0; i < object_live_counts[6]; i++)
                if (object_records[6][i].f_18 == 0 && (g_6670[i + 4].r.left != 14 || g_6670[i + 4].r.top != n)
                    && (g_6670[i + 4].f_04.x) != 0x1b) {
                    d = map_distance(&a, &b, object_records[14][n].pos, object_records[6][i].pos);
                    if (d < best) {
                        best = d;
                        sel = i;
                    }
                }
            if (best < 160) {
                for (i = 1; i <= smarts[n].weapon_count; i++)
                    if (weapon_types[(int)smarts[n].weapon[i]].f_4e) {
                        if (smarts[n].weapon[i] != 2
                            || (object_records[14][n].f_36 == -1 && (weapon_types[(g_6670[i + 4].f_04.x)].f_12 == 1
                                                           || weapon_types[(g_6670[i + 4].f_04.x)].f_12 == 5)))
                            fn_04_584c(i, n, 0);
                        break;
                    }
            }
            if (best < 400) {
                if (smarts[n].enemy_attitude * 15 + 40 > smarts[n].system_pct[0]) {
                    smarts[n].f_006 = 6;
                    smarts[n].f_008 = sel;
                    smarts[n].f_036 = 3;
                    smarts[n].f_03a = 5;
                }
            } else if (best == 18888) {
                smarts[n].f_006 = smarts[n].goal.a;
                smarts[n].f_008 = smarts[n].goal.b;
                smarts[n].f_036 = smarts[n].f_038;
                smarts[n].f_03a = smarts[n].f_03c;
            }
        }
    }
    if (fn_13_371c(smarts[n].goal.a, smarts[n].goal.b) && object_records[14][n].on_screen == 0) {
        SetRect(&rc, object_records[14][n].pos.x - 800, object_records[14][n].pos.y - 800,
                object_records[14][n].pos.x + object_records[14][n].size + 800,
                object_records[14][n].pos.y + object_records[14][n].size + 800);
        if (IntersectRect(&rc2, (RECT *)&g_6670[smarts[n].goal.b / 2 - 4 + 4], &rc)
            && smarts[n].f_088 + 3000 < now_ms)
            fn_12_2288(14, n);
    }
}

/* Sets g_66e8[n].f0c from the side of the targeted object [inferred]. */
/* 4:5514 */
void fn_04_5514(int16_t n)
{
     /* same records seen from DS:66e4: makes CL
                                 * load f08 first in the compare [layout-only] */
    int32_t dx;
    int32_t dy;
    int32_t ex;
    int32_t ey;
                       /* never read: its load puts the record
                                 * address add before the es load */
    int32_t l;
    int32_t v;

    if (object_records[6][n].on_screen) {
        v = l = fn_13_1076(6, n);
        if (l != -1) {
            g_6670[n + 4].f_10 = HIBYTE(l);
            g_6670[n + 4].f_12 = LOBYTE(l);
            if (g_6670[n + 4].r.left != g_6670[n + 4].f_10 || g_6670[n + 4].r.top != g_6670[n + 4].f_12) {
                dx = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].pos.x - object_records[6][n].pos.x);
                dy = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].pos.y - object_records[6][n].pos.y);
                ex = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].vx - object_records[6][n].vx);
                ey = (int16_t)(object_records[HIBYTE(v)][LOBYTE(v)].vy - object_records[6][n].vy);
                if (dx * ey - dy * ex > 0)
                    g_6670[n + 4].f_14 = 4;
                else
                    g_6670[n + 4].f_14 = 3;
                return;
            }
        }
    }
    g_6670[n + 4].f_14 = 2;
}

/* 4:584c */
void fn_04_584c(int16_t s, int16_t n, int16_t t)
{
    int16_t k;

    if (object_records[14][n].dissolve_state)
        return;
    if (n == main_ship && play_mode == 0)
        g_8e28 = now_ms;
    k = smarts[n].weapon[s];
    if (weapon_types[k].f_4a == 0)
        smarts[n].f_0ca = smarts[n].enemy_attitude * 4 + weapon_types[k].f_30;
    else {
        smarts[n].f_0ca = 2;
        smarts[n].f_0d4 = weapon_types[k].f_30 * 3;
    }
    fn_13_4eec(n, 5);
    if (weapon_types[k].f_12)
        fire_weapon(k, 14, n);
    else if (k == 5)
        fn_13_1318(14, n, t, 5);
    else if (k == 4)
        fn_13_1318(14, n, t, 4);
    else if (k == 1)
        fn_11_8a42(14, n);
    else if (k == 2)
        fn_11_947a(14, n, 2);
    else if (k == 15)
        fn_11_947a(14, n, 15);
    else if (k == 3)
        fn_11_9fdc(14, n);
    else if (k == 23)
        fn_11_9daa(14, n);
    else if (k == 13)
        fn_11_9078(14, n);
    if (n == main_ship && play_mode && smarts[n].weapon_sel != s) {
        g_9524 = s;
        smarts[n].weapon_sel = s;
        fn_11_2f8c();
    }
    smarts[n].weapon_sel = s;
}

/* Scores how useful weapon slot s of racer n is against its current
 * target (-2000 / -100 / 0 = not usable) [inferred]. */
/* 4:6a78 */
int16_t fn_04_6a78(int16_t n, int16_t s)
{
    int16_t w;
    int16_t type;
    int16_t idx;
    int16_t a;
    int16_t b;
    int16_t rel;
    int16_t ratio;
    int16_t v;
    int16_t score;
    int16_t i;
    int16_t count;

    w = smarts[n].weapon[s];
    type = smarts[n].goal.a;
    idx = smarts[n].goal.b;
    if (weapon_types[w].f_32 == 0)
        return -2000;
    if (type != 14
        && ((smarts[n].ammo[s] < 14 && weapon_types[(int)smarts[n].weapon[s]].f_12)
            || weapon_types[(int)smarts[n].weapon[s]].f_34 > 3))
        return -2000;
    score = 0;
    if (type == 14) {
        rel = attitude_to(n, idx);
        ratio = strength_ratio(n, idx);
    } else {
        rel = -100;
        ratio = 100;
    }
    v = 7;
    if (rel < 0)
        v = 8;
    else
        v--;
    if (rel < -60)
        v++;
    if (rel > 60)
        v--;
    if (rel < -270)
        v++;
    if (rel > 250)
        v--;
    v -= smarts[n].enemy_attitude;
    if (ratio < 60)
        v++;
    if (ratio < 25)
        v++;
    if (ship_classes[smarts[n].cls].team == 3 || ship_classes[smarts[n].cls].team == 1
        || ship_classes[smarts[n].cls].team == 4)
        v += 2;
    v -= smarts[n].f_13e[smarts[n].goal.b] / 2;
    if (smarts[n].f_052 == 3 || smarts[n].f_052 == 4)
        v += 2;
    if (weapon_types[w].f_32 < v)
        v += (int16_t)(-(v - weapon_types[w].f_32) * 3) / 4;
    if (type == 14 && smarts[idx].f_0e2 && weapon_types[w].f_4a == 0)
        score += 7;
    if (weapon_types[w].f_4a && type != 14)
        return 0;
    if (weapon_types[w].f_32 < 3)
        return 0;
    if ((int16_t)(weapon_types[w].f_32 - 3) > v)
        return 0;
    score += rand() % 3 - abs_int16(v - weapon_types[w].f_32) + 12;
    if (w == 2) {
        count = 0;
        for (i = 0; i < object_live_counts[3]; i++) {
            if (object_records[3][i].f_18 == 0 && object_records[3][i].mass > 500
                && map_distance(&a, &b, object_records[3][i].pos, object_records[14][n].pos) < 320) {
                count++;
                if (count > 1)
                    break;
            }
        }
        for (i = 0; i < object_live_counts[8]; i++) {
            if (object_records[8][i].f_18 == 0 && object_records[8][i].mass > 500
                && map_distance(&a, &b, object_records[8][i].pos, object_records[14][n].pos) < 320) {
                count++;
                if (count > 1)
                    break;
            }
        }
        if (count == 0)
            return 0;
        if (count > 1)
            score += 2;
    }
    if (smarts[n].f_038 == 4) {
        if (weapon_types[w].f_0c == 2)
            score += 12;
        if (weapon_types[w].f_0c == 3)
            score += 7;
    }
    if (smarts[n].fuel < 250 && weapon_types[w].fuel_cost != 0) {
        score -= 2;
        if (smarts[n].fuel < 75)
            score -= 2;
        if (weapon_types[w].fuel_cost > 50)
            score -= 2;
        if ((int16_t)(weapon_types[w].fuel_cost * 2) > smarts[n].fuel)
            return 0;
    }
    if (weapon_types[w].f_34 != 0 && (int16_t)((weapon_types[w].f_34 + 5) * 5) > smarts[n].system_pct[0]) {
        score -= weapon_types[w].f_34;
        if ((int16_t)(weapon_types[w].f_34 * 3 + 13) > smarts[n].system_pct[0] || smarts[n].goal.a != 14)
            return -100;
    }
    if (score > 0 && weapon_types[w].f_4a && smarts[n].goal.a == 14) {
        if (smarts[n].f_0d4 > 0)
            return 0;
        if (smarts[n].f_038 == 4)
            score += 3;
        if (ratio > 250)
            return 0;
        if (type != 14)
            return 0;
        if (smarts[n].f_13e[smarts[n].goal.b] < 0)
            score += -(smarts[n].f_13e[smarts[n].goal.b] * 2 - 3);
    }
    return score;
}

/* 4:6e70 */
void fn_04_6e70(int16_t n)
{
    int16_t i;
    int16_t best;
    int16_t sel;
    int16_t v;
    int16_t j;

    i = smarts[n].weapon_sel;
    smarts[n].f_05f = 0;
    best = -1000;
    sel = -1;
    if (smarts[n].weapon_count <= 1)
        return;
    for (i = 1; i < smarts[n].weapon_count; i++) {
        if (smarts[n].ammo[i] > 0) {
            if (smarts[n].goal.a == 0 && object_records[0][smarts[n].goal.b].f_2f < 0 && smarts[n].weapon[i] == 5)
                v = 10000;
            else
                v = fn_04_6a78(n, i);
            if (v > best) {
                sel = i;
                best = v;
            }
        }
    }

    if (best > 0) {
        if (weapon_types[(int)smarts[n].weapon[sel]].f_0c == 2)
            smarts[n].f_05f = 2;
        else if (weapon_types[(int)smarts[n].weapon[sel]].f_0c == 3)
            smarts[n].f_05f = 3;
        else
            smarts[n].f_05f = 1;
        smarts[n].weapon_sel = sel;
    } else if (best == -100) {
        best = 100;
        for (j = 1; j < smarts[n].weapon_count; j++) {
            if (smarts[n].ammo[j] >= 0 && weapon_types[(int)smarts[n].weapon[j]].fuel_cost < smarts[n].fuel
                && weapon_types[(int)smarts[n].weapon[j]].f_34 < best) {
                best = weapon_types[(int)smarts[n].weapon[j]].f_34;
                sel = j;
            }
        }

        if (best < 100) {
            if (weapon_types[(int)smarts[n].weapon[sel]].f_0c == 2)
                smarts[n].f_05f = 2;
            else if (weapon_types[(int)smarts[n].weapon[sel]].f_0c == 3)
                smarts[n].f_05f = 3;
            else
                smarts[n].f_05f = 1;
            smarts[n].weapon_sel = sel;
        } else {
            smarts[n].weapon_sel = 0;
            smarts[n].f_05f = 1;
        }
    } else {
        smarts[n].weapon_sel = 0;
        smarts[n].f_05f = 1;
    }
    if (n == main_ship)
        fn_11_2f8c();
}

/* Decides whether the police or other enforcers are summoned against
 * the player (two warning stages via g_1d0a / g_1d0e) [inferred]. */
/* Racer n reacts to a grudge against racer j (f72 / fee): radio
 * message, then attack orders, ganging up for class 2 [inferred].
 * Returns 1 when it acted. */
/* 4:702e */
int16_t fn_04_702e(int16_t n)
{
    char buf[40];
    char name[20];
    int16_t j;
    int16_t k;
    int16_t age = 0;
    int16_t mode;
    int16_t found;
    int16_t locked;
    int16_t alt;

    locked = found = 0;
    if (smarts[n].f_0ee[main_ship] == 0)
        return 0;
    if ((smarts[n].relations + 8)[main_ship] == 0)
        return 0;
    if (in_demons_gate || g_9320 == 7 || g_9320 == 6)
        return 0;
    if (smarts[n].f_000 != 0 && smarts[n].f_000 < 4)
        smarts[n].f_000--;
    if ((n == main_ship && !flow_interactive) || object_records[14][n].on_screen == 0)
        return 0;
    if (smarts[n].f_000 != 0) {
        if (smarts[n].f_000 == 4)
            show_ship_message(main_ship, 14, n, 0x88);
        smarts[n].f_000--;
        return 0;
    }
    if (smarts[n].system_pct[0] < 45)
        return 0;
    if (ship_classes[smarts[n].cls].team == 4 || g_934e < 7)
        return 0;
    for (j = 0; j < last_smart; j++) {
        if (object_records[14][j].on_screen != 0 && j != n && (smarts[n].relations + 8)[j] > 5
            && ship_classes[smarts[n].cls].team != 7) {
            if (ship_classes[smarts[j].cls].team == ship_classes[smarts[n].cls].team
                && smarts[n].f_0ee[j] <= 8 && smarts[n].f_0ee[j] != 4) {
                smarts[n].f_0ee[j] = 0;
                return (smarts[n].relations + 8)[j] = 0;
            } else {
                if (smarts[n].f_0ee[j] <= 5) {
                    mode = 1;
                    if (rand() % 3 == 0)
                        lstrcpy(buf, player_name);
                    else if (smarts[n].enemy_attitude == 0)
                        LoadString(lang_module, 0x29c, buf, 40);
                    else if (smarts[n].enemy_attitude < 3)
                        LoadString(lang_module, 0x29d, buf, 40);
                    else if (smarts[n].enemy_attitude == 3)
                        LoadString(lang_module, 0x29e, buf, 40);
                } else {
                    mode = 0;
                    if (rand() % 3 == 0)
                        lstrcpy(buf, player_name);
                    else if (smarts[n].friend_attitude == 0)
                        LoadString(lang_module, 0x29f, buf, 40);
                    else if (smarts[n].friend_attitude < 2)
                        LoadString(lang_module, 0x2a0, buf, 40);
                    else if (smarts[n].friend_attitude == 3)
                        LoadString(lang_module, 0x2a1, buf, 40);
                }
                if (smarts[n].f_0ee[j] == 4) {
                    for (k = 0; k < 3; k++) {
                        if (g_4eec[ship_classes[smarts[n].cls].team][k] == smarts[j].pilot) {
                            found = 1;
                            if (shp_records == 0) {
                                load_master_shp();
                                locked = 1;
                            }
                            lstrcpy(name, shp_records[g_6b10[ship_classes[smarts[n].cls].team][k]].name);
                            age = wave_number - g_4fd0[ship_classes[smarts[n].cls].team][k];
                        }
                    }
                }
                if (!found && !(rand() & 1))
                    alt = 1;
                else
                    alt = 0;
                format_string(g_8d38, 0xbd9, 1, !(rand() & 1), (LPSTR)buf, alt, !found,
                           smarts[n].f_0ee[j] + 0x351, found, (LPSTR)name, age, g_09d6);
                if (locked && found)
                    free_master_files();
                show_ship_message(j, 14, n, mode + 0x4f);
                if (mode) {
                    if ((smarts[n].relations + 8)[j] < 9 || ship_classes[smarts[n].cls].team == 2) {
                        smarts[n].f_052 = 0;
                        smarts[n].f_006 = smarts[n].goal.a = 14;
                        smarts[n].f_008 = smarts[n].goal.b = j;
                        smarts[n].f_094 = now_ms + 8000;
                        smarts[n].f_038 = 1;
                        smarts[n].f_036 = 1;
                        smarts[n].f_03c = 2;
                        smarts[n].f_03a = 2;
                        if (ship_classes[smarts[n].cls].team == 2) {
                            for (k = 0; k <= last_smart; k++) {
                                if (ship_classes[smarts[k].cls].team == 2 && k != j) {
                                    smarts[k].f_038 = 3;
                                    smarts[k].f_036 = 3;
                                    smarts[k].f_03c = 2;
                                    smarts[k].f_03a = 2;
                                    smarts[k].f_052 = 0;
                                    smarts[k].f_006 = smarts[k].goal.a = 14;
                                    smarts[k].f_008 = smarts[k].goal.b = j;
                                    smarts[k].f_094 = now_ms + 15000;
                                }
                                if (ship_classes[smarts[k].cls].team == 0
                                    && (smarts[n].f_0ee[j] == 3 || smarts[n].f_0ee[j] == 1)) {
                                    smarts[k].f_052 = 2;
                                    smarts[k].f_098 = now_ms + 20000;
                                    smarts[k].f_054 = 14;
                                    smarts[k].f_056 = j;
                                    smarts[k].f_058 = n;
                                    smarts[k].f_0ed = 1;
                                    set_target(n, smarts[n].f_054, smarts[n].f_056);
                                    fn_04_8346(k, 14, j, 8);
                                    smarts[k].f_0ee[j] = 3;
                                    (smarts[k].relations + 8)[j] = 0;
                                }
                            }
                        } else
                            fn_04_8346(n, 14, j, 8);
                    } else {
                        if ((smarts[n].relations + 8)[j] < 14)
                            smarts[n].f_052 = 2;
                        else if ((smarts[n].relations + 8)[j] < 18)
                            smarts[n].f_052 = 3;
                        else
                            smarts[n].f_052 = 4;
                        fn_04_8346(n, 14, j, 8);
                        smarts[n].f_098 = now_ms + 20000;
                        smarts[n].f_054 = 14;
                        smarts[n].f_056 = j;
                        smarts[n].f_058 = n;
                        smarts[n].f_0ed = 1;
                        set_target(n, smarts[n].f_054, smarts[n].f_056);
                    }
                    if (smarts[n].f_0ee[j] == 4) {
                        for (k = 0; k < 3; k++)
                            if (g_4eec[ship_classes[smarts[n].cls].team][k] == smarts[j].pilot)
                                g_4eec[ship_classes[smarts[n].cls].team][k] = -1;
                    }
                }
                (smarts[n].relations + 8)[j] = 0;
                return 1;
            }
        }
    }
    return 0;
}

/* 4:7e2a */
void fn_04_7e2a(void)
{
    int16_t i;
    int16_t c6;
    int16_t c8;
    int16_t v;
    int16_t chance;
    int16_t ce;
    int16_t f;

    if (g_913a || g_913c || frame_count - g_8e2c < 400)
        return;
    if (frame_count < 500) {
        g_1d0e = g_1d12 = 0;
        g_1d0a = 0;
        return;
    }
    if (in_demons_gate || g_9320 == 6 || g_9320 == 7 || (int16_t)(g_0992 + 20) > g_932a)
        return;
    if (team_relations[3][ship_classes[smarts[main_ship].cls].team] < 150
        && (g_1d0a < now_ms || g_1d0a == 0)
        && detail_level / 2 + 3 > last_smart && smarts[main_ship].resources > 398) {
        f = 2;
        for (i = ce = c8 = 0; i <= last_smart; i++) {
            if (ship_classes[smarts[i].cls].team == 3) {
                f--;
                if (smarts[i].f_0cd == main_ship)
                    f = 0;
            }
            if (smarts[i].f_038 == 1 && smarts[i].goal.a == 14 && object_records[14][i].on_screen != 0) {
                ce++;
                if (smarts[i].goal.b == main_ship)
                    ce++;
            }
        }
        if (f > 0) {
            v = (int16_t)(smarts[main_ship].resources - 220) / 32 + team_relations[3][ship_classes[smarts[main_ship].cls].team] / -100
                + g_9334 / 3 - ce - last_smart;
            if (smarts[main_ship].system_pct[0] < 40)
                v++;
            if ((v = (int16_t)(f * v) / 2) > rand() % 720 && g_9334 > 0) {
                if (g_1d0a != 0 && g_1d0a < now_ms) {
                    fn_13_adbe(main_ship, 3, 0x69);
                    g_1d0a = 0;
                    return;
                }
                if (g_1d0a == 0) {
                    show_ship_message(main_ship, 7, 0, 0x6b);
                    g_1d0a = now_ms + 7000;
                    return;
                }
            }
        }
    }
    if (team_relations[4][ship_classes[smarts[main_ship].cls].team] > -50
        && (g_1d0e < now_ms || g_1d0e == 0)
        && detail_level / 2 + 3 > last_smart && smarts[main_ship].system_pct[0] < 60) {
        f = 2;
        for (i = c6 = c8 = 0; i <= last_smart; i++) {
            if (i != main_ship && smarts[i].flag) {
                if (ship_classes[smarts[main_ship].cls].team == 2) {
                    if (ship_classes[smarts[i].cls].team == 0) {
                        f--;
                        if (smarts[i].f_0cd == main_ship)
                            f = 0;
                    }
                } else if (ship_classes[smarts[main_ship].cls].team == 3) {
                    if (ship_classes[smarts[i].cls].team == 3) {
                        f--;
                        if (smarts[i].f_0cd == main_ship)
                            f = 0;
                    }
                } else if (ship_classes[smarts[i].cls].team == 4) {
                    f--;
                    if (smarts[i].f_0cd == main_ship)
                        f = 0;
                }
                if (ship_classes[smarts[i].cls].team == ship_classes[smarts[main_ship].cls].team)
                    c8++;
                if (smarts[i].f_038 == 1 && smarts[i].goal.a == 14 && smarts[i].goal.b == main_ship) {
                    c6++;
                    if (strength_ratio(main_ship, i) < 40)
                        c6++;
                }
            }
        }
        for (i = 0; i < object_live_counts[2]; i++)
            if (object_records[2][i].f_18 == 0 && g_52ec[i].f_1c.a == 14 && g_52ec[i].f_1c.b == main_ship
                && g_52ec[i].f_12 == 10)
                c6++;
        if (f > 0) {
            chance = (int16_t)((team_relations[4][ship_classes[smarts[main_ship].cls].team] / 120 + (c6 * 2 - c8) * 2
                      - smarts[main_ship].system_pct[0] / 15 + g_9334 / 2 - last_smart + 5) * f) / 2;
            if (c6 != 0 && rand() % 300 < chance) {
                if (g_1d0e != 0 && g_1d0e < now_ms) {
                    fn_13_adbe(main_ship, 4, 0x6a);
                    g_1d0e = 0;
                    return;
                }
                if (g_1d0e == 0) {
                    show_ship_message(main_ship, 7, 0, 0x6c);
                    g_1d0e = now_ms + 7000;
                    return;
                }
            }
        }
    }
    if (detail_level / 2 + 4 > last_smart && g_964a > 6 && g_9648 > 4 && detail_level > 0) {
        f = 1;
        for (i = c8 = 0; i <= last_smart; i++)
            if (ship_classes[smarts[i].cls].team == 7)
                f = 0;
        chance = g_964a / 2 + team_relations[7][ship_classes[smarts[main_ship].cls].team] / -140 + g_9334 / 2;
        if (f && rand() % 300 < chance)
            fn_13_adbe(main_ship, 0x16, 0x6d);
    }
}

/* 4:8346 */
int16_t fn_04_8346(int16_t n, int16_t x, int16_t y, int16_t v)
{
    if (v == 3 && smarts[n].f_038 == 1 && smarts[n].goal.a == x && smarts[n].goal.b == y)
        v = smarts[n].f_146;
    if (n != main_ship || flow_interactive == 0)
        fn_13_9a18(n, x, y);
    smarts[n].f_146 = v;
    return 1;
}

/* 4:83ae */
void fn_04_83ae(void)
{
    int16_t i;
    int16_t j;
    int16_t a;
    int16_t b;
    int16_t d;

    for (i = 0; i <= last_smart; i++) {
        if (smarts[i].flag && smarts[i].cloaked) {
            for (j = 0; j <= last_smart; j++) {
                if (j != i && smarts[j].flag && smarts[j].goal.a == 14 && smarts[j].goal.b == i) {
                    d = map_distance(&a, &b, object_records[14][i].pos, smarts[i].last_seen_pos);
                    if (d > 350) {
                        smarts[i].last_seen_pos.x = rand() % 4000 + object_records[14][i].pos.x - 2000;
                        smarts[i].last_seen_pos.y = rand() % 4000 + object_records[14][i].pos.y - 2000;
                        if (smarts[i].last_seen_pos.x < 0)
                            smarts[i].last_seen_pos.x += (LO16(map_size)) * 8;
                        else if (smarts[i].last_seen_pos.x > (int16_t)((LO16(map_size)) * 8))
                            smarts[i].last_seen_pos.x -= (LO16(map_size)) * 8;
                        if (smarts[i].last_seen_pos.y < 0)
                            smarts[i].last_seen_pos.y += (HI16(map_size)) * 8;
                        else if (smarts[i].last_seen_pos.y > (int16_t)((HI16(map_size)) * 8))
                            smarts[i].last_seen_pos.y -= (HI16(map_size)) * 8;
                    }
                }
            }
        }
    }
}

/* 4:84de */
void fn_04_84de(void)
{
    int16_t i;
    int16_t count;
    int16_t r;

    g_967e = min((int16_t)(g_9334 * 7 + 45), 100);
    if (frame_count < 500)
        g_967e -= (700 - frame_count) / 8;
    else
        g_967e = min(g_967e + frame_count / 100, 100);
    if (g_967e < 3)
        g_967e = 3;
    if (smarts[main_ship].resources + smarts[main_ship].credit < 100)
        g_967e -= 20;
    if (smarts[main_ship].resources + smarts[main_ship].credit > 250)
        g_967e += 20;
    if (smarts[main_ship].resources + smarts[main_ship].credit > 1000)
        g_967e += 30;
    count = 0;
    for (i = 0; i < 8; i++)
        if (object_records[0][i].f_18 == 0)
            count++;
    r = (int16_t)(count * 10) / (int16_t)(last_smart + 1);
    if (r < 15)
        g_967e -= 10;
    if (r < 10)
        g_967e -= 10;
    if (r < 5)
        g_967e -= 10;
    if (g_9000 == 0)
        g_967e = -10;
}

/* 4:8c80 */
int16_t fn_04_8c80(void)
{
    int16_t i;
    int16_t best;
    int16_t max;
    int16_t a;
    int16_t score;

    best = -1;
    max = -1;
    for (i = 0; i <= last_smart; i++) {
        if (smarts[i].flag && object_records[14][i].f_18 == 0) {
            if (smarts[i].f_0da < 0)
                a = -smarts[i].f_0da;
            else
                a = smarts[i].f_0da;
            score = a * g_9ea2 + smarts[i].f_148;
            if (score > max) {
                max = score;
                best = i;
            }
            if (score == max && g_8e48[best] > g_8e48[i]) {
                max = score;
                best = i;
            }
        }
    }
    return best;
}

/* 4:8d3a */
int16_t fn_04_8d3a(void)
{
    uint32_t best;
    int16_t i;
    int16_t found = -1;

    best = 1000000;
    for (i = 0; i <= last_smart; i++) {
        if (smarts[i].flag && object_records[14][i].f_18 == 0 && object_records[14][i].f_51 == 2
            && g_9e60[i] < best) {
            found = i;
            best = g_9e60[i];
        }
    }
    return found;
}
/* 4:5d9c */
int16_t strength_ratio(int16_t a, int16_t b)
{
    int32_t a26;
    int32_t ad8;
    int32_t b26;
    int32_t bd8;
    int32_t x;
    int32_t y;

    if (a >= 0 && a <= last_smart && b >= 0 && b <= last_smart) {
        ad8 = smarts[a].strength;
        bd8 = smarts[b].strength;
        a26 = smarts[a].system_pct[0];
        b26 = smarts[b].system_pct[0];
        x = (int32_t)smarts[a].system_pct[0] * ad8 / (a26 / 2 + 50);
        y = (int32_t)smarts[b].system_pct[0] * bd8 / (b26 / 2 + 50);
        if (y == 0)
            y = 10;
        return x * 100 / y;
    }
    return 100;
}

/* Racer n reacts to being hit by m (damage dmg, kind) [inferred]. */
/* 4:5e8e */
void fn_04_5e8e(int16_t n, int16_t m, int16_t dmg, int16_t kind)
{
    int16_t r;
    int16_t i;
    int16_t cn;
    int16_t cm;
    int16_t k;
    int16_t d;
    int16_t c;
    int16_t ok;

    if (dmg == 90)
        dmg = 50;
    change_relations(n, m, -(dmg / 4 + 4), -8 - dmg, 0, -1);
    if (kind == 1 && m == main_ship
        && !(smarts[main_ship].f_038 == 1 && smarts[main_ship].goal.a == 14 && smarts[main_ship].goal.b == n)
        && smarts[n].f_0c2[m] == 0
        && (dmg < 33 || smarts[n].f_044[1] == 0 || frame_count / 10 - smarts[n].f_044[1] > 80))
        return;
    if (in_demons_gate || g_9320 == 7)
        return;
    if (kind == 1 && VIEWP(char (*)[9], smarts[n].f_0f6, 1)[m][0] < 9)
        change_relations(n, m, -8, -10 - dmg, 0, 1);
    if (smarts[n].f_038 == 4) {
        if (team_relations[7][ship_classes[smarts[n].cls].team] > -100
            && team_relations[7][ship_classes[smarts[m].cls].team] < 100) {
            if (dmg > 10 && rand() % 4 <= 1 && smarts[n].system_pct[0] < 40)
                report_crime(m, 3);
            else
                for (i = 0; i < last_smart; i++)
                    if (ship_classes[smarts[i].cls].team == 7) {
                        show_ship_message(m, 14, i, 0x5c);
                        break;
                    }
        }
        change_relations(n, m, -13, -dmg, 0, kind);
        return;
    }
    c = 0;
    cn = ship_classes[smarts[n].cls].team;
    cm = ship_classes[smarts[m].cls].team;
    if (smarts[n].system_pct[0] < 41 && kind != 1)
        return;
    if (kind == 2 && (cm == cn || smarts[n].f_052 == 9 || attitude_to(n, m) > 100))
        return;
    if (m == n)
        return;
    if (smarts[n].f_052 >= 2 && smarts[n].f_052 <= 4 && smarts[n].f_058 == n
        && smarts[n].f_054 == 14 && smarts[n].f_056 == m)
        return;
    if (kind == 2 && attitude_to(n, m) > 130)
        return;
    if (cn == 5 || cm == cn)
        c++;
    if (cn == 4)
        c++;
    if (smarts[n].f_0c2[m] >= 20) {
        smarts[n].f_0c2[m] = 0;
        return;
    }
    if (smarts[n].goal.a == 14 && smarts[n].goal.b == m && smarts[n].f_038 == 1 && cn != 7)
        return;
    if (ship_classes[smarts[n].cls].fuel_max / 10 > smarts[n].fuel && m == main_ship) {
        show_ship_message(m, 14, n, 0xbe);
        if (smarts[n].f_0c2[m] == 4) {
            dmg *= 2;
            if (team_relations[7][ship_classes[smarts[n].cls].team] > -100
                && team_relations[7][ship_classes[smarts[m].cls].team] < 100)
                report_crime(m, 3);
        } else
            play_sound(0x3d);
        smarts[n].f_0c2[m] = 4;
        return;
    }
    if (kind != 1 || VIEWP(char (*)[9], smarts[n].f_0f6, 1)[m][0] > 8)
        change_relations(n, m, -(dmg / 2 + 7), -10 - dmg, 1, kind);
    if (n == main_ship && (play_mode == 0 || flow_interactive))
        return;
    d = strength_ratio(n, m);
    if ((&smarts[0] + n)->enemy_attitude > 1 && (d < 15 || d > 700) && cn != 7)
        return;
    if (d < 30 || d > 300)
        c++;
    if (smarts[n].f_0c2[m] == 0 && m == main_ship)
        play_sound_at(0x3d, 0, 0, 0);
    smarts[n].f_0c2[m]++;
    if (m == main_ship && kind == 1)
        g_9432 += dmg / 2;
    r = attitude_to(n, m);
    k = 0;
    if ((int16_t)(smarts[n].system_pct[0] - dmg / (ship_classes[smarts[n].cls].engine_armor)) < 65)
        k = 1;
    if ((int16_t)(smarts[n].system_pct[0] - dmg / (ship_classes[smarts[n].cls].engine_armor)) < 45)
        k++;
    if (dmg > 24)
        k++;
    if (dmg > 36)
        k++;
    if (dmg == 90) {
        if (smarts[n].enemy_attitude == 3)
            k += 3;
        else
            k++;
    }
    if (r < -100)
        k++;
    if (r < -210)
        k++;
    if (cn == 7 && ship_classes[smarts[m].cls].team != 7) {
        if (smarts[n].enemy_attitude > 1) {
            if (smarts[n].f_0c2[m] < 2) {
                ok = 1;
                for (i = 0; i <= last_smart; i++)
                    if (smarts[i].enemy_attitude == 1 && ship_classes[smarts[i].cls].team == 7
                        && object_records[14][i].f_18 == 0 && smarts[i].flag != 0)
                        ok = 0;
                if (ok)
                    show_ship_message(m, 14, n, 0x3b);
                smarts[n].f_052 = 0x15;
                smarts[n].f_054 = 14;
                smarts[n].f_056 = m;
                smarts[n].f_0ed = 1;
                smarts[n].f_094 = now_ms;
                g_964a++;
                g_9648 += 3;
            } else {
                if (fn_13_adbe(m, 0x15, 0x3c))
                    g_a163 = 5;
                else
                    show_ship_message(m, 14, n, 0x43);
                if (m == main_ship && g_a14d[5] - 1 < g_a157[5])
                    g_a14d[5]++;
                g_964a += 3;
                g_9648 += 3;
                smarts[n].f_052 = 0x14;
                for (i = 0; i <= last_smart; i++)
                    smarts[n].f_0c2[i] = 0;
            }
        } else if (smarts[n].f_054 != 14 || (smarts[n].f_056 != m && smarts[n].enemy_attitude == 1)) {
            if (smarts[n].f_0c2[m] > 2) {
                smarts[n].f_052 = 0x3e;
                smarts[n].f_0ed = 2;
                smarts[n].f_098 = now_ms + 20000;
                smarts[n].f_054 = 14;
                smarts[n].f_056 = m;
            } else
                show_ship_message(m, 14, n, 0x41);
        }
    } else if (r > 0) {
        if ((int16_t)(c - smarts[n].friend_attitude + 4) >= smarts[n].f_0c2[m]) {
            if (dmg != 90) {
                if (smarts[n].f_0c2[m] > 1)
                    show_ship_message(m, 14, n, 0x2a);
                else
                    show_ship_message(m, 14, n, 0x29);
                if ((int16_t)(c - smarts[n].f_0c2[m] - smarts[n].friend_attitude) == -5 && m == main_ship) {
                    show_ship_message(m, 14, n, 0x2b);
                    play_sound_at(0x3e, 0, 0, 0);
                }
            }
        } else {
            if (ship_classes[smarts[n].cls].team == 2)
                for (i = 0; i <= last_smart; i++)
                    if (ship_classes[smarts[i].cls].team == 0 && i != main_ship && smarts[i].flag
                        && object_records[14][i].f_18 == 0 && smarts[i].system_pct[0] > 40 && i != m)
                        n = i;
            set_target(n, 14, m);
            fn_13_915c(n);
        }
    } else {
        if ((int16_t)(smarts[n].enemy_attitude + c + 1) >= smarts[n].f_0c2[m]) {
            if (dmg != 90) {
                if (smarts[n].f_0c2[m] > 1)
                    show_ship_message(m, 14, n, 0x2e);
                else
                    show_ship_message(m, 14, n, 0x2d);
                if ((int16_t)(smarts[n].enemy_attitude - smarts[n].f_0c2[m] + c) == -2 && m == main_ship) {
                    show_ship_message(m, 14, n, 0x2f);
                    play_sound_at(0x3e, 0, 0, 0);
                }
            }
        } else {
            if (ship_classes[smarts[n].cls].team == 2)
                for (i = 0; i <= last_smart; i++)
                    if (ship_classes[smarts[i].cls].team == 0 && i != main_ship && smarts[i].flag
                        && object_records[14][i].f_18 == 0 && smarts[i].system_pct[0] > 40 && i != m)
                        n = i;
            set_target(n, 14, m);
            fn_13_915c(n);
        }
    }
    smarts[n].f_0c2[m] += k;
}

/* 4:7d36 */
void fn_04_7d36(int16_t a, int16_t b, int16_t c)
{
    int16_t k;
    int16_t i;

    if ((smarts[a].goal.a == 14 && smarts[a].goal.b == b)
        || (smarts[b].goal.a == 14 && smarts[b].goal.b == a)) {
        k = 1;
        if (c > 30)
            k = 2;
        smarts[a].f_13e[b] = (int16_t)(smarts[a].f_13e[b] + k) > 6 ? 6 : smarts[a].f_13e[b] + k;
        smarts[b].f_13e[a] = (int16_t)(smarts[b].f_13e[a] - k) < -6 ? -6 : smarts[b].f_13e[a] - k;
        if (a == main_ship) {
            g_9680++;
            g_8e00 += c;
        } else if (b == main_ship) {
            g_9682++;
            g_8e04 += c;
        }
    }
    if (c > 0 && a == main_ship) {
        for (i = 3; i >= 0; i--)
            smarts[b].f_044[i + 1] = smarts[b].f_044[i];
        smarts[b].f_044[0] = frame_count / 10;
    }
}

/* Updates g_9684 with the player's race standing [inferred]. */
/* 4:8b82 */
void race_position(void)
{
    int16_t i;
    int16_t score;
    int16_t mine;
    int16_t a;

    if (object_records[14][main_ship].f_51 == 0) {
        if (smarts[main_ship].f_0da < 0)
            a = -smarts[main_ship].f_0da;
        else
            a = smarts[main_ship].f_0da;
        mine = a * g_9ea2 + smarts[main_ship].f_148;
        g_9684 = 1;
        for (i = 0; i <= last_smart; i++) {
            if (smarts[i].flag && object_records[14][i].f_18 == 0 && i != main_ship) {
                if (smarts[i].f_0da < 0)
                    a = -smarts[i].f_0da;
                else
                    a = smarts[i].f_0da;
                score = a * g_9ea2 + smarts[i].f_148;
                if (score > mine)
                    g_9684++;
                if (mine == score && g_8e48[i] < g_8e48[main_ship])
                    g_9684++;
            }
        }
    }
}

/* Checks whether object n may act now (facing test, timers) and then calls fn_04_584c [inferred]. */
/* 4:5654 */
int16_t fn_04_5654(int16_t n)
{
    int16_t r = 0;
    int16_t dir;
    int16_t c;
    int16_t m;
    POINT p2;
    POINT p1;

    if (smarts[n].weapon_sel == 0)
        return 0;
    if (smarts[n].goal.a == 14 && weapon_types[smarts[n].weapon_sel].f_4a && smarts[smarts[n].goal.b].f_0e2)
        fn_04_6e70(n);
    if (smarts[n].f_05f != 3) {
        if (object_records[smarts[n].goal.a][smarts[n].goal.b].on_screen)
            p1 = object_records[smarts[n].goal.a][smarts[n].goal.b].screen_pos;
        else
            p1 = world_to_screen(object_records[smarts[n].goal.a][smarts[n].goal.b].pos);
        if (object_records[14][n].on_screen)
            p2 = object_records[14][n].screen_pos;
        else
            p2 = world_to_screen(object_records[14][n].pos);
        dir = vector_heading(p1.x - p2.x, p1.y - p2.y);
        c = object_records[14][n].heading;
        m = (int16_t)(c + 8) % 16;
        if (c == dir)
            r = 1;
        else if (m == dir)
            r = 2;
        if (smarts[n].f_05f != r)
            return 0;
    }
    if (smarts[n].cloaked || smarts[n].f_010 > 0) {
        if (g_8e28 + 3000 > now_ms) {
            if (object_records[14][n].dissolve_state == -2 && toggle_cloak(n) && n == main_ship)
                fn_03_332e(0x409, 0x416);
            if (smarts[n].f_010 == 7 && toggle_shield(n) && n == main_ship)
                fn_03_332e(0x408, 0x416);
            return 0;
        }
    }
    fn_04_584c(smarts[n].weapon_sel, n, 0x19);
    return 1;
}

/* Picks a new goal (f06/f08) for racer n [inferred]. */
/* 4:4d00 */
void fn_04_4d00(int16_t n)
{
    int16_t d;
    int16_t i;
    int16_t j;
    int16_t a;
    int16_t b;
    int16_t best;
    int16_t sel;
    int16_t count;

    if (smarts[n].f_006 == 12 && smarts[n].f_036 == 2)
        return;
    if (in_demons_gate)
        return;
    if (object_live_counts[2]) {
        if (ship_classes[smarts[n].cls].team != 7 && detail_level >= 2) {
            if (smarts[n].f_052 == 0 || smarts[n].f_052 == 7) {
                best = 20000;
                sel = -1;
                count = 0;
                for (i = 0; i < object_live_counts[2]; i++) {
                    if (object_records[2][i].f_18 == 0 && g_52ec[i].f_1c.a == 14 && g_52ec[i].f_1c.b == n
                        && g_52ec[i].f_12 == 15) {
                        count++;
                        d = map_distance(&a, &b, object_records[14][n].pos, object_records[2][i].pos);
                        if (d < best)
                            sel = i;
                    }
                }
                if (count > 1 || best < 180) {
                    smarts[n].f_006 = 2;
                    smarts[n].f_008 = sel;
                    smarts[n].f_036 = 1;
                    fn_04_8346(n, smarts[n].f_03a = 2, sel, 6);
                }
            }
        }
    }
    if (ship_classes[smarts[n].cls].fuel_max / 10 > smarts[n].fuel) {
        if (smarts[n].fuel != 0 && rand() % smarts[n].fuel > 150)
            return;
        best = 20000;
        sel = -1;
        for (j = 0; j < object_live_counts[4]; j++) {
            if (object_records[4][j].f_18 == 0) {
                d = map_distance(&a, &b, object_records[14][n].pos, object_records[4][j].pos);
                if (d < best) {
                    best = d;
                    sel = j;
                }
            }
        }
        if (sel >= 0) {
            smarts[n].f_006 = 4;
            smarts[n].f_008 = sel;
            smarts[n].f_036 = 2;
            smarts[n].f_094 = now_ms + 4000;
            smarts[n].f_03a = 2;
            smarts[n].f_052 = 0;
            return;
        }
        if (smarts[n].resources + smarts[n].credit >= 200) {
            if (call_ambulance(n)) {
                smarts[n].f_006 = 7;
                smarts[n].f_008 = 0;
                smarts[n].f_036 = 3;
                smarts[n].f_03a = 2;
            }
        } else if (g_9320 != 7) {
            show_ship_message(main_ship, 14, n, 0xb7);
            smarts[n].f_006 = 12;
            smarts[n].f_008 = 0;
            smarts[n].f_03a = smarts[n].f_036 = 2;
        }
    }
    if (object_records[14][n].tether_type == 14 && smarts[n].f_036 != 4
        && !(smarts[n].f_006 == 14 && object_records[14][n].tether_idx == smarts[n].f_008)) {
        smarts[n].f_006 = 14;
        smarts[n].f_008 = object_records[14][n].tether_idx;
        smarts[n].f_03a = 2;
        smarts[n].f_036 = 1;
        smarts[n].f_052 = 0;
    }
}

/* Racers that reach the goal object of n react: messages and new goals [inferred]. */
/* 4:6700 */
void fn_04_6700(int16_t n)
{
    int16_t i;
    int16_t k;
    int16_t a;
    int16_t b;
    int16_t type;
    int16_t idx;
    int16_t done;
    char buf[40];

    type = smarts[n].f_006;
    idx = smarts[n].f_008;
    if (object_records[type][idx].f_18 != 0)
        return;
    done = 0;
    for (i = 0; i <= last_smart; i++) {
        if (object_records[14][i].f_18 == 0 && smarts[i].flag && smarts[i].f_052 != 14
            && smarts[i].goal.a == type && g_9320 != 6 && i != n && smarts[i].goal.b == idx
            && object_records[type][idx].f_53 != 0
            && !(smarts[i].f_148 == type && smarts[i].f_149 == idx)) {
            if (ship_classes[smarts[i].cls].team == 7)
                show_ship_message(i, 14, n, 0xbf);
            else
                show_ship_message(i, 14, n, 0x66);
            smarts[i].f_148 = type;
            smarts[i].f_149 = idx;
        }
        k = ship_classes[smarts[i].cls].team;
        if (smarts[i].f_052 != 14 && !done
            && (k == 2 || k == 5) && object_records[14][i].f_18 == 0 && smarts[i].flag && i != n
            && !(i == main_ship && flow_interactive)
            && !(smarts[i].f_052 == 2 && k != 2)
            && (attitude_to(i, n) < 160 || smarts[i].f_0c2[n] > 0)) {
            if (ship_classes[smarts[n].cls].team != k
                && !(smarts[i].goal.a == type && smarts[i].goal.b == idx)
                && !(k == 2 && ship_classes[smarts[n].cls].team == 0)) {
                smarts[i].f_006 = smarts[i].goal.a = type;
                smarts[i].f_008 = smarts[i].goal.b = idx;
                if (map_distance(&a, &b, object_records[14][n].pos, object_records[14][i].pos) < 1900) {
                    smarts[i].f_038 = 2;
                    smarts[i].f_036 = 2;
                    show_ship_message(n, 14, i, 0x17);
                } else
                    smarts[i].f_036 = smarts[i].f_038 = 3;
                smarts[i].f_03a = smarts[i].f_03c = 2;
                smarts[i].f_054 = smarts[i].f_052 = 14;
                smarts[i].f_056 = n;
                smarts[i].f_094 = now_ms + 500;
                if (i == main_ship) {
                    LoadString(lang_module, 0x585, buf, 40);
                    lstrcpy(g_8630, buf);
                    object_name(0, smarts[i].f_006, smarts[i].f_008, buf, 0);
                    lstrcat(g_8630, buf);
                    LoadString(lang_module, 0x586, buf, 40);
                    lstrcat(g_8630, buf);
                    object_name(0, 14, n, buf, 0);
                    lstrcat(g_8630, buf);
                    lstrcat(g_8630, ".");
                    g_058c = 1;
                    g_05c0 = now_ms + 1200;
                }
                done = 1;
            }
            if (smarts[i].goal.a == type && smarts[i].goal.b == idx)
                done = 1;
        }
    }
}

/* Racer n chooses whom to attack (f06/f08), with messages to the player [inferred]. */
/* 4:7636 */
void fn_04_7636(int16_t n, int16_t type, int16_t idx, int16_t quiet)
{
    int16_t k;
    int16_t i;
    int16_t v;
    int16_t sel;
    int16_t best;
    int16_t found;

    found = 0;
    g_2384 = now_ms + 5000;
    k = ship_classes[smarts[n].cls].team;
    if (type == 14 && ship_classes[smarts[idx].cls].team == 7) {
        smarts[n].f_006 = type;
        smarts[n].f_008 = idx;
        return;
    }
    if (smarts[n].goal.a == 14 && VIEWP(char (*)[9], smarts[n].f_0f6, 1)[smarts[n].goal.b][0] > 3) {
        type = 14;
        idx = smarts[n].goal.b;
    }
    best = 7;
    sel = -1;
    for (i = 0; i <= last_smart; i++) {
        if (i != n) {
            v = VIEWP(char (*)[9], smarts[n].f_0f6, 1)[i][0];
            if (type == 14 && i == idx) {
                v += 5;
                if (v > 12)
                    v += 100;
            }
            if (v > best) {
                best = v;
                sel = i;
            }
        }
    }
    if (sel != -1) {
        type = 14;
        idx = sel;
    }
    if (type == 14) {
        smarts[n].f_006 = type;
        smarts[n].f_008 = idx;
        if (idx == main_ship)
            g_6b40[ship_classes[smarts[n].cls].team]++;
        if (k == 7) {
            if (smarts[n].enemy_attitude > 0) {
                g_9346 = smarts[idx].pilot;
                if (idx == main_ship) {
                    g_a14d[0]++;
                    g_a147 = frame_count;
                    g_a14b = wave_number;
                }
            } else {
                for (i = 0; i <= 9; i++)
                    g_a157[i] = g_a14d[i];
            }
        }
        if (smarts[n].f_0ee[idx] <= 5 && smarts[n].f_038 != 4)
            type = 0;
        else if (ship_classes[smarts[n].cls].team == 3 && smarts[n].f_0cd == idx)
            type = 0;
        else if (g_9320 == 7)
            type = 0;
        else {
            for (i = 0; i < 3; i++) {
                if (g_4eec[k][i] == -1) {
                    g_4eec[k][i] = smarts[idx].pilot;
                    (&g_4fd0[k][0])[i] = wave_number;
                    if (smarts[n].pilot != -1)
                        (&g_6b10[k][0])[i] = pilots[smarts[n].pilot].ship;
                    else
                        (&g_6b10[k][0])[i] = g_4ed8[(int)smarts[n].enemy_attitude];
                    found = 1;
                    break;
                }
            }
            if (!found) {
                g_4eec[k][0] = smarts[idx].pilot;
                (&g_4fd0[k][0])[i] = wave_number;
                if (smarts[n].pilot != -1)
                    (&g_6b10[k][0])[i] = pilots[smarts[n].pilot].ship;
                else
                    (&g_6b10[k][0])[i] = g_4ed8[(int)smarts[n].enemy_attitude];
            }
        }
        if (n == main_ship)
            return;
        if (idx == n)
            show_ship_message(main_ship, 14, n, 0x89);
        else if (idx == main_ship) {
            if (ship_classes[smarts[n].cls].team == ship_classes[smarts[main_ship].cls].team && !quiet)
                show_ship_message(main_ship, 14, n, 0x63);
            else if (!quiet)
                show_ship_message(main_ship, 14, n, 0x5f);
        } else if (ship_classes[smarts[n].cls].team == ship_classes[smarts[main_ship].cls].team) {
            smarts[n].f_006 = 14;
            smarts[n].f_008 = idx;
            if (!quiet)
                show_ship_message(main_ship, 14, n, 0x60);
        } else {
            smarts[n].f_006 = 14;
            smarts[n].f_008 = idx;
            if (!quiet)
                show_ship_message(main_ship, 14, n, 0x61);
        }
    } else {
        if (n == main_ship)
            return;
        smarts[n].f_006 = type;
        smarts[n].f_008 = idx;
        show_ship_message(main_ship, 14, n, 0x62);
    }
}

/* Racer n may shout a taunt/warning message (0x406-0x415) [inferred]. */
/* 4:79ae */
void fn_04_79ae(int16_t n)
{
    int16_t i;
    int16_t sel;
    int16_t a;
    int16_t b;
    int16_t msg;
    int16_t msg2;
    int16_t flag;

    if (smarts[n].has_cloak == 0 && smarts[n].has_shield == 0)
        return;
    msg = 0;
    if (smarts[n].has_shield && (smarts[n].f_0ac == 0 || smarts[n].f_0ac == 0))  /* sic: same test twice */
        return;
    if (smarts[n].has_cloak && smarts[n].fuel < 100)
        return;
    if (smarts[n].f_010 != 0 || smarts[n].cloaked != 0)
        flag = 0;
    else
        flag = 1;
    sel = -1;
    for (i = 0; i <= last_smart; i++) {
        if (object_records[14][i].f_18 == 0 && i != n && smarts[i].goal.a == 14 && smarts[i].goal.b == n
            && smarts[i].f_038 == 1
            && map_distance(&a, &b, object_records[14][i].pos, object_records[14][n].pos) < 500)
            sel = i;
    }
    if (!flag && smarts[n].f_038 == 2
        && map_distance(&a, &b, object_records[14][n].pos,
                      object_records[smarts[n].goal.a][smarts[n].goal.b].pos) < 150) {
        if (smarts[n].has_shield) {
            if (toggle_shield(n))
                msg = 0x408;
        } else {
            if (toggle_cloak(n))
                msg = 0x409;
        }
        msg2 = 0x410;
    }
    if (flag && sel == -1 && ship_classes[smarts[n].cls].team != 3)
        return;
    if (!flag && sel == -1 && rand() % 3 == 0 && ship_classes[smarts[n].cls].team != 3) {
        if (smarts[n].has_shield) {
            if (toggle_shield(n))
                msg = 0x408;
        } else {
            if (toggle_cloak(n))
                msg = 0x409;
        }
        msg2 = 0x411;
    } else if (flag && sel != -1 && (rand() % 5 == 0 || smarts[n].f_13e[sel] < -1)
               && smarts[n].f_13e[sel] < 2) {
        if (smarts[n].has_shield) {
            if (toggle_shield(n))
                msg = 0x406;
        } else {
            if (toggle_cloak(n))
                msg = 0x407;
        }
        msg2 = 0x412;
    } else if (flag && ship_classes[smarts[n].cls].team == 3 && sel == -1 && smarts[n].f_038 == 1
               && smarts[n].goal.a == 14 && rand() % 4 <= 2 && ((char *)&smarts[n])[0x13e + sel] < 2) {
        if (smarts[n].has_shield) {
            if (toggle_shield(n))
                msg = 0x406;
        } else {
            if (toggle_cloak(n))
                msg = 0x407;
        }
        msg2 = 0x413;
    } else if (!flag && sel == -1 && smarts[n].f_038 != 1) {
        if (smarts[n].has_shield) {
            if (toggle_shield(n))
                msg = 0x408;
        } else {
            if (toggle_cloak(n))
                msg = 0x409;
        }
        msg2 = 0x414;
    } else if (!flag && ((char *)&smarts[n])[0x13e + sel] > 2) {
        if (smarts[n].has_shield) {
            if (toggle_shield(n))
                msg = 0x408;
        } else {
            if (toggle_cloak(n))
                msg = 0x409;
        }
        msg2 = 0x415;
    }
    if (n == main_ship && msg)
        fn_03_332e(msg, msg2);
}

/* Scores object (type, idx) as a goal for the player's racer; sets
 * g_9686 / g_9688 / g_968a as hints for the chosen approach [inferred].
 * flag is unused. */
/* 4:8626 */
int16_t fn_04_8626(int16_t type, int16_t idx, int16_t flag)
{
    int16_t v;
    int16_t k;
    int16_t dx;
    int16_t dy;
    int16_t dist;
    int16_t heading;
    int16_t ang;
    int16_t rel;
    int16_t c16;
    int16_t c18;
    int16_t c1a;
    int16_t i;
    int32_t speed;
    int32_t cosv;
    int32_t appr;
    int32_t vx;
    int32_t vy;
    int32_t closing;
    int16_t near_;
    (void)flag;

    k = 10;
    g_968a = v = 0;
    near_ = g_9686 = g_8e28 + 2000 > now_ms;
    if (smarts[main_ship].f_038 == 1 && g_8e28 + 3000 > now_ms
        && smarts[main_ship].goal.a == type && smarts[main_ship].goal.b == idx)
        near_ = g_9686 = 1;
    v = g_9688 = 0;
    if (type == 14 || object_records[type][idx].f_53 != 0)
        v = 30;
    else if (type == 9 || (type == 8 && g_3d50[idx].f_1c == 2)
             || (type == 2 && g_52ec[idx].f_12 == 15))
        v = 20;
    else if (type == 5)
        v = -200;
    if (v != 0 && near_ != 0)
        v += 25;
    dist = map_distance(&dx, &dy, object_records[type][idx].pos, object_records[14][main_ship].pos);
    heading = object_records[14][main_ship].heading;
    ang = vector_heading(-dx, -dy);
    rel = (int16_t)((heading - ang) * 360) / 16;
    cosv = cos_deg(rel);
    vx = object_records[14][main_ship].vx;
    vy = object_records[14][main_ship].vy;
    speed = approx_hypot(vx, vy);
    closing = -((dx * vx + dy * vy) / dist);
    appr = closing * 128 / speed;
    c16 = c18 = c1a = 0;
    if (type == 14) {
        for (i = 0; i < 5; i++) {
            if (smarts[idx].f_044[i] != 0) {
                c1a++;
                if (frame_count / 10 - smarts[idx].f_044[i] < 36)
                    c16++;
                if (frame_count / 10 - smarts[idx].f_044[i] < 300)
                    c18++;
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (g_938a[i] == type && (g_9392[i] == idx || type == 3) && g_937a[i] != 0) {
                c1a++;
                if (frame_count / 10 - g_937a[i] < 36)
                    c16++;
                if (frame_count / 10 - g_937a[i] < 300)
                    c18++;
            }
        }
    }
    if (near_) {
        v += (int16_t)(((c18 - 3) * 2 + c1a) * 4) + cosv / 2 + appr / 8 + (int16_t)(c16 * 11);
        if (c1a == 0)
            v -= 30;
        if (c1a == 1)
            v -= 15;
        if (c18 == 0)
            v -= 15;
    } else {
        v += (int16_t)(appr / 3 + cosv / 5) + c18 * 2 + c16 * 3 + c1a;
        if (type == 12 && appr > 75 && cosv > 75)
            v += (int16_t)(appr / 3 + cosv / 5) + 10;
        if (appr > 105 || cosv > 105 || (appr > 80 && cosv > 80)
            || (appr > 55 && cosv > 55 && object_records[type][idx].f_53 == 1)) {
            if (dist < 360) {
                g_9688 = 1;
                if (object_records[type][idx].f_53 == 1)
                    v += (int16_t)(appr / 3 + cosv / 5);
            }
        }
    }
    if (appr < -60 && cosv < -70 && closing < -30 && type == 14
        && smarts[idx].goal.a == 14 && smarts[idx].goal.b == main_ship
        && (smarts[idx].f_038 == 1
            || (smarts[idx].f_052 >= 2 && smarts[idx].f_052 <= 4
                && smarts[idx].f_054 == 14 && smarts[idx].f_056 == main_ship))) {
        g_968a = 1;
        near_ = 0;
        v += 25 - closing;
    }
    v += type == 12 ? dist / -7 + 55 : dist / -10 + 40;
    if (smarts[main_ship].f_006 == type && smarts[main_ship].f_008 == idx && v > 0)
        k = 12;
    if (smarts[main_ship].f_052 >= 2 && smarts[main_ship].f_052 <= 4
        && smarts[main_ship].f_054 == type && smarts[main_ship].f_056 == idx)
        v += 15;
    if (type == g_6e38[0].f_1a.b && idx == g_6e38[0].f_1a.a)
        v += 30;
    v = (int16_t)(k * v) / 10;
    return v;
}

/* Chooses the player's autopilot goal (f06/f08/f36) [inferred]; pt and j
 * are dead stores kept for the code shape. */
/* 4:59bc */
int16_t fn_04_59bc(void)
{
    int16_t v;
    int16_t i;
    int16_t best;
    int16_t flag;
    int16_t s9686 = 0;
    int16_t s968a = 0;
    int16_t s9688 = 0;
    int16_t type;
    int16_t idx;
    int16_t btype = 0;
    int16_t bidx = 0;

    flag = 1;
    if (smarts[main_ship].f_052 == 1) {
        for (i = 0; i <= last_smart; i++)
            if (smarts[i].goal.a == smarts[main_ship].f_054 && smarts[i].goal.b == smarts[main_ship].f_056)
                flag = 0;
    }
    fn_04_84de();
    if (smarts[main_ship].f_052 >= 2 && smarts[main_ship].f_052 <= 4) {
        flag = 0;
        if (smarts[main_ship].f_006 == smarts[main_ship].f_054
            && (smarts[main_ship].f_008 == smarts[main_ship].f_056
                || (smarts[main_ship].f_006 == 9 && rand() % 5 == 1))
            && smarts[main_ship].f_036 == 1) {
            smarts[main_ship].f_052++;
            if (smarts[main_ship].f_054 == 14
                && frame_count / 10 - smarts[smarts[main_ship].f_056].f_044[2] < 40)
                smarts[main_ship].f_052 = 4;
            if (smarts[main_ship].f_052 >= 4) {
                if (smarts[main_ship].f_058 != main_ship)
                    fn_13_7b40(smarts[main_ship].f_058);
                else {
                    type = smarts[main_ship].f_054;
                    idx = smarts[main_ship].f_056;
                    if (type == 14 && smarts[idx].f_052 == 2 && smarts[idx].f_056 == main_ship
                        && smarts[idx].f_058 == idx)
                        show_ship_message(main_ship, type, idx, 0x1f);
                }
                smarts[main_ship].f_052 = 0;
            }
        }
    }
    if (smarts[main_ship].f_052 != 0) {
        if ((smarts[main_ship].f_098 + 20000 < now_ms
             && frame_count / 10 - smarts[smarts[main_ship].f_056].f_044[0] > 25) || flag)
            smarts[main_ship].f_052 = -1;
    }
    if (smarts[main_ship].f_052 == -1)
        smarts[main_ship].f_052 = 0;
    best = -40;
    for (i = 0; i < g_9146; i++) {
        if (g_507c[i] == 14 && g_50e0[i] == main_ship)
            continue;
        v = fn_04_8626(g_507c[i], g_50e0[i], 1);
        if (v > best) {
            best = v;
            btype = g_507c[i];
            bidx = g_50e0[i];
            s9686 = g_9686;
            s968a = g_968a;
            s9688 = g_9688;
        }
    }
    for (i = 0; i < g_9318; i++) {
        v = fn_04_8626(12, i * 2 + 1, 1);
        if (v > best) {
            best = v;
            btype = 12;
            bidx = i * 2 + 1;
            s9686 = g_9686;
            s968a = g_968a;
            s9688 = g_9688;
        }
    }
    g_9686 = s9686;
    if (best > 0 || (s9686 == 0 && best > -40)) {
        smarts[main_ship].f_006 = btype;
        smarts[main_ship].f_008 = bidx;
        smarts[main_ship].f_03a = 2;
        if (g_9686 == 0 && btype == 14
            && ((smarts[bidx].f_044[1] != 0 && frame_count / 36 - smarts[bidx].f_044[1] < 10)
                || smarts[bidx].f_0c2[main_ship] > 2))
            g_9686 = 1;
        if (g_9686)
            smarts[main_ship].f_036 = 1;
        else if ((object_records[btype][bidx].f_53 || btype == 12) && s9688)
            smarts[main_ship].f_036 = 2;
        else if (s968a) {
            smarts[main_ship].f_036 = 4;
            smarts[main_ship].f_03a = 5;
        } else
            smarts[main_ship].f_036 = 3;
        return best;
    }
    smarts[main_ship].f_03a = 0;
    smarts[main_ship].f_006 = 8;
    smarts[main_ship].f_008 = 0;
    smarts[main_ship].f_036 = 3;
    smarts[main_ship].f_03a = 2;
    return 0;
}

/* Racer n looks for a rival j to gang up on (f52 = 1, f54 = 14, f56 = j)
 * [inferred]. */
/* 4:485c */
void fn_04_485c(int16_t n, int16_t unused)
{
    int16_t j;
    int16_t i;
    int16_t thr;
    int16_t d;
    int16_t a;
    int16_t b;
    int16_t c1;
    int16_t sel;
    int16_t c2;
    int16_t skip;
    int16_t score;
    (void)unused;

    sel = -1;
    if (ship_classes[smarts[n].cls].team == 7)
        return;
    if (ship_classes[smarts[n].cls].team == 6)
        return;
    for (j = 0; j <= last_smart; j++) {
        if (object_records[14][j].f_18 == 0 && j != n && smarts[j].flag) {
        for (i = skip = 0; i <= last_smart; i++) {
            if ((smarts[i].f_052 == 5 || smarts[i].f_052 == 1) && smarts[i].f_056 == j) {
                skip = 1;
                break;
            }
        }
        if (ship_classes[smarts[n].cls].team == 3 && ship_classes[smarts[j].cls].team != 3)
            skip = 1;
        if (smarts[n].f_0c2[j] > 0)
            skip = 1;
        if (smarts[n].f_0ee[j] > 0 && smarts[n].f_0ee[j] <= 5)
            skip = 1;
        if (smarts[j].goal.a == 14 && smarts[j].goal.b == n && smarts[j].f_038 == 1)
            skip = 1;
        for (i = 1; i <= 5; i++)
            if (VIEWP(char (*)[9], smarts[n].f_0f6, 1)[j][i - 1] > 5)
                skip = 1;
        if (!skip) {
            thr = 10;
            score = 0;
            if (smarts[j].system_pct[0] < 50)
                score = 1;
            if (smarts[j].f_038 == 4)
                score++;
            for (i = c2 = c1 = 0; i <= last_smart; i++) {
                if (object_records[14][i].f_18 == 0 && i != n && i != j && smarts[i].flag
                    && smarts[i].goal.a == 14 && smarts[i].goal.b == j && smarts[i].f_038 == 1) {
                    thr += attitude_to(n, i) / 45;
                    if (strength_ratio(j, i) < (int16_t)(++c1 * 40))
                        sel = j;
                }
                if (attitude_to(i, j) < -50 && i != j && smarts[i].flag)
                    c2++;
            }
            if (sel != -1)
                score++;
            if (c1 > 1)
                score++;
            if (c1 != 0)
                score++;
            if (smarts[n].enemy_attitude + smarts[n].friend_attitude < 3)
                score++;
            if (score > 1) {
                d = map_distance(&a, &b, object_records[14][n].pos, object_records[14][j].pos);
                if (d < 1000)
                    thr -= 10;
                if (ship_classes[smarts[j].cls].team == ship_classes[smarts[n].cls].team
                    || ship_classes[smarts[n].cls].team == 4)
                    thr -= 15;
                thr += smarts[n].friend_attitude * 4;
                if (attitude_to(n, j) >= (int16_t)(thr * 10)) {
                    for (i = 0; i < object_live_counts[2]; i++)
                        if (g_52ec[i].f_12 == 15 && g_52ec[i].f_1c.a == 14 && g_52ec[i].f_1c.b == j)
                            c1++;
                    if ((int16_t)(c2 + c1) > 0) {
                        if (c1 > 2)
                            sel = j;
                        if (smarts[j].system_pct[1] < (int16_t)(c1 * 9 + 14) || smarts[j].system_pct[2] < (int16_t)(c1 * 9 + 14))
                            sel = j;
                        if ((int16_t)(c2 * 4 + c1 * 10 + 21) > smarts[j].system_pct[0])
                            sel = j;
                        if (attitude_to(n, j) >= (int16_t)(((thr += 15) - c1 * 6) * 10) && c1) {
                            if (smarts[j].enemy_attitude > 0 && smarts[j].friend_attitude < 3) {
                                if (c1 > 1)
                                    sel = j;
                                if (smarts[j].system_pct[1] < 30 || smarts[j].system_pct[2] < 30)
                                    sel = j;
                                if ((smarts[j].system_pct[0] < 45 || attitude_to(n, j) > (int16_t)((thr + 12) * 10))
                                    && j == main_ship)
                                    sel = j;
                            }
                        } else if (c2 > 2 && smarts[j].system_pct[0] < 35
                                   && attitude_to(n, j) > (int16_t)((thr + 10) * 10))
                            sel = j;
                    }
                }
                if (sel >= 0 && fn_13_78b8(n, j) >= -1) {
                    smarts[n].f_0ed = 1;
                    smarts[n].f_052 = 1;
                    smarts[n].f_054 = 14;
                    smarts[n].f_056 = j;
                    smarts[n].f_058 = n;
                    smarts[n].f_098 = now_ms + 18000;
                    smarts[n].f_094 = now_ms + 300;
                    return;
                }
            }
        }
        }
    }
}
