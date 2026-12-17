/* Game controller on SDL3: of the gamepads SDL knows the layout of (its
 * standard mapping: Xbox, PlayStation, Switch, Steam Deck ...), the one
 * last used: every one is open, and a button pressed or a stick pushed
 * on another makes it the one (a handheld may list devices that never
 * send anything before its own controls).  At first it is the touch
 * controls' where there are, else the first gamepad, else the first
 * other joystick, whose buttons and hat are taken in the usual order.
 * Controllers may come and go at any time: whenever SDL tells of one
 * added or removed, they are opened again.
 *
 * Touch controls are a virtual gamepad of SDL's, attached when
 * INSPACE_TOUCH is set (Android with a touchscreen); the on-screen
 * controls (android/.../TouchControls.java) set its stick and buttons. */
#include "platform/platform.h"

#include <SDL3/SDL.h>
#ifdef SDL_PLATFORM_ANDROID
#include <jni.h>
#endif

#define TRIGGER_DOWN 16384      /* a trigger counts as held from half way */
#define STICK_USED 16384        /* a stick pushed half way picks its gamepad */
#define GAMEPADS 8

static struct {
    int started;                /* 1: watching, -1: no controllers here */
    SDL_AtomicInt changed;      /* a controller was added or removed */
    SDL_Gamepad *open[GAMEPADS];
    int count;
    SDL_Gamepad *gamepad;       /* the one in use, of open[] */
    SDL_Joystick *joystick;     /* the gamepad's, or one without a mapping */
} pad;

static struct {
    SDL_JoystickID id;          /* the touch controls' gamepad, 0: none */
    SDL_AtomicInt stick;        /* x in the low 16 bits, y in the high */
    SDL_AtomicInt buttons;      /* 1 << PAD_x */
    SDL_AtomicInt state;        /* TOUCH_x */
} touch;

enum { TOUCH_FLYING = 1, TOUCH_OTHER_PAD = 2 };

static const struct {
    SDL_GamepadButton sdl;
    int button;
} gamepad_buttons[] = {
    {SDL_GAMEPAD_BUTTON_SOUTH, PAD_A}, {SDL_GAMEPAD_BUTTON_EAST, PAD_B},
    {SDL_GAMEPAD_BUTTON_WEST, PAD_X}, {SDL_GAMEPAD_BUTTON_NORTH, PAD_Y},
    {SDL_GAMEPAD_BUTTON_BACK, PAD_BACK}, {SDL_GAMEPAD_BUTTON_START, PAD_START},
    {SDL_GAMEPAD_BUTTON_LEFT_STICK, PAD_LEFT_STICK}, {SDL_GAMEPAD_BUTTON_RIGHT_STICK, PAD_RIGHT_STICK},
    {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, PAD_LEFT_SHOULDER},
    {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PAD_RIGHT_SHOULDER},
    {SDL_GAMEPAD_BUTTON_DPAD_UP, PAD_UP}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, PAD_DOWN},
    {SDL_GAMEPAD_BUTTON_DPAD_LEFT, PAD_LEFT}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, PAD_RIGHT},
};

static const struct {
    SDL_GamepadAxis sdl;
    int button;
} gamepad_triggers[] = {
    {SDL_GAMEPAD_AXIS_LEFT_TRIGGER, PAD_LEFT_TRIGGER}, {SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, PAD_RIGHT_TRIGGER},
};

/* A joystick's buttons by number [uncertain: the order most PC pads
 * without a mapping report], and its first hat as the d-pad. */
static const int joystick_buttons[] = {
    PAD_A, PAD_B, PAD_X, PAD_Y, PAD_LEFT_SHOULDER, PAD_RIGHT_SHOULDER, PAD_BACK, PAD_START,
    PAD_LEFT_STICK, PAD_RIGHT_STICK,
};

static const struct {
    Uint8 hat;
    int button;
} joystick_hat[] = {
    {SDL_HAT_UP, PAD_UP}, {SDL_HAT_DOWN, PAD_DOWN}, {SDL_HAT_LEFT, PAD_LEFT}, {SDL_HAT_RIGHT, PAD_RIGHT},
};

