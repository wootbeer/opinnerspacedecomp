#include "video.h"
#include "effects.h"
#include "scale2x.h"
#include "platform/platform.h"
#include "win/tween.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

static const char *title;
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static Framebuffer fb;
static int pending;             /* finished, not shown yet */
static uint64_t shown;          /* when the last picture went out */
static uint64_t refresh;        /* the display's refresh period (ns) */

/* --frame-stats: the pictures of the current 5 seconds. */
#define STATS_NS (5 * (uint64_t)SDL_NS_PER_SECOND)
#define STATS_MAX 8192
static struct {
    int on;
    uint64_t start, cpu, last;  /* the period's start, processor time then; the last picture */
    int frames, shown;
    uint64_t present_ns;        /* in present() */
    float ms[STATS_MAX];        /* time from the picture before, of up to STATS_MAX */
} stats;

/* The picture's place in the window's pixels. */
typedef struct {
    int x, y, w, h;
} Place;

typedef struct {
    const char *value, *label;
} Named;

/* Window: the host window, not the game's own "full screen". */
static const struct WindowMode {
    Named name;
    int full;
} windows[] = {
    {{"Windowed", "Windowed"}, 0},
    {{"Fullscreen", "Fullscreen"}, 1},
};

/* Scale: the picture's scale on each axis from the window's size over
 * the picture's on each (rx, ry) and the smaller of them (best). */
static void whole(float best, float rx, float ry, float *sx, float *sy);
static void fit(float best, float rx, float ry, float *sx, float *sy);
static void stretch(float best, float rx, float ry, float *sx, float *sy);

static const struct Scale {
    Named name;
    void (*size)(float best, float rx, float ry, float *sx, float *sy);
} scales[] = {
    {{"Whole", "Whole numbers"}, whole},
    {{"Fit", "Fit"}, fit},
    {{"Stretch", "Stretch"}, stretch},
};

/* Filter: the picture may first have its corners rounded (scale2x.h);
 * then the scaling's last step, after an optional sharp upscale to the
 * whole multiple that covers the place; then scanlines and an aperture grille
 * multiplied over the picture at the window's resolution, and the
 * picture added back faintly for the brightness they take. */
static const struct Filter {
    Named name;
    int round, prescale;
    SDL_ScaleMode last;
    float scan, mask, glow;     /* depths, 0 for none */
} filters[] = {
    {{"SharpSmooth", "Even pixels"}, 0, 1, SDL_SCALEMODE_LINEAR, 0, 0, 0},
    {{"Sharp", "Sharp"}, 0, 0, SDL_SCALEMODE_NEAREST, 0, 0, 0},
    {{"Smooth", "Smooth"}, 0, 0, SDL_SCALEMODE_LINEAR, 0, 0, 0},
    {{"Round", "Round edges"}, 1, 1, SDL_SCALEMODE_LINEAR, 0, 0, 0},
    {{"Scanlines", "Scanlines"}, 0, 1, SDL_SCALEMODE_LINEAR, 0.5f, 0, 0.2f},
    {{"CRT", "CRT"}, 0, 1, SDL_SCALEMODE_LINEAR, 0.45f, 0.3f, 0.35f},
};

/* Colours: each palette colour's saturation about its grey, then the
 * tint's red, green and blue. */
static const struct Look {
    Named name;
    float saturation;
    float tint[3];
} looks[] = {
    {{"1994", "1994"}, 1, {1, 1, 1}},
    {{"Vivid", "Vivid"}, 1.35f, {1, 1, 1}},
    {{"Soft", "Soft"}, 0.7f, {1, 1, 1}},
    {{"Warm", "Warm"}, 1.05f, {1.06f, 1, 0.86f}},
    {{"Cool", "Cool"}, 1.05f, {0.9f, 1, 1.08f}},
    {{"Grey", "Grey monitor"}, 0, {1, 1, 1}},
    {{"Amber", "Amber monitor"}, 0, {1, 0.72f, 0.2f}},
    {{"Green", "Green monitor"}, 0, {0.3f, 1, 0.4f}},
};

