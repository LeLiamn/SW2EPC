/*
 * stage_tex.c - battle stage pieces between 0x001F44E0 and 0x001F556C: the stage's texture
 * sets (a file of TIM2 pairs per scenario, scratchpad 0x70000760 table of GS packets, lord
 * colour variants), the stage's frame set-up and the gate objects (0x70-byte stage objects
 * from scratchpad 0x700001D0, kind +0x68, owner +0x6B: 0x8F open, 0x90 shut). Original file
 * name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_STAGE_TEX_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define SPAD(off) ((u8 *)PS2_PTR(0x70000000) + (off))
#define SP32(off) (*(u32 *)SPAD(off))
#define SPP(off) PS2_LOADP(u8 *, SPAD(off))
#define SPP_SET(off, v) PS2_STOREP(u8 *, SPAD(off), v)
#define SP_PKT PS2_LOADP(u32 *, SPAD(0x158))
#define SP_PKT_SET(v) PS2_STOREP(u32 *, SPAD(0x158), v)
#define GAME_FLAGS (*(u32 *)(g_00669D60 + 0x200))

extern u8 g_00669D60[];
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* (small data) the camera */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_00732210_a;                   /* the stage's texture file */
#define g_00732210 ((u8 *)PS2_PTR(g_00732210_a))
#define g_00732210_SET(v) (g_00732210_a = PS2_ADDR(v))
#else
extern u8 *g_00732210[];
#define g_00732210 (g_00732210[0])
#define g_00732210_a (*(ps2ptr *)&g_00732210)
#define g_00732210_SET(v) (g_00732210 = (v))
#endif
#ifdef SW2E_PC
extern u32 g_00732214, g_00732218, g_0073221C;   /* GS memory cursors */
#else   /* reached with lui in the original (not small data) */
extern u32 g_00732214[], g_00732218[], g_0073221C[];
#define g_00732214 (g_00732214[0])
#define g_00732218 (g_00732218[0])
#define g_0073221C (g_0073221C[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA694_a;                   /* the scenario table's entries (100 bytes each) */
#define g_005BA694 ((u8 *)PS2_PTR(g_005BA694_a))
#define g_005BA694_SET(v) (g_005BA694_a = PS2_ADDR(v))
#else
extern u8 *g_005BA694[];
#define g_005BA694 (g_005BA694[0])
#define g_005BA694_a (*(ps2ptr *)&g_005BA694)
#define g_005BA694_SET(v) (g_005BA694 = (v))
#endif
extern u8 g_004298E8[];
extern float g_0045D468[1];               /* (small data) */

void func_001F4280(u8 *pos, u8 *cam);
#ifdef SW2E_PC
void func_001FD9A0(int zwrite);
#else   /* unprototyped: some original calls pass a1 too */
void func_001FD9A0();
#endif
void func_001FD5F0(int a);
void func_001FD7C0(void);
void func_001FD8F0(void);
void func_001FEE00(int a);
void func_002477B0(void);
void func_001FBED0(void);
void func_001FDB70(void);

/* 0x001F44E0, 0xA0 bytes, matching. Moves the view's focus to player 1 (or 2), and to the duel. */
extern u8 g_00574DE0[][0x630];           /* the units */

void func_001F44E0(int k)
{
    u8 *u, *b;

    if ((GAME_FLAGS & 0x100000) == 0 && k != 4) {
        u = (u8 *)PS2_PTR(func_001F2AF0());
        if (u != 0) {
            func_001F4280(u + 0x90, g_0045D2C0 + 0x1C0);
            b = g_00574DE0[0];
        } else {
            b = k == 3 ? g_00574DE0[1] : g_00574DE0[0];
        }
        func_001F4280(b + 0x90, g_0045D2C0 + 0x1C0);
    }
}

