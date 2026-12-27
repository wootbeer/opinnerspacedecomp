/* The game saves where its windows were ([Inner Space] IconLeft ...) as
 * plain positions, right for the one screen size a 1994 display had.  The
 * port's screen changes size ([Port] Screen), so a window near the right
 * or bottom edge is kept as far from that edge on the new screen.
 * [Port] PlacesFor=WxH is the screen the places are for. */
#include <SDL3/SDL_stdinc.h>

#include "places.h"
#include "user.h"

#define INI "INSPACE.INI"
#define GAME_SECTION "Inner Space"
#define ICON_LEFT "IconLeft"
#define ICON_W 50

static const struct {
    const char *left, *top;
    const char *right;          /* the right edge's key, or NULL */
    const char *width, *height; /* the size's keys, or NULL */
    int w, h;                   /* else the size (Icon Watch: with a few pilots) */
} windows[] = {
    {ICON_LEFT, "IconTop", NULL, NULL, NULL, ICON_W, 150},
    {"SmLeft", "SmTop", NULL, NULL, NULL, ICON_W, 150},
    {"WatchLeft", "WatchTop", "WatchRight", NULL, NULL, 280, 74},
    {"HelpLeft", "HelpTop", NULL, NULL, NULL, 640, 365},
    {"NavLeft", "NavTop", NULL, "NavRight", "NavBottom", 560, 350},
};

static int read_place(const char *key, int *value)
{
    char text[16];

    if (!key || !GetPrivateProfileString(GAME_SECTION, key, "", text, sizeof text, INI))
        return 0;
    *value = SDL_atoi(text);
    return 1;
}

static void write_place(const char *key, int value)
{
    char text[16];

    SDL_snprintf(text, sizeof text, "%d", value);
    WritePrivateProfileString(GAME_SECTION, key, text, INI);
}

/* Position at of a window size long, on a screen was long, on one now
 * long: as far from the nearer edge, and on the screen. */
static int fitted(int at, int size, int was, int now)
{
    if (was - (at + size) < at)
        at += now - was;
    return SDL_clamp(at, 0, SDL_max(now - size, 0));
}

static void fit(int was_w, int was_h, int w, int h)
{
    size_t i;

    for (i = 0; i < SDL_arraysize(windows); i++) {
        int left, top, right, new_left, wd = windows[i].w, ht = windows[i].h;

        read_place(windows[i].width, &wd);
        read_place(windows[i].height, &ht);
        if (read_place(windows[i].left, &left)) {
            if (read_place(windows[i].right, &right))
                wd = right - left;
            new_left = fitted(left, wd, was_w, w);
            write_place(windows[i].left, new_left);
            if (windows[i].right)
                write_place(windows[i].right, new_left + wd);
        }
        if (read_place(windows[i].top, &top))
            write_place(windows[i].top, fitted(top, ht, was_h, h));
    }
}

/* The width of the screen whose right edge the Icon Watch is at (the
 * game's own place for it, 6:0000, or Modern's, wholly on the screen),
 * or 0. */
static int width_from_icons(int w, const int *widths)
{
    int left;

    if (!read_place(ICON_LEFT, &left))
        return 0;
    for (; *widths; widths++)
        if (*widths != w && (left == *widths - 48 || left == *widths - ICON_W))
            return *widths;
    return 0;
}

void places_fit(int w, int h, const int *widths)
{
    char was[32], now[32];
    int was_w = 0, was_h = 0;

    SDL_snprintf(now, sizeof now, "%dx%d", w, h);
    if (!port_setting("PlacesFor", was, sizeof was) || SDL_sscanf(was, "%dx%d", &was_w, &was_h) != 2) {
        was_w = width_from_icons(w, widths);
        was_h = h;
    }
    if (was_w > 0 && was_h > 0 && (was_w != w || was_h != h))
        fit(was_w, was_h, w, h);
    if (SDL_strcmp(was, now))
        WritePrivateProfileString("Port", "PlacesFor", now, INI);
}
