/*
 * target_gauge.c - the life gauges shown over the actors the players fight (10 slots: 5 per
 * player in two-player mode), drawn into the two screens' packet buffers. Original file name
 * unknown (parts of 0x00248120-0x0024A424).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_TARGET_GAUGE_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* The gauge state at 0x00732508. */
typedef struct {
    u32 unknown_00[3];
    int shown[10];           /* +0x0C -1: cleared */
    u8 b34[10];              /* +0x34 */
    u8 b3E[10];              /* +0x3E */
    u8 actor[10];            /* +0x48 0xFF = none */
    u8 busy;                 /* +0x52 */
    u8 b53;                  /* +0x53 */
    u8 b54[0x1C];            /* +0x54 */
} Gauges;

extern Gauges g_00732508;
extern ps2ptr g_00732500[];               /* the two screens' packet buffers */
extern u8 g_00574DE0[][0x630];           /* the actors */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* (small data) the camera */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
extern u8 g_005B4BC0[], g_005B4E00[];    /* the two players' cameras */
extern u8 g_00669D60[];

#define SCREEN (*(int *)PS2_PTR(0x70000150))      /* (scratchpad) the screen being drawn */


/* 0x00248120, 0xA0 bytes, matching. A gauge's fade (0-0x80) at step `v` of 100 from `start`. */
static int func_00248120(int v, int start)
{
    if (v < start)
        return 0;
    if (0x55 < v)
        return (100 - v) * 0x80 / 0xF;
    if (start + 0xF < v)
        return 0x80;
    return (v - start) * 0x80 / 0xF;
}

/* One sprite (0x50 bytes) of the packets. */
typedef struct {
    u8 pad_00[0x18];
    u64 tex0;                            /* +0x18 */
    u64 rgbaq;
    u64 st0;                             /* +0x28 */
    u64 xy0;                             /* +0x30 (0 = not drawn) */
    u64 st1;                             /* +0x38 */
    u64 xy1;                             /* +0x40 */
    u8 pad_48[8];
} GaugeSprite;

/* The gauges' store: +0x2E0 the two screens' packet buffers (= g_00732500). */
typedef struct {
    u8 pad_000[0x2E0];
    ps2ptr packets[2];
} UnitGauges;
extern UnitGauges g_00732220;

/* The second bars' states in the gauge state (0x00732508). */
typedef struct {
    u8 pad_00[0x58];
    u8 side[2];
    u8 time[2];
} GaugeSides;

/* Flag bytes the original tests as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SBits8;

#define SBIT(lv, n) (((SBits8 *)&(lv))->f##n)

/* Where gauge `k`'s actor number is (the original adds the state's address as an integer). */
#ifndef SW2E_PC
#define GAUGE_ACTOR(st, k) ((u8 *)((k) + (int)(st) + 0x48))
#else
#define GAUGE_ACTOR(st, k) (&(st)->actor[k])
#endif

/* Sprite at +`off` of block `b`: not drawn. */
#define HIDE_AT(off) (q = (GaugeSprite *)(b + (off)), q->xy0 = 0, q->xy1 = 0)

/* A point of the 640 x 480 screen. */
typedef struct {
    float x, y, z, w;
} PlatePoint;

