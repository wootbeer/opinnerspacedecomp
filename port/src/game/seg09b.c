
#include "game.h"

int port_race_laps(int laps);

/* g_05a0 is declared long in inspace.h; read here as two ints (world
 * width and height [inferred]). */
                                       
                                       

#define SC(n) ((n) << display_size >> 1)

/* 9:0b2a */
void fn_09_0b2a(void)
{
    int16_t i;

    for (i = 0; i < object_live_counts[0]; i++) {
        g_57a8[i].f_06 = -1;
        if (g_94b0) {
            object_records[0][i].damage = -1;
            dir_records[cur_dir_record].f_1d2[i] = object_records[0][i].damage;
        }
        object_records[0][i].f_18 = 1;
    }
    for (i = 0; i < object_live_counts[1]; i++)
        object_records[1][i].f_18 = 1;
    if (g_94b0) {
        dir_records[cur_dir_record].f_1d1 = 0;
        dir_records[cur_dir_record].icons_captured = 0;
        dir_records[cur_dir_record].icons_destroyed = dir_records[cur_dir_record].icons_captured;
    }
    fn_09_0000(8);
}

/* 9:0c06 */
void fn_09_0c06(void)
{
    int16_t i;
    int16_t j;

    for (i = 0; i < 2; i++)
        debug_print("\n\r");
    debug_print("START OF GAME! \n\r");
    load_main_menu();
    g_0992 = 0;
    if (g_92e4 == 0) {
        game_score = 0;
        g_5078 = 0;
        g_9346 = -1;
        wave_number = 0;
        g_967c = 0;
        g_94ca = 0;
        g_93ac = 0;
        for (i = 0; i < 8; i++)
            for (j = 0; j < 3; j++)
                g_4eec[i][j] = -1;
        g_9432 = 100;
        g_a1cf = 1;
        g_a1cd = 0;
        for (i = 0; i < 4; i++)
            g_a193[i] = 1;
    }
    for (i = 0; i < 6; i++)
        g_0986[i] = 1;
    g_0986[5] = 2;
    g_5018 = -1;
    for (i = 0; i < 4; i++)
        g_a18f[i] = 1;
    g_953e = g_9540 = g_953f = g_9541 = 0;
    for (j = 1; j < 27; j++)
        g_9564[j] = g_9542[j] = 0;
    g_9563 = 0;
    g_1e84 = 0;
    g_1e80 = 0;
    g_a161 = -1;
    if (display_size != 1) {
        free_mem_dc(5, 1);
        fn_10_39a8(1);
        free_mem_dc(0x16, 1);
    }
    fn_09_5cca();
}

/* 9:0d6c */
void game_over(void)
{
    int16_t i;

    child_windows_cmd(1);
    destroy_panel_windows();
    if (g_13de == 0) {
        g_1e78 = now_ms + 25000;
        game_state = 4;
    }
    g_1e88 = 0;
    fn_10_022e(0);
    for (i = 0; i < 10; i++)
        ship_classes[i].team = ship_classes[i].f_4e = 0;
    PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
    if (g_13de == 0)
        draw_game_over();
}

/* 9:1092 */
void fn_09_1092(void)
{
    int16_t i;

    for (i = 0; i < 32; i++) {
        if (g_4e94[i]) {
            DeleteObject(g_4e94[i]);
            g_4e94[i] = 0;
        }
    }
}

/* 9:225a */
PAIR fn_09_225a(int16_t a)
{
    PAIR v;
    int16_t t;

    v.a = g_9f40[g_9322][a].a;
    v.b = g_9f40[g_9322][a].b;
    t = g_9ec2[g_9322][a];
    object_records[8][g_9318 * 2 + a].f_51 = t + g_9318 * 2;
    return v;
}
/* 9:27da */
void draw_loading_gauge(int16_t a)
{
    if (g_92e6 == 0)
        draw_gauge(main_dc, LO16(view_size) / 4, (int16_t)(client_height * 3) / 4 - 10, LO16(view_size) / 2, 20, a);
}

/* 9:484c */
void fn_09_484c(void)
{
    int16_t i;

    g_9334 = 0;
    for (i = 0; i < 12; i++) {
        if (g_09bc[i] < g_5078)
            g_9334 = i + 1;
    }
}

/* 9:5be0 */
void fn_09_5be0(int16_t n, int16_t k)
{
    char buf[34];
    int16_t i;

    if (n != main_ship && in_demons_gate == 0) {
        get_team_name(pilots[k].team, buf);
        for (i = 0; i < 20; i++) {
            if (buf[i] == ' ') {
                buf[i] = 0;
                break;
            } else if (buf[i] == 'S' && buf[i + 1] == 0) {
                buf[i] = 0;
                break;
            }
        }
        lstrcpy(pilots[k].name, buf);
        int_to_str(k, buf);
        lstrcat(pilots[k].name, " ");
        lstrcat(pilots[k].name, buf);
    } else
        lstrcpy(pilots[k].name, player_name);
}

/* Per-segment side flags (+52) of the track polygon at g_1df8[8] and the bounding rects g_67f8 [inferred]. */
/* 9:2012 */
void fn_09_2012(void)
{
    POINT pa;
    POINT pb;
    POINT pc;
    POINT d1;
    POINT d2;
    int16_t i;
    int32_t l1;
    int32_t l2;
    int32_t r;

    for (i = 0; i < g_9ea2; i++) {
        view_origin_x = (int16_t)(object_records[8][g_9318 * 2 + i].pos.x - (LO16(view_size) << (view_shift - 1)));
        view_origin_y = (int16_t)(object_records[8][g_9318 * 2 + i].pos.y - (HI16(view_size) << (view_shift - 1)));
        pa = world_to_screen(object_records[8][g_9318 * 2 + i].pos);
        if (i < (int16_t)(g_9ea2 - 1))
            pb = world_to_screen(object_records[8][g_9318 * 2 + i + 1].pos);
        else
            pb = world_to_screen(object_records[8][g_9318 * 2].pos);
        if (i > 0)
            pc = world_to_screen(object_records[8][g_9318 * 2 + i - 1].pos);
        else
            pc = world_to_screen(object_records[8][g_9318 * 2 + g_9ea2 - 1].pos);
        d1.x = pa.x - pc.x;
        d1.y = pa.y - pc.y;
        l2 = (int16_t)approx_hypot(d2.x = pb.x - pa.x, d2.y = pb.y - pa.y);
        l1 = (int16_t)approx_hypot(d1.x, d1.y);
        r = (((int32_t)d2.y * d1.x - (int32_t)d2.x * d1.y) << 7) / (l2 * l1);
        if (r > 0)
            object_records[8][g_9318 * 2 + i].f_52 = 0;
        else
            object_records[8][g_9318 * 2 + i].f_52 = 1;
    }
    for (i = 0; i < g_9eb9[g_9322]; i++) {
        g_67f8[i].left = min(g_9f40[g_9322][(int)g_9ec2[g_9322][i]].a, g_9f40[g_9322][i].a);
        g_67f8[i].right = max(g_9f40[g_9322][(int)g_9ec2[g_9322][i]].a, g_9f40[g_9322][i].a);
        g_67f8[i].top = min(g_9f40[g_9322][(int)g_9ec2[g_9322][i]].b, g_9f40[g_9322][i].b);
        g_67f8[i].bottom = max(g_9f40[g_9322][(int)g_9ec2[g_9322][i]].b, g_9f40[g_9322][i].b);
    }
}

/* Places object n of type 4 at a random spot outside the centre rect [inferred]. */
/* 9:0df6 */
void fn_09_0df6(int16_t n)
{
    int16_t i;
    int16_t again;
    RECT rc;

    again = 1;
    while (again) {
        object_records[4][n].pos.x = (rand() % (int16_t)((LO16(map_size)) - 150) + 150) * 8;
        object_records[4][n].pos.y = (rand() % (int16_t)((HI16(map_size)) - 150) + 150) * 8;
        object_records[4][n].screen_pos.x = object_records[4][n].prev_screen_pos.x = -1000;
        object_records[4][n].screen_pos.y = object_records[4][n].prev_screen_pos.y = -1000;
        object_records[4][n].vx = -(rand() % 50 - 25);
        object_records[4][n].vy = -(rand() % 50 - 25);
        object_records[4][n].f_26 = 0;
        if ((meal == 3 || meal == 4) && n % 2 == 1)
            object_records[4][n].f_26 = 5;
        if (meal == 1 || meal == 2)
            object_records[4][n].on_destroy = fn_07_2e02;
        else if (meal == 4 && n % 2 == 0)
            object_records[4][n].on_destroy = fn_07_2e02;
        else
            object_records[4][n].on_destroy = explode_object;
        object_records[4][n].f_2f = 0;
        object_records[4][n].damage = 0;
        object_records[4][n].f_50 = 0;
        object_records[4][n].f_51 = 0;
        object_records[4][n].f_18 = 0;
        if (g_9320 == 6)
            object_records[4][n].f_18 = 1;
        SetRect(&rc, ((LO16(map_size)) / 2 - LO16(view_size) / 2) << view_shift, ((HI16(map_size)) / 2 - HI16(view_size) / 2) << view_shift,
                (LO16(view_size) / 2 + (LO16(map_size)) / 2) << view_shift, (HI16(view_size) / 2 + (HI16(map_size)) / 2) << view_shift);
        again = 0;
        if (PtInRect(&rc, object_records[4][n].pos))
            again = 1;
        if (object_live_counts[4] == 17 && n == (int16_t)(object_live_counts[4] - 1)) {
            object_records[4][0].vx = object_records[4][0].vy = 0;
            for (i = 1; i < object_live_counts[4]; i++) {
                object_records[4][i].pos.y = (int16_t)(g_104c[i].a * 208 + object_records[4][0].pos.y) % (int16_t)((HI16(map_size)) * 8);
                object_records[4][i].pos.x = (int16_t)(g_104c[i].b * 208 + object_records[4][0].pos.x) % (int16_t)((LO16(map_size)) * 8);
                object_records[4][i].vx = object_records[4][i].vy = 0;
            }
        }
    }
}

/* End-of-wave bookkeeping: music cues, racer records (DS:6e24), ratings
 * and the wave summary in DS:69f4 [inferred]. */
