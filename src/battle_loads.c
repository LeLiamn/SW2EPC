/*
 * battle_loads.c - the battle's own data files (0x0022DEC0-0x0022E274, parts): per player
 * slot, the file of LINKDATA entry 0x8F8 / 0x8F9 / base + stage. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_BATTLE_LOADS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];                  /* the settings */
extern u32 g_0045D4B0[2];                /* (small data) the loaded files (PS2 addresses) */
extern int g_0045CDD0[2];                /* (small data) the first entry of each slot's files */
extern int g_0045D464;                   /* (small data) */
extern char g_0042A398[];                /* the source file name (for the loader's messages) */

#define GAME_MODE (*(int *)(g_00669D60 + 0x58))
#define STAGE (*(int *)(g_00669D60 + 0x60))

/* 0x0022DEC0, 0x154 bytes. Loads slot `k`'s file: slot 1 entry 0x8F9 in modes 5 / 6 of
 * g_0045D464 (else none); in game mode 3 entry 0x8F8; else its first entry + `stage`. */
void func_0022DEC0(u32 k, int stage)
{
    if (k == 1) {
        if (g_0045D464 == 5)
            g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, 0x8F9, 0, 0, 0, 0, g_0042A398, 0x12B));
        else if (g_0045D464 == 6)
            g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, 0x8F9, 0, 0, 0, 0, g_0042A398, 0x12F));
        else
            g_0045D4B0[k] = 0;
    } else if (GAME_MODE == 3) {
        g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, 0x8F8, 0, 0, 0, 0, g_0042A398, 0x13D));
    } else {
        g_0045D4B0[k] = PS2_ADDR(func_001026D0(1, stage + g_0045CDD0[k], 0, 0, 0, 0, g_0042A398,
                                               0x143));
    }
}

/* 0x0022E150, 0x128 bytes. Loads both slots' files for the stage (scenario record 0x54 in game
 * mode 2, 0x55 in mode 3, else the stage's; its +2 halfword), not in game mode 2. */
void func_0022E150(void)
{
    int s;
    u16 stage;
    u32 k;

    if (GAME_MODE == 2)
        s = *(int *)(g_00669D60 + 0x60 + *(int *)(g_00669D60 + 0x238) % 5 * 4);
    else
        s = STAGE;
    if (GAME_MODE == 2)
        s = 0x54;
    else if (GAME_MODE == 3)
        s = 0x55;
    stage = *(u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694)) + s * 100 + 2);
    if (GAME_MODE == 3)
        func_00103000(1);
    else
        func_00103000(0);
    if (GAME_MODE != 2) {
        for (k = 0; k < 2; k++) {
            g_0045D4B0[k] = 0;
            func_0022DEC0(k, stage);
        }
    }
    func_00103000(1);
}