/* m4_mul that keeps its last operand in a register of its own */
#ifndef SW2E_PC
static inline void m4_mul_first(void *out, const void *a, const void *b)
{
    const void *q = b;

    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(q)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi q, q, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_first(out, a, b) m4_mul(out, a, b)
#endif

extern const float g_00429930[];         /* the draw passes' scroll speeds */
extern u8 g_0073C7A4[];                  /* an event scene runs */
extern u8 g_00732670[];                  /* map object banks (0x750 bytes each) */
extern u32 g_00412490[];                 /* map object draw handlers by kind */

extern u8 g_003FAF90[];                  /* the stage models' microcode chain */

#define TPK_AT() ((u8 *)PS2_PTR(SP32(0x158)))  /* (scratchpad) the packet pointer */

/* Puts a DMA cnt tag of `qwc` quadwords and the VIF words `v1`, `v2` into the packet. */
static inline void tpk_cnt(u32 qwc, u32 v1, u32 v2)
{
#ifndef SW2E_PC
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;

    w[0] = 0x10000000 | qwc;
    w[1] = 0;
    *c = w + 2;
    *(*c)++ = v1;
    *(*c)++ = v2;
#else
    u32 *w = (u32 *)TPK_AT();

    w[0] = 0x10000000 | qwc;
    w[1] = 0;
    w[2] = v1;
    w[3] = v2;
    SP32(0x158) = PS2_ADDR(w + 4);
#endif
}

/* Puts one quadword (`lo`, `hi`) into the packet. */
static inline void tpk_q(u64 lo, u64 hi)
{
#ifndef SW2E_PC
    u64 **c = (u64 **)0x70000158;
    u64 *q = *c;

    q[0] = lo;
    q[1] = hi;
    *c = q + 2;
#else
    u64 *q = (u64 *)TPK_AT();

    q[0] = lo;
    q[1] = hi;
    SP32(0x158) = PS2_ADDR(q + 2);
#endif
}

/* 0x001F48A0, 0xA0 bytes, matching. A GS packet setting TEX0 and CLAMP (`v`: TEX0, CLAMP). */
void func_001F48A0(u64 *v)
{
    tpk_cnt(3, 0x11000000, 0x50000003);
    tpk_q(0x1000000000008002ULL, 0xE);
    tpk_q(v[1], 0x14);
    tpk_q(v[0], 6);
}

/* 0x001F4940, 0x54 bytes, matching. Frees the stage's texture set. */
void func_001F4940(void)
{
    if (SPP(0x760) != 0) {
        func_00102EC0(SPP(0x760));
        SPP_SET(0x760, 0);
    }
    if (g_00732210 != 0) {
        func_00102EC0(g_00732210);
        g_00732210_SET(0);
    }
}

/* 0x001F4B10, 0x74 bytes, matching. Starts a texture set of `n` entries (file `f`). */
void func_001F4B10(u8 *f, int n)
{
    g_00732214 = 0x1920;
    g_0073221C = 0x3DD0;
    g_00732218 = 0x3ECC;
    SP32(0x768) = 0;
    if (n != 0) {
        g_00732210_SET(f);
        SP32(0x764) = n;
        SPP_SET(0x760, func_00102D30(n << 4));
    }
    func_00118850(SPP(0x760), SP32(0x764) << 4);
}

/* 0x001F4B90, 0x128 bytes, matching. Replaces the last two textures of set `f` by the two sides' lord
 * colours. */
void func_001F4B90(u8 *f)
{
    int c;
    int *pb;
    u32 j;
    int *pa;
    u8 *b;
    u8 *d;
    u8 *a;
    u8 *t;
    int e;

    if (func_0032E7B0() != 0)
        return;
    e = SP32(0x764) - 2;
    d = func_001026D0(1, 0xB2A, 0, 1, 0, 0, (const char *)(g_004298E8), 0xD7);
    t = f + e * 4;
    for (j = 0; j < 2; j++, t += 4) {
        c = j + func_0036D480(j) * 2;
        a = f + *(int *)(t + 4);
        a += *(int *)(a + 4);
        pa = (int *)(func_00106F10(a));
        b = d + *(int *)(d + c * 4 + 4);
        b += *(int *)(b + 4);
        pb = (int *)(func_00106F10(b));
        if (*pb == *pa)
            func_00118AC0((unsigned int *)(a), b, *pb + 0x10);
    }
    func_00102EC0(d);
}

/* Offset plus base, added as the original adds them (as integers). */
#ifdef SW2E_PC
#define OFF_ADD(off, p) ((u8 *)(p) + (off))
#else
#define OFF_ADD(off, p) ((u8 *)((int)(off) + (int)(p)))
#endif

/* 0x001F4CC0, 0xFC bytes, matching. Uploads texture set `f` (0: the stage's own). */
void func_001F4CC0(u8 *f)
{
    u8 *file;
    u8 *out;
    u32 k;
    int *e;
    u32 n;

    if (f != 0) {
        file = f;
        func_001F4B90(f);
    } else {
        func_001F4B10(0, 0);
        file = OFF_ADD(*(int *)(g_00732210 + 4), g_00732210);
    }
    for (k = 0; k < SP32(0x764); k++) {
        n = *(int *)(file + k * 4 + 4);
        out = k * 0x10 + SPP(0x760);
        e = (int *)OFF_ADD(n, file);
        func_001F49A0((u64 *)out, OFF_ADD(e[1], e), 0);
        if (e[0] == 2)
            func_001F49A0((u64 *)out, OFF_ADD(e[2], e), 1);
    }
}

extern int g_00669DB8[];                 /* battle mode */
extern int g_00669DC0[];                 /* stages (mode 2: five) */
extern int g_00669F98[];

/* The stage of the current battle: in mode 2 one of five by 0x00669F98 (the original inlines
 * this). */
static inline int cur_stage(void)
{
    if (g_00669DB8[0] == 2)
        return g_00669DC0[g_00669F98[0] % 5];
    return g_00669DC0[0];
}

/* 0x001F4DC0, 0x1F0 bytes, matching. Loads the scenario's stage textures. */
void func_001F4DC0(void)
{
    int h, k, mode, s, v = -1;
    u8 *d;

    if (func_0032E7B0() != 0)
        v = func_0032F090(func_0032F780());
    k = cur_stage();
    mode = g_00669DB8[0];
    if (mode == 2)
        k = 0x54;
    else if (mode == 3)
        k = 0x55;
    s = *(u16 *)(g_005BA694 + k * 100 + 2);
    if (v != -1)
        s = v;
    if (mode != 3) {
        h = func_00103000(0);
        if (v != -1)
            d = func_001026D0(1, s + 0xA8B, 0, 1, 0, 0, (const char *)(g_004298E8), 0x16E);
        else
            d = func_001026D0(1, s + 0xA70, 0, 1, 0, 0, (const char *)(g_004298E8), 0x171);
        func_00103000(h);
        func_001F4B10(0, *(int *)d);
        func_001F4CC0(d);
        h = func_00103000(0);
        func_00102EC0(d);
        func_00103000(h);
    } else {
        d = func_001026D0(1, s + 0xA70, 0, 1, 0, 0, (const char *)(g_004298E8), 0x182);
        func_001F4B10(d, *(int *)PS2_PTR(*(int *)(d + 4) + PS2_ADDR(d)));
    }
}

/* 0x001F50C0, 0x88 bytes, matching. The first object of list `l` of kind 0x18 (its +0x5A; 0xFF none). */
u8 func_001F50C0(int *l)
{
    int *p;

    for (p = l; p != 0; p = (int *)PS2_PTR(p[1])) {
        u8 *o = SPP(0x1D0) + p[0] * 0x70;
        u8 c = func_001FF100(*(u16 *)(o + 0x54), 7);

        if (c != 0 && c - 1 == 0x17)
            return o[0x5A];
    }
    return 0xFF;
}

static inline int fog_full(float f)
{
    int r = 1;

    if (f < 1.0f)
        r = 0;
    return r;
}

/* 0x001F5150, 0x108 bytes. The stage's frame set-up. */
void func_001F5150(void)
{
    u32 k = SP32(0x888);
    int a = 0;

    if ((!((0xC >> k & 1) ? 1 : 0)) != 0 && (!(fog_full(g_0045D468[SP32(0x88C)]) ? 1 : 0)) != 0)
        a = 1;
    func_003BF7E0();
    func_001F44E0(k);
    func_001185B0(SPAD(0x1E0), 0x50);
    SP32(0x768) = 0;
#ifdef SW2E_PC
    func_001FD9A0(1);
#else   /* the original passes `a` in a1 too */
    func_001FD9A0(1, a);
#endif
    func_001FD5F0(a);
    func_001FE540(a);
    func_001FD7C0();
    func_001FEE00(a);
    func_00196EA0();
    if ((0xD >> k & 1) == 0)
        func_002477B0();
    func_001FDB70();
}

/* 0x001F5260, 0x6C bytes, matching. */
void func_001F5260(void)
{
    SP32(0x768) = 0;
#ifdef SW2E_PC
    func_001FD9A0(0);
#else   /* the original passes 0 in a1 too */
    func_001FD9A0(0, 0);
#endif
    func_001FD5F0(1);
    func_001FD8F0();
    if ((0xD >> SP32(0x888) & 1) != 0)
        func_002477B0();
    func_001FBED0();
    func_001FDB70();
}

/* 0x001F52D0, 0x9C bytes, matching. Shuts the first open gate. */
int func_001F52D0(void)
{
    u32 n = func_00196A10(), j;
    u8 *o = SPP(0x1D0);

    for (j = 0; j < n; j++, o += 0x70) {
        int open = o[0x68] >= 0xD;

        if (open && o[0x6B] == 0x8F) {
            if (func_00196D70(PS2_ADDR(o)) == 0)
                return 0;
            o[0x69] &= 0xF8;
            o[0x6B] = 0x90;
            return 1;
        }
    }
    return 0;
}

/* 0x001F5370, 0xA8 bytes, matching. Gives the first open gate to unit `u`'s side. */
int func_001F5370(u8 *u)
{
    u32 n = func_00196A10(), j;
    u8 *o = SPP(0x1D0);

    for (j = 0; j < n; j++, o += 0x70) {
        int open = o[0x68] >= 0xD;

        if (open && o[0x6B] == 0x8F) {
            if (func_00196D70(PS2_ADDR(o)) == 0)
                return 0;
            o[0x69] &= 0xF8;
            o[0x6B] = u[0x14E];
            return 1;
        }
    }
    return 0;
}

/* 0x001F5420, 0x8C bytes, matching. Opens the first shut gate. */
int func_001F5420(u8 *u)
{
    u32 n = func_00196A10(), j;
    u8 *o = SPP(0x1D0);

    for (j = 0; j < n; j++, o += 0x70) {
        int open = o[0x68] >= 0xD;

        if (open && o[0x6B] != 0x8F) {
            func_00196DC0(PS2_ADDR(o));
            o[0x69] |= 7;
            o[0x6B] = 0x8F;
            return 1;
        }
    }
    return 0;
}

/* 0x001F54B0, 0xC0 bytes, matching. Opens it, by unit `u` (an effect at the gate). */
int func_001F54B0(u8 *u)
{
    u32 n = func_00196A10(), j;
    u8 *o = SPP(0x1D0);

    for (j = 0; j < n; j++, o += 0x70) {
        int open = o[0x68] >= 0xD;

        if (open && o[0x6B] != 0x8F) {
            if (u != 0 && *(int *)(u + 0x11C) != 0) {
#ifdef SW2E_PC
                func_00247530(o, PS2_ADDR(u + 0x90), PS2_ADDR(u), 5);
#else
                void func_00247530(u8 *, u8 *, u8 *, int);   /* seen here with pointers */

                func_00247530(o, u + 0x90, u, 5);
#endif
            }
            func_00196DC0(PS2_ADDR(o));
            o[0x69] |= 7;
            o[0x6B] = 0x8F;
            return 1;
        }
    }
    return 0;
}

void func_001F5570(u8 *o, int a);

/* 0x001F5870, 0x90 bytes, matching. */
void func_001F5870(void)
{
    u32 n = func_00196A10();
    u8 *o = SPP(0x1D0);
    u32 j;

    for (j = 0; j < n; j++, o += 0x70) {
        u8 c = func_001FF100(*(u16 *)(o + 0x54), 10);

        if (c != 0 && func_0027F140(c) == 0)
            func_001F5570(o, o[0x69] & 8);
    }
}

/* 0x001F5BC0, 0x1CC bytes, matching. Stage object `o`'s state flags against entry `e`. */
u8 func_001F5BC0(u8 *o, u8 *e)
{
    u16 id = *(u16 *)(o + 0x54);
    u8 side = func_001FF260((u16 *)e, func_001FF100(id, 1));
    u8 cut = func_001FF290((u16 *)e, func_001FF100(id, 0));
    u8 zone = func_001FF2C0((u16 *)e, func_001FF100(id, 2));
    u8 c5 = func_001FF100(id, 5);
    u8 c4 = func_001FF100(id, 4);
    u8 b = 0;
    u32 c10 = (u8)func_001FF100(id, 10);

    if (c4 == 2)
        return 0;
    if (side != 0)
        b |= 1;
    if (side == 2)
        b |= 2;
    if (c10 != 0) {
        int r = func_0027F140(c10);

        if (r == 0)
            b |= 0x12;
        else if (r == 1)
            b |= 2;
    }
    if (cut == 2)
        b |= 4;
    if (zone == 1)
        b |= 8;
    if (zone == 2)
        b |= 0x10;
    if (c5 != 0)
        b |= 0x20;
    if (*(u16 *)(o + 0x58) != 0xFFFF)
        b |= 0x80;
    return b;
}

/* 0x001F5D90, 0x118 bytes, matching. */
u8 func_001F5D90(u8 *o, u8 *e)
{
    u16 id = *(u16 *)(o + 0x54);
    u8 c2 = func_001FF260((short unsigned int *)(e), func_001FF100(id, 1));
    u8 c3 = func_001FF290((short unsigned int *)(e), func_001FF100(id, 0));
    u8 c4 = func_001FF2C0((short unsigned int *)(e), func_001FF100(id, 2));
    u8 c5 = func_001FF100(id, 6);
    u8 c6 = func_001FF100(id, 4);
    u8 b = 0;

    if (c6 == 2)
        return 0;
    if (c3 == 1) {
        if (c2 != 2)
            b |= 1;
        if (c4 == 1)
            b |= 0x40;
    }
    if (c5 != 0xF)
        b |= 2;
    return b;
}

/* ---- The stage frame's GS / VU1 set-up packets (0x001FD5F0-0x001FDC4C, 0x001FEE00) ---- */

/* 0x001FD9A0, 0x1D0 bytes, matching. The stage frame's GS registers (A+D): TEXFLUSH, TEX1 0x100000061,
 * CLAMP 0, ALPHA 0x44, TEXA 0x4000008040, TEST 0x5000D, FOGCOL from texture entry 7
 * (0x002185B0), ZBUF with z writes on (`zwrite`) or off. */
void func_001FD9A0(int zwrite)
{
    u8 *c = (u8 *)PS2_PTR(func_002185B0(7, 0));
    unsigned long long z;

    if (zwrite != 0)
        z = (unsigned long long)(u32)func_00100FE0() | 0x3A000000;
    else
        z = (unsigned long long)(u32)func_00100FE0() | 0x13A000000ULL;
    tpk_cnt(9, 0x11000000, 0x50000009);
    tpk_q(0x1000000000008008ULL, 0xE);
    tpk_q(0, 0x3F);
    tpk_q(0x100000061ULL, 0x14);
    tpk_q(0, 8);
    tpk_q(0x44, 0x42);
    tpk_q(0x4000008040ULL, 0x3B);
    tpk_q(0x5000D, 0x47);
    tpk_q((u64)c[0] | (u64)c[1] << 8 | (u64)c[2] << 16, 0x3D);
    tpk_q(z, 0x4E);
}

/* The frame's packet (SP 0x158): its end, moving it on, appending one word or two (three forms
 * of the same, the original compiles differently), a DMA tag of `v`. */
#define PK_PTR PS2_PTR(SP32(0x158))
#define PK_SKIP(n) (SP32(0x158) += (n))
#ifdef SW2E_PC
#define PK_WORD(v) (SP32(0x158) += 4, *(u32 *)PS2_PTR(SP32(0x158) - 4) = (v))
#define PK_WORD2(a, b) (PK_WORD(a), PK_WORD(b))
#define PK_PAIR(a, b) (PK_WORD(a), PK_WORD(b))
#define PK_PUT2(a, b) (PK_WORD(a), PK_WORD(b))
#else
#define PK_AT (*(u32 **)0x70000158)
#define PK_WORD(v) (*PK_AT++ = (v))
#define PK_PUT2(a, b)                                   \
    do {                                                \
        u32 *w_ = PK_AT;                                \
                                                        \
        w_[0] = (a);                                    \
        w_[1] = (b);                                    \
        PK_AT = w_ + 2;                                 \
    } while (0)
#define PK_WORD2(a, b)                                  \
    do {                                                \
        u32 a_ = (a), b_ = (b), *w_ = PK_AT;            \
                                                        \
        w_[0] = a_;                                     \
        w_[1] = b_;                                     \
        PK_AT = w_ + 2;                                 \
    } while (0)
#define PK_PAIR(a, b)   /* the same, one word after the other */ \
    do {                                                \
        u32 a_ = (a), b_ = (b), *w_ = PK_AT;            \
                                                        \
        *w_++ = a_;                                     \
        *w_++ = b_;                                     \
        PK_AT = w_;                                     \
    } while (0)
#endif
#define PK_TAG(v) PK_PUT2(v, 0)

/* 0x001FD5F0, 0x1C4 bytes, matching. The stage models' VU1 set-up: microcode chain 0x003FAF90, then 11
 * quadwords: the light values (`unlit`: (1, 0, 1, 1000000), else 0x00200360), the camera's
 * view x screen (+0xC0) and screen (+0x80) matrices, the fog values (0x00200130), a GIF tag;
 * MSCAL 0. */
void func_001FD5F0(int unlit)
{
    float l[4], fog[4];

    func_00200130(fog);
    if (unlit != 0) {
        l[0] = 1.0f;
        l[1] = 0.0f;
        l[2] = 1.0f;
        l[3] = 1000000.0f;
    } else {
        func_00200360(l);
    }
    PK_PUT2(0x50000000, PS2_ADDR(g_003FAF90));
    PK_WORD(0x11000000);
    PK_WORD(0);
    PK_TAG(0x1000000B);
    PK_WORD(0);
    PK_WORD(0x6C0B0000);
    v4_copy(PK_PTR, l);
    PK_SKIP(0x10);
    m4_copy(PK_PTR, g_0045D2C0 + 0xC0);
    PK_SKIP(0x40);
    m4_copy(PK_PTR, g_0045D2C0 + 0x80);
    PK_SKIP(0x40);
    v4_copy(PK_PTR, fog);
    PK_SKIP(0x10);
    tpk_q(0x303EC00000000000ULL, 0x412);
    PK_TAG(0x10000000);
    PK_WORD(0x11000000);
    PK_WORD(0x14000000);
}

/* 0x001FD7C0, 0x124 bytes, matching. TEST 0x5168B, then the light values (0x00200360) to VU1 and MSCAL 0. */
void func_001FD7C0(void)
{
    float l[4];

    func_00200360(l);
    PK_TAG(0x10000002);
    PK_WORD(0x11000000);
    PK_WORD(0x50000002);
    tpk_q(0x1000000000008001ULL, 0xE);
    tpk_q(0x5168B, 0x47);
    PK_TAG(0x10000001);
    PK_WORD(0x11000000);
    PK_WORD(0x6C010000);
    v4_copy(PK_PTR, l);
    PK_SKIP(0x10);
    PK_TAG(0x10000000);
    PK_WORD(0x11000000);
    PK_WORD(0x14000000);
}

/* 0x001FD8F0, 0xAC bytes, matching. The light values (0x00200360) to VU1 and MSCAL 0. */
void func_001FD8F0(void)
{
    float l[4];
    u8 *w;

    func_00200360(l);
    PK_TAG(0x10000001);
    PK_WORD(0x11000000);
    PK_WORD(0x6C010000);
    v4_copy(PS2_PTR(SP32(0x158)), l);
    SP32(0x158) += 0x10;
    PK_TAG(0x10000000);
    PK_WORD(0x11000000);
    PK_WORD(0x14000000);
}

/* 0x001FDB70, 0xE0 bytes, matching. Back to the defaults: TEX1 0x60, TEXA 0x80, z writes on. */
void func_001FDB70(void)
{
    tpk_cnt(4, 0x11000000, 0x50000004);
    tpk_q(0x1000000000008003ULL, 0xE);
    tpk_q(0x60, 0x14);
    tpk_q(0x80, 0x3B);
    tpk_q((u64)(u32)func_00100FE0() | 0x3A000000, 0x4E);
}

/* 0x001FEE00, 0xBC bytes, matching. Draws the stage's object layers the bank shows (0x001FEA10 per layer
 * 1-4; layer 0 too, through 0x001FE650, when it shows bits 0x41; in game mode 2 layer 0 only). */
void func_001FEE00(int a)
{
    int l;

    if ((SPAD(SP32(0x88C))[0xB98] & 0x41) != 0) {
        if (*(int *)(g_00669D60 + 0x58) == 2) {
            func_001FEA10(0, a);
            return;
        }
        func_001FE650(a);
    }
    for (l = 1; l < 5; l++)
        if (((u8)(1 << l) & SPAD(SP32(0x88C))[0xB98]) != 0)
            func_001FEA10(l, a);
}


/* 0x001FBED0, 0xDC bytes, matching. Runs the bank's map object draw passes 1-9 (pass counter at
 * 0x00732670 + bank * 0x750, +4 the object count, +8 the objects, +0x328 their values): each
 * object's kind handler (table 0x00412490 by its +0x68) with its value; counter back to 0. */
void func_001FBED0(void)
{
    u8 *b = g_00732670 + SP32(0x88C) * 0x750;
    u32 n = *(u32 *)(b + 4);
    float *v;
    u32 i;
    u32 *o;

    for (*(int *)b = 1; *(int *)b < 10; ++*(int *)b) {
        o = (u32 *)(b + 8);
        v = (float *)(b + 0x328);
        for (i = 0; i < n; i++) {
            u8 *obj = (u8 *)PS2_PTR(*o++);

            ((void (*)(float, u8 *))PS2_FUNC(g_00412490[obj[0x68]]))(*v++, obj);
        }
    }
    *(int *)b = 0;
}

/* 0x001FE030, 0x2F4 bytes, matching. Draws map object `i` (0x70-byte records at scratchpad 0x1D0) of
 * layer `layer` when it is shown (0x001FDC50): kind value 3 (0x001FF100 kind 2) at full
 * strength by 0x001FBE60; else by its kind 3 value v: none (0xFF) only when the bank shows
 * bit 0x40, within the view range 0x00196D40(2); else only on a visible cell of the layer
 * (x, z / 500), not nearer than (19 - v)^2 x range 1 (but v 10), within v^2 x range 1. Its
 * strength 4 x (1 - d^2 / range) up to 1, with flag 0x20 (fading) when shown state 2 or in
 * the outer half; its kind's handler (table 0x00412490 by +0x68). Returns 0 when the cell
 * is hidden or the object too near. */
int func_001FE030(u32 i, int layer)
{
    u8 *o = (u8 *)PS2_PTR(SP32(0x1D0) + i * 0x70);
    float *p, d2, r, s;
    int shown = func_001FDC50(o);
    u32 id, v;

    if (shown == 0)
        return 1;
    id = *(u16 *)(o + 0x54);
    if ((func_001FF100(id, 2) & 0xFF) == 3) {
        o[0x69] &= 0xDF;
        func_001FBE60(1.0f, PS2_ADDR(o));
        return 1;
    }
    v = func_001FF100(id, 3) & 0xFF;
    p = (float *)(o + 0x40);
    if (v == 0xFF) {
        if ((*(u8 *)(SP32(0x88C) + SPAD(0) + 0xB98) & 0x40) == 0)
            return 1;
        d2 = v_distxz2(p, g_0045D2C0 + 0x1C0);
        r = func_00196D40(2);
    } else {
        if (func_001912E0(func_001912B0(layer), (int)(0.0019999999f * p[0]),
                          (int)(0.0019999999f * p[2])) == 0)
            return 0;
        d2 = v_distxz2(p, g_0045D2C0 + 0x1C0);
        r = func_00196D40(1);
        if (v != 10) {
            float n = (float)(int)(0x13 - v);

            if (d2 < n * (r * n))
                return 0;
        }
        r = r * (float)(int)(v * v);
    }
    if (!(d2 < r))
        return 1;
    s = f_min(1.0f, 4.0f * (1.0f - d2 / r));
    if (shown == 2)
        o[0x69] |= 0x20;
    else if (4.0f * d2 > r)
        o[0x69] |= 0x20;
    else
        o[0x69] &= 0xDF;
    ((void (*)(float, u8 *))PS2_FUNC(g_00412490[o[0x68]]))(s, o);
    return 1;
}

/* 0x001FDD90, 0x298 bytes, matching. The same as 0x001FE030 without the cell test: kind 3 value 0 at
 * full strength (range 0x00196D40(0)); none (0xFF) only when the bank shows bit 0x40 (range
 * 2); else within v^2 x range 1; fading by 4 x (1 - d^2 / range) up to 1 for values below 10
 * or with `fade`, else full strength. */
void func_001FDD90(u32 i, int fade)
{
    u8 *o = (u8 *)PS2_PTR(SP32(0x1D0) + i * 0x70);
    float d2, r, s;
    int shown = func_001FDC50(o);
    u32 id, v;

    if (shown == 0)
        return;
    id = *(u16 *)(o + 0x54);
    if ((func_001FF100(id, 2) & 0xFF) == 3) {
        o[0x69] &= 0xDF;
        func_001FBE60(1.0f, PS2_ADDR(o));
        return;
    }
    v = func_001FF100(id, 3) & 0xFF;
    if (v == 0) {
        r = func_00196D40(0);
        d2 = v_distxz2(o + 0x40, g_0045D2C0 + 0x1C0);
        s = 1.0f;
    } else {
        if (v == 0xFF) {
            if ((*(u8 *)(SP32(0x88C) + SPAD(0) + 0xB98) & 0x40) == 0)
                return;
            r = func_00196D40(2);
        } else {
            r = func_00196D40(1);
            r = r * (float)(int)(v * v);
        }
        d2 = v_distxz2(o + 0x40, g_0045D2C0 + 0x1C0);
        if (!(d2 < r))
            return;
        if ((int)v >= 10 && fade == 0)
            s = 1.0f;
        else
            s = f_min(1.0f, 4.0f * (1.0f - d2 / r));
    }
    if (shown == 2)
        o[0x69] |= 0x20;
    else if (4.0f * d2 > r)
        o[0x69] |= 0x20;
    else
        o[0x69] &= 0xDF;
    ((void (*)(float, u8 *))PS2_FUNC(g_00412490[o[0x68]]))(s, o);
}

/* ---- Map object models: lighting and VU1 packets (0x001FB9D0-0x001FD5EC, parts) ---- */

void func_00143268(void *m, void *a, void *b, void *c);           /* sceVu0NormalLightMatrix? */
void func_00143328(void *m, void *a, void *b, void *c, void *d);  /* sceVu0LightColorMatrix? */

#ifdef SW2E_PC
extern ps2ptr g_0045D460_a;              /* (small data) the light set */
#define g_0045D460 ((u8 *)PS2_PTR(g_0045D460_a))
#else
extern u8 *g_0045D460;
#endif

extern u8 g_0073E020[];                  /* which light entries are on */
extern float g_00442D70[8][4];           /* the light directions by side */

static inline int light_on(int i)
{
    int on = 0;

    if (i < 10)
        on = g_0073E020[i];
    return on;
}

/* out = rows 0-2 of b through a; row 3 of a as it is. */
#ifndef SW2E_PC
static inline void m4_light_to(const void *b, const void *a, void *out)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 3
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        sqc2 vf7, 0(out)
        .set reorder
    }
}
/* out = the smaller of a and b, each part (`out` last, like the two after it: the order in
 * which the arguments are worked out) */
