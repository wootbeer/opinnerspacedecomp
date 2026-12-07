/* INSPACE.EXE segment 3 (selector 1010). */
#include "game.h"

/* 0xad-byte records; lowest field seen at DS:96ea [inferred]. */

/* 3:0000 */
int16_t fn_03_0000(int16_t type, int16_t n)
{

    if (type < 0 || n < 0 || type > ship_type)
        return 0;
    if (object_counts[type] <= n)
        return 0;
    if (type == 0xe && n != main_ship
        && (object_records[type][n].f_18 == 0 || smarts[n].f_147 != 0))
        return 1;
    if (object_records[type][n].f_18 != 0)
        return 0;
    if (type == 0 || type == 7 || type == 1)
        return 1;
    if (type == 2 && (g_52ec[n].f_12 == 0xf
                      || (g_52ec[n].f_18.a == 0xe && g_52ec[n].f_18.b == main_ship)))
        return 1;
    if (type == 9 || type == 0xb)
        return 1;
    if (type == 8 && g_3d50[n].f_1c == 2 && g_3d50[n].f_0a > 0)
        return 1;
    if (fn_13_371c(type, n) != 2)
        return 0;
    return 1;
}

/* Sets the target (type, k) of object n; for the player's object also
 * builds the target description lines [inferred]. */
/* 3:00f4 */
void set_target(int16_t n, int16_t type, int16_t k)
{
    char tmp[30];
    char buf[40];

    LO16(smarts[n].target) = type;
    HI16(smarts[n].target) = k;
    if (n != main_ship)
        return;
    g_6e38[0].f_1a.b = type;
    g_6e38[0].f_1a.a = k;
    if (!fn_03_0000(type, k) && !fn_13_371c(type, k)) {
        g_9498++;
        return;
    }
    lstrcpy(g_960a, "");
    lstrcpy(g_9628, "");
    if (type == -1) {
        LoadString(lang_module, 0x89d, g_9628, 40);
        LoadString(lang_module, 0x89e, g_8718, 40);
        if (info_window_210)
            PostMessage(info_window_210, WM_PAINT, 0, 0L);
        return;
    }
    lstrcpy(g_960a, "");
    lstrcpy(g_9628, "");
    if (type == 14) {
        object_name(0, type, k, buf, 0);
        if (in_demons_gate)
            LoadString(lang_module, 0x89f, g_960a, 40);
        else if (ship_classes[smarts[main_ship].cls].team
                 == ship_classes[smarts[k].cls].team)
            LoadString(lang_module, 0x142, g_960a, 40);
        else
            get_team_name(ship_classes[smarts[k].cls].team, g_960a);
        get_pilot_name(k, g_9628);
    } else if (type == 0) {
        lstrcpy(g_9628, g_57a8[k].f_0c);
        object_name(0, type, k, buf, 0);
        if (object_records[0][k].f_53 == 2) {
            LoadString(lang_module, 0x8a0, tmp, 40);
            lstrcat(buf, tmp);
        } else if (object_records[0][k].f_53 == 0) {
            LoadString(lang_module, 0x8a1, tmp, 40);
            lstrcat(buf, tmp);
        }
    } else if (type == 1) {
        lstrcpy(g_9628, g_57a8[g_6038[k]].f_0c);
        object_name(0, type, k, buf, 0);
    } else if (type == 2) {
        object_name(0, type, k, buf, 0);
        LoadString(lang_module, 0x8a2, tmp, 40);
        lstrcat(buf, tmp);
        if (g_52ec[k].f_18.a == 0) {
            LoadString(lang_module, 0x98, g_960a, 40);
            g_960a[lstrlen(g_960a) - 2] = 0;
            int_to_str(g_52ec[k].f_18.b, tmp);
            lstrcat(g_960a, tmp);
        } else
            lstrcpy(g_960a, ship_classes[smarts[g_52ec[k].f_18.b].cls].name);
    } else if (type == 7) {
        object_name(0, type, k, buf, 0);
        LoadString(lang_module, 0x8a3, buf, 40);
        LoadString(lang_module, 0x8a4, g_960a, 40);
    } else if (type == 9 || type == 11
               || (type == 8 && g_3d50[k].f_1c == 2 && g_3d50[k].f_0a > 0)
               || fn_13_371c(type, k))
        object_name(0, type, k, buf, 0);
    lstrcpy(g_8718, buf);
    if (info_window_210)
        PostMessage(info_window_210, WM_PAINT, 0, 0L);
    fn_07_65aa(type, k);
}

/* 3:062e */
void fn_03_062e(int16_t a, int16_t b, int16_t c, int16_t d)
{
    if (a) {
        g_6e38[2].f_1a.b = c;
        g_6e38[2].f_1a.a = d;
    } else
        set_target(b, c, d);
}

/* 3:065e */
int16_t fn_03_065e(int16_t a, int16_t b, int16_t c)
{
    if (!fn_03_0000(a, b))
        return 0;
    if (a == 0xe && b == main_ship)
        return 0;
    switch (c) {
    case 1:
        if (a != 0xe)
            return 0;
        goto yes;
    case 4:
        if (a != 2)
            return 0;
        goto yes;
    case 5:
        if (a != 9)
            return 0;
        goto yes;
    case 3:
        if (a == 8 && g_3d50[b].f_1c == 2 && g_3d50[b].f_0a > 0)
            return 1;
        return 0;
    case 0:
    yes:
        return 1;
    /* fall through */
    case 2:
        if (a == 0)
            goto yes;
        if (a != 0xb)
            return 0;
        goto yes;
    default:
        goto yes;
    }
    return 0;
}

/* Builds the message lines for event kind about target (type, k) of the
 * player's object n [inferred]. */
