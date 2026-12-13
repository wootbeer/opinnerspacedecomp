# Things to test

Checks that need a person, real hardware or the original game. Items move to
"Done" once confirmed.

## Platforms and hardware
- [ ] Windows build: starts, plays a wave, saves and restores.
- [ ] Windows music: plays through the MIDI Mapper (midiOut).
- [ ] Linux music: plays with `[Port] SoundFont=` set to a .sf2 file.
- [ ] Real gamepad: steering feel with the automatic calibration (the
      stick's full travel; the stick-to-joystick scale is a guess) and
      after calibrating in the Joystick dialog, fire buttons, plugging in
      and out while playing.
- [ ] Automatic joystick: on a fresh INSPACE.INI, start with a pad: INI
      gets `JoyStick=1`, `JMinX=14`, `JRangeX=788` and the stick steers in
      the first wave; unticked in the Joystick dialog it stays off after a
      restart; Gamepad page "Pad as joystick: Manual (1994)" writes
      nothing; a pad plugged in mid-session steers after Game Settings.
- [ ] Gamepad button mapping: the defaults make sense in waves, menus and
      dialogs (table in README.md).
- [ ] Steam Deck: built-in controls work as a gamepad.

- [ ] Frame pacing: run with `--frame-stats` in a wave on Windows and the
      Deck. Expect frame time p50 29.00 ms (28.00 after about 45 s), p99
      within about 1 ms, and note the CPU %.
- [ ] High rates (Alt+ up to 104) on the Deck under gamescope: if
      `--frame-stats` shows the rate capped at the display refresh, the
      present is blocking.
- [ ] Windowed, maximised and fullscreen: no tearing; the window repaints
      after resizing or uncovering it while a dialog or pause is up.
- [ ] No audio gaps over long waves.

- [ ] First start with no INSPACE.INI on Windows and Linux: no "settings
      missing" box, and INSPACE.INI appears in the game folder (nothing in
      AppData or ~/.local/share). An INSPACE.INI from an earlier port run
      sits in the old settings folder; move it into the game folder to keep
      it.
- [ ] Difficulty: a fresh start uses the installer's Normal (Complex=2);
      an INI the game wrote itself has no Complex key and plays Gentle.

- [ ] Android, open: on the RP6 the game starts (disk files, CTL3D fixed)
      but the SDI logo animates over and over and the title never comes.
      Not reproduced on desktop with the same layout. Next step: build
      fa64c16's Share log (INSPACE.INI and frame stats) after 30 s of it.
- [ ] Android (debug APK built, never run): the launcher names the game
      folder; "Import game folder..." finds INSPACE.EXE in a picked folder
      (or up to three below) and copies it in with a progress bar, then
      Play is on (try an SD card or USB stick; on Android 11+ check that
      folder is reachable over USB/adb); "Import from a typed path..." on
      a TV or with the app's own folder. Taps land on the right buttons with black
      bars; Back acts as Esc in dialogs; music plays, loops, pauses in the
      background and resumes; fonts load; startup time; a gamepad.
- [ ] Android touch controls (stick and buttons drive a virtual gamepad;
      tested on Linux with `--pad "5:touch,..."` only): appear when a wave
      starts, go in Navigation, dialogs, Game Settings, help, the settings
      screen and between waves; the stick steers (joystick turned on at
      the first start: INI `JoyStick=1`), feel of the dead-zone ring;
      GUN, FIRE, WPN, BRAKE, TURBO, CLOAK, TARGET, AMBUL, PERSP, ESC do
      what they say; holding the stick and tapping a ship with another
      finger clicks it; a tap in a dialog is still a click; HIDE / SHOW
      and that it is kept after a restart; light vibration on presses.
      Devices: a 16:9 and a 20:9 phone (cutout or punch hole on either
      side, gesture navigation: a swipe from the left edge over the stick
      moves the stick, Back elsewhere), a small phone (no overlaps), a
      4:3 and a 16:10 tablet (sizes capped), left-handed from the
      launcher. Connect a Bluetooth or USB pad mid-wave: the controls go
      and the pad flies; disconnect: they come back. Android TV: none
      shown, a pad works as before. A Chromebook mouse is still the
      mouse over the controls' area.
- [ ] Android title (the "logo animates over and over" report: the title's
      attract cycle, title, logo, demo and back, runs until Escape): the
      ESC button (top corner) starts the game from the title and cancels
      dialogs; Back as a button and as an edge-swipe gesture (Android 10+,
      and 13+ with predictive back on in developer options) is Escape too.
      The game never starts over: rotate between the two landscapes,
      fold/unfold, change display size, plug a pad or keyboard in and out,
      split screen, go home and come back; PORT.LOG shows one start.