/* Brightness: the exponent on each palette colour. */
static const struct Brightness {
    Named name;
    float gamma;
} brightnesses[] = {
    {{"1994", "1994"}, 1},
    {{"Darker", "Darker"}, 1.2f},
    {{"Brighter", "Brighter"}, 0.85f},
    {{"Brightest", "Brightest"}, 0.7f},
};

/* Bloom: a glow added around the picture's bright pixels, strength
 * times its blurred bright pass (GPU effects only, effects.h). */
static const struct Bloom {
    Named name;
    float strength;
} blooms[] = {
    {{"Off", "Off"}, 0},
    {{"Light", "Light"}, 0.35f},
    {{"Strong", "Strong"}, 0.5f},
};

#define TITLE_BAND 40           /* the part of a window that must be on a display */

static int chosen[VIDEO_OPTIONS];
static int applied[VIDEO_OPTIONS];      /* chosen[] has taken effect */

static void apply_window(void);
static void apply_effects(void);
static int always(void);

static const struct {
    const void *table;
    size_t size;                /* of an entry, whose first member is its Named */
    int count;
    int (*offered)(void);       /* choices past the first can be had */
    void (*apply)(void);        /* on a change, or NULL */
} options[VIDEO_OPTIONS] = {
    [VIDEO_WINDOW] = {windows, sizeof windows[0], SDL_arraysize(windows), always, apply_window},
    [VIDEO_SCALE] = {scales, sizeof scales[0], SDL_arraysize(scales), always, NULL},
    [VIDEO_FILTER] = {filters, sizeof filters[0], SDL_arraysize(filters), always, NULL},
    [VIDEO_COLOURS] = {looks, sizeof looks[0], SDL_arraysize(looks), always, NULL},
    [VIDEO_BRIGHTNESS] = {brightnesses, sizeof brightnesses[0], SDL_arraysize(brightnesses), always, NULL},
    [VIDEO_BLOOM] = {blooms, sizeof blooms[0], SDL_arraysize(blooms), effects_possible, apply_effects},
};

/* Textures made for the screen and the current place: the sharp upscale, the scanlines
 * (one column) and the grille (one row). */
static struct {
    SDL_Texture *round;         /* the picture with rounded corners, twice its size */
    SDL_Texture *big, *scan, *mask;
    int big_w, big_h, scan_h, mask_w;
    float scan_depth, mask_depth;
} made;

#define WINDOW_SHARE 0.9f       /* of the desktop, for a screen larger than it: room for a title bar */
static VideoRect windowed, first;
static int settled;             /* first is known */
static int effects;             /* the renderer is effects_open's */

/* The hidden window and its renderer, SDL's choice or the GPU effects'. */
static int open_window(int with_effects)
{
    SDL_WindowFlags flags = SDL_WINDOW_HIDDEN | (platform_full_screen() ? SDL_WINDOW_FULLSCREEN : SDL_WINDOW_RESIZABLE);

    window = SDL_CreateWindow(title, windowed.w, windowed.h, flags | (with_effects ? SDL_WINDOW_VULKAN : 0));
    if (!window)
        return 0;
    renderer = with_effects ? effects_open(window) : SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        SDL_DestroyWindow(window);
        return 0;
    }
    effects = with_effects;
    /* A present waiting for the display's refresh would hold up the
     * game, whose pace is its own (NOTES-port.md "Game speed"). */
    SDL_SetRenderVSync(renderer, 0);
    SDL_Log("video: %s renderer%s", SDL_GetRendererName(renderer), effects ? " with effects" : "");
    return 1;
}

int video_open(const char *name, int width, int height)
{
    title = name;
    windowed = (VideoRect){VIDEO_NOWHERE, VIDEO_NOWHERE, width, height};
    return open_window(0) && video_set_screen(width, height);
}

static SDL_Texture *screen_texture(int width, int height)
{
    return SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
}

/* A bloom chosen before the window is first shown (INSPACE.INI at start)
 * makes the window again for the GPU effects; later, it waits for the next
 * start unless they are on.  Without them the window stays as it is. */
static void apply_effects(void)
{
    SDL_Window *old_window = window;
    SDL_Renderer *old_renderer = renderer;

    if (effects || blooms[chosen[VIDEO_BLOOM]].strength <= 0 || !(SDL_GetWindowFlags(window) & SDL_WINDOW_HIDDEN))
        return;
    if (!open_window(1)) {
        window = old_window;
        renderer = old_renderer;
        return;
    }
    SDL_zero(made);
    SDL_DestroyRenderer(old_renderer); /* and its textures */
    SDL_DestroyWindow(old_window);
    texture = screen_texture(fb.width, fb.height);
    apply_window();
}

