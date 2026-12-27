#include <SDL3/SDL_stdinc.h>

#include "loudness.h"
#include "platform/platform.h"
#include "platform/tone.h"

static const char *const percents[][2] = {
    {"100", "100%"}, {"90", "90%"}, {"80", "80%"}, {"70", "70%"}, {"60", "60%"}, {"50", "50%"},
    {"40", "40%"},   {"30", "30%"}, {"20", "20%"}, {"10", "10%"}, {"0", "Off"},
};

static const char *const tones[TONE_OPTIONS][3][2] = {
    [TONE_BASS] = {{"0", "1994"}, {"Light", "Light"}, {"Strong", "Strong"}},
    [TONE_NIGHT] = {{"0", "Off"}, {"1", "On"}},
};

static float level[VOLUMES] = {1, 1, 1};

int volume_choice(int which, int i, const char **value, const char **label)
{
    (void)which;
    if (i < 0 || i >= (int)SDL_arraysize(percents))
        return 0;
    *value = percents[i][0];
    *label = percents[i][1];
    return 1;
}

/* Squared, so that each step sounds about as large as the last. */
void volume_set(int which, const char *value)
{
    float v = SDL_clamp((float)SDL_atoi(value) / 100, 0.0f, 1.0f);

    level[which] = v * v;
    platform_music_level(level[VOLUME_ALL] * level[VOLUME_MUSIC]);
    platform_audio_level(level[VOLUME_ALL] * level[VOLUME_EFFECTS]);
}

int tone_choice(int which, int i, const char **value, const char **label)
{
    if (i < 0 || i >= (int)SDL_arraysize(tones[which]) || !tones[which][i][0])
        return 0;
    *value = tones[which][i][0];
    *label = tones[which][i][1];
    return 1;
}

void tone_choose(int which, const char *value)
{
    const char *v, *label;
    int i, n = 0;

    for (i = 0; tone_choice(which, i, &v, &label); i++)
        if (!SDL_strcasecmp(value, v))
            n = i;
    platform_audio_tone(which, n);
}
