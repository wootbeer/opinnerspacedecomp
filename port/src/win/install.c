/* What the game's installer did, for a game folder holding the master
 * disks' files (port/README.md "Settings").  On start:
 *
 * Files ending in '_' (the disks' INSPACE.EX_) are copied next to
 * themselves under their full names, the last letter from the usual
 * extension, unless that file is already there; the '_' file is kept.
 * The installer did this through LZEXPAND.DLL's LZCopy, which copies a
 * file that is not compressed unchanged (the disks' INSPACE.EX_ is not).
 *
 * With no SOUNDS folder (the disks' flat layout), the folders an
 * installed copy has are made and the files that live in them copied
 * there: the music and *_FX.DLL sounds to SOUNDS, the ship files to
 * SHIPS (as in an installed copy; the disks' INSTALL.INI was not read). */
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_stdinc.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "ne.h"
#include "winrt.h"
#include "platform/platform.h"

#define MAX_DEPTH 3

/* Installed folders, and where the disks' files go in them. */
static const char *const folders[] = {"SOUNDS", "SHIPS", "GAMES", "RETIRED"};
static const struct {
    const char *suffix, *folder;
} places[] = {
    {".MID", "SOUNDS"},
    {"_FX.DLL", "SOUNDS"},
    {".SHP", "SHIPS"},
    {".BOD", "SHIPS"},
};

/* The game's file types, by extension: a '_' file's full name. */
static const char *const extensions[] = {"EXE", "DLL", "HLP", "MID", "SHP", "BOD"};

/* Copies from to to; a copy that fails part way is removed, so that the
 * next start tries again. */
static int copy_file(const char *from, const char *to)
{
    char buf[65536];
    size_t n;
    int ok;
    FILE *in = fopen(from, "rb"), *out = in ? fopen(to, "wb") : NULL;

    if (!out) {
        if (in)
            fclose(in);
        return 0;
    }
    while ((n = fread(buf, 1, sizeof buf, in)) > 0 && fwrite(buf, 1, n, out) == n)
        ;
    ok = !ferror(in) && !ferror(out);
    fclose(in);
    if (fclose(out) || !ok) {
        SDL_Log("install: %s: not copied", to);
        SDL_RemovePath(to);
        return 0;
    }
    return 1;
}

/* The last letter of name (ending in '_') from its extension's usual
 * spelling; 0 when it has none. */
static int last_char(const char *name)
{
    const char *dot = strrchr(name, '.');
    size_t i;

    if (!dot || strlen(dot) != 4)
        return 0;
    for (i = 0; i < SDL_arraysize(extensions); i++)
        if (!SDL_strncasecmp(dot + 1, extensions[i], 2))
            return extensions[i][2];
    return 0;
}

/* path (its file name: name) ends in '_': copied to the same name with
 * its last letter, in the case of the name's other letters. */
static void full_name(const char *path, const char *name)
{
    char target[1024];
    size_t len = strlen(path);
    int last = last_char(name);

    if (!last) {
        SDL_Log("install: %s: no known full name", name);
        return;
    }
    if (len >= sizeof target)
        return;
    memcpy(target, path, len + 1);
    target[len - 1] = (char)(len > 1 && islower((unsigned char)path[len - 2]) ? tolower(last) : toupper(last));
    if (!SDL_GetPathInfo(target, NULL) && copy_file(path, target))
        SDL_Log("install: %s as %s", name, target + len - strlen(name));
}

static int ends_with(const char *s, const char *suffix)
{
    size_t n = strlen(s), m = strlen(suffix);

    return n >= m && !SDL_strcasecmp(s + n - m, suffix);
}

/* A file of the game folder's top: copied into its installed folder. */
static SDL_EnumerationResult SDLCALL place(void *userdata, const char *dir, const char *name)
{
    char from[1024], to[1024];
    size_t i;

    (void)userdata;
    for (i = 0; i < SDL_arraysize(places) && !ends_with(name, places[i].suffix); i++)
        ;
    if (i == SDL_arraysize(places) ||
        (size_t)SDL_snprintf(from, sizeof from, "%s%s", dir, name) >= sizeof from ||
        (size_t)SDL_snprintf(to, sizeof to, "%s%s/%s", dir, places[i].folder, name) >= sizeof to ||
        SDL_GetPathInfo(to, NULL))
        return SDL_ENUM_CONTINUE;
    if (copy_file(from, to))
        SDL_Log("install: %s to %s", name, places[i].folder);
    return SDL_ENUM_CONTINUE;
}

/* The disks' flat layout (no SOUNDS folder): the installed folders made
 * and filled. */
static void lay_out(const char *top)
{
    char path[1024];
    size_t i;

    SDL_snprintf(path, sizeof path, "%s/SOUNDS", top);
    if (SDL_GetPathInfo(path, NULL))
        return;
    for (i = 0; i < SDL_arraysize(folders); i++) {
        SDL_snprintf(path, sizeof path, "%s/%s", top, folders[i]);
        SDL_CreateDirectory(path);
    }
    SDL_EnumerateDirectory(top, place, NULL);
}

typedef struct {
    int depth;
} Walk;