int video_display_size(int *width, int *height)
{
    const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window));
    int w, h;

    if (!mode)
        return 0;
    w = (int)SDL_lroundf(mode->w * mode->pixel_density);
    h = (int)SDL_lroundf(mode->h * mode->pixel_density);
    *width = SDL_max(w, h);
    *height = SDL_min(w, h);
    return 1;
}

/* The window at a screen's size, or in its shape where the desktop has
 * less room. */
static void size_window(int width, int height)
{
    SDL_Rect room;
    float fit = 1;

    if (SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(window), &room) && room.w > 0 && room.h > 0)
        fit = SDL_min(1, WINDOW_SHARE * SDL_min((float)room.w / width, (float)room.h / height));
    windowed.w = SDL_max((int)(width * fit), 1);
    windowed.h = SDL_max((int)(height * fit), 1);
    SDL_SetWindowSize(window, windowed.w, windowed.h);
}

int video_set_screen(int width, int height)
{
    uint8_t *pixels = calloc((size_t)width * height, 1);
    SDL_Texture *t = screen_texture(width, height);

    if (!pixels || !t) {
        free(pixels);
        SDL_DestroyTexture(t);
        return 0;
    }
    free(fb.pixels);
    SDL_DestroyTexture(texture);
    SDL_DestroyTexture(made.big);
    SDL_DestroyTexture(made.round);
    made.big = made.round = NULL;
    fb.pixels = pixels;
    texture = t;
    if (windowed.w == fb.width && windowed.h == fb.height)
        size_window(width, height);
    fb.width = width;
    fb.height = height;
    return 1;
}

static void whole(float best, float rx, float ry, float *sx, float *sy)
{
    (void)rx;
    (void)ry;
    *sx = *sy = best >= 1 ? SDL_floorf(best) : best;
}

static void fit(float best, float rx, float ry, float *sx, float *sy)
{
    (void)rx;
    (void)ry;
    *sx = *sy = best;
}

static void stretch(float best, float rx, float ry, float *sx, float *sy)
{
    (void)best;
    *sx = rx;
    *sy = ry;
}

static int always(void)
{
    return 1;
}

static const Named *named(int option, int i)
{
    return (const Named *)((const char *)options[option].table + (size_t)i * options[option].size);
}

int video_choice(int option, int i, const char **value, const char **label)
{
    if (option < 0 || option >= VIDEO_OPTIONS || i < 0 || i >= options[option].count ||
        (i > 0 && !options[option].offered()))
        return 0;
    *value = named(option, i)->value;
    *label = named(option, i)->label;
    return 1;
}

static void note_windowed(void)
{
    if (SDL_GetWindowFlags(window) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED |
                                      SDL_WINDOW_HIDDEN))
        return;
    SDL_GetWindowPosition(window, &windowed.x, &windowed.y);
    SDL_GetWindowSize(window, &windowed.w, &windowed.h);
}

static void apply_window(void)
{
    int full = platform_full_screen() || windows[chosen[VIDEO_WINDOW]].full;

    if (full)
        note_windowed();
    SDL_SetWindowFullscreen(window, full);
}

void video_set(int option, const char *value)
{
    int i, was;

    if (option < 0 || option >= VIDEO_OPTIONS)
        return;
    was = chosen[option];
    chosen[option] = 0;
    for (i = 0; i < options[option].count; i++)
        if (value && !SDL_strcasecmp(value, named(option, i)->value))
            chosen[option] = i;
    if (applied[option] && chosen[option] == was)
        return;
    applied[option] = 1;
    if (options[option].apply)
        options[option].apply();
    pending = 1;
}

const char *video_toggle_window(void)
{
    const char *value = windows[!windows[chosen[VIDEO_WINDOW]].full].name.value;

    video_set(VIDEO_WINDOW, value);
    return value;
}

/* A window at r can be seen and dragged: some of its top edge is on a
 * display (the one it was saved on may be gone). */
