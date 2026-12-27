/* Smooth motion ([Port] Interpolate=1, experimental; NOTES-port.md
 * "Smooth motion"): pictures between the game's steps in a wave.  Each
 * step records the object sprites and stars as drawn (their pixels read
 * back from the screen), and the presented picture redraws them at
 * positions between the step before and the latest.  What else the step
 * drew in the play view, the windows over it and everything outside it,
 * is the latest real picture.  The game and its framebuffer are never changed. */
#include <SDL3/SDL_stdinc.h>
#include <stdlib.h>
#include <string.h>

#include "gdi.h"
#include "platform/platform.h"
#include "tween.h"
#include "user.h"
#include "video.h"

#define MAX_SPRITES 512
#define MAX_STARS 256
#define STAR_PX 3               /* a star's largest size */
#define JUMP 64                 /* further between steps: not a motion */
#define MAX_OVER 32             /* windows over the main one */
#define NONE 0xffff             /* own[]: no recorded pixel */
#define RACE 6                  /* g_9320, the wave's kind */

/* A drawn sprite: its place, and per pixel its value (-1: not drawn). */
typedef struct {
    int ref, nth;               /* type << 8 | idx; nth drawing of it in the step */
    int x, y, size;             /* framebuffer pixels */
    size_t at;                  /* in the step's pool */
} Sprite;

typedef struct {
    Sprite sprite[MAX_SPRITES];
    int n;
    int16_t *pool;
    size_t used, cap;
    uint32_t number;
    uint64_t at;
    int on;                     /* a wave's step, not the Inner Demon's */
} Step;

typedef struct {
    int shown, x, y, size;
    int16_t px[STAR_PX * STAR_PX];
} Star;

typedef struct {
    Star star[MAX_STARS];
    int n;
    uint32_t step;
} Stars;

static struct {
    int enabled;
    Step steps[2];
    int cur;                    /* steps[cur] is the latest */
    Stars stars[2];
    int stars_cur;
    uint32_t number;            /* steps so far */
    uint64_t length;            /* a step's time (ns), averaged */
    RECT view;                  /* the play view in framebuffer pixels */
    uint32_t sprite_mark;       /* screen drawing when the sprite routine began */
    uint8_t *out;
    uint16_t *own;
    int w, h;
} tw;

void tween_set(int which, const char *value)
{
    (void)which;
    tw.enabled = SDL_atoi(value) != 0;
    tw.steps[0].on = tw.steps[1].on = 0;
}

int tween_choice(int which, int i, const char **value, const char **label)
{
    static const char *const choices[][2] = {{"0", "Off"}, {"1", "On (experimental)"}};

    (void)which;
    if (i < 0 || i >= (int)SDL_arraysize(choices))
        return 0;
    *value = choices[i][0];
    *label = choices[i][1];
    return 1;
}

static Dc *screen_dc(HDC h)
{
    Dc *d = dc_get(h);
    Bmp *b = d ? dc_bmp(d) : NULL;

    return b && b->px == video_framebuffer()->pixels ? d : NULL;
}

void tween_step(void)
{
    uint64_t now = platform_time_ns();
    Step *s;
    Dc *d;

    if (!tw.enabled)
        return;
    s = &tw.steps[tw.cur];
    if (s->on && now - s->at < 200 * (uint64_t)1000000) {
        uint64_t gap = now - s->at;
        tw.length = tw.length ? (tw.length * 7 + gap) / 8 : gap;
    }
    tw.cur ^= 1;
    s = &tw.steps[tw.cur];
    s->n = 0;
    s->used = 0;
    s->number = ++tw.number;
    s->at = now;
    d = screen_dc(main_dc);
    s->on = d && !g_913a && !g_913c && g_9320 != RACE;
    if (s->on)
        SetRect(&tw.view, (int16_t)DX(d, g_1d30.left), (int16_t)DY(d, g_1d30.top), (int16_t)DX(d, g_1d30.right),
                (int16_t)DY(d, g_1d30.bottom));
}

/* Pixel (x, y) of the screen as the game's last drawing left it, or -1
 * where that drawing was clipped. */
