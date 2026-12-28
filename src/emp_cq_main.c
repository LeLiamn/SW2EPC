/*
 * emp_cq_main.c - the Empire mode's conquest main loop: the game state blocks, loading and
 * leaving, the turn's scene steps, end checks and the notices shown to the player
 * (0x0030CCB0-...). Written so far: from 0x0030CCB0.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. The file was built with the loop unroller on.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00362550   /* the original callers here see it this way */
void func_00362550(int b);
#define SW2E_OWN_PROTO_func_002F57F0   /* the original callers here pass an int */
int func_002F57F0(int w);
#define SW2E_OWN_PROTO_func_0030AB20
int func_0030AB20(int w);
#define SW2E_OWN_PROTO_func_00327E90
int func_00327E90(void);
#define SW2E_OWN_PROTO_func_00327B70   /* it reads no argument */
int func_00327B70(void);
#define SW2E_OWN_PROTO_func_002FAA50   /* the original callers here pass an int level */
void func_002FAA50(int, unsigned int, int);
#define SW2E_OWN_PROTO_func_003821E0   /* the original callers here pass the list as a pointer */
void func_003821E0(int, int, int, int, void *, int);
#define SW2E_OWN_PROTO_func_002F4820   /* the original callers here pass a full word level */
void func_002F4820(unsigned int, int, int);
#define SW2E_OWN_PROTO_func_002F95C0   /* (a short getter; the callers here do not extend it) */
int func_002F95C0(int);
#define SW2E_OWN_PROTO_func_003285D0   /* it reads no argument, and one caller here gives none */
int func_003285D0();
#define SLOT_USED() func_00327B70()
#define FREE_COMMANDS_FULL(c) func_003285D0()
#else
#define SLOT_USED() func_00327B70(0)
#define FREE_COMMANDS_FULL(c) func_003285D0(c)
#endif
#define SW2E_FILE_EMP_CQ_MAIN_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

#pragma opt_unroll_loops on

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

/* Whether `o` is an officer index (0-0x19E). */
static inline int is_officer(int o)
{
    return o >= 0 && o < 0x19F;
}

#define IS_FORCE(f) ((f) >= 0 && (f) < func_0030AB90())

/* The same as a function (the original keeps the result in a register). */
static inline int is_force(int f)
{
    return f >= 0 && f < func_0030AB90();
}

static inline int valid_force(int f)
{
    int ok = f >= 0;

    if (ok)
        ok = f < func_0030AB90();
    return ok;
}

/* Commands 0x3B..0x59 (the free commands). */
static inline int is_free_command(int c)
{
    return c >= 0x3B && c < 0x5A;
}

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

/* A notice to the player (0x007A3BC0, returned by func_0030E2C0). */
typedef struct {
    int kind;                /* +0x000 (-1 = none) */
    int a, b, c;             /* +0x004 */
    int list[0x19F];         /* +0x010 officers (-1 = none) */
    int count;               /* +0x68C */
    int unknown_690;         /* +0x690 */
    int step;                /* +0x694 */
    int phase;               /* +0x698 */
    int unknown_69C;         /* +0x69C */
    int ready;               /* +0x6A0 */
} Notice;

extern Notice g_007A3BC0;
extern int g_007A4270[6];                /* a pending event command (func_0030E0F0) */
#ifdef SW2E_PC
extern ps2ptr g_007A3B98_a;   /* the three game state blocks */
#define g_007A3B98 ((u8 *)PS2_PTR(g_007A3B98_a))
#define g_007A3B98_SET(v) (g_007A3B98_a = PS2_ADDR(v))
#else
extern u8 *g_007A3B98[];   /* not small data: reached with lui */
#define g_007A3B98 (g_007A3B98[0])
#define g_007A3B98_a (*(ps2ptr *)&g_007A3B98)
#define g_007A3B98_SET(v) (g_007A3B98 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_007A3B9C_a;   /* the three game state blocks */
#define g_007A3B9C ((u8 *)PS2_PTR(g_007A3B9C_a))
#define g_007A3B9C_SET(v) (g_007A3B9C_a = PS2_ADDR(v))
#else
extern u8 *g_007A3B9C[];   /* not small data: reached with lui */
#define g_007A3B9C (g_007A3B9C[0])
#define g_007A3B9C_a (*(ps2ptr *)&g_007A3B9C)
#define g_007A3B9C_SET(v) (g_007A3B9C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_007A3BA0_a;   /* the three game state blocks */
#define g_007A3BA0 ((u8 *)PS2_PTR(g_007A3BA0_a))
#define g_007A3BA0_SET(v) (g_007A3BA0_a = PS2_ADDR(v))
#else
extern u8 *g_007A3BA0[];   /* not small data: reached with lui */
#define g_007A3BA0 (g_007A3BA0[0])
#define g_007A3BA0_a (*(ps2ptr *)&g_007A3BA0)
#define g_007A3BA0_SET(v) (g_007A3BA0 = (v))
#endif
extern u8 g_007B4C40[500], g_007B4010[3000], g_007A4290[0xFCE4];
extern int g_007A3BA8[], g_007A3BAC[], g_007A3BB0[];
extern int g_007B4E48[], g_007B4E50;
extern int g_007B4E4C[];      /* the turn's scene step (+4) */
#ifdef SW2E_PC
extern ps2ptr g_0045D6B0_a;   /* (small data) */
#define g_0045D6B0 ((void *)PS2_PTR(g_0045D6B0_a))
#define g_0045D6B0_SET(v) (g_0045D6B0_a = PS2_ADDR(v))
#else
extern void *g_0045D6B0;
#define g_0045D6B0_a (*(ps2ptr *)&g_0045D6B0)
#define g_0045D6B0_SET(v) (g_0045D6B0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6B4_a;   /* (small data) */
#define g_0045D6B4 ((void *)PS2_PTR(g_0045D6B4_a))
#define g_0045D6B4_SET(v) (g_0045D6B4_a = PS2_ADDR(v))
#else
extern void *g_0045D6B4;
#define g_0045D6B4_a (*(ps2ptr *)&g_0045D6B4)
#define g_0045D6B4_SET(v) (g_0045D6B4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6B8_a;   /* (small data) */
#define g_0045D6B8 ((void *)PS2_PTR(g_0045D6B8_a))
#define g_0045D6B8_SET(v) (g_0045D6B8_a = PS2_ADDR(v))
#else
extern void *g_0045D6B8;
#define g_0045D6B8_a (*(ps2ptr *)&g_0045D6B8)
#define g_0045D6B8_SET(v) (g_0045D6B8 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6BC_a;   /* (small data) */
#define g_0045D6BC ((void *)PS2_PTR(g_0045D6BC_a))
#define g_0045D6BC_SET(v) (g_0045D6BC_a = PS2_ADDR(v))
#else
extern void *g_0045D6BC;
#define g_0045D6BC_a (*(ps2ptr *)&g_0045D6BC)
#define g_0045D6BC_SET(v) (g_0045D6BC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6C0_a;   /* (small data) */
#define g_0045D6C0 ((void *)PS2_PTR(g_0045D6C0_a))
#define g_0045D6C0_SET(v) (g_0045D6C0_a = PS2_ADDR(v))
#else
extern void *g_0045D6C0;
#define g_0045D6C0_a (*(ps2ptr *)&g_0045D6C0)
#define g_0045D6C0_SET(v) (g_0045D6C0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6A4_a;    /* (small data) two 0x67C-byte buffers */
#define g_0045D6A4 ((void *)PS2_PTR(g_0045D6A4_a))
#define g_0045D6A4_SET(v) (g_0045D6A4_a = PS2_ADDR(v))
#else
extern void *g_0045D6A4;
#define g_0045D6A4_a (*(ps2ptr *)&g_0045D6A4)
#define g_0045D6A4_SET(v) (g_0045D6A4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6A8_a;    /* (small data) two 0x67C-byte buffers */
#define g_0045D6A8 ((void *)PS2_PTR(g_0045D6A8_a))
#define g_0045D6A8_SET(v) (g_0045D6A8_a = PS2_ADDR(v))
#else
extern void *g_0045D6A8;
#define g_0045D6A8_a (*(ps2ptr *)&g_0045D6A8)
#define g_0045D6A8_SET(v) (g_0045D6A8 = (v))
#endif
extern const char g_004467F8[];          /* "emp_cq_main.c" */
#ifdef SW2E_PC
extern ps2ptr g_0043C5EC_a;   /* help lines */
#define g_0043C5EC ((const char *)PS2_PTR(g_0043C5EC_a))
#define g_0043C5EC_SET(v) (g_0043C5EC_a = PS2_ADDR(v))
#else
extern const char *g_0043C5EC[];
#define g_0043C5EC (g_0043C5EC[0])
#define g_0043C5EC_a (*(ps2ptr *)&g_0043C5EC)
#define g_0043C5EC_SET(v) (g_0043C5EC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C5F0_a;   /* help lines */
#define g_0043C5F0 ((const char *)PS2_PTR(g_0043C5F0_a))
#define g_0043C5F0_SET(v) (g_0043C5F0_a = PS2_ADDR(v))
#else
extern const char *g_0043C5F0[];
#define g_0043C5F0 (g_0043C5F0[0])
#define g_0043C5F0_a (*(ps2ptr *)&g_0043C5F0)
#define g_0043C5F0_SET(v) (g_0043C5F0 = (v))
#endif

int func_002F7D90(int n, int (*keep)(u32, int, int), int a, int b, int c, int p5);
void func_0011ED38(void *to, int value, int size);
void func_0011EB80(void *to, const void *from, int size);
float sqrtf(float x);        /* (VU0 vsqrt) */
void func_002D68F0(void);
void func_003A5E20(void);
void func_002C7310(int a, int x, int y, int w, int h, int b, int c);

int func_0030D150(void);
int func_0030D530(int side);
int func_0030DFA0(void);
void func_0030E090(int s);
void func_0030E100(void);
void func_0030E2D0(void);
void func_0030E200(int v);
void func_0030D8D0(void);
void func_0030DB70(void);
void func_0030EA60(void);
void func_0030EBB0(void);

/* 0x0030CCB0, 0xC bytes, matching. The officer table. */
u8 *func_0030CCB0(void)
{
    return g_007A3BA0;
}

/* 0x0030CCC0, 0xC bytes, matching. The force table. */
u8 *func_0030CCC0(void)
{
    return g_007A3B9C;
}

/* 0x0030CCD0, 0xC bytes, matching. The region table. */
u8 *func_0030CCD0(void)
{
    return g_007A3B98;
}

/* 0x0030CCE0, 0x78 bytes, matching. Clears the three game state blocks (regions, forces, officers). */
void func_0030CCE0(void)
{
    g_007A3B98_SET(g_007B4C40);
    g_007A3B9C_SET(g_007B4010);
    g_007A3BA0_SET(g_007A4290);
    func_0011ED38(g_007B4C40, 0, 500);
    func_0011ED38(g_007A3B9C, 0, 3000);
    func_0011ED38(g_007A3BA0, 0, 0xFCE4);
}

/* 0x0030CD60, 0x1C bytes, matching. */
void func_0030CD60(void)
{
    func_0030CCE0();
}

/* 0x0030CD80, 0x104 bytes, matching. Loads the game state from `data` (scenario or save), then resets the
 * officers' per-kind values and the edited officers. */
#pragma push
#pragma opt_propagation off
void func_0030CD80(u8 *data)
{
    int i, k;

    func_0011EB80(g_007A3B98, data, 500);
    func_0011EB80(g_007A3B9C, data + 500, 3000);
    func_0011EB80(g_007A3BA0, data + 0xDAC, 0xFCE4);
    func_0030ABC0();
    func_002F8C80();
    func_002F26F0();
    for (i = 0; i < 0x19F; i++) {
        for (k = 0; k < 0x35; k++)
            func_002F4980(i, k, 1);
    }
    for (i = 400; i < 0x19F; i++) {
        if (func_0039E650(i - 400) != 0)
            func_0039EB40(i - 400);
    }
}
#pragma pop

/* 0x0030CE90, 0x60 bytes, matching. Loads scenario `k`'s state (LINKDATA entry 0xA0 + `k`). */
void func_0030CE90(int k)
{
    u8 *d = func_001026D0(1, k + 0xA0, 0, 1, 0, 0, g_004467F8, 0x131);

    func_00102960(1);
    func_0030CD80(d);
    func_00102EC0(d);
}

/* 0x0030CEF0, 0x60 bytes, matching. Loads LINKDATA entry 0xAA for func_00390940's block. */
void func_0030CEF0(void)
{
    void *d = func_001026D0(1, 0xAA, 0, 1, 0, 0, g_004467F8, 0x143);

    PS2_STOREP(void *, ((u8 *)((u8 *)func_00390940()) + 0x8EC0), d);
    func_00102960(1);
}

/* 0x0030CF50, 0x1C bytes, matching. */
void func_0030CF50(u8 *data)
{
    func_0030CD80(data);
}

/* 0x0030CF70, 0x1C bytes, matching. */
void func_0030CF70(void)
{
    g_007A3BA8[0] = 0;
    g_007A3BAC[0] = 0;
    g_007A3BB0[0] = 0;
}

/* 0x0030CF90, 0x80 bytes, matching. Sets side `side`'s slot `k` to officer `i` (weapon, soldiers, most). */
void func_0030CF90(u32 side, u32 k, u32 i)
{
    func_00362110(side, k, func_002F27D0(i));
    func_00362220(side, k, func_002F3770(i));
    func_003621B0(side, k, func_002F38F0(i));
}

/* 0x0030D010, 0x84 bytes. Sets side `side`'s slots from officers `l` (`n`). */
void func_0030D010(int side, u32 *l, int n)
{
    int k;

    for (k = 0; k < n; l++, k++) {
        if (is_officer(*l))
            func_0030CF90(side, k, *l);
    }
}

/* 0x0030D0A0, 0x20 bytes, matching. Slot 6 (the leader?). */
void func_0030D0A0(int side, u32 i)
{
    func_0030CF90(side, 6, i);
}

/* 0x0030D0C0, 0x1C bytes, matching. */
u32 func_0030D0C0(int side)
{
    return func_003620E0(side, 6);
}

/* 0x0030D0E0, 0x20 bytes, matching. Slot 7. */
void func_0030D0E0(int side, u32 i)
{
    func_0030CF90(side, 7, i);
}

/* 0x0030D100, 0x1C bytes, matching. */
u32 func_0030D100(int side)
{
    return func_003620E0(side, 7);
}

/* 0x0030D120, 0x2C bytes, matching. */
void func_0030D120(int a, int b)
{
    func_003623E0(a);
    func_00362550(b);
}

/* 0x0030D150, 0x1C bytes, matching. The battle's region. */
int func_0030D150(void)
{
    return func_00362490();
}

/* 0x0030D170, 0x5C bytes, matching. The soldiers of side `side`'s six slots. */
int func_0030D170(u32 side)
{
    int k = 0;
    int s = 0;

    for (; k < 6; k++)
        s += func_00362260(side, k);
    return s;
}

/* 0x0030D1D0, 0xD4 bytes. A side's strength (0-10): its troops when attacking (`att`), plus the
 * square root of its soldiers in thousands (at most 10), doubled with `bonus`. */
int func_0030D1D0(int att, int bonus, int troops, int soldiers)
{
    int mul, s;

    if (att == 0)
        troops = 0;
    mul = bonus == 0 ? 1 : 2;
    s = (int)sqrtf((float)(soldiers / 1000));
    if (s < 10)
        troops += (int)sqrtf((float)(soldiers / 1000));
    else
        troops += 10;
    mul *= troops;
    return mul > 9 ? 10 : mul;
}

#pragma push
#pragma opt_propagation off
/* 0x0030D2B0, 0xBC bytes. Sets both sides' strengths. */
void func_0030D2B0(void)
{
    int w;
    int t;
    int side;
    int b;

#ifdef SW2E_PC
    w = (u32)func_00362570() < 4 ? 1 : 0;
#else
    w = (int)((u32)func_00362570() < 4 ? (void *)1 : (void *)0);
#endif
    for (side = 0; side < 2; side++) {
        b = func_0030D530(side);
        t = func_0030B090(func_0030D150());
        func_00362630(side, func_0030D1D0(w == side, b, t, func_0030D170(side)));
    }
}
#pragma pop

/* 0x0030D370, 0x78 bytes, matching. Whether both sides have a leader. */
int func_0030D370(void)
{
    int r = 0;

    if (is_officer(func_003620E0(0, 0)) && is_officer(func_003620E0(1, 0)))
        r = 1;
    return r;
}

/* 0x0030D3F0, 0x7C bytes, matching. Whether only side 0 has a leader. */
int func_0030D3F0(void)
{
    int r = 0;

    if (is_officer(func_003620E0(0, 0)) && (is_officer(func_003620E0(1, 0)) ^ 1))
        r = 1;
    return r;
}

/* 0x0030D470, 0xB8 bytes. Whether side `side` has a busy officer of its leader's force. */
int func_0030D470(int side)
{
    int k, o, ok;
    int f = func_002F4080(func_003620E0(side, 0));

    for (k = 0; k < 8; k++) {
        o = func_003620E0(side, k);
        ok = o >= 0;
        if (ok)
            ok = o < 0x19F;
        if (ok && func_002F4080(o) == f && func_002F3E70(o) != 0)
            return 1;
    }
    return 0;
}

/* 0x0030D530, 0x30 bytes, matching. Whether side `side`'s force has func_00327B70. */
int func_0030D530(int side)
{
    func_002F4080(func_003620E0(side, 0));
    return SLOT_USED() != 0;
}

/* 0x0030D560, 0x1C bytes, matching. */
int func_0030D560(int side)
{
    return func_0030D470(side);
}

#pragma push
#pragma opt_propagation off
/* 0x0030D580, 0x128 bytes, matching. Loads the battle results from `p`: region flags, officers' records,
 * the force table, then clamps soldiers to their most. */
void func_0030D580(u8 *p)
{
    u8 *g = func_0030CCD0();
    int k;

    for (k = 0; k < 0x19; k++, p += 8, g += 0x14)
        func_0011EB80(g + 0xC, p, 8);
    g = func_0030CCB0();
    for (k = 0; k < 0x19F; k++, p += 0x54, g += 0x9C)
        func_0011EB80(g + 0x48, p, 0x54);
    func_0011EB80(func_0030CCC0(), p, 3000);
    for (k = 0; k < 0x19F; k++) {
        if (func_002F2840(k) != 0 && func_002F3770(k) > func_002F38F0(k))
            func_002F3660(k, func_002F38F0(k));
    }
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0030D6B0, 0x114 bytes, matching. Saves the same into `p`, then the player's counts. */
void func_0030D6B0(u8 *p)
{
    u8 *g = func_0030CCD0();
    int k, f;

    for (k = 0; k < 0x19; k++, p += 8, g += 0x14)
        func_0011EB80(p, g + 0xC, 8);
    g = func_0030CCB0();
    for (k = 0; k < 0x19F; k++, p += 0x54, g += 0x9C)
        func_0011EB80(p, g + 0x48, 0x54);
    func_0011EB80(p, func_0030CCC0(), 3000);
    f = func_00327D50();
    func_00327750(func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0));
    func_00327DC0(func_002FB3B0(f));
    func_00327710(func_002F9060(f));
}
#pragma pop

/* 0x0030D7D0-0x0030D810, 8 bytes each. The loaded picture files. */
/* 0x0030D7D0, 0x8 bytes, matching. */
void *func_0030D7D0(void)
{
    return g_0045D6B0;
}
/* 0x0030D7E0, 0x8 bytes, matching. */
void *func_0030D7E0(void)
{
    return g_0045D6B4;
}
/* 0x0030D7F0, 0x8 bytes, matching. */
void *func_0030D7F0(void)
{
    return g_0045D6B8;
}
/* 0x0030D800, 0x8 bytes, matching. */
void *func_0030D800(void)
{
    return g_0045D6BC;
}
/* 0x0030D810, 0x8 bytes, matching. */
void *func_0030D810(void)
{
    return g_0045D6C0;
}

/* 0x0030D820, 0x40 bytes, matching. Loads LINKDATA entry 0x81. */
void func_0030D820(void)
{
    g_0045D6B0_SET(func_001026D0(1, 0x81, 0, 1, 0, 0, g_004467F8, 0x392));
}

/* 0x0030D860, 0x6C bytes, matching. Loads entries 0x81 and 0x39. */
void func_0030D860(void)
{
    g_0045D6B0_SET(func_001026D0(1, 0x81, 0, 1, 0, 0, g_004467F8, 0x39A));
    g_0045D6B8_SET(func_001026D0(1, 0x39, 0, 1, 0, 0, g_004467F8, 0x39C));
}

/* 0x0030D8D0, 0x10C bytes, matching. Loads entries 0x81, 0x82, 0x39, 0x36 and 0x37. */
void func_0030D8D0(void)
{
    g_0045D6B0_SET(func_001026D0(1, 0x81, 0, 1, 0, 0, g_004467F8, 0x3A5));
    func_00102960(1);
    g_0045D6B4_SET(func_001026D0(1, 0x82, 0, 1, 0, 0, g_004467F8, 0x3A9));
    func_00102960(1);
    g_0045D6B8_SET(func_001026D0(1, 0x39, 0, 1, 0, 0, g_004467F8, 0x3AD));
    func_00102960(1);
    g_0045D6BC_SET(func_001026D0(1, 0x36, 0, 1, 0, 0, g_004467F8, 0x3B0));
    g_0045D6C0_SET(func_001026D0(1, 0x37, 0, 1, 0, 0, g_004467F8, 0x3B1));
    func_002D6890();
}

/* 0x0030D9E0, 0x144 bytes, matching. Enters the conquest screens: everything when neither `a` nor `b`,
 * else the lighter set-ups. */
void func_0030D9E0(int a, int b)
{
    func_00374E20();
    func_0030E100();
    func_0030E2D0();
    func_0038C6F0();
    g_0045D6A4_SET(func_00102DB0(0x10, 0x67C));
    g_0045D6A8_SET(func_00102DB0(0x10, 0x67C));
    g_0045D6B0_SET(0);
    g_0045D6B4_SET(0);
    g_0045D6B8_SET(0);
    g_0045D6BC_SET(0);
    g_0045D6C0_SET(0);
    if (a == 0 && b == 0) {
        func_0030D8D0();
        func_003907B0();
        func_003A5C40(func_00327C00());
        func_003A5FA0(0, 1, 1, 1);
        func_003A7A10();
        func_003A7D90();
        func_003DA7F0();
        func_00375CF0();
        func_0039F840();
        func_0039F960();
        func_003DB120(10);
        func_003DC040();
    } else {
        if (a != 0)
            func_0030D820();
        if (b != 0)
            func_0030D860();
        func_003907B0();
        func_0039F840();
        func_003DB120(10);
        func_003DC040();
    }
}

/* 0x0030DB30, 0x1C bytes, matching. */
void func_0030DB30(int a)
{
    func_0030D9E0(a, 0);
}

/* 0x0030DB50, 0x20 bytes, matching. */
void func_0030DB50(void)
{
    func_0030D9E0(0, 1);
}

/* Frees a loaded file kept in `p`. */
#define FREE_FILE(p) do {               \
        if ((p) != 0) {                 \
            func_00102EC0(p);           \
            p##_SET(0);                 \
        }                               \
    } while (0)

/* 0x0030DB70, 0x94 bytes, matching. Frees the picture files. */
void func_0030DB70(void)
{
    func_002D68F0();
    FREE_FILE(g_0045D6C0);
    FREE_FILE(g_0045D6BC);
    FREE_FILE(g_0045D6B8);
    FREE_FILE(g_0045D6B4);
    FREE_FILE(g_0045D6B0);
}

/* 0x0030DC10, 0xFC bytes, matching. Leaves the conquest screens (`light` for the lighter set-up). */
void func_0030DC10(int light)
{
    func_003DB1B0();
    func_003DC080();
    if (light == 0) {
        func_003DA850();
        func_003A5E20();
        func_00390780();
        func_0030DB70();
    } else {
        func_00390780();
        FREE_FILE(g_0045D6B8);
        FREE_FILE(g_0045D6B4);
        FREE_FILE(g_0045D6B0);
    }
    FREE_FILE(g_0045D6A8);
    FREE_FILE(g_0045D6A4);
    func_00374E20();
    func_0030E100();
    func_0030E2D0();
    func_0038C6F0();
}

/* 0x0030DD10, 0x58 bytes, matching. */
void func_0030DD10(int a)
{
    if ((*g_007B4E4C) == 0x15)
        func_002FC630();
    else {
        func_002FC2D0();
        func_003236F0(a);
    }
    g_007B4E48[0] = 0;
}

/* 0x0030DD70, 0x34 bytes, matching. 8 when both sides have a leader, else 0. */
int func_0030DD70(void)
{
    int v = 0;

    if (func_0030D370() != 0)
        v = 8;
    return v;
}

/* 0x0030DDB0, 0x158 bytes, matching. Next turn step: an ending (6 win, 7 time out, 10 loss) shows its
 * event; else the step after the current one (wrapping after 0x1D). */
void func_0030DDB0(void)
{
    int end = func_0030DFA0();

    if (end == 6 || end == 7 || end == 10) {
        func_001AFFB0(0);
        func_003BA8C0(end);
        func_003BAB70(4);
        switch (end) {
        case 6:
            break;
        case 10:
            func_003BA8F0(0x2B, func_00327820(), -1, -1, -1);
            break;
        case 7:
            func_003BA8F0(0x29, func_00327820(), -1, -1, -1);
            break;
        }
        func_003B6CD0();
        (*g_007B4E4C) = 0x1E;
        return;
    }
    func_0030E090((*g_007B4E4C) + 1);
    if ((*g_007B4E4C) >= 0x1E) {
        (*g_007B4E4C) = 0;
        func_003A9170();
    }
    if ((*g_007B4E4C) == 0x10) {
        func_0039F960();
        if (func_0023A760(0xC) != 0) {
            func_00102960(1);
            func_0023A7D0(0xC);
        }
    }
}

/* 0x0030DF10, 0x88 bytes, matching. Whether every region is the player's or at war with it. */
int func_0030DF10(void)
{
    int r;
    int p = func_00327D50();

    for (r = 0; r < func_0030AB90(); r++) {
        int g = func_0030AFF0(r);

        if (g != p && func_002F9C90(p, g) != 3)
            return 0;
    }
    return 1;
}

/* 0x0030DFA0, 0xE8 bytes, matching. The game's end: 10 the player has no region left, 6 it holds them all
 * (or all others are at war with it), 7 time is up (2000 turns, or 200 with func_00327900). */
#pragma push
#pragma opt_propagation off
int func_0030DFA0(void)
{
    int end = 0, p = func_00327D50(), n = func_002FB3B0(p);

    if (n == 0) {
        if (end == 0)
            end = 10;
    } else if (n == func_0030AB90()) {
        if (end == 0)
            end = 6;
    } else if (func_0030DF10() != 0)
        end = 6;
    if (end == 0) {
        u32 t = func_00327140(func_00327C00(), func_00327C70());

        if (t > 2000 || (func_00327900() != 0 && func_00327C70() > 200)) {
            if (end == 0)
                end = 7;
        }
    }
    return end;
}
#pragma pop

/* 0x0030E090, 0x58 bytes, matching. Sets the turn step (0-0x20); steps 0x10 and 0x15 set up their menus. */
void func_0030E090(int s)
{
    if (s >= 0x21)
        return;
    (*g_007B4E4C) = s;
    if (s == 0x10)
        func_002FC560();
    if (s == 0x15)
        func_002FC660();
}

/* 0x0030E0F0, 0xC bytes, matching. */
int *func_0030E0F0(void)
{
    return g_007A4270;
}

/* 0x0030E100, 0x38 bytes, matching. Clears the pending event command. */
void func_0030E100(void)
{
    g_007A4270[0] = -1;
    g_007A4270[1] = -1;
    g_007A4270[2] = -1;
    g_007A4270[3] = -1;
    g_007A4270[4] = -1;
    g_007A4270[5] = 0;
}

/* 0x0030E140, 0xA4 bytes, matching. Starts event command `c` (officer `i`, values `a` and `b`). */
void func_0030E140(int c, u32 i, int a, int b)
{
    g_007A4270[0] = c;
    g_007A4270[1] = i;
    g_007A4270[2] = a;
    g_007A4270[3] = b;
    g_007A4270[4] = -1;
    g_007A4270[5] = 1;
    func_0032E8A0(0, i);
    func_0032E8A0(1, a);
    func_0032E8A0(2, b);
    func_00330320(c, 0);
    func_003D32C0(c);
}

