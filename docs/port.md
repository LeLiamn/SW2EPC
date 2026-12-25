# The PC port: memory model and code conventions

The port is a 64-bit program built on the launcher's runtime (see [launcher.md](launcher.md)). This
file sets how the decompiled C has to be written so that the same sources build for the PS2
(CodeWarrior, matching) and for the PC.

## Memory model

- **One 32 MB block stands for the EE's RAM.** The data segments of the player's own boot
  executable are loaded at their PS2 addresses inside it. The game's heaps and file buffers are
  allocated inside it too. A separate 16 KB block stands for the scratchpad (`0x70000000`).
- **Addresses stored in game data stay 32-bit PS2 addresses.** That includes fields, globals and
  table entries. Structure layouts and the save image therefore stay byte-for-byte as on the
  console.
- **Native pointers only live in C locals and parameters.**

`src/sw2e_mem.h` holds the tools:

| Name | PS2 build | PC build |
|---|---|---|
| `ps2ptr` | `unsigned int` | `unsigned int` (a PS2 address) |
| `PS2_PTR(a)` | `(void *)(a)` | `ram + a` (or the scratchpad) |
| `PS2_ADDR(p)` | `(unsigned int)(p)` | `p - ram` |
| `PS2_MEM(a)` | — | the address of a global at a fixed PS2 address |
| `PS2_GETP(T, a)` / `PS2_SETP(a, v)` | `*(T *)a` / `*(T *)a = v` | the pointer stored at PS2 address `a` (4 bytes), read as `T` / stored |
| `PS2_FUNC(a)` / `PS2_CODE(f)` | casts | the C function for code address `a` / the code address of `f` |
| `PS2_ANYPTR(o)` | `(void *)(o)` | for macros given either a pointer or an address held in an integer |
| `sw2e_uptr` | `unsigned int` | an integer as wide as a native pointer (alignment arithmetic) |

On the PS2 build these are plain casts, so the code CodeWarrior generates does not change.

## Rules for decompiled code

1. **A global or field that stores an address is a `ps2ptr`**, not a C pointer. Read it with
   `PS2_PTR(...)` (cast to the type you need) and store it with `PS2_ADDR(...)`.

   ```c
   extern ps2ptr g_0045D7FC;                       /* the sprite bank */
   #define BANK ((u8 *)PS2_PTR(g_0045D7FC))
   ```

2. **Structures keep their PS2 layout:** pointer fields are `ps2ptr` (4 bytes), never `T *`.
3. **No pointer is held in an `int`.** Write `u8 *p` for a local pointer, and `ps2ptr` when it
   is stored.
4. **Globals keep their `extern` declarations as they are.** The PC build rewrites them, see
   below.
5. **Tables of function pointers in PS2 data** (scene tables, callbacks) hold PS2 code addresses.
   On the PC they are looked up through a table generated from the function tags:
   `PS2_FUNC(addr)` gives the C function for a code address, `PS2_CODE(f)` the code address of a
   function (both plain casts on the PS2).
6. **Shared prototypes go in headers** (`src/sw2e_draw.h` for the drawing helpers), with full
   argument lists. See "Shared prototypes and stack arguments" in [code.md](code.md).
