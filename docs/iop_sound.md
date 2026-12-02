# The IOP sound driver (`KOEI_Sound_Driver`)

**Status: ported (2026-12-02).** This page describes what Koei's IOP sound driver does. The PC
port does the same thing with the UPP runtime's `spu2_write` / `spu2_ram_write` calls: see
"The PC version" at the end. The music plays on the PC through its own stream player
(`port/sw2e/ps2_sound.c`).

## Sources and conventions

- **Module:** `extracted/iop/m8.irx`. It is an IOP relocatable ELF (type 0xFF80). The `.iopmod`
  name is `KOEI_Sound_Driver`, version 0x0103.
  - `.text` is 0x12440 bytes at module offset 0, then `.rodata` at 0x12440, `.data` at 0x12780,
    `.sbss` at 0x12FA0 and `.bss` at 0x12FB0 (up to 0x17180).
  - The entry point is at module offset 0x5338.
  - It imports `libsd` (m5, "Sound_Device_Library"), `sdhd` (m6, "Sound_Data_HD"), `cdvdman`,
    `sifcmd`/`sifman`, the thread, semaphore, event-flag, timer, interrupt and memory modules,
    `ioman` and `sysclib`.
- **Decompiled code:** `ghidra_project/iop/koei_named.c` (local, not in git).
  - Ghidra placed `.text` at 0x27180. So a function address in this page (`FUN_0002e5d4`) is the
    module offset + 0x27180, and its file offset is address − 0x27180 + 0xA0.
  - **Data addresses** (`DAT_000160d2`) are plain module offsets. Ghidra did not move the data.
  - All switch bodies are missing from Ghidra's output: Ghidra cannot follow the module's jump
    tables. This includes the RPC dispatchers, the command-byte decoder and the volume curves.
    They were read from the disassembly (the tables are in `.rodata`; their entries are module
    offsets).
- **Import names.** `name_imports.py` names the `libsd` stubs **one place too low**: every stub
  is the next function in its list. For example the stub it calls `sceSdGetParam` is
  `sceSdSetSwitch`. The real indexes are: 4 `sceSdInit`, 5 `SetParam`, 6 `GetParam`,
  7 `SetSwitch`, 8 `GetSwitch`, 9 `SetAddr`, 10 `GetAddr`, 11 `SetCoreAttr`, 13 `Note2Pitch`,
  15 `ProcBatch`, 16 `ProcBatchEx`, 17 `VoiceTrans`, 19 `VoiceTransStatus`, 23 `SetEffectAttr`,
  25 `ClearEffectWorkArea`, 26 `SetTransIntrHandler`, 27 `SetSpu2IntrHandler`. Three facts
  confirm this:
  - the arguments match: a `0x1600 | core` mask goes to `SetSwitch` (KOFF), and
    `(channel, mode, iop, spu, size)` goes to `VoiceTrans`;
  - the function given to index 27 has the SPU2 interrupt handler's signature
    `(core bits, arg)`;
  - with this table, every call in the module makes sense.

  The other modules' indexes are used with their usual export tables:
  - `thbase`: 4 CreateThread, 6 StartThread, 24 SleepThread, 26 iWakeupThread,
    33 DelayThread, 39 USec2SysClock;
  - `thevent`: 6 SetEventFlag, 8 ClearEventFlag, 10 WaitEventFlag, 13 ReferEventFlagStatus;
  - `thsemap`: 6 SignalSema, 8 WaitSema;
  - `timrman`: 4 AllocHardTimer, 20 SetTimerHandler, 22 SetupHardTimer, 23 StartHardTimer;
  - `sifcmd`: 12 sceSifSendCmd, 17 sceSifRegisterRpc, 19 sceSifSetRpcQueue, 22 sceSifRpcLoop.
- **`sdhd` imports:** 9 GetProgramParam, 13 GetSampleSetParam, 17 GetVAGInfoParam,
  18 CheckProgramNumber, 19 GetSplitBlockCountByNote, 21 GetSplitBlockByNote,
  28 GetSampleParamCountByNoteVelocity, 31 GetSampleParamCountByVelocity,
  33 GetSampleParamByVelocity. Each was checked in m6: index 18 checks the `Prog` chunk, 19/21
  and 28/31/33 compare note and velocity ranges, and 9/13/17 expand raw records.
- **Scratch helpers** (not in the repository): a small disassembler that resolves `lui`/`addiu`
  pairs and call targets, used for the switch bodies.

## 1. The module and its threads

Module start (`FUN_0002c4b8`):

1. It initialises SIF RPC.
2. It creates a semaphore (0x142D0, the DMA channel 0 lock) and two event flags (0x142D4, and
   0x12EB4 for the music stream).
3. It starts three RPC server threads, then two more threads:

| Server id | Text | Thread (priority) | Dispatcher | What it serves |
|---|---|---|---|---|
| 0x4B534E45 | "KSNE" | `FUN_00027928` (0x30) | `FUN_00027838`, fno 0x11-0x15 | Disc reads into IOP memory or into SPU RAM (the sound loader) |
| 0x4B534E47 | "KSNG" | `FUN_0002b534` (0x32) | `FUN_0002b120`, fno 0x90-0xAF | Music stream (ANS) control. 0x90 is the driver set-up that calls `sceSdInit` |
| 0x4B534E48 | "KSNH" | `FUN_0002b59c` (0x31) | `FUN_0002b3e4`, fno 0xB0-0xBB | Movie sound (PCM / AC-3 over S/PDIF) |
| 0x4B534E49 | "KSNI" | `FUN_0002def4` (0x2F, stack 0x2300) | `FUN_0002df64`, fno 1-0x23 | **The sound-effect driver** (the main subject of this page) |
| 0x4B534E4A | "KSNJ" | `FUN_00035ff0` (0x2F) | `FUN_00036058`, fno 1-0x12 | **Voice streams** (spoken lines played from IOP memory) |

On the EE side the matching clients are:
- 0x45: 0x560D28 (`src/lib_movie_sound.c`);
- 0x47: 0x560E80;
- 0x48: 0x560EA8;
- 0x49: 0x560ED0 (`src/lib_ksni_msg.c`, `src/cdvd_rpc.c`; buffer 0x400D40, 0x440 bytes);
- 0x4A: 0x560EF8 (`src/cdvd_sdcall.c`, `src/lib_sound_stream.c`; buffer 0x4011C0, 0x200 bytes).

Note: `cdvd_rpc.c` calls some 0x47 and 0x48 functions "libcdvd S-commands". They are the
driver's music-stream commands.

**The KSNI tick.** `FUN_0002dc40` (run by the 0x49 server thread before its RPC loop) does three
things:
- it creates the tick thread `FUN_0002d960` (priority 0x2E, the highest of the driver);
- it arms a hardware timer, `FUN_0002dbc0`: sysclock source, compare value =
  `USec2SysClock(0x208D)` = **8,333 µs**. The handler `FUN_0002db90` wakes the tick thread. So
  **the driver ticks at 120 Hz**;
