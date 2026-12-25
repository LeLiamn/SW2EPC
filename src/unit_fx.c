/*
 * unit_fx.c - the effects attached to the battle's actors (weapon trails, auras, glows): each of
 * the 0x8F actors (0x630 bytes at 0x00574DE0) has an effect slot record of 0x70 bytes at
 * 0x0074B868. Original file name unknown (0x0023EF50-0x002409AC).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Slot record: +0x00 free trail places (8 at start), +0x04 free aura places (4), +0x08 the
 * effect bits shown last, +0x0C 4 auras, +0x1C 13 effects by part, +0x50 8 trails.
 */

#define SW2E_FILE_UNIT_FX_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001C87B0
int func_001C87B0(int, int, unsigned short, unsigned int);
#define SW2E_OWN_PROTO_func_001C8BE0
int func_001C8BE0(int, unsigned char *);   /* a position */
#define SEEN_AT(p) (p)
#else
#define SEEN_AT(p) PS2_ADDR(p)
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int free_trails;         /* +0x00 */
    int free_auras;          /* +0x04 */
    u32 shown;               /* +0x08 the effect bits last shown */
    SW2E_PFIELD(u8 *) aura[4]; /* +0x0C */
    SW2E_PFIELD(u8 *) part[13]; /* +0x1C */
    SW2E_PFIELD(u8 *) trail[8]; /* +0x50 */
} FxSlots;

extern FxSlots g_0074B868[0x8F];
extern u8 g_00574DE0[][0x630];           /* the actors */
extern u32 g_00410670[12];               /* the weapon element effects, by bit */

#define g_70000D60 (*(int *)PS2_PTR(0x70000D60))  /* (scratchpad) the effect layer */


int func_00240000(int k, u8 *a, u8 c, FxSlots *s, int part, u32 bits, u32 bit, u32 f, int keep);
int func_00240120(int k, u8 *a, FxSlots *s, u32 bits, u32 bit, u32 c);
void func_002401C0(u8 *a, FxSlots *s, int part);
int func_00240420(u32 k);
void func_00240450(u32 k, u8 *e);

/* 0x0023EF50, 0x38 bytes, matching. Turns colours 0x14 / 0x15 into 0x12 / 0x13. */
void func_0023EF50(u8 *c)
{
    if (*c == 0x14)
        *c = 0x12;
    else if (*c == 0x15)
        *c = 0x13;
}

/* 0x0023EF90, 0x32C bytes, matching. Actor `a`'s weapon effects for bits `bits` (0-4) in colours `c1`,
 * `c2` (swapped by weapon kind). */
/* Whether no effect runs on parts 3 and 4. */
static inline int blades_free(FxSlots *s)
{
    int ok = SW2E_PGET(u8 *, s->part[3]) == 0;

    if (ok)
        ok = SW2E_PGET(u8 *, s->part[4]) == 0;
    return ok;
}

void func_0023EF90(u8 *a, FxSlots *s, u32 bits, u8 c1, u8 c2)
{
    u32 f;
    int on;
    u8 *m = PS2_LOADP(u8 *, (a + 0x110));

    if (func_0016C040(a) != 0)
        f = 0x200;
    else
        f = 0;
    switch (m[0x1C]) {
    case 5:
    case 6:
    case 0x11:
        if (c1 == 0x15)
            c1 = 0x14;
        else if (c2 == 0x15)
            c2 = 0x14;
        break;
    case 0xF:
        if (c1 == 0x14)
            c1 = 0x15;
        else if (c2 == 0x14)
            c2 = 0x15;
        break;
    }
    func_0023EF50((u8 *)&c1);
    func_0023EF50((u8 *)&c2);
    if (c1 == '.')
        c1 = 0x12;
    on = func_001C8BE0(5, SEEN_AT(a + 0x40));
    f |= 8;
    func_00240000(0x27, a, c1, s, 2, bits, 2, f, !on);
    func_00240000(0xB, a, c1, s, 3, bits, 0x10, f, !on);
    func_00240000(0xB, a, c2, s, 4, bits, 0x10, f, !on);
    if (!blades_free(s))
        on = 0;
    func_00240000(0x33, a, c1, s, 3, bits, 4, f, !on);
    func_00240000(0x33, a, c2, s, 4, bits, 4, f, !on);
    if (!blades_free(s))
        on = 0;
    func_00240000(0x34, a, c1, s, 3, bits, 8, f, !on);
    func_00240000(0x34, a, c2, s, 4, bits, 8, f, !on);
    func_00240000(10, a, c1, s, 0, bits, 1, f, !on);
    func_00240000(10, a, c2, s, 1, bits, 1, f, !on);
}

