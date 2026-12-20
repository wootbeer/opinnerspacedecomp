/* INSPACE.EXE segment 11 (selector 1050). */
#include "game.h"

int theme_bevel(HDC dc, int c, int l, int t, int r, int b);

COLORREF theme_hud_line(void);

HBRUSH theme_hud_face_brush(void);

/* inspace.h declares g_1e4c as long; here it is used as a far pointer. */
                                              
                                         

/* inspace.h declares g_05a0 as long; here it is two ints (world width and
 * height [inferred]). */
                                       
                                    

/* 0xad-byte records; lowest field seen at DS:96ea (seg04.c bases them at
 * 96f0) [inferred]. */

                                          

#define SC(n) ((n) << display_size >> 1)

/* Redraw the four system status lights of the player's ship and play the
 * damage/repair messages [inferred]. */
/* 11:05fe */
void fn_11_05fe(int16_t a)
{
    int16_t i;
    int16_t st;
    HDC dc;
    HBITMAP oldbmp;
    HBRUSH oldbrush;
    HPALETTE oldpal = 0;
    int16_t said;

    if (g_934e < 4)
        said = 1;
    else
        said = 0;
    for (i = 0; i < 4; i++) {
        if (VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i] == -1)
            st = 42;
        else if (smarts[main_ship].system_pct[i] > 75)
            st = 0;
        else if (smarts[main_ship].system_pct[i] > 50)
            st = 1;
        else if (smarts[main_ship].system_pct[i] > 25)
            st = 2;
        else if (smarts[main_ship].system_pct[i] > 0)
            st = 30;
        else
            st = 42;
        if (st != g_0aa2[i]) {
            if (st > g_0aa2[i]) {
                if (st == 30 && i == 0) {
                    if (!said) {
                        said = 1;
                        show_ship_message(main_ship, 7, 0, 10);
                    }
                } else if (st == 42) {
                    switch (i) {
                    case 1:
                        if (!said)
                            show_ship_message(main_ship, 7, 0, 11);
                        break;
                    case 2:
                        if (!said)
                            show_ship_message(main_ship, 7, 0, 12);
                        break;
                    }
                }
                switch (st) {       /* empty cases kept from the original */
                case 2:
                    break;
                case 30:
                    break;
                case 42:
                    break;
                }
            } else if (g_951a == 0 && ambulance_ship != main_ship) {
                switch (st) {
                default:
                    break;
                case 0:
                    switch (i) {
                    case 1:
                        if (!said)
                            show_ship_message(main_ship, 7, 0, 0x52);
                        break;
                    case 2:
                        if (!said)
                            show_ship_message(main_ship, 7, 0, 0x53);
                        break;
                    }
                }
            }
        }
        if (a || st == 30 || g_0aa2[i] != st) {
            g_0aa2[i] = st;
            if (st == 30) {
                if (g_93fe)
                    st = 2;
                else
                    st = 42;
            }
            if (st == 42) {
                oldbrush = SelectObject(main_dc, theme_hud_face_brush());
                PatBlt(main_dc, g_93c0 + 6, g_8e5a + i * 14 + 30, 27, 6, PATCOPY);
                SelectObject(main_dc, oldbrush);
            } else {
                dc = CreateCompatibleDC(main_dc);
                oldbmp = SelectObject(dc, g_5030[2]);
                if (game_palette)
                    oldpal = SelectPalette(dc, game_palette, 0);
                BitBlt(main_dc, g_93c0 + 6, g_8e5a + i * 14 + 30, 27, 6, dc,
                       0, st * 6, SRCCOPY);
                SelectObject(dc, oldbmp);
                if (oldpal)
                    SelectPalette(dc, oldpal, 0);
                DeleteDC(dc);
            }
        }
    }
}

/* Fire the ship's weapon n: checks the reload time and aim, then fills a
 * free 0x94-byte shot record [inferred]. */
/* 11:4e0a */
void fn_11_4e0a(int16_t n)
{
    int16_t i;
    int16_t k;
    int16_t j;
    int16_t t;
    int16_t facing;
    int16_t ang;
    int16_t cnt;
    int32_t ldx;
    int32_t ldy;
    int32_t len;
    int16_t ok;
    int16_t flag;
    int16_t found;
    POINT from;
    POINT to;

    g_0594 = 7;
    if (n == ambulance_ship && g_9e49 >= 3 && g_9e49 <= 6 && subgame_active == 0)
        return;
    if (smarts[n].system_pct[1] == 0)
        return;
    if ((smarts[n].f_08c != 0 && smarts[n].f_08c + smarts[n].f_0a0 > frame_count)
        || smarts[n].f_0a0 + 5 > frame_count)
        return;
    if (object_records[ship_type][n].on_screen == 0 && smarts[n].goal.a != 0
        && smarts[n].goal.a != 9 && smarts[n].goal.a != ship_type)
        return;
    if (n != main_ship || play_mode != 0) {
        if (object_records[ship_type][n].on_screen == 0)
            from = world_to_screen(object_records[ship_type][n].pos);
        else
            from = object_records[ship_type][n].screen_pos;
        if (object_records[smarts[n].goal.a][smarts[n].goal.b].on_screen == 0)
            to = world_to_screen(object_records[smarts[n].goal.a][smarts[n].goal.b].pos);
        else
            to = object_records[smarts[n].goal.a][smarts[n].goal.b].screen_pos;
        ang = vector_heading(to.x - from.x, to.y - from.y);
        facing = object_records[ship_type][n].heading;
        if (smarts[n].goal.a == ship_type && smarts[smarts[n].goal.b].cloaked != 0)
            ang = facing;
        if (ang != facing)
            return;
        fn_11_5ab6(n, 5);
    }
    if (n == main_ship)
        g_8e28 = now_ms;
    ok = 1;
    found = flag = 0;
    cnt = 0;
    for (i = 0; i < g_0594; i++) {
        if (gun_shots[i].z[1][5] == -1)
            cnt++;
        else if (gun_shots[i].shooter_type == ship_type && gun_shots[i].shooter_idx == n) {
            flag = 1;
            if (LO16(view_size) / (int16_t)((g_0594 - 2) * 10) >= gun_shots[i].z[1][5]) {
                ok = 0;
                break;
            }
        }
        if (gun_shots[i].shooter_type == ship_type && gun_shots[i].shooter_idx == main_ship)
            found = 1;
    }
    if (cnt < 2 && found == 0 && n != main_ship)
        return;
    if (ok == 0)
        return;
    smarts[n].f_0cc = max((int16_t)(7 - g_9000 * 2 - g_9334), 1);
    smarts[n].f_0a0 = frame_count;
    smarts[n].last_seen_pos = object_records[ship_type][n].pos;
    smarts[n].last_seen_ms = now_ms;
    if (n == main_ship && play_mode != 0)
        fn_07_1208();
    for (i = 0; i < g_0594; i++) {
        if (gun_shots[i].z[1][5] == -1) {
            k = gun_shots[i].f_80 = gun_shots[i].f_7e = gun_shots[i].z[1][5] = 0;
            for (; k < g_0594; k++)
                for (j = 0; j < smarts[n].f_024; j++) {
                    (&gun_shots[i].pos_x[j][0])[k] = -100;
                    (&gun_shots[i].pos_y[j][0])[k] = -100;
                    gun_shot_to_screen(i, k);
                }
            gun_shots[i].pos_x[0][0] = gun_shots[i].pos_x[1][0] = object_records[ship_type][n].pos.x;
            gun_shots[i].pos_y[0][0] = gun_shots[i].pos_y[1][0] = object_records[ship_type][n].pos.y;
            gun_shots[i].shooter_type = ship_type;
            gun_shots[i].shooter_idx = n;
            gun_shots[i].count = smarts[n].f_024;
            VIEWP(int16_t_u *, gun_shots[i].f_84, 0)[0] = smarts[n].f_0e0;
            VIEWP(int16_t_u *, gun_shots[i].f_84, 0)[1] = smarts[n].f_0e1;
            gun_shots[i].z[1][2] = heading_vectors[object_records[ship_type][n].heading].x * 3;
            gun_shots[i].z[1][3] = heading_vectors[object_records[ship_type][n].heading].y * 3;
            gun_shots[i].z[1][2] += object_records[ship_type][n].vx / 10 * 10 / g_9006;
            gun_shots[i].z[1][3] += object_records[ship_type][n].vy / 10 * 10 / g_9006;
            gun_shots[i].f_90 = 0;
            if (subgame_active == 0) {
                if (n == main_ship) {
                    gun_shots[i].pos_x[0][0] -= object_records[ship_type][n].vx;
                    gun_shots[i].pos_y[0][0] -= object_records[ship_type][n].vy;
                    gun_shots[i].pos_x[1][0] -= object_records[ship_type][n].vx;
                    gun_shots[i].pos_y[1][0] -= object_records[ship_type][n].vy;
                } else {
                    gun_shots[i].pos_x[0][0] += object_records[ship_type][n].vx;
                    gun_shots[i].pos_y[0][0] += object_records[ship_type][n].vy;
                    gun_shots[i].pos_x[1][0] += object_records[ship_type][n].vx;
                    gun_shots[i].pos_y[1][0] += object_records[ship_type][n].vy;
                }
            }
            gun_shots[i].z[1][4] = LO16(view_size) / 10;
            if (n == main_ship && smarts[main_ship].goal.a != 9)
                g_9432++;
            fn_13_4eec(n, 1);
            gun_shots[i].f_82 = 0;
            for (t = g_9326; t <= ship_type; t++)
                for (k = 0; k < object_live_counts[t]; k++)
                    object_records[t][k].f_55[i] = 0;
            if (smarts[n].f_024 == 1) {
                gun_shots[i].pos_x[0][0] += g_7b60[smarts[n].cls][object_records[ship_type][n].heading].x << 3;
                gun_shots[i].pos_y[0][0] += g_7b60[smarts[n].cls][object_records[ship_type][n].heading].y << 3;
                gun_shots[i].pos_x[0][0] = ((int32_t)gun_shots[i].pos_x[0][0] + ((int32_t)(LO16(map_size)) << 3))
                                     % (int16_t)((LO16(map_size)) << 3);
                gun_shots[i].pos_y[0][0] = ((int32_t)gun_shots[i].pos_y[0][0] + ((int32_t)(HI16(map_size)) << 3))
                                     % (int16_t)((HI16(map_size)) << 3);
                if (n == main_ship)
                    play_sound(0x69);
                play_sound_at(3, 0x1e, i, 2);
                if (flag)
                    gun_shots[i].z[1][5] = 15;
                if (subgame_active != 0)
                    fn_18_49d8(i, gun_shots[i].z[1][4] - gun_shots[i].z[1][5]);
                else if (g_9320 == 6 && g_9eb5 == 0)
                    fn_11_5626(i);
            } else {
                for (j = 0; j < 2; j++) {
                    gun_shots[i].pos_x[j][0] += g_7be0[smarts[n].cls][j][object_records[ship_type][n].heading].x << 3;
                    gun_shots[i].pos_y[j][0] += g_7be0[smarts[n].cls][j][object_records[ship_type][n].heading].y << 3;
                    gun_shots[i].pos_x[j][0] = ((int32_t)gun_shots[i].pos_x[j][0] + ((int32_t)(LO16(map_size)) << 3))
                                         % (int16_t)((LO16(map_size)) << 3);
                    gun_shots[i].pos_y[j][0] = ((int32_t)gun_shots[i].pos_y[j][0] + ((int32_t)(HI16(map_size)) << 3))
                                         % (int16_t)((HI16(map_size)) << 3);
                }
                ldx = (int16_t)(gun_shots[i].pos_x[1][0] - gun_shots[i].pos_x[0][0]);
                ldy = (int16_t)(gun_shots[i].pos_y[1][0] - gun_shots[i].pos_y[0][0]);
                gun_shots[i].z[0][4] = (int16_t)ldx << 4;
                gun_shots[i].z[0][5] = (int16_t)ldy << 4;
                len = (int16_t)sqrt_step(ldx * ldx + ldy * ldy, abs32(ldx) + abs32(ldy));
                if (len <= 1)
                    len = 1;
                gun_shots[i].z[0][4] = gun_shots[i].z[0][4] / len;
                gun_shots[i].z[0][5] = gun_shots[i].z[0][5] / len;
                gun_shots[i].z[1][0] = 0x1c;
                gun_shots[i].z[1][1] = 0x3e;
                if (n == main_ship)
                    play_sound(0x69);
                if (smarts[n].f_0e0 && smarts[n].f_0e1)
                    play_sound_at(4, 0x1e, i, 2);
                else
                    play_sound_at(3, 0x1e, i, 2);
                if (flag)
                    gun_shots[i].z[1][5] = 15;
                if (subgame_active != 0)
                    fn_18_49d8(i, gun_shots[i].z[1][4] - gun_shots[i].z[1][5]);
                else if (g_9320 == 6 && g_9eb5 == 0)
                    fn_11_5626(i);
            }
            return;
        }
    }
}

/* Steering/thrust of ship n for command k: autopilot speed limit, then fire
 * (6874), turn (63b4) or brake [inferred]. */
/* 11:5ab6 */
void fn_11_5ab6(int16_t n, int16_t k)
{
    int16_t j;
    int16_t lim;
    int16_t ang;
    int16_t pa;
    int16_t pb;
    int16_t dist;
    POINT dv;
    int16_t canfire;
    int16_t strong;
    int16_t pl;
    int16_t autoon;
    int32_t speed;
    int16_t facing;
    int16_t tf;
    int16_t ang2;
    int16_t a1;
    int16_t a2;
    int16_t accel;

    pl = 0;
    if (g_9320 == 6 && g_9eb4 == 0)
        return;
    if ((n != main_ship || play_mode != 0) && g_9e49 == 0 && n == ambulance_ship)
        pl = 1;
    if (g_951a != 0 && n == main_ship)
        pl = 1;
    if (n == ambulance_ship && g_9e49 >= 3 && g_9e49 <= 6 && subgame_active == 0)
        return;
    if (smarts[n].system_pct[2] == 0)
        canfire = 0;
    else
        canfire = 1;
    if (smarts[n].system_pct[2] < 50 && ((g_9320 != 6 && g_9320 != 7) || smarts[n].fuel > 50)
        && g_95f6 < 4)
        canfire = 0;
    if (smarts[n].fuel < 50) {
        canfire = 0;
        /* Both arms equal (sic): the test is dropped, its imul stays. */
        if ((smarts[n].fuel / 12 < 2 ? 2 : smarts[n].fuel / 12) >= g_95f6 / 2 || k == 1) {
            if (smarts[n].fuel)
                canfire = 1;
            else
                canfire = 1;
        }
        if ((n != main_ship || play_mode != 0) && smarts[n].goal.a == 4 && smarts[n].f_038 == 2)
            canfire = 1;
    }
    if (smarts[n].f_084 > now_ms || (g_9320 == 6 && smarts[n].f_084 + 400 > now_ms))
        canfire = 0;
    smarts[n].throttle = (int16_t)(smarts[n].throttle - 1) < 1 ? 1 : smarts[n].throttle - 1;
    if (k == 2)
        k = g_952a = 1;
    else
        g_952a = 0;
    strong = 0;
    autoon = 1;
    if (smarts[n].f_061 && smarts[n].system_pct[2] > 75)
        autoon = 0;
    if (smarts[n].goal.a == 12)
        autoon = 1;
    if (g_9320 == 6) {
        if (object_records[14][n].f_51)
            autoon = 1;
        else
            autoon = 0;
    }
    if ((n == main_ship && play_mode == 0) || autoon == 0) {
        if (g_9320 != 6)
            smarts[n].f_0da = (int16_t)(smarts[n].thrust * 19) / smarts[n].drag;
    } else {
        if (ship_classes[smarts[n].cls].team == 5)
            smarts[n].f_0da = 120;
        else
            smarts[n].f_0da = 90;
        if (detail_level > 1) {
            for (j = 0; j < g_9344; j++) {
                dist = map_distance(&pa, &pb, object_records[ship_type][n].pos, g_4f2c[j].f_0a);
                if ((g_4f2c[j].radius >> 3) + 100 > dist) {
                    if ((g_4f2c[j].radius >> 3) - 40 < dist && (g_4f2c[j].radius >> 3) + 40 > dist)
                        smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 7) / 3;
                    else
                        smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 2) / 3;
                    break;
                }
            }
        }
        if (n != main_ship || play_mode != 0) {
            if ((int16_t)(abs_int16(object_records[ship_type][n].vx) + abs_int16(object_records[ship_type][n].vy))
                > smarts[n].f_0da) {
                if (g_94e2 < 30)
                    smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 5) / 4;
                else if (g_94e2 > 70 && g_94e2 < 100)
                    smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 4) / 5;
                else if (g_94e2 >= 100)
                    smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 3) / 4;
                smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 3) / 4;
                if (display_size == 2)
                    smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 4) / 5;
                else if (display_size == 0)
                    smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 5) / 4;
                if (smarts[n].f_014 > 30)
                    smarts[n].f_0da = (int16_t)(smarts[n].f_0da * 35) / (int16_t)(smarts[n].f_014 + 10);
                lim = approx_hypot((int32_t)object_records[ship_type][n].vx, (int32_t)object_records[ship_type][n].vy);
                if (smarts[n].f_0da < lim) {
                    ang = vector_heading(object_records[ship_type][n].vx, object_records[ship_type][n].vy);
                    if (object_records[ship_type][n].heading == ang && smarts[n].f_0da > (int16_t)(lim * 3) / 2)
                        strong = 1;
                    else
                        k = 5;
                }
            }
        }
    }
    if (pl) {
        smarts[n].f_0da = smarts[n].f_0da / 2 > 40 ? 40 : smarts[n].f_0da / 2;
        strong = 1;
        if (abs_int16(object_records[ship_type][n].vx) > 30 || abs_int16(object_records[ship_type][n].vy) > 30)
            k = 1;
    }
    if (((GetAsyncKeyState(VK_DOWN) & 0x8001) && play_mode == 0 && n == main_ship && canfire)
        || (k == 5 && canfire)) {
        fn_11_6874(n);
    } else if ((GetAsyncKeyState(VK_UP) & 0x8001 || g_1040) && play_mode == 0 && k == 4
               && canfire && !strong) {
        fn_11_63b4(n, k);
    } else if (((smarts[n].f_002 && k == 3) || k == 1) && canfire && !strong) {
        fn_11_63b4(n, k);
    } else {
        if (smarts[n].f_0e2 && subgame_active == 0)
            goto done;
        if (smarts[n].f_002) {
            fn_11_b09c(n, smarts[n].f_002 = 0);
            fn_13_6716(n);
        }
        accel = smarts[n].drag;
        if (subgame_active != 0) {
            dv.x = -((int16_t)(accel * object_records[ship_type][n].vx) / (int16_t)(object_records[ship_type][n].mass << 2));
            dv.y = -((int16_t)(object_records[ship_type][n].vy * accel) / (int16_t)(object_records[ship_type][n].mass << 2));
        } else if (ini_braking && n == main_ship && play_mode == 0) {
            dv.x = (int16_t)((object_records[ship_type][n].mass / -60 - smarts[n].f_002 / 8 - smarts[n].drag - 30)
                   * object_records[ship_type][n].vx) / object_records[ship_type][n].mass;
            dv.y = (int16_t)((object_records[ship_type][n].mass / -60 - smarts[n].f_002 / 8 - smarts[n].drag - 30)
                   * object_records[ship_type][n].vy) / object_records[ship_type][n].mass;
        } else if (detail_level > 2) {
            speed = approx_hypot((int32_t)object_records[ship_type][n].vx, (int32_t)object_records[ship_type][n].vy);
            ang2 = vector_heading(object_records[ship_type][n].vx, object_records[ship_type][n].vy);
            facing = object_records[ship_type][n].heading;
            tf = (ang2 - facing) * 23 + 360;
            a1 = (int32_t)cos_deg(tf) * accel * speed / ((int32_t)object_records[ship_type][n].mass << 9);
            a2 = (int32_t)sin_deg(tf) * accel * speed / (178L * object_records[ship_type][n].mass);
            if (strong) {
                a1 = (int16_t)(a1 * 4) / 3;
                a2 = (int16_t)(a2 * 4) / 3;
            }
            dv.x = (int16_t)(heading_vectors[facing].x * a1 + heading_vectors[(int16_t)(facing + 4) % 16].x * a2) / -20;
            dv.y = (int16_t)(heading_vectors[facing].y * a1 + heading_vectors[(int16_t)(facing + 4) % 16].y * a2) / -20;
        } else {
            dv.x = -((int16_t)(object_records[ship_type][n].vx * accel) / (int16_t)(object_records[ship_type][n].mass << 3));
            dv.y = -((int16_t)(object_records[ship_type][n].vy * accel) / (int16_t)(object_records[ship_type][n].mass << 3));
        }
        object_records[ship_type][n].vx += dv.x;
        object_records[ship_type][n].vy += dv.y;
    }
