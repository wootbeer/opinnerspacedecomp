/* INSPACE.EXE segment 14 (selector 1068). */
#include "game.h"

#define SC(n) ((n) << display_size >> 1)

/* 14:455c */
int16_t shp_offered(int16_t k)
{
    if (g_11aa)
        return 1;
    switch (bod_records[shp_records[k].body].f_21) {
    case 178: case 310: case 320: case 400: case 440: case 450: case 520:
    case 550: case 560: case 590: case 600: case 604: case 605: case 710:
    case 720: case 730: case 750: case 890: case 900: case 930: case 950:
        return 0;
    }
    return 1;
}

/* Pick a random entry of the DS:6e20 table and copy its name [inferred]. */
/* 14:31d0 */
int16_t fn_14_31d0(int16_t a, LPSTR out)
{
    int16_t k, n, ok;

    ok = 0;
    n = rand() % 20 + 10;
    do {
        k = rand() % shp_count;
        ok = 1;
        if (shp_records[k].name[0] == 0)
            ok = 0;
        if (!shp_offered(k))
            ok = 0;
        if (shp_records[k].team == 7 && a == 0)
            ok = 0;
        if (n > 0)
            n--;
    } while (n != 0 || !ok);
    lstrcpy(out, shp_records[k].name);
    return k;
}

/* 14:4520 */
int16_t smart_of_pilot(int16_t key, int16_t last)
{
    int16_t i;

    for (i = 0; i <= last; i++)
        if (smarts[i].pilot == key)
            return i;
    return -1;
}

/* Load MASTER.BOD (ShipPath in the ini) into the REC2C table [inferred].
 * Returns 0 ok, 1 already loaded, 2 open failed, 3 no memory, 4 read failed. */
/* 14:3db6 */
int16_t load_master_bod(void)
{
    HFILE fh;
    OFSTRUCT of;
    uint32_t len;
    char path[128];

    if (bod_handle)
        return 1;
    GetPrivateProfileString(app_name, "ShipPath", "", path, 0x6d, ini_name);
    if (path[lstrlen(path) - 1] != '\\')
        lstrcat(path, "\\");
    lstrcat(path, "MASTER.BOD");
    fh = OpenFile(path, &of, OF_READ);
    if (fh == HFILE_ERROR)
        return 2;
    bod_count = (len = _filelength(fh)) / sizeof(REC2C);
    bod_handle = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,
                         len = (uint16_t)(bod_count * sizeof(REC2C)));
    bod_records = (REC2C *)GlobalLock(bod_handle);
    if (!bod_handle)
        return 3;
    if (!lread_all(fh, (char *)bod_records, len)) {
        GlobalUnlock(bod_handle);
        GlobalFree(bod_handle);
        _lclose(fh);
        return 4;
    }
    _lclose(fh);
    fh = 0;
    return 0;
}

/* Load MASTER.SHP into the REC41 table [inferred]; same results. */
/* 14:3eda */
int16_t load_master_shp(void)
{
    HFILE fh;
    OFSTRUCT of;
    uint32_t len;
    char path[128];

    if (shp_handle)
        return 1;
    load_master_bod();
    GetPrivateProfileString(app_name, "ShipPath", "", path, 0x6d, ini_name);
    if (path[lstrlen(path) - 1] != '\\')
        lstrcat(path, "\\");
    lstrcat(path, "MASTER.SHP");
    fh = OpenFile(path, &of, OF_READ);
    if (fh == HFILE_ERROR) {
        g_9498++;
        return 2;
    }
    shp_count = (len = _filelength(fh)) / sizeof(REC_41);
    shp_handle = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,
                         len = (uint16_t)(shp_count * sizeof(REC_41)));
    shp_records = (REC_41 *)GlobalLock(shp_handle);
    if (!shp_handle)
        return 3;
    if (!lread_all(fh, (char *)shp_records, len)) {
        GlobalUnlock(shp_handle);
        GlobalFree(shp_handle);
        _lclose(fh);
        return 4;
    }
    _lclose(fh);
    fh = 0;
    return 0;
}

/* 14:4006 */
int16_t lread_all(HFILE f, char *buf, uint32_t len)
{
    char *p;
    int16_t n;

    p = buf;
    while (len != 0) {
        n = len > 0x7fff ? 0x7fff : (int16_t)len;
        if (_lread(f, p, n) != (uint16_t)n)
            return 0;
        len -= n;
        p += n;
    }
    return 1;
}

/* 14:4074 */
void free_master_files(void)
{
    if (shp_records) {
        GlobalUnlock(shp_handle);
        shp_records = 0;
        GlobalFree(shp_handle);
        shp_handle = 0;
    }
    if (bod_records) {
        GlobalUnlock(bod_handle);
        bod_records = 0;
        GlobalFree(bod_handle);
        bod_handle = 0;
    }
}

/* Rating of record n [inferred]: class index 1..10 whose [lo, hi) range
 * holds the score; falls off the end (returns the score in ax) when none. */
/* 14:40d8 */
int16_t fn_14_40d8(int16_t n)
{
    int16_t k, a, b, u1, c, u2;

    a = shp_records[n].armor * bod_records[shp_records[n].body].mass / 36;
    u1 = 22 * bod_records[shp_records[n].body].f_1d / max(shp_records[n].thrust, 22);
    b = ((10 * shp_records[n].thrust - bod_records[shp_records[n].body].drag)
         / bod_records[shp_records[n].body].mass - u1) * 2;
    c = g_1332[(int)shp_records[n].weapon];
    if (!(shp_records[n].flags & 4))
        a = (int16_t)(a * 3) / 4;
    if (shp_records[n].flags & 8)
        a = (int16_t)(a * 6) / 5;
    if (bod_records[shp_records[n].body].flags & 2)
        a = (int16_t)(a * 6) / 5;
    if (!(shp_records[n].flags & 0x10))
        b = (int16_t)(b * 5) / 6;
    u2 = c + b + a;
    for (k = 1; k < 11; k++)
        if (g_0952[k] <= u2 && g_096c[k] > u2)
            return k;
    return u2;
}

/* (Re)load the sprite of object n [inferred]. */
/* 14:11a8 */
void fn_14_11a8(int16_t n)
{
    int16_t slot, c, j, r, v, rec, u;
    char sel;
    int16_t f2, f1;

    c = smarts[n].cls;
    slot = n + 40;
    if (smarts[n].f_050 != n && smarts[smarts[n].f_050].f_0ad
        && smarts[smarts[n].f_050].f_0ac) {
        if (ship_classes[c].f_46) {
            fn_10_86e2(n);
            fn_10_5d3c(n);
        }
        goto done;
    }
    if (surface_dcs[slot] && smarts[n].f_0ac && smarts[n].f_0ad)
        goto done;
    if (surface_dcs[slot])
        f1 = 1;
    else
        f1 = 0;
    if (smarts[n].f_0e4)
        sel = 0;
    else
        sel = 2;
    if (smarts[n].has_shield)
        sel = 1;
    if (game_state == 1 && frame_count > 0) {
        if ((ini_quick == 1 && n != main_ship) || ini_quick == 2)
            f2 = 1;
        else
            f2 = 0;
    } else if (ini_quick == 2)
        f2 = 1;
    else
        f2 = 0;
    build_surface(slot, ship_classes[c].f_36, ship_classes[c].f_84, 1, 0x63, LO16(ship_classes[c].f_a9), HI16(ship_classes[c].f_a9), 1, 0, LO8(ship_classes[c].f_18), LO8(ship_classes[c].f_1a), sel, f2);
    r = image_height();
    if (r & 1)
        v = 5;
    else
        v = 6;
    if (smarts[n].pilot != -1) {
        pilots[smarts[n].pilot].f_7a = (char)r;
        pilots[smarts[n].pilot].f_7b = (char)v;
    } else if (!f1) {
        object_records[ship_type][n].size = r;
        object_records[ship_type][n].frame_gap = v;
    }
    u = smarts[n].pilot;
    if (u != -1)
        rec = pilots[u].ship;
    else
        rec = g_4ed8[(int)smarts[n].enemy_attitude];
    if (shp_handle) {
        ship_classes[c].f_68 = bod_records[shp_records[rec].body].f_1e - r / 2 - display_size;
        ship_classes[c].f_6a = bod_records[shp_records[rec].body].f_1f - r / 2;
        ship_classes[c].f_6c = -(ship_classes[c].f_68 + display_size);
        ship_classes[c].f_6e = ship_classes[c].f_6a;
    }
done:
    smarts[n].f_0ac = smarts[n].f_0ad = 1;
    for (j = 0; j < smarts[n].weapon_count; j++)
        if (weapon_types[(int)smarts[n].weapon[j]].f_12)
            fn_10_533a(smarts[n].weapon[j]);
}

