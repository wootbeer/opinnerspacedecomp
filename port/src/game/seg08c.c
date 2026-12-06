/* INSPACE.EXE segment 8 (selector 1038), 8:8256 to the end: a separate
 * source file (inventory/files.tsv file 17; 8:9ab8 far-calls 8:285a).
 * Declarations copied from seg08.c. */
#include "game.h"

                                                                             

/* Old-style definition: 8:9b4e passes a PAIR by value, 8:99ce two ints. */
/* 8:9028 */
void fn_08_9028(int16_t i, int16_t a, int16_t kind, int16_t idx)
{
    if (g_52ec[i].f_18.a == 0xe && (g_52ec[i].f_12 == 0xf
        || (kind == 0xe && g_52ec[i].f_18.b == idx)))
        return;
    if (g_52ec[i].f_18.a == kind && g_52ec[i].f_18.b == idx)
        return;
    if (kind == 2 && g_52ec[idx].f_18.a == g_52ec[i].f_18.a
        && g_52ec[idx].f_18.b == g_52ec[i].f_18.b)
        return;
    if (a == 5) {
        g_52ec[i].f_14 = 0;
        if (g_52ec[i].f_12 <= 5)
            g_52ec[i].f_12 = 5;
        g_52ec[i].f_1c.a = kind;
        g_52ec[i].f_1c.b = idx;
    } else {
        g_52ec[i].f_12 = g_52ec[i].f_12 < a ? a : g_52ec[i].f_12;
        g_52ec[i].f_1c.a = kind;
        g_52ec[i].f_1c.b = idx;
        if (a == 0xf)
            g_52ec[i].f_0a = 0;
    }
}

/* 8:90fa */
void fn_08_90fa(int16_t i)
{
    int16_t k;
    int16_t j;
    int16_t d;
    int16_t dx;
    int16_t dy;

    if (wave_number < 4 || g_9334 < 5 || g_52ec[i].f_1c.a == 12)
        return;
    for (k = g_0594; k < (int16_t)(g_0598 + g_0594); k++) {
        if (gun_shots[k].z[1][5] == -1) {
            for (j = 0; j < 2; j++) {
                gun_shots[k].pos_y[0][j] = gun_shots[k].pos_x[0][j] = -800;
                gun_shot_to_screen(k, j);
            }
            if (smarts[g_52ec[i].f_1c.b].cloaked) {
            } else {
            }
            d = map_distance(&dx, &dy, object_records[2][i].pos,
                           object_records[g_52ec[i].f_1c.a][g_52ec[i].f_1c.b].pos);
            if (d < 0x118 && vector_heading(dx, dy) == object_records[2][i].heading) {
                gun_shots[k].pos_x[0][0] = object_records[2][i].pos.x + 0x30;
                gun_shots[k].pos_y[0][0] = object_records[2][i].pos.y + 0x30;
                gun_shots[k].count = 1;
                gun_shots[k].f_84 = 1;
                gun_shots[k].f_86 = 0;
                gun_shots[k].f_82 = 0;
                gun_shots[k].shooter_type = 2;
                gun_shots[k].shooter_idx = i;
                gun_shots[k].z[1][2] = heading_vectors[object_records[2][i].heading].x * 3;
                gun_shots[k].z[1][3] = heading_vectors[object_records[2][i].heading].y * 3;
                gun_shots[k].z[1][5] = 0;
                gun_shots[k].z[1][4] = 0x28;
                gun_shots[k].f_80 = 0;
                play_sound_at(3, 2, i, 1);
                return;
            }
        }
    }
}

