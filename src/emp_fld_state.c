/*
 * emp_fld_state.c - the battlefield's set-up data (a file loaded at battle start) and the battle
 * state block at 0x007B6FB0 (sides, main bases, reserves, counts). Original file name unknown
 * (0x0035E9C0-).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_FLD_STATE_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001E6670   /* the original callers here see it this way */
int func_001E6670(int, int, int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0035CBC0   /* the original callers here see it this way */
void func_0035CBC0(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0035CB90   /* the original callers here see it this way */
void func_0035CB90(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0035CBF0   /* the original callers here see it this way */
void func_0035CBF0(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0035CC50   /* the original callers here see it this way */
void func_0035CC50(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0035CC20   /* the original callers here see it this way */
void func_0035CC20(int);
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The battle state (0x2C bytes; saved at +0x84 of the save image). */
typedef struct {
    u8 side;                 /* +0x00 the player's side */
    u8 level;                /* +0x01 */
    u16 balance;             /* +0x02 1-1000, side 0's share */
    u8 main_base[4];         /* +0x04 per side */
    int count[2];            /* +0x08 per side (>= 0) */
    u8 b10[2];               /* +0x10 per side */
    u8 flags;                /* +0x12 */
    u8 kind;                 /* +0x13 the battle kind */
    u8 b14[2];               /* +0x14 per side */
    u8 reserve_base[2];      /* +0x16 per side (0x14 = none) */
    u8 reserve_wait[2];      /* +0x18 per side (0xFF = none) */
    u8 b1A[2];               /* +0x1A per side */
    u8 tally[2][5];          /* +0x1C per side */
    u16 score[2];            /* +0x26 per side */
    u8 b2A;                  /* +0x2A */
    u8 pad_2B;
} BattleState;

extern BattleState g_007B6FB0;
#ifdef SW2E_PC
extern ps2ptr g_0045D768_a;                   /* (small data) the set-up data file */
#define g_0045D768 ((u8 *)PS2_PTR(g_0045D768_a))
#define g_0045D768_SET(v) (g_0045D768_a = PS2_ADDR(v))
#else
extern u8 *g_0045D768;
#define g_0045D768_a (*(ps2ptr *)&g_0045D768)
#define g_0045D768_SET(v) (g_0045D768 = (v))
#endif
extern int g_0045D088[2];                /* (small data) reserve base list sizes */
extern u32 g_00415CF0[4], g_00415D00[3];
extern u8 g_00669D60[];                  /* the settings */
extern int g_00669F6C[];
extern u8 g_00500700[][0x88];            /* the pads */
extern const char g_00448238[];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
#define PLAYER_ON(p) (*(int *)(g_00669D60 + (p) * 0x48 + 0xA0))

void func_0011EB80(void *to, const void *from, int n);
u32 func_00362660(int s);
int func_00363800(int s, u32 k);
u32 func_00362260(int s, int k);
int func_00362160(int s, int k);
int func_00362F40(int s, u32 k);
int func_00362810(void);
int func_00363770(int s, int k);
void func_00362F60(void);
int func_003637D0(int s, int k);
u32 func_00362570(void);
void func_00360E80(void);
int func_00363720(int p);
void func_00361310(void);
void func_00360700(void);
void func_00361240(void);
int func_0035F060(int p);
int func_0035F2D0(u32 s);

/* 0x0035E9C0, 0x1C bytes, matching. Set-up record `k` of the first table (0x18 bytes). */
u8 *func_0035E9C0(int k)
{
    return PS2_LOADP(u8 *, (g_0045D768 + 4)) + k * 0x18;
}

/* 0x0035E9E0, 0x18 bytes, matching. Of the second table (0x134 bytes). */
static u8 *func_0035E9E0(int k)
{
    return PS2_LOADP(u8 *, (g_0045D768 + 8)) + k * 0x134;
}

/* 0x0035EA00, 0x14 bytes, matching. Of the third table (0x20 bytes). */
static u8 *func_0035EA00(int k)
{
    return PS2_LOADP(u8 *, (g_0045D768 + 0xC)) + k * 0x20;
}

/* 0x0035EA20, 0x1C bytes, matching. Of the fourth table (0x50 bytes). */
static u8 *func_0035EA20(int k)
{
    return PS2_LOADP(u8 *, (g_0045D768 + 0x10)) + k * 0x50;
}

/* 0x0035EA40, 0x20 bytes, matching. */
int func_0035EA40(int k)
{
    return *(int *)func_0035E9C0(k);
}

/* 0x0035EA60, 0x20 bytes, matching. */
int func_0035EA60(int k)
{
    return *(int *)(func_0035E9C0(k) + 8);
}

/* 0x0035EA80, 0x20 bytes, matching. */
int func_0035EA80(int k)
{
    return *(int *)(func_0035E9C0(k) + 0x10);
}

/* 0x0035EAA0, 0x20 bytes, matching. */
int func_0035EAA0(int k)
{
    return *(int *)(func_0035E9C0(k) + 0x14);
}

/* 0x0035EAC0, 0x20 bytes, matching. */
int func_0035EAC0(int k)
{
    return *(int *)func_0035E9E0(k);
}

/* 0x0035EAE0, 0x30 bytes, matching. */
int func_0035EAE0(int k, int a, int b)
{
    return *(int *)(func_0035E9E0(k) + a * 0x20 + b * 4 + 0xC);
}

/* 0x0035EB10, 0x30 bytes, matching. */
int func_0035EB10(int k, int a, int b)
{
    return *(int *)(func_0035E9E0(k) + a * 0x20 + b * 4 + 0x4C);
}

/* 0x0035EB40, 0x28 bytes, matching. */
int func_0035EB40(int k, int a)
{
    return *(int *)(func_0035E9E0(k) + a * 4 + 0xCC);
}

/* 0x0035EB70, 0x28 bytes, matching. */
int func_0035EB70(int k, int a)
{
    return *(int *)(func_0035E9E0(k) + a * 4 + 0xD4);
}

/* 0x0035EBA0, 0x30 bytes, matching. */
int func_0035EBA0(int k, int a, int b)
{
    return *(int *)(func_0035E9E0(k) + a * 8 + b * 4 + 0x124);
}

/* 0x0035EBD0, 0x30 bytes, matching. */
int func_0035EBD0(int k, int a, int b)
{
    return *(int *)(func_0035EA00(k) + a * 0x10 + b * 4);
}

/* 0x0035EC00, 0xE4 bytes, matching. One of record `k`'s four values for `a` at random (-1 = unused;
 * `a != 0` when none). */
u32 func_0035EC00(int k, int a)
{
    u32 t[4], j;
    int n = 0;

    for (j = 0; j < 4; j++) {
        int v = func_0035EBD0(k, a, j);

        if (v != -1)
            t[n++] = v;
    }
    if (n == 0)
        return a != 0;
    return t[n != 0 ? RANDOM() % n : 0];
}

/* 0x0035ECF0, 0x28 bytes, matching. */
int func_0035ECF0(int k, int a)
{
    return *(int *)(func_0035EA20(k) + a * 4);
}

/* 0x0035ED20, 0x70 bytes, matching. Loads the set-up data file and turns its offsets into pointers. */
void func_0035ED20(void)
{
    u8 *p = func_001026D0(1, 0x4AA, 0, 1, 0, 0, g_00448238, 0xC2);

    *(int *)(p + 4) += (int)PS2_ADDR(p);
    *(int *)(p + 8) += (int)PS2_ADDR(p);
    *(int *)(p + 0xC) += (int)PS2_ADDR(p);
    *(int *)(p + 0x10) += (int)PS2_ADDR(p);
    g_0045D768_SET(p);
}

/* 0x0035ED90, 0x20 bytes, matching. Frees it. */
void func_0035ED90(void)
{
    func_00102EC0(g_0045D768);
    g_0045D768_SET(0);
}

/* Pad `n`'s ready test. */
#define PAD_READY(n) ((g_00500700[n][0x64] & 1) ? (g_00500700[n][0x65] & 1) == 1 : 0)

/* 0x0035EDB0, 0x264 bytes. The players' direction orders (stick or buttons, 4 = none) for their
 * groups. */
void func_0035EDB0(void)
{
    int p;

    if (func_0036D300() != 0 || func_0036D310() != 0)
        return;
    for (p = 0; p < 2; p++) {
        u8 n;
        u32 dir = 4;

        if (PLAYER_ON(p) == 0)
            continue;
        n = g_00669D60[p * 0x48 + 0xCA];
        if (func_0035F060(p) == 0) {
            int pressed = PAD_READY(n) ? *(u16 *)(g_00500700[n] + 0x4C) : 0;
            u8 x = PAD_READY(n) ? g_00500700[n][0xA] : 0x80, y;

            if ((pressed & 0x8000) == 0 || x > 0x3F) {
                if ((pressed & 0x2000) != 0 && x > 0xC0)
                    dir = 3;
            } else {
                dir = 2;
            }
            y = PAD_READY(n) ? g_00500700[n][0xB] : 0x80;
            if ((pressed & 0x1000) == 0 || y > 0x3F) {
                if ((pressed & 0x4000) != 0 && y > 0xC0)
                    dir = 1;
            } else {
                dir = 0;
            }
        } else {
            u32 b = func_001041B0(n);

            if ((b & 0x1000) != 0)
                dir = 0;
            else if ((b & 0x4000) != 0)
                dir = 1;
            else if ((b & 0x8000) != 0)
                dir = 2;
            else if ((b & 0x2000) != 0)
                dir = 3;
        }
        if (dir < 4)
            func_0035CCE0(func_0035DCB0(p), dir);
    }
}

/* 0x0035F020, 0x8 bytes, matching. */
void func_0035F020(void)
{
}

/* 0x0035F030, 0x24 bytes, matching. */
void func_0035F030(void)
{
    func_0035EDB0();
    func_0035F020();
}

/* Flag bytes the original tests as one-bit fields (LSB first). */
typedef struct {
    unsigned char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} UBits8;

#define UBIT(lv, n) (((UBits8 *)&(lv))->f##n)

/* 0x0035F060, 0x30 bytes, matching. Whether player `p` uses the stick for orders. */
int func_0035F060(int p)
{
    return !UBIT((g_00669D60 + p * 0x12)[0x3D], 2);
}

/* 0x0035F090, 0xC bytes, matching. */
static BattleState *func_0035F090(void)
{
    return &g_007B6FB0;
}

/* 0x0035F0A0, 0x20 bytes, matching. */
void func_0035F0A0(int v)
{
    func_0035F090()->side = (u8)v;
}

/* 0x0035F0C0, 0x20 bytes, matching. The player's side. */
u32 func_0035F0C0(void)
{
    return func_0035F090()->side;
}

/* 0x0035F0E0, 0x20 bytes, matching. */
void func_0035F0E0(int v)
{
    func_0035F090()->level = (u8)v;
}

/* 0x0035F100, 0x20 bytes, matching. */
u32 func_0035F100(void)
{
    return func_0035F090()->level;
}

/* 0x0035F120, 0x44 bytes, matching. Sets the balance (1-1000). */
void func_0035F120(u32 v)
{
    v = v > 1 ? v : 1;
    if (v > 1000)
        v = 1000;
    func_0035F090()->balance = v;
}

/* 0x0035F170, 0x20 bytes, matching. */
u32 func_0035F170(void)
{
    return func_0035F090()->balance;
}

/* 0x0035F190, 0x38 bytes, matching. Side `s`'s share of the balance. */
int func_0035F190(int s)
{
    if (s == 0)
        return func_0035F170();
    return 1000 - func_0035F170();
}

/* 0x0035F1D0, 0x28 bytes, matching. */
void func_0035F1D0(int s, int b)
{
    func_0035F090()->main_base[s] = (u8)b;
}

/* 0x0035F200, 0x28 bytes, matching. Side `s`'s main base. */
u32 func_0035F200(int s)
{
    return func_0035F090()->main_base[s];
}

/* 0x0035F230, 0x44 bytes, matching. */
void func_0035F230(u32 s, int v)
{
    if (s >= 2)
        return;
    func_0035F090()->count[s] = v > 0 ? v : 0;
}

/* 0x0035F280, 0x48 bytes, matching. */
void func_0035F280(u32 s, int d)
{
    if (s < 2)
        func_0035F230(s, d + func_0035F2D0(s));
}

/* 0x0035F2D0, 0x38 bytes, matching. */
int func_0035F2D0(u32 s)
{
    if (s < 2)
        return func_0035F090()->count[s];
    return 0;
}

/* 0x0035F310, 0x28 bytes, matching. */
void func_0035F310(int s, int v)
{
    func_0035F090()->b10[s] = (u8)v;
}

/* 0x0035F340, 0x28 bytes, matching. */
u32 func_0035F340(int s)
{
    return func_0035F090()->b10[s];
}

/* 0x0035F370, 0x2C bytes, matching. */
void func_0035F370(int f)
{
    func_0035F090()->flags |= (u8)f;
}

/* 0x0035F3A0, 0x30 bytes, matching. */
void func_0035F3A0(u8 f)
{
    func_0035F090()->flags &= ~f;
}

/* 0x0035F3D0, 0x2C bytes, matching. */
int func_0035F3D0(u8 f)
{
    return (f & func_0035F090()->flags) != 0;
}

/* 0x0035F400, 0x20 bytes, matching. */
void func_0035F400(int v)
{
    func_0035F090()->kind = (u8)v;
}

/* 0x0035F420, 0x20 bytes, matching. The battle kind. */
u32 func_0035F420(void)
{
    return func_0035F090()->kind;
}

/* 0x0035F440, 0x38 bytes, matching. Whether it is a kind 6-0xF battle. */
int func_0035F440(void)
{
    int r = func_0035F420() >= 6;

    if (r)
        r = func_0035F420() < 0x10;
    return r;
}

/* 0x0035F480, 0x30 bytes, matching. */
void func_0035F480(u32 s, int v)
{
    if (s < 2)
        func_0035F090()->b14[s] = (u8)v;
}

/* 0x0035F4B0, 0x38 bytes, matching. */
u32 func_0035F4B0(u32 s)
{
    if (s < 2)
        return func_0035F090()->b14[s];
    return 0xFF;
}

/* 0x0035F4F0, 0x30 bytes, matching. */
void func_0035F4F0(u32 s, int v)
{
    if (s < 2)
        func_0035F090()->reserve_base[s] = (u8)v;
}

/* 0x0035F520, 0x38 bytes, matching. Side `s`'s reserve base (0x14 for none). */
u32 func_0035F520(u32 s)
{
    if (s < 2)
        return func_0035F090()->reserve_base[s];
    return 0x14;
}

/* 0x0035F560, 0x30 bytes, matching. */
void func_0035F560(u32 s, int v)
{
    if (s < 2)
        func_0035F090()->reserve_wait[s] = (u8)v;
}

/* 0x0035F590, 0x38 bytes, matching. */
u32 func_0035F590(u32 s)
{
    if (s < 2)
        return func_0035F090()->reserve_wait[s];
    return 0xFF;
}

/* 0x0035F5D0, 0x38 bytes, matching. A reserve wait (3-7) (side `s` unused). */
int func_0035F5D0(int s)
{
    (void)s;
    return RANDOM() % 5 + 3;
}

/* 0x0035F610, 0x28 bytes, matching. */
void func_0035F610(int s, int v)
{
    func_0035F090()->b1A[s] = (u8)v;
}

/* 0x0035F640, 0x28 bytes, matching. */
u32 func_0035F640(int s)
{
    return func_0035F090()->b1A[s];
}

/* 0x0035F670, 0x40 bytes, matching. */
void func_0035F670(int s, int k, u32 v)
{
    if (v > 0xFF)
        v = 0xFF;
    func_0035F090()->tally[s][k] = v;
}

/* 0x0035F6B0, 0x34 bytes, matching. */
u32 func_0035F6B0(int s, int k)
{
    return func_0035F090()->tally[s][k];
}

/* 0x0035F6F0, 0x4C bytes, matching. */
void func_0035F6F0(int s, int k)
{
    u32 v = func_0035F6B0(s, k);

    if (v < 0xFF)
        func_0035F670(s, k, v + 1);
}

/* 0x0035F740, 0x38 bytes, matching. */
void func_0035F740(int s, u32 v)
{
    if (v > 0xFFFF)
        v = 0xFFFF;
    func_0035F090()->score[s] = v;
}

/* 0x0035F780, 0x28 bytes, matching. */
u32 func_0035F780(int s)
{
    return func_0035F090()->score[s];
}

/* 0x0035F7B0, 0x64 bytes, matching. */
void func_0035F7B0(int s, int d)
{
    int v = func_0035F780(s);

    v += d;
    v = v > 0 ? v : 0;
    func_0035F740(s, v > 0xFFFF ? 0xFFFF : v);
}

/* 0x0035F820, 0x20 bytes, matching. */
void func_0035F820(int v)
{
    func_0035F090()->b2A = (u8)v;
}

/* 0x0035F840, 0x20 bytes, matching. */
u32 func_0035F840(void)
{
    return func_0035F090()->b2A;
}

/* 0x0035F860, 0x2C bytes, matching. Saves the battle state into save image `p`. */
void func_0035F860(u8 *p)
{
    func_0011EB80(p + 0x84, func_0035F090(), 0x2C);
}

/* 0x0035F890, 0x34 bytes, matching. Loads it from the save image. */
void func_0035F890(void)
{
    u8 *p = (u8 *)PS2_PTR(func_002EFB00(9));

    func_0011EB80(func_0035F090(), p + 0x84, 0x2C);
}

/* 0x0035F8D0, 0x44 bytes, matching. */
void func_0035F8D0(void)
{
    u32 s;

    for (s = 0; s < 2; s++)
        func_0035F310(s, func_00362660(s));
}

/* 0x0035F920, 0x8C bytes, matching. Each side's count: the sum of its present officers'. */
void func_0035F920(void)
{
    u32 s, k;

    for (s = 0; s < 2; s++) {
        int n = 0;

        for (k = 0; k < 8; k++) {
            if (func_00363800(s, k) != 0)
                n += func_00362260(s, k);
        }
        func_0035F230(s, n);
    }
}

/* Tables of 2-4 words copied as a whole. */
typedef struct { u32 v[4]; } U32x4;
typedef struct { u32 v[3]; } U32x3;
typedef struct { u32 v[2]; } U32x2;

/* 0x0035F9B0, 0x1BC bytes, matching. Sides with a hidden officer waiting (slots 6-7) get a random reserve
 * base from their list. */
void func_0035F9B0(void)
{
    u32 s, k;

    for (s = 0; s < 2; s++) {
        int found = 0;

        for (k = 6; k < 8; k++) {
            if (func_00362160(s, k) != 0x252 && func_00363800(s, k) == 0 && func_00362F40(s, k) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            U32x4 t0 = *(U32x4 *)g_00415CF0;
            U32x3 t1 = *(U32x3 *)g_00415D00;
            u32 *t[2] = { t0.v, t1.v };
            U32x2 n = *(U32x2 *)g_0045D088;

            func_0035F480(s, t[s][n.v[s] != 0 ? RANDOM() % n.v[s] : 0]);
        }
    }
}

/* 0x0035FB70, 0x100 bytes, matching. Resets the battle state for a new battle. */
void func_0035FB70(void)
{
    u32 kind = func_00362570(), s, k;

    if (func_0035EAC0(kind) != 0)
        func_0035F0A0(0);
    else
        func_0035F0A0(1);
    func_0035F400(kind);
    func_0035F120(500);
    func_0035F3A0(0xFF);
    func_0035F820(0x47);
    for (s = 0; s < 2; s++) {
        func_0035F310(s, 10);
        func_0035F480(s, 0xFF);
        func_0035F4F0(s, 0x14);
        func_0035F560(s, 0xFF);
    }
    for (k = 0; k < 2; k++) {
        for (s = 0; s < 5; s++)
            func_0035F670(k, s, 0);
        func_0035F740(k, 0);
    }
}

/* 0x0035FC70, 0x58 bytes, matching. A new battle's state. */
void func_0035FC70(void)
{
    u32 k;

    for (k = 0; k < 3; k++)
        func_0035F090()->main_base[k] = 0x14;
    func_0035FB70();
    func_0035F8D0();
    func_0035F920();
    func_0035F9B0();
}

/* 0x0035FCD0, 0x1C bytes, matching. */
void func_0035FCD0(void)
{
    func_0035F890();
}

/* 0x0035FCF0, 0x1C bytes, matching. */
void func_0035FCF0(void)
{
    func_00360E80();
}

/* 0x0035FD10, 0x48 bytes, matching. The battle state at battle start (loaded when resuming). */
void func_0035FD10(void)
{
    func_0035FCF0();
    if ((*g_00669F6C) == 1)
        func_0035FCD0();
    else
        func_0035FC70();
}

/* 0x0035FD60, 0xF8 bytes, matching. The level: half the players' item 7 bonuses (+20 with their mounts)
 * plus 5. */
void func_0035FD60(void)
{
    u32 n = 0, k;
    int p;

    for (p = 0; p < 2; p++) {
        int x, m;

        if (PLAYER_ON(p) == 0)
            continue;
        x = func_00363720(p);
        {
            u8 *r = func_0035DAF0(x, func_002F5730(x));

            for (k = 0; k < 8; k++) {
                if (r[k + 2] == 7)
                    n += r[k + 10];
            }
        }
        m = func_003DD680(p);
        if (m >= 0 && m < 4 && func_003DD5B0(m + 0x10, 0) != 0)
            n += 0x14;
    }
    func_0035F0E0((n >> 1) + 5);
}

/* 0x0035FE60, 0x8 bytes, matching. */
void func_0035FE60(void)
{
}

/* 0x0035FE70, 0x150 bytes, matching. Which sides get reserves (and their wait). */
void func_0035FE70(void)
{
    u32 s;

    for (s = 0; s < 2; s++) {
        int go = 0;

        if (s == func_0035F0C0()) {
            if (func_0036F390(s, 4) != 0)
                go = 1;
            if (func_0036D2E0() != 0 && s == 1) {
                if (func_0036D6A0(0) == func_0036D500(0)) {
                    int v = -func_00327E90() / 2;

                    if ((int)(RANDOM() % 10) < v)
                        go = 1;
                }
            }
        } else if (func_0036D2E0() != 0 && func_002FA870(func_0036D500(s)) != 0) {
            go = 1;
        }
        if (go)
            func_0035F560(s, func_0035F5D0(s));
    }
}

/* 0x0035FFC0, 0x50 bytes, matching. */
void func_0035FFC0(void)
{
    u32 k;

    for (k = 0; k < 0x10; k++) {
        u8 **g = func_0033EF80(k);

        if ((((u32 *)g)[0x19] & 1) != 0)
            func_0033EDC0(g);
    }
}

/* 0x00360010, 0x74 bytes, matching. Each side's +0x1A value: twice its event 7 count minus the other
 * side's event 6. */
void func_00360010(void)
{
    u32 s;

    for (s = 0; s < 2; s++) {
        int n = 0;

        n += func_0036F420(s, 7) * 2;
        n -= func_0036F420(func_0035D5A0(s), 6) * 2;
        func_0035F610(s, n);
    }
}

/* 0x00360090, 0x60 bytes, matching. The battle state's set-up after loading. */
void func_00360090(void)
{
    if (func_0032E7B0() == 0 && (*g_00669F6C) != 1) {
        func_0035FD60();
        func_0035FE60();
        func_0035FE70();
        func_0035FFC0();
        func_00360010();
    }
}

/* 0x003600F0, 0x8 bytes, matching. */
void func_003600F0(void)
{
}

/* 0x00360100, 0x70 bytes, matching. Side 1's commander alert (once): its main base threatened. */
void func_00360100(void)
{
    if (func_0033B1E0(func_0033F110(1)) == 0 && func_0035F3D0(1) == 0) {
        if (func_00352240((u8 *)PS2_PTR(func_0034EC80(func_0035F200(1))), 0) != 0) {
            func_0035CC80();
            func_0035F370(1);
        }
    }
}

/* 0x00360170, 0x34 bytes, matching. */
void func_00360170(void)
{
    func_00361310();
    func_00360100();
    func_00360700();
    func_00361240();
}

/* A stack list passed on (the PC build goes through its PS2 address, as before). */
#ifdef SW2E_PC
#define LST(l) ((void *)PS2_PTR((int)PS2_ADDR(l)))
#else
#define LST(l) (l)
#endif

/* 0x003601B0, 0x144 bytes, matching. A random base of side `s` (else any but the enemy's main base;
 * 0x14 for none). */
u32 func_003601B0(u32 s)
{
    u8 l[16], buf[80];
    u32 k;
    u32 e;
    u32 j;
    u8 *b;

    if (s >= 2)
        return 0x14;
    func_003653F0(LST(l), (int *)(buf), 0x14);
    func_00365230(LST(l));
    e = func_0035D5A0(s);
    for (k = 0; k < 0x14; k++) {
        b = (u8 *)PS2_PTR(func_0034EC80(k));
        if (b != 0 && func_0034EE50(b) != 0 && s == (u32)func_0034EDB0(b))
            func_00364E40(LST(l), k);
    }
    if (func_003653D0(LST(l)) == 0) {
        for (j = 0; j < 0x14; j++) {
            b = (u8 *)PS2_PTR(func_0034EC80(j));
            if (b != 0 && func_0034EE50(b) != 0 && j != func_0035F200(e))
                func_00364E40(LST(l), j);
        }
    }
    if (func_003653D0(LST(l)) == 0)
        return 0x14;
    return func_00365060(LST(l));
}

extern int g_00669F9C[], g_00669FA0[];       /* the battle's frame counter, its time limit */
extern u32 g_00669DEC[];
extern int (*g_00415D10[4])(void);       /* the battle end checks */
extern int (*g_0045D090[2])(void);       /* (small data) the battle comment checks */
extern u8 g_0045D76C;                    /* (small data) their wait */
extern u8 g_006A1D58[][0x68];

#define GROUP_INDEX(g) (((u8 *)(g) - g_006A1D58[0]) / 0x68)
#define UNIT_FLAGS(u) (*(u32 *)((u) + 0x80))

static inline int unit_alive_ok(u8 *u)
{
    return (UNIT_FLAGS(u) & 1) != 0 && (!((UNIT_FLAGS(u) & 0x8C40002) ? 1 : 0)) != 0;
}

static inline int unit_active_ok(u8 *u)
{
    return unit_alive_ok(u) && (!((UNIT_FLAGS(u) & 4) ? 1 : 0)) != 0;
}

u32 func_00361430(u32 s, u16 *out, u32 max);
int func_00361F50(void);

/* 0x00360300, 0xF8 bytes, matching. Reserves due this count of 3000 frames get a base (or, with the enemy's
 * event 8, are called off). */
void func_00360300(void)
{
    int t = g_00669F9C[0] / 3000;
    u32 s;

    for (s = 0; s < 2; s++) {
        if (t != func_0035F4B0(s) - 1)
            continue;
        func_0035F520(s);
        if (func_0035F520(s) >= 0x14) {
            u32 e = func_0035D5A0(s);

            if (func_0036F390(e, 8) != 0) {
                func_0035CBF0(e);
                func_0035F480(s, 0xFF);
                func_0035F4F0(s, 0x14);
                return;
            }
            func_0035F4F0(s, func_003601B0(s));
        }
        func_0035CB90(s);
    }
}

/* 0x00360400, 0xA4 bytes, matching. Reserves arriving this count. */
void func_00360400(void)
{
    int t = g_00669F9C[0] / 3000;
    u32 s;

    for (s = 0; s < 2; s++) {
        if (t != func_0035F4B0(s))
            continue;
        func_0035F520(s);
        if (func_0035F520(s) >= 0x14)
            func_0035F4F0(s, func_003601B0(s));
        func_0035CBC0(s);
    }
}

/* 0x003604B0, 0x24 bytes, matching. Whether side `s` has a contested cell to send reinforcements to. */
int func_003604B0(u32 s)
{
    u16 c[4];

    return func_00361430(s, c, 3) != 0;
}

/* 0x003604E0, 0xE8 bytes, matching. Reinforcements due this count (put off by 1-3 when there is nowhere to
 * go). */
void func_003604E0(void)
{
    int t = g_00669F9C[0] / 3000;
    u32 s;

    for (s = 0; s < 2; s++) {
        if (t != func_0035F590(s))
            continue;
        if (func_003604B0(s) != 0) {
            func_0035CC50(s);
            func_0035F560(s, 0xFF);
        } else {
            u32 r = RANDOM() % 3;
            u32 v = func_0035F590(s);

            func_0035F560(s, v + r + 1);
        }
    }
}

/* 0x003605D0, 0x8 bytes, matching. */
void func_003605D0(void)
{
}

typedef struct { u32 unit; u8 pad4[0x60]; u32 flags; } Group;   /* a group record (0x68 bytes) */

/* 0x003605E0, 0x11C bytes, matching. Groups flagged 0x10 whose leader is in state 2 turn against their side
 * (once). */
void func_003605E0(void)
{
    u32 k;

    for (k = 0; k < 0x10; k++) {
        Group *g = (Group *)func_0033EF80(k);
        u32 f;
        u8 *u;

        if (g == 0)
            continue;
        f = g->flags;
        if ((f & 1) == 0)
            continue;
        u = (u8 *)PS2_PTR(g->unit);
        if (unit_active_ok(u) && (f & 0x10) != 0 && u != 0 && u[0x7A] == 2) {
            func_0035CC20(GROUP_INDEX(g));
            g->flags &= ~0x10;
        }
    }
}

/* 0x00360700, 0xF0 bytes, matching. The reserve and reinforcement checks, spread over the counts. */
void func_00360700(void)
{
    switch (g_00669F9C[0] % 0x32) {
    case 10:
        func_003605E0();
        break;
    case 0x14:
        switch ((g_00669F9C[0] / 0x32) % 0x3C) {
        case 0:
            func_00360300();
            break;
        case 1:
            func_00360400();
            break;
        case 2:
            func_003604E0();
            break;
        case 3:
            func_003605D0();
            break;
        }
        break;
    }
}

/* 0x003607F0, 0xD4 bytes, matching. Battle end: a side lost its main base. */
int func_003607F0(void)
{
    u32 s;

    if (func_0036D310() != 0)
        return 0;
    for (s = 0; s < 2; s++) {
        u8 *b = (u8 *)PS2_PTR(func_0034EC80(func_0035F200(s)));

        if ((s != 1 || func_0036D2E0() == 0 || func_0035F440() == 0) && s != (u32)func_0034EDB0(b)) {
            if (s == 0)
                func_0035C9D0(0, 0);
            else
                func_0035C9D0(0, 1);
            return 1;
        }
    }
    return 0;
}

/* 0x003608D0, 0x12C bytes, matching. Battle end: side 1's commander fell (the ending by battle kind). */
int func_003608D0(void)
{
    u8 **g;

    if (func_0036D310() != 0)
        return 0;
    g = func_0033F110(1);
    if (func_0033B1E0(g) == 0)
        return 0;
    if (unit_active_ok(PS2_LOADP(u8 *, g)))
        return 0;
    switch (func_00362570()) {
    case 2:
    case 3:
        func_0035C9D0(2, 1);
        return 1;
    case 4:
    case 5:
        func_0035C9D0(1, 1);
        return 1;
    default:
        func_0035C9D0(2, 1);
        return 1;
    case 0:
    case 1:
        return 0;
    }
}

/* 0x00360A00, 0x94 bytes, matching. Battle end: time out. */
int func_00360A00(void)
{
    int t = !(g_00669FA0[0] > g_00669F9C[0]);

    if (t == 0)
        return 0;
    if (func_0036D310() != 0) {
        func_0035C9D0(3, 0);
    } else if (func_0035F0C0() == 0) {
        func_0035C9D0(3, 0);
    } else {
        func_0035C9D0(3, 1);
    }
    return 1;
}

/* 0x00360AA0, 0x60 bytes, matching. Battle end with func_0036D310: the count reached. */
int func_00360AA0(void)
{
    u32 v;

    if (func_0036D310() == 0)
        return 0;
    v = g_00669DEC[0];
    if (v >= func_00361F50()) {
        func_0035C9D0(3, 1);
        return 1;
    }
    return 0;
}

/* 0x00360B00, 0x84 bytes, matching. Runs the battle end checks (until one ends it). */
void func_00360B00(void)
{
#ifdef SW2E_PC
    int (*t[4])(void);
    u32 k;

    t[0] = g_00415D10[0];
    t[1] = g_00415D10[1];
    t[2] = g_00415D10[2];
    t[3] = g_00415D10[3];
#else
    /* (a copy of the table at 0x00415D10) */
    int (*t[4])(void) = { func_003607F0, func_003608D0, func_00360A00, func_00360AA0 };
    u32 k;
#endif
    for (k = 0; k < 4; k++) {
        if (t[k]() != 0)
            break;
    }
}

/* 0x00360B90, 0x70 bytes, matching. With func_0036D310: the "one minute left" message (once). */
void func_00360B90(void)
{
    int left;

    if (func_0036D310() != 0 && func_0035F3D0(2) == 0) {
        left = g_00669FA0[0] - g_00669F9C[0];
        if (left < 0)
            left = 0;
        if (left == 3000) {
            func_0035D2A0();
            func_0035F370(2);
        }
    }
}

/* 0x00360C00, 0x27C bytes, matching. The battle's balance (-100 side 1 to 100 side 0) from the sides'
 * counts, units and bases. */
int func_00360C00(void)
{
    int count[2], units[2], bases[2], v;
    u32 s;

    for (s = 0; s < 2; s++) {
        count[s] = func_0035F2D0(s);
        units[s] = func_0033F7D0(s, 1);
        bases[s] = func_003531F0(s);
    }
    v = 0;
    if (count[1] * 5 < count[0])
        v += 0x32;
    else if (count[0] * 5 < count[1])
        v -= 0x32;
    else
    {
        v += count[0] * 0x32 / 90000;
        v -= count[1] * 0x32 / 90000;
    }
    if (units[1] * 3 < units[0])
        v += 0x32;
    else if (units[0] * 3 < units[1])
        v -= 0x32;
    else
        v = v + units[0] * 0x32 / 9 - units[1] * 0x32 / 9;
    if (bases[1] * 3 < bases[0])
        v += 0x32;
    else if (bases[0] * 3 < bases[1])
        v -= 0x32;
    else
        v = v + bases[0] * 0x32 / 0x14 - bases[1] * 0x32 / 0x14;
    v = v > -100 ? v : -100;
    if (v > 100)
        v = 100;
    return v;
}

/* 0x00360E80, 0x8 bytes, matching. */
void func_00360E80(void)
{
    g_0045D76C = 0;
}

/* 0x00360E90, 0xC4 bytes, matching. A side 0 group comments on the balance (comments 7-9). */
int func_00360E90(void)
{
    int v = func_00360C00();
    u8 *g;
    u32 k = 0xD;

    if (v < -0x50)
        k = 7;
    else if (v < -0x1E)
        k = 8;
    else if (v >= 0x32)
        k = 9;
    if (k >= 0xD)
        return 0;
    g = (u8 *)func_0033F860(0, 1, 1);
    if (g == 0)
        return 0;
    func_0035CEE0(k, GROUP_INDEX(g), 0x47);
    return 1;
}

/* 0x00360F60, 0x120 bytes, matching. Whether group `g` (of kind 3, strength 30 or more, at its base, near a
 * player) may comment on the player while the battle goes badly. */
int func_00360F60(u8 **g)
{
    u32 gi = GROUP_INDEX(g);
    int b, p;

    if (func_00338410(gi)[2] != 3)
        return 0;
    if (func_00338410(gi)[4] < 0x1EU)
        return 0;
    b = func_0033C320(g);
    if (func_0033CB60(g, b) == 0)
        return 0;
    p = func_0033D150(g);
    if (p < 0 || p >= 2)
        return 0;
    func_0035DD10(p);
    if (func_00360C00() > 0x1E)
        return 0;
    return func_0033F7F0(b, func_0035D5A0(PS2_LOADP(u8 *, g)[0x79])) > 2;
}

/* 0x00361080, 0x1C0 bytes, matching. Now and then (30%) such a group comments on the player (comment 0xB). */
extern u8 g_00693970[];

int func_00361080(void)
{
    int list[16];
    u32 k;
    u8 **best = 0, **h;
    u32 n = func_0033F430(0, 1, (unsigned int *)(list), 0x10);

    for (k = 0; k < n; k++) {
        u8 **g = (u8 **)((u8 *)g_00693970 + list[k] * 0x68 + 0xE3E8);

        if (func_00360F60(g) != 0 && (best == 0 || RANDOM() % 100 < 0x32))
            best = g;
    }
    if (best == 0)
        return 0;
    if (RANDOM() % 100 >= 0x1E)
        return 0;
    h = func_0035DD10(func_0033D150(best));
    if (h == 0)
        return 0;
    func_0035CEE0(0xB, GROUP_INDEX(best), GROUP_INDEX(h));
    return 1;
}

/* The two checks, copied as one 8-byte object. */
typedef struct {
    int (*f[2])(void);
} CommentChecks;

/* 0x00361240, 0xCC bytes, matching. Every 50 frames, the battle comment checks (then a wait of 120-179
 * counts). */
void func_00361240(void)
{
#ifdef SW2E_PC
    CommentChecks t;
#else
    CommentChecks t = *(CommentChecks *)g_0045D090;
#endif
    u32 k;

#ifdef SW2E_PC
    t.f[0] = g_0045D090[0];
    t.f[1] = g_0045D090[1];
#endif
    if (g_00669F9C[0] % 0x32 != 0)
        return;
    if (g_0045D76C > 0) {
        g_0045D76C--;
        return;
    }
    for (k = 0; k < 2; k++) {
        if (t.f[k]() != 0)
            g_0045D76C = RANDOM() % 0x3C + 'x';
    }
}

/* 0x00361310, 0x114 bytes, matching. The balance from the sides' counts; marks the groups at bases. */
void func_00361310(void)
{
    int a = func_0035F2D0(0), b = func_0035F2D0(1), v;
    u32 s, k;

    v = a * 500 / (a + (b > 1 ? b : 1)) + 200;
    if (v > 1000)
        v = 1000;
    v = v > 1 ? v : 1;
    func_0035F120(v);
    for (s = 0; s < 2; s++) {
        for (k = 0; k < 0x14; k++) {
            u8 **g;

            if (func_0034EE50((u8 *)PS2_PTR(func_0034EC80(k))) != 0 && (g = func_0033EFD0(s, k)) != 0
                && (((u32 *)g)[0x19] & 1) != 0)
                ((int *)g)[0x13] = 1;
        }
    }
}

/* 0x00361430, 0x10C bytes, matching. Up to `max` contested cells on the enemy's front (fewer than three of
 * side `s`'s units there) into `out`. */
u32 func_00361430(u32 s, u16 *out, u32 max)
{
    u32 n;
    int x;
    int y;
    int e;

    e = func_0035D5A0(s);
    n = 0;
    for (y = 0; y < 0x19; y++) {
        for (x = 0; x < 0x19; x++) {
            u8 c[2];

            if (n >= max)
                return n;
            c[0] = x;
            c[1] = y;
            if (func_00190480(c) != 0 && func_00353990(c) != 0 && e == func_00353A50(c)
                && func_003DD290(c, s) < 3) {
                n++;
                *out++ = *(u16 *)c;
            }
        }
    }
    return n;
}

extern int g_00415D20[3], g_00415D30[5];

/* 0x00361540, 0x80 bytes, matching. Sends side `s`'s three reinforcement groups to contested cells; whether
 * there were any. */
int func_00361540(u32 s)
{
    u16 c[4];
    u32 n = func_00361430(s, c, 3), k;

    for (k = 0; k < n; k++)
        func_0033DDC0(func_0033F0C0(s, k), (u8 *)&c[k]);
    return n != 0;
}

/* 0x003615C0, 0x80 bytes, matching. Side `s`'s share of both sides' counts (percent). */
int func_003615C0(u32 s)
{
    u32 a, b;

    if (s >= 2)
        return 0;
    a = func_0035F2D0(s);
    b = func_0035F2D0(func_0035D5A0(s));
    if (a + b == 0)
        return 0;
    return a * 100 / (a + b);
}

/* Whether unit `u` can act: in use, none of flags 0x8C40002 and 4. */
static inline int unit_can_act(u8 *u)
{
    int r = 0;
    u32 f = UNIT_FLAGS(u);
    int ok = 0;

    if ((f & 1) != 0 && (!((f & 0x8C40002) ? 1 : 0)) != 0)
        ok = 1;
    if (ok && (!((f & 4) ? 1 : 0)) != 0)
        r = 1;
    return r;
}
/* Keeps `g` in `best` at random, or when `best` cannot act and `g` can. */
#define KEEP_GROUP(best, g) \
    do { \
        if (best == 0 || RANDOM() % 100 < 50) \
            best = g; \
        else if (!unit_can_act(GROUP_UNIT(best)) && unit_can_act(GROUP_UNIT(g))) \
            best = g; \
    } while (0)
#define GROUP_UNIT(g) PS2_LOADP(u8 *, g)

/* 0x00361640, 0x5F0 bytes, matching. Except in kind 6-0xF battles, and once func_0035F840 is 0x47
 * or more, picks side 1's target group (a generic officer first, then the kinds 400-0x19E, then
 * the named officers, else any that can act). */
void func_00361640(void)
{
    u32 k;
    u8 **pick;
    u8 **g;
    u8 **gen;
    u8 **spec;
    u8 **named;
    u8 **any;

    if (func_0035F840() < 0x47)
        return;
    if (func_00362570() >= 6 && func_00362570() <= 0xF)
        return;
    gen = 0;
    spec = 0;
    named = 0;
    any = 0;
    for (k = 0; k < 0x10; k++) {
        g = func_0033EF80(k);
        if ((((u32 *)g)[0x19] & 1) != 0 && func_0033B140(g) == 0 && GROUP_UNIT(g)[0x79] == 1) {
            int id = *(u16 *)func_00338410(GROUP_INDEX(g));

            if (id >= 0 && id < 0x1C)
                KEEP_GROUP(gen, g);
            if (id >= 400 && id < 0x19F)
                KEEP_GROUP(spec, g);
            if (id >= 0x1C && id < 400)
                KEEP_GROUP(named, g);
            if (any == 0 && unit_can_act(GROUP_UNIT(g)))
                any = g;
        }
    }
    pick = 0;
    if (gen != 0)
        pick = gen;
    else if (spec != 0)
        pick = spec;
    else if (named != 0)
        pick = named;
    if (pick == 0 || !unit_can_act(GROUP_UNIT(pick))) {
        if (any != 0)
            pick = any;
    }
    if (pick != 0) {
        func_0035F820(GROUP_INDEX(pick));
        func_0033EDC0(pick);
        func_003385E0(g, 4, 0xFF);
    }
}

/* 0x00361C30, 0xB0 bytes, matching. The total strength (+0x1E) of side `s`'s groups. */
int func_00361C30(int s)
{
    int list[16], n = 0;
    u32 c = func_0033F430(s, 1, (unsigned int *)(list), 0x10), k;

    for (k = 0; k < c; k++)
        n += *(u16 *)(func_00338410(list[k] * 0x68 / 0x68) + 0x1E);
    return n;
}

/* 0x00361CE0, 0x5C bytes, matching. Side `s`'s count against its groups' strength (percent). */
int func_00361CE0(int s)
{
    u32 a = func_0035F2D0(s), b = func_00361C30(s);

    if (b == 0)
        return 0;
    return a * 100 / b;
}

/* 0x00361D40, 0xD4 bytes, matching. The average +0x4C value of side `s`'s groups (350 / 650 in the
 * flagged modes). */
int func_00361D40(int s)
{
    int list[16];
    u32 n = 0;
    u32 c = func_0033F430(s, 1, (unsigned int *)(list), 0x10), k;

    for (k = 0; k < c; k++) {
        u8 *r = (u8 *)g_00693970 + list[k] * 0x68 + 0xE3E8;

        n += (*(u32 *)(g_00669D60 + 0x200) & 0xC) != 0 ? (PS2_LOADP(u8 *, r)[0x79] == 0 ? 0x15E : 0x28A) : *(int *)(r + 0x4C);
    }
    if (c != 0)
        n /= c;
    return n;
}

/* 0x00361E20, 0x6C bytes, matching. The players' total score. */
int func_00361E20(int s)
{
    int p, n = 0;

    for (p = 0; p < 2; p++) {
        if (PLAYER_ON(p) != 0)
            n += func_0035F780(p);
    }
    return n;
}

/* Three and five ints copied as a whole. */
typedef struct { int v[3]; } Int3;
typedef struct { int v[5]; } Int5;

/* 0x00361E90, 0xB4 bytes, matching. With func_0036D310: the score to reach (by battle kind 0x10-0x12 and
 * difficulty). */
int func_00361E90(void)
{
    Int3 a = *(Int3 *)g_00415D20;
    Int5 b = *(Int5 *)g_00415D30;

    if (func_0036D310() == 0)
        return 0;
    {
        int i = func_00362570();

        return a.v[i - 0x10] + b.v[g_00669D60[0x21]];
    }
}

/* The battle set-up (0x84 bytes at 0x007B6FE0, saved as is). */
typedef struct {
    u16 officer[2][8];       /* +0x00 per side and slot (0x19F = none) */
    u16 life[2][8];          /* +0x20 (at most 10000) */
    u16 troops[2][8];        /* +0x40 (at most 10000) */
    u8 player_slot[2];       /* +0x60 the players' slots (8 = none) */
    u8 map;                  /* +0x62 */
    u8 kind;                 /* +0x63 the battle kind */
    u8 difficulty;           /* +0x64 */
    u8 b65[2][2];            /* +0x65 */
    u8 b69[2];               /* +0x69 */
    u8 hidden;               /* +0x6B bits 0-3: slots 6-7 of each side; 0x80 on */
    u8 present[2];           /* +0x6C one bit per slot */
    u16 name[2];             /* +0x6E (0x2F9 = custom) */
    u8 bits;                 /* +0x72 */
    u8 b73;                  /* +0x73 */
    u8 b74[2][6];            /* +0x74 */
    u8 b80[2];               /* +0x80 */
    u8 b82[2];               /* +0x82 */
} BattleSetup;

extern BattleSetup g_007B6FE0;
extern u8 g_0045D770[2];                 /* (small data) the slots taken out, a bit each */
extern int g_00415D48[3], g_00415D60[30];
extern u32 g_00415DE0[6];                 /* 6 words: (officer slot side << 3 | slot) */
extern const char g_004482D0[];

void func_0011ED38(void *p, int v, int n);
void func_001206B0(char *to, const char *s);
void func_00120928(char *to, const char *from);
int func_0035EAE0(int k, int a, int b);
int func_0035EBA0(int k, int a, int b);

/* 0x00361F50, 0x60 bytes, matching. With func_0036D310: the count to reach (by battle kind 0x10-0x12). */
int func_00361F50(void)
{
    Int3 t = *(Int3 *)g_00415D48;

    if (func_0036D310() != 0)
        return t.v[func_00362570() - 0x10];
    return 0;
}

/* 0x00361FB0, 0x64 bytes, matching. The "close to the goal" message when the count passes goal - 100. */
void func_00361FB0(u32 now, u32 before)
{
    u32 g;

    if (func_0036D310() == 0)
        return;
    g = func_00361F50() - 100;
    if (before < g && !(now < g))
        func_0035D240();
}

/* 0x00362020, 0x78 bytes, matching. The message each time the count passes a multiple of 50. */
void func_00362020(u32 now, int before)
{
    if (func_0036D310() != 0 && !(now < (before + 0x32U) / 0x32 * 0x32))
        func_0035D270();
}

/* 0x003620A0, 0xC bytes, matching. */
static BattleSetup *func_003620A0(void)
{
    return &g_007B6FE0;
}

/* 0x003620B0, 0x30 bytes, matching. */
void func_003620B0(int s, int k, int v)
{
    func_003620A0()->officer[s][k] = (u16)v;
}

/* 0x003620E0, 0x30 bytes, matching. */
u32 func_003620E0(int s, int k)
{
    return func_003620A0()->officer[s][k];
}

/* 0x00362110, 0x44 bytes, matching. */
void func_00362110(int s, int k, int x)
{
    func_003620B0(s, k, func_00337A10(x));
}

/* 0x00362160, 0x44 bytes, matching. Slot `k` of side `s`'s officer kind (0x252 = none). */
int func_00362160(int s, int k)
{
    int v = func_003620E0(s, k);

    if (v >= 0 && v < 0x19F)
        return func_002F27D0(v);
    return 0x252;
}

/* 0x003621B0, 0x3C bytes, matching. */
void func_003621B0(int s, int k, u32 v)
{
    if (v > 10000)
        v = 10000;
    func_003620A0()->life[s][k] = v;
}

/* 0x003621F0, 0x30 bytes, matching. */
u32 func_003621F0(int s, int k)
{
    return func_003620A0()->life[s][k];
}

/* 0x00362220, 0x3C bytes, matching. */
void func_00362220(int s, int k, u32 v)
{
    if (v > 10000)
        v = 10000;
    func_003620A0()->troops[s][k] = v;
}

/* 0x00362260, 0x30 bytes, matching. */
u32 func_00362260(int s, int k)
{
    return func_003620A0()->troops[s][k];
}

/* 0x00362290, 0x5C bytes, matching. Side `s`'s troops. */
int func_00362290(int s)
{
    u32 k;
    int n = 0;

    for (k = 0; k < 8; k++)
        n += func_00362260(s, k);
    return n;
}

/* 0x003622F0, 0x28 bytes, matching. */
void func_003622F0(int p, int v)
{
    func_003620A0()->player_slot[p] = (u8)v;
}

/* 0x00362320, 0x28 bytes, matching. Player `p`'s slot. */
u32 func_00362320(int p)
{
    return func_003620A0()->player_slot[p];
}

/* 0x00362350, 0x20 bytes, matching. */
void func_00362350(int v)
{
    func_003620A0()->map = (u8)v;
}

/* 0x00362370, 0x20 bytes, matching. */
u32 func_00362370(void)
{
    return func_003620A0()->map;
}

/* 0x00362390, 0x1C bytes, matching. */
void func_00362390(int v)
{
    func_00362350(v);
}

/* 0x003623B0, 0x24 bytes, matching. The battlefield. */
u32 func_003623B0(void)
{
    return func_0035D780(func_00362370());
}

/* 0x003623E0, 0xA8 bytes, matching. With func_0036D2E0: sets map `m` in the set of the current difficulty
 * (6 and up: as is). */
void func_003623E0(int m)
{
    if (func_0036D2E0() == 0)
        return;
    {
    int v;
    switch (func_00327C00()) {
    case 0: v = m + 0x1E; break;
    case 1: v = m + 0x24; break;
    case 2: v = m + 0x2A; break;
    case 3: v = m + 0x32; break;
    case 4: v = m + 0x38; break;
    case 5: v = m + 0x40; break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        v = m;
        break;
    default:
        return;
    }
    func_00362350(v);
    }
}

/* 0x00362490, 0xBC bytes, matching. The map number within the difficulty's set (0x19 without
 * func_0036D2E0). */
u32 func_00362490(void)
{
    u32 m, r;

#ifdef SW2E_PC
    r = 0; /* the original returns an unset value for kinds above 10 */
#endif
    if (func_0036D2E0() == 0)
        return 0x19;
    m = func_00362370();
    switch (func_00327C00()) {
    case 0: r = m - 0x1E; break;
    case 1: r = m - 0x24; break;
    case 2: r = m - 0x2A; break;
    case 3: r = m - 0x32; break;
    case 4: r = m - 0x38; break;
    case 5: r = m - 0x40; break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (m < 0x19)
            r = m;
        else
            r = 0x19;
        break;
    }
    return r;
}

/* 0x00362550, 0x20 bytes, matching. */
void func_00362550(int v)
{
    func_003620A0()->kind = (u8)v;
}

/* 0x00362570, 0x20 bytes, matching. The battle kind. */
u32 func_00362570(void)
{
    return func_003620A0()->kind;
}

/* 0x00362590, 0x20 bytes, matching. */
void func_00362590(int v)
{
    func_003620A0()->difficulty = (u8)v;
}

/* 0x003625B0, 0x20 bytes, matching. */
u32 func_003625B0(void)
{
    return func_003620A0()->difficulty;
}

/* 0x003625D0, 0x30 bytes, matching. */
void func_003625D0(int s, int k, int v)
{
    func_003620A0()->b65[s][k] = (u8)v;
}

/* 0x00362600, 0x30 bytes, matching. */
u32 func_00362600(int s, int k)
{
    return func_003620A0()->b65[s][k];
}

/* 0x00362630, 0x28 bytes, matching. */
void func_00362630(int s, int v)
{
    func_003620A0()->b69[s] = (u8)v;
}

/* 0x00362660, 0x28 bytes, matching. */
u32 func_00362660(int s)
{
    return func_003620A0()->b69[s];
}

/* 0x00362690, 0x94 bytes, matching. Which of the two sides' slots 6-7 are hidden. */
void func_00362690(int a, int b, int c, int d)
{
    func_003620A0()->hidden &= 0x80;
    if (a != 0)
        func_003620A0()->hidden |= 1;
    if (b != 0)
        func_003620A0()->hidden |= 2;
    if (c != 0)
        func_003620A0()->hidden |= 4;
    if (d != 0)
        func_003620A0()->hidden |= 8;
}

/* 0x00362730, 0x88 bytes, matching. Whether side `s`'s slot `k` (6-7) is hidden. */
int func_00362730(u32 s, u32 k)
{
    u32 m;

    if (!(s < 2 && k < 8))
        return 0;
    if (func_00362810() == 0)
        return 0;
    m = (u8)(1 << (k + s * 2 - 6));
    m &= func_003620A0()->hidden;
    return m != 0;
}

/* 0x003627C0, 0x44 bytes, matching. */
void func_003627C0(int on)
{
    if (on != 0)
        func_003620A0()->hidden |= 0x80;
    else
        func_003620A0()->hidden &= 0x7F;
}

/* 0x00362810, 0x28 bytes, matching. */
int func_00362810(void)
{
    return (func_003620A0()->hidden & 0x80) != 0;
}

/* 0x00362840, 0x88 bytes, matching. */
void func_00362840(u32 s, u32 k, int on)
{
    if (s >= 2 || k >= 8)
        return;
    if (on != 0)
        func_003620A0()->present[s] |= 1 << k;
    else
        func_003620A0()->present[s] &= ~(1 << k);
}

/* 0x003628D0, 0x54 bytes, matching. */
int func_003628D0(u32 s, u32 k)
{
    if (s >= 2 || k >= 8)
        return 0;
    return ((1 << k) & func_003620A0()->present[s]) != 0;
}

/* 0x00362930, 0x58 bytes, matching. Side `s`'s first present slot (8 for none). */
u32 func_00362930(u32 s)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        if (func_003628D0(s, k) != 0)
            break;
    }
    return k;
}

/* 0x00362990, 0x44 bytes, matching. */
void func_00362990(u32 s, u32 v)
{
    if (s >= 2 || v > 0x2f9)
        return;
    func_003620A0()->name[s] = v;
}

/* 0x003629E0, 0x38 bytes, matching. */
u32 func_003629E0(u32 s)
{
    if (s < 2)
        return func_003620A0()->name[s];
    return 0;
}

/* 0x00362A20, 0xA8 bytes, matching. Side `s`'s name (a custom one is two parts). */
char *func_00362A20(u32 s)
{
    char *buf = func_002F2880();
    u32 v = func_003629E0(s);

    func_0011ED38(buf, 0, 0x18);
    if (v < 0x2F9)
        func_0019B0E0(buf, v);
    else
        func_00120928(buf, func_00372470());
    func_001206B0(buf, g_004482D0);
    func_001206B0(buf, func_00372460());
    return buf;
}

/* 0x00362AD0, 0x30 bytes, matching. */
void func_00362AD0(u32 k)
{
    func_003620A0()->bits |= 1 << k;
}

/* 0x00362B00, 0x34 bytes, matching. */
void func_00362B00(u32 k)
{
    func_003620A0()->bits &= ~(1 << k);
}

/* 0x00362B40, 0x20 bytes, matching. */
void func_00362B40(void)
{
    func_003620A0()->bits = 0;
}

/* 0x00362B60, 0x30 bytes, matching. */
int func_00362B60(u32 k)
{
    return ((1 << k) & func_003620A0()->bits) != 0;
}

/* 0x00362B90, 0x20 bytes, matching. */
void func_00362B90(int v)
{
    func_003620A0()->b73 = (u8)v;
}

/* 0x00362BB0, 0x20 bytes, matching. */
u32 func_00362BB0(void)
{
    return func_003620A0()->b73;
}

/* 0x00362BD0, 0x38 bytes, matching. */
void func_00362BD0(int s, int k, int v)
{
    func_003620A0()->b74[s][k] = (u8)v;
}

/* 0x00362C10, 0x38 bytes, matching. */
u32 func_00362C10(int s, int k)
{
    return func_003620A0()->b74[s][k];
}

/* 0x00362C50, 0x28 bytes, matching. */
void func_00362C50(int s, int v)
{
    func_003620A0()->b80[s] = (u8)v;
}

/* 0x00362C80, 0x28 bytes, matching. */
u32 func_00362C80(int s)
{
    return func_003620A0()->b80[s];
}

/* 0x00362CB0, 0x28 bytes, matching. */
void func_00362CB0(int s, int v)
{
    func_003620A0()->b82[s] = (u8)v;
}

/* 0x00362CE0, 0x28 bytes, matching. */
u32 func_00362CE0(int s)
{
    return func_003620A0()->b82[s];
}

/* 0x00362D10, 0x60 bytes, matching. */
int func_00362D10(int s, int k)
{
    u32 v = func_00362C10(s, k);

    if (v >= 10)
        return 0;
    return func_00362CE0(s) >= func_003F71B0(v);
}

/* 0x00362D70, 0x74 bytes, matching. */
int func_00362D70(int s)
{
    int n = 0;
    u32 k;

    for (k = 0; k < 6; k++) {
        func_00362C10(s, k);
        if (func_00362C10(s, k) < 10)
            n++;
    }
    return n;
}

/* 0x00362DF0, 0x28 bytes, matching. Saves the set-up. */
void func_00362DF0(u8 *p)
{
    func_0011EB80(p, func_003620A0(), 0x84);
}

/* 0x00362E20, 0x44 bytes, matching. Loads it. */
void func_00362E20(void)
{
    u8 *p = (u8 *)PS2_PTR(func_002EFB00(9));

    func_0011EB80(func_003620A0(), p, 0x84);
    func_00118850(g_0045D770, 2);
    func_00362F60();
}

/* 0x00362E70, 0x58 bytes, matching. */
void func_00362E70(int s, u32 k, int on)
{
    if (on != 0)
        g_0045D770[s] |= (u8)(1 << k);
    else
        g_0045D770[s] &= ~(1 << k);
}

/* Thirty ints copied as a whole. */
typedef struct { int v[30]; } Int30;

/* 0x00362ED0, 0x6C bytes, matching. Battlefield `m`'s most generic officers (3 fewer with
 * func_0036D300). */
int func_00362ED0(int m)
{
    Int30 t = *(Int30 *)g_00415D60;
    int v;

    v = t.v[m];
    if (func_0036D300() != 0)
        v -= 3;
    return v;
}

/* 0x00362F40, 0x20 bytes, matching. Whether side `s`'s slot `k` is taken out. */
int func_00362F40(int s, u32 k)
{
    return (g_0045D770[s] & 1 << k) != 0;
}

typedef struct { u32 v[6]; } Tab6;

/* 0x00362F60, 0x15C bytes. Takes out generic officers (in a fixed slot order) until the
 * battlefield's limit holds. */
void func_00362F60(void)
{
    Tab6 t;
    u32 m;
    u32 n;
    u32 s;
    u32 k;
    u32 max;
    u32 a;
    u32 i;
    u32 b;

    t = *(Tab6 *)g_00415DE0;
    m = func_003623B0();
    n = 0;
    for (s = 0; s < 2; s++) {
        for (k = 0; k < 8; k++) {
            if (func_003620E0(s, k) < 0x1C)
                n++;
        }
    }
    max = func_00362ED0(m);
    for (i = 0; i < 6; i++) {
        if (n <= max)
            return;
        b = t.v[i];
        a = b >> 3;
        b &= 7;
        if (func_00363770(a, b) != 0 && func_003637D0(a, b) == 0) {
            func_00362E70(a, b, 1);
            n--;
        }
    }
}

/* 0x003630C0, 0x18C bytes, matching. Resets the set-up. */
void func_003630C0(void)
{
    u32 s, k;

    for (s = 0; s < 2; s++) {
        for (k = 0; k < 8; k++) {
            func_003620B0(s, k, 0x19F);
            func_003621B0(s, k, 0);
            func_00362220(s, k, 0);
            func_00362840(s, k, 0);
        }
        for (k = 0; k < 2; k++)
            func_003625D0(s, k, 0x1F);
        for (k = 0; k < 6; k++)
            func_00362BD0(s, k, 10);
        func_00362BD0(s, 0, 0);
        func_00362C50(s, 0);
        func_00362CB0(s, 0);
        func_00362630(s, 0);
        func_00362990(s, 0x2F9);
    }
    for (s = 0; s < 2; s++)
        func_003622F0(s, 8);
    func_00362350(0x46);
    func_00362550(0x13);
    func_00362590(5);
    func_00362690(0, 0, 0, 0);
    func_003627C0(0);
    func_00362B40();
    func_00362B90(0x69);
    func_00118850(g_0045D770, 2);
}

/* 0x00363250, 0xBC bytes, matching. The music for the player's officer kinds 6 and 0xE (by a settings
 * bit), else 0x69. */
int func_00363250(void)
{
    int o;

    if (func_00362570() >= 6 && func_00362570() <= 0xF)
        return 0x69;
    o = func_00363720(0);
    switch (o) {
    case 6:
        if (UBIT(g_00669D60[0x51], 4) == 0)
            return 0x12;
        return 0x4E;
    case 0xE:
        if (UBIT(g_00669D60[0x51], 4) == 0)
            return 0x16;
        return 99;
    }
    return 0x69;
}

/* 0x00363310, 0x144 bytes, matching. The music for the map (within its difficulty set). */
int func_00363310(void)
{
    u32 d = 10;
    int m;

    if (func_0036D2E0() != 0)
        d = func_00327C00();
    m = func_00362370();
    if ((m < 0 || m > 0x18) && (m < 0x19 || m > 0x1D)) {
        if (m >= 0x1E && m <= 0x23)
            m -= 0x1E;
        else if (m >= 0x24 && m <= 0x29)
            m -= 0x24;
        else if (m >= 0x2A && m <= 0x31)
            m -= 0x2A;
        else if (m >= 0x32 && m <= 0x37)
            m -= 0x32;
        else if (m >= 0x38 && m <= 0x3F)
            m -= 0x38;
        else if (m >= 0x40 && m < 0x46)
            m -= 0x40;
    }
    return func_001E6670(d, UBIT(g_00669D60[0x51], 4), m);
}

/* 0x00363460, 0x4C bytes, matching. */
void func_00363460(void)
{
    int v = func_00363250();

    if (v == 0x69)
        v = func_00363310();
    if (v < 0x69)
        func_00362B90(v);
}

/* 0x003634B0, 0xA4 bytes, matching. */
void func_003634B0(void)
{
    u32 s, k;

    for (s = 0; s < 2; s++) {
        for (k = 0; k < 2; k++) {
            int v = func_0035EBA0(func_00362570(), s, k);

            int ok = 0;

            if (!(v < 0x3B) && v < 0x5A)
                ok = 1;
            if (ok)
                func_003625D0(s, k, func_0036F600(v));
        }
    }
}

/* 0x00363560, 0x24 bytes, matching. */
static void func_00363560(void)
{
    func_00363460();
    func_003634B0();
}

/* 0x00363590, 0x8 bytes, matching. */
static void func_00363590(void)
{
}

/* 0x003635A0, 0x50 bytes, matching. */
void func_003635A0(void)
{
    if (func_0032E7B0() != 0)
        return;
    if ((*g_00669F6C) == 1)
        func_00363590();
    else
        func_00363560();
}

/* 0x003635F0, 0x24 bytes, matching. */
int func_003635F0(void)
{
    return func_0035D5B0(func_00362570());
}

/* 0x00363620, 0x64 bytes, matching. */
u32 func_00363620(int s)
{
    u32 v = func_003635F0();

    if (s == 0)
        return v;
    if (s == 1) {
#ifdef SW2E_PC
        return v == 0 ? 1 : 0;
#else
        return (u32)(v == 0 ? (void *)1 : (void *)0);
#endif
    }
    return 2;
}

/* 0x00363690, 0x60 bytes, matching. The player at side `s`'s slot `k` (2 for none). */
u32 func_00363690(int s, int k)
{
    u32 p;

    if (s == 0) {
        for (p = 0; p < 2; p++) {
            if (k == func_00362320(p))
                return p;
        }
    }
    return 2;
}

/* 0x003636F0, 0x24 bytes, matching. Whether player `p` plays. */
int func_003636F0(int p)
{
    return func_00362320(p) != 8;
}

/* 0x00363720, 0x4C bytes, matching. Player `p`'s officer (0x19F for none). */
int func_00363720(int p)
{
    if (func_003636F0(p) != 0)
        return func_003620E0(0, func_00362320(p));
    return 0x19F;
}

/* 0x00363770, 0x5C bytes, matching. Whether side `s`'s slot `k` has an officer. */
int func_00363770(int s, int k)
{
    int r = 0;

    func_003620E0(s, k);
    if (func_003620E0(s, k) < 0x19F)
        r = 1;
    return r;
}

/* 0x003637D0, 0x24 bytes, matching. Whether a player holds it. */
int func_003637D0(int s, int k)
{
    return func_00363690(s, k) != 2;
}

/* 0x00363800, 0x94 bytes, matching. Whether side `s`'s slot `k` takes part at the start. */
int func_00363800(int s, u32 k)
{
    if (func_00362F40(s, k) != 0)
        return 0;
    if (k >= 6 && k <= 7 && func_00362810() != 0)
        return func_00362730(s, k);
    return func_0035EAE0(func_00362570(), s, k);
}

/* 0x003638A0, 0x24 bytes, matching. */
u32 func_003638A0(void)
{
    return func_0035D6E0(func_003623B0());
}

/* 0x003638D0, 0x104 bytes, matching. Copies the set-up into the settings (players' officers, mode flags,
 * battlefield data, difficulty). */
void func_003638D0(void)
{
    u32 m, a;
    int p;

    for (p = 0; p < 2; p++) {
        u32 k;

        *(int *)(g_00669D60 + p * 0x48 + 0x88) = 0x19F;
        k = func_00362320(p);
        if (k < 8)
            *(int *)(g_00669D60 + p * 0x48 + 0x88) = func_003620E0(0, k);
    }
    if (*(int *)(g_00669D60 + 0xD0) < 0 || *(int *)(g_00669D60 + 0xD0) >= 0x19F)
        *(u32 *)(g_00669D60 + 0x200) = (*(u32 *)(g_00669D60 + 0x200) | 1) & ~2;
    else
        *(u32 *)(g_00669D60 + 0x200) = (*(u32 *)(g_00669D60 + 0x200) | 2) & ~1;
    m = func_003623B0();
    a = func_0035D6E0(m);
    *(u32 *)(g_00669D60 + 0x60) = func_0035D730(m);
    *(u32 *)(g_00669D60 + 0x74) = a;
    g_00669D60[0x21] = func_003625B0();
    func_00362F60();
}

/* 0x003639E0, 0x68 bytes, matching. Whether side `s` has `v` among its two +0x65 values. */
int func_003639E0(int s, int v)
{
    u32 k;

    for (k = 0; k < 2; k++) {
        if (v == func_00362600(s, k))
            return 1;
    }
    return 0;
}

/* 0x00363A50, 0x64 bytes, matching. Whether either side has. */
int func_00363A50(int v)
{
    u32 s;

    for (s = 0; s < 2; s++) {
        if (func_003639E0(s, v))
            return 1;
    }
    return 0;
}

/* 0x00363AC0, 0x70 bytes, matching. */
int func_00363AC0(int s, int v)
{
    u32 k;
    int n = 0;

    for (k = 0; k < 2; k++) {
        if (v == func_00362600(s, k))
            n++;
    }
    return n;
}

/* 0x00363B30, 0x5C bytes, matching. */
int func_00363B30(int v)
{
    u32 s;
    int n = 0;

    for (s = 0; s < 2; s++)
        n += func_00363AC0(s, v);
    return n;
}

/* 0x00363B90, 0x24 bytes, matching. */
u32 func_00363B90(void)
{
    return func_0035D7F0(func_00362370());
}

/* 0x00363BC0, 0x78 bytes, matching. Whether officer `v` is in the battle. */
int func_00363BC0(int v)
{
    u32 s, k;

    for (s = 0; s < 2; s++) {
        for (k = 0; k < 8; k++) {
            if (v == func_003620E0(s, k))
                return 1;
        }
    }
    return 0;
}

/* 0x00363C40, 0xA0 bytes, matching. Side `s`'s number of officers (slots 6-7 only when `all`). */
int func_00363C40(int s, int all)
{
    int n = 0;
    u32 k;

    for (k = 0; k < 8; k++) {
        if (all != 0 || k < 6 || k >= 8) {
            func_003620E0(s, k);
            if (func_003620E0(s, k) < 0x19F)
                n++;
        }
    }
    return n;
}

/* 0x00363CE0, 0x40 bytes, matching. */
void func_00363CE0(void)
{
    u32 k;

    for (k = 0; k < 2; k++)
        func_003625D0(0, k, 0x1F);
}

/* 0x00363D20, 0xFC bytes, matching. Side 1's two +0x65 values from its candidates. */
void func_00363D20(void)
{
    int list[102];
    int t[2];
    u32 n;
    u32 k;
    u32 j;

    t[0] = 0x1F;
    t[1] = 0x1F;
    n = func_003154F0(func_0036D500(1), list);
    j = 0;
    if (n != 0) {
        for (k = 0; k < n; k++) {
            u32 v = func_0036F600(list[k]);

            if (func_0036F6A0(v, j, (unsigned int *)(t), func_00362570()) != 0) {
                t[j++] = v;
                if (j > 1)
                    break;
            }
        }
    }
    for (k = 0; k < 2; k++)
        func_003625D0(1, k, t[k]);
}

/* 0x00363E20, 0x24 bytes, matching. */
void func_00363E20(void)
{
    func_00363CE0();
    func_00363D20();
}

/* 0x00363E50, 0x50 bytes, matching. Whether the battle kind is below 6 or above 0x12. */
int func_00363E50(void)
{
    u32 k = func_00362570();

    return !((k > 5 && k < 0x10) || (k > 0xF && k < 0x13));
}

/* 0x00363EA0, 0x178 bytes, matching. Side `s`'s rating (20 per officer, +20 for kind 3 ones, +20 for
 * those of func_0036D3B0, 20 per func_0036D400 one; at most 180). */
u32 func_00363EA0(int s)
{
    u32 k;
    int n = 0, k3 = 0, a = 0, b = 0;
    int o;
    u32 v;

    for (k = 0; k < 8; k++) {
        o = func_003620E0(s, k);
        if (o < 0)
            continue;
        if (o >= 0x19F)
            continue;
        if (!(k < 6) && k < 8)
            continue;
        n++;
        if (func_0036D2E0() == 0)
            continue;
        if (func_002F3DC0(o) == 3)
            k3++;
        if (func_0036D3B0(o) != 0)
            a++;
        if (func_0036D400(o) != 0)
            b++;
    }
    v = 0;
    v += n * 0x14;
    v += k3 != 0 ? 0x14 : 0;
    v += a != 0 ? 0x14 : 0;
    v += b * 0x14;
    v = v > 0 ? v : 0;
    return v > 0xB4 ? 0xB4 : v;
}

/* The sides' battle tactics (+0x74: six per side, 10 = none; +0x80 the one picked, +0x82 the
 * side's tactic points). */

extern u32 g_00415E00[10], g_00415E60[5];

u32 func_00363EA0(int s);
int func_002F7D90(int a, int (*f)(void), int x, int b, int c, int d);
int func_00363E50(void);

/* 0x00364020, 0x30 bytes, matching. Side `s`'s tactic points from its rating. */
void func_00364020(int s)
{
    func_00362CB0(s, func_00363EA0(s));
}

/* 0x00364050, 0x28 bytes, matching. Side 0 picks its last tactic. */
void func_00364050(void)
{
    func_00362C50(0, func_00362D70(0) - 1);
}

/* 0x00364080, 0xF4 bytes, matching. Side 1 picks one of the tactics it can afford at random (else its
 * last). */
void func_00364080(void)
{
    u32 best = 6, k;

    for (k = 0; k < 6; k++) {
        u32 v = func_00362C10(1, k);

        if (v < 10 && func_00362CE0(1) >= func_003F71B0(v) && (best > 5 || RANDOM() % 100 < 0x32))
            best = k;
    }
    if (best >= 6)
        best = func_00362D70(1) - 1;
    func_00362C50(1, best);
}

/* 0x00364180, 0x9C bytes, matching. Side 0's tactics from the player's five set ones. */
void func_00364180(void)
{
    u32 k, n = 0;

    for (k = 0; k < 5; k++) {
        u32 v = func_003F7310(func_00328640(k));

        if (v < 10) {
            func_00362BD0(0, n, v);
            n++;
        }
    }
    if (n > 5)
        n = 5;
    func_00362BD0(0, n, 0);
    func_00364020(0);
    func_00364050();
}

/* 0x00364220, 0x110 bytes, matching. The tactics (1-9) open to officer `x` into `out`. */
int func_00364220(int x, u32 *out)
{
    int c;
    u32 k;
    int n;
    int t;

    t = PS2_ADDR(func_002F7B10());
    n = func_002F7D90(0, (int (*)(void))(func_002F8160), x, 0, 1, 0);

    if (n < 1)
        return 0;
    c = 0;
    for (k = 0; k < 10; k++) {
        int ok;

        if (k == 0)
            continue;
        ok = 0;
        if (func_003F7270(k) == 1)
            ok = 1;
        else if (func_00314BA0(func_003F73E0(k), (unsigned int *)PS2_PTR(t), n) != 0)
            ok = 1;
        if (ok) {
            *out++ = k;
            c++;
        }
    }
    return c;
}

/* 0x00364330, 0xD8 bytes, matching. Side `s`'s special officers (kind 3, func_0036D3B0, func_0036D400). */
int func_00364330(int s)
{
    u32 k;
    int n;

    if (func_0036D2E0() == 0)
        return 0;
    n = 0;
    for (k = 0; k < 8; k++) {
        int o = func_003620E0(s, k);

        if (o >= 0 && o < 0x19F) {
            if (func_002F3DC0(o) == 3)
                n++;
            if (func_0036D3B0(o) != 0)
                n++;
            if (func_0036D400(o) != 0)
                n++;
        }
    }
    return n;
}

/* 0x00364410, 0xFC bytes, matching. How many tactics side 1 gets (side 0's count, one less on the easy
 * levels, one more on the hard ones with special officers). */
int func_00364410(void)
{
    int n, e;

    if ((u32)func_00363C40(1, 1) < 3)
        return 0;
    if ((u32)func_00362D70(0) < 2)
        return 0;
    if (func_0036D6D0() < 3)
        return 0;
    n = func_00362D70(0);
    e = 0;
    switch (func_003625B0()) {
    case 0:
    case 1:
        e = -1;
        break;
    case 2:
        break;
    case 3:
    case 4:
        e = func_00364330(1) != 0;
        break;
    }
    n += e;
    return n > 0 ? n : 0;
}

typedef struct { u32 v[10]; } Tab10;

/* 0x00364510, 0xA0 bytes, matching. Tactic `k`'s rank (9 past the table). */

static u32 func_00364510(u32 k)
{
    Tab10 t = *(Tab10 *)g_00415E00;

    return k < 10 ? t.v[k] : 9;
}

/* 0x003645B0, 0xF0 bytes, matching. Side `s`'s best ranked tactic (ties at random). */
u32 func_003645B0(u32 s)
{
    u32 k;
    u32 best;
    u32 r;

    if (s >= 2)
        return 0;
    r = 0;
    best = func_00364510(0);
    for (k = 0; k < 6; k++) {
        u32 v = func_00362C10(s, k), w;

        if (v >= 10)
            continue;
        w = func_00364510(v);
        if (w > best)
            continue;
        if (w == best && RANDOM() % 100 >= 0x32)
            continue;
        r = v;
        best = w;
    }
    return r;
}

/* 0x003646A0, 0x21C bytes, matching. A tactic from `list` (`n` entries) for side 1: one ranked
 * like side 0's best (60%), else the best ranked one below it, else one at random. */
int func_003646A0(u32 *list, int n)
{
    u32 best, top, pick, rank, k, i;

    if (list == 0 || n == 0)
        return 10;
    best = func_00364510(func_003645B0(0));
    pick = 10;
    for (i = 0; i < (u32)n; i++) {
        k = list[i];
        rank = func_00364510(k);
        if (rank == best) {
            if (pick >= 10 || RANDOM() % 100 < 0x32)
                pick = k;
        }
    }
    if (pick < 10 && RANDOM() % 100 < 0x3C)
        return pick;
    top = func_00364510(0);
    for (i = 0; i < (u32)n; i++) {
        k = list[i];
        rank = func_00364510(k);
        if (best < rank && rank <= top) {
            if (rank == top && RANDOM() % 100 > 0x31)
                continue;
            pick = k;
            top = rank;
        }
    }
    if (pick < 10)
        return pick;
    return list[n != 0 ? RANDOM() % (u32)n : 0];
}

/* 0x003648C0, 0xBC bytes, matching. The last tactic of `list` of kind `kind`, available and within
 * `budget` (10 for none). */
u32 func_003648C0(u32 *list, u32 n, u32 kind, u32 budget)
{
    u32 k;
    u32 r = 10;

    for (k = 0; k < n; k++) {
        u32 v = list[k];

        if (kind == func_003F71D0(v) && func_003F7270(v) != 0 && budget >= func_003F7110(v))
            r = v;
    }
    return r;
}

/* 0x00364BF0, 0x34 bytes, matching. Both sides' tactics. */
void func_00364BF0(void)
{
    if (func_00363E50() != 0) {
        func_00364180();
        func_00364980();
    }
}

/* 0x00364C30, 0x60 bytes, matching. Side 0 with no tactics. */
void func_00364C30(void)
{
    u32 k;

    func_00362BD0(0, 0, 0);
    for (k = 1; k < 6; k++)
        func_00362BD0(0, k, 10);
    func_00364020(0);
    func_00364050();
}

/* 0x00364C90, 0x164 bytes, matching. Side 1's random tactics (3-5 by the difficulty's chances: 20 to 100
 * by difficulty, a copy of the table at 0x00415E60). */
void func_00364C90(void)
{
    u32 t[5] = { 20, 40, 60, 80, 100 };
    u32 n = 3, k;
    int d;

    d = func_003625B0();
    for (k = 3; k < 5; k++) {
        if (RANDOM() % 100 < t[d])
            n++;
    }
    if (n > 5)
        n = 5;
    for (k = 0; k < n; k++)
        func_00362BD0(1, k, RANDOM() % 9 + 1);
    if (k > 5)
        k = 5;
    func_00362BD0(1, k, 0);
    func_00364020(1);
    func_00364080();
}

/* 0x00364E00, 0x34 bytes, matching. */
void func_00364E00(void)
{
    if (func_00363E50() != 0) {
        func_00364C30();
        func_00364C90();
    }
}
