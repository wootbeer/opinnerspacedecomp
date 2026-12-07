/* INSPACE.EXE segment 6 (selector 1028), the part compiled with /G2
 * (6:5d58 onwards has no 32-bit instructions). */
#include "game.h"

long msc_lshr(long x, int n);

                                 

/* 6:626c */
void fn_06_626c(void)
{
    fn_06_7266();
    fn_06_717a();
    if (g_94d8) {
        if (g_6b04) {
            GlobalUnlock(g_94d8);
            g_6b04 = 0;
        }
        GlobalFree(g_94d8);
        g_94d8 = 0;
    }
}

/* 6:717a */
void fn_06_717a(void)
{
    if (g_94de) {
        GlobalUnlock(g_94de);
        GlobalFree(g_94de);
        g_94de = 0;
        g_6af8 = 0;
    }
}

/* Sine of an angle in degrees, from the quarter-wave table [inferred]. */
/* 6:71b2 */
int16_t sin_deg(int16_t deg)
{
    int16_t d;

    d = (int16_t)(deg + 360) % 360;
    if (d < 90)
        return sine_table[d];
    if (d < 180)
        return sine_table[180 - d];
    if (d < 270)
        return -sine_table[d - 180];
    return -sine_table[360 - d];
}

/* Cosine of an angle in degrees [inferred]. */
/* 6:720c */
int16_t cos_deg(int16_t deg)
{
    int16_t d;

    d = (int16_t)(deg + 360) % 360;
    if (d < 90)
        return sine_table[90 - d];
    if (d < 180)
        return -sine_table[d - 90];
    if (d < 270)
        return -sine_table[270 - d];
    return sine_table[d - 270];
}

/* 6:72d8 */
void fn_06_72d8(int16_t n, int16_t m)
{
    int16_t i;

    fn_06_7266();
    g_94ce = n;
    g_94d0 = m;
    switch (detail_level) {
    case 0:
        g_94d2 = 7;
        g_94d4 = 7;
        g_94d6 = 5;
        break;
    case 1:
        g_94d2 = 7;
        g_94d4 = 10;
        g_94d6 = 5;
        break;
    case 2:
        g_94d2 = 8;
        g_94d4 = 13;
        g_94d6 = 6;
        break;
    case 3:
        g_94d2 = 10;
        g_94d4 = 15;
        g_94d6 = 6;
        break;
    }
    g_94da = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, (int32_t)g_94ce * 0x229);
    rockets = (REC_229 *)GlobalLock(g_94da);
    g_94dc = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, (int32_t)g_94d0 * 0x4b0);
    g_6b0c = (REC_4B0 *)GlobalLock(g_94dc);
    for (i = 0; i < g_94d0; i++)
        g_6b0c[i].b[0] = 0;
    for (i = 0; i < g_94ce; i++)
        rockets[i].f_002 = 0;
    g_9330 = 0;
}

/* 6:7266 */
void fn_06_7266(void)
{
    if (g_94da) {
        if (rockets) {
            GlobalUnlock(g_94da);
            rockets = 0;
        }
        GlobalFree(g_94da);
        g_94da = 0;
    }
    if (g_94dc) {
        if (g_6b0c) {
            GlobalUnlock(g_94dc);
            g_6b0c = 0;
        }
        GlobalFree(g_94dc);
        g_94dc = 0;
    }
}

/* 6:8eb4 */
void free_race_records(void)
{
    if (race_records_handle) {
        GlobalUnlock(race_records_handle);
        GlobalFree(race_records_handle);
        race_records = 0;
        race_records_handle = 0;
    }
}

/* 6:92b8 */
int16_t delete_demo_game(void)
{
    char path[110];
    OFSTRUCT of;

    lstrcpy(path, local_dir);
    lstrcat(path, games_dir);
    lstrcat(path, "demogame.sav");
    return OpenFile(path, &of, 0x200);
}

/* 6:9932 */
void fn_06_9932(HGLOBAL h, HFILE f, int16_t keep)
{
    _lclose(f);
    if (h) {
        GlobalUnlock(h);
        GlobalFree(h);
    }
    if (!keep) {
        if (dir_records_handle) {
            GlobalUnlock(dir_records_handle);
            GlobalFree(dir_records_handle);
            dir_records_handle = 0;
            dir_records = 0;
        }
        if (g_95a4) {
            GlobalUnlock(g_95a4);
            GlobalFree(g_95a4);
            g_95a4 = 0;
            pilots = 0;
        }
    }
}

/* Writes n bytes in chunks of 0x7fff; returns n, or 0 on error [inferred]. */
/* 6:9e66 */
DWORD lwrite_all(HFILE f, char *buf, DWORD n)
{
    DWORD total;
    char *p;

    total = n;
    p = buf;
    while (n > 0x7fff) {
        if (_lwrite(f, (LPCSTR)p, 0x7fff) != 0x7fff)
            return 0;
        n -= 0x7fff;
        p += 0x7fff;
    }
    if (_lwrite(f, (LPCSTR)p, (UINT)n) != (UINT)n)
        return 0;
    return total;
}

/* 6:73d6 */
void fn_06_73d6(int16_t i)
{
    g_6b0c[i].b[0] = 0;
}

/* Reads the "Complex" setting and sets the difficulty values [inferred]. */

/* Saves the race data to <dir><name>.rac [inferred]. */
/* 6:8dfe */
int16_t save_race_records(int16_t i)
{
    HFILE hf;
    DWORD size;
    char path[114];
    OFSTRUCT of;

    lstrcpy(path, race_dir);
    lstrcat(path, g_a12c[i]);
    lstrcat(path, ".rac");
    hf = OpenFile(path, &of, OF_CREATE | OF_READWRITE);
    if (hf == -1)
        return 0;
    size = (uint16_t)(race_record_count * 0x42);
    if (lwrite_all(hf, (char *)race_records, size) == 0) {
        GlobalUnlock(race_records_handle);
        GlobalFree(race_records_handle);
        race_records_handle = 0;
        _lclose(hf);
        return 0;
    }
    _lclose(hf);
    hf = 0;
    return 1;
}

/* Returns 1 when the file is missing or does not start with the
 * expected signature g_939a [inferred]. */
/* 6:8776 */
int16_t fn_06_8776(LPSTR path)
{
    OFSTRUCT of;
    HGLOBAL h;
    int32_t *p;
    int16_t r;
    DWORD size;
    HFILE hf;

    hf = OpenFile(path, &of, OF_READ);
    if (hf == -1)
        return 1;
    h = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x1a9L);
    GlobalLock(h);
    size = GlobalSize(h);
    GlobalUnlock(h);
    if (lread_all(hf, (char *)(p = (int32_t *)GlobalLock(h = GlobalReAlloc(h, size, GMEM_MOVEABLE | GMEM_ZEROINIT))), size) == 0)
        r = 1;
    else {
        r = 0;
        if (*p == g_939a)
            r = 1;
    }
    GlobalUnlock(h);
    GlobalFree(h);
    _lclose(hf);
    return r;
}

/* 6:8684 */
void fn_06_8684(int16_t i, int16_t j)
{
    rockets[i].f_049[j] = rockets[i].f_013;
    rockets[i].f_085[j] = rockets[i].f_017;
    rockets[i].f_0c1[j] = rand() % 1024 - (rockets[i].f_01b >> 2) - 512;
    rockets[i].f_0fd[j] = rand() % 1024 - (rockets[i].f_01f >> 2) - 512;
    rockets[i].f_02b[j] = 0;
}