/* 3:06ec */
void show_ship_message(int16_t n, int16_t type, int16_t k, int16_t kind)
{
    char buf[50];
    int16_t i;
    int16_t t;
    int16_t a;
    int16_t b;
    int16_t c;
    int16_t tt = 0;
    int16_t tn = 0;
    int16_t s54;
    int16_t s52;

    if (n != main_ship)
        return;
    if (type == 0xe && k == main_ship)
        return;
    if (kind == 0xb7 && (smarts[k].goal.a == 0xc || smarts[k].f_006 == 0xc))
        return;
    g_6e38[1].f_1a.a = k;
    g_6e38[1].f_1a.b = type;
    if (type == 0xe) {
        tt = smarts[k].f_054;
        tn = smarts[k].f_056;
    }
    s54 = g_6e38[0].f_1a.b;
    s52 = g_6e38[0].f_1a.a;
    if (info_mode != 3)
        set_info_mode(3);
    if (info_window_210)
        fn_11_3e6e();
    if (type == -1) {
        LoadString(lang_module, 0x8a5, message_sender, 40);
        lstrcpy(message_line1, "");
        lstrcpy(message_line2, "");
        message_end_ms = now_ms + 3000;
        g_9608 = 0;
        return;
    }
    if (type != 0xe && type != 7 && type != 2)
        return;
    object_name(0, type, k, message_sender, 0);
    t = k;
    if (race_mode) {
        if (type == 7)
            message_end_ms = now_ms + 2500;
        else
            message_end_ms = now_ms + 5000;
    } else
        message_end_ms = now_ms + 7000;
    g_9608 = 0;
    g_1cb2 = k;
    g_1cb0 = kind;
    switch (kind) {
    case 1:
        message_end_ms = now_ms + 9000;
        switch (smarts[t].f_052) {
        case 1:
            play_sound(0x37);
            format_string(message_text, 0x125, 2);
            break;
        case 5:
            play_sound(0x6d);
            format_string(message_text, 0x127, 2, tt, tn, 5, tt == 0xe && tn == main_ship);
            break;
        case 2:
        case 3:
            play_sound(0x6c);
            if (smarts[t].f_054 == 9) {
                if (attitude_to(t, main_ship) > -50)
                    format_string(message_text, 0x57a, 2);
                else
                    format_string(message_text, 0x57b, 2);
            } else
                format_string(message_text, 0x128, 2, tt, tn, 5, tt == 0xe && tn == main_ship);
            break;
        case 4:
            play_sound(0x6c);
            format_string(message_text, 0x129, 2, tt, tn, 5, tt == 0xe && tn == main_ship);
            break;
        case 7:
            format_string(message_text, 0x16f, 2);
            break;
        case 9:
            format_string(message_text, 0x185, 1, tt, tn, 5);
            break;
        case 12:
            format_string(message_text, 0x1bc, 2);
            break;
        case 13:
            if (smarts[t].f_056 == t) {
                play_sound(0x44);
                format_string(message_text, 0x1c2, 2);
            } else
                format_string(message_text, 0x2a9, 2);
            break;
        case 10:
            play_sound(0x36);
            format_string(message_text, 0x1aa, 2);
            break;
        }
        break;
    case 2:
    case 52:
        message_end_ms = 0;
        g_9608 = 1;
        if (kind == 2) {
            a = smarts[n].f_052;
            b = smarts[n].f_054;
            c = smarts[n].f_056;
        } else {
            a = g_964e;
            b = g_9650;
            c = g_9652;
        }
        switch (a) {
        case 2:
        case 3:
        case 4:
            if (b == 0xe && smarts[c].goal.a == 0xe && smarts[c].goal.b == t
                && smarts[c].f_038 == 1)
                play_sound(0x34);
            else
                play_sound(0x40);
            if (smarts[n].f_054 == 9)
                format_string(message_text, 0xbcb, 2);
            else
                format_string(message_text, 0x12e, 2, b, c, 5);
            break;
        case 5:
            play_sound(0x34);
            format_string(message_text, 0x12f, 2, b, c, 5);
            break;
        case 1:
            play_sound(0x34);
            format_string(message_text, 0xbcc, 2, (LPSTR)player_name);
            break;
        case 9:
            format_string(message_text, 0x184, 2, b, c, 5);
            break;
        case 10:
            format_string(message_text, 0x1ac, 2);
            break;
        case 12:
            format_string(message_text, 0x1ba, 2);
            break;
        }
        break;
    case 19:
        switch (smarts[t].f_052) {
        case 1:
            play_sound(0x44);
            format_string(message_text, 0x156, 2);
            break;
        case 2:
        case 3:
        case 4:
            play_sound(0x44);
            format_string(message_text, 0x158, 2, tt, tn, 5);
            break;
        case 5:
            play_sound(0x44);
            format_string(message_text, 0x159, 2, tt, tn, 0);
            break;
        case 6:
            play_sound(0x6b);
            format_string(message_text, 0x159, 2, tt, tn, 5);
            break;
        case 9:
            format_string(message_text, 0x183, 2, tt, tn, 5);
            break;
        case 10:
            format_string(message_text, 0x1a8, 2);
            break;
        case 12:
            format_string(message_text, 0x1be, 2);
            break;
        }
        break;
    case 3:
        switch (smarts[n].f_052) {
        case 1:
            play_sound(0x3b);
            format_string(message_text, 0x12c, 2, (LPSTR)player_name);
            break;
        case 2:
        case 3:
        case 4:
            play_sound(0x3b);
            format_string(message_text, 0x186, 2, (LPSTR)player_name);
            break;
        case 9:
            play_sound(0x66);
            format_string(message_text, 0x198, 2, tt, tn, 5);
            break;
        }
        break;
    case 4:
        format_string(message_text, 0x148, 2, s54, s52, 5);
        break;
    case 100:
        format_string(message_text, 0x148, 2, (LPSTR)player_name);
        break;
    case 24:
        play_sound(0x3c);
        format_string(message_text, 0x173, 2);
        break;
    case 5:
        format_string(message_text, 0x14b, 2, s54, s52, 5);
        break;
    case 6:
        format_string(message_text, 0x149, 2);
        break;
    case 14:
        format_string(message_text, 0x14c, 2, (LPSTR)player_name);
        break;
    case 15:
        format_string(message_text, 0x14e, 2, 0x14e);
        break;
    case 20:
        format_string(message_text, 0x14e, 2, s54, s52, 2);
        break;
    case 16:
        play_sound(0x3c);
        format_string(message_text, 0x154, 2);
        break;
    case 17:
        format_string(message_text, 0x150, 2, player_name);   /* near pointer (sic) */
        break;
    case 18:
        format_string(message_text, 0x152, 2);
        break;
    case 22:
        play_sound(0x3f);
        format_string(message_text, 0x164, 2);
        break;
    case 21:
        play_sound(0x3f);
        format_string(message_text, 0x166, 2);
        break;
    case 23:
        format_string(message_text, 0x168, 2, smarts[main_ship].f_006, smarts[main_ship].f_008, 5);
        break;
    case 7:
        play_sound(0x33);
        format_string(message_text, 0x6e, 2, (LPSTR)player_name);
        break;
    case 132:
        play_sound(0x2c);
        format_string(message_text, 0x470, 2);
        break;
    case 8:
        play_sound(0x2c);
        format_string(message_text, 0x15c, 2);
        break;
    case 9:
        play_sound(0x2c);
        format_string(message_text, 0x79, 2);
        break;
    case 13:
        if (g_1cb4 < now_ms) {
            g_1cb4 = now_ms + 4000;
            play_sound(0x67);
        }
        format_string(message_text, 0x15e, 2, (LPSTR)player_name);
        break;
    case 10:
    case 11:
    case 12:
        play_sound(0x6e);
        if (kind == 10)
            play_sound(0x2d);
        else
            play_sound(0x2c);
        format_string(message_text, 0x86, 2, kind + 0x75, kind == 10, 0x207, 0x87,
                   LO16(view_size) > 700);
        break;
    case 82:
    case 83:
        format_string(message_text, 0x205, 2, kind + 0x2e);
        break;
    case 84:
        format_string(message_text, 0x8a, 2, (LPSTR)player_name);
        break;
    case 31:
        format_string(message_text, 0x181, 2);
        break;
    case 25:
        play_sound(0x3f);
        format_string(message_text, 0x175, 2);
        break;
    case 26:
        format_string(message_text, 0x177, 2);
        break;
    case 30:
        format_string(message_text, 0x17d, 2, 0xe, main_ship, 0);
        break;
    case 29:
        play_sound(0x3f);
        format_string(message_text, 0x17b, 2);
        break;
    case 27:
        format_string(message_text, 0x17f, 2);
        break;
    case 28:
        format_string(message_text, 0x179, 2);
        break;
    case 32:
        format_string(message_text, 0x188, 2, tt, tn, 5);
        break;
    case 33:
        format_string(message_text, 0x18a, 2, tt, tn, 5);
        break;
    case 34:
        format_string(message_text, 0x18c, 2, tt, tn, 5);
        break;
    case 85:
        if (g_9602 == 0) {
            fixed_to_str(g_9604, 100, 2, buf);
            format_string(message_text, 0x23e, 2, (LPSTR)buf);
        } else
            format_string(message_text, 0x23f, 2, g_9602, 0x9e2);
        break;
    case 86:
        fixed_to_str(g_9604, 100, 2, buf);
        format_string(message_text, 0x2a8, 2, (LPSTR)buf);
        break;
    case 181:
        format_string(message_text, 0x798, 2);
        break;
    case 35:
        play_sound(0x3c);
        format_string(message_text, 0x18e, 2, s54, s52, 5);
        break;
    case 36:
        play_sound(0x3c);
        format_string(message_text, 0x190, 2, s54, s52, 2);
        break;
    case 37:
        play_sound(0x3c);
        format_string(message_text, 0x191, 2, s54, s52, 2);
        break;
    case 113:
        format_string(message_text, 0x429, 2);
        break;
    case 38:
        play_sound(0x3c);
        format_string(message_text, 0x194, 2);
        break;
    case 39:
        format_string(message_text, 0x196, 2);
        break;
    case 48:
        format_string(message_text, 0x199, 2);
        break;
    case 41:
    case 42:
    case 43:
        format_string(message_text, kind + 0x172, 2);
        break;
    case 45:
        format_string(message_text, kind + 0x171, 2);
        break;
    case 51:
        format_string(message_text, 0x1b2, 2, s54, s52, 5);
        break;
    case 50:
        format_string(message_text, 0x1ae, 2);
        break;
    case 49:
        format_string(message_text, 0x1b0, 2);
        break;
    case 71:
        format_string(message_text, 0x28a, 2);
        break;
    case 55:
        format_string(message_text, 0x1b8, 2);
        break;
    case 54:
        format_string(message_text, 0x1b4, 2);
        break;
    case 53:
        format_string(message_text, 0x1b6, 2);
        break;
    case 56:
        format_string(message_text, 0x1c0, 2);
        break;
    case 57:
        format_string(message_text, 0x1c4, 2);
        break;
    case 64:
        format_string(message_text, 0x22b, 2);
        break;
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 65:
    case 66:
    case 67:
    case 68:
    case 87:
    case 88:
        switch (rand() % 4) {
        case 0:
            play_sound(0x3d);
            break;
        case 1:
            play_sound(0x3e);
            break;
        case 2:
            play_sound(0x3f);
            break;
        }
        format_string(message_text, kind + 0x1eb, 2);
        break;
    case 92:
        format_string(message_text, 0x3b6, 2);
        break;
    case 69:
        format_string(message_text, 0x23a, 2);
        break;
    case 192:
        format_string(message_text, 0x3c4, 2);
        break;
    case 70:
        format_string(message_text, 0x23c, 2);
        break;
    case 93:
        format_string(message_text, 0x3c0, 2);
        break;
    case 101:
        format_string(message_text, 0x3c1, 2);
        break;
    case 134:
        format_string(message_text, 0x3c2, 2);
        break;
    case 185:
        format_string(message_text, 0x3c3, 2);
        break;
    case 135:
        format_string(message_text, 0x58f, 2);
        break;
    case 72:
        play_sound(0x67);
        format_string(message_text, 0x28c, 2);
        break;
    case 73:
        format_string(message_text, 0x28e, 2, smarts[k].goal.a, smarts[k].goal.b, 0);
        break;
    case 74:
        format_string(message_text, 0x28f, 2);
        break;
    case 75:
        format_string(message_text, 0x291, 2);
        break;
    case 76:
        format_string(message_text, 0x293, 2);
        break;
    case 77:
        format_string(message_text, 0x295, 2);
        break;
    case 78:
        format_string(message_text, 0x297, 2);
        break;
    case 81:
        play_sound(0x3b);
        format_string(message_text, 0x299, 2);
        break;
    case 79:
        play_sound(0x3b);
        split_in_two_lines(g_8d38, message_line1, message_line2);
        break;
    case 80:
        play_sound(0x3f);
        split_in_two_lines(g_8d38, message_line1, message_line2);
        break;
    case 89:
        play_sound(0x36);
        format_string(message_text, 0x2ab, 2);
        break;
    case 90:
        play_sound(0x3c);
        format_string(message_text, 0x2ad, 2);
        break;
    case 91:
        format_string(message_text, 0x2af, 2, 4, 0x2b0, (LPSTR)player_name);
        break;
    case 112:
        format_string(message_text, 0x428, 2, 4, 0x2b0, (LPSTR)player_name);
        break;
    case 94:
        format_string(message_text, 0x2b4, 2, 4, 0x2b0, (LPSTR)player_name);
        break;
    case 99:
        format_string(message_text, 0x422, 2);
        break;
    case 95:
        format_string(message_text, 0x41a, 2);
        break;
    case 137:
        format_string(message_text, 0x591, 2);
        break;
    case 96:
        format_string(message_text, 0x41c, 2, 0xe, smarts[k].f_008, 5);
        break;
    case 97:
        format_string(message_text, 0x41e, 2, 0xe, smarts[k].f_008, 5);
        break;
    case 98:
        format_string(message_text, 0x41e, 2, smarts[k].f_006, smarts[k].f_008, 2);
        break;
    case 102:
        format_string(message_text, 0x2b5, 2, smarts[k].goal.a, smarts[k].goal.b, 5);
        break;
    case 103:
        play_sound(0x3f);
        format_string(message_text, 0x2b7, 2);
        break;
    case 182:
        format_string(message_text, 0x25b, 2);
        break;
    case 104:
        play_sound(0x2c);
        format_string(message_text, 0x2b9, 2);
        break;
    case 106:
        play_sound(0x37);
        format_string(message_text, 0x2bf, 2);
        break;
    case 105:
        play_sound(0x2c);
        format_string(message_text, 0x2bb, 2);
        break;
    case 108:
        format_string(message_text, 0x2c1, 2);
        break;
    case 107:
        play_sound(0x30);
        format_string(message_text, 0x2bd, 2);
        break;
    case 110:
        play_sound(0x30);
        format_string(message_text, 0x2c3, 2);
        break;
    case 109:
        play_sound(0x2c);
        format_string(message_text, 0x2da, 2);
        break;
    case 111:
        get_team_name(ship_classes[smarts[k].cls].team, buf);
        format_string(message_text, 0x426, 2, (LPSTR)buf);
        break;
    case 115:
        play_sound(0x34);
        format_string(message_text, 0x579, 2);
        break;
    case 116:
        format_string(message_text, 0x580, 2);
        break;
    case 117:
        play_sound(0x3b);
        format_string(message_text, 0x581, 2);
        break;
    case 118:
        play_sound(0x3b);
        format_string(message_text, 0x582, 2);
        break;
    case 119:
        play_sound(0x3b);
        if (smarts[main_ship].goal.a == 0xe)
            format_string(message_text, 0x583, 2);
        else
            format_string(message_text, 0x584, 2);
        break;
    case 127:
        play_sound(0x3f);
        format_string(message_text, 0x588, 2);
        break;
    case 128:
        format_string(message_text, 0x589, 2);
        break;
    case 129:
        format_string(message_text, 0x58a, 2);
        break;
    case 130:
        format_string(message_text, 0x58b, 2);
        break;
    case 136:
        format_string(message_text, 0x590, 2);
        break;
    case 138:
        play_sound(0x44);
        format_string(message_text, 0x592, 2);
        break;
    case 141:
        play_sound(0x3c);
        format_string(message_text, 0x73c, 2,
                   (int16_t)((smarts[k].f_098 - now_ms) / 1000));
        break;
    case 139:
        format_string(message_text, 0x73a, 2, 4, 0, 0);
        break;
    case 140: case 142: case 143: case 144: case 145: case 146: case 147:
    case 148: case 149: case 150: case 151: case 152: case 153: case 154:
    case 155: case 156: case 157: case 158: case 159: case 160: case 161:
    case 162: case 163:
        format_string(message_text, kind + 0x6af, 2);
        break;
    case 164:
        play_sound(0x30);
        format_string(message_text, 0x593, 2);
        break;
    case 165: case 166: case 167: case 168: case 169: case 170: case 171:
    case 172: case 173:
        format_string(message_text, kind + 0x6c7, 2);
        break;
    case 175: case 176: case 177: case 178:
        format_string(message_text, kind + 0x6d1, 2);
        break;
    case 179:
        format_string(message_text, 0x784, 2, 4, 0, 0);
        break;
    case 174:
        format_string(message_text, 0x794, 2);
        break;
    case 180:
        format_string(message_text, 0x796, 2);
        break;
    case 186:
        format_string(message_text, 0x78a, 2);
        break;
    case 187:
        format_string(message_text, 0x78c, 2);
        break;
    case 188:
        format_string(message_text, 0x79c, 2, 4, 0, 2);
        break;
    case 189:
        format_string(message_text, 0x7d0, 2, tt, tn, 5);
        break;
    case 190:
        format_string(message_text, 0x7d5, 2);
        break;
    case 191:
        format_string(message_text, 0x7d2, 2);
        break;
    case 183:
        play_sound(0x36);
        format_string(message_text, 0x1aa, 2);
        break;
    case 184:
        format_string(message_text, 0x1aa, 2, (int16_t)smarts[k].f_148,
                   (int16_t)smarts[k].f_149, 5);
        break;
    }
    if (LO16(view_size) > 0x27b) {
        for (i = 0; i < lstrlen(message_line1); i++)
            if (message_line1[i] < '{' && message_line1[i] > '`')
                message_line1[i] -= 0x20;
        for (i = 0; i < lstrlen(message_line2); i++)
            if (message_line2[i] < '{' && message_line2[i] > '`')
                message_line2[i] -= 0x20;
    }
}

