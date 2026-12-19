/* INSPACE.EXE segment 16 (selector 1078). */
#include "game.h"

HBITMAP ispace_plain_bitmap(LPCSTR name);

HBRUSH ispace_plain_brush(LPCSTR name);

void ispace_box(int16_t dc, int16_t x, int16_t y, int16_t w, int16_t h, int16_t kind);

/* Parses a number from a short digit string [inferred]. */
/* near-match 82%: 16:0000 (game: sub 0x30; mov cx,1000; imul cx for the
 * thousands digit and r kept in si until one store; here CL folds (d-48)*1000
 * into imul+add 0x4480 and stores r early. Never-read locals u1/u2 stop the
 * Horner refactoring of the other terms. Round 6: the game's thousands form
 * comes from a long multiply, `(long)(s[k] - 48) * 1000` assigned to a long
 * `struct { long v; } r` (frame 0xa, only the low word stored), but then CL keeps
 * r in registers instead of the single [bp-6] store; best such variant 66%.) */
int16_t fn_16_0000(LPSTR s)
{
    int16_t r;
    int16_t k;
    int16_t u1, u2;

    k = 0;
    if (s[0] == ' ' || s[0] == 'a') {
        k = 1;
        if (s[1] == ' ' || s[1] == 'a')
            k = 2;
    }
    if (s[k + 1] == '.') {
        r = (u1 = (s[k + 2] - 48) * 10) + (u2 = (s[k] - 48) * 100);
    } else {
        r = (s[k] - 48) * 1000;
r += (u1 = (s[k + 3] - 48) * 10) + (u2 = (s[k + 1] - 48) * 100);
    }
    return r;
}

/* 16:00a2 */
void fn_16_00a2(void)
{
    int16_t i;
    int16_t idx;
    int16_t s22;
    int16_t s24;
    int16_t seg;
    int16_t obj;
    WORD r;
    int16_t a;
    int16_t b;
    int16_t d;
    POINT dd;
    POINT v;

    s22 = object_records[7]->size;
    s24 = object_records[7]->frame_gap;
    g_9e51++;
    if (g_9e51 > 7)
        g_9e51 = 0;
    if (g_9e49 >= 1 && g_9e49 < 6)
        g_111e = 1;
    else
        g_111e = 0;
    if (g_9e49 == 0)
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = 0;
    if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] && object_records[7]->dissolve_state == 0) {
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = min(VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] / 5, 3) + 10;
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] += VIEWP(int16_t_u *, g_9e41.f_00, 0)[0];
        if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] > 15) {
            VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = 0;
            VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = 15;
        } else if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] <= 0) {
            VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = 0;
            if (g_9e49 == 8) {
                g_9e49 = 9;
                object_records[ship_type][ambulance_ship].f_54 = 0;
                object_records[7]->f_54 = 0;
            }
        }
    } else {
        if (g_9e49 == 4)
            VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 50;
        if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] < 99)
            VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] / 10;
        else
            VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = 0;
    }
    if ((g_9e49 != 3 && (g_9e49 != 6 || VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] != 15)) || object_records[7]->dissolve_state != 0) {
        object_records[7]->src_x = (s24 + s22) * VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] + s24;
        draw_object(0x700, 1, g_39f2, 0);
    }
    g_9e4f = object_records[7]->vx / 8;
    if (g_9e4f == 0)
        g_9e4f = 1;
    else if (g_9e4f > 7)
        g_9e4f = 7;
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] += g_9e4f;
    if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] > 130)
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 0;
    else if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] < 0)
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 130;
    if (g_9e49 != 9 && ambulance_ship >= 0
        && (object_records[ship_type][ambulance_ship].f_18 != 0 || object_records[ship_type][ambulance_ship].dissolve_state == 1)) {
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[4] = 9;     /* g_9e49, g_9e4b: one dword store */
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[5] = 1200;
    }
    switch (g_9e49) {
    case 0:
        if (g_9e4b < 120) {
            object_records[7]->vx /= 3;
            object_records[7]->vy /= 3;
            if (abs_int16(object_records[7]->vx) < 10 && abs_int16(object_records[7]->vy) < 10) {
                object_records[7]->vy = 0;
                object_records[7]->vx = object_records[7]->vy;
                object_records[ship_type][ambulance_ship].f_54 = 1;
                object_records[7]->mass = 100;
                VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = 5;
                g_9e4f = 0;
                g_9e49 = 1;
                g_1c42 = -1;
            }
        }
        if (g_9e4b < 250 && VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] == 5)
            g_9e4f = 0;
        break;
    case 1:
        if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] == 5)
            g_9e4f = 0;
        g_111e = 1;
        fn_11_6874(ambulance_ship);
        object_records[ship_type][ambulance_ship].vy = 0;
        object_records[ship_type][ambulance_ship].vx = object_records[ship_type][ambulance_ship].vy;
        if (g_9e51 == 0 || g_9e51 == 4) {
            if (smarts[ambulance_ship].flag) {
                g_1c42 = object_records[ship_type][ambulance_ship].heading;
                object_records[ship_type][ambulance_ship].heading = steer_toward_direction(
                    object_records[ship_type][ambulance_ship].pos.y, object_records[ship_type][ambulance_ship].pos.x,
                    object_records[7]->pos.y, object_records[7]->pos.x, object_records[ship_type][ambulance_ship].heading,
                    2, ambulance_ship, -1, -1, 0);
            }
            if ((object_records[ship_type][ambulance_ship].heading == g_1c42 || !smarts[ambulance_ship].flag)
                && VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] == 0) {
                g_9e4f = 0;
                VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 50;
                VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = 5;
                VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = 1;
                g_9e5b = smarts[ambulance_ship].flag;
                smarts[ambulance_ship].flag = smarts[ambulance_ship].f_147 = 1;
                if (ambulance_ship == main_ship)
                    g_1e80 = g_1e84 = 0;
                play_sound_at(0x23, 7, 0, 1);
                g_6e10 = now_ms + 750;
                g_9e49 = 2;
                object_records[7]->f_54 = 1;
                g_959e = display_size;
            }
        } else
            g_1c42 = object_records[ship_type][ambulance_ship].heading;
        break;
    case 2:
        if (g_6e10 < now_ms) {
            play_sound_at(0x2f, 7, 0, 1);
            g_6e10 = now_ms + 1300;
            g_9e49 = 3;
            g_9596 = 1;
            create_object_mem_dc(ship_type, ambulance_ship);
            create_object_mem_dc(7, 0);
            g_9e53 = g_9e4b;
        }
        break;
    case 3:
    case 4:
        if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] == 0 && g_6e10 < now_ms) {
            if (object_records[7]->dissolve_state == 0) {
                create_object_mem_dc(7, 0);
                start_dissolve(1, 7, 0);
            }
            if (ambulance_ship == main_ship)
                g_1e88 = now_ms + 1000;
            else
                g_1e88 = now_ms + 4000;
        }
        break;
    case 6:
        if (object_records[ship_type][ambulance_ship].mem_dc == 0)
            create_object_mem_dc(ship_type, ambulance_ship);
        if (object_records[7]->mem_dc == 0)
            create_object_mem_dc(7, 0);
        break;
    case 9:
        g_111e = 0;
        if ((object_records[7]->on_screen == 0 && g_9e4b < 200) || g_9e4b < 110)
            fn_16_08a0();
        break;
    }
    if (g_9e49 < 3 && g_9e4b > 140 && g_9e49 != 0) {
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = -1;
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 50;
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = 5;
        g_9e49 = g_111e = 0;
    }
    seg = ship_type;
    obj = ambulance_ship;
    if (g_9e49 == 9) {
        seg = 12;
        obj = 1;
    }
    switch (g_9e49) {
    case 0:
    case 9:
        if (g_9e4d == 0 && g_9e51 < 2) {
            idx = fn_08_2658(7, 0, seg, obj);
            v = VIEW(POINT_u, (*object_records[7]).vx, 0);
            dd.x = (int16_t)(heading_vectors[idx].x * 500 - v.x * 40) / object_records[7]->mass;
            dd.y = (int16_t)(heading_vectors[idx].y * 500 - v.y * 40) / object_records[7]->mass;
            object_records[7]->vx += dd.x;
            object_records[7]->vy += dd.y;
            if (g_9e49 == 0) {
                for (i = 0; i < g_9318; i++) {
                    d = map_distance(&a, &b, object_records[12][i * 2 + 1].pos, object_records[7]->pos);
                    if (d < 150) {
                        object_records[7]->vx -= (int16_t)(heading_vectors[idx].x * 3) / 4;
                        object_records[7]->vy -= (int16_t)(heading_vectors[idx].y * 3) / 4;
                        object_records[7]->vx += (int16_t)(a * 42) / d;
                        object_records[7]->vy += (int16_t)(b * 42) / d;
                        object_records[7]->vx += (int16_t)(b * -25) / d;
                        object_records[7]->vy += (int16_t)(a * 25) / d;
                    }
                }
            }
        }
        g_9e4b = map_distance(&a, &b, object_records[7]->pos, object_records[seg][obj].pos);
        break;
    case 1:
    case 2:
        g_9e4b = map_distance(&a, &b, object_records[7]->pos, object_records[seg][obj].pos);
        break;
    }
    if (VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] == 0)
        move_object(0x700, 1);
    if (g_9e4d)
        g_9e4d--;
    if (object_records[7]->on_screen) {
        g_943a = 7;
        g_943c = 0;
        r = find_collision(0x700);
        if (r != 0xffff) {
            g_9e4d = 10;
            damage_object(7, 0, HIBYTE(r), LOBYTE(r),
                       fn_08_546c(r, &object_records[7]->vx, &object_records[7]->vy, object_records[7]->world_size + 2, 800));
            play_sound_at(8, 7, 0, 1);
        }
    }
}

/* 16:085e is the C runtime's ___ExportedStub (library code); kept for reference, not counted */
int16_t fn_16_085e(int16_t type, int16_t idx, int16_t amount)
{
    (void)type;
    (void)idx;
    (void)amount;
    return 0;
}

/* 16:0872 */
void fn_16_0872(void)
{
    fn_16_3784(ambulance_ship, 0);
    show_ship_message(ambulance_ship, 7, 0, 0x54);
}

/* 16:08a0 */
void fn_16_08a0(void)
{
    create_object_mem_dc(7, 0);
    start_dissolve(1, 7, 0);
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[4] = 10;
    ambulance_ship = -1;
    g_111e = 0;
    g_6da8 = 0;
}

/* 16:64c8 */
int16_t fn_16_64c8(void)
{

    g_9530 = 3;
    if (game_state == 1)
        fn_18_0378(1);
    else
        fn_18_0378(0);
    return 1;
}

/* 16:3e80 */
int16_t fn_16_3e80(int16_t i)
{
    int16_t d;

    d = (int16_t)(ship_classes[smarts[i].cls].fuel_max - smarts[i].fuel) / 7;
    if (g_92e4 == 0)
        smarts[i].fuel = ship_classes[smarts[i].cls].fuel_max;
    return d / 10 * 10;
}

/* Owner-draw item handler [inferred]. */
/* 16:5a8a */
void fn_16_5a8a(DRAWITEMSTRUCT *dis)
{
    RECT rc;

    CopyRect(&rc, &dis->rcItem);
    if (dis->itemID == 0xffff || (dis->itemState & ODS_FOCUS))
        DrawFocusRect(dis->hDC, &rc);
    else
        fn_16_5ada(dis);
}

/* 16:5ada */
void fn_16_5ada(DRAWITEMSTRUCT *dis)
{
    RECT rc;

    fn_16_590c(dis);
    CopyRect(&rc, &dis->rcItem);
    if (dis->itemState & ODS_FOCUS)
        DrawFocusRect(dis->hDC, &rc);
}

/* 16:614c */
void fn_16_614c(int16_t msg, int16_t b, int32_t c)
{
    if (g_9530 == 1) {
        if (msg == 0x9c5)
            msg = WM_LBUTTONDOWN;
        g_6da4->f_22 = msg;
        g_6da4->f_24 = b;
        g_6da4->f_26 = c;
        g_9530 = 5;
        fn_16_64fa();
    }
}

/* 16:68d6 */
void message_box_ids(HWND hwnd, int16_t id, int16_t id2)
{
    char buf[280];

    load_lang_string(id, buf);
    if (id2 != -1)
        append_lang_string(id2, buf);
    MessageBox(hwnd, buf, app_name, MB_ICONEXCLAMATION);
}

/* 16:1f24 */
void fn_16_1f24(void)
{
    if (g_9590) {
        SelectObject(g_95a0, g_9592);
        if (g_9594)
            SelectPalette(g_95a0, g_9594, 0);
        DeleteDC(g_95a0);
        DeleteObject(g_9590);
        g_9590 = 0;
    }
}

/* 16:3730 */
int16_t fn_16_3730(int16_t i, int16_t j)
{
    int16_t t;

    if (smarts[i].ammo[j] == -1)
        return 0;
    t = (20 - smarts[i].ammo[j]) * 10;
    smarts[i].ammo[j] = 20;
    smarts[i].ammo[0] = -1;
    return t / 10 * 10;
}

/* 16:32a0 */
void fn_16_32a0(void)
{
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = -1;
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 50;
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = 5;
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = 15;
    fn_16_0872();
    object_records[7]->f_18 = 0;
    if (object_records[7]->dissolve_state == -1) {
        create_object_mem_dc(7, 0);
        start_dissolve(2, 7, 0);
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = 1;
    }
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[4] = 6;
    g_111e = 0;
}

/* Nonzero when string a ends with string b [inferred]. */
/* 16:5f0e */
int16_t str_ends_with(LPSTR a, LPSTR b)
{
    int16_t k;
    int16_t i;
    int16_t j;

    i = lstrlen(a) - 1;
    j = lstrlen(b) - 1;
    for (k = 0; k < lstrlen(b); k++, i--, j--)
        if (a[i] != b[j])
            return 0;
    return 1;
}

/* 16:71a2 */
int16_t fn_16_71a2(int16_t i, int16_t j)
{
    int16_t k;
    int16_t r;

    r = smarts[i].weapon[j];
    smarts[i].ammo[j] = smarts[i].weapon[j] = 0;
    for (k = j; k < 9; k++) {
        smarts[i].weapon[k] = smarts[i].weapon[k + 1];
        smarts[i].ammo[k] = smarts[i].ammo[k + 1];
    }
    smarts[i].ammo[9] = smarts[i].weapon[9] = 0;
    smarts[i].weapon_count--;
    return r;
}

/* 16:631c */
void fn_16_631c(void)
{
    if (g_95a2) {
        g_9530 = 2;
        if (g_959a)
            fn_16_64fa();
        if (g_9588) {
            FreeLibrary(g_9588);
            g_9588 = 0;
        }
        if (g_6da4) {
            GlobalUnlock(g_95a2);
            g_6da4 = 0;
        }
        GlobalFree(g_95a2);
        g_95a2 = 0;
    }
    g_952c = 0;
}

