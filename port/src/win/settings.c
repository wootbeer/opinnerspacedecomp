/* The port's settings screen: its own INSPACE.INI [Port] options in
 * dialogs with the game's Windows 3.1 controls, built from the table
 * below: the first page's buttons open the display's, the sound's, the
 * keyboard's controls, the gamepad's keys, and About... the port's
 * credits and licences.  The text is as large as the screen has room for
 * (font_points).  OK writes what
 * changed, Cancel nothing (port/README.md "Settings screen").  It is a modal
 * dialog of another task, as WinHelp was: the game's idle check (2:11f8)
 * sees another task's window active and stops the game (and its music),
 * and starts it again when the dialog has gone. */
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_misc.h>
#include <SDL3/SDL_stdinc.h>

#include "video.h"
#include "theme.h"
#include "seethrough.h"
#include "tween.h"
#include "user.h"
#include "cheats.h"
#include "ispace.h"
#include "look.h"
#include "loudness.h"
#include "places.h"
#include "reverb.h"
#include "platform/tone.h"

#define INI "INSPACE.INI"
#define CB_GETCOUNT (WM_USER + 6)
#define CB_RESETCONTENT (WM_USER + 11)
#define CBS_DROPDOWN 2
#define CBS_DROPDOWNLIST 3
#define BS_DEFPUSHBUTTON 1
#define BS_GROUPBOX 7
#define SS_RIGHT 2
#define SS_NOPREFIX 0x80
#define CLASS_BUTTON 0x80
#define CLASS_STATIC 0x82
#define CLASS_COMBO 0x85
#define NO_ID 0xffff
#define FIRST_ID 100            /* the control of row i is FIRST_ID + i */
#define MAX_ROWS 64
#define VALUE_LEN 256
#define GAME_INI "Inner Space"  /* the section of the game's own settings */
#define BORDER_KEY "Border"     /* the one of them with a row here */

/* Layout, in dialog units. */
#define MARGIN 7
#define COLUMN_W 140
#define COLUMNS 2
#define LINE_H 13
#define FIELD_H 12
#define LABEL_W 56
#define KEY_LABEL_W 82          /* the keyboard's controls' longer names */
#define GROUP_TOP 11
#define GROUP_BOTTOM 4
#define DROP_H 80               /* a combo box with its list */
#define BUTTON_W 50
#define ID_KEYBOARD 3           /* the Keyboard... button */
#define ID_DEFAULTS 4           /* a page's button that puts every row back */
#define ID_GAMEPAD 5            /* the Gamepad... button */
#define ID_ABOUT 6              /* the About... button */
#define ID_DISPLAY 7            /* the Display... button */
#define ID_SOUND 8              /* the Sound... button */
#define ID_CHEATS 9             /* the Cheats... button */
#define BUTTON_H 14
#define DIALOG_W (4 * MARGIN + COLUMNS * COLUMN_W + (COLUMNS - 1) * MARGIN) /* columns inside group boxes */

typedef struct Kind Kind;

/* A list of named values: choice i of `which` (INI value and label; 0
 * past the last), and what sets it at once (NULL: its module reads it). */
typedef struct {
    int (*choice)(int which, int i, const char **value, const char **label);
    int which;
    void (*apply)(int which, const char *value);
} Chooser;

typedef struct {
    char key[32];               /* [Port] key */
    char label[80];
    const Kind *kind;
    const Chooser *chooser;     /* for CHOICE */
    const char *def;            /* the value when the INI has none */
    const char *section;        /* rows of a section are together, in a group box */
} Row;

/* A control type: its columns, the control, how it shows a value and
 * reads one back. */
struct Kind {
    int columns;
    int label_w;                /* of a static label left of the control (0: none) */
    uint8_t cls;
    DWORD style;
    int height;
    void (*show)(const Row *row, HWND c, const char *value);
    void (*read)(const Row *row, HWND c, char *out, int size);
};

static void keys_show(const Row *row, HWND c, const char *value);
static void list_read(const Row *row, HWND c, char *out, int size);
static void path_show(const Row *row, HWND c, const char *value);
static void text_read(const Row *row, HWND c, char *out, int size);
static void waves_show(const Row *row, HWND c, const char *value);
static void waves_read(const Row *row, HWND c, char *out, int size);
static void choice_show(const Row *row, HWND c, const char *value);
static void choice_read(const Row *row, HWND c, char *out, int size);
static int list_choice(int which, int i, const char **value, const char **label);
static int screen_choice(int which, int i, const char **value, const char **label);
static int pad_choice(int which, int i, const char **value, const char **label);
static int keyboard_choice(int which, int i, const char **value, const char **label);

enum { LIST_THEMES, LIST_INTERFACES, LIST_PAD_JOYSTICK, LIST_LAPS };

#define LIST (CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP)
static const Kind KEYS = {1, LABEL_W, CLASS_COMBO, LIST, DROP_H, keys_show, list_read};
static const Kind KEY = {1, KEY_LABEL_W, CLASS_COMBO, LIST, DROP_H, keys_show, list_read};
static const Kind SOUNDFONT = {COLUMNS, LABEL_W, CLASS_COMBO, CBS_DROPDOWN | WS_VSCROLL | WS_TABSTOP, DROP_H, path_show,
                               text_read};
static const Kind WAVES = {1, LABEL_W, CLASS_COMBO, LIST, DROP_H, waves_show, waves_read};
static const Kind CHOICE = {1, LABEL_W, CLASS_COMBO, LIST, DROP_H, choice_show, choice_read};
/* The About page's: a line of text, half a line's, and a link (its
 * button opens the row's def in the browser). */
static const Kind TEXT = {COLUMNS, 0, CLASS_STATIC, SS_NOPREFIX, FIELD_H, NULL, NULL};
static const Kind HALF_TEXT = {1, 0, CLASS_STATIC, SS_NOPREFIX, FIELD_H, NULL, NULL};
/* The Cheats page's: a box to tick. */
static const Kind TICK = {1, 0, CLASS_BUTTON, BS_AUTOCHECKBOX | WS_TABSTOP, FIELD_H, NULL, NULL};
static const Kind LINK = {1, 0, CLASS_BUTTON, WS_TABSTOP, FIELD_H, NULL, NULL};

