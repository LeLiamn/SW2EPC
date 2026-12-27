/*
 * unit_touch.c - units running into each other (original source file unknown; from 0x00171FA8,
 * right after Sony's pad library, which ends at 0x00171FA4).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. Units are reached by offset as in unit.c.
 */

#define SW2E_FILE_UNIT_TOUCH_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC
/* The original callers here pass the hit's kind as an int (-1, not 0xFF; not masked): own
 * prototypes below. */
#define func_0016B9B0 func_0016B9B0_u8
#define func_0016AA60 func_0016AA60_u8
#include "sw2e_protos.h"
#undef func_0016B9B0
#undef func_0016AA60
int func_0016B9B0(void *, void *, unsigned char *, int);
int func_0016AA60(void *, void *, unsigned char *, void *, short *, int);
#else
#include "sw2e_protos.h"
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

typedef u8 Unit;

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

float sqrtf(float x);
void vu0_sincos(float a, float *s, float *c);     /* VU0 micro subroutine 0x20 */

extern int g_0040669C[4];                /* +0: a setting in 0x4123-0x1046B (or 0) */

/* 0x00171FA8, 0x34 bytes. Sets g_0040669C to `v` (0, or 0x4123-0x1046B); whether it was
 * accepted. */
int func_00171FA8(int v)
{
    u32 bad = 0xC348 < (u32)(v - 0x4123);

    if (bad != 0) {
        if (v != 0)
            return 0;
    }
    g_0040669C[0] = v;
    return 1;
}

/* Whether a unit cannot be run into: actions with flags 0x100000, 0x20, 0x40 or 0x8000000, or
 * flag 8 of +0x19F (already pushed this frame). */
static inline int no_touch(Unit *v)
{
    u32 f = U32(PTR(v, 0x210), 0x18);

    if (f & 0x100000)
        return 1;
    if (f & 0x20)
        return 1;
    if (f & 0x40)
        return 1;
    if (f & 0x8000000)
        return 1;
    if (BIT(v, 0x19F, 3))
        return 1;
    return 0;
}

/* `v` takes the touch `hit` from `u` at u's point; pushed (flag 8 of +0x19F) by its offset. */
static inline void touch(Unit *v, Unit *u, u8 *hit, float *pos, int alpha)
{
    short d;

    func_0016AA60(v, u, hit, pos, &d, alpha);
    BIT(v, 0x19F, 3) = 1;
    v4_sub(v + 0x80, v + 0x90, v + 0x40);
}

/* 0x00171FE0, 0x190 bytes, matching. Unit `u` runs into `v` of its own side (+0x154): a push, unless
 * `v` cannot be touched, or `u` has flag 0x20 of +0x19C and `v` not. Whether it pushed. */
int func_00171FE0(Unit *u, Unit *v, u8 *hit)
{
    float p[4];
    u8 side;

    if (no_touch(v))
        return 0;
    side = U8(v, 0x154);
    if (U8(u, 0x154) != side)
        return 0;
    if (func_0016B9B0(v, u, hit, -1) != 0)
        return 0;
    if (BIT(u, 0x19C, 5) && BIT(v, 0x19C, 5) == 0)
        return 0;
    v4_copy(p, u + 0x90);
    touch(v, u, hit, p, -1);
    return 1;
}

/* 0x00172170, 0x10C bytes, matching. Unit `u` runs into an enemy `v` (a horse's rider takes it; nothing
 * for an empty horse). Whether it hit. */
int func_00172170(Unit *u, Unit *v, u8 *hit)
{
    float p[4];
    u8 side;

    if (U32(PTR(v, 0x210), 0x18) & 0x40)
        return 0;
    side = U8(v, 0x154);
    if (U8(u, 0x154) == side)
        return 0;
    if (func_0016B9B0(v, u, hit, -1) != 0)
        return 0;
    if (S32(v, 0x118) == 0x3C) {
        v = PTR(v, 0x28C);
        if (v == 0)
            return 0;
    }
    v4_copy(p, u + 0x90);
    touch(v, u, hit, p, -1);
    return 1;
}

typedef struct { u8 pad0[0x14E]; u8 tint; u8 pad14F[5]; u8 side; } Side;

/* 0x00172280, 0x1C8 bytes, matching. Horse `h` runs into `v` (on behalf of its rider): units of its own
 * side and weaker ones (level +0x1BA up to the horse's +0x1A) are knocked over, with func_0029F790;
 * returns 1 when a stronger enemy stops the horse. */
int func_00172280(Unit *h, Unit *v, u8 *hit)
{
    u8 *r, *kind, side;
    short d;
    float p[4];
    int reach;

    if (no_touch(v) || (r = PTR(h, 0x28C)) == 0)
        return 0;
    side = ((Side *)v)->side;
    if (((Side *)r)->side == side)
        return 0;
    if (func_0016B9B0(v, r, hit, U8(h, 0x14E) + 0x40) != 0)
        return 0;
    if (U8(v, 0x154) != U8(h, 0x154)) {
        kind = func_003DD3C0(U8(h, 0x180));
        reach = S16(kind, 0x1A);
        if (U8(v, 0x1BA) < reach)
            return 1;
    }
    v4_copy(p, h + 0x90);
    func_0016AA60(v, r, hit, p, &d, U8(h, 0x14E) + 0x40);
    func_0029F790(v, r, hit, ((Side *)h)->tint + 0x40);
    BIT(v, 0x19F, 3) = 1;
    v4_sub(v + 0x80, v + 0x90, v + 0x40);
    return 0;
}

static inline float times(float x, float k)
{
    return x * k;
}

/* 0x00172450, 0x64 bytes, matching. A horse's reach at angle `a`: an ellipse 45 wide and 140 long. */
float func_00172450(float a)
{
    float s, c, r;

    f_sincos(a, &s, &c);
    s = times(s, 45.0f);
    r = s * s;
    c = times(c, 140.0f);
    return v_sqrt(r + c * c);
}