static int drawn_pixel(Dc *d, int x, int y)
{
    Framebuffer *fb = video_framebuffer();

    if (x < 0 || y < 0 || x >= fb->width || y >= fb->height || !gdi_drawable(d, x, y))
        return -1;
    return fb->pixels[(size_t)y * fb->width + x];
}

void tween_sprite_begin(void)
{
    tw.sprite_mark = gdi_screen_drawn();
}

void tween_sprite(int ref, int mode)
{
    Step *s = &tw.steps[tw.cur];
    const REC_70 *r;
    Dc *d;
    Sprite *p;
    int i, size;

    if (!tw.enabled || !s->on || tw.sprite_mark == gdi_screen_drawn() || s->n == MAX_SPRITES)
        return;
    r = &object_records[ref >> 8 & 0xff][ref & 0xff];
    size = mode == 7 ? 3 : r->size;
    if (!(d = screen_dc(main_dc)) || size <= 0)
        return;
    if (s->used + (size_t)size * size > s->cap) {
        size_t cap = (s->used + (size_t)size * size) * 2;
        int16_t *pool = realloc(s->pool, cap * sizeof *pool);
        if (!pool)
            return;
        s->pool = pool;
        s->cap = cap;
    }
    p = &s->sprite[s->n++];
    p->ref = ref;
    p->nth = 0;
    for (i = 0; i < s->n - 1; i++)
        p->nth += s->sprite[i].ref == p->ref;
    p->x = DX(d, r->screen_pos.x);
    p->y = DY(d, r->screen_pos.y);
    p->size = size;
    p->at = s->used;
    for (i = 0; i < size * size; i++)
        s->pool[s->used++] = (int16_t)drawn_pixel(d, p->x + i % size, p->y + i / size);
}

void tween_stars(int maxsz)
{
    Stars *set;
    Dc *d;
    int i, j;

    if (!tw.enabled || !tw.steps[tw.cur].on || !(d = screen_dc(main_dc)))
        return;
    tw.stars_cur ^= 1;
    set = &tw.stars[tw.stars_cur];
    set->step = tw.number;
    set->n = g_9154 == g_9152 ? SDL_min(g_9152, MAX_STARS) : 0;
    for (i = 0; i < set->n; i++) {
        Star *st = &set->star[i];
        st->shown = g_91c2[i] != 0;
        st->x = DX(d, g_2398[i].x);
        st->y = DY(d, g_2398[i].y);
        st->size = SDL_min(SDL_min(g_91d4[i], maxsz), STAR_PX);
        for (j = 0; j < st->size * st->size; j++)
            st->px[j] = (int16_t)drawn_pixel(d, st->x + j % st->size, st->y + j / st->size);
    }
}

/* t in [0, 1] of the way from the step before to the latest, or -1 when
 * there is nothing to show between them. */
static float progress(uint64_t now)
{
    const Step *s = &tw.steps[tw.cur], *was = &tw.steps[tw.cur ^ 1];
    uint64_t since = now - s->at;

    if (!tw.enabled || !s->on || !was->on || was->number + 1 != s->number || !tw.length || since > 3 * tw.length)
        return -1;
    return since >= tw.length ? 1.0f : (float)since / (float)tw.length;
}

int tween_moving(uint64_t now)
{
    float t = progress(now);

    return t >= 0 && t < 1;
}

static int lerp(int a, int b, float t)
{
    if (abs(b - a) > JUMP)
        return b;
    return a + (int)SDL_lroundf((float)(b - a) * t);
}

/* Draws size x size pixels px (-1: none) at (x, y) inside the view; with
 * own, records them as the recorded drawing's instead. */
static void put(int x, int y, int size, const int16_t *px, uint16_t *own)
{
    int i, j;

    for (j = 0; j < size; j++) {
        int py = y + j;
        if (py < tw.view.top || py >= tw.view.bottom)
            continue;
        for (i = 0; i < size; i++) {
            int px_x = x + i, v = px[j * size + i];
            size_t at = (size_t)py * tw.w + px_x;
            if (v < 0 || px_x < tw.view.left || px_x >= tw.view.right)
                continue;
            if (own)
                own[at] = (uint16_t)v;
            else
                tw.out[at] = (uint8_t)v;
        }
    }
}

