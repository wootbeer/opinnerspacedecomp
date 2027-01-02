/* Keyboard and mouse: SDL events become Windows 3.1 input messages
 * (US keyboard layout), the key state table and the cursor position. */
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_stdinc.h>
#include <string.h>

#include "cheats.h"
#include "look.h"
#include "user.h"
#include "game.h"
#include "platform/platform.h"
#include "video.h"

#define TICK_MS 16

static BYTE keys[256];
static POINT cursor;
static uint32_t last_tick;
static int alt_alone;           /* Alt or F10 pressed with no other key since */
static int menu_key_tapped;     /* ... and released */
static int eaten_key;           /* a held key whose release the menu loop took */
static int host_key;            /* Return of Alt+Enter while held: the host's, not the game's */

/* The game's controls in play, by the keys 1994 reads for them (the main
 * window's WM_KEYDOWN/UP, seg11c.c 11:6b64; the ship's GetAsyncKeyState
 * polls, seg11.c and seg13.c), named as the help file names them; a
 * letter's Ctrl combination (the orders to other ships) goes with it.
 * U and V target objects the help file does not tell apart. */
static const KeyControl controls[] = {
    {"Thrust", "Thrust", "Up"},
    {"Brake", "Brake", "Down"},
    {"TurnLeft", "Turn left", "Left"},
    {"TurnRight", "Turn right", "Right"},
    {"OverThruster", "OverThruster", "Ctrl"},
    {"Shoot", "Shoot", "Space"},
    {"Shoot2", "Shoot, 2nd key", "Shift"},
    {"FireWeapon", "Fire Weapon", "Z"},
    {"FireWeapon2", "Fire Weapon, 2nd key", "Return"},
    {"ChangeWeapon", "Change Weapon", "Tab"},
    {"Ambulance", "Call Ambulance", "H"},
    {"Cloak", "Cloak / Shield", "CapsLock"},
    {"Perspective", "Perspective Shifting", "P"},
    {"Target", "Change Target", "T"},
    {"ShipTarget", "Ship target", "R"},
    {"IconTarget", "Icon target", "I"},
    {"VirusTarget", "Virus target", "Y"},
    {"TargetU", "U target", "U"},
    {"TargetV", "V target", "V"},
    {"Messages", "Messages", "M"},
    {"Watch", "Watch ships", "W"},
    {"Strategy", "Strategy mode", "F12"},
    {"Attack", "Attack my target", "A"},
    {"Capture", "Capture my target", "C"},
    {"Defend", "Defend my target", "D"},
    {"Refuel", "Refuel", "G"},
    {"SelfPreserve", "Self-preserve", "S"},
    {"Exit", "Exit the wave", "E"},
    {"Fight", "Challenge to a fight", "F"},
    {"PortSettings", "Port Settings", "F11"},
    {"GameSettings", "Game Settings", "F9"},
    {"Border", "Show / hide border", "F8"},
};

/* The keys a control can be put on (a run of key codes, or one key
 * under a name of its own), and None. */
