/*
 * unit_gauges.c - unit helpers between 0x002711F0 and 0x002723AC: the musou gauge (players'
 * maxima in the game settings, the others' in their battle officer record), low life, motion
 * picks by the unit's state, and the event scene's sound slots (16 of 0x20 bytes per player).
 * Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UNIT_GAUGES_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00669D60[];
extern u8 g_006A3A30[][0xC0];
extern float g_00410B30[], g_00410B40[];   /* speed factors by kind (floats) */
extern u16 g_00410B50[][5];
/* (the original reaches each column of g_00410B50 through its own symbol) */
extern u16 g_00410B52[][5], g_00410B54[][5], g_00410B56[][5], g_00410B58[][5];
extern int g_0045D3E0;                   /* (small data) the player */
extern u8 *g_0045D530[2], *g_0045D538[2];

#define OFF(u) g_006A3A30[*(short *)((u) + 0x178)]
#define KIND_FLAGS(u, o) (*(u32 *)(PS2_LOADP(u8 *, ((u) + 0x210)) + (o)))

void func_002A5B10(u32 h);

extern u8 g_00693970[];                  /* the game state object */

/* The officer's gauge fields (+0x80 of its 0xC0-byte record), reached from the game state. */
#define OFF80(u) (g_00693970 + 0x10140 + *(short *)((u) + 0x178) * 0xC0)
/* A player unit's special weapon checks, written into each caller as the original has them: the
 * officer record (from +0x10000 of the game state object) and the weapon (PW). */
#define PW_O(u) (g_00693970 + *(short *)((u) + 0x178) * 0xC0 + 0x10000)
#define PW(u) func_002F6A60(*(u32 *)(g_00669D60 + 0x88 + (u)[0x14E] * 0x48))

/* 0x00271210, 0x64 bytes, matching. Unit `u`'s musou gauge maximum. */
int func_00271210(u8 *u)
{
    u8 *o = OFF80(u);

    if (u[0x14E] < 2)
        return *(short *)(g_00669D60 + 0xC4 + u[0x14E] * 0x48);
    return *(short *)(o + 6);
}

/* 0x00271280, 0x80 bytes, matching. How many times full it is. */
int func_00271280(u8 *u)
{
    u8 *o = OFF80(u);
    int m;

    if (u[0x14E] < 2)
        m = *(short *)(g_00669D60 + 0xC4 + u[0x14E] * 0x48);
    else
        m = *(short *)(o + 6);
    if (m < 1)
        return 0;
    return *(short *)(o + 8) / m;
}

/* 0x002711F0, 0x20 bytes, matching. */
int func_002711F0(u8 *u)
{
    return func_00271280(u) > 0;
}

/* 0x00271300, 0x58 bytes, matching. Whether the gauge is full. */
int func_00271300(u8 *u)
{
    short v = *(short *)(OFF80(u) + 8);

    return (int)func_00271210(u) <= v;
}

/* 0x00271360, 0x18 bytes, matching. A speed factor (returned as a float). */
float func_00271360(int k)
{
    return g_00410B30[k];
}

/* 0x00271380, 0x18 bytes, matching. Another one. */
float func_00271380(int k)
{
    return g_00410B40[k];
}

#pragma push
#pragma opt_propagation off
/* 0x002713A0, 0x94 bytes, matching. Whether the unit's officer is at low life (under a quarter, at most
 * 50). */
int func_002713A0(u8 *u)
{
    u8 *o = g_00693970 + 0x100C0 + *(short *)(u + 0x178) * 0xC0;

    if (o[0xB0] > 1)
        return 1;
    {
        short *g = (short *)(o + 0x80);
        int q = g[0] / 4, lim = q < 0x32 ? q : 0x32;

        int r = g[1] < lim;
        if (r)
            return 1;
        return 0;
    }
}
#pragma pop

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

#define SBIT(lv, n) (((Bits8 *)&(lv))->f##n)