/* 0x0030E1F0, 0xC bytes, matching. The pending command's state (0 none, 1 running, 2 answered). */
int func_0030E1F0(void)
{
    return g_007A4270[5];
}

/* 0x0030E200, 0xC bytes, matching. */
void func_0030E200(int v)
{
    g_007A4270[5] = v;
}

/* 0x0030E210, 0x30 bytes, matching. */
void func_0030E210(void)
{
    if (func_0032FF00() == 3)
        func_0032BB70();
}

/* 0x0030E240, 0x80 bytes, matching. Runs the pending command until it answers. */
void func_0030E240(void)
{
    int r = 5;

    func_0030E0F0();
    if (func_0032FF00() == 3)
        r = func_0032BC30();
    if (r != 5) {
        func_0032FEF0(0);
        func_0032F770(-1);
        func_00369A50();
        func_0032D150();
        func_0032FEF0(0);
        func_0030E200(2);
    }
}

/* 0x0030E2C0, 0xC bytes, matching. The notice. */
Notice *func_0030E2C0(void)
{
    return &g_007A3BC0;
}

/* 0x0030E2D0, 0xC0 bytes, matching. Clears the notice. */
void func_0030E2D0(void)
{
    int k;

    g_007A3BC0.kind = -1;
    g_007A3BC0.a = -1;
    g_007A3BC0.b = -1;
    g_007A3BC0.c = -1;
    g_007A3BC0.unknown_690 = -1;
    g_007A3BC0.step = 0;
    g_007A3BC0.phase = 0;
    g_007A3BC0.ready = 0;
    g_007A3BC0.count = 0;
    g_007A3BC0.unknown_69C = 0;
    for (k = 0; k < 0x19F; k++)
        g_007A3BC0.list[k] = -1;
}

/* 0x0030E390, 0x138 bytes, matching. Shows notice `kind` (values `a`-`c`, officers `l` (`n`) when given). */
void func_0030E390(int kind, int a, int b, int c, int *l, int n)
{
    int k;

    g_007A3BC0.kind = kind;
    g_007A3BC0.a = a;
    g_007A3BC0.b = b;
    g_007A3BC0.c = c;
    g_007A3BC0.unknown_690 = -1;
    g_007A3BC0.step = 0;
    g_007A3BC0.phase = 0;
    g_007A3BC0.ready = 1;
    g_007A3BC0.unknown_69C = 0;
    if (l != 0) {
        g_007A3BC0.count = n;
        for (k = 0; k < n; k++)
            g_007A3BC0.list[k] = *l++;
    }
}

/* 0x0030E4D0, 0xC bytes, matching. */
int func_0030E4D0(void)
{
    return g_007A3BC0.ready;
}

/* 0x0030E4E0, 0xC bytes, matching. */
void func_0030E4E0(int v)
{
    g_007A3BC0.ready = v;
}

/* 0x0030E4F0, 0x0030E500, 0x0030E510, 8 bytes each. Empty notice steps. */
/* 0x0030E4F0, 0x8 bytes, matching. */
void func_0030E4F0(void)
{
}

/* 0x0030E500, 0x8 bytes, matching. */
void func_0030E500(void)
{
}

/* 0x0030E510, 0x8 bytes, matching. */
void func_0030E510(void)
{
}

/* 0x0030E520, 0x34 bytes, matching. Draws the notice picture `a` / `b` at (0xA0, 0x60). */
void func_0030E520(void)
{
    Notice *n = func_0030E2C0();

    func_0037FB60(PS2_ADDR(g_0045D6B0), 0xA0, 0x60, n->a, n->b);
}

/* 0x0030E560, 0x8 bytes, matching. */
void func_0030E560(void)
{
}

/* 0x0030E570, 0x1C bytes, matching. */
void func_0030E570(void)
{
    func_0039B700();
}

/* 0x0030E590, 0x1C bytes, matching. */
void func_0030E590(void)
{
    func_0039B700();
}

/* 0x0030E5B0, 0x3C bytes, matching. Draws the picture file in phase 4. */
void func_0030E5B0(void)
{
    if (func_0030E2C0()->phase == 4)
        func_0032D3C0(PS2_ADDR(func_0030D7D0()));
}

/* 0x0030E5F0, 0x3C bytes, matching. The same. */
void func_0030E5F0(void)
{
    if (func_0030E2C0()->phase == 4)
        func_0032D3C0(PS2_ADDR(func_0030D7D0()));
}

/* 0x0030E630, 0xCC bytes, matching. Draws notice picture `a` (style 4, 0xC with `b`) at position 3, in
 * steps 3 and 4. */
void func_0030E630(void)
{
    Notice *n = func_0030E2C0();
    int a = n->a, b = n->b, *pos = func_003DB900(3), style;

    style = b == 0 ? 4 : 0xC;
    switch (n->step) {
    case 3:
        func_0037FB60(PS2_ADDR(func_0030D7D0()), pos[0], pos[1], a, style);
        break;
    case 4:
        func_0037FB60(PS2_ADDR(func_0030D7D0()), pos[0], pos[1], a, style);
        break;
    }
}

/* 0x0030E700, 0x8 bytes, matching. */
void func_0030E700(void)
{
}

/* 0x0030E710, 0x7C bytes, matching. Draws value `a` at position 2 in steps 0-2. */
void func_0030E710(void)
{
    Notice *n = func_0030E2C0();
    int *pos = func_003DB900(2), s = n->step;

    switch (s) {
    case 0: case 1: case 2:
        func_00380E80(PS2_ADDR(func_0030D7D0()), n->a, pos[0], pos[1]);
        break;
    }
}

/* 0x0030E790, 0x84 bytes, matching. Draws region `a` at position 0xE in steps 0-1; the help line always. */
void func_0030E790(void)
{
    Notice *n = func_0030E2C0();
    int *pos = func_003DB900(0xE);

    switch (n->step) {
    case 0:
    case 1:
        func_003D38A0(n->a, pos[0], pos[1], 0, pos[2], pos[3], pos[4], 1);
        break;
    }
    func_001A7DC0(g_0043C5EC, 0x80, 1);
}

/* 0x0030E820, 0x98 bytes, matching. Draws officer `a`'s portrait at (0xB4, 0x4A) in steps 0-1. */
void func_0030E820(void)
{
    Notice *n = func_0030E2C0();
    int *pos = func_003DB900(0xF);

    switch (n->step) {
    case 0: case 1:
        func_0037E480(PS2_ADDR(func_0030D7D0()), n->a, 0xB4, 0x4A, pos[4], func_00372580(n->a), 1, 1, 1);
        break;
    }
}

/* 0x0030E8C0, 0x34 bytes, matching. */
void func_0030E8C0(void)
{
    if (func_0030E2C0()->step == 7)
        func_0039B700();
}

/* 0x0030E900, 0x15C bytes, matching. Draws officer `list[a]`'s portrait at (0xB4, 0x4A) in steps 0-2
 * (with a help line in step 1). */
void func_0030E900(void)
{
    Notice *n = func_0030E2C0();
    int *pos = func_003DB900(8), s = n->step, i = n->list[n->a];

    switch (s) {
    case 0:
        func_0037E480(PS2_ADDR(func_0030D7D0()), i, 0xB4, 0x4A, pos[4], func_00372580(i), 0, 0, 1);
        break;
    case 2:
        func_0037E480(PS2_ADDR(func_0030D7D0()), i, 0xB4, 0x4A, pos[4], func_00372580(i), 0, 0, 1);
        break;
    case 1:
        func_0037E480(PS2_ADDR(func_0030D7D0()), i, 0xB4, 0x4A, pos[4], func_00372580(i), 0, 0, 1);
        func_001A7DC0(g_0043C5EC, 0x80, 1);
        break;
    }
}

/* 0x0030EA60, 0x144 bytes, matching. Draws the notice's officer list (one row each, `b` selected) and the
 * selected officer's portrait. */
void func_0030EA60(void)
{
    Notice *n = func_0030E2C0();
    int cnt = n->count;
    int pos[8];
    int k;
    int box;

    func_003DC180(0x10, 0, pos);
    func_002C7310(pos[0], 0x58, 0, 0xA6, cnt * 0x18 + 0x10, 0x80, 1);
    box = pos[0];
    for (k = 0; k < cnt; k++)
        func_00381FF0(PS2_ADDR(func_0030D7D0()), box, k * 0x18 + 0x60, n->list[k], n->b == k);
    func_003DC180(0x11, 0, pos);
    func_0037E9F0(PS2_ADDR(func_0030D7D0()), n->list[n->b], pos[0], 0x68, 0x80, 1);
    func_001A7DC0(g_0043C5F0, 0x80, 1);
    func_003838B0(PS2_ADDR(func_003725A0(0x60)), 1);
}

/* 0x0030EBB0, 0x19C bytes, matching. The same as a compact list (officer numbers as bytes). */
void func_0030EBB0(void)
{
    Notice *n = func_0030E2C0();
    int cnt = n->count, pos[6], k;
    u8 l[8];

    for (k = 0; k < cnt; k++)
        l[k] = n->list[k];
    func_003DC180(0x10, 0, pos);
#ifdef SW2E_PC
    func_003821E0(PS2_ADDR(func_0030D7D0()), n->b, pos[0], 0x50, PS2_ADDR(l), cnt);
#else
    func_003821E0(PS2_ADDR(func_0030D7D0()), n->b, pos[0], 0x50, l, cnt);
#endif
    func_003DC180(0x11, 0, pos);
    func_0037E950(PS2_ADDR(func_0030D7D0()), n->list[n->b], pos[0], 0x68, 0x80);
    func_001A7DC0(g_0043C5F0, 0x80, 1);
    func_003838B0(PS2_ADDR(func_003725A0(0x61)), 1);
}

/* 0x0030ED50, 0x70 bytes, matching. In step 1, the officer list (full rows for commands 0x3B-0x59, else
 * compact). */
void func_0030ED50(void)
{
    Notice *n = func_0030E2C0();

    int a = n->a;

    switch (n->step) {
    case 1:
        {
            int ok = 0;

            if (a < 0x3B)
                ;
            else if (a < 0x5A)
                ok = 1;
            if (ok)
                func_0030EA60();
            else
                func_0030EBB0();
        }
        break;
    }
}

/* The first controller (0x00500700, see scene_config.c). */
typedef struct {
    u8 unknown_00[0x4C];
    unsigned short pressed;  /* +0x4C */
    unsigned short held;     /* +0x4E */
    u8 unknown_50[0x14];
    u8 ready;                /* +0x64 bit 0 */
    u8 connected;            /* +0x65 bit 0 */
    u8 unknown_66[0x22];
} PadState;

extern PadState g_00500700[2];
#define pad1_ready() ((g_00500700[0].ready & 1) ? (g_00500700[0].connected & 1) == 1 : 0)
#define pad1_pressed() ((unsigned short)(pad1_ready() ? g_00500700[0].pressed : 0))

extern char g_007B4E60[];                /* the message text */
extern const char g_00446808[];          /* "%s" */

void func_0037DAD0(void *pic);
void func_0039F950(int v);
int func_0039B980(void);
void func_001204B0(char *out, const char *format, ...);   /* sprintf */
void func_00120928(char *to, const char *from);          /* strcpy */
int func_0032D9C0(void);

/* 0x0030EDC0, 0x228 bytes, matching. Draws the notice by its kind. */
void func_0030EDC0(void)
{
    switch (func_0030E2C0()->kind) {
    case 0:
        func_0037DAD0(g_0045D6B0);
        func_001A7DC0(g_0043C5EC, 0x80, 2);
        break;
    case 1: func_0030E570(); break;
    case 2: func_0030E590(); break;
    case 3: func_0030E5B0(); break;
    case 4: func_0030E5F0(); break;
    case 6: func_0030E630(); break;
    case 7: func_0030E700(); break;
    case 8: func_0030E710(); break;
    case 0xC: func_0030E790(); break;
    case 0xE: func_0030E820(); break;
    case 0x16: func_0030E8C0(); break;
    case 0x17: func_0030E900(); break;
    case 0x18: func_0030ED50(); break;
    case 0x19: func_0030E4F0(); break;
    case 0x1A: func_0030E500(); break;
    case 0x1B: func_0030E510(); break;
    case 0x1C: func_0030E520(); break;
    case 0x1D: func_0030E560(); break;
    }
}

/* 0x0030EFF0, 0x158 bytes, matching. Notice 0 (the turn's income?): a sound every other frame after 0x30
 * frames; OK skips to the end, then closes (kind 0 updates the gold shown). */
void func_0030EFF0(void)
{
    Notice *n = func_0030E2C0();
    u32 pressed = pad1_pressed();
    int t = ++n->unknown_69C;

    if (t < 0x4E) {
        if (t > 0x30 && t % 2 == 0)
            func_0023AD10(3, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (pressed & 0x40) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            n->unknown_69C = 0x4E;
        }
    } else if (pressed & 0x40) {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0030E4E0(0);
        if (n->kind == 0) {
            func_0039F950(func_002F9060(func_00327D50()));
            func_00376100(4, -1, -1);
        }
    }
}

/* 0x0030F150, 0x1C bytes, matching. */
void func_0030F150(void)
{
    func_0030EFF0();
}

/* 0x0030F170, 0x38 bytes, matching. Closes once func_0039B980 is not 2. */
void func_0030F170(void)
{
    func_0030E2C0();
    if (func_0039B980() != 2)
        func_0030E4E0(0);
}

/* 0x0030F1B0, 0x84 bytes, matching. Message 0x70 about force `f` (with the date). */
void func_0030F1B0(int f)
{
    char text[96];

    func_001204B0(text, (const char *)(func_00390760(0x70)), func_00372660(func_00327CC0()),
                  func_0030CB80(func_00327C80()), func_002F8DB0(f));
    func_00374EE0(PS2_ADDR(text));
}

/* 0x0030F240, 0xA0 bytes, matching. Notice: force `a` is destroyed (by `b`) once its message closes. */
void func_0030F240(void)
{
    Notice *n = func_0030E2C0();

    switch (n->step) {
    case 0:
        if (func_0039B980() != 2) {
            func_0030F1B0(n->a);
            n->step++;
        }
        break;
    case 1:
        if (func_00375B90() == 1) {
            func_0030E4E0(0);
            func_0030A030(n->a, n->b);
            n->step++;
        }
        break;
    }
}

#pragma push
#pragma opt_propagation off
/* 0x0030F2E0, 0x218 bytes, matching. Officer `i` succeeds dead leader `old`: made leader (records and
 * envoy roles cleared, placed again if its region is full), with event command 0x2A, then
 * message 0x6E / 0x6F. 0 once shown, else 5. */
int func_0030F2E0(u32 i, u32 old)
{
    char a[32], b[32];
    int res = 5;
    int f = func_002F4080(i), r;
    char *msg = g_007B4E60;

    if (func_0030E1F0() == 0) {
        func_002F3CF0(i, 3);
        func_002F8E80(f, i);
        if (func_002FB2A0(f) != 0)
            func_00327780(i);
        func_002F43C0(i, 0);
        func_002F4510(i, 0);
        func_00308600(i);
        r = func_002F5CC0(i);
        if (func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, r, 0, 1, 0) > 3) {
            func_002F5BE0(i, 0x19);
            func_00309130(i, f, r, 0);
        }
        func_0030E140(0x2A, i, -1, -1);
        return res;
    }
    if (func_0030E1F0() == 2) {
        func_0030E100();
        if (func_002FB2A0(f) != 0) {
            func_001204B0(a, g_00446808, func_002F2890(i));
            func_001204B0(b, g_00446808, func_002F2890(old));
            func_001204B0(msg, (const char *)(func_00390760(0x6E)), a, b);
        } else {
            func_001204B0(a, g_00446808, func_002F2890(old));
            func_001204B0(b, g_00446808, func_002F2890(i));
            func_001204B0(msg, (const char *)(func_00390760(0x6F)), a, b);
        }
        func_00374EE0(PS2_ADDR(msg));
        res = 0;
    }
    return res;
}
#pragma pop

extern u8 g_00417318[], g_00459500[];
/* 0x0030F500, 0x250 bytes, matching. The heir of dead leader `dead` for force `f`: for the computer the
 * officer most tied to him (then func_002F7550, then func_002F34E0, then the lowest number);
 * for the player the choice list opens (0x19F). -100 when there is no one. */
u32 func_0030F500(int f, u32 dead)
{
    int n;
    int best;
    int x;
    unsigned long long top;
    int k;
    u32 *o;
    unsigned long long v;

    o = func_002F7B10();
    best = 0x19F;
    if (func_002FB2A0(f) != 0) {
        n = func_002F7D90(0, (int (*)(u32, int, int))func_002F82F0, f, 0, 1, 0);
        if (n == 0)
            n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8340, f, 0, 0, 0);
        if (n != 0) {
            func_0032D300(0xC, PS2_ADDR(o), n);
            return 0x19F;
        }
        return -100;
    }
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    if (n == 0)
        return -100;
    top = 0;
    for (k = 0; k < n; k++, o++) {
        x = *o;
        v = func_002F77A0(x, dead) != 0 ? 0x80000000 : 0;
        v += func_002F77F0(x, dead) != 0 ? 0x40000000 : 0;
        v += func_002F78C0(x, dead) != 0 ? 0x20000000 : 0;
        v += func_002F3DC0(x) == 2 ? 0x10000000 : 0;
        v += (int)func_002F7550(x) << 20;
        v += (int)func_002F34E0(x);
        if (!is_officer(best) || top < v || (top == v && x < best)) {
            best = x;
            top = v;
        }
    }
    return best;
}

/* 0x0030F750, 0x444 bytes, matching. An officer's death, step `step` (returns the next; 8 = done):
 * 0 event command 0x29 (when `ask`), 1 its message (0x69-0x6C, or 0xC1 / 0xC2 when `quiet`),
 * 2 the officer is removed; a leader's force (3) gets an heir (4 the player's choice, 5 the
 * succession, 6 its message) or 7 falls. */
int func_0030F750(int step, u32 i, int quiet, int ask)
{
    char *msg = g_007B4E60;
    Notice *n = func_0030E2C0();
    char b[32], a[32];

    switch (step) {
    case 0:
        if (func_0030E1F0() == 0) {
            if (func_002F2840(i) == 0)
                return 8;
            if (ask != 0) {
                func_0030E140(0x29, i, -1, -1);
                return 1;
            }
            return 1;
        }
        break;
    case 1:
        if (func_0030E1F0() == 2 || ask == 0) {
            func_0030E100();
            if (quiet != 0) {
                func_001204B0(msg, (const char *)(func_00390760(func_002FB2A0(func_002F4080(i)) != 0 ? 0xC2 : 0xC1)),
                              func_002F2890(i));
                if (func_0023A760(0xB) != 0) {
                    func_00102960(1);
                    func_0023A7D0(0xB);
                }
            } else if (func_002F3DC0(i) == 0) {
                func_001204B0(msg, (const char *)(func_00390760(0x69)), func_002F2890(i),
                              func_0030ABF0(func_002F5CC0(i)));
            } else if (func_002F4080(i) == func_00327D50()) {
                func_001204B0(msg, (const char *)(func_00390760(0x6A)), func_002F2890(i),
                              func_0030ABF0(func_002F5CC0(i)));
                if (func_0023A760(10) != 0) {
                    func_00102960(1);
                    func_0023A7D0(10);
                }
            } else if (func_002F3E70(i) != 0) {
                func_001204B0(msg, (const char *)(func_00390760(0x6B)), func_002F2890(i));
            } else {
                func_00120928(b, func_002F8DB0(func_002F4080(i)));
                func_00120928(a, func_002F2890(i));
                func_001204B0(msg, (const char *)(func_00390760(0x6C)), a, b);
            }
            func_00374EE0(PS2_ADDR(msg));
            return 2;
        }
        break;
    case 2:
        if (func_00375B90() == 1) {
            int g, ok;

            func_0023AA40();
            g = func_002F4080(i);
            n->b = g;
            ok = g >= 0;
            if (ok)
                ok = g < func_0030AB90();
            if (ok)
                ok = i == func_002F8F20(g);
            if (ok)
                ok = func_002FB3B0(g) != 0;
            func_002F7610(i);
            return ok ? 3 : 8;
        }
        break;
    case 3: {
        int h = func_0030F500(n->b, i), ok;

        if (h == -100)
            return 7;
        ok = h >= 0;
        if (ok)
            ok = h < 0x19F;
        if (ok) {
            n->c = h;
            return 5;
        }
        return 4;
    }
    case 4:
        if (func_0032D9C0() == 1) {
            n->c = func_0032E760();
            return 5;
        }
        break;
    case 5:
        if (func_0030F2E0(n->c, i) == 0)
            return 6;
        break;
    case 6:
        if (func_00375B90() == 1)
            return 8;
        break;
    case 7:
        func_0030A030(n->b, 0x19);
        return 8;
    }
    return step;
}

/* 0x0030FBA0, 0x70 bytes, matching. Notice: the listed officers die, last first. */
void func_0030FBA0(void)
{
    Notice *n = func_0030E2C0();

    int i = n->count - 1;

    n->phase = func_0030F750(n->phase, n->list[i], 0, 1);
    if (n->phase == 8) {
        n->phase = 0;
        if (--n->count < 1)
            func_0030E4E0(0);
    }
}

/* 0x0030FC10, 0x50 bytes, matching. Notice: officer `a` dies (with the short message). */
void func_0030FC10(void)
{
    Notice *n = func_0030E2C0();

    n->phase = func_0030F750(n->phase, n->a, 1, 1);
    if (n->phase == 8) {
        n->phase = 0;
        func_0030E4E0(0);
    }
}

/* 0x0030FC60, 0x98 bytes, matching. Notice: event command `b` for officer `a`, closed once answered. */
void func_0030FC60(void)
{
    Notice *n = func_0030E2C0();

    switch (n->step) {
    case 0:
        if (func_0030E1F0() == 0) {
#ifndef SW2E_PC
            {
                /* the original callers here see the command as unsigned */
                void func_0030E140(u32, u32, int, int);

                func_0030E140(n->b, n->a, -1, -1);
            }
#else
            func_0030E140(n->b, n->a, -1, -1);
#endif
            n->step++;
        }
        break;
    case 1:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            func_0030E4E0(0);
        }
        break;
    }
}

/* 0x0030FD00, 0x270 bytes, matching. Notice: force `a` proposes a tie (`b` 0 alliance, else a truce?):
 * its leader asks (0x2E), the player answers (0x20 no / 0x1D yes); on yes the tie is made and
 * message 0x3C / 0x3D shown with the map. */
void func_0030FD00(void)
{
    Notice *n = func_0030E2C0();
    int a = n->a, b = n->b, pos[8], k, m;
    u32 lead = func_002F8F20(a);
    char *msg = g_007B4E60;

    switch (n->step) {
    case 0:
        func_0032EA80(b);
        func_0030E140(0x2E, lead, a, -1);
        n->step++;
        break;
    case 1:
        if (func_0030E1F0() == 2) {
            int yes = func_0030E0F0()[4];

            n->c = yes;
            func_0030E100();
            if (yes != 0)
                func_0030E140(0x1D, lead, a, -1);
            else
                func_0030E140(0x20, lead, a, -1);
            n->step++;
        }
        break;
    case 2:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            if (n->c != 0) {
                if (b == 0) {
                    k = 4;
                    m = 0x3C;
                } else {
                    k = 0xC;
                    m = 0x3D;
                }
                func_002FAEA0(a, func_00327D50(), k, 1);
                pos[0] = 0xA0;
                pos[1] = 0x60;
                func_003DB220(3, pos);
                func_003DB460(3, 2);
                func_001204B0(msg, (const char *)(func_00390760(m)), func_002F8DB0(a));
                func_00374EE0(PS2_ADDR(msg));
                n->step++;
            } else {
                func_0030E4E0(0);
            }
        }
        break;
    case 3:
        if (func_00375BF0() != 0 && func_00375B90() == 1) {
            func_003DB480(3, 2);
            n->c = 0;
            n->step++;
        }
        break;
    case 4:
        if (++n->c > 5)
            func_0030E4E0(0);
        break;
    }
}

/* 0x0030FF70, 0x164 bytes, matching. Notice: force `a` asks to break its tie with the player; on yes the
 * player's ties are cleared and the tie with `a` set to kind 3. */
void func_0030FF70(void)
{
    Notice *n = func_0030E2C0();
    int a = n->a;
    u32 lead = func_002F8F20(a);

    switch (n->step) {
    case 0:
        func_0032EA80(2);
        func_0030E140(0x2E, lead, a, -1);
        n->step++;
        break;
    case 1:
        if (func_0030E1F0() == 2) {
            int yes;

            func_0030E100();
            yes = func_0030E0F0()[4];
            n->c = yes;
            if (yes != 0)
                func_0030E140(0x1D, lead, a, -1);
            else
                func_0030E140(0x20, lead, a, -1);
            n->step++;
        }
        break;
    case 2:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            if (n->c != 0) {
                func_002FAFC0(func_00327D50());
                func_002FAEA0(a, func_00327D50(), 0, 3);
            }
            func_0030E4E0(0);
        }
        break;
    }
}

int func_00330650(int k);
int func_00120A40(const char *text);       /* strlen */

/* Shows the message text once built. */
#define SHOW() func_00374EE0(PS2_ADDR(g_007B4E60))
/* Whether the message box was closed with OK. */
#define CLOSED_OK() (func_00375BF0() != 0 && func_00375B90() == 1)

/* 0x003100E0, 0x2F8 bytes, matching. Notice: officer `b` asks to bring officer `a` over (message 0x71 as
 * a yes / no question); on yes event 6's command runs and `a` joins the player (message 0x72),
 * on no func_00321A20 records the refusal. */
void func_003100E0(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;
    int pos[8];
    char b[32], a[32];
    int r;

    switch (n->step) {
    case 0:
        pos[0] = 0x80;
        pos[1] = 0x38;
        func_003DB220(2, pos);
        func_003DB460(2, 2);
        func_00120928(b, func_002F2890(n->b));
        func_00120928(a, func_002F2890(n->a));
        func_001204B0(msg, (const char *)(func_00390760(0x71)), a, b);
        func_00375030(0x38, 0x11C, 400, 0x54, 0, PS2_ADDR(msg));
        n->step++;
        break;
    case 1:
        if (func_00375BF0() != 0) {
            r = func_00375B90();
            if (r == 2) {
                func_003DB480(2, 2);
                n->unknown_690 = 1;
                n->count = 0;
                n->step++;
            } else if (r == 3) {
                func_003DB480(2, 2);
                n->unknown_690 = 0;
                n->count = 0;
                n->step++;
            }
        }
        break;
    case 2:
        if (++n->count > 5) {
            if (n->unknown_690 == 1) {
                n->step++;
            } else {
                func_00321A20(n->a, n->b, n->c);
                func_002F3B30(n->a, 2);
                func_0030E4E0(0);
            }
        }
        break;
    case 3:
        func_0032E910(n->a);
        r = func_00330650(6);
        if (r != -1)
            func_0030E140(r, n->a, -1, -1);
        n->step++;
        break;
    case 4: {
        u32 lead;

        if (func_0030E1F0() == 2)
            func_0030E100();
        lead = func_002F8F20(func_002F4080(n->b));
        func_00120928(b, func_002F2890(n->a));
        func_00120928(a, func_002F8DB0(func_002F4080(lead)));
        func_001204B0(msg, (const char *)(func_00390760(0x72)), b, a);
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    }
    case 5:
        if (CLOSED_OK()) {
            u32 i = n->a, j = n->b;

            func_0030E4E0(0);
            func_00309C30(i, func_00327D50(), func_002F5CC0(j));
        }
        break;
    }
}

/* 0x003103E0, 0xE8 bytes, matching. The gold won by the player's officers of side 0 in the last battle. */
int func_003103E0(void)
{
    int s, k;

    if (func_0036B260() == 0)
        return 0;
    s = 0;
    for (k = 0; k < 8; k++) {
        int o = func_003620E0(0, k);
        int ok = 0;

        if (o < 0)
            goto no1;
        if (o < 0x19F)
            ok = 1;
no1:
        if (ok) {
            int g = func_002F4080(o);
            int ok2 = 0;

            if (g < 0)
                goto no2;
            if (g < func_0030AB90())
                ok2 = 1;
no2:
            if (ok2 && func_002FB2A0(g) != 0)
                s += func_0036BA20(0, k);
        }
    }
    return s;
}

