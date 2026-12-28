/*
 * emp_fld_base.c - the Empire mode's battlefield bases and units (probably the original
 * emp_FldBase.c, which is referenced at 0x0034F5A0; its exact start is unknown). Written so far:
 * parts of 0x0034A430-.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Units are the battle officer records (0x88 bytes each at 0x00693970: 0-0xF bodyguards?,
 * 0x10-0x169 by side and slot, 0x170-0x1A1 ..., 0x1A2-0x1AB reserves); +0x08 a pointer into the
 * table at 0x005BA6A0 (0x2C bytes per entry), +0x10 its soldier group (0x47 = none), +0x40 a
 * position code, +0x75 / +0x79 bytes, +0x80 flags (bit 0 = in use).
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003F7780   /* the original callers here see it this way */
int func_003F7780(int s, int k);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00338410   /* the original callers here see it this way */
unsigned short *func_00338410(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00361D40   /* the original callers here see it this way */
unsigned int func_00361D40(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0018F6F0   /* the original callers here see a halfword result */
unsigned short func_0018F6F0(unsigned short *, unsigned short *, unsigned int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003DCE70   /* the original callers here see a word result */
int func_003DCE70(unsigned char **, int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003DCE30   /* the original callers here see a word result */
unsigned int func_003DCE30(unsigned char **, unsigned char **);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00361E20   /* the original callers here pass no argument (it reads none) */
int func_00361E20();
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0035CF70   /* the original callers here see it this way */
void func_0035CF70(int, int);
#endif
#define SW2E_FILE_EMP_FLD_BASE_C
#include "sw2e_mem.h"
#ifndef SW2E_PC       /* the original callers here pass a word, not masked */
#define func_0035CFD0 old_0035CFD0
#define func_0035D020 old_0035D020
#define func_0035D070 old_0035D070
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0035CFD0
#undef func_0035D020
#undef func_0035D070
void func_0035CFD0(int);
void func_0035D020(int);
void func_0035D070(int);
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00693970[];                  /* the game state (unit records first) */
extern u8 g_006A1D58[][0x68];            /* the soldier groups */
#ifdef SW2E_PC
extern int g_005BA6A0;                   /* (pointer) the officer table */
#else
extern int g_005BA6A0[];                 /* (reached with lui) */
#define g_005BA6A0 (g_005BA6A0[0])
#endif

#define UNIT(i) (g_00693970 + (i) * 0x88)
#define UNIT_FLAGS(u) (*(u32 *)((u8 *)(u) + 0x80))
#define GRP(i) (g_00693970 + (i) * 0x68 + 0xE3E8)
#define GROUP_INDEX(g) (((u8 *)(g) - g_006A1D58[0]) / 0x68)

void func_0034ED90(u8 *b, u8 *out);
int func_0034EC80(int k);

/* 0x0034A430, 8 bytes, matching. */
/* 0x0034A430, 0x8 bytes, matching. */
void func_0034A430(u8 *u, u8 v)
{
    u[0x75] = v;
}

/* 0x0034A440, 8 bytes, matching. */
/* 0x0034A440, 0x8 bytes, matching. */
u32 func_0034A440(u8 *u)
{
    return u[0x75];
}

/* 0x0034A450-0x0034A590, 0x20 bytes each. The halfwords of func_00347980's record. */
/* 0x0034A450, 0x20 bytes, matching. */
u16 func_0034A450(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 4);
}
/* 0x0034A470, 0x20 bytes, matching. */
u16 func_0034A470(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0xC);
}
/* 0x0034A490, 0x20 bytes, matching. */
u16 func_0034A490(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0xE);
}
/* 0x0034A4B0, 0x20 bytes, matching. */
u16 func_0034A4B0(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x10);
}
/* 0x0034A4D0, 0x20 bytes, matching. */
u16 func_0034A4D0(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x12);
}
/* 0x0034A4F0, 0x20 bytes, matching. */
u16 func_0034A4F0(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x14);
}
/* 0x0034A510, 0x20 bytes, matching. */
u16 func_0034A510(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x16);
}
/* 0x0034A530, 0x20 bytes, matching. */
u16 func_0034A530(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x18);
}
/* 0x0034A550, 0x20 bytes, matching. */
u16 func_0034A550(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 6);
}
/* 0x0034A570, 0x20 bytes, matching. */
u16 func_0034A570(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x1A);
}
/* 0x0034A590, 0x20 bytes, matching. */
u16 func_0034A590(u8 *u)
{
    return *(u16 *)(func_00347980(u) + 0x1C);
}

/* 0x0034A630, 0x2C bytes, matching. Whether unit `u` has flag 0x400 or 0x10000000. */
int func_0034A630(u8 *u)
{
    u32 f = UNIT_FLAGS(u);

    if ((f & 0x400) != 0)
        return 1;
    return (f & 0x10000000) != 0;
}

/* 0x0034A660, 0x54 bytes, matching. Whether unit `b`'s position code is unit `a`'s. */
int func_0034A660(u8 *a, u8 *b)
{
    u16 s[2];

    if (a == 0 || b == 0)
        return 0;
    func_0034ED90(b, (u8 *)s);
    return s[0] == *(u16 *)(a + 0x40);
}

/* 0x0034A6C0, 0x30 bytes, matching. Whether units `a` and `b` share a position code. */
int func_0034A6C0(u8 *a, u8 *b)
{
    if (a == 0 || b == 0)
        return 0;
    return *(u16 *)(a + 0x40) == *(u16 *)(b + 0x40);
}

/* 0x0034A6F0, 0x20 bytes, matching. func_0035D560 of the two units' +0x79 bytes. */
int func_0034A6F0(u8 *a, u8 *b)
{
    return func_0035D560(a[0x79], b[0x79]);
}

/* 0x0034A710, 0x24 bytes, matching. */
int func_0034A710(u8 *a, u8 *b)
{
    return !func_0034A6F0(a, b);
}

/* 0x0034A740, 0x48 bytes, matching. Unit `u`'s soldier group (0 for none). */
u8 *func_0034A740(u8 *u)
{
    int g = *(int *)(u + 0x10);

    if (g == 0x47)
        return 0;
    return GRP(g);
}

/* 0x0034A790, 0x60 bytes, matching. The officer of unit `u`'s group (0x19F for none). */
u32 func_0034A790(u8 *u)
{
    u8 *g = func_0034A740(u);

    if (g == 0)
        return 0x19F;
    return *func_00338410(GROUP_INDEX(g));
}

/* 0x0034A7F0, 0xA0 bytes, matching. The slot (0-0x13) of unit `u`'s group among both sides' slots;
 * 0x1AD without flag 0x10000000, 0x14 when not found. */
u32 func_0034A7F0(u8 *u)
{
    u8 *g;
    u32 k;
    u32 s;

    if ((UNIT_FLAGS(u) & 0x10000000) == 0)
        return 0x1AD;
    g = func_0034A740(u);
    for (s = 0; s < 2; s++) {
        for (k = 0; k < 0x14; k++) {
            if ((u8 *)func_0033EFD0(s, k) == g)
                return k;
        }
    }
    return 0x14;
}

/* 0x0034A890, 0x3C bytes, matching. */
int func_0034A890(u8 *u)
{
    u32 k = func_0034A7F0(u);

    return k < 0x14 ? func_0034EC80(k) : 0;
}

/* 0x0034A8D0-0x0034A9C0. Unit numbers: the bodyguards `i`, side `s`'s slot `k` (0x10), its five
 * escorts (0x3A), their sub-slots (0x8A), and three more blocks (0x166, 0x170, 0x184), the
 * reserves (0x1A2). */
/* 0x0034A8D0, 0x8 bytes, matching. */
int func_0034A8D0(int i)
{
    return i;
}
#pragma push
#pragma opt_unroll_loops on
/* 0x0034A8E0, 0x18 bytes, matching. */
int func_0034A8E0(int s, int k)
{
    return s * 0x14 + 0x10 + k;
}
#pragma pop
#pragma push
#pragma opt_unroll_loops on
/* 0x0034A900, 0x14 bytes, matching. */
int func_0034A900(int s, int k)
{
    return s * 5 + 0x3A + k;
}
#pragma pop
#pragma push
#pragma opt_unroll_loops on
/* 0x0034A920, 0x24 bytes, matching. */
int func_0034A920(int s, int k, int j)
{
    return (k + s * 0x14) * 5 + 0x8A + j;
}
#pragma pop
/* 0x0034A950, 0x18 bytes, matching. */
int func_0034A950(int s, int k, int j)
{
    return (s * 5 + k * 5) + 0x166 + j;
}
/* 0x0034A970, 0x24 bytes, matching. */
int func_0034A970(int s, int k, int j)
{
    return s * 10 + 0x170 + k * 5 + j;
}
/* 0x0034A9A0, 0x20 bytes, matching. */
int func_0034A9A0(int s, int k, int j)
{
    return s * 0xF + 0x184 + k * 5 + j;
}
/* 0x0034A9C0, 0x8 bytes, matching. */
int func_0034A9C0(int i)
{
    return i + 0x1A2;
}

/* 0x0034A9D0-0x0034AB90, 0x34 bytes each. The same as unit records. */
/* 0x0034A9D0, 0x34 bytes, matching. */
u8 *func_0034A9D0(int i)
{
    return UNIT(func_0034A8D0(i));
}
/* 0x0034AA10, 0x34 bytes, matching. */
u8 *func_0034AA10(int s, int k)
{
    return UNIT(func_0034A8E0(s, k));
}
/* 0x0034AA50, 0x34 bytes, matching. */
u8 *func_0034AA50(int s, int k)
{
    return UNIT(func_0034A900(s, k));
}
/* 0x0034AA90, 0x34 bytes, matching. */
u8 *func_0034AA90(int s, int k, int j)
{
    return UNIT(func_0034A920(s, k, j));
}
/* 0x0034AAD0, 0x34 bytes, matching. */
u8 *func_0034AAD0(int s, int k, int j)
{
    return UNIT(func_0034A950(s, k, j));
}
/* 0x0034AB10, 0x34 bytes, matching. */
u8 *func_0034AB10(int s, int k, int j)
{
    return UNIT(func_0034A970(s, k, j));
}
/* 0x0034AB50, 0x34 bytes, matching. */
u8 *func_0034AB50(int s, int k, int j)
{
    return UNIT(func_0034A9A0(s, k, j));
}
/* 0x0034AB90, 0x34 bytes, matching. */
u8 *func_0034AB90(int i)
{
    return UNIT(func_0034A9C0(i));
}

/* 0x0034ABD0, 0x64 bytes, matching. A free escort unit of side `s` (0 for none). */
u8 *func_0034ABD0(int s)
{
    u32 k;

    for (k = 0; k < 5; k++) {
        u8 *u = func_0034AA50(s, k);

        if ((UNIT_FLAGS(u) & 1) == 0)
            return u;
    }
    return 0;
}

/* 0x0034AC40, 0xC4 bytes, matching. A free sub-slot unit of side `s`'s slot `k` (side 1 may then take any
 * free escort, with func_0036D310). */
u8 *func_0034AC40(int s, int k)
{
    u32 j;

    for (j = 0; j < 5; j++) {
        u8 *u = func_0034AA90(s, k, j);

        if ((UNIT_FLAGS(u) & 1) == 0)
            return u;
    }
    if (func_0036D310() != 0 && s == 1) {
        for (j = 0; j < 0x10; j++) {
            u8 *u = func_0034ABD0(j);

            if (u)
                return u;
        }
    }
    return 0;
}

/* 0x0034AD10, 0x54 bytes, matching. A free reserve unit (0 for none). */
u8 *func_0034AD10(void)
{
    u32 k;

    for (k = 0; k < 10; k++) {
        u8 *u = func_0034AB90(k);

        if ((UNIT_FLAGS(u) & 1) == 0)
            return u;
    }
    return 0;
}

/* 0x0034AD70, 0xB0 bytes, matching. Whether unit `u` is officer `i` (side 0 / 1 by flags 0x10 / 0x20 through
 * the side's table, else by its officer table entry). */
int func_0034AD70(u8 *u, int i)
{
    int side, x;

    if (UNIT_FLAGS(u) & 0x10)
        side = 0;
    else if (UNIT_FLAGS(u) & 0x20)
        side = 1;
    else
        side = 2;
    if (side == 2)
        x = (*(int *)(u + 8) - g_005BA6A0) / 0x2C;
    else {
        u8 o = u[0x79];

        x = func_00362160(o, func_00362320(side));
    }
    return x == i;
}

/* 0x0034AE20, 0x104 bytes, matching. The units `lo`-`hi` in use (and passing `test` with `a`, `b`) into
 * `out`, at most `max`; their count. */
u32 func_0034AE20(u32 *out, u32 max, int (*test)(u8 *, int, int), u32 lo, u32 hi, int a, int b)
{
    u32 k;
    u32 n;
    u8 *u;

    n = 0;
    for (k = lo; k < hi; k++) {
        u = UNIT(k);
        if (n >= max)
            break;
        if (u != 0 && (UNIT_FLAGS(u) & 1) != 0 && (test == 0 || test(u, a, b) != 0)) {
            out[n++] = k;
        }
    }
    return n;
}

/* 0x0034AFA0, 0x30 bytes, matching. The same for units 0x170-0x183 with func_0034AF30. */
u32 func_0034AFA0(u32 *out, u32 max, int a)
{
    return func_0034AE20(out, max, func_0034AF30, 0x170, 0x184, a, 0);
}

/* 0x0034AFD0, 0xD0 bytes, matching. The first unit `lo`-`hi` in use passing `test` (0 for none). */
u8 *func_0034AFD0(int (*test)(u8 *, int, int), u32 lo, u32 hi, int a, int b)
{
    u32 k;

    for (k = lo; k < hi; k++) {
        u8 *u = UNIT(k);

        if (u != 0 && (UNIT_FLAGS(u) & 1) != 0 && (test == 0 || test(u, a, b) != 0))
            return u;
    }
    return 0;
}

/* 0x0034B0A0, 0x28 bytes, matching. The same over all units. */
u8 *func_0034B0A0(int (*test)(u8 *, int, int), int a, int b)
{
    return func_0034AFD0(test, 0, 0x1AD, a, b);
}

/* 0x0034B0D0, 0x28 bytes, matching. Officer `i`'s unit. */
u8 *func_0034B0D0(int i)
{
    return func_0034B0A0((int (*)(u8 *, int, int))func_0034AD70, i, 0);
}

/* 0x0034B100, 0x28 bytes, matching. The same over the bodyguards. */
u8 *func_0034B100(int (*test)(u8 *, int, int), int a, int b)
{
    return func_0034AFD0(test, 0, 0x10, a, b);
}

/* 0x0034B130, 0x28 bytes, matching. Officer `i`'s bodyguard unit. */
u8 *func_0034B130(int i)
{
    return func_0034B100((int (*)(u8 *, int, int))func_0034AD70, i, 0);
}

/* 0x0034B160, 0x24 bytes, matching. The index of entry `p` of the 16-byte table at 0x006AA5F4. */
extern u8 g_006AA5F4[];

int func_0034B160(int p)
{
    return (p - (int)PS2_ADDR(g_006AA5F4)) / 0x10;
}

/* The two sides' 16-byte war states (0x006AA5F4 = game state +0x16C84). */
#define SIDE_STATE(s) (g_00693970 + (s) * 0x10 + 0x16C84)

extern void (*g_004154E0[4])(u8 *g);     /* by side state: what its groups do */
extern int g_00669F60[];                  /* settings flags */
extern int g_00669FA0[];
extern int g_00669F9C[];
extern int g_006AA624[];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

int func_0034ED40(u8 *u);

/* Whether a group's unit is active (in use, none of flags 0x8C40002 and 4). */
#define UNIT_ACTIVE(f) (((f) & 1) != 0 && ((f) & 0x8C40002) == 0 && ((f) & 4) == 0)
/* A group's unit record and info record. */
#define GROUP_UNIT(g) PS2_LOADP(u8 *, (g))
#define GROUP_UNIT_SET(g, v) PS2_STOREP(u8 *, (g), v)
#define GROUP_INFO(g) ((u8 *)func_00338410(GROUP_INDEX(g)))

/* UNIT_ACTIVE with its two steps kept as values (inlined). */
static inline int unit_active2(u32 f)
{
    int ok = 0;
    int a = 0;

    if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
        a = 1;
    if (a != 0 && (!((f & 4) ? 1 : 0)) != 0)
        ok = 1;
    return ok;
}

/* 0x0034B190, 0x154 bytes, matching. Side 0's soldier group `g` picks its order (by its kind: 1 and 2 fixed,
 * else toward a unit found by func_00347880, a group from func_003478A0, or none). */
void func_0034B190(u8 *g)
{
    u32 st = GROUP_INFO(g)[8], kind;
    u8 *info, *u;
    u32 k3;

    GROUP_INFO(g);
    kind = GROUP_INFO(g)[2];
    info = GROUP_INFO(g);
    k3 = info[3];
    if (st <= 1)
        return;
    if (kind == 1) {
        func_003385E0((unsigned char **)(g), 0, k3);
    } else if (kind == 2) {
        func_003385E0((unsigned char **)(g), 1, k3);
    } else {
        u = (u8 *)PS2_PTR(func_00347880((unsigned char **)(g), 1, k3));
        if (u != 0) {
            func_003385E0((unsigned char **)(g), 0, func_0034ED40(u));
        } else {
            u = (u8 *)PS2_PTR(func_003478A0((unsigned char **)(g)));
            if (u != 0)
                func_003385E0((unsigned char **)(g), 1, GROUP_INDEX(u));
            else
                func_003385E0((unsigned char **)(g), 4, 0xFF);
        }
    }
}

/* 0x0034B2F0, 0x134 bytes, matching. The same for side 1's groups (kind 3 fixed). */
void func_0034B2F0(u8 *g)
{
    u32 st = GROUP_INFO(g)[8], kind;
    u8 *info, *u;
    u32 k3;

    GROUP_INFO(g);
    kind = GROUP_INFO(g)[2];
    info = GROUP_INFO(g);
    k3 = info[3];
    if (st == 2)
        return;
    if (kind == 3) {
        func_003385E0((unsigned char **)(g), 2, k3);
    } else {
        u = (u8 *)PS2_PTR(func_003478C0((unsigned char **)(g), 2, k3));
        if (u != 0) {
            func_003385E0((unsigned char **)(g), 2, func_0034ED40(u));
        } else {
            u = (u8 *)PS2_PTR(func_003478E0((unsigned char **)(g)));
            if (u != 0)
                func_003385E0((unsigned char **)(g), 3, GROUP_INDEX(u));
            else
                func_003385E0((unsigned char **)(g), 4, 0xFF);
        }
    }
}

/* 0x0034B430, 0x40 bytes, matching. Group `g` follows its side's target (order 3). */
void func_0034B430(u8 *g)
{
    u8 *p = g_00693970 + GROUP_UNIT(g)[0x79] * 0x10;

    func_003385E0((unsigned char **)(g), 3, p[0x16C85]);
}

/* 0x0034B470, 0x20 bytes, matching. Group `g` has no order. */
void func_0034B470(u8 *g)
{
    func_003385E0((unsigned char **)(g), 4, 0xFF);
}

#ifndef SW2E_PC
typedef struct { void (*f[4])(u8 *); } Fn4;
#endif

/* 0x0034B490, 0x140 bytes, matching. Side state `st`'s active groups (not flagged 0x30) take its order. */
void func_0034B490(u8 *st)
{
#ifdef SW2E_PC
    void (*tbl[4])(u8 *);
    u32 mode = st[0];
    int side;
    u32 k;

    tbl[0] = g_004154E0[0];
    tbl[1] = g_004154E0[1];
    tbl[2] = g_004154E0[2];
    tbl[3] = g_004154E0[3];
#else
    Fn4 tbl = *(Fn4 *)g_004154E0;
    u32 mode = st[0];
    int side;
    u32 k;

#define tbl tbl.f
#endif
    side = func_0034B160((int)PS2_ADDR(st));
    for (k = 0; k < 0x10; k++) {
        u8 *g = (u8 *)(func_0033EF80(k));

        if (g != 0 && (*(int *)(g + 0x64) & 1) != 0) {
            u8 *u = GROUP_UNIT(g);
            u32 f = UNIT_FLAGS(u);

            if (unit_active2(f) && side == u[0x79] && (f & 0x30) == 0 && tbl[mode] != 0)
                tbl[mode](g);
        }
    }
#undef tbl
}

/* 0x0034B5D0, 0x90 bytes, matching. Sets side state `st`'s order `a` / `b` (its groups follow; a changed
 * order counts once more, up to 0xFE). */
int func_0034B5D0(u8 *st, int a, int b)
{
    u32 oa = st[0], ob = st[1];

    st[0] = a;
    st[1] = b;
    func_0034B490(st);
    if (a != oa || b != ob) {
        if ((u32)st[a + 2] < 0xFF)
            st[a + 2]++;
    }
    return 1;
}

/* 0x0034B660, 0x20 bytes, matching. */
int func_0034B660(int k)
{
    switch (k) {
    case 2:
        return 1;
    }
    return 0;
}

/* 0x0034B680, 0x74 bytes, matching. The group side state `st` aims at (order 2), else 0. */
u8 *func_0034B680(u8 *st)
{
    if (st == 0)
        return 0;
    if (func_0034B660(st[0]) != 0)
        return GRP(st[1]);
    return 0;
}

/* 0x0034B700, 0x10 bytes, matching. */
int func_0034B700(u8 *p)
{
    return (p[6] & 3) + 1;
}

/* 0x0034B710, 0x10 bytes, matching. */
int func_0034B710(u8 *p)
{
    return (p[6] & 3) + 5;
}

/* 0x0034B720, 0x34 bytes, matching. Bit 6 of `p[6]` when settings flag 2 is on. */
u32 func_0034B720(u8 *p)
{
    if ((g_00669F60[0] & 2) != 0)
        return (u32)(p[6] & 0xC0) >> 6 & 1;
    return 0;
}

/* 0x0034B760, 0x64 bytes. A random delay (60-239, scaled by setting +0x240 / 90000). */
int func_0034B760(void)
{
    return (int)((RANDOM() % 0xB4 + 0x3C) * g_00669FA0[0]) / 90000;
}

/* 0x0034B7D0, 0x6C bytes, matching. Saves both side states to `p`; returns past them. */
u8 *func_0034B7D0(u8 *p)
{
    u32 k;

    for (k = 0; k < 2; k++) {
        func_00118AC0((unsigned int *)(p), SIDE_STATE(k), 0x10);
        p += 0x10;
    }
    return p;
}

/* 0x0034B840, 0x6C bytes, matching. Loads them back. */
u8 *func_0034B840(u8 *p)
{
    u32 k;

    for (k = 0; k < 2; k++) {
        func_00118AC0((void *)SIDE_STATE(k), p, 0x10);
        p += 0x10;
    }
    return p;
}

/* 0x0034B8B0, 0xCC bytes, matching. Resets both side states (order 3 to none, a random byte, a delay). */
void func_0034B8B0(void)
{
    u32 k;

    for (k = 0; k < 2; k++) {
        u8 *e = SIDE_STATE(k);

        func_00118850(e, 0x10);
        e[0] = 3;
        e[1] = 0xFF;
        e[2] = 0;
        e[3] = 0;
        e[4] = 0;
        e[5] = 0;
        e[6] = RANDOM() % 0xFF;
        e[7] = 0;
        e[8] = 0;
        e[9] = func_0034B760();
        e[10] = 0;
    }
    g_006AA624[0] = 0;
}

/* 0x0034B980, 8 bytes, matching. */
/* 0x0034B980, 0x8 bytes, matching. */
void func_0034B980(void)
{
}

