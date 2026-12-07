/* INSPACE.EXE segment 12 (selector 1058). No 32-bit code anywhere in this
 * segment: compiled with /G2 [inferred, confirmed by matches]. */
#include "game.h"

/* DS:05a0 is read as an int here (map width [inferred]); inspace.h
 * declares it long. */
                                    

/* 12:0a26 */
void fn_12_0a26(int16_t a)
{
    int16_t i;

    for (i = 0; i < 45; i++) {
        if (g_1e90[i].f_00 == -1) {
            g_1e90[i].f_0a = 3;
            g_1e90[i].f_00 = 1;
            g_1e90[i].f_02 = 0xb;
            g_1e90[i].f_06 = 6;
            g_1e90[i].f_08 = a;
            if (i > g_9434)
                g_9434 = i;
            g_5170[i] = object_records[6][a].screen_pos;
            g_5224[i] = object_records[6][a].pos;
            if (i > g_9434)
                g_9434 = i;
            g_9430++;
            break;
        }
    }
    play_sound_at(0x45, 6, a, 1);
    g_6670[a + 4].f_1a = 0;
}

/* 12:0dc4 */
int16_t fn_12_0dc4(int16_t type, int16_t idx, int16_t v)
{
    object_records[type][idx].damage += v;
    if (object_records[type][idx].f_2f == 0)
        object_records[type][idx].f_2f = 1;
    object_records[type][idx].f_50 = object_records[type][idx].damage / 10 < 1 ? 1 : object_records[type][idx].damage / 10;
    if (object_records[type][idx].f_50 > 5) {
        object_records[type][idx].on_destroy(type, idx);
        trim_live_count(type);
        return 1;
    }
    return 0;
}

/* Release an object's memory DC and bitmap [inferred]. */
/* 12:26a4 */
void free_object_mem_dc(int16_t type, int16_t idx)
{
    if (object_records[type][idx].mem_dc) {
        SelectObject(object_records[type][idx].mem_dc, object_records[type][idx].old_bitmap);
        if (game_palette)
            SelectPalette(object_records[type][idx].mem_dc, object_records[type][idx].old_palette, 0);
        DeleteDC(object_records[type][idx].mem_dc);
        object_records[type][idx].mem_dc = 0;
    }
    if (object_records[type][idx].mem_bitmap) {
        DeleteObject(object_records[type][idx].mem_bitmap);
        object_records[type][idx].mem_bitmap = 0;
    }
}

/* 12:6cf6 */
void fn_12_6cf6(void)
{
    int16_t t;
    int16_t i;

    for (t = g_9326; t <= ship_type; t++) {
        for (i = 0; i < object_live_counts[t]; i++) {
            if (object_records[t][i].f_54) {
                object_records[t][i].vy = 0;
                object_records[t][i].vx = object_records[t][i].vy;
            }
        }
    }
}

/* 12:6d64 */
void give_weapon(int16_t a, int16_t b)
{
    int16_t i;

    for (i = 1; i < smarts[a].weapon_count; i++)
        if (smarts[a].weapon[i] == b)
            return;
    if (smarts[a].weapon_count > 9)
        return;
    smarts[a].weapon_count++;
    i = smarts[a].weapon_count - 1;
    smarts[a].weapon[i] = b;
    smarts[a].ammo[i] = 20;
    if (weapon_types[b].f_12)
        fn_10_533a(smarts[a].weapon[i]);
}

/* 12:6a60 */
void fn_12_6a60(int16_t type, int16_t idx)
{
    int16_t i;

    if (near_view(world_to_screen(object_records[type][idx].pos)))
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
               object_records[type][idx].size, object_records[type][idx].size, BLACKNESS);
    if (type == 6) {
        g_6670[idx + 4].r.right = weapon_types[g_6670[idx + 4].f_04.x].lifetime;
        g_6670[idx + 4].f_04.x = -1;
    }
    for (i = 0; i < 5; i++)
        fn_07_5b68(type, idx, 1);
    object_records[type][idx].f_18 = 1;
}

/* Nearest live object of type g_9324 within 700 of (type, idx), as
 * (g_9324 << 8) | index, or -1 [inferred]. */
/* 12:6706 */
int16_t fn_12_6706(int16_t type, int16_t idx)
{
    int16_t i;
    int16_t d;
    int16_t best;
    int16_t bi;
    int16_t k;
    int16_t j;

    if (g_9320 == 6) {
        k = fn_04_8c80();
        if (k >= 0 && object_records[14][k].f_51 == 0)
            return (char)k | ship_type << 8;
        else
            return -1;
    }
    best = 20000;
    bi = -1;
    for (i = 0; i <= last_smart; i++) {
        if (object_records[ship_type][i].f_18 == 0) {
            d = map_distance(&k, &j, object_records[type][idx].pos, object_records[ship_type][i].pos);
            if (d < best) {
                best = d;
                bi = i;
            }
        }
    }
    if (best >= 700)
        return -1;
    return (char)bi | ship_type << 8;
}

/* Not yet decompiled: stubs so calls to them compile as near calls. */

/* Object (type, idx) explodes into debris particles [inferred]. */
/* 12:274a */
void explode_object(int16_t type, int16_t idx)
{
    int16_t k;
    int16_t j;
    int16_t n = 0;

    if (object_live_counts[type] <= idx) {
        g_9498++;
        if (object_counts[type] <= idx)
            return;
        if (type == ship_type && idx > last_smart)
            return;
    }
    if (type == 4)
        g_698c = now_ms + 10000;
    if (!(type == 8 && g_3d50[idx].f_1c == 1)
        && near_view(world_to_screen(object_records[type][idx].pos)))
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
               object_records[type][idx].size, object_records[type][idx].size, BLACKNESS);
    if (object_records[type][idx].f_48 == 1) {
        n = 1;
    } else {
        switch (detail_level) {
        case 0:
            n = (int16_t)(object_records[type][idx].f_48 * 30) / 100;
            break;
        case 1:
            n = (int16_t)(object_records[type][idx].f_48 * 60) / 100;
            break;
        case 2:
            n = object_records[type][idx].f_48;
            break;
        case 3:
            n = (int16_t)(object_records[type][idx].f_48 * 130) / 100;
            break;
        }
        n = n < 2 ? 2 : n;
    }
    if (g_9430 > 10)
        n = (int16_t)((35 - g_9430) * n) / 25 < 1 ? 1 : (int16_t)((35 - g_9430) * n) / 25;
    for (k = 0; k < n; k++) {
        for (j = 0; j < 45; j++) {
            if (g_1e90[j].f_00 == -1) {
                if (k == 0)
                    g_1e90[j].f_0a = 4;
                else
                    g_1e90[j].f_0a = 1;
                g_1e90[j].f_00 = 1;
                if (j > g_9434)
                    g_9434 = j;
                g_1e90[j].f_10 = (int32_t)(rand() % 110) + (int16_t)(k * 30) + now_ms;
                g_1e90[j].f_02 = 10;
                if (k > (detail_level >> 1) + 2 && rand() % 10 <= 6) {
                    g_1e90[j].f_02 -= rand() % 4 + 4;
                    g_1e90[j].f_10 += 60;
                }
                g_1e90[j].f_06 = type;
                g_1e90[j].f_08 = idx;
                { 
                if (k == 0) {
                    g_5224[j] = object_records[type][idx].pos;
                    g_5170[j] = world_to_screen(g_5224[j]);
                } else {
                    g_5224[j].x = (rand() % (int16_t)((n + 40) * 2) - n - 40) * 8
                        + object_records[type][idx].world_size / 2 + object_records[type][idx].pos.x;
                    g_5224[j].y = (rand() % (int16_t)((n + 40) * 2) - n - 40) * 8
                        + object_records[type][idx].world_size / 2 + object_records[type][idx].pos.y;
                    g_5170[j] = world_to_screen(g_5224[j]);
                }
                }
                g_9430++;
                break;
            }
        }
    }
    if (!(type == 8 && g_3d50[idx].f_1c == 1)) {
        object_records[type][idx].f_18 = 1;
        if (type == ship_type && idx == main_ship) {
            if (flow_interactive) {
                g_1e84 = now_ms + 1500;
            } else {
                g_1e84 = 0;
                g_1e80 = now_ms + 1500;
            }
        }
    }
    if (type == 6) {
        g_6670[idx + 4].r.right = weapon_types[g_6670[idx + 4].f_04.x].lifetime;
        g_6670[idx + 4].f_04.x = -1;
    }
    play_sound_at(0x45, type, idx, 1);
}

/* Scale a size to the current zoom (g_9156) [inferred]. */
#define SC(n) ((n) << display_size >> 1)

/* Draw the type-4 object idx shrinking as its f51 counter runs down
 * [inferred]. */