/* Writes the name of object (type, n) into buf, with an article chosen
 * by mode; a != 0 adds the pilot name and upper-cases it [inferred]. */
/* 3:1542 */
void object_name(int16_t a, int16_t type, int16_t n, LPSTR buf, int16_t mode)
{
    char num[40];
    char art[10];
    int16_t i;
    int16_t g;
    int16_t an;
    int16_t off;

    g = -1;
    off = an = 0;
    if (mode == 7) {
        off = 10000;
        mode = 5;
        g = 4;
    }
    if (mode == 5 && g_967a != 0)
        mode = 1;
    if (type == 14) {
        lstrcpy(buf, ship_classes[smarts[n].cls].name);
        if (mode == 5)
            mode = 1;
        if (LO8(ship_classes[smarts[n].cls].f_44) & 0x20)
            g = 0;
        else
            g = 2;
    } else if (type == 0) {
        if (mode == 2)
            mode = 5;
        LoadString(lang_module, 0x98, buf, 40);
        if (buf[lstrlen(buf) - 1] == 'M')
            g = 0;
        else if (buf[lstrlen(buf) - 1] == 'F')
            g = 2;
        else if (buf[lstrlen(buf) - 1] == 'N')
            g = 6;
        buf[lstrlen(buf) - 2] = 0;
        int_to_str(n, num);
        lstrcat(buf, num);
        if (a) {
            lstrcat(buf, " (");
            lstrcat(buf, g_57a8[n].f_0c);
            lstrcat(buf, ")");
        }
    } else if (type == 1)
        LoadString(lang_module, 0x37c, buf, 40);
    else if (type == 7)
        LoadString(lang_module, 0x15b, buf, 40);
    else if (type == 2) {
        if (mode == 1 || mode == 5)
            mode = 2;
        LoadString(lang_module, 0x9a, buf, 40);
    } else if (type == 9) {
        LoadString(lang_module, off + 0xaa, buf, 40);
        if (off == 0) {
            g = fn_03_1ae6(buf);
            if (mode == 1 || mode == 5)
                mode = 2;
        }
    } else if (fn_13_371c(type, n)) {
        LoadString(lang_module, 0x249, buf, 40);
        if (mode == 5)
            mode = 1;
    } else if (type == 3) {
        LoadString(lang_module, off + 0x99, buf, 40);
        if (off == 0) {
            g = fn_03_1ae6(buf);
            if (mode == 1 || mode == 5)
                mode = 2;
        }
    } else if (type == 4) {
        switch (meal) {
        case 0:
            LoadString(lang_module, 0x9b, buf, 40);
            break;
        case 1:
            LoadString(lang_module, 0xeb, buf, 40);
            break;
        case 2:
            LoadString(lang_module, 0xec, buf, 40);
            break;
        case 3:
            if (object_records[type][n].f_26 == 0)
                LoadString(lang_module, 0xed, buf, 40);
            else
                LoadString(lang_module, 0xee, buf, 40);
            break;
        case 4:
            if (object_records[type][n].f_26 == 0)
                LoadString(lang_module, 0xf1, buf, 40);
            else
                LoadString(lang_module, 0xf2, buf, 40);
            break;
        }
        g = fn_03_1ae6(buf);
    } else if (type == 8 && g_3d50[n].f_1c == 2) {
        LoadString(lang_module, g_4d90[g_3d50[n].f_30].f_12 + off, buf, 40);
        if (off == 0) {
            if (mode == 1 || mode == 5)
                mode = 2;
        }
    } else if (type == 8) {
        if (off == 0) {
            if (mode == 1 || mode == 5)
                mode = 2;
        }
        if (g_3d50[n].f_1c == 3)
            LoadString(lang_module, off + 0x16a, buf, 40);
        else if (g_3d50[n].f_1c == 1)
            LoadString(lang_module, off + 0x16b, buf, 40);
    } else if (type == 5) {
        if (mode == 1 || mode == 5)
            mode = 2;
        if (object_records[type][n].mass == 0x78)
            LoadString(lang_module, 0x1ec, buf, 40);
        else if (object_records[type][n].mass == 0xc8)
            LoadString(lang_module, 0x1ed, buf, 40);
    } else if (type == 6 && g_6670[n + 4].f_04.x > 0
               && weapon_types[g_6670[n + 4].f_04.x].name_id != -1) {
        LoadString(lang_module, weapon_types[g_6670[n + 4].f_04.x].name_id + 10000, buf, 40);
        if (mode == 1 || mode == 5)
            mode = 2;
    } else if (type == 11)
        LoadString(lang_module, 0x39e, buf, 40);
    else {
        LoadString(lang_module, 0xa9, buf, 40);
        int_to_str(type, num);
        lstrcat(buf, num);
    }
    switch (buf[0]) {
    case 'A': case 'E': case 'I': case 'O': case 'U':
    case 'a': case 'e': case 'i': case 'o': case 'u':
        an = 1;
    }
    if (g == -1)
        g = fn_03_1ae6(buf);
    if (mode == 1)
        LoadString(lang_module, an + g + 0xa8c, art, 40);
    else if (mode == 2)
        LoadString(lang_module, an + g + 0xaa0, art, 40);
    else if (mode == 6)
        LoadString(lang_module, an + g + 0xac8, art, 40);
    else if (mode == 3)
        LoadString(lang_module, an + g + 0xab4, art, 40);
    else
        art[0] = 0;
    if (a) {
        if (buf[lstrlen(buf) - 1] == ' ')
            buf[lstrlen(buf) - 1] = 0;
        for (i = 0; i < lstrlen(buf); i++)
            if (buf[i] < 0x7b && buf[i] > 0x60)
                buf[i] -= 0x20;
    }
    if (mode && art[0]) {
        for (i = lstrlen(buf); i >= 0; i--)
            buf[i + lstrlen(art)] = buf[i];
        for (i = 0; i < lstrlen(art); i++)
            buf[i] = art[i];
    }
}

