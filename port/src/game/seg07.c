/* INSPACE.EXE segment 7 (selector 1030). */
#include "game.h"

void seethrough_begin(int ref, int age);

void seethrough_end(void);

/* Adds cracks to a window pane and redraws it [inferred]. */
/* 7:233c */
int16_t fn_07_233c(int16_t unused, int16_t n, int16_t amount)
{
    int16_t size;
    int16_t gap;
    int16_t q;
    HDC memdc;
    HGDIOBJ old;
    HBITMAP bmp;
    (void)unused;

    if (g_57a8[n].f_00 == 0 && object_records[0][n].f_2f != -100 && object_records[0][n].f_2f != -2) {
        object_records[0][n].damage = min((int16_t)(amount * 3 + object_records[0][n].damage), 211);
        dir_records[cur_dir_record].f_1d2[n] = object_records[0][n].damage;
        gap = object_records[0][n].frame_gap;
        size = object_records[0][n].size;
        if (object_records[0][n].damage > 0 && object_records[0][n].f_2f >= 0) {
            memdc = CreateCompatibleDC(main_dc);
            bmp = load_dll_bitmap("CRACKS");
            if (amount)
                bmp = rescale_surface(-1, -1, bmp, -1);
            else {
                gap = 6;
                size = 32;
            }
            old = SelectObject(memdc, bmp);
            q = object_records[0][n].damage / 70;
            BitBlt(g_3a02, (gap + size) * n + gap, gap, size, size,
                   memdc, (q + 3) * size, 0, MERGEPAINT);
            BitBlt(g_3a02, (gap + size) * n + gap, gap, size, size,
                   memdc, q * size, 0, SRCAND);
            SelectObject(memdc, old);
            DeleteDC(memdc);
            DeleteObject(bmp);
            if (amount && g_57a8[n].f_02 == 0)
                play_sound_at(0x12, 0, n, 1);
        }
        if (amount && (object_records[0][n].damage > 208 || object_records[0][n].f_2f < 0)) {
            fn_07_26c4(0, n);
            return 1;
        }
    }
    fn_07_65aa(0, n);
    return 0;
}

/* 7:2512 */
void fn_07_2512(int16_t n, int16_t m)
{
    int16_t size;
    int16_t gap;
    HDC memdc;
    HGDIOBJ old;
    HBITMAP bmp;
    HBITMAP bmp2;

    if (g_57a8[n].f_00 == 0) {
        gap = object_records[0][n].frame_gap;
        size = object_records[0][n].size;
        memdc = CreateCompatibleDC(main_dc);
        old = SelectObject(memdc, bmp2 = make_dll_mask(bmp = rescale_surface(-1, -1,
                                    load_dll_image(0x168, 0, -1), -1)));
        BitBlt(g_3a02, (gap + size) * n + gap, gap, size, size,
               memdc, size * m, 0, SRCAND);
        SelectObject(memdc, bmp);
        BitBlt(g_3a02, (gap + size) * n + gap, gap, size, size,
               memdc, size * m, 0, SRCPAINT);
        SelectObject(memdc, old);
        DeleteDC(memdc);
        DeleteObject(bmp);
        DeleteObject(bmp2);
        (dir_records[cur_dir_record].f_1c0 + 8)[n] = m + 1;
        if (m == 0)
            object_records[0][n].f_53 = 2;
    }
    fn_07_65aa(0, n);
}

/* 7:2652 */
int16_t add_damage(int16_t type, int16_t idx, int16_t amount)
{
    if (type == 15)
        return 0;
    if (object_records[type][idx].damage > object_records[type][idx].max_damage && type != 9)
        return 0;
    object_records[type][idx].damage += amount;
    if (object_records[type][idx].damage > object_records[type][idx].max_damage) {
        object_records[type][idx].on_destroy(type, idx);
        return 1;
    }
    return 0;
}

/* 7:26c4 */
void fn_07_26c4(int16_t unused, int16_t n)
{
    (void)unused;
    object_records[0][n].damage = -1;
    dir_records[cur_dir_record].f_1d2[n] = object_records[0][n].damage;
    play_sound_at(0x1f, 0, n, 1);
    fn_07_2768(n);
    object_records[0][n].f_18 = 1;
    fn_07_65aa(0, n);
    PatBlt(main_dc, object_records[0][n].screen_pos.x, object_records[0][n].screen_pos.y,
           (int16_t)(32 << display_size) >> 1, (int16_t)(32 << display_size) >> 1, BLACKNESS);
    count_icon(n, 0);
}

/* Starts an explosion/flash on an object [inferred]. */
/* 7:2e02 */
void fn_07_2e02(int16_t type, int16_t idx)
{
    int16_t i;
    int16_t j;

    if (object_records[type][idx].f_18 == 0) {
        object_records[type][idx].f_18 = 1;
        PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y,
               object_records[type][idx].size, object_records[type][idx].size, BLACKNESS);
        for (i = 0; i < 4; i++) {
            if (g_1e90[i].f_00 == -1 || g_1e90[i].f_0a <= 5) {
                if (g_5e98[i]) {
                    SelectObject(g_5e98[i], g_5ea0[i]);
                    DeleteDC(g_5e98[i]);
                    g_5e98[i] = 0;
                }
                if (type == 1) {
                    g_5e98[i] = CreateCompatibleDC(main_dc);
                    g_5ea0[i] = SelectObject(g_5e98[i], g_4e94[idx]);
                    play_sound_at(0x1a, type, idx, 1);
                } else if (type == 8) {
                    g_5e98[i] = surface_dcs[g_3d50[idx].f_1e];
                    play_sound_at(0x1a, type, idx, 1);
                } else if (type == 6) {
                    g_5e98[i] = surface_dcs[weapon_types[g_6670[idx + 4].f_04.x].surface];
                    if (weapon_types[g_6670[idx + 4].f_04.x].f_2c == 6)
                        play_sound_at(0x1a, type, idx, 1);
                    else
                        play_sound_at(0x1f, type, idx, 1);
                } else if (type == 4) {
                    g_5e98[i] = surface_dcs[4];
                    play_sound_at(0x1f, type, idx, 1);
                }
                if (g_1e90[i].f_00 > -1)
                    for (j = 4; j < 45; j++)
                        if (g_1e90[j].f_00 == -1) {
                            g_1e90[j].f_00 = g_1e90[i].f_00;
                            g_1e90[j].f_02 = g_1e90[i].f_02;
                            g_1e90[j].f_06 = g_1e90[i].f_06;
                            g_1e90[j].f_08 = g_1e90[i].f_08;
                            g_1e90[j].f_10 = g_1e90[i].f_10;
                            g_1e90[j].f_0a = g_1e90[i].f_0a;
                            g_5170[j] = g_5170[i];
                            VIEWP(int32_t_u *, g_5224[0], 0)[j] = VIEWP(int32_t_u *, g_5224[0], 0)[i];
                            g_1e90[j].f_0c = g_1e90[i].f_0c;
                            g_1e90[j].f_0e = g_1e90[i].f_0e;
                            break;
                        }
                g_1e90[i].f_00 = 1;
                g_1e90[i].f_02 = 20;
                g_9430++;
                g_1e90[i].f_0a = 6;
                g_1e90[i].f_0c = object_records[type][idx].size / 5;
                if (i > detail_level)
                    g_1e90[i].f_04 = 2;
                else
                    g_1e90[i].f_04 = 1;
                g_1e90[i].f_06 = type;
                g_1e90[i].f_08 = idx;
                g_5170[i] = object_records[type][idx].screen_pos;
                VIEWP(int32_t_u *, g_5224[0], 0)[i] = VIEW(int32_t_u, object_records[type][idx].pos, 0);
                break;
            }
        }
    }
    if (type == 1)
        fn_07_65aa(0, g_6038[idx]);
}

/* 7:3294 */
void fn_07_3294(int16_t n)
{
    slow_down((OBJREF){n, 0}, 0x1e);
    if (!object_records[0][n].f_54)
        move_object((char)n, 3);
}

/* 7:309c */
void fn_07_309c(void)
{
    int16_t i;
    int16_t r;
    int16_t size;
    int16_t gap;
    int16_t flag;
    HDC dc;

    if (in_demons_gate)
        return;
    size = object_records[0]->size;
    gap = object_records[0]->frame_gap;
    for (i = 0; i < g_91fa; i++) {
        if (object_records[0][i].f_18 != 0)
            continue;
        flag = 0;
        if (g_57a8[i].f_00 != 0) {
            fn_07_4d86(i);
            if (g_57a8[i].f_00 < 7) {
                g_57a8[i].f_00 = 0;
                flag = 1;
            }
        }
        if (object_records[0][i].on_screen != 0) {
            if (g_57a8[i].f_02 == 0) {
                object_records[0][i].src_x = (gap + size) * i + gap;
                dc = g_3a02;
            } else {
                dc = g_3a04[i];
                object_records[0][i].src_x = (g_57a8[i].f_02 / 2 - 1) * (gap + size) + gap;
            }
            slow_down((OBJREF){i, 0}, 0x28);
            if (!object_records[0][i].f_54)
                move_object((char)i, 1);
            draw_object((char)i, 1, dc, 0);
            if (object_records[0][i].on_screen != 0 && object_records[0][i].f_1c == 0) {
                g_943a = 0;
                g_943c = i;
                r = find_collision((char)i);
                if (r != -1)
                    fn_07_4a38(HIBYTE(r), LOBYTE(r), i);
            }
        } else if (g_9142 % 3 == 0)
            fn_07_3294(i);
        if (g_9142 % 30 == 0 && object_records[0][i].f_2f < 0) {
            object_records[0][i].f_2f++;
            if (object_records[0][i].f_2f == 0)
                object_records[0][i].f_53 = 1;
            if (object_records[0][i].f_2f == -2)
                fn_07_5660(i);
        }
        if (g_57a8[i].f_02 != 0) {
            if (g_57a8[i].f_02 > 10)
                g_57a8[i].f_02 = 1;
            g_57a8[i].f_02++;
        }
        if (flag)
            fn_07_4ffe(i);
    }
}

