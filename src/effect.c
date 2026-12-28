/*
 * effect.c - the battle's effects (original source file effect.c: its name is passed to the file
 * loader at 0x001C7620 and 0x001C77D0; the file likely starts earlier). Written so far: from
 * 0x001C0250.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The effect pack (0x0045D398) holds 0x18B effects ("EFB" files, see docs/formats/EFB.md) found
 * by offset; 15 effect runners of 0x350 bytes live at 0x0072D120.
 */

#define SW2E_FILE_EFFECT_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} EfBits8;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))    /* (scratchpad) the effect layer being drawn */
#define g_70000D64 (*(int *)PS2_PTR(0x70000D64))
#define g_70000D68 (*(int *)PS2_PTR(0x70000D68))
#define g_70000D6C (*(float *)PS2_PTR(0x70000D6C))  /* (scratchpad) the effects' time scale */

#ifdef SW2E_PC
extern ps2ptr g_0045D398_a;                   /* (small data) the effect pack */
#define g_0045D398 ((u8 *)PS2_PTR(g_0045D398_a))
#define g_0045D398_SET(v) (g_0045D398_a = PS2_ADDR(v))
#else
extern u8 *g_0045D398;
#define g_0045D398_a (*(ps2ptr *)&g_0045D398)
#define g_0045D398_SET(v) (g_0045D398 = (v))
#endif
extern u8 *g_0072C870[0x18B];            /* the effects by number */
extern u8 **g_0040BDC0[0x18B];           /* effects sharing another's (by number) */
extern u32 g_0045D324;                   /* (small data) 1: no sharing */
extern u32 g_0072D0F0[0xF];
extern u8 g_0072D120[0xF][0x350];        /* the effect runners */
extern u8 g_0072D130[];                  /* the same, from +0x10 (lists at +0x340) */
extern u32 g_0045D2C0, g_0045D374, g_0045D330, g_0045D380;
extern u8 *g_006D3370[5];
extern u32 g_0072C750[4];
extern u8 g_004084F0[], g_00408540[];

void func_001C8CF0(u32 k);
void func_001C9070(void);
void func_0020F420(void);
void func_0024F8A0(void);
void func_001023B0(void (*f)(void));

void func_001C1230(void);
void func_001C3490(u8 *run, u8 *part, u32 k, u8 *shared);

/* 0x001C0250, 0xEC bytes, matching. Opens the effect pack: its offsets made into addresses; "EFB" entries
 * become effects (and are set up), the others take the effect they share. */
#pragma push
#pragma opt_strength_reduction off
static inline void set_effect(int k, u8 *e)
{
    if (k < 0x18B)
        g_0072C870[k] = e;
}

void func_001C0250(void)
{
    u32 k, *e;

    if (g_0045D398 == 0)
        return;
    e = (u32 *)(g_0045D398 + 4);
    for (k = 0; k < 0x18B; k++, e += 2) {
#ifdef SW2E_PC
        *e = PS2_ADDR(g_0045D398 + *e);
#else
        *e = PS2_ADDR(g_0045D398_a + (u8 *)*e);
#endif
        if (g_0072C870[k] != 0)
            continue;
        if (*(u32 *)PS2_PTR(*e) != 0x00424645) {              /* "EFB" */
            if (g_0045D324 == 0 && g_0040BDC0[k] != 0)
                set_effect(k, g_0072C870[*(u32 *)g_0040BDC0[k]]);
        } else {
            set_effect(k, (u8 *)PS2_PTR(*e));
            func_001C8CF0(k);
        }
    }
}
#pragma pop

/* The three particle lists of a runner, from 0x0072D130 on: each has its elements, then two counts;
 * the list pointers (0x0072D470) follow. */
typedef struct {
    u8 list_0[0xF0];
    int n_F0, n_F4;
    u8 pad_F8[0x18];
    u8 list_1[0x118];
    int n_228, n_22C;
    u8 list_2[0x108];
    int n_338, n_33C;
    ps2ptr p_340, p_344, p_348;
    u8 pad_34C[4];
} RunnerLists;

