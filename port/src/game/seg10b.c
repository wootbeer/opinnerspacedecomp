#include "game.h"

/* g_05a0 is declared long in inspace.h; this code reads its two words
 * (world width and height [inferred]). */
                                       
                                       

#define SC(n) ((n) << display_size >> 1)
                                       
                                       

/* 10:3864 */
void fn_10_3864(void)
{
    if (dir_records_handle) {
        if (dir_records) {
            GlobalUnlock(dir_records_handle);
            dir_records = 0;
        }
        GlobalFree(dir_records_handle);
        dir_records_handle = 0;
    }
    if (g_95a4) {
        if (pilots) {
            GlobalUnlock(g_95a4);
            pilots = 0;
        }
        GlobalFree(g_95a4);
        g_95a4 = 0;
    }
    g_931a = cur_dir_record = dir_record_count = 0;
}

/* 10:01fe */
int16_t fn_10_01fe(void)
{
    switch (game_state) {
    case 0:
        fn_15_5932();
        break;
    case 1:
        fn_10_022e(1);
        break;
    }
    return 1;
}

/* Shutdown [inferred]: frees the game's surfaces, DCs and other
 * resources; a != 0 also calls fn_10_7d8e. */
/* 10:022e */
void fn_10_022e(int16_t a)
{
    int16_t i;
    int16_t j;

    g_001a = 1;
    fn_16_631c();
    fn_18_03d6();
    fn_15_14be();
    fn_10_0136();
    fn_10_3864();
    destroy_panel_windows();
    if (a)
        sound_end_once();
    for (i = 0; i <= 14; i++)
        for (j = 0; j < object_counts[i]; j++)
            free_object_mem_dc(i, j);
    fn_09_8908();
    fn_09_699e();
    fn_10_5cfa();
    for (i = 0; i <= 5; i++)
        g_38a4[i].a = g_38a4[i].b = -1;
    for (i = 0; i < 4; i++) {
        if (g_5e98[i]) {
            SelectObject(g_5e98[i], g_5ea0[i]);
            DeleteDC(g_5e98[i]);
            g_5e98[i] = 0;
        }
    }
    for (i = 0; i < 3; i++)
        fn_10_37d0(i);
    fn_10_5c1a();
    fn_09_1092();
    fn_07_49b6();
}

/* 10:0522 */
void free_mem_dcs(int16_t a)
{
    int16_t i;

    for (i = 0; i < 58; i++)
        free_mem_dc(i, a);
}

/* 10:0552 */
void free_mem_dc(int16_t i, int16_t force)
{
    if (surface_dcs[i]) {
        if (!force) {
            if (i == 4 || i == 5 || i == 6 || i == 7)
                return;
            if (i >= 10 && i < 13)
                return;
            if (i == 1 || i == 2 || i == 22 || i == 8 || i == 9 || i == 34)
                return;
        }
        if (surface_old_palettes[i])
            SelectPalette(surface_dcs[i], surface_old_palettes[i], 0);
        SelectObject(surface_dcs[i], surface_old_bitmaps[i]);
        DeleteDC(surface_dcs[i]);
        surface_dcs[i] = 0;
        if (surface_bitmaps[i]) {
            DeleteObject(surface_bitmaps[i]);
            surface_bitmaps[i] = 0;
        }
    }
}

/* 10:1eb6 */
void fn_10_1eb6(int16_t a)
{
    int16_t i;

    i = a + 40;
    if (surface_dcs[i]) {
        if (surface_old_palettes[i])
            SelectPalette(surface_dcs[i], surface_old_palettes[i], 0);
        SelectObject(surface_dcs[i], surface_old_bitmaps[i]);
        DeleteDC(surface_dcs[i]);
        surface_dcs[i] = 0;
        if (surface_bitmaps[i]) {
            DeleteObject(surface_bitmaps[i]);
            surface_bitmaps[i] = 0;
        }
    }
}

/* 10:061a */
void fn_10_061a(void)
{
    int16_t i;

    for (i = 0; i < 58; i++) {
        if (surface_dcs[i]) {
            if (surface_old_palettes[i])
                SelectPalette(surface_dcs[i], surface_old_palettes[i], 0);
            SelectObject(surface_dcs[i], surface_old_bitmaps[i]);
            DeleteDC(surface_dcs[i]);
            surface_dcs[i] = 0;
            if (surface_bitmaps[i]) {
                DeleteObject(surface_bitmaps[i]);
                surface_bitmaps[i] = 0;
            }
        }
    }
}

/* 10:1f30 */
void fn_10_1f30(int16_t a, int16_t b)
{
    int16_t i;
    int16_t j;
    HDC dc;
    HBITMAP bm;
    HBITMAP old;
    HPALETTE pal = 0;

    j = b + 40;
    i = a + 40;
    dc = surface_dcs[i];
    bm = surface_bitmaps[i];
    old = surface_old_bitmaps[i];
    pal = surface_old_palettes[i];
    surface_dcs[i] = surface_dcs[j];
    surface_bitmaps[i] = surface_bitmaps[j];
    surface_old_bitmaps[i] = surface_old_bitmaps[j];
    surface_old_palettes[i] = surface_old_palettes[j];
    surface_dcs[j] = dc;
    surface_bitmaps[j] = bm;
    surface_old_bitmaps[j] = old;
    surface_old_palettes[j] = pal;
}

/* 10:37d0 */
void fn_10_37d0(int16_t i)
{
    if (g_915c[i].f_0c) {
        SelectObject(g_915c[i].f_0c, g_915c[i].f_14);
        if (game_palette)
            SelectPalette(g_915c[i].f_0c, g_915c[i].pal, 0);
        DeleteDC(g_915c[i].f_0c);
        DeleteObject(g_915c[i].f_10);
        g_915c[i].f_0c = 0;
    }
    if (g_915c[i].f_0e) {
        SelectObject(g_915c[i].f_0e, g_915c[i].f_16);
        DeleteDC(g_915c[i].f_0e);
        DeleteObject(g_915c[i].f_12);
        g_915c[i].f_0e = 0;
    }
}

/* 10:1620 */
void fn_10_1620(int16_t i)
{
    int16_t w;
    int16_t j;
    int16_t r;
    int16_t ang;

    w = ship_classes[i].f_2a;
    r = ship_classes[i].f_02;
    for (j = 0, ang = 270; j < 16; j++, ang -= j % 2 + 22) {
        g_7ba0[i][j].x = (int16_t)(cos_deg(ang) * r) / 127 + w / 2;
        g_7ba0[i][j].y = w / 2 + (int16_t)(sin_deg(ang) * r) / -127;
    }
}

/* 10:1460 */
void fn_10_1460(int16_t i)
{
    int16_t w;
    int16_t j;
    int16_t r;
    int16_t ang;

    w = ship_classes[i].f_2a;
    r = ship_classes[i].f_00 + 3;
    for (j = 0, ang = 450; j < 16; j++, ang -= j % 2 + 22) {
        g_7b60[i][j].x = (int16_t)(cos_deg(ang) * r) / 128 + w / 2;
        g_7b60[i][j].y = w / 2 - (int16_t)(sin_deg(ang) * r) / 128;
    }
}

/* 10:069a */
void fn_10_069a(void)
{
    int16_t i;

    for (i = 0; i < object_counts[2]; i++) {
        object_records[2][i].f_18 = 1;
        g_52ec[i].f_10 = -1;
        g_52ec[i].f_12 = 0;
        g_52ec[i].f_14 = 0;
        g_52ec[i].f_08 = 0;
        g_52ec[i].f_0a = 0;
        switch (i / 8) {
        case 0:
            g_52ec[i].f_16 = 0x11;
            break;
        case 1:
            g_52ec[i].f_16 = 0xd;
            break;
        case 2:
            g_52ec[i].f_16 = 0xb;
            break;
        case 3:
            g_52ec[i].f_16 = 9;
            break;
        }
    }
}

/* 10:0136 */
void fn_10_0136(void)
{
    int16_t i;

    play_music(-1, 1);
    fn_15_1328(1);
    free_mem_dcs(0);
    fn_06_626c();
    delete_color_brushes();
    if (g_929a) {
        SelectObject(g_929a, g_9296);
        if (g_92a0)
            SelectPalette(g_929a, g_92a0, 0);
        DeleteDC(g_929a);
        DeleteObject(g_9294);
        g_929a = g_9294 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (g_3820[i]) {
            DeleteObject(g_3820[i]);
            g_3820[i] = 0;
        }
        if (g_5ea8[i]) {
            DeleteObject(g_5ea8[i]);
            g_5ea8[i] = 0;
        }
    }
}

/* Loads the 8x8 int table g_3824 from resource 0x87 of type 0x15e0 in
 * library g_9210. */
/* 10:38e0 */
void fn_10_38e0(void)
{
    int16_t i;
    int16_t j;
    int16_t k;
    HGLOBAL hg = 0;
    HRSRC hr;
    int16_t *p;

    p = 0;
    hr = FindResource(ispace_dll, MAKEINTRESOURCE(0x87), MAKEINTRESOURCE(0x15e0));
    if (hr) {
        SizeofResource(ispace_dll, hr);
        hg = LoadResource(ispace_dll, hr);
        if (hg)
            p = (int16_t *)LockResource(hg);
    }
    for (i = k = 0; i < 8; i++)
        for (j = 0; j < 8; j++, k++)
            team_relations[i][j] = p[k];
    if (p) {
        GlobalUnlock(hg);
        p = 0;
    }
    if (hg)
        FreeResource(hg);
}

/* Frees surfaces 23..27 (g_39e8 DCs) whose key in g_38a4 matches neither
 * of the two entries g_4ed4[0..1]. */
/* 10:1dd8 */
void fn_10_1dd8(void)
{
    int16_t i;
    int16_t j;
    int16_t found;

    for (i = 23; i < 28; i++) {
        if (surface_dcs[i]) {
            for (j = found = 0; j < 2; j++)
                if (g_4d90[g_4ed4[j]].f_10 == g_38a4[i - 23].b &&
                    g_4d90[g_4ed4[j]].f_0e == g_38a4[i - 23].a &&
                    g_4d90[g_4ed4[j]].f_01 == g_38a4[i - 23].c)
                    found = 1;
            if (!found) {
                if (surface_old_palettes[i])
                    SelectPalette(surface_dcs[i], surface_old_palettes[i], 0);
                SelectObject(surface_dcs[i], surface_old_bitmaps[i]);
                DeleteDC(surface_dcs[i]);
                g_38a4[i - 23].a = g_38a4[i - 23].b = surface_dcs[i] = 0;
                if (surface_bitmaps[i]) {
                    DeleteObject(surface_bitmaps[i]);
                    surface_bitmaps[i] = 0;
                }
            }
        }
    }
}

/* Fills g_7be0[i][k] (k = 0, 1) with 16 points of an ellipse with radii
 * g_96d2[i].f68[k], centred in a g_96d2[i].f2a square. */
/* 10:1502 */
void fn_10_1502(int16_t i)
{
    int16_t w;
    int16_t j;
    int16_t k;
    int16_t rx[2];
    int16_t ry[2];
    int16_t ang;

    w = ship_classes[i].f_2a;
    for (j = 0; j < 2; j++) {
        rx[j] = VIEWP(POINT_u *, ship_classes[i].f_68, 0)[j].x;
        ry[j] = VIEWP(POINT_u *, ship_classes[i].f_68, 0)[j].y;
    }
    for (k = 0; k < 2; k++) {
        for (ang = j = 0; j < 16; j++, ang += j % 2 + 22) {
            g_7be0[i][k][j].x = w / 2 + (int16_t)(cos_deg(ang) * rx[k] - sin_deg(ang) * ry[k]) / 128;
            g_7be0[i][k][j].y = (int16_t)(cos_deg(ang) * ry[k] + sin_deg(ang) * rx[k]) / 128 + w / 2;
        }
    }
}