/* Loads the race data from <dir><name>.rac [inferred]. */
/* 6:8b90 */
int16_t load_race_records(int16_t i)
{
    HFILE hf;
    DWORD size;
    char path[114];
    OFSTRUCT of;

    lstrcpy(path, race_dir);
    lstrcat(path, g_a12c[i]);
    lstrcat(path, ".rac");
    hf = OpenFile(path, &of, OF_READ);
    if (hf != -1) {
        size = _filelength(hf);
        race_record_count = size / 0x42;
        size = (uint16_t)(race_record_count * 0x42);
    } else {
        race_record_count = 0;
        size = 0x42;
    }
    if (race_records_handle) {
        GlobalUnlock(race_records_handle);
        GlobalFree(race_records_handle);
    }
    race_records_handle = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, size);
    race_records = (REC_42 *)GlobalLock(race_records_handle);
    if (!race_records_handle)
        return 0;
    if (hf != -1) {
        if (lread_all(hf, (char *)race_records, size) == 0) {
            GlobalUnlock(race_records_handle);
            GlobalFree(race_records_handle);
            if (hf != -1)
                _lclose(hf);
            return 0;
        }
        _lclose(hf);
        hf = 0;
    }
    return 1;
}

/* Deletes the *.ded files that carry the signature g_939a [inferred]. */
/* 6:7042 */
void fn_06_7042(void)
{
    HFILE hf;
    int16_t r;
    struct find_t ft;
    HGLOBAL h;
    int32_t *p;
    char path[110];
    OFSTRUCT of;
    int32_t sig;

    lstrcpy(path, game_dir);
    lstrcat(path, dead_dir);
    lstrcat(path, "*.ded");
    h = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x62L);
    p = (int32_t *)GlobalLock(h);
    for (r = _dos_findfirst(path, _A_RDONLY, (struct _find_t *)&ft); r == 0; r = _dos_findnext((struct _find_t *)&ft)) {
        lstrcpy(path, game_dir);
        lstrcat(path, dead_dir);
        lstrcat(path, ft.name);
        hf = OpenFile(path, &of, OF_READ);
        if (hf != -1 && lread_all(hf, (char *)p, 0x26L) != 0) {
            sig = *p;
            _lclose(hf);
            if (sig == g_939a)
                OpenFile(path, &of, OF_DELETE);
        }
    }
    GlobalUnlock(h);
    GlobalFree(h);
}

/* Finds or adds the race record for player n's name and stores a new
 * best value v in slot [j][k] [inferred]. */
/* 6:8cb2 */
int16_t update_race_record(int16_t unused, int16_t n, uint16_t v, int16_t j, int16_t k)
{
    char name[30];
    int16_t i;
    (void)unused;

    lstrcpy(name, ship_classes[smarts[n].cls].name);
    for (i = 0; i < (int16_t)race_record_count && lstrcmp(race_records[i].class_name, name); i++)
        { }
    if ((uint16_t)i == race_record_count) {
        race_record_count++;
        GlobalUnlock(race_records_handle);
        race_records_handle = GlobalReAlloc(race_records_handle, (uint16_t)(race_record_count * 0x42), GMEM_MOVEABLE | GMEM_ZEROINIT);
        race_records = (REC_42 *)GlobalLock(race_records_handle);
        lstrcpy(race_records[i].class_name, ship_classes[smarts[n].cls].name);
    }
    if (v && (race_records[i].best_times[j][k] > v || race_records[i].best_times[j][k] == 0)) {
        race_records[i].best_times[j][k] = v;
        if (n == main_ship && flow_interactive)
            get_pilot_name(n, race_records[i].holder_names[j]);
        else
            lstrcpy(race_records[i].holder_names[j], "----");
    }
    return i;
}

/* Starts a new particle/explosion in a free slot [inferred]. */
/* 6:84fc */
int16_t launch_rocket(int16_t a, int16_t x, int16_t y, int16_t dx, int16_t dy, int16_t w, int16_t h,
                   int16_t c, int16_t d, int16_t e)
{
    int16_t i;
    int16_t snd;

    if (!g_94da)
        return 1;
    if (g_94c4)
        return 0;
    c = (int16_t)(c * 600) / client_height;
    c = c < 28 ? 28 : c;
    c = c > 29 ? 29 : c;
    for (i = 0; i < g_94ce; i++) {
        if (rockets[i].f_002)
            continue;
        if (rand() % 3)
            snd = 0x4e;
        else
            snd = 0x1b;
        if (g_9330 && !subgame_active)
            play_sound_at(snd, 6, e, 1);
        else
            play_sound_at(snd, 0, 0, 0);
        rockets[i].f_000 = 0;
        rockets[i].f_027 = 0;
        rockets[i].f_029 = 0;
        rockets[i].f_002 = a;
        rockets[i].f_005 = d;
        rockets[i].f_007 = 0;
        rockets[i].f_013 = (int32_t)x << 8;
        rockets[i].f_017 = (int32_t)y << 8;
        rockets[i].f_01b = dx;
        rockets[i].f_01f = dy;
        rockets[i].f_00b = w;
        rockets[i].f_00d = h;
        rockets[i].f_011 = 0;
        rockets[i].f_00f = c;
        rockets[i].f_001 = e;
        return 1;
    }
    return 0;
}

                                 

/* Builds the champions list from the save files (*.sav, *.ded, *.don),
 * best score first, and fills the list box g_9488 or the table at
 * g_6b04 [inferred]. */
