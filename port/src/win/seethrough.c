/* See-through black ([Port] SeeThrough=1; NOTES-port.md "See-through
 * black"): the game draws each object as a square with black around it,
 * erases with black, and dims and erases a fireball's trail with black
 * boxes, so one object's black cuts into the objects beside it.  With
 * the setting on, each screen pixel remembers the object that drew it
 * and the step it did; while an object is drawing (draw_object, or a
 * fireball's trail in 7:40c4), black can't take a pixel another object
 * drew in the last LIVE steps, nor the newer frames of its own trail.
 * Drawing by anything else (explosions, shots, the view's clearing) is
 * 1994's and not looked at.  Off, or outside a running wave, nothing
 * changes. */
#include <SDL3/SDL_stdinc.h>
#include <stdlib.h>

#include "platform/platform.h"
#include "seethrough.h"
#include "video.h"

#define NONE 0xffff             /* who[]: no object's */
#define LIVE 6                  /* steps a pixel stays its object's: a trail's length */
#define STEPPING_MS 250         /* a wave is running while its steps are this close */

static struct {
    int enabled;
    uint32_t step;
    uint32_t step_ms;           /* when the last step began */
    int owner;                  /* the object drawing, or -1 */
    uint32_t upto;              /* its pixels drawn up to this step may go */
    uint16_t *who;
    uint32_t *when;
    size_t n;
    uint8_t black[256];         /* palette entries showing black, taken at each step */
} st = {0, 0, 0, -1, 0, NULL, NULL, 0, {0}};

void seethrough_set(int which, const char *value)
{
    (void)which;
    st.enabled = SDL_atoi(value) != 0;
    st.n = 0;
}

int seethrough_choice(int which, int i, const char **value, const char **label)
{
    static const char *const choices[][2] = {{"0", "Off (1994)"}, {"1", "On"}};

    (void)which;
    if (i < 0 || i >= (int)SDL_arraysize(choices))
        return 0;
    *value = choices[i][0];
    *label = choices[i][1];
    return 1;
}

void seethrough_step(void)
{
    const Rgb *c = video_framebuffer()->palette;
    int i;

    st.step++;
    st.step_ms = platform_time_ms();
    for (i = 0; i < 256; i++)
        st.black[i] = !c[i].r && !c[i].g && !c[i].b;
}

/* Only in a running wave: elsewhere (the title, a pause, dialogs) the
 * steps stop, and drawing is 1994's. */
void seethrough_begin(int ref, int age)
{
    int running = st.step && platform_time_ms() - st.step_ms < STEPPING_MS;

    st.owner = st.enabled && running ? ref & 0xffff : -1;
    st.upto = st.step - (uint32_t)age;
}

void seethrough_end(void)
{
    st.owner = -1;
}

int seethrough_on(const uint8_t *px)
{
    const Framebuffer *fb = video_framebuffer();
    size_t n = (size_t)fb->width * fb->height, i;

    if (st.owner < 0 || px != fb->pixels)
        return 0;
    if (st.n != n) {
        uint16_t *who = realloc(st.who, n * sizeof *who);
        uint32_t *when = who ? realloc(st.when, n * sizeof *when) : NULL;
        if (who)
            st.who = who;
        if (!when)
            return 0;
        st.when = when;
        for (i = 0; i < n; i++)
            st.who[i] = NONE;
        st.n = n;
    }
    return 1;
}

int seethrough_keeps(size_t at, uint8_t was, uint8_t v, int erasing, int drawing)
{
    uint16_t who = st.who[at];
    int dark = st.black[v];

    if (v == was)
        return 0;
    if ((erasing || dark) && st.owner >= 0 && who != NONE && st.step - st.when[at] <= LIVE
        && (who != st.owner || st.when[at] > st.upto))
        return 1;
    if (dark)
        st.who[at] = NONE;
    else if (drawing) {
        st.who[at] = (uint16_t)st.owner;
        st.when[at] = st.step;
    }
    return 0;
}
