# Playing the work-in-progress PC port

The port is far from finished: about three quarters of the game's code is decompiled, and the
3D (drawn by the PS2's VU1) is not done yet. What there is can be played to see how far it goes.

## What you need

- Your own disc image of the European release (SLES-54624, version 1.00).
- The UPP launcher (`E:\UPP\UnifiedPortProject`, built with CMake: `build/release/bin/`), with the
  disc image added to its library.

## Build and install the port

```sh
py tools/pc_build.py --upp /e/UPP/UnifiedPortProject
py tools/pc_release.py --install /e/UPP/UnifiedPortProject
```

`pc_release.py` puts `sw2epc.exe`, its DLL and an `upp-port.json` into `build/release/sw2epc/`
and, with `--install`, has `upp-cli` copy that folder into the launcher's `ports/sw2e/`. Then
start `build/release/bin/UnifiedPortProject.exe`, open Samurai Warriors 2: Empires and press
**PLAY**.

To start it without the launcher:

```sh
build/pc/sw2epc.exe --disc "Iso/Samurai Warriors 2 Empire.iso" --games /e/UPP/UnifiedPortProject/games --data-dir build/pc/data
```

## Testing it (2026-12-01)

1. Build and install as above (`pc_build.py`, then `pc_release.py --install`).
2. Start the launcher (`build/release/bin/UnifiedPortProject.exe`), open Samurai Warriors 2:
   Empires, and in its options set **Renderer** (`display.renderer`) to **software**: the GPU
   renderer crashes after a minute or so for now (reported to UPP in launcher.md); the software
   one is slower but holds. Tick "Skip the opening logos and movie" to go to the title at once.
3. Press **PLAY**. Or from a terminal: `build/release/bin/upp-cli.exe launch sw2e`.
4. If something goes wrong, the log is `build/release/bin/user/data/sw2e/log.txt` (the
   launcher's user folder); it names the functions skipped ("not decompiled yet, skipped") and
   any crash with its stack.

## Save states (testing aid, 2026-12-01)

Getting to a battle takes many minutes of menus. A save state keeps the whole game at one moment
and a later run starts from it in a few seconds (`port/sw2e/save_state.c`):

- `--opt sw2e.save_state=build/states/NAME.sw2s` records what is needed and saves when
  **Select + L1 + R1** are pressed on pad 1 (keyboard: Backspace + Q + E), as often as wanted
  (each save replaces the file); `sw2e.save_frame=F` or `sw2e.save_scene=N` (after
  `sw2e.save_delay` passes, default 300) save once by themselves.
- `--opt sw2e.load_state=build/states/NAME.sw2s` starts the run there.

```sh
build/pc/sw2epc.exe --disc "Iso/Samurai Warriors 2 Empire.iso" --games /e/UPP/UnifiedPortProject/games --data-dir build/pc/data --opt display.renderer=software --opt sw2e.load_state=build/states/battle.sw2s
```

States survive rebuilds of the port (game functions are kept as their PS2 addresses), so a fix can
be checked from the same state. They hold the game's memory (game data): keep them in `build/`
(ignored by git), never in the repository. The whole VU1 / VIF1 state is kept (UPP's
`upp_vu1_state_save`), and the sound driver with the IOP memory; not kept: movies, notes playing
at the moment of the save; the music starts again from its beginning.

## Controls (UPP defaults)

A gamepad works as a PS2 pad (south = cross, east = circle, west = square, north = triangle).
On the keyboard: arrows = D-pad, **K** = cross (OK), **L** = circle, **J** = square,
**I** = triangle (back), **Enter** = Start, Backspace = Select, Q / E = L1 / R1, 1 / 3 = L2 / R2,
W A S D = left stick.

## Options

`--opt name=value` on the command line (the launcher passes its own options):

| option | default | |
|---|---|---|
| `sw2e.skip_movies` | false | skip the movies (also the launcher's `qol.skip_intro_movies`) |
| `sw2e.missing` | `skip` | a function not decompiled yet is logged once and skipped (returns 0); `stop` stops there (for testing) |
| `sw2e.music` | true | plays the music (LINKDATA.ANS) through upp_media's stream player |
| `sw2e.vu1` | true | runs the VIF1 / VU1 (the 3D) on upp_vu; battles run at about 60 % of full speed with it for now (`false`: no 3D, full speed) |
| `sw2e.save_state` | (none) | file for save states (see above) |
| `sw2e.load_state` | (none) | starts from this save state |

## What works, what does not (2026-12-02)

- Works: the opening movies, the title, the main menu, Empire mode set-up, the strategy map and
  its menus, turns (Proceed), the battle phase menu (Invade, the fief, the line-up), the battle
  preparation screen, battles (an invasion battle ran for 19,000 frames, over five minutes, without
  a crash); the 3D of battles (ground, buildings, characters) at about 60 % of full speed; the
  music.
- On the PC a picture whose bank is not loaded is not drawn (instead of crashing).
- Not yet: full speed in 3D battles, sound effects and voices,
  saving (the memory card reads as absent: play without saving), many functions that are skipped
  (`sw2e.missing=skip`): what they do is simply missing, and some may make the game crash or hang.