done:
    if ((n != main_ship || play_mode != 0) && smarts[n].f_03a == 2 && smarts[n].f_038 == 3) {
        if (smarts[n].f_052 == 0 || smarts[n].f_052 == 2) {
            if (map_distance(&pa, &pb, object_records[smarts[n].goal.a][smarts[n].goal.b].pos,
                           object_records[ship_type][n].pos) < 400) {
                object_records[ship_type][n].vx = (int16_t)(object_records[ship_type][n].vx * 3) / 4;
                object_records[ship_type][n].vy = (int16_t)(object_records[ship_type][n].vy * 3) / 4;
            }
        }
    }
}

/* 11:2120 */
int16_t fn_11_2120(void)
{
    if (g_500a == 0 || subgame_active != 0 || (game_state != 1 && game_state != 7))
        return 0;
    return 1;
}

/* 11:72b2 */
void fn_11_72b2(void)
{
    if (smarts[main_ship].f_0e2 == 0 && read_joystick() == 0xa7)
        joystick_on = 0;
}

/* 11:3396 */
void fn_11_3396(void)
{
    if (++g_93de >= (int16_t)(((int16_t)((8 - detail_level) * 16) >> 6) * g_93d6)) {
        g_93de = 0;
        redraw_radar();
    }
}

/* 11:ae94 */
void fn_11_ae94(void)
{
    if (g_92e4 == 0) {
        if (smarts[main_ship].weapon_count > 1)
            smarts[main_ship].weapon_sel = 1;
        else
            smarts[main_ship].weapon_sel = 0;
    }
}

/* 11:7b7a */
void fn_11_7b7a(int16_t msg, int16_t key, int32_t lparam)
{
    (void)lparam;
    if (g_8e62) {
        switch (msg) {
        case 0x101:
            switch (key) {
            case 0x1b:
                if (game_state != 1)
                    open_nav_window(1);
                break;
            }
            break;
        }
        g_8e62 = 0;
    }
}

/* 11:78bc */
void fn_11_78bc(int16_t msg, int16_t key, int32_t lparam)
{
    (void)lparam;
    if (g_8e62) {
        switch (msg) {
        case 0x101:
            switch (key) {
            case 0x1b:
                if (game_state != 0) {
                    g_13de = 1;
                    g_968e = 0;
                }
                break;
            }
            break;
        }
        g_8e62 = 0;
    }
}

/* 11:7b30 */
void fn_11_7b30(int16_t msg, int16_t key, int32_t lparam)
{
    (void)lparam;
    if (g_8e62) {
        switch (msg) {
        case 0x101:
            switch (key) {
            case 0x1b:
                if (game_state != 4) {
                    game_over();
                    fn_06_626c();
                    g_001a = 0;
                }
                break;
            }
            break;
        }
        g_8e62 = 0;
    }
}

/* 11:7bbc */
void fn_11_7bbc(int16_t msg, int16_t key, int32_t lparam)
{
    (void)lparam;
    if (g_8e62) {
        switch (msg) {
        case 0x101:
            switch (key) {
            case 0x1b:
                if (game_state != 1 && game_state != 7)
                    g_93aa = 0x12;
                break;
            case 0x20:
                g_9462 = -1;
                break;
            }
            break;
        }
        g_8e62 = 0;
    }
}

/* 11:b306 */
int16_t fn_11_b306(int16_t c)
{
    int16_t i;

    if (g_94fa[0] != 'Y') {
        for (i = 1; i < 0x16; i++)
            if (g_94fa[i] == c)
                return g_94e4[i];
    }
    return c;
}

/* 11:04ea */
void fn_11_04ea(void)
{
    char buf[20];
    int32_t color;
    int16_t k;

    if (g_5018 != game_score) {
        g_5018 = game_score;
        if (g_5018 == 0)
            lstrcpy(buf, "000");
        else
            long_to_str(game_score, buf);
        if (g_951c) {
            if (g_104c[0].a)
                color = 0x02ffc800L;
            else
                color = 0x02ffffffL;
        } else if (colors_256)
            color = 0x0200a0ffL;
        else
            color = 0x000080ffL;
        if (LO16(view_size) < 0x294) {
            k = 2;
            fn_11_2154(2, color, g_93dc + g_93b8 - k, g_8e5a + 0x2d, buf);
        } else if (LO16(view_size) < 0x2f8) {
            k = 1;
            draw_letters(k, 2, color, g_93dc + g_93b8 - k, g_8e5a + 0x31, buf);
        } else {
            k = 3;
            draw_letters(0, 2, color, g_93dc + g_93b8 - k, g_8e5a + 0x31, buf);
        }
    }
}

/* 11:04a0 */
void fn_11_04a0(int16_t a)
{
    if (fn_11_2120()) {
        switch (a) {
        case 0:
            fn_11_04ea();
            break;
        case 1:
            fn_11_05fe(0);
            break;
        case 6:
            fn_11_0978();
            break;
        case 7:
            fn_11_1ef6(0);
            break;
        }
    }
}

/* 11:02f0 */
void destroy_panel_windows(void)
{
    if (radar_zoom_scrollbar) {
        DestroyWindow(radar_zoom_scrollbar);
        radar_zoom_scrollbar = 0;
    }
    if (info_window_210) {
        DestroyWindow(info_window_210);
        info_window_210 = 0;
    }
    if (info_window_220) {
        DestroyWindow(info_window_220);
        info_window_220 = 0;
    }
}

/* 11:2ce6 */
void fn_11_2ce6(HDC dc, int16_t i)
{
    switch (i) {
    case 0:
        g_6e38[i].f_16.x = 2;
        g_6e38[i].f_16.y = 0x11;
        break;
    case 1:
        g_6e38[i].f_16.x = g_5024 - 0x38;
        g_6e38[i].f_16.y = 2;
        break;
    case 2:
        g_6e38[i].f_16.x = 2;
        g_6e38[i].f_16.y = 2;
        break;
    }
    if (g_6e38[i].f_04) {
        if (g_6e38[i].f_02 != g_6e38[i].f_00) {
            fn_11_2dac(dc, g_6e38[i].f_02, 0, i);
            g_6e38[i].f_02 = g_6e38[i].f_00;
        }
        fn_11_2dac(dc, g_6e38[i].f_00, 1, i);
    } else {
        if (g_6e38[i].f_02 != g_6e38[i].f_00) {
            fn_11_2dac(dc, g_6e38[i].f_02, 0, i);
            g_6e38[i].f_02 = g_6e38[i].f_00;
        }
        fn_11_2dac(dc, g_6e38[i].f_00, 0, i);
    }
}

/* 11:3ed8 */
void fn_11_3ed8(int16_t i)
{
    HDC dc;
    HWND hwnd;

    g_6e38[i].f_04 = g_6e38[i].f_04 == 0;
    if (i == 2)
        hwnd = watch_window;
    else
        hwnd = info_window_210;
    fn_11_2ce6(dc = GetDC(hwnd), i);
    ReleaseDC(hwnd, dc);
}

/* 11:4db0 */
void fn_11_4db0(void)
{
    if (play_mode == 0 && smarts[main_ship].f_084 < now_ms) {
        if (GetAsyncKeyState(0x10) & 0x8000 || GetAsyncKeyState(0x20) & 0x8000
            || g_1042)
            fn_11_4e0a(main_ship);
    }
}

/* 11:785e */
void fn_11_785e(int16_t msg, int16_t key, int32_t lparam)
{
    if (g_8e62) {
        switch (msg) {
        case 0x101:
            switch (key) {
            case 0x1b:
                if (g_93a6 == 0)
                    fn_16_638a(0, 0L, 1);
                break;
            }
            break;
        }
        if (g_952c)
            fn_16_614c(msg, key, lparam);
        g_8e62 = 0;
    }
}

/* 11:170a */
int16_t fn_11_170a(int16_t reset)
{
    int16_t r = 0;

    if (reset)
        g_1852 = -1;
    if (++g_1852 > 6)
        g_1852 = 0;
    switch (g_1852) {
    case 0:
    case 4:
        r = 0;
        break;
    case 2:
    case 5:
        r = 2;
        break;
    case 1:
    case 3:
    case 6:
        r = 1;
        break;
    }
    return r;
}

/* 11:2f8c */
void fn_11_2f8c(void)
{

    if (g_5030[8]) {
        DeleteObject(g_5030[8]);
        g_5030[8] = 0;
    }
    if (smarts[main_ship].weapon_sel)
        g_5030[8] = fn_11_2ff6(smarts[main_ship].weapon[smarts[main_ship].weapon_sel]);
    if (info_window_220)
        PostMessage(info_window_220, WM_PAINT, 0, 0L);
}

/* 11:3e6e */
void fn_11_3e6e(void)
{
    HDC dc;
    RECT rc;

    if (info_mode != 4) {
        dc = GetDC(info_window_210);
        GetClientRect(info_window_210, &rc);
        PatBlt(dc, 0, 0, rc.right, rc.bottom, WHITENESS);
        ReleaseDC(info_window_210, dc);
        PostMessage(info_window_210, WM_PAINT, 0, 0L);
    }
}

/* 11:772e */
void fn_11_772e(int16_t a, int16_t b)
{
    g_0a62 = 1;
    if (info_mode != 2) {
        info_mode = 2;
        PostMessage(info_window_210, WM_PAINT, 0, 0L);
        if (fn_03_065e(g_6e38[0].f_1a.b, g_6e38[0].f_1a.a, b) == 0)
            goto done;
        return;
    } else if (a) {
        g_6e38[0].f_1a.b = 3;
        g_6e38[0].f_1a.a = 0;
    }
done:
    fn_03_045a(b);
}

/* 11:7588 */
void fn_11_7588(int16_t n)
{
    if (((joystick_reading) + 4)[n] == g_6b54[n] && joystick_button_settings[n] != 0 && joystick_button_settings[n] != 3)
        return;
    g_6b54[n] = ((joystick_reading) + 4)[n];
    if (g_6b54[n] == 0)
        return;
    switch (joystick_button_settings[n]) {
    case 0:
        g_1042 = 1;
        break;
    case 1:
        PostMessage(main_window, 0x101, 0xd, 0L);
        break;
    case 2:
        PostMessage(main_window, 0x100, 9, 0L);
        break;
    case 3:
        g_103e = 1;
        break;
    case 4:
        PostMessage(main_window, 0x100, 0x48, 0L);
        break;
    case 5:
        PostMessage(main_window, 0x100, 0x52, 0L);
        break;
    case 6:
        PostMessage(main_window, 0x101, 0x14, 0L);
        break;
    }
}

/* 11:7650 */
void fn_11_7650(int16_t a, int16_t b)
{

    if (play_mode == 0 && (b != 0 || g_1034 == 0)) {
        if (a > -1 && object_records[ship_type][main_ship].heading == a)
            g_1040 = 1;
        else {
            g_1040 = 0;
            if (a > -1 && object_records[ship_type][main_ship].heading != a) {
                if (abs_int16(object_records[ship_type][main_ship].heading - a) > 8) {
                    if (object_records[ship_type][main_ship].heading < a)
                        g_1044 = 1;
                    else
                        g_1046 = 1;
                } else {
                    if (object_records[ship_type][main_ship].heading < a)
                        g_1046 = 1;
                    else
                        g_1044 = 1;
                }
            }
        }
    }
}

/* 11:7504 */
void fn_11_7504(void)
{
    uint16_t a, b;
    int16_t i;
    uint16_t x, y;
    int16_t v;

    if (joystick_on) {
        g_103e = 0;
        g_1042 = 0;
        g_1044 = 0;
        g_1046 = 0;
        for (i = 0; i < 4; i++)
            fn_11_7588(i);
        a = (((uint16_t *)joystick_reading))[0];
        b = (((uint16_t *)joystick_reading))[1];
        x = a / 0x3444 > 4 ? 4 : a / 0x3444;
        y = b / 0x3444 > 4 ? 4 : b / 0x3444;
        v = g_1018[y][x];
        fn_11_7650(v, 1);
    }
}

/* 11:22fa */
LONG info_wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
    PAINTSTRUCT ps;
    HDC dc;
    int16_t id;

    switch (msg) {
    case WM_PAINT:
        InvalidateRect(hwnd, NULL, TRUE);
        dc = BeginPaint(hwnd, &ps);
        fn_11_238e(hwnd, dc);
        EndPaint(hwnd, &ps);
        break;
    case WM_LBUTTONDBLCLK:
        id = GetDlgCtrlID(hwnd);
        if (id == 0xd2)
            g_93c6 = 1;
        else
            g_93c6 = 0;
        open_help_window();
        break;
    default:
        return DefWindowProc(hwnd, msg, wparam, lparam);
    }
    return 0L;
}

/* 11:488c */
void race_radar_background(int16_t a)
{
    int16_t i;

    world_map(g_0a72, g_0a74, a, g_9322, -1, -1, 1);
    if (g_94a8 == 0) {
        for (i = 0; i < g_9ebc[g_9322]; i++)
            world_map(g_0a72, g_0a74, a, g_9322, 8,
                      g_9eb9[g_9322] + g_9318 * 2 + i, 0);
    }
    BitBlt(radar_dc, 0, 0, g_0a72, g_0a74, g_93d0, 0, 0, SRCCOPY);
}

/* 11:adf0 */
void fn_11_adf0(void)
{
    int16_t old;

    old = g_9524 = smarts[main_ship].weapon_sel;
    if (smarts[main_ship].weapon_count > 1) {
        g_9524++;
        if (smarts[main_ship].weapon[g_9524] == 0)
            g_9524++;
        if (smarts[main_ship].weapon_count <= g_9524) {
            if (play_mode)
                g_9524 = 0;
            else
                g_9524 = 1;
        }
        smarts[main_ship].weapon_sel = g_9524;
    } else
        smarts[main_ship].weapon_sel = 0;
    if (smarts[main_ship].weapon[old] == 3)
        object_records[ship_type][main_ship].f_50 = 0;
}

/* 11:3f2e */
void format_attitude(int16_t v)
{
    char buf[8];

    if (v < -250)
        LoadString(lang_module, 0x244, attitude_text, 40);
    else if (v < -80)
        LoadString(lang_module, 0x245, attitude_text, 40);
    else if (v < 80)
        LoadString(lang_module, 0x246, attitude_text, 40);
    else if (v < 250)
        LoadString(lang_module, 0x247, attitude_text, 40);
    else
        LoadString(lang_module, 0x248, attitude_text, 40);
    if (v > 0)
        lstrcat(attitude_text, " +");
    else
        lstrcat(attitude_text, " ");
    int_to_str(v / 10, buf);
    lstrcat(attitude_text, buf);
}

/* 11:4108 */
void lap_timer(void)
{
    HDC dc;
    HFONT oldfont;
    COLORREF oldtext;
    COLORREF oldbk;

    dc = GetDC(info_window_210);
    oldfont = SelectObject(dc, arial_font);
    SetTextAlign(dc, 0);
    if (color_bits == 1)
        oldtext = SetTextColor(dc, 0xffffffL);
    else
        oldtext = SetTextColor(dc, 0xff00L);
    oldbk = SetBkColor(dc, 0L);
    if (info_mode != 2)
        draw_race_hud(dc, 0, 0);
    else
        draw_race_hud(dc, 0, 1);
    SetBkColor(dc, oldbk);
    SetTextColor(dc, oldtext);
    SelectObject(dc, oldfont);
    ReleaseDC(info_window_210, dc);
}

/* 11:6aa8 */
void fn_11_6aa8(int16_t msg, int16_t wparam, int32_t lparam)
{
    if (g_8e62) {
        if (subgame_active)
            fn_18_0d4e(msg, wparam, lparam);
        else {
            if (msg == 0x101 || msg == 0x100)
                wparam = fn_11_b306(wparam);
            switch (game_state) {
            case 0:
                fn_11_7902(msg, wparam, lparam);
                break;
            case 1:
                fn_11_6b64(msg, wparam, lparam);
                break;
            case 3:
                fn_11_7bbc(msg, wparam, lparam);
                break;
            case 2:
                fn_11_7b7a(msg, wparam, lparam);
                break;
            case 6:
                fn_11_785e(msg, wparam, lparam);
                break;
            }
        }
        g_8e62 = 0;
    }
}

/* 11:3914 */
void draw_radar_dot(int16_t type, int16_t n, HDC dc)
{
    POINT pt;

    pt.x = fn_11_1ab6(object_records[type][n].pos.x) * g_0a6c * g_0a64 / g_501c + g_5050;
    pt.y = fn_11_1b44(object_records[type][n].pos.y) * g_0a6c * g_0a68 / g_5020 + g_5052;
    if (PtInRect(&radar_rect, pt))
        SetPixel(dc, pt.x, pt.y, object_records[type][n].radar_color);
}

/* 11:0894 */
void fn_11_0894(void)
{
    HDC dc;
    HBITMAP oldbmp;
    HPALETTE oldpal = 0;

    if (now_ms >= g_5028) {
        g_5028 = now_ms + 300;
        if (g_9e49 == 0 && main_ship == ambulance_ship)
            g_93d8 = g_93d8 == 0;
        else
            g_93d8 = 1;
        if (g_93da != g_93d8) {
            dc = CreateCompatibleDC(main_dc);
            oldbmp = SelectObject(dc, g_5030[3]);
            if (game_palette)
                oldpal = SelectPalette(dc, game_palette, 0);
            BitBlt(main_dc, g_93c0, g_8e5a + 2, 20, 20, dc, g_93d8 * 20, 0,
                   SRCCOPY);
            if (oldpal)
                SelectPalette(dc, oldpal, 0);
            SelectObject(dc, oldbmp);
            DeleteDC(dc);
            g_93da = g_93d8;
        }
    }
}

/* 11:39d8 */
void draw_radar_square(int16_t type, int16_t n, HDC dc)
{
    POINT pt;

    pt.x = fn_11_1ab6(object_records[type][n].pos.x) * g_0a6c * g_0a64 / g_501c + g_5050;
    pt.y = fn_11_1b44(object_records[type][n].pos.y) * g_0a6c * g_0a68 / g_5020 + g_5052;
    if (PtInRect(&radar_rect, pt)) {
        SelectObject(dc, radar_brushes[object_records[type][n].radar_brush]);
        PatBlt(dc, pt.x, pt.y, (int16_t)((int16_t)g_0a6c - 200) / 150 + 2,
               (int16_t)((int16_t)g_0a6c - 200) / 200 + 2, PATCOPY);
    }
}

/* 11:3aca */
void fn_11_3aca(int16_t type, int16_t n, HDC dc)
{
    POINT pt;
    int16_t first;

    if (n == -1) {
        n = g_9318 * 2;
        first = 1;
    } else
        first = 0;
    pt.x = fn_11_1ab6(object_records[type][n].pos.x) * g_0a6c * g_0a64 / g_501c + g_5050;
    pt.y = fn_11_1b44(object_records[type][n].pos.y) * g_0a6c * g_0a68 / g_5020 + g_5052;
    if ((int16_t)(g_9318 * 2) == n && !first)
        MoveTo(dc, pt.x, pt.y);
    else
        LineTo(dc, pt.x, pt.y);
}

/* 11:3bae */
void fn_11_3bae(int16_t type, int16_t n, HDC dc)
{
    POINT pt;

    pt.x = fn_11_1ab6(object_records[type][n].pos.x) * g_0a6c * g_0a64 / g_501c + g_5050;
    pt.y = fn_11_1b44(object_records[type][n].pos.y) * g_0a6c * g_0a68 / g_5020 + g_5052;
    if (PtInRect(&radar_rect, pt)) {
        if (g_0a6c > 200) {
            SelectObject(dc, radar_brushes[object_records[type][n].radar_brush]);
            PatBlt(dc, pt.x, pt.y, (int16_t)((int16_t)g_0a6c - 200) / 150 + 2,
                   (int16_t)((int16_t)g_0a6c - 200) / 150 + 2, PATCOPY);
        } else
            SetPixel(dc, pt.x, pt.y, object_records[type][n].radar_color);
    }
}

