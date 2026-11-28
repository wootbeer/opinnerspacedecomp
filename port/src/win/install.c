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
#include <SDL3/SDL_stdinc.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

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

static void copy_stream(FILE *in, FILE *out)
{
    char buf[65536];
    size_t n;

    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        fwrite(buf, 1, n, out);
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
    FILE *in, *out;
    int last = last_char(name);

    if (!last) {
        SDL_Log("install: %s: no known full name", name);
        return;
    }
    if (len >= sizeof target)
        return;
    memcpy(target, path, len + 1);
    target[len - 1] = (char)(len > 1 && islower((unsigned char)path[len - 2]) ? tolower(last) : toupper(last));
    if (SDL_GetPathInfo(target, NULL) || !(in = fopen(path, "rb")))
        return;
    if ((out = fopen(target, "wb"))) {
        copy_stream(in, out);
        fclose(out);
        SDL_Log("install: %s as %s", name, target + len - strlen(name));
    }
    fclose(in);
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
    FILE *in, *out;
    size_t i;

    (void)userdata;
    for (i = 0; i < SDL_arraysize(places) && !ends_with(name, places[i].suffix); i++)
        ;
    if (i == SDL_arraysize(places) ||
        (size_t)SDL_snprintf(from, sizeof from, "%s%s", dir, name) >= sizeof from ||
        (size_t)SDL_snprintf(to, sizeof to, "%s%s/%s", dir, places[i].folder, name) >= sizeof to ||
        SDL_GetPathInfo(to, NULL) || !(in = fopen(from, "rb")))
        return SDL_ENUM_CONTINUE;
    if ((out = fopen(to, "wb"))) {
        copy_stream(in, out);
        fclose(out);
        SDL_Log("install: %s to %s", name, places[i].folder);
    }
    fclose(in);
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