/* 12:0e5c */
void fn_12_0e5c(int16_t idx)
{
    int16_t v;
    int16_t w;
    int16_t h;
    int16_t sx;
    int16_t flag;

    w = object_records[4][idx].size;
    h = object_records[4][idx].frame_gap;
    if (g_8ffe != 0 && object_records[4][idx].f_51 > 8)
        flag = 1;
    else
        flag = 0;
    object_records[4][idx].f_51 -= (char)g_8ffe;
    if (object_records[4][idx].f_51 < 0)
        object_records[4][idx].f_51 = 0;
    v = 9 - object_records[4][idx].f_51;
    SetStretchBltMode(main_dc, 3);
    if (object_records[4][idx].f_48 == main_ship && detail_level > 1 && (v & 1))
        fn_07_1208();
    if ((meal == 3 || meal == 4) && object_records[4][idx].f_26 != 0)
        sx = h + w;
    else
        sx = 0;
    if (object_records[4][idx].on_screen == 0)
        return;
    switch (v) {
    case 0:
        StretchBlt(main_dc, object_records[4][idx].screen_pos.x, object_records[4][idx].screen_pos.y, w, w,
                   surface_dcs[4], sx - SC(3) + h, h - SC(3), SC(6) + w, SC(6) + w, SRCCOPY);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        StretchBlt(main_dc, SC(v) * 2 + object_records[4][idx].screen_pos.x, object_records[4][idx].screen_pos.y - SC(2),
                   w - SC(v) * 4, SC(3) + w,
                   surface_dcs[4], sx, 0, h * 2 + w, h * 2 + w, SRCCOPY);
        if (g_8ffe != 0) {
            PatBlt(main_dc, object_records[4][idx].screen_pos.x - SC(2) + SC(v) * 2, object_records[4][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
            PatBlt(main_dc, object_records[4][idx].screen_pos.x - SC(v) * 2 + w, object_records[4][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        v -= 4;
        StretchBlt(main_dc, SC(8) + object_records[4][idx].screen_pos.x,
                   SC(2) * v + object_records[4][idx].screen_pos.y - 1,
                   w - SC(16), w - SC(4) * v + 1,
                   surface_dcs[4], sx, 0, h * 2 + w, h * 2 + w, SRCCOPY);
        if (g_8ffe != 0) {
            PatBlt(main_dc, SC(6) + object_records[4][idx].screen_pos.x, object_records[4][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
            PatBlt(main_dc, object_records[4][idx].screen_pos.x - SC(16) + SC(8) + w, object_records[4][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
        }
        break;
    case 9:
        PatBlt(main_dc, object_records[4][idx].screen_pos.x, object_records[4][idx].screen_pos.y, w, w, BLACKNESS);
        trim_live_count(4);
        fn_07_1208();
        break;
    }
    if (flag) {
        PatBlt(main_dc, object_records[4][idx].screen_pos.x, object_records[4][idx].screen_pos.y, w, SC(3), BLACKNESS);
        PatBlt(main_dc, object_records[4][idx].screen_pos.x, object_records[4][idx].screen_pos.y - SC(3) + w, w, SC(3),
               BLACKNESS);
        PatBlt(main_dc, object_records[4][idx].screen_pos.x, SC(3) + object_records[4][idx].screen_pos.y, SC(3),
               w - SC(6), BLACKNESS);
        PatBlt(main_dc, object_records[4][idx].screen_pos.x - SC(3) + w, SC(3) + object_records[4][idx].screen_pos.y,
               SC(3), w - SC(6), BLACKNESS);
    }
}

/* Draw object (type, idx) shrinking as its f51 counter runs down
 * [inferred]; the general form of fn_12_0e5c. */
/* 12:129e */
void fn_12_129e(int16_t type, int16_t idx)
{
    int16_t v;
    int16_t w;
    int16_t h;
    int16_t k = 0;
    int16_t sx = 0;
    int16_t flag;

    w = object_records[type][idx].size;
    h = object_records[type][idx].frame_gap;
    if (g_8ffe != 0 && object_records[type][idx].f_51 > 8)
        flag = 1;
    else
        flag = 0;
    object_records[type][idx].f_51 -= (char)g_8ffe;
    if (object_records[type][idx].f_51 < 0)
        object_records[type][idx].f_51 = 0;
    v = 9 - object_records[type][idx].f_51;
    SetStretchBltMode(main_dc, 3);
    if (type == 11) {
        k = object_records[type][idx].f_4a;
        sx = 0;
    } else if (type == 6) {
        k = weapon_types[g_6670[idx + 4].f_04.x].surface;
        sx = ((int16_t)(weapon_types[g_6670[idx + 4].f_04.x].f_2e - 1) < 0 ? 0 : weapon_types[g_6670[idx + 4].f_04.x].f_2e - 1)
            * (h + w);
    }
    if (k > 100 || k < 0) {
        g_9498++;
        g_6670[idx + 4].f_04.x = 16;
        k = weapon_types[16].surface;
    }
    if (object_records[type][idx].f_48 == main_ship && detail_level > 1 && (v & 1))
        fn_07_1208();
    if (object_records[type][idx].on_screen == 0)
        return;
    switch (v) {
    case 0:
        StretchBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y, w, w,
                   surface_dcs[k], sx - SC(2) + h, h - SC(2), SC(4) + w, SC(4) + w, SRCCOPY);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        StretchBlt(main_dc, SC(v) * 2 + object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y - SC(2),
                   w - SC(4) * v, SC(4) + w,
                   surface_dcs[k], sx - SC(4) + h, h - 2, SC(8) + w, SC(4) + w, SRCCOPY);
        if (g_8ffe != 0) {
            PatBlt(main_dc, SC(2) * (v - 1) + object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
            PatBlt(main_dc, object_records[type][idx].screen_pos.x - SC(v) * 2 + w, object_records[type][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        v -= 4;
        StretchBlt(main_dc, SC(8) + object_records[type][idx].screen_pos.x,
                   SC(2) * v + object_records[type][idx].screen_pos.y - 1,
                   w - SC(16), SC(2) - SC(4) * v + w,
                   surface_dcs[k], sx - SC(4) + h, h - SC(4), SC(8) + w, SC(8) + w, SRCCOPY);
        if (g_8ffe != 0) {
            PatBlt(main_dc, SC(6) + object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
                   SC(2), w, BLACKNESS);
            PatBlt(main_dc, object_records[type][idx].screen_pos.x - SC(16) + SC(8) + w,
                   object_records[type][idx].screen_pos.y, SC(2), w, BLACKNESS);
        }
        break;
    case 9:
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y, w, w, BLACKNESS);
        trim_live_count(type);
        fn_07_1208();
        break;
    }
    if (flag) {
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y, w, SC(3), BLACKNESS);
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y + w - 3, w, SC(3),
               BLACKNESS);
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, SC(3) + object_records[type][idx].screen_pos.y, SC(3),
               w - SC(6), BLACKNESS);
        PatBlt(main_dc, object_records[type][idx].screen_pos.x - SC(3) + w, SC(3) + object_records[type][idx].screen_pos.y,
               SC(3), w - SC(6), BLACKNESS);
    }
}

/* A pair of type-8 objects 2a, 2a+1 (a sliding gate [inferred]): moves,
 * draws, and handles what touches it. */
/* 12:1776 */
void fn_12_1776(int16_t a)
{
    int16_t i;
    int16_t ref;
    int16_t k;
    int16_t ref2;
    int16_t w = 0;
    int16_t w2 = 0;
    POINT pt;
    HGDIOBJ old;
    int16_t flag;
    int16_t n;

    for (i = a * 2; i < (int16_t)((a + 1) * 2); i++)
        object_records[8][i].f_1c = 0;
    if (g_9492 && a == 0) {
        g_9492 += g_9494;
        if (g_9492 > 4 || g_9492 < 2)
            g_9494 = -g_9494;
    }
    for (i = a * 2; i < (int16_t)((a + 1) * 2); i++) {
        if (g_6670[a].f_1a) {
            if ((int16_t)(a * 2 - i + 1) == 0)
                w2 = object_records[8][i].pos.x - object_records[8][i].world_size - object_records[8][i - 1].pos.x + 16;
            if ((int16_t)(a * 2) == i) {
                object_records[8][i].pos.x += g_6670[a].f_1a * 8;
                object_records[8][i].vx = g_6670[a].f_1a * 8;
                w = object_records[8][i + 1].pos.x - object_records[8][i].pos.x - object_records[8][i].world_size;
                g_6670[a].r.left += g_6670[a].f_1a * 8;
            } else {
                object_records[8][i].pos.x -= g_6670[a].f_1a * 8;
                object_records[8][i].vx = -(g_6670[a].f_1a * 8);
                w = object_records[8][i].pos.x - object_records[8][i].world_size - object_records[8][i - 1].pos.x;
                g_6670[a].r.right -= g_6670[a].f_1a * 8;
            }
            if (g_6670[a].f_12 < w || g_6670[a].f_16 > w) {
                if (g_9320 == 7)
                    g_6670[a].f_1a = 0;
                else
                    g_6670[a].f_1a = -g_6670[a].f_1a;
            }
        } else if ((int16_t)(a * 2 - i + 1) == 0) {
            w2 = w = object_records[8][i].pos.x - object_records[8][i].world_size - object_records[8][i - 1].pos.x;
        }
        if (object_records[8][i].on_screen) {
            if (object_records[8][i].f_2f > 2) {
                k = 2;
                if (object_records[8][i].f_2f > 4)
                    old = SelectObject(main_dc, g_3b74[max((int16_t)(object_records[8][i].f_2f - g_9492), 1)]);
                else
                    old = SelectObject(main_dc, g_3b74[max((int16_t)(object_records[8][i].f_2f + g_9492 - 1), 1)]);
                if (object_records[8][i].f_6a < now_ms) {
                    object_records[8][i].f_2f--;
                    object_records[8][i].f_6a = now_ms + 3000;
                }
                flag = 1;
            } else {
                old = 0;
                if (object_records[8][i].f_2f < 0) {
                    if (rand() % 7 == 2)
                        fn_07_5b68(8, i, 0);
                    object_records[8][i].f_2f++;
                }
                k = 1;
                flag = 0;
            }
            object_records[8][i].src_x = (object_records[8][i].size + object_records[8][i].frame_gap) * ((int16_t)(i - a * 2) % 2)
                + object_records[8][i].frame_gap;
            draw_object((char)i | 0x800, 1, surface_dcs[k], flag);
            if (old)
                SelectObject(main_dc, old);
        }
        if ((int16_t)(a * 2 - i + 1) == 0 && (object_records[8][i - 1].on_screen || object_records[8][i].on_screen)) {
            old = SelectObject(main_dc, g_3b88[g_9492]);
            g_6670[a].f_00.x = g_6670[a].f_04.x;
            g_6670[a].f_00.y = g_6670[a].f_04.y;
            if (object_records[8][i - 1].on_screen)
                pt = object_records[8][i - 1].screen_pos;
            else
                pt = world_to_screen(object_records[8][i - 1].pos);
            g_6670[a].f_04.x = object_records[8][i - 1].size + pt.x;
            g_6670[a].f_04.y = SC(15) + pt.y;
            if (g_6670[a].f_04.x != g_6670[a].f_00.x || g_6670[a].f_04.y != g_6670[a].f_00.y)
                PatBlt(main_dc, g_6670[a].f_00.x, g_6670[a].f_00.y, SC(1) + (w2 >> view_shift), SC(2),
                       BLACKNESS);
            PatBlt(main_dc, g_6670[a].f_04.x, g_6670[a].f_04.y, w >> view_shift, SC(2), PATCOPY);
            if (old)
                SelectObject(main_dc, old);
            if (g_91fc == 0 && now_ms > g_1928) {
                HBITMAP bmp;
                HGDIOBJ oldbmp;
                HDC dc;
                HPALETTE oldpal = 0;

                g_1928 = now_ms + 400;
                g_0d0a = !g_0d0a;
                bmp = rescale_surface(-1, -1, bmp = load_dll_bitmap("OUT_SIGN"), -1);
                dc = CreateCompatibleDC(main_dc);
                oldbmp = SelectObject(dc, bmp);
                if (game_palette)
                    oldpal = SelectPalette(dc, game_palette, 0);
                BitBlt(g_39ea, SC(2) + object_records[8][i].frame_gap, SC(10) + object_records[8][i].frame_gap, SC(26), SC(13),
                       dc, SC(26) * g_0d0a, 0, SRCCOPY);
                BitBlt(g_39ea, object_records[8][i].frame_gap * 2 + object_records[8][i].size + SC(7),
                       object_records[8][i].frame_gap + SC(10), SC(26), SC(13),
                       dc, SC(26) * g_0d0a, 0, SRCCOPY);
                SelectObject(dc, oldbmp);
                if (oldpal)
                    SelectPalette(dc, oldpal, 0);
                DeleteDC(dc);
                if (bmp) {
                    DeleteObject(bmp);
                    bmp = 0;
                }
            }
        }
        if (object_records[8][i].on_screen && object_records[8][i].f_1c == 0) {
            g_943a = 8;
            g_943c = i;
            ref = find_collision((char)i | 0x800);
            if (ref != -1) {
                if (HIBYTE(ref) == g_9328) {
                    if (object_records[HIBYTE(ref)][LOBYTE(ref)].mass == 120) {
                        object_records[8][i].f_2f = min(object_records[8][i].f_2f + 1, 9);
                        object_records[8][i].f_6a = now_ms + 5000;
                    } else if (object_records[HIBYTE(ref)][LOBYTE(ref)].mass == 200
                               && object_records[8][i].f_2f > 0) {
                        object_records[8][i].f_2f = -(object_records[8][i].f_2f * 5);
                    }
                }
                damage_object(8, i, HIBYTE(ref), LOBYTE(ref),
                           fn_08_546c(ref, &object_records[8][i].vx, &object_records[8][i].vy,
                                      object_records[8][i].world_size + 2, object_records[8][i].mass));
            }
            ref2 = fn_12_1f7a(a);
            n = 0;
            if (HIBYTE(ref2) == ship_type)
                n = smarts[LOBYTE(ref2)].cloaked;
            if (HIBYTE(ref2) == ship_type && LOBYTE(ref2) == main_ship
                && (object_records[HIBYTE(ref2)][LOBYTE(ref2)].dissolve_state == 0 || n)) {
                fn_12_2288(HIBYTE(ref2), LOBYTE(ref2));
                g_1e80 = now_ms + 1000;
            } else if (ref2 >= 0 && (object_records[HIBYTE(ref2)][LOBYTE(ref2)].dissolve_state == 0 || n)) {
                fn_12_2288(HIBYTE(ref2), LOBYTE(ref2));
                PatBlt(main_dc, object_records[HIBYTE(ref2)][LOBYTE(ref2)].screen_pos.x,
                       object_records[HIBYTE(ref2)][LOBYTE(ref2)].screen_pos.y,
                       object_records[HIBYTE(ref2)][LOBYTE(ref2)].size,
                       object_records[HIBYTE(ref2)][LOBYTE(ref2)].size, BLACKNESS);
                play_sound_at(0x27, HIBYTE(ref2), LOBYTE(ref2), 1);
            }
        }
    }
}

/* Draw the line a-b clipped to the play view (0..g_90ea, 0..g_90ec)
 * [inferred]. Slopes are 25.7 fixed point. */
/* 12:7256 */
void draw_clipped_line(HDC dc, POINT a, POINT b)
{
    int16_t side;
    int32_t slope;
    int32_t icpt;
    int32_t v;
    POINT pt[2];

    pt[1].y = pt[1].x = pt[0].y = pt[0].x = -1;
    if (!(a.x >= 0 && a.x <= LO16(view_size) && b.x >= 0 && b.x <= LO16(view_size)
          && a.y >= 0 && a.y <= HI16(view_size) && b.y >= 0 && b.y <= HI16(view_size))) {
        if (b.x == a.x)
            b.x++;
        if (b.y == a.y)
            b.y++;
        if (a.y < 0 && b.y < 0)
            return;
        if (a.y > HI16(view_size) && b.y > HI16(view_size))
            return;
        if (a.x < 0 && b.x < 0)
            return;
        if (a.x > LO16(view_size) && b.x > LO16(view_size))
            return;
        slope = ((int32_t)(int16_t)(b.y - a.y) << 7) / (int16_t)(b.x - a.x);
        if ((int16_t)(a.x - b.x) == -1)
            b.x = a.x;
        icpt = a.y - (slope * a.x >> 7);
        if (a.y < 0 || b.y < 0) {
            if (a.y < 0)
                side = 0;
            else
                side = 1;
            if (slope == 0)
                return;
            v = -((icpt << 7) / slope);
            if (v > 0 && v < LO16(view_size)) {
                pt[side].x = (int16_t)v;
                pt[side].y = 0;
            }
        }
        if (a.y > HI16(view_size) || b.y > HI16(view_size)) {
            if (a.y > HI16(view_size))
                side = 0;
            else
                side = 1;
            if (slope == 0)
                return;
            v = ((HI16(view_size) - icpt) << 7) / slope;
            if (v > 0 && v < LO16(view_size)) {
                pt[side].x = (int16_t)v;
                pt[side].y = HI16(view_size);
            }
        }
        slope = ((int32_t)(int16_t)(b.x - a.x) << 7) / (int16_t)(b.y - a.y);
        if ((int16_t)(a.y - b.y) == -1)
            b.y = a.y;
        icpt = a.x - (slope * a.y >> 7);
        if (a.x < 0 || b.x < 0) {
            if (a.x < 0)
                side = 0;
            else
                side = 1;
            if (slope == 0)
                return;
            v = -((icpt << 7) / slope);
            if (v > 0 && v < HI16(view_size)) {
                pt[side].x = 0;
                pt[side].y = (int16_t)v;
            }
        }
        if (a.x > LO16(view_size) || b.x > LO16(view_size)) {
            if (a.x > LO16(view_size))
                side = 0;
            else
                side = 1;
            if (slope == 0)
                return;
            v = ((LO16(view_size) - icpt) << 7) / slope;
            if (v > 0 && v < HI16(view_size)) {
                pt[side].x = LO16(view_size);
                pt[side].y = (int16_t)v;
            }
        }
    }
    if (pt[0].x == -1 && pt[0].y == -1) {
        pt[0].x = a.x;
        pt[0].y = a.y;
    }
    if (pt[1].x == -1 && pt[1].y == -1) {
        pt[1].x = b.x;
        pt[1].y = b.y;
    }
    MoveTo(dc, pt[0].x, pt[0].y);
    LineTo(dc, pt[1].x, pt[1].y);
}

/* Launch a new object of type g_9328 from object (type, idx) in direction
 * c (g_1050) [inferred]. d is clamped to 24, so the d > 25 sound never
 * plays (as in the original). */
/* t and lim stay in registers (their two slots are the frame's top);
 * written as separate statements they give the original's order:
 * (g_9208 + 2) * 2 into ax before the g_9334 clamp in cx. */
/* 12:2db6 */
void fn_12_2db6(int16_t type, int16_t idx, int16_t c, int16_t d, int16_t kind)
{
    int16_t t, lim;
    int16_t n;
    int16_t j;
    int16_t found;

    d = min(d, 24);
    t = (detail_level + 2) * 2;
    lim = min((int16_t)(t * (min(g_9334, 10) + 10)) / 20, 10);
    if (lim <= object_live_counts[g_9328])
        return;
    n = -1;
    found = 0;
    do {
        n++;
        if (object_counts[g_9328] <= n) {
            object_counts[g_9328] = n + 1;
            GlobalUnlock(object_record_handles[g_9328]);
            object_record_handles[g_9328] = GlobalReAlloc(object_record_handles[g_9328],
                (int32_t)(object_counts[g_9328] < 1 ? 1 : object_counts[g_9328]) * (int32_t)sizeof *object_records[0], 0x42);
            object_records[g_9328] = (REC_70 *)GlobalLock(object_record_handles[g_9328]);
            object_records[g_9328][n].mass = 0x78;
            object_records[g_9328][n].hit_sound = 0x64;
            object_records[g_9328][n].radar_color = 0xff;
            object_records[g_9328][n].draw_radar = draw_radar_dot;
            object_records[g_9328][n].on_damage = fn_07_570a;
            object_records[g_9328][n].f_53 = 0;
            object_records[g_9328][n].f_54 = 0;
            object_records[g_9328][n].tether_type = -1;
            object_records[g_9328][n].src_y = object_records[g_9328][n].frame_gap;
            object_records[g_9328][n].dissolve_state = 0;
            g_5a4c[n].f_00 = -1;
            object_live_counts[g_9328] = n + 1;
        }
        if (g_5a4c[n].f_00 == -1) {
            g_5a4c[n].f_00 = 0;
            g_5a4c[n].f_10 = 0;
            object_records[g_9328][n].f_18 = 0;
            g_5a4c[n].f_12 = 0;
            object_records[g_9328][n].dissolve_state = 0;
            if (kind == 5)
                object_records[g_9328][n].mass = 0x78;
            else if (kind == 4)
                object_records[g_9328][n].mass = 0xc8;
            for (j = 0; j < 5; j++)
                g_5eac[n][j + 6] = g_5eac[n][j] = -100;
            object_records[g_9328][n].pos.x = object_records[type][idx].world_size / 2
                + (object_records[type][idx].world_size / 32 + 4) * heading_vectors[c].x
                + object_records[type][idx].pos.x - 32;
            object_records[g_9328][n].pos.y = (object_records[type][idx].world_size / 32 + 4) * heading_vectors[c].y
                + object_records[type][idx].world_size / 2 + object_records[type][idx].pos.y - 32;
            g_5a4c[n].f_04 = type;
            g_5a4c[n].f_06 = idx;
            g_5a4c[n].f_08 = type;
            g_5a4c[n].f_0a = idx;
            object_records[g_9328][n].vx = heading_vectors[c].x * 6;
            object_records[g_9328][n].vy = heading_vectors[c].y * 6;
            if (d > 25)
                play_sound_at(0x1b, g_9328, n, 1);
            else
                play_sound_at(0x19, g_9328, n, 1);
            g_5a4c[n].f_02 = d;
            break;
        }
    } while (found == 0);
    trim_live_count(g_9328);
}

/* Turn direction cur (0..15) one step toward the direction from a to b
 * on the wrapping map [inferred]. dir stays uninitialised when mode is
 * neither 2 nor 5 (as in the original). */
/* w is a dead temporary; it makes CL compute b.x - w as neg(w - b.x). */
/* 12:67e8 */
int16_t fn_12_67e8(POINT a, POINT b, int16_t mode, int16_t cur)
{
    int16_t dx;
    int16_t dy;
    int16_t dir = 0;
    int16_t w;

    dx = b.x - a.x;
    if (abs_int16(dx) > (int16_t)((LO16(map_size)) >> 1 << 3))
        dx = (0 > dx ? (LO16(map_size)) * 8 + b.x : b.x - (w = (LO16(map_size)) * 8)) - a.x;
    dy = b.y - a.y;
    if (abs_int16(dy) > (int16_t)(HI16(map_size) >> 1 << 3))
        dy = (0 > dy ? HI16(map_size) * 8 + b.y : b.y - (w = HI16(map_size) * 8)) - a.y;
    if (mode == 2)
        dir = vector_heading(dx, dy);
    else if (mode == 5)
        dir = vector_heading(-dx, -dy);
    if (dir < 0 || dir > 15)
        return cur;
    if (dir == cur)
        return dir;
    if (dir < cur) {
        if ((int16_t)(cur - dir) < 9) {
            cur--;
        } else {
            cur++;
            if (cur > 15)
                cur = 0;
        }
    } else {
        if ((int16_t)(dir - cur) < 9) {
            cur++;
        } else {
            cur--;
            if (cur < 0)
                cur = 15;
        }
    }
    return cur;
}

/* Dispatch on kind [inferred]. */
/* 12:6dea */
void fn_12_6dea(int16_t kind, int16_t type, int16_t idx, int16_t d)
{
    if (weapon_types[kind].f_12)
        fire_weapon(kind, type, idx);
    else if (kind == 5)
        fn_12_2db6(type, idx, object_records[type][idx].heading, d, 5);
    else if (kind == 4)
        fn_12_2db6(type, idx, object_records[type][idx].heading, d, 4);
    else if (kind == 1)
        fn_11_8a42(type, idx);
    else if (kind == 2)
        fn_11_947a(type, idx, 2);
    else if (kind == 15)
        fn_11_947a(type, idx, 15);
    else if (kind == 3)
        fn_11_9fdc(type, idx);
    else if (kind == 23)
        fn_11_9daa(type, idx);
    else if (kind == 13)
        fn_11_9078(type, idx);
}

/* Create an object's memory DC and bitmap and copy its image in
 * [inferred]. */
/* 12:2556 */
void create_object_mem_dc(int16_t type, int16_t idx)
{
    int16_t y;

    if (type == 1 || object_records[type][idx].mem_dc != 0)
        return;
    if (type == 7)
        object_records[7]->heading = 5;
    object_records[type][idx].mem_dc = CreateCompatibleDC(main_dc);
    object_records[type][idx].mem_bitmap = CreateCompatibleBitmap(main_dc,
        object_records[type][idx].size + object_records[type][idx].frame_gap * 2,
        object_records[type][idx].size + object_records[type][idx].frame_gap * 2);
    object_records[type][idx].old_bitmap = SelectObject(object_records[type][idx].mem_dc, object_records[type][idx].mem_bitmap);
    if (game_palette)
        object_records[type][idx].old_palette = SelectPalette(object_records[type][idx].mem_dc, game_palette, 0);
    if (type == ship_type && smarts[idx].f_010 > 1)
        y = object_records[type][idx].size + object_records[type][idx].frame_gap;
    else
        y = 0;
    BitBlt(object_records[type][idx].mem_dc, 0, 0,
           object_records[type][idx].size + object_records[type][idx].frame_gap * 2,
           object_records[type][idx].size + object_records[type][idx].frame_gap * 2,
           object_records[type][idx].sprite_dc,
           (object_records[type][idx].size + object_records[type][idx].frame_gap) * object_records[type][idx].heading,
           y, SRCCOPY);
}

/* 12:6ed8 */
int16_t fn_12_6ed8(int16_t i)
{
    int16_t k;
    int16_t o;
    int16_t dot;
    POINT d;
    POINT p;
    int16_t flag;

    if (g_3d50[i].rest != -1) {
        k = g_3d50[i].rest;
        o = g_4f2c[k].f_06;
        if (o >= 0 && o < 8 && object_records[0][o].f_18 == 0)
            flag = 1;
        else
            flag = 0;
        p = world_to_screen(g_4f2c[k].f_0a);
        d.x = p.x - object_records[8][i].screen_pos.x;
        d.y = p.y - object_records[8][i].screen_pos.y;
        if (g_4f2c[k].f_08 == 0 && flag == 0
            && rand() % 25 < (int16_t)(g_9334 / 3 + detail_level + 2))
            return 1;
        dot = heading_vectors[object_records[8][i].heading].x * d.x + heading_vectors[object_records[8][i].heading].y * d.y;
        if ((g_4f2c[k].f_08 == 1 || g_4f2c[k].f_08 == 0) && dot < 0 && flag)
            return 0;
        if (g_4f2c[k].f_08 != 2 && flag == 0)
            return 1;
        if (dot <= 0)
            return 1;
        return 0;
    }
    return 1;
}

/* 12:633e */
void fn_12_633e(void)
{
    int16_t i;

    g_94a0 = (int16_t)(detail_level + 1) / 2 + 2;
    if (g_1c32 == 0)
        fn_12_7006();
    g_1c32++;
    if (g_1c32 > 1)
        g_1c32 = 0;
    g_0d08 += g_0d06;
    if (g_0d08 > 4 || g_0d08 < 2)
        g_0d06 = -g_0d06;
    g_949e = 1;
    g_949a = g_949c = 0;
    for (i = 0; i < object_live_counts[8]; i++) {
        if (object_records[8][i].f_18 == 0) {
            object_records[8][i].f_1c = 0;
            if (g_3d50[i].f_1c == 1) {
                fn_12_390e(i);
            } else if (g_3d50[i].f_1c == 2) {
                fn_12_5636(i);
            } else if (g_3d50[i].f_1c == 3) {
                fn_12_1776(i / 2);
                i++;
            }
        }
    }
    if (g_949e) {
        for (i = 0; i < g_94a0; i++) {
            if (g_6938[i].f_0c != 0 && g_6938[i].f_0c < g_6938[i].f_0e)
                PatBlt(main_dc, g_6938[i].scr.x, g_6938[i].scr.y,
                       (int16_t)(2 << display_size) >> 1, (int16_t)(2 << display_size) >> 1, BLACKNESS);
        }
    }
    if (g_949a)
        g_6988 = now_ms + 1000;
    if (g_949c)
        g_666c = g_9320 == 6 ? frame_count + 3 : frame_count + 8;
}

/* 12:3778 */
void fn_12_3778(void)
{
    int16_t i;
    int16_t old;
    int16_t flag;

    for (i = 0; i < object_counts[10]; i++) {
        if (g_65cc[i].f_00 != -1) {
            flag = 0;
            if (g_65cc[i].f_00 == ship_type && (smarts[g_65cc[i].f_02].flag == 0
                                           || smarts[g_65cc[i].f_02].f_147 != 0))
                flag = 1;
            if (g_65cc[i].f_04 == ship_type && (smarts[g_65cc[i].f_06].flag == 0
                                           || smarts[g_65cc[i].f_06].f_147 != 0))
                flag = 1;
            if (object_records[g_65cc[i].f_00][g_65cc[i].f_02].f_18 == 0
                && object_records[g_65cc[i].f_04][g_65cc[i].f_06].f_18 == 0 && flag == 0)
                continue;
            object_records[10][i].f_18 = 1;
            object_records[g_65cc[i].f_00][g_65cc[i].f_02].tether_type = -1;
            object_records[g_65cc[i].f_04][g_65cc[i].f_06].f_36 = -1;
            g_65cc[i].f_00 = -1;
            g_65cc[i].f_04 = -1;
            g_65cc[i].f_08 = 0;
            old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
            draw_clipped_line(main_dc, g_65cc[i].f_1c, g_65cc[i].f_14);
            g_65cc[i].f_14 = g_65cc[i].f_10;
            g_65cc[i].f_1c = g_65cc[i].f_18;
            SelectObject(main_dc, old);
            trim_live_count(10);
        }
    }
}

/* Turn object (8, idx) one step toward object (14, idx2) [inferred]. */
/* 12:6902 */
int16_t fn_12_6902(int16_t idx, int16_t idx2)
{
    int16_t cur;
    int16_t dir;
    int16_t speed;

    cur = object_records[8][idx].heading;
    if (g_3d50[idx].f_2c > 400)
        return fn_12_67e8(object_records[8][idx].pos, object_records[14][idx2].pos, 2, cur);
    switch (g_3d50[idx].f_0a) {
    case 4:
    case 5:
        speed = 0x56;
        break;
    case 11:
        speed = 0x3a;
        break;
    case 10:
    case 16:
        speed = 0x2a;
        break;
    case 1:
        speed = 300;
        break;
    default:
        speed = 0x5a;
        break;
    }
    fn_08_348e(8, idx, 14, idx2, speed);
    dir = vector_heading(object_records[8][idx].vx, object_records[8][idx].vy);
    object_records[8][idx].vy = 0;
    object_records[8][idx].vx = object_records[8][idx].vy;
    if (dir < 0 || dir > 15)
        return cur;
    if (dir == cur)
        return dir;
    if (dir < cur) {
        if ((int16_t)(cur - dir) < 9) {
            cur--;
        } else {
            cur++;
            if (cur > 15)
                cur = 0;
        }
    } else {
        if ((int16_t)(dir - cur) < 9) {
            cur++;
        } else {
            cur--;
            if (cur < 0)
                cur = 15;
        }
    }
    return cur;
}

/* Erase the old marker bar and draw a new one at the scaled position
 * [inferred]. */
/* near-match 26%: 12:4d8e (only the register choice when saving es around
 * the far-pointer temp differs: the original keeps the segment in ax and
 * pushes it; everything after is shifted by one byte) */
void fn_12_4d8e(void)
{
    RECT r;

    if (g_9eb5 == 1 && g_1c2c == 0)
        return;
    if (g_9eb5 == -1)
        return;
    r.left = r.right = ((int16_t)(object_records[12][1].pos.x - object_records[14][main_ship].pos.x) >> 4 << display_size)
        + object_records[14][main_ship].screen_pos.x + (0x16 << display_size);
    r.top = ((int16_t)(g_9ea8[g_9322].y - object_records[14][main_ship].pos.y + 50) >> 4 << display_size)
        + object_records[14][main_ship].screen_pos.y;
    r.bottom = ((int16_t)(g_9ea8[g_9322].x - object_records[14][main_ship].pos.y + 50) >> 4 << display_size)
        + object_records[14][main_ship].screen_pos.y;
    if (min(g_1c18.right, g_1c18.left) < LO16(view_size) && max(g_1c18.right, g_1c18.left) > 0
        && min(g_1c18.bottom, g_1c18.top) < HI16(view_size) && max(g_1c18.bottom, g_1c18.top) > 0)
        PatBlt(main_dc, g_1c18.right, g_1c18.bottom, 2, g_1c18.top - g_1c18.bottom, BLACKNESS);
    if (g_9eb5 != 0) {
        g_1c2c = 0;
        return;
    }
    g_1c2c = 1;
    g_1c18.top = r.top;
    g_1c18.bottom = r.bottom;
    g_1c18.right = r.right;
    g_1c18.left = r.left;
    if (min(r.right, r.left) < LO16(view_size) && max(r.right, r.left) > 0
        && min(r.bottom, r.top) < HI16(view_size) && max(r.bottom, r.top) > 0) {
        PatBlt(main_dc, r.right, r.bottom, 2, r.top - r.bottom, WHITENESS);
        if ((int16_t)(object_records[14][main_ship].size + object_records[14][main_ship].screen_pos.x) > g_1c18.right
            && object_records[14][main_ship].screen_pos.x < (int16_t)(g_1c18.right + 2))
            hazards_ship_redraw_pending = 1;
    }
}

/* 12:515e */
void fn_12_515e(void)
{
    int16_t k;
    int16_t i;
    int16_t j;
    int16_t dy;
    int16_t dx;
    int16_t n;
    int16_t ok;

    for (i = 0; i <= last_smart; i++) {
        if (object_records[14][i].f_18 == 0
            && (int32_t)smarts[i].fuel * 100 / ship_classes[smarts[i].cls].fuel_max < 40) {
            for (k = n = 0; k < object_counts[4]; k++)
                if (object_records[4][k].f_18 == 0)
                    n++;
            if (n < 2) {
                n = -1;
                for (k = 0; k < object_counts[4]; k++) {
                    if (object_records[4][k].f_18 != 0 && object_records[4][k].f_51 == 0) {
                        n = k;
                        break;
                    }
                }
                if (n != -1) {
                    object_records[4][n].pos.x = rand() % (LO16(map_size)) * 8;
                    object_records[4][n].pos.y = rand() % HI16(map_size) * 8;
                    ok = 1;
                    for (j = 0; j <= last_smart; j++)
                        if (map_distance(&dy, &dx, object_records[4][n].pos, object_records[14][j].pos) < 60)
                            ok = 0;
                    if (ok) {
                        object_records[4][n].screen_pos.y = -1000;
                        object_records[4][n].screen_pos.x = object_records[4][n].screen_pos.y;
                        object_records[4][n].f_18 = 0;
                        object_records[4][n].f_54 = 1;
                        object_records[4][n].damage = 0;
                        object_records[4][n].f_51 = 0;
                        object_records[4][n].f_26 = object_records[4][n].f_51;
                        object_records[4][n].f_2f = object_records[4][n].f_26;
                        trim_live_count(4);
                        return;
                    }
                }
            }
        }
    }
}

/* 12:6b1e */
void fn_12_6b1e(void)
{
    int16_t i;
    int16_t r;

    for (i = 0; i < object_live_counts[11]; i++) {
        if (object_records[11][i].f_18 == 0) {
            object_records[11][i].f_1c = 0;
            if (g_8560[i].f_04 > 2)
                object_records[11][i].f_53 = 1;
            move_object((char)i | 0xb00, 1);
            slow_down((OBJREF){i, 11}, 0x28);
            object_records[11][i].src_x = (object_records[11][i].size + object_records[11][i].frame_gap) * (g_8560[i].f_00 - 1)
                + object_records[11][i].frame_gap;
            draw_object((char)i | 0xb00, 3, surface_dcs[object_records[11][i].f_4a], 0);
            g_8560[i].f_04++;
            if (object_records[11][i].on_screen != 0 && object_records[11][i].f_1c == 0) {
                g_943a = 11;
                g_943c = i;
                r = find_collision((char)i | 0xb00);
                if (r != -1) {
                    if (HIBYTE(r) == ship_type && smarts[LOBYTE(r)].shielded == 0
                        && smarts[LOBYTE(r)].cloaked == 0)
                        fn_13_16ac(LOBYTE(r), (char)g_943c | g_943a << 8);
                    else
                        damage_object(11, i, HIBYTE(r), LOBYTE(r),
                                   fn_08_546c(r, &object_records[11][i].vx, &object_records[11][i].vy,
                                              object_records[11][i].world_size + 2, 0x6e));
                }
            }
            if (g_8560[i].f_04 > g_8560[i].f_06 && in_demons_gate == 0) {
                object_records[11][i].on_destroy(11, i);
                trim_live_count(11);
            }
        } else if (object_records[11][i].f_51) {
            fn_12_129e(11, i);
        }
    }
}

/* 12:4f4e */
void fn_12_4f4e(void)
{
    int16_t i;
    int16_t flag;
    int16_t j;
    int16_t dy;
    int16_t k;
    int16_t ok;

    flag = 0;
    if (g_9ebf[g_9322] == 0)
        return;
    for (i = 0; i < g_9ebf[g_9322]; i++) {
        if (object_records[4][i].f_18 != 0) {
            if (g_698c < now_ms) {
                for (j = 0; j <= last_smart; j++) {
                    if (object_records[14][j].f_18 == 0
                        && (int32_t)smarts[j].fuel * 100 / ship_classes[smarts[j].cls].fuel_max < 40) {
                        object_records[4][i].pos.x = VIEWP(POINT (*)[0x28], g_9f40[0][0].a, 0)[g_9322][g_9eb9[g_9322] + g_9ebc[g_9322] + i].x
                            - object_records[4]->world_size / 2;
                        object_records[4][i].pos.y = VIEWP(POINT (*)[0x28], g_9f40[0][0].a, 0)[g_9322][g_9eb9[g_9322] + g_9ebc[g_9322] + i].y
                            - object_records[4]->world_size / 2;
                        ok = 1;
                        for (k = 0; k <= last_smart; k++)
                            if (map_distance(&dy, &flag, object_records[4][i].pos, object_records[14][k].pos) < 60)
                                ok = 0;
                        if (ok) {
                            object_live_counts[4] = g_9ebf[g_9322];
                            object_records[4][i].screen_pos.y = -1000;
                            object_records[4][i].screen_pos.x = object_records[4][i].screen_pos.y;
                            object_records[4][i].f_18 = 0;
                            object_records[4][i].f_54 = 1;
                            object_records[4][i].damage = 0;
                            object_records[4][i].f_51 = 0;
                            object_records[4][i].f_26 = object_records[4][i].f_51;
                            object_records[4][i].f_2f = object_records[4][i].f_26;
                            break;
                        }
                    }
                }
            }
            flag = 1;
        }
    }
    if (flag == 0)
        g_698c = now_ms + 10000;
}

/* Race gates [inferred]: blink and redraw the gate lines of the current
 * track (g_9eb9[g_9322] gates, ends g_1df8[8][i + 2] and its partner), then
 * bounce every live object of types 4..14 (not 5, 8, 12) off each gate line
 * (long arithmetic), count ships pushed against the same gate (8 times in a
 * row: self destruct) and advance a ship's next gate when it passes through.
 * near-match 87%: 12:3e98. Remaining difference: in the gate bounding-box test
 * the original reads l8c, l90 and l94 back from their stack slots, while this
 * source makes CL copy them into extra temporaries (frame 0xc6, not 0xc4).
 * Labels between the statements reset that but also lose the record-address
 * CSE. U1..U4, X1, X2 and pad1/pad2 are never used: they reproduce the frame
 * layout [layout-only]. */
void fn_12_3e98(int16_t unused)
{
    int16_t j;
    int16_t t;
    int16_t spd;
    int16_t i;
    HGDIOBJ old;
    POINT o;
    int32_t r;
    (void)unused;

    if (g_9320 != 6)
        return;
    o.x = (object_records[14][main_ship].vx >> 4 << display_size) + (3 << display_size);
    o.y = (3 << display_size) + (object_records[14][main_ship].vy >> 4 << display_size);
    fn_12_4f4e();
    old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
    for (i = 0; i < g_9eb9[g_9322]; i++)
        if (--g_1bb8[i] == 0)
            draw_clipped_line(main_dc, g_1934[i], g_19d4[i]);
    SelectObject(main_dc, old);
    if (g_9eb5 != 0)
        return;
    spd = (int16_t)((abs_int16(object_records[14][main_ship].vx) + abs_int16(object_records[14][main_ship].vy))
        << display_size) >> 4;
    if (g_8ff2)
        old = SelectObject(main_dc, GetStockObject(WHITE_PEN));
    else if (g_1bb4 > now_ms) {
        g_915a++;
        if (g_915a > 3)
            g_915a = 0;
        old = SelectObject(main_dc, g_3b44[g_915a]);
    } else
        old = SelectObject(main_dc, g_3b44[0]);
    for (i = 0; i < g_9eb9[g_9322]; i++) {
        if ((int16_t)(object_records[8][i + 2].f_51 - i) != 2 && g_1bb8[i] <= 0) {
            g_1934[i].x = ((int16_t)(object_records[8][i + 2].pos.x - object_records[14][main_ship].pos.x) >> 4 << display_size)
                + object_records[14][main_ship].screen_pos.x + o.x;
            g_1934[i].y = ((int16_t)(object_records[8][i + 2].pos.y - object_records[14][main_ship].pos.y) >> 4 << display_size)
                + object_records[14][main_ship].screen_pos.y + o.y;
            g_19d4[i].x = ((int16_t)(object_records[8][(int)object_records[8][i + 2].f_51].pos.x - object_records[14][main_ship].pos.x) >> 4
                           << display_size) + object_records[14][main_ship].screen_pos.x + o.x;
            g_19d4[i].y = ((int16_t)(object_records[8][(int)object_records[8][i + 2].f_51].pos.y - object_records[14][main_ship].pos.y) >> 4
                           << display_size) + object_records[14][main_ship].screen_pos.y + o.y;
            if (object_records[ship_type][main_ship].pos.x + (int32_t)((int16_t)(LO16(view_size) << view_shift) / 2) + 1500 > g_67f8[i].left
                && (int16_t)(object_records[14][main_ship].pos.x - (int16_t)(LO16(view_size) << view_shift) / 2 - 1500) < g_67f8[i].right
                && object_records[14][main_ship].pos.y + (int32_t)((int16_t)(HI16(view_size) << view_shift) / 2) + 1500 > g_67f8[i].top
                && (int16_t)(object_records[14][main_ship].pos.y - (int16_t)(HI16(view_size) << view_shift) / 2 - 1500) < g_67f8[i].bottom) {
                if ((int16_t)((4 - detail_level) * 5) < spd)
                    g_1bb8[i] = 1;
                else if ((int16_t)(10 - detail_level * 3) < spd)
                    g_1bb8[i] = 2;
                else if (spd > 0)
                    g_1bb8[i] = 3;
                else
                    g_1bb8[i] = 4;
                draw_clipped_line(main_dc, g_1934[i], g_19d4[i]);
            } else
                g_1bb8[i] = -1;
        }
    }
    for (i = 0; i < g_9eb9[g_9322]; i++) {
        if ((int16_t)(object_records[8][i + 2].f_51 - i) == 2)
            continue;
        for (t = 4; t <= 14; t++) {
            if (t != 8 && t != 5 && t != 12)
            for (j = 0; j < object_live_counts[t]; j++) {
                if (object_records[t][j].f_18 == 0 && object_records[t][j].f_54 == 0) {
                    POINT a;
                    POINT b;
                    POINT n;
                    int32_t dxl;
                    int32_t dyl;
                    int32_t rx;
                    int32_t ry;
                    int32_t sgn;
                    int32_t cross;
                    int32_t proj;
                    int32_t len;
                    int32_t k;
                    int32_t l8c;
                    int32_t l90;
                    int32_t l94;
                    int32_t l98;
                    int32_t l9c;
                    int32_t la0;
                    int32_t la4;
                r = object_records[t][j].world_size / 2;
                a = object_records[8][i + 2].pos;
                b = object_records[8][(int)object_records[8][i + 2].f_51].pos;
                a.x += 56;
                a.y += 56;
                b.x += 56;
                b.y += 56;
                if (t == 14 && smarts[j].f_148 != g_1c08[j])
                    g_1c10[j] = 0;
                l8c = object_records[t][j].pos.x;
                l90 = (r + 150) * 2;
                l94 = l8c + l90;
                if (l94 > min(b.x, a.x)
                    && (int16_t)(object_records[t][j].pos.x - 300) < max(b.x, a.x)
                    && (l98 = object_records[t][j].pos.y + l90) > min(b.y, a.y)
                    && (int16_t)(object_records[t][j].pos.y - 300) < max(b.y, a.y)) {
                    len = approx_hypot(dxl = (int16_t)(b.x - a.x), dyl = (int16_t)(b.y - a.y));
                    rx = (int16_t)(object_records[t][j].f_14 - a.x);
                    ry = (int16_t)(object_records[t][j].f_16 - a.y);
                    approx_hypot(rx, ry);
                    if (ry * dxl - dyl * rx < 0)
                        sgn = -1;
                    else
                        sgn = 1;
                    n.x = sgn * dyl * r / len;
                    n.y = -(sgn * dxl * r / len);
                    rx = object_records[t][j].pos.x + (int32_t)n.x - a.x + r;
                    ry = object_records[t][j].pos.y + (int32_t)n.y - a.y + r;
                    approx_hypot(rx, ry);
                    cross = ry * dxl - rx * dyl;
                    proj = (ry * dyl + rx * dxl) / len;
                    if (cross * sgn < 0 && g_9496 == 0 && proj > 0 && proj < len) {
                        k = (abs32(cross / len) << 3) / 7;
                        object_records[t][j].pos.x -= n.x * k / r;
                        object_records[t][j].pos.y -= n.y * k / r;
                        proj = ((int32_t)object_records[t][j].vx * n.x + (int32_t)object_records[t][j].vy * n.y) / r;
                        if (abs32(proj) <= 3) {
                            if ((int32_t)object_records[t][j].vx * n.x + (int32_t)object_records[t][j].vy * n.y > 0)
                                proj = 4;
                            else
                                proj = -4;
                        }
                        if (t == 14 && (j != main_ship || flow_interactive == 0)) {
                            if (smarts[j].f_148 == g_1c08[j]) {
                                g_1c10[j]++;
                                if (g_1c10[j] > 8)
                                    self_destruct_ship(14, j);
                            } else
                                g_1c10[j] = 0;
                            g_1c08[j] = smarts[j].f_148;
                        }
                        if (t != 14)
                            object_records[t][j].on_damage(t, j, 50);
                        object_records[t][j].vx -= n.x * proj * 7 / r / 4;
                        object_records[t][j].vy -= n.y * proj * 7 / r / 4;
                        if (object_records[t][j].vx == 0 && object_records[t][j].vy == 0)
                            object_records[t][j].vx = 2;
                        if (object_records[t][j].tether_type != -1 && g_65cc[(int)object_records[t][j].tether].f_04 != -1)
                            fn_11_947a(g_65cc[(int)object_records[t][j].tether].f_04, g_65cc[(int)object_records[t][j].tether].f_06, 2);
                        play_sound_at(7, t, j, 1);
                        if (t == 14) {
                            smarts[j].f_0e2 = 1;
                            object_records[14][j].f_26 = 1;
                            if (object_records[14][j].on_screen != 0)
                                g_1bb4 = smarts[j].f_084 = now_ms + 300;
                            if (j != main_ship || flow_interactive == 0) {
                                l90 = object_records[t][j].pos.x - (int16_t)(n.x * 200) / r - a.x + r - 50;
                                l8c = object_records[t][j].pos.y - (int16_t)(n.y * 200) / r - a.y + r - 50;
                                if (smarts[j].goal.a == 8 && (j != main_ship || flow_interactive == 0)) {
                                    l98 = (int16_t)(object_records[8][smarts[j].f_148 + g_9318 * 2].pos.x
                                        - object_records[t][j].pos.x + 50) + (int16_t)(n.x * 200) / r - r;
                                    l94 = (int16_t)(object_records[8][smarts[j].f_148 + g_9318 * 2].pos.y
                                        - object_records[t][j].pos.y + 50) + (int16_t)(n.y * 200) / r - r;
                                } else if (j != main_ship || flow_interactive == 0) {
                                    l98 = (int16_t)(object_records[smarts[j].goal.a][smarts[j].goal.b].pos.x
                                        - object_records[t][j].pos.x + 50) + (int16_t)(n.x * 200) / r - r;
                                    l94 = (int16_t)(object_records[smarts[j].goal.a][smarts[j].goal.b].pos.y
                                        - object_records[t][j].pos.y + 50) + (int16_t)(n.y * 200) / r - r;
                                }
                                approx_hypot(l98, l94);
                                if (dxl == 0)
                                    dxl = 1;
                                if (dyl == 0)
                                    dyl = 1;
                                la4 = l94 * 10 / dyl - l98 * 10 / dxl;
                                if (la4 == 0)
                                    la4 = 1;
                                l9c = (l90 * 1000 / dxl - l8c * 1000 / dyl) / la4;
                                if (abs32(dyl) < abs32(dxl))
                                    la0 = (l9c * l98 + l90 * 100) / dxl;
                                else
                                    la0 = (l9c * l94 + l8c * 100) / dyl;
                                if (l9c > 1 && l9c < 50 && la0 > 0 && la0 < 100) {
                                    if (smarts[j].goal.a == 8) {
                                        if (smarts[j].f_148 > 0)
                                            smarts[j].f_148--;
                                        else
                                            smarts[j].f_148 = g_9ea2 - 1;
                                    } else if (smarts[j].goal.a == 4) {
                                        g_8e34[j] = -1;
                                        smarts[j].goal.a = 8;
                                        smarts[j].goal.b = smarts[j].f_148 + g_9318 * 2;
                                    }
                                }
                            }
                        }
                    }
                }
                if ((int16_t)(g_9ea2 - i + g_9ea4) == 1) {
                    object_records[t][j].f_14 = object_records[t][j].pos.x + (int16_t)r;
                    object_records[t][j].f_16 = (int16_t)r + object_records[t][j].pos.y;
                    g_9496 = 0;
                }
                }
            }
        }
    }
    SelectObject(main_dc, old);
}

/* Pick the nearest suitable target within range for object (6, idx)
 * [inferred]. */
/* 12:0586 */
void fn_12_0586(int16_t idx, int16_t range)
{
    int16_t best;
    int16_t bt;
    int16_t bi;
    int16_t d;
    int16_t dy;
    int16_t dx;
    int16_t kind;
    int16_t t;
    int16_t i;

    kind = g_6670[idx + 4].f_04.x;
    best = 20000;
    bt = -1;
    if (in_demons_gate != 0 && kind == 0x16)
        return;
    if (weapon_types[kind].f_12 == 2) {
        if (object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].f_18 == 0)
            g_6670[idx + 4].f_1a = 1;
        return;
    }
    for (t = 0; t <= ship_type; t++) {
        if ((weapon_types[kind].f_1c != 1 || t != g_9328) && t != 2) {
            for (i = 0; i < object_live_counts[t]; i++) {
                if ((t != 6 || i != idx) && object_records[t][i].f_18 == 0
                    && object_records[t][i].mass > 0x1e
                    && (weapon_types[kind].f_12 == 3 || object_records[t][i].f_2f != 0)) {
                    d = map_distance(&dy, &dx, object_records[6][idx].pos, object_records[t][i].pos);
                    if (g_6670[idx + 4].r.left == t && g_6670[idx + 4].r.top == i)
                        d <<= 2;
                    if (g_6670[idx + 4].r.left == ship_type && t == ship_type
                        && ship_classes[smarts[g_6670[idx + 4].r.top].cls].team == ship_classes[smarts[i].cls].team
                        && in_demons_gate == 0)
                        d *= 7;
                    if (weapon_types[kind].f_12 == 4) {
                        d += -25 * object_records[t][i].f_2f;
                        if (t == g_9328)
                            d /= 2;
                    } else if (t == ship_type) {
                        d = (int16_t)(d * 2) / 3;
                    }
                    if (d < range && d < best) {
                        best = d;
                        bt = t;
                        bi = i;
                    }
                }
            }
        }
    }
    if (bt == -1)
        return;
    if (g_6670[idx + 4].r.left == bt && g_6670[idx + 4].r.top == bi && g_6670[idx + 4].r.right <= 0x3c)
        return;
    g_6670[idx + 4].f_1a = 1;
    g_6670[idx + 4].f_00.x = bt;
    g_6670[idx + 4].f_00.y = bi;
}

/* Turn the objects of each group round its centre [inferred]. */
/* 12:7006 */
void fn_12_7006(void)
{
    int16_t k;
    int16_t j;
    int32_t s0;
    int32_t c0;
    int32_t s1;
    int32_t c1;

    for (k = 0; k < g_9344; k++) {
        for (j = g_4f2c[k].first; j < g_4f2c[k].f_02; j++) {
            g_3d50[j].f_2e += g_4f2c[k].f_0e;
            if (g_3d50[j].f_2e < 0)
                g_3d50[j].f_2e = g_3d50[j].f_2e + 0xb40;
            if (g_3d50[j].f_2e > 0xb40)
                g_3d50[j].f_2e -= 0xb40;
            s0 = sin_deg(g_3d50[j].f_2e >> 3);
            c0 = cos_deg(g_3d50[j].f_2e >> 3);
            s1 = sin_deg((g_3d50[j].f_2e >> 3) + 1);
            c1 = cos_deg((g_3d50[j].f_2e >> 3) + 1);
            s0 += (s1 - s0) * (g_3d50[j].f_2e % 8) / 8;
            c0 += (c1 - c0) * (g_3d50[j].f_2e % 8) / 8;
            object_records[8][j].pos.x = (int16_t)(g_4f2c[k].radius * c0 / 128) + g_4f2c[k].f_0a.x;
            object_records[8][j].pos.y = (int16_t)(s0 * g_4f2c[k].radius / 128) + g_4f2c[k].f_0a.y;
            object_records[8][j].vx = (int16_t)(s0 * ((int32_t)g_4f2c[k].radius * g_4f2c[k].f_0e) / -82000L);
            object_records[8][j].vy = (int16_t)(c0 * g_4f2c[k].radius * g_4f2c[k].f_0e / 82000L);
            if (object_records[8][j].pos.y > (int16_t)(HI16(map_size) * 8))
                object_records[8][j].pos.y -= HI16(map_size) * 8;
            else if (object_records[8][j].pos.y < 0)
                object_records[8][j].pos.y += HI16(map_size) * 8;
            if (object_records[8][j].pos.x > (int16_t)((LO16(map_size)) * 8))
                object_records[8][j].pos.x -= (LO16(map_size)) * 8;
            else if (object_records[8][j].pos.x < 0)
                object_records[8][j].pos.x += (LO16(map_size)) * 8;
        }
    }
}

/* Fire for object (6, idx) when its weapon kind allows it [inferred]. */
/* 12:64aa */
void fn_12_64aa(int16_t idx, int16_t kind)
{
    int16_t i;
    int16_t dir;
    int16_t fire;

    if (g_6670[idx + 4].r.right & 3 || g_6670[idx + 4].r.right < 13)
        return;
    fire = 0;
    if (weapon_types[kind].f_1e == 2 || weapon_types[kind].f_1e == 1) {
        if (weapon_types[kind].f_1e == 1)
            fire = 1;
        else if (rand() % 3 == 0)
            fire = 1;
    } else if (weapon_types[kind].f_1e == 3 && object_records[6][idx].on_screen != 0) {
        for (i = 0; i <= last_smart; i++) {
            if (object_records[ship_type][i].f_18 == 0 && object_records[ship_type][i].on_screen != 0) {
                dir = vector_heading(object_records[ship_type][i].screen_pos.x - object_records[6][idx].screen_pos.x,
                                 object_records[ship_type][i].screen_pos.y - object_records[6][idx].screen_pos.y);
                if (object_records[6][idx].heading <= (int16_t)(dir + 1) && object_records[6][idx].heading >= (int16_t)(dir - 1)) {
                    fire = 1;
                    break;
                }
            }
        }
    } else if (weapon_types[kind].f_1e == 4) {
        if (object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].f_18 == 0
            && object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].on_screen != 0) {
            dir = vector_heading(object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].screen_pos.x - object_records[6][idx].screen_pos.x,
                             object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].screen_pos.y - object_records[6][idx].screen_pos.y);
            if (object_records[6][idx].heading <= (int16_t)(dir + 1) && object_records[6][idx].heading >= (int16_t)(dir - 1))
                fire = 1;
        }
    }
    if (fire) {
        switch (weapon_types[kind].f_1c) {
        case 1:
            fn_12_2db6(6, idx, object_records[6][idx].heading, 11, 5);
            break;
        case 2:
            fn_12_2db6(6, idx, object_records[6][idx].heading, 11, 4);
            break;
        case 4:
            spawn_gun_shot(6, idx);
            break;
        case 3:
            if (object_records[6][idx].f_50 > 0x19)
                fn_11_9fdc(6, idx);
            break;
        }
    }
}

/* Steer object (6, idx) toward its target and accelerate [inferred]. */
/* 12:07c0 */
void fn_12_07c0(int16_t idx)
{
    int16_t t;
    int16_t ti;
    int16_t kind;
    int16_t dir;
    POINT me;
    POINT tgt;
    POINT v;
    int16_t jitter;
    int16_t alt;
    int16_t d;
    int16_t q1;
    int16_t q2;

    kind = g_6670[idx + 4].f_04.x;
    jitter = 0;
    me.x = (object_records[6][idx].world_size >> 1) + object_records[6][idx].pos.x;
    me.y = (object_records[6][idx].world_size >> 1) + object_records[6][idx].pos.y;
    if (g_6670[idx + 4].f_14 == 2) {
        tgt.x = (object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].size >> 1)
            + object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].pos.x;
        tgt.y = (object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].size >> 1)
            + object_records[g_6670[idx + 4].f_00.x][g_6670[idx + 4].f_00.y].pos.y;
        alt = 0;
    } else {
        tgt.x = (object_records[g_6670[idx + 4].f_10][g_6670[idx + 4].f_12].size >> 1)
            + object_records[g_6670[idx + 4].f_10][g_6670[idx + 4].f_12].pos.x;
        tgt.y = (object_records[g_6670[idx + 4].f_10][g_6670[idx + 4].f_12].size >> 1)
            + object_records[g_6670[idx + 4].f_10][g_6670[idx + 4].f_12].pos.y;
        alt = 1;
    }
    t = g_6670[idx + 4].f_00.x;
    ti = g_6670[idx + 4].f_00.y;
    if (t == ship_type && alt == 0 && smarts[ti].cloaked && weapon_types[kind].f_46 == 0)
        jitter = 1;
    tgt.x += (rand() % 300 - 150) * jitter * 8;
    tgt.y += (rand() % 300 - 150) * jitter * 8;
    if (jitter)
        g_6670[idx + 4].f_1a = 0;
    if (weapon_types[kind].f_0e != 2) {
        dir = steer_toward_direction(me.y, me.x, tgt.y, tgt.x, 0, g_6670[idx + 4].f_14,
                                     -100, -100, -100, 0);
    } else {
        object_records[6][idx].heading = steer_toward_direction(me.y, me.x, tgt.y, tgt.x,
                                                    object_records[6][idx].heading, g_6670[idx + 4].f_14,
                                                    -1, -1, -1, 0);
        dir = object_records[6][idx].heading;
    }
    if (weapon_types[kind].f_28 && jitter == 0) {
        d = map_distance(&q1, &q2, me, tgt);
        if (d < weapon_types[kind].f_28) {
            object_records[6][idx].f_48 <<= 1;
            explode_object(6, idx);
            trim_live_count(6);
        }
    }
    v.x = heading_vectors[dir].x * weapon_types[kind].f_14;
    v.y = heading_vectors[dir].y * weapon_types[kind].f_14;
    if (alt) {
        v.x *= 2;
        v.y *= 2;
    }
    object_records[6][idx].vx += v.x;
    object_records[6][idx].vy += v.y;
    clamp_velocity((OBJREF){idx, 6}, weapon_types[kind].f_16);
}

