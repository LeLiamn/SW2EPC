/*
 * troop_stats.c - a unit's place flags and its troop strength values (0x001EC650-0x001ECFFC,
 * parts). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_TROOP_STATS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 g_00669F60[4];                /* (settings) +0: the battle flags */

typedef struct { float x, z; } __attribute__((aligned(8))) XZ_1EC650;
/* 0x001EC650, 0x13C bytes, matching. Refreshes unit u's place flags (+0x80): 0x2000000 when it stands
 * (its position +0x28, or +0x30 with flag 0x20000) in a province flagged 0x40 but not
 * 0x1000000; 0x4000000 when, outside 0x0032E7B0's case and without battle flag 4, its province
 * is flagged 0x80 or 0x00190D60 says so. */
void func_001EC650(u8 *u)
{
    u32 f = *(u32 *)(u + 0x80) & 0xF9FFFFFF;
    XZ_1EC650 p;
    u8 cell[2];

    *(u32 *)(u + 0x80) = f;
    p = *(XZ_1EC650 *)((f & 0x20000) != 0 ? u + 0x30 : u + 0x28);
    cell[0] = (u8)((int)p.x / 5000);
    cell[1] = (u8)((int)p.z / 5000);
    if (func_00190590(cell, 0x40) != 0 && func_00190590(cell, 0x1000000) == 0)
        *(u32 *)(u + 0x80) |= 0x2000000;
    if (func_0032E7B0() == 0 && (g_00669F60[0] & 4) == 0
        && (func_00190590(cell, 0x80) != 0 || func_00190D60(cell) != 0))
        *(u32 *)(u + 0x80) |= 0x4000000;
}

/* 0x001ECEA0, 0x164 bytes, matching. Unit u's strength value (`which` 1: its own kind record +8 and troop
 * value +4, 0: the second record +0xC and value +6): the record's +0xC for flags 0x1B0, else
 * half of 0x001ECC10's factor times the value (side 1 scaled by 0x003E7050). 1..1000. */
int func_001ECEA0(u8 *u, int which)
{
    u8 *r;
    int n;

    if (which != 0)
        r = (u8 *)PS2_PTR(*(u32 *)(u + 8));
    else
        r = (u8 *)PS2_PTR(*(u32 *)(u + 0xC));
    if ((*(u32 *)(u + 0x80) & 0x1B0) != 0) {
        n = *(short *)(r + 0xC);
    } else {
        float h = func_001ECC10(u, 0);

        h *= 0.5f;

        if (which != 0)
            n = (int)(h * (float)func_0034A450(u));
        else
            n = (int)(h * (float)func_0034A550(u));
        if (u[0x79] == 1)
            n = (int)((float)n * func_003E7050());
    }
    n = n > 1 ? n : 1;
    if (n > 1000)
        n = 1000;
    return n;
}