/* 3:1ae6 */
int16_t fn_03_1ae6(LPSTR s)
{
    int16_t r;

    r = -1;
    if (s[lstrlen(s) - 1] == 'M')
        r = 0;
    else if (s[lstrlen(s) - 1] == 'F')
        r = 2;
    else if (s[lstrlen(s) - 1] == 'N')
        r = 6;
    else if (s[lstrlen(s) - 1] == 'P')
        r = 4;
    if (r != -1)
        s[lstrlen(s) - 2] = 0;
    else
        r = 6;
    return r;
}

/* 3:31d0 */
void fn_03_31d0(int16_t mode, LPSTR a, LPSTR b)
{
    int16_t i;

    if (b[0] == '.') {
        lstrcat(a, ".");
        for (i = 1; i < lstrlen(b); i++)
            b[i - 1] = b[i];
        b[lstrlen(b) - 1] = 0;
    }
    if (b[0] == 0 && a[lstrlen(a) - 1] != '.' && a[lstrlen(a) - 1] != '!')
        lstrcat(a, ".");
    switch (mode) {
    case 2:
        lstrcpy(message_text, a);
        lstrcat(message_text, " ");
        lstrcat(message_text, b);
        split_in_two_lines(message_text, message_line1, message_line2);
        break;
    case 3:
        change_case(a, 1);
        change_case(b, 1);
        lstrcpy(g_8694, a);
        lstrcpy(g_86d0, b);
        break;
    case 0:
    case 1:
        lstrcpy(g_8630, a);
        if (mode == 1) {
            lstrcat(g_8630, " ");
            lstrcat(g_8630, b);
        }
        break;
    }
}

