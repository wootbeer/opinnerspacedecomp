# Native port

Playable, native version of Operation: Inner Space, built from the decomp in
`../src/inspace` (which stays the byte-exact archival source and is not
changed for the port).

Goals: the same gameplay as the original; native code (no emulator, no
general Windows layer); Windows first, Android later; plain C that a person
can work on.

## Layout

- `src/main.c` – entry point and main loop.
- `src/video.c` – 256-colour framebuffer shown through SDL3; frames can be
  saved (`--dump`) to compare with the original.
- `src/platform/` – everything machine-specific the game needs (time, date,
  folders and files to explore, data location, sound output, MIDI music,
  game controllers): `platform_sdl.c` on SDL3 for every platform,
  `platform_pad.c` (gamepads and joysticks, SDL3), and the music backends
  behind `platform_music.c` (`music_tsf.c` on a SoundFont, `music_win.c`
  on Windows' MIDI output, `music_android.c` on Android's MediaPlayer).
  Game code never calls the OS directly.
- `android/` – the Android app (Gradle project; see "Android").
- `res/` – the Windows program's icon.

- `src/game/` – the game logic, generated from the decomp (see
  `NOTES-port.md`).
- `src/win/` – native versions of the Windows calls the game makes, one
  module per area, each doing only what this game needs; status in
  `RUNTIME.md`.