static int reachable(const VideoRect *r)
{
    SDL_Rect top = {r->x, r->y, r->w > 0 ? r->w : windowed.w, TITLE_BAND}, room, seen;
    int i, n = 0, found = 0;
    SDL_DisplayID *displays = SDL_GetDisplays(&n);

    for (i = 0; i < n && !found; i++)
        found = SDL_GetDisplayUsableBounds(displays[i], &room) && SDL_GetRectIntersection(&top, &room, &seen) &&
                seen.w >= TITLE_BAND;
    SDL_free(displays);
    return found;
}

void video_place_window(VideoRect r)
{
    if (r.w > 0 && r.h > 0) {
        windowed.w = r.w;
        windowed.h = r.h;
        SDL_SetWindowSize(window, r.w, r.h);
    }
    if (r.x != VIDEO_NOWHERE && r.y != VIDEO_NOWHERE && reachable(&r)) {
        windowed.x = r.x;
        windowed.y = r.y;
        SDL_SetWindowPosition(window, r.x, r.y);
    }
    SDL_ShowWindow(window);
}

int video_window_moved(VideoRect *r)
{
    note_windowed();
    *r = windowed;
    return settled && SDL_memcmp(&windowed, &first, sizeof first) != 0;
}

static int by_value(const void *a, const void *b)
{
    float x = *(const float *)a, y = *(const float *)b;

    return (x > y) - (x < y);
}

static void stats_report(uint64_t now)
{
    int n = stats.frames < STATS_MAX ? stats.frames : STATS_MAX;
    double s = (double)(now - stats.start) / SDL_NS_PER_SECOND;
    double cpu = (double)(platform_cpu_ns() - stats.cpu) / SDL_NS_PER_SECOND;

    if (n) {
        qsort(stats.ms, (size_t)n, sizeof stats.ms[0], by_value);
        SDL_Log("frame-stats: %.1f fps over %.1f s (%d frames, %d shown), frame time p50 %.2f "
                "p95 %.2f p99 %.2f max %.2f ms, cpu %.0f%%, present %.2f ms",
                stats.frames / s, s, stats.frames, stats.shown, stats.ms[n / 2],
                stats.ms[n * 95 / 100], stats.ms[n * 99 / 100], stats.ms[n - 1], 100 * cpu / s,
                stats.shown ? (double)stats.present_ns / stats.shown / SDL_NS_PER_MS : 0.0);
    }
    stats.start = now;
    stats.cpu = platform_cpu_ns();
    stats.frames = stats.shown = 0;
    stats.present_ns = 0;
}

static void stats_frame(uint64_t now)
{
    if (!stats.on)
        return;
    if (stats.last) {
        if (stats.frames < STATS_MAX)
            stats.ms[stats.frames] = (float)(now - stats.last) / SDL_NS_PER_MS;
        stats.frames++;
    } else
        stats_report(now);
    stats.last = now;
    if (now - stats.start >= STATS_NS)
        stats_report(now);
}

void video_frame_stats(void)
{
    stats.on = 1;
}

int video_frame_stats_on(void)
{
    return stats.on;
}

void video_minimize(void)
{
    SDL_MinimizeWindow(window);
}

void video_restore(void)
{
    SDL_RestoreWindow(window);
}

void video_close(void)
{
    if (stats.on)
        stats_report(platform_time_ns());
    free(fb.pixels);
    fb.pixels = NULL;
    SDL_DestroyTexture(made.round);
    SDL_DestroyTexture(made.big);
    SDL_DestroyTexture(made.scan);
    SDL_DestroyTexture(made.mask);
    SDL_DestroyTexture(texture);
    effects_close();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}

Framebuffer *video_framebuffer(void)
{
    return &fb;
}

static Place place(void)
{
    int w = fb.width, h = fb.height;
    float rx, ry, sx, sy;
    Place p;

    SDL_GetRenderOutputSize(renderer, &w, &h);
    rx = (float)SDL_max(w, 1) / fb.width;
    ry = (float)SDL_max(h, 1) / fb.height;
    scales[chosen[VIDEO_SCALE]].size(SDL_min(rx, ry), rx, ry, &sx, &sy);
    p.w = SDL_max((int)SDL_lroundf(sx * fb.width), 1);
    p.h = SDL_max((int)SDL_lroundf(sy * fb.height), 1);
    p.x = (w - p.w) / 2;
    p.y = (h - p.h) / 2;
    return p;
}