/* 9:2828 */
void fn_09_2828(void)
{
    int16_t n;
    int16_t mode = 0;
    int16_t k;
    int16_t u0e;
    int16_t rank = 0;
    int16_t u12;
    int16_t d;
    int16_t any7;
    int16_t found;
    int16_t m;
    int16_t a;
    int16_t b = 0;

    any7 = 0;
    for (n = 0; n <= last_smart; n++) {
        attitude_to(n, main_ship);
        if (ship_classes[smarts[n].cls].team == 7)
            any7 = 1;
    }
    if ((g_8f70 != 0 || flow_interactive == 0) && g_9320 == 6 && wave_number != 0) {
        load_race_records(g_9322);
        switch (race_laps) {
        case 1:
            b = 0;
            break;
        case 5:
            b = 1;
            break;
        case 10:
            b = 2;
            break;
        }
        for (n = 0; n <= last_smart; n++) {
            if (n == main_ship && flow_interactive)
                a = 0;
            else
                a = 1;
            if (object_records[14][n].f_51 != 0) {
                if (b > 0) {
                    update_race_record(g_9322, n, (uint16_t)(g_9e60[n] > 64000 ? 64000 : g_9e60[n]), b, 1);
                    if (a == 0)
                        update_race_record(g_9322, n, (uint16_t)(g_9e60[n] > 64000 ? 64000 : g_9e60[n]), b, 0);
                }
                update_race_record(g_9322, n, (uint16_t)(g_9e90[n] > 64000 ? 64000 : g_9e90[n]), 0, 1);
                if (a == 0)
                    update_race_record(g_9322, n, (uint16_t)(g_9e90[n] > 64000 ? 64000 : g_9e90[n]), 0, 0);
            }
        }
        save_race_records(g_9322);
        free_race_records();
    }
    for (n = 0; n <= last_smart; n++)
        if (smarts[n].flag && ship_classes[smarts[n].cls].team == 7 && smarts[n].enemy_attitude == 0
            && smarts[n].f_054 == 14 && smarts[n].f_056 == main_ship)
            g_9346 = smarts[main_ship].pilot;
    if (g_9432 < 50)
        g_9332 = 3;
    else if (g_9432 < 180)
        g_9332 = 2;
    else if (g_9432 < 400)
        g_9332 = 1;
    else
        g_9332 = 0;
    g_932c = 0;
    if (g_964a == 0)
        mode = 1;
    else if (g_964a == 0 && g_9332 < 2)
        mode = 2;
    else if (g_964a > 0 && g_964a < 5)
        mode = 2;
    else if (g_964a > 4 && g_964a < 9)
        mode = 3;
    else if (g_964a > 8 && g_964a < 16) {
        if (g_9332 < 2 || any7)
            mode = 4;
        else
            mode = 3;
    } else if (g_964a > 15)
        mode = 4;
    switch (mode) {
    case 0:
        g_932c = 0;
        break;
    case 1:
        if (rand() % 100 < 20)
            g_932c = 1;
        break;
    case 2:
        if (rand() % 100 < 50)
            g_932c = 1;
        break;
    case 3:
        if (rand() % 100 < 80)
            g_932c = 1;
        break;
    case 4:
        g_932c = 1;
        break;
    }
    if (wave_number == 0)
        g_932c = 0;
    if (wave_number > 0) {
        b = meal;
        check_meal_time();
        if (b != meal)
            free_mem_dc(4, 1);
        fn_10_565a();
    }
    if (wave_number > 0) {
        for (n = 0; n <= last_smart; n++) {
            fn_11_b09c(n, 0);
            if (smarts[n].pilot == -1)
                continue;
            for (k = 0; k <= last_smart; k++)
                if (smarts[k].pilot != -1) pilots[smarts[n].pilot].relations[smarts[k].pilot] = smarts[n].relations[k] / 10;
            for (k = 0; k < 4; k++)
                pilots[smarts[n].pilot].system_pct[k] = smarts[n].system_pct[k];
            if (smarts[n].flag == 0)
                pilots[smarts[n].pilot].system_pct[0] = 0;
            for (k = 0; k < smarts[n].weapon_count; k++) {
                pilots[smarts[n].pilot].weapon[k] = smarts[n].weapon[k];
                pilots[smarts[n].pilot].ammo[k] = smarts[n].ammo[k];
            }
            pilots[smarts[n].pilot].weapon_count = smarts[n].weapon_count;
            fn_14_421c(n);
            pilots[smarts[n].pilot].f_06 = smarts[n].f_082;
            pilots[smarts[n].pilot].fuel_40ths = smarts[n].fuel / 40;
            pilots[smarts[n].pilot].f_74 = LO8(smarts[n].f_024);
            pilots[smarts[n].pilot].f_75 = LO8(smarts[n].f_00a);
            pilots[smarts[n].pilot].f_72 = smarts[n].f_0ac;
            pilots[smarts[n].pilot].f_73 = smarts[n].f_0ad;
            pilots[smarts[n].pilot].resources = smarts[n].resources;
            smarts[n].credit = smarts[n].credit > 327670L ? 327670L : smarts[n].credit;
            pilots[smarts[n].pilot].credit_tens = smarts[n].credit / 10;
            u12 = (smarts[n].credit * 3 + smarts[n].strength) / 100;
            for (k = 1; k < 11; k++)
                if (g_0952[k] <= u12 && g_096c[k] > u12) {
                    rank = k;
                    break;
                }
            pilots[smarts[n].pilot].f_76 = rank;
            u0e = main_ship;
            if (smarts[n].flag == 0 || smarts[n].f_082 < 0 || n == u0e) {
                for (k = 0; k < 8; k++)
                    if (dir_records[cur_dir_record].f_1c0[k] == smarts[n].pilot)
                        dir_records[cur_dir_record].f_1c0[k] = -1;
            } else {
                found = 0;
                for (k = 0; k < 8; k++)
                    if (dir_records[cur_dir_record].f_1c0[k] == smarts[n].pilot)
                        found = 1;
                if (!found)
                    for (k = 0; k < 8; k++)
                        if (dir_records[cur_dir_record].f_1c0[k] == -1) {
                            dir_records[cur_dir_record].f_1c0[k] = smarts[n].pilot;
                            break;
                        }
            }
        }
        player_pilot = smarts[main_ship].pilot;
        for (n = 0; n <= g_931a; n++) {
            if (frame_count > 500) {
                if (pilots[n].f_76 + 3 < g_9334)
                    d = pilots[n].f_06 / -3;
                else if (pilots[n].f_76 + 1 < g_9334)
                    d = -(pilots[n].f_06 / 8);
                else
                    d = pilots[n].f_06 / -14;
                b = 0;
                if (shp_handle == 0) {
                    load_master_shp();
                    b = 1;
                }
                a = abs_int16(shp_records[pilots[n].ship].attitude[1] - g_9332);
                d += (int16_t)(pilots[n].f_06 * a) / -20;
                if (b)
                    free_master_files();
                pilots[n].f_06 = (int16_t)(pilots[n].f_06 + d) < 0 ? 0 : pilots[n].f_06 + d;
            }
        }
        for (n = m = 0; m < 8; m++, n++) {
            k = 0;
            if (object_records[0][m].f_18 != 0)
                for (k = m + 1; k < 8; k++)
                    if (object_records[0][k].f_18 == 0) {
                        m = k;
                        break;
                    }
            if (k >= 8)
                break;
            if (object_records[0][m].f_2f < 0)
                (dir_records[cur_dir_record].f_1c0 + 8)[n] = 2;
            if (object_records[0][m].f_53 == 2)
                (dir_records[cur_dir_record].f_1c0 + 8)[n] = 1;
            dir_records[cur_dir_record].f_1d2[n] = object_records[0][m].damage;
        }
        for (; n < 8; n++) {
            dir_records[cur_dir_record].f_1d2[n] = 0;
            (dir_records[cur_dir_record].f_1c0 + 8)[n] = 0;
        }
        dir_records[cur_dir_record].f_0a0[3] = 0;
        dir_records[cur_dir_record].f_0a0[0] = 0;
        dir_records[cur_dir_record].f_0a0[1] = 0;
        for (n = 0; n < object_live_counts[9]; n++)
            if (object_records[9][n].f_18 == 0)
                dir_records[cur_dir_record].f_0a0[3]++;
        for (n = 0; n < object_live_counts[3]; n++) {
            if (object_records[3][n].mass == 350 && object_records[3][n].f_18 == 0)
                dir_records[cur_dir_record].f_0a0[0]++;
            if (object_records[3][n].mass == 1400 && object_records[3][n].f_18 == 0)
                dir_records[cur_dir_record].f_0a0[1]++;
        }
        for (n = 0; n < object_live_counts[8]; n++) {
            dir_records[cur_dir_record].f_0ae[n] = object_records[8][n].damage;
            if (g_3d50[n].f_0a == -3)
                dir_records[cur_dir_record].f_0ae[n] = -dir_records[cur_dir_record].f_0ae[n];
            dir_records[cur_dir_record].f_0fe[n] = g_3d50[n].f_2e;
        }
    }
    if (smarts[main_ship].flag && wave_number > 0 && (flow_interactive || g_9516 == 0))
        save_game(0, 0);
}

/* Places the race track pieces (type 8 and 12 objects), their gates and
 * the checkpoints at the start of a race [inferred]. */
