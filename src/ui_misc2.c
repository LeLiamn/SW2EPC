/*
 * ui_misc2.c - small pieces between 0x002C3DC0 and 0x002C5C5C: a list of 16 effect nodes
 * (0x00795060, 0x40 bytes each, free list gp 0x0045D594, used list gp 0x0045D590), the battle's
 * message log (16 records of 0x110 bytes at 0x005BC5A8), pad button lookups and the gauges'
 * set-ups (a speed, three colour bytes, a step). Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UI_MISC2_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_0045D5B0[2];                 /* (small data) */
extern u8 g_007954C0[], g_00795460[0x40];
extern u8 g_00795060[0x10][0x40];
#ifdef SW2E_PC
extern ps2ptr g_0045D590_a;    /* (small data) used and free nodes */
#define g_0045D590 ((ps2ptr *)PS2_PTR(g_0045D590_a))
#define g_0045D590_SET(v) (g_0045D590_a = PS2_ADDR(v))
#else
extern ps2ptr *g_0045D590;
#define g_0045D590_a (*(ps2ptr *)&g_0045D590)
#define g_0045D590_SET(v) (g_0045D590 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D594_a;    /* (small data) used and free nodes */
#define g_0045D594 ((ps2ptr *)PS2_PTR(g_0045D594_a))
#define g_0045D594_SET(v) (g_0045D594_a = PS2_ADDR(v))
#else
extern ps2ptr *g_0045D594;
#define g_0045D594_a (*(ps2ptr *)&g_0045D594)
#define g_0045D594_SET(v) (g_0045D594 = (v))
#endif
extern int g_0045D598, g_0045D5A0;
extern u8 g_005BC5A8[0x10][0x110];       /* the message log */
extern int g_005BD6A8, g_005BD6AC;
extern u8 g_00669D60[];
extern u8 *g_00412680[];
extern u8 g_00799A20[0x10], g_00799A38[0x10], g_00799A50[0x10];
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif

/* 0x002C3DC0, 0x3C bytes, matching. The record of kind `k` (0: none). */
u8 *func_002C3DC0(int k)
{
    int n = 1;
    u8 *p = g_0045D5B0;

    while (n--) {
        if (*p == k)
            return p;
    }
    return 0;
}

/* 0x002C4220, 0x30 bytes, matching. */
u8 func_002C4220(int a, u8 *p)
{
    u8 *r = func_002C3DC0(*p);

    if (r == 0)
        return 0;
    return r[1];
}

/* 0x002C44F0, 0xC bytes, matching. */
u8 *func_002C44F0(void)
{
    return g_007954C0;
}

/* 0x002C4500, 0x28 bytes, matching. Takes a node from the free list and puts it at the head of the used
 * list; returns it (0 when none). Nodes are 0x40 bytes: +0 the next node, +4 the model (PS2
 * addresses). */
static u8 *func_002C4500(void)
{
    ps2ptr *n = g_0045D594;

    if (n != 0) {
        g_0045D594_a = n[0];
        n[0] = g_0045D590_a;
        g_0045D590_SET(n);
    }
    return (u8 *)n;
}

/* 0x002C4530, 0x40 bytes, matching. Gives back the first node of list `l` (dropping its model). */
static void func_002C4530(unsigned int *l)
{
    ps2ptr *n = (ps2ptr *)PS2_PTR(*l);

    if (n != 0) {
        u8 *o = (u8 *)PS2_PTR(n[1]);

        if (o != 0)
            *(u32 *)(o + 0x38) |= 8;
        *l = n[0];
        n[0] = g_0045D594_a;
        g_0045D594_SET(n);
    }
}

/* 0x002C4570, 0x48 bytes, matching. */
void func_002C4570(void)
{
    u8 *p = g_00795060[0];
    int n = 0x10;

    g_0045D5A0 = 0;
    g_0045D598 = 0;
    g_0045D594_SET((ps2ptr *)g_00795060[0]);
    g_0045D590_a = 0;
    while (--n) {
        u8 *q = p + 0x40;

        *(ps2ptr *)p = PS2_ADDR(q);
        p = q;
    }
    *(ps2ptr *)p = 0;
}

/* 0x002C45C0, 0x3C bytes, matching. */
void func_002C45C0(void)
{
    while (g_0045D590 != 0)
        func_002C4530(&g_0045D590_a);
}

/* 0x002C4600, 0x28 bytes, matching. */
void func_002C4600(const void *p)
{
    func_00118AC0((unsigned int *)(g_00795460), (u8 *)p, 0x40);
}

