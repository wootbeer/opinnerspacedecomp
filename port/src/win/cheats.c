/* The game's secret codes without a keyboard: the game gets the keys a
 * player would press in a wave, Delete for the codes themselves, so that
 * all they do is its own (11:6b64, handle_cheat_key). */
#include <SDL3/SDL_stdinc.h>

#include "cheats.h"
#include "user.h"
#include "platform/platform.h"
#include "game.h"

#define STAYS "On until turned off"
#define ONCE "Once"
#define WHO "Who turns up"
#define PLACES "Places and endings"
#define KEY_GAP 150             /* ms between two keys, for the game to take the first */
#define MAX_KEYS 60             /* given up after: the game does not take them */

enum { CODES, INVULNERABLE, WILDCARDS };

static const Cheat cheats[] = {
    [CODES] = {STAYS, "Secret codes (keys)", VK_DELETE, 1},
    [INVULNERABLE] = {STAYS, "Invulnerable", VK_F8, 1},
    [WILDCARDS] = {STAYS, "Wildcard for every ship", '7', 1},
    {ONCE, "Gun power-up", VK_F3, 0},
    {ONCE, "Thruster power-up", '9', 0},
    {ONCE, "Noble Weapons", VK_F7, 0},
    {ONCE, "Fuel", '6', 0},
    {ONCE, "One icon of credit", '8', 0},
    {ONCE, "No new defenders", VK_F9, 0},
    {WHO, "The Knight", '3', 0},
    {WHO, "The Pirate", '4', 0},
    {WHO, "The Enforcer", VK_F5, 0},
    {WHO, "The Enforcer arrests you", VK_F6, 0},
    {PLACES, "Race: win it", '1', 0},
    {PLACES, "Dodge City: leave", '2', 0},
    {PLACES, "Enter the black hole", VK_F4, 0},
    {PLACES, "Demon's Gate: the ending", '5', 0},
};

static struct {
    int active, sent;
    uint32_t next;              /* when the next key may go */
    uint8_t want[SDL_arraysize(cheats)];
} asked;

const Cheat *cheat(int i)
{
    return i >= 0 && i < (int)SDL_arraysize(cheats) ? &cheats[i] : NULL;
}

static int is_on(int i)
{
    switch (i) {
    case CODES: return g_951c != 0;
    case INVULNERABLE: return g_104c[0].a != 0;
    case WILDCARDS: return g_104c[0].b != 0;
    default: return 0;
    }
}

int cheat_on(int i)
{
    return asked.active ? cheats[i].stays && asked.want[i] : is_on(i);
}

int cheats_ask(const uint8_t *ticked)
{
    int i, news = 0, off = cheat_on(CODES) && !ticked[CODES], invulnerable = cheat_on(INVULNERABLE);

    for (i = 0; i < (int)SDL_arraysize(cheats); i++)
        news |= (ticked[i] != 0) != cheat_on(i);
    if (!news)
        return 0;
    for (i = 0; i < (int)SDL_arraysize(cheats); i++) {
        /* A once asked for before and not done yet still is. */
        asked.want[i] = ticked[i] || (asked.active && !cheats[i].stays && asked.want[i]);
        /* The codes turned off take it with them, as Delete does. */
        if (i == INVULNERABLE && off && invulnerable)
            asked.want[i] = 0;
        if (asked.want[i] && i != WILDCARDS)
            asked.want[CODES] = 1;
    }
    asked.active = 1;
    asked.sent = 0;
    return 1;
}

/* The game takes a key now: a wave, the player's ship there and steered
 * by the player, no key waiting. */
static int game_takes_keys(void)
{
    return game_state == 1 && flow_interactive && game_active && g_1212 && !g_968c && !g_8e62 && g_3b94 <= now_ms &&
           GetActiveWindow() == main_window && smarts[main_ship].f_084 <= now_ms &&
           !object_records[ship_type][main_ship].f_18;
}

/* The next cheat whose key is owed, or -1.  Keys work with the codes on
 * only; turning those off turns Invulnerable off (11:6b64). */
static int next_owed(void)
{
    int i, owed = -1;

    for (i = (int)SDL_arraysize(cheats) - 1; i > CODES; i--)
        if (cheats[i].stays ? asked.want[i] != is_on(i) : asked.want[i])
            owed = i;
    if (owed == INVULNERABLE && !asked.want[CODES] && g_951c)
        return CODES;
    if (owed >= 0)
        return g_951c ? owed : CODES;
    return asked.want[CODES] != is_on(CODES) ? CODES : -1;
}

void cheats_poll(void)
{
    uint32_t now;
    int i;

    if (!asked.active || !game_takes_keys())
        return;
    now = platform_time_ms();
    if ((int32_t)(now - asked.next) < 0)
        return;
    i = next_owed();
    if (i < 0 || asked.sent++ >= MAX_KEYS) {
        asked.active = 0;
        return;
    }
    asked.next = now + KEY_GAP;
    if (!cheats[i].stays)
        asked.want[i] = 0;
    PostMessage(main_window, i == CODES ? WM_KEYDOWN : WM_KEYUP, (WPARAM)cheats[i].key, 1);
}