/* 0x003104D0, 0x7A4 bytes, matching. Notice: the battle's result for the player (kind `a`, won `b`,
 * forces list[0] / list[1], region list[2]; messages 0xB1-0xBA, a capture (0xC0), the gold won
 * (0xBB, list[4] bonus) and the officers' limit (0x78)). */
void func_003104D0(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;
    int p, c8 = n->c, kind = n->a, won = n->b, f1 = n->list[0], f2 = n->list[1];
    int region = n->list[2], taken = n->list[3], gold = n->list[4];
    char a[28], b[32], c[32];             /* a: 28 bytes in the original frame */

    p = func_00327D50();

    msg[0] = 0;
    switch (n->step) {
    case 0: {
        int bonus = 0;

        switch (kind) {
        case 0: case 2:
            if (won != 0) {
                func_00120928(a, func_002F8DB0(p));
                func_00120928(b, func_002F8DB0(p));
                func_001204B0(msg, (const char *)(func_00390760(0xB1)), a, func_0030ABF0(region), b);
            } else {
                func_001204B0(msg, (const char *)(func_00390760(0xB3)), func_002F8DB0(p), func_0030ABF0(region));
            }
            break;
        case 4:
            if (won != 0) {
                func_001204B0(msg, (const char *)(func_00390760(0xB2)), func_002F8DB0(p), func_0030ABF0(region));
            } else {
                func_00120928(a, func_002F8DB0(p));
                func_00120928(b, func_002F8DB0(f1));
                func_001204B0(msg, (const char *)(func_00390760(0xB4)), a, b, func_0030ABF0(region));
            }
            break;
        case 1: case 3:
            if (won != 0) {
                func_00120928(a, func_002F8DB0(f1));
                func_00120928(b, func_002F8DB0(p));
                func_001204B0(msg, (const char *)(func_00390760(0xB5)), a, b, a, func_0030ABF0(region));
                bonus = 3000;
            } else {
                func_00120928(a, func_002F8DB0(f2));
                func_00120928(b, func_002F8DB0(p));
                func_001204B0(msg, (const char *)(func_00390760(0xB6)), a, b);
            }
            break;
        case 5:
            if (won != 0) {
                func_00120928(a, func_002F8DB0(f1));
                func_00120928(b, func_002F8DB0(p));
                func_001204B0(msg, (const char *)(func_00390760(0xB7)), a, b, func_0030ABF0(region));
                bonus = 1000;
            } else {
                func_00120928(a, func_002F8DB0(f1));
                func_00120928(b, func_002F8DB0(f2));
                func_00120928(c, func_002F8DB0(p));
                func_001204B0(msg, (const char *)(func_00390760(0xB8)), b, c, a, func_0030ABF0(region));
            }
            break;
        default:
            if (c8 != 0) {
                func_00120928(a, func_002F8DB0(f1));
                func_00120928(b, func_002F8DB0(f2));
                func_001204B0(msg, (const char *)(func_00390760(0xB9)), a, b, func_0030ABF0(region), a);
            } else {
                func_00120928(a, func_002F8DB0(f1));
                func_00120928(b, func_002F8DB0(f2));
                func_001204B0(msg, (const char *)(func_00390760(0xBA)), a, b, func_0030ABF0(region));
            }
            break;
        }
        n->list[4] = bonus;
        if (func_00120A40(msg) != 0) {
            func_00374EE0(PS2_ADDR(msg));
            n->step++;
            func_003A9510(&region, 1, 0);
            func_003A9010(1);
        } else {
            n->step += 2;
        }
        break;
    }
    case 1:
        if (CLOSED_OK()) {
            n->step++;
            func_003A9610();
        }
        break;
    case 2:
        if (taken != 0) {
            func_00120928(a, func_002F8DB0(f1));
            func_00120928(b, func_002F8DB0(f2));
            func_001204B0(msg, (const char *)(func_00390760(0xC0)), b, a);
            func_00374EE0(PS2_ADDR(msg));
            func_003A9510(&region, 1, 0);
            func_003A9010(1);
            n->step++;
        } else {
            n->step += 2;
        }
        break;
    case 3:
        if (CLOSED_OK()) {
            func_003A9610();
            n->step++;
        }
        break;
    case 4:
        if (gold != 0) {
            int s = func_003103E0() / 100 * 100;

            gold += s < 2000 ? s : 2000;
            func_002F90D0(p, gold / 10);
            func_001204B0(msg, (const char *)(func_00390760(0xBB)), func_002F8DB0(f1), func_0030CB80(gold));
            func_00374EE0(PS2_ADDR(msg));
            n->step++;
        } else {
            n->step += 2;
        }
        break;
    case 5:
        if (CLOSED_OK()) {
            func_0039F960();
            n->step++;
        }
        break;
    case 6:
        if (func_00320F10() != 0) {
            int lim = func_00327E50();

            func_001204B0(msg, (const char *)(func_00390760(0x78)), func_002F8DB0(func_00327D50()), func_0030CB80(lim));
            func_00374EE0(PS2_ADDR(msg));
            n->step++;
        } else {
            n->step += 2;
        }
        break;
    case 7:
        if (CLOSED_OK())
            n->step++;
        break;
    case 8:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00310C80, 0x10C bytes, matching. Notice: message 0x61 for each listed force in turn. */
void func_00310C80(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;

    switch (n->step) {
    case 0:
        func_001204B0(msg, (const char *)(func_00390760(0x61)), func_002F8DB0(n->list[n->a]));
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    case 1:
        if (CLOSED_OK()) {
            if (++n->a >= n->count)
                n->step++;
            else
                n->step = 0;
        }
        break;
    case 2:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00310D90, 0xC4 bytes, matching. Notice: message `a`. */
void func_00310D90(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;

    switch (n->step) {
    case 0:
        func_001204B0(msg, (const char *)(func_00390760(n->a)));
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    case 1:
        if (CLOSED_OK())
            n->step++;
        break;
    case 2:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00310E60, 0x1AC bytes, matching. The season's notice (season `a`, 0-4): its sound, the map window
 * and its message (0x62-0x68). */
void func_00310E60(void)
{
    Notice *n = func_0030E2C0();
    int s;
    int pos[5];
    int m;
    char *msg = g_007B4E60;

#ifdef SW2E_PC
    s = 0;
    m = 0;
#endif
    switch (n->a) {
    case 4: s = 4; break;
    case 1: s = 1; break;
    case 2: s = 2; break;
    case 0: s = 0; break;
    case 3: s = 3; break;
    }
    if (func_0023A760(s) != 0) {
        func_00102960(1);
        func_0023A7D0(s);
    }
    pos[1] = 0x60;
    pos[0] = 0x80;
    pos[2] = 0x100;
    pos[4] = 0x80;
    pos[3] = 0xC0;
    func_003DB220(0xE, pos);
    func_003DB460(0xE, 5);
    switch (n->a) {
    case 4: m = 0x62; break;
    case 1:
        if (n->b == 0)
            m = 0x65;
        else
            m = 0x64;
        break;
    case 2: m = 0x66; break;
    case 0: m = 0x67; break;
    case 3: m = 0x68; break;
    }
    func_001204B0(msg, (const char *)(func_00390760(m)));
    func_00374EE0(PS2_ADDR(msg));
    n->step = 1;
}

/* 0x00311010, 0xE4 bytes, matching. Colours the map: the listed regions in their force's colour, the
 * others plain. */
void func_00311010(void)
{
    Notice *n = func_0030E2C0();
    int r, k;

    func_003A7C10();
    for (r = 0; r < func_0030AB90(); r++) {
        int found = 0;

        for (k = 0; k < n->count; k++) {
            if (n->list[k] == r)
                found = 1;
        }
        if (found) {
            func_003A78E0(r, func_002F9990(func_0030AFF0(r)), 1);
            func_003A80F0(r, 1);
        } else {
            func_003A8000(r);
        }
    }
    func_003A80A0(1);
}

/* 0x00311100, 0x68 bytes, matching. Season notice step 1: once closed, the map. */
void func_00311100(void)
{
    Notice *n = func_0030E2C0();

    if (CLOSED_OK()) {
        func_003DB480(0xE, 5);
        func_0023AA40();
        func_00311010();
        n->step = 2;
    }
}

/* 0x00311170, 0xF0 bytes, matching. The season notice. */
void func_00311170(void)
{
    int s = func_0030E2C0()->step;

    switch (s) {
    case 0:
        func_00310E60();
        break;
    case 1:
        func_00311100();
        break;
    case 2:
        if (pad1_pressed() & 0x40) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_003A80A0(0);
            func_003A7D90();
            func_0030E4E0(0);
        }
        break;
    }
}

extern int g_00414B50[3][3];             /* by training command: the three stats it may raise */
extern int g_00414B80[];                 /* by stat: the skill that helps it */
extern int g_00446900[3][12];            /* by training command: the skills it cannot teach */
extern const char *g_0042D3E0[];         /* skill names ("Vitality", ...) */
#ifdef SW2E_PC
extern ps2ptr g_0045CFE8_a;                 /* (small data) a text buffer */
#define g_0045CFE8 ((char *)PS2_PTR(g_0045CFE8_a))
#define g_0045CFE8_SET(v) (g_0045CFE8_a = PS2_ADDR(v))
#else
extern char *g_0045CFE8;
#define g_0045CFE8_a (*(ps2ptr *)&g_0045CFE8)
#define g_0045CFE8_SET(v) (g_0045CFE8 = (v))
#endif

int func_002FBE80(int f);

/* Whether `a` is within `lo`..`hi` - 1. */
static inline int in_span(int a, int lo, int hi)
{
    return a >= lo && a < hi;
}

/* 0x00311260, 0x118 bytes, matching. Notice: the command's help message (0xAB for commands 0x3B-0x59,
 * 0x12F for 0x5A-0x62 and 0x65, else 0xAA) in the window. */
void func_00311260(void)
{
    Notice *n = func_0030E2C0();
    int pos[5], a, m;

    switch (n->step) {
    case 0:
        a = n->a;
        if (in_span(a, 0x3B, 0x5A))
            m = 0xAB;
        else {
            int ok = in_span(a, 0x5A, 0x63);

            if (!ok)
                ok = a == 0x65;
            if (ok)
                m = 0x12F;
            else
                m = 0xAA;
        }
        func_00374EE0(PS2_ADDR(func_00390760(m)));
        pos[4] = 0x80;
        func_003DB220(0xF, pos);
        func_003DB460(0xF, 5);
        n->step++;
        break;
    case 1:
        if (CLOSED_OK()) {
            func_003DB480(0xF, 5);
            func_0030E4E0(0);
        }
        break;
    }
}

/* 0x00311380, 0x104 bytes, matching. Notice: the officers' limit (message 0x78). */
void func_00311380(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;

    switch (n->step) {
    case 0: {
        int lim = func_00327E50();

        func_001204B0(msg, (const char *)(func_00390760(0x78)), func_002F8DB0(func_00327D50()), func_0030CB80(lim));
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    }
    case 1:
        if (CLOSED_OK())
            n->step++;
        break;
    case 2:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00311490, 0x1D4 bytes, matching. Notice: officer `a`'s two messages (0x73, then 0x75 for `b` 4, else
 * 0x74 with `b` / 4). */
void func_00311490(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;
    u32 i = n->a;
    int b = n->b;

    switch (n->step) {
    case 0:
        func_001204B0(msg, (const char *)(func_00390760(0x73)), func_002F2890(i));
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    case 1:
        if (CLOSED_OK())
            n->step++;
        break;
    case 2:
        if (b == 4)
            func_001204B0(msg, (const char *)(func_00390760(0x75)), func_002F2890(i));
        else
            func_001204B0(msg, (const char *)(func_00390760(0x74)), func_002F2890(i), func_0030CB80(b / 4));
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    case 3:
        if (CLOSED_OK())
            n->step++;
        break;
    case 4:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00311670, 0x98 bytes, matching. Runs the success / failure form of event command `c` (0x28-0x2A only;
 * other commands do nothing). */
void func_00311670(int c, int ok)
{
    if (c < 0x28 || c > 0x2A)
        return;
        switch (c) {
        case 0x28:
            c = 0x69;
            if (!ok)
                c = 0x6A;
            break;
        case 0x29:
            c = 0x72;
            if (!ok)
                c = 0x73;
            break;
        case 0x2A:
            c = 0x61;
            if (!ok)
                c = 0x62;
            break;
        }
        func_0030E140(c, -1, -1, -1);
}

/* 0x00311710, 0xB0 bytes, matching. Raises officer `i`'s stat `s` (0-7) by `v`. */
void func_00311710(u32 i, int s, int v)
{
    switch (s) {
    case 0: func_002F3A60(i, v); break;
    case 1: func_002F4CB0(i, v); break;
    case 2: func_002F5480(i, v); break;
    case 3: func_002F4FD0(i, v); break;
    case 4: func_002F52F0(i, v); break;
    case 5: func_002F5610(i, v); break;
    case 6: func_002F4E40(i, v); break;
    case 7: func_002F5160(i, v); break;
    }
}

/* Officer `i`'s stat `s` and its limit (0x15E / 0xFA when func_002F59A0), inlined with the
 * results kept in the caller's variables. */
#define STAT_AND_LIMIT(i, s, v, lim)                                                               \
    switch (s) {                                                                                   \
    case 0: v = func_002F39F0(i); lim = func_002F59A0(i) ? 0x15E : func_002F5D30(i); break;        \
    case 1: v = func_002F4C40(i); lim = func_002F59A0(i) ? 0x15E : func_002F5E80(i); break;        \
    case 2: v = func_002F5410(i); lim = func_002F59A0(i) ? 0xFA : func_002F6510(i); break;         \
    case 3: v = func_002F4F60(i); lim = func_002F59A0(i) ? 0xFA : func_002F6120(i); break;         \
    case 4: v = func_002F5280(i); lim = func_002F59A0(i) ? 0xFA : func_002F63C0(i); break;         \
    case 5: v = func_002F55A0(i); lim = func_002F59A0(i) ? 0xFA : func_002F6660(i); break;         \
    case 6: v = func_002F4DD0(i); lim = func_002F59A0(i) ? 0xFA : func_002F5FD0(i); break;         \
    case 7: v = func_002F50F0(i); lim = func_002F59A0(i) ? 0xFA : func_002F6270(i); break;         \
    }

typedef struct { int r[3][3]; } Rows_3117C0;   /* (copied as one object) */

/* 0x003117C0, 0x470 bytes, matching. Training command `c` (0x24-0x2A; 0x27 picks a row at random) for
 * officer `i` with `bonus`: one of the row's stats below its limit, raised by 1 + `bonus` +
 * chance (its helping skill) + the force's value / 300 + 0-1 (message 0x2C). 0 when none. */
int func_003117C0(u32 i, int c, int bonus)
{
    int ok[4];
    Rows_3117C0 row;
    int n, k, s, v, lim, *r;
    int lv, fv, luck, gain;

#ifdef SW2E_PC
    v = 0;
    lim = 0;
#endif
    row = *(Rows_3117C0 *)g_00414B50;
    switch (c) {
    case 0x24: case 0x28: k = 0; break;
    case 0x25: case 0x29: k = 1; break;
    case 0x26: case 0x2A: k = 2; break;
    case 0x27: k = func_0030CB00(3); break;
#ifdef SW2E_PC
    default: k = 0; break;
#endif
    }
    n = 0;
    r = row.r[k];
    for (s = 0; s < 3; s++) {
        STAT_AND_LIMIT(i, r[s], v, lim);
        if (v < lim)
            ok[n++] = s;
    }
    if (n == 0)
        return 0;
    s = r[ok[func_0030CB00(n)]];
    lv = func_002F47A0(i, g_00414B80[s]);
    fv = func_002FABC0(func_002F4080(i)) / 300;
    luck = 0;
    if (func_0030CB50((lv + 1) * 0x14) != 0)
        luck = 1;
    gain = luck + (bonus + 1 + fv) + func_0030CB00(2);
    if (gain == 0)
        return 0;
    func_001204B0(g_0045CFE8, (const char *)(func_00390760(0x2C)), func_002F2890(i), func_00372FF0(s), func_0030CB80(gain));
    func_00374EE0(PS2_ADDR(g_0045CFE8));
    func_00311710(i, s, gain);
    return 1;
}
/* 0x00311C30, 0x8C bytes, matching. Whether training command `c` cannot teach skill `k`. */
int func_00311C30(int c, int k)
{
    int row = 0, j;

    switch (c) {
    case 0x24: case 0x28: row = 0; break;
    case 0x25: case 0x29: row = 1; break;
    case 0x26: case 0x2A: row = 2; break;
    }
    for (j = 0; j < 12; j++) {
        if (k == g_00446900[row][j])
            return 1;
    }
    return 0;
}

/* 0x00311CC0, 0x2AC bytes, matching. Skill training: officer `i` learns a skill (level + 1) that teacher
 * `t` or its force knows better (command 0x27 any, others not their excluded skills nor
 * level 4; skill 0x27 needs func_002FBE80), by chance (90% at least); message 0x2B. */
int func_00311CC0(u32 i, u32 t, int c)
{
    char *msg = g_007B4E60;
    int cand[40];
    int n, k, best, my, pct, fv, lv, any;

    any = 0;
    if (c == 0x27)
        any = 1;
    n = 0;
    for (k = 0; k < 0x28; k++) {
        int b;

        if (!any && func_00311C30(c, k) != 0)
            continue;
        best = func_002F47A0(t, k);
        b = func_002FA9E0(func_002F4080(i), k);
        if (best == 0 && b == 0)
            continue;
        best = b < best ? best : b;
        my = func_002F47A0(i, k);
        if (my >= best)
            continue;
        if (!any && my == 4)
            continue;
        if (k == 0x27) {
            if (func_002FBE80(func_002F4080(i)) == 0)
                continue;
            if (my != 0)
                continue;
        }
        if (my < func_0030AB50(k) && best != 0)
            cand[n++] = k;
    }
    if (n == 0)
        return 0;
    k = cand[func_0030CB00(n)];
    fv = func_002FABC0(func_002F4080(i)) / 0x14;
    pct = func_002F47A0(i, 0x23) + 1;
    pct = (pct + 1) * 10;
    pct += fv;
    if (pct < 0x5A)
        pct = 0x5A;
    if (func_0030CB50(pct) != 0) {
        lv = func_002F47A0(i, k) + 1;
        func_001204B0(msg, (const char *)(func_00390760(0x2B)), func_002F2890(i), g_0042D3E0[k], func_0030CB80(lv));
        func_00374EE0(PS2_ADDR(msg));
        func_002F4820(i, k, lv);
        return 1;
    }
    return 0;
}

/* 0x00311F70, 0x11C bytes, matching. The training's closing message: 0x32 for commands outside
 * 0x24-0x27, else when nothing was learned 0x2D-0x30 with both officers. 0 when there is none. */
int func_00311F70(u32 i, u32 j, int any, int c)
{
    char *msg = g_007B4E60;
    char a[32], b[32];
    int m = -1;

    if (c >= 0x24 && c < 0x28) {
        if (any != 0)
            return 0;
        switch (c) {
        case 0x24: m = 0x2D; break;
        case 0x25: m = 0x2E; break;
        case 0x26: m = 0x2F; break;
        case 0x27: m = 0x30; break;
        }
        func_00120928(a, func_002F2890(i));
        func_00120928(b, func_002F2890(j));
        func_001204B0(msg, (const char *)(func_00390760(m)), a, b);
        func_00374EE0(PS2_ADDR(msg));
        return 1;
    }
    func_00374EE0(PS2_ADDR(func_00390760(0x32)));
    return 1;
}

/* 0x00312090, 0x370 bytes, matching. Notice: a training command `a` (succeeded `b`) for the listed
 * officers: its event, then each officer's stat training (the two teachers list[4] / list[5]
 * get a bonus), then skill training between list[4] and list[5], then the closing message.
 * Uses list[6]-list[10] as counters. */
void func_00312090(void)
{
    Notice *n = func_0030E2C0();
    int ok = n->b, c = n->a, *idx = &n->list[6], *idx2 = &n->list[7];
    int cnt = n->list[8], cnt2 = n->list[9], bonus = 0;

    switch (n->step) {
    case 0:
        func_00311670(c, ok);
        n->list[8] = 4;
        if (c < 0x28 || c > 0x2A)
            n->list[8] = 1;
        n->list[9] = 2;
        if (c < 0x28 || c > 0x2A)
            n->list[9] = 1;
        else if (ok == 0)
            n->list[9] = 1;
        n->list[10] = 0;
        *idx = 0;
        *idx2 = 0;
        n->step++;
        break;
    case 1: {
        u32 i;

        if (func_0030E1F0() == 2)
            func_0030E100();
        i = n->list[*idx];
        if (c >= 0x28 && c < 0x2B) {
            if (i == (u32)n->list[4])
                bonus = 2;
            else if (i == (u32)n->list[5])
                bonus = 1;
        }
        if (func_003117C0(i, c, bonus) != 0) {
            n->list[10] = 1;
            n->step++;
        } else {
            if (++*idx >= cnt)
                n->step += 2;
        }
        break;
    }
    case 2:
        if (CLOSED_OK()) {
            if (++*idx >= cnt)
                n->step++;
            else
                n->step = 1;
        }
        break;
    case 3: {
        u32 i, t;

        if (*idx2 == 0) {
            i = n->list[4];
            t = n->list[5];
        } else {
            i = n->list[5];
            t = n->list[4];
        }
        if (func_00311CC0(i, t, c) != 0) {
            n->list[10] = 1;
            n->step++;
        } else {
            if (++*idx2 >= cnt2)
                n->step += 2;
        }
        break;
    }
    case 4:
        if (CLOSED_OK()) {
            if (++*idx2 >= cnt2)
                n->step++;
            else
                n->step = 3;
        }
        break;
    case 5:
        if (func_00311F70(n->list[4], n->list[5], n->list[10], c) != 0)
            n->step++;
        else
            n->step += 2;
        break;
    case 6:
        if (CLOSED_OK())
            n->step++;
        break;
    case 7:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00312400, 0x190 bytes, matching. Notice: force `b`'s leader event (command 0x2B), then its regions on
 * the map with message 0x5E. */
void func_00312400(void)
{
    int lead;
    char *msg = g_007B4E60;
    Notice *n = func_0030E2C0();
    int f = n->b, reg[28];

    if (!is_force(f))
        return;
    lead = func_002F8F20(f);
    if (!is_officer(lead))
        return;
    switch (n->step) {
    case 0:
        func_0030E140(0x2B, lead, -1, -1);
        n->step++;
        break;
    case 1:
        func_0030E100();
        func_003A9510(reg, func_002FB320(f, reg), 0);
        func_001204B0(msg, (const char *)(func_00390760(0x5E)), func_002F2A30(lead));
        func_00374EE0(PS2_ADDR(msg));
        n->step++;
        break;
    case 2:
        if (CLOSED_OK()) {
            func_003A9610();
            n->step++;
        }
        break;
    case 3:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00312590, 0xC4 bytes, matching. Notice: event command 0x68 / 0x71 / 0x60 (by `a` 0x28 / 0x29 /
 * other), closed once answered. */
void func_00312590(void)
{
    Notice *n = func_0030E2C0();

    switch (n->step) {
    case 0:
        if (func_0030E1F0() == 0) {
            int c;

            if (n->a == 0x28)
                c = 0x68;
            else if (n->a == 0x29)
                c = 0x71;
            else
                c = 0x60;
            func_0030E140(c, -1, -1, -1);
            n->step++;
        }
        break;
    case 1:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            func_0030E4E0(0);
        }
        break;
    }
}

/* 0x00312660, 0x18C bytes, matching. Notice: region `a` rises (event 0x2C, or 0x3D with `b`), message 0x49
 * with the region shown. */
void func_00312660(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;
    int r = n->a, b = n->b;

    switch (n->step) {
    case 0:
        if (func_0030E1F0() == 0) {
            int c = 0x2C;

            if (b != 0)
                c = 0x3D;
            func_0030E140(c, -1, -1, -1);
        }
        func_003A9510(&r, 1, 0);
        n->step++;
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        func_001204B0(msg, (const char *)(func_00390760(0x49)), func_0030ABF0(r));
        func_00374EE0(PS2_ADDR(msg));
        if (func_0023A760(5) != 0) {
            func_00102960(1);
            func_0023A7D0(5);
        }
        n->step++;
        break;
    case 2:
        if (CLOSED_OK()) {
            func_0023AA40();
            func_003A9610();
            n->step++;
        }
        break;
    case 3:
        func_0030E4E0(0);
        break;
    }
}

/* 0x003127F0, 0x184 bytes, matching. Notice: officer `a` in region `b` (event 0x2B, message 0x52). */
void func_003127F0(void)
{
    Notice *n = func_0030E2C0();
    u32 i = n->a;
    char *msg = g_007B4E60;
    int r = n->b;

    switch (n->step) {
    case 0:
        if (func_0030E1F0() == 0)
            func_0030E140(0x2B, i, -1, -1);
        func_003A9510(&r, 1, 0);
        n->step++;
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        func_001204B0(msg, (const char *)(func_00390760(0x52)), func_002F2890(i));
        func_00374EE0(PS2_ADDR(msg));
        if (func_0023A760(0xE) != 0) {
            func_00102960(1);
            func_0023A7D0(0xE);
        }
        n->step++;
        break;
    case 2:
        if (CLOSED_OK()) {
            func_0023AA40();
            func_003A9610();
            n->step++;
        }
        break;
    case 3:
        func_0030E4E0(0);
        break;
    }
}

/* 0x00312980, 0x4F0 bytes, matching. Notice: officer `a` rebels in region `b` (events 0x2B and 0x2D,
 * messages 0x4B and 0x4C); a new force rises with the listed officers, the region's other
 * officers flee to the player's home (message 0xC7). */
void func_00312980(void)
{
    Notice *n = func_0030E2C0();
    u32 i = n->a;
    char *msg = g_007B4E60;
    int r = n->b, p = func_00327D50(), rest[7], m, k, j, cnt;
    char b[32], a[32];
    u32 *o;

    switch (n->step) {
    case 0:
        if (func_0030E1F0() == 0)
            func_0030E140(0x2B, i, -1, -1);
        func_003A9510(&r, 1, 0);
        n->step++;
        break;
    case 1:
        if (func_0030E1F0() == 2)
            func_0030E100();
        func_00120928(b, func_0030ABF0(r));
        func_00120928(a, func_002F2890(i));
        func_001204B0(msg, (const char *)(func_00390760(0x4B)), a, b);
        func_00374EE0(PS2_ADDR(msg));
        if (func_0023A760(5) != 0) {
            func_00102960(1);
            func_0023A7D0(5);
        }
        n->step++;
        break;
    case 2:
        if (CLOSED_OK()) {
            func_0023AA40();
            if (func_0030E1F0() == 0)
                func_0030E140(0x2D, i, -1, -1);
            n->step++;
        }
        break;
    case 3:
        if (func_0030E1F0() == 2)
            func_0030E100();
        func_00120928(b, func_0030ABF0(r));
        func_00120928(a, func_002F2890(i));
        func_001204B0(msg, (const char *)(func_00390760(0x4C)), a, b);
        func_00374EE0(PS2_ADDR(msg));
        if (func_0023A760(0xE) != 0) {
            func_00102960(1);
            func_0023A7D0(0xE);
        }
        n->step++;
        break;
    case 4:
        if (CLOSED_OK()) {
            func_0023AA40();
            func_003A9610();
            n->step++;
        }
        break;
    case 5:
        m = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, r, 0, 0, 0);
        o = func_002F7B10();
        cnt = 0;
        for (k = 0; k < m; k++, o++) {
            int x = *o, found;

            if (x == (int)i)
                continue;
            found = 0;
            for (j = 0; j < n->count; j++) {
                if (x == n->list[j]) {
                    found = 1;
                    break;
                }
            }
            if (!found)
                rest[cnt++] = x;
        }
        func_0030A870(1, i, r, (unsigned int *)(n->list), n->count, 1);
        for (k = 0; k < cnt; k++)
            n->list[k] = rest[k];
        n->count = cnt;
        if (cnt == 0) {
            n->step += 3;
        } else {
            func_00374EE0(PS2_ADDR(func_00390760(199)));
            n->step++;
        }
        break;
    case 6:
        if (CLOSED_OK()) {
            func_0023AA40();
            func_003986E0(func_002FB2D0(p), -1, n->list, n->count);
            n->step++;
        }
        break;
    case 7:
        if (func_0039B980() != 2)
            n->step++;
        break;
    case 8:
        func_0030E4E0(0);
        break;
    }
}

/* A command record (0x20 bytes, 100 of them at 0x00446AD0). */
typedef struct {
    int group;               /* +0x00 */
    int unknown_04;          /* +0x04 */
    int unknown_08;          /* +0x08 */
    int unknown_0C;          /* +0x0C */
    int unknown_10;          /* +0x10 */
    int unknown_14;          /* +0x14 */
    int unknown_18;          /* +0x18 */
    short cost;              /* +0x1C */
    short unknown_1E;        /* +0x1E */
} Command;

extern Command g_00446AD0[100];
extern int g_00447608[];

int func_00314030(int k, int f);

#define pad1_held() ((unsigned short)(pad1_ready() ? g_00500700[0].held : 0))

/* 0x00312E70, 0x160 bytes, matching. Notice: message 0x118 for each listed value in turn (window 8). */
void func_00312E70(void)
{
    Notice *n = func_0030E2C0();
    char *msg = g_007B4E60;
    int pos[5];
    int *a = &n->a;

    switch (n->step) {
    case 0:
        pos[4] = 0x80;
        func_003DB220(8, pos);
        func_003DB460(8, 5);
        func_001204B0(msg, (const char *)(func_00390760(0x118)), func_00372250(n->list[*a]));
        func_00374EE0(PS2_ADDR(msg));
        n->step = 1;
        break;
    case 1:
        if (CLOSED_OK()) {
            func_003DB480(8, 5);
            n->c = 0;
            n->step = 2;
        }
        break;
    case 2:
        if (++n->c > 5) {
            if (++*a >= n->count)
                n->step = 3;
            else
                n->step = 0;
        }
        break;
    case 3:
        func_0030E4E0(0);
        break;
    }
}

/* Opens the two windows of a choice list. */
static inline void open_choice(void)
{
    int pos[5];

    pos[1] = 0x60;
    pos[2] = 0x96;
    pos[3] = 0x18;
    pos[4] = 0x80;
    pos[0] = 0;
    func_003DC090(0x10, pos);
    func_003DC0E0(0x10, 1, 1);
    pos[0] = 0x154;
    pos[1] = 0x68;
    pos[2] = 0x98;
    pos[3] = 0xD8;
    pos[4] = 0x80;
    func_003DC090(0x11, pos);
    func_003DC0E0(0x11, 2, 1);
}

/* 0x00312FD0, 0x12C bytes, matching. The choice list of func_00328330's values (up to five), then `a`. */
void func_00312FD0(void)
{
    Notice *n = func_0030E2C0();
    int cnt = 0, k;

    for (k = 0; k < 5; k++) {
        int v = func_00328330(k);
        int ok = v >= 0;

        if (ok)
            ok = v < 100;
        if (ok)
            n->list[cnt++] = v;
    }
    n->list[cnt] = n->a;
    n->count = cnt + 1;
    n->b = 0;
    open_choice();
}

/* 0x00313100, 0x12C bytes, matching. The same with func_00328640's values. */
void func_00313100(void)
{
    Notice *n = func_0030E2C0();
    int cnt = 0, k;

    for (k = 0; k < 5; k++) {
        int v = func_00328640(k);
        int ok = v >= 0;

        if (ok)
            ok = v < 100;
        if (ok)
            n->list[cnt++] = v;
    }
    n->list[cnt] = n->a;
    n->count = cnt + 1;
    n->b = 0;
    open_choice();
}

/* 0x00313230, 0x1F4 bytes, matching. Runs the choice list: Up / Down move (wrapping on a press), OK picks
 * (returns the row), else -1. */
int func_00313230(void)
{
    Notice *n = func_0030E2C0();
    int cnt = n->count;
    u32 pressed, held;

    if (func_003DC2D0(0x10) != 0 || func_003DC2D0(0x11) != 0)
        return -1;
    pressed = pad1_pressed();
    held = pad1_held();
    if (pressed & 0x40) {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        return n->b;
    }
    if (held & 0x4000) {
        if (n->b < cnt - 1) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            n->b++;
        } else if (pressed & 0x4000) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            n->b = 0;
        }
    } else if (held & 0x1000) {
        if (!(n->b < 1)) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            n->b--;
        } else {
            if (pressed & 0x1000) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                n->b = (cnt - 1) & 0xFF;
            }
        }
    }
    return -1;
}

/* 0x00313430, 0x1C bytes, matching. */
int func_00313430(void)
{
    return func_00313230();
}

/* Whether `a` is one of the commands 0x3B-0x59 (kept as a value). */
static inline int cmd_range(int a)
{
    int ok = 0;

    if (a < 0x3B)
        ;
    else if (a < 0x5A)
        ok = 1;
    return ok;
}

/* 0x00313450, 0x158 bytes, matching. Notice: a choice between commands (0x3B-0x59 from func_00328330,
 * else from func_00328640); the chosen one (unless 5) is applied. */
void func_00313450(void)
{
    Notice *n = func_0030E2C0();
    int s = n->step, a = n->a, r;

    switch (s) {
    case 0:
        if (cmd_range(a))
            func_00312FD0();
        else
            func_00313100();
        n->step++;
        break;
    case 1:
        if (cmd_range(a)) {
            r = func_00313230();
            if (r != -1) {
                if (r != 5) {
                    func_00328440(r);
                    func_00328360(a);
                }
                n->step++;
            }
        } else {
            r = func_00313430();
            if (r != -1) {
                if (r != 5) {
                    func_00328750(r);
                    func_00328670(a);
                }
                n->step++;
            }
        }
        break;
    case 2:
        func_0030E4E0(0);
        break;
    }
}

/* 0x003135B0, 0x210 bytes, matching. Runs the notice by its kind. */
void func_003135B0(void)
{
    switch (func_0030E2C0()->kind) {
    case 0: func_0030EFF0(); break;
    case 1: func_0030F170(); break;
    case 2: func_0030F240(); break;
    case 3: func_0030FBA0(); break;
    case 4: func_0030FC10(); break;
    case 5: func_0030FC60(); break;
    case 6: func_0030FD00(); break;
    case 7: func_0030FF70(); break;
    case 8: func_003100E0(); break;
    case 9: func_003104D0(); break;
    case 10: func_00310C80(); break;
    case 0xD: func_00310D90(); break;
    case 0xC: func_00311170(); break;
    case 0xE: func_00311260(); break;
    case 0xF: func_00311380(); break;
    case 0x10: func_00311490(); break;
    case 0x11: func_00312090(); break;
    case 0x12: func_00312400(); break;
    case 0x13: func_00312590(); break;
    case 0x14: func_00312660(); break;
    case 0x15: func_003127F0(); break;
    case 0x16: func_00312980(); break;
    case 0x17: func_00312E70(); break;
    case 0x18: func_00313450(); break;
    case 0x19: func_0030F150(); break;
    case 0x1A: func_0030F150(); break;
    case 0x1B: func_0030F150(); break;
    case 0x1C: func_0030F150(); break;
    case 0x1D: func_0030F150(); break;
    case 0xB: break;
    }
}

/* 0x003137C0, 0x108 bytes, matching. The map music: by scenario (0-5), or by the player's leader's
 * region kind (scenarios 6-10). */
void func_003137C0(void)
{
    int s = func_00327C00(), m = 0x33;
    int kind = func_0030AC50(func_002F5CC0(func_00327820()));

    switch (s) {
    case 0: m = 0x33; break;
    case 1: m = 0x34; break;
    case 2: m = 0x35; break;
    case 3: m = 0x36; break;
    case 4: m = 0x37; break;
    case 5: m = 0x38; break;
    case 6: case 7: case 8: case 9: case 10:
        switch (kind) {
        case 0: m = 0x33; break;
        case 1: m = 0x34; break;
        case 2: case 3: m = 0x35; break;
        case 4: m = 0x36; break;
        case 5: case 6: m = 0x37; break;
        case 7: m = 0x38; break;
        }
        break;
    }
    if (m != func_0017E0A0())
        func_0017E010(m);
}

/* 0x003138D0, 0x1B4 bytes, matching. The map tutorials (5 while one shows): 0x14, then for the player's
 * force from year 2 on those of commands 0x31 (9), 0x32 / 0x33 (10), 0x30 (0xB), 2 (0xF) and
 * 0x11 (0x10). */
int func_003138D0(void)
{
    if (func_003F4D60(0x14) != 0)
        return 5;
    if (func_00314030(0x31, func_00327D50()) != 0 && func_00327C70() >= 2 && func_003F1070(9) != 0)
        return 5;
    if (func_00314030(0x32, func_00327D50()) != 0 || func_00314030(0x33, func_00327D50()) != 0) {
        if (func_00327C70() >= 2 && func_003F1070(10) != 0)
            return 5;
    }
    if (func_00314030(0x30, func_00327D50()) != 0 && func_00327C70() >= 2 && func_003F1070(0xB) != 0)
        return 5;
    if (func_00314030(2, func_00327D50()) != 0 && func_00327C70() >= 2 && func_003F1070(0xF) != 0)
        return 5;
    if (func_00314030(0x11, func_00327D50()) != 0 && func_00327C70() >= 2 && func_003F1070(0x10) != 0)
        return 5;
    return 0;
}

/* 0x00313A90, 0x30 bytes, matching. Tutorial 0x15. */
int func_00313A90(void)
{
    return func_003F4D60(0x15) != 0 ? 5 : 0;
}

/* 0x00313AC0, 0x64 bytes, matching. The sound for result `k` (1: 0xD, 2: 0xE) of the player's force. */
void func_00313AC0(int f, int k)
{
    int s = 0xD;

    if (k == 0)
        return;
    if (k == 2)
        s = 0xE;
    if (func_002FB2A0(f) != 0 && func_0023A760(s) != 0) {
        func_00102960(1);
        func_0023A7D0(s);
    }
}

/* 0x00313B30-0x00313D50. Command `c`'s record fields (0x65 and others past 100 have fixed
 * values). */
/* 0x00313B30, 0x54 bytes, matching. */
int func_00313B30(int c)
{
    int ok;

    if (c == 0x65)
        return 0xF;
    ok = c >= 0;
    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].unknown_10;
    return 0x12;
}

/* 0x00313B90, 0x54 bytes, matching. */
int func_00313B90(int c)
{
    int ok;

    if (c == 0x65)
        return 0x23;
    ok = c >= 0;
    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].unknown_14;
    return 0x18;
}

/* 0x00313BF0, 0x40 bytes, matching. */
int func_00313BF0(int c)
{
    int ok = c >= 0;

    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].unknown_04;
    return 5;
}

/* 0x00313C30, 0x40 bytes, matching. */
int func_00313C30(int c)
{
    int ok = c >= 0;

    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].unknown_0C;
    return 0;
}

/* 0x00313C70, 0x40 bytes, matching. */
int func_00313C70(int c)
{
    int ok = c >= 0;

    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].unknown_18;
    return 0xF;
}

/* 0x00313CB0, 0x54 bytes, matching. */
int func_00313CB0(int c)
{
    int ok;

    if (c == 0x65)
        return 0xB;
    ok = c >= 0;
    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].group;
    return 0xD;
}