/* 0x0034B990, 8 bytes, matching. */
/* 0x0034B990, 0x8 bytes, matching. */
void func_0034B990(u8 *s)
{
}

/* 0x0034B9A0, 0x60 bytes, matching. Every 50 frames, for sides 0-1 (func_0034B990, empty). */
void func_0034B9A0(void)
{
    int k = *g_00669F9C % 0x32;

    if ((u32)k < 2) {
        u8 *s = SIDE_STATE(k);

        if (s != 0)
            func_0034B990(s);
    }
}

/* 0x0034BA00, 0xA8 bytes, matching. Marks group `g`'s side state (kind 1 groups, or when `force`). */
void func_0034BA00(u8 *g, int force)
{
    if (GROUP_INFO(g)[2] == 1 || force == 1) {
        u8 *p = g_00693970 + func_0035D5A0(GROUP_UNIT(g)[0x79]) * 0x10;

        p[0x16C8C] |= 1;
    }
}

/* 0x0034BAB0, 0x2C bytes, matching. Marks both side states. */
void func_0034BAB0(u8 *b)
{
    SIDE_STATE(0)[8] |= 1;
    SIDE_STATE(1)[8] |= 1;
}

/* 0x0034BAE0, 0x38 bytes, matching. Marks group `g`'s own side state. */
void func_0034BAE0(u8 *g)
{
    u8 *p = g_00693970 + GROUP_UNIT(g)[0x79] * 0x10;

    p[0x16C8C] |= 1;
}

/* 0x0034BB20, 0x2C bytes, matching. The same as func_0034BAB0. */
void func_0034BB20(u8 **g)
{
    SIDE_STATE(0)[8] |= 1;
    SIDE_STATE(1)[8] |= 1;
}

/* 0x0034BB50, 0xE4 bytes, matching. Lists the groups in use passing `test` (with `x`, `y`) into list `a`. */
int func_0034BB50(void *a, int (*test)(u8 *, int, int), int x, int y)
{
    u32 k;

    for (k = 0; k < 0x10; k++) {
        u8 *g = (u8 *)(func_0033EF80(k));

        if (g != 0 && (*(u32 *)(g + 100) & 1) != 0 && (test == 0 || test(g, x, y) != 0))
            func_00364E40(a, GROUP_INDEX(g));
    }
    return func_00365050(a);
}

/* 0x0034BC40, 0xD8 bytes, matching. Whether group `g` is an active, free group of side `side`. */
int func_0034BC40(u8 *g, u32 side)
{
    u32 f = UNIT_FLAGS(GROUP_UNIT(g));

    if (!unit_active2(f))
        return 0;
    if ((f & 0x30) != 0)
        return 0;
    if (side != GROUP_UNIT(g)[0x79])
        return 0;
    if (func_0033B150((unsigned char **)(g)) != 0)
        return 0;
    return (func_0033B580((unsigned char **)(g)) != 0) ^ 1;
}

/* 0x0034BD20, 0x28 bytes, matching. Side `side`'s free groups into list `a`. */
int func_0034BD20(void *a, int side)
{
    return func_0034BB50(a, (int (*)(u8 *, int, int))func_0034BC40, side, 0);
}

/* 0x0034BD50, 0x128 bytes, matching. Whether group `g` is active, of side `side`, with info bytes +5 / +6
 * matching `key` (high / low halves; low 0xFF = any). */
int func_0034BD50(u8 *g, u32 side, u32 key)
{
    u32 hi = (key & 0xFFFF0000) >> 16, lo = key & 0xFFFF;
    u32 f = UNIT_FLAGS(GROUP_UNIT(g));

    if (!unit_active2(f))
        return 0;
    if (side != GROUP_UNIT(g)[0x79])
        return 0;
    if (hi != GROUP_INFO(g)[5])
        return 0;
    if (lo != 0xFF && lo != GROUP_INFO(g)[6])
        return 0;
    return 1;
}

/* 0x0034BE80, 0x30 bytes, matching. Such groups into list `a`. */
int func_0034BE80(void *a, int side, int k, u32 j)
{
    return func_0034BB50(a, (int (*)(u8 *, int, int))func_0034BD50, side, k << 0x10 | j);
}

/* 0x0034BEB0, 0x128 bytes, matching. The same with info bytes +8 / +9. */
int func_0034BEB0(u8 *g, u32 side, u32 key)
{
    u32 hi = (key & 0xFFFF0000) >> 16, lo = key & 0xFFFF;
    u32 f = UNIT_FLAGS(GROUP_UNIT(g));

    if (!unit_active2(f))
        return 0;
    if (side != GROUP_UNIT(g)[0x79])
        return 0;
    if (hi != GROUP_INFO(g)[8])
        return 0;
    if (lo != 0xFF && lo != GROUP_INFO(g)[9])
        return 0;
    return 1;
}

/* 0x0034BFE0, 0x30 bytes, matching. Such groups into list `a`. */
int func_0034BFE0(void *a, int side, int k, u32 j)
{
    return func_0034BB50(a, (int (*)(u8 *, int, int))func_0034BEB0, side, k << 0x10 | j);
}

int func_00365350(void *list, int (*score)(int, int), int a, int b);
u32 func_0034EEF0(u8 *b);
u8 *func_0034EF60(u8 *b, u32 k);
int func_0034EDB0(u8 *b);
int func_0034EE50(u8 *b);
int func_0034EE80(u8 *b);
int func_003521B0(u8 *b, int side);
int func_003522F0(u8 *b, int side);
u32 func_00352B00(u8 *b, int c);

#define BASE(k) ((u8 *)PS2_PTR(func_0034EC80(k)))

/* 0x0034C010, 0xB4 bytes, matching. The bases linked to base `b` not owned by `skip`, into list `l`. */
int func_0034C010(void *l, u8 *b, int skip)
{
    u32 n, k;

    func_00365230(l);
    n = func_0034EEF0(b);
    for (k = 0; k < n; k++) {
        u8 *x = func_0034EF60(b, k);

        if (skip != func_0034EDB0(x))
            func_00364E40(l, func_0034ED40(x));
    }
    return func_00365050(l);
}

/* 0x0034C0D0, 0x19C bytes, matching. Side `side`'s bases where one of its groups is (a kind 1 group's own
 * base, or a flagged unit's func_0033CB60), into list `l`. */
#define GIX(g) ((g - base) / 0x68)
int func_0034C0D0(void *l, int side)
{
    int s;
    u32 b;
    u32 k;
    u8 *B;
    u8 *g;
    u8 *u;
    u8 *base = g_006A1D58[0];

    func_00365230(l);
    s = func_0035D5A0(side);
    for (b = 0; b < 0x14; b++) {
        B = BASE(b);
        if (B == 0 || func_0034EE50(B) == 0 || side != func_0034EDB0(B))
            continue;
        base = g_006A1D58[0];
        for (k = 0; k < 0x10; k++) {
            g = (u8 *)(func_0033EF80(k));
            if (g == 0 || (*(int *)(g + 0x64) & 1) == 0)
                continue;
            u = GROUP_UNIT(g);
            if (s != u[0x79])
                continue;
            if ((UNIT_FLAGS(u) & 0x30) != 0) {
                if (func_0033CB60((unsigned char **)(g), PS2_ADDR(B)) == 0)
                    continue;
            } else {
                if (((u8 *)func_00338410(GIX(g)))[2] != 1 || (u8 *)PS2_PTR(func_0033C320((unsigned char **)(g))) != B)
                    continue;
            }
            func_00364E40(l, b);
            break;
        }
    }
    return func_00365050(l);
}

/* 0x0034C270, 0xF0 bytes, matching. The bases side `side` does not own and may take (func_003521B0; only
 * unowned ones with `free`), into list `l`. */
int func_0034C270(void *l, int side, int free)
{
    u32 b;

    func_00365230(l);
    for (b = 0; b < 0x14; b++) {
        u8 *B = BASE(b);

        if (B == 0 || func_0034EE50(B) == 0 || func_0034EDB0(B) == side)
            continue;
        if (free != 0) {
            func_0034EDB0(B);
            if ((u32)func_0034EDB0(B) < 2)
                continue;
        }
        if (func_0034EE80(B) != side && func_003521B0(B, side) != 0)
            func_00364E40(l, b);
    }
    return func_00365050(l);
}

/* 0x0034C360, 0x104 bytes, matching. How much group `g` wants base `B` (0 when it cannot go; kind 1's own
 * base 10001, plus nearness). */
int func_0034C360(u8 *g, u8 *B)
{
    int v, d;

    if (func_00347800((unsigned char **)(g), func_0034ED40(B)) == 0)
        return 0;
    v = 1;
    if (GROUP_INFO(g)[2] == 1 && (u8 *)PS2_PTR(func_0033C320((unsigned char **)(g))) == B)
        v += 0x2710;
    d = func_003DCE70((unsigned char **)(g), PS2_ADDR(B));
    if (d < 0x14)
        v += (0x14 - d) * 1000 / 0x14;
    return v;
}

/* 0x0034C470, 0x118 bytes, matching. How much group `g` wants to go to group `h` (kind 2's own target
 * 10001, plus nearness). */
int func_0034C470(u8 *g, u8 *h)
{
    int v;
    u32 d;

    if (func_00347820((unsigned char **)(g), GROUP_INDEX(h)) == 0)
        return 0;
    if (func_0033B150((unsigned char **)(g)) != 0)
        return 0;
    v = 1;
    if (GROUP_INFO(g)[2] == 2 && (u8 *)func_0033C3A0((unsigned char **)(g)) == h)
        v += 0x2710;
    d = func_003DCE30((unsigned char **)(g), (unsigned char **)(h));
    if (d < 0x14)
        v += (20000 - d) / 0x14;
    return v;
}

/* 0x0034C590, 0xFC bytes, matching. The same as func_0034C360 for func_00347840 and kind 3. */
int func_0034C590(u8 *g, u8 *B)
{
    int v;
    u32 d;

    if (func_00347840((unsigned char **)(g), func_0034ED40(B)) == 0)
        return 0;
    v = 1;
    if (GROUP_INFO(g)[2] == 3 && (u8 *)PS2_PTR(func_0033C320((unsigned char **)(g))) == B)
        v += 0x2710;
    d = func_003DCE70((unsigned char **)(g), PS2_ADDR(B));
    if (d < 0x14)
        v += (u32)((0x14 - d) * 1000) / 0x14;
    return v;
}

/* 0x0034C690, 0x58 bytes, matching. func_0034C360 by numbers. */
int func_0034C690(int gi, int b)
{
    return func_0034C360(GRP(gi), BASE(b));
}

/* 0x0034C6F0, 0x68 bytes, matching. The group of list `l` that most wants base `B`. */
u8 *func_0034C6F0(void *l, u8 *B)
{
    return GRP(func_00365350(l, func_0034C690, func_0034ED40(B), 0));
}

/* 0x0034C760, 0x60 bytes, matching. func_0034C470 by numbers. */
int func_0034C760(int gi, int hi)
{
    return func_0034C470(GRP(gi), GRP(hi));
}

/* 0x0034C7C0, 0x74 bytes, matching. The group of list `l` that most wants to go to group `h`. */
u8 *func_0034C7C0(void *l, u8 *h)
{
    return GRP(func_00365350(l, func_0034C760, GROUP_INDEX(h), 0));
}

/* 0x0034C840, 0x58 bytes, matching. func_0034C590 by numbers. */
int func_0034C840(int gi, int b)
{
    return func_0034C590(GRP(gi), BASE(b));
}

/* 0x0034C8A0, 0x68 bytes, matching. The group of list `l` that most wants base `B` (func_0034C590). */
u8 *func_0034C8A0(void *l, u8 *B)
{
    return GRP(func_00365350(l, func_0034C840, func_0034ED40(B), 0));
}

/* 0x0034C910, 0xCC bytes, matching. How much side `side` wants enemy base `B` (1000 when it can take it,
 * plus 0-100 for its nearness to the side's main base). */
int func_0034C910(u8 *B, int side)
{
    int v = 0;
    u32 n;

    if (side == func_0034EDB0(B))
        return 0;
    if (func_003521B0(B, side) != 0)
        v += 1000;
    n = func_00352B00(B, func_0034EC80(func_0035F200(func_0035D5A0(side))));
    if (n < 3)
        v += (u32)((3 - n) * 100) / 3;
    return v;
}

/* 0x0034C9E0, 0xCC bytes, matching. How much side `side` wants to hold its base `B` (1000 when func_003522F0,
 * plus 0-100 for its nearness to the side's main base). */
int func_0034C9E0(u8 *B, int side)
{
    int v = 0;
    u32 n;

    if (side != func_0034EDB0(B))
        return 0;
    if (func_003522F0(B, side) != 0)
        v += 1000;
    n = func_00352B00(B, func_0034EC80(func_0035F200(func_0035D5A0(side))));
    if (n < 3)
        v += (u32)((3 - n) * 100) / 3;
    return v;
}

int func_00352240(u8 *b, int s);
int func_003531F0(int k);
u32 func_003519E0(void);

/* 0x0034CAB0, 0x30 bytes, matching. func_0034C910 by number. */
int func_0034CAB0(int b, int side)
{
    return func_0034C910(BASE(b), side);
}

/* 0x0034CAE0, 0x30 bytes, matching. The base of list `l` side `side` most wants to take. */
u8 *func_0034CAE0(void *l, int side)
{
    return BASE(func_00365350(l, func_0034CAB0, side, 0));
}

/* 0x0034CB10, 0x30 bytes, matching. func_0034C9E0 by number. */
int func_0034CB10(int b, int side)
{
    return func_0034C9E0(BASE(b), side);
}

/* 0x0034CB40, 0x30 bytes, matching. The base of list `l` side `side` most wants to hold. */
u8 *func_0034CB40(void *l, int side)
{
    return BASE(func_00365350(l, func_0034CB10, side, 0));
}

/* 0x0034CB70, 0xCC bytes, matching. Sends up to `n` groups of list `l` (those wanting it most) to take
 * base `B`; how many. */
u32 func_0034CB70(void *l, u8 *B, u32 n)
{
    u8 *g;
    u32 k;

    for (k = 0; k < n; k++) {
        if (func_003653D0(l) == 0)
            break;
        g = func_0034C6F0(l, B);
        func_003651F0(l, GROUP_INDEX(g));
        func_003385E0((unsigned char **)(g), 0, func_0034ED40(B));
    }
    return k;
}

/* 0x0034CC40, 0xCC bytes, matching. The same to hold base `B` (order 2). */
u32 func_0034CC40(void *l, u8 *B, u32 n)
{
    u8 *g;
    u32 k;

    for (k = 0; k < n; k++) {
        if (func_003653D0(l) == 0)
            break;
        g = func_0034C8A0(l, B);
        func_003651F0(l, GROUP_INDEX(g));
        func_003385E0((unsigned char **)(g), 2, func_0034ED40(B));
    }
    return k;
}

/* 0x0034CD10, 0x130 bytes, matching. Sends up to `n` groups of list `l` to group func_0035DD10(`which`)
 * (order 1), unless func_0036D300 or func_0033CEA0. */
u32 func_0034CD10(void *l, int which, u32 n)
{
    u8 *g;
    u8 *h;
    u32 k;

    h = (u8 *)(func_0035DD10(which));
    if (func_0036D300() != 0)
        return 0;
    if (func_0033CEA0((unsigned char **)(h), GROUP_UNIT(h)[0x79]) != 0)
        return 0;
    for (k = 0; k < n; k++) {
        if (func_003653D0(l) == 0)
            break;
        g = func_0034C7C0(l, h);
        func_003651F0(l, GROUP_INDEX(g));
        func_003385E0((unsigned char **)(g), 1, GROUP_INDEX(h));
    }
    return k;
}

/* 0x0034CE40, 0xE0 bytes, matching. Gives up to `n` groups of list `l` no order. */
u32 func_0034CE40(void *l, u32 n)
{
    u32 k;

    for (k = 0; k < n; k++) {
        u8 *g;

        if (func_003653D0(l) == 0)
            break;
        g = GRP(func_00365030(l, 0));
        func_003651F0(l, GROUP_INDEX(g));
        func_003385E0((unsigned char **)(g), 4, 0xFF);
    }
    return k;
}

/* 0x0034CF20, 0x120 bytes, matching. Sends up to `n` groups of list `l`, at most `per` per base, to
 * take the bases of list `bl` side `side` wants most; how many. */
u32 func_0034CF20(void *l, u32 n, void *bl, u32 per, int side)
{
    u32 c;
    u8 *B;
    u32 k;
    u32 m;

    for (k = 0; !((func_003653D0(l) != 0) ^ 1) && func_003653D0(bl) != 0 && k < n; k += c) {
        B = func_0034CAE0(bl, side);
        m = func_00365050(l);

        m = per < m ? per : m;
        c = n - k;
        c = c < m ? c : m;
        func_0034CB70(l, B, c);
        func_003651F0(bl, func_0034ED40(B));
    }
    return k;
}

/* 0x0034D040, 0x120 bytes, matching. The same to hold the bases of list `bl`. */
u32 func_0034D040(void *l, u32 n, void *bl, u32 per, int side)
{
    u32 c;
    u8 *B;
    u32 k;
    u32 m;

    for (k = 0; !((func_003653D0(l) != 0) ^ 1) && func_003653D0(bl) != 0 && k < n; k += c) {
        B = func_0034CB40(bl, side);
        m = func_00365050(l);

        m = per < m ? per : m;
        c = n - k;
        c = c < m ? c : m;
        func_0034CC40(l, B, c);
        func_003651F0(bl, func_0034ED40(B));
    }
    return k;
}

/* 0x0034D160, 8 bytes, matching. */
/* 0x0034D160, 0x8 bytes, matching. */
static u32 func_0034D160(void)
{
    return 1;
}

/* 0x0034D170, 8 bytes, matching. */
/* 0x0034D170, 0x8 bytes, matching. */
static void func_0034D170(void)
{
}

/* 0x0034D180, 0xFC bytes, matching. Side state `st`'s plan (+7): 9 when its main base is threatened,
 * 10 when it holds 31% of the bases or more, else by its kind; a change marks it. */
void func_0034D180(u8 *st)
{
    int side = func_0034B160((int)PS2_ADDR(st)), s, m;
    u8 *main = BASE(func_0035F200(side));
    u32 cur = st[7];

    s = func_0035D5A0(side);
    if (func_00352240(main, s) != 0) {
        m = 9;
    } else if ((u32)(func_003531F0(3) * 100 / func_003519E0()) > 0x1E) {
        m = 10;
    } else {
        m = side == func_0035F0C0() ? func_0034B700(st) : func_0034B710(st);
    }
    if (m != cur) {
        st[7] = m;
        st[8] |= 1;
    }
}

/* 0x0034D280, 0x58 bytes, matching. Plan: all of the side's free groups wait. */
void func_0034D280(u8 *st)
{
#ifdef SW2E_PC
    u8 buf[64], list[16];

    func_003653F0(list, (int *)(buf), 0x10);
    func_0034BD20(list, func_0034B160((int)PS2_ADDR(st)));
    func_0034CE40(list, func_00365050(list));
#else
    u8 list[16], buf[64];
    int s;

    func_003653F0(list, (int *)buf, 0x10);
    func_0034BD20(list, func_0034B160((int)st));
    s = func_00365050(list);
    func_0034CE40(list, s);
#endif
}

/* The attack plans: free groups go to the side's target group, hold the bases where they are,
 * take enemy bases (`per` groups each), the rest wait. */
static inline void attack_plan(u8 *st, u32 per)
{
    u8 l1[16], l2[16], b1[64], b2[80];
    u32 lim = func_0034D160(), c;
    int side = func_0034B160((int)PS2_ADDR(st)), w;

    func_003653F0(l1, (int *)(b1), 0x10);
    func_003653F0(l2, (int *)(b2), 0x14);
    func_0034BD20(l1, side);
    if (func_003653D0(l1) == 0)
        return;
    w = func_0034B720(st);
    if (w >= 0 && w < 2) {
        c = func_00365050(l1);
        lim = lim < c ? lim : c;
        func_0034CD10(l1, w, lim);
    }
    if (func_0034C0D0(l2, side) != 0) {
        c = func_00365050(l2);
        func_0034D040(l1, func_00365050(l1) < c ? func_00365050(l1) : c,
                      l2, 1, side);
    }
    if (func_0034C270(l2, side, 0) != 0)
        func_0034CF20(l1, func_00365050(l1), l2, per, side);
    if (func_003653D0(l1) != 0)
        func_0034CE40(l1, func_00365050(l1));
}

/* 0x0034D2E0, 0x188 bytes, matching. Attack plan, three groups per base. */
void func_0034D2E0(u8 *st)
{
    attack_plan(st, 3);
}

/* 0x0034D470, 0x0034D490, 0x1C bytes each. */
/* 0x0034D470, 0x1C bytes, matching. */
void func_0034D470(u8 *st)
{
    func_0034D2E0(st);
}

/* 0x0034D490, 0x1C bytes, matching. */
void func_0034D490(u8 *st)
{
    func_0034D2E0(st);
}

/* 0x0034D4B0, 0x1C bytes, matching. */
void func_0034D4B0(u8 *st)
{
    func_0034D280(st);
}

/* 0x0034D4D0, 0x188 bytes, matching. Attack plan, two groups per base. */
void func_0034D4D0(u8 *st)
{
    attack_plan(st, 2);
}

/* 0x0034D660, 0x0034D680, 0x1C bytes each. */
/* 0x0034D660, 0x1C bytes, matching. */
void func_0034D660(u8 *st)
{
    func_0034D4D0(st);
}

/* 0x0034D680, 0x1C bytes, matching. */
void func_0034D680(u8 *st)
{
    func_0034D4D0(st);
}

/* 0x0034D6A0, 0x1C bytes, matching. */
void func_0034D6A0(u8 *st)
{
    func_0034D280(st);
}

/* 0x0034D6C0, 0x198 bytes, matching. Defence plan: a third of the free groups hold the main base, some go
 * to the target group, the rest take the bases linked to the main base. */
void func_0034D6C0(u8 *st)
{
    u8 l1[16], l2[16], b1[64], b2[80];
    u32 lim;
    u32 c;
    int side;
    u8 *main;
    int w;

    lim = func_0034D160();
    side = func_0034B160((int)PS2_ADDR(st));
    func_003653F0(l1, (int *)(b1), 0x10);
    func_003653F0(l2, (int *)(b2), 0x14);
    func_0034BD20(l1, side);
    if (func_003653D0(l1) == 0)
        return;
    main = BASE(func_0035F200(side));
    c = (u32)(func_00365050(l1) * 0x22) / 100;
    c = c > 1 ? c : 1;
    func_0034CC40(l1, main, c);
    w = func_0034B720(st);
    if (w >= 0 && w < 2) {
        c = func_00365050(l1);
        lim = lim < c ? lim : c;
        func_0034CD10(l1, w, lim);
    }
    func_0034C010(l2, main, side);
    if (func_003653D0(l2) != 0)
        func_0034CF20(l1, func_00365050(l1), l2, 3, side);
    if (func_003653D0(l1) != 0)
        func_0034CE40(l1, func_00365050(l1));
}

extern void (*g_004154F0[11])(u8 *st);   /* by side plan */
extern void (*g_0045D060[2])(u8 *st);    /* (small data) more side steps */
extern u8 g_00669D60[];                  /* the settings */
extern u8 g_006A3A30[];                  /* the officers (0xC0 each) */

/* 0x0034D860, 0xC4 bytes, matching. Plan: the free groups take the unowned bases (one each), the rest
 * wait. */
