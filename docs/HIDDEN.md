# Hidden features and leftovers

What the decompiled game (Operation: Inner Space Plus Edition v1.29.08)
has that its menus don't show. Found by reading the code; addresses are
segment:offset in INSPACE.EXE, names those of `port/src/game`. "Read only"
means nobody has tried it in the running game yet.

## Secret codes

SDi published these on its website for registered copies. In a wave,
**Delete** turns them on (a sound; the score turns white) and off again
(`fn_11_6b64`, 11:6b64). An unregistered copy ignores Delete; the port
counts as registered. Then (`handle_cheat_key`, 11:72e0):

| Key | What it does |
|---|---|
| F3 | Gun power-up |
| F4 | Enter the black hole |
| F5 | Brings the Enforcer (only with fewer than 9 ships in the wave) |
| F6 | The Enforcer arrests you |
| F7 | Noble Weapons (the code gives three weapons) |
| F8 | Invulnerable, on and off; the score's colour changes |
| F9 | No new defenders |
| 1 | Win the race (races only) |
| 2 | Leave Dodge City (there only) |
| 3 | Brings the Knight (fewer than 9 ships) |
| 4 | Brings the Pirate (fewer than 9 ships) |
| 5 | Jump to the ending (Demon's Gate only) |
| 6 | Fuel (+250, up to the ship's tank) |
| 7 | Wildcard for every ship, on and off; ships get it as they are set up |
| 8 | One icon of credit |
| 9 | Thruster power-up |

Turning the codes off also ends Invulnerable, not the wildcards. A new or
restored game starts with all of them off.

In the port they are also on **Port Settings, Cheats...** (F11; SET on
Android's touch controls). While the codes are on, F8 and F9 are the
codes' keys, not the port's border and Game Settings keys.

## Start-up modes (read only)

One word after the program's name, upper or lower case
(`check_command_line`, 6:1c0c):

- `DEMO`: the game plays itself. A key pressed once it has run a few
  seconds ends the program. INSPACE.INI `[Inner Space] DemoType` picks
  the kind (15:5962):
  520 a saved game's ship and a directory, 521 a race, 522 a duel in
  Dodge City, 523 has no case of its own; 519, the default, picks one of
  the four at random. `DRacers` sets the race's opponents, `DuelDiff` the
  duel's difficulty.
- `PLAY`: starts like the demo but with the whole intro, and a key there
  makes it a normal game (11:7902).

## Developer leftovers

- **Debug trace:** INSPACE.INI `[Inner Space] Aux=1` makes `debug_print`
  (13:4eca) send text to the Windows debugger. Most of it follows one
  number, "iMainSmart" (the player's ship), from message to message, as if
  someone was hunting a bug that changed it. The port prints it to the
  terminal when the environment variable `INSPACE_DEBUG` is also set.
- **`Accept=42`:** in one kind of trial copy (the 35-day one), Escape in
  the intro shows "Important Information" unless INSPACE.INI says
  `Accept=42`. The port is never in that state.
- **Emptied trace:** `fn_13_2da4` (13:2da4) is still called but does
  nothing; it looks like a trace whose body was compiled out.

## Easy to miss

- **Special times of day** (in the help file): for half an hour from
  Breakfast (8:00), Coffee (10:00), Lunch (12:00) and Tea (15:30) the fuel
  tanks become coffee, tea, french fries and so on, and some of them break
  differently. INSPACE.INI `Breakfast`, `Coffee`, `Lunch`, `Tea` set the
  times as hhmm (`check_meal_time`, 10:9672).
- **Ctrl+Alt+X** in a wave blows up your own ship (11:6b64).

## Never used

- **Demo Options:** ISPACE.DLL has a dialog (template 432, 10:3346) that
  the game never opens; likewise the DLL's dialog mode 9 (10:5b24).
  Perhaps for the screen saver or the Ship Factory, neither part of this
  project.
- Functions in INSPACE.EXE that nothing calls:

| Function | What it seems to be |
|---|---|
| `fn_15_7ba6` (15:7ba6) | a short fireworks show: three rockets, then wait |
| `fn_12_2b20` (12:2b20) | an object breaking up into pieces |
| `fn_12_0a26` (12:0a26) | another explosion, for one of the wave's pickups |
| `fn_12_6cf6` (12:6cf6) | stops every object that has a certain flag |
| `fn_03_1b8a` (3:1b8a) | picks whom a ship's order is about and says so |
| `fn_11_3aca` (11:3aca) | draws a line of the race track on the radar |
| `fn_10_6c96` (10:6c96) | shows one of the DLL's pictures |
| `fn_10_1f30` (10:1f30) | swaps two stored pictures |
| `fn_09_961a` (9:961a) | adds a text to the ambulance's line |
| `fn_06_1a68` (6:1a68) | tests whether an amount of memory is free |
| `fn_06_10aa` (6:10aa) | a number as digits |
| `fn_08_4dde` (8:4dde) | swaps two bytes |

The list comes from a search for names used only once, so a function
reached in some other way (a table of addresses) would be listed wrongly.

## Not found

No level editor, hidden levels or secret developer menu turned up.