- it clears the tables: 48 voices, 16 ports × 15 bank slots, and the 16 port records (volume
  0x80, voice limit 0x30).

Each tick (`FUN_0002d960`), with the driver lock (semaphore 0x12FA4) held, does this:
1. `FUN_0002d9a8`:
   - It reads ENVX of all 48 voices (`FUN_0002db18`: 0x16020 for core 0, 0x15370 for core 1).
   - If the "changes pending" byte 0x12F88 is set, it applies them (`FUN_00032320`, see §4) and
     clears the byte.
   - Otherwise it frees every owned voice whose ENVX is 0 (`FUN_00031838`).
   - When no voice is left, it resets the voice-age counter (0x12F80/0x12F84).
   - It sets event flag 0x12FA0 bit 0. RPC 8 waits for this flag.
2. `FUN_00035748`: the voice-stream refill (§4.4), under semaphore 0x12F98.

**Other locks:**
- 0x12FAC is held around every KON/KOFF pair. Between the two cores' writes it busy-waits 80 µs
  (`FUN_00033f14(0x50)`; `FUN_000376b0` waits 200 µs before and after a stream KON).
- 0x12F94 serialises the voice streams' DMA (`FUN_0003907c`).

**Music side (brief).** The 0x47 init (fno 0x90, `FUN_0002acb8` → `FUN_0002c418`) does this:
- `sceSdInit`;
- `sceCdInit`;
- a 4,167 µs timer whose handler (`FUN_0002c2f4`) wakes the stream thread every second tick
  (120 Hz);
- the music threads.

It is reached on the EE through `func_0010D090` → `func_0010D0D0` → `func_0010BB48` (the 20-byte
init block).

## 2. The KSNI RPC functions

The receive buffer is 0x13950 and the reply buffer is 0x13510. The dispatcher's table is at
0x12630. The functions marked "lock" run with semaphore 0x12FA4 held. The EE wrapper is the one
in `src/lib_ksni_msg.c` / `src/cdvd_rpc.c`. **Bold** rows are used by the game.

| fno | Handler | Arguments (words) | What it does | EE wrapper |
|---|---|---|---|---|
| 1 | `FUN_0002e5d4` (kind 1), lock | port, bank, prog, key, a, b, pitch, 0, 0 | Note on (mono) | `func_00110590` |
| 2 | `FUN_0002fde4`, lock | port, bank, prog, key | Key off the matching voices | `func_001103D0` |
| 3 | `FUN_000300fc`, lock | port, bank, prog, key | Stop the matching voices (fast release) | `func_001104B0` |
| 4 | `FUN_00030438`, lock | port, bank, prog, key, a, b, pitch | Set a/b/pitch of the matching voices | `func_0010FBB8` and others |
| 5 | `FUN_0002ff14`, lock | port, bank | Key off every voice of the port (bank 0xF = all banks) | `func_00110280` |
| 6 | `FUN_0003022c`, lock | port, bank | Stop every voice of the port (bank 0xF = all) | `func_00110328` |
| 7 | `FUN_0003164c`, lock | port, volume | Port volume 0-0x80 | `func_0010F8E8` |
| 8 | wait | — | Waits for the next tick (event 0x12FA0) | `func_0010F728` |
| 9 | `FUN_00030b48`, lock | port, bank, prog, key, da, db, dpitch | Add to a/b (clamped ±0x3FFF) and pitch (§3) | `func_0010FE50` |
| 10 | `FUN_0002e5d4` (kind 2), lock | port, bank, prog, key, a, b, pitch, c, d | Note on, stereo pair | `func_00110710` |
| 11 | `FUN_0003073c`, lock | port, bank, prog, key, a, b, pitch, c, d | Set a/b/pitch and c/d of pairs | `func_001108D0` |
| 12-17 | — | — | Nothing | — |
| **0x12** | `FUN_0003158c` | mask core 0, mask core 1 | **Reserves voices** (not used by the driver) | **`func_0010FA38`** |
| **0x13** | `FUN_00031104`, lock | HD address (IOP), port, slot, BD address (SPU) | **Registers a bank** (an HD + BD pair) in a port's slot | **`func_001101B8`** |
| 0x14 | `FUN_0003120c`, lock | port, slot (0xF = all) | Stops the bank's voices, frees the slot | — |
| **0x15** | `FUN_000316c4` | port, n (≤ 0x30) | **Voice limit** of the port (byte at +8 of the port record) | **`func_0010F840`** |
| **0x16** | `FUN_000316dc` | port, p (< 0x80) | **Port priority** (+0xC), added to every sample priority | **`func_0010F798`** |
| **0x17** | `FUN_0002c8d0`, lock | size, 0, 0, then the command bytes | **Command stream** (§3) | **`func_0010DAF8`** |
| **0x18** | `FUN_0002c804` | 20-byte `sceSdEffectAttr` (core, mode, depth L/R, delay, feedback) | **`sceSdSetEffectAttr(core, attr)`** | **`func_0010DA50`** |
| 0x19 | `FUN_0002c82c` | core, mode | `sceSdClearEffectWorkArea(core, 0, mode)` | `func_0010D668` |
| **0x1A** | `FUN_0002c850` | n, n × `SceSdBatch` | **`sceSdProcBatch`** (results at 0x13514) | **`func_0010D860`** |
| 0x1B | `FUN_0002c88c` | n, mask, batch | `sceSdProcBatchEx` | `func_0010D930` |
| **0x1C** | inline | mode (0-2) | **Output mode** (word 0x12F8C, used by the volume code) | **`func_0010D5E0`** |
| 0x1D | `FUN_00033f94` | — | Pause: PITCH 0 on every unreserved voice | `func_0010D3E0` |
| 0x1E | `FUN_00034310` | — | Resume: pitch rewritten from each voice record | `func_0010D450` |
| 0x1F | `FUN_0003436c` | mode, iop, spu, size, wait | `sceSdVoiceTrans(0, ...)` | `func_0010D320` |
| 0x20 | inline | — | `sceSdVoiceTransStatus(0, 0)` | `func_0010D2B0` |
| 0x21 / 0x22 | inline | — | 24 words: ENVX ≠ 0 for each voice of core 0 / core 1 | `func_0010D4C0` / `func_0010D530` |
| 0x23 | `FUN_0002c740` | — | 16 words: 1 if a port has a voice with ENVX ≠ 0 | `func_0010D220` |

The game uses only the bold rows, and 0x17 with the command kinds 1, 2, 4, 6, 7 and 8 (next
section). The EE names `func_0010D320` etc. are kept for reference; no game code calls them.

