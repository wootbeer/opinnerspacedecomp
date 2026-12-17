/* INSPACE.EXE segment 8 (selector 1038), /G3 parts.
 * 8:3688..81f8 was compiled with /G2: see seg08b.c; 8:8256 to the end is
 * another source file: see seg08c.c. */
#include "game.h"

void seethrough_begin(int ref, int age);

void seethrough_end(void);

void tween_sprite_begin(void);

void tween_sprite(int ref, int mode);

void tween_stars(int maxsz);

                                                                             

/* 8:0764 */
void gun_shot_to_screen(int16_t a, int16_t b)
{
    int16_t i;
    POINT pt;

    for (i = 0; i < gun_shots[a].count; i++) {
        pt.x = (&gun_shots[a].pos_x[i][0])[b];
        pt.y = (&gun_shots[a].pos_y[i][0])[b];
        pt = world_to_screen(pt);
        (&gun_shots[a].x[i][0])[b] = pt.x;
        (&gun_shots[a].y[i][0])[b] = pt.y;
    }
}

/* 8:07d2 */
void fn_08_07d2(int16_t a, int16_t b, int16_t c)
{
    POINT t;

    t = world_to_screen(g_2414[a][b][c].s);
    g_2414[a][b][c].p.x = t.x;
    g_2414[a][b][c].p.y = t.y;
    g_2414[a][b][c].q.x = g_2414[a][b][c].r.x;
    g_2414[a][b][c].q.y = g_2414[a][b][c].r.y;
    g_2414[a][b][c].r.x = g_2414[a][b][c].p.x;
    g_2414[a][b][c].r.y = g_2414[a][b][c].p.y;
}

/* 8:083e */
void fn_08_083e(int16_t a, int16_t b)
{
    POINT t;

    t = world_to_screen(g_5b28[a][b].s);
    g_5b28[a][b].p.x = t.x;
    g_5b28[a][b].p.y = t.y;
    g_5b28[a][b].q.x = g_5b28[a][b].r.x;
    g_5b28[a][b].q.y = g_5b28[a][b].r.y;
    g_5b28[a][b].r.x = g_5b28[a][b].p.x;
    g_5b28[a][b].r.y = g_5b28[a][b].p.y;
}

/* 8:124a */
void fn_08_124a(int16_t i)
{
    g_58bc[i].b.x = g_58bc[i].a.x;
    g_58bc[i].b.y = g_58bc[i].a.y;
    g_58bc[i].a = world_to_screen(g_58bc[i].c);
}

/* Draw object ref (type << 8 | idx) with sprite DC dc: erase the uncovered
 * part of the old position, then blit [inferred]. mode 4 only moves the
 * object; 6 inverts, 7 plots a dot. Returns 0 for hidden objects.
 * The gotos reproduce the shared return blocks at the end. */
/* 8:0b76 */
int16_t draw_object(WORD ref, int16_t mode, HDC dc, int16_t c)
{
    int16_t type;
    int16_t idx;
    DWORD rop;
    POINT d;
    int16_t draw;

    draw = 1;
    tween_sprite_begin();
    seethrough_begin(ref, 0);
    type = HIBYTE(ref);
    idx = LOBYTE(ref);
    if (object_records[type][idx].on_screen == 0 && type != 7 && mode != 4 && mode != 5
        && object_records[type][idx].tether_type == -1)
        goto hidden;
    if (type != ship_type || idx != main_ship || g_951a != 0 || g_238e != 0) {
        if (type != ship_type || idx != main_ship || g_951a != 0) {
            object_records[type][idx].prev_screen_pos.x = object_records[type][idx].screen_pos.x;
            object_records[type][idx].prev_screen_pos.y = object_records[type][idx].screen_pos.y;
            object_records[type][idx].screen_pos = world_to_screen(object_records[type][idx].pos);
        } else if (g_238c == 0) {
            object_records[type][idx].screen_pos.x = LO16(view_size) / 2;
            object_records[type][idx].screen_pos.y = HI16(view_size) / 2;
            g_238e = 0;
        }
        if (mode == 4)
            goto done;
        if (mode == 5 && object_records[type][idx].on_screen == 0)
            goto done;
        object_records[type][idx].sprite_dc = dc;
        if (object_records[type][idx].dissolve_state != 0) {
            dc = object_records[type][idx].mem_dc;
            object_records[type][idx].src_x = object_records[type][idx].frame_gap;
            object_records[type][idx].src_y = object_records[type][idx].frame_gap;
            if (object_records[type][idx].dissolve_state <= -1)
                draw = 0;
        }
        if (g_9e49 == 3 || (g_9e49 == 6 && g_9e47 == 15)) {
            if ((type == ship_type && idx == ambulance_ship) || type == 7) {
                dc = object_records[type][idx].mem_dc;
                object_records[type][idx].src_x = object_records[type][idx].frame_gap;
                object_records[type][idx].src_y = object_records[type][idx].frame_gap;
            }
        }
        if (c != 0)
            rop = 0xc000ca;
        else
            rop = SRCCOPY;
        if (mode == 6 && draw) {
            BitBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                   object_records[type][idx].size, object_records[type][idx].size, dc,
                   object_records[type][idx].src_x, object_records[type][idx].src_y, 0xee0086);
        } else if (mode == 7) {
            PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                   3, 3, WHITENESS);
        } else if (draw) {
            d.x = object_records[type][idx].screen_pos.x - object_records[type][idx].prev_screen_pos.x;
            d.y = object_records[type][idx].screen_pos.y - object_records[type][idx].prev_screen_pos.y;
            if (rop == 0xc000ca) {
                if (d.x < 0)
                    d.x -= 2;
                if (d.y < 0)
                    d.y -= 2;
            }
            if (object_records[type][idx].frame_gap < abs_int16(d.x)
                || object_records[type][idx].frame_gap < abs_int16(d.y)) {
                if (object_records[type][idx].size > abs_int16(d.x)
                    && object_records[type][idx].size > abs_int16(d.y)) {
                    if (d.x < 0) {
                        if (d.y < 0) {
                            PatBlt(main_dc, object_records[type][idx].size + object_records[type][idx].screen_pos.x,
                                   object_records[type][idx].screen_pos.y, -d.x,
                                   object_records[type][idx].size - d.y, BLACKNESS);
                            PatBlt(main_dc, object_records[type][idx].screen_pos.x,
                                   object_records[type][idx].screen_pos.y + object_records[type][idx].size,
                                   object_records[type][idx].size, -d.y, BLACKNESS);
                        } else {
                            PatBlt(main_dc, object_records[type][idx].size + object_records[type][idx].screen_pos.x,
                                   object_records[type][idx].screen_pos.y - d.y, -d.x,
                                   object_records[type][idx].size + d.y, BLACKNESS);
                            PatBlt(main_dc, object_records[type][idx].screen_pos.x,
                                   object_records[type][idx].screen_pos.y - d.y,
                                   object_records[type][idx].size, d.y, BLACKNESS);
                        }
                    } else {
                        if (d.y < 0) {
                            PatBlt(main_dc, object_records[type][idx].screen_pos.x - d.x,
                                   object_records[type][idx].screen_pos.y, d.x,
                                   object_records[type][idx].size - d.y, BLACKNESS);
                            PatBlt(main_dc, object_records[type][idx].screen_pos.x,
                                   object_records[type][idx].screen_pos.y + object_records[type][idx].size,
                                   object_records[type][idx].size, -d.y, BLACKNESS);
                        } else {
                            PatBlt(main_dc, object_records[type][idx].screen_pos.x - d.x,
                                   object_records[type][idx].screen_pos.y - d.y, d.x,
                                   object_records[type][idx].size + d.y, BLACKNESS);
                            PatBlt(main_dc, object_records[type][idx].screen_pos.x,
                                   object_records[type][idx].screen_pos.y - d.y,
                                   object_records[type][idx].size, d.y, BLACKNESS);
                        }
                    }
                } else {
                    PatBlt(main_dc, object_records[type][idx].prev_screen_pos.x, object_records[type][idx].prev_screen_pos.y,
                           object_records[type][idx].size, object_records[type][idx].size, BLACKNESS);
                }
                BitBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                       object_records[type][idx].size, object_records[type][idx].size, dc,
                       object_records[type][idx].src_x, object_records[type][idx].src_y, rop);
            } else {
                BitBlt(main_dc, object_records[type][idx].screen_pos.x - (d.x < 0 ? 0 : d.x),
                       object_records[type][idx].screen_pos.y - (d.y < 0 ? 0 : d.y),
                       abs_int16(d.x) + object_records[type][idx].size,
                       abs_int16(d.y) + object_records[type][idx].size, dc,
                       object_records[type][idx].src_x - (d.x < 0 ? 0 : d.x),
                       object_records[type][idx].src_y - (d.y < 0 ? 0 : d.y), rop);
            }
        }
    } else {
        object_records[type][idx].sprite_dc = dc;
        if (object_records[type][idx].dissolve_state != 0 && object_records[type][idx].dissolve_state != -2) {
            dc = object_records[type][idx].mem_dc;
            object_records[type][idx].src_x = object_records[type][idx].frame_gap;
            object_records[type][idx].src_y = object_records[type][idx].frame_gap;
            if (object_records[type][idx].dissolve_state == -1)
                draw = 0;
        }
        if (ambulance_ship == main_ship && (g_9e49 == 3 || (g_9e49 == 6 && g_9e47 == 15))) {
            dc = object_records[type][idx].mem_dc;
            object_records[type][idx].src_x = object_records[type][idx].frame_gap;
            object_records[type][idx].src_y = object_records[type][idx].frame_gap;
        }
        if (g_913a == 2 || g_913c == 2) {
            dc = object_records[type][idx].mem_dc;
            object_records[type][idx].src_x = object_records[type][idx].frame_gap;
            object_records[type][idx].src_y = object_records[type][idx].frame_gap;
        }
        if (draw) {
            HBRUSH old;

            BitBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                   object_records[type][idx].size, object_records[type][idx].size, dc,
                   object_records[type][idx].src_x, object_records[type][idx].src_y, SRCCOPY);
            if (object_records[type][idx].dissolve_state == -2) {
                old = SelectObject(main_dc, g_5ea8[0]);
                PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                       object_records[type][idx].size, object_records[type][idx].size, 0xa000c9);
                SelectObject(main_dc, old);
            }
        }
    }
