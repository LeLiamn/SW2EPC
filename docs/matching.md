# Matching functions

A function is **matching** when its C in `src/` compiles to exactly the bytes of the original
executable (relocated fields aside). Its tag then says so:

```c
/* 0x001E3D50, 0x1C bytes, matching. ... */
```

`tools/progress.py` counts tagged functions as matching instead of non-matching. The size in a
tag ends at the function's last instruction. The report adds the alignment padding after it:
`nop` words, up to the next 16-byte boundary. That padding is not code, and no tag could cover it
otherwise. The start-up code at `0x00100008` is assembly, so it is never counted.

## Compiler and settings

The game was built with Metrowerks CodeWarrior for PlayStation 2 (the executable names its back end
`MW MIPS C Compiler 2.4.1.01`, shared by several releases). Functions are verified with
CodeWarrior for PS2 **3.0.1 build 210 (2006-03-08)**; builds 198 and 205 give the same results,
older ones fewer matches (the 2.4 release saves `$ra` with 128-bit `sq`, the game with 64-bit `sd`).
Settings:

- `-O4,p` (level 4, optimised for speed: divisions by a constant become multiplications);
- `#pragma tailcall off` (the game never turns a final call into a jump);
- `#pragma no_branch_likely on` (the game never uses branch-likely instructions; this pragma
  exists from build 198 on);