/* 11:01e0 */
void fn_11_01e0(void)
{
    int16_t i;

    for (i = 0; i < 8; i++) {
        if (radar_brushes[i]) {
            DeleteObject(radar_brushes[i]);
            radar_brushes[i] = 0;
        }
    }
    if (g_93cc) {
        SelectObject(g_93cc, g_9400);
        DeleteDC(g_93cc);
        g_93cc = 0;
    }
    if (radar_dc) {
        if (g_9404)
            SelectPalette(radar_dc, g_9404, 0);
        SelectObject(radar_dc, g_9402);
        DeleteDC(radar_dc);
        radar_dc = 0;
    }
    if (g_93d0) {
        SelectObject(g_93d0, g_93ca);
        if (game_palette)
            SelectPalette(g_93d0, g_93d2, 0);
        DeleteDC(g_93d0);
        DeleteObject(g_93c8);
        g_93d0 = 0;
        g_93c8 = 0;
    }
    for (i = 0; i < 12; i++) {
        if (g_5030[i]) {
            DeleteObject(g_5030[i]);
            g_5030[i] = 0;
        }
    }
    destroy_panel_windows();
}

/* 11:367c */
void redraw_radar_ships(void)
{
    HBRUSH old;
    int16_t type;
    int16_t i;

    SetRect((RECT *)&radar_rect, g_5050 - g_0a72 / 2 + 1, g_5052 - g_0a74 / 2 + 1,
            g_0a72 / 2 + g_5050 - 1, g_0a74 / 2 + g_5052 - 1);
    g_0a6c = 100;
    old = SelectObject(radar_dc, radar_brushes[0]);
    for (i = 0; i <= last_smart; i++)
        BitBlt(radar_dc, g_5054[i].x - 2, g_5054[i].y - 2, 5, 5,
               g_93d0, g_5054[i].x - 2, g_5054[i].y - 2, SRCCOPY);
    for (type = g_9326; type <= ship_type; type++) {
        if (type == 0xe) {
            for (i = 0; i < object_live_counts[type]; i++) {
                if (object_records[type][i].f_18 == 0
                    && (type != 8 || (int16_t)(g_9318 * 2 + g_9ea2) > i))
                    object_records[type][i].draw_radar(type, i, radar_dc);
            }
        }
    }
    SelectObject(radar_dc, old);
}

/* 11:4c72 */
int16_t toggle_cloak(int16_t n)
{
    if (smarts[n].has_cloak == 0)
        return 0;
    if ((n != main_ship || play_mode) && frame_count - smarts[n].f_152 < 150)
        return 0;
    if (smarts[n].cloaked == 0 && smarts[n].fuel < 0x78)
        return 0;
    if (smarts[n].f_0eb == 0) {
        if (smarts[n].cloaked) {
            create_object_mem_dc(ship_type, n);
            smarts[n].system_pct[4] = 2;
            start_dissolve(2, ship_type, n);
            smarts[n].cloaked = 0;
            smarts[n].f_152 = frame_count;
            return 1;
        }
        if (smarts[n].system_pct[3] == 0)
            return 0;
        if ((n != main_ship || play_mode) && smarts[n].system_pct[3] <= 0x28)
            return 0;
        smarts[n].last_seen_pos = object_records[ship_type][n].pos;
        smarts[n].last_seen_ms = now_ms;
        create_object_mem_dc(ship_type, n);
        smarts[n].system_pct[4] = 2;
        start_dissolve(1, ship_type, n);
        smarts[n].cloaked = 1;
        smarts[n].f_152 = frame_count;
        return 1;
    }
    return 0;
}

/* Changes letter case in place by mode [inferred]. */
/* 11:3fd4 */
void change_case(LPSTR s, int16_t mode)
{
    int16_t i;
    int16_t unused;
    int16_t j;
    int16_t cap;

    cap = 1;
    for (i = unused = 0; i < lstrlen(s); i++) {
        switch (mode) {
        case 0:
            cap = 0;
            break;
        case 1:
            cap = 1;
            break;
        }
        if (cap) {
            if (s[i] < 0x7b && s[i] > 0x60)
                s[i] -= 0x20;
        } else {
            if (s[i] < 0x5b && s[i] > 0x40)
                s[i] += 0x20;
        }
        cap = 0;
        if (mode == 2 && s[i] == ' ')
            cap = 1;
        if ((int16_t)(lstrlen(s) - 3) > i && s[i] == ' ' && s[i + 1] == 'I' && s[i + 2] == ' ')
            cap = 1;
        if (mode == 3 && (s[i] == '.' || s[i] == '!' || s[i] == '\r' || s[i] == '\n')) {
            cap = 1;
            for (j = i + 1; j < lstrlen(s); j++) {
                if (s[j] == ' ')
                    i++;
                else
                    break;
            }
        }
        if (s[i] == '(')
            i++;
    }
}

/* Builds two small bitmaps at start-up [inferred]. */
/* 11:0344 */
void fn_11_0344(void)
{
    HBITMAP old2;
    HBITMAP old1;
    HDC dc2;
    HDC dc1;
    int16_t i;

    dc1 = CreateCompatibleDC(main_dc);
    old1 = SelectObject(dc1, g_5030[0]);
    dc2 = CreateCompatibleDC(dc1);
    old2 = SelectObject(dc2, g_5030[6] = CreateCompatibleBitmap(dc1, 0x54, 0x3d));
    draw_bevel(dc2, 0, 0, 0x53, 0x3c, 2);
    for (i = 0; i < 4; i++) {
        draw_bevel(dc2, 5, i * 14 + 5, 0x1c, 7, 3);
        BitBlt(dc2, 0x29, i * 14 + 5, 0x20, 0xb, dc1, 0, (i + 1) * 11, SRCCOPY);
    }
    SelectObject(dc2, old2);
    DeleteDC(dc2);
    dc2 = CreateCompatibleDC(dc1);
    old2 = SelectObject(dc2, g_5030[7] = CreateCompatibleBitmap(dc1, 0x1e, 0x55));
    draw_bevel(dc2, 0, 0, 0x1d, 0x54, 2);
    draw_bevel(dc2, 6, 0x12, 0x10, 0x3e, 3);
    BitBlt(dc2, 5, 5, 0x15, 0xb, dc1, 0, 0, SRCCOPY);
    SelectObject(dc2, old2);
    DeleteDC(dc2);
    SelectObject(dc1, old1);
    DeleteDC(dc1);
}

/* Fire the current weapon of the player's ship [inferred]. */
/* 11:ac86 */
void fn_11_ac86(void)
{
    if (smarts[main_ship].shielded || smarts[main_ship].cloaked
        || object_records[ship_type][main_ship].dissolve_state)
        return;
    if (weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].f_4e == 0
        && smarts[main_ship].goal.a != 9)
        g_9432 += 3;
    fn_13_4eec(main_ship, 4);
    g_8e28 = now_ms;
    if (weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].f_12) {
        fire_weapon(smarts[main_ship].weapon[smarts[main_ship].weapon_sel], ship_type, main_ship);
        return;
    }
    switch (smarts[main_ship].weapon[smarts[main_ship].weapon_sel]) {
    case 5:
        fn_13_1318(ship_type, main_ship, 0x1e, 5);
        break;
    case 4:
        fn_13_1318(ship_type, main_ship, 0x1e, 4);
        break;
    case 1:
        fn_11_8a42(ship_type, main_ship);
        break;
    case 2:
        fn_11_947a(ship_type, main_ship, 2);
        break;
    case 15:
        fn_11_947a(ship_type, main_ship, 15);
        break;
    case 3:
        fn_11_9fdc(ship_type, main_ship);
        break;
    case 23:
        fn_11_9daa(ship_type, main_ship);
        break;
    case 13:
        fn_11_9078(ship_type, main_ship);
        break;
    }
}

/* 11:4b00 */
int16_t toggle_shield(int16_t n)
{
    if (smarts[n].system_pct[3] < 0x32 && smarts[n].shielded == 0)
        return 0;
    if (smarts[n].f_010 < 7 && smarts[n].f_010 > 0)
        return 0;
    if ((n != main_ship || play_mode != 0) && frame_count - smarts[n].f_152 < 0x96)
        return 0;
    if (smarts[n].shielded) {
        smarts[n].f_010 = 6;
        g_9522 = -1;
        smarts[n].f_020 = object_records[ship_type][n].size - 2;
        smarts[n].f_022 = 1;
        smarts[n].shielded = 0;
    } else {
        g_9522 = smarts[n].f_010 = 1;
        smarts[n].f_020 = object_records[ship_type][n].size - 12;
        smarts[n].f_022 = 7;
        smarts[n].shielded = 1;
    }
    quick_draw_frame(ship_classes[smarts[n].cls].f_36, ship_classes[smarts[n].cls].f_84, LO16(ship_classes[smarts[n].cls].f_a9), HI16(ship_classes[smarts[n].cls].f_a9), LO8(ship_classes[smarts[n].cls].f_18), LO8(ship_classes[smarts[n].cls].f_1a), object_records[ship_type][n].heading, g_3a38[n], 1, 0x63);
    smarts[n].f_152 = frame_count;
    if (smarts[n].f_002)
        fn_11_b09c(n, 1);
    play_sound_at(5, ship_type, n, 1);
    return 1;
}

/* 11:37a0 */
void draw_radar_ship(int16_t type, int16_t n, HDC dc)
{
    POINT pt;

    if (type == 14 && smarts[n].f_147)
        return;
    pt.x = fn_11_1ab6(object_records[type][n].pos.x) * g_0a6c * g_0a64 / g_501c + g_5050;
    pt.y = fn_11_1b44(object_records[type][n].pos.y) * g_0a6c * g_0a68 / g_5020 + g_5052;
    if (PtInRect(&radar_rect, pt)) {
        if (type == 14 && n == main_ship)
            SelectObject(dc, GetStockObject(WHITE_BRUSH));
        else
            SelectObject(dc, radar_brushes[object_records[type][n].radar_brush]);
        switch (type) {
        case 7:
            BitBlt(dc, pt.x - 2, pt.y - 2, 4, 4, g_93cc, 0x50, 0, MERGECOPY);
            break;
        default:
            BitBlt(dc, pt.x - 2, pt.y - 2, 5, 5, g_93cc,
                   object_records[type][n].heading * 5, 0, MERGECOPY);
            break;
        }
    }
    if (race_mode)
        g_5054[n] = pt;
}

/* 11:1d7c */
void fn_11_1d7c(void)
{
    int16_t j;
    int16_t i;

    if (g_5014 >= frame_count)
        return;
    g_5014 = frame_count + 180;
    for (i = 0; i <= last_smart; i++) {
        if (g_1858[i] > 0) {
            if (ship_classes[smarts[i].cls].has_repair != 0 && (i == main_ship || subgame_active == 0)
                && smarts[i].fuel > 0x5a) {
                for (j = 0; j < 4; j++) {
                    if (VIEWP(int16_t_u *, ship_classes[smarts[i].cls].f_22, 0)[j] != -1
                        && smarts[i].system_pct[j] < 0x52
                        && (j != 3 || (smarts[i].system_pct[j] != 0 && smarts[i].system_pct[j] != 0x32))) {
                        if (i != main_ship || j == 3)
                            smarts[i].system_pct[j]++;
                        else
                            smarts[i].system_pct[j] += 2;
                        if (g_9320 == 6)
                            smarts[i].system_pct[j]++;
                        smarts[i].fuel -= 2;
                    }
                }
            }
            smarts[i].f_08c = max((int16_t)((0x4b - smarts[i].system_pct[1]) * 4), 0x1b) / 0x1b;
            g_1858[i]--;
        } else
            g_1858[i] = max(object_records[14][i].mass / -75 + 9, 1);
    }
}

/* 11:0978 */
void fn_11_0978(void)
{
    int16_t i;
    int16_t v;
    HBRUSH oldbrush;
    HDC dc;
    HBITMAP oldbmp;
    HPALETTE oldpal = 0;

    v = min(smarts[main_ship].fuel / (ship_classes[smarts[main_ship].cls].fuel_max / 60), 59);
    if (v == g_93d4)
        return;
    g_93d4 = v;
    if (g_502c < now_ms) {
        for (i = 250; i > 60; i -= 60) {
            if (g_1840[main_ship] >= i && smarts[main_ship].fuel < i) {
                show_ship_message(main_ship, 7, 0, 9);
                g_502c = now_ms + 30000;
            }
        }
    }
    g_1840[main_ship] = smarts[main_ship].fuel;
    if (g_93d4 < 60) {
        oldbrush = SelectObject(main_dc, theme_hud_face_brush());
        PatBlt(main_dc, g_93bc + 8, g_8e5a + 0x13, 0xe, 60 - g_93d4, PATCOPY);
        SelectObject(main_dc, oldbrush);
    }
    dc = CreateCompatibleDC(main_dc);
    oldbmp = SelectObject(dc, g_5030[5]);
    if (game_palette)
        oldpal = SelectPalette(dc, game_palette, 0);
    BitBlt(main_dc, g_93bc + 8, g_8e5a - g_93d4 + 0x4f, 0xd, g_93d4, dc, 0,
           60 - g_93d4, SRCCOPY);
    if (oldpal)
        SelectPalette(dc, oldpal, 0);
    SelectObject(dc, oldbmp);
    DeleteDC(dc);
}

/* Turn the player's ship with the arrow keys [inferred]. */
/* 11:592a */
void fn_11_592a(void)
{
    int16_t key;                    /* stored value is never read */

    if (g_1034 == 0)
        return;
    if ((g_9320 == 6 && g_9eb4 == 0) || play_mode || smarts[main_ship].f_0eb
        || smarts[main_ship].f_084 >= now_ms)
        return;
    if ((key = GetAsyncKeyState(VK_RIGHT) & 0x8000) || g_1046) {
        if (GetAsyncKeyState(VK_MENU) & 0x8000) {
            smarts[main_ship].f_012++;
            if (smarts[main_ship].f_012 > 1)
                smarts[main_ship].f_012 = 1;
        } else {
            object_records[ship_type][main_ship].f_26 = 0;
            smarts[main_ship].f_012 = 0;
            object_records[ship_type][main_ship].heading++;
            if (object_records[ship_type][main_ship].heading > 15)
                object_records[ship_type][main_ship].heading = 0;
        }
        if (g_238e == 0)
            fn_07_1208();
        g_9138 = 1;
    }
    if ((key = GetAsyncKeyState(VK_LEFT) & 0x8000) || g_1044) {
        if (GetAsyncKeyState(VK_MENU) & 0x8000) {
            smarts[main_ship].f_012--;
            if (smarts[main_ship].f_012 < -1)
                smarts[main_ship].f_012 = -1;
        } else {
            object_records[ship_type][main_ship].f_26 = 0;
            smarts[main_ship].f_012 = 0;
            object_records[ship_type][main_ship].heading--;
            if (object_records[ship_type][main_ship].heading < 0)
                object_records[ship_type][main_ship].heading = 15;
        }
        if (g_238e == 0)
            fn_07_1208();
        g_9138 = 1;
    }
}

/* Draw a string with the digit/letter bitmap font [inferred].
 * Callers see a char first parameter (they push the literal), the body
 * reads it as int: old-style definition (warning C4028 expected). */
/* 11:2154 */
void fn_11_2154(int16_t align, int32_t color, int16_t x, int16_t y, LPSTR s)
{
    HBRUSH oldbrush;
    HDC dc;
    HBITMAP oldbmp;
    int16_t x0 = 0;
    int16_t i;
    int16_t w;
    int16_t c;
    int16_t cw;

    w = 10;
    switch (align) {
    case 0:
        x0 = x;
        break;
    case 6:
        x0 = x - (int16_t)(lstrlen(s) * w) / 2;
        break;
    case 2:
        x0 = x - lstrlen(s) * w;
        break;
    }
    oldbrush = SelectObject(main_dc, CreateSolidBrush(color));
    dc = CreateCompatibleDC(main_dc);
    oldbmp = SelectObject(dc, g_5030[4]);
    for (i = 0; i < lstrlen(s); i++) {
        cw = 10;
        c = s[i];
        if (c > '/' && c < ':') {
            c -= '0';
            BitBlt(main_dc, i * 10 + x0, y, 10, 10, dc, c * 10, 0, 0xc00746L);
        } else {
            switch (c) {
            case 'S':
                c = 5;
                break;
            case 'C':
                c = 0xb;
                break;
            case 'O':
                c = 0;
                break;
            case 'R':
                c = 0xc;
                break;
            case 'E':
                c = 0xd;
                break;
            default:
                c = 100;
                break;
            }
            if (c == 100)
                PatBlt(main_dc, (i + 1) * 10 - cw + x0, y, cw, 10, BLACKNESS);
            else
                BitBlt(main_dc, (i + 1) * 10 - cw + x0, y, cw, 10, dc,
                       (c + 1) * 10 - cw, 0, 0xc00746L);
        }
    }
    DeleteObject(SelectObject(main_dc, oldbrush));
    SelectObject(dc, oldbmp);
    DeleteDC(dc);
}

/* Redraw the weapon panel of ship n [inferred]. */
/* 11:3cc2 */
void fn_11_3cc2(int16_t n)
{
    HDC dc1;
    HDC dc2;
    HBITMAP old1;
    HBITMAP old2;
    HBRUSH oldbrush;
    int16_t i;
    int16_t k;
    HDC dc3;
    HBITMAP old3;

    dc1 = CreateCompatibleDC(main_dc);
    old1 = SelectObject(dc1, g_5030[0]);
    dc2 = CreateCompatibleDC(dc1);
    old2 = SelectObject(dc2, g_5030[6]);
    for (i = 0; i < 4; i++) {
        if (i == 3) {
            if (smarts[n].has_shield)
                k = 5;
            else if (smarts[n].has_cloak)
                k = 4;
            else
                k = VIEWP(int16_t_u *, ship_classes[smarts[n].cls].f_22, 0)[i];
        } else
            k = VIEWP(int16_t_u *, ship_classes[smarts[n].cls].f_22, 0)[i];
        if (k == -1) {
            oldbrush = SelectObject(dc2, theme_hud_face_brush());
            PatBlt(dc2, 0x29, i * 14 + 5, 0x20, 0xb, PATCOPY);
            SelectObject(dc2, oldbrush);
        } else
            BitBlt(dc2, 0x29, i * 14 + 5, 0x20, 0xb, dc1, 0, (k + 1) * 11,
                   SRCCOPY);
    }
    SelectObject(dc2, old2);
    DeleteDC(dc2);
    SelectObject(dc1, old1);
    DeleteDC(dc1);
    if (g_951a) {
        dc3 = CreateCompatibleDC(main_dc);
        old3 = SelectObject(dc3, g_5030[6]);
        BitBlt(main_dc, g_93c0, g_8e5a + 0x18, 0x54, 0x3d, dc3, 0, 0, SRCCOPY);
        SelectObject(dc3, old3);
        DeleteDC(dc3);
        fn_11_05fe(1);
    } else {
        fn_11_0afe();
        if (child_windows_cmd(0))
            g_8f64 = 1;
        else
            g_8f64 = 0;
    }
}

/* Format a race time (t in ticks [inferred]) as m:ss:cc or s.cc. */
/* 11:4928 */
void format_race_time(int16_t mode, DWORD t, LPSTR out)
{
    DWORD mins;
    DWORD secs;
    DWORD t2;
    DWORD m;
    char buf[40];

    if (t == 0) {
        if (mode)
            lstrcpy(out, "---.---  ");
        else
            lstrcpy(out, "---:---:---  ");
        return;
    }
    t *= 278;
    t /= 10;
    lstrcpy(out, "");
    if (mode == 0) {
        mins = t / 60000;
        m = mins * 60000;
        t -= m;
        ulong_to_str(mins, buf);
        if (mins < 10)
            lstrcat(out, "0");
        lstrcat(out, buf);
        lstrcat(out, ":");
    }
    secs = t / 1000;
    m = secs * 1000;
    t -= m;
    ulong_to_str(secs, buf);
    if (secs < 10 && mode == 0)
        lstrcat(out, "0");
    lstrcat(out, buf);
    if (mode)
        lstrcat(out, ".");
    else
        lstrcat(out, ":");
    t2 = t;
    ulong_to_str(t2 / 10, buf);
    if (t < 100)
        lstrcat(out, "0");
    lstrcat(out, buf);
    if (mode == 1) {
        LoadString(lang_module, 0x30df, buf, 40);
        lstrcat(out, " ");
        lstrcat(out, buf);
    } else if (mode == 0)
        lstrcat(out, "  ");
}

