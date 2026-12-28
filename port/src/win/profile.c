/* Private profile (INI) files.  A bare file name (INSPACE.INI) lives in
 * the Windows folder, which is the platform's writable settings folder. */
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user.h"
#include "winrt.h"
#include "platform/platform.h"

#define MAX_LINES 1024
#define LINE_LEN 1024

typedef struct {
    int n;
    char line[MAX_LINES][LINE_LEN];
} Ini;

static void ini_path(LPCSTR file, char *out, size_t size)
{
    char dos[300];

    if (strchr(file, '\\'))
        snprintf(dos, sizeof dos, "%s", file);
    else
        snprintf(dos, sizeof dos, "%s\\%s", WIN_DIR, file);
    if (!dos_to_host(dos, out, size))
        snprintf(out, size, "%s%s", platform_data_dir(), file);
}

/* Files read once and kept while their size and time stay the same.  The
 * game reads INSPACE.INI one setting at a time. */
static struct {
    char path[1024];
    SDL_PathInfo info;
    Ini *ini;
} cache[4];
static int cache_next;

static int cache_find(const char *path)
{
    int i;

    for (i = 0; i < (int)SDL_arraysize(cache); i++)
        if (cache[i].ini && !strcmp(cache[i].path, path))
            return i;
    return -1;
}

/* What the file is on disk now: type NONE when it is missing. */
static SDL_PathInfo path_info(const char *path)
{
    SDL_PathInfo info;

    if (!SDL_GetPathInfo(path, &info))
        SDL_zero(info);
    return info;
}

static int same_info(const SDL_PathInfo *a, const SDL_PathInfo *b)
{
    return a->type == b->type && a->size == b->size && a->modify_time == b->modify_time;
}

/* The file's lines, owned by the cache. */
static Ini *ini_load(LPCSTR file)
{
    char path[1024];
    SDL_PathInfo info;
    Ini *ini;
    FILE *fp;
    int c;

    ini_path(file, path, sizeof path);
    info = path_info(path);
    c = cache_find(path);
    if (c >= 0 && same_info(&cache[c].info, &info))
        return cache[c].ini;
    if (c < 0) {
        c = cache_next;
        cache_next = (cache_next + 1) % (int)SDL_arraysize(cache);
        if (!cache[c].ini && !(cache[c].ini = malloc(sizeof *cache[c].ini)))
            return NULL;
        SDL_strlcpy(cache[c].path, path, sizeof cache[c].path);
    }
    cache[c].info = info;
    ini = cache[c].ini;
    ini->n = 0;
    fp = fopen(path, "r");
    if (!fp)
        return ini;
    while (ini->n < MAX_LINES && fgets(ini->line[ini->n], LINE_LEN, fp)) {
        char *s = ini->line[ini->n];
        size_t len = strlen(s);
        while (len && (s[len - 1] == '\n' || s[len - 1] == '\r'))
            s[--len] = 0;
        ini->n++;
    }
    fclose(fp);
    return ini;
}

/* Written whole beside the file, then put in its place: a failed write
 * leaves the old file. */
static void ini_save(const Ini *ini, LPCSTR file)
{
    char path[1024], part[1040];
    FILE *fp;
    int i, c, ok = 1;

    ini_path(file, path, sizeof path);
    SDL_snprintf(part, sizeof part, "%s.part", path);
    fp = fopen(part, "wb");
    if (!fp) {
        SDL_Log("%s: not saved (%s)", path, strerror(errno));
        if ((c = cache_find(path)) >= 0)
            cache[c].info.type = SDL_PATHTYPE_OTHER;
        return;
    }
    for (i = 0; i < ini->n; i++)
        ok &= fprintf(fp, "%s\r\n", ini->line[i]) >= 0;
    c = cache_find(path);
    if (fclose(fp) || !ok || !SDL_RenamePath(part, path)) {
        SDL_Log("%s: not saved", path);
        SDL_RemovePath(part);
        if (c >= 0)
            cache[c].info.type = SDL_PATHTYPE_OTHER;
    } else {
        static int told;
        if (!told++)
            SDL_Log("settings saved to %s", path);
        if (c >= 0)
            cache[c].info = path_info(path);
    }
}

static int same(const char *a, size_t n, const char *b)
{
    size_t i;

    for (i = 0; i < n; i++)
        if (!b[i] || toupper((unsigned char)a[i]) != toupper((unsigned char)b[i]))
            return 0;
    return b[n] == 0;
}

static const char *skip_space(const char *s)
{
    while (*s == ' ' || *s == '\t')
        s++;
    return s;
}

/* Line of [section], or -1. */
static int find_section(const Ini *ini, LPCSTR section)
{
    int i;

    for (i = 0; i < ini->n; i++) {
        const char *s = skip_space(ini->line[i]);
        const char *e = strchr(s, ']');
        if (*s == '[' && e && same(s + 1, (size_t)(e - s - 1), section))
            return i;
    }
    return -1;
}