static const Chooser THEMES = {list_choice, LIST_THEMES, NULL};
static void interface_set(int which, const char *value);
static const Chooser INTERFACES = {list_choice, LIST_INTERFACES, interface_set};
static const Chooser BORDER = {look_border_choice, 0, look_border};
static const Chooser DOUBLE_CLICK = {wnd_double_click_choice, 0, wnd_double_click_set};
static const Chooser SCREENS = {screen_choice, 0, NULL};
static const Chooser WINDOW = {video_choice, VIDEO_WINDOW, video_set};
static const Chooser SCALE = {video_choice, VIDEO_SCALE, video_set};
static const Chooser FILTER = {video_choice, VIDEO_FILTER, video_set};
static const Chooser COLOURS = {video_choice, VIDEO_COLOURS, video_set};
static const Chooser BRIGHTNESS = {video_choice, VIDEO_BRIGHTNESS, video_set};
static const Chooser BLOOM = {video_choice, VIDEO_BLOOM, video_set};
static const Chooser SMOOTH = {tween_choice, 0, tween_set};
static const Chooser SEE_THROUGH = {seethrough_choice, 0, seethrough_set};
static const Chooser PAD_KEYS = {pad_choice, 0, NULL};
static const Chooser PAD_JOYSTICK = {list_choice, LIST_PAD_JOYSTICK, NULL};
static const Chooser LAPS = {list_choice, LIST_LAPS, NULL};
static const Chooser KEYBOARD_KEYS = {keyboard_choice, 0, NULL};
static const Chooser MIX = {ispace_sound_mix_choice, 0, ispace_sound_mix_set};
static const Chooser REVERB = {reverb_choice, 0, reverb_set};
static const Chooser STEREO = {wavemix_stereo_choice, 0, wavemix_stereo_set};
static const Chooser ALL_VOLUME = {volume_choice, VOLUME_ALL, volume_set};
static const Chooser MUSIC_VOLUME = {volume_choice, VOLUME_MUSIC, volume_set};
static const Chooser EFFECTS_VOLUME = {volume_choice, VOLUME_EFFECTS, volume_set};
static const Chooser BASS = {tone_choice, TONE_BASS, tone_choose};
static const Chooser NIGHT = {tone_choice, TONE_NIGHT, tone_choose};

/* Phones and tablets fit the picture to the screen, as before. */
#ifdef SDL_PLATFORM_ANDROID
#define DEFAULT_SCALE "Fit"
#else
#define DEFAULT_SCALE "Whole"
#endif

#define LOOK "Look and windows"
#define GAMEPLAY "Gameplay (changes 1994 play; from the next wave)"
#define WINDOW_SECTION "Window and size (Alt+Enter: windowed or fullscreen)"
#define PICTURE "Picture"
#define MOTION "In the game"
#define VOLUMES_SECTION "Volume (on top of the game's own, in Game Settings)"
#define MUSIC "Music"
#define EFFECTS "Sound effects"
#define MIX_SECTION "All sound"

enum { PAGE_PORT, PAGE_DISPLAY, PAGE_SOUND, PAGE_KEYBOARD, PAGE_GAMEPAD, PAGE_CHEATS, PAGE_ABOUT, PAGES };

/* The port's options (port/README.md "Settings"), one row each: the page
 * and its section, the [Port] key, the label, the control (and its
 * list), the default, whether it is read only when the game starts. */
static const struct {
    int page;
    const char *section;
    const char *key, *label;
    const Kind *kind;
    const Chooser *chooser;
    const char *def;
    int restart;
} options[] = {
    {PAGE_PORT, LOOK, "Theme", "Look:", &CHOICE, &THEMES, "Modern", 0},
    {PAGE_PORT, LOOK, "Interface", "Interface:", &CHOICE, &INTERFACES, "Classic", 0},
    {PAGE_PORT, LOOK, "DoubleClick", "Double click:", &CHOICE, &DOUBLE_CLICK, "0", 0},
    {PAGE_PORT, LOOK, BORDER_KEY, "Border:", &CHOICE, &BORDER, "1", 0},
    {PAGE_PORT, GAMEPLAY, "DefendersFrom", "Defenders:", &WAVES, NULL, "", 0},
    {PAGE_PORT, GAMEPLAY, "MaxLaps", "Race laps:", &CHOICE, &LAPS, "", 0},
    {PAGE_DISPLAY, WINDOW_SECTION, "Window", "Window:", &CHOICE, &WINDOW, "Windowed", 0},
    {PAGE_DISPLAY, WINDOW_SECTION, "Screen", "Size:", &CHOICE, &SCREENS, "640x480", 1},
    {PAGE_DISPLAY, WINDOW_SECTION, "Scale", "Scaling:", &CHOICE, &SCALE, DEFAULT_SCALE, 0},
    {PAGE_DISPLAY, PICTURE, "Filter", "Filter:", &CHOICE, &FILTER, "SharpSmooth", 0},
    {PAGE_DISPLAY, PICTURE, "Colours", "Colours:", &CHOICE, &COLOURS, "1994", 0},
    {PAGE_DISPLAY, PICTURE, "Brightness", "Brightness:", &CHOICE, &BRIGHTNESS, "1994", 0},
    {PAGE_DISPLAY, PICTURE, "Bloom", "Bloom:", &CHOICE, &BLOOM, "Off", 1},
    {PAGE_DISPLAY, MOTION, "Interpolate", "Smooth motion:", &CHOICE, &SMOOTH, "0", 0},
    {PAGE_DISPLAY, MOTION, "SeeThrough", "See-through:", &CHOICE, &SEE_THROUGH, "0", 0},
    {PAGE_SOUND, VOLUMES_SECTION, "Volume", "All:", &CHOICE, &ALL_VOLUME, "100", 0},
    {PAGE_SOUND, VOLUMES_SECTION, "MusicVolume", "Music:", &CHOICE, &MUSIC_VOLUME, "100", 0},
    {PAGE_SOUND, VOLUMES_SECTION, "EffectsVolume", "Effects:", &CHOICE, &EFFECTS_VOLUME, "100", 0},
    {PAGE_SOUND, MUSIC, "SoundFont", "SoundFont:", &SOUNDFONT, NULL, "", 1},
    {PAGE_SOUND, EFFECTS, "MixChannels", "Mix channels:", &CHOICE, &MIX, "", 0},
    {PAGE_SOUND, EFFECTS, "Stereo", "Stereo:", &CHOICE, &STEREO, "0", 0},
    {PAGE_SOUND, EFFECTS, "Reverb", "Reverb:", &CHOICE, &REVERB, "", 0},
    {PAGE_SOUND, MIX_SECTION, "Bass", "Deep bass:", &CHOICE, &BASS, "0", 0},
    {PAGE_SOUND, MIX_SECTION, "Night", "Night mode:", &CHOICE, &NIGHT, "0", 0},
};