/* 6:6576 */
void build_champions_list(void)
{
    int16_t k;
    int16_t i;
    HFILE hf;
    int16_t r;
    int16_t n;
    int16_t m;
    int16_t start;
    int32_t t;
    DWORD size;
    int16_t v;
    struct find_t ft;
    HGLOBAL h;
    REC_31 *p;
    char path[110];
    char line[110];
    OFSTRUCT of;

    load_master_shp();
    if (!g_6af8) {
        g_94de = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x31L);
        g_6af8 = GlobalLock(g_94de);
        g_94c6 = 0;
        h = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x31L);
        p = (REC_31 *)GlobalLock(h);
        p->f_1e = game_score;
        p->f_00 = g_939a;
        p->f_22 = ((REC_7CB_seg06b *)pilots)[player_pilot].f_00;
        p->f_24 = wave_number;
        v = LO16(g_939e);
        p->f_18 = v >> 8;
        p->f_19 = v;
        p->f_1a = VIEW(char, g_939e, 2);
        t = get_date(0);
        v = (int16_t)t;
        p->f_1b = v >> 8;
        p->f_1c = v;
        p->f_1d = LOBYTE(HIWORD(t));
        lstrcpy(p->f_04, player_name);
        lstrcpy(p->f_26, "--");
        p->f_30 = 0;
        n = 1;
        for (i = 0; i < 3; i++) {
            lstrcpy(path, local_dir);
            if (i == 0) {
                lstrcat(path, games_dir);
                lstrcat(path, "*.sav");
            } else {
                lstrcat(path, dead_dir);
                if (i == 2)
                    lstrcat(path, "*.don");
                else
                    lstrcat(path, "*.ded");
            }
            r = _dos_findfirst(path, _A_RDONLY, (struct _find_t *)&ft);
            while (r == 0) {
                n++;
                lstrcpy(path, local_dir);
                if (i == 0)
                    lstrcat(path, games_dir);
                else
                    lstrcat(path, dead_dir);
                lstrcat(path, ft.name);
                GlobalUnlock(h);
                h = GlobalReAlloc(h, size = (uint16_t)((n + 1) * 0x31), GMEM_MOVEABLE | GMEM_ZEROINIT);
                p = (REC_31 *)GlobalLock(h);
                if ((hf = OpenFile(path, &of, OF_READ)) == -1)
                    return;
                if (lread_all(hf, (char *)&p[n - 1], 0x26L) == 0)
                    return;
                if (p[n - 1].f_00 == g_939a && p[n - 1].f_1e <= game_score)
                    p[n - 1].f_00 = 0;
                lstrcpy(path, ft.name);
                for (k = 0; k < 4; k++)
                    path[lstrlen(path) - 1] = 0;
                lstrcpy(p[n - 1].f_26, path);
                p[n - 1].f_30 = i;
                _lclose(hf);
                r = _dos_findnext((struct _find_t *)&ft);
            }
        }
        for (i = 0; i < n; i++) {
            int16_t best;
            int32_t bestval;
            int32_t sig;

            best = -1;
            bestval = -1;
            for (k = 0; k < n; k++) {
                if (!p[k].f_00 || p[k].f_1e < 0)
                    continue;
                if (p[k].f_1e <= bestval)
                    continue;
                bestval = p[k].f_1e;
                best = k;
            }
            if (best == -1)
                break;
            if (best == 0)
                g_93a2 = i + 1;
            sig = p[best].f_00;
            if (best == 0)
                start = 0;
            else
                start = 1;
            for (k = start; k < n; k++)
                if (p[k].f_00 == sig && p[k].f_1e >= 0)
                    p[k].f_1e = -1 - p[k].f_1e;
        }
        for (k = 0; k < n; k++)
            if (p[k].f_1e < 0)
                p[k].f_1e = -1 - p[k].f_1e;
        for (i = m = 0; i < n; i++) {
            int32_t bestval;
            int16_t best;
            int32_t sig;

            best = -1;
            bestval = -1;
            for (k = 0; k < n; k++) {
                if (!p[k].f_00)
                    continue;
                if (p[k].f_1e <= bestval)
                    continue;
                bestval = p[k].f_1e;
                best = k;
            }
            if (best == -1)
                break;
            size = (uint16_t)((g_94c6 + 1) * 0x31);
            GlobalUnlock(g_94de);
            g_94de = GlobalReAlloc(g_94de, size, GMEM_MOVEABLE | GMEM_ZEROINIT);
            g_6af8 = GlobalLock(g_94de);
            ((REC_31 *)g_6af8)[g_94c6].f_1e = p[best].f_1e;
            ((REC_31 *)g_6af8)[g_94c6].f_00 = p[best].f_00;
            ((REC_31 *)g_6af8)[g_94c6].f_22 = p[best].f_22;
            if (p[best].f_22 > (int16_t)(shp_count - 1) || !shp_offered(p[best].f_22)) {
                p[best].f_22 = 0;
                ((REC_31 *)g_6af8)[g_94c6].f_22 = 0;
            }
            ((REC_31 *)g_6af8)[g_94c6].f_24 = p[best].f_24;
            ((REC_31 *)g_6af8)[g_94c6].f_18 = p[best].f_18;
            ((REC_31 *)g_6af8)[g_94c6].f_19 = p[best].f_19;
            ((REC_31 *)g_6af8)[g_94c6].f_1a = p[best].f_1a;
            ((REC_31 *)g_6af8)[g_94c6].f_1b = p[best].f_1b;
            ((REC_31 *)g_6af8)[g_94c6].f_1c = p[best].f_1c;
            ((REC_31 *)g_6af8)[g_94c6].f_1d = p[best].f_1d;
            lstrcpy(((REC_31 *)g_6af8)[g_94c6].f_04, p[best].f_04);
            lstrcpy(((REC_31 *)g_6af8)[g_94c6].f_26, p[best].f_26);
            ((REC_31 *)g_6af8)[g_94c6].f_30 = p[best].f_30;
            g_94c6++;
            sig = p[best].f_00;
            if (best == 0)
                start = 0;
            else
                start = 1;
            for (k = start; k < n; k++)
                if (p[k].f_00 == sig)
                    p[k].f_00 = 0;
        }
        GlobalUnlock(h);
        GlobalFree(h);
    }
    for (i = 0; i < g_94c6; i++) {
        if (g_947a[7]) {
            lstrcpy(line, "");
            int_to_str(i + 1, path);
            lstrcat(line, path);
            lstrcat(line, " - ");
            lstrcat(line, ((REC_31 *)g_6af8)[i].f_04);
            lstrcat(line, " - ");
            lstrcat(line, shp_records[((REC_31 *)g_6af8)[i].f_22].name);
            lstrcat(line, "\t230");
            long_to_str(((REC_31 *)g_6af8)[i].f_1e, path);
            lstrcat(line, path);
            lstrcat(line, "\t292");
            int_to_str(((REC_31 *)g_6af8)[i].f_18 + 1, path);
            lstrcat(line, path);
            lstrcat(line, "/");
            int_to_str(((REC_31 *)g_6af8)[i].f_19, path);
            lstrcat(line, path);
            lstrcat(line, "/");
            int_to_str(((REC_31 *)g_6af8)[i].f_1a, path);
            lstrcat(line, path);
            lstrcat(line, " - ");
            int_to_str(((REC_31 *)g_6af8)[i].f_1b + 1, path);
            lstrcat(line, path);
            lstrcat(line, "/");
            int_to_str(((REC_31 *)g_6af8)[i].f_1c, path);
            lstrcat(line, path);
            lstrcat(line, "/");
            int_to_str(((REC_31 *)g_6af8)[i].f_1d, path);
            lstrcat(line, path);
            lstrcat(line, "\t415");
            switch (((REC_31 *)g_6af8)[i].f_30) {
            case 0:
                LoadString(lang_module, 0x839, path, 40);
                break;
            case 1:
                LoadString(lang_module, 0x83a, path, 40);
                break;
            case 2:
                LoadString(lang_module, 0x83b, path, 40);
                break;
            }
            lstrcat(line, path);
            lstrcat(line, "\t475");
            lstrcat(line, "(");
            lstrcat(line, ((REC_31 *)g_6af8)[i].f_26);
            lstrcat(line, ")");
            SendMessage(g_947a[7], 0x401, 0, (LPARAM)(LPSTR)line);
        } else if (game_state == 5) {
            if ((g_93a2 < 8 && i < 10) || i < 3
                || (i > (int16_t)(g_93a2 - 5) && i < (int16_t)(g_93a2 + 3))) {
                g_6b04[m].f_2c = i + 1;
                g_6b04[m].f_28 = ((REC_31 *)g_6af8)[i].f_1e;
                lstrcpy(g_6b04[m].f_00, ((REC_31 *)g_6af8)[i].f_04);
                lstrcat(g_6b04[m].f_00, " - ");
                lstrcat(g_6b04[m].f_00, shp_records[((REC_31 *)g_6af8)[i].f_22].name);
                m++;
            }
        }
    }
    free_master_files();
}

/* Fills the save summary record [inferred]. */
/* 6:8eea */
void fill_save_header(REC_SAVE_seg06b *p)
{
    int16_t i;
    int16_t j;
    int16_t n;
    int16_t sum;
    int32_t t;
    int16_t v;

    p->f_170 = 0;
    if (smarts[main_ship].f_0e4) {
        p->f_170 = !smarts[main_ship].f_0ac;
        p->f_170 += !smarts[main_ship].f_0ad * 2;
    }
    p->f_171 = display_size;
    p->friend_attitude = smarts[main_ship].friend_attitude;
    p->enemy_attitude = smarts[main_ship].enemy_attitude;
    p->wave = wave_number;
    p->f_02a = cur_dir_record;
    p->f_02c = player_pilot;
    p->f_02e = g_9432;
    p->f_030 = g_964a;
    p->dir_count = dir_record_count;
    p->f_034 = g_931a;
    p->score = game_score;
    p->f_16a = g_5078;
    p->f_18b = g_05a8;
    p->destroyed = smarts[main_ship].destroyed;
    p->captured = smarts[main_ship].captured;
    p->credit_tens = (int16_t)((smarts[main_ship].credit = min(smarts[main_ship].credit, 327670L)) / 10);
    p->resources = smarts[main_ship].resources;
    p->weapon_sel = smarts[main_ship].weapon_sel;
    p->ship = ((REC_7CB_seg06b *)pilots)[player_pilot].f_00;
    p->f_160 = 0;
    p->f_16e = play_mode;
    p->f_16f = g_94ac;
    p->f_166 = g_93ac;
    p->f_168 = g_94ca;
    p->f_18f = g_9346;
    p->f_18a = g_967c;
    for (i = 0; i < 10; i++) {
        p->f_174[i] = g_a14d[i];
        p->f_17e[i] = g_a157[i];
    }
    p->f_000 = g_939a;
    v = LO16(g_939e);
    p->f_018 = v >> 8;
    p->f_019 = v;
    p->f_01a = VIEW(char, g_939e, 2);
    t = get_date(0);
    p->f_01b = HIBYTE(LOWORD(t));
    p->f_01c = LOBYTE(LOWORD(t));
    p->f_01d = LOBYTE(HIWORD(t));
    for (i = 0; i < dir_record_count; i++)
        if (((REC_297B *)dir_records)[i].f_1d0 == 2)
            p->f_160++;
    lstrcpy(p->f_004, player_name);
    if (ship_classes[smarts[main_ship].cls].f_28 == -1)
        n = 3;
    else
        n = 4;
    for (i = sum = 0; i < n; i++)
        sum += smarts[main_ship].system_pct[i];
    sum /= n;
    if (sum > 70)
        p->f_15e = 100;
    else if (sum > 45)
        p->f_15e = 101;
    else if (sum > 27)
        p->f_15e = 102;
    else
        p->f_15e = 103;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++)
            p->f_036[i][j] = team_relations[i][j];
        for (j = 0; j < 3; j++) {
            p->f_0b6[i][j] = g_4eec[i][j];
            p->f_0e6[i][j] = g_4fd0[i][j];
            p->f_116[i][j] = g_6b10[i][j];
        }
        p->f_146[i] = g_6b40[i];
    }
    p->f_156 = g_945c;
    p->f_158 = g_945e;
    p->f_190[0] = g_a1cd / 128;
    p->f_190[1] = g_a1cd % 128;
    p->f_190[6] = g_a1cf;
    for (i = 2; i < 6; i++)
        p->f_190[i] = g_a193[i - 2];
    p->f_173 = g_1318;
}