static inline void v4_min_to(const void *b, const void *a, void *out)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmini.xyzw vf6, vf4, vf5
        sqc2 vf6, 0(out)
        .set reorder
    }
}
static inline void v4_copy_a(void *out, const void *a)
{
    asm {
        .set noreorder
        lq $6, 0(a)
        sq $6, 0(out)
        .set reorder
    }
}
static inline void m4_copy_to(const void *m, void *out)
{
    asm {
        .set noreorder
        lq $6, 0(m)
        lq $7, 16(m)
        lq $8, 32(m)
        lq $9, 48(m)
        sq $6, 0(out)
        sq $7, 16(out)
        sq $8, 32(out)
        sq $9, 48(out)
        .set reorder
    }
}
static inline void v4_scale_to(float k, const void *a, void *out)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        mfc1 $8, k
        qmtc2 $8, vf2
        vmulx.xyzw vf3, vf1, vf2x
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#else
static inline void m4_light_to(const void *b, const void *a, void *out)
{
    float r[16];
    int i;

    for (i = 0; i < 3; i++)
        m4_apply(r + i * 4, a, (const float *)b + i * 4);
    v4_copy(r + 12, (const float *)a + 12);
    m4_copy(out, r);
}
static inline void v4_min_to(const void *b, const void *a, void *out)
{
    float *o = (float *)out;
    const float *x = (const float *)a, *y = (const float *)b;
    int i;

    for (i = 0; i < 4; i++)
        o[i] = x[i] < y[i] ? x[i] : y[i];
}
#define v4_copy_a(out, a) v4_copy(out, a)
#define m4_copy_to(m, out) m4_copy(out, m)
#define v4_scale_to(k, a, out) v4_scale(out, a, k)
#endif