/* Fills the 28 0x50-byte records at DS:2f4c with their start values;
 * f3e depends on g_920c == 3 [inferred: difficulty]. Records without
 * that difference still test it with two equal arms: CL merges equal
 * constant stores within a basic block, and these tests are what keep
 * the game's per-record grouping [inferred]. */
/* 10:1fb2 */
void fn_10_1fb2(void)
{
    weapon_types[0].name_id = 0xba;
    weapon_types[0].f_30 = 0xa;
    weapon_types[0].f_12 = 0;
    weapon_types[0].f_0c = 0;
    weapon_types[0].f_0a = 0;
    weapon_types[0].f_4a = 0;
    weapon_types[0].f_3a = 0;
    weapon_types[0].f_38 = 0;
    weapon_types[0].f_32 = 0;
    weapon_types[0].f_34 = 0;
    weapon_types[0].fuel_cost = 0;
    weapon_types[0].f_4e = 0;
    if (registration_state == 3)
        weapon_types[0].f_3e = -1;
    else
        weapon_types[0].f_3e = -1;
    weapon_types[5].f_0c = 1;
    weapon_types[5].f_0a = 0xbf;
    weapon_types[5].name_id = 0xbf;
    weapon_types[5].f_30 = 7;
    weapon_types[5].f_28 = 0x15e;
    weapon_types[5].f_38 = 0x14;
    weapon_types[5].f_32 = 4;
    weapon_types[5].fuel_cost = 8;
    weapon_types[5].f_12 = 0;
    weapon_types[5].f_4a = 0;
    weapon_types[5].f_34 = 0;
    weapon_types[5].f_4e = 0;
    weapon_types[5].price = 0x2bc;
    if (registration_state == 3)
        weapon_types[5].f_3e = -1;
    else
        weapon_types[5].f_3e = -1;
    weapon_types[4].f_0c = 1;
    weapon_types[4].f_0a = 0xc4;
    weapon_types[4].name_id = 0xbe;
    weapon_types[4].f_30 = 7;
    weapon_types[4].f_3a = 0x15e;
    weapon_types[4].f_38 = 0x14;
    weapon_types[4].f_32 = 5;
    weapon_types[4].fuel_cost = 8;
    weapon_types[4].f_12 = 0;
    weapon_types[4].f_4a = 0;
    weapon_types[4].f_34 = 0;
    weapon_types[4].f_4e = 0;
    weapon_types[4].price = 0x28a;
    if (registration_state == 3)
        weapon_types[4].f_3e = 5;
    else
        weapon_types[4].f_3e = -1;
    weapon_types[3].f_0a = 0xc5;
    weapon_types[3].name_id = 0xbd;
    weapon_types[3].f_30 = 0x50;
    weapon_types[3].f_0c = 1;
    weapon_types[3].f_4a = 1;
    weapon_types[3].f_3a = 0x12c;
    weapon_types[3].f_32 = 7;
    weapon_types[3].f_34 = 4;
    weapon_types[3].f_38 = 0x14;
    weapon_types[3].fuel_cost = 0x14;
    weapon_types[3].f_12 = 0;
    weapon_types[3].f_4e = 0;
    weapon_types[3].price = 0x3b6;
    if (registration_state == 3)
        weapon_types[3].f_3e = 5;
    else
        weapon_types[3].f_3e = 0xe;
    weapon_types[1].f_0c = 3;
    weapon_types[1].f_0a = 0xc2;
    weapon_types[1].name_id = 0xbb;
    weapon_types[1].f_30 = 0x19;
    weapon_types[1].f_12 = 0;
    weapon_types[1].f_4a = 0;
    weapon_types[1].f_3a = 0xc8;
    weapon_types[1].f_32 = 6;
    weapon_types[1].f_34 = 1;
    weapon_types[1].f_28 = 0x14;
    weapon_types[1].fuel_cost = 0x14;
    weapon_types[1].f_4e = 2;
    weapon_types[1].price = 0x258;
    if (registration_state == 3)
        weapon_types[1].f_3e = 5;
    else
        weapon_types[1].f_3e = 0x11;
    weapon_types[2].f_0c = 3;
    weapon_types[2].f_0a = 0xbe;
    weapon_types[2].name_id = 0xbc;
    weapon_types[2].f_30 = 0x28;
    weapon_types[2].f_12 = 0;
    weapon_types[2].f_4a = 0;
    weapon_types[2].f_3a = 0x118;
    weapon_types[2].f_38 = 0x3c;
    weapon_types[2].f_32 = 6;
    weapon_types[2].f_34 = 2;
    weapon_types[2].fuel_cost = 0x19;
    weapon_types[2].f_4e = 1;
    weapon_types[2].price = 0x3e8;
    if (registration_state == 3)
        weapon_types[2].f_3e = 5;
    else
        weapon_types[2].f_3e = 0xf;
    weapon_types[15].f_0c = 3;
    weapon_types[15].f_0a = 0xbe;
    weapon_types[15].name_id = 0xc9;
    weapon_types[15].f_30 = 0x1a;
    weapon_types[15].f_3a = 0x118;
    weapon_types[15].f_38 = 0x3c;
    weapon_types[15].f_34 = 2;
    weapon_types[15].fuel_cost = 0x14;
    weapon_types[15].f_12 = 0;
    weapon_types[15].f_4a = 0;
    weapon_types[15].f_32 = 0;
    weapon_types[15].f_4e = 0;
    weapon_types[15].price = 0x2ee;
    if (registration_state == 3)
        weapon_types[15].f_3e = 5;
    else
        weapon_types[15].f_3e = -1;
    weapon_types[6].f_14 = 8;
    weapon_types[6].lifetime = 0xc8;
    weapon_types[6].f_28 = 0x32;
    weapon_types[6].f_2a = 7;
    weapon_types[6].shot_size = 0x17;
    weapon_types[6].f_0c = 1;
    weapon_types[6].shot_max_damage = 1;
    weapon_types[6].f_40 = 1;
    weapon_types[6].f_2c = 1;
    weapon_types[6].f_42 = 1;
    weapon_types[6].f_02 = 1;
    weapon_types[6].f_06 = 0x172;
    weapon_types[6].name_id = 0xc0;
    weapon_types[6].f_0a = -1;
    weapon_types[6].surface = -1;
    weapon_types[6].fire_sound = 0x1c;
    weapon_types[6].f_0e = 2;
    weapon_types[6].f_12 = 2;
    weapon_types[6].f_24 = 2;
    weapon_types[6].shot_mass = 0x14;
    weapon_types[6].f_30 = 0x14;
    weapon_types[6].f_3a = 0x2bc;
    weapon_types[6].f_16 = 0x64;
    weapon_types[6].f_38 = 0x64;
    weapon_types[6].f_32 = 9;
    weapon_types[6].f_22 = 3;
    weapon_types[6].f_34 = 3;
    weapon_types[6].f_1a = 0;
    weapon_types[6].f_1c = 0;
    weapon_types[6].f_1e = 0;
    weapon_types[6].f_44 = 0;
    weapon_types[6].f_46 = 0;
    weapon_types[6].f_2e = 0;
    weapon_types[6].f_48 = 0;
    weapon_types[6].f_4a = 0;
    weapon_types[6].fuel_cost = 0;
    weapon_types[6].f_4e = 0;
    weapon_types[6].price = 0x44c;
    if (registration_state == 3)
        weapon_types[6].f_3e = 7;
    else
        weapon_types[6].f_3e = 8;
    weapon_types[8].f_14 = 0xa;
    weapon_types[8].f_16 = 0x78;
    weapon_types[8].lifetime = 0xc8;
    weapon_types[8].f_28 = 0x28;
    weapon_types[8].f_2a = 9;
    weapon_types[8].shot_size = 0x17;
    weapon_types[8].f_0c = 1;
    weapon_types[8].shot_max_damage = 1;
    weapon_types[8].f_2c = 1;
    weapon_types[8].f_42 = 1;
    weapon_types[8].f_44 = 1;
    weapon_types[8].f_02 = 1;
    weapon_types[8].f_06 = 0x172;
    weapon_types[8].name_id = 0xc2;
    weapon_types[8].f_0a = -1;
    weapon_types[8].surface = -1;
    weapon_types[8].fire_sound = 0x1c;
    weapon_types[8].f_12 = 3;
    weapon_types[8].f_22 = 3;
    weapon_types[8].f_0e = 2;
    weapon_types[8].f_24 = 2;
    weapon_types[8].shot_mass = 0x14;
    weapon_types[8].f_30 = 0x14;
    weapon_types[8].f_3a = 0x17c;
    weapon_types[8].f_38 = 0x82;
    weapon_types[8].f_32 = 7;
    weapon_types[8].f_34 = 8;
    weapon_types[8].f_1a = 0;
    weapon_types[8].f_1c = 0;
    weapon_types[8].f_1e = 0;
    weapon_types[8].f_40 = 0;
    weapon_types[8].f_46 = 0;
    weapon_types[8].f_2e = 0;
    weapon_types[8].f_48 = 0;
    weapon_types[8].f_4a = 0;
    weapon_types[8].fuel_cost = 0;
    weapon_types[8].f_4e = 0;
    weapon_types[8].price = 0x2ee;
    if (registration_state == 3)
        weapon_types[8].f_3e = 7;
    else
        weapon_types[8].f_3e = -1;
    weapon_types[7].f_12 = 4;
    weapon_types[7].f_16 = 0x64;
    weapon_types[7].shot_mass = 0x14;
    weapon_types[7].lifetime = 0xc8;
    weapon_types[7].shot_size = 0x17;
    weapon_types[7].f_0c = 1;
    weapon_types[7].shot_max_damage = 1;
    weapon_types[7].f_2c = 1;
    weapon_types[7].f_42 = 1;
    weapon_types[7].f_44 = 1;
    weapon_types[7].f_46 = 1;
    weapon_types[7].f_02 = 1;
    weapon_types[7].f_06 = 0x172;
    weapon_types[7].name_id = 0xc1;
    weapon_types[7].f_0a = -1;
    weapon_types[7].surface = -1;
    weapon_types[7].fire_sound = 0x1c;
    weapon_types[7].f_22 = 3;
    weapon_types[7].f_0e = 2;
    weapon_types[7].f_24 = 2;
    weapon_types[7].f_30 = 0x10;
    weapon_types[7].f_3a = 0x168;
    weapon_types[7].f_38 = 0x6e;
    weapon_types[7].f_14 = 7;
    weapon_types[7].f_2a = 7;
    weapon_types[7].f_32 = 7;
    weapon_types[7].f_34 = 8;
    weapon_types[7].f_1a = 0;
    weapon_types[7].f_1c = 0;
    weapon_types[7].f_1e = 0;
    weapon_types[7].f_40 = 0;
    weapon_types[7].f_28 = 0;
    weapon_types[7].f_2e = 0;
    weapon_types[7].f_48 = 0;
    weapon_types[7].f_4a = 0;
    weapon_types[7].fuel_cost = 0;
    weapon_types[7].f_4e = 0;
    weapon_types[7].price = 0x320;
    if (registration_state == 3)
        weapon_types[7].f_3e = -1;
    else
        weapon_types[7].f_3e = -1;
    weapon_types[12].f_12 = 4;
    weapon_types[12].f_14 = 8;
    weapon_types[12].f_16 = 0x5a;
    weapon_types[12].shot_mass = 0x14;
    weapon_types[12].lifetime = 0xc8;
    weapon_types[12].f_0c = 1;
    weapon_types[12].f_0e = 1;
    weapon_types[12].shot_max_damage = 1;
    weapon_types[12].f_1c = 1;
    weapon_types[12].f_2c = 1;
    weapon_types[12].f_42 = 1;
    weapon_types[12].f_48 = 7;
    weapon_types[12].shot_size = 0x13;
    weapon_types[12].f_06 = 0xa0;
    weapon_types[12].name_id = 0xc6;
    weapon_types[12].f_0a = -1;
    weapon_types[12].surface = -1;
    weapon_types[12].fire_sound = 0x4e;
    weapon_types[12].f_1a = 2;
    weapon_types[12].f_1e = 2;
    weapon_types[12].f_22 = 2;
    weapon_types[12].f_02 = 3;
    weapon_types[12].f_24 = 3;
    weapon_types[12].f_30 = 0x10;
    weapon_types[12].f_3a = 0x12c;
    weapon_types[12].f_38 = 0x78;
    weapon_types[12].f_32 = 5;
    weapon_types[12].f_2a = 6;
    weapon_types[12].f_34 = 6;
    weapon_types[12].f_40 = 0;
    weapon_types[12].f_28 = 0;
    weapon_types[12].f_44 = 0;
    weapon_types[12].f_46 = 0;
    weapon_types[12].f_2e = 0;
    weapon_types[12].f_4a = 0;
    weapon_types[12].fuel_cost = 0;
    weapon_types[12].f_4e = 0;
    weapon_types[12].price = 0x1f4;
    if (registration_state == 3)
        weapon_types[12].f_3e = 0xa;
    else
        weapon_types[12].f_3e = 5;
    weapon_types[18].f_14 = 6;
    weapon_types[18].f_16 = 0x4b;
    weapon_types[18].shot_mass = 0x14;
    weapon_types[18].lifetime = 0x6a;
    weapon_types[18].shot_size = 0x17;
    weapon_types[18].f_06 = 0x14a;
    weapon_types[18].name_id = 0xcc;
    weapon_types[18].f_0a = -1;
    weapon_types[18].surface = -1;
    weapon_types[18].fire_sound = 2;
    weapon_types[18].f_02 = 3;
    weapon_types[18].f_24 = 3;
    weapon_types[18].f_30 = 0x10;
    weapon_types[18].f_3a = 0x12c;
    weapon_types[18].f_38 = 0x78;
    weapon_types[18].f_2a = 4;
    weapon_types[18].f_2c = 4;
    weapon_types[18].f_22 = 4;
    weapon_types[18].f_32 = 4;
    weapon_types[18].f_0c = 1;
    weapon_types[18].f_0e = 1;
    weapon_types[18].shot_max_damage = 1;
    weapon_types[18].f_12 = 1;
    weapon_types[18].f_42 = 1;
    weapon_types[18].f_34 = 1;
    weapon_types[18].f_1a = 0;
    weapon_types[18].f_1c = 0;
    weapon_types[18].f_1e = 0;
    weapon_types[18].f_40 = 0;
    weapon_types[18].f_28 = 0;
    weapon_types[18].f_44 = 0;
    weapon_types[18].f_46 = 0;
    weapon_types[18].f_2e = 0;
    weapon_types[18].f_48 = 0;
    weapon_types[18].f_4a = 0;
    weapon_types[18].fuel_cost = 0;
    weapon_types[18].f_4e = 0;
    weapon_types[18].price = 0x28a;
    if (registration_state == 3)
        weapon_types[18].f_3e = 7;
    else
        weapon_types[18].f_3e = 4;
    weapon_types[19].f_16 = 0x4b;
    weapon_types[19].shot_mass = 0x14;
    weapon_types[19].lifetime = 0x6a;
    weapon_types[19].f_2a = 7;
    weapon_types[19].f_2c = 6;
    weapon_types[19].shot_size = 0x1b;
    weapon_types[19].f_06 = 0x14f;
    weapon_types[19].name_id = 0xcd;
    weapon_types[19].f_0a = -1;
    weapon_types[19].surface = -1;
    weapon_types[19].fire_sound = 2;
    weapon_types[19].f_02 = 3;
    weapon_types[19].f_22 = 3;
    weapon_types[19].f_24 = 3;
    weapon_types[19].f_30 = 0x10;
    weapon_types[19].f_3a = 0x12c;
    weapon_types[19].f_38 = 0x78;
    weapon_types[19].f_14 = 4;
    weapon_types[19].f_32 = 4;
    weapon_types[19].f_0c = 1;
    weapon_types[19].f_0e = 1;
    weapon_types[19].shot_max_damage = 1;
    weapon_types[19].f_12 = 1;
    weapon_types[19].f_42 = 1;
    weapon_types[19].f_34 = 1;
    weapon_types[19].f_1a = 0;
    weapon_types[19].f_1c = 0;
    weapon_types[19].f_1e = 0;
    weapon_types[19].f_40 = 0;
    weapon_types[19].f_28 = 0;
    weapon_types[19].f_44 = 0;
    weapon_types[19].f_46 = 0;
    weapon_types[19].f_2e = 0;
    weapon_types[19].f_48 = 0;
    weapon_types[19].f_4a = 0;
    weapon_types[19].fuel_cost = 0;
    weapon_types[19].f_4e = 0;
    weapon_types[19].price = 0x2bc;
    if (registration_state == 3)
        weapon_types[19].f_3e = 7;
    else
        weapon_types[19].f_3e = 0x15;
    weapon_types[20].f_14 = 6;
    weapon_types[20].f_16 = 0x4b;
    weapon_types[20].shot_mass = 0x14;
    weapon_types[20].lifetime = 0x6a;
    weapon_types[20].f_2a = 5;
    weapon_types[20].shot_size = 0x15;
    weapon_types[20].f_06 = 0xb9;
    weapon_types[20].name_id = 0xce;
    weapon_types[20].f_0a = -1;
    weapon_types[20].surface = -1;
    weapon_types[20].fire_sound = 2;
    weapon_types[20].f_02 = 3;
    weapon_types[20].f_24 = 3;
    weapon_types[20].f_30 = 0x10;
    weapon_types[20].f_3a = 0x12c;
    weapon_types[20].f_38 = 0x78;
    weapon_types[20].f_2c = 4;
    weapon_types[20].f_22 = 4;
    weapon_types[20].f_32 = 4;
    weapon_types[20].f_0c = 1;
    weapon_types[20].f_0e = 1;
    weapon_types[20].shot_max_damage = 1;
    weapon_types[20].f_12 = 1;
    weapon_types[20].f_42 = 1;
    weapon_types[20].f_34 = 1;
    weapon_types[20].f_1a = 0;
    weapon_types[20].f_1c = 0;
    weapon_types[20].f_1e = 0;
    weapon_types[20].f_40 = 0;
    weapon_types[20].f_28 = 0;
    weapon_types[20].f_44 = 0;
    weapon_types[20].f_46 = 0;
    weapon_types[20].f_2e = 0;
    weapon_types[20].f_48 = 0;
    weapon_types[20].f_4a = 0;
    weapon_types[20].fuel_cost = 0;
    weapon_types[20].f_4e = 0;
    weapon_types[20].price = 0x226;
    if (registration_state == 3)
        weapon_types[20].f_3e = 7;
    else
        weapon_types[20].f_3e = 0xb;
    weapon_types[10].f_14 = 7;
    weapon_types[10].f_16 = 0x32;
    weapon_types[10].shot_mass = 0x14;
    weapon_types[10].lifetime = 0x40;
    weapon_types[10].shot_max_damage = 1;
    weapon_types[10].f_12 = 1;
    weapon_types[10].f_2c = 1;
    weapon_types[10].f_42 = 1;
    weapon_types[10].f_2a = 6;
    weapon_types[10].f_2e = 6;
    weapon_types[10].f_48 = 6;
    weapon_types[10].shot_size = 0x16;
    weapon_types[10].name_id = 0xc4;
    weapon_types[10].f_06 = 0x96;
    weapon_types[10].f_0a = 0x96;
    weapon_types[10].surface = -1;
    weapon_types[10].fire_sound = 0x18;
    weapon_types[10].f_22 = 3;
    weapon_types[10].f_0c = 2;
    weapon_types[10].f_24 = 2;
    weapon_types[10].f_30 = 0xc;
    weapon_types[10].f_3a = 0x104;
    weapon_types[10].f_38 = 0x50;
    weapon_types[10].f_0e = 4;
    weapon_types[10].f_32 = 4;
    weapon_types[10].f_02 = 5;
    weapon_types[10].f_34 = 5;
    weapon_types[10].f_1a = 0;
    weapon_types[10].f_1c = 0;
    weapon_types[10].f_1e = 0;
    weapon_types[10].f_40 = 0;
    weapon_types[10].f_28 = 0;
    weapon_types[10].f_44 = 0;
    weapon_types[10].f_46 = 0;
    weapon_types[10].f_4a = 0;
    weapon_types[10].fuel_cost = 0;
    weapon_types[10].f_4e = 0;
    weapon_types[10].price = 0x1c2;
    if (registration_state == 3)
        weapon_types[10].f_3e = -1;
    else
        weapon_types[10].f_3e = -1;
    weapon_types[11].f_14 = 7;
    weapon_types[11].shot_mass = 0x14;
    weapon_types[11].f_16 = 0x64;
    weapon_types[11].lifetime = 0x64;
    weapon_types[11].f_2a = 8;
    weapon_types[11].shot_size = 0x17;
    weapon_types[11].f_0c = 1;
    weapon_types[11].shot_max_damage = 1;
    weapon_types[11].f_12 = 1;
    weapon_types[11].f_2c = 1;
    weapon_types[11].f_42 = 1;
    weapon_types[11].f_46 = 1;
    weapon_types[11].f_02 = 1;
    weapon_types[11].f_06 = 0x172;
    weapon_types[11].name_id = 0xc5;
    weapon_types[11].f_0a = -1;
    weapon_types[11].surface = -1;
    weapon_types[11].fire_sound = 0x1c;
    weapon_types[11].f_0e = 2;
    weapon_types[11].f_24 = 2;
    weapon_types[11].f_30 = 0xc;
    weapon_types[11].f_3a = 0x122;
    weapon_types[11].f_38 = 0x5a;
    weapon_types[11].f_32 = 4;
    weapon_types[11].f_22 = 3;
    weapon_types[11].f_34 = 3;
    weapon_types[11].f_1a = 0;
    weapon_types[11].f_1c = 0;
    weapon_types[11].f_1e = 0;
    weapon_types[11].f_40 = 0;
    weapon_types[11].f_28 = 0;
    weapon_types[11].f_44 = 0;
    weapon_types[11].f_2e = 0;
    weapon_types[11].f_48 = 0;
    weapon_types[11].f_4a = 0;
    weapon_types[11].fuel_cost = 0;
    weapon_types[11].f_4e = 0;
    weapon_types[11].price = 0x1c2;
    if (registration_state == 3)
        weapon_types[11].f_3e = 7;
    else
        weapon_types[11].f_3e = -1;
    weapon_types[9].f_14 = 9;
    weapon_types[9].f_16 = 0x46;
    weapon_types[9].shot_mass = 0x14;
    weapon_types[9].f_12 = 4;
    weapon_types[9].f_1c = 4;
    weapon_types[9].lifetime = 0xc8;
    weapon_types[9].f_0e = 1;
    weapon_types[9].shot_max_damage = 1;
    weapon_types[9].f_40 = 1;
    weapon_types[9].f_2c = 1;
    weapon_types[9].f_42 = 1;
    weapon_types[9].f_46 = 1;
    weapon_types[9].f_48 = 5;
    weapon_types[9].shot_size = 0x15;
    weapon_types[9].f_06 = 0xa1;
    weapon_types[9].name_id = 0xc3;
    weapon_types[9].f_0a = -1;
    weapon_types[9].surface = -1;
    weapon_types[9].f_0c = 2;
    weapon_types[9].f_1a = 2;
    weapon_types[9].fire_sound = 2;
    weapon_types[9].f_22 = 2;
    weapon_types[9].f_1e = 3;
    weapon_types[9].f_02 = 3;
    weapon_types[9].f_24 = 3;
    weapon_types[9].f_30 = 0x10;
    weapon_types[9].f_3a = 0x10e;
    weapon_types[9].f_38 = 0x55;
    weapon_types[9].f_2a = 6;
    weapon_types[9].f_32 = 6;
    weapon_types[9].f_34 = 7;
    weapon_types[9].f_28 = 0;
    weapon_types[9].f_44 = 0;
    weapon_types[9].f_2e = 0;
    weapon_types[9].f_4a = 0;
    weapon_types[9].fuel_cost = 0;
    weapon_types[9].f_4e = 0;
    weapon_types[9].price = 0x226;
    if (registration_state == 3)
        weapon_types[9].f_3e = 0xa;
    else
        weapon_types[9].f_3e = 0xa;
    weapon_types[23].f_0c = 3;
    weapon_types[23].f_0a = 0xc6;
    weapon_types[23].name_id = 0xd1;
    weapon_types[23].f_30 = 0x2bc;
    weapon_types[23].f_4a = 1;
    weapon_types[23].f_3a = 0x384;
    weapon_types[23].f_38 = 0x32;
    weapon_types[23].f_32 = 7;
    weapon_types[23].fuel_cost = 0x64;
    weapon_types[23].f_12 = 0;
    weapon_types[23].f_34 = 0;
    weapon_types[23].f_4e = 0;
    weapon_types[23].price = 0;
    if (registration_state == 3)
        weapon_types[23].f_3e = 5;
    else
        weapon_types[23].f_3e = -1;
    weapon_types[13].f_0c = 3;
    weapon_types[13].f_0a = 0xc3;
    weapon_types[13].name_id = 0xc7;
    weapon_types[13].f_30 = 4;
    weapon_types[13].f_3a = 0x12c;
    weapon_types[13].f_38 = 0x28;
    weapon_types[13].f_12 = 0;
    weapon_types[13].f_4a = 0;
    weapon_types[13].f_32 = 0;
    weapon_types[13].f_34 = 0;
    weapon_types[13].fuel_cost = 0;
    weapon_types[13].f_4e = 1;
    weapon_types[13].price = 0x2ee;
    if (registration_state == 3)
        weapon_types[13].f_3e = 0xa;
    else
        weapon_types[13].f_3e = 0x10;
    weapon_types[27].f_0e = 5;
    weapon_types[27].f_16 = 0x46;
    weapon_types[27].shot_mass = 0x14;
    weapon_types[27].lifetime = 0x32;
    weapon_types[27].f_28 = 0x2d;
    weapon_types[27].f_1a = 2;
    weapon_types[27].f_2a = 2;
    weapon_types[27].f_0c = 1;
    weapon_types[27].shot_max_damage = 1;
    weapon_types[27].f_12 = 1;
    weapon_types[27].f_2c = 1;
    weapon_types[27].f_42 = 1;
    weapon_types[27].f_14 = 9;
    weapon_types[27].f_48 = 9;
    weapon_types[27].f_02 = 3;
    weapon_types[27].name_id = -1;
    weapon_types[27].f_0a = -1;
    weapon_types[27].surface = -1;
    weapon_types[27].f_1c = 0;
    weapon_types[27].f_1e = 0;
    weapon_types[27].f_40 = 0;
    weapon_types[27].f_44 = 0;
    weapon_types[27].f_46 = 0;
    weapon_types[27].f_2e = 0;
    weapon_types[27].shot_size = 0;
    weapon_types[27].f_06 = 0;
    weapon_types[27].fire_sound = 0;
    weapon_types[27].f_22 = 0;
    weapon_types[27].f_24 = 0;
    weapon_types[27].f_30 = 0;
    weapon_types[27].f_4a = 0;
    weapon_types[27].f_28 = 0;
    weapon_types[27].f_38 = 0;
    weapon_types[27].f_32 = 0;
    weapon_types[27].f_34 = 0;
    weapon_types[27].fuel_cost = 0;
    weapon_types[27].f_4e = 0;
    if (registration_state == 3)
        weapon_types[27].f_3e = 5;
    else
        weapon_types[27].f_3e = -1;
    weapon_types[14].f_0e = 2;
    weapon_types[14].f_12 = 4;
    weapon_types[14].f_14 = 7;
    weapon_types[14].shot_mass = 0x14;
    weapon_types[14].lifetime = 0xd2;
    weapon_types[14].f_0c = 1;
    weapon_types[14].shot_max_damage = 1;
    weapon_types[14].f_1e = 1;
    weapon_types[14].f_2c = 1;
    weapon_types[14].f_42 = 1;
    weapon_types[14].f_46 = 1;
    weapon_types[14].shot_size = 0x15;
    weapon_types[14].f_06 = 0x2a8;
    weapon_types[14].name_id = 0xc8;
    weapon_types[14].f_0a = -1;
    weapon_types[14].surface = -1;
    weapon_types[14].fire_sound = 0x1c;
    weapon_types[14].f_2a = 6;
    weapon_types[14].f_22 = 6;
    weapon_types[14].f_1c = 3;
    weapon_types[14].f_02 = 3;
    weapon_types[14].f_24 = 3;
    weapon_types[14].f_30 = 0x1e;
    weapon_types[14].f_3a = 0x172;
    weapon_types[14].f_16 = 0x64;
    weapon_types[14].f_38 = 0x64;
    weapon_types[14].f_32 = 8;
    weapon_types[14].f_34 = 9;
    weapon_types[14].f_1a = 0;
    weapon_types[14].f_40 = 0;
    weapon_types[14].f_28 = 0;
    weapon_types[14].f_44 = 0;
    weapon_types[14].f_2e = 0;
    weapon_types[14].f_48 = 0;
    weapon_types[14].f_4a = 0;
    weapon_types[14].fuel_cost = 0;
    weapon_types[14].f_4e = 0;
    weapon_types[14].price = 0x384;
    if (registration_state == 3)
        weapon_types[14].f_3e = 7;
    else
        weapon_types[14].f_3e = -1;
    weapon_types[17].f_0e = 4;
    weapon_types[17].f_12 = 5;
    weapon_types[17].f_14 = 7;
    weapon_types[17].f_16 = 0x78;
    weapon_types[17].shot_mass = 0x14;
    weapon_types[17].lifetime = 0x3c;
    weapon_types[17].shot_size = 9;
    weapon_types[17].f_06 = 0x35c;
    weapon_types[17].name_id = 0xcb;
    weapon_types[17].f_0a = -1;
    weapon_types[17].surface = -1;
    weapon_types[17].fire_sound = 0x1c;
    weapon_types[17].f_22 = 6;
    weapon_types[17].f_0c = 3;
    weapon_types[17].f_02 = 3;
    weapon_types[17].f_24 = 3;
    weapon_types[17].f_30 = 8;
    weapon_types[17].f_3a = 0x172;
    weapon_types[17].f_38 = 0x64;
    weapon_types[17].f_32 = 2;
    weapon_types[17].f_1a = 0;
    weapon_types[17].f_1c = 0;
    weapon_types[17].f_1e = 0;
    weapon_types[17].f_40 = 0;
    weapon_types[17].f_28 = 0;
    weapon_types[17].f_44 = 0;
    weapon_types[17].f_48 = 0;
    weapon_types[17].f_4a = 0;
    weapon_types[17].fuel_cost = 0;
    weapon_types[17].shot_max_damage = 1;
    weapon_types[17].f_2a = 1;
    weapon_types[17].f_2c = 1;
    weapon_types[17].f_42 = 1;
    weapon_types[17].f_46 = 1;
    weapon_types[17].f_2e = 1;
    weapon_types[17].f_34 = 1;
    weapon_types[17].f_4e = 1;
    weapon_types[17].price = 0x258;
    if (registration_state == 3)
        weapon_types[17].f_3e = 0xa;
    else
        weapon_types[17].f_3e = -1;
    weapon_types[21].f_14 = 4;
    weapon_types[21].f_16 = 0x5f;
    weapon_types[21].shot_mass = 0x14;
    weapon_types[21].lifetime = 0x55;
    weapon_types[21].shot_size = 0xf;
    weapon_types[21].f_06 = 0xbc;
    weapon_types[21].name_id = 0xcf;
    weapon_types[21].f_1a = -1;
    weapon_types[21].f_0a = -1;
    weapon_types[21].surface = -1;
    weapon_types[21].fire_sound = 2;
    weapon_types[21].shot_max_damage = 3;
    weapon_types[21].f_2a = 3;
    weapon_types[21].f_02 = 3;
    weapon_types[21].f_22 = 3;
    weapon_types[21].f_24 = 3;
    weapon_types[21].f_30 = 8;
    weapon_types[21].f_3a = 0x15e;
    weapon_types[21].f_38 = 0x5a;
    weapon_types[21].f_12 = 5;
    weapon_types[21].f_32 = 5;
    weapon_types[21].f_1c = 0;
    weapon_types[21].f_1e = 0;
    weapon_types[21].f_40 = 0;
    weapon_types[21].f_28 = 0;
    weapon_types[21].f_44 = 0;
    weapon_types[21].f_46 = 0;
    weapon_types[21].f_2e = 0;
    weapon_types[21].f_48 = 0;
    weapon_types[21].f_4a = 0;
    weapon_types[21].fuel_cost = 0;
    weapon_types[21].f_0c = 1;
    weapon_types[21].f_0e = 1;
    weapon_types[21].f_2c = 1;
    weapon_types[21].f_42 = 1;
    weapon_types[21].f_34 = 1;
    weapon_types[21].f_4e = 1;
    weapon_types[21].price = 0x28a;
    if (registration_state == 3)
        weapon_types[21].f_3e = 7;
    else
        weapon_types[21].f_3e = -1;
    weapon_types[16].f_0c = 2;
    weapon_types[16].f_14 = 7;
    weapon_types[16].f_16 = 0x32;
    weapon_types[16].shot_mass = 0x14;
    weapon_types[16].lifetime = 0x15e;
    weapon_types[16].f_2e = 8;
    weapon_types[16].f_2a = 6;
    weapon_types[16].f_48 = 6;
    weapon_types[16].shot_size = 0x17;
    weapon_types[16].name_id = 0xca;
    weapon_types[16].f_06 = 0x348;
    weapon_types[16].f_0a = 0x348;
    weapon_types[16].surface = -1;
    weapon_types[16].fire_sound = 0x18;
    weapon_types[16].f_30 = 0xe;
    weapon_types[16].shot_max_damage = 1;
    weapon_types[16].f_12 = 1;
    weapon_types[16].f_2c = 1;
    weapon_types[16].f_42 = 1;
    weapon_types[16].f_4a = 1;
    weapon_types[16].f_3a = 0x104;
    weapon_types[16].f_38 = 0x50;
    weapon_types[16].f_0e = 4;
    weapon_types[16].f_22 = 4;
    weapon_types[16].f_24 = 4;
    weapon_types[16].f_32 = 4;
    weapon_types[16].f_02 = 5;
    weapon_types[16].f_34 = 5;
    weapon_types[16].f_1a = 0;
    weapon_types[16].f_1c = 0;
    weapon_types[16].f_1e = 0;
    weapon_types[16].f_40 = 0;
    weapon_types[16].f_28 = 0;
    weapon_types[16].f_44 = 0;
    weapon_types[16].f_46 = 0;
    weapon_types[16].fuel_cost = 0;
    weapon_types[16].f_4e = 0;
    weapon_types[16].price = 0x1f4;
    if (registration_state == 3)
        weapon_types[16].f_3e = 0xa;
    else
        weapon_types[16].f_3e = -1;
    weapon_types[22].f_14 = 5;
    weapon_types[22].f_16 = 0x50;
    weapon_types[22].lifetime = 0xc8;
    weapon_types[22].shot_mass = 0x14;
    weapon_types[22].f_2a = 0x14;
    weapon_types[22].f_0c = 1;
    weapon_types[22].shot_max_damage = 1;
    weapon_types[22].f_2c = 1;
    weapon_types[22].f_42 = 1;
    weapon_types[22].f_44 = 1;
    weapon_types[22].f_46 = 1;
    weapon_types[22].name_id = 0xd0;
    weapon_types[22].f_0a = 0xc7;
    weapon_types[22].f_06 = -1;
    weapon_types[22].surface = -1;
    weapon_types[22].fire_sound = 0x1c;
    weapon_types[22].f_12 = 3;
    weapon_types[22].f_22 = 3;
    weapon_types[22].f_0e = 2;
    weapon_types[22].shot_size = 2;
    weapon_types[22].f_24 = 2;
    weapon_types[22].f_30 = 0x1e;
    weapon_types[22].f_3a = 0x168;
    weapon_types[22].f_38 = 0x6e;
    weapon_types[22].f_32 = 7;
    weapon_types[22].f_34 = 8;
    weapon_types[22].fuel_cost = 0x96;
    weapon_types[22].f_1a = 0;
    weapon_types[22].f_1c = 0;
    weapon_types[22].f_1e = 0;
    weapon_types[22].f_40 = 0;
    weapon_types[22].f_28 = 0;
    weapon_types[22].f_2e = 0;
    weapon_types[22].f_48 = 0;
    weapon_types[22].f_02 = 0;
    weapon_types[22].f_4a = 0;
    weapon_types[22].f_4e = 0;
    weapon_types[22].price = 0;
    if (registration_state == 3)
        weapon_types[22].f_3e = 7;
    else
        weapon_types[22].f_3e = -1;
    weapon_types[24].f_0e = 2;
    weapon_types[24].f_0a = 0xbd;
    weapon_types[24].name_id = 0xd2;
    weapon_types[24].f_30 = 3;
    weapon_types[24].f_28 = 0x28;
    weapon_types[24].f_38 = 0x14;
    weapon_types[24].f_0c = 1;
    weapon_types[24].f_4e = 1;
    weapon_types[24].f_12 = 0;
    weapon_types[24].f_4a = 0;
    weapon_types[24].f_32 = 0;
    weapon_types[24].f_34 = 0;
    weapon_types[24].fuel_cost = 0;
    weapon_types[24].price = 0;
    if (registration_state == 3)
        weapon_types[24].f_3e = 5;
    else
        weapon_types[24].f_3e = -1;
    weapon_types[25].f_0e = 2;
    weapon_types[25].f_0c = 1;
    weapon_types[25].f_0a = 0xc0;
    weapon_types[25].name_id = 0xd3;
    weapon_types[25].f_30 = 3;
    weapon_types[25].f_28 = 0x28;
    weapon_types[25].f_38 = 0x14;
    weapon_types[25].f_12 = 0;
    weapon_types[25].f_4a = 0;
    weapon_types[25].f_32 = 0;
    weapon_types[25].f_34 = 0;
    weapon_types[25].fuel_cost = 0;
    weapon_types[25].f_4e = 0;
    weapon_types[25].price = 0;
    if (registration_state == 3)
        weapon_types[25].f_3e = 7;
    else
        weapon_types[25].f_3e = -1;
    weapon_types[26].f_0e = 2;
    weapon_types[26].f_0a = 0xc1;
    weapon_types[26].name_id = 0xd4;
    weapon_types[26].f_30 = 3;
    weapon_types[26].f_28 = 0x28;
    weapon_types[26].f_38 = 0x14;
    weapon_types[26].f_0c = 1;
    weapon_types[26].f_4e = 1;
    weapon_types[26].f_12 = 0;
    weapon_types[26].f_4a = 0;
    weapon_types[26].f_32 = 0;
    weapon_types[26].f_34 = 0;
    weapon_types[26].fuel_cost = 0;
    weapon_types[26].price = 0;
    if (registration_state == 3)
        weapon_types[26].f_3e = 5;
    else
        weapon_types[26].f_3e = -1;
}

