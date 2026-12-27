/* The places of the game's windows in INSPACE.INI, kept for the screen's
 * size (places.c). */
#ifndef PLACES_H
#define PLACES_H

/* The game is about to start on a screen w x h: places saved on one of
 * another size are moved to fit it.  widths: other screens' (ends with
 * 0), for an INI from before the size was kept. */
void places_fit(int w, int h, const int *widths);

#endif