/* 7:32d0 */
void fn_07_32d0(void)
{
    int16_t i;
    int16_t r;
    int16_t size;
    HGDIOBJ old;

    size = (int16_t)(6 << display_size) >> 1;
    for (i = 0; i < object_live_counts[1]; i++) {
        if (object_records[1][i].f_18 == 0) {
            if (object_records[1][i].on_screen != 0 && g_4e94[i] != 0) {
                old = SelectObject(g_9288, g_4e94[i]);
                object_records[1][i].src_x = size;
                slow_down((OBJREF){i, 1}, 0x28);
                move_object((char)i | 0x100, 1);
                draw_object((char)i | 0x100, 3, g_9288, 0);
                SelectObject(g_9288, old);
                if (object_records[1][i].f_1c == 0) {
                    g_943a = 1;
                    g_943c = i;
                    r = find_collision((char)i | 0x100);
                    if (r != -1)
                        damage_object(1, i, HIBYTE(r), LOBYTE(r),
                                   fn_08_546c(r, &object_records[1][i].vx, &object_records[1][i].vy,
                                              object_records[1][i].world_size + 2, object_records[1][i].mass));
                }
            } else if (g_9142 % 3 == 0)
                fn_07_3400(i);
        }
    }
}

/* 7:3400 */
void fn_07_3400(int16_t n)
{
    slow_down((OBJREF){n, 1}, 0x28);
    move_object((char)n | 0x100, 3);
}

/* Breaks an object into 5x5 flying pieces with one of 8 motion
 * patterns [inferred]. */
/* 7:342e */
void fn_07_342e(int16_t n, int16_t type, int16_t idx)
{
    int16_t i;
    int16_t j;
    int16_t u;

    u = object_records[type][idx].size / 5;
    for (i = 0; i < 5; i++)
        for (j = 0; j < 5; j++) {
            g_2414[n][i][j].s.x = u * j * 8 + object_records[type][idx].pos.x;
            g_2414[n][i][j].s.y = u * i * 8 + object_records[type][idx].pos.y;
            g_2414[n][i][j].f_0c = object_records[type][idx].vx / 10 + (j - 2) * 8;
            g_2414[n][i][j].f_0e = object_records[type][idx].vy / 10 + (2 - i) * 7;
            g_2414[n][i][j].f_10 = (i + 5) * 2 - j * 7;
            g_2414[n][i][j].f_12 = (-1 - j) * 4 + i * 6;
            switch (rand() % 8) {
            case 0:
                g_2414[n][i][j].f_10 = (i + 5) * 2 - j * 7;
                g_2414[n][i][j].f_12 = (-1 - j) * 4 + i * 6;
                break;
            case 1:
                g_2414[n][i][j].f_10 = (2 - j) * 7 + (2 - i) * (i - 2) * 2;
                g_2414[n][i][j].f_12 = (2 - j) * (j - 2) * 4 + (i - 2) * 6;
                break;
            case 2:
                g_2414[n][i][j].f_10 = (2 - j) * 7 + (2 - i) * (i - 2) * 2;
                g_2414[n][i][j].f_12 = (j - 2) * (j - 2) * 4 + (2 - i) * 6;
                break;
            case 3:
                g_2414[n][i][j].f_10 = -(2 - i) * 2 + (2 - j) * (5 - i) * 7;
                g_2414[n][i][j].f_12 = -(2 - i) * (j - 5) * 6 + (j - 2) * 4;
                break;
            case 4:
                g_2414[n][i][j].f_10 = (2 - j) * (i - 2);
                g_2414[n][i][j].f_12 = (j - 2) * (i - 2) * 7 + (2 - j) * (2 - i) * 2;
                break;
            case 5:
                g_2414[n][i][j].f_10 = ((2 - i) * (2 - i) * (i - 2) + j - 2) * 6;
                g_2414[n][i][j].f_12 = (2 - j) * (j - 2) * 2 + (i - 2) * 5;
                break;
            case 6:
                g_2414[n][i][j].f_10 = ((i - 2) * (i - 2) * (2 - i)
                                       + (j - 2) * (j - 2) * (j - 2)) * 6;
                g_2414[n][i][j].f_12 = (2 - j) * (j - 2) * 2 + (i - 2) * (i - 2) * i * 7;
                break;
            case 7:
                g_2414[n][i][j].f_10 = j * 7 - i * 3 - 8;
                g_2414[n][i][j].f_12 = (i - 2) * (i - 2) * (i - 2) * 6;
                break;
            }
        }
}

/* Moves the four sparks of each burst along curved paths [inferred]. */
/* 7:375a */
void fn_07_375a(void)
{
    int16_t i;
    int16_t j;
    int16_t t;
    int16_t k;                      /* kept in a register, never stored */
    int16_t n;
    int16_t m;

    if (g_9510 >= 50)
        return;
    n = detail_level * 2 + 3;
    m = (detail_level + 7) * 4;
    for (i = 0; i < n; i++) {
        if ((int16_t)(n - 1) > g_9510 && i == g_9510)
            for (j = 0; j < 4; j++) {
                g_5b28[g_9510][j].s = object_records[g_9512][g_9514].pos;
                g_5b28[g_9510][j].s.x
                    += g_7ba0[smarts[g_9514].cls][object_records[g_9512][g_9514].heading].x * 8;
                g_5b28[g_9510][j].s.y
                    += g_7ba0[smarts[g_9514].cls][object_records[g_9512][g_9514].heading].y * 8;
                g_5b28[g_9510][j].vx = -(heading_vectors[object_records[g_9512][g_9514].heading].x * 4);
                g_5b28[g_9510][j].vy = -(heading_vectors[object_records[g_9512][g_9514].heading].y * 4);
                g_5b28[g_9510][j].f_0c = 0;
            }
        if ((int16_t)(m + n + 1) > g_9510 && i <= g_9510) {
            for (j = 0; j < 4; j++) {
                if (g_5b28[i][j].f_0c < m && g_5b28[i][j].f_0c > 0) {
                    fn_08_083e(i, j);
                    k = smarts[g_9514].f_0e3 * 10 + (g_5b28[i][j].f_0c >> 2);
                    SelectObject(main_dc, g_3b4c[k]);
                    PatBlt(main_dc, g_5b28[i][j].p.x, g_5b28[i][j].p.y, 2, 2, PATCOPY);
                    PatBlt(main_dc, g_5b28[i][j].q.x, g_5b28[i][j].q.y, 2, 2, BLACKNESS);
                }
                g_5b28[i][j].s.x += g_5b28[i][j].vx;
                g_5b28[i][j].s.y += g_5b28[i][j].vy;
                g_5b28[i][j].f_0c++;
                if (g_5b28[i][j].f_0c >= (int16_t)(m - 1))
                    PatBlt(main_dc, g_5b28[i][j].p.x, g_5b28[i][j].p.y, 2, 2, BLACKNESS);
            }
            if (g_5b28[i][0].f_0c < m / 3) {
                t = g_5b28[i][0].vx;
                g_5b28[i][0].vx -= g_5b28[i][0].vy >> 2;
                g_5b28[i][0].vy += t >> 2;
                t = g_5b28[i][1].vx;
                g_5b28[i][1].vx -= g_5b28[i][1].vy >> 3;
                g_5b28[i][1].vy += t >> 3;
                t = g_5b28[i][2].vx;
                g_5b28[i][2].vx += g_5b28[i][2].vy >> 3;
                g_5b28[i][2].vy -= t >> 3;
                t = g_5b28[i][3].vx;
                g_5b28[i][3].vx += g_5b28[i][3].vy >> 2;
                g_5b28[i][3].vy -= t >> 2;
            } else {
                t = g_5b28[i][0].vx;
                g_5b28[i][0].vx -= g_5b28[i][0].vy;
                g_5b28[i][0].vy += t;
                t = g_5b28[i][1].vx;
                g_5b28[i][1].vx -= g_5b28[i][1].vy >> 1;
                g_5b28[i][1].vy += t >> 1;
                t = g_5b28[i][2].vx;
                g_5b28[i][2].vx += g_5b28[i][2].vy >> 1;
                g_5b28[i][2].vy -= t >> 1;
                t = g_5b28[i][3].vx;
                g_5b28[i][3].vx += g_5b28[i][3].vy;
                g_5b28[i][3].vy -= t;
            }
        }
    }
    if ((int16_t)(m + n) == ++g_9510)
        g_9512 = -1;
}

