# Playing the work-in-progress PC port

The port is a work in progress: all of the game's code is decompiled (non-matching for most of
it), the 3D and the sound run, but many paths of the game have never been tried on the PC and
some will crash or hang. What there is can be played to see how far it goes.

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

## Testing it (2026-12-04)

1. Build and install as above (`pc_build.py`, then `pc_release.py --install`). The installed
   version shows in `ports/sw2e/upp-port.json` (`0.0-dev+<commit>`).
2. Start the launcher (`build/release/bin/UnifiedPortProject.exe`) and open Samurai Warriors 2:
   Empires. The GPU renderer (the default) works since UPP 65aea64; the software one is not
   needed any more. Tick "Skip the opening logos and movie" to go to the title at once.
3. Press **PLAY**. Or from a terminal: `build/release/bin/upp-cli.exe launch sw2e`.
4. If something goes wrong, the log is `build/release/bin/user/data/sw2e/log.txt` (the
   launcher's user folder); it names the functions skipped ("not decompiled yet, skipped") and
   any crash with its stack.

Scripted or unattended windowed runs need `--opt system.pause_on_focus_loss=false`, or the game
pauses as soon as its window loses the focus.

## Save states (testing aid, 2026-12-01)

Getting to a battle takes many minutes of menus. A save state keeps the whole game at one moment
and a later run starts from it in a few seconds (`port/sw2e/save_state.c`):

- `--opt sw2e.save_state=build/states/NAME.sw2s` records what is needed and saves when
  **Select + L1 + R1** are pressed on pad 1 (keyboard: Backspace + Q + E), as often as wanted
  (each save replaces the file); `sw2e.save_frame=F`, `sw2e.save_scene=N` or
  `sw2e.save_word=ADDR=VALUE` (a game word holding a value; all three after
  `sw2e.save_delay` passes, default 300) save once by themselves.
- `--opt sw2e.load_state=build/states/NAME.sw2s` starts the run there.

```sh
build/pc/sw2epc.exe --disc "Iso/Samurai Warriors 2 Empire.iso" --games /e/UPP/UnifiedPortProject/games --data-dir build/pc/data --opt sw2e.load_state=build/states/battle.sw2s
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
| `sw2e.vu1` | true | runs the VIF1 / VU1 (the 3D) on upp_vu (`false`: no 3D) |
| `sw2e.field_resends` | 0 | how many times per game frame the vertical blank handler may re-send the last frame (field rendering). On the PS2 the re-send is nearly free (DMA and VU1 run beside the game); here it runs the emulated VU1 again for the same picture, so 0 keeps crowded battles near 60 frames a second instead of under 30. `-1` = every tick as on the hardware |
| `sw2e.memcard` | true | the memory card in slot 1 (the save folders); `false`: no card, as in the scripted test runs |
| `sw2e.save_state` | (none) | file for save states (see above) |
| `sw2e.load_state` | (none) | starts from this save state |

## What works, what does not (2026-12-04)

- Works: the opening movies, the title, the main menu, Empire mode set-up, the strategy map and
  its menus, turns (Proceed), the battle phase menu (Invade, the fief, the line-up), the battle
  preparation screen, battles with their 3D (ground, buildings, characters) at full speed (UPP
  c47f2d2), the end of a battle and the after-battle screens, the music, sound effects (Koei's
  IOP sound driver ported).
- On the PC a picture whose bank is not loaded is not drawn (instead of crashing).
- Saving: the memory card in slot 1 is the launcher's save folders (one folder per PS2 save
  folder, here `BESLES-54624-------0` in `<data dir>/saves`). Checked: the start-up creates the
  game data, saving from the strategy phase's SAVE entry, and after a restart Load Game brings
  the game back. A file is stored when the game closes it (each file replaced on its own).
- Not yet: paths never run on the
  PC (many events, rare menus) may crash or hang. Send the log when it happens. Checked
  headless: Free Mode (stage, officers, battle), the title's idle demo battle, Archives (officer model
  viewer) and New Officer (name, appearance, musou symbol).