done:
    tween_sprite(ref, mode);
    seethrough_end();
    return 1;
hidden:
    seethrough_end();
    return 0;
}

/* Per-frame camera update: follow the player's object (or the free camera
 * at g_6b50 gliding toward it), apply the screen shake, then split the
 * view into 1, 2 or 4 rectangles where it crosses the map wrap
 * [inferred]. */
/* 8:0000 */
void fn_08_0000(void)
{
    int16_t dx;
    int16_t dy;
    int16_t dist;
    int16_t k;
    int16_t m;
    POINT pos;
    POINT c;
    POINT w;
    POINT s;

    k = 0;
    s.x = LO16(view_size) << view_shift;
    s.y = HI16(view_size) << view_shift;
    if (g_951a == 0) {
        g_2400 = object_records[ship_type][main_ship].pos.x - s.x / 2;
        g_2402 = object_records[ship_type][main_ship].pos.y - s.y / 2;
    } else {
        if (object_records[ship_type][main_ship].f_18 != 0 || smarts[main_ship].flag == 0)
            switch_main_ship();
        pos.x = object_records[ship_type][main_ship].pos.x;
        pos.y = object_records[ship_type][main_ship].pos.y;
        dist = map_distance(&dx, &dy, g_6b50, pos);
        if (dist < 16) {
            g_2400 = object_records[ship_type][main_ship].pos.x - s.x / 2;
            g_2402 = object_records[ship_type][main_ship].pos.y - (int16_t)((k << view_shift) + s.y) / 2;
            PatBlt(main_dc, object_records[ship_type][main_ship].screen_pos.x, object_records[ship_type][main_ship].screen_pos.y,
                   object_records[ship_type][main_ship].size, object_records[ship_type][main_ship].size, BLACKNESS);
            center_main_ship();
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
            play_mode = g_9378;
            g_951a = 0;
            fn_07_1208();
            info_mode = 2;
            PostMessage(info_window_210, WM_PAINT, 0, 0L);
        } else {
            g_2394 = (int16_t)(dx * 12) / dist * 8;
            g_2396 = (int16_t)(dy * 12) / dist * 8;
            g_6b50.y += g_2396;
            g_6b50.x += g_2394;
            if (g_6b50.x < 0)
                g_6b50.x = (LO16(map_size)) * 8 + g_6b50.x;
            if (g_6b50.x > (int16_t)((LO16(map_size)) * 8))
                g_6b50.x -= (LO16(map_size)) * 8;
            if (g_6b50.y < 0)
                g_6b50.y += HI16(map_size) * 8;
            if (g_6b50.y > (int16_t)(HI16(map_size) * 8))
                g_6b50.y -= HI16(map_size) * 8;
            g_2400 = g_6b50.x - s.x / 2;
            g_2402 = g_6b50.y - s.y / 2;
            if (object_records[ship_type][main_ship].f_18 != 0) {
                g_1e80 = now_ms + 2000;
                if (object_records[ship_type][main_ship].f_18 == 1)
                    g_1e84 = now_ms + 1500;
            }
        }
    }
    if (g_238c != 0) {
        play_sound(0x69);
        play_sound_at(8, rand() % LO16(view_size), rand() % HI16(view_size), 4);
        g_2390 += g_238c;
        g_2392 += g_238e;
        g_2390 += rand() % 3 - 2;
        g_2392 += rand() % 3 - 2;
        if (g_2390 > 5)
            g_238c = -9;
        else if (g_2390 < -5)
            g_238c = 9;
        if (g_2392 > 5)
            g_238e = -6;
        else if (g_2392 < -5)
            g_238e = 6;
        g_2402 += g_2392 * 8;
        g_2400 += g_2390 * 8;
        object_records[ship_type][main_ship].prev_screen_pos.x = object_records[ship_type][main_ship].screen_pos.x;
        object_records[ship_type][main_ship].prev_screen_pos.y = object_records[ship_type][main_ship].screen_pos.y;
        object_records[ship_type][main_ship].screen_pos.y += g_2392;
        object_records[ship_type][main_ship].screen_pos.x += g_2390;
        fn_07_1208();
        if (g_2408 < now_ms) {
            g_238c = 0;
            object_records[ship_type][main_ship].prev_screen_pos.x = object_records[ship_type][main_ship].screen_pos.x;
            object_records[ship_type][main_ship].prev_screen_pos.y = object_records[ship_type][main_ship].screen_pos.y;
            fn_07_1208();
        }
    } else {
        VIEW(int32_t_u, g_2390, 0) = 0;   /* g_2390 = g_2392 = 0 as one dword store */
    }
    g_2404 = s.x + g_2400;
    g_2406 = s.y + g_2402;
    if (g_951a == 0)
        c = object_records[ship_type][main_ship].pos;
    else
        c = g_6b50;
    w.x = (LO16(map_size)) * 8;
    w.y = HI16(map_size) * 8;
    m = 600;
    if (g_9320 == 6 && g_9eb5 != 1) {
        g_23e0[0].left = g_2400 - 600;
        g_23e0[0].right = g_2404 + 600;
        g_23e0[0].top = g_2402 - 600;
        g_23e0[0].bottom = g_2406 + 600;
        g_9158 = 1;
    } else if ((int16_t)(s.x / 2 + m) > c.x) {
        g_23e0[0].left = -m;
        g_23e0[0].right = m + g_2404;
        g_23e0[1].left = w.x - s.x / 2 - m + c.x;
        g_23e0[1].right = w.x + m;
        if ((int16_t)(s.y / 2 + m) > c.y) {
            g_23e0[2].left = g_23e0[1].left;
            g_23e0[2].right = g_23e0[1].right;
            g_23e0[3].left = g_23e0[0].left;
            g_23e0[3].right = g_23e0[0].right;
            g_23e0[1].top = g_23e0[0].top = -m;
            g_23e0[3].top = g_23e0[2].top = w.y - s.y / 2 - m + c.y;
            g_23e0[0].bottom = g_23e0[1].bottom = m + g_2406;
            g_23e0[2].bottom = g_23e0[3].bottom = w.y + m;
            g_9158 = 4;
        } else if ((int16_t)(w.y - s.y / 2 - m) < c.y) {
            g_23e0[2].left = g_23e0[1].left;
            g_23e0[2].right = g_23e0[1].right;
            g_23e0[3].left = g_23e0[0].left;
            g_23e0[3].right = g_23e0[0].right;
            g_23e0[0].top = g_23e0[1].top = -m;
            g_23e0[2].top = g_23e0[3].top = g_2402 - m;
            g_23e0[0].bottom = g_23e0[1].bottom = s.y / 2 - w.y + c.y + m;
            g_23e0[2].bottom = g_23e0[3].bottom = w.y + m;
            g_9158 = 4;
        } else {
            g_23e0[0].top = g_23e0[1].top = c.y - s.y / 2 - m;
            g_23e0[0].bottom = g_23e0[1].bottom = s.y / 2 + c.y + m;
            g_9158 = 2;
        }
    } else if ((int16_t)(w.x - s.x / 2 - m) < c.x) {
        g_23e0[0].left = g_2400 - m;
        g_23e0[0].right = w.x + m;
        g_23e0[1].left = -m;
        g_23e0[1].right = s.x / 2 - w.x + c.x + m;
        if ((int16_t)(s.y / 2 + m) > c.y) {
            g_23e0[2].left = g_23e0[1].left;
            g_23e0[2].right = g_23e0[1].right;
            g_23e0[3].left = g_23e0[0].left;
            g_23e0[3].right = g_23e0[0].right;
            g_23e0[1].top = g_23e0[0].top = -m;
            g_23e0[3].top = g_23e0[2].top = w.y - s.y / 2 - m + c.y;
            g_23e0[0].bottom = g_23e0[1].bottom = m + g_2406;
            g_23e0[2].bottom = g_23e0[3].bottom = w.y + m;
            g_9158 = 4;
        } else if ((int16_t)(w.y - s.y / 2 - m) < c.y) {
            g_23e0[2].left = g_23e0[1].left;
            g_23e0[2].right = g_23e0[1].right;
            g_23e0[3].left = g_23e0[0].left;
            g_23e0[3].right = g_23e0[0].right;
            g_23e0[0].top = g_23e0[1].top = g_2402 - m;
            g_23e0[2].top = g_23e0[3].top = -m;
            g_23e0[0].bottom = g_23e0[1].bottom = w.y + m;
            g_23e0[2].bottom = g_23e0[3].bottom = s.y / 2 - w.y + c.y + m;
            g_9158 = 4;
        } else {
            g_23e0[0].top = g_23e0[1].top = g_2402 - m;
            g_23e0[0].bottom = g_23e0[1].bottom = m + g_2406;
            g_9158 = 2;
        }
    } else if ((int16_t)(s.y / 2 + m) > c.y) {
        g_23e0[0].left = g_23e0[1].left = c.x - s.x / 2 - m;
        g_23e0[0].right = g_23e0[1].right = g_23e0[0].left + m * 2 + s.x;
        g_23e0[0].top = -m;
        g_23e0[1].top = w.y - s.y / 2 - m + c.y;
        g_23e0[0].bottom = m + g_2406;
        g_23e0[1].bottom = w.y + m;
        g_9158 = 2;
    } else if ((int16_t)(w.y - s.y / 2 - m) < c.y) {
        g_23e0[0].left = g_23e0[1].left = c.x - s.x / 2 - m;
        g_23e0[0].right = g_23e0[1].right = g_23e0[0].left + m * 2 + s.x;
        g_23e0[0].top = g_2402 - m;
        g_23e0[1].top = -m;
        g_23e0[0].bottom = w.y + m;
        g_23e0[1].bottom = s.y / 2 - w.y + c.y + m;
        g_9158 = 2;
    } else {
        g_23e0[0].left = g_2400 - m;
        g_23e0[0].right = m + g_2404;
        g_23e0[0].top = g_2402 - m;
        g_23e0[0].bottom = m + g_2406;
        g_9158 = 1;
    }
    view_origin_x = g_2400;
    view_origin_y = g_2402;
}