**Start-up sequence on the EE** (`func_00114FA0`, `src/sound_stream.c`):
1. 0x12 with masks 0xF00000 / 0xC00001: core 0 voices 20-23 and core 1 voices 0, 22 and 23 are
   kept for the voice streams and the music. The driver plays on **core 0 voices 0-19 and core 1
   voices 1-21 (41 voices)**.
2. 0x47 0x92 / 0x94: the music buffer at SPU 0x5010, core 1 voices 22 and 23.
3. 0x1A with the 28-command batch at EE 0x401400.
4. 0x18 twice (reverb).
5. 0x15 / 0x16 for 11 ports (`func_0023ABC0`).
6. The 0x4A init (4 channels).

**The start-up batch** (EE 0x401400; the batch functions are 1 SetParam, 2 SetSwitch,
3 SetAddr, 4 SetCoreAttr):
- S/PDIF mode 0x880;
- core 0 master volume 0x3FFF, core 1 master volume 0 (the EE master volume sets it later:
  `func_00114B70` sends `MVOLL`/`MVOLR` of core 1 through 0x1A);
- `EEA` core 0 = 0x1FFFFF, core 1 = 0x10FFFF;
- `MMIX` core 0 = 0xF00, core 1 = 0xF0C;
- `VMIXL`/`VMIXR`/`VMIXEL`/`VMIXER` = all voices. Before sending, the EE clears the reserved
  voices from the `VMIXE*` values;
