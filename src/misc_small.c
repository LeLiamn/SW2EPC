/*
 * misc_small.c - small functions from several modules: the trail effect's VU1 matrices, the
 * scenario's base guard lookup, a random tactic comment and an effect model step.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MISC_SMALL_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define RANDOM_NEXT() (*(u32 *)PS2_PTR(0x7000015C) = *(u32 *)PS2_PTR(0x7000015C) * 0x41C64E6D + 0x3039)

/* 0x00208470, 0xC0 bytes. Appends to the VIF packet `p` a call of the microprogram at 0x400870
 * and an upload of the two matrices of the current camera (0x45D2C0: +0x100 then +0xC0) to VU1
 * address 0, then an end of DMA list (0x14000000 = MSCAL?). Returns the next free word. */
u32 *func_00208470(u32 *p)
{
    u32 *cam = (u32 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
    int k;

    p[0] = 0x50000000;
    p[1] = 0x00400870;
    p[2] = 0x11000000;
    p[3] = 0;
    p[4] = 0x10000008;
    p[5] = 0;
    p[6] = 0x11000000;
    p[7] = 0x6C080000;
    for (k = 0; k < 16; k++)
        p[8 + k] = cam[0x40 + k];
    for (k = 0; k < 16; k++)
        p[0x18 + k] = cam[0x30 + k];
    p[0x28] = 0x10000000;
    p[0x29] = 0;
    p[0x2A] = 0;
    p[0x2B] = 0x14000000;
    return p + 0x2C;
}

/* 0x001EE150, 0xB8 bytes. The first scenario object of kind 0x215 (base guard?) whose officer
 * (+0x14, 0x1AD: none) is on the field (flag 1 of +0x80) and free (none of 0x8C40002): returns
 * that officer's record (0x693970 + i * 0x88), else `o`. */
u8 *func_001EE150(u8 *o)
{
    short *s = (short *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA7C8));
    int n = *(int *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA7C4));
    u32 i;

    if (n == 4)
        return o;
    for (i = 0; i < (u32)(n - 4); i++, s += 0x10) {
        if (s[0] == 0x215 && s[10] != 0x1AD) {
            u32 rec = (u32)(u16)s[10] * 0x88 + 0x693970;
            u32 f = *(u32 *)PS2_PTR(rec + 0x80);

            if ((f & 1) != 0 && (f & 0x8C40002) == 0)
                return (u8 *)PS2_PTR(rec);
        }
    }
    return o;
}

/* 0x0036EB40, 0xC8 bytes. Now and then (3 in 100) a battle comment about the tactics of side `s`:
 * one of the up to 20 candidates listed by func_00352FE0 picked at random, its text
 * (func_0034EC80) queued by func_0036E8D0. `k` is not read. */
void func_0036EB40(u32 s, u32 k)
{
    u32 list[20];
    u32 n;
    int at;

    RANDOM_NEXT();
    if ((*(u32 *)PS2_PTR(0x7000015C) >> 16) % 100 >= 3)
        return;
    n = func_00352FE0(func_0035D5A0((int)s), list, 0x14);
    if (n == 0)
        return;
    RANDOM_NEXT();
    at = (int)(*(u32 *)PS2_PTR(0x7000015C) >> 16) % (int)n;
    func_0036E8D0(func_0034EC80((int)list[at]));
}

void func_001C2270(u8 *part, u8 *def, int mode, int b);
void func_001C2D30(u8 *part, u8 *def, int mode, int b);
void func_001C2540(float t, u8 *part, u8 *def, float *a, float *b, u32 flags);

/* 0x001C3890, 0x10C bytes. Steps effect model `p`: its parts (+0x20) against the definition
 * (+0xC, +0x10) by the step mode +0x298 (func_001C2270, or func_001C2D30 while the scratchpad time
 * scale 0x70000D68 is on), the emission (func_001C2540) and the flags +0x290 (1: func_001C2740,
 * 2: func_001C27C0); the time +0 advances by the definition's rate (scaled); a sound (+0x2C4,
 * 0x30: none) follows the position `list`. */
void func_001C3890(float *p, int *list)
{
    u8 *part = (u8 *)p + 0x20;
    u8 *def = (u8 *)PS2_PTR(*(u32 *)((u8 *)p + 0xC)) + 0x10;
    u32 snd;

    if (*(int *)PS2_PTR(0x70000D68) == 0)
        func_001C2270(part, def, *(int *)(part + 0x278), 0);
    else
        func_001C2D30(part, def, *(int *)(part + 0x278), 0);
    func_001C2540(p[0], part, def, p + 1, p + 2, *(u32 *)(part + 0x270));
    if ((*(u32 *)(part + 0x270) & 1) != 0)
        func_001C2740(part, def);
    if ((*(u32 *)(part + 0x270) & 2) != 0)
        func_001C27C0(part, def);
    if (*(int *)PS2_PTR(0x70000D68) == 0)
        p[0] = p[0] + *(float *)(def + 0x10);
    else
        p[0] = *(float *)(def + 0x10) * *(float *)PS2_PTR(0x70000D6C) + p[0] + 0.0f;
    snd = *(u32 *)(part + 0x2A4);
    if (snd != 0x30)
        func_002A8090(snd, (const float *)list);
}