/* Build the animated map icon for unit a (pieces g_915c) from its sprite
 * (fn_10_7370) and notify related units; b == 0 [inferred: side] picks
 * the other icon frame. */
/* 8:2cd8 */
void fn_08_2cd8(int16_t a, int16_t b)
{
    int16_t flag;
    int16_t done;
    int16_t i;
    int16_t k;
    int16_t sz;
    int16_t r;
    int16_t dir;
    int16_t h;
    HBITMAP bmp;
    HBITMAP oldbmp;
    HDC dc;
    HPALETTE oldpal = 0;
    POINT o;
    POINT p;
    POINT q;
    POINT z;

    done = flag = 0;
    smarts[a].f_156 = now_ms - 10000;
    if (b == 0) {
        smarts[a].f_0ac = 0;
        flag = 1;
    } else
        smarts[a].f_0ad = 0;
    if (shp_handle == 0) {
        load_master_shp();
        if (smarts[a].pilot >= 0)
            ship_classes[smarts[a].cls].f_3c =
                ((int16_t)(bod_records[shp_records[pilots[smarts[a].pilot].ship].body].f_1a << display_size) >> 1) / 2;
        else
            ship_classes[smarts[a].cls].f_3c =
                ((int16_t)(bod_records[shp_records[g_4ed8[(int)smarts[a].enemy_attitude]].body].f_1a << display_size) >> 1) / 2;
        free_master_files();
    }
    if (g_92e4 == 0) {
        for (i = 0; i <= last_smart; i++) {
            if (smarts[i].goal.a == ship_type && smarts[i].goal.b == a && smarts[i].f_038 == 1) {
                if (smarts[i].f_0ac == smarts[a].f_0ac && smarts[i].f_0ad == smarts[a].f_0ad)
                    show_ship_message(i, ship_type, a, 0x1b);
                else if (smarts[a].f_0ac != 0 || smarts[a].f_0ad != 0) {
                    if (smarts[i].f_0ac == 0 && smarts[i].f_0ad == 0)
                        show_ship_message(i, ship_type, a, 0x1e);
                    else if (strength_ratio(a, i) > 95)
                        show_ship_message(i, ship_type, a, 0x1c);
                    else
                        show_ship_message(i, ship_type, a, 0x19);
                } else if (strength_ratio(a, i) > 95)
                    show_ship_message(i, ship_type, a, 0x1d);
                else
                    show_ship_message(i, ship_type, a, 0x1a);
            }
        }
        for (i = done = 0; i < 3; i++) {
            if (g_915c[i].f_1a == 0) {
                if (subgame_active == 0) {
                    sz = 0x100;
                    h = 0x100 >> view_shift;
                    r = ship_classes[smarts[a].cls].f_3c / 2 * 8
                        + (int16_t)(object_records[ship_type][a].world_size - ship_classes[smarts[a].cls].f_3c * 8) / 4;
                } else {
                    h = (int16_t)((display_size << 6) + 32) / 3;
                    sz = (int16_t)(h * g_88cc / g_88c0.x);
                    r = (int16_t)(ship_classes[smarts[a].cls].f_3c / 2 * g_88cc / g_88c0.x)
                        + (int16_t)(object_records[ship_type][a].world_size
                           - (int16_t)(ship_classes[smarts[a].cls].f_3c * g_88cc / g_88c0.x)) / 4;
                }
                g_915c[i].f_1a = 1;
                g_915c[i].f_1c = 0x46;
                g_915c[i].f_1e = object_records[ship_type][a].world_size;
                g_915c[i].f_00 = object_records[ship_type][a].pos;
                g_915c[i].f_04.x = -1000;
                g_915c[i].f_04.y = -1000;
                dir = object_records[ship_type][a].heading;
                g_915c[i].f_08 = VIEW(POINT_u, object_records[ship_type][a].vx, 0);   /* velocity */
                g_915c[i].f_08.x += heading_vectors[(int16_t)(dir + 4) % 16].x / 2;
                g_915c[i].f_08.y += heading_vectors[(int16_t)(dir + 4) % 16].y / 2;
                if (flag) {
                    p.x = g_915c[i].f_1e / 2 + (int16_t)(g_066e[(int16_t)(dir + 12) % 16].x * r) / 128;
                    p.y = g_915c[i].f_1e / 2 + (int16_t)(g_066e[(int16_t)(dir + 12) % 16].y * r) / 128;
                } else {
                    p.x = g_915c[i].f_1e / 2 + (int16_t)(g_066e[(int16_t)(dir + 4) % 16].x * r) / 128;
                    p.y = g_915c[i].f_1e / 2 + (int16_t)(g_066e[(int16_t)(dir + 4) % 16].y * r) / 128;
                }
                q.x = min((int16_t)(sz / 2 + p.x), g_915c[i].f_1e);
                z.x = max((int16_t)(p.x - sz / 2), 0);
                q.y = min((int16_t)(sz / 2 + p.y), g_915c[i].f_1e);
                z.y = max((int16_t)(p.y - sz / 2), 0);
                o.x = max((int16_t)(sz / 2 - p.x), 0);
                o.y = max((int16_t)(sz / 2 - p.y), 0);
                g_915c[i].f_00.x += p.x - sz / 2;
                g_915c[i].f_00.y += p.y - sz / 2;
                bmp = cut_sprite_side(g_3a38[a], flag, object_records[ship_type][a].size,
                                 ship_classes[smarts[a].cls].f_3c, object_records[ship_type][a].frame_gap,
                                 object_records[ship_type][a].heading, 1);
                dc = CreateCompatibleDC(main_dc);
                oldbmp = SelectObject(dc, bmp);
                if (game_palette != 0)
                    oldpal = SelectPalette(dc, game_palette, 0);
                g_915c[i].f_0c = CreateCompatibleDC(main_dc);
                g_915c[i].f_10 = CreateCompatibleBitmap(main_dc, h * 5, h);
                g_915c[i].f_14 = SelectObject(g_915c[i].f_0c, g_915c[i].f_10);
                if (game_palette != 0)
                    g_915c[i].pal = SelectPalette(g_915c[i].f_0c, game_palette, 0);
                PatBlt(g_915c[i].f_0c, 0, 0, h * 5, h, BLACKNESS);
                if (subgame_active == 0) {
                    for (k = 0; k < 5; k++)
                        BitBlt(g_915c[i].f_0c, (int16_t)(sz * k + o.x) >> view_shift, o.y >> view_shift,
                               (int16_t)(q.x - z.x) >> view_shift, (int16_t)(q.y - z.y) >> view_shift, dc,
                               z.x >> view_shift, z.y >> view_shift, SRCCOPY);
                } else {
                    o.x = (int16_t)(o.x * (int32_t)g_88c0.x * (int16_t)(display_size * 2 + 1) / g_88cc) / 3;
                    o.y = (int16_t)(o.y * (int32_t)g_88c0.x * (int16_t)(display_size * 2 + 1) / g_88cc) / 3;
                    for (k = 0; k < 5; k++)
                        BitBlt(g_915c[i].f_0c, h * k + o.x, o.y,
                               (int16_t)((int16_t)(q.x - z.x) * (int32_t)g_88c0.x * (int16_t)(display_size * 2 + 1) / g_88cc) / 3,
                               (int16_t)((int16_t)(q.y - z.y) * (int32_t)g_88c0.x * (int16_t)(display_size * 2 + 1) / g_88cc) / 3,
                               dc,
                               (int16_t)(z.x * (int32_t)g_88c0.x * (int16_t)(display_size * 2 + 1) / g_88cc) / 3,
                               (int16_t)(z.y * (int32_t)g_88c0.x * (int16_t)(display_size * 2 + 1) / g_88cc) / 3,
                               SRCCOPY);
                }
                SelectObject(g_915c[i].f_0c, g_915c[i].f_14);
                g_915c[i].f_12 = make_dll_mask(g_915c[i].f_10);
                g_915c[i].f_14 = SelectObject(g_915c[i].f_0c, g_915c[i].f_10);
                g_915c[i].f_0e = CreateCompatibleDC(main_dc);
                g_915c[i].f_16 = SelectObject(g_915c[i].f_0e, g_915c[i].f_12);
                done = 1;
                SelectObject(dc, oldbmp);
                if (oldpal != 0)
                    SelectPalette(dc, oldpal, 0);
                DeleteDC(dc);
                DeleteObject(bmp);
                play_sound_at(0x6a, ship_type, a, 1);
                break;
            }
        }
    }
    if (done == 0)
        cut_sprite_side(g_3a38[a], flag, object_records[ship_type][a].size,
                   ship_classes[smarts[a].cls].f_3c, object_records[ship_type][a].frame_gap,
                   object_records[ship_type][a].heading, 0);
}