- `AVOL` core 0 = 0, core 1 = 0x7FFF (core 0's output goes into core 1);
- `BVOL` = 0;
- effect enable on core 0;
- `EVOL` core 0 = 0x3FFF.

**Reverb** (`func_00114C90`):
- core 0: mode 0x102 (preset 2, with bit 0x100 "clear the work area"), depth 0x4FF, 0x9FF or
  0x27FF, delay 0x1E, feedback 5;
- core 1: mode 0x100 (off), depth 0.

The effect area 0x1FE0C0-0x1FFFFF (just above the EE's bank limit 0x1FE0BF) is 0x1F40 bytes. That
fits preset 2. **Only voices on core 0 can sound wet.**

## 3. The command stream (RPC 0x17)

The EE queues commands in 0x562A80 (`src/sound_cmd.c`) and sends them once per frame
(`func_00117220`). The RPC buffer holds the byte count, then 8 zero bytes, then the commands.
`FUN_0002c8d0` reads the commands one after the other until the count runs out. A kind of 0 or 12+
stops it.

**Byte 0, high nibble** = kind (table 0x12600). **Low nibble** = port (0-15).

| Kind | Bytes | Fields | Handler | Effect | EE encoder |
|---|---|---|---|---|---|
| **1** | 10 | bank, prog, key, a, b, pitch | `FUN_0002e5d4` kind 1 | **Note on** | `func_0010DC40` (queued by `func_00117410`) |
| **2** | 4 | bank, prog, key | `FUN_0002fde4` | **Key off** | `func_0010F1E8` (`func_00117360`) |
| 3 | 4 | bank, prog, key | `FUN_000300fc` | Stop (fast release) | `func_0010F378` |
| **4** | 10 | bank, prog, key, a, b, pitch | `FUN_00030438` | **Set a/b/pitch** (−0x7FFF keeps a value) | `func_0010E018` (`func_00117280`); variants `func_0010E3F0` / `func_0010E780` |
| 5 | 2 | bank (byte 1 high nibble, 0xF = all) | `FUN_0002ff14` | Key off the port | `func_0010F508` |
| **6** | 2 | bank (0xF = all) | `FUN_0003022c` | **Stop the port** | `func_0010F5A8` (`func_00117780`, `func_001178A0`) |
| **7** | 2 | volume (byte 1, 0-0x80) | `FUN_0003164c` | **Port volume** | `func_0010F648` (`func_001178E0`, `func_00117650`) |
| **8** | 1 | — | `FUN_00032320` | **Applies the pending changes now** (not at the next tick) | `func_0010F6F8` (`func_001171B0`) |
| 9 | 10 | bank, prog, key, da, db, dpitch | `FUN_00030b48` | Relative a/b/pitch | `func_0010EB20` / `func_0010EEB0` |
| 10 | 14 | bank, prog, key, a, b, pitch, c, d | `FUN_0002e5d4` kind 2 | Note on, stereo pair | `func_00110BE8` |
| 11 | 14 | the same | `FUN_0003073c` | Set a/b/pitch/c/d | — |

**Field layout** (all kinds; the EE side is in `src/cdvd_rpc.c` and `src/lib_ksni_msg.c`):
- **bank** = byte 1 bits 4-7 (below 15);
- **prog** = byte 1 bits 0-3 and byte 2 bits 5-7 (7 bits);
- **key** = byte 2 bits 0-4 and byte 3 bits 2-7 (11 bits). The key is **not a note**: it is an
  instance tag the game picks, so it can find the sound again (key off, updates). The driver
  always plays **note 60** (0x3C, passed as a constant);
- **a** = byte 3 bit 1 (sign), then a 14-bit magnitude in byte 3 bit 0, byte 4 and byte 5
  bits 3-7;
- **b** = byte 5 bit 2 (sign), then a magnitude in byte 5 bits 0-1, byte 6 and byte 7 bits 4-7;
- **pitch** = byte 7 bits 0-3, byte 8 and byte 9 bits 5-7 (15 bits);
- **kind 4 sentinels:** byte 9 bit 4 set makes the pitch −0x7FFF ("keep"), and byte 9 bit 3 set
  makes a and b −0x7FFF;
- **c and d** (kinds 10/11) = byte 10 bit 6 (sign) and 14 bits in byte 10 bits 0-5 and byte 11,
  then the same in bytes 12-13.

**Values:**
- **a and b** are the left and right levels, −0x3FFF to +0x3FFF. The EE computes them (3D sound:
  `src/sound_points.c`). A negative value means phase inversion (output mode 0).
- **pitch:**
  - bit 0x4000 clear: a ratio in 1/4096 (0x800-0x2000, so ×0.5 to ×2);
  - bit 0x4000 set: 0x1000 ± cents (0xB50-0x14B0, so ±12 semitones). See §4.3.
- The EE encoders `func_0010DC40` / `func_0010E018` in `port/sw2e/ps2_sound.c` only clear the
  10 bytes today. The port needs the exact packing of `src/cdvd_rpc.c`.

## 4. Banks, voices and what reaches the SPU2

### 4.1 Where the bank data lives

A "bank" is one Sony HD header plus its BD body:

- **HD headers:** LINKDATA BNS entry **1383**. It is a run of 203 HD files, each aligned to 2,048
  bytes. They are loaded into **IOP memory**:
  - the EE reserves 0x32000 bytes with `sceSifAllocIopHeap` (`func_00117BA0`; address in
    `g_0045D270`);
  - each bank's HD is read there (`func_0023AE30`): disc destination flag 3, through
    `func_0010B6E0` = 0x45 fno 0x12, `FUN_00027298`, `sceCdRead` into IOP memory;
  - the first 0x2A800 bytes of the area hold an early part of the file (sectors 0-0x54);
  - each bank's HD lands at area + 0x2A800 + cursor.
- **BD bodies:** LINKDATA BNS entry **1384** (raw SPU ADPCM, `docs/formats/SOUNDBANK.md`). They
  are read **straight into SPU RAM**: destination flag 2, `func_0010B7B8` = 0x45 fno 0x13,
  `FUN_00027348`.
  - `FUN_00027348` reads 0x8000-byte chunks of the disc (or of a file) into a 64 KB IOP bounce
    buffer, then calls `sceSdVoiceTrans(0, write, buffer, spu, n)` and waits.
  - The EE gives each BD a place from its SPU cursor `g_0074B7E4`, up to 0x1FE0BF
    (`func_0023AF50`).
- **The bank row** `g_0040E9E0[k]` (9 words) holds:
  - [0] the BD's SPU address;
  - [1] the HD's offset in the IOP area;
  - [3]/[4] the HD's offset (+0x55) and size in sectors in 1383;
  - [5]/[6] the BD's offset and size in sectors in 1384;
  - [7] the port (an effects group, 0-10);
  - [8] the slot (0xF = none).
- `func_00117650` then sends **RPC 0x13** with the HD's IOP address (`g_0045D270` + [1]), the
  port, the slot and the BD's SPU address ([0]).
  - In `lib_ksni_msg.c` and `ps2_sound.c` the last argument is called "size". **It is the BD's
    SPU address.**
- `FUN_00031104` stores the bank at 0x153D0 + port × 0xB4 + slot × 0xC: port, slot, HD pointer,
  BD base. It marks the port active (0x15F10 + port × 0x10 = port). A slot already in use first
  has its voices stopped (`FUN_00031378`: release rate 0, then KOFF).

### 4.2 From a note to voice parameters (`FUN_000319b8`)

The candidates go to a staging table of 0x58-byte records at 0x142E0. With HD = the slot's
header, the steps are:

1. `CheckProgramNumber(prog)` must pass. Otherwise the note on fails with −0x1F.
2. `GetProgramParam(prog)`: volume, pan, transpose, detune.
3. `GetSampleParamCountByNoteVelocity(prog, 60, 127, 1)` = how many voices are needed.
4. `GetSplitBlockByNote(prog, 60)`: every split whose key range holds note 60.
5. For each split: `GetSampleSetParam(split.sampleSet)`, then
   `GetSampleParamByVelocity(sampleSet, 127, 1)`: every sample whose velocity range holds 127.
6. For each sample: `GetVAGInfoParam(sample.vag)`. Then one candidate is filled with:
   - port, bank, prog, note 60, key;
   - **volume** = sample.volume × 1000 / 128 × split.volume / 128 × prog.volume / 128 (0-1000);
   - the sample set's velocity curve (0-5, §4.3);
   - **priority** = sample.priority, and the **port priority** (from RPC 0x16) next to it;
   - an age stamp (counter 0x12F80);
   - sample base note and detune;
   - split transpose + prog transpose, split detune + prog detune (kept but not used for the
     pitch);
   - **pan** = split.pan + sample.pan + prog.pan − 0x80, clamped to 0-0x7F;
   - the pitch word;
   - the **VAG rate**;
   - a/b. For a kind-2 note the first candidate gets a/b and the second gets c/d; they are
     linked as a pair, +0x50 = 1 / 2;
   - **ADSR1/ADSR2** from the sample;
   - **SPU start** = BD base + the VAG's offset;
   - the sample **attribute byte**:
     - bits 0-3 = `VMIXL`/`VMIXR`/`VMIXEL`/`VMIXER` (dry left/right, wet left/right);
     - bits 4-5 = core choice: 0x10 alone = core 0 only, 0x20 alone = core 1 only, otherwise
       either core.

**Raw HD records** (checked against m6's expanders and the data):

- **Vagi**, 8 bytes: u32 offset in the BD, u16 **sample rate**, u8 loop flag, u8 0xFF.
- **Smpl**, 0x2A bytes:
  - u16 VAG index;
  - +2 velocity low, +3 velocity cross-fade, +4 velocity high;
  - +0xB base note, +0xC detune, +0xD pan, +0xE group, +0xF **priority**, +0x10 **volume**;
  - +0x12 **ADSR1**, +0x14 **ADSR2**;
  - +0x28 one byte, +0x29 the **attribute byte**.
- **Sset**, 4 bytes + 2 × n: velocity curve, velocity low, velocity high, n, then n u16 sample
  indexes.
- **Prog**:
  - header: u32 offset of the split blocks, +4 split count, +5 split size (0x14), +6 volume,
    +7 pan, +8 transpose, +9 detune, +0xC attributes. An offset of 0xFFFFFFFF marks an empty
    program;
  - split block: u16 sample-set index, +2 key low, +3 cross-fade, +4 key high, +5 split number,
    ..., +0x10 volume, +0x11 pan, +0x12 transpose, +0x13 detune.

**What the 203 headers hold:**
- 1,933 samples, all with base note 60.
- Rates: 1,323 VAGs at **22,050 Hz**, 109 at 16,000, 100 at 14,400, 55 at 11,025, 18 at 44,100
  and 5 at 33,075.
- 1,747 samples are dry + wet on both sides (0x0F), 186 are dry only (0x03). None asks for a
  core, so every sample can go to either core.
- Priorities: mostly 10, plus 127, 50, 90, 0, 100, 20 and 5.
- 1,723 programs have 1 split, 105 have 2 (two voices per note) and 49 have none. Almost all key
  ranges are 12-119.

**The "32 kHz" question is answered:** there is no single bank rate. Each VAG has its own rate in
the HD, and the driver sets PITCH from it (§4.3). Most effects are 22,050 Hz. 32,000 Hz was a
guess by ear.

### 4.3 Voice allocation, the voice record, what is written to the SPU2

**Voice records:** 48 × 0x58 bytes at **0x16080** (voice v = core × 24 + n).

| Offset | Field |
|---|---|
| +0 | n. Core 1 stores n − 24, which is harmless |
| +1 | Core |
| +2 | Reserved (from RPC 0x12) |
| +3 | **Port**, 0xFF = free |
| +4 | Bank |
| +5 | Prog |
| +6 | Note |
| +7 | **Off request**: 0 none, 1 key off, 2 stop |
| +8 | Key |
| +0xC | Volume (0-1000) |
| +0x10 | Velocity curve |
| +0x14 | Sample priority |
| +0x18 | Age |
| +0x1C | Port priority |
| +0x20 / +0x24 | Base note / detune |
| +0x28 / +0x2C | Transposes |
| +0x30 | **Rate** |
| +0x34 / +0x38 | **a / b** |
| +0x3C | **Pitch word** |
| +0x40 | **Pan** |
| +0x44 / +0x46 | **ADSR1 / ADSR2** |
| +0x48 | **SPU start** |
| +0x4C | **Attribute** |
| +0x50 | Pair kind |
| +0x51 | Pair partner |
| +0x52 | **Start pending** |
| +0x53 | **Update pending** |
| +0x54 / +0x55 | Saved copies used during allocation |

**Port records:** 16 × 0x10 at 0x15F10: +0 active port, +4 volume (0-0x80), +8 voice limit,
+0xC priority.

**Note on** (`FUN_0002e5d4`, 6 KB, mostly the same block repeated once per core class):

1. Snapshot the whole voice table (0x1080 bytes) so it can be put back. Stamp the age.
2. Build the candidates (§4.2) and count them per class: core 0 only, core 1 only, either core.
3. Count the free voices per core and the voices this port already holds (`FUN_000330bc`).
   - If a class needs more voices than its core(s) have, or more than the port's limit:
     −0x20.
4. For each class, place the candidates, highest priority first (`FUN_000333bc`; the lowest
   first with `FUN_00033310` when stealing):
   - **Free or already released voices** come first (`FUN_00033468`, `FUN_00033c4c`), as long as
     the port stays under its limit.
   - Otherwise **steal** the voice with the lowest (sample priority + port priority), the oldest
     one on a tie (`FUN_00033a5c`):
     - when the port is at its limit, only among the port's own voices (`FUN_00033d24`,
       `FUN_000338f8`);
     - if the candidate's priority is below the victim's, put the snapshot back and fail
       with −0x21.
   - A stolen voice gets "key off" (+7 = 1) and "start pending" (+0x52 = 1) in the same pass.
     `FUN_00032080` copies the candidate into the voice.
5. Link the stereo pairs. Set 0x12F88 ("changes pending"). **Nothing is written to the SPU2 at
   this point.**

**Key off / stop / updates** (`FUN_0002fff8`, `FUN_00030310`, `FUN_0003058c`, `FUN_000308a8`,
`FUN_00030c9c`): they find the voices by (port, bank, prog, note 60, key) and only set flags:
- **key off:** +7 = 1. If the voice was not keyed on yet, it is freed at once instead;
- **stop:** +7 = 2;
- **update:** new a/b/pitch, then +0x53 = 1 (or +0x52 if not started yet);
- relative changes clamp a/b to ±0x3FFF. A relative pitch is turned into cents with
  `sceSdPitch2Note` (`FUN_00030f20`).

Each of these sets 0x12F88. No match gives −0x22.

**Apply** (`FUN_00032320`; runs at the next tick, or at once for command kind 8):

1. Voices with +7 = 2, or +7 = 1 with a start pending (stolen voices): write `ADSR2 & 0xFFE0`
   (release rate 0, the fastest).
2. **KOFF** every voice with +7 = 1 or 2: core 0 first, an 80 µs wait, then core 1.
3. Read `VMIXL`/`VMIXR`/`VMIXEL`/`VMIXER` of both cores.
4. For each voice with **start pending**:
   - set its 4 mix bits from the attribute byte;
   - write **ADSR1, ADSR2, SSA** (start address);
   - then, as for updates below, write **VOLL/VOLR** and **PITCH**.
5. For each voice with **update pending**: write VOLL/VOLR and PITCH only.
6. If anything started: write the 8 mix registers, then **KON** (core 0, 80 µs, core 1).
7. Free the voices that are not starting whose ENVX is 0 (`GetParam ENVX`) or that were stopped.
   Clear all the flags.

**Volume** (`FUN_0003450c`):

1. a and b go through the **velocity curve**. With x in ±0x3FFF, the sign is kept and
   F = 0x3FFF:
   - 0: x (linear);
   - 1: F − |x|;
   - 2: x² / F;
   - 3: F − x² / F;
   - 4: F − (F − |x|)² / F;
   - 5: (F − |x|)² / F.

   Division by F is done as × 0x80020009 >> 13.
2. Each side = curve × volume (0-1000) × port volume (0-0x80) / 128,000. At most 0x3FFF.
3. Then the output mode (RPC 0x1C):
   - **mode 0:** pan attenuates the left side by (0x7F − pan) / 0x3F when pan > 0x3F, and the
     right side by pan / 0x3F when pan < 0x40. A negative side is written as 0x7FFF − |v|, phase
     inverted (surround);
   - **mode 1:** the same pan, with magnitudes only (plain stereo). **This is the game's
     default:** `func_00114D30(1)` sends 1;
   - **mode 2:** no pan; both sides = the larger one (mono).

   The game's option values 0 / 1 / 2 map to driver modes 2 / 1 / 0.

**Pitch** (`FUN_00032320` and `FUN_00034024`):
- **Ratio word:** PITCH = word × rate / 48,000. So word 0x1000 plays the sample at its own rate.
  A 22,050 Hz sample gives 0x0759.
- **Cents word:** q = word & ~0x4000.
  - q = 0x1000 gives rate × 4096 / 48,000;
  - otherwise the semitones (q − 0x1000) / 100 and the fine part (q − 0x1000) % 100 × 128 / 100
    are added to the base note. `sceSdNote2Pitch(base note, base fine, note, fine)` (equal
    temperament, 1/128-semitone steps) times rate / 48,000 gives PITCH.

### 4.4 The voice streams (server 0x4A, the spoken lines)

There are 4 channels, records of 0x48 bytes at **0x14190**:

| Offset | Field |
|---|---|
| +0 | Core |
| +2 | SPU voice |
| +4 | SPU buffer |
| +8 | IOP data address |
| +0xC | SPU buffer size |
| +0x14 / +0x18 | Data size / rate, buffer kind 1 |
| +0x1C / +0x20 | Data size / rate, buffer kind 2 |
| +0x24 | Halves sent |
| +0x28 | Halves in total |
| +0x2C | Refill state |
| +0x30 | Streaming |
| +0x34 | Open state (1-4) |
| +0x38 | **Playing** |
| +0x3C | Buffer kind playing |

Loop marks live in a second table at 0x17100 (0x20 bytes per channel).

| fno | Handler | Use |
|---|---|---|
| **1** | `FUN_00036884` | **Play**: ch, vol L, vol R, reverb on/off, buffer kind. Returns the length in ms (size × 1750 / rate) |
| **2** | `FUN_00036efc` | **Stop** (KOFF) |
| 3 | `FUN_00037618` | Set VOLL/VOLR |
| **4** | `FUN_0003727c` | **Status**: (open state << 8) \| playing |
| 5 | `FUN_00037430` | Peak level (lip sync), read back from the SPU2's voice-1/voice-3 output areas. **Always 0 here**: the game's channels use voices 20-23 |
| **6** | `FUN_00037000` | **Stop all** |
| **7** | `FUN_000365d8` | **Set the channel**: core, voice, SPU buffer, IOP address, buffer size, max size |
| **8** | `FUN_00036650` | **Set the data**: size and rate for buffer kind 1 or 2. When the size is above the SPU buffer, the loop marks are scanned (`FUN_000380fc`) |
| 9 | `FUN_000388d8` | Play a pair |
| **10** | `FUN_000364d4` | **Init** (n channels, 1 KB IOP scratch) |
| **11** | `FUN_0003655c` | **Shutdown** |
| 12 | `FUN_00037160` | Length in ms |
| 13 / 14 | `FUN_000372ac` / `FUN_00037350` | Pause / resume (PITCH 0 / restored) |
| 15 | `FUN_00037778` | Packed command stream (table 0x12750); **not used by the game** |
| 17 / 18 | `FUN_000354dc` / `FUN_00035090` | Set and play, single / pair; not used |

**How the game plays a voice line** (`func_00117D00`, `src/sound_cmd.c`):
1. fno 7 sets the channel: core 0, **voice 20 + channel**, SPU buffer **0x10BE80 + channel ×
   0x1040** (0x1000 bytes used), IOP data = the second bank's address (`g_0045D278`, 0x59800
   bytes) + the clip's offset.
2. fno 8 sets buffer kind 2 with the clip's byte size and rate (words 3 and 4 of its 5-word
   record in BNS 1385).