static const struct {
    SDL_Keycode first;
    int count;
    const char *name;
} offered[] = {
    {SDLK_UP, 1, NULL},      {SDLK_DOWN, 1, NULL},     {SDLK_LEFT, 1, NULL},     {SDLK_RIGHT, 1, NULL},
    {SDLK_SPACE, 1, NULL},   {SDLK_RETURN, 1, NULL},   {SDLK_TAB, 1, NULL},      {SDLK_LSHIFT, 1, "Shift"},
    {SDLK_LCTRL, 1, "Ctrl"}, {SDLK_CAPSLOCK, 1, NULL}, {SDLK_BACKSPACE, 1, NULL}, {SDLK_INSERT, 1, NULL},
    {SDLK_DELETE, 1, NULL},  {SDLK_HOME, 1, NULL},     {SDLK_END, 1, NULL},      {SDLK_PAGEUP, 1, NULL},
    {SDLK_PAGEDOWN, 1, NULL}, {SDLK_A, 26, NULL},      {SDLK_0, 10, NULL},       {SDLK_F1, 12, NULL},
    {SDLK_KP_0, 1, NULL},    {SDLK_KP_1, 9, NULL},     {SDLK_SEMICOLON, 1, NULL}, {SDLK_EQUALS, 1, NULL},
    {SDLK_COMMA, 1, NULL},   {SDLK_MINUS, 1, NULL},    {SDLK_PERIOD, 1, NULL},   {SDLK_SLASH, 1, NULL},
    {SDLK_GRAVE, 1, NULL},   {SDLK_LEFTBRACKET, 1, NULL}, {SDLK_BACKSLASH, 1, NULL},
    {SDLK_RIGHTBRACKET, 1, NULL}, {SDLK_APOSTROPHE, 1, NULL}, {SDLK_UNKNOWN, 1, "None"},
};

/* In play each keyboard key sends map[its key]: [Port] Key<name>= puts
 * a control on another key, which then sends the control's 1994 key,
 * and frees the 1994 key (it sends nothing, unless another control is
 * put on it: two controls swap so).  sent[vk]: what the key's down sent,
 * which its up sends too. */
static struct {
    int loaded;
    uint8_t map[256];
    uint8_t sent[256];
} remap;

/* SDL key to virtual-key code. */
static const struct {
    SDL_Keycode key;
    uint8_t vk;
} vk_table[] = {
    {SDLK_ESCAPE, VK_ESCAPE}, {SDLK_RETURN, VK_RETURN}, {SDLK_BACKSPACE, VK_BACK},
    {SDLK_TAB, VK_TAB}, {SDLK_SPACE, VK_SPACE}, {SDLK_LEFT, VK_LEFT}, {SDLK_UP, VK_UP},
    {SDLK_RIGHT, VK_RIGHT}, {SDLK_DOWN, VK_DOWN}, {SDLK_INSERT, 0x2d}, {SDLK_DELETE, VK_DELETE},
    {SDLK_HOME, VK_HOME}, {SDLK_END, VK_END}, {SDLK_PAGEUP, VK_PRIOR}, {SDLK_PAGEDOWN, VK_NEXT},
    {SDLK_LSHIFT, VK_SHIFT}, {SDLK_RSHIFT, VK_SHIFT}, {SDLK_LCTRL, VK_CONTROL},
    {SDLK_RCTRL, VK_CONTROL}, {SDLK_LALT, VK_MENU}, {SDLK_RALT, VK_MENU},
    {SDLK_CAPSLOCK, VK_CAPITAL}, {SDLK_PAUSE, 0x13}, {SDLK_KP_MULTIPLY, 0x6a},
    {SDLK_KP_PLUS, VK_ADD}, {SDLK_KP_MINUS, VK_SUBTRACT}, {SDLK_KP_PERIOD, 0x6e},
    {SDLK_KP_DIVIDE, 0x6f}, {SDLK_KP_ENTER, VK_RETURN}, {SDLK_SEMICOLON, 0xba},
    {SDLK_EQUALS, 0xbb}, {SDLK_COMMA, 0xbc}, {SDLK_MINUS, 0xbd}, {SDLK_PERIOD, 0xbe},
    {SDLK_SLASH, 0xbf}, {SDLK_GRAVE, 0xc0}, {SDLK_LEFTBRACKET, 0xdb}, {SDLK_BACKSLASH, 0xdc},
    {SDLK_RIGHTBRACKET, 0xdd}, {SDLK_APOSTROPHE, 0xde},
    {SDLK_AC_BACK, VK_ESCAPE},  /* Android's Back */
};

/* Characters of the keys that type one that is not their own code:
 * plain and with Shift. */