/* 0x00271440, 0x100 bytes, matching. The unit's idle motion by its state. */
u16 func_00271440(u8 *u)
{
    int low = func_002713A0(u);
    u32 i = u[0x182];

    if ((KIND_FLAGS(u, 0x18) & 0x8000000) != 0) {
        if (low != 0)
            return g_00410B58[i][0];
        return g_00410B56[i][0];
    }
    if (SBIT(u[0x19D], 5))
        return g_00410B54[i][0];
    if (low != 0)
        return g_00410B52[i][0];
    return g_00410B50[i][0];
}

/* 0x00271540, 0x74 bytes, matching. */
int func_00271540(u8 *u)
{
    int b = SBIT(u[0x19F], 1);

    if ((KIND_FLAGS(u, 0x18) & 0x8000000) != 0)
        return b ? 0xC4 : 0xC2;
    if (SBIT(u[0x19D], 5))
        return 0xDE;
    return b ? 0xDB : 0xC6;
}

/* 0x002715C0, 0x48 bytes, matching. */
int func_002715C0(u8 *u)
{
    if ((KIND_FLAGS(u, 0x1C) & 0x20000) != 0 && (int)*(float *)(u + 0x21C) >= 0x1E)
        return 1;
    return 0;
}

/* 0x00272110, 0x4C bytes, matching. The player's sound slots. */
void func_00272110(void)
{
    g_0045D538[g_0045D3E0] = func_0020EC50(0x200);
    g_0045D530[g_0045D3E0] = func_0020EC50(0x20);
}

/* 0x00272160, 0x40 bytes, matching. A free slot (0: none). */
u8 *func_00272160(void)
{
    u8 *res;
    int i;
    u8 *r = g_0045D538[g_0045D3E0];

    for (i = 0; i < 0x10; i++, r += 0x20) {
        res = r;
        if (r[0x1C] == 0)
            break;
        res = 0;
    }
    return res;
}

/* 0x002721A0, 0x50 bytes, matching. The slot playing sound `k` (0: none). */
u8 *func_002721A0(int k)
{
    u8 *res;
    int i;
    u8 *r = g_0045D538[g_0045D3E0];

    for (i = 0; i < 0x10; i++, r += 0x20) {
        res = r;
        if (r[0x1C] != 0 && *(int *)(r + 0x18) == k)
            break;
        res = 0;
    }
    return res;
}

/* 0x002721F0, 0x68 bytes, matching. Starts sound `s` in slot `r` (for 60 frames; a failed start (0x107)
 * only clears the playing flag). */
void func_002721F0(u8 *r, u32 s)
{
    int v, h;

    *(int *)(r + 0x18) = s & 0xFFFF;
    v = func_002A64C0(s & 0xFFFF);
    *(int *)(r + 0x18) = v;
    h = func_002A6910(v, 0, r);
    *(int *)(r + 0x14) = h;
    if (h == 0x107) {
        r[0x1C] = 0;
        return;
    }
    r[0x1C] = 1;
    *(float *)(r + 0x10) = 60.0f;
}

/* 0x00272260, 0x60 bytes, matching. Frees the slots whose time is over. */
static void func_00272260(void)
{
    int i;

#ifdef SW2E_PC
    /* Before an event scene allocates them (0x00272110) the slots are 0: the original then works
     * on the low PS2 memory; the PC skips. */
    if (g_0045D538[g_0045D3E0] == 0)
        return;
#endif
    for (i = 0; i < 0x10; i++) {
        u8 *r = g_0045D538[g_0045D3E0] + i * 0x20;

        if (r[0x1C] != 0 && *(float *)(r + 0x10) <= 0.0f)
            r[0x1C] = 0;
    }
}

/* 0x002722C0, 0x50 bytes, matching. */
void func_002722C0(float dt)
{
    int i;

#ifdef SW2E_PC
    /* Before an event scene allocates them (0x00272110) the slots are 0: the original then works
     * on the low PS2 memory; the PC skips. */
    if (g_0045D538[g_0045D3E0] == 0)
        return;
#endif
    for (i = 0; i < 0x10; i++) {
        u8 *r = g_0045D538[g_0045D3E0] + i * 0x20;

        if (r[0x1C] != 0)
            *(float *)(r + 0x10) -= dt;
    }
}

