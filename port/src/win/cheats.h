/* The game's secret codes, chosen on the port's settings screen. */
#ifndef CHEATS_H
#define CHEATS_H

typedef struct {
    const char *section, *label;
    int key;                /* the code's key (11:72e0), or VK_DELETE: the codes themselves */
    int stays;              /* on until turned off, the others done once */
} Cheat;

/* Cheat i, NULL past the last. */
const Cheat *cheat(int i);
/* Whether one that stays is on (or asked for). */
int cheat_on(int i);
/* Asks for what is ticked (one per cheat); 1 when that is anything new.
 * It is done as soon as the player flies a wave. */
int cheats_ask(const uint8_t *ticked);
/* Each time messages are read: sends the game the next key owed. */
void cheats_poll(void);

#endif