/* Clamp an object's velocity to [-v, v] [inferred]. */
/* 8:1cbe */
void clamp_velocity(OBJREF r, int16_t v)
{
    int16_t type;
    int16_t idx;

    type = r.type;
    idx = r.idx;
    if (object_records[type][idx].vx > v)
        object_records[type][idx].vx = v;
    if (object_records[type][idx].vy > v)
        object_records[type][idx].vy = v;
    if (object_records[type][idx].vx < (int16_t)(-v))
        object_records[type][idx].vx = -v;
    if (object_records[type][idx].vy < (int16_t)(-v))
        object_records[type][idx].vy = -v;
}

/* Direction 0..15 of the vector (dx, dy) from the slope dy/dx
 * [inferred]. */
/* 8:19b0 */
int16_t vector_heading(int16_t dx, int16_t dy)
{
    int32_t d;
    int32_t r;
    int32_t ldx;
    int32_t ldy;
    int16_t dir = 0;

    ldy = dy;
    ldx = dx;
    if (abs32(ldx) > 0)
        d = ldx;
    else
        d = 1;
    r = ldy * 100 / d;
    if (r > 500 || r < -500) {
        if (ldy > 0)
            dir = 8;
        else
            dir = 0;
    }
    if (r < 501 && r > 154) {
        if (ldy > 0)
            dir = 7;
        else
            dir = 15;
    } else if (r < 155 && r > 65) {
        if (ldy > 0)
            dir = 6;
        else
            dir = 14;
    } else if (r < 66 && r > 19) {
        if (ldy > 0)
            dir = 5;
        else
            dir = 13;
    } else if (r < 20 && r > -20) {
        if (ldx > 0)
            dir = 4;
        else
            dir = 12;
    } else if (r < -19 && r > -65) {
        if (ldy > 0)
            dir = 11;
        else
            dir = 3;
    } else if (r < -64 && r > -154) {
        if (ldy > 0)
            dir = 10;
        else
            dir = 2;
    } else if (r < -153 && r > -501) {
        if (ldy > 0)
            dir = 9;
        else
            dir = 1;
    }
    return dir;
}