/* Saves the game (mode 0: .sav, 1: .ded, 2: .don) [inferred]. */
/* 6:885c */
int16_t save_game(int16_t ask, int16_t mode)
{
    int16_t i;
    HFILE hf;
    DWORD size;
    char path[110];
    char name[20];
    char tmp[100];
    OFSTRUCT of;
    HGLOBAL h;
    void *p;
    int16_t done;
    int16_t n;

    if (mode && game_score < 1000)
        return 0;
    if (!registration_state && flow_interactive) {
        if (ask && !mode)
            message_box_ids(main_window, 0x914, -1);
        return 0;
    }
    fn_06_7042();
    lstrcpy(path, local_dir);
    if (mode)
        lstrcat(path, dead_dir);
    else
        lstrcat(path, games_dir);
    if (ask) {
        GetPrivateProfileString(app_name, "Restore", "", name, 9, ini_name);
        if (mode && name[3] == ' ') {
            lstrcpy(tmp, player_name);
            tmp[7] = 0;
            lstrcpy(name, tmp);
            for (i = 0; i < lstrlen(name); i++)
                if (name[i] == ' ')
                    name[i] = 0;
        }
        lstrcat(path, name);
    } else if (flow_interactive)
        lstrcat(path, "lastgame");
    else
        lstrcat(path, "demogame");
    if (mode == 2)
        lstrcat(path, ".don");
    else if (mode)
        lstrcat(path, ".ded");
    else
        lstrcat(path, ".sav");
    if (mode) {
        n = done = 0;
        do {
            done = fn_06_8776(path);
            if (!done) {
                lstrcpy(path, game_dir);
                lstrcat(path, dead_dir);
                name[5] = 0;
                lstrcat(path, name);
                int_to_str(++n, tmp);
                lstrcat(path, tmp);
                if (mode == 2)
                    lstrcat(path, ".don");
                else
                    lstrcat(path, ".ded");
            }
        } while (!done);
    }
    hf = OpenFile(path, &of, OF_CREATE | OF_READWRITE);
    if (hf == -1)
        return 0;
    h = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x1a9L);
    p = GlobalLock(h);
    if (!p) {
        GlobalFree(h);
        _lclose(hf);
        return 0;
    }
    fill_save_header(p);
    if (!h || !dir_records_handle || !g_95a4) {
        _lclose(hf);
        return 0;
    }
    if (!lwrite_all(hf, (char *)p, size = GlobalSize(h))
        || !lwrite_all(hf, (char *)pilots, size = GlobalSize(g_95a4))
        || (!mode && !lwrite_all(hf, (char *)dir_records, size = GlobalSize(dir_records_handle)))) {
        GlobalUnlock(h);
        GlobalFree(h);
        _lclose(hf);
        return 0;
    }
    _lclose(hf);
    GlobalUnlock(h);
    GlobalFree(h);
    h = 0;
    p = 0;
    return 1;
}

/* Moves and draws every active effect; returns 1 when none is active
 * [inferred]. */
/* 6:73f6 */
int16_t fn_06_73f6(void)
{
    int16_t j;
    int16_t cnt;
    int16_t bi;                     /* brush index */
    int16_t last;
    int16_t row;
    int16_t col;
    int16_t base;
    int16_t k;
    int16_t x;
    int16_t y;
    HGDIOBJ old;
    int16_t done;

    if (!g_94dc)
        return 1;
    done = 1;
    for (k = 0; k < g_94d0; k++) {
        if (((REC_FX *)g_6b0c)[k].f_004 - ((REC_FX *)g_6b0c)[k].f_005 == -4)
            fn_06_73d6(k);
        else if (((REC_FX *)g_6b0c)[k].f_000) {
            done = 0;
            if (((REC_FX *)g_6b0c)[k].f_004 <= ((REC_FX *)g_6b0c)[k].f_005 && ((REC_FX *)g_6b0c)[k].f_004 + 4 > ((REC_FX *)g_6b0c)[k].f_005) {
                cnt = ((REC_FX *)g_6b0c)[k].f_002 * ((REC_FX *)g_6b0c)[k].f_002;
                for (j = 0; j < cnt; j++)
                    PatBlt(main_dc, ((REC_FX *)g_6b0c)[k].f_00c[((REC_FX *)g_6b0c)[k].f_00a + j], ((REC_FX *)g_6b0c)[k].f_12c[((REC_FX *)g_6b0c)[k].f_00a + j],
                           4, 4, BLACKNESS);
                ((REC_FX *)g_6b0c)[k].f_005++;
                ((REC_FX *)g_6b0c)[k].f_00a += g_94d6;
                if (((REC_FX *)g_6b0c)[k].f_00a > (int16_t)(g_94d6 * 3))
                    ((REC_FX *)g_6b0c)[k].f_00a = 0;
            }
            if (((REC_FX *)g_6b0c)[k].f_004 > ((REC_FX *)g_6b0c)[k].f_005) {
                bi = ((REC_FX *)g_6b0c)[k].f_001 + ((REC_FX *)g_6b0c)[k].f_005 * 9 / ((REC_FX *)g_6b0c)[k].f_004;
                old = SelectObject(main_dc, g_3b4c[bi]);
                last = ((REC_FX *)g_6b0c)[k].f_002 - 1;
                cnt = (last + 1) * (last + 1);
                for (base = row = 0; base < cnt; row++, base += ((REC_FX *)g_6b0c)[k].f_002)
                    for (col = 0; col < ((REC_FX *)g_6b0c)[k].f_002; col++) {
                        j = col + base;
                        PatBlt(main_dc, ((REC_FX *)g_6b0c)[k].f_00c[((REC_FX *)g_6b0c)[k].f_00a + j], ((REC_FX *)g_6b0c)[k].f_12c[((REC_FX *)g_6b0c)[k].f_00a + j],
                               4, 4, BLACKNESS);
                        x = (int16_t)(((REC_FX *)g_6b0c)[k].f_390[j] >> 8);
                        y = (int16_t)(((REC_FX *)g_6b0c)[k].f_420[j] >> 8);
                        if (((REC_FX *)g_6b0c)[k].f_24c[j] > 0) {
                            if (((REC_FX *)g_6b0c)[k].f_24c[j] <= 4) {
                                switch (((REC_FX *)g_6b0c)[k].f_24c[j]) {
                                case 1:
                                    old = SelectObject(main_dc, GetStockObject(GRAY_BRUSH));
                                    break;
                                case 2:
                                    old = SelectObject(main_dc, GetStockObject(WHITE_BRUSH));
                                    break;
                                case 3:
                                    old = SelectObject(main_dc, GetStockObject(LTGRAY_BRUSH));
                                    break;
                                case 4:
                                    old = SelectObject(main_dc, GetStockObject(BLACK_BRUSH));
                                    break;
                                }
                                PatBlt(main_dc, x, y, 4, 4, PATCOPY);
                                SelectObject(main_dc, old);
                                ((REC_FX *)g_6b0c)[k].f_24c[j]++;
                            }
                        } else {
                            if (col == 0 || col == last || row == 0 || row == last)
                                PatBlt(main_dc, x, y, 2, 2, PATCOPY);
                            else if (col == 1 || (int16_t)(last - col - 1) == 0 || row == 1 || (int16_t)(last - row - 1) == 0)
                                PatBlt(main_dc, x, y, 3, 3, PATCOPY);
                            else
                                PatBlt(main_dc, x, y, 4, 4, PATCOPY);
                            if (((REC_FX *)g_6b0c)[k].f_004 - 8 <= ((REC_FX *)g_6b0c)[k].f_005 && ((REC_FX *)g_6b0c)[k].f_004 - 4 >= ((REC_FX *)g_6b0c)[k].f_005
                                && ((REC_FX *)g_6b0c)[k].f_005 - ((REC_FX *)g_6b0c)[k].f_004 + rand() % 4 + 4 >= 0) {
                                if (((REC_FX *)g_6b0c)[k].f_006 > 1000)
                                    ((REC_FX *)g_6b0c)[k].f_24c[j] = 1;
                                else
                                    ((REC_FX *)g_6b0c)[k].f_005 = ((REC_FX *)g_6b0c)[k].f_004 - 2;
                            }
                        }
                        ((REC_FX *)g_6b0c)[k].f_00c[((REC_FX *)g_6b0c)[k].f_00a + j] = x;
                        ((REC_FX *)g_6b0c)[k].f_12c[((REC_FX *)g_6b0c)[k].f_00a + j] = y;
                        ((REC_FX *)g_6b0c)[k].f_390[j] += ((REC_FX *)g_6b0c)[k].f_270[j];
                        ((REC_FX *)g_6b0c)[k].f_420[j] += ((REC_FX *)g_6b0c)[k].f_300[j];
                        ((REC_FX *)g_6b0c)[k].f_270[j] -= ((REC_FX *)g_6b0c)[k].f_270[j] >> ((REC_FX *)g_6b0c)[k].f_008;
                        ((REC_FX *)g_6b0c)[k].f_300[j] -= ((REC_FX *)g_6b0c)[k].f_300[j] >> ((REC_FX *)g_6b0c)[k].f_008;
                    }
                SelectObject(main_dc, old);
                ((REC_FX *)g_6b0c)[k].f_005++;
                ((REC_FX *)g_6b0c)[k].f_00a += g_94d6;
                if (((REC_FX *)g_6b0c)[k].f_00a > (int16_t)(g_94d6 * 3))
                    ((REC_FX *)g_6b0c)[k].f_00a = 0;
            }
        }
    }
    return done;
}

