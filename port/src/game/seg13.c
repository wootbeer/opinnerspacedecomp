/* INSPACE.EXE segment 13 (selector 1060), first source file (13:0000-68ff).
 * Functions from 13:6900 on were a separate source file (they call
 * 2688/2714/4eec far, and are called far): see seg13b.c. */
#include "game.h"

                                                                             

/* 0x23-byte records at DS:57a8 (REC_23 in seg07.c). */

                                                      
                                                      

/* Per-object update loop [inferred]: runs every object of the current
 * type (g_9324) once per tick. u4/uc/u1e/u20/u24 are never used, v6 and
 * w8 are stored but never read: they only reproduce the frame. The two
 * blocks with the lead-target test declare their locals in different
 * orders to get the original's slots [layout-only]. */
/* 13:0000 */
void fn_13_0000(void)
{
    int16_t d;
    int16_t tick;
    int16_t i;
    int16_t r;
    int16_t k;
    int16_t s;
    int16_t j;
    int16_t a;
    int16_t b;
    int16_t c;
    int16_t w;

    fn_13_675e();
    g_95f6++;
    if (g_95f6 > 8)
        g_95f6 = 0;
    g_134e++;
    if (g_134e > 100)
        g_134e = 0;
    object_counts[ship_type] = object_live_counts[ship_type] = last_smart + 1;
    if (g_1350 < now_ms) {
        tick = 1;
        g_1350 = now_ms + 9000;
    } else
        tick = 0;
    for (i = 0; i <= last_smart; i++) {
        a = object_records[ship_type][i].size;
        b = object_records[ship_type][i].frame_gap;
        c = smarts[i].f_010;
        d = smarts[i].shielded;
        if (object_records[ship_type][i].f_18)
            continue;
        if (i == main_ship && (g_913a == 2 || g_913c == 2))
            fn_13_3b88();
        else if (i != ambulance_ship || g_9e49 < 1 || g_9e49 > 6)
            move_object((char)i | (ship_type << 8), 1);
        else
            fn_13_3748(i);
        if (!smarts[i].flag || (i == ambulance_ship && !g_9e5b && g_9e49 == 2)) {
            if (!smarts[i].f_0e2)
                return;
            object_records[ship_type][i].f_26 = 1;
            if (smarts[i].f_016 < 1) {
                object_records[ship_type][i].heading = fn_13_100c(i, object_records[ship_type][i].heading);
                fn_13_6716(i);
                smarts[i].f_016 = 1;
            } else
                smarts[i].f_016--;
            if (!smarts[i].flag && smarts[i].f_084 < now_ms) {
                smarts[i].f_0e2 = 0;
                object_records[ship_type][i].f_26 = 0;
                explode_object(ship_type, i);
            }
        } else if (smarts[i].f_0e2) {
            object_records[ship_type][i].heading = fn_13_100c(i, object_records[ship_type][i].heading);
            fn_13_6716(i);
            if (smarts[i].f_084 < now_ms) {
                smarts[i].f_0e2 = 0;
                object_records[ship_type][i].f_26 = 0;
            } else if (g_9320 == 6) {
                if (!play_mode && i == main_ship)
                    fn_04_277a();
                else
                    fn_04_144c(i, 0);
            }
        } else {
            if (!play_mode && i == main_ship) {
                fn_04_0000(i);
                if (!(g_95f6 & 1))
                    fn_11_5ab6(i, 4);
            } else if (!(g_95f6 & 1))
                fn_11_5ab6(i, 3);
            if (!smarts[i].f_0e4 && smarts[i].f_002 && !object_records[ship_type][i].dissolve_state
                && (object_records[ship_type][i].on_screen || fn_13_59e8(14, i))) {
                g_1c72[i]++;
                if (g_1c72[i] > 1) {
                    g_1c72[i] = 0;
                    smarts[i].f_05c += smarts[i].f_05a;
                    if (smarts[i].f_0e6) {
                        if (smarts[i].f_05b < smarts[i].f_05c)
                            smarts[i].f_05c = 0;
                    } else if (smarts[i].f_05a == 1 && smarts[i].f_05b < smarts[i].f_05c) {
                        smarts[i].f_05c--;
                        smarts[i].f_05a = -1;
                    } else if (smarts[i].f_05c < 0) {
                        smarts[i].f_05c++;
                        smarts[i].f_05a = 1;
                    }
                    object_records[ship_type][i].src_y = smarts[i].f_05c * (b + a) + b;
                    fn_13_6716(i);
                }
            } else if (!smarts[i].f_0e4 && smarts[i].f_05c && object_records[ship_type][i].on_screen) {
                object_records[ship_type][i].src_y = b;
                smarts[i].f_05c = 0;
                smarts[i].f_05a = 1;
                fn_13_6716(i);
            } else if (smarts[i].has_shield && object_records[ship_type][i].on_screen && c > 0 && c < 7) {
                if (d)
                    smarts[i].f_010++;
                else
                    smarts[i].f_010--;
                fn_11_b09c(i, smarts[i].f_002);
                fn_13_6716(i);
            }
            if ((g_134e % (int16_t)(10 - max((int16_t)(detail_level * 2), 5)) == 0 && object_records[ship_type][i].on_screen)
                || g_134e % (int16_t)(18 - detail_level * 4) == 0 || g_9320 == 6) {
                if (smarts[i].cloaked) {
                    if (((&smarts[i].system_pct[2])[1]) < 50 && rand() % (int16_t)(((&smarts[i].system_pct[2])[1]) * 2 + 1) == 0
                        && toggle_cloak(i) && i == main_ship)
                        fn_03_332e(0x409, 0x417);
                } else if (smarts[i].shielded && ((&smarts[i].system_pct[2])[1]) < 50
                    && rand() % (int16_t)(((&smarts[i].system_pct[2])[1]) * 2 + 1) == 0 && toggle_shield(i) && i == main_ship)
                    fn_03_332e(0x409, 0x417);
                if (!play_mode && i == main_ship) {
                    if (g_9320 == 6)
                        fn_04_277a();
                } else {
                    fn_04_0078(i);
                }
            }
            if (tick && smarts[i].f_038 == 1 && (play_mode || i != main_ship))
                fn_04_6e70(i);
            if (g_9320 == 6 && frame_count % 9 == 0 && i == main_ship)
                lap_timer();
            if (g_9320 == 6 && g_9eb4 != 1) {
                POINT p;

                p = world_to_screen(object_records[12][1].pos);
                if (object_records[14][i].screen_pos.y > 0
                    && (int16_t)((((i - last_smart) * 40 - 90) << display_size) + p.y) > object_records[14][i].screen_pos.y) {
                    object_records[14][i].vy = 0;
                    object_records[14][i].vx = object_records[14][i].vy;
                    if (!object_records[14][i].dissolve_state && frame_count % 5 == 0) {
                        object_records[14][i].heading = min((int16_t)(object_records[14][i].heading + 1), 4);
                        if (i == main_ship)
                            fn_07_1208();
                        fn_13_6716(i);
                    }
                } else if (object_records[14][i].vy > -20)
                    object_records[14][i].vy = -20;
            } else if (smarts[i].f_016 < 10) {
                if (object_records[ship_type][i].on_screen || g_9320 == 6)
                    smarts[i].f_016 += smarts[i].f_014;
                else
                    smarts[i].f_016 += smarts[i].f_014 * 3;
                if (!play_mode && i == main_ship) {
                    fn_11_592a();
                } else {
                    fn_04_0bde(i);
                }
            } else
                smarts[i].f_016 -= 10;
        }
        if (object_records[ship_type][i].on_screen && smarts[i].system_pct[0] < 50
            && rand() % (int16_t)(smarts[i].system_pct[0] + 30) < 2 && (i != ambulance_ship || g_9e49 != 4))
            fn_07_5b68(ship_type, i, 1);
        if (detail_level > 1 && object_records[ship_type][i].on_screen && smarts[i].f_038 == 1
            && object_records[ship_type][i].f_36 > -1
            && (i != main_ship || play_mode)
            && object_records[ship_type][i].f_36 != 10
            && g_65cc[(int)VIEWP(char *, object_records[ship_type][i].tether, 0)[1]].f_0a == 2) {
            if (object_records[ship_type][i].f_36 == smarts[i].goal.a
                && object_records[ship_type][i].f_38 == smarts[i].goal.b) {
                for (j = 0; j < g_9146; j++) {
                    int32_t vx, vy, f, e, sp, dist;
                    int16_t py;
                    int16_t px;

                    if (object_records[(int)g_507c[j]][(int)g_50e0[j]].mass > 500
                        && (object_records[ship_type][i].f_36 != g_507c[j]
                            || object_records[ship_type][i].f_38 != g_50e0[j])) {
                        dist = map_distance(&py, &px, object_records[(int)g_507c[j]][(int)g_50e0[j]].pos,
                            object_records[object_records[ship_type][i].f_36][object_records[ship_type][i].f_38].pos);
                        if (dist > 120 && dist < 500) {
                            vx = object_records[object_records[ship_type][i].f_36][object_records[ship_type][i].f_38].vx;
                            vy = object_records[object_records[ship_type][i].f_36][object_records[ship_type][i].f_38].vy;
                            sp = approx_hypot(vx, vy);
                            if (sp) {
                                e = -((vy * px + vx * py) / dist);
                                f = (e << 7) / sp;
                                if (f > 125) {
                                    fn_11_947a(ship_type, i, 2);
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                int32_t dist, sp, e, f, vx, vy;
                int16_t px;
                int16_t py;

                dist = map_distance(&py, &px, object_records[smarts[i].goal.a][smarts[i].goal.b].pos,
                    object_records[object_records[ship_type][i].f_36][object_records[ship_type][i].f_38].pos);
                if (dist > 120 && dist < 500) {
                    vx = object_records[object_records[ship_type][i].f_36][object_records[ship_type][i].f_38].vx;
                    vy = object_records[object_records[ship_type][i].f_36][object_records[ship_type][i].f_38].vy;
                    sp = approx_hypot(vx, vy);
                    if (sp) {
                        e = -((vy * px + vx * py) / dist);
                        f = (e << 7) / sp;
                        if (f > 125)
                            fn_11_947a(ship_type, i, 2);
                    }
                }
            }
        }
        if (object_records[ship_type][i].on_screen && (i != main_ship || g_951a)
            && (g_9e49 < 3 || g_9e49 > 6 || i != ambulance_ship)) {
            k = i + 40;
            if (c == 0 || c == 7)
                object_records[ship_type][i].src_x = (object_records[ship_type][i].size + object_records[ship_type][i].frame_gap)
                    * object_records[ship_type][i].heading + object_records[ship_type][i].frame_gap;
            else
                object_records[ship_type][i].src_x = object_records[ship_type][i].size * 16 + object_records[ship_type][i].frame_gap * 17;
            if (c > 3)
                object_records[ship_type][i].src_y = object_records[ship_type][i].frame_gap * 2 + object_records[ship_type][i].size;
            else if (smarts[i].has_shield)
                object_records[ship_type][i].src_y = object_records[ship_type][i].frame_gap;
            draw_object((char)i | (ship_type << 8), 1, surface_dcs[k], 0);
        }
        if (object_records[ship_type][i].on_screen) {
            g_943c = i;
            g_943a = ship_type;
            r = find_collision((char)g_943c | (g_943a << 8));
            if (r != -1) {
                s = fn_08_546c(r, &object_records[ship_type][i].vx, &object_records[ship_type][i].vy,
                    object_records[ship_type][i].world_size + 2, object_records[ship_type][i].mass);
                if (object_records[HIBYTE(r)][LOBYTE(r)].f_53 && !smarts[i].shielded)
                    fn_13_16ac(i, r);
                else if (HIBYTE(r) == 6 && weapon_types[g_6670[LOBYTE(r) + 4].f_04.x].f_2c == 6
                    && weapon_types[(int)smarts[i].weapon[((&smarts[i].f_016)[1])]].f_2c == 6) {
                    object_records[HIBYTE(r)][LOBYTE(r)].f_53 = 1;
                    fn_13_16ac(i, r);
                    smarts[i].ammo[((&smarts[i].f_016)[1])]++;
                } else
                    damage_object(ship_type, i, HIBYTE(r), LOBYTE(r), s);
            }
            w = smarts[i].weapon[((&smarts[i].f_016)[1])];
            if (w == 24 || w == 26)
                repulsive_force_weapon(ship_type, i);
            if ((w == 26 || w == 25) && !(frame_count & 7)
                && ((GetAsyncKeyState(VK_RETURN) & 0x8000) || (GetAsyncKeyState('Z') & 0x8000)))
                attractive_force_weapon(ship_type, i);
        }
    }
}

/* 13:4eca */
void debug_print(LPCSTR text)
{
    if (ini_aux)
        OutputDebugString(text);
}

/* Debug trace of a class-table change (body compiled out) [inferred]. */
/* 13:2da4 */
void fn_13_2da4(int16_t a, int16_t b, int16_t v)
{
    (void)a;
    (void)b;
    (void)v;
}

/* Debug trace of an object-table change (body compiled out) [inferred]. */
/* 13:2db8 */
void fn_13_2db8(int16_t a, int16_t b, int16_t v, int16_t t)
{
    (void)a;
    (void)b;
    (void)v;
    (void)t;
}

/* 13:5850 */
void close_watch_window(void)
{
    if (watch_window) {
        DestroyWindow(watch_window);
        watch_window = 0;
    }
}

/* 13:6362 */
void close_smart_window(void)
{
    if (smart_window) {
        DestroyWindow(smart_window);
        smart_window = 0;
    }
}

/* 13:371c */
int16_t fn_13_371c(int16_t a, int16_t b)
{

    if (a != 12)
        return 0;
    if (!(b & 1))
        return 1;
    return 2;
}

/* 13:6716 */
void fn_13_6716(int16_t i)
{
    if (i == main_ship && !g_951a && !g_238c)
        fn_07_1208();
    else
        smarts[i].f_156 = now_ms - 1;
}

/* 13:4eec */
void fn_13_4eec(int16_t i, int16_t d)
{
    if (d > 0)
        smarts[i].f_082 += (int32_t)(int16_t)(1000 - smarts[i].f_082) * d / 1000;
    else
        smarts[i].f_082 = (int32_t)(int16_t)(smarts[i].f_082 + d) * 1000 / (int16_t)(d + 1000);
}

/* 13:5878 */
void open_watch_window(void)
{
    if (info_window_210 && !watch_window)
        CreateWindow("IS_WATCH", "Ship - Pilot", 0x10cc0000L,
                     watch_left, watch_top, watch_right - watch_left,
                     GetSystemMetrics(SM_CYCAPTION) + 0x36,
                     main_window, 0, app_instance, NULL);
    SetActiveWindow(main_window);
}

/* Turn direction cur (0..15) one step toward the target [inferred].
 * Mode 2 with the Demon sub-game uses the homing table; modes 3/4 aim
 * off to the side, 5/0x1e straight away. d stays unset for other modes
 * (HANDOFF: never reached; launch code stores modes 2, 3 and 4). */
/* 13:0d6c */
int16_t steer_toward_direction(int16_t y2, int16_t x2, int16_t y1, int16_t x1, int16_t cur,
                                      int16_t mode, int16_t obj, int16_t a, int16_t b, int16_t c)
{
    struct { int16_t y, x; } v;
    int16_t d = 0;

    if (obj > -1) {
        if (smarts[obj].f_0eb != 0)
            return cur;
        if (smarts[obj].f_010 > 0 && smarts[obj].f_010 < 7)
            return cur;
    }
    y2 >>= 3;
    y1 >>= 3;
    x1 >>= 3;
    x2 >>= 3;
    v.x = x1 - x2;
    if (abs_int16(v.x) > (LO16(map_size)) >> 1 && g_9320 != 6) {
        v.x = (0 > v.x ? x1 + (LO16(map_size)) : x1 - (LO16(map_size))) - x2;
    }
    v.y = y1 - y2;
    if (abs_int16(v.y) > HI16(map_size) >> 1 && g_9320 != 6) {
        v.y = (0 > v.y ? y1 + HI16(map_size) : y1 - HI16(map_size)) - y2;
    }
    if (mode == 2) {
        if (g_9320 == 6 && a != 4) {
            d = vector_heading(v.x, v.y);
            if (obj > -1 && smarts[obj].f_149 && smarts[obj].goal.a == 8) {
                if (object_records[8][smarts[obj].f_148 + g_9318 * 2].f_52)
                    d = (smarts[obj].f_149 + d) & 15;
                else
                    d = (char)(d - smarts[obj].f_149) & 15;
            }
            if (obj > -1) {
                if (abs_int16(object_records[14][obj].heading - d) >= 6
                    && abs_int16(object_records[14][obj].heading - d) <= 10)
                    smarts[obj].f_061 = 0;
                else
                    smarts[obj].f_061 = 1;
            }
        } else if (c != 0 || g_9320 == 6) {
            d = fn_08_2658(ship_type, obj, a, b);
            if (g_9320 == 6)
                smarts[obj].f_061 = 1;
        } else
            d = vector_heading(v.x, v.y);
    } else if (mode == 4)
        d = vector_heading(v.y - (v.x >> 2), -(v.x + (v.y >> 2)));
    else if (mode == 3)
        d = vector_heading(-((v.x >> 2) + v.y), v.x - (v.y >> 2));
    else if (mode == 5 || mode == 0x1e)
        d = vector_heading(-v.x, -v.y);
    if (d < 0 || d > 15)
        return cur;
    if (mode == 0x1e || obj == -100)
        return d;
    if (d == cur)
        return d;
    fn_13_6716(obj);
    if (d < cur) {
        if ((int16_t)(cur - d) < 9)
            cur--;
        else if (++cur > 15)
            cur = 0;
    } else {
        if ((int16_t)(d - cur) < 9)
            cur++;
        else if (--cur < 0)
            cur = 15;
    }
    return cur;
}

/* 13:100c */
int16_t fn_13_100c(int16_t i, int16_t v)
{
    if (smarts[i].f_0eb != 0)
        return v;
    if (smarts[i].f_010 > 0 && smarts[i].f_010 < 7)
        return v;
    v += object_records[ship_type][i].f_26;
    if (v >= 16)
        v = 0;
    else if (v <= 0)
        v = 15;
    return v;
}

/* 13:5460 */
void fn_13_5460(HDC hdc, int16_t a, int16_t k, int16_t j, int16_t i, int16_t shift)
{
    int16_t x, y;

    if (a == 0 && g_238c == 0 && object_records[j][i].vx == 0
        && object_records[j][i].vy == 0)
        return;
    if (g_6e38[k].f_06) {
        x = (int16_t)(g_6e38[k].f_10 + g_6e38[k].f_16.x) >> shift;
        y = (int16_t)(g_6e38[k].f_12 + g_6e38[k].f_16.y) >> shift;
        SetPixel(hdc, x, y, 0L);
        g_6e38[k].f_06 = 0;
    }
}

/* 13:218a */
void get_team_name(int16_t n, LPSTR out)
{
    char key[40];
    char buf[40];

    LoadString(lang_module, 0xaf, key, 40);
    key[4] = 0;
    int_to_str(n + 1, buf);
    lstrcat(key, buf);
    LoadString(lang_module, 0xaf, buf, 40);
    GetPrivateProfileString(buf, key, "", out, 20, ini_name);
}

/* 13:59e8 */
int16_t fn_13_59e8(int16_t k, int16_t i)
{
    int16_t w;

    if (k == 0 && icon_window)
        return 1;
    if (k == ship_type && smart_window)
        return 1;
    for (w = 0; w < 3; w++) {
        if ((w == 0 && info_mode == 2) || (w == 1 && info_mode == 3)
            || (w == 2 && watch_window)) {
            if (g_6e38[w].f_1a.b == k && g_6e38[w].f_1a.a == i)
                return 1;
        }
    }
    return 0;
}

/* Attitude of object i towards object j [inferred]: relation table plus
 * class-vs-class table, adjusted by i's temperament bytes. */
/* 13:2688 */
int16_t attitude_to(int16_t i, int16_t j)
{
    int16_t a, b;
    int16_t r;
    int16_t u;

    a = ship_classes[smarts[i].cls].team;
    b = ship_classes[smarts[j].cls].team;
    u = smarts[i].relations[j];
    r = u + team_relations[a][b];
    if (r > 0)
        r += (3 - smarts[i].friend_attitude) * 20;
    else
        r += (smarts[i].enemy_attitude - 3) * 20;
    if (in_demons_gate)
        return -300;
    return r;
}

/* 13:2dcc */
void fn_13_2dcc(void)
{
    int16_t i;
    int16_t r;

    for (i = 0; i <= last_smart; i++) {
        if (i == main_ship)
            r = 500;
        else
            r = attitude_to(i, main_ship);
        if (r < -80)
            object_records[ship_type][i].radar_brush = 5;
        else if (r < 80)
            object_records[ship_type][i].radar_brush = 4;
        else
            object_records[ship_type][i].radar_brush = 7;
    }
}

/* Refresh the smart window (one row per visible object) [inferred]. */
/* 13:6450 */
void fn_13_6450(HDC hdc, int16_t b, int16_t c)
{
    int16_t i, n, got;
    HPALETTE pal = 0;
    RECT r;

    if (!smart_window)
        return;
    got = 0;
    if (hdc == 0) {
        got = 1;
        hdc = GetDC(smart_window);
    }
    if (game_palette)
        pal = SelectPalette(hdc, game_palette, 0);
    n = i = 0;
    for (; i <= last_smart; i++) {
        if (i != main_ship && fn_03_0000(ship_type, i)) {
            g_6e38[n + 11].f_1a.a = i;
            g_6e38[n + 11].f_16.x = 2;
            g_6e38[n + 11].f_16.y = n * 0x2e + 2;
            n++;
        }
    }
    if (n != g_95fa) {
        g_95fa = n;
        if (!g_95fa) {
            close_smart_window();
        } else {
            GetWindowRect(smart_window, &r);
            MoveWindow(smart_window, r.left, r.top, r.right - r.left,
                       r.bottom - r.top, TRUE);
        }
    } else if (c == -1) {
        for (i = 0; i < g_95fa; i++)
            fn_13_5a6a(hdc, 0, i * 0x2e + 4, ship_type, g_6e38[i + 11].f_1a.a,
                       i + 11, b, smart_half_scale);
    } else {
        for (i = 0; i < g_95fa; i++)
            if (g_6e38[i + 11].f_1a.a == c)
                break;
        fn_13_5a6a(hdc, 0, i * 0x2e + 4, ship_type, c, i + 11, b, smart_half_scale);
    }
    if (pal)
        SelectPalette(hdc, pal, 0);
    if (got) {
        ReleaseDC(smart_window, hdc);
        hdc = 0;
    }
}

/* 13:675e */
void fn_13_675e(void)
{
    int16_t i;

    for (i = 0; i <= last_smart; i++) {
        if (ini_ship_anim || smarts[i].f_156 + 10000 < now_ms) {
            if ((smarts[i].f_156 < now_ms && i != main_ship)
                || object_records[ship_type][i].f_18 != 0) {
                smarts[i].f_156 = now_ms + 5000;
                fn_13_6890(i);
            }
        }
    }
    fn_13_50b0(0, 0);
    if (g_6e38[info_mode - 2].f_1a.b != ship_type)
        fn_13_58dc(0, 0);
    fn_07_64ac(0, 0, -1);
    if (!smart_window && last_smart && smart_window_on) {
        i = 0;
        g_95fa = 0;
        for (; i <= last_smart; i++)
            if (i != main_ship && fn_03_0000(ship_type, i))
                g_95fa++;
        if (g_95fa)
            PostMessage(main_window, 0x9b4, 0, 0L);
    }
}

/* Window procedure of the pilot window, class "IS_WATCH" [inferred]. */
/* 13:4f4e */
LRESULT watch_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam,
                              LPARAM lParam)
{
    RECT r;
    RECT rc;
    PAINTSTRUCT ps;
    HDC hdc;
    MINMAXINFO *mm;

    switch (msg) {
    case WM_CREATE:
        watch_window = hwnd;
        fn_13_57ac();
        break;
    case WM_SETFOCUS:
        game_active = 1;
        break;
    case WM_MOVE:
        GetWindowRect(watch_window, &r);
        if (r.left != watch_left || r.top != watch_top) {
            CopyRect((LPRECT)&watch_left, &r);
            watch_window_moved = 1;
        }
        SetActiveWindow(main_window);
        break;
    case WM_GETMINMAXINFO:
        mm = (MINMAXINFO *)lParam;
        mm->ptMinTrackSize.x = 0x36;
        ((MINMAXINFO *)lParam)->ptMinTrackSize.y
            = GetSystemMetrics(SM_CYCAPTION) + 0x36;
        ((MINMAXINFO *)lParam)->ptMaxTrackSize.y
            = GetSystemMetrics(SM_CYCAPTION) + 0x36;
        break;
    case WM_PAINT:
        InvalidateRect(hwnd, NULL, TRUE);
        GetClientRect(hwnd, &rc);
        hdc = BeginPaint(hwnd, &ps);
        PatBlt(hdc, 0, 0, rc.right, rc.bottom, BLACKNESS);
        lstrcpy(g_8694, "");
        lstrcpy(g_86d0, "");
        fn_13_50b0(hdc, 1);
        EndPaint(hwnd, &ps);
        break;
    case WM_CLOSE:
        if (watch_window) {
            DestroyWindow(watch_window);
            watch_window = 0;
        }
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0L;
}

/* Open or refresh the pilot window on the player's target [inferred]. */
/* 13:563c */
int16_t fn_13_563c(int16_t a, int16_t b)
{
    int16_t i, s, k;

    if (!watch_window && !a && !b) {
        g_6e38[2].f_1a.b = ship_type;
        g_6e38[2].f_1a.a = 0;
        g_6e38[2].f_16.x = 2;
        g_6e38[2].f_16.y = 2;
    }
    if (a && !b && watch_window) {
        close_watch_window();
        return 0;
    }
    s = LO16(smarts[main_ship].target);
    k = HI16(smarts[main_ship].target);
    if (!b)
        goto skip;
    if (s != 2) {
        for (i = 0; i < object_live_counts[2]; i++) {
            if (g_52ec[i].f_18.a == ship_type && g_52ec[i].f_18.b == main_ship
                && object_records[2][i].f_18 == 0) {
                s = 2;
                k = i;
                break;
            }
        }
    }
skip:
    if (a || b || !watch_window) {
        if (a && b) {
            s = ship_type;
            k = main_ship;
        }
        a = 0;
        if (s == ship_type || s == 2) {
            g_6e38[2].f_1a.b = s;
            g_6e38[2].f_1a.a = k;
            a = 1;
        }
    }
    if (!a) {
        fn_03_045a(6);
        if (g_6e38[2].f_1a.b != ship_type && g_6e38[2].f_1a.b != 2)
            return 0;
    }
    if (!watch_window) {
        PostMessage(main_window, 0x9a0, 0, 0L);
    } else {
        PostMessage(watch_window, WM_PAINT, 0, 0L);
        fn_13_57ac();
    }
    return 1;
}

/* Window procedure of the smart window, class "IS_SMART" [inferred]
 * (same shape as fn_07_6184). */
/* 13:613a */
LRESULT smart_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam,
                              LPARAM lParam)
{
    RECT r;
    RECT rc;
    PAINTSTRUCT ps;
    HDC hdc;
    MINMAXINFO *mm;
    UINT cmd;

    switch (msg) {
    case WM_CREATE:
        smart_window = hwnd;
        smart_sys_menu = GetSystemMenu(hwnd, FALSE);
        AppendMenu(smart_sys_menu, MF_SEPARATOR, 0, NULL);
        AppendMenu(smart_sys_menu, 0, 0xf0, "1/2x Scale");
        set_menu_check(smart_sys_menu, "1/2x Scale", smart_half_scale, 0xf0);
        DrawMenuBar(smart_window);
        break;
    case WM_SYSCOMMAND:
        switch (cmd = wParam & 0xfff0) {
        case 0xf0:
            set_menu_check(smart_sys_menu, "1/2x Scale", smart_half_scale = !smart_half_scale, 0xf0);
            GetWindowRect(smart_window, &r);
            MoveWindow(smart_window, r.left, r.top, r.right - r.left,
                       r.bottom - r.top, TRUE);
            SetActiveWindow(main_window);
            break;
        case SC_CLOSE:
            smart_window_on = 0;
            /* fall through */
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    case WM_SETFOCUS:
        game_active = 1;
        break;
    case WM_MOVE:
        GetWindowRect(smart_window, &r);
        if (r.left != smart_left || r.top != smart_top) {
            CopyRect((LPRECT)&smart_left, &r);
            smart_window_moved = 1;
        }
        SetActiveWindow(main_window);
        break;
    case WM_GETMINMAXINFO:
        mm = (MINMAXINFO *)lParam;
        mm->ptMinTrackSize.x = mm->ptMaxTrackSize.x = 50 >> smart_half_scale;
        if (smart_half_scale)
            mm->ptMinTrackSize.y = mm->ptMaxTrackSize.y
                = GetSystemMetrics(SM_CYCAPTION) + g_95fa * 23 + 3;
        else
            mm->ptMinTrackSize.y = mm->ptMaxTrackSize.y
                = GetSystemMetrics(SM_CYCAPTION) + g_95fa * 46 + 6;
        break;
    case WM_PAINT:
        InvalidateRect(hwnd, NULL, TRUE);
        GetClientRect(hwnd, &rc);
        hdc = BeginPaint(hwnd, &ps);
        PatBlt(hdc, 0, 0, rc.right, rc.bottom, BLACKNESS);
        fn_13_6450(hdc, 1, -1);
        EndPaint(hwnd, &ps);
        break;
    case WM_CLOSE:
        if (smart_window) {
            DestroyWindow(smart_window);
            smart_window = 0;
        }
        break;
    }
    return 0L;
}

/* Redraw the pilot window (g_95fc): ship cell, name and order lines
 * [inferred]. */
/* 13:50b0 */
void fn_13_50b0(HDC hdc, int16_t b)
{
    int16_t k, s;
    int16_t got, ok, changed;
    HPALETTE pal = 0;
    char buf[80];
    char old1[60];
    char old2[60];
    RECT rc;

    if (!watch_window)
        return;
    k = g_6e38[2].f_1a.a;
    ok = 0;
    s = g_6e38[2].f_1a.b;
    if (s == ship_type && main_ship == k)
        ok = 1;
    else
        ok = fn_03_0000(s, k);
    if (!ok && !fn_13_563c(0, 0)) {
        close_watch_window();
        return;
    }
    got = 0;
    if (hdc == 0) {
        got = 1;
        hdc = GetDC(watch_window);
    }
    if (game_palette)
        pal = SelectPalette(hdc, game_palette, 0);
    fn_13_5a6a(hdc, g_6e38[2].f_16.x, g_6e38[2].f_16.y, s, k, 2, b, 0);
    changed = 0;
    if (g_1c8a <= now_ms || g_8694[0] == 0) {
        lstrcpy(old1, g_8694);
        lstrcpy(old2, g_86d0);
        if (s == ship_type) {
            char c;
            if (k == main_ship)
                c = 100;
            else
                c = (char)main_ship;
            fn_03_1d0a(c, k, 3);
        } else
            describe_defender_order_message(main_ship, k, 3);
        if (lstrcmp(old1, g_8694) != 0 || lstrcmp(old2, g_86d0) != 0)
            changed = 1;
    }
    if (g_1c8a <= now_ms)
        g_1c8a = now_ms + 500;
    if (changed) {
        HFONT font;
        DWORD oldtext, oldbk;
        int16_t v;

        GetClientRect(watch_window, &rc);
        PatBlt(hdc, 0x30, 0, rc.right, 0x30, BLACKNESS);
        font = SelectObject(hdc, arial_font);
        SetTextAlign(hdc, 0);
        oldbk = SetBkColor(hdc, 0L);
        if (s == ship_type) {
            v = attitude_to(k, main_ship);
            if (k == main_ship)
                LoadString(lang_module, 0x7f9, buf, 80);
            else {
                if (ship_classes[smarts[k].cls].team
                    == ship_classes[smarts[main_ship].cls].team)
                    LoadString(lang_module, 0x7fa, buf, 80);
                else
                    get_team_name(ship_classes[smarts[k].cls].team, buf);
                format_attitude(v);
                lstrcat(buf, " - ");
                lstrcat(buf, attitude_text);
            }
            if (v > 80)
                oldtext = SetTextColor(hdc, PALETTERGB(0, 0xb9, 0xff));
            else if (v < -80)
                oldtext = SetTextColor(hdc, PALETTERGB(0xff, 0x6e, 0));
            else
                oldtext = SetTextColor(hdc, PALETTERGB(0xaa, 0xaa, 0xaa));
        } else {
            oldtext = SetTextColor(hdc, RGB(0, 0x80, 0));
            format_string(buf, 0x9e3, 1, s, k, 0, g_52ec[k].f_18.a,
                       g_52ec[k].f_18.b, 6);
        }
        TextOut(hdc, 0x30, 0, buf, lstrlen(buf));
        if (color_bits == 1)
            SetTextColor(hdc, RGB(0xff, 0xff, 0xff));
        else
            SetTextColor(hdc, RGB(0xff, 0xff, 0));
        TextOut(hdc, 0x30, 0x10, g_8694, lstrlen(g_8694));
        TextOut(hdc, 0x30, 0x1e, g_86d0, lstrlen(g_86d0));
        SetBkColor(hdc, oldbk);
        SetTextColor(hdc, oldtext);
        SelectObject(hdc, font);
    }
    if (pal)
        SelectPalette(hdc, pal, 0);
    if (got) {
        ReleaseDC(watch_window, hdc);
        hdc = 0;
    }
}

/* Draw one object cell of a child window [inferred]. */
/* 13:5a6a */
void fn_13_5a6a(HDC hdc, int16_t x, int16_t y, int16_t s, int16_t k, int16_t w, int16_t b, int16_t c)
{
    int16_t draw, stars;

    if (b)
        g_6e38[w].f_14 = 0;
    else {
        g_6e38[w].f_14++;
        if (g_6e38[w].f_14 > 2)
            g_6e38[w].f_14 = 0;
    }
    if (g_6e38[w].f_14 == 0)
        stars = 1;
    else
        stars = 0;
    if (b == 1)
        PatBlt(hdc, x >> c, y >> c, 45 >> c, 45 >> c, BLACKNESS);
    if (object_records[s][k].f_18 != 0 || s == 2 || b != 0 || detail_level < 2)
        stars = 0;
    if (s == ship_type && !ini_ship_anim)
        stars = 0;
    if (stars)
        fn_13_5460(hdc, 0, w, s, k, c);
    draw = 1;
    if (b == 0) {
        if (s == 7 && object_records[s][k].f_18 != 0)
            draw = 0;
        if (s == 1)
            draw = 0;
        if (fn_13_371c(s, k))
            draw = 0;
        if (s == 0 && g_57a8[k].f_00 == 0 && object_records[0][k].f_51 == 0)
            draw = 0;
        if ((s == 0 || s == 11) && object_records[s][k].f_18 != 0
            && object_records[s][k].f_51 == 0)
            draw = 0;
        if (s == ship_type)
            draw = 0;
    }
    if (draw)
        fn_13_5c22(hdc, x, y, s, k, w, c);
    if (stars)
        fn_13_54da(hdc, 0, w, s, k, c);
}

/* Redraw the map child window [inferred: g_0a7c, modes 2/3 in g_0a76]. */
/* 13:58dc */
void fn_13_58dc(HDC hdc, int16_t b)
{
    int16_t k, s, w, got;
    HPALETTE pal = 0;

    if (!info_window_210)
        return;
    if (info_mode != 2 && info_mode != 3)
        return;
    if (g_9320 == 6 && info_mode == 2)
        return;
    w = info_mode - 2;
    s = g_6e38[w].f_1a.b;
    k = g_6e38[w].f_1a.a;
    if (s != 7 && s != 12 && !fn_03_0000(s, k)) {
        if (info_mode == 3) {
            info_mode = 2;
            PostMessage(info_window_210, WM_PAINT, 0, 0L);
        }
        return;
    }
    got = 0;
    if (hdc == 0) {
        got = 1;
        hdc = GetDC(info_window_210);
    }
    if (game_palette)
        pal = SelectPalette(hdc, game_palette, 0);
    fn_13_5a6a(hdc, g_6e38[w].f_16.x, g_6e38[w].f_16.y, s, k, w, b, 0);
    if (pal)
        SelectPalette(hdc, pal, 0);
    if (got) {
        ReleaseDC(info_window_210, hdc);
        hdc = 0;
    }
}

/* 13:6890 */
void fn_13_6890(int16_t i)
{
    if (smart_window && i != main_ship)
        fn_13_6450(0, 2, i);
    if (watch_window && g_6e38[2].f_1a.b == ship_type && g_6e38[2].f_1a.a == i)
        fn_13_50b0(0, 2);
    if (g_6e38[info_mode - 2].f_1a.b == ship_type && g_6e38[info_mode - 2].f_1a.a == i)
        fn_13_58dc(0, 2);
}

/* 13:3678 */
void fn_13_3678(int16_t i)
{
    int16_t e;
    int16_t d;
    int16_t y;
    int16_t x;

    d = map_distance(&y, &x, object_records[ship_type][i].pos,
                   object_records[smarts[i].goal.a][smarts[i].goal.b].pos);
    e = vector_heading(y, x);
    if (d > 90) {
        if ((e > 10 && e < 14) || (e > 2 && e < 6)) {
            if (fn_13_371c(smarts[i].goal.a, smarts[i].goal.b) == 2)
                smarts[i].goal.b--;
        }
    }
}

/* Set the pilot window's title [inferred]. */
/* 13:57ac */
void fn_13_57ac(void)
{
    char buf[80];
    char title[100];

    object_name(0, g_6e38[2].f_1a.b, g_6e38[2].f_1a.a, buf, 0);
    change_case(buf, 2);
    lstrcpy(title, buf);
    if (ship_type == g_6e38[2].f_1a.b) {
        lstrcat(title, " - ");
        get_pilot_name(g_6e38[2].f_1a.a, buf);
        change_case(buf, 2);
        lstrcat(title, buf);
    }
    SetWindowText(watch_window, title);
}

/* 13:638a */
void open_smart_window(void)
{
    int16_t i;

    if (info_window_210 && !smart_window) {
        i = 0;
        g_95fa = 0;
        for (; i <= last_smart; i++)
            if (i != main_ship && fn_03_0000(ship_type, i))
                g_95fa++;
        if (!g_95fa)
            return;
        for (i = 0; i < 8; i++) {
            g_6e38[i + 11].f_1a.b = ship_type;
            g_6e38[i + 11].f_1a.a = i;
            g_6e38[i + 11].f_16.x = 2;
            g_6e38[i + 11].f_16.y = i * 0x2e + 2;
        }
        CreateWindow("IS_SMART", "", 0x10cc0000L, smart_left, smart_top, 50, 150,
                     main_window, 0, app_instance, NULL);
    }
    SetActiveWindow(main_window);
}

/* 13:2e60 */
void fn_13_2e60(int16_t p, int16_t q, int16_t t)
{

    if (t == -1)
        t = 9;
    if (q != main_ship) {
        fn_13_4eec(p, g_131e[t] * 5);
        fn_13_4eec(q, g_131e[t] * 5);
    } else {
        fn_13_4eec(p, g_131e[t] * 12);
        fn_13_4eec(q, g_131e[t] * 12);
    }
    if (t == 9)
        return;
    if (t == 2 || t == 3) {
        if (ship_classes[smarts[q].cls].team == ship_classes[smarts[p].cls].team)
            return;
        if (attitude_to(p, q) > 70)
            return;
    }
    smarts[p].f_0f6[q][t] += (char)g_131e[t];
}

/* 13:3302 */
void fn_13_3302(void)
{
    int16_t i;

    if (g_9320 == 6)
        return;
    for (i = 0; i <= last_smart; i++) {
        if (smarts[i].f_038 == 2 && smarts[i].f_148 == smarts[i].goal.a
            && smarts[i].f_149 == smarts[i].goal.b)
            continue;
        if (smarts[main_ship].f_038 != 1
            && smarts[i].f_148 == smarts[main_ship].goal.a
            && smarts[i].f_149 == smarts[main_ship].goal.b && i != main_ship
            && (attitude_to(i, main_ship) > 0
                || ship_classes[smarts[i].cls].team
                   == ship_classes[smarts[main_ship].cls].team))
            show_ship_message(main_ship, 14, i, 0xb8);
        smarts[i].f_148 = smarts[i].f_149 = -1;
    }
}

/* 13:2f30 */
void fn_13_2f30(int16_t i)
{
    char buf[162];

    if (i != main_ship)
        return;
    if (smarts[i].f_006 < 0) {
        smarts[i].f_006 = 0;
        return;
    }
    lstrcpy(buf, g_8630);
    if (object_records[ship_type][i].on_screen != 0 || i == main_ship)
        fn_03_1d0a(100, i, (i != main_ship || play_mode) ? 1 : 0);
    if (lstrcmp(buf, g_8630)) {
        g_058c = 1;
        debug_print(g_8630);
        lstrcpy(buf, "\n\r");
        debug_print(buf);
    }
}

/* Send the list-11 entry: reuse a free one or the fullest; with b, the
 * first suitable object follows it (only one) [inferred]. */
/* 13:498e */
void fn_13_498e(int16_t a, int16_t b)
{
    int16_t i, best, bi = 0, sel, found;

    found = 0;
    for (i = 0; i < object_counts[11]; i++) {
        if (object_records[11][i].f_18 != 0) {
            fn_13_4ba0(a, i, b);
            sel = i;
            found = 1;
            break;
        }
    }
    if (!found) {
        best = 0;
        for (i = 0; i < object_counts[11]; i++) {
            if (g_8560[i].f_04 > best) {
                best = g_8560[i].f_04;
                bi = i;
            }
        }
        object_records[11][bi].on_destroy(11, bi);
        fn_13_4ba0(a, bi, b);
        sel = bi;
        trim_live_count(11);
    }
    if (b) {
        for (i = 0; i <= last_smart; i++) {
            if (smarts[i].flag
                && ((ship_classes[smarts[i].cls].team == 7 && smarts[i].enemy_attitude > 1)
                    || ship_classes[smarts[i].cls].team == 3)) {
                smarts[i].f_052 = 0;
                smarts[i].f_006 = smarts[i].goal.a = 11;
                smarts[i].goal.b = smarts[i].f_008 = sel;
                smarts[i].f_03c = smarts[i].f_038 = 2;
                break;
            }
        }
    }
}

/* Launch REC70 entry i of list 11 for object a (b: full transfer)
 * [inferred]. */
/* 13:4ba0 */
void fn_13_4ba0(int16_t a, int16_t i, int16_t b)
{
    int16_t j;

    g_8560[i].f_04 = 0;
    g_8560[i].f_06 = 500;
    if (!in_demons_gate || a == main_ship) {
        if (b) {
            for (j = 1; j < 10; j++) {
                if (smarts[a].weapon_count > j) {
                    g_8560[i].f_0c[j] = smarts[a].weapon[j];
                    g_8560[i].f_20[j] = smarts[a].ammo[j];
                } else
                    g_8560[i].f_20[j] = g_8560[i].f_0c[j] = -1;
                smarts[a].ammo[j] = smarts[a].weapon[j] = 0;
            }
            g_8560[i].f_00 = 1;
            g_8560[i].f_02 = smarts[a].resources;
            smarts[a].weapon_count = 1;
        } else {
            g_8560[i].f_00 = 3;
            g_8560[i].f_02 = min(smarts[a].resources, 400);
        }
        smarts[a].resources -= g_8560[i].f_02;
        object_records[11][i].f_4a = 0x1d;
    } else {
        object_records[11][i].f_4a = 0x1d;
        g_8560[i].f_00 = 2;
    }
    g_8560[i].f_08 = ship_type;
    g_8560[i].f_0a = a;
    object_records[11][i].size = (int16_t)(24 << display_size) >> 1;
    object_records[11][i].frame_gap = (int16_t)(4 << display_size) >> 1;
    object_records[11][i].world_size = 0xb8;
    object_records[11][i].f_18 = 0;
    object_records[11][i].pos.x = object_records[ship_type][a].world_size / 2
        + object_records[ship_type][a].pos.x - object_records[11][i].world_size / 2;
    object_records[11][i].pos.x += (int16_t)(heading_vectors[(object_records[ship_type][a].heading + 8) & 0xf].x
        * object_records[ship_type][a].world_size) / 16;
    object_records[11][i].pos.x %= (int16_t)((LO16(map_size)) * 8);
    object_records[11][i].pos.y = object_records[ship_type][a].world_size / 2
        + object_records[ship_type][a].pos.y - object_records[11][i].world_size / 2;
    object_records[11][i].pos.y += (int16_t)(heading_vectors[(object_records[ship_type][a].heading + 8) & 0xf].y
        * object_records[ship_type][a].world_size) / 16 % (int16_t)(HI16(map_size) * 8);
    object_records[11][i].pos.y %= (int16_t)(HI16(map_size) * 8);
    VIEW(int32_t_u, object_records[11][i].vx, 0) = VIEW(int32_t_u, object_records[ship_type][a].vx, 0);
    object_records[11][i].vx += heading_vectors[(object_records[14][a].heading + 8) & 0xf].x * 5;
    object_records[11][i].vy += heading_vectors[(object_records[14][a].heading + 8) & 0xf].y * 5;
    object_records[11][i].mass = 0x65;
    object_records[11][i].f_53 = 0;
    object_records[11][i].f_51 = 0;
    trim_live_count(11);
}

/* 13:4ac4 */
void fn_13_4ac4(int16_t a)
{
    int16_t j;

    fn_13_498e(a, 0);
    for (j = 0; j <= last_smart; j++) {
        if (object_records[14][j].f_18 == 0 && j != a && smarts[j].f_038 == 1
            && smarts[j].goal.a == 14 && smarts[j].goal.b == a) {
            if (smarts[j].pilot == -1) {
            g_8680[a] = j;
            smarts[j].f_052 = 0x16;
            smarts[j].f_054 = 14;
            smarts[j].f_056 = a;
            smarts[j].f_098 = now_ms + 50000;
            smarts[j].f_0ed = 1;
            smarts[j].f_094 = now_ms + 500;
            if (a == main_ship) {
                g_a163 = 5;
                g_a14d[5]++;
            }
            return;
            } else {
            g_8680[a] = j;
            smarts[a].f_038 = 2;
            smarts[a].goal.a = 11;
            smarts[a].goal.b = 0;
            }
        }
    }
}

/* Show/hide the game's child windows [inferred]. */
/* 13:65f2 */
int16_t child_windows_cmd(int16_t cmd)
{
    int16_t r;

    r = 1;
    switch (cmd) {
    case 3:
        if (watch_window)
            ShowWindow(watch_window, SW_HIDE);
        if (icon_window)
            ShowWindow(icon_window, SW_HIDE);
        if (smart_window)
            ShowWindow(smart_window, SW_HIDE);
        break;
    case 2:
        if (watch_window)
            ShowWindow(watch_window, SW_SHOW);
        if (icon_window)
            ShowWindow(icon_window, SW_SHOW);
        if (smart_window)
            ShowWindow(smart_window, SW_SHOW);
        if (watch_window || icon_window || smart_window)
            SetActiveWindow(main_window);
        break;
    case 1:
        close_watch_window();
        close_icon_window();
        close_smart_window();
        break;
    case 0:
        r = 0;
        if (icon_window_on && !icon_window) {
            PostMessage(main_window, 0x9aa, 0, 0L);
            r = 1;
        }
        if (smart_window_on && !smart_window) {
            PostMessage(main_window, 0x9b4, 0, 0L);
            r = 1;
        }
        break;
    }
    return r;
}

/* 13:54da */
void fn_13_54da(HDC hdc, int16_t a, int16_t k, int16_t j, int16_t i, int16_t shift)
{
    int16_t y, x;

    if (a == 0 && g_238c == 0 && object_records[j][i].vx == 0
        && object_records[j][i].vy == 0)
        return;
    if (a == 0) {
        g_6e38[k].f_10 -= object_records[j][i].vx >> 2;
        g_6e38[k].f_12 -= object_records[j][i].vy >> 2;
        if (g_238c) {
            g_6e38[k].f_10 += g_2390 >> 2;
            g_6e38[k].f_12 += g_2392 >> 2;
        }
        if (g_6e38[k].f_10 < 0) {
            g_6e38[k].f_10 = 43;
            g_6e38[k].f_12 = rand() % 43;
            g_6e38[k].f_08 = 0xffff00L;
        } else if (g_6e38[k].f_10 > 43) {
            g_6e38[k].f_10 = 0;
            g_6e38[k].f_12 = rand() % 43;
            g_6e38[k].f_08 = 0xffff00L;
        }
        if (g_6e38[k].f_12 < 0) {
            g_6e38[k].f_12 = 43;
            g_6e38[k].f_10 = rand() % 43;
            g_6e38[k].f_08 = 0xffff00L;
        } else if (g_6e38[k].f_12 > 43) {
            g_6e38[k].f_12 = 0;
            g_6e38[k].f_10 = rand() % 43;
            g_6e38[k].f_08 = 0xffff00L;
        }
    }
    x = (int16_t)(g_6e38[k].f_10 + g_6e38[k].f_16.x) >> shift;
    y = (int16_t)(g_6e38[k].f_12 + g_6e38[k].f_16.y) >> shift;
    if (GetPixel(hdc, x, y) == 0) {
        SetPixel(hdc, x, y, g_6e38[k].f_08);
        g_6e38[k].f_06 = 1;
    } else {
        g_6e38[k].f_06 = 0;
    }
}

/* Draw object (s, k) scaled by c/d into its sprite DC; when it overlaps
 * object (a, b) (a == 15: the point at DS:88c8) mask it into that one's
 * DC too, then mark both for redraw [inferred]. */
/* 13:3d40 */
void draw_scaled_object(int16_t s, int16_t k, int16_t a, int16_t b, int16_t c,
                                   int16_t d)
{
    POINT dd, p1, p2, q1, q2, q3, sz;
    int16_t h1, sc, h2, o1, o2, off;
    HBITMAP bmp, bmp2;
    HGDIOBJ old2, old1;
    HDC memdc, memdc2;
    HPALETTE oldpal = 0;

    if (d == 0)
        d = 1;
    p1 = world_to_screen(object_records[s][k].pos);
    if (a != 15)
        p2 = world_to_screen(object_records[a][b].pos);
    else
        p2 = world_to_screen(g_88c8);
    dd.x = p2.x - p1.x;
    dd.y = p2.y - p1.y;
    h1 = object_records[s][k].size;
    o1 = object_records[s][k].frame_gap;
    sc = (int16_t)(h1 * c) / d;
    off = o1 + (int16_t)(h1 - sc) / 2;
    if (a != 15) {
        h2 = object_records[a][b].size;
        o2 = object_records[a][b].frame_gap;
    } else {
        h2 = -10;
        o2 = 0;
    }
    if (dd.x < (int16_t)(-2 - h2) || dd.y < (int16_t)(-2 - h2) || dd.x > (int16_t)(h1 + 2) || dd.y > (int16_t)(h1 + 2)
        || a == 15) {
        if (a != 15) {
            PatBlt(object_records[a][b].mem_dc, 0, 0, o2 * 2 + h2, o2 * 2 + h2,
                   BLACKNESS);
            BitBlt(object_records[a][b].mem_dc, o2, o2, h2, h2, object_records[a][b].sprite_dc,
                   object_records[a][b].heading * (o2 + h2) + o2, o2, SRCCOPY);
        }
        if (sc == h1) {
            BitBlt(object_records[s][k].mem_dc, o1, o1, h1, h1, object_records[s][k].sprite_dc,
                   object_records[s][k].heading * (o1 + h1) + o1, o1, SRCCOPY);
        } else {
            SetStretchBltMode(object_records[s][k].mem_dc, 3);
            PatBlt(object_records[s][k].mem_dc, 0, 0, o1 * 2 + h1, o1 * 2 + h1,
                   BLACKNESS);
            StretchBlt(object_records[s][k].mem_dc, off, off, sc, sc,
                       object_records[s][k].sprite_dc,
                       object_records[s][k].heading * (o1 + h1) + o1, o1, h1, h1,
                       SRCCOPY);
        }
    } else {
        if (dd.x < 0) {
            q2.x = -dd.x;
            q3.x = 0;
            sz.x = min((int16_t)(o2 * 2 + h2 + dd.x), h1);
        } else {
            q2.x = 0;
            q3.x = dd.x;
            sz.x = min((int16_t)(h1 - dd.x), (int16_t)(o2 * 2 + h2));
        }
        if (dd.y < 0) {
            q2.y = -dd.y;
            q3.y = 0;
            sz.y = min((int16_t)(o2 * 2 + h2 + dd.y), h1);
        } else {
            q2.y = 0;
            q3.y = dd.y;
            sz.y = min((int16_t)(h1 - dd.y), (int16_t)(o2 * 2 + h2));
        }
        PatBlt(object_records[s][k].mem_dc, 0, 0, o1 * 2 + h1, o1 * 2 + h1,
               BLACKNESS);
        BitBlt(object_records[s][k].mem_dc, o1 + q3.x, o1 + q3.y, sz.x, sz.y,
               object_records[a][b].sprite_dc,
               object_records[a][b].heading * (o2 + h2) + o2 + q2.x, o2 + q2.y,
               SRCCOPY);
        memdc = CreateCompatibleDC(main_dc);
        bmp = CreateCompatibleBitmap(main_dc, o1 * 2 + h1, o1 * 2 + h1);
        if (game_palette)
            oldpal = SelectPalette(memdc, game_palette, 0);
        old1 = SelectObject(memdc, bmp);
        PatBlt(memdc, 0, 0, o1 * 2 + h1, o1 * 2 + h1, BLACKNESS);
        if (sc != h1) {
            SetStretchBltMode(memdc, 3);
            StretchBlt(memdc, off, off, sc, sc, object_records[s][k].sprite_dc,
                       object_records[s][k].heading * (o1 + h1) + o1, o1, h1, h1,
                       SRCCOPY);
        } else
            BitBlt(memdc, o1, o1, h1, h1, object_records[s][k].sprite_dc,
                   object_records[s][k].heading * (o1 + h1) + o1, o1, SRCCOPY);
        SelectObject(memdc, old1);
        bmp2 = make_dll_mask(bmp);
        SelectObject(memdc, bmp);
        memdc2 = CreateCompatibleDC(main_dc);
        old2 = SelectObject(memdc2, bmp2);
        BitBlt(object_records[s][k].mem_dc, o1, o1, h1, h1, memdc2, o1, o1, SRCAND);
        BitBlt(object_records[s][k].mem_dc, o1, o1, h1, h1, memdc, o1, o1, SRCPAINT);
        if (dd.x > 0) {
            q1.x = dd.x;
            q3.x = 0;
            sz.x = min((int16_t)(o2 * 2 + h2), (int16_t)(h1 - dd.x));
        } else {
            q1.x = 0;
            q3.x = -dd.x;
            sz.x = min((int16_t)(o2 * 2 + h2 + dd.x), h1);
        }
        if (dd.y > 0) {
            q1.y = dd.y;
            q3.y = 0;
            sz.y = min((int16_t)(o2 * 2 + h2), (int16_t)(h1 - dd.y));
        } else {
            q1.y = 0;
            q3.y = -dd.y;
            sz.y = min((int16_t)(o2 * 2 + h2 + dd.y), h1);
        }
        PatBlt(object_records[a][b].mem_dc, 0, 0, o2 * 2 + h2, o2 * 2 + h2, BLACKNESS);
        BitBlt(object_records[a][b].mem_dc, o2, o2, h2, h2, object_records[a][b].sprite_dc,
               object_records[a][b].heading * (o2 + h2) + o2, o2, SRCCOPY);
        BitBlt(object_records[a][b].mem_dc, o2 + q3.x, o2 + q3.y, sz.x, sz.y, memdc2,
               o1 + q1.x, o1 + q1.y, SRCAND);
        BitBlt(object_records[a][b].mem_dc, o2 + q3.x, o2 + q3.y, sz.x, sz.y, memdc,
               o1 + q1.x, o1 + q1.y, SRCPAINT);
        if (game_palette)
            SelectPalette(memdc, oldpal, -1);
        SelectObject(memdc, old1);
        DeleteDC(memdc);
        DeleteObject(bmp);
        SelectObject(memdc2, old2);
        DeleteDC(memdc2);
        DeleteObject(bmp2);
    }
    object_records[s][k].on_screen = 1;
    object_records[s][k].src_x = object_records[s][k].heading * (o1 + h1) + o1;
    draw_object((char)k | (s << 8), 1, object_records[s][k].sprite_dc, 0);
    object_records[s][k].on_screen = 0;
    if (a != 15) {
        object_records[a][b].src_x = object_records[a][b].heading * (o2 + h2) + o2;
        draw_object((char)b | (a << 8), 1, object_records[a][b].sprite_dc, 0);
    }
}

/* Steer the player's ship toward the point at DS:88c8 [inferred]. */
/* 13:3b88 */
void fn_13_3b88(void)
{
    int16_t d, a, b, w;
    POINT p;

    p = object_records[ship_type][main_ship].pos;
    w = object_records[ship_type][main_ship].world_size;
    p.x += w >> 1;
    p.y += w >> 1;
    d = map_distance(&a, &b, p, g_88c8);
    if (g_913a == 2) {
        object_records[ship_type][main_ship].heading = (object_records[ship_type][main_ship].heading + 1) & 15;
        if (d < 5) {
            object_records[ship_type][main_ship].vx = 0;
            object_records[ship_type][main_ship].vy = 0;
            free_object_mem_dc(14, main_ship);
            g_913a = 0;
            return;
        }
        draw_scaled_object(ship_type, main_ship, 15, 0, d + 50, 200);
        object_records[ship_type][main_ship].vx = (int16_t)(a * 70) / d;
        object_records[ship_type][main_ship].vy = (int16_t)(b * 70) / d;
    } else {
        object_records[ship_type][main_ship].heading = (object_records[ship_type][main_ship].heading - 1) & 15;
        if (d > 150) {
            free_object_mem_dc(14, main_ship);
            g_913c = 1;
            return;
        }
        draw_scaled_object(ship_type, main_ship, 15, 0, d + 50, 200);
        object_records[ship_type][main_ship].vx = 70;
        object_records[ship_type][main_ship].vy = 0;
    }
    move_object((char)main_ship | (ship_type << 8), 1);
}

/* Draw object k of type s into a 45x45 cell at (x, y) >> c [inferred]. */
/* 13:5c22 */
void fn_13_5c22(HDC hdc, int16_t x, int16_t y, int16_t s, int16_t k, int16_t w, int16_t c)
{
    int16_t bmi = 0, h, w8, off, sw;
    HGDIOBJ oldbr;
    int32_t rop;
    int16_t flag;
    POINT src;
    POINT pt;
    int16_t e, i;
    HGDIOBJ oldbmp;
    HDC memdc;
    int16_t u = 0, t = 0;
    (void)w;

    w8 = object_records[s][k].world_size >> 3;
    h = object_records[s][k].size;
    sw = object_records[s][k].frame_gap;
    src.y = object_records[s][k].src_y;
    if (s == ship_type && !ini_ship_anim)
        src.x = sw;
    else
        src.x = object_records[s][k].heading * (sw + h) + sw;
    SetStretchBltMode(hdc, 3);
    flag = 0;
    rop = 0xcc0020L;
    switch (s) {
    case 2:
        bmi = 0;
        oldbr = SelectObject(hdc, g_576c[g_52ec[k].f_12 + g_0b6a]);
        rop = 0xc000caL;
        break;
    case 14:
        bmi = smarts[k].f_050 + 0x28;
        if (smarts[k].cloaked)
            flag = 1;
        break;
    case 9:
        bmi = 0x16;
        break;
    case 7:
        if (object_records[s][k].f_18) {
            src.x = sw * 6 + h * 5;
            src.y = sw;
        } else
            src.x = object_records[7]->src_x;
        bmi = 5;
        w8 /= 2;
        break;
    case 8:
        bmi = g_3d50[k].f_1e;
        break;
    case 0:
        if (g_57a8[k].f_02 == 0) {
            bmi = 13;
            src.x = (sw + h) * k + sw;
        } else {
            bmi = k + 14;
            src.x = (g_57a8[k].f_02 / 2 - 1) * (sw + h) + sw;
        }
        break;
    case 11:
        bmi = 0x1d;
        break;
    }
    if (fn_13_371c(s, k)) {
        off = 1;
        pt.x = (int16_t)(x + 1) >> c;
        pt.y = (int16_t)(y + 1) >> c;
        i = load_dll_image(500, sw = 0, -1);
        e = CreateCompatibleDC(hdc);
        oldbmp = SelectObject(e, i);
        memdc = SelectPalette(e, game_palette, 0);
        h = w8 = 0x29;
        StretchBlt(hdc, pt.x, pt.y, 0x29 >> c, 0x29 >> c, e, 0, 0, h, h, SRCCOPY);
        SelectPalette(e, memdc, 0);
        SelectObject(e, oldbmp);
        DeleteDC(e);
        DeleteObject(i);
        return;
    }
    if (s == 1) {
        off = (int16_t)(0x2b - w8) / 2;
        pt.x = (int16_t)(off + x) >> c;
        pt.y = (int16_t)(off + y) >> c;
        memdc = CreateCompatibleDC(hdc);
        oldbmp = SelectObject(memdc, g_4e94[k]);
        StretchBlt(hdc, pt.x, pt.y, w8 >> c, w8 >> c, memdc, sw, sw, h, h,
                   SRCCOPY);
        SelectObject(memdc, oldbmp);
        DeleteDC(memdc);
        return;
    }
    if (object_records[s][k].f_18) {
        if (s == 0 && g_57a8[k].f_19) {
            sw = object_records[1]->frame_gap;
            h = object_records[1]->size;
            for (i = off = 0; i < 4; i++) {
                switch (i) {
                case 0:
                    u = t = 0;
                    break;
                case 1:
                    t = 0x16;
                    u = 0;
                    break;
                case 2:
                    t = 0;
                    u = 0x16;
                    break;
                case 3:
                    u = t = 0x16;
                    break;
                }
                pt.x = (int16_t)(t + off + x) >> c;
                pt.y = (int16_t)(u + off + y) >> c;
                e = g_57a8[k].f_1b[i];
                if (object_records[1][e].f_18 == 0 && g_6038[e] == k) {
                    memdc = CreateCompatibleDC(main_dc);
                    oldbmp = SelectObject(memdc, g_4e94[e]);
                    StretchBlt(hdc, pt.x, pt.y, 0x14 >> c, 0x14 >> c, memdc, sw, sw,
                               h, h, SRCCOPY);
                    SelectObject(memdc, oldbmp);
                    DeleteDC(memdc);
                } else
                    PatBlt(hdc, pt.x, pt.y, 0x14 >> c, 0x14 >> c, BLACKNESS);
            }
            return;
        }
    }
    if (s == 0 && object_records[s][k].f_18 && object_records[s][k].f_51 == 0)
        return;
    off = (int16_t)(0x2b - w8) / 2;
    w8 >>= c;
    pt.x = (int16_t)(off + x) >> c;
    pt.y = (int16_t)(off + y) >> c;
    StretchBlt(hdc, pt.x, pt.y, w8, w8, surface_dcs[bmi], src.x, src.y, h, h, rop);
    if (s == 2)
        SelectObject(hdc, oldbr);
    if (flag) {
        t = SelectObject(hdc, g_5ea8[1]);
        PatBlt(hdc, pt.x, pt.y, w8, w8, 0xa000c9L);
        SelectObject(hdc, t);
    }
}

/* 13:1fc2 */
void spawn_gun_shot(int16_t s, int16_t k)
{
    int16_t i, j, w, cnt;
    int16_t found;

    w = object_records[s][k].world_size;
    if (detail_level > 0) {
        i = cnt = found = 0;
        for (; i < g_0594; i++) {
            if (gun_shots[i].shooter_type == ship_type && gun_shots[i].shooter_idx == main_ship)
                found = 1;
            if (gun_shots[i].z[1][5] == -1)
                cnt++;
        }
        if (!found && cnt < 2)
            return;
    }
    for (i = 0; i < g_0594; i++) {
        if (gun_shots[i].z[1][5] == -1) {
            j = gun_shots[i].f_80 = gun_shots[i].f_7e = gun_shots[i].z[1][5] = 0;
            for (; j < 2; j++) {
                gun_shots[i].pos_y[j / 6][j % 6] = gun_shots[i].pos_x[j / 6][j % 6] = -100;
                gun_shot_to_screen(i, j);
            }
            gun_shots[i].pos_x[0][0] = w / 2 + (heading_vectors[object_records[s][k].heading].x * 8
                                       + object_records[s][k].pos.x);
            gun_shots[i].pos_y[0][0] = w / 2 + (heading_vectors[object_records[s][k].heading].y * 8
                                       + object_records[s][k].pos.y);
            gun_shots[i].shooter_type = s;
            gun_shots[i].shooter_idx = k;
            gun_shots[i].f_84 = gun_shots[i].count = 1;
            gun_shots[i].f_82 = 0;
            gun_shots[i].z[1][2] = heading_vectors[object_records[s][k].heading].x * 3;
            gun_shots[i].z[1][3] = heading_vectors[object_records[s][k].heading].y * 3;
            gun_shots[i].z[1][4] = 20;
            if (g_9320 == 6) {
                gun_shots[i].z[1][4] = 0x24;
                fn_11_5626(i);
            }
            gun_shots[i].z[1][4] = (int32_t)gun_shots[i].z[1][4] * max(HI16(view_size), LO16(view_size))
                             / 1000;
            play_sound_at(3, 0x1e, i, 2);
            return;
        }
    }
}

/* Returns (type << 8) | index of the nearest object [inferred]: first among
 * those ahead of the player's ship (within 3 directions), preferring the
 * one at DS:943e/9440 for 5 s after DS:52d8, else of all types up to
 * g_9324. */
/* Returns (type << 8) | index of the nearest object [inferred]: first among
 * those ahead of the player's ship (within 3 directions), preferring the
 * one at DS:943e/9440 for 5 s after DS:52d8, else of all types up to
 * g_9324. */
/* 13:2206 */
int16_t fn_13_2206(void)
{
    int16_t i, j, bs, bk = 0, bd, d, y, x;
    int16_t dir2, dir, n;
    int16_t ss[20];
    int16_t kk[20];
    POINT p;
    POINT dp;
    DWORD dt;

    dt = now_ms - g_52d8;
    bs = -1;
    bd = 20000;
    dir = object_records[ship_type][main_ship].heading;
    for (i = n = 0; i < g_9146; i++) {
        if (g_507c[i] == ship_type && g_507c[i] == main_ship)
            continue;
        p = object_records[(int)g_507c[i]][(int)g_50e0[i]].screen_pos;
        dp.x = p.x - object_records[ship_type][main_ship].screen_pos.x;
        dp.y = p.y - object_records[ship_type][main_ship].screen_pos.y;
        dir2 = vector_heading(dp.x, dp.y);
        if (dir < 14) {
            if (dir > 2) {
                if (abs_int16(dir - dir2) < 3) {
                ss[n] = g_507c[i];
                kk[n] = g_50e0[i];
                n++;
            }
            } else if ((int16_t)(dir2 - dir) < 3 || dir2 == 15) {
                ss[n] = g_507c[i];
                kk[n] = g_50e0[i];
                n++;
            }
        } else if ((int16_t)(dir - dir2) < 3 || dir2 == 0) {
                ss[n] = g_507c[i];
                kk[n] = g_50e0[i];
                n++;
            }
    }
    if (n) {
        if (dt < 5000) {
            for (i = 0; i < n; i++)
                if (ss[i] == g_943e && kk[i] == g_9440
                    && fn_03_0000(g_943e, g_9440))
                    return (g_943e << 8) | (char)g_9440;
        }
        for (i = 0; i < n; i++) {
            if (fn_03_0000(ss[i], kk[i])) {
                d = map_distance(&y, &x, object_records[ship_type][main_ship].pos,
                               object_records[ss[i]][kk[i]].pos);
                if (d < bd) {
                    bs = ss[i];
                    bk = kk[i];
                    bd = d;
                }
            }
        }
    }
    if (bs > -1)
        return (bs << 8) | (char)bk;
    for (i = 0; i <= ship_type; i++) {
        for (j = 0; j < object_live_counts[i]; j++) {
            if (i == ship_type && j == main_ship)
                continue;
            if (fn_03_0000(i, j)) {
                d = map_distance(&y, &x, object_records[ship_type][main_ship].pos,
                               object_records[i][j].pos);
                if (d < bd) {
                    bs = i;
                    bk = j;
                    bd = d;
                }
            }
        }
    }
    return (bs << 8) | (char)bk;
}

/* Aim child window w's compass at its target and colour it by distance
 * [inferred]. s and k stay unset for w > 2 (as in the game). */
/* 13:24aa */
void fn_13_24aa(int16_t w)
{
    int16_t dx, dy, s = 0, k = 0, d, r;
    POINT pt;

    if (w == 0) {
        if (race_mode)
            return;
        if (LO16(smarts[main_ship].target) == -1)
            return;
        if (!fn_03_0000(LO16(smarts[main_ship].target), HI16(smarts[main_ship].target))
            && fn_13_371c(LO16(smarts[main_ship].target), HI16(smarts[main_ship].target)) != 1) {
            r = fn_13_2206();
            set_target(main_ship, HIBYTE(r), LOBYTE(r));
        }
        s = LO16(smarts[main_ship].target);
        k = HI16(smarts[main_ship].target);
    } else if (w == 1) {
        if (g_6e38[1].f_1a.b == -1)
            return;
        s = g_6e38[1].f_1a.b;
        k = g_6e38[1].f_1a.a;
    } else if (w == 2) {
        s = g_6e38[2].f_1a.b;
        k = g_6e38[2].f_1a.a;
    }
    if (s < 0)
        return;
    if (object_records[s][k].on_screen)
        pt = object_records[s][k].screen_pos;
    else
        pt = world_to_screen(object_records[s][k].pos);
    dx = pt.x - object_records[ship_type][main_ship].screen_pos.x;
    dy = pt.y - object_records[ship_type][main_ship].screen_pos.y;
    g_6e38[w].f_00 = vector_heading(dx, dy) / 2;
    d = (int16_t)sqrt_step((int32_t)dy * dy + (int32_t)dx * dx,
                        (int32_t)(int16_t)(abs_int16(dy) + abs_int16(dx)));
    if (d < 300)
        g_6e38[w].f_0c = PALETTERGB(255, 255, 255);
    else if (d < 480)
        g_6e38[w].f_0c = PALETTERGB(255, 255, 0);
    else if (d < 740)
        g_6e38[w].f_0c = PALETTERGB(0, 255, 0);
    else
        g_6e38[w].f_0c = PALETTERGB(0, 0x72, 0);
    fn_11_3ed8(w);
}

/* Build object k's 16 rotation frames into its sprite DC [inferred]. */
/* 13:4710 */
void fn_13_4710(int16_t k)
{
    HBITMAP bm2, old2, bm1, old1, bm3, old3;
    HDC dc2, dc1, dc3;
    HPALETTE pal = 0;
    int16_t j, size, w, m, off, h;

    play_sound_at(0x6a, ship_type, k, 1);
    size = (int16_t)(32 << display_size) >> 1;
    bm1 = rescale_surface(-1, -1, load_dll_image(0xe6, 0, -1), -1);
    bm2 = make_dll_mask(bm1);
    dc1 = CreateCompatibleDC(main_dc);
    old1 = SelectObject(dc1, bm1);
    if (game_palette)
        pal = SelectPalette(dc1, game_palette, 0);
    dc2 = CreateCompatibleDC(main_dc);
    old2 = SelectObject(dc2, bm2);
    SelectObject(g_3a38[k], g_39c4[k]);
    bm3 = make_dll_mask(g_3b20[k]);
    g_39c4[k] = SelectObject(g_3a38[k], g_3b20[k]);
    dc3 = CreateCompatibleDC(main_dc);
    old3 = SelectObject(dc3, bm3);
    w = object_records[ship_type][k].size;
    h = object_records[ship_type][k].frame_gap;
    m = min(w, size);
    off = max((int16_t)(w - size) / 2, 0);
    BitBlt(dc3, 0, -((int16_t)(9 << display_size) >> 1), w * 16 + h * 17, w + h * 2,
           dc3, 0, 0, SRCAND);
    for (j = 0; j < 16; j++) {
        BitBlt(g_3a38[k], (h + w) * j + h + off, h + off, m, m,
               dc2, (j % 5) * size, 0, SRCAND);
        BitBlt(g_3a38[k], (h + w) * j + h + off, h + off, m, m,
               dc1, (j % 5) * size, 0, SRCPAINT);
        BitBlt(g_3a38[k], (h + w) * j + h, h, w, w,
               dc3, (h + w) * j + h, h, 0x00220326L);
    }
    SelectObject(dc1, old1);
    SelectObject(dc2, old2);
    SelectObject(dc3, old3);
    if (pal)
        SelectPalette(dc1, pal, 0);
    DeleteDC(dc1);
    DeleteDC(dc3);
    DeleteDC(dc2);
    DeleteObject(bm2);
    DeleteObject(bm3);
    DeleteObject(bm1);
}

/* Animate the three explosion surfaces [inferred]. */
/* 13:447a */
void fn_13_447a(void)
{
    int16_t i, s;
    HBITMAP bm2, old2, bm1, old1;
    HDC dc2, dc1;
    HPALETTE pal = 0;
    POINT p;
    int16_t s2;

    for (i = 0; i < 3; i++) {
        if (g_915c[i].f_1a > 0) {
            fn_08_08a6(i);
            g_915c[i].f_00.x += g_915c[i].f_08.x;
            g_915c[i].f_00.y += g_915c[i].f_08.y;
            g_915c[i].f_08.x -= g_915c[i].f_08.x >> 4;
            g_915c[i].f_08.y -= g_915c[i].f_08.y >> 4;
            if (g_915c[i].f_1a == 1) {
                bm1 = rescale_surface(-1, -1, load_dll_image(0xe6, 0, -1), -1);
                bm2 = make_dll_mask(bm1);
                dc1 = CreateCompatibleDC(main_dc);
                old1 = SelectObject(dc1, bm1);
                if (game_palette)
                    pal = SelectPalette(dc1, game_palette, 0);
                dc2 = CreateCompatibleDC(main_dc);
                old2 = SelectObject(dc2, bm2);
                if (!subgame_active)
                    s = (int16_t)(32 << display_size) >> 1;
                else
                    s = (int16_t)((display_size << 6) + 32) / 3;
                BitBlt(g_915c[i].f_0c, 0, 0, s * 5, s, dc2, 0, 0, SRCAND);
                BitBlt(g_915c[i].f_0c, 0, 0, s * 5, s, dc1, 0, 0, SRCPAINT);
                BitBlt(g_915c[i].f_0c, 0, 0, s * 5, s, g_915c[i].f_0e, 0, 0,
                       0x00220326L);
                fn_07_1208();
                SelectObject(dc1, old1);
                SelectObject(dc2, old2);
                if (pal)
                    SelectPalette(dc1, pal, 0);
                DeleteDC(dc1);
                DeleteDC(dc2);
                DeleteObject(bm2);
                DeleteObject(bm1);
            } else if (g_915c[i].f_1a == 0x32 || g_915c[i].f_1a == 0x38
                       || g_915c[i].f_1a == 0x3d || g_915c[i].f_1a == 0x3f
                       || g_915c[i].f_1a == 0x41 || g_915c[i].f_1a == 0x42) {
                p.x = g_915c[i].f_00.x + 0x80;
                p.y = g_915c[i].f_00.y + 0x80;
                fn_07_5d6a(p.x, p.y, 1, rand() % 60 - 30, rand() % 60 - 30);
            }
            g_915c[i].f_1a++;
            if (g_915c[i].f_1a == g_915c[i].f_1c) {
                if (!subgame_active)
                    s2 = (int16_t)(32 << display_size) >> 1;
                else
                    s2 = (int16_t)((display_size << 6) + 32) / 3;
                g_915c[i].f_1a = 0;
                PatBlt(main_dc, g_915c[i].f_04.x, g_915c[i].f_04.y, s2, s2,
                       BLACKNESS);
                fn_10_37d0(i);
            }
        }
    }
}

/* Aftermath of object r being collected by n [inferred]. Compares
 * f_004 with both type and index (as the game does). */
/* 13:3008 */
void ship_collected_aftermath(OBJREF r, int16_t n)
{
    int16_t i, t, k, chance, v;

    t = r.type;
    k = r.idx;
    if ((smarts[n].f_052 == 9 || smarts[n].f_052 == 12)
        && smarts[n].f_054 == t && smarts[n].f_056 == k) {
        show_ship_message(smarts[n].f_058, ship_type, n, 0x20);
        smarts[n].f_052 = 0;
        smarts[n].f_094 = now_ms;
        for (i = 0; i <= last_smart; i++) {
            if (i != n && smarts[i].f_006 == t && smarts[i].f_006 == k
                && smarts[i].f_036 == 2 && object_records[ship_type][i].f_18 == 0
                && smarts[i].flag) {
                show_ship_message(n, ship_type, i, 0x49);
                change_relations(i, smarts[n].f_058, -5, -20, 0, -1);
                show_ship_message(smarts[n].f_058, ship_type, i, 0x4a);
                fn_04_5e8e(i, n, 0x5a, 2);
            }
        }
    } else {
        for (i = 0; i <= last_smart; i++) {
            if (i != n && smarts[i].goal.a == t && smarts[i].f_038 == 2
                && smarts[i].goal.b == k && object_records[ship_type][i].f_18 == 0
                && smarts[i].flag) {
                if (ship_classes[smarts[i].cls].team == 7 && t == 6
                    && i == main_ship)
                    report_crime(n, 4);
                else if (smarts[i].f_148 == t && smarts[i].f_149 == k
                         && (t == 0 || t == 11)) {
                    show_ship_message(n, ship_type, i, 0x49);
                    if (t == 4)
                        v = 0x32;
                    else
                        v = 0x5a;
                    fn_04_5e8e(i, n, v, 2);
                }
            }
        }
    }
    if (n != main_ship && smarts[n].resources > 350 && (int16_t)(detail_level + 3) > last_smart
        && ship_classes[smarts[n].cls].team != 3 && (int16_t)(g_0992 + 20) < g_932a) {
        chance = (int16_t)(smarts[n].resources - 200) / 50
                 + team_relations[3][ship_classes[smarts[n].cls].team] / -100
                 - last_smart / 2 + g_9334 / 2 + 2;
        if (smarts[n].system_pct[0] < 40)
            chance++;
        if (rand() % 30 < chance && g_9334 > 0) {
            for (i = 0; i <= last_smart; i++)
                if (!smarts[i].flag || ship_classes[smarts[i].cls].team == 0
                    || !smarts[i].f_0cd)
                    fn_13_adbe(n, 3, 0x69);
        }
    }
}

/* Change the relations after object a did something (c to the class
 * table, d to the per-object table) to object b; e: let bystanders react
 * [inferred]. */
/* 13:2714 */
void change_relations(int16_t a, int16_t b, int16_t c, int16_t d, int16_t e, int16_t f)
{
    int16_t j, ca, cb, cj, i, div;

    if (g_9320 == 7)
        return;
    if (f == 2)
        e = 0;
    ca = ship_classes[smarts[a].cls].team;
    cb = ship_classes[smarts[b].cls].team;
    if (abs_int16(c) > 1
        && (team_relations[ca][cb] < -300 || team_relations[ca][cb] > 300
            || team_relations[cb][ca] < -300 || team_relations[cb][ca] > 300))
        c /= 2;
    if (abs_int16(c) > 1
        && (team_relations[ca][cb] < -450 || team_relations[ca][cb] > 450
            || team_relations[cb][ca] < -450 || team_relations[cb][ca] > 450))
        c /= 3;
    if (team_relations[ca][cb] < -800 || team_relations[ca][cb] > 800
        || team_relations[cb][ca] < -800 || team_relations[cb][ca] > 800)
        c = 0;
    if (a == main_ship || b == main_ship)
        i = 1;
    if (b == a)
        return;
    if (d < 0) {
        if (smarts[a].f_038 == 4 && smarts[a].goal.b == b) {
            d <<= 1;
            c <<= 1;
        }
        d += (int16_t)((3 - smarts[a].enemy_attitude) * d * 10) / 100;
    } else
        d += (int16_t)((3 - smarts[b].friend_attitude) * d * 10) / 100;
    if (cb != ca) {
        if (c < 0 && smarts[b].f_054 == ship_type && smarts[b].f_056 == a
            && smarts[b].f_052 >= 2 && smarts[b].f_052 <= 4) {
            team_relations[ca][cb] += c / 2;
            team_relations[cb][ca] += c / 6;
            fn_13_2da4(ca, cb, c / 2);
            fn_13_2da4(cb, ca, c / 6);
        } else if ((int16_t)(team_relations[ca][cb] * c) > 0) {
            team_relations[ca][cb] += c / 2;
            team_relations[cb][ca] += c / 6;
            fn_13_2da4(ca, cb, c / 2);
            fn_13_2da4(cb, ca, c / 6);
        } else {
            team_relations[ca][cb] += c;
            team_relations[cb][ca] += c / 3;
            fn_13_2da4(ca, cb, c);
            fn_13_2da4(cb, ca, c / 3);
        }
    }
    if (d < 0 && smarts[b].f_054 == ship_type && smarts[b].f_056 == a
        && smarts[b].f_052 >= 2 && smarts[b].f_052 <= 4) {
        smarts[a].relations[b] += d / 2;
        fn_13_2e60(a, b, f);
        smarts[b].relations[a] += d / 8;
        fn_13_2db8(a, b, d / 2, f);
        fn_13_2db8(b, a, d / 8, f);
    } else if ((int16_t)(attitude_to(a, b) * d) > 0) {
        smarts[a].relations[b] += (int16_t)(d * 2) / 3;
        fn_13_2e60(a, b, f);
        smarts[b].relations[a] += d / 4;
        fn_13_2db8(a, b, d / 3, f);
        fn_13_2db8(b, a, d / 12, f);
    } else {
        smarts[a].relations[b] += d;
        fn_13_2e60(a, b, f);
        smarts[b].relations[a] += d / 3;
        fn_13_2db8(a, b, d, f);
        fn_13_2db8(b, a, d / 4, f);
    }
    if (e) {
        for (i = 0; i <= last_smart; i++) {
            if (i != a && i != b && !object_records[ship_type][i].f_18
                && smarts[i].flag) {
                j = i;
                cj = ship_classes[smarts[i].cls].team;
                if (abs_int16(team_relations[cj][cb]) < 350) {
                    if (attitude_to(i, a) < -100) {
                        if (smarts[a].goal.a == ship_type && smarts[a].goal.b == i
                            && smarts[a].f_038 == 1 && smarts[b].f_038 == 1
                            && smarts[b].goal.a == ship_type
                            && smarts[b].goal.b == a) {
                            div = 3;
                            show_ship_message(b, ship_type, i, 0x51);
                        } else
                            div = 11;
                        if (cj != cb) {
                            team_relations[cj][cb] -= (int16_t)(c * 3) / div;
                            fn_13_2da4(ca, cb, -((int16_t)(c * 3) / div));
                        }
                        smarts[j].relations[b] -= (int16_t)(d * 3) / div;
                        fn_13_2db8(j, b, -((int16_t)(d * 3) / div), 20);
                        if (((smarts[a].goal.a == ship_type && smarts[a].goal.b == j
                              && smarts[a].f_038 == 1)
                             || (smarts[j].goal.a == ship_type
                                 && smarts[j].goal.b == a
                                 && smarts[j].f_038 == 1))
                            && d < 0)
                            fn_13_2e60(j, b, 6);
                    } else if (attitude_to(j, a) > 100) {
                        if (cj != cb) {
                            team_relations[cj][cb] += c / 4;
                            fn_13_2da4(ca, cb, c / 4);
                        }
                        smarts[j].relations[b] += d / 4;
                        fn_13_2db8(j, b, d / 4, 20);
                        if ((cj == ca || attitude_to(j, a) > 180) && d < 0)
                            fn_13_2e60(j, b, 3);
                    }
                    if (smarts[j].relations[b] > 200)
                        smarts[j].relations[b] = 200;
                    if (smarts[j].relations[b] < -200)
                        smarts[j].relations[b] = -200;
                }
            }
        }
    }
    if (smarts[a].relations[b] > 200)
        smarts[a].relations[b] = 200;
    if (smarts[a].relations[b] < -200)
        smarts[a].relations[b] = -200;
    if (smarts[b].relations[a] > 200)
        smarts[b].relations[a] = 200;
    if (smarts[b].relations[a] < -200)
        smarts[b].relations[a] = -200;
    if (b == main_ship && HI16(smarts[main_ship].target) == a && info_mode == 2)
        PostMessage(info_window_210, WM_PAINT, 0, 0L);
}

/* Nearest target for object n of list type [inferred]: (type << 8) | index,
 * or -1. */
/* 13:1076 */
int16_t fn_13_1076(int16_t type, int16_t n)
{
    int16_t bt, bk, best, py, px, d, ex = 0, ey = 0, ek = 0;
    int16_t i;
    int16_t t, k, ok;
    int32_t dx, dy, ly, lx, r;

    if (type == ship_type) {
        ex = smarts[n].goal.a;
        ey = smarts[n].goal.b;
        ek = smarts[n].f_038;
    } else if (type == 6) {
        ex = g_6670[n + 4].f_00.x;
        ey = g_6670[n + 4].f_00.y;
        ek = 2;
    }
    bt = -1;
    best = 20000;
    for (i = 0; i < (int16_t)(g_9318 + g_9146); i++) {
        if (i < g_9146) {
            t = g_507c[i];
            k = g_50e0[i];
        } else {
            t = 12;
            k = (i - g_9146) * 2 + 1;
        }
        ok = 1;
        if ((t == type && k == n) || t == 2 || t == 9 || t == 4
            || (ek == 2 && t == ex && k == ey) || (ek == 2 && t == 0))
            ok = 0;
        if (ok) {
            d = map_distance(&py, &px, object_records[type][n].pos, object_records[t][k].pos);
            if (d < 300 && d > 0) {
                dx = (int16_t)(object_records[type][n].vx - object_records[t][k].vx);
                dy = (int16_t)(object_records[type][n].vy - object_records[t][k].vy);
                approx_hypot(dx, dy);
                ly = py;
                lx = px;
                r = (lx * dy + ly * dx) / d;
                if (r > 0) {
                    d -= r * 3 / 2;
                    if (d < best) {
                        if (d < 60 || (t == 8 && (int16_t)(g_9318 * 2) > k && d < 120)) {
                            if (g_9320 != 6 || g_9eb5 || t != 8) {
                                best = d;
                                bt = t;
                                bk = k;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bt != -1)
        return (bt << 8) | (char)bk;
    return -1;
}

/* Combat rating of object n into f_0d6 [inferred]. */
/* 13:33d6 */
void compute_strength(int16_t n)
{
    int16_t i, v6, v8, va, v10, v14;

    v10 = ship_classes[smarts[n].cls].fuel_max / 20;
    if (smarts[n].pilot != -1) {
        v6 = (int16_t)(ship_classes[smarts[n].cls].gun_armor * 100) / (20 - 3 * pilots[smarts[n].pilot].gun_armor)
           + (int16_t)(ship_classes[smarts[n].cls].thrust_armor * 80) / (20 - 3 * pilots[smarts[n].pilot].thrust_armor)
           + (int16_t)(ship_classes[smarts[n].cls].engine_armor * 80) / (20 - 3 * pilots[smarts[n].pilot].engine_armor);
        if (ship_classes[smarts[n].cls].f_28 != -1) {
            v6 += (int16_t)(ship_classes[smarts[n].cls].wing_armor * 100) / (20 - 3 * pilots[smarts[n].pilot].wing_armor);
            v6 /= 16;
        } else
            v6 /= 12;
    } else
        v6 = ship_classes[smarts[n].cls].engine_armor;
    v6 = max((int16_t)((int32_t)(int16_t)(object_records[ship_type][n].mass + v10) * v6 / 86), 1);
    v14 = smarts[n].thrust;
    if (smarts[n].pilot != -1)
        v14 = (int32_t)v14 * ((pilots[smarts[n].pilot].thrust_powerup + 10) * 10) / 100;
    va = ((int16_t)((v14 * 2 - smarts[n].drag) * 10) / (int16_t)(object_records[ship_type][n].mass + v10)
          - smarts[n].f_014 / 10) * 2;
    v8 = 0;
    for (i = 1; i < smarts[n].weapon_count; i++)
        v8 += g_1332[(int)smarts[n].weapon[i]] / ((int16_t)(i + 1) / 2);
    if (!ship_classes[smarts[n].cls].has_repair)
        v6 = (int16_t)(v6 * 3) / 4;
    if (ship_classes[smarts[n].cls].has_cloak)
        v6 = (int16_t)(v6 * 6) / 5;
    if (ship_classes[smarts[n].cls].has_shield)
        v6 = (int16_t)(v6 * 6) / 5;
    if (!ship_classes[smarts[n].cls].f_42)
        va = (int16_t)(va * 5) / 6;
    va = (int16_t)(va * 5) / 6;
    v6 = (int16_t)(v6 * 6) / 5;
    if ((int16_t)(v6 * 5) < va)
        va = v6 * 5;
    if ((int16_t)(va * 5) < v6)
        v6 = va * 5;
    smarts[n].strength = min((int32_t)(smarts[n].system_pct[0] / 2 + 50) * (int16_t)(va + v8 + v6), 0x7fbcL);
}

/* Spawn a list-5 object next to object n of list type [inferred: k 4/5
 * picks its f_044; t > 24 picks event 0x1b over 0x19]. Note the g_5eac
 * loop stores the same two slots five times (sic). */
/* 13:1318 */
void fn_13_1318(int16_t type, int16_t n, int16_t t, int16_t k)
{
    int16_t i, j, ok, done;

    ok = 0;
    if (type == ship_type) {
        for (j = 1; j < smarts[n].weapon_count; j++)
            if (smarts[n].weapon[j] == k) {
                if (smarts[n].fuel > 40) {
                    smarts[n].fuel = max((int16_t)(smarts[n].fuel - weapon_types[(int)smarts[n].weapon[j]].fuel_cost), 0);
                    ok = 1;
                }
                break;
            }
    } else
        ok = 1;
    if (!ok)
        return;
    if (object_records[type][n].on_screen == 0 || (int16_t)((detail_level + 2) * 2) <= object_live_counts[5])
        return;
    i = -1;
    done = 0;
    do {
        i++;
        if (object_counts[5] <= i) {
            object_counts[5] = i + 1;
            GlobalUnlock(object_record_handles[5]);
            object_record_handles[5] = GlobalReAlloc(object_record_handles[5], (int32_t)max(object_counts[5], 1) * (int32_t)sizeof *object_records[0], GHND);
            object_records[5] = (REC_70 *)GlobalLock(object_record_handles[5]);
            object_records[5][i].mass = 120;
            object_records[5][i].hit_sound = 100;
            object_records[5][i].radar_color = 0xff;
            object_records[5][i].draw_radar = draw_radar_dot;
            object_records[5][i].on_damage = fn_07_570a;
            object_records[5][i].f_53 = 0;
            object_records[5][i].f_54 = 0;
            object_records[5][i].tether_type = -1;
            object_records[5][i].src_y = object_records[5][i].frame_gap;
            object_records[5][i].dissolve_state = 0;
            g_5a4c[i].f_00 = -1;
            object_live_counts[5] = i + 1;
        }
        if (g_5a4c[i].f_00 == -1) {
            done = 1;
            g_5a4c[i].f_10 = g_5a4c[i].f_00 = 0;
            g_5a4c[i].f_08 = type;
            g_5a4c[i].f_0a = n;
            if (k == 4)
                object_records[5][i].mass = 200;
            else if (k == 5)
                object_records[5][i].mass = 120;
            object_records[5][i].f_18 = 0;
            g_5a4c[i].f_12 = 0;
            object_records[5][i].dissolve_state = 0;
            for (j = 0; j < 5; j++)
                g_5eac[i][6] = g_5eac[i][0] = -100;
            g_5a4c[i].f_04 = type;
            g_5a4c[i].f_06 = n;
            object_records[5][i].vx = heading_vectors[object_records[type][n].heading].x * 6;
            object_records[5][i].vy = heading_vectors[object_records[type][n].heading].y * 6;
            object_records[5][i].pos.x = heading_vectors[object_records[type][n].heading].x
                * (object_records[type][n].world_size / 32 + 6) + object_records[type][n].world_size / 2
                + object_records[type][n].pos.x - 32;
            object_records[5][i].pos.y = heading_vectors[object_records[type][n].heading].y
                * (object_records[type][n].world_size / 32 + 6) + object_records[type][n].world_size / 2
                + object_records[type][n].pos.y - 32;
            g_5a4c[i].f_02 = t;
            object_records[5][i].vx += object_records[type][n].vx;
            object_records[5][i].vy += object_records[type][n].vy;
            if (type == ship_type && n == main_ship)
                play_sound(0x69);
            if (t > 24)
                play_sound_at(0x1b, 5, i, 1);
            else
                play_sound_at(0x19, 5, i, 1);
            break;
        }
    } while (!done);
    trim_live_count(5);
}

/* Steps of the g_9e49 docking sequence for object n against list 7
 * object 0 (g_1e14) [inferred]. The POINTs a, b are computed and unused
 * (sic). */
/* 13:3748 */
void fn_13_3748(int16_t n)
{
    int16_t d, dy, dx, h, w;
    POINT b, a;

    if (g_9e49 == 3) {
        if (!smarts[ambulance_ship].flag)
            g_9e5b = smarts[ambulance_ship].flag;
        smarts[ambulance_ship].flag = 1;
        a = object_records[ship_type][n].pos;
        b = object_records[7]->pos;
        h = object_records[7]->world_size;
        b.x += h >> 1;
        b.y += h >> 1;
        w = object_records[ship_type][n].world_size;
        a.x += w >> 1;
        a.y += w >> 1;
        d = map_distance(&dy, &dx, object_records[ship_type][n].pos, object_records[7]->pos);
        if (g_9e5b == 0) {
            object_records[ship_type][n].f_26 = 1;
            if (smarts[n].f_016 < 1) {
                object_records[ship_type][n].heading = fn_13_100c(n, object_records[ship_type][n].heading);
                fn_13_6716(n);
                smarts[n].f_016 = 1;
            } else
                smarts[n].f_016--;
        }
        if (d < 5) {
            object_records[ship_type][n].vx = 0;
            object_records[ship_type][n].vy = 0;
            free_object_mem_dc(ship_type, ambulance_ship);
            free_object_mem_dc(7, 0);
            VIEW(struct __attribute__((packed)) {
        int16_t f_00;
        int16_t f_02;
    }, g_9e41.f_00, 0).f_00 = -1;
            VIEW(struct __attribute__((packed)) {
        int16_t f_00;
        int16_t f_02;
    }, g_9e41.f_00, 0).f_02 = 50;
            g_9e45 = 5;
            play_sound_at(0x23, 7, g_9e4f = 0, 1);
            g_9e49 = 4;
            g_6e10 = now_ms + 1100;
            object_records[ship_type][n].pos.x = object_records[7]->pos.x + 2;
        } else {
            object_records[7]->heading = g_9e45;
            draw_scaled_object(ship_type, n, 7, 0, d + 50, g_9e53 + 50);
            object_records[ship_type][n].vx = (int16_t)(dy * 70) / d;
            object_records[ship_type][n].vy = (int16_t)(dx * 70) / d;
            move_object((char)n | (ship_type << 8), 1);
        }
    }
    if (g_9e49 == 6 && object_records[7]->dissolve_state == 0) {
        if (g_9e47 == 15) {
            a = object_records[ship_type][n].pos;
            b = object_records[7]->pos;
            h = object_records[7]->world_size;
            b.x += h >> 1;
            b.y += h >> 1;
            w = object_records[ship_type][n].world_size;
            a.x += w >> 1;
            a.y += w >> 1;
            d = map_distance(&dy, &dx, object_records[ship_type][n].pos, object_records[7]->pos);
            if (dy == 0 && dx == 0) {
                dy = -10;
                d = 10;
            }
            if (d > g_9e53 || !smarts[ambulance_ship].flag) {
                play_sound_at(0x23, 7, 0, 1);
                free_object_mem_dc(ship_type, ambulance_ship);
                free_object_mem_dc(7, 0);
                VIEW(struct __attribute__((packed)) {
        int16_t f_00;
        int16_t f_02;
    }, g_9e41.f_00, 0).f_02 = 50;
                g_9e4f = 0;
                VIEW(struct __attribute__((packed)) {
        int16_t f_00;
        int16_t f_02;
    }, g_9e41.f_00, 0).f_00 = -1;
                trim_live_count(7);
                g_9e49 = 8;
                smarts[ambulance_ship].f_147 = 0;
            } else if (d) {
                object_records[7]->heading = g_9e45;
                draw_scaled_object(ship_type, n, 7, 0, min(d, g_9e53) + 50, g_9e53 + 50);
                object_records[ship_type][n].vx = (int16_t)(dy * -50) / d;
                object_records[ship_type][n].vy = (int16_t)(dx * -50) / d;
                object_records[ship_type][n].heading = vector_heading(object_records[ship_type][n].vx,
                                                     object_records[ship_type][n].vy);
                move_object((char)n | (ship_type << 8), 1);
            }
        } else if (g_9e47 == 2)
            play_sound_at(0x23, 7, 0, 1);
        else if (g_9e47 == 14) {
            if (ambulance_ship == main_ship)
                play_sound(0x6e);
            play_sound_at(0x1c, 7, 0, 1);
        }
    }
}

/* Object n touches (collects) object r: pickups, rescued ships, cargo
 * [inferred]. r is read as a WORD (HIBYTE/LOBYTE load order) and passed
 * on as the OBJREF it is; the cast is only for the matching load order. */
/* 13:16ac */
void fn_13_16ac(int16_t n, WORD r)
{
    int16_t j, m, t, k, bt, bi, y, x, d, best, i;
    char buf[40];

    t = HIBYTE(r);
    k = LOBYTE(r);
    if (!object_records[t][k].f_53)
        return;
    if (n == ambulance_ship && g_9e49 >= 1 && g_9e49 <= 6)
        return;
    if (!smarts[n].flag && (t != 11 || g_8560[k].f_0a != n)) {
        fn_08_45e0(ship_type, n, 1);
        return;
    }
    if (smarts[n].shielded || smarts[n].cloaked)
        return;
    if (t == 0 && object_records[0][k].f_2f < 0)
        return;
    PatBlt(main_dc, object_records[t][k].screen_pos.x, object_records[t][k].screen_pos.y,
           object_records[t][k].size, object_records[t][k].size, BLACKNESS);
    fn_13_6716(n);
    fn_08_7d70(&object_records[t][k].vx, &object_records[t][k].vy,
               &object_records[ship_type][n].vx, &object_records[ship_type][n].vy,
               &object_records[t][k].screen_pos.x, &object_records[t][k].screen_pos.y,
               &object_records[ship_type][n].screen_pos.x, &object_records[ship_type][n].screen_pos.y,
               object_records[t][k].size, object_records[ship_type][n].size);
    smarts[main_ship].f_156 = now_ms - 1;
    if (t == 0) {
        if (!object_records[t][k].f_51 && ship_classes[smarts[n].cls].f_42) {
            object_records[t][k].f_18 = 1;
            object_records[t][k].f_51 = 11;
            object_records[t][k].f_48 = n;
            ship_collected_aftermath(*(OBJREF *)&r, n);
            if (g_9320 == 6 && fn_04_8d3a() != n) {
                report_crime(n, 8);
                for (i = 0; i < 2; i++)
                    if (fn_04_8d3a() >= 0) change_relations(fn_04_8d3a(), n, -50, -80, 1, 2);
            }
            count_icon(k, 1);
            fn_07_3a42(k);
            fn_13_4eec(n, 0x23);
            if (object_records[t][k].f_53 == 2) {
                smarts[n].resources = (int16_t)(smarts[n].resources - 100) < 0
                                  ? 0 : smarts[n].resources - 100;
                show_ship_message(n, 7, 0, 0x48);
                if (n == main_ship && play_mode < 2) {
                    if (flow_interactive && !play_mode) {
                        flow_interactive = 0;
                        play_mode = 2;
                    } else if (flow_interactive && play_mode) {
                        flow_interactive = 0;
                        play_mode = 3;
                    } else if (!flow_interactive && play_mode)
                        play_mode = 4;
                    if (play_mode > 2) {
                        LoadString(lang_module, 0x6a4, buf, 40);
                        lstrcpy(g_8630, buf);
                        LoadString(lang_module, 0x6a5, buf, 40);
                        lstrcat(g_8630, buf);
                        g_058c = 1;
                        g_05c0 = now_ms + 1200;
                    }
                }
                smarts[n].f_094 = now_ms + 15000;
                g_8690 = now_ms + 7500;
                bt = -1;
                best = 20000;
                for (i = 0; i < ship_type; i++) {
                    if (i == 3 || i == 8 || i == 9) {
                        for (m = 0; m < object_live_counts[i]; m++) {
                            if ((i != 8 || g_3d50[m].f_1c == 2)
                                && object_records[i][m].f_18 == 0) {
                                d = map_distance(&y, &x, object_records[ship_type][n].pos,
                                               object_records[i][m].pos);
                                if (d < best) {
                                    best = d;
                                    bt = i;
                                    bi = m;
                                }
                            }
                        }
                    }
                }
                if (bt != -1) {
                    smarts[n].goal.a = smarts[n].f_006 = bt;
                    smarts[n].goal.b = smarts[n].f_008 = bi;
                    smarts[n].f_03c = smarts[n].f_03a = smarts[n].f_038
                        = smarts[n].f_036 = 2;
                }
                return;
            }
            g_9604 = (int16_t)(object_records[t][k].damage * -90) / 210 + 100;
            if (g_9604 < 0) {
                g_9498++;
                g_9604 = 50;
            }
            smarts[n].resources += g_9604;
            smarts[n].captured++;
            if (n != main_ship && ship_classes[smarts[n].cls].team == ship_classes[smarts[main_ship].cls].team) {
                show_ship_message(main_ship, ship_type, n, 0x6f);
                game_score += 1000;
                g_5078 += 1000;
            }
            for (j = g_9602 = 0; j < object_live_counts[2]; j++) {
                if (object_records[2][j].f_18 == 0 && g_52ec[j].f_18.a == 0
                    && g_52ec[j].f_18.b == k) {
                    g_52ec[j].f_18.a = ship_type;
                    g_52ec[j].f_18.b = n;
                    g_9602++;
                }
            }
            if (g_9602) {
                update_main_menu();
                play_sound(0x69);
            }
            if ((!g_9602 && !object_records[t][k].f_54) || g_9320 == 6)
                play_sound_at(0x23, t, k, 1);
            else if (g_9602 < 2)
                play_sound_at(0x26, t, k, 1);
            else
                play_sound_at(0x66, t, k, 1);
            show_ship_message(n, 7, 0, 0x55);
            if (n == main_ship) {
                game_score += (int16_t)((g_9602 + 4) * 1000);
                g_5078 += (int16_t)((g_9602 + 4) * 1000);
            }
        }
    }
    if (t == 4 && !smarts[n].shielded && !object_records[t][k].f_51) {
        object_records[t][k].f_18 = 1;
        object_records[t][k].f_48 = n;
        smarts[n].fuel = min(ship_classes[smarts[n].cls].fuel_max,
                              (int16_t)(smarts[n].fuel + 250));
        fn_13_4eec(n, 0x1e);
        play_sound_at(0x71, ship_type, n, 1);
        object_records[t][k].f_51 = 10;
        ship_collected_aftermath(*(OBJREF *)&r, n);
        fn_12_0e5c(k);
        g_698c = now_ms + 10000;
    }
    if ((t == 11 || t == 6) && !smarts[n].shielded && !object_records[t][k].f_51
        && (t == 6 || g_8560[k].f_0a != n || smarts[n].flag)) {
        object_records[t][k].f_51 = 10;
        object_records[t][k].f_18 = 1;
        object_records[t][k].f_48 = n;
        if (t == 11 && g_8560[k].f_00 == 2) {
            g_1318 = 1;
            object_records[14][main_ship].f_54 = 0;
            if (g_94b2)
                g_913e = 1;
            show_ship_message(main_ship, 7, 0, 0xb5);
        }
        if (t == 11 && g_8560[k].f_00 == 1) {
            g_9604 = g_8560[k].f_02;
            smarts[n].resources += g_9604;
            show_ship_message(n, 7, 0, 0x56);
            for (m = 1; m < 10; m++) {
                if (g_8560[k].f_0c[m] == -1)
                    continue;
                for (i = 1; i < smarts[n].weapon_count; i++) {
                    if (g_8560[k].f_0c[m] == smarts[n].weapon[i]) {
                        smarts[n].ammo[i] = min((int16_t)(smarts[n].ammo[i]
                                                 + g_8560[k].f_20[m]), 100);
                        g_8560[k].f_0c[m] = -1;
                        break;
                    }
                }
                if (g_8560[k].f_0c[m] != -1) {
                    give_weapon(n, g_8560[k].f_0c[m]);
                    smarts[n].ammo[smarts[n].weapon_count - 1] = g_8560[k].f_20[m];
                }
            }
        }
        if (t == 6 && weapon_types[g_6670[k + 4].f_04.x].f_4a) {
            object_records[ship_type][n].f_26 = 1;
            smarts[n].f_0e2 = 1;
            smarts[n].f_084 = now_ms + 1200;
            smarts[n].fuel = min(ship_classes[smarts[n].cls].fuel_max,
                                  (int16_t)(smarts[n].fuel + 20));
        }
        if (t == 11)
            play_sound_at(0x26, t, k, 1);
        else if (t == 6 && weapon_types[g_6670[k + 4].f_04.x].f_2c == 6)
            play_sound_at(0x23, ship_type, n, 1);
        else if (t == 6)
            play_sound_at(0x71, ship_type, n, 1);
        ship_collected_aftermath(*(OBJREF *)&r, n);
        fn_13_4eec(n, 0x32);
        fn_12_129e(t, k);
        if (ship_classes[smarts[n].cls].team != 7 && t == 11 && g_8560[k].f_00 == 1 && !in_demons_gate)
            report_crime(n, 2);
    }
    if (n == main_ship && flow_interactive && play_mode)
        smarts[main_ship].f_052 = 7;
}