7. **Every file in `src/` includes `src/sw2e_protos.h`**, the prototypes of every function
   defined in `src/`. `py tools/make_protos.py` writes it from the definitions; rerun it after
   changing a definition.
   - **Types.** The header uses basic C types only. Types local to a file appear as `void *`.
   - **A file's own functions.** The prototypes are grouped by defining file. Each group sits
     behind a guard (`SW2E_FILE_UNIT_C` for `unit.c`). A hand-written file defines its guard
     before including the header, so its own definitions are not declared twice. Generated files
     do not define one, because they rely on the header for their own forward declarations.
   - **No local declarations.** Files no longer declare functions defined in another file. Every
     call is checked against the callee's real parameters:
     - an `int` holding a PS2 address is passed as `(T *)PS2_PTR(x)`;
     - a pointer passed to an `int` parameter is passed as `PS2_ADDR(p)`;
     - a float parameter gets a float value, never the bit pattern as an integer.
   - **When the original callers see a function differently.** Sometimes the callers of a file
     see a function differently from its definition. For example, `func_00117C90` masks its
     result to a byte, but `sound_front.c` does not mask it. That file then declares the function
     itself, on the PS2 build only:

     ```c
     #ifndef SW2E_PC
     #define SW2E_OWN_PROTO_func_00117C90   /* the original callers here see it this way */
     int func_00117C90(int a);
     #endif
     ```

     The header leaves out its own prototype of that function when `SW2E_OWN_PROTO_<name>` is
     defined. The PC build always uses the definition's prototype.

   Checking the calls this way found many definitions and calls that were wrong. They are listed
   in "Prototypes checked against the definitions" in [code.md](code.md).

- **PS2 floats have no NaN and no infinity.** `0 / 0` and `1 / 0` give a finite number, so the
  game normalises zero vectors without a test and gets a zero vector. On the PC the same code gives
  NaN, which then spreads: soldiers standing exactly on their goal got NaN positions, and later a
  route search without cells crashed. Wrap a length used as a divisor in `SW2E_NZ(...)`.
- **`min.s` / `max.s` read as integer code.** Ghidra writes them as
  `(int)f * (u32)(f < 24.0f) | (u32)(f >= 24.0f) * 0x41c00000`, which is wrong as C (it converts
  instead of moving the bits). Write `f < 24.0f ? f : 24.0f`.

## The PC build of the sources

`tools/pc_rewrite.py` copies `src/` to `build/pc/src/` and turns every `extern` declaration of a
global named after its address into an accessor into the memory block:

```c
extern int g_0045D7FC;            ->  #define g_0045D7FC (*(int *)PS2_MEM(0x0045D7FC))
extern u8 g_00669D60[0x300];      ->  #define g_00669D60 (*(u8 (*)[0x300])PS2_MEM(0x00669D60))
extern struct {...} g_007BF680;   ->  typedef struct {...} pc_t_007BF680;
                                      #define g_007BF680 (*(pc_t_007BF680 *)PS2_MEM(0x007BF680))
```

`sizeof` and `&` still work. The sources themselves are not changed, so matching is not
affected.

```sh
py tools/pc_rewrite.py --report
gcc -m64 -DSW2E_PC -std=gnu99 -fsyntax-only -Ibuild/pc/src build/pc/src/<file>.c
```

## The first PC build (2026-11-28)

`py tools/pc_build.py [--disc <image>]` builds `build/pc/sw2epc.exe` and writes
[pc_build.md](pc_build.md). It runs the steps below, in order:

1. Rewrites `src/` into `build/pc/src/`.
2. Compiles every file as 64-bit C.
3. Adds the port's own files (`port/sw2e/`, and `port/stub/` until the UPP runtime exists).
4. Turns every function that is not decompiled yet into a stop that names it.
5. Links the result.

Three more PC forms were added for this build:

- **Inline PS2 assembly** has a PC equivalent under `#ifdef SW2E_PC`, declared in
  `src/sw2e_pc.h`. These are the VU0 matrix subroutines and EI. The PS2 build keeps the
  assembly.
- **Function tables in PS2 data** (`extern R (*g_X[N])(A);`) hold PS2 code addresses. On the PC
  they are read through `sw2e_fntab()`, which turns each address into the C function with that
  address tag (`sw2e_func()`).
- **Single function pointers**, which the game sets itself, become ordinary PC variables.

## Where the code stands (2026-11-27)

- **All 137 files compile as 64-bit C** after the rewrite (`-fsyntax-only`, MinGW GCC 15).
- **Work left before the code can run on the PC**, measured by `pc_rewrite.py --report` and GCC:
  - **379 globals declared with a pointer type**, to turn into `ps2ptr` (rule 1).
    `event_test_menu.c` is done, as the example.
  - **62 tables of function pointers**, kept as they are for now (rule 5).
  - **3,305 casts between pointers and integers** (GCC's `-Wpointer-to-int-cast` and
    `-Wint-to-pointer-cast`). Each is a pointer held in an `int`, or a field that should be a
    `ps2ptr` (rules 2 and 3).