/* Fills in the table of 12 0x14-byte records at DS:4da4 (string ids
 * 0x87a-0x885) [inferred: weapon or device stats]. */
/* 10:2ffa */
void fn_10_2ffa(void)
{

    g_4d90[1].f_12 = 0x87a;
    g_4d90[2].f_12 = 0x87b;
    g_4d90[3].f_12 = 0x87c;
    g_4d90[4].f_12 = 0x87d;
    g_4d90[5].f_0e = 0x26c;
    g_4d90[5].f_0a = 0x384;
    g_4d90[5].f_0c = 0xc8;
    g_4d90[5].f_12 = 0x87e;
    g_4d90[6].f_0a = 0x258;
    g_4d90[1].f_07 = 8;
    g_4d90[2].f_07 = 8;
    g_4d90[6].f_07 = 8;
    g_4d90[6].f_12 = 0x87f;
    g_4d90[7].f_03 = 0xb;
    g_4d90[5].f_10 = 0x262;
    g_4d90[6].f_10 = 0x262;
    g_4d90[7].f_10 = 0x262;
    g_4d90[7].f_0a = 0x3e8;
    g_4d90[7].f_12 = 0x880;
    g_4d90[1].f_03 = 5;
    g_4d90[7].f_05 = 5;
    g_4d90[7].f_07 = 5;
    g_4d90[8].f_03 = 5;
    g_4d90[8].f_10 = 0x276;
    g_4d90[8].f_0a = 0xfa;
    g_4d90[8].f_07 = 7;
    g_4d90[8].f_12 = 0x881;
    g_4d90[10].f_10 = 0x2bc;
    g_4d90[10].f_0a = 0x190;
    g_4d90[7].f_0c = 0x64;
    g_4d90[8].f_0c = 0x64;
    g_4d90[10].f_0c = 0x64;
    g_4d90[2].f_03 = 4;
    g_4d90[2].f_05 = 4;
    g_4d90[5].f_05 = 4;
    g_4d90[10].f_03 = 4;
    g_4d90[10].f_07 = 4;
    g_4d90[10].f_12 = 0x882;
    g_4d90[9].f_03 = -1;
    g_4d90[9].f_0e = 0x352;
    g_4d90[9].f_10 = -1;
    g_4d90[1].f_05 = 3;
    g_4d90[5].f_01 = 3;
    g_4d90[6].f_01 = 3;
    g_4d90[10].f_05 = 3;
    g_4d90[9].f_01 = 3;
    g_4d90[1].f_00 = 1;
    g_4d90[1].f_06 = 1;
    g_4d90[2].f_00 = 1;
    g_4d90[2].f_06 = 1;
    g_4d90[3].f_00 = 1;
    g_4d90[3].f_07 = 1;
    g_4d90[4].f_00 = 1;
    g_4d90[4].f_07 = 1;
    g_4d90[5].f_03 = 1;
    g_4d90[5].f_02 = 1;
    g_4d90[5].f_04 = 1;
    g_4d90[7].f_02 = 1;
    g_4d90[10].f_01 = 1;
    g_4d90[9].f_02 = 1;
    g_4d90[3].f_03 = 0;
    g_4d90[3].f_05 = 0;
    g_4d90[3].f_06 = 0;
    g_4d90[4].f_03 = 0;
    g_4d90[4].f_05 = 0;
    g_4d90[4].f_06 = 0;
    g_4d90[6].f_02 = 0;
    g_4d90[6].f_04 = 0;
    g_4d90[7].f_04 = 0;
    g_4d90[8].f_02 = 0;
    g_4d90[8].f_04 = 0;
    g_4d90[10].f_02 = 0;
    g_4d90[10].f_04 = 0;
    g_4d90[9].f_04 = 0;
    g_4d90[9].f_0a = 0x1f40;
    g_4d90[6].f_0c = 0x3c;
    g_4d90[9].f_0c = 0x3c;
    g_4d90[5].f_07 = 6;
    g_4d90[6].f_05 = 6;
    g_4d90[9].f_05 = 6;
    g_4d90[6].f_03 = 0xa;
    g_4d90[9].f_07 = 0xa;
    g_4d90[9].f_12 = 0x883;
    g_4d90[5].f_00 = 2;
    g_4d90[6].f_00 = 2;
    g_4d90[7].f_00 = 2;
    g_4d90[7].f_01 = 2;
    g_4d90[8].f_00 = 2;
    g_4d90[8].f_01 = 2;
    g_4d90[8].f_05 = 2;
    g_4d90[10].f_00 = 2;
    g_4d90[9].f_00 = 2;
    g_4d90[11].f_00 = 2;
    g_4d90[11].f_03 = 0x10;
    g_4d90[6].f_0e = 0x280;
    g_4d90[7].f_0e = 0x280;
    g_4d90[8].f_0e = 0x280;
    g_4d90[10].f_0e = 0x280;
    g_4d90[11].f_0e = 0x280;
    g_4d90[11].f_10 = 0x262;
    g_4d90[11].f_0a = 0x96;
    g_4d90[11].f_0c = 0x64;
    g_4d90[11].f_01 = 4;
    g_4d90[11].f_05 = 4;
    g_4d90[11].f_07 = 8;
    g_4d90[11].f_12 = 0x884;
    g_4d90[12].f_03 = 0xe;
    g_4d90[12].f_0e = 0x280;
    g_4d90[12].f_10 = 0x2bc;
    g_4d90[12].f_00 = 2;
    g_4d90[12].f_01 = 2;
    g_4d90[12].f_02 = 1;
    g_4d90[11].f_02 = 0;
    g_4d90[11].f_04 = 0;
    g_4d90[12].f_04 = 0;
    g_4d90[12].f_0a = 0x514;
    g_4d90[12].f_0c = 0x32;
    g_4d90[12].f_05 = 7;
    g_4d90[12].f_07 = 6;
    g_4d90[12].f_12 = 0x885;
}

