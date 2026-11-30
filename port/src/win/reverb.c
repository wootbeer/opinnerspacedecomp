/* A light reverb for the sound effects ([Port] Reverb, off by default;
 * NOTES-port.md "Sound and music"), in the layout of Schroeder's reverberator
 * that Freeverb uses: per side eight damped feedback combs in parallel,
 * then four allpasses in series, the right side's delays a little longer
 * for width.  It runs on the effects stream (wavemix.c, 11025 Hz mono
 * waves panned by the device volume), whose lock guards its settings. */
#include <SDL3/SDL_stdinc.h>
#include <string.h>

#include "platform/platform.h"
#include "reverb.h"

#define COMBS 8
#define ALLPASSES 4
#define SPREAD 6                /* the right side's extra samples */
#define COMB_MAX (404 + SPREAD)
#define ALLPASS_MAX (139 + SPREAD)
#define INPUT_GAIN 0.015f
#define ALLPASS_FEEDBACK 0.5f
#define NOT_DENORMAL 1e-20f     /* keeps the dying tail out of slow denormal floats */

/* Freeverb's delays (samples at 44100 Hz), a quarter of them at 11025. */
static const int comb_len[COMBS] = {279, 297, 319, 339, 355, 373, 389, 404};
static const int allpass_len[ALLPASSES] = {139, 110, 85, 56};

static const struct {
    const char *value, *label;
    float feedback;             /* the combs': the tail's length */
    float damp;                 /* their lowpass: how dull the tail */
    float dry;                  /* the sound's level: room for the tail */
    float wet;                  /* the tail's */
} strengths[] = {
    {"", "Off", 0, 0, 1, 0},
    {"Light", "Light", 0.72f, 0.45f, 0.85f, 0.2f},
    {"Medium", "Medium", 0.82f, 0.35f, 0.75f, 0.3f},
};

typedef struct {
    float buf[COMB_MAX];
    int len, pos;
    float low;
} Comb;

typedef struct {
    float buf[ALLPASS_MAX];
    int len, pos;
} Allpass;

typedef struct {
    Comb comb[COMBS];
    Allpass allpass[ALLPASSES];
} Side;

static struct {
    int strength;               /* index in strengths; 0 off */
    Side side[2];
} rv;

int reverb_choice(int which, int i, const char **value, const char **label)
{
    (void)which;
    if (i < 0 || i >= (int)SDL_arraysize(strengths))
        return 0;
    *value = strengths[i].value;
    *label = strengths[i].label;
    return 1;
}

/* A new strength starts from silence. */
void reverb_set(int which, const char *value)
{
    int n = 0, i, s;

    (void)which;
    for (i = 1; i < (int)SDL_arraysize(strengths); i++)
        if (!SDL_strcasecmp(value, strengths[i].value))
            n = i;
    if (n == rv.strength)
        return;
    platform_audio_lock();
    memset(rv.side, 0, sizeof rv.side);
    for (s = 0; s < 2; s++) {
        for (i = 0; i < COMBS; i++)
            rv.side[s].comb[i].len = comb_len[i] + s * SPREAD;
        for (i = 0; i < ALLPASSES; i++)
            rv.side[s].allpass[i].len = allpass_len[i] + s * SPREAD;
    }
    rv.strength = n;
    platform_audio_unlock();
}

static float comb(Comb *c, float in, float feedback, float damp)
{
    float out = c->buf[c->pos];

    c->low = out * (1 - damp) + c->low * damp;
    c->buf[c->pos] = in + c->low * feedback;
    if (++c->pos == c->len)
        c->pos = 0;
    return out;
}

static float allpass(Allpass *a, float in)
{
    float held = a->buf[a->pos];

    a->buf[a->pos] = in + held * ALLPASS_FEEDBACK;
    if (++a->pos == a->len)
        a->pos = 0;
    return held - in;
}

static float tail(Side *side, float in, float feedback, float damp)
{
    float out = 0;
    int i;

    for (i = 0; i < COMBS; i++)
        out += comb(&side->comb[i], in, feedback, damp);
    for (i = 0; i < ALLPASSES; i++)
        out = allpass(&side->allpass[i], out);
    return out;
}

void reverb_process(int16_t *frames, int count)
{
    float feedback = strengths[rv.strength].feedback, damp = strengths[rv.strength].damp;
    float dry = strengths[rv.strength].dry, wet = strengths[rv.strength].wet;
    int i, s;

    if (!rv.strength)
        return;
    for (i = 0; i < count; i++) {
        int16_t *f = frames + 2 * i;
        float in = (f[0] + f[1]) * 0.5f * INPUT_GAIN + NOT_DENORMAL;
        for (s = 0; s < 2; s++) {
            float v = dry * f[s] + wet * tail(&rv.side[s], in, feedback, damp);
            f[s] = (int16_t)SDL_clamp(v, -32768.0f, 32767.0f);
        }
    }
}