static const struct {
    uint8_t vk;
    char plain, shifted;
} char_table[] = {
    {'0', '0', ')'}, {'1', '1', '!'}, {'2', '2', '@'}, {'3', '3', '#'}, {'4', '4', '$'},
    {'5', '5', '%'}, {'6', '6', '^'}, {'7', '7', '&'}, {'8', '8', '*'}, {'9', '9', '('},
    {0xba, ';', ':'}, {0xbb, '=', '+'}, {0xbc, ',', '<'}, {0xbd, '-', '_'}, {0xbe, '.', '>'},
    {0xbf, '/', '?'}, {0xc0, '`', '~'}, {0xdb, '[', '{'}, {0xdc, '\\', '|'}, {0xdd, ']', '}'},
    {0xde, '\'', '"'}, {VK_SPACE, ' ', ' '}, {VK_RETURN, 13, 13}, {VK_ESCAPE, 27, 27},
    {VK_BACK, 8, 8}, {VK_TAB, 9, 9}, {0x6a, '*', '*'}, {VK_ADD, '+', '+'},
    {VK_SUBTRACT, '-', '-'}, {0x6e, '.', '.'}, {0x6f, '/', '/'},
};

static int vk_of(SDL_Keycode k)
{
    size_t i;

    if (k >= 'a' && k <= 'z')
        return (int)(k - 'a' + 'A');
    if (k >= '0' && k <= '9')
        return (int)k;
    if (k >= SDLK_F1 && k <= SDLK_F12)
        return 0x70 + (int)(k - SDLK_F1);
    if (k >= SDLK_KP_1 && k <= SDLK_KP_9)
        return 0x61 + (int)(k - SDLK_KP_1);
    if (k == SDLK_KP_0)
        return 0x60;
    for (i = 0; i < sizeof vk_table / sizeof vk_table[0]; i++)
        if (vk_table[i].key == k)
            return vk_table[i].vk;
    return 0;
}

/* The key a name (SDL's, or Ctrl, Shift) is; 0 for None or no key. */
static int vk_named(const char *name)
{
    uint32_t k[WIN_KEYS];

    return win_key_names(name, k) == 1 ? vk_of((SDL_Keycode)k[0]) : 0;
}

static void load_map(void)
{
    char key[32], spec[64];
    int to[SDL_arraysize(controls)], from[SDL_arraysize(controls)];
    size_t i;
    int vk;

    for (vk = 0; vk < 256; vk++)
        remap.map[vk] = (uint8_t)vk;
    for (i = 0; i < SDL_arraysize(controls); i++) {
        SDL_snprintf(key, sizeof key, "Key%s", controls[i].name);
        from[i] = vk_named(controls[i].key);
        to[i] = port_setting(key, spec, sizeof spec) && (vk_named(spec) || !SDL_strcasecmp(spec, "None"))
                    ? vk_named(spec) : from[i];
        if (to[i] != from[i])
            remap.map[from[i]] = 0;
    }
    for (i = 0; i < SDL_arraysize(controls); i++)
        if (to[i] != from[i] && to[i])
            remap.map[to[i]] = (uint8_t)from[i];
    remap.loaded = 1;
}

/* In play: keys go to the game's main window (the top-level window of
 * the game's that has no owner, unlike its dialogs, Navigation, Watch and
 * help windows), no menu is open and Alt is not held (Alt combinations
 * are the menus' and the accelerators', as in 1994). */
static int in_play(void)
{
    Wnd *w = wnd_get(user_key_target());

    while (w && wnd_is_child(w))
        w = wnd_get(w->parent);
    return w && !w->parent && !dialog_is(w->hwnd) && w->inst != PORT_INSTANCE && w->inst != WINHELP_INSTANCE &&
           !menu_running() && !(keys[VK_MENU] & 0x80);
}

/* The game's key for keyboard key vk (own: a key the game already knows,
 * the pad's), the one its down sent for its up and repeats. */