static void close_pads(void)
{
    int i;

    for (i = 0; i < pad.count; i++)
        SDL_CloseGamepad(pad.open[i]);
    if (!pad.gamepad && pad.joystick)
        SDL_CloseJoystick(pad.joystick);
    pad.count = 0;
    pad.gamepad = NULL;
    pad.joystick = NULL;
}

static void use(SDL_Gamepad *g)
{
    pad.gamepad = g;
    pad.joystick = SDL_GetGamepadJoystick(g);
    SDL_Log("controller: %s", SDL_GetGamepadName(g));
}

/* Every gamepad opened again; the one in use stays so if it is still
 * there, else the touch controls', else the first. */
static void scan(void)
{
    SDL_JoystickID *ids, using = pad.gamepad ? SDL_GetGamepadID(pad.gamepad) : touch.id;
    int i, n;

    close_pads();
    if ((ids = SDL_GetGamepads(&n)) != NULL)
        for (i = 0; i < n && pad.count < GAMEPADS; i++)
            if ((pad.open[pad.count] = SDL_OpenGamepad(ids[i])) != NULL)
                pad.count++;
    SDL_free(ids);
    for (i = 0; i < pad.count && SDL_GetGamepadID(pad.open[i]) != using; i++)
        ;
    if (pad.count)
        use(pad.open[i < pad.count ? i : 0]);
    if (pad.joystick || (ids = SDL_GetJoysticks(&n)) == NULL)
        return;
    if (n > 0)
        pad.joystick = SDL_OpenJoystick(ids[0]);
    SDL_free(ids);
}

/* Called by SDL for every event as it is queued, on any thread. */
static bool SDLCALL watch(void *user, SDL_Event *e)
{
    (void)user;
    if (e->type == SDL_EVENT_JOYSTICK_ADDED || e->type == SDL_EVENT_JOYSTICK_REMOVED)
        SDL_SetAtomicInt(&pad.changed, 1);
    return true;
}

/* Called by SDL for the touch controls' gamepad as it updates. */
static void SDLCALL touch_update(void *user)
{
    SDL_Joystick *j = SDL_GetJoystickFromID(touch.id);
    uint32_t stick = (uint32_t)SDL_GetAtomicInt(&touch.stick);
    uint32_t held = (uint32_t)SDL_GetAtomicInt(&touch.buttons);
    size_t i;

    (void)user;
    SDL_SetJoystickVirtualAxis(j, SDL_GAMEPAD_AXIS_LEFTX, (Sint16)(stick & 0xffff));
    SDL_SetJoystickVirtualAxis(j, SDL_GAMEPAD_AXIS_LEFTY, (Sint16)(stick >> 16));
    for (i = 0; i < SDL_arraysize(gamepad_buttons); i++)
        SDL_SetJoystickVirtualButton(j, gamepad_buttons[i].sdl, held >> gamepad_buttons[i].button & 1);
    for (i = 0; i < SDL_arraysize(gamepad_triggers); i++)
        SDL_SetJoystickVirtualAxis(j, gamepad_triggers[i].sdl,
                                   held >> gamepad_triggers[i].button & 1 ? SDL_JOYSTICK_AXIS_MAX : 0);
}

void platform_touch_attach(void)
{
    SDL_VirtualJoystickDesc desc;

    if (touch.id || !SDL_InitSubSystem(SDL_INIT_GAMEPAD))
        return;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.name = "Touch controls";
    desc.Update = touch_update;
    touch.id = SDL_AttachVirtualJoystick(&desc);
    SDL_Log("touch controls: %s", touch.id ? "attached" : SDL_GetError());
}

void platform_touch_set(int x, int y, uint32_t buttons)
{
    SDL_SetAtomicInt(&touch.stick, (int)((uint32_t)(uint16_t)x | (uint32_t)(uint16_t)y << 16));
    SDL_SetAtomicInt(&touch.buttons, (int)buttons);
}