/* --present-frames DIR: every picture presented, numbered, as PPM; the
 * framebuffer too when a new one is first shown. */
static struct {
    const char *dir;
    int n;
} frames;

void video_present_frames(const char *dir)
{
    frames.dir = dir;
}

static void save_pixels(const uint8_t *px, const char *kind)
{
    char path[1024];
    FILE *f;
    int i, n = fb.width * fb.height;

    SDL_snprintf(path, sizeof path, "%s/%05d-%s.ppm", frames.dir, frames.n, kind);
    if (!(f = fopen(path, "wb")))
        return;
    fprintf(f, "P6\n%d %d\n255\n", fb.width, fb.height);
    for (i = 0; i < n; i++) {
        Rgb c = fb.palette[px[i]];
        fputc(c.r, f);
        fputc(c.g, f);
        fputc(c.b, f);
    }
    fclose(f);
}

/* The palette as shown, with Colours and Brightness. */
static void shown_palette(Uint32 rgb[256])
{
    const struct Look *look = &looks[chosen[VIDEO_COLOURS]];
    float gamma = brightnesses[chosen[VIDEO_BRIGHTNESS]].gamma;
    int i, k, plain = !chosen[VIDEO_COLOURS] && !chosen[VIDEO_BRIGHTNESS];

    for (i = 0; i < 256; i++) {
        Rgb p = fb.palette[i];
        float c[3] = {p.r / 255.0f, p.g / 255.0f, p.b / 255.0f};
        float y = 0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2];

        rgb[i] = plain ? (Uint32)p.r << 16 | (Uint32)p.g << 8 | p.b : 0;
        for (k = 0; k < 3 && !plain; k++) {
            float v = SDL_clamp((y + (c[k] - y) * look->saturation) * look->tint[k], 0.0f, 1.0f);
            rgb[i] = rgb[i] << 8 | (Uint32)SDL_lroundf(255 * SDL_powf(v, gamma));
        }
    }
}

/* pic as the texture filters[].round draws from: its corners rounded. */
static void upload_round(const uint8_t *pic, const Uint32 rgb[256])
{
    void *dst;
    int pitch, y;

    if (!made.round)
        made.round = screen_texture(2 * fb.width, 2 * fb.height);
    if (!made.round || !SDL_LockTexture(made.round, NULL, &dst, &pitch))
        return;
    for (y = 0; y < fb.height; y++) {
        const uint8_t *row = pic + (size_t)y * fb.width;
        Uint32 *out = (Uint32 *)((Uint8 *)dst + (size_t)2 * y * pitch);
        scale2x_row(y ? row - fb.width : row, row, y + 1 < fb.height ? row + fb.width : row, fb.width, rgb, out,
                    (Uint32 *)((Uint8 *)out + pitch));
    }
    SDL_UnlockTexture(made.round);
}

static void upload(void)
{
    const uint8_t *pic = tween_picture(&fb, platform_time_ns());
    Uint32 rgb[256];
    void *dst;
    int pitch, x, y;

    if (!pic)
        pic = fb.pixels;
    if (frames.dir) {
        if (pending)
            save_pixels(fb.pixels, "step");
        save_pixels(pic, pic == fb.pixels ? "shown" : "tween");
        frames.n++;
    }
    shown_palette(rgb);
    if (filters[chosen[VIDEO_FILTER]].round)
        upload_round(pic, rgb);
    if (!SDL_LockTexture(texture, NULL, &dst, &pitch))
        return;
    for (y = 0; y < fb.height; y++) {
        Uint32 *row = (Uint32 *)((Uint8 *)dst + (size_t)y * pitch);
        const uint8_t *src = pic + (size_t)y * fb.width;
        for (x = 0; x < fb.width; x++)
            row[x] = rgb[src[x]];
    }
    SDL_UnlockTexture(texture);
}

