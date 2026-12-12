/* No GPU effects in this build (effects.h). */
#include "effects.h"

int effects_possible(void)
{
    return 0;
}

SDL_Renderer *effects_open(SDL_Window *window)
{
    (void)window;
    return NULL;
}

void effects_close(void)
{
}

void effects_bloom(SDL_Texture *pic, const SDL_FRect *dst, float strength, const SDL_Rect *ui, int n)
{
    (void)pic;
    (void)dst;
    (void)strength;
    (void)ui;
    (void)n;
}
