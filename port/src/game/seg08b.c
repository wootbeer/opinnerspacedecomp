/* INSPACE.EXE segment 8 (selector 1038), part compiled with /G2:
 * no 32-bit code from 8:3688 to 8:81f8 [inferred: one source file]. */
#include "game.h"

#define SC(n) ((n) << display_size >> 1)
/* 0xad-byte records; lowest field seen at DS:96ea [inferred]. */

/* 8:6a44 */
void fn_08_6a44(int16_t a)
{

    object_records[g_944c][g_9450].f_1c = 1;
    object_records[g_944c][g_9450].vx = g_52dc.x;
    object_records[g_944c][g_9450].vy = g_52dc.y;
    if (a) {
        if (object_records[g_944c][g_9450].f_54) {
            object_records[g_944c][g_9450].vy = 0;
            object_records[g_944c][g_9450].vx = object_records[g_944c][g_9450].vy;
        }
        damage_object(g_944c, g_9450, g_944a, g_944e, g_9436);
    }
}

/* The original reads the record's word at +4 and drops it; a volatile
 * read reproduces that. */
/* 8:698a */
void fn_08_698a(int16_t a)
{

    object_records[g_944a][g_944e].f_1c = 1;
    object_records[g_944a][g_944e].vx = g_52e0.x;
    object_records[g_944a][g_944e].vy = g_52e0.y;
    if (a) {
        if (object_records[g_944a][g_944e].f_54) {
            object_records[g_944a][g_944e].vy = 0;
            object_records[g_944a][g_944e].vx = object_records[g_944a][g_944e].vy;
        }
        damage_object(g_944a, g_944e, g_944c, g_9450, g_9438);
    }
}

/* Swap two ints. */
/* 8:4d60 */
void swap16(int16_t *a, int16_t *b)
{
    int16_t t;

    t = *a;
    *a = *b;
    *b = t;
}

/* Swap two longs. */
/* 8:4d94 */
void fn_08_4d94(int32_t *a, int32_t *b)
{
    int32_t t;

    t = *a;
    *a = *b;
    *b = t;
}

/* Swap two bytes. */
/* 8:4dde */
void fn_08_4dde(uint8_t *a, uint8_t *b)
{
    int16_t t;

    t = *a;
    *a = *b;
    *b = t;
}

/* 8:7ba8 */
BOOL near_view(POINT pt)
{
    RECT r;

    SetRect(&r, -50, -50, LO16(view_size) + 50, HI16(view_size) + 50);
    return PtInRect(&r, pt);
}

/* Shift a 7-entry history down and record a new entry [inferred]. */
/* 8:81f8 */
void fn_08_81f8(char a, char b)
{
    int16_t i;

    for (i = 6; i >= 0; i--) {
        g_937a[i + 1] = g_937a[i];
        g_938a[i + 1] = g_938a[i];
        g_9392[i + 1] = g_9392[i];
    }
    g_937a[0] = (int16_t)(frame_count / 10);
    g_938a[0] = a;
    g_9392[0] = b;
}

/* Add to the score DS:5078 (capped at 500000) [inferred]. */
/* 8:7be8 */
void fn_08_7be8(int16_t a, int16_t b, int16_t c, int16_t d)
{
    if (a == ship_type && b == main_ship)
        return;
    if (d) {
        g_5078 = g_5078 + g_0b0e[a] > 500000L ? 500000L : g_5078 + g_0b0e[a];
        game_score += g_0b0e[a];
        if (a == ship_type)
            g_5078 += (int16_t)(smarts[b].strength * 2);
        if (a == 8 && object_records[8][b].f_54)
            g_5078 += g_0b0e[a];
    } else {
        g_5078 += (int16_t)(g_0b38[a] * c);
        if (a == 8 && object_records[8][b].mass > 2000)
            g_5078 += (int16_t)(g_0b38[a] * c * 2);
        if (a == ship_type)
            g_5078 += smarts[b].strength / 8;
    }
}

/* 8:7ce0 */
void fn_08_7ce0(int16_t a, int16_t b, int16_t c, int16_t d)
{
    int16_t i;
    int16_t n;

    n = 0;
    for (i = 0; i < 8; i++) {
        if (g_938a[i] == a && g_9392[i] == b) {
            if (g_937a[i] == 0)
                n++;
            if (frame_count / 10 - g_937a[i] < 20)
                n += 3;
        }
    }
    if (n > 6)
        fn_08_7be8(a, b, c, d);
}

/* 8:804a */
void fn_08_804a(int16_t a, int16_t b, int16_t c)
{
    int16_t k;
    int16_t j;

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
            g_1e90[k].f_02 = min(b / 630 + 2, 14);
            g_1e90[k].f_0a = 7;
            g_1e90[k].f_0c = 2;
            if (k > g_9434)
                g_9434 = k;
            if (gun_shots[a].shooter_type == ship_type && smarts[gun_shots[a].shooter_idx].f_0e3)
                g_1e90[k].f_0e = 10;
            else
                g_1e90[k].f_0e = 15;
            g_9430++;
            g_1e90[k].f_04 = 2;
            g_1e90[k].f_06 = 0x1e;
            g_1e90[k].f_08 = a;
            g_5224[k].x = gun_shots[a].pos_x[c][0];
            g_5224[k].y = gun_shots[a].pos_y[c][0];
            g_5170[k].x = gun_shots[a].x[c][0];
            g_5170[k].y = gun_shots[a].y[c][0];
            return;
        }
    }
}

/* Collect the objects inside the view rectangles into the draw list
 * DS:507c/50e0 [inferred]. */
/* 8:4e14 */
void fn_08_4e14(void)
{
    int16_t t;
    int16_t i;
    int16_t r;
    int16_t found;
    int16_t mode;

    mode = 1;
    if (subgame_active == 0) {
        if (g_9e49 > 6 || g_9e49 < 3)
            mode = 0;
        for (t = g_9326; t <= ship_type; t++) {
            if (mode == 0 || t != 7) {
                if (t == 14 && mode)
                    mode = 2;
                for (i = 0; i < object_live_counts[t]; i++) {
                    if (object_records[t][i].f_18 == 0 && object_records[t][i].mass != 0
                        && (t != 8 || g_3d50[i].f_30 != 4)
                        && (mode < 2 || i != ambulance_ship)) {
                        for (r = found = 0; r < g_9158; r++) {
                            if (PtInRect(&g_23e0[r], object_records[t][i].pos)) {
                                object_records[t][i].f_1c = 0;
                                g_507c[g_9146] = t;
                                g_50e0[g_9146] = i;
                                g_9146++;
                                found = 1;
                                break;
                            }
                        }
                        if (found) {
                            object_records[t][i].on_screen = 1;
                        } else if (object_records[t][i].on_screen <= 0) {
                            object_records[t][i].on_screen = 0;
                            object_records[t][i].screen_pos.x = -1000;
                            object_records[t][i].screen_pos.y = -1000;
                        } else {
                            object_records[t][i].on_screen = -1;
                        }
                    }
                }
            }
        }
    } else {
        for (t = g_9326; t <= ship_type; t++) {
            for (i = 0; i < object_live_counts[t]; i++) {
                object_records[t][i].f_1c = 0;
                g_507c[g_9146] = t;
                g_50e0[g_9146] = i;
                g_9146++;
                object_records[t][i].on_screen = 1;
            }
        }
    }
    if (rand() % 9 == 0) {
        for (t = 0; t < g_9146; t++) {
            if (object_records[(int)g_507c[t]][(int)g_50e0[t]].f_50 && g_507c[t] != ship_type) {
                for (i = 0; i < g_9146; i++) {
                    if (object_records[(int)g_507c[i]][(int)g_50e0[i]].f_18 == 0 && i != t) {
                        fn_11_9fdc(g_507c[t], g_50e0[t]);
                        break;
                    }
                }
            }
        }
    }
}

/* Bounce of two round bodies of sizes a and b at positions *p1/ *p2 and
 * *p3/ *p4 with velocities (*p5 - *p7)... [inferred]; returns 0 when they
 * move apart too fast, else nothing defined (no return, as in the
 * original). */
/* The ratio goes through the dead local u14: that keeps the dot product
 * evaluated before the divisor. */
/* 8:7d70 */
int16_t fn_08_7d70(int16_t *p8, int16_t *p7, int16_t *p6, int16_t *p5,
                          int16_t *p4, int16_t *p3, int16_t *p2, int16_t *p1,
                          int16_t b, int16_t a)
{
    int16_t dx;
    int16_t dy;
    int16_t sum;
    int16_t vx;
    int16_t vy;
    int16_t c;
    int16_t d1;
    int16_t d2;
    int16_t u14;
    int16_t ux;
    int16_t uy;
    int16_t k;
    int16_t r2;
    int16_t r1;
    int32_t l;

    dx = b / 2 - a / 2 - *p2 + *p4;
    dy = b / 2 - a / 2 - *p1 + *p3;
    sum = a / 2 + b / 2;
    vx = *p8 - *p6;
    vy = *p7 - *p5;
    d1 = approx_hypot(dx, dy);
    if (d1 == 0)
        d1 = 1;
    if (abs_int16(vx) < 10 && abs_int16(vy) < 10) {
        *p8 = *p6 - (int16_t)(dx * 15) / d1;
        *p7 = *p5 - (int16_t)(dy * 15) / d1;
        vx = *p8 - *p6;
        vy = *p7 - *p5;
    }
    d2 = approx_hypot(vx, vy);
    if (d2 == 0)
        d2 = 1;
    l = (int32_t)vx * dx + (int32_t)vy * dy;
    if ((u14 = (int16_t)(l * 100 / ((int32_t)d2 * d1))) > 15)
        return 0;
    c = sum;
    ux = (int16_t)(vx * 100) / d2;
    uy = (int16_t)(vy * 100) / d2;
    if (vy > 0)
        r1 = (int16_t)((b / 2 - a / 2 - *p1 + *p3 + c) * 100)
            / (1 > abs_int16(uy) ? 1 : abs_int16(uy));
    else
        r1 = (int16_t)((a / 2 - b / 2 - *p3 + *p1 + c) * 100)
            / (1 > abs_int16(uy) ? 1 : abs_int16(uy));
    if (vx > 0)
        r2 = (int16_t)((b / 2 - a / 2 - *p2 + *p4 + c) * 100)
            / (1 > abs_int16(ux) ? 1 : abs_int16(ux));
    else
        r2 = (int16_t)((a / 2 - b / 2 - *p4 + *p2 + c) * 100)
            / (1 > abs_int16(ux) ? 1 : abs_int16(ux));
    k = abs_int16(r1) > abs_int16(r2) ? r2 : r1;
    /* dead stores: only their loads remain */
    l = (int32_t)b - (int32_t)a;
    u14 = *p3;
    *p4 += (int16_t)(k * ux) / -100;
    *p3 += (int16_t)(k * uy) / -100;
    return 0;
}