/* Game start-up for mode g_90f4 (1: loads the pilot name, "Otto-Pilot"
 * in a demo [inferred], waits 2 s, makes the two 8x8 pattern brushes).
 * The pattern inversion loop is never reached: its condition (an
 * unsigned GetVersion() < 0) is always false; the exact original form is
 * [inferred], a while/break gives the game's layout. */
/* 10:0000 */
int16_t fn_10_0000(void)
{
    DWORD t;
    int16_t i;

    subgame_active = 0;
    if (game_state == 0) {
        fn_15_5786();
        return 1;
    }
    if (game_state == 1) {
        g_1016 = g_001a = 0;
        select_palette_sets(8L);
        animate_game_palette();
        free_mem_dcs(0);
        fn_10_5c42();
        fn_10_1fb2();
        sound_start();
        if (play_mode && !flow_interactive)
            lstrcpy(player_name, "Otto-Pilot");
        else
            GetPrivateProfileString(app_name, "ThePlayer", "", player_name, 12, ini_name);
        t = GetCurrentTime() + 2000;
        fn_15_6640();
        g_92e6 = 0;
        fn_09_22b4(0);
        fn_10_2ffa();
        do
            { }
        while (GetCurrentTime() < t);
        g_91fa = 0;
        fn_10_4b2e();
        while (0 /* GetVersion() < 0: unsigned */) {      /* never true: DWORD < 0 */
            for (i = 0; i < 8; i++)
                g_06c6[i] ^= 0xff;
            break;
        }
        g_3820[0] = CreateBitmap(8, 8, 1, 1, g_06c6);
        g_5ea8[0] = CreatePatternBrush(g_3820[0]);
        g_3820[1] = CreateBitmap(8, 8, 1, 1, g_06b6);
        g_5ea8[1] = CreatePatternBrush(g_3820[1]);
        fn_11_0000();
    }
    return 1;
}