/* Update object n's per-object scores and its top-5 list in g_6e24
 * [inferred]. */
/* 14:421c */
void fn_14_421c(int16_t n)
{
    int16_t s2, s1, j, i, m, flag = 0, mx2, mx;
    char b1, b2, k;

    k = smarts[n].pilot;
    if (k != -1) {
        for (i = 0; i <= last_smart; i++)
            smarts[n].relations[i + 8] = abs_int16(smarts[n].relations[i + 8]);
        for (j = 0; j < 5; j++)
            for (i = 0; i <= last_smart; i++)
                if (pilots[(int)k].f_17[j] == smarts[i].pilot)
                    pilots[(int)k].f_08[j] = smarts[n].relations[i + 8];
        for (j = 0; j <= last_smart; j++) {
            b2 = b1 = 0;
            mx = mx2 = 0;
            s1 = 0;
            s2 = 0;
            if (j != n && smarts[j].flag) {
                for (i = 1; i <= 5; i++) {
                    s2 += smarts[n].f_0f6[j][i];
                    if (smarts[n].f_0f6[j][i] > mx && i != 2) {
                        mx = smarts[n].f_0f6[j][i];
                        b2 = i;
                    }
                }
                for (i = 6; i <= 8; i++) {
                    s1 += smarts[n].f_0f6[j][i];
                    if (smarts[n].f_0f6[j][i] > mx2) {
                        mx2 = smarts[n].f_0f6[j][i];
                        b1 = i;
                    }
                }
                if ((int16_t)((8 - smarts[n].friend_attitude) * s1) < (int16_t)((8 - smarts[n].enemy_attitude) * s2)) {
                    if (smarts[n].relations[j + 8] <= s2) {
                        smarts[n].f_0ee[j] = b2;
                        smarts[n].relations[j + 8] = s2;
                        flag = 1;
                    } else
                        flag = 0;
                } else {
                    if (smarts[n].relations[j + 8] <= s1) {
                        smarts[n].f_0ee[j] = b1;
                        smarts[n].relations[j + 8] = s1;
                        flag = 1;
                    } else
                        flag = 0;
                }
            } else {
                smarts[n].f_0ee[j] = 0;
                smarts[n].relations[j + 8] = 0;
            }
        }
        if (flag) {
            for (i = 0; i <= last_smart; i++)
                for (j = 0; j < 5; j++)
                    if (pilots[(int)k].f_08[j] < smarts[n].relations[i + 8]) {
                        for (m = 4; m > j; m--) {
                            pilots[(int)k].f_12[m] = pilots[(int)k].f_12[m - 1];
                            pilots[(int)k].f_08[m] = pilots[(int)k].f_08[m - 1];
                            pilots[(int)k].f_17[m] = pilots[(int)k].f_17[m - 1];
                        }
                        pilots[(int)k].f_12[j] = smarts[n].f_0ee[i];
                        pilots[(int)k].f_08[j] = smarts[n].relations[i + 8];
                        pilots[(int)k].f_17[j] = smarts[i].pilot;
                        j = 5;
                    }
        }
    }
}

/* Give object n a g_6e24 record (new, or the weakest unused one when
 * full) built from ship type s, or reuse k0 [inferred]. */
/* 14:0dd6 */
void fn_14_0dd6(int16_t n, int16_t s, int16_t k0)
{
    int16_t i, j, m, best, bi, k;

    if (g_95b4 > g_95b2) {
        if (g_931a > 0x26) {
            int16_t flag;

            best = 1000;
            bi = -1;
            for (j = 1; j < 40; j++)
                if (pilots[j].f_06 < best) {
                    flag = 1;
                    for (m = 0; m < n; m++)
                        if (smarts[m].pilot == j)
                            flag = 0;
                    if (flag) {
                        best = pilots[j].f_06;
                        bi = j;
                    }
                }
            if (bi == -1) {
                MessageBeep(0);
                bi = 10;
            }
            for (i = 0; i < dir_record_count; i++)
                for (m = 0; m < 8; m++)
                    if (dir_records[i].f_1c0[m] == bi)
                        dir_records[i].f_1c0[m] = -1;
            k = bi;
        } else {
            g_931a++;
            GlobalUnlock(g_95a4);
            g_95a4 = GlobalReAlloc(g_95a4, (int32_t)(int16_t)(g_931a + 1) * 0x7c, GHND);
            pilots = (REC_7C *)GlobalLock(g_95a4);
            k = g_931a;
        }
        pilots[k].ship = s;
        for (j = 0; j < 40; j++)
            pilots[k].relations[j] = 0;
        for (j = 0; j < 4; j++)
            pilots[k].system_pct[j] = 100;
        for (j = 0; j < 5; j++) {
            pilots[k].f_12[j] = 0;
            pilots[k].f_08[j] = 0;
            pilots[k].f_17[j] = -1;
        }
        if (shp_records[s].weapon) {
            pilots[k].weapon_count = 2;
            if (g_11aa == 0 && weapon_types[(int)shp_records[s].weapon].f_3e != -1)
                pilots[k].weapon[1] = weapon_types[(int)shp_records[s].weapon].f_3e;
            else
                pilots[k].weapon[1] = shp_records[s].weapon;
            pilots[k].ammo[1] = 20;
        } else
            pilots[k].weapon_count = 1;
        pilots[k].f_06 = 15;
        pilots[k].f_73 = 1;
        pilots[k].f_72 = pilots[k].f_73;
        pilots[k].f_74 = 1;
        pilots[k].f_75 = 1;
        pilots[k].fuel_40ths = shp_records[s].fuel_tank;
        pilots[k].credit_tens = rand() % (int16_t)((g_9334 + 1) * 10) + 10;
        pilots[k].resources = rand() % (int16_t)((g_9334 + 1) * 50) + 150;
        pilots[k].waves_played = 0;
        pilots[k].team = shp_records[s].team;
        fn_09_5be0(n, k);
    } else {
        k = k0;
        for (i = 0; i < dir_record_count; i++)
            for (j = 0; j < 10; j++)
                if (dir_records[i].f_1c0[j] == k) {
                    dir_records[i].f_1c0[j] = -1;
                    break;
                }
        for (j = 0; j < 8; j++)
            if (dir_records[cur_dir_record].f_1c0[j] == -1) {
                dir_records[cur_dir_record].f_1c0[j] = k;
                break;
            }
        if (pilots[k].last_wave < (int16_t)(wave_number - 1))
            pilots[k].credit_tens += min((int16_t)((wave_number - pilots[k].last_wave) * (g_9334 + 15)), 200);
    }
    smarts[n].pilot = k;
    g_0992 += 40;
}