/* A texture of w x h pixels of one grey or colour each, from fn. */
static SDL_Texture *pattern(int w, int h, Uint32 (*fn)(int i, int n, float depth), float depth)
{
    SDL_Texture *t = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STATIC, w, h);
    Uint32 *px = t ? malloc((size_t)w * h * sizeof *px) : NULL;
    int i, n = w * h;

    if (!px) {
        SDL_DestroyTexture(t);
        return NULL;
    }
    for (i = 0; i < n; i++)
        px[i] = fn(i, n, depth);
    SDL_UpdateTexture(t, NULL, px, w * (int)sizeof *px);
    free(px);
    SDL_SetTextureScaleMode(t, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_MOD);
    return t;
}

static Uint32 grey(float v)
{
    Uint32 c = (Uint32)SDL_lroundf(255 * SDL_clamp(v, 0.0f, 1.0f));

    return c << 16 | c << 8 | c;
}

/* Window row i of n over the picture's rows: bright near a row's upper
 * middle, dark at its lower edge (at 2x one bright and one dark row). */
static Uint32 scanline(int i, int n, float depth)
{
    float t = (i + 0.5f) * fb.height / n, f = t - SDL_floorf(t);
    float beam = SDL_expf(-((f - 0.35f) / 0.35f) * ((f - 0.35f) / 0.35f));

    return grey(1 - depth * (1 - beam));
}

/* Window column i: red, green and blue stripes in turn. */
static Uint32 grille(int i, int n, float depth)
{
    Uint32 dim = grey(1 - depth) & 0xff, c[3] = {dim, dim, dim};

    (void)n;
    c[i % 3] = 0xff;
    return c[0] << 16 | c[1] << 8 | c[2];
}

static void remake(SDL_Texture **t, int *had, int want, float *had_depth, float depth, SDL_Texture *(*make)(int, float))
{
    if (*t && *had == want && *had_depth == depth)
        return;
    SDL_DestroyTexture(*t);
    *t = make(want, depth);
    *had = want;
    *had_depth = depth;
}

static SDL_Texture *make_scan(int h, float depth)
{
    return pattern(1, h, scanline, depth);
}

static SDL_Texture *make_mask(int w, float depth)
{
    return pattern(w, 1, grille, depth);
}

/* pic n times its size, pixels doubled (no blur), or pic itself when that
 * fails or n is 1. */
static SDL_Texture *upscaled(SDL_Texture *pic, int n)
{
    int w = pic->w * n, h = pic->h * n;

    if (n < 2)
        return pic;
    if (!made.big || made.big_w != w || made.big_h != h) {
        SDL_DestroyTexture(made.big);
        made.big = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, w, h);
        made.big_w = w;
        made.big_h = h;
    }
    if (!made.big || !SDL_SetRenderTarget(renderer, made.big))
        return pic;
    SDL_SetTextureScaleMode(pic, SDL_SCALEMODE_NEAREST);
    SDL_RenderTexture(renderer, pic, NULL, NULL);
    SDL_SetRenderTarget(renderer, NULL);
    return made.big;
}

static void overlay(SDL_Texture *t, const SDL_FRect *dst)
{
    if (t)
        SDL_RenderTexture(renderer, t, NULL, dst);
}

static int (*ui_source)(VideoRect *out, int max);

void video_ui_source(int (*rects)(VideoRect *out, int max))
{
    ui_source = rects;
}

static void bloom(const SDL_FRect *dst)
{
    VideoRect r[EFFECTS_UI];
    SDL_Rect ui[EFFECTS_UI];
    int i, n = ui_source ? ui_source(r, EFFECTS_UI) : 0;

    for (i = 0; i < n; i++)
        ui[i] = (SDL_Rect){r[i].x, r[i].y, r[i].w, r[i].h};
    effects_bloom(texture, dst, blooms[chosen[VIDEO_BLOOM]].strength, ui, n);
}

