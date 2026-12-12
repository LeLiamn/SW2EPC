# Scripted runs of the PC port

The inputs used for this project's long headless test runs, so that the launcher side can play
the same runs.

| file | option | what it does |
|---|---|---|
| `input_40k.txt` | `sw2e.input` | (with `--opt sw2e.memcard=false`: with a save on the card the menus differ, e.g. Empire mode asks Load Game / New Game) frame-timed presses: through the memory card message, Start at the title, then a cross every 200 frames up to frame 40,000 (Empire mode, first scenario, the opening event battle, then the strategy phase) |
| `input_kanto.txt` | `sw2e.input` | as `input_40k.txt` (same `--opt sw2e.memcard=false`), but on the scenario wheel (scene 0x13) three downs instead of the cross at 1750: the "Unification of Kanto" scenario (regional, 6 fiefs, 1561). With `rules_end_turn.txt` the turns run to 1565 at least; with the invade and fight rules a Kanto invasion battle starts at about frame 6,300 (11,000 with a GS trace) |
| (other scenarios) | `sw2e.input` | `input_40k.txt` with `,1750:cross,` replaced by N downs 60 frames apart from 1610 (`1610:down,1670:down,...`) turns the wheel N entries. N = 1, 2, 4, 5 and 6 were each run 12,000 frames with `rules_end_turn.txt` (2026-12-11): opening event battle, then turns on each scenario's map, no crash |
| `rules_end_turn.txt` | `sw2e.input_on` | strategy phase: takes the "end of turn" entry every turn; in the battle phase answers YES to "your territory is threatened, proceed anyway?" (screen 21, step 14). Undefended, the player ends up losing every region: the scenario ends (screen 30), the game goes back to the title and the frame-timed crosses start a new game |
| `rules_invade.txt` | `sw2e.input_on` | strategy phase: Proceed, then in the battle phase Invade, the first fief allowed (the cursor walks up, right, down, left until it is on one), a general for slot 0, the battle started; Start in scene 0x09's menu. Reaches the invasion's scene 0x09 at about frame 8,100 |
| `rules_defend.txt` | `sw2e.input_on` | battle phase with a threatened fief (the threat question, screen 21 page 14): answers NO, takes DEFEND (menu entry 1), walks the fief cursor to a fief it may defend, a general, then on through scene 0x09 to the defence battle, with `rules_fight.txt`'s moves in the battle. Made for a save state at the threat question; use with `--opt sw2e.input_stick=1` and an input script with no timed presses |
| `rules_fight.txt` | `sw2e.input_on` (put first) | battle (scene 0x05): moves and attacks in a loop (square / triangle strings, musou, orders with R1 / L1); use with `--opt sw2e.input_stick=1` so the scripted directions also push the left stick (the player then turns as well as moves). For a first battle of a new game, scene 0x09 shows a tutorial window: use `45D898=9:cross,triangle,start` instead of `rules_invade`'s Start-only rule |
| `rules_free.txt` | `sw2e.input_on` (after `rules_fight.txt`) | Free Mode set-up (scene 0x15): crosses through the stage screens (modes 2-5 of the work object +0x8E6C), in the officer list (mode 8) takes the highlighted officer, on each side's line-up (modes 6 / 7) opens slot 0 while it is empty (`0x7B6FE0` / `0x7B6FF0` = 0x19F) then goes up to slot 8 and starts. The work object was at `0x01ABD900` in these runs (pointer at `0x0045D7E4`): check it if the rules do nothing. Main menu: `700:cross,1000:start,1900:down,2000:cross` with a save on the card |
| `rules_new_officer.txt` | `sw2e.input_on` | main menu to New Officer by the menu cursor (byte `0x0076F3D7`: 0 Empire, 1 Free, 2 Archives, 3 New Officer), then in scene 0x14 a loop that types a letter, goes down to ENTER and back: it walks through the name, appearance and musou symbol screens. Start with `700:cross,1000:start,1900:down` |
| `rules_archives.txt` | `sw2e.input_on` | main menu to Archives (scene 0x0D), then opens the Archives entry whose index is in the third rule (`0x0073135A`, byte: 0 Officers, 1 Troops, 2 Gallery, 3 Weapons, 4 Growth, 5 Move Lists, 6 Mount Stats, 7 Policies, 8 Tactics, 9 Formations; the file has 1) again and again: in any open page (`0x00731334` = 1-14) a few presses, then back out. Start with `700:cross,1000:start,1900:down`. For the Gallery's Artwork / Events sub-pages change the in-page string to `cross,...` / `down,down,cross,...` |
| `rules_decree.txt` | `sw2e.input_on` | strategy phase: takes the "Decree" entry every turn (moves the cursor down to entry 2); with no order left (`0x0068F006`, byte = 0: entries 0-4 are off) ends the turn instead; answers YES to the threat question like `rules_end_turn` |
| `rules_joint.txt` | `sw2e.input_on` | battle phase: JOINT ATTACK (menu entry 2, page 12) when an allied force has asked for help (`0x0068F035`, one bit per force), PROCEED (entry 6) otherwise; then the fief, a general and on through scene 0x09 like `rules_defend`, with `rules_fight`'s moves in the battle. Help windows (`0x7BFDD8` > 24) are closed with cross. Changing entry 2 / page 12 / word `0x68F034` to 3 / 13 / `0x68F038` gives HELP ALLY |
| `poke_allies.txt` | `sw2e.poke` | at the turn's command menu, makes force 0 (the player in `empmap.sw2s`) allied (relation kind 1, bytes +0x2D + g of its force record, table `0x7B4010`, 0x78 bytes each) with forces 1-24, so that the computer forces' attacks ask the player for help. Run 2026-12-13 from `empmap.sw2s` with `input_40k.txt` + `rules_joint.txt`: an ally asked during turn 1's computer attacks, turn 2's JOINT ATTACK battle ran 12,000 frames. HELP ALLY requests (an attacked ally) did not come in five runs |

