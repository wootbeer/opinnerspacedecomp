/* The game controller (platform_pad_read) as the game knew one: the
 * 1994 joystick on the game port, which ISPACE.DLL reads (ispace_joy.c),
 * and keys for its buttons.  The left stick is joystick A's stick, the
 * face buttons A and B its buttons 1 and 2, X and Y buttons 3 and 4 of
 * a four-button stick (on a two-button one they were joystick B's, not
 * there).  Every button also sends the keys of a table (INSPACE.INI
 * [Port] Pad<name>= overrides them), except the joystick's buttons while
 * the game reads the joystick: then they are only the joystick's.
 * Back + Start opens the port's settings screen (settings.c).  A
 * gamepad found turns the joystick on and calibrates it, unless the
 * player chose otherwise (ispace_joy_automatic).  Touch controls show
 * while the player flies a wave (platform_touch_flying). */
#include <SDL3/SDL_stdinc.h>

#include "user.h"
#include "ispace.h"
#include "game.h"
#include "platform/platform.h"

#define JOYSTICK_MS 500         /* after a read the game counts as reading the joystick */

static const int port_buttons[4] = {PAD_A, PAD_B, PAD_X, PAD_Y};

#define BIT(b) (1u << (b))
#define COMBOS 1

/* Each binding's INI name (Pad<name>), its name for the settings screen,
 * its buttons and its keys by default: what the game uses them for in a
 * wave, in dialogs and lists.  A binding of more than one button (a
 * combination) sends its keys while all are held; a button that is in a
 * combination sends its own keys when let go, if no combination was
 * made while it was held. */
static const PadBinding bindings[PAD_BUTTONS + COMBOS] = {
    [PAD_A] = {"A", "A", BIT(PAD_A), "Return"},                 /* OK, choose; fire weapon */
    [PAD_B] = {"B", "B", BIT(PAD_B), "Escape"},                 /* cancel; leave the wave */
    [PAD_X] = {"X", "X", BIT(PAD_X), "Space"},                  /* press a button, tick a box; fire gun */
    [PAD_Y] = {"Y", "Y", BIT(PAD_Y), "Tab"},                    /* next control; change weapon */
    [PAD_BACK] = {"Back", "Back", BIT(PAD_BACK), "Escape"},
    [PAD_START] = {"Start", "Start", BIT(PAD_START), "P"},      /* Perspective Shifting */
    [PAD_LEFT_STICK] = {"LeftStick", "Left stick", BIT(PAD_LEFT_STICK), "Return"}, /* also while A is the joystick's */
    [PAD_RIGHT_STICK] = {"RightStick", "Right stick", BIT(PAD_RIGHT_STICK), "Alt+G"},      /* Game Settings */
    [PAD_LEFT_SHOULDER] = {"LeftShoulder", "Left shoulder", BIT(PAD_LEFT_SHOULDER), "H"},  /* call the ambulance */
    [PAD_RIGHT_SHOULDER] = {"RightShoulder", "Right shoulder", BIT(PAD_RIGHT_SHOULDER), "R"}, /* new ship target */
    [PAD_UP] = {"Up", "D-pad up", BIT(PAD_UP), "Up"},           /* thrust */
    [PAD_DOWN] = {"Down", "D-pad down", BIT(PAD_DOWN), "Down"}, /* brake */
    [PAD_LEFT] = {"Left", "D-pad left", BIT(PAD_LEFT), "Left"}, /* turn */
    [PAD_RIGHT] = {"Right", "D-pad right", BIT(PAD_RIGHT), "Right"},
    [PAD_LEFT_TRIGGER] = {"LeftTrigger", "Left trigger", BIT(PAD_LEFT_TRIGGER), "Ctrl"},   /* turbo thrust */
    [PAD_RIGHT_TRIGGER] = {"RightTrigger", "Right trigger", BIT(PAD_RIGHT_TRIGGER), "CapsLock"}, /* cloak or shield */
    [PAD_BUTTONS] = {"Back+Start", "Back + Start", BIT(PAD_BACK) | BIT(PAD_START), SETTINGS_KEYS},
};

#define BINDINGS ((int)SDL_arraysize(bindings))