/* Blast wave of particle j: push and damage every object near it
 * [inferred]. */
/* 8:5ab0 */
void fn_08_5ab0(int16_t j)
{
    int16_t kind;
    int16_t st;
    int16_t si_;
    int16_t t;
    int16_t i;
    int16_t d;
    int16_t dy;
    int16_t dx;
    int16_t f;
    int32_t vx;
    int32_t vy;
    int32_t s;
    POINT pos;

    st = g_1e90[j].f_06;
    si_ = g_1e90[j].f_08;
    kind = g_1e90[j].f_0a;
    pos.x = g_5224[j].x;
    pos.y = g_5224[j].y;
    if (g_1318 > 6)
        return;
    for (t = g_9326; t <= ship_type; t++) {
        for (i = 0; i < object_live_counts[t]; i++) {
            if (object_records[t][i].f_18 == 0 && object_records[t][i].mass != 0
                && !(t == ship_type && i == ambulance_ship && object_records[t][i].on_screen == 0)
                && !(kind == -250 && t == st && i == si_)) {
                d = map_distance(&dy, &dx, pos, object_records[t][i].pos);
                d = (int16_t)(d * 2) >> display_size;
                dy = (int16_t)(dy * 2) >> display_size;
                dx = (int16_t)(dx * 2) >> display_size;
                if (subgame_active && game_state == 6) {
                    d <<= 1;
                    dy <<= 1;
                    dx <<= 1;
                }
                if (d < 100)
                    d = 100;
                if ((int16_t)((min(object_records[st][si_].f_48, 7) + 8) * 15) > d && d != 0) {
                    f = (int16_t)(object_records[st][si_].f_48 * 600) / d;
                    f = (int16_t)(f * 15) / (1 > (int16_t)sqrt_step((int32_t)object_records[t][i].mass, 25L) ? 1
                                  : (int16_t)sqrt_step((int32_t)object_records[t][i].mass, 25L));
                    if (t == 2)
                        f *= 3;
                    object_records[t][i].f_2f += 2;
                    if (d < 150)
                        object_records[t][i].f_2f += 2;
                    if (object_records[t][i].f_2f > 9)
                        object_records[t][i].f_2f = 9;
                    g_943a = st;
                    g_943c = si_;
                    g_0b0c = 1;
                    if (g_1e90[j].f_00 != 0)
                        g_0b0c = 0;
                    damage_object(t, i, st, si_, -f);
                    g_0b0c = 1;
                    s = (int16_t)(object_records[st][si_].f_48 * 250) / (d / 10) / ((int16_t)(object_records[t][i].mass + 100) / 100);
                    vx = s * dy / d;
                    vy = s * dx / d;
                    object_records[t][i].vx += vx;
                    object_records[t][i].vy += vy;
                }
            }
        }
    }
}

/* Collision test of objects a and b, each (type << 8) | index [inferred]:
 * 0 if they cannot or do not touch, else sets up the collision globals
 * and returns 1. The SetRect sits inside the || chain. flag is
 * uninitialised unless one of the four tests sets it (as in the
 * original). */
/* 8:6afa */
int16_t fn_08_6afa(WORD a, WORD b)
{
    int16_t flag;
    int16_t t1;
    int16_t i1;
    int16_t t2;
    int16_t i2;

    t1 = HIBYTE(a);
    i1 = LOBYTE(a);
    t2 = HIBYTE(b);
    i2 = LOBYTE(b);
    if (object_records[t1][i1].f_54 != 0 && object_records[t2][i2].f_54 != 0)
        return 0;
    if (object_records[t1][i1].f_18 != 0 || !PtInRect(&g_5148, object_records[t1][i1].screen_pos)
        || (SetRect((RECT *)&g_5150, object_records[t1][i1].screen_pos.x, object_records[t1][i1].screen_pos.y,
                object_records[t1][i1].screen_pos.x + object_records[t1][i1].size,
                object_records[t1][i1].screen_pos.y + object_records[t1][i1].size), 0)
        || !IntersectRect((RECT *)&g_5158, &g_5160, &g_5150)
        || (t1 == 10 && object_records[t1][i1].tether_type == t2 && object_records[t1][i1].tether_idx == i2))
        return 0;
    if (t2 == 10 && object_records[t2][i2].tether_type == t1 && object_records[t2][i2].tether_idx == i1)
        return 0;
    if (object_records[t1][i1].dissolve_state != 0 && (t1 != ship_type || smarts[i1].system_pct[4] != 2))
        return 0;
    if (object_records[t2][i2].dissolve_state != 0 && (t2 != ship_type || smarts[i2].system_pct[4] != 2))
        return 0;
    if (t1 == 6 && g_6670[i1 + 4].r.right < 10 && g_6670[i1 + 4].r.left == t2 && g_6670[i1 + 4].r.top == i2)
        return 0;
    if (t2 == 6 && g_6670[i2 + 4].r.right < 10 && g_6670[i2 + 4].r.left == t1 && g_6670[i2 + 4].r.top == i1)
        return 0;
    if ((t2 == 7 || t1 == 7) && g_9e49 == 1)
        g_9e49 = 0;
    object_records[t1][i1].f_1c = 1;
    object_records[t2][i2].f_1c = object_records[t1][i1].f_1c;
    if (t1 == ship_type && i1 == main_ship)
        flag = 1;
    if (t2 == ship_type && i2 == main_ship)
        flag = 0;
    if (object_records[t1][i1].f_54 != 0)
        flag = 1;
    if (object_records[t2][i2].f_54 != 0)
        flag = 0;
    if (flag) {
        g_52e0.x = object_records[t1][i1].vx;
        g_52e0.y = object_records[t1][i1].vy;
        if (object_records[t1][i1].on_screen)
            g_52e4 = object_records[t1][i1].screen_pos;
        else
            g_52e4 = world_to_screen(object_records[t1][i1].pos);
        g_944c = t2;
        g_9450 = i2;
        g_944a = t1;
        g_944e = i1;
        if (subgame_active == 0) {
            object_sizes[1] = object_records[t2][i2].world_size + 2;
            object_sizes[0] = object_records[t1][i1].world_size + 2;
        } else {
            object_sizes[1] = object_records[t2][i2].size;
            object_sizes[0] = object_records[t1][i1].size;
        }
        object_masses[0] = object_records[t1][i1].mass;
    } else {
        g_52dc.x = object_records[t1][i1].vx;
        g_52dc.y = object_records[t1][i1].vy;
        if (object_records[t1][i1].on_screen)
            g_52e8 = object_records[t1][i1].screen_pos;
        else
            g_52e8 = world_to_screen(object_records[t1][i1].pos);
        g_944c = t1;
        g_9450 = i1;
        g_944a = t2;
        g_944e = i2;
        if (subgame_active == 0) {
            object_sizes[1] = object_records[t1][i1].world_size + 2;
            object_sizes[0] = object_records[t2][i2].world_size + 2;
        } else {
            object_sizes[1] = object_records[t1][i1].size;
            object_sizes[0] = object_records[t2][i2].size;
        }
        object_masses[1] = object_records[t1][i1].mass;
    }
    return 1;
}

/* Find an object that collides with r ((type << 8) | index) [inferred]:
 * returns its reference, 0x1000 for the sub-game border, or -1. */
