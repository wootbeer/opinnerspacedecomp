# Roadmap: modern additions

Planned after the whole game runs as in 1994. Everything here is an
addition with its own setting; the 1994 game stays the default unless a
point says otherwise.

## Files
- The port keeps everything in the game folder, as 1994 did: saves,
  settings, race times. Nothing goes to the Windows user folder or
  AppData. On Android the game folder is the app's own storage (done).
- Check the user's game files at start: the port runs the disks' or an
  installed copy's files (done), and warns about files of another version
  than Plus Edition v1.29.08 (done). Other versions are added when someone
  has one.

## Interface look
- A selectable theme for every dialog, the game's own included (Game
  Settings, Save/Restore, Navigation, message boxes, the port's screens):
  Windows 3.1 (as 1994) or a modern flat look, Modern by default (done).
  Layout and behaviour stay as 1994; only the drawing changes. The 1994
  CTL3D 3D look is not planned.
- Text through FreeType with the fonts' hinting, so small text matches
  Windows' (done).
- Dialogs stay inside the 640x480 picture and scale with it; drawing them
  at the display's own resolution is not planned (they needn't scale up
  as much as the play area).

## Settings screen
- One screen in the game for all port options (done: F11, Alt+P), in the
  selected theme.
- Usable with keyboard, mouse, gamepad and touch. The rest of the port's
  interface follows the same rule.

## Controls
- Remapping for the gamepad (done: every button and Back + Start) and the
  keyboard (done), in the settings screen.
- Touch controls (Android, touch screens; Android is on hold).

## Display
- Fullscreen, integer scaling, smooth scaling, scanline and CRT filters
  (done; blended layers that work on every SDL renderer).
- Colours, brightness and rounded edges (done).
- Widescreen (done): Screen= up to the display's own size, 4:3 to 32:9, laid out by the game
  itself; Game Border off drops the frame. The view shows more of the
  world. Not planned for now: a 1994-sized view, the panel as an overlay.
- GPU effects (SDL 3.4 renderer shaders, Vulkan/SPIR-V): bloom (done).
  Others such as lighting, particles and debris, each with its own
  switch, only if wanted.

## Audio
- More channels than WaveMix's 8, optional stereo and reverb (done).
- Volumes for music and effects, deep bass, night mode (done). The
  original mix stays available.

## Testing only
- Input recording and replay, for testing. Not a user feature; build it
  only if testing needs it.

## Not planned
- Right-stick aiming.
- Achievements (not for now).
- Online play, online leaderboards.
- Reduced-flash and reduced-motion options.
- A curved CRT screen or phosphor glow (the flat Scanlines and CRT
  filters stay).