/* Load the bitmaps and brushes of the cockpit panel [inferred]. */
/* 11:0000 */
void fn_11_0000(void)
{
    int16_t g;

    if (g_5030[9] == 0) {
        pump_sound();
        g_501c = (int32_t)(LO16(map_size)) * 100;
        g_5020 = (int32_t)(HI16(map_size)) * 100;
        g_5030[9] = CreateCompatibleBitmap(main_dc, g_0a72, g_0a74);
        g_5030[1] = load_dll_bitmap("METAL");
        g_5030[2] = load_dll_image(0xfa, 0, -1);
        g_5030[3] = load_dll_image(0xf0, 0, -1);
        pump_sound();
        g_5030[10] = load_dll_image(0x2d, 0, -1);
        if (colors_256)
            g_5030[5] = load_dll_image(0x104, 0, -1);
        else
            g_5030[5] = load_dll_image(0x104, 3, -1);
        g_5030[4] = load_dll_bitmap("DIGITAL");
        g_5030[11] = load_dll_bitmap("RADSHIP");
        g_5030[0] = load_dll_bitmap("SYSTEMS");
        pump_sound();
        g_500a = CreatePatternBrush(g_5030[1]);
        if (colors_256)
            g = 0x60;
        else
            g = 0x40;
        radar_brushes[0] = CreateSolidBrush(PALETTERGB(0, g, 0));
        radar_brushes[7] = CreateSolidBrush(PALETTERGB(0, 0xc8, 0xff));
        radar_brushes[6] = CreateSolidBrush(RGB(0x80, 0xa0, 0xff));
        if (colors_256)
            g = 0x80;
        else
            g = 0x3f;
        radar_brushes[2] = CreateSolidBrush(PALETTERGB(0, g, 0xff));
        radar_brushes[4] = CreateSolidBrush(RGB(0xc0, 0xc0, 0xc0));
        radar_brushes[1] = CreateSolidBrush(RGB(0xff, 0xc0, 0x40));
        radar_brushes[5] = CreateSolidBrush(PALETTERGB(0xff, 0x40, 0));
        radar_dc = CreateCompatibleDC(main_dc);
        g_9402 = SelectObject(radar_dc, g_5030[9]);
        g_93cc = CreateCompatibleDC(main_dc);
        g_9400 = SelectObject(g_93cc, g_5030[11]);
        if (game_palette)
            g_9404 = SelectPalette(radar_dc, game_palette, 0);
        pump_sound();
        fn_11_0344();
        g_93d8 = 1;
    }
}

/* Draw one segment of a seven-segment digit [inferred]. */
/* 11:2dac */
void fn_11_2dac(HDC dc, int16_t seg, int16_t on, int16_t i)
{
    POINT pt;
    HPEN old;

    pt = g_6e38[i].f_16;
    if (on)
        old = SelectObject(dc, CreatePen(PS_SOLID, 1, g_6e38[i].f_0c));
    else
        old = SelectObject(dc, GetStockObject(BLACK_PEN));
    switch (seg) {
    case 0:
        MoveTo(dc, pt.x + 14, pt.y);
        LineTo(dc, pt.x + 29, pt.y);
        break;
    case 1:
        MoveTo(dc, pt.x + 29, pt.y);
        LineTo(dc, pt.x + 43, pt.y);
        LineTo(dc, pt.x + 43, pt.y + 14);
        break;
    case 2:
        MoveTo(dc, pt.x + 43, pt.y + 14);
        LineTo(dc, pt.x + 43, pt.y + 29);
        break;
    case 3:
        MoveTo(dc, pt.x + 29, pt.y + 43);
        LineTo(dc, pt.x + 43, pt.y + 43);
        LineTo(dc, pt.x + 43, pt.y + 29);
        break;
    case 4:
        MoveTo(dc, pt.x + 14, pt.y + 43);
        LineTo(dc, pt.x + 29, pt.y + 43);
        break;
    case 5:
        MoveTo(dc, pt.x + 14, pt.y + 43);
        LineTo(dc, pt.x, pt.y + 43);
        LineTo(dc, pt.x, pt.y + 29);
        break;
    case 6:
        MoveTo(dc, pt.x, pt.y + 14);
        LineTo(dc, pt.x, pt.y + 29);
        break;
    case 7:
        MoveTo(dc, pt.x + 14, pt.y);
        LineTo(dc, pt.x, pt.y);
        LineTo(dc, pt.x, pt.y + 14);
        break;
    }
    if (on)
        DeleteObject(SelectObject(dc, old));
    else
        SelectObject(dc, old);
}

/* Cheat keys [inferred]. */
/* 11:72e0 */
int16_t handle_cheat_key(int16_t key)
{
    switch (key) {
    case 'r':
        pilots[player_pilot].gun_powerup = 6;
        play_sound_at(0x20, ship_type, main_ship, 1);
        break;
    case 's':
        g_913e = 2;
        break;
    case 't':
        if (last_smart < 8)
            fn_13_adbe(main_ship, 0x16, 0x6d);
        break;
    case 'u':
        g_104a = 1;
        report_crime(main_ship, rand() % 10);
        break;
    case 'v':
        give_weapon(main_ship, 0x16);
        give_weapon(main_ship, 0x17);
        give_weapon(main_ship, 0x1a);
        play_sound(0x25);
        break;
    case 'w':
        g_104c[0].a = g_104c[0].a == 0;
        g_5018 = -1;
        break;
    case 'x':
        g_1048 = 0;
        break;
    case '1':
        if (g_9320 == 6) {
            fn_04_2da2();
            return smarts[main_ship].f_0da - race_laps - 1;
        }
        break;
    case '2':
        if (g_9320 == 7)
            g_6670[0].f_1a = -1;
        break;
    case '3':
        if (last_smart < 8)
            fn_13_adbe(main_ship, 4, 0x6a);
        break;
    case '4':
        if (last_smart < 8)
            fn_13_adbe(main_ship, 3, 0x69);
        break;
    case '5':
        if (in_demons_gate) {
            g_1318 = 1;
            object_records[14][main_ship].f_54 = 0;
            g_913e = 1;
            show_ship_message(main_ship, 7, 0, 0xb5);
        }
        break;
    case '6':
        smarts[main_ship].fuel = min(ship_classes[smarts[main_ship].cls].fuel_max,
                                 (int16_t)(smarts[main_ship].fuel + 250));
        play_sound_at(0x71, ship_type, main_ship, 1);
        break;
    case '7':
        g_104c[0].b = g_104c[0].b == 0;
        break;
    case '8':
        smarts[main_ship].resources += 100;
        play_sound_at(0x23, ship_type, main_ship, 1);
        break;
    case '9':
        pilots[player_pilot].thrust_powerup = 6;
        play_sound_at(0x20, ship_type, main_ship, 1);
        break;
    }
    return 0;
}

/* Draw the race clock (minutes and seconds) [inferred]. */
/* 11:1ef6 */
void fn_11_1ef6(int16_t force)
{
    char buf[4];
    char sbuf[4];
    char mbuf[4];
    HBRUSH oldbrush;
    HDC dc;
    HBITMAP oldbmp;
    int16_t i;
    int16_t sec;
    int16_t min;
    int16_t a;
    int16_t b;

    if (!fn_11_2120())
        return;
    g_934e = frame_count / 36;
    min = g_934e / 60;
    sec = g_934e % 60;
    if (sec != g_1868)
        force = 1;
    if (!force)
        return;
    g_1868 = sec;
    int_to_str(min, buf);
    if (min < 10) {
        lstrcpy(mbuf, " ");
        lstrcat(mbuf, buf);
    } else
        lstrcpy(mbuf, buf);
    int_to_str(sec, buf);
    if (sec < 10) {
        lstrcpy(sbuf, "0");
        lstrcat(sbuf, buf);
    } else
        lstrcpy(sbuf, buf);
    oldbrush = SelectObject(main_dc, CreateSolidBrush(RGB(0, 0xff, 0)));
    dc = CreateCompatibleDC(main_dc);
    oldbmp = SelectObject(dc, g_5030[4]);
    for (i = 0; i < lstrlen(mbuf); i++) {
        b = 10;
        a = mbuf[i];
        if (a > '/' && a < ':')
            BitBlt(main_dc, i * 10 + g_93c2 + 5, g_8e5a + 4, 10, 10, dc,
                   (a -= '0') * 10, 0, 0xc00746L);
        else
            PatBlt(main_dc, i * 10 - b + g_93c2 + 15, g_8e5a + 4, b, 10,
                   BLACKNESS);
    }
    for (i = 0; i < lstrlen(sbuf); i++) {
        b = sbuf[i];
        if (b > '/' && b < ':') {
            b -= '0';
            BitBlt(main_dc, (i + 3) * 10 + g_93c2, g_8e5a + 4, 10, 10, dc,
                   b * 10, 0, MERGECOPY);
        }
    }
    DeleteObject(SelectObject(main_dc, oldbrush));
    SelectObject(dc, oldbmp);
    DeleteDC(dc);
}

/* Key handler of the debriefing screen [inferred]. */
/* 11:7902 */
void fn_11_7902(int16_t msg, int16_t key, int32_t lparam)
{
    int16_t v;
    int16_t r;
    (void)lparam;

    if (g_8e62) {
        switch (msg) {
        case 0x101:
            if (g_90f8 && g_8e5e == 0)
                g_90f8 = 0;
            switch (key) {
            case 'S':
                play_sound(0x6e);
                play_sound(0x13);
                if (!run_ispace_dialog(4))
                    break;
                delete_demo_game();
                /* fall through */
            case 'D':
                fn_10_38e0();
                /* fall through */
            case 'C':
                g_939a = get_date(1);
                g_939e = get_date(0);
                if (g_95b8 >= 6 || g_120e != 0)
                    break;
                g_6e28 = now_ms;
                g_95b8 = 5;
                if (key == 'D')
                    g_9516 = 1;
                else
                    g_9516 = 0;
                break;
            case 'R':
                if (registration_state == 0 || registration_state == 1) {
                    play_sound(0x51);
                    if (fn_10_80a8())
                        check_registration(0);
                }
                break;
            case 0x1b:
                play_sound(0x6e);
                if (g_95b8 == 6) {
                    g_92d4 = 9;
                    break;
                }
                v = GetPrivateProfileInt(app_name, "Accept", 0, ini_name);
                if (registration_state == 2 && v != 42) {
                    play_sound(0x13);
                    run_ispace_dialog(0xb);
                    break;
                }
                if (game_state == 1)
                    break;
                if (g_120e != 0 || g_1212 == 0)
                    break;
                if (g_95b8 < 6) {
                    g_92e4 = 0;
                    play_sound(0x13);
                    r = run_ispace_dialog(1);
                    if (r == 0)
                        break;
                    if (r == 2) {
                        if (!load_game())
                            return;
                    } else
                        fn_10_38e0();
                    play_music(-1, 1);
                    if (g_8f70 < 2) {
                        g_95b8 = 6;
                        fn_15_0cb0();
                    } else {
                        g_95b8 = 7;
                        if (g_92e4 == 0)
                            wave_number = 0;
                        fn_06_1d9a();
                        open_nav_window(1);
                    }
                } else if (g_95b8 == 6)
                    g_92d4 = 9;
                break;
            case ' ':
                if (g_95b8 < 6 && g_120e == 0)
                    g_6e28 = now_ms;
                else if (g_92d4 < 2 && g_92d4 > 0)
                    fn_15_1584(1);
                break;
            }
            break;
        }
        g_8e62 = 0;
    }
}

/* 11:9daa */
void fn_11_9daa(int16_t type, int16_t n)
{
    int16_t i;

    if (g_238c)
        return;
    if (type == ship_type && smarts[n].fuel < 250)
        return;
    g_2408 = now_ms + 2000;
    VIEW(int32_t_u, g_238c, 0) = 0x60009L;    /* g_238c = 9, g_238e = 6 */
    for (i = 0; i <= last_smart; i++) {
        if (i == n && type == ship_type)
            continue;
        if (subgame_active && i != 0)
            continue;
        if (i & 1)
            object_records[ship_type][i].f_26 = 1;
        else
            object_records[ship_type][i].f_26 = -1;
        smarts[i].f_0e2 = 1;
        smarts[i].f_084 = now_ms + 3500;
    }
    if (!subgame_active) {
        for (i = 0; i < object_live_counts[8]; i++) {
            if (i == n && type == 8)
                continue;
            if (i & 1)
                object_records[8][i].f_26 = 1;
            else
                object_records[8][i].f_26 = -1;
            g_3d50[i].f_04 = now_ms + 3000;
        }
        fn_11_9078(type, n);
        if (in_demons_gate) {
            if (last_smart == 0) {
                object_records[14][main_ship].f_54 = 1;
                fn_13_adbe(main_ship, 0x13, 0xb4);
                for (i = 1; i < smarts[main_ship].weapon_count; i++)
                    if (smarts[main_ship].weapon[i] < 0x16)
                        give_weapon(1, smarts[main_ship].weapon[i]);
                smarts[1].f_024 = smarts[1].f_00a = smarts[main_ship].f_00a;
                object_records[14][1].vx = object_records[14][1].vy = smarts[1].fuel = 0;
                g_8e30 = now_ms + 15000;
                smarts[1].f_000 = 0;
            } else {
                object_records[14][main_ship].f_54 = 0;
                smarts[1].fuel = ship_classes[smarts[1].cls].fuel_max;
                smarts[1].f_054 = 14;
                smarts[1].f_056 = main_ship;
                smarts[1].f_052 = 2;
                smarts[1].f_094 = now_ms + 300;
            }
        }
    }
    if (type == ship_type)
        smarts[n].fuel -= 200;
}

/* Slow down object n [inferred]. */
/* 11:6874 */
void fn_11_6874(int16_t n)
{
    POINT d;

    if (object_records[ship_type][n].vx == 0 && object_records[ship_type][n].vy == 0)
        return;
    object_records[ship_type][n].f_26 = 0;
    if (smarts[n].f_090 < now_ms) {
        smarts[n].f_090 = now_ms + 250;
        if (smarts[n].f_002)
            fn_11_b09c(n, smarts[n].f_002 = 0);
    }
    d.x = -((int32_t)(int16_t)(object_records[ship_type][n].mass / 30 + smarts[n].thrust / 8
                  + smarts[n].drag + 30) * object_records[ship_type][n].vx
           / object_records[ship_type][n].mass);
    d.y = -((int32_t)(int16_t)(object_records[ship_type][n].mass / 30 + smarts[n].thrust / 8
                  + smarts[n].drag + 30) * object_records[ship_type][n].vy
           / object_records[ship_type][n].mass);
    if (abs_int16(object_records[ship_type][n].vx) < abs_int16(d.x))
        d.x = -object_records[ship_type][n].vx;
    if (abs_int16(object_records[ship_type][n].vy) < abs_int16(d.y))
        d.y = -object_records[ship_type][n].vy;
    if (d.x == 0 && d.y == 0) {
        if (object_records[ship_type][n].vx > 0)
            d.x = -1;
        else if (object_records[ship_type][n].vx < 0)
            d.x = 1;
        if (object_records[ship_type][n].vy > 0)
            d.y = -1;
        else if (object_records[ship_type][n].vy < 0)
            d.y = 1;
    }
    object_records[ship_type][n].vx += d.x;
    object_records[ship_type][n].vy += d.y;
}

/* Builds a bitmap for 0x50-record a [inferred]. */
/* 11:2ff6 */
HBITMAP fn_11_2ff6(int16_t a)
{
    HDC dc;
    HDC sdc = 0;
    HBITMAP bmp;
    HBITMAP src = 0;
    HBITMAP oldsrc = 0;
    HBITMAP old;
    HPALETTE oldpal = 0;
    HPALETTE oldspal = 0;
    int16_t kind;
    int16_t h;
    int16_t w = 0;
    int16_t s;
    int16_t bw;
    int16_t width;
    int16_t height;
    int16_t s2;
    int16_t bh;
    int16_t dy;
    int16_t by;
    int16_t sy;
    int16_t sx;
    BITMAP bm;

    if (a == 0)
        return 0;
    if ((weapon_types[a].f_12 == 0 || weapon_types[a].f_06 == -1) && a != 0x18) {
        bmp = load_dll_image(weapon_types[a].f_0a, 0, -1);
    } else {
        if (weapon_types[a].f_12) {
            w = weapon_types[a].shot_size;
            h = weapon_types[a].f_02;
        } else if (a == 0x18) {
            w = (pilots)[player_pilot].f_7a;
            h = (pilots)[player_pilot].f_7b;
        }
        if (weapon_types[a].f_1c) {
            switch (weapon_types[a].f_1c) {
            case 1:
            case 4:
                src = load_dll_image(0xbf, 0, -1);
                break;
            case 2:
                src = load_dll_image(0xc4, 0, -1);
                break;
            case 3:
                src = load_dll_image(0xc5, 0, -1);
                break;
            }
        } else if (a == 0x18)
            src = load_dll_image(0xbd, 0, -1);
        else
            src = 0;
        if (src) {
            GetObject(src, sizeof bm, &bm);
            bw = bm.bmWidth;
            bh = bm.bmHeight;
            if (a == 0x18)
                s = w;
            else
                s = w + w;
            height = max(bh, s);
            s2 = s;
            if (height > s2) {
                dy = (int16_t)(height - s2) / 2;
                by = 0;
            } else {
                by = (int16_t)(height - bh) / 2;
                dy = 0;
            }
            width = bw + s;
            sdc = CreateCompatibleDC(main_dc);
            if (game_palette)
                oldspal = SelectPalette(sdc, game_palette, 0);
            oldsrc = SelectObject(sdc, src);
        } else {
            kind = weapon_types[a].name_id;
            s2 = height = s = width =
                kind == 0xc4 || kind == 0xc6 || kind == 0xc3
                ? (int16_t)(weapon_types[a].shot_size * 4) / 3 : weapon_types[a].shot_size * 2;
            dy = by = bw = bh = 0;
        }
        bmp = CreateCompatibleBitmap(main_dc, width, height);
        dc = CreateCompatibleDC(main_dc);
        if (game_palette)
            oldpal = SelectPalette(dc, game_palette, 0);
        old = SelectObject(dc, bmp);
        PatBlt(dc, 0, 0, width, height, BLACKNESS);
        kind = weapon_types[a].name_id;
        if (w & 1) {
            w++;
            h = 4;
        } else
            h = 6;
        h = (int16_t)(h << display_size) >> 1;
        w = (int16_t)(w << display_size) >> 1;
        if (weapon_types[a].f_0e == 5 || kind == 0xc6 || kind == 0xc3) {
            sx = sy = h;
        } else {
            if (weapon_types[a].f_0e == 4)
                sx = (weapon_types[a].f_2e - 1) * (w + h) + h;
            else
                sx = w * 4 + h * 5;
            sy = h;
        }
        SetStretchBltMode(dc, 3);
        if (a == 0x18)
            StretchBlt(dc, 0, dy, s, s2, g_3a38[main_ship], sx, sy, w, w,
                       SRCCOPY);
        else
            StretchBlt(dc, 0, dy, s, s2, surface_dcs[weapon_types[a].surface], sx, sy, w, w,
                       SRCCOPY);
        if (src) {
            BitBlt(dc, s, by, bw, bh, sdc, 0, 0, SRCCOPY);
            if (game_palette)
                SelectPalette(sdc, oldspal, 0);
            SelectObject(sdc, oldsrc);
            DeleteDC(sdc);
            DeleteObject(src);
            src = 0;
        }
        if (game_palette)
            SelectPalette(dc, oldpal, 0);
        SelectObject(dc, old);
        DeleteDC(dc);
        dc = 0;
    }
    return bmp;
}

/* Redraws the radar view [inferred]. */
/* 11:33cc */
void redraw_radar(void)
{
    int16_t i;
    int16_t j;
    HBRUSH old;
    RECT r;
    int16_t got;

    if (radar_dc == 0 || !fn_11_2120())
        return;
    g_93d6 = (int16_t)(g_9008 * 1000) / (g_0a6c + 500);
    g_93d6 = g_93d6 > 26 ? 26 : g_93d6;
    got = 0;
    if (main_dc == 0) {
        got = 1;
        main_dc = GetDC(main_window);
    }
    if (race_mode)
        redraw_radar_ships();
    else {
        PatBlt(radar_dc, 0, 0, g_0a72, g_0a74, BLACKNESS);
        for (i = 0; i < g_9158; i++) {
            r.left = fn_11_1ab6(g_2400) * g_0a6c * g_0a64 / g_501c + g_5050;
            r.top = fn_11_1b44(g_2402) * g_0a6c * g_0a68 / g_5020 + g_5052;
            r.right = fn_11_1ab6((int32_t)g_2400 + (int16_t)(LO16(view_size) << view_shift))
                      * g_0a6c * g_0a64 / g_501c + g_5050;
            r.bottom = fn_11_1b44((int32_t)g_2402 + (int16_t)(HI16(view_size) << view_shift))
                       * g_0a6c * g_0a68 / g_5020 + g_5052;
            FrameRect(radar_dc, &r, radar_brushes[0]);
        }
        SetRect((RECT *)&radar_rect, g_5050 - g_0a72 / 2 + 1, g_5052 - g_0a74 / 2 + 1,
                g_0a72 / 2 + g_5050 - 1, g_0a74 / 2 + g_5052 - 1);
        old = SelectObject(radar_dc, radar_brushes[0]);
        for (i = g_9326; i <= ship_type; i++)
            for (j = 0; j < object_live_counts[i]; j++)
                if (object_records[i][j].f_18 == 0 && object_records[i][j].mass > 0)
                    object_records[i][j].draw_radar(i, j, radar_dc);
        SelectObject(radar_dc, old);
    }
    BitBlt(main_dc, LO16(view_size) / 2 - 0x2b, g_8e5a + 7, g_0a72, g_0a74, radar_dc,
           0, 0, SRCCOPY);
    if (got) {
        ReleaseDC(main_window, main_dc);
        main_dc = 0;
    }
}