static struct {
    int loaded;
    int stale;                  /* read the INI again once no button is held */
    uint32_t keys[BINDINGS][WIN_KEYS];
    int count[BINDINGS];
    uint32_t combo_buttons;     /* buttons in a combination */
    uint32_t held;              /* buttons held at the last poll */
    uint32_t sent;              /* bindings whose keys are down */
    uint32_t combined;          /* held buttons that made a combination */
    uint32_t port_read;         /* when the game port was read last */
    int port_count;             /* how many buttons it was read with */
    int gamepad;                /* a gamepad was there at the last poll */
} pad;

static int is_combo(int b)
{
    return (bindings[b].buttons & (bindings[b].buttons - 1)) != 0;
}

/* The table with the INI's overrides ("None": no keys). */
static void load_keys(void)
{
    char key[32], spec[64];
    int i;

    pad.loaded = 1;
    pad.stale = 0;
    pad.combo_buttons = 0;
    for (i = 0; i < BINDINGS; i++) {
        SDL_snprintf(key, sizeof key, "Pad%s", bindings[i].name);
        if (!port_setting(key, spec, sizeof spec))
            SDL_strlcpy(spec, bindings[i].keys, sizeof spec);
        pad.count[i] = SDL_strcasecmp(spec, "None") ? win_key_names(spec, pad.keys[i]) : 0;
        if (is_combo(i))
            pad.combo_buttons |= bindings[i].buttons;
    }
}

const PadBinding *pad_binding(int i)
{
    return i >= 0 && i < BINDINGS ? &bindings[i] : NULL;
}

/* The keys are read again from the INI once no button is held, so that
 * a held button lets go of the keys it pressed; a gamepad there counts
 * as found again (PadAutoJoystick may have been turned on). */
void pad_reload(void)
{
    pad.stale = 1;
    pad.gamepad = 0;
}

static void send_keys(int b, int down)
{
    int k, n = pad.count[b];

    for (k = 0; k < n; k++)
        input_key(pad.keys[b][down ? k : n - 1 - k], down);
}

/* A button of a combination: its keys pressed and released when it is
 * let go, unless it made a combination meanwhile. */
static void tap_on_release(int b, uint32_t held)
{
    uint32_t m = bindings[b].buttons;

    if (pad.held & m && !(held & m) && !(pad.combined & m)) {
        send_keys(b, 1);
        send_keys(b, 0);
    }
}

/* Any other binding: its keys down while all its buttons are. */
static void follow(int b, uint32_t held)
{
    uint32_t m = bindings[b].buttons;
    int on = (held & m) == m;

    if (on && is_combo(b))
        pad.combined |= m;
    if (on != (int)(pad.sent >> b & 1)) {
        send_keys(b, on);
        pad.sent ^= BIT(b);
    }
}

int pad_game_port(uint16_t count[2], uint16_t *buttons, int n)
{
    PlatformPad p;
    int i;

    pad.port_read = platform_time_ms();
    pad.port_count = n;
    if (!platform_pad_read(&p))
        return 0;
    count[0] = (uint16_t)(p.x >> PAD_COUNT_SHIFT);
    count[1] = (uint16_t)(p.y >> PAD_COUNT_SHIFT);
    *buttons = 0;
    for (i = 0; i < n; i++)
        if (p.buttons & 1u << port_buttons[i])
            *buttons |= (uint16_t)(1 << i);
    return 1;
}

/* In a wave (state 1, 7:0000), the player steering (flow_interactive),
 * with the game's window active: no dialog, help or settings over it. */
static int flying(void)
{
    return game_state == 1 && flow_interactive && GetActiveWindow() == main_window;
}

void pad_poll(void)
{
    PlatformPad p;
    uint32_t held;
    int i;

    platform_pad_read(&p);
    platform_touch_flying(flying());
    if (p.gamepad != pad.gamepad && !ispace_joy_dialog()) {
        pad.gamepad = p.gamepad;
        if (p.gamepad)
            ispace_joy_automatic();
    }
    held = p.buttons;
    if (platform_time_ms() - pad.port_read < JOYSTICK_MS)
        for (i = 0; i < pad.port_count; i++)
            held &= ~BIT(port_buttons[i]);
    if (!pad.loaded || (pad.stale && !held && !pad.held))
        load_keys();
    if (held == pad.held)
        return;
    for (i = 0; i < BINDINGS; i++) {
        if (!is_combo(i) && bindings[i].buttons & pad.combo_buttons)
            tap_on_release(i, held);
        else
            follow(i, held);
    }
    pad.combined &= held;
    pad.held = held;
}