/* 9:10d4 */
void fn_09_10d4(void)
{
    int16_t i;
    int16_t j;
    int16_t k;
    int16_t t;
    int16_t res;
    int16_t sel;
    int16_t a;
    int16_t b;
    int16_t d;
    int16_t cnt;
    RECT rcw;
    RECT rc1;
    RECT rc2;
    RECT rc3;
    POINT pos;
    int16_t ok;
    int16_t flag;

    SetRect(&rcw, (LO16(map_size)) / 2 - 150, (HI16(map_size)) / 2 - 100,
            (LO16(map_size)) / 2 + 150, (HI16(map_size)) / 2 + 80);
    for (i = 0; i < (int16_t)(g_9318 * 2); i++) {
        object_records[8][i].prev_screen_pos.x = -1000;
        object_records[8][i].screen_pos.x = object_records[8][i].prev_screen_pos.x;
        object_records[8][i].prev_screen_pos.y = -1000;
        object_records[8][i].screen_pos.y = object_records[8][i].prev_screen_pos.y;
        if (!g_94b0)
            object_records[8][i].damage = dir_records[cur_dir_record].f_0ae[i];
        else
            object_records[8][i].damage = 0;
        if (g_94b0) {
            pos.x = (rand() % (int16_t)((LO16(map_size)) - 60) + 30) * 8;
            pos.y = (rand() % (int16_t)((HI16(map_size)) - 60) + 30) * 8;
        } else
            pos = dir_records[cur_dir_record].f_000[i];
        if (i >= (int16_t)(g_9318 * 2))
            object_records[8][i].pos = pos;
        object_records[8][i].f_18 = 0;
        object_records[8][i].frame_gap = SC(6);
        object_records[8][i].f_2f = 2;
        object_records[8][i].f_54 = 1;
        if (i < (int16_t)(g_9318 * 2)) {
            g_3d50[i].f_30 = -1;
            object_records[8][i].mass = 3500;
            object_records[8][i].size = SC(0x22);
            object_records[8][i].world_size = 0x110;
            object_records[8][i].hit_sound = 8;
            object_records[8][i].radar_brush = 1;
            object_records[8][i].draw_radar = draw_radar_square;
            object_records[8][i].on_damage = fn_07_5090;
            g_3d50[i].f_1c = 3;
            if (!(i & 1)) {
                g_6670[i / 2].f_12 = 1200;
                g_6670[i / 2].f_16 = 0x50;
                if (g_9320 == 6) {
                    pos.x = g_a120[g_9322].x - g_6670[i / 2].f_12 / 2 - 160;
                    pos.y = g_a120[g_9322].y;
                } else if (g_94b0) {
                    pos.x = rand() % (int16_t)((LO16(map_size)) - 300) * 8;
                    pos.y = (rand() % (int16_t)((HI16(map_size)) - 200) + 200) * 8;
                }
                if (g_94b0 && g_9320 != 6) {
                    do {
                        SetRect(&rc1, pos.x - 720, pos.y - 720, pos.x + 2400, pos.y + 1200);
                        ok = 1;
                        for (j = 0; j < ship_type; j++)
                            for (k = 0; k < (&object_live_counts[0])[j]; k++) {
                                SetRect(&rc2, object_records[j][k].pos.x - 160, object_records[j][k].pos.y - 160,
                                        object_records[j][k].pos.x + 320, object_records[j][k].pos.y + 320);
                                if (IntersectRect(&rc3, &rc1, &rc2)) {
                                    ok = 0;
                                    pos.x = rand() % (int16_t)((LO16(map_size)) - 300) * 8;
                                    pos.y = (rand() % (int16_t)((HI16(map_size)) - 200) + 200) * 8;
                                    break;
                                }
                            }
                    } while (!ok);
                } else {
                    SetRect(&rc1, pos.x - 720, pos.y - 720, pos.x + 2400, pos.y + 1200);
                    for (t = 0; t <= 9; t++)
                        if (t == 0 || t == 4 || t == 3 || t == 9)
                            for (k = 0; k < (&object_live_counts[0])[t]; k++) {
                                SetRect(&rc2, object_records[t][k].pos.x - 160, object_records[t][k].pos.y - 160,
                                        object_records[t][k].pos.x + 320, object_records[t][k].pos.y + 320);
                                if (IntersectRect(&rc3, &rc1, &rc2))
                                    object_records[t][k].pos.y = (int16_t)(object_records[t][k].pos.y + 1600)
                                                         % (int16_t)((HI16(map_size)) * 8);
                            }
                }
                object_records[8][i].pos = pos;
                object_records[8][i + 1].pos = pos;
                object_records[8][i + 1].pos.x += object_records[8][i].world_size + g_6670[i / 2].f_12;
                g_6670[i / 2].f_18 = i;
                object_records[12][i].pos = pos;
                object_records[12][i + 1].pos = pos;
                object_records[12][i].pos.x += g_6670[i / 2].f_12 / 2 + 160;
                object_records[12][i].pos.y -= 150;
                object_records[12][i + 1].pos.x += g_6670[i / 2].f_12 / 2 + 160;
                SetRect(&g_6670[i / 2].r, object_records[8][i].pos.x + object_records[8][i].world_size,
                        object_records[8][i].pos.y + object_records[8][i].world_size / 2 - 24,
                        object_records[8][i].pos.x + object_records[8][i].world_size + g_6670[i / 2].f_12,
                        object_records[8][i].pos.y + object_records[8][i].world_size / 2 + 24);
                object_records[12][i].mass = 0;
                object_records[12][i].size = 0;
                object_records[12][i].world_size = 0;
                object_records[12][i + 1].mass = 0;
                object_records[12][i + 1].size = 0;
                if (i == 2)
                    g_6670[i / 2].f_1a = 1;
                if (i == 4)
                    g_6670[i / 2].f_1a = 2;
            }
        }
    }
    if (g_94b0 && g_9320 != 6)
        fn_09_4896();
    for (i = g_9318 * 2; i < object_live_counts[8]; i++) {
        object_records[8][i].prev_screen_pos.x = -1000;
        object_records[8][i].screen_pos.x = object_records[8][i].prev_screen_pos.x;
        object_records[8][i].prev_screen_pos.y = -1000;
        object_records[8][i].screen_pos.y = object_records[8][i].prev_screen_pos.y;
        if (!g_94b0) {
            object_records[8][i].damage = dir_records[cur_dir_record].f_0ae[i];
            g_3d50[i].f_2e = dir_records[cur_dir_record].f_0fe[i];
        } else
            object_records[8][i].damage = 0;
        if (g_94b0 || g_9320 == 6) {
            ok = 0;
            for (j = 0; j < g_9344; j++)
                if (g_4f2c[j].first <= i && g_4f2c[j].f_02 > i) {
                    ok = 1;
                    g_3d50[i].rest = j;
                    object_records[8][i].f_54 = 1;
                    break;
                }
            if (!ok) {
                g_3d50[i].rest = -1;
                ok = 0;
                if (g_9320 != 6)
                    do {
                        ok = 1;
                        pos.x = rand() % (LO16(map_size)) * 8;
                        pos.y = rand() % (HI16(map_size)) * 8;
                        for (j = 0; j < g_9318; j++)
                            if (map_distance(&a, &b, pos, object_records[12][j * 2].pos) < 150)
                                ok = 0;
                        for (j = 0; j < g_9344; j++) {
                            d = map_distance(&a, &b, pos, g_4f2c[j].f_0a);
                            if ((g_4f2c[j].radius >> 3) + 200 > d)
                                ok = 0;
                        }
                        for (j = 0; j < i; j++) {
                            d = map_distance(&a, &b, pos, object_records[8][j].pos);
                            if (d < 80)
                                ok = 0;
                        }
                    } while (!ok);
                else
                    *(PAIR *)&pos = fn_09_225a(i - g_9318 * 2);   /* PAIR result into a POINT */
            } else
                pos = object_records[8][i].pos;
        } else {
            pos = dir_records[cur_dir_record].f_000[i];
            g_3d50[i].rest = -1;
            for (j = 0; j < g_9344; j++)
                if (g_4f2c[j].first <= i && g_4f2c[j].f_02 > i)
                    g_3d50[i].rest = j;
        }
        object_records[8][i].pos = pos;
        object_records[8][i].f_18 = 0;
        object_records[8][i].frame_gap = SC(5);
        object_records[8][i].f_54 = 1;
        if (i < (int16_t)(g_9318 * 2 + g_933e)) {
            object_records[8][i].mass = 3500;
            object_records[8][i].hit_sound = 8;
            object_records[8][i].radar_brush = 4;
            object_records[8][i].draw_radar = draw_radar_square;
            object_records[8][i].on_damage = add_damage;
            object_records[8][i].on_destroy = explode_object;
            if (i < (int16_t)(g_9318 * 2 + g_4ee4)) {
                g_3d50[i].f_0a = g_4d90[g_4ee8[0]].f_03;
                g_3d50[i].f_30 = g_4ee8[0];
            } else {
                g_3d50[i].f_0a = g_4d90[g_4ee8[1]].f_03;
                g_3d50[i].f_30 = g_4ee8[1];
            }
            if (g_3d50[i].f_30 == 3) {
                object_records[8][i].frame_gap = SC(4);
                object_records[8][i].size = SC(14);
                object_records[8][i].world_size = 0x70;
                object_records[8][i].max_damage = 12000;
                object_records[8][i].f_48 = 0;
            } else if (g_3d50[i].f_30 == 4) {
                object_records[8][i].frame_gap = SC(4);
                object_records[8][i].size = SC(20);
                object_records[8][i].world_size = 0x98;
                object_records[8][i].max_damage = 0x78;
                object_records[8][i].f_48 = 8;
            } else {
                object_records[8][i].frame_gap = SC(6);
                object_records[8][i].size = SC(0x22);
                object_records[8][i].world_size = 0x110;
                object_records[8][i].max_damage = 0x78;
                object_records[8][i].f_48 = 8;
            }
            g_3d50[i].f_1c = 1;
            if (g_3d50[i].f_0a != 4)
                object_records[8][i].f_2f = 2;
        } else {
            g_3d50[i].f_1c = 2;
            if (i < (int16_t)(g_9318 * 2 + g_933e + g_4ee0[0]))
                sel = 0;
            else
                sel = 1;
            g_3d50[i].f_20 = g_4d90[g_4ed4[sel]].f_0e;
            g_3d50[i].f_22 = g_4d90[g_4ed4[sel]].f_10;
            g_3d50[i].f_2a = g_4d90[g_4ed4[sel]].f_01;
            g_3d50[i].f_0a = g_4d90[g_4ed4[sel]].f_03;
            g_3d50[i].f_18 = g_4d90[g_4ed4[sel]].f_04;
            object_records[8][i].mass = g_4d90[g_4ed4[sel]].f_0a;
            if (g_9320 == 6)
                object_records[8][i].f_54 = 1;
            else
                object_records[8][i].f_54 = g_4d90[g_4ed4[sel]].f_02;
            object_records[8][i].f_48 = 9;
            object_records[8][i].max_damage = g_4d90[g_4ed4[sel]].f_0c;
            if (object_records[8][i].max_damage < abs_int16(object_records[8][i].damage))
                object_records[8][i].f_18 = 1;
            if (g_3d50[i].f_0a != 4)
                object_records[8][i].f_2f = 5;
            if (g_4d90[g_4ed4[sel]].f_03 == -1)
                flag = 1;
            else
                flag = 0;
            if (g_94b0 && g_3d50[i].f_0a == -1 && !(rand() & 1))
                g_3d50[i].f_0a = -3;
            else if (!g_94b0 && g_3d50[i].f_0a == -1 && object_records[8][i].damage < 0) {
                object_records[8][i].damage = -object_records[8][i].damage;
                g_3d50[i].f_0a = -3;
            }
            g_3d50[i].f_30 = g_4ed4[sel];
            object_records[8][i].hit_sound = 6;
            object_records[8][i].radar_brush = 4;
            object_records[8][i].draw_radar = draw_radar_square;
            object_records[8][i].on_damage = add_damage;
            object_records[8][i].on_destroy = fn_07_2e02;
            res = fn_10_18b0(g_3d50[i].f_22, g_3d50[i].f_20, g_3d50[i].f_2a, flag, g_3d50[i].f_30);
            if (g_3d50[i].f_0a > 0 && weapon_types[g_3d50[i].f_0a].f_12)
                fn_10_533a(g_3d50[i].f_0a);
            object_records[8][i].frame_gap = SC(g_4d90[g_3d50[i].f_30].f_09);
            object_records[8][i].size = SC(g_4d90[g_3d50[i].f_30].f_08);
            object_records[8][i].world_size = g_4d90[g_3d50[i].f_30].f_08 * 8;
            g_3d50[i].f_1e = res;
        }
        if (g_3d50[i].f_0a == 1)
            g_3d50[i].f_10 = rand() % 7 * 500 + 600;
        else
            g_3d50[i].f_10 = rand() % 7 * 500 + 1200;
        g_3d50[i].f_00 = 0;
        g_3d50[i].f_0e = rand() % (int16_t)((wave_number + 1) * 200) + 20;
        g_3d50[i].f_0c = (wave_number + 5) * 3;
        if (g_3d50[i].f_0c > 22)
            g_3d50[i].f_0c = 22;
        g_3d50[i].f_08 = rand() % 2;
        if (g_3d50[i].f_30 != 4 && g_3d50[i].f_30 != 3) {
            object_records[8][i].pos.x -= object_records[8][i].world_size / 2;
            object_records[8][i].pos.y -= object_records[8][i].world_size / 2;
        }
        for (j = 0; j < g_9344; j++)
            if (g_4f2c[j].first <= i && g_4f2c[j].f_02 > i) {
                object_records[8][i].f_54 = 1;
                break;
            }
    }
    fn_10_1dd8();
    cnt = i = 0;
    for (i = 0; i < g_9344; i++)
        if (i == 0 || (g_4f2c[i - 1].f_0a.x != g_4f2c[i].f_0a.x
                       && g_4f2c[i - 1].f_0a.y != g_4f2c[i].f_0a.y)) {
            object_records[0][cnt].f_54 = 1;
            object_records[0][cnt].vy = 0;
            object_records[0][cnt].vx = object_records[0][cnt].vy;
            object_records[0][cnt].pos.x = g_4f2c[i].f_0a.x - 128;
            object_records[0][cnt].pos.y = g_4f2c[i].f_0a.y - 128;
            cnt++;
            g_0992 += (g_4f2c[i].f_02 - g_4f2c[i].first + 5) * 2;
        }
    if (g_9320 == 6 && object_live_counts[0] != 0) {
        POINT p0;               /* shares the frame with CL's temporaries */

        p0.y = g_9ea8[g_9322].x - 360;
        p0.x = object_records[12][0].pos.x;
        for (i = 0; i < object_live_counts[0]; i++) {
            object_records[0][i].f_54 = 1;
            object_records[0][i].vy = 0;
            object_records[0][i].vx = object_records[0][i].vy;
            object_records[0][i].pos.x = ((int16_t)((object_live_counts[0] - 1) * 64) / 2 - i * 64 - 16) * 8 + p0.x;
            object_records[0][i].pos.y = p0.y;
        }
    }
    dir_records[cur_dir_record].f_0ad = g_9318;
    if (g_9320 == 6)
        dir_records[cur_dir_record].f_0ad = 0xff - g_9322;
    for (i = 0; i < object_live_counts[8]; i++)
        dir_records[cur_dir_record].f_000[i] = object_records[8][i].pos;
    if (g_9320 == 6)
        fn_09_2012();
}

                           
/* Builds the wave's enemy groups: up to five rings of objects around random
 * centres, plus escort rings, and stores the group table [inferred]. */