/* Draws a bevelled frame of depth c around (l, t, rt, b); c == -1 gives a
 * depth-2 frame with a light grey fill [inferred]. */
/* 11:1774 */
void draw_bevel_frame(int16_t c, int16_t l, int16_t t, int16_t rt, int16_t b)
{
    RECT r;
    HPEN old;
    HBRUSH oldbr;
    int16_t i;
    int16_t fill;

    if (theme_bevel(main_dc, c, l, t, rt, b))
        return;
    if (c == -1) {
        c = 2;
        fill = 1;
    } else
        fill = 0;
    SetRect(&r, l, t, rt, b);
    old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, PALETTERGB(128, 128, 128)));
    MoveTo(main_dc, r.left, r.bottom);
    LineTo(main_dc, r.right, r.bottom);
    MoveTo(main_dc, r.left + 1, r.bottom - 1);
    LineTo(main_dc, r.right - 1, r.bottom - 1);
    LineTo(main_dc, r.right - 1, r.top);
    MoveTo(main_dc, r.left + c + 2, r.bottom - c - 3);
    LineTo(main_dc, r.left + c + 2, r.top + c + 2);
    LineTo(main_dc, r.right - c - 2, r.top + c + 2);
    if (c == 4) {
        MoveTo(main_dc, r.right, r.bottom);
        LineTo(main_dc, r.right, r.top);
    }
    DeleteObject(SelectObject(main_dc, old));
    if (c != 4) {
        old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
        MoveTo(main_dc, r.right, r.bottom);
        LineTo(main_dc, r.right, r.top);
        SelectObject(main_dc, old);
    }
    old = SelectObject(main_dc, GetStockObject(WHITE_PEN));
    MoveTo(main_dc, r.left + c + 2, r.bottom - c - 2);
    LineTo(main_dc, r.right - c - 2, r.bottom - c - 2);
    LineTo(main_dc, r.right - c - 2, r.top + c + 1);
    MoveTo(main_dc, r.left, r.bottom);
    LineTo(main_dc, r.left, r.top);
    LineTo(main_dc, r.right, r.top);
    MoveTo(main_dc, r.left + 1, r.bottom - 1);
    LineTo(main_dc, r.left + 1, r.top + 1);
    LineTo(main_dc, r.right - 1, r.top + 1);
    SelectObject(main_dc, old);
    old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, PALETTERGB(192, 192, 192)));
    if (fill)
        oldbr = SelectObject(main_dc, GetStockObject(LTGRAY_BRUSH));
    else
        oldbr = SelectObject(main_dc, GetStockObject(NULL_BRUSH));
    for (i = 0; i < c; i++)
        Rectangle(main_dc, i + r.left + 2, i + r.top + 2, r.right - i - 1,
                  r.bottom - i - 1);
    DeleteObject(SelectObject(main_dc, old));
    SelectObject(main_dc, oldbr);
    SetPixel(main_dc, r.right, r.top, PALETTERGB(128, 128, 128));
    SetPixel(main_dc, r.right - 1, r.top + 1, PALETTERGB(192, 192, 192));
    SetPixel(main_dc, r.left, r.bottom, PALETTERGB(192, 192, 192));
    SetPixel(main_dc, r.left + 1, r.bottom - 1, PALETTERGB(192, 192, 192));
}

/* Draws the line sets at DS:6b5c, 6bbc and 6cfc [inferred]. */
/* 11:a9ea */
void fn_11_a9ea(int16_t a)
{
    HPEN old;
    int16_t i;
    int16_t j;

    SetBkMode(main_dc, OPAQUE);
    if (g_1016 > 0)
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 2, RGB(0, 0, 0)));
    else {
        if (a) {
            if (g_1318 > 1)
                play_sound_at(0x22, g_6b5c[0].x, g_6b5c[0].y, 4);
            else
                play_sound_at(0x22, g_951e, g_9520, 1);
        }
        if (a && g_951e == 9)
            old = SelectObject(main_dc, CreatePen(PS_SOLID, 2, RGB(0, 255, 0)));
        else
            old = SelectObject(main_dc, CreatePen(PS_SOLID, 2, RGB(127, 255, 255)));
    }
    for (i = 1; i < abs_int16(g_1016); i++)
        draw_clipped_line(main_dc, g_6b5c[i - 1], g_6b5c[i]);
    DeleteObject(SelectObject(main_dc, old));
    if (g_1016 > 0)
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, RGB(0, 0, 0)));
    else if (a && g_951e == 9)
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, RGB(0, 255, 0)));
    else
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, RGB(127, 255, 255)));
    for (i = 0; i < g_9526; i++)
        for (j = 1; j < 5; j++)
            draw_clipped_line(main_dc, g_6bbc[i][j - 1], g_6bbc[i][j]);
    for (i = 0; i < g_9528; i++)
        for (j = 1; j < 3; j++)
            draw_clipped_line(main_dc, g_6cfc[i][j - 1], g_6cfc[i][j]);
    DeleteObject(SelectObject(main_dc, old));
    if (g_1016 > 0 && g_1036 == 0) {
        old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
        for (i = 0; i < g_9526; i++)
            for (j = 1; j < 5; j++)
                draw_clipped_line(main_dc, g_6bbc[i][j - 1], g_6bbc[i][j]);
        for (i = 0; i < g_9528; i++)
            for (j = 1; j < 3; j++)
                draw_clipped_line(main_dc, g_6cfc[i][j - 1], g_6cfc[i][j]);
        SelectObject(main_dc, old);
        g_1016 = -g_1016;
    } else if (g_1036 == 0) {
        g_1036 = 1;
        g_1016 = -g_1016;
    } else
        g_1036 = g_1016 = 0;
}

/* Spawns rings of 20-byte effect records around object n [inferred]. */
/* 11:8a42 */
void fn_11_8a42(int16_t type, int16_t n)
{
    int16_t w;
    int16_t m;
    int16_t j;
    int16_t i;
    int16_t k;
    int16_t sk;
    int16_t r;
    int16_t sr;
    int16_t k8;
    int16_t r8;
    int16_t step;
    int16_t delay;
    struct { POINT a, b; } rc;
    int16_t ok;

    w = 0x50;
    delay = 0x1e;
    ok = j = 0;
    if (type == ship_type) {
        for (j = 1; j < smarts[n].weapon_count; j++)
            if (smarts[n].weapon[j] == 1) {
                if (smarts[n].fuel > 70)
                    ok = 1;
                break;
            }
    } else
        ok = 1;
    if (!ok)
        return;
    if (type == ship_type)
        smarts[n].fuel += -70L * object_records[14][n].mass / 250;
    rc.b = object_records[type][n].pos;
    rc.a = object_records[type][n].screen_pos;
    for (k = 11, step = 0; k < (int16_t)(w * 10) / 14; k += 21, step++) {
        r = sqrt_step((int32_t)(int16_t)(w * w - k * k), (int32_t)(int16_t)(w - k / 4));
        k8 = k * 8;
        sk = SC(k);
        r8 = r * 8;
        sr = SC(r);
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x + k8;
                g_5170[i].x = rc.a.x + sk;
                g_5224[i].y = rc.b.y - r8;
                g_5170[i].y = rc.a.y - sr;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)(delay * step) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x + r8;
                g_5170[i].x = rc.a.x + sr;
                g_5224[i].y = rc.b.y - k8;
                g_5170[i].y = rc.a.y - sk;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((5 - step) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x + r8;
                g_5170[i].x = rc.a.x + sr;
                g_5224[i].y = rc.b.y + k8;
                g_5170[i].y = rc.a.y + sk;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((step + 5) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x + k8;
                g_5170[i].x = rc.a.x + sk;
                g_5224[i].y = rc.b.y + r8;
                g_5170[i].y = rc.a.y + sr;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((10 - step) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x - k8;
                g_5170[i].x = rc.a.x - sk;
                g_5224[i].y = rc.b.y - r8;
                g_5170[i].y = rc.a.y - sr;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((20 - step) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x - r8;
                g_5170[i].x = rc.a.x - sr;
                g_5224[i].y = rc.b.y - k8;
                g_5170[i].y = rc.a.y - sk;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((step + 15) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x - r8;
                g_5170[i].x = rc.a.x - sr;
                g_5224[i].y = rc.b.y + k8;
                g_5170[i].y = rc.a.y + sk;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((15 - step) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x - k8;
                g_5170[i].x = rc.a.x - sk;
                g_5224[i].y = rc.b.y + r8;
                g_5170[i].y = rc.a.y + sr;
                g_1e90[i].f_00 = g_1e90[i].f_0a = 1;
                g_1e90[i].f_02 = 10;
                g_1e90[i].f_10 = (int16_t)((step + 10) * delay) + now_ms;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_9430++;
                break;
            }
        j = i + 1;
    }
    for (m = 0; m < 2; m++) {
        for (i = j; i < 45; i++)
            if (g_1e90[i].f_00 == -1) {
                g_5224[i].x = rc.b.x;
                g_5170[i].x = rc.a.x;
                g_5224[i].y = rc.b.y;
                g_5170[i].y = rc.a.y;
                g_1e90[i].f_0a = -250;
                if (i > g_9434)
                    g_9434 = i;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = n;
                g_1e90[i].f_00 = 1;
                g_1e90[i].f_02 = 13;
                g_1e90[i].f_10 = (int16_t)((15 - step) * delay * m) + now_ms;
                g_9430++;
                break;
            }
        j = i + 1;
    }
}

/* Turns nearby 0x1c-records into kind 0x1b and builds its bitmap
 * [inferred]. */
/* 11:9078 */
void fn_11_9078(int16_t type, int16_t n)
{
    int16_t i;
    int16_t pa;
    int16_t pb;
    int16_t dist;
    int16_t j;
    BITMAP bm;
    HDC dc;
    HBITMAP bmp;
    HBITMAP oldbmp;
    HPALETTE oldpal = 0;
    int16_t found;
    int16_t ok;

    ok = 0;
    if (type == ship_type) {
        for (j = 1; j < smarts[n].weapon_count; j++)
            if (smarts[n].weapon[j] == 0xd || smarts[n].weapon[j] == 0x17) {
                ok = 1;
                break;
            }
    } else
        ok = 1;
    if (!ok)
        return;
    for (i = 0; i < object_live_counts[6]; i++) {
        if (g_6670[i + 4].r.right > 0 && weapon_types[g_6670[i + 4].f_04.x].lifetime > g_6670[i + 4].r.right
            && g_6670[i + 4].f_04.x != 0x1b
            && (dist = map_distance(&pa, &pb, object_records[type][n].pos,
                                  object_records[6][i].pos)) < 0x28a) {
            PatBlt(main_dc, object_records[6][i].screen_pos.x, object_records[6][i].screen_pos.y, object_records[6][i].size,
                   object_records[6][i].size, BLACKNESS);
            found = -1;
            for (j = 0; j < object_live_counts[6]; j++)
                if (g_6670[j + 4].r.right > 0 && weapon_types[g_6670[j + 4].f_04.x].lifetime > g_6670[j + 4].r.right
                    && g_6670[j + 4].f_04.x == 0x1b)
                    found = j;
            g_6670[i + 4].f_04.x = 0x1b;
            g_6670[i + 4].r.right = 1;
            g_6670[i + 4].r.bottom = weapon_types[0x1b].lifetime;
            weapon_types[0x1b].surface = 0x39;
            weapon_types[0x1b].f_2c = 5;
            object_records[6][i].on_destroy = fn_12_6a60;
            if (found == -1) {
                if (surface_dcs[weapon_types[0x1b].surface]) {
                    SelectObject(surface_dcs[weapon_types[0x1b].surface], surface_old_bitmaps[weapon_types[0x1b].surface]);
                    if (game_palette)
                        SelectPalette(surface_dcs[weapon_types[0x1b].surface],
                                      surface_old_palettes[weapon_types[0x1b].surface], 0);
                    DeleteDC(surface_dcs[weapon_types[0x1b].surface]);
                    surface_dcs[weapon_types[0x1b].surface] = 0;
                    DeleteObject(surface_bitmaps[weapon_types[0x1b].surface]);
                    surface_bitmaps[weapon_types[0x1b].surface] = 0;
                }
                bmp = load_dll_image(rand() % 3 + 0x294, 0, -1);
                dc = CreateCompatibleDC(main_dc);
                surface_dcs[weapon_types[0x1b].surface] = CreateCompatibleDC(main_dc);
                if (game_palette) {
                    surface_old_palettes[weapon_types[0x1b].surface] =
                        SelectPalette(surface_dcs[weapon_types[0x1b].surface], game_palette, 0);
                    oldpal = SelectPalette(dc, game_palette, 0);
                }
                GetObject(bmp, sizeof bm, &bm);
                object_records[6][i].size = bm.bmHeight;
                if (bm.bmHeight & 1)
                    object_records[6][i].frame_gap = 5;
                else
                    object_records[6][i].frame_gap = 6;
                surface_bitmaps[weapon_types[0x1b].surface] = CreateCompatibleBitmap(main_dc,
                    object_records[6][i].frame_gap * 2 + object_records[6][i].size,
                    object_records[6][i].frame_gap * 2 + object_records[6][i].size);
                oldbmp = SelectObject(dc, bmp);
                surface_old_bitmaps[weapon_types[0x1b].surface] = SelectObject(surface_dcs[weapon_types[0x1b].surface],
                                                        surface_bitmaps[weapon_types[0x1b].surface]);
                PatBlt(surface_dcs[weapon_types[0x1b].surface], 0, 0,
                       object_records[6][i].frame_gap * 2 + object_records[6][i].size,
                       object_records[6][i].frame_gap * 2 + object_records[6][i].size, BLACKNESS);
                BitBlt(surface_dcs[weapon_types[0x1b].surface], object_records[6][i].frame_gap,
                       object_records[6][i].frame_gap, object_records[6][i].size, object_records[6][i].size, dc,
                       0, 0, SRCCOPY);
                SelectObject(dc, oldbmp);
                if (game_palette)
                    SelectPalette(dc, oldpal, 0);
                DeleteDC(dc);
                DeleteObject(bmp);
                rescale_surface(weapon_types[0x1b].surface, -1, -1, -1);
                object_records[6][i].world_size = object_records[6][i].size * 8;
                if (object_records[6][i].size & 1) {
                    object_records[6][i].size = (int16_t)((object_records[6][i].size + 1) << display_size) >> 1;
                    object_records[6][i].frame_gap = (int16_t)(4 << display_size) >> 1;
                } else
                    object_records[6][i].frame_gap = (int16_t)(6 << display_size) >> 1;
            } else {
                object_records[6][i].size = object_records[6][found].size;
                object_records[6][i].frame_gap = object_records[6][found].frame_gap;
            }
        }
    }
}

/* Paints the target panel (control 0xd2) and the weapon panel (control
 * 0xdc) [inferred]. */
/* 11:238e */
void fn_11_238e(HWND hwnd, HDC dc)
{
    BITMAP bm;
    HFONT oldfont;
    HPEN oldpen;
    COLORREF oldcolor;
    char buf[140];
    char tmp[48];
    HDC memdc;
    HBITMAP oldbmp;
    HPALETTE oldpal2 = 0;
    HPALETTE oldpal = 0;
    RECT rc;
    int16_t id;
    int16_t rel = 0;
    int16_t xoff;
    int16_t yoff;
    int16_t type;
    int16_t n;
    int16_t got;
    int16_t kind;

    got = 0;
    if (dc == 0) {
        got = 1;
        dc = GetDC(hwnd);
    }
    if (game_palette)
        oldpal = SelectPalette(dc, game_palette, 0);
    id = GetDlgCtrlID(hwnd);
    GetClientRect(hwnd, &rc);
    PatBlt(dc, 0, 0, rc.right, rc.bottom, BLACKNESS);
    switch (id) {
    case 0xd2:
        oldfont = SelectObject(dc, arial_font);
        SetTextAlign(dc, TA_LEFT);
        SetBkMode(dc, TRANSPARENT);
        if (color_bits == 1)
            oldcolor = SetTextColor(dc, RGB(255, 255, 255));
        else
            oldcolor = SetTextColor(dc, RGB(0, 255, 0));
        switch (info_mode) {
        case 2:
            if (race_mode) {
                draw_race_hud(dc, 1, 1);
                break;
            }
            if (!fn_03_0000(type = g_6e38[0].f_1a.b, n = g_6e38[0].f_1a.a) && !fn_13_371c(type, n))
                g_9498++;
            fn_11_2ce6(dc, 0);
            fn_13_58dc(dc, 1);
            if (LO16(view_size) < 700) {
                xoff = 12;
                lstrcpy(buf, "");
            } else {
                xoff = 15;
                LoadString(lang_module, 0x3a2, tmp, 40);
                lstrcpy(buf, tmp);
            }
            LoadString(lang_module, 0x3a3, tmp, 40);
            lstrcat(buf, tmp);
            if (g_0a62 == 0)
                LoadString(lang_module, 0x3a4, tmp, 40);
            else
                LoadString(lang_module, 0x3a5, tmp, 40);
            lstrcat(buf, tmp);
            lstrcat(buf, ")");
            TextOut(dc, 1, 0, buf, lstrlen(buf));
            SetTextAlign(dc, TA_RIGHT);
            TextOut(dc, g_5024 - xoff, 0x12, g_9628, lstrlen(g_9628));
            if (ship_type == g_6e38[0].f_1a.b) {
                rel = attitude_to(g_6e38[0].f_1a.a, main_ship);
                if (rel > 80)
                    SetTextColor(dc, PALETTERGB(0, 0xb9, 0xff));
                else if (rel < -80)
                    SetTextColor(dc, PALETTERGB(0xff, 0x6e, 0));
                else
                    SetTextColor(dc, PALETTERGB(0xaa, 0xaa, 0xaa));
            } else
                SetTextColor(dc, RGB(0, 128, 0));
            TextOut(dc, g_5024 - xoff, 0x20, g_8718, lstrlen(g_8718));
            TextOut(dc, g_5024 - xoff, 0x2e, g_960a, lstrlen(g_960a));
            if (g_6e38[0].f_1a.b == ship_type) {
                format_attitude(rel);
                TextOut(dc, g_5024 - xoff, 0x3c, attitude_text, lstrlen(attitude_text));
            }
            break;
        case 3:
            fn_11_2ce6(dc, 1);
            fn_13_58dc(dc, 1);
            if (LO16(view_size) < 700)
                xoff = 12;
            else
                xoff = 15;
            LoadString(lang_module, 0x3a1, tmp, 40);
            lstrcpy(buf, tmp);
            TextOut(dc, 1, 0, buf, lstrlen(buf));
            SetTextAlign(dc, TA_LEFT);
            if (g_6e38[1].f_1a.b == ship_type) {
                rel = attitude_to(g_6e38[1].f_1a.a, main_ship);
                if (rel > 80)
                    SetTextColor(dc, PALETTERGB(0, 0xb9, 0xff));
                else if (rel < -80)
                    SetTextColor(dc, PALETTERGB(0xff, 0x6e, 0));
                else
                    SetTextColor(dc, PALETTERGB(0xaa, 0xaa, 0xaa));
                TextOut(dc, 1, 0x12, message_sender, lstrlen(message_sender));
                format_attitude(rel);
                if (g_6e38[1].f_1a.a != main_ship)
                    TextOut(dc, 1, 0x20, attitude_text, lstrlen(attitude_text));
            } else {
                SetTextColor(dc, RGB(0, 128, 0));
                TextOut(dc, 1, 0x12, message_sender, lstrlen(message_sender));
            }
            SetTextColor(dc, RGB(255, 255, 0));
            TextOut(dc, 1, 0x2e, message_line1, lstrlen(message_line1));
            TextOut(dc, 1, 0x3c, message_line2, lstrlen(message_line2));
            oldpen = SelectObject(dc, CreatePen(PS_SOLID, 1, RGB(0, 128, 0)));
            MoveTo(dc, 0, 14);
            LineTo(dc, 80, 14);
            DeleteObject(SelectObject(dc, oldpen));
            break;
        case 4:
            LoadString(lang_module, 0x3a0, tmp, 40);
            lstrcpy(buf, tmp);
            TextOut(dc, 1, 0, buf, lstrlen(buf));
            if (frame_rate == 1200) {
                LoadString(lang_module, 0x88f, buf, 140);
                lstrcpy(buf, buf);
            } else {
                int_to_str(frame_rate, buf);
                LoadString(lang_module, 0x39f, tmp, 40);
                lstrcat(buf, tmp);
                LoadString(lang_module, 0x890, tmp, 40);
                lstrcat(buf, tmp);
            }
            TextOut(dc, 1, 0x16, buf, lstrlen(buf));
            int_to_str(g_059a, buf);
            LoadString(lang_module, 0x39f, tmp, 40);
            lstrcat(buf, tmp);
            LoadString(lang_module, 0x891, tmp, 40);
            lstrcat(buf, tmp);
            TextOut(dc, 1, 0x26, buf, lstrlen(buf));
            break;
        }
        SetTextColor(dc, oldcolor);
        SelectObject(dc, oldfont);
        if (info_mode != 3) {
            oldpen = SelectObject(dc, CreatePen(PS_SOLID, 1, RGB(0, 128, 0)));
            MoveTo(dc, 0, 14);
            LineTo(dc, rc.right, 14);
            DeleteObject(SelectObject(dc, oldpen));
        }
        break;
    case 0xdc:
        oldfont = SelectObject(dc, arial_font);
        SetTextAlign(dc, TA_LEFT);
        SetBkMode(dc, TRANSPARENT);
        oldcolor = SetTextColor(dc, RGB(255, 0, 0));
        LoadString(lang_module, 0x3a6, tmp, 40);
        lstrcpy(buf, tmp);
        TextOut(dc, 1, 0, buf, lstrlen(buf));
        if (weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].f_12
            && weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].fuel_cost == 0) {
            int_to_str(smarts[main_ship].ammo[smarts[main_ship].weapon_sel], buf);
            lstrcat(buf, " - ");
            LoadString(lang_module,
                       weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].name_id,
                       tmp, 40);
            lstrcat(buf, tmp);
        } else {
            kind = weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].name_id;
            if (kind != 0xc9 && kind != 0xba && kind != 0xbc)
                LoadString(lang_module, 0x3a7, buf, 40);
            else
                lstrcpy(buf, "");
            LoadString(lang_module, kind, tmp, 40);
            lstrcat(buf, tmp);
        }
        TextOut(dc, 1, 0x11, buf, lstrlen(buf));
        SetTextColor(dc, oldcolor);
        SelectObject(dc, oldfont);
        oldpen = SelectObject(dc, CreatePen(PS_SOLID, 1, RGB(255, 0, 255)));
        MoveTo(dc, 0, 15);
        LineTo(dc, rc.right, 15);
        DeleteObject(SelectObject(dc, oldpen));
        if (g_5030[8]) {
            GetObject(g_5030[8], sizeof bm, &bm);
            memdc = CreateCompatibleDC(main_dc);
            oldbmp = SelectObject(memdc, g_5030[8]);
            if (game_palette)
                oldpal2 = SelectPalette(memdc, game_palette, 0);
            kind = weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].name_id;
            if (weapon_types[(int)smarts[main_ship].weapon[smarts[main_ship].weapon_sel]].f_12
                && kind != 0xc4 && kind != 0xc6 && kind != 0xcb)
                yoff = 0x1c;
            else if (kind == 0xcb)
                yoff = 0x28;
            else
                yoff = 0x23;
            BitBlt(dc, g_5026 / 2 - bm.bmWidth / 2, yoff, bm.bmWidth,
                   bm.bmHeight, memdc, 0, 0, SRCPAINT);
            SelectObject(memdc, oldbmp);
            if (oldpal2)
                SelectPalette(memdc, oldpal2, 0);
            DeleteDC(memdc);
        }
        break;
    }
    if (oldpal)
        SelectPalette(dc, oldpal, 0);
    if (got) {
        ReleaseDC(hwnd, dc);
        dc = 0;
    }
}