- `third_party/` – code and data from elsewhere, each with its licence:
  - `freetype/` (FreeType 2.13.3, FreeType License `FTL.TXT`, with credit:
    "Portions of this software are copyright (C) 2024 The FreeType
    Project (www.freetype.org). All rights reserved."; source and the
    port's changes in `PROVENANCE`): the TrueType driver with its bytecode
    interpreter, sfnt and the monochrome rasteriser, about 3.4 MB of
    source, built as a static library with its own `ftmodule.h` and
    `ftoption.h` (`third_party/freetype/CMakeLists.txt`).
  - `liberation/` (Liberation Fonts 2.1.5, SIL Open Font License 1.1,
    `LICENSE`): Sans Regular, Bold, Bold Italic and Serif Italic. The game
    asks for Windows' Arial and Times New Roman; Liberation Sans and Serif
    have the same metrics.
  - `tsf/` (TinySoundFont v0.9 `tsf.h`, MIT, and TinyMidiLoader v0.7
    `tml.h`, zlib; licences in `LICENSE` and at the top of each header;
    github.com/schellingb/TinySoundFont at commit a3621a1, 2026-11-17):
    the MIDI music on a SoundFont (`[Port] SoundFont=`).

## Fonts

The game draws all its text with TrueType fonts made by `CreateFont` at
many heights and widths. `src/win/text.c` maps Arial (and any other face)
to Liberation Sans and Times New Roman to Liberation Serif, picks bold for
weights above 550, and rasterises each size on first use with FreeType,
hinted by the fonts' own TrueType instructions, one bit per pixel as
Windows 3.1 drew it. The build copies the font files to `fonts/` next
to the executable, where the game loads them at start (a missing style
falls back to the family's regular one). Windows 3.1's bitmap faces that
the dialogs and captions name (Helv / MS Sans Serif, System) are drawn
from Liberation Sans too, with those fonts' VGA metrics (NOTES-port.md
"Text").

## Building

Needs CMake and SDL3 (FreeType is vendored and built with the game):
SDL 3.4 (built and tested with 3.4.20, libsdl.org release tarball) for
the GPU effects ("Effects"), which also need glslc (Shaderc; Debian and
Ubuntu package `glslc`) to compile the shaders at build time; with SDL
3.2 or without glslc the port builds without them (`-- GPU effects:` in
CMake's output says which). Windows builds take the same SPIR-V shaders
(Vulkan only, no Direct3D 12 shaders).

    cmake -S port -B build -DCMAKE_PREFIX_PATH=<SDL3 install>
    cmake --build build

The program is `innerspace` (`innerspace.exe`), so it can sit in the
game's folder next to the game's own INSPACE.EXE. On Windows it
carries an icon (`res/innerspace.ico`, the Android app's original art,
written by `tools/android_icon.py`).

Run headless (tests): `SDL_VIDEO_DRIVER=offscreen build/innerspace --frames 3 --dump out.ppm`.

Command line:

- `--frames N`: run N frames, then exit. These frames are the test
  clock of `--frames`, `--keys`, `--mouse`, `--pad` and `--shots`, about
  60 a second of real time while the game polls for messages; they are
  not the game's frames.
- `--dump FILE`: save the last frame as a PPM picture.
- `--keys "FRAME:KEY,..."`: press KEY at frame FRAME and release it two
  frames later. KEY is an SDL key name (`Escape`, `Return`, `Down`, `F4`,
  `X`, ...), modifiers before it with `+` (`Alt+X`, `Shift+Tab`). Example:
  `--frames 1700 --keys "1600:Escape" --dump out.ppm` shows the Restore
  Game dialog. `FRAME:KEY/HOLD` holds the key HOLD frames
  (`4100:Up/200` thrusts for about three seconds). Frames follow real
  time, so the frame a screen appears at varies a little between runs.
- `--shots N` (with `--dump FILE`): also save every Nth frame as
  `FILE-NNNNN.ppm`.
- `--frame-stats`: every 5 seconds, a log line on the pictures the game
  finished and showed: frames a second, the time between them (median,
  95th and 99th percentile, longest), the processor time used and the
  average time one picture takes to show (converted, scaled, filtered and
  presented), e.g. `frame-stats: 34.5 fps over 5.0 s (173 frames, 173
  shown), frame time p50 29.00 p95 29.70 p99 29.95 max 30.02 ms, cpu 7%,
  present 0.90 ms`. "shown" is less than "frames" when the game draws
  faster than the display refreshes.
- `--present-dump FILE.bmp`: save the window's last picture as shown
  (scaled and filtered, at the window's size), for checking the display
  settings ("Display"); `--dump` stays the framebuffer (640x480, or `[Port] Screen`).
- `--present-frames FRAME:DIR`: from frame FRAME on, save every picture
  presented as `DIR/NNNNN-tween.ppm` (between the game's steps, smooth
  motion) or `NNNNN-shown.ppm`, and the framebuffer as `NNNNN-step.ppm`
  when a new one is first shown; for checking `Interpolate`.
- `--audio-dump FILE.wav`: also write everything played (the sound
  device's mix of effects and SoundFont music, 16-bit, at the device's
  rate) to FILE.wav. Without a sound device run with
  `SDL_AUDIO_DRIVER=dummy`, which plays in real time into nothing.
- `--mouse "FRAME:X,Y[,ACTION];..."`: move the mouse to framebuffer point
  (X, Y) at frame FRAME, then ACTION: `move` (the default), `down`, `up`,
  `click` (down, up two frames later), `dclick` (a double click's second
  press, then up), `rdown`, `rup`, `rclick`. Example:
  `--mouse "4000:300,200,rclick;4100:320,255,click"` opens the game's
  right-button menu in a wave and chooses Exit Game.
- `--pad "FRAME:WHAT[/HOLD],..."`: a virtual game controller (SDL's
  virtual joystick). WHAT is `attach` (a gamepad), `attachraw` (a
  joystick SDL has no gamepad mapping for), `detach`, a button held HOLD
  frames (2 by default: `A`, `B`, `X`, `Y`, `Back`, `Start`, `LeftStick`,
  `RightStick`, `LeftShoulder`, `RightShoulder`, `Up`, `Down`, `Left`,
  `Right`, `LeftTrigger`, `RightTrigger`), or `LX=V` / `LY=V`, the left
  stick (-32768 to 32767; with `/HOLD` back to the middle after HOLD
  frames). Example: `--pad "10:attach,1600:B,3600:LX=32767/100"`.
  `touch` attaches the touch controls' gamepad ("Android", Playing)
  instead; the buttons and stick after it drive that one, as the
  on-screen controls do.
- `--keys`, `--mouse` and `--pad` take `@FILE` for their list read from
  FILE (any length; line breaks separate items as well), and each may be
  given more than once (the lists add up).

Game data (INSPACE.EXE and the other original files) is read from the
folder in `INSPACE_DATA`, else the first of these that holds INSPACE.EXE
(or the disks' INSPACE.EX_): `data/` in the working folder, `data/` next
to the program, the program's own folder (Android: see "Android"); it is not part of the repository. The game
sees it as `C:\SPACE\`; `C:\WINDOWS\` (INSPACE.INI, WIN.INI) is the
same folder, so the port writes nothing to the user's settings folders
(AppData, ~/.local/share). The rest of the game's drives are the
user's folders: see "Drives and file names".

Windows: `cmake -S port -B build-win -DCMAKE_TOOLCHAIN_FILE=<mingw.cmake>
-DCMAKE_PREFIX_PATH=<SDL3 Windows install>`.

The build puts next to the program `fonts/` (with the fonts' `LICENSE`)
and `licenses/`: FreeType-FTL.TXT, Liberation-OFL.txt,
TinySoundFont-LICENSE.txt and SDL3-LICENSE.txt (from the SDL3 install's
`share/licenses/SDL3/`; CMake says so when it is not there). A package,
Windows or Linux, carries both folders.

## Linux and Steam Deck

Experimental. The Linux x86_64 package (`innerspace-linux-<commit>.tar.gz`)
holds `innerspace`, `libSDL3.so.0`, `fonts/`, the licences and
READ-ME-FIRST.txt. On Linux the program looks for `libSDL3.so.0` in its
own folder first (RUNPATH `$ORIGIN`, CMakeLists.txt), then the system's,
so no launcher script is needed.

Building it (Ubuntu 24.04 here, which makes it need glibc 2.38, as SDL
built there does: current SteamOS and distributions from late 2023 on;
older SteamOS 3 releases may lack it):

- SDL 3.4 with the Deck's backends: the SDL configure finds them from the
  dev packages (Debian/Ubuntu: `libwayland-dev libxkbcommon-dev
  libdecor-0-dev libx11-dev libxext-dev libxrandr-dev libxcursor-dev
  libxi-dev libxss-dev libxtst-dev libpipewire-0.3-dev libpulse-dev
  libasound2-dev libudev-dev libusb-1.0-0-dev libdbus-1-dev
  libvulkan-dev libegl-dev libgles-dev libdrm-dev libgbm-dev`); all are
  loaded at run time, so a missing one only turns its backend off. Check
  CMake's summary for Wayland, X11, PipeWire, PulseAudio, ALSA, Vulkan,
  HIDAPI and libudev.
- `cmake -S port -B build -DCMAKE_BUILD_TYPE=Release
  -DCMAKE_PREFIX_PATH=<SDL3 install>`, `cmake --build build`.
- Package: `innerspace`, `fonts/` and `licenses/` (all from `build/`), the SDL
  install's `lib/libSDL3.so.0.*` renamed `libSDL3.so.0`, `strip
  --strip-unneeded` on both.
- `objdump -T innerspace libSDL3.so.0 | grep -o 'GLIBC_[0-9.]*' | sort -uV
  | tail -1` is the oldest glibc it runs on.

On the Steam Deck: copy the files into the game folder in Desktop Mode,
add `innerspace` to Steam (Games, Add a Non-Steam Game), and start it from
Game Mode. Steam Input gives the game the Deck's controls as a gamepad
("Gamepad"); Back + Start (View + Menu) opens the settings screen. Music
needs a SoundFont: put a .sf2 in the game folder and pick it there. Bloom
needs Vulkan (the Deck has it). Under gamescope, if the picture
misbehaves, the launch option `SDL_VIDEO_DRIVER=x11 %command%` makes SDL
use XWayland. Only tested headless and under Xvfb (X11, Mesa lavapipe
Vulkan); Wayland, gamescope and the Deck itself are untested.

## Android

`android/` is a Gradle project (SDL3's android-project layout): the app
`org.inspace.port`, labelled "Operation: Inner Space", for arm64-v8a,
armeabi-v7a (32-bit phones, TV boxes) and x86_64 (emulators), Android 5.0
(API 21, SDL 3.4's minimum) and later. `GameActivity` is
SDL's `SDLActivity` loading `libinspace.so`, which `CMakeLists.txt`
builds as a shared library with SDL3 from its source; SDL's Java
classes come from that source tree too. No game files are in the APK,
only the fonts (as assets, `fonts/`).

Needs JDK 17 or later, Gradle 8.9 or later, the Android SDK (platform 35,
build-tools 35), NDK 28.2.13676358, the SDK's CMake 3.31.6 and an SDL 3.4
source tree (the release source, e.g. SDL3-3.4.20). The SDK from Google's
command-line tools (unpacked as `<SDK>/cmdline-tools/latest`):

    sdkmanager --sdk_root=<SDK> "platforms;android-35" "build-tools;35.0.0" \
        "ndk;28.2.13676358" "cmake;3.31.6"
    cd port/android
    ANDROID_HOME=<SDK> gradle -Pinspace.sdl3=<SDL3 source> assembleDebug

The APK is `app/build/outputs/apk/debug/app-debug.apk`
(`adb install` it). `inspace.sdl3` can also be set in
`android/gradle.properties` or `~/.gradle/gradle.properties`. The app's icon
is original art, written by `tools/android_icon.py`.

**Game files.** As on the desktop everything (the original files,
INSPACE.INI, saved games) is in one folder, the app's own folder on the
shared storage: `Android/data/org.inspace.port/files/` (full path
normally `/storage/emulated/0/Android/data/org.inspace.port/files/`).
It is the game's `C:\SPACE\` and `C:\WINDOWS\`, and drive C:. The app
opens on its launcher (`SetupActivity`): Play once the files are there,
the drives, Share log. **Import game folder** copies your copy in: pick a
folder with the system's folder picker (an SD card or USB stick too);
the app finds the folder holding INSPACE.EXE (or the master disks'
INSPACE.EX_) in it or up to three folders down and copies it, with its
subfolders, showing its progress (files already there with the same size
are kept). Devices without a folder picker (Android TV) get **Import from
a typed path** instead, which also works anywhere: the path must be one
the app may read (its own folder; others on Android 10 and before with
the storage permission it asks for). Or copy the files yourself:

    adb push <your game folder>/. /sdcard/Android/data/org.inspace.port/files/

(a computer over USB sees the same folder; Android 11 and later file
managers on the phone may not be allowed into Android/data). A game
folder pushed one level too deep is moved up on the next start. The
folder goes when the app is uninstalled, saved games with it.

**Drives.** The game builds its Navigation map and its waves from the
folders and programs of a drive ("Drives and file names"). On Android
C: is the game folder and D: (`APPS`) the device's apps; **Add drive**
on the launcher makes any folder picked with the folder picker drive E:,
the next F: and so on, in the order added (Remove takes one off, and the
ones after it move up a letter). A whole SD card or USB stick works: pick its root. The game
reads such a folder where it is, through the Storage Access Framework
(the permission the picker gives, kept across restarts; no access to all
files), and cannot change it: writing there fails as on a read-only
disk. The New Game dialog lists it by the folder's name as its volume
label (`E: SANDISK SD`, upper case, 11 characters). **Add drive by typed
path** adds a folder the app may read directly. The list is in the
app's preferences; the game gets it in `INSPACE_DRIVES` (one
`folder<TAB>label` per line; `src/platform/hostfs.c`, which on the
desktop adds these drives too). Folder listings are read once a run
(the picker's provider answers slowly): files added to a drive while the
game runs show after a restart.

**The apps drive.** Phones have no Windows programs, so D: holds the
launchable apps instead: a folder per kind (`GAMES`, `AUDIO`, `VIDEO`,
`IMAGES`, `SOCIAL`, `NEWS`, `MAPS`, `OFFICE`, `ACCESS`, `OTHER` for the
uncategorised; Android 8 and later, from the app's category; before, all
in `ALL`), only those with apps, and in each one program per app,
`NAME.EXE` from its label (8 letters and digits; `NAME~2` for a second
of the same name). Each is an icon file of the app's launcher icon
(32x32, 32 bits with alpha; adaptive icons with the device's shape),
which ExtractIcon reads as Windows 3.1 read `.ICO` files, so the game
captures app icons by its own rules. `AppsDrive.java` makes the drive in
the app's private files folder (`files/Apps`) in the background when the
launcher opens, again only when an app was installed, updated or
removed or the language changed (Play waits for it). The manifest's
`<queries>` for launcher activities lets it see the apps on Android 11
and later (no QUERY_ALL_PACKAGES).

Long-press the app icon (or use the launcher's button) for **Share
log**: it sends the device details, the game folder's file list,
PORT.LOG, the drives and the app's recent system log (native crashes
included) through Android's share sheet.

**Playing.** Full screen in landscape, the 640x480 picture scaled to fit
with black bars (scaling and filter as in "Display"); the screen stays on.
The status and navigation bars stay hidden (a swipe from the edge shows
them for a moment, over the game, which never changes size;
`Immersive.java`), and the picture's bars reach into a display cutout. A
touch is the mouse (a tap is a left click where it lands; two taps
within the system's double-tap time are a double click). The game
always fills the screen: INSPACE.INI's Full is taken as 1, and the double
click in the play area that switched 1994's window between full screen
and a window does nothing. Back (button or gesture) is Escape. Game controllers work as on
the desktop ("Gamepad"). Music plays on Android's own MIDI synthesizer
(MediaPlayer; `src/platform/music_android.c`), or on a SoundFont named by
`[Port] SoundFont=` (a path on the device, e.g. a .sf2 in the game
folder); it pauses while the app is in the background.

**Touch controls.** On a device with a touchscreen, a stick and buttons
show over the game while you fly a wave (the game's window active: no
dialog, help or settings over it), unless another controller is in
use; at other times only SET (Port Settings) and ESC, top corner (the title's "ESC to play",
dialogs), which is the Escape key itself and so works whatever
controller is in use. They are a gamepad: SDL's virtual gamepad "Touch controls"
(`src/platform/platform_pad.c`, attached when `INSPACE_TOUCH` is set),
which `TouchControls.java` drives, so
everything in "Gamepad" holds for it, `[Port] Pad...=` included. The
stick is the left stick, the 1994 joystick (on and calibrated
automatically at the first start; if it was turned off in Game
Settings, Joystick.., the stick does nothing). Where the thumb lands is
its middle; the faint inner ring is the game's dead zone. The buttons
are pad buttons, labelled with their default keys in a wave (with
"4 Buttons" ticked, X and Y are the joystick's buttons 3 and 4):

| Button | Pad | In a wave |
|---|---|---|
| GUN | X | fire gun |
| FIRE | left stick button | fire weapon |
| WPN › | Y | change weapon |
| BRAKE | d-pad down | brake |
| TURBO | left trigger | turbo thrust |
| CLOAK | right trigger | cloak or shield |
| TARGET | right shoulder | new ship target |
| AMBUL | left shoulder | call the ambulance |
| PERSP | Start | Perspective Shifting |
| ESC | Back | Escape (also outside waves) |
| SET | (F11) | Port Settings (also outside waves) |

HIDE (top, stick side) hides all but itself (SHOW brings them back; kept
across runs). Touches that land on no control are the mouse, also while
a finger is on the stick. Sizes follow the screen's height (22 to 40 dp
a unit), inside the display cutout; on Android 10 and later edge swipes
over the stick don't go Back. The launcher's **Touch controls:
right-handed / left-handed** puts the stick on the right. A light
vibration on each button press (the system's touch feedback setting).
No touchscreen (Android TV): no touch controls and no virtual gamepad.

## Settings

The game can be run straight from its master disks' files, without the
1994 installer. On every start the port does the installer's work:
- Files ending in `_` (the disks' `INSPACE.EX_`) are copied next to
  themselves under their full names (`INSPACE.EXE`), as the installer's
  LZCopy did for files that aren't compressed. The `_` files are kept,
  and a file already there is left alone.
- With no SOUNDS folder (the disks' flat layout), the folders of an
  installed copy are made (SOUNDS, SHIPS, GAMES, RETIRED) and the music,
  `*_FX.DLL` sounds and ship files copied into them.

What it did is in the log (PORT.LOG in the game folder on Android).

The port's game logic is that of Operation: Inner Space Plus Edition
v1.29.08 (Aug 9 2000), and it reads INSPACE.EXE's, ISPACE.DLL's and
ENG_LANG.DLL's data at that version's places. At start it checks those
three files' size and fingerprint (leaving out the name and key the
installer writes into INSPACE.EXE, so personalised copies and the disks'
own file match); if one differs, a box names it and
offers Play anyway (remembered for those files: `[Port] AcceptedFiles=`)
or Quit, and the log has the same lines to report.

On the first start, with no INSPACE.INI in the game folder or only the
disks' one (no `Path`), the port writes, keeping what is already there,
the settings the 1994 installer wrote (all parts in `C:\SPACE\`, Normal
difficulty and speed, full screen, the player "your name") with commented
`[Port]` examples, so the game starts as an installed copy without its
"Some game settings are missing" box. An existing INSPACE.INI is never
rewritten; delete it to start afresh.

Port options live in INSPACE.INI (the game folder) under `[Port]`;
the switches are off unless set to 1. Most of them can be set in the
game, on the settings screen ("Settings screen").

- `DriveC=<folder>` (any letter C-Z): the host folder the game sees as
  that drive, an absolute path in the host's form. It replaces the
  platform's choice for that letter ("Drives and file names").
- `Pad<button>=<keys>`: the keys a gamepad button sends (see "Gamepad").
- `PadAutoJoystick=0`: a gamepad found does not turn on and calibrate
  the 1994 joystick (default 1; see "Gamepad").
- `Key<control>=<key>`: the key of one of the game's controls (see
  "Keyboard").
- `SoundFont=<file>`: a SoundFont (.sf2, General MIDI, e.g. FluidR3_GM or
  GeneralUser GS; none comes with the port), an absolute path in the
  host's form. The music (the game's MAIN.MID, RACE.MID, ANTHEM.MID and
  DEMON.MID) is then played on it, on every platform. Without it Windows
  and Android play the music on their own MIDI synthesizer and Linux
  plays none (NOTES-port.md "Music").
- `Window=`, `Scale=`, `Filter=`, `WindowPos=`, `WindowSize=`, `Screen=`: the
  host window and how the picture is scaled ("Display").
- `Interpolate=1` (experimental; Smooth motion on the settings screen,
  default off): in a wave, pictures between the game's steps (about 28
  ms apart) at the display's refresh, with the ships, the other object
  sprites and the stars at places between their last two; shots,
  explosions and the rest stay as the game drew them. Everything is
  shown one step later than without it (NOTES-port.md "Smooth motion").
- `SeeThrough=1` (See-through on the settings screen, default off,
  a change to the 1994 look): the black square around an object, and
  the black a fireball or snowball erases and dims its trail with, no
  longer cut into other objects or the trail's newer frames. Explosions
  and the rest keep 1994's black (NOTES-port.md "See-through black").
- `MixChannels=16` or `32` (Mix channels on the settings screen; empty, the
  default, is the game's own Mix Channels, 1-8 in Game Settings, Audio):
  with the game's sound on WaveMix (Mix Channels 2 or more), that many
  channels instead, so a new sound cuts off a playing one less often in
  busy fights. Applies at once (what is playing stops).
- `Reverb=Light` or `Reverb=Medium` (default off): a light reverb on the
  sound effects (not the music), the effects a little quieter to leave
  room for it. Applies at once (NOTES-port.md "Sound and music").
- `Stereo=1` (default 0, the 1994 mono mix): with the game's sound on
  WaveMix (Mix Channels 2 or more), each sound effect leans left or right
  by where it starts across the view, gently (at most 70/30 at the
  view's edges); sounds from no place in the view (dialogs, the
  player's own ship in the middle) stay centred. Applies at once to the
  sounds starting from then.
- `Volume=`, `MusicVolume=`, `EffectsVolume=` (0 to 100, default 100): the
  port's own volumes, on top of the game's (Game Settings). Apply at once.
- `Bass=Light` or `Strong` (default off): lifts what is under about 130 Hz,
  effects and SoundFont music alike. `Night=1` (default 0) brings loud and
  quiet closer together. Neither reaches the music on Windows' or
  Android's own synthesizer, which does not pass through the port.
- `DoubleClick=1` (default 0): 1994's double click in the play area, which
  switches the game between the whole screen and a window. Classic
  interface only; Modern and Android always fill the screen.
- `DefendersFrom=<wave>`: changes 1994 play. Icons create no defenders
  before that wave; from it on, 1994's rules (more defenders at higher
  waves, the Detail and Complex limits). `Never` (or 0): no defenders at
  all. Empty or absent: 1994 (defenders from wave 3 on Normal). Read as
  each wave is set up, so a change counts from the next wave; a wave in
  progress or restored from a saved game keeps the defenders it has.
- `MaxLaps=5` or `MaxLaps=1`: changes 1994 play. A race a wave sets up
  is cut to that many laps at most (1994 picks 5 or 10 laps, now and
  then 1). Only 5 and 1 are offered because the race records are kept
  for 1, 5 and 10 laps. Empty, absent or any other value: 1994. A race
  chosen in the Navigation dialog keeps the laps chosen there.
- `Theme=Modern` (the default), `Theme=Win31` or `Theme=Game`: the look of every
  window and dialog the port draws, the game's own (Game Settings and its
  Audio, Display and Joystick dialogs, Save, Restore and New Game,
  Navigation, message boxes, menus) and the port's (this settings
  screen, the help viewer). Win31 is Windows 3.1's, as in 1994: navy
  captions, black outlines, 3-D gray buttons and scroll bars. Modern is
  flat: a light background, buttons with a thin border (sky blue under
  the mouse and while pressed, a navy border for the default and the
  focused one), a sky blue caption and frame with the title on the left,
  gray scroll bar thumbs, navy check boxes with a check mark, sky blue
  selection. Game is dark, like the game's own panels: black windows
  and fields, thin teal lines, cyan corner marks on window frames,
  yellow titles in capitals, buttons outlined in teal (navy under the
  mouse, teal while pressed, cyan for the default and the focused one),
  the Navigation window black instead of light gray, and the game's own bevelled frames (the wave's panels, the
  Navigation status bar, the debriefing and help windows, the ship
  previews) as teal lines, their headings yellow on black. The HUD's
  riveted plates turn black with teal rivets, its grey boxes black
  with teal lines, its silver lines teal and the systems' names cyan; the icons,
  the other pictures and the scenes (the desk, the Ambulance's
  computers) stay. Only the drawing changes: every control
  keeps its 1994 place, size, text and keys. The looks use only the 20
  colours Windows kept for itself, so the game's palette is unchanged.
- `Interface=Classic` (the default) or `Interface=Modern`: how the
  game's windows behave inside the game screen. Classic is 1994's: the
  Icon Watch, the ship watches, the Navigation window, the Online Help
  (F1 in a wave) and the windowed main window are Windows windows with
  a caption, a system menu box and a sizing border, and can be dragged
  and minimised. Modern makes the screen one game: those windows are
  plain panels (a black border with a thin gray outline, the title in
  the band where the caption was) of one size; they and the dialogs are
  dragged by their title. Navigation and the help window have a close
  box at the title's right end (on Android in Classic too), which does
  what the system menu's Close did: Navigation's asks whether to leave
  the game. Escape does the same in Navigation. No window has a
  system menu (Alt+Space beeps, as on a window without one), so the
  Icon Watch's "1/2x Scale" is not offered (the INI `VScale` and
  `SScale` still set it). Every window keeps its 1994 place and size,
  and the game moves and sizes them as before. Modern also always
  fills the screen, as the game's own full-screen setting (INI `Full=1`)
  does, whatever that setting is; the player's `Full` is kept for
  Classic. Modern also keeps
  the windows wholly on the screen (1994 put the icon window 2 pixels
  past the right edge). Applied on OK.

## Settings screen

F11 or Alt+P (in the game's windows and dialogs: the title, the Navigation
window, a wave, Game Settings; not while a menu is open) or Back + Start on a gamepad opens "Port Settings", a
dialog in the look of the game's own (in the chosen theme). The game stops while it is open, as
it did while another program was active (music too), and none of that
time counts in the game. On it:

- Look and windows: the look (`Theme`), the interface (`Interface`) and the
  double click (`DoubleClick`), and the border around the play view (the
  game's own Game Border, `[Inner Space] Border`; also F8).
- Gameplay (changes 1994 play; from the next wave): Defenders
  (`DefendersFrom`): 1994, From wave 2 to From wave 20, or Never. Race
  laps (`MaxLaps`): 1994, At most 5, or 1.
- Display... opens the window, size and scaling (`Window`, `Screen`,
  `Scale`), the picture (`Filter`, `Colours`, `Brightness`, `Bloom`), Smooth
  motion (`Interpolate`) and See-through (`SeeThrough`).
- Sound... opens the volumes (`Volume`, `MusicVolume`, `EffectsVolume`), the
  SoundFont (type a path, or pick one of the .sf2 files in the game
  folder), Mix channels, Stereo, Reverb, Deep bass (`Bass`) and Night mode.
  The game's own sound settings are in Game Settings, Audio (F9 or Alt+G).
- Keyboard... opens "Port Settings: Keyboard": a list of keys for each
  of the game's controls (`Key<control>`, see "Keyboard"), and 1994 keys,
  which puts every list back on 1994's key. A key works one control:
  the control that had the key just chosen shows None.
- Gamepad... opens "Port Settings: Gamepad": Pad as joystick
  (`PadAutoJoystick`: Automatic, or Manual (1994) in the Joystick dialog
  only; see "Gamepad"), each button's keys (`Pad<button>`), chosen from the keys of the table in "Gamepad" and
  None (a value set in INSPACE.INI that is not in the list is kept and
  shown), and Defaults, which puts every list back.
- Cheats... opens "Port Settings: Cheats": the game's secret codes as boxes
  to tick (`../docs/HIDDEN.md`). OK goes straight back to the game, which
  gets the codes' own keys once you fly a wave; nothing is saved in
  INSPACE.INI.
- About... opens "About the Port": the build's commit, the author with
  a link to github.com/wootbeer (Return or A opens it in the browser),
  the game's copyright, and the code and fonts the port is built with
  and their licences.
- A value set in INSPACE.INI that is not in its list is kept and shown.
- These pages' OK writes and applies their lists at once, whatever the first
  dialog's OK or Cancel then does.

The text is as large as the screen (`Screen`) has room for.

OK writes what was changed to INSPACE.INI `[Port]`; Cancel (or Escape)
changes nothing. Settings marked * take effect the next time the game
starts; the others at once (the pad's once no button is held). Keys: Tab
and Shift+Tab move, Space ticks a box, Up/Down change a list (Alt+Down or
F4 opens it), Return is OK, Escape is Cancel; with the pad Y, X, the
d-pad, A and B do the same. The drive folders (`Drive<letter>`) are not
on it: set them in INSPACE.INI. The game itself has no Alt+P (its
accelerators are Alt+A, B, E, G, H, I, R, S, W, X, Alt + and -, F1, F2;
its menu letters M, C, R, F, T, L), so 1994 only beeped there.

## Display

The game draws a 640x480 picture (`Screen=` below), as on a 1994 VGA screen. How the port's
window shows it is set on the settings screen (F11) or in INSPACE.INI
`[Port]`; changes apply at once. These are about this computer's window
only: the game's own "full screen" (INI `Full`, Display Options) is
1994's, its main window covering the 640x480 screen or a smaller window
inside it, and stays as it was.

- `Window=Windowed` (the default) or `Fullscreen` (borderless, the whole
  desktop). Alt+Enter switches between them anywhere (the game has no
  Alt+Enter of its own: its accelerators are listed under "Settings
  screen"; the Return of Alt+Enter does not reach the game). Windowed,
  the window's place and size are kept on exit as `WindowPos=X,Y` and
  `WindowSize=WxH` (used while the screen is the size in
  `WindowScreen=WxH`). Android is always fullscreen and ignores `Window`.
- `PlacesScreen=WxH`: the screen size the game's own windows (Icon Watch,
  Navigation, ...) were placed on. When `Screen` changes, each goes where
  it was in proportion. Written by the port.
- `Scale=Whole` (the default, Fit on Android; the largest whole
  multiple that fits, black bars around), `Fit` (the largest 4:3 picture that fits) or
  `Stretch` (the whole window, not 4:3).
- `Filter=SharpSmooth` (Even pixels, the default; pixels doubled to the
  whole multiple that covers the size, then smoothed to it: even pixels
  at any scale, and untouched at a whole one), `Sharp` (pixels as
  squares, uneven in size when the scale is not whole), `Smooth`
  (bilinear), `Round` (Round edges: the corners of the pixels rounded off
  by Scale2x), `Scanlines` (dark lines between the picture's rows) or
  `CRT` (scanlines and an aperture grille: red, green and blue stripes of
  the screen's pixels). Scanlines look best at a whole scale of 3 or more.
- `Colours=1994` (the default), `Vivid`, `Soft`, `Warm`, `Cool`, or `Grey`,
  `Amber` and `Green` as on monitors of those colours; `Brightness=1994`
  (the default), `Darker`, `Brighter` or `Brightest`. Only what is shown
  changes: the game's palette and `--dump` stay.
- `Screen=WxH` (Size on the settings screen; read at start; 640x480
  when absent, at least 640x480): the size of the Windows screen the game
  sees, as a 1994 player's display setting. The settings screen offers
  4:3, 16:10, 16:9, 21:9 and 32:9 sizes up to 3840x1080, this
  display's own size (`Screen=Display`) and half of it (`DisplayHalf`: each
  pixel then 2 x 2 of the display's); any size up to 4096x4096 can be set
  here. Sizes above 1280x720 have not been tried in a whole game. A
  window larger than the desktop opens smaller, in the same shape. A wide size turns the game's own Game Border (Alt+G,
  Display) off once, as the frame looks wrong tiled across a wide
  screen; turned on again there, it stays on. Left off, going back to a 4:3 size
  turns it on again if the port turned it off (`[Port]
  BorderOffForWide=1` remembers that). The game lays itself out on it: a larger play view (more
  of the world in sight, which changes play), its panel's larger layout
  from 760 wide, the desk drawn larger; the title, briefing and
  Navigation keep their size. `Fit` and `Whole` keep this size's shape
  instead of 4:3, and `--dump` saves pictures of this size.
  NOTES-port.md "Screen size".

The mouse follows the picture in every mode. The filters are drawn by
SDL's renderer (Direct3D, OpenGL, OpenGL ES, Vulkan or Metal), a few
quads a picture; on SDL's software renderer (no graphics driver)
Scanlines and CRT cost 10-20 ms a picture at 1920x1080 and can slow the
game (NOTES-port.md "Display").

### Effects

GPU effects are shaders, each with its own switch (section Effects of
the settings screen), off by default. They need a build with them
("Building") and a Vulkan driver: with an effect on at start, the port
makes its window for Vulkan and uses SDL's GPU renderer instead of
SDL's default one (the log says `video: gpu renderer with effects`).
Without Vulkan the Effects section is not shown and the display is as
without effects; Android builds have none.

- `Bloom=Off` (the default), `Light` or `Strong`: a soft glow around the
  picture's bright pixels (shots, explosions, lit text), after the filter.
  Only the game's picture glows: dialogs, menus, message boxes, the
  game's panels (watches, Icon Watch, Navigation), help, the settings
  screen and the main window's frame neither glow nor take glow. Read at start; while
  the GPU renderer is in use (Bloom on at start) it changes at once.

## Help

The game's help (the Help menu, the Navigation window's Help button,
Game Settings' and Joystick's Help) is a Windows 3.1 help file,
ENG_HELP.HLP in the data folder. The port reads it at run time and shows
it in a WinHelp 3.1 style window over the game: Contents, Back, << and >>
buttons, green underlined jumps. Mouse, or keys: Tab / Shift+Tab pick a
jump, Return follows it, arrows and Page Up/Down scroll, Backspace or Left
goes back, Escape closes (so the pad works: Y Tab, A Return, B Escape,
d-pad). The game pauses while help is open, as it did when WinHelp was
the active program. Game Settings' and Joystick's Help look for files
under SOUNDS\ that were never there: as in 1994 they say "Cannot find
the file" (NOTES-port.md "Help").

## Gamepad

A gamepad (Xbox, PlayStation, Switch, the Steam Deck's controls, anything
SDL3 knows the layout of) or any other joystick can be plugged in and out
while the game runs; the whole game can be played with it, no keyboard
needed. With more than one, the one in use is the last one whose button
was pressed or stick pushed (handhelds can list devices that never send
anything before their own controls); PORT.LOG names it ("controller:").
It does two things:

- **The 1994 joystick.** The left stick and the face buttons are the
  joystick the game read on the PC's game port: buttons A and B are its
  buttons 1 and 2, X and Y buttons 3 and 4 when "4 Buttons" is ticked.
  When a gamepad is found the port turns it on and calibrates it, as
  OK in Game Settings, Joystick.. would after calibrating (INI
  `JoyStick=1`, the corners `JMinX`/`JMinY=14`, `JRangeX`/`JRangeY=788`:
  the stick's full travel), unless the INI already has `JoyStick` (set in
  that dialog, on or off: the player's own calibration and choice stay)
  or `[Port] PadAutoJoystick=0` (Gamepad page: "Pad as joystick:
  Automatic / Manual (1994)"; raw joysticks without a gamepad mapping are
  always manual). The game reads `JoyStick` at start and when Game
  Settings closes, so a pad plugged in later steers after Game Settings
  (right stick button) is opened and closed, or at the next start. As in
  1994 it can be set by hand in that dialog (tick Joystick Enabled,
  Calibrate, push the stick up and left and press A, down and right and
  press A; then OK). In a wave the ship turns
  towards where the stick points and thrusts once it faces that way;
  each button does what the dialog sets (Fire Gun, Fire Weapon, Change
  Weapon, Turbo Thrust, Call Ambulance, New Ship Target, Cloak/Shield).
  Unplugged during a wave the joystick is off until the settings are read
  again, as a pulled cable was in 1994; started without the pad, the
  first wave beeps once and turns it off.
- **Keys.** Every button sends keys the game already uses, so menus,
  lists, dialogs and the intro work too. While the game reads the
  joystick, the buttons that are the joystick's (A, B; X, Y with four
  buttons) send no keys.

| Button | Keys | In a wave | Elsewhere |
|---|---|---|---|
| D-pad | arrows | thrust, brake, turn | move in lists, menus, dialogs |
| A (bottom) | Return | fire weapon | OK, choose |
| B (right) | Escape | leave the wave | cancel, intro: the New/Restore dialog |
| X (left) | Space | fire gun | press the button that has the focus, tick a box |
| Y (top) | Tab | change weapon | next control |
| Start | P | Perspective Shifting | |
| Back / View | Escape | leave the wave | cancel |
| Left stick button | Return | fire weapon | OK (also while A is the joystick's) |
| Right stick button | Alt+G | Game Settings | Game Settings |
| Left shoulder | H | call the ambulance | |
| Right shoulder | R | new ship target | |
| Left trigger | Ctrl | turbo thrust | |
| Right trigger | Caps Lock | cloak or shield | |
| Back + Start | Alt+P | the port's settings screen | the port's settings screen |

Back and Start send their own keys when let go, unless they were pressed
together (then they send Alt+P while both are held).

On Android the touch controls are a gamepad too ("Android", Playing);
a real controller, once connected, is used instead of them.

A, B, X and Y are named by place (on a Switch controller A is the right
button, on a PlayStation one Cross is A). Any button's keys can be set in
INSPACE.INI `[Port]`: `PadA=`, `PadB=`, `PadX=`, `PadY=`, `PadBack=`,
`PadStart=`, `PadLeftStick=`, `PadRightStick=`, `PadLeftShoulder=`,
`PadRightShoulder=`, `PadUp=`, `PadDown=`, `PadLeft=`, `PadRight=`,
`PadLeftTrigger=`, `PadRightTrigger=`, `PadBack+Start=`, each an SDL key name with
modifiers before it as in `--keys` (`PadStart=Alt+G`), or `None`. The game
has a large dead zone of its own (the stick's middle three fifths do
nothing), so the port adds none.

## Keyboard

The game's controls can be put on other keys: on the settings screen
(Keyboard...) or in INSPACE.INI `[Port]` as `Key<control>=<key>`, an SDL
key name (`KeyShoot=F`, `KeyBrake=Keypad 5`), `Ctrl`, `Shift`, or `None`
(the control has no key). Unset, every control is on its 1994 key.

A control put on another key: that key sends the control's 1994 key (the
game sees its own keys, also in its key-state reads), and the 1994 key
is freed: it does nothing, unless another control is put on it, so two
controls swap by putting each on the other's key. A key chosen for a
control no longer does what it did, unless that control is moved too.
A letter's Ctrl combination (the orders to other ships) moves with it.

This holds in the game's main window (the intro, the waves) while no
menu is open and Alt is not held. Dialogs, message boxes, menus,
Navigation, the Watch and help windows, the settings screen and every
Alt combination (the game's accelerators, Alt+P, Alt+Enter) always get
the keyboard's own keys; so do the gamepad's buttons (their keys are the
game's, see "Gamepad").

| Control | INI key | 1994 key |
|---|---|---|
| Thrust | `KeyThrust` | Up |
| Brake | `KeyBrake` | Down |
| Turn left, right | `KeyTurnLeft`, `KeyTurnRight` | Left, Right |
| OverThruster (with Up; also Ctrl+letter orders) | `KeyOverThruster` | Ctrl |
| Shoot (the gun) | `KeyShoot`, `KeyShoot2` | Space, Shift |
| Fire Weapon | `KeyFireWeapon`, `KeyFireWeapon2` | Z, Return |
| Change Weapon | `KeyChangeWeapon` | Tab |
| Call Ambulance (Ctrl: Help me) | `KeyAmbulance` | H |
| Cloak / Shield | `KeyCloak` | Caps Lock |
| Perspective Shifting | `KeyPerspective` | P |
| Change Target | `KeyTarget` | T |
| Ship, Icon, Virus target | `KeyShipTarget`, `KeyIconTarget`, `KeyVirusTarget` | R, I, Y |
| U target, V target (hazard and defender targets; the help does not say which is which) | `KeyTargetU`, `KeyTargetV` | U, V |
| Messages | `KeyMessages` | M |
| Watch ships | `KeyWatch` | W |
| Strategy mode | `KeyStrategy` | F12 |
| Attack, Capture, Defend my target | `KeyAttack`, `KeyCapture`, `KeyDefend` | A, C, D |
| Refuel, Self-preserve, Exit the wave | `KeyRefuel`, `KeySelfPreserve`, `KeyExit` | G, S, E |
| Challenge to a fight (Ctrl-F) | `KeyFight` | F |
| Port Settings (also Alt+P) | `KeyPortSettings` | F11 |
| Game Settings (also Alt+G) | `KeyGameSettings` | F9 |
| Show or hide the border around the play view | `KeyBorder` | F8 |

The other keys the game reads in a wave are not in the table and stay
where they were: Escape (leave the wave), F1 (help), B, + and -, Delete,
the digits and F3-F9, and the Alt combinations.

## Game speed

The game paces itself by real time (FrameRateSet, 36 frames a second by
default, changed with Alt + and Alt - in a wave) but measures the
machine at start-up (INSPACE.INI `Calibrate`) and picks some animation
steps from it. The port shows it one fixed fast machine (Calibrate about
2300) whatever the computer, keeps its clock to the millisecond, sleeps
between frames and shows each frame as soon as the game has drawn it, no
vsync. The game's own arithmetic makes 36 into 34.5 frames a second at
the start of a wave and 35.7 after about 45 seconds, as on a fast 1994
machine. See NOTES-port.md "Game speed" (and `--frame-stats`).

## Quirks

Gameplay is as in 1994 by default: bugs whose fix would change play stay,
with the fix available as a setting. Crashes and memory-safety bugs are
fixed. Where 1994 behaviour was only installer or set-up friction (the copy
check, help files no player had), the port defaults to what works, with
the 1994 behaviour available as a setting. QUIRKS.md lists the settings and what
1994 did, the 1994 quirks the port keeps and the crashes it fixes silently.

## Drives and file names

The Navigation window and the waves are made from the user's own folders
and programs: every directory of the game's drive is a place to fly to,
and every program in it an icon to capture. `src/win/dosfs.c` maps the
game's DOS paths onto host folders:

- **Drives.** On Windows the drives are the real ones (C: is C:\, D: is
  D:\ ...). On Linux C: is the user's home folder and there are no
  other drives. On Android C: is the game folder, D: the apps drive and
  the launcher's drives follow from E: ("Android"). INSPACE.INI `[Port] DriveC=` (any
  letter) points a drive at any folder. The game asks for the drive in
  its New Game dialog, which lists the drives that exist with their
  volume labels (`Unknown_HD` for a drive without one: all of them on
  the desktop). Host folders are read through `src/platform/hostfs.c`: plain
  paths, and on Android document trees (`hostfs_tree.c` over
  `tree_android.c`).
- **Mounts.** `C:\SPACE` (the game's own folder, a race track in the
  game) and `C:\WINDOWS` are always the data folder,
  whatever C: is. They are listed in C:\ and hide a host folder of the
  same name. As the original did in its folder, the game writes into
  the data folder: saved games (`GAMES\*.SAV`, `LASTGAME.SAV` after each
  wave), retired pilots (`RETIRED\*.DED`, `*.DON`) and race times
  (`GAMES\*.RAC`). Saved games are in the 1994 format: the original's files
  load in the port and the port's in the original.
- **8.3 names.** The game was written for DOS names (8 characters, a
  dot, 3 characters, upper case); its paths, buffers and saved games
  assume them. It sees each host name as Windows 95 showed it to 16-bit
  programs: a valid 8.3 name is upper-cased (`readme.txt` is
  `README.TXT`); any other gets an alias of its first six allowed
  characters (spaces and extra dots dropped; `+,;=[]` and non-ASCII
  characters as `_`), `~1`, `~2`, ..., and the first three characters of
  its last extension (`Program Files` is `PROGRA~1`, `notes.backup.html`
  is `NOTESB~1.HTM`). Windows numbers aliases in the order the files were
  made; the port numbers them in the order of the host names (byte
  order), so they stay the same between runs. The game shows names in
  lower case (its own choice, as File Manager did).
- **Case.** Names are matched ignoring case, by alias or by host name;
  names that do not exist yet (new files) are kept as given.
- **Hidden files** (Windows: hidden or system attribute; elsewhere names
  starting with a dot) are left out, as DOS left them out unless asked.
- **Programs.** As in the original, the programs of a directory are its
  `*.EXE` files (and `*.DLL` files count as icons too); the extension
  decides, so Linux programs (ELF, no extension) are not icons. Icons
  are read from Windows programs (16-bit NE and 32/64-bit PE,
  `src/win/icon.c`); for a program without one the game draws its own
  default.

Source and include file names in `port/` are lowercase, and `#include`s
match them exactly.