- [ ] Android full screen (the "window shrinks on a tap" report: two quick
      taps in the play area are the 1994 double click that switches the
      game's window out of full screen; now within the system's double-tap
      time instead of 500 ms): single taps, quick repeated taps on the
      title and in a wave, a deliberate double tap (switches as in 1994).
      The bars stay hidden after taps, after a dialog, after coming back
      from Home; an edge swipe shows them over the game for a moment
      without resizing it; a punch hole or notch on either side.
- [ ] Android icon: launcher (round, squircle, square masks), themed icons
      on Android 13+ (monochrome layer), Android 5-7.1 (PNG), share sheet
      and recents; legible at 48 dp.
- [ ] Android apps drive: the launcher lists "D: APPS"; New Game lists
      "D: APPS"; Navigation shows a folder per kind with apps (GAMES,
      SOCIAL, OTHER ...; ALL below Android 8) and the apps' names and
      launcher icons (adaptive icons with their shape, transparent
      corners); a wave on such a folder builds from the app icons. On
      Android 11+ the apps are there (not an empty drive). The first
      launch's wait on Play with many apps; later launches don't redo it
      until an app is installed, updated or removed (check files/Apps in
      Share log or with run-as).
- [ ] Android drives: "Add drive..." on a folder with old Windows
      programs, and on an SD card's root, then restart the app: the
      drives stay (E:, F: in order, Remove works). New Game lists
      "E: LABEL" with the folder's name; Navigation shows its folders
      and programs' icons and a wave on it builds from them; how long
      listing a big folder takes (each folder is read once a run); saving
      or copying onto such a drive fails without a crash; Share log
      shows the drives.

- [ ] Running from the master disks' files (INSPACE.EX_ ...): the port
      expands them on start; check every `_` file got its expanded twin and
      the game runs, on Android too (expansion only tested with files
      compressed here in the same format). If the disks also need files
      moved into folders (SOUNDS, SHIPS ...), tell me what goes where.

