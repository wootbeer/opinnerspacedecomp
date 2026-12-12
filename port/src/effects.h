/* GPU effects (port/README.md "Effects"): fragment shaders on SDL 3.4's
 * GPU renderer, compiled to SPIR-V at build time, so only where SDL's GPU
 * API runs on Vulkan.  Builds without them (no glslc, SDL before 3.4,
 * Android) use effects_none.c, and the display is as without effects. */
#ifndef EFFECTS_H
#define EFFECTS_H

#include <SDL3/SDL.h>

/* A Vulkan device that takes the shaders exists (checked once). */
int  effects_possible(void);
/* A renderer for the window (made with SDL_WINDOW_VULKAN) with the
 * shaders ready; NULL if not possible. */
SDL_Renderer *effects_open(SDL_Window *window);
/* Before the renderer of effects_open is destroyed. */
void effects_close(void);
/* Adds a glow of pic's bright pixels over dst on the current target,
 * strength times the blurred bright pass, but none from or over the n
 * rectangles of pic in ui (its windows and dialogs, pic's pixels; at
 * most EFFECTS_UI, ui.glsl's UI_RECTS). */
#define EFFECTS_UI 16
void effects_bloom(SDL_Texture *pic, const SDL_FRect *dst, float strength, const SDL_Rect *ui, int n);

#endif