- Much of this can be converted by script. The rest is done file by file as the code is linked
  for the PC.

## Running on the PC: the second round (2026-11-28)

With the first Sony library replacements in place, the PC build boots the EU disc, starts the disc
reader thread, reads the LINKDATA headers and runs the game's start-up up to the first function
that is not decompiled yet (see [pc_build.md](pc_build.md)). Getting there needed the rules above
applied across the sources. Most of it was done by script and checked the same way each time:
every changed file still compiles with CodeWarrior, and no matching function changed
(fingerprints against the last commit).

- **Pointer globals (248) are 4-byte slots.** Each declaration became the form below. The PS2 build
  keeps the original declaration, so CodeWarrior sees the same code:

  ```c
  #ifdef SW2E_PC
  extern ps2ptr g_0045D540_a;
  #define g_0045D540 ((u8 *)PS2_PTR(g_0045D540_a))
  #define g_0045D540_SET(v) (g_0045D540_a = PS2_ADDR(v))
  #else
  extern u8 *g_0045D540;
  #define g_0045D540_a (*(ps2ptr *)&g_0045D540)
  #define g_0045D540_SET(v) (g_0045D540 = (v))
  #endif
  ```

  Assignments read `g_0045D540_SET(x);`. Arrays of pointers (117 declarations) are not converted
  yet.
- **Pointers kept in PS2 memory through macros** (the scratchpad's packet cursor `0x70000158`,
  the stage unit tables) use `PS2_GETP` / `PS2_SETP` the same way (`NAME_SET(v)`).
- **Casts between pointers and integers** follow rule 3 everywhere GCC can see them:
  - 471 pointer-to-`int` casts became `(int)PS2_ADDR(p)`;
  - 3,163 integer-to-pointer casts became `(T *)PS2_PTR(x)`, since an integer in the decompiled
    code holds a PS2 address;
  - 137 integer arguments passed to pointer parameters of the Sony replacements (memset,
    strcpy, sprintf...) became `PS2_PTR(x)`.

  GCC now reports no pointer and integer of different sizes.
- **Fixed addresses written as integers** (`(T *)0x70000000`, `(float *)(0x574E20 + k * 0x630)`)
  go through `PS2_PTR`.
- **PC data the game stores as an address** (string literals of the PC build passed as paths, for
  example) gets a 64 KB window at `0x50000000 + n * 0x10000`, so `PS2_ADDR` and `PS2_PTR` work on
  it too.
- **Code addresses passed as integers** use `PS2_CODE(f)`, and calls through them `PS2_FUNC(a)`.

Still to do on the same lines:

- Pointer fields inside structures that live in PS2 memory (rule 2). GCC cannot see these; they
  show up as crashes (the node lists of `ui_misc2.c` were the first, now `ps2ptr` links).
- The 117 arrays of pointers.
- `sprintf` replacement: a `%s` argument is read as a PS2 address when its value is below
  `0x02000000`. An integer passed on the stack can come with a garbage upper half; wrap such an
  argument in `PS2_PTR` at the call site.

## Running on the PC: the third round (2026-11-28)

The start-up now runs to its end, the scene manager enters the first scene (Initialize), and the
first frames are swapped: the display registers reach the runtime through `gs_privileged`. The
run stops in the save manager's start-up check (`func_002D9640`, the memory card messages).

New rules and tools, applied by script and checked the usual way (CodeWarrior compiles every
file, and no matching function changed):

- **Pointer fields in PS2 memory** (rule 2): `*(T **)(E)` reads became `PS2_LOADP(T *, E)` and
  writes `PS2_STOREP(T *, E, v)`, 445 sites. On the PS2 build both expand to the original
  expression. Macros of that form (34) got a `_SET` variant, and their assignments were
  rewritten. A pointer field moved by `++` goes through a statement expression on the PC only.
