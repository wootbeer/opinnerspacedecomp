# Port notes: game code translated from the decomp

`port/src/game/` is generated. Do not edit it by hand. To regenerate it, run:

    python3 -I tools/port_translate.py      # writes game.h, win16api.h, segNN*.c
    python3 -I tools/port_merge.py --merge-report   # merge details only

`port/translate-notes.txt` is regenerated on each run. It lists every merge decision and conflict: table lengths, field type choices, arrays cut short, overlapping views and per-line notes.

## How it works

- **DGROUP image.** Plain globals are not separate variables: game.h
  defines each as a typed view of `dgroup[]` at its DS offset
  (`#define g_39f2 DGROUP_AT(HDC (*), 0x39f2)`), and `dgroup[]` starts as the
  data segment of the user's INSPACE.EXE (src/win/dgroup.c). Neighbouring
  globals, arrays the decomp declared without a length (`g_39e8[5]` is
  `g_39f2`), overlapping views and overruns therefore behave as in 1994.
  Globals that hold native pointers (far pointers, the near string
  pointers at DS:0078-0080) are real variables in globals.c; near pointers
  are pointed into the image at start-up. Needs `-fno-strict-aliasing`.
- **Runtime renames** (win16api.h): `rand/srand` are MSC's (`msc_rand`),
  `stat/utime` and `_dev_t/_ino_t/_off_t` the 16-bit DOS ones, and
  `WinMain` is `inspace_WinMain` (the platform's WinMain is SDL's).

- **port_merge.py** parses each decomp file with pycparser. Before parsing, the file's own macros are expanded (except `SC` and `GETPROC`), `far`/`huge` become a parser marker, and `pascal`/`near` are dropped. The script then collects every view of DGROUP and of the records and merges them:
  - **Tables:** struct arrays with the same record size whose bases are less than one record apart form one table. Its base is the lowest view address and its type is one struct with all fields at their true offsets. Fields are named `f_XX` by true offset; a descriptive name is kept when the views agree on it.
  - **Records behind far pointers:** these are grouped by pointer slot. For example, `g_1e30` is `g_1df8[14]`.
  - **Other globals:** one declaration per DS address. The most specific type wins (struct, POINT/RECT, handle, DWORD, then int). Arrays win over the scalars inside them.
  - **Mismatched views:** an access through a narrower or differently typed view becomes `LO16`/`HI16`/`LO8`/`HI8`, `VIEW(T, field, off)` or `VIEWP(PT, field, off)`. These macros are in `game.h`. They are exact because records keep the original byte layout: fixed-width types with `#pragma pack` as in the original. They also assume a little-endian target.
- **port_translate.py** edits the decomp text, so comments and layout survive:
  - It drops the file-local typedefs, externs and prototypes, plus the stubs that only forced near calls in the 1994 build.
  - It maps the 16-bit types to `int16_t`/`int32_t`/... and replaces `@addr` tags with an address comment.
  - It rewrites accesses through other views onto the merged tables. Index shifts become `[i + q]`, fields are renamed by true offset, and `*(T *)&x` / `((T *)&x)[k]` aliases become the global or field they name.
- **Message lParam.** `LPARAM` is pointer-sized (`intptr_t`), as in
  Win32, so messages carry native pointers (LB_ADDSTRING, LB_GETTEXT,
  CB_ADDSTRING, WM_DRAWITEM, ...). The translator turns a `(LONG)` cast of
  a pointer passed as the lParam of SendMessage, PostMessage,
  SendDlgItemMessage or DefWindowProc into `(LPARAM)` (17 sites, all in
  seg06d; `lparam pointer` in translate-notes); the 16-bit pass still
  types LPARAM as the 32-bit long it was.