/* Set up object n for a new mission from its pilot record [inferred]. */
/* 14:1430 */
void fn_14_1430(int16_t n)
{
    int16_t i, t, j, c, g;

    t = smarts[n].pilot;
    if (t != -1)
        g = pilots[t].ship;
    else
        g = g_4ed8[(int)smarts[n].enemy_attitude];
    if ((int16_t)(shp_count - 1) < g) {
        pilots[t].ship = 0;
        g = pilots[t].ship;
    }
    c = smarts[n].cls;
    if (t != -1)
        ship_classes[c].team = pilots[t].team;
    else
        ship_classes[c].team = shp_records[g].team;
    smarts[n].f_147 = 0;
    fn_14_1b84(n, c, t, g);
    for (j = 0; j <= 8; j++)
        for (i = 0; i <= last_smart; i++)
            smarts[n].f_0f6[i][j] = 0;
    smarts[n].f_004 = n + 40;
    smarts[n].weapon[0] = 0;
    smarts[n].ammo[0] = 1;
    if (t != -1)
        smarts[n].weapon_count = pilots[t].weapon_count;
    g_8e08[n] = 1000000L;
    for (i = smarts[n].weapon_count; i < 10; i++)
        smarts[n].weapon[i] = 0;
    for (i = 0; i < 2; i++)
        (&smarts[n].friend_attitude)[i] = ((char *)&ship_classes[c])[0xa4 + i];
    smarts[n].goal.a = smarts[n].f_006 = 8;
    smarts[n].goal.b = smarts[n].f_008 = 0;
    smarts[n].f_038 = 3;
    smarts[n].f_03c = 2;
    smarts[n].f_148 = smarts[n].f_149 = -1;
    smarts[n].f_094 = 0;
    smarts[n].shielded = 0;
    object_records[ship_type][n].heading = 0;
    object_records[ship_type][n].f_51 = 0;
    smarts[n].f_010 = 0;
    smarts[n].f_002 = 0;
    smarts[n].cloaked = 0;
    if (n == main_ship && play_mode != 0)
        smarts[n].f_052 = 7;
    else
        smarts[n].f_052 = 0;
    if (ship_classes[c].team == 7 && smarts[n].enemy_attitude > 1) {
        smarts[n].f_052 = 0x14;
        smarts[n].f_054 = ship_type;
        smarts[n].f_056 = main_ship;
    }
    if (g_9320 == 7 && (n != main_ship || !flow_interactive)) {
        smarts[n].f_052 = 4;
        smarts[n].f_054 = 14;
        smarts[n].f_056 = main_ship;
        if (n == main_ship)
            set_target(n, 14, smarts[n].f_056 = 1);
        else
            set_target(n, 14, main_ship);
        smarts[n].f_058 = n;
    }
    if (t != -1) {
        smarts[n].weapon_count = pilots[t].weapon_count;
        for (j = 1; j < pilots[t].weapon_count; j++) {
            if (g_11aa == 0 && weapon_types[(int)pilots[t].weapon[j]].f_3e != -1)
                pilots[t].weapon[j] = weapon_types[(int)pilots[t].weapon[j]].f_3e;
            smarts[n].weapon[j] = pilots[t].weapon[j];
            smarts[n].ammo[j] = pilots[t].ammo[j];
        }
        if (g_104c[0].b)
            give_weapon(n, 13);
        for (j = 0; j < 4; j++)
            (&smarts[n].system_pct[0])[j] = pilots[t].system_pct[j];
        for (i = 0; i <= last_smart; i++) {
            smarts[n].relations[i + 8] = 0;
            smarts[n].f_0ee[i] = 0;
        }
        for (j = 0; j < 5; j++)
            for (i = 0; i <= last_smart; i++)
                if (pilots[t].f_17[j] == smarts[i].pilot
                    && pilots[t].f_08[j] > 1 && i != n) {
                    smarts[n].f_0ee[i] = pilots[t].f_12[j];
                    smarts[n].relations[i + 8] = pilots[t].f_08[j];
                }
        for (j = 0; j <= last_smart; j++)
            for (i = 0; i < 3; i++)
                if (g_4eec[ship_classes[c].team][i] == smarts[j].pilot
                    && smarts[j].pilot >= 0
                    && smarts[n].relations[j + 8] < 15) {
                    smarts[n].f_0ee[j] = 4;
                    smarts[n].relations[j + 8] += 15;
                }
        smarts[n].fuel = 40 * (uint8_t)pilots[t].fuel_40ths;
        if (n != main_ship)
            smarts[n].fuel = max(smarts[n].fuel, (int16_t)(ship_classes[c].fuel_max * 2) / 3);
        if (ship_classes[c].fuel_max < smarts[n].fuel) {
            smarts[n].fuel = ship_classes[c].fuel_max;
            pilots[t].fuel_40ths = ship_classes[c].fuel_max / 40;
        }
        if (smarts[main_ship].f_0e4 == 0)
            smarts[n].f_0ac = smarts[n].f_0ad = 1;
        else {
            smarts[n].f_0ac = pilots[t].f_72;
            smarts[n].f_0ad = pilots[t].f_73;
        }
        smarts[n].f_024 = pilots[t].f_74;
        smarts[n].f_00a = pilots[t].f_75;
        smarts[n].credit = 10L * pilots[t].credit_tens;
        smarts[n].resources = pilots[t].resources;
        smarts[n].f_082 = pilots[t].f_06;
        smarts[n].f_000 = 0;
        if ((int16_t)(pilots[t].last_wave - wave_number) == -1)
            pilots[t].f_78++;
        else if (pilots[t].f_78 > 1) {
            smarts[n].f_000 = 4;
            pilots[t].f_78 = 1;
        } else
            pilots[t].f_78 = 0;
        if (pilots[t].last_wave != wave_number)
            pilots[t].waves_played++;
        pilots[t].last_wave = (char)wave_number;
        for (j = 0; j < last_smart; j++)
            smarts[n].relations[j] = 10 * pilots[t].relations[smarts[j].pilot];
    } else {
        smarts[n].weapon_count = 3;
        smarts[n].weapon[1] = 15;
        smarts[n].ammo[1] = 1;
        smarts[n].weapon[2] = shp_records[g].weapon;
        smarts[n].ammo[2] = 20;
        if (smarts[n].enemy_attitude == 0) {
            smarts[n].f_052 = 0x17;
            smarts[n].f_054 = ship_type;
            smarts[n].f_056 = smart_of_pilot(g_9346, last_smart);
            smarts[n].f_0cd = (char)smarts[n].f_056;
            if (smarts[n].f_0cd < 0)
                smarts[n].f_0cd = (char)(smarts[n].f_056 = main_ship);
            smarts[n].f_0ed = 1;
        }
        for (j = 0; j < 4; j++)
            (&smarts[n].system_pct[0])[j] = 100;
        for (j = 0; j < 5; j++) {
            smarts[n].f_0ee[j] = 0;
            smarts[n].relations[j + 8] = 0;
        }
        smarts[n].fuel = 40 * shp_records[g].fuel_tank;
        smarts[n].f_0ad = smarts[n].f_0ac = 1;
        smarts[n].f_00a = smarts[n].f_024 = 2;
        smarts[n].resources = 100;
        smarts[n].credit = 0;
        smarts[n].f_082 = 0;
        for (j = 0; j < last_smart; j++)
            smarts[n].relations[j] = 0;
    }
}