/* Updates the fireworks rockets and their sparks; returns 1 when none
 * is active [inferred]. */
/* 6:7c14 */
int16_t update_rockets(void)
{
    int16_t i;
    int16_t j;
    int16_t x;
    int16_t y;
    int16_t px;
    int16_t py;
    HBRUSH old;
    int16_t done;

    if (!g_94da)
        return 1;
    done = 1;
    for (i = 0; i < g_94ce; i++) {
        if (rockets[i].f_002) {
            done = 0;
            if (rockets[i].f_007 >= 1)
                PatBlt(main_dc, rockets[i].f_023, rockets[i].f_025, 4, 4, BLACKNESS);
            if (rockets[i].f_005 > 0) {
                x = rockets[i].f_013 >> 8;
                y = rockets[i].f_017 >> 8;
                if (y)
                    PatBlt(main_dc, x, y, 4, 4, WHITENESS);
                if (rockets[i].f_001 >= 0 && !g_9330
                    && (y < HI16(view_size) / 4 || x < 0 || x > LO16(view_size)))
                    rockets[i].f_005 = 0;
                if (y > (int16_t)(HI16(view_size) * 3) / 4 && rockets[i].f_01f > 0)
                    rockets[i].f_005 = 0;
                rockets[i].f_023 = x;
                rockets[i].f_025 = y;
                if (g_9330) {
                    if (subgame_active) {
                        rockets[i].f_013 = (int32_t)object_records[18]->screen_pos.x << 8;
                        rockets[i].f_017 = (int32_t)object_records[18]->screen_pos.y << 8;
                        rockets[i].f_01b = (int32_t)(object_records[18]->vx >> view_shift) << 2;
                        rockets[i].f_01b = (int32_t)(object_records[18]->vy >> view_shift) << 2;  /* sic */
                        if (!object_records[18]->on_screen)
                            rockets[i].f_005 = 0;
                    } else {
                        rockets[i].f_013 = (int32_t)object_records[6][(int)rockets[i].f_001].screen_pos.x << 8;
                        rockets[i].f_017 = (int32_t)object_records[6][(int)rockets[i].f_001].screen_pos.y << 8;
                        rockets[i].f_01b = (int32_t)(object_records[6][(int)rockets[i].f_001].vx >> view_shift) << 2;
                        rockets[i].f_01b = (int32_t)(object_records[6][(int)rockets[i].f_001].vy >> view_shift) << 2;  /* sic */
                        if (object_records[6][(int)rockets[i].f_001].f_18)
                            rockets[i].f_005 = 0;
                    }
                } else {
                    rockets[i].f_013 += rockets[i].f_01b;
                    rockets[i].f_017 += rockets[i].f_01f;
                    rockets[i].f_01b += msc_lshr(rockets[i].f_01b, rockets[i].f_00b)
                                   - msc_lshr(rockets[i].f_01b, rockets[i].f_00d);
                    rockets[i].f_01f += msc_lshr(rockets[i].f_01f, rockets[i].f_00b)
                                   - msc_lshr(rockets[i].f_01f, rockets[i].f_00d) + rockets[i].f_00f;
                }
            }
            if (rockets[i].f_005 <= 0) {
                if (!rockets[i].f_000) {
                    rockets[i].f_000 = 1;
                    if (rockets[i].f_001 <= 0 || rand() % 100 > 90 || g_9330) {
                        if (!subgame_active)
                            fn_06_78ea(rand() % 2 * 10, (int16_t)(rockets[i].f_013 >> 8), (int16_t)(rockets[i].f_017 >> 8),
                                       (int16_t)(rockets[i].f_01b >> 8), (int16_t)(rockets[i].f_01f >> 8),
                                       rand() % 1000 + 4000, 4, 50 - rand() % 10);
                    } else {
                        launch_rocket(rockets[i].f_002, (int16_t)(rockets[i].f_013 >> 8), (int16_t)(rockets[i].f_017 >> 8),
                                   rand() % 1600 + (int16_t)rockets[i].f_01b - 800,
                                   rand() % 1600 + (int16_t)rockets[i].f_01f - 800,
                                   rockets[i].f_00b, rockets[i].f_00d, rockets[i].f_00f,
                                   rand() % 10 + rockets[i].f_007 / 2, rockets[i].f_001 - 1);
                        if (rand() % 20 < 9)
                            launch_rocket(rockets[i].f_002, (int16_t)(rockets[i].f_013 >> 8), (int16_t)(rockets[i].f_017 >> 8),
                                       rand() % 1600 + (int16_t)rockets[i].f_01b - 800,
                                       rand() % 1600 + (int16_t)rockets[i].f_01f - 800,
                                       rockets[i].f_00b, rockets[i].f_00d, rockets[i].f_00f,
                                       rand() % 10 + rockets[i].f_007 / 2, rockets[i].f_001 - 1);
                        fn_06_78ea(rand() % 2 * 10, (int16_t)(rockets[i].f_013 >> 8), (int16_t)(rockets[i].f_017 >> 8),
                                   (int16_t)(rockets[i].f_01b >> 8), (int16_t)(rockets[i].f_01f >> 8), 800, 4,
                                   50 - rand() % 10);
                    }
                }
                if (rockets[i].f_005 < (int16_t)(-g_94d2)) {
                    rockets[i].f_002 = 0;
                    continue;
                }
            }
            for (j = 0; j < g_94d4; j++) {
                if (rockets[i].f_007 < j)
                    continue;
                if (rockets[i].f_02b[j] >= g_94d2) {
                    if (!rockets[i].f_000)
                        fn_06_8684(i, j);
                } else {
                    if (rockets[i].f_02b[j] >= 4)
                        PatBlt(main_dc, rockets[i].f_139[rockets[i].f_029 + j],
                               rockets[i].f_1b1[rockets[i].f_029 + j], 2, 2, BLACKNESS);
                    if (rockets[i].f_02b[j] < (int16_t)(g_94d2 - 4)) {
                        px = rockets[i].f_049[j] >> 8;
                        py = rockets[i].f_085[j] >> 8;
                        if (py) {
                            old = SelectObject(main_dc,
                                               g_3b38[rockets[i].f_002 + rockets[i].f_02b[j]]);
                            PatBlt(main_dc, px, py, 2, 2, PATCOPY);
                            SelectObject(main_dc, old);
                        }
                        rockets[i].f_139[rockets[i].f_029 + j] = px;
                        rockets[i].f_1b1[rockets[i].f_029 + j] = py;
                        rockets[i].f_049[j] += rockets[i].f_0c1[j];
                        rockets[i].f_085[j] += rockets[i].f_0fd[j];
                    }
                    rockets[i].f_02b[j]++;
                }
            }
            rockets[i].f_029 += g_94d4;
            if (rockets[i].f_029 > (int16_t)(g_94d4 * 3))
                rockets[i].f_029 = 0;
            rockets[i].f_007++;
            rockets[i].f_005--;
        }
    }
    return done;
}