/* 7:3a42 */
void fn_07_3a42(int16_t n)
{
    int16_t size;
    int16_t gap;

    size = object_records[0]->size;
    gap = object_records[0]->frame_gap;
    object_records[0][n].f_51 -= LO8(g_8ffe);
    if (object_records[0][n].f_51 < 0)
        object_records[0][n].f_51 = 0;
    if (object_records[0][n].on_screen == 0 && !fn_13_59e8(0, n))
        return;
    SetStretchBltMode(g_3a02, COLORONCOLOR);
    StretchBlt(g_3a02, (gap + size) * n + gap, gap, size, size,
               g_3a02, (gap + size) * n + gap - 2, gap - 2, size + 4, size + 4, SRCCOPY);
    BitBlt(main_dc, object_records[0][n].screen_pos.x, object_records[0][n].screen_pos.y, size, size,
           g_3a02, (gap + size) * n + gap, gap, SRCCOPY);
    if (object_records[0][n].f_48 == main_ship && detail_level > 1 && (object_records[0][n].f_51 & 1))
        fn_07_1208();
    if (object_records[0][n].f_51 < 1) {
        PatBlt(main_dc, object_records[0][n].screen_pos.x, object_records[0][n].screen_pos.y, size, size, BLACKNESS);
        PatBlt(g_3a02, (gap + size) * n + gap, gap, size, size, BLACKNESS);
        fn_07_65aa(0, n);
        trim_live_count(0);
    }
}

/* Updates the objects of type g_934a: animation frame, glow and hits [inferred]. */
/* 7:3bae */
void fn_07_3bae(void)
{
    int16_t i;
    int16_t r;
    int16_t k;
    HGDIOBJ old = 0;
    int16_t flag;
    int16_t d;

    for (i = 0; i < object_live_counts[g_934a]; i++) {
        if (object_records[g_934a][i].f_18 == 0) {
            if (object_records[g_934a][i].on_screen != 0) {
                if (object_records[g_934a][i].f_2f > 0) {
                    if (subgame_active)
                        k = 0x24;
                    else
                        k = 6;
                    old = SelectObject(main_dc, g_3b74[(int)object_records[g_934a][i].f_2f]);
                    flag = 1;
                    if (object_records[g_934a][i].f_6a < now_ms) {
                        object_records[g_934a][i].f_2f--;
                        object_records[g_934a][i].f_6a = now_ms + 3000;
                    }
                } else {
                    if (object_records[g_934a][i].f_2f < 0) {
                        if (rand() % 7 == 2)
                            fn_07_5b68(g_934a, i, 0);
                        object_records[g_934a][i].f_2f++;
                    }
                    if (subgame_active)
                        k = 0x23;
                    else
                        k = 7;
                    flag = 0;
                }
                if (!subgame_active && object_records[g_934a][i].size < ((int16_t)(30 << display_size) >> 1))
                    k += 2;
                if (subgame_active && ((display_size == 0 && object_records[g_934a][i].size < 12)
                               || (display_size == 1 && object_records[g_934a][i].size < 30)))
                    k += 2;
                slow_down((OBJREF){i, g_934a}, 0x28);
                move_object((char)i | g_934a << 8, 1);
                object_records[g_934a][i].heading = object_records[g_934a][i].f_26 / 100;
                object_records[g_934a][i].src_x = (object_records[g_934a][i].size + object_records[g_934a][i].frame_gap)
                    * (object_records[g_934a][i].f_26 / 100) + object_records[g_934a][i].frame_gap;
                draw_object((char)i | g_934a << 8, 1, surface_dcs[k], flag);
                if (object_records[g_934a][i].f_2f > 0)
                    SelectObject(main_dc, old);
                d = abs_int16(object_records[g_934a][i].vx) + abs_int16(object_records[g_934a][i].vy);
                if (object_records[g_934a][i].vx < 0)
                    d = -d;
                object_records[g_934a][i].f_26 += d;
                if (object_records[g_934a][i].f_26 > 0x707)
                    object_records[g_934a][i].f_26 = 0;
                if (object_records[g_934a][i].f_26 < 0)
                    object_records[g_934a][i].f_26 = 0x707;
            } else if (g_9142 % 3 == 0) {
                slow_down((OBJREF){i, g_934a}, 0x28);
                move_object((char)i | g_934a << 8, 3);
                if (object_records[g_934a][i].f_2f > 0) {
                    if (object_records[g_934a][i].f_6a < now_ms) {
                        object_records[g_934a][i].f_2f--;
                        object_records[g_934a][i].f_6a = now_ms + 3000;
                    }
                } else if (object_records[g_934a][i].f_2f < 0)
                    object_records[g_934a][i].f_2f++;
            }
            if (object_records[g_934a][i].on_screen != 0 && object_records[g_934a][i].f_1c == 0) {
                g_943c = i;
                g_943a = g_934a;
                r = find_collision((char)i | g_934a << 8);
                if (r != -1) {
                    if (HIBYTE(r) == g_9328) {
                        if (object_records[HIBYTE(r)][LOBYTE(r)].mass == 120) {
                            object_records[g_934a][i].f_2f = min(object_records[g_934a][i].f_2f + 1, 9);
                            object_records[g_934a][i].f_6a = now_ms + 5000;
                        } else if (object_records[HIBYTE(r)][LOBYTE(r)].mass == 200
                                   && object_records[g_934a][i].f_2f > 0) {
                            object_records[g_934a][i].f_2f = -(object_records[g_934a][i].f_2f * 5);
                            fn_07_5b68(g_934a, i, 0);
                        }
                    }
                    g_9454 = object_records[g_934a][i].f_2f;
                    damage_object(g_934a, i, HIBYTE(r), LOBYTE(r),
                               fn_08_546c(r, &object_records[g_934a][i].vx, &object_records[g_934a][i].vy,
                                          object_records[g_934a][i].world_size + 2, object_records[g_934a][i].mass));
                    g_9454 = 0;
                }
            }
        }
    }
}

/* Builds the five-frame strip of a window pane in g_3a04[n] [inferred]. */
/* 7:477e */
void fn_07_477e(int16_t n)
{
    int16_t i;
    int16_t size;
    int16_t gap;
    int16_t bmp2;
    HGDIOBJ old2;
    int16_t bmp;
    HGDIOBJ old1;
    HDC dc2;
    HDC dc1;
    HPALETTE pal = 0;

    play_sound_at(0x6a, 0, n, 1);
    size = object_records[0]->size;
    gap = object_records[0]->frame_gap;
    g_57a8[n].f_00 = 0x59;
    bmp = rescale_surface(-1, -1, load_dll_image(0xe6, 0, -1), -1);
    bmp2 = make_dll_mask(bmp);
    dc1 = CreateCompatibleDC(main_dc);
    old1 = SelectObject(dc1, bmp);
    if (game_palette)
        pal = SelectPalette(dc1, game_palette, 0);
    dc2 = CreateCompatibleDC(main_dc);
    old2 = SelectObject(dc2, bmp2);
    if (!g_3a04[n]) {
        g_3a04[n] = CreateCompatibleDC(main_dc);
        g_3aec[n] = CreateCompatibleBitmap(main_dc, size * 5 + gap * 6, gap * 2 + size);
        g_3990[n] = SelectObject(g_3a04[n], g_3aec[n]);
        if (game_palette)
            g_3a78[n] = SelectPalette(g_3a04[n], game_palette, 0);
    }
    PatBlt(g_3a04[n], 0, 0, size * 5 + gap * 6, gap * 2 + size, BLACKNESS);
    for (i = 0; i < 5; i++) {
        BitBlt(g_3a04[n], (gap + size) * i + gap, ((int16_t)(12 << display_size) >> 1) + gap, size,
               size - ((int16_t)(12 << display_size) >> 1), g_3a02, (gap + size) * n + gap,
               ((int16_t)(12 << display_size) >> 1) + gap, SRCCOPY);
        BitBlt(g_3a04[n], (gap + size) * i + gap, gap, size, size, dc2, size * i, 0, SRCAND);
        BitBlt(g_3a04[n], (gap + size) * i + gap, gap, size, size, dc1, size * i, 0, SRCPAINT);
    }
    SelectObject(dc1, old1);
    SelectObject(dc2, old2);
    if (pal)
        SelectPalette(dc1, pal, 0);
    DeleteDC(dc1);
    DeleteDC(dc2);
    DeleteObject(bmp2);
    DeleteObject(bmp);
}

/* 7:49b6 */
void fn_07_49b6(void)
{
    int16_t i;

    for (i = 0; i < 8; i++)
        if (g_3a04[i]) {
            SelectObject(g_3a04[i], g_3990[i]);
            if (g_3a78[i])
                SelectPalette(g_3a04[i], g_3a78[i], 0);
            DeleteDC(g_3a04[i]);
            g_3a04[i] = 0;
            if (g_3aec[i]) {
                DeleteObject(g_3aec[i]);
                g_3aec[i] = 0;
            }
        }
}

