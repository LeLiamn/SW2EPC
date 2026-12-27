/*
 * misc_steps.c - a list line drawer, a GS strip copy packet, a timed spawner step for map objects
 * and an effect model part emitter step.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MISC_STEPS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* The original callers list the floats among the ints (same registers). */
#define SW2E_OWN_PROTO_func_001ABCE0
void func_001ABCE0(unsigned char *, int, float *, const unsigned int *, float, float, int, int);
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(p, id, pos, rgba, f1, f2, a, b)
#define SW2E_OWN_PROTO_func_002D6990
void func_002D6990(int, int, int, int, int, int, int, float, float);
#define DRAW_ICON(f1, f2, i, x, y, z, l, a, on) func_002D6990(i, x, y, z, l, a, on, f1, f2)
#else
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(f1, f2, p, id, pos, rgba, a, b)
#define DRAW_ICON(f1, f2, i, x, y, z, l, a, on) func_002D6990(f1, f2, i, x, y, z, l, a, on)
#endif
#include "sw2e_protos.h"
float func_002B9DC0(float a, float b);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Not decompiled yet: shapes from the machine code. */
void func_002CF670(int a, int x, int y, int b, int c, int alpha, int d, int on, int e);
u8 *func_002BD220(u8 *e);

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define W32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define H16(o, off) (*(u16 *)((u8 *)(o) + (off)))

/* ------------------------------------------------------------------------------------------- */

/* 0x003DDFB0, 0x3E8 bytes, matching. Draws line `i` of a list window at (x, y): the row background
 * (selected row: 0x2C90E0 when the window's +0x1174 flag is set, else 0x2C8500; other rows
 * 0x2C80A0), then a cell picked by `kind`: 0-9 a number/icon (0x2CFA00), 10-14 an icon
 * (0x2D6990) plus a mapped label (0x2CDE50), 15 a two-state check box (0x1ABCE0 + 0x2CF670).
 * The on/off value of each line is the window's int at +0x1180 + i*4. */
/* Kind code of a line kind: 0-9 as they are, 10-14 mapped, 15 kept, else 0. */
static inline int line_code(int kind)
{
    int k = 0;

    if (kind >= 0 && kind < 10)
        k = kind;
    else if (kind == 10)
        k = 1;
    else if (kind == 11)
        k = 3;
    else if (kind == 12)
        k = 2;
    else if (kind == 13)
        k = 4;
    else if (kind == 14)
        k = 5;
    else if (kind == 15)
        k = kind;
    return k;
}

/* The list part of the window (at +0x115C): +0x18 a flag, +0x24 the lines' on/off words. */
typedef struct { int x, y; } LinePos;
typedef struct {
    u8 pad_0[0x18];
    int flag;
    u8 pad_1c[8];
    int on[1];
} LineList;

/* The on/off word of line `i`. */
#define LINE_ON(l, i) ((int *)PS2_PTR(((u32)(i) << 2) + PS2_ADDR(l) + 0x24))
void func_003DDFB0(int i, int x, int y, int kind, int alpha)
{
    u8 *w = func_0021A630();
    LinePos at, box;
    LineList *l = (LineList *)(w + 0x115C);

    if (*(int *)(w + 0x1178) == i) {
        if (l->flag != 0)
            func_002C90E0(x, y, 0, 0x78, 0x18, 0x80, 0);
        else
            func_002C8500(x, y, 0, 0x78, 0x18, 0x80, 0);
    } else {
        func_002C80A0(x, y, 0, 0x78, 0x18, 0x80, 0);
    }
    at.x = x + 0x10;
    box.y = y + 1;

    if (kind >= 0 && kind < 10) {
        func_002CFA00(*(int *)(w + 0x28), at.x, box.y, 0, -1, -1, 0x80, 2, line_code(kind), alpha & 0xFF,
                      l->on[i], 0);
    } else if (kind >= 10 && kind < 15) {
        int *on = LINE_ON(l, i);

        DRAW_ICON(1.0f, 1.0f, 0, at.x + 2, box.y + 2, 0, 2, 0x80, *on);
        func_002CDE50(1.0f, 1.0f, *(int *)(w + 0x28), at.x + 0x41, box.y, 0, 2, 0x80, *on, line_code(kind));
    } else if (kind == 15) {
        float pos[4];
        u32 rgba;
        u8 *c = (u8 *)&rgba;
        int *on;

        pos[0] = (float)at.x;
        pos[1] = (float)box.y;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        on = LINE_ON(l, i);
        c[0] = *on != 0 ? 0x80 : 0x40;
        c[1] = *on != 0 ? 0x80 : 0x40;
        c[2] = *on != 0 ? 0x80 : 0x40;
        c[3] = 0x80;
        DRAW_IMAGE_RGBA(1.0f, 1.0f, (u8 *)PS2_PTR(*(u32 *)(w + 0x24)), 3, pos, &rgba, 2, 0);
        func_002CF670(*(int *)(w + 0x28), at.x, box.y + 2, 0, 2, alpha & 0xFF, 0x80, *on, 1);
    }
}