/* 3:332e */
void fn_03_332e(int16_t a, int16_t b)
{
    char buf[40];

    lstrcpy(g_8630, player_name);
    lstrcat(g_8630, ": ");
    LoadString(lang_module, a, buf, 40);
    lstrcat(g_8630, buf);
    LoadString(lang_module, b, buf, 40);
    lstrcat(g_8630, buf);
    g_058c = 1;
    g_05c0 = now_ms + 1200;
}

/* 3:3498 */
void split_in_two_lines(LPSTR s, LPSTR a, LPSTR b)
{
    int16_t half;
    int16_t i;

    s[0x4e] = 0;
    half = lstrlen(s) / 2;
    for (i = 0; i < half; i++) {
        if (s[half + i] == ' ') {
            half += i + 1;
            break;
        }
        if (s[half - i] == ' ') {
            half += 1 - i;
            break;
        }
    }
    lstrcpy(a, s);
    if (i < half) {
        a[half] = 0;
        lstrcpy(b, s + half);
    } else
        b[0] = 0;
}

/* 3:33b4 */
void fn_03_33b4(int16_t id)
{
    char buf[40];

    switch (id) {
    case 2:
        if (smarts[main_ship].f_054 == 9)
            LoadString(lang_module, 0x578, buf, 40);
        else
            object_name(0, smarts[main_ship].f_054, smarts[main_ship].f_056, buf, 0);
        g_05c0 = now_ms + 1200;
        format_string(g_8630, 0x57c, g_058c = 1, (LPSTR)buf);
        break;
    case 1:
        format_string(g_8630, 0x57d, 1, (LPSTR)buf);
        g_058c = 1;
        g_05c0 = now_ms + 1200;
        break;
    case 3:
    case 9:
        format_string(g_8630, id, 1, smarts[main_ship].f_054, smarts[main_ship].f_056, 5);
        g_058c = 1;
        g_05c0 = now_ms + 1200;
        break;
    }
}

/* Pick a target for ship n's order [inferred]. */
/* 3:1b8a */
void fn_03_1b8a(int16_t a, int16_t n)
{
    int16_t target;
    int16_t t;
    int16_t kind;
    int16_t i;
    int16_t j;
    int16_t best;
    int16_t bestscore;
    int16_t score;

    target = t = -1;
    kind = LO16(smarts[n].target);
    if (a && kind != 2) {
        for (i = 0; i < object_live_counts[2]; i++) {
            if (g_52ec[i].f_18.a == 0xe && g_52ec[i].f_18.b == n
                && object_records[2][i].f_18 == 0) {
                kind = 2;
                t = i;
                break;
            }
        }
    }
    if (t == -1 && (kind == 0xe || kind == 2))
        t = HI16(smarts[n].target);
    if (t > -1)
        target = t;
    if (target == -1) {
        best = -1;
        j = bestscore = 0;
        for (; j <= last_smart; j++) {
            if (j == n)
                continue;
            score = attitude_to(j, n) + 0x3c;
            score += smarts[j].friend_attitude * 0x32;
            if (ship_classes[smarts[n].cls].team == ship_classes[smarts[j].cls].team)
                score += 300;
            if (g_6e38[1].f_1a.b == 0xe && j == g_6e38[1].f_1a.a)
                score += 100;
            if (score > bestscore) {
                best = j;
                bestscore = score;
            }
        }
        if (best >= 0)
            target = best;
    }
    if (target == -1)
        show_ship_message(n, 7, 0, 100);
    else {
        if (kind == 0xe)
            fn_03_1d0a(n, target, 2);
        else
            describe_defender_order_message(n, target, 2);
        show_ship_message(n, kind, target, 0x3a);
    }
}

/* Builds the two status lines about object o (its order and state) as seen
 * by object me and shows them with fn_03_31d0 [inferred]. */