/* 16:3306 */
void fn_16_3306(void)
{
    object_records[ship_type][ambulance_ship].f_18 = 0;
    object_records[7]->f_18 = 0;
    g_6da8 = 0;
    free_object_mem_dc(ship_type, ambulance_ship);
    create_object_mem_dc(ship_type, ambulance_ship);
    fn_11_2f8c();
    if (object_records[7]->dissolve_state == -1) {
        create_object_mem_dc(7, 0);
        start_dissolve(2, 7, 0);
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = 1;
        object_records[7]->mass = 800;
    }
    VIEWP(int16_t_u *, g_9e41.f_00, 0)[4] = 6;
}

/* 16:3f88 */
int16_t fn_16_3f88(int16_t i)
{
    int16_t a;
    int16_t b;
    int16_t c;
    (void)i;

    for (a = 24; a <= 25; a++) {
        for (b = 1; b < smarts[main_ship].weapon_count; b++) {
            if (smarts[main_ship].weapon[b] == a) {
                smarts[main_ship].ammo[b] = smarts[main_ship].weapon[b] = 0;
                for (c = b; c < 9; c++) {
                    smarts[main_ship].weapon[c] = smarts[main_ship].weapon[c + 1];
                    smarts[main_ship].ammo[c] = smarts[main_ship].ammo[c + 1];
                }
                smarts[main_ship].ammo[9] = smarts[main_ship].weapon[9] = 0;
                break;
            }
        }
    }
    smarts[main_ship].weapon_count -= 2;
    give_weapon(main_ship, 0x1a);
    return 250;
}

/* 16:3ece */
int16_t fn_16_3ece(int16_t i)
{
    if (smarts[i].f_00a == 2)
        return 0;
    smarts[i].f_024 = smarts[i].f_00a = 2;
    if (smarts[i].f_0ac != 0 || ship_classes[smarts[i].cls].f_28 != 3)
        smarts[i].f_0e0 = 1;
    else
        smarts[i].f_0e0 = 0;
    if (smarts[i].f_0ad != 0 || ship_classes[smarts[i].cls].f_28 != 3)
        smarts[i].f_0e1 = 1;
    else
        smarts[i].f_0e1 = 0;
    if (smarts[i].f_0ac == 0 && smarts[i].f_0ad == 0
        && ship_classes[smarts[i].cls].f_28 == 3) {
        smarts[i].f_024 = 1;
        smarts[i].f_0e0 = 1;
    }
    return 250;
}

/* 16:5762 */
void fn_16_5762(HWND hwnd, int16_t n, int16_t kind, LPSTR suffix)
{
    char text[80];
    char num[20];

    if (n > 0) {
        lstrcpy(text, "");
        if (kind != -1) {
            if (kind != 0)
                lstrcat(text, " ");
            if (kind == 2)
                lstrcat(text, " ");
        }
        if (n > 999)
            lstrcat(text, "a");
        fixed_to_str(n, 100, 1, num);
        lstrcat(text, num);
        lstrcat(text, " - ");
        lstrcat(text, suffix);
        SendMessage(hwnd, WM_USER + 1, 0, (LPARAM)(LPSTR)text);
    }
}

/* 1 when no other live object lies near the player [inferred]. */
/* 16:33a2 */
int16_t fn_16_33a2(void)
{
    POINT pt;
    RECT rc;
    int16_t g;
    int16_t j;
    int16_t r;

    pt = object_records[7]->pos;
    r = 1;
    SetRect(&rc, pt.x - 560, pt.y - 640, pt.x + 1600, pt.y + 640);
    for (g = 0; g <= ship_type; g++) {
        if (g == 7)
            continue;
        for (j = 0; j < object_live_counts[g]; j++) {
            if (g == ship_type && j == ambulance_ship)
                continue;
            if (object_records[g][j].f_18 == 0 && PtInRect(&rc, object_records[g][j].pos)) {
                return r = 0;
            }
        }
    }
    return r;
}

/* 16:4030 */
int16_t fn_16_4030(int16_t i, int16_t j)
{
    VIEWP(signed char *, pilots[smarts[i].pilot].gun_powerup, 0)[j]++;
    if (smarts[i].pilot != -1)
        smarts[i].f_014 = (int16_t)(1200L * ship_classes[smarts[i].cls].f_20
            / ((int32_t)((VIEWP(signed char *, pilots[smarts[i].pilot].gun_powerup, 0)[1] + 10) * 10) * smarts[i].thrust / 100));
    if (j > 1)
        return (VIEWP(signed char *, pilots[smarts[i].pilot].gun_powerup, 0)[j] + 1) * 100;
    return (VIEWP(signed char *, pilots[smarts[i].pilot].gun_powerup, 0)[j] + 3) * 100;
}

/* 16:5820 */
void fn_16_5820(HWND hDlg)
{
    char num[50];
    char text[50];
    int16_t v;

    text[0] = 0;
    long_fixed_to_str(g_9e57, 100, 2, num);
    lstrcat(text, num);
    lstrcat(text, " ");
    append_lang_string(0x30e3, text);
    if (hDlg == g_9532)
        SetWindowText(GetDlgItem(hDlg, 0x71), text);
    else
        SetWindowText(GetDlgItem(hDlg, 0x6e), text);
    text[0] = 0;
    if (hDlg == g_9532)
        v = g_9e55;
    else
        v = g_9e5d;
    fixed_to_str(v, 100, 2, num);
    lstrcat(text, num);
    lstrcat(text, " ");
    append_lang_string(0x30e3, text);
    SetWindowText(GetDlgItem(hDlg, 0x6d), text);
}

/* 16:43f2 */
void fn_16_43f2(HWND hDlg)
{
    int16_t i;
    int16_t v;
    int16_t n;
    int16_t items[100];
    int16_t enable;
    char text[60];

    n = (int16_t)SendMessage(GetDlgItem(hDlg, 0x65), LB_GETSELCOUNT, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), LB_GETSELITEMS, n, (LPARAM)(int16_t *)items);
    enable = 0;
    for (i = 0; i < n; i++) {
        SendMessage(GetDlgItem(hDlg, 0x65), LB_GETTEXT, items[i], (LPARAM)(LPSTR)text);
        v = fn_16_0000(text);
        if (v <= g_9e57 || text[0] == ' ')
            enable = 1;
    }
    EnableWindow(GetDlgItem(hDlg, 0x69), enable);
    n = (int16_t)SendMessage(GetDlgItem(hDlg, 0x66), LB_GETSELCOUNT, 0, 0L);
    if (n)
        EnableWindow(GetDlgItem(hDlg, 0x6a), 1);
    else
        EnableWindow(GetDlgItem(hDlg, 0x6a), 0);
}

/* Mouse click handler [inferred]. */
/* 16:638a */
void fn_16_638a(int16_t w, LPARAM lParam, int16_t flag)
{
    POINT pt;
    int16_t hit;
    RECT rc;

    if (!flow_interactive)
        return;
    pt.x = LOWORD(lParam);
    pt.y = HIWORD(lParam);
    if (!g_952c)
        return;
    if (flag) {
        if (g_9530 == 1)
            hit = 0;
        else
            hit = 1;
    } else {
        if (g_9530 != 1)
            CopyRect(&rc, &demon_host_rect);
        else
            SetRect(&rc, 0, 0, demon_host_rect.right, client_height);
        if (PtInRect(&rc, pt))
            hit = 1;
        else
            hit = 0;
    }
    if (!registration_state && hit) {
        message_box_ids(g_9532, 0x912, -1);
    } else if (hit) {
        switch (g_9530) {
        case 3:
        case 4:
            if (g_9004)
                g_9004 *= 2;
            else
                g_9004 = 250;
            g_9004 = g_9004 < 250 ? 250 : g_9004;
            g_958c = g_914a;
            g_914a = -1;
            g_9530 = 1;
            if (g_9660)
                fn_18_0be2();
            break;
        case 1:
            PostMessage(main_window, 0x9c5, w, lParam);
            break;
        }
    } else if (!hit) {
        switch (g_9530) {
        case 1:
            g_9530 = 4;
            g_914a = g_958c;
            fn_18_0c5c();
            break;
        }
    }
    g_958a = 1;
}

/* Dialog procedure [inferred]. */
/* 16:42a2 */
BOOL ship_sell_dlg_proc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    DRAWITEMSTRUCT *dis;
    TEXTMETRIC tm;
    HDC hdc;
    HFONT old;
    MEASUREITEMSTRUCT *mis;

    switch (msg) {
    case WM_INITDIALOG:
        fn_16_541c(hDlg);
        break;
    case WM_DRAWITEM:
        dis = (DRAWITEMSTRUCT *)lParam;
        if (dis->itemID == 0xffff)
            fn_16_5a8a(dis);
        else
            switch (dis->itemAction) {
            case ODA_DRAWENTIRE:
                fn_16_5ada(dis);
                break;
            case ODA_SELECT:
                fn_16_590c(dis);
                break;
            case ODA_FOCUS:
                fn_16_5a8a(dis);
                break;
            }
        return TRUE;
    case WM_MEASUREITEM:
        hdc = GetDC(main_window);
        old = SelectObject(hdc, arial_font);
        GetTextMetrics(hdc, &tm);
        SelectObject(hdc, old);
        ReleaseDC(main_window, hdc);
        mis = (MEASUREITEMSTRUCT *)lParam;
        mis->itemHeight = tm.tmHeight + tm.tmExternalLeading;
        break;
    case WM_COMMAND:
        switch (wParam) {
        case 0x69:
            fn_16_44fa(hDlg);
            break;
        case 0x6a:
            fn_16_4900(hDlg);
            break;
        case 0x65:
            fn_16_43f2(hDlg);
            if (HIWORD(lParam) == LBN_DBLCLK)
                PostMessage(hDlg, WM_COMMAND, 0x69, 0L);
            break;
        case 0x66:
            fn_16_43f2(hDlg);
            if (HIWORD(lParam) == LBN_DBLCLK)
                PostMessage(hDlg, WM_COMMAND, 0x6a, 0L);
            break;
        case 1:
            fn_16_5db0(hDlg);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* 16:619e */
int16_t fn_16_619e(void)
{
    POINT sz;

    if (g_93a6)
        return 0;
    if (!(g_95a2 = GlobalAlloc(GHND, 0x2eL)))
        return 0;
    g_6da4 = (REC_6DA4 *)GlobalLock(g_95a2);
    if (g_6da4 == NULL) {
        GlobalFree(g_95a2);
        return 0;
    }
    if (game_state == 6) {
        g_6da4->f_02 = g_6e14;
    } else {
        if (g_9534[1]) {
            DeleteObject(g_9534[1]);
            g_9534[1] = 0;
        }
        if (g_965e == 1) {
            sz.x = LO16(view_size);
            sz.y = client_height;
        } else {
            sz.x = 0xa0;
            sz.y = 0x82;
        }
        SetRect((RECT *)&demon_host_rect, LO16(view_size) / 2 - sz.x / 2, client_height / 2 - sz.y / 2,
                LO16(view_size) / 2 + sz.x / 2, client_height / 2 + sz.y / 2);
        g_6da4->f_02 = sz;
        PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
        g_9534[1] = CreateRectRgn(demon_host_rect.left, demon_host_rect.top, demon_host_rect.right, demon_host_rect.bottom);
    }
    g_6da4->f_06 = 0;
    g_6da4->f_00 = main_window;
    g_6da4->f_1e = game_palette;
    g_6da4->f_20 = ispace_dll;
    g_6da4->f_2a = 0x24;
    g_6da4->f_00 = 0;
    lstrcpy(g_6da4->f_08, "...");
    g_959a = 0;
    fn_16_64c8();
    g_958a = 1;
    return 1;
}

/* 16:44fa */
void fn_16_44fa(HWND hDlg)
{
    int16_t i;
    int16_t j;
    int16_t k;
    int16_t v;
    int16_t n;
    WORD sel[100];
    char buf[50];
    char buf2[80];
    int16_t ok;
    int16_t flag;
    int16_t match;
    char buf3[20];
    char c;
    char msg[180];

    n = SendMessage(GetDlgItem(hDlg, 0x65), 0x411, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), 0x412, n, (LPARAM)(LPSTR)sel);
    if (flow_interactive == 0)
        n = 0;
    SendMessage(GetDlgItem(hDlg, 0x66), WM_SETREDRAW, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), WM_SETREDRAW, 0, 0L);
    for (i = 0; i < n; i++) {
        SendMessage(GetDlgItem(hDlg, 0x65), 0x40a, sel[i], (LPARAM)(LPSTR)buf);
        v = fn_16_0000(buf);
        if (g_9e5b && str_ends_with(buf, "BODY")) {
            run_ispace_dialog(-100);
            SetActiveWindow(g_9532);
        }
        flag = 0;
        j = ok = 1;
        for (; j < 27; j++) {
            load_lang_string(j + 0xba, buf2);
            if (str_ends_with(buf, buf2)) {
                for (k = 2; k < 8; k++) {
                    if (buf[k - 1] == '-') {
                        LoadString(lang_module, 0x4a2, buf3, 40);
                        for (c = 0; c < lstrlen(buf3); c++) {
                            if (buf[c + k + 1] != buf3[(int)c]) {
                                flag = 1;
                                if (hDlg == g_9532)
                                    g_958e++;
                                else
                                    g_958e--;
                                break;
                            }
                        }
                        break;
                    }
                }
                break;
            }
        }
        load_lang_string(0x7b1, buf2);
        j = match = 0;
        for (; j < 12; j++) {
            if (buf[j] == buf2[0]) {
                match = 1;
                break;
            } else if (buf[j] == 0)
                break;
        }
        if (match)
            for (; j < 4; j++)
                if (buf[i + j] != buf2[i])
                    match = 0;
        if (hDlg == g_9532 && g_958e > 10 && flag) {
            if (flow_interactive) {
                load_lang_string(0x7e7, msg);
                append_lang_string(0x7e8, msg);
                MessageBox(g_9532, msg, app_name, MB_ICONEXCLAMATION);
            }
            g_958e--;
            ok = 0;
        }
        if (hDlg == g_9532 && registration_state == 0 && (flag || match) && flow_interactive) {
            message_box_ids(g_9532, 0x910, 0x911);
            ok = 0;
        }
        if (hDlg == (uint16_t)g_959c)
            ok = 1;
        if (ok && (v <= g_9e57 || buf[0] == ' ')) {
            if (hDlg == g_9532) {
                g_9e57 -= v;
                g_9e55 += v;
            } else {
                g_9e57 += v;
                g_9e5d += v;
            }
            SendMessage(GetDlgItem(hDlg, 0x66), 0x401, 0, (LPARAM)(LPSTR)buf);
        } else
            SendMessage(GetDlgItem(hDlg, 0x65), 0x406, 0, (LPARAM)sel[i]);
    }
    n = SendMessage(GetDlgItem(hDlg, 0x65), 0x411, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), 0x412, n, (LPARAM)(LPSTR)sel);
    for (i = 0; i < n; i++)
        SendMessage(GetDlgItem(hDlg, 0x65), 0x403, sel[n - i - 1], 0L);
    SendMessage(GetDlgItem(hDlg, 0x66), WM_SETREDRAW, 1, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), WM_SETREDRAW, 1, 0L);
    fn_16_5820(hDlg);
    fn_16_43f2(hDlg);
    if (flow_interactive == 0)
        PostMessage(hDlg, WM_COMMAND, 1, 0L);
}