/* 8:50aa */
int16_t find_collision(WORD r)
{
    int16_t i;
    int16_t t;
    int16_t idx;
    WORD res;

    t = HIBYTE(r);
    idx = LOBYTE(r);
    if (object_records[t][idx].f_1c == 0) {
        if (g_9320 == 6 && object_records[t][idx].on_screen == 0 && detail_level > 1) {
            object_records[t][idx].screen_pos = world_to_screen(object_records[t][idx].pos);
            SetRect((RECT *)&g_5160, object_records[t][idx].screen_pos.x, object_records[t][idx].screen_pos.y,
                object_records[t][idx].screen_pos.x + object_records[t][idx].size,
                object_records[t][idx].screen_pos.y + object_records[t][idx].size);
            SetRect((RECT *)&g_5148, object_records[t][idx].screen_pos.x - SC(70), object_records[t][idx].screen_pos.y - SC(70),
                object_records[t][idx].screen_pos.x + object_records[t][idx].size + SC(15),
                object_records[t][idx].screen_pos.y + object_records[t][idx].size + SC(15));
            for (i = 0; i <= last_smart; i++) {
                if (object_records[14][i].on_screen == 0 && object_records[14][i].f_18 == 0
                    && (t != 14 || idx != i)) {
                    object_records[14][i].screen_pos = world_to_screen(object_records[14][i].pos);
                    res = (char)i | 0xe00;
                    if (fn_08_6afa(res, r))
                        return res;
                }
            }
        } else {
            SetRect((RECT *)&g_5160, object_records[t][idx].screen_pos.x, object_records[t][idx].screen_pos.y,
                object_records[t][idx].screen_pos.x + object_records[t][idx].size,
                object_records[t][idx].screen_pos.y + object_records[t][idx].size);
            SetRect((RECT *)&g_5148, object_records[t][idx].screen_pos.x - SC(70), object_records[t][idx].screen_pos.y - SC(70),
                object_records[t][idx].screen_pos.x + object_records[t][idx].size + SC(15),
                object_records[t][idx].screen_pos.y + object_records[t][idx].size + SC(15));
            for (i = 0; i < g_9146; i++) {
                if (!(g_507c[i] < t || (g_507c[i] <= t && g_50e0[i] == idx))) {
                    if (object_records[(int)g_507c[i]][(int)g_50e0[i]].f_1c == 0) {
                        res = g_50e0[i] | g_507c[i] << 8;
                        if (fn_08_6afa(res, r))
                            return res;
                    }
                }
            }
        }
    }
    if (subgame_active != 0) {
        int16_t flag;

        flag = 0;
        if (object_records[t][idx].screen_pos.x <= g_88c4.x) {
            object_records[16]->screen_pos.x = g_88c4.x - object_records[t][idx].size;
            object_records[16]->screen_pos.y = object_records[t][idx].screen_pos.y + g_88c4.y;
            flag = 1;
        } else if ((int16_t)(g_88c4.x - object_records[t][idx].size + g_88c0.x) < object_records[t][idx].screen_pos.x) {
            object_records[16]->screen_pos.x = g_88c4.x + g_88c0.x;
            object_records[16]->screen_pos.y = object_records[t][idx].screen_pos.y + g_88c4.y;
            flag = 1;
        } else if (object_records[t][idx].screen_pos.y <= g_88c4.y) {
            object_records[16]->screen_pos.y = g_88c4.y - object_records[t][idx].size;
            object_records[16]->screen_pos.x = object_records[t][idx].screen_pos.x + g_88c4.x;
            flag = 1;
        } else if ((int16_t)(g_88c4.y - object_records[t][idx].size + g_88c0.y) < object_records[t][idx].screen_pos.y) {
            object_records[16]->screen_pos.y = g_88c4.y + g_88c0.y;
            object_records[16]->screen_pos.x = object_records[t][idx].screen_pos.x + g_88c4.x;
            flag = 1;
        } else {
            fn_18_2c1e(t, idx);
        }
        if (flag != 0) {
            g_52e0.x = 0;
            g_52e0.y = 0;
            g_52e4 = object_records[16]->screen_pos;
            g_944c = t;
            g_9450 = idx;
            g_944a = 16;
            g_944e = 0;
            object_sizes[1] = object_records[t][idx].size;
            object_sizes[0] = object_records[t][idx].size;
            object_masses[0] = 20000;
            return res = 0x1000;
        }
    }
    return -1;
}

/* Collision test of shot group n [inferred]: 2 when it hits an object or
 * a wall rect, 1 when it bounces off the sub-game border, else 0. k is
 * passed to fn_08_6f3c before it is set (as in the original). */
/* near-match 74%: 8:3688 (the original keeps g_1e38, n * 0x94 and the
 * x0/y0 addresses as CSEs across the fn_10_7dd4 call and stores g_943c
 * before the constants; here they are recomputed) */
int16_t fn_08_3688(int16_t n)
{
    int16_t i;
    int16_t j;
    int16_t k = 0;
    int16_t res;

    for (j = 0; j < gun_shots[n].count; j++) {
        g_5168[j].x = gun_shots[n].pos_x[j][0];
        g_5168[j].y = gun_shots[n].pos_y[j][0];
        g_5168[j] = world_to_screen(g_5168[j]);
    }
    for (i = 0; i < g_9146; i++) {
        if (g_507c[i] != g_9328) {
            res = fn_08_6f3c(g_507c[i], g_50e0[i], n, k);
            if (res == 2)
                return 2;
            if (res == 1)
                return 1;
        }
    }
    if (gun_shots[n].shooter_type == 14
        && object_records[smarts[gun_shots[n].shooter_idx].goal.a][smarts[gun_shots[n].shooter_idx].goal.b].on_screen == 0) {
        res = fn_08_6f3c(smarts[gun_shots[n].shooter_idx].goal.a, smarts[gun_shots[n].shooter_idx].goal.b, n, k);
        if (res == 2)
            return 2;
        if (res == 1)
            return 1;
    }
    for (j = 0; j < gun_shots[n].count; j++) {
        g_5168[j].x = gun_shots[n].pos_x[j][0];
        g_5168[j].y = gun_shots[n].pos_y[j][0];
    }
    for (i = 0; i < g_9318; i++) {
        RECT r;

        SetRect(&r, g_6670[i].r.left, g_6670[i].r.top - 5, g_6670[i].r.right, g_6670[i].r.bottom + 5);
        if (PtInRect(&r, g_5168[0]))
            return 2;
        if (PtInRect(&r, g_5168[1]))
            return 2;
    }
    if (subgame_active != 0) {
        int16_t flag;
        int16_t ok;
        int16_t a28;
        int16_t a2a;

        j = flag = 0;
        for (; j < gun_shots[n].count; j++) {
            if (gun_shots[n].x[j][0] <= g_88c4.x) {
                object_records[16]->screen_pos.x = g_88c4.x - 30;
                object_records[16]->screen_pos.y = gun_shots[n].y[j][0] + g_88c4.y - 15;
                flag = 1;
            } else if ((int16_t)(g_88c4.x + g_88c0.x - 2) < gun_shots[n].x[j][0]) {
                object_records[16]->screen_pos.x = g_88c4.x + g_88c0.x;
                object_records[16]->screen_pos.y = gun_shots[n].y[j][0] + g_88c4.y - 15;
                flag = 1;
            } else if (gun_shots[n].y[j][0] <= g_88c4.y) {
                object_records[16]->screen_pos.y = g_88c4.y - 30;
                object_records[16]->screen_pos.x = gun_shots[n].x[j][0] + g_88c4.x - 15;
                flag = 1;
            } else if ((int16_t)(g_88c4.y + g_88c0.y - 2) < gun_shots[n].y[j][0]) {
                object_records[16]->screen_pos.y = g_88c4.y + g_88c0.y;
                object_records[16]->screen_pos.x = gun_shots[n].x[j][0] + g_88c4.x - 15;
                flag = 1;
            } else if (fn_18_2c1e(30, n) == 2) {
                return 2;
            }
            if (flag != 0) {
                k = 14 - (int16_t)(gun_shots[n].z[1][5] * 14) / gun_shots[n].z[1][4];
                if (gun_shots[n].z[1][5] < 20)
                    k = 23;
                if (gun_shots[n].shooter_type == ship_type
                    && (gun_shots[n].shooter_idx == main_ship
                        || (ship_classes[smarts[gun_shots[n].shooter_idx].cls].team == 7
                            && smarts[gun_shots[n].shooter_idx].enemy_attitude == 0)))
                    k <<= 1;
                if (gun_shots[n].shooter_type == ship_type)
                    k = (int16_t)(ship_classes[smarts[gun_shots[n].shooter_idx].cls].mass * k) / 250;
                g_943c = n;
                g_944a = 16;
                g_944e = 0;
                g_9450 = n;
                a2a = gun_shots[n].z[1][2] * 5;
                a28 = gun_shots[n].z[1][3] * 5;
                ok = collide_round(&a2a, &a28, &object_records[16]->vx, &object_records[16]->vy,
                    &gun_shots[n].x[j][0], &gun_shots[n].y[j][0], &object_records[16]->screen_pos.x, &object_records[16]->screen_pos.y,
                    2, g_944c = g_943a = 30, k, 20000, (int16_t *)&g_9436, (int16_t *)&g_9438);
                if (ok == 0)
                    break;
                play_sound_at(0x11, 30, n, 2);
                gun_shots[n].z[1][2] = a2a / 5;
                gun_shots[n].z[1][3] = a28 / 5;
                gun_shots[n].pos_x[j][0] = (int16_t)(gun_shots[n].x[j][0] * g_88cc / g_88c0.x);
                gun_shots[n].pos_y[j][0] = (int16_t)(gun_shots[n].y[j][0] * g_88cc / g_88c0.x);
                if (detail_level >= 2 && (int16_t)(k * g_9436) > 600)
                    fn_08_804a(n, k * g_9436, j);
                return 1;
            }
        }
    }
    return 0;
}

/* Move and draw shot group n one step (s: speed factor) [inferred];
 * returns 1 while the group is alive. w is read uninitialised when the
 * group was already finished (as in the original). */
