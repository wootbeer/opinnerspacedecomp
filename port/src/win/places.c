/* The game saves where its windows were ([Inner Space] IconLeft ...) as
 * plain positions, right for the one screen size a 1994 display had.  The
 * port's screen changes size ([Port] Screen), so a window is put where it
 * was in proportion: at an edge or in the middle it stays there.
 * [Port] PlacesScreen=WxH is the screen the places are for. */
#include <SDL3/SDL_stdinc.h>

#include "places.h"
#include "user.h"
#include "video.h"

#define INI "INSPACE.INI"
#define GAME_SECTION "Inner Space"
#define ICON_LEFT "IconLeft"
#define ICON_W 50
#define KEY "PlacesScreen"
#define OLD_KEY "PlacesFor"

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
 * long: the same share of the room beside it, and on the screen. */
static int fitted(int at, int size, int was, int now)
{
    int room = SDL_max(now - size, 0);

    if (was > size)
        at = (at * room + (was - size) / 2) / (was - size);
    return SDL_clamp(at, 0, room);
}

/* A saved window's place and size; 0 when the INI has none. */
static int read_window(size_t i, VideoRect *r)
{
    int right;

    r->w = windows[i].w;
    r->h = windows[i].h;
    read_place(windows[i].width, &r->w);
    read_place(windows[i].height, &r->h);
    if (!read_place(windows[i].left, &r->x) || !read_place(windows[i].top, &r->y))
        return 0;
    if (read_place(windows[i].right, &right))
        r->w = right - r->x;
    return 1;
}

static void write_window(size_t i, const VideoRect *r)
{
    write_place(windows[i].left, r->x);
    write_place(windows[i].top, r->y);
    if (windows[i].right)
        write_place(windows[i].right, r->x + r->w);
}

static void fit(int was_w, int was_h, int w, int h)
{
    VideoRect r;
    size_t i;

    for (i = 0; i < SDL_arraysize(windows); i++)
        if (read_window(i, &r)) {
            r.x = fitted(r.x, r.w, was_w, w);
            r.y = fitted(r.y, r.h, was_h, h);
            write_window(i, &r);
        }
}

/* Builds that wrote PlacesFor pushed windows into the bottom right corner
 * of the screen w x h: those are put in its middle. */
static void leave_corner(int w, int h)
{
    VideoRect r;
    size_t i;

    for (i = 0; i < SDL_arraysize(windows); i++)
        if (read_window(i, &r) && r.x + r.w >= w && r.y + r.h >= h) {
            r.x = SDL_max((w - r.w) / 2, 0);
            r.y = SDL_max((h - r.h) / 2, 0);
            write_window(i, &r);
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
    if (port_setting(OLD_KEY, was, sizeof was)) {
        if (SDL_sscanf(was, "%dx%d", &was_w, &was_h) == 2)
            leave_corner(was_w, was_h);
        WritePrivateProfileString("Port", OLD_KEY, NULL, INI);
    } else if (port_setting(KEY, was, sizeof was))
        SDL_sscanf(was, "%dx%d", &was_w, &was_h);
    else {
        was_w = width_from_icons(w, widths);
        was_h = h;
    }
    if (was_w > 0 && was_h > 0 && (was_w != w || was_h != h))
        fit(was_w, was_h, w, h);
    if (!port_setting(KEY, was, sizeof was) || SDL_strcmp(was, now))
        WritePrivateProfileString("Port", KEY, now, INI);
}