/* 0x00272310, 0x94 bytes, matching. Stops every slot's sound. */
void func_00272310(void)
{
    int i;

#ifdef SW2E_PC
    if (g_0045D538[g_0045D3E0] == 0)     /* (no event scene: see 0x00272260) */
        return;
#endif
    for (i = 0; i < 0x10; i++) {
        u8 *r = g_0045D538[g_0045D3E0] + i * 0x20;

        if (r[0x1C] != 0) {
            u32 h = *(u32 *)(r + 0x14);

            if (h >= 0xF3 && h <= 0x106)
                func_002A5B10(h);
            else
                func_0023ACC0(*(u32 *)(r + 0x18), h);
        }
    }
}

/* ---- Event sound commands and the sound listener (gp 0x0045D530 per player: position, the
 * position followed, its mode), parts of 0x00272780-0x00272ECC. ---- */

extern u8 g_00730730[2][0x240];          /* the players' cameras, from +0x1C0 */
extern void (*g_00410CE0[9])(u8 *p);

#ifdef SW2E_PC
#define ARG_NEXT(f) ({ u8 *q_ = PS2_LOADP(u8 *, (f)); PS2_STOREP(u8 *, (f), q_ + 1); *q_; })
#else
#define ARG_NEXT(f) (*(PS2_LOADP(u8 *, (f)))++)
#endif
#define ARG(p, out) do {                                                \
    u8 *t_ = PS2_LOADP(u8 *, (p) + 0x10), *s_;                          \
    PS2_STOREP(u8 *, (p) + 0x10, t_ + 1);                               \
    s_ = PS2_LOADP(u8 *, (p) + 0x14);                                   \
    PS2_STOREP(u8 *, (p) + 0x14, s_ + 1);                               \
    *(u32 *)((p) + 0xC) = func_001D6BD0((void *)(out), (unsigned int *)PS2_PTR(*(u32 *)((p) + 0xC)), *t_, *s_);\
} while (0)

extern int g_00410B70[];                 /* the event sound ids (by command argument) */

#define LISTENER() g_0045D530[g_0045D3E0]

/* 0x00272780, 0x64 bytes. Sets what the listener follows. */
void func_00272780(u8 *p)
{
    u8 *l = LISTENER();

    ARG(p, l + 0x14);
}

/* 0x002727F0, 0x20 bytes, matching. */
void func_002727F0(void)
{
    func_0023B3C0(0, 1);
}

/* 0x00272810, 0x88 bytes, matching. Lets sound `k` play on (100 seconds). */
void func_00272810(u8 *p)
{
    u16 k;
    u8 *r;

    ARG(p, &k);
    r = func_002721A0(func_002A64C0(g_00410B70[k]));
    if (r != 0)
        *(float *)(r + 0x10) = 6000.0f;
}

/* 0x002728A0, 0x8C bytes, matching. Stops sound `k`. */
void func_002728A0(u8 *p)
{
    u16 k;
    u8 *r;

    ARG(p, &k);
    r = func_002721A0(func_002A64C0(g_00410B70[k]));
    if (r != 0) {
        func_002A5B10(*(u32 *)(r + 0x14));
        r[0x1C] = 0;
    }
}

/* 0x00272930, 0xB0 bytes, matching. Plays effect `s`. */
void func_00272930(u8 *p)
{
    u16 s;
    u8 *r;

    ARG(p, &s);
    r = func_00272160();
    if (r != 0) {
        *(int *)(r + 0x18) = g_00410B70[s];
        *(int *)(r + 0x18) = func_002A64C0(*(int *)(r + 0x18));
        *(int *)(r + 0x14) = 0x107;
        r[0x1C] = 1;
        *(float *)(r + 0x10) = 60.0f;
        func_0023AD10(*(u32 *)(r + 0x18), 0x107, 0x2CDC, 0x2CDC, 0x1000);
    }
}