/* 8:3aec */
int16_t fn_08_3aec(int16_t n, int16_t s)
{
    int16_t sz;
    int16_t w = 0;
    int16_t m;
    int16_t j;
    int16_t v;
    int16_t res;

    if (gun_shots[n].z[1][5] >= 0 && gun_shots[n].z[1][4] > gun_shots[n].z[1][5]) {
        sz = ((int16_t)(detail_level + 1) >> 1) + 3;
        if (subgame_active != 0) {
            w = display_size + 1;
            fn_18_4dc4(n);
        } else
            w = SC(2);
        gun_shot_to_screen(n, 0);
        res = fn_08_3688(n);
        if (res != 0 && gun_shots[n].shooter_type == ship_type && gun_shots[n].shooter_idx == main_ship)
            gun_shots[n].f_7e++;
        if (res == 2) {
            gun_shots[n].z[1][5] = -1;
            for (m = sz; m > -1; m--)
                for (j = 0; j < gun_shots[n].count; j++)
                    if (VIEWP(int16_t_u *, gun_shots[n].f_84, 0)[j] != 0)
                        PatBlt(main_dc, gun_shots[n].x[j][m], gun_shots[n].y[j][m], w, w,
                               BLACKNESS);
            return 1;
        }
        if ((res == 1 || (uint32_t)gun_shots[n].f_90 == g_05cc) && g_05cc != 0) {
            if ((uint32_t)gun_shots[n].f_90 == g_05cc) {
                play_sound_at(0x11, 0x1e, n, 2);
                gun_shots[n].z[1][2] = gun_shots[n].f_88;
                gun_shots[n].z[1][3] = gun_shots[n].f_8a;
                gun_shots[n].pos_x[0][0] += gun_shots[n].z[1][2];
                gun_shots[n].pos_y[0][0] += gun_shots[n].z[1][3];
            }
            if (g_9320 == 6)
                fn_11_5626(n);
        }
        v = (int16_t)(gun_shots[n].z[1][5] * 8) / gun_shots[n].z[1][4];
        if (gun_shots[n].shooter_type == ship_type)
            SelectObject(main_dc, g_3b4c[v + smarts[gun_shots[n].shooter_idx].f_0e3 * 10]);
        else
            SelectObject(main_dc, g_3b4c[v + 10]);
        for (j = 0; j < gun_shots[n].count; j++) {
            if (VIEWP(int16_t_u *, gun_shots[n].f_84, 0)[j] != 0) {
                gun_shots[n].x[j][0] += (int16_t)(object_records[gun_shots[n].shooter_type][gun_shots[n].shooter_idx].vx * s) / -50;
                gun_shots[n].y[j][0] += (int16_t)(object_records[gun_shots[n].shooter_type][gun_shots[n].shooter_idx].vy * s) / -50;
                if ((gun_shots[n].x[j][0] > 0 && gun_shots[n].x[j][0] < LO16(view_size)
                    && gun_shots[n].y[j][0] > 0 && gun_shots[n].y[j][0] < HI16(view_size))
                    || subgame_active != 0)
                    PatBlt(main_dc, gun_shots[n].x[j][0], gun_shots[n].y[j][0], w, w, PATCOPY);
            }
        }
        if (gun_shots[n].x[0][3] != -100)
            for (j = 0; j < gun_shots[n].count; j++)
                if (VIEWP(int16_t_u *, gun_shots[n].f_84, 0)[j] != 0)
                    PatBlt(main_dc, gun_shots[n].x[j][sz], gun_shots[n].y[j][sz], w, w,
                           BLACKNESS);
        gun_shots[n].z[1][5]++;
        for (m = sz; m > 0; m--)
            for (j = 0; j < gun_shots[n].count; j++) {
                gun_shots[n].x[j][m] = gun_shots[n].x[j][m - 1];
                gun_shots[n].y[j][m] = gun_shots[n].y[j][m - 1];
            }
        for (j = 0; j < gun_shots[n].count; j++) {
            if (VIEWP(int16_t_u *, gun_shots[n].f_84, 0)[j] != 0) {
                gun_shots[n].pos_x[j][0] += gun_shots[n].z[1][2];
                if (subgame_active == 0) {
                    if (gun_shots[n].pos_x[j][0] > (int16_t)(LO16(map_size) * 8))
                        gun_shots[n].pos_x[j][0] = 0;
                    if (gun_shots[n].pos_x[j][0] < 0)
                        gun_shots[n].pos_x[j][0] = LO16(map_size) * 8;
                }
                gun_shots[n].pos_y[j][0] += gun_shots[n].z[1][3];
                if (subgame_active == 0) {
                    if (gun_shots[n].pos_y[j][0] > (int16_t)(HI16(map_size) * 8))
                        gun_shots[n].pos_y[j][0] = 0;
                    if (gun_shots[n].pos_y[j][0] < 0)
                        gun_shots[n].pos_y[j][0] = HI16(map_size) * 8;
                }
            }
        }
        v = gun_shots[n].z[1][5] & 0xf;
        if (v == 0xf && gun_shots[n].count == 2) {
            gun_shots[n].pos_x[0][0] += gun_shots[n].z[0][4] >> 2;
            gun_shots[n].pos_x[1][0] -= gun_shots[n].z[0][4] >> 2;
            gun_shots[n].pos_y[0][0] += gun_shots[n].z[0][5] >> 2;
            gun_shots[n].pos_y[1][0] -= gun_shots[n].z[0][5] >> 2;
        }
    }
    if (gun_shots[n].z[1][4] <= gun_shots[n].z[1][5]) {
        gun_shots[n].z[1][5] = -1;
        for (m = 5; m > -1; m--)
            for (j = 0; j < gun_shots[n].count; j++)
                PatBlt(main_dc, gun_shots[n].x[j][m], gun_shots[n].y[j][m], w, w, BLACKNESS);
    }
    if (gun_shots[n].z[1][5] != -1 || g_9136 != 0)
        return 1;
    return 0;
}

/* Step explosion/effect i of the g_1e90 table [inferred]. */
/* 8:3fbe */
void fn_08_3fbe(int16_t i)
{
    int16_t a;
    int16_t b;
    int16_t sz;
    int16_t m;
    int16_t w;
    int16_t t;
    int16_t k;
    int16_t v;
    POINT p;
    int16_t found;

    if (g_1e90[i].f_00 >= 0 && g_1e90[i].f_02 >= g_1e90[i].f_00) {
        if (g_1e90[i].f_0a == 1 || g_1e90[i].f_0a < 0) {
            if ((DWORD)g_1e90[i].f_10 > now_ms)
                return;
            if (g_1e90[i].f_00 == 1) {
                g_5144 = g_5224[i];
                play_sound_at(0x45, 0, 0, 3);
            }
        }
        if (g_1e90[i].f_0a <= 5) {
            m = g_1e90[i].f_00 - 1;
            sz = SC(m * 6 + 10);
            if ((int16_t)(g_1e90[i].f_02 - 1) <= g_1e90[i].f_00) {
                if (g_1e90[i].f_0a != -250) {
                    PatBlt(main_dc, g_5170[i].x - SC(26), g_5170[i].y - SC(26), SC(52), SC(52),
                           BLACKNESS);
                    if (object_records[ship_type][main_ship].f_18 == 0 && g_951a == 0 && smarts[main_ship].flag != 0)
                        fn_07_1208();
                    if (g_1e90[i].f_06 == ship_type && object_records[ship_type][g_1e90[i].f_08].f_18 == 0
                        && g_1e90[i].f_0a != 1)
                        play_sound_at(0x6a, ship_type, g_1e90[i].f_08, 1);
                    if (g_1e90[i].f_0a != 1) {
                        t = g_1e90[i].f_06;
                        k = g_1e90[i].f_08;
                        p = world_to_screen(object_records[t][k].pos);
                        w = object_records[t][k].size;
                        PatBlt(main_dc, p.x, p.y, w, w, BLACKNESS);
                    }
                }
            } else {
                if (g_1e90[i].f_0a > -1 && near_view(g_5170[i])) {
                    DWORD rop;

                    rop = SRCCOPY;
                    BitBlt(main_dc, g_5170[i].x - (sz >> 1), g_5170[i].y - (sz >> 1), sz, sz,
                           g_39fc, SC(g_0b70[min(m, 7)]), 0, rop);
                }
                if (g_1e90[i].f_00 % 6 == 0 && g_1e90[i].f_0a != 1)
                    fn_08_5ab0(i);
            }
        } else {
            if (g_1e90[i].f_00 == 1) {
                if (g_1e90[i].f_0a == 6)
                    fn_07_342e(i, g_1e90[i].f_06, g_1e90[i].f_08);
                else
                    fn_08_9694(i, g_1e90[i].f_06, g_1e90[i].f_08);
                if (g_1e90[i].f_06 <= ship_type)
                    PatBlt(main_dc, object_records[g_1e90[i].f_06][g_1e90[i].f_08].screen_pos.x,
                           object_records[g_1e90[i].f_06][g_1e90[i].f_08].screen_pos.y,
                           object_records[g_1e90[i].f_06][g_1e90[i].f_08].size,
                           object_records[g_1e90[i].f_06][g_1e90[i].f_08].size, BLACKNESS);
            }
            if (g_1e90[i].f_00 == 5 && g_1e90[i].f_0a == 6)
                fn_08_5ab0(i);
            for (a = 0; a < 5; a += g_1e90[i].f_04) {
                for (b = 0; b < 5; b += g_1e90[i].f_04) {
                    fn_08_07d2(i, a, b);
                    if (g_1e90[i].f_0a == 6)
                        v = object_records[g_1e90[i].f_06][g_1e90[i].f_08].frame_gap;
                    if (g_1e90[i].f_0a == 6) {
                        BitBlt(main_dc, g_2414[i][a][b].p.x, g_2414[i][a][b].p.y,
                               g_1e90[i].f_0c, g_1e90[i].f_0c, g_5e98[i],
                               g_1e90[i].f_0c * a + v, g_1e90[i].f_0c * b + v, SRCCOPY);
                    } else {
                        SelectObject(main_dc, g_576c[g_1e90[i].f_0e + g_0b6a]);
                        PatBlt(main_dc, g_2414[i][a][b].p.x, g_2414[i][a][b].p.y,
                               g_1e90[i].f_0c, g_1e90[i].f_0c, PATCOPY);
                    }
                    PatBlt(main_dc, g_2414[i][a][b].q.x, g_2414[i][a][b].q.y,
                           g_1e90[i].f_0c, g_1e90[i].f_0c, BLACKNESS);
                    if ((int16_t)(g_1e90[i].f_02 - g_1e90[i].f_00) == 1) {
                        PatBlt(main_dc, g_2414[i][a][b].p.x, g_2414[i][a][b].p.y,
                               g_1e90[i].f_0c, g_1e90[i].f_0c, BLACKNESS);
                        if (g_951a == 0)
                            fn_07_1208();
                    }
                    g_2414[i][a][b].s.x += (int16_t)(g_2414[i][a][b].f_10 * g_1e90[i].f_00 * g_1e90[i].f_00 * 9)
                        / (int16_t)(g_1e90[i].f_02 * g_1e90[i].f_02) + g_2414[i][a][b].f_0c;
                    if (g_2414[i][a][b].s.x > (int16_t)(LO16(map_size) * 8))
                        g_2414[i][a][b].s.x = 0;
                    if (g_2414[i][a][b].s.x < 0)
                        g_2414[i][a][b].s.x = LO16(map_size) * 8;
                    g_2414[i][a][b].s.y += (int16_t)(g_2414[i][a][b].f_12 * g_1e90[i].f_00 * g_1e90[i].f_00 * 9)
                        / (int16_t)(g_1e90[i].f_02 * g_1e90[i].f_02) + g_2414[i][a][b].f_0e;
                    if (g_2414[i][a][b].s.y > (int16_t)(HI16(map_size) * 8))
                        g_2414[i][a][b].s.y = 0;
                    if (g_2414[i][a][b].s.y < 0)
                        g_2414[i][a][b].s.y = HI16(map_size) * 8;
                }
            }
        }
        g_1e90[i].f_00++;
    }
    if (g_1e90[i].f_02 <= g_1e90[i].f_00) {
        found = 0;
        g_1e90[i].f_00 = -1;
        for (a = 44; a >= 0; a--) {
            if (g_1e90[a].f_00 != -1) {
                g_9434 = a;
                found = 1;
                break;
            }
        }
        if (found == 0)
            g_9434 = 0;
        g_9430 = (int16_t)(g_9430 - 1) < 0 ? 0 : g_9430 - 1;
        if (subgame_active != 0)
            fn_18_5350(g_5170[i].x, g_5170[i].y);
        if (i < 4 && g_1e90[i].f_0a == 6 && g_5e98[i] != 0) {
            if (g_1e90[i].f_06 == 1) {
                SelectObject(g_5e98[i], g_5ea0[i]);
                DeleteDC(g_5e98[i]);
            }
            g_5e98[i] = 0;
        }
    }
}