3. fno 1 plays it: both volumes 0x2CDC by default (`func_00117C70`), no reverb.

**Play** (`FUN_00036884`):
- **Short clips** (size ≤ the SPU buffer) are copied whole into the SPU buffer
  (`sceSdVoiceTrans`, channel 0).
- **Long clips:** the first 0x1000 bytes are copied with the last frame's flag byte set to 3 for
  the transfer (loop end + repeat, so the voice cycles the buffer). Streaming is then on.
- Then:
  - set or clear the voice's `VMIXEL`/`VMIXER` bits;
  - write ADSR1 = 0, ADSR2 = 5, **SSA = LSAX = the buffer**, VOLL/VOLR;
  - write PITCH = rate × 4096 / 48,000;
  - KON, with a 200 µs wait on each side.

**Refill** (`FUN_00035748`, each tick, states in table 0x126E0):
- For a streaming channel it reads **NAX**. When the voice has left one half, the next 0x800
  bytes of the clip go into that half. Its last frame gets flag 3, or the real end/loop flags at
  the end of the clip (`FUN_0003838c`, `FUN_00035e14`).
- Any channel marked playing whose ENVX reads 0 is stopped (`FUN_00036efc`).

The EE checks "still playing" through fno 4 (`func_00113560` → `func_00117C90`).

