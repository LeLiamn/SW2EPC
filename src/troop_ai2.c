/*
 * troop_ai2.c - battle officer AI steps between 0x00238090 and 0x002399D4 (officers are the
 * 0xC0-byte records at 0x006A3A30: +0x08 the target, +0x10 the troop, +0x14 the unit, +0x7C the
 * behaviour, +0x7D the state, +0xB8/+0xBC flags). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TROOP_AI2_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_006A3A30[][0xC0];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
#define FL_B8(o) (*(u32 *)((o) + 0xB8))
#define FL_BC(o) (*(u32 *)((o) + 0xBC))
#define TARGET(o) PS2_LOADP(u8 *, ((o) + 8))
#define TARGET_SET(o, v) PS2_STOREP(u8 *, ((o) + 8), v)
#define SET_STATE(o, s) do { FL_BC(o) &= 0xFFF8003F; (o)[0x7D] = (s); } while (0)

void func_00206080(u8 *o);
void func_00238AE0(u8 *o, int t);
int func_00238200(u8 *o);
void func_00204BF0(u8 *o);
int func_00174A40(float r, u8 *a, u8 *b);

int func_00239830(u8 *o);
void func_00239780(u8 *o, int k);

/* 0x00238090, 0x164 bytes, matching. Picks an attack by the officer's chances. */
void func_00238090(u8 *o)
{
    u8 *t = func_001F14E0(o);
    u32 c;

    c = t[0];
    c >>= 1;
    if (RANDOM() % 100 < c) {
        func_00237F10(PS2_ADDR(o));
        return;
    }
    c = t[1];
    if (RANDOM() % 100 < c) {
        func_00237F60(PS2_ADDR(o));
        return;
    }
    c = t[6];
    if (RANDOM() % 100 < c) {
        func_00237ED0(PS2_ADDR(o));
        return;
    }
    c = t[2];
    if (RANDOM() % 100 < c) {
        func_00206080(o);
        return;
    }
    c = t[3];
    if (RANDOM() % 100 < c) {
        func_00238AE0(o, 0x3C);
        return;
    }
    func_00206080(o);
}

/* 0x00238570, 0xB4 bytes, matching. The officer's frame by behaviour. */
void func_00238570(u8 *o)
{
    if (func_00238200(o) != 0)
        return;
    switch (o[0x7C]) {
    case 0:
        func_00237FA0(PS2_ADDR(o));
        break;
    case 1:
        func_00238090(o);
        break;
    case 2:
        func_00239780(o, 0);
        break;
    case 3:
        if (func_00239830(o) == 0)
            func_00239780(o, 0);
        break;
    }
}

/* 0x00238630, 0x3C bytes, matching. */
void func_00238630(u8 *o, int k)
{
    if (!(k == 2))
        FL_BC(o) &= ~0x100000;
    else
        func_00204BF0(o);
}

/* 0x00238670, 0x98 bytes, matching. How many enemy officers on horseback attack `t`. */
int func_00238670(u8 *t)
{
    u32 side = (PS2_LOADP(u8 *, (t + 0x10)))[0x79];
    int n;
    u32 k;
    u8 *o = g_006A3A30[4];

    n = 0;

    for (k = 0; k < 0x76; k++, o += 0xC0) {
        if ((FL_B8(o) & 1) != 0 && (FL_B8(o) & 0x80) != 0 && (TARGET(o) ? 1 : 0) && TARGET(o) == t
            && (int)o[0x7C] <= 0 && (*(u32 *)(PS2_LOADP(u8 *, (o + 0x10)) + 0x80) & 0x1800) != 0
            && side != (PS2_LOADP(u8 *, (o + 0x10)))[0x79])
            n++;
    }
    return n;
}

/* 0x00238DE0, 0x94 bytes, matching. Whether the officer may go for its target (`k`: farther). */
int func_00238DE0(u8 *o, int k)
{
    if ((FL_B8(o) & 0x10200) == 0) {
        u8 *t = PS2_LOADP(u8 *, (o + 0x14)) + 0x40;
        u8 *p = o + 0x20;
        int lim;

        if (k != 0)
            lim = 10;
        else
            lim = 7;
        if (func_00174A40(100.0f, t, p) >= lim)
            goto fail;
    }
    if (func_00238C90(PS2_ADDR(o), 1) != 0)
        return 1;
fail:
    return 0;
}

/* 0x00239780, 0xA4 bytes, matching. */
void func_00239780(u8 *o, int k)
{
    if (func_00238DE0(o, k) != 0)
        return;
    if (RANDOM() % 100 < 0x32)
        func_00238AE0(o, (u16)(RANDOM() % 0x28 + 100));
    else
        func_00206080(o);
}

/* 0x00239830, 0x64 bytes, matching. Whether the officer has lost its target. */
int func_00239830(u8 *o)
{
    u8 *t = TARGET(o);

    if ((t ? 1 : 0) && (FL_B8(t) & 0xC) == 0)
        return 0;
    if (func_00238DE0(o, 0) == 0)
        func_00206080(o);
    return 1;
}

/* 0x002398A0, 0xA0 bytes, matching. Another behaviour frame. */
void func_002398A0(u8 *o)
{
    switch (o[0x7C]) {
    case 0:
        func_00239520(PS2_ADDR(o));
        break;
    case 1:
        func_002396B0(PS2_ADDR(o), 0);
        break;
    case 2:
        func_00239780(o, 0);
        break;
    case 3:
        if (func_00239830(o) == 0)
            func_00239780(o, 0);
        break;
    }
}

/* 0x00239940, 0x38 bytes, matching. */
void func_00239940(u8 *o)
{
    SET_STATE(o, 1);
    func_00204B60(o, 2);
}

typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16T;   /* a quadword (lq/sq copies) */

/* 0x00239980, 0x54 bytes. */
void func_00239980(u8 *o)
{
    u8 *u;

    SET_STATE(o, 2);
    u = PS2_LOADP(u8 *, (o + 0x14));
    *(int *)(u + 0x13C) = 0;
    *(Q16T *)(u + 0x1D0) = *(Q16T *)PS2_PTR(0x700000C0);   /* the zero vector (scratchpad) */
    func_00271A10(PS2_ADDR(o), 0x21);
}
