/* The game draws into a 256-colour framebuffer, as it did on a 1994
 * palette display.  video_show() converts it through the palette and
 * shows it in the SDL window. */
#ifndef VIDEO_H
#define VIDEO_H

#include <stdint.h>

typedef struct {
    uint8_t r, g, b;
} Rgb;

typedef struct {
    int width;
    int height;
    uint8_t *pixels;          /* width * height palette indices */
    Rgb palette[256];
    int drawn;                /* pixels or palette changed since video_show() */
} Framebuffer;

int  video_open(const char *name, int width, int height);
void video_close(void);
/* The game's screen ([Port] Screen=WxH): a new, black framebuffer of
 * that size, before anything draws. */
int  video_set_screen(int width, int height);
/* The size of this computer's display in pixels, wider than high; 0 when
 * it cannot be told. */
int  video_display_size(int *width, int *height);
Framebuffer *video_framebuffer(void);
/* The game waits (for a message or for time), so what it drew is
 * finished: shown at once, or a little later when it draws faster than
 * the display refreshes. */
void video_show(void);
/* The window lost its picture (exposed, resized): shown again. */
void video_expose(void);
/* The host window minimised or shown again (Win16 SC_MINIMIZE, SC_RESTORE). */
void video_minimize(void);
void video_restore(void);
/* --frame-stats: every 5 seconds, the pictures the game finished and
 * the time between them, on the log. */
void video_frame_stats(void);
int video_frame_stats_on(void);
/* The framebuffer as it is (the screen's size, 640x480 by default: the
 * tests' pictures). */
int  video_save_ppm(const char *path);
/* The window's picture as presented (scaled and filtered), as a BMP. */
int  video_save_presented(const char *path);
/* --present-frames: each picture presented from now on, as DIR/NNNNN-KIND.ppm
 * (KIND: tween between steps, shown otherwise; step: the framebuffer when
 * first shown). */
void video_present_frames(const char *dir);

/* How the host window shows the picture (port/README.md "Display"):
 * options with named choices, set by their INI values. */
enum { VIDEO_WINDOW, VIDEO_SCALE, VIDEO_FILTER, VIDEO_COLOURS, VIDEO_BRIGHTNESS, VIDEO_BLOOM, VIDEO_OPTIONS };
/* Choice i of an option: its INI value and label; 0 past the last (and
 * past the first when the others cannot be had: Bloom without GPU effects). */
int  video_choice(int option, int i, const char **value, const char **label);
/* Takes effect at once; an unknown value is the first choice. */
void video_set(int option, const char *value);
/* Windowed if fullscreen and the other way round; the new INI value. */
const char *video_toggle_window(void);

/* The windowed window's place and size; x and y VIDEO_NOWHERE when the
 * system places it. */
#define VIDEO_NOWHERE (-0x7fffffff)
typedef struct {
    int x, y, w, h;
} VideoRect;
/* Places the window (created hidden) and shows it. */
void video_place_window(VideoRect r);
/* The windowed place and size if they changed since the first picture. */
int  video_window_moved(VideoRect *r);

/* The picture's UI (the window layer's dialogs, menus and panels): up
 * to max rectangles in framebuffer coordinates into out, their count.
 * Bloom leaves them as they are. */
void video_ui_source(int (*rects)(VideoRect *out, int max));

/* Window pixel position to framebuffer position. */
void video_map_point(float wx, float wy, int *x, int *y);
/* Framebuffer position to window pixel position (test input). */
void video_window_point(int x, int y, float *wx, float *wy);

#endif