static SDL_EnumerationResult SDLCALL visit(void *userdata, const char *dir, const char *name)
{
    const Walk *w = userdata;
    char path[1024];
    SDL_PathInfo info;
    size_t n;

    if ((size_t)SDL_snprintf(path, sizeof path, "%s%s", dir, name) >= sizeof path || !SDL_GetPathInfo(path, &info))
        return SDL_ENUM_CONTINUE;
    if (info.type == SDL_PATHTYPE_DIRECTORY && w->depth < MAX_DEPTH) {
        Walk sub = {w->depth + 1};
        SDL_EnumerateDirectory(path, visit, &sub);
    } else if (info.type == SDL_PATHTYPE_FILE && (n = strlen(name)) > 1 && name[n - 1] == '_') {
        full_name(path, name);
    }
    return SDL_ENUM_CONTINUE;
}

void install_from_disks(void)
{
    Walk top = {0};

    if (!SDL_EnumerateDirectory(platform_data_dir(), visit, &top))
        SDL_Log("install: cannot list %s: %s", platform_data_dir(), SDL_GetError());
    lay_out(platform_data_dir());
}

/* The files the port was made from (INSPACE.EXE v1.29.08 Plus Edition,
 * Aug 9 2000): its game logic is theirs, and it reads their data at fixed
 * places, so another version may misbehave. Size and 64-bit FNV-1a. */
static const struct {
    const char *name;
    long size;
    uint64_t fnv;
} known[] = {
    {"INSPACE.EXE", 310112, 0xb14d79a27a441616ULL},
    {"ISPACE.DLL", 108064, 0xa8d478625e9563d2ULL},
    {"ENG_LANG.DLL", 64944, 0x7de92309023f244bULL},
};

/* What the installer wrote into INSPACE.EXE (its "personalize" step):
 * the registered name and the key, left out of the fingerprint so a
 * personalised copy and the disks' own file both match. */
static const struct {
    const char *file;
    uint16_t type, id;
} personal[] = {
    {"INSPACE.EXE", 5000, 143},
    {"INSPACE.EXE", 5500, 110},
};

/* A file's size and fingerprint (FNV-1a of its bytes, the personalised
 * resources as zeros); 0 when it can't be read. */
static int fingerprint(const char *name, long *size, uint64_t *fnv)
{
    char dos[64], path[1024];
    NeFile f;
    size_t i;

    SDL_snprintf(dos, sizeof dos, "%s%s", GAME_DIR, name);
    if (!dos_to_host(dos, path, sizeof path) || !ne_open(&f, path))
        return 0;
    for (i = 0; i < SDL_arraysize(personal); i++) {
        uint32_t n;
        const uint8_t *r = ne_resource(&f, personal[i].type, NULL, personal[i].id, NULL, &n);
        if (r && !SDL_strcasecmp(personal[i].file, name))
            memset(f.data + (r - f.data), 0, n);
    }
    *size = (long)f.size;
    *fnv = 0xcbf29ce484222325ULL;
    for (i = 0; i < f.size; i++)
        *fnv = (*fnv ^ f.data[i]) * 0x100000001b3ULL;
    ne_close(&f);
    return 1;
}

/* Warns once about game files of another version: 1 to go on, 0 to quit.
 * "Play anyway" is remembered for these files ([Port] AcceptedFiles). */
int install_check_files(void)
{
    char seen[256] = "", accepted[256], text[1024];
    size_t i;
    int differ = 0;

    SDL_strlcpy(text, "These game files are not the version this port was made from "
                      "(Operation: Inner Space Plus Edition v1.29.08):\n\n", sizeof text);
    for (i = 0; i < SDL_arraysize(known); i++) {
        long size;
        uint64_t fnv;
        char line[128];

        if (!fingerprint(known[i].name, &size, &fnv) || (size == known[i].size && fnv == known[i].fnv))
            continue;
        differ = 1;
        SDL_snprintf(line, sizeof line, "%s: %ld bytes, %016llx\n", known[i].name, size, (unsigned long long)fnv);
        SDL_strlcat(text, line, sizeof text);
        SDL_strlcat(seen, line, sizeof seen);
    }
    if (!differ)
        return 1;
    SDL_Log("%s", text);
    for (i = 0; seen[i]; i++)
        seen[i] = seen[i] == '\n' ? ';' : seen[i];
    if (port_setting("AcceptedFiles", accepted, sizeof accepted) && !strcmp(accepted, seen))
        return 1;
    SDL_strlcat(text, "\nThe game may misbehave or crash. Please report these lines "
                      "so this version can be supported.", sizeof text);
    {
        static const SDL_MessageBoxButtonData buttons[] = {
            {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Play anyway"},
            {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Quit"},
        };
        const SDL_MessageBoxData box = {SDL_MESSAGEBOX_WARNING, NULL, "Inner Space", text,
                                        (int)SDL_arraysize(buttons), buttons, NULL};
        int choice = 1;

        if (SDL_ShowMessageBox(&box, &choice) && !choice)
            return 0;
    }
    WritePrivateProfileString("Port", "AcceptedFiles", seen, "INSPACE.INI");
    return 1;
}