/* 16:4900 */
void fn_16_4900(HWND hDlg)
{
    int16_t i;
    int16_t v;
    int16_t n;
    WORD sel[100];
    int16_t j;
    int16_t k;
    char buf[50];
    char buf2[50];
    char buf3[20];
    char c;

    n = SendMessage(GetDlgItem(hDlg, 0x66), 0x411, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x66), 0x412, n, (LPARAM)(LPSTR)sel);
    SendMessage(GetDlgItem(hDlg, 0x66), WM_SETREDRAW, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), WM_SETREDRAW, 0, 0L);
    for (i = 0; i < n; i++) {
        SendMessage(GetDlgItem(hDlg, 0x66), 0x40a, sel[i], (LPARAM)(LPSTR)buf);
        if (buf[0] == ' ' && buf[1] == ' ') {
            SendMessage(GetDlgItem(hDlg, 0x66), 0x406, 0, (LPARAM)sel[i]);
        } else {
            SendMessage(GetDlgItem(hDlg, 0x65), 0x401, 0, (LPARAM)(LPSTR)buf);
            if (str_ends_with(buf, "BODY"))
                WritePrivateProfileString(app_name, "MainShip",
                    ship_classes[smarts[ambulance_ship].cls].name, ini_name);
            v = fn_16_0000(buf);
            if (hDlg == g_9532) {
                g_9e57 += v;
                g_9e55 -= v;
            } else {
                g_9e57 -= v;
                g_9e5d -= v;
            }
            for (j = 1; j < 27; j++) {
                load_lang_string(j + 0xba, buf2);
                if (str_ends_with(buf, buf2)) {
                    for (k = 2; k < 8; k++) {
                        if (buf[k - 1] == '-') {
                            LoadString(lang_module, 0x4a2, buf3, 40);
                            for (c = 0; c < lstrlen(buf3); c++) {
                                if (buf[c + k + 1] != buf3[(int)c]) {
                                    if (hDlg == g_9532)
                                        g_958e--;
                                    else
                                        g_958e++;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    n = SendMessage(GetDlgItem(hDlg, 0x66), 0x411, 0, 0L);
    SendMessage(GetDlgItem(hDlg, 0x66), 0x412, n, (LPARAM)(LPSTR)sel);
    for (i = 0; i < n; i++)
        SendMessage(GetDlgItem(hDlg, 0x66), 0x403, sel[n - i - 1], 0L);
    SendMessage(GetDlgItem(hDlg, 0x66), WM_SETREDRAW, 1, 0L);
    SendMessage(GetDlgItem(hDlg, 0x65), WM_SETREDRAW, 1, 0L);
    fn_16_5820(hDlg);
    fn_16_43f2(hDlg);
}

/* 16:5db0 */
void fn_16_5db0(HWND hDlg)
{
    int16_t i;
    int16_t j;
    int16_t n;
    char a[50];
    char b[50];
    char c[50];
    int16_t m;

    n = (int16_t)SendMessage(GetDlgItem(hDlg, 0x66), LB_GETCOUNT, 0, 0L);
    for (i = 0; i < n; i++) {
        SendMessage(GetDlgItem(hDlg, 0x66), LB_GETTEXT, i, (LPARAM)(LPSTR)a);
        for (j = 1; j < 27; j++) {
            load_lang_string(j + 0xba, b);
            if (str_ends_with(a, b)) {
                g_9564[j] = 1;
                m = (int16_t)SendMessage(GetDlgItem(g_9532, 0x65), LB_GETCOUNT, 0, 0L);
                for (j = 0; j < m; j++) {
                    SendMessage(GetDlgItem(g_9532, 0x65), LB_GETTEXT, j, (LPARAM)(LPSTR)c);
                    if (str_ends_with(c, b))
                        SendMessage(GetDlgItem(g_9532, 0x65), LB_DELETESTRING, j, 0L);
                }
                break;
            }
        }
    }
    InvalidateRect(GetDlgItem(g_9532, 0x65), NULL, TRUE);
    UpdateWindow(GetDlgItem(g_9532, 0x65));
    g_959c = 0;
    EndDialog(hDlg, 1);
}

/* Paints the message panel for state g_9530 [inferred]. */
/* 16:64fa */
void fn_16_64fa(void)
{
    char buf[110];
    DWORD org = 0;
    int16_t done;

    if (main_dc == 0 && g_9530 == 2) {
        fn_18_0000();
        return;
    }
    if (game_state == 6) {
        SelectClipRgn(main_dc, g_9534[1]);
        org = SetWindowOrg(main_dc, -demon_host_rect.left, -demon_host_rect.top);
    }
    done = 0;
    switch (g_9530) {
    case 3:
        PatBlt(main_dc, 0, 0, g_6da4->f_02.x, g_6da4->f_02.y, BLACKNESS);
        if (registration_state == 0)
            load_lang_string(0x91a, buf);
        else
            load_lang_string(0x7eb, buf);
        draw_letters(2, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2 - 18, buf);
        if (registration_state == 0)
            load_lang_string(0x91b, buf);
        else
            lstrcpy(buf, g_6da4->f_08);
        lstrcat(buf, "...");
        draw_letters(2, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2, buf);
        break;
    case 4:
        if (music_pause_state != -2)
            play_music(-2, 1);
        PatBlt(main_dc, 0, 0, g_6da4->f_02.x, g_6da4->f_02.y, BLACKNESS);
        lstrcpy(buf, g_6da4->f_08);
        draw_letters(2, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2 - 18, buf);
        load_lang_string(0x7ec, buf);
        draw_letters(2, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2, buf);
        g_6da4->f_1c = 1;
        break;
    case 1:
    case 2:
    case 5:
    case 6:
        if (g_6da4 == NULL)
            break;
        if (g_959a == 0) {
            g_959a = 1;
            PatBlt(main_dc, 0, 0, g_6da4->f_02.x, g_6da4->f_02.y, BLACKNESS);
            if (game_state == 1) {
                load_lang_string(0x7ed, buf);
                lstrcat(buf, "...");
                draw_letters(0, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2, buf);
            } else {
                lstrcpy(buf, g_6da4->f_08);
                draw_letters(2, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2 - 18, buf);
                load_lang_string(0x7ee, buf);
                lstrcat(buf, "...");
                draw_letters(2, 6, 0xff00L, g_6da4->f_02.x / 2, g_6da4->f_02.y / 2, buf);
            }
        }
        if (g_9530 == 6) {
            g_9530 = 2;
            if (game_state != 1)
                done = 1;
        }
        if (g_9530 != 5) {
            if (joystick_on) {
                if (g_2388 < now_ms) {
                    g_2388 = now_ms + 50;
                    fn_11_72b2();
                }
                fn_11_7504();
            }
            fn_18_0000();
        }
        if (g_9530 == 5)
            g_9530 = 1;
        if (done) {
            g_959a = 0;
            g_9530 = 3;
            g_914a = g_958c;
        }
        break;
    }
    if (done)
        g_958a = 1;
    else
        g_958a = 0;
    if (game_state == 6) {
        SetWindowOrg(main_dc, LOWORD(org), HIWORD(org));
        SelectClipRgn(main_dc, g_9534[2]);
    }
}

/* Owner-draw list item [inferred]. */
/* 16:590c */
void fn_16_590c(DRAWITEMSTRUCT *dis)
{
    RECT rc;
    HBRUSH hbr;
    char text[80];
    HFONT old;
    int16_t v;

    CopyRect(&rc, &dis->rcItem);
    if (dis->itemState & ODS_SELECTED) {
        hbr = CreateSolidBrush(GetSysColor(COLOR_HIGHLIGHT));
        SetTextColor(dis->hDC, GetSysColor(COLOR_HIGHLIGHTTEXT));
    } else {
        hbr = CreateSolidBrush(GetSysColor(COLOR_WINDOW));
        SetTextColor(dis->hDC, GetSysColor(COLOR_WINDOWTEXT));
    }
    SetBkMode(dis->hDC, TRANSPARENT);
    SendMessage(dis->hwndItem, LB_GETTEXT, dis->itemID, (LPARAM)(LPSTR)text);
    FillRect(dis->hDC, &rc, hbr);
    old = SelectObject(dis->hDC, arial_font);
    if (dis->CtlID == 0x65) {
        v = fn_16_0000(text);
        if (v > g_9e57 && text[0] != ' ')
            SetTextColor(dis->hDC, GetSysColor(COLOR_GRAYTEXT));
    }
    if (text[1] == ' ' || text[0] == 'a' || text[1] == 'a') {
        for (v = 0; v < lstrlen(text); v++)
            text[v] = text[v + 1];
        if (text[0] == 'a')
            text[0] = ' ';
    }
    TextOut(dis->hDC, rc.left + 2, rc.top, text, lstrlen(text));
    SelectObject(dis->hDC, old);
    DeleteObject(hbr);
}

/* Installs part j of object idx; returns the repair cost [inferred]. */
/* 16:3468 */
int16_t fn_16_3468(int16_t idx, int16_t j)
{
    int16_t r;
    int16_t n;
    int16_t b2;
    int16_t b1;
    char name[20];

    if (g_9563 == 0 && VIEWP(int16_t_u *, ship_classes[smarts[idx].cls].f_22, 0)[j] == -1
        && (j != 3 || g_3a38[idx] != 0))
        return 0;
    if (j == 0 && smarts[idx].system_pct[0] < 40)
        g_5078 = g_5078 * (int16_t)(smarts[idx].system_pct[0] + 200) / 300;
    r = 100 - smarts[idx].system_pct[j];
    if (g_92e4 == 0)
        smarts[idx].system_pct[j] = 100;
    smarts[idx].flag = 1;
    switch (j) {
    case 1:
        smarts[idx].f_08c = 2;
        break;
    case 3:
        if (g_9563) {
            load_master_shp();
            if (idx == main_ship)
                GetPrivateProfileString(app_name, "MainShip", "EAGLE", name, 20, ini_name);
            else
                lstrcpy(name, ship_classes[smarts[idx].cls].name);
            for (n = 0; n < shp_count; n++)
                if (lstrcmp(shp_records[n].name, name) == 0)
                    break;
            fn_16_5f78(idx, n);
            free_master_files();
        } else {
            smarts[idx].f_020 = object_records[ship_type][idx].size - 2;
            smarts[idx].f_022 = 1;
            object_records[ship_type][idx].mass = ship_classes[smarts[idx].cls].mass;
            b1 = smarts[idx].f_0ac;
            b2 = smarts[idx].f_0ad;
            smarts[idx].f_0ac = 0;
            fn_14_11a8(idx);
            object_records[ship_type][idx].sprite_dc = g_3a38[idx];
            if (g_92e4) {
                smarts[idx].f_0ac = b1;
                smarts[idx].f_0ad = b2;
            }
            if (smarts[idx].pilot >= 0) {
                pilots[smarts[idx].pilot].f_72 = smarts[idx].f_0ac;
                pilots[smarts[idx].pilot].f_73 = smarts[idx].f_0ad;
            }
        }
        break;
    }
    smarts[idx].f_024 = smarts[idx].f_00a;
    if (smarts[idx].f_0ac)
        smarts[idx].f_0e0 = 1;
    else if (ship_classes[smarts[idx].cls].f_28 == 3)
        smarts[idx].f_0e0 = 0;
    if (smarts[idx].f_0ad)
        smarts[idx].f_0e1 = 1;
    else if (ship_classes[smarts[idx].cls].f_28 == 3)
        smarts[idx].f_0e1 = 0;
    if (smarts[idx].f_00a == 1 || (!smarts[idx].f_0ac && !smarts[idx].f_0ad
        && ship_classes[smarts[idx].cls].f_28 == 3)) {
        smarts[idx].f_0e0 = 1;
        smarts[idx].f_024 = 1;
    }
    compute_strength(idx);
    return r / 10 * 10;
}

/* Picks what the computer buys for object idx [inferred]. */
/* 16:3b18 */
void fn_16_3b18(int16_t idx, int16_t flag)
{
    int16_t i;
    int16_t j;
    int16_t r;
    int16_t k;
    int16_t found;
    int32_t money;
    int16_t cost;

    if (flag != 2) {
        g_953e = g_9540 = g_953f = g_9541 = g_9563 = 0;
        for (j = 1; j < 27; j++)
            g_9564[j] = g_9542[j] = 0;
        for (j = 0; j <= 5; j++)
            g_955d[j] = 0;
    }
    if (g_92e4 && idx == main_ship)
        return;
    if (g_9e5b == 0 && flag == 0) {
        g_9563 = 1;
        return;
    }
    if (idx == main_ship && flow_interactive)
        return;
    money = smarts[idx].credit;
    if (smarts[idx].system_pct[0] < 60 || smarts[idx].system_pct[2] < 40) {
        g_953e = 1;
        for (i = 0; i < 3; i++) {
            g_9e55 += 100 - smarts[idx].system_pct[i];
            money -= (int16_t)(100 - smarts[idx].system_pct[i]);
        }
    }
    if ((ship_classes[smarts[idx].cls].fuel_max / 5 > smarts[idx].fuel && object_live_counts[4] < 7)
        || ship_classes[smarts[idx].cls].fuel_max / 12 > smarts[idx].fuel) {
        g_9540 = 1;
        g_9e55 += (int16_t)(ship_classes[smarts[idx].cls].fuel_max - smarts[idx].fuel) / 70 * 10;
        money -= (int16_t)(ship_classes[smarts[idx].cls].fuel_max - smarts[idx].fuel) / 70 * 10;
    }
    if (money > 100) {
        if (wave_number > 2 && smarts[idx].f_00a < 2) {
            g_9541 = 1;
            g_9e55 += 250;
            money -= 250;
        }
        r = rand() % 3;
        if (r == 0 && money >= 700) {
            for (i = 0; i < 10; i++) {
                k = rand() % 20 + 1;
                found = 0;
                if (g_11aa || weapon_types[k].f_3e == -1) {
                    for (j = 1; j < smarts[idx].weapon_count; j++) {
                        if (smarts[idx].weapon[j] == k) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found && weapon_types[k].price <= money) {
                        g_9542[k] = 1;
                        money -= weapon_types[k].price;
                        g_9e55 += weapon_types[k].price;
                    } else if (found && smarts[idx].ammo[i] != -1 && smarts[idx].ammo[i] < 20
                        && (20 - smarts[idx].ammo[i]) * 10 <= money) {
                        g_9542[k] = 1;
                        money -= (20 - smarts[idx].ammo[i]) * 10;
                        g_9e55 += (20 - smarts[idx].ammo[i]) * 10;
                    }
                }
            }
        } else if (r == 1 && money >= 400 && smarts[idx].pilot >= 0) {
            for (i = 0; i < 3; i++) {
                k = rand() % 6;
                cost = (VIEWP(signed char *, pilots[smarts[idx].pilot].gun_powerup, 0)[k] + 2) * 100;
                if (k < 2)
                    cost += 200;
                if (cost <= money && VIEWP(signed char *, pilots[smarts[idx].pilot].gun_powerup, 0)[k] < 5
                    && (k < 5 || ship_classes[smarts[idx].cls].f_28 != -1)) {
                    g_955d[k]++;
                    money -= cost;
                    g_9e55 += cost;
                }
            }
        }
    }
    if (smarts[idx].credit > 250 && ship_classes[smarts[idx].cls].f_2a != -1
        && (!smarts[idx].f_0ac || !smarts[idx].f_0ad)) {
        g_953f = 1;
        g_9e55 += 100 - smarts[idx].system_pct[4];
    }
}

/* Applies the shop's purchases to object idx [inferred]. */
/* 16:3784 */
void fn_16_3784(int16_t idx, int16_t flag)
{
    int16_t i;
    int16_t j;
    int16_t k;
    int32_t saved = 0;
    int16_t m;

    if (flag == 0) {
        smarts[idx].credit += smarts[idx].resources;
        smarts[idx].resources = 0;
    }
    if (idx != main_ship || flag)
        fn_16_3b18(idx, flag);
    if (flag || idx == main_ship)
        saved = smarts[idx].credit;
    if (g_9541)
        smarts[idx].credit -= fn_16_3ece(idx);
    if (g_957f)
        smarts[idx].credit -= fn_16_3f88(idx);
    for (i = 0; i <= 5; i++)
        if (g_955d[i])
            for (j = 0; j < g_955d[i]; j++)
                smarts[idx].credit -= fn_16_4030(idx, i);
    if (g_953e || (flag && g_92e4 == 0))
        for (i = 0; i < 3; i++)
            smarts[idx].credit -= fn_16_3468(idx, i);
    if (g_953f || flag) {
        if (idx == main_ship || smarts[idx].credit > 100 || flag)
            smarts[idx].credit -= fn_16_3468(idx, 3);
    } else if (g_9563) {
        smarts[idx].f_0ac = 0;
        for (i = 0; i < 4; i++)
            fn_16_3468(idx, i);
    }
    for (i = 1; i < 27; i++) {
        if (g_9564[i]) {
            for (j = 0; j < smarts[idx].weapon_count; j++) {
                if (smarts[idx].weapon[j] == i) {
                    smarts[idx].ammo[j] = smarts[idx].weapon[j] = 0;
                    for (k = j; k < 9; k++) {
                        smarts[idx].weapon[k] = smarts[idx].weapon[k + 1];
                        smarts[idx].ammo[k] = smarts[idx].ammo[k + 1];
                    }
                    smarts[idx].ammo[9] = smarts[idx].weapon[9] = 0;
                    smarts[idx].weapon_count--;
                    break;
                }
            }
        } else if (g_9542[i]) {
            for (m = 0; m < smarts[idx].weapon_count; m++) {
                if (smarts[idx].weapon[m] == i) {
                    smarts[idx].credit -= fn_16_3730(idx, m);
                    break;
                }
            }
            if (smarts[idx].weapon_count == m) {
                give_weapon(idx, i);
                smarts[idx].credit -= weapon_types[i].price;
            }
        }
    }
    if (g_9540 || flag)
        smarts[idx].credit -= fn_16_3e80(idx);
    if (flag || idx == main_ship)
        smarts[idx].credit = saved;
    compute_strength(idx);
    smarts[idx].f_002 = 0;
    object_records[ship_type][idx].f_26 = 0;
    if (game_state == 1 && idx == main_ship) {
        if (info_window_220)
            PostMessage(info_window_220, WM_PAINT, 0, 0L);
        if (info_window_210)
            PostMessage(info_window_210, WM_PAINT, 0, 0L);
    }
    g_953e = g_9540 = g_953f = g_9541 = g_957f = 0;
    for (j = 1; j < 27; j++)
        g_9564[j] = g_9542[j] = 0;
    for (j = 0; j <= 5; j++)
        g_955d[j] = 0;
    g_9563 = 0;
    VIEW(int32_t_u, g_9e5b, 0) = 1;
}

/* Dialog procedure [inferred]. */
/* 16:4104 */
BOOL ambulance_buy_dlg_proc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    DRAWITEMSTRUCT *dis;
    TEXTMETRIC tm;
    HDC hdc;
    HFONT old;
    MEASUREITEMSTRUCT *mis;

    switch (msg) {
    case WM_INITDIALOG:
        fn_16_51d6(hDlg);
        break;
    case WM_DRAWITEM:
        dis = (DRAWITEMSTRUCT *)lParam;
        if (dis->itemID == 0xffff)
            fn_16_5a8a(dis);
        else
            switch (dis->itemAction) {
            case ODA_DRAWENTIRE:
                fn_16_5ada(dis);
                break;
            case ODA_SELECT:
                fn_16_590c(dis);
                break;
            case ODA_FOCUS:
                fn_16_5a8a(dis);
                break;
            }
        return TRUE;
    case WM_MEASUREITEM:
        hdc = GetDC(main_window);
        old = SelectObject(hdc, arial_font);
        GetTextMetrics(hdc, &tm);
        SelectObject(hdc, old);
        ReleaseDC(main_window, hdc);
        mis = (MEASUREITEMSTRUCT *)lParam;
        mis->itemHeight = tm.tmHeight + tm.tmExternalLeading;
        break;
    case WM_COMMAND:
        switch (wParam) {
        case 0x69:
            fn_16_44fa(hDlg);
            break;
        case 0x6a:
            fn_16_4900(hDlg);
            break;
        case 0xc3:
            play_sound(0x13);
            DialogBox(lang_module, MAKEINTRESOURCE(0x17a), g_9532, (DLGPROC)ship_sell_dlg_proc);
            fn_16_5820(hDlg);
            fn_16_43f2(hDlg);
            UpdateWindow(GetDlgItem(hDlg, 0x65));
            break;
        case 0x65:
            fn_16_43f2(hDlg);
            if (HIWORD(lParam) == LBN_DBLCLK)
                PostMessage(hDlg, WM_COMMAND, 0x69, 0L);
            break;
        case 0x66:
            fn_16_43f2(hDlg);
            if (HIWORD(lParam) == LBN_DBLCLK)
                PostMessage(hDlg, WM_COMMAND, 0x6a, 0L);
            break;
        case 1:
            fn_16_5b24(hDlg);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* 16:0b4e */
int16_t call_ambulance(int16_t i)
{
    int16_t k;
    int16_t bk = 0;
    int16_t d;
    int16_t b;
    int16_t a;
    int16_t best;
    int32_t v;

    if (g_934e < 3)
        return 0;
    if (g_913a != 0 || g_913c != 0)
        return 0;
    if (in_demons_gate != 0 && g_94b2 == 0)
        return 0;
    if (g_9320 == 6 || g_9320 == 7)
        return 0;
    v = smarts[i].resources + smarts[i].credit;
    if (v < -350L && smarts[i].resources < 200)
        return 0;
    if (i != main_ship && v < 200)
        return 0;
    if ((object_records[7]->dissolve_state != 0 && object_records[7]->f_18 == 0) || g_9e49 < 9)
        return 0;
    g_9e4b = 0x578;
    ambulance_ship = i;
    g_9e49 = 0;
    if (object_records[7]->f_18 != 0) {
        object_records[7]->f_18 = 0;
        object_records[7]->dissolve_state = 0;
        best = 20000;
        for (k = 0; k < (int16_t)(g_9318 * 2); k += 2) {
            d = map_distance(&b, &a, object_records[ship_type][ambulance_ship].pos, object_records[12][k].pos);
            if (d < best) {
                bk = k;
                best = d;
            }
        }
        object_records[7]->pos.x = object_records[8][bk].pos.x + 480;
        object_records[7]->pos.y = object_records[8][bk].pos.y - object_records[7]->world_size;
        object_records[7]->on_screen = 0;
        object_records[7]->screen_pos.x = -1000;
        object_records[7]->screen_pos.y = -1000;
        object_records[7]->prev_screen_pos.x = 100;
        object_records[7]->prev_screen_pos.y = 100;
        object_records[7]->vx = -20;
        object_records[7]->vy = -70;
        trim_live_count(7);
    }
    return 1;
}

/* Step of the end-of-mission sequence (state g_914a) [inferred].
 * Case 58 is written as two statements: `f_0da -= (long)g_9e55 - g_9e5d`
 * always compiles as add/adc of the negated difference, while CL combines
 * `f += b; f -= a;` into the game's sub/sbb of (a - b). Block-scope slots
 * follow a LIFO reuse of freed slots: case 2's x/y must be one POINT so that
 * the later 4-byte locals (t, l) reuse it at bp-0x72. */
/* 16:0cfe */
void fn_16_0cfe(int16_t a)
{
    int16_t i;
    int16_t j;
    int16_t n;
    int16_t s = 0;
    char buf[70];
    int16_t ok;
    int16_t flag;
    POINT pt;
    RECT rc;
    DWORD t0;

    if (a && (g_914a > 0 || g_914a == -1) && (g_914a >= 2 || g_92a2 >= 1))
        fn_16_2144();
    if (a || g_9532)
        return;
    if ((GetKeyState(VK_CONTROL) & 0x8000) && !g_952c && g_92a2 != 1)
        g_0928 = 1;
    if (g_8f70 > 1)
        g_0928 = 1;
    switch (g_914a) {
    case 0:
        sprite_dc_release();
        if (!g_93a6)
            g_9662 = g_952c = 0;
        else
            g_959a = g_952c = 1;
        destroy_panel_windows();
        fn_15_302e();
        if (ambulance_ship == main_ship)
            g_1e80 = g_1e84 = 0;
        g_914a++;
        break;
    case 1:
        fn_15_3590();
    brk:    /* layout-only, see case 3 */
        break;
    /* fall through */
    case 2: {
        HDC dc;
        HBITMAP old;
        int16_t w;
        HPALETTE pal = 0;
        POINT p;

        p.x = LO16(view_size) / 2
                   - (w = (pilots[smarts[main_ship].pilot].f_7a
                           + (pilots[smarts[main_ship].pilot].f_7b - 6) / 2) * 4) / 2;
        BitBlt(main_dc, p.x, p.y = g_92d6 + 2, w, w, g_3cdc[1], 0, g_3ce8[1], SRCAND);
        BitBlt(main_dc, p.x, p.y, w, w, g_3cdc[0], 0, g_3ce8[1], SRCPAINT);
        w = (int16_t)(object_records[14][main_ship].size << 3) >> g_959e;
        if (!g_953c)
            g_953c = CreateCompatibleBitmap(main_dc, g_3ce6, w + 0x43);
        dc = CreateCompatibleDC(main_dc);
        if (game_palette)
            pal = SelectPalette(dc, game_palette, 0);
        old = SelectObject(dc, g_953c);
        PatBlt(dc, 0, 0, g_3ce6, w + 0x43, BLACKNESS);
        BitBlt(dc, 0, 5, g_3ce6, w + 0x3e, main_dc,
               LO16(view_size) / 2 - g_3ce6 / 2, client_height - w - 0x3e, SRCCOPY);
        SelectObject(dc, old);
        if (pal)
            SelectPalette(dc, pal, 0);
        DeleteDC(dc);
        format_string(ambulance_line, 0x4a0, 1, 0xe, ambulance_ship, 1);
        fn_16_2e3c(1, 0);
        g_914a++;
        break;
    }
    case 4: {
        int16_t id;

        if (g_93a6)
            format_string(ambulance_line, 0x7e4, 1, (LPSTR)player_name);
        else {
            if (ship_classes[smarts[ambulance_ship].cls].f_28 == -1)
                n = 3;
            else
                n = 4;
            for (i = s = 0; i < n; i++)
                s += smarts[ambulance_ship].system_pct[i];
            s /= n;
            if (!g_9e5b)
                format_string(ambulance_line, 0x7e5, 1, (LPSTR)player_name);
            else {
                if (s > 0x46)
                    id = 0x137;
                else if (s > 0x2d)
                    id = 0x138;
                else if (s > 0x1b)
                    id = 0x139;
                else
                    id = 0x13a;
                format_string(ambulance_line, 0x49f, 1, id, (LPSTR)player_name);
            }
        }
        change_case(ambulance_line, 1);
        if (s > 0x1b && g_9e5b)
            lstrcat(ambulance_line, g_09ee);
        else
            lstrcat(ambulance_line, "!");
        g_914a++;
        break;
    }
    case 6: {
        int16_t id;

        if (g_93a6) {
            g_1c48 = 0;
            g_914a = 0x3c;
            break;
        }
        for (i = s = 0; i < 3; i++)
            s += smarts[ambulance_ship].system_pct[i];
        s /= 3;
        if (ship_classes[smarts[ambulance_ship].cls].fuel_max / 5 > smarts[ambulance_ship].fuel)
            id = 0x499;
        else if (s < 0x32)
            id = 0x9d4;
        else if (ship_classes[smarts[ambulance_ship].cls].f_28 != -1
                 && smarts[ambulance_ship].system_pct[3] < 0x32)
            id = 0x9d5;
        else if (ship_classes[smarts[ambulance_ship].cls].fuel_max / 2 > smarts[ambulance_ship].fuel)
            id = 0x499;
        else {
            g_914a = 8;
            break;
        }
        format_string(ambulance_line, 0x485, 1, id);
        lstrcat(ambulance_line, g_09ee);
        g_914a++;
        break;
    }
    case 8:
        g_914a++;
        if (smarts[ambulance_ship].resources > 0) {
            fixed_to_str(smarts[ambulance_ship].resources, 100, 2, buf);
            format_string(ambulance_line, 0x495, 1, (LPSTR)buf);
        } else
            format_string(ambulance_line, 0x9df, 1, 0xe, ambulance_ship, 1);
        break;
    case 10:
        play_sound(0x6e);
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[0] = -1;
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[1] = 0x32;
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[2] = 5;
        VIEWP(int16_t_u *, g_9e41.f_00, 0)[3] = 0xf;
        g_111e = 0;
        g_1c44 = now_ms + 2500;
        g_958e = smarts[ambulance_ship].weapon_count;
        if (smarts[ambulance_ship].resources > 0) {
            g_914a++;
            break;
        }
        g_914a = 0xd;
        break;
    case 11:
        if (g_1c44 < now_ms) {
            g_914a++;
            g_1c44 = now_ms + 1000;
            load_ambulance_line(0x496);
        }
        break;
    case 13:
        smarts[ambulance_ship].credit += smarts[ambulance_ship].resources;
        smarts[ambulance_ship].resources = 0;
        long_fixed_to_str(smarts[ambulance_ship].credit, 100, 2, buf);
        format_string(ambulance_line, 0x486, 1, (LPSTR)buf);
        g_914a++;
        break;
    case 15: {
        DWORD t; HDC dc; HBITMAP old;
        if (!g_9532) {
            t = GetCurrentTime();
            while (GetCurrentTime() - t < 1300)
                { }
            if (!g_953a)
                g_953a = CreateCompatibleBitmap(main_dc, g_6e14.x - 4, g_6e14.y - 4);
            dc = CreateCompatibleDC(main_dc);
            old = SelectObject(dc, g_953a);
            BitBlt(dc, 0, 0, g_6e14.x - 4, g_6e14.y - 4, main_dc,
                   g_6e18.x + g_3d48 + 7, g_6e18.y + g_3d4a + 7, SRCCOPY);
            SelectObject(dc, old);
            DeleteDC(dc);
            if (flow_interactive)
                play_sound(0x13);
            if (smarts[main_ship].f_0e5
                && (!smarts[main_ship].f_0ac || !smarts[main_ship].f_0ad))
                g_9598 = 1;
            else
                g_9598 = 0;
            if (g_9530 == 1)
                g_9530 = 4;
            if (g_9e5b) {
                DialogBox(lang_module, MAKEINTRESOURCE(0xc2), main_window, ambulance_buy_dlg_proc);
                if (!flow_interactive)
                    fn_16_3b18(main_ship, 0);
            } else {
                g_9532 = 1;
                run_ispace_dialog(6);
                g_953e = g_9540 = g_953f = g_9541 = g_957f = 0;
                for (j = 1; j < 0x1b; j++) {
                    g_9542[j] = 0;
                    g_9564[j] = 0;
                }
                g_9563 = 1;
                g_9e55 = 600;
                for (i = 0; i < 4; i++)
                    if (VIEWP(int16_t_u *, ship_classes[smarts[ambulance_ship].cls].f_22, 0)[i] != -1)
                        draw_gauge(main_dc, g_3d48 + 0x3b,
                                   i * 25 + g_3d4a + g_3ca8.bottom + 0x16,
                                   g_3ca8.right - 0x50, 10,
                                   smarts[ambulance_ship].system_pct[i] = 100);
                g_9532 = 0;
            }
            fn_16_2144();
        }
        if (g_9563) {
            load_ambulance_line(0x362);
            g_914a++;
            break;
        }
        g_914a = 0x16;
        break;
    }
    case 5: case 9: case 16: case 23: case 34: case 39: case 42: case 55:
    case 57: case 62:
        fn_16_2e3c(0, 1);
        break;
    case 22:
        if (g_953e) {
            format_string(ambulance_line, 0x497, 1, 0x9d4);
            g_914a++;
        } else
            g_914a = 0x19;
        break;
    case 24:
        if (g_1c48 < now_ms) {
            for (i = 0; i < 3; i++)
                ((char *)&pilots[player_pilot])[0x38 + i] = 100;
            g_1c48 = now_ms + 50;
            flag = 1;
            for (i = 0; i < 3; i++)
                if (smarts[ambulance_ship].system_pct[i] < 100
                    && VIEWP(int16_t_u *, ship_classes[smarts[ambulance_ship].cls].f_22, 0)[i] != -1) {
                    if (smarts[ambulance_ship].system_pct[i]++ <= 100)
                        smarts[ambulance_ship].system_pct[i]++;
                    else
                        smarts[ambulance_ship].system_pct[i] = 100;
                    draw_gauge(main_dc, g_3d48 + 0x3b,
                               i * 25 + g_3d4a + g_3ca8.bottom + 0x16,
                               g_3ca8.right - 0x50, 10, smarts[ambulance_ship].system_pct[i]);
                    flag = 0;
                }
            if (flag)
                g_914a++;
        }
        break;
    case 25:
        if (g_953f) {
            format_string(ambulance_line, 0x497, 1, 0x9d5);
            pilots[player_pilot].f_73 = smarts[main_ship].f_0ac = smarts[main_ship].f_0ad = 1;
            pilots[player_pilot].f_72 = pilots[player_pilot].f_73;
            pilots[player_pilot].f_74 = smarts[main_ship].f_024 = smarts[main_ship].f_00a;
            if (smarts[main_ship].f_024 == 2)
                smarts[main_ship].f_0e0 = smarts[main_ship].f_0e1 = 1;
            VIEWP(signed char *, pilots[player_pilot].gun_powerup, 0)[9] = 100;
            g_914a++;
        } else
            g_914a = 0x1f;
        break;
    case 26:
        fn_16_2e3c(0, !g_953e);
        break;
    case 27:
        if (g_9598) {
            fn_15_4c76(1, 1);
            g_914a++;
        } else
            g_914a += 2;
        break;
    case 17:
        fn_15_4c76(1, 1);
        g_914a++;
        break;
    case 18: case 28:
        fn_15_4c76(0, 1);
        break;
    case 29:
        if (g_1c48 < now_ms) {
            VIEWP(signed char *, pilots[player_pilot].gun_powerup, 0)[9] = 100;
            g_1c48 = now_ms + 50;
            flag = 1;
            i = 3;
            if (smarts[ambulance_ship].system_pct[i] < 100
                && VIEWP(int16_t_u *, ship_classes[smarts[ambulance_ship].cls].f_22, 0)[i] != -1) {
                if (smarts[ambulance_ship].system_pct[i]++ <= 100)
                    smarts[ambulance_ship].system_pct[i]++;
                else
                    smarts[ambulance_ship].system_pct[i] = 100;
                draw_gauge(main_dc, g_3d48 + 0x3b,
                           i * 25 + g_3d4a + g_3ca8.bottom + 0x16,
                           g_3ca8.right - 0x50, 10, smarts[ambulance_ship].system_pct[i]);
                flag = 0;
            }
            if (flag) {
                if (g_9598) {
                    fn_15_4c76(1, 0);
                    g_914a++;
                } else
                    g_914a += 2;
            }
        }
        break;
    case 20:
        fn_15_4c76(1, 0);
        g_914a++;
        break;
    case 21: case 30:
        fn_15_4c76(0, 0);
        break;
    case 31:
        if (g_953e || g_953f || g_9563) {
            load_ambulance_line(0x482);
            g_914a++;
        } else
            g_914a = 0x21;
        break;
    case 3: case 7: case 12: case 14: case 32: case 37:
        fn_16_2e3c(0, 0);
        goto brk;   /* layout-only: a jump via another case's break makes CL
                       keep this copy of the shared fn_16_2e3c(0, ...) tail */
    case 33:
        if (g_9540) {
            format_string(ambulance_line, 0x9ec, 1, 0xe, ambulance_ship, 1);
            g_914a++;
        } else
            g_914a = 0x26;
        break;
    case 35: {
        int32_t l;

        if (g_1c48 < now_ms) {
            g_1c48 = now_ms + 50;
            flag = 1;
            i = 4;
            if (ship_classes[smarts[main_ship].cls].fuel_max > smarts[ambulance_ship].fuel) {
                smarts[ambulance_ship].fuel = min(ship_classes[smarts[main_ship].cls].fuel_max,
                                           (int16_t)(smarts[ambulance_ship].fuel + 16));
                draw_gauge(main_dc, g_3d48 + 0x3b,
                           i * 25 + g_3d4a + g_3ca8.bottom + 0x16,
                           g_3ca8.right - 0x50, 10,
                           (int16_t)(l = (int32_t)smarts[main_ship].fuel * 100
                                 / ship_classes[smarts[main_ship].cls].fuel_max));
                flag = 0;
            }
            if (flag)
                g_914a++;
        }
        break;
    }
    case 19:
        g_914a++;
        break;
    case 36:
        format_string(ambulance_line, 0x498, 1, 1);
        g_914a++;
        break;
    case 38:
        g_1c50 = g_1c4c = 1;
        if (g_9541) {
            format_string(ambulance_line, 0x4a1, 1, 1);
            lstrcat(ambulance_line, g_111a);
            g_1c50 = 0;
            g_914a++;
        } else
            g_914a = 0x29;
        break;
    case 40:
        t0 = GetCurrentTime();
        do
            { }
        while (GetCurrentTime() - t0 < 800);
        g_914a++;
        break;
    case 41:
        if (g_957f) {
            load_ambulance_line(0x7b3);
            lstrcat(ambulance_line, g_111a);
            g_1c50 = 0;
            g_914a++;
        } else
            g_914a = 0x2c;
        break;
    case 43:
        t0 = GetCurrentTime();
        play_sound(0x22);
        do
            pump_sound();
        while (GetCurrentTime() - t0 < 800);
        g_914a++;
        break;
    case 44:
        g_1c52 = 1;
        g_1c4e = 0;
        g_914a++;
        break;
    case 45:
        if (g_955d[g_1c4e]) {
            format_string(ambulance_line, 0x7b4, 1, g_1c4e + 0x7b5);
            g_914a++;
        } else if (g_1c4e == 5)
            g_914a = 0x30;
        else
            g_1c4e++;
        break;
    case 46:
        fn_16_2e3c(0, g_1c52);
        break;
    case 47:
        g_1c52 = 0;
        t0 = GetCurrentTime();
        do
            pump_sound();
        while (GetCurrentTime() - t0 < 800);
        if (g_1c4e < 5) {
            g_1c4e++;
            g_914a = 0x2d;
        } else
            g_914a++;
        break;
    case 48:
        if (g_9564[g_1c4c]) {
            format_string(ambulance_line, 0x4af, 1, g_1c4c + 0xba);
            g_914a++;
        } else
            g_914a = 0x32;
        break;
    case 50:
        if (g_1c4c < 0x1a) {
            if (g_9564[g_1c4c]) {
                t0 = GetCurrentTime();
                while (GetCurrentTime() - t0 < 800)
                    { }
            }
            g_1c4c++;
            g_914a = 0x30;
        } else {
            g_914a++;
            g_1c4c = 1;
        }
        break;
    case 51: {
        int16_t found;

        if (g_9542[g_1c4c]) {
            found = 0;
            for (j = 0; j < 10; j++)
                if (smarts[main_ship].weapon[j] == g_1c4c) {
                    found = 1;
                    break;
                }
            if (found)
                format_string(ambulance_line, 0x49e, 1, g_1c4c + 0xba);
            else
                format_string(ambulance_line, 0x49d, 1, g_1c4c + 0xba);
            g_914a++;
        } else
            g_914a = 0x35;
        break;
    }
    case 49: case 52:
        fn_16_2e3c(0, g_1c50);
        g_1c50 = 0;
        break;
    case 53:
        if (g_1c4c < 0x1a) {
            if (g_9542[g_1c4c]) {
                t0 = GetCurrentTime();
                while (GetCurrentTime() - t0 < 800)
                    { }
            }
            g_1c4c++;
            g_914a = 0x33;
        } else
            g_914a++;
        break;
    case 54:
        if (!g_9e5d)
            g_914a = 0x38;
        else {
            fixed_to_str(g_9e5d, 100, 2, buf);
            format_string(ambulance_line, 0x487, 1, (LPSTR)buf);
            g_914a++;
        }
        break;
    case 56:
        if (!g_9e55)
            g_914a = 0x3a;
        else {
            fixed_to_str(g_9e55, 100, 2, buf);
            format_string(ambulance_line, 0x49b, 1, (LPSTR)buf);
            g_914a++;
        }
        break;
    case 58:
        if (!g_9e55 && !g_9e5d) {
            g_1c48 = 0;
            g_914a = 0x3c;
        } else {
            smarts[ambulance_ship].credit += g_9e5d;
            smarts[ambulance_ship].credit -= g_9e55;
            g_9e55 = 0;
            long_fixed_to_str(smarts[ambulance_ship].credit, 100, 2, buf);
            format_string(ambulance_line, 0x486, 1, (LPSTR)buf);
            g_914a++;
        }
        break;
    case 59:
        fn_16_2e3c(0, 0);
        g_1c48 = 0;
        break;
    case 60:
        if (g_1c48 == 0) {
            if (g_93a6)
                g_1c48 = GetCurrentTime() + 6000;
            else
                g_1c48 = GetCurrentTime() + 1000;
        } else if (g_1c48 < now_ms)
            g_914a++;
        break;
    case 61:
        if (g_93a6)
            load_ambulance_line(0x7e6);
        else
            load_ambulance_line(0x49c);
        lstrcat(ambulance_line, g_111a);
        fn_15_0cb0();
        g_914a++;
        break;
    case 63:
        fn_15_10be();
        break;
    case 64:
        PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
        fn_15_1328(0);
        fn_16_1f24();
        restore_palette_entries(0);
        select_palette_sets(8L);
        if (g_93a6)
            game_state = 9;
        else
            game_state = 1;
        fn_16_631c();
        g_0928 = 0;
        if (g_93a6 == 1) {
            sprite_dc_restore();
            g_92be = 0;
            fn_16_7210();
            break;
        }
        g_9e4b = 0x4b0;
        object_records[ship_type][ambulance_ship].f_18 = 1;
        object_records[7]->f_18 = 1;
        g_6da8 = now_ms + 3000;
        sprite_dc_restore();
        if (g_9662) {
            g_92e4 = 1;
            fn_18_07b2();
            g_92e4 = 0;
        }
        pt = object_records[7]->pos;
        do {
            ok = 1;
            SetRect(&rc, pt.x - 800, pt.y - 1200, pt.x + 2240, pt.y + 1200);
            for (i = 0; i <= ship_type; i++) {
                if (i != 7)
                    for (j = 0; j < object_live_counts[i]; j++) {
                        if (i == ship_type && j == ambulance_ship)
                            continue;
                        if (PtInRect(&rc, object_records[i][j].pos) || pt.x < 0x410
                            || pt.y < 0x2d0
                            || (int16_t)((LO16(map_size) - 0x82) * 8) < pt.x
                            || (int16_t)((HI16(map_size) - 0x5a) * 8) < pt.y) {
                            ok = 0;
                            break;
                        }
                    }
                if (!ok)
                    break;
            }
            if (!ok) {
                pt.x += (rand() % 150 + 100) * 8;
                pt.y += (rand() % 150 + 100) * 8;
                if ((int16_t)(LO16(map_size) * 8) < pt.x)
                    pt.x = 0;
                if ((int16_t)(HI16(map_size) * 8) < pt.y)
                    pt.y = 0;
            }
        } while (!ok);
        object_records[ship_type][ambulance_ship].pos = pt;
        object_records[7]->pos = pt;
        object_records[ship_type][ambulance_ship].screen_pos = world_to_screen(pt);
        (*object_records[7]).screen_pos = object_records[ship_type][ambulance_ship].screen_pos;
        object_records[ship_type][ambulance_ship].pos.x += 8;
        object_records[ship_type][ambulance_ship].screen_pos.x++;
        child_windows_cmd(2);
        if (flow_interactive)
            SetCursorPos(g_1d48, client_height);
        g_073e = 0;
        if (g_9220 == 1 || g_9220 != 2)
            play_music(1, 1);
        else
            play_music(2, 1);
        fn_16_0872();
        fn_11_0afe();
        break;
    }
    if (g_958a || g_914a == -1 || (g_93a6 && g_914a >= 2)) {
        g_05a8++;
        frame_count++;
        fn_16_64fa();
    }
}

/* 16:1f78 */
void fn_16_1f78(void)
{
    HDC hdc;
    HBITMAP old;
    int16_t h;
    HPALETTE oldpal = 0;

    g_3ca8.top = g_3ca8.left = 0;
    g_3ca8.right = (int16_t)(LO16(view_size) - g_3ce6) / 2 - 20;
    g_3ca8.right = min(g_3ca8.right, 260);
    g_3ca8.bottom = 200;
    g_3d48 = LO16(view_size) - g_3ca8.right;
    g_3d4a = min((int16_t)(client_height * 2) / 5, (int16_t)(client_height - 370));
    g_6dac = g_3ca8.right;
    g_6db2 = g_6db6 = g_3d4a;
    if (LO16(view_size) > 700)
        g_6db6 = g_6db2 = g_3d4a - 10;
    g_6dae = max(client_height / 2, 370);
    g_6db0 = min(LO16(view_size) / 13 + LO16(view_size) / 2 + 90, (int16_t)(LO16(view_size) - g_6dac));
    g_6db4 = max((int16_t)(LO16(view_size) / 2 - LO16(view_size) / 13 - g_6dac - 90), 0);
    g_3d48 = g_6db0;
    g_3d4a = g_6db2;
    fn_16_27ea();
    fn_16_2144();
    h = (int16_t)(object_records[14][main_ship].size << 3) >> g_959e;
    if (g_953c == 0)
        g_953c = CreateCompatibleBitmap(main_dc, g_3ce6, h + 0x43);
    hdc = CreateCompatibleDC(main_dc);
    if (game_palette)
        oldpal = SelectPalette(hdc, game_palette, 0);
    old = SelectObject(hdc, g_953c);
    PatBlt(hdc, 0, 0, g_3ce6, h + 0x43, BLACKNESS);
    BitBlt(hdc, 0, 5, g_3ce6, h + 0x3e, main_dc, LO16(view_size) / 2 - g_3ce6 / 2,
           client_height - h - 0x3e, SRCCOPY);
    SelectObject(hdc, old);
    if (oldpal)
        SelectPalette(hdc, oldpal, 0);
    DeleteDC(hdc);
}

/* 16:27ea */
void fn_16_27ea(void)
{
    HBITMAP bmp;
    HBITMAP oldbm;
    HDC dc;
    HPEN oldpen;
    RECT r;
    int16_t i;
    int16_t t;
    HPALETTE oldpal = 0;

    g_6e18.x = 12;
    g_6e18.y = 10;
    t = 20;
    g_6e14.x = g_3ca8.right - 30;
    g_6e14.y = g_3ca8.bottom - 36;
    if (g_93a6) {
        g_6da4->f_02 = g_6e14;
        g_88c0 = g_6da4->f_02;
    }
    g_95a0 = CreateCompatibleDC(main_dc);
    g_9590 = CreateCompatibleBitmap(main_dc, g_3ca8.right, g_3ca8.bottom);
    g_9592 = SelectObject(g_95a0, g_9590);
    if (game_palette)
        g_9594 = SelectPalette(g_95a0, game_palette, 0);
    FillRect(g_95a0, (LPRECT)&g_3ca8.left, GetStockObject(LTGRAY_BRUSH));
    SetRect(&r, g_6e18.x + g_3ca8.left, g_6e18.y, g_3ca8.right - g_6e18.x, g_6e18.y + 3);
    FillRect(g_95a0, &r, GetStockObject(DKGRAY_BRUSH));
    SetRect(&r, g_6e18.x + g_3ca8.left, g_3ca8.bottom - t - 3, g_3ca8.right - g_6e18.x, g_3ca8.bottom - t);
    FillRect(g_95a0, &r, GetStockObject(WHITE_BRUSH));
    SetRect(&r, g_3ca8.right - g_6e18.x - 3, g_6e18.y, g_3ca8.right - g_6e18.x, g_3ca8.bottom - t);
    FillRect(g_95a0, &r, GetStockObject(WHITE_BRUSH));
    SetRect(&r, g_6e18.x + g_3ca8.left, g_6e18.y, g_6e18.x + g_3ca8.left + 3, g_3ca8.bottom - t);
    FillRect(g_95a0, &r, GetStockObject(DKGRAY_BRUSH));
    SetRect(&r, g_3ca8.left, 0, g_3ca8.right, 2);
    FillRect(g_95a0, &r, GetStockObject(WHITE_BRUSH));
    SetRect(&r, g_3ca8.left, 0, g_3ca8.left + 2, g_3ca8.bottom);
    FillRect(g_95a0, &r, GetStockObject(WHITE_BRUSH));
    SetRect(&r, g_3ca8.right - 2, 0, g_3ca8.right, g_3ca8.bottom);
    FillRect(g_95a0, &r, GetStockObject(DKGRAY_BRUSH));
    SetRect(&r, g_3ca8.left, g_3ca8.bottom - 2, g_3ca8.right, g_3ca8.bottom);
    FillRect(g_95a0, &r, GetStockObject(DKGRAY_BRUSH));
    oldpen = SelectObject(g_95a0, GetStockObject(WHITE_PEN));
    MoveTo(g_95a0, g_6e18.x + g_3ca8.left + 28, g_3ca8.bottom - 15);
    LineTo(g_95a0, g_6e18.x + g_3ca8.left + 28, g_3ca8.bottom - 8);
    LineTo(g_95a0, g_6e18.x + g_3ca8.left, g_3ca8.bottom - 8);
    SelectObject(g_95a0, CreatePen(PS_SOLID, 1, RGB(128, 128, 128)));
    LineTo(g_95a0, g_6e18.x + g_3ca8.left, g_3ca8.bottom - 15);
    LineTo(g_95a0, g_6e18.x + g_3ca8.left + 28, g_3ca8.bottom - 15);
    DeleteObject(SelectObject(g_95a0, oldpen));
    bmp = load_dll_image(250, 0, -1);
    dc = CreateCompatibleDC(main_dc);
    if (game_palette)
        oldpal = SelectPalette(dc, game_palette, 0);
    oldbm = SelectObject(dc, bmp);
    BitBlt(g_95a0, g_6e18.x + g_3ca8.left + 1, g_3ca8.bottom - 14, 27, 6, dc, 0, 0, SRCCOPY);
    SelectObject(dc, oldbm);
    if (oldpal)
        SelectPalette(dc, oldpal, 0);
    DeleteDC(dc);
    DeleteObject(bmp);
    oldpen = SelectObject(g_95a0, GetStockObject(WHITE_PEN));
    MoveTo(g_95a0, g_3ca8.right - g_6e18.x, g_3ca8.bottom - 17);
    LineTo(g_95a0, g_3ca8.right - g_6e18.x, g_3ca8.bottom - 7);
    LineTo(g_95a0, g_3ca8.right - g_6e18.x - 15, g_3ca8.bottom - 7);
    SelectObject(g_95a0, CreatePen(PS_SOLID, 1, RGB(128, 128, 128)));
    LineTo(g_95a0, g_3ca8.right - g_6e18.x - 15, g_3ca8.bottom - 17);
    LineTo(g_95a0, g_3ca8.right - g_6e18.x, g_3ca8.bottom - 17);
    DeleteObject(SelectObject(g_95a0, oldpen));
    bmp = load_dll_bitmap("CORNER");
    dc = CreateCompatibleDC(main_dc);
    oldbm = SelectObject(dc, bmp);
    BitBlt(g_95a0, g_6e18.x + g_3ca8.left, g_3ca8.bottom - t - 3, 3, 3, dc, 5, 0, SRCCOPY);
    BitBlt(g_95a0, g_3ca8.right - g_6e18.x - 3, g_6e18.y, 3, 3, dc, 5, 0, SRCCOPY);
    SelectObject(dc, oldbm);
    DeleteDC(dc);
    DeleteObject(bmp);
    PatBlt(g_95a0, g_6e18.x + g_3ca8.left + 3, g_6e18.y + g_3ca8.top + 3,
           g_6e14.x, g_6e14.y, BLACKNESS);
    if (g_93a6)
        BitBlt(g_95a0, g_6e18.x + g_3ca8.left + 6, g_6e18.y + g_3ca8.top + 6,
               g_6e14.x - 6, g_6e14.y - 6, main_dc, g_6db4 + 3, g_3d4a + 3,
               SRCCOPY);
    for (i = 0; i < 3; i++)
        if ((&g_9534[0])[i]) {
            DeleteObject((&g_9534[0])[i]);
            (&g_9534[0])[i] = 0;
        }
    g_9534[0] = CreateRectRgn(g_6e18.x + g_3d48 + 3, g_6e18.y + g_3d4a + 3,
                           g_6e18.x + g_6e14.x + g_3d48 + 3,
                           g_6e18.y + g_6e14.y + g_3d4a + 3);
    SetRect((RECT *)&demon_host_rect, g_6db4 + g_6e18.x + 3, g_6e18.y + g_3d4a + 3,
            g_6db4 + g_6e18.x + g_6e14.x + 3, g_6e18.y + g_6e14.y + g_3d4a + 3);
    g_9534[1] = CreateRectRgn(demon_host_rect.left, demon_host_rect.top, demon_host_rect.right, demon_host_rect.bottom);
    g_9534[2] = CreateRectRgn(0, 0, LO16(view_size), client_height);
    if (!g_93a6)
        g_952c = fn_16_619e();
}

/* 16:2144 */
void fn_16_2144(void)
{
    HPEN pen;
    HBRUSH oldbr;
    HBITMAP oldbm2;
    HBITMAP oldbm;
    HDC dc2;
    HDC dc;
    HDC hdc;
    HPALETTE oldpal = 0;
    int16_t i;
    int16_t sy;
    int16_t v;
    int16_t h;

    hdc = g_9580 ? g_9580 : main_dc;
    oldbr = SelectObject(hdc, ispace_plain_brush("METAL"));
    PatBlt(hdc, g_6db0, g_6db2, g_6dac, g_6dae, PATCOPY);
    SelectObject(hdc, oldbr);
    save_palette_entries(1, 0);
    select_palette_sets(0x20000L);
    for (i = 40; i < 228; i += 4)
        add_palette_color(i, i, i);
    animate_game_palette();
    fn_15_454c();
    select_palette_sets(0x10000L);
    restore_palette_entries(1);
    pen = SelectObject(hdc, CreatePen(PS_SOLID, 1, RGB(192, 192, 192)));
    MoveTo(hdc, g_6db0 + g_6dac, g_6db2);
    LineTo(hdc, g_6db0, g_6db2);
    LineTo(hdc, g_6db0, g_6db2 + g_6dae);
    LineTo(hdc, g_6db0 + g_6dac, g_6db2 + g_6dae);
    DeleteObject(SelectObject(hdc, pen));
    oldbr = SelectObject(hdc, ispace_plain_brush("METAL"));
    PatBlt(hdc, g_6db4, g_6db6, g_6dac, g_6dae, PATCOPY);
    SelectObject(hdc, oldbr);
    pen = SelectObject(hdc, CreatePen(PS_SOLID, 1, RGB(192, 192, 192)));
    MoveTo(hdc, g_6db4, g_6db6);
    LineTo(hdc, g_6db4 + g_6dac, g_6db6);
    LineTo(hdc, g_6db4 + g_6dac, g_6db6 + g_6dae);
    LineTo(hdc, g_6db4, g_6db6 + g_6dae);
    DeleteObject(SelectObject(hdc, pen));
    BitBlt(hdc, g_6db4, g_3d4a, g_3ca8.right, g_3ca8.bottom, g_95a0, 0, 0, SRCCOPY);
    PatBlt(g_95a0, g_6e18.x + g_3ca8.left + 3, g_6e18.y + g_3ca8.top + 3,
           g_6e14.x, g_6e14.y, BLACKNESS);
    BitBlt(hdc, g_3d48, g_3d4a, g_3ca8.right, g_3ca8.bottom, g_95a0, 0, 0, SRCCOPY);
    if (g_953a) {
        dc = CreateCompatibleDC(main_dc);
        oldbm = SelectObject(dc, g_953a);
        BitBlt(hdc, g_6e18.x + g_3d48 + 7, g_6e18.y + g_3d4a + 7,
               g_6e14.x - 4, g_6e14.y - 4, dc, 0, 0, SRCCOPY);
        SelectObject(dc, oldbm);
        DeleteDC(dc);
    }
    PatBlt(hdc, g_6db4 + g_6e18.x + 7, g_6db6 + g_6e18.y + 7,
           g_6e14.x - 4, g_6e14.y - 4, BLACKNESS);
    dc2 = CreateCompatibleDC(main_dc);
    oldbm2 = SelectObject(dc2, ispace_plain_bitmap("SYSTEMS"));
    ispace_box(hdc, g_3d48 + 4, g_3d4a + g_3ca8.bottom + 15, g_3ca8.right - 20, 0x80, 1);
    for (i = 0; i < 5; i++) {
        if (i == 3) {
            if (smarts[main_ship].has_shield)
                v = 5;
            else if (smarts[main_ship].has_cloak)
                v = 4;
            else
                v = VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i];
            if (VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i] == -1)
                sy = 0;
            else
                sy = (v + 1) * 11;
        } else if (i == 4) {
            sy = v = 0;
        } else {
            v = VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i];
            sy = (v + 1) * 11;
        }
        if (i != 3 || sy != 0) {
            BitBlt(hdc, g_3d48 + 8, i * 25 + g_3d4a + g_3ca8.bottom + 23, 32, 11,
                   dc2, 0, sy, SRCCOPY);
            ispace_box(hdc, g_3d48 + 57, i * 25 + g_3d4a + g_3ca8.bottom + 20,
                       g_3ca8.right - 76, 14, 0);
        }
        if (i != 4) {
            if (i != 3 || sy != 0)
                draw_gauge(hdc, g_3d48 + 59, i * 25 + g_3d4a + g_3ca8.bottom + 22,
                               g_3ca8.right - 80, 10, smarts[main_ship].system_pct[i]);
        } else
            draw_gauge(hdc, g_3d48 + 59, i * 25 + g_3d4a + g_3ca8.bottom + 22,
                       g_3ca8.right - 80, 10,
                       h = 100L * smarts[main_ship].fuel
                           / ship_classes[smarts[main_ship].cls].fuel_max);
    }
    SelectObject(dc2, oldbm2);
    DeleteDC(dc2);
    if (g_953c) {
        h = (int16_t)(object_records[14][main_ship].size << 3) >> g_959e;
        if (g_914a >= 63 || (g_914a == -1 && g_958c >= 63)) {
            BitBlt(hdc, LO16(view_size) / 2 - g_3ce6 / 2, client_height - g_3c9a - 52,
                   g_3ce6, g_3c9a + 52, g_92b6, 0, 0, SRCCOPY);
        } else {
            dc = CreateCompatibleDC(main_dc);
            if (game_palette)
                oldpal = SelectPalette(dc, game_palette, 0);
            oldbm = SelectObject(dc, g_953c);
            BitBlt(hdc, LO16(view_size) / 2 - g_3ce6 / 2, client_height - h - 62,
                   g_3ce6, h + 62, dc, 0, 5, SRCCOPY);
            SelectObject(dc, oldbm);
            if (oldpal)
                SelectPalette(dc, oldpal, 0);
            DeleteDC(dc);
        }
    }
    if (g_9580) {
        if (g_93a6) {
            if (g_8ffc < 300)
                start_dissolve(2, 0x15, 0);
            else
                for (i = 0; i < 4; i++)
                    start_dissolve(2, i + 0x16, 0);
        }
        for (i = 0; i < 120; i++)
            fn_07_158e();
        BitBlt(main_dc, 0, 0, LO16(view_size), client_height, g_9580, 0, 0, SRCCOPY);
        SelectObject(g_9580, g_9586);
        if (game_palette)
            SelectPalette(g_9580, g_9582, 0);
        DeleteObject(g_9584);
        DeleteDC(g_9580);
        g_9580 = g_9584 = 0;
    }
    if (g_952c)
        fn_16_64fa();
}

/* 16:5f78 */
void fn_16_5f78(int16_t i, int16_t v)
{
    int16_t a;
    int16_t b;
    int16_t n;
    int16_t k;
    int16_t t;
    int16_t q;
    BITMAP bm;

    free_mem_dc(i + 40, 1);
    k = smarts[i].pilot;
    pilots[k].ship = v;
    t = pilots[k].ship;
    n = smarts[i].cls;
    fn_14_1b84(i, n, k, t);
    smarts[i].fuel = pilots[k].fuel_40ths * 40;
    smarts[i].f_0ac = smarts[i].f_0ad = 1;
    fn_14_11a8(i);
    a = pilots[k].f_7a;
    ship_classes[n].f_2a = a;
    b = pilots[k].f_7b;
    if (display_size == 0 && (a & 1)) {
        a++;
        b = 4;
    }
    object_records[ship_type][i].size = (int16_t)(a << display_size) >> 1;
    object_records[ship_type][i].frame_gap = (int16_t)(b << display_size) >> 1;
    SelectObject(g_3a38[i], g_39c4[i]);
    GetObject(g_3b20[i], sizeof(BITMAP), &bm);
    SelectObject(g_3a38[i], g_3b20[i]);
    q = (int16_t)(bm.bmHeight - object_records[ship_type][i].frame_gap) /
        (int16_t)(object_records[ship_type][i].size + object_records[ship_type][i].frame_gap);
    object_records[ship_type][i].world_size = a << 3;
    smarts[i].f_05b = q - 1;
    ship_classes[n - 1 + 1].f_02 = ship_classes[n - 1 + 1].f_00 = a / 2;
    if (ship_classes[n - 1 + 1].f_04 < 0)
        ship_classes[n - 1 + 1].f_04 = 4 - ship_classes[n - 1 + 1].f_04 - a / 2;
    fn_10_5d3c(i);
    fn_10_1460(n);
    fn_10_1620(n);
    fn_10_1502(n);
    object_records[ship_type][i].sprite_dc = g_3a38[i];
}

/* 16:6928 */
void fn_16_6928(int16_t a)
{
    DWORD t;

    if ((GetKeyState(VK_CONTROL) & 0x8000) && g_92a2 != 1)
        g_0928 = 1;
    if (g_8f70 > 1)
        g_0928 = 1;
    if (a != 0 && (g_929c > 1 || g_92a2 >= 1))
        fn_15_0760();
    switch (g_929c) {
    case 0:
        destroy_panel_windows();
        fn_15_302e();
        g_929c++;
        break;
    case 1:
        fn_15_3590();
        break;
    case 2:
        fn_16_6afe();
        g_929c++;
        break;
    case 4:
        t = GetCurrentTime();
        do
            pump_sound();
        while (GetCurrentTime() < t + 1500);
        g_929c++;
        break;
    case 5:
        fn_15_1584(0);
        g_1c64 = 0;
        break;
    case 6:
        if (g_1c64 == 0)
            g_1c64 = GetCurrentTime() + 4000;
        if (GetCurrentTime() > g_1c64) {
            fn_15_0cb0();
            g_929c++;
        }
        break;
    case 3:
    case 7:
        fn_15_1584(0);
        break;
    case 8:
        t = GetCurrentTime();
        do
            pump_sound();
        while (GetCurrentTime() < t + 1500);
        g_929c++;
        break;
    case 9:
        fn_15_10be();
        break;
    case 10:
        PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
        t = GetCurrentTime();
        g_0928 = 0;
        fn_15_1328(0);
        do
            pump_sound();
        while (GetCurrentTime() - t < 2000);
        select_palette_sets(8L);
        restore_palette_entries(0);
        if (flow_interactive)
            fn_09_6cc4(1);
        else {
            game_state = 1;
            g_93a4 = 0;
        }
        break;
    }
}

/* 16:6afe */
void fn_16_6afe(void)
{
    char buf[200];
    int16_t i;
    int16_t cnt;
    int16_t sum1;
    int16_t r = 0;
    int16_t d;
    int16_t sum2;
    int32_t money;
    int16_t flag;
    int16_t j;

    g_92d4 = 0;
    g_93a8 = GlobalAlloc(GHND, 2000L);
    briefing_text = GlobalLock(g_93a8);
    i = sum1 = 0;
    for (; i < 10; i++)
        sum1 += g_a14d[i];
    i = sum2 = 0;
    for (; i < 10; i++)
        sum2 += g_a157[i];
    smarts[main_ship].credit += smarts[main_ship].resources;
    smarts[main_ship].resources = 0;
    if (sum2 == 0)
        format_string(briefing_text, 0x38c, 1, (LPSTR)player_name);
    else {
        format_ordinal(sum1, buf);
        format_string(briefing_text, 0x38d, 1, (LPSTR)buf, wave_number, 0x9d6, (LPSTR)player_name);
    }
    if (sum2 == 0)
        format_string(briefing_text, 0x38f, 0);
    if (g_a161 < 0)
        LoadString(lang_module, 0x123, buf, 150);
    else {
        if (g_a161 == 8)
            LoadString(lang_module, 0x449, buf, 150);
        else
            LoadString(lang_module, 0x390, buf, 150);
        lstrcat(briefing_text, buf);
        if (g_a161 == 9)
            LoadString(lang_module, 0x445, buf, 150);
        else
            LoadString(lang_module, g_a161 + 0x44a, buf, 150);
        lstrcat(briefing_text, buf);
    }
    lstrcat(briefing_text, g_09f2);
    get_pilot_name(g_a162, buf);
    lstrcat(briefing_text, buf);
    lstrcat(briefing_text, " (");
    lstrcat(briefing_text, ship_classes[smarts[(int)g_a162].cls].name);
    lstrcat(briefing_text, ")");
    LoadString(lang_module, 0x391, buf, 150);
    lstrcat(briefing_text, buf);
    fn_10_97ce(buf);
    lstrcat(briefing_text, buf);
    lstrcat(briefing_text, g_09ee);
    lstrcat(briefing_text, "\r\n\r\n");
    LoadString(lang_module, 0x392, buf, 150);
    lstrcat(briefing_text, buf);
    i = cnt = money = 0;
    for (; i < 10; i++) {
        d = g_a14d[i] - g_a157[i];
        if (d != 0) {
            flag = 0;
            if (cnt) {
                flag = 1;
                for (j = i + 1; j < 10; j++)
                    if (g_a157[j] != g_a14d[j])
                        flag = 0;
            }
            if (cnt && !flag)
                j = 1;
            else
                j = 0;
            format_string(briefing_text, 0xea, 0, flag, j, d, 0x9d7, i + 0x44a);
            cnt++;
            money += g_116a[i];
            if (d > 1)
                money += (int16_t)((d - 1) * (g_116a[i] / 5));
        }
    }
    lstrcat(briefing_text, g_09ee);
    lstrcat(briefing_text, "\r\n \r\n");
    LoadString(lang_module, 0x393, buf, 150);
    lstrcat(briefing_text, buf);
    lstrcat(briefing_text, g_09ee);
    lstrcat(briefing_text, "\r\n\r\n");
    if (sum2 == 0 && money > 0) {
        money /= 3;
        money = money < 100 ? 100 : money;
        if (smarts[main_ship].credit > 0)
            money = smarts[main_ship].credit > money ? money : smarts[main_ship].credit;
    }
    if (smarts[main_ship].credit + 100 < money && money != 0) {
        if (smarts[main_ship].weapon_count > 1) {
            money = 0;
            r = fn_16_71a2(main_ship, 1);
        } else
            money /= 2;
    }
    smarts[main_ship].credit -= money;
    format_ordinal(sum1, buf);
    format_string(briefing_text, 0x2d3, 0, (LPSTR)buf);
    if ((money != 0 || r < 0 || r > 27) && money != 0) {
        fixed_to_str((int16_t)money, 100, 2, buf);
        format_string(briefing_text, 0x2d5, 0, (LPSTR)buf);
    } else if (r > 0 && r <= 27)
        format_string(briefing_text, 0x2d6, 0, r + 0xba);
    else
        format_string(briefing_text, 0x276, 0, (g_a157[9] > 3 ? 3 : g_a157[9]) + 0x278);
    lstrcat(briefing_text, g_09ee);
    lstrcat(briefing_text, "\r\n\r\n");
    long_fixed_to_str(smarts[main_ship].credit, 100, 2, buf);
    format_string(briefing_text, 0x486, 0, (LPSTR)buf);
    lstrcat(briefing_text, "\r\n \r\n");
    if (money == 0 && (r <= 0 || r > 27)) {
        if (g_a157[9] < 4)
            LoadString(lang_module, 0x27c, buf, 150);
        else
            LoadString(lang_module, 0x27d, buf, 150);
    } else
        LoadString(lang_module, 0x394, buf, 150);
    lstrcat(briefing_text, buf);
    lstrcat(briefing_text, g_09f2);
    lstrcat(briefing_text, player_name);
    lstrcat(briefing_text, g_09ee);
    if (sum2) {
        LoadString(lang_module, rand() % 4 + 0x35c, buf, 150);
        lstrcat(briefing_text, buf);
    }
    for (i = 0; i < 10; i++)
        g_a157[i] = g_a14d[i];
    change_case(briefing_text, 1);
    fn_15_1584(1);
}

/* WM_INITDIALOG handler of dialog 16:4104 [inferred]. */
/* 16:51d6 */
void fn_16_51d6(HWND hDlg)
{
    char buf[120];
    int16_t w;
    int16_t h;
    int16_t y;
    RECT rc;

    g_9532 = hDlg;
    GetWindowRect(hDlg, &rc);
    w = rc.right - rc.left;
    h = rc.bottom - rc.top;
    y = GetSystemMetrics(SM_CYSCREEN) / 2 - h / 2 - 150;
    if (y < 50)
        y = 50;
    MoveWindow(hDlg, GetSystemMetrics(SM_CXSCREEN) / 2 - w / 2, y, w, h, TRUE);
    SendMessage(GetDlgItem(hDlg, 0x65), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x66), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x67), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x68), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6b), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6c), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6d), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6e), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x70), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x71), WM_SETFONT, arial_font, 1L);
    g_9e57 = smarts[ambulance_ship].credit;
    g_9e55 = 0;
    fn_16_5820(hDlg);
    long_fixed_to_str(smarts[ambulance_ship].credit, 100, 2, buf);
    lstrcat(buf, " ");
    append_lang_string(0x30e3, buf);
    SetWindowText(GetDlgItem(hDlg, 0x6e), buf);
    fn_16_4bd8(hDlg);
    fn_16_43f2(hDlg);
    SetFocus(GetDlgItem(hDlg, 0x65));
    if (flow_interactive == 0 || g_9e5b == 0)
        PostMessage(hDlg, WM_COMMAND, 0x69, 0L);
}