static int played(int vk, int down, int repeat, int own)
{
    if (own)
        return vk;
    if (down && !repeat) {
        if (!remap.loaded)
            load_map();
        remap.sent[vk] = in_play() ? remap.map[vk] : (uint8_t)vk;
    }
    return remap.sent[vk];
}

const KeyControl *input_control(int i)
{
    return i >= 0 && i < (int)SDL_arraysize(controls) ? &controls[i] : NULL;
}

/* Valid until the next call. */
const char *input_key_choice(int i)
{
    size_t r;

    for (r = 0; r < SDL_arraysize(offered); i -= offered[r++].count)
        if (i >= 0 && i < offered[r].count)
            return offered[r].name ? offered[r].name : SDL_GetKeyName(offered[r].first + (SDL_Keycode)i);
    return NULL;
}

void input_reload(void)
{
    remap.loaded = 0;
}

/* The character a key types with the current shift state, or 0. */
static int char_of(int vk)
{
    int shift = (keys[VK_SHIFT] & 0x80) != 0;
    size_t i;

    if (vk >= 'A' && vk <= 'Z')
        return shift != (keys[VK_CAPITAL] & 1) ? vk : vk + 'a' - 'A';
    if (vk >= 0x60 && vk <= 0x69)
        return '0' + vk - 0x60;
    for (i = 0; i < sizeof char_table / sizeof char_table[0]; i++)
        if (char_table[i].vk == vk)
            return (uint8_t)(shift ? char_table[i].shifted : char_table[i].plain);
    return 0;
}

/* WM_KEYDOWN/UP, or WM_SYSKEYDOWN/UP while Alt is held (and for F10,
 * and for releasing Alt when no other key came between). */
static void post_key(int vk, int down, int repeat)
{
    int alt = (keys[VK_MENU] & 0x80) != 0;
    int sys = (alt && !(keys[VK_CONTROL] & 0x80)) || vk == VK_F10 || (vk == VK_MENU && alt_alone);
    UINT msg = sys ? (down ? WM_SYSKEYDOWN : WM_SYSKEYUP) : (down ? WM_KEYDOWN : WM_KEYUP);
    LPARAM lp = 1 | (alt ? KF_ALT : 0) | (repeat || !down ? KF_REPEAT : 0) | (down ? 0 : KF_UP);
    HWND target = user_key_target();

    if (target)
        PostMessage(target, msg, (WPARAM)vk, lp);
}

/* The port's function keys, beside the Alt combinations that do the
 * same: Port Settings (Alt+P) and the game's Game Settings (its Alt+G,
 * command 0xc0, in its main window only); and F8 shows or hides the
 * game's border.  1994 has no use for F11, and one for F8 and F9 only as
 * cheat keys, which they stay while cheats are on. */
#define CMD_GAME_SETTINGS 0xc0

static int port_key(int vk, int down)
{
    HWND target = user_key_target();

    if (vk == VK_F11) {
        if (down && target && !menu_running())
            PostMessage(target, WM_SYSCHAR, SETTINGS_CHAR, 1 | KF_ALT);
        return 1;
    }
    if (vk == VK_F9 && !g_951c) {
        if (down && in_play())
            PostMessage(main_window, WM_COMMAND, CMD_GAME_SETTINGS, MAKELONG(0, 1));
        return 1;
    }
    if (vk == VK_F8 && !g_951c) {
        if (down && in_play())
            look_toggle_border();
        return 1;
    }
    return 0;
}