/* Break object (type, idx) up into debris particles [inferred]. */
/* An unused block-scope local in the inner loop puts the later fn_08_29ea
 * return temps at bp-0x10, as in the game. */
/* 12:2b20 */
void fn_12_2b20(int16_t type, int16_t idx)
{
    int16_t k;
    int16_t j;
    int16_t n = 0;

    if (near_view(world_to_screen(object_records[type][idx].pos)))
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
               object_records[type][idx].size, object_records[type][idx].size, BLACKNESS);
    if (object_records[type][idx].f_48 == 1) {
        n = 1;
    } else {
        switch (detail_level) {
        case 0:
            n = (int16_t)(object_records[type][idx].f_48 * 30) / 100;
            break;
        case 1:
            n = (int16_t)(object_records[type][idx].f_48 * 60) / 100;
            break;
        case 2:
            n = object_records[type][idx].f_48;
            break;
        case 3:
            n = (int16_t)(object_records[type][idx].f_48 * 130) / 100;
            break;
        }
        n = n < 2 ? 2 : n;
    }
    for (k = 0; k < n; k++) {
        for (j = 0; j < 45; j++) {
            if (g_1e90[j].f_00 == -1) {
                if (k == 0)
                    g_1e90[j].f_0a = 4;
                else
                    g_1e90[j].f_0a = 1;
                g_1e90[j].f_00 = 1;
                if (j > g_9434)
                    g_9434 = j;
                g_1e90[j].f_10 = (int32_t)(rand() % 100) + (int16_t)(k * 20) + now_ms;
                g_1e90[j].f_02 = 10;
                g_1e90[j].f_06 = type;
                g_1e90[j].f_08 = idx;
                { 
                if (k == 0) {
                    g_5224[j] = object_records[type][idx].pos;
                    g_5170[j] = world_to_screen(g_5224[j]);
                } else {
                    g_5224[j].x = (-40 - rand() % (int16_t)((n + 40) * 2) - n) * 8
                        + object_records[type][idx].world_size / 2 + object_records[type][idx].pos.x;
                    g_5224[j].y = (-40 - rand() % (int16_t)((n + 40) * 2) - n) * 8
                        + object_records[type][idx].world_size / 2 + object_records[type][idx].pos.y;
                    g_5170[j] = world_to_screen(g_5224[j]);
                }
                }
                g_9430++;
                break;
            }
        }
    }
    play_sound_at(0x45, type, idx, 1);
}