- [ ] Settings screen (Alt+P, or Back + Start on a pad): opens over the
      title, Navigation, a wave and Game Settings; the game pauses (race
      time doesn't jump); OK saves, Cancel doesn't. Mouse in the drop-down
      lists. Pick a SoundFont, restart, music plays.
- [ ] Pad: Back and Start now send their keys when released (so Back +
      Start can open the settings): does the slight delay feel all right?
      Note Start sends P, which is Perspective Shifting, not pause (the
      game has no pause key); pick another key for Start if you like.

- [ ] Defenders (Alt+P, Gameplay): default 1994 shows them from wave 3 on
      Normal; "Never" and "From wave N" stop them before N (from the next
      wave). Capturing an icon still gives you its defenders. Only checked
      by forcing values in a debugger, not in real play.

- [ ] Theme (Alt+P, Look: Modern or Windows 3.1; Modern by default):
      hover on buttons, the menu bar in windowed mode, the system menu box,
      game pictures on the cream background, focus shown only as a navy
      border or the selection colour. Do the colours suit?

- [ ] Display (Alt+P: Window, Scaling, Filter; Alt+Enter): fullscreen and
      Alt+Enter on Windows and the Deck; the window reopens where it was
      left; Scanlines/CRT strength on a real screen; the frame rate with
      Scanlines/CRT on a real GPU (only measured on a software renderer).
- [ ] Alt+Return now toggles fullscreen, so with Alt held the game's poll
      of a held Return (attractive-force weapons; Z does the same) doesn't see
      Return; Z still works.

- [ ] Small rocks flashing after a hit: solid glow, no longer a few
      scattered dots. Shrinking now merges the dropped pixels as 1994's
      StretchBlt did (the game asks for OR on these images).
- [ ] Shot rocks glow red/yellow/orange (dithered) with little black;
      other tints drawn with plain RGB brushes (green, cyan) now dither
      too. A screenshot from the original at 256 colours would let us match
      the dither exactly.

- [ ] Keyboard (Alt+P, Keyboard...): move a control (e.g. Shoot to F), it
      works on the new key and not the old; dialogs and menus keep their
      keys; hold a moved key while a dialog opens, then release; Ctrl/Shift;
      1994 keys resets.

- [ ] Smooth motion (Alt+P, experimental, off by default): in waves, ships
      and stars glide between steps. Check: does the ~28 ms lag (shots
      appear a step ahead of their ship) bother you; uneven spacing;
      crowded waves and explosions over ships (only a quiet opening was
      checked). Off in races and the Inner Demon.

- [ ] Sound (Alt+P): Mix channels 16/32 in a big fight (sounds overlap
      instead of being cut short; mix denser); Reverb Light/Medium (short
      room tail on effects, effects a little quieter, no crackle); Stereo
      On (shots, hits and explosions left or right of your ship lean to
      that side, gently, never only in one ear; your own ship's sounds
      and the dialogs' stay in the middle; with StereoSwap, the game's
      Swap left/right, the sides swap; no crackle when Stereo is turned on
      or off mid-fight).

- [ ] Bloom (Alt+P, needs Vulkan; from the next start): Light/Strong glow
      on bright pixels; check it runs on your GPU (the row is hidden where
      Vulkan isn't available), the cost, and that dialog text stays sharp
      enough. The Windows build now ships SDL 3.4's SDL3.dll. Dialogs,
      menus and the game's panels (Navigation, watches) never glow: their
      text and thin borders stay as with Bloom Off.

- [ ] Interface (Alt+P: Classic or Modern; Classic by default): in Modern
      the game's windows (watches, Icon Watch, Navigation, Online Help)
      are flat panels without system-menu boxes and can't be dragged;
      dialogs keep a title but don't move. Lost in Modern: the Icon Watch's
      "1/2x Scale" (INI VScale/SScale still work). Modern always fills
      the screen even with the game's own INI Full=0 (from the next
      start), Classic keeps 1994's windowed main window for Full=0.
      Classic stays the default (decided).

- [ ] Linux / Steam Deck package (innerspace-linux-*.tar.gz): runs on the
      Deck in Desktop and Game Mode (Add a Non-Steam Game), controls as a
      gamepad (choose a Gamepad layout in Steam if they act as a mouse),
      PipeWire sound, a .sf2 picked in Alt+P for music, Bloom on the Deck's
      Vulkan. Needs glibc 2.38 (current SteamOS); Wayland and gamescope
      untested.

## Saves
- [ ] A save made by the port loads in the original 1994 game (same layout,
      untested because the original can't run here).
- [ ] Your own 1994 saves, if you have any, load in the port.
- [ ] Saving from the menu between waves (never reached in a test run).
- [ ] `data/GAMES/LASTGAME.SAV` was written by an early port run in a wrong
      layout; delete or replace it.
- [ ] The game writes saves and race times into its data folder, as in 1994;
      play from a copy if the originals matter.

## Look
- [ ] White patch at the edge of the ship preview (earlier fix).
- [ ] Save Game: the stray caret (short white line) near the top left
      should be gone (an edit no longer inverts its caret once hidden);
      not reproduced headless. If it comes back, note theme, window mode
      and what was clicked or typed.
- [ ] Combo boxes, Theme=Win31: the Save Game field and its arrow button
      are separate boxes 1 pixel apart, the list drops under the field
      only; the button looks pressed while the mouse holds it, and a
      click in the field doesn't open the list. Typing with the list open
      moves its highlight to the first match; Escape closes it keeping
      the typed text, Return takes the highlighted name. Lists keep the
      height the game gives them even with few items. Compare with a
      real Windows 3.1 if you can (the list's width is a guess).
      Theme=Modern: field and button still one frame.
- [ ] Window titles and menus use the 16 px System font, slightly larger
      than before.
- [ ] Display Options reaches the right edge of the screen (placed from its
      template, believed to match 1994).
- [ ] Every wave now shows image 170 softened (Enhance=1, the default).
- [ ] Plus Pack text: the tab after "Death Heads" is blank space now (edit
      fields expand tabs every 8 average character widths).
- [ ] Letters may differ by a pixel from real Windows Arial.

## Behaviour
- [ ] Message boxes are now real Windows 3.1-style boxes (before, they were
      only logged and yes/no answered No). Check the shop, save and
      first-start notes and F12's Command Mode question.
- [ ] Ambulance Options and Ship Options: buying and selling work now (Add
      and Remove were always grey).
- [ ] After leaving a wave through the gate, the debriefing draws (it was a
      black screen).
- [ ] Windowed mode (`Full=0`): drag a window by its title bar (an outline
      follows, as in Win3.1); Alt+Space then M and the arrow keys; Minimize
      from the system menu and restore from the taskbar (the game pauses and
      resumes); minimise with the desktop's own title-bar button; Maximize
      then Restore.
- [ ] Resizing (Classic): on Navigation's border and corners the pointer
      becomes the sizing arrows (Windows and Linux desktops); a drag shows
      an outline that stops at 560x350, and on release the window takes
      the size with its buttons and lists laid out again and reopens at
      it. The system menu's Size with the arrow keys; Esc cancels. The
      watch sizes only in width, Icon Watch not at all; in Modern nothing
      sizes.
- [ ] Message box icons are the port's own drawings (Windows' own aren't
      in the game files): Win31 a red STOP sign and "?", "!", blue "i" in
      white discs; Modern flat ones. Do they look right?
- [ ] Put an ORDER.TXT in the data folder and press Order in the Plus Pack
      dialog: it should open in your text viewer (Linux and Windows).
- [ ] Waves look smoother. At 36 a wave starts at 34.5 fps and settles at
      35.7 after about 45 s; that is the 1994 game's own timing.
- [ ] Title logo, briefing, landing and the exit-question delay now draw as
      they happen instead of all at once afterwards.
- [ ] One wave ended without explanation in windowed mode (not reproduced
      in a 20,000-frame run). If it happens again, note what was clicked
      just before: a right-click opens the game's menu at the pointer, and
      the next left click can land on "Exit Game".
- [ ] Rocks shot apart: the three pieces should move normally (the mass-0
      pieces came from the record-size bug, now fixed; not re-observed).
- [ ] After pressing OK in Game Settings once (it writes `Quick=1`), ships
      and objects that appear mid-wave are drawn by the quick ship drawing;
      before, they were invisible. Check over a long wave.
- [ ] Cloak/shield (Caps Lock) shows the ship's cloak frames.
- [ ] New Ship Body dialog after the ambulance picks you up (never reached
      in a real test run).
- [ ] Help: the Help menu and Navigation's Help button open ENG_HELP.HLP
      in the port's viewer. F1 does nothing while the Navigation window is
      active: the game only checks its keyboard shortcuts when its main
      window is active (as in 1994, inferred). Small fonts readable?
      Clicking the game while help is open doesn't bring the game forward
      (Esc closes help).
- [ ] Game Settings / Display Options / Joystick Help open their topics in
      ENG_HELP.HLP (1994 looked under SOUNDS\ and showed "Cannot find the
      file"; `[Port] HelpMissing=1` brings that back).
- [ ] Room 105 shows the textured tower fronts and 2 px circuit lines;
      rooms 110 and 115 show the discs (pentagram platform, pedestal).
- [ ] Lines the game draws with wide pens elsewhere are now 2-3 px thick
      (they were all 1 px); check they look right.

## Decisions
- CTL3D: the 1994 game gave its dialogs Microsoft's 3D look when CTL3D.DLL
  was present; the port keeps the plain Windows 3.1 look (decided: no 3D
  look).
- Joystick: turned on and calibrated automatically when a modern pad is
  found (decided: yes; done, `[Port] PadAutoJoystick`).
- Linux / Steam Deck package: rebuilt at release (decided).
- [ ] Scope the ideas from smashport (per-user save folder, file check at
      setup, settings menu, remapping, display filters, replays).

## Names you might confirm
Left as addresses because the code alone doesn't prove them:
- DS:2f4c: 0x50-byte records, probably weapon definitions (names such as
  TARGETTING MISSILE, DEATH HEAD, FIRE DEMON; indexed by a ship's slots).
- DS:8f70: INI QuickIntro, but also set elsewhere.
- DS:90f8: set by the DEMO / PLAY command line.
- Ship (smarts) fields +052, +054/+056: probably the ship's current order
  and its object: the message code (3:06ec) says "I'm Coming To Help
  You!" for 1, "I'm Attacking %D" for 2 and 3, "I'm Going to Destroy %D"
  for 4, "I'm Defending %D" for 5, but the AI also sets 20-23 and 62.
  Watch what a teammate does after "Please Attack" / "Please Defend".
- Weapon definitions (DS:2f4c) +0c and +12: +0c 1 fires forward, 2
  drops behind the ship (mines?); +12 2 locks on the ship's target, 5
  homes on the nearest object. Fire each weapon and compare.
- DS:9e90 and DS:9e60 (race): the best lap and the race start / final
  time, as the race display prints them ("BEST LAP:", "RACE TIME:").
- Object field +48 (DS:1df8 records): the number of debris pieces an
  explosion makes (scaled by Detail); shots take it from their weapon.
- 3:0000: whether an object can be targeted (used when picking targets).

## Done
- Esc on the right-button menu in a wave no longer asks to leave the wave
  (the menu takes the key-up).