/* 0x001FB9D0, 0x14C bytes, matching. Blends two lights: by how far apart the positions `a[0]`, `a[1]`
 * are (w = 1 / d^4 up to 1; under 0.0001 the first ones as they are), the direction `dir`
 * = b[0] w + b[1] (1 - w) (y at least 0.0001, normalized) and the colour `col` = a[0] w +
 * a[1] (1 - w). */
static void func_001FB9D0(float *dir, float *col, float **b, float **a)
{
    float w = v_dist2(a[0], a[1]);

    w = w * w;
    if (0.0001f > w) {
        v4_copy(dir, b[0]);
        v4_copy(col, a[0]);
    } else {
        w = f_min(1.0f, 1.0f / w);
        v4_lerp(dir, b[0], b[1], w);
        if (0.0001f > dir[1])
            dir[1] = 0.0001f;
        v4_normal(dir, dir);
        v4_lerp(col, a[0], a[1], w);
    }
}

/* 0x001FBB20, 0x334 bytes, matching. Puts a map object's lighting matrix into the packet `pk` (4
 * quadwords; returns the address after): its light direction and colour from the stage
 * lights `l1` / `l2` (0x002184D0 kind 2, on per the table 0x0073E020: each one turned on
 * gets the direction of its side `side` (table 0x00442D70, the other side + 4), blended with
 * the light set's +0x10 and the other light by 0x001FB9D0), the ambient the smaller of both
 * kind 1 values; the normal light matrix x the colour matrix, then times the object's
 * matrix `m` (rows 0-2; row 3 as it is). */