## 5. What the EE reads back

- **0x49 replies:** the first reply word is the handler's result:
  - 0 = done;
  - −0x1F: no bank or program;
  - −0x20: not enough voices;
  - −0x21: priority too low;
  - −0x22: no matching voice;
  - −0x23: no bank in the slot.

  `func_00117220` only checks ≠ −1. `func_00117650` checks ≥ 0 before setting the volume.
- **0x4A:** fno 4 status (the game checks the low byte for 1 = playing). fno 1 returns the length
  in ms.
- **Unused by the game:**
  - RPC 0x21/0x22 (ENVX ≠ 0 per voice);
  - RPC 0x23 (per-port activity);
  - the batch results (the EE passes no destination);
  - 0x4A fno 5 (always 0).
- **Music:** the stream threads report their buffer state with `sceSifSendCmd(0x80000001, ...)`
  (setting EE SIF registers 0x18 and 0x19, `FUN_00027b48`). `func_0010C538` / `func_0010C570`
  read them on the EE. The PC stand-ins already fake these.

## 6. Music and movie sound (brief)

**Music:** server 0x47 (fno 0x90-0xAF, table 0x12530; `FUN_00029138` starts a track) and the
stream threads (`FUN_00028998` reads the disc, `FUN_00027e70` refills).
- It streams the ANS tracks into SPU 0x5010 on core 1 voices 22/23, driven by the SPU2 IRQ
  (`FUN_000283b0`, `sceSdSetSpu2IntrHandler`).
- It sets volumes from fno 0x9B (`FUN_0002978c` / `FUN_00028b98`) and mono from fno 0x9C.
- The PC plays the music itself and should keep doing so. Only fno 0x9C (`func_0010C3A0`, the
  mono switch) is worth forwarding to the PC music player.

**Movie sound:** server 0x48 (fno 0xB0-0xBB) and parts of 0x47. It writes PCM or AC-3 into SPU
buffers. On the PC, `port/sw2e/movie_player.c` already plays it.

## 7. The `libsd` calls and their SPU2 registers

Register offsets are from 0x1F900000, as `spu2_write` takes them. Core 1 adds 0x400. `n` is the
voice (0-23), `c` the core.

**Parameters** (`SetParam` / `GetParam`, entry = c | n << 1 | param << 8):
- **Voice parameters** at c × 0x400 + n × 0x10 + 2 × p:

  | p | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
  |---|---|---|---|---|---|---|---|---|
  | Register | VOLL | VOLR | PITCH | ADSR1 | ADSR2 | ENVX (read) | VOLXL | VOLXR |

- **Core parameters** are the params 8 and up (the volumes have entry 0x80 added; the game
  writes MMIX as plain 0x800 / 0x801):

  | Entry | 0x800 | 0x980 | 0xA80 | 0xB80 | 0xC80 | 0xD80 | 0xE80 | 0xF80 | 0x1080 |
  |---|---|---|---|---|---|---|---|---|---|
  | Register | MMIX | MVOLL | MVOLR | EVOLL | EVOLR | AVOLL | AVOLR | BVOLL | BVOLR |
  | Offset | c × 0x400 + 0x198 | 0x760 + c × 0x28 | +2 | +4 | +6 | +8 | +0xA | +0xC | +0xE |

  MVOLXL and MVOLXR follow at +0x10 and +0x12.

**Switches** (`SetSwitch` / `GetSwitch`, 24-bit masks written as low word (voices 0-15) then
high byte (16-23), at c × 0x400 + base and + 2):

| Entry | 0x1300 | 0x1400 | 0x1500 | 0x1600 | 0x1700 | 0x1800 | 0x1900 | 0x1A00 | 0x1B00 |
|---|---|---|---|---|---|---|---|---|---|
| Register | PMON | NON | **KON** | **KOFF** | ENDX | VMIXL | VMIXEL | VMIXR | VMIXER |
| Base | 0x180 | 0x184 | 0x1A0 | 0x1A4 | 0x340 | 0x188 | 0x18C | 0x190 | 0x194 |