/* 0x0023F2C0, 0x468 bytes, matching. Actor `a`'s aura effects for bits `bits` (0x100000-0x1000000) in the
 * two element colours `c`. */
void func_0023F2C0(u8 *a, FxSlots *s, u32 bits, u8 *c)
{
    int r;
    u32 f[2];
    u8 *m = PS2_LOADP(u8 *, (a + 0x110));
    int none;
    u32 k;

    if (c[0] == '.')
        c[0] = 0x14;
    for (k = 0; k < 2; k++) {
        if (func_0016C040(a) != 0)
            f[k] = 0x200;
        else
            f[k] = 0;
        if ((u32)(c[k] - 0x14) < 2 && m[0x1C] != 0x18 && m[0x1C] != 5) {
            switch (m[0x1C]) {
            case 0:
            case 1:
            case 6:
            case 0xC:
            case 0xE:
            case 0x10:
            case 0x12:
            case 0x14:
                f[k] |= 0x200000;
                break;
            default:
                f[k] |= 0x100000;
                break;
            }
        }
    }
    none = !func_001C8BE0(5, SEEN_AT(a + 0x40));
    r = func_00240000(0x48, a, c[0], s, 0xB, bits, 0x100000, f[0] | 0x10, none);
    func_00240000(0x48, a, c[1], s, 0xC, bits, 0x100000, f[1] | 0x10, none);
    if (r == 0) {
        r = func_00240000(0x49, a, c[0], s, 0xB, bits, 0x400000, f[0] | 0x10, none);
        func_00240000(0x49, a, c[1], s, 0xC, bits, 0x400000, f[1] | 0x10, none);
    }
    if (r == 0) {
        r = func_00240000(0x4A, a, c[0], s, 0xB, bits, 0x200000, f[0] | 0x10, none);
        func_00240000(0x4A, a, c[1], s, 0xC, bits, 0x200000, f[1] | 0x10, none);
    }
    if (r != 0)
        return;
    switch (m[0x1C]) {
    case 0:
    case 1:
    case 5:
    case 6:
    case 0xB:
    case 0xE:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x16:
        if (c[0] == 0x15)
            c[0] = 0x14;
        break;
    case 0xF:
        if (c[0] == 0x14)
            c[0] = 0x15;
        break;
    case 0x14:
        if ((*(u32 *)(PS2_LOADP(u8 *, (a + 0x210)) + 0x18) & 0x8000000) != 0) {
            if (c[0] == 0x15)
                c[0] = 0x14;
        } else {
            if (c[0] == 0x14)
                c[0] = 0x15;
        }
        break;
    case 0xA:
    case 0x17:
    case 0x18:
    case 0x19:
        break;
    }
    for (k = 0; k < 2; k++) {
        if ((f[k] & 0x300000) != 0)
            func_00240120(3, a, s, bits, 0x800000, c[k]);
        else
            func_00240120(2, a, s, bits, 0x800000, c[k]);
    }
}

/* 0x00240000, 0x114 bytes, matching. Turns effect `k` of part `part` on or off as bit `bit` of `bits`
 * changes against the shown ones; whether it changed (or was due to show). */