/* 9:4896 */
void fn_09_4896(void)
{
    int16_t c;
    int16_t s;
    int16_t total;
    int16_t dir[40];
    POINT ctr[5];
    POINT pos[40];
    int16_t t112;
    int16_t t114;
    int16_t t116;
    int16_t t118 = 0;
    int16_t ang;
    int16_t d1;
    int16_t d2;
    int32_t rad[5];
    int32_t r136;
    int32_t r13a;
    int16_t cnt1[5];
    int16_t cnt2[5];
    int16_t remain;
    int16_t m;
    int16_t sum;
    int16_t cnt;
    int16_t sub[2];
    int16_t j;
    int16_t state;
    int16_t kind1[5];
    int16_t kind2[5];
    int16_t c174;
    int16_t c176;
    int16_t i;
    int16_t n;
    int16_t l;
    int16_t k;
    int16_t total2;
    int16_t ok;

    n = g_933e;
    if (g_4ee0[0] && (g_4d90[g_4ed4[0]].f_02 || rand() % 3 < 2))
        n += g_4ee0[0];
    if (g_4ee0[1] && g_4d90[g_4ed4[1]].f_02)
        n += g_4ee0[1];
    for (i = 0; i < 10; i++)
        g_4f2c[i].first = g_4f2c[i].f_02 = 0;
    k = 0;
    n = (int16_t)(min(g_9334 / 2 + 5, 9) * n) / 9;
    if (n != 0) {
        remain = n;
        for (i = 0; i < 5; i++)
            cnt1[i] = cnt2[i] = 0;
        m = g_9344 = 0;
        do {
            t112 = rand() % 6 + 3;
            t114 = 0;
            if (remain > 15 && rand() % 20 == 0)
                t112 = 16;
            if (t112 == 7)
                t112 = 4;
            t116 = rand() % 16;
            r136 = (int16_t)((rand() % 75 + t112 * 18 + 120) << 3);
            r13a = 0;
            rad[g_9344] = r136;
            g_4f2c[k].radius = (int16_t)r136;
            g_4f2c[k].f_0e = rand() % (int16_t)((g_9334 + 7) * 2) - g_9334 - 7;
            if (g_9334 > 2 && rand() % 3 < 2 && (int16_t)(remain - t112) > 2 && detail_level > 0) {
                if ((detail_level >= 2 || t112 < 3) && ini_complex > 1) {
                    if (t112 == 4) {
                        if (rand() % 3 < 2) {
                            t114 = 4;
                            t118 = rand() % 2 * 2 + t116;
                            r13a = r136 * 14 / 10;
                        } else {
                            t114 = 8;
                            r13a = r136 * 185 / 100;
                            t118 = t116 + 1;
                        }
                    }
                    if (t112 == 3) {
                        r136 = r136 * 3 / 4;
                        t114 = 3;
                        t118 = (rand() & 1) == 0 ? t116 + 8 : t116;
                        r13a = r136 * 2;
                    }
                    if (t112 == 5) {
                        t114 = 5;
                        t118 = t116 + 8;
                        r13a = (r136 = max(r136 * 3 / 5, 1200)) * 223 / 100;
                    }
                    if (t114 > 0) {
                        if (rand() % 4 == 1)
                            g_4f2c[k + 1].f_0e = -g_4f2c[k].f_0e;
                        else
                            g_4f2c[k + 1].f_0e = g_4f2c[k].f_0e;
                        g_4f2c[k + 1].radius = (int16_t)r13a;
                        rad[g_9344] = r13a;
                    }
                }
            }
            cnt1[g_9344] = t112;
            cnt2[g_9344] = t114;
            rad[g_9344] = r13a < r136 ? r136 : r13a;
            ok = 0;
            do {
                ctr[g_9344].x = rand() % ((int32_t)(int16_t)((LO16(map_size)) << 3) - rad[g_9344] * 2) + rad[g_9344];
                view_origin_x = ctr[g_9344].x;
                ctr[g_9344].y = rand() % ((int32_t)(int16_t)((HI16(map_size)) << 3) - rad[g_9344] * 2) + rad[g_9344];
                view_origin_y = ctr[g_9344].y;
                ok = 1;
                for (i = 0; i < g_9318; i++)
                    if (map_distance(&d1, &d2, ctr[g_9344], object_records[12][i].pos) < (rad[g_9344] >> 3) + 200)
                        ok = 0;
                for (i = 0; i < g_9344; i++)
                    if (map_distance(&d1, &d2, ctr[g_9344], ctr[i]) < ((rad[i] + rad[g_9344]) >> 3) + 200)
                        ok = 0;
            } while (!ok);
            for (i = 0; i < t112; i++) {
                ang = (int16_t)(360L * i / t112) + t116 * 22;
                c = sin_deg(ang);
                s = cos_deg(ang);
                pos[m].y = c * r136 / 128 + ctr[g_9344].y;
                pos[m].x = s * r136 / 128 + ctr[g_9344].x;
                dir[m] = ang % 360;
                if (pos[m].y > (int16_t)((HI16(map_size)) << 3))
                    pos[m].y -= (HI16(map_size)) << 3;
                else if (pos[m].y < 0)
                    pos[m].y += (HI16(map_size)) << 3;
                if (pos[m].x > (int16_t)((LO16(map_size)) << 3))
                    pos[m].x -= (LO16(map_size)) << 3;
                else if (pos[m].x < 0)
                    pos[m].x += (LO16(map_size)) << 3;
                m++;
            }
            g_4f2c[k].f_0a = ctr[g_9344];
            k++;
            if (t114 > 0) {
                g_4f2c[k].f_0a = ctr[g_9344];
                k++;
            }
            for (i = 0; i < t114; i++) {
                ang = (int16_t)(360L * i / t114) + t118 * 22;
                c = sin_deg(ang);
                s = cos_deg(ang);
                pos[m].y = c * r13a / 128 + ctr[g_9344].y;
                pos[m].x = s * r13a / 128 + ctr[g_9344].x;
                dir[m] = ang % 360;
                if (pos[m].y > (int16_t)((HI16(map_size)) << 3))
                    pos[m].y -= (HI16(map_size)) << 3;
                else if (pos[m].y < 0)
                    pos[m].y += (HI16(map_size)) << 3;
                if (pos[m].x > (int16_t)((LO16(map_size)) << 3))
                    pos[m].x -= (LO16(map_size)) << 3;
                else if (pos[m].x < 0)
                    pos[m].x += (LO16(map_size)) << 3;
                m++;
            }
            remain -= t114 + t112;
            g_9344++;
        } while (g_9344 < 5 && remain > 2);

        state = 1;
        sum = sub[0] = sub[1] = j = 0;
        for (i = 0; i < 5; i++)
            kind1[i] = kind2[i] = 10;
        if (g_933e != 0) {
            sum = 0;
            do {
                kind1[j] = 0;
                state = 2;
                sum += cnt1[j];
                if (sum < g_933e) {
                    if (cnt2[j] > 0) {
                        sum = sum + cnt2[j];
                        kind2[j] = 0;
                    }
                    j++;
                    state = 1;
                }
            } while (sum < g_933e && j < g_9344);
        }
        sum = sum < g_933e ? g_933e : sum;
        for (i = 0; i < 2; i++) {
            if ((&g_4ee0[0])[i] != 0) {
                sub[i] = 0;
                if (state == 2) {
                    if (cnt2[j] > 0) {
                        sub[i] = cnt2[j];
                        kind2[j] = i + 1;
                    }
                    j++;
                    state = 1;
                }
                if (sub[i] < (&g_4ee0[0])[i]) {
                    while (sub[i] < (&g_4ee0[0])[i] && j < g_9344) {
                        state = 2;
                        kind1[j] = i + 1;
                        sub[i] += cnt1[j];
                        if (sub[i] < (&g_4ee0[0])[i]) {
                            if (cnt2[j] > 0) {
                                sub[i] = sub[i] + cnt2[j];
                                kind2[j] = i + 1;
                            }
                            state = 1;
                            j++;
                        }
                    }
                    sub[i] = sub[i] < (&g_4ee0[0])[i] ? (&g_4ee0[0])[i] : sub[i];
                }
            }
        }
        for (i = 0; i < 2; i++)
            sub[i] = sub[i] < (&g_4ee0[0])[i] ? (&g_4ee0[0])[i] : sub[i];
        total = g_9318 * 2 + sub[1] + sub[0] + sum;
        if (sum > g_933e) {
            dir_records[cur_dir_record].f_0a0[2] = sum;
            g_933e = sum;
            dir_records[cur_dir_record].f_0a5[0] = sum;
        }
        for (i = 0; i < 2; i++) {
            if (sub[i] > (&g_4ee0[0])[i]) {
                (&g_4ee0[0])[i] = sub[i];
                dir_records[cur_dir_record].f_0a7[i] = sub[i];
                dir_records[cur_dir_record].f_0a0[4] = sub[1] + sub[0];
                g_9342 = dir_records[cur_dir_record].f_0a0[4];
            }
        }
        if (total > object_counts[8]) {
            object_counts[8] = object_live_counts[8] = total;
            GlobalUnlock(object_record_handles[8]);
            object_record_handles[8] = GlobalReAlloc(object_record_handles[8], (int32_t)(object_counts[8] < 1 ? 1 : object_counts[8]) * (int32_t)sizeof *object_records[0], 0x42);
            object_records[8] = (REC_70 *)GlobalLock(object_record_handles[8]);
        }
        k = c176 = c174 = m = cnt = 0;
        for (i = 0; i < g_9344; i++) {
            if (kind1[i] == 0) {
                g_4f2c[k].first = g_9318 * 2 + cnt;
                for (l = 0; l < cnt1[i]; l++) {
                    object_records[8][g_9318 * 2 + cnt].pos = pos[m];
                    g_3d50[g_9318 * 2 + cnt].f_2e = dir[m] << 3;
                    m++;
                    cnt++;
                }
                g_4f2c[k].f_02 = g_9318 * 2 + cnt;
                g_4f2c[k].f_08 = 0;
                g_4f2c[k].f_06 = i;
                k++;
            }
            if (kind2[i] == 0) {
                g_4f2c[k].first = g_9318 * 2 + cnt;
                for (l = 0; l < cnt2[i]; l++) {
                    object_records[8][g_9318 * 2 + cnt].pos = pos[m];
                    g_3d50[g_9318 * 2 + cnt].f_2e = dir[m] << 3;
                    m++;
                    cnt++;
                }
                g_4f2c[k].f_02 = g_9318 * 2 + cnt;
                g_4f2c[k].f_08 = 2;
                g_4f2c[k].f_06 = i;
                k++;
            }
            if (kind1[i] == 1) {
                g_4f2c[k].first = g_9318 * 2 + c176 + g_933e;
                for (l = 0; l < cnt1[i]; l++) {
                    object_records[8][g_9318 * 2 + c176 + g_933e].pos = pos[m];
                    g_3d50[g_9318 * 2 + c176 + g_933e].f_2e = dir[m] << 3;
                    m++;
                    c176++;
                }
                g_4f2c[k].f_02 = g_9318 * 2 + c176 + g_933e;
                if (cnt2[i] != 0 && g_9334 < 7)
                    g_4f2c[k].f_08 = 1;
                else if (g_9334 < 2)
                    g_4f2c[k].f_08 = 2;
                else
                    g_4f2c[k].f_08 = 0;
                g_4f2c[k].f_06 = i;
                k++;
            }
            if (kind2[i] == 1) {
                g_4f2c[k].first = g_9318 * 2 + c176 + g_933e;
                for (l = 0; l < cnt2[i]; l++) {
                    object_records[8][g_9318 * 2 + c176 + g_933e].pos = pos[m];
                    g_3d50[g_9318 * 2 + c176 + g_933e].f_2e = dir[m] << 3;
                    m++;
                    c176++;
                }
                g_4f2c[k].f_02 = g_9318 * 2 + c176 + g_933e;
                if (g_9334 < 8 || rand() % g_9334 < 4)
                    g_4f2c[k].f_08 = 2;
                else
                    g_4f2c[k].f_08 = 0;
                g_4f2c[k].f_06 = i;
                k++;
            }
            /* sic: counts with c176 but indexes with c174 */
            if (kind1[i] == 2) {
                g_4f2c[k].first = g_9318 * 2 + c174 + g_933e + g_4ee0[0];
                for (l = 0; l < cnt1[i]; l++) {
                    object_records[8][g_9318 * 2 + c174 + g_933e + g_4ee0[0]].pos = pos[m];
                    g_3d50[g_9318 * 2 + c174 + g_933e + g_4ee0[0]].f_2e = dir[m] << 3;
                    m++;
                    c176++;
                }
                g_4f2c[k].f_02 = g_9318 * 2 + c174 + g_933e + g_4ee0[0];
                if (cnt2[i] != 0 && g_9334 < 7)
                    g_4f2c[k].f_08 = 1;
                else if (g_9334 < 2)
                    g_4f2c[k].f_08 = 2;
                else
                    g_4f2c[k].f_08 = 0;
                g_4f2c[k].f_06 = i;
                k++;
            }
            if (kind2[i] == 2) {
                g_4f2c[k].first = g_9318 * 2 + c174 + g_933e + g_4ee0[0];
                for (l = 0; l < cnt2[i]; l++) {
                    object_records[8][g_9318 * 2 + c174 + g_933e + g_4ee0[0]].pos = pos[m];
                    g_3d50[g_9318 * 2 + c174 + g_933e + g_4ee0[0]].f_2e = dir[m] << 3;
                    m++;
                    c176++;
                }
                g_4f2c[k].f_02 = g_9318 * 2 + c174 + g_933e + g_4ee0[0];
                if (g_9334 < 8 || rand() % g_9334 < 4)
                    g_4f2c[k].f_08 = 2;
                else
                    g_4f2c[k].f_08 = 0;
                g_4f2c[k].f_06 = i;
                k++;
            }
        }
    }
    do {
        total2 = g_9318 * 2;
        for (i = 0; i < g_9344; i++)
            total2 += cnt2[i] + cnt1[i];
        if (total2 > 40) {
            k--;
            if (kind1[g_9344 - 1] == 0) {
                dir_records[cur_dir_record].f_0a0[2] -= cnt1[g_9344 - 1];
                dir_records[cur_dir_record].f_0a5[0] -= cnt1[g_9344 - 1];
            } else if (kind1[g_9344 - 1] == 1 || kind1[g_9344 - 1] == 2) {
                dir_records[cur_dir_record].f_0a0[4] -= cnt1[g_9344 - 1];
                if (kind1[g_9344 - 1] == 1)
                    dir_records[cur_dir_record].f_0a7[0] -= cnt1[g_9344 - 1];
                else
                    dir_records[cur_dir_record].f_0a7[1] -= cnt1[g_9344 - 1];
            }
            if (cnt2[g_9344 - 1] != 0) {
                k--;
                if (kind2[g_9344 - 1] == 0) {
                    dir_records[cur_dir_record].f_0a0[2] -= cnt2[g_9344 - 1];
                    dir_records[cur_dir_record].f_0a5[0] -= cnt2[g_9344 - 1];
                } else if (kind2[g_9344 - 1] == 1 || kind2[g_9344 - 1] == 2) {
                    dir_records[cur_dir_record].f_0a0[4] -= cnt2[g_9344 - 1];
                    if (kind2[g_9344 - 1] == 1)
                        dir_records[cur_dir_record].f_0a7[0] -= cnt2[g_9344 - 1];
                    else
                        dir_records[cur_dir_record].f_0a7[1] -= cnt2[g_9344 - 1];
                }
            }
            g_9344--;
        }
    } while (total2 > 40);
    if (object_counts[8] > 40) {
        int16_t ex;

        ex = object_counts[8] - 40;
        if (ex < g_9342) {
            g_9342 -= ex;
            dir_records[cur_dir_record].f_0a0[4] = g_9342;
            if (ex < g_4ee0[1]) {
                g_4ee0[1] -= ex;
                dir_records[cur_dir_record].f_0a7[1] = g_4ee0[1];
            } else {
                g_4ee0[0] -= ex;
                dir_records[cur_dir_record].f_0a7[0] = g_4ee0[0];
            }
        } else {
            g_4ee4 -= ex;
            dir_records[cur_dir_record].f_0a5[0] = g_4ee4;
            g_933e -= ex;
            dir_records[cur_dir_record].f_0a0[2] = g_933e;
        }
        object_counts[8] = object_live_counts[8] = 40;
    }
    for (i = 0; i < 10; i++) {
        dir_records[cur_dir_record].f_232[i] = g_4f2c[i].first;
        dir_records[cur_dir_record].f_23c[i] = g_4f2c[i].f_02;
        dir_records[cur_dir_record].f_246[i] = g_4f2c[i].radius / 80;
        dir_records[cur_dir_record].f_250[i] = g_4f2c[i].f_06;
        dir_records[cur_dir_record].f_25a[i] = g_4f2c[i].f_08;
        dir_records[cur_dir_record].f_26f[i] = g_4f2c[i].f_0a;
        dir_records[cur_dir_record].f_265[i] = g_4f2c[i].f_0e;
    }
    dir_records[cur_dir_record].f_264 = k;
    g_9344 = k;
}

                                