/* 16:4bd8 */
void fn_16_4bd8(HWND hDlg)
{
    HWND hList;
    char buf2[60];
    char buf[60];
    int16_t i;
    int16_t v;
    int16_t kind;
    int16_t cnt;
    int16_t n;
    int16_t k;
    int16_t val;
    int16_t z;
    int16_t f2;
    int16_t f1;

    hList = GetDlgItem(hDlg, 0x65);
    SendMessage(hList, WM_SETREDRAW, 0, 0L);
    SendMessage(hList, 0x405, 0, (LPARAM)(LPSTR)"");
    if (g_9e5b == 0 && (g_11aa || registration_state != 3)) {
        load_lang_string(0x361, buf);
        fn_16_5762(hList, v = 600, 2, buf);
    } else {
        if (flow_interactive && (g_11aa || registration_state != 3)) {
            load_lang_string(0x361, buf);
            fn_16_5762(hList, v = 600, 0, buf);
        }
        i = v = 0;
        for (; i < 3; i++)
            v += 100 - smarts[main_ship].system_pct[i];
        if (flow_interactive || v > 100) {
            lstrcpy(buf, "");
            if (flow_interactive == 0)
                k = 2;
            else
                k = 1;
            if (g_9e57 < -350)
                k = 0;
            append_lang_string(0x9d4, buf);
            fn_16_5762(hList, v, k, buf);
        }
    }
    if (flow_interactive || ship_classes[smarts[main_ship].cls].fuel_max / 4 > smarts[main_ship].fuel) {
        v = (int16_t)(ship_classes[smarts[main_ship].cls].fuel_max - smarts[main_ship].fuel) / 7;
        format_string(buf2, 0x498, 1, 0);
        if (flow_interactive == 0)
            k = 2;
        else
            k = 1;
        fn_16_5762(hList, v, k, buf2);
    }
    if (g_9e57 > -350 && g_9e5b && flow_interactive) {
        if (smarts[main_ship].f_0e5 && (!smarts[main_ship].f_0ac || !smarts[main_ship].f_0ad))
            k = 1;
        else
            k = 0;
        i = 3;
        if (VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i] != -1)
            v = 100 - smarts[main_ship].system_pct[i];
        if (smarts[main_ship].has_shield) {
            kind = 5;
            v += 100 - smarts[main_ship].system_pct[i];
        } else if (smarts[main_ship].has_cloak) {
            kind = 4;
            v += 100 - smarts[main_ship].system_pct[i];
        } else
            kind = VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i];
        if ((flow_interactive || v > 50 || k) && kind != -1) {
            lstrcpy(buf, "");
            if (VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i] != -1) {
                append_lang_string(0x480, buf);
                if (kind == 5 || kind == 4)
                    lstrcat(buf, "\\");
            }
            if (kind == 5)
                append_lang_string(0x483, buf);
            else if (kind == 4)
                append_lang_string(0x484, buf);
            append_lang_string(0x481, buf);
            fn_16_5762(hList, v, 1, buf);
        }
    }
    if (smarts[main_ship].f_00a != 2) {
        format_string(buf2, 0x4a1, 1, 0);
        fn_16_5762(hList, v = 250, 0, buf2);
    }
    n = 0;
    for (i = 1; i <= smarts[main_ship].weapon_count; i++)
        if (smarts[main_ship].weapon[i] == 0x19 || smarts[main_ship].weapon[i] == 0x18)
            n++;
    if (n == 2) {
        load_lang_string(0x7b2, buf2);
        fn_16_5762(hList, v = 250, 0, buf2);
    }
    for (i = 0; i <= 5; i++) {
        if (VIEWP(signed char *, pilots[smarts[main_ship].pilot].gun_powerup, 0)[i] < 5
            && (i < 5 || ship_classes[smarts[main_ship].cls].f_28 != -1)) {
            v = (VIEWP(signed char *, pilots[smarts[main_ship].pilot].gun_powerup, 0)[i] + 4) * 100;
            if (i > 1)
                v -= 200;
            load_lang_string(0x7b1, buf2);
            append_lang_string(i + 0x7b5, buf2);
            fn_16_5762(hList, v, 0, buf2);
        }
    }
    for (i = 1; i < 27; i++) {
        if (g_11aa || weapon_types[i].f_3e == -1) {
            f1 = f2 = 0;
            k = 0;
            for (; k < smarts[main_ship].weapon_count; k++) {
                if (smarts[main_ship].weapon[k] == i) {
                    f1 = 1;
                    if (weapon_types[(int)smarts[main_ship].weapon[k]].f_12)
                        f2 = 1;
                    break;
                }
            }
            val = f1 ? (20 - smarts[main_ship].ammo[k]) * 10 : weapon_types[i].price;
            if (!f1 || f2) {
                lstrcpy(buf, "");
                if (f1)
                    append_lang_string(0x4a2, buf);
                append_lang_string(i + 0xba, buf);
                v = val;
                z = 0;
                if (!f1 || smarts[main_ship].f_00a == 2 || flow_interactive)
                    fn_16_5762(hList, v, z, buf);
            }
        }
    }
    SendMessage(hList, WM_SETREDRAW, 1, 0L);
    cnt = (int16_t)SendMessage(hList, 0x40c, 0, 0L);
    cnt = cnt > 6 ? 6 : cnt;
    SendMessage(hList, 0x406, 1, 0L);
}