/* 0x002729E0, 0x90 bytes, matching. Stops effect `k`. */
void func_002729E0(u8 *p)
{
    u16 k;
    u8 *r;

    ARG(p, &k);
    r = func_002721A0(func_002A64C0(g_00410B70[k]));
    if (r != 0) {
        func_0023ACC0(*(u32 *)(r + 0x18), *(int *)(r + 0x14));
        r[0x1C] = 0;
    }
}

/* 0x00272B60, 0xA0 bytes. The listener's frame (on the camera or its target). */
void func_00272B60(u8 *p)
{
    u8 *l = LISTENER();
    u32 *t, *s = 0;

#ifdef SW2E_PC
    if (l == 0) {                        /* (no event scene: see 0x00272260) */
        func_00272260();
        return;
    }
#endif
    t = PS2_LOADP(u32 *, (l + 0x10));

    if (*(short *)(l + 0x14) == 0)
        s = (u32 *)(g_00730730[g_0045D3E0] + 0);
    else if (*(short *)(l + 0x14) == 1)
        s = (u32 *)(g_00730730[g_0045D3E0] + 0x10);
#ifdef SW2E_PC
    if (t == 0)                          /* (no listener target: the original writes low memory) */
        s = 0;
#endif
    if (s != 0) {
        t[0] = s[0];
        t[1] = s[1];
        t[2] = s[2];
        t[3] = s[3];
    }
    func_00272260();
}

typedef struct { u32 w[4]; } __attribute__((aligned(16))) UgQ16;   /* a quadword (lq/sq copies) */

/* 0x00272C00, 0x5C bytes, matching. Ends the event scene's sounds (the listener's place back). */
void func_00272C00(u8 *p)
{
    u32 *l = (u32 *)LISTENER(), *t;

#ifdef SW2E_PC
    if (l == 0) {                        /* (no event scene: see 0x00272260) */
        func_00272310();
        return;
    }
#endif
    t = (u32 *)PS2_PTR(l[4]);

    if (t != 0) {
        v4_copy(t, l);
        l[4] = 0;
    }
    func_00272310();
    func_0023AA40();
    func_0023B3C0(1, 0);
}

/* 0x00272C60, 0x1C bytes, matching. */
void func_00272C60(float dt, u8 *e)
{
    func_002722C0(dt);
}

/* 0x00272C80, 0x7C bytes. Starts them (keeping the player's place). */
void func_00272C80(u8 *e)
{
    u32 *l, *t;

    func_00272110();
    l = (u32 *)LISTENER();
    *(short *)(l + 5) = 0;
    if (l[4] == 0)
        l[4] = (u32)PS2_ADDR((PS2_LOADP(u8 *, (g_006A3A30[g_0045D3E0 == 0 ? 0 : 1] + 0x14)) + 0x40));
    t = (u32 *)PS2_PTR(l[4]);
    l[0] = t[0];
    l[1] = t[1];
    l[2] = t[2];
    l[3] = t[3];
}

/* 0x00272D00, 0x4C bytes, matching. Runs the event command by its kind. */
void func_00272D00(u8 *p)
{
    u8 k = (PS2_LOADP(u8 *, (p + 8)))[5];

    if (k < 9 && g_00410CE0[k] != 0)
        g_00410CE0[k](p);
}

/* 0x00272D50, 0xEC bytes, matching. Whether the player unit uses weapon kind 0x28's special attack. */
int func_00272D50(u8 *u)
{
    u8 *pw;
    u8 *m;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x28)
        return 0;
    m = PS2_LOADP(u8 *, (u + 0x210));
    switch (*(u16 *)m) {
    case 0x12:
    case 0x11:
    case 0x10:
        return !((*(u32 *)(m + 0x18) & 0x8000000) != 0);
    }
    return 0;
}

/* 0x00272E40, 0x90 bytes, matching. */
int func_00272E40(u8 *u)
{
    int p = u[0x14E];
    u8 *o;

    if (p >= 2)
        return 0;
    o = g_00693970 + 0x100C0 + *(short *)(u + 0x178) * 0xC0;
    if (o[0xB2] >= 0x35)
        return 0;
    return func_002F6A60(*(u32 *)(g_00669D60 + p * 0x48 + 0x88)) == 0x29;
}