/* Length of the key name on a line, or 0 when it is not a key line. */
static size_t key_len(const char *s)
{
    const char *eq = strchr(s, '=');
    size_t n;

    if (!eq || *s == ';' || *s == '[')
        return 0;
    n = (size_t)(eq - s);
    while (n && (s[n - 1] == ' ' || s[n - 1] == '\t'))
        n--;
    return n;
}

/* Line of key inside the section starting at sec, or -1. */
static int find_key(const Ini *ini, int sec, LPCSTR key, int *end)
{
    int i;

    for (i = sec + 1; i < ini->n; i++) {
        const char *s = skip_space(ini->line[i]);
        size_t n;
        if (*s == '[')
            break;
        n = key_len(s);
        if (n && same(s, n, key)) {
            *end = i;
            return i;
        }
    }
    *end = i;
    return -1;
}

/* INSPACE.INI settings of the game's that the port answers itself (the
 * interface's, user.c): read as its value when it has one, and a write
 * then keeps the player's own. */
static const struct {
    const char *section, *key;
    const char *(*value)(void);
} answered[] = {
    {"Inner Space", "Full", wnd_full_setting},
};

static const char *answer(LPCSTR file, LPCSTR section, LPCSTR key)
{
    const char *name = strrchr(file, '\\');
    size_t i;

    if (!section || !key || SDL_strcasecmp(name ? name + 1 : file, "INSPACE.INI"))
        return NULL;
    for (i = 0; i < SDL_arraysize(answered); i++)
        if (!SDL_strcasecmp(section, answered[i].section) && !SDL_strcasecmp(key, answered[i].key))
            return answered[i].value();
    return NULL;
}

int16_t GetPrivateProfileString(LPCSTR section, LPCSTR key, LPCSTR def, LPSTR buf, int16_t size,
                                LPCSTR file)
{
    Ini *ini = ini_load(file);
    const char *value = def ? def : "", *fixed = answer(file, section, key);
    int sec, k, end;
    size_t n;

    if (size <= 0)
        return 0;
    sec = ini ? find_section(ini, section) : -1;
    if (sec >= 0 && !key) {
        int pos = 0;
        for (k = sec + 1; k < ini->n && *skip_space(ini->line[k]) != '['; k++) {
            const char *s = skip_space(ini->line[k]);
            size_t len = key_len(s);
            if (len && pos + (int)len + 2 < size) {
                memcpy(buf + pos, s, len);
                pos += (int)len;
                buf[pos++] = 0;
            }
        }
        buf[pos] = 0;
        return (int16_t)pos;
    }
    if (sec >= 0 && (k = find_key(ini, sec, key, &end)) >= 0)
        value = skip_space(strchr(ini->line[k], '=') + 1);
    if (fixed)
        value = fixed;
    n = strlen(value);
    while (n && (value[n - 1] == ' ' || value[n - 1] == '\t'))
        n--;
    if (n > (size_t)size - 1)
        n = (size_t)size - 1;
    memmove(buf, value, n);
    buf[n] = 0;
    return (int16_t)n;
}

UINT GetPrivateProfileInt(LPCSTR section, LPCSTR key, int16_t def, LPCSTR file)
{
    char buf[32];

    if (!GetPrivateProfileString(section, key, "", buf, sizeof buf, file))
        return (UINT)def;
    return (UINT)atoi(buf);
}

BOOL WritePrivateProfileString(LPCSTR section, LPCSTR key, LPCSTR value, LPCSTR file)
{
    Ini *ini;
    int sec, k, end;

    if (answer(file, section, key))
        return 1;
    ini = ini_load(file);
    if (!ini)
        return 0;
    sec = find_section(ini, section);
    if (sec < 0) {
        if (!key || !value || ini->n + 2 >= MAX_LINES)
            return 1;
        sec = ini->n;
        snprintf(ini->line[ini->n++], LINE_LEN, "[%s]", section);
    }
    if (!key) {
        for (end = sec + 1; end < ini->n && *skip_space(ini->line[end]) != '['; end++)
            ;
        memmove(ini->line[sec], ini->line[end], (size_t)(ini->n - end) * LINE_LEN);
        ini->n -= end - sec;
    } else if ((k = find_key(ini, sec, key, &end)) >= 0) {
        if (value) {
            char line[LINE_LEN];

            snprintf(line, sizeof line, "%s=%s", key, value);
            if (!strcmp(line, ini->line[k]))
                return 1;
            SDL_strlcpy(ini->line[k], line, LINE_LEN);
        } else {
            memmove(ini->line[k], ini->line[k + 1], (size_t)(ini->n - k - 1) * LINE_LEN);
            ini->n--;
        }
    } else if (value && ini->n < MAX_LINES) {
        while (end > sec + 1 && !*skip_space(ini->line[end - 1]))
            end--;
        memmove(ini->line[end + 1], ini->line[end], (size_t)(ini->n - end) * LINE_LEN);
        snprintf(ini->line[end], LINE_LEN, "%s=%s", key, value);
        ini->n++;
    }
    ini_save(ini, file);
    return 1;
}