static void on_key(SDL_Keycode key, int down, int repeat, int own)
{
    int vk = vk_of(key);

    if (!vk)
        return;
    if (vk == VK_RETURN && down && !repeat && keys[VK_MENU] & 0x80 && !(keys[VK_CONTROL] & 0x80)) {
        host_key = vk;
        alt_alone = 0;
        settings_toggle_window();
        return;
    }
    if (vk == host_key) {
        host_key = down ? vk : 0;
        return;
    }
    if (!(vk = played(vk, down, repeat, own)) || port_key(vk, down && !repeat))
        return;
    if (down) {
        if (!(keys[vk] & 0x80))
            keys[vk] ^= 1;
        keys[vk] |= 0x80;
        alt_alone = vk == VK_MENU || vk == VK_F10 ? !repeat || alt_alone : 0;
        menu_key_tapped = 0;
        post_key(vk, 1, repeat);
    } else {
        menu_key_tapped = alt_alone && (vk == VK_MENU || vk == VK_F10);
        if (vk == eaten_key)
            eaten_key = 0;
        else
            post_key(vk, 0, 0);
        keys[vk] &= 0x7f;
        if (vk == VK_MENU || vk == VK_F10)
            alt_alone = 0;
    }
}

static void on_mouse(UINT msg, float wx, float wy)
{
    WPARAM wp = 0;
    int x, y;
    HWND h;

    video_map_point(wx, wy, &x, &y);
    cursor.x = (int16_t)x;
    cursor.y = (int16_t)y;
    if (keys[VK_LBUTTON] & 0x80)
        wp |= MK_LBUTTON;
    if (keys[VK_RBUTTON] & 0x80)
        wp |= MK_RBUTTON;
    if (keys[VK_SHIFT] & 0x80)
        wp |= MK_SHIFT;
    if (keys[VK_CONTROL] & 0x80)
        wp |= MK_CONTROL;
    h = wnd_at(x, y);
    if (msg == WM_MOUSEMOVE)
        controls_hover(h);
    wnd_send_click(h, msg, x, y, wp);
}

static void on_button(const SDL_MouseButtonEvent *e)
{
    int right = e->button == SDL_BUTTON_RIGHT;
    int vk = right ? VK_RBUTTON : VK_LBUTTON;
    UINT msg;

    if (e->down) {
        keys[vk] |= 0x80;
        msg = right ? WM_RBUTTONDOWN : e->clicks == 2 ? WM_LBUTTONDBLCLK : WM_LBUTTONDOWN;
    } else {
        keys[vk] &= 0x7f;
        msg = right ? WM_RBUTTONUP : WM_LBUTTONUP;
    }
    on_mouse(msg, e->x, e->y);
}

void win_pump(void)
{
    SDL_Event ev;
    uint32_t now;
    HWND target;

    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
        case SDL_EVENT_QUIT:
            if ((target = GetActiveWindow()) != 0)
                PostMessage(target, WM_CLOSE, 0, 0);
            else
                PostQuitMessage(0);
            break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            on_key(ev.key.key, ev.key.down, ev.key.repeat, 0);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            on_mouse(WM_MOUSEMOVE, ev.motion.x, ev.motion.y);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            on_button(&ev.button);
            break;
        case SDL_EVENT_WINDOW_MINIMIZED:
        case SDL_EVENT_WINDOW_RESTORED:
            win_host_minimized(ev.type == SDL_EVENT_WINDOW_MINIMIZED);
            break;
        case SDL_EVENT_WINDOW_EXPOSED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            video_expose();
            break;
        default:
            break;
        }
    }
    pad_poll();
    cheats_poll();
    wavemix_notify();
    mci_notify();
    now = platform_time_ms();
    if (now - last_tick >= TICK_MS) {
        last_tick = now;
        app_tick();
    }
}

void input_key(uint32_t key, int down)
{
    on_key((SDL_Keycode)key, down, 0, 1);
}

int win_key_names(const char *spec, uint32_t out[WIN_KEYS])
{
    static const struct {
        const char *name;
        SDL_Keycode key;
    } modifiers[] = {{"Alt", SDLK_LALT}, {"Ctrl", SDLK_LCTRL}, {"Shift", SDLK_LSHIFT}};
    char buf[64], *part, *save;
    int n = 0;
    size_t i;

    SDL_strlcpy(buf, spec, sizeof buf);
    for (part = SDL_strtok_r(buf, "+", &save); part; part = SDL_strtok_r(NULL, "+", &save)) {
        if (n == WIN_KEYS)
            return 0;
        out[n] = SDL_GetKeyFromName(part);
        for (i = 0; i < SDL_arraysize(modifiers); i++)
            if (!SDL_strcasecmp(part, modifiers[i].name))
                out[n] = modifiers[i].key;
        if (out[n++] == SDLK_UNKNOWN)
            return 0;
    }
    return n;
}