/* Object (type, idx) is destroyed [inferred]. */
/* 12:2288 */
void fn_12_2288(int16_t type, int16_t idx)
{
    int16_t i;
    int16_t all;

    if (type == g_9328) {
        if (object_records[type][idx].dissolve_state == 0) {
            play_sound_at(0x27, type, idx, 1);
            g_5a4c[idx].f_00 = g_5a4c[idx].f_02 - 7;
            object_records[type][idx].dissolve_state = -1;
        }
    } else if (type == ship_type && smarts[idx].flag == 0) {
        explode_object(ship_type, idx);
    } else {
        if (type == 14 && smarts[idx].f_052 >= 2 && smarts[idx].f_052 <= 4
            && smarts[idx].f_058 == idx && smarts[idx].f_054 == 14) {
            if (idx == main_ship) {
                if (object_records[14][smarts[idx].f_056].f_18 == 0
                    && smarts[smarts[idx].f_056].pilot != -1)
                    g_93b6 = smarts[smarts[idx].f_056].pilot;
            } else if (smarts[idx].f_056 == main_ship && smarts[idx].pilot != -1) {
                g_93b6 = smarts[idx].pilot;
            }
        }
        if (object_records[type][idx].on_screen)
            create_object_mem_dc(type, idx);
        if (type == ship_type)
            smarts[idx].system_pct[4] = 1;
        if (object_records[type][idx].on_screen) {
            start_dissolve(1, type, idx);
        } else {
            object_records[type][idx].f_18 = 1;
            trim_live_count(type);
            play_sound_at(0x27, type, idx, 1);
        }
        if (type == ship_type && ship_classes[smarts[idx].cls].team == 7 && smarts[idx].f_054 == ship_type
            && object_records[ship_type][idx].f_36 == ship_type
            && object_records[ship_type][idx].f_38 == smarts[idx].f_056) {
            fn_12_2288(ship_type, object_records[ship_type][idx].f_38);
            if (object_records[ship_type][idx].f_38 == main_ship) {
                g_1e80 = now_ms + 1000;
                g_93a4 = 1;
            }
        }
        if (type == ship_type && idx == main_ship && object_records[ship_type][idx].tether_type == ship_type
            && ship_classes[smarts[object_records[ship_type][idx].tether_idx].cls].team == 7)
            g_93a4 = 1;
        if (type == ship_type && in_demons_gate && idx == 1)
            object_records[14][main_ship].f_54 = 0;
        if (type == 0)
            count_icon(idx, 0);
        if (g_9320 == 7 && type == ship_type) {
            all = 1;
            for (i = 0; i <= last_smart; i++)
                if (i != idx && i != main_ship && smarts[i].flag && object_records[14][i].f_18 == 0)
                    all = 0;
            if (all)
                g_6670[0].f_1a = -1;
        }
    }
}