/* Draws the champions table [inferred]. */
/* 6:62b6 */
void fn_06_62b6(void)
{
    int16_t i;
    int16_t y = 0;
    int16_t w;
    int16_t maxlen;
    int16_t off;
    int16_t n;
    char buf[40];
    char line[60];
    int16_t g;
    int16_t b;

    w = min(LO16(view_size) / 2 - 20, 360);
    maxlen = min((int16_t)((w - 33) * 2) / 18, 39);
    n = 10;
    off = 0;
    if (client_height < 480) {
        off = 15;
        n = client_height / 47;
    }
    LoadString(lang_module, 0x39d, buf, 40);
    draw_letters(0, 6, RGB(255, 0, 0), LO16(view_size) / 2, HI16(view_size) / 2 + off - 175, buf);
    for (i = 0; i < n; i++) {
        y = i * 30 + HI16(view_size) / 2 + off - 130;
        int_to_str(g_6b04[i].f_2c, buf);
        if (!g_6b04[i].f_00[0])
            break;
        if (g_6b04[i].f_28 == game_score)
            g = b = 255;
        else {
            if (i < 3 && g_93a2 > 7)
                g = 255;
            else
                g = (int16_t)(i * -255) / 10 + 230;
            b = 0;
        }
        draw_letters(0, 2, PALETTERGB(255, g, b), LO16(view_size) / 2 - w + 7, y, buf);
        lstrcpy(buf, g_6b04[i].f_00);
        buf[maxlen] = 0;
        draw_letters(0, 0, PALETTERGB(255, g, b), LO16(view_size) / 2 - w + 0x2e, y, g_6b04[i].f_00);
        long_to_str(g_6b04[i].f_28, buf);
        draw_letters(0, 2, PALETTERGB(255, g, b), LO16(view_size) / 2 + w - 0x1e, y, buf);
    }
    LoadString(lang_module, 0x134, buf, 40);
    lstrcpy(line, buf);
    LoadString(lang_module, 0x80f, buf, 40);
    lstrcat(line, buf);
    lstrcat(line, ": ");
    long_to_str(game_score, buf);
    lstrcat(line, buf);
    draw_letters(0, 6, PALETTERGB(255, 255, 255), LO16(view_size) / 2, y - off / 2 + 50, line);
}

/* Fireworks: launches new rockets until fireworks_end_ms, then shows the
 * champions table [inferred]. */
/* 6:5f7a */
void fireworks_step(int16_t first)
{
    int16_t a;
    int16_t v;
    int16_t sw;
    int16_t ok;
    int16_t r1;
    int16_t r2;

    if (first)
        g_1c3c = 0;
    if (now_ms < fireworks_end_ms) {
        if (first) {
            v = rand() % 200 + 100;
            launch_rocket((rand() % 2 + 1) * 10, LO16(view_size) / 2 - 200, HI16(view_size), v, -2500,
                       32, 32, 25, 0x8c, -1);
            launch_rocket((rand() % 2 + 1) * 10, LO16(view_size) / 2 + 200, HI16(view_size), v = -v, -2500,
                       32, 32, 25, 0xc3, -1);
            fireworks_next_launch_ms = now_ms + 1700;
        }
        if (fireworks_next_launch_ms < now_ms) {
            ok = 0;
            switch (sw = rand() % 3) {
            case 0:
                ok = launch_rocket((rand() % 2 + 1) * 10, rand() % 400 + LO16(view_size) / 2 - 200,
                                HI16(view_size), 0, -2500, 32, 32, 25, rand() % 30 + 80, -1);
                break;
            case 1:
                ok = launch_rocket((rand() % 2 + 1) * 10, LO16(view_size) / 2, HI16(view_size), 300, -2500,
                                32, 32, 25, rand() % 25 + 40, rand() % 3);
                if (ok)
                    ok = launch_rocket((rand() % 2 + 1) * 10, LO16(view_size) / 2, HI16(view_size), 300, -2500,
                                    32, 32, 25, rand() % 25 + 40, rand() % 3);
                break;
            case 2:
                a = rand() % 2;
                v = rand() % LO16(view_size) + LO16(view_size);
                if (a)
                    v = -v;
                ok = launch_rocket((rand() % 2 + 1) * 10, a * LO16(view_size), HI16(view_size), v, -2500,
                                32, 32, 25, rand() % 58 + 30, 2);
                break;
            }
            if (ok) {
                if (rand() % 6 < 2 && sw != 1)
                    fireworks_next_launch_ms = now_ms + rand() % 700;
                else
                    fireworks_next_launch_ms = now_ms + rand() % 600 + 600;
            }
        }
    }
    r1 = fn_06_73f6();
    r2 = update_rockets();
    if (fireworks_end_ms < now_ms && r2 && r1 && !g_1c3c) {
        g_1c3c = g_94c4 = 1;
        fn_06_62b6();
    }
}

/* Starts the champions/fireworks screen (state 5) [inferred]. */
/* 6:5d58 */
void start_champions_screen(void)
{
    DWORD t;
    POINT p;

    if (game_state == 9)
        g_94cc = 1;
    else {
        g_94cc = 0;
        play_sound(0x6e);
    }
    sound_follow_point(LO16(view_size) / 2, HI16(view_size) / 2);
    child_windows_cmd(1);
    destroy_panel_windows();
    g_1e7c = now_ms + 30000;
    game_state = 5;
    PatBlt(main_dc, 0, 0, LO16(view_size), client_height, BLACKNESS);
    g_94d8 = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x1ccL);
    g_6b04 = (REC_2E *)GlobalLock(g_94d8);
    build_champions_list();
    if (!g_94cc && (game_score < 200000L || g_93a2 > 3))
        play_music(5, 1);
    else
        play_music(0xb, 1);
    if (!g_94cc)
        save_game(1, 1);
    if (g_94cc) {
        fireworks_end_ms = now_ms + 11000;
        fn_06_72d8(5, 5);
        p.y = 0;
        p.x = rand() % LO16(view_size) + LO16(view_size);
        launch_rocket((rand() % 2 + 1) * 10, p.y * LO16(view_size), HI16(view_size) + 100, p.x, -2500,
                   32, 32, 25, 0x26, 0);
        launch_rocket((rand() % 2 + 1) * 10, LO16(view_size), HI16(view_size) + 100, -p.x, -2500,
                   32, 32, 25, 0x15, 0);
    } else {
        if (g_93a2 > 10)
            fireworks_end_ms = now_ms;
        else {
            if (g_93a2 == 1)
                t = 8800;
            else
                t = (12 - (int32_t)g_93a2) * 600UL;
            fireworks_end_ms = now_ms + t + 1000;
        }
        fn_06_72d8(3, 5);
    }
    g_94c4 = 0;
    fireworks_step(1);
    g_1e7c = now_ms + 34000;
}