int func_00240000(int k, u8 *a, u8 c, FxSlots *s, int part, u32 bits, u32 bit, u32 f, int keep)
{
    int r = 0;

    if ((bits & bit) != 0 && (s->shown & bit) == 0) {
        if (keep == 0 && c < 0x2E) {
            if (SW2E_PGET(u8 *, s->part[part]) != 0)
                func_002401C0(a, s, part);
            g_70000D60 = 0;
            SW2E_PSET(s->part[part], (u8 *)PS2_PTR(func_001C87B0(k, PS2_ADDR(a), c, f | 1)));
        }
        r = 1;
    } else if ((bits & bit) == 0 && (s->shown & bit) != 0) {
        if (SW2E_PGET(u8 *, s->part[part]) != 0)
            func_002401C0(a, s, part);
        r = 1;
    }
    return r;
}

/* 0x00240120, 0x94 bytes, matching. Starts aura `k` of colour `c` when bit `bit` turns on and no aura of
 * that kind and colour runs. */
int func_00240120(int k, u8 *a, FxSlots *s, u32 bits, u32 bit, u32 c)
{
    int r = 0;
    int none = 1;
    u32 j;
    u8 cc;

    if ((bits & bit) != 0 && (s->shown & bit) == 0) {
        j = 0;
        cc = c;
        for (; j < 4; j++) {
            u8 *e = SW2E_PGET(u8 *, s->aura[j]);

            if (e != 0 && *(int *)(e + 0x10) == k && *(u32 *)(e + 0x4C) == cc)
                none = 0;
        }
        if (none && cc < 0x2E)
            func_0021A400(k, PS2_ADDR(a), c);
        r = 1;
    }
    return r;
}

/* 0x002401C0, 0xB8 bytes, matching. Stops part `part`'s effect (kept as a fading trail when there is room). */
void func_002401C0(u8 *a, FxSlots *s, int part)
{
    SW2E_PFIELD(u8 *) *slot = (SW2E_PFIELD(u8 *) *)((u8 *)s->part + part * 4);

#define P_ SW2E_PGET(u8 *, *slot)
    if (P_ == 0)
        return;
    if (func_00240420(a[0x14E]) != 0) {
        u32 f;
        u8 *q;

        *(int *)(P_ + 0xFC) = 1;
        func_00240450(a[0x14E], P_);
        q = P_;
        f = *(u32 *)(q + 0x34) & ~1;
        *(u32 *)(q + 0x34) = f;
        *(u32 *)(q + 0x34) = f & ~2;
        *(u32 *)(P_ + 0x34) |= 0x800;
        SW2E_PSET(*slot, 0);
    } else if (P_ != 0) {
        *(u32 *)(P_ + 0x38) |= 8;
        SW2E_PSET(*slot, 0);
    }
#undef P_
}

/* 0x00240280, 0x38 bytes, matching. Stops all part effects. */
void func_00240280(FxSlots *s)
{
    u32 k;

    for (k = 0; k < 0xD; k++) {
        if (SW2E_PGET(u8 *, s->part[k]) != 0) {
            *(u32 *)(SW2E_PGET(u8 *, s->part[k]) + 0x38) |= 8;
            SW2E_PSET(s->part[k], 0);
        }
    }
}

/* 0x002402C0, 0x38 bytes, matching. Stops the trails. */
void func_002402C0(FxSlots *s)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        if (SW2E_PGET(u8 *, s->trail[k]) != 0)
            *(u32 *)(SW2E_PGET(u8 *, s->trail[k]) + 0x38) |= 8;
    }
}