/* 0x002C4630, 0x7C bytes, matching. */
int func_002C4630(int o, u8 *a, u8 k)
{
    (void)a;
    switch (k) {
    case 0:
    case 2:
        return func_0027E8C0(o, k) != 0;
    case 3:
        func_002C45C0();
        func_0027E610(o);
        /* fall through */
    case 1:
        return 1;
    }
    return 0;
}

typedef struct PartNode {                /* a drifting particle (0x40 bytes) */
    ps2ptr next;
    ps2ptr effect;                       /* its effect record */
    float life;
    u32 u0c;
    float pos[4], vel[4], dir[4];
} PartNode;

typedef struct {                         /* the particles' set-up (0x00795460) */
    int file;                            /* effect file - 0x115 */
    float life;
    float wait_lo, wait_hi;              /* time between two particles */
    float lo[4], hi[4];                  /* velocity box */
    float dir[4];
} PartSetup;

extern u32 g_00669F60[];                 /* settings flags */
extern float g_00795470[4], g_00795480[4], g_00795490[4];    /* its lo, hi, dir */
#define SETUP ((PartSetup *)g_00795460)
extern float func_002B9DC0(float lo, float hi);
#define NEXT_TIME (*(float *)&g_0045D598)
#define SOURCE (*(ps2ptr *)&g_0045D5A0)
#define SPAD_D60 (*(int *)PS2_PTR(0x70000D60))
#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)

static inline void v4_copy_to(void *out, const void *a)
{
    v4_copy(out, a);
}

/* 0..65535 (the game's random numbers) */
static inline int random16(void)
{
    SEED = SEED * 0x41C64E6D + 0x3039;
    return (SEED >> 16) & 0xFFFF;
}

/* 0x002C46B0, 0x320 bytes, matching. Kind step (table 0x0043FE40 +0x18) of drifting particles (when the
 * effects setting is on; returns 1 otherwise, else 0). Moves each used node and frees those whose
 * life ran out or that have no effect. When the time of action `a` reaches the next particle time
 * and a source object is set, takes a free node at the source's position with a random velocity in
 * the set-up's box (times dt), its direction, effect file and life, picks the next time and
 * restarts the action's time. */
int func_002C46B0(u8 *a)
{
    float dt = func_0027F2B0();
    float box[4], v[4];
    ps2ptr *link;
    PartNode *n;

    if (g_00669F60[0] & 0x100000)
        SPAD_D60 = 0xB;
    else
        return 1;
    n = (PartNode *)g_0045D590;
    link = &g_0045D590_a;
    while (n != 0) {
        if (n->life <= 0.0f || n->effect == 0) {
            func_002C4530(link);         /* unlinks *link: look at the same link again */
        } else {
            n->life -= dt;
            v4_add(n->pos, n->pos, n->vel);
            link = &n->next;
        }
        n = (PartNode *)PS2_PTR(*link);
    }
    if (SOURCE != 0 && !(*(float *)(a + 4) < NEXT_TIME)) {
        n = (PartNode *)func_002C4500();
        if (n != 0) {
            v4_copy_to(n->pos, (u8 *)PS2_PTR(SOURCE) + 0x30);
            v4_sub(box, g_00795480, g_00795470);
            box[0] = box[0] * (float)(u32)random16() / 65535.0f;
            box[1] = box[1] * (float)(u32)random16() / 65535.0f;
            box[2] = box[2] * (float)(u32)random16() / 65535.0f;
            v4_add(v, box, g_00795470);
            v4_scale(n->vel, v, dt);
            v4_copy(n->dir, g_00795490);
            n->effect = PS2_ADDR(func_001C8340(SETUP->file + 0x115, (u8 *)n->pos, PS2_ADDR(n->dir), 0));
            n->life = SETUP->life;
            NEXT_TIME = func_002B9DC0(SETUP->wait_lo, SETUP->wait_hi);
            *(float *)(a + 4) = 0.0f;
        }
    }
    return 0;
}

/* 0x002C4B70, 0x38 bytes, matching. Loads the message log from the save image `p`; its end. */
u8 *func_002C4B70(u8 *p)
{
    func_00118AC0((unsigned int *)(g_005BC5A8), (u8 *)p, 0x1108);
    return p + 0x1108;
}

/* 0x002C4BB0, 0x34 bytes, matching. Saves it. */
u8 *func_002C4BB0(u8 *p)
{
    func_00118AC0((unsigned int *)(p), (unsigned char *)(g_005BC5A8), 0x1108);
    return p + 0x1108;
}

/* 0x002C4BF0, 0x8 bytes, matching. */
void func_002C4BF0(void)
{
}

