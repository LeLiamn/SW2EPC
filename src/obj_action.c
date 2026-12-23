/*
 * obj_action.c - the battlefield's objects and their actions (gates, traps, switches): each map
 * object is 3 bytes (kind, side, data) in the list at (small data) 0x0045D540; running actions are
 * 50 records of 12 bytes at 0x007720C0 (owner, time, kind, argument; kind 0x1F = free). The kinds'
 * handlers are records of 0x30 bytes at 0x0043FE40. Probably the original ObjAction.c (whose name
 * is used at 0x0027F610). Written so far: 0x0027E460-0x0027F608.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027DEA0   /* the original callers here see it this way */
void func_0027DEA0(int, unsigned char);
#endif
#define SW2E_FILE_OBJ_ACTION_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    SW2E_PFIELD(u8 *) owner; /* +0x00 the object's unit (0 = a map object) */
    float time;              /* +0x04 */
    u8 kind;                 /* +0x08 0x1F = free */
    u8 arg;                  /* +0x09 */
    u8 pad_0A[2];
} ObjAct;

/* A kind's handlers (0x30 bytes). The handlers are code addresses in the PS2 data: on the PC
 * they stay 4-byte addresses, called through OBJ_FN (same code on the PS2). */
#ifdef SW2E_PC
#define OBJ_FIELD(ret, name, args) ps2ptr name
#define OBJ_FN(t, name) ((OBJ_T_##name)PS2_FUNC((t)->name))
#else
#define OBJ_FIELD(ret, name, args) ret (*name)args
#define OBJ_FN(t, name) ((t)->name)
#endif
typedef int (*OBJ_T_can)(int k);
typedef int (*OBJ_T_before)(int k, u8 *data, int how);
typedef int (*OBJ_T_after)(int k, u8 *data, int how);
typedef int (*OBJ_T_each)(u8 *data, u32 fn, u32 arg);
typedef int (*OBJ_T_step)(ObjAct *a);
typedef int (*OBJ_T_apply)(u8 *u, int how);
typedef int (*OBJ_T_state)(int k, u8 *data);
typedef void (*OBJ_T_reset)(int k, u8 *data, u8 v);
typedef void (*OBJ_T_event)(int k, u8 *data, int v);
typedef void (*OBJ_T_end)(ObjAct *a);
typedef struct {
    u32 unknown_00;
    OBJ_FIELD(int, can, (int k));                                   /* +0x04 */
    OBJ_FIELD(int, before, (int k, u8 *data, int how));             /* +0x08 */
    OBJ_FIELD(int, after, (int k, u8 *data, int how));              /* +0x0C */
    u32 flags;                                                      /* +0x10 */
    OBJ_FIELD(int, each, (u8 *data, u32 fn, u32 arg));             /* +0x14 for each unit concerned:
                                                                       fn(unit, arg), code and PS2 addresses */
    OBJ_FIELD(int, step, (ObjAct *a));                              /* +0x18 */
    OBJ_FIELD(int, apply, (u8 *u, int how));                        /* +0x1C */
    OBJ_FIELD(int, state, (int k, u8 *data));                      /* +0x20 the state byte kept */
    OBJ_FIELD(void, reset, (int k, u8 *data, u8 v));                /* +0x24 */
    OBJ_FIELD(void, event, (int k, u8 *data, int v));               /* +0x28 */
    OBJ_FIELD(void, end, (ObjAct *a));                              /* +0x2C */
} ObjKind;

