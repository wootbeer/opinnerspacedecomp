/* Files left compressed by the game's master disks (INSPACE.EX_, ...):
 * Microsoft's COMPRESS.EXE format ("SZDD"), which the installer expanded
 * through LZEXPAND.DLL.  On start every such file in the game folder and
 * its subfolders is expanded next to itself under its full name, unless
 * that file is already there; the compressed file is kept.
 *
 * Format: "SZDD" 88 F0 27 33, 'A', the name's last character (0 if not
 * stored), the expanded size (32 bits); then LZSS: a flag byte whose bits,
 * lowest first, mark a literal byte (1) or a two-byte reference (0):
 * position (12 bits, the second byte's high nibble on top) and length
 * (low nibble + 3) in a 4096-byte window that starts filled with spaces,
 * writing from 4096 - 16. */
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "winrt.h"
#include "platform/platform.h"

#define WINDOW 4096
#define HEADER 14
#define MAX_DEPTH 3

static const unsigned char magic[8] = {'S', 'Z', 'D', 'D', 0x88, 0xf0, 0x27, 0x33};

static void expand_stream(FILE *in, FILE *out)
{
    unsigned char window[WINDOW];
    unsigned pos = WINDOW - 16;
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

/* path ends in '_': expanded to the same name with its stored last
 * character, in the case of the name's other letters. */
static void expand_file(const char *path)
{
    unsigned char h[HEADER];
    char target[1024];
    size_t len = strlen(path);
    FILE *in, *out;
    int last, lower;

    if (len >= sizeof target || !(in = fopen(path, "rb")))
        return;
    if (fread(h, 1, HEADER, in) != HEADER || memcmp(h, magic, sizeof magic) || !h[9]) {
        fclose(in);
        return;
    }
    lower = len > 1 && islower((unsigned char)path[len - 2]);
    last = lower ? tolower(h[9]) : toupper(h[9]);
    memcpy(target, path, len + 1);
    target[len - 1] = (char)last;
    if ((out = fopen(target, "rb"))) {
        fclose(out);
        fclose(in);
        return;
    }
    if (!(out = fopen(target, "wb"))) {
        fclose(in);
        return;
    }
    expand_stream(in, out);
    fclose(out);
    fclose(in);
    SDL_Log("expanded %s", target);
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
        expand_file(path);
    }
    return SDL_ENUM_CONTINUE;
}

void expand_compressed(void)
{
    Walk top = {0};

    SDL_EnumerateDirectory(platform_data_dir(), visit, &top);
}