/* 8:92a0 */
void fn_08_92a0(int16_t type, int16_t idx)
{
    int16_t k;
    int16_t j;
    (void)type;

    object_records[2][idx].f_18 = 1;
    play_sound_at(0x16, 2, idx, 1);
    game_score += 400;
    PatBlt(main_dc, object_records[2][idx].screen_pos.x - 1, object_records[2][idx].screen_pos.y - 1,
           object_records[2][idx].size + 2, object_records[2][idx].size + 2, BLACKNESS);
    for (k = 0; k < 4; k++) {
        if (g_1e90[k].f_00 == -1 || g_1e90[k].f_0a <= 5) {
            if (g_1e90[k].f_00 > -1) {
                for (j = 4; j < 45; j++) {
                    if (g_1e90[j].f_00 == -1) {
                        g_1e90[j].f_00 = g_1e90[k].f_00;
                        g_1e90[j].f_02 = g_1e90[k].f_02;
                        g_1e90[j].f_06 = g_1e90[k].f_06;
                        g_1e90[j].f_08 = g_1e90[k].f_08;
                        g_1e90[j].f_10 = g_1e90[k].f_10;
                        g_1e90[j].f_0a = g_1e90[k].f_0a;
                        g_5170[j] = g_5170[k];
                        g_5224[j] = g_5224[k];
                        if (j > g_9434)
                            g_9434 = j;
                        g_1e90[j].f_0c = g_1e90[k].f_0c;
                        g_1e90[j].f_0e = g_1e90[k].f_0e;
                        break;
                    }
                }
            }
            g_1e90[k].f_00 = 1;
            g_1e90[k].f_02 = 0xe;
            g_1e90[k].f_0a = 7;
            g_1e90[k].f_0c = 2;
            if (k > g_9434)
                g_9434 = k;
            g_1e90[k].f_0e = g_52ec[idx].f_12;
            g_9430++;
            if (k > detail_level)
                g_1e90[k].f_04 = 2;
            else
                g_1e90[k].f_04 = 1;
            g_1e90[k].f_06 = 2;
            g_1e90[k].f_08 = idx;
            g_5224[k] = object_records[2][idx].pos;
            g_5170[k] = object_records[2][idx].screen_pos;
            return;
        }
    }
}

/* 8:95f2 */
int16_t fn_08_95f2(int16_t unused, int16_t i, int16_t v)
{
    (void)unused;
    if (v > 0)
        v = v < 0x3c ? 0x3c : v;
    else
        v = -v;
    object_records[2][i].damage += v;
    g_57a0 = now_ms + 500;
    if (object_records[2][i].damage > 0x50)
        g_52ec[i].f_14 = 1;
    g_52ec[i].f_20 = now_ms + 0x15e;
    if (object_records[2][i].damage > (int16_t)((g_9334 + 0x1a) * 5)) {
        fn_08_92a0(2, i);
        return 1;
    }
    return 0;
}

/* 8:9464 */
void fn_08_9464(void)
{
    int16_t i;
    int16_t j;

    if (in_demons_gate != 0 || g_1048 == 0)
        return;
    for (i = 0; i < object_live_counts[0]; i++) {
        if (object_records[0][i].f_18 == 0) {
            for (j = i; j < object_counts[2]; j += object_live_counts[0]) {
                if (object_records[2][j].f_18 != 0) {
                    play_sound_at(0x18, 0, i, 1);
                    VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).l = (int32_t)0xff10ffd0L;
                    object_records[2][j].vx = 0x46;
                    object_records[2][j].vy = -0x82;
                    object_records[2][j].f_18 = 0;
                    object_records[2][j].dissolve_state = 0;
                    g_52ec[j].f_10 = -1;
                    object_records[2][j].damage = 0;
                    g_52ec[j].f_08 = 0;
                    g_52ec[j].f_18.a = 0;
                    g_52ec[j].f_18.b = i;
                    g_52ec[j].f_14 = 0;
                    g_52ec[j].f_1c.a = 0;
                    g_52ec[j].f_1c.b = i;
                    g_52ec[j].f_12 = 0;
                    j = object_counts[2];
                    break;
                }
            }
        }
    }
    trim_live_count(2);
}

/* 8:9564 */
void fn_08_9564(void)
{
    int16_t i;
    int16_t j;

    if (in_demons_gate == 0 && g_1048 != 0) {
        for (i = 0; i < object_live_counts[0]; i++) {
            if (object_records[0][i].f_18 == 0 && object_records[0][i].on_screen != 0) {
                for (j = i; j < object_live_counts[2]; j += object_live_counts[0]) {
                    if (object_records[2][j].f_18 != 0) {
                        play_sound_at(0x17, 0, i, 1);
                        g_914e = 1;
                        return;
                    }
                }
            }
        }
    }
}

/* 8:9ab8 */
void fn_08_9ab8(void)
{
    int16_t i;
    int16_t d;
    int16_t y;
    int16_t x;

    for (i = 0; i < object_live_counts[2]; i++) {
        if (object_records[2][i].f_18 == 0 && g_52ec[i].f_1c.a == 0xc
            && object_records[2][i].on_screen == 0) {
            d = map_distance(&y, &x, object_records[2][i].pos,
                           object_records[12][g_52ec[i].f_1c.b / 2].pos);
            if (d < 0xaa)
                fn_12_2288(2, i);
        }
    }
}