/* Puts object n of list 0 at a random place in the world, at least 150
 * from the left/top edge [inferred], retrying while it lands inside the
 * view centred on the world. */
/* near-match 99%: 10:0736 (one register choice differs: CL adds the
 * record offset from si at the f02 store, the game from ax (the same
 * value); about 30 forms of the f00/f02 stores tried) */
void fn_10_0736(int16_t n)
{
    int16_t again;
    RECT rc;

    again = 1;
    do {
        object_records[0][n].f_54 = 0;
        object_records[0][n].pos.x = (rand() % (int16_t)((LO16(map_size)) - 150) + 150) << 3;
        object_records[0][n].pos.y = (rand() % (int16_t)((HI16(map_size)) - 150) + 150) << 3;
        object_records[0][n].screen_pos.x = object_records[0][n].prev_screen_pos.x = -1000;
        object_records[0][n].screen_pos.y = object_records[0][n].prev_screen_pos.y = -1000;
        object_records[0][n].f_2f = 0;
        again = 0;
        SetRect(&rc, ((LO16(map_size)) / 2 - LO16(view_size) / 2) << view_shift,
                ((HI16(map_size)) / 2 - HI16(view_size) / 2) << view_shift,
                (LO16(view_size) / 2 + (LO16(map_size)) / 2) << view_shift,
                ((HI16(map_size)) / 2 + HI16(view_size) / 2) << view_shift);
        if (PtInRect(&rc, object_records[0][n].pos))
            again = 1;
    } while (again);
}