A rule is `ADDR=VALUE[&ADDR=VALUE...]:BUTTON,BUTTON...` (see `port/sw2e/ps2_pad.c`; `ADDR>VALUE`,
`ADDR<VALUE` and `ADDR!VALUE` compare instead; an unknown button name such as `none` presses
nothing); while a rule matches it replaces the frame-timed script. The words the rules look at:

- `0x7B4E4C`: the current Empire screen (16 = the turn's command menu, 21 = the after-battle /
  results screens);
- `0x7A2D60`: the step of that screen (0 = choosing an entry, 6 / 15 / 7-14 = sub-steps and their
  confirmation boxes);
- `0x7B9E59` (byte): the selected entry of the command menu;
- `0x7B5F30`: the invade command's step (1 fief, 2 line-up); `0x7B9980`: the selected fief;
  `0x7B98B8 + 4 x k`: 1 when fief k may be invaded; `0x7B95E8`: the line-up entry (8 = start);
  `0x7B95EC`: the officer list is open; `0x7B95FC`: the general's slot (-1 = empty);
  `0x45D898`: the current scene; `0x749A10`: scene 0x09's menu page;
- `0x7BFDD8`: frames since a help window opened (0 = none open; the game takes cross from 25 on);
- `0x7B9A04`: the yes / no choice of the question box (1 = no, the default). The box flips it
  while left or right is held, so the rule presses left until it reads 0, then cross.

## Command line

```sh
sw2epc.exe --disc <image> --games <UPP>/games --data-dir <dir> --headless --frames 40000 \
  --opt sw2e.vu1=false --opt sw2e.skip_movies=true --opt sw2e.input_hold=40 --opt sw2e.input_on_hold=12 \
  --opt "sw2e.input=$(cat tools/pc_runs/input_40k.txt)" \
  --opt "sw2e.input_on=$(cat tools/pc_runs/rules_end_turn.txt)"
```

`sw2e.vu1=false` keeps these long headless runs at full speed (the 3D is on by default since
2026-12-02). Add `--opt sw2e.trace_words=0x7B4E4C,0x7A2D60,0x7B5C90 --opt sw2e.trace_loop=2000` to log the
screen, its step and the date every 2,000 frames.

## Finding stack overflows

`SW2E_CFLAGS="-fstack-protector-all" py tools/pc_build.py ...` builds the game sources with stack
canaries; run under gdb with `break __stack_chk_fail`: the function whose canary broke is in the
backtrace. When nothing in that function writes there, put a hardware watchpoint on the canary
(`watch -l *(long long*)($rbp-8)`) while the function is live: the writer is usually a stack buffer
that Ghidra gave too small a size, or a PC pointer to a C local kept after the function returned.