/* Picks the best target in range and in the facing direction of object
 * (type, n), for weapon kind 3 [inferred]. */
/* 11:9fdc */
void fn_11_9fdc(int16_t type, int16_t n)
{
    int16_t bt;
    int16_t bn = 0;
    int16_t best;
    int16_t i;
    int16_t j;
    int16_t dir;
    int16_t range;
    int16_t pa;
    int16_t pb;
    int16_t dist;
    int16_t val;
    int16_t ok;

    ok = 0;
    if (type == ship_type) {
        for (i = 1; i < smarts[n].weapon_count; i++)
            if (smarts[n].weapon[i] == 3 && smarts[n].fuel > weapon_types[3].fuel_cost) {
                ok = 1;
                break;
            }
    } else
        ok = 1;
    if (!ok)
        return;
    range = min(object_records[type][n].f_50 * 4, LO16(view_size) / 2);
    if (type == ship_type && n == main_ship)
        range = max(range, 150);
    bt = -1;
    best = 0;
    for (i = g_9326; i <= ship_type; i++) {
        if (i != 5 && i != 12) {
            for (j = 0; j < object_live_counts[i]; j++) {
                if (object_records[i][j].f_18 == 0 && (i != type || j != n)
                    && (dist = map_distance(&pa, &pb, object_records[type][n].pos,
                                          object_records[i][j].pos)) < range
                    && object_records[type][n].heading >= (int16_t)((dir = vector_heading(pa, pb)) - 1)
                    && object_records[type][n].heading <= (int16_t)(dir + 1)) {
                    val = object_records[i][j].mass;
                    if (type == 14 && smarts[n].f_038 == 1 && smarts[n].goal.a == i
                        && smarts[n].goal.b == j)
                        val *= 4;
                    val = (int32_t)(int16_t)(range - dist) * val / range;
                    if (object_records[i][j].mass > best) {
                        bt = i;
                        bn = j;
                        best = object_records[i][j].mass;
                    }
                }
            }
        }
    }
    if (bt >= 0) {
        if (type == 14)
            smarts[n].fuel = max((int16_t)(smarts[n].fuel - weapon_types[3].fuel_cost), 0);
        fn_11_a234(type, n, bt, bn);
    }
    if (type == 6 && g_6670[n + 4].r.left == bt && bt == ship_type
        && g_6670[n + 4].r.top == bn)
        g_6670[n + 4].r.right = weapon_types[g_6670[n + 4].f_04.x].lifetime - 1;
}

/* Object (type, n) hits object (tt, tn) with its beam [inferred]. */
/* 11:a234 */
void fn_11_a234(int16_t type, int16_t n, int16_t tt, int16_t tn)
{
    POINT a;
    POINT b;
    POINT pa;
    POINT pb;
    int16_t dmg;

    if (g_1016)
        return;
    g_9520 = n;
    g_951e = type;
    if (object_live_counts[type] <= n) {
        g_9498++;
        return;
    }
    play_sound_at(0x22, g_951e, g_9520, 1);
    if (type == ship_type) {
        a.x = g_7b60[smarts[n].cls][object_records[type][n].heading].x * 8
              + object_records[type][n].pos.x;
        a.y = g_7b60[smarts[n].cls][object_records[type][n].heading].y * 8
              + object_records[type][n].pos.y;
    } else {
        a.x = object_records[type][n].world_size / 2 + object_records[type][n].pos.x;
        a.y = object_records[type][n].world_size / 2 + object_records[type][n].pos.y;
    }
    b.x = object_records[tt][tn].world_size / 2 + object_records[tt][tn].pos.x;
    b.y = object_records[tt][tn].world_size / 2 + object_records[tt][tn].pos.y;
    pa = world_to_screen(a);
    draw_lightning(pa, pb = world_to_screen(b), type);
    if (type == 9)
        dmg = rand() % (object_records[type][n].f_50 / 2) + object_records[type][n].f_50 / 3;
    else
        dmg = object_records[type][n].f_50;
    if (type == 9 && tt == 0)
        fn_07_2512(tn, 0);
    damage_object(tt, tn, g_943a = type, g_943c = n, dmg / 2 + 2000);
    if (tt != ship_type)
        object_records[tt][tn].f_50 = (int16_t)(dmg * 3) / 5;
    if (type == ship_type && n == main_ship)
        dmg /= 3;
    object_records[type][n].f_50 -= dmg;
    if (type == ship_type && ship_classes[smarts[n].cls].team == 7) {
        object_records[tt][tn].f_50 = 0;
        object_records[type][n].f_50 = 0;
    }
}

/* Blits the 16 cells of object n's ring sprite (a: second row) [inferred]. */
/* 11:b09c */
void fn_11_b09c(int16_t n, int16_t a)
{
    int16_t i;
    int16_t h;
    int16_t g;
    int16_t x;
    int16_t y;
    int16_t cls;
    int16_t idx;
    int16_t off;
    int16_t sz;
    int16_t flag;

    flag = 1;
    cls = smarts[n].cls;
    g = object_records[ship_type][n].frame_gap;
    h = object_records[ship_type][n].size;
    if (a)
        object_records[ship_type][n].f_2f = smarts[n].thrust / 20;
    else
        object_records[ship_type][n].f_2f = 0;
    if (smarts[n].f_010 > 0 && smarts[n].f_010 < 7)
        flag = 0;
    if (smarts[n].f_0e4) {
        if (subgame_active)
            sz = display_size * 6 + 3;
        else
            sz = SC(9);
        for (i = 0; i < 16; i++) {
            if (flag || object_records[ship_type][n].heading == i) {
                if (i < 5) {
                    x = ship_classes[cls].f_50[i].x;
                    y = ship_classes[cls].f_50[i].y;
                } else if (i < 9) {
                    x = ship_classes[cls].f_50[8 - i].x;
                    y = h - ship_classes[cls].f_50[8 - i].y - sz;
                } else if (i < 12) {
                    x = h - ship_classes[cls].f_50[i - 8].x - sz;
                    y = h - ship_classes[cls].f_50[i - 8].y - sz;
                } else {
                    x = h - ship_classes[cls].f_50[16 - i].x - sz;
                    y = ship_classes[cls].f_50[16 - i].y;
                }
                idx = n + 40;
                if (smarts[n].f_010 > 3)
                    off = g + h;
                else
                    off = 0;
                if (flag == 0) {
                    BitBlt(surface_dcs[idx], h * 16 + g * 17 + x, y + g, sz, sz,
                           surface_dcs[34], sz * i, (n * 2 + a) * sz, SRCCOPY);
                    BitBlt(surface_dcs[idx], h * 16 + g * 17 + x, g * 2 + y + h, sz, sz,
                           surface_dcs[34], sz * i, (n * 2 + a) * sz, SRCCOPY);
                } else
                    BitBlt(surface_dcs[idx], (g + h) * i + x + g, off + y + g, sz, sz,
                           surface_dcs[34], sz * i, (n * 2 + a) * sz, SRCCOPY);
            }
        }
    }
}

/* Builds and draws a random lightning bolt from a to b with side branches (type 9: green) [inferred]. */
/* 11:a4a6 */
void draw_lightning(POINT a, POINT b, int16_t type)
{
    POINT d;
    POINT p;
    int16_t i;
    int16_t len;
    int16_t seg;
    int16_t j;
    int16_t k;
    HGDIOBJ old;

    srand((uint16_t)GetCurrentTime());
    g_9526 = g_9528 = 0;
    seg = 30;
    p.x = -(d.y = b.y - a.y);
    p.y = d.x = b.x - a.x;
    len = sqrt_step((int32_t)d.y * d.y + (int32_t)d.x * d.x,
                     (int32_t)(int16_t)(abs_int16(d.x) + abs_int16(d.y)));
    if (len / seg > 22) {
        seg = 50;
        if (len / seg > 22)
            return;
    }
    for (i = 0; i < len / seg; i++) {
        if (i > 0) {
            g_6b5c[i].x = (int32_t)(int16_t)(rand() % 10 + (i + 1) * seg - 5) * d.x / len
                        + (int32_t)(rand() % 26 - 13) * p.x / len + a.x;
            g_6b5c[i].y = (int32_t)(int16_t)(rand() % 10 + (i + 1) * seg - 5) * d.y / len
                        + (int32_t)(rand() % 26 - 13) * p.y / len + a.y;
        } else
            g_6b5c[0] = a;
        if (rand() % 3 == 0) {
            g_6bbc[g_9526][0] = g_6b5c[i];
            for (j = 1; j < 5; j++) {
                g_6bbc[g_9526][j].x = (int32_t)(int16_t)((i % 2 * 32 - 16) * j + rand() % 24 - 12) * p.x / len
                    + (int32_t)(int16_t)(rand() % 15 + j * 15) * d.x / len + g_6b5c[i].x;
                g_6bbc[g_9526][j].y = (int32_t)(int16_t)(rand() % 24 + (i % 2 * 32 - 16) * j - 12) * p.y / len
                    + (int32_t)(int16_t)(rand() % 15 + j * 15) * d.y / len + g_6b5c[i].y;
            }
            g_9526++;
            if (g_9526 > 16)
                return;
            if (rand() % 5 <= 3) {
                g_6cfc[g_9528][0] = g_6bbc[g_9526 - 1][2];
                for (k = 1; k < 3; k++) {
                    g_6cfc[g_9528][k].x = (int32_t)(int16_t)(((k + 2) * (i % 2) * 2 - k) * 12 + rand() % 16 - 32) * p.x / len
                        + (int32_t)(int16_t)(rand() % 15 + (k + 2) * 15) * d.x / len + g_6cfc[g_9528][0].x;
                    g_6cfc[g_9528][k].y = (int32_t)(int16_t)(rand() % 16 + ((k + 2) * (i % 2) * 2 - k) * 12 - 32) * p.y / len
                        + (int32_t)(int16_t)(rand() % 15 + (k + 2) * 15) * d.y / len + g_6cfc[g_9528][0].y;
                }
                g_9528++;
            }
        }
    }
    g_6b5c[i] = b;
    if (type == 9)
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 2, RGB(0, 255, 0)));
    else
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 2, RGB(195, 255, 255)));
    for (j = 1; j < (int16_t)(i + 1); j++)
        draw_clipped_line(main_dc, g_6b5c[j - 1], g_6b5c[j]);
    DeleteObject(SelectObject(main_dc, old));
    if (type == 9)
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, RGB(0, 255, 0)));
    else
        old = SelectObject(main_dc, CreatePen(PS_SOLID, 1, RGB(195, 255, 255)));
    for (j = 0; j < g_9526; j++)
        for (k = 1; k < 5; k++)
            draw_clipped_line(main_dc, g_6bbc[j][k - 1], g_6bbc[j][k]);
    for (j = 0; j < g_9528; j++)
        for (k = 1; k < 3; k++)
            draw_clipped_line(main_dc, g_6cfc[j][k - 1], g_6cfc[j][k]);
    DeleteObject(SelectObject(main_dc, old));
    g_1016 = i + 1;
}

/* Finds the earliest crossing of ship i's path with a link segment (best time into f90) and reflects its velocity into f88/f8a [inferred]. */
/* 11:5626 */
void fn_11_5626(int16_t i)
{
    int32_t A;
    int32_t B;
    int32_t C;
    int32_t D;
    int32_t E;
    int32_t F;
    int32_t G;
    int32_t t;
    int32_t H;
    int32_t best;
    int32_t den;
    int32_t u;
    int16_t j;

    best = 50000L;
    if (g_9320 != 6 || g_9eb5 != 0)
        return;
    C = (int32_t)gun_shots[i].z[1][2];
    D = (int32_t)gun_shots[i].z[1][3];
    if (C == 0)
        C = 1;
    if (D == 0)
        D = 1;
    approx_hypot(C, D);
    for (j = 0; j < g_9eb9[g_9322]; j++) {
        if (g_9ec2[g_9322][j] != j) {
            A = (int32_t)(int16_t)(object_records[8][j + 2].pos.x - gun_shots[i].pos_x[0][0] + 56);
            B = (int32_t)(int16_t)(object_records[8][j + 2].pos.y - gun_shots[i].pos_y[0][0] + 56);
            E = (int32_t)(int16_t)(object_records[8][g_9ec2[g_9322][j] + 2].pos.x - object_records[8][j + 2].pos.x + 56);
            F = (int32_t)(int16_t)(object_records[8][g_9ec2[g_9322][j] + 2].pos.y - object_records[8][j + 2].pos.y + 56);
            G = (int32_t)approx_hypot(E, F);
            den = E * D - F * C;
            if (den == 0)
                den = 1;
            H = (C * B - D * A) / 20 * G / den * 20;
            if (H >= 0 && H <= G) {
                if (abs32(D) < abs32(C))
                    t = (H * E / G + A) / C;
                else
                    t = (H * F / G + B) / D;
                if (t >= 0 && t < best) {
                    best = t;
                    u = (F * C - E * D) / G;
                    gun_shots[i].f_88 = C - u * F * 2 / G;
                    gun_shots[i].f_8a = u * E * 2 / G + D;
                }
            }
        }
    }
    if (best != 50000L)
        gun_shots[i].f_90 = best + g_05cc;
}

/* Ship n's thrust step: afterburner on Ctrl (a != 1 also applies thrust to the velocity and checks for a hard turn) [inferred]. */
/* 11:63b4 */
void fn_11_63b4(int16_t n, int16_t a)
{
    int16_t j;
    int16_t k;
    int16_t key;
    int16_t e;
    int16_t p = 0;
    int16_t m;
    int16_t s = 0;
    int16_t t;
    POINT v;
    POINT dv;
    char buf[40];
    int32_t len;
    int32_t cr;
    int32_t tq;

    if (g_9e49 >= 1 && g_9e49 <= 6 && n == ambulance_ship && subgame_active == 0)
        return;
    if (smarts[n].f_090 < now_ms) {
        smarts[n].f_090 = now_ms + 250;
        if (smarts[n].f_002 == 0) {
            fn_11_b09c(n, smarts[n].f_002 = 1);
            object_records[ship_type][n].f_26 = 0;
            smarts[n].f_012 = 0;
            fn_13_6716(n);
        }
    }
    if (play_mode)
        key = 0;
    else
        key = GetAsyncKeyState(VK_CONTROL);
    if (n == main_ship && g_103e)
        g_952a = 1;
    if (smarts[n].f_060 < 4) {
        if ((((key & 0x8000) && n == main_ship) || g_952a) && smarts[n].fuel >= 30) {
            if (object_records[ship_type][n].on_screen != 0) {
                play_sound_at(0x29, ship_type, n, 1);
                for (j = 0; j < 10; j++)
                    for (k = 0; k < 4; k++) {
                        g_5b28[j][k].f_0c = 0;
                        g_5b28[j][k].q.x = g_5b28[j][k].q.y = -100;
                    }
                g_9512 = ship_type;
                g_9514 = n;
                g_9510 = 0;
                if (play_mode != 0 && play_mode != 2 && n == main_ship && smarts[n].f_03a == 5
                    && smarts[n].f_006 == 8 && g_3d50[smarts[n].f_008].f_0a == -3) {
                    LoadString(lang_module, 0x203, buf, 40);
                    lstrcpy(g_8630, buf);
                    LoadString(lang_module, 0x204, buf, 40);
                    lstrcat(g_8630, buf);
                    g_058c = 1;
                    g_05c0 = now_ms + 1200;
                }
                if (smarts[n].f_060 && (n != main_ship || play_mode))
                    smarts[n].f_060 = 0x1c;
                else
                    smarts[n].f_060 = 8;
            }
            smarts[n].throttle = 5;
            smarts[n].fuel -= 25;
        }
    }
    if (a != 1) {
        e = object_records[ship_type][n].heading;
        m = object_records[ship_type][n].mass;
        p = smarts[n].throttle;
        if (p > 1 && smarts[n].f_03a == 5)
            p += 2;
        s = smarts[n].thrust;
        if (smarts[n].pilot != -1)
            s = (int32_t)((pilots[smarts[n].pilot].thrust_powerup + 10) * 10) * s / 100;
        if (smarts[n].system_pct[2] == 0)
            s /= 3;
        else if (smarts[n].fuel == 0)
            s /= 3;
        else if (smarts[n].system_pct[2] < 35)
            s -= (int16_t)((40 - smarts[n].system_pct[2]) * s) >> 6;
        if (s < 1)
            s = 1;
        t = smarts[n].drag;
        v = VIEW(POINT_u, object_records[ship_type][n].vx, 0);
        dv.x = (int16_t)(heading_vectors[e].x * s * p - t * v.x) / m;
        dv.y = (int16_t)(heading_vectors[e].y * s * p - t * v.y) / m;
        object_records[ship_type][n].vx += dv.x;
        object_records[ship_type][n].vy += dv.y;
        if (g_9320 == 6 && g_1c3e < now_ms && g_9eb5 == 0) {
            len = approx_hypot((int32_t)v.x, (int32_t)v.y);
            cr = ((int32_t)dv.y * v.x - (int32_t)dv.x * v.y) / len;
            tq = cr * object_records[14][n].mass;
            if (p > 2)
                tq /= 3;
            if (abs32(tq) > 2950 && abs32(cr * 5) < len) {
                if (rand() % 1000 + 3100 < abs32(tq))
                    play_sound_at(0x28, 0xe, n, 1);
                g_1c3e = now_ms + 1500;
            }
        }
    }
    object_records[ship_type][n].f_2f = (int16_t)(s * p) / 20;
}