/* ------------------------------------------------------------------------------------------- */

/* GS A+D register write at qword `p` (two u64). */
#define AD(p, v, r) (*(u64 *)(p) = (u64)(v), *(u64 *)((p) + 2) = (u64)(r))

extern int g_0045D378;             /* (small data) split screen layout? */
extern u8 g_005B5030[0x10];        /* bit 0: two players? */
typedef struct { signed char on : 1; } StepBit;

/* The packet is written through a pointer to its last quadword: each helper below writes the next one
 * (or, for the header, writes at it) and returns its place. */

/* DMA cnt tag + VIF NOP / DIRECT for `n` quadwords. */
static inline void head_at(u32 *p, u32 n)
{
    p[0] = 0x10000000 | n;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000000 | n;
}
static inline u32 *head_next(u32 *p, u32 n)
{
    u32 *q = p + 4;

    head_at(q, n);
    return q;
}
/* A GIF tag or a GS register (value, register number). */
static inline u32 *reg_next(u32 *p, u64 value, u64 reg)
{
    u64 *q = (u64 *)(p + 4);

    q[0] = value;
    q[1] = reg;
    return (u32 *)q;
}
/* RGBAQ, UV, XYZ2, UV, XYZ2 of the picture's grey sprite. */
static inline u32 *sprite_next(u32 *p)
{
    u32 *q = p + 4;

    q[0] = 0x80;
    q[1] = 0x80;
    q[2] = 0x80;
    q[3] = 0x80;
    q[4] = 0;
    q[5] = 0;
    q[6] = 0;
    q[7] = 0;
    q[8] = 0x7000;
    q[9] = 0x7900;
    q[10] = 0;
    q[11] = 0;
    q[12] = 0xFF0;
    q[13] = 0x7F0;
    q[14] = 0;
    q[15] = 0;
    q[16] = 0x8FF0;
    q[17] = 0x86F8;
    q[18] = 0;
    q[19] = 0;
    return q;
}
#define GS_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | (u64)(x1) << 16 | (u64)(y0) << 32 | (u64)(y1) << 48)

/* 0x00229A40, 0x3D4 bytes, matching. Writes a GS packet that copies the texture at TBP 0x1320 (256 x 128)
 * as eight 64-pixel wide strips: per strip a scissor (x = k*64 .. k*64+63, full height), test,
 * alpha and TEX0 set-ups and one textured sprite. It ends with the scissor set back to the whole
 * screen, or to one half of it when bit 0 of 0x5B5030 is set (top half when 0x45D378 is 0,
 * bottom half else). Returns the packet's end. */
u32 *func_00229A40(u32 *p)
{
    u32 k;
    u32 *q;

    for (k = 0; k < 8; k++) {
        head_at(p, 2);
        q = p + 4;
        AD(q, 0x1000000000008001ULL, 0xE);
        p = reg_next(q, GS_SCISSOR(k * 0x40, (k + 1) * 0x40 - 1, 0, func_00100FC0() - 1), 0x40);
        p = head_next(p, 4);
        p = reg_next(p, 0x1000000000008003ULL, 0xE);
        p += 4;
        AD(p, 0x3C003, 0x47);                     /* TEST_1 */
        p += 4;
        AD(p, 0x8000000000ULL, 0x42);             /* ALPHA_1 */
        p += 4;
        AD(p, (long long)func_00106980(0x100) << 26 | 0x11320 | (long long)func_00106980(0x80) << 30, 6);   /* TEX0_1 */
        p = head_next(p, 6);
        p = reg_next(p, 0x50AF400000008001ULL, 0x43431);
        p = sprite_next(p) + 20;
    }
    head_at(p, 2);
    if (((StepBit *)g_005B5030)->on) {
        if (g_0045D378 == 0) {
            q = p + 4;
            AD(q, 0x1000000000008001ULL, 0xE);
            p = reg_next(q, GS_SCISSOR(0, func_00100FB0() - 1, 0, func_00100FC0() / 2 - 1), 0x40);
            return p + 4;
        } else {
            q = p + 4;
            AD(q, 0x1000000000008001ULL, 0xE);
            p = reg_next(q, GS_SCISSOR(0, func_00100FB0() - 1, func_00100FC0() / 2, func_00100FC0() - 1), 0x40);
            return p + 4;
        }
    } else {
        q = p + 4;
        AD(q, 0x1000000000008001ULL, 0xE);
        p = reg_next(q, GS_SCISSOR(0, func_00100FB0() - 1, 0, func_00100FC0() - 1), 0x40);
        return p + 4;
    }
}