/* Plans the next wave: budget, helper groups, wave type (g_9320), the
 * demon gate and race set-up, enemy mix per type (g_933a[5]) and escort
 * classes; or reloads them from the saved record [inferred]. */
/* 9:3202 */
void fn_09_3202(void)
{
    int16_t sumcost;
    int16_t budget = 0;
    int16_t r;
    int16_t score;
    int16_t best;
    int16_t bestidx;
    int16_t i;
    int16_t j;
    int16_t sw;
    int16_t nfree;
    int16_t ok;
    int16_t ok2;
    int16_t flag;
    int16_t z;
    int16_t cost[5];
    int16_t cnt;
    int16_t best2;
    int16_t bestidx2;
    int16_t k;
    int16_t l;

    cost[0] = 1;
    cost[1] = 1;
    cost[2] = 3;
    cost[3] = 5;
    cost[4] = 5;
    fn_09_484c();
    g_9344 = z = 0;
    g_967e = 100;
    fn_06_11ec();
    if (g_932a < g_0992)
        g_0992 = min((int16_t)(g_0992 - g_932a) / 2, g_932a / 4);
    else
        g_0992 = 0;
    if (smarts[main_ship].system_pct[0] != 0)
        g_0992 += 50 - smarts[main_ship].system_pct[0] / 2;
    if (g_9346 != -1)
        g_0992 += 100;
    g_0994 = 0;
    if (g_94b0 == 0) {
        for (i = 0; i < 4; i++)
            g_0992 += dir_records[cur_dir_record].f_0a0[i] * cost[i];
        for (i = 0; i < 2; i++)
            g_0992 += dir_records[cur_dir_record].f_0a7[i] * (g_4d90[(int)dir_records[cur_dir_record].f_0ab[i]].f_05 + 3);
    }
    if ((int16_t)(g_932a * 2) / 3 > g_0992) {
        for (k = 0; k < 2; k++) {
            best2 = 0;
            bestidx2 = -1;
            if (pilots == 0)
                continue;
            if ((int16_t)(g_0994 * 100 + g_0992) >= (int16_t)(g_932a * 2) / 3)
                continue;
            for (i = 0; i < 8; i++) {
                j = cnt = 0;
                for (; j < 3; j++)
                    if (pilots[player_pilot].team != i && g_4eec[i][j] == player_pilot)
                        cnt++;
                for (l = 0; l < g_0994; l++)
                    if ((int16_t)(g_4f1c[l] + i) == 0)
                        cnt = 0;
                if (best2 <= cnt && cnt != 0 && (best2 < cnt || rand() & 1)) {
                    best2 = cnt;
                    bestidx2 = i;
                }
            }
            if (best2 > 0 && rand() % 100 < (int16_t)((wave_number - g_4fd0[bestidx2][0] - g_0994 * 3) * 10 + best2 * 35 + 25)) {
                g_4f1c[g_0994] = -bestidx2;
                g_0994++;
                g_0992 += 30;
            }
        }
        best2 = 0;
        bestidx2 = -1;
        if (pilots && (int16_t)(g_0994 * 75 + g_0992) < (int16_t)(g_932a * 2) / 3) {
            for (i = 1; i < g_931a; i++) {
                for (j = 0; j < 5; j++) {
                    if (pilots[i].f_17[j] == player_pilot && pilots[i].f_12[j] <= 5 && pilots[i].f_08[j] > 4
                        && pilots[i].team != pilots[main_ship].team) {
                        if (pilots[i].system_pct[0] <= 0)
                            pilots[i].f_08[j] = pilots[i].f_17[j] = -1;
                        else if (pilots[i].f_08[j] > best2) {
                            bestidx2 = i;
                            best2 = pilots[i].f_08[j];
                        }
                    }
                }
            }
            if (best2 != 0 && rand() % 100 < (int16_t)(best2 + 40)) {
                g_4f1c[g_0994] = bestidx2;
                g_0994++;
                g_0992 += 30;
            }
        }
        if (smarts[main_ship].resources > 400 && (int16_t)((int16_t)(g_932a * 3) / 5 - g_0994 * 50) > g_0992) {
            int16_t chance;

            chance = min((int16_t)(smarts[main_ship].resources / 25 - smarts[main_ship].system_pct[0] / 5 + (g_9334 + 10) * 2
                         - g_0992 / 5 - g_0994 * 35 + g_9000 * 3), 75);
            if (rand() % 100 < chance) {
                g_0992 += 25;
                g_4f1c[g_0994] = -100;
                g_0994++;
            }
            if (rand() % 250 < chance && (int16_t)((int16_t)(g_932a * 3) / 5 - g_0994 * 45) > g_0992) {
                g_0992 += 30;
                g_4f1c[g_0994] = -100;
                g_0994++;
            }
        }
    }
    g_9320 = -1;
    if (g_9334 == 0 && g_94b0 != 0) {
        if (wave_number == 0) {
            g_0986[0] = g_9320 = 0;
            budget = rand() % 20 + 30;
            g_9338 = session_helper_groups = 0;
        } else if (g_0986[2] && rand() % 2 == 1) {
            g_9320 = 2;
            g_0986[2] = 0;
            budget = rand() % 20 + 20;
            g_9338 = 1;
        } else if (g_0986[4] && rand() % 2 == 1) {
            g_9320 = 4;
            g_0986[4] = 0;
            budget = rand() % 20 + 50;
            g_9338 = 0;
        } else if (g_0986[3] && rand() % 2 == 1) {
            g_9320 = 3;
            g_0986[3] = 0;
            g_9338 = rand() % 2 + 1;
            budget = rand() % (int16_t)((3 - g_9338) * 10) + 20;
        } else if (g_0986[5] != 0) {
            g_9320 = 5;
            g_0986[5]--;
            g_9338 = rand() % 2 + 1;
            budget = rand() % (int16_t)((3 - g_9338) * 10) + 20;
        } else if (g_0986[2]) {
            g_9320 = 2;
            g_0986[2] = 0;
            budget = rand() % 15 + 25;
            g_9338 = rand() % 2 + 1;
        } else if (g_0986[4]) {
            g_9320 = 4;
            g_0986[4] = 0;
            budget = rand() % 40 + 40;
            g_9338 = 1;
        } else
            g_9334 = 1;
    }
    if (wave_number < 5 && g_9320 == -1) {
        g_9320 = 5;
        g_0986[5]--;
        budget = rand() % 15 + 30;
        g_9338 = rand() % 2 + 1;
    }
    if (g_94b0 == 0 && g_9320 != 6)
        g_9320 = -1;
    if (g_9334 != 0 && g_94b0 != 0) {
        session_helper_groups = 1;
        switch (sw = rand() % 5) {
        case 1:
            g_9338 = rand() % 3;
            budget = rand() % (int16_t)((6 - g_9338) * 5) + g_9334 * 4 + 9;
            if (budget > 35)
                g_9334 = (int16_t)(g_9334 - 2) < 1 ? 1 : g_9334 - 2;
            else
                g_9334--;
            break;
        case 0:
            g_9338 = rand() % 1 + 2;
            budget = rand() % (int16_t)((8 - g_9338) * 5) + g_9334 * 2 + 5;
            break;
        case 2:
            g_9338 = rand() % 2 + 2;
            budget = rand() % (int16_t)((7 - g_9338) * 5) + 5;
            if (rand() & 1)
                session_helper_groups = 2;
            else
                g_9334--;
            break;
        case 3:
            budget = rand() % 25 + 10;
            g_9338 = 2;
            g_9334 += 6;
            break;
        case 4:
            g_9338 = rand() % 2 + 2;
            budget = rand() % (int16_t)(18 - g_9338 * 4) + (g_9334 + 4) * 3;
            g_9334++;
            break;
        }
        if (g_9332 < 2 && rand() % 6 < 4)
            session_helper_groups--;
        g_9320 = rand() % 8 - 2;
        if (g_9320 == 4) {
            budget += budget / 2;
            if (g_9338 > 2)
                g_9338--;
        }
    }
    if (ini_complex >= 3)
        budget = (int16_t)(budget * ini_complex) / 2;
    if ((int16_t)(g_932a * 4) / 5 - 20 < g_0992)
        g_9320 = 0;
    if (g_94b0 == 0 && dir_records[cur_dir_record].f_0ad < 0 && g_38c9 == ':')
        flag = 1;
    else
        flag = 0;
    if ((g_94b0 != 0 && (str_ends_with(g_6990, game_dir) != 0 || ((int16_t)(wave_number - g_94ca) > 4 && g_38c9 == ':'))
        && g_94a6 < 25) || flag) {
        if (str_ends_with(g_6990, game_dir) != 0
            || (rand() % 100 < (int16_t)((wave_number - g_94ca - 3) * 2 + g_9334 / 2)
               && smarts[main_ship].system_pct[0] > 50 && smarts[main_ship].system_pct[2] > 50)
            || flag) {
            int16_t kind;
            int16_t sub;

            if (flag) {
                kind = -(dir_records[cur_dir_record].f_0ad + 1);
                dir_records[cur_dir_record].f_0ad = 1;
            } else
                kind = rand() % 3;
            g_9320 = 6;
            sub = rand() % 3 + 1;
            race_laps = ((rand() & 1) + 1) * 5;
            if (race_laps == 10 && rand() % 5 == 3)
                race_laps = 1;
            g_9eb4 = 0;
            race_laps = port_race_laps(race_laps);
            race_mode = kind * 4 + sub + 1;
            if (g_967c == 0) {
                if (g_9334 < 5 && g_9000 < 2)
                    g_94aa = 5;
                else
                    g_94aa = 4;
                goto mix;   /* gotos: layout only; the game keeps the shared
                             * escort tail inside the second branch */
            } else if (g_967c < 3) {
                if (g_9000 < 2 && g_967c == 1 && rand() % 6 < 2 && g_9334 < 5)
                    g_94aa = 5;
                if (g_9334 < 9 && g_9000 == 0)
                    g_94aa = 4;
                else if ((g_9334 < 7 && g_9000 == 1) || rand() % 5 == 1)
                    g_94aa = 4;
                else if (g_9334 > 7 && g_9000 == 2 && rand() % 6 < 2) {
                    g_94aa = 1;
                mix:
                    g_94a8 = 0;
                    if (g_967c > 1 && rand() % 6 < 3 && g_94aa != 0) {
                        if (sub < 3 && g_9334 > 6 && g_967c > 3 && rand() % 6 < 4) {
                            g_94a8 = 2;
                            goto out;
                        }
                        goto one;
                    }
                    goto out;
                } else if (rand() % 6 < 3)
                    g_94aa = 2;
                else
                    g_94aa = 3;
                goto mix;
            } else if (g_967c < 4) {
                if (g_9000 == 2 && g_9334 > 7 && (rand() & 1) == 0)
                    g_94aa = 1;
                else if (g_9000 < 2 && rand() % 6 < 2 && g_9334 < 5)
                    g_94aa = 4;
                else if (rand() % 6 < 3)
                    g_94aa = 3;
                else
                    g_94aa = 2;
                goto mix;
            } else {
                if ((g_967c <= 6 && g_9000 != 2) || rand() % 6 >= 3)
                    g_94aa = 1;
                else
                    g_94aa = 0;
                goto mix;
            }
        one:
            g_94a8 = 1;
        }
    }
out:
    nfree = 0;
    for (i = 0; i < 8; i++)
        if (object_records[0][i].f_18 == 0)
            nfree++;
    if (g_9432 > 600 && g_9334 != 0 && g_9338 < 3) {
        g_9338++;
        g_9334++;
    }
    if (g_9432 > 850 && g_9334 != 0 && g_9338 < 4) {
        g_9338++;
        g_9334++;
    }
    if (nfree < 5 && g_9338 > 2) {
        g_9338--;
        if (nfree < 3 && g_9338 > 4)
            g_9338--;
    }
    budget = (int16_t)((detail_level + 3) * budget * 20) / 100;
    if (in_demons_gate != 0 || g_9320 == 7) {
        budget = 0;
        if (in_demons_gate != 0)
            g_9320 = 0;
        g_932c = 0;
    }
    if (g_932c && wave_number && g_9338 < 5)
        g_9338++;
    if (wave_number == 1)
        session_helper_groups = g_9338 = 1;
    if (g_0994 > g_9338)
        g_9338 = g_0994;
    if (race_mode != 0) {
        g_9320 = 6;
        budget = g_932c = 0;
        g_9338 = (int16_t)(race_mode - 1) % 4;
        g_9322 = (int16_t)(race_mode - 1) / 4;
        fn_10_320a();
        g_9eb4 = 0;
        session_helper_groups = 0;
    }
    if (duel_mode != 0) {
        g_9320 = 7;
        g_9338 = (int16_t)(duel_mode - 1) % 4;
        session_helper_groups = 0;
        g_6670[0].f_12 = 1200;
        g_6670[0].f_16 = 80;
    }
    object_live_counts[4] = rand() % (int16_t)((g_9338 + 1) * 4);
    if (object_live_counts[4] < 3)
        object_live_counts[4] = 3;
    if (g_9320 == 4)
        object_live_counts[4] += rand() % 15 + 9;
    if (rand() % 25 == 4 && detail_level > 1)
        object_counts[4] = object_live_counts[4] = 17;
    else
        object_counts[4] = object_live_counts[4];
    if (in_demons_gate != 0)
        object_counts[4] = object_live_counts[4] = 1;
    else if (g_9320 == 6)
        object_counts[4] = object_live_counts[4] = g_9ebf[g_9322];
    ok = 0;
    for (i = 0; i < 5; i++)
        (&g_933a[0])[i] = 0;
    if (g_9320 == 3)
        g_933e = 5;
    if (g_9320 == 2)
        g_9340 = 5;
    if (g_9320 == 5)
        g_9342 = 5;
    if (g_94b0 != 0 || race_mode != 0) {
        do {
            do {
                do {
                    ok = 1;
                    r = rand() % 5;
                    if (cost[r] > (int16_t)(g_9334 + 2))
                        ok = 0;
                    if (cost[r] > g_9334 && rand() % 5 < 3)
                        ok = 0;
                    if (g_9334 == 0)
                        ok = 1;
                    if ((r == 1 || r == 0) && (int16_t)(g_933c + g_933a[0]) > 120) {
                        ok = 0;
                        sumcost = budget;
                    }
                } while (!ok);
                (&g_933a[0])[r]++;
                if ((g_9320 == 1 || g_9320 == 4) && (r == 0 || r == 1))
                    (&g_933a[0])[r] += 2;
                else if (g_9320 == 2 && r == 3)
                    (&g_933a[0])[r] += 3;
                else if (g_9320 == 3 && r == 2)
                    (&g_933a[0])[r] += 3;
                else if (g_9320 == 5 && r == 4)
                    (&g_933a[0])[r] += 3;
                else if (g_9320 == 4)
                    (&g_933a[0])[r]++;
                if ((g_9320 == 0 && (r == 2 || r == 3 || r == 4))
                    || (g_9320 != 2 && g_9320 != -1 && r == 3 && g_9334 < 3))
                    (&g_933a[0])[r]--;
                sumcost = 0;
                for (i = 0; i < 5; i++)
                    sumcost += cost[i] * (&g_933a[0])[i];
                if ((int16_t)((g_9338 * 2 + g_0994) * 15 + sumcost + g_0992) > (int16_t)(g_932a * 3) / 4)
                    sumcost = budget + 1;
            } while (budget > sumcost);
            ok2 = 1;
            for (i = 0; i < 5; i++) {
                if ((&g_933a[0])[i] > 0 && (&g_933a[0])[i] < min(budget / 12, 5) && i != 1) {
                    cost[i] = 100;
                    ok2 = (&g_933a[0])[i] = 0;
                }
            }
        } while (!ok2);
        /* POINT views: CL zeroes each pair with one dword store [layout] */
        VIEW(POINT_u, g_4ee0, 0).x = VIEW(POINT_u, g_4ee0, 0).y = 0;
        VIEW(POINT_u, g_4ee0, 4).x = VIEW(POINT_u, g_4ee0, 4).y = 0;
        if (g_9320 == 6) {
            for (i = 0; i <= 4; i++)
                (&g_933a[0])[i] = 0;
            (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).n2 = (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).t6[g_9322];
            (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).n4 = (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).t9[g_9322] - (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).t6[g_9322];
            if (g_9000 > 1 && g_94a8 > 0)
                (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).n6 = (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).tc[g_9322];
            else
                (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).n6 = 0;
            (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).b5 = -1;
            g_933e = g_9ea2 + g_9ea4;
            g_9342 = (VIEW(struct {
        int16_t n2;
        int16_t n4;
        int16_t n6;
        char p8[12];
        char b4;
        char b5;
        char t6[3];
        char t9[3];
        char tc[3];
    }, g_9ea2, 0)).n6;
            if (g_92e0) {
                GlobalUnlock(g_92e0);
                g_3d4c = 0;
                GlobalFree(g_92e0);
                g_92e0 = 0;
            }
            g_92e0 = GlobalAlloc(0x42, ((int32_t)race_laps * g_9ea2 + 1) * (int16_t)(g_9338 + 1) * 4);
            g_3d4c = (DWORD *)GlobalLock(g_92e0);
        }
        if (g_9342 != 0) {
            if (g_9342 > 5) {
                g_4ee0[0] = rand() % g_9342 + 1;
                g_4ee0[1] = g_9342 - g_4ee0[0];
            } else {
                g_4ee0[0] = g_9342;
                g_4ee0[1] = 0;
            }
            for (i = 0; i < 2; i++) {
                best = -1000;
                bestidx = -1;
                for (j = 1; j < 13; j++) {
                    if (g_4d90[j].f_00 == 2) {
                        score = rand() % 90 + 50;
                        if (g_9334 == 0) {
                            if (g_1822[j] == 0)
                                score += 50;
                            if (g_4d90[j].f_05 > 5)
                                score += -20 * g_4d90[j].f_05;
                        } else if (g_4d90[j].f_05 > g_9334)
                            score += (g_9334 - g_4d90[j].f_05) * 35;
                        if (g_9320 == 6 && g_9f3a[g_9322][g_94a8 - 1] == j)
                            score += 1000;
                        score += g_4d90[j].f_07 * 5;
                        if (g_4d90[j].f_03 == 5 && g_9320 == 4)
                            score += 35;
                        if (score > best) {
                            best = score;
                            bestidx = j;
                        }
                    }
                }
                g_4ed4[i] = bestidx;
                g_1822[bestidx] = 1;
            }
            if (g_4ed4[1] == g_4ed4[0]) {
                g_4ee0[0] += g_4ee0[1];
                g_4ee0[1] = g_4ed4[1] = 0;
            }
        }
        g_9342 = g_4ee0[1] + g_4ee0[0];
        if (g_933e != 0) {
            if (g_9320 == 6) {
                g_4ee4 = g_9ea2;
                *(&g_4ee4 + 1) = g_9ea4;
            } else if (g_933e > 5) {
                g_4ee4 = rand() % g_933e + 1;
                *(&g_4ee4 + 1) = g_933e - g_4ee4;
            } else {
                g_4ee4 = g_933e;
                *(&g_4ee4 + 1) = 0;
            }
            for (i = 0; i < 2; i++) {
                if (g_9320 == 6) {
                    g_4ee8[0] = 3;
                    g_4ee8[1] = 4;
                } else {
                    best = -1000;
                    bestidx = -1;
                    for (j = 1; j < 13; j++) {
                        if (g_4d90[j].f_00 == 1) {
                            score = rand() % 50 + 40;
                            if (g_4d90[j].f_05 > g_9334)
                                score += (g_9334 - g_4d90[j].f_05) * 20;
                            if (g_9320 == 4 && g_4d90[j].f_03 == 5)
                                score += 50;
                            if (j == 3 || j == 4)
                                score = -1500;
                            if (score > best) {
                                best = score;
                                bestidx = j;
                            }
                        }
                    }
                    g_4ee8[i] = bestidx;
                }
            }
        }
        for (i = 0; i < 5; i++)
            dir_records[cur_dir_record].f_0a0[i] = (&g_933a[0])[i];
        for (i = 0; i < 2; i++) {
            dir_records[cur_dir_record].f_0a7[i] = (&g_4ee0[0])[i];
            dir_records[cur_dir_record].f_0a9[i] = g_4ee8[i];
            dir_records[cur_dir_record].f_0a5[i] = (&g_4ee4)[i];
            dir_records[cur_dir_record].f_0ab[i] = g_4ed4[i];
        }
        g_9318 = 1;
        if (wave_number > 1 && rand() & 1 && in_demons_gate == 0 && g_9320 != 6 && g_9320 != 7) {
            g_9318++;
            if (wave_number > 3 && rand() % 10 == 1) {
                g_9318++;
                if (wave_number > 7 && rand() % 5 == 1)
                    g_9318++;
            }
        }
    } else {
        for (i = 0; i < 5; i++)
            (&g_933a[0])[i] = dir_records[cur_dir_record].f_0a0[i];
        for (i = 0; i < 2; i++) {
            (&g_4ee0[0])[i] = dir_records[cur_dir_record].f_0a7[i];
            g_4ee8[i] = dir_records[cur_dir_record].f_0a9[i];
            (&g_4ee4)[i] = dir_records[cur_dir_record].f_0a5[i];
            g_4ed4[i] = dir_records[cur_dir_record].f_0ab[i];
        }
        for (i = 0; i < 10; i++) {
            if ((BYTE)dir_records[cur_dir_record].f_232[i] > object_counts[8])
                dir_records[cur_dir_record].f_232[i] = dir_records[cur_dir_record].f_23c[i] = 0;
            g_4f2c[i].first = dir_records[cur_dir_record].f_232[i];
            g_4f2c[i].f_02 = dir_records[cur_dir_record].f_23c[i];
            g_4f2c[i].radius = dir_records[cur_dir_record].f_246[i] * 80;
            g_4f2c[i].f_06 = dir_records[cur_dir_record].f_250[i];
            g_4f2c[i].f_08 = dir_records[cur_dir_record].f_25a[i];
            g_4f2c[i].f_0a = dir_records[cur_dir_record].f_26f[i];
            g_4f2c[i].f_0e = dir_records[cur_dir_record].f_265[i];
        }
        g_9344 = dir_records[cur_dir_record].f_264;
        g_9318 = dir_records[cur_dir_record].f_0ad;
    }
    fn_06_72d8(5, 5);
    g_94c4 = 0;
    g_9330 = 1;
    if (g_94b0 != 0) {
        for (i = 0; i < 4; i++)
            g_0992 += cost[i] * (&g_933a[0])[i];
        for (i = 0; i < 2; i++)
            if ((&g_4ee0[0])[i])
                g_0992 += (g_4d90[g_4ed4[i]].f_05 + 3) * (&g_4ee0[0])[i];
    }
    if (wave_number < 1)
        g_932e = 0;
    else
        g_932e = rand() % 3 + g_9334 / 2 - 1;
    if (g_932e < 0)
        g_932e = 0;
    if (detail_level > 2 && g_932e > 4)
        g_932e = 4;
    else if (detail_level == 2 && g_932e > 3)
        g_932e = 3;
    else if (detail_level <= 1 && g_932e > 2)
        g_932e = 2;
    if (in_demons_gate != 0 || g_9320 == 6)
        g_932e = 0;
    if (g_9320 != 6 && g_9320 != 7 && in_demons_gate == 0) {
        if ((int16_t)(g_9338 * -40 - g_0992 + g_932a) > 50)
            g_9338 += 2 >= rand() % ((int16_t)(g_9338 * -40 - g_0992 + g_932a + 60) / 50)
                ? rand() % ((int16_t)(g_9338 * -40 - g_0992 + g_932a + 60) / 50) : 2;
        if (g_9338 > 5)
            g_9338 = 5;
        if ((int16_t)(g_9338 * 45 + g_0992) > g_932a)
            g_9338 += (int16_t)(g_0992 - g_932a) / 45;
        if (g_0994 > g_9338)
            g_9338 = g_0994;
    }
}