/* WM_INITDIALOG handler of dialog 16:42a2 [inferred]. */
/* 16:541c */
void fn_16_541c(HWND hDlg)
{
    HWND hList;
    char buf[120];
    int16_t i;
    int16_t w;
    int16_t h;
    int16_t v;
    int16_t y;
    RECT rc;
    int16_t k;
    int16_t price;
    int16_t q;
    int16_t owned;
    int16_t found;

    g_959c = hDlg;
    GetWindowRect(hDlg, &rc);
    w = rc.right - rc.left;
    h = rc.bottom - rc.top;
    y = GetSystemMetrics(SM_CYSCREEN) / 2 - h / 2 - 150;
    if (y < 50)
        y = 50;
    MoveWindow(hDlg, GetSystemMetrics(SM_CXSCREEN) / 2 - w / 2, y, w, h, TRUE);
    SendMessage(GetDlgItem(hDlg, 0x65), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x66), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x67), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x68), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6b), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6c), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6d), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x6e), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x70), WM_SETFONT, arial_font, 1L);
    SendMessage(GetDlgItem(hDlg, 0x71), WM_SETFONT, arial_font, 1L);
    g_9e5d = 0;
    fn_16_5820(hDlg);
    long_fixed_to_str(smarts[ambulance_ship].credit, 100, 2, buf);
    lstrcat(buf, " ");
    append_lang_string(0x30e3, buf);
    SetWindowText(GetDlgItem(hDlg, 0x6e), buf);
    hList = GetDlgItem(hDlg, 0x65);
    SendMessage(hList, WM_SETREDRAW, 0, 0L);
    SendMessage(hList, 0x405, 0, (LPARAM)(LPSTR)"");
    for (i = 1; i < 27; i++) {
        if (g_9564[i] != 0)
            continue;
        k = found = owned = 0;
        for (; k < 10; k++) {
            if (smarts[main_ship].weapon[k] == i) {
                found = 1;
                if (weapon_types[i].f_12 != 0)
                    owned = 1;
                break;
            }
        }
        if (found && (price = weapon_types[i].price) != 0) {
            if (owned) {
                q = smarts[main_ship].ammo[k];
                price = (int16_t)(price * q) / 20;
            }
            lstrcpy(buf, "");
            append_lang_string(i + 0xba, buf);
            v = price = price < 250 ? 250 : price;
            fn_16_5762(hList, v, 1, buf);
        }
    }
    SendMessage(hList, WM_SETREDRAW, 1, 0L);
    SendMessage(hList, 0x406, 1, 0L);
    fn_16_43f2(hDlg);
    SetFocus(GetDlgItem(hDlg, 0x65));
}