/* Like fn_10_0736 for object n of g_1e1c, also with a random speed
 * (-24..25 each way [inferred]) and a random f26 below 900. */
/* near-match 99%: 10:0a26 (the same f02 register choice as 10:0736) */
void fn_10_0a26(int16_t n)
{
    int16_t again;
    RECT rc;

    again = 1;
    do {
        object_records[9][n].pos.x = (rand() % (int16_t)((LO16(map_size)) - 150) + 150) << 3;
        object_records[9][n].pos.y = (rand() % (int16_t)((HI16(map_size)) - 150) + 150) << 3;
        object_records[9][n].screen_pos.x = object_records[9][n].prev_screen_pos.x = -1000;
        object_records[9][n].screen_pos.y = object_records[9][n].prev_screen_pos.y = -1000;
        object_records[9][n].vx = 25 - rand() % 50;
        object_records[9][n].vy = 25 - rand() % 50;
        object_records[9][n].f_18 = 0;
        object_records[9][n].dissolve_state = 0;
        object_records[9][n].f_26 = rand() % 900;
        SetRect(&rc, ((LO16(map_size)) / 2 - LO16(view_size) / 2) << view_shift,
                ((HI16(map_size)) / 2 - HI16(view_size) / 2) << view_shift,
                ((LO16(map_size)) / 2 + LO16(view_size) / 2) << view_shift,
                ((HI16(map_size)) / 2 + HI16(view_size) / 2) << view_shift);
        again = 0;
        if (PtInRect(&rc, object_records[9][n].pos))
            again = 1;
    } while (again);
}

/* Like fn_10_0a26 for object n of g_1e04; a speed too slow on both axes
 * gets 20 added to x. */
/* near-match 99%: 10:0864 (the same f02 register choice as 10:0736) */
void fn_10_0864(int16_t n)
{
    int16_t again;
    RECT rc;

    again = 1;
    do {
        object_records[3][n].f_50 = 0;
        object_records[3][n].pos.x = (rand() % (int16_t)((LO16(map_size)) - 150) + 150) << 3;
        object_records[3][n].pos.y = (rand() % (int16_t)((HI16(map_size)) - 150) + 150) << 3;
        object_records[3][n].screen_pos.x = object_records[3][n].prev_screen_pos.x = -1000;
        object_records[3][n].screen_pos.y = object_records[3][n].prev_screen_pos.y = -1000;
        object_records[3][n].vx = 25 - rand() % 50;
        object_records[3][n].vy = 25 - rand() % 50;
        if (abs_int16(object_records[3][n].vx) < 10 && abs_int16(object_records[3][n].vy) < 10)
            object_records[3][n].vx += 20;
        object_records[3][n].f_18 = 0;
        object_records[3][n].f_2f = 0;
        object_records[3][n].dissolve_state = 0;
        object_records[3][n].f_6a = 0;
        object_records[3][n].f_26 = rand() % 1700;
        SetRect(&rc, ((LO16(map_size)) / 2 - LO16(view_size) / 2) << view_shift,
                ((HI16(map_size)) / 2 - HI16(view_size) / 2) << view_shift,
                ((LO16(map_size)) / 2 + LO16(view_size) / 2) << view_shift,
                ((HI16(map_size)) / 2 + HI16(view_size) / 2) << view_shift);
        again = 0;
        if (PtInRect(&rc, object_records[3][n].pos))
            again = 1;
    } while (again);
}

/* Frees the GDI objects, the memory DC g_95c2 and the global memory
 * blocks of a mission [inferred]. */