/* 12:0ae4 */
void fn_12_0ae4(void)
{
    int16_t i;
    int16_t r;
    int16_t gap;
    int16_t size;

    gap = object_records[4]->size;
    size = object_records[4]->frame_gap;
    for (i = 0; i < object_live_counts[4]; i++)
        object_records[4][i].f_1c = 0;
    for (i = 0; i < object_live_counts[4]; i++) {
        if (object_records[4][i].f_18 == 0) {
            if (object_records[4][i].f_54) {
                object_records[4][i].vy = 0;
                object_records[4][i].vx = object_records[4][i].vy;
            }
            if (object_records[4][i].on_screen) {
                slow_down((OBJREF){i, 4}, 0x28);
                move_object((char)i | 0x400, 1);
                object_records[4][i].src_x = object_records[4][i].f_26 / 5 * (size + gap) + size;
                draw_object((char)i | 0x400, 1, surface_dcs[4], 0);
                if (meal == 0) {
                    object_records[4][i].f_26 += object_records[4][i].f_2f;
                    if (object_records[4][i].f_2f) {
                        if (object_records[4][i].f_26 < 5) {
                            object_records[4][i].f_26 = 5;
                            object_records[4][i].f_2f = object_records[4][i].f_50;
                        }
                        if (object_records[4][i].f_26 > 21) {
                            object_records[4][i].f_26 = 21;
                            object_records[4][i].f_2f = -object_records[4][i].f_50;
                        }
                        if (object_records[4][i].f_50 > rand() % 120 && object_records[4][i].f_50 > rand() % 20) {
                            explode_object(4, i);
                            trim_live_count(4);
                        }
                    }
                }
            } else if (g_9142 % 3 == 0) {
                slow_down((OBJREF){i, 4}, 0x28);
                move_object((char)i | 0x400, 3);
            }
            if (object_records[4][i].on_screen != 0 && object_records[4][i].f_1c == 0) {
                g_943a = 4;
                g_943c = i;
                r = find_collision((char)i | 0x400);
                if (r != -1) {
                    if (HIBYTE(r) == ship_type && smarts[LOBYTE(r)].shielded == 0
                        && smarts[LOBYTE(r)].cloaked == 0)
                        fn_13_16ac(LOBYTE(r), (char)g_943c | g_943a << 8);
                    else if ((HIBYTE(r) == 0 && g_57a8[LOBYTE(r)].f_02 != 0)
                             || HIBYTE(r) == g_9328)
                        damage_object(4, i, HIBYTE(r), LOBYTE(r), 0x7d);
                    else
                        damage_object(4, i, HIBYTE(r), LOBYTE(r),
                                   fn_08_546c(r, &object_records[4][i].vx, &object_records[4][i].vy,
                                              object_records[4][i].world_size + 2, object_records[4][i].mass));
                }
            }
        } else if (object_records[4][i].f_51) {
            fn_12_0e5c(i);
        }
    }
}