/* OK handler of dialog 16:4104: marks which list entries are chosen [inferred]. */
/* 16:5b24 */
void fn_16_5b24(HWND hDlg)
{
    int16_t i;
    int16_t j;
    int16_t n;
    char buf1[50];
    char buf2[50];
    char buf3[50];
    DWORD t;

    if (flow_interactive == 0) {
        t = GetCurrentTime();
        while (GetCurrentTime() - t < 1500)
            { }
    }
    g_9563 = g_9541 = g_957f = g_953e = g_9540 = g_953f = 0;
    for (j = 1; j < 27; j++)
        g_9542[j] = 0;
    for (j = 0; j <= 5; j++)
        g_955d[j] = 0;
    n = (int16_t)SendMessage(GetDlgItem(hDlg, 0x66), 0x40c, 0, 0L);
    for (i = 0; i < n; i++) {
        SendMessage(GetDlgItem(hDlg, 0x66), 0x40a, i, (LPARAM)(LPSTR)buf1);
        load_lang_string(0x9d4, buf2);
        if (str_ends_with(buf1, buf2)) {
            g_953e = 1;
            continue;
        }
        format_string(buf2, 0x498, 1, 0);
        if (str_ends_with(buf1, buf2)) {
            g_9540 = 1;
            continue;
        }
        load_lang_string(0x481, buf3);
        if (str_ends_with(buf1, buf3)) {
            g_953f = 1;
            continue;
        }
        format_string(buf3, 0x4a1, 1, 0);
        if (str_ends_with(buf1, buf3)) {
            g_9541 = 1;
            continue;
        }
        load_lang_string(0x7b2, buf3);
        if (str_ends_with(buf1, buf3)) {
            g_957f = 1;
            continue;
        }
        load_lang_string(0x904, buf3);
        if (str_ends_with(buf1, buf3)) {
            g_9563 = 1;
            continue;
        }
        for (j = 0; j <= 5; j++) {
            load_lang_string(0x7b1, buf2);
            append_lang_string(j + 0x7b5, buf2);
            if (str_ends_with(buf1, buf2)) {
                g_955d[j] = 1;
                break;
            }
        }
        for (j = 1; j < 27; j++) {
            load_lang_string(j + 0xba, buf2);
            if (str_ends_with(buf1, buf2)) {
                g_9542[j] = 1;
                break;
            }
        }
    }
    g_9532 = 0;
    EndDialog(hDlg, 1);
}