/* Fill class record c (and object n) from body g and pilot t [inferred]. */
/* 14:1b84 */
void fn_14_1b84(int16_t n, int16_t c, int16_t t, int16_t g)
{
    int16_t i;
    (void)t;

    ship_classes[c].f_4e = 1;
    ship_classes[c].f_18 = shp_records[g].f_07;
    ship_classes[c].f_1a = shp_records[g].f_08;
    if (ship_classes[c].f_18 == 12)
        LO16(ship_classes[c].f_a9) = bod_records[shp_records[g].body].f_15;
    else
        LO16(ship_classes[c].f_a9) = 0;
    if (ship_classes[c].f_1a == 12)
        HI16(ship_classes[c].f_a9) = bod_records[shp_records[g].body].f_17;
    else
        HI16(ship_classes[c].f_a9) = 0;
    lstrcpy(ship_classes[c].f_84, bod_records[shp_records[g].body].f_23);
    lstrcpy(ship_classes[c].f_93, shp_records[g].f_38);
    ship_classes[c].f_04 = -bod_records[shp_records[g].body].f_19;
    ship_classes[c].thrust = 5 * shp_records[g].thrust;
    ship_classes[c].drag = bod_records[shp_records[g].body].drag;
    ship_classes[c].gun_shot_armor = shp_records[g].armor / 4;
    ship_classes[c].thrust_shot_armor = shp_records[g].armor / 5;
    ship_classes[c].wing_shot_armor = shp_records[g].armor / 5;
    ship_classes[c].engine_shot_armor = shp_records[g].armor / 4;
    ship_classes[c].gun_armor = shp_records[g].armor / 5;
    ship_classes[c].thrust_armor = shp_records[g].armor / 4;
    ship_classes[c].wing_armor = shp_records[g].armor / 5;
    ship_classes[c].engine_armor = shp_records[g].armor / 4;
    ship_classes[c].f_a6 = shp_records[g].armor;
    ship_classes[c].fuel_max = 40 * shp_records[g].fuel_tank;
    ship_classes[c].f_20 = bod_records[shp_records[g].body].f_1d;
    ship_classes[c].f_22 = 0;
    ship_classes[c].f_24 = 1;
    ship_classes[c].f_26 = 2;
    if (bod_records[shp_records[g].body].flags & 8)
        ship_classes[c].f_48 = 1;
    else
        ship_classes[c].f_48 = 0;
    if (bod_records[shp_records[g].body].flags & 4)
        ship_classes[c].f_28 = 3;
    else if (shp_records[g].flags & 8)
        ship_classes[c].f_28 = 4;
    else if (bod_records[shp_records[g].body].flags & 2)
        ship_classes[c].f_28 = 5;
    else
        ship_classes[c].f_28 = -1;
    if (!(bod_records[shp_records[g].body].flags & 4))
        smarts[n].f_0ac = smarts[n].f_0ad = 0;
    ship_classes[c].f_2c = 7;
    if ((ship_classes[c].hit_sound = shp_records[g].sound) > 0)
        play_sound_at(ship_classes[c].hit_sound, 0, 0, 5);
    ship_classes[c].mass = 10 * bod_records[shp_records[g].body].mass;
    ship_classes[c].mass = ship_classes[c].mass * (shp_records[g].armor / 4 + 100L) / 100;
    ship_classes[c].f_30 = ship_classes[c].mass / 22;
    ship_classes[c].f_36 = bod_records[shp_records[g].body].f_21;
    if (shp_records[g].flags & 0x10)
        ship_classes[c].f_42 = 1;
    else
        ship_classes[c].f_42 = 0;
    if (shp_records[g].flags & 1)
        ship_classes[c].f_44 = 0;
    else
        ship_classes[c].f_44 = 1;
    if (shp_records[g].flags & 0x20)
        ship_classes[c].f_44 |= 0x20;
    if (bod_records[shp_records[g].body].flags & 4)
        ship_classes[c].f_a3 = 6;
    if (bod_records[shp_records[g].body].flags & 1)
        ship_classes[c].f_46 = 0;
    else
        ship_classes[c].f_46 = 1;
    if (bod_records[shp_records[g].body].flags & 0x40)
        ship_classes[c].f_a2 = 1;
    else
        ship_classes[c].f_a2 = 0;
    if (bod_records[shp_records[g].body].flags & 2) {
        ship_classes[c].has_shield = 1;
        play_sound_at(5, 0, 0, 5);
    } else
        ship_classes[c].has_shield = 0;
    if (shp_records[g].flags & 8)
        ship_classes[c].has_cloak = 1;
    else
        ship_classes[c].has_cloak = 0;
    if (shp_records[g].flags & 4)
        ship_classes[c].has_repair = 1;
    else
        ship_classes[c].has_repair = 0;
    ship_classes[c].f_66 = ship_classes[c].f_64 = 0;
    for (i = 0; i < 2; i++)
        ship_classes[c].attitude[i] = shp_records[g].attitude[i];
    ship_classes[c].f_3c = SC(bod_records[shp_records[g].body].f_1a) / 2;
    lstrcpy(ship_classes[c].name, shp_records[g].name);
    ship_classes[c].f_4e = 1;
    object_records[ship_type][n].mass = ship_classes[c].mass;
    object_records[ship_type][n].hit_sound = ship_classes[c].hit_sound;
    object_records[ship_type][n].radar_brush = ship_classes[c].f_2c;
    object_records[ship_type][n].max_damage = 200;
    object_records[ship_type][n].f_48 = ship_classes[c].f_30;
    object_records[ship_type][n].damage = 0;
    object_records[ship_type][n].on_destroy = (FNPTR)self_destruct_ship;
    object_records[ship_type][n].draw_radar = draw_radar_ship;
    object_records[ship_type][n].on_damage = fn_08_45e0;
    object_records[ship_type][n].dissolve_state = 0;
    object_records[ship_type][n].mem_dc = 0;
    object_records[ship_type][n].f_54 = 0;
    smarts[n].flag = 1;
    smarts[n].thrust = ship_classes[c].thrust;
    smarts[n].drag = ship_classes[c].drag;
    smarts[n].f_036 = 0;
    smarts[n].throttle = 1;
    smarts[n].f_084 = GetCurrentTime();
    smarts[n].f_0e3 = ship_classes[c].f_44 & 1;
    smarts[n].f_0e4 = ship_classes[c].f_46;
    smarts[n].f_0e6 = ship_classes[c].f_a2;
    smarts[n].has_cloak = ship_classes[c].has_cloak;
    smarts[n].has_shield = ship_classes[c].has_shield;
    if (wave_number == 1 || n != main_ship)
        smarts[n].f_00a = 1;
    smarts[n].f_05a = 1;
    smarts[n].f_05c = 0;
    smarts[n].f_052 = smarts[n].f_054 = 0;
    smarts[n].f_0ed = 0;
    LO16(smarts[n].f_0a0) = HI16(smarts[n].f_0a0) = 0;
    smarts[n].f_05f = 0;
    if (ship_classes[c].f_a3 != 0)
        smarts[n].f_0e5 = 1;
    else
        smarts[n].f_0e5 = 0;
    if (smarts[n].pilot != -1)
        smarts[n].f_014 = 1200L * ship_classes[c].f_20
            / ((int32_t)ship_classes[c].thrust * ((pilots[smarts[n].pilot].thrust_powerup + 10) * 10) / 100);
    else
        smarts[n].f_014 = 1200L * ship_classes[c].f_20 / ship_classes[c].thrust;
    if (n == main_ship && flow_interactive)
        smarts[n].f_014 = (int16_t)(smarts[n].f_014 * 3) / 4;
}

/* View of the class records (RECAD) at DS:96d2, 0x18 bytes below the
 * usual base DS:96ea; field w_XXX is at RECAD offset XXX. */

