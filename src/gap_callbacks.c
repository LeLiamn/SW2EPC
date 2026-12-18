/*
 * gap_callbacks.c - small functions reached only through code tables (or not at all): the
 * officer-based count rules of table 0x004106C0, the draw-record node helpers next to
 * 0x002467D0, the int setters of the class table 0x0042A340 and a few one-line callbacks.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_GAP_CALLBACKS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Battle officer record (0xC0 bytes each from 0x006A3A30) of the unit `unit` (+0x178 index). */
extern u8 g_00693970[];                  /* the game state (officers from +0x100C0) */
#define UNIT_OFFICER(unit) (g_00693970 + *(short *)((unit) + 0x178) * 0xC0 + 0x100C0)

/* Free list of 8-byte nodes (+0 next) used by the draw records (set up by func_00246750). */
extern u32 g_0045D4E8;                   /* (small data) */
#define NODE_FREE g_0045D4E8

/* Float to unsigned int as the R5900 code converts it (values from 2^31 up go through a
 * subtraction and the top bit). */
static inline u32 to_u32(float f)
{
#ifndef SW2E_PC
    return (u32)f;                       /* (MWCC emits this test itself) */
#else
    if (f >= 2147483648.0f)
        return (u32)(int)(f - 2147483648.0f) | 0x80000000u;
    return (u32)(int)f;
#endif
}

/* At least 1: what the count rules below answer for results 0 and 1. */
static inline u32 at_least_one(float f, u32 n)
{
    u32 v = to_u32(f / (float)n);

    if (v > 1)
        return v;
    else
        return 1;
}

/* The same for `k` times `f`. */
static inline u32 at_least_one_k(float k, float f, u32 n)
{
    u32 v = to_u32(k * f / (float)n);

    if (v > 1)
        return v;
    else
        return 1;
}

/* (200 + officer value +0x8E) / 400, from the officer's values block at +0x80. */
static inline float value_scale(u8 *v)
{
    return (200.0f + (float)*(short *)(v + 0xE)) / 400.0f;
}

/* ---- dead one-line callbacks ------------------------------------------------------------- */

/* 0x00191230, 0x10 bytes, matching. Callback that sets *done to 1 and answers 0 (no reference to it in
 * the executable: dead code?). */
int func_00191230(int a, int b, int c, int *done)
{
    (void)a;
    (void)b;
    (void)c;
    *done = 1;
    return 0;
}

/* 0x001BB750, 0x10 bytes, matching. Same as func_00191230 (another copy; not referenced either). */
int func_001BB750(int a, int b, int c, int *done)
{
    (void)a;
    (void)b;
    (void)c;
    *done = 1;
    return 0;
}

/* 0x001C9060, 0x10 bytes, matching. Same as func_00191230 (another copy; not referenced either). */
int func_001C9060(int a, int b, int c, int *done)
{
    (void)a;
    (void)b;
    (void)c;
    *done = 1;
    return 0;
}

/* 0x00229F60, 0x34 bytes, matching. Sort comparator? Orders two records by the float at +8 (smaller
 * first): -1, 1 or 0 when equal. Not referenced by address in the executable. */
int func_00229F60(u8 *a, u8 *b)
{
    float fb = *(float *)(b + 8);
    float fa = *(float *)(a + 8);

    if (fa < fb)
        return -1;
    if (fa != fb)
        return 1;
    return 0;
}

/* ---- class table 0x0042A340 (methods taking the object and a value) ---------------------- */

extern u8 g_0074A140[];                  /* 20-byte records */

/* 0x0022D680, 0x4C bytes, matching. Stores `v` at +0xC of the object's 20-byte record (table 0x0074A140,
 * index at obj+8); a negative value stores 0 and answers 1 only for -4. */
int func_0022D680(u8 *obj, int v)
{
    u8 *rec = g_0074A140 + *(int *)(obj + 8) * 20;

    if (v >= 0) {
        *(int *)(rec + 0xC) = v;
    } else {
        *(int *)(rec + 0xC) = 0;
        if (v != -4)
            return 0;
    }
    return 1;
}

/* 0x0022D6D0, 0xC bytes, matching. Accepts only 0. */
int func_0022D6D0(u8 *obj, int v)
{
    (void)obj;
    return v == 0;
}

extern u8 g_0074A0A0[];                  /* 0x98-byte records */

/* 0x0022D770, 0x44 bytes, matching. Stores a non-negative `v` at +8 of the object's 0x98-byte record
 * (table 0x0074A0A0, index at obj+8); answers 0 for negative values. */
int func_0022D770(u8 *obj, int v)
{
    if (v < 0)
        return 0;
    *(int *)(g_0074A0A0 + *(int *)(obj + 8) * 0x98 + 8) = v;
    return 1;
}

/* ---- count rules of table 0x004106C0 (called by func_00247530 with a count and a unit) ---- */