UINT GetProfileInt(LPCSTR section, LPCSTR key, int16_t def)
{
    return GetPrivateProfileInt(section, key, def, "WIN.INI");
}

int16_t GetProfileString(LPCSTR section, LPCSTR key, LPCSTR def, LPSTR buf, int16_t size)
{
    return GetPrivateProfileString(section, key, def, buf, size, "WIN.INI");
}

/* INSPACE.INI's settings as the 1994 installer (BACKUP.EXE, "IS
 * Installer") wrote them with its default choices: all parts, C:\SPACE\,
 * Normal difficulty and speed, full screen, the highest detail (a fast
 * machine).  The installer took Language from its disk and wrote no
 * MainShip: both as the game's own 6:06d8 writes them.  The [Port] lines
 * are examples. */
static const struct {
    const char *section, *key, *value;
} first_ini[] = {
    {"Inner Space", "SoundFX", "1"},
    {"Inner Space", "VoiceFX", "1"},
    {"Inner Space", "Music", "1"},
    {"Inner Space", "LocalPath", GAME_DIR},
    {"Inner Space", "Path", GAME_DIR},
    {"Inner Space", "ShipPath", GAME_DIR "SHIPS\\"},
    {"Inner Space", "SndPath", GAME_DIR "SOUNDS\\"},
    {"Inner Space", "Games", "GAMES"},
    {"Inner Space", "RacePath", GAME_DIR "GAMES\\"},
    {"Inner Space", "Dead", "RETIRED"},
    {"Inner Space", "Language", "ENG"},
    {"Inner Space", "MainShip", "TRANSFORMER"},
    {"Inner Space", "ThePlayer", "your name"},
    {"Inner Space", "Detail", "3"},
    {"Inner Space", "Full", "1"},
    {"Inner Space", "Complex", "2"},
    {"Inner Space", "FrameRateSet", "36"},
    {"Port", ";SoundFont", ""},
    {"Port", ";DriveD", ""},
};

/* Not installed (no INSPACE.INI, or the disks' INSPACE.INI without the
 * Path the installer added): the installer's settings written, keeping
 * any already there. */
void profile_first_start(void)
{
    char value[LINE_LEN];
    size_t i;

    if (GetPrivateProfileString("Inner Space", "Path", "", value, sizeof value, "INSPACE.INI"))
        return;
    for (i = 0; i < sizeof first_ini / sizeof first_ini[0]; i++)
        if (!GetPrivateProfileString(first_ini[i].section, first_ini[i].key, "", value, sizeof value, "INSPACE.INI"))
            WritePrivateProfileString(first_ini[i].section, first_ini[i].key, first_ini[i].value, "INSPACE.INI");
    SDL_Log("INSPACE.INI: not installed, wrote the installer's settings");
}

/* Port settings, listed in port/README.md: INSPACE.INI [Port] name=1
 * turns an option on (default off); port_setting gives a value (a host
 * path) and its length, 0 when not set. */
int port_option(const char *name)
{
    return (int16_t)GetPrivateProfileInt("Port", name, 0, "INSPACE.INI") != 0;
}

int port_setting(const char *name, char *buf, int size)
{
    return GetPrivateProfileString("Port", name, "", buf, (int16_t)(size < 0x7fff ? size : 0x7fff), "INSPACE.INI");
}

/* [Port] DefendersFrom, read as each wave is set up (9:5cca): the icons'
 * defenders of that wave, 1994's count from the wave named on, none
 * before it, none at all for Never or 0; not set, always 1994's. */
int port_defenders_per_icon(int count, int wave)
{
    char value[16];
    char *end;
    long from;

    if (!port_setting("DefendersFrom", value, sizeof value))
        return count;
    from = SDL_strtol(value, &end, 10);
    if (end == value)
        from = SDL_strcasecmp(value, "Never") ? 1 : 0;
    return from > 0 && wave >= from ? count : 0;
}

/* [Port] MaxLaps, read as a wave's race is set up (9:3202): the longest
 * race, 5 or 1 (the lap counts the race records keep); not set or any
 * other value, 1994's laps. */
int port_race_laps(int laps)
{
    char value[16];
    long most;

    if (!port_setting("MaxLaps", value, sizeof value))
        return laps;
    most = SDL_strtol(value, NULL, 10);
    return (most == 1 || most == 5) && laps > most ? (int)most : laps;
}