/* Set up the objects of a new level or wave [inferred]. */
/* 14:0000 */
void fn_14_0000(int16_t arg)
{
    /* Frame order matters; pad* are unused slots of the original frame. */
    int16_t i, j, m, n = 0, t;
    int16_t s1c = 0;                  /* saved g_95b0, g_9316, g_9646 */
    int16_t w, d26;
    int16_t c28, c2a = 0;
    int16_t c32 = 0;
    int16_t a42[8];                         /* old object still present */
    int16_t a54[8];                         /* object needs a new sprite [inferred] */
    int16_t f58;
    BITMAP bm;
    int16_t a86[8];                         /* old f_0d4 per object */
    int16_t h;
    int16_t a9c[8];                         /* old f_04c (class) per object */
    int16_t s, t2 = 0;
    int16_t k;
    int16_t ab8[8], ac8[8], ad8[8], ae8[8]; /* old sprite DC, bitmap, old bitmap, palette */
    char buf[30];

    if (g_95a8 && g_9320 != 6 && g_9320 != 7) {
        session_helper_groups = session_helper_groups < 1 ? 1 : session_helper_groups;
        g_9338 = g_9338 < 1 ? 1 : g_9338;
        g_9338 = g_9338 > 7 ? 7 : g_9338;
        g_95a8 = 0;
    }
    g_9338 = (int16_t)(7 - g_932c) > g_9338 ? g_9338 : 7 - g_932c;
    for (i = 0; i < 8; i++)
        a54[i] = 1;
    g_95b6 = arg;
    g_4ed8[0] = g_4ed8[2] = g_4ed8[1] = g_4ed8[3] = 0;
    if (g_9338 > 2) {
        if (detail_level < 2 && g_9320 != 6 && g_9320 != 7) {
            g_9338--;
            if (g_9334 > 0)
                g_9334++;
        }
        g_9338 = (int16_t)(detail_level + 3) > g_9338 ? g_9338 : detail_level + 3;
    }
    if (arg >= 0)
        n = g_9338 = last_smart + 1;
    if (g_9320 == 6 || g_9320 == 7) {
        g_932c = 0;
        g_9346 = -1;
    }
    if (arg == -1) {
        if (wave_number > 1) {
            s1c = last_smart;
            for (i = 0; i <= g_931a; i++)
                for (j = 0; j <= g_931a; j++) {
                    t = (int16_t)((pilots[i].relations[j] * 10 - team_relations[(int)pilots[i].team][(int)pilots[i].team]) * 9) / 10;
                    pilots[i].relations[j] = (int16_t)(t + team_relations[(int)pilots[i].team][(int)pilots[i].team]) / 10;
                }
        } else
            s1c = 0;
        if (g_932c != 0 || g_9346 != -1) {
            if (g_9338 > 2)
                g_9338--;
            if (session_helper_groups > g_9338)
                session_helper_groups = g_9338;
        }
        n = g_95b0 = 0;
        c2a = c28 = 0;
        if (wave_number == 1)
            smarts[0].pilot = -1;
        for (i = 0; i <= last_smart; i++) {
            a42[i] = 0;
            a86[i] = smarts[i].pilot;
            a9c[i] = smarts[i].cls;
            k = i + 40;
            ab8[i] = surface_dcs[k];
            ac8[i] = surface_bitmaps[k];
            ad8[i] = surface_old_bitmaps[k];
            ae8[i] = surface_old_palettes[k];
        }
        if (wave_number <= 1) {
            s = fn_14_2300(main_ship = player_pilot = 0, n);
            g_95a4 = GlobalAlloc(GHND, 0x7c);
            if (g_95a4 == 0)
                return;
            pilots = (REC_7C *)GlobalLock(g_95a4);
            if (pilots == NULL) {
                GlobalFree(g_95a4);
                return;
            }
            g_931a = 0;
            if (flow_interactive && g_9320 != 6 && g_9320 != 7)
                g_9338 = 0;
            pilots->ship = s;
            for (j = 0; j < 40; j++)
                pilots->relations[j] = 0;
            for (j = 0; j < 4; j++)
                pilots->system_pct[j] = 100;
            for (j = 0; j < 5; j++) {
                pilots->f_12[j] = 0;
                pilots->f_08[j] = 0;
                pilots->f_17[j] = -1;
            }
            if (shp_records[s].weapon) {
                pilots->weapon_count = 2;
                if (g_11aa == 0 && weapon_types[(int)shp_records[s].weapon].f_3e != -1)
                    pilots->weapon[1] = weapon_types[(int)shp_records[s].weapon].f_3e;
                else
                    pilots->weapon[1] = shp_records[s].weapon;
                pilots->ammo[1] = 20;
            } else
                pilots->weapon_count = 1;
            pilots->f_06 = 0;
            pilots->f_73 = 1;
            pilots->f_72 = pilots->f_73;
            pilots->f_74 = 1;
            pilots->f_75 = 1;
            pilots->fuel_40ths = shp_records[s].fuel_tank;
            pilots->credit_tens = 15;
            pilots->resources = 0;
            pilots->team = ship_classes[0].team = shp_records[s].team;
            for (i = 0; i < 10; i++) {
                g_a14d[i] = 0;
                g_a157[i] = 0;
            }
            fn_09_5be0(main_ship, 0);
            a54[n] = 1;
            g_1318 = smarts[0].cls = smarts[0].pilot = main_ship = 0;
        } else {
            smarts[0].cls = smarts[main_ship].cls;
            main_ship = 0;
            smarts[0].pilot = player_pilot;
            if (g_92e4 == 0)
                a54[n] = 0;
            else
                smarts[0].cls = 0;
            ship_classes[smarts[0].cls].team = pilots[player_pilot].team;
        }
        n++;
        if (g_94b0 == 0)
            if (in_demons_gate == 0 && g_9320 != 6 && g_9320 != 7)
                for (i = 0; i < 8; i++) {
                    if ((int16_t)(g_0994 * 30 + g_0992) > g_932a)
                        break;
                    if (dir_records[cur_dir_record].f_1c0[i] != -1)
                        if (n < 6 && pilots[(int)dir_records[cur_dir_record].f_1c0[i]].f_78 < 5 && shp_offered(dir_records[cur_dir_record].f_1c0[i])) {
                        smarts[n].pilot = dir_records[cur_dir_record].f_1c0[i];
                        if (g_92e4 == 0)
                            a54[n] = 0;
                        if (pilots[smarts[n].pilot].team == pilots[player_pilot].team)
                            c2a++;
                        g_0992 += 40;
                        for (j = 0; j < g_0994; j++)
                            if (g_4f1c[j] == smarts[n].pilot
                                || g_4f1c[j] == -pilots[smarts[n].pilot].team
                                || (g_4f1c[j] == 100 && pilots[smarts[n].pilot].team == 3))
                                g_4f1c[j] = -120;
                        n++;
                        if ((int16_t)(g_0994 * 30 + g_0992 + 40) > g_932a)
                            break;
                        }
                }
    }
    if (((c2a == 0 && session_helper_groups != 0) || g_932c != 0) && arg == -1
        && g_9320 != 6 && g_9320 != 7 && in_demons_gate == 0) {
        g_9338 = n < g_9338 ? g_9338 : n;
        g_9338 = g_9338 > 7 ? 7 : g_9338;
    }
    if (g_9320 != 6 && g_9320 != 7 && in_demons_gate == 0) {
        for (i = c32 = 0; i < g_0994; i++)
            if (g_4f1c[i] != -120)
                c32++;
        if ((int16_t)(c32 + n - 1) > g_9338)
            g_9338 = c32 + n - 1;
    }
    if (n > g_9338 && g_9346 == -1)
        goto done;
    if (arg == -1 || ship_classes[smarts[main_ship].cls].team == arg) {
        if (arg != -1) {
            session_helper_groups = 1;
            c2a = 0;
        }
        for (i = c2a; i < session_helper_groups; i++)
            if (n < 7) {
                s = fn_14_2300(1, n);
                t2 = fn_14_3274(1, n);
                if (s != -1) {
                    fn_14_0dd6(n, s, t2);
                    n++;
                }
            }
    }
    if (g_9320 != 6 && g_9320 != 7 && in_demons_gate == 0)
        if ((int16_t)(c32 + n - 1) > g_9338)
            g_9338 = c32 + n - 1;
    if ((ship_classes[smarts[main_ship].cls].team != arg && arg <= 6) || arg == -1)
        for (i = n; i <= g_9338; i++) {
            s = fn_14_2300(4, n);
            if (arg == -1)
                t2 = fn_14_3274(4, n);
            if (s != -1) {
                fn_14_0dd6(n, s, t2);
                n++;
            }
        }
    if (n >= 8)
        goto done;
    if (in_demons_gate == 0) {
        if (arg == -1 || arg == 20) {
            if ((g_9346 != -1 && smart_of_pilot(g_9346, n) != -1) || arg == 20) {
                g_4ed8[0] = s = fn_14_2300(5, n);
                smarts[n].pilot = -1;
                smarts[n].enemy_attitude = 0;
                n++;
                if (g_9334 > 6 && smart_of_pilot(g_9346, n) == main_ship
                    && g_a14d[0] > 2 && n < 7) {
                    smarts[n].pilot = -1;
                    smarts[n].enemy_attitude = 0;
                    n++;
                }
            }
        }
        if ((g_932c != 0 && arg == -1 && g_4ed8[0] <= 0 && (int16_t)(g_0992 + 25) < g_932a)
            || arg == 22) {
            g_4ed8[3] = g_4ed8[2] = s = fn_14_2300(2, n);
            smarts[n].pilot = -1;
            smarts[n].enemy_attitude = 3;
            g_0992 += 40;
            n++;
        }
        if (arg == 21) {
            g_4ed8[1] = s = fn_14_2300(3, n);
            smarts[n].pilot = -1;
            smarts[n].enemy_attitude = 1;
            g_0992 += 50;
            n++;
        }
    }
    if (arg == 19) {
        s = fn_14_2300(0, n);
        g_95b2 = -3000;
        fn_14_0dd6(n, s, 0);
        n++;
    }
done:
    if (arg == -1 && g_92e4 == 0) {
        for (i = 0; i <= last_smart; i++) {
            if (a86[i] != -1)
                for (j = 0; j < n; j++)
                    if (a86[i] == smarts[j].pilot)
                        a42[i] = 1;
            if (a42[i] == 0) {
                ship_classes[a9c[i]].f_4e = 0;
                fn_10_1eb6(i);
            }
        }
        for (i = 0; i < n; i++) {
            a54[i] = 1;
            for (j = 0; j <= last_smart; j++)
                if (a86[j] == smarts[i].pilot && smarts[i].pilot != -1) {
                    a54[i] = 0;
                    if (j != i) {
                        k = i + 40;
                        surface_dcs[k] = ab8[j];
                        surface_bitmaps[k] = ac8[j];
                        surface_old_bitmaps[k] = ad8[j];
                        surface_old_palettes[k] = ae8[j];
                        if (ab8[j] == (int16_t)surface_dcs[j + 40]) {
                            surface_dcs[j + 40] = 0;
                            surface_bitmaps[j + 40] = 0;
                            surface_old_bitmaps[j + 40] = 0;
                            surface_old_palettes[j + 40] = 0;
                        }
                    }
                    break;
                }
        }
        for (i = n; i < 8; i++)
            fn_10_1eb6(i);
    }
    last_smart = n - 1;
    object_counts[ship_type] = object_live_counts[ship_type] = n;
    GlobalUnlock(object_record_handles[ship_type]);
    object_record_handles[ship_type] = GlobalReAlloc(object_record_handles[ship_type],
        (int32_t)(object_counts[ship_type] < 1 ? 1 : object_counts[ship_type]) * (int32_t)sizeof *object_records[0], GHND);
    object_records[ship_type] = (REC_70 *)GlobalLock(object_record_handles[ship_type]);
    if (arg == -1) {
        for (i = 0; i < n; i++) {
            if (a54[i] != 0) {
                for (j = 0; j < 10; j++) {
                    f58 = 1;
                    for (m = 0; m <= s1c; m++)
                        if (a9c[m] == j && a42[m] != 0)
                            f58 = 0;
                    for (m = 0; m < i; m++)
                        if (smarts[m].cls == j)
                            f58 = 0;
                    if (f58) {
                        smarts[i].cls = j;
                        break;
                    }
                }
            } else if (i != main_ship) {
                for (m = 0; m <= s1c; m++)
                    if (a86[m] == smarts[i].pilot) {
                        smarts[i].cls = a9c[m];
                        break;
                    }
            }
            fn_14_1430(i);
        }
        g_95b0 = 0;
    } else {
        smarts[last_smart].cls = last_smart;
        fn_14_1430(last_smart);
        g_95b0 = last_smart;
    }
    for (i = g_95b0; i <= last_smart; i++) {
        smarts[i].f_050 = i;
        ship_classes[i].f_3a = i;
        if (a54[i] != 0 || wave_number == 1 || arg != -1)
            fn_16_3784(i, 1);
        SelectObject(surface_dcs[i + 40], surface_old_bitmaps[i + 40]);
        GetObject(surface_bitmaps[i + 40], sizeof(BITMAP), &bm);
        SelectObject(surface_dcs[i + 40], surface_bitmaps[i + 40]);
        if (smarts[i].pilot != -1) {
            ship_classes[smarts[i].cls].f_2a = w = pilots[smarts[i].pilot].f_7a;
            h = pilots[smarts[i].pilot].f_7b;
        } else {
            ship_classes[smarts[i].cls].f_2a = w = object_records[ship_type][i].size;
            h = object_records[ship_type][i].frame_gap;
        }
        if (display_size == 0 && (w & 1)) {
            w++;
            h = 4;
        }
        object_records[ship_type][i].size = SC(w);
        object_records[ship_type][i].frame_gap = SC(h);
        d26 = (int16_t)(bm.bmHeight - object_records[ship_type][i].frame_gap)
            / (int16_t)(object_records[ship_type][i].size + object_records[ship_type][i].frame_gap);
        object_records[ship_type][i].world_size = w << 3;
        smarts[i].f_05b = d26 - 1;
        ship_classes[smarts[i].cls].f_02 = ship_classes[smarts[i].cls].f_00 = w / 2;
        if (ship_classes[smarts[i].cls].f_04 < 0)
            ship_classes[smarts[i].cls].f_04 = 4 - ship_classes[smarts[i].cls].f_04 - w / 2;
        lstrcpy(buf, "");
        fn_10_5d3c(i);
        if (g_92e4 && smarts[i].f_0e4 && ship_classes[smarts[i].cls].f_28 == 3) {
            if (smarts[i].f_0ac == 0)
                fn_08_2cd8(i, 0);
            if (smarts[i].f_0ad == 0)
                fn_08_2cd8(i, 1);
        }
        fn_10_1460(smarts[i].cls);
        fn_10_1620(smarts[i].cls);
        fn_10_1502(smarts[i].cls);
    }
    if (arg == -1)
        for (i = 0; i <= 27; i++)
            fn_10_546e(i);
    g_9346 = -1;
    g_0994 = g_95b0 = 0;
}