/* 0x00246020, 0x100 bytes, matching. Rule 0: the unit's officer value +0x8A times its factor +0x98,
 * times byte +4 of the record at scratchpad 0x7000070C, divided by `n`; at least 1 (1 when
 * there is no such record). */
u32 func_00246020(u32 n, u8 *unit)
{
    u8 *o = UNIT_OFFICER(unit);
    u32 p = *(u32 *)PS2_PTR(0x7000070C);
    float f;

    if (p == 0)
        return 1;
    f = (float)(int)*(u8 *)PS2_PTR(p + 4) * ((float)*(short *)(o + 0x8A) * *(float *)(o + 0x98));
    return at_least_one(f, n);
}

/* 0x00246120, 0x134 bytes, matching. Rule 2: as rule 0, scaled by (200 + officer value +0x8E) / 400. */
#pragma push
#pragma opt_propagation off
u32 func_00246120(u32 n, u8 *unit)
{
    u8 *o = UNIT_OFFICER(unit);
    u32 p = *(u32 *)PS2_PTR(0x7000070C);
    u8 *v = o + 0x80;
    float k, f;

    if (p == 0)
        return 1;
    k = value_scale(v);
    f = (float)(int)*(u8 *)PS2_PTR(p + 4) * ((float)*(short *)(o + 0x8A) * *(float *)(o + 0x98));
    return at_least_one(k * f, n);
}
#pragma pop

/* 0x00246260, 0x114 bytes. Rule 3: 250 * (officer value +0x8A + 5), scaled by
 * (200 + value +0x8E) / 400, divided by `n`; at least 1. */
#pragma push
#pragma opt_propagation off
u32 func_00246260(u32 n, u8 *unit)
{
    u8 *v = UNIT_OFFICER(unit) + 0x80;
    float k, f;

    k = value_scale(v);
    f = 250.0f * ((float)*(short *)(v + 0xA) + 5.0f);
    return at_least_one(k * f, n);
}
#pragma pop

/* 0x00246380, 0xF0 bytes, matching. Rule 4: 5 * (officer value +0x8C times factor +0x9C + 200), divided
 * by `n`; at least 1. */
u32 func_00246380(u32 n, u8 *unit)
{
    u8 *o = UNIT_OFFICER(unit);
    float f = (float)*(short *)(o + 0x8C) * *(float *)(o + 0x9C);

    f += 200.0f;

    return at_least_one_k(5.0f, f, n);
}

/* ---- draw record helpers (record +0x10 node, +0x14 object); none is referenced by address -- */

/* 0x00246790, 0x34 bytes, matching. Takes a node from the free list (its +4 cleared); when there was
 * one, sets byte +0x68 of the record's object to 1. Answers the node (0: none). */
u32 func_00246790(u8 *rec)
{
    u32 node = NODE_FREE;

    if (node != 0) {
        NODE_FREE = *(u32 *)PS2_PTR(node);
        *(u32 *)PS2_PTR(node + 4) = 0;
    }
    if (node != 0)
        *(u8 *)PS2_PTR(*(u32 *)(rec + 0x14) + 0x68) = 1;
    return node;
}

/* 0x00246860, 0x34 bytes, matching. Adds `dt` to the timer (float +4) of the record's node; 1 once it
 * reaches 0.2. Called as a class step (dt, object), so dt comes first. */
int func_00246860(float dt, u8 *rec)
{
    float *t = (float *)PS2_PTR(*(u32 *)(rec + 0x10) + 4);
    int r = 1;

    *t = *t + dt;
    if (*t < 0.2f)
        r = 0;
    return r;
}

/* 0x00246AD0, 0x20 bytes, matching. Takes a node from the free list (its +4 cleared); answers it (0:
 * none). */
u32 func_00246AD0(u8 *rec)
{
    u32 node = NODE_FREE;

    (void)rec;
    if (node != 0) {
        NODE_FREE = *(u32 *)PS2_PTR(node);
        *(u32 *)PS2_PTR(node + 4) = 0;
    }
    return node;
}

/* 0x00246AF0, 0x14 bytes, matching. Gives the record's node back to the free list. */
void func_00246AF0(u8 *rec)
{
    u32 node = *(u32 *)(rec + 0x10);

    *(u32 *)PS2_PTR(node) = NODE_FREE;
    NODE_FREE = node;
}

/* 0x00246B10, 0x30 bytes, matching. Adds `dt` to the timer (float +4) of the record's node; 1 once it
 * reaches 1.0. Called as a class step (dt, object), so dt comes first. */
int func_00246B10(float dt, u8 *rec)
{
    float *t = (float *)PS2_PTR(*(u32 *)(rec + 0x10) + 4);
    int r = 1;

    *t = *t + dt;
    if (*t < 1.0f)
        r = 0;
    return r;
}