extern ObjAct g_007720C0[50];
extern ObjKind g_0043FE40[];
#ifdef SW2E_PC
extern ps2ptr g_0045D540_a;                   /* (small data) the map objects (3 bytes each) */
#define g_0045D540 ((u8 *)PS2_PTR(g_0045D540_a))
#define g_0045D540_SET(v) (g_0045D540_a = PS2_ADDR(v))
#else
extern u8 *g_0045D540;
#define g_0045D540_a (*(ps2ptr *)&g_0045D540)
#define g_0045D540_SET(v) (g_0045D540 = (v))
#endif
extern u8 g_0045D544[3];
#ifdef SW2E_PC
extern ps2ptr g_0045D548_a;      /* (small data) per object values */
#define g_0045D548 ((u8 *)PS2_PTR(g_0045D548_a))
#define g_0045D548_SET(v) (g_0045D548_a = PS2_ADDR(v))
#else
extern u8 *g_0045D548;
#define g_0045D548_a (*(ps2ptr *)&g_0045D548)
#define g_0045D548_SET(v) (g_0045D548 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D54C_a;      /* (small data) per object values */
#define g_0045D54C ((u8 *)PS2_PTR(g_0045D54C_a))
#define g_0045D54C_SET(v) (g_0045D54C_a = PS2_ADDR(v))
#else
extern u8 *g_0045D54C;
#define g_0045D54C_a (*(ps2ptr *)&g_0045D54C)
#define g_0045D54C_SET(v) (g_0045D54C = (v))
#endif
extern u32 g_0045D550;
extern float g_0045D554;                 /* (small data) the action time step */
#ifdef SW2E_PC
extern ps2ptr g_0045D558_a;      /* (small data) object bit sets */
#define g_0045D558 ((u8 *)PS2_PTR(g_0045D558_a))
#define g_0045D558_SET(v) (g_0045D558_a = PS2_ADDR(v))
#else
extern u8 *g_0045D558;
#define g_0045D558_a (*(ps2ptr *)&g_0045D558)
#define g_0045D558_SET(v) (g_0045D558 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D55C_a;      /* (small data) object bit sets */
#define g_0045D55C ((u8 *)PS2_PTR(g_0045D55C_a))
#define g_0045D55C_SET(v) (g_0045D55C_a = PS2_ADDR(v))
#else
extern u8 *g_0045D55C;
#define g_0045D55C_a (*(ps2ptr *)&g_0045D55C)
#define g_0045D55C_SET(v) (g_0045D55C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D560_a;              /* (small data) each object's running action */
#define g_0045D560 ((ps2ptr *)PS2_PTR(g_0045D560_a))   /* (a table of PS2 addresses) */
#define g_0045D560_SET(v) (g_0045D560_a = PS2_ADDR(v))
#else
extern ObjAct **g_0045D560;
#define g_0045D560_a (*(ps2ptr *)&g_0045D560)
#define g_0045D560_SET(v) (g_0045D560 = (v))
#endif
extern u32 g_0045D564;                   /* (small data) the number of objects */
#define ACT_AT(k) SW2E_PGET(ObjAct *, g_0045D560[k])
#define ACT_SET(k, v) SW2E_PSET(g_0045D560[k], v)
#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;                   /* (small data) the battlefield map */
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif
extern u8 g_0073DC98[], g_0073DF28[];
extern u8 g_00669D60[];
extern int g_00669DB8[], g_00669F6C[];

#define UNITS PS2_GETP(u8 *, 0x700001D0)       /* (scratchpad) the stage units (0x70 bytes each) */
#define UNITS_SET(v) PS2_SETP(0x700001D0, v)
#define g_70000874 (*(u32 *)PS2_PTR(0x70000874))
#define g_70000878 (*(float *)PS2_PTR(0x70000878))
#define SETTINGS_FLAGS (*(u32 *)(g_00669D60 + 0x200))

void func_0027F6F0(void);
void func_0027F610(void);

void func_0027E800(u8 *u, int on);
int func_0027EB10(int k, u32 a);
int func_0027EC40(int k, u32 a);
void func_0027EFE0(int k, int how);

/* The kind of map object `k`. */
#define OBJ_KIND(k) (&g_0043FE40[g_0045D540[(k) * 3]])