/* ------------------------------------------------------------------------------------------- */

#define SEED (*(u32 *)PS2_PTR(0x7000015C))           /* (scratchpad) the random seed */

/* The frame's time step. */
static float frame_step(void)
{
    return func_0027F2B0();
}

/* 0x002BCC00, 0x3A0 bytes, matching. Steps the spawner state of stage object record `a` (PS2 address:
 * +0 object, +4 time, +0xA slot) over the frame. The slot (16 bytes at 0x799920: +0 free list
 * link, +4 entry, +8 count spawned, +0xA count to spawn, +0xC start time) uses entry `e` of
 * table `t` (0x30 bytes from t + 0x10: +0 repeats left, +1 value, +8/+0xC step x/z?, +0x18/+0x1A
 * count range, +0x1C interval, +0x20/+0x24 start time range, +0x28 delay). Each cycle: picks a
 * start time, calls the table's handler (t + 0) at that time, after the delay picks a random
 * count and spawns them (0x2BD220) one per interval. When the time passes the cycle's end:
 * returns 0 if the object has flag 8 at +0x69; otherwise uses one repeat, rescales the step
 * towards the object's position (x +0x30, z +0x38), frees the slot and returns 1. Returns 0 while
 * the cycle runs (time stored back at +4). */
typedef struct {
    ps2ptr next;             /* +0x00 free list link */
    u8 entry;                /* +0x04 */
    u8 pad_5[3];
    u16 done;                /* +0x08 spawned in this cycle */
    u16 count;               /* +0x0A to spawn */
    float start;             /* +0x0C */
} SpawnSlot;
typedef struct {
    u8 repeats;              /* +0x00 cycles left */
    u8 value;                /* +0x01 */
    u8 pad_2[6];
    float step_x, step_z;    /* +0x08 */
    u8 what[8];              /* +0x10 for the table's handler */
    u16 min, max;            /* +0x18 the count's range */
    float interval;          /* +0x1C */
    float from, to;          /* +0x20 the start time's range */
    float delay;             /* +0x28 */
    int pad_2c;
} SpawnEntry;
typedef struct { ps2ptr handler; u8 pad_4[12]; SpawnEntry entry[1]; } SpawnTable;
typedef struct { ps2ptr obj; float time; u8 pad_8[2]; u8 slot; } SpawnRec;
extern SpawnSlot g_00799920[];
#define TIME_PASSED(from, to, at) ((from) <= (at) && (at) < (to))
extern u32 g_0045D5E8;
static inline u32 random_below(u16 n)
{
    if (n != 0) {
        SEED = SEED * 0x41C64E6D + 0x3039;
        return (SEED >> 16 & 0xFFFF) % n;
    }
    return 0;
}
#pragma push
#pragma opt_loop_invariants off
int func_002BCC00(u8 *t, int a)
{
    SpawnRec *o = (SpawnRec *)PS2_PTR(a);
    SpawnSlot *s = &g_00799920[o->slot];
    SpawnEntry *e = &((SpawnTable *)t)->entry[s->entry];
    float now = o->time;
    float prev = now - frame_step();
    float begin, end, at;
    u8 *q;
    int n;

    for (;;) {
        if (((prev <= 0.0f) ^ 1) == 0 && 0.0f < now)
            s->start = func_002B9DC0(e->from, e->to);
        if (TIME_PASSED(prev, now, s->start))
            ((void (*)(int, int *))PS2_FUNC(((SpawnTable *)t)->handler))(PS2_ADDR(e) + 0x10, (int *)o);
        begin = s->start + e->delay;
        if (TIME_PASSED(prev, now, begin)) {
            n = (u16)(e->max - e->min);
            s->done = 0;
            s->count = e->min + random_below(n);
        }
        end = begin + (float)s->count * e->interval;
        while (s->done < s->count) {
            at = begin + (float)s->done * e->interval;
            if (!TIME_PASSED(prev, now, at))
                break;
            q = func_002BD220((u8 *)e);
            if (q != 0)
                H16(q, 0x96) = e->value;
            s->done++;
        }
        if (!(end <= now))
            break;
        prev -= end;
        now -= end;
    }
    o->time = now;
    if (((u8 *)PS2_PTR(o->obj))[0x69] & 8)
        return 0;
    e->repeats--;
    if (e->repeats > 0) {
        float *to = (float *)((u8 *)PS2_PTR(o->obj) + 0x30);
        float inv = 1.0f / e->repeats;

        e->step_x *= (float)(e->repeats + 1);
        e->step_z *= (float)(e->repeats + 1);
        e->step_x -= to[0];
        e->step_z -= to[2];
        e->step_x *= inv;
        e->step_z *= inv;
    }
    s->next = g_0045D5E8;
    g_0045D5E8 = PS2_ADDR(s);
    return 1;
}
#pragma pop