/* Pick a ship record (index into DS:6e20) for a new object of kind t;
 * the score goes to g_95b4 [inferred]. Quirks kept: u10 is read but never
 * set, bk may be unset, and a failed search returns 1, not -1. */
/* 14:2300 */
int16_t fn_14_2300(int16_t t, int16_t n)
{
    int16_t k, i, v, u10 = 0, r, best, bk, v18, lvl, c2, c0, c1, s24, s26, j;
    char main[20], ship1[20], ship2[20];

    k = rand() % (int16_t)(shp_count - 1);
    best = -1000;
    if (player_pilot > g_931a)
        player_pilot = 0;
    if ((g_9320 == 6 || g_9320 == 7) && g_90f8 && g_8e5e) {
        GetPrivateProfileString(app_name, "Ship1", "", ship1, 20, ini_name);
        if (ship1[0] == 0)
            fn_14_31d0(0, ship1);
        GetPrivateProfileString(app_name, "Ship2", "", ship2, 20, ini_name);
    }
    if (g_9516 == 0) {
        GetPrivateProfileString(app_name, "MainShip", "EAGLE", main, 20, ini_name);
        for (i = 0; i < shp_count; i++)
            if (lstrcmp(shp_records[i].name, main) == 0 && !shp_offered(i)) {
                lstrcpy(main, "TRANSFORMER");
                WritePrivateProfileString(app_name, "MainShip", main, ini_name);
            }
    } else
        fn_14_31d0(0, main);
    for (k = 0; k < shp_count; k++) {
        if (shp_records[k].name[0] == 0)
            r = -1000;
        else if (!shp_offered(k))
            r = -1000;
        else if (n == 0 && (g_9320 == 6 || g_9320 == 7) && g_90f8 && g_8e5e
                 && lstrcmp(shp_records[k].name, ship1) == 0) {
            bk = k;
            best = 20000;
            break;
        } else if (n == 1 && (g_9320 == 6 || g_9320 == 7) && g_90f8 && g_8e5e
                   && lstrcmp(shp_records[k].name, ship2) == 0) {
            bk = k;
            best = 20000;
            break;
        } else if (t == 0 && lstrcmp(shp_records[k].name, main) == 0
                   && (!g_90f8 || !g_8e5e || (g_9320 != 6 && g_9320 != 7))) {
            bk = k;
            best = 20000;
            break;
        } else if (t == 2 && shp_records[k].team == 7 && shp_records[k].attitude[1] > 1) {
            if (g_9332 < 2 || g_964a > 7) {
                if (shp_records[k].attitude[1] == 2)
                    r = 100;
                else
                    r = 20;
            } else if (shp_records[k].attitude[1] == 3)
                r = 50;
            else
                r = 20;
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (t == 3 && shp_records[k].team == 7 && shp_records[k].attitude[1] == 1) {
            r = rand() % 30 + 50;
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (t == 5 && shp_records[k].team == 7 && shp_records[k].attitude[1] == 0) {
            r = rand() % 30 + 50;
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (g_9320 == 6 && n != main_ship && shp_records[k].team != 7 && t == 4) {
            int16_t u66, a68, a6a, u6c, u6e, me, a72, a74;
            int32_t L78;

            r = 0;
            me = pilots[player_pilot].ship;
            u6c = shp_records[me].thrust * 5;
            a6a = (int16_t)((u6c * 2 - bod_records[shp_records[me].body].drag) * 10)
                / ((int16_t)((int32_t)(bod_records[shp_records[me].body].mass * 10)
                         * (shp_records[me].armor / 4 + 100L) / 100L)
                   + shp_records[me].fuel_tank * 2);
            a72 = (int32_t)u6c * 345 / bod_records[shp_records[me].body].drag;
            a72 = a72 < 1 ? 1 : a72;
            u66 = shp_records[k].fuel_tank * 2;
            L78 = (int32_t)(bod_records[shp_records[k].body].mass * 10)
                * (shp_records[k].armor / 4 + 100L) / 100L;
            u6c = shp_records[k].thrust * 5;
            u6e = bod_records[shp_records[k].body].drag;
            a68 = (int16_t)((u6c * 2 - u6e) * 10) / (int16_t)((int16_t)L78 + u66);
            a74 = (int32_t)u6c * 345 / u6e;
            a74 = a74 < 1 ? 1 : a74;
            switch (g_94aa) {
            case 0:
                r = rand() % 100 + a68 * 10 + a74 / 100;
                break;
            case 1:
                a6a = (int16_t)(a6a * 5) / 4;
                a72 = (int16_t)(a72 * 5) / 4;
                /* fall through */
            case 2:
                r = rand() % 150 - (int16_t)abs32((int32_t)(int16_t)(a6a - a68) * 500 / a6a) + 500;
                r += 400 - (int16_t)abs32((int32_t)(int16_t)(a72 - a74) * 400 / a72);
                break;
            case 3:
                if (me == k)
                    r = 900;
                break;
            case 4:
                a6a = (int16_t)(a6a * 3) / 4;
                a72 = (int16_t)(a72 * 3) / 4;
                r = rand() % 150 - (int16_t)abs32((int32_t)(int16_t)(a6a - a68) * 500 / a6a) + 500;
                r += 400 - (int16_t)abs32((int32_t)(int16_t)(a72 - a74) * 400 / a72);
                break;
            case 5:
                r = rand() % 100 + (100 - a68) * 10 - a74 / 100;
                break;
            }
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (g_9320 == 7 && n != main_ship && shp_records[k].team != 7) {
            int16_t u8a, a86, a82, u7e, u7c, me, a74, a72;
            int32_t L8e, L92, L96;

            r = 0;
            me = pilots[player_pilot].ship;
            u7e = shp_records[me].thrust * 5;
            u7c = bod_records[shp_records[me].body].drag;
            /* The clamps are written as `x = X < 1 ? 1 : X` (CL evaluates X
             * once); u7e/u7c serve the own ship here and candidate k below,
             * which lets CL drop these first stores. */
            a82 = (int16_t)((u7e * 2 - u7c) * 10)
                / ((int16_t)((int32_t)(bod_records[shp_records[me].body].mass * 10)
                         * (shp_records[me].armor / 4 + 100L) / 100L)
                   + shp_records[me].fuel_tank * 2) < 1 ? 1
                : (int16_t)((u7e * 2 - u7c) * 10)
                / ((int16_t)((int32_t)(bod_records[shp_records[me].body].mass * 10)
                         * (shp_records[me].armor / 4 + 100L) / 100L)
                   + shp_records[me].fuel_tank * 2);
            a74 = (int32_t)u7e * 345 / u7c;
            a74 = a74 < 1 ? 1 : a74;
            L96 = (int32_t)(bod_records[shp_records[me].body].mass * 10) * (shp_records[me].armor / 4 + 100L)
                / 100L * shp_records[me].armor / 360 < 1 ? 1
                : (int32_t)(bod_records[shp_records[me].body].mass * 10) * (shp_records[me].armor / 4 + 100L)
                / 100L * shp_records[me].armor / 360;
            u8a = shp_records[k].fuel_tank * 2;
            L8e = (int32_t)(bod_records[shp_records[k].body].mass * 10) * (shp_records[k].armor / 4 + 100L) / 100L;
            u7e = shp_records[k].thrust * 5;
            u7c = bod_records[shp_records[k].body].drag;
            a86 = (int16_t)((u7e * 2 - u7c) * 10) / (int16_t)((int16_t)L8e + u8a) < 1 ? 1
                : (int16_t)((u7e * 2 - u7c) * 10) / (int16_t)((int16_t)L8e + u8a);
            a72 = (int32_t)u7e * 345 / u7c;
            a72 = a72 < 1 ? 1 : a72;
            L92 = (int32_t)(bod_records[shp_records[k].body].mass * 10) * (shp_records[k].armor / 4 + 100L) / 100L * shp_records[k].armor / 360;
            L92 = L92 < 1 ? 1 : L92;
            switch (g_94aa) {
            case 0:
                r = rand() % 230 + ((int16_t)L92 + a86) * 10 + a72 / 100;
                break;
            case 1:
                a82 = (int16_t)(a82 * 6) / 4;
                a74 = (int16_t)(a74 * 6) / 4;
                L96 = L96 * 6 / 4;
                /* fall through */
            case 2:
                r = rand() % 150 - (int16_t)abs32((int32_t)(int16_t)(a82 - a86) * 300 / a82) + 300;
                r += 200 - (int16_t)abs32((int32_t)(int16_t)(a74 - a72) * 200 / a74);
                r += 700 - (int16_t)abs32((L96 - L92) * 700 / L96);
                break;
            case 3:
                if (me == k)
                    r = 900;
                break;
            case 4:
                a82 = (int16_t)(a82 * 2) / 3;
                a74 = (int16_t)(a74 * 2) / 3;
                L96 = L96 * 2 / 3;
                r = rand() % 150 - (int16_t)abs32((int32_t)(int16_t)(a82 - a86) * 300 / a82) + 300;
                r += 200 - (int16_t)abs32((int32_t)(int16_t)(a74 - a72) * 200 / a74);
                r += 700 - (int16_t)abs32((L96 - L92) * 700 / L96);
                break;
            case 5:
                r = rand() % 200 + (100 - (int16_t)L92 - a86) * 10 - a72 / 100;
                break;
            }
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (t == 1 && shp_records[k].team == ship_classes[smarts[main_ship].cls].team) {
            r = 0;
            lvl = fn_14_40d8(k);
            v = shp_records[k].attitude[1];
            if (v == g_9332)
                r = 52;
            if ((int16_t)(v - g_9332) == -1 || (int16_t)(v - g_9332) == 1)
                r += 30;
            r += 10;
            if (lvl == g_9334)
                r += 25;
            else if ((int16_t)(g_9334 + 1) < lvl)
                r += (g_9334 - lvl) * 32;
            if (lvl < g_9334)
                r += (lvl - g_9334) * 18;
            r += rand() % 30;
            for (i = 0; i < n; i++)
                if (smarts[i].pilot >= 0 && pilots[smarts[i].pilot].ship == k)
                    r -= 25;
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (t == 4 && shp_records[k].team != ship_classes[smarts[main_ship].cls].team
                   && shp_records[k].team != 7) {
            lvl = fn_14_40d8(k);
            v = shp_records[k].attitude[1];
            v18 = team_relations[ship_classes[smarts[main_ship].cls].team][(int)shp_records[k].team];
            r = 0;
            if (v == g_9332)
                r = 75;
            if ((int16_t)(v - g_9332) == -1 || (int16_t)(v - g_9332) == 1)
                r += 42;
            if (lvl == g_9334)
                r += 25;
            else if ((int16_t)(g_9334 + 1) < lvl)
                r += (g_9334 - lvl) * 16;
            if (lvl < g_9334)
                r += (lvl - g_9334) * 11;
            if (g_9332 < 2 && v18 < -150)
                r += 15;
            if (g_9332 > 2 && shp_records[k].team == 2)
                r += 30;
            if ((shp_records[k].team == 3 || shp_records[k].team == 6 || shp_records[k].team == 1)
                && g_9432 > 300)
                r += g_9432 / 20 < 30 ? 30 : g_9432 / 20;
            if (shp_records[k].team == 3 && smarts[main_ship].resources > (int16_t)((detail_level + 4) * 100))
                r += smarts[main_ship].resources / 20 > 40 ? 40 : smarts[main_ship].resources / 20;
            for (i = s24 = s26 = 0; i <= g_931a; i++)
                if (pilots[i].last_wave + 15 > wave_number
                    && pilots[i].team != pilots[player_pilot].team) {
                    if (shp_records[k].team == pilots[i].team) {
                        s24 += pilots[i].waves_played;
                        if (pilots[i].ship == k)
                            s24 += pilots[i].waves_played * 3;
                    }
                    s26 += pilots[i].waves_played;
                }
            r += 40 - (int16_t)((int32_t)(int16_t)(s26 + 85) * s24 / (int16_t)(s26 + 1));
            for (j = 0; j < g_0994; j++)
                if ((g_4f1c[j] <= 0 && g_4f1c[j] == -shp_records[k].team)
                    || (g_4f1c[j] == -100 && shp_records[k].team == 3)) {
                    r += 2000;
                    g_4f1c[j] = -120;
                }
            if (shp_records[k].team == 3 && g_95b6 != 3)
                r -= 500;
            if (shp_records[k].team == g_95b6) {
                r += 1000;
                if ((int16_t)(g_9334 + 2) < lvl)
                    r += 150;
                if (g_95b6 == 4 && u10 < 2)
                    r += 300;
                if (g_95b6 == 3 && v < 2)
                    r += 300;
                r += rand() % 80;
            }
            r += rand() % 30;
            for (i = c2 = c0 = c1 = 0; i < n; i++)
                if (smarts[i].pilot >= 0) {
                    if (pilots[smarts[i].pilot].ship == k)
                        r -= 45;
                    else if (pilots[smarts[i].pilot].team == shp_records[k].team)
                        r += 24;
                    if (pilots[smarts[i].pilot].team == 2)
                        c2++;
                    if (pilots[smarts[i].pilot].team == 0)
                        c0++;
                    if (pilots[smarts[i].pilot].team == 1)
                        c1++;
                }
            if (c0 == 0 && c2 != 0 && shp_records[k].team == 0)
                r += 25;
            if (c0 != 0 && c2 == 0 && shp_records[k].team == 2)
                r += 25;
            if (c1 == 0 && c2 != 0 && shp_records[k].team == 1)
                r += 25;
            if (c1 != 0 && c2 == 0 && shp_records[k].team == 2)
                r += 25;
            if (r > best) {
                bk = k;
                best = r;
            }
        }
    }
    k = bk;
    g_95b4 = best;
    if (best <= -1000)
        k = 1;
    if ((t == 4 || t == 1) && (int16_t)(g_0992 + 30) > g_932a && g_95b6 == -1 && best < 1000)
        g_95b4 = -1;
    return k;
}

/* Pick a pilot record (index into DS:6e24) for a new object of kind t;
 * returns -1 if none, the score in g_95b2 [inferred]. */
/* 14:3274 */
int16_t fn_14_3274(int16_t t, int16_t n)
{
    int16_t k, m, uc, ue, u10, r = 0, best, bk, v18, lvl, c2, c0, c1, s22, s24, j;
    int32_t L2a, L2e, L32;
    int16_t a36, a38, u3a, u3c, me, a40, a42;
    int32_t L46;                           /* never read; see below */

    k = rand() % (int16_t)(shp_count - 1);
    best = -1000;
    if (g_9320 == 6) {
        g_95b2 = -10000;
        return 0;
    }
    for (k = 0; k <= g_931a; k++) {
        for (m = 0; m < n; m++)
            if (smarts[m].pilot == k)
                r = -888;
        /* r keeps its value into the next pass (the -888 test above) */
        if (k == player_pilot || pilots[k].system_pct[0] <= 0 || r == -888)
            r = -1000;
        else if (!shp_offered(pilots[k].ship))
            r = -1000;
        else if (g_9320 == 6 && n != main_ship && shp_records[pilots[k].ship].team != 7) {
            r = 0;
            me = pilots[player_pilot].ship;
            u3a = shp_records[me].thrust * 5;          /* rating of own ship [inferred] */
            a38 = (int16_t)((u3a * 2 - bod_records[shp_records[me].body].drag) * 10)
                / ((int16_t)((int32_t)(bod_records[shp_records[me].body].mass * 10)
                         * (shp_records[me].armor / 4 + 100L) / 100L)
                   + shp_records[me].fuel_tank * 2);
            a40 = (int32_t)u3a * 345 / bod_records[shp_records[me].body].drag;
            /* Same rating for candidate k. The split into u3c/u10/uc, the
             * dead store to L46 and `u10 += u3c` reproduce the original's
             * evaluation order and registers [layout-only]. */
            u3c = shp_records[pilots[k].ship].fuel_tank * 2;
            u10 = (int16_t)(L46 = (int32_t)(bod_records[shp_records[pilots[k].ship].body].mass * 10)
                                  * (shp_records[pilots[k].ship].armor / 4 + 100L) / 100L);
            u3a = shp_records[pilots[k].ship].thrust * 5;
            uc = bod_records[shp_records[pilots[k].ship].body].drag;
            a36 = (int16_t)((u3a * 2 - uc) * 10) / (u10 += u3c);
            a42 = (int32_t)u3a * 345 / uc;
            switch (g_94aa) {
            case 0:
                r = rand() % 100 + a36 * 10 + a42 / 100;
                break;
            case 1:
                a38 = (int16_t)(a38 * 5) / 4;
                a40 = (int16_t)(a40 * 5) / 4;
                /* fall through */
            case 2:
                r = rand() % 150 - (int16_t)abs32((int32_t)(int16_t)(a38 - a36) * 500 / a38) + 450;
                r += 350 - (int16_t)abs32((int32_t)(int16_t)(a40 - a42) * 400 / a40);
                break;
            case 3:
                if (me == k)
                    r = 800;
                break;
            case 4:
                a38 = (int16_t)(a38 * 3) / 4;
                a40 = (int16_t)(a40 * 3) / 4;
                r = rand() % 150 - (int16_t)abs32((int32_t)(int16_t)(a38 - a36) * 500 / a38) + 450;
                r += 350 - (int16_t)abs32((int32_t)(int16_t)(a40 - a42) * 400 / a40);
                break;
            case 5:
                r = rand() % 100 + (90 - a36) * 10 - a42 / 100;
                break;
            }
            r += 100 - (int16_t)abs32((int32_t)(pilots[player_pilot].system_pct[2] - pilots[k].system_pct[2]) * 200
                                 / pilots[player_pilot].system_pct[2]);
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (g_9320 == 7 && n == 1 && k == g_93b6) {
            bk = k;
            best = 30000;
        } else if (t == 1 && pilots[k].team == pilots[player_pilot].team) {
            r = -10;
            lvl = pilots[k].f_76;
            ue = shp_records[pilots[k].ship].attitude[1];
            if (ue == g_9332)
                r = 42;
            if ((int16_t)(ue - g_9332) == -1 || (int16_t)(ue - g_9332) == 1)
                r += 30;
            if (lvl == g_9334)
                r += 30;
            else if ((int16_t)(g_9334 + 1) < lvl)
                r += (g_9334 - lvl) * 28;
            if (lvl < g_9334)
                r += (lvl - g_9334) * 16;
            L32 = pilots[k].f_06;
            if (pilots[k].last_wave >= (int16_t)(wave_number - 1)) {
                L2a = pilots[k].f_78 + 1;
                L32 = L32 * (L2a * L2a * 32 / -9 + (L2a << 5) / 2 + 32) / 32;
                if (L32 < 0)
                    L32 = 0;
            } else if (pilots[k].f_78 != -1) {
                L2e = (int16_t)(wave_number - pilots[k].last_wave - 1);
                L2a = pilots[k].f_78 + 1 < 4 ? 4 : pilots[k].f_78 + 1;
                if (L2e <= L2a / 2)
                    L32 = 0;
                else if (L2a != 0)
                    L32 = min(L32 * ((L2e << 6) / L2a - 32) / 32, L32 * 5 / 4);
            }
            r += (int16_t)(L32 / 9) + pilots[k].relations[player_pilot] * 2;
            if (pilots[k].team == g_95b6)
                r += 1000;
            r += rand() % 30;
            if (r > best) {
                bk = k;
                best = r;
            }
        } else if (t == 4 && pilots[k].team != pilots[player_pilot].team
                   && pilots[k].team != 7) {
            lvl = pilots[k].f_76;
            v18 = pilots[k].relations[player_pilot] * 10
                + team_relations[ship_classes[smarts[main_ship].cls].team][(int)pilots[k].team];
            r = -10;
            ue = shp_records[pilots[k].ship].attitude[1];
            if (ue == g_9332)
                r = 65;
            if ((int16_t)(ue - g_9332) == -1 || (int16_t)(ue - g_9332) == 1)
                r += 50;
            if (lvl == g_9334)
                r += 25;
            else if ((int16_t)(g_9334 + 1) < lvl)
                r += (g_9334 - lvl) * 16;
            if (lvl < g_9334)
                r += (lvl - g_9334) * 11;
            if (g_9332 < 2 && v18 < -150)
                r += 20;
            if (g_9332 > 2 && pilots[k].team == 2)
                r += 25;
            if (g_9332 > 1 && pilots[k].team == 4)
                r += 10;
            if ((pilots[k].team == 3 || pilots[k].team == 6 || pilots[k].team == 1)
                && g_9432 > 300)
                r += g_9432 / 17 < 50 ? 50 : g_9432 / 17;
            L32 = pilots[k].f_06;
            if (pilots[k].last_wave >= (int16_t)(wave_number - 1)) {
                L2a = pilots[k].f_78 + 1;
                L32 = L32 * (L2a * L2a * 32 / -9 + (L2a << 5) / 2 + 32) / 32;
                if (L32 < 0)
                    L32 = 0;
            } else if (pilots[k].f_78 != 0) {
                L2e = (int16_t)(wave_number - pilots[k].last_wave - 1);
                L2a = pilots[k].f_78 + 1 < 4 ? 4 : pilots[k].f_78 + 1;
                if (L2e <= L2a / 2)
                    L32 = 0;
                else if (L2a != 0)
                    L32 = min(L32 * ((L2e << 6) / L2a - 32) / 32, L32 * 5 / 4);
            }
            r += (int16_t)(L32 / 10 > 60 ? 60 : L32 / 10) + abs_int16(pilots[k].relations[player_pilot]);
            for (j = 0; j < g_0994; j++)
                if ((g_4f1c[j] <= 0 && g_4f1c[j] == -pilots[k].team)
                    || (g_4f1c[j] == -100 && pilots[k].team == 3)
                    || g_4f1c[j] == k) {
                    r += 2000;
                    g_4f1c[j] = -120;
                }
            if (pilots[k].team == 3)
                r -= 500;
            for (m = s22 = s24 = 0; m <= g_931a; m++)
                if (pilots[m].last_wave + 15 > wave_number
                    && pilots[m].team != pilots[player_pilot].team) {
                    if (pilots[m].team == pilots[k].team)
                        s22 += pilots[m].waves_played;
                    s24 += pilots[m].waves_played;
                }
            r += 40 - (int16_t)((int32_t)(int16_t)(s24 + 85) * s22 / (int16_t)(s24 + 1));
            for (m = c2 = c0 = c1 = 0; m < n; m++)
                if (smarts[m].pilot >= 0) {
                    if (pilots[smarts[m].pilot].team == pilots[k].team)
                        r += 24;
                    if (pilots[smarts[m].pilot].team == 2)
                        c2++;
                    if (pilots[smarts[m].pilot].team == 0)
                        c0++;
                    if (pilots[smarts[m].pilot].team == 1)
                        c1++;
                }
            if (c0 == 0 && c2 != 0 && shp_records[pilots[k].ship].team == 0)
                r += 25;
            if (c0 != 0 && c2 == 0 && shp_records[pilots[k].ship].team == 2)
                r += 25;
            if (c1 == 0 && c2 != 0 && shp_records[pilots[k].ship].team == 1)
                r += 25;
            if (c1 != 0 && c2 == 0 && shp_records[pilots[k].ship].team == 2)
                r += 25;
            r += rand() % 40;
            if (r > best) {
                bk = k;
                best = r;
            }
        }
    }
    if (best > -1000)
        k = bk;
    else
        k = -1;
    g_95b2 = best;
    return k;
}