/* 7:4ffe */
void fn_07_4ffe(int16_t n)
{
    int16_t i;

    PatBlt(main_dc, object_records[0][n].screen_pos.x, object_records[0][n].screen_pos.y,
           object_records[0][n].size, object_records[0][n].size, BLACKNESS);
    object_records[0][n].f_18 = 1;
    for (i = 0; i < 2; i++)
        fn_07_5b68(0, n, 1);
    count_icon(n, 0);
    fn_07_65aa(0, n);
    fn_08_99ce(0, n, -1, -1);
}

/* Counts empty slots in g_91fc and marks used ones in a bit set
 * [inferred]. */
/* 7:5a46 */
void fn_07_5a46(void)
{
    int16_t i;
    int16_t n, byte;
    uint8_t bit;

    for (i = g_91fc = 0; i < 8; i++) {
        if (object_records[0][i].f_18 != 0 || object_records[0][i].dissolve_state != 0 || object_records[0][i].f_51 != 0) {
            if (g_57a8[i].f_06 > -1) {
                n = g_57a8[i].f_06;
                byte = n / 8;
                bit = 1 << (n % 8);
                dir_records[cur_dir_record].f_1e2[byte] |= bit;
            }
        } else
            g_91fc++;
    }
}

/* 7:5ae8 */
void count_icon(int16_t a, int16_t b)
{
    fn_07_5a46();
    if (b) {
        dir_records[cur_dir_record].icons_captured++;
        g_945c++;
    } else {
        dir_records[cur_dir_record].icons_destroyed++;
        if (g_57a8[a].f_0a == ship_type)
            smarts[(int)g_57a8[a].f_0b].destroyed++;
        g_945e++;
    }
    if (g_91fc == 0 && dir_records[cur_dir_record].f_1d0 != 1)
        dir_records[cur_dir_record].f_1d0 = 2;
}

/* 7:5660 */
void fn_07_5660(int16_t n)
{
    int16_t size, gap;

    size = object_records[0]->size;
    gap = object_records[0]->frame_gap;
    StretchBlt(g_3a02, (size + gap) * n + gap, gap, size, size,
               g_3a28, n * 32, 0, 32, 32, SRCCOPY);
    fn_07_233c(0, n, 0);
}

/* 7:56ba */
void fn_07_56ba(int16_t n)
{
    int16_t size, gap;

    size = object_records[0]->size;
    gap = object_records[0]->frame_gap;
    StretchBlt(g_3a28, n * 32, 0, 32, 32,
               g_3a02, (size + gap) * n + gap, gap, size, size, SRCCOPY);
}

/* 7:5d6a */
void fn_07_5d6a(int16_t a, int16_t b, int16_t unused, int16_t c, int16_t d)
{
    int16_t i;
    int16_t pct = 0;
    (void)unused;

    switch (detail_level) {
    case 0:
        pct = 20;
        break;
    case 1:
        pct = 45;
        break;
    case 2:
        pct = 70;
        break;
    case 3:
        pct = 100;
        break;
    }
    if (detail_level != 3 && rand() % 100 < pct)
        return;
    for (i = 0; i < 20; i++)
        if (g_58bc[i].f_10 == -1) {
            g_58bc[i].f_10 = 0;
            g_58bc[i].c.x = a;
            g_58bc[i].c.y = b;
            g_58bc[i].f_0c = c;
            g_58bc[i].f_0e = d;
            g_9456++;
            return;
        }
}

/* Animates the up-to-20 sparkle bursts in g_58bc and checks them for overlap [inferred]. */
/* 7:5e04 */
void fn_07_5e04(void)
{
    int16_t i;
    int16_t w;
    int16_t off;
    int16_t q;
    int16_t srcx;
    int16_t j;
    int16_t k = 0;
    int16_t tbl[6];
    RECT r2;
    RECT r1;
    RECT r3;
    int16_t flag;
    RECT r4;

    tbl[2] = 6;
    tbl[3] = 18;
    tbl[4] = 36;
    tbl[5] = 60;
    for (i = tbl[1] = tbl[0] = 0; i < 20; i++) {
        if (g_58bc[i].f_10 < 55 && g_58bc[i].f_10 > -1) {
            q = g_58bc[i].f_10 / 9;
            if (g_58bc[i].f_10 % 4 <= (int16_t)(detail_level + 2)) {
                w = (int16_t)((q + 5) * 2 << display_size) >> 1;
                srcx = q * ((int16_t)(30 << display_size) >> 1) + ((int16_t)((q < 6 ? tbl[q] : k) << display_size) >> 1)
                    + w * (g_58bc[i].f_10 / 3 % 3);
                off = q;
                fn_08_124a(i);
                flag = 1;
                if (detail_level >= 2) {
                    SetRect(&r3, g_58bc[i].a.x - ((int16_t)(off << display_size) >> 1),
                            g_58bc[i].a.y - ((int16_t)(off << display_size) >> 1),
                            g_58bc[i].a.x - ((int16_t)(off << display_size) >> 1) + w,
                            g_58bc[i].a.y - ((int16_t)(off << display_size) >> 1) + w);
                    for (j = 0; j < g_9146; j++) {
                        SetRect(&r1, object_records[(int)g_507c[j]][(int)g_50e0[j]].screen_pos.x,
                                object_records[(int)g_507c[j]][(int)g_50e0[j]].screen_pos.y,
                                object_records[(int)g_507c[j]][(int)g_50e0[j]].size + object_records[(int)g_507c[j]][(int)g_50e0[j]].screen_pos.x,
                                object_records[(int)g_507c[j]][(int)g_50e0[j]].size + object_records[(int)g_507c[j]][(int)g_50e0[j]].screen_pos.y);
                        if (IntersectRect(&r2, &r3, &r1))
                            flag = 0;
                    }
                }
                g_58bc[i].c.x += g_58bc[i].f_0c;
                g_58bc[i].c.y += g_58bc[i].f_0e;
                if (g_58bc[i].f_12)
                    PatBlt(main_dc, g_58bc[i].b.x - ((int16_t)(off << display_size) >> 1),
                           g_58bc[i].b.y - ((int16_t)(off << display_size) >> 1), w, w, BLACKNESS);
                if (subgame_active) {
                    SetRect(&r3, g_58bc[i].a.x - ((int16_t)(off << display_size) >> 1),
                            g_58bc[i].a.y - ((int16_t)(off << display_size) >> 1),
                            g_58bc[i].a.x - ((int16_t)(off << display_size) >> 1) + w,
                            g_58bc[i].a.y - ((int16_t)(off << display_size) >> 1) + w);
                    for (k = 0; k < 4; k++)
                        for (j = 0; j < 3; j++)
                            if (IntersectRect(&r2, &r3, &g_8860[k * 3 + j])) {
                                flag = 0;
                                g_58bc[i].f_10 = 0x36;
                                fn_18_5350(g_58bc[k].a.x, g_58bc[k].a.y);   /* sic: k, not i */
                                break;
                            }
                }
                if (flag) {
                    BitBlt(main_dc, g_58bc[i].a.x - ((int16_t)(off << display_size) >> 1),
                           g_58bc[i].a.y - ((int16_t)(off << display_size) >> 1), w, w,
                           g_3a00, srcx, 0, SRCCOPY);
                    g_58bc[i].f_12 = 1;
                } else
                    g_58bc[i].f_12 = 0;
                SetRect(&r4, object_records[ship_type][main_ship].screen_pos.x - w, object_records[ship_type][main_ship].screen_pos.y - w,
                        object_records[ship_type][main_ship].screen_pos.x + object_records[ship_type][main_ship].size + w,
                        object_records[ship_type][main_ship].screen_pos.y + object_records[ship_type][main_ship].size + w);
                if (PtInRect(&r4, g_58bc[i].a))
                    hazards_ship_redraw_pending = 1;
            }
            g_58bc[i].f_10++;
        }
        if (g_58bc[i].f_10 == 55) {
            PatBlt(main_dc, g_58bc[i].a.x - ((int16_t)(6 << display_size) >> 1), g_58bc[i].a.y - ((int16_t)(6 << display_size) >> 1),
                   (int16_t)(24 << display_size) >> 1, (int16_t)(24 << display_size) >> 1, BLACKNESS);
            g_58bc[i].f_10 = -1;
            if (subgame_active)
                fn_18_5350(g_58bc[i].a.x, g_58bc[i].a.y);
            g_9456--;
        }
    }
}