/* Attach link k to object (type, idx); 0 when it is already attached
 * there [inferred]. */
/* 12:3498 */
int16_t fn_12_3498(int16_t type, int16_t idx, int16_t k)
{
    int16_t j;
    int16_t old;

    if ((g_65cc[k].f_04 == type && g_65cc[k].f_06 == idx) || type == 10)
        return 0;
    old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
    draw_clipped_line(main_dc, g_65cc[k].f_1c, g_65cc[k].f_14);
    g_65cc[k].f_14 = g_65cc[k].f_10;
    g_65cc[k].f_1c = g_65cc[k].f_18;
    SelectObject(main_dc, old);
    object_records[10][k].f_18 = 1;
    PatBlt(main_dc, object_records[10][k].screen_pos.x, object_records[10][k].screen_pos.y,
           object_records[10][k].size, object_records[10][k].size, BLACKNESS);
    if (g_65cc[k].f_04 == 14 && type == 14
        && (smarts[g_65cc[k].f_06].goal.a != 14 || smarts[g_65cc[k].f_06].goal.b != idx))
        type = -1;
    if (type == 6)
        g_6670[idx + 4].r.right /= 4;
    if (type != -1 && (object_records[type][idx].f_54 == 0 || type == 4)) {
        play_sound_at(6, 10, k, 1);
        object_records[type][idx].f_54 = 0;
        if (object_records[type][idx].tether_type != -1) {
            j = object_records[type][idx].tether;
            object_records[10][j].f_18 = 1;
            object_records[type][idx].tether_type = -1;
            object_records[g_65cc[j].f_04][g_65cc[j].f_06].f_36 = -1;
            g_65cc[j].f_00 = -1;
            g_65cc[j].f_04 = -1;
            g_65cc[j].f_08 = 0;
            old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
            draw_clipped_line(main_dc, g_65cc[j].f_1c, g_65cc[j].f_14);
            g_65cc[j].f_14 = g_65cc[j].f_10;
            g_65cc[j].f_1c = g_65cc[j].f_18;
            SelectObject(main_dc, old);
        }
        object_records[type][idx].tether_type = g_65cc[k].f_04;
        object_records[type][idx].tether_idx = g_65cc[k].f_06;
        object_records[type][idx].tether = k;
        object_records[g_65cc[k].f_04][g_65cc[k].f_06].f_36 = type;
        object_records[g_65cc[k].f_04][g_65cc[k].f_06].f_38 = idx;
        g_65cc[k].f_00 = type;
        g_65cc[k].f_02 = idx;
    } else {
        object_records[g_65cc[k].f_04][g_65cc[k].f_06].f_36 = -1;
        g_65cc[k].f_00 = -1;
        g_65cc[k].f_04 = -1;
        trim_live_count(10);
    }
    g_65cc[k].f_08 = 0;
    return 1;
}

/* 12:532c */
void fn_12_532c(void)
{
    int16_t i;
    int16_t r;
    int16_t t;
    int16_t dy;
    int16_t dx;
    int16_t j;
    int16_t d;
    int16_t v;

    for (i = 0; i < object_live_counts[9]; i++) {
        if (object_records[9][i].f_18 == 0) {
            if (g_1c2e < now_ms && object_records[9][i].f_50 < 100)
                object_records[9][i].f_50++;
            if (object_records[9][i].on_screen != 0 || fn_13_59e8(9, i)) {
                object_records[9][i].heading = object_records[9][i].f_26 / 100;
                v = object_records[9][i].f_50 < 12 ? 12 : object_records[9][i].f_50;
                if (object_records[9][i].f_50 < 0)
                    v = -v;
                object_records[9][i].f_26 += v;
                if (object_records[9][i].f_26 > 899)
                    object_records[9][i].f_26 = 0;
                if (object_records[9][i].f_26 < 0)
                    object_records[9][i].f_26 = 899;
            }
            if (object_records[9][i].on_screen) {
                slow_down((OBJREF){i, 9}, 0x1e);
                move_object((char)i | 0x900, 1);
                object_records[9][i].src_x = (object_records[9][i].size + object_records[9][i].frame_gap) * object_records[9][i].heading
                    + object_records[9][i].frame_gap;
                object_records[9][i].src_y = object_records[9][i].frame_gap;
                draw_object((char)i | 0x900, 1, surface_dcs[22], 0);
                if (object_records[9][i].f_50 > 20) {
                    for (t = 0; t <= ship_type; t++) {
                        for (j = 0; j < object_live_counts[t]; j++) {
                            if (object_records[t][j].f_18 == 0 && t != 9 && object_records[t][j].mass != 0
                                && (t != 0 || object_records[0][j].f_53 != 2)) {
                                d = map_distance(&dy, &dx, object_records[9][i].pos, object_records[t][j].pos);
                                if (d < 200) {
                                    if (t == 6 || t == 0 || object_records[9][i].f_50 > rand() % 100)
                                        fn_11_a234(9, i, t, j);
                                    break;
                                }
                            }
                        }
                    }
                }
            } else if (g_9142 % 3 == 0) {
                slow_down((OBJREF){i, 9}, 0x1e);
                move_object((char)i | 0x900, 3);
            }
            if (object_records[9][i].on_screen != 0 && object_records[9][i].f_1c == 0) {
                g_943a = 9;
                g_943c = i;
                r = find_collision((char)i | 0x900);
                if (r != -1)
                    damage_object(9, i, HIBYTE(r), LOBYTE(r),
                               fn_08_546c(r, &object_records[9][i].vx, &object_records[9][i].vy,
                                          object_records[9][i].world_size + 2, object_records[9][i].mass));
            }
        }
    }
    if (object_live_counts[9] && g_1c2e < now_ms)
        g_1c2e = now_ms + 1000;
}