/* ---- Special weapon checks: whether player unit `u` holds special weapon kind `k` and is in
 * the state its extra attack needs (parts of 0x00272ED0-0x00274A1C). ---- */

extern u8 g_0076F62F[], g_0076F614[];     /* bytes the original reaches by their own symbols */
extern u8 g_0076F3D0[];                    /* the object holding them (g_0076F614 at +0x244, g_0076F630 at +0x260) */
extern u8 g_0076F3D5[];
extern u32 g_7000015C;

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)

void func_00273E40(void);

/* Whether the motion's hit window holds the current frame. */
#define IN_WINDOW(u, m) ((int)*(float *)((u) + 0x21C) >= (m)[5] &&                        \
                         (int)*(float *)((u) + 0x21C) <= (m)[6] + 1)

/* 0x00272ED0, 0x140 bytes, matching. */
int func_00272ED0(u8 *u, u8 *w)
{
    u8 *pw;
    u8 *m;
    u8 *c;
    u32 f;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x2A)
        return 0;
    m = PS2_LOADP(u8 *, (u + 0x214));
    c = u + 0x1E0;
    if (m == 0)
        return 0;
    f = *(u32 *)(m + 0x18);
    if ((f & 0x10) != 0 || (f & 0x20000) != 0)
        return 0;
    if (!(*(float *)(c + 0x5C) <= 20.0f))
        return 0;
    f = KIND_FLAGS(w, 0x18);
    if ((f & 0x8000000) != 0 || (f & 0x20) != 0)
        return 0;
    return 1;
}

/* 0x00273010, 0xD0 bytes, matching. */
int func_00273010(u8 *u)
{
    u8 *pw;
    u32 f;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x2B)
        return 0;
    f = KIND_FLAGS(u, 0x18);
    if (!((f & 0x20) != 0 && (f & 0x800) != 0))
        return 0;
    return 1;
}

/* 0x002730E0, 0xF8 bytes, matching. */
int func_002730E0(u8 *u)
{
    u8 *pw;
    u32 f;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x2C)
        return 0;
    f = KIND_FLAGS(u, 0x18);
    if ((f & 0x800) == 0)
        return 0;
    if ((f & 0x400) != 0)
        return 0;
    if ((f & 0x20) != 0)
        return 0;
    return !((f & 0x8000000) != 0);
}

/* 0x002731E0, 0x108 bytes, matching. */
int func_002731E0(u8 *u)
{
    u8 *pw;
    u8 *m;
    u8 *p;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x2D)
        return 0;
    if (!SBIT(u[0x27C], 3))
        return 0;
    m = PS2_LOADP(u8 *, (u + 0x210));
    if (!((*(u32 *)(m + 0x18) & 0x400000) != 0 &&
          ((p = PS2_LOADP(u8 *, (m + 0x14))) != 0 ? *(u32 *)(p + 0x28) & 1 : 0)))
        return 0;
    return 1;
}

/* 0x002732F0, 0x128 bytes, matching. */
int func_002732F0(u8 *u)
{
    u8 *pw;
    u8 *m;
    u8 *k;
    u8 *c;
    int t;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x2E)
        return 0;
    c = u + 0x1E0;
    k = PS2_LOADP(u8 *, (u + 0x210));
    m = PS2_LOADP(u8 *, (k + 0x14));
    if ((*(u32 *)(k + 0x18) & 0x400000) == 0)
        return 0;
    if (m == 0 || (*(u32 *)(m + 0x28) & 1) == 0)
        return 0;
    if (m[5] > (int)*(float *)(c + 0x3C) || (int)*(float *)(c + 0x3C) > m[6] + 1)
        return 0;
    return 1;
}

