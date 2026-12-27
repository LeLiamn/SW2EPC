/*
 * effect_glows.c - the link status effect.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EFFECT_GLOWS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned int u32;

float sqrtf(float x);
float fabsf(float x);
float vu0_sin(float a);                          /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                          /* VU0 micro subroutine 0x10 */
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */


/* Small data and scratchpad words. */
#define U(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(float *)((u8 *)(p) + (o)))
typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } Bits8;
#define BIT(p, o, n) (((Bits8 *)((u8 *)(p) + (o)))->f##n)
#define SP_D60 (*(u32 *)PS2_PTR(0x70000D60))
#define SP_RANDOM (*(u32 *)PS2_PTR(0x7000015C))

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm {
        .set noreorder
        abs.s r, a
        .set reorder
    }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif

/* The next pseudo-random number (0..0xFFFF). */
static inline u32 next_random(void)
{
    SP_RANDOM = SP_RANDOM * 0x41C64E6D + 0x3039;
    return (SP_RANDOM >> 16) & 0xFFFF;
}

/* Whether effect object `o` is shown / has run its time. */
static inline u32 effect_shown(u8 *o)
{
    return U(o, 0x34) & 1;
}
static inline int effect_done(u8 *o)
{
    int done = F(o, 0x28) >= 1.0f;

    if (done)
        done = !effect_shown(o);
    return done;
}

/* The link status of an actor. */
typedef struct {
    u8 unknown_00[0x2C];
    u32 partner;             /* +0x2C PS2 address of the other actor */
    u32 wait;                /* +0x30 the effect shown while waiting */
    u32 link;                /* +0x34 the link effect */
    u8 unknown_38[0x38];
    float mid[4];            /* +0x70 the point between both */
} LinkStatus;

/* 0x002510F0, 0x274 bytes, matching. The link status between actor `a` and its partner (st +0x2C) each
 * frame: its point (st +0x70) halfway between both chests (node 1); when the waiting effect
 * (st +0x30) has ended, or the actor's flag 0x27C bit 2 is set, a 5% chance of a rumble?
 * (0x00229050) when either is a player; else that effect is ended and the link effect started
 * (0xD with a player, else 0xCE) into st +0x34, which is let go once done. */
void func_002510F0(u8 *a, u32 *st)
{
    LinkStatus *s = (LinkStatus *)st;
    float *mid = s->mid;
    int kind;
    u32 flag;

    if (s->partner != 0 && U(a, 0x11C) != 0 && U(((u8 *)PS2_PTR(s->partner)), 0x11C) != 0) {
        float *p = func_0016A170(a, 1);
        float *q = func_0016A170(((u8 *)PS2_PTR(s->partner)), 1);

        v4_sub(mid, p + 12, q + 12);
        v4_scale(mid, mid, 0.5f);
        v4_add(mid, q + 12, mid);
    }
    if (s->wait != 0) {
        if ((U(((u8 *)PS2_PTR(s->wait)), 0x34) & 1) != 0 && BIT(a, 0x27C, 2) == 0) {
            u8 *o;

            if (a[0x14E] < 2 || ((u8 *)PS2_PTR(s->partner))[0x14E] < 2)
                kind = 0xD;
            else
                kind = 0xCE;
            if (func_0016C040(a) != 0 || func_0016C040(((u8 *)PS2_PTR(s->partner))) != 0)
                flag = 0x200;
            else
                flag = 0;
            flag |= 8;
            SP_D60 = 0;
            U(((u8 *)PS2_PTR(s->wait)), 0x34) &= ~1;
            U(((u8 *)PS2_PTR(s->wait)), 0x34) |= 0x800;
            s->wait = 0;
            o = func_001C8340(kind, (u8 *)mid, 0, flag);
            s->link = PS2_ADDR(o);
        } else if (func_002292F0(0) == 0 && next_random() % 100 < 5 &&
                   (a[0x14E] < 2 || ((u8 *)PS2_PTR(s->partner))[0x14E] < 2)) {
            func_00229050(0);
        }
    } else if (s->link != 0) {
        if (effect_done(((u8 *)PS2_PTR(s->link))) || (U(((u8 *)PS2_PTR(s->link)), 0x38) & 0xC) != 0)
            s->link = 0;
    }
}