/* 0x00313D10, 0x40 bytes, matching. */
u32 func_00313D10(int c)
{
    int ok = c >= 0;

    if (ok)
        ok = c < 100;
    if (ok)
        return (u16)g_00446AD0[c].unknown_1E;
    return 0;
}

/* 0x00313D50, 0x54 bytes, matching. */
int func_00313D50(int c)
{
    int ok;

    if (c == 0x65)
        return 0xB;
    ok = c >= 0;
    if (ok)
        ok = c < 100;
    if (ok)
        return g_00446AD0[c].unknown_08;
    return 0;
}

/* Whether `c` is a command (0-99). */
static inline int in_100(int c)
{
    return c >= 0 && c < 100;
}

/* 0x00313DB0, 0x168 bytes, matching. Command `c`'s cost for force `f` (-1 for 0x65): commands 0x48-0x4E
 * cost half with the matching trait (5, 2, 4, else 3). */
int func_00313DB0(u32 c, int f)
{
    int v, ok;

    if (c == 0x65)
        return -1;
    ok = (int)c >= 0;
    if (ok)
        ok = (int)c < 100;
    if (!ok)
        return 0;
    v = g_00446AD0[c].cost;
    if (func_002F8CB0(f) != 0) {
        switch (c) {
        case 0x48:
            if (func_002FBC90(f, 5) != 0)
                v = v / 2;
            break;
        case 0x49:
            if (func_002FBC90(f, 2) != 0)
                v = v / 2;
            break;
        case 0x4A:
            if (func_002FBC90(f, 4) != 0)
                v = v / 2;
            break;
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
            if (func_002FBC90(f, 3) != 0)
                v = v / 2;
            break;
        }
    }
    return v;
}

/* 0x00313F20, 0x18 bytes, matching. */
int func_00313F20(int k)
{
    return g_00447608[k];
}

/* 0x00313F40, 0x38 bytes, matching. Whether command `c` is 6, 8 or 0x1B. */
int func_00313F40(int c)
{
    int v = 0;
    u32 k = c - 6;

    if (k < 0x16 && ((1 << k) & 0x200005) != 0)
        v = 1;
    return v;
}

/* 0x00313F80, 0x38 bytes, matching. Whether command `c` is 7, 9 or 0x1C. */
int func_00313F80(int c)
{
    int v = 0;
    u32 k = c - 7;

    if (k < 0x16 && ((1 << k) & 0x200005) != 0)
        v = 1;
    return v;
}

/* 0x00313FC0, 0x34 bytes, matching. Command `c`'s cost for force `f` (0 instead of -1). */
int func_00313FC0(u32 c, int a, int f)
{
    int v = func_00313DB0(c, f);

    if (v != -1)
        return v;
    return 0;
}

/* 0x00314000, 0x28 bytes, matching. The cost of command record `p` (+0 force, +4 command, +8 value). */
int func_00314000(int *p)
{
    return func_00313FC0(p[1], p[2], p[0]);
}

int func_002FBE00(int f);
int func_002FBDE0(int f);
int func_002FBDC0(int f);
int func_002FBE40(int f);
int func_002FBEC0(int f);
int func_002FBF00(int f);

/* 0x00314030, 0x8E0 bytes, matching. Whether force `f` may give command `c`: it can pay, then each
 * command's own condition (another force for diplomacy, force value and officers for training,
 * traits, regions to act on, free stable slots, values below 400, ...). */
int func_00314030(int c, int f)
{
    int player = func_002FB2A0(f);
    int cost = func_00313DB0(c, f);
    int money = func_002F9190(f);
    int ok;
    enum { FORCE_FIRST } g;
    int a, b, t;

    if (cost != -1 && cost > money)
        return 0;
    ok = 1;
    switch (c) {
    case 0x02:
        if (func_002FBDC0(f) == 0)
            ok = 0;
        break;
    case 0x03:
    case 0x04:
    case 0x05:
        if (func_002FC000(f) == 0)
            ok = 0;
        break;
    case 0x0A:
        if ((int)func_002F9390(f, 0) >= 400)
            ok = 0;
        break;
    case 0x0B:
        if ((int)func_002F9390(f, 1) >= 400)
            ok = 0;
        break;
    case 0x0C:
        if ((int)func_002F9390(f, 2) >= 400)
            ok = 0;
        break;
    case 0x0D:
        if ((int)func_002F9390(f, 0) >= 400 && (int)func_002F9390(f, 1) >= 400 && (int)func_002F9390(f, 2) >= 400)
            ok = 0;
        break;
    case 0x08:
        if (player == 0)
            ok = 0;
        break;
    case 0x11:
        if (func_002FBE40(f) == 0)
            ok = 0;
        if (func_001A06D0() == 0)
            ok = 0;
        break;
    case 0x12:
        if (func_001A0700() == 0)
            ok = 0;
        break;
    case 0x1F:
        a = func_002F7D90(0, (int (*)(u32, int, int))func_002F8630, f, 0, 0, 0);
        func_0030B540(func_002FB2D0(f));
        b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8480, 0, 0, 1, 0);
        func_0030B330();
        if (a == 0 && b == 0)
            ok = 0;
        break;
    case 0x20:
        a = func_002F7D90(0, (int (*)(u32, int, int))func_002F85E0, 0, 0, 0, 0);
        b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8430, f, 0, 1, 0);
        if (a == 0 && b == 0)
            ok = 0;
        break;
    case 0x22:
        a = func_002F7D90(0, (int (*)(u32, int, int))func_002F8630, f, 0, 0, 0);
        b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8430, f, 0, 1, 0);
        if (a == 0 && b == 0)
            ok = 0;
        break;
    case 0x2D:
    case 0x2F:
        if (func_002FB100(f) == 0)
            ok = 0;
        break;
    case 0x30:
        if (func_002FBDE0(f) == 0)
            ok = 0;
        break;
    case 0x31:
        if (func_002FBE00(f) == 0)
            ok = 0;
        break;
    case 0x32:
        if (func_002FBC90(f, 7) == 0)
            ok = 0;
        break;
    case 0x33:
        if (func_002FBC90(f, 8) == 0)
            ok = 0;
        break;
    case 0x34:
        if (func_0030C020(func_002FB2D0(f)) == 0)
            ok = 0;
        func_0030B330();
        break;
    case 0x36:
        if (func_0030BEE0(func_002FB2D0(f)) == 0)
            ok = 0;
        func_0030B330();
        break;
    case 0x37:
        if (func_0030BDB0(func_002FB2D0(f)) == 0)
            ok = 0;
        func_0030B330();
        break;
    case 0x38:
        if (func_002FA790(f) != 0)
            ok = 0;
        break;
    case 0x39:
        if (func_0030C020(func_002FB2D0(f)) == 0)
            ok = 0;
        func_0030B330();
        break;
    case 0x3A:
        for (g = 0; g < 0x19; g++) {
            if (func_002F8CB0(g) != 0 && f != g && func_002FC0C0(f, g) != 0x19)
                break;
        }
        if (!valid_force(g))
            ok = 0;
        break;
    case 0x0E:
    case 0x0F:
    case 0x10:
        if (func_002FBA40(f) == 0)
            ok = 0;
        break;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        if (func_002FABC0(f) < 100)
            ok = 0;
        if (func_002FB430(f) < 2)
            ok = 0;
        break;
    case 0x28:
    case 0x29:
    case 0x2A:
        if (func_002FABC0(f) < 300)
            ok = 0;
        if (func_002FB430(f) < 8)
            ok = 0;
        break;
    case 0x2B:
    case 0x2C:
        if (func_002FB120(f) != 0)
            ok = 0;
        for (g = 0; g < 0x19; g++) {
            if (func_002F8CB0(g) != 0 && f != g && func_002FB120(g) == 0)
                break;
        }
        if (!valid_force(g))
            ok = 0;
        break;
    case 0x2E:
        if (func_002FB120(f) != 0)
            ok = 0;
        for (g = 0; g < 0x19; g++) {
            if (func_002F8CB0(g) != 0 && f != g && func_002FB220(g) == 0) {
                t = func_002FB1A0(g);
                if (t == f || t >= 0x19)
                    break;
            }
        }
        if (!valid_force(g))
            ok = 0;
        break;
    case 0x35:
        for (g = 0; g < 0x19; g++) {
            if (func_002F8CB0(g) != 0 && f != g)
                break;
        }
        if (!valid_force(g))
            ok = 0;
        break;
    default:
        if (is_free_command(c) && (player == 0 || FREE_COMMANDS_FULL(c) != 0))
            ok = 0;
        break;
    }
    return ok;
}

/* 0x00314910, 0x4C bytes, matching. Whether the player's fame is at least `v` (`up`) or at most `v`. */
int func_00314910(int v, int up)
{
    int m = func_00327E90();

    if (up != 0)
        return !(m < v);
    return !(v < m);
}

/* 0x00314960, 0x238 bytes, matching. The commands available now (by their unlock rule: always, unlocked,
 * a trait of the player's force, fame grades), into `out`; their count. */
int func_00314960(int *out)
{
    int c;
    int n;
    int on;
    int *p;

    p = out;
    c = 0;
    n = 0;
    for (; c < 100; c++) {
        on = 0;
        switch (func_00313C70(c)) {
        case 0:
            on = 1;
            break;
        case 2:
            if (func_00328190(c) != 0)
                on = 1;
            break;
        case 3:
            if (func_002FBDC0(func_00327D50()) != 0)
                on = 1;
            break;
        case 4:
            if (func_002FBDE0(func_00327D50()) != 0)
                on = 1;
            break;
        case 5:
            if (func_002FBE00(func_00327D50()) != 0)
                on = 1;
            break;
        case 6:
            if (func_002FBE40(func_00327D50()) != 0)
                on = 1;
            break;
        case 0xD:
            if (func_002FBEC0(func_00327D50()) != 0)
                on = 1;
            break;
        case 0xE:
            if (func_002FBF00(func_00327D50()) != 0)
                on = 1;
            break;
        case 7:
            if (func_00314910(0, 1) != 0)
                on = 1;
            break;
        case 8:
            if (func_00314910(5, 1) != 0)
                on = 1;
            break;
        case 9:
            if (func_00314910(-5, 0) != 0)
                on = 1;
            break;
        case 10:
            if (func_00314910(10, 1) != 0)
                on = 1;
            break;
        case 0xB:
            if (func_00314910(-10, 0) != 0)
                on = 1;
            break;
        case 0xC:
            if (func_00314910(-15, 0) != 0)
                on = 1;
            break;
        case 1:
            break;
        }
        if (on) {
            *p++ = c;
            n++;
        }
    }
    return n;
}

/* 0x00314BA0, 0x9C bytes, matching. Whether one of officers `l` (`n`) has `v` among its three values. */
int func_00314BA0(int v, u32 *l, int n)
{
    int k, j;

    for (k = 0; k < n; k++) {
        for (j = 0; j < 3; j++) {
            if (v == func_002F3110(l[k], j))
                return 1;
        }
    }
    return 0;
}

/* One of a command's four results (0x184 bytes). */
typedef struct {
    int kind;                /* +0x000 (0x16 = none) */
    int v[0x1F];             /* +0x004 values (v[0x1E] = a sub-kind) */
    char text[0x104];        /* +0x080 its message */
} CmdResult;

/* A command being run (0x690 bytes; see func_00315510). */
typedef struct {
    int f;                   /* +0x00 the force */
    int cmd;                 /* +0x04 (100 = none) */
    int target;              /* +0x08 */
    int d;                   /* +0x0C */
    int any;                 /* +0x10 regions marked */
    int region[25];          /* +0x14 the regions shown */
    CmdResult res[4];        /* +0x78 */
} CmdRecord;

int func_002FBD60(int f);
int func_0011B740(int fame);

/* Commands 0x5A..0x62 and 0x65 (the event commands). */
static inline int is_event_command(int c)
{
    return (c >= 0x5A && c < 0x63) || c == 0x65;
}

/* 0x00314C40, 0x5A0 bytes, matching. Whether officer `i` (lists `a` / `b` of the candidates) may give
 * command `c`: commands needing an officer's skill need it (the computer: one of the listed
 * officers; the player: the officer itself unless unlocked, some at 15%), the unlock rule must
 * hold, some commands are the player's only, the free and event commands not already chosen;
 * then func_00314030. */
int func_00314C40(int c, u32 i, u32 *a, int b)
{
    int f = func_002F4080(i);
    int player = func_002FB2A0(f);
    int skill;
    int ok;
    int k;

    if (c == 0x13)
        return 0;
    skill = 0;
    if (func_00313C30(c) != 0) {
        if (player != 0) {
            if (func_00328190(c) != 0) {
                if (!(is_free_command(c) || is_event_command(c)) || func_0030CB50(0xF) != 0)
                    skill = 1;
            } else {
                for (k = 0; k < 3; k++) {
                    if (c == func_002F3110(i, k)) {
                        skill = 1;
                        break;
                    }
                }
            }
        } else if (func_00314BA0(c, a, b) != 0) {
            skill = 1;
        }
        if (skill == 0)
            return 0;
    }
    ok = 0;
    switch (func_00313C70(c)) {
    case 0:
    case 1:
    case 2:
        ok = 1;
        break;
    case 7:
        if (player == 0 || func_00314910(0, 1) != 0)
            ok = 1;
        break;
    case 8:
        if (player == 0 || func_00314910(5, 1) != 0)
            ok = 1;
        break;
    case 9:
        if (player == 0 || func_00314910(-5, 0) != 0)
            ok = 1;
        break;
    case 10:
        if (player == 0 || func_00314910(10, 1) != 0)
            ok = 1;
        break;
    case 11:
        if (player == 0 || func_00314910(-10, 0) != 0)
            ok = 1;
        break;
    case 12:
        if (player == 0 || func_00314910(-15, 0) != 0)
            ok = 1;
        break;
    case 3:
        if (func_002FBDC0(f) != 0)
            ok = 1;
        break;
    case 4:
        if (func_002FBDE0(f) != 0)
            ok = 1;
        break;
    case 5:
        if (func_002FBE00(f) != 0)
            ok = 1;
        break;
    case 6:
        if (func_002FBE40(f) != 0)
            ok = 1;
        break;
    case 13:
        if (func_002FBEC0(f) != 0)
            ok = 1;
        break;
    case 14:
        if (func_002FBF00(f) != 0)
            ok = 1;
        break;
    }
    if (ok == 0)
        return 0;
    switch (c) {
    case 0x02:
    case 0x06:
    case 0x08:
    case 0x09:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x1C:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x37:
    case 0x2E:
    case 0x3A:
        if (player == 0)
            ok = 0;
        break;
    case 0x0E:
    case 0x0F:
    case 0x10:
        if (func_002FBA40(f) == 0)
            ok = 0;
        break;
    case 0x03:
    case 0x04:
    case 0x05:
        if (func_002FC000(f) == 0)
            ok = 0;
        /* fall through */
    default:
        if (is_free_command(c)) {
            if (player == 0) {
                ok = 0;
            } else {
                for (k = 0; k < 5; k++) {
                    if (c == (int)func_00328330(k)) {
                        ok = 0;
                        break;
                    }
                }
            }
        }
        if (is_event_command(c)) {
            if (player == 0) {
                ok = 0;
            } else {
                for (k = 0; k < 5; k++) {
                    if (c == (int)func_00328640(k)) {
                        ok = 0;
                        break;
                    }
                }
            }
        }
        break;
    }
    if (ok != 0)
        return func_00314030(c, f);
    return 0;
}

/* 0x003151E0, 0xC8 bytes, matching. Whether command `c` is one of the free commands needing no officer
 * (0x3B-0x40, 0x43-0x47, 0x4F, 0x50, 0x52, 0x59). */
static int func_003151E0(int c)
{
    switch (c) {
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x4F:
    case 0x50:
    case 0x52:
    case 0x59:
        return 1;
    }
    return 0;
}

/* 0x003152B0, 0x240 bytes, matching. The commands `lo`-`hi` force `f`'s officers know (not the free ones),
 * each kept by chance (30% / 50% / 100% by group), sorted by group then half shuffled; into
 * `out`, their count. */
int func_003152B0(int f, int *out, int lo, int hi)
{
    int gx;
    int x4;
    int v;
    int ok;
    int q;
    int cnt;
    int *w;
    int gy;
    u32 *o;
    int t;
    int x3;
    int p;
    int n;

    o = func_002F7B10();
    cnt = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    n = 0;
    if (0 != cnt) {
        func_002FB3B0(func_00327D50());
        if (lo <= hi) {
        w = out;
        do {
            if (func_003151E0(lo) == 0) {
                ok = 0;
                if (func_00314BA0(lo, o, cnt) != 0)
                    ok = 1;
                if (ok) {
                    v = 100;
                    switch (func_00313BF0(lo)) {
                    case 0:
                        v = 0x1E;
                        break;
                    case 1:
                        v = 0x32;
                        break;
                    }
                    if (func_0030CB50(v) != 0) {
                        *w++ = lo;
                        n++;
                    }
                }
            }
        } while (++lo <= hi);
        }
    }
    if (n >= 2) {
        for (x3 = 0; x3 < n; x3++) {
            gx = func_00313BF0(out[x3]);

            for (p = x3 + 1; p < n; p++) {
                gy = func_00313BF0(out[p]);

                if (gy < gx) {

                    gx = gy;
                    t = out[x3];
                    out[x3] = out[p];
                    out[p] = t;
                }
            }
        }
        for (x4 = 0; x4 < n / 2; x4++) {
            p = func_0030CB00(n);
            q = func_0030CB00(n);

            if (p != q) {
                t = out[p];

                out[p] = out[q];
                out[q] = t;
            }
        }
    }
    return n;
}