/* 8:99ce */
void fn_08_99ce(int16_t a, int16_t b, int16_t kind, int16_t idx)
{
    int16_t i;
    int16_t k;
    int16_t x;

    if (a == 0 && (kind == 9 || kind == 0xe)) {
        g_57a8[b].f_0a = kind;
        g_57a8[b].f_0b = idx;
    }
    for (i = 0; i < object_live_counts[2]; i++) {
        if (object_records[2][i].f_18 == 0 && (kind == 0xe || kind == 2)) {
            x = idx;
            k = kind;
            if ((k == 0xe || (k == 2 && g_52ec[x].f_12 == 0xf
                 && !(g_52ec[x].f_18.a == g_52ec[i].f_18.a
                      && g_52ec[x].f_18.b == g_52ec[i].f_18.b)))
                && g_52ec[i].f_18.a == a && g_52ec[i].f_18.b == b
                && !(g_52ec[i].f_18.a == k && g_52ec[i].f_18.b == x)
                && g_52ec[i].f_12 != 0xf) {
                fn_08_9028(i, 0xf, k, x);
                break;
            }
        }
    }
}

/* 8:9b4e */
void fn_08_9b4e(void)
{
    int16_t i;

    for (i = 0; i < object_live_counts[2]; i++) {
        if (object_records[2][i].f_18 == 0 && g_52ec[i].f_18.a == 0xe
            && g_52ec[i].f_12 != 0xf) {
            if (smarts[g_52ec[i].f_18.b].f_038 == 1)
                fn_08_9028(i, 10, smarts[g_52ec[i].f_18.b].goal.a, smarts[g_52ec[i].f_18.b].goal.b);
            else
                g_52ec[i].f_12 = 5;
        }
    }
}

/* Set up the 5x5 grid of group a around object (type, idx), with a random
 * motion formula per cell [inferred]. */
/* 8:9694 */
void fn_08_9694(int16_t a, int16_t type, int16_t idx)
{
    int16_t i;
    int16_t j;
    POINT p;

    if (type == 0x1e) {
        p.x = gun_shots[idx].z[1][2];
        p.y = gun_shots[idx].z[1][3];
    } else {
        p.x = object_records[type][idx].vx;
        p.y = object_records[type][idx].vy;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            g_2414[a][i][j].s.x = (j << 4) + g_5224[a].x + 8;
            g_2414[a][i][j].s.y = (i << 4) + g_5224[a].y + 8;
            g_2414[a][i][j].f_0c = (j - 2) * 8 + p.x;
            g_2414[a][i][j].f_0e = (2 - i) * 7 + p.y;
            g_2414[a][i][j].f_10 = (i + 5) * 2 - j * 7;
            g_2414[a][i][j].f_12 = (-1 - j) * 4 + i * 6;
            type = rand() % 32;
            switch (type % 8) {
            case 0:
                g_2414[a][i][j].f_10 = (i + 5) * 2 - j * 7;
                g_2414[a][i][j].f_12 = (-1 - j) * 4 + i * 6;
                break;
            case 1:
                g_2414[a][i][j].f_10 = (2 - j) * 7 + (2 - i) * (i - 2) * 2;
                g_2414[a][i][j].f_12 = (2 - j) * (j - 2) * 4 + (i - 2) * 6;
                break;
            case 2:
                g_2414[a][i][j].f_10 = (2 - j) * 7 + (2 - i) * (i - 2) * 2;
                g_2414[a][i][j].f_12 = (j - 2) * (j - 2) * 4 + (2 - i) * 6;
                break;
            case 3:
                g_2414[a][i][j].f_10 = -(2 - i) * 2 + (2 - j) * (5 - i) * 7;
                g_2414[a][i][j].f_12 = -(2 - i) * (j - 5) * 6 + (j - 2) * 4;
                break;
            case 4:
                g_2414[a][i][j].f_10 = (2 - j) * (i - 2);
                g_2414[a][i][j].f_12 = (j - 2) * (i - 2) * 7 + (2 - j) * (2 - i) * 2;
                break;
            case 5:
                g_2414[a][i][j].f_10 = ((2 - i) * (2 - i) * (i - 2) + j - 2) * 6;
                g_2414[a][i][j].f_12 = (2 - j) * (j - 2) * 2 + (i - 2) * 5;
                break;
            case 6:
                g_2414[a][i][j].f_10 = ((i - 2) * (i - 2) * (2 - i) + (j - 2) * (j - 2) * (j - 2)) * 6;
                g_2414[a][i][j].f_12 = (2 - j) * (j - 2) * 2 + (i - 2) * (i - 2) * i * 7;
                break;
            case 7:
                g_2414[a][i][j].f_10 = j * 7 - i * 3 - 8;
                g_2414[a][i][j].f_12 = (i - 2) * (i - 2) * (i - 2) * 6;
                break;
            }
        }
    }
}