/* The GS position of `p` (already in GS units). */
static inline u64 plate_gs(const PlatePoint *p)
{
    int i[4];

    v4_ftoi4(i, p);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* A sprite of the packet. */
typedef struct {
    u64 unknown_00[4];
    u64 rgbaq;               /* +0x20 */
    u64 uv0, xyz0;           /* +0x28 */
    u64 uv1, xyz1;           /* +0x38 */
    u64 unknown_48;
} PlateSprite;

/* The part of the packet holding the gauges' name plates. */
typedef struct {
    u8 unknown_0[0x162B0];
    struct {
        PlateSprite title[2], name[5], rank[4];
        u8 unknown_370[0x20];
    } plate[1];
} PlatePacket;

/* The states of a screen's target gauges (0x00732508). */
typedef struct {
    u8 unknown_0[0x0C];
    int step[10];            /* +0x0C */
    u8 kind[10];             /* +0x34 */
    u8 rank[10];             /* +0x3E */
} PlateState;

/* Grey with alpha `a`, Q 1.0. */
#define PLATE_GREY(a) ((u64)(long long)(a) << 24 | 0x3F80000000808080ULL)

typedef struct { u16 u, v, w; } PlateChar;
extern PlateChar g_004106E0[];         /* the plate's characters */
extern struct { u8 title[2], name[5]; } g_004107B0[];
extern u8 g_00410880[][4];

/* 0x002486A0, 0x668 bytes, matching. Places the name plate of target gauge `k` (state `g`, 0x00732508)
 * above `unit` in screen `screen`'s packet `buf`: two title sprites, five name sprites and four
 * rank sprites (character codes from the tables at 0x004107B0 and 0x00410880), fading in with the
 * gauge's step. Returns 0 when the unit is not on the screen. */
int func_002486A0(int screen, int k, u8 *unit, u8 *g, u8 *buf)
{
    PlateState *st = (PlateState *)g;
    PlatePacket *pkt = (PlatePacket *)buf;
    PlatePoint pos, at;
    u8 kind = st->kind[k];
    int rank = st->rank[k];
    int step = st->step[k], alpha, c, j;
    float h, cx, dy, w, size;

    w = *(float *)(PS2_LOADP(u8 *, unit + 0x114) + 0x84);
    h = 0.3f * w;
    if (step <= 39)
        h = h - 100.0f + 100.0f * step / 40.0f;
    if (func_00247B90(h, screen, (float *)&pos, unit) == 0)
        return 0;

    /* the title: two sprites */
    if (kind >= 0x10 && kind <= 0x16) {
        cx = -60.0f;
    } else if (kind >= 0x17 && kind <= 0x1A) {
        cx = -50.0f;
    } else {
        cx = -40.0f;
    }
    dy = -30.0f;
    alpha = func_00248120(step, 5);
    for (j = 0; j < 2; j++) {
        PlateSprite *s = &pkt->plate[k].title[j];

        c = g_004107B0[kind].title[j];
        size = c == 0x19 ? 1.4f : 1.0f;
        if (c <= 0x1B) {
            const PlateChar *ch = &g_004106E0[c];

            v4_copy(&at, &pos);
            at.x += cx;
            at.y += 1.1666666f * (0.5f * dy);
            s->xyz0 = plate_gs(&at);
            at.y += 11.666666f * size;
            w = (int)ch->w * size;
            at.x += w;
            cx += w;
            s->xyz1 = plate_gs(&at);
            s->rgbaq = PLATE_GREY(alpha);
        }
    }

    /* the name: five sprites */
    cx = 10.0f;
    if (kind >= 0x10 && kind <= 0x16) {
        dy = dy;                 /* (as before) */
    } else if (kind >= 0x17 && kind <= 0x1A) {
        cx = 0.0f;
    } else {
        dy = -12.0f;
    }
    alpha = func_00248120(step, 0xF);
    for (j = 0; j < 5; j++) {
        PlateSprite *s = &pkt->plate[k].name[j];

        c = g_004107B0[kind].name[j];
        if (c <= 0x1B) {
            const PlateChar *ch = &g_004106E0[c];

            v4_copy(&at, &pos);
            at.x += cx;
            at.y += 1.1666666f * (0.5f * dy);
            s->xyz0 = plate_gs(&at);
            at.y += 11.666666f;
            w = (int)ch->w;
            at.x += w;
            cx += w;
            s->xyz1 = plate_gs(&at);
            s->rgbaq = PLATE_GREY(alpha);
        }
    }

    /* the rank: four sprites */
    if (rank <= 5) {
        for (j = 0; j < 4; j++) {
            PlateSprite *s = &pkt->plate[k].rank[j];

            c = g_00410880[rank][j];
            if (c <= 0x1B) {
                const PlateChar *ch = &g_004106E0[c];

            v4_copy(&at, &pos);
                at.x += cx;
                at.y += 1.1666666f * (0.5f * dy);
                s->xyz0 = plate_gs(&at);
                at.y += 11.666666f;
                w = (int)ch->w;
                at.x += w;
                cx += w;
                s->xyz1 = plate_gs(&at);
                s->rgbaq = PLATE_GREY(alpha);
            }
        }
    }
    return 1;
}

/* 0x002490A0, 0x218 bytes, matching. Updates gauge `k` (`how`: which screens): cleared once when it has no
 * actor, dropped when its actor is gone. */
void func_002490A0(int k, int how)
{
    Gauges *st = &g_00732508;
    u8 *packet = (u8 *)PS2_PTR(g_00732500[SCREEN]);
    u8 *who = GAUGE_ACTOR(st, k);
    int n;

    if (*who == 0xFF) {
        if (st->shown[k] != -1) {
            st->shown[k] = -1;
            for (n = 0; n < 2; n++) {
                u8 *b = (u8 *)PS2_PTR(g_00732220.packets[n]);
                GaugeSprite *q;
                u64 *d;

                b += k * 0x390;
                d = (u64 *)(b + 0x162A0);
                d[0] = 0xDF000001FF0000ULL;
                d[1] = 0x41;
                HIDE_AT(0x162B0);
                HIDE_AT(0x16300);
                HIDE_AT(0x16350);
                HIDE_AT(0x163A0);
                HIDE_AT(0x163F0);
                HIDE_AT(0x16440);
                HIDE_AT(0x16490);
                HIDE_AT(0x164E0);
                HIDE_AT(0x16530);
                HIDE_AT(0x16580);
                HIDE_AT(0x165D0);
            }
        }
    } else if (*(int *)(g_00574DE0[*who] + 0x11C) == 0 || !SBIT(g_00574DE0[*who][0x198], 1)) {
        *who = 0xFF;
        st->shown[k] = 0;
    } else {
        func_00248D10(how, (unsigned char *)PS2_PTR(k), PS2_ADDR(st), PS2_ADDR(packet));
    }
}

/* 0x002492C0, 0xD0 bytes, matching. Updates all the gauges (in two-player mode, five per player's camera). */
void func_002492C0(void)
{
    int k;
    Gauges *g = (void *)&g_00732508;

    g->b53 = 0;
    if (g->busy == 1)
        return;
    if (*(u32 *)(g_00669D60 + 0x200) & 2) {
        g_0045D2C0_SET(g_005B4BC0);
        for (k = 0; k < 5; k++)
            func_002490A0(k, 0);
        g_0045D2C0_SET(g_005B4E00);
        for (k = 5; k < 10; k++)
            func_002490A0(k, 1);
    } else {
        for (k = 0; k < 10; k++)
            func_002490A0(k, 2);
    }
}

/* 0x00249390, 0x1C bytes, matching. */
void func_00249390(int k, u8 v)
{
    u8 *p = (u8 *)PS2_PTR(k + PS2_ADDR(&g_00732508));

    p[0x54] = v;
    p[0x56] = 10;
}

/* 0x00249AD0, 0x1C bytes, matching. */
void func_00249AD0(int k, u8 v)
{
    u8 *p = (u8 *)PS2_PTR(k + PS2_ADDR(&g_00732508));

    p[0x5C] = v;
    p[0x5E] = 10;
}

/* 0x0024A270, 0x24 bytes, matching. */
void func_0024A270(int k, u8 v)
{
    u8 *g = (u8 *)&g_00732508;
    u8 *p = (u8 *)PS2_PTR(k + PS2_ADDR(g));

    p[0x60] = v;
    p[0x62] = 100;
    g[0x52] = 1;
}

/* 0x0024A400, 0x24 bytes, matching. */
void func_0024A400(int k, u8 v)
{
    u8 *g = (u8 *)&g_00732508;
    u8 *p = (u8 *)PS2_PTR(k + PS2_ADDR(g));

    p[0x64] = v;
    p[0x66] = 100;
    g[0x52] = 1;
}

extern u64 g_0068F0F0[];                 /* the TEX0 value of a texture set */
extern u8 g_006A3A30[][0xC0];            /* the battle officers */
extern u8 g_00693970[];                   /* the game state (battle officers at +0x100C0) */

void func_0024B330(int a, int k);

/* The texture corner (s, t) as the packets hold it: both floats' bits. */
#define ST_BITS() ((u64)*(u32 *)&s | (u64)*(u32 *)&t << 32)

/* The bar's sprite on screen `n`: texture `tex` from s0 to s1. */
#define BAR_PART(n, s0, s1) \
    do { \
        b = (u8 *)PS2_PTR(g->packets[n]); \
        b += k * 0x250; \
        q = (GaugeSprite *)(b + 0x186A0); \
        q->tex0 = tex; \
        s = (s0); \
        t = 0.87890625f; \
        q->st0 = ST_BITS(); \
        s = (s1); \
        t = 0.99609375f; \
        q->st1 = ST_BITS(); \
    } while (0)

/* 0x00249670, 0x198 bytes, matching. Gauge `k`'s second bar (texture 0x3F0A; `alt`: its other half). */
void func_00249670(int k, u8 v, int alt)
{
    UnitGauges *g = &g_00732220;
    GaugeSides *st = (GaugeSides *)&g_00732508;
    u64 tex;
    u8 *b;
    GaugeSprite *q;
    float s, t;

    st->side[k] = v;
    st->time[k] = 10;
    if (alt == 0) {
        tex = func_00106C90(g_0068F0F0[0], 0x3F0A);
        BAR_PART(0, 0.0f, 0.0625f);
        BAR_PART(1, 0.0f, 0.0625f);
    } else {
        tex = func_00106C90(g_0068F0F0[0], 0x3F0A);
        BAR_PART(0, 0.0625f, 0.125f);
        BAR_PART(1, 0.0625f, 0.125f);
    }
}

/* 0x0024BA10, 0x94 bytes, matching. Draws the markers of the battle officers in play. */
#pragma push
#pragma opt_strength_reduction off
void func_0024BA10(int a)
{
    int k;

    for (k = 0; k < 0x8F; k++) {
        u32 f = *(u32 *)(g_00693970 + k * 0xC0 + 0x100C0 + 0xB8);

        if ((f & 0xC) == 0 && (f & 1) != 0 && (f & 0x8400) == 0)
            func_0024B330(a, k);
    }
}
#pragma pop