static inline void reset_runner(int k)
{
    RunnerLists *r = (RunnerLists *)g_0072D130 + k;

    g_0072D0F0[k] = 0;
    r->n_F4 = 0;
    r->n_22C = 0;
    r->n_33C = 0;
    r->n_F0 = 0;
    r->n_228 = 0;
    r->n_338 = 0;
    r->p_340 = PS2_ADDR(r->list_0);
    r->p_344 = PS2_ADDR(r->list_1);
    r->p_348 = PS2_ADDR(r->list_2);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001C0340, 0x238 bytes, matching. Resets the effects: the 15 runners (their three part lists empty),
 * the effect layers and lights. */
void func_001C0340(void)
{
    u32 k;

    func_001CC500((unsigned int *)(g_004084F0), (unsigned int *)(g_00408540));
    for (k = 0; k < 0xF; k += 5) {
        reset_runner(k);
        reset_runner(k + 1);
        reset_runner(k + 2);
        reset_runner(k + 3);
        reset_runner(k + 4);
    }
    func_001CAFF0();
    func_001F1D50();
    if (g_0045D2C0 != 0)
        func_001C9070();
    g_0045D374 = 0;
    g_70000D60 = 0;
    g_70000D64 = 0;
    g_70000D68 = 0;
    g_70000D6C = 1.0f;
    for (k = 0; k < 5; k++)
        g_006D3370[k] = 0;
    for (k = 0; k < 4; k++)
        g_0072C750[k] = 0;
    func_0020F420();
    g_0045D330 = 0;
    func_001023B0(func_001C9390);
}
#pragma pop

/* 0x001C0580, 0x5C bytes, matching. Steps every effect kind. */
void func_001C0580(void)
{
    func_002EA9A0();
    func_00208550();
    func_0021A320();
    func_00228E70();
    func_0024EA80();
    func_002A7EC0();
    func_00240360();
    func_002AEBB0();
    func_002F0090();
}

/* 0x001C05E0, 0x2C bytes, matching. */
void func_001C05E0(void)
{
    func_002EB0F0();
    func_0021A440();
    func_002290E0();
}

/* 0x001C0610, 0xCC bytes, matching. Draws the effects (layers 2, 0, 1, 13, 6, 10, 5, 14, 4, 3). */
void func_001C0610(void)
{
    func_002F03B0();
    g_0045D380 = 0;
    g_70000D60 = 2;
    func_001C1230();
    g_70000D60 = 0;
    func_001C1230();
    g_70000D60 = 1;
    func_001C1230();
    g_70000D60 = 0xD;
    func_001C1230();
    g_70000D60 = 6;
    func_001C1230();
    g_70000D60 = 10;
    func_001C1230();
    g_70000D60 = 5;
    func_001C1230();
    g_70000D60 = 0xE;
    func_001C1230();
    g_70000D60 = 4;
    func_001C1230();
    g_70000D60 = 3;
    func_001C1230();
    func_0024F8A0();
    func_001C05E0();
}

/* 0x001C06E0, 0xB8 bytes, matching. Draws the later layers (5, 9, 4, 3, 6, 10, 14, 7, 8). */
void func_001C06E0(void)
{
    func_002F03B0();
    g_0045D380 = 0;
    g_70000D60 = 5;
    func_001C1230();
    g_70000D60 = 9;
    func_001C1230();
    g_70000D60 = 4;
    func_001C1230();
    g_70000D60 = 3;
    func_001C1230();
    g_70000D60 = 6;
    func_001C1230();
    g_70000D60 = 10;
    func_001C1230();
    g_70000D60 = 0xE;
    func_001C1230();
    g_70000D60 = 7;
    func_001C1230();
    g_70000D60 = 8;
    func_001C1230();
    func_0024F8A0();
}

/* 0x001C07A0, 0x104 bytes, matching. Draws layers 2, 0, 1, 13, 3 in the first pass, then 5, 9, 4, 6, 10,
 * 14, 7, 8. */
void func_001C07A0(void)
{
    func_002F03B0();
    g_0045D380 = 1;
    g_70000D60 = 2;
    func_001C1230();
    g_70000D60 = 0;
    func_001C1230();
    g_70000D60 = 1;
    func_001C1230();
    g_70000D60 = 0xD;
    func_001C1230();
    g_70000D60 = 3;
    func_001C1230();
    g_0045D380 = 0;
    g_70000D60 = 5;
    func_001C1230();
    g_70000D60 = 9;
    func_001C1230();
    g_70000D60 = 4;
    func_001C1230();
    g_70000D60 = 6;
    func_001C1230();
    g_70000D60 = 10;
    func_001C1230();
    g_70000D60 = 0xE;
    func_001C1230();
    g_70000D60 = 7;
    func_001C1230();
    g_70000D60 = 8;
    func_001C1230();
    func_001C05E0();
    func_0024F8A0();
}

/* 0x001C08B0, 0x90 bytes, matching. Draws layers 9, 4, 6, 10, 14, 7, 8. */
void func_001C08B0(void)
{
    g_0045D380 = 0;
    g_70000D60 = 9;
    func_001C1230();
    g_70000D60 = 4;
    func_001C1230();
    g_70000D60 = 6;
    func_001C1230();
    g_70000D60 = 10;
    func_001C1230();
    g_70000D60 = 0xE;
    func_001C1230();
    g_70000D60 = 7;
    func_001C1230();
    g_70000D60 = 8;
    func_001C1230();
    func_0024F8A0();
}

/* 0x001C0940, 0x80 bytes, matching. Draws layers 2, 4, 10, 11, 12, 3. */
void func_001C0940(void)
{
    g_0045D380 = 0;
    g_70000D60 = 2;
    func_001C1230();
    g_70000D60 = 4;
    func_001C1230();
    g_70000D60 = 10;
    func_001C1230();
    g_70000D60 = 0xB;
    func_001C1230();
    g_70000D60 = 0xC;
    func_001C1230();
    g_70000D60 = 3;
    func_001C1230();
    func_001C05E0();
}

/* What a part starts with: +0xC the time it begins. */
typedef struct { u32 a, b, c; float t; } PartHead;

/* 0x001C09C0, 0x1B4 bytes, matching. Starts the parts of effect `e` whose start time (+0x1C for kind 0,
 * +0x5C for kind 1) was reached since the last frame by runner `r` (+0x28 its time, +0x3C the
 * parts started, +0x4C their count), with the shared effect's parts when it matches. */
void func_001C09C0(u8 *r, u8 *e)
{
    u8 *shared;
    u32 *p;
    float step;
    u32 k;
    u32 done;
    u32 n;
    float from;

    p = PS2_LOADP(u32 *, (e + 0x14));
    n = *(u32 *)(e + 4);
    step = *(float *)(e + 0x10);
    done = *(u32 *)(r + 0x3C);
    from = *(float *)(r + 0x28) - f_max(step * g_70000D6C, step);
    shared = g_0045D324 == 0 ? (u8 *)g_0040BDC0[*(int *)(r + 0x24)] : 0;
    if (shared != 0 && *(u32 *)(shared + 4) != n)
        shared = 0;
    for (k = 0; k < n; k++, p += 2) {
        u32 bit = 1 << k;

        if ((done & bit) == 0) {
            if (p[0] == 0) {
                u8 *part = (u8 *)PS2_PTR(p[1]);
                PartHead *h = (PartHead *)(part + 0x10);

                if ((done & bit) == 0 && h->t > from && h->t <= *(float *)(r + 0x28)) {
                    func_001C3490(r, part, k, shared);
                    *(u32 *)(r + 0x3C) |= bit;
                    *(int *)(r + 0x4C) += 1;
                }
            } else if (p[0] == 1) {
                u8 *part = (u8 *)PS2_PTR(p[1]);
                PartHead *h = (PartHead *)(part + 0x50);

                if ((done & bit) == 0 && h->t > from && h->t <= *(float *)(r + 0x28)) {
                    func_001C4B10(r, part, k, PS2_ADDR(shared));
                    *(u32 *)(r + 0x3C) |= bit;
                    *(int *)(r + 0x4C) += 1;
                }
            }
        }
    }
}

#define g_70000150 (*(int *)PS2_PTR(0x70000150))    /* (scratchpad) the frame's buffer (0 / 1) */

extern u32 g_0045D2A8;                   /* (small data) the game paused */
extern float g_0045CC7C;                 /* (small data) the battle's slow motion factor */

void func_001C3890(float *p, int *list);
void func_001C4D10(u8 *r, float *p);
void func_001C46F0(u8 *r, float *p);

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define W32(o, off) (*(u32 *)((u8 *)(o) + (off)))

/* 0x001C0B80, 0xC4 bytes, matching. Steps runner `r`'s sprite parts (list +0): ended ones (past time 1)
 * are finished once (bit 0 of +0x2CC), the others drawn into this frame's list. */
void func_001C0B80(u8 *r)
{
    float *p;

    for (p = PS2_LOADP(float *, r); p != 0; p = PS2_LOADP(float *, (p + 5))) {
        u8 *q = (u8 *)p + 0x20;

        if (*p > 1.0f) {
            if (((EfBits8 *)(q + 0x2AC))->f0)
                func_001C39A0(PS2_ADDR(r), PS2_ADDR(p));
            else
                ((EfBits8 *)(q + 0x2AC))->f0 = 1;
        } else {
            func_001C3890(p, (int *)r + g_70000150 * 0x14 + 0x18);
        }
    }
}

/* 0x001C0C50, 0x84 bytes, matching. Steps runner `r`'s model parts (list +0x10). */
void func_001C0C50(u8 *r)
{
    float *p;

    for (p = PS2_LOADP(float *, (r + 0x10)); p != 0; p = PS2_LOADP(float *, (p + 7))) {
        if (*p > 1.0f)
            func_001C4F60(PS2_ADDR(r), PS2_ADDR(p));
        else
            func_001C4D10(r, p);
    }
}

/* 0x001C0CE0, 0xAC bytes, matching. Steps runner `r`'s strip parts (list +8). */
void func_001C0CE0(u8 *r)
{
    float *p;

    for (p = PS2_LOADP(float *, (r + 8)); p != 0; p = PS2_LOADP(float *, (p + 6))) {
        u8 *q = (u8 *)p + 0x30;

        if (*p > 1.0f) {
            if (((EfBits8 *)(q + 0x2AC))->f0)
                func_001C4A00(r, PS2_ADDR(p));
            else
                ((EfBits8 *)(q + 0x2AC))->f0 = 1;
        } else {
            func_001C46F0(r, p);
        }
    }
}

/* 0x001C0D90, 0x138 bytes, matching. At its end: whether runner `r` lives on (it loops when flag 1 of
 * +0x34: time back to 0, its parts restarted; otherwise it waits for its parts to end, then
 * ends with state 4). */
int func_001C0D90(u32 *r)
{
    u32 s = r[0xE];
    int on = 1;

    if (s & 4) {
        on = 0;
    } else if (s & 8) {
        r[0xE] = s | 4;
    } else if (r[0xD] & 1) {
        r[10] = 0;
        r[0x10] = r[0x10] + 1;
        r[0xE] &= ~4u;
        if (r[0xD] & 0x2000000) {
            u32 *p;

            for (p = (u32 *)PS2_PTR(r[0]); p != 0; p = (u32 *)PS2_PTR(p[5]))
                *p = 0;
            for (p = (u32 *)PS2_PTR(r[2]); p != 0; p = (u32 *)PS2_PTR(p[6]))
                *p = 0;
        } else {
            r[0xF] = 0;
            r[0x13] = 0;
        }
        if (r[0xD] & 2) {
            r[0xD] &= ~1u;
            r[0xD] &= ~2u;
        }
    } else if (r[4] == 0 && r[2] == 0 && r[0] == 0) {
        r[0xE] = s | 4;
    }
    return on;
}

/* Sets the effects' time scale. */
#define TIME_SCALE(slow, k)     \
    do {                        \
        g_70000D68 = slow;      \
        g_70000D6C = k;         \
    } while (0)

/* 0x001C0ED0, 0x1C8 bytes, matching. Whether runner `r` steps this frame, and its time scale: paused
 * games step only ending runners at a quarter (not runner 0xCF nor in state 4); runners with
 * flag 0x200 or 0x20000000 or in slow motion follow the battle's slow motion in the second
 * pass; plain ones step in the first pass, the others every other frame of the second. */
int func_001C0ED0(u8 *r)
{
    int run = 1;
    u32 flags, state;

    if (g_0045D2A8 != 0) {
        if (g_0045D374 == 4)
            TIME_SCALE(0, 1.0f);
        else if (*(int *)(r + 0x24) != 0xCF)
            TIME_SCALE(1, 0.25f);
        else
            TIME_SCALE(0, 1.0f);
    } else if ((flags = W32(r, 0x34)) & 0x200) {
        TIME_SCALE(0, 1.0f);
    } else if (flags & 0x20000000) {
        if (g_0045D380 != 0)
            TIME_SCALE(1, g_0045CC7C);
        else
            TIME_SCALE(0, 1.0f);
    } else if (((state = W32(r, 0x38)) & 1) == 0) {
        if ((flags & 1) == 0) {
            if (g_0045D380 != 0) {
                if (W32(r, 0x48) & 1)
                    TIME_SCALE(1, 2.0f * g_0045CC7C);
                else
                    run = 0;
                *(int *)(r + 0x48) += 1;
            } else {
                *(int *)(r + 0x38) = state | 8;
                run = 0;
            }
        } else if ((flags & 0x40000000) == 0) {
            if (g_0045D380 != 0)
                TIME_SCALE(1, g_0045CC7C);
            else
                TIME_SCALE(0, 1.0f);
        }
    } else if (g_0045D380 != 0) {
        TIME_SCALE(1, g_0045CC7C);
    } else {
        TIME_SCALE(0, 1.0f);
    }
    return run;
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
/* 0x001C10A0, 0x190 bytes, matching. Steps runner `r`: its fading (flags 0x800 / 0x400), its new parts,
 * its three part lists and its time. Whether it lives on. */
int func_001C10A0(u8 *r)
{
    u8 *e = PS2_LOADP(u8 *, (r + 0x20));
    u32 v;
    int on;
    u32 f = W32(r, 0x34);
    if (f & 0x800) {
        F32(r, 0x2C) = F32(r, 0x2C) - 0.0626f;
        if (F32(r, 0x2C) <= 0.0f)
            W32(r, 0x38) |= 8;
    } else if ((f & 0x400) && (F32(r, 0x2C) = F32(r, 0x2C) - 0.135f) <= 0.0f) {
        W32(r, 0x38) |= 8;
    }
    if ((W32(r, 0x38) & 0xC) == 0 && func_001C0ED0(r) != 0) {
        if (W32(r, 0x4C) < W32(e, 4))
            func_001C09C0(r, e);
        func_001C0B80(r);
        func_001C0C50(r);
        func_001C0CE0(r);
        {
        u8 *s = (u8 *)PS2_PTR(0x70000000);
        v = *(int *)(s + 0xD68);
        on = v;
        if (on == 0)
            F32(r, 0x28) = F32(r, 0x28) + F32(e, 0x10);
        else
            F32(r, 0x28) = F32(e, 0x10) * *(float *)(s + 0xD6C) + F32(r, 0x28) + 0.0f;
        }
    }
    if (F32(r, 0x28) >= 1.0f || (W32(r, 0x38) & 0xC))
        return func_001C0D90((u32 *)r);
    return 1;
}
#pragma pop

void func_001C1360(u8 *e);
void func_001C1440(u8 *e);
void func_001C1530(u8 *e);

/* 0x001C1230, 0x128 bytes, matching. Steps the effects of the current layer (its three kinds of runners,
 * ending those that are done) and notes whether the layer has any. */
void func_001C1230(void)
{
    u8 *l = g_0072D130 + g_70000D60 * 0x350;
    u8 *a = PS2_LOADP(u8 *, (l + 0xF4)), *b = PS2_LOADP(u8 *, (l + 0x22C)), *c = PS2_LOADP(u8 *, (l + 0x33C));

    if (a != 0 || b != 0 || c != 0)
        g_0072D0F0[g_70000D60] = 1;
    else
        g_0072D0F0[g_70000D60] = 0;
    for (; a != 0; a = PS2_LOADP(u8 *, (a + 0xF4))) {
        if (func_001C10A0(a) == 0)
            func_001C1360(a);
    }
    for (; b != 0; b = PS2_LOADP(u8 *, (b + 0x11C))) {
        if (func_001C10A0(b) == 0)
            func_001C1440(b);
    }
    for (; c != 0; c = PS2_LOADP(u8 *, (c + 0x10C))) {
        if (func_001C10A0(c) == 0)
            func_001C1530(c);
    }
}

/* Frees a runner's three part lists. */
static inline void free_parts(u8 *e)
{
    func_001C3A60(PS2_ADDR(e));
    func_001C4AC0(PS2_ADDR(e));
    func_001C4FF0(PS2_ADDR(e));
}

/* 0x001C1360, 0xDC bytes, matching. Ends a world effect: its sound, its follow slot, out of the layer's
 * list, its parts freed, back to the free list. */
void func_001C1360(u8 *e)
{
    u8 *l = g_0072D130 + g_70000D60 * 0x350;

    if (W32(e, 0x100) < 0xFF)
        func_002AF070(W32(e, 0x100));
    if (W32(e, 0x108) < 5 && g_006D3370[W32(e, 0x108)] == e)
        g_006D3370[W32(e, 0x108)] = 0;
    PS2_STOREP(u8 *, (PS2_LOADP(u8 *, (e + 0xF0)) + 0xF4), PS2_LOADP(u8 *, (e + 0xF4)));
    if (PS2_LOADP(u8 *, (l + 0x340)) == e)
        PS2_STOREP(u8 *, (l + 0x340), PS2_LOADP(u8 *, (e + 0xF0)));
    if (PS2_LOADP(u8 *, (e + 0xF4)) != 0)
        PS2_STOREP(u8 *, (PS2_LOADP(u8 *, (e + 0xF4)) + 0xF0), PS2_LOADP(u8 *, (e + 0xF0)));
    free_parts(e);
    func_001CB3D0(e);
}

/* 0x001C1440, 0xEC bytes, matching. Ends a unit effect: its two sounds, out of the list, its parts freed,
 * back to the free list (unless flag 0x8000000: only cleared). */
void func_001C1440(u8 *e)
{
    u8 *l = g_0072D130 + g_70000D60 * 0x350;

    if (*(int *)(e + 0x110) != 0x40)
        func_0024F850(*(int *)(e + 0x110));
    if (*(int *)(e + 0x114) != 0x40)
        func_0024F850(*(int *)(e + 0x114));
    PS2_STOREP(u8 *, (PS2_LOADP(u8 *, (e + 0x118)) + 0x11C), PS2_LOADP(u8 *, (e + 0x11C)));
    if (PS2_LOADP(u8 *, (l + 0x344)) == e)
        PS2_STOREP(u8 *, (l + 0x344), PS2_LOADP(u8 *, (e + 0x118)));
    if (PS2_LOADP(u8 *, (e + 0x11C)) != 0)
        PS2_STOREP(u8 *, (PS2_LOADP(u8 *, (e + 0x11C)) + 0x118), PS2_LOADP(u8 *, (e + 0x118)));
    free_parts(e);
    if ((W32(e, 0x34) & 0x8000000) == 0) {
        func_001CB4A0(e);
    } else {
        *(u32 *)(e + 0xFC) = 0;
        *(u32 *)(e + 0x118) = 0;
        *(u32 *)(e + 0x11C) = 0;
    }
}

/* 0x001C1530, 0xB0 bytes, matching. Ends a weapon effect: its trail, out of the list, freed. */
void func_001C1530(u8 *e)
{
    u8 *l = g_0072D130 + g_70000D60 * 0x350;

    if (*(u32 *)(e + 0xFC) != 0)
        func_002404F0((PS2_LOADP(u8 *, (e + 0xF0)))[0x14E], e);
    PS2_STOREP(u8 *, (PS2_LOADP(u8 *, (e + 0x108)) + 0x10C), PS2_LOADP(u8 *, (e + 0x10C)));
    if (PS2_LOADP(u8 *, (l + 0x348)) == e)
        PS2_STOREP(u8 *, (l + 0x348), PS2_LOADP(u8 *, (e + 0x108)));
    if (PS2_LOADP(u8 *, (e + 0x10C)) != 0)
        PS2_STOREP(u8 *, (PS2_LOADP(u8 *, (e + 0x10C)) + 0x108), PS2_LOADP(u8 *, (e + 0x108)));
    free_parts(e);
    func_001CB570(e);
}

typedef unsigned long long u64;
extern int g_0045D464;                   /* (small data) the stage's look kind (0-4) */
extern u8 g_0073D500[];                  /* the screen-band packets */
extern u64 g_0040C3F0;
extern u32 g_0040D5A0[5][7];             /* per look: the two band headers' colours and values */
extern u32 g_0040D2E0[5][7][4];          /* per look: the seven strips' colours */
extern float g_0040D510[5][7];           /* per look: the seven strips' heights */

#define PK32(o) (*(u32 *)(g_0073D500 + (o)))
#define PK64(o) (*(u64 *)(g_0073D500 + (o)))
#define PKF(o) (*(float *)(g_0073D500 + (o)))

/* 0x0020F420, 0x264 bytes. Builds the screen-band packets at 0x0073D500 for the stage's look:
 * two 0xE0-byte headers (VIF STCYCL / UNPACK, the look's seven values at +0xC4), the GIF tags at
 * +0x1C0, and seven 0x70-byte strips from +0x1F0 (two vertices each, -h / -h/2 and h / h/2, the
 * look's colour). */
void func_0020F420(void)
{
    int k = g_0045D464, i;
    u32 o;

    if (k >= 5)
        k = 0;
    PK64(0x1C0) = 0x1000000000008002ULL;
    PK64(0x1C8) = 0xE;
    PK64(0x1D0) = 0x8000000048ULL;
    PK64(0x1D8) = 0x42;
    PK64(0x1E0) = g_0040C3F0;
    PK64(0x1E8) = 6;
    for (i = 0, o = 0; i < 2; i++, o += 0xE0) {
        int j;

        PK32(o) = 0;
        PK32(o + 4) = 0;
        PK32(o + 8) = 0x13000000;
        PK32(o + 0xC) = 0x6C0D0000;
        for (j = 0; j < 7; j++)
            PK32(o + 0xC4 + j * 4) = g_0040D5A0[k][j];
    }
    PK32(0x1F0) = 0;
    PK32(0x1F4) = 0;
    PK32(0x1F8) = 0x13000000;
    PK32(0x1FC) = 0x6C318000;
    for (i = 0, o = 0x1F0; i < 7; i++, o += 0x70) {
        float h = g_0040D510[k][i];
        u32 *c = g_0040D2E0[k][i];
        int j;

        PK64(o + 0x10) = 0x302F400000008002ULL;
        PK64(o + 0x18) = 0x412;
        PKF(o + 0x40) = h * -1.0f;
        PKF(o + 0x44) = h * -1.0f / 2.0f;
        PK32(o + 0x48) = 0xFFF50;
        PK32(o + 0x4C) = 0;
        PKF(o + 0x70) = h;
        PKF(o + 0x74) = h / 2.0f;
        PK32(o + 0x78) = 0xFFF50;
        PK32(o + 0x7C) = 0;
        PK32(o + 0x20) = 0;
        PK32(o + 0x24) = 0;
        PKF(o + 0x28) = 1.0f;
        PK32(o + 0x2C) = 0;
        PKF(o + 0x50) = 1.0f;
        PKF(o + 0x54) = 1.0f;
        PKF(o + 0x58) = 1.0f;
        PK32(o + 0x5C) = 0;
        for (j = 0; j < 4; j++) {
            PK32(o + 0x30 + j * 4) = c[j];
            PK32(o + 0x60 + j * 4) = c[j];
        }
    }
}

/* Whether a float is within 0.001 of 0. */

/* Whether the three numbers at `v` are near 0. */
static inline int near_zero(const float *v)
{
    if (v[0] > 0.001f)
        return 0;
    if (v[0] < -0.001f)
        return 0;
    if (v[1] > 0.001f)
        return 0;
    if (v[1] < -0.001f)
        return 0;
    if (v[2] > 0.001f)
        return 0;
    if (v[2] < -0.001f)
        return 0;
    return 1;
}

/* 0x001C8CF0, 0x188 bytes, matching. Prepares loaded effect `k` (an EFB file, once: +8 set): its block
 * table (+0x14) and the blocks' offsets become addresses; type 1 blocks whose +0x40..+0x48 are
 * not all near 0 get flag 0x2000 (+8). */
void func_001C8CF0(u32 k)
{
    u8 *e = g_0072C870[k];
    u32 i;

    if (e != 0 && *(u32 *)(e + 8) == 0 && *(u32 *)e == 0x00424645) {    /* "EFB" */
    *(u32 *)(e + 0x14) += PS2_ADDR(e);
    for (i = 0; i < *(u32 *)(e + 4); i++) {
        u8 *t = (u8 *)PS2_PTR(*(u32 *)(e + 0x14) + i * 8);

        if (*(u32 *)t == 0) {
            {
            u8 *d = e + *(u32 *)(t + 4);

            *(u32 *)(t + 4) = PS2_ADDR(d);
        }
        } else if (*(u32 *)t == 1) {
            u8 *b = (u8 *)PS2_PTR(PS2_ADDR(e) + *(u32 *)(t + 4));

            *(u32 *)(t + 4) = PS2_ADDR(b);
            if (!near_zero((const float *)(b + 0x40)))
                W32(b, 8) |= 0x2000;
        }
    }
    *(u32 *)(e + 8) = 1;
    }
}

float sqrtf(float x);

extern u8 g_0077CFA0[][0x110];           /* the trails: 16 points, +8 the last, +9 / +0xA counts */

/* 0x002A8090, 0x128 bytes, matching. Trail `k` (0x110-byte records at 0x0077CFA0: +8 the head, +9 the
 * points, +0xA the points used, points from +0x10) follows matrix `m`'s position: a new head when
 * it moved 1 or more, else one point fewer. */
void func_002A8090(u32 k, const float *m)
{
    u8 *t;

    if (k >= 0x30)
        return;
    t = g_0077CFA0[k];
    if (v_dist(m + 12, t + t[8] * 0x10 + 0x10) >= 1.0f) {
        t[8]++;
        if (t[8] >= t[9])
            t[8] = 0;
        t[10] = t[9] > t[10] + 1 ? t[10] + 1 : t[9];
        v4_copy(t + t[8] * 0x10 + 0x10, m + 12);
    } else if (t[10] > 1) {
        t[10]--;
    }
}

extern u8 g_00755060[][0x20];           /* the glows: +0x14 a trail, +0x1D used, +0x1F a group */
extern u32 g_00755020[];                 /* the glow effect groups (PS2 addresses) */

/* 0x0024F8A0, 0x158 bytes, matching. Steps the actor trail effects (64 records of 0x20 at 0x00755060: +0
 * the point followed, +8 the time left, +0x14 its trail, +0x1D on, +0x1E timed, +0x1F its slot):
 * each trail follows its point (a unit matrix placed there), timed ones end at 0
 * (0x0024E6D0, 0.135 a frame); slots (0x00755020) no record uses any more are stopped. */
void func_0024F8A0(void)
{
    u8 *r;
    u32 i;
    u32 used;

    used = 0;
    for (i = 0; i < 0x40; i++) {
        r = g_00755060[i];
        if (r[0x1D] != 0) {
            used |= 1 << r[0x1F];
            if (*(u32 *)(r + 0x14) < 0x30) {
                float m[4][4];

                m4_unit(m);
                v4_copy(m[3], PS2_PTR(*(u32 *)r));
                func_002A8090(*(u32 *)(r + 0x14), m[0]);
            }
            if (r[0x1E] != 0) {
                *(float *)(r + 8) -= 0.135f;
                if (*(float *)(r + 8) <= 0.0f)
                    func_0024E6D0(r);
            }
        }
    }
    for (i = 0; i < 0x10; i++) {
        u8 *o = (u8 *)PS2_PTR(g_00755020[i]);

        if (o != 0 && (used & 1 << i) == 0) {
            *(u32 *)(o + 0x38) |= 8;
            g_00755020[i] = 0;
        }
    }
}