#pragma push
#pragma opt_unroll_loops on
/* 0x002C4C00, 0x50 bytes, matching. Clears it (the two counts after the 16 records, 0x005BD6A8 / AC). */
void func_002C4C00(void)
{
    u32 k;
    u8 *b = (void *)g_005BC5A8;

    *(int *)(b + 0x1100) = 0;
    *(int *)(b + 0x1104) = 0;
    for (k = 0; k < 0x10; k++)
        *(int *)(b + k * 0x110) = -1;
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x002C58E0, 0x50 bytes, matching. Which of player `p`'s 16 pad slots holds button `v`. */
static int func_002C58E0(int p, u32 v)
{
    int k;

    for (k = 0; k < 0x10; k++) {
        if (v == g_00669D60[0x2C + p * 0x12 + k])
            break;
    }
    return k;
}
#pragma pop

/* The button icon drawers by pad slot (0x00412660: 0x001A6BD0...). */
typedef void (*PadIconFn)(int, int, int, int, int, int, int);
extern u32 g_00412660[];

/* 0x002C5930, 0x50 bytes, matching. Draws the icon of the pad button that port `p` maps to `v`, by its
 * slot's drawer, with the seven drawing values. */
void func_002C5930(int p, u32 v, int a, int b, int c, int d, int e, int f, int g)
{
    int k = func_002C58E0(p, v);

    ((PadIconFn)PS2_FUNC(g_00412660[k]))(a, b, c, d, e, f, g);
}

/* 0x002C5980, 0x70 bytes, matching. The button's icon text. */
u8 *func_002C5980(int p, u32 v)
{
    int k = func_002C58E0(p, v);

    switch (k) {
    case 4:
        k = 6;
        break;
    case 5:
        k = 4;
        break;
    case 6:
        k = 5;
        break;
    }
    return g_00412680[k];
}

/* A gauge: speed, colour (r, g, b), step, value. */
#define GAUGE_SET(g, f, r, gr, b, s) do {                               \
    (g)[4] = (r);                                                       \
    (g)[5] = (gr);                                                      \
    (g)[6] = (b);                                                       \
    *(int *)((g) + 8) = (s);                                            \
    *(int *)((g) + 0xC) = 0;                                            \
    *(float *)(g) = (f);                                                \
} while (0)

/* 0x002C59F0, 0x3C bytes, matching. */
void func_002C59F0(void)
{
    GAUGE_SET(g_00799A20, 1.0f, 0x40, 0x40, 0, 0);
}

/* 0x002C5A30, 0x2C bytes, matching. */
void func_002C5A30(void)
{
    u8 *g = (void *)g_00799A38;

    GAUGE_SET(g, 1.0f, 0x40, 0x40, 0, 0);
}

/* 0x002C5A60, 0x2C bytes, matching. */
void func_002C5A60(void)
{
    u8 *g = (void *)g_00799A50;

    GAUGE_SET(g, 1.0f, 0x40, 0x40, 0, 0);
}

/* 0x002C5A90, 0x28 bytes, matching. */
void func_002C5A90(u8 *g)
{
    GAUGE_SET(g, 1.0f, 0x80, 0x80, 0x80, 1);
}

/* 0x002C5AC0, 0x1C bytes, matching. */
void func_002C5AC0(float f, u8 *g, int a, int b, int c, int d)
{
    GAUGE_SET(g, f, a, b, c, d);
}

/* 0x002C5C10, 0x50 bytes, matching. Officer `o`'s face. */
u32 func_002C5C10(int o)
{
    /* the original also clears bit 15 (no effect on a byte) */
    return (u8)(((u8 (*)[0x2C])g_005BA6A0)[func_002F27D0(o)][6] & 0xFFFF7FFF);
}

/* ---- Text drawing with a style (colours 0x0056CCA4, sizes 0x0056CCC0/C4, flags 0x0056CCCF),
 * centred or right aligned, and the gauges' pulse (parts of 0x002C4C50-0x002C5C04). ---- */

#ifdef SW2E_PC
extern int g_0056CCA4[4], g_0056CCB4, g_0056CCB8;
extern float g_0056CCC0, g_0056CCC4;
extern u8 g_0056CCCF;
#else
extern int g_0056CCA4[4], g_0056CCB4[], g_0056CCB8[];   /* (outside $gp: reached with lui) */
extern float g_0056CCC0[], g_0056CCC4[];
extern u8 g_0056CCCF[];
#define g_0056CCB4 (g_0056CCB4[0])
#define g_0056CCB8 (g_0056CCB8[0])
#define g_0056CCC0 (g_0056CCC0[0])
#define g_0056CCC4 (g_0056CCC4[0])
#define g_0056CCCF (g_0056CCCF[0])
#endif