/* 3:1d0a */
void fn_03_1d0a(int16_t me, int16_t o, int16_t mode)
{
    int16_t tt;
    int16_t tn;
    int16_t i;
    int16_t id;
    char name[40];
    char pre[40];
    char s1[60];
    char line1[60];
    char line2[60];
    int16_t sz;
    int16_t mood;
    int16_t cnt;                    /* also a found index and a loop counter */
    char tmp[40];               /* its first word also serves as a flag */

    tt = smarts[o].goal.a;
    tn = smarts[o].goal.b;
    if (tt != 0xe || tn != me || (o == main_ship && play_mode && flow_interactive))
        object_name(1, tt, tn, name, 5);
    else
        LoadString(lang_module, 0x1c8, name, 40);
    if (o != main_ship || !flow_interactive || help_window)
        LoadString(lang_module, 0x43b, pre, 40);
    else
        LoadString(lang_module, 0x43a, pre, 40);
    if (tt == 3)
        object_name(1, tt, tn, name, 0);
    lstrcpy(line1, pre);
    id = -1;
    if (o == ambulance_ship && g_9e49 >= 0 && g_9e49 < 9) {
        if (g_9e49 >= 6 || (g_1e88 == 0 && object_records[7]->f_18 != 0)) {
            LoadString(lang_module, 0x46e, s1, 40);
            LoadString(lang_module, 0x46f, line2, 40);
        } else if (smarts[o].f_147) {
            LoadString(lang_module, 0x442, s1, 40);
            LoadString(lang_module, 0x443, line2, 40);
        } else if ((int16_t)(smarts[o].system_pct[0] + smarts[o].system_pct[1] + smarts[o].system_pct[2]) < 100) {
            LoadString(lang_module, 0x1e8, s1, 40);
            if (me == 100)
                LoadString(lang_module, 0x460, line2, 40);
            else
                LoadString(lang_module, 0x1e9, line2, 40);
        } else {
            LoadString(lang_module, 0x46c, s1, 40);
            LoadString(lang_module, 0x46d, line2, 40);
        }
    } else if (g_9320 == 6 && ship_classes[smarts[o].cls].team != 7) {
        if (!g_9eb4)
            LoadString(lang_module, 0x43e, s1, 40);
        else if (g_9eb5)
            LoadString(lang_module, 0x440, s1, 40);
        else if (object_records[14][o].f_51)
            LoadString(lang_module, 0x43f, s1, 40);
        else if (o == main_ship) {
            LoadString(lang_module, 0x441, s1, 40);
            int_to_str(smarts[o].f_148, line2);
            lstrcat(s1, line2);
        } else {
            LoadString(lang_module, 0x43b, s1, 40);
            if (g_8e08[o] == 1000000L)
                LoadString(lang_module, 0x437, s1, 40);
            else if (g_8e08[o] == -50000L)
                LoadString(lang_module, 0x438, s1, 40);
            else if (g_8e08[o] == 50000L)
                LoadString(lang_module, 0x439, s1, 40);
            else {
                if (g_8e08[o] < 0) {
                    format_race_time(1, abs32(g_8e08[o]), line1);
                    lstrcat(s1, line1);
                    LoadString(lang_module, 0x43c, line1, 40);
                } else {
                    LoadString(lang_module, 0x43d, line1, 40);
                    lstrcat(s1, line1);
                    format_race_time(1, abs32(g_8e08[o]), line1);
                }
                lstrcat(s1, line1);
            }
            lstrcpy(line1, "");
            lstrcpy(line2, "");
            pre[0] = 0;
        }
        if (pre[0])
            line2[0] = 0;
    } else {
        switch (smarts[o].f_038) {
        case 1:
            format_string(s1, 0x1c9, 1, (LPSTR)name);
            if (!flow_interactive && smarts[o].f_0a4 + 14000 < now_ms
                && smarts[o].f_0a4 + 19000 > now_ms)
                id = 0x467;
            else if (!flow_interactive && smarts[o].f_0a4 + 19000 < now_ms
                     && (smarts[o].f_052 == 0
                         || (smarts[o].f_098 < now_ms && smarts[o].f_052 != 4
                            && smarts[o].f_052 != 1))) {
                id = 0x468;
                if (g_9320 == 7) {
                    for (i = 0; i <= last_smart; i++)
                        if (i != o && smarts[o].f_056 != i
                            && !object_records[14][i].f_18) {
                            smarts[o].f_056 = i;
                            smarts[o].f_0a4 = now_ms;
                            break;
                        }
                    if ((int16_t)(last_smart - i + 1) == 0) {
                        smarts[o].f_094 = 0;
                        smarts[o].f_052 = -1;
                        if (o != main_ship || !flow_interactive)
                            fn_04_0078(o);
                    }
                } else {
                    if (smarts[o].goal.a == 0xe) {
                        smarts[o].relations[smarts[o].goal.b] /= 2;
                        smarts[o].f_0c2[smarts[o].goal.b] = -1;
                    }
                    smarts[o].f_094 = 0;
                    smarts[o].f_052 = -1;
                    if (o != main_ship || !flow_interactive)
                        fn_04_0078(o);
                }
            } else if (smarts[o].f_146 == 0xd) {
                if (tn == me)
                    id = 0x1f0;
                else
                    id = 0x1f1;
            } else if ((smarts[o].f_052 >= 2 && smarts[o].f_052 <= 4
                       && (o != main_ship || !flow_interactive)) || g_9320 == 7) {
                if (smarts[o].f_058 == o) {
                    if (mode == 3 && smarts[o].f_054 == 0xe
                        && smarts[o].f_056 == main_ship) {
                        sz = mood = cnt = 0;
                        for (i = 0; i <= last_smart; i++)
                            if (i != me && !object_records[14][i].f_18
                                && smarts[i].f_054 == 0xe
                                && smarts[i].f_056 == me) {
                                sz += smarts[i].system_pct[0];
                                mood += smarts[i].f_13e[me];
                                cnt++;
                                if (i == o) {
                                    sz += smarts[i].system_pct[0];
                                    mood += smarts[i].f_13e[me];
                                    cnt++;
                                } else if (!smarts[i].flag)
                                    sz = -100;
                            }
                        if (cnt == 0)
                            cnt = 1;
                        sz /= cnt;
                        mood /= cnt;
                        if (g_9682 < 3 && g_9680 < 3)
                            id = 0x6c7;
                        else if (sz < 0) {
                            if (smarts[o].friend_attitude < 2)
                                id = 0x6c8;
                            else
                                id = 0x6ca;
                        } else if (!smarts[o].flag)
                            id = 0x6c9;
                        else if (!smarts[me].flag) {
                            if (me == g_8560[0].f_0a && g_8560[0].f_02 <= 0)
                                id = 0x6d1;
                            else if (smarts[o].enemy_attitude == 3)
                                id = 0x6d0;
                            else if (ship_classes[smarts[o].cls].team == 3)
                                id = 0x6cf;
                            else if (smarts[o].system_pct[0] > 0x41)
                                id = 0x6d2;
                            else if (!smarts[o].enemy_attitude)
                                id = 0x6d3;
                            else if (smarts[o].friend_attitude < 2)
                                id = 0x6cc;
                            else if (LO8(g_93b6) != -1)
                                id = 0x6cd;
                            else if (wave_number & 1)
                                id = 0x6cb;
                            else
                                id = 0x6ce;
                        } else if ((int16_t)(smarts[me].system_pct[0] * 3) / 4 < sz) {
                            if (LO16(g_8e04) > LO16(g_8e00)) {
                                if (mood > 2 && LO16(g_8e04) > 0x50) {
                                    if (smarts[o].enemy_attitude < 2)
                                        id = 0x6ae;
                                    else
                                        id = 0x6af;
                                } else if (LO16(g_8e00) > 0x78 && mood < -2
                                           && frame_count > 900) {
                                    id = 0x6b0;
                                } else if (smarts[o].enemy_attitude < 2)
                                    id = 0x6b1;
                                else
                                    id = 0x6b2;
                            } else if ((int16_t)(LO16(g_8e00) * 3) / 5 < LO16(g_8e04)) {
                                if (mood > 1) {
                                    if (smarts[o].enemy_attitude < 2)
                                        id = 0x6b3;
                                    else
                                        id = 0x6b4;
                                } else if (mood < -2)
                                    id = 0x6b5;
                                else if (smarts[o].enemy_attitude < 2)
                                    id = 0x6b7;
                                else
                                    id = 0x6b6;
                            } else if (smarts[me].system_pct[0] < sz)
                                id = 0x6b8;
                            else if (mood > 2) {
                                if (smarts[o].enemy_attitude < 2)
                                    id = 0x6b3;
                                else
                                    id = 0x6b4;
                            } else
                                id = 0x6b9;
                        } else if ((int16_t)(LO16(g_8e00) * 3) / 4 < LO16(g_8e04)
                                   && smarts[me].system_pct[0] / 2 < sz) {
                            if (mood > 1) {
                                if (smarts[o].enemy_attitude < 2)
                                    id = 0x6ba;
                                else
                                    id = 0x6b4;
                            } else if (mood < -2)
                                id = 0x6b5;
                            else if (smarts[o].enemy_attitude < 2)
                                id = 0x6bb;
                            else
                                id = 0x6bc;
                        } else if (LO16(g_8e00) / 3 > LO16(g_8e04)) {
                            if (smarts[o].enemy_attitude < 2)
                                id = 0x6bd;
                            else if (mood < -2 && sz < 0x23) {
                                if (smarts[o].enemy_attitude < 2)
                                    id = 0x6be;
                                else
                                    id = 0x6bf;
                            } else
                                id = 0x6c0;
                        } else if (mood > 1) {
                            if (smarts[o].enemy_attitude < 2)
                                id = 0x6c2;
                            else
                                id = 0x6c3;
                        } else if (mood < -2 && sz < 0x1e) {
                            if (smarts[o].enemy_attitude < 2)
                                id = 0x6c1;
                            else
                                id = 0x6bf;
                        } else
                            id = 0x6c4;
                    } else if (smarts[o].f_146 == 0x14) {
                        if (smarts[o].goal.a == 0xe && smarts[o].goal.b == me)
                            id = 0x6c5;
                        else
                            id = 0x6ab;
                    } else if (smarts[o].f_146 == 0x15) {
                        if (smarts[o].goal.a == 0xe && smarts[o].goal.b == me)
                            id = 0x6c6;
                        else
                            id = 0x6ac;
                    } else
                        id = 0x1ca;
                } else
                    format_string(line2, 0x1cb, 1, 0xe, smarts[o].f_058, name, 5); /* near name (sic) */
            } else if (smarts[o].f_052 == 1) {
                if (smarts[o].f_056 != me)
                    object_name(0, 0xe, smarts[o].f_056, name, 5);
                else
                    LoadString(lang_module, 0x1c8, name, 40);
                id = 0x28dc;
            } else if (smarts[o].f_146 == 1)
                id = 0x6a6;
            else if (smarts[o].f_146 == 2) {
                cnt = -1;
                for (i = 0; i <= last_smart; i++) {
                    if (object_records[14][i].f_18)
                        continue;
                    if (i == o)
                        continue;
                    if (smarts[i].goal.a == smarts[o].goal.a
                        && smarts[i].goal.b == smarts[o].goal.b
                        && smarts[i].f_038 == 1) {
                        cnt = i;
                        break;
                    }
                }
                if (cnt == -1)
                    id = 0x6a7;
                else
                    format_string(line2, 0x435, 1, 0xe, i, 5, tt == 0xe,
                               tn == me, 0x1cf, 0x1c8, tt != 0xe);
            } else if (tt == 2)
                id = 0x1cd;
            else if (smarts[o].f_052 == 0x17)
                id = 0x1ef;
            else if (smarts[o].f_146 == 0xa)
                id = 0x6a8;
            else if (smarts[o].f_146 == 0xf)
                id = 0x6a9;
            else if (smarts[o].f_146 == 0x10)
                id = 0x6aa;
            else if (tt == 0xe) {
                if (smarts[o].f_0ee[tn] != 0 && smarts[o].f_0ee[tn] <= 5) {
                    switch (smarts[o].f_0ee[tn]) {
                    case 1:
                        id = 0x462;
                        break;
                    case 2:
                        id = 0x463;
                        break;
                    case 3:
                        id = 0x464;
                        break;
                    case 4:
                        id = 0x465;
                        break;
                    case 5:
                        id = 0x466;
                        break;
                    }
                } else
                    format_string(line2, 0x1ce, 1, tn == me, 0x1cf, 0x1c8);
            } else if (tt == 0) {
                if (object_records[0][tn].f_53 == 2)
                    id = 0x456;
                else if (object_records[0][tn].f_2f < 0
                         && smarts[o].weapon[smarts[o].weapon_sel] == 5)
                    id = 0x6ad;
                else {
                    LoadString(lang_module, 0x457, line2, 40);
                    lstrcpy(tmp, g_57a8[tn].f_0c);
                    for (cnt = 0; cnt < lstrlen(tmp); cnt++)
                        if (tmp[cnt] == '.') {
                            tmp[cnt] = 0;
                            break;
                        }
                    lstrcat(line2, tmp);
                    lstrcat(line2, "!");
                }
            } else if (tt == 8) {
                if (g_3d50[tn].f_1c == 2) {
                    if (g_3d50[tn].f_0a == -1)
                        id = 0x459;
                    if (g_3d50[tn].f_0a == -3)
                        id = 0x45a;
                    if (g_3d50[tn].f_0a == 0x10)
                        id = 0x45b;
                    else
                        id = 0x45d;
                } else if (ship_classes[smarts[o].cls].team == 6)
                    id = 0x1f6;
                else
                    id = 0x45c;
            } else if (tt == 9)
                id = 0x458;
            else if (ship_classes[smarts[o].cls].team == 6)
                id = 0x1f6;
            else
                id = 0x1f7;
            break;
        case 3:
            if (tt == 0xe && (play_mode != 1 || !flow_interactive || o != main_ship
                              || smarts[o].f_052 == 5)) {
                if (smarts[o].f_052 != 7) {
                    format_string(s1, 0x1d0, 1, (LPSTR)name);
                    if (tn == me && (!play_mode || o != main_ship || !flow_interactive))
                        LoadString(lang_module, 0x1c8, name, 40);
                    else if (!play_mode || o != main_ship || !flow_interactive)
                        LoadString(lang_module, 0x1cf, name, 40);
                    if (smarts[o].f_052 == 5) {
                        if (flow_interactive && o == main_ship) {
                            if (!play_mode)
                                LoadString(lang_module, 0x127, s1, 40);
                            else
                                format_string(s1, 0x594, 1, (LPSTR)name);
                        } else if (smarts[o].f_058 == o)
                            id = 0x28e2;
                        else
                            id = 0x28e1;
                    } else if (smarts[o].f_052 == 0x14)
                        id = 0x1f2;
                    else if (smarts[o].f_052 == 0x16) {
                        if (smarts[o].f_056 == me)
                            LoadString(lang_module, 0x1fb, s1, 40);
                        else
                            format_string(s1, 0x1fc, 1, 0xe, smarts[o].f_056, 5);
                        id = g_a163 + 0x44a;
                    } else if (attitude_to(o, tn) > smarts[o].friend_attitude * 40 + 50)
                        id = 0x1f3;
                    else if (smarts[o].f_0c2[tn] > 0)
                        id = 0x28e3;
                    else
                        id = 0x2904;
                } else {
                    LoadString(lang_module, 0x1d4, s1, 40);
                    id = 0x1d5;
                }
            } else if (smarts[o].f_052 == 7
                       || (o == main_ship && smarts[o].goal.a == 8
                          && smarts[o].goal.b == 0)) {
                LoadString(lang_module, 0x1d6, s1, 40);
                if (tt == 0)
                    id = 0x28e7;
                else if (smarts[o].f_03c == 5)
                    id = 0x28e8;
                else if (smarts[o].system_pct[0] < 0x32)
                    id = LoadString(lang_module, 0x1f5, line2, 40);  /* sic: length as id */
                else
                    id = 0x28e9;
            } else {
                format_string(s1, 0x1da, 1, (LPSTR)name);
                id = 0x1db;
            }
            break;
        case 2:
            if (fn_13_371c(tt, tn)) {
                if (smarts[o].f_052 == 0x16) {
                    if (smarts[o].f_056 == me)
                        LoadString(lang_module, 0x1fb, s1, 40);
                    else
                        format_string(s1, 0x1fc, 1, 0xe, smarts[o].f_056, 5);
                    id = g_a163 + 0x44a;
                } else {
                    LoadString(lang_module, 0x1dc, s1, 40);
                    *(int16_t *)tmp = 0;    /* flag kept in tmp's slot (frame layout) */
                    for (i = 0; i <= last_smart; i++)
                        if (ship_classes[smarts[i].cls].team == 7
                            && smarts[i].enemy_attitude == 1 && smarts[i].f_056 == o) {
                            *(int16_t *)tmp = 1;
                            break;
                        }
                    if (*(int16_t *)tmp)
                        id = 0x45e;
                    else if (me == 100) {
                        if (!flow_interactive)
                            id = 0x45f;
                        else
                            id = 0x461;
                    } else
                        id = 0x1dd;
                }
            } else if (object_records[tt][tn].f_53 || (o == main_ship && play_mode < 2)) {
                object_name(1, tt, tn, name, 2);
                format_string(s1, 0x1de, 1, (LPSTR)name);
                if (smarts[o].f_052 == 9 || smarts[o].f_052 == 0xc) {
                    if (smarts[o].f_058 == me)
                        id = 0x1df;
                    else
                        id = 0x1e0;
                } else if (smarts[o].f_052 == 0xe)
                    format_string(line2, 0x202, 1, 0xe, smarts[o].f_056, 5);
                else if (tt == 0xb) {
                    if (ship_classes[smarts[o].cls].team == 3)
                        id = 0x1fe;
                    else if (ship_classes[smarts[o].cls].team == 7)
                        id = 0x444;
                    else
                        id = 0x1ff;
                } else if (tt == 6 && ship_classes[smarts[o].cls].team == 7)
                    id = 0x200;
                else if (tt == 4 && smarts[o].fuel < 300)
                    id = 0x46b;
                else if (tt == 0)
                    id = 0x1e1;
                else if (tt == 4
                         && (int16_t)(ship_classes[smarts[o].cls].fuel_max - 15) > smarts[o].fuel)
                    id = 0x46a;
                else if (tt == 4)
                    id = 0x469;
            } else {
                LoadString(lang_module, 0x6a4, s1, 40);
                id = 0x6a5;
            }
            break;
        case 4:
            if (tt == 0xe && tn == me) {
                LoadString(lang_module, 0x1e2, s1, 40);
                id = 0x1e3;
            } else {
                format_string(s1, 0x1e4, 1, tt, tn, 5);
                id = 0x1e5;
            }
            break;
        case 5:
            LoadString(lang_module, 0x1ea, s1, 40);
            id = 0x1eb;
            break;
        default:
            LoadString(lang_module, 0x1e6, s1, 40);
            id = 0x1e7;
            break;
        }
    }
    if (o == main_ship && flow_interactive && !help_window)
        lstrcpy(line2, "");
    else if (id > 10000)
        format_string(line2, id - 10000, 1, (LPSTR)name);
    else if (id != -1)
        LoadString(lang_module, id, line2, 40);
    lstrcat(line1, s1);
    if (lstrlen(line1) > 60 || lstrlen(line2) > 60)
        g_9498++;
    fn_03_31d0(mode, line1, line2);
}