/* Race HUD: lap count, position line, lap times and the start countdown [inferred]. */
/* 11:41bc */
void draw_race_hud(HDC dc, int16_t a, int16_t b)
{
    char buf1[240];
    char buf2[200];
    int16_t i;
    int16_t rank;
    int16_t left;
    int16_t laps;
    DWORD tm;
    int32_t col;
    POINT pt;
    char buf3[6];

    if (b) {
        if (a)
            SetBkMode(dc, TRANSPARENT);
        else
            SetBkMode(dc, OPAQUE);
        if (a) {
            int_to_str(race_laps, buf1);
            append_lang_string(0x892, buf1);
            lstrcat(buf1, g_38c8);
            for (i = lstrlen(g_38c8) - 1; i > 2; i--)
                if (g_38c8[i] == '-') {
                    g_38c8[i - 1] = 0;
                    break;
                }
            TextOut(dc, 1, 0, buf1, lstrlen(buf1));
        }
        SetTextColor(dc, RGB(255, 255, 0));
        race_position();
        format_ordinal(g_9684, buf1);
        append_lang_string(0x893, buf1);
        if (g_9eb4 == 0)
            rank = 1;
        else if (smarts[main_ship].f_0da < 0)
            rank = -smarts[main_ship].f_0da;
        else
            rank = smarts[main_ship].f_0da + 1;
        left = race_laps - rank + 1;
        if (left != 0 && object_records[14][main_ship].f_51 == 0) {
            lstrcat(buf1, " ");
            if (left == 1)
                append_lang_string(0x894, buf1);
            else {
                int_to_str(left, buf2);
                lstrcat(buf1, buf2);
                append_lang_string(0x895, buf1);
            }
        }
        if (lstrcmp(g_9628, buf1) != 0) {
            buf1[30] = 0;
            lstrcpy(g_9628, buf1);
            PatBlt(dc, 1, 18, 270, 14, BLACKNESS);
        }
        TextOut(dc, 1, 18, g_9628, lstrlen(g_9628));
        SetTextColor(dc, RGB(0, 255, 0));
    }
    if (g_9eb4 != 0 && b != 0) {
        if (g_9e90[main_ship] != 0) {
            LoadString(lang_module, 0x896, buf1, 240);
            format_race_time(0, g_9e90[main_ship], buf2);
            lstrcat(buf1, buf2);
            TextOut(dc, 1, 32, buf1, lstrlen(buf1));
        }
        if (object_records[14][main_ship].f_51)
            laps = race_laps;
        else if (smarts[main_ship].f_0da < 0)
            laps = -smarts[main_ship].f_0da;
        else
            laps = smarts[main_ship].f_0da + 1;
        if ((g_9e70[main_ship] + 140 > frame_count && g_9e90[main_ship] != 0)
            || object_records[14][main_ship].f_51 != 0) {
            if (object_records[14][main_ship].f_51 == 0)
                laps--;
            tm = g_9e70[main_ship] - g_9e80[main_ship];
        } else
            tm = frame_count - g_9e70[main_ship];
        load_lang_string(0x897, buf1);
        int_to_str(laps, buf2);
        lstrcat(buf1, buf2);
        append_lang_string(0x898, buf1);
        format_race_time(0, tm, buf2);
        lstrcat(buf1, buf2);
        TextOut(dc, 1, 60, buf1, lstrlen(buf1));
        if (object_records[14][main_ship].f_51 == 0) {
            load_lang_string(0x899, buf1);
            format_race_time(0, frame_count - g_9e60[main_ship], buf2);
            lstrcat(buf1, buf2);
            TextOut(dc, 1, 46, buf1, lstrlen(buf1));
        } else {
            load_lang_string(0x89a, buf1);
            format_race_time(0, g_9e60[main_ship], buf2);
            lstrcat(buf1, buf2);
            TextOut(dc, 1, 46, buf1, lstrlen(buf1));
        }
    } else if (g_9eb4 == 0) {
        if (b) {
            load_lang_string(0x89b, buf1);
            TextOut(dc, 1, 46, buf1, lstrlen(buf1));
        }
        if (object_records[14][last_smart].heading == 4) {
            if (main_dc)
                g_186a++;
            if (g_9eb5) {
                play_sound(20);
                race_radar_background(1);
            }
            g_9eb5 = 0;
            if (g_186a == 5 || g_186a == 9 || g_186a == 13 || g_186a == 16
                || g_186a == 17) {
                play_sound(110);
                col = RGB(255, 0, 0);
                pt.x = ((int16_t)(object_records[12][1].pos.x - object_records[14][main_ship].pos.x) >> 4 << display_size)
                     + object_records[14][main_ship].screen_pos.x + (25 << display_size);
                pt.y = object_records[14][main_ship].size / 4 + object_records[14][main_ship].screen_pos.y;
                switch (g_186a) {
                case 5:
                    play_sound_at(0x75, -80, HI16(view_size) / 2, 4);
                    lstrcpy(buf3, "3");
                    draw_letters(1, 0, col, pt.x, pt.y, buf3);
                    break;
                case 9:
                    play_sound_at(0x75, LO16(view_size) + 40, HI16(view_size) / 2, 4);
                    lstrcpy(buf3, "2");
                    draw_letters(1, 0, col, pt.x, pt.y, buf3);
                    break;
                case 13:
                    play_sound_at(0x75, LO16(view_size) / 2, HI16(view_size) / 2, 4);
                    lstrcpy(buf3, "1");
                    draw_letters(1, 0, col = RGB(255, 128, 0), pt.x, pt.y, buf3);
                    break;
                case 16:
                    LoadString(lang_module, 0x89c, buf3, 5);
                    draw_letters(1, 0, col = RGB(128, 255, 0), pt.x, pt.y, buf3);
                    break;
                case 17:
                    PatBlt(main_dc, pt.x, pt.y, 50, 30, BLACKNESS);
                    break;
                }
            }
            if (g_186a == 17) {
                play_music(4, 1);
                play_sound(31);
                g_9eb4 = 1;
                for (i = 0; i <= last_smart; i++) {
                    g_9e80[i] = g_9e70[i] = g_9e60[i] = frame_count;
                    g_9e90[i] = 0;
                }
            }
        } else
            g_186a = 0;
    }
}

/* Fire or release the tow tether of object (type, n), weapon k: picks the
 * best target in range and launches a type-10 tether object [inferred]. */
/* 11:947a */
void fn_11_947a(int16_t type, int16_t n, int16_t k)
{
    int16_t t;
    int16_t speed;
    int16_t tt;
    int16_t tn = 0;
    int16_t best;
    int16_t j;
    int16_t dx;
    int16_t dy;
    int16_t dist;
    int16_t dir;
    int16_t slot;
    int16_t maxd;
    int16_t score;
    HGDIOBJ old;
    int16_t ok;

    if (object_records[type][n].on_screen == 0)
        return;
    ok = 0;
    if (type == ship_type) {
        for (j = 1; j < smarts[n].weapon_count; j++)
            if (smarts[n].weapon[j] == 2 || smarts[n].weapon[j] == 15) {
                ok = 1;
                break;
            }
    } else
        ok = 1;
    if (type == ship_type) {
        if (weapon_types[k].fuel_cost > smarts[n].fuel)
            ok = 0;
        else
            smarts[n].fuel -= weapon_types[k].fuel_cost;
    }
    if (ok == 0)
        return;
    if (object_records[type][n].f_36 == -1) {
        slot = -1;
        for (t = 0; t < object_counts[10]; t++)
            if (object_records[10][t].f_18 != 0 && g_65cc[t].f_00 == -1) {
                slot = t;
                break;
            }
        if (slot == -1)
            return;
        g_65cc[slot].f_0a = k;
        object_records[10][slot].screen_pos.y = -1000;
        object_records[10][slot].screen_pos.x = object_records[10][slot].screen_pos.y;
        play_sound_at(29, type, n, 1);
        if (type == ship_type && ship_classes[smarts[n].cls].team == 7 && k == 15) {
            tt = smarts[n].f_054;
            tn = smarts[n].f_056;
        } else {
            tt = -1;
            best = 0;
            maxd = 300;
            for (t = g_9326; t <= ship_type; t++) {
                if (t != 5 && t != 12 && t != 2)
                    for (j = 0; j < object_live_counts[t]; j++) {
                        if (object_records[t][j].f_18 == 0 && (t != type || j != n)
                            && (object_records[t][j].f_54 == 0 || t == 4)
                            && (dist = map_distance(&dx, &dy, object_records[type][n].pos, object_records[t][j].pos)) < maxd) {
                            score = (int16_t)(object_records[t][j].mass + 400) > 1200 ? 1200 : object_records[t][j].mass + 400;
                            dir = vector_heading(dx, dy);
                            if (object_records[type][n].heading >= (int16_t)(dir - 1) && object_records[type][n].heading <= (int16_t)(dir + 1))
                                score *= 2;
                            if (type == 14 && t == smarts[n].goal.a && j == smarts[n].goal.b) {
                                score *= 2;
                                if (object_records[smarts[n].goal.a][smarts[n].goal.b].f_53 != 0)
                                    score *= 3;
                            } else if (type == 14 && t == 14 && smarts[n].goal.a == 14)
                                score /= 8;
                            else if (type == 14 && object_records[t][j].f_53 == 1 && smarts[n].f_038 != 1)
                                score *= 2;
                            if (t == 6)
                                score *= 6;
                            score = (int32_t)score * (int16_t)(maxd * 2 - dist) / ((int32_t)maxd * 2);
                            if (score > best) {
                                tt = t;
                                tn = j;
                                best = score;
                            }
                        }
                    }
            }
        }
        object_records[type][n].f_31 = slot;
        if (tt != -1 && in_demons_gate == 0) {
            object_records[10][slot].pos = object_records[type][n].pos;
            VIEW(int32_t_u, object_records[10][slot].vx, 0) = VIEW(int32_t_u, object_records[type][n].vx, 0);
            if (type == ship_type) {
                object_records[10][slot].pos.x += (int16_t)(g_7b60[smarts[n].cls][object_records[10][slot].heading].x * 4) / 3 << 3;
                object_records[10][slot].pos.y += (int16_t)(g_7b60[smarts[n].cls][object_records[10][slot].heading].y * 4) / 3 << 3;
            } else {
                object_records[10][slot].pos.x += (int16_t)(object_records[type][n].world_size / 2 * heading_vectors[object_records[10][slot].heading].x) / 16
                    + (heading_vectors[object_records[10][slot].heading + 32].x << 3);
                object_records[10][slot].pos.y += (int16_t)(object_records[type][n].world_size / 2 * heading_vectors[object_records[10][slot].heading].y) / 16
                    + (heading_vectors[object_records[10][slot].heading + 32].y << 3);
            }
            if (tt == ship_type)
                speed = 160;
            else
                speed = 110;
            fn_08_348e(10, slot, tt, tn, speed);
            if (object_records[type][n].vx == object_records[10][slot].vx
                && object_records[type][n].vy == object_records[10][slot].vy) {
                object_records[10][slot].vx = heading_vectors[object_records[type][n].heading].x * 7 + object_records[type][n].vx;
                object_records[10][slot].vy = heading_vectors[object_records[type][n].heading].y * 7 + object_records[type][n].vy;
            }
            object_records[10][slot].heading = vector_heading(object_records[10][slot].vx, object_records[10][slot].vy);
            object_records[10][slot].f_18 = 0;
            object_records[10][slot].dissolve_state = 0;
            object_records[10][slot].tether_type = type;
            object_records[10][slot].tether_idx = n;
            g_65cc[slot].f_08 = 0;
            g_65cc[slot].f_00 = 10;
            g_65cc[slot].f_02 = slot;
            g_65cc[slot].f_04 = type;
            g_65cc[slot].f_06 = n;
            object_records[type][n].f_36 = 10;
            object_records[type][n].f_38 = slot;
        } else {
            object_records[10][slot].f_18 = 0;
            object_records[10][slot].dissolve_state = 0;
            object_records[10][slot].vx = heading_vectors[object_records[type][n].heading].x * 7 + object_records[type][n].vx;
            object_records[10][slot].vy = heading_vectors[object_records[type][n].heading].y * 7 + object_records[type][n].vy;
            object_records[10][slot].heading = object_records[type][n].heading;
            object_records[10][slot].pos = object_records[type][n].pos;
            if (type == ship_type) {
                object_records[10][slot].pos.x += (int16_t)(g_7b60[smarts[n].cls][object_records[10][slot].heading].x * 4) / 3 << 3;
                object_records[10][slot].pos.y += (int16_t)(g_7b60[smarts[n].cls][object_records[10][slot].heading].y * 4) / 3 << 3;
            } else {
                object_records[10][slot].pos.x += (int16_t)(object_records[type][n].world_size / 2 * heading_vectors[object_records[10][slot].heading].x) / 16
                    + (heading_vectors[object_records[10][slot].heading + 32].x << 3);
                object_records[10][slot].pos.y += (int16_t)(object_records[type][n].world_size / 2 * heading_vectors[object_records[10][slot].heading].y) / 16
                    + (heading_vectors[object_records[10][slot].heading + 32].y << 3);
            }
            object_records[10][slot].tether_type = type;
            object_records[10][slot].tether_idx = n;
            object_records[type][n].f_36 = 10;
            object_records[type][n].f_38 = slot;
            g_65cc[slot].f_08 = 0;
            g_65cc[slot].f_00 = 10;
            g_65cc[slot].f_02 = slot;
            g_65cc[slot].f_04 = type;
            g_65cc[slot].f_06 = n;
        }
    } else {
        if (object_records[type][n].f_36 == ship_type) {
            smarts[object_records[type][n].f_38].f_084 = now_ms + 800;
            object_records[ship_type][object_records[type][n].f_38].f_26 = 1;
            smarts[object_records[type][n].f_38].f_0e2 = 1;
        }
        object_records[object_records[type][n].f_36][object_records[type][n].f_38].tether_type = -1;
        object_records[type][n].f_36 = -1;
        g_65cc[(int)object_records[type][n].f_31].f_00 = -1;
        g_65cc[(int)object_records[type][n].f_31].f_04 = -1;
        object_records[10][(int)object_records[type][n].f_31].f_18 = 1;
        old = SelectObject(main_dc, GetStockObject(7));
        draw_clipped_line(main_dc, g_65cc[(int)object_records[type][n].f_31].f_1c, g_65cc[(int)object_records[type][n].f_31].f_14);
        SelectObject(main_dc, old);
        PatBlt(main_dc, object_records[10][(int)object_records[type][n].f_31].screen_pos.x, object_records[10][(int)object_records[type][n].f_31].screen_pos.y,
               object_records[10][(int)object_records[type][n].f_31].size, object_records[10][(int)object_records[type][n].f_31].size, BLACKNESS);
        if (type == ship_type && n == main_ship && g_951a == 0)
            fn_07_1208();
    }
    trim_live_count(10);
}

/* Lay out and draw the control panel below the play view: info windows,
 * zoom scroll bar, stone frame, panel bitmaps; then redraw the current
 * screen [inferred]. */
