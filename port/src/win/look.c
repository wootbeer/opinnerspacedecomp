#include <SDL3/SDL_stdinc.h>

#include "look.h"
#include "user.h"
#include "theme.h"
#include "ispace.h"
#include "game.h"

#define INI "INSPACE.INI"
#define GAME_SECTION "Inner Space"

/* The HUD's pictures in g_5030 that a theme colours: loaded once a wave
 * (11:0000), PANEL_SYSTEMS and PANEL_FUEL drawn from them (11:0344). */
enum { PICTURE_SYSTEMS = 0, PICTURE_METAL = 1, PANEL_SYSTEMS = 6, PANEL_FUEL = 7 };

/* The names of the player's systems on their panel, as 11:3cc2 puts them. */
static void name_systems(void)
{
    HDC from = CreateCompatibleDC(0), to = CreateCompatibleDC(0);
    HBITMAP old_from = SelectObject(from, g_5030[PICTURE_SYSTEMS]);
    HBITMAP old_to = SelectObject(to, g_5030[PANEL_SYSTEMS]);
    HBRUSH old_brush = SelectObject(to, theme_hud_face_brush());
    int i;

    for (i = 0; i < 4; i++) {
        int name = VIEWP(int16_t_u *, ship_classes[smarts[main_ship].cls].f_22, 0)[i];

        if (i == 3 && smarts[main_ship].has_shield)
            name = 5;
        else if (i == 3 && smarts[main_ship].has_cloak)
            name = 4;
        if (name == -1)
            PatBlt(to, 41, (int16_t)(i * 14 + 5), 32, 11, PATCOPY);
        else
            BitBlt(to, 41, (int16_t)(i * 14 + 5), 32, 11, from, 0, (int16_t)((name + 1) * 11), SRCCOPY);
    }
    SelectObject(to, old_brush);
    SelectObject(to, old_to);
    SelectObject(from, old_from);
    DeleteDC(to);
    DeleteDC(from);
}

static void remake_hud(void)
{
    static const int stale[] = {PICTURE_SYSTEMS, PICTURE_METAL, PANEL_SYSTEMS, PANEL_FUEL};
    size_t i;

    if (!g_5030[PICTURE_METAL] || !g_5030[PANEL_SYSTEMS])
        return;
    for (i = 0; i < sizeof stale / sizeof stale[0]; i++)
        DeleteObject(g_5030[stale[i]]);
    DeleteObject(g_500a);
    g_5030[PICTURE_METAL] = (HBITMAP)ispace_load_bitmap("METAL");
    g_5030[PICTURE_SYSTEMS] = (HBITMAP)ispace_load_bitmap("SYSTEMS");
    g_500a = CreatePatternBrush(g_5030[PICTURE_METAL]);
    fn_11_0344();
    if (game_state == 1 || game_state == 7)
        name_systems();
}

void look_theme_changed(void)
{
    remake_hud();
    g_8f64 = 1;                 /* the next WM_PAINT draws the HUD (2:0970) */
    wnd_repaint_all();
}

/* The main window as wide as the screen or as the player's own window, as
 * 1994's double click in the play area switches it (2:1046). */
static void show_full(int full)
{
    if (full) {
        enter_full_screen();
        return;
    }
    SetWindowLong(main_window, GWL_STYLE, GetWindowLong(main_window, GWL_STYLE) | WS_OVERLAPPEDWINDOW);
    SetWindowPos(main_window, (HWND)-2, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
    full_screen = 0;
    PostMessage(main_window, WM_SYSCOMMAND, SC_RESTORE, 0);
}

/* Full is the player's own in Classic only (user.c game_settings): kept
 * in the INI while Modern answers for it. */
void look_interface(int modern)
{
    int running = main_window && g_001e, full;

    if (modern == wnd_interface_modern())
        return;
    if (running && modern)
        WritePrivateProfileString(GAME_SECTION, "Full", full_screen ? "1" : "0", INI);
    wnd_set_interface(modern);
    if (!running)
        return;
    full = GetPrivateProfileInt(GAME_SECTION, "Full", 1, INI) != 0;
    if (full != (full_screen != 0))
        show_full(full);
    g_8f64 = 1;
}

int look_border_choice(int which, int i, const char **value, const char **label)
{
    static const char *const choices[][2] = {{"1", "Shown (1994)"}, {"0", "Hidden"}};

    (void)which;
    if (i < 0 || i >= (int)SDL_arraysize(choices))
        return 0;
    *value = choices[i][0];
    *label = choices[i][1];
    return 1;
}

/* As 6:0b3e does after Display Options; at start the game reads it. */
void look_border(int which, const char *value)
{
    int on = SDL_atoi(value) != 0;

    (void)which;
    if (!main_window || !g_001e || on == (border_on != 0))
        return;
    border_on = (int16_t)on;
    g_1038 = 1;                 /* the next step measures the play view again (2:0ba4) */
    PostMessage(main_window, WM_PAINT, 0, 0);
}

void look_toggle_border(void)
{
    const char *value = border_on ? "0" : "1";

    WritePrivateProfileString(GAME_SECTION, "Border", value, INI);
    look_border(0, value);
}