/* Find an object in area p; returns (type << 8) | idx or -1 [inferred]. */
/* 12:1f7a */
int16_t fn_12_1f7a(int16_t p)
{
    RECT r;
    RECT r2;
    int16_t i;
    DWORD t;

    if (g_9320 == 7 && g_6670[0].f_1a == 0
        && (int16_t)(object_records[8][1].pos.x - object_records[8][0].pos.x - object_records[8][0].world_size) < 100)
        return -1;
    for (i = 0; i < g_9146; i++) {
        if (object_records[(int)g_507c[i]][(int)g_50e0[i]].f_18 == 0) {
            SetRect(&r, object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.x, object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.y,
                    object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.x + object_records[(int)g_507c[i]][(int)g_50e0[i]].world_size,
                    object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.y + object_records[(int)g_507c[i]][(int)g_50e0[i]].world_size);
            if (IntersectRect(&r2, &g_6670[p].r, &r)) {
                t = 0;
                if (g_507c[i] == ship_type) {
                    if (g_50e0[i] == main_ship)
                        t = smarts[(int)g_50e0[i]].f_088 + 300;
                    else
                        t = smarts[(int)g_50e0[i]].f_088 + 3000;
                }
                if (g_507c[i] != 7 && object_records[(int)g_507c[i]][(int)g_50e0[i]].mass != 0xdac
                    && (g_507c[i] != ship_type || t < now_ms)) {
                    if (object_records[(int)g_507c[i]][(int)g_50e0[i]].dissolve_state != 1
                        || (g_507c[i] == ship_type && smarts[(int)g_50e0[i]].system_pct[4] == 2))
                        return g_50e0[i] | g_507c[i] << 8;
                }
            }
            if (g_507c[i] == ship_type && smarts[(int)g_50e0[i]].goal.a == 12
                && smarts[(int)g_50e0[i]].goal.b == g_6670[p].f_18 && smarts[(int)g_50e0[i]].f_038 == 2) {
                if (g_50e0[i] != main_ship || play_mode != 0) {
                    SetRect(&r, object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.x - 320,
                            object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.y - 320,
                            object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.x + 800,
                            object_records[(int)g_507c[i]][(int)g_50e0[i]].pos.y + 800);
                    if (PtInRect(&r, object_records[12][g_6670[p].f_18].pos)) {
                        object_records[(int)g_507c[i]][(int)g_50e0[i]].vx = 0;
                        object_records[(int)g_507c[i]][(int)g_50e0[i]].vy = 0;
                        if (g_6670[p].f_1a == 0 || (g_6670[p].f_1a < 0
                            && abs((int16_t)(g_6670[p].r.right - g_6670[p].r.left - 480)) <= 16)) {
                            smarts[(int)g_50e0[i]].f_006 = smarts[(int)g_50e0[i]].goal.a = 12;
                            smarts[(int)g_50e0[i]].f_008 = smarts[(int)g_50e0[i]].goal.b = g_6670[p].f_18 + 1;
                            smarts[(int)g_50e0[i]].f_03a = smarts[(int)g_50e0[i]].f_03c =
                                smarts[(int)g_50e0[i]].f_036 = smarts[(int)g_50e0[i]].f_038 = 2;
                            fn_13_2f30(i);
                        }
                    }
                }
            }
        }
    }
    return -1;
}

/* Update and draw the links of the type-10 objects [inferred]. */
/* 12:3148 */
void fn_12_3148(void)
{
    int16_t t;
    int16_t x;
    int16_t v;
    int16_t i;
    int16_t a;
    int16_t b;
    HPEN old;
    HPEN pen;
    POINT p;
    POINT q;

    for (i = 0; i < object_live_counts[10]; i++) {
        if (object_records[10][i].f_18 == 0) {
            object_records[10][i].f_1c = 0;
            object_records[10][i].heading = vector_heading(g_65cc[i].f_10.x - g_65cc[i].f_18.x,
                                           g_65cc[i].f_10.y - g_65cc[i].f_18.y);
            move_object((char)i | 0xa00, 1);
            object_records[10][i].src_x = (object_records[10][i].size + object_records[10][i].frame_gap) * object_records[10][i].heading
                + object_records[10][i].frame_gap;
            draw_object((char)i | 0xa00, 3, surface_dcs[3], 0);
            t = g_65cc[i].f_04;
            x = g_65cc[i].f_06;
            if ((int16_t)(HI16(view_size) * 8) / 2 < map_distance(&a, &b, object_records[10][i].pos, object_records[t][x].pos))
                g_65cc[i].f_08 += 50;
            if (object_records[10][i].on_screen == 0)
                p = world_to_screen(object_records[10][i].pos);
            else
                p = object_records[10][i].screen_pos;
            if (object_records[t][x].on_screen == 0)
                q = world_to_screen(object_records[t][x].pos);
            else
                q = object_records[t][x].screen_pos;
            g_65cc[i].f_10.x = object_records[10][i].size / 2 + p.x;
            g_65cc[i].f_10.y = object_records[10][i].size / 2 + p.y;
            g_65cc[i].f_18.x = object_records[t][x].size / 2 + q.x;
            g_65cc[i].f_18.y = object_records[t][x].size / 2 + q.y;
            old = SelectObject(main_dc, GetStockObject(BLACK_PEN));
            draw_clipped_line(main_dc, g_65cc[i].f_1c, g_65cc[i].f_14);
            SelectObject(main_dc, old);
            pen = CreatePen(PS_SOLID, 1, RGB(rand() % 128, 0, rand() % 128 + 128));
            old = SelectObject(main_dc, pen);
            draw_clipped_line(main_dc, g_65cc[i].f_18, g_65cc[i].f_10);
            SelectObject(main_dc, old);
            DeleteObject(pen);
            g_65cc[i].f_14 = g_65cc[i].f_10;
            g_65cc[i].f_1c = g_65cc[i].f_18;
            g_65cc[i].f_08++;
            if (object_records[10][i].on_screen != 0 && object_records[10][i].f_1c == 0) {
                g_943a = 10;
                g_943c = i;
                v = find_collision((char)i | 0xa00);
                if (v != -1)
                    fn_12_3498(HIBYTE(v), LOBYTE(v), i);
            }
            if (g_65cc[i].f_08 > 41)
                fn_12_3498(-1, -1, i);
            if (g_65cc[i].f_04 == ship_type && g_65cc[i].f_06 == main_ship && g_951a == 0)
                fn_07_1208();
        }
    }
}

/* Update and draw the type-8 object n [inferred]. */
/* 12:390e */
void fn_12_390e(int16_t n)
{
    int16_t dead2;
    int16_t k;
    int16_t v;
    int16_t m;
    int16_t old;
    POINT p;
    int16_t pct;
    int16_t r;
    (void)dead2;

    if (object_records[8][n].on_screen != 0 || g_3d50[n].f_30 == 4 || g_3d50[n].f_30 == 3) {
        if (g_3d50[n].f_30 == 3) {
            k = 30;
            old = m = 0;
        } else if (g_3d50[n].f_30 == 4) {
            k = 31;
            old = m = 0;
        } else if (object_records[8][n].f_2f > 2) {
            k = 2;
            if (object_records[8][n].f_2f > 4)
                old = SelectObject(main_dc, g_3b74[(int16_t)(object_records[8][n].f_2f - g_0d08) < 1 ? 1
                                                  : object_records[8][n].f_2f - g_0d08]);
            else
                old = SelectObject(main_dc, g_3b74[(int16_t)(object_records[8][n].f_2f + g_0d08 - 2) < 1 ? 1
                                                  : object_records[8][n].f_2f + g_0d08 - 2]);
            if (object_records[8][n].f_6a < now_ms) {
                object_records[8][n].f_2f--;
                object_records[8][n].f_6a = now_ms + 3000;
            }
            m = 1;
        } else {
            old = 0;
            if (object_records[8][n].f_2f < 0) {
                if (rand() % 7 == 2)
                    fn_07_5b68(8, n, 0);
                object_records[8][n].f_2f++;
            }
            k = 1;
            m = 0;
        }
        pct = min((int16_t)(object_records[8][n].damage * 100) / (object_records[8][n].max_damage / 2), 100);
        if (object_records[8][n].damage > object_records[8][n].max_damage)
            pct = 0;
        if (pct > 30 && rand() % 200 < pct && rand() % 25 < 2) {
            p = object_records[8][n].pos;
            r = rand() % 4;
            p.x += ((int16_t)(object_records[8][n].size / 2 * heading_vectors[r * 4].x) / 14 - 5) * 8 + object_records[8][n].world_size / 2;
            p.y += ((int16_t)(object_records[8][n].size / 2 * heading_vectors[r * 4].y) / 14 - 5) * 8 + object_records[8][n].world_size / 2;
            fn_07_5d6a(p.x, p.y, 1, heading_vectors[r * 4].x * 2, heading_vectors[r * 4].y * 2);
        }
        if (g_3d50[n].f_30 == 3) {
            object_records[8][n].src_x = (object_records[8][n].size + object_records[8][n].frame_gap)
                * abs((int16_t)((frame_count >> 3 & 1) * 3 - (frame_count >> 1 & 3)))
                + object_records[8][n].frame_gap;
        } else if (g_3d50[n].f_30 == 4) {
            object_records[8][n].src_x = (object_records[8][n].size + object_records[8][n].frame_gap) * object_records[8][n].heading
                + object_records[8][n].frame_gap;
            object_records[8][n].src_y = (object_records[8][n].size + object_records[8][n].frame_gap) * object_records[8][n].f_52
                + object_records[8][n].frame_gap;
        } else {
            object_records[8][n].src_x = object_records[8][n].size * 2 + object_records[8][n].frame_gap * 3;
            if (object_records[8][n].damage > object_records[8][n].max_damage)
                object_records[8][n].src_x += object_records[8][n].size + object_records[8][n].frame_gap;
        }
        if (object_records[8][n].on_screen != 0)
            draw_object((char)n | 0x800, 3, surface_dcs[k], m);
        if (old)
            SelectObject(main_dc, old);
        if (g_3d50[n].f_00 < now_ms && g_3d50[n].f_0a != 0
            && object_records[8][n].damage < object_records[8][n].max_damage) {
            object_records[8][n].heading = rand() % 4 * 4;
            if (fn_12_6ed8(n)) {
                g_3d50[n].f_00 = (int32_t)(rand() % g_3d50[n].f_0e) + g_3d50[n].f_10 + now_ms;
                /* dead stores: only their loads and address arithmetic remain */
                if (g_3d50[n].f_08 == 1)
                    dead2 = object_records[8][n].pos.x - 64;
                else
                    dead2 = object_records[8][n].pos.x + object_records[8][n].size;
                dead2 = object_records[8][n].pos.x;
                fn_12_2db6(8, n, object_records[8][n].heading, g_3d50[n].f_0c, g_3d50[n].f_0a);
            }
        }
    }
    if ((object_records[8][n].on_screen != 0 && object_records[8][n].f_1c == 0)
        || (g_3d50[n].f_30 == 3 && detail_level > 1)) {
        g_943a = 8;
        g_943c = n;
        v = find_collision((char)n | 0x800);
        if (v != -1) {
            if (HIBYTE(v) == g_9328) {
                if (object_records[HIBYTE(v)][LOBYTE(v)].mass == 0x78) {
                    object_records[8][n].f_2f = min(object_records[8][n].f_2f + 1, 9);
                    object_records[8][n].f_6a = now_ms + 3000;
                } else if (object_records[HIBYTE(v)][LOBYTE(v)].mass == 0xc8 && object_records[8][n].f_2f > 0) {
                    object_records[8][n].f_2f = -(object_records[8][n].f_2f * 5);
                }
            }
            damage_object(8, n, HIBYTE(v), LOBYTE(v),
                       fn_08_546c(v, &object_records[8][n].vx, &object_records[8][n].vy,
                                  object_records[8][n].world_size + 2, object_records[8][n].mass));
        }
    }
}

/* Update every type-6 object: behaviour per class record, timers, drag,
 * collisions and expiry [inferred]. */
/* 12:0000 */
void fn_12_0000(void)
{
    int16_t i;
    int16_t ref;
    int16_t k;
    int16_t r;

    for (i = 0; i < object_live_counts[6]; i++) {
        k = g_6670[i + 4].f_04.x;
        if ((weapon_types[k].lifetime > g_6670[i + 4].r.right || weapon_types[k].f_2c == 6) && k != -1
            && object_records[6][i].f_18 == 0) {
            switch (weapon_types[k].f_0e) {
            case 1:
                if (++g_6670[i + 4].f_16 > weapon_types[k].f_1a) {
                    g_6670[i + 4].f_16 = 0;
                    if (weapon_types[k].f_1a == -1)
                        object_records[6][i].heading += 2;
                    object_records[6][i].heading++;
                    if (object_records[6][i].heading > 15) {
                        object_records[6][i].heading -= 16;
                        if (weapon_types[k].fire_sound == 2)
                            play_sound_at(2, 6, i, 1);
                    }
                }
                break;
            case 2:
                break;
            case 4:
                if (g_6670[i + 4].r.right < 50)
                    object_records[6][i].heading = (int16_t)(g_6670[i + 4].r.right * weapon_types[k].f_2e) / 50;
                else
                    object_records[6][i].heading = weapon_types[k].f_2e - 1;
                break;
            case 5:
                object_records[6][i].heading = 0;
                break;
            }
            if (weapon_types[k].f_40 != 0 && !(g_6670[i + 4].r.right & 3))
                fn_04_5514(i);
            if (g_6670[i + 4].r.right % 13 == 0 && g_6670[i + 4].r.right > 8 && weapon_types[k].f_12 != 1
                && weapon_types[k].f_12 != 5
                && (weapon_types[k].f_44 != 0 || g_6670[i + 4].f_00.x == -1 || g_6670[i + 4].r.right == 13))
                fn_12_0586(i, g_6670[i + 4].r.right << 3);
            if (g_6670[i + 4].f_1a == 0 && weapon_types[k].lifetime / 2 == g_6670[i + 4].r.right)
                g_6670[i + 4].r.right = weapon_types[k].lifetime - 5;
            if (weapon_types[k].f_42 == 0 && object_records[6][i].on_screen == 0 && g_6670[i + 4].r.right > 20)
                g_6670[i + 4].r.right = weapon_types[k].lifetime;
            if (g_6670[i + 4].f_1a != 0 && (weapon_types[k].f_12 != 1 || g_6670[i + 4].r.right > g_6670[i + 4].r.bottom))
                fn_12_07c0(i);
            if (weapon_types[k].f_48 != 0) {
                object_records[6][i].vx -= object_records[6][i].vx >> weapon_types[k].f_48;
                object_records[6][i].vy -= object_records[6][i].vy >> weapon_types[k].f_48;
                if (object_records[6][i].vx > -10 && object_records[6][i].vx < 10)
                    object_records[6][i].vx = 0;
                if (object_records[6][i].vy > -10 && object_records[6][i].vy < 10)
                    object_records[6][i].vy = 0;
            }
            if (weapon_types[k].f_2c == 5 && (int16_t)(weapon_types[k].lifetime - 8) < g_6670[i + 4].r.right)
                fn_07_5b68(6, i, 1);
            if (weapon_types[k].f_1c != 0) {
                if (weapon_types[k].f_1c == 3) {
                    object_records[6][i].f_50 += 4;
                    if (object_records[6][i].f_50 > 75)
                        object_records[6][i].f_50 = 75;
                }
                fn_12_64aa(i, k);
            }
            move_object((char)i | 0x600, 1);
            object_records[6][i].src_x = (object_records[6][i].size + object_records[6][i].frame_gap) * object_records[6][i].heading
                + object_records[6][i].frame_gap;
            if (object_records[6][i].f_18 == 0) {
                if (weapon_types[k].f_06 == -1)
                    object_records[6][i].screen_pos = world_to_screen(object_records[6][i].pos);
                else
                    draw_object((char)i | 0x600, 3, surface_dcs[weapon_types[k].surface], 0);
            }
            if (object_records[6][i].on_screen != 0 && g_6670[i + 4].r.right > 3) {
                g_943a = 6;
                g_943c = i;
                ref = find_collision((char)i | 0x600);
                if (ref != -1) {
                    r = fn_08_546c(ref, &object_records[6][i].vx, &object_records[6][i].vy,
                                   object_records[6][i].world_size, object_records[6][i].mass);
                    if (object_records[6][i].f_53 != 0 && HIBYTE(ref) == ship_type
                        && smarts[LOBYTE(ref)].shielded == 0)
                        fn_13_16ac(LOBYTE(ref), (char)i | 0x600);
                    else if (weapon_types[k].f_2c == 6 && HIBYTE(ref) == ship_type
                             && weapon_types[(int)smarts[LOBYTE(ref)].weapon[smarts[LOBYTE(ref)].weapon_sel]].f_2c == 6) {
                        object_records[6][i].f_53 = 1;
                        fn_13_16ac(LOBYTE(ref), (char)i | 0x600);
                        smarts[LOBYTE(ref)].ammo[smarts[LOBYTE(ref)].weapon_sel]++;
                    } else
                        damage_object(6, i, HIBYTE(ref), LOBYTE(ref), r);
                }
            }
            if (object_records[6][i].f_18 == 0) {
                if (++g_6670[i + 4].r.right >= weapon_types[k].lifetime) {
                    if (weapon_types[k].f_2c == 1) {
                        explode_object(6, i);
                        trim_live_count(6);
                    } else if (weapon_types[k].f_2c == 4) {
                        fn_07_2e02(6, i);
                        trim_live_count(6);
                    } else if (weapon_types[k].f_2c == 5) {
                        fn_12_6a60(6, i);
                    } else if (weapon_types[k].f_2c == 6) {
                        g_6670[i + 4].f_00.x = g_6670[i + 4].r.left;
                        g_6670[i + 4].f_00.y = g_6670[i + 4].r.top;
                        g_6670[i + 4].f_1a = 1;
                        if (object_records[g_6670[i + 4].r.left][g_6670[i + 4].r.top].f_18 != 0) {
                            fn_07_2e02(6, i);
                            trim_live_count(6);
                        }
                    }
                    if (weapon_types[k].f_2c != 6)
                        object_records[6][i].f_18 = 1;
                }
            }
        } else if (object_records[6][i].f_51 != 0) {
            fn_12_129e(6, i);
        }
    }
}

