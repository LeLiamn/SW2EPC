/*
 * motion_misc.c - small helpers just before MotionManager.c (0x0017BE10-0x0017C49C; they may
 * belong to it): the camera shake (with its random unit vectors) and the weapon kinds' motion sets.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * A shake (0x50 bytes) holds a timer and its length, then two (velocity, offset) pairs: +0x10 /
 * +0x20 (the eye's) and +0x30 / +0x40 (the target's).
 */

#define SW2E_FILE_MOTION_MISC_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

extern u8 g_005B5060[][0xD0];            /* the weapon kinds' records (motions at +0x18) */

#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)

/* An angle brought back into (-pi, pi]. */
static inline float wrap_pi(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* One random angle in (-pi, pi] (2 pi / 65535 a step). */
static inline float random_angle(void)
{
    u32 r = RANDOM() % 0xFFFF;

    return wrap_pi(9.5875264e-05f * (float)r);
}

/* 0x0017BE10, 0x2C0 bytes, matching. A random unit vector: three random angles used as x, y, z (w 0),
 * then normalized (a shake's new velocity). */
static void func_0017BE10(float *v)
{
    v[0] = random_angle();
    v[1] = random_angle();
    v[2] = random_angle();
    v[3] = 0.0f;
    v4_normal(v, v);
}

/* 0x0017C0D0, 0x4C bytes, matching. Clears a shake (stores written out, as the original). */
void func_0017C0D0(u32 *s)
{
    s[0] = 0;
    s[1] = 0;
    s[4] = 0;
    s[5] = 0;
    s[6] = 0;
    s[7] = 0;
    s[8] = 0;
    s[9] = 0;
    s[10] = 0;
    s[11] = 0;
    s[12] = 0;
    s[13] = 0;
    s[14] = 0;
    s[15] = 0;
    s[16] = 0;
    s[17] = 0;
    s[18] = 0;
    s[19] = 0;
}

/* 0x0017C120, 0x50 bytes, matching. Starts a shake of `n` frames: new velocities, offsets at 0. */
void func_0017C120(u32 *s, u32 n)
{
    s[0] = n;
    s[1] = n;
    func_0017BE10((float *)(s + 4));
    s[8] = 0;
    s[9] = 0;
    s[10] = 0;
    s[11] = 0;
    func_0017BE10((float *)(s + 0xC));
    s[0x10] = 0;
    s[0x11] = 0;
    s[0x12] = 0;
    s[0x13] = 0;
}

/* 0x0017C170, 0xC0 bytes, matching. One step of a shake pair: the offset moves by the velocity
 * (times `k` and the strength `t`) and is damped by `t`; past 5 away (25 squared) a new velocity. */
static void func_0017C170(float k, float t, float *v, float *p)
{
    float d[4];

    v4_scale(d, v, k * t);
    v4_add(p, p, d);
    v4_scale(p, p, t);
    if (v_dist2(p, PS2_PTR(0x700000C0)) > 25.0f)
        func_0017BE10(v);
}

/* 0x0017C230, 0xE8 bytes, matching. A shake's frame: its strength is the time left over the length (at
 * most 1); both pairs stepped (k = 10); the timer runs down. */
void func_0017C230(u32 *s)
{
    float t;
    float r;

    r = (float)s[0] / (float)s[1];
    t = 1.0f;
    t = r > 1.0f ? t : r;
    func_0017C170(10.0f, t, (float *)(s + 4), (float *)(s + 8));
    func_0017C170(10.0f, t, (float *)(s + 0xC), (float *)(s + 0x10));
    if (s[0] != 0)
        s[0] = s[0] - 1;
}

/* 0x0017C320, 0xC0 bytes, matching. Opens a motion pack (a count, then offsets): `out` gets the pack, the
 * count and one 0x20-byte motion state per motion (its root at time 0); flag 1 at +0xC. */
int func_0017C320(u32 *pack, u32 *out)
{
    u8 *st;
    u32 k;

    out[0] = (u32)PS2_ADDR(pack);
    out[1] = *pack++;
    out[2] = (u32)PS2_ADDR(st = func_00102D30(out[1] << 5));
    for (k = 0; k < out[1]; k++) {
        func_001477C0(st);
        func_001477E0((u32 *)PS2_PTR((out[0] + (*pack & ~3))), (u32 *)st);
        st += 0x20;
        pack++;
    }
    BIT(out, 0xC, 0) = 1;
    return 1;
}

/* 0x0017C3E0, 0xC0 bytes, matching. Frees weapon kind `k`'s motion data (the mounted set +0x68 and +4
 * with flag 1 of +0x6C, +0x28 and +0x38 with theirs, +0x18, +0) and clears its record. */
void func_0017C3E0(int k)
{
    u8 *r = g_005B5060[k];

    u8 *m;

    func_00102EC0(PTR(r, 0x18));
    m = r + 0x60;
    if (BIT(m, 0xC, 0)) {
        func_00102EC0(PTR(m, 8));
        func_00102EC0(PTR(r, 4));
    }
    m = r + 0x20;
    if (BIT(m, 0xC, 0))
        func_00102EC0(PTR(m, 8));
    m = r + 0x30;
    if (BIT(m, 0xC, 0))
        func_00102EC0(PTR(m, 8));
    func_00102EC0(PTR(r, 0));
    func_001185E0(r, 0xD0, 0);
    func_0015FD70(r + 0x40);
}