/* 0x003154F0, 0x20 bytes, matching. The same for commands 0x3B-0x59. */
int func_003154F0(int f, int *out)
{
    return func_003152B0(f, out, 0x3B, 0x59);
}

/* 0x00315510, 0x8C bytes, matching. Clears command record `p` for force `f`. */
void func_00315510(CmdRecord *p, int f)
{
    int k;

    p->f = f;
    p->cmd = 100;
    p->target = -1;
    p->d = -1;
    p->any = 0;
    func_0011ED38(p->region, 0, 100);
    for (k = 0; k < 4; k++) {
        p->res[k].kind = 0x16;
        func_0011ED38(p->res[k].v, 0, 0x7C);
        func_0011ED38(p->res[k].text, 0, 0x102);
    }
}

/* 0x003155A0, 0x20 bytes, matching. Result `k` of command record `p`. */
static CmdResult *func_003155A0(CmdRecord *p, int k)
{
    return &p->res[k];
}

/* 0x003155C0, 0x120 bytes, matching. Marks regions `l` (`n`) of command record `p` as shown. */
static void func_003155C0(CmdRecord *p, int *l, int n)
{
    int k;

    p->any = 1;
    for (k = 0; k < n; k++)
        p->region[l[k]] = 1;
}

/* 0x003156E0, 0x98 bytes, matching. Command result: 300 gold at the home region (message 0). */
int func_003156E0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int home = func_002FB2D0(p->f);

    r->kind = 0;
    r->v[0] = 300;
    func_001204B0(r->text, (const char *)(func_00390760(0)), func_0030ABF0(home));
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* Clamps written as the original's macros (their arguments are evaluated again). */
#define CQ_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CQ_MAX(a, b) ((a) < (b) ? (b) : (a))

/* 0x00315780, 0x210 bytes. Command result: gold from the regions (100-400 by size, plus fame:
 * 20-300 for infamy, up to 150 for fame, plus 200; message 1). */
int func_00315780(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28], v, m;

    v = CQ_MAX(CQ_MIN(func_002FB3B0(p->f) * 100, 400), 100);
    m = 0;
    if (func_002FB2A0(p->f) != 0) {
        int e = func_00327E90();

        if (e < 0) {
            m = -e * 0x14;
            m = CQ_MAX(CQ_MIN(m, 300), 0x14);
        } else {
            m = e * 10;
            m = CQ_MIN(m, 0x96);
        }
    }
    r->kind = 0;
    r->v[0] = (m + (v + 200)) / 10 * 10;
    func_001204B0(r->text, (const char *)(func_00390760(1)), func_0030CB80(r->v[0]));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00315990, 0x2D4 bytes, matching. Command result: trade gold, a small sum (message 2, sub-kind 2) or by
 * chance a large one (message 3, sub-kind 1), from the force's values and the player's fame. */
int func_00315990(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28], a = func_002FBD60(p->f), b = func_002FAD20(p->f), k = 1, v, x, s;

    if (func_002FB2A0(p->f) != 0 && is_officer(func_00327870()))
        k = 2;
    if (func_0030CB50(b / 0x12 + (a * 0x14 * (func_0030CB00(k) + 1) + 0xF)) != 0) {
        int y;

        s = (a + 1) * 500;
        x = 200;
        if (func_002FB2A0(p->f) != 0)
            x = func_0011B740(func_00327E90()) * 0x14;
        y = func_0030CB00(5) * 0x32;
        v = func_0030CB00(b + 1) / 10 * 10;
        v = (v + (y + (s + x))) / 10 * 10;
        func_001204B0(r->text, (const char *)(func_00390760(3)), func_0030CB80(v));
        r->v[0x1E] = 1;
    } else {
        s = a * 0x32 + 300;
        x = 100;
        if (func_002FB2A0(p->f) != 0)
            x = func_0011B740(func_00327E90()) * 10;
        v = func_0030CB00(4) * 0x32;
        v = (v + (s + x)) / 10 * 10;
        func_001204B0(r->text, (const char *)(func_00390760(2)), func_0030CB80(v));
        r->v[0x1E] = 2;
    }
    r->kind = 0;
    r->v[0] = v;
    func_003155C0(p, reg, func_002FBF20(p->f, 1, reg));
    func_003F4D20(0xF);
    return 0;
}

/* Command result: raises the target region's +0x12 value by `add` (at most its room; message
 * 0x56 with the new value, at most 100). */
static inline int raise_region(CmdRecord *p, int base)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg = p->target, add = func_002FAD20(p->f) / 200 + base, tot;

    if (func_0030AE80(reg) - func_0030AD80(reg) < add)
        add = func_0030AE80(reg) - func_0030AD80(reg);
    r->kind = 0xD;
    r->v[0] = reg;
    r->v[1] = add;
    tot = add + func_0030AD80(reg) < 100 ? add + func_0030AD80(reg) : 100;
    func_001204B0(r->text, (const char *)(func_00390760(0x56)), func_0030ABF0(reg), func_0030CB80(add), func_0030CB80(tot));
    func_003155C0(p, &reg, 1);
    return 0;
}

/* 0x00315C70, 0x15C bytes, matching. The same with a base of 5. */
int func_00315C70(CmdRecord *p)
{
    return raise_region(p, 5);
}

/* 0x00315DD0, 0x15C bytes, matching. The same with a base of 10. */
int func_00315DD0(CmdRecord *p)
{
    return raise_region(p, 10);
}

int func_00319C50(int *out, int f, int k);
int func_002FBDA0(int f);
int func_002FBD80(int f);

/* Raise of force `f`'s value `k` (0-2, at most 400): by 20 at most. */
static inline int raise_by_20(CmdRecord *p, int k)
{
    int t = (int)(400 - func_002F9390(p->f, k)) > 0x14 ? 0x14 : (int)(400 - func_002F9390(p->f, k));

    if (t < 0)
        t = 0;
    return t;
}

/* 0x00315F30, 0x9C bytes, matching. Command result: kind 0xC with the force's value / 200 + 5
 * (message 0x57). */