/* What a pad button can send: the keys of port/README.md's Gamepad table. */
static const char *const pad_keys[] = {"Return", "Escape", "Space", "Tab", "P", "Alt+G", SETTINGS_KEYS, "H", "R",
                                       "Up", "Down", "Left", "Right", "Ctrl", "CapsLock", "None"};

#ifndef INSPACE_COMMIT
#define INSPACE_COMMIT "unknown"
#endif
#define PORT_SECTION "Operation: Inner Space \x97 native port"
#define GAME_SECTION "Operation: Inner Space"
#define CREDITS "Built with (licences in the licenses folder)"

/* The About page: the port, the game, the code and fonts it is built with. */
static const struct {
    const char *section;
    const Kind *kind;
    const char *text, *url;
} about[] = {
    {PORT_SECTION, &TEXT, "Build " INSPACE_COMMIT, ""},
    {PORT_SECTION, &HALF_TEXT, "By wootbeer", ""},
    {PORT_SECTION, &LINK, "github.com/wootbeer", "https://github.com/wootbeer"},
    {GAME_SECTION, &TEXT, "\xa9 1994-2000 Software Dynamics, inc. All rights reserved.", ""},
    {GAME_SECTION, &TEXT, "The game's files are not included; this port runs your own copy.", ""},
    {CREDITS, &TEXT, "SDL 3: zlib licence.", ""},
    {CREDITS, &TEXT, "FreeType 2.13.3: FreeType License. Portions of this software are copyright", ""},
    {CREDITS, &TEXT, "(C) 2024 The FreeType Project (www.freetype.org). All rights reserved.", ""},
    {CREDITS, &TEXT, "Liberation Fonts 2.1.5: SIL Open Font License 1.1.", ""},
    {CREDITS, &TEXT, "TinySoundFont 0.9 (MIT) and TinyMidiLoader 0.7 (zlib).", ""},
};

/* A dialog's rows and their values when it opened. */
typedef struct {
    Row rows[MAX_ROWS];
    int n;
    char was[MAX_ROWS][VALUE_LEN];
} Page;

static struct {
    Page pages[PAGES];
    Page *page;                 /* the open dialog's */
    int open;
    int leave;                  /* cheats chosen: back to the game */
} set;

static void build_keyboard(Page *p, int page)
{
    const KeyControl *k;
    Row *r;
    int i;

    (void)page;
    p->n = 0;
    for (i = 0; (k = input_control(i)) && p->n < MAX_ROWS; i++) {
        r = &p->rows[p->n++];
        SDL_snprintf(r->key, sizeof r->key, "Key%s", k->name);
        SDL_snprintf(r->label, sizeof r->label, "%s:", k->label);
        r->kind = &KEY;
        r->chooser = &KEYBOARD_KEYS;
        r->def = k->key;
        r->section = "Keyboard: the keys of the game's controls (in its main window, Alt not held)";
    }
}

/* A list with one choice has nothing to choose: not shown. */
static int offered(const Chooser *c)
{
    const char *value, *label;

    return !c || c->choice(c->which, 1, &value, &label);
}

static void build_options(Page *p, int page)
{
    Row *r;
    size_t i;

    p->n = 0;
    for (i = 0; i < SDL_arraysize(options); i++) {
        if (options[i].page != page || !offered(options[i].chooser))
            continue;
        r = &p->rows[p->n++];
        SDL_strlcpy(r->key, options[i].key, sizeof r->key);
        SDL_snprintf(r->label, sizeof r->label, "%s%s", options[i].label, options[i].restart ? " *" : "");
        r->kind = options[i].kind;
        r->chooser = options[i].chooser;
        r->def = options[i].def;
        r->section = options[i].section;
    }
}

/* The joystick's row (ispace_joy_automatic), then the buttons'. */
static void build_gamepad(Page *p, int page)
{
    static const Row joystick = {"PadAutoJoystick", "Joystick:", &CHOICE, &PAD_JOYSTICK, "1",
                                 "The 1994 joystick (Game Settings, Joystick..)"};
    const PadBinding *b;
    Row *r;
    int i;

    (void)page;
    p->rows[0] = joystick;
    p->n = 1;
    for (i = 0; (b = pad_binding(i)) && p->n < MAX_ROWS; i++) {
        r = &p->rows[p->n++];
        SDL_snprintf(r->key, sizeof r->key, "Pad%s", b->name);
        SDL_snprintf(r->label, sizeof r->label, "%s:", b->label);
        r->kind = &KEYS;
        r->chooser = &PAD_KEYS;
        r->def = b->keys;
        r->section = "Gamepad buttons send";
    }
}