/* Window procedure of the "IS_ICON" pilot-icon window [inferred]. */
/* 7:6184 */
LONG icon_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    RECT r;
    RECT rc;
    PAINTSTRUCT ps;
    HDC dc;
    MINMAXINFO *mmi;
    UINT cmd;
    int16_t res;

    switch (msg) {
    case WM_CREATE:
        icon_window = hwnd;
        icon_sys_menu = GetSystemMenu(hwnd, FALSE);
        AppendMenu(icon_sys_menu, MF_SEPARATOR, 0, NULL);
        AppendMenu(icon_sys_menu, 0, 0xf0, "1/2x Scale");
        set_menu_check(icon_sys_menu, "1/2x Scale", icon_half_scale, 0xf0);
        DrawMenuBar(icon_window);
        break;
    case WM_SYSCOMMAND:
        switch (cmd = wp & 0xfff0) {
        case 0xf0:
            set_menu_check(icon_sys_menu, "1/2x Scale", icon_half_scale = !icon_half_scale, 0xf0);
            GetWindowRect(icon_window, &r);
            MoveWindow(icon_window, r.left, r.top, r.right - r.left, r.bottom - r.top, TRUE);
            SetActiveWindow(main_window);
            break;
        case SC_CLOSE:
            icon_window_on = 0;
            /* fall through */
        default:
            return DefWindowProc(hwnd, msg, wp, lp);
        }
        break;
    default:
        return DefWindowProc(hwnd, msg, wp, lp);
    case WM_SETFOCUS:
        game_active = 1;
        break;
    case WM_MOVE:
        GetWindowRect(icon_window, &r);
        if (r.left != icon_window_rect.left || r.top != icon_window_rect.top) {
            CopyRect((RECT *)&icon_window_rect, &r);
            icon_window_moved = 1;
        }
        SetActiveWindow(main_window);
        break;
    case WM_GETMINMAXINFO:
        mmi = (MINMAXINFO *)lp;
        mmi->ptMinTrackSize.x = mmi->ptMaxTrackSize.x = 50 >> icon_half_scale;
        if (icon_half_scale)
            mmi->ptMinTrackSize.y = mmi->ptMaxTrackSize.y
                = GetSystemMetrics(SM_CYCAPTION) + g_91fe * 23 + 3;
        else
            mmi->ptMinTrackSize.y = mmi->ptMaxTrackSize.y
                = GetSystemMetrics(SM_CYCAPTION) + g_91fe * 46 + 6;
        break;
    case WM_PAINT:
        InvalidateRect(hwnd, NULL, TRUE);
        GetClientRect(hwnd, &rc);
        dc = BeginPaint(hwnd, &ps);
        PatBlt(dc, 0, 0, rc.right, rc.bottom, BLACKNESS);
        res = fn_07_64ac(dc, 1, -1);
        EndPaint(hwnd, &ps);
        if (!res)
            close_icon_window();
        break;
    case WM_CLOSE:
        if (icon_window) {
            DestroyWindow(icon_window);
            icon_window = 0;
        }
        break;
    }
    return 0L;
}

/* 7:63b6 */
void set_menu_check(HMENU menu, LPCSTR text, int16_t checked, UINT id)
{
    UINT flags;

    if (checked)
        flags = MF_CHECKED;
    else
        flags = 0;
    ModifyMenu(menu, id, flags, id, text);
}

/* 7:641a */
void open_icon_window(void)
{
    int16_t i;

    if (info_window_210 && !icon_window && g_91fc) {
        for (i = 0; i < g_91fe; i++) {
            g_6e38[i + 3].f_1a.b = 0;
            g_6e38[i + 3].f_1a.a = i;
            g_6e38[i + 3].f_16.x = 2;
            g_6e38[i + 3].f_16.y = i * 0x2e + 2;
        }
        CreateWindow("IS_ICON", "", 0x10cc0000L, icon_window_rect.left, icon_window_rect.top, 50, 150,
                     main_window, 0, app_instance, 0L);
    }
    SetActiveWindow(main_window);
}

/* 7:64ac */
int16_t fn_07_64ac(HDC dc, int16_t a, int16_t idx)
{
    int16_t i;
    int16_t release;
    HPALETTE old = 0;

    if (!icon_window)
        return 1;
    release = 0;
    if (!dc) {
        release = 1;
        dc = GetDC(icon_window);
    }
    if (game_palette)
        old = SelectPalette(dc, game_palette, 0);
    if (idx == -1) {
        for (i = 0; i < g_91fe; i++)
            fn_13_5a6a(dc, 0, i * 0x2e + 4, 0, i, i + 3, a, icon_half_scale);
    } else
        fn_13_5a6a(dc, 0, idx * 0x2e + 4, 0, idx, idx + 3, a, icon_half_scale);
    if (old)
        SelectPalette(dc, old, 0);
    if (release) {
        ReleaseDC(icon_window, dc);
        dc = 0;
    }
    if (g_91fc)
        return 1;
    if (!dc)
        close_icon_window();
    return 0;
}

/* 7:65aa */
void fn_07_65aa(int16_t a, int16_t b)
{
    int16_t k;

    if (a == 0)
        fn_07_64ac(0, 1, b);
    if (a == ship_type && b != main_ship)
        fn_13_6450(0, 1, b);
    if (info_mode == 2 || info_mode == 3) {
        k = info_mode - 2;
        if (g_6e38[k].f_1a.b == a && g_6e38[k].f_1a.a == b)
            fn_13_58dc(0, 1);
    }
}

/* 7:63f2 */
void close_icon_window(void)
{
    if (icon_window) {
        DestroyWindow(icon_window);
        icon_window = 0;
    }
}

/* Spawns a spark/debris particle at an object [inferred]. */
/* 7:5b68 */
void fn_07_5b68(int16_t type, int16_t idx, int16_t flag)
{
    int16_t i;
    int16_t r;
    int16_t chance = 0;

    switch (detail_level) {
    case 0:
        chance = 25;
        break;
    case 1:
        chance = 45;
        break;
    case 2:
        chance = 65;
        break;
    case 3:
        chance = 90;
        break;
    }
    if (detail_level != 3 && rand() % 100 > chance)
        return;
    for (i = 0; i < 20; i++) {
        if (g_58bc[i].f_10 == -1) {
            g_58bc[i].f_10 = 0;
            if (type == ship_type) {
                g_58bc[i].c.x = (g_7ba0[smarts[idx].cls][object_records[type][idx].heading].x
                                 - heading_vectors[object_records[type][idx].heading].x / 4 - 4) * 8
                                + object_records[type][idx].pos.x;
                g_58bc[i].c.y = (g_7ba0[smarts[idx].cls][object_records[type][idx].heading].y
                                 - heading_vectors[object_records[type][idx].heading].y / 4 - 4) * 8
                                + object_records[type][idx].pos.y;
                g_58bc[i].f_0c = object_records[type][idx].vx - heading_vectors[object_records[type][idx].heading].x / 2;
                g_58bc[i].f_0e = object_records[type][idx].vy - heading_vectors[object_records[type][idx].heading].y / 2;
            } else {
                g_58bc[i].c.x = rand() % object_records[type][idx].world_size + object_records[type][idx].pos.x;
                g_58bc[i].c.y = rand() % object_records[type][idx].world_size + object_records[type][idx].pos.y;
                r = rand() % 16;
                g_58bc[i].f_0c = heading_vectors[r].x / 2 + object_records[type][idx].vx / 2;
                g_58bc[i].f_0e = heading_vectors[r].y / 2 + object_records[type][idx].vy / 2;
            }
            if (flag)
                play_sound_at(1, type, idx, 1);
            g_9456++;
            return;
        }
    }
}