- `#pragma opt_unroll_loops off` (the game's loops are never unrolled, although `-O4,p` would);
- default small-data settings (small globals through `$gp`, as in the game).

Using CodeWarrior for PS2 is done with the rights holder's written permission, for this
non-commercial project; the compiler is not distributed with the project.

## On decomp.me

The same compilers are available on decomp.me (platform PlayStation 2, preset
`mwcps2-3.0.1b210-060308`), which anyone can use to check or improve a function by hand:

```
py tools/decompme.py path/SLES_546.24 ADDR [ADDR ...]
```

writes `build/decompme/<ADDR>/` (git-ignored: the assembly comes from the game's executable):

| File | Paste into |
|---|---|
| `target.s` | "Target assembly" when creating the scratch |
| `context.h` | the scratch's "Context" tab |
| `code.c` | the scratch's "Source" tab, with `#pragma tailcall off`, `#pragma no_branch_likely on` and `#pragma opt_unroll_loops off` at the top |

Scratches are public on decomp.me.

## How the source has to be written

What makes the compiler produce the game's exact code, learnt so far:

- **Globals outside the small-data area are parts of larger objects.** CodeWarrior reaches any
  global of 8 bytes or less through `$gp`, but the game does so only for its small-data area
  (around `gp = 0x00464BF0`). `tools/group_globals.py` turns the scalar `extern`s of a file into
  structs covering their address ranges (old names kept as macros), padded beyond 8 bytes when
  only a small part of the object is known. When the real start of an
  object is known, model it from there: the system settings start at `0x00669D60`, and the code
  adds `+0x2C` to reach the pads' settings.
- **Flag bytes are bitfields** (first field = lowest bit): the game extracts them with
  `dsll32` / `dsrl32` pairs.
- **`if` / `else` statements, not `?:`**, where the game branches (and the branch order follows the
  condition as written: `if (flag == 0) a; else b;` and `if (flag) b; else a;` differ).
- **Locals change the order of loads and stores**: copying two fields through locals first
  gives "load, load, store, store".
- A symbol, not an integer cast, where the game builds an address with `lui` / `addiu`.
- Four different symbols when the same address is loaded four times.
- **Switch cases in the game's order** (read it from the jump table), empty cases written out
  when the table has them, and clamps written as `?:` (`x = v < lo ? lo : v`).
- **MIN / MAX macros** `MAX(a, b) ((a) > (b) ? (a) : (b))`, `MIN(a, b) ((a) > (b) ? (b) : (a))`;
  the game's random generator is an inlined macro, not a function.
- **A pointer to a struct member stays in a register** (`lui s0; addiu s0, +off`), where a pointer
  to a whole object is folded into each access: the options menu's state at `0x00731140` is one
  object whose members are the settings copies.
- **Controller values are `int` locals holding a 16-bit value**: `int pressed = (u16)(...)`. With
  `unsigned short` locals, the compiler re-extends them before each first use.
- **The shop's state is one object** (`0x00772DF0`-`0x007731A4`: skill, mount and hire offers,
  then the shop's variables): stores to an offer must be assumed to change the counts, and the code
  reaches the offers as `base + 0x280`.
- **Small helpers used only inside their file are `static`**: the compiler then knows which
  registers they leave alone, and keeps values in argument registers across the call.
- **Declaration order picks the registers**: when only the `s` registers differ, reorder the locals.
- **Several `return` statements**: a branch that ends with its own `return 0` gives a separate
  `v0 = 0` before the jump to the epilogue.
- **Inlined helpers have one buffer per function**: the message helper's 256-byte text buffer is
  a local of each caller, and a message without a name calls the formatter with two arguments.
- **The message boxes are indexed from their object's base** (`0x0068F3E0`), with the box offset in
  the load (`lbu 0x40D4(base + box * 0x128)`).
- **After reading the controller, the code uses the port number**, not the player argument,
  except where the argument register is never reloaded: `func_002A2110(player)` is called with
  `a0` still holding the argument (a call with no `a0` set-up passes the function's own argument).
- **A count used twice around a random draw is read into a local**:
  `int n = count; r = n != 0 ? random16() % n : 0;`.
- **List cursors read the count into an `int` local for the tests only**: the moves re-read the
  global (`(cursor + g_count - 1) % g_count`); `if (n <= 1) return;` before them, `cursor > 0` (not
  `!= 0`) for "not at the top".
- **Clamps against a count are `x > n - 1 ? n - 1 : x`**, stored even when nothing changes.
- **Branch order**: write the test the way the game branches (`if (mode >= 5) ... else ...`,
  `if (flag != 0) a else b`, `if (count <= 0)` where the game uses `bgtz`); byte counts compare as
  `> 1`, not `>= 2`.
- **An address inside the shop object is base plus offsets** (`g_00772DF0 + player * 0x140 +
  slot * 0x50`), in that order, not an array index.
- **Keep the slot of modes 5-8 as a small `switch`** (`case 5: slot = 0` ...): the game tests
  `mode == 8, 7, 6, 5`, and leaves the slot unset for other modes.
- **Small page objects are reached through a pointer**: when the game computes an object's
  address once and stores at offsets from it, write `u8 *page = (u8 *)&s_00749B9E; page[1] = 0;`
  (separate objects, not one big struct: check what the code clears with one memset).
- **Parameter types show in the narrowing**: an `andi 0xFF` before a call means the caller had an
  `int` and the callee takes a `u8` (and a function returning `u8` from an `int` result masks it).
- **Scratchpad words are constant addresses** (`#define g_70000154 (*(int *)0x70000154)`): an
  `extern int` goes to the small-data area and is read through `$gp`.
- **Check struct layouts**: `py tools/check_layout.py` checks that every `g_XXXXXXXX` field of a
  one-object struct sits at its address (relocations are masked by the matching check, so a wrong
  padding can stay invisible; the shop state had 4 bytes too many after `0x00773170`).

- **Flag bits are signed one-bit fields**: a test compiled as `lb` + `dsll32` + `dsra32` is a
  `signed char x : 1` bitfield (LSB first), not `& mask`; the unit files use a `Bits8` struct and
  a `BIT(o, off, n)` macro for them, for tests and for single-bit writes; `model.c` gives the
  actor's flag byte a `Bits8` member, and the scene files use `SBIT` / `UBIT` (signed or
  unsigned, by `lb` or `lbu`) on their flag bytes.
- **Officers are reached through the game state**: the code addresses officer `i` as
  `0x00693970 + i * 0xC0 + 0x100C0 + field` (a `lui 1` plus the field offset), not from the
  table's own address `0x006A3A30`.
- **`p != 0 ? x : 0`, not `p == 0 ? 0 : x`**: the branch order follows the written order.
- **Weapon.c was built with the loop unroller on** (`#pragma opt_unroll_loops on` in
  `src/weapon.c`).

- **Unit loops walk a struct pointer**: when the game reloads a unit's flag byte from the unit
  each time instead of keeping its address, the loop variable is a pointer to a struct with the
  flags as a member (`UnitFlags *` in `src/battle_units.c`), not a `u8 *`.

- **Members of a big object keep their offset in the instruction**: when the game writes
  `sw x, 0x1BD0(v1)` after adding the index to the object's address, write the access as
  object + index + offset (`*(int *)((u8 *)&obj + i * 4 + 0x1BD0)`), not as an array member.

- **Single-bit writes are bitfield assignments** (`((struct { u8 a : 6; u8 b : 1; } *)p)->b = 1`),
  and unsigned bitfield tests compile to `dsll32` + `dsrl32`.
- **Write pointer walks step by step** when the game stores as it goes (`out[0] = c; c += 0x14;
  out[1] = c; ...`), not as independent expressions.

- **A base kept in a register means a byte pointer** (StateStartUp.c): when the game loads a
  fixed address once (`lui s0` + `addiu s0`) and reaches every field from it, write a local
  `u8 *st = &first_field;` and the fields as offsets from it (`ST_AT(st, off, i)`). A pointer of
  the struct's own type to the known address is folded back into constants by the compiler.
- **Booleans that end up in a register come from inlined functions**: a test compiled as
  "set 0 / set 1, then branch on the value" (`slti v1` / `xori` and a `beq v0, zero`) is a small
  inline function or a variable (`int ok = a && b; if (ok)`), not an `if` on the expression.
- **One `return` per branch** when the game computes the return value at the end of each branch
  and jumps to a shared `jr ra`.
- **Check the size tag** when ours has an epilogue the original lacks: the function may go on past
  the tagged size (0x366030 was 0xF0 bytes, not 0xE0).
- **A loop the game unrolls by 4 or 5 needs the unroller for that function**: wrap the function
  with `#pragma opt_unroll_loops on` / `off` (outside the function body).

### Rules found in the 2026-12-07 pass (19.7 % -> 21.7 %)

- Range tests: `!(x < N) && x < M` keeps the tested value in a register where `x >= N` / `-1 < x`
  give `slt`/`xori`; `x >= N` gives `slti v0`, `N-1 < x` gives `at`.
- Booleans kept as values: `(x ? 1 : 0) != 0` (`sltu` + `beq`), `(!(x ? 1 : 0)) != 0`
  (`sltu`/`xori`/`beq`), `(v ^ 1) != 0`; a range flag in a register as
  `ok = 0; if (x < lo) ; else if (x < hi) ok = 1;`.
- `#pragma opt_loop_invariants off` stops hoisting addresses the original recomputes each pass;
  `opt_strength_reduction off` (sometimes with `opt_propagation off` / `opt_common_subs off`) gives
  plain array indexing; `for (g = n = 0; ...)` keeps a loop entry test.
- Casting an object's address through `(void *)` into a local (`ScCommands *t = (void *)&g_X;`)
  keeps its base in a register; `*(T *)(u + off)` instead of a `(u8 *)` cast macro on an operand
  that is already `u8 *`.
- Stack locals are laid out in declaration order (first at the highest address): reorder
  declarations and use the real array sizes.
- Declaring a table `const` lets loads move ahead of stores; making same-file callees `static`
  (matched first) lets callers keep t-registers across the call.
- First-found loops: `if (!f) continue; r = k; break;` then `return r;`.

### Rules found in the 2026-12-04 pass (15.6 % -> 19.7 %)

- `#pragma opt_propagation off` (in push / pop around the function) gives loops whose entry
  test against a constant start is kept (`slt` before the first pass instead of `blez`), and keeps
  `out++` pointer walks.
- A float argument the original moves into `f12` in the call's delay slot, after the a-registers,
  means the callee lists its float last: a per-file `SW2E_OWN_PROTO` with the real order and a
  call macro with a PC form.
- Objects the game reaches through one base register (`lui` + `addiu`, then offsets): a
  struct-typed unsized extern array or a local base pointer; a plain `u8[]` symbol is folded
  into each access.
- Strings of 8 bytes or less reached with `lui` go through an extern symbol in the PS2 branch (a
  C literal lands in `$gp` small data).
- Packet writes through an inline `q = put_qword(q, lo, hi)`; table copies and 16-byte `lq`/`sq`
  copies are struct assignments (16-aligned struct for `lq`/`sq`).
- Step handlers are `switch (step)` with the cases in label order, empty cases written out; an
  "empty then" on a test is a one-case nested switch; one exit through a result variable.
- `x >= 1.0f` gives `c.lt` + `bc1t`, `1.0f <= x` gives `c.le`; `!(a <= b)` gives `c.ole` + `bc1f`.
- Bitfields: MinGW lays mixed-width bitfields out the MS way; a struct like
  `{ u16 a:12; u32 b:11; }` needs a `#ifdef SW2E_PC` form (`u32 a:12`).
- Still unsolved: `min.s` / `max.s`, a read-modify-write of a non-gp global with a separate `lui`
  per access, a value kept in a caller-saved register across a call into another file.

### Rules found in the 2026-12-07 evening pass

- Pointer globals with a `#ifdef SW2E_PC` block (`_a` / `_SET` macros) that the original reaches
  with `lui` (outside the `$gp` range 0x45CBF0-0x46CBF0): change only the PS2 branch to
  `extern T *g_X[]; #define g_X (g_X[0])` (`#undef g_X` before a second declaration in the same
  file). The `_a` / `_SET` macros keep working. Read-only uses can also go through
  `(T)PS2_PTR(*(u32 *)PS2_PTR(0xADDR))`.
- Two pointer globals stored as one object: `u8 **t = (void *)&g_X; t[0] = ...; t[1] = ...;` in
  the PS2 branch ONLY. On the PC the globals are 4-byte PS2 addresses: storing native pointers
  through `t` overwrites the next ones (this broke the Empire map once).
- A static helper the original inlines: `static inline`.
- Byte to float: `(float)u8` takes MWCC's unsigned path; the game converts through `int`:
  `(float)(int)b`.
- (x, z) float pairs copied with `ld` / `sd`: a local `struct { float x, z; }
  __attribute__((aligned(8)))` and a struct assignment.
- Local arrays copied from a template in .data (`lui` + `lw` pairs to the stack) are initialised
  locals; with code addresses, an array of function pointers in the PS2 branch, the PC form
  under `#else`. Table copies of N words are struct assignments.
- One exit through a parameter (`param = ...; return param;`) when every branch ends in the same
  s-register; `n += f()` instead of a second local.
- Loops under `opt_propagation off`: no entry test = `k = 0; do { ... } while (++k < N);`, a
  `blez` entry test = `if (n > 0) do { ... } while (++k < n);`.
- Values read from bytes that the original never masks go into `u32` locals; clamps as
  `v = -100 < v ? v : -100;`; strided tables as `((T (*)[N])base)[i][j]`.

### Rules found in the 2026-12-08 pass (23.4 % -> 25.3 %)

- Locals: move every declaration to the top, merge locals that share one register in the
  original (often a parameter reused as a temporary), then try declaration orders. Stack arrays:
  the first declared gets the highest address.
- A callee whose result the original callers do not mask: declare it with an `int` / `u32`
  result for that file through `SW2E_OWN_PROTO_func_X` (PS2 branch); a changed return type in
  the definition can break callers in other files (check the full compare).
- Command fields read once and kept: a `u32` local at the top (a `u16` local adds `andi`).
- A 0/1 value the original sets by branches with the "1" block last: `if (x == 0) v = 0; else
  v = 1;` (`x != 0` comes out reversed).
- Code after an if/else that both branches reach: check whether a call the C has in one branch
  is shared in the original (several real bugs were of this kind).
- `lq a2` / `sq a2` 16-byte copies are Sony's inline-asm `sceVu0CopyVector`: not reachable in C, use
  the helpers of `src/sw2e_asm.h` (see "Inline assembly helpers").
- Confirm every match with `m.sh`: the aligned diff does not show register-only differences.

### Rules found in the 2026-12-10 pass (25.3 % -> 26.8 %)

- Commutative operands the original evaluates "the wrong way round" (`and mask, v` with the
  byte loaded first, `addu` order): `#pragma opt_propagation off` around the function plus locals
  in evaluation order (`v = s[k / 8]; m = 1 << (k % 8); return (m & v) != 0;`).
- `!(x != 0)` kept in a register (`sltu` + `xori`): `((x) != 0) ^ 1`; "any chooser returns
  non-zero" loops: `if (!f() == 0)`.
- A `break` out of a loop leaves a `nop` at the loop exit; a `return` inside the loop does not.
- Function tables copied to the stack with `lwc1`/`swc1` pairs are struct copies (`typedef struct
  { u32 f[N]; } FnN;`, `fn = *(FnN *)g_X`).
- `k = 0; if (0 < n) { init; do { ... } while (k < n); }` gives the original's loop preheader.
- A local stored with the same value in both branches of an if/else is one store after it.
- `(u32)1 << k`; passing `(int)x` to a `u8` parameter drops the mask; a reload the original has
  after a call: `*(int *)PS2_PTR(0xADDR)` instead of a struct member kept in a register.
- Helpers whose callers keep a-registers across the call must be `static` in the caller's file:
  moving the helpers into that file (with their macros) is fine when every caller is there.
- Writes through the scratchpad packet pointer (`u32 **c = (u32 **)0x70000158`) in a PS2-only
  branch reproduce the original's reloads of the chain pointer (gs_packet.c).
- Windows x64 passes parameters by position: functions called through tables keep the table's
  order (`(float dt, u8 *obj)`); a PS2-only `SW2E_OWN_PROTO` may give MWCC another order.
- Never shrink a stack array below the original frame's size to match (callees fill it).

### Rules found in the 2026-12-13 pass (26.8 % -> 32.3 %)

- Page handlers that read the pads by a port variable holding 0 (`port = player`, `PAD_HELD(ps,
  port)`), sometimes with a dead `held = PAD_HELD(0)` read the original keeps: write it out.
- s-registers are often given in reverse declaration order (the first local gets the highest sN).
- 0/1 values the original sets with real branches (`beq zero, zero` then `addiu x, zero, 1`): a
  pointer-typed ternary keeps the branches, `((int)((c) ? (void *)1 : (void *)0))` (PC: `(c) ? 1 : 0`).
- Passing a pointer instead of an `(int)` cast to a pointer parameter changes the argument set-up
  order; so does the parameter type of the callee's prototype.
- Pragmas left by earlier waves can be wrong: try the function without them too.
- `#pragma opt_loop_invariants off` keeps a base address (or a `& 0xFF`) recomputed inside a loop.
- `if (out != 0) *p = x; p++;` when the original advances the pointer on every pass.
- Ghidra's `long long` locals often stand for an `int` widened before a switch: `long long r = m;`.
- Bit clears as separate `&=` statements stop MWCC folding the masks.
- A `beq cond, zero, next; b end` pair is an `if (...) return x;` inside an inlined helper whose
  value the caller uses (`static inline`).
- Under `opt_propagation off`, a large constant (0x8000) may be shared between tests: compare one
  side unsigned (`held & 0x8000u`) to keep them apart.
- Second wave of the day (30.6 % -> 32.3 %):
  - a caller that masks arguments (`andi aN, sX, 0xffff`) for a callee defined with `int`: a
    block-scope prototype with narrow types in the caller, under `#ifndef SW2E_PC`;
  - untagged `static` helpers the original inlines need `static inline`;
  - `(float)(int)u8` instead of `(float)u8`; `>= 10` rather than `> 9` when the result is kept;
  - range tests as `return a && b;` (the `ok` variable form adds a nop in some functions);
  - a struct type for record fields stops MWCC sharing a field address it should reload;
  - declare stack arrays in the original frame's order (the first declared gets the highest
    address); a byte compared with `RANDOM()` goes through a `u32` local first;
  - a byte read several times through `b + 10`: a small struct view gives the original's reloads.
- Block-scope `extern` declarations are not rewritten for the PC (link error): declare globals at
  file scope.
- PC SAFETY (found by the in-game checks of this pass): a table of PS2 addresses (for example the
  portraits at 0x68F10C) must never be read through a native `u8 **` on the PC; keep `g_X[i]`
  (rewritten for the PC) in the `#ifdef SW2E_PC` branch.

### Rules found in the 2026-12-14 pass (32.3 % -> 33.5 %)

- Packets written through the scratchpad cursor (`u32 **c = (u32 **)0x70000158`, `*(*c)++ = w`) in
  a PS2-only branch fixed the most bytes this time (gs_packet.c complete, stage.c pass packets).
- An unrolled loop whose body reaches data from an object's start with large offsets, while the
  leftover passes use "symbol + offset": the original used a struct-typed global; declare the
  struct object in the PS2 branch only.
- Two loops reusing the same temporaries get the wrong registers: give each loop its own counter
  and pointer, then try declaration orders.
- `if ((n = f()) == 0) return 0;` lets MWCC fill the delay slot with the move and test v0.
- `o == 2 || o == 1` turned into a range check: `switch (o) { case 1: case 2: ... }`.
- `(int)(x | 0x10000000) | 0x100000` stops MWCC folding two flag constants; `1.0f / v` written in
  place (no temporary) for a reciprocal.
- A float constant must be the game's exact bits: write the decimal that rounds to it
  (`0.0019999999f` for 0x3B03126E).

### Rules found in the 2026-12-15 pass (33.5 % -> 35.6 %)

- Big functions far from matching are often plain logic slips: read the original's control flow
  first (switch fall-through, inverted branches, a call that belongs after the switch). Several
  matches this time were real behaviour fixes.
- "Tiny wrapper, big original": the original inlines a file-local helper; make it `static inline`
  (a test passed as a function pointer is inlined too).
- GS sprite packets (`func_00105860` + XYZ2 words): write XYZ as
  `zz | ((long long)x | (long long)((yy*0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10)` with
  `yy = y * 0x280 / 0x1E0 * 0x1C0 / 0x200`; the second corner's x through an `int xx` computed
  just before its store; grey colours as `g | g << 8 | g << 0x10 | a << 0x18 | K` with `u64 g`.
- Tables reached at +4 / +8 through separate `lui`/`addiu` bases are separate symbols
  (`g_00442034`, `g_00442038`), not offsets from one base.
- `daddiu sN, zero, imm` = a constant assigned to a `u8` local kept in a register.
- `andi 0xff` in both paths of a float-to-unsigned conversion: `u8 g = (u8)(f * 128.0f)`.
- `const` on a read-only table lets the loads move ahead of stores.
- Pad "ready" tests through the pad struct (`(ready & 1) ? (conn & 1) == 1 : 0`); plain u8
  globals let MWCC reuse a loaded byte the original reloads.
- `(u8 *)&struct_object` keeps one base register; an array symbol gets folded into each access.
- List windows that recompute `y + K + i*0x18` every pass: `#pragma opt_strength_reduction off`;
  the loop preheader is `if (n != 0) { f = flags; do ... while }`.
- A clamp giving `slti at` / `bne`: `MAX0(v) > n-1 ? n-1 : MAX0(v)`; `lv <= b` gives `slt at`
  where `b >= lv` gives `slt v0`.
- Stores to a local array the C never reads: a callee got the address of its last element.
- Blockers met again: Sony inline-asm matrix copies (`lq`/`sq` on a2..t1), helpers that must be
  static but are called from other files, values kept in caller-saved registers across calls into
  other files, `min.s`/`max.s`.

### Rules found in the second 2026-12-15 pass (35.6 % -> 36.6 %)

- Repeated `U32(p, off)` / `S32(u, off)` macro reads across calls make MWCC keep `p + off` in
  extra saved registers (`addiu sN, base, off`). A declared local pointer to a struct view
  (`struct {...} *w = (void *)u;`, then `w->field`) removes them; an inline cast does not.
- `(u8 *)&struct_object` as a base local keeps the base in one register (`&g_X` of an array
  symbol does not).
- A parameter spill slot that is too high: copy the parameter into a local and use the local.
- A byte local just below a small stack array: `struct { u8 pad[7]; u8 b; short a[4]; }`.
- A loop bound giving `slti at` instead of v0: try `i <= N-1`.
- Inner switches: cases in label order; a switch with no default when the original has none.
- Step handlers: `if (f() == X) call();` usually wraps only that one call; the message and
  `step++` after it run every time.
- `opt_strength_reduction off` / `opt_propagation off` / `opt_loop_invariants off` in a push/pop
  pair fit single functions whose loops keep `base + i*K` recomputed or a value reloaded.
- A float product: go through a temporary (`float v = ...; x += (int)(v * sx / 20.0f);`).

### Rules found in the 2026-12-17 pass (36.6 % -> 38.6 %)

- MWCC builds a jump table only when most of the case range is listed: sparse event switches
  need every other event written out as an empty case.
- A nested `static inline` (an inline calling an inline) is not inlined: write the inner one
  out. Helpers inside another inline call's arguments are not inlined either: compute them into
  locals first.
- `ok++` (or a `void *` ok) instead of `ok = 1` keeps a branchy range test MWCC would turn into
  `slt`/`xori`.
- `lwc1`/`swc1` copies mean a struct of floats; an aligned(16) struct copy gives `lq`/`sq`.
- A value the original reloads where ours keeps it: read it through a different symbol or base
  (`g_00669D60 + 0x58`), or `*(volatile int *)&g_X` at that use.
- Cursor bytes declared `char` are read as `*(u8 *)&g_X` (lbu); callees whose u8 arguments are
  loaded late in the call set-up take `unsigned char` parameters.
- Options pages number entries from a base: `switch (cursor + 13)`, `cursor + 19 == 21`.
- `if (n > 1)` gives `slti at`, `>= 2` gives `slti v0`.
- Accessor functions the original calls must stay calls, not global macros.
- Struct copies of 13 words or more come out as copy loops.

### Rules found in the second 2026-12-17 pass (38.6 % -> 39.7 %)

- Callee parameter types decide how the caller sets up arguments: a `u8` value is loaded
  straight into its argument register only when the callee takes `unsigned char` (else
  `lbu` + `daddu`). When the original callers of one function disagree, give each file its
  own prototype for the PS2 build.
- Countdown loops copying `lb`/`sb` or `lw` pairs are struct copies (`typedef struct { u8
  b[N]; }`); a table copied with `lw` and read with `lbu` later is still an int table.
- A u8 value spilled with `sq` and masked with `andi` at every use should be a `u8` local; a
  byte local masked at every use but stored with `addiu` may be a `u16`.
- A float clamp `c.le` + `bc1t` is `(int)(16.0f > x ? x : 16.0f)`; `v += x; v *= 0.5f;` keeps
  the original `mul.s` operand order where `(v + x) * 0.5f` does not.
- `x = a ? b : c;` assigned to a variable and stored at once gives the tail-merged if/else.
- A compare chain with no range test is a switch: `==` if-chains on adjacent constants become
  an `sltiu` range test.
- A function that switches again on the same value inside its cases inlines a helper with its
  own switch.
- Fields reached by one `lui` each are separate symbols: unsized arrays keep them out of $gp.
- Unit fields are often reached from a base (`u + 0x1E0`); writing some uses as
  `BIT(u + 0x19C, 0, 7)` stops MWCC keeping one address in an s-register.
- `(float)(u32)(u8)f()` gives the `andi` + `bltz` unsigned conversion.

### Rules found in the 2026-12-18 pass (39.7 % -> 40.4 %)

- Generated (Ghidra-shaped) functions often match once rewritten straight from the disassembly:
  switches with the original case order, symbols instead of constant addresses, small `static
  inline` range tests, then a search over declaration orders.
- Some float functions take their floats in the middle or at the end; the parameter order
  changes how callers evaluate their arguments.
- A byte table reached as `lui`/`addiu` of a base plus a large `lbu` displacement needs a
  struct-field view (`((T *)base)->t[i]`); array forms fold the offset into the relocation.
- Scene-manager leave tests the original reloads after the first store: read only the first
  test's fields through `volatile`.
- Once a static callee matches, its callers in the same file can keep values in a-registers
  across the call: match callees first.
- A `volatile int done[4]` places a stack flag below the arrays where a single volatile int
  does not.
- Several strength-reduced expressions in one loop: one induction variable each in the `for`.
- `#pragma scheduling off` is ignored; the working form is `#pragma schedule off`.
### Rules found in the second 2026-12-18 pass (40.4 % -> 41.1 %)

- Moving a helper into the file of its only callers and making it `static` lets those callers
  keep a- and t-registers across the call as the original does: this unlocked whole groups
  (Empire command steps, gallery unlock wrappers, event and sound helpers).
- Scene functions match when they use the same macros as the original (leave, then go to the
  next scene) instead of writing out their net effect, with volatile reads of the scene
  manager fields the original reloads.
- A truth value the original keeps in a register (`sltu` then `beq`) comes from
  `if ((u8)(x != 0))`.
- `#pragma opt_common_subs off` around one function can be the whole fix.

### Rules found in the 2026-12-20 pass (41.1 % -> 41.6 %)

- A long if / else-if chain on one value that the original compiles as a compare chain in
  reverse label order is a `switch` with its cases in label order and empty cases written out
  (no jump table involved). One 1.5 KB dispatcher matched this way.
- If a callee masks its own parameter (`andi 0xffff` at its start), the original declared that
  parameter `u16` / `u8` and its callers pass the register unmasked.
- Packet writers whose returned pointer is built in separate +0x10 steps store through `u64 *`
  (`d[0] = lo; d[1] = hi; return d + 2;`).
- Word-by-word copies from a data address into a stack array, one `lui` per word, come from an
  initialised local array (`int t[4] = { ... };`, values read from the executable).
- A small static helper that the original inlined, with its loop variables declared in the
  caller between the others, is a macro using the caller's variables.
- Taking a base from the same object (`(u8 *)&s_X + offset`) instead of a separate symbol
  changes the compiler's alias decisions, and with them the load and store order.
- Smaller shapes: a one-bit bitfield set as `b = f ? 1 : 0`; a shift in its own statement
  (`a = x; a <<= 24;`); `ok = a && b;` instead of `ok = a; if (ok) ok = b;`; an offset added as
  an integer (`(int)off + (int)p`) for the original's `addu` operand order; a static callee
  defined before its caller.

### Rules found in the 2026-12-23 pass (42.1 % -> 43.4 %)

- Window box set-ups: write the stores in each box's field order, and put back into both
  branches the stores Ghidra hoisted out of an if/else.
- A value compared with a random number is loaded before the random call with a comma
  (`if (c = t[k], RANDOM() % 100 < c)`); a call result the same way.
- Stack arguments the original reads again at each use (9th and later parameters) are read as
  `*(volatile T *)&param`; a byte the original reloads is a `volatile` read too.
- A result copied into v0 at a shared exit comes from one result variable set on every path and a
  single `return`.
- A store through a local pointer copy (`u64 *p = (u64 *)q;`) stops the compiler folding the
  stores into stack offsets.
- `opt_common_subs off` stops the compiler reusing a parameter still in its a-register for the
  first call; the load type of an argument (`int` vs `u32`) decides which argument goes in the
  delay slot.
- Moving a callee next to its only caller and making it `static` keeps paying off: nine more
  functions matched this way in this pass alone.

### Rules found in the second 2026-12-23 pass (43.4 % -> 44.9 %)

- When the original emits `addu index, base`, write an array subscript
  (`((int *)(p + off))[i * k]`); pointer arithmetic `p + i * k` always puts the base first.
- An argument `y + K` that the original computes into an s-register in a call's delay slot was
  assigned to a local just before the statement (one local reused across calls works).
- Two `?:` call arguments are evaluated right to left by MWCC: precompute them into locals in the
  original's order.
- Packet writers: one small `static inline` helper per chunk (four words, a qword, a GIF tag with
  its A+D pairs, a sprite), each returning the advanced pointer.
- A dead read the original keeps (an unused pad test) survives with
  `#pragma opt_dead_assignments off` around the function.
- A word table copied from data into a stack array, one `lui` per word, is an initialised local
  function-pointer (or int) array.
- Window box stores: case bodies in jump-table body order, then per box from x, y, w, h, step,
  alpha 1, to x, y, w, h, alpha 2, count; negative halfwords stored through `short`.
- Ghidra-shaped generated functions (pad and menu handlers, sprite drawers, box set-ups) often
  match outright once rewritten from the disassembly with real symbols instead of constant
  addresses: most of this pass's bytes came from such rewrites.

### Rules found in the third 2026-12-23 pass (44.9 % -> 46.1 %)

- A small inline helper that takes pointers to the caller's locals (`&v, &lim`) keeps them in
  memory: make it a macro on the caller's variables.
- Register rotations among locals: drop the initialisers, one declaration per line, assign in
  statements, then search declaration orders; copying a parameter into a local helps too.
- A value only passed on as a PS2 address is better typed `int` than as a pointer.
- Initialised local structs copy field by field in declaration order: give colours separate byte
  fields, not a `u8[4]`.
- Convert a byte to float as `(float)(int)b`.
- Two adjacent tables the original reaches as one object are written through one symbol with
  offsets; a field at a small offset from a table symbol needs `p = &tab[i]; p->field` so the
  offset is not folded into the relocation.
- A loop entry test the original keeps (with a `nop` after the loop) comes back with
  `#pragma opt_propagation off` (plus `opt_loop_invariants off` when constants get hoisted).
- A base pointer local set before a loop (`u8 *c = g_X;`) reproduces bases the original keeps
  in an s-register.
- `x > K - 1` instead of `x >= K` when the original has `slti at`.
- `match.py` masks relocated immediates: when several stores go to one symbol, also check the
  relocation order against the original.

### Rules found in the 2026-12-24 pass (46.1 % -> 51.6 %)

- **A match with masked relocations is not enough**: a function can have the right instructions and
  still use the wrong global, callee or store order. Comparing the relocated addresses with the
  original found about fifty older matches of that kind. Almost all were harmless (four equal colour
  words stored in another order, `switch` bodies in another order), but two read the wrong global:
  0x0027F2B0 (the map objects' time step is 0x0045D554) and the 0x003C3360 family (0x0045D824).
  Every match is now checked this way.
- The bodies of a `switch` go in the order of the addresses in the jump table, not of the labels.
- `a[3] = a[2] = a[1] = a[0] = v` stores a[0] first: write the chain from the last element.
- `extern const` on a read-only table lets its loads move above the stores of the stack arguments.
- A loop entry test kept on constants (`slti at` right after `s = 0`) means `opt_propagation off`,
  often with `opt_strength_reduction off`.
- `opt_loop_invariants off` changes the order of the values set up before a loop;
  `opt_lifetimes off` changes the register order; `opt_dead_assignments off` keeps dead temporaries.
- `optimize_for_size on` around a function removes the extra alignment `nop` of a loop.
- An if/else that joins inside a loop is padded with a `nop`; a `?:` is not.
- `if (helper(x) == 0)` gives `slti v0; bne v0`, `!helper(x)` gives `slti at; beq at`.
- An explicit `return;` at the end of an if branch gives the `b` to the `ld ra` of the epilogue.
- `y + K + i * step` (not `y + i * step + K`) gives one walking register per line.
- `r = f(); r *= i; r /= 10;` as separate statements fixes the operand order of the multiply;
  `a - -b` restores the original `addu` operand order.
- Drawing code: a shared local `x` set just before each call, after the first font colour store.
- A callee that only its neighbours call is static and must be defined before them.
- When registers rotate and no declaration order helps, give each loop its own variables, or reuse
  a dead one.

### Rules found in the second 2026-12-24 pass (51.6 % -> 54.3 %)

Loops:

- An enum loop index (`typedef enum {A, B, COUNT} Idx; for (i = 0; i < 2; i++)`) keeps the constant entry test
  (`slti at; beq at`) and stops strength reduction, without the pragmas used before. Try it first.
- Without an enum, that shape needs `opt_strength_reduction off` and `opt_propagation off`. No entry test at all is a
  `do {} while`; a value loaded after the entry test is `if (m) { home = ..; do {} while (m); }`.
- One counter per loop (`u8 i, j`), not one variable used again; the declaration order then picks the registers.
- The order inside the `for` init list sets the instruction order. `for (;;) { if (end) break; .. }` is not rotated.
- A count reloaded at the test and in the body: `volatile` read in the loop test only.

Conditions:

- `sltu; xori 1; beq` in an inlined test is `((f & mask) ? 1 : 0) ^ 1`; `!(f & mask)` collapses into one branch.
- `return cond ? 1 : 0;` in an inline gives `sltu v0,zero,v0; beq v0`; `!= 0` does not.
- `bne x; nop; b epilogue+4` is `if (A || B) return;`.
- A compare chain whose cases share their return bodies is a switch with ascending labels.
- Clamps: `t = t < 0 ? 0 : t;` and `if (t < 0) t = 0;` allocate registers differently. Float clamps are written
  `m > x ? x : m`, not `m <= x ? m : x`.

Addresses and tables:

- `((Rec *)(g_T + id * 8))->field` gives `lbu off(reg)`; `(g_T + id * 8)[off]` folds the offset into the symbol,
  and only a check of the relocated addresses shows the difference.
- `g_T[(u32)(i)]` with `i = id + 0xD9` keeps the `addiu` before the shift; an int index folds it into the address.
- `((u8 (*)[0x128])g)[k][0x40D3]` keeps a base register and a large offset.
- `addu index, base` is `&((int *)((u8 *)sel + 0x30))[side]`. `t = (u32)q + t` gives `addu v,q,t`.
- Two equal expressions kept in two registers: give one another type (`(int)((u32)y + 0x1C)` beside `y + 0x1C`).
- Small structs copied with `lwc1/swc1` are struct assignments, also for one int or two ints.
- A one-word flag in small data is a real `extern int`, not a cast `u8 []`.

Calls:

- `a0` kept across a call needs a **static** callee in the same file; being defined earlier is not enough.
- The order of the float constants before a call follows the callee's parameter order: a packet pointer placed first
  in the prototype changes it (same registers, so the callee does not change).
- Inlined table look-ups copy their u16 arguments to int locals first.

Sprite packets:

- Write the full coordinate expression at every store (macros) and let common subexpressions be shared.
- Pass the corners through a `static inline` (p, x, y, x1, y1, z) but keep texture, colour and UV stores in a macro.
- `opt_lifetimes off` and two or three sprite pointers used in turn give the s2/s3 alternation.
- Texture sizes and rows go through a local (`w = *(u16 *)p - 1`, then `(w * 0x10 | 8)` in the packet word).

Arithmetic:

- Splitting a float expression into statements stops the fused `madd/msub`.
- A flag byte changed with plain `ori/andi` is `x |= 1 << (k % 8)`, not a bitfield.
- `(unsigned long long)add + get()` gives `dsll32/dsrl32/daddu`; `(u8)d` on an int gives a new `andi` at each use.
- `opt_dead_assignments off` alone can fix the prologue order.

### Rules found in the third 2026-12-24 pass (54.3 % -> 55.8 %)

Types:

- Replace cast macros (`PTR(p + o)`, `U8()`, `F32()`) on a saved pointer by a local struct pointer (pointer members as
  `SW2E_PFIELD`): the compiler stops keeping field addresses in s-registers. This gave five functions of `unit_setup.c`.
- A local of an enum type (`typedef enum { FLAG_OFF, FLAG_ON } Flag;`) is not constant-propagated as an int is: flags that
  are never set, loop bounds and range tests kept as branches.
- `andi` before an argument: the callee's parameter is `u8`, even when the callee itself matches with `int`.
- `slt v0; beq v0` in place of `slt at`: the comparison comes from an inline returning `u8` or `u32`.

Registers:

- s-registers follow the declarations backwards: the last declared gets the lowest. Splitting a variable used twice, or
  merging two locals into one, fixes many swaps.
- `base = B; base += k;` in two statements keeps a separate `k * size` induction variable.
- An argument kept in t2 across a call: the callee is static in the same file.
- Spilled locals: a u32 takes a 16-byte slot, an int takes 4 bytes, in declaration order.
- `rec[k + 6]` and `(rec + 6)[k]` load in a different order in a comparison.
- `mul.s` operand order: pass through an inline `times(s, x)`, or load into another float local first.

Branches and loops:

- `return X;` and `break;` to a shared final return, inside switch cases, give different code: try both.
- `switch (x) { default: return; case 1: break; }` gives `beq x,1; b epilogue`.
- A trailing `b +1` after an if/else chain is an inline helper that returns in each branch.
- `if (x) { f(); return; }` chooses the branch whose delay slot holds the epilogue's `ld ra`.
- `j = k + 1; if (j < n) { q = &l[j]; do { .. } while (j < n); }` for an inner loop.
- `float *t = &a->now;` before a test puts the `addiu` in the branch's delay slot.

Pragmas:

- `optimization_level N` resets the other switches: put it before them.
- `opt_dead_assignments off` stops a loaded byte being used again across blocks. `optimize_for_size on` matched one
  small function.
- Old `opt_common_subs off` / `opt_loop_invariants off` wraps were often the only thing left wrong: try without them.

Drawing code:

- Text and font settings whose stores each have their own `lui`: one symbol per address, not one array.
- The rank of an item (`bgez; andi 3; beq; addiu -4; andi 0xff`) is an inline returning u8 with `r = k % 4`.
- A `/ 10` loop with no effect near the top of a price drawer is an inlined digit count whose result is not used.
- Window boxes: one symbol for the box object, `const` rectangles for the layout, h, w, y, x loaded before the stores.

### Rules found in the fourth 2026-12-24 pass (55.8 % -> 57.4 %)

Branches and switches:

- Long `if (c == A || c == B ...)` chains are switches: labels in the reverse order of the compares, bodies in address
  order. Five Empire command functions matched this way.
- `int ok = a; if (ok) ok = b; return ok;` and `return a && b;` give different code, and both can occur in one function.
- `in = a || b || c; if (in)` with inlined tests gives the repeated `sltu v0,zero,v0`.
- `a <= b` gives `slt at`, `b >= a` gives `slt v0`.

Enum types:

- An enum loop index keeps the entry test (`slt at,sN,v0` in place of `blez`); use it only for the loops with a variable
  bound, and give the enum a -1 member so that GCC keeps it signed.
- A local or a return value of an enum type keeps constants in registers and stops `x == 4 ? 0 : 1` from becoming
  `xori/sltu`. Spilled, it takes a 16-byte slot where an int takes 4 bytes.

Registers:

- A hoisted pointer in too low an s-register: index everything through struct arrays (`w->set[k].small[i]`); the walking
  pointers are then all compiler temporaries, numbered in order of use.
- Long functions with several sections: give each section its own locals, then search the declaration order.
- An inline accessor with a `u32` index called with an `int` loop variable blocks the strength reduction of the product.
- Clear accumulators inside the `for` init, after the index.
- A named local in the middle of a float expression fixes the order of the float constants.

Data:

- A struct of two floats with `__attribute__((aligned(8)))` is copied with `ld/sd`.
- A partial or non-constant array initialiser gives "NULL test, byte clear loop, stores".
- Colours: a struct of four `u8` with an initialiser, not `u8[4]`.

### Rules found in the 2026-12-25 pass (57.4 % -> 59.0 %)

Registers and order:

- `base = f(); st = base;` with `st` used everywhere changes the register given to `st`.
- Two temporaries no declaration order can swap: reuse a parameter or an older local for the later one. Searching which
  short-lived locals share one variable, then the declaration order, finishes many functions.
- A block-scoped `u8 *s` inside one loop fixes a pointer register swap. `c + i * 0x50 + K` and `c + (i * 0x50 + K)` give
  different loop pointers.
- `x = a * 100; x += b / 100;` in two statements fixes the `addu` operand order.
- A load that must stay after a store to the same object: one struct with both members. With separate symbols the load moves
  up; the opposite case wants an array symbol (`extern u8 g_X_b[]`) in place of `(u8 *)&s_X`.

Branches and loops:

- `b X; nop` where ours fills the slot with `v0 = 0`: one shared return (`goto end`, or if/else with one `return r`).
- `if (hidden) return;` and `if (!hidden) { ... }` allocate registers differently.
- A compare chain in falling order with bodies in rising order is one switch written in rising case order.
- A loop unrolled by 8 from a run-time start needs its own variable: `for (i = n; i < 10; i++)`, not `for (; n < 10; n++)`.
- An enum-typed counter with `a[n] = x; n++;` keeps the first index unfolded.
- `(v > 0 ? v : 0) > 1 ? 1 : (v > 0 ? v : 0)` on the array element itself for a clamp to 0..1.

Calls:

- The place of the float parameters in the prototype decides the order of the `mtc1` and the argument moves: try the floats
  last.
- Condition functions return `u8` through a `u8 r`; their dispatchers keep `(u32)f() & 0xFF`.

Drawing code:

- GS positions: `static inline long long xyz(int x, int y, long long z) { return (long long)x | (long long)y << 16 | z << 32; }`
  gives the original `or` order, which macros often miss.
- Page and layer set-ups: a record macro with one fixed field order for all the stores.
- `lwc1/swc1` with a `lui` per word is a struct assignment from the global to a local. Pair tables with variable cells are
  local initialisers (`int pos[9][2] = {...}`).
- Digits: `v /= 10;` comes before the texture coordinates.

### Rules found in the second 2026-12-25 pass (59.0 % -> 60.73 %)

Registers:

- s-registers are numbered per type group (int, u32, pointer): swapping `int` / `u32`, or `u8 *` / struct pointer, moves
  registers when no declaration order can.
- Macro or inline helper decides s-registers too: a step that works on the variable itself wants a macro, a call after the
  loop can stay inline.
- A local list of records is a real pointer array (`Rec *g[10]`), and the same variable fills and walks it.
- State objects as structs with `&obj` or `&obj.member` kept in a local: the base stays in an s-register and is reloaded
  after unrelated stores. Offset macros (`U32(o, off)`) hoist field addresses instead.
- Clamps as `x > max ? max : x`, not `if (x > max) x = max`. Angle wrap:
  `PI < a ? a - TWO_PI : -PI >= a ? TWO_PI + a : a`.

Branches and order:

- `flag = moving || flag;` gives `sltu / bne / lw / sltu / sw`.
- `a <= b` gives `c.le` + `bc1f`; `a >= b` gives `c.lt` + `bc1t`. `x < lo || hi < x` and `lo <= x && x <= hi` differ.
- A 0/1 choice that stays as branches is a ternary of an enum type. `x ? 1 : 0` inside an `if` gives `sltu v1, zero, v1`.
- `top = p == 0 ? 0 : 0xC0` gives the odd empty branch; the order of initialised locals fixes the prologue.
- `24.0f * f * f` and `f * 24.0f * f` compile differently. A `(u32)` cast on one operand swaps the evaluation order.
- A record load that must come before a store: read the pointer into a local first.

Loops:

- Write `y + 0x76 + i * 0x12` at each use: one induction variable per use, as in the original. A loop-invariant value
  written inside the loop gives the doubled `blez` guard.
- `*(int *)(r + i * 4 + K)` walks a copy of `r`; `((int *)(r + K))[i]` computes the base first.

Sprites and packets:

- Digit sprites are macros with the position and colour expressions written out at each use; only the small xyz helper is
  inline. The operand order of `|` can differ between two uses: pass that expression as a parameter.
- 64-bit texture corners of float constants: two function-level floats reused for both corners,
  `(u64)*(u32 *)&s | (u64)*(u32 *)&t << 32`.

Types:

- Keep a local `int` and write `k = (u8)f();`: a `u8` local or a byte parameter in the callee's prototype adds or moves an
  `andi`. An unmasked byte argument means the opposite: the callee's prototype has `unsigned char`.
- An `sq`/`por` register move is not hand-written code: it is how the compiler copies a register.

### Rules found in the third 2026-12-25 pass (60.73 % -> 62.26 %)

Registers and pragmas:

- `#pragma opt_lifetimes off` with a declaration order fixes some s-register rotations that the order alone does not move.
  `opt_propagation off` keeps an address or a value recomputed for two consecutive reads, and fixes the order of several
  induction variables that start from constants.
- An offset with its own register needs its own variable (`k += 0x50`). Write `base + o + k + CONST` left to right, or the
  constant is hoisted out of the loop.
- Two loops whose counters use different s-registers need two counter variables (and two packet pointers).
- `blez; nop` twice before a loop: `i = 0;` before `if (n <= 0) return;`, then `for (; i < n; i++)`.
- An `(int)` cast on the global that starts a base pointer stops the symbol being folded into each access: the base stays
  in an s-register. A local struct pointer does the same for byte globals.
- `extern S g_X[]` with `g_X[0].f` gives one `lui` per access and no kept base.
- A loop invariant recomputed after the loop: give the later use another type, so the two are not merged.

Calls:

- A float constant set up after the int arguments means that the caller sees the float last. A prototype inside the
  function (`#ifndef SW2E_PC`) is enough, whatever order the header has.
- The callee's parameter types decide the scheduling at the call: pointer or int swaps the a0 / a1 order, `u8` or int
  changes which instruction fills the delay slot. A stack parameter read with `lw` is an `int`.
- An address computed before a branch that chooses another argument: a local for the pointer, or `?:` inside the call.

Expressions:

- `slt at,a,b; bne at` is `b <= a`; `slt v0,a,b; bne v0` is `a >= b`.
- Float minimum: `x > m ? m : x` gives `c.le; bc1t`, `m < x ? m : x` gives `c.lt; bc1f`.
- `x = n == 0 ? 0.0f : a / b` avoids the two `nop` that the if / else form adds after `div.s`.
- `!x` gives sltu + xori; `x == 0` kept in a variable gives xor + sltiu. `(u32)(x - a) < 2` gives `addiu; sltiu 2`.
- `((int (*)[2])(p + 0x10))[i][0]` adds index + base, `*(int *)(p + 0x10 + i * 8)` base + index.
- A float factor computed into its own variable first swaps the operands of `mul.s`.
- Colour products go through an inline taking ints (`rgbaq(int r, int g, int b, int a)`), which gives the alpha byte's
  sign extension; compute the alpha into an `int` local first.
- Code present in both branches of the original must be written twice. Nested `if` keeps a `nop` that `&&` loses.
- `x == (u64)-1` compiles to `li -1; pcpyld`, and a second division may use pipeline 1 (`div1`): neither is hand-written.

### Rules found in the fourth 2026-12-25 pass (62.26 % -> 63.62 %)

Files and static functions:

- When `t2`, `t6`, `t7`, `t8`, `v0` or an argument register survives a call, the callee is `static`, defined earlier in the
  same file. Bring the whole family into one file before working on registers: this alone matched the seven castle map
  layer functions of `field.c`, and took 0x001E2360 from 293 different instructions to 0.
- A table of rectangles: separate `extern u8 g_X[]` symbols (`lui` + `addiu`), not integer constants (`lui` + `ori`). A base
  inside the game state object is written `g_00693970 + 0xE3E8`, not as its own symbol: it changes the hoisting order.

Operands and registers:

- Operands of `a | b` or `a + b` swapped, and nothing else: give the two sides a different signedness, for example
  `(u64)(u) | ((long long)(v) << 16)`. The written order is then kept.
- An enum-typed local is not merged with its `int` copy (`Raise m = f(); a = m;` keeps the `move`), and an enum index
  constant stays unfolded.
- Declare all the locals first and assign them after: the declaration order then moves the s-registers, where
  initialised declarations do not. Separate loops use separate counters.
- `T *p = tab; *p++ = x; *p = y;` keeps the whole address in a register; struct members fold the low half in each store.
- `u8 on = 0; on |= 0x40;` in a function that returns `u8` gives the `ori` + `andi 0xff` pairs and a plain `move v0`.
- `(float)u16value` without a `u32` cast avoids the `andi`. A `u16` parameter passed on without `andi`: the callee takes `u16`.

Shapes:

- `x = x > 8 ? 8 : x` orders the following loads differently from an `if`. `if (a || (!f() && x <= k))` in one condition gives
  a separate join block. `default: return;` written first puts the branch to the end right after the compare chain.
- `int t[4] = {...}` as an initialised local gives the word by word `lwc1` / `swc1` copy.
- A packet built on a running pointer: inline helpers that return the advanced pointer, with their own local
  (`u64 *d = ...; return d + 2;`). Macros give another shape.
- `opt_strength_reduction off` with a hand-stepped pointer when one index is recomputed and another steps;
  `opt_loop_invariants off` stops constants from being hoisted.

### Rules found in the 2026-12-26 pass (63.62 % -> 64.99 %)

Registers:

- The number of an s-register follows the declaration order and the type for the first live range of a variable, and the
  order of appearance for the later ones. Write one variable per live range, then try which ones to merge, the
  declaration order, and `int` / `u32`: this ended several functions that had only registers left for many passes.
- A struct view with real members keeps the offsets in the loads; `*(u8 *)(u + off)` macros repeated in a function make
  the compiler keep `u + off` in saved registers.
- Two loops over one table: one walking pointer for each loop.
- `(T *)PS2_PTR(PS2_ADDR(g_X_a))` keeps a table base in an s-register and is safe on the PC.
- An object that holds an array and later fields: declare its struct. It fixes the destination of the `addu`.
- `a = b; a += i * n;`, or `x += a; if (y > (x + b) * 5)`, fixes the operand order of an `addu`.

Loops and indexes:

- An unsigned index into an inlined "record n" helper (`rec((u32)i + 0x24E)`) stops the strength reduction of that index,
  while the loop keeps `int i` and its `slt`. `(u32)(k + C)` keeps C as an `addiu` before the shift.
- An enum loop counter with a negative member gives the constant entry test, and no strength reduction.
- `out + cnt * 2` recomputed in the loop gives the walking pointer in the place of the original.

Branches and values:

- `if (a) return; x = ...; if (x == 0 || !ok(x)) return;`: only the last test of an `||` chain gets its own return block.
- A choice kept as real branches: `switch (f & 0x80) { default: i = 0; break; case 0: i = 1; break; }`. An empty case
  written out gives the jump table; a redundant `else v = 0;` leaves the `b; nop`.
- A two-way argument chosen by a `switch` before the call keeps the other arguments after the branches; `?:` does not.
- `return cond ? 1 : 0` in an inline helper gives the `sltu` before the `beq`.
- Constants tested but not folded: `int box = 0;` / `= 1;` in each branch under `opt_propagation off`.
- An 8-byte copy as `*(long long *)&pos = *(long long *)src` keeps `&pos` from being computed before it.
- Reading a word argument as `u32` or `int` changes the order of the argument loads; a callee parameter typed as a pointer
  or an `int` changes the scheduling of an address argument.

### Second pass of 2026-12-26 (64.99 % -> 66.07 %)

- A load from a read-only table that the original does before an earlier store: declare the table `const` **and** with
  its size (`extern const int g_X[40];`). One of the two alone may change nothing.
- A byte store kept after loads from another object: reach both through the same symbol (`g_A + 0x340`, not `g_B`).
- A large offset left in the load (`lbu 7070(v0)`): a struct view (`((T *)g)->row[k].field`).
- v1 / a0 used for temporaries where ours takes v0: a callee that never touches v0 must be `static` and defined earlier
  in the same file.
- GS packet drawing: one packet pointer, set again for each sprite, macros instead of inline functions, and the XYZ
  fields written before the UV ones. Repeated drawing code is one macro with variables local to each branch.
- A struct pointer parameter copied to a typed local keeps the field addresses out of the s-registers.
- A pointer loaded twice: read it once through a local sub-struct pointer and later through the full path.
- `if / else if / else` can match where a nested `?:` does not; an enum local gives a two-way choice its padding `nop`.
- `(1 << n % 8) & b` in an inline helper that takes the byte gives the operand order `and v0,v0,a0`.

### Rules found in the 2026-12-27 pass (66.07 % -> 67.40 %)

Callees and helpers:

- A callee of the same file that is not `static` changes the registers at its call sites (v0/v1 choices, parameters kept
  in a-registers). A function in the wrong file cannot be made `static`: move it next to its callers first.
- A test helper returning `u8` / `u32` keeps the 0/1 value, one returning `int` folds into the branch, one returning an
  enum keeps the branches. `return f & bits ? 1 : 0;` used as `!helper()` gives `sltu; xori 1; beq`.
- `if (!A(p) || !B(f)) return;` with inline helpers gives `bne; nop; b` to the epilogue + 4.
- `ok = a; if (!ok) ok = b;` in an inline helper keeps `xori; sltiu`.
- DMA / GIF packet writers: each inline helper takes the last quadword and returns the next one.
- A pointer argument passed as an integer address changes the scheduling: use a PS2-only prototype with the pointer type.

Values and branches:

- Bitfield writes `x ? 1 : 0` and `x != 0` differ. Clearing bits of two bytes: all the fields of byte 0 first, then byte 1.
- An angle wrap is `PI < a ? a - 2PI : -PI >= a ? 2PI + a : a`. `!(a <= b)` and `b < a` choose different float compares.
- `n > 1 ? n : 1` gives `slti at; bne`; `n >= 2 ? n : 1` gives `slti v0`.
- `int on = 1; if (..) on = 0; else if ..; return on;` puts `li v0,1` in the first delay slot.
- `if (tab[0] != END) do { } while (tab[n] != END);` for tables with an end mark.
- `int n = f(); n *= k;` and `f() * k` swap the operands of the `mult`.

Memory and loops:

- Two stores kept in order belong to one struct object. Places and cells copied both as words and as floats are unions.
- An 8-byte struct made of two one-word structs is copied with `lwc1/swc1`, a plain two-word struct with `ld/sd`.
- A division by a record size is a difference of struct pointers.
- `o->a[j].b[i]` written out at each access gives the double strength reduction; a local pointer does not.
- Two loops that use different registers have their own counter and flag variables.
- `#pragma opt_loop_invariants off` around 0x0020CFF0 and 0x0020D260; `#pragma opt_propagation off` keeps a constant
  argument in an s-register across a call.
- 4-byte extern arrays go through `$gp`; an address inside a bigger table gives `lui/addiu`.

### Inline assembly helpers (`src/sw2e_asm.h`)

The original used Sony's inline assembly for vectors. Those instructions cannot come from C, so
`src/sw2e_asm.h` holds them for the PS2 build only; the PC branch of each helper is plain C.

- About thirty routines (copies, sums, products, lengths, matrices, turns, sine / cosine) cover nearly all the
  vector sequences of the game; each helper gives the original instructions in the original registers.
- `.set noreorder` is required: without it the compiler folds `addiu` into the `lq` / `lqc2` offset, which
  the original never does.
- The copy helper takes the source first (`v4_copy` is a macro that swaps the arguments): the order of the
  arguments decides the registers. The arithmetic helpers take the destination first.
- A midpoint or an interpolation is three helpers in a row (sub, scale, add) on the destination.
- `max.s` / `min.s` keep the operand order: `f_max(1.0f, x)` and `f_max(x, 1.0f)` differ.
- Pass `node + 0x30` at the call, not through a variable set earlier.
- Arguments are evaluated from the last to the first, so the order of a helper's parameters decides the address
  registers. Most files need the output evaluated last: `#define SW2E_ASM_OUT_LAST` before the include reverses every
  helper, the calls stay the same. A file (or one helper) that needs the other order keeps a local copy.
- When two registers are still swapped, put one address in a pointer local set in the original's load order
  (`from = POS(cmd); v4_copy(home, from);`).
- A helper made of several helpers: a macro, or `#pragma always_inline on` before the include (PS2 only). Three levels of
  inline functions become real calls.
- `v_dist(x, ZERO4)` with the scratchpad's zero vector is how the original takes a length.

### Rules found in the second 2026-12-27 pass (67.57 % -> 75.03 %)

- A callee whose original caller saw other types (float last, a pointer instead of an address, no byte mask): hide the
  shared prototype with `#define func_X func_X_hdr` around `sw2e_protos.h` and declare it for the PS2 build only.
- An address kept in an s-register while the original computes it again: the callee takes an `int`. Give it a pointer
  parameter. A struct view of the whole object also stops the caching of field addresses.
- `u32 ids[2] = {0, 0};` is the compiler's own clear (`addiu v1,sp,x; beq v1,zero`); a loop written by hand never matches.
- `f(..., p = st.pos)` (assignment inside the expression) keeps an `addiu` that a separate assignment folds.
- `x *= k;` or `x += a;` as a statement of its own prevents the fused multiply-add. `squared(x)`: `x *= x; return x;`.
- `PI < a` gives `c.lt; bc1f`, `!(a <= PI)` gives `c.le; bc1t`, `0.0f >= r` puts the constant first.
- `x == 0 || x == (u32)1` keeps two compares. `x > 4` gives `sltiu at`, `x >= 5` uses v0.
- A loop index or a 0/1 result of enum type keeps the entry test or the branches.
- Several arrays walked together through one pointer: a struct with array members (`s->at[i]`, `s->time[i]`).
- Copy a default record field by field to keep the original's order of the float loads; assign a 16-byte aligned struct
  for `lq/sq` pairs.
- Packet writers that return the advanced pointer reproduce the original's pointer walk.
- `for (...; i++, p = next(p))` puts the `i++` before the call; `for (r = base, i = 0; ...)` shows in the code.
- `*(volatile u32 *)g_X` for a global the original reads again. `const` lets a table load move above a store.

### Rules found in the third 2026-12-27 pass (75.03 % -> 80.44 %)

- Several levels of small inline helpers in one big function: `#pragma push`, `#pragma inline_depth(8)`, `#pragma pop`.
- A caller that keeps values in t-, a- or f-registers across calls without saving them: the callees are static functions
  of the same original file. Join the files first, the rest often matches at once (duels, effect parts, hit counters).
- `mov f12` before or after the integer arguments tells whether the callee's float parameter is first or last.
- `andi x,x,0xffff` on a value already loaded: keep it in an `int`, pass it to an inline with an `int` parameter, and
  write `id = (u16)id;` inside.
- An inline helper with a `short` parameter stops the folding of constant arithmetic (screen coordinates).
- Loop with float constants next to an address rebuilt each time: `#pragma opt_loop_invariants off`, and
  `if (i < n) { float one = 1.0f; do { ... } while (i < n); }`.
- Local arrays with constant values need a real initialiser (`float s[5] = {...}`), not copies from an extern table.
- `(field - base) / size == n`: load the field into a local before the table pointer is computed.
- Packet cursor: `*(*(u32 **)0x70000158)++ = v` stores the pointer first.
- Quads drawn by a macro and by an inline function put their point temporaries in a different stack order; try both. The
  same goes for the packing of GS coordinates.
- `if (c) x = x; else x = -x;` keeps both branches. `a = t; a *= 2.0f;` gives `mul fd, t, 2.0`.
- `f(...) <= 2` gives `slti at`, `< 3` gives `slti v1`. `ok = p >= 2; if (ok) ok = p < 4;` gives `sltiu; xori`.
- `half_w = w / 2.0f; half_h = h / 2.0f;` before both stores gives two divisions, then two stores.
- An integer 0 stored in a float field gives `sw zero`, `0.0f` gives `mtc1; swc1`.
- When only registers differ: all inner declarations at the top, then try declaration orders; which switch cases share a
  float variable also decides the float registers.
- Tables written and read by one function: a typed `extern Struct g[]` behind an inline accessor decides which loads are
  repeated. `(u32)k - 0x3D <= 2` is a range test; operand order decides whether `at` is used.
- Arguments of an inline helper are evaluated last to first; `f *= A; s = f * B;` keeps one register.
- The argument order of the small vector routines can differ per call inside one function: with a wrong register rotation
  around one call, try the orders of that call.
- A local's address stored in a structure: a `u32` field gets the address computed once before the loop, a pointer field
  gets it computed each time.
- Pointers walking in a loop are declared at function level, not in the block.
- An inline packet writer that computes `next = p + 2` before the stores and returns it gives the original pointer chain.
- `x > -2` gives one fused `slti`, `x >= -1` does not. A value loaded twice: a `volatile` read for the second one.
- `#pragma always_inline on` when helpers called from helpers become real calls.

### Rules found in the 2026-12-28 pass (80.44 % -> 85.76 %)

- **Which variable a loop uses decides the registers.** When only the loop counter and the compiler's own pointer are
  swapped (a2/a3, t0/t1, s2/s3), declaration order does not help: the original reused a few variables for several
  unrelated loops. Give each loop another variable that is free there, including a finished parameter.
- Every v0/v1 or a-register of a caller shifted by one, or values kept in a0-a3 / t0-t5 / f0 across a call: its callees
  are static functions defined earlier in the same file. Moving them there matched 15 functions at once.
- The parameter order of a small vector routine decides its registers: when only an inlined block differs, try all orders.
  A local pointer set just before such a call swaps the order of its address computations.
- One `asm volatile` block changes how the plain `asm { }` blocks of the same file are compiled.
- Only the end of the function or a one-place shift differs: early `return` guards instead of `&&`.
- Statement joins inside loops get an alignment nop, `?:` joins do not. Work put in the `for` header
  (`k++, m = (u8)(m + 1)`, `node = next(node)`) removes nops.
- A constant loop entry test that is kept needs an enum index. An unrolled loop needs its own counter
  (`for (k = i; k < 16; k++)`).
- `const` on a lookup table lets its load be scheduled earlier. `extern Struct g_tab[4]` with typed members folds the
  field offset into the symbol, a typed member behind a computed pointer does not.
- A global of 8 bytes or less declared with its size goes through `$gp`; declare it `[]` when the original does not.
- `k + (int)base + off` gives `addu k, base`; `&base->f[k]` gives the reverse.
- Large packet offsets (`lui at; ori; addu`): an inline that returns the record's pointer, or assign the pointer first.
- Clamp with duplicated branches: a macro that evaluates twice. `x = 0.0f > EXPR ? 0.0f : EXPR;` computes twice.
- Angle wrap: `PI < a ? a - TWO_PI : -PI >= a ? TWO_PI + a : a`.
- `(float)(int)x` for a `u8`/`u16` avoids the unsigned branch; `(float)(u32)x` when the original has it.
- A field read again although it is loaded: read it through an inline taking the structure, or through another type.
- A value computed twice: call the inline at both places instead of sharing a local.
- `b` to the next instruction comes from an `else` that does nothing new.
- `(x & 1) ? 1 : 0` differs from `(x & 1) != 0` when stored in a bitfield.
- Random scatter: `half = 0.5f * range; n = RANDOM() % 0xFFFF; t = range / 65535.0f * (float)n; return mid + half - t;`.
- Repeated `lq/sq` next to `lwc1/swc1` copies: assignments of a union with several views, with the alignment on a member.
- Partial zero initialisers (`= { 0.0f }`) give the byte-clear loop.
- `s = *k - prev; s = (t - prev) / s;` keeps one register; one variable reused for two unrelated values gets a new high
  register the second time.
- `#pragma opt_propagation off` with `inline_depth(8)` suits functions that recompute the same expressions.

### Rules found in the second 2026-12-28 pass (85.76 % -> 88.60 %)

- Split the locals shared by several loops, one per loop, before trying anything else on a register-only difference.
  The order of independent loads decides the saved registers, the operand order of a sum decides the order of its constants.
- Min / max helpers that copy their arguments first (`register float p = a, q = b, r;`) give the original's operand
  registers. One more (or one less) inline level swaps the evaluation order of two operands.
- `asm volatile { abs.s }` stays where it is written; `fabsf` is moved by the scheduler.
- An empty `asm { .set noreorder  .set reorder }` is a scheduling fence.
- `T *l = (void *)&g_X;` keeps a global's address in a register. Neighbouring globals used together are one structure.
- A structure with array members instead of pointer arithmetic frees saved registers.
- An inline returning `u8` with `return id != 0x1AD;` keeps the 0/1 value, an `int` return becomes a direct branch.
  `?:` with enum constants gives a branch, with 0 / 1 it gives `sltu` / `xori`.
- `switch (flags & bit) { default: return 0; case 0: return 1; }` in an inline gives two branches. A `switch` also replaces
  `x == 3 || x == 4`.
- Two identical `swc1` to the same stack place after an `lq/sq` constant copy: a local union (four floats and structures
  of four floats) initialised from a constant. A 16-byte spill slot is a union local too.
- A position of two floats copied as one 64-bit value keeps the call's address argument in the delay slot.
- Read the sources of vector copies into locals before the copy.
- `for (k = n = 0; ...)` and `1 << 31` (not `0x80000000`) appear as such in the original.
- A cast call of a known function gives `jalr`: declare the other prototype instead.
- Some callers were compiled with an older prototype (no byte mask, other argument order, an argument that is not read):
  give that file its own declaration on the PS2 side only.

## Status

**StateTreasures.c is fully matching** (all 24 functions of `src/scene_treasures.c`), and so is
`src/main.c` (start-up and the scene manager).

The current counts, per area and per function, are in [PROGRESS.md](../progress/PROGRESS.md). The functions that do not
match are equivalent C that still needs reshaping.