/* 10:0330 */
void fn_10_0330(void)
{
    int16_t i;

    fn_11_01e0();
    for (i = 1; i < 6; i++) {
        if (g_3b88[i]) {
            DeleteObject(g_3b88[i]);
            g_3b88[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_3b44[i]) {
            DeleteObject(g_3b44[i]);
            g_3b44[i] = 0;
        }
    }
    for (i = 0; i <= 19; i++) {
        if (g_576c[i]) {
            DeleteObject(g_576c[i]);
            g_576c[i] = 0;
        }
    }
    for (i = 0; i < 10; i++) {
        if (g_3b74[i]) {
            DeleteObject(g_3b74[i]);
            g_3b74[i] = 0;
        }
    }
    for (i = 0; i < 20; i++) {
        if (g_3b4c[i]) {
            DeleteObject(g_3b4c[i]);
            g_3b4c[i] = 0;
        }
    }
    if (g_95c2) {
        if (g_95c4)
            SelectPalette(g_95c2, g_95c4, 0);
        SelectObject(g_95c2, g_95c0);
        DeleteObject(g_95be);
        DeleteDC(g_95c2);
        g_95be = g_95c2 = 0;
    }
    for (i = 0; i <= 14; i++) {
        if (object_record_handles[i]) {
            if (object_records[i]) {
                GlobalUnlock(object_record_handles[i]);
                object_records[i] = 0;
            }
            GlobalFree(object_record_handles[i]);
            object_record_handles[i] = 0;
        }
    }
    fn_10_061a();
    if (g_92e0) {
        GlobalUnlock(g_92e0);
        g_3d4c = 0;
        GlobalFree(g_92e0);
        g_92e0 = 0;
    }
    if (g_912a) {
        GlobalUnlock(g_912a);
        joystick_reading = 0;
        GlobalFree(g_912a);
        g_912a = 0;
    }
    if (g_912c) {
        DeleteObject(g_912c);
        g_912c = 0;
    }
}

/* Fills the five points g_96d2[i].f50 [inferred: an arc of markers] from
 * the tables g_06d6 / g_06e0, scaled for the view size g_9156. */
/* 10:16ba */
void fn_10_16ba(int16_t i)
{
    int16_t w;
    int16_t j;
    int16_t u1;
    int16_t u2;
    int16_t r;
    int16_t r0;
    int16_t b = 0;
    int16_t a = 0;

    if (subgame_active)
        w = (int16_t)(ship_classes[i].f_2a * (display_size * 2 + 1)) / 3;
    else
        w = (int16_t)(ship_classes[i].f_2a << display_size) >> 1;
    r0 = (ship_classes[i].f_04 + 1) * 2;
    for (j = 0; j < 5; j++) {
        r = r0;
        if (j == 0 || j == 4 || j == 3)
            r--;
        switch (j) {
        case 0:
            r--;
            /* fall through */
        case 2:
            b = a = 9;
            break;
        case 1:
            a = 7;
            b = 9;
            break;
        case 3:
            b = a = 9;
            if (ship_classes[i].f_2a > 29)
                b = 10;
            break;
        case 4:
            a = 8;
            if (display_size < 2)
                a = 6;
            b = 9;
            break;
        }
        if (subgame_active) {
            /* u1, u2 are never read: the assignments only fix CL's
             * evaluation order (no stores are emitted) */
            ship_classes[i].f_50[j].x = (int16_t)((int16_t)(g_06d6[j] * r) / 256 * (display_size * 2 + 1)) / 6 +
                                 (int16_t)((u1 = -1 - display_size * 2) * a) / 6 + w / 2;
            ship_classes[i].f_50[j].y = (int16_t)((-1 - display_size * 2) * b) / 6 -
                                 (u2 = (int16_t)((int16_t)(g_06e0[j] * r) / 256 * (display_size * 2 + 1)) / 6) + w / 2;
        } else {
            ship_classes[i].f_50[j].x = ((int16_t)(g_06d6[j] * r) / 256 >> (2 - display_size)) -
                                 (a >> (2 - display_size)) + w / 2;
            ship_classes[i].f_50[j].y = w / 2 - ((int16_t)(g_06e0[j] * r) / 256 >> (2 - display_size)) -
                                 (b >> (2 - display_size));
        }
    }
}

/* Fills the three race tracks' tables (LAZYLOOP, SDISPEED, GRANDPRI):
 * the same kind of constant table initialiser as fn_10_2ffa. */
/* 10:320a */
void fn_10_320a(void)
{
    lstrcpy(g_a12c[0], "LAZYLOOP");
    g_9eb9[0] = 0x16;
    g_9eb6[0] = 8;
    g_9ec2[0][0] = 8;
    g_9ec2[0][1] = 0xd;
    g_9f3a[0][1] = 0xa;
    g_9ec2[0][3] = 0xa;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][4].y = 0x4074;
    g_9ec2[0][4] = 0x12;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][6].y = 0x2328;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][7].x = 0x2328;
    g_9ec2[0][7] = 0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][1].y = 0x2af8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][4].x = 0x2af8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][8].y = 0x2af8;
    g_9ec2[0][8] = 9;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][8].x = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][9].x = 0x3e80;
    g_9ec2[0][10] = 5;
    g_9ec2[0][11] = 0xc;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][3].x = 0x36b0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][13].y = 0x36b0;
    g_9ec2[0][13] = 0xe;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][14].y = 0x4268;
    g_9ec2[0][14] = 0xf;
    g_9ec2[0][15] = 0x10;
    g_9ec2[0][16] = 0x11;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][11].x = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][12].x = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][14].x = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][15].x = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][16].y = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][17].y = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][18].x = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][18].y = 0x4650;
    g_9ec2[0][18] = 0x13;
    g_9ec2[0][19] = 0x14;
    g_9ec2[0][20] = 0x15;
    g_9f3a[0][0] = 0xb;
    g_9ec2[0][21] = 0xb;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][13].x = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][22].x = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][12].y = 0x1f40;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][22].y = 0x1f40;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][23].x = 0x38a4;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][0].x = 0x4c2c;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][2].x = 0x4c2c;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][23].y = 0x4c2c;
    g_9ec2[0][9] = 2;
    g_9ec2[0][23] = 2;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][1].x = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][2].y = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][3].y = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][15].y = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][16].x = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][24].x = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][24].y = 0x53fc;
    g_9ebf[0] = 3;
    g_9ec2[0][2] = 3;
    g_9ec2[0][24] = 3;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][25].x = 0x157c;
    g_9ec2[0][5] = 6;
    g_9ec2[0][25] = 6;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][26].x = 0x4844;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][26].y = 0x2710;
    g_9ec2[0][12] = 1;
    g_9ec2[0][22] = 1;
    g_9ec2[0][26] = 1;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][17].x = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][25].y = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][27].x = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][5].y = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][9].y = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][19].y = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][27].y = 0x3a98;
    g_9ebc[0] = 4;
    g_9ec2[0][17] = 4;
    g_9ec2[0][27] = 4;
    g_9ec2[0][6] = 7;
    g_9ec2[0][28] = 7;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][10].x = 0x32c8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][10].y = 0x32c8;
    g_a120[0].x = 0x32c8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][20].y = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][21].x = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][28].x = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][28].y = 0x1b58;
    g_a120[0].y = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][11].y = 0xbb8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][19].x = 0xbb8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][20].x = 0xbb8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][21].y = 0xbb8;
    g_9ea8[0].x = 0xbb8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][0].y = 0x1770;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][5].x = 0x1770;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][6].x = 0x1770;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[0][7].y = 0x1770;
    g_9ea8[0].y = 0x1770;
    lstrcpy(g_a12c[1], "SDISPEED");
    g_9eb9[1] = 0x19;
    g_9eb6[1] = 0xa;
    g_9ec2[1][0] = 0xa;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][2].x = 0x53fc;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][3].y = 0x55f0;
    g_9ec2[1][6] = 7;
    g_9ec2[1][7] = 0xe;
    g_9ec2[1][8] = 0x17;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][7].x = 0xdac;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][9].x = 0xdac;
    g_9ec2[1][9] = 0;
    g_9ec2[1][3] = 0xb;
    g_9ec2[1][10] = 0xb;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][2].y = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][11].y = 0x4a38;
    g_9ec2[1][2] = 2;
    g_9ec2[1][11] = 2;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][3].x = 0x4650;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][10].x = 0x4650;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][11].x = 0x4650;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][12].x = 0x4650;
    g_9ec2[1][12] = 0xd;
    g_9ec2[1][13] = 6;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][14].x = 0x1d4c;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][5].x = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][8].y = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][10].y = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][12].y = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][13].y = 0x2ee0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][14].y = 0x2ee0;
    g_9ec2[1][14] = 9;
    g_9ec2[1][1] = 0x10;
    g_9ec2[1][15] = 0x10;
    g_9ec2[1][16] = 0x11;
    g_9ec2[1][17] = 0x12;
    g_9ec2[1][18] = 0x15;
    g_9ec2[1][5] = 0x14;
    g_9ec2[1][19] = 0x14;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][0].x = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][6].y = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][7].y = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][17].y = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][18].x = 0x5208;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][20].y = 0x5208;
    g_9ebc[1] = 4;
    g_9ec2[1][20] = 4;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][15].x = 0x5dc0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][16].x = 0x5dc0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][17].x = 0x5dc0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][18].y = 0x5dc0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][19].y = 0x5dc0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][21].y = 0x5dc0;
    g_9ec2[1][21] = 0x16;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][1].y = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][16].y = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][22].y = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][13].x = 0x1f40;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][23].y = 0x1f40;
    g_9ec2[1][23] = 0x18;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][15].y = 0x3e8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][21].x = 0x3e8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][22].x = 0x3e8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][23].x = 0x3e8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][24].x = 0x3e8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][24].y = 0x3e8;
    g_9ec2[1][24] = 0xf;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][25].x = 0x4844;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][25].y = 0x30d4;
    g_9ec2[1][25] = 1;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][26].x = 0x34bc;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][26].y = 0x396c;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][27].x = 0xbb8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][4].x = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][4].y = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][5].y = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][19].x = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][20].x = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][27].y = 0x3a98;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][0].y = 0xfa0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][8].x = 0xfa0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][9].y = 0xfa0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][28].x = 0xfa0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][28].y = 0x3520;
    g_9f3a[1][1] = 8;
    g_9ec2[1][22] = 8;
    g_9ec2[1][27] = 8;
    g_9ec2[1][28] = 8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][29].x = 0x3afc;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][29].y = 0x3840;
    g_9f3a[1][0] = 5;
    g_9ec2[1][4] = 5;
    g_9ec2[1][26] = 5;
    g_9ec2[1][29] = 5;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][30].x = 0x5460;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][1].x = 0x5014;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][30].y = 0x5014;
    g_9ebf[1] = 3;
    g_9ec2[1][30] = 3;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][31].x = 0x125c;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][6].x = 0x2af8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[1][31].y = 0x2af8;
    g_9ec2[1][31] = 9;
    g_a120[1].x = 0x2ee0;
    g_a120[1].y = 0x1388;
    g_9ea8[1].x = 0x3e8;
    g_9ea8[1].y = 0xfa0;
    lstrcpy(g_a12c[2], "GRANDPRI");
    g_9eb9[2] = 0x1f;
    g_9ebc[2] = 5;
    g_9f3a[2][1] = 0xc;
    g_9ec2[2][0] = 1;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][1].y = 0x251c;
    g_9ec2[2][2] = 3;
    g_9ebf[2] = 4;
    g_9ec2[2][3] = 4;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][5].y = 0x1770;
    g_9ec2[2][6] = 7;
    g_9f3a[2][0] = 0xa;
    g_9ec2[2][9] = 0xa;
    g_9ec2[2][12] = 0x1e;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][2].x = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][3].x = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][3].y = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][4].y = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][6].y = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][13].x = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][14].x = 0x1c52;
    g_9ec2[2][14] = 0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][0].y = 0x2af8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][14].y = 0x2af8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][15].y = 0x2af8;
    g_9eb6[2] = 0xe;
    g_9ec2[2][1] = 0xe;
    g_9ec2[2][15] = 0xe;
    g_9ec2[2][16] = 0x12;
    g_9ec2[2][5] = 0x11;
    g_9ec2[2][17] = 0x11;
    g_9ec2[2][18] = 0x14;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][0].x = 0x4268;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][5].x = 0x4268;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][8].y = 0x4268;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][17].x = 0x4268;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][19].y = 0x4268;
    g_9ec2[2][8] = 0x13;
    g_9ec2[2][19] = 0x13;
    g_9ec2[2][20] = 0x16;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][1].x = 0x2710;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][11].x = 0x2710;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][21].x = 0x2710;
    g_9ec2[2][11] = 0x15;
    g_9ec2[2][21] = 0x15;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][22].x = 0xfa0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][18].x = 0x59d8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][19].x = 0x59d8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][20].x = 0x59d8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][20].y = 0x59d8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][21].y = 0x59d8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][22].y = 0x59d8;
    g_9ec2[2][22] = 0x17;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][15].x = 0x7d0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][16].x = 0x7d0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][16].y = 0x7d0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][17].y = 0x7d0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][18].y = 0x7d0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][23].x = 0x7d0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][11].y = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][23].y = 0x4a38;
    g_9ec2[2][23] = 0x10;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][6].x = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][7].x = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][9].x = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][9].y = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][10].y = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][12].y = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][24].x = 0x4e20;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][2].y = 0x2328;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][24].y = 0x2328;
    g_9ec2[2][4] = 0x19;
    g_9ec2[2][24] = 0x19;
    g_9ec2[2][25] = 0x1a;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][25].y = 0x1f40;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][26].x = 0x1f40;
    g_9ec2[2][26] = 2;
    g_9ec2[2][27] = 0x1d;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][10].x = 0x32c8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][27].x = 0x32c8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][28].x = 0x32c8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][4].x = 0x36b0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][7].y = 0x36b0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][13].y = 0x36b0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][25].x = 0x36b0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][28].y = 0x36b0;
    g_9ec2[2][7] = 0x1c;
    g_9ec2[2][10] = 0x1c;
    g_9ec2[2][13] = 0x1c;
    g_9ec2[2][28] = 0x1c;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][12].x = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][26].y = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][29].x = 0x1b58;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][8].x = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][27].y = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][29].y = 0x3e80;
    g_9ec2[2][29] = 0xc;
    g_9ec2[2][31] = 1;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][32].x = 0xfa0;
    g_9ec2[2][32] = 3;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][33].y = 0x38a4;
    g_9ec2[2][33] = 8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][33].x = 0x4268;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][34].x = 0x4268;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][34].y = 0x4c2c;
    g_9ec2[2][34] = 9;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][35].x = 0x1194;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][35].y = 0x4a38;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][30].x = 0x1388;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][36].y = 0x1388;
    g_9ec2[2][36] = 5;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][37].x = 0x55f0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][30].y = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][36].x = 0x3e80;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][37].y = 0x3e80;
    g_9ec2[2][37] = 7;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][38].y = 0x445c;
    g_9ec2[2][38] = 0xb;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][32].y = 0xbb8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][39].x = 0xbb8;
    g_9ec2[2][30] = 0xd;
    g_9ec2[2][35] = 0xd;
    g_9ec2[2][39] = 0xd;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][31].y = 0x2710;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][38].x = 0x2710;
    g_a120[2].x = 0x2710;
    g_a120[2].y = 0x3a98;
    g_9ea8[2].x = 0x2af8;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][31].x = 0x36b0;
    VIEWP(POINT (*)[0x28], g_9f40, 0)[2][39].y = 0x36b0;
    g_9ea8[2].y = 0x36b0;
}

/* Finds or builds the sprite surface (23..27) for the key (k1, k2, type)
 * kept in g_38a4: returns its index (1 when none is free). Draws 16 cells
 * of bitmap k1 as background and bitmap k2 rotated round a circle (or,
 * with flag, 16 straight frames) on top, then stores the cell size and
 * border in g_4d90[rec] [inferred]. pal0 is read uninitialised when
 * g_920e is 0 (as in the original). */