/* 0x0027E460, 0x10 bytes, matching. */
u8 func_0027E460(int k)
{
    return g_0045D544[k];
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_propagation off
/* 0x0027E470, 0x180 bytes, matching. Steps the running actions (frees those that end). */
void func_0027E470(void)
{
    ObjAct *a = g_007720C0;
    u32 slow = SETTINGS_FLAGS & 0x100000;
    int k;

    k = 0;
    do {
        ObjKind *t;

        if (a->kind == 0x1F)
            continue;
        t = &g_0043FE40[a->kind];
        if (slow != 0 && (t->flags & 8) != 0) {
            if (t->end != 0)
                OBJ_FN(t, end)(a);
            continue;
        }
        if ((t->flags & 0x10) == 0) {
            *(float *)&g_0045D554 = g_70000878;
            *(float *)&g_0045D550 = *(float *)PS2_PTR(0x70000874);
        } else {
            *(volatile u32 *)&g_0045D554 = 0x3CA3D70A;   /* 0.02f */
            g_0045D550 = 0x42480000;            /* 50.0f */
        }
        a->time += g_0045D554;
        if (OBJ_FN(t, step)(a) != 0) {
            if (a->owner == 0) {
                u32 j, n = g_0045D564;

                for (j = 0; j < n; j++) {
                    if (a == ACT_AT(j)) {
                        ACT_SET(j, 0);
                        break;
                    }
                }
            } else {
                SW2E_PGET(u8 *, a->owner)[0x6A] = 0xFF;
            }
            a->kind = 0x1F;
        }
    } while (a++, ++k < 0x32);
}
#pragma pop

/* 0x0027E5F0, 0x14 bytes, matching. Map object `k`'s running action. */
ObjAct *func_0027E5F0(int k)
{
    return ACT_AT(k);
}

/* 0x0027E610, 0x44 bytes, matching. Stops it. */
void func_0027E610(int k)
{
    ObjAct *a = func_0027E5F0(k);

    if (a != 0) {
        a->kind = 0x1F;
        ACT_SET(k, 0);
    }
}

/* 0x0027E660, 0x38 bytes, matching. Stage unit `u`'s running action. */
ObjAct *func_0027E660(u8 *u)
{
    if (u[0x6A] == 0xFF)
        return 0;
    return &g_007720C0[u[0x6A]];
}

/* 0x0027E6A0, 0x3C bytes, matching. Stops it. */
void func_0027E6A0(u8 *u)
{
    ObjAct *a = func_0027E660(u);

    if (a != 0) {
        u[0x6A] = 0xFF;
        a->kind = 0x1F;
    }
}

/* 0x0027E6E0, 0x4C bytes, matching. */
void func_0027E6E0(u8 *u, int f, int off)
{
    if (off != 0)
        func_0027E800(u, f);
    else if (f != 0)
        func_0027E800(u, 1);
    else
        u[0x69] |= 0x40;
}

/* Whether bit `k` (a byte; 0 = none) of set `s` is on. */
static inline int bit_on(u8 *s, u8 k)
{
    int b = k;
    u32 v;
    u32 m;

    if (b == 0)
        return 0;
    v = s[b / 8];
    m = 1 << (b % 8);
    return (m & v) != 0;
}

/* The same test, with the byte index taken unsigned. */
static inline int bit_on_u(u8 *s, u8 k)
{
    u32 b = k;
    u32 v;
    u32 m;

    if (b == 0)
        return 0;
    v = s[b / 8];
    m = 1 << ((int)b % 8);
    return (m & v) != 0;
}

#pragma push
#pragma opt_propagation off
/* 0x0027E730, 0xD0 bytes, matching. Stage unit `u`'s object flags (by its object's bit). */
void func_0027E730(u8 *u, int off)
{
    u32 k = func_001FF100(*(u16 *)(u + 0x54), 10);

    if (bit_on(g_0045D55C, k))
        func_0027E6E0(u, u[0x69] & 2, off);
    else if (off != 0)
        u[0x69] &= 0xB9;
    else
        u[0x69] |= 0x46;
}

/* 0x0027E800, 0xB8 bytes, matching. */
void func_0027E800(u8 *u, int on)
{
    u32 k = func_001FF100(*(u16 *)(u + 0x54), 10);

    switch (bit_on_u(g_0045D558, k)) {
    case 0:
        on = (on != 0) ^ 1;
        break;
    }
    if (on != 0)
        u[0x69] &= 0xBF;
    else
        u[0x69] |= 0x40;
}
#pragma pop

/* 0x0027E8C0, 0xC8 bytes, matching. Starts map object `k`'s action (argument `arg`). */
ObjAct *func_0027E8C0(int k, u8 arg)
{
    u8 kind = g_0045D540[k * 3];
    u8 j;

    if (func_0027E5F0(k) != 0)
        return 0;
    for (j = 0; j < 0x32; j++) {
        ObjAct *a = &g_007720C0[j];

        if (a->kind == 0x1F) {
            a->owner = 0;
            a->time = 0;
            a->kind = kind;
            a->arg = arg;
            ACT_SET(k, a);
            return a;
        }
    }
    return 0;
}

/* 0x0027E990, 0x80 bytes, matching. Starts action `kind` for stage unit `u`. */
ObjAct *func_0027E990(u8 kind, u8 *u, u8 arg)
{
    u8 j;

    if (u[0x6A] != 0xFF)
        return 0;
    for (j = 0; j < 0x32; j++) {
        ObjAct *a = &g_007720C0[j];

        if (a->kind == 0x1F) {
            SW2E_PSET(a->owner, u);
            a->time = 0;
            a->kind = kind;
            a->arg = arg;
            u[0x6A] = j;
            return a;
        }
    }
    return 0;
}

/* 0x0027EA10, 0x5C bytes, matching. Whether map object `k` may act. */
int func_0027EA10(int k)
{
    ObjKind *t = OBJ_KIND(k);

    if (t->can == 0)
        return 0;
    return OBJ_FN(t, can)(k);
}

/* 0x0027EA70, 0x94 bytes, matching. Whether map object `k`'s kind applies to stage unit `u`. */
int func_0027EA70(u32 k, u8 *u, u32 flags)
{
    u8 *o = g_0045D540 + (int)k * 3;

    if ((flags & 4) != 0 && k != (func_001FF100(*(u16 *)(u + 0x54), 10) & 0xFF))
        return 0;
    if (g_0043FE40[*o].apply == 0)
        return 0;
    return 1;
}

/* 0x0027EB10, 0x12C bytes, matching. Applies map object `arg[0]`'s action (`arg[1]`) to stage unit `n`. */
int func_0027EB10(int n, u32 a)
{
    int *arg = (int *)PS2_PTR(a);
    u8 *u = UNITS + n * 0x70;
    ObjKind *t = OBJ_KIND(arg[0]);
    int on, open;

    if (func_0027EA70(arg[0], u, t->flags) != 0) {
        on = (t->flags & 1) != 0;
        if (OBJ_FN(t, apply)(u, (u8)arg[1]) != 0) {
            if (on) {
            switch ((u8)arg[1]) {
            default:
                open = 0;
                break;
            case 0:
            case 2:
                open = 1;
                break;
            case 1:
            case 3:
                open = 0;
                break;
            }
            if (open)
                u[0x69] |= 8;
            else
                u[0x69] &= 0xF7;
            }
            return 1;
        }
    }
    return 0;
}

/* 0x0027EC40, 0x144 bytes, matching. Applies it again when the unit's open flag and the object's differ. */
int func_0027EC40(int n, u32 a)
{
    int *arg = (int *)PS2_PTR(a);
    u8 *u = UNITS + n * 0x70;
    ObjKind *t = OBJ_KIND(arg[0]);
    u8 c;
    int on, open, cur;

    if (func_0027EA70(arg[0], u, t->flags) != 0) {
        on = (g_0045D54C[n] & 8) != 0;
        cur = u[0x69] & 8;
        c = (u8)arg[1];
        switch (c) {
        default:
            open = 0;
            break;
        case 0:
        case 2:
            open = 1;
            break;
        case 1:
        case 3:
            open = 0;
            break;
        }
        if (open) {
            if (cur == 0) {
                if (on)
                    goto apply;
            }
            return 0;
        } else {
            if (cur != 0) {
                if (!on)
                    goto apply;
            }
            return 0;
        }
apply:
        return OBJ_FN(t, apply)(u, c);
    }
    return 0;
}

/* 0x0027ED90, 0x70 bytes, matching. The three side gates (`how` 0-3, else 4). */
int func_0027ED90(int k, u8 how)
{
    switch (how) {
    default:
        how = 4;
        break;
    case 0:
        how = 0;
        break;
    case 1:
        how = 1;
        break;
    case 2:
        how = 2;
        break;
    case 3:
        how = 3;
        break;
    }
    func_0027DEA0(k, how);
    return 0;
}

/* 0x0027EE00, 0x124 bytes, matching. Map object `k` acts (`how`) on its units. */
int func_0027EE00(int k, int how)
{
    int r, ok;
    u8 *o;
    ObjKind *t;
    int arg[2];

    *(u8 *)&arg[1] = how;
    arg[0] = k;
    o = g_0045D540 + k * 3;
    t = &g_0043FE40[o[0]];
    if (t->before == 0 || OBJ_FN(t, before)(k, o + 2, how) != 0) {
        if (t->each != 0) {
#ifdef SW2E_PC
            r = OBJ_FN(t, each)(o + 2, PS2_CODE(func_0027EB10), PS2_ADDR(arg));
#else
            r = ((int (*)(u8 *, void *, void *))t->each)(o + 2, func_0027EB10, arg);
#endif
            ok = r != 0 && (t->after == 0 || OBJ_FN(t, after)(k, o + 2, how) != 0);
            if (ok)
                return r;
            r = 0;
            return r;
        }
    }
    return 0;
}

/* 0x0027EF30, 0xA4 bytes, matching. Refreshes map object `k` (its two-way kinds, then its reset). */
void func_0027EF30(int k)
{
    u8 *o = g_0045D540 + k * 3;
    ObjKind *t = &g_0043FE40[o[0]];

    if ((t->flags & 1) != 0) {
        func_0027EFE0(k, 2);
        func_0027EFE0(k, 3);
    }
    if (t->reset != 0)
        OBJ_FN(t, reset)(k, o + 2, g_0045D548[k]);
}

/* 0x0027EFE0, 0xD4 bytes, matching. Applies map object `k`'s state again (`how`) where it changed. */
void func_0027EFE0(int k, int how)
{
    u8 *o;
    ObjKind *t;
    int arg[2];

    *(u8 *)&arg[1] = how;
    arg[0] = k;
    o = g_0045D540 + k * 3;
    t = &g_0043FE40[o[0]];
    if (t->before != 0 && OBJ_FN(t, before)(k, o + 2, how) == 0)
        return;
#ifdef SW2E_PC
    if (t->each != 0 && OBJ_FN(t, each)(o + 2, PS2_CODE(func_0027EC40), PS2_ADDR(arg)) != 0 && t->after != 0)
#else
    if (t->each != 0 && ((int (*)(u8 *, void *, void *))t->each)(o + 2, func_0027EC40, arg) != 0 && t->after != 0)
#endif
        OBJ_FN(t, after)(k, o + 2, how);
}

#pragma push
#pragma opt_propagation off
/* 0x0027F0C0, 0x54 bytes, matching. Whether map object `k`'s bit is set. */
int func_0027F0C0(int k)
{
    u8 *s = g_0045D55C;
    u32 v;
    u32 m;

    if (k == 0)
        return 0;
    v = s[k / 8];
    m = 1 << (k % 8);
    return (m & v) != 0;
}
#pragma pop

/* 0x0027F120, 0x18 bytes, matching. Map object `k`'s data. */
u8 *func_0027F120(int k)
{
    return g_0045D540 + k * 3 + 2;
}

/* 0x0027F140, 0x18 bytes, matching. Its kind. */
u32 func_0027F140(int k)
{
    return g_0045D540[k * 3];
}

/* 0x0027F160, 0xE8 bytes. Map object `k` acts (`how`; reversed for objects of the other side). */
void func_0027F160(int k, u8 how)
{
    if (k < 0)
        return;
    if (k < 3) {
        func_0027ED90(k, how);
    } else if ((u32)k < g_0045D564) {
        u32 side = g_0045D540[k * 3 + 1];
        int other = g_00669DB8[0] == 2 ? side != 0 : side == 1;

        u8 h;

        if (other) {
            h = how;
            switch (h) {
            case 0:
                h = 1;
                break;
            case 2:
                h = 3;
                break;
            case 1:
                h = 0;
                break;
            case 3:
                h = 2;
                break;
            }
        } else
            h = how;
        func_0027EE00(k, h);
    }
}

/* 0x0027F250, 0x58 bytes, matching. Map object `k`'s event `v`. */
void func_0027F250(int k, int v)
{
    u8 *o = g_0045D540 + k * 3;
    ObjKind *t = &g_0043FE40[o[0]];

    if (t->event != 0)
        OBJ_FN(t, event)(k, o + 2, v);
}

/* 0x0027F2B0, 0x8 bytes, matching. The current map object's time step (g_0045D550 holds float bits). */
float func_0027F2B0(void)
{
    return *(float *)&g_0045D550;
}

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x0027F2C0, 0x16C bytes, matching. Sets the objects for the battle start (or loads them when resuming). */
void func_0027F2C0(void)
{
    u32 n, k, off;

    if (g_00669F6C[0] == 1) {
        func_0027F6F0();
    } else {
        k = 0;
        n = func_00196A10();
        if (n != 0) {
            off = 0;
            do {
                func_0027E800(UNITS + off, 0);
                k++;
                off += 0x70;
            } while (k < n);
        }
    }
    for (k = 1; k < g_0045D564; k++) {
        u8 *o = g_0045D540 + k * 3;
        u32 b = o[1];
        int other = g_00669DB8[0] == 2 ? b != 0 : b == 1;

        if (other)
            func_0027EE00(k, 2);
        else if ((g_0043FE40[o[0]].flags & 0x20) != 0)
            func_0027EE00(k, 3);
    }
    if (g_00669F6C[0] == 1)
        func_0027F980();
    func_001F5870();
}
#pragma pop

/* 0x0027F430, 0x24 bytes, matching. Frees the objects. */
void func_0027F430(void)
{
    func_002C45C0();
    func_00102EC0((unsigned char *)(g_0045D560));
}

/* 0x0027F460, 0x16C bytes, matching. Resets the objects: the map's gates marked, no actions, every kind's
 * own reset. */
extern u8 g_0073DA20[];
#pragma push
#pragma opt_unroll_loops on
void func_0027F460(void)
{
    u8 *s = g_0045D2F0;
    u32 n = s[0x10A];
    int k;
    u32 j;

    for (k = 0; k < n; k++) {
        if ((PS2_LOADP(u8 *, (s + 0x10C)))[k * 0xC + 0xB] != 0xFF) {
            g_0073DA20[0x278 + (k >> 3)] |= (u8)(1 << (k % 8));
            g_0073DA20[0x508 + (k >> 3)] |= (u8)(1 << (k % 8));
        }
    }
    func_00118850((unsigned char *)(g_0045D560), g_0045D564 << 2);
    func_00118850((unsigned char *)(g_007720C0), 600);
    for (j = 0; j < 0x32; j++)
        g_007720C0[j].kind = 0x1F;
    func_001185E0(g_0045D544, 1, 3);
    func_002BBE70();
    func_002BCA70();
    func_002C17E0();
    func_002C1C80();
    func_002BF990();
    func_002C2A10();
    func_002C3D60();
    func_002C4570();
}
#pragma pop

/* 0x0027F5D0, 0x38 bytes, matching. Sets up the objects. */
void func_0027F5D0(void)
{
    g_0045D54C_SET(0);
    g_0045D548_SET(0);
    g_0045D560_SET((ObjAct **)(func_00102D30(g_0045D564 << 2)));
    func_0027F460();
    func_0027F610();
}

/* 0x0027F6D0, 0x14 bytes, matching. Takes the stage's object table: its count, then 3 bytes per object. */
void func_0027F6D0(u32 *table)
{
    g_0045D564 = table[0];
    g_0045D540_SET((u8 *)(table + 1));
}

/* 0x0027F800, 0x17C bytes, matching. Keeps the map's state for a save point: per stage unit its flag bits
 * 0, 1, 2, 3 and 6 (at 0x0076F8C0, g_0045D54C), per map object its kind's state byte (0 without
 * a getter; at 0x0076F7C0, g_0045D548); then the battle objects are emptied (0x00247AF0). */
void func_0027F800(void)
{
    u32 n = func_00196A10(), k;
#ifndef SW2E_PC
    extern u8 g_0076F8C0[], g_0076F7C0[];
#define SAVE_FLAGS g_0076F8C0
#define SAVE_STATES g_0076F7C0
#else
#define SAVE_FLAGS ((u8 *)PS2_PTR(0x0076F8C0))
#define SAVE_STATES ((u8 *)PS2_PTR(0x0076F7C0))
#endif

    g_0045D54C_SET(SAVE_FLAGS);
    for (k = 0; k < n; k++) {
        u8 f = ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x700001D0)))[k * 0x70 + 0x69], b = 0;

        if ((f & 1) != 0)
            b |= 1;
        if ((f & 2) != 0)
            b |= 2;
        if ((f & 4) != 0)
            b |= 4;
        if ((f & 0x40) != 0)
            b |= 0x40;
        if ((f & 8) != 0)
            b |= 8;
        g_0045D54C[k] = b;
    }
    g_0045D548_SET(SAVE_STATES);
    for (k = 0; k < g_0045D564; k++) {
        u8 *o = g_0045D540 + k * 3;
        ObjKind *t = &g_0043FE40[o[0]];

        if (t->state == 0)
            g_0045D548[k] = 0;
        else
            g_0045D548[k] = (u8)OBJ_FN(t, state)(k, o + 2);
    }
    func_00247AF0();
#undef SAVE_FLAGS
#undef SAVE_STATES
}