u8 *func_001FBB20(u8 *pk, float *m, int l1, int l2, int side)
{
    float *c, *a[2], *b[2], ln[4][4], lc[4][4], dir[4], col[4], amb[4], d2[4], c2[4];

    if (light_on(l1)) {
        a[0] = (float *)PS2_PTR(func_002184D0(2, l1));
        b[0] = g_00442D70[side];
        a[1] = (float *)PS2_PTR(func_002184D0(2, l2));
        b[1] = (float *)(g_0045D460 + 0x10);
        func_001FB9D0(dir, col, b, a);
        if (light_on(l2)) {
            a[0] = (float *)PS2_PTR(func_002184D0(2, l2));
            b[0] = g_00442D70[(side + 4) & 7];
            a[1] = (float *)PS2_PTR(func_002184D0(2, l1));
            b[1] = (float *)(g_0045D460 + 0x10);
            func_001FB9D0(d2, c2, b, a);
            a[0] = col;
            b[0] = dir;
            a[1] = c2;
            b[1] = d2;
            func_001FB9D0(dir, col, b, a);
        }
    } else if (light_on(l2)) {
        a[0] = (float *)PS2_PTR(func_002184D0(2, l2));
        b[0] = g_00442D70[(side + 4) & 7];
        a[1] = (float *)PS2_PTR(func_002184D0(2, l1));
        b[1] = (float *)(g_0045D460 + 0x10);
        func_001FB9D0(dir, col, b, a);
    } else {
        v4_copy_a(dir, g_0045D460 + 0x10);
        c = (float *)PS2_PTR(func_002184D0(2, l1));
        v4_copy_a(col, c);
    }
    a[0] = (float *)PS2_PTR(func_002184D0(1, l1));
    a[1] = (float *)PS2_PTR(func_002184D0(1, l2));
    v4_min_to(a[1], a[0], amb);
    func_00143268(ln, dir, SPAD(0xC0), SPAD(0xC0));
    func_00143328(lc, col, SPAD(0xC0), SPAD(0xC0), amb);
    m4_mul_first(ln, lc, ln);
    m4_light_to(m, ln, pk);
    return pk + 0x40;
}