/* 16:08e4 */
void self_destruct_ship(int16_t unused, int16_t i)
{
    int16_t k;
    int16_t j;
    int16_t dy;
    int16_t dx;
    (void)unused;

    if (smarts[i].f_147 == 1 && subgame_active == 0)
        return;
    for (k = 0; k < 8; k++) {
        for (j = 0; j < 45; j++) {
            if (g_1e90[j].f_00 == -1) {
                if (k == 0)
                    g_1e90[j].f_0a = 5;
                else
                    g_1e90[j].f_0a = 1;
                g_1e90[j].f_00 = 1;
                g_1e90[j].f_10 = now_ms + (int16_t)(k * 20);
                g_1e90[j].f_02 = 10;
                g_1e90[j].f_06 = ship_type;
                g_1e90[j].f_08 = i;
                if (k == 0) {
                    dy = 16;
                    dx = 16;
                } else {
                    dx = rand() % 60 - 12;
                    dy = rand() % 60 - 12;
                }
                g_5170[j].x = object_records[ship_type][i].screen_pos.x + dx;
                g_5170[j].y = object_records[ship_type][i].screen_pos.y + dy;
                g_5224[j].x = object_records[ship_type][i].pos.x + 128;
                g_5224[j].y = object_records[ship_type][i].pos.y + 128;
                g_9430++;
                break;
            }
        }
    }
    smarts[i].f_0e2 = 1;
    object_records[ship_type][i].f_26 = 1;
    smarts[i].f_084 = now_ms + 6000;
    fn_13_4710(i);
    smarts[i].flag = 0;
    if (g_9320 == 7) {
        dx = 1;
        for (k = 0; k <= last_smart; k++) {
            if (k != main_ship && smarts[k].flag != 0 && object_records[14][k].f_18 == 0)
                dx = 0;
        }
        if (i == main_ship)
            dx = 1;
        if (dx)
            g_6670[0].f_1a = -1;
    }
    play_sound_at(0x45, ship_type, i, 1);
    if (i == main_ship) {
        if (flow_interactive) {
            g_1e84 = now_ms + 8000;
        } else {
            g_1e84 = 0;
            g_1e80 = now_ms + 8000;
            g_95a8 = 1;
        }
        g_5078 = flow_interactive == 0 ? g_5078 / 2 : g_5078 * 4 / 5;
        if (flow_interactive == 0 && g_951a == 0)
            switch_main_ship();
    }
    if (subgame_active == 0)
        fn_13_498e(i, 1);
}