/* ------------------------------------------------------------------------------------------- */

#define G_70000D68 (*(int *)PS2_PTR(0x70000D68))     /* (scratchpad) time scale on? */
#define G_70000D6C (*(float *)PS2_PTR(0x70000D6C))   /* (scratchpad) the effects' time scale */

/* An effect runner's model part and its definition, as func_001C4D10 reads them. */
typedef struct {
    float time;              /* +0x00 */
    int base;                /* +0x04 */
    int left;                /* +0x08 emissions left */
    float acc;               /* +0x0C emission accumulator */
    float scale;             /* +0x10 */
    u32 def;                 /* +0x14 PS2 address of the definition */
    u8 pad18[0x10];
    int arg28;
    u32 arg2C;
} FxPart;
typedef struct {
    u32 unk00;
    u32 flags;               /* +0x04 */
    u8 pad08[0x14];
    int min;                 /* +0x1C */
    u32 unk20;
    float scale;             /* +0x24 */
    u8 pad28[0x38];
    float rate;              /* +0x60 */
} FxPartDef;

/* 0x001C4D10, 0x248 bytes, matching. Steps model part `p` of effect runner `r`: while emissions are left
 * (+8), scales +0x10 by the definition's factor (+0x24), adds to the emission accumulator (+0xC)
 * by the definition's mode (flags +4: 1 linear, 2 growing, 4 linear with a falling term),
 * takes its whole part as the count to emit (at least the minimum +0x1C, exactly it with flag
 * 0x100000), and emits them with 0x1C3AB0 (args +0x28/+0x2C). Then advances the part's time (+0)
 * by the definition's rate (+0x60, times the effects' time scale when on). */
void func_001C4D10(u8 *r, float *part)
{
    FxPart *p = (FxPart *)part;
    FxPartDef *def = (FxPartDef *)PS2_PTR(p->def);
    float rate = def->rate;
    int base, min, count, i;
    u32 flags;
    float v;

    if (G_70000D68 != 0)
        rate *= G_70000D6C;
    if (p->left > 0) {
        base = p->base;
        p->scale *= def->scale;
        flags = def->flags;
        min = (flags & 0x100000) ? def->min : 1;
        if (flags & 1) {
            p->acc = p->acc + (float)base * rate;
        } else if (flags & 2) {
            v = (float)(base * 2) * (rate * rate);
            v *= p->time;
            p->acc += v / rate;
        } else if (flags & 4) {
            v = (float)(base * 2) * (-1.0f * rate * rate);
            v *= p->time;
            p->acc += v / rate;
            p->acc = p->acc + 2.0f * (float)base * rate;
        }
        count = (int)p->acc;
        if (count >= min) {
            if (def->flags & 0x100000)
                count = min;
            p->acc -= (float)count;
            p->left -= count;
        } else {
            count = 0;
        }
        if (p->left < 0)
            count += p->left;
        for (i = 0; i < count; i++)
            func_001C3AB0(r, (u8 *)def, i, p->arg28, p->arg2C);
    }
    p->time += rate;
}