/* Starts an effect record in the 1200-byte table at DS:6b0c: a grid of
 * n x n points around (x, y) [inferred: explosion/debris cloud]. */
/* 6:78ea */
void fn_06_78ea(int16_t kind, int16_t x, int16_t y, int16_t vx, int16_t vy, int16_t size, int16_t n,
                    int16_t c)
{
    int16_t i;
    int16_t j;
    int16_t idx;
    int16_t k;

    if (!g_94dc || g_94c4)
        return;
    play_sound(0x69);
    if (size < 1000 && (rand() & 1))
        play_sound_at(8, x, y, 4);
    else
        play_sound_at(0x45, x, y, 4);
    if (g_9330 && !subgame_active && in_demons_gate && !g_913a && !object_records[14][main_ship].f_54) {
        g_88c8.x = x;
        g_88c8.y = y;
        g_88c8 = screen_to_world(g_88c8);
        create_color_brushes();
        g_9664 = g_9666 = 0;
        g_913a = 1;
        play_sound_at(0x27, g_88c8.x, g_88c8.y, 4);
        g_965e = 1;
    }
    for (k = 0; k < g_94d0; k++) {
        if (((REC_FX *)g_6b0c)[k].f_000)
            continue;
        ((REC_FX *)g_6b0c)[k].f_00a = 0;
        ((REC_FX *)g_6b0c)[k].f_008 = n;
        ((REC_FX *)g_6b0c)[k].f_001 = kind;
        ((REC_FX *)g_6b0c)[k].f_004 = c;
        ((REC_FX *)g_6b0c)[k].f_000 = 4;
        ((REC_FX *)g_6b0c)[k].f_005 = 0;
        ((REC_FX *)g_6b0c)[k].f_006 = size;
        ((REC_FX *)g_6b0c)[k].f_002 = (n + (size >> 9) - 2) & ~1;
        if (((REC_FX *)g_6b0c)[k].f_002 > g_94d6)
            ((REC_FX *)g_6b0c)[k].f_002 = g_94d6;
        if (((REC_FX *)g_6b0c)[k].f_002 < 4)
            ((REC_FX *)g_6b0c)[k].f_002 = 4;
        for (j = 0; j < ((REC_FX *)g_6b0c)[k].f_002; j++)
            for (i = 0; i < ((REC_FX *)g_6b0c)[k].f_002; i++) {
                idx = ((REC_FX *)g_6b0c)[k].f_002 * j + i;
                ((REC_FX *)g_6b0c)[k].f_24c[idx] = 0;
                ((REC_FX *)g_6b0c)[k].f_390[idx] = (int32_t)x << 8;
                ((REC_FX *)g_6b0c)[k].f_420[idx] = (int32_t)y << 8;
                ((REC_FX *)g_6b0c)[k].f_270[idx] = ((int32_t)((REC_FX *)g_6b0c)[k].f_006
                    * sin_deg((int16_t)(i * 180) / (int16_t)(((REC_FX *)g_6b0c)[k].f_002 - 1) + 90) >> 8)
                    * sin_deg((int16_t)(j * 90) / (int16_t)(((REC_FX *)g_6b0c)[k].f_002 - 1) + 45) >> 6;
                ((REC_FX *)g_6b0c)[k].f_270[idx] += (int16_t)(vx << 8);
                ((REC_FX *)g_6b0c)[k].f_300[idx] = ((int32_t)((REC_FX *)g_6b0c)[k].f_006
                    * sin_deg((int16_t)(j * 180) / (int16_t)(((REC_FX *)g_6b0c)[k].f_002 - 1) + 90) >> 8)
                    * sin_deg((int16_t)(i * 90) / (int16_t)(((REC_FX *)g_6b0c)[k].f_002 - 1) + 45) >> 6;
                ((REC_FX *)g_6b0c)[k].f_300[idx] += (int16_t)(vy << 8);
            }
        return;
    }
}

                                  
                                     

/* Copies the object records into the far ship table (DS:6e24) and the
 * current mission record (DS:69f4), then saves [inferred]. rank stays
 * uninitialised when no band matches (as in the original). */
/* 6:99b6 */
void fn_06_99b6(void)
{
    int16_t i;
    int16_t me;                     /* copy of g_9646 */
    int16_t j;
    int16_t v;
    int16_t rank = 0;
    int16_t found;

    if (wave_number > 0) {
        for (i = 0; i <= last_smart; i++) {
            if (smarts[i].pilot == -1)
                continue;
            for (j = 0; j <= last_smart; j++)
                ((REC_7C *)pilots)[smarts[i].pilot].relations[smarts[j].pilot] = smarts[i].relations[j] / 10;
            for (j = 0; j < 4; j++)
                ((REC_7C *)pilots)[smarts[i].pilot].system_pct[j] = smarts[i].system_pct[j];
            if (!smarts[i].flag)
                ((REC_7C *)pilots)[smarts[i].pilot].system_pct[0] = 0;
            for (j = 0; j < smarts[i].weapon_count; j++) {
                ((REC_7C *)pilots)[smarts[i].pilot].weapon[j] = smarts[i].weapon[j];
                ((REC_7C *)pilots)[smarts[i].pilot].ammo[j] = smarts[i].ammo[j];
            }
            ((REC_7C *)pilots)[smarts[i].pilot].weapon_count = smarts[i].weapon_count;
            fn_14_421c(i);
            ((REC_7C *)pilots)[smarts[i].pilot].f_06 = smarts[i].f_082;
            ((REC_7C *)pilots)[smarts[i].pilot].fuel_40ths = smarts[i].fuel / 40;
            ((REC_7C *)pilots)[smarts[i].pilot].f_74 = smarts[i].f_024;
            ((REC_7C *)pilots)[smarts[i].pilot].f_75 = LO8(smarts[i].f_00a);
            ((REC_7C *)pilots)[smarts[i].pilot].f_72 = smarts[i].f_0ac;
            ((REC_7C *)pilots)[smarts[i].pilot].f_73 = smarts[i].f_0ad;
            ((REC_7C *)pilots)[smarts[i].pilot].resources = smarts[i].resources;
            ((REC_7C *)pilots)[smarts[i].pilot].credit_tens = (int16_t)((smarts[i].credit = min(smarts[i].credit, 327670L)) / 10);
            v = (int16_t)((smarts[i].credit * 3 + smarts[i].strength) / 100);
            for (j = 1; j < 11; j++)
                if (g_0952[j] <= v && g_096c[j] > v) {
                    rank = j;
                    break;
                }
            ((REC_7C *)pilots)[smarts[i].pilot].f_76 = rank;
            /* bare label: resets CL's register tracking (layout only) */
            me = main_ship;
            if (!smarts[i].flag || smarts[i].f_082 < 0 || i == me) {
                for (j = 0; j < 8; j++)
                    if (((REC_297C *)dir_records)[cur_dir_record].f_1c0[j] == smarts[i].pilot)
                        ((REC_297C *)dir_records)[cur_dir_record].f_1c0[j] = -1;
            } else {
                for (j = found = 0; j < 8; j++)
                    if (((REC_297C *)dir_records)[cur_dir_record].f_1c0[j] == smarts[i].pilot)
                        found = 1;
                if (!found)
                    for (j = 0; j < 8; j++)
                        if (((REC_297C *)dir_records)[cur_dir_record].f_1c0[j] == -1) {
                            ((REC_297C *)dir_records)[cur_dir_record].f_1c0[j] = smarts[i].pilot;
                            break;
                        }
            }
        }
        player_pilot = smarts[main_ship].pilot;
        ((REC_297C *)dir_records)[cur_dir_record].f_0a3 = 0;
        ((REC_297C *)dir_records)[cur_dir_record].f_0a0 = 0;
        ((REC_297C *)dir_records)[cur_dir_record].f_0a1 = 0;
        for (i = 0; i < object_live_counts[9]; i++)
            if (!object_records[9][i].f_18)
                ((REC_297C *)dir_records)[cur_dir_record].f_0a3++;
        for (i = 0; i < object_live_counts[3]; i++) {
            if (object_records[3][i].mass == 350 && !object_records[3][i].f_18)
                ((REC_297C *)dir_records)[cur_dir_record].f_0a0++;
            if (object_records[3][i].mass == 1400 && !object_records[3][i].f_18)
                ((REC_297C *)dir_records)[cur_dir_record].f_0a1++;
        }
        for (i = 0; i < object_live_counts[8]; i++) {
            ((REC_297C *)dir_records)[cur_dir_record].f_0ae[i] = object_records[8][i].damage;
            if (g_3d50[i].f_0a == -3)
                ((REC_297C *)dir_records)[cur_dir_record].f_0ae[i] = -((REC_297C *)dir_records)[cur_dir_record].f_0ae[i];
            ((REC_297C *)dir_records)[cur_dir_record].f_0fe[i] = g_3d50[i].f_2e;
        }
    }
    save_game(1, 0);
}