/* Breaks window pane n into four pieces of type 1 [inferred]. */
/* 7:2768 */
void fn_07_2768(int16_t n)
{
    int16_t i;
    int16_t j;
    int16_t k;
    int16_t size;
    int16_t gap;
    int16_t s32;
    int16_t g2;
    int16_t idx[4];
    int16_t found = 0;
    HDC dc[2];
    HGDIOBJ old[2];
    int16_t bmp;

    size = (int16_t)(20 << display_size) >> 1;
    gap = (int16_t)(6 << display_size) >> 1;
    s32 = (int16_t)(32 << display_size) >> 1;
    g2 = (int16_t)(6 << display_size) >> 1;
    g_57a8[n].f_19 = 1;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < object_counts[1]; j++) {
            found = 0;
            if (object_records[1][j].f_18 != 0) {
                object_records[1][j].f_18 = 0;
                object_records[1][j].damage = 0;
                if (g_4e94[j]) {
                    DeleteObject(g_4e94[j]);
                    g_4e94[j] = 0;
                }
                g_4e94[j] = CreateCompatibleBitmap(main_dc, gap * 2 + size, gap * 2 + size);
                idx[i] = j;
                g_6038[j] = n;
                g_57a8[n].f_1b[i] = j;
                found = 1;
                break;
            }
        }
        if (!found) {
            object_counts[1] = j + 1;
            GlobalUnlock(object_record_handles[1]);
            object_record_handles[1] = GlobalReAlloc(object_record_handles[1], (int32_t)max(object_counts[1], 1) * (int32_t)sizeof *object_records[0], 0x42);
            object_records[1] = (REC_70 *)GlobalLock(object_record_handles[1]);
            object_records[1][j].size = (int16_t)(20 << display_size) >> 1;
            object_records[1][j].world_size = 0xa0;
            object_records[1][j].frame_gap = (int16_t)(6 << display_size) >> 1;
            object_records[1][j].mass = 0x3c;
            object_records[1][j].hit_sound = 0x12;
            object_records[1][j].radar_color = 0x808000;
            object_records[1][j].max_damage = 0xe;
            object_records[1][j].f_18 = 1;
            object_records[1][j].on_destroy = fn_07_2e02;
            object_records[1][j].draw_radar = draw_radar_dot;
            object_records[1][j].on_damage = add_damage;
            object_records[1][j].f_53 = 0;
            object_records[1][j].damage = 0;
            object_records[1][j].f_18 = 0;
            object_records[1][j].tether_type = -1;
            object_records[1][j].src_y = object_records[1][j].frame_gap;
            object_records[1][j].dissolve_state = 0;
            if (g_4e94[j]) {
                DeleteObject(g_4e94[j]);
                g_4e94[j] = 0;
            }
            g_4e94[j] = CreateCompatibleBitmap(main_dc, gap * 2 + size, gap * 2 + size);
            idx[i] = j;
            g_6038[j] = n;
            g_57a8[n].f_1b[i] = j;
        }
        if (j >= object_live_counts[1])
            object_live_counts[1] = j + 1;
    }
    bmp = rescale_surface(-1, -1, load_dll_bitmap("piece"), -1);
    for (k = 0; k < 2; k++)
        dc[k] = CreateCompatibleDC(main_dc);
    old[0] = SelectObject(dc[0], bmp);
    old[1] = SelectObject(dc[1], g_4e94[0]);

    SelectObject(dc[0], bmp);
    SelectObject(dc[1], g_4e94[idx[0]]);
    PatBlt(dc[1], 0, 0, g2 * 2 + s32, g2 * 2 + s32, BLACKNESS);
    BitBlt(dc[1], gap, gap, size, size, dc[0], 0, 0, SRCCOPY);
    BitBlt(dc[1], ((int16_t)(2 << display_size) >> 1) + gap, ((int16_t)(2 << display_size) >> 1) + gap,
           size - ((int16_t)(4 << display_size) >> 1), size - ((int16_t)(4 << display_size) >> 1), g_3a02,
           (g2 + s32) * n + ((int16_t)(3 << display_size) >> 1) + g2, ((int16_t)(3 << display_size) >> 1) + g2, SRCCOPY);

    SelectObject(dc[0], bmp);
    SelectObject(dc[1], g_4e94[idx[1]]);
    PatBlt(dc[1], 0, 0, g2 * 2 + s32, g2 * 2 + s32, BLACKNESS);
    BitBlt(dc[1], gap, gap, size, size, dc[0], 0, 0, SRCCOPY);
    BitBlt(dc[1], ((int16_t)(2 << display_size) >> 1) + gap, ((int16_t)(2 << display_size) >> 1) + gap,
           size - ((int16_t)(4 << display_size) >> 1), size - ((int16_t)(4 << display_size) >> 1), g_3a02,
           (g2 + s32) * n + s32 / 2 + g2, ((int16_t)(3 << display_size) >> 1) + g2, SRCCOPY);

    SelectObject(dc[0], bmp);
    SelectObject(dc[1], g_4e94[idx[2]]);
    PatBlt(dc[1], 0, 0, g2 * 2 + s32, g2 * 2 + s32, BLACKNESS);
    BitBlt(dc[1], gap, gap, size, size, dc[0], 0, 0, SRCCOPY);
    BitBlt(dc[1], ((int16_t)(2 << display_size) >> 1) + gap, ((int16_t)(2 << display_size) >> 1) + gap,
           size - ((int16_t)(4 << display_size) >> 1), size - ((int16_t)(4 << display_size) >> 1), g_3a02,
           (g2 + s32) * n + ((int16_t)(3 << display_size) >> 1) + g2, g2 + size, SRCCOPY);

    SelectObject(dc[0], bmp);
    SelectObject(dc[1], g_4e94[idx[3]]);
    PatBlt(dc[1], 0, 0, g2 * 2 + s32, g2 * 2 + s32, BLACKNESS);
    BitBlt(dc[1], gap, gap, size, size, dc[0], 0, 0, SRCCOPY);
    BitBlt(dc[1], ((int16_t)(2 << display_size) >> 1) + gap, ((int16_t)(2 << display_size) >> 1) + gap,
           size - ((int16_t)(4 << display_size) >> 1), size - ((int16_t)(4 << display_size) >> 1), g_3a02,
           (g2 + s32) * n + g2 + size, g2 + size, SRCCOPY);

    for (k = 0; k < 2; k++) {
        SelectObject(dc[k], old[k]);
        DeleteDC(dc[k]);
    }
    if (bmp) {
        DeleteObject(bmp);
        bmp = 0;
    }
    object_records[1][idx[0]].pos.x = object_records[0][n].pos.x;
    object_records[1][idx[0]].pos.y = object_records[0][n].pos.y;
    object_records[1][idx[0]].vx = object_records[0][n].vx - 10;
    object_records[1][idx[0]].vy = object_records[0][n].vy - 10;
    object_records[1][idx[1]].pos.x = object_records[0][n].pos.x + 0xb0;
    object_records[1][idx[1]].pos.y = object_records[0][n].pos.y;
    object_records[1][idx[1]].vx = object_records[0][n].vx + 20;
    object_records[1][idx[1]].vy = object_records[0][n].vy - 10;
    object_records[1][idx[2]].pos.x = object_records[0][n].pos.x;
    object_records[1][idx[2]].pos.y = object_records[0][n].pos.y + 0xb0;
    object_records[1][idx[2]].vx = object_records[0][n].vx - 10;
    object_records[1][idx[2]].vy = object_records[0][n].vy + 20;
    object_records[1][idx[3]].pos.x = object_records[0][n].pos.x + 0xb0;
    object_records[1][idx[3]].pos.y = object_records[0][n].pos.y + 0xb0;
    object_records[1][idx[3]].vx = object_records[0][n].vx + 10;
    object_records[1][idx[3]].vy = object_records[0][n].vy + 10;
}

/* Animates a window pane being cleared: shifts random columns [inferred]. */
/* 7:4d86 */
void fn_07_4d86(int16_t n)
{
    int16_t a;
    int16_t b;
    int16_t c;
    int16_t d;
    int16_t gap;
    int16_t size;
    int16_t j;
    int16_t w;

    size = object_records[0]->size;
    gap = object_records[0]->frame_gap;
    a = (int16_t)((rand() % 12 + 10) << display_size) >> 1;
    b = (int16_t)((rand() % 12 + 10) << display_size) >> 1;
    c = rand() % 10 << display_size;
    d = (int16_t)((rand() % 10 + 22) << display_size) >> 1;
    w = (int16_t)(2 << display_size) >> 1;
    if (g_57a8[n].f_02 == 0) {
        BitBlt(g_3a02, (size + gap) * n + gap + a, gap, w, size,
               g_3a02, (size + gap) * n + gap + a, gap - w, SRCCOPY);
        BitBlt(g_3a02, (size + gap) * n + gap + b, gap, w, size,
               g_3a02, (size + gap) * n + gap + b, gap - w, SRCCOPY);
        BitBlt(g_3a02, (size + gap) * n + gap + c, gap, w, size,
               g_3a02, (size + gap) * n + gap + c, gap - w, SRCCOPY);
        BitBlt(g_3a02, (size + gap) * n + gap + d, gap, w, size,
               g_3a02, (size + gap) * n + gap + d, gap - w, SRCCOPY);
        g_57a8[n].f_00--;
        return;
    }
    if (rand() & 1)
        c = d;
    BitBlt(g_3a02, (size + gap) * n + gap + a, gap, w, size,
           g_3a02, (size + gap) * n + gap + a, gap - w / 2, SRCCOPY);
    BitBlt(g_3a02, (size + gap) * n + gap + c, gap, w, size,
           g_3a02, (size + gap) * n + gap + c, gap - w / 2, SRCCOPY);
    for (j = 1; j < 6; j++) {
        BitBlt(g_3a04[n], (size + gap) * (j - 1) + gap + a, gap, w, size,
               g_3a04[n], (size + gap) * (j - 1) + gap + a, gap - w / 2, SRCCOPY);
        BitBlt(g_3a04[n], (size + gap) * (j - 1) + gap + c, gap, w, size,
               g_3a04[n], (size + gap) * (j - 1) + gap + c, gap - w / 2, SRCCOPY);
    }
    if (g_57a8[n].f_02 < 7)
        g_57a8[n].f_00--;
    if (g_57a8[n].f_00 < 50 && g_57a8[n].f_00 % 5 == 0)
        fn_07_5b68(0, n, 0);
}