/* WM_CHAR for WM_KEYDOWN, WM_SYSCHAR for WM_SYSKEYDOWN, when the key
 * types a character (Ctrl+letter gives the control code). */
BOOL TranslateMessage(const MSG *m)
{
    int c;

    if (m->message != WM_KEYDOWN && m->message != WM_SYSKEYDOWN)
        return 0;
    c = char_of((int)m->wParam);
    if (keys[VK_CONTROL] & 0x80 && m->wParam >= 'A' && m->wParam <= 'Z')
        c = (int)m->wParam - 'A' + 1;
    if (!c)
        return 0;
    return PostMessage(m->hwnd, m->message == WM_KEYDOWN ? WM_CHAR : WM_SYSCHAR, (WPARAM)c, m->lParam);
}

/* The menu loop ended on vk's key-down and takes its release too, held
 * or already queued, so the window never sees it. */
void input_eat_key_up(int vk)
{
    if (keys[vk & 0xff] & 0x80)
        eaten_key = vk;
    else if (!user_unpost(WM_KEYUP, (WPARAM)vk))
        user_unpost(WM_SYSKEYUP, (WPARAM)vk);
}

int input_menu_key_tapped(void)
{
    int tapped = menu_key_tapped;

    menu_key_tapped = 0;
    return tapped;
}

int16_t GetKeyState(int16_t vk)
{
    return (int16_t)((keys[vk & 0xff] & 0x80 ? 0xff80 : 0) | (keys[vk & 0xff] & 1));
}

int16_t GetAsyncKeyState(int16_t vk)
{
    win_pump();
    return (int16_t)(keys[vk & 0xff] & 0x80 ? 0x8000 : 0);
}

void GetKeyboardState(BYTE *k)
{
    memcpy(k, keys, sizeof keys);
}

void SetKeyboardState(BYTE *k)
{
    memcpy(keys, k, sizeof keys);
}

/* The pointer for a hit-test code, as DefWindowProc's WM_SETCURSOR chose
 * it: the sizing arrows on a sizing border, else the arrow.  The host's
 * own system cursors stand in for USER.EXE's. */
void input_cursor(int hit)
{
    static const SDL_SystemCursor sizing[] = {
        SDL_SYSTEM_CURSOR_EW_RESIZE,   SDL_SYSTEM_CURSOR_EW_RESIZE,   SDL_SYSTEM_CURSOR_NS_RESIZE,
        SDL_SYSTEM_CURSOR_NWSE_RESIZE, SDL_SYSTEM_CURSOR_NESW_RESIZE, SDL_SYSTEM_CURSOR_NS_RESIZE,
        SDL_SYSTEM_CURSOR_NESW_RESIZE, SDL_SYSTEM_CURSOR_NWSE_RESIZE,
    };
    static SDL_Cursor *made[SDL_SYSTEM_CURSOR_COUNT];
    static int shown = -1;
    int i = hit >= HTLEFT && hit <= HTBOTTOMRIGHT ? (int)sizing[hit - HTLEFT] : (int)SDL_SYSTEM_CURSOR_DEFAULT;

    if (i == shown)
        return;
    if (!made[i])
        made[i] = SDL_CreateSystemCursor((SDL_SystemCursor)i);
    if (made[i] && SDL_SetCursor(made[i]))
        shown = i;
}

void GetCursorPos(POINT *p)
{
    *p = cursor;
}

void SetCursorPos(int16_t x, int16_t y)
{
    cursor.x = x;
    cursor.y = y;
}