/* Puts the ref tags of model `md`'s parts (+0x38 count, +0x3C list `p` of 16 bytes: address,
 * quadword count, +0xE texture), each after switching the texture. */
#define PART_TAG(p, TAG)                                \
    {                                                   \
        int tex = *(short *)((p) + 0xE);                \
                                                        \
        if (*(int *)SPAD(0x768) != tex) {               \
            func_001F48A0((u64 *)PS2_PTR(SP32(0x760) + tex * 0x10)); \
            *(int *)SPAD(0x768) = tex;                  \
        }                                               \
        {                                               \
            u32 at = *(u32 *)(p);                       \
                                                        \
            TAG(*(short *)((p) + 4) | 0x30000000, at);  \
        }                                               \
        PK_WORD(0x11000000);                            \
        PK_WORD(0);                                     \
    }
#define PARTS(md) ((u8 *)PS2_PTR(*(u32 *)((md) + 0x3C)))
#define PART_COUNT(md) (*(u32 *)((md) + 0x38))

/* The common head of a map object model: 9 quadwords to VU1 address 0xB, the scratchpad
 * colour 0x30 times `f`, the matrix `m`. */
#define MODEL_HEAD(f, m)                                \
    PK_TAG(0x10000009);                                 \
    PK_WORD(0x11000000);                                \
    PK_WORD(0x6C09000B);                                \
    v4_scale_to(f, SPAD(0x30), PK_PTR);                  \
    PK_SKIP(0x10);                                      \
    m4_copy(PK_PTR, m);                                 \
    PK_SKIP(0x40)