/* Move, steer and draw the type-2 objects (j indexes g_52ec) [inferred]. */
/* 8:8256 */
void fn_08_8256(void)
{
    POINT v;
    POINT pp;
    POINT pt;
    int32_t l1;
    int32_t l2;
    int32_t l3;
    int32_t l4;
    int32_t l5;
    int16_t flag;
    int16_t j;
    int16_t d;
    int16_t t;
    int16_t q;
    int16_t sx;
    int16_t h;
    int16_t w;
    int16_t dx;
    int16_t dy;
    int16_t d2;
    HBRUSH old;
    WORD r;

    w = object_records[2][0].frame_gap;
    h = object_records[2][0].size;
    g_9452 = 0;
    if (g_186c < now_ms) {
        t = (55 - wave_number) * 4;
        g_186c = (t < 110 ? 110 : t) + now_ms;
        g_9452 = 1;
    }
    if (g_1874 >= 4)
        g_1874 = 0;
    else
        g_1874++;
    if (now_ms - 60 > g_579c) {
        g_579c = now_ms;
        g_0b6a += g_0b6c;
        if (g_0b6a > 3 || g_0b6a < 1)
            g_0b6c = -g_0b6c;
    }
    for (j = 0; j < object_live_counts[2]; j++) {
        if ((g_52ec[j].f_18.a == 14 && g_52ec[j].f_18.b == main_ship) || (g_6e38[0].f_1a.b == 2 && j == g_6e38[0].f_1a.a))
            if (now_ms - 2000 > g_1870)
                g_1870 = now_ms;
        if (object_records[2][j].on_screen && g_52ec[j].f_12 != 15 && (uint32_t)g_52ec[j].f_20 < now_ms)
            object_records[2][j].heading = vector_heading(object_records[2][j].vx, object_records[2][j].vy);
        flag = 1;
        if (object_records[2][j].f_18)
            continue;
        if (g_52ec[j].f_12 == 15) {
            if (object_counts[g_52ec[j].f_1c.a] < g_52ec[j].f_1c.b) {
                g_9498++;
                VIEW(int32_t_u, g_52ec[j].f_1c.a, 0) = 0x1000c;
            }
            if (object_records[g_52ec[j].f_1c.a][g_52ec[j].f_1c.b].f_18) {
                g_52ec[j].f_1c.a = 12;
                g_52ec[j].f_1c.b = 1;
            }
            if (g_9452 && (uint32_t)g_52ec[j].f_20 < now_ms) {
                if (g_52ec[j].f_1c.a == 14 && smarts[g_52ec[j].f_1c.b].cloaked) {
                    pt.x = smarts[g_52ec[j].f_1c.b].last_seen_pos.x;
                    pt.y = smarts[g_52ec[j].f_1c.b].last_seen_pos.y;
                } else
                    pt = object_records[g_52ec[j].f_1c.a][g_52ec[j].f_1c.b].pos;
                d = max(4, map_distance(&dx, &dy, object_records[2][j].pos, pt));
                if (d == 0)
                    d = 1;
                if (g_52ec[j].f_0a == 0) {
                    v.x = (int16_t)(dx * -100) / d;
                    v.y = (int16_t)(dy * -100) / d;
                    if (d > 220)
                        g_52ec[j].f_0a = 1;
                } else {
                    v.x = (int16_t)(dx << 3) / (d >> 2);
                    v.y = (int16_t)(dy << 3) / (d >> 2);
                    object_records[2][j].vx += v.x;
                    object_records[2][j].vy += v.y;
                    object_records[2][j].heading = vector_heading(v.x, v.y);
                    if (object_records[2][j].vx > 70)
                        object_records[2][j].vx = 70;
                    if (object_records[2][j].vy > 70)
                        object_records[2][j].vy = 70;
                    if (object_records[2][j].vx < -70)
                        object_records[2][j].vx = -70;
                    if (object_records[2][j].vy < -70)
                        object_records[2][j].vy = -70;
                }
            } else if ((uint32_t)g_52ec[j].f_20 > now_ms) {
                object_records[2][j].heading++;
                if (object_records[2][j].heading > 15)
                    object_records[2][j].heading = 0;
            }
            if (object_records[2][j].on_screen) {
                old = SelectObject(main_dc, g_576c[g_52ec[j].f_12 + g_0b6a]);
                object_records[2][j].src_x = object_records[2][j].heading * (w + h) + w;
                object_records[2][j].src_y = g_52ec[j].f_14 * (w + h) + w;
                draw_object((char)j | 0x200, 3, surface_dcs[0], 1);
                SelectObject(main_dc, old);
                if (g_0b6a == 4 && g_9452)
                    fn_08_90fa(j);
            }
            if (g_0b6a == 4 && g_9452 && g_52ec[j].f_1c.a == 14 && rand() % 6 == 1
                && g_52ec[j].f_18.a == 0
                && object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].f_18 == 0
                && (smarts[g_52ec[j].f_1c.b].goal.a != g_52ec[j].f_18.a
                    || smarts[g_52ec[j].f_1c.b].goal.b != g_52ec[j].f_18.b)) {
                g_52ec[j].f_12 = 10;
                VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x = object_records[2][j].pos.x - object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].pos.x;
                VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y = object_records[2][j].pos.y - object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].pos.y;
            }
            if (g_52ec[j].f_18.a == 14 && object_records[14][g_52ec[j].f_18.b].f_18
                && smarts[g_52ec[j].f_18.b].flag)
                fn_08_9028(j, 15, 12, 1);
            move_object((char)j | 0x200, 1);
            if (object_records[2][j].on_screen) {
                g_943a = 2;
                g_943c = j;
                r = find_collision((char)j | 0x200);
                if (r != 0xffff) {
                    damage_object(2, j, HIBYTE(r), LOBYTE(r),
                               fn_08_546c(r, &object_records[2][j].vx, &object_records[2][j].vy,
                                          object_records[2][j].size + 2, object_records[2][j].mass));
                    if (HIBYTE(r) == 0 && g_57a8[LOBYTE(r)].f_02)
                        damage_object(2, j, HIBYTE(r), LOBYTE(r), 180);
                }
            }
        } else if (flag) {
            if (object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].f_18) {
                g_52ec[j].f_12 = 15;
                VIEW(int32_t_u, g_52ec[j].f_1c.a, 0) = 0x1000c;
            }
            if (g_57a0 && g_57a0 < now_ms) {
                l1 = VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x;
                l2 = VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y;
                l3 = (int16_t)(object_records[2][j].vx - object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].vx);
                l4 = (int16_t)(object_records[2][j].vy - object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].vy);
                l5 = l1 * l4 - l2 * l3;
                if (l5 > 0) {
                    object_records[2][j].vx = -object_records[2][j].vx;
                    object_records[2][j].vy = -object_records[2][j].vy;
                }
            }
            object_records[2][j].pos.x = object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].pos.x + VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x;
            object_records[2][j].pos.y = object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].pos.y + VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y;
            if (object_records[2][j].pos.x < 0)
                object_records[2][j].pos.x += (LO16(map_size)) * 8;
            if (object_records[2][j].pos.x > (int16_t)((LO16(map_size)) * 8))
                object_records[2][j].pos.x -= (LO16(map_size)) * 8;
            if (object_records[2][j].pos.y < 0)
                object_records[2][j].pos.y += HI16(map_size) * 8;
            if (object_records[2][j].pos.y > (int16_t)(HI16(map_size) * 8))
                object_records[2][j].pos.y -= HI16(map_size) * 8;
            if (object_records[2][j].on_screen) {
                old = SelectObject(main_dc, g_576c[g_52ec[j].f_12 + g_0b6a]);
                sx = object_records[2][j].heading * (w + h);
                object_records[2][j].src_x = sx + w;
                object_records[2][j].src_y = g_52ec[j].f_14 * (w + h) + w;
                draw_object((char)j | 0x200, 3, surface_dcs[0], 1);
                SelectObject(main_dc, old);
            }
            g_5794 = object_records[2][j].vx + VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x;
            g_5796 = object_records[2][j].vy + VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y;
            if ((g_1874 == 0 || object_records[2][j].on_screen) && (uint32_t)g_52ec[j].f_20 < now_ms) {
                pp.x = VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x;
                pp.y = VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y;
                l1 = (int16_t)(-pp.x);
                l2 = (int16_t)(-pp.y);
                d = (int16_t)sqrt_step(l1 * l1 + l2 * l2, abs32(l1) + abs32(l2));
                if (object_records[2][j].on_screen == 0) {
                    object_records[2][j].vx += (int16_t)(l1 * g_52ec[j].f_16 * 4 / d);
                    object_records[2][j].vy += (int16_t)(l2 * g_52ec[j].f_16 * 4 / d);
                } else {
                    object_records[2][j].vx += (int16_t)(l1 * g_52ec[j].f_16 / d);
                    object_records[2][j].vy += (int16_t)(l2 * g_52ec[j].f_16 / d);
                }
                pp.x += object_records[2][j].vx;
                pp.y += object_records[2][j].vy;
                if (d < 600 && object_records[2][j].on_screen) {
                    l1 = VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x;
                    l2 = VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y;
                    l3 = (int16_t)(object_records[2][j].vx - object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].vx);
                    l4 = (int16_t)(object_records[2][j].vy - object_records[g_52ec[j].f_18.a][g_52ec[j].f_18.b].vy);
                    l5 = l1 * l3 + l2 * l4;
                    if (l5 < 0) {
                        d = (int16_t)sqrt_step(l1 * l1 + l2 * l2, abs32(l1) + abs32(l2));
                        d2 = (int16_t)sqrt_step(l3 * l3 + l4 * l4, abs32(l3) + abs32(l4));
                        if (d2 == 0)
                            d2 = 1;
                        if (d == 0)
                            d = 1;
                        if (l5 * 100 / ((int32_t)d * d2) < -70) {
                            object_records[2][j].vx = (int16_t)(l2 * 100 / d);
                            object_records[2][j].vy = (int16_t)(l1 * -100 / d);
                        }
                    }
                }
                if (object_records[2][j].vx > 120)
                    object_records[2][j].vx = 120;
                if (object_records[2][j].vy > 120)
                    object_records[2][j].vy = 120;
                if (object_records[2][j].vx < -120)
                    object_records[2][j].vx = -120;
                if (object_records[2][j].vy < -120)
                    object_records[2][j].vy = -120;
            } else if ((uint32_t)g_52ec[j].f_20 > now_ms) {
                object_records[2][j].heading++;
                if (object_records[2][j].heading > 15)
                    object_records[2][j].heading = 0;
            }
            move_object((char)j | 0x200, 1);
            if ((VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x < 0 && object_records[2][j].vx < 0)
                || (VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x > 0 && object_records[2][j].vx > 0))
                g_52ec[j].f_0e = 100;
            else
                g_52ec[j].f_0e = 50;
            if (g_52ec[j].f_12 >= 10) {
                if (g_0b6a == 4 && g_9452)
                    fn_08_90fa(j);
                if (g_0b6a == 4 && g_9452 && wave_number > 4 && g_52ec[j].f_1c.a == 14
                    && smarts[g_52ec[j].f_1c.b].goal.a == g_52ec[j].f_18.a
                    && smarts[g_52ec[j].f_1c.b].goal.b == g_52ec[j].f_18.b
                    && smarts[g_52ec[j].f_1c.b].f_038 == 1) {
                    g_52ec[j].f_12 = 15;
                    g_52ec[j].f_0e = 50;
                }
            }
            if (object_records[2][j].on_screen) {
                g_943a = 2;
                g_943c = j;
                r = find_collision((char)j | 0x200);
                if (r != 0xffff) {
                    q = fn_08_546c(r, &object_records[2][j].vx, &object_records[2][j].vy,
                                   object_records[2][j].size + 2, 55);
                    if (HIBYTE(r) == 0 && g_57a8[LOBYTE(r)].f_02)
                        damage_object(2, j, HIBYTE(r), LOBYTE(r), 180);
                    else if (HIBYTE(r))
                        damage_object(2, j, HIBYTE(r), LOBYTE(r), q);
                }
            }
            VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.x = g_5794;
            VIEW(union {
        int32_t l;
        POINT p;
    }, g_52ec[j].f_00.l, 0).p.y = g_5796;
        }
    }
    if (g_57a0 && g_57a0 < now_ms)
        g_57a0 = 0;
}