/* The class records (0xad bytes) seen from DS:96da [inferred]. */

/* Apply dmg points of damage to ship i, hit by object (g_943a, g_943c)
 * [inferred]; returns 1 when the ship is destroyed. */
/* 8:45e0 */
int16_t fn_08_45e0(int16_t unused, int16_t i, int16_t dmg)
{
    int16_t vx;
    int16_t vy;
    int16_t px;
    int16_t py;
    int16_t sz;
    POINT dv;
    POINT r;
    int16_t k;
    int16_t cls;
    (void)unused;

    if (smarts[i].f_147 == 1 && subgame_active == 0)
        return 0;
    if (i == main_ship && g_104c[0].a != 0)
        return 0;
    if (smarts[i].flag == 0 && !(g_943a == ship_type && i == g_943c) && g_943a != 11) {
        if (smarts[i].f_084 - 5500 < now_ms)
            explode_object(ship_type, i);
        if (subgame_active != 0) {
            g_9530 = 6;
            fn_18_633c();
        }
        return 0;
    }
    cls = smarts[i].cls;
    dmg = (int16_t)(dmg * 7) / 8;
    if (i == main_ship) {
        dmg = (int16_t)((g_9000 + 6) * dmg) / 8;
        if (flow_interactive == 0) {
            g_5078 += (int32_t)dmg * min(g_5078, 35000) / -4000;
            if (g_5078 > 200000)
                g_5078 += (int32_t)dmg * g_5078 / -6000;
        } else
            g_5078 += (int32_t)dmg * min(g_5078, 35000) / -9000;
    } else if (in_demons_gate != 0 && i == 1)
        g_8e30 = now_ms + 20000;
    if (g_943a == 0x1e) {
        vx = gun_shots[g_943c].z[1][2];
        vy = gun_shots[g_943c].z[1][3];
        px = gun_shots[g_943c].pos_x[0][0];
        py = gun_shots[g_943c].pos_y[0][0];
        sz = 2;
        if (gun_shots[g_943c].shooter_type == ship_type && gun_shots[g_943c].shooter_idx != i)
            fn_04_5e8e(i, gun_shots[g_943c].shooter_idx, dmg, 1);
        if (gun_shots[g_943c].shooter_type == ship_type && gun_shots[g_943c].shooter_idx == main_ship && play_mode == 0
            && i != main_ship) {
            g_943e = ship_type;
            g_9440 = i;
            g_52d8 = now_ms;
        }
    } else {
        vx = object_records[g_943a][g_943c].vx;
        vy = object_records[g_943a][g_943c].vy;
        px = object_records[g_943a][g_943c].pos.x;
        py = object_records[g_943a][g_943c].pos.y;
        sz = object_records[g_943a][g_943c].size;
        dmg = (int16_t)(dmg * 3) / 4;
        if (g_9320 == 6 && g_943a == 14)
            dmg /= 2;
    }
    smarts[i].last_seen_pos = object_records[ship_type][i].pos;
    smarts[i].last_seen_ms = now_ms;
    dv.x = vx - object_records[ship_type][i].vx * 10;
    dv.y = object_records[ship_type][i].vy * 10 - vy;
    r.x = sz / 2 - object_records[ship_type][i].size / 2 - object_records[ship_type][i].pos.x + px;
    r.y = sz / 2 + (object_records[ship_type][i].pos.y - object_records[ship_type][i].size / 2) - py;
    if ((int32_t)r.y * dv.x - (int32_t)r.x * dv.y > 0)
        object_records[ship_type][i].f_26 = 1;
    else
        object_records[ship_type][i].f_26 = -1;
    if (g_0b0a != 0)
        play_sound_at(7, ship_type, i, 1);
    if (smarts[i].shielded != 0)
        object_records[ship_type][i].damage = max((int16_t)(dmg * 4) / 3, 1);
    else if (smarts[i].cloaked != 0)
        object_records[ship_type][i].damage = max((int16_t)(dmg * 3), 2);
    else
        object_records[ship_type][i].damage = max((int16_t)(dmg * 2), 1);
    if (g_0b0a == 0)
        fn_10_7944(ship_classes[cls].hit_sound, ship_type, i, 1, ship_classes[cls].f_93);
    if (sz == 2) {
        for (k = 0; k < 4; k++) {
            dmg = object_records[ship_type][i].damage / VIEWP(int16_t_u *, ship_classes[cls].engine_shot_armor, 0)[k];
            if (smarts[i].pilot != -1)
                dmg = (int16_t)(dmg * (10 - (pilots[smarts[i].pilot].weapon + 8)[k + 4])) / 10;
            dmg = max(dmg, 1);
            smarts[i].system_pct[k] -= dmg;
        }
    } else {
        for (k = 0; k < 4; k++) {
            dmg = object_records[ship_type][i].damage / VIEWP(int16_t_u *, ship_classes[cls].engine_armor, 0)[k];
            if (smarts[i].pilot != -1)
                dmg = (int16_t)(dmg * (20 - (pilots[smarts[i].pilot].weapon + 8)[k + 4] * 3)) / 20;
            dmg = max(dmg, 1);
            smarts[i].system_pct[k] -= dmg;
        }
    }
    for (k = 0; k < 4; k++)
        smarts[i].system_pct[k] = max(smarts[i].system_pct[k], 0);
    if (smarts[i].system_pct[3] == 0 && ship_classes[cls].f_28 == 3) {
        if (smarts[i].f_0ad != 0 || smarts[i].f_0ac != 0) {
            smarts[i].f_010 = 0;
            smarts[i].shielded = 0;
            if (smarts[i].f_0ad != 0)
                fn_08_2cd8(i, 1);
            if (smarts[i].f_0ac != 0)
                fn_08_2cd8(i, 0);
            smarts[i].f_020 = ship_classes[cls].f_2a - 14;
            smarts[i].f_022 = 7;
            smarts[i].f_024 = min(smarts[i].f_024, 1);
            smarts[i].f_0e0 = 1;
        }
    } else if (smarts[i].system_pct[3] < 50 && ship_classes[cls].f_28 == 3 && smarts[i].f_0ac != 0
               && smarts[i].f_0ad != 0) {
        smarts[i].f_010 = 0;
        smarts[i].shielded = 0;
        if (object_records[ship_type][i].f_26 == 1) {
            fn_08_2cd8(i, 1);
            if (smarts[i].f_024 == 2) {
                smarts[i].f_0e0 = 1;
                smarts[i].f_0e1 = 0;
            }
        } else {
            fn_08_2cd8(i, 0);
            if (smarts[i].f_024 == 2) {
                smarts[i].f_0e1 = 1;
                smarts[i].f_0e0 = 0;
            }
        }
        object_records[ship_type][i].f_26 = 0;
    }
    if (smarts[i].system_pct[2] == 0 && ship_classes[cls].f_26 == 2 && smarts[i].f_002 != 0) {
        smarts[i].f_002 = 0;
        fn_13_6716(i);
    }
    if (smarts[i].system_pct[0] < 1 && !(g_943a == ship_type && i == g_943c) && g_943a != 11) {
        self_destruct_ship(ship_type, i);
        for (k = 0; k < object_live_counts[2]; k++) {
            if (g_52ec[k].f_18.a == ship_type && g_52ec[k].f_18.b == i) {
                g_52ec[k].f_12 = 15;
                if (g_943a == 0x1e) {
                    g_52ec[k].f_1c.a = gun_shots[g_943c].shooter_type;
                    g_52ec[k].f_1c.b = gun_shots[g_943c].shooter_idx;
                } else if (g_943a == 6) {
                    g_52ec[k].f_1c.a = g_6670[g_943c + 4].r.left;
                    g_52ec[k].f_1c.b = g_6670[g_943c + 4].r.top;
                }
            }
        }
        return 1;
    }
    g_0b0a = 0;
    compute_strength(i);
    return 0;
}

/* Collision response between objects (g_944a, g_944e) and (g_944c, g_9450)
 * [inferred]; ref is the object the caller asks about, pvx/pvy get its new
 * speed; returns -1 when nothing happens. */