int func_00315F30(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    int v = func_002FAD20(p->f) / 200;

    r->kind = 0xC;
    r->v[1] = v + 5;
    func_001204B0(r->text, (const char *)(func_00390760(0x57)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00315FD0, 0xE0 bytes, matching. Command result: kind 0xC (message 0x58), with a success by chance from
 * the player's fame (100% below 3, 30% below 6, 10% below 9). */
int func_00315FD0(CmdRecord *p)
{
    int reg[28];
    CmdResult *r = func_003155A0(p, 0);

    if (func_002FB2A0(p->f) != 0) {
        int e = func_00327E90();
        int pct = 0;

        if (e < 3)
            pct = 100;
        else if (e < 6)
            pct = 0x1E;
        else if (e < 9)
            pct = 10;
        r->v[0xE] = 0;
        if (pct != 0 && func_0030CB50(pct) != 0)
            r->v[0xE] = 1;
    }
    r->kind = 0xC;
    func_00120928(r->text, (const char *)(func_00390760(0x58)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x003160B0, 0x74 bytes, matching. Command result: 500 gold (message 4). */
int func_003160B0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    r->kind = 0;
    r->v[0] = 500;
    func_00120928(r->text, (const char *)(func_00390760(4)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00316130, 0xE8 bytes, matching. Whether a famous horse can be found (fame 15 or more, unlocked);
 * the horse into `out`. */
int func_00316130(int *out)
{
    if (func_00327E90() < 0xF)
        return 0;
    if (func_00329540(0x35) == 0)
        return 0;
    if (func_00329540(0x34) != 0)
        return 0;
    if (func_00319C50(out, func_00327D50(), 8) == 0)
        return 0;
    if (func_002F4080(1) != func_00327D50() && !is_officer(func_00327870()) && SLOT_USED() == 0)
        return 0;
    return 1;
}

/* 0x00316220, 0x1F4 bytes, matching. Command result: kind 0x12 (message 0x59) with a success by chance
 * (fame and force value), and maybe a famous horse found (kind 0x13, message 0x15). */
int func_00316220(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[27], h, e = func_00327E90(), pct;
    char *name;

    if (func_002FABC0(p->f) > 0x1F4) {
        if (e < 3)
            pct = 100;
        else if (e < 6)
            pct = 100;
        else if (e < 9)
            pct = 100;
        else if (e == 9)
            pct = 100;
        else
            pct = 0x32;
    } else {
        if (e < 3)
            pct = 100;
        else if (e < 6)
            pct = 100;
        else if (e < 9)
            pct = 100;
        else if (e == 9)
            pct = 0x1E;
        else
            pct = 5;
    }
    r->v[0xE] = 0;
    if (pct != 0 && func_0030CB50(pct) != 0)
        r->v[0xE] = 1;
    r->kind = 0x12;
    func_001204B0(r->text, (const char *)(func_00390760(0x59)));
    if (func_00316130(&h) != 0) {
        r = func_003155A0(p, 1);
        r->kind = 0x13;
        r->v[1] = h;
        func_001A0020(0xC);
        name = (char *)func_0019FBC0(h) + 0x13;
        func_001204B0(r->text, (const char *)(func_00390760(0x15)), name);
        func_0038BE90(PS2_ADDR(func_0019FBC0(h)));
        func_0038BE00(h, 0, 0);
    }
    func_003BA8F0(0x17, -1, -1, -1, -1);
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00316420, 0x2F0 bytes, matching. Command result: gold (1000 + 50 per region + 0-200, message 5), with
 * the trait func_002FBA40 a kind 0xC result (message 0xF), and the three values raised by up to
 * 20 each (message 0xC). */
int func_00316420(CmdRecord *p)
{
    CmdResult *r;
    int reg[28], v, n, a, b, c, m;

    n = 0;
    r = func_003155A0(p, 0);
    v = func_002FB3B0(p->f) * 0x32;
    m = func_0030CB00(5) * 0x32;
    v = m + (v + 1000);
    r->kind = 0;
    r->v[0] = v / 10 * 10;
    func_001204B0(r->text, (const char *)(func_00390760(5)), func_0030CB80(v));
    if (func_002FBA40(p->f) != 0) {
        n++;
        r = func_003155A0(p, n);
        r->kind = 0xC;
        func_001204B0(r->text, (const char *)(func_00390760(0xF)));
    }
    if ((int)func_002F9390(p->f, 0) < 400 || (int)func_002F9390(p->f, 1) < 400 || (int)func_002F9390(p->f, 2) < 400) {
        a = raise_by_20(p, 0);
        b = raise_by_20(p, 1);
        c = raise_by_20(p, 2);
        r = func_003155A0(p, n + 1);
        r->kind = 1;
        r->v[0] = a;
        r->v[1] = b;
        r->v[2] = c;
        m = b < a ? a : b;
        m = c < m ? m : c;
        func_001204B0(r->text, (const char *)(func_00390760(0xC)), func_0030CB80(m));
    }
    func_003BA8F0(0x18, -1, -1, -1, -1);
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* Command result: force value `k` raised by its trait * 10 + 20 (message 0xB), and its grade
 * change (kind 0x15, message 0xD). */
static inline int raise_value(CmdRecord *p, int k, int (*trait)(int))
{
    CmdResult *r = func_003155A0(p, 0);
    int t = trait(p->f) * 10 + 0x14, old, now, home;

    t = t < (int)(400 - func_002F9390(p->f, k)) ? t : (int)(400 - func_002F9390(p->f, k));
    if (t < 0)
        t = 0;
    r->kind = 1;
    r->v[0] = k == 0 ? t : 0;
    r->v[1] = k == 1 ? t : 0;
    r->v[2] = k == 2 ? t : 0;
    func_001204B0(r->text, (const char *)(func_00390760(0xB)), func_00372630(k), func_0030CB80(t));
    old = func_002F9480(p->f, k);
    now = ((int)(t + func_002F9390(p->f, k)) < 400 ? (int)(t + func_002F9390(p->f, k)) : 400) / 100 + 1;
    if (old != now) {
        r = func_003155A0(p, 1);
        r->kind = 0x15;
        func_001204B0(r->text, (const char *)(func_00390760(0xD)), func_00372250(k + 10), func_0030CB80(now));
    }
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* 0x00316710, 0x1CC bytes, matching. The same for value 0 (trait func_002FBDA0). */
int func_00316710(CmdRecord *p)
{
    return raise_value(p, 0, func_002FBDA0);
}

/* 0x003168E0, 0x1CC bytes, matching. The same for value 1 (trait func_002FBDA0). */
int func_003168E0(CmdRecord *p)
{
    return raise_value(p, 1, func_002FBDA0);
}

/* 0x00316AB0, 0x1CC bytes, matching. The same for value 2 (trait func_002FBD80). */
int func_00316AB0(CmdRecord *p)
{
    return raise_value(p, 2, func_002FBD80);
}

/* (an enum: the original keeps its copies apart from the ints) */
typedef enum { RAISE_NONE = -1, RAISE_0 } Raise;

/* 0x00316C80, 0x2C8 bytes, matching. Command result: all three values raised by up to 20 (message 0xC),
 * then each grade change (kind 0x15, message 0xD). */
int func_00316C80(CmdRecord *p)
{
    int k;
    int home;
    Raise m;
    int t;
    int old;
    int slot;
    CmdResult *r;
    int b;
    int c;
    int a;

    r = func_003155A0(p, 0);
    m = raise_by_20(p, 0);
    a = m;
    b = raise_by_20(p, 1);
    c = raise_by_20(p, 2);
    r->kind = 1;
    r->v[0] = m;
    r->v[1] = b;
    r->v[2] = c;
    m = b < m ? m : b;
    m = c < m ? m : c;
    func_001204B0(r->text, (const char *)(func_00390760(0xC)), func_0030CB80(m));
    slot = 1;
    for (k = 0; k < 3; k++) {
        t = a;
        if (k == 1)
            t = b;
        else if (k == 2)
            t = c;

        old = func_002F9480(p->f, k);
        m = ((int)(t + func_002F9390(p->f, k)) < 400 ? (int)(t + func_002F9390(p->f, k)) : 400) / 100 + 1;
        if (old != m) {
            r = func_003155A0(p, slot);
            r->kind = 0x15;
            func_001204B0(r->text, (const char *)(func_00390760(0xD)), func_00372250(k + 10), func_0030CB80(m));
            slot++;
        }
    }
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

int func_002FBE20(int f);
int func_002F6C20(u32 i, int k);
int func_002F6D10(u32 i, int k);
int func_002F6E00(u32 i, int k);
int func_002F6EF0(u32 i, int k);
void func_002F87D0(u32 *l, int n, int (*less)(u32, u32, int, int), int a, int b);

/* 0x00316F50, 0x94 bytes, matching. Command result: region `target` gets kind 0xB value 1 (message 0xE). */
int func_00316F50(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg = p->target;

    r->kind = 0xB;
    r->v[0] = reg;
    r->v[1] = 1;
    func_001204B0(r->text, (const char *)(func_00390760(0xE)), func_0030ABF0(reg));
    func_003155C0(p, &reg, 1);
    return 0;
}

/* 0x00316FF0, 0x94 bytes, matching. The same with value 2 (message 0x10D). */
int func_00316FF0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg = p->target;

    r->kind = 0xB;
    r->v[0] = reg;
    r->v[1] = 2;
    func_001204B0(r->text, (const char *)(func_00390760(0x10D)), func_0030ABF0(reg));
    func_003155C0(p, &reg, 1);
    return 0;
}

/* 0x00317090, 0x70 bytes, matching. Command result: kind 0xC (message 0xF). */
int func_00317090(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    r->kind = 0xC;
    func_001204B0(r->text, (const char *)(func_00390760(0xF)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}


/* 0x00317100, 0x280 bytes, matching. Command result: looking for a horse; found by chance (the best
 * func_002F50F0 / 4 + trait * 40 + bonuses, 58-100%) when the stable has room: a new horse
 * (kind 0xE, message 0x10), else nothing (kind 0x15, message 0x11). */
int func_00317100(CmdRecord *p)
{
    CmdResult *r;
    int reg[28], n, t, best, k, a, b, v;
    u32 *o;
    u8 buf[0x24];
    char name[32];

    r = func_003155A0(p, 0);
    o = func_002F7B10();

    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, p->f, 0, 1, 0);
    t = func_002FBE20(p->f);
    best = 0;
    for (k = 0; k < n; k++, o++) {
        int s = func_002F50F0(*o);

        if (best < s)
            best = s;
    }
    a = 2;
    if (func_002FB2A0(p->f) != 0 && is_officer(func_00327870()))
        a = 6;
    b = 2;
    if (func_002FB2A0(p->f) != 0 && SLOT_USED() != 0)
        b = 6;
    v = best / 4 + t * 0x28 + a * b;
    v = v > 0x3A ? v : 0x3A;
    v = v > 100 ? 100 : v;
    if (func_0030CB50(v) != 0 && func_001A06D0() != 0) {
        u32 h = func_001A0670();
        u8 *rec;

        r->v[1] = h;
        func_001A0650(buf);
        buf[4] = h;
        rec = func_0019FBC0(h);
        func_0011EB80(rec, buf, 0x24);
        r->kind = 0xE;
        func_00120928(name, (char *)func_0019FBC0(h) + 0x13);
        func_001204B0(r->text, (const char *)(func_00390760(0x10)), name);
        func_0038BE90(PS2_ADDR(rec));
        r->v[0x1E] = 1;
        func_0038BE00(h, 0, 0);
    } else {
        r->kind = 0x15;
        func_001204B0(r->text, (const char *)(func_00390760(0x11)));
        r->v[0x1E] = 2;
    }
    func_003155C0(p, reg, func_002FBF20(p->f, 2, reg));
    func_003F4D20(0x10);
    return 0;
}

/* Officer `i`'s riding skills (kinds 4 and 0xE in both skill lists). */
static inline int riding(u32 i)
{
    int s = 0, k;

    for (k = 0; k < 4; k++) {
        int c = func_002F6C20(i, k);

        if (c == 4 || c == 0xE)
            s += func_002F6D10(i, k);
    }
    for (k = 0; k < 10; k++) {
        int c = func_002F6E00(i, k);

        if (c == 4 || c == 0xE)
            s += func_002F6EF0(i, k);
    }
    return s;
}

/* 0x00317380, 0x1B8 bytes, matching. Order: the better rider first, then the higher func_002F34E0, then
 * the lower number. */
int func_00317380(int i, int j)
{
    int a = 0, b = 0, k, x, y;

    for (k = 0; k < 4; k++) {
        int c = func_002F6C20(i, k);

        if (c == 4 || c == 0xE)
            a += func_002F6D10(i, k);
        c = func_002F6C20(j, k);
        if (c == 4 || c == 0xE)
            b += func_002F6D10(j, k);
    }
    for (k = 0; k < 10; k++) {
        int c = func_002F6E00(i, k);

        if (c == 4 || c == 0xE)
            a += func_002F6EF0(i, k);
        c = func_002F6E00(j, k);
        if (c == 4 || c == 0xE)
            b += func_002F6EF0(j, k);
    }
    if (b < a)
        return 1;
    if (a < b)
        return 0;
    x = func_002F34E0(i);
    y = func_002F34E0(j);
    if (y < x)
        return 1;
    if (x < y)
        return 0;
    return i < j;
}

/* 0x00317540, 0x364 bytes. Command result: training the stable's horse `target` with the best
 * rider (kind 0xE, message 0x12): experience from the rider, the force's value and bonuses,
 * at most 99999 in all. */
int func_00317540(CmdRecord *p)
{
    int t;
    u8 *hr;
    int tot;
    int s;
    int n;
    u32 *o;
    u32 best;
    int b;
    char *name;
    int h;
    int fv;
    int base;
    u8 st[12];
    int a;
    CmdResult *r = func_003155A0(p, 0);
    int gain;
    int home;

    func_002F7B10();
    func_002CAD90(st);
    h = st[p->target];
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, p->f, 0, 0, 0);
    o = func_002F7B10();
    func_002F87D0(o, n, (int (*)(u32, u32, int, int))func_00317380, -1, -1);
    best = o[0];
    s = riding(best);
    hr = func_0019FBC0(h);
    {
        int lv = hr[8];

        if (s > 7 && s - lv > 1)
            base = 2000;
        else if (s - lv > 1)
            base = 0x5DC;
        else
            base = 1000;
    }
    fv = func_002FABC0(p->f) / 2;
    a = 2;
    if (func_002FB2A0(p->f) != 0 && is_officer(func_00327870()))
        a = 6;
    b = 2;
    if (func_002FB2A0(p->f) != 0 && SLOT_USED() != 0)
        b = 6;
    t = func_002FBE20(p->f);
    gain = t * 500 + (base + fv + func_0030CB00(a) * 100 + func_0030CB00(b) * 100);
    r->v[4] = *(int *)func_0019FBC0(h);
    gain *= 2;
    r->v[3] = gain;
    tot = gain + *(int *)func_0019FBC0(h) < 99999 ? gain + *(int *)func_0019FBC0(h) : 99999;
    func_0038BE00(h, best, gain);
    r->kind = 0xE;
    r->v[1] = h;
    r->v[2] = best;
    name = (char *)func_0019FBC0(h) + 0x13;
    func_001204B0(r->text, (const char *)(func_00390760(0x12)), name, func_0030CB80(r->v[3]),
                  func_0030CB80(tot));
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* Command result: officer `target` gets `v` soldiers (kind 10, message `m`). */
static inline int give_soldiers(CmdRecord *p, int m, int v)
{
    CmdResult *r = func_003155A0(p, 0);
    u32 i;
    int reg;

    r->kind = 10;
    i = p->target;
    r->v[0] = i;
    r->v[1] = v;
    func_001204B0(r->text, (const char *)(func_00390760(m)), func_002F2890(i));
    reg = func_002F5CC0(i);
    func_003155C0(p, &reg, 1);
    return 0;
}

/* 0x003178C0, 0xA0 bytes, matching. 1000 soldiers (message 0x16). */
int func_003178C0(CmdRecord *p)
{
    return give_soldiers(p, 0x16, 1000);
}

/* 0x00317960, 0xA0 bytes, matching. 2000 soldiers (message 0x17). */
int func_00317960(CmdRecord *p)
{
    return give_soldiers(p, 0x17, 2000);
}

/* 0x00317A00, 0xA4 bytes, matching. Back to its most (message 0x18). */
int func_00317A00(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    u32 i;
    int reg;

    r->kind = 10;
    i = p->target;
    r->v[0] = i;
    r->v[1] = func_002F38F0(i);
    func_001204B0(r->text, (const char *)(func_00390760(0x18)), func_002F2890(i));
    reg = func_002F5CC0(i);
    func_003155C0(p, &reg, 1);
    return 0;
}

/* Command result: every officer gets `v` soldiers (kind 0xC, message `m`). */
static inline int all_soldiers(CmdRecord *p, int m, int v)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    r->kind = 0xC;
    r->v[1] = v;
    func_001204B0(r->text, (const char *)(func_00390760(m)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00317AB0, 0x78 bytes, matching. 500 soldiers each (message 0x19). */
int func_00317AB0(CmdRecord *p)
{
    return all_soldiers(p, 0x19, 500);
}

/* 0x00317B30, 0x78 bytes, matching. 1000 each (message 0x1A). */
int func_00317B30(CmdRecord *p)
{
    return all_soldiers(p, 0x1A, 1000);
}

/* 0x00317BB0, 0x78 bytes, matching. 2000 each (message 0x1B). */
int func_00317BB0(CmdRecord *p)
{
    return all_soldiers(p, 0x1B, 2000);
}

extern u32 g_00428348[];                 /* experience needed per level */
extern const char g_00447840[];          /* an empty text */

/* 0x00317C30, 0x104 bytes. Command result: kind 0xC, (the square root of the player's fame
 * value + 2 + 0-root) hundreds (message 0x1C). */
int func_00317C30(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28], v = 0, s, x;

    if (func_002FB2A0(p->f) != 0)
        v = func_0011B740(func_00327E90());
    s = (int)sqrtf((float)v);
    x = func_0030CB00(s + 1);
    r->kind = 0xC;
    v = (s + 2 + x) * 100;
    r->v[1] = v;
    func_001204B0(r->text, (const char *)(func_00390760(0x1C)), func_0030CB80(v));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00317D40, 0xCC bytes, matching. Command result: kind 0xC (message 0x1D), a success by chance from the
 * player's fame (100%, 30% at 9, 5% above). */
int func_00317D40(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    if (func_002FB2A0(p->f) != 0) {
        int e = func_00327E90();
        int pct = 100;

        if (e == 9)
            pct = 0x1E;
        else if (e >= 10)
            pct = 5;
        r->v[0xE] = 0;
        if (pct != 0 && func_0030CB50(pct) != 0)
            r->v[0xE] = 1;
    }
    r->kind = 0xC;
    func_001204B0(r->text, (const char *)(func_00390760(0x1D)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00317E10, 0x70 bytes, matching. Command result: kind 0xC (message 0x1E). */
int func_00317E10(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    r->kind = 0xC;
    func_001204B0(r->text, (const char *)(func_00390760(0x1E)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* The second result: officer `i` joins force `f` (kind 0x15, message 0x72). */
static inline void joined(CmdRecord *p, u32 i)
{
    CmdResult *r = func_003155A0(p, 1);
    char a[32], b[32];

    r->kind = 0x15;
    func_00120928(a, func_002F2890(i));
    func_00120928(b, func_002F8DB0(p->f));
    func_001204B0(r->text, (const char *)(func_00390760(0x72)), a, b);
    r->v[0x1E] = 1;
}

/* 0x00317E80, 0x340 bytes, matching. Command result: searching for an officer (0x1D in the force's
 * regions, else anywhere): one found by chance (40% / 60% named, plus the force's value and
 * bonuses) is met (0x20 refuses, 0x21 joins), else none (0x1F). */
int func_00317E80(CmdRecord *p)
{
    CmdResult *r;
    int reg[27], n, found, fv, a, b, at;
    u32 i;
    int k;
    u32 *o;

    r = func_003155A0(p, 0);
    o = func_002F7B10();

    if (p->cmd == 0x1D)
        n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8740, p->f, 0, 0, 0);
    else
        n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8710, 0, 0, 0, 0);
    found = 0;
    i = 0x19F;
    if (n != 0) {
        func_002F7C40(o, n);
        fv = func_002FABC0(p->f);
        a = 0;
        if (func_002FB2A0(p->f) != 0 && is_officer(func_00327870()))
            a = 0x14;
        b = 0;
        if (func_002FB2A0(p->f) != 0 && SLOT_USED() != 0)
            b = 10;
        for (k = 0; k < n; k++, o++) {
            int c;

            i = *o;
            c = func_002F3F20(i) != 0 ? 0x3C : 0x28;
            if (func_0030CB50(c + (b + (fv + a))) != 0) {
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        r->v[0x1E] = 2;
        r->kind = 0x15;
        r->v[0] = 0x19F;
        func_001204B0(r->text, (const char *)(func_00390760(0x1F)));
        func_003155C0(p, reg, func_002FB320(p->f, reg));
    } else {
        func_002F7290(i);
        at = func_002F5CC0(i);
        if (func_00308890(i, p->f) != 0) {
            r->kind = 2;
            r->v[0] = i;
            func_001204B0(r->text, (const char *)(func_00390760(0x21)), func_0030ABF0(at), func_002F2890(i));
            joined(p, i);
        } else {
            r->kind = 0x15;
            r->v[0] = 0x19F;
            func_001204B0(r->text, (const char *)(func_00390760(0x20)), func_0030ABF0(at), func_002F2890(i));
            r->v[0x1E] = 2;
        }
        func_003155C0(p, &at, 1);
    }
    return 0;
}

/* Persuading officer `target` (by `test`): refused (`no`) or joins (`yes` from a force,
 * 0x24 when free). */
static inline int persuade(CmdRecord *p, int (*test)(u32, int), int no, int yes)
{
    CmdResult *r = func_003155A0(p, 0);
    u32 i = p->target;
    int ok = 1, g, at;
    char a[28], b[32];

    if (test(i, p->f) == 0)
        ok = 0;
    if (ok) {
        r->kind = 2;
        r->v[0] = i;
        g = func_002F4080(i);
        if (is_force(g)) {
            func_00120928(a, func_002F8DB0(g));
            func_00120928(b, func_002F2890(i));
            func_001204B0(r->text, (const char *)(func_00390760(yes)), b, a);
        } else {
            func_001204B0(r->text, (const char *)(func_00390760(0x24)), func_002F2890(i));
        }
        /* (joined(), inlined) */
        r = func_003155A0(p, 1);
        r->kind = 0x15;
        func_00120928(a, func_002F2890(i));
        func_00120928(b, func_002F8DB0(p->f));
        func_001204B0(r->text, (const char *)(func_00390760(0x72)), a, b);
        r->v[0x1E] = 1;
    } else {
        r->kind = 0x15;
        r->v[0] = 0x19F;
        func_001204B0(r->text, (const char *)(func_00390760(no)), func_002F2890(i));
        r->v[0x1E] = 2;
    }
    at = func_002F5CC0(i);
    func_003155C0(p, &at, 1);
    return 0;
}

/* 0x003181C0, 0x1DC bytes, matching. Command result: persuading an officer (func_00308B40; 0x22 / 0x23). */
int func_003181C0(CmdRecord *p)
{
    return persuade(p, func_00308B40, 0x22, 0x23);
}

/* 0x003183A0, 0x1C0 bytes, matching. Command result: an officer joins at once (kind 2, message 0x72; the
 * list of five joined, most recent first), or none (kind 0x15, message 0x25). */
int func_003183A0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[27], k, empty = 1, at;
    int i;
    char a[32], b[32];

    for (k = 0; k < 5; k++) {
        if (r->v[k] != 0) {
            empty = 0;
            break;
        }
    }
    if (empty) {
        r->v[0] = 0x19F;
        r->v[1] = 0x19F;
        r->v[2] = 0x19F;
        r->v[3] = 0x19F;
        r->v[4] = 0x19F;
    }
    i = p->target;
    if (is_officer(i)) {
        int first;

        r->kind = 2;
        first = r->v[0];
        for (k = 0; k < 5; k++) {
            if (is_officer(r->v[k]) && r->v[k] == i) {
                r->v[k] = first;
                break;
            }
        }
        r->v[0] = i;
        func_00120928(a, func_002F2890(i));
        func_00120928(b, func_002F8DB0(p->f));
        func_001204B0(r->text, (const char *)(func_00390760(0x72)), a, b);
        at = func_002F5CC0(i);
        func_003155C0(p, &at, 1);
        r->v[0x1E] = 1;
    } else {
        r->kind = 0x15;
        func_001204B0(r->text, (const char *)(func_00390760(0x25)));
        func_003155C0(p, reg, func_0030B3B0(reg));
        r->v[0x1E] = 2;
    }
    func_0030B330();
    return 0;
}

/* 0x00318560, 0xA4 bytes, matching. Whether officer `i` accepts force `f` (always without a role; else
 * when tied, or when its loyalty grade is below the player's fame). */
int func_00318560(u32 i, int f)
{
    int v;

    if (func_002F3DC0(i) == 0)
        return 1;
    v = func_003086C0(i, f);
    if (v == -1) {
        int m = func_002FB2A0(f) != 0 ? func_00327E90() : 0;

        v = func_002F4A70(i) < m ? 100 : 0;
    }
    return v == 100;
}

/* 0x00318610, 0x1DC bytes, matching. Command result: inviting an officer (func_00318560; 0x26 / 0x27). */
int func_00318610(CmdRecord *p)
{
    return persuade(p, func_00318560, 0x26, 0x27);
}

extern u8 g_00426620[];                  /* a table block holding them at +0x1D28 */

/* The level reached with experience `exp` (at most 0x13; the levels' experience as 0x002F72E0
 * reads it, inlined). */
static inline u8 level_of(u32 exp)
{
    u8 *t;
    int k;
    u8 lv;

    lv = 0;
    k = 0;
    t = g_00426620;
    for (; k < 0x13; k++) {
        int *a = (int *)(t + (u8)k * 4 + 0x1D28), *b = (int *)(t + (u8)(k + 1) * 4 + 0x1D28);

        if (exp >= *a && exp < *b) {
            lv = k;
            break;
        }
    }
    if (k >= 0x13)
        lv = 0x13;
    return lv;
}

/* 0x003187F0, 0x298 bytes, matching. Command result: officer `target` trains with the force's best officer
 * (kind 8, message 0x29): experience 1000-2000 by their level gap, plus the force's value and
 * bonuses; its new level (at most 0x13). */
int func_003187F0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    u32 i = p->target, tot;
    int a = func_002F41E0(func_002FB6F0(p->f)), b = func_002F41E0(i), base = 1000, fv, k, gain;
    int at;

    if (a > 0x11 && a - b > 1)
        base = 2000;
    else if (a - b > 1)
        base = 0x5DC;
    fv = func_002FABC0(p->f);
    k = 2;
    if (func_002FB2A0(p->f) != 0 && is_officer(func_00327870()))
        k = 6;
    if (func_002FB2A0(p->f) != 0 && SLOT_USED() != 0)
        k = 6;
    gain = base + fv + func_0030CB00(k) * 100 + func_0030CB00(2) * 100;
    r->kind = 8;
    r->v[0] = i;
    r->v[1] = gain;
    tot = (int)(gain + func_002F34E0(i)) < 99999 ? gain + func_002F34E0(i) : 99999;
    func_001204B0(r->text, (const char *)(func_00390760(0x29)), func_002F2890(i), func_0030CB80(gain), func_0030CB80(tot));
    func_002F41E0(i);
    r->v[2] = level_of(tot);
    at = func_002F5CC0(i);
    func_003155C0(p, &at, 1);
    return 0;
}

/* 0x00318A90, 0x108 bytes, matching. A duel roll between officers `i` and `j` on the stat of training
 * command `c`: half the stat plus 0-99 each; whether `i` wins. */
int func_00318A90(u32 i, u32 j, int c, int *pa, int *pb)
{
    int sj;
    int si;

#ifdef SW2E_PC
    si = sj = 0;   /* the original leaves both unset for other commands */
#endif
    switch (c) {
    case 0x24: case 0x28:
        si = func_002F5410(i);
        sj = func_002F5410(j);
        break;
    case 0x25: case 0x29:
        si = func_002F4F60(i);
        sj = func_002F4F60(j);
        break;
    case 0x26: case 0x2A:
        si = func_002F4DD0(i);
        sj = func_002F4DD0(j);
        break;
    }
    si = si / 2 + func_0030CB00(100);
    sj = sj / 2 + func_0030CB00(100);
    *pa = si;
    *pb = sj;
    return si >= sj;
}

/* 0x00318BA0, 0x148 bytes, matching. Command result: a duel between officers `d` and `target` (kind 0xF,
 * message 0x10C): the winner first, a random order next, and whether it was close. */
void func_00318BA0(CmdRecord *p)
{
    char a[40];
    u32 j;
    char b[32];
    int close = 1;
    int c = p->cmd;
    CmdResult *r = func_003155A0(p, 0);
    int hi;
    u32 i = p->d;
    int sa;
    int sb;
    int lo;

    j = p->target;
    r->kind = 0xF;
    r->v[0] = i;
    r->v[1] = j;
    func_00120928(a, func_002F2890(i));
    func_00120928(b, func_002F2890(j));
    func_001204B0(r->text, (const char *)(func_00390760(0x10C)), a, b);
    if (c == 0x27)
        c = r->v[6];
    if (func_00318A90(i, j, c, &sa, &sb) != 0) {
        r->v[2] = i;
        r->v[3] = j;
    } else {
        r->v[2] = j;
        r->v[3] = i;
    }
    if (func_0030CB00(2) != 0) {
        r->v[4] = i;
        r->v[5] = j;
    } else {
        r->v[4] = j;
        r->v[5] = i;
    }
    hi = sa;
    lo = sb;
    if (sa < sb) {
        hi = sb;
        lo = sa;
    }
    if (hi >= lo * 2)
        close = 0;
    r->v[0x1D] = close;
}

/* 0x00318CF0, 0x00318D40, 0x00318D90, 0x44 bytes each. The duel, at the home region. */
/* 0x00318CF0, 0x44 bytes, matching. */
int func_00318CF0(CmdRecord *p)
{
    int home;

    func_00318BA0(p);
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* 0x00318D40, 0x44 bytes, matching. */
int func_00318D40(CmdRecord *p)
{
    int home;

    func_00318BA0(p);
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* 0x00318D90, 0x44 bytes, matching. */
int func_00318D90(CmdRecord *p)
{
    int home;

    func_00318BA0(p);
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* 0x00318DE0, 0x74 bytes, matching. The same on a random stat (commands 0x24-0x26). */
int func_00318DE0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int home;

    r->v[6] = func_003276C0() % 3 + 0x24;
    func_00318BA0(p);
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    return 0;
}

/* 0x00318E60, 0x110 bytes, matching. Command result kind 0x10: eight of the force's officers at random,
 * the other slots empty. */
void func_00318E60(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int f = p->f;
    int n, k;
    u32 *o;

    r->kind = 0x10;
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 0, 0);
    o = func_002F7B10();
    func_002F7C40(o, n);
    for (k = 0; k < 8; k++)
        r->v[6 + k] = o[k];
    r->v[2] = 0x19F;
    r->v[3] = 0x19F;
    r->v[0xE] = 0;
    r->v[0xF] = 0x19F;
    r->v[0x10] = 0x19F;
    r->v[0x11] = 0x19F;
    r->v[0x12] = 0x19F;
    r->v[0x13] = 0x19F;
    r->v[0x14] = 0x19F;
    r->v[0x15] = 0x19F;
    r->v[0x16] = 0x19F;
    r->v[0x17] = 0x19F;
    r->v[0x18] = 0x19F;
    r->v[0x19] = 0x19F;
    r->v[0x1A] = 0x19F;
    r->v[0x1B] = 0x19F;
    r->v[0x1C] = 0x19F;
    func_001204B0(r->text, g_00447840);
}

/* 0x00318F70, 0x00318FC0, 0x00319010, 0x44 bytes each. The same, over all regions. */
/* 0x00318F70, 0x44 bytes, matching. */
int func_00318F70(CmdRecord *p)
{
    int reg[28];

    func_00318E60(p);
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00318FC0, 0x44 bytes, matching. */
int func_00318FC0(CmdRecord *p)
{
    int reg[28];

    func_00318E60(p);
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x00319010, 0x44 bytes, matching. */
int func_00319010(CmdRecord *p)
{
    int reg[28];

    func_00318E60(p);
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* A tie with force `target` (kind 3, tie `k`, message `m`), both homes shown. */
static inline int tie_result(CmdRecord *p, int k, int m)
{
    CmdResult *r = func_003155A0(p, 0);
    int g = p->target, homes[2];

    r->kind = 3;
    r->v[0] = g;
    r->v[1] = k;
    r->v[2] = 1;
    func_001204B0(r->text, (const char *)(func_00390760(m)), func_002F8DB0(func_002FB2A0(p->f) != 0 ? g : p->f));
    homes[0] = func_002FB2D0(p->f);
    homes[1] = func_002FB2D0(g);
    func_003155C0(p, homes, 2);
    return 0;
}

/* 0x00319060, 0xD0 bytes, matching. Command result: an alliance (tie 4, message 0x3C). */
int func_00319060(CmdRecord *p)
{
    return tie_result(p, 4, 0x3C);
}

/* 0x00319130, 0xD0 bytes, matching. Command result: a truce (tie 0xC, message 0x3D). */
int func_00319130(CmdRecord *p)
{
    return tie_result(p, 0xC, 0x3D);
}

/* 0x00319200, 0x98 bytes, matching. Command result: kind 0xC about force `target` (message 0x3E). */
int func_00319200(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int g = p->target, reg[28];

    r->kind = 0xC;
    r->v[0] = g;
    func_001204B0(r->text, (const char *)(func_00390760(0x3E)), func_002F8DB0(g));
    func_003155C0(p, reg, func_002FB320(g, reg));
    return 0;
}

/* 0x003192A0, 0x4A4 bytes, matching. Command result: force `f` demands force `target`'s submission (kind
 * 4; at war or not): a computer target gives in when clearly weaker (sizes, officers and values,
 * weighed by fame, bonuses and its kind) and by the fame's chance; messages 0x3F-0x42. */
int func_003192A0(CmdRecord *p)
{
    CmdResult *r;
    int g;
    int ok;
    int homes[2];
    int fo;
    char a[40];
    char b[32];
    int fame;
    int fg;
    int fv;
    int ba;
    int bb;
    int fn;
    int go;
    int gn;
    int war;
    int gr;
    int w;
    int div;
    int mul;
    int gap;
    int own;
    int other;
    int power;
    int t;
    int fr;
    int x;
    int y;

    r = func_003155A0(p, 0);
    g = p->target;
    ok = 1;
    war = 0;
    if (func_002F9C90(p->f, g) == 3)
        war = 1;
    if (func_002FB2A0(g) == 0) {

        fame = 0;
        if (func_002FB2A0(p->f) != 0)
            fame = func_00327E90();
        fg = 3;
        if (fame < 3)
            fg = 1;
        else if (fame < 10)
            fg = 2;
        fv = func_002FABC0(p->f) / 300 + 1;
        ba = 1;
        if (func_002FB2A0(p->f) != 0 && is_officer(func_00327870()))
            ba = 2;
        bb = 1;
        if (func_002FB2A0(p->f) != 0 && SLOT_USED() != 0)
            bb = 2;
        fo = func_002FB470(p->f);
        fn = func_002FB430(p->f);
        fr = func_002FB3B0(p->f);
        own = (fn + fr) * 100;
        own += fo / 100;
        power = bb * (ba * (fg * fv));
        go = func_002FB470(g);
        gn = func_002FB430(g);
        gr = func_002FB3B0(g);
        other = (gn + gr) * 100;
        other += go / 100;
        t = func_002FA490(g);
        if (t == 2)
            w = 0x32;
        else if (t == 1)
            w = 0x1E;
        else
            w = 10;
        if (war == 0)
            w = w / 2;
        if (func_002FB500(p->f, g) != 0)
            div = 1;
        else
            div = 10;
        mul = 4;
        if (war != 0)
            mul = 7;
        x = func_002FABC0(p->f);
        y = func_002FABC0(g);
        if (y < x)
            gap = (x - y) / 100 + 1;
        else
            gap = 1;
        ok = other * w < gap * (own * power) / div;
        if (ok)
            ok = gr * mul < fr;
        if (ok)
            ok = func_0011B740(fame) > func_0030CB00(10);
    }
    r->kind = 4;
    r->v[0] = g;
    r->v[2] = war;
    func_00120928(a, func_002F8DB0(g));
    func_00120928(b, func_002F8DB0(p->f));
    if (ok != 0) {
        r->v[1] = 1;
        if (war != 0)
            func_001204B0(r->text, (const char *)(func_00390760(0x3F)), a, b);
        else
            func_001204B0(r->text, (const char *)(func_00390760(0x41)), a, b);
        r->v[0x1E] = 1;
    } else {
        r->v[1] = 0;
        if (war != 0)
            func_001204B0(r->text, (const char *)(func_00390760(0x40)), a, b);
        else
            func_001204B0(r->text, (const char *)(func_00390760(0x42)), a, b);
        r->v[0x1E] = 2;
    }
    homes[0] = func_002FB2D0(p->f);
    homes[1] = func_002FB2D0(g);
    func_003155C0(p, homes, 2);
    return 0;
}

/* 0x00319750, 0xA4 bytes, matching. Command result: kind 0xC about force `target` (message 0x43). */
int func_00319750(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int g = p->target, homes[2];

    r->kind = 0xC;
    r->v[0] = g;
    func_001204B0(r->text, (const char *)(func_00390760(0x43)), func_002F8DB0(g));
    homes[0] = func_002FB2D0(p->f);
    homes[1] = func_002FB2D0(g);
    func_003155C0(p, homes, 2);
    return 0;
}

/* Whether officer `i` is one of the special leaders (0xD, 0x9F, 0xA2, 0xA3). */
#define SPECIAL_LEAD(i) ((i) == 0xD || (i) == 0x9F || (u32)((i) - 0xA2) < 2)

/* 0x00319800, 0x3D4 bytes, matching. Command result: force `target` changes its policy (kind 0x11, message
 * 0x45) when its regions' +0x12 values pay for the next one (policy 0xD's successor by its
 * leader, needing fame -15 or 15 for the player; else func_002F9730), or keeps a cheaper one;
 * else nothing (kind 0xC, message 0x44). */
#pragma push
#pragma opt_propagation off
int func_00319800(CmdRecord *p)
{
    CmdResult *r;
    int g, reg[26], s, x, pol, ok, ok2, next, cur;
    u32 lead;

    g = p->target;
    ok2 = 0;
    ok = 0;
    r = func_003155A0(p, 0);
    x = 0;
    s = 0;
    for (; x < 0x19; x++) {
        x = func_0030C1C0(x, g);
        if (x > 0x18)
            break;
        s += func_0030AD80(x);
    }
    pol = func_002F95C0(g);
    if (s >= func_002F9690(pol == -1 ? 0 : pol + 1, &next)) {
        if (pol == 0xD) {
            if (func_002FB2A0(g) == 0)
                ok = 0;
            else if (func_00327E90() == -0xF || func_00327E90() == 0xF)
                ok = 1;
        } else {
            ok = 1;
        }
    }
    if (s >= func_002F9690(pol, &cur))
        ok2 = 1;
    if (pol == 0xE) {
        ok = 0;
        ok2 = 0;
    }
    lead = func_002F8F20(g);
    if (ok) {
        if (pol == 0xD) {
            if (SPECIAL_LEAD(lead))
                next = 0x62;
            else if (func_002F68E0(lead) == 0)
                next = 0x63;
            else if (func_002F68E0(lead) == 1)
                next = 0x61;
            else if (func_002F68E0(lead) == 2)
                next = 0x62;
            else
                next = 0x61;
        } else {
            next = func_002F9730(g, next, s);
            if (next == 100)
                ok = 0;
        }
    } else if (ok2) {
        cur = func_002F9730(g, cur, s);
        if (cur == 100)
            ok2 = 0;
    }
    if (ok || ok2) {
        r->kind = 0x11;
        r->v[0] = g;
        r->v[1] = cur;
        if (ok)
            r->v[1] = next;
        func_001204B0(r->text, (const char *)(func_00390760(0x45)), func_002F2890(lead), func_003725F0(r->v[1]));
        r->v[0x1E] = 1;
        func_002F94C0((u32)r->v[0], (u16)r->v[1]);
        if (func_00328230() == 0 && next == 0x62 && SPECIAL_LEAD(lead)) {
            CmdResult *q = func_003155A0(p, 1);

            q->kind = 0x15;
            func_001204B0(q->text, (const char *)(func_00390760(0x8D)), func_002F2BB0(lead));
        }
    } else {
        r->kind = 0xC;
        r->v[1] = -1;
        func_001204B0(r->text, (const char *)(func_00390760(0x44)));
        r->v[0x1E] = 2;
    }
    func_003155C0(p, reg, func_002FB320(g, reg));
    func_003F4D20(0xB);
    return 0;
}
#pragma pop

/* 0x00319BE0, 0x70 bytes, matching. Command result kind 0x14 for `target`, at the home region. */
int func_00319BE0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int t = p->target, home;

    r->kind = 0x14;
    r->v[0] = t;
    func_001204B0(r->text, g_00447840);
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
    func_003F4D20(9);
    return 0;
}

extern u32 g_00414BA0[3];                /* by command: a horse kind wanted */
extern int g_00414BB0[2][3];             /* by command: the skills it may teach the force */

/* Three words the original copies as floats (a struct copy). */
typedef union { float f[3]; u32 w[3]; int i[3]; } HorseKinds;

/* 0x00319C50, 0x114 bytes, matching. Whether the stable has room for a horse of command `c`'s kind and
 * has none of it yet; the first free slot into `out` (-1 for none). */
int func_00319C50(int *out, int f, int c)
{
    HorseKinds kinds = *(HorseKinds *)g_00414BA0;
    int row, k, n;
    u32 *want;

    row = c == 0x32 ? 0 : c == 0x33 ? 1 : 2;
    n = 0;
    *out = -1;
    want = &kinds.w[row];
    for (k = 0; k < 4; k++) {
        if (func_0019FBC0(k)[4] != 4) {
            u32 h = func_0019FBC0(k)[5];

            if (*want == h)
                return 0;
            n++;
        } else {
            if (*out == -1)
                *out = k;
        }
    }
    return n != 4;
}

typedef union { float f[6]; int i[2][3]; } SkillRows;   /* copied as floats */

/* 0x00319D70, 0x130 bytes. The skill of command `c`'s three force `f` knows least (below its
 * limit): the skill into `skill`, its level into `lv`; 0 when none. */
int func_00319D70(int *skill, int *lv, int f, int c)
{
    SkillRows t = *(SkillRows *)g_00414BB0;
    int *row, s, k, found = 0, l;

    *lv = 4;
    row = t.i[c != 0x32];
    for (k = 0; k < 3; k++) {
        s = row[k];
        l = func_002FA9E0(f, s);
        if (l < func_0030AB50(s) && l < *lv) {
            *lv = l;
            found = 1;
            *skill = s;
        }
    }
    return found;
}

/* 0x00319EA0, 0x19C bytes, matching. Whether command `c` brings force `f` a horse or a skill as well
 * (below the value limits, by chance from its size and fame). */
int func_00319EA0(int f, int c)
{
    int s, l, h, fame, r, v, pct;

    if (func_002FABC0(f) >= 1000)
        return 0;
    if (func_002FAAD0(f) >= 1000)
        return 0;
    if (func_00319C50(&h, f, c) == 0 && func_00319D70(&s, &l, f, c) == 0)
        return 0;
    if (func_002FB2A0(f) != 0)
        fame = func_0011B740(func_00327E90());
    else
        fame = 0;
    r = func_002FB3B0(f);
    v = func_002FABC0(f);
    pct = r + fame * 3 + 10;
    if (pct < 0xB)
        pct = 0xB;
    pct = pct < 0x4F ? pct : 0x4F;
    if (c == 0x33) {
        pct = v / 100 + (r + fame * 2) + 10;
        if (pct < 0xB)
            pct = 0xB;
        pct = pct < 0x4A ? pct : 0x4A;
    }
    if (func_0030CB50(pct) == 0)
        return 0;
    return 1;
}

#define AT_MOST(top, x) ((x) < (top) ? (x) : (top))
#define AT_LEAST(low, x) ((x) < (low) ? (low) : (x))

/* 0x0031A040, 0x490 bytes, matching. Command result: a market (gold, message 6) or by chance a good trade
 * (more gold, message 7, maybe more through func_00319EA0); whether more follows. */
int func_0031A040(CmdRecord *p)
{
    int f = p->f, c, fame, fv, b, ok, n, s, m, x, y;
    CmdResult *r;

    func_002F8F20(f);
    c = p->cmd;
    ok = 0;
    r = func_003155A0(p, 0);
    fame = func_002FB2A0(f) != 0 ? func_0011B740(func_00327E90()) : 0;
    fv = func_002FABC0(f) / 100;
    b = 0;
    if (func_002FB2A0(f) != 0 && is_officer(func_00327870()))
        b = 5;
    if (func_002FB2A0(f) != 0 && SLOT_USED() != 0)
        b = 5;
    n = func_002FB430(f);
    s = func_002FB3B0(f);
    m = 2;
    if (c == 0x33)
        m = 4;
    if (func_0030CB50(AT_LEAST(0x29, AT_MOST(100,
                b + (fv + fame * m) + (int)v_sqrt((float)(n + s)) + 0x28))) == 0) {
        x = func_002FB2A0(f) != 0 ? func_0011B740(func_00327E90()) * 10 : 100;
        y = func_0030CB00(4) * 0x32;
        b = func_002FB2A0(f) != 0 ? (500 - x - y) / 0x14 * 10 : 0;
        r->kind = 0;
        r->v[0] = (b + (y + (x + 500))) / 10 * 10;
        func_001204B0(r->text, (const char *)(func_00390760(6)), func_00372250(p->cmd), func_0030CB80(r->v[0]));
        r->v[0x1E] = 2;
    } else {
        x = 200;
        if (func_002FB2A0(f) != 0) {
            x = func_00327E90() < 0 ? 0x14 : 10;
            x *= func_0011B740(func_00327E90());
        }
        y = func_0030CB00(5) * 0x32;
        r->kind = 0;
        r->v[0] = p->f;
        r->v[0] = (y + (x + 0x5DC)) / 10 * 10;
        func_001204B0(r->text, (const char *)(func_00390760(7)), func_00372250(p->cmd), func_0030CB80(r->v[0]));
        if (func_00319EA0(f, p->cmd) != 0)
            ok = 1;
        r->v[0x1E] = 1;
    }
    return ok;
}

/* A market command (`c`, horse sound `snd`, trait list `t`): on a good trade the force's value
 * grows (up to 5, message 10), then a horse (message 9) or a skill (message 8). */
static inline int market(CmdRecord *p, int c, int snd, int t)
{
    CmdResult *r;
    int s, l, h, reg[25], inc;
    u8 *name;

    func_003155A0(p, 1);   /* (the original asks for the result twice) */
    r = func_003155A0(p, 1);
    if (func_0031A040(p) != 0) {
        r->kind = 0x15;
        inc = 1000 - func_002FABC0(p->f) > 1000 - func_002FAAD0(p->f) ? 1000 - func_002FAAD0(p->f) : 1000 - func_002FABC0(p->f);
        inc = inc < 5 ? inc : 5;
        r->v[0] = p->f;
        r->v[1] = inc;
        func_001204B0(r->text, (const char *)(func_00390760(10)), func_0030CB80(inc));
        func_002FAB40(p->f, inc + func_002FAAD0(p->f));
        if (func_00319C50(&h, p->f, c) != 0) {
            r = func_003155A0(p, 2);
            r->kind = 0xE;
            r->v[0] = p->f;
            r->v[1] = h;
            func_001A0020(snd);
            name = func_0019FBC0(h) + 0x13;
            func_001204B0(r->text, (const char *)(func_00390760(9)), name);
            func_0038BE90(PS2_ADDR(func_0019FBC0(h)));
            func_0038BE00(h, 0, 0);
        } else if (func_00319D70(&s, &l, p->f, c) != 0) {
            r = func_003155A0(p, 2);
            r->kind = 0x15;
            r->v[0] = p->f;
            r->v[1] = s;
            r->v[2] = l;
            func_001204B0(r->text, (const char *)(func_00390760(8)), g_0042D3E0[s], func_0030CB80(l + 1));
            func_002FAA50(p->f, s, l + 1);
        }
    }
    func_003155C0(p, reg, func_002FBF20(p->f, t, reg));
    func_003F4D20(10);
    return 0;
}

/* 0x0031A4D0, 0x26C bytes, matching. Command 0x32's market. */
int func_0031A4D0(CmdRecord *p)
{
    return market(p, 0x32, 0xD, 7);
}

/* 0x0031A740, 0x26C bytes, matching. Command 0x33's market. */
int func_0031A740(CmdRecord *p)
{
    return market(p, 0x33, 0xF, 8);
}

/* Whether officer `i` would flee (100% - its loyalty grade * 10): -1, else 0. */
static inline int flees(u32 i)
{
    int esc = 0;
    int pct = 100 - func_002F4A70(i) * 10;

    pct = pct > 100 ? 100 : pct;
    pct = pct > 0 ? pct : 0;
    if (func_0030CB50(pct) != 0)
        esc = -1;
    return esc;
}

/* 0x0031A9B0, 0x154 bytes, matching. Command result: winning officer `target` over (kind 5, message 0x46),
 * or failing (kind 0x15, message 0x47; it may flee). */
int func_0031A9B0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    u32 i = p->target;
    int at;

    if (func_00308F50(i, p->f) != 0) {
        r->kind = 5;
        r->v[0] = i;
        func_001204B0(r->text, (const char *)(func_00390760(0x46)), func_002F2890(i));
        r->v[0x1E] = 1;
    } else {
        int esc = flees(i);

        r->kind = 0x15;
        r->v[1] = i;
        r->v[2] = esc;
        func_001204B0(r->text, (const char *)(func_00390760(0x47)), func_002F2890(i));
        r->v[0x1E] = 2;
    }
    at = func_002F5CC0(i);
    func_003155C0(p, &at, 1);
    return 0;
}

/* Whether the player's infamy (a negative fame) spreads the trouble. */
static inline int infamy_spreads(void)
{
    int e = func_00327E90();

    if (e >= 0)
        return 0;
    if (func_0030CB50(func_0011B740(e) << 1) != 0)
        return 1;
    return 0;
}

/* 0x0031AB10, 0x388 bytes, matching. Command result: stirring up region `target`: the chance falls with
 * its troops and its officers' soldiers (and the player's fame); success (kind 5, message 0x48
 * / 0x49, with infamy a chance of more), else failure (kind 0x15, message 0x4A; one of its
 * officers may flee). */
int func_0031AB10(CmdRecord *p)
{
    CmdResult *r;
    u32 i;
    int reg;
    int cap;
    int t;
    int n;
    int s;
    int k;
    int bonus;
    int div;
    int v;
    int esc;
    u32 *o;

    r = func_003155A0(p, 0);
    reg = p->target;
    cap = func_0030ACE0(reg);
    t = func_0030B090(reg);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, reg, 0, 1, 0);
    o = func_002F7B10();
    s = 0;
    for (k = 0; k < n; k++, o++)
        s += func_002F3770(*o);
    bonus = 0;
    if (func_002FB2A0(p->f) != 0 && SLOT_USED() != 0)
        bonus = 0x14;
    div = func_0030C440(reg, p->f) != 0 ? 1 : 5;
    s = s / 1000 + n * 5;
    v = (bonus + 100 - t * 10) * (0xC - t * 10 / cap) / 10;
    v = s < v ? v : s;
    v -= s;
    v /= div;
    if (func_0030C250(reg) != 0)
        v = func_00308B70(v);
    if (func_0030CB50(v) != 0) {
        r->v[3] = infamy_spreads();
        r->kind = 5;
        r->v[0] = reg;
        if (func_002FB2A0(func_0030AFF0(reg)) != 0)
            func_001204B0(r->text, (const char *)(func_00390760(0x49)), func_0030ABF0(reg));
        else
            func_001204B0(r->text, (const char *)(func_00390760(0x48)), func_0030ABF0(reg));
        func_002FB2A0(p->f);
        r->v[0x1E] = 1;
    } else {
        esc = 0;
        i = 0x19F;
        if (n != 0) {
            o = func_002F7B10();
            i = o[func_0030CB00(n)];
            esc = flees(i);
        }
        r->kind = 0x15;
        r->v[1] = i;
        r->v[2] = esc;
        r->v[0] = 0x19;
        func_001204B0(r->text, (const char *)(func_00390760(0x4A)), func_0030ABF0(reg));
        r->v[0x1E] = 2;
    }
    func_003155C0(p, &reg, 1);
    return 0;
}

/* Whether officer `*o` follows the rebel `i` against `lead`. */
static inline int follows(CmdRecord *p, u32 *o, u32 i, u32 lead)
{
    int kg, x, a, b, y, e;

    if (func_002F77A0(*o, lead) != 0)
        return 0;
    if (func_002F78C0(*o, lead) != 0)
        return 0;
    if (func_002F7900(*o, lead) != 0)
        return 0;
    if (func_002F77A0(*o, i) != 0)
        return 1;
    if (func_002F78C0(*o, i) != 0)
        return 1;
    if (func_002F7900(*o, i) != 0)
        return 1;
    kg = 0;
    if (func_002FB2A0(p->f) != 0) {
        int m = func_00327E90();

        if (m < -10)
            kg = 2;
        else if (m <= -1)
            kg = 1;
        else
            kg = 0;
    }
    x = func_002F6FE0(*o, kg);
    a = func_002F4450(*o);
    b = func_002F4450(*o);
    y = func_00327C70() - func_002F3380(*o);
    e = 7 - func_002F4A70(i);
    return func_0030CB50(e * 7 + (x / 5 + a * b - y / 2));
}

/* A count that starts at 0 (an enum: the original does not fold its first use). */
typedef enum { JOIN_NONE, JOIN_ONE, JOIN_NEG = -1 } JoinCount;

/* 0x0031AEA0, 0x8F4 bytes, matching. Command result: inciting region `target`'s first officer to rebel
 * (not when tied to its leader; by chance from its liking, values and service): the region's
 * other officers follow (when tied to it, or by chance) or stay; the rebels win (kind 7,
 * message 0x4C) when their soldiers beat the others' with the troops, else lose (message 0x4D);
 * failure: kind 0x15, message 0x4E. */
int func_0031AEA0(CmdRecord *p)
{
    CmdResult *r;
    CmdResult *q;
    u32 i;
    u32 lead;
    int ok;
    int win;
    int m;
    u32 *l;
    int n;
    int k;
    int *q2;
    JoinCount nj;
    int nr;
    int sj;
    int sr;
    int reg;
    int joined[7];
    int rest[8];
    u32 *o;
    char rn[32];
    char nm[32];
    int kg;
    int x;
    int s;
    int a;
    int b;
    int y;
    int mul;
    int e;
    int v;

    r = func_003155A0(p, 0);
    reg = p->target;
    r->v[2] = 0x19F;
    m = func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, reg, 0, 0, 0);
    l = func_002F7B10();
    if (m != 0) {
        func_002F87D0(l, m, (int (*)(u32, u32, int, int))func_002F8B60, -1, -1);
    } else {
        m = func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, reg, 0, 0, 0);
        func_002F87D0(l, m, (int (*)(u32, u32, int, int))func_002F8B60, -1, -1);
    }
    i = l[0];
    lead = func_002F8F20(func_002F4080(i));
    if (func_002F77A0(i, lead) != 0) {
        ok = 0;
    } else if (func_002F78C0(i, lead) != 0) {
        ok = 0;
    } else if (func_002F7900(i, lead) != 0) {
        ok = 0;
    } else {
        kg = 0;
        if (func_002FB2A0(p->f) != 0) {
            int fame = func_00327E90();

            if (fame <= 0)
                kg = 0;
            else if (fame < 10)
                kg = 1;
            else
                kg = 2;
        }
        x = func_002F6FE0(i, kg);
        s = func_002FB3B0(p->f);
        a = func_002F4450(i);
        b = func_002F4450(i);
        y = func_00327C70() - func_002F3380(i);
        mul = func_002FABC0(p->f) > 0x1F4 ? 2 : 1;
        e = func_002F4A70(i) + 1;
        v = (x / 4 + s / 4 + mul * (a * b) - y / 2) / e;
        if (v > 0x51)
            v = 0x51;
        v = v > 0 ? v : 0;
        if (func_0030C250(reg) != 0)
            v = func_00308B70(v);
        ok = func_0030CB50(v);
    }
    func_00120928(rn, func_0030ABF0(reg));
    func_00120928(nm, func_002F2890(i));
    if (ok != 0) {
        r->v[0x1E] = 1;
        nr = 0;
        nj = 0;
        n = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, reg, 0, 1, 0);
        o = func_002F7B10();
        joined[nj] = i;
        nj++;
        for (k = 0; k < n; k++, o++) {
            if (*o == i)
                continue;
            if (follows(p, o, i, lead) != 0)
                joined[nj++] = *o;
            else
                rest[nr++] = *o;
        }
        sj = 0;
        for (k = 0; k < nj; k++)
            sj += func_002F3770(joined[k]);
        sr = 0;
        k = 0;
        if (nr > 0) {
            q2 = rest;
            do {
                sr += func_002F3770(*q2);
                k++;
                q2++;
            } while (k < nr);
        }
        win = sr * (func_0030B090(reg) + 10) / 10 < sj;
        r->kind = 6;
        func_001204B0(r->text, (const char *)(func_00390760(0x4B)), nm, rn);
        r->v[0] = reg;
        r->v[2] = i;
        q = func_003155A0(p, 1);
        for (k = 0; k < 5; k++) {
            q->v[3 + k] = 0x19F;
            q->v[8 + k] = 0x19F;
        }
        if (win != 0) {
            q->kind = 7;
            q->v[0] = reg;
            q->v[2] = i;
            q->v[1] = 1;
            for (k = 0; k < nj; k++)
                q->v[3 + k] = joined[k];
            for (k = 0; k < nr; k++)
                q->v[8 + k] = rest[k];
            func_001204B0(q->text, (const char *)(func_00390760(0x4C)), nm, rn);
        } else {
            q->kind = 0x15;
            q->v[0] = reg;
            q->v[2] = i;
            q->v[1] = 0;
            func_001204B0(q->text, (const char *)(func_00390760(0x4D)), nm, rn);
        }
    } else {
        r->v[0x1E] = 2;
        r->kind = 0x15;
        r->v[0] = 0x19;
        func_001204B0(r->text, (const char *)(func_00390760(0x4E)), rn);
    }
    func_003155C0(p, &reg, 1);
    return 0;
}

/* 0x0031B7A0, 0x98 bytes, matching. Command result: kind 0xC about force `target` (message 0x4F). */
int func_0031B7A0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int g = p->target, reg[28];

    r->kind = 0xC;
    r->v[0] = g;
    func_001204B0(r->text, (const char *)(func_00390760(0x4F)), func_002F8DB0(g));
    func_003155C0(p, reg, func_002FB320(g, reg));
    return 0;
}

extern int (*g_00414BD0[100])(CmdRecord *p);   /* the command results by command */

int func_00314000(int *p);
void func_003BA520(int c);
int func_0031C5C0(CmdRecord *p, int k);

/* 0x0031B840, 0x70 bytes, matching. Command result: kind 0xC (message 0x50). */
int func_0031B840(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    r->kind = 0xC;
    func_001204B0(r->text, (const char *)(func_00390760(0x50)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x0031B8B0, 0x190 bytes, matching. Command result: winning officer `target` over (kind 5, message 0x51,
 * 0x52 for the player), or failing (kind 0x15, message 0x53; it may flee). */
int func_0031B8B0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    u32 i = p->target;
    int at;

    if (func_00308F50(i, p->f) != 0) {
        r->kind = 5;
        r->v[0] = i;
        if (func_002FB2A0(p->f) != 0)
            func_001204B0(r->text, (const char *)(func_00390760(0x52)), func_002F2890(i));
        else
            func_001204B0(r->text, (const char *)(func_00390760(0x51)), func_002F2890(i));
        r->v[0x1E] = 1;
    } else {
        int esc = flees(i);

        r->kind = 0x15;
        r->v[1] = i;
        r->v[2] = esc;
        func_001204B0(r->text, (const char *)(func_00390760(0x53)), func_002F2890(i));
        r->v[0x1E] = 2;
    }
    at = func_002F5CC0(i);
    func_003155C0(p, &at, 1);
    return 0;
}

/* 0x0031BA40, 0x1F0 bytes, matching. Command result: setting force `target` against its tied force
 * (func_002FC0C0): by chance from their sizes (50% at least) when not already at odds; success
 * kind 0xC (message 0x54), failure kind 0x15 (message 0x55). */
int func_0031BA40(CmdRecord *p)
{
    char a[32], b[32];
    CmdResult *r = func_003155A0(p, 0);
    int g = p->target, h = func_002FC0C0(p->f, g), reg[28], pct;

    if (func_002FB500(g, h) != 0) {
        pct = func_0030CB00(0x33) + 0x1E;
    } else {
        int sa = func_002FB3B0(g), sb = func_002FB3B0(h);

        if (sb < sa) {
            pct = sb * 100 / sa / 2;
            pct = pct < 0x32 ? 0x32 : pct;
        } else {
            pct = sa * 100 / sb / 2;
            pct = pct < 0x32 ? 0x32 : pct;
        }
    }
    if (func_0030CB50(pct) != 0) {
        r->kind = 0xC;
        r->v[0] = g;
        r->v[1] = h;
        func_00120928(a, func_002F8DB0(g));
        func_00120928(b, func_002F8DB0(h));
        func_001204B0(r->text, (const char *)(func_00390760(0x54)), a, b);
        r->v[0x1E] = 1;
    } else {
        r->kind = 0x15;
        r->v[0] = g;
        func_001204B0(r->text, (const char *)(func_00390760(0x55)), func_002F8DB0(g));
        r->v[0x1E] = 2;
    }
    func_003155C0(p, reg, func_002FB320(g, reg));
    return 0;
}

/* 0x0031BC30, 0x70 bytes, matching. Command 99's result: kind 0xC (message 0x5B). */
int func_0031BC30(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int reg[28];

    r->kind = 0xC;
    func_001204B0(r->text, (const char *)(func_00390760(0x5B)));
    func_003155C0(p, reg, func_002FB320(p->f, reg));
    return 0;
}

/* 0x0031BCA0, 0xF0 bytes, matching. The free commands' result: kind 0xC, message 0x5A (0x3B-0x59) or 0x132
 * (0x5A-0x62, 0x65) with the times used. */
void func_0031BCA0(CmdRecord *p)
{
    CmdResult *r = func_003155A0(p, 0);
    int home = func_002FB2D0(p->f), m = 0x5A, v = func_00328570(), c = p->cmd, ok;

    ok = c >= 0x5A;
    if (ok)
        ok = c < 99;
    if (!ok)
        ok = c == 0x65;
    if (ok) {
        m = 0x132;
        v = func_00328970();
    }
    r->kind = 0xC;
    func_001204B0(r->text, (const char *)(func_00390760(m)), func_00372250(p->cmd), func_0030CB80(v + 1));
    home = func_002FB2D0(p->f);
    func_003155C0(p, &home, 1);
}

/* 0x0031BD90, 0x1D8 bytes, matching. Runs command record `p`: pays a tenth of its cost (the
 * player's always, the computer's only below difficulty 2), builds its results (with the
 * command's own random seed) and applies them (the player's through the result screen, then
 * func_003BA520). */
int func_0031BD90(CmdRecord *p, int a)
{
    int r = 0, ok;
    u32 seed = g_7000015C;
    int c = p->cmd;

    if (!in_100(c))
        return 0;
    if (func_002FB2A0(p->f) != 0 || (int)func_00327C40() < 2)
        func_002F9130(p->f, func_00314000((int *)p) / 10);
    g_7000015C = func_003276A0() | 1;
    if (in_span(c, 0x3B, 0x5A))
        goto other;
    ok = in_span(c, 0x5A, 0x63);
    if (!ok)
        ok = c == 0x65;
    if (ok)
other:
        func_0031BCA0(p);
    else if (in_span(c, 0x63, 0x64))
        func_0031BC30(p);
    else
        r = g_00414BD0[p->cmd](p);
    if (r == 0) {
        if (func_002FB2A0(p->f) != 0) {
            r = func_0038C6B0(PS2_ADDR(p));
            func_003BA520(c);
        } else
            r = func_0031C5C0(p, a);
    }
    g_7000015C = seed | 1;
    return r;
}

/* 0x0031BF70, 0x130 bytes, matching. An officer without a role, away from force `f`, moves to one
 * of its region's neighbours owned by `f` (when there is one); its service date is then set. */
void func_0031BF70(u32 i, int f)
{
    int l[8];
    int reg;
    int x;
    int k;
    int n;

    if (func_002F2840(i) == 0)
        return;
    if (func_002F3DC0(i) != 0)
        return;
    reg = func_002F5CC0(i);
    if (f == func_0030AFF0(reg))
        return;
    n = 0;
    for (k = 0; k < 6; k++) {
        x = func_0030AD20(reg, k);
        if (is_force(x) && f == func_0030AFF0(x))
            l[n++] = x;
    }
    if (n == 0)
        return;
    func_002F5BE0(i, l[func_0030CB00(n)]);
    func_002F32F0(i, func_00327C70());
}

/* 0x0031C0A0, 0x370 bytes, matching. Places officers `l` (`n`) in force `f`'s regions (at random) where
 * their role has room (three per role), else in another role, else they are set free. */
void func_0031C0A0(int f, u32 *l, int n)
{
    int reg[28];
    u32 o[8];
    int nrole;
    int i;
    int role;
    int j;
    int k;
    int nr;
    int done;

    for (k = 0; k < n; k++)
        o[k] = l[k];
    nr = func_002FB320(f, reg);
    for (k = 0; k < n; k++) {
        i = o[k];
        if (is_officer(i)) {
            func_0030C920(reg, nr);
            role = func_002F3DC0(i);
            done = 0;
            for (j = 0; j < nr; j++) {
                if (role == 1) {
                    if (func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, reg[j], 0, 0, 0) < 3) {
                        func_002F5BE0(i, reg[j]);
                        done = 1;
                        break;
                    }
                } else if (func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, reg[j], 0, 1, 0) < 3) {
                    func_002F5BE0(i, reg[j]);
                    done = 1;
                    break;
                }
            }
            if (done)
                continue;
            for (j = 0; j < nr; j++) {
                if (role != 1 && func_002F3F20(i) != 0)
                    continue;
                nrole = role == 1 ? 2 : 1;
                role = nrole;
                if (nrole == 1) {
                    if (func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, reg[j], 0, 0, 0) < 3) {
                        func_002F3CF0(i, nrole);
                        func_002F5BE0(i, reg[j]);
                        done = 1;
                        break;
                    }
                } else if (func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, reg[j], 0, 1, 0) < 3) {
                    func_002F3CF0(i, nrole);
                    func_002F5BE0(i, reg[j]);
                    done = 1;
                    break;
                }
            }
            if (!done)
                func_002F7410(i);
        }
    }
}

/* 0x0031C410, 0x108 bytes, matching. Region `r` is hit (by a battle?): two troops lost, its officers lose
 * 10% (30% when `heavy`) to 30% (50%) of their soldiers. */
void func_0031C410(int r, int heavy)
{
    int t = func_0030B090(r), n, k;
    u32 *o;
    int cut;

    if (t != 0)
        func_0030B030(r, t - 2 < 0 ? 0 : t - 2);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, r, 0, 1, 0);
    o = func_002F7B10();
    cut = 10;
    if (heavy != 0)
        cut = 0x1E;
    for (k = 0; k < n; k++, o++) {
        int m = (100 - func_0030CB00(0x15)) - cut;
        int v = func_002F3770(*o);

        func_002F3660(*o, v * m / 100);
        func_002F4B70(*o, -1);
    }
}

/* 0x0031C520, 0x94 bytes, matching. A value grade `g` (2 or 3) reached in value `k`: the weapons of that
 * grade and group are unlocked. */
void func_0031C520(int g, int k)
{
    int w;

    if ((u32)(g - 2) >= 2)
        return;
    for (w = 0; w < 0x79; w++) {
        if (g - 1 == func_002F57F0(w) && k == func_0030AB20(w))
            *func_00328B30(w) = w;
    }
}

void func_0030E390(int kind, int a, int b, int c, int *l, int n);

/* For each officer of force `f` (`all`: func_002F7D90's last flag). */
#define EACH_OFFICER(f, all, o, n, k)                                                    \
    for (n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, all, 0),         \
         o = func_002F7B10(), k = 0; k < n; k++, o++)

/* What applying a result gives: APPLY_NONE, or func_00309C30's answer. */
typedef enum { APPLY_NONE, APPLY_SOME } ApplyResult;

/* The kind of the talks shown for the tie `v` (4: 0). */
static inline ApplyResult talks_kind(int v)
{
    if (v == 4)
        return APPLY_NONE;
    return APPLY_SOME;
}

static inline int valid_officer(int o)
{
    int ok = o >= 0;

    if (ok)
        ok = o < 0x19F;
    return ok;
}

/* 0x0031C5C0, 0x10B8 bytes, matching. Applies result `k` of command record `p` for the computer (by the
 * result's kind: gold, values, officers joining, ties, submissions, captures and rebellions,
 * experience, soldiers, troops, the command's own effects (kind 0xC), duels and training
 * (kinds 0xF / 0x10, shown to the player), policies, events...). */
int func_0031C5C0(CmdRecord *p, int k)
{
    ApplyResult ret = 0;
    int c = p->cmd;
    int f = p->f;
    int player = func_002FB2A0(f);
    CmdResult *r = &p->res[k];
    int *v = r->v;
    int n;
    int j;
    u32 *o;
    int reg[28];
    int list[6];

    switch (r->kind) {
    case 0:
        func_002F90D0(f, v[0] / 10);
        if (player != 0 && c == 7)
            func_00327EA0(-1);
        break;
    case 1:
        for (j = 0; j < 3; j++) {
            int old = func_002F9480(f, j);
            int now;

            func_002F9410(f, j, v[j]);
            now = func_002F9480(f, j);
            if (player != 0 && old < now)
                func_0031C520(now, j);
        }
        break;
    case 2:
        if (valid_officer(v[0]))
            ret = func_00309C30(v[0], f, 0x19);
        switch (c) {
        case 0x21:
            for (j = 0; j < 4; j++) {
                if (!valid_officer(v[1 + j]))
                    break;
                func_0031BF70(v[1 + j], f);
            }
            break;
        }
        break;
    case 3: {
        int g = v[0];

        if (func_002FB2A0(f) == 0 && func_002FB2A0(g) != 0) {
            func_0030E390(6, f, talks_kind(v[1]), -1, 0, 0);
        } else if (valid_force(g) && v[2] != 0)
            func_002FAEA0(f, g, v[1], 1);
        break;
    }
    case 4: {
        int g = v[0];

        if (func_002FB2A0(f) == 0 && func_002FB2A0(g) != 0) {
            func_0030E390(7, f, -1, -1, 0, 0);
        } else if (ret == 0 && valid_force(g) && v[1] != 0) {
            if (v[2] != 0) {
                func_0030A470(f, g);
            } else {
                func_002FAFC0(g);
                func_002FAEA0(f, g, 0, 3);
            }
        }
        break;
    }
    case 5:
        switch (c) {
        case 0x34:
            if (valid_officer(v[0]))
                func_002F91C0(f, v[0]);
            break;
        case 0x35:
            if (valid_force(v[0])) {
                int g;

                func_0031C410(v[0], v[3]);
                g = func_0030AFF0(v[0]);
                if (func_002FB2A0(f) == 0 && func_002FB2A0(g) != 0)
                    func_0030E390(0x14, v[0], v[3], -1, 0, 0);
            }
            break;
        case 0x39: {
            int g = func_002F4080(v[0]);

            if (func_002FB2A0(f) == 0 && func_002FB2A0(g) != 0)
                func_0030E390(0x15, v[0], func_002F5CC0(v[0]), -1, 0, 0);
            func_00309F90(v[0]);
            break;
        }
        }
        break;
    case 6: {
        int g = func_0030AFF0(v[0]);

        if (func_002FB2A0(f) == 0 && func_002FB2A0(g) != 0 && func_003155A0(p, 1)->kind == 7
            && func_003155A0(p, 1)->v[1] != 0) {
            func_002F4080(func_003155A0(p, 1)->v[2]);
            n = 0;
            for (j = 0; j < 5; j++) {
                int i = func_003155A0(p, 1)->v[3 + j];

                if (!is_officer(i))
                    break;
                list[n] = i;
                n++;
            }
            func_0030E390(0x16, func_003155A0(p, 1)->v[2], func_003155A0(p, 1)->v[0], -1, list, n);
        }
        break;
    }
    case 7:
        if (valid_force(v[0]) && v[1] != 0) {
            int g = func_002F4080(v[2]);

            n = 0;
            for (j = 0; j < 5; j++) {
                int i = v[3 + j];

                if (!is_officer(i))
                    break;
                list[n] = i;
                n++;
            }
            func_0030A870(1, v[2], v[0], (u32 *)list, n, 1);
            n = 0;
            for (j = 0; j < 5; j++) {
                int i = v[8 + j];

                if (!is_officer(i))
                    break;
                list[n] = i;
                n++;
            }
            if (n != 0)
                func_0031C0A0(g, (u32 *)list, n);
        }
        break;
    case 8:
        func_002F3550(v[0], v[1]);
        if (player != 0)
            func_002F4760(v[0], 15);
        break;
    case 10:
        func_002F37E0(v[0], v[1]);
        if (player != 0)
            func_002F4760(v[0], 10);
        break;
    case 11:
        func_0030B0D0(v[0], v[1]);
        break;
    case 13:
        func_0030AE40(v[0], v[1]);
        break;
    case 17:
        if (v[1] != -1)
            func_002F94C0(v[0], v[1]);
        break;
    case 18:
        func_002FA800(f, 1);
        func_00327EA0(v[14]);
        EACH_OFFICER(f, 1, o, n, j) {
            func_002F4AE0(*o, func_002F4A70(*o) + 1);
            func_002F46D0(*o, func_002F4660(*o) + 15);
        }
        break;
    case 12:
        switch (c) {
        case 0x06:
            if (player != 0)
                func_00327EA0(v[14]);
            func_002FA800(f, 1);
            break;
        case 0x2D:
            func_002FA500(f, v[0]);
            break;
        case 0x2F: {
            int g = v[0];

            if (func_002FB2A0(f) == 0 && func_002FB2A0(g) != 0) {
                func_0030E390(0x12, g, f, -1, 0, 0);
                func_002FAF30(f, v[0]);
            } else {
                func_002FAF30(f, v[0]);
                if (player != 0)
                    func_00327EA0(-1);
            }
            break;
        }
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
            EACH_OFFICER(f, 1, o, n, j)
                func_002F37E0(*o, v[1]);
            break;
        case 0x10:
            n = func_002FB320(f, reg);
            for (j = 0; j < n; j++)
                func_0030B0D0(reg[j], 1);
            break;
        case 0x05:
            n = func_002FB320(f, reg);
            for (j = 0; j < n; j++)
                func_0030AE40(reg[j], v[1]);
            break;
        case 0x37: {
            int g = v[0];

            func_002FA610(f, g);
            if (func_002FB2A0(g) == 0)
                func_002FA720(g, 1);
            break;
        }
        case 0x38:
            func_002FA720(f, 1);
            break;
        case 0x1B:
            if (player != 0)
                func_00327EA0(v[14]);
            func_002FA800(f, 1);
            EACH_OFFICER(f, 1, o, n, j) {
                func_002F3660(*o, func_002F3770(*o) * 8 / 10);
                if (player != 0)
                    func_002F4760(*o, 10);
            }
            break;
        case 0x1C:
            if (player != 0)
                func_00327EA0(-1);
            EACH_OFFICER(f, 1, o, n, j) {
                func_002F3660(*o, func_002F38F0(*o));
                if (player != 0)
                    func_002F4B70(*o, -1);
            }
            break;
        case 0x09:
            func_00327EA0(-1);
            EACH_OFFICER(f, 1, o, n, j)
                func_002F4AE0(*o, func_002F4A70(*o) - 1);
            n = func_002FB320(f, reg);
            for (j = 0; j < n; j++) {
                int w = func_0030AD80(reg[j]) * 8 / 10;

                func_0030ADC0(reg[j], w < 10 ? 10 : w);
                func_0030B0D0(reg[j], 1);
            }
            break;
        case 0x3A:
            func_002FAF30(v[0], v[1]);
            break;
        case 0x63:
            if (player != 0) {
                int e = func_00327E90();

                func_00327EA0(e < 0 ? 1 : -(e > 0));
                n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 0, 0);
                o = func_002F7B10();
                for (j = 0; j < n; j++) {
                    if (func_002F45A0(o[j]) == 0 && func_002F4450(o[j]) == 0) {
                        func_002F4760(o[j], 20);
                        func_002F4B70(o[j], 1);
                    }
                }
            }
            break;
        case 0x27:
            break;
        }
        break;
    case 20:
        func_002F4760(v[0], 10);
        func_0029FD50(v[0]);
        break;
    case 15:
        if (player != 0) {
            func_002F4760(v[0], 10);
            func_002F4760(v[1], 10);
            switch (c) {
            case 0x24:
                func_003297E0(func_003297D0() + 2);
                break;
            case 0x25:
                func_00329820(func_00329810() + 2);
                break;
            case 0x26:
                func_003297A0(func_00329790() + 2);
                break;
            case 0x27:
                func_003297E0(func_003297D0() + 2);
                func_00329820(func_00329810() + 2);
                func_003297A0(func_00329790() + 2);
                break;
            }
            list[0] = v[2];
            list[4] = v[2];
            list[5] = v[3];
            func_0030E390(0x11, c, v[29], -1, list, 6);
        }
        break;
    case 16:
        if (player != 0) {
            func_002F4760(v[6], 10);
            func_002F4760(v[7], 10);
            func_002F4760(v[8], 10);
            func_002F4760(v[9], 10);
            func_002F4760(v[10], 10);
            func_002F4760(v[11], 10);
            func_002F4760(v[12], 10);
            func_002F4760(v[13], 10);
            func_002F4760(v[21], 10);
            switch (c) {
            case 0x28:
                func_003297E0(func_003297D0() + 10);
                break;
            case 0x29:
                func_00329820(func_00329810() + 10);
                break;
            case 0x2A:
                func_003297A0(func_00329790() + 10);
                break;
            }
            list[0] = v[15];
            list[1] = v[16];
            list[2] = v[17];
            list[3] = v[18];
            list[4] = v[21];
            list[5] = v[28];
            func_0030E390(0x11, c, v[29], -1, list, 6);
        }
        break;
    case 21:
        switch (c) {
        case 0x34:
            func_002F4B70(v[1], v[2]);
            break;
        case 0x35:
            if (valid_officer(v[1]))
                func_002F4B70(v[1], v[2]);
            break;
        case 0x39:
            func_002F4B70(v[1], v[2]);
            break;
        case 0x30:
            func_003281F0(1);
            func_003BACA0();
            break;
        case 0x36:
            if (valid_officer(v[2])) {
                int g = func_002F4080(v[2]);

                if (func_002FB2A0(f) != 0 || func_002FB2A0(g) == 0)
                    func_002F7410(v[2]);
            }
            break;
        }
        break;
    }
    return ret;
}

/* The command menu's page state (FC2C0 block +0x694). */
typedef struct {
    int grid[12][10];        /* +0x000 commands by group (100 = none) */
    int count[12];           /* +0x1E0 */
    int group;               /* +0x210 */
    int index;               /* +0x214 */
    int unknown_218;         /* +0x218 */
    int unknown_21C;         /* +0x21C */
    int unknown_220;         /* +0x220 */
    int unknown_224;         /* +0x224 */
    int unknown_228;         /* +0x228 */
    int unknown_22C;
    SW2E_PFIELD(CmdRecord *) rec; /* +0x230 */
} CmdMenu;

extern CmdRecord g_007B5270;
extern u8 g_007B5A50[];

void func_00388710(void);
void func_00388200(int a, int b);
void func_003890B0(int a);

#define CMD_MENU() ((CmdMenu *)PS2_PTR(func_002FC2C0()[0x1A5]))

/* 0x0031D680, 0xC bytes, matching. The command record being built. */
CmdRecord *func_0031D680(void)
{
    return &g_007B5270;
}

/* 0x0031D690, 0x28 bytes, matching. The command under the menu's cursor. */
int func_0031D690(CmdMenu *m)
{
    return m->grid[m->group][m->index];
}

/* 0x0031D6C0, 0xC bytes, matching. */
u8 *func_0031D6C0(void)
{
    return g_007B5A50;
}

/* Whether command `c` is a free one (0x5A-0x62, 0x65) or none (100). */
static inline int free_cmd_or_65(int c)
{
    return (c > 0x59 && c < 99) || c == 0x65;
}

#define FREE_OR_NONE(c) (free_cmd_or_65(c) || (c) == 100)

/* 0x0031D6D0, 0x160 bytes, matching. Sorts the free commands of `l` (`n`) by their rank. */
void func_0031D6D0(int *l, int n)
{
    int s;
    int k;
    int j;
    int *q;
    int r;

    for (k = 0; k < n; k++) {
        if (FREE_OR_NONE(l[k])) {
            r = func_003287B0(l[k]);
            j = k + 1;
            if (j < n) {
                q = &l[j];
                do {
                    if (FREE_OR_NONE(*q)) {
                        s = func_003287B0(*q);
                        if (s < r) {
                            l[k] = func_00328800(s);
                            l[j] = func_00328800(r);
                            k--;
                            break;
                        }
                    }
                    j++;
                    q++;
                } while (j < n);
            }
        }
    }
}

/* 0x0031D830, 0x25C bytes, matching. Fills the command menu with the commands available, by group (the
 * free ones sorted), and gets the command record ready. */
void func_0031D830(CmdMenu *m)
{
    int l[100], n, k, j;

    m->group = 0;
    m->index = 0;
    m->unknown_218 = -1;
    m->unknown_21C = -1;
    m->unknown_220 = 0;
    m->unknown_228 = -1;
    m->unknown_224 = 0;
    func_0011ED38(m->count, 0, 0x30);
    n = func_00314960(l);
    for (k = 0; k < n; k++) {
        int g = func_00313CB0(l[k]);

        m->grid[g][m->count[g]] = l[k];
        m->count[g]++;
        func_003280F0(l[k], 1);
    }
    if (m->count[11] != 0)
        func_0031D6D0(m->grid[11], m->count[11]);
    for (k = 0; k < 12; k++) {
        for (j = m->count[k]; j < 10; j++)
            m->grid[k][j] = 100;
    }
    SW2E_PSET(m->rec, func_0031D680());
    func_00315510(SW2E_PGET(CmdRecord *, m->rec), func_00327D50());
}

/* 0x0031DA90, 0x1C bytes, matching. */
void func_0031DA90(void)
{
    func_00388710();
}

/* 0x0031DAB0, 0x98 bytes, matching. Opens menu page 1: the seven first groups (those with commands). */
void func_0031DAB0(void)
{
    CmdMenu *m = CMD_MENU();
    int g = m->group, on[8], k;

    func_0031D830(m);
    func_00388200(1, g);
    for (k = 0; k < 7; k++)
        on[k] = 1;
    for (k = 0; k < 7; k++) {
        if (m->count[k] == 0)
            on[k] = 0;
    }
    func_003882C0(on);
}

/* 0x0031DB50, 0x90 bytes, matching. Opens menu page 2: groups 7-10. */
void func_0031DB50(void)
{
    CmdMenu *m = CMD_MENU();
    int g = m->group, on[4], k;

    func_0031D830(m);
    func_00388200(2, g);
    for (k = 0; k < 4; k++)
        on[k] = 1;
    for (k = 0; k < 4; k++) {
        if (m->count[7 + k] == 0)
            on[k] = 0;
    }
    func_003882C0(on);
}

/* 0x0031DBE0, 0x118 bytes, matching. Opens menu page 4 (nine entries, some only when their data exist,
 * entry 8 while a force has func_002FB100, entry 4 with a free stable slot). */
void func_0031DBE0(void)
{
    int on[9], k;

    func_00388200(4, 0);
    for (k = 0; k < 9; k++)
        on[k] = 1;
    if (func_0039BDC0() == 0)
        on[5] = 0;
    if (func_0039BEE0() == 0)
        on[6] = 0;
    if (func_0039BF50() == 0)
        on[7] = 0;
    on[8] = 0;
    for (k = 0; k < 0x19; k++) {
        int ok = 0;

        if (k < 0)
            ;
        else if (k < func_0030AB90())
            ok = 1;
        if (ok && func_002F8CB0(k) != 0 && func_002FB100(k) != 0)
            on[8] = 1;
    }
    if (func_001A0700() == 0)
        on[4] = 0;
    func_003882C0(on);
}

/* 0x0031DD00, 0x6C bytes, matching. The help message of main menu entry `k`. */
int func_0031DD00(int k)
{
    int v = -1;

    switch (k) {
    case 0: v = 6; break;
    case 1: v = 7; break;
    case 2: v = 8; break;
    case 3: v = 0x12; break;
    case 4: v = 0x2B; break;
    case 5: v = 9; break;
    case 6: v = 10; break;
    case 7: v = 0xB; break;
    }
    return v;
}

/* 0x0031DD70, 0x3C bytes, matching. */
static int func_0031DD70(int k)
{
    int v = -1;

    switch (k) {
    case 0: v = 0x15A; break;
    case 1: v = 0x15A; break;
    case 2: case 3: case 4: case 5: case 6: case 7: break;
    }
    return v;
}

/* 0x0031DDB0, 0x190 bytes, matching. The turn's main menu: the chosen entry opens its page (with its own
 * random seed); 5. */
int func_0031DDB0(void)
{
    int *st = func_002FC2C0();
    CmdMenu *m = (CmdMenu *)PS2_PTR(st[0x1A5]);
    int sel;

    func_003A90D0(0);
    func_003A9010(0);
    func_0039F9F0(1);
    func_003890B0(1);
    sel = func_00389050();
    func_003890B0(0);
    if (sel == 1) {
        func_00327690(func_00327C70() * 0x37 + 0x1E240 + func_003280E0() * 0x42);
        sel = func_00389090();
        st[1] = sel;
        st[0] = sel + 1;
        func_00376100(4, func_0031DD00(st[1]), func_0031DD70(st[1]));
        if (st[1] == 2)
            func_0031DAB0();
        else if (st[1] == 3)
            func_0031DB50();
        else if (st[1] == 4)
            func_0031D830(m);
        else if (st[1] == 6)
            func_0031DBE0();
        if ((u32)(st[1] - 5) < 4)
            func_003A90D0(0);
        else
            func_003A90D0(1);
        func_0039F9F0(0);
    }
    return 5;
}

/* 0x0031DF40, 0x50 bytes, matching. Sets the menu's +0x220 value (7 reads the player's regions first). */
void func_0031DF40(int k)
{
    int reg[28];

    if (k == 7)
        func_002FB320(func_00327D50(), reg);
    CMD_MENU()->unknown_220 = k;
}

/* A list window (0x007B5900). */
typedef struct {
    u8 unknown_000[0x120];
    int flag[8];             /* +0x120 */
    int count;               /* +0x140 */
    int sel;                 /* +0x144 */
} ListWindow;

extern ListWindow g_007B5900;
#ifdef SW2E_PC
extern ps2ptr g_0043C578_a;
#define g_0043C578 ((const char *)PS2_PTR(g_0043C578_a))
#define g_0043C578_SET(v) (g_0043C578_a = PS2_ADDR(v))
#else
extern const char *g_0043C578[];
#define g_0043C578 (g_0043C578[0])
#define g_0043C578_a (*(ps2ptr *)&g_0043C578)
#define g_0043C578_SET(v) (g_0043C578 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C730_a;
#define g_0043C730 ((const char *)PS2_PTR(g_0043C730_a))
#define g_0043C730_SET(v) (g_0043C730_a = PS2_ADDR(v))
#else
extern const char *g_0043C730[];
#define g_0043C730 (g_0043C730[0])
#define g_0043C730_a (*(ps2ptr *)&g_0043C730)
#define g_0043C730_SET(v) (g_0043C730 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C560_a;
#define g_0043C560 ((const char *)PS2_PTR(g_0043C560_a))
#define g_0043C560_SET(v) (g_0043C560_a = PS2_ADDR(v))
#else
extern const char *g_0043C560[];
#define g_0043C560 (g_0043C560[0])
#define g_0043C560_a (*(ps2ptr *)&g_0043C560)
#define g_0043C560_SET(v) (g_0043C560 = (v))
#endif

void *func_0030D800(void);
void *func_0030D810(void);

/* 0x0031DF90, 0x50 bytes, matching. Draws the main menu (window 5 closed). */
void func_0031DF90(void)
{
    func_00388710();
    if (func_003DC2D0(5) == 0)
        func_0037EB40(func_0030D7D0(), func_003890A0(), -1);
}

/* 0x0031DFE0, 0x890 bytes, matching. Why force `f` may not give command `c`: the help message (0x42-0x5E,
 * 0x5E when it cannot pay, 0x5D for a used free command), or -1 when it may. */
int func_0031DFE0(int c, int f)
{
    int msg = -1;
    int cost;
    int money;
    enum { FORCE_FIRST } g;
    int a, b, t;

    func_002FB2A0(f);
    cost = func_00313DB0(c, f);
    money = func_002F9190(f);
    if (cost != -1 && cost > money) {
        msg = 0x5E;
    } else if (is_free_command(c) && FREE_COMMANDS_FULL(c) != 0) {
        msg = 0x5D;
    } else {
        switch (c) {
        case 0x02:
            if (func_002FBDC0(f) == 0)
                msg = 0x42;
            break;
        case 0x03:
        case 0x04:
        case 0x05:
            if (func_002FC000(f) == 0)
                msg = 0x43;
            break;
        case 0x0A:
            if ((int)func_002F9390(f, 0) >= 400)
                msg = 0x44;
            break;
        case 0x0B:
            if ((int)func_002F9390(f, 1) >= 400)
                msg = 0x45;
            break;
        case 0x0C:
            if ((int)func_002F9390(f, 2) >= 400)
                msg = 0x46;
            break;
        case 0x0D:
            if ((int)func_002F9390(f, 0) >= 400 && (int)func_002F9390(f, 1) >= 400 && (int)func_002F9390(f, 2) >= 400)
                msg = 0x47;
            break;
        case 0x11:
            if (func_002FBE40(f) == 0)
                msg = -1;
            if (func_001A06D0() == 0)
                msg = 0x49;
            break;
        case 0x12:
            if (func_001A0700() == 0)
                msg = 0x4A;
            break;
        case 0x1F:
            a = func_002F7D90(0, (int (*)(u32, int, int))func_002F8630, f, 0, 0, 0);
            func_0030B540(func_002FB2D0(f));
            b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8480, 0, 0, 1, 0);
            func_0030B330();
            if (a == 0 && b == 0)
                msg = 0x4B;
            break;
        case 0x20:
            a = func_002F7D90(0, (int (*)(u32, int, int))func_002F85E0, 0, 0, 0, 0);
            b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8430, f, 0, 1, 0);
            if (a == 0 && b == 0)
                msg = 0x4B;
            break;
        case 0x22:
            a = func_002F7D90(0, (int (*)(u32, int, int))func_002F8630, f, 0, 0, 0);
            b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8430, f, 0, 1, 0);
            if (a == 0 && b == 0)
                msg = 0x4B;
            break;
        case 0x2D:
        case 0x2F:
            if (func_002FB100(f) == 0)
                msg = 0x51;
            break;
        case 0x30:
            if (func_002FBDE0(f) == 0)
                msg = 0x53;
            break;
        case 0x31:
            if (func_002FBE00(f) == 0)
                msg = 0x54;
            break;
        case 0x32:
            if (func_002FBC90(f, 7) == 0)
                msg = 0x55;
            break;
        case 0x33:
            if (func_002FBC90(f, 8) == 0)
                msg = 0x56;
            break;
        case 0x34:
        case 0x39:
            if (func_0030C020(func_002FB2D0(f)) == 0)
                msg = 0x57;
            func_0030B330();
            break;
        case 0x36:
            if (func_0030BEE0(func_002FB2D0(f)) == 0)
                msg = 0x59;
            func_0030B330();
            break;
        case 0x37:
            if (func_0030BDB0(func_002FB2D0(f)) == 0)
                msg = 0x5A;
            func_0030B330();
            break;
        case 0x38:
            if (func_002FA790(f) != 0)
                msg = 0x5B;
            break;
        case 0x3A:
            for (g = 0; g < 0x19; g++) {
                if (func_002F8CB0(g) != 0 && f != g && func_002FC0C0(f, g) != 0x19)
                    break;
            }
            if (!valid_force(g))
                msg = 0x5C;
            break;
        case 0x0E:
        case 0x0F:
        case 0x10:
            if (func_002FBA40(f) == 0)
                msg = 0x48;
            break;
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
            if (func_002FABC0(f) < 100)
                msg = 0x4D;
            if (func_002FB430(f) < 2)
                msg = 0x4C;
            break;
        case 0x28:
        case 0x29:
        case 0x2A:
            if (func_002FABC0(f) < 300)
                msg = 0x4D;
            if (func_002FB430(f) < 8)
                msg = 0x4E;
            break;
        case 0x2B:
        case 0x2C:
            if (func_002FB120(f) != 0)
                msg = 0x4F;
            for (g = 0; g < 0x19; g++) {
                if (func_002F8CB0(g) != 0 && f != g && func_002FB120(g) == 0)
                    break;
            }
            if (!valid_force(g))
                msg = 0x50;
            break;
        case 0x2E:
            if (func_002FB120(f) != 0)
                msg = 0x5F;
            for (g = 0; g < 0x19; g++) {
                if (func_002F8CB0(g) != 0 && f != g && func_002FB220(g) == 0) {
                    t = func_002FB1A0(g);
                    if (t == f || t >= 0x19)
                        break;
                }
            }
            if (!valid_force(g))
                msg = 0x52;
            break;
        case 0x35:
            for (g = 0; g < 0x19; g++) {
                if (func_002F8CB0(g) != 0 && f != g)
                    break;
            }
            if (!valid_force(g))
                msg = 0x58;
            break;
        }
    }
    return msg;
}

#pragma push
#pragma opt_propagation off
/* 0x0031E870, 0x124 bytes, matching. Draws the command page: the list (cursor on `index`), the command's
 * picture (greyed when not allowed), its cost and the reason it is not allowed. */
void func_0031E870(void)
{
    CmdMenu *m = CMD_MENU();
    int why = func_0031DFE0(func_0031D690(m), func_00327D50()), cost;
    int grey = why <= -1;

    func_00388710();
    func_0037EB40(func_0030D7D0(), func_003890A0(), m->index);
    func_0037E9F0(PS2_ADDR(func_0030D7D0()), func_0031D690(m), 0x154, 0x68, 0x80, grey);
    cost = func_00313DB0(func_0031D690(m), func_00327D50());
    if (cost < 0)
        cost = 0;
    func_00383050(func_0030D7D0(), 0x141, 0x34, 0, 1, cost);
    if (why > -1)
        func_003838B0(PS2_ADDR(func_003725A0(why)), 1);
}
#pragma pop

/* 0x0031E9A0, 0x64 bytes, matching. Draws the list window (message 0x3C). */
void func_0031E9A0(void)
{
    func_003F0EC0(PS2_ADDR(func_0030D800()), PS2_ADDR(func_0030D810()), (unsigned char *)(&g_007B5900));
    func_003838B0(PS2_ADDR(func_003725A0(0x3C)), 1);
    func_001A7DC0(g_0043C578, 0x80, 1);
}

/* 0x0031EA10, 0x110 bytes, matching. Draws the command menu by its state. */
void func_0031EA10(void)
{
    CmdMenu *m = CMD_MENU();

    switch (m->unknown_220) {
    case 0:
        func_0031DF90();
        func_001A7DC0(g_0043C730, 0x80, 2);
        break;
    case 1:
        func_0031E870();
        if (m->count[m->unknown_218] == 1)
            func_001A7DC0(g_0043C560, 0x80, 2);
        else
            func_001A7DC0(g_0043C730, 0x80, 2);
        break;
    case 3:
        func_0032D3C0(PS2_ADDR(func_0030D7D0()));
        break;
    case 4:
        func_00373B60();
        break;
    case 5:
        func_00373B60();
        break;
    case 6:
        func_0031E9A0();
        break;
    }
}

/* 0x0031EB20, 0xA0 bytes, matching. The group menu: a group with commands opens its page (state 1);
 * Back returns to the turn menu. */
void func_0031EB20(void)
{
    int *st = func_002FC2C0(), r;
    CmdMenu *m = (CmdMenu *)PS2_PTR(st[0x1A5]);

    r = func_00389050();
    if (r == 1) {
        int g;

        func_003890C0(1);
        g = func_00389090();
        if (m->count[g] != 0) {
            m->index = 0;
            m->group = g;
            m->unknown_218 = g;
            m->unknown_21C = -1;
            func_0031DF40(1);
        }
    } else if (r == 0) {
        func_002FC560();
        st[0] = 0;
        m->group = 0;
    }
}

/* 0x0031EBC0, 0x9C bytes, matching. Whether the menu's +0x224 flags hold a single one of bits 0-2 (or
 * none, without bit 3). */
int func_0031EBC0(void)
{
    u32 v = CMD_MENU()->unknown_224;

    if (v & 1) {
        if ((v ^ 1) != 0)
            return 0;
    } else if (v & 2) {
        if ((v ^ 2) != 0)
            return 0;
    } else if (v & 4) {
        if ((v ^ 4) != 0)
            return 0;
    } else if (v & 8)
        return 0;
    return 1;
}

/* 0x0031EC60, 0x74 bytes, matching. Resets the list window (its count cut at its last flagged row). */
void func_0031EC60(void)
{
    ListWindow *w = &g_007B5900;
    int k;

    func_003F0A00((unsigned char *)(w));
    for (k = 0; k < g_007B5900.count; k++) {
        if (!w->flag[k])
            continue;
        w->count = k;
        break;
    }
    w->sel = 0;
}

#define KEEP(fn) ((int (*)(u32, int, int))(fn))

/* A value the original leaves unset for the commands that do not come here. */
#ifdef SW2E_PC
#define LATER = 0
#else
#define LATER
#endif

/* The kinds of the command menu's list windows (not constant-propagated as an int is). */
typedef enum { LIST_KIND_FIRST } ListKind;

/* 0x0031ECE0, 0x79C bytes, matching. Opens what the chosen command needs next, by the menu's target kind
 * (+0x224): 0 the region list (7); 6 / 8 officers (of the target region +0x228, or of the
 * force; window kinds 0xF / 5 / 10 / 0xE) or the regions to pick (state 5); 1 and 2 the region
 * windows for commands 0x2B-0x3A (state 4 / 5); 4 the officers a command may take (kinds 7-0xB,
 * 0x22 / 0x20 / 0x1F join two lists; 0x21 also keeps the first five in the record +0x7C);
 * 0x10 the list window (6). */
void func_0031ECE0(void)
{
    CmdMenu *m = CMD_MENU();
    int n LATER;
    CmdRecord *rec;
    int area LATER;
    u32 *list LATER;
    ListKind k;
    CmdResult *res;

    rec = SW2E_PGET(CmdRecord *, m->rec);
    res = &rec->res[0];
    k = 6;
    if (m->unknown_224 != 0) {
        if (m->unknown_224 == 6) {
            if (m->unknown_228 == -1) {
                switch (rec->cmd) {
                case 0x34:
                    func_0030C020(func_002FB2D0(rec->f));
                    area = 8;
                    k = 0xC;
                    break;
                case 0x39:
                    func_0030C020(func_002FB2D0(rec->f));
                    area = 8;
                    k = 0x12;
                    break;
                }
                func_00373970(k, area, func_00327C00());
                func_0031DF40(5);
            } else {
                switch (rec->cmd) {
                case 0x34:
                    k = 5;
                    n = func_002F7D90(0, KEEP(func_002F8070), m->unknown_228, 0, 1, 0);
                    list = func_002F7B10();
                    break;
                case 0x39:
                    k = 0xF;
                    n = func_002F7D90(0, KEEP(func_002F8070), m->unknown_228, 0, 1, 0);
                    list = func_002F7B10();
                    break;
                }
                func_0032D300(k, PS2_ADDR(list), n);
                func_0032E780();
                func_0031DF40(3);
            }
        } else if (m->unknown_224 == 8) {
            if (m->unknown_228 == -1) {
                ListKind kind = 10;

                n = func_002F7D90(0, KEEP(func_002F8160), rec->f, 0, 1, 0);
                list = func_002F7B10();
                func_0032D300(kind, PS2_ADDR(list), n);
                func_0032E780();
                func_0031DF40(3);
            } else {
                ListKind kind = 0xE;
                int count = func_002F7D90(0, KEEP(func_002F8200), rec->f, m->unknown_228, 1, 0);

                func_0032D300(kind, PS2_ADDR(func_002F7B10()), count);
                func_0032E780();
                func_0031DF40(3);
            }
        } else if (m->unknown_224 == 1) {
            area = 0;
            switch (rec->cmd) {
            case 0x2B:
            case 0x2C:
                k = 0x13;
                break;
            case 0x2D:
                area = 4;
                k = 0x14;
                break;
            case 0x2E:
                k = 0x15;
                break;
            case 0x2F:
                area = 4;
                k = 0x16;
                break;
            case 0x37:
                func_0030BDB0(func_002FB2D0(rec->f));
                area = 8;
                k = 0x17;
                break;
            case 0x30:
                k = 0x18;
                break;
            case 0x3A:
                k = 0x19;
                break;
            }
            func_00373970(k, area, func_00327C00());
            func_0031DF40(4);
        } else if (m->unknown_224 == 2) {
            int area = 0;

            switch (rec->cmd) {
            case 0x35:
                k = 0xD;
                break;
            case 0x36:
                func_0030BEE0(func_002FB2D0(rec->f));
                area = 8;
                k = 0xE;
                break;
            case 0x0E:
            case 0x0F:
                k = 0xF;
                break;
            case 0x03:
            case 0x04:
                k = 0x11;
                break;
            }
            func_00373970(k, area, func_00327C00());
            func_0031DF40(5);
        } else if (m->unknown_224 == 4) {
            int i;
            u32 *who;

            switch (rec->cmd) {
            case 0x1F:
                n = func_002F7D90(0, KEEP(func_002F8630), rec->f, 0, 0, 0);
                func_0030B540(func_002FB2D0(rec->f));
                n += func_002F7D90(n, KEEP(func_002F8480), 0, 0, 1, 0);
                func_0030B330();
                break;
            case 0x20:
                n = func_002F7D90(0, KEEP(func_002F85E0), 0, 0, 0, 0);
                n += func_002F7D90(n, KEEP(func_002F8430), rec->f, 0, 1, 0);
                break;
            case 0x21:
                k = 0xB;
                func_0030B440(func_002FB2D0(rec->f));
                n = func_002F7D90(0, KEEP(func_002F8570), 0, 0, 0, 0);
                func_0030B330();
                who = func_002F7B10();
                if (n != 0) {
                    func_002F7C40(who, n);
                    n = n < 5 ? n : 5;
                }
                for (i = 0; i < 5; i++)
                    res->v[i] = 0x19F;
                for (i = 0; i < n; i++)
                    res->v[i] = *who++;
                break;
            case 0x22:
                n = func_002F7D90(0, KEEP(func_002F8630), rec->f, 0, 0, 0);
                n += func_002F7D90(n, KEEP(func_002F8430), rec->f, 0, 1, 0);
                break;
            case 0x23:
            case 0x14:
            case 0x15:
            case 0x16:
                k = rec->cmd == 0x23 ? 8 : 7;
                n = func_002F7D90(0, KEEP(func_002F8160), rec->f, 0, 1, 0);
                break;
            case 0x31:
                k = 9;
                n = func_002F7D90(0, KEEP(func_002F8160), rec->f, 0, 1, 0);
                break;
            }
            func_0032D300(k, PS2_ADDR(func_002F7B10()), n);
            func_0032E780();
            func_0031DF40(3);
        } else if (m->unknown_224 == 0x10) {
            func_0031EC60();
            func_0031DF40(6);
        }
    } else {
        func_0031DF40(7);
    }
}

/* The notice's three gold values (at most 600,000); from its frame 0x30 on, the first two flow
 * into the third over 30 frames. */
static inline int gold_clamp(int v)
{
    return v > 600000 ? 600000 : v;
}

/* 0x0037DAD0, 0x2F4 bytes, matching. Draws the gold notice (picture bank `pic`): the player's force's
 * value (0x002F9060), a box at (0x88, 0x8C), then three rows (icon 7 of row 0x00417318[k],
 * the amount in size 16, a line before the total). */
void func_0037DAD0(void *pic)
{
    int k;
    int t;
    int d0;
    int c;
    char buf[16];
    Notice *n;
    int d1;
    int v[3];
    int y;
    n = func_0030E2C0();
    func_002F9060(func_00327D50());
    if (n->unknown_69C < 0x30) {
        v[0] = gold_clamp(n->a);
        v[1] = gold_clamp(n->b);
        v[2] = gold_clamp(n->c);
    } else {
        t = n->unknown_69C - 0x30;
        if (t > 0x1E)
            t = 0x1E;
        v[0] = gold_clamp(n->a);
        v[1] = gold_clamp(n->b);
        c = gold_clamp(n->c);
        d0 = v[0] * t / 0x1E;
        d1 = v[1] * t / 0x1E;
        v[0] -= d0;
        v[1] -= d1;
        v[2] = gold_clamp(c + (d0 + d1));
    }
    y = 0x8C;
    func_002C7310(0x88, y, 0, 0xF0, 0x5E, 0x80, 1);
    for (k = 0; k < 3; k++) {
        if (k == 2) {
            func_002CA490(0x98, y + 8 + k * 0x18, 0, 0xD0, 3, 0x80, 1);
            y += 4;
        }
        d0 = y + 8 + k * 0x18;
        func_001ABEA0((u8 *)pic, 7, 0xA8, d0, 0, 0x80, 0x16, 0,
                      ((int *)g_00417318)[k] * 0x18, 0x80, 0x16, 0x80, 1, 0);
        d1 = y + 0xD + k * 0x18;
        func_001204B0(buf, (const char *)g_00459500, v[k]);
        func_002C4F40(16.0f, buf, 0x108, d1, 1, 0, 6);
    }
}
