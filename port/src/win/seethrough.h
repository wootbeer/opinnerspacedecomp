/* See-through black ([Port] SeeThrough=1; port/src/win/seethrough.c). */
#ifndef SEETHROUGH_H
#define SEETHROUGH_H

#include <stddef.h>
#include <stdint.h>

void seethrough_set(int which, const char *value);
int seethrough_choice(int which, int i, const char **value, const char **label);

/* The game's hooks (port/overrides/signatures.txt). */
void seethrough_step(void);
void seethrough_begin(int ref, int age);
void seethrough_end(void);

/* draw.c: whether drawing on pixels px is looked at, and whether the
 * pixel at, now was, keeps it instead of v (erasing: a darkening ROP;
 * drawing: the ROP copies a source). */
int seethrough_on(const uint8_t *px);
int seethrough_keeps(size_t at, uint8_t was, uint8_t v, int erasing, int drawing);

#endif