/* 8:546c */
int16_t fn_08_546c(WORD ref, int16_t *pvx, int16_t *pvy, int16_t m1, int16_t m0)
{
    int16_t res;
    int16_t t;
    int16_t n;
    (void)m1;

    res = 1;
    t = HIBYTE(ref);
    n = LOBYTE(ref);
    if (g_944a == g_9328) {
        if (g_5a4c[g_944e].f_08 == g_944c && g_5a4c[g_944e].f_0a == g_9450)
            return -1;
        if (g_944c == ship_type)
            fn_10_7944(ship_classes[smarts[g_9450].cls].hit_sound, g_944c, g_9450, 1,
                       ship_classes[smarts[g_9450].cls].f_93);
        else
            play_sound_at(object_records[g_944c][g_9450].hit_sound, g_944c, g_9450, 1);
        g_5a4c[g_944e].f_08 = g_944c;
        g_5a4c[g_944e].f_0a = g_9450;
    }
    if (g_944c == g_9328) {
        if (g_5a4c[g_9450].f_08 == g_944a && g_5a4c[g_9450].f_0a == g_944e)
            return -1;
        if (g_944a == ship_type)
            fn_10_7944(ship_classes[smarts[g_944e].cls].hit_sound, g_944a, g_944e, 1,
                       ship_classes[smarts[g_944e].cls].f_93);
        else
            play_sound_at(object_records[g_944a][g_944e].hit_sound, g_944a, g_944e, 1);
        g_5a4c[g_9450].f_08 = g_944a;
        g_5a4c[g_9450].f_0a = g_944e;
    }
    if (g_9e49 >= 3 && g_9e49 <= 6) {
        if (g_944c == 7 && g_944a == ship_type && g_944e == ambulance_ship)
            return -1;
        if (g_944a == 7 && g_944c == ship_type && g_9450 == ambulance_ship)
            return -1;
    }
    if (t == g_944a && n == g_944e) {
        g_52dc = VIEW(POINT_u, object_records[g_944c][g_9450].vx, 0);
        g_52e0 = VIEW(POINT_u, object_records[g_944a][g_944e].vx, 0);
        if (object_records[g_944c][g_9450].on_screen != 0)
            g_52e8 = object_records[g_944c][g_9450].screen_pos;
        else
            g_52e8 = world_to_screen(object_records[g_944c][g_9450].pos);
        object_masses[1] = m0;
        if (g_944a == 0 && g_944c == 2)
            object_masses[0] *= 10;
        if (object_records[g_944a][g_944e].f_54 != 0)
            object_masses[0] = 20000;
        if (g_944c == ship_type && smarts[g_9450].shielded == 0 && smarts[g_9450].cloaked == 0
            && ship_classes[smarts[g_9450].cls].f_42 != 0 && object_records[g_944a][g_944e].f_53 != 0
            && object_records[g_944a][g_944e].f_2f >= 0)
            return -1;
        if (g_944a == ship_type && smarts[g_944e].shielded == 0 && smarts[g_944e].cloaked == 0
            && ship_classes[smarts[g_944e].cls].f_42 != 0 && object_records[g_944c][g_9450].f_53 != 0
            && object_records[g_944c][g_9450].f_2f >= 0)
            return -1;
        if (subgame_active == 0) {
            object_sizes[0] = (object_sizes[0] >> view_shift) + 1;
            object_sizes[1] = (object_sizes[1] >> view_shift) + 1;
        }
        if (g_9328 != g_944c && g_9328 != g_944a)
            res = collide_round(&g_52dc.x, &g_52dc.y, &g_52e0.x, &g_52e0.y, &g_52e8.x, &g_52e8.y,
                             &g_52e4.x, &g_52e4.y, object_sizes[1], object_sizes[0],
                             object_masses[1], object_masses[0], (int16_t *)&g_9436, (int16_t *)&g_9438);
        if (res == 0) {
            fn_08_698a(0);
            return -1;
        }
        *pvx = g_52dc.x;
        *pvy = g_52dc.y;
        if (object_records[g_944c][g_9450].f_54 == 0)
            object_records[g_944c][g_9450].pos = screen_to_world(g_52e8);
        g_9438 += g_9454 * 5;
        fn_08_698a(1);
        return g_9436;
    } else {
        g_52dc = VIEW(POINT_u, object_records[g_944c][g_9450].vx, 0);
        g_52e0 = VIEW(POINT_u, object_records[g_944a][g_944e].vx, 0);
        if (object_records[g_944a][g_944e].on_screen != 0)
            g_52e4 = object_records[g_944a][g_944e].screen_pos;
        else
            g_52e4 = world_to_screen(object_records[g_944a][g_944e].pos);
        object_masses[0] = m0;
        if (object_records[g_944a][g_944e].f_54 != 0)
            object_masses[0] = 20000;
        if (g_944c == ship_type && smarts[g_9450].shielded == 0 && smarts[g_9450].cloaked == 0
            && ship_classes[smarts[g_9450].cls].f_42 != 0 && object_records[g_944a][g_944e].f_53 != 0
            && object_records[g_944a][g_944e].f_2f >= 0)
            return -1;
        if (g_944a == ship_type && smarts[g_944e].shielded == 0 && smarts[g_944e].cloaked == 0
            && ship_classes[smarts[g_944e].cls].f_42 != 0 && object_records[g_944c][g_9450].f_53 != 0
            && object_records[g_944c][g_9450].f_2f >= 0)
            return -1;
        if (subgame_active == 0) {
            object_sizes[0] = (object_sizes[0] >> view_shift) + 1;
            object_sizes[1] = (object_sizes[1] >> view_shift) + 1;
        }
        if (g_9328 != g_944c && g_9328 != g_944a)
            res = collide_round(&g_52dc.x, &g_52dc.y, &g_52e0.x, &g_52e0.y, &g_52e8.x, &g_52e8.y,
                             &g_52e4.x, &g_52e4.y, object_sizes[1], object_sizes[0],
                             object_masses[1], object_masses[0], (int16_t *)&g_9436, (int16_t *)&g_9438);
        if (res == 0) {
            fn_08_6a44(0);
            return -1;
        }
        *pvx = g_52e0.x;
        *pvy = g_52e0.y;
        if (object_records[g_944c][g_9450].f_54 == 0)
            object_records[g_944c][g_9450].pos = screen_to_world(g_52e8);
        g_9436 += g_9454 << 2;
        fn_08_6a44(1);
        return g_9438;
    }
}

/* Object (type, idx) takes dmg points of damage from object (stype, sidx):
 * finds the responsible owner, scores, applies it through the record's
 * damage callback (f5e) and returns that callback's result [inferred]. */
/* The subgame scaling goes back into v before one shared f66 store: with a
 * store in each inner arm CL keeps the last copy of the cross-jumped f66
 * store, the game keeps the flag8 arm's. */