static void build_cheats(Page *p, int page)
{
    const Cheat *c;
    Row *r;
    int i;

    (void)page;
    p->n = 0;
    for (i = 0; (c = cheat(i)) && p->n < MAX_ROWS; i++) {
        r = &p->rows[p->n++];
        r->key[0] = 0;
        SDL_strlcpy(r->label, c->label, sizeof r->label);
        r->kind = &TICK;
        r->chooser = NULL;
        r->def = "";
        r->section = c->section;
    }
}

static void build_about(Page *p, int page)
{
    Row *r;
    size_t i;

    (void)page;
    p->n = 0;
    for (i = 0; i < SDL_arraysize(about); i++) {
        r = &p->rows[p->n++];
        r->key[0] = 0;
        SDL_strlcpy(r->label, about[i].text, sizeof r->label);
        r->kind = about[i].kind;
        r->chooser = NULL;
        r->def = about[i].url;
        r->section = about[i].section;
    }
}

/* The item that is value (any case), added when it is not there. */
static int item_of(HWND c, const char *value)
{
    char item[VALUE_LEN];
    int i, n = (int)SendMessage(c, CB_GETCOUNT, 0, 0);

    for (i = 0; i < n; i++)
        if (SendMessage(c, CB_GETLBTEXT, (WPARAM)i, (LPARAM)item) >= 0 && !SDL_strcasecmp(item, value))
            return i;
    return (int)SendMessage(c, CB_ADDSTRING, 0, (LPARAM)value);
}

/* Keys: their names are the values. */
static int pad_choice(int which, int i, const char **value, const char **label)
{
    (void)which;
    if (i < 0 || i >= (int)SDL_arraysize(pad_keys))
        return 0;
    *value = *label = pad_keys[i];
    return 1;
}

static int keyboard_choice(int which, int i, const char **value, const char **label)
{
    (void)which;
    return (*value = *label = input_key_choice(i)) != NULL;
}

static void keys_show(const Row *row, HWND c, const char *value)
{
    const char *v, *label;
    int i;

    for (i = 0; row->chooser->choice(row->chooser->which, i, &v, &label); i++)
        SendMessage(c, CB_ADDSTRING, 0, (LPARAM)label);
    SendMessage(c, CB_SETCURSEL, (WPARAM)item_of(c, value), 0);
}

static void list_read(const Row *row, HWND c, char *out, int size)
{
    (void)row;
    char item[VALUE_LEN] = "";

    SendMessage(c, CB_GETLBTEXT, (WPARAM)SendMessage(c, CB_GETCURSEL, 0, 0), (LPARAM)item);
    SDL_strlcpy(out, item, (size_t)size);
}

/* The field holds the path; the list offers the game folder's .sf2 files. */
static void path_show(const Row *row, HWND c, const char *value)
{
    (void)row;
    char folder[1024], path[1200];
    char **found;
    size_t len;
    int i, n = 0;

    if (dos_to_host(GAME_DIR, folder, sizeof folder) && (len = SDL_strlen(folder)) > 0 &&
        (found = SDL_GlobDirectory(folder, "*.sf2", SDL_GLOB_CASEINSENSITIVE, &n))) {
        for (i = 0; i < n; i++) {
            SDL_snprintf(path, sizeof path, "%s%s%s", folder, SDL_strchr("/\\", folder[len - 1]) ? "" : "/",
                         found[i]);
            SendMessage(c, CB_ADDSTRING, 0, (LPARAM)path);
        }
        SDL_free(found);
    }
    SetWindowText(c, value);
}

static void text_read(const Row *row, HWND c, char *out, int size)
{
    (void)row;
    GetWindowText(c, out, (int16_t)SDL_min(size, 0x7fff));
}

/* DefendersFrom: empty is 1994's, a wave number from that wave on, Never
 * (or 0) none; the list offers waves 2 to LAST_WAVE. */
#define LAST_WAVE 20
#define FROM_WAVE "From wave "

static void waves_show(const Row *row, HWND c, const char *value)
{
    (void)row;
    char item[VALUE_LEN];
    char *end;
    long from = SDL_strtol(value, &end, 10);
    int wave;

    SendMessage(c, CB_ADDSTRING, 0, (LPARAM)"1994");
    for (wave = 2; wave <= LAST_WAVE; wave++) {
        SDL_snprintf(item, sizeof item, FROM_WAVE "%d", wave);
        SendMessage(c, CB_ADDSTRING, 0, (LPARAM)item);
    }
    SendMessage(c, CB_ADDSTRING, 0, (LPARAM)"Never");
    if (end == value)
        from = SDL_strcasecmp(value, "Never") ? 1 : 0;
    if (from < 1)
        SDL_strlcpy(item, "Never", sizeof item);
    else if (from == 1)
        SDL_strlcpy(item, "1994", sizeof item);
    else
        SDL_snprintf(item, sizeof item, FROM_WAVE "%ld", from);
    SendMessage(c, CB_SETCURSEL, (WPARAM)item_of(c, item), 0);
}

static void waves_read(const Row *row, HWND c, char *out, int size)
{
    (void)row;
    char item[VALUE_LEN];
    const char *value = "";

    list_read(row, c, item, sizeof item);
    if (!SDL_strncmp(item, FROM_WAVE, sizeof FROM_WAVE - 1))
        value = item + sizeof FROM_WAVE - 1;
    else if (!SDL_strcmp(item, "Never"))
        value = item;
    SDL_strlcpy(out, value, (size_t)size);
}

/* Fixed lists: INI value and label. */
static const char *const themes[][2] = {{"Modern", "Modern"}, {"Win31", "Windows 3.1"}, {"Game", "Game"}};
static const char *const interfaces[][2] = {{"Classic", "Classic (1994)"}, {"Modern", "Modern"}};
static const char *const pad_joystick[][2] = {{"1", "Automatic"}, {"0", "Manual (1994)"}};
static const char *const laps[][2] = {{"", "1994"}, {"5", "At most 5"}, {"1", "1"}};