/* r packs (type << 8) | index. Move an object by n times its velocity,
 * wrapping round the map
 * [inferred]. */
/* 8:1b54 */
void move_object(WORD r, int16_t n)
{
    int16_t saved = 0;
    int16_t type;
    int16_t idx;

    type = HIBYTE(r);
    idx = LOBYTE(r);
    if (type == 14 && object_records[14][idx].f_54 != 0 && in_demons_gate != 0 && g_9e49 == 10)
        return;
    if (object_records[type][idx].tether_type != -1 && type != 10)
        fn_08_1e32(type, idx);
    if (type == g_9328) {
        saved = g_9006;
        g_9006 = 10;
    }
    if (n == 1) {
        object_records[type][idx].pos.x += object_records[type][idx].vx;
        object_records[type][idx].pos.y += object_records[type][idx].vy;
    } else {
        object_records[type][idx].pos.x += object_records[type][idx].vx * n;
        object_records[type][idx].pos.y += object_records[type][idx].vy * n;
    }
    if (subgame_active)
        return;
    if (object_records[type][idx].pos.x > (int16_t)((LO16(map_size)) * 8))
        object_records[type][idx].pos.x = 0;
    if (object_records[type][idx].pos.x < 0)
        object_records[type][idx].pos.x = (LO16(map_size)) * 8;
    if (object_records[type][idx].pos.y > (int16_t)(HI16(map_size) * 8))
        object_records[type][idx].pos.y = 0;
    if (object_records[type][idx].pos.y < 0)
        object_records[type][idx].pos.y = HI16(map_size) * 8;
    if (type == g_9328)
        g_9006 = saved;
}

/* Tether physics for object (type, idx) towing object f32/f34: spring
 * forces, break-off, and redraw of the tether line [inferred]. */
/* near-match 99%: 8:1e32 (only compiler temp slots differ: the original
 * puts the cx/bx spills at bp-44/-42 and the POINT return temps at bp-48
 * and bp-4c; here the return temps come first). pad keeps per at bp-48. */
void fn_08_1e32(int16_t type, int16_t idx)
{
    POINT c;
    POINT dv;
    POINT dp;
    HPEN old;
    int16_t dist;
    int16_t t2;
    int16_t i2;
    int16_t bi;
    int16_t len;
    int16_t u;
    int16_t w;
    int16_t m1;
    int16_t m2;
    int16_t f1;
    int16_t f2;
    int16_t px;
    int16_t py;
    int16_t rest;
    int16_t heavy;
    int16_t k;
    int32_t dot;
    int32_t a;
    int32_t b;
    int16_t force;

    g_915a++;
    if (g_915a > 3)
        g_915a = 0;
    bi = object_records[type][idx].tether;
    if (g_65cc[bi].f_0a == 2)
        heavy = 1;
    else
        heavy = 0;
    object_records[type][idx].pos.x -= object_records[type][idx].vx;
    object_records[type][idx].pos.y -= object_records[type][idx].vy;
    t2 = object_records[type][idx].tether_type;
    i2 = object_records[type][idx].tether_idx;
    /* bare label: resets CL's register tracking (layout only) */
    k = 0;
    rest = 300;
    c.x = object_records[t2][i2].world_size / 2 + object_records[t2][i2].pos.x;
    c.y = object_records[t2][i2].world_size / 2 + object_records[t2][i2].pos.y;
    g_65cc[bi].f_10 = world_to_screen(object_records[type][idx].pos);
    g_65cc[bi].f_18 = world_to_screen(object_records[t2][i2].pos);
    dist = map_distance(&px, &py, object_records[type][idx].pos, c);
    if (dist == 0)
        dist = 1;
    if (t2 == 14) {
        int16_t m;
        int16_t per;

        m = object_records[type][idx].mass;
        per = m / -200 + 8 < 3 ? 3 : m / -200 + 8;
        if (frame_count % per == 0) {
            smarts[i2].fuel -= 3;
            if (smarts[i2].fuel <= 0)
                dist = 1000;
        }
    }
    if ((int16_t)(heavy * 100 + 350) < dist
        || object_records[object_records[type][idx].tether_type][object_records[type][idx].tether_idx].f_18 != 0
        || type == 7) {
        object_records[type][idx].tether_type = -1;
        if (g_65cc[bi].f_04 >= 0) object_records[g_65cc[bi].f_04][g_65cc[bi].f_06].f_36 = -1;
        g_65cc[bi].f_00 = -1;
        g_65cc[bi].f_04 = -1;
        old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
        draw_clipped_line(main_dc, g_65cc[bi].f_1c, g_65cc[bi].f_14);
        draw_clipped_line(main_dc, g_65cc[bi].f_18, g_65cc[bi].f_10);
        SelectObject(main_dc, old);
        trim_live_count(10);
        play_sound(0x69);
        play_sound_at(0x14, type, idx, 1);
    }
    if (dist > 40) {
        if (heavy == 0) {
            if (rest < dist) {
                dv.x = object_records[type][idx].vx - object_records[t2][i2].vx;
                dv.y = object_records[type][idx].vy - object_records[t2][i2].vy;
                len = (int16_t)sqrt_step((int32_t)(int16_t)(dv.x * dv.x + dv.y * dv.y),
                                      (int32_t)(int16_t)(abs_int16(dv.x) + abs_int16(dv.y)));
                dp.x = g_65cc[bi].f_18.x - g_65cc[bi].f_10.x;
                dp.y = g_65cc[bi].f_18.y - g_65cc[bi].f_10.y;
                a = (int32_t)dp.x * dv.x;
                b = (int32_t)dp.y * dv.y;
                dot = a + b;
                if (len == 0)
                    len = 1;
                u = (int16_t)((w = (int16_t)(dot * -100 / ((int32_t)dist * len))) * (int32_t)len / 100);
                force = min((int16_t)(dist - rest), 60) * 50;
                m1 = object_records[type][idx].mass;
                m2 = object_records[t2][i2].mass;
                if (k != 0)
                    m1 /= 3;
                if (rest < 300)
                    m1 /= 3;
                if (force > 3000 && rest >= 300)
                    u = -50;
                if (force > 1800 && rest < 300 && type == ship_type
                    && smarts[idx].f_0e2 == 0 && smarts[idx].f_002 != 0) {
                    object_records[ship_type][i2].f_50 = 60;
                    fn_11_a234(ship_type, i2, type, idx);
                }
                if (dot < 0) {
                    f1 = m2 && (int32_t)m1 * 100 / m2 + 100 ? (int16_t)((int32_t)u * 100 / ((int32_t)m1 * 100 / m2 + 100)) : 0;
                    f2 = u - f1;
                } else
                    f1 = f2 = 0;
                f1 += m1 ? force / m1 : 0;
                object_records[type][idx].vx += (int16_t)((g_17bc / 3 + f1) * dp.x) / dist;
                object_records[type][idx].vy += (int16_t)((g_17bc / 3 + f1) * dp.y) / dist;
                f2 += m2 ? force / m2 : 0;
                object_records[t2][i2].vx -= (int16_t)((g_17be / 3 + f2) * dp.x) / dist;
                object_records[t2][i2].vy -= (int16_t)((g_17be / 3 + f2) * dp.y) / dist;
                g_17bc = f1;
                g_17be = f2;
                if (rest < 300)
                    clamp_velocity((OBJREF){idx, type}, 80);
            }
        } else if (object_records[type][idx].f_53 == 1) {
            object_records[type][idx].vx += px >> 2;
            object_records[type][idx].vy += py >> 2;
        } else if (g_65cc[bi].f_0e != 0) {
            object_records[type][idx].vx = (int16_t)(180L * py / dist) + (int16_t)(px << 3) / dist;
            object_records[type][idx].vy = (int16_t)(-180L * px / dist) + (int16_t)(py << 3) / dist;
        } else {
            object_records[type][idx].vx = (int16_t)(-180L * py / dist) + (int16_t)(px << 3) / dist;
            object_records[type][idx].vy = (int16_t)(180L * px / dist) + (int16_t)(py << 3) / dist;
        }
    }
    object_records[type][idx].pos.x += object_records[type][idx].vx;
    object_records[type][idx].pos.y += object_records[type][idx].vy;
    fn_07_1208();
    old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
    draw_clipped_line(main_dc, g_65cc[bi].f_1c, g_65cc[bi].f_14);
    SelectObject(main_dc, old);
    if (object_records[type][idx].tether_type != -1) {
        g_65cc[bi].f_10 = world_to_screen(object_records[type][idx].pos);
        g_65cc[bi].f_10.x += (object_records[type][idx].vx >> view_shift) + object_records[type][idx].size / 2;
        g_65cc[bi].f_10.y += (object_records[type][idx].vy >> view_shift) + object_records[type][idx].size / 2;
        g_65cc[bi].f_18 = world_to_screen(object_records[t2][i2].pos);
        g_65cc[bi].f_18.x += object_records[t2][i2].size / 2;
        g_65cc[bi].f_18.y += object_records[t2][i2].size / 2;
        if (g_8ff2 != 0)
            old = SelectObject(main_dc, GetStockObject(WHITE_PEN));
        else
            old = SelectObject(main_dc, g_3b44[g_915a]);
        draw_clipped_line(main_dc, g_65cc[bi].f_18, g_65cc[bi].f_10);
        SelectObject(main_dc, old);
    }
    g_65cc[bi].f_14 = g_65cc[bi].f_10;
    g_65cc[bi].f_1c = g_65cc[bi].f_18;
}

