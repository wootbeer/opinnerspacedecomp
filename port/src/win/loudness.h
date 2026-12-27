/* The port's own volumes and the shape of the whole mix ([Port] Volume,
 * MusicVolume, EffectsVolume, Bass, Night), beside the game's volumes. */
#ifndef LOUDNESS_H
#define LOUDNESS_H

enum { VOLUME_ALL, VOLUME_MUSIC, VOLUME_EFFECTS, VOLUMES };

/* The settings screen's choices and their effect: which is a VOLUME_x,
 * or a TONE_x (platform/tone.h). */
int volume_choice(int which, int i, const char **value, const char **label);
void volume_set(int which, const char *value);
int tone_choice(int which, int i, const char **value, const char **label);
void tone_choose(int which, const char *value);

#endif