**Addresses** (`SetAddr` / `GetAddr`, byte address in, written as the word address = byte / 2,
high half first):
- voice SSA (0x2040 | n << 1 | c) at c × 0x400 + 0x1C0 + n × 0xC;
- LSAX (0x2140) at +4;
- NAX (0x2240, read) at +8;
- core ESA (0x1C00) at 0x2E0;
- EEA (0x1D00) at 0x33C, high part only;
- TSA (0x1E00) at 0x1A8;
- IRQA (0x1F00) at 0x19C.

**Core attributes** (`SetCoreAttr`, entry = c | attr):
- 2 = effect enable (ATTR 0x19A bit 7);
- 4 = IRQ enable (bit 6);
- 6 = mute;
- 8 = noise clock (bits 8-13);
- 0xA = S/PDIF mode (a global register; the PC can ignore it).

**Others:**
- **`ProcBatch(batch, results, n)`** runs n `{u16 func, u16 entry, u32 value}`. The functions
  are 1 SetParam, 2 SetSwitch, 3 SetAddr, 4 SetCoreAttr. The 0x10+ functions are Get variants.
- **`VoiceTrans(ch, mode, iop, spu, size)`** (mode 0 = write, 1 = read) and
  `VoiceTransStatus(ch, wait)`. On the PC a write is `spu2_ram_write(spu, data, size)` and
  status = done.
- **`SetEffectAttr(core, {core, mode, depthL, depthR, delay, feedback})`:**
  - the preset's reverb registers at 0x2E4 onwards;
  - ESA = EEA − the preset's work area size;
  - EVOL ← depth;
  - delay and feedback for the echo/delay presets;
  - bit 0x100 of the mode clears the work area.
- **`ClearEffectWorkArea`:** zero DMA over the work area.
- **`sceSdInit`:** resets the SPU2 (ATTR, voices off, volumes 0, default addresses).
- **`Note2Pitch` / `Pitch2Note`:** pure math, no register.

## Porting to the PC

### What to port, what to skip

**Port to C** (as new port files; these are IOP functions, so they belong with the PC side, not
`src/`):

1. **Command stream and KSNI RPCs** (about 4.5 KB of MIPS):
   - `FUN_0002c8d0` with its case bodies 0x2C974-0x2D918;
   - the used RPC handlers `FUN_0003158c`, `FUN_00031104`, `FUN_0003120c`, `FUN_000316c4`,
     `FUN_000316dc`, `FUN_0003164c`;
   - the output-mode word.
2. **Note on and allocation** (about 12 KB, very repetitive):
   - `FUN_0002e5d4`, `FUN_000319b8`, `FUN_00032080`, `FUN_000330bc`, `FUN_00033310`,
     `FUN_000333bc`, `FUN_00033468`, `FUN_0003354c`, `FUN_00033798`, `FUN_000338f8`,
     `FUN_00033a5c`, `FUN_00033c4c`, `FUN_00033d24`;
   - the reset helpers `FUN_000316f4` and `FUN_00031838`.

   The 6 KB note-on function repeats one block for 3 core classes × 3 cases. It can become one
   loop with the class as a parameter.
3. **Key off, stop, update:**
   - `FUN_0002fde4`, `FUN_0002fff8`, `FUN_000300fc`, `FUN_00030310`, `FUN_00030438`,
     `FUN_0003058c`, `FUN_0002ff14`, `FUN_0003022c`;
   - for kinds 9/11 too, for completeness: `FUN_0003073c`, `FUN_000308a8`, `FUN_00030a58`,
     `FUN_00030b48`, `FUN_00030c9c`, `FUN_00030f20`.
4. **Apply and tick:**
   - `FUN_00032320`, `FUN_0003450c` (with the 6 curve cases at 0x34570-0x348C4), `FUN_00034024`;
   - `FUN_0002d9a8`, `FUN_0002db18`, `FUN_00031378`;
   - the init `FUN_0002dc40`, without the thread and timer parts.
5. **Voice streams (0x4A):**
   - `FUN_000364d4`, `FUN_0003655c`, `FUN_000365d8`, `FUN_00036650`, `FUN_00036884`,
     `FUN_00036efc`, `FUN_00037000`, `FUN_0003727c`, `FUN_00037618`;
   - `FUN_00035748` with its refill cases 0x35908-0x35E14;
   - `FUN_000380fc`, `FUN_0003838c`, `FUN_00035e14`, `FUN_0003907c`.
6. **An `sdhd` subset:** a reader for the raw HD chunks (§4.2), giving the 9 queries the driver
   makes. It is written from the format; the Sony module is not copied.
7. **A `libsd` subset** on `spu2_write` / `spu2_read` / `spu2_ram_write` (§7):
   - `SetParam`, `GetParam`, `SetSwitch`, `GetSwitch`, `SetAddr`, `GetAddr`, `SetCoreAttr`;
   - `ProcBatch`, `VoiceTrans` (write);
   - `SetEffectAttr`;
   - `Note2Pitch` and `Pitch2Note`;
   - a minimal `sceSdInit`.

**Skip:**
- servers 0x47 and 0x48 (the PC already plays the music and the movie sound), except a mono
  flag for 0x9C;
- 0x45 fno 0x11 and 0x14;
- KSNI fno 3, 8, 0x19, 0x1B, 0x1D-0x23 and 0x4A fno 3, 5 (return 0), 9, 12-18. They are kept as
  "return 0" or "not supported";
- the S/PDIF and AC-3 code;
- the 80 µs and 200 µs busy waits;
- the snapshot copy can stay (it is cheap).

### How the EE calls reach the ported driver

- **Calls are synchronous.** The stand-ins in `port/sw2e/ps2_sound.c` call the driver directly
  instead of an RPC, with one driver mutex (a plain `pthread` mutex: not a platform call, so no
  switch point inside it):
  - `func_0010DAF8` (0x17), `func_0010D860` (0x1A), `func_0010DA50` (0x18), `func_0010D5E0`
    (0x1C), `func_0010FA38` (0x12), `func_001101B8` (0x13), `func_0010F798` (0x16),
    `func_0010F840` (0x15);
  - the 0x4A wrappers `func_00113D70`, `func_00113B88`, `func_00113940`, `func_00113810`,
    `func_00113760`, `func_001136E0`, `func_00113560`. These stand-ins must keep the EE-side
    argument checks and channel records of `src/cdvd_sdcall.c` / `src/lib_sound_stream.c`.
- **Encoders:** `func_0010DC40` and `func_0010E018` must pack the bytes exactly as
  `src/cdvd_rpc.c` does. The driver decodes them.
- **The tick:** one `pthread` running every 8,333 µs, like the music thread: ENVX read, apply or
  free, stream refill.
  - It must not run in a vblank callback: the driver mutex is also taken by game threads.
  - The UPP SPU2 model advances its time once per game tick. So ENVX and NAX change at the frame
  rate whatever the thread's rate. That is enough:
    - a stream half lasts 0x800 bytes = 3,584 samples, 81 ms at 44,100 Hz;
    - a note applied at the next tick waits at most 8 ms, which the game does not notice.