/* Types the ambulance line (DS:6db8) into the demon host window [inferred]. */
/* 16:2e3c */
void fn_16_2e3c(int16_t a, int16_t b)
{
    HFONT oldfont;
    HFONT hfont;
    DWORD oldtext;
    DWORD oldbk;
    DWORD ext;
    int16_t i;
    int16_t n;
    int16_t h;
    RECT rc;
    RECT rc2;
    char word[80];
    int16_t wrap;
    int16_t margin;
    int16_t j;
    int16_t len;
    int16_t w;

    if (LO16(view_size) < 700)
        h = 12;
    else if (LO16(view_size) < 860)
        h = 13;
    else
        h = 14;
    n = 4;
    if (a) {
        fn_15_84b0(g_6e14.x / 2 + g_6e18.x + g_3d48 + 3, g_6e14.y / 2 + g_6e18.y + g_3d4a + 3);
        g_1c5c = 0;
        g_1c5e = 0;
        g_1c54.x = g_6e18.x + g_3d48 + 8;
        g_1c54.y = g_6e18.y + g_3d4a + 7;
        g_1c60 = now_ms + 500;
        return;
    }
    if (g_1c60 > now_ms)
        return;
    g_1c60 = now_ms + 40;
    SelectClipRgn(main_dc, g_9534[0]);
    hfont = CreateFont(h - 1, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0x22, g_06b0);
    oldfont = SelectObject(main_dc, hfont);
    oldbk = SetBkColor(main_dc, RGB(0, 0, 0));
    SetBkMode(main_dc, TRANSPARENT);
    SetTextAlign(main_dc, 0);
    oldtext = SetTextColor(main_dc, RGB(0, 255, 0));
    for (i = 0; i < n; i++) {
        wrap = 0;
        if (ambulance_line[g_1c5c] == ' ') {
            SetRect(&rc, g_6e18.x + g_3d48 + 6, g_6e18.y + g_3d4a + 7,
                    g_6e18.x + g_6e14.x + g_3d48 + 3, g_6e18.y + g_6e14.y + g_3d4a + 3);
            len = 0;
            j = g_1c5c;
            do {
                j++;
                word[++len] = ambulance_line[j];
            } while (ambulance_line[j] != 0 && ambulance_line[j] != ' ' && ambulance_line[j] != 13);
            word[len + 1] = 0;
            w = LOWORD(GetTextExtent(main_dc, word, len)) + g_1c54.x;
            if (len > 5)
                margin = 9;
            else
                margin = 22;
            if ((int16_t)(rc.right - margin) < w)
                wrap = 1;
        }
        if (ambulance_line[g_1c5c] == 0 || wrap) {
            g_1c54.x = g_6e18.x + g_3d48 + 8;
            if (ambulance_line[g_1c5c] == 0) {
                g_914a++;
                g_1c5c = 0;
            }
            g_1c5e++;
            if ((int16_t)(g_6e18.y + g_6e14.y + g_3d4a - 13) <= g_1c54.y) {
                SetRect(&rc, g_6e18.x + g_3d48 + 6, g_6e18.y + g_3d4a + 7,
                        g_6e18.x + g_6e14.x + g_3d48 + 3, g_6e18.y + g_6e14.y + g_3d4a + 3);
                for (w = 0; w < 12; w++)
                    ScrollDC(main_dc, 0, -1, &rc, &rc, 0, &rc2);
                g_1c58.y -= 12;
            } else
                g_1c54.y += 12;
            break;
        }
        if (g_1c5e || g_1c5c)
            PatBlt(main_dc, g_1c58.x + 2, g_1c58.y, 6, 10, BLACKNESS);
        if (!g_1c5c && b) {
            g_1c5e++;
            if (g_1c5e >= 9) {
                SetRect(&rc, g_6e18.x + g_3d48 + 7, g_6e18.y + g_3d4a + 7,
                        g_6e18.x + g_6e14.x + g_3d48 + 3, g_6e18.y + g_6e14.y + g_3d4a + 3);
                for (len = 0; len < 12; len++)
                    ScrollDC(main_dc, 0, -1, &rc, &rc, 0, &rc2);
                g_1c58.y -= 12;
            } else
                g_1c54.y += 12;
        }
        TextOut(main_dc, g_1c54.x, g_1c54.y, ambulance_line + g_1c5c, 1);
        ext = GetTextExtent(main_dc, ambulance_line + g_1c5c, 1);
        g_1c54.x += LOWORD(ext);
        w = SelectObject(main_dc, CreateSolidBrush(RGB(0x80, 0xff, 0)));
        PatBlt(main_dc, g_1c54.x + 2, g_1c54.y, 6, 10, PATCOPY);
        DeleteObject(SelectObject(main_dc, w));
        g_1c58 = g_1c54;
        g_1c5c++;
        play_sound_at(0x2b, 0, 0, 0);
    }
    SetBkColor(main_dc, oldbk);
    SetTextColor(main_dc, oldtext);
    SelectObject(main_dc, oldfont);
    if (hfont) {
        DeleteObject(hfont);
        hfont = 0;
    }
}
