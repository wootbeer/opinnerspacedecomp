/* The device's final mix, effects and music together, on its way out:
 * [Port] Bass and Night (tone.c). */
#ifndef TONE_H
#define TONE_H

enum { TONE_BASS, TONE_NIGHT, TONE_OPTIONS };

/* Choice n of an option: 0 leaves the mix alone. */
void tone_set(int option, int n);
/* count samples, channels interleaved, at rate; nothing when all is off. */
void tone_process(float *buf, int count, int channels, int rate);

#endif
