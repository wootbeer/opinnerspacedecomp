/* The look changed while the game runs (settings.c): what the game keeps
 * of the old one is made again. */
#ifndef LOOK_H
#define LOOK_H

/* After theme_load() said so: the HUD's pictures; every window is drawn
 * again. */
void look_theme_changed(void);
/* [Port] Interface; the game's main window follows it at once. */
void look_interface(int modern);

#endif