static const struct {
    const char *const (*items)[2];
    int count;
} lists[] = {
    [LIST_THEMES] = {themes, (int)SDL_arraysize(themes)},
    [LIST_INTERFACES] = {interfaces, (int)SDL_arraysize(interfaces)},
    [LIST_PAD_JOYSTICK] = {pad_joystick, (int)SDL_arraysize(pad_joystick)},
    [LIST_LAPS] = {laps, (int)SDL_arraysize(laps)},
};

static int list_choice(int which, int i, const char **value, const char **label)
{
    if (i < 0 || i >= lists[which].count)
        return 0;
    *value = lists[which].items[i][0];
    *label = lists[which].items[i][1];
    return 1;
}

/* Screen: the display's own size and half of it (each pixel then 2 x 2 of
 * the display's), then sizes by shape. */
#define DISPLAY_SIZE "Display"
#define DISPLAY_HALF "DisplayHalf"
#define MIN_SCREEN_W 640
#define MIN_SCREEN_H 480
#define MAX_SCREEN 4096

static const struct {
    const char *value, *label;
    int divide;
} display_screens[] = {{DISPLAY_SIZE, "This display", 1}, {DISPLAY_HALF, "Half of it", 2}};

static const char *const screens[][2] = {
    {"640x480", "640x480 (1994)"},     {"800x600", "800x600 4:3"},        {"1024x768", "1024x768 4:3"},
    {"1280x960", "1280x960 4:3"},      {"960x600", "960x600 16:10"},      {"1280x800", "1280x800 16:10"},
    {"1920x1200", "1920x1200 16:10"},  {"854x480", "854x480 16:9"},       {"960x540", "960x540 16:9"},
    {"1024x576", "1024x576 16:9"},     {"1280x720", "1280x720 16:9"},     {"1600x900", "1600x900 16:9"},
    {"1920x1080", "1920x1080 16:9"},   {"2560x1440", "2560x1440 16:9"},   {"1280x540", "1280x540 21:9"},
    {"1720x720", "1720x720 21:9"},     {"2560x1080", "2560x1080 21:9"},   {"3440x1440", "3440x1440 21:9"},
    {"1920x540", "1920x540 32:9"},     {"2560x720", "2560x720 32:9"},     {"3840x1080", "3840x1080 32:9"},
};

/* The screen display_screens[i] is here; 0 when it is below 1994's. */
static int display_screen(size_t i, int *w, int *h)
{
    if (!video_display_size(w, h))
        return 0;
    *w /= display_screens[i].divide;
    *h /= display_screens[i].divide;
    return *w >= MIN_SCREEN_W && *h >= MIN_SCREEN_H;
}

static int screen_choice(int which, int i, const char **value, const char **label)
{
    static char text[SDL_arraysize(display_screens)][64];
    size_t d;
    int w, h;

    (void)which;
    if (i >= 0 && i < (int)SDL_arraysize(screens)) {
        *value = screens[i][0];
        *label = screens[i][1];
        return 1;
    }
    i -= (int)SDL_arraysize(screens);
    for (d = 0; d < SDL_arraysize(display_screens); d++)
        if (display_screen(d, &w, &h) && i-- == 0) {
            SDL_snprintf(text[d], sizeof text[d], "%s, %dx%d", display_screens[d].label, w, h);
            *value = display_screens[d].value;
            *label = text[d];
            return 1;
        }
    return 0;
}

/* Interface: Classic, the game's windows as 1994's; Modern, fixed panels. */
static void interface_set(int which, const char *value)
{
    (void)which;
    look_interface(!SDL_strcasecmp(value, "Modern"));
}

/* A list of the chooser's labels; a value not among them (set in the INI)
 * is added as it is, an empty one is the first. */
static void choice_show(const Row *row, HWND c, const char *value)
{
    const Chooser *ch = row->chooser;
    const char *v, *label, *pick = NULL;
    int i;

    for (i = 0; ch->choice(ch->which, i, &v, &label); i++) {
        SendMessage(c, CB_ADDSTRING, 0, (LPARAM)label);
        if ((!pick && !*value) || !SDL_strcasecmp(value, v))
            pick = label;
    }
    if (!pick)
        pick = value;
    SendMessage(c, CB_SETCURSEL, (WPARAM)item_of(c, pick), 0);
}

static void choice_read(const Row *row, HWND c, char *out, int size)
{
    const Chooser *ch = row->chooser;
    const char *v, *label;
    char item[VALUE_LEN];
    int i;

    list_read(row, c, item, sizeof item);
    SDL_strlcpy(out, item, (size_t)size);
    for (i = 0; ch->choice(ch->which, i, &v, &label); i++)
        if (!SDL_strcmp(item, label))
            SDL_strlcpy(out, v, (size_t)size);
}

/* The dialog template, written as Windows 3.1's DIALOG resources are. */
typedef struct {
    uint8_t b[8192];
    uint32_t n;
    int count;
} Tpl;

static void put_bytes(Tpl *t, const void *p, uint32_t len)
{
    if (t->n + len <= sizeof t->b) {
        SDL_memcpy(t->b + t->n, p, len);
        t->n += len;
    }
}

static void put_word(Tpl *t, unsigned v)
{
    uint8_t w[2] = {(uint8_t)v, (uint8_t)(v >> 8)};

    put_bytes(t, w, 2);
}

static void put_dword(Tpl *t, DWORD v)
{
    put_word(t, v & 0xffff);
    put_word(t, v >> 16);
}

static void put_string(Tpl *t, const char *s)
{
    put_bytes(t, s, (uint32_t)SDL_strlen(s) + 1);
}

static void put_control(Tpl *t, int x, int y, int w, int h, unsigned id, DWORD style, uint8_t cls,
                        const char *text)
{
    put_word(t, (unsigned)x);
    put_word(t, (unsigned)y);
    put_word(t, (unsigned)w);
    put_word(t, (unsigned)h);
    put_word(t, id);
    put_dword(t, style | WS_CHILD | WS_VISIBLE);
    put_bytes(t, &cls, 1);
    put_string(t, text);
    put_bytes(t, "", 1);        /* no creation data */
    t->count++;
}