void func_0034D860(u8 *st)
{
    u8 l1[16], l2[16], b1[64], b2[80];
    int side = func_0034B160((int)PS2_ADDR(st));

    func_003653F0(l1, (int *)(b1), 0x10);
    func_003653F0(l2, (int *)(b2), 0x14);
    func_0034BD20(l1, side);
    if (func_003653D0(l1) == 0)
        return;
    func_0034C270(l2, side, 1);
    if (func_003653D0(l2) != 0)
        func_0034CF20(l1, func_00365050(l1), l2, 1, side);
    if (func_003653D0(l1) != 0)
        func_0034CE40(l1, func_00365050(l1));
}

#ifndef SW2E_PC
typedef struct { void (*f[11])(u8 *); } PlanFns;
#endif

/* 0x0034D930, 0xEC bytes, matching. Runs side state `st`'s plan once it was marked. */
void func_0034D930(u8 *st)
{
#ifdef SW2E_PC
    void (*tbl[12])(u8 *);
    int k;

    for (k = 0; k < 11; k++)
        tbl[k] = g_004154F0[k];
#else
    PlanFns tbl;

    tbl = *(PlanFns *)g_004154F0;
#define tbl tbl.f
#endif
    if (((st[8] & 1) ? 1 : 0) && (u32)st[7] < 0xB) {
        if (tbl[st[7]] != 0)
            tbl[st[7]](st);
        st[8] &= 0xFE;
    }
#undef tbl
}

/* 0x0034DA20, 0x17C bytes, matching. The other active groups holding (state 2, kind 3) the same base as
 * group `g`, into list `l`; their count. */
int func_0034DA20(void *l, u8 *g)
{
    int b;
    u32 k;

    func_00365230(l);
    b = func_0033C160((unsigned char **)(g));
    for (k = 0; k < 0x10; k++) {
        u8 *h = (u8 *)(func_0033EF80(k));

        if (h == 0 || (*(int *)(h + 0x64) & 1) == 0 || !unit_active2(UNIT_FLAGS(GROUP_UNIT(h))) || h == g)
            continue;
        if (GROUP_INFO(h)[8] == 2) {
            int c = func_0033C4E0((unsigned char **)(h));
            if (c == b && GROUP_INFO(h)[5] == 3)
                func_00364E40(l, GROUP_INDEX(h));
        }
    }
    return func_00365050(l);
}

/* 0x0034DBA0, 0x118 bytes, matching. The side's kind 6 groups on a base that others hold hand over to the
 * holder that wants it most. */
void func_0034DBA0(u8 *st)
{
    u8 l1[16], l2[16], b1[64], b2[64];
    int side = func_0034B160((int)PS2_ADDR(st));
    u32 n, k;

    func_003653F0(l1, (int *)(b1), 0x10);
    func_003653F0(l2, (int *)(b2), 0x10);
    if (func_0034BE80(l1, side, 6, 0xFF) == 0)
        return;
    n = func_00365050(l1);
    for (k = 0; k < n; k++) {
        u8 *g = GRP(func_00365030(l1, k));
        int b = func_0033C160((unsigned char **)(g));

        if (func_0033CB60((unsigned char **)(g), PS2_ADDR((u8 *)PS2_PTR(b))) != 0 && func_0034DA20(l2, g) != 0)
            func_0033E850((unsigned char **)(g), (unsigned char **)(func_0034C8A0(l2, (u8 *)PS2_PTR(func_0033C160((unsigned char **)(g))))));
    }
}

/* 0x0034DCC0, 0xEC bytes, matching. The side's state 0 groups whose base is no longer threatened stop. */
void func_0034DCC0(u8 *st)
{
    u8 l1[16], b1[64];
    int side = func_0034B160((int)PS2_ADDR(st));
    u32 n, k;

    func_003653F0(l1, (int *)(b1), 0x10);
    if (func_0034BFE0(l1, side, 0, 0xFF) == 0)
        return;
    n = func_00365050(l1);
    for (k = 0; k < n; k++) {
        u8 *g = GRP(func_00365030(l1, k));

        if (func_00352240((u8 *)PS2_PTR(func_0033C4E0((unsigned char **)(g))), side) == 0)
            func_003385E0((unsigned char **)(g), 4, 0xFF);
    }
}

#ifndef SW2E_PC
typedef struct { void (*f[2])(u8 *); } StepFns2;
typedef struct { void (*f[3])(u8 *); } StepFns3;
#endif

/* 0x0034DDB0, 0x70 bytes, matching. Runs the two extra side steps. */
void func_0034DDB0(u8 *st)
{
    void (*tbl[2])(u8 *);
    u32 k;

#ifdef SW2E_PC
    tbl[0] = g_0045D060[0];
    tbl[1] = g_0045D060[1];
#else
    *(StepFns2 *)tbl = *(StepFns2 *)g_0045D060;   /* copied whole */
#endif
    for (k = 0; k < 2; k++) {
        if (tbl[k] != 0)
            tbl[k](st);
    }
}

/* 0x0034DE20, 0x44 bytes, matching. The computer side's turn: its plan chosen and run, then its steps. */
void func_0034DE20(u8 *st)
{
    if (func_0034B160((int)PS2_ADDR(st)) != 0) {
        func_0034D180(st);
        func_0034D930(st);
        func_0034DDB0(st);
    }
}

/* 0x0034DE70, 0x140 bytes, matching. An active group of side state `st` (its own eight first). */
u8 *func_0034DE70(u8 *st)
{
    u32 j;
    int sides[2];
    u32 k;
    u8 *g;
    u8 *s0;
    int i;

    s0 = st;
    sides[0] = func_0034B160((int)PS2_ADDR(s0));
    sides[1] = func_0035D5A0(func_0034B160((int)PS2_ADDR((u8 *)s0)));
    for (j = 0; j < 2; j++) {
        i = sides[j] * 8;
        for (k = 0; k < 8; k++, i++) {
            g = (u8 *)(func_0033EF80(i));

            if ((*(int *)(g + 0x64) & 1) != 0) {
                u8 *u = GROUP_UNIT(g);

                if (unit_active2(UNIT_FLAGS(u)) && u[0x79] == (u32)func_0034B160((int)PS2_ADDR(st)))
                    return g;
            }
        }
    }
    return 0;
}

/* 0x0034DFB0, 0xA4 bytes, matching. A chance growing with the battle's elapsed time (1%, 3%, 5%, 10%). */
int func_0034DFB0(void)
{
    u32 p = ((*g_00669F9C) * 100) / g_00669FA0[0], pct;

    if (p < 10)
        pct = 1;
    else if (p < 0x1E)
        pct = 3;
    else if (p < 0x32)
        pct = 5;
    else
        pct = 10;
    return RANDOM() % 100 < pct;
}

/* 0x0034E060, 0xC8 bytes, matching. A chance for each player in play, higher with a low officer value
 * (+0x82: 30% below 50, 10% below 100). */
static inline u32 officer_life(int k)
{
    return *(short *)(g_00693970 + k * 0xC0 + 0x10142);
}
int func_0034E060(void)
{
    int k;

    for (k = 0; k < 2; k++) {
        if (*(int *)(g_00669D60 + k * 0x48 + 0xA0) != 0) {
            u32 pct = 0;
            u32 v = *(short *)(g_00693970 + (u32)k * 0xC0 + 0x10142);

            if (v < 0x32)
                pct = 0x1E;
            else if (v < 100)
                pct = 10;
            if (RANDOM() % 100 < pct)
                return 1;
        }
    }
    return 0;
}

/* 0x0034E130, 0x7C bytes, matching. */
void func_0034E130(int x, u8 *g)
{
    int s = GROUP_UNIT(g)[0x79];
    u32 k = func_0036F4B0(s, x);

    if (k < 2)
        func_0036F990(s, k, GROUP_INDEX(g));
}

/* 0x0034E1B0, 0x1B8 bytes, matching. Whether group `g`'s side calls for help: a kind 2 group in trouble
 * (30%), else by the elapsed-time chance; never with func_0036F520 0x15. */
int func_0034E1B0(u8 *g)
{
    u32 s = GROUP_UNIT(g)[0x79];
    u32 k;

    if (func_0036F520(s, 0x15) != 0)
        return 0;
    for (k = 0; k < 0x10; k++) {
        u8 *h = (u8 *)(func_0033EF80(k));

        if ((*(int *)(h + 0x64) & 1) == 0 || !unit_active2(UNIT_FLAGS(GROUP_UNIT(h))))
            continue;
        if (s == GROUP_UNIT(h)[0x79] && GROUP_INFO(h)[5] == 2) {
            int b = PS2_ADDR(func_0033C1E0((unsigned char **)(h)));

            if (h != 0 && func_0033CC20((unsigned char **)(h), (unsigned char **)PS2_PTR(b)) != 0 && func_0033D2C0((unsigned char **)PS2_PTR(b)) != 0 && RANDOM() % 100 < 0x1E)
                return 1;
        }
    }
    return func_0034DFB0() != 0;
}

/* 0x0034E370, 0xB4 bytes, matching. Whether group `g`'s side is weak (below 51; below 30 a 10% chance,
 * else the elapsed-time chance). */
