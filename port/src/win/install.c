/* What the game's installer did, for a game folder holding the master
 * disks' files (port/README.md "Settings").  On start:
 *
 * Files ending in '_' (INSPACE.EX_, ...) are put next to themselves under
 * their full names, unless that file is already there; the '_' file is
 * kept.  As LZEXPAND.DLL's LZCopy did, a file in one of Microsoft's
 * COMPRESS.EXE formats is expanded and any other file copied unchanged.
 * Formats: "SZDD" 88 F0 27 33, 'A', the name's last character (0 if not
 * stored), the expanded size (32 bits); or the older "SZ " 88 F0 27 33 D1
 * and the size.  Then LZSS: a flag byte whose bits, lowest first, mark a
 * literal byte (1) or a two-byte reference (0): position (12 bits, the
 * second byte's high nibble on top) and length (low nibble + 3) in a
 * 4096-byte window that starts filled with spaces, writing from 4096 - 16
 * (SZDD) or 4096 - 18 (the older format).  A last character not stored
 * comes from the usual extensions (.EX_ is .EXE, ...).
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

#define WINDOW 4096
#define MAX_DEPTH 3

typedef struct {
    unsigned char magic[8];
    int header;                 /* bytes before the data */
    int last_at;                /* offset of the stored last character, or -1 */
    unsigned start;             /* first window position written; 0: a plain copy */
} Format;

static const Format formats[] = {
    {{'S', 'Z', 'D', 'D', 0x88, 0xf0, 0x27, 0x33}, 14, 9, WINDOW - 16},
    {{'S', 'Z', ' ', 0x88, 0xf0, 0x27, 0x33, 0xd1}, 12, -1, WINDOW - 18},
};
static const Format plain = {{0}, 0, -1, 0};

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

/* Extensions whose last letter a file may not store. */
static const char *const extensions[] = {"EXE", "DLL", "HLP", "INI", "DRV", "FON", "TTF", "SYS", "COM",
                                         "BMP", "WAV", "MID", "TXT", "DAT", "SHP", "BOD", "SND"};

static void copy_stream(FILE *in, FILE *out)
{
    char buf[65536];
    size_t n;

    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        fwrite(buf, 1, n, out);
}

static void expand_stream(FILE *in, FILE *out, unsigned pos)
{
    unsigned char window[WINDOW];
    int flags, bit, c, hi;

    memset(window, ' ', sizeof window);
    while ((flags = getc(in)) != EOF)
        for (bit = 0; bit < 8; bit++) {
            if (flags >> bit & 1) {
                if ((c = getc(in)) == EOF)
                    return;
                putc(c, out);
                window[pos++ % WINDOW] = (unsigned char)c;
                continue;
            }
            if ((c = getc(in)) == EOF || (hi = getc(in)) == EOF)
                return;
            {
                unsigned from = (unsigned)c | (unsigned)(hi & 0xf0) << 4, n = (unsigned)(hi & 0x0f) + 3;
                while (n--) {
                    unsigned char b = window[from++ % WINDOW];
                    putc(b, out);
                    window[pos++ % WINDOW] = b;
                }
            }
        }
}

static const Format *format_of(const unsigned char *h, size_t n)
{
    size_t i;

    for (i = 0; i < SDL_arraysize(formats); i++)
        if (n >= (size_t)formats[i].header && !memcmp(h, formats[i].magic, sizeof formats[i].magic))
            return &formats[i];
    return &plain;
}

/* The last character of name (ending in '_'): stored, or from its
 * extension's usual spelling; 0 when neither. */
static int last_char(const char *name, const Format *f, const unsigned char *h)
{
    const char *dot = strrchr(name, '.');
    size_t i;

    if (f->last_at >= 0 && h[f->last_at])
        return h[f->last_at];
    if (!dot || strlen(dot) != 4)
        return 0;
    for (i = 0; i < SDL_arraysize(extensions); i++)
        if (!SDL_strncasecmp(dot + 1, extensions[i], 2))
            return extensions[i][2];
    return 0;
}

/* path (its file name: name) ends in '_': expanded to the same name with
 * its last character, in the case of the name's other letters. */
static void expand_file(const char *path, const char *name)
{
    unsigned char h[16];
    char target[1024];
    size_t len = strlen(path), got;
    const Format *f;
    FILE *in, *out;
    int last;

    if (len >= sizeof target || !(in = fopen(path, "rb")))
        return;
    got = fread(h, 1, sizeof h, in);
    f = format_of(h, got);
    if (!(last = last_char(name, f, h))) {
        SDL_Log("expand: %s does not say its full name", name);
        fclose(in);
        return;
    }
    memcpy(target, path, len + 1);
    target[len - 1] = (char)(len > 1 && islower((unsigned char)path[len - 2]) ? tolower(last) : toupper(last));
    if ((out = fopen(target, "rb"))) {
        fclose(out);
        fclose(in);
        return;
    }
    if (fseek(in, f->header, SEEK_SET) || !(out = fopen(target, "wb"))) {
        SDL_Log("expand: cannot write %s", target);
        fclose(in);
        return;
    }
    if (f->start)
        expand_stream(in, out, f->start);
    else
        copy_stream(in, out);
    fclose(out);
    fclose(in);
    SDL_Log("%s %s", f->start ? "expanded" : "copied (not compressed)", target);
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
        expand_file(path, name);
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
