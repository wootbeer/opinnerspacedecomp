/* A light reverb on the sound effects ([Port] Reverb, reverb.c). */
#ifndef REVERB_H
#define REVERB_H

#include <stdint.h>

/* The settings screen's choices and their effect. */
int reverb_choice(int which, int i, const char **value, const char **label);
void reverb_set(int which, const char *value);

/* Adds the reverb to count stereo frames (16-bit, at 11025 Hz) in place;
 * nothing when it is off.  Called on the audio thread. */
void reverb_process(int16_t *frames, int count);

#endif