/* 0x001FCCB0, 0x25C bytes, matching. Draws a map object model `md` with matrix `m`, strength `f`: its
 * lighting matrix `light` of the bank (0x00196C50 when the model's +0x2F bit 0, else the
 * rows of 0x00196C80 times `m`), then its parts (banners drawn as cloth). */
void func_001FCCB0(float f, u8 *md, float *m, u32 light)
{
    u8 *p, *l, *d;
    u32 i;

    MODEL_HEAD(f, m);
    if ((md[0x2F] & 1) != 0) {
        l = func_00196C50();
        m4_copy_to(l + (light & 0xFF) * 0x40, PK_PTR);
        PK_SKIP(0x40);
    } else {
        l = func_00196C80();
        d = (u8 *)PK_PTR;
        m4_light_to(m, l + (light & 0xFF) * 0x40, d);
        SP32(0x158) = PS2_ADDR(d + 0x40);
    }
    p = PARTS(md);
    for (i = 0; i < PART_COUNT(md); i++, p += 0x10) {
        if (func_003BFBC0(p, i) == 0)
            PART_TAG(p, PK_WORD2)
    }
}

/* 0x001FCF10, 0x194 bytes, matching. The same with the object's own lighting from two stage lights
 * (0x001FBB20) and no banners. */
void func_001FCF10(u8 *md, float *m, int l1, int l2, int side, float f)
{
    u8 *p;
    u32 i;

    MODEL_HEAD(f, m);
    SP32(0x158) = PS2_ADDR(func_001FBB20((u8 *)PK_PTR, m, l1 & 0xFF, l2 & 0xFF, side));
    p = PARTS(md);
    for (i = 0; i < PART_COUNT(md); i++, p += 0x10)
        PART_TAG(p, PK_WORD2)
}

/* 0x001FC840, 0x260 bytes, matching. Draws model `md` with matrix `m`, strength `f`, lit by the stage
 * light block at $gp 0x0045D460 (direction +0x10, ambient +0x30; colour from the scratchpad
 * 0x140): the light colour matrix times the normal light matrix (VU0), times `m`. */
void func_001FC840(float f, u8 *md, float *m)
{
    float n[4][4], c[4][4];
    u8 *p = PARTS(md), *d;
    u32 i;

    func_00143268(n, g_0045D460 + 0x10, SPAD(0xC0), SPAD(0xC0));
    func_00143328(c, SPAD(0x140), SPAD(0xC0), SPAD(0xC0), g_0045D460 + 0x30);
    m4_mul_first(n, c, n);
    MODEL_HEAD(f, m);
    d = (u8 *)PK_PTR;
    m4_light_to(m, n, d);
    SP32(0x158) = PS2_ADDR(d + 0x40);
    for (i = 0; i < PART_COUNT(md); i++, p += 0x10)
        PART_TAG(p, PK_WORD2)
}

