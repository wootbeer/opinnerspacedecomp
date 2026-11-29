/* Smooth motion ([Port] Interpolate): pictures between the game's steps
 * in a wave (tween.c). */
#ifndef TWEEN_H
#define TWEEN_H

#include "video.h"

/* The settings screen's choice and its effect. */
int tween_choice(int which, int i, const char **value, const char **label);
void tween_set(int which, const char *value);

/* The picture to show at time now in place of the framebuffer, or NULL
 * for the framebuffer itself. */
const uint8_t *tween_picture(const Framebuffer *fb, uint64_t now);
/* Pictures between steps are due. */
int tween_moving(uint64_t now);

/* The game's hooks (port/overrides/signatures.txt, which declares them
 * in the game's files): a step of a wave begins (7:0000); the sprite
 * routine (8:0b76) begins and ends, having drawn object ref in mode; the
 * stars (8:158a) are drawn, maxsz pixels at most. */
void tween_step(void);
void tween_sprite_begin(void);
void tween_sprite(int ref, int mode);
void tween_stars(int maxsz);

#endif