/* Type-8 object n with behaviour 2 (a gun turret [inferred]): aims at its
 * target, fires, pushes nearby objects and particles away, draws itself. */
/* 12:5636 */
void fn_12_5636(int16_t n)
{
    int16_t ref2;
    int16_t dx;
    int16_t dy;
    int16_t mode;
    int16_t pct;
    int16_t gap;
    int16_t size;
    int16_t type;
    int16_t idx;
    int16_t ref;
    POINT p;
    HGDIOBJ old;
    int32_t sp;

    if (++g_0d16 > 4)
        g_0d16 = 0;
    gap = object_records[8][n].frame_gap;
    size = object_records[8][n].size;
    type = 8;
    idx = n;
    sp = 1;
    if ((DWORD)g_6988 < now_ms || (g_3d50[n].f_26 != -1
        && object_records[g_3d50[n].f_26][g_3d50[n].f_28].f_18 != 0)) {
        g_949a = 1;
        ref = fn_12_6706(8, n);
        g_3d50[n].f_26 = HIBYTE(ref);
        g_3d50[n].f_28 = LOBYTE(ref);
        if (ref != -1) {
            g_3d50[n].f_2c = map_distance(&dx, &dy, object_records[type][idx].pos,
                                       object_records[g_3d50[n].f_26][g_3d50[n].f_28].pos);
        } else {
            g_3d50[n].f_26 = -1;
            g_3d50[n].f_2c = 20000;
        }
        if (g_3d50[n].f_18) {
            if (rand() % 3 == 0)
                g_3d50[n].f_1a = rand() % 4 + 3;
        } else
            g_3d50[n].f_1a = 0;
    }
    if (object_records[8][n].f_54 == 0) {
        slow_down((OBJREF){n, 8}, 0x1e);
        move_object((char)n | 0x800, 1);
    }
    if (object_records[8][n].on_screen != 0 || g_9320 == 6) {
        pct = min((int16_t)(object_records[8][n].damage * 100) / (object_records[8][n].max_damage / 2), 100);
        if (pct > 60 && rand() % 200 < pct && rand() % 20 == 3 && object_records[8][n].on_screen)
            fn_07_5b68(8, n, 1);
        if (object_records[8][n].max_damage / 2 < object_records[8][n].damage || g_3d50[n].f_04 > now_ms
            || g_3d50[n].f_0a == -1 || g_3d50[n].f_0a == -3) {
            int32_t ax_;
            int32_t ay_;
            int32_t f;
            int16_t i;
            int16_t d;

            if (g_3d50[n].f_0a == -1 || g_3d50[n].f_0a == -3)
                sp = g_3d50[n].f_0a + 2L;
            else
                sp = 1;
            object_records[8][n].heading += (int16_t)sp;
            if (object_records[8][n].heading < 0)
                object_records[8][n].heading = 15;
            else if (object_records[8][n].heading > 15)
                object_records[8][n].heading = 0;
            if (g_3d50[n].f_0a == -1 || g_3d50[n].f_0a == -3) {
                for (i = 0; i < g_9146; i++) {
                    if (object_records[(int)g_507c[i]][(int)g_50e0[i]].f_54 == 0
                        && (d = map_distance(&dx, &dy, object_records[8][n].pos,
                                           object_records[(int)g_507c[i]][(int)g_50e0[i]].pos)) < 400) {
                        d = max(d, 70);
                        f = sp * 2500 / d / ((int16_t)(object_records[(int)g_507c[i]][(int)g_50e0[i]].mass + 100) / 100);
                        if (sp < 0)
                            f = f * 2 / 3;
                        ax_ = dx * f / d;
                        ay_ = dy * f / d;
                        object_records[(int)g_507c[i]][(int)g_50e0[i]].vx += (int16_t)ax_;
                        object_records[(int)g_507c[i]][(int)g_50e0[i]].vy += (int16_t)ay_;
                    }
                }
                for (i = 0; i < (int16_t)(g_0598 + g_0594); i++) {
                    if (gun_shots[i].z[1][5] > 0 && gun_shots[i].z[1][4] > gun_shots[i].z[1][5]) {
                        p.x = gun_shots[i].pos_x[0][0];
                        p.y = gun_shots[i].pos_y[0][0];
                        if ((d = map_distance(&dx, &dy, object_records[8][n].pos, p)) < 400) {
                            d = max(d, 40);
                            f = (int16_t)(max((int16_t)(g_9334 * 150), 3000) + 1500) * sp / d / 2;
                            ax_ = f * dx / d;
                            ay_ = f * dy / d;
                            gun_shots[i].z[1][2] += (int16_t)ax_;
                            gun_shots[i].z[1][3] += (int16_t)ay_;
                            gun_shots[i].f_82 = 1;
                        }
                    }
                }
                for (i = 0; i < g_94a0; i++) {
                    if (g_6938[i].f_0c > 0 && g_6938[i].f_0c < g_6938[i].f_0e) {
                        if ((d = map_distance(&dx, &dy, object_records[8][n].pos, g_6938[i].pos)) < 1000) {
                            d = max(d, 40);
                            f = ((int32_t)(int16_t)(1000 - d) * (int16_t)(1000 - d)
                                 / ((12 - (int32_t)min(g_9334, 10)) * 50000L) + 1) * sp;
                            ax_ = f * dx / d;
                            ay_ = f * dy / d;
                            g_6938[i].f_08 += (int16_t)ax_;
                            g_6938[i].f_0a += (int16_t)ay_;
                        }
                        if (g_949e) {
                            g_6938[i].f_0c++;
                            g_6938[i].pos.x += g_6938[i].f_08;
                            if (g_6938[i].pos.x > (int16_t)((LO16(map_size)) * 8))
                                g_6938[i].pos.x = 0;
                            else if (g_6938[i].pos.x < 0)
                                g_6938[i].pos.x = (LO16(map_size)) * 8;
                            g_6938[i].pos.y += g_6938[i].f_0a;
                            if (g_6938[i].pos.y > (int16_t)(HI16(map_size) * 8))
                                g_6938[i].pos.y = 0;
                            else if (g_6938[i].pos.y < 0)
                                g_6938[i].pos.y = HI16(map_size) * 8;
                            p = world_to_screen(g_6938[i].pos);
                            PatBlt(main_dc, g_6938[i].scr.x, g_6938[i].scr.y, SC(2), SC(2),
                                   BLACKNESS);
                            g_6938[i].scr = p;
                            if (p.x < 0 || p.x > LO16(view_size) || p.y < 0 || p.y > HI16(view_size))
                                g_6938[i].f_0c = 0;
                            else if (g_6938[i].f_0c < g_6938[i].f_0e) {
                                old = SelectObject(main_dc, (g_3b4c + 10)[g_6938[i].f_0c % 5]);
                                PatBlt(main_dc, g_6938[i].scr.x, g_6938[i].scr.y, SC(2), SC(2),
                                       PATCOPY);
                                SelectObject(main_dc, old);
                            }
                        }
                    } else {
                        g_6938[i].f_0c = 1;
                        p.x = rand() % LO16(view_size);
                        p.y = rand() % HI16(view_size);
                        g_6938[i].f_0e = rand() % 30 + 90;
                        if (rand() % 10 == 2)
                            g_6938[i].f_0e += rand() % 100 + 20;
                        g_6938[i].pos = screen_to_world(p);
                        g_6938[i].f_08 = rand() % 12 - 6;
                        g_6938[i].f_0a = rand() % 12 - 6;
                    }
                }
                g_949e = 0;
            }
        } else {
            int16_t lim;
            POINT dp;
            POINT v;

            if (g_3d50[n].f_26 > -1 && (uint32_t)g_666c < frame_count) {
                g_949c = 1;
                if (g_3d50[n].f_2c > 250 && object_records[8][n].f_54 == 0)
                    mode = 5;
                else
                    mode = 2;
                if (g_9320 == 6 && g_9eb5 == 0)
                    object_records[8][n].heading = fn_12_6902(n, g_3d50[n].f_28);
                else
                    object_records[8][n].heading = fn_12_67e8(object_records[8][n].pos,
                                                  object_records[g_3d50[n].f_26][g_3d50[n].f_28].pos,
                                                  mode, object_records[8][n].heading);
                if (g_9320 == 6) {
                    if (g_9eb5)
                        lim = 0;
                    else {
                        int32_t dist;
                        int32_t t;

                        dp.x = object_records[8][n].pos.x - object_records[14][g_3d50[n].f_28].pos.x;
                        dp.y = object_records[8][n].pos.y - object_records[14][g_3d50[n].f_28].pos.y;
                        v.x = object_records[14][g_3d50[n].f_28].vx;
                        v.y = object_records[14][g_3d50[n].f_28].vy;
                        dist = approx_hypot(dp.x, dp.y);
                        t = ((int32_t)v.x * dp.x + (int32_t)v.y * dp.y) / dist;
                        lim = t * 3 / 2 + 300;
                    }
                } else
                    lim = 200;
                if (g_3d50[n].f_2c < lim || mode == 5) {
                    if (g_3d50[n].f_18 == 0 && (rand() & 1) && g_3d50[n].f_0a == 1)
                        spawn_gun_shot(8, n);
                    else if (((rand() & 3) == 0
                              || (g_3d50[n].f_18 && g_3d50[n].f_1a && rand() % 3 < 2))
                             && g_3d50[n].f_0a != 1) {
                        if (mode == 5) {
                            fn_12_6dea(g_3d50[n].f_0a, 8, n, 16);
                            object_records[8][n].vx -= (int16_t)(heading_vectors[object_records[8][n].heading].x << 8)
                                / object_records[8][n].mass;
                            object_records[8][n].vy -= (int16_t)(heading_vectors[object_records[8][n].heading].y << 8)
                                / object_records[8][n].mass;
                        } else if (fn_12_6ed8(n)) {
                            fn_12_6dea(g_3d50[n].f_0a, 8, n, lim / 16);
                            object_records[8][n].vx -= (int16_t)(heading_vectors[object_records[8][n].heading].x << 7)
                                / object_records[8][n].mass;
                            object_records[8][n].vy -= (int16_t)(heading_vectors[object_records[8][n].heading].y << 7)
                                / object_records[8][n].mass;
                        }
                    }
                }
                if (g_0d16 == 0)
                    g_3d50[n].f_2c = map_distance(&dx, &dy, object_records[8][n].pos,
                                               object_records[g_3d50[n].f_26][g_3d50[n].f_28].pos);
            } else if (g_3d50[n].f_26 > -1 && g_3d50[n].f_2c < 200 && g_3d50[n].f_1a
                       && rand() % 3 < 2 && fn_12_6ed8(n)) {
                spawn_gun_shot(8, n);
                g_3d50[n].f_1a--;
            }
        }
        object_records[8][n].src_x = object_records[8][n].heading * (size + gap) + gap;
        draw_object((char)n | 0x800, 3, surface_dcs[g_3d50[n].f_1e], 0);
    }
    if ((object_records[8][n].on_screen && object_records[8][n].f_1c == 0) || g_9320 == 6) {
        g_943a = 8;
        g_943c = n;
        ref2 = find_collision((char)n | 0x800);
        if (ref2 != -1)
            damage_object(8, n, HIBYTE(ref2), LOBYTE(ref2),
                       fn_08_546c(ref2, &object_records[8][n].vx, &object_records[8][n].vy,
                                  object_records[8][n].world_size + 2, object_records[8][n].mass));
    }
}