/* 8:5df2 */
int16_t damage_object(int16_t type, int16_t idx, int16_t stype, int16_t sidx, int16_t dmg)
{
    int16_t ret;
    int16_t ok;
    int16_t flag8;
    int16_t neg;
    int16_t mass;
    int16_t smass;
    int16_t otype;
    int16_t oidx = 0;
    int16_t j;
    int16_t k;
    int16_t v;

    ok = 1;
    flag8 = 0;
    mass = object_records[type][idx].mass;
    if (stype == 0x1f)
        smass = 20000;
    else
        smass = object_records[stype][sidx].mass;
    neg = 0;
    if (dmg < -1) {
        neg = 1;
        dmg = -dmg;
    }
    if (stype <= ship_type) {
        if (dmg > 2000 && dmg < 3000) {
            dmg -= 2000;
            flag8 = 1;
            if (stype == ship_type && ship_classes[smarts[sidx].cls].team == 7)
                dmg = 1;
        }
        if (dmg == -1)
            return 0;
        if (smarts[main_ship].throttle > 2 && stype == ship_type && sidx == main_ship
            && (type == g_934a || type == 8 || type == 9) && play_mode < 2) {
            show_ship_message(main_ship, 7, 0, 13);
            report_crime(main_ship, 9);
        }
        otype = -1;
        if (object_records[stype][sidx].tether_type == ship_type) {
            otype = ship_type;
            oidx = object_records[stype][sidx].tether_idx;
        }
        if (object_records[type][idx].tether_type == ship_type) {
            otype = ship_type;
            oidx = object_records[type][idx].tether_idx;
        }
        if (object_records[type][idx].tether_type != -1) {
            if ((int16_t)(smass + 100) > mass) {
                if (g_65cc[(int)object_records[type][idx].tether].f_0e)
                    g_65cc[(int)object_records[type][idx].tether].f_0e = 0;
                else
                    g_65cc[(int)object_records[type][idx].tether].f_0e = 1;
            }
            if (rand() % 12 + 30 < dmg && dmg != 100 && type == ship_type)
                fn_11_947a(g_65cc[(int)object_records[type][idx].tether].f_04, g_65cc[(int)object_records[type][idx].tether].f_06, 2);
        }
        if (stype == g_9328) {
            if (object_records[g_9328][sidx].mass == 120)
                dmg = max((int16_t)(dmg * 2), 20);
            otype = g_5a4c[sidx].f_04;
            oidx = g_5a4c[sidx].f_06;
        }
        if (stype == 6) {
            otype = g_6670[sidx + 4].r.left;
            oidx = g_6670[sidx + 4].r.top;
            if (weapon_types[g_6670[sidx + 4].f_04.x].f_2c == 6 && type == ship_type
                && weapon_types[(int)smarts[idx].weapon[smarts[idx].weapon_sel]].f_2c == 6)
                ok = 0;
        }
        if (stype == 10 || object_records[stype][sidx].tether_type != -1) {
            otype = object_records[stype][sidx].tether_type;
            oidx = object_records[stype][sidx].tether_idx;
        }
        if (otype == -1) {
            otype = stype;
            oidx = sidx;
        }
        if (otype == 9 || otype == 2 || otype == ship_type) {
            if (otype == ship_type) {
                if (smarts[oidx].f_038 == 1 && smarts[oidx].goal.a == type && smarts[oidx].goal.b == idx)
                    smarts[oidx].f_0a4 = now_ms;
                for (k = 0; k <= last_smart; k++)
                    if (k != oidx && smarts[k].flag && smarts[k].goal.a == type
                        && smarts[k].goal.b == idx && smarts[k].f_038 == 1)
                        change_relations(k, oidx, 5, 10, 0, -1);
            }
            if ((type == ship_type || type == 0) && g_0b0c
                && (otype == ship_type
                    || (otype == 2 && !(g_52ec[oidx].f_18.a == type && g_52ec[oidx].f_18.b == idx)))) {
                for (k = 0; k < object_live_counts[2]; k++)
                    if (g_52ec[k].f_18.a == type && g_52ec[k].f_18.b == idx)
                        fn_08_9028(k, 10, otype, oidx);
                if (otype == ship_type && type == ship_type) {
                    if (stype != ship_type || flag8)
                        fn_04_5e8e(idx, oidx, dmg, 1);
                    if (oidx == main_ship && smarts[idx].f_038 == 4 && smarts[idx].goal.b == oidx)
                        g_9432 += dmg;
                    fn_04_7d36(oidx, idx, dmg);
                }
                if (otype == ship_type && oidx == main_ship && stype != 10 && type != ship_type)
                    /* 8:81f8 is defined with char parameters, but this
                     * call passes whole ints [inferred: the original called
                     * it before its definition, without a prototype] */
                    fn_08_81f8(type, idx);
            }
            if (otype == ship_type && oidx == main_ship && !(type == ship_type && idx == main_ship)) {
                g_943e = type;
                g_9440 = idx;
                g_52d8 = now_ms;
                if (stype != ship_type && type == ship_type)
                    g_9432 += dmg / 2;
                if (stype != ship_type && (type == g_934a || type == 8))
                    g_9432 += dmg / 4;
                if (stype != ship_type && type == 0 && object_records[0][idx].f_53 == 1)
                    g_9432 += dmg / 3;
            }
        }
        if (object_records[type][idx].f_53) {
            if (stype == 2)
                ok = 0;
            if (stype == ship_type && smarts[sidx].f_010 < 6 && ship_classes[smarts[sidx].cls].f_42
                && smarts[sidx].cloaked == 0 && object_records[type][idx].f_2f >= 0 && !neg && !flag8)
                ok = 0;
            if (flag8 && otype == 9)
                ok = 1;
        }
        if (type == 11 && stype == ship_type && g_8560[idx].f_0a == sidx && smarts[sidx].flag == 0)
            ok = 0;
        if (type == ship_type && smarts[idx].flag == 0 && stype == 11 && g_8560[sidx].f_0a == idx)
            ok = 0;
        if (type == 2 && ((g_52ec[idx].f_18.a == stype && g_52ec[idx].f_18.b == sidx) || stype == 2))
            ok = 0;
        if (type == 2)
            dmg = -dmg;
        ret = 0;
        if (stype == 10) {
            fn_12_3498(type, idx, sidx);
            ok = 0;
        }
    } else
        otype = stype;
    if (ok) {
        if (type != ship_type)
            play_sound_at(object_records[type][idx].hit_sound, type, idx, 1);
        ret = object_records[type][idx].on_damage(type, idx, dmg);
        if (otype == ship_type && oidx == main_ship && !(type == ship_type && idx == main_ship))
            fn_08_7be8(type, idx, dmg, ret);
        if (ret) {
            if (!(otype == ship_type && oidx == main_ship) && !(type == ship_type && idx == main_ship))
                fn_08_7ce0(type, idx, dmg, ret);
            v = 0;
            if (otype == ship_type) {
                if (stype != 10 && smarts[oidx].goal.a == type && smarts[oidx].goal.b == idx
                    && smarts[oidx].f_038 == 1) {
                    if (type == 0 && object_records[0][idx].f_53 == 1)
                        report_crime(oidx, 1);
                    if (type == 8 && g_3d50[idx].f_0a == 16)
                        report_crime(oidx, 6);
                }
                if (smarts[oidx].f_052 >= 2 && smarts[oidx].f_052 <= 4
                    && smarts[oidx].f_058 != oidx && smarts[oidx].f_054 == type && g_0b0c) {
                    if (type == 9) {
                        show_ship_message(oidx, ship_type, smarts[oidx].f_058, 0x75);
                        change_relations(smarts[oidx].f_058, oidx, 15, 40, 0, 6);
                        if (play_mode == 0 || (oidx != main_ship && flow_interactive == 0))
                            smarts[oidx].f_052 = 0;
                        v = 1;
                    } else if (smarts[oidx].f_056 == idx) {
                        show_ship_message(oidx, ship_type, smarts[oidx].f_058, 0x76);
                        change_relations(smarts[oidx].f_058, oidx, 50, 90, 0, 6);
                        if (play_mode == 0 || (oidx != main_ship && flow_interactive == 0))
                            smarts[oidx].f_052 = 0;
                        v = 1;
                    }
                } else if (smarts[oidx].f_052 == 1 && type == ship_type) {
                    if (smarts[idx].goal.a == ship_type && smarts[oidx].f_058 == smarts[idx].goal.b
                        && smarts[idx].f_038 == 1) {
                        show_ship_message(oidx, ship_type, smarts[oidx].f_058, 0x77);
                        change_relations(smarts[oidx].f_058, oidx, 60, 120, 0, 8);
                        v = 1;
                    }
                } else {
                    for (j = 0; j <= last_smart; j++)
                        if (j != oidx && smarts[j].flag && smarts[j].goal.a == type
                            && smarts[j].goal.b == idx && smarts[j].f_038 == 1) {
                            change_relations(j, oidx, 30, 50, 0, 6);
                            show_ship_message(oidx, ship_type, j, 0x77);
                        }
                }
            }
            if (type == 8 && g_9320 == 6 && (int16_t)(g_9eb9[g_9322] + g_9318 * 2) <= idx) {
                world_map(g_0a72, g_0a74, 1 - g_9eb5, g_9322, 8, idx, 0);
                BitBlt(radar_dc, 0, 0, g_0a72, g_0a74, g_93d0, 0, 0, SRCCOPY);
            }
            if (type == 0 && object_records[0][idx].f_53 == 2 && otype == ship_type && oidx == main_ship) {
                show_ship_message(oidx, 7, 0, 0x5e);
                game_score += 3000;
            }
            if (type == 9 && otype == ship_type && oidx == main_ship) {
                game_score += 1000;
                if (v == 0)
                    show_ship_message(main_ship, 7, 0, 0x5b);
            }
            trim_live_count(type);
            if (otype == ship_type && type == ship_type) {
                if (oidx == main_ship)
                    g_9432 += 200;
                change_relations(idx, oidx, -50, -150, 1, -1);
                for (j = 0; j < last_smart; j++)
                    if (attitude_to(j, idx) > 0)
                        fn_13_2e60(j, oidx, 4);
            }
            if (type == ship_type)
                fn_04_7636(idx, otype, oidx, v);
            smarts[main_ship].f_156 = now_ms - 1;
        }
    }
    fn_08_99ce(type, idx, otype, oidx);
    if (type == ship_type) {
        if (ok && smarts[idx].flag) {
            smarts[idx].f_0e2 = 1;
            if (object_records[type][idx].f_26 == 0)
                object_records[type][idx].f_26 = 1;
            if (flag8)
                smarts[idx].f_084 = max((int16_t)(dmg * 25), 900) + now_ms;
            else if (stype == 8 && g_3d50[sidx].f_0a == -3)
                smarts[idx].f_084 = max((int16_t)(dmg * 6), 300) + now_ms;
            else {
                v = max((int16_t)(dmg * 12), 600);
                if (subgame_active) {
                    if (game_state == 1)
                        v = (int16_t)((g_a198 + 3) * v) / 6;
                    else
                        v = (int16_t)(v * (g_a198 + 3)) / 12;
                }
                smarts[idx].f_084 = v + now_ms;
            }
        }
    } else if (type == 8) {
        if (flag8)
            g_3d50[idx].f_04 = (int16_t)(dmg * 200) + now_ms;
        else
            g_3d50[idx].f_04 = (int16_t)(dmg * 140) + now_ms;
    }
    return ret;
}

/* Shot group n against object (t, i), k the group's damage [inferred]:
 * 0 no hit, 1 hit and absorbed, 2 hit and the target reacted. wrap is
 * read uninitialised (as in the original). */