- **Memory instead of RPC buffers:**
  - **IOP memory model:** a 2 MB host buffer. `func_00130118` (`sceSifAllocIopHeap`, now a
    constant) becomes a small allocator in it, and `func_00130280` frees.
  - The driver turns HD addresses and stream data addresses into pointers into this buffer.
- **Loaders:**
  - `func_0010B6E0` (0x45 fno 0x12) and `func_0011A5C8` (`sceCdReadIOPm`) read sectors into the
    IOP buffer;
  - `func_0010B7B8` (0x45 fno 0x13) reads `count` bytes ((count + 0x7FF) >> 11 sectors) from the
    disc and calls `spu2_ram_write(spu address, data, count)`. Source = LSN + offset, or a file
    path when bit 31 is set, as on the PS2.
  - Today all three are no-ops. That is why nothing could sound even with a driver.
- **Start-up:** `func_0010D090` should also do the driver init: tables, minimal `sceSdInit`,
  and the tick thread.
- **Save states:** `port/sw2e/save_state.c` must save:
  - the voice table, the port and bank tables, the stream channel table;
  - the IOP memory;
  - the output mode.

  Whether UPP saves its SPU2 model's state is unknown: check with UPP. Otherwise reload the
  BDs and restart the effects.

### Size

About **3,000-3,500 lines of C**:

| Part | Lines |
|---|---|
| Command decoder and RPC glue | 300 |
| Allocation | 400-700, depending on how much of the repetition is folded |
| Off/stop/update | 300 |
| Apply, volume and pitch | 350 |
| Tick | 100 |
| Voice streams | 700 |
| HD reader | 200 |
| `libsd` subset with effect presets | 300 |
| IOP memory and loaders | 150 |

The driver code is about 41 KB of R3000 code, most of it in the parts above.

### Uncertain points

- **Reverb presets:** `sceSdSetEffectAttr`'s register table and work area sizes are `libsd`
  data (m5). Two options:
  - read them at run time from the module on the user's disc;
  - use the public SPU reverb preset values.

  Either way, check preset 2 against the 0x1F40-byte area the game leaves. The exact `EVOL`
  handling of the depth was not read in m5.
- **`sceSdInit`:** the full reset sequence was not read in m5. The UPP model may only need ATTR
  (core on, unmuted) and the batch's volumes. Check with a `debug.spu2_trace` run.
- **`Note2Pitch` precision:** the `libsd` table may differ slightly from 2^(x/12). It only matters
  for the cents-mode pitch words.
- **Effects banks:** the ENVX-based freeing depends on the UPP model's envelope. If ENVX never
  reaches 0, voices are never freed and the allocator starts stealing. Watch for −0x20 / −0x21.
- **KON/KOFF spacing:** the real driver keeps 80 µs between writes. If the UPP model handles a
  KOFF and a KON of the same voice in one tick differently from the hardware, stolen voices
  could click or be missed.
- **Volume edge cases:** the exact rounding of `FUN_0003450c`'s divides is in the disassembly,
  not in Ghidra's output. Port it from the disassembly.
- **Odd case `func_00113940(now = 1)`:** the EE reads the clip from the disc into IOP memory
  first (`func_0010B6E0`). The game's own call passes 0 there, but the stand-in should support
  it.
- **Peak level:** 0x4A fno 5 relies on SPU2 output capture areas that only exist for voices 1
  and 3. The game's channels never qualify, so returning 0 is exact.
- **EE-side names:** several names in `lib_ksni_msg.c` / `cdvd_rpc.c` should be corrected later:
  - "size" in `func_001101B8` is the BD SPU address;
  - "key" is an instance tag, not a note;
  - in `func_0010E018` / `func_00117280`, "a sound with its settings" is the update command
    (kind 4);
  - the 0x47/0x48 "S-commands" are the driver's music-stream commands.

## The PC version (2026-12-02)

Files in `port/sw2e/`:

| File | What it holds |
|---|---|
| `koei_snd.c` | KSNI: command stream, note on and voice allocation, key off / stop / updates, apply (volume curves, pitch), the 120 Hz tick on its own pthread, the driver mutex |
| `koei_snd_stream.c` | KSNJ: the four voice-stream channels and their half-buffer refill, loop marks included |
| `koei_snd_hd.c` | The `sdhd` queries, written from the HD format |
| `koei_snd_sd.c` | The `libsd` subset over `spu2_*`; the reverb presets are read at run time from module 5 of the disc's `MODULES.BIN` (`.data` + 0x38 sizes, + 0x60 ten 0x44-byte records: mask word, 32 values in the PS1 order, addresses written × 4); a shadow of the sound RAM and of the registers for save states |
| `iop_mem.c` | The IOP's 2 MB as a host buffer, `sceSifAllocIopHeap` / `sceSifFreeIopHeap` (first fit from 0x80000), `sceCdReadIOPm`, the KSNE loaders 0x12 (sectors into IOP memory) and 0x13 (bytes into sound RAM) |

`ps2_sound.c` keeps the EE wrappers' checks and calls the driver directly. Save states (version 4)
hold the IOP memory, the driver's tables and the SPU2 shadow; voices playing at the save are
not restarted. States of version 3 are refused.

**Found while porting:**
- **BD sizes:** the bank row's [6] is in **bytes**. The EE shifts it left by 11 before the read,
  so the read list's sector count equals the byte count, which KSNE 0x13 takes as bytes.
- **MMIX** is entry 0x800 / 0x801 in the start-up batch (not 0x880).
- **ENVX and the model's timing:** the UPP SPU2 model advances once per frame, so a voice just
  keyed on still reads ENVX 0 at the next 8 ms tick. The PC driver does not take a zero ENVX as
  "ended" until two frames after the key on (effects and streams).
- **UPP SPU2 model (2026-12-02):** it brings core 0's output into core 1 with core 1's `BVOL`,
  where the console uses `AVOL` (the game sets `AVOL` = 0x7FFF, `BVOL` = 0 on core 1). Until UPP
  changes it, `koei_snd_sd.c` also writes core 1's `AVOL` into the model's `BVOL` while the game
  leaves `BVOL` at 0. That is harmless after a fix: the port does not use the AutoDMA input.
- **Not done:** command kinds 9 and 11 (relative update, pair update; the game never sends
  them), the delay / feedback of reverb presets 7 and 8 (the game uses preset 2), KSNI 0x19,
  0x1B, 0x1D-0x23 and KSNJ 3 (volume, written but not reachable), 5, 9, 12-18.
- **Kept bugs of the original:** the core 1 free loop of the apply frees the core 0 voice of the
  same number; a note on refused with -0x20 loses the pending key offs; the right side's negative
  level uses (0x7F − pan) when pan < 0x40.