/* Collision of object (type, idx) with window pane n [inferred]. */
/* 7:4a38 */
void fn_07_4a38(int16_t type, int16_t idx, int16_t n)
{
    int16_t i;
    int16_t k;                      /* kept in ax, never stored */

    if (type == ship_type && ship_classes[smarts[idx].cls].f_42 && !smarts[idx].shielded
        && !object_records[0][n].f_51)
        fn_13_16ac(idx, (char)n);
    else if (type == g_9328) {
        if (object_records[g_9328][idx].mass == 120) {
            if (object_records[0][n].f_2f < 0) {
                for (i = 0; i < 4; i++)
                    fn_07_5b68(0, n, 1);
                if (object_records[0][n].f_2f < -2)
                    play_sound_at(0x76, 0, n, 1);
                object_records[0][n].f_2f = -2;
                fn_07_5660(n);
                if (g_5a4c[idx].f_04 == ship_type)
                    smarts[g_5a4c[idx].f_06].f_038 = smarts[g_5a4c[idx].f_06].f_036 = 2;
            } else if (g_57a8[n].f_02 == 0) {
                g_57a8[n].f_02 = 2;
                g_57a8[n - 1].f_1f = now_ms + 4000;
                if (!object_records[0][n].damage && object_records[0][n].f_53 == 1 && g_5a4c[idx].f_04 == 14
                    && smarts[k = g_5a4c[idx].f_06].goal.a == 0 && smarts[k].goal.b == n
                    && smarts[k].f_038 == 1)
                    report_crime(k, 1);
                fn_07_477e(n);
                object_records[0][n].f_53 = 0;
            }
        } else if (object_records[g_9328][idx].mass == 200) {
            if (g_57a8[n].f_02 > 0) {
                g_57a8[n].f_02 = g_57a8[n].f_00 = 0;
                object_records[0][n].f_2f = -2;
                for (i = 0; i < 4; i++)
                    fn_07_5b68(0, n, 1);
                object_records[0][n].f_53 = 1;
                play_sound_at(0x76, 0, n, 1);
                fn_07_56ba(n);
            } else if (object_records[0][n].f_2f >= 0) {
                fn_07_2512(n, 1);
                object_records[0][n].f_2f = -100;
                object_records[0][n].f_53 = 0;
            }
        }
    }
    if (type != g_9328 || object_records[g_9328][idx].mass != 120)
        damage_object(0, n, type, idx,
                   fn_08_546c((type << 8) | (char)idx, &object_records[0][n].vx, &object_records[0][n].vy,
                              object_records[0][n].world_size + 2, object_records[0][n].mass));
    if (type == g_934a && object_records[g_934a][idx].f_2f > 4) {
        g_57a8[n].f_00 = 80;
        play_sound_at(0x6a, 0, n, 1);
    }
    if (g_57a8[n].f_02 > 0) {
        switch (type) {
        case 3:
            object_records[type][idx].f_2f = min(object_records[type][idx].f_2f + 2, 9);
            object_records[type][idx].f_6a = now_ms + 5000;
            break;
        case 0:
            g_57a8[idx].f_02 = 2;
            fn_07_477e(idx);
            break;
        }
        if (type == ship_type && idx == main_ship)
            fn_08_45e0(ship_type, main_ship, 25);
    }
}

/* Splits object idx of the given type in two, growing the g_9328 object
 * array when no free slot is left [inferred]. */
/* 7:570a */
int16_t fn_07_570a(int16_t type, int16_t idx, int16_t amount)
{
    int16_t n;
    int16_t j;
    int16_t found;
    (void)amount;

    if (g_5a4c[idx].f_12 == 0 && object_records[type][idx].mass == 200) {
        n = -1;
        found = 0;
        do {
            n++;
            if (object_counts[g_9328] <= n) {
                object_counts[g_9328] = n + 1;
                GlobalUnlock(object_record_handles[g_9328]);
                object_record_handles[g_9328] = GlobalReAlloc(object_record_handles[g_9328],
                                               (int32_t)max(object_counts[g_9328], 1) * (int32_t)sizeof *object_records[0], GHND);
                object_records[g_9328] = (REC_70 *)GlobalLock(object_record_handles[g_9328]);
                object_records[g_9328][n].mass = 120;
                object_records[g_9328][n].hit_sound = 100;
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
                object_records[type][n].f_18 = g_5a4c[n].f_10 = g_5a4c[n].f_00 = 0;
                g_5a4c[n].f_12 = found = 1;
                object_records[type][n].dissolve_state = 0;
                object_records[type][n].mass = 200;
                for (j = 0; j < 5; j++)
                    g_5eac[n][j + 6] = g_5eac[n][j] = -100;
                object_records[type][n].pos.x = object_records[type][idx].pos.x;
                object_records[type][n].pos.y = object_records[type][idx].pos.y;
                g_5a4c[n].f_04 = g_5a4c[idx].f_04;
                g_5a4c[n].f_06 = g_5a4c[idx].f_06;
                g_5a4c[n].f_08 = g_5a4c[idx].f_08;
                g_5a4c[n].f_0a = g_5a4c[idx].f_0a;
                object_records[type][n].vx = g_5a4c[idx].f_0e / 3 + g_5a4c[idx].f_0c;
                object_records[type][n].vy = g_5a4c[idx].f_0c / -3 + g_5a4c[idx].f_0e;
                g_5a4c[n].f_02 = 16;
                break;
            }
        } while (!found);
        trim_live_count(g_9328);
        object_records[type][idx].vx = g_5a4c[idx].f_0e / -3 + g_5a4c[idx].f_0c;
        object_records[type][idx].vy = g_5a4c[idx].f_0c / 3 + g_5a4c[idx].f_0e;
        g_5a4c[idx].f_12 = 1;
        g_5a4c[idx].f_02 = 16;
    } else {
        VIEW(POINT_u, object_records[type][idx].vx, 0) = VIEW(POINT_u, g_5a4c[idx].f_0c, 0);
    }
    return 0;
}

/* Hit callback of the g_934a objects: big hits split one into three
 * pieces spread around it [inferred]. */
/* 7:5090 */
int16_t fn_07_5090(int16_t type, int16_t idx, int16_t amount)
{
    int16_t k;
    int16_t n;
    int16_t lvl;
    int16_t cnt;
    int16_t found;
    POINT d = {0};

    if (object_live_counts[g_944c] < g_9450)
        return 0;
    if (type == g_934a && amount > 1) {
        amount = (int16_t)(amount * 3) / 2;
        lvl = object_records[type][idx].f_2f;
        if (g_9328 != g_944c || object_records[g_944c][g_9450].mass != 200)
            object_records[type][idx].f_2f = min(amount / 4 + object_records[type][idx].f_2f, 9);
        object_records[type][idx].f_6a = now_ms + 3000;
        object_records[type][idx].damage += amount;
        if (object_records[type][idx].damage > object_records[type][idx].max_damage && (lvl > 6 || subgame_active)) {
            if (object_records[type][idx].mass == 350) {
                explode_object(type, idx);
                trim_live_count(type);
                return 1;
            }
            object_records[g_934a][idx].f_18 = 1;
            PatBlt(main_dc, object_records[type][idx].screen_pos.x, object_records[type][idx].screen_pos.y, object_records[type][idx].size,
                   object_records[type][idx].size, BLACKNESS);
            play_sound_at(0x45, g_934a, idx, 1);
            for (k = cnt = 0; k < 3; k++) {
                n = -1;
                found = 0;
                do {
                    n++;
                    if (n < 126) {
                        if (object_counts[g_934a] <= n) {
                            object_counts[g_934a] = n + 1;
                            GlobalUnlock(object_record_handles[g_934a]);
                            object_record_handles[g_934a] = GlobalReAlloc(object_record_handles[g_934a],
                                                           (int32_t)max(object_counts[g_934a], 1) * (int32_t)sizeof *object_records[0],
                                                           GHND);
                            object_records[g_934a] = (REC_70 *)GlobalLock(object_record_handles[g_934a]);
                            object_records[g_934a][n].f_48 = 9;
                            if (subgame_active)
                                object_records[g_934a][n].f_48 = 5;
                            object_records[g_934a][n].hit_sound = 8;
                            object_records[g_934a][n].radar_brush = 4;
                            object_records[g_934a][n].radar_color = 0xc0c0c0;
                            object_records[g_934a][n].on_damage = fn_07_5090;
                            object_records[g_934a][n].f_53 = 0;
                            object_records[g_934a][n].f_54 = 0;
                            object_records[g_934a][n].tether_type = -1;
                            object_records[g_934a][n].frame_gap = (int16_t)(5 << display_size) >> 1;
                            object_records[g_934a][n].src_y = object_records[g_934a][n].frame_gap;
                            object_records[g_934a][n].dissolve_state = 0;
                            object_records[g_934a][n].f_18 = 1;
                            object_live_counts[g_934a] = n + 1;
                        }
                        if (object_records[g_934a][n].f_18) {
                            cnt++;
                            object_records[g_934a][n].mass = 350;
                            object_records[g_934a][n].size = (int16_t)(22 << display_size) >> 1;
                            object_records[g_934a][n].world_size = 0xa8;
                            object_records[g_934a][n].dissolve_state = 0;
                            object_records[g_934a][n].frame_gap = (int16_t)(4 << display_size) >> 1;
                            object_records[g_934a][n].src_y = object_records[g_934a][n].frame_gap;
                            if (display_size == 0 && subgame_active)
                                object_records[g_934a][n].size = (int16_t)(object_records[g_934a][n].size * 2) / 3;
                            if (display_size == 2 && g_0740) {
                                object_records[g_934a][n].frame_gap = 4;
                                object_records[g_934a][n].src_y = 4;
                            }
                            if (display_size == 1 && (g_0740 || subgame_active)) {
                                object_records[g_934a][n].frame_gap = 2;
                                object_records[g_934a][n].src_y = 2;
                            }
                            if (display_size == 0 && (g_0740 || subgame_active)) {
                                object_records[g_934a][n].frame_gap = 1;
                                object_records[g_934a][n].src_y = 1;
                            }
                            object_records[g_934a][n].draw_radar = draw_radar_dot;
                            object_records[g_934a][n].max_damage = 300;
                            if (subgame_active)
                                object_records[g_934a][n].max_damage = 100;
                            object_records[g_934a][n].damage = 0;
                            object_records[g_934a][n].f_2f = 9;
                            switch (cnt) {
                            case 1:
                                d.x = 0;
                                d.y = -10;
                                break;
                            case 2:
                                d.x = 15;
                                d.y = 12;
                                break;
                            case 3:
                                d.x = -15;
                                d.y = 13;
                                break;
                            }
                            object_records[g_934a][n].pos.x = d.x * 8 + object_records[type][idx].pos.x;
                            object_records[g_934a][n].pos.y = d.y * 8 + object_records[type][idx].pos.y;
                            object_records[g_934a][n].f_18 = 0;
                            found = 1;
                        }
                    }
                } while (!found && n < 126);
            }
            return 1;
        }
    }
    object_records[type][idx].damage += amount;
    return 0;
}