- **win16api.h** is generated from the MSVC 1.5x headers. It holds the API prototypes and constants the game uses, with fixed-width types. Standard C functions come from the host libc.
- **16-bit arithmetic** (`tools/port_int16.py`, run on each generated file). It types every expression under the 1994 rules (16-bit int/unsigned, MSC conversions, literal types) and tracks the range of its native value. Natively an int16 expression equals the 1994 value modulo 2^16, so a cast is inserted only where the whole value is used and can differ: compare, `/ % >>`, condition, widening to long, a libc int parameter (`(int16_t)(a * b) < c`, `(uint16_t)i < u`, `u == 0xffff`). Stores to 16-bit variables, 16-bit parameters and array indexes need none. Reads through a view of the other signedness (`int` view of a HWND, `long` view of a DWORD) are marked by the translator and cast where it matters. Long arithmetic wraps with `-fwrapv`. Counts by kind and every site are in translate-notes; `python3 -I tools/port_int16_check.py` checks the result against a 1994 evaluator on random values.
- **Names.** Confirmed names from `names/INSPACE.EXE.txt` replace `g_XXXX` / `fn_SS_OOOO` everywhere in the generated code (declarations, definitions, calls, uses). Names tagged `[inferred]` are only comments in game.h; where the decomp already used one as an identifier (`command_watch_ship`), the code goes back to the address name. Record fields are named the same way: a line `struct TYPE+OFF name  # evidence` (TYPE as game.h names the merged record, OFF the field's byte offset) renames that field of the merged type after the merge, so game.h and every access the translator writes follow; port_merge.py stops on an offset with no field, a name used twice in a record, or a field name that is also a global's (globals are macros). 139 fields of 11 records (object records, smarts, ship classes, MASTER.SHP/BOD records, pilots, weapon types, gun shots, directory records, race records, the game file header) are named from labels, file layouts, API uses and the uses of names already given; the rest keep `f_OFF`.
- **Signatures** (`tools/port_overrides.py`, `port/overrides/signatures.txt`). The callee's definition is the real signature. The overrides file lists the exceptions (thunks whose callers use the result or pass other types, K&R definitions, a few single calls); they are applied to the decomp text in memory before parsing, so game.h, the definition and all callers follow. The translator then adapts every call to the callee's signature: extra arguments are dropped (side effects kept, as statements before the call), two values become a `(POINT){x, y}` or a long (`MAKELONG` or a literal), a long or a two-int record passed for two int parameters is split, `(char)idx | type << 8` becomes `(OBJREF){idx, type}`, and a function stored in a function pointer loses its cast when it has the pointer's type. Each adaptation is a note in translate-notes; dropped arguments are listed under `== dropped call arguments`.
- **Assignments read by another argument.** C leaves the order of a
  call's arguments open, MSC did not: `PatBlt(dc, x, y, t1 = n, t1, ...)`
  (8:158a, the stars' erase) passed the new t1 twice in 1994 (pascal
  callees take their arguments left to right; for the C callee of
  10:4412 the compiler pushed the one value twice), while gcc read the
  old t1 first, so the stars were erased one pixel short and left
  trails. The translator makes such an assignment a statement before the
  call (or a comma expression) and passes the variable (4 sites,
  `assignment argument hoisted` in translate-notes).

## Current state

- 32 files are translated, with 842 functions and one definition each.
- All 32 files compile without errors or warnings with the port's flags (`-std=c99 -Wall -Wextra -pedantic -fsigned-char -fwrapv -fno-strict-aliasing`) on GCC 13 (`-O0` to `-O3`, `-Os`, `-Og`), MinGW-w64 (`-O2`, `-O3`) and clang 18 (`-O0` to `-O3`, `-Os`), see 11. CMakeLists.txt passes `-w` only to TinySoundFont.
- 1484 casts for 16-bit arithmetic (see `== 16-bit arithmetic casts by kind`). The check evaluates 21885 conditions and assignments: 817 differed from 1994 natively before the pass, none after.

## Needs human judgement

1. **Signature decisions.** See the comments in `port/overrides/signatures.txt`. Ones to check:
   - **seg10 thunks into the graphics DLL** (`fn_10_86ca`, `6b54`, `7370`, `73a6`, `6fec`, `7dd4`, `9526`) and the hook thunk `fn_02_1a5a` were defined `void` but their callers use the DLL routine's result, so they return it. `fn_10_7dd4` (collision test) takes 8 int pointers, 4 ints and 2 int pointers (the definition passed them on as 12 longs); `fn_10_9526` takes a `RECT *` first and two ints x, y where the definition had one long. The DLL pointers `g_fp_3c4c/3c6c/3c78/3c84` and `g_fp_1d5c` were changed to match. Other thunks keep `long` parameters that callers fill with string pointers (`fn_10_73a6`, `6fec`, `7328`): far-pointer step.
   - **K&R definitions** `fn_08_1cbe` (OBJREF, int), `fn_08_9028` (four ints), `fn_11_2154` (int align) are written as prototypes.
   - **`REC_70` function pointers:** a slot called with several shapes takes the longest signature: `f_5e` is `int16_t (*)(type, idx, amount)`, `f_62` is `void (*)(type, n, HDC)`, `f_66` is `void (*)(type, idx)`. Earlier, `f_5e(type, idx)` and `f_62()` would have dropped the amount and the HDC. `fn_07_570a` and `fn_16_085e`, stored in `f_5e`, got the unused parameters (they ignored them in 1994 too).
   - `g_1d4c/1d50/1d54` (hook DLL procedures) are `void (*)(HINSTANCE)`; the GetProcAddress results are cast to the pointer's type.
   - `fn_10_94c4` (ordinal 33's thunk) and `g_fp_3c74` take the string as `char *` (the definition passed it on as a long).
   - `fn_15_80b0` takes two POINTs (callers passed POINTs seen as longs, or MAKELONG(x, y)).
   - `fn_13_2206` returns the OBJREF packed in a word, as defined; the two callers that store it into an OBJREF use `objref_of()` (game.h).
   - WinMain passes an uninitialised 26-byte block as the WNDCLASS of `fn_06_12b6`; the local is now a WNDCLASS, zeroed (the callee sets every field).
2. **Dropped arguments** (the callee ignores them; they may show a bug or a changed signature in 1994):
   - `fn_07_2080(t)`: 30 callers pass a second value, -1 or the object index (`idx`, `i`, `n`, `g_221c[i].idx`). The function only uses the type.
   - `fn_10_1eb6(a)`: 5 callers (seg14, seg18) pass `(a, x, 1)`, e.g. `g_70ae[main_ship].f30` as the second value.
   - `fn_08_99ce(a, b, kind, idx)`: 3 callers pass a fifth value (`1`, `ret`, `ret + 2`).
   - `fn_06_1c0c(void)` is called with 1 and 0; `fn_16_7210(void)` with 0 and 1; `fn_07_119c(a)` and `fn_11_3cc2(n)` with an extra 0 or 1.
3. **Too few arguments in the original:** `fn_10_7480(a, b)` is called with one argument at seg02.c:433 and :1008; the callee then reads an uninitialised word of the caller's frame as `b` (forwarded to ISPACE.DLL's music as its wait flag: 0 starts the piece when the seek's notification comes, else at once). The port passes 0.
4. **Possible original bug:** seg09b.c:2187 reads `g_9f39[g_9322][g_94a8]`, which is `g_9f3a[g_9322][g_94a8 - 1]` (the compiler folded the -1 into the base). For `g_94a8 == 0` (a difficulty value the same function sets) it reads the byte before the row: `g_9f3a[map - 1][1]`, or for map 0 the last byte of `g_9ec2`. The port reads `g_9f3a[g_9322][g_94a8 - 1]`, which is out of bounds in that case.
5. **Table extents.** Lengths not declared anywhere are guessed as "up to the next declared global"; see `== table length` in translate-notes.
   - `g_6670` is joined with `g_66e0` as one 0x1c table of 14 records. That is a guess.
   - `g_57a8` (0x23) and `g_8870` (0x18) do not end on a record boundary.
6. **Object table base.** It is DS:7090, the lowest address any view uses (a view at 7090 has a field at +0). DECOMP.md calls 7092 the real record start. If 7092 is chosen, every object field name shifts by 2.
7. **Type conflicts the merge settled by rank** (`== field types`, `== global types`):
   - `REC_70 +6a` is DWORD in most files and `void far *` in one. DWORD was chosen.
   - `g_05a0` is `long` in inspace.h, but the code reads it as width + height ints. It stays `int32_t`, and the int views become `LO16`/`HI16`. A POINT-like pair may be the better final type.
8. **Signedness of views** is handled by the 16-bit pass (6 casts). Not covered: a 1994 compound assignment `x /= y` through a view of the other signedness (the pass reports it as `UNFIXED`; there are none now).
9. **16-bit arithmetic.** Done, see "How it works". To check:
   - The casts are exact under the type ranges, so some only matter at the ends of the range (`(int16_t)(n - 1) < 0` for n = -32768): 246 casts, listed with the rest. A value-range analysis of globals could drop them.
   - `rand()` is assumed to be the 1994 runtime's (0..0x7fff, 408 calls); the host's is not. The port needs MSC's `rand`/`srand` (also for identical sequences).
   - Variadic arguments are passed as native ints; the callee truncates: `va_arg(ap, int16_t)` became `(int16_t)va_arg(ap, int)` (gcc aborts on the former). A native `wsprintf` must likewise print `%d/%u/%x` as 16-bit values unless `l` is given.
   - `abs(-32768)` and `-32768 / -1` (a divide-overflow trap in 1994) are not reproduced.
   - The `SC(n)` zoom macro now shifts in 16 bits before `>> 1`.
   - Likely overflows in the original (kept, as 1994): `(long)(dv.x * dv.x + dv.y * dv.y)` in fn_08_1e32 (and `w * w - k * k` in seg11.c) wraps for distances above 181; in fn_04_2da2 `(...) * 500` added to the longs `g_5078`/`g_1e58` wraps when the factor exceeds 65; in fn_08_5df2 `dmg * 200 + g_1e50` (a time) wraps for dmg above 163.
10. **Struct views over plain globals** (`RACEV` at DS:9ea2) are resolved to the individual globals. 8 aliasing casts could not be resolved and are left as they were (`alias kept`).
11. **Compiler warnings.** tools/port_tidy.py (run by the translator after the int16 pass; counts in translate-notes.txt, `warning clean-up by kind`) removes the classes GCC and MinGW report at `-fsyntax-only`, keeping the semantics: unused locals (frame fillers) dropped; locals only stored to: the stores dropped or reduced to their call, then the declaration (`(void)v;` where a store is the body of an if); `(void)p;` for unused parameters (fixed signatures); unused labels dropped; `(int)` on plain char subscripts (signed, as in 1994); parentheses where GCC/clang ask (`&&` in `||`, + - in shifts and in & | ^ operands, assignment as condition); `{ }` for empty bodies; `(uint32_t)` on the signed side of a comparison with an unsigned long (the 1994 comparison was unsigned too); pointer arguments of another record view cast to the parameter type (`GetCursorPos((POINT *)&g_1d48)`, `fn_06_8eea((REC_SAVE_seg06b *)p)`); GetProcAddress casts through `void (*)(void)`; calls through a cast that only changes integer parameter types or an unused result call directly; constants such as `0xfe` stored to a signed lvalue cast to its type; dead loads dropped; braces for a dangling else; the statements after `if (p.b != 14) return;` in 13:a4f4 dedented (they never were in the if); `/* fall through */` before case labels reached by falling through; `/*` inside comments. Overrides: three `fix` entries (below, "Silent fixes"), `g_fp_3c40` returns HBITMAP, and a `same` entry for `while (GetVersion() < 0)`.

    Optimised builds and clang reported more (GCC 13 `-O2`: 178 `-Wmaybe-uninitialized`, 6 `-Wreturn-type`, 6 `-Warray-bounds`, 1 `-Wstringop-overflow`; `-O3` one more `-Warray-bounds`; clang 18: 59 `-Walign-mismatch`, 38 `-Wsometimes-uninitialized`, 11 `-Wuninitialized`, 6 `-Wreturn-type`, 1 `-Wvarargs`); none are left:
    - **Read before set:** port_tidy gives `= 0` (`= {0}` for a struct or array) to every HPALETTE local (a DC's saved palette, restored under the same `game_palette` test; the port's `SelectPalette(dc, 0)` does nothing) and to the locals of its `ZERO_INIT` table (202 declarations in all). The table gives each local's reason: most are never read unset (a mode or type range, the same test around store and read); the 29 that 1994 reads as stack garbage on a reachable path are marked REAL (14 below).
    - **Return type:** `end` entries in signatures.txt give the 6 functions that fall off their end the 1994 AX (`fn_14_40d8` returns its rating `u2`; `fn_13_adbe` returns `a` or the player's index when b is 4 without music, else the low word of the new `g_2384`) or 0 where it is never read (`fn_08_7d70`, `fn_11_72e0`, `fn_18_5cec`) or harmless (`fn_02_0d78` case 0x60: AX from DrawMenuBar; nonzero only passed the command to DefWindowProc, which ignores it).
    - **Array bounds:** `fix` entries ("Silent fixes": past-the-end subscripts).
    - **Alignment:** `&g` of a packed DGROUP view at an even offset passed for a `T *` (`SetRect(&g_6e30, ...)`) is cast to `T *` by port_tidy; `dgroup` is 16-byte aligned (src/win/dgroup.c), so the pointer is aligned.
    - **va_start:** `format_string`'s last named parameter n (a 0/1/2 mode) is `int32_t`: a promoted type there is undefined.
    - GCC `-O3` inlines fn_04_5d9c's index test into 4:5e8e and warns about `g_7090[-1]` on a path that never happens (n indexes g_7090 from the start); a `same` entry reads that field through a pointer.

13. **Layout tricks added or resolved to make the code compile** (to revisit with the later steps):
   - A long passed for two int parameters is split with `LO16(x), HI16(x)`: `fn_10_6ee6` (3 callers), `fn_10_7328`, `fn_13_9a18`; the long fields (`g_96d2[].f_a9`, `g_7090[].f_03e`) are probably two ints.
   - 1-D views of 2-D arrays are indexed in the 2-D array: `g_6098[].f_30/f_48[j]` becomes `[j / 6][j % 6]` (seg13), `g_5b2c[i * 4 + j]` becomes `g_5b28[i][j]` (seg09), `g_3854[x]` becomes `g_3824[3][x]` (seg13).
   - `POINT *` views of `g_1df8` slots (`*g_1e38`, `g_1e38[3].x`) become fields of the record (`g_1df8[16]->f_00`, `->f_0c`).
   - Views a few bytes below a global of the same shape are rewritten onto it with a shifted index (`g_a191[i]` = `g_a193[i - 2]`, `g_9f39` above).
   - seg10.c:1668 passes the record's position, read through a long/POINT union in the decomp, as the POINT (`call` override, written in port terms).
14. **1994 reads of uninitialised locals** (reachable; the port uses 0 for now, `REAL` in port_tidy's ZERO_INIT): `fn_04_5654 r` (compared with `f_05f`), `fn_04_8d3a found`, `fn_06_62b6 y` (client height below 47), `fn_06_99b6 rank` and `fn_09_2828 rank` (a value of 114 or more has no rank band; stored into the save record), `fn_07_2768 found`, `fn_08_5df2 oidx` (damage from a type above g_9324: fn_04_7636 stores it as the ship's attacker), `fn_08_6f3c wrap` (never set: the map wrap correction), `fn_10_80a8 r` (the R key's retire decision after 20 calls), `fn_11_63b4 p s` (a == 1 sets f_2f from them), `fn_13_498e bi`, `fn_13_a6bc k`, `fn_13_ae68 lvl` (b 0x13 with the player in class 7), `report_crime msg` (types 0 and 7), `fn_14_0000 t2` (arg >= 0 not the player's class: passed to fn_14_0dd6), `fn_14_2300 u10` (never set: `g_95b6 == 4 && u10 < 2` adds 300), `fn_15_5d14 result` (demogame.sav read fails), `fn_15_5e22 n` (BitBlt source in mode 2), `fn_15_2a08 off` (cached bitmap with `be`: PatBlt width), `fn_16_0cfe s` ("WELL DONE" ends in "." or "!"), `fn_16_6afe r` (money 0), `fn_17_0600 x y` (sound pan), `fn_17_76e4 j` (race text uses `g_4ed4[j]`, meant `[0]`), `fn_17_7c2a oldtext` (the text colour restored was never saved: SetTextColor's result is dropped), `help_search_dlg_proc idx`, `fn_18_5350 sx sy`. Each value needs a decision (the stack word 1994 had there is not known).
    Worked out from the machine code so far (the rest not yet looked at):
    `fn_08_6f3c wrap` is 1 (1994 read the abs32 argument 8:29ea left in
    that slot in the world_to_screen loop before each call from 8:3688,
    nonzero unless the last point is on the view's centre row), now
    reproduced; `fn_10_80a8 r` was nonzero too (the DS play_sound saved
    there at 10:7453, just before 11:79e3), so after 20 uses the R key
    ran the copy check; the port keeps 0 so it doesn't (decided); `fn_17_7c2a oldtext` has no
    effect (every text drawn on main_dc sets its colour first);
    `help_search_dlg_proc idx` and `fn_17_76e4 j` are unknowable (what
    USER or KRNL386's GlobalLock left there); `fn_04_8d3a found` gave
    k*0x70 (an out-of-range ship index) when no racer qualifies: the
    port returns -1, so the crime is still reported as in 1994 and the
    relation change that wrote outside the tables is skipped (decided); `fn_13_498e bi`, `fn_17_0600 x y` and `fn_04_5654 r` look
    path-dependent.

## Game speed (Calibrate, frame pacing)

The game is paced by real time, not by the processor (help file, "Play
Speed": "calibrated for 36 frames/second"). Its main loop (WinMain,
2:0000) polls with PeekMessage and, whenever no message waits, runs one
idle step (2:1c08, 7:0000). The step counts idle calls (g_9144) and does
a frame when the count reaches a divisor: g_9004 outside waves, g_8f76
in waves. After each frame the divisor is rescaled (7:2206 outside
waves, the end of 7:0000's wave block in waves): every 250 ms
(GetCurrentTime) by frames counted / target when more than one frame
away from a quarter of the target, and every second by frames / target
when within 9 of it. The target is 72 frames a second outside waves (32
or the ship's own in the launch scene) and FrameRateSet in waves.

The counting is gated by the clock when MMSYSTEM's timer has a period
under 3 ms (6:12b6: timeGetDevCaps, g_912e; Windows 3.1's has 1 ms). In
waves (and in state 6 while g_952c is set and g_9530 is 1) the step
reads timeGetTime (g_2214) and compares it with the read of the last
frame's step (g_2218): with g_05c4 = 1000 / FrameRateSet rounded to the
nearest millisecond and g_05c8 = g_05c4 - 1 (6:0b3e at start-up, 10:7e1c
on Alt + and Alt -), a frame is held back while fewer than g_05c8 ms
have passed, and forced once more than g_05c4 have. State 0 (g_90f4: the
title among others) uses 13 and 14 ms. So frames are a whole number of
milliseconds apart, between g_05c8 and g_05c4 + 1 (27 to 29 at 36):
g_05c8 or g_05c4 when the divisor is reached within the window, one more
than g_05c4 when it is not. Time is not made up: the next frame counts from the
step that started this one, so a frame that takes longer than the window
is followed at once by the next and the time over is lost. [arithmetic
of 7:0000, 7:2206, 6:0b3e, 10:7e1c]

What that gives on a fast machine (the port's measurements, the same
arithmetic): at 36 the divisor starts high (GameSpeed / 28, 82 at
Calibrate 2300; the wave's first frame rescales it by the launch scene's
leftover count, 173 seen) and the per-second rescale lowers it by about
3% a second, so a wave runs at 29 ms (34.5 frames a second) for its
first 45 seconds or so, then at 28 ms (35.7; B shows "36 SET, 35
ACTUAL"); 36 exactly would take alternating 27 and 28 ms frames, which
the counting does not reach. At 4: 251 ms (3.98); at 104: mostly 9 ms,
some 11 (110); at 1200 (no limit) the divisor is 0 and every idle step
is a frame. The title runs at 13 ms (77). On Windows 3.1, GetCurrentTime
advanced in 55 ms ticks, so the 250 ms and one-second windows were 275
and 1045 ms; the frame times are set by timeGetTime alone [inferred:
MMSYSTEM's timeGetTime counted milliseconds on Windows 3.1, which is
what the game checks for; not measured on a 1994 machine].

Calibrate (15:5e22, the counting digits at start-up) is the number of
idle calls in one second times 2.3, written to the INI by 6:0a6c. It
sets the starting frame divisors (g_9004 = Calibrate / 50 above 1200,
/ 150 above 850, else 0; g_8f76 from INI GameSpeed, which defaults to
Calibrate, / 28 above 600), the thrust divisor g_9006 (Calibrate / 38,
kept within 7-10: 10 for any value from 380), and per-frame steps of some
animations, chosen for slow (below 800 or 1300) or fast machines; the
title's enhanced logo needs 800. The help file's table: above 1300 "very
fast", 800-1300, 520-800, below 520 "use LOW or MEDIUM Detail".

On a modern host the idle loop ran 10 000-25 000 times a second
(Calibrate 22717 was seen), the value is stored in a 16-bit word (it
wraps negative above 32767, about 14 000 calls a second, which would
select every slow-machine branch), the frame-divisor arithmetic
(`g_914c * g_9004` in 16 bits) overflows on still faster hosts, and the
busy loop takes a whole processor core.

**Port's choice:** PeekMessage (user.c) answers "no message" once a
millisecond, at the start of each millisecond of the clock the game
reads (calls owed after a long step are made at once, at most 50),
sleeping in between: the game sees one fixed machine whatever the host,
Calibrate is 2300 (+-20), the "very fast" class, so every speed-dependent
choice is the fast machine's: thrust divisor 10, the fast animation
steps, the enhanced title. Frames per second are what the arithmetic
above gives on that machine. [uncertain: which machine the designers had
in mind; the help file's top class]

Every use of the calibrated value (g_8ffc) outside start-up, all at
2300 in the port:

- 6:0a6c (start-up): frame divisor g_9004, thrust divisor g_9006 (10
  from 380 up), in-wave divisor g_8f76 via GameSpeed. The divisors are
  rescaled by time (g_9004 within seconds, g_8f76 over 45 seconds or
  so, see above), so only g_9006 lasts. g_9008 is derived from
  GameSpeed and then overwritten with 4.
- 15:80da: title logo pieces all at once (from 1400) or one per frame.
- 15:7cda (title logo zoom): steps 3, or 6 below 800.
- 15:7cda: logo reveal step 2 (above 900 with Detail > 1) or 4.
- 15:374c (launch, ship rise) and 15:0000 (landing):
  steps per frame for the fast class (from 1300 / 1400) or larger
  steps for slower machines.
- 15:302e: a warning text shown before the wave below 850, or below
  1600 on a display of fewer than 256 colours.
- 15:302e: after a wave, the outside-wave frame divisor is doubled
  (above 1500) or quadrupled (above 2000); it is rescaled by time
  within a second.
- 16:2144: dissolve uses one pattern below 300, four otherwise.

The slower-machine branches take bigger steps per frame because those
machines could not reach the target frame rate; at the full rate the
fast-class steps are the ones that keep the animations' speed in real
time. None of the branches touches flight physics, damage or scoring.

In-game speed controls (all kept): Alt + and Alt - change FrameRateSet
by 2 (4-104 frames a second; above 104 it becomes 1200, which turns
off the frame limit), saved to the INI and shown with B. Physics
advance a fixed amount per frame, so FrameRateSet is the game's speed:
a higher rate is a faster game, not a smoother one. Detail (INI, 1-3)
and GameSpeed (INI, overrides Calibrate for the in-wave divisor) are
the other two.

**Frame pacing in the port** (user.c). Each idle call is due at the
start of a millisecond of the platform clock (`platform_time_ns`; SDL
sleeps on a high-resolution waitable timer on Windows 10 and later,
nanosleep on Linux and Android), and GetCurrentTime and timeGetTime are
that clock's milliseconds, so the read that decides a frame is the
millisecond the arithmetic above wants: frames start a whole number of
milliseconds apart, to within the host's sleep precision, and the port
sleeps rather than spins in between. Measured on the Linux test host in
a wave at 36: 99.4% of frames start exactly 29 ms apart (sd 0.15 ms);
before, with SDL_Delay(1) loops on the millisecond clock, 28-30 ms (sd
0.83). The work of 1000 idle steps a second is the model machine's and
stays.

**Showing frames** (video.c). The game draws into the framebuffer (GDI
marks it drawn: draw.c, text.c, icon.c, the palette calls, the
CS_SAVEBITS restore). When the game next waits (an idle call, GetMessage
waiting, a loop reading the clock) what it drew is finished and is shown
at once, under a millisecond after the frame's step, unless the last
picture went out less than half a display refresh ago; then as soon as
that has passed (state 0's 77 frames a second, rates above the refresh,
no limit), so every refresh gets the newest. Before, the screen was
shown every 16 ms whatever the game did: a frame waited 0-16 ms to be
seen, and 29 ms frames were seen 16 and 32 ms apart in turn. There is
no vsync (`SDL_SetRenderVSync` 0): a present that waits for the refresh
holds up the game's one thread, and as physics go by frames every rate
above the refresh would be slowed to it. A 28 or 29 ms frame lasts 1.7
refreshes of a 60 Hz display, so frames are seen for 2 and 1 refreshes
in turn (2.5 at 90 Hz, 3.4 at 120 Hz, 4.0 at 144 Hz); that judder is the
rate's, not the pacing's, and only interpolation (not done: the frames
are the game's), a display at a multiple of the rate or a
variable-refresh display in fullscreen remove it. Compositors (the
Windows desktop in a window, Wayland, gamescope on the Steam Deck) do
not tear; a "present on vsync" option would only matter in exclusive
fullscreen, which the port does not use, and is not offered.

**The game's clock-reading waits** (user.c). The game also waits by
reading the clock in a loop, drawing in between (2:0d78's 450 ms before
the exit question, the title logo's 40 ms steps in 15:7cda, pauses of
0.4-2 s in 10:0000, 15:0000, 15:0cb0, 15:10be, 15:1328, 15:4c76,
16:0cfe, 16:6928); in 1994 the drawing was on the screen at once. After
1000 clock reads without a message call (a game step makes a few), a
read that finds the same millisecond as the last shows what was drawn
and sleeps until the next millisecond. Before, these loops took a whole
core and what they drew was seen only after them.

The test clock of `--frames`, `--keys`, `--mouse`, `--pad` and
`--shots` is apart from all this: it ticks in `win_pump` when 16 ms have
passed, as before, so scripts reach the same screens.

`--frame-stats` (video.c) logs every 5 seconds the pictures the game
finished, their rate and the time between them (median, 95th and 99th
percentile, longest) and the processor time used. A picture is what one
step of the game drew, so a frame that draws nothing is not counted
(some stretches of a wave draw every other frame), and at high rates the
redraws the game makes between frames when its divisor runs ahead of the
clock (11:1bcc, 11:0894 and 11:3396 in 7:0000) count too (about 125
pictures a second for 110 frames at 104). The game's own count is what B
shows (ACTUAL, g_059a).

Sound is mixed on SDL's audio thread at the device's pace and does not
depend on the frame pacing.

**Alternative for the user to decide:** a slower model machine (for
example 500 idle calls a second, Calibrate about 1150: the 800-1300
class) would take the medium branches (animation steps of 3 rather than 5
in the launch scene's ship rise, 15:374c; the title's logo pieces drawn
one per frame, 15:80da). Frames per second and the gameplay constants
would not change (all are above 380 and paced by time). The rate is
one constant (the idle call's period in `pace_idle`, user.c).

## RGB brushes (gdi.c)

On the 8-bit display a brush made with RGB (not PALETTERGB, which the
game uses where it wants a solid palette colour) is dithered from the 20
static colours; raster operations then work on those palette indices.
Model [inferred: the driver's colours and pattern are not known]: the
nearest static colour mixed with the static colour that brings the mix
closest, in 16 steps of an ordered dither anchored at the brush origin;
a static colour, or one no mix improves, stays solid. The stock dark gray
is a 1-pixel checkerboard (as the oracle's emulator has it); brushes the
game creates dither in 2 x 2 squares (a 4 x 4 ordered dither doubled).

What it changes: hot rocks (7:3bae). A rock hit by the gun gets a heat
level 1-9 (f_2f of its record, raised in 7:5090, 7:3bae and 7:4a38,
lowered one step every 3 seconds of GetCurrentTime through f_6a) and is
drawn with MERGECOPY (source AND brush, 8:0b76 with c != 0) through the
brush g_3b74[level], RGB(255, 114, 0) at 9 down to RGB(127, 64, 64) at
1 (10:4b2e). Before, each brush was the single nearest static colour:
red (249 = 0xf9) for levels 4-9 and dark red (1) below, so levels 1-3
left only bit 0 of each sprite index (black or dark red) and the rock
blinked red and black as it turned. Dithered, the brush is red and
yellow (0xfb) at the top levels, red with dark yellow or green lower
down, so more of the sprite's index bits survive and the rock shows the
yellows and oranges of the 1994 game, with less black. The hot rock's
source is the monochrome, pre-halftoned ROCKS sheet (g_39e8[6], 10:3a2e;
every other row a 1-pixel checkerboard), so its 1-bits show the brush
pattern through a checkerboard: with a 1-pixel dither the rock sampled
only one of the two colours on those rows, and which one depended on its
position (an orange or a plain red rock from the same level). The 2 x 2
squares give the same mix at any position. The sheet's own sparse
dither dots at the cell's bottom rows and right edge light up when hot,
in 1994 as in the port. Other RGB brushes
with MERGECOPY (green RGB(0x80, 0xff, 0), cyan RGB(0, 196, 255), ...) are
dithered the same way. Brushes on a monochrome bitmap stay solid.

## Silent fixes in the game code (`fix` entries in overrides/signatures.txt)

Memory-safety bugs of the 1994 code, fixed where the translator applies
the overrides; `src/inspace/` is unchanged.

- **Calls through a cast to another function type (9:8d18, 17:33ee).** 9:8d18 called fn_10_754a (sound at a point, mode 4) through a cast taking a POINT for its x and y words; natively the POINT went in one register, so y read 4 and the mode garbage. It is called with `g_1834.x, g_1834.y`. 17:33ee called fn_11_3fd4 (case conversion) without its mode, so it read a word of the caller's frame in 1994 (a register natively); it is passed 1 (upper case), as by every other caller. GCC's `-Wcast-function-type` showed both.
- **`c = min(2550, c += step)` (15:4a2e).** The macro evaluates `c += step` twice when c stays below 2550, so the brightness stepped twice per band in 1994; natively c was modified twice without a sequence point (undefined, `-Wsequence-point`). Written `c += step; c = 2550 < c ? 2550 : c + step;`: the same values, defined.
- **Pilot relation table (seg 13: 13:8570, 13:7ba2, 13:915c, 13:a6bc,
  13:6900, 13:ae68).** The pilot records hold a 9 x 9 table at byte 0xf6
  (the decomp's g_7092[].f_0f4); its last row is also the bytes the
  merged record (REC_15A) names f_13e[8] and f_146, so the merge kept
  f_0f6[8][9]. Row 8 was read as f_0f6[8][i], past that array: the right
  bytes, undefined C. It is read as bytes of the record,
  ((char *)&g_7090[n])[0x13e + i]: the same bytes, defined.
- **Past-the-end subscripts.** 4:7636: with all three grudge slots
  taken, the time and value went to slot 3 of `g_4fd0[k]` and
  `g_6b10[k]`, which is slot 0 of row k + 1: written
  `(&g_4fd0[k][0])[i]`, the same word. 4:79ae: with no target (sel -1)
  the relation tests (two of them; the second found by UBSan in a wave)
  read byte 0x13d of the record: read as
  `((char *)&g_7090[n])[0x13e + sel]`. Bytes the merged record keeps in
  other fields: 8:6f3c `f30[2]` (byte 0x32 of the pilot record), 16:0cfe
  `f32[6 + i]` (0x38-0x3a), 13:8570 `f_0b6[k + 10]` for k 14 (0xd0), read
  and written as bytes of the record.
- **Program name buffer (9:0278).** It builds a module name in
  `char name[12]`; a full 8.3 name such as IGRAPHIC.DLL with its 0 is 13
  bytes and ran into `ext[]` (ASan). The buffer is 13.
- **Dissolve pixel maps (7:13b2, 7:158e).** Each of the 4 dissolves at
  DS:221c marks the pixels it has drawn in an 80-byte map (640 pixels),
  but a 30x30 icon at zoom 1x has 900. The extra bits overwrote the
  record's type, idx, r, sq and count and the next record; a corrupted
  type then indexed the per-type record table out of range, which
  crashed the port when the first icon dissolved in a wave. Each
  dissolve now has its own 2 KB map. At zoom 2x the maps never
  overflowed, so play there is unchanged; at 1x a dissolve now ends after
  exactly its pixels instead of with whatever the corrupted fields said.
- **Sparkle bursts (7:5e04).** A burst's last frame (its counter 54,
  q = 6) takes its source column from `tbl[6]`, one past the six-entry
  table. In the 1994 stack frame that word is the local k (bp-10), set
  only by the sub-game's loop (4 after it), stack garbage otherwise; the
  frame drawn from the sparkle bitmap was then arbitrary. The port reads
  k as the original did, 0 where the original had garbage (found by
  AddressSanitizer in a wave).
- **Tethers (8:1e32).** Breaking a tether clears the far end's link
  through the tether record's type and index; when another routine
  (11:947a, 12:3778, 12:3498) had already released the record (type -1),
  1994 wrote through `g_1df8[-1]`, the far pointer 0000:0078 made of
  DS:1df4-1df6 (the calibration word g_1df4 and a zero): a null selector,
  a general protection fault. The port skips that write (found by
  AddressSanitizer while flying in a wave, through the rock records of
  the next item, whose link 0 pointed at tether record 0).
- **Tether forces (8:1e32)** divide by both objects' masses. In a wave
  (flying and shooting rocks) records 44-46 of the rocks (type 3) had
  mass 0 and a tether link of 0 rather than -1, so they were treated as
  tethered to object 0 of type 0, and the division faulted (found by
  AddressSanitizer). A zero mass now gives no force. Those records were
  the port's record-size bug (below): a rock shot apart becomes three
  new records (7:5090), each set up (mass 350, link -1) right after its
  block grows; with blocks sized in 0x70-byte records, growing from 49
  to 52 records zeroed bytes [49 x 0x70, 52 x 0x70), which hold most of
  native records 44, 45 and 46 (124 bytes each) with their mass (+0x44)
  and link (+0x32). 1994 does not reach this state that way;
  the check stays for any other object of mass 0.
- **Object record blocks (REC_70).** Not a 1994 bug but the native
  layout: the records hold far function pointers and are 124 bytes here,
  0x70 in 1994, yet their blocks were allocated and grown as counts of
  0x70 (6:1b62, 18:1dd0, and the GlobalReAlloc calls of 7:2768, 7:570a,
  7:5090, 9:4896, 9:22b4, 11:7c12, 12:2db6, 13:1318, 14:0000, 18:1eac,
  18:66e0). Growing with GMEM_ZEROINIT cleared from the 1994 end of the
  last record, inside the native records: summoning a ship (13:ae68 ->
  14:0000) after the ship count had shrunk cleared the function pointers
  of ship 1, and the radar (11:33cc) called a null pointer (found with
  the secret codes in a wave, AddressSanitizer and a watchpoint). The
  blocks are now sized in native records (`sizeof *g_1df8[0]`), so the
  zeroed part is exactly the 1994 one. The rocks of mass 0 and link 0 of
  the tether fix above were this.
- **The joystick's reading (DS:1e4c).** Not a 1994 bug but the native
  layout: 6:1b62 keeps the far pointer of the 8-byte block ordinal 41
  fills in a long, which held a truncated native pointer, and 11:7504
  read it through views of DS:1e4c-1e53 (the pointer and the game time
  g_1e50): with INSPACE.INI `JoyStick=1` a wave read through a wild
  pointer. g_1e4c is now a native pointer (`extern` and `fix` entries;
  its word view is a cast of the pointer, `((uint16_t *)g_1e4c)`).
- **String ids written as literals (17:3ba6, 17:4354, 17:4068, 17:4204,
  17:7614, 17:76e4).** Not a 1994 bug but the decomp's byte matching:
  the 1994 code pushed string ids 0x9e0, 0x9dc, 0x9d9, 0x9da and
  0xbcf-0xbd2 for 10:a332, which the decomp wrote as string literals
  ("n", "button", "\x03", ...) whose DGROUP offsets were those numbers.
  Natively the low word of the literal's address was taken as the id,
  so the pilot panel header, the ship status lines and the briefing
  texts of 17:4068-17:76e4 loaded no or the wrong strings. The ids are
  the 1994 immediates now (`fix` entries).
- **Empty directory paths (6:4368, 6:420a, 6:4190, 6:4748).**
  `path[lstrlen(path) - 1]` read the byte before the buffer when the path
  was empty; that byte was almost never `\`, so a `\` was appended. The
  port appends it for an empty path.
- **Globals wider natively (not 1994 bugs: the native layout).**
  - `g_6078`, the debriefing text (LPSTR, a 4-byte far pointer), was an
    8-byte view in the DGROUP image over g_607c (a RECT the panels set).
    Once the debriefing had freed it (0), setting the RECT made it
    non-zero again, so the next debriefing (9:6dec) believed its text
    was there and drew nothing: leaving a wave through the exit gate
    gave a black screen until Escape. It is a native variable now
    (`extern` entry).
  - `g_1d38`, the last key's lParam (LPARAM, pointer-sized natively),
    overwrote g_1d3c, the start-up time that the screen saver's "any
    key quits after 4 s" and the demo's 10 s wait read; it is a 32-bit
    view now, as in 1994 (`extern` entry).
  - The 1994 runtime's `struct _find_t`, `stat` and `utimbuf` live in
    DGROUP (g_3948, g_922e/924c/926a, g_3c10) but were native-sized (48,
    48 and 16 bytes for 44, 30 and 8): every `_dos_findfirst/next`
    with a 12-character name wrote into g_3974[0] (the object surface
    0's DC held before its bitmap), and the copy-check stat of 10:80dc (the
    unregistered order dialogs) wrote over g_9288-g_9299. win16api.h
    declares them packed to 2 with 32-bit times (tools/port_merge.py,
    `DOS_STRUCTS`).
- **Command Mode question (10:a96c).** Its text overflowed the 200-byte
  buffer it was joined in: harmless in the 1994 frame, garbled natively;
  the buffer is 400 bytes ("Message boxes").
- **Indexes past a DGROUP table (UBSan).** The image views had an outer
  length (the decomp's, or the gap to the next global), and 1994 indexes
  past it: 9:484c reads g_09bc[0..11] over the strings at 09d6/09ee (its
  12 entries), g_57a8[7] (an 8th ship) ends inside g_58bc, 7:5090 reads
  g_9406[30] (DS:9442), 8:5df2, 12:0000 and 12:274a read g_2f4c[-1]
  (DS:2efc, in g_2f04), 13:6716 writes g_7090[-1].f_156 (DS:708c,
  unused), 15:482e and 15:4a2e use 4 points of the 3-point g_3c8c.
  The bytes are the DGROUP image's, as in 1994; only the C was undefined.
  The views now have no outer length (tools/port_merge.py, `unbounded`).
- **Motion trails (8:0764, 11:4e0a)** run their column to g_0594 - 1 = 6
  in rows of 6 words, so column 6 is the next row's first word (row 1:
  the next table's), in 1994 as here. Written as a row pointer
  (`(&x1[i][0])[b]`), the same bytes.
- **Pilot rivalries (9:2828)**: a ship without a pilot record (fd6 -1)
  wrote f3c[-1], which is f38[3], and the next loop overwrites f38[3]; the
  port skips that write.
- **New ship (14:1430)** reads bytes 0xa4-0xa5 of the ship type record,
  which the decomp wrote as f_06c[0x20 + i] of its view at +0x18 and the
  merge as f_84[0x20 + i] of a 15-byte field; it is a byte view of the
  record at 0xa4 now.
- **Debris drift (6:7c14)** shifts longs by a per-debris count, 32 for
  some: the 1994 runtime's __aFlshr (5:0346) shifts one bit at a time and
  leaves only the sign; natively a shift by 32 is undefined (x86 shifts by
  0, so that debris doubled its speed each step). The port calls
  `msc_lshr` (crt.c), the runtime's rule.
- **Misaligned views (UBSan).** 1994 data is packed (words at odd
  offsets, longs at offsets of 2): the DGROUP views, VIEW/VIEWP and
  LO16/HI16 read it through `T_u`, T with byte alignment
  (`__attribute__((aligned(1)))` typedefs in game.h, tools/port_merge.py),
  so the compiler never assumes an alignment the data lacks (GCC, MinGW,
  clang; on x86 and arm64 the same loads as before). Fields of the packed
  records were already known unaligned. Inline struct views (13:3748's
  pair at DS:9e41, odd; UBSan when the ambulance picks you up) are
  spelled `struct __attribute__((packed))` when their fields lie back to
  back (tools/port_translate.py `view_cast`).

## Far pointers and save files

- **Function pointers in `REC_70`.** The far function pointers at +5e/+62/+66 make `REC_70` 124 bytes natively instead of 0x70. Any code that sizes these blocks as 0x70, copies them as raw bytes, or reads them from a file must be checked. Every other record type is pointer-free, so its native layout equals the original.
- **Save files** (GAMES\<name>.SAV, RETIRED\<name>.DED and .DON, the
  6:885c writer; 6:930a reads .SAV, 10:1b13 (the Restore dialog),
  15:5d14, 15:52e4, 17:7c2a, 17:8270 and 6:8776 read the first record,
  6:6576 and 6:7042 its first 0x26 bytes). A file is three blocks, each
  written and read whole with `_lwrite`/`_lread` (6:9e66, 14:4006) in
  **GlobalSize** bytes: the 0x1a9-byte summary (REC_SAVE: signature,
  pilot, date, score, wave, counts, ...; 6:8eea fills it) as 0x1c0
  bytes; the pilot records `g_6e24`, (g_931a + 1) of 0x7c (REC_7C) rounded
  up to 32; for .SAV only, the directory records `g_69f4`, g_94a4 of
  0x297 (REC_297) rounded up to 32. The rounding is Windows 3.1's: global
  blocks come in 32-byte units and GlobalSize answers the rounded size
  (the 1994 RETIRED\LASTGAME.DED is 0x1c0 + 0x100 bytes for 0x1a9 +
  2 x 0x7c; ISPACE.DLL's room header has the same rule). The port's
  GlobalSize rounds the same way (kernel.c) and memory a block gains is
  zeroed, so the padding is zero as in a block made with GMEM_ZEROINIT.
  The records are pointer-free and packed, their native layout is the
  1994 one (little-endian, checked: sizeof 0x1a9, 0x7c, 0x297), so the
  game's own code writes and reads them unchanged; before the GlobalSize
  rounding the port wrote the blocks back to back (0x1a9 + 0x7c + 0x297
  bytes), which 1994 reads misaligned. Race times (<RacePath><track>.rac, 6:8dfe/6:8b90) are
  0x42-byte records sized by count, not GlobalSize. Checked with the
  1994 .DED: its blocks restored in a .SAV show its score 51200,
  wave 2, 3 min 41 s and 8 icons in the Restore dialog and the game; a
  port save, restored and saved again, differs only in what the played
  wave changed.
- **Pointers are plain C pointers.** `far`/`huge` are parser markers
  that the merge drops; a far pointer kept in a long is a pointer where
  the code uses it as one (overrides: g_1e4c, g_6078, the name
  arguments of ordinals 2, 12 and 17 and their thunks 10:6fec, 10:73a6,
  10:7328). The translator drops a call argument's cast between pointer
  and integer that the parameter does not need (`(long)name` for a
  pointer parameter, `(char *)0x4a0` for an int string id: `pointer/
  integer cast dropped` in translate-notes), reads a far pointer's slot
  through another pointer type as a cast (`pointer slot cast`), and a
  long the decomp also saw as a far pointer as the long (`pointer view
  of a long`: REC_70 +6a, cleared by 10:0000 as `f_6a = 0`; the
  8-byte pointer view wrote past the record). `LoadCursor(NULL, ...)`
  (6 sites; HINSTANCE is a 16-bit handle) takes 0 through `fix` entries.
- **`huge` and `_lread`/`_lwrite` sizes.** `huge` is dropped. The 0x7fff-byte chunking in fn_06_9e66 is harmless natively.
- **Runtime types that differ natively.** `time()`, `stat()` and `utime()` use the host's runtime types. The original's `time_t` was 32 bits; check any place that stores these values in 32-bit globals.

## INSPACE.INI on the first start (port/src/win/profile.c)

- **1994.** INSPACE.INI lived in the Windows directory (bare name to
  the profile calls; the port's C:\WINDOWS is the game folder).  The
  installer, BACKUP.EXE ("IS Installer"; unpacked seg 2 0x10f0-0x12b4,
  0x2b3c-0x2be9, 0x340d-0x362a), wrote [Inner Space] SoundFX, VoiceFX,
  Music =1 per part installed; LocalPath and Path (the install folder,
  default C:\SPACE\), ShipPath, SndPath, RacePath (folder + subfolder
  from INSTALL.INI [Dirs] on the master disk), Games, Dead; ThePlayer
  from the personalize dialog; Detail 0-3 from a one-second CPU loop
  (>0x55730 rounds: 3); Full (Full Screen, the default radio: 1);
  Complex (difficulty radio 0x8e-0x92, default 0x90: 2; Braking=0 only
  for Gentle and Easier); FrameRateSet 20/36/54/72 (default 36).  No
  Language or MainShip [inferred: Language came from INSTALL.INI].
  Without the INI, 6:06d8 runs GRMSETUP.EXE if present (none ships),
  else shows "Some game settings are missing" and writes the paths,
  Dead, Games, Language=ENG, MainShip=TRANSFORMER, ThePlayer=your name;
  Complex then defaults to 0 (Gentle) in 6:11ec.
- **Port.** With no [Inner Space] Path (no INSPACE.INI, or the disks'
  own INSPACE.INI, which the installer filled in), win_init writes the
  installer's defaults first (profile_first_start, one table) for every
  key not already there, Language and MainShip as 6:06d8 writes them,
  plus commented [Port] examples.  An INI with a Path is never changed;
  its missing keys take the game's defaults, none of which breaks the
  port.  Before that, install.c does the rest of the installer's work for
  the disks' files (README "Settings").

## ISPACE.DLL (port/src/win/ispace*.c)

Native versions of the DLL's routines, written from its disassembly
(ISPACE.DLL unpacked with tools/optl_unpack.py).

- **Palette manager signature.** Ordinal 4 takes seven words, the mode
  last. Most callers pass words 5-6 as one long, seg10's `FP7I` casts pass
  seven ints, so `g_fp_3c50` is declared with seven ints
  (`port/overrides/signatures.txt`) and the translator splits the longs
  (high word first: the pointer is pascal). 10:6ea0 passes an unsigned,
  zero-extended to a long in 1994: a `call` override passes `0, a`.
  Translator fixes for this: `call` overrides can name a function-pointer
  global, pascal is read from a pointer's declaration, and a constant long
  split for a pascal callee gives `hi, lo` (it gave a broken argument list).
- **Colour sets.** 5:5846 fills two tables of colour ramps (18 sets of ten
  and of five colours) at every mode 0; the port has the result as
  constant tables. Set 12 ("the image's own colours") is written only by
  an image-loader branch not ported yet; it will then need to be state.
- **DLL bugs, fixed silently (memory safety):**
  - A palette handle that is not one of the manager's (or 0, which finds a
    free slot) indexes the slot tables at slot 3 (DS:1cd6 + 6 is the colour
    table at DS:1cdc; mode 1 writes the kind over the ALPHABET handle) or
    works on an unallocated slot. The port ignores the call.
  - 5:61b2 (colour set into the palette) reads an uninitialised local as
    the colour set for set ids other than 3 and 5-13 (the game passes only
    those). The port loads no colours for them.
  - 5:4378 restores an uninitialised palette handle when the slot has no
    palette; ordinal 1 returns an uninitialised handle for image id 0;
    ordinal 6 sizes the mask from an uninitialised BITMAP when GetObject
    fails. The port uses 0 / gives no bitmap.
  - Image data is checked against the resource size (the DLL trusts it).
- **Quirks kept:**
  - Mode 6 returns -1 both when no entry is free and when a near colour
    (all channels within 3) is already there; it does not return that
    entry. Entries 10 and 245 are never given out.
  - Mode 1 with n = -1000 (white) and the black fills change only the DLL's
    copy; the screen palette changes at the next mode 3 (or mode 4, 5, 7).
  - 5:61b2 and mode 1 store a colour set's range as byte offsets, mode 1
    counted from the palette header, 5:61b2 from the first entry (one entry
    apart).
- **Uncertain:** `CreateDIBitmap` with DIB_RGB_COLORS takes the nearest
  entry of the DC's logical palette (squared RGB distance, first one on a
  tie). Windows 3.1's exact metric and tie rule are not verified; images
  loaded in mode 3 (all 16-colour game images so far) depend on it.
- **Ordinal 36 (10:2e1a, 2x / mirrored blit).** Used by fn_10_9962 when
  BadVideo is set (the default) for exact 2x stretches and negative sizes.
  It copies the source rectangle, makes a doubled and/or mirrored copy
  through an 8-bit DIB (5:0062, 5:0106; GetDIBits and back is the identity
  on palette indices, so the port works on the indices) and blits it. The
  palette it selects is slot DS:1f92's, which ordinal 10's dialogs
  (10:42c6) set; slot 0 before any.
  - **Quirk kept:** a copy both doubled and mirrored horizontally is one
    column off (each pixel's right half lands one column right, column 0
    stays black, the last column spills into the row padding or the next
    row). Nothing seen so far draws one.
  - **Fixed silently:** a source width of 0 (divide by zero in the DLL)
    draws nothing; the spill past the last row goes into a spare row.
- **Images with VGA colours (6:7fc8).** An image whose colour 15 is not
  black (red counts only for id -2) has its colours in the VGA's order:
  5:26a2 gives it the game's 16 colours (DS:1ea8), and ordinal 1 then
  renumbers its pixels into the game's order under a new 4-bit header
  (5:22e6) before making the bitmap. Of the game's images only 76 (room
  105's texture) is one. The DLL also counts the pixels by hue into
  DS:1670/1672, which nothing reads; its search for the largest count
  compares the counts with the index found so far [sic]. Ordinals 2, 12
  and 17 have the same call (6:0200, 7:13b8, 6:563b), not ported (they
  log; none of their images has VGA colours). Checked with the oracle
  (rooms.txt: image 76 with five colour-set and softening arguments,
  room 105).
- **Image loader mode 0 (5:26a2).** Mode 0 puts the image's colours in
  the palette: colours 0-9 as a ramp of 28 entries from 185 (three steps
  from each colour to the next), 10-14 as 17 entries from 213 (four
  steps); a fixed palette (mode 0's fourth word 1) would use entries
  10/83 and 8/7 steps, recolouring (DS:1ea4) one step each from entries
  170/180, both groups always. A group whose colour set is the image's own (12)
  gets its ramp only when its colours get darker one after the other
  (DS:1eaa, DS:1eac, read by ordinal 12). Sets 4 and -1 put colours 1-15
  in one after the other from entry 230. Mode 1 and the 16-colour palette
  of the image (DS:1178, DS:1eae, 5:39f6, 5:3a68) are not modelled; no
  ported routine reads them. Ordinal 1 reaches mode 0 for
  recolouring (c < -100: the dialogs' ship pictures, 5:0000, checked
  against the DLL with the oracle), id -2 and id 0x28a (not used so
  far, not checked).
- **Ordinal 12 (6:00c4, 7:12d8; ispace_smooth.c).** The title's logo and
  the "Enhance" ship pictures (seg15b). The image (16 colours, colour 15
  the background) is loaded with mode 0 and drawn at twice its size,
  each pixel a 2x2 block, colours 0-9 and 10-14 as two groups:
  - Each group has ramps of palette entries (7:4ee8, ranges at DS:1108
    and DS:1ca4). A colour set other than 12, or a ramp the loader made
    (DS:1eaa/1eac), gives one ramp over the group's area; set 12 gives one
    ramp per run of colours of the same hue (5:66ea), filled from that
    hue's colour set (ids 3-13 map to sets as in 5:61b2).
  - Per colour a lightness: 6:7f52, three Newton steps of the square
    root of the mean square of red x 3/4, green, blue x 5/8 (palette
    entries: blue x 1/2), started from the mean. ispace_lum and
    ispace_lum_image.
  - Pass 2 (colours 0-9) and 3 (10-14) draw each block at half its
    colour's lightness (3/4 with the mode word 1) into their own plane,
    add a quarter (or half) at corners touching the other group and a
    quarter into the facing cells of neighbouring blocks of the same
    group; a code plane keeps the block's ramp and group. Each plane is
    blurred into a final plane (3/4 of the cell plus 1/16 of each
    diagonal neighbour, or of the cell itself where that is 20 or
    less), corners where two blocks of the other group meet are cut
    (taking that group's neighbouring cell), and each cell gets the
    entry of its ramp nearest its lightness (5:6b72), entry 245 when
    darker than the ramp, 0 when unlit.
  - The result (2n x 2n for an n x n image) is stretched to the asked
    size with COLORONCOLOR; negative sizes are multiples of the image
    height.
  - **Verified** against the DLL's own code run under Unicorn
    (`tools/dll_oracle`, a test tool, not part of the port; its
    `smooth.txt` keeps 21 of these calls): the game's ISPACE calls up to
    the title replayed on the emulated DLL, then ordinal 12 compared
    pixel for pixel and palette entry for entry: the title call, and 107
    more (every 16-colour image of IGRAPHIC.DLL and ISPACE.DLL with random
    colour sets and both shading modes) in one sequence. All identical
    except the two noted below. 5:66ea was compared for all 2^24
    colours.
  - **Quirks kept:** columns run up to the image's height, not its width
    (the images used are square); the mode word only lightens with 1
    (its switch sets the corner shift 3 for mode 1, then falls through to
    2); the corner cut looks at the diagonal block on the other side
    (below-left for the top-left corner); codes of taken cells wrap as
    bytes; colour set 0xff in either word returns 0 (6:00c4).
  - **Fixed silently (memory safety):** an image taller than wide is
    read past its pixels by the DLL (the port reads that as background;
    images 200 and 260 differ from the DLL in their top rows); a ramp
    index outside the tables (possible only after wrapped codes, never
    seen) gives entry 0; a ramp whose ends are equally light (the DLL
    divides by zero) starts its search at its last entry; set ids 14-99
    (an uninitialised word in 7:4ee8) give no ramp; palettes that are
    not the manager's and images that are not 4-bit give no bitmap.
  - DS:1ccc, the angles of ordinal 2's last surface, makes the bitmap
    that many times wider again unless c is 0 (checked with the oracle,
    surfaces.txt). The ramp tables (DS:1108, DS:1ca4) are shared with
    ordinal 2.
  - **Not modelled:** DS:1e80-1e84 (per-palette colour sets, written
    only), the per-row callback 9:360a (DS:21aa/2222/1738, set by the sound
    ordinals, which are stubs); 5:6f58 (colour set to id), whose results
    7:12d8 stores but never reads.

## ISPACE.DLL rooms (ordinal 32; port/src/win/ispace_room.c, ispace_shape.c)

Ordinal 32 (8:0000) draws a room of IGRAPHIC.DLL (resource type 6600:
100 the desk, 105 inside the computer, 110 and 115 pentagram halls, 120)
into a new bitmap and returns the rectangles the game draws into (the
monitor's screen, the tower, ...). The format and the view are described
in ispace_room.h.

- **Loading (8:5b76).** The DLL copies the header (0x6c bytes) into a
  block and the rest of the resource from GlobalSize of that block on:
  Windows gives 0x80, and the rooms are laid out for it (objects start at
  0x80). The object count comes from the rounded size of the second
  block (the slack is zero; it reads as an empty object of type 0).
- **Layout (8:0a36).** Passes over the objects until one places none: an
  object is placed once its parent (and a line's second reference) is.
  Positions and sizes are thousandths of what their mode names (the
  parent's extent, the room's width, or the parent's words from its size
  on: mode 4 reads the parent's first position mode [sic]); modes 6 and
  up are screen units turned into world units at the object's depth. Then
  each colour ramp of the header becomes palette entries (5:3dee, from
  the first black entry found by 5:4292) and the palette goes to the
  screen (5:4378).
- **Drawing (8:15ec).** In the room's order (8:1b66 sets the identity
  order; its sort, 8:1c14, is never reached): boxes (8:28de: lid or
  bottom, the side facing the middle, then the front; vents (8:28de
  side loops), slots, a black screen inset, textures METAL and image 76,
  text and the "HIGH VOLTAGE" sign, the monitor and tower fronts as the
  game's rectangles), lines (8:5470, 8:5632), upright cylinders (8:3874,
  with the batteries' "+"), flat points (type 4, 8:50ec), discs (type 5,
  8:4206: lying on the floor, w across and w deep; the far half of the
  rim drawn only where it runs right to left, the near half where it
  runs left to right, then the lid in rows from the back with wedges
  along the rim, when seen from above). Faces are
  filled in bands with wedges along slanted edges (8:1fe6); every band is
  shaded by the floor's distance below the horizon (8:27f0 picks the
  ramp's entry).
- **System information (8:5c86).** The desk's computer can show the
  display and sound drivers (SYSTEM.INI, CONTROL.INI), the network card
  (PROTOCOL.INI, NETWORK.INF), the processor; objects can depend on a
  386 coprocessor, a 486, a wave device or stereo. The port's answers:
  no INI files (defaults "Video Card", "Sound Card", no network), a 486
  with a coprocessor (GetWinFlags), one stereo wave device. Room 100
  shows none of it.
- **Verified** against the DLL with the oracle (tools/dll_oracle,
  rooms.txt): the one ordinal 32 call the game makes up to the
  navigation window (room 100 at 640x480, captured from a run), room 120,
  room 100 with other vanishing points, lifts and sizes, rooms 105 (its
  texture image 76), 110 and 115 (discs) at three sizes and vanishing
  points: bitmaps, palettes and rectangles identical.
- **Not ported:** rooms in the caller's memory (id -1, unused by the
  game); the paths for displays of fewer than 256 colours.
- **Quirks kept:** a box size of mode 0 is the parent's width on all
  three axes; object 2 is lifted (word 14) only when its rectangle byte
  is -20; the 12th and 13th words set the vanishing point's y and x (the
  game's thunk calls them x and y); textures other than 100 and 120 use
  an uninitialised bitmap (none here: 0).
- **Fixed silently (memory safety, divide faults):** a zero divisor (a
  divide fault in the DLL) gives 0; parent indexes outside the room and
  modes outside 0-10 are not followed (the DLL reads outside the object
  table); a box's text with an id of 0 or 1 is empty (the DLL draws an
  uninitialised buffer); cylinders and points without a colour ramp
  (the DLL reads before its ramp tables) and kinds of text not 1-3 (an
  uninitialised font size) are not drawn; header bytes past 0x6c read 0;
  a disc whose step across (w / its screen half-width) or back to front
  (w / its screen height) is 0 has no side or no lid (the DLL loops for
  ever, or faults on a half-width of 0).
- **Uncertain (GDI, not checked by the oracle, which draws as the port
  does):** lines are drawn with pens 2 pixels wide (draw.c's wide pens,
  see "GDI"); the wedges along slanted edges are PatBlts of negative
  width, which the port fills from x + w + 1 to x; the text of room 105
  goes through text.c.
- **Rectangles block.** The DLL grows the game's locked block
  (GlobalReAlloc) and writes the rectangles through the new pointer; the
  game keeps its old pointer (in Win16 the selector stays). kernel.c
  keeps a block's address when it grows within its slack, which covers
  the five rectangles of room 100.

## ISPACE.DLL panel helpers (ordinals 33-35; port/src/win/ispace_panel.c)

- **Ordinal 33 (8:037a):** text in the ALPHABET bitmap (18x20 glyphs:
  letters, digits from glyph 35, `/ ( ) : ! ? , . - % \`), each glyph
  stretched to the asked size and ANDed with a solid brush of the colour
  (MERGECOPY); space and `_` are black, other characters are skipped.
  The game's thunk passed the string as a long; `fn_10_94c4` and
  `g_fp_3c74` now take a `char *` (port/overrides/signatures.txt).
- **Ordinal 34 (8:05ac):** a box: kind 0 black with a grey shadow, 1 and
  2 light grey raised (2 with a grey bottom edge), 3 sunken. Other kinds
  leave the DLL's brush unset: the port draws nothing.
- **Ordinal 35 (8:0768):** a gauge: sunken frame, black empty part,
  green full part with yellow and dark green edges.
- **Verified** with the oracle (panel.txt): all identical.

## GDI (port/src/win/draw.c)

- **Stretch modes.** Shrinking merges the source pixels that fall on one
  destination pixel as `SetStretchBltMode` says: BLACKONWHITE (the
  default) ANDs them, WHITEONBLACK ORs them, COLORONCOLOR keeps the
  first. Before, every shrink kept the first. The game sets WHITEONBLACK
  for the half-size monochrome rock images (10:2086, 18:1069/1089) that
  a hit rock's flash draws with MERGECOPY; their art is a fine dither,
  so keeping the first pixel left several small rocks' flash as a few
  dots. In a wave those 18 blits are the only shrinks in a merging mode.
- **Blits within one bitmap** read the source as it was before the blit,
  however source and destination overlap, as Windows' BitBlt does. A
  burning icon in a wave (7:477e, then 7:4d86 each frame) melts by
  copying narrow columns of its pane a row or two down onto themselves,
  in the icon sheet and in its five burning frames. Drawn row by row
  from the top, each copied row was copied again, so every column
  touched became the black border above the pane, and within a second
  the icon (and the panel's target picture of it) was a few red stripes.
  The oracle's stand-in (tools/dll_oracle/emu.py) reads the same way.
  [uncertain: whether Windows 3.1's StretchBlt did so too for an
  overlapping stretch, as 7:3a42's shrinking icon has.]
  Fire shows only on an icon hit by a fire blob (g_9328 with f_44 120,
  7:4a38 or 7:1590): 7:477e sets g_57a8[n].f_02 = 2 and builds five
  frames (the icon below its top 12 rows, ANDed with ordinal 6's mask
  of IGRAPHIC bitmap 230 and ORed with it); 7:309c then draws the icon
  from that strip. A hot rock (type 3, f_2f > 4) touching an icon only
  sets g_57a8[n].f_00 = 80 (7:4cc0-4cef): it melts in the icon sheet
  with the burning sound and no fire, as in 1994. Checked in the port
  by calling 7:477e from gdb in a C:\SPACE wave: flames on the icon.
- **Wide pens.** A pen of width w > 1 puts a w x w square, from w / 2
  left of and above each point, at every point of the line, the end
  point included (Windows 3.1 drew wide pens as polygons with round
  ends, which reach past the end point). The rooms' lines (8:5632) and
  the game's 2-pixel lines (seg11, seg15, seg15b; seg18's is 3) use
  them; before, every line was 1 pixel wide. The oracle's stand-in
  draws the same. [uncertain: the exact pixels of Windows 3.1's wide
  lines (which side of a 2-pixel line the second pixel falls on, the
  shape of the ends).]

## Text (port/src/win/text.c)

- **Fonts.** Liberation Sans for Arial (and every other face, including
  "Small Fonts" and the stock font), Liberation Serif for Times New Roman;
  bold for weights above 550 (the game asks for 0, 500, 520, 600, 730 and
  800; Windows picks the nearer of the regular and bold faces), italic from
  the italic file. The stock font (height 0) is drawn 16 pixels high
  [uncertain].
- **Raster faces.** Windows 3.1 had no TrueType Helv, MS Sans Serif or
  System: they were bitmap fonts of fixed sizes, and the dialog templates'
  "Helv 8" (WIN.INI FontSubstitutes: MS Sans Serif) and the captions'
  System font got their metrics. text.c keeps a table of those sizes on
  VGA (cell, ascent, internal leading, average width: MS Sans Serif 13/11/2/5,
  16/13/3/7, 20/16/4/8; System 16/13/3/7, bold), the size picked as GDI
  did (the largest whose cell, or em for a negative height, is not above
  the request, else the smallest); the glyphs are Liberation Sans at the
  size's em (cell less leading) on the size's baseline. System's from
  VGASYS.FNT of the Windows 3.1 SDK (MSVC 1.5 BIN); MS Sans Serif's from
  Wine's metric-compatible MS Sans Serif (fonts/ms_sans_serif.sfd), whose
  13-pixel size agrees with the Helv 8 of HELVB.FON (the same widths but
  for 3 of 52 letters; its height is the EGA one). A regular size asked
  for bold is emboldened as GDI did it ("expanding the spacing of each
  character and overstriking", TEXTMETRIC tmOverhang): each advance one
  pixel wider, the glyph ORed with itself a pixel to the right, average
  and maximum widths + 1, tmOverhang 1. Not modelled: Small Fonts (also
  raster in Windows 3.1: the game's 7-pixel text, seg09a), the stock
  font as System.
- **Metrics** follow Windows' TrueType rules: a positive height is the cell
  (win ascent + descent scaled to it), a negative one the em; a width
  scales the font from its own average width at that height, rounded as
  tmAveCharWidth reports it, to the one asked for (width / natural width,
  as Wine's freetype.c does: `aveWidth / tmAveCharWidth`). Arial 14x6 (the
  ISPACE.DLL dialogs' font) is therefore Arial 14 unscaled (natural
  width 5.53, rounded 6); scaling from the unrounded 5.53 made it 8.5%
  wider and cut 13 of the 59 texts of the DLL's dialogs that fit their
  controls this way ("Louder", "Slower", "Play Detail:", "Skip
  Sequences:", "Keep Sounds in Memory (faster loading)" 219 of 227
  pixels ...). The average width is the old OS/2
  definition (weighted a-z and space): Liberation's own xAvgCharWidth is
  computed over all glyphs (1187 units against Arial's 904); the weighted
  one gives 904 for Sans, 980 for Sans Bold (Arial Bold: 983). Advances are
  the hinted ones, whole pixels (Windows took Arial's from its hdmx
  table; Liberation has none, so FreeType's hinted widths stand in); `GetTextExtent` and drawing use the same ones. No
  kerning (Windows 3.1 had none).
- **Glyphs** come from FreeType 2.13.3 (third_party/freetype) as Windows
  3.1's TrueType rasteriser drew them: each size on its own FT_Size at
  the scale above, which FreeType (like Windows) rounds to integer pixels
  per em on each axis (Arial 12x4 of the desk monitor, seg15b: 9 x 11
  ppem); the outline hinted by the font's bytecode (Liberation 2.1.5
  carries fpgm/prep/cvt hints) with the v35 interpreter for a monochrome
  target (FT_LOAD_TARGET_MONO; the subpixel-era v40 one is not built),
  and scan-converted one bit per pixel by FreeType's raster module with
  the font's dropout control (Arial's prep turns SCANCTRL on at these
  sizes). The earlier unhinted rendering (stb_truetype, centre sampling
  with hand-written dropout control) gave uneven stems and letter widths
  at these sizes; with hinted advances the desk monitor's text is about
  a pixel wider per letter and wraps earlier.
- **Uncertain, not pixel-exact:** Liberation's hints are not Arial's, so
  glyph shapes and some advances may still differ by a pixel from the
  original. tmFirstChar/LastChar/DefaultChar are guesses (the game
  reads only tmHeight and tmExternalLeading).

## Windows, input and dialogs (port/src/win/user.c, input.c, dialog.c, controls.c)

- **Dialogs keep what they cover.** The dialog class has CS_SAVEBITS:
  while a dialog is shown the screen under it is kept, and when it goes
  it is put back instead of being repainted (drawing under a shown
  dialog is clipped, so the copy stays right; a dialog that moves loses
  it). Without this, the area of the New Game dialog was erased black by
  the next WM_PAINT after the desk was drawn (the game does not repaint
  the desk) [uncertain: when Windows 3.1 discards saved bits].
- **Windows.** Top-level windows stack in the order they are made (a
  dialog above the game window); a window DC does not draw where a
  visible popup above its window lies, so the game drawing on timers
  while a dialog is up does not cover it. A window DC of a window not
  shown (or with a parent not shown) draws nothing, as in Windows: the
  Restore Game dialog draws its ship preview before it is shown and
  centred, which left a copy of the ship on the game window. Children are clipped to their
  parents and repainted where their parent is (no WS_CLIPCHILDREN). What
  a window uncovers when it goes away or moves is repainted (erased with
  the class brush first), as in Windows. Showing the game window
  activates it and gives it the focus (WM_SETFOCUS), as in Windows.
- **Keyboard.** US layout. Alt makes WM_SYSKEYDOWN/WM_SYSCHAR, so the
  game's Alt accelerators (MainAccel: Alt-X exit, Alt-G, ...) arrive as in
  Windows; Alt-X opens the exit question (ordinal 10 mode 5).
- **Dialog units.** Windows 3.1 made a template's DS_SETFONT font bold
  (KB Q74737: "the controls will use a bold version of that font"; the
  Win32 DS_3DLOOK later asked for the non-bold one); its base units are
  the average width of the 52 letters A-Z a-z, (extent / 26 + 1) / 2, and
  tmHeight; units to pixels rounded (MulDiv). Helv 8 bold (MS Sans Serif
  13 pixels emboldened: 323 + 52 pixels for the 52 letters) gives 7 x 13;
  the port's Liberation stand-in gives the same (386). The regular font
  (6 x 13) or tmAveCharWidth (5 or 6) do not fit the game's dialogs,
  which place DLL windows in pixels among controls in dialog units: at
  7 x 13 the Joystick dialog's 160 x 160 test area (40, 88) is centred
  under the status text (10-227) with 7 pixels to the status text above
  and to the first button row below, and clears Calibrate (240) and
  4 Buttons (219, 229); the Save Game combo box (65-205) clears GAME:
  (56) and Save (219); the Restore Game preview (4-100) clears the
  details (107); the New Game TEAM text ends at the preview (242).
  At 6 x 12 (the port's before) or 6 x 13 each of these overlapped.
- **Dialog look** (Windows 3.1 default colours, theme Win31; sizes partly
  [uncertain]): Frame 4 pixels, caption 19 (title in the System font,
  above). Static text is DrawText's DT_WORDBREAK: whole words per line,
  left, centred or right; a word wider than the control stays whole and
  is clipped (SS_RIGHT: on the left). Push buttons with a 1-pixel
  highlight and 2-pixel shadow, combo box field the font height + 6 with
  a 17-pixel arrow button, drop-down list of whole items with a scroll
  bar when they do not fit (arrow buttons, a square thumb; clicks on it
  scroll a line or a page, the thumb is not dragged). The focus rectangle
  inverts every other pixel (those whose coordinates add up to an even
  number [uncertain: the phase of Windows' gray pattern]). Stock
  DKGRAY_BRUSH is a checkerboard of black and dark gray (entry 248), as
  an 8-bit display dithers RGB(64, 64, 64) [uncertain: which colour is at
  the origin]; it is the general RGB brush dither (see "RGB brushes").
  Not modelled: list
  scroll bars elsewhere. At 14 pixels some glyphs lose
  detail (the colon's upper dot), see "Text".
- **Edit controls** (edit.c): single-line ones are edited as in Windows
  3.1: caret one pixel wide [uncertain] and a line high, inverted,
  blinking every 530 ms; selection with Shift and the arrows, Home, End,
  or the mouse, shown only while focused; typing replaces it; Delete,
  Backspace; EM_GETSEL/EM_SETSEL/EM_LIMITTEXT (default 30000, and the
  window text's 255); EN_UPDATE, EN_CHANGE, EN_MAXTEXT (with a beep),
  EN_SETFOCUS, EN_KILLFOCUS; scrolled sideways one character at a time
  to keep the caret in view [uncertain: Windows scrolls further], also
  without ES_AUTOHSCROLL. The dialog selects all of an edit's text when
  it gives it the focus (Tab, mnemonic, first control). Text starts at
  (1, 1) inside the border. No clipboard, undo, double-click word
  selection or multi-line editing (multi-line ones only show their
  text). The caret is drawn only while the edit is shown (a dialog
  gives the focus in WM_INITDIALOG, before it is shown and centred; the
  caret drawn then stayed on the screen where the dialog had been); an
  edit no longer shown takes its caret as gone with the screen under it
  instead of inverting there again (the blink timer or the loss of focus
  while its dialog goes could leave a line on what the dialog had
  covered). Tabs go to the default stops, every 8 average character
  widths from the line's start (the Plus Pack text's tab after "Death
  Heads" was a box), through TabbedTextOut and GetTabbedTextExtent
  (text.c; the game itself calls neither).
- **Combo boxes with an edit field** (CBS_DROPDOWN, the Save Game
  dialog's): the field is an Edit child with id 1001 (Windows' id) that
  keeps the combo box's text (WM_SETTEXT/GetWindowText of the combo box,
  EN_CHANGE copied back, CBN_EDITCHANGE); picking an item (list, Up,
  Down, CB_SETCURSEL) puts its text there, all selected; CB_LIMITTEXT
  limits it; the combo box gives it the focus; Up, Down, F4, Alt+Up,
  Alt+Down and every key while the list is open go to the combo box.
  IsDialogMessage takes messages for a control's children (the field) as
  the control's. While the list is open the field keeps its editing
  keys; Page Up/Down, Return and Escape go to the list, and the list's
  highlight follows the typing (the first item starting with the text;
  the selection changes only when an item is taken). Theme Win31 draws
  the field's frame and the arrow button's apart, 1 pixel of dialog
  between (Theme.combo_gap; Modern -1: one shared line), drops the list
  under the field only [uncertain], and opens it only from the button.
- **Combo box lists** (both kinds): as high as the height given less the
  field's, in whole items, however few items there are, as in Windows
  3.1 (the game sizes the Save and Restore Game lists to their items
  itself); the arrow button shows pressed (Win31: glyph moved 1 pixel)
  while the mouse holds it. Closing sends CBN_SELCHANGE (when the item
  changed), CBN_SELENDOK or CBN_SELENDCANCEL, then CBN_CLOSEUP (all in
  Windows 3.1's WINDOWS.H); the game reads only CBN_SELCHANGE, and the
  Joystick dialog's re-read of CB_GETCURSEL on any code is unchanged by
  them. A combo box destroyed while open closes its list silently.
  CBS_SIMPLE is not modelled (no template or CreateWindow of the game's
  uses it; 32 CBS_DROPDOWNLIST, one CBS_DROPDOWN).
- **Uncertain:** CB_FINDSTRING with an empty string finds item 0 (the
  Restore Game dialog relies on it while INI Restore is unset; the Save
  Game dialog then shows the first saved game).
- **Messages with pointers** (CB_ADDSTRING, LB_GETTEXT, WM_DRAWITEM, ...)
  carry native pointers in the pointer-sized lParam ("How it works").
  The native DLL code calls `combo_*` (user.h) directly; WM_SETTEXT is
  sent after SetWindowText has stored the text.

## Message boxes (port/src/win/msgbox.c)

- **Before:** MessageBox only logged and answered No to yes/no boxes, so
  F12's Command Mode question (10:a96c) could never be answered Yes and
  warnings (shop: "You have the maximum number of weapons already",
  the copy-limit notes of 16:68d6, the DLL's New Game and Save Game
  notes, resource alerts) were never seen.
- **Now:** a modal dialog (dialog.c's modal loop, from a template made
  in memory: `dialog_box_indirect`, DialogBoxIndirectParam) with the
  text word-wrapped in the System font as static controls wrap it, at
  most 400 pixels wide, and the type's buttons ("OK", "Cancel",
  "&Abort", "&Retry", "&Ignore", "&Yes", "&No"), the MB_DEFBUTTONn one
  default; centred on the screen; MessageBeep with the icon type.
  Escape answers Cancel when there is a Cancel button, OK in an OK box,
  nothing otherwise (Windows' rule). Still logged, for headless runs.
- **Approximate [inferred]:** margins, button size (10 x 1.5 System
  characters) and the 400-pixel text width are not Windows 3.1's
  measured values. The icon (MB_ICONHAND, QUESTION, EXCLAMATION,
  ASTERISK) is 32x32 at the top left, the text beside it, drawn by the
  theme (theme.c) from shapes and small letter maps of the port's own:
  Win31 a red stop sign with a white rim and "STOP", a white disc with a
  black "?" or "!" or a blue "i" [uncertain: Windows 3.1's pixels];
  Modern a red disc with a white cross, a navy disc with a white "?" or
  "i", a yellow triangle with a black "!". Windows 3.1's pictures are
  in its USER.EXE; the user's data has only the programs' own icons
  (INSPACE.EXE, FACTORY.EXE, BACKUP.EXE, ISPACE.DLL's three program
  icons).
- **Command Mode question (10:a96c), fixed silently:** its four strings
  (0xb22-0xb25, about 260 characters) are joined in the 200-byte `b1`.
  In 1994 the overflow ran into the unused `b0` above it (b1 at
  bp-0x196, b0 up to bp-6) and the box read right; natively it ran into
  `b2` and the text came out cut and repeated. `b1` is 400 bytes in the
  port (`fix` entry).

## Menus and scroll bars (port/src/win/menu.c, scrollbar.c)

- **What the game has.** MENU resources of ENG_LANG.DLL (read at run
  time): 101 (the menu bar: Game, Ship Cmds, Defenders, Watch, Help), 102
  (the same with Strategy, when DS:9134 is set), 110 (Ship Factory's,
  unused by INSPACE.EXE) and POPUPMENU (Options Menu, Game Options.., Exit
  Game), the right-button menu in a wave (2:134c, TrackPopupMenu).
  System menus: IS_ICON (7:6184) and IS_SMART (13:613a) append "1/2x
  Scale" (0xf0, ModifyMenu checks it); the main window appends "&Main
  Menus" (0x60, the menu bar on/off) when it is restored to a window
  (2:0d78 SC_RESTORE, after a double click toggles full screen, 2:1046).
  2:170e grays menu items by position after game-state changes. The game
  handles none of WM_INITMENU, WM_INITMENUPOPUP, WM_MENUSELECT; menu and
  accelerator commands arrive as WM_COMMAND (2:13b2) and WM_SYSCOMMAND
  (2:0d78). One scroll bar: the radar zoom (11:3790, `scrollbar` child
  200, range 100-500, position 600 - DS:0a6c), whose WM_VSCROLL 11:7798
  handles: SB_LINEUP/DOWN 20 steps, SB_TOP/BOTTOM, SB_THUMBTRACK and
  SB_THUMBPOSITION; page clicks do nothing. Created only when DS:094e is
  0.
- **INI `Menu`.** Both reads (6:0000, 6:0a6c) default to 0 and 6:033e
  writes the current state back at exit, so a first run has no menu bar,
  as the port's default is. The help file: "Turn on Game Menu ... Press
  the 'Display..' button on the Game Settings dialog" (ordinal 10 mode 0,
  App Menu in Display Options) or, windowed, the system menu's Main Menus.
- **The menu bar** is the main window's id (GWW_ID), as in Windows: the
  game turns it on and off with SetWindowWord + DrawMenuBar, which works
  out the client area again (18 pixels less, WM_SIZE; the game lays out
  again). A full-screen (WS_POPUP) window shows a bar too.
- **Menu loop** (modal, as Windows 3.1's): the game's idle loop stops
  while a menu is open (timers and painting go on). Mouse: a title opens
  its popup (clicking it again closes the menu), moving over titles with
  a popup open switches popups, release on an enabled item chooses it,
  a click outside ends the menu. Keyboard: Alt or F10 tapped alone (no
  other key between press and release; tracked in input.c as Windows
  tracks it at its input queue) selects the first title, Alt+letter opens
  the title with that mnemonic, Alt+Space the system menu; arrows, Enter,
  Esc (first closes the popup, then the menu), letters, Alt/F10 released
  end it. Grayed items can be selected, not chosen. Commands are posted
  after the loop: WM_COMMAND (id, 0), WM_SYSCOMMAND (id, mouse position
  or 0). A key whose key-down ends the menu (Esc, Enter, a mnemonic)
  has its key-up taken as well (input.c drops it, or takes it out of the
  queue when it is already there), as Windows 3.1's menu loop did
  [as reported; not checked against Windows 3.1 here]: the game acts on
  key-ups, and before this Esc on the right-button menu in a wave went
  on to the game window and asked to leave the wave.
- **System menu**: Windows 3.1's (Restore, Move, Size, Minimize,
  Maximize, Close Alt+F4, Switch To... Ctrl+Esc), a copy per window with
  WS_SYSMENU made by GetSystemMenu; Restore gray unless the window is
  minimized or maximized, Size/Minimize/Maximize gray without
  WS_THICKFRAME/MINIMIZEBOX/MAXIMIZEBOX or in that state, Move gray when
  maximized. DefWindowProc:
  - **Move** (SC_MOVE; a caption drag is SC_MOVE + HTCAPTION, as in
    Windows): Windows 3.1's outline drag (full-window drag came with
    Windows 95), an inverted halftone frame 4 pixels wide; mouse until the
    button is released; from the menu, the cursor on the caption's middle,
    arrow keys 8 pixels, Enter or a click to place, Esc to cancel. Then
    WM_MOVE. The uncovered desktop is painted black, as the screen is
    before the first window.
  - **Minimize** sets WS_MINIMIZE (IsIconic), minimises the host window
    and sends WM_SIZE SIZE_MINIMIZED (32x32, the icon) [the icon is not
    drawn]. Minimising the host window posts WM_SYSCOMMAND SC_MINIMIZE to
    the application's main window (the owner of the active window), and
    showing it again SC_RESTORE, as opening the icon did; seg02 pauses on
    SC_MINIMIZE (2:0d78) and resumes when not iconic (2:11f8).
  - **Maximize** saves the window's place, sets WS_MAXIMIZE (IsZoomed) and
    gives it WM_GETMINMAXINFO's ptMaxSize at ptMaxPosition, within the
    tracking sizes, then WM_SIZE SIZE_MAXIMIZED. The windowed main window
    handles SC_MAXIMIZE itself first (2:0d78: full screen when g_001e).
  - **Restore** undoes either, WM_SIZE SIZE_RESTORED.
  - Size and Switch To still log and do nothing.
- **Look** [uncertain: sizes from Windows 3.1's metrics as far as known,
  the rest approximated]: System font (Liberation Sans Bold, as in
  captions); bar 18 pixels (SM_CYMENU) with a black line under it, titles
  6 pixels each side; popups with a black border, items 18 high, a 14
  pixel check mark column and right margin, separators 8 high with a
  line in the middle, accelerator texts in a column 14 pixels after the
  widest text; no drop shadow; selection in the highlight colours, gray
  text for grayed items. System menu box 18 pixels (SM_CXSIZE), a bar
  like a space bar, inverted while its menu is selected. Popups drop from
  the bar's bottom line (the caption's for the system menu) and are kept
  on the screen; they keep what they cover (CS_SAVEBITS) and are not
  activated.
- **Scroll bar** controls, vertical (the radar zoom) and horizontal (the
  Game Settings dialogs; the same geometry across): arrows as long as
  SM_CYVSCROLL (17, at most half the bar) and the
  thumb as long [uncertain: Windows 3.1 may scale both for a 14-pixel
  wide bar], thumb top = arrow + (pos - min) * (length - 2 arrows -
  thumb) / (max - min), rounded. A click is tracked in a loop of its own
  until release (the game waits, as under Windows 3.1): arrows and page
  areas send their code at once, again after 200 ms and every 50 ms
  while held and under the mouse [uncertain: Windows 3.1's delays];
  the thumb follows the mouse (SB_THUMBTRACK when the position changes,
  SB_THUMBPOSITION at release); SB_ENDSCROLL last. A held page area is
  inverted [uncertain]. The shaft is the parent's WM_CTLCOLOR
  (CTLCOLOR_SCROLLBAR) brush, COLOR_SCROLLBAR by default. Not modelled:
  the thumb snapping back when the mouse goes far from the bar, keyboard
  (the game's bar has no WS_TABSTOP, so it never has the focus).
- **Scroll bar keyboard and focus:** a bar with WS_TABSTOP (the dialogs')
  takes the focus when clicked or tabbed to, and while it has it the
  thumb blinks (inverted every 530 ms) [uncertain: how Windows 3.1 showed
  a focused bar]; arrows send SB_LINEUP/DOWN, Page Up/Down SB_PAGEUP/DOWN,
  Home SB_TOP, End SB_BOTTOM, each key-up SB_ENDSCROLL (WM_GETDLGCODE:
  DLGC_WANTARROWS). GetScrollPos and GetScrollRange are there for the
  oracle (the game uses neither).
- **Frames and activation** (user.c). Sizing borders (WS_THICKFRAME:
  IS_NAV, IS_ICON, IS_SMART, IS_WATCH, the windowed main window) are 4
  pixels (SM_CXFRAME [inferred: border width 3 plus 1]) in the border
  colour, with black marks across them 21 pixels in from each corner
  [uncertain]; captions are drawn in the inactive colours (white, black
  text) when the window is not the active one, and repainted when
  activation changes (WM_NCACTIVATE). ShowWindow of a window already
  shown repaints nothing, as in Windows: a wave's start (9:60bc; races
  9:5cca, which have no panel or frame: 11:2120) calls ShowWindow(main_window, SW_SHOW),
  and when it invalidated the window the erase that followed blacked out
  the circuit-board frame and the panel 11:0afe had just drawn (they
  came back only on a later 11:0afe, e.g. after the ambulance). ShowWindow with SW_SHOW or
  SW_SHOWNORMAL activates a top-level window, and when the active window
  is destroyed or hidden its owner (else the topmost other window) is
  activated, as in Windows; dialogs are now the active window while
  shown, which the game expects (2:11f8 excludes them from its pause
  test). Sizable and overlapped windows are kept within the tracking
  sizes their WM_GETMINMAXINFO gives when made, moved or sized
  (DefWindowProc's WM_WINDOWPOSCHANGING in Windows): IS_ICON and
  IS_SMART size themselves this way (their height from the number of
  pilots, half size with 1/2x Scale); the Navigation window is at least
  560x350; the windowed main window at least 600x400 in a wave, and
  otherwise fixed at its current size [uncertain: at creation its
  handler reads GetWindowRect of a window not yet made, 640x480 in the
  port]. Defaults: minimum 100x28 (SM_CXMINTRACK, SM_CYMINTRACK
  [uncertain]), maximum the screen plus the borders.
- **The dark-blue patch** at the top right of waves (x 592-640) was the
  IS_ICON pilot-icon window (INI `IconWnd`, default 1; `IconLeft`
  defaults to the screen width - 48, so 2 pixels are off the screen as
  in the original) drawn with an active caption, no system menu box, a
  1-pixel border and 50x150 instead of its own size. It is now drawn as
  Windows drew it: inactive (white) caption with the system menu box,
  sizing border, sized for its pilots.
- **Non-client mouse input.** Clicks and moves outside a window's
  client area (no capture) are WM_NCxxx messages with the hit-test code
  and screen coordinates, as in Windows; DefWindowProc opens menus for
  HTMENU and HTSYSMENU (SC_MOUSEMENU). Before, such clicks reached the
  window procedures as client messages with negative coordinates.
- **Game code, noted, not changed:** 2:0d78's case 0x60 (Main Menus)
  returns no value [sic]; the caller passes WM_SYSCOMMAND 0x60 to
  DefWindowProc when the leftover value is nonzero, which ignores it, so
  either way nothing more happens.

## ISPACE.DLL dialogs (port/src/win/ispace_dlg.c)

- **Ordinal 10 (9:145e)** keeps some of its words for the dialogs by mode
  and runs 10:42c6, which picks the palette slot (DS:1f92), makes the
  dialog fonts (9:29c0: Arial 14x6, regular and weight 730) and runs the
  mode's dialog from ENG_LANG.DLL. Ported: mode 1's Restore Game dialog
  (template 267; 10:0ec2 with 10:1438, 10:1a38, 10:1a80 and 10:1b13 for
  a game's details, 10:1d36) and New Game dialog (template 321, or 589 "New Demo" for mode
  4; 10:0f26 with 10:1e7c, 10:250c, 10:2978), their LevClass preview
  window (10:4250, 10:309c, 10:2c68, 10:2aac, 10:2d3c), the ship tables
  (10:3f70, 10:406a, freed by 10:4168), 10:602a (fonts for the
  controls), modes 5/7, the exit question (template 244; 10:103c,
  10:109a), and mode 3 with every mode not listed in 10:42c6 (2, 6, 8,
  9, 11, 12 and 14 have their own), the Save Game dialog (template 167;
  10:0dc0, 10:0b0e, 10:0e0e), mode 6's New Ship Body (template 286;
  10:0f9c, 10:173c, 10:2862) and modes 12 and 14, Registration Benefits
  and Plus Pack (templates 799, 1872; 10:5f96, 10:3af6). The language DLL handle (DS:0690, which ordinal 7's 9:0174
  loads) is loaded on first use.
- **Flow:** ESC on the title runs mode 1. OK with " NEW GAME" writes INI
  `Restore= NEW GAME` and ends with 1; then the New Game dialog. Cancel
  ends with 0; a saved game writes Restore, MainShip (its ship's name)
  and ThePlayer (its pilot) and ends with 2, and the game loads it
  (6:930a). Modes 2, 8, 9 and 11 log "not ported" and answer 0 (below:
  none is reached in the registered game); mode 0 is Game Settings
  (below).
- **Which game paths reach the other modes** (INSPACE.EXE's 10:82a2 is
  the only caller with a mode; its callers pass 1, 4, 5, 6, 7, 8, 11,
  12, 14 and -100, which is mode 6 owned by the ambulance dialog):
  - 6, New Ship Body: the ambulance (seg16 16:1741) when the ship it
    picks up has lost its body (DS:9e5b 0), and its Ambulance Options
    dialog (template 194) when an option with BODY in its name is added.
    Normal play: ported.
  - 12, Registration Benefits: leaving (SC_CLOSE, Exit) while 10:885e's
    copy state DS:920c is 0 or 1 (unregistered, trial days). Only with
    `[Port] CopyCheck=1` and files that fail the check (the user's do).
    Ported; its Order.. ends with 1 and the game then asks for mode 8.
  - 14, Plus Pack: leaving with DS:920c -1 or 3 and DS:11aa 0, every
    13th time (INI PlusCount). DS:11aa is ordinal 24 mode 10's answer
    (the registered name in INSPACE.EXE 5000/143), 1 with the user's
    INSPACE.EXE (" - "), so never with these files (the title says
    "Plus Edition"). Ported (cheap: 10:5f96 again); Order Form runs
    WinExec("NOTEPAD <Path>ORDER.TXT"): the port opens the file with the
    host's viewer (a file URL); without it (the user's data has none) it
    logs that Notepad would report it missing and returns 33, a success,
    as Notepad started. Other programs give 2 (not found), logged.
  - 8, Order Inner Space Now! (template 693, 10:0664) then Important
    Information (988, 10:124a): 'R' on the desk and Order.. of mode 12,
    both only while DS:920c is 0 or 1 (unregistered). 10:0664 takes a
    registration number that unlocks the copy (about 1200 bytes of
    code); not ported.
  - 11, Important Information alone: Esc on the desk while DS:920c is 2
    (a 35-day state from SYSTEM.INI [386Enh] 32BitSP) and INI Accept is
    not 42. Not ported.
  - 2, Demo Options (template 432, 10:3346) and 9 (10:5b24): no caller.
    Mode 9 is reached only through 10:82a2(10), which nothing calls;
    mode 2 is never passed (perhaps the screen saver's or Ship Factory's,
    neither part of the port).
- **New Ship Body** (mode 6, 10:0f9c): the ships that may be played
  (as New Game lists them), MainShip picked (TRANSFORMER, written back,
  when not allowed), shown in a preview at (4, 8) with mode 2's ramps
  (slot 2); the Cost field says "6.0 ICONS" (a constant). OK writes
  MainShip (the limited version only TRANSFORMER: message 2326-2327, the
  dialog stays) and ends with 1; the game reads it back. Not played by a
  person (DS:2134 0, the game's flow_interactive), the dialog posts OK to
  itself and OK waits 1.5 s. Checked with the oracle
  (tools/dll_oracle/newbody.txt, 16 calls agree). DS:01aa starts 1 in
  the DLL's data (the port's did 0); no ported mode reads it before
  setting it.
- **Long texts** (edit.c, user.h): a window's text now holds 4095
  characters (it held 255; the Benefits and Plus Pack texts are 1136 bytes,
  the licence of template 988 2816), and a multi-line edit ends its
  lines at CR LF without drawing them (it drew the CR as a glyph).
- **Registration Benefits / Plus Pack** (10:5f96): sounds 0x6e and 0x51,
  the game's icon, the language DLL's text 5000/330 (mode 12) or
  5000/138 into the edit field, focus on Exit. Exit ends with 0, Order..
  with 1 (mode 14: Notepad, the dialog stays). Checked with the oracle
  (benefits.txt, 5 calls; only the text of DS:1f90 0, the mode is set
  by 10:42c6, which the oracle cannot run).
- **A saved game's details** (10:1b13, picking it in Restore Game):
  GAMES\<item>.sav's first record, read in GlobalSize(0x1a9) = 0x1c0
  bytes (a shorter file: a beep and nothing shown): its ship (+0x22; 0
  when past MASTER.SHP, 1 when not allowed, 10:611c) shown in the preview
  with the halves of +0x170 blackened, the pilot (+4), the ship's name,
  the score (+0x1e) and the summary of INSPACE.EXE's export 13 (10:a118,
  through GetProcAddress(0, 13): module 0 is the program's own
  [inferred]).
- **Save Game** (mode 3, 10:0dc0): the game asks with it on Save (menu,
  Alt+S: 10:8568 with 0 in a wave, 2 between waves) and on Save & Exit
  of the exit questions (10:8568 with 1, -1, 3; there only when INI
  SavePrompt is set (default 1) or Restore is empty or " NEW GAME"),
  then saves under INI Restore (6:99b6 or 6:885c). The DLL adds the
  combo box (CBS_DROPDOWN | CBS_SORT, 0x8c x 0x1e pixels at (0x41, 0xa))
  listing GAMES\*.SAV but LASTGAME (the game's own save after each wave
  and at the end), as high as the items, picks the game INI Restore
  begins with, limits the name to 8 characters. Save takes the text up
  to its first space; empty or LASTGAME clears it and the dialog stays,
  else INI Restore = the name and the dialog ends with 1; Cancel with 0.
  Checked against the DLL with the oracle (tools/dll_oracle/savegame.txt,
  14 calls agree).
  - **Quirk kept:** Esc does nothing (Cancel is id 333), as in Restore
    Game; "lastgame" in lower case is taken (lstrcmp sees the case) and
    saves over LASTGAME.SAV.
- **New Game dialog** (10:1e7c): zoom levels (strings 2230-2232, INI
  SetSize, default 1, picks item 2 - SetSize); the ships of MASTER.SHP
  with a name, not of type 7 and allowed (10:611c, below), sorted; the
  drives C-Z that `_chdrive` accepts, as "C: LABEL" (volume label, or
  "Unknown_HD"; INI Drive, default C, picks one); play modes ACTION and
  COMMAND (strings 2275, 2276; INI PlayMode); the pilot (INI ThePlayer,
  default "AutoPilot"); the ship of INI MainShip (default EAGLE), which
  becomes TRANSFORMER, written back, when it is of type 7 or not
  allowed, and is always TRANSFORMER in the limited version (word v0 of
  ordinal 10, DS:01aa: the game passes 1 when unregistered, 3 for its
  other mode); the team of the ship's type (INI [Teams] Team<type + 1>,
  empty here). Picking a ship shows it and its team (10:2978).
  - OK (10:250c): in the limited version any ship but TRANSFORMER gets
    message 2326-2327 and the dialog stays. Otherwise INI MainShip,
    Drive (the item's first letter), Size and SetSize (2 - item),
    ThePlayer (the edit's first 19 characters), PlayMode; with COMMAND,
    sound effects 0x6e and 0x2c (9:298c; no sound yet) and, while INI
    StratAsk is 0 or 10, question 2850-2853: No keeps the dialog, Yes
    writes StratAsk + 1. Mode 4's dialog writes only MainShip and Drive.
    The dialog ends with 1 (OK) or 0 (Cancel).
  - The preview (10:2aac, 5:0000): the body's image (MASTER.BOD +0x21,
    or the file +0x23 when negative) with the ship's colour sets (+7,
    +8) put in the palette as one-step ramps from entry 170 (colours
    0-9) and 180 (10-14) (ordinal 1 recolouring, 5:26a2 mode 0; modes
    1 and 2 of 5:0000 shift them by 60 and -12 bytes), drawn at twice its
    height in the middle of the 96-pixel window (10:2d3c: ordinal 36 when
    BadVideo is set, as here, else StretchBlt). Verified against the DLL
    with the oracle (tools/dll_oracle/ships.py): every ship of MASTER.SHP
    in mode 0 and some in modes 1 and 2, bitmaps and palettes identical.
  - **Quirk kept:** Esc does nothing in the Restore and New Game
    dialogs: their Cancel buttons are id 333, not IDCANCEL, which Esc
    sends. Alt+C (the button's mnemonic) cancels.
  - The TEAM text (a static 96 units wide) ends where the preview
    window starts (x 242 at 7 units a character).
- **Registration (10:611c, ordinal 24 = 10:48d2, ispace_reg.c).** The
  dialog offers all ships only to a registered copy; the game asks
  ordinal 24 the same (10:885e, 10:946a). Ported modes: 21 (a CD in the
  drive of WIN.INI CDDrive: the port has no CD drive, so 1), 2 (10:4f9c:
  the key, resource 5500/110 of <LocalPath>\INSPACE.EXE, against the
  serial number of its disk (10:4440, int 21h 440Dh through DPMI: none
  in the port, 0, as when the call fails), else WIN.INI [windows] PDev
  less SYSTEM.INI [386Enh] vidsp against key % 653 + 654 (10:51b6)), 10
  (10:4c68: the registered name, resource 5000/143, xor "*2-"). With the
  user's files the key is 0x1234 and nothing sets PDev, so the copy is
  unregistered: the title says "limited inner space" and counts the
  demo days, the New Game dialog forces TRANSFORMER and leaves out the
  ships whose bodies are images 178, 310, 320, 400, 440, 450, 520, 550,
  560, 590, 600, 604, 605, 710, 720, 730, 750, 890, 900, 930 and 950.
  This is the original's behaviour with these files. The port runs it
  only with the setting `[Port] CopyCheck=1` (port/README.md); by default
  mode 2 answers 0, a registered copy, so nothing has to be put in the
  Windows folder (Android users have none). Mode 10 still reads the
  name (" - " in the user's INSPACE.EXE). With the check on, WIN.INI
  (game folder) [windows] PDev=743 makes this copy registered, as the
  original on Windows NT [inferred: what the installer writes there]. The flag is cached in
  DS:01ac, which palette mode 0 also writes (a palette handle) when its
  second word is set; the game never sets it.
- **Not modelled:** the date of mode 15 is stored but not used yet;
  LocalPath and ShipPath are read from the INI when used (the DLL reads
  LocalPath once, in 10:4b1c).
- **DLL bugs, fixed silently (memory safety):**
  - 10:3f70/10:406a: when reading MASTER.BOD/SHP fails the DLL frees the
    block but keeps its pointer (10:4168 frees it again) and leaves the
    file open; the port drops the data and closes the file.
  - 10:1438 cuts ".SAV" by writing before the name if it is shorter than
    4 characters (impossible for *.SAV matches); the port stops there.
  - 10:1b13 keeps the block it allocated when the saved game cannot be
    opened (a leak); a ship index below 0 in the file makes it read before
    MASTER.SHP (the port shows no ship and an empty name); so does a
    missing MASTER.SHP (no ships: index 0).
  - 10:42c6 uses slot 3 (DS:1cd6 + 6, inside the colour table) when the
    palette passed is not one of the manager's; the port uses no palette
    (ordinal 36: slot 0).
  - Ordinal 10 modes 10 and 13 return whatever AX holds; the port 0.
  - 10:3f70/10:406a allocate the ship tables again for every ship
    dialog opened (a dialog still open keeps its copy, leaked); the port
    frees the old tables first.
  - A ship whose body index is outside MASTER.BOD makes the DLL read
    past the table; the port shows no picture and lets it be played. A
    failed read leaves no ships (the DLL keeps the count).
  - 10:2d3c divides by the source width when the destination is
    mirrored; a width of 0 takes the StretchBlt path.
  - 10:250c builds its messages in fixed buffers (150 and 250 bytes)
    with lstrcat; the port bounds them (the shipped strings fit).
  - 10:250c writes the drive's first letter from an uninitialised buffer
    when the drive list is empty; the port writes an empty Drive (the
    port always lists C).
- **Quirk kept:** a ship file's length is divided as its low word,
  sign-extended (files of 32 KB or more give no records).

## Game Settings (ordinal 10 mode 0; port/src/win/ispace_options.c)

- **Opened** by the game's 10:7f18 (sound 0x6e, music paused, the dialog
  with the speed words DS:8ffa/8ffc, then 6:0b3e reads the INI again and
  the music goes on) from WM_COMMAND 0x68 (menu Game, Options..) and 0xc0
  (Alt+G, accelerator MAINACCEL; the right-button menu's Game Options..;
  WM_SYSCOMMAND 0xc0), whenever the game window takes commands (title,
  desk, briefing, waves). 9:1546 refuses a second one (string 0x8ac),
  plays sounds 0x6e and 0x13 and runs template 100 with ordinal 11.
- **Template 100** (9:15cc): Audio.., Master Volume (bar 0-100: DS:069e,
  the effects and music volume at once through 9:0a9e; a line or page
  is 1, letting go plays sound 0x23), the sound system (strings
  0x8b9-0x8bc up to what the device allows), Display.., Quickload,
  Play Detail, Zoom (INI Size), Enhanced Graphics, Ship Auto Braking,
  Difficulty (INI Complex), Play Speed (bar 0-1000 for FrameRateSet:
  4-36 frames/sec over 0-500, 36-106 over 500-1000, 1000 and past 104
  "Full Out" (1200); a line or page is 50, Home is Full Out and End the
  slowest [sic: SB_TOP and SB_BOTTOM]; Normal Speed is 500), Joystick..,
  Help, the language (0x905), the program's version and date (INSPACE.EXE
  strings 0xa7, 0xe9, 0x708, 0x25f), the sound libraries (NONE when not
  loaded, "Compressed" when the library has a string 0x90a, else the
  template's Normal), the program's icon. OK writes Complex, Braking,
  Enhance, SoundVolume, SoundSystem, Quick, Detail, Size, SetSize and
  FrameRateSet and, for a new sound system, runs 9:22ca again; OK or
  Cancel then starts the last music piece when music was turned on (in
  Audio Options) or sound turned on. Ordinal 10's sixth word 1 (DS:2136;
  the game passes 0) grays the detail options.
- **Display Options** (template 666, 9:2bf8): Enhanced Brightness
  (Bright), App Menu (Menu: the menu bar), Game Border (Border),
  Animated Ship Watches (ShipAnim), Always Ask for Save Name
  (SavePrompt), Skip Sequences (QuickIntro, strings 0x96a-0x96c); OK
  writes them, the game applies them when the main dialog ends.
- **Audio Options** (template 999, 9:2f30): Sound FX, Voice Effects,
  Music Soundtrack, Effects vs. Music (FXMusic, at once), Mix Channels
  (1-8: WAVEMIX.DLL is there, as the port's always is; else only 1),
  Stereo Effect (0x96d-0x970), Keep Sounds in Memory (not PurgeSound),
  Swap left/right. OK writes them and 9:331a frees the sound DLLs turned
  off, loads those turned on and, for a new channel count with sound on,
  frees and loads both, reopens the mixer (9:04e0 restarting) and loads
  the sounds again. Controls the device cannot use are grayed.
- **Help** runs WinHelp on <SndPath><Language>_HELP.HLP, contexts 15 and
  0x20 (missing: see "Help"). **Joystick..** runs the Joystick dialog
  (template 975, 9:40da; "Joystick" below).
- **Checked against the DLL** with the oracle (tools/dll_oracle/options.txt):
  the three dialog procedures called with WM_INITDIALOG, every scroll code
  on each bar, the user's checks and picks, OK and Cancel, the grayed
  detail options, channel changes: every control's text, state, items,
  selection and scroll position, the focus and INSPACE.INI after each of
  132 calls agree.
- **Quirks kept:** any scroll bar message in Audio Options moves the
  effects/music bar; the bars remember the last position they showed
  (DS:0d00-0d04, kept between openings), so a bar moved to that old
  position again is not redrawn (its thumb springs back where it was
  drawn last); a new sound system other than none does not open the
  mixer until the next ordinal 7 mode 0 (wave start); Display and Audio
  Options give no control the focus at first.
- **Fixed silently:** 9:1fae's Cancel reads an uninitialised local as
  the previous sound system (deciding whether sound was turned on); the
  port takes the current one (nothing turned on). 9:1f38 builds the
  version from uninitialised buffers when INSPACE.EXE lacks the strings;
  the port's are empty. 9:03d8 (a sound DLL freed while SND_FX.DLL has
  other users) left sounds pointing into the freed library for
  sndPlaySound; the port lets those of that library go too.
- **Controls added for it** (controls.c, scrollbar.c, dialog.c, user.c):
  check boxes (BS_CHECKBOX, BS_AUTOCHECKBOX: a 13-pixel square with a
  cross, the text 4 pixels after it, the focus rectangle around the text,
  a double frame while pressed [uncertain: Windows 3.1's bitmaps];
  BM_GETCHECK/SETCHECK, CheckDlgButton, IsDlgButtonChecked; a mnemonic
  clicks it), icon statics (SS_ICON, STM_SETICON, the icon at the top
  left; the template's own icon resource is not loaded: ENG_LANG.DLL has
  none), horizontal scroll bars (above), WM_NCHITTEST for children
  (group boxes answer HTTRANSPARENT, so the buttons inside them get the
  mouse, as in Windows; before, clicks on Audio.. and Display.. went to
  the group box), and a dropped-down combo box takes every key
  (DLGC_WANTMESSAGE: Enter picks the item instead of pressing OK).

## Joystick (ISPACE.DLL ordinal 41, the Joystick dialog; port/src/win/ispace_joy.c, pad.c, port/src/platform/platform_pad.c)

- **No MMSYSTEM joystick.** Neither INSPACE.EXE nor ISPACE.DLL imports
  joyGetPos, joyGetDevCaps, joyGetNumDevs, joySetCapture or
  joySetThreshold (their relocations: MMSYSTEM 2, 202, 211, 212, 401,
  402, 415, 416, 604, 607, 701 only), and no module asks for them by
  name. The main window procedure (2:0224) takes MM_JOY1MOVE (0x3a0),
  MM_JOY1BUTTONDOWN (0x3b5) and MM_JOY1BUTTONUP (0x3b7) like key
  messages, but without joySetCapture none ever came; the port sends
  none and has no joy* API.
- **The game port.** 9:3ffe reads joystick A on port 0x201 itself, with
  interrupts off: the buttons (bits 4-7, low while held: A's two, then
  B's two as buttons 3 and 4), then it fires the one-shots (`out`) and
  counts reads while the x and y bits stay high, in longs starting at
  -1 (steps DS:1a00-1a06, all 1); a count reaching 0x30000 means
  nothing is there (0). The port does not time anything: pad.c gives
  the counts from the controller's left stick, 0-1023 (the stick's
  0-65535 shifted by 6 [port's choice: about what a 486's loop counted;
  uncertain]); buttons 3 and 4 (X, Y) only with "4 Buttons" ticked,
  as a two-button stick had none there.
- **Ordinal 41 (9:3e8a)** (n, far pointer to 8 bytes): n above 1 gives
  0xa5; nothing answering, a MessageBeep and 0xa7; else x and y as
  count * 771 / 1000 + 14, the four buttons as bytes 0/1, and 0. Once
  calibrated (DS:2294 = 3, which 9:22ca sets whenever it reads the
  settings) each axis goes through the INI's corners: below JMinX gives
  0, else (v - JMinX) * (0xffff / JRangeX), at most 0xffff (signed long
  arithmetic, 3:0130 and 3:00fe). n picks nothing: joystick A is read.
- **INI keys.** `JoyStick` (on; the game's g_8ff4, 6:0b3e, and the DLL's
  DS:228e, 9:22ca), `4Btns`, `JMinX`, `JMinY`, `JRangeX`, `JRangeY`
  (9:22ca), `JBtn0`-`JBtn3` (each button's action, default its number;
  the game's g_1dcc, 6:0b3e). The Joystick dialog writes them all on OK.
- **The game** (only with JoyStick set): the frame step (7:0000) and the
  sub-game's (16:64fa) call 11:72b2 every 50 ms of game time, which
  reads ordinal 41 into DS:1e4c unless the ship's f_0e2 is set and, on
  0xa7, turns the joystick off until the INI is read again (a pulled
  cable; the port's unplugged controller too); then 11:7504 every frame:
  - Buttons (11:7588): action 0 Fire Gun (g_1042, as Shift or Space in
    11:4db0) and 3 Turbo Thrust (g_103e, as Ctrl in 11:63b4) while held;
    on a press 1 Fire Weapon (WM_KEYUP Return), 2 Change Weapon
    (WM_KEYDOWN Tab), 4 Call Ambulance (WM_KEYDOWN H), 5 New Ship
    Target (WM_KEYDOWN R), 6 Cloak/Shield (WM_KEYUP Caps Lock), posted
    to the game window.
  - The stick: x and y / 0x3444 (at most 4) pick a cell of the 5 x 5
    table DS:1018: the outer ring is a heading 0-15 (0 up, clockwise),
    the middle 3 x 3 nothing (-1): a dead zone of three fifths of each
    axis. 11:7650 turns the ship towards the heading (g_1044/g_1046 as
    Left/Right in 11:592a, the shorter way round) and, once it faces
    it, thrusts (g_1040 as Up in 11:5ab6); not on autopilot (g_9134).
    So the stick points where to fly; there is no proportional control.
- **The Joystick dialog** (template 975, 9:40da; DS:2296 its window):
  Joystick Enabled reads the joystick (unchecked again when nothing
  answers) and enables Calibrate, Buttons 1-2 and their actions, 4
  Buttons, and with it Buttons 3-4; the state text (strings 0x95f-0x964
  by DS:2294: -1 no joystick, 0 needs calibrating, 1 upper left, 2 lower
  right, 3 calibrated, 4 disabled). Calibrate (9:4213) disables itself
  and OK and asks for the upper left corner. A timer (SetTimer on the
  NotifyClass window, 50 ms; its WM_TIMER runs 9:4d02) reads the
  joystick and draws the LevClass test area (160 x 160 at 40, 88;
  9:48f8): while calibrating the upper left corner so far (JMin, and
  DS:1a14 the most it reached) and then the lower right one (JRange =
  the reading less JMin, unsigned, at least 1) as text; calibrated, a
  white cross where the stick points and the buttons shown pressed
  (BM_SETSTATE), a newly pressed one playing sound 0x6e and its
  action's (9:4f46). Any button takes the upper left corner; the lower
  right one only once both readings reach DS:1a14 (signed), so the
  corner is not taken where the stick was when Calibrate was pressed.
  Then sound 0x2a and OK and Calibrate come back (sound 0x15 after the
  first corner). OK (9:4712) writes the INI; OK and Cancel end the
  timer and the test area. Checked against the DLL with the oracle
  (tools/dll_oracle/joystick.txt, 69 calls agree).
- **Quirks kept:** the dialog's corners and "4 Buttons" stay the DLL's
  after Cancel, and the game's readings use them until 9:22ca reads the
  INI again (the next wave); a JoyStick turned on but never calibrated is
  written on OK; Esc does nothing (Cancel is id 333); Help asks WinHelp
  for <SndPath>INSPACE.HLP, context 0x23, a file the game does not have;
  only JMinX and JRangeX decide whether the INI's corners count as
  calibrated.
- **Fixed silently:** a range of 0 (JoyStick on, never calibrated: the
  DLL divides by zero) reads that axis as the middle, so the ship does
  not turn by itself; the test area is not drawn when its window could
  not be made (the DLL drew through GetDC(0) on the screen).
- **Port: the controller** (platform_pad.c): the first SDL gamepad
  (standard mapping), else the first other joystick (buttons 0-9 as A,
  B, X, Y, shoulders, Back, Start, stick buttons; hat 0 as the d-pad;
  axes 0 and 1 as the stick). An SDL event watch notes controllers added
  or removed; the choice is made again at the next reading. Triggers
  count as held from half way. pad.c sends each button's keys from a
  table (INI `[Port] Pad<button>=`, port/README.md "Gamepad") through
  the keyboard path (input.c); for 500 ms after a game-port read the
  joystick's buttons send none, so in a wave and in the dialog they are
  only the joystick's (the dialog needs them for calibrating; X and Y,
  Tab and Space, stay usable for its controls unless "4 Buttons" takes
  them).
- **Port: the joystick set up for a gamepad** (ispace_joy_automatic,
  from pad_poll): when an SDL gamepad is first seen (at start, plugged in,
  or after the settings screen's OK; not while the Joystick dialog is
  open), the INI has no `JoyStick` and `[Port] PadAutoJoystick` is not 0,
  the port writes what the dialog's OK would after a full-travel
  calibration: `JoyStick=1`, `JMinX`/`JMinY` the reading of count 0 (14),
  `JRangeX`/`JRangeY` that of count 1023 less it (788; centred reads
  32702, the 5 x 5 cell 2), `4Btns` and `JBtn0-3` as they were, and
  takes them into the DLL as 9:22ca does. The game's `JoyStick` (g_8ff4)
  is read by 6:0b3e only at start (after the speed count, 6:0a6c) and
  when Game Settings closes (10:7f18): a gamepad there at start steers in
  the first wave; one plugged in later after Game Settings or a restart.
  Any `JoyStick` in the INI (the dialog's OK writes it, on or off) is the
  player's and is never changed.

## Inner Space Navigation (seg06d; dosfs.c, listbox.c, icon.c)

The directory picker is the game's own code (6:1c72 opens the IS_NAV
window, 6:23d4 makes its controls, 6:37ca fills the directory tree,
6:5318 and 6:5524 the program list and the description, 6:4368 the icon
box, 6:301a enters the directory). It runs on the native list box,
group box, icons and the drive mapping of port/README.md ("Drives and
file names"). Enter (IDOK through IsDialogMessage) or a double click
on a directory with programs leads to the wave's briefing.

- **List boxes** (listbox.c):
  - **Uncertain:** sorted insertion compares ignoring ASCII case
    (Windows 3.1 used its language collation); LBN_SELCHANGE is sent when
    the mouse button is released; a horizontal arrow click scrolls 8
    pixels; the default column width of a multi-column list is 16
    average characters (the game sets its own); an owner-drawn item's
    rectangle is as wide as the horizontal extent when that is wider.
  - Every change repaints the whole control, each item with
    ODA_DRAWENTIRE, where Windows sends ODA_SELECT and ODA_FOCUS for the
    items that changed; the game's handlers (6:47e8, 6:4e04, 6:4ea8) draw
    the same pixels either way.
  - Multiple selection (LBS_EXTENDEDSEL: the Navigation program list,
    the Ambulance Options and Ship Options lists; LBS_MULTIPLESEL, which
    the game does not use): a click or an arrow key selects one item and
    sets the anchor, Shift extends from the anchor, Ctrl+click toggles,
    dragging extends; LB_GETSELCOUNT, LB_GETSELITEMS, LB_GETSEL,
    LB_SETSEL; LB_GETCURSEL answers the caret. Until now the ambulance's
    and the shop's Add >> and Remove stayed grey (16:43f2 counts the
    selection with LB_GETSELCOUNT, 16:44fa buys what LB_GETSELITEMS
    lists): nothing could be bought or sold, and New Ship Body (a BODY
    item, 16:44fa) could not be reached. [uncertain: Windows 3.1's
    keyboard details: Ctrl+arrows and Shift+F8 are not modelled; Space
    toggles the caret item.]
  - Not modelled: dragging the thumb.
- **Group boxes** (controls.c): frame from half the text height,
  text at 9 pixels on the control's background [uncertain: Windows 3.1's
  offsets]. The navigation window shows them only for race tracks and
  the duel arena.
- **Icons** (icon.c):
  - ExtractIcon returns the number of icon groups for index -1; for an
    index, the icon, 0 when the program has none of that index, and 1
    when the file is not a Windows program (NE or PE) or cannot be read,
    as Windows documents it. The game counts a program without icons as
    one icon and draws its own picture for it (9:0352).
  - **Inferred:** of a group's images the 32x32 one is taken, else the
    nearest size (larger first, scaled to 32x32); among those, the most
    colours up to 256, else the fewest above. Colours go to the nearest of
    the 20 static colours (plain RGB through the DC), as Windows 3.1 made
    icons with the default palette; 16-colour icons are exact. 32-bit
    images with alpha use it as the mask (Windows 3.1 had none); PNG
    images are not read.
  - Resource tables of the user's files are read with every offset
    checked (they are not the game's files).
- **Directory searches** (crt.c): DOS keeps a search in find_t's
  reserved bytes; the port keeps a snapshot of the matches per search
  (64, the oldest reused) and names it there. The game starts searches
  it never finishes (6:4190 only asks whether a `*.exe` exists); with
  the earlier 4 slots kept until a search ended, these could take the
  slot of the tree's own search (DS:69f8).
- Met after Navigation: ordinal 1's 5:075e (image 170, every wave with
  INI Enhance, below), ordinal 2's surfaces (6:011c), and ordinals 14
  and 18 in the launch scene; all ported.

## ISPACE.DLL in the launch scene and the wave (ordinals 14, 18, 29)

- **Ordinal 14 (5:50cc; ispace_pal.c `ispace_pal_scale`).** Scales the
  colours of one group of game entries to a percentage of themselves
  (at most 255) in the DLL's copy of the palette and shows it: kind 3
  the ramps (entries 185-229, DS:0178-0180), any other kind the image
  colours (230-245). Called by the launch scene through 10:993a (the
  decomp's comment on 15:0000 calls it a sound pitch, which it is not),
  96-99 % per frame, so the ramps fade step by step. The fixed-palette
  path (5:5268, colour sets blended through DS:1e80/DS:1f2a) is not
  ported: this game never makes a fixed palette (it logs if met).
  Verified with the oracle on the calls of a run up to the wave
  (tools/dll_oracle/wave.txt) and percentages 0-400: palettes identical.
- **Ordinal 18 (6:5e76; ispace_sprite.c).** Image 280 (an 18 x 18 shaded
  ball) turned to n angles (5, a quarter turn in 22.5-degree steps:
  DS:00f6/0108, sine and minus cosine x 512, rounded half away from zero,
  each angle shifted by a pixel or two, bp-15a), side by side; single
  gaps in a row are closed with the colour on their left. Kind 1 (the
  launch scene, 10:7032 with b = 1): loaded in mode 0 with sets 4/-1 (the
  colours go to entries 230-245), each colour mapped to the nearest of
  those entries (5:4e96: sum of channel differences, the first below 14
  wins), full size. Kind 0 (the sheet the wave's sprites are cut from,
  10:5c42): loaded in mode 1 (the image's own colours, DS:1178, 5:39f6),
  each 2 x 2 block averaged in RGB to half size; blocks with a channel
  above 0x32 get the nearest entry of colour set 1's range (5:64f8, which
  keeps its last answer in DS:01a6 when it has nothing to search), the
  top half of the bitmap; the bottom half has the same entries moved
  into colour set 0's range (linear between the ranges' first entries).
  The fourth word swaps red and blue (DS:1ea6) as the colours go into
  the palette.
  - **Quirk kept:** rows run up to the image's width and columns up to
    its height (the image is square).
  - **Fixed silently (memory safety):** a palette not the manager's, n
    outside 1-5 (the DLL reads other locals as the shifts), an image not
    4-bit, writes outside the sheet, and colour sets without a range (the
    DLL reads before its range table) or an empty range (divide fault)
    give no bitmap, nothing, or entry 0.
  - **Not ported:** the 4-bit and 1-bit display paths (7:08e6, the
    dithered 16-colour path 6:71f6) and fixed palettes (6:773c; logs).
  - **Verified** with the oracle: the two calls of a run (kinds 1 and 0)
    and six variations (n 1-5, both swaps): bitmaps and palettes
    identical.
- **Ordinal 29 (2:003c; ispace_collide.c).** Two round objects meeting
  [inferred: the game's collision response; called by 8:546c, 8:6f3c,
  8:3688 and 18:403e for ships, shots and rocks]: velocities, positions, sizes and masses
  in; it works in tenths with the runtime's 32-bit helpers (3:00fe,
  3:0130) and keeps their truncation. When the objects move apart
  (positive closing speed along the line between them) every velocity
  word grows a step (x2 below 3, x4/3 below 7, x7/6 below 11, else
  x11/10) and it returns 0. Otherwise object 1 is moved back by the time
  the gap along the nearer axis needs to close, the velocities along the
  line between the centres are exchanged as an elastic collision of the
  masses, and half of each one's change of speed goes to the two result
  words (damage); it returns 1. Nearly still objects (both velocity
  differences 4 or less) first get object 2's velocity less half a unit
  along the line. Length (2:0850): one Newton step from the larger
  component plus half the smaller.
  - **Fixed silently:** divisions by zero (divide faults in the DLL) give
    0.
  - **Verified** with the oracle: 400 random calls in the game's ranges
    and the 16 calls of a flight in a wave: all identical (results and
    every word).

## ISPACE.DLL ordinal 15 (5:11a4; port/src/win/ispace_cut.c)

A side cut off a ship's sprite sheet. 8:2cd8 calls it (through 10:7370)
when a ship whose class has two halves (class word +28 = 3) loses one
(8:45e0, the ships' damage routine: component 3, the damage display's
Wings/Cloak [inferred], below 50 for one half, 0 for both), and again with mode 0
when a damaged ship's sheet is made anew (14:0000, 10:9a2a, 18:07b2
after the Demon sub-game; DS:92e4 set: no piece). Words: the screen DC
(not read), the DC holding the sheet (ordinal 2's layout: 16 cells of
size x size, border pixels around and between them, one per direction),
side (which half goes), size, an offset, border, palette, direction and
mode.

- **Masks.** DS:0184 (ispace_pal.c, made with the first palette) holds
  five 90x90 monochrome masks, white right of a line through the centre,
  the line upright and turned clockwise in four steps to level. Per mask
  k the part laid over a cell starts (45 - size/2) in, moved by the
  offset times -cos and sin of k x 22.5 degrees (DS:001a, DS:0010, x 128,
  16-bit product shifted right 7), and runs to the mask's last column
  but one and last row but one, at most size x size.
- **Cut.** Every cell of the sheet is ANDed (SRCAND, monochrome source:
  white keeps, black clears) with the part of its direction's mask
  (5:12b0: directions 0-4 masks 0-4, then back down and up again),
  mirrored as the direction goes round: side 1 as is for 0-4, left-right
  for 5-8, both for 9-11, upside down for 12-15; side 0 turned half round
  from that, except directions 8 and 12, which take the mask as it is
  (masks 0 and 4 are symmetric that way, so the halves still fit).
- **Mode 1** first copies the cell of direction dir into a new size x
  size bitmap and clears it with the same part (DSna: what the sheet
  loses), and returns it: the piece flying off. Mode 0 returns -1.
- **Fixed silently:** mode 1 with a direction outside 0-15 (the game
  passes 0-15) reads two other locals of the DLL as the mask's place; the
  port then makes no piece (returns 0) and still cuts the sheet.
- **Verified** with the oracle (tools/dll_oracle/damage.txt, 194 calls):
  both sides, both modes, every direction on fresh surfaces of three
  sizes (12, 23 and 145: the part then starts before the mask), large
  and negative offsets, no palette, and the calls of waves (the player's
  TRANSFORMER, size 33, border 5, losing a wing to the enemies of the
  secret codes 3, 4 and F5): the sheet and the piece identical. The
  masks' polygons are filled by the port's Polygon (the emulated DLL's
  stand-in draws them the same way), so Windows' own polygon edges are
  not checked [uncertain: GDI's fill rule for these edges may differ by
  a pixel].

## ISPACE.DLL surfaces (ordinal 2, 6:011c; port/src/win/ispace_surface.c)

The pictures of the wave's ships and objects: the game calls ordinal 2
through 10:6ee6 and 10:6fec (the shield picture of 18:08bc) and cuts
its sprites from the result. Words used: f (the black border around
each cell; 99: 5 for an odd image height, 6 for an even one; -100: one
angle and no border), i (4 angles, 16 when 0), j (the sheet 2^j times
the image's size), k and l (colour sets of colours 0-9 and 10-14), m
(1: only two frames) and n (non-zero: 6:78ba, below). e, g and h are
not read on the 8-bit path.

- **Image.** Loaded in mode 1 (5:1b8e) with colour sets k and l, which
  are first put in the palette (5:6f58 set to id, 5:61b2); it is a strip
  of frames as wide as it is high. With m == 1 only two frames are made,
  the second from the image's last frame.
- **Ramps.** Per group a ramp per hue met (5:66ea) for the image's own
  colours (set 12), else one ramp of the set; each ramp is the range its
  set has in the palette (DS:1dea, DS:1398), set into the palette once
  more (5:61b2 again: one more user of the range). The ends' lightness
  as ordinal 12's, except group 1's: the root from half the mean, six
  Newton steps. Colours 0-9 count 5 lighter than their lightness.
- **Drawing** (per frame): as ordinal 12's passes 2 and 3 into 2n x 2n
  planes per group and a code plane (ramp * 2 + group), then the corner
  cut; no blur. Angles 1-3 (or 1-15) are turned from angle 0 (DS:011a
  sine, DS:013a minus cosine, x 512): every cell lit above 0x1e goes to
  its turned place, rounded down; cells below 0x1c between two lit
  cells of a row take the left one.
- **Shading.** Each angle at the image's size (j 0: the mean of the lit
  cells of each 2x2 block, two at least, the code of the last; j 1, 2:
  one cell), group 0 then group 1 over it, on the block's ramp
  (ispace_ramp_shade, as ordinal 12). With 4 or 16 angles each cell is
  also written turned a quarter, half and three quarters round, 4, 8
  and 12 cells on: 16 directions from 4 angles. A frame's sheet (16
  cells n + f apart, f around) is an 8-bit DIB made a bitmap (5:2080)
  and blitted into the result, frames n + f apart; one angle gives one
  n x n cell.
- **Quirks kept:** a frame starting on an odd column (frames of odd
  height after the first) is drawn one block right and loses its last
  column (the DLL skips block 0); the corner cut of frame f works on
  the planes of index f, not the frame's own (with several angles, for
  f > 0 planes still empty unless f is a multiple of the angles), so
  later frames keep their corners; the turn's rounding terms are cleared before use;
  with m == 1 the bitmap is a cell wider (left black); with j 2 each row
  of a cell steps half a plane row, so odd rows read the plane h cells
  on; with 16 angles the turned copies of angles 4-15 land past the 16
  cells, in later rows of the sheet.
- **Fixed silently (memory safety, divide faults):** a ramp whose ends
  are equally light (the DLL divides by zero; seen in the emulated DLL)
  starts its search at its last entry; with j 2 the last row of a cell
  reads past its planes (0 here; the DLL reads the next block); writes
  past a sheet (16 angles) are dropped; more than 48 frames x angles
  (the DLL writes past its tables of planes) give no bitmap; 5:6f58 for
  set 12 and unknown sets (an uninitialised word) gives no set; a set
  without a range (the DLL reads before the range table) and a ramp
  index past the tables give entry 0; a palette not the manager's gives
  no bitmap.
- **Not ported:** fixed palettes, images with VGA colours (6:7fc8 here;
  no wave image has them), displays of fewer than 8 bits (log, no
  bitmap); the per-row callback
  9:360a (sound). n != 0 is 6:78ba, the quick drawing (below).
- **Verified** with the oracle (tools/dll_oracle/surfaces.txt): the
  three calls of a wave (images 180, 60 with m 1, 370) after the
  wave's set-up, and 21 variations (one angle, 16 angles, j 0 and 1,
  frames of odd and even height, m 0 and 1, other colour sets and
  borders, 18:08bc's calls), and ordinal 12 after them: bitmaps and
  palettes identical. **Not verified:** j 2 (Size=2; the emulated DLL
  reads past its planes there and faults or differs).

## Sound and music (ISPACE.DLL ordinals 7-9; port/src/win/ispace_sound.c, ispace_music.c, wavemix.c, mci.c)

All of the game's sound goes through ISPACE.DLL: INSPACE.EXE calls
ordinal 7 (9:0000, control by mode), 8 (9:076c, the followed sound's
volume and balance, every frame from 10:7b48) and 9 (9:0c42, play; from
10:754a, 10:7944, the dialogs' 9:298c) and MessageBeep (a few error
cases).  Ordinal 17 (6:5538, the quick drawing) and 41 (9:3e8a, the
joystick read through port 0x201) are not sound.  The DLL imports
sndPlaySound, mciSendCommand, midiOutGetDevCaps/GetVolume/SetVolume,
waveOutGetNumDevs/GetDevCaps/GetVolume/SetVolume, and loads
WAVEMIX.DLL from the Windows folder by name (WaveMixGetInfo,
ConfigureInit, OpenChannel, Activate, OpenWave, Play, FlushChannel,
FreeWave, Pump, CloseChannel, CloseSession).

- **Data.** Sound n (0-0x51) is resource 100 + n of type 100 in
  `SOUNDS\SND_FX.DLL` (effects) or `SOUNDS\ENG_FX.DLL` (voices, the
  language's `<Language>_FX.DLL`), from INI SndPath: RIFF WAVEs, all
  8-bit mono 11025 Hz.  A per-sound byte (DS:2224, 9:25c6) says voice,
  loaded on demand, purged between waves.  Ordinal 9 with id -1 plays
  `<SndPath><name>.WAV` (voice files the user may add; none ship).
  Music: `SOUNDS\MAIN.MID`, `RACE.MID`, `ANTHEM.MID`, `DEMON.MID`.
- **Settings** (INSPACE.INI [Inner Space], 9:22ca): SoundSystem (0 none,
  1 standard: no volume changes, 2 dynamic, 3 3-D dynamic; written on
  first run from what the wave device can do, never above it),
  SoundFX, VoiceFX, Music (1), SoundVolume (100), FXMusic (50: the
  balance of effects and music volume), StereoEffect (2: how fast sound
  fades sideways), MixChannels (4; 1 uses sndPlaySound), PurgeSound
  (1), StereoSwap, ForceVol, AllowSound (sound with a synchronous
  driver), SaverVolume (mode 10).  9:22ca also reads Enhance, Detail and
  Quick (default 1 here, 0 in the game's 6:0b3e) for the Game Settings
  dialog (ordinal 10 mode 0, ispace_options.c), which edits them.
- **No device, no files.** Without a wave device (the platform opens
  none) waveOutGetNumDevs is 0 and SoundSystem becomes 0 (written to
  the INI on first run, as in 1994).  A missing SND_FX.DLL or voice DLL
  writes SoundFX=0 or VoiceFX=0 to the INI and its sounds stay silent;
  a missing voice file is silent.  Nothing else is shown.
- **What plays.** Ordinal 9 maps ids 0x65-0x75 to sounds or commands
  (0x69 follow nothing, 0x6e stop all, 0x65/0x66 random picks with the
  DLL's own rand, 0x67 two in turn, 0x68/0x6f/0x70/0x75 looping 20, 20,
  8, 7 more times); a sound that does not loop is not started before the
  last one's quiet time (DS:0cf2: 300-1300 ms after some sounds that
  came from the view).  9:10ae decides whether the sound may play and
  whether it becomes the followed one; 9:11f4 picks the channel (the
  one that started the same sound under 80 ms ago, a free one, else the
  longest playing that is not followed nor a voice in view).  The
  channel table (DS:1760) is freed by MM_WOM_DONE to the hidden
  NotifyClass window (ordinal 31).  Ordinal 8 turns the followed sound's
  distance from the view's middle (the wave wrapping) into a left and
  right level (four bands to 900 pixels, StereoEffect scaling), times
  the effects volume, and sets the wave device's volume: it applies to
  every sound playing, as in 1994.
- **The port.** wavemix.c is the WaveMix the DLL used (mono session,
  channels summed as unsigned 8-bit samples and clipped to 8 bits, the
  device's left/right volume applied to the sum) and sndPlaySound (one
  sound, a new one stops it); it runs on the platform's audio thread
  (platform_audio_open, SDL3 there), the state it reads changed under
  platform_audio_lock.  Ended waves are posted as MM_WOM_DONE from the
  input pump (win_pump).  The port's WaveMix is always there: the DLL
  used sndPlaySound when WAVEMIX.DLL was missing from the Windows
  folder [uncertain: whether the game's installer put it there; the help
  file speaks of the wavemixer and 1-8 channels].  The volume the DLL
  saves and puts back is the port's own device volume, not the
  system's.  MessageBeep is the host's (Windows) or nothing.
- **Verified** with the oracle (tools/dll_oracle/sound.txt, MixChannels
  1 on both sides): mode 0, ordinal 8 at 80 points and views and
  ordinal 9 with 76 sounds and commands, on and off screen, through
  quiet times, and modes 2, 3, 4, 10: results and the wave device's
  volume identical.  The many-channel path (WaveMix) is checked in runs
  (--audio-dump): sounds identified in the dump by their waves.
- **Fixed silently:** MixChannels above 8 (only by editing the INI)
  overran the channel table into the WaveMix entry points: 8.  Sound ids
  outside 0-0x51 and music pieces outside 0-11 read past the DLL's
  tables: nothing plays.  An empty SndPath read the byte before its
  buffer: it gets its '\'.  A voice file name too long for the DLL's
  128-byte path overran it: cut.  A voice file wave replaced before it
  ended was never freed: it is.  Sounds are freed the way they were
  loaded (the DLL went by the current channel count).  Two calls of the
  game went through mistyped pointers (C undefined behaviour natively):
  10:7480's mode 11 (a POINT for the long) and 10:7944's ordinal 9 (the
  long as two words); `extern`/`fix` entries in overrides/signatures.txt.
- **Uncertain:** WaveMix's wLoops (the port plays a wave 1 + loops
  times); whether WaveMix posted MM_WOM_DONE for flushed or replaced
  waves (the port does not); how it converted waves of other formats
  (voice files only; the port takes PCM 8/16-bit, mono/stereo, any rate,
  nearest sample); what mode 0's negative width (one channel through
  sndPlaySound and only sound 0x23; the game passes none) is for; the
  DLL's rand is seeded from the time in dialogs not ported yet (here it
  starts at 1).
- **Fixed (port bug):** mode 0's negative width restarted the mixer in
  the port; 9:0448 passes it to 9:04e0 as the one-channel flag (found
  with the oracle, options.txt).
- **Not ported:** the joystick (ordinal 41, the NotifyClass timer, its
  dialog 9:40da), the never-read DS:227c (the MIDI device's
  capabilities) and DS:0cf6.
- **Channels in 1994.** WAVEMIX.DLL mixed at most 8 channels; the game's
  Mix Channels (1-8, INI MixChannels, 4 when absent) is how many the DLL
  opens, its table (DS:1760) holds 8.  A sound starts at once on the
  channel 9:11f4 picks; with every channel busy that is the one playing
  longest (not the followed sound nor a voice in view), whose sound is
  cut off.  Sounds are dropped only by 9:10ae's rules and the quiet
  times, never for want of a channel.  The mix is mono: Stereo Effect
  and the 3-D Dynamic system only set the device's left and right volume
  from the followed sound (ordinal 8), for everything playing; the port
  does the same (and adds an optional stereo mix: Port: stereo).
- **Port: more channels** (`[Port] MixChannels=16` or `32`, default
  empty: the game's count).  With the game on WaveMix (Mix Channels 2 or
  more) the DLL's table and WaveMix open that many channels instead;
  9:11f4's rules are unchanged, they only find a free channel more often,
  so fewer sounds cut off another (shots, hits and explosions overlap
  instead of the oldest stopping short).  One channel (sndPlaySound)
  stays one.  The Audio Options dialog still shows and writes the game's
  count.  Changed on the settings screen it applies at once (what is
  playing stops; the channels are reopened).  The log's last lines give
  `sound: N started on C channels, K cutting off one playing`.  In a
  run of heavy firing (--audio-dump, the same keys): 6 channels
  (the game folder's INI) 103 started, 36 cut off; 16 and 32 channels
  113 started, none cut off.
- **Port: reverb** (`[Port] Reverb=Light` or `Medium`, default off;
  reverb.c): a small Freeverb-style reverberator (per side 8 damped
  combs in parallel, then 4 allpasses; Freeverb's delays at a quarter
  for the effects stream's 11025 Hz, the right side's 6 samples longer)
  on the effects after the device volume, in wavemix.c's mixing; the
  music is not touched.  The dry sound is lowered (0.85, 0.75) to leave
  room for the tail (0.2, 0.3), so the mix does not clip: on a dump of
  heavy firing, peaks 31128 (off), 30603 (Light), 31529 (Medium), no
  sample clipped; the RMS falls about 12% and 17%.  It costs about 17-23
  us per 512-frame buffer (46 ms of sound), under 0.1% of a core.  A
  tiny constant on the input keeps the dying tail out of denormal floats
  (without it 0.3-0.5 ms per buffer).  It starts from silence when its
  strength changes; applied at once.
- **Port: stereo** (`[Port] Stereo=1`, default 0: the mono mix).  Each
  sound started on a WaveMix channel is panned by where ordinal 9's p is
  across the view, measured as ordinal 8 measures it (the view's middle
  from q's x and view's width, the shorter way round the wave): -1 at
  the view's left edge to 1 at its right, held there beyond; sounds from
  everywhere (FAR_X: the dialogs' and the game's sounds with no source)
  are centred, and the player's own ship is about the view's middle;
  StereoSwap turns it round.  The pan is
  set when the sound starts and kept.  wavemix.c adds each channel into
  the two sides at constant-power gains (the angle 45 degrees plus at
  most 21.8, so 70/30 at the edges), the louder side at 1 at the edges,
  so no side is louder than the mono mix and a centred sound is about
  0.77 of it on each; each side is clipped to 8 bits' range as the mono
  sum is, then the device volume and Reverb as before.  Off, every gain
  is 1 and the output is the mono mix to the sample.  sndPlaySound (Mix
  Channels 1) stays mono.  With SoundSystem 3 (3-D Dynamic) the device's
  left and right volume still follow the followed sound on top, as in
  1994.  Nothing the game or the DLL's table sees changes.  Checked: a
  wave rendered through wavemix.c at pans -1, 0, 0.5, 1 gives left
  shares 0.70, 0.50, 0.40, 0.30 at equal power; in a duel with
  --audio-dump, Stereo off has left equal to right in every sample,
  on 50 ms windows lean 0.42-0.65 either way with fewer clipped samples
  than off (Mix Channels 6, Reverb off).

### Music

The DLL plays one of 12 pieces (ordinal 7 mode 11, from 10:7480): a
section of one of the four MIDI files (DS:0ad8 file, DS:0aa8 start,
DS:0ac0 length, tenths of a second), through MCI's sequencer: open,
time format milliseconds, seek to the start, play to the end with
MM_MCINOTIFY, then seek and play again (pieces 7 and 8 go on with 2,
5 and 11 play once); -1 stops, -2 pauses (the focus going too), -3 goes
on.  The MIDI output's volume is the music's share of SoundVolume
(FXMusic).  The DLL asked (Yes/No) whether to play when the sequencer
did not use the MIDI Mapper; the port always plays.

ispace_music.c ports that logic onto mci.c (the sequencer calls the DLL
makes), which plays through platform_music_* (port/src/platform/: play
a .MID file from a time to a time, pause, stop, volume, "ended").
platform_music.c picks a backend each time a file is opened:

- **TinySoundFont** (music_tsf.c) when INSPACE.INI `[Port] SoundFont=`
  names a SoundFont (.sf2, a host path), on every platform: the file
  played by TinySoundFont on the user's SoundFont, rendered into the SDL
  audio device through a stream of its own, which SDL mixes with the
  effects' (the dump, `--audio-dump`, is the device's mix). The
  SoundFont is read once (a General MIDI one: FluidR3_GM, GeneralUser GS
  ...); none is shipped. Its level (GAIN_DB, -14 dB) puts FluidR3_GM's
  playing of the four files at about -20 dBFS RMS, peaks near -6 dBFS,
  like the effects [chosen; the 1994 balance depended on the card].
- **The system's synthesizer** otherwise: on Windows (music_win.c) the
  file's messages sent to the MIDI Mapper (midiOut, normally the
  Microsoft GS Wavetable Synth) at their times by a thread of ours. Not
  MCI's sequencer: it would time the file itself, but its only volume,
  midiOutSetVolume, is the whole program's on the GS synth (the effects
  would follow the music volume); here the music volume scales each
  channel's volume controller (by the square root: GM's level goes with
  its square), the louder side for both. Untested on Windows so far
  (it builds; the port is cross-compiled). Linux has none: without a
  SoundFont there is no music, logged once ("no music: no SoundFont
  set"). A SoundFont that does not load is logged once and Windows then
  uses its own synthesizer.
- **Android** (music_android.c): the .MID file played by an
  android.media.MediaPlayer (Android's own synthesizer, Sonivox),
  driven through JNI from the game's thread, as Descent-GX plays MIDI:
  setDataSource(path) + prepare on open; seekTo(from) + start on play
  (from where it is for PLATFORM_MUSIC_HERE); pause; setVolume(left,
  right) from the 0-0xffff volumes (linear, both 0-1); release on close.
  "Ended" is polled from platform_music_ended, which mci_notify calls
  with the input events: play has reached `to` (getCurrentPosition) or
  the file's end (no longer isPlaying); the player is then paused, so a
  piece may sound a few tens of milliseconds past its end. MediaPlayer's
  synthesizer sets the channels' state on seekTo itself [inferred].
  While the app is in the background (SDL holds the game's thread in its
  event pump) an SDL event watch pauses the player and resumes it on
  return. `[Port] SoundFont=` still picks TinySoundFont. Untested on a
  device so far.

TinySoundFont and the Windows backend share music_seq.c (TinyMidiLoader
reads the file into timed messages): play starts by resetting the 16
channels (controllers, sustain, bank 0, volume 100, pan 64, program 0,
pitch bend centre) and sending every message before `from` except notes
(programs, controllers and pitch bends as the file has set them by then;
MCI's sequencer chased them too [inferred]), then the messages as they
fall due; at `to` (0: the file's end) all notes end with their release
and "ended" is set, which mci_notify posts as MM_MCINOTIFY. Pause ends
the notes the same way; play from PLATFORM_MUSIC_HERE goes on from where
it stopped (the channels chased again, held notes not restarted).
TinySoundFont sends messages between blocks of 64 frames (1.5 ms at
44.1 kHz) and counts time in rendered frames, so "ended" follows the
sound; the Windows thread wakes at the next message's time by SDL's
clock (1 ms timer resolution).

- **Uncertain:** pieces 5 (ANTHEM.MID 200.0-216.6 s) and 8 (MAIN.MID
  292.0-301.0 s) end past their file's end (200.8 s, 295.5 s): the port
  ends them at the file's end, as if MCI clamped the end time rather
  than failing the play [uncertain: MCI may have refused the play
  (MCIERR_OUTOFRANGE) and the DLL then closed the music]. The file's
  end is its last message (End of Track can be some ms later).
- **Verified** (Linux, FluidR3_GM, dummy audio device and `--audio-dump`;
  a scratch program driving platform_music_* as mci.c does): sections
  are the file's messages from `from` to `to` (the dump matches an
  offline rendering of the same section to -72 dB), loops restart at
  the section's start with no gap, pause and resume, the volume per
  side, a piece past the file's end, a new file; in the game the title
  (piece 0), the demo's piece 7 going on with piece 2 when it ends (5.0 s
  later in the dump), the wave's piece 1, the pause for dialogs, with
  the effects mixed in; ASan and TSan runs clean. SDL's dummy device runs about 3% slower
  than the wall clock, so "ended" comes that much later there.

## ISPACE.DLL ordinal 1's softened pictures (5:075e; port/src/win/ispace_img.c)

- **When:** ordinal 1 with b != 0 on a 256-colour display. The game asks
  for it with INI Enhance (default 1): image 170 (the wave's sprite
  sheet 10, 10:1745) with b 2 and colour set 1, in every wave.
- **What:** the image is made a bitmap as usual (5:2080), read back as an
  8-bit DIB (5:21a4, GetDIBits: the palette indices), and each channel
  of each pixel that is not black summed in a byte: the pixel at 3/4 (b
  1) or 1/2 (b 2), and eight reads around it at 1/32 or 1/16, in DIB
  rows (bottom up): the row before x - 1 twice [sic: the second read was
  meant to be x + 1 of the pixel's own row], x and x + 1; its own row
  x - 1; the row after x - 1, x, x + 1. Off the picture the pixel stands
  in (row before: once for both reads of a side, at 1/16 (b 1) or 1/8;
  the whole row before or after: once at each weight; row after: once
  per read). The sums are matched to the palette (5:64f8: nearest in
  colour set c's range; image 0x28a: 5:4e96, the image's colours'
  area); a pixel whose sums are all 0 (or wrap to 0) keeps its entry.
- **Checked** with the oracle (tools/dll_oracle/soften.txt: image 170 as
  the wave loads it, b 1 and 2, other sets and images, 0x28a; 51 calls,
  bitmaps and palettes agree).
- **Fixed silently:** the DLL sizes its buffer w x h x 3 from the 16-bit
  w x h, so pictures of 32768 pixels or more get no buffer (a GP fault
  in 1994; image 50 would); the port softens them. At x 0 of the second
  row the DLL reads the byte before the bits (the colour table's last,
  0): the port reads 0 too.
- **Not ported:** fixed palettes (5:4cca) and b other than 1 and 2 (its
  shifts are uninitialised): logged, the plain picture.

## Quick drawing (ISPACE.DLL 6:5538: ordinal 17 and 6:78ba; port/src/win/ispace_quick.c)

- **When:** ordinal 17 from 11:4b00, the cloak or shield going on or off
  (Caps Lock, the joystick's Cloak/Shield, computer ships): one angle
  of the ship into the 17th column of its sprite sheet, two rows (the
  image's frames 1 and 2) [inferred: the cloak's pictures]. Ordinal 2
  with n set (6:78ba) from INSPACE.INI `Quick` (6:0b3e, default 0; the
  Game Settings dialog shows Quickload ticked by default (9:22ca reads
  1) and its OK writes Quick=1): with 2 the ships (14:11a8), the wave's
  other objects (10:533a) and 10:18b0's picture are drawn so; with 1 the
  objects and 10:18b0's picture, and the ships other than the player's,
  once the wave is under way (g_1e68). Before this port those got no
  bitmap and were invisible.
- **Image:** 5:1b8e mode 3 with DS:015c set: 5:26a2 also works out each
  colour's palette entry (DS:1484): nearest in the ranges of colour
  sets DS:147c and DS:1480 (5:6f58 of the caller's sets, left as they
  were for set 12), or for the image's own colours (set 12) in the set
  of the colour's hue, put into the palette at its first colour
  (5:66ea, 5:61b2). With DS:015c the image's colours are also kept
  (DS:1178, as modes 0 and 1). DS:015a (colours copied to DS:12e4 and
  DS:1d72, read by nothing ported) is not modelled.
- **Turn:** each frame (square, h pixels; colour 15 the background) is
  turned pixel by pixel to the angle (DS:011a sine, DS:013a minus
  cosine, x 512, rounded (v + 256) >> 9) into a cell h + border wide,
  kept inside it; at angles 2, 6, 10, 14 a single empty pixel between
  two drawn ones takes the left one's entry, over the cell's first h
  rows from its top edge, not its border's [sic]. Angle -1 (6:78ba)
  draws the 16 angles side by side and the frames as rows in reverse
  order; with ordinal 2's m 1 two frames (the last, then the first) and
  a 17th cell left black, as 6:011c. A frame starting on an odd pixel
  is read from its second pixel at x 1, as in 6:011c [quirk kept].
- **Ordinal 17's sheet:** the cell is drawn at (16 h + 17 border,
  (h + border) k + border), k 0 and 1, scaled by the last word / 2
  (StretchBlt), and the bitmap deleted; the stale handle is returned
  (the game ignores it).
- **Checked** with the oracle (tools/dll_oracle/quick.txt: the wave's
  surfaces with n 1 and 2, two frames, sizes, borders, colour sets,
  the image's own colours with set ids in g and h; ordinal 17 into
  sheets of 6:011c and 6:78ba, scale 2, a sheet without the column, no
  sheet; 94 calls, bitmaps and palettes agree).
- **Fixed silently:** an angle outside 0-15 (the DLL reads past its
  tables) draws angle 0; writes outside the sheet are dropped; for
  colours not of set 12 the DLL compares stale stack bytes when it looks
  for a hue met before (the port: none met); a palette that is not the
  manager's gives no bitmap.
- **Not ported:** fixed palettes (5:4e96/1484 by group), displays of
  fewer than 8 bits, images with VGA colours (6:7fc8): logged, no
  bitmap.

## Help (WinHelp; port/src/win/help.c)

- **Calls:** INSPACE.EXE 2:190a: <Path><Language>_HELP.HLP (Path is the
  game folder, C:\SPACE\), contents (menu commands 0x100 and 0xca, and
  0xf0 while DS:0a7c is 0) or contexts 0x1c (0xc9, Credits) and 5 (0xcb
  and the Navigation window's Help button, General). ISPACE.DLL 9:328e:
  <SndPath><Language>_HELP.HLP, contexts 15 (Game Settings) and 0x20
  (Display Options); the Joystick dialog's Help: <SndPath>INSPACE.HLP,
  context 0x23. Nothing calls HELP_QUIT. Nobody reads the result.
- **Files:** the user's data has ENG_HELP.HLP (91588 bytes) in the game
  folder only, so the DLL's two never find theirs (SndPath is
  C:\SPACE\SOUNDS\): in 1994 WinHelp said so; INSPACE.HLP does not exist
  at all. ENG_HELP.HLP is WinHelp 3.1 format (|SYSTEM 1.21, title "Basic
  Inner Space Help", no compression, no phrases, no bitmaps), 38 topics
  (Contents, Joystick Settings, Your Mission, Installing, QuickStart,
  General, Icons, Hazards, Resource Management, Dealing With Other
  Ships, Special Ship Systems, High Scores, Race Courses, Duelling, Ship
  Factory, Game Settings, Screen Savers, Optimizing for Your Computer,
  Troubleshooting, Tech Support, the eight teams, Credits, Laws of Inner
  Space, Inner Demon, Detail Settings, Display Options, Special Times of
  Day, Ordering Instructions, Why Register Inner Space?); |CTXOMAP maps
  context numbers 1-37 to them (35 is Joystick Settings, which the
  Joystick dialog would have found in ENG_HELP.HLP).
- **Now:** a native viewer for the user's own file (hlpfile.c, winhelp.c;
  nothing of the file is in the port). hlpfile.c reads, bounds-checked,
  the B+ tree directory, |SYSTEM (3.1 only, title), |FONT, |CTXOMAP,
  |CONTEXT (jump hashes), |TTLBTREE and |TOPIC: the 4 KB blocks joined
  without their 12-byte headers; a TOPICPOS is block << 14 plus the offset
  in the block, header included; a TOPICOFFSET (|CTXOMAP, |CONTEXT,
  |TTLBTREE, the browse sequence) is block << 15 plus the TopicLength of
  the display records since the block's first record (checked: all 38
  titles' offsets agree). Display records (0x20): TopicSize, TopicLength,
  4 bytes, a bits word and its fields (indents and spacing in 10-twip
  units), then one command of LinkData1 at each NUL of LinkData2 (0x80
  font, 0x81 line, 0x82 paragraph, 0x83 tab, 0x89 hotspot end, 0xE2/0xE3
  popup/jump by hash, 0xC8/0xCC macros, 0xEA-0xEF other files, 0xFF end).
  Compressed files (|SYSTEM flags 4 or 8), 3.0 files, tables (0x23) and
  pictures are not read: "not a Windows 3.1 help file the port can show".
- **Viewer:** one top-level window (class MS_WINHELP) with the file's title,
  buttons Contents, Back, << and >> (the file's BrowseButtons()), the
  topic word-wrapped with its fonts, colours, indents and alignment, jumps
  green and underlined. Popups (0xE2) open as jumps; macro and other-file
  hotspots only beep. No Search, History, menu bar, non-scrolling region
  or hand cursor [simplified]. Keys: Tab / Shift+Tab pick a jump (shown
  inverted), Return follows, arrows / Page Up / Page Down / Home / End
  scroll, C, B, < and > (Alt too) press the buttons, Backspace and Left go
  back (the pad's d-pad left), Escape or Alt+F4 close. HELP_CONTEXT,
  HELP_INDEX/HELP_CONTENTS, HELP_HELPONHELP (contents) and HELP_QUIT; a
  context the file does not map opens Contents. A second call raises the
  window and goes to the topic (Back returns).
- **The game while help is open:** the viewer's windows are another task
  (GetWindowTask 2, as WINHELP.EXE's): the game's idle check (2:0430)
  sees another task's window active, so it stops the game (2:09c4) and
  calls 10:8686 as on Windows 3.1, and starts it again when help closes.
  The viewer paints at once after each input (UpdateWindow), as
  WINHELP.EXE's own message loop did, rather than waiting behind the
  game's windows in the port's one loop.
- **Missing file:** a MessageBox "Cannot find the file <path>." [inferred
  wording]; WinHelp still returns TRUE. The DLL's <SndPath> files are
  missing for every player (a 1994 bug: contexts 15, 0x20 and 0x23 are
  ENG_HELP.HLP's Game Settings, Display Options and Joystick Settings), so
  the port shows C:\SPACE\<Language>_HELP.HLP in place of a missing
  file; INSPACE.INI [Port] HelpMissing=1 keeps the 1994 box.
- **Checked:** ASan/UBSan run (open, Tab, Return, scroll, Back, click,
  browse, Escape, reopen, Alt+F4): no findings in the viewer. In the
  Navigation window F1 does nothing: WinMain (2:0000) translates
  MainAccel only while the main window is active, and IS_NAV is a
  top-level window of its own (style 0x10cc0000, owned by the main
  window), so 1994 behaved the same [inferred]. Navigation's Help button
  opens help at once.

## Icons' defenders (9:3202, 9:5cca; `[Port] DefendersFrom`)

How many defenders each icon gets is decided once, as a wave is set up:
- 9:3202: g_932e, the defenders per icon, is rand() % 3 + g_9334 / 2 - 1
  (g_9334 the game's level, 9:484c, moved by the wave's kind), 0 in the
  first wave (g_91f8 < 1), never below 0, at most 4 / 3 / 2 for INI
  Detail 3+ / 2 / 1- (g_9208), and 0 when g_92e8 is set or the wave's
  kind g_9320 is 6. 9:22b4 sizes the defender records (type 2) as
  g_932e * 8, one share per icon.
- 9:5cca (a wave starts; the wave being set up is g_91f8 + 1, g_91f8 is
  raised further on): g_932e is cut to what the wave's budget allows
  (4 per defender and free icon, g_0992 spent of g_932a), to 1 for
  Complex 0 and 2 for Complex 1 (g_8ff8), charged to the budget, and
  g_92ec[2] = g_932e * 8.
- In the wave, every 10 s while g_92ec[2] is non-zero and F9 has not
  cleared DS:1048 (the wave loop in seg07b), 8:9464 gives each icon not captured
  one more defender from its share; 8:9564 warns half a second before.

`DefendersFrom` is a `fix` in 9:5cca, after the caps and before the
budget charge: g_932e = port_defenders_per_icon(g_932e, g_91f8 + 1)
(profile.c), which reads the INI each wave and returns the count
unchanged when the key is empty or absent, 0 before the wave named or
for `Never`/0. A wave with no defenders is then set up exactly as 1994
sets up one whose roll gave none (the budget not charged goes to the
wave's other ships, as in 1994). Saved games and the waves in progress
keep what they have: the count is only decided at a wave's start. The
demo's waves are set up the same way, so the setting applies there too.
The translator lists port_defenders_per_icon under "api calls not found
in the headers" (port/translate-notes.txt): it is the port's, declared
by a `decl` entry.

Evidence (a New Game's first wave, whose 1994 count is 0, with gdb
setting the function's count to 2 and its wave to 5 or 7): 1994 and
`DefendersFrom=7` at wave 7 give 16 defender records and the 10 s
spawn ticks of 8:9464; `Never` and `DefendersFrom=7` at wave 5 give 0
records and no ticks.

## Themes (port/src/win/theme.c)

- **Not 1994's:** INI `[Port] Theme` chooses the look of everything the
  port draws for Windows: frames, captions, the system menu box, menu
  bars and popups, dialogs, push buttons, check boxes, group boxes,
  edit/list/combo borders, scroll bars, focus, message box icons, the
  help viewer. `Win31` is the look described in "Dialog look" (Windows
  3.1's default scheme), pixel for pixel as before themes; `Modern`
  (the default) is flat; `Game` is dark, like the game's own panels.
  Layout, sizes, fonts and behaviour are 1994's in all; only colours and
  shapes inside the same rectangles change (Game's titles are in
  capitals).
- **One table per theme:** GetSysColor's 21 colours plus roles
  (`TC_DIALOG` DefWindowProc's WM_CTLCOLOR background for dialogs,
  statics and buttons; `TC_LINE` control outlines; `TC_BAR_LINE` scroll
  bar outlines; `TC_GLYPH` arrows), and functions for the parts whose
  shape differs (frame, caption band, title, system menu box, push
  button, check box, arrow button, thumb, focus). Controls pass a state
  (default, pressed, focused, under the mouse, checked) and draw their
  labels themselves, so text and its place are the same in both.
  GetSysColor answers from the theme, as a Windows colour scheme did, so
  the game's owner-drawn lists (Navigation, Restore Game: COLOR_WINDOW,
  COLOR_HIGHLIGHT, COLOR_HIGHLIGHTTEXT) follow it too.
- **Colours:** Modern uses only the 20 static colours of the system
  palette (gdi.c), which every game palette keeps (ISPACE.DLL ordinal 0
  makes its palettes from the system's first and last 10 entries, game
  colours in 10-245; RealizePalette maps logical to screen indices one to
  one). Sky blue (166, 202, 240; entry 9) is the accent (active caption
  and frame, selection, hover), cream (255, 251, 240; entry 246) the
  dialog background, white the fields and button faces, gray (160, 160,
  164; entry 247) the lines and thumbs, navy (entry 4) focus, default
  button and check marks. No entry is reserved beyond Windows' own.
- **Game:** black faces, fields, menus and captions; teal (entry 6)
  lines, the selection and a pressed button; navy under the mouse; cyan
  (entry 254) the active frame's corner marks, the caption's line, the
  default and focused buttons, check marks and arrows; white text, cyan
  button labels, yellow (entry 251) titles. `TC_FACE`, the Navigation
  window's class brush (1994: LTGRAY_BRUSH, a signatures.txt fix), is
  black, silver in the others. The game's bevelled frames (11:1774, a
  signatures.txt fix: the wave's panels, the Navigation status bar, the
  debriefing and help windows) and the dialogs' ship preview frame
  (10:309c) are drawn by `theme_bevel`: a teal line, black for the
  bevel's depth and a teal line inside; a filled band (11:1774's -1)
  black. The headings on the bands (9:8bec, dark gray with a white
  shadow in 1994, a signatures.txt fix) are `TC_HEADING` and
  `TC_HEADING_SHADOW`: yellow, the shadow black. The HUD's silver line
  along its top and the score's edge (11:0afe, a signatures.txt fix) is
  `TC_HUD_LINE`: teal.
  ISPACE.DLL's boxes (ordinal 34) for the game (the HUD's fuel and
  systems panels) are `theme_box`: black with a teal outline, kind 0 a
  teal shadow. The scenes keep the DLL's own (`ispace_box`) in every
  theme: the rooms (ispace_shape.c, whose METAL faces, such as the
  Ambulance's power supply, are `ispace_plain_bitmap`'s), the computer under the desk
  (15:8ae6) and the Ambulance (16:2144), signatures.txt fixes; the
  Ambulance also takes METAL and SYSTEMS in their own colours
  (`ispace_plain_bitmap`, `ispace_plain_brush`, made once). `Theme.recolor` changes colour table entries of named bitmaps
  as ispace_load_bitmap loads them (once per wave, and when the theme
  changes): METAL (the riveted
  plates' pattern brush) gray to black, silver to teal, black to navy;
  SYSTEMS (the systems' names) silver to black, black to cyan, white to
  teal. The icons and the other pictures (palette images such as the
  HUD's round button) stay.
- **Hover:** the window under the mouse is followed (input.c, on every
  mouse move) and a push button repaints when the mouse comes or goes,
  only in themes that show it (Modern), so Win31 sends no extra
  messages.
- **Switching:** OK on the settings screen re-reads the theme; when it
  changed, look.c makes the HUD's themed pictures again (METAL's brush,
  SYSTEMS and the fuel and systems panels, as 11:0000, 11:0344 and
  11:3cc2 do once a wave), every window frame is repainted (WM_NCPAINT)
  and every window is invalidated, the game's own too: its main window
  draws all of itself on WM_PAINT (2:0970). `Interface` changes at once
  as well: open windows go where it would have put them, and the main
  window takes its `Full` ("1" in Modern, the player's own in Classic,
  written to the INI before Modern answers for it).
  A window's class brush that is a theme's (the Navigation window's
  `TC_FACE`) is erased with the current theme's brush of that role
  (`theme_current_brush`), so it follows a change at once.
- **Fonts:** both themes keep the 1994 fonts (the template's Helv 8
  made bold, the System font), so every text fits its control as in 1994.
- **Oracle:** tools/dll_oracle/oracle.py pins `Theme=Win31` for the
  port side, as it pins other 1994 behaviours, since the emulator models
  Windows 3.1's look.

## Interface: Classic or Modern (port/src/win/user.c `chromes`)

- **Not 1994's:** INI `[Port] Interface` (default Classic, 1994's).
  Modern makes the game screen one game instead of a Windows desktop.
- **The game's windows** (all made with `main_window` as owner, none a
  child; position INI keys in [Inner Space], written back when moved):

  | Class | Where made | Style | Shows | Game moves/sizes it | INI |
  |---|---|---|---|---|---|
  | app (main) | 6:17e0 | WS_POPUP, full screen (`Full`=1) or + WS_OVERLAPPEDWINDOW | desk, title, waves | full-screen toggle (2:1046), SC_MAXIMIZE | ShowLeft/Top/Right/Bottom |
  | IS_ICON | 7:6184 (Alt+I) | 0x10cc0000 (caption, sysmenu, thick frame) | pilot icons | height from pilots, 1/2x Scale (system menu 0xf0) | IconLeft/Top, IconWnd, VScale |
  | IS_SMART | 13:613a | 0x10cc0000 | team pilots | as IS_ICON | SmLeft/Top, SmWnd, SScale |
  | IS_WATCH | 13:5878 (W) | 0x10cc0000, height SM_CYCAPTION + 0x36 | the watched ship ("Ship - Pilot" caption), its compass (13:24aa) | height fixed (WM_GETMINMAXINFO) | WatchLeft/Top |
  | IS_NAV | 6:1c72 | 0x10cc0000, at least 560x350 | Navigation (folders, programs, buttons: children) | — | NavLeft/Top/Right/Bottom |
  | IS_HELP | 2:088e (F1) | WS_CAPTION, WS_SYSMENU | in-game Online Help | width from the screen | HelpLeft/Top |
  | IS_INFO, scrollbar | 11:3845 | WS_CHILD | panel read-outs, radar zoom | — | — |

  Their places are for one screen size: when [Port] `Screen` changes,
  places.c moves them in the INI before the game reads it, each where it
  was in proportion (`PlacesScreen`). An INI without it is taken as
  from the width whose right edge the Icon Watch is at: Modern moves it
  2 pixels onto the screen, which the game saves as if dragged there.

  Dialogs (Game Settings and its pages, Save/Restore/New Game, message
  boxes, the port's settings screen) and the port's help viewer are
  the other captioned windows; menu popups and combo box lists have no
  caption.
- **Policy, by role:** a table `chromes[interface][role]` of three
  flags (draw as panel, system menu, SC_MOVE); the role is dialog (a
  dialog or the help viewer), panel (any other window with a caption or
  sizing border) or plain. Classic is all 1994's. Modern: panels are
  drawn by `theme_panel` (the border and caption band in `TC_PANEL`,
  black, a 1-pixel outline and the line under the caption in
  `TC_PANEL_LINE`, the title in `TC_PANEL_TEXT` at the caption's left)
  and ignore activation; no window shows a system menu (wnd_hit gives
  HTCAPTION where the box was, menu_syscommand gets none, so Alt+Space
  beeps as for a window without one); a title drags its window (SC_MOVE)
  but SC_SIZE does nothing (border drags, the menu's Size) and a sizing
  border is a plain border to the mouse. An open drop-down list's
  highlight follows the mouse without the button (Classic: only with it,
  as in 1994). Panels at least CLOSE_MIN_W wide (Navigation, Online
  Help; not the watches, 50 wide) have a close box, HTCLOSE, tracked by
  `track_close`: it sends SC_CLOSE, which Navigation (6:1f22's
  WM_SYSCOMMAND) hands to the main window's exit question. Android has
  it in Classic too, 3 times as wide. IsDialogMessage makes Escape the
  same in a window that is no dialog, has the box and no Cancel button
  (Navigation, which in 1994 ignored it). The port has no minimise and
  maximise buttons in either interface; the game's own SC_MINIMIZE and
  SC_MAXIMIZE (its keys, the host window minimised) still work.
- **Sizing (Classic):** a window with a sizing border (WS_THICKFRAME,
  not a modal dialog) answers HTLEFT .. HTBOTTOMRIGHT on it (within
  NOTCH of a corner along a side is the corner) and the pointer becomes
  the host's sizing arrows there (SDL system cursors, input_cursor). A
  drag there, or the system menu's Size (the first arrow key on each
  axis picks the side, then 8 pixels a key), moves Windows 3.1's
  halftone outline, kept within the window's WM_GETMINMAXINFO tracking
  sizes; Enter, a click or the button's release applies it (WM_SIZE,
  WM_MOVE when the top-left corner moved, repaint), Esc puts it back.
  SC_MOVE uses the same loop (user.c `track_loop`). Of the game's
  windows Navigation sizes (at least 560x350; its WM_SIZE lays out its
  children and keeps the rectangle for INI Nav*), the watch only in
  width, IS_ICON and IS_SMART not at all (minimum = maximum), the
  windowed main window only as its WM_GETMINMAXINFO allows. Windows 3.1
  sent WM_WINDOWPOSCHANGED, whose DefWindowProc sent WM_SIZE and
  WM_MOVE; the port sends those two directly, as its MoveWindow does.
- **Geometry is 1994's:** window rectangles, client areas,
  SM_CYCAPTION (the game sizes IS_WATCH, IS_ICON, IS_SMART and IS_HELP
  from it) and hit-test codes outside the system menu box are the same
  in both, so the game lays out and draws exactly as in Classic; only
  what the port paints outside client areas and what the non-client
  mouse and keys do change. Giving panels no caption would have moved
  every client area up 19 pixels and made the game's own height sums
  wrong.
- **Not offered in Modern:** the system menus' game items (IS_ICON and
  IS_SMART "1/2x Scale", the windowed main window's "Main Menus"); the
  INI keys still set them, and the menu bar is also Game Settings,
  Display, App Menu.
- **Full screen (Modern):** `game_settings[interface].full` answers the
  game's [Inner Space] `Full` ("1" in Modern, the INI's in Classic):
  profile.c's `answered` table reads it as that value and drops the
  game's write of it (6:033e at exit), so Classic keeps the player's
  own. The game reads it once at start (6:0000), so it then makes its
  main window full screen itself (6:17e0, as with Full=1); switching
  interface while it runs is look.c's (`look_interface`). Its own toggle (a double
  click in the play area, 2:1046) does nothing in Modern
  (`game_settings[].fixed`), nor on Android; Classic has it with [Port]
  DoubleClick=1 (user.c `wnd_double_click_sizes`).
- **On screen (Modern):** a top-level window that fits is moved to lie
  wholly on the screen (`game_settings[].on_screen`, user.c `place`):
  1994 put the icon window at the screen's width less 48 (6:0000), 50
  wide, 2 pixels past the right edge. Classic keeps 1994's place.
- **Moving and sizing:** MoveWindow with repaint draws the frame and
  erases the background at once (`erase_now`), as Windows' SetWindowPos
  does, so the WM_PAINT after it does not erase what the game drew
  meanwhile: its main window's WM_PAINT draws the HUD (2:0970) before
  DefWindowProc, which left the HUD black after the double click in the
  play area until something else repainted it.
- **Switching** on OK repaints every frame (`wnd_repaint_all`). The
  oracle pins `Interface=Classic`.

## Settings screen (port/src/win/settings.c)

- **Not 1994's:** the port's own dialog for INSPACE.INI `[Port]`, in the
  look of the game's (DS_SETFONT Helv 8, as ENG_LANG.DLL's templates 100,
  666 and 999; the controls in the chosen theme, "Themes"). Its template is written in memory
  from a table: `options[]` (key, label, control kind, default, needs a
  restart) followed by pad.c's bindings (`pad_binding`). A control kind
  (check box, list of keys, path with a list of .sf2 files) is a struct
  of its control class and style, its width in columns and how it shows
  and reads a value; rows flow through two columns, each section in a
  group box. A new setting is one row of `options[]`; a new pad
  binding, one row of pad.c's table. A list of named values (the theme,
  the display's window, scaling and filter) is the CHOICE kind with a
  chooser: its choices, and for the display's the function that applies
  one (`video_set`), called for those rows on OK and at start
  (`settings_apply`). Port options and display share one group box and
  rows are 13 dialog units apart so the dialog stays within 480 lines.
- **Keys:** F11 (input.c `port_key`), and F9 for the game's Game Settings
  (its command 0xc0, as Alt+G): F12 is 1994's Strategy mode. 1994 uses F3
  to F9 only as cheat keys (g_951c), which then keep F9. Both can be put
  on other keys (`KeyPortSettings`, `KeyGameSettings`). F8 (`KeyBorder`) and the
  Border row switch the game's own [Inner Space] `Border` at once, as
  6:0b3e does after Display Options (look.c `look_border`).
- **Text:** Arial, not bold (DS_PORTFONT), 10 points at 480 lines and
  larger on larger screens, down to 8 where a page needs the room
  (settings.c `font_points`).
- **Older key:** Alt+P. MainAccel (ENG_LANG.DLL) has Alt+A, B, E, G, H, I, R,
  S, W, X, Alt + - =, F1, F2; the menu bar's letters are M, C, R, F, T,
  L (St&rategy's R in menu 102); the game's window procedure leaves
  WM_SYSKEYDOWN/WM_SYSCHAR to DefWindowProc, so in 1994 Alt+P beeped.
  It is taken where Windows would beep: DefWindowProc's WM_SYSCHAR and
  IsDialogMessage's WM_SYSCHAR without a mnemonic (the Navigation window
  is a dialog). FACTACCEL's Alt+P is Ship Factory's (FACTORY.EXE, not
  run by the port).
- **Pad:** Back + Start, a binding of two buttons in pad.c's table
  (`PadBack+Start=`). A button that is in a combination sends its keys
  when let go, unless the combination was made while it was held (Back's
  Escape is acted on at WM_KEYUP by the game, 11:7b7a, so it cannot be
  sent and taken back). New pad keys are read once no button is held, so
  a held button releases the keys it pressed.
- **Pause:** Game Settings (2:13b2 0xc0, 10:7f18) runs inside the game's
  WM_COMMAND, then restarts the frame clock (`now_ms`) and ignores keys
  for 500 ms (`g_3b94`). The settings screen comes from the port, not
  the game, so it pauses the 1994 way for another program: its window is
  another task (PORT_INSTANCE, as WINHELP.EXE's), so the game's idle
  check (2:11f8, on WM_TIMER, which the dialog's loop dispatches) stops
  the game and its music, and starts them when the main window has the
  focus again. GetCurrentTime and timeGetTime stand still while it is
  open (user.c `game_clock_hold`), so race times and timers count none
  of it, and the key-up of the Return or Escape that closed it is not
  posted (the game acts on Escape's key-up).
- **Keyboard page:** the keyboard's 29 controls do not fit beside the
  other rows within 480 lines, so they are a second dialog of the same
  machinery (a Page of rows; `run_page`), opened by Keyboard... and
  modal over the first; it writes its own rows on its OK. A chosen key
  is taken from the control that had it (`take_key`), as input.c's map
  gives a key to one control. Its rows are
  input.c's table (`input_control`), each a list of input.c's keys
  (`input_key_choice`, SDL's key names, Ctrl, Shift, None); 1994 keys
  selects every row's default. The label column is wider there (a
  kind's `label_w`). At 640x480 it is 640x430 or so in Modern.
- **Checked:** ASan/UBSan run in a wave: opened with Alt+P, changed with
  Space, Tab, Down and Return; opened with Back + Start, changed with X,
  Y and A; reopened and cancelled by Escape and by B. INI as expected, no
  findings in port/src/win (UBSan's misaligned and out-of-bounds reports
  are the generated game code's, as before).

## Keyboard controls (port/src/win/input.c; `[Port] Key<control>`)

The controls table is the keys the game reads in play: the main window's
key handler 11:6b64 (seg11c.c: WM_KEYUP Escape, R, P, F12, Caps Lock,
Return/Z, digits and F3-F9; WM_KEYDOWN Delete, A C D E F G H S T I Y U V
R M B W X Tab, + and -, Ctrl and Alt read with GetKeyState), the ship's
GetAsyncKeyState polls (seg11.c: Up, Down, Left, Right, Alt, Shift and
Space for the gun, Ctrl for the OverThruster; seg13.c: Return and Z) and
the joystick buttons' keys (11:7588). Names are the help file's
(`data/strings/help.txt`: Thrust, OverThruster, Shoot, Fire Weapon,
Perspective Shifting, the orders and Strategy mode commands); U and V
target a hazard and a defender (help lists "Hazard Target", "Defender
Target" without the letters; fn_11_772e's indices 4 and 5), so they are
named by their letter. B, + and -, Delete and the digits are left out:
their use is not certain.

Remapping is at the input layer: on_key turns a physical key into the
game's virtual key (`played`) before the key-state table, WM_KEYDOWN/UP
and so WM_CHAR, GetKeyState and GetAsyncKeyState see it; the game code
is untouched. What a key's down sent is kept so its up and repeats send
the same, whatever changed meanwhile (a dialog opening while it is
held). The map applies only while keys go to the game's main window: the
top-level window of the game's instance with no owner (Navigation, the
Watch and help windows and every dialog have the main window as owner),
with no menu loop (menu_running) and Alt up, so dialogs, menus and
accelerators keep 1994's keys. The pad's keys (input_key) are never
mapped. The table is read again on the next key-down after the settings
screen's OK (input_reload).

 `[Port] Window`, `Scale`, `Filter`, `Bloom`)

- **Not 1994's:** how the host window shows the 640x480 framebuffer. The
  game's `Full` (Display Options) is its main window covering the Win16
  screen and is untouched. Three tables in video.c, one entry per choice
  (INI value, label, what it does): `windows[]` (SDL_SetWindowFullscreen
  without a mode: borderless desktop fullscreen), `scales[]` (a function
  from the window's size to the picture's scale on each axis), and
  `filters[]` (sharp upscale first or not, the last step's scale mode,
  depths of scanlines, grille and glow). settings.c lists and saves them;
  `video_set` applies one at once.
- **Drawing** (`draw`, every present; no SDL logical presentation, the
  picture's place is computed, so the mouse maps through the same
  `place()`): the framebuffer is converted to an XRGB texture as before;
  Sharp draws it nearest, Smooth linear. SharpSmooth draws it nearest
  into a render target of the largest whole multiple n that fits, then
  that target linear to the final size (at a whole scale it is skipped:
  nearest is the same picture). Scanlines and CRT add, at the window's
  resolution: a 1 x h texture of row shades (a beam bright above a row's
  middle, dark at its lower edge: at 2x one bright and one dark line, at
  fractional scales uneven but without moire) stretched over the picture
  with SDL_BLENDMODE_MOD; for CRT a w x 1 texture of red, green and blue
  stripes (aperture grille, one screen pixel each) also MOD; then the
  picture again with SDL_BLENDMODE_ADD at 0.2-0.35 for the brightness the
  shades take (and a little bloom on bright lines). The shade textures
  are remade only when the picture's size changes. Everything is
  SDL_Renderer API, so it works on every backend (Direct3D 11/12, OpenGL,
  OpenGL ES 2 on Android, Vulkan, Metal, software).
- **Shaders (GPU effects, `[Port] Bloom`; src/effects.c):** SDL 3.4's
  2D renderer takes custom fragment shaders (SDL_CreateGPURenderState),
  but only its "gpu" backend (SDL_gpu on Vulkan, Direct3D 12 or Metal),
  and each backend wants its own format (SPIR-V, DXIL, MSL). The port
  ships SPIR-V only: GLSL in src/shaders, compiled by glslc at build time
  into `<build>/shaders/*.frag.h` (words included by effects.c; nothing
  binary in the repository). So effects run where SDL_gpu runs on Vulkan
  (Linux, Windows with a Vulkan driver, Steam Deck); DXIL (dxc) and MSL
  (SDL_shadercross or spirv-cross) would add Direct3D 12 and Metal.
  Without glslc or SDL 3.4, and on Android (OpenGL ES; SDL's Vulkan GPU
  renderer there is left for later), effects_none.c is built instead and
  nothing changes (checked: SDL 3.2.26 builds without warnings).
  The renderer is chosen with the window: SDL's default (OpenGL, Direct3D
  11, ...) as before, and a window can't move between graphics APIs, so
  a Bloom other than Off in INSPACE.INI, applied before the window is
  first shown (settings_start), makes a second hidden window with
  SDL_WINDOW_VULKAN and a "gpu" renderer whose device must take SPIR-V
  (SDL_PROP_RENDERER_CREATE_GPU_SHADERS_SPIRV_BOOLEAN), then drops the
  first (and its textures) and remakes the framebuffer texture; if that
  fails the first stays. Later changes apply at once on the GPU renderer
  and at the next start otherwise. The settings screen hides a list with
  one choice: video_choice offers Bloom's Light and Strong only when
  SDL_GPUSupportsShaderFormats(SPIRV, "vulkan") (checked once).
- **Bloom:** after the filter, from the framebuffer texture (not the
  filtered picture, so it is the same for every filter and window size):
  a bright pass (each pixel times smoothstep(0.6, 1.0) of its largest
  channel) into a target of half the picture's size (linear, so 2x2
  averaged), a 9-tap Gaussian (sigma about 2 texels, five linear
  fetches) across and then down between two such targets, and the result
  drawn over the picture's place with SDL_BLENDMODE_ADD and colour mod
  0.35 (Light) or 0.5 (Strong). Glow reaches about 8 framebuffer pixels.
  The UI keeps no glow: video_ui_source (set to user.c `wnd_ui_rects`)
  gives each frame the shown top-level windows' rectangles in
  framebuffer pixels (every window but the game's main window, whose
  frame, caption and menu bar are counted as four strips; past
  EFFECTS_UI = 16 the last holds the union of the rest). effects.c sets
  them as uniforms (src/shaders/ui.glsl, texture coordinates of the
  picture, so scale and letterbox do not matter): the bright pass is
  black inside them grown by 2 pixels (its half-size texels sample none
  of the UI), and the glow is drawn by glow.frag, which adds nothing
  inside them, so a dialog is exactly the picture without bloom.
  Vsync stays off and pacing is unchanged. Cost (present time per picture,
  `--frame-stats`, title screen, 1280x960 window, Xvfb; the only Vulkan
  here is Mesa's lavapipe, a CPU rasteriser, so relative only): OpenGL
  (llvmpipe) Sharp 4.7 ms, GPU renderer without bloom (SDL_RENDER_DRIVER=gpu)
  7.1, with Light 11.9, Strong 12.5-13; CRT 9.3, CRT and Strong 16-17. On
  a real GPU the passes are four small quads and one window-sized one.
- **Cost:** CPU work per picture is the 640x480 conversion, as before,
  plus a few draw calls. Measured with `--frame-stats` (present time per
  picture, title screen, 1920x1080 window, SDL's software renderer, the
  only one here (offscreen and Xvfb); relative only): before (logical
  integer scale) 2.5-2.7 ms; Whole/Sharp 2.3; Fit/Sharp 2.5-2.8;
  Stretch/Sharp 2.7-3.1; Fit/Smooth 4.4-5.1; Fit/SharpSmooth 5.1-6.1;
  Whole/Scanlines 10.5-14; Whole/CRT 13-14; Fit/Scanlines 18-23;
  Fit/CRT 21-25. On the software renderer Scanlines and CRT slow the
  game (each pass is a full-screen blend on the CPU); with a GPU they are
  three quads.
- **Window:** created hidden and shown by `settings_start` (startup.c
  `win_init`) once the options and its size and place (`WindowSize`,
  `WindowPos`) are set, so it does not flash at 640x480 first. (Shown
  only at the first picture, it had no focus in the oracle harness,
  which presents nothing, and SDL then ignored the virtual joystick.) The windowed place and size
  (not maximized, not fullscreen) are written on exit only if they
  changed since the first picture, so headless runs write nothing.
  Alt+Enter is taken in input.c before the key reaches the game: its
  Return is neither posted nor in the key state. The game's key handler
  (seg11c.c) acts on Return in WM_KEYDOWN/WM_KEYUP, which Alt+Return
  never was (WM_SYSKEYDOWN); seg13.c's GetAsyncKeyState(VK_RETURN) poll
  saw Return held with Alt before and does not now. Android keeps
  fullscreen (`platform_full_screen`) and defaults to Fit, as before.
- **Tests:** `--present-dump FILE.bmp` reads the drawn window back
  (SDL_RenderReadPixels) at exit; `--dump` and `--shots` stay the raw
  framebuffer.

## Screen size (`[Port] Screen=WxH`, experimental)

The game lays itself out on the Windows screen (GetSystemMetrics
SM_CXSCREEN/SM_CYSCREEN, GetDeviceCaps HORZRES/VERTRES, the main
window's client size, kept in g_90ea/g_0010), as it did on a 1994
display at 640x480, 800x600 or 1024x768. The port's screen is the
framebuffer: settings_screen (win_init, before gdi_init makes the screen
bitmap) sizes it from `Screen=`, 640x480 by default, and every
screen-size use reads it (the metrics, the desktop and default window
size of CreateWindow CW_USEDEFAULT, WM_GETMINMAXINFO, GetClientRect and
GetWindowRect of no window, the presentation's aspect, the mouse
mapping, `--dump`). The window starts at the screen's size.

Tried at 800x600, 854x480, 1024x576 and 1280x720, Border on and off
(title, desk, Navigation, briefing, a wave, a race, Game Settings): no
crash, nothing drawn outside the screen, mouse and dialogs where they
belong.

- **Lays itself out:** the frame (11:0afe tiles the circuit board and the
  bevel to any size), the play view g_1d30 (2:0ca4, the window less the
  frame and the 85-pixel panel), the panel (11:0afe: three layouts, below
  660, below 760 and from 760 wide, with larger SCORE digits and fonts;
  the text and weapon boxes take the extra width; 11:238e, 11:04ea,
  16:2e3c and 3:06ec switch fonts and texts at 700), the star field and
  objects over the whole view, the radar's view rectangle (it grows with
  the view), the desk (drawn to the screen; monitor text (w-63)/15),
  Game Settings and the other dialogs centred (9:1254, 16:2726, 16:2918;
  17:3929 200 left of centre), the title centred.
- **Keeps 640x480 sizes:** the briefing and debriefing (9:8934: at most
  620x460, centred), the title pictures (centred, black around),
  Navigation (6:1c72: INI NavLeft/Top/Right/Bottom, default 30,30
  560x350, at the top left), IS_ICON at IconLeft (6:0000, screen width
  - 48). 1994 behaved the same at 800x600.
- **Literals in game code:** 9:8934 (640, 620x460 caps), 6:62b6 (480: 10
  lines, fewer below), 2:088e (an x clamped to 640..760), 15:5962 (440,
  500), 16:1f78 (700), the panel tiers above. Others are world units, not
  screen (13:24aa radar colours by distance, 12:1f7a, 16:33a2, 16:0b4e).
- **Changes play:** the world is drawn 1:1, so a larger view shows more
  of it: about 550x300 at 640x480 with the frame, 640x395 without, 663x424
  and 800x515 at 800x600, 1185x544 and 1280x635 at 1280x720 (four times
  640x480's area). Enemies are seen, and targeted, from further away.
- **800x600** is the 1994 option worth keeping on its own: 4:3, about 1.7
  times the view, the larger panel layout (its text box cuts long lines,
  "SDi Speedw", as in 1994).
- **Widescreen, next steps:** 1280x720 (a whole 1.5x of 1920x1080 is not
  possible; 1280x720 is 2x 640x360 and scales whole to 2560x1440) or
  1024x576 with Border off already give a full-width view and a panel
  across the bottom. Left to do: a view size apart from the screen size
  (an override of 2:0ca4 that caps g_1d30, so the world in sight can stay
  close to 1994's while the picture is wide, or a 2x sprite zoom), the
  briefing and Navigation centred or scaled (overrides of 9:8934 and
  6:1c72 defaults), and the panel over the view (11:0afe draws it at
  g_8e5a = height - 85; drawn over a view that reaches the bottom, with
  the view not cleared under it).

## See-through black (`[Port] SeeThrough=1`; port/src/win/seethrough.c)

The game draws on the screen with no back buffer: each object is its
sprite cell copied whole (8:0b76, SRCCOPY, black around the shape), its
old place erased with black strips or the cell's margin; a fireball or
snowball (7:40c4) is ORed in each step at the head of a 6-place trail
(g_5eac), the places 4 and 3 steps old are ANDed with the 8x8 patterns
g_5ea8 (mostly black), the place 5 steps old is cleared black, and at
its end the six places and a 54 x 54 box are. So one object's black cuts
into the objects beside it and a growing trail into its own newer
frames; 1994 looked so (explosions in a recording of the original).

With the setting on, draw.c asks seethrough.c about each pixel a blit
puts on the screen. Each screen pixel keeps the object that drew it
(type << 8 | idx) and the step (7:0000) it did. The hooks
(port/overrides/signatures.txt) name the object drawing: 8:0b76 for its
whole run, 7:40c4 around the trail's clear (5 steps), its two fades (4
and 3) and the end's clear (0). While an object draws, a black result or
a PATAND is not written on a pixel another object drew in the last 6
steps, nor on one of its own drawn after the step named; its copies take
the pixels they write. Drawing outside the hooks (explosions, shots,
stars, the view's clearing, messages) writes as in 1994 and is not
looked at, so a pixel it covers can stay an object's for up to 6 steps.
Only while steps come (a running wave, steps under 250 ms apart): the
title, pauses and dialogs draw as in 1994. Black is the palette's
entries with 0, 0, 0, taken at each step. Off, draw.c writes every
pixel as before. Nothing in the game's
play reads the screen (the GetPixel of 13:54da places a sparkle).

, experimental; port/src/win/tween.c)

The game draws each step (7:0000, about 28 ms apart at 36 fps) straight
on the screen: no back buffer, objects erased by black strips of their
old place or by the black margin of their sprite cell. With Interpolate
on, a wave's play view is shown between steps with things at places
between their last two, as a picture of its own; the game, its
framebuffer and `--dump` are unchanged.

- Recording (hooks in port/overrides/signatures.txt): 7:0000 starts a
  step before the stars (`tween_step`; not in races, g_9320 6, nor while
  the Inner Demon's g_913a/g_913c are set); the sprite routine 8:0b76 marks its start and,
  at its end, if it drew on the screen (gdi_screen_drawn counts the
  screen's drawing), reads back the cell it drew at f_00 (f_22 square, a
  3x3 dot in mode 7) from the framebuffer, pixels outside the clip left
  out. That covers every ROP (SRCCOPY, the brush's MERGECOPY, mode 6's
  OR, the player's PatBlt 0xa000c9) and frame or bitmap changes: the
  pixels are the newest. The stars (8:158a, every second step) are read
  back the same way after they are drawn. Two steps of sprites and two
  star drawings are kept.
- The picture (`tween_picture`, from video.c's upload at each
  presentation): t = time since the latest step / the step's averaged
  length. In the play view (g_1d30): black, the stars at places between
  their last two drawings over two steps, then the sprites in the order
  drawn, each at the place between its place in the step before and the
  latest (matched by type << 8 | idx and the how-many-th drawing of it in
  the step; only in the latest step: at its place; more than 64 pixels
  apart: no motion). The camera needs nothing of its own: the places are
  on the screen. Then every non-black pixel of the real picture that the
  recorded drawing does not explain (not drawn by it, or drawn over
  after) is put back on top: shots, lines, debris, explosions, messages
  in the view, objects not drawn this step. Outside the view: the real
  picture.
- video_show presents once a refresh while t < 1, besides new
  pictures; vsync stays off. Without steps for 3 step lengths (pause,
  dialogs, other screens) the framebuffer is shown as before.
- Cost: 0.25 ms a picture (Release, 640x480, 2.3 GHz Xeon; 0.5 ms
  unoptimised), mostly three passes over the view.
- Limits: everything recorded lags one step (stars two) behind the
  game's picture, while shots and effects do not: a shot leaves a ship
  a step ahead of it. Sprites cut by the view's edge lose the cut part
  while they move. A sprite drawn twice in a step (a repaint between
  steps) is drawn once moving and once still. The view is assumed black
  (palette index 0). Checked: a wave's opening (moving ambulance, stars,
  turning and thrusting with the gun): no ghosts or flicker of sprites
  or margins in --present-frames sequences; one ASan+UBSan run through a
  wave with nothing in the new code.

## Cheats page (cheats.c)

"Port Settings: Cheats" does not change the game's state itself:
`cheats_poll` (each win_pump) posts the keys of 11:6b64 to the main window,
WM_KEYDOWN Delete for the codes (DS:951c), WM_KEYUP F3-F9 and 1-9 for the
rest, one each KEY_GAP ms and only while the game takes them (the tests of
2:0000's key case and the start of 11:6b64). Boxes that stay (codes
DS:951c, invulnerable DS:104c, wildcards DS:104e) show the game's state
and are sent a key only when it differs; Delete off clears DS:104c. After
MAX_KEYS keys without an end it gives up (an unregistered copy ignores
Delete).