static const Stars *current_stars(void)
{
    const Stars *set = &tw.stars[tw.stars_cur];

    return set->step && set->step + 1 >= tw.number ? set : NULL;
}

static const Sprite *before(const Sprite *p)
{
    const Step *was = &tw.steps[tw.cur ^ 1];
    int i;

    for (i = 0; i < was->n; i++)
        if (was->sprite[i].ref == p->ref && was->sprite[i].nth == p->nth)
            return &was->sprite[i];
    return NULL;
}

/* The recorded drawing at time t: the stars move over two steps (the
 * game draws them every second step), the sprites over one. */
static void draw_recorded(float t, uint16_t *own)
{
    const Step *s = &tw.steps[tw.cur];
    const Stars *set = current_stars(), *old = &tw.stars[tw.stars_cur ^ 1];
    int i;

    if (set) {
        float ts = ((float)(tw.number - set->step) + t) / 2;
        int paired = old->step + 2 == set->step;
        for (i = 0; i < set->n; i++) {
            const Star *st = &set->star[i];
            int moves = !own && paired && i < old->n && old->star[i].shown;
            if (st->shown)
                put(moves ? lerp(old->star[i].x, st->x, ts) : st->x, moves ? lerp(old->star[i].y, st->y, ts) : st->y,
                    st->size, st->px, own);
        }
    }
    for (i = 0; i < s->n; i++) {
        const Sprite *p = &s->sprite[i];
        const Sprite *b = own ? NULL : before(p);
        put(b ? lerp(b->x, p->x, t) : p->x, b ? lerp(b->y, p->y, t) : p->y, p->size, s->pool + p->at, own);
    }
}

/* The windows over the main one (dialogs, menus, the Icon Watch) as they
 * are: their black is not the play view's. */
static void keep_windows(const Framebuffer *fb)
{
    RECT over[MAX_OVER], r;
    int i, y, n = wnd_occluders(wnd_get(main_window), over, MAX_OVER);

    for (i = 0; i < n; i++)
        if (IntersectRect(&r, &over[i], &tw.view))
            for (y = r.top; y < r.bottom; y++) {
                size_t at = (size_t)y * tw.w + r.left;
                memcpy(tw.out + at, fb->pixels + at, (size_t)(r.right - r.left));
            }
}

const uint8_t *tween_picture(const Framebuffer *fb, uint64_t now)
{
    float t = progress(now);
    size_t n = (size_t)fb->width * fb->height;
    int x, y;

    if (t < 0 || tw.view.right > fb->width || tw.view.bottom > fb->height || tw.view.left < 0 || tw.view.top < 0)
        return NULL;
    if (tw.w != fb->width || tw.h != fb->height) {
        free(tw.out);
        free(tw.own);
        tw.out = malloc(n);
        tw.own = malloc(n * sizeof *tw.own);
        tw.w = tw.out && tw.own ? fb->width : 0;
        tw.h = fb->height;
        if (!tw.w)
            return NULL;
    }
    memcpy(tw.out, fb->pixels, n);
    for (y = tw.view.top; y < tw.view.bottom; y++)
        for (x = tw.view.left; x < tw.view.right; x++)
            tw.own[(size_t)y * tw.w + x] = NONE;
    draw_recorded(t, tw.own);
    for (y = tw.view.top; y < tw.view.bottom; y++)
        memset(tw.out + (size_t)y * tw.w + tw.view.left, 0, (size_t)(tw.view.right - tw.view.left));
    draw_recorded(t, NULL);
    /* What the step drew over or besides the recorded drawing stays. */
    for (y = tw.view.top; y < tw.view.bottom; y++)
        for (x = tw.view.left; x < tw.view.right; x++) {
            size_t at = (size_t)y * tw.w + x;
            if (fb->pixels[at] && tw.own[at] != fb->pixels[at])
                tw.out[at] = fb->pixels[at];
        }
    keep_windows(fb);
    return tw.out;
}