/* 8:6f3c */
int16_t fn_08_6f3c(int16_t t, int16_t i, int16_t n, int16_t k)
{
    POINT c;
    POINT vel;
    POINT pos;
    POINT d;
    int16_t ret;
    int16_t wrap = 1;
    int16_t v;
    int16_t ok;
    int16_t hit;
    int16_t j;
    int16_t otype;
    int16_t oidx;
    int16_t m;
    int16_t dist;
    int32_t l;

    if (object_records[t][i].f_18)
        return 0;
    if (object_records[t][i].f_55[n] > 1 && gun_shots[n].f_82 == 0 && subgame_active == 0) {
        object_records[t][i].f_55[n]--;
        return 0;
    }
    if (object_records[t][i].dissolve_state && (t != ship_type || smarts[i].system_pct[4] != 2))
        return 0;
    otype = gun_shots[n].shooter_type;
    oidx = gun_shots[n].shooter_idx;
    if (otype == t && oidx == i && gun_shots[n].z[1][5] < 24)
        return 0;
    pos = world_to_screen(object_records[t][i].pos);
    for (j = 0; j < gun_shots[n].count; j++) {
        if (VIEWP(int16_t_u *, gun_shots[n].f_84, 0)[j]) {
            d.x = g_5168[j].x - pos.x;
            d.y = g_5168[j].y - pos.y;
            if (object_records[t][i].size > d.x && d.x > -1 && object_records[t][i].size > d.y && d.y > -1)
                hit = 1;
            else {
                /* hit = 0 in each leaf: makes CL keep the else arm's copy
                 * of the merged f55 store (layout only) */
                if ((int16_t)(-25 << display_size) > d.x || (int16_t)(40 << display_size) < d.x
                    || (int16_t)(-25 << display_size) > d.y || (int16_t)(40 << display_size) < d.y) {
                    dist = approx_hypot((int16_t)(object_records[t][i].size / 2 + d.x), (int16_t)(object_records[t][i].size / 2 + d.y)) - 5;
                    if (dist == 0)
                        dist = 1;
                    l = (int16_t)((object_records[t][i].vy / 5 - gun_shots[n].z[1][3]) * d.y
                         + (object_records[t][i].vx / 5 - gun_shots[n].z[1][2]) * d.x) / (int16_t)(dist * 8);
                    if (l > 0) {
                        object_records[t][i].f_55[n] = (char)(dist / l / (int16_t)(detail_level + 2));
                        hit = 0;
                    } else {
                        object_records[t][i].f_55[n] = dist / (int16_t)((detail_level + 4) * 10) - detail_level + 10;
                        hit = 0;
                    }
                } else {
                    object_records[t][i].f_55[n] = 0;
                    hit = 0;
                }
            }
            if (hit) {
                k = 14 - (int16_t)(gun_shots[n].z[1][5] * 14) / gun_shots[n].z[1][4];
                if (gun_shots[n].z[1][5] < 20)
                    k = 23;
                if (gun_shots[n].shooter_type == ship_type && gun_shots[n].shooter_idx == main_ship)
                    k = (int16_t)(k * 3) / 2;
                else if (gun_shots[n].shooter_type == ship_type && ship_classes[smarts[gun_shots[n].shooter_idx].cls].team == 7
                         && smarts[gun_shots[n].shooter_idx].enemy_attitude == 0)
                    k = (int16_t)(k * 5) / 2;
                if (gun_shots[n].shooter_type == ship_type)
                    k = (int16_t)(ship_classes[smarts[gun_shots[n].shooter_idx].cls].mass * k) / 250;
                if (in_demons_gate && oidx != main_ship)
                    k *= 3;
                if (gun_shots[n].shooter_type == ship_type && smarts[gun_shots[n].shooter_idx].pilot != -1)
                    k = (int16_t)((((char *)&pilots[smarts[gun_shots[n].shooter_idx].pilot])[0x32] + 5) * k * 20) / 100;
                g_944a = t;
                g_944e = i;
                g_943a = 30;
                g_944c = 30;
                g_943c = n;
                g_9450 = n;
                if (gun_shots[n].shooter_type == ship_type && gun_shots[n].shooter_idx == main_ship && t != ship_type)
                    /* as in 8:5df2: whole ints to a char-parameter function */
                    fn_08_81f8(t, i);
                c.x = gun_shots[n].z[1][2] * 5;
                c.y = gun_shots[n].z[1][3] * 5;
                if (wrap) {
                    if (gun_shots[n].pos_x[j][0] < 1000 && object_records[t][i].pos.x > 5000)
                        gun_shots[n].pos_x[j][0] += LO16(map_size) * 8;
                    else if (gun_shots[n].pos_x[j][0] > 5000 && object_records[t][i].pos.x < 1000)
                        gun_shots[n].pos_x[j][0] -= LO16(map_size) * 8;
                    if (gun_shots[n].pos_y[j][0] < 1000 && object_records[t][i].pos.y > 5000)
                        gun_shots[n].pos_y[j][0] += HI16(map_size) * 8;
                    else if (gun_shots[n].pos_y[j][0] > 5000 && object_records[t][i].pos.y < 1000)
                        gun_shots[n].pos_y[j][0] -= HI16(map_size) * 8;
                }
                vel = VIEW(POINT_u, object_records[t][i].vx, 0);
                ok = collide_round(&c.x, &c.y, &object_records[t][i].vx, &object_records[t][i].vy,
                    &gun_shots[n].pos_x[j][0], &gun_shots[n].pos_y[j][0], &object_records[t][i].pos.x, &object_records[t][i].pos.y,
                    30, object_records[t][i].world_size + 8, k, object_records[t][i].mass, (int16_t *)&g_9436, (int16_t *)&g_9438);
                if (wrap) {
                    gun_shots[n].pos_x[j][0] = (int16_t)((gun_shots[n].pos_x[j][0] + ((int32_t)LO16(map_size) << 3))
                                               % (int16_t)(LO16(map_size) << 3));
                    gun_shots[n].pos_y[j][0] = (int16_t)((gun_shots[n].pos_y[j][0] + ((int32_t)HI16(map_size) << 3))
                                               % (int16_t)(HI16(map_size) << 3));
                }
                if (ok) {
                    if (object_records[t][i].f_54) {
                        object_records[t][i].vy = 0;
                        object_records[t][i].vx = object_records[t][i].vy;
                    } else {
                        object_records[t][i].vx = (int16_t)(object_records[t][i].vx + vel.x) / 2;
                        object_records[t][i].vy = (int16_t)(object_records[t][i].vy + vel.y) / 2;
                    }
                    gun_shots[n].z[1][2] = c.x / 5;
                    gun_shots[n].z[1][3] = c.y / 5;
                    if (t == 4 || (t == 8 && g_3d50[i].f_1c == 2
                        && (g_4d90[g_3d50[i].f_30].f_03 == 5 || g_4d90[g_3d50[i].f_30].f_03 == 4)))
                        play_sound_at(30, t, i, 1);
                    else
                        play_sound_at(0x11, 30, n, 2);
                    if (otype == ship_type) {
                        if (smarts[oidx].f_038 == 1 && smarts[oidx].goal.a == t && smarts[oidx].goal.b == i)
                            smarts[oidx].f_0a4 = now_ms;
                        for (m = 0; m <= last_smart; m++)
                            if (m != oidx && smarts[m].flag && smarts[m].goal.a == t
                                && smarts[m].goal.b == i && smarts[m].f_038 == 1)
                                change_relations(m, oidx, 5, 10, 0, -1);
                    }
                    if (otype == ship_type && t == ship_type)
                        fn_04_7d36(oidx, i, g_9438);
                    if (otype == ship_type && oidx == main_ship && !(t == ship_type && i == main_ship)) {
                        g_9440 = i;
                        g_52d8 = now_ms;
                        g_943e = t;
                        if (t == ship_type || t == g_934a || t == 8 || (t == 0 && object_records[0][i].f_53 == 1))
                            g_9432 += g_9438 / 3;
                        if (t == ship_type && smarts[i].f_038 == 4 && smarts[i].goal.b == main_ship)
                            g_9432 += g_9438 / 2;
                    }
                    ret = object_records[t][i].on_damage(t, i, g_9438);
                    if (ret == 0 && detail_level >= 2 && (int16_t)(k * g_9436) > 600)
                        fn_08_804a(n, k * g_9436, j);
                    fn_08_99ce(t, i, otype, oidx);
                    if (t == 15)
                        fn_18_3f02(gun_shots[n].pos_x[j][0], gun_shots[n].pos_y[j][0], g_9438);
                    v = 0;
                    if (ret && otype == ship_type) {
                        if (t == 0 && object_records[0][i].f_53 == 1 && smarts[oidx].goal.a == 0
                            && smarts[oidx].goal.b == i && smarts[oidx].f_038 == 1)
                            report_crime(oidx, 1);
                        if (t == 8 && g_3d50[i].f_0a == 16 && smarts[oidx].goal.a == 8
                            && smarts[oidx].goal.b == i && smarts[oidx].f_038 == 1)
                            report_crime(oidx, 6);
                        if (smarts[oidx].f_052 >= 2 && smarts[oidx].f_052 <= 4 && smarts[oidx].f_058 != oidx
                            && smarts[oidx].f_054 == t) {
                            if (t == 9) {
                                show_ship_message(oidx, ship_type, smarts[oidx].f_058, 0x75);
                                change_relations(smarts[oidx].f_058, oidx, 15, 45, 0, 6);
                                if (play_mode == 0 || (oidx != main_ship && flow_interactive == 0))
                                    smarts[oidx].f_052 = 0;
                                v = 1;
                            } else if (smarts[oidx].f_056 == i) {
                                show_ship_message(oidx, ship_type, smarts[oidx].f_058, 0x76);
                                change_relations(smarts[oidx].f_058, oidx, 40, 90, 0, 6);
                                if (play_mode == 0 || (oidx != main_ship && flow_interactive == 0))
                                    smarts[oidx].f_052 = 0;
                                v = 1;
                            }
                        } else if ((smarts[oidx].f_052 == 1 || smarts[oidx].f_052 == 5) && t == ship_type) {
                            if (smarts[i].goal.a == ship_type && smarts[oidx].f_058 == smarts[i].goal.b
                                && smarts[i].f_038 == 1) {
                                show_ship_message(oidx, ship_type, smarts[oidx].f_058, 0x77);
                                change_relations(smarts[oidx].f_058, oidx, 60, 120, 0, 8);
                                v = 1;
                            }
                        } else {
                            for (m = 0; m <= last_smart; m++)
                                if (m != oidx && smarts[m].flag && smarts[m].goal.a == t
                                    && smarts[m].goal.b == i && smarts[m].f_038 == 1) {
                                    change_relations(m, oidx, 25, 40, 0, 6);
                                    show_ship_message(oidx, ship_type, m, 0x77);
                                }
                        }
                    }
                    if (ret && t == 0 && otype == ship_type && oidx == main_ship && object_records[t][i].f_53 == 2) {
                        show_ship_message(oidx, 7, 0, 0x5e);
                        game_score += 3000;
                    }
                    if (ret && t == 8 && g_9320 == 6 && (int16_t)(g_9eb9[g_9322] + g_9318 * 2) <= i) {
                        world_map(g_0a72, g_0a74, 1 - g_9eb5, g_9322, 8, i, 0);
                        BitBlt(radar_dc, 0, 0, g_0a72, g_0a74, g_93d0, 0, 0, SRCCOPY);
                    }
                    if (ret && t == ship_type) {
                        fn_04_7636(i, otype, oidx, v);
                        if (otype == ship_type && oidx == main_ship)
                            g_9432 += 200;
                    }
                    if (ret)
                        smarts[main_ship].f_156 = now_ms - 1;
                    if (otype == ship_type && oidx == main_ship)
                        fn_08_7be8(t, i, g_9438, ret);
                    if (ret && t == 9 && otype == ship_type && v == 0)
                        show_ship_message(oidx, 7, 0, 0x5b);
                    if (t == ship_type && smarts[i].flag) {
                        if (in_demons_gate && i != main_ship)
                            g_9438 /= 2;
                        smarts[i].f_0e2 = 1;
                        if (object_records[t][i].f_26 == 0)
                            object_records[t][i].f_26 = 1;
                        smarts[i].f_084 = (int16_t)(g_9438 * 12) + now_ms;
                    } else if (t == 8)
                        g_3d50[i].f_04 = (int16_t)(g_9438 * 120) + now_ms;
                    if (ret)
                        return 2;
                    return 1;
                }
            }
        }
    }
    return 0;
}