void platform_touch_flying(int on)
{
    int other = pad.joystick && SDL_GetJoystickID(pad.joystick) != touch.id;
    int state = (on ? TOUCH_FLYING : 0) | (other ? TOUCH_OTHER_PAD : 0);

    if (touch.id && SDL_SetAtomicInt(&touch.state, state) != state)
        SDL_Log("touch controls: %s%s", on ? "flying" : "not flying", other ? ", another controller" : "");
}

/* The controller in use, chosen again after a change. */
static int connected(void)
{
    if (!pad.started) {
        SDL_SetAtomicInt(&pad.changed, 1);
        pad.started = SDL_InitSubSystem(SDL_INIT_GAMEPAD) && SDL_AddEventWatch(watch, NULL) ? 1 : -1;
        if (SDL_getenv("INSPACE_TOUCH"))
            platform_touch_attach();
    }
    if (pad.started < 0)
        return 0;
    if (SDL_SetAtomicInt(&pad.changed, 0))
        scan();
    return pad.joystick != NULL;
}

static uint16_t axis(Sint16 v)
{
    return (uint16_t)(v + 32768);
}

static uint32_t gamepad_held(SDL_Gamepad *g)
{
    uint32_t held = 0;
    size_t i;

    for (i = 0; i < SDL_arraysize(gamepad_buttons); i++)
        if (SDL_GetGamepadButton(g, gamepad_buttons[i].sdl))
            held |= 1u << gamepad_buttons[i].button;
    for (i = 0; i < SDL_arraysize(gamepad_triggers); i++)
        if (SDL_GetGamepadAxis(g, gamepad_triggers[i].sdl) >= TRIGGER_DOWN)
            held |= 1u << gamepad_triggers[i].button;
    return held;
}

static int used(SDL_Gamepad *g)
{
    return gamepad_held(g) || SDL_abs(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX)) >= STICK_USED
           || SDL_abs(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY)) >= STICK_USED;
}

/* Another gamepad being used becomes the one. */
static void follow_use(void)
{
    int i;

    for (i = 0; i < pad.count; i++)
        if (pad.open[i] != pad.gamepad && used(pad.open[i])) {
            use(pad.open[i]);
            return;
        }
}

static uint32_t joystick_held(void)
{
    Uint8 hat = SDL_GetNumJoystickHats(pad.joystick) > 0 ? SDL_GetJoystickHat(pad.joystick, 0) : 0;
    uint32_t held = 0;
    size_t i;

    for (i = 0; i < SDL_arraysize(joystick_buttons); i++)
        if (SDL_GetJoystickButton(pad.joystick, (int)i))
            held |= 1u << joystick_buttons[i];
    for (i = 0; i < SDL_arraysize(joystick_hat); i++)
        if (hat & joystick_hat[i].hat)
            held |= 1u << joystick_hat[i].button;
    return held;
}

int platform_pad_read(PlatformPad *out)
{
    SDL_zerop(out);
    out->x = out->y = 32768;
    if (!connected())
        return 0;
    follow_use();
    if (pad.gamepad) {
        out->x = axis(SDL_GetGamepadAxis(pad.gamepad, SDL_GAMEPAD_AXIS_LEFTX));
        out->y = axis(SDL_GetGamepadAxis(pad.gamepad, SDL_GAMEPAD_AXIS_LEFTY));
        out->buttons = gamepad_held(pad.gamepad);
        out->gamepad = 1;
    } else {
        if (SDL_GetNumJoystickAxes(pad.joystick) >= 2) {
            out->x = axis(SDL_GetJoystickAxis(pad.joystick, 0));
            out->y = axis(SDL_GetJoystickAxis(pad.joystick, 1));
        }
        out->buttons = joystick_held();
    }
    return 1;
}

#ifdef SDL_PLATFORM_ANDROID
JNIEXPORT void JNICALL Java_org_inspace_port_TouchControls_nativeSet(JNIEnv *env, jclass cls, jint x, jint y,
                                                                     jint buttons)
{
    (void)env;
    (void)cls;
    platform_touch_set(x, y, (uint32_t)buttons);
}

JNIEXPORT jint JNICALL Java_org_inspace_port_TouchControls_nativeState(JNIEnv *env, jclass cls)
{
    (void)env;
    (void)cls;
    return SDL_GetAtomicInt(&touch.state);
}
#endif