void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */

void func_001FF310(float m[4][4], u8 *n);   /* stage_nodes.c */

/* 0x001FCB10, 0x138 bytes, matching. Draws the parts of every stage object (0x70-byte records from the
 * scratchpad pointer 0x1D0, 0x00196A10 of them; not those with +0x69 bit 0x40): each part's
 * matrix (0x001FF310) times the object's matrix (its first four rows, VU0), then its model
 * (0x00207D20) by 0x001FC840 at full strength. */
void func_001FCB10(void)
{
    u32 n;
    u32 k;
    u32 j;
    u8 *e;
    u8 *md;
    u8 *ob;
    u32 parts;

    n = func_00196A10();
    ob = (u8 *)PS2_PTR(SP32(0x1D0));
    for (j = 0; j < n; j++, ob += 0x70) {
        if ((ob[0x69] & 0x40) != 0)
            continue;
        md = func_001FF140(*(u16 *)(ob + 0x54));
        parts = *(u16 *)(md + 4);
        e = md + 0x30;
        for (k = 0; k < parts; k++, e = func_001FF230(e)) {
            float m[4][4];

            func_001FF310(m, e);
            m4_mul_first(m, ob, m);
            md = func_00207D20(*(u16 *)e);
            if (md != 0)
                func_001FC840(1.0f, md, &m[0][0]);
        }
    }
}

float func_00136E18(float x, float y);   /* fmodf */
float func_00136BB0(float x);            /* floorf */

/* Map object bank `i` (its first word: the draw pass it is in). */
static inline u32 *map_bank(int i)
{
    return (u32 *)(g_00732670 + i * 0x750);
}


/* 0x001FD0B0, 0x3F8 bytes, matching. Draws a map object model `md` in its draw pass (+0x2E, only when
 * it is the bank's current pass): the colour quadword holds the pass's texture scroll (pass 1
 * a circle of radius 0.05 at 1.8 radians a second, pass 9 none, else v by the time x the
 * pass's speed (table 0x00429930, doubled in event scenes with settings bit 0x100000), its
 * fraction) and the strength `f`; then the matrix `m`, the lighting (as 0x001FCCB0, or from
 * the stage lights by 0x001FBB20 when `side` is not 8) and its parts. */
void func_001FD0B0(u8 *md, float *m, u32 light, u32 l2, int side, float f)
{
    float c[4];
    u8 *p, *l, *d;
    u32 i;

    if (md[0x2E] != map_bank(SP32(0x88C))[0])
        return;
    if (md[0x2E] == 1) {
        float t = *(float *)SPAD(0x870), a = func_00136E18(1.8f * *(float *)SPAD(0x870), 6.2831855f) - 3.1415927f;

        c[0] = 0.05f * f_cos(a);
        c[1] = 0.05f * f_sin(a);
        c[2] = 0.0f;
        c[3] = f;
    } else if (md[0x2E] == 9) {
        c[0] = 0.0f;
        c[1] = 0.0f;
        c[2] = 0.0f;
        c[3] = f;
    } else {
        float t = *(float *)SPAD(0x870), k = g_00429930[md[0x2E]], v = k * t;

        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0 && g_0073C7A4[0] != 0)
            v = v * 2.0f;
        c[0] = 0.0f;
        c[1] = v - func_00136BB0(v);
        c[2] = 0.0f;
        c[3] = f;
    }
    PK_PAIR(0x10000009, 0);
    PK_WORD(0x11000000);
    PK_WORD(0x6C09000B);
    v4_copy(PK_PTR, c);
    PK_SKIP(0x10);
    m4_copy(PK_PTR, m);
    PK_SKIP(0x40);
    if ((md[0x2F] & 1) != 0) {
        l = func_00196C50();
        m4_copy_to(l + (light & 0xFF) * 0x40, PK_PTR);
        PK_SKIP(0x40);
    } else if (side != 8) {
        SP32(0x158) = PS2_ADDR(func_001FBB20((u8 *)PK_PTR, m, light & 0xFF, l2 & 0xFF, side));
    } else {
        l = func_00196C80();
        d = (u8 *)PK_PTR;
        m4_light_to(m, l + (light & 0xFF) * 0x40, d);
        SP32(0x158) = PS2_ADDR(d + 0x40);
    }
    p = PARTS(md);
    i = 0;
    while (i < PART_COUNT(md)) {
        if (func_003BFBC0(p, i) == 0)
            PART_TAG(p, PK_PAIR)
        i++;
        p += 0x10;
    }
}

/* 0x001FD4B0, 0x13C bytes, matching. Draws model `id` (0x00207CE0; the fading variant 0x00207D00 when
 * object `o` fades, +0x69 bit 0x20) of map object `o` with matrix `m`, strength `f`: outside
 * the draw passes plainly (0x001FCCB0, kind 8 or models with +0x2F bit 0) or lit by the stage
 * lights (0x001FCF10); in a pass by 0x001FD0B0. Light +0x61, second light +0x63, side +0x62. */
void func_001FD4B0(float f, u32 o, u32 id, u32 m)
{
    u8 *ob = (u8 *)PS2_PTR(o), *md;
    u8 *bank = g_00732670 + SP32(0x88C) * 0x750;
    u8 light = ob[0x61];
    u32 side = ob[0x62];

    if ((ob[0x69] & 0x20) != 0) {
        md = func_00207D00(id);
        if (md == 0)
            md = func_00207CE0(id);
    } else {
        md = func_00207CE0(id);
    }
    if (md == 0)
        return;
    if (*(int *)bank != 0) {
        func_001FD0B0(md, (float *)PS2_PTR(m), light, ob[0x63], side, f);
    } else {
        if (side == 8 || (md[0x2F] & 1) != 0)
            func_001FCCB0(f, md, (float *)PS2_PTR(m), light);
        else
            func_001FCF10(md, (float *)PS2_PTR(m), light, ob[0x63], side, f);
    }
}