static void put_row(Tpl *t, const Row *row, int id, int x, int y)
{
    int w = row->kind->columns * COLUMN_W + (row->kind->columns - 1) * MARGIN;
    int label_w = row->kind->label_w;

    if (label_w)
        put_control(t, x, y + 2, label_w - 3, FIELD_H - 2, NO_ID, SS_RIGHT, CLASS_STATIC, row->label);
    put_control(t, x + label_w, y, w - label_w, row->kind->height, (unsigned)id, row->kind->style, row->kind->cls,
                label_w ? "" : row->label);
}

/* Rows flow through COLUMNS columns, a row of more columns on a line of
 * its own; each section in a group box. */
static int put_rows(Tpl *t, const Page *p)
{
    int i = 0, y = MARGIN;

    while (i < p->n) {
        const char *section = p->rows[i].section;
        int top = y, col = 0;

        y += GROUP_TOP;
        for (; i < p->n && !SDL_strcmp(p->rows[i].section, section); i++) {
            int cols = p->rows[i].kind->columns;
            if (col + cols > COLUMNS) {
                col = 0;
                y += LINE_H;
            }
            put_row(t, &p->rows[i], FIRST_ID + i, 2 * MARGIN + col * (COLUMN_W + MARGIN), y);
            col += cols;
        }
        y += LINE_H + GROUP_BOTTOM;
        put_control(t, MARGIN, top, DIALOG_W - 2 * MARGIN, y - top, NO_ID, BS_GROUPBOX, CLASS_BUTTON, section);
        y += MARGIN / 2;
    }
    return y;
}

/* Each page: its title, its rows, a note under them, and the buttons
 * left of OK and Cancel (the first page's open the other pages; the
 * keyboard's and gamepad's put their rows back). */
typedef struct {
    int id;
    const char *label;
} Button;

static const struct {
    const char *title;
    void (*build)(Page *p, int page);
    Button buttons[6];
    const char *note;
} pages[PAGES] = {
    [PAGE_PORT] = {"Port Settings", build_options,
                   {{ID_DISPLAY, "Display..."}, {ID_SOUND, "Sound..."}, {ID_KEYBOARD, "Keyboard..."},
                    {ID_GAMEPAD, "Gamepad..."}, {ID_CHEATS, "Cheats..."}, {ID_ABOUT, "About..."}},
                   "In play: F11 these settings, F9 the game's own, F8 the border. Double click: Classic only."},
    [PAGE_DISPLAY] = {"Port Settings: Display", build_options, {{ID_DEFAULTS, "Defaults"}}, "* At the next start."},
    [PAGE_SOUND] = {"Port Settings: Sound", build_options, {{ID_DEFAULTS, "Defaults"}}, "* At the next start."},
    [PAGE_KEYBOARD] = {"Port Settings: Keyboard", build_keyboard, {{ID_DEFAULTS, "1994 keys"}}, NULL},
    [PAGE_GAMEPAD] = {"Port Settings: Gamepad", build_gamepad, {{ID_DEFAULTS, "Defaults"}}, NULL},
    [PAGE_CHEATS] = {"Port Settings: Cheats", build_cheats, {{0, NULL}},
                     "Done once you fly a wave. With the codes on, F3 to F9 and 1 to 9 are their keys."},
    [PAGE_ABOUT] = {"About the Port", build_about, {{0, NULL}}, NULL},
};

/* The buttons that open a page. */
static const struct {
    int id, page;
} opens[] = {{ID_DISPLAY, PAGE_DISPLAY}, {ID_SOUND, PAGE_SOUND}, {ID_KEYBOARD, PAGE_KEYBOARD},
             {ID_GAMEPAD, PAGE_GAMEPAD}, {ID_CHEATS, PAGE_CHEATS}, {ID_ABOUT, PAGE_ABOUT}};

/* The text's size for a dialog of h units: it grows with the screen, as
 * far as the dialog fits with its caption and frame. */
#define FACE "Arial"
#define MIN_POINTS 8
#define LINES_PER_POINT 48      /* of the screen: 10 points at 480 */
#define ROOM_W 12
#define ROOM_H 40

static int font_points(int h)
{
    int points = SDL_max(GetSystemMetrics(SM_CYSCREEN) / LINES_PER_POINT, MIN_POINTS);

    for (; points > MIN_POINTS; points--) {
        POINT size = dialog_size(FACE, points, DIALOG_W, h);
        if (size.x + ROOM_W <= GetSystemMetrics(SM_CXSCREEN) && size.y + ROOM_H <= GetSystemMetrics(SM_CYSCREEN))
            break;
    }
    return points;
}

static uint32_t make_template(Tpl *t, int page)
{
    static const DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_SETFONT | DS_PORTFONT;
    Tpl body = {{0}, 0, 0};
    const Page *p = &set.pages[page];
    int y = put_rows(&body, p), x = MARGIN;
    size_t i;

    if (pages[page].note) {
        put_control(&body, MARGIN, y, DIALOG_W - 2 * MARGIN, FIELD_H, NO_ID, 0, CLASS_STATIC, pages[page].note);
        y += FIELD_H;
    }
    for (i = 0; i < SDL_arraysize(pages[page].buttons) && pages[page].buttons[i].label; i++, x += BUTTON_W + MARGIN) {
        if (x + BUTTON_W > DIALOG_W - MARGIN) {
            x = MARGIN;
            y += BUTTON_H + MARGIN / 2;
        }
        put_control(&body, x, y, BUTTON_W, BUTTON_H, pages[page].buttons[i].id, WS_TABSTOP, CLASS_BUTTON,
                    pages[page].buttons[i].label);
    }
    if (x > DIALOG_W - 2 * MARGIN - 2 * BUTTON_W)
        y += BUTTON_H + MARGIN / 2;
    put_control(&body, DIALOG_W - MARGIN - 2 * BUTTON_W - 4, y, BUTTON_W, BUTTON_H, IDOK,
                BS_DEFPUSHBUTTON | WS_TABSTOP | WS_GROUP, CLASS_BUTTON, "OK");
    put_control(&body, DIALOG_W - MARGIN - BUTTON_W, y, BUTTON_W, BUTTON_H, IDCANCEL, WS_TABSTOP, CLASS_BUTTON,
                "Cancel");
    y += BUTTON_H + MARGIN;
    t->n = 0;
    put_dword(t, style);
    put_bytes(t, (uint8_t[]){(uint8_t)body.count}, 1);
    put_word(t, 0);
    put_word(t, 0);
    put_word(t, DIALOG_W);
    put_word(t, (unsigned)y);
    put_bytes(t, "", 1);        /* no menu */
    put_bytes(t, "", 1);        /* the dialog class */
    put_string(t, pages[page].title);
    put_word(t, (unsigned)font_points(y));
    put_string(t, FACE);
    put_bytes(t, body.b, body.n);
    return t->n;
}

