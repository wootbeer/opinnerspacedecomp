/* INSPACE.EXE segment 11 (selector 1050): functions that near-call some
 * of seg11.c's functions but far-call others (11:1bcc far-calls 11:4c72,
 * 11:aece far-calls 11:3cc2 and 11:2f8c), so they cannot share seg11.c. */
#include "game.h"

/* 0xad-byte records; lowest field seen at DS:96ea [inferred]. */

/* Periodic update of the ships' energy [inferred]. */
/* 11:1bcc */
void fn_11_1bcc(void)
{
    int16_t i;
    int16_t v;

    if (g_5018 != game_score)
        fn_11_04a0(0);
    if (g_1854 < now_ms) {
        g_1854 = now_ms + 300;
        g_93fe = g_93fe == 0;
        fn_11_04a0(1);
    }
    if ((int16_t)(frame_count / 36) != g_934e)
        fn_11_04a0(7);
    if (g_5074 < now_ms) {
        g_5074 = now_ms + 1000;
        for (i = 0; i <= last_smart; i++) {
            if (smarts[i].f_002) {
                v = smarts[i].thrust / -40 - smarts[i].cloaked * 5 + smarts[i].fuel;
                smarts[i].fuel = v < 0 ? 0 : v;
            } else {
                v = smarts[i].fuel - smarts[i].cloaked * 5;
                smarts[i].fuel = v < 0 ? 0 : v;
            }
            if (smarts[i].cloaked) {
                smarts[i].fuel -= 3;
                if (smarts[i].fuel < 0x78) {
                    toggle_cloak(i);
                    fn_03_332e(0x409, 0x418);
                }
            }
            if (smarts[i].weapon[smarts[i].weapon_sel] == 3) {
                if (i == main_ship)
                    object_records[ship_type][i].f_50 += (0x6d - object_records[ship_type][i].f_50) / 2;
                else
                    object_records[ship_type][i].f_50 += (0x6d - object_records[ship_type][i].f_50) / 5;
            }
            object_records[ship_type][i].mass = smarts[i].fuel / 20 + ship_classes[smarts[i].cls].mass;
        }
        fn_11_04a0(6);
        fn_13_2dcc();
    }
    fn_11_1d7c();
}

/* Switch control to the next ship of the same side [inferred]. */
/* 11:aece */
int16_t switch_main_ship(void)
{
    int16_t start;
    int16_t cand;
    int16_t tmp;
    int16_t ok;
    OBJREF r;

    if (g_9320 == 6 || g_9320 == 7)
        return 0;
    ok = g_1032 = 0;
    start = main_ship;
    if (object_records[ship_type][start].f_18 != 0)
        return 0;
    if (in_demons_gate != 0)
        return 0;
    do {
        if (main_ship < last_smart)
            main_ship++;
        else
            main_ship = 0;
        ok = 1;
        if (object_records[ship_type][main_ship].f_18 != 0 || smarts[main_ship].flag == 0)
            ok = 0;
        if (start == main_ship)
            ok = 1;
        else if (ship_classes[smarts[main_ship].cls].team != ship_classes[smarts[start].cls].team)
            ok = 0;
    } while (!ok);
    if (start == main_ship)
        return 0;
    cand = main_ship;
    main_ship = start;
    tmp = smarts[cand].destroyed;
    smarts[cand].destroyed = smarts[main_ship].destroyed;
    smarts[main_ship].destroyed = tmp;
    tmp = smarts[cand].captured;
    smarts[cand].captured = smarts[main_ship].captured;
    smarts[main_ship].captured = tmp;
    show_ship_message(main_ship, ship_type, cand, 0x71);
    main_ship = cand;
    ship_classes[smarts[cand].cls].f_42 = 1;
    r = objref_of(fn_13_2206());
    set_target(main_ship, r.type, r.idx);
    swap16(&smarts[cand].pilot, &smarts[main_ship].pilot);
    player_pilot = smarts[main_ship].pilot;
    g_1e80 = g_1e84 = 0;
    play_mode = 1;
    if (g_951a == 0)
        VIEW(int32_t_u, g_6b50, 0) = VIEW(int32_t_u, object_records[ship_type][start].pos, 0);
    g_951a = 1;
    fn_11_3cc2(main_ship);
    fn_11_ae94();
    fn_11_2f8c();
    return 1;
}