/* 3:304c */
void describe_defender_order_message(int16_t n, int16_t k, int16_t mode)
{
    int16_t t1;
    int16_t n1;
    int16_t n2;
    int16_t t2;
    char name1[40];
    char name2[40];
    char line1[60];
    char line2[60];

    t1 = g_52ec[k].f_1c.a;
    n1 = g_52ec[k].f_1c.b;
    t2 = g_52ec[k].f_18.a;
    n2 = g_52ec[k].f_18.b;
    if (t1 != 0xe || n1 != n)
        object_name(0, t1, n1, name1, 5);
    else
        LoadString(lang_module, 0x1c8, name1, 40);
    if (t2 != 0xe || n2 != n)
        object_name(0, t2, n2, name2, 5);
    else
        LoadString(lang_module, 0x1c8, name2, 40);
    switch (g_52ec[k].f_12) {
    case 0xf:
        if (fn_13_371c(t1, n1))
            format_string(g_8d38, 0xbdf, 1, (LPSTR)name2);
        else
            format_string(g_8d38, 0xbe0, 1, (LPSTR)name1, t1 == 2, 0x9eb, 0x8a9,
                       (LPSTR)name2);
        break;
    default:
        format_string(g_8d38, 0x8aa, 1, (LPSTR)name2);
        break;
    case 0xa:
        format_string(g_8d38, 0xbe1, 1, (LPSTR)name1, (LPSTR)name2);
        break;
    }
    split_in_two_lines(g_8d38, line1, line2);
    if (lstrlen(line1) > 40 || lstrlen(line2) > 40)
        g_9498++;
    fn_03_31d0(mode, line1, line2);
}