static const char *ini_section(const char *key)
{
    return SDL_strcmp(key, BORDER_KEY) ? "Port" : GAME_INI;
}

static void setting(const char *key, const char *def, char *out, int size)
{
    GetPrivateProfileString(ini_section(key), key, "", out, (int16_t)size, INI);
    if (!*out)
        SDL_strlcpy(out, def, (size_t)size);
}

static void centre(HWND h)
{
    RECT r;

    GetWindowRect(h, &r);
    MoveWindow(h, (int16_t)((GetSystemMetrics(SM_CXSCREEN) - (r.right - r.left)) / 2),
               (int16_t)((GetSystemMetrics(SM_CYSCREEN) - (r.bottom - r.top)) / 2), (int16_t)(r.right - r.left),
               (int16_t)(r.bottom - r.top), 0);
}

static void init(HWND h, Page *p)
{
    int i;

    wnd_get(h)->inst = PORT_INSTANCE;
    for (i = 0; i < p->n; i++) {
        if (p->rows[i].kind == &TICK)
            CheckDlgButton(h, (int16_t)(FIRST_ID + i), (UINT)cheat_on(i));
        if (!p->rows[i].kind->show)
            continue;
        setting(p->rows[i].key, p->rows[i].def, p->was[i], VALUE_LEN);
        p->rows[i].kind->show(&p->rows[i], GetDlgItem(h, (int16_t)(FIRST_ID + i)), p->was[i]);
    }
    centre(h);
}

static void save(HWND h, const Page *p)
{
    char now[VALUE_LEN];
    int i;

    for (i = 0; i < p->n; i++) {
        if (!p->rows[i].kind->read)
            continue;
        p->rows[i].kind->read(&p->rows[i], GetDlgItem(h, (int16_t)(FIRST_ID + i)), now, sizeof now);
        if (SDL_strcmp(now, p->was[i]))
            WritePrivateProfileString(ini_section(p->rows[i].key), p->rows[i].key, now, INI);
    }
    pad_reload();
    input_reload();
    if (p != &set.pages[PAGE_PORT]) /* the first page's: when it has gone */
        settings_apply();
}

/* Every row back on its default (the keyboard's: 1994's keys). */
static void defaults(HWND h, const Page *p)
{
    int i;

    for (i = 0; i < p->n; i++) {
        HWND c = GetDlgItem(h, (int16_t)(FIRST_ID + i));
        SendMessage(c, CB_RESETCONTENT, 0, 0);
        p->rows[i].kind->show(&p->rows[i], c, p->rows[i].def);
    }
}

static void run_page(HWND owner, int page);

/* A row's link: its address in the browser. */
static void follow(const Page *p, WPARAM id)
{
    int i = (int)id - FIRST_ID;

    if (i >= 0 && i < p->n && p->rows[i].kind == &LINK && !SDL_OpenURL(p->rows[i].def))
        SDL_Log("settings: %s: %s", p->rows[i].def, SDL_GetError());
}

/* A key works one control: the control that had the key just chosen in
 * row n has none now. */
static void take_key(HWND h, const Page *p, int n)
{
    char key[VALUE_LEN], other[VALUE_LEN];
    int i;

    if (n < 0 || n >= p->n || p->rows[n].kind != &KEY)
        return;
    list_read(&p->rows[n], GetDlgItem(h, (int16_t)(FIRST_ID + n)), key, sizeof key);
    if (!SDL_strcasecmp(key, "None"))
        return;
    for (i = 0; i < p->n; i++) {
        HWND c = GetDlgItem(h, (int16_t)(FIRST_ID + i));

        list_read(&p->rows[i], c, other, sizeof other);
        if (i != n && !SDL_strcasecmp(key, other))
            SendMessage(c, CB_SETCURSEL, (WPARAM)item_of(c, "None"), 0);
    }
}

/* The Cheats page's OK: what is ticked, and back to the game. */
static void take_cheats(HWND h, const Page *p)
{
    uint8_t ticked[MAX_ROWS] = {0};
    int i;

    for (i = 0; i < p->n; i++)
        ticked[i] = IsDlgButtonChecked(h, (int16_t)(FIRST_ID + i)) != 0;
    set.leave = cheats_ask(ticked);
}

static BOOL settings_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    size_t i;

    switch (msg) {
    case WM_INITDIALOG:
        set.page = &set.pages[lp];
        init(h, set.page);
        return 1;
    case WM_COMMAND:
        if (wp == IDOK && set.page == &set.pages[PAGE_CHEATS])
            take_cheats(h, set.page);
        else if (wp == IDOK)
            save(h, set.page);
        if (wp == IDOK || wp == IDCANCEL)
            EndDialog(h, (int16_t)wp);
        for (i = 0; i < SDL_arraysize(opens); i++)
            if (wp == (WPARAM)opens[i].id)
                run_page(h, opens[i].page);
        if (set.leave && set.page == &set.pages[PAGE_PORT]) {
            set.leave = 0;
            save(h, set.page);
            EndDialog(h, IDOK);
            return 1;
        }
        if (HIWORD(lp) == CBN_SELCHANGE)
            take_key(h, set.page, (int)wp - FIRST_ID);
        follow(set.page, wp);
        if (wp == ID_DEFAULTS)
            defaults(h, set.page);
        return 1;
    }
    return 0;
}

