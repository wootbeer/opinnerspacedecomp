/* Bass: a low shelf (the cookbook's biquad, Robert Bristow-Johnson)
 * that lifts what is under BASS_HZ.  Night: a compressor that brings loud
 * and quiet closer together.  What then goes over the top is bent, not
 * cut.  tone_set and tone_process run under the audio device's lock
 * (platform_sdl.c). */
#include <SDL3/SDL_stdinc.h>

#include "platform/tone.h"

#define BASS_HZ 130.0f
#define CHANNELS 8
#define KNEE 0.8f               /* bent from here on */
#define ATTACK_S 0.005f
#define RELEASE_S 0.25f

static const float bass_db[] = {0, 5, 9};
/* The level above which night mode turns down, by which power, and the
 * gain that makes up for it. */
static const struct {
    float above, power, gain;
} nights[] = {{1, 0, 1}, {0.08f, 0.65f, 2.2f}};

typedef struct {
    float x1, x2, y1, y2;
} Memory;

static struct {
    int option[TONE_OPTIONS];
    int rate;                   /* the filter was made for */
    float b0, b1, b2, a1, a2;
    Memory memory[CHANNELS];
    float level;                /* the compressor's follower */
} tone;

void tone_set(int option, int n)
{
    tone.option[option] = n;
    tone.rate = 0;
}

static void make_filter(int rate)
{
    float a = SDL_powf(10, bass_db[tone.option[TONE_BASS]] / 40), w = 2 * SDL_PI_F * BASS_HZ / rate;
    float c = SDL_cosf(w), k = 2 * SDL_sqrtf(a) * SDL_sinf(w) / 2 * SDL_sqrtf(2);
    float a0 = (a + 1) + (a - 1) * c + k;

    tone.b0 = a * ((a + 1) - (a - 1) * c + k) / a0;
    tone.b1 = 2 * a * ((a - 1) - (a + 1) * c) / a0;
    tone.b2 = a * ((a + 1) - (a - 1) * c - k) / a0;
    tone.a1 = -2 * ((a - 1) + (a + 1) * c) / a0;
    tone.a2 = ((a + 1) + (a - 1) * c - k) / a0;
    SDL_zeroa(tone.memory);
    tone.level = 0;
    tone.rate = rate;
}

static float shelf(Memory *m, float x)
{
    float y = tone.b0 * x + tone.b1 * m->x1 + tone.b2 * m->x2 - tone.a1 * m->y1 - tone.a2 * m->y2;

    m->x2 = m->x1;
    m->x1 = x;
    m->y2 = m->y1;
    m->y1 = SDL_fabsf(y) < 1e-15f ? 0 : y;
    return y;
}

static float bend(float x)
{
    float v = SDL_fabsf(x);

    if (v <= KNEE)
        return x;
    v = (v - KNEE) / (1 - KNEE);
    return SDL_copysignf(KNEE + (1 - KNEE) * v / (1 + v), x);
}

void tone_process(float *buf, int count, int channels, int rate)
{
    int bass = tone.option[TONE_BASS], night = tone.option[TONE_NIGHT], i, c;
    float attack, release;

    if ((!bass && !night) || channels < 1 || channels > CHANNELS)
        return;
    if (tone.rate != rate)
        make_filter(rate);
    attack = 1 - SDL_expf(-1 / (ATTACK_S * rate));
    release = 1 - SDL_expf(-1 / (RELEASE_S * rate));
    for (i = 0; i + channels <= count; i += channels) {
        float peak = 0, gain = 1;
        for (c = 0; c < channels; c++) {
            if (bass)
                buf[i + c] = shelf(&tone.memory[c], buf[i + c]);
            peak = SDL_max(peak, SDL_fabsf(buf[i + c]));
        }
        if (night) {
            tone.level += (peak - tone.level) * (peak > tone.level ? attack : release);
            gain = nights[night].gain;
            if (tone.level > nights[night].above)
                gain *= SDL_powf(nights[night].above / tone.level, nights[night].power);
        }
        for (c = 0; c < channels; c++)
            buf[i + c] = bend(buf[i + c] * gain);
    }
}