/* 0x00240300, 0x54 bytes, matching. Stops the auras. */
void func_00240300(FxSlots *s)
{
    u32 k;

    for (k = 0; k < 4; k++) {
        if (SW2E_PGET(u8 *, s->aura[k]) != 0)
            func_0021A610(SW2E_PGET(u8 *, s->aura[k]));
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00240360, 0xB8 bytes, matching. Resets all actors' effect slots. */
void func_00240360(void)
{
    u32 k, j;

    for (k = 0; k < 0x8F; k++) {
        FxSlots *s = &g_0074B868[k];

        s->free_trails = 8;
        s->free_auras = 4;
        s->shown = 0;
        for (j = 0; j < 13; j++)
            SW2E_PSET(s->part[j], 0);
        for (j = 0; j < 8; j++)
            SW2E_PSET(s->trail[j], 0);
        for (j = 0; j < 4; j++)
            SW2E_PSET(s->aura[j], 0);
    }
    func_00253250();
}
#pragma pop

/* 0x00240420, 0x28 bytes, matching. Whether actor `k` has a free trail place. */
int func_00240420(u32 k)
{
    return g_0074B868[k & 0xFF].free_trails > 0;
}

/* 0x00240450, 0xA0 bytes, matching. Keeps effect `e` as one of actor `k`'s trails (else ends it). */
void func_00240450(u32 k, u8 *e)
{
    FxSlots *s;
    u8 j;

    if ((u8)k >= 0x8F)
        return;
    s = &g_0074B868[(u8)k];
    for (j = 0; j < 8; j++) {
        if (SW2E_PGET(u8 *, s->trail[j]) == 0)
            break;
    }
    if (j < 8) {
        SW2E_PSET(s->trail[j], e);
        s->free_trails--;
    } else if (e != 0) {
        *(u32 *)(e + 0x38) |= 8;
    }
}

/* 0x002404F0, 0xAC bytes, matching. Drops trail `e` of actor `k`. */
void func_002404F0(u32 k, u8 *e)
{
    FxSlots *s;
    u8 j;

    if ((u8)k >= 0x8F)
        return;
    s = &g_0074B868[(u8)k];
    for (j = 0; j < 8; j++) {
        if (SW2E_PGET(u8 *, s->trail[j]) == e)
            break;
    }
    if (j < 8) {
        SW2E_PSET(s->trail[j], 0);
        s->free_trails++;
        if (*(int *)(e + 0x24) == 0xF3)
            func_00253EA0(k, e[0xF8]);
    }
}

/* 0x002405A0, 0xA0 bytes, matching. Keeps aura `e` for actor `k` (else ends it). */
void func_002405A0(u32 k, u8 *e)
{
    FxSlots *s;
    u8 j;

    if ((u8)k >= 0x8F)
        return;
    s = &g_0074B868[(u8)k];
    for (j = 0; j < 4; j++) {
        if (SW2E_PGET(u8 *, s->aura[j]) == 0)
            break;
    }
    if (j < 4) {
        SW2E_PSET(s->aura[j], e);
        s->free_auras--;
    } else {
        func_0021A610(e);
    }
}

/* 0x00240640, 0x88 bytes, matching. Drops aura `e` of actor `k`. */
void func_00240640(u32 k, u8 *e)
{
    FxSlots *s;
    u8 j;

    if ((u8)k >= 0x8F)
        return;
    s = &g_0074B868[(u8)k];
    for (j = 0; j < 4; j++) {
        if (SW2E_PGET(u8 *, s->aura[j]) == e)
            break;
    }
    if (j < 4) {
        SW2E_PSET(s->aura[j], 0);
        s->free_auras++;
    }
}

/* 0x002406D0, 0xC0 bytes, matching. Ends all of actor `k`'s effects. */
void func_002406D0(u32 k)
{
    FxSlots *s;
    u32 j;
    u8 *a;
    int i = k & 0xFF;

    if (i >= 0x8F)
        return;
    s = &g_0074B868[i];
    a = g_00574DE0[i];
    func_00240280(s);
    func_002402C0(s);
    func_00240300(s);
    s->shown = 0;
    func_00253790(a);
    for (j = 0; j < 10; j++, a += 0x30) {
        u8 *e = a + 0x450;

        if (*(int *)(e + 0x28) != 0) {
            func_002088C0((u8 *)PS2_PTR(*(int *)(e + 0x28)));
            *(int *)(e + 0x28) = 0;
        }
    }
}

#pragma push
#pragma opt_strength_reduction off
/* 0x00240790, 0x220 bytes, matching. Updates actor `k`'s effects to bits `bits` (weapon colours from its
 * weapon's element bits). */
void func_00240790(u32 k, u32 bits)
{
    u8 *wp;
    u32 n;
    u32 last;
    FxSlots *s;
    u32 j;
    u8 *p;
    u8 *a;
    u8 c[2];
    int i;

    i = k & 0xFF;
    if (i >= 0x8F)
        return;
    a = g_00574DE0[i];
    if (*(int *)(a + 0x11C) == 0)
        return;
    s = &g_0074B868[i];
    wp = PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (a + 0x210)) + 0x14));
    if (wp != 0) {
        j = 0;
        n = 0;
        p = c;
        while (j < 0xC && n < 2) {
            if ((*(u16 *)(wp + 0x12) & 1 << j) != 0) {
                *p++ = (u8)g_00410670[j];
                n++;
            }
            j++;
        }
        if (n < 2) {
            p = &c[n];
            do {
                *p++ = 0x2E;
                n++;
            } while (n < 2);
        }
    } else {
        c[0] = 0x2E;
        c[1] = 0x2E;
    }
    last = s->shown;
    if ((bits & 0x1F) != 0 || (last & 0x1F) != 0)
        func_0023EF90(a, s, bits & 0x1F, c[0], c[1]);
    if ((bits & 0x3E0) != 0 || (last & 0x3E0) != 0)
        func_0023F730(a, s, bits & 0x3E0);
    if ((bits & 0x33C00) != 0 || (last & 0x33C00) != 0)
        func_0023FA40(a, s, bits & 0x33C00);
    if ((bits & 0xCC000) != 0 || (last & 0xCC000) != 0)
        func_0023FD60(a, s, bits & 0xCC000);
    if ((bits & 0x1F00000) != 0 || (last & 0x1F00000) != 0)
        func_0023F2C0(a, s, bits & 0x1F00000, c);
    s->shown = bits;
}
#pragma pop