/* A page's dialog, modal; the page before is the open one again after. */
static void run_page(HWND owner, int page)
{
    static Tpl t[PAGES];
    Page *before = set.page;

    pages[page].build(&set.pages[page], page);
    dialog_box_indirect(t[page].b, make_template(&t[page], page), owner, settings_proc, page);
    set.page = before;
}

/* The game's clock stands still meanwhile, and the key that closed the
 * dialog (Return, Escape) is not let go into the game. */
void settings_open(HWND owner)
{
    static const int closing_keys[] = {VK_RETURN, VK_ESCAPE};
    size_t i;

    if (set.open)
        return;
    set.open = 1;
    game_clock_hold(1);
    run_page(owner, PAGE_PORT);
    game_clock_hold(0);
    if (theme_load())
        look_theme_changed();
    settings_apply();
    for (i = 0; i < SDL_arraysize(closing_keys); i++)
        if (GetKeyState(closing_keys[i]) < 0)
            input_eat_key_up(closing_keys[i]);
    set.open = 0;
}

/* The options set at once by their modules (the display's). */
void settings_apply(void)
{
    char value[VALUE_LEN];
    size_t i;

    for (i = 0; i < SDL_arraysize(options); i++)
        if (options[i].chooser && options[i].chooser->apply) {
            setting(options[i].key, options[i].def, value, sizeof value);
            options[i].chooser->apply(options[i].chooser->which, value);
        }
}

/* A wide screen turns the game's own Game Border (INI Border, read at
 * start by 6:0b3e with the other display settings) off: the frame tiled
 * across a wide screen looks wrong.  Only once ([Port] BorderOffForWide):
 * turned on again, it stays on on every size.  Left
 * off, going back to 4:3 turns it on again. */
static void border_for_screen(int wide)
{
    static const char *const flag = "BorderOffForWide";
    int on = GetPrivateProfileInt(GAME_INI, BORDER_KEY, 1, INI) != 0;

    if (wide && on && !port_option(flag)) {
        WritePrivateProfileString(GAME_INI, BORDER_KEY, "0", INI);
        WritePrivateProfileString("Port", flag, "1", "INSPACE.INI");
    } else if (!wide && !on && port_option(flag)) {
        WritePrivateProfileString(GAME_INI, BORDER_KEY, "1", INI);
        WritePrivateProfileString("Port", flag, NULL, "INSPACE.INI");
    }
}

/* [Port] Screen=WxH, Display or DisplayHalf: the size of the Windows
 * screen the game lays itself out on (640x480, 1994's and the port's
 * tests' size, unless set).
 * At least 640x480, as the game's fixed pictures need. */
int settings_screen(void)
{
    char value[VALUE_LEN];
    int w = MIN_SCREEN_W, h = MIN_SCREEN_H, known = 1;
    size_t i;

    if (port_setting("Screen", value, sizeof value)) {
        known = SDL_sscanf(value, "%dx%d", &w, &h) == 2;
        for (i = 0; i < SDL_arraysize(display_screens); i++)
            if (!SDL_strcasecmp(value, display_screens[i].value))
                known = display_screen(i, &w, &h);
    }
    if (!known)
        w = MIN_SCREEN_W, h = MIN_SCREEN_H;
    w = SDL_clamp(w, MIN_SCREEN_W, MAX_SCREEN);
    h = SDL_clamp(h, MIN_SCREEN_H, MAX_SCREEN);
    border_for_screen(w * 3 > h * 4);
    return video_set_screen(w, h);
}

/* The windowed window's place and size: [Port] WindowPos=X,Y and
 * WindowSize=WxH, the size for the Screen in WindowScreen=WxH only. */
static void screen_name(char *out, size_t size)
{
    const Framebuffer *fb = video_framebuffer();

    SDL_snprintf(out, size, "%dx%d", fb->width, fb->height);
}

static int size_is_for_screen(void)
{
    char was[VALUE_LEN], is[VALUE_LEN];

    screen_name(is, sizeof is);
    return !port_setting("WindowScreen", was, sizeof was) || !SDL_strcasecmp(was, is);
}

static void fit_places(void)
{
    const Framebuffer *fb = video_framebuffer();
    int widths[SDL_arraysize(screens) + 1] = {0};
    size_t i;

    for (i = 0; i < SDL_arraysize(screens); i++)
        widths[i] = SDL_atoi(screens[i][0]);
    places_fit(fb->width, fb->height, widths);
}

void settings_start(void)
{
    VideoRect r = {VIDEO_NOWHERE, VIDEO_NOWHERE, 0, 0};
    char value[VALUE_LEN];

    if (port_setting("WindowPos", value, sizeof value) && SDL_sscanf(value, "%d,%d", &r.x, &r.y) != 2)
        r.x = r.y = VIDEO_NOWHERE;
    if (size_is_for_screen() && port_setting("WindowSize", value, sizeof value) && SDL_sscanf(value, "%dx%d", &r.w, &r.h) != 2)
        r.w = r.h = 0;
    settings_apply();
    fit_places();
    video_place_window(r);
}

void settings_exit(void)
{
    char value[VALUE_LEN];
    VideoRect r;

    if (!video_window_moved(&r))
        return;
    if (r.x != VIDEO_NOWHERE) {
        SDL_snprintf(value, sizeof value, "%d,%d", r.x, r.y);
        WritePrivateProfileString("Port", "WindowPos", value, INI);
    }
    SDL_snprintf(value, sizeof value, "%dx%d", r.w, r.h);
    WritePrivateProfileString("Port", "WindowSize", value, INI);
    screen_name(value, sizeof value);
    WritePrivateProfileString("Port", "WindowScreen", value, INI);
}

/* Alt+Enter. */
void settings_toggle_window(void)
{
    WritePrivateProfileString("Port", "Window", video_toggle_window(), INI);
}