/* 0x00273420, 0x140 bytes, matching. */
int func_00273420(u8 *u)
{
    u8 *pw;
    u8 *m;
    u8 *k;
    u8 *c;
    u32 f;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x2F)
        return 0;
    c = u + 0x1E0;
    k = PS2_LOADP(u8 *, (u + 0x210));
    m = PS2_LOADP(u8 *, (k + 0x14));
    f = *(u32 *)(k + 0x18);
    if ((f & 0x400000) == 0)
        return 0;
    if ((f & 0x40000) != 0)
        return 0;
    if (m == 0 || (*(u32 *)(m + 0x28) & 1) == 0)
        return 0;
    if (m[5] > (int)*(float *)(c + 0x3C) || (int)*(float *)(c + 0x3C) > m[6] + 1)
        return 0;
    return 1;
}

/* 0x00273560, 0xB4 bytes, matching. */
int func_00273560(u8 *u, u8 *w)
{
    u8 *o;

    if (!(u[0x14E] < 2))
        return 0;
    o = PW_O(u);
    if (o[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x30)
        return 0;
    return (*(u32 *)(w + 0x28) & 0x20000000) != 0;
}

/* 0x00273620, 0x150 bytes, matching. */
int func_00273620(u8 *u, u8 *w)
{
    u8 *o;
    u32 f;

    if (!(u[0x14E] < 2))
        return 0;
    o = g_00693970 + *(short *)(u + 0x178) * 0xC0 + 0x100C0;      /* OFF(u) */
    if (o[0xB2] >= 0x35)
        return 0;
    if (PW(u) != 0x31)
        return 0;
    if (*(short *)(o + 0x88) < *(short *)(o + 0x86))
        return 0;
    f = KIND_FLAGS(u, 0x18);
    if ((f & 0x400) != 0 || (f & 0x20) != 0)
        return 0;
    f = *(u32 *)(w + 0x28);
    if ((f & 1) != 0 || (f & 4) != 0 || (f & 8) != 0 || (f & 0x10) != 0 || (f & 0x4000000) != 0)
        return 0;
    return 1;
}

/* 0x00273940, 0xDC bytes, matching. */
int func_00273940(u8 *u)
{
    u8 *pw;
    u16 s;

    if (!(u[0x14E] < 2))
        return 0;
    pw = PW_O(u);
    if (pw[0x172] >= 0x35)
        return 0;
    if (PW(u) != 0x33)
        return 0;
    s = *PS2_LOADP(u16 *, (u + 0x210));
    switch (s) {
    case 0x12:
    case 0x11:
    case 0x10:
        return 1;
    }
    return 0;
}

/* 0x00273A20, 0x90 bytes, matching. */
int func_00273A20(u8 *u)
{
    u8 *o;

    if (!(u[0x14E] < 2))
        return 0;
    o = PW_O(u);
    if (o[0x172] >= 0x35)
        return 0;
    return PW(u) == 0x34;
}

/* 0x00273AB0, 0x58 bytes, matching. */
void func_00273AB0(void)
{
    u8 *o = g_0076F3D0;
    u32 r;

    if (g_0076F62F[0] != 0)
        r = ((*(u32 *)PS2_PTR(0x7000015C) = *(u32 *)PS2_PTR(0x7000015C) * 0x41C64E6D + 0x3039) >> 0x10 & 0xFFFF) % g_0076F62F[0];
    else
        r = 0;
    o[0x260] = r;                              /* g_0076F630 */
}

/* 0x002743E0, 0x1C bytes, matching. */
void func_002743E0(void)
{
    func_00273E40();
}

/* 0x002744C0, 0x84 bytes, matching. A 75-frame cycle: frames 0-6 in its first third, else 0. */
u32 func_002744C0(void)
{
    u8 *o = g_0076F3D0;
    int r = 0;

    g_0076F614[0] = (g_0076F614[0] + 1) % 0x4B;
    if (g_0076F614[0] < 0x1A) {
        r = o[0x244] / 3;                      /* g_0076F614 again */
        if (r < 0)
            r = 0;
        else if (r >= 7)
            r = 6;
    }
    return r;
}

/* 0x00274A10, 0x10 bytes, matching. */
void func_00274A10(void)
{
    (*g_0076F3D5) = 0xC;
}