/* 0x00240CA0, 0x110 bytes, matching. A mounted target for actor `u` (kind under 2, not riding, its
 * action allowing it: bit 3 of the action's flags, not bit 5): the first rider (mount kind 1)
 * within 260 flat / 220 high, not riding itself, in an action below 3, not inside a blocked
 * area cell, and in clear sight of `u` (0x001F2EF0 from u+0x90 to its +0x90 with u's radius
 * and range); 0 for none. */
u8 *func_00240CA0(u8 *u)
{
    u8 *v, *body, *p;
    u32 f;
    u32 rec[0x10];

    p = u + 0x1E0;
    if (u[0x14E] >= 2)
        return 0;
    if (*(int *)(p + 0xA8) == 0) {
        f = *(u32 *)((u8 *)PS2_PTR(*(u32 *)(p + 0x30)) + 0x18);
        if ((f & 8) != 0 && (f & 0x20) == 0) {
            v = (u8 *)func_001748B0(260.0f, 220.0f, u, 1);
            if (v != 0 && *(int *)(v + 0x28C) == 0 && *(u16 *)PS2_PTR(*(u32 *)(v + 0x210)) < 3U
                && func_001F3700(*(float *)((u8 *)PS2_PTR(*(u32 *)(v + 0x114)) + 0x88), (float *)(v + 0x90)) == 0) {
                rec[0] = PS2_ADDR(u + 0x90);
                rec[1] = PS2_ADDR(v + 0x90);
                rec[2] = PS2_ADDR(u);
                body = (u8 *)PS2_PTR(*(u32 *)(u + 0x114));
                ((float *)rec)[3] = *(float *)(body + 0x88);
                ((float *)rec)[4] = *(float *)(body + 0x84);
                func_001F2EF0((u8 *)rec);
                if (((u8 *)rec)[0x18] == 0)
                    return v;
            }
        }
    }
    return 0;
}