#define SC(n) ((n) << display_size >> 1)
/* Steps the g_5a4c effect of each g_9328 object (size from its counter,
 * a 6-point trail in g_5eac) and applies its hit to what it touches
 * [inferred]. */
/* near-match 58%: 7:40c4 (bytes shift; only the first f2f clamp differs: the
 * game keeps &g_1df8[type] in bx, this keeps type * 4) */
void fn_07_40c4(void)
{
    int16_t n;
    int16_t k;
    int16_t j;
    int16_t r;
    int16_t c;
    int16_t e;
    int16_t t;
    int16_t dci = 0;

    for (n = 0; n < object_live_counts[g_9328]; n++) {
        if (g_5a4c[n].f_00 > -1) {
            if (g_5a4c[n].f_00 < 28) {
                e = g_5a4c[n].f_00 / 5;
                c = e * 6 + 10;
                t = e * 3;
            } else if (g_5a4c[n].f_00 < 30) {
                e = 7;
                c = 52;
                t = 21;
            } else
                t = c = e = 0;
            c = SC(c);
            for (k = 5; k > 0; k--) {
                g_5eac[n][k] = g_5eac[n][k - 1];
                g_5eac[n][k + 6] = g_5eac[n][k + 5];
                g_5eac[n][k + 12] = g_5eac[n][k + 11];
            }
            object_records[g_9328][n].pos.x -= t * 8;
            object_records[g_9328][n].pos.y -= t * 8;
            object_records[g_9328][n].screen_pos =
                world_to_screen(object_records[g_9328][n].pos);
            g_5eac[n][0] = object_records[g_9328][n].screen_pos.x;
            g_5eac[n][6] = object_records[g_9328][n].screen_pos.y;
            object_records[g_9328][n].size = g_5eac[n][12] = c;
            object_records[g_9328][n].world_size = c << view_shift;
            object_records[g_9328][n].src_x = SC(g_0b70[e]);
            object_records[g_9328][n].src_y = 0;
            if (object_records[g_9328][n].mass == 120)
                dci = 10;
            else if (object_records[g_9328][n].mass == 200)
                dci = 11;
            draw_object((char)n | g_9328 << 8, 6, surface_dcs[dci], 0);
            object_records[g_9328][n].pos.x += t * 8;
            object_records[g_9328][n].pos.y += t * 8;
            seethrough_begin((char)n | g_9328 << 8, 5);
            PatBlt(main_dc, g_5eac[n][5] - 1, g_5eac[n][11] - 1,
                   g_5eac[n][17] + 2, g_5eac[n][17] + 2, BLACKNESS);
            seethrough_end();
            if ((int16_t)(LO16(view_size) / 2 - g_5eac[n][17]) < g_5eac[n][5]
                && (int16_t)(HI16(view_size) / 2 - g_5eac[n][17]) < g_5eac[n][11]
                && LO16(view_size) / 2 + SC(40) > g_5eac[n][5]
                && HI16(view_size) / 2 + SC(40) > g_5eac[n][11])
                smarts[main_ship].f_156 = now_ms - 1;
            for (j = 0; j < 2; j++) {
                HGDIOBJ old = SelectObject(main_dc, g_5ea8[j]);
                seethrough_begin((char)n | g_9328 << 8, 4 - j);

                PatBlt(main_dc, g_5eac[n][4 - j] - 1, g_5eac[n][10 - j] - 1,
                       g_5eac[n][16 - j] + 2, g_5eac[n][16 - j] + 2, 0xa000c9L);
                seethrough_end();
                SelectObject(main_dc, old);
            }
            VIEW(POINT_u, g_5a4c[n].f_0c, 0) = VIEW(POINT_u, object_records[g_9328][n].vx, 0);
            move_object((char)n | g_9328 << 8, 1);
            if (object_records[g_9328][n].on_screen != 0 || g_9320 == 6) {
                g_943c = n;
                g_943a = g_9328;
                r = find_collision((char)n | g_9328 << 8);
                if (r != -1) {
                    damage_object(g_9328, n, HIBYTE(r), LOBYTE(r),
                               fn_08_546c(r, &object_records[g_9328][n].vx, &object_records[g_9328][n].vy,
                                          object_records[g_9328][n].world_size + 2, object_records[g_9328][n].mass));
                    if (HIBYTE(r) == g_934a) {
                        if (object_records[g_9328][n].mass == 120) {
                            object_records[HIBYTE(r)][LOBYTE(r)].f_2f =
                                min(object_records[HIBYTE(r)][LOBYTE(r)].f_2f + 1, 9);
                            object_records[HIBYTE(r)][LOBYTE(r)].f_6a = now_ms + 5000;
                        } else if (object_records[g_9328][n].mass == 200
                                   && object_records[HIBYTE(r)][LOBYTE(r)].f_2f > 0)
                            object_records[HIBYTE(r)][LOBYTE(r)].f_2f =
                                -(object_records[HIBYTE(r)][LOBYTE(r)].f_2f * 5);
                    }
                    if (HIBYTE(r) == 8 && object_records[HIBYTE(r)][LOBYTE(r)].mass == 3500) {
                        if (object_records[g_9328][n].mass == 120) {
                            object_records[HIBYTE(r)][LOBYTE(r)].f_2f =
                                min(object_records[HIBYTE(r)][LOBYTE(r)].f_2f + 1, 9);
                            object_records[HIBYTE(r)][LOBYTE(r)].f_6a = now_ms + 5000;
                        } else if (object_records[g_9328][n].mass == 200
                                   && object_records[HIBYTE(r)][LOBYTE(r)].f_2f > 0)
                            object_records[HIBYTE(r)][LOBYTE(r)].f_2f =
                                -(object_records[HIBYTE(r)][LOBYTE(r)].f_2f * 5);
                    }
                    if (object_records[HIBYTE(r)][LOBYTE(r)].mass == 160) {
                        if (object_records[g_9328][n].mass == 120) {
                            if (g_57a8[LOBYTE(r)].f_02 == 0) {
                                g_57a8[LOBYTE(r)].f_02 = 2;
                                g_57a8[LOBYTE(r) - 1].f_1f = now_ms + 4000;
                                fn_07_477e(LOBYTE(r));
                            }
                        } else if (object_records[g_9328][n].mass == 200
                                   && g_57a8[LOBYTE(r)].f_02 > 0) {
                            g_57a8[LOBYTE(r)].f_00 = g_57a8[LOBYTE(r)].f_02 = 0;
                            for (j = 0; j < 4; j++)
                                fn_07_5b68(HIBYTE(r), LOBYTE(r), 1);
                        }
                    }
                }
            }
            g_5a4c[n].f_00++;
            if ((int16_t)(g_5a4c[n].f_02 + 4) < g_5a4c[n].f_00) {
                seethrough_begin((char)n | g_9328 << 8, 0);
                if (near_view(object_records[g_9328][n].screen_pos))
                    PatBlt(main_dc, object_records[g_9328][n].screen_pos.x - 1, object_records[g_9328][n].screen_pos.y - 1,
                           54, 54, BLACKNESS);
                for (k = 0; k < 6; k++)
                    PatBlt(main_dc, g_5eac[n][k] - 1, g_5eac[n][k + 6] - 1,
                           object_records[g_9328][n].size + 2, object_records[g_9328][n].size + 2, BLACKNESS);
                seethrough_end();
                g_5a4c[n].f_00 = -1;
                object_records[g_9328][n].f_18 = 1;
                if (subgame_active)
                    fn_18_5350(object_records[g_9328][n].screen_pos.x, object_records[g_9328][n].screen_pos.y);
                trim_live_count(g_9328);
            }
        }
    }
}