/* The flags byte as bits (bit 1: 12-pixel steps). */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
} FontBits;
#define FONT_BITS (*(FontBits *)&g_0056CCCF)

#define FONT_COLOUR(c) (g_0056CCA4[3] = g_0056CCA4[2] = g_0056CCA4[1] = g_0056CCA4[0] = (c))
#define FONT_RESET() do {                                               \
    g_0056CCC0 = 16.0f;                                                 \
    g_0056CCC4 = 16.0f;                                                 \
    FONT_COLOUR(5);                                                     \
} while (0)

/* 0x002C4C50, 0x110 bytes, matching. Text centred in width `w`. */
void func_002C4C50(float s, char *t, int x, int y, int w, int a, int b, int col)
{
    int d;

    FONT_COLOUR(col);
    g_0056CCC0 = s;
    g_0056CCC4 = s;
    d = func_00146D00(s, (const unsigned char *)(t), w);
    func_00146B40((const unsigned char *)(t), x + (w - d) / 2, y, w, (int)s, a, b);
    FONT_RESET();
}

/* 0x002C4D60, 0xDC bytes, matching. Text ending at `x`. */
void func_002C4D60(float s, char *t, int x, int y, int a, int b, int col)
{
    FONT_COLOUR(col);
    g_0056CCC0 = s;
    g_0056CCC4 = s;
    func_00146270((const unsigned char *)(t), x - func_00146D80((const unsigned char *)(t), 0, 0), y, a, b);
    FONT_RESET();
}

/* 0x002C4E40, 0xFC bytes, matching. Text ending at `x` in width `w`. */
void func_002C4E40(float s, char *t, int x, int y, int w, int a, int b, int col)
{
    FONT_COLOUR(col);
    g_0056CCC0 = s;
    g_0056CCC4 = s;
    func_00146B40((const unsigned char *)(t), x - func_00146D00(s, (const unsigned char *)(t), w), y, w, (int)s, a, b);
    FONT_RESET();
}

/* 0x002C4F40, 0xDC bytes, matching. Narrow digits (20 wide, `s` high). */
void func_002C4F40(float s, char *t, int x, int y, int a, int b, int col)
{
    int f = FONT_BITS.b1 != 0;

    FONT_BITS.b1 = 1;
    FONT_COLOUR(col);
    g_0056CCC0 = 20.0f;
    g_0056CCC4 = s;
    func_00146270((const unsigned char *)(t), x, y, a, b);
    FONT_BITS.b1 = f ? 1 : 0;
    FONT_RESET();
}

/* 0x002C5020, 0x138 bytes, matching. The same, ending at `x`. */
void func_002C5020(float s, char *t, int x, int y, int a, int b, int col)
{
    int f = FONT_BITS.b1 != 0;

    FONT_BITS.b1 = 1;
    FONT_COLOUR(col);
    g_0056CCC0 = 20.0f;
    g_0056CCC4 = s;
    func_00146270((const unsigned char *)(t), x - func_00146D80((const unsigned char *)(t), 0, 0), y, a, b);
    FONT_BITS.b1 = f ? 1 : 0;
    FONT_RESET();
}

/* 0x002C5160, 0xC0 bytes, matching. Outlined text. */
void func_002C5160(float s, char *t, int x, int y, int w, int h, int a, int b)
{
    g_0056CCB8 = 3;
    g_0056CCB4 = 0x16;
    FONT_COLOUR(0x17);
    g_0056CCC0 = s;
    g_0056CCC4 = s;
    func_00146B40((const unsigned char *)(t), x, y, w, (int)s, h, a);
    g_0056CCC0 = 16.0f;
    g_0056CCC4 = 16.0f;
    g_0056CCB4 = 5;
    FONT_COLOUR(5);
    g_0056CCB8 = 1;
}

/* 0x002C5AE0, 0x124 bytes, matching. Steps gauge `g`'s pulse between its two values (30 steps). */
u32 func_002C5AE0(u8 *g)
{
    u8 lo = g[6], hi = g[5];
    u8 step = (float)(int)(hi - lo) / 30.0f;

    if (*(int *)(g + 0xC) != 0)
        return g[4];
    if (*(int *)(g + 8) == 1) {
        int v = g[4] + step;

        g[4] = hi < v ? hi : v;
        if (g[4] >= g[5])
            *(int *)(g + 8) = 0;
    } else {
        int v = g[4] - step;

        g[4] = lo < v ? v : lo;
        if (g[4] <= g[6])
            *(int *)(g + 8) = 1;
    }
    return g[4];
}