/* Select the next target for the player [inferred]: the nearest one after
 * the current, else the next one in list order, else the first. */
/* 3:045a */
void fn_03_045a(int16_t mode)
{
    int16_t type;
    int16_t n;
    int16_t start;
    int16_t oa;
    int16_t ob;
    int16_t d;
    int16_t best;
    int16_t btype;
    int16_t bn;
    int16_t ctype;
    int16_t cn;
    int16_t flag;

    flag = 0;
    if (mode == 6) {
        cn = g_6e38[2].f_1a.a;
        ctype = g_6e38[2].f_1a.b;
        if (ctype == 0xe)
            mode = 1;
        else
            mode = 5;
        flag = 1;
    } else {
        ctype = g_6e38[0].f_1a.b;
        cn = g_6e38[0].f_1a.a;
    }
    if (!fn_03_065e(ctype, cn, mode)) {
        best = 20000;
        for (type = 0; type <= 0xe; type++) {
            for (n = 0; n < object_live_counts[type]; n++) {
                if (ctype == type && cn >= n)
                    continue;
                if (!fn_03_065e(type, n, mode))
                    continue;
                d = map_distance(&oa, &ob, object_records[0xe][main_ship].pos,
                               object_records[type][n].pos);
                if (d < best) {
                    best = d;
                    btype = type;
                    bn = n;
                }
            }
        }
        if (best < 20000) {
            fn_03_062e(flag, main_ship, btype, bn);
            return;
        }
    }
    if (mode == 1)
        start = 0xe;
    else
        start = ctype;
    if (ctype <= 0xe || cn < object_live_counts[14]) {
        for (type = start; type <= 0xe; type++) {
            for (n = 0; n < object_live_counts[type]; n++) {
                if (ctype == type && cn >= n)
                    continue;
                if (fn_03_065e(type, n, mode))
                    goto found;
            }
        }
    }
    if (mode != 1)
        start = 0;
    for (type = start; type <= 0xe; type++) {
        for (n = 0; n < object_live_counts[type]; n++) {
            if (fn_03_065e(type, n, mode)) {
            found:
                fn_03_062e(flag, main_ship, type, n);
                return;
            }
        }
    }
    fn_03_062e(flag, main_ship, 0xc, 1);
}
