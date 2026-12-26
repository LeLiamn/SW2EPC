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
    u16 *s = (u16 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA7C8));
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

/* 0x0036EB40, 0xC8 bytes, matching. Now and then (3 in 100) a battle comment about the tactics of side `s`:
 * one of the up to 20 candidates listed by func_00352FE0 picked at random, its text
 * (func_0034EC80) queued by func_0036E8D0. `k` is not read. */
void func_0036EB40(u32 s, u32 k)
{
    u32 list[20];
    u32 n;
    int at;

    RANDOM_NEXT();
    if ((*(u32 *)PS2_PTR(0x7000015C) >> 16 & 0xFFFF) % 100 >= 3)
        return;
    n = func_00352FE0(func_0035D5A0((int)s), list, 0x14);
    if (n == 0)
        return;
    if (n != 0) {
        RANDOM_NEXT();
        at = (*(u32 *)PS2_PTR(0x7000015C) >> 16 & 0xFFFF) % n;
    } else {
        at = 0;
    }
    func_0036E8D0(func_0034EC80((int)list[at]));
}