static void draw(void)
{
    const struct Filter *f = &filters[chosen[VIDEO_FILTER]];
    Place p = place();
    SDL_FRect dst = {(float)p.x, (float)p.y, (float)p.w, (float)p.h};
    SDL_Texture *pic = f->round && made.round ? made.round : texture;
    int n = SDL_min(p.w / pic->w, p.h / pic->h);
    int exact = p.w == n * pic->w && p.h == n * pic->h;

    if (f->prescale && !exact)
        pic = upscaled(pic, SDL_max((p.w + pic->w - 1) / pic->w, (p.h + pic->h - 1) / pic->h));
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
    SDL_SetTextureScaleMode(pic, exact ? SDL_SCALEMODE_NEAREST : f->last);
    SDL_RenderTexture(renderer, pic, NULL, &dst);
    if (f->scan > 0) {
        remake(&made.scan, &made.scan_h, p.h, &made.scan_depth, f->scan, make_scan);
        overlay(made.scan, &dst);
    }
    if (f->mask > 0) {
        remake(&made.mask, &made.mask_w, p.w, &made.mask_depth, f->mask, make_mask);
        overlay(made.mask, &dst);
    }
    if (f->glow > 0) {
        SDL_SetTextureBlendMode(pic, SDL_BLENDMODE_ADD);
        SDL_SetTextureColorModFloat(pic, f->glow, f->glow, f->glow);
        SDL_RenderTexture(renderer, pic, NULL, &dst);
        SDL_SetTextureBlendMode(pic, SDL_BLENDMODE_NONE);
        SDL_SetTextureColorModFloat(pic, 1, 1, 1);
    }
    bloom(&dst);
}

static void present(void)
{
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
    uint64_t start = platform_time_ns();

    if (!settled) {
        note_windowed();
        first = windowed;
        settled = 1;
    }
    upload();
    draw();
    SDL_RenderPresent(renderer);
    refresh = (uint64_t)(SDL_NS_PER_SECOND / (mode && mode->refresh_rate > 0 ? mode->refresh_rate : 60.0f));
    stats.present_ns += platform_time_ns() - start;
}

#define RESHOW_NS (SDL_NS_PER_SECOND / 2)

/* A picture is shown at once unless the last went out less than half a
 * refresh ago (the game draws faster than the display shows: the title,
 * high rates, no limit); every refresh still gets the newest.  An
 * unchanged picture is shown again every RESHOW_NS: a system may drop a
 * frame (Android while it rebuilds the window's surface) and send no event
 * after.  With smooth motion, the pictures between the game's are shown
 * once a refresh. */
void video_show(void)
{
    uint64_t now = platform_time_ns();
    int moving = tween_moving(now);

    if (!fb.drawn && !pending && !moving && now - shown < RESHOW_NS)
        return;
    if (fb.drawn) {
        fb.drawn = 0;
        pending = 1;
        stats_frame(now);
    }
    if (now - shown < (pending ? refresh / 2 : refresh))
        return;
    present();
    shown = now;
    pending = 0;
    stats.shown++;
}

void video_expose(void)
{
    pending = 1;
}

/* Writes the framebuffer as an RGB PPM image: used by tests to compare
 * frames with the original game's. */
int video_save_ppm(const char *path)
{
    FILE *f = fopen(path, "wb");
    int i, n = fb.width * fb.height;

    if (!f)
        return 0;
    fprintf(f, "P6\n%d %d\n255\n", fb.width, fb.height);
    for (i = 0; i < n; i++) {
        Rgb c = fb.palette[fb.pixels[i]];
        fputc(c.r, f);
        fputc(c.g, f);
        fputc(c.b, f);
    }
    return fclose(f) == 0;
}

int video_save_presented(const char *path)
{
    SDL_Surface *shot;
    int ok;

    upload();
    draw();
    shot = SDL_RenderReadPixels(renderer, NULL);
    ok = shot && SDL_SaveBMP(shot, path);
    SDL_DestroySurface(shot);
    return ok;
}

void video_window_point(int x, int y, float *wx, float *wy)
{
    Place p = place();

    *wx = (float)x;
    *wy = (float)y;
    SDL_RenderCoordinatesToWindow(renderer, p.x + (x + 0.5f) * p.w / fb.width, p.y + (y + 0.5f) * p.h / fb.height,
                                  wx, wy);
}

void video_map_point(float wx, float wy, int *x, int *y)
{
    Place p = place();
    float fx = wx, fy = wy;

    SDL_RenderCoordinatesFromWindow(renderer, wx, wy, &fx, &fy);
    *x = (int)SDL_floorf((fx - p.x) * fb.width / p.w);
    *y = (int)SDL_floorf((fy - p.y) * fb.height / p.h);
}