/* Slow an object down by one unit per axis once |vx|+|vy| reaches v
 * [inferred: friction]. */
/* 8:1d54 */
void slow_down(OBJREF r, int16_t v)
{
    int16_t sum;
    int16_t sx;
    int16_t sy;
    int16_t type;
    int16_t idx;

    type = r.type;
    idx = r.idx;
    if (object_records[type][idx].vx > 0) {
        sum = object_records[type][idx].vx;
        sx = 1;
    } else {
        sum = -object_records[type][idx].vx;
        sx = -1;
    }
    if (object_records[type][idx].vy > 0) {
        sum += object_records[type][idx].vy;
        sy = 1;
    } else {
        sum -= object_records[type][idx].vy;
        sy = -1;
    }
    if (sum >= v) {
        if (object_records[type][idx].vx != 0)
            object_records[type][idx].vx -= sx;
        if (object_records[type][idx].vy != 0)
            object_records[type][idx].vy -= sy;
    }
}

/* Steer object (type, idx) toward the centre of object (type2, idx2)
 * [inferred]. */
/* 8:348e */
void fn_08_348e(int16_t type, int16_t idx, int16_t type2, int16_t idx2, int16_t speed)
{
    POINT p1;
    POINT p2;
    int16_t dx;
    int16_t dy;
    int16_t vx;
    int16_t vy;
    int16_t d;

    p1 = world_to_screen(object_records[type][idx].pos);
    p2 = world_to_screen(object_records[type2][idx2].pos);
    p1.x <<= view_shift;
    p1.y <<= view_shift;
    p2.x <<= view_shift;
    p2.y <<= view_shift;
    p2.x += object_records[type2][idx2].world_size / 2;
    p2.y += object_records[type2][idx2].world_size / 2;
    dx = p2.x - p1.x;
    dy = p2.y - p1.y;
    vx = object_records[type2][idx2].vx;
    vy = object_records[type2][idx2].vy;
    d = approx_hypot(dx, dy);
    vx += (int32_t)dx * speed / d;
    vy += (int32_t)dy * speed / d;
    object_records[type][idx].vx = vx;
    object_records[type][idx].vy = vy;
}

/* Redraw map object i, masked when something overlaps it [inferred]. */
/* 8:08a6 */
void fn_08_08a6(int16_t i)
{
    RECT r3;
    RECT r1;
    RECT r2;
    int16_t hit;
    int16_t mine;
    int16_t k;
    int16_t size;
    (void)mine;

    mine = hit = 0;
    if (g_915c[i].f_1a < 2) {
        g_915c[i].f_04 = world_to_screen(g_915c[i].f_00);
        return;
    }
    if (subgame_active == 0)
        size = (int16_t)(32 << display_size) >> 1;
    else
        size = (int16_t)((display_size << 6) + 32) / 3;
    SetRect(&r1, g_915c[i].f_04.x, g_915c[i].f_04.y,
            g_915c[i].f_04.x + size, g_915c[i].f_04.y + size);
    for (k = 0; k < g_9146; k++) {
        SetRect(&r2, object_records[(int)g_507c[k]][(int)g_50e0[k]].screen_pos.x, object_records[(int)g_507c[k]][(int)g_50e0[k]].screen_pos.y,
                object_records[(int)g_507c[k]][(int)g_50e0[k]].size + object_records[(int)g_507c[k]][(int)g_50e0[k]].screen_pos.x,
                object_records[(int)g_507c[k]][(int)g_50e0[k]].size + object_records[(int)g_507c[k]][(int)g_50e0[k]].screen_pos.y);
        if (IntersectRect(&r3, &r2, &r1)) {
            hit = 1;
            if (g_507c[k] == ship_type && g_50e0[k] == main_ship)
                mine = 1;
        }
    }
    if (hit) {
        if (g_915c[i].f_04.x > -40 && g_915c[i].f_04.x < (int16_t)(LO16(view_size) + 40)
            && g_915c[i].f_04.y > -40 && g_915c[i].f_04.y < (int16_t)(HI16(view_size) + 40))
            BitBlt(main_dc, g_915c[i].f_04.x, g_915c[i].f_04.y, size, size,
                   g_915c[i].f_0e, 0, 0, SRCAND);
        g_915c[i].f_04 = world_to_screen(g_915c[i].f_00);
        if (g_915c[i].f_04.x > -40 && g_915c[i].f_04.x < (int16_t)(LO16(view_size) + 40)
            && g_915c[i].f_04.y > -40 && g_915c[i].f_04.y < (int16_t)(HI16(view_size) + 40)) {
            BitBlt(main_dc, g_915c[i].f_04.x, g_915c[i].f_04.y, size, size,
                   g_915c[i].f_0e, 0, 0, SRCAND);
            BitBlt(main_dc, g_915c[i].f_04.x, g_915c[i].f_04.y, size, size,
                   g_915c[i].f_0c, g_915c[i].f_1a / 2 % 5 * size, 0, SRCPAINT);
        }
    } else {
        if (g_915c[i].f_04.x > -40 && g_915c[i].f_04.x < (int16_t)(LO16(view_size) + 40)
            && g_915c[i].f_04.y > -40 && g_915c[i].f_04.y < (int16_t)(HI16(view_size) + 40))
            PatBlt(main_dc, g_915c[i].f_04.x, g_915c[i].f_04.y, size, size, BLACKNESS);
        g_915c[i].f_04 = world_to_screen(g_915c[i].f_00);
        if (g_915c[i].f_04.x > -40 && g_915c[i].f_04.x < (int16_t)(LO16(view_size) + 40)
            && g_915c[i].f_04.y > -40 && g_915c[i].f_04.y < (int16_t)(HI16(view_size) + 40))
            BitBlt(main_dc, g_915c[i].f_04.x, g_915c[i].f_04.y, size, size,
                   g_915c[i].f_0c, g_915c[i].f_1a / 2 % 5 * size, 0, SRCCOPY);
    }
}