int func_0034E370(u8 *g)
{
    u8 s = GROUP_UNIT(g)[0x79];

    if ((u32)func_00361CE0(s) > 0x32)
        return 0;
    if ((u32)func_00361CE0(s) < 0x1E && RANDOM() % 100 < 10)
        return 1;
    if (func_0034DFB0() == 0)
        return 0;
    return 1;
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;                   /* (small data) the battle map (bases at +0x110) */
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif

void func_0034E760(u8 *st);
u32 func_0034F330(u8 *b, u8 m);
void func_0034F300(u8 *b, u8 m);
void func_0034F310(u8 *b, u8 m);

/* 0x0034E430, 0x0034E450, 0x0034E470, 0x20 bytes each. The elapsed-time chance. */
/* 0x0034E430, 0x20 bytes, matching. */
int func_0034E430(void)
{
    return func_0034DFB0() != 0;
}

/* 0x0034E450, 0x20 bytes, matching. */
int func_0034E450(void)
{
    return func_0034DFB0() != 0;
}

/* 0x0034E470, 0x20 bytes, matching. */
int func_0034E470(void)
{
    return func_0034DFB0() != 0;
}

/* 0x0034E490, 0x110 bytes, matching. Whether group `g`'s side (below 701) has half its groups or fewer
 * threatened, then by the elapsed-time chance. */
int func_0034E490(u8 *g)
{
    int l[16];
    u32 s;
    u32 n;
    u32 m;
    u32 k;
#ifndef SW2E_PC
    int func_0033CEA0(unsigned char **, int);   /* seen here with a full int */
#endif

    s = GROUP_UNIT(g)[0x79];
    if (func_00361D40(s) > 0x2BC)
        return 0;
    m = 0;
    n = func_0033F430(s, 1, (unsigned int *)(l), 0x10);
    for (k = 0; k < n; k++) {
        u8 *h = GRP(l[k]);

        if (func_0033CEA0((unsigned char **)h, func_0035D5A0(s)) != 0)
            m++;
    }
    if (n >> 1 < m)
        return 0;
    return func_0034DFB0() != 0;
}

/* 0x0034E5A0, 0x48 bytes, matching. Whether the other side is strong (300 or more), then the chance. */
int func_0034E5A0(u8 *g)
{
    if (func_00361D40(func_0035D5A0(GROUP_UNIT(g)[0x79])) < 300)
        return 0;
    return func_0034DFB0() != 0;
}

/* 0x0034E5F0, 0xD0 bytes, matching. Whether group `g`'s side (unless func_0036F520 0x1C) acts: plan 10 at
 * 10%, else func_0034E060, else the chance. */
int func_0034E5F0(u8 *g)
{
    u32 s = GROUP_UNIT(g)[0x79];
    u8 *p;

    if (func_0036F520(s, 0x1C) != 0)
        return 0;
    p = g_00693970 + s * 0x10;
    if (p[0x16C8B] == 10 && RANDOM() % 100 < 10)
        return 1;
    if (func_0034E060() != 0)
        return 1;
    return func_0034DFB0() != 0;
}

/* 0x0034E6C0, 0x5C bytes, matching. The same for event 0x1D with func_00361E20 at 100 or more. */
int func_0034E6C0(u8 *g)
{
    if (func_0036F520(GROUP_UNIT(g)[0x79], 0x1D) != 0)
        return 0;
#ifdef SW2E_PC
    if ((u32)func_00361E20(0) < 100)   /* (it reads no argument) */
        return 0;
#else
    if ((u32)func_00361E20() < 100)
        return 0;
#endif
    return func_0034DFB0() != 0;
}

/* 0x0034E720, 0x40 bytes, matching. The same for event 0x1E. */
int func_0034E720(u8 *g)
{
    if (func_0036F520(GROUP_UNIT(g)[0x79], 0x1E) != 0)
        return 0;
    return func_0034DFB0() != 0;
}

/* 0x0034E910, 0x1C bytes, matching. */
u8 *func_0034E910(u8 *st)
{
    return func_0034DE70(st);
}

/* 0x0034E930, 0x270 bytes, matching. Every 30 counts, a side with three groups or more may change one of
 * its six formation slots for a better one against the enemy's (20%, less when already ahead). */
void func_0034E930(u8 *st)
{
    int side = func_0034B160((int)PS2_ADDR(st));
    u32 k;
    u32 e;
    int v;
    int m;
    u32 best;
    u8* g;
    u32 x;

    if (func_0036D300() == 0 && side == 0)
        return;
    if (st[10] != 0)
        st[10]--;
    if (st[10] != 0)
        return;
    if (func_0033F7D0(side, 1) < 3)
        return;
    g = func_0034E910(st);
    if (g == 0)
        return;
    e = func_003F6C10(func_0035D5A0(side));
    m = func_003F7090(func_003F6C10(side), e);
    if (m > 0 && RANDOM() % 100 < 0x50)
        return;
    if (RANDOM() % 100 >= 0x14)
        return;
    best = 6;
    for (k = 0; k < 6; k++) {
        x = func_003F6CA0(side, k);
        if (x < 10 && func_003F77F0(side, k) != 0 && (v = func_003F7090(x, e), m < v) && v >= 0
            && (best >= 6 || RANDOM() % 100 < 0x32))
            best = k;
    }
    if (best < 6) {
        func_003F7920(side, best, GROUP_INDEX(g));
        st[10] = 0x1E;
    }
}

/* 0x0034EBA0, 0x3C bytes, matching. A side's frame. */
void func_0034EBA0(u8 *st)
{
    func_0034D170();
    func_0034DE20(st);
    func_0034E760(st);
    func_0034E930(st);
}

/* 0x0034EBE0, 0xA0 bytes, matching. After ten counts of 50 frames, one side per frame in turn (of 50). */
void func_0034EBE0(void)
{
    u32 k;

    if ((*g_00669F9C) / 0x32 >= 10) {
        k = g_006AA624[0];
        if (k < 2)
            func_0034EBA0(SIDE_STATE(k));
        g_006AA624[0] = k < 0x31 ? k + 1 : 0;
    }
}

/* 0x0034EC80, 0x1C bytes, matching. Base `k` (0x3C bytes each). */
int func_0034EC80(int k)
{
    return (int)PS2_ADDR((g_0045D2F0 + k * 0x3C + 0x110));
}

/* 0x0034ECA0, 0x98 bytes, matching. The base at position code `code` (0 for none). */
u8 *func_0034ECA0(u8 *code)
{
    u8 *b;
    u32 k;

    for (k = 0; k < 0x14; k++) {
        u8 c[2];

        b = BASE(k);

        if (func_0034EE50(b) != 0) {
            func_0034ED90(b, c);
            if (c[0] == code[0] && c[1] == code[1])
                return b;
        }
    }
    return 0;
}

/* 0x0034ED40, 0x4C bytes, matching. Base `b`'s number. */
int func_0034ED40(u8 *b)
{
    return ((int)PS2_ADDR(b) - func_0034EC80(0)) / 0x3C;
}

/* 0x0034ED90, 0x14 bytes, matching. Base or unit `b`'s position code. */
void func_0034ED90(u8 *b, u8 *out)
{
    out[0] = b[0];
    out[1] = b[1];
}

/* 0x0034EDB0, 0x4C bytes, matching. Base `b`'s owner (0, 1, 2 neutral?, 3 none). */
int func_0034EDB0(u8 *b)
{
    int r = 3;

    switch (b[6]) {
    case 1:
        r = 0;
        break;
    case 2:
        r = 1;
        break;
    case 3:
        r = 2;
        break;
    }
    return r;
}

/* 0x0034EE00, 0x4C bytes, matching. Sets base `b`'s owner. */
void func_0034EE00(u8 *b, int o)
{
    switch (o) {
    case 0:
        b[6] = 1;
        break;
    case 1:
        b[6] = 2;
        break;
    case 3:
        b[6] = 4;
        break;
    }
}

/* 0x0034EE50, 0xC bytes, matching. Whether base `b` exists. */
int func_0034EE50(u8 *b)
{
    return b[6] != 0;
}

/* 0x0034EE60-0x0034EEC0, 0x1C bytes each. */
/* 0x0034EE60, 0x1C bytes, matching. */
int func_0034EE60(u8 *b)
{
    return func_0034F330(b, 1);
}

/* 0x0034EE80, 0x1C bytes, matching. */
int func_0034EE80(u8 *b)
{
    return func_0034F330(b, 2);
}

/* 0x0034EEA0, 0x1C bytes, matching. */
void func_0034EEA0(u8 *b)
{
    func_0034F300(b, 2);
}

/* 0x0034EEC0, 0x1C bytes, matching. */
void func_0034EEC0(u8 *b)
{
    func_0034F310(b, 2);
}

/* 0x0034EEE0, 8 bytes, matching. */
/* 0x0034EEE0, 0x8 bytes, matching. */
void func_0034EEE0(u8 *b, int v)
{
    b[7] = (u8)v;
}

/* 0x0034EEF0, 0x58 bytes, matching. How many bases base `b` links to (up to four). */
u32 func_0034EEF0(u8 *b)
{
    u8 k;

    for (k = 0; k < 4; k++) {
        if (func_0034EF60(b, k) == 0)
            break;
    }
    return k;
}

/* 0x0034EF50, 0xC bytes, matching. */
u32 func_0034EF50(u8 *b, int k)
{
    return b[k + 2];
}

/* 0x0034EF60, 0x3C bytes, matching. Base `b`'s link `k` (0 for none). */
u8 *func_0034EF60(u8 *b, u32 k)
{
    u32 x = func_0034EF50(b, k);

    return x < 0x14 ? BASE(x) : 0;
}

extern const char g_004480A8[];          /* "emp_FldBase.c" */

void func_0011EB80(void *to, const void *from, int size);

/* A base's unit slot `k` (0x1AD = none). */
#define BASE_UNIT(b, k) (*(u16 *)((b) + 8 + (k) * 2))

/* 0x0034EFA0, 0x88 bytes, matching. Adds unit `i` (when func_0034A630) to base `b`'s first free slot. */
void func_0034EFA0(u8 *b, int i)
{
    u32 k;

    if (func_0034A630(UNIT(i)) == 0)
        return;
    for (k = 0; k < 0x14; k++) {
        if ((u32)BASE_UNIT(b, k) >= 0x1AD) {
            ((u16 *)(b + 8))[k] = i;
            return;
        }
    }
}

/* 0x0034F030, 0x88 bytes, matching. Removes unit `i` from base `b`. */
void func_0034F030(u8 *b, u32 i)
{
    u32 k;

    if (func_0034A630(UNIT(i)) == 0)
        return;
    for (k = 0; k < 0x14; k++) {
        if (BASE_UNIT(b, k) == i) {
            ((u16 *)(b + 8))[k] = 0x1AD;
            return;
        }
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0034F0C0, 0x34 bytes, matching. Empties base `b`'s unit slots. */
void func_0034F0C0(u8 *b)
{
    u32 k;

    for (k = 0; k < 0x14; k++)
        BASE_UNIT(b, k) = 0x1AD;
}
#pragma pop

/* 0x0034F100, 0x40 bytes, matching. Empties every base's unit slots. */
void func_0034F100(void)
{
    u32 k;

    for (k = 0; k < 0x14; k++)
        func_0034F0C0(BASE(k));
}

/* 0x0034F140, 0x12C bytes, matching. Side `side`'s active units at base `b` (side 0 also counts the players
 * standing on it). */
static inline int cell_is(u8 *c, u8 *q)
{
    return *(u16 *)c == *(u16 *)(q + 0x40);
}
int func_0034F140(u8 *b, u32 side)
{
    int n = 0;
    int p;
    u32 k;
    u32 i;
    u32 f;
    u8 *u;
    int a;
    u8 c[2];

    for (k = 0; k < 0x14; k++) {
        i = BASE_UNIT(b, k);
        if (i < 0x1AD) {
            u = UNIT(i);
            f = UNIT_FLAGS(u);
            a = 0;
            if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
                a = 1;
            if (a != 0 && (f & 4) == 0 && side == u[0x79])
                n++;
        }
    }
    if (side == 0) {
        func_0034ED90(b, c);
        for (p = 0; p < 2; p++) {
            if (*(int *)(g_00669D60 + p * 0x48 + 0xA0) != 0 && cell_is(c, func_0035DCD0(p)))
                n++;
        }
    }
    return n;
}

/* 0x0034F270, 0x10 bytes, matching. */
u16 func_0034F270(u8 *b, int k)
{
    return ((u16 *)(b + 8))[k];
}

/* 0x0034F280, 0x4C bytes, matching. Base `b`'s unit `k` (0 for none). */
u8 *func_0034F280(u8 *b, int k)
{
    u32 i = func_0034F270(b, k) & 0xFFFF;

    return i < 0x1AD ? UNIT(i) : 0;
}

/* 0x0034F2D0-0x0034F3E0. Base fields: a counter (+0x30), flags (+0x31), two halfwords
 * (+0x32, +0x34), a 4-byte value (+0x36) and per-side bytes (+0x3A). */
/* 0x0034F2D0, 0x10 bytes, matching. */
void func_0034F2D0(u8 *b)
{
    b[0x30]++;
}

/* 0x0034F2E0, 0x8 bytes, matching. */
void func_0034F2E0(u8 *b)
{
    b[0x30] = 0;
}

/* 0x0034F2F0, 0x8 bytes, matching. */
u32 func_0034F2F0(u8 *b)
{
    return b[0x30];
}

/* 0x0034F300, 0x10 bytes, matching. */
void func_0034F300(u8 *b, u8 m)
{
    b[0x31] |= m;
}

/* 0x0034F310, 0x1C bytes, matching. */
void func_0034F310(u8 *b, u8 m)
{
    b[0x31] &= ~m;
}

/* 0x0034F330, 0x10 bytes, matching. */
u32 func_0034F330(u8 *b, u8 m)
{
    return b[0x31] & m;
}

/* 0x0034F340, 0x14 bytes, matching. */
void func_0034F340(u8 *b, int v)
{
    if (b != 0)
        *(u16 *)(b + 0x32) = v;
}

/* 0x0034F360, 0x1C bytes, matching. */
int func_0034F360(u8 *b)
{
    if (b == 0)
        return 0;
    return *(short *)(b + 0x32);
}

/* 0x0034F380, 0x1C bytes, matching. */
void func_0034F380(u8 *b)
{
    if (b != 0)
        (*(short *)(b + 0x32))--;
}

/* 0x0034F3A0, 0x8 bytes, matching. */
void func_0034F3A0(u8 *b, int v)
{
    *(u16 *)(b + 0x34) = (u16)v;
}

/* 0x0034F3B0, 0x8 bytes, matching. */
int func_0034F3B0(u8 *b)
{
    return *(short *)(b + 0x34);
}

/* 0x0034F3C0, 0x8 bytes, matching. */
u8 *func_0034F3C0(u8 *b)
{
    return b + 0x36;
}

/* 0x0034F3D0, 0xC bytes, matching. */
void func_0034F3D0(u8 *b, int k, u32 v)
{
    b[k + 0x3A] = v;
}

/* 0x0034F3E0, 0xC bytes, matching. */
u32 func_0034F3E0(u8 *b, int k)
{
    return b[k + 0x3A];
}

/* 0x0034F3F0, 0x48 bytes, matching. Counts base `b`'s side byte `k` down. */
void func_0034F3F0(u8 *b, int k)
{
    u32 v = func_0034F3E0(b, k);

    if (v != 0)
        func_0034F3D0(b, k, v - 1);
}

/* 0x0034F440, 0x38 bytes, matching. Saves the bases into `p` (+0xBE). */
void func_0034F440(u8 *p)
{
    func_0011EB80(p + 0xBE, BASE(0), 0x4B0);
}

/* 0x0034F480, 0x94 bytes, matching. Loads the bases back from save block 9, empties their units and counts
 * them. */
void func_0034F480(void)
{
    u8 *d = (u8 *)PS2_PTR(func_002EFB00(9)), *map;
    u32 k, n;

    func_0011EB80(BASE(0), d + 0xBE, 0x4B0);
    func_0034F100();
    map = g_0045D2F0;
    n = 0;
    for (k = 0; k < 0x14; k++) {
        if (func_0034EE50(BASE(k)) != 0)
            n++;
    }
    map[0x5C0] = n;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0034F520, 0x7C bytes, matching. Clears battle map `map`'s twenty bases. */
void func_0034F520(u8 *map)
{
    u32 k, j;

    for (k = 0; k < 0x14; k++, map += 0x3C) {
        u8 *b = map + 0x110;

        b[6] = 0;
        b[7] = 0;
        for (j = 0; j < 0x14; j++)
            *(u16 *)(b + 8 + j * 2) = 0x1AD;
        b[0x30] = 0;
        b[0x31] = 0;
        *(u16 *)(b + 0x32) = 0;
        *(u16 *)(b + 0x34) = 0;
        b[0x36] = 0;
        b[0x37] = 0;
        b[0x38] = 0;
        b[0x39] = 0;
    }
}
#pragma pop

/* 0x0034F5A0, 0xB4 bytes, matching. Loads the bases' positions and links for the battlefield (LINKDATA
 * entry 0x4AB, 0x78 bytes per field). */
void func_0034F5A0(u8 *map)
{
    u8 *d = func_001026D0(1, 0x4AB, 0, 1, 0, 0, g_004480A8, 0x1FB), *src;
    u32 f = func_003623B0(), k;

    if (f < 0x30) {
        src = d + f * 0x78;
        for (k = 0; k < 0x14; k++, src += 6, map += 0x3C)
            func_0011EB80(map + 0x110, src, 6);
        func_00102EC0(d); /* only freed here: the original keeps the file otherwise */
    }
}

/* 0x0034F660, 0xCC bytes, matching. Marks the bases in use (up to the first without links), clears the
 * others and keeps their count. */
void func_0034F660(u8 *map)
{
    u32 k, n;

#ifdef SW2E_PC
    n = 0x14;                            /* left unset by the original when no base lacks links */
#endif
    for (k = 0; k < 0x14; k++) {
        u8 *b = map + k * 0x3C + 0x110;

        b[6] = 5;
        func_0034EF50(b, 0);
        if (!(func_0034EF50(b, 0) < 0x14)) {
            n = k;
            break;
        }
    }
    for (; k < 0x14; k++)
        map[k * 0x3C + 0x116] = 0;
    map[0x5C0] = n;
}

extern int g_00415470[10];               /* the default action weights */
extern u8 g_00448088[12], g_00448098[14];   /* (action, weight) pairs */

int func_001EF900(u8 *u, u8 *v);

/* 0x00348890, 0x98 bytes, matching. A random action by the default weights. */
typedef struct { int v[10]; } Int10;
int func_00348890(u8 *u, int x)
{
    Int10 w;

    w = *(Int10 *)g_00415470;
    return func_0035DB50(w.v, 5);
}

/* 0x00348930, 0xA4 bytes, matching. Actions 0x11 / 0x12 become 0x17, 0xF / 0x10 become 0x16 (0x15 at
 * 20%); others stay. */
u32 func_00348930(u32 k)
{
    u32 m = 0x25;

    switch (k) {
    case 0xF:
    case 0x10:
        m = 0x16;
        break;
    case 0x11:
    case 0x12:
        m = 0x17;
        break;
    }
    if (m < 0x25) {
        if (RANDOM() % 100 < 0x14)
            m = 0x15;
        return m;
    }
    return k;
}

u32 func_00348BA0(u8 *u);

/* 0x003489E0, 0xF8 bytes, matching. Unit `u`'s next action: its event action by chance (func_003E6D30%),
 * else a random one (changed by event 0x14); event action 0x1D becomes 0x1E half the time. */
u32 func_003489E0(u8 *u, int x)
{
    u32 p = func_003E6D30(), m = func_00348BA0(u);

    if (m <= 0x24 && RANDOM() % 100 < p) {
        if (m == 0x1D && RANDOM() % 100 < 0x32)
            return 0x1E;
        return m;
    }
    m = func_00348890(u, x);
    if (func_0036F390(PS2_ADDR(u), 0x14) != 0)
        m = func_00348930(m);
    return m;
}

/* 0x00348AE0, 0xB8 bytes, matching. A random action 9-0xD (with func_0036D310, 0x1B-0x21 at 3%).
 * The callers pass a side and a base index, unused. */
int func_00348AE0(int side, int k)
{
    if (func_0036D310() != 0 && RANDOM() % 100 < 3)
        return RANDOM() % 7 + 0x1B;
    return RANDOM() % 5 + 9;
}

/* 0x00348BA0, 0xE4 bytes, matching. Unit `u`'s event action (events 0xD-0x13), else 0x25. */
u32 func_00348BA0(u8 *u)
{
    if (func_0036F390(PS2_ADDR(u), 0xD) != 0)
        return 0x1B;
    if (func_0036F390(PS2_ADDR(u), 0xE) != 0)
        return 0x1C;
    if (func_0036F390(PS2_ADDR(u), 0xF) != 0)
        return 0x1D;
    if (func_0036F390(PS2_ADDR(u), 0x10) != 0)
        return 0x1F;
    if (func_0036F390(PS2_ADDR(u), 0x11) != 0)
        return 0x20;
    if (func_0036F390(PS2_ADDR(u), 0x12) != 0)
        return 0x21;
    if (func_0036F390(PS2_ADDR(u), 0x13) != 0)
        return 0x22;
    return 0x25;
}

/* 0x00348C90, 0x8C bytes, matching. The same, the event action half the time. */
u32 func_00348C90(u8 *u)
{
    u32 m = func_003489E0(u, 0), b;

    if (RANDOM() % 100 < 0x32 && (b = func_00348BA0(u)) < 0x25)
        m = b;
    return m;
}

/* 0x00348D20, 0x154 bytes, matching. A unit's random move (by weights: the strong table by chance from
 * func_0035F100, else the weak one); 0x17 without a side or with flag 0x400. */
u8 func_00348D20(u8 *u)
{
    u8 *tbl;
    u32 n;
    u32 r;
    u32 k;
    u32 p;

    tbl = 0;
    if (u[0x79] != 0) {
        if (UNIT_FLAGS(u) & 0x400) {
            tbl = g_00448088;
            n = 6;
        } else {
            p = func_0035F100();
            if (func_0036D310() != 0)
                p *= 10;
            if (p > 100)
                p = 100;
            if (RANDOM() % 100 < p) {
                tbl = g_00448098;
                n = 7;
            }
        }
    }
    if (tbl != 0) {
        r = RANDOM() % 100;
        for (k = 0; k < n; k++) {
            if (r < tbl[k * 2 + 1])
                return tbl[k * 2];
            r -= tbl[k * 2 + 1];
        }
    }
    return 0x17;
}

/* 0x00348E80, 0x2C bytes, matching. Whether unit `u` has flag 0x20000 without 0x800. */
int func_00348E80(u8 *u)
{
    u32 f = UNIT_FLAGS(u);

    if ((f & 0x800) != 0)
        return 0;
    return (f & 0x20000) != 0;
}

/* 0x00348EB0, 0xE0 bytes, matching. Whether unit `u` (flag 0x20000) may follow flagged unit `v`: its
 * group not of kinds 6, 8, 9 and below 50. */
int func_00348EB0(u8 *u, u8 *v)
{
    u8 *g = func_0034A740(u), k;

    if ((UNIT_FLAGS(u) & 0x20000) == 0)
        return 0;
    if ((UNIT_FLAGS(v) & 0x30) == 0)
        return 0;
    switch (GROUP_INFO(g)[5]) {
    case 6:
    case 8:
    case 9:
        return 0;
    }
    return (u32)GROUP_INFO(g)[10] < 0x32;
}

/* 0x00348F90, 0x58 bytes, matching. Whether unit `u` (flag 0x20000) faces flagged unit `v`. */
int func_00348F90(u8 *u, u8 *v)
{
    func_0034A740(u);
    if ((UNIT_FLAGS(u) & 0x20000) == 0)
        return 0;
    return (UNIT_FLAGS(v) & 0x30) != 0;
}

/* 0x00348FF0, 0x1C bytes, matching. */
int func_00348FF0(u8 *u, u8 *v)
{
    return func_001EF900(u, v);
}

/* 0x00349010, 0x38 bytes, matching. Whether unflagged unit `u` passes func_00348E80. */
int func_00349010(u8 *u)
{
    if ((UNIT_FLAGS(u) & 0x30) != 0)
        return 0;
    return func_00348E80(u) != 0;
}

/* Whether units `u` and `v` both stand on the base of `u`'s group, else whether the group is
 * below `lim` or `u` passes func_00348E80. */
static inline int on_base_or(u8 *u, u8 *v, u32 lim)
{
    u8 *g = func_0034A740(u);
    int b = func_0033C160((unsigned char **)(g));

    if (func_0034A660(u, (u8 *)PS2_PTR(b)) != 0 && func_0034A660(v, (u8 *)PS2_PTR(b)) != 0)
        return 1;
    if (GROUP_INFO(g)[10] < lim)
        return 1;
    return func_00348E80(u) != 0;
}

/* The same with the group's func_0033C1E0 position. */
static inline int at_spot_or(u8 *u, u8 *v, u32 lim)
{
    u8 *g = func_0034A740(u);
    int x = PS2_ADDR(func_0033C1E0((unsigned char **)(g)));

    if (*(u16 *)(u + 0x40) == *((u16 *)func_0033B730((unsigned char **)PS2_PTR(x))) && *(u16 *)(v + 0x40) == *((u16 *)func_0033B730((unsigned char **)PS2_PTR(x))))
        return 1;
    if (GROUP_INFO(g)[10] < lim)
        return 1;
    return func_00348E80(u) != 0;
}

/* 0x00349050, 0xD0 bytes, matching. */
int func_00349050(u8 *u, u8 *v)
{
    return on_base_or(u, v, 0x1E);
}

/* 0x00349120, 0xE0 bytes, matching. */
int func_00349120(u8 *u, u8 *v)
{
    return at_spot_or(u, v, 0x1E);
}

/* 0x00349200, 0xD0 bytes, matching. */
int func_00349200(u8 *u, u8 *v)
{
    return on_base_or(u, v, 10);
}

/* 0x003492D0, 0xE0 bytes, matching. */
int func_003492D0(u8 *u, u8 *v)
{
    return at_spot_or(u, v, 10);
}

/* 0x003493C0, 0x90 bytes, matching. Whether both stand on the group's base, else func_00348E80. */
int func_003493C0(u8 *u, u8 *v)
{
    u8 *g = func_0034A740(u);
    int b = func_0033C160((unsigned char **)(g));

    if (func_0034A660(u, (u8 *)PS2_PTR(b)) != 0 && func_0034A660(v, (u8 *)PS2_PTR(b)) != 0)
        return 1;
    if (func_00348E80(u) != 0)
        return 1;
    return 0;
}

extern int (*g_004154A0[13])(u8 *u, u8 *v);   /* by group kind: whether a unit may act */

int func_001EFD50(u8 *u, u8 *v);
void func_001EABE0(u8 *u, int v, int a);

#define OFFICER(i) (g_006A3A30 + (i) * 0xC0)

/* 0x00349450, 0x90 bytes, matching. The same as func_003493C0. */
int func_00349450(u8 *u, u8 *v)
{
    u8 *g = func_0034A740(u);
    int b = func_0033C160((unsigned char **)(g));

    if (func_0034A660(u, (u8 *)PS2_PTR(b)) != 0 && func_0034A660(v, (u8 *)PS2_PTR(b)) != 0)
        return 1;
    if (func_00348E80(u) != 0)
        return 1;
    return 0;
}

/* 0x003494E0, 0x78 bytes, matching. Whether unit `v` belongs to the group unit `u`'s group follows. */
int func_003494E0(u8 *u, u8 *v)
{
    int x = PS2_ADDR(func_0033C1E0((unsigned char **)(func_0034A740(u))));
    int y;

    if (x == 0)
        return 0;
    y = PS2_ADDR(func_0034A740(v));
    if (y != x)
        return 0;
    func_00348E80(u);
    return 1;
}

/* 0x00349560, 0x90 bytes, matching. The same as func_003493C0. */
int func_00349560(u8 *u, u8 *v)
{
    u8 *g = func_0034A740(u);
    int b = func_0033C160((unsigned char **)(g));

    if (func_0034A660(u, (u8 *)PS2_PTR(b)) != 0 && func_0034A660(v, (u8 *)PS2_PTR(b)) != 0)
        return 1;
    if (func_00348E80(u) != 0)
        return 1;
    return 0;
}

/* 0x00349600, 0xD0 bytes, matching. The same as func_00349050. */
int func_00349600(u8 *u, u8 *v)
{
    return on_base_or(u, v, 0x1E);
}

#ifndef SW2E_PC
typedef struct { int (*f[13])(u8 *, u8 *); } ActFns13;
#endif

/* 0x003496E0, 0x11C bytes, matching. Whether unit `u` may act on unit `v` (by its group's kind; with
 * func_0036D310 only func_00348F90), then func_00348FF0. */
int func_003496E0(u8 *u, u8 *v)
{
    int (*tbl[16])(u8 *, u8 *);
    u8 *g;
    int k;

#ifdef SW2E_PC
    for (k = 0; k < 13; k++)
        tbl[k] = g_004154A0[k];
#else
    *(ActFns13 *)tbl = *(ActFns13 *)g_004154A0;   /* copied whole */
#endif
    g = func_0034A740(u);
    if (func_0036D310() != 0) {
        if (func_00348F90(u, v) == 0)
            return 0;
    } else {
        if (func_00348EB0(u, v) != 0)
            return 1;
        k = GROUP_INFO(g)[5];
        if (tbl[k] != 0 && tbl[k](u, v) == 0)
            return 0;
    }
    return func_00348FF0(u, v);
}

/* 0x00349800, 0xAC bytes, matching. Whether units `u` and `v` both stand on `u`'s group's base, or `v` is
 * flagged and shares `u`'s position. */
int func_00349800(u8 *u, u8 *v)
{
    u8 *b = (u8 *)PS2_PTR(func_0034A890(u));

    if (b == 0)
        return 0;
    if (func_0034A660(u, b) != 0 && func_0034A660(v, b) != 0)
        return 1;
    if ((UNIT_FLAGS(v) & 0x30) != 0 && func_0034A6C0(u, v) != 0)
        return 1;
    return 0;
}

/* 0x003498B0, 0xA8 bytes, matching. Whether unit `u` may act on unit `v` (by its group's state), then
 * func_001EFD50. */
int func_003498B0(u8 *u, u8 *v)
{
    u8 *g = func_0034A740(u);

    if (g != 0) {
        if (func_0033B050((unsigned char **)(g)) != 0) {
            if (func_003496E0(u, v) == 0)
                return 0;
        } else if (func_0033B090((unsigned char **)(g)) != 0 && func_00349800(u, v) == 0) {
            return 0;
        }
    }
    return func_001EFD50(u, v);
}

/* 0x00349960, 0x118 bytes, matching. The officers of unit `u` lose `pct`% of their soldiers (+0x82, at
 * least one when any, at most their +0x80); +0x84 keeps the highest. */
/* The smaller of two halfwords. */
static inline short lesser(short a, short b)
{
    return a < b ? a : b;
}
static void func_00349960(u8 *u, int pct)
{
    u32 k;

    for (k = 0; k < 0x8F; k++) {
        u8 *o = g_00693970 + k * 0xC0 + 0x100C0;

        if ((*(u32 *)(o + 0xB8) & 1) != 0 && *(int *)(o + 0x10) == (int)PS2_ADDR(u)) {
            struct Life { short cap, now, top; } *p = (struct Life *)(o + 0x80);
            int v = p->now * pct / 100;

            if (pct > 0)
                v = v > 1 ? v : 1;
            p->now = lesser(p->cap, v) > 0 ? lesser(p->cap, v) : 0;
            if (p->top < p->now)
                p->top = p->now;
        }
    }
}

/* 0x00349A80, 0x68 bytes, matching. Unit `u` loses `pct`% of its strength (+0x52, at least one). */
void func_00349A80(u8 *u, int pct)
{
    int v = *(short *)(u + 0x52) * pct / 100;

    if (pct > 0)
        v = v > 1 ? v : 1;
    func_001EABE0(u, *(short *)(u + 0x52) - v, 0);
}

/* 0x00349AF0, 0x40 bytes, matching. The same through its officers for flag 0x20000 units. */
void func_00349AF0(u8 *u, int pct)
{
    if ((UNIT_FLAGS(u) & 0x20000) != 0)
        func_00349960(u, pct);
    else
        func_00349A80(u, pct);
}

/* 0x00349B30, 0xB0 bytes, matching. Unit `u`'s +0x54 value (tripled in a held group of +0x27 kind 0). */
short func_00349B30(u8 *u)
{
    short v = *(short *)(u + 0x54);
    u8 *g = func_0034A740(u);

    if (g != 0 && func_0033B050((unsigned char **)(g)) != 0 && GROUP_INFO(g)[0x27] == 0)
        v *= 3.0f;
    return v;
}

/* 0x00349BE0, 0xB4 bytes, matching. Its +0x56 value (tripled for +0x27 kind 1). */
short func_00349BE0(u8 *u)
{
    short v = *(short *)(u + 0x56);
    u8 *g = func_0034A740(u);

    if (g != 0 && func_0033B050((unsigned char **)(g)) != 0 && GROUP_INFO(g)[0x27] == 1)
        v *= 3.0f;
    return v;
}

/* 0x00349CA0, 0x144 bytes, matching. Unit `u`'s +0x24 rate, raised by its side's formation boosts 7-9,
 * halved by the enemy's event 0x1C, tripled for +0x27 kind 2. */
float func_00349CA0(u8 *u)
{
    float f = *(float *)(u + 0x24);
    u8 s = u[0x79], *g;

    if (func_003F7780(s, 7) != 0)
        f *= 2.0f;
    if (func_003F7780(s, 8) != 0)
        f *= 4.0f;
    if (func_003F7780(s, 9) != 0)
        f *= 6.0f;
    if (func_0036F520(func_0035D5A0(s), 0x1C) != 0)
        f *= 0.5f;
    g = func_0034A740(u);
    if (g != 0 && func_0033B050((unsigned char **)(g)) != 0 && GROUP_INFO(g)[0x27] == 2)
        f *= 3.0f;
    return f;
}

/* Clamps `v` to 1-1000. */
static inline short clamp1000(int v)
{
    short s = (short)(v > 1000 ? 1000 : v), m = s > 1000 ? 1000 : s;

    return m < 2 ? 1 : m;
}

/* 0x0034A020, 0x1A0 bytes, matching. Unit `u` changes weapon to `w`; its officer's two values (+0x8A,
 * +0x8C) scale with the weapons' ratings (when flag 0x80). */
typedef struct { short cap, now, top, r6, r8, v5, v6, rE; } Ratings;
typedef struct { u8 r0[0x80]; Ratings life; } OfficerR;
static inline void set_a(Ratings *p, int w)
{
    short v = w;
    v = (v > 1000 ? 1000 : v) > 1 ? (v > 1000 ? 1000 : v) : 1;
    p->v5 = v;
}
static inline void set_b(Ratings *p, int w)
{
    short v = w;
    v = (v > 1000 ? 1000 : v) > 1 ? (v > 1000 ? 1000 : v) : 1;
    p->v6 = v;
}

static inline void set_ab(Ratings *p, int x, int y)
{
    if (x > 1000)
        x = 1000;
    if (y > 1000)
        y = 1000;
    set_a(p, x);
    set_b(p, y);
}
void func_0034A020(u8 *u, u8 w)
{
    u8 old = u[0x7E];
    float b;
    float a;
    u8 *o;
    int x;
    int y;
    Ratings *lp;

#ifndef SW2E_PC
    void func_001F11E0(int, float *);
#endif

    u[0x7E] = w;
    if ((UNIT_FLAGS(u) & 0x20000) == 0)
        return;
    func_001F11E0(old, &a);
    func_001F11E0(w, &b);
    o = g_00693970 + *(int *)(u + 0x14) * 0xC0 + 0x100C0;
    if ((*(u32 *)(o + 0xB8) & 0x80) == 0)
        return;
    lp = &((OfficerR *)o)->life;
    x = (int)(b * ((float)*(short *)(o + 0x8A) / a));
    y = (int)(b * ((float)lp->v6 / a));
    lp = &((OfficerR *)o)->life;
    set_ab(lp, x, y);

    func_00253B50((unsigned char *)PS2_PTR(*(int *)(o + 0x14)), w);
}

/* 0x0034A1C0, 0x38 bytes, matching. Unit `u`'s side (0 / 1 by flags 0x10 / 0x20, else 2). */
int func_0034A1C0(u8 *u)
{
    if (UNIT_FLAGS(u) & 0x10)
        return 0;
    if (UNIT_FLAGS(u) & 0x20)
        return 1;
    return 2;
}

/* 0x0034A200, 0x44 bytes, matching. Unit `u`'s strength in percent of its most. */
int func_0034A200(u8 *u)
{
    int v = *(short *)(u + 0x52);
    u32 m = *(short *)(u + 0x50);

    m = m > 1 ? m : 1;
    return v * 100 / m;
}

/* 0x0034A250, 0x1E0 bytes, matching. A free spot of map cell `cell` (5x5 sub-cells, starting by unit
 * `u`'s number) into `out`; the cell's centre when none. */
void func_0034A250(u8 *u, u8 *cell, float *out)
{
    u32 k;
    u32 i;
    int n;
    u8 c[2];
    u8 *z;

    n = cell[0] * 25;
    n += (u - g_00693970) / 0x88;
    i = (cell[1] + n) % 0x19u;
    k = 0;
    z = cell + 1;
    for (; k < 0x19; k++) {
        c[0] = i % 5;
        c[1] = i / 5;
        c[0] += (u8)(cell[0] * 5);
        c[1] += (u8)(*z * 5);
        if (!(!func_0018C160(c))) {
            out[0] = (float)(int)c[0] * 1000.0f + 500.0f;
            out[1] = (float)(int)c[1] * 1000.0f + 500.0f;
            return;
        }
        i = (i + 1) % 0x19;
    }
    out[0] = (float)(int)cell[0] * 5000.0f + 2500.0f;
    out[1] = (float)(int)cell[1] * 5000.0f + 2500.0f;
}

extern int g_00669F6C[];

void func_00350820(u8 *b);
void func_0034F730(u8 *map);
void func_003516B0(void);
u32 func_00353390(u8 *cell);
u8 *func_00353400(u8 *cell, u32 k);

#pragma push
#pragma opt_lifetimes off
/* 0x0034FCA0, 0x80 bytes, matching. Sets each base's plan byte from the battlefield table (2 becomes 1). */
void func_0034FCA0(u8 *map)
{
    u32 k;
    int f;
    u8 *b;
    int v;

    f = func_003623B0();
    for (k = 0; k < 0x14; k++, map += 0x3C) {
        b = map + 0x110;
        v = func_0035ECF0(f, k);

        if (v == 2)
            v = 1;
        func_0034EEE0(b, v);
    }
}
#pragma pop

/* 0x0034FD20, 0x60 bytes, matching. func_00350820 for each base in use. */
void func_0034FD20(u8 *map)
{
    u32 k;
    u8 *b;
    u8 *m;

    for (k = 0, m = map; k < 0x14; k++, m += 0x3C) {
        b = m + 0x110;
        if (func_0034EE50(b) != 0)
            func_00350820(b);
    }
}

/* 0x0034FD80, 0x4C bytes, matching. Sets up battle map `map`'s bases. */
void func_0034FD80(u8 *map)
{
    func_0034F520(map);
    func_0034F5A0(map);
    func_0034F660(map);
    func_0034F730(map);
    func_0034FCA0(map);
    func_0034FD20(map);
}

/* 0x0034FDD0, 0x1C bytes, matching. */
void func_0034FDD0(void)
{
    func_0034F480();
}

/* 0x0034FDF0, 0x48 bytes, matching. The bases at a battle's start (loaded back from a save, or set up). */
void func_0034FDF0(u8 *map)
{
    if ((*g_00669F6C) == 1)
        func_0034FDD0();
    else
        func_0034FD80(map);
    func_003516B0();
}

/* 0x0034FE40, 0x44 bytes, matching. The same set-up without loading the positions. */
void func_0034FE40(u8 *map)
{
    func_0034F520(map);
    func_0034F660(map);
    func_0034F730(map);
    func_0034FCA0(map);
    func_0034FD20(map);
}

/* 0x0034FE90, 0x124 bytes, matching. Each base's area: the bounding box of the map cells (32x32) that
 * belong to it, into its +0x36 bytes (left, bottom, right, top). */
void func_0034FE90(void)
{
    int x, y;

    for (y = 0; y < 0x20; y++) {
        for (x = 0; x < 0x20; x++) {
            u8 c[2];
            u32 n, k;

            c[0] = x;
            c[1] = y;
            if (func_00190480(c) == 0)
                continue;
            n = func_00353390(c);
            for (k = 0; k < n; k++) {
                u8 *r = func_0034F3C0(func_00353400(c, k));

                r[0] = x < r[0] ? x : r[0];
                r[3] = y < r[3] ? y : r[3];
                r[2] = x < r[2] ? r[2] : x;
                r[1] = y < r[1] ? r[1] : y;
            }
        }
    }
}

/* 0x0034FFC0, 0x20 bytes, matching. Whether side `side` has units at base `b`. */
int func_0034FFC0(u8 *b, u32 side)
{
    return func_0034F140(b, side) != 0;
}

/* 0x0034FFE0, 0xAC bytes, matching. Whether base `b` links to a base of side `side` without flag 2. */
int func_0034FFE0(u8 *b, int side)
{
    u32 n = func_0034EEF0(b), k;

    for (k = 0; k < n; k++) {
        u8 *x = func_0034EF60(b, k);

        if (x != 0 && side == func_0034EDB0(x) && func_0034EE80(x) == 0)
            return 1;
    }
    return 0;
}

/* 0x00350090, 0x9C bytes, matching. Whether base `b` (flag 1) is a main base taken from its side. */
int func_00350090(u8 *b)
{
    u32 o, i;

    if (func_0034EE60(b) == 0)
        return 0;
    {
        o = func_0034EDB0(b), i = func_0034ED40(b);

        if (i == func_0035F200(0)) {
            if (o != 0)
                return 1;
        } else if (i == func_0035F200(1) && o != 1) {
            return 1;
        }
    }
    return 0;
}

/* 0x00350130, 0x178 bytes, matching. Who holds base `b` now: a side's base falls to the enemy standing
 * alone on it (unless flag 1 keeps it); a neutral base goes to the side standing on it (one at
 * random when both). */
u32 func_00350130(u8 *b)
{
    u32 o;
    u32 m;
    u32 s;
    u32 e;

    o = func_0034EDB0(b);
    if (o < 2) {
        e = func_0035D5A0(o);
        if (func_0034FFC0(b, e) == 0)
            return o;
        if (func_0034FFC0(b, o) != 0)
            return o;
        if (func_0034EE60(b) != 0 && func_00350090(b) == 0 && func_0034FFE0(b, e) == 0)
            return o;
        return e;
    }
    m = 3;
    for (s = 0; s < 2; s++) {
        if (func_0034FFC0(b, s) != 0) {
            if (m < 2) {
                if (RANDOM() % 100 < 0x32)
                    m = s;
            } else {
                m = s;
            }
        }
    }
    if (m < 2)
        return m;
    m = o;
    return m;
}

/* 0x003502B0, 0x158 bytes, matching. The unit that takes base `b` for side `side`: a player standing on
 * it, else the side's lowest numbered unit there, else player 0's. */
u8 *func_003502B0(u8 *b, u32 side)
{
    short c[2];
    u32 best = 0x1AD, k;
    int p;

    func_0034EDB0(b);
    func_0034ED90(b, (u8 *)c);
    best = 0x1AD;
    for (p = 0; p < 2; p++) {
        if (*(int *)(g_00669D60 + p * 0x48 + 0xA0) != 0 && cell_is((u8 *)c, func_0035DCD0(p)))
            best = func_0035DC70(p) & 0xFFFF;
    }
    if (best == 0x1AD) {
        for (k = 0; k < 0x14; k++) {
            u8 *u = func_0034F280(b, k);

            if (u != 0 && side == u[0x79]) {
                u32 i = (u - g_00693970) / 0x88;

                if (i < best)
                    best = i;
            }
        }
    }
    if (best == 0x1AD)
        best = func_0035DC70(0) & 0xFFFF;
    return UNIT(best);
}

extern int g_00415550[];                 /* by difficulty */
extern u8 g_00669D81[];

u8 *func_003519F0(u8 *b, int side);
void func_00352060(u8 *b);
int func_00352780(u8 *b, int side);
u32 func_00352930(u8 *a, u8 *b);
void func_001EE3B0(u8 *u);
u32 func_003527A0(u8 *b, int side);

/* 0x00350410, 0x54 bytes, matching. A flagged unit taking a base gives its side the difficulty's reward. */
void func_00350410(u8 *u)
{
    if ((UNIT_FLAGS(u) & 0x30) != 0)
        func_0019CD70(func_0034A1C0(u), g_00415550[(*g_00669D81)], 0);
}

/* 0x00350470, 0x1A0 bytes, matching. Unit `u` takes base `b`: the base changes hands (new guard unit,
 * delay, events and messages), the taking group's count of bases grows. */
void func_00350470(u8 *b, u8 *u)
{
    int old = func_0034EDB0(b);
    int s = u[0x79];
    u8 *g = func_0034A740(u);

    func_0034EE00(b, s);
    func_003519F0(b, s);
    func_00352060(b);
    func_00350820(b);
    func_0035E210(func_0034ED40(b));
    if (s == 0)
        func_0035E290(func_0034ED40(b));
    else
        func_0024C0D0(b);
    if (func_0033B050((unsigned char **)(g)) != 0) {
        u32 v = GROUP_INFO(g)[0x19];

        if (v < 0xFF) {
            v++;
            if (v > 0xFF)
                v = 0xFF;
            GROUP_INFO(g)[0x19] = v;
        }
    }
    func_00350410(u);
    func_0034BAB0(b);
    func_003F7CF0(func_0034ED40(b), old);
    func_0035CAF0(func_0034ED40(b), old, s, (u - g_00693970) / 0x88);
}

/* 0x00350610, 0xD0 bytes, matching. Base `b` changes hands once the new holder stayed long enough (5
 * counts, 10 for side 1's main base; at once when it was no side's). */
void func_00350610(u8 *b)
{
    u32 n;
    u32 o;
    u32 lim;

    if (func_0036D310() != 0)
        return;
    o = func_0034EDB0(b);
    n = func_00350130(b);
    if (o == n) {
        func_0034F2E0(b);
        return;
    }
    if (o < 2) {
        lim = (int)PS2_ADDR(b) == func_0034EC80(func_0035F200(1)) ? 10 : 5;
        func_0034F2D0(b);
        if (func_0034F2F0(b) < lim)
            return;
    }
    func_00350470(b, func_003502B0(b, n));
}

/* 0x003506E0, 0x68 bytes, matching. A new guard for base `b` unless flagged 2 or threatened. */
void func_003506E0(u8 *b)
{
    int o = func_0034EDB0(b);

    if (func_0034EE80(b) == 0 && func_00352780(b, func_0035D5A0(o)) == 0)
        func_003519F0(b, o);
}

/* 0x00350750, 0xD0 bytes, matching. Base `b`'s guard delay: 60 counts divided by its side's strength
 * (1-20, from func_0035F2D0 and func_0035F640); 0 for none. */
int func_00350750(u8 *b)
{
    int o;
    int n;
    int c;
    int k;

    if (b == 0)
        return 0;
    o = func_0034EDB0(b);
    if (o == 3)
        return 0;
    n = func_0035F2D0(o);
    if (n == 0)
        return 0;
    k = func_0035F640(o);
    c = (n - 1) / 4000 + 1 + k;
    if (c > 0x14)
        c = 0x14;
    c = c > 1 ? c : 1;
    return (c + 0x3B) / c;
}

/* 0x00350820, 0x30 bytes, matching. Restarts base `b`'s guard delay. */
void func_00350820(u8 *b)
{
    func_0034F340(b, func_00350750(b));
}

/* 0x00350850, 0x60 bytes, matching. Counts a side's base `b` down to its next guard. */
void func_00350850(u8 *b)
{
    func_0034EDB0(b);
    if ((u32)func_0034EDB0(b) < 2) {
        func_0034F380(b);
        if (func_0034F360(b) == 0) {
            func_003506E0(b);
            func_00350820(b);
        }
    }
}

/* 0x003508B0, 0x4C bytes, matching. A new guard for a side's base `b` at once. */
void func_003508B0(u8 *b)
{
    func_0034EDB0(b);
    if ((u32)func_0034EDB0(b) < 2)
        func_003519F0(b, func_0034EDB0(b));
}

/* 0x00350900, 0x44 bytes, matching. */
void func_00350900(u8 *b)
{
    if (func_0036D310() != 0)
        func_003508B0(b);
    else
        func_00350850(b);
}

/* 0x00350950, 0xD4 bytes, matching. Side `side`'s active guard unit standing on base `b` (0 for none). */
u8 *func_00350950(u8 *b, int side)
{
    u32 j;
    int k;

    k = func_0034ED40(b);
    for (j = 0; j < 5; j++) {
        u8 *u = func_0034AA90(side, k, j);

        if (u != 0 && (UNIT_FLAGS(u) & 1) != 0) {
            int ok = (UNIT_FLAGS(u) & 1) != 0 && !(UNIT_FLAGS(u) & 0x8C40002);

            if (ok && func_0034A660(u, b) != 0)
                return u;
        }
    }
    return 0;
}

/* In use and none of flags 0x8C40002 (the original tests bit 0 twice). */
static inline int unit_in_play(u32 f)
{
    return (f & 1) != 0 && !((f & 0x8C40002) != 0);
}

/* 0x00350A30, 0xA8 bytes, matching. A free guard slot of side `side` at base `b` (0 for none). */
u8 *func_00350A30(u8 *b, int side)
{
    u32 j;
    int k = func_0034ED40(b);

    for (j = 0; j < 5; j++) {
        u8 *u = func_0034AA90(side, k, j);

        if (u != 0 && (UNIT_FLAGS(u) & 1) == 0 && !unit_in_play(UNIT_FLAGS(u)))
            return u;
    }
    return 0;
}

/* 0x00350AE0, 0x1F4 bytes, matching. The linked base base `b`'s guard would move to (one of its side's or
 * flagged 2, with a free slot): the nearest to the enemy's main base, then the farthest from its
 * own. */
u8 *func_00350AE0(u8 *b)
{
    u8 *x;
    u32 d;
    u32 k;
    int e;
    u8 *my;
    int o;
    u32 a;
    u32 bd;
    int take;
    u32 n;
    u8 *best;
    u8 *en;
    u32 be;

    o = func_0034EDB0(b);
    e = func_0035D5A0(o);
    my = BASE(func_0035F200(o));
    en = BASE(func_0035F200(e));
    best = 0;
    n = func_0034EEF0(b);
    bd = 0;
    be = 0xFFF;
    for (k = 0; k < n; k++) {
        x = func_0034EF60(b, k);

        if (x == 0)
            continue;
        if ((func_0035D570(o, func_0034EDB0(x)) == 0 || func_0034EE80(x) != 0) && func_00350A30(x, o) != 0) {
            a = func_00352930(x, my);
            d = func_00352930(x, en);

            if (be < d)
                take = 0;
            else if (d < be)
                take = 1;
            else if (a < bd)
                take = 0;
            else if (bd < a)
                take = 1;
            else
                take = RANDOM() % 100 < 0x32;
            if (take) {
                best = x;
                bd = a;
                be = d;
            }
        }
    }
    return best;
}

/* An (x, z) float pair copied with ld / sd. */
typedef struct { float x, z; } __attribute__((aligned(8))) XZ8;

/* An angle brought back into -pi..pi (one turn at most). */
static inline float wrap_angle_350CE0(float a)
{
    if (3.1415927f < a)
        return a - 6.2831855f;
    if (!(-3.1415927f < a))
        return 6.2831855f + a;
    return a;
}

/* 0x00350CE0, 0x1D4 bytes. Base `b`'s guard moves to base `to`: a new guard there takes over its
 * position code, values and heading; the old one leaves. */
void func_00350CE0(u8 *b, u8 *to)
{
    int o = func_0034EDB0(b);
    u8 *u = func_00350950(b, o), *n;
    u16 a46, a40;
    u16 c[6];
    u8 xy[2];
    XZ8 v;
    struct { float x, z; } __attribute__((aligned(8))) p;
    float ang;

    if (u == 0)
        return;
    a46 = *(u16 *)(u + 0x46);
    a40 = *(u16 *)(u + 0x40);
    v = *(XZ8 *)((UNIT_FLAGS(u) & 0x20000) != 0 ? u + 0x30 : u + 0x28);
    ang = *(float *)(u + 0x20);
    n = func_003519F0(to, o);
    if (n != 0) {
        func_001F1910(n);
        func_0034ED90(to, (u8 *)c);
        func_001F1640((u8 *)c, (short int *)(xy));
        p.x = (float)(int)xy[0] * 1000.0f + 500.0f;
        p.z = (float)(int)xy[1] * 1000.0f + 500.0f;
        *(u16 *)(n + 0x40) = a40;
        *(u16 *)(n + 0x46) = a46;
        *(XZ8 *)(n + 0x28) = v;
        *(XZ8 *)(n + 0x30) = v;
        *(float *)(n + 0x20) = wrap_angle_350CE0(ang);
        *(u16 *)(n + 0x44) = c[0];
        *(XZ8 *)(n + 0x38) = *(XZ8 *)&p;
        *(u32 *)(n + 0x84) |= 0x10;
        func_001F1A30(n);
        func_0033D920(u, 0, 0);
        func_001EE3B0(u);
    }
}

/* 0x00350EC0, 0xBC bytes, matching. Now and then (50 of every 1500 counts) a safe base with more than four
 * guards sends one forward. */
void func_00350EC0(u8 *b)
{
    int o;
    u8 *t;

    if ((*g_00669F9C) % 0x5DC >= 0x32)
        return;
    o = func_0034EDB0(b);
    if (o == 3)
        return;
    if (func_0034EE80(b) != 0)
        return;
    if (func_00352780(b, func_0035D5A0(o)) != 0)
        return;
    if ((u32)func_003527A0(b, o) < 5)
        return;
    t = func_00350AE0(b);
    if (t == 0)
        return;
    func_00350CE0(b, t);
}

extern void (*g_00415568[3])(u8 *b);     /* the base steps */
extern int g_0045D758, g_0045D75C, g_0045D760;   /* (small data) main base timers */

int func_00352850(u8 *b, int side);
int func_00352BB0(u8 *b);
u32 func_00352690(u8 *b, int side);

/* 0x00350F80, 0x60 bytes, matching. Whether a side's base `b` (side byte `k` at 0) is threatened. */
int func_00350F80(u8 *b, int k)
{
    u32 o;

    if ((u32)func_0034F3E0(b, k) != 0)
        return 0;
    o = func_0034EDB0(b);
    if (o >= 2)
        return 0;
    return func_00352850(b, o) != 0;
}

/* 0x00350FE0, 0x84 bytes, matching. Event: the enemy reached base `b` (once per 60 counts). */
void func_00350FE0(u8 *b)
{
    if (func_00350F80(b, 0) != 0 && func_00352BB0(b) != 0) {
        if (func_0034F140(b, func_0035D5A0(func_0034EDB0(b))) != 0) {
            func_0035CF20(func_0034ED40(b));
            func_0034F3D0(b, 0, 0x3C);
        }
    }
}

/* 0x00351070, 0xBC bytes, matching. Event: base `b` is outnumbered three to one (or nearly empty). */
void func_00351070(u8 *b)
{
    if (func_00350F80(b, 0) != 0) {
        int o = func_0034EDB0(b);
        u32 mine = func_0034F140(b, o), en = func_0034F140(b, func_0035D5A0(o));

        if (en != 0 && (mine <= 1 || mine * 3 <= en)) {
            func_0035CF70(func_0034ED40(b), o);
            func_0034F3D0(b, 0, 0x3C);
        }
    }
}

/* 0x00351130, 0x134 bytes, matching. Event: now and then (1%) a threatened base calls for one of three
 * kinds of help. */
void func_00351130(u8 *b)
{
    if (func_00350F80(b, 1) != 0 && func_00352BB0(b) != 0 && func_0034EE80(b) == 0 && RANDOM() % 100 == 0) {
        switch (RANDOM() % 5) {
        case 0:
            func_0035CFD0(func_0034ED40(b));
            break;
        case 1:
        case 2:
            func_0035D020(func_0034ED40(b));
            break;
        case 3:
        case 4:
            func_0035D070(func_0034ED40(b));
            break;
        }
        func_0034F3D0(b, 1, 0xFF);
    }
}

/* 0x00351270, 0x98 bytes, matching. Base `b`'s event steps, then its two side bytes count down. */
void func_00351270(u8 *b)
{
    void (*tbl[4])(u8 *);
    u32 k;

#ifdef SW2E_PC
    tbl[0] = g_00415568[0];
    tbl[1] = g_00415568[1];
    tbl[2] = g_00415568[2];
#else
    *(StepFns3 *)tbl = *(StepFns3 *)g_00415568;   /* copied whole */
#endif
    for (k = 0; k < 3; k++)
        tbl[k](b);
    for (k = 0; k < 2; k++)
        func_0034F3F0(b, k);
}

/* Unit `u` heads for map cell `c` unless it already does (inlined). */
static inline void send_to_cell(u8 *u, u16 c)
{
    u16 cc[2];
    u8 xy[2];
    struct { float x, z; } __attribute__((aligned(8))) p;

    cc[0] = *(u16 *)(u + 0x44);
    if (cc[0] == c)
        return;
    cc[0] = c;
    func_001F1640((u8 *)cc, (short int *)(xy));
    p.x = (float)(int)xy[0] * 1000.0f + 500.0f;
    p.z = (float)(int)xy[1] * 1000.0f + 500.0f;
    *(u16 *)(u + 0x44) = cc[0];
    *(XZ8 *)(u + 0x38) = *(XZ8 *)&p;
    *(u32 *)(u + 0x84) |= 0x10;
}

/* 0x00351310, 0x170 bytes, matching. Base `b`'s guards (not moving) go back to it. */
void func_00351310(u8 *b)
{
    int o = func_0034EDB0(b);
    ps2ptr *l;   /* PS2 addresses */
    u16 c[2];
    u32 k;

    if (o == 3)
        return;
    l = (ps2ptr *)func_0033EFD0(o, func_0034ED40(b));
    if (l == 0)
        return;
    func_0034ED90(b, (u8 *)c);
    for (k = 0; k < 0xD; k++, l++) {
        u8 *u = (u8 *)PS2_PTR(*l);
        u32 f;
        int ok;

        if (u == 0)
            continue;
        f = UNIT_FLAGS(u);
        ok = 0;
        if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
            ok = 1;
        if (ok && u[0x7A] != 3) {
            send_to_cell(u, c[0]);
            u[0x7B] = 0;
        }
    }
}

/* send_to_cell and its corner form (offset 0, 0) with the caller's work variables (they share
 * their stack slots). */
static inline void head_cell(u8 *u, u16 c, u16 *cc, u8 *xy, XZ8 *p)
{
    cc[0] = *(u16 *)(u + 0x44);
    if (cc[0] == c)
        return;
    cc[0] = c;
    func_001F1640((u8 *)cc, (short int *)(xy));
    p->x = (float)(int)xy[0] * 1000.0f + 500.0f;
    p->z = (float)(int)xy[1] * 1000.0f + 500.0f;
    *(u16 *)(u + 0x44) = cc[0];
    *(XZ8 *)(u + 0x38) = *p;
    *(u32 *)(u + 0x84) |= 0x10;
}

static inline void head_corner(u8 *u, u16 c, u16 *cc, XZ8 *p)
{
    p->x = 0.0f;
    p->z = 0.0f;
    cc[0] = c;
    *(u16 *)(u + 0x44) = cc[0];
    *(XZ8 *)(u + 0x38) = *p;
    *(u32 *)(u + 0x84) |= 0x10;
}

/* 0x00351480, 0x1E0 bytes, matching. The same for side 1's base with func_0036D310: two guards stay, the
 * others chase player 0. */
void func_00351480(u8 *b)
{
    int o = func_0034EDB0(b);
    ps2ptr *l;   /* PS2 addresses */
    u8 *p;
    u16 c[2], cc[2];
    u8 xy[2];
    XZ8 pos;
    u32 k, m;

    if (o != 1)
        return;
    l = (ps2ptr *)func_0033EFD0(o, func_0034ED40(b));
    if (l == 0)
        return;
    func_0034ED90(b, (u8 *)c);
    p = func_0035DCD0(0);
    m = 0;
    for (k = 0; k < 0xD; k++, l++) {
        u8 *u = (u8 *)PS2_PTR(*l);
        u32 f;
        int ok;

        if (u == 0)
            continue;
        f = UNIT_FLAGS(u);
        ok = 0;
        if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
            ok = 1;
        if (ok && u[0x7A] != 3) {
            if (m < 2) {
                head_cell(u, c[0], cc, xy, &pos);
            } else {
                head_corner(u, *(u16 *)(p + 0x40), cc, &pos);
                PS2_STOREP(u8 *, (u + 0x1C), p);
                *(u32 *)(u + 0x84) |= 0x10;
            }
            u[0x7B] = 0;
            m++;
        }
    }
}

/* 0x00351660, 0x44 bytes, matching. */
void func_00351660(u8 *b)
{
    if (func_0036D310() != 0)
        func_00351480(b);
    else
        func_00351310(b);
}

/* 0x003516B0, 0x18 bytes, matching. Resets the main base timers. */
void func_003516B0(void)
{
    g_0045D760 = 0x5A;
    g_0045D75C = 0x5A;
    g_0045D758 = 0x3C;
}

/* 0x003516D0, 0x98 bytes, matching. Event: side 0's main base nearly empty with enemies on it (after 90
 * counts). */
void func_003516D0(void)
{
    u8 *m = BASE(func_0035F200(0));

    if (func_00352BB0(m) != 0) {
        g_0045D760 = 0;
        return;
    }
    if (++g_0045D760 >= 0x5a && (u32)func_0034F140(m, 0) < 3 && func_0034F140(m, 1) != 0) {
        func_0035D150();
        g_0045D760 = 0;
    }
}

/* 0x00351770, 0x80 bytes, matching. Event: side 0's main base threatened by side 1 (after 90 counts). */
void func_00351770(void)
{
    u8 *m = BASE(func_0035F200(0));

    if (func_00352BB0(m) != 0) {
        g_0045D75C = 0;
        return;
    }
    if (++g_0045D75C >= 0x5a && func_00352240(m, 1) != 0) {
        func_0035D190();
        g_0045D75C = 0;
    }
}

/* 0x003517F0, 0x74 bytes, matching. Event: side 1's main base cut off from side 0 (after 60 counts). */
void func_003517F0(void)
{
    u8 *m = BASE(func_0035F200(1));

    if (++g_0045D758 >= 0x3c && func_00352BB0(m) != 0 && func_0034FFE0(m, 0) == 0) {
        func_0035D1D0();
        g_0045D758 = 0;
    }
}

/* 0x00351870, 0x2C bytes, matching. */
void func_00351870(void)
{
    func_003516D0();
    func_00351770();
    func_003517F0();
}

/* 0x003518A0, 0x68 bytes, matching. Side 1's main base gets a new guard when below five and safe. */
void func_003518A0(void)
{
    u8 *m = BASE(func_0035F200(1));

    if (func_00352690(m, 1) < 5 && func_00352240(m, 0) == 0)
        func_003519F0(m, 1);
}

/* 0x00351910, 0x44 bytes, matching. Base `b`'s frame. */
void func_00351910(u8 *b)
{
    func_00350610(b);
    func_00350900(b);
    func_00350EC0(b);
    func_00351270(b);
    func_00351660(b);
}

/* 0x00351960, 0x80 bytes, matching. One base per count in turn (of 60), the main base events at 0. */
void func_00351960(void)
{
    u32 k = (*g_00669F9C) % 0x3C;

    if (k < 0x14) {
        u8 *b = BASE(k);

        if (func_0034EE50(b) != 0)
            func_00351910(b);
        if (k == 0) {
            func_00351870();
            func_003518A0();
        }
    }
}

/* 0x003519E0, 0xC bytes, matching. The number of bases. */
u32 func_003519E0(void)
{
    return g_0045D2F0[0x5C0];
}

extern int g_006AA5B0[], g_006AA5BC[];   /* per side: the most units, the units (2 each; reached with lui) */
extern int g_005BD738[];                 /* (reached with lui) */
extern int g_005BD730[];

void func_00353850(u32 x0, u32 y0, u32 x1, u32 y1);

/* 0x003519F0, 0x1FC bytes, matching. A new guard unit for side `side` at base `b` (when its group has
 * room): placed, counted, its group's orders cleared; side 1's new units add to the total. */
#pragma push
#pragma opt_propagation off
u8 *func_003519F0(u8 *b, int side)
{
    int k;
    u32 j;
    int gi;
    u8 *s;
    u8 *u;
    int off;
    int m;
    u8 *g;
    u32 n;

    k = func_0034ED40(b);
    s = func_0034AA10(side, k);
    n = 0;

    gi = *(int *)(s + 0x10);
    off = *(int *)(s + 4);
    g = GRP(gi);
    j = 0;
    do {
        if (((int *)g)[j] != 0)
            n++;
    } while (++j < 0xD);
    if (n >= 0xD)
        return 0;
    u = func_0034AC40(side, k);
    if (u == 0)
        return 0;
    func_00347F20((u8 *)PS2_PTR(off), u, func_00348AE0(side, k), 0x10000000);
#ifdef SW2E_PC
    m = ++g_006AA5BC[side];
#else
    m = ++g_006AA5B0[side + 3];   /* = g_006AA5BC[side], one object for MWCC */
#endif
    if (g_006AA5B0[side] < m)
        g_006AA5B0[side] = m;
    func_001BB5C0((unsigned char *)PS2_PTR(off), u, (int *)(g));
    *(int *)(g + 0x34) = 0;
    *(int *)(g + 0x38) = 0;
    *(int *)(g + 0x3C) = 0;
    *(int *)(g + 0x40) = 0;
    g_005BD738[0] = 1;
    *(int *)(g + 0x44) = 0;
    u[0x7F] = func_0033B970((unsigned char **)(g));
    func_001F1A30(u);
    if (side != 0) {
        u32 f = UNIT_FLAGS(u);
        int ok = 0;

        if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
            ok = 1;
        if (ok || (f & 0x40000) == 0)
            (*g_005BD730) += u[0x74] + 1;
    }
    return u;
}
#pragma pop

/* 0x00351BF0, 0x1D4 bytes, matching. Base `b`'s front value (+0x34, -100 side 0 to 100 side 1): fixed for a
 * flagged base, else from the sides holding it and its links. */
void func_00351BF0(u8 *b)
{
    u32 o = func_0034EDB0(b), n, k;
    int c[2], v;

    if (o < 2 && func_0034EE80(b) != 0) {
        if (o == 0)
            func_0034F3A0(b, -100);
        else if (o == 1)
            func_0034F3A0(b, 100);
        return;
    }
    c[0] = 0;
    c[1] = 0;
    if (func_0034EE80(b) == 0 && (o = func_0034EDB0(b)) < 2)
        c[o]++;
    n = func_0034EEF0(b);
    for (k = 0; k < n; k++) {
        u8 *x = func_0034EF60(b, k);

        if (x != 0 && func_0034EE80(x) == 0 && (o = func_0034EDB0(x)) < 2)
            c[o]++;
    }
    if (c[0] == 0 && c[1] == 0)
        v = 0;
    else if (c[0] == 0)
        v = -100;
    else if (c[1] == 0)
        v = 100;
    else
        v = (c[0] - c[1]) * 10;
    v = v > -100 ? v : -100;
    if (v > 100)
        v = 100;
    func_0034F3A0(b, v);
}

/* 0x00351DD0, 0x110 bytes, matching. Whether base `b` reaches a flagged (1) base through its side's bases
 * (`mask`: those seen). */
int func_00351DD0(u8 *b, u32 *mask)
{
    int o;
    u32 n, k;

    if (func_0034EE60(b) != 0)
        return 1;
    *mask |= 1 << func_0034ED40(b);
    o = func_0034EDB0(b);
    n = func_0034EEF0(b);
    for (k = 0; k < n; k++) {
        u32 x = func_0034EF50(b, k);

        if ((*mask & 1 << x) == 0) {
            u8 *l = func_0034EF60(b, k);

            if (o == func_0034EDB0(l) && func_00351DD0(l, mask) != 0)
                return 1;
        }
    }
    return 0;
}

/* 0x00351EE0, 0x20 bytes, matching. */
int func_00351EE0(u8 *b)
{
    u32 m = 0;

    return func_00351DD0(b, &m);
}

/* 0x00351F00, 0x78 bytes, matching. Sets or clears base `b`'s flag 2 (cut off from the flagged bases);
 * whether it changed. */
int func_00351F00(u8 *b)
{
    int r = 0;

    if (func_00351EE0(b) != 0) {
        if (func_0034EE80(b) != 0) {
            func_0034EEC0(b);
            r = 1;
        }
    } else if (func_0034EE80(b) == 0) {
        func_0034EEA0(b);
        r = 1;
    }
    return r;
}

/* 0x00351F80, 0xD4 bytes, matching. Updates the cut-off flags from base `b` on through the bases it
 * changes (all of `b`'s links when `force`). */
void func_00351F80(u8 *b, u32 *mask, int force)
{
    u32 n, k;

    *mask |= 1 << func_0034ED40(b);
    if (func_00351F00(b) == 0 && force == 0)
        return;
    n = func_0034EEF0(b);
    for (k = 0; k < n; k++) {
        u32 x = func_0034EF50(b, k);

        if ((*mask & 1 << x) == 0)
            func_00351F80(BASE(x), mask, 0);
    }
}

/* 0x00352060, 0x9C bytes, matching. After base `b` changed hands: the cut-off flags, front values and the
 * map areas of the bases concerned. */
void func_00352060(u8 *b)
{
    u32 m = 0, k;

    func_00351F80(b, &m, 1);
    for (k = 0; k < 0x14; k++) {
        if ((m & 1 << k) != 0) {
            u8 *x = BASE(k);

            if (x != 0) {
                u8 *r;

                func_00351BF0(x);
                r = func_0034F3C0(x);
                func_00353850(r[0], r[3], r[2], r[1]);
            }
        }
    }
}

/* A nearest-base search (small data 0x0045D748 and 0x0045D750). */
typedef struct {
    int v;                   /* +0 */
    short code;              /* +4 the position searched from */
    short found;             /* +6 the base's position */
} BaseSearch;

extern BaseSearch g_0045D748, g_0045D750;

void func_003538F0(void);

/* 0x00352100, 0xAC bytes, matching. Updates every base's cut-off flag and front value, then the map. */
void func_00352100(void)
{
    u32 k;
    u8 *b;

    for (k = 0; k < 0x14; k++) {
        b = BASE(k);

        if (b != 0 && func_0034EE50(b) != 0)
            func_00351F00(b);
    }
    for (k = 0; k < 0x14; k++) {
        b = BASE(k);

        if (b != 0 && func_0034EE50(b) != 0)
            func_00351BF0(b);
    }
    func_003538F0();
}

/* 0x003521B0, 0x90 bytes, matching. Whether base `b` links to a base of side `side`. */
int func_003521B0(u8 *b, int side)
{
    u32 n = func_0034EEF0(b), k;

    for (k = 0; k < n; k++) {
        if (side == func_0034EDB0(BASE(func_0034EF50(b, k))))
            return 1;
    }
    return 0;
}

/* 0x00352240, 0xAC bytes, matching. Whether it links to a base of side `side` without flag 2. */
int func_00352240(u8 *b, int side)
{
    u32 n = func_0034EEF0(b), k;

    for (k = 0; k < n; k++) {
        u8 *x = BASE(func_0034EF50(b, k));

        if (side == func_0034EDB0(x) && func_0034EE80(x) == 0)
            return 1;
    }
    return 0;
}

/* 0x003522F0, 0x90 bytes, matching. Whether it links to a base not of side `side`. */
int func_003522F0(u8 *b, int side)
{
    u32 n = func_0034EEF0(b), k;

    for (k = 0; k < n; k++) {
        if (side != func_0034EDB0(BASE(func_0034EF50(b, k))))
            return 1;
    }
    return 0;
}

/* 0x00352380, 0xF0 bytes, matching. The base of `map` nearest to `s`'s position (its position into `s`). */
int func_00352380(u8 *map, BaseSearch *s)
{
    u16 bd = 0xFFF, d;
    u32 k;
    u8 *best = 0, *b;
    u16 c[2];

    for (k = 0; k < 0x14; k++) {
        b = map + 0x110 + k * 0x3C;
        if (func_0034EE50(b) != 0) {
            func_0034ED90(b, (u8 *)c);
            s->found = c[0];
            d = func_0018F650(map, s);
            if (d < bd) {
                best = b;
                bd = d;
            }
        }
    }
    if (best != 0) {
        func_0034ED90(best, (u8 *)c);
        s->found = c[0];
        return 1;
    }
    return 0;
}

/* 0x00352470, 0x10C bytes, matching. The same among side `side`'s bases. */
int func_00352470(u8 *map, BaseSearch *s, int side)
{
    u16 bd = 0xFFF, d;
    u32 k;
    u8 *best = 0, *b;
    u16 c[2];

    for (k = 0; k < 0x14; k++) {
        b = map + 0x110 + k * 0x3C;
        if (func_0034EE50(b) != 0 && side == func_0034EDB0(b)) {
            func_0034ED90(b, (u8 *)c);
            s->found = c[0];
            d = func_0018F650(map, s);
            if (d < bd) {
                best = b;
                bd = d;
            }
        }
    }
    if (best != 0) {
        func_0034ED90(best, (u8 *)c);
        s->found = c[0];
        return 1;
    }
    return 0;
}

/* 0x00352580, 0x40 bytes, matching. The position of the base nearest to `code` (0 for none). */
short *func_00352580(short *code, int v)
{
    g_0045D748.code = *(u16 *)code;
    g_0045D748.v = v;
    if (func_00352380(g_0045D2F0, &g_0045D748) != 0)
        return &g_0045D748.found;
    return 0;
}

/* 0x003525C0, 0x48 bytes, matching. The same among side `side`'s bases. */
short *func_003525C0(short *code, int side, int v)
{
    g_0045D750.code = *(u16 *)code;
    g_0045D750.v = v;
    if (func_00352470(g_0045D2F0, &g_0045D750, side) != 0)
        return &g_0045D750.found;
    return 0;
}

/* 0x00352610, 0x34 bytes, matching. The base nearest to `code`. */
u8 *func_00352610(short *code, int v)
{
    short *p = func_00352580(code, v);

    return p == 0 ? 0 : func_0034ECA0((u8 *)p);
}

/* 0x00352650, 0x34 bytes, matching. Side `side`'s base nearest to `code`. */
u8 *func_00352650(short *code, int side, int v)
{
    short *p = func_003525C0(code, side, v);

    return p == 0 ? 0 : func_0034ECA0((u8 *)p);
}

static inline u8 *cell_of(u8 *map, u8 *c)
{
    int x, y;

    if (c == 0 || (x = c[0]) < 0 || x >= 0x20 || (y = c[1]) < 0 || y >= 0x20)
        return 0;
    return PS2_LOADP(u8 *, ((u8 *)PS2_PTR(*(int *)(map + 4)) + (x + y * 0x20) * 4));
}

static inline int func_00352690_eq(u8 *q, u8 *c)
{
    return *(u16 *)c == *(u16 *)(q + 0x40);
}

/* 0x00352690, 0xEC bytes, matching. Side `side`'s units in base `b`'s map cell (side 0 with the players
 * standing on it). */
u32 func_00352690(u8 *b, int side)
{
    u8 c[2], *cell;
    u32 n;
    int p;

    func_0034ED90(b, c);
    cell = cell_of(g_0045D2F0, c);
#ifdef SW2E_PC
    n = cell[(side & 0xFF) + 8];
#else
    n = *(u8 *)((int)cell + (side & 0xFF) + 8);
#endif
    if (side == 0) {
        for (p = 0; p < 2; p++) {
            if (*(int *)(g_00669D60 + p * 0x48 + 0xA0) != 0 && func_00352690_eq(func_0035DCD0(p), c))
                n++;
        }
    }
    return n;
}

/* 0x00352780, 0x20 bytes, matching. Whether side `side` has units in base `b`'s cell. */
int func_00352780(u8 *b, int side)
{
    return func_00352690(b, side) != 0;
}

/* 0x003527A0, 0xB0 bytes, matching. Side `side`'s active guards at base `b`. */
u32 func_003527A0(u8 *b, int side)
{
    u32 j;
    u32 n;
    int k;

    k = func_0034ED40(b);
    n = 0;

    for (j = 0; j < 5; j++) {
        u8 *u = func_0034AA90(side, k, j);

        if (u != 0 && (UNIT_FLAGS(u) & 1) != 0) {
            int ok = (UNIT_FLAGS(u) & 1) != 0 && !(UNIT_FLAGS(u) & 0x8C40002);

            if (ok)
                n++;
        }
    }
    return n;
}

/* 0x00352850, 0xDC bytes, matching. A unit of side `side`'s group at base `b` standing on it (0 for none). */
int func_00352850(u8 *b, int side)
{
    u32 j;
    u8 *u;
    ps2ptr *l = (ps2ptr *)func_0033EFD0(side, func_0034ED40(b));   /* PS2 addresses */

    for (j = 0; j < 0xD; j++, l++) {
        u = (u8 *)PS2_PTR(*l);

        if (u != 0 && (UNIT_FLAGS(u) & 1) != 0) {
            int ok = (UNIT_FLAGS(u) & 1) != 0 && !(UNIT_FLAGS(u) & 0x8C40002);

            if (ok && func_0034A660(u, b) != 0 && (u32)side == u[0x79])
                return (int)PS2_ADDR(u);
        }
    }
    return 0;
}

/* 0x00352930, 0x5C bytes, matching. The map distance between bases `a` and `b`. */
u32 func_00352930(u8 *a, u8 *b)
{
    u8 ca[4], cb[4];

    if (a == 0 || b == 0)
        return 0;
    func_0034ED90(a, ca);
    func_0034ED90(b, cb);
    return func_0018F6F0((short unsigned int *)(ca), (short unsigned int *)(cb), 0);
}

/* 0x00352990, 0x16C bytes, matching. The fewest links from base `from` to base `to` (through bases of side
 * `own` and not of side `not`, each when below 2); -1 when unreachable. */
u32 func_00352990(u32 from, u32 to, u32 depth, u32 mask, u32 own, u32 not)
{
    u8 *b;
    u32 best, n, k;

    if (from == to)
        return depth;
    mask |= 1 << from;
    b = BASE(from);
    best = 0xFFFFFFFF;
    n = func_0034EEF0(b);
    for (k = 0; k < n; k++) {
        u32 x = func_0034EF50(b, k);

        if ((mask & 1 << x) != 0)
            continue;
        if (x != to) {
            u8 *l = BASE(x);

            if (own < 2 && own != (u32)func_0034EDB0(l))
                continue;
            if (not < 2 && not == (u32)func_0034EDB0(l))
                continue;
        }
        {
            u32 d = func_00352990(x, to, depth + 1, mask, own, not);

            best = d < best ? d : best;
        }
    }
    return best;
}

/* 0x00352B00, 0x4C bytes, matching. The fewest links between bases `a` and `b`. */
u32 func_00352B00(u8 *a, int b)
{
    return func_00352990(func_0034ED40(a), func_0034ED40((u8 *)PS2_PTR(b)), 0, 0, 3, 3);
}

/* 0x00352B50, 0x60 bytes, matching. Whether player `p` (in play) is at base `b`. */
int func_00352B50(u8 *b, int p)
{
    if (*(int *)(g_00669D60 + p * 0x48 + 0xA0) != 0)
        return func_0033CB60(func_0035DD10(p), PS2_ADDR(b));
    return 0;
}

/* 0x00352BB0, 0x64 bytes, matching. Whether a player is at base `b`. */
int func_00352BB0(u8 *b)
{
    int p;

    for (p = 0; p < 2; p++) {
        if (func_00352B50(b, p))
            return 1;
    }
    return 0;
}

/* 0x00352C20, 0x20 bytes, matching. Whether there is a base at position `code`. */
int func_00352C20(u8 *code)
{
    return func_0034ECA0(code) != 0;
}

/* 0x00352C40, 0x5C bytes, matching. Whether map cell `cell` (in sub-cells) has a base. */
int func_00352C40(u8 *cell)
{
    u8 c[2];

    c[0] = cell[0] / 5;
    c[1] = cell[1] / 5;
    return func_00352C20(c);
}

/* 0x00352CA0, 0x6C bytes, matching. Whether sub-cell `cell` is a base's centre. */
int func_00352CA0(u8 *cell)
{
    if (func_00352C40(cell) != 0)
        return cell[0] % 5 == 2 && cell[1] % 5 == 2;
    return 0;
}

extern int g_0045D068[2];                /* (small data) the front value of each side's cells */

/* A map cell's record (0x00 bytes of data, then +0x80: bases count, four bases, front value). */
#define CELL_AT(map, x, y) PS2_LOADP(u8 *, ((u8 *)PS2_PTR(*(int *)((map) + 4)) + ((x) + (y) * 0x20) * 4))   /* a grid of 4-byte addresses */

/* 0x00352D10, 0x7C bytes, matching. Base `b`'s centre on the map. */
void func_00352D10(u8 *b, float *out)
{
    u8 c[2];

    func_0034ED90(b, c);
    out[0] = (float)(int)c[0] * 5000.0f + 2500.0f;
    out[1] = (float)(int)c[1] * 5000.0f + 2500.0f;
}

/* 0x00352D90, 0x80 bytes, matching. Whether base `b` links to base `l`. */
int func_00352D90(u8 *b, u8 *l)
{
    u32 n = func_0034EEF0(b), k;

    for (k = 0; k < n; k++) {
        if (func_0034EF60(b, k) == l)
            return 1;
    }
    return 0;
}

/* 0x00352E10, 0xE0 bytes, matching. The bases passing `test` (with `a`, `b`) into `out`, at most `max`. */
u32 func_00352E10(u32 *out, u32 max, int (*test)(u8 *, int, int), int a, int b)
{
    u32 k, n = 0;

    for (k = 0; k < 0x14; k++) {
        u8 *x;

        if (n >= max)
            break;
        x = BASE(k);
        if (func_0034EE50(x) != 0 && (test == 0 || test(x, a, b) != 0)) {
            *out++ = k;
            n++;
        }
    }
    return n;
}

/* 0x00352EF0, 0x30 bytes, matching. */
int func_00352EF0(u8 *b, u8 *g)
{
    return func_00347800((unsigned char **)(g), func_0034ED40(b));
}

/* 0x00352F20, 0x30 bytes, matching. The bases group `g` can go to. */
u32 func_00352F20(u8 *g, u32 *out, u32 max)
{
    return func_00352E10(out, max, (int (*)(u8 *, int, int))func_00352EF0, (int)PS2_ADDR(g), 0);
}

/* 0x00352F50, 0x30 bytes, matching. */
int func_00352F50(u8 *b, u8 *g)
{
    return func_00347840((unsigned char **)(g), func_0034ED40(b));
}

/* 0x00352F80, 0x30 bytes, matching. The bases group `g` can hold. */
u32 func_00352F80(u8 *g, u32 *out, u32 max)
{
    return func_00352E10(out, max, (int (*)(u8 *, int, int))func_00352F50, (int)PS2_ADDR(g), 0);
}

/* 0x00352FB0, 0x2C bytes, matching. */
int func_00352FB0(u8 *b, int side)
{
    return side == func_0034EDB0(b);
}

/* 0x00352FE0, 0x30 bytes, matching. Side `side`'s bases. */
u32 func_00352FE0(int side, u32 *out, u32 max)
{
    return func_00352E10(out, max, (int (*)(u8 *, int, int))func_00352FB0, side, 0);
}

/* 0x00353010, 0x50 bytes, matching. Whether base `b` is a front base of side `side`. */
int func_00353010(u8 *b, int side)
{
    if (side != func_0034EDB0(b))
        return 0;
    return func_003522F0(b, side) != 0;
}

/* 0x00353060, 0x30 bytes, matching. Side `side`'s front bases. */
u32 func_00353060(int side, u32 *out, u32 max)
{
    return func_00352E10(out, max, (int (*)(u8 *, int, int))func_00353010, side, 0);
}

/* 0x00353090, 0xA0 bytes, matching. The bases at func_003DCF00 distance `d` from `x`, into list `l`. */
void func_00353090(int x, int d, void *l)
{
    u32 k;

    func_00365230(l);
    for (k = 0; k < 0x14; k++) {
        u8 *b = BASE(k);

        if (func_0034EE50(b) != 0 && d == func_003DCF00(x, PS2_ADDR(b)))
            func_00364E40(l, k);
    }
}

/* 0x00353130, 0xB4 bytes, matching. All bases into list `l` sorted by func_003DCF00 distance from `x`. */
void func_00353130(int x, void *l)
{
    u8 tmp[16], buf[80];
    u32 k;

#ifdef SW2E_PC
    func_003653F0(tmp, (int *)(buf), 0x14);
    func_00365230(tmp);
    func_00365230(l);
    for (k = 0; k < 0x14; k++) {
        u8 *b = BASE(k);

        if (func_0034EE50(b) != 0)
            func_00364F00(l, func_00364E70(tmp, func_003DCF00(x, PS2_ADDR(b))), k);
    }
#else
    func_003653F0(tmp, (int *)buf, 0x14);
    func_00365230(tmp);
    func_00365230((void *)l);
    for (k = 0; k < 0x14; k++) {
        u8 *b = BASE(k);

        if (func_0034EE50(b) != 0)
            func_00364F00((void *)l, func_00364E70(tmp, func_003DCF00(x, (int)b)), k);
    }
#endif
}

/* 0x003531F0, 0x88 bytes, matching. Side `side`'s number of bases. */
int func_003531F0(int side)
{
    int n = 0;
    u32 k;

    for (k = 0; k < 0x14; k++) {
        u8 *b = BASE(k);

        if (func_0034EE50(b) != 0 && side == func_0034EDB0(b))
            n++;
    }
    return n;
}

/* 0x00353280, 0xAC bytes, matching. The base unit `u` stands at. */
u8 *func_00353280(u8 *u)
{
    float v[4], xy[2];
    u8 c[2];

    if (u == 0)
        return 0;
    v[0] = *(float *)(u + 0x30);
    v[1] = *(float *)(u + 0x34);
    v[2] = *(float *)(u + 0x38);
    v[3] = *(float *)(u + 0x3C);
    func_00191200(xy, v);
    c[0] = (int)xy[0] / 5000;
    c[1] = (int)xy[1] / 5000;
    return func_0034ECA0(c);
}

/* 0x00353330, 0x60 bytes, matching. Map cell `cell`'s base data (+0x80). */
static u8 *func_00353330(u8 *cell)
{
    u8 *map = g_0045D2F0;
    int x, y;

    u8 *p;

    if (cell == 0 || (x = cell[0]) < 0 || x >= 0x20 || (y = cell[1]) < 0 || y >= 0x20)
        p = 0;
    else
        p = CELL_AT(map, x, y);
    return p + 0x80;
}

/* 0x00353390, 0x20 bytes, matching. How many bases cell `cell` belongs to. */
u32 func_00353390(u8 *cell)
{
    return *func_00353330(cell);
}

/* 0x003533B0, 0x44 bytes, matching. Its base `k` (0-3). */
u32 func_003533B0(u8 *cell, u32 k)
{
    if (cell == 0 || k >= 4)
        return 0;
    return func_00353330(cell)[k + 1];
}

/* 0x00353400, 0x24 bytes, matching. */
u8 *func_00353400(u8 *cell, u32 k)
{
    return BASE(func_003533B0(cell, k));
}

/* 0x00353430, 0x24 bytes, matching. Sets cell `cell`'s front value. */
void func_00353430(u8 *cell, int v)
{
    short s = v;

    *(short *)(func_00353330(cell) + 6) = s;
}

/* 0x00353460, 0x20 bytes, matching. Cell `cell`'s front value. */
int func_00353460(u8 *cell)
{
    return *(short *)(func_00353330(cell) + 6);
}

static inline u8 *cell_data(u8 *map, u8 *c)
{
    int x, y;
    u8 *p;

    if (c == 0 || (x = c[0]) < 0 || x >= 0x20 || (y = c[1]) < 0 || y >= 0x20)
        p = 0;
    else
        p = CELL_AT(map, x, y);
    return p + 0x80;
}

/* 0x00353480, 0x128 bytes, matching. Clears the base data of `map`'s 25x25 cells. */
void func_00353480(u8 *map)
{
    int x, y;
    u8 c[2];

    for (y = 0; y < 0x19; y++) {
        for (x = 0; x < 0x19; x++) {
            c[0] = x;
            c[1] = y;
            if (cell_of(map, c) != 0) {
                u8 *q = cell_data(map, c);

                if (q != 0) {
                    q[0] = 0;
                    q[1] = 0x14;
                    q[2] = 0x14;
                    q[3] = 0x14;
                    q[4] = 0x14;
                    *(short *)(q + 6) = 0;
                }
            }
        }
    }
}

/* 0x003535B0, 0x1C bytes, matching. */
void func_003535B0(u8 *map)
{
    func_00353480(map);
}

/* 0x003535D0, 0x184 bytes, matching. Gives each map cell its nearest bases (up to four at the same
 * distance). */
void func_003535D0(void)
{
    int x, y;

    for (y = 0; y < 0x20; y++) {
        for (x = 0; x < 0x20; x++) {
            u8 c[2], *q;
            int best;
            u32 k;

            c[0] = x;
            c[1] = y;
            if (func_00190480(c) == 0 || (q = func_00353330(c)) == 0)
                continue;
            best = 0;
            for (k = 0; k < 0x14; k++) {
                u8 *b = BASE(k), bc[4];
                int d;
                int w;

                if (b == 0 || func_0034EE50(b) == 0)
                    continue;
                func_0034ED90(b, bc);
                d = func_0018F6F0((short unsigned int *)(c), (short unsigned int *)(bc), 0) & 0xFFFF;
                d = d > 1 ? d : 1;
                w = 0x10000 / (d * d);
                if (best < w) {
                    q[1] = 0x14;
                    q[2] = 0x14;
                    q[3] = 0x14;
                    q[4] = 0x14;
                    q[1] = k;
                    q[0] = 1;
                    best = w;
                } else if (w == best && q[0] < 4) {
                    q[q[0] + 1] = k;
                    q[0]++;
                }
            }
        }
    }
}

/* 0x00353760, 0xE8 bytes, matching. Cell `cell`'s front value: the average of its bases' (-100 to 100). */
void func_00353760(u8 *cell)
{
    int s, v;
    u32 n, k;

    if (cell != 0 && func_00190480(cell) != 0) {
        s = 0;
        n = func_00353390(cell);
        for (k = 0; k < n; k++) {
            u8 *b = func_00353400(cell, k);

            if (b != 0)
                s += func_0034F3B0(b);
        }
        if (n != 0)
            v = s / (int)n;
        else
            v = 0;
        v = -100 < v ? v : -100;
        v = v > 100 ? 100 : v;
        func_00353430(cell, v);
        func_0020FF60(cell);
    }
}

/* 0x00353850, 0xA0 bytes, matching. Updates the front values of the cells in a rectangle. */
void func_00353850(u32 x0, u32 y0, u32 x1, u32 y1)
{
    u32 x, y;

    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            u8 c[2];

            c[0] = x;
            c[1] = y;
            if (func_00190480(c) != 0)
                func_00353760(c);
        }
    }
}

/* 0x003538F0, 0x28 bytes, matching. The same for the whole map. */
void func_003538F0(void)
{
    func_00353850(0, 0, 0x19, 0x19);
}

typedef struct { int v[2]; } Int2;

/* 0x00353920, 0x64 bytes, matching. Whether cell `cell` is fully side `side`'s. */
int func_00353920(u8 *cell, u32 side)
{
    Int2 t;

    t = *(Int2 *)g_0045D068;
    if (cell == 0 || side >= 2)
        return 0;
    return t.v[side] == func_00353460(cell);
}

/* 0x00353990, 0x40 bytes, matching. Whether cell `cell` is contested. */
int func_00353990(u8 *cell)
{
    int v = func_00353460(cell);

    if (v > -100 && v < 100)
        return 1;
    return 0;
}

/* 0x003539D0, 0x38 bytes, matching. Cell `cell`'s front value from side `side`'s view. */
int func_003539D0(u8 *cell, int side)
{
    return (side == 0 ? 1 : -1) * func_00353460(cell);
}

/* A unit placement record (0x20 bytes; 0x46 of them after a 0x10-byte header). */
typedef struct {
    u16 id;                  /* +0x00 unit kind (0x1AD = none) */
    u16 x, y;                /* +0x02 position / 100 */
    u16 hp;                  /* +0x06 */
    u16 a8;                  /* +0x08 */
    u16 aA;                  /* +0x0A */
    u8 c, d, e, f;           /* +0x0C */
    u8 b10, b11, b12, b13;   /* +0x10 */
    u16 officer;             /* +0x14 (0x1AD = none) */
    u8 side;                 /* +0x16 */
    u8 b17, b18;             /* +0x17 */
    u8 unknown_19[7];
} Spawn;

#ifdef SW2E_PC
extern ps2ptr g_0045D764_a;                   /* (small data) the placement records */
#define g_0045D764 ((u8 *)PS2_PTR(g_0045D764_a))
#define g_0045D764_SET(v) (g_0045D764_a = PS2_ADDR(v))
#else
extern u8 *g_0045D764;
#define g_0045D764_a (*(ps2ptr *)&g_0045D764)
#define g_0045D764_SET(v) (g_0045D764 = (v))
#endif
#ifdef SW2E_PC
extern u8 *g_005BA7C4[2];                /* their header and first record */
#else
extern u8 *g_005BA7C4[];                 /* (reached with lui) */
#endif
extern u32 g_006AA570[];

/* 0x00353A10, 0x3C bytes, matching. Unit `u`'s cell front value from its side's view (0 when unused). */
int func_00353A10(u8 *u)
{
    if (u == 0 || (UNIT_FLAGS(u) & 1) == 0)
        return 0;
    return func_003539D0(u + 0x40, u[0x79]);
}

/* 0x00353A50, 0x48 bytes, matching. Cell `cell`'s front kind (0 side 1's, 1 side 0's, 3 contested). */
int func_00353A50(u8 *cell)
{
    int v = func_00353460(cell);

    if (v > 0x1E)
        return 0;
    if (v < -0x1E)
        return 1;
    return 3;
}

/* 0x00353AA0, 0x8 bytes, matching. The placement records' header. */
static u8 *func_00353AA0(void)
{
    return g_0045D764;
}

/* 0x00353AB0, 0x14 bytes, matching. Placement record `k`. */
static Spawn *func_00353AB0(int k)
{
#ifdef SW2E_PC
    return (Spawn *)(g_0045D764 + 0x10) + k;
#else
    return (Spawn *)((int)g_0045D764 + 0x10 + k * 0x20);
#endif
}

/* 0x00353AD0, 0x80 bytes, matching. Clears placement record `r`. */
static void func_00353AD0(Spawn *r)
{
    if (r == 0)
        return;
    r->id = 0x252;
    r->x = 0;
    r->y = 0;
    r->hp = 0;
    r->a8 = 0x1D;
    r->aA = 0x17;
    r->c = 7;
    r->d = 6;
    r->e = 8;
    r->f = 0;
    r->b10 = 0x14;
    r->b11 = 6;
    r->b12 = 0;
    r->b13 = 0;
    r->officer = 0x1AD;
    r->side = 3;
    r->b17 = 0;
    r->b18 = 1;
}

/* 0x00353B50, 0x1C bytes, matching. */
static int func_00353B50(int side)
{
    return side == 0 ? 0xE : 0xF;
}

/* 0x00353B70, 0x8C bytes, matching. Allocates and clears the placement records. */
void func_00353B70(void)
{
    u32 k;

    if (g_0045D764 != 0)
        return;
    g_0045D764_SET(func_00102DB0(0x10, 0x8D0));
    func_00118850(g_0045D764, 0x8D0);
    {
        int *h = (int *)func_00353AA0();

        *h = 0x46;
    }
    for (k = 0; k < 0x46; k++)
        func_00353AD0(func_00353AB0(k));
#ifdef SW2E_PC
    g_005BA7C4[0] = func_00353AA0();
    g_005BA7C4[1] = (u8 *)func_00353AB0(0);
#else
    {
        u8 **t = (void *)g_005BA7C4;

        t[0] = func_00353AA0();
        t[1] = (u8 *)func_00353AB0(0);
    }
#endif
}

/* Fills placement record `r` at base `b`'s centre. */
static inline void place_at(Spawn *r, u8 *b, u16 id, u16 hp, int side)
{
    float xy[2];

    func_00352D10(b, xy);
    r->id = id;
    r->x = (short)(int)(xy[0] / 100.0f);
    r->y = (short)(int)(xy[1] / 100.0f);
    r->hp = hp;
    r->a8 = func_00353B50(side);
    r->aA = 0x17;
}

/* Fills placement record `r` at the centre `xy` (func_00352D10). */
static inline void place_xy(Spawn *r, float *xy, u16 id, u16 hp, int side)
{
    r->id = id;
    r->x = (int)(xy[0] / 100.0f);
    r->y = (int)(xy[1] / 100.0f);
    r->hp = hp;
    r->a8 = func_00353B50(side);
    r->aA = 0x17;
}

static inline int front_kind(int kind)
{
    return kind >= 0 && kind < 2;
}

/* 0x00353C00, 0x330 bytes, matching. Places the two sides' eight officers: at their set base, else the
 * leader at the main base and the others at one of their side's bases (with func_0036D310 the
 * front bases for kinds 0-1). */
static inline int pick_base(u32 s, u32 k, int kind, int nf, int *front, int n, int *own)
{
    int b = func_0035EB10(func_00362570(), s, k);

    if (b == -1) {
        if (kind >= 0 && kind < 2 && nf != 0)
            return front[nf != 0 ? RANDOM() % nf : 0];
        if (k == 0)
            return func_0035F200(s);
        return own[n != 0 ? RANDOM() % n : 0];
    }
    return b;
}
void func_00353C00(void)
{
    int b;
    Spawn *r;
    int n;
    int id;
    int kind;
    u32 s;
    int f;
    u32 k;
    int nf;
    int own[20], front[20];
    float xy[2];

    for (s = 0; s < 2; s++) {
        n = func_00352FE0(s, (u32 *)own, 0x14);
        nf = func_00353060(func_0036D310() != 0 ? func_0035D5A0(s) : s, (u32 *)front, 0x14);
        for (k = 0; k < 8; k++) {
            r = func_00353AB0(func_0034A8D0(k + s * 8));
            id = func_00362160(s, k);
            if (id == 0x252)
                continue;
            kind = func_00363690(s, k);
            b = pick_base(s, k, kind, nf, front, n, own);
            func_00352D10(BASE(b), xy);
            if (kind != 2)
                id = kind + 0x24E;
            f = 5;
            if (func_003637D0(s, k) != 0)
                f = 2;
            place_xy(r, xy, id, 500, s);
            r->c = k == 0 ? 0 : 2;
            r->d = 0;
            r->e = 2;
            r->f = f;
            r->b10 = 0;
            r->b11 = 0;
            r->b12 = (func_00363800(s, k) != 0) ^ 1;
            r->b13 = k == 0 && !front_kind(kind);
            r->officer = 0x1AD;
            r->side = s;
            r->b17 = 0;
            r->b18 = 0;
        }
    }
}

/* 0x00353F30, 0x144 bytes, matching. Places two guard records per side at each base. */
void func_00353F30(void)
{
    u32 k, s;

    for (k = 0; k < 0x14; k++) {
        u8 *b = BASE(k);

        if (func_0034EE50(b) == 0)
            continue;
        func_0034EDB0(b);
        for (s = 0; s < 2; s++) {
            Spawn *r = func_00353AB0(func_0034A8E0(s, k));

            place_at(r, b, 0x1E2, 500, s);
            r->c = 5;
            r->d = 5;
            r->e = 2;
            r->f = 5;
            r->b10 = 0;
            r->b11 = 4;
            r->b12 = 0;
            r->b13 = 0;
            r->officer = 0x1AD;
            r->side = s;
            r->b17 = 0;
            r->b18 = 0;
        }
    }
}

/* Fills the standard soldier record (kind 0x1E1, `d`, `f`). */
static inline void soldier(Spawn *r, int d, int f, int side)
{
    r->c = 5;
    r->d = d;
    r->e = 2;
    r->f = f;
    r->b10 = 0;
    r->b11 = 0;
    r->b12 = 0;
    r->b13 = 0;
    r->officer = 0x1AD;
    r->side = side;
    r->b17 = 0;
    r->b18 = 0;
}

/* 0x00354080, 0x12C bytes, matching. Two weak soldier records (records 0x38-0x39) at base 0. */
#pragma push
#pragma opt_loop_invariants off
void func_00354080(void)
{
    u8 *b = BASE(0);
    u32 s;
    float x, y;
    u8 c[2];

    if (b == 0)
        return;
    func_0034ED90(b, c);
    x = (float)(int)c[0] * 5000.0f + 2500.0f;
    y = (float)(int)c[1] * 5000.0f + 2500.0f;
    x = x / 100.0f;
    y = y / 100.0f;
    for (s = 0; s < 2; s++) {
        Spawn *r = func_00353AB0(s + 0x38);

        r->id = 0x1E1;
        r->x = (int)x;
        r->y = (int)y;
        r->hp = 1;
        r->a8 = func_00353B50(s);
        r->aA = 0x17;
        soldier(r, 4, 0, s);
    }
}
#pragma pop

/* A new placement record `k` at base `b`'s centre (the centre is read first). */
static inline Spawn *place_new(int k, u8 *b, u16 id, u16 hp, int side)
{
    float xy[2];
    Spawn *r;

    func_00352D10(b, xy);
    r = func_00353AB0(k);
    r->id = id;
    r->x = (int)(xy[0] / 100.0f);
    r->y = (int)(xy[1] / 100.0f);
    r->hp = hp;
    r->a8 = func_00353B50(side);
    r->aA = 0x17;
    return r;
}

/* 0x003541B0, 0x100 bytes, matching. A soldier record per side at its main base (records 0x3A-0x3B). */
void func_003541B0(void)
{
    u32 s;

    for (s = 0; s < 2; s++) {
        u8 *b = BASE(func_0035F200(s));

        if (b != 0) {
            Spawn *r = place_new(s + 0x3A, b, 0x1E1, 500, s);

            soldier(r, 0, 10, s);
        }
    }
}

/* 0x003542B0, 0x11C bytes, matching. Two more per side (records 0x3C-0x3F). */
void func_003542B0(void)
{
    u32 s, j;

    for (s = 0; s < 2; s++) {
        u8 *b = BASE(func_0035F200(s));
        float xy[2];

        if (b == 0)
            continue;
        func_00352D10(b, xy);
        for (j = 0; j < 2; j++) {
            Spawn *r = func_00353AB0(j + (0x3C + s * 2));

            place_xy(r, xy, 0x1E1, 500, s);
            soldier(r, 0, 10, s);
        }
    }
}

/* 0x003543D0, 0x11C bytes, matching. Three more per side (records 0x40-0x45). */
void func_003543D0(void)
{
    u32 s, j;

    for (s = 0; s < 2; s++) {
        u8 *b = BASE(func_0035F200(s));
        float xy[2];

        if (b == 0)
            continue;
        func_00352D10(b, xy);
        for (j = 0; j < 3; j++) {
            Spawn *r = func_00353AB0(j + (0x40 + s * 3));

            place_xy(r, xy, 0x1E1, 500, s);
            soldier(r, 0, 10, s);
        }
    }
}

/* 0x003544F0, 0x10 bytes, matching. */
void func_003544F0(void)
{
    (*g_006AA570) = 0x1AC;
}

/* 0x00354500, 0x54 bytes, matching. Builds all placement records. */
void func_00354500(void)
{
    func_003544F0();
    func_00353B70();
    func_00353C00();
    func_00353F30();
    func_00354080();
    func_003541B0();
    func_003542B0();
    func_003543D0();
}

/* 0x00354560, 0x20 bytes, matching. Frees them. */
void func_00354560(void)
{
    func_00102EC0(g_0045D764);
    g_0045D764_SET(0);
}

/* 0x00354580, 0x78 bytes, matching. A side 1 unit adds to the total. */
void func_00354580(u8 *u)
{
    if (u[0x79] != 0) {
        int ok = (UNIT_FLAGS(u) & 1) != 0 && !(UNIT_FLAGS(u) & 0x8C40002);

        if (ok || (UNIT_FLAGS(u) & 0x40000) == 0)
            (*g_005BD730) += u[0x74] + 1;
    }
}

/* 0x00354600, 0x1C bytes, matching. */
void func_00354600(u8 *u)
{
    func_00354580(u);
}

/* Placement record `k` (through the pointer kept at 0x005BA7C8). */
#define SPAWN(k) ((Spawn *)g_005BA7C4[1] + (k))

extern u8 *g_006AA580[6];                /* the units placed with an officer */
extern int g_006AA598[];                 /* their number (reached with lui) */
extern u8 g_004155E0[16], g_004155F0[50];  /* cells kept free on maps 6 and 0x13 */
extern int g_00415580[15], g_004155C0[7];  /* the reserve actions (two kinds of battle) */

u32 func_003555C0(Spawn *r, int id, int officer);
void func_00355510(void);

/* 0x00354620, 0xA0 bytes, matching. Places officer `u` of record `r` (player `p`: 0, 1, else none). */
void func_00354620(Spawn *r, u8 *u, u8 *g, int p, u32 act)
{
    u32 f = 8;

    if (p == 0)
        f |= 0x10;
    else if (p == 1)
        f |= 0x20;
    if ((g_00669F60[0] & 0x10) != 0)
        f |= 0x40;
    func_00347F20((u8 *)r, u, act, f);
    u[0x7D] = 0;
    func_001BB5C0((unsigned char *)PS2_PTR((int)PS2_ADDR(r)), u, (int *)(g));
    func_001F1A30(u);
}

/* 0x003546C0, 0xA0 bytes, matching. Places the leading unit `u` of record `r` (flag 0x40000 when `hidden`). */
void func_003546C0(Spawn *r, u8 *u, u8 *g, int hidden, u32 act)
{
    u32 f = func_003555C0(r, 0x252, 1);

    if (hidden != 0)
        f |= 0x40000;
    func_00347F20((u8 *)r, u, act, f);
    func_001BB5C0((unsigned char *)PS2_PTR((int)PS2_ADDR(r)), u, (int *)(g));
    func_001F1A30(u);
    func_00354580(u);
}

/* 0x00354760, 0x228 bytes, matching. Places `n` soldier units from `u` on around record `r`'s position
 * (into group `g` when given); the position is then clamped and the count kept. */
void func_00354760(Spawn *r, u8 *lead, u8 *u, u32 n, u8 *g, int hidden, u32 act)
{
    int side = r->side;
    u32 f = func_003555C0(r, 0x252, 0), k;
    short x, y;
    int m;

    (void)lead;
    if (hidden != 0)
        f |= 0x40000;
    y = r->y;
    x = r->x;
    for (k = 0; k < n; k++) {
        if (func_0019A800((unsigned char *)((short *)r), k, x, y) == 0) {
            func_0032E7B0();
            continue;
        }
        func_00347F20((u8 *)r, u, act, f);
        m = ++*(int *)(g_00693970 + side * 4 + 0x16C4C);   /* g_006AA5BC[side] */
        if (*(int *)(g_00693970 + side * 4 + 0x16C40) < m)
            *(int *)(g_00693970 + side * 4 + 0x16C40) = m;
        if (g != 0)
            func_001BB5C0((unsigned char *)PS2_PTR((int)PS2_ADDR(r)), u, (int *)(g));
        func_001F1A30(u);
        func_00354580(u);
        u += 0x88;   /* only for a placed unit */
    }
    r->x = (x > 0x63F ? 0x63F : x) > 0 ? (x > 0x63F ? 0x63F : x) : 0;
    r->y = (y > 0x63F ? 0x63F : y) > 0 ? (y > 0x63F ? 0x63F : y) : 0;
    r->f = n;
}

/* Whether placement record `r` is done (+0x18). */
static inline int spawn_done(Spawn *r)
{
    return r->b18 != 0;
}

/* 0x00354990, 0x188 bytes, matching. Places the two sides' officers (the players' with their flags). */
void func_00354990(void)
{
    u32 s, k;
#ifndef SW2E_PC
    u8 **t = g_005BA7C4;   /* the base kept in a register */
#endif

    for (s = 0; s < 2; s++) {
        for (k = 0; k < 8; k++) {
            int i = k + s * 8, p;
#ifdef SW2E_PC
            Spawn *r = SPAWN(i);
#else
            Spawn *r = (Spawn *)t[1] + i;
#endif
            u8 *u, *g;
            u32 gi;

            if (r == 0 || (r->b18 ? 1 : 0) != 0)
                continue;
            u = UNIT(func_0034A8D0(i));
            gi = func_0033EF10(i);
            g = g_00693970 + gi * 0x68 + 0xE3E8;
            for (p = 0; p < 2; p++) {
                if (gi == (func_0035DCB0(p) & 0xFFFF))
                    break;
            }
            if (p >= 0 && p < 2)
                func_00354620(r, u, g, p, k);
            else
                func_003546C0(r, u, g, 0, k);
        }
    }
}

/* 0x00354B20, 0x148 bytes, matching. Without func_0036D310: the officers' soldiers. */
void func_00354B20(void)
{
    u32 s, k;
#ifndef SW2E_PC
    u8 **t;
#endif

    if (func_0036D310() != 0)
        return;
#ifndef SW2E_PC
    t = g_005BA7C4;   /* the base kept on the stack */
#endif
    for (s = 0; s < 2; s++) {
        for (k = 0; k < 8; k++) {
            u32 j;
            int i = k + s * 8;
#ifdef SW2E_PC
            Spawn *r = SPAWN(i);
#else
            Spawn *r = (Spawn *)t[1] + i;
#endif
            u8 *lead;
            u32 n;
            u8 *u;
            u8 **g;

            if (r == 0 || (r->b18 ? 1 : 0) != 0)
                continue;
            g = (u8 **)func_0033EF80(i);
            if ((((u32 *)g)[0x19] & 1) == 0)
                continue;
            lead = PS2_LOADP(u8 *, (u8 *)(g) + (0) * 4);
            u = func_0034AA50(i, 0);
            n = r->f;
            for (j = 0; j < n; j++, u += 0x88)
                func_00354760(r, lead, u, 1, (u8 *)g, 0, func_003489E0((u8 *)PS2_PTR(s), k));
        }
    }
}

/* 0x00354C70, 0x1B8 bytes, matching. Places each base's guards (both sides), with soldiers for the base's
 * owner. */
void func_00354C70(void)
{
    u32 k, s;
#ifndef SW2E_PC
    u8 **t = g_005BA7C4;   /* the base kept on the stack */
#endif

    for (k = 0; k < 0x14; k++) {
        u8 *b = BASE(k);

        if (b == 0 || func_0034EE50(b) == 0)
            continue;
        for (s = 0; s < 2; s++) {
            u32 j;
#ifdef SW2E_PC
            Spawn *r = SPAWN(k + (0x10 + s * 0x14));
#else
            Spawn *r = (Spawn *)t[1] + (k + (0x10 + s * 0x14));
#endif
            u8 *lead, *g;

            if (r == 0)
                continue;
            lead = UNIT(func_0034A8E0(s, k));
            g = g_00693970 + func_0033EF20(s, k) * 0x68 + 0xE3E8;
            func_003546C0(r, lead, g, 0, 8);
            if (s == (u32)func_0034EDB0(b)) {
                u8 *u = func_0034AA90(s, k, 0);
                u32 n = r->f;

                for (j = 0; j < n; j++, u += 0x88)
                    func_00354760(r, lead, u, 1, g, 0, func_00348AE0(s, k));
            }
        }
    }
}

extern u8 g_0069ED00[];                  /* (game state +0xB390) */

/* 0x00354E30, 0xB8 bytes, matching. Places the reserve (record 0x38) with `n` units doing `acts`. */
void func_00354E30(int *acts, u32 n)
{
    u32 k;
    Spawn *r;
    u8 (*v)[0x88];

    r = SPAWN(0x38);
    func_003546C0(r, (u8 *)g_00693970 + 0x1DC0, (u8 *)g_006A1D58 + 0x16C0, 0, 8);
    v = (void *)g_0069ED00;
    for (k = 0; k < n; k++) {
        func_00354760(r, 0, (u8 *)(v++), 1, 0, 1, *acts);
        acts++;
    }
}

typedef struct { int v[15]; } Int15;

/* 0x00354EF0, 0x4C bytes, matching. */
void func_00354EF0(void)
{
    Int15 t;

    t = *(Int15 *)g_00415580;
    func_00354E30(t.v, 0xF);
}

typedef struct { int v[7]; } Int7;

/* 0x00354F40, 0x74 bytes, matching. */
void func_00354F40(void)
{
    Int7 t;

    t = *(Int7 *)g_004155C0;
    func_00354E30(t.v, 7);
}

/* 0x00354FC0, 0x3C bytes, matching. */
void func_00354FC0(void)
{
    if (func_0036D310() != 0)
        func_00354F40();
    else
        func_00354EF0();
}

/* 0x00355000, 0x124 bytes, matching. Each side's main base troop (record 0x3A + side). */
#pragma push
#pragma opt_propagation off
void func_00355000(void)
{
    int n;
#ifndef SW2E_PC
    u8 **t;
#endif
    u8 *g;
    u8 *lead;
    u32 s;
    u32 m;
    Spawn *r;
    int c;

#ifndef SW2E_PC
    t = g_005BA7C4;   /* the base kept in a register */
#endif
    n = func_003E6CD0();
    s = 0;
    do {
        m = func_00348BA0((u8 *)PS2_PTR(s));
        if (m == 0x1D)
            m = 0x1E;
        if (m < 0x25) {
            c = n - 1;
#ifdef SW2E_PC
            r = SPAWN(s + 0x3A);
#else
            r = (Spawn *)t[1] + (s + 0x3A);
#endif
            g = (u8 *)func_0033F020(s, 0);
            lead = func_0034AAD0(s, 0, 0);
            func_003546C0(r, lead, g, 0, m);
            func_00354760(r, lead, func_0034AAD0(s, 0, 1), c, g, 0, m);
        }
    } while (++s < 2);
}
#pragma pop

/* 0x00355130, 0x138 bytes, matching. Three hidden troops per side (records 0x3C + side * 2 ...). */
void func_00355130(void)
{
#ifndef SW2E_PC
    u8 **t;
#endif
    u32 s;
    Spawn *r;
    u8 *g;
    u8 *lead;
    u8 *u;
    u32 k;
    u32 j;

#ifndef SW2E_PC
    t = g_005BA7C4;   /* the base kept in a register */
#endif
    for (s = 0; s < 2; s++) {
        for (k = 0; k < 3; k++) {
#ifdef SW2E_PC
            r = SPAWN(k + 0x3C + s * 2);
#else
            r = (Spawn *)t[1] + (k + (0x3C + s * 2));
#endif
            g = (u8 *)func_0033F070(s, k);
            lead = func_0034AB10(s, k, 0);
            func_003546C0(r, lead, g, 1, func_00348C90((u8 *)PS2_PTR(s)));
            u = func_0034AB10(s, k, 1);
            for (j = 0; j < 4; j++, u += 0x88)
                func_00354760(r, lead, u, 1, g, 1, func_00348C90((u8 *)PS2_PTR(s)));
        }
    }
}

/* 0x00355270, 0xFC bytes, matching. Three more hidden troops per side (records 0x40 + side * 3 ...). */
void func_00355270(void)
{
#ifndef SW2E_PC
    u8 **t;
#endif
    u8 *g;
    u8 *lead;
    u32 s;
    u32 k;
    Spawn *r;

#ifndef SW2E_PC
    t = g_005BA7C4;   /* the base kept in a register */
#endif
    for (s = 0; s < 2; s++) {
        for (k = 0; k < 3; k++) {
#ifdef SW2E_PC
            r = SPAWN(k + 0x40 + s * 3);
#else
            r = (Spawn *)t[1] + (k + (0x40 + s * 3));
#endif
            g = (u8 *)func_0033F0C0(s, k);
            lead = func_0034AB50(s, k, 0);
            func_003546C0(r, lead, g, 1, 0x1A);
            func_00354760(r, lead, func_0034AB50(s, k, 1), 4, g, 1, 0x1A);
        }
    }
}

/* 0x00355370, 0x94 bytes, matching. Every active unit outside a troop gets its group's formation slot. */
void func_00355370(void)
{
    u32 k;
    u8 *u;

    for (k = 0, u = (u8 *)g_00693970; k < 0x1AD; k++, u += 0x88) {
        u32 f = UNIT_FLAGS(u);

        if ((f & 1) != 0 && (f & 0x30) == 0) {
            u8 *g = func_0034A740(u);

            if (g == 0)
                g = (u8 *)func_0033F110(u[0x79]);
            if (g != 0)
                u[0x7F] = func_0033B970((unsigned char **)(g));
        }
    }
}

/* 0x00355410, 0x78 bytes, matching. The same for the players in play. */
void func_00355410(void)
{
    u8 *u;
    int p;

    for (p = 0; p < 2; p++) {
        if (*(int *)(g_00669D60 + p * 0x48 + 0xA0) != 0) {
            u = func_0035DCD0(p);

            u[0x7F] = func_0033B970((unsigned char **)(func_0034A740(u)));
        }
    }
}

/* 0x00355490, 0x40 bytes, matching. Places the units at the start of a battle. */
void func_00355490(void)
{
    (*g_005BD730) = 0;
    func_00354C70();
    func_00354990();
    func_00354FC0();
    func_00355510();
    func_00355410();
}

/* 0x003554D0, 0x3C bytes, matching. Then the troops. */
void func_003554D0(void)
{
    func_00354B20();
    func_00355000();
    func_00355130();
    func_00355270();
    func_00355370();
}

/* 0x00355510, 0xB0 bytes, matching. Lists the units of the records with an officer (past the first four). */
#define ICOUNT (*(int *)(g_00693970 + 0x16C28))
void func_00355510(void)
{
#ifdef SW2E_PC
    int n = *(int *)g_005BA7C4[0];
    Spawn *r = SPAWN(0);
    u32 k;

    for (k = 0; k < (u32)(n - 4); k++, r++) {
        if ((r->b18 ? 1 : 0) == 0 && r->c == 0 && (u32)r->officer < 0x1AD) {
            g_006AA580[g_006AA598[0]] = UNIT(r->officer);
            g_006AA598[0]++;
        }
    }
#else
    u8 **t;
    int *h;
    u32 k;
    Spawn *r;
    u32 n;
    u32 o;

    t = (void *)&g_005BA7C4;
    h = (int *)t[0];
    n = *h - 4;
    r = (Spawn *)t[1];
    for (k = 0; k < n; k++, r++) {
        if ((r->b18 ? 1 : 0) != 0 || r->c != 0)
            continue;
        o = r->officer;
        if (o < 0x1AD) {
            *(u8 **)(g_00693970 + ICOUNT * 4 + 0x16C10) = UNIT(o);   /* g_006AA580[] */
            ICOUNT++;
        }
    }
#endif
}

/* 0x003555C0, 0xC4 bytes, matching. The unit flags for record `r` (its leader when `officer`). */
u32 func_003555C0(Spawn *r, int id, int officer)
{
    u32 f = 0;

    (void)id;
    if (officer != 0) {
        f |= 8;
        switch (r->d) {
        case 3:
            f |= 0x4000;
            break;
        case 4:
            f |= 0x800000;
            break;
        case 5:
            f |= 0x8000000;
            break;
        }
        if ((r->b13 ? 1 : 0))
            f |= 0x80000;
    } else {
        switch (r->d) {
        case 5:
            f |= 0x10000000;
            break;
        }
    }
    if ((r->b12 ? 1 : 0))
        f |= 0x40000;
    if ((r->b18 ? 1 : 0))
        f |= 6;
    return f;
}

typedef struct { u8 b[16]; } Cells8;
typedef struct { u8 b[50]; } Cells25;

/* 0x00355690, 0x12C bytes, matching. Whether cell `c` may take units (some cells of maps 6 and 0x13 not). */
int func_00355690(u8 *c)
{
    int k;
    u8 *p;

    if (func_003623B0() == 6) {
        Cells8 t;

        t = *(Cells8 *)g_004155E0;
        for (k = 0, p = t.b; k < 8; k++, p += 2) {
            if (c[0] == p[0] && c[1] == p[1])
                return 0;
        }
    }
    if (func_003623B0() == 0x13) {
        Cells25 t;

        t = *(Cells25 *)g_004155F0;
        for (k = 0, p = t.b; k < 0x19; k++, p += 2) {
            if (c[0] == p[0] && c[1] == p[1])
                return 0;
        }
    }
    return 1;
}

/* 0x003557C0, 0x124 bytes, matching. Whether side `side` may place units on cell `c`: open, not on
 * the enemy's front nor at the enemy's base (not tested when the cell's base is the side's own),
 * with fewer than six units. */
int func_003557C0(u8 *c, int side)
{
    u8 *b;

    if (func_00190480(c) == 0)
        return 0;
    if (func_00215480(PS2_ADDR(c)) != 0)
        return 0;
    b = func_0034ECA0(c);
    if (b != 0) {
        int o = func_0034EDB0(b);

        if (o != side) {
            if (o == func_0035D5A0(side))
                return 0;
            if (func_00353A50(c) == func_0035D5A0(side))
                return 0;
        }
    } else if (func_00353A50(c) == func_0035D5A0(side))
        return 0;
    if (func_001F1C00(c, 0) + func_001F1C00(c, 1) >= 6)
        return 0;
    return func_00355690(c) != 0;
}

/* 0x003558F0, 0xBC bytes, matching. The 25x25 cells at distance `d` from `from` into list `l`. */
int func_003558F0(u8 *from, u32 d, void *l)
{
    int x, y;

    func_00365230(l);
    for (y = 0; y < 0x19; y++) {
        for (x = 0; x < 0x19; x++) {
            u8 c[2];

            c[0] = x;
            c[1] = y;
            if (d == (func_0018F6F0((short unsigned int *)(from), (short unsigned int *)(c), 0) & 0xFFFF))
                func_00364E40(l, x + y * 0x19);
        }
    }
    return func_00365050(l);
}

/* 0x003559B0, 0x180 bytes, matching. The nearest cell to `from` side `side` may place units on (into
 * `out`, picked at random among the cells at the same distance). */
int func_003559B0(u8 *from, u8 *out, int side)
{
    u8 c[2];
    u8 l[12];
    int buf[0x274];
    int d;
    int k;
    int found;

    func_003653F0(l, buf, 0x271);
    found = 0x271;
    for (d = 0; d < 0x271; d++) {
        func_003558F0(from, d, l);
        if (func_00365050(l) == 0)
            continue;
        while (func_00365050(l) > 0) {
            k = func_003650D0(l);
            c[0] = k % 0x19;
            c[1] = k / 0x19;
            if (!(!func_003557C0(c, side))) {
                found = k;
                break;
            }
        }
        if (found != 0x271)
            break;
    }
    if (found == 0x271)
        return 0;
    out[0] = found % 0x19;
    out[1] = found / 0x19;
    return 1;
}

/* 0x00355B30, 0xA0 bytes, matching. The place side `side` puts units at near cell `from` (in map units). */
void func_00355B30(u8 *from, float *out, int side)
{
    u8 c[4], xy[2];

    if (func_003559B0(from, c, side) == 0)
        *(u16 *)c = *(u16 *)from;
    func_001F1640(c, (short int *)(xy));
    out[0] = (float)(int)xy[0] * 1000.0f + 500.0f;
    out[1] = (float)(int)xy[1] * 1000.0f + 500.0f;
}

/* 0x00355BD0, 0x44 bytes, matching. The same near base `b`. */
void func_00355BD0(u8 *b, float *out, int side)
{
    u8 c[4];

    func_0034ED90(b, c);
    func_00355B30(c, out, side);
}

/* 0x00355C20, 0xDC bytes, matching. Unit `u`'s direction from cell `cell` toward the enemy's main base
 * (another open one, else random). */
u32 func_00355C20(u8 *u, u8 *cell)
{
    u8 c[4], dir[4];
    u32 d;

    func_0034ED90(BASE(func_0035F200(func_0035D5A0(u[0x79]))), c);
    func_0018F680((short unsigned int *)(dir), (short unsigned int *)(cell), (short unsigned int *)(c), 0);
    d = func_0018C320(cell, dir);
    if (d != 8 && func_0018F7D0(cell, d, 0) != 0)
        return d;
    d = func_003DD300(PS2_ADDR(cell));
    if (d != 8)
        return d;
    return RANDOM() & 7;
}

/* 0x00355D00, 0x60 bytes, matching. Whether cell `c` is open. */
int func_00355D00(u8 *c)
{
    if (func_00190480(c) == 0)
        return 0;
    if (func_00215480(PS2_ADDR(c)) != 0)
        return 0;
    return !func_00190590(c, 8);
}

/* 0x00355D60, 0x274 bytes, matching. Moves object `o` to the open cell nearest to position `pos` (side
 * `side`), else to its side's default place. */
void func_00355D60(float *pos, u8 *o, int side)
{
    u8 t[2];
    u8 c[2];
    u8 to[2];
    u8 xy[2];
    u8 l[12];
    float v[2];
    float at[2];
    int buf[0x274];
    int d;
    int k;
    int found;

    if (pos == 0 || o == 0 || side < 0 || side >= 2)
        return;
    func_00191200(v, pos);
    c[0] = (int)v[0] / 5000;
    c[1] = (int)v[1] / 5000;
    func_003653F0((void *)l, buf, 0x271);
    found = 0x271;
    for (d = 0; d < 0x271; d++) {
        func_003558F0(c, d, (void *)l);
        if (func_00365050((void *)l) == 0)
            continue;
        while (func_00365050((void *)l) > 0) {
            k = func_003650D0((void *)l);
            t[0] = k % 0x19;
            t[1] = k / 0x19;
            if (!(!func_00355D00(t))) {
                found = k;
                break;
            }
        }
        if (found != 0x271)
            break;
    }
    if (found == 0x271) {
        d = func_00190C30();
        d += side - 2;
        func_00190C00((unsigned int *)(o), d);
        return;
    }
    to[0] = found % 0x19;
    to[1] = found / 0x19;
    func_001F1640(to, (short int *)(xy));
    at[0] = (float)(int)xy[0] * 1000.0f + 500.0f;
    at[1] = (float)(int)xy[1] * 1000.0f + 500.0f;
    func_001911A0((float *)(o), at);
}

/* 0x0034F730, 0x568 bytes, matching. Gives the battle's bases to the sides: each side's headquarters base
 * (func_0035F200, chosen when still 0x14 from the stage's or the default) goes to it (1 = main);
 * then, unless the attacker side holds nothing (func_00363A50(1)), the attacker gets up to its
 * share of the 0x5C0 bases (by troop ratio, a third at most; half in mode func_00363A50(0); one
 * with func_0036D310) nearest to its headquarters, ring by ring, and the rest stays the defender's;
 * finally the bases the set-up names (func_0035EB70: 1 main, 0 normal) are given to side 0. */
void func_0034F730(u8 *map)
{
    int ring_buf[20];
    int all_buf[20];
    u8 ring[12];
    u8 all[12];
    int set;
    int defender;
    u8 *hq1;
    u8 *hq0;
    int total;
    int share;
    u32 n0;
    int n1;
    int given;
    u32 r;
    int nall;
    int hqa;
    int hqb;
    int stage;

    stage = (int)func_003623B0();
    set = (int)func_00362570();
    defender = (int)func_0035F0C0();
    hqa = (int)func_0035F200(0);
    if (hqa == 0x14) {
        hqa = func_0035EB40(set, 0);
        if (hqa == -1) {
            if (defender == 0)
                hqa = (int)func_0035EC00(stage, 0);
            else
                hqa = (int)func_0035EC00(stage, 1);
        }
        func_0035F1D0(0, hqa);
    }
    hq0 = map + hqa * 0x3C + 0x110;
    func_0034F300(hq0, 1);
    hqb = (int)func_0035F200(1);
    if (hqb == 0x14) {
        hqb = func_0035EB40(set, 1);
        if (hqb == -1) {
            if (defender == 1)
                hqb = (int)func_0035EC00(stage, 0);
            else
                hqb = (int)func_0035EC00(stage, 1);
        }
        func_0035F1D0(1, hqb);
    }
    hq1 = map + hqb * 0x3C + 0x110;
    func_0034F300(hq1, 1);
    total = map[0x5C0];
    n0 = func_0035F2D0(0);
    n1 = func_0035F2D0(1);
    n1 = n1 > 1 ? n1 : 1;
    if (func_00363A50(0) != 0) {
        share = total / 2;
    } else {
        share = (int)(total * n0) / (n1 * 3);
        share = total / 3 < share ? total / 3 : share;
        share = share > 1 ? share : 1;
    }
    if (func_0036D310() != 0)
        share = 1;
    func_0034EE00(hq0, 0);
    func_0034EE00(hq1, 1);
    if (func_00363A50(1) == 0) {
        func_003653F0(ring, ring_buf, 0x14);
        func_003653F0(all, all_buf, 0x14);
        func_00353130((int)PS2_ADDR(hq1), all);
        nall = func_00365050(all);
        for (r = 1, given = 1; given < share && r < 0x14; r++) {
            u8 *b; int drop; int i; int nring;

            func_00353090((int)PS2_ADDR(hq0), (int)r, ring);
            nring = func_00365050(ring);
            for (i = 0; i < nring; i++) {
                b = (u8 *)PS2_PTR(func_0034EC80(func_00365030(ring, i)));
                drop = 0;

                if (func_00352D90(b, hq1) != 0)
                    drop = 1;
                if (func_003521B0(b, 0) == 0)
                    drop = 1;
                if (drop != 0) {
                    func_00364FA0(ring, i);
                    i--;
                    nring--;
                }
            }
            if (share < given + nring) {
                int j;

                for (j = 0; j < nall; j++) {
                    int idx = func_00365030(all, j);
                    if (func_00365170(ring, idx) != -1) {
                        u8 *b = map + idx * 0x3C + 0x110;
                        func_0034EDB0(b);
                        if ((u32)func_0034EDB0(b) >= 2) {
                            func_0034EE00(b, 0);
                            given++;
                            if (given >= share)
                                break;
                        }
                    }
                }
            } else {
                for (i = 0; i < nring; i++) {
                    u8 *b = map + func_00365030(ring, i) * 0x3C + 0x110;
                    func_0034EDB0(b);
                    if ((u32)func_0034EDB0(b) >= 2) {
                        func_0034EE00(b, 0);
                        given++;
                    }
                }
            }
        }
        {
        u32 k;

        for (k = 0; k < 0x14; k++) {
            u8 *b = map + k * 0x3C + 0x110;

            if (func_0034EE50(b) == 0)
                break;
            func_0034EDB0(b);
            if ((u32)func_0034EDB0(b) >= 2)
                func_0034EE00(b, 1);
        }
        }
    }
    {
    u8 *b;
    u32 k;

    for (k = 0; k < 0x14; k++) {
        b = map + k * 0x3C + 0x110;
        if (func_0034EE50(b) != 0) {
            int v = func_0035EB70(set, (int)k);
            switch (v) {
            case 0:
                func_0034EE00(b, 0);
                break;
            case 1:
                func_0034EE00(b, 1);
                break;
            }
        }
    }
    }
}