/* Sets up a level: display scale from the INI file, object tables and the
 * per-type builders, with progress steps (fn_09_27da) [inferred]. */
/* DS:9406 and DS:92ec are int[15] per-type tables [inferred]; written as
 * arrays so CL does not sink the zero stores past them. */
                                                                                  
/* 9:22b4 */
void fn_09_22b4(int16_t a)
{
    int16_t i;
    int16_t j;
    char buf[40];
    char buf2[40];
    int16_t cur;
    int16_t v;
    (void)a;

    ship_type = 14;
    g_9326 = g_0d24 = 0;
    g_9328 = 5;
    g_934a = 3;
    g_6e38[1].f_1a.b = -1;
    draw_loading_gauge(1);
    if (g_92e6 == 0) {
        LoadString(lang_module, 0x383, buf, 40);
        lstrcat(buf, "...");
        draw_letters(2, 6, 0x200ff00L, LO16(view_size) / 2, (int16_t)(client_height * 3) / 4 + 20, buf);
        if (g_90f8 && g_8e5e) {
            cur = display_size;
            v = GetPrivateProfileInt(app_name, "DScale", 0, ini_name);
            if (v == 0) {
                if ((rand() & 1) || display_size == 2) {
                    cur = rand() % 3;
                    if (cur == display_size && cur == 2)
                        cur = 1;
                }
            } else
                cur = v - 1;
            if (cur != display_size) {
                g_92e2 = 1;
                display_size = cur;
                int_to_str(cur, buf2);
                WritePrivateProfileString(app_name, "Size", buf2, ini_name);
            }
        }
        if (g_92e2) {
            display_size = GetPrivateProfileInt(app_name, "Size", 1, ini_name);
            view_shift = 4 - display_size;
            free_mem_dcs(1);
            fn_10_5c42();
        }
        g_92e2 = 0;
    }
    if (wave_number == 0)
        fn_09_2828();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 5; j++)
            smarts[i].f_044[j] = 0;
        for (j = 0; j < 8; j++)
            smarts[i].f_0c2[j] = smarts[i].f_13e[j] = 0;
    }
    for (i = 0; i < 8; i++)
        g_937a[i] = 0;
    fn_09_3202();
    if (g_9432 > 250)
        g_9432 = (int16_t)(g_9432 * 7) / 10;
    else
        g_9432 = (int16_t)(g_9432 * 9) / 10;
    (object_live_counts[0]) = 8;
    ((&object_live_counts[0])[g_9328]) = (object_live_counts[2]) = (object_live_counts[1]) = 0;
    g_92ea = 14;
    object_counts[0] = 8;
    object_counts[1] = 2;
    object_counts[2] = g_932e * 8;
    object_counts[g_9328] = (object_live_counts[13]) = (object_live_counts[11]) = (object_live_counts[10]) = (object_live_counts[7]) = (object_live_counts[6]) = 0;
    object_counts[7] = object_counts[6] = 1;
    object_counts[11] = object_counts[10] = 3;
    object_counts[13] = 0;
    object_counts[3] = (object_live_counts[3]) = g_933c + g_933a[0];
    object_counts[8] = (object_live_counts[8]) = g_933e + g_9342;
    object_counts[9] = (object_live_counts[9]) = g_9340;
    g_92ea = g_933a[0];
    if ((object_live_counts[3]) > 127) {
        (object_live_counts[3]) = 120;
        object_counts[3] = 920;
        g_933c = g_933a[0] = 60;
    }
    (object_live_counts[8]) += g_9318 * 2;
    object_counts[12] = (object_live_counts[12]) = g_9318 * 2;
    object_counts[8] += g_9318 * 2;
    if (object_counts[8] > 80)
        object_counts[8] = (object_live_counts[8]) = 80;
    if (in_demons_gate) {
        g_9326 = 1;
        g_9338 = session_helper_groups = (object_live_counts[3]) = 0;
    }
    if (g_9320 == 6) {
        (object_live_counts[3]) = 0;
        (object_live_counts[2]) = 0;
        object_counts[2] = 0;
        if (g_9000 == 2 || (g_9000 == 1 && g_9334 > 8))
            g_9348 = 1;
        else if ((g_9000 == 0 && g_9334 > 3) || g_9334 < 4)
            g_9348 = 2;
        else
            g_9348 = 3;
    }
    for (i = 0; i <= ship_type; i++) {
        GlobalUnlock(object_record_handles[i]);
        object_record_handles[i] = GlobalReAlloc(object_record_handles[i], (int32_t)(object_counts[i] < 1 ? 1 : object_counts[i]) * (int32_t)sizeof *object_records[0], 0x42);
        object_records[i] = (REC_70 *)GlobalLock(object_record_handles[i]);
    }
    pump_sound();
    fn_10_0b94();
    fn_10_069a();
    draw_loading_gauge(4);
    pump_sound();
    if (g_3a00 == 0) {
        fn_10_39a8(1);
        draw_loading_gauge(9);
        pump_sound();
        if (colors_256)
            fn_10_5102();
        else
            fn_10_3a2e();
        draw_loading_gauge(0x3c);
        pump_sound();
        fn_10_5202();
    }
    pump_sound();
    draw_loading_gauge(0x41);
    if (g_932e && surface_dcs[0] == 0)
        fn_10_464a();
    pump_sound();
    draw_loading_gauge(0x46);
    if (colors_256 == 0)
        fn_10_5102();
    else
        fn_10_3a2e();
    draw_loading_gauge(0x4e);
    pump_sound();
    fn_10_3ea2();
    draw_loading_gauge(0x51);
    pump_sound();
    fn_10_565a();
    draw_loading_gauge(0x53);
    pump_sound();
    if (object_live_counts[9]) {
        fn_10_58ce(1);
        pump_sound();
    }
    draw_loading_gauge(0x58);
    fn_10_561a();
    pump_sound();
    draw_loading_gauge(0x61);
    fn_10_42ee();
    pump_sound();
    if (g_9320 == 6)
        race_marker_strip();
    pump_sound();
    if (g_103a)
        g_103a = 0;
    draw_loading_gauge(100);
    g_964a = 0;
    play_sound(0x6e);
    if (g_92e6 == 0)
        PatBlt(main_dc, LO16(view_size) / 4 - 2, (int16_t)(client_height * 3) / 4 - 12, LO16(view_size) / 2 + 4, 0x46, BLACKNESS);
    g_92e6 = 1;
    g_94e2 = (g_9340 + g_9342) * 2 + g_933c + g_933e + g_933a[0];
}