/* Move the stars against the ship's motion, wrapping round the view
 * with a new random position and colour [inferred]. */
/* 8:1320 */
void fn_08_1320(int16_t still)
{
    int16_t i;

    if (object_records[ship_type][main_ship].f_18 == 1) {
        object_records[ship_type][main_ship].vx = 0;
        object_records[ship_type][main_ship].vy = 0;
    }
    if (still == 0 && g_238c == 0 && object_records[ship_type][main_ship].vx == 0
        && object_records[ship_type][main_ship].vy == 0)
        return;
    for (i = 0; i < g_9152; i++) {
        if (g_91c2[i])
            PatBlt(main_dc, g_2398[i].x, g_2398[i].y, 3, 3, BLACKNESS);
        if (still == 0) {
            if (g_951a) {
                g_2398[i].x -= (int16_t)(g_2394 << display_size) >> 2;
                g_2398[i].y -= (int16_t)(g_2396 << display_size) >> 2;
            } else {
                g_2398[i].x -= (int16_t)(object_records[ship_type][main_ship].vx << display_size) >> 2;
                g_2398[i].y -= (int16_t)(object_records[ship_type][main_ship].vy << display_size) >> 2;
            }
            if (g_238c) {
                g_2398[i].x += (int16_t)(g_2390 << display_size) >> 2;
                g_2398[i].y += (int16_t)(g_2392 << display_size) >> 2;
            }
            if (g_2398[i].x < 0) {
                g_2398[i].x = LO16(view_size);
                g_2398[i].y = rand() % HI16(view_size);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
            } else if (g_2398[i].x > LO16(view_size)) {
                g_2398[i].x = 0;
                g_2398[i].y = rand() % HI16(view_size);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
            }
            if (g_2398[i].y < 0) {
                g_2398[i].y = HI16(view_size);
                g_2398[i].x = rand() % LO16(view_size);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
            } else if (g_2398[i].y > HI16(view_size)) {
                g_2398[i].y = 0;
                g_2398[i].x = rand() % LO16(view_size);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
            }
        }
        if (g_9154 == g_9152) {
            if (!PtInRect(&g_1e5c, g_2398[i])) {
                PatBlt(main_dc, g_2398[i].x, g_2398[i].y, 3, 3, WHITENESS);
                g_91c2[i] = 1;
            } else {
                g_91c2[i] = 0;
            }
        }
    }
    if (g_9154 != g_9152)
        g_9152 = g_9154;
}

/* Random positions and colours for g_9152 entries [inferred: stars]. */
/* 8:190e */
void fn_08_190e(void)
{
    int16_t i;

    for (i = 0; i < g_9152; i++) {
        g_2398[i].x = rand() % LO16(view_size);
        g_2398[i].y = rand() % HI16(view_size);
        g_2f04[i] = PALETTERGB(255, rand() % 255, rand() % 255);
        g_91d4[i] = rand() % 3 + 1;
        g_91e6[i] = rand() % 40;
        g_91c2[i] = 1;
    }
}

/* Stars: move them against the ship's motion (deeper stars slower),
 * wrap them round the play view and draw them twinkling; every second
 * call only [inferred]. */
/* 8:158a */
void fn_08_158a(int16_t still)
{
    int16_t i;
    int16_t maxsz;
    int16_t t1;
    int16_t t2;
    int16_t c;
    int16_t sz;

    g_06ae++;
    if (g_06ae > 1)
        g_06ae = 0;
    if (still)
        g_06ae = 0;
    if (g_06ae != 0)
        return;
    if (g_8ff2) {
        fn_08_1320(still);
        return;
    }
    if (display_size == 0)
        maxsz = 2;
    else
        maxsz = 3;
    if (object_records[ship_type][main_ship].f_18 == 1
        || (object_records[ship_type][main_ship].f_54 != 0 && in_demons_gate != 0)) {
        object_records[ship_type][main_ship].vx = 0;
        object_records[ship_type][main_ship].vy = 0;
    }
    for (i = 0; i < g_9152; i++) {
        if (g_91c2[i])
            (t1 = g_91d4[i] > maxsz ? maxsz : g_91d4[i], PatBlt(main_dc, g_2398[i].x, g_2398[i].y, t1, t1, BLACKNESS));
        if (still == 0) {
            t1 = display_size + 1;
            t2 = 6 - g_91d4[i];
            if (g_951a) {
                g_2398[i].x -= (int16_t)(g_2394 << t1) >> t2;
                g_2398[i].y -= (int16_t)(g_2396 << t1) >> t2;
            } else {
                g_2398[i].x -= (int16_t)(object_records[ship_type][main_ship].vx << t1) >> t2;
                g_2398[i].y -= (int16_t)(object_records[ship_type][main_ship].vy << t1) >> t2;
            }
            if (g_238c) {
                g_2398[i].x += (int16_t)(g_2390 << t1) >> t2;
                g_2398[i].y += (int16_t)(g_2392 << t1) >> t2;
            }
            if (g_2398[i].x < g_1d30.left) {
                g_2398[i].x = g_1d30.right;
                g_2398[i].y = rand() % (int16_t)(g_1d30.bottom - g_1d30.top);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
                g_91d4[i] = rand() % 3 + 1;
            } else if (g_2398[i].x > g_1d30.right) {
                g_2398[i].x = g_1d30.left;
                g_2398[i].y = rand() % (int16_t)(g_1d30.bottom - g_1d30.top);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
                g_91d4[i] = rand() % 3 + 1;
            }
            if (g_2398[i].y < g_1d30.top) {
                g_2398[i].y = g_1d30.bottom;
                g_2398[i].x = rand() % (int16_t)(g_1d30.right - g_1d30.left);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
                g_91d4[i] = rand() % 3 + 1;
            } else if (g_2398[i].y > g_1d30.bottom) {
                g_2398[i].y = g_1d30.top;
                g_2398[i].x = rand() % (int16_t)(g_1d30.right - g_1d30.left);
                g_2f04[i] = RGB(255, rand() % 255, rand() % 255);
                g_91d4[i] = rand() % 3 + 1;
            }
        }
        if (g_9154 == g_9152) {
            if (!PtInRect(&g_1e5c, g_2398[i])) {
                t1 = g_91e6[i] / 5;
                if (t1 < 4)
                    c = t1 + 10;
                else
                    c = 18 - t1;
                sz = g_91d4[i] > maxsz ? maxsz : g_91d4[i];
                t2 = SelectObject(main_dc, g_3b4c[c]);
                PatBlt(main_dc, g_2398[i].x, g_2398[i].y, sz, sz, PATCOPY);
                SelectObject(main_dc, t2);
                if (g_91e6[i] < 40)
                    g_91e6[i]++;
                else
                    g_91e6[i] = 0;
                g_91c2[i] = 1;
            } else {
                g_91c2[i] = 0;
            }
        }
    }
    tween_stars(maxsz);
    if (g_9154 != g_9152)
        g_9152 = g_9154;
}