/* 10:18b0 */
int16_t fn_10_18b0(int16_t k1, int16_t k2, int16_t type, int16_t flag, int16_t rec)
{
    int16_t sz0;
    int16_t sz;
    int16_t m;
    int16_t half;
    int16_t cell;
    int16_t i;
    int16_t free;
    int16_t k;
    char col;
    HDC dc0;
    HDC dc1;
    HBITMAP bm0;
    HBITMAP old0;
    HBITMAP bm1;
    HBITMAP old1;
    HBITMAP bm2;
    HPALETTE pal0 = 0;
    int16_t r;
    int16_t ang;
    POINT d;
    BITMAP bmp;
    int16_t mode;

    free = 0;
    for (i = 23; i < 28; i++) {
        if (!surface_dcs[i])
            free = i;
        if (g_38a4[i - 23].b == k1 && g_38a4[i - 23].a == k2 && g_38a4[i - 23].c == type)
            return i;
    }
    if (free == 0)
        return 1;
    if (free >= 28)
        return 1;
    k = free - 23;
    g_38a4[k].b = k1;
    g_38a4[k].a = k2;
    g_38a4[k].c = type;
    if (k1 != -1) {
        bm0 = load_dll_image(k1, 3, -1);
        GetObject(bm0, 14, &bmp);
        dc0 = CreateCompatibleDC(main_dc);
        old0 = SelectObject(dc0, bm0);
        sz0 = image_height();
    } else {
        sz0 = 0;
        dc0 = 0;
    }
    cell = object_records[8]->frame_gap;
    if (game_state == 1 && ((HI16(frame_count)) || (LO16(frame_count)))) {
        if (ini_quick == 1 || ini_quick == 2)
            mode = 1;
        else
            mode = 0;
    } else if (ini_quick == 2)
        mode = 1;
    else
        mode = 0;
    if (type == 1)
        col = 9;
    else if (type == 4)
        col = 15;
    else
        col = 12;
    build_surface(28, k2, "", 1, 100, type, type, 1, -1, col, col, 0, mode);
    SelectObject(surface_dcs[28], surface_old_bitmaps[28]);
    bm1 = make_dll_mask(surface_bitmaps[28]);
    SelectObject(surface_dcs[28], surface_bitmaps[28]);
    dc1 = CreateCompatibleDC(main_dc);
    old1 = SelectObject(dc1, bm1);
    bm2 = load_dll_image(k2, 0, -1);
    GetObject(bm2, 14, &bmp);
    sz = image_height();
    DeleteObject(bm2);
    if ((int16_t)(sz * 2) > sz0 && !flag)
        m = sz * 2 - 1;
    else if (sz > sz0 && flag)
        m = sz;
    else
        m = sz0;
    for (i = 23; i < 28; i++)
        if (!surface_dcs[i])
            free = i;
    if (m & 1)
        cell = 5;
    else
        cell = 6;
    surface_dcs[free] = CreateCompatibleDC(main_dc);
    surface_bitmaps[free] = CreateCompatibleBitmap(main_dc, m * 16 + cell * 17, cell * 2 + m);
    surface_old_bitmaps[free] = SelectObject(surface_dcs[free], surface_bitmaps[free]);
    if (game_palette) {
        if (dc0)
            pal0 = SelectPalette(dc0, game_palette, 0);
        surface_old_palettes[free] = SelectPalette(surface_dcs[free], game_palette, 0);
    }
    PatBlt(surface_dcs[free], 0, 0, m * 16 + cell * 17, cell * 2 + m, BLACKNESS);
    if (k1 != -1) {
        for (i = 0; i < 16; i++)
            BitBlt(surface_dcs[free], (int16_t)(m - sz0) / 2 + (cell + m) * i + cell, (int16_t)(m - sz0) / 2 + cell,
                   sz0, sz0, dc0, 0, 0, SRCCOPY);
        SelectObject(dc0, old0);
        if (pal0)
            SelectPalette(dc0, pal0, 0);
        DeleteDC(dc0);
        if (bm0) {
            DeleteObject(bm0);
            bm0 = 0;
        }
    }
    r = half = sz / 2;
    if (!flag) {
        for (i = 0, ang = 270; i < 16; i++, ang -= i % 2 + 22) {
            d.x = (int16_t)(cos_deg(ang) * r) / 128 + half;
            d.y = half - (int16_t)(sin_deg(ang) * r) / 128;
            BitBlt(surface_dcs[free], (cell + m) * i + m / 2 - d.x + cell, m / 2 - d.y + cell,
                   sz, sz, dc1, i * sz, 0, SRCAND);
            BitBlt(surface_dcs[free], (cell + m) * i + m / 2 - d.x + cell, m / 2 - d.y + cell,
                   sz, sz, surface_dcs[28], i * sz, 0, SRCPAINT);
        }
    } else {
        for (i = 0; i < 16; i++)
            BitBlt(surface_dcs[free], (cell + m) * i + (int16_t)(m - sz) / 2 + cell, (int16_t)(m - sz) / 2 + cell,
                   sz, sz, surface_dcs[28], i * sz, 0, SRCCOPY);
    }
    free_mem_dc(28, 0);
    SelectObject(dc1, old1);
    DeleteDC(dc1);
    DeleteObject(bm1);
    rescale_surface(free, 1, 1, 1);
    if (m & 1) {
        cell = 4;
        m++;
    } else
        cell = 6;
    g_4d90[rec].f_08 = m;
    g_4d90[rec].f_09 = cell;
    return free;
}

/* Sets the per-list object defaults (sizes scaled by the zoom g_9156,
 * draw/collision handlers f5e/f62/f66) for every object of lists 0..11,
 * then clears g_2408 and g_238c. f28 is stored twice for list 0 (as in
 * the original). */
/* 10:0b94 */
void fn_10_0b94(void)
{
    int16_t i;
    int16_t v6;
    int16_t v8;

    for (i = 0; i < object_counts[0]; i++) {
        object_records[0][i].size = SC(32);
        object_records[0][i].world_size = 256;
        object_records[0][i].frame_gap = SC(6);
        object_records[0][i].heading = i;
        object_records[0][i].mass = 160;
        object_records[0][i].hit_sound = 18;
        object_records[0][i].radar_brush = 2;
        object_records[0][i].draw_radar = draw_radar_square;
        object_records[0][i].on_damage = fn_07_233c;
        object_records[0][i].f_53 = 1;
        object_records[0][i].heading = i;
    }
    for (i = 0; i < object_counts[1]; i++) {
        object_records[1][i].size = SC(20);
        object_records[1][i].frame_gap = SC(6);
        object_records[1][i].world_size = 160;
        object_records[1][i].mass = 60;
        object_records[1][i].hit_sound = 18;
        object_records[1][i].radar_color = 0x808000L;
        object_records[1][i].max_damage = 14;
        object_records[1][i].damage = 0;
        object_records[1][i].f_18 = 1;
        object_records[1][i].pos.x = -1000;
        object_records[1][i].pos.y = -1000;
        object_records[1][i].on_destroy = fn_07_2e02;
        object_records[1][i].draw_radar = draw_radar_dot;
        object_records[1][i].on_damage = add_damage;
        object_records[1][i].f_53 = 0;
        object_records[1][i].f_48 = 1;
    }
    for (i = 0; i < object_counts[2]; i++) {
        object_records[2][i].size = SC(14);
        object_records[2][i].frame_gap = SC(2);
        object_records[2][i].world_size = 104;
        object_records[2][i].mass = 55;
        object_records[2][i].f_48 = 0;
        object_records[2][i].hit_sound = 7;
        object_records[2][i].f_2f = 4;
        object_records[2][i].radar_color = 0xffffL;
        object_records[2][i].draw_radar = draw_radar_dot;
        object_records[2][i].on_damage = fn_08_95f2;
        object_records[2][i].f_53 = 0;
    }
    for (i = 0; i < object_counts[3]; i++) {
        if (i < (int16_t)(object_counts[3] - g_92ea)) {
            object_records[3][i].size = SC(44);
            object_records[3][i].world_size = 344;
            object_records[3][i].mass = 1400;
            object_records[3][i].draw_radar = fn_11_3bae;
            object_records[3][i].max_damage = 60;
            object_records[3][i].frame_gap = SC(4);
        } else {
            object_records[3][i].size = SC(22);
            object_records[3][i].world_size = 168;
            object_records[3][i].mass = 350;
            object_records[3][i].draw_radar = draw_radar_dot;
            object_records[3][i].max_damage = 200;
            object_records[3][i].frame_gap = SC(4);
            if (display_size == 2)
                object_records[3][i].frame_gap = 4;
            if (display_size == 1 && g_0740)
                object_records[3][i].frame_gap = 2;
            if (display_size == 0 && g_0740)
                object_records[3][i].frame_gap = 1;
        }
        object_records[3][i].f_48 = 9;
        object_records[3][i].hit_sound = 8;
        object_records[3][i].radar_brush = 4;
        object_records[3][i].radar_color = 0xc0c0c0L;
        object_records[3][i].on_damage = fn_07_5090;
        object_records[3][i].f_53 = 0;
        object_records[3][i].f_54 = 0;
    }
    if (!meal) {
        v6 = 36;
        v8 = 6;
    } else {
        v6 = 30;
        v8 = 4;
    }
    for (i = 0; i < object_counts[4]; i++) {
        object_records[4][i].size = SC(v6);
        object_records[4][i].world_size = v6 * 8;
        object_records[4][i].frame_gap = SC(v8);
        object_records[4][i].mass = 110;
        object_records[4][i].hit_sound = 30;
        object_records[4][i].radar_color = 0xffL;
        object_records[4][i].f_48 = 10;
        object_records[4][i].radar_brush = 5;
        object_records[4][i].draw_radar = fn_11_3bae;
        object_records[4][i].on_damage = fn_12_0dc4;
        object_records[4][i].f_53 = 1;
        object_records[4][i].f_54 = 0;
    }
    for (i = 0; i < object_counts[5]; i++) {
        object_records[5][i].mass = 120;
        object_records[5][i].hit_sound = 100;
        object_records[5][i].radar_color = 0xffL;
        object_records[5][i].draw_radar = draw_radar_dot;
        object_records[5][i].on_damage = fn_07_570a;
        object_records[5][i].f_53 = 0;
        object_records[5][i].f_54 = 0;
    }
    for (i = 0; i < object_counts[6]; i++) {
        object_records[6][i].mass = 20;
        object_records[6][i].hit_sound = 6;
        object_records[6][i].radar_color = 0x7f00L;
        object_records[6][i].max_damage = -1;
        object_records[6][i].f_48 = 5;
        object_records[6][i].draw_radar = draw_radar_dot;
        object_records[6][i].on_damage = add_damage;
        object_records[6][i].f_53 = 0;
        object_records[6][i].f_54 = 0;
    }
    object_records[7][0].size = SC(40);
    object_records[7][0].world_size = 320;
    object_records[7][0].frame_gap = SC(6);
    object_records[7][0].mass = 800;
    object_records[7][0].hit_sound = 8;
    object_records[7][0].f_18 = 1;
    object_records[7][0].max_damage = 800;
    object_records[7][0].radar_brush = 1;
    object_records[7][0].f_48 = 7;
    object_records[7][0].on_destroy = explode_object;
    object_records[7][0].draw_radar = draw_radar_ship;
    object_records[7][0].on_damage = fn_16_085e;
    object_records[7][0].f_53 = 0;
    object_records[7][0].f_54 = 0;
    for (i = 0; i < object_counts[8]; i++) {
        object_records[8][i].vx = 0;
        object_records[8][i].vy = 0;
        object_records[8][i].f_53 = 0;
    }
    for (i = 0; i < object_counts[9]; i++) {
        object_records[9][i].size = SC(38);
        object_records[9][i].world_size = 296;
        object_records[9][i].frame_gap = SC(4);
        object_records[9][i].mass = 360;
        object_records[9][i].f_18 = 1;
        object_records[9][i].hit_sound = 18;
        object_records[9][i].radar_brush = 6;
        object_records[9][i].max_damage = 80;
        object_records[9][i].f_48 = 4;
        object_records[9][i].draw_radar = draw_radar_square;
        object_records[9][i].on_damage = add_damage;
        object_records[9][i].on_destroy = explode_object;
        object_records[9][i].f_53 = 0;
        object_records[9][i].f_54 = 0;
        object_records[9][i].f_2f = 7;
    }
    for (i = 0; i < object_counts[10]; i++) {
        object_records[10][i].size = SC(12);
        object_records[10][i].world_size = 96;
        object_records[10][i].frame_gap = SC(6);
        object_records[10][i].vx = 0;
        object_records[10][i].vy = 0;
        object_records[10][i].mass = 11;
        object_records[10][i].f_18 = 1;
        object_records[10][i].hit_sound = 6;
        object_records[10][i].radar_brush = 4;
        object_records[10][i].radar_color = 0x7f7f7fL;
        object_records[10][i].max_damage = -1;
        object_records[10][i].f_48 = 0;
        object_records[10][i].on_destroy = explode_object;
        object_records[10][i].draw_radar = draw_radar_dot;
        object_records[10][i].on_damage = add_damage;
        object_records[10][i].f_53 = 0;
        object_records[10][i].f_54 = 0;
    }
    for (i = 0; i < object_counts[11]; i++) {
        object_records[11][i].frame_gap = SC(4);
        object_records[11][i].mass = 101;
        object_records[11][i].f_18 = 1;
        object_records[11][i].hit_sound = 18;
        object_records[11][i].radar_brush = 2;
        object_records[11][i].max_damage = 400;
        object_records[11][i].f_48 = 5;
        object_records[11][i].draw_radar = draw_radar_square;
        object_records[11][i].on_damage = add_damage;
        object_records[11][i].on_destroy = fn_12_6a60;
        object_records[11][i].f_53 = 1;
        object_records[11][i].f_54 = 0;
    }
    g_238c = g_2408 = 0;
}