- **Structures holding pointers** that live in PS2 memory get `ps2ptr` fields (the IPU queue and
  pictures, the scene manager's functions, called through `PS2_FUNC`). Arrays of pointers get
  read/set macros (`PKT(i)` / `PKT_SET(i, v)` in `system.c`). The 117 arrays of pointers left are
  done as they come up.
- **Real prototypes for the Sony replacements.** `tools/pc_build.py` writes
  `build/pc/src/sw2e_sony.h` from the definitions in `port/sw2e/` and forces it into every
  source file. It also drops every other declaration of those functions from the build copy. The
  old-style declarations (`int func_X();`) passed integers into pointer parameters with an
  undefined upper half; now each call is checked. `src/` is not changed by this.
- **`PS2_PTR_PC(a)`**: an address held in an integer where the PC callee takes a pointer, while the
  PS2 callers declare the parameter as an `int` (PS2: `a` unchanged).
- **The IPU** (`port/sw2e/ps2_ipu.c`): a decode ends at once through the channel 3 handler, as the
  interrupt does on the console. The pictures are left black until the IPU decoder is written in
  C.
- **Crash reports:** the port writes the exe offset of an access violation
  (`[crash] access violation at exe offset ...`, then `addr2line -e build/pc/sw2epc.exe`).

## Interrupts and debugging input (2026-11-28)

- **The vertical blank handlers run behind a gate** (`port/sw2e/ps2_kernel.c`). The runtime's tick
  runs them at once only when every PS2 thread is waiting in a kernel call. Otherwise the running
  thread runs them at its next kernel call (`WaitSema`, `PollSema`, `SleepThread`, `sceGsSyncV`,
  `EI`), never while DI is in force. On the console an interrupt stops the running thread, and the
  game relies on that.
- **Function pointers kept in PS2 memory** (`extern void (*g_X)(...)`) are code-address slots:
  `g_X` calls through `PS2_FUNC`, and `g_X_SET(f)` stores `PS2_CODE(f)`. The PS2 build keeps the
  original declaration.
- **Scripted input:** `--opt sw2e.input=FRAME:BUTTON[+BUTTON],...` presses buttons on pad 1 for 6
  frames from each frame given (runtime frame count). Buttons: `up down left right cross circle
  square triangle l1 r1 l2 r2 l3 r3 start select`. Pad 1 counts as connected while the option is
  set, also without a window.
- **Pictures for checking:** `--opt debug.gs_trace=true --frames N` (a clean stop keeps the whole
  trace), then `upp-cli gs-trace <data>/gs_trace.bin --frames <dir> --buffer 40:8:0:512:448`.

## Movies and IPU pictures (2026-11-28)

- **The movie player is the port's own** (`port/sw2e/movie_player.c`), in place of the player
  linked in the executable (0x00107578-0x0010B2xx: disc streaming, IPU decoding, IOP sound). It
  keeps its interface: the parameter block at `0x00400C78` (sizes, vblanks per picture, the
  callbacks `begin`, `end`, sound header, stop test, frame, vblank) and `func_00107578(sector,
  size)`. It reads the PSS from the disc, demuxes and decodes it with UPP's `upp_media` library
  (the PSS demuxer, the SShd sound, the MPEG-2 decoder first written here), and per
  picture does what the original does: the picture goes into the drawing buffer, the frame
  callback draws the subtitles over it, after the vblanks the buffer flag at `0x00400CD0` flips
  and the vblank callback shows it; the stop test runs once per picture. The stereo SPU ADPCM
  sub-stream (0xA1) is decoded and pushed to the platform's audio, at most half a second ahead.
- **The MPEG-2 decoder** (written here from ISO/IEC 13818-2, now in UPP as `upp_media`,
  `upp/media/mpeg2.h`; SW2EPC no longer keeps a copy): main profile, 4:2:0,
  frame pictures with frame, field or dual-prime prediction, frame or field DCT, both intra VLC
  tables, both scans, both quantiser scales. Checked against FFmpeg on all 21 movies of
  `LINKDATA.CNS`: every picture decodes, 62 dB or more (the IDCTs round differently).
- **IPU pictures** (`port/sw2e/ps2_ipu.c`): when `src/ipu_picture.c` starts the IPU's output
  transfer, the picture sent on channel 4 is decoded as the IDEC command would (flags byte, intra
  macroblocks without slices, default intra matrix as `sceIpuInit` loads it) and written as 16 x 16
  RGBA tiles. Checked against FFmpeg's IPU decoder on both `ipu2` files (425 pictures, 66 dB).
  The title screen's animated background shows.
- **Debugging:** `--opt sw2e.skip_movies=true` ends each movie at once (runs that only need to
  reach a later screen).
- **Ending a run from any thread:** `sw2e_quit()` jumps back to `run()` only on the run() thread.
  Another PS2 thread (the movie player waiting in `sceGsSyncV`) wakes the run() thread and ends
  itself. `WaitSema` and `SleepThread` check the runtime's `stop_requested()`, so a run() thread
  waiting there leaves too.

## The main menu and the way into Empire mode (2026-11-28)

- **Reached:** after the title, Start opens the main menu: five entries turning on a closed
  Bezier path (13 control points at `0x0043FA40`), the scrolling band of warriors, the glow of the
  selected entry. Choosing Empire Mode leads to the scenario selection screen with its
  explanation window. Scripted with `--opt sw2e.skip_movies=true --opt
  "sw2e.input=500:left,560:cross,950:start,1150:down,1250:up,1400:cross"`.
- **Generated functions with a switch read as a call:** Ghidra turned three jump tables into
  calls through the table (`func_00383BB0`, `func_0038E8F0`, `func_00271A10`), which crashed on
  the PC. They are now written from the tables. No other generated function has that pattern.
- **MWCC note:** a macro parameter named `f` is substituted inside a float literal such as
  `16.0f` in the macro body; name macro parameters otherwise.

## Into Empire mode (2026-11-28, later)

- **Reached:** scenario, difficulty, game settings and the forces screen (choosing a fief) of
  Empire mode, scripted with `--opt sw2e.skip_movies=true` and a cross every 200 frames from frame
  1150 (Start at 950).
- **Pointer tables in PS2 data:** one-dimension arrays of pointers declared `extern T *g_X[N]`
  (officer names, text tables, loaded files) are now rewritten by `tools/pc_rewrite.py` at each
  use (`g_X[i]` reads a 4-byte PS2 address; `g_X[i] = v` stores one). Pointer fields inside
  `extern struct {...}` blocks of scene files use `SW2E_PFIELD(T)` / `SW2E_PGET` / `SW2E_PSET`
  (src/sw2e_mem.h), identical code on the PS2. Casts like `((u8 **)p)[k]` on PS2 data are still
  fixed one by one as they are met.
- **Crash reports:** outside gdb, `[crash] stack:` lists likely return addresses (for addr2line).
- **Later the same day:** the forces screen leads into the first battle of the Kawanakajima
  scenario (its set-up, 0x213B40, is the next function to write: battle code from here on).
  On the way:
  - **Jump tables read as calls:** some sources called a "function table" that was really a
    switch's jump table (entries inside the function). They are now switches, generated from the
    disassembly (cases that return a value, or ranges of the argument).
  - **Typedef'd function tables** (`extern EventFn g_X[N]`) become `sw2e_fntab` views in
    `pc_rewrite.py`, like the `(*g_X[N])(...)` form.
  - **Code addresses passed as constants** to function-pointer parameters go through `PS2_FUNC`.
  - **`*(T **)(e)` reads and stores** of pointers in PS2 data use `PS2_LOADP` / `PS2_STOREP`
    everywhere (same code on the PS2).