/* 11:0afe */
void fn_11_0afe(void)
{
    HDC memdc;
    HPEN oldpen;
    HBITMAP oldbmp;
    HBRUSH oldbrush;
    HPALETTE oldpal = 0;
    int16_t i;
    int16_t h;
    int16_t gotdc;
    char buf[8];
    char s[4];
    RECT r2;
    RECT r1;                    /* computed, never used */
    int16_t off;
    int16_t n;
    int16_t rem;
    int16_t tile;
    int16_t h2;
    COLORREF col;               /* set, never read */
    (void)col;

    g_5050 = g_0a72 / 2;
    g_5052 = g_0a74 / 2;
    srand((uint16_t)GetCurrentTime());
    gotdc = 0;
    if (main_dc == 0) {
        gotdc = 1;
        main_dc = GetDC(main_window);
    }
    if (game_palette) {
        oldpal = SelectPalette(main_dc, game_palette, 0);
        RealizePalette(main_dc);
    }
    if (fn_11_2120()) {
        if (LO16(view_size) < 660) {
            g_93b8 = 1;
            g_93dc = 73;
        } else if (LO16(view_size) < 760) {
            g_93b8 = 1;
            g_93dc = 90;
        } else {
            g_93b8 = 4;
            g_93dc = 134;
        }
        g_5024 = LO16(view_size) / 2 - g_93dc - 96;
        if (LO16(view_size) < 700)
            g_5024 += 9;
        g_93ba = g_93dc + g_93b8 + 4;
        if (LO16(view_size) < 700)
            g_93ba -= 2;
        g_93be = LO16(view_size) / 2 - 50;
        g_93bc = g_93be - 30;
        if (LO16(view_size) >= 700)
            g_93bc -= 4;
        g_93c0 = LO16(view_size) / 2 + 68;
        if (race_mode)
            g_93c0 -= 14;
        g_93c2 = g_93c0 + 28;
        g_93c4 = g_93c0 + 88;
        g_5026 = LO16(view_size) / 2 - 160;
        if (LO16(view_size) < 700)
            g_5026 += 4;
        if (race_mode)
            g_5026 += 14;
        if (radar_zoom_scrollbar) {
            GetWindowRect(radar_zoom_scrollbar, &r1);
            GetWindowRect(main_window, &r2);
            r1.left -= r2.left;
            r1.top -= r2.top;
        }
        if (radar_zoom_scrollbar) {
            DestroyWindow(radar_zoom_scrollbar);
            radar_zoom_scrollbar = 0;
        }
        if (race_mode == 0) {
            radar_zoom_scrollbar = CreateWindow("scrollbar", "", WS_CHILD | WS_VISIBLE | SBS_VERT,
                                  LO16(view_size) / 2 + 50, g_8e5a, 14, 85, main_window, (HMENU)200, app_instance, NULL);
            SetScrollRange(radar_zoom_scrollbar, SB_CTL, 100, 500, FALSE);
            SetScrollPos(radar_zoom_scrollbar, SB_CTL, 600 - (int16_t)g_0a6c, TRUE);
        }
        if (info_window_210) {
            DestroyWindow(info_window_210);
            info_window_210 = 0;
        }
        info_window_210 = CreateWindow("IS_INFO", "", WS_CHILD | WS_VISIBLE,
                              g_93ba + 5, g_8e5a + 5, g_5024 - 9, 76, main_window, (HMENU)210, app_instance, NULL);
        if (info_window_220) {
            DestroyWindow(info_window_220);
            info_window_220 = 0;
        }
        info_window_220 = CreateWindow("IS_INFO", "", WS_CHILD | WS_VISIBLE,
                              g_93c4 + 5, g_8e5a + 5, g_5026 - 9, 76, main_window, (HMENU)220, app_instance, NULL);
        oldbrush = SelectObject(main_dc, g_500a);
        PatBlt(main_dc, 0, g_8e5a, LO16(view_size), 85, PATCOPY);
        SelectObject(main_dc, oldbrush);
        if (border_on) {
            h2 = g_8e5a;
            off = (58 - LO16(view_size) % 58) / 2;
            n = LO16(view_size) / 58;
            if (off)
                n++;
            fn_11_170a(1);
            memdc = CreateCompatibleDC(main_dc);
            oldbmp = SelectObject(memdc, g_5030[10]);
            for (i = 0; i < (int16_t)(n + 1); i++) {
                tile = fn_11_170a(0);
                BitBlt(main_dc, i * 58 - off, 0, 58, 58, memdc, tile * 58, 0, SRCCOPY);
            }
            n = h2 / 58;
            rem = h2 % 58;
            for (i = 1; i < n; i++) {
                tile = fn_11_170a(0);
                BitBlt(main_dc, -off, i * 58, 58, 58, memdc, tile * 58, 0, SRCCOPY);
            }
            tile = fn_11_170a(0);
            BitBlt(main_dc, -off, i * 58, 58, rem, memdc, tile * 58, 0, SRCCOPY);
            for (i = 1; i < n; i++) {
                tile = fn_11_170a(0);
                BitBlt(main_dc, off + LO16(view_size) - 58, i * 58, 58, 58, memdc, tile * 58, 0, SRCCOPY);
            }
            tile = fn_11_170a(0);
            BitBlt(main_dc, off + LO16(view_size) - 58, i * 58, 58, rem, memdc, tile * 58, 0, SRCCOPY);
            SelectObject(memdc, oldbmp);
            DeleteDC(memdc);
            for (i = 0; i < 10; i++) {
                oldbrush = SelectObject(main_dc, CreateSolidBrush(
                    PALETTERGB((14 - i) * 10, (14 - i) * 10, (14 - i) * 10)));
                PatBlt(main_dc, (i + 29) * 2 - off, (i + 29) * 2,
                       LO16(view_size) - ((i + 29) * 2 - off) * 2, 2, PATCOPY);
                DeleteObject(SelectObject(main_dc, oldbrush));
            }
            for (i = 0; i < 10; i++) {
                oldbrush = SelectObject(main_dc, CreateSolidBrush(
                    PALETTERGB((12 - i) * 20, (12 - i) * 20, (12 - i) * 20)));
                PatBlt(main_dc, (i + 29) * 2 - off, h2 - (i + 1) * 2,
                       LO16(view_size) - ((i + 29) * 2 - off) * 2, 2, PATCOPY);
                DeleteObject(SelectObject(main_dc, oldbrush));
            }
            for (i = 0; i < 10; i++) {
                oldbrush = SelectObject(main_dc, CreateSolidBrush(
                    PALETTERGB((14 - i) * 10, (14 - i) * 10, (14 - i) * 10)));
                PatBlt(main_dc, (i + 29) * 2 - off, (i + 29) * 2,
                       2, h2 - i * 4 - 58, PATCOPY);
                DeleteObject(SelectObject(main_dc, oldbrush));
            }
            for (i = 0; i < 10; i++) {
                oldbrush = SelectObject(main_dc, CreateSolidBrush(
                    PALETTERGB((12 - i) * 20, (12 - i) * 20, (12 - i) * 20)));
                PatBlt(main_dc, LO16(view_size) + off - (i + 30) * 2, (i + 29) * 2,
                       2, h2 - i * 4 - 58, PATCOPY);
                DeleteObject(SelectObject(main_dc, oldbrush));
            }
        }
        oldpen = SelectObject(main_dc, CreatePen(PS_SOLID, 1, theme_hud_line()));
        MoveTo(main_dc, 0, g_8e5a);
        LineTo(main_dc, LO16(view_size), g_8e5a);
        DeleteObject(SelectObject(main_dc, oldpen));
        LoadString(lang_module, 0x80f, buf, 6);
        s[0] = buf[0];
        s[1] = 0;
        if (LO16(view_size) < 660) {
            PatBlt(main_dc, g_93b8, g_8e5a + 12, g_93dc, h = 45, BLACKNESS);
            if (colors_256)
                col = 0x200a0ffL;
            else
                col = 0x80ffL;
            for (i = 0; i < 5; i++) {
                s[0] = buf[i];
                fn_11_2154(0, 0xffL, i * 14 + g_93b8 + 6, g_8e5a + 16, s);
            }
        } else if (LO16(view_size) < 760) {
            PatBlt(main_dc, g_93b8, g_8e5a + 12, g_93dc, h = 60, BLACKNESS);
            for (i = 0; i < 5; i++) {
                s[0] = buf[i];
                draw_letters(0, 0, 0xffL, i * 18 + g_93b8, g_8e5a + 16, s);
            }
        } else {
            PatBlt(main_dc, g_93b8, g_8e5a + 12, g_93dc, h = 60, BLACKNESS);
            for (i = 0; i < 5; i++) {
                s[0] = buf[i];
                draw_letters(0, 0, 0xffL, i * 22 + g_93b8 + 25, g_8e5a + 16, s);
            }
        }
        g_5018 = -1;
        fn_11_04ea();
        oldpen = SelectObject(main_dc, CreatePen(PS_SOLID, 1, theme_hud_line()));
        MoveTo(main_dc, g_93dc + g_93b8, g_8e5a + 12);
        LineTo(main_dc, g_93dc + g_93b8, h + g_8e5a + 12);
        LineTo(main_dc, g_93b8, h + g_8e5a + 12);
        DeleteObject(SelectObject(main_dc, oldpen));
        draw_bevel_frame(2, g_93ba, g_8e5a, g_93ba + g_5024, g_8e5a + 84);
        memdc = CreateCompatibleDC(main_dc);
        oldbmp = SelectObject(memdc, g_5030[7]);
        BitBlt(main_dc, g_93bc, g_8e5a, 30, 85, memdc, 0, 0, SRCCOPY);
        SelectObject(memdc, oldbmp);
        DeleteDC(memdc);
        g_93d4 = -1;
        fn_11_0978();
        draw_bevel_frame(4, g_93be, g_8e5a, g_93be + 99, g_8e5a + 84);
        memdc = CreateCompatibleDC(main_dc);
        oldbmp = SelectObject(memdc, g_5030[6]);
        BitBlt(main_dc, g_93c0, g_8e5a + 24, 84, 61, memdc, 0, 0, SRCCOPY);
        SelectObject(memdc, oldbmp);
        DeleteDC(memdc);
        fn_11_05fe(1);
        g_5028 = now_ms;
        g_93da = g_93d8 == 0;
        fn_11_0894();
        draw_bevel(main_dc, g_93c2, g_8e5a + 1, 55, 17, 0);
        memdc = CreateCompatibleDC(main_dc);
        oldbrush = SelectObject(main_dc, CreateSolidBrush(RGB(0, 255, 0)));
        oldbmp = SelectObject(memdc, g_5030[4]);
        BitBlt(main_dc, g_93c2 + 23, g_8e5a + 4, 10, 10, memdc, 100, 0, MERGECOPY);
        SelectObject(memdc, oldbmp);
        DeleteDC(memdc);
        DeleteObject(SelectObject(main_dc, oldbrush));
        fn_11_1ef6(1);
        draw_bevel_frame(2, g_93c4, g_8e5a, g_93c4 + g_5026, g_8e5a + 84);
    }
    switch (game_state) {
    case 1:
    case 7:
        if (g_951a == 0) {
            if (subgame_active) {
                if (g_6da4 != 0)
                    g_6da4->f_1c = 1;
            } else {
                center_main_ship();
                fn_07_1208();
                g_058c = 1;
                fn_07_1f38();
                redraw_radar();
            }
        }
        break;
    case 0:
        if (g_95b8 >= 6) {
            if (g_92d4 >= 2)
                g_92d4 = 9;
            else
                BitBlt(main_dc, 0, 0, LO16(view_size), client_height, g_929a, 0, 0, SRCCOPY);
        } else if (g_95b8 != 0) {
            if (g_95b8 < 3)
                g_6e28 = GetCurrentTime();
            else if (g_6e28 != now_ms)
                g_6e28 = GetCurrentTime() + 15000;
        }
        fn_15_5962(1);
        break;
    case 6:
        fn_16_0cfe(1);
        if (subgame_active && g_6da4 != 0)
            g_6da4->f_1c = 1;
        break;
    case 8:
        fn_16_6928(1);
        break;
    case 2:
        draw_debriefing(1);
        break;
    case 3:
        if (g_93aa != 18)
            draw_briefing_panel_with_esc_prompt(0);
        break;
    case 5:
        fireworks_step(1);
        break;
    case 4:
        draw_game_over();
        break;
    }
    if (oldpal)
        SelectPalette(main_dc, oldpal, 0);
    if (gotdc) {
        ReleaseDC(main_window, main_dc);
        main_dc = 0;
    }
}

/* Fire weapon k from object (type, n): find or grow a free shot slot
 * (type 6 objects), pay the ammo or energy cost, aim the shot (homing
 * target search for kind 5) and launch it [inferred]. */
/* 11:7c12 */
void fire_weapon(int16_t k, int16_t type, int16_t n)
{
    int16_t s;
    int16_t i;
    int16_t w = 0;
    int16_t tt;
    int16_t tn;
    int16_t bestd;
    int16_t dx;
    int16_t dy;
    int16_t dist;
    int16_t dir;
    int16_t ang;
    int16_t ok;
    int16_t done;

    s = -1;
    done = 0;
    if (object_live_counts[6] >= 10)
        return;
    do {
        if (++s >= object_counts[6]) {
            object_counts[6] = s + 1;
            GlobalUnlock(object_record_handles[6]);
            object_record_handles[6] = GlobalReAlloc(object_record_handles[6], (int32_t)(object_counts[6] < 1 ? 1 : object_counts[6]) * (int32_t)sizeof *object_records[0], 0x42);
            object_records[6] = (REC_70 *)GlobalLock(object_record_handles[6]);
            object_records[6][s].f_18 = 1;
            object_records[6][s].mass = 20;
            object_records[6][s].hit_sound = 100;
            object_records[6][s].radar_color = 0x7f00;
            object_records[6][s].max_damage = -1;
            object_records[6][s].f_48 = 5;
            object_records[6][s].draw_radar = draw_radar_dot;
            object_records[6][s].on_damage = add_damage;
            if (k == 16)
                object_records[6][s].f_53 = 1;
            else
                object_records[6][s].f_53 = 0;
            object_records[6][s].f_54 = 0;
            object_records[6][s].tether_type = -1;
            object_records[6][s].src_y = object_records[6][s].frame_gap;
            object_records[6][s].dissolve_state = 0;
            g_6670[s + 4].f_04.x = -1;
            object_live_counts[6] = s + 1;
        }
        if ((object_records[6][s].f_18 != 0
             || (weapon_types[g_6670[s + 4].f_04.x].lifetime <= g_6670[s + 4].r.right && weapon_types[g_6670[s + 4].f_04.x].f_2c != 6)
             || g_6670[s + 4].r.right == 0)
            && object_records[6][s].f_51 == 0)
            g_6670[s + 4].f_04.x = -1;
        ok = 0;
        if (type == ship_type) {
            for (i = 1; i < smarts[n].weapon_count; i++)
                if (smarts[n].weapon[i] == k) {
                    if ((smarts[n].ammo[i] > 0 && weapon_types[k].fuel_cost == 0)
                        || (weapon_types[k].fuel_cost > 0
                           && (type != 14 || weapon_types[k].fuel_cost < smarts[n].fuel)))
                        ok = 1;
                    w = i;
                    break;
                }
        } else
            ok = 1;
        if (g_6670[s + 4].f_04.x == -1 && ok != 0) {
            done = 1;
            for (i = 0; i < object_live_counts[6]; i++)
                if (g_6670[i + 4].r.right > 0 && g_6670[i + 4].r.right < 15 && g_6670[i + 4].r.left == type
                    && g_6670[i + 4].r.top == n && g_6670[i + 4].f_04.x != -1)
                    return;
            if (type == ship_type) {
                if (weapon_types[k].fuel_cost == 0)
                    smarts[n].ammo[w]--;
                else
                    smarts[n].fuel = max((int16_t)(smarts[n].fuel - weapon_types[k].fuel_cost), 0);
            }
            PostMessage(info_window_220, WM_PAINT, 0, 0L);
            g_6670[s + 4].r.right = 0;
            g_6670[s + 4].f_18 = 0;
            g_6670[s + 4].f_04.x = k;
            g_6670[s + 4].f_16 = 0;
            g_6670[s + 4].f_14 = 2;
            object_records[6][s].screen_pos.x = -1000;
            object_records[6][s].screen_pos.y = -1000;
            object_records[6][s].prev_screen_pos.x = -1000;
            object_records[6][s].prev_screen_pos.y = -1000;
            if (weapon_types[k].f_12 == 2 && type == ship_type) {
                if (n != main_ship || flow_interactive == 0)
                    set_target(n, smarts[n].goal.a, smarts[n].goal.b);
                g_6670[s + 4].f_00.x = LO16(smarts[n].target);
                g_6670[s + 4].f_00.y = HI16(smarts[n].target);
                g_6670[s + 4].f_1a = 0;
            } else {
                g_6670[s + 4].f_00.x = -1;
                g_6670[s + 4].f_1a = 0;
            }
            object_records[6][s].f_18 = 0;
            object_records[6][s].dissolve_state = 0;
            object_records[6][s].size = SC(weapon_types[k].shot_size);
            if (weapon_types[k].shot_size & 1) {
                object_records[6][s].size = SC(weapon_types[k].shot_size + 1);
                object_records[6][s].frame_gap = SC(4);
            } else
                object_records[6][s].frame_gap = SC(6);
            object_records[6][s].src_y = object_records[6][s].frame_gap;
            object_records[6][s].world_size = weapon_types[k].shot_size * 8;
            object_records[6][s].f_48 = weapon_types[k].f_2a;
            object_records[6][s].f_50 = 0;
            object_records[6][s].mass = weapon_types[k].shot_mass;
            object_records[6][s].max_damage = weapon_types[k].shot_max_damage;
            object_records[6][s].damage = 0;
            object_records[6][s].heading = object_records[type][n].heading;
            object_records[6][s].pos.x = object_records[type][n].pos.x;
            object_records[6][s].pos.y = object_records[type][n].pos.y;
            if (weapon_types[k].f_06 == -1) {
                if (in_demons_gate)
                    g_6670[s + 4].r.right = weapon_types[k].lifetime / 4;
                launch_rocket((rand() % 2 + 1) * 10, 0, 0, 0, 0, 0, 0, 0, weapon_types[k].lifetime - 1, s);
            }
            if (weapon_types[k].f_2c == 4 || weapon_types[k].f_2c == 6)
                object_records[6][s].on_destroy = fn_07_2e02;
            else
                object_records[6][s].on_destroy = explode_object;
            if (k == 16) {
                object_records[6][s].f_53 = 1;
                for (i = 0; i < last_smart; i++)
                    if (ship_classes[smarts[i].cls].team == 7) {
                        smarts[i].f_006 = 6;
                        smarts[i].f_008 = s;
                        smarts[i].f_036 = smarts[i].f_03a = 2;
                        smarts[i].f_094 = now_ms + 100;
                    }
            } else
                object_records[6][s].f_53 = 0;
            if (weapon_types[k].f_12 == 5) {
                object_records[6][s].vx = object_records[type][n].vx;
                object_records[6][s].vy = object_records[type][n].vy;
                object_records[6][s].pos.x += object_records[type][n].world_size / 2 - object_records[6][s].world_size / 2;
                object_records[6][s].pos.y += object_records[type][n].world_size / 2 - object_records[6][s].world_size / 2;
                tt = -1;
                if (weapon_types[k].f_4e != 0)
                    for (i = 0; i < object_live_counts[6]; i++)
                        if (g_6670[i + 4].r.left != type || g_6670[i + 4].r.top != n) {
                            dist = map_distance(&dx, &dy, object_records[6][s].pos, object_records[6][i].pos);
                            if (dist < 350) {
                                tt = 6;
                                tn = i;
                            }
                        }
                if (tt == -1) {
                    tt = -1;    /* sic */
                    bestd = 20000;
                    for (i = 0; i < g_9146; i++) {
                        if ((g_507c[i] != type || g_50e0[i] != n)
                            && object_records[(int)g_507c[i]][(int)g_50e0[i]].mass > 1) {
                            dist = map_distance(&dx, &dy, object_records[(int)g_507c[i]][(int)g_50e0[i]].pos,
                                              object_records[type][n].pos);
                            if (g_507c[i] == ship_type) {
                                dist = (int16_t)(dist * 3) / 4;
                                if (type == ship_type && smarts[n].goal.a == ship_type
                                    && smarts[n].goal.b == g_50e0[i])
                                    dist /= 6;
                                else if (type == ship_type
                                         && (attitude_to(n, g_50e0[i]) > 150
                                             || ship_classes[smarts[(int)g_50e0[i]].cls].team
                                                == ship_classes[smarts[n].cls].team))
                                    dist = (dist + 50) * 5;
                            }
                            dir = vector_heading(-dx, -dy);
                            ang = object_records[type][n].heading;
                            if ((int16_t)(ang - 1) <= dir && (int16_t)(ang + 1) >= dir)
                                dist = (int16_t)(dist * 2) / 3;
                            if (dist < bestd) {
                                tt = g_507c[i];
                                tn = g_50e0[i];
                                bestd = dist;
                            }
                        }
                    }
                }
                if (tt != -1) {
                    fn_08_348e(6, s, tt, tn, weapon_types[k].f_16);
                    ang = vector_heading(object_records[6][s].vx - object_records[type][n].vx,
                                     object_records[6][s].vy - object_records[type][n].vy);
                    object_records[6][s].pos.x += (int16_t)((object_records[6][s].world_size / 2 + object_records[type][n].world_size / 8)
                                          * heading_vectors[ang].x * 5) / 20;
                    object_records[6][s].pos.y += (int16_t)((object_records[6][s].world_size / 2 + object_records[type][n].world_size / 8)
                                          * heading_vectors[ang].y * 5) / 20;
                }
                if (object_records[type][n].vx == object_records[6][s].vx
                    && object_records[type][n].vy == object_records[6][s].vy) {
                    object_records[6][s].vx = heading_vectors[object_records[type][n].heading].x * 8 + object_records[type][n].vx;
                    object_records[6][s].vy = heading_vectors[object_records[type][n].heading].y * 8 + object_records[type][n].vy;
                    ang = vector_heading(object_records[6][s].vx - object_records[type][n].vx,
                                     object_records[6][s].vy - object_records[type][n].vy);
                    object_records[6][s].pos.x += (int16_t)((object_records[6][s].world_size / 2 + object_records[type][n].world_size / 2)
                                          * heading_vectors[ang].x) / 20;
                    object_records[6][s].pos.y += (int16_t)((object_records[6][s].world_size / 2 + object_records[type][n].world_size / 2)
                                          * heading_vectors[ang].y) / 20;
                }
            } else if (weapon_types[k].f_0c == 1 || type != ship_type) {
                object_records[6][s].pos.x += (int16_t)(object_records[type][n].world_size - object_records[6][s].world_size) / 2
                    + (int16_t)((int16_t)(object_records[type][n].world_size + object_records[6][s].world_size) / 2
                      * heading_vectors[object_records[type][n].heading].x) / 15;
                object_records[6][s].pos.y += (int16_t)(object_records[type][n].world_size - object_records[6][s].world_size) / 2
                    + (int16_t)((int16_t)(object_records[type][n].world_size + object_records[6][s].world_size) / 2
                      * heading_vectors[object_records[type][n].heading].y) / 15;
                object_records[6][s].vx = heading_vectors[object_records[type][n].heading].x * 4;
                object_records[6][s].vy = heading_vectors[object_records[type][n].heading].y * 4;
                if (type == ship_type)
                    smarts[n].f_0a0 = frame_count + 36;
            } else if (weapon_types[k].f_0c == 2 && type == ship_type) {
                object_records[6][s].pos.x += (g_7ba0[smarts[n].cls][object_records[type][n].heading].x << 3)
                    + (int16_t)(heading_vectors[(int16_t)(object_records[type][n].heading + 8) % 16].x * 11) / 4
                    - object_records[6][s].world_size / 2;
                object_records[6][s].pos.y += (g_7ba0[smarts[n].cls][object_records[type][n].heading].y << 3)
                    + (int16_t)(heading_vectors[(int16_t)(object_records[type][n].heading + 8) % 16].y * 11) / 4
                    - object_records[6][s].world_size / 2;
                object_records[6][s].vx = -(heading_vectors[object_records[type][n].heading].x * 4);
                object_records[6][s].vy = -(heading_vectors[object_records[type][n].heading].y * 4);
                object_records[6][s].pos.x -= object_records[ship_type][n].vx;
                object_records[6][s].pos.y -= object_records[ship_type][n].vy;
            }
            g_6670[s + 4].r.right = 0;
            if (weapon_types[k].f_12 != 5) {
                object_records[6][s].vx += object_records[type][n].vx;
                object_records[6][s].vy += object_records[type][n].vy;
            }
            g_6670[s + 4].r.left = type;
            g_6670[s + 4].r.top = n;
            if (type == ship_type && n == main_ship)
                play_sound(0x69);
            fn_10_7944(weapon_types[k].fire_sound, 6, s, 1, "");
        }
    } while (!done && ok);
    trim_live_count(6);
    if (object_records[6][0].f_18 == 0 && g_6670[0 + 4].f_04.x == -1)
        g_9498++;
}