/* Loads the saved game [inferred]. */
/* 6:930a */
int16_t load_game(void)
{
    int16_t i;
    int16_t j;
    HFILE hf;
    DWORD size;
    DWORD size2;
    char path[110];
    char name[20];
    char tmp[20];
    OFSTRUCT of;
    HGLOBAL h;
    REC_SAVE_seg06b *p;
    int16_t hi;
    int16_t lo;

    if (!registration_state && flow_interactive) {
        message_box_ids(main_window, 0x915, -1);
        return 0;
    }
    g_939a = get_date(1);
    g_939e = get_date(0);
    lstrcpy(path, local_dir);
    lstrcat(path, games_dir);
    if (flow_interactive) {
        GetPrivateProfileString(app_name, "Restore", "", name, 9, ini_name);
        lstrcat(path, name);
    } else
        lstrcat(path, "demogame");
    lstrcat(path, ".sav");
    hf = OpenFile(path, &of, OF_READ);
    if (hf == -1 || !(h = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 0x1a9L)))
        return 0;
    if (!(p = (REC_SAVE_seg06b *)GlobalLock(h))) {
        fn_06_9932(h, hf, 0);
        return 0;
    }
    size = GlobalSize(h);
    GlobalUnlock(h);
    if (!lread_all(hf, (char *)(p = (REC_SAVE_seg06b *)GlobalLock(h = GlobalReAlloc(h, size, GMEM_MOVEABLE | GMEM_ZEROINIT))), size)) {
        fn_06_9932(h, hf, 0);
        return 0;
    }
    if (g_95a4) {
        GlobalUnlock(g_95a4);
        GlobalFree(g_95a4);
    }
    if (dir_records_handle) {
        GlobalUnlock(dir_records_handle);
        GlobalFree(dir_records_handle);
    }
    if (!(g_95a4 = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, size = (int32_t)(int16_t)(p->f_034 + 1) * 0x7c)))
        return 0;
    if (!(pilots = GlobalLock(g_95a4))) {
        fn_06_9932(h, hf, 0);
        return 0;
    }
    size2 = GlobalSize(g_95a4);
    GlobalUnlock(g_95a4);
    if (!lread_all(hf, (char *)(pilots = GlobalLock(g_95a4 = GlobalReAlloc(g_95a4, size2, GMEM_MOVEABLE | GMEM_ZEROINIT))), size2)) {
        fn_06_9932(h, hf, 0);
        return 0;
    }
    if (!(dir_records_handle = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, size = 0x297L * p->dir_count)))
        return 0;
    if (!(dir_records = GlobalLock(dir_records_handle))) {
        fn_06_9932(h, hf, 0);
        return 0;
    }
    size2 = GlobalSize(dir_records_handle);
    GlobalUnlock(dir_records_handle);
    if (!lread_all(hf, (char *)(dir_records = GlobalLock(dir_records_handle = GlobalReAlloc(dir_records_handle, size2, GMEM_MOVEABLE | GMEM_ZEROINIT))), size2)) {
        fn_06_9932(h, hf, 0);
        return 0;
    }
    if (p->f_171 != display_size) {
        int_to_str(display_size = p->f_171, tmp);
        WritePrivateProfileString(app_name, "Size", tmp, ini_name);
        g_92e2 = 1;
    }
    g_939a = p->f_000;
    hi = p->f_01a;
    lo = (p->f_018 << 8) | p->f_019;
    g_939e = ((int32_t)hi << 16) | (uint16_t)lo;
    smarts[0].friend_attitude = p->friend_attitude;
    smarts[0].enemy_attitude = p->enemy_attitude;
    wave_number = p->wave;
    cur_dir_record = p->f_02a;
    if (!((REC_297C *)dir_records)[cur_dir_record].f_0ad)
        ((REC_297C *)dir_records)[cur_dir_record].f_0ad = 1;
    player_pilot = p->f_02c;
    g_9432 = p->f_02e;
    g_964a = p->f_030;
    dir_record_count = p->dir_count;
    g_931a = p->f_034;
    game_score = p->score;
    g_5078 = p->f_16a;
    g_93ac = p->f_166;
    g_94ca = p->f_168;
    g_9346 = p->f_18f;
    g_967c = p->f_18a;
    for (i = 0; i < 10; i++) {
        g_a14d[i] = p->f_174[i];
        g_a157[i] = p->f_17e[i];
    }
    g_a161 = p->f_188;
    g_a162 = p->f_189;
    smarts[main_ship].weapon_sel = p->weapon_sel;
    smarts[0].captured = p->captured;
    smarts[0].destroyed = p->destroyed;
    play_mode = p->f_16e;
    if (!flow_interactive)
        play_mode = 1;
    g_94ac = p->f_16f;
    g_05a8 = p->f_18b;
    lstrcpy(player_name, p->f_004);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++)
            team_relations[i][j] = p->f_036[i][j];
        for (j = 0; j < 3; j++) {
            g_4eec[i][j] = p->f_0b6[i][j];
            g_4fd0[i][j] = p->f_0e6[i][j];
            g_6b10[i][j] = p->f_116[i][j];
        }
        g_6b40[i] = p->f_146[i];
    }
    g_945c = p->f_156;
    g_945e = p->f_158;
    g_a1cd = p->f_190[0] << 7;
    g_a1cd += p->f_190[1];
    g_a1cf = p->f_190[6];
    for (i = 2; i < 6; i++)
        g_a193[i - 2] = p->f_190[i];
    g_1318 = p->f_173;
    load_master_shp();
    for (i = 0; i < g_931a; i++) {
        if (((REC_7C *)pilots)[i].team == 7)
            ((REC_7C *)pilots)[i].team = 0;
        if (((REC_7C *)pilots)[i].ship >= shp_count || (!i && !shp_offered(((REC_7C *)pilots)[i].ship)))
            ((REC_7C *)pilots)[i].ship = 1;
    }
    free_master_files();
    g_104c[0].b = g_104c[0].a = g_951c = 0;
    g_92e4 = 1;
    if (p->f_15e < 100) {
        for (i = 0; i < g_931a; i++)
            if (((REC_7C *)pilots)[i].credit_tens < -15000)
                ((REC_7C *)pilots)[i].credit_tens = (uint16_t)((REC_7C *)pilots)[i].credit_tens / 10;
            else
                ((REC_7C *)pilots)[i].credit_tens /= 10;
    }
    fn_06_9932(h, hf, 1);
    return 1;
}