/* Distance from a to b on the wrapping map (in 8-unit cells), with the
 * offsets stored to *p and *q [inferred]. */
/* 8:285a */
int16_t map_distance(int16_t *p, int16_t *q, POINT a, POINT b)
{
    int16_t dy;
    int16_t dx;
    int16_t ty;
    int16_t tx;
    int32_t g;
    int32_t adx;
    int32_t ady;

    if (subgame_active == 0) {
        b.y >>= 3;
        a.y >>= 3;
        b.x >>= 3;
        a.x >>= 3;
        dx = b.x - a.x;
        if (abs_int16(dx) > (LO16(map_size)) >> 1) {
            tx = 0 > dx ? b.x + (LO16(map_size)) : b.x - (LO16(map_size));
            dx = tx - a.x;
        }
        dy = b.y - a.y;
        if (abs_int16(dy) > HI16(map_size) >> 1) {
            ty = 0 > dy ? b.y + HI16(map_size) : b.y - HI16(map_size);
            dy = ty - a.y;
        }
    } else {
        b = world_to_screen(b);
        a = world_to_screen(a);
        dx = b.x - a.x;
        dy = b.y - a.y;
    }
    ady = abs_int16(dy);
    adx = abs_int16(dx);
    if (adx < ady)
        g = (adx >> 1) + ady;
    else
        g = (ady >> 1) + adx;
    *p = dx;
    *q = dy;
    return g ? ((ady * ady + adx * adx) / g + g) >> 1 : 1;
}

/* World point to screen point [inferred]: relative to the view origin
 * DS:240c/2410, wrapped the short way round the map, scaled down by
 * g_9150; in the sub-game a linear map (inverse of 8:2bbe). */
/* 8:29ea */
POINT world_to_screen(POINT pt)
{
    POINT r;
    int32_t lx;
    int32_t ly;

    lx = pt.x;
    ly = pt.y;
    if (subgame_active == 0) {
        r.x = (int16_t)((lx - view_origin_x) >> view_shift);
        if (abs_int16((int16_t)lx - (LO16(view_size) << (view_shift - 1)) - (int16_t)view_origin_x) > (int16_t)((LO16(map_size)) * 4)
            && (g_9320 != 6 || g_9eb5 == 1))
            r.x = (int16_t)(((0 > r.x ? (int32_t)pt.x + (int16_t)((LO16(map_size)) * 8) : (int32_t)pt.x - (int16_t)((LO16(map_size)) * 8))
                         - view_origin_x) >> view_shift);
        r.y = (int16_t)((ly - view_origin_y) >> view_shift);
        if (abs32(ly - (int16_t)(HI16(view_size) << (view_shift - 1)) - view_origin_y) > (int16_t)(HI16(map_size) * 4)
            && (g_9320 != 6 || g_9eb5 == 1))
            r.y = (int16_t)(((0 > r.y ? (int32_t)pt.y + (int16_t)(HI16(map_size) * 8) : (int32_t)pt.y - (int16_t)(HI16(map_size) * 8))
                         - view_origin_y) >> view_shift);
    } else {
        r.x = (int16_t)(pt.x * (int32_t)g_88c0.x / g_88cc) + g_88c4.x;
        r.y = (int16_t)(pt.y * (int32_t)g_88c0.x / g_88cc) + g_88c4.y;
    }
    return r;
}

/* Integer square root, one Newton step from guess g [inferred]. The loop
 * after the return is dead code in the original. */
/* The dead store a = (unsigned)b is removed, but it makes CL forget that ax
 * holds g's low word, so the loop's g < 3 test reloads it (layout only). */
/* 8:1290 */
int32_t sqrt_step(int32_t n, int32_t g)
{
    int16_t i;
    int32_t b;

    if (g < 3)
        g = 3;
    return ((n / g + g)) >> 1;
    do {
        if (g < 3)
            g = 3;
        b = (n - g * g) / (2 * g) + g;
        g = b;
        i++;
    } while (i < 1);
}

/* Distance approximation: start from max + min/2, one Newton step of the
 * square root of a*a + b*b [inferred]. */
/* Returns int although the expression is long (the result is truncated). */
/* 8:35d0 */
int16_t approx_hypot(int32_t a, int32_t b)
{
    int32_t aa;
    int32_t ab;
    int32_t g;

    ab = abs32(b);
    aa = abs32(a);
    if (aa < ab)
        g = (aa >> 1) + ab;
    else
        g = (ab >> 1) + aa;
    return g ? ((b * b + a * a) / g + g) >> 1 : 1;
}

/* Screen point to world point [inferred]: scaled by g_9150 and offset by
 * the view origin, wrapped to the map; in the sub-game a linear map. */
/* 8:2bbe */
POINT screen_to_world(POINT pt)
{
    POINT r;
    int16_t oy;
    int16_t ox;
    int32_t lx;
    int32_t ly;

    if (subgame_active == 0) {
        oy = g_2402;
        ox = g_2400;
        if (ox < 0)
            ox += (LO16(map_size)) * 8;
        if (oy < 0)
            oy += HI16(map_size) * 8;
        lx = (int32_t)ox + (int16_t)(pt.x << view_shift);
        ly = (int32_t)oy + (int16_t)(pt.y << view_shift);
        if (lx > (int16_t)((LO16(map_size)) * 8))
            lx -= (int16_t)((LO16(map_size)) * 8);
        if (ly > (int16_t)(HI16(map_size) * 8))
            ly -= (int16_t)(HI16(map_size) * 8);
        r.x = (int16_t)lx;
        r.y = (int16_t)ly;
        return r;
    }
    r.x = (int16_t)((int16_t)(pt.x - g_88c4.x) * g_88cc / g_88c0.x);
    r.y = (int16_t)((int16_t)(pt.y - g_88c4.y) * g_88cc / g_88c0.x);
    return r;
}

/* Direction to aim from object (t1, i1) at the moving object (t2, i2):
 * a lead from the target's velocity and the shooter's speed [inferred]. */
/* 8:2658 */
int16_t fn_08_2658(int16_t t1, int16_t i1, int16_t t2, int16_t i2)
{
    int32_t side;
    int32_t speed;
    int32_t diff;
    int32_t e2;
    int32_t e1;
    int32_t f1;
    int32_t f2;
    int32_t sq;
    int16_t dist;
    int16_t dx;
    int16_t dy;
    int16_t r;

    dist = map_distance(&dx, &dy, object_records[t1][i1].pos, object_records[t2][i2].pos);
    side = (int32_t)object_records[t2][i2].vx * dy / dist - (int32_t)object_records[t2][i2].vy * dx / dist;
    speed = approx_hypot(object_records[t1][i1].vx, object_records[t1][i1].vy);
    if (speed < 30)
        speed = 50;
    if (speed < side)
        return vector_heading(dx, dy);
    sq = speed * speed - side * side;
    r = (int16_t)sqrt_step(sq, diff = abs32(speed) - abs32(side));
    e1 = (int32_t)r * dx / dist;
    e2 = (int32_t)dy * side / dist;
    f1 = -((int32_t)dx * side / dist);
    f2 = (int32_t)r * dy / dist;
    return vector_heading((int16_t)(e2 + e1), (int16_t)(f1 + f2));
}
