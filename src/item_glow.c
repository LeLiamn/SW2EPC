/*
 * item_glow.c - pools behind the battle's hit effects and item drops: 0x40 glows of 0x20 bytes at
 * 0x00755060, 0x40 position slots of 0x10 bytes at 0x00755860 (used flags at 0x00755C60), and
 * the saved item drops (16 of 0x20 bytes at 0x00752F90) of the 16 items at 0x00753190 (0x1A0
 * bytes each). Probably part of ItemModel.c (whose name is used at 0x0024BCA0). Written so far:
 * parts of 0x0024BC60-0x0024F89C.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Glow record: +0x00 / +0x04 position pointers, +0x08 scale (1.0), +0x0C / +0x10 position slots
 * (0x40 = none), +0x14 its layer (0x30 = none), +0x1C its index, +0x1D in use, +0x1E fading,
 * +0x1F its effect group (0x10 = none).
 */

#define SW2E_FILE_ITEM_GLOW_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} IgBits8;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00755060[0x40][0x20];        /* the glows */
extern u8 g_00755860[0x40][0x10];        /* the position slots */
extern u8 g_00755C60[0x40];              /* their used flags */
extern u8 *g_00755020[0x10];             /* the glow effect groups */
extern u8 g_00752F90[0x10][0x20];        /* the saved item drops */
extern u8 g_00753190[0x10][0x1A0];       /* the items */
extern int g_0045D504;                   /* (small data) free glows */
extern u32 g_0045D508;                   /* (small data) the first free glow */
extern int g_0045D50C;                   /* (small data) free position slots */
extern u32 g_0045D510;                   /* (small data) the first free position slot */

void func_0011EB80(void *to, const void *from, int n);
void func_0024F850(u32 k);

/* A ground height query (func_001F2BF0). */
typedef struct {
    SW2E_PFIELD(u32 *) pos;
    u32 unknown_04[3];
    float ground;            /* +0x10 the ground height found */
    u32 unknown_14[11];
} GroundQuery;

typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16I;   /* a quadword (lq/sq copies) */

/* 0x0024E3C0, 0x74 bytes, matching. Drops item `kind` (value `v`) on the ground at `pos`. */
void func_0024E3C0(float v, int kind, u32 *pos)
{
    u8 out[16];
    struct {
        SW2E_PFIELD(u32 *) pos;
        u32 unknown_04[3];
        float ground;
        u32 unknown_14[7];
    } q;                     /* a 0x30-byte ground query here */
    Q16I p;
    u8 *it;

    v4_copy(&p, pos);
    SW2E_PSET(q.pos, p.w);
    func_001F2BF0((unsigned char *)(&q));
    *(float *)&p.w[1] = q.ground - 50.0f;
    it = func_0024CE50(q.ground, kind, p.w, (u32 *)out);
    if (it != 0)
        *(float *)(it + 0x198) = v;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0024E440, 0x68 bytes, matching. Clears the saved item drops. */
void func_0024E440(void)
{
    u8 *p = g_00752F90[0];
    int k;

    for (k = 0; k < 0x10; k++, p += 0x20) {
        *(int *)(p + 0x10) = 0x17;
        *(int *)(p + 0x14) = 0;
    }
}
#pragma pop

/* 0x0024E4B0, 0x9C bytes, matching. Saves the items lying around into save image `p`; its end. */
u8 *func_0024E4B0(u8 *p)
{
    int k;
    u8 *it;
    u8 *d;

    func_0024E440();
    it = g_00753190[0];
    d = g_00752F90[0];
    for (k = 0; k < 0x10; k++) {
        if (((IgBits8 *)(it + 0x19F))->f0) {
            *(u32 *)(d + 0x10) = it[0x19D];
            *(float *)(d + 0x14) = *(float *)(it + 0x198);
            v4_copy(d, it + 0x170);
        }
        it += 0x1A0;
        d += 0x20;
    }
    func_0011EB80(p, g_00752F90, 0x200);
    func_0024E440();
    return p + 0x200;
}

/* 0x0024E550, 0x64 bytes, matching. Drops again the items of saved list `d`. */
void func_0024E550(u8 *d)
{
    int k;
    u8 *p = d;

    for (k = 0; k < 0x10; k++, p += 0x20) {
        int kind = *(int *)(p + 0x10);

        if (kind < 0x17 && kind >= 0)
            func_0024E3C0(*(float *)(p + 0x14), kind, (u32 *)p);
    }
}

/* 0x0024E5C0, 0x94 bytes, matching. Takes a position slot (its number into `*k`; 0x40 when none). */
u8 *func_0024E5C0(u32 *k)
{
    u8 *p = 0;

    if (g_0045D510 < 0x40) {
        p = g_00755860[g_0045D510];
        g_00755C60[g_0045D510] = 1;
        g_0045D50C--;
        *k = g_0045D510;
        while (g_0045D510 < 0x40) {
            if (g_00755C60[g_0045D510] == 0)
                break;
            g_0045D510++;
        }
    } else {
        *k = 0x40;
    }
    return p;
}

/* 0x0024E660, 0x70 bytes, matching. Takes a glow. */
u8 *func_0024E660(void)
{
    u8 *g = 0;

    if (g_0045D508 < 0x40) {
        g = g_00755060[g_0045D508];
        g[0x1D] = 1;
        g_0045D504--;
        while (g_0045D508 < 0x40) {
            if (g_00755060[g_0045D508][0x1D] == 0)
                break;
            g_0045D508++;
        }
    }
    return g;
}

/* 0x0024E6D0, 0xB4 bytes, matching. Frees glow `g` (and its position slots and layer). */
void func_0024E6D0(u8 *g)
{
    if (g == 0)
        return;
    if (g[0x1D] == 0)
        return;
    g[0x1D] = 0;
    *(u32 *)(g + 0) = 0;
    *(u32 *)(g + 4) = 0;
    func_0024F850(*(u32 *)(g + 0xC));
    func_0024F850(*(u32 *)(g + 0x10));
    *(u32 *)(g + 0xC) = 0x40;
    *(u32 *)(g + 0x10) = 0x40;
    g[0x1E] = 0;
    *(float *)(g + 8) = 1.0f;
    g[0x1F] = 0x10;
    if (*(u32 *)(g + 0x14) < 0x30) {
        func_002A8030(*(u32 *)(g + 0x14));
        *(u32 *)(g + 0x14) = 0x30;
    }
    if (g_0045D508 >= g[0x1C])
        g_0045D508 = g[0x1C];
    g_0045D504++;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0024EA80, 0x108 bytes, matching. Resets the pools. */
void func_0024EA80(void)
{
    u32 k;

    g_0045D510 = 0;
    g_0045D50C = 0x40;
    for (k = 0; k < 0x40; k++)
        g_00755C60[k] = 0;
    g_0045D508 = 0;
    g_0045D504 = 0x40;
    for (k = 0; k < 0x40; k++) {
        u8 *g = g_00755060[k];

        func_00118850(g, 0x20);
        g[0x1C] = k;
        *(float *)(g + 8) = 1.0f;
        *(u32 *)(g + 0xC) = 0x40;
        *(u32 *)(g + 0x10) = 0x40;
        g[0x1E] = 0;
        g[0x1F] = 0x10;
        *(u32 *)(g + 0x14) = 0x30;
    }
    for (k = 0; k < 0x10; k++)
        g_00755020[k] = 0;
}
#pragma pop

/* 0x0024F850, 0x4C bytes, matching. Frees position slot `k`. */
void func_0024F850(u32 k)
{
    if (k < 0x40 && g_00755C60[k] != 0) {
        g_00755C60[k] = 0;
        if (g_0045D510 >= k)
            g_0045D510 = k;
        g_0045D50C++;
    }
}

extern u8 g_006A3A30[][0xC0];            /* the battle officers */
extern u8 g_00693970[];                  /* the game state (battle officers at +0x100C0) */
extern u8 *g_00754FE0[0x10];             /* the items' glow effects */
extern u8 g_00754B90[][0x30];            /* the item models */
extern int g_0045D4F8;                   /* (small data) their number */
#ifdef SW2E_PC
extern ps2ptr g_0045D4FC_a;                   /* (small data) the item model data */
#define g_0045D4FC ((u8 *)PS2_PTR(g_0045D4FC_a))
#define g_0045D4FC_SET(v) (g_0045D4FC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D4FC;
#define g_0045D4FC_a (*(ps2ptr *)&g_0045D4FC)
#define g_0045D4FC_SET(v) (g_0045D4FC = (v))
#endif
extern u8 g_00669D60[];
extern int g_00669F6C[];

void func_0024D3A0(int kind, u8 *u, int sound);

/* 0x0024BC60, 0x38 bytes, matching. Whether item kind `k` is one of 0x11-0x16. */
int func_0024BC60(int k)
{
    int v = 0;

    switch (k) {
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        v = 1;
        break;
    }
    return v;
}

extern unsigned long long g_0045D4F0;    /* (small data) the item textures (func_00107440) */
extern int g_0045D500;                   /* (small data) */
extern const char g_0043D518[];          /* this file's name, for the loader's messages */
extern float g_00752F50[4][4];           /* the items' turn per frame: 2 degrees about Y */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* stand-in for VU0 micro 0x70 */

/* 0x0024BCA0, 0x1EC bytes. Starts the items: their textures (LINKDATA 0x7EB) and models (0x7EA:
 * a count, then each model's offset), the 16 item slots, the saved drops, and the turn matrix
 * (the unit matrix kept in the scratchpad, turned by 2 degrees). */
void func_0024BCA0(void)
{
    u8 *tex;
    u32 *t;
    int k;

    tex = (u8 *)func_001026D0(1, 0x7EB, 0, 1, 0, 0, (const char *)g_0043D518, 0x72);
    g_0045D4F0 = func_00107440(tex, 0x28A0, 0x3FA3);
    func_00102EC0(tex);
    t = (u32 *)func_001026D0(1, 0x7EA, 0, 1, 0, 0, (const char *)g_0043D518, 0x7C);
    g_0045D4F8 = t[0];
    g_0045D4FC_SET((u8 *)t);
    for (k = 0; k < g_0045D4F8; k++) {
        if (func_0024BC60(k) == 0) {
            u32 *m = (u32 *)((u8 *)t + (t[1 + k] & ~3u));

            func_00148130(g_00754B90[k]);
            func_001482F0(m, g_00754B90[k], g_0045D4F0);
        }
    }
    for (k = 0; k < 0x10; k++) {
        u8 *it = g_00753190[k];

        func_0014F850(it);
        func_0014F8B0((u32 *)it, 0);
        it[0x19C] = (u8)k;
        it[0x19F] &= ~1;
        *(u32 *)(it + 0x198) = 0;
        it[0x19D] = 0x17;
        ((u32 *)g_00754FE0)[k] = 0;
    }
    func_0024E440();
    g_0045D500 = 0;
    vu0_rotate(g_00752F50, (float (*)[4])PS2_PTR(0x70000000), 0.034906585f);
}

/* 0x0024BE90, 0x90 bytes, matching. Frees the items and their models. */
void func_0024BE90(void)
{
    int k;
    u8 *m;

    func_0024E440();
    for (k = 0; k < 0x10; k++)
        func_0014F950(g_00753190[k]);
    m = g_00754B90[0];
    for (k = 0; k < g_0045D4F8; k++, m += 0x30)
        func_001483B0(m);
    func_00102EC0(g_0045D4FC);
    g_0045D4FC_SET(0);
}

/* 0x0024BF20, 0x34 bytes, matching. When resuming, drops the saved items again. */
void func_0024BF20(void)
{
    if ((*g_00669F6C) != 0)
        func_0024E550((u8 *)PS2_PTR(func_002EFB00(3)));
}

/* 0x0024C070, 0x54 bytes, matching. Removes item `k` (`it`). */
void func_0024C070(u8 *it, int k)
{
    *(u32 *)(it + 0x198) = 0;
    ((IgBits8 *)(it + 0x19F))->f0 = 0;
    it[0x19D] = 0x17;
    if (g_00754FE0[k] != 0)
        *(u32 *)(g_00754FE0[k] + 0x34) |= 0x800;
    g_00754FE0[k] = 0;
}

/* 0x0024C0D0, 0x168 bytes, matching. Removes the items lying on base `b`'s centre. */
void func_0024C0D0(u8 *b)
{
    int k;

    if (b == 0 || func_0034EE50(b) == 0)
        return;
    for (k = 0; k < 0x10; k++) {
        u8 *it = g_00753190[k];

        if (((IgBits8 *)(it + 0x19F))->f0) {
            float xy[2];
            u8 s[2], c[2];

            func_00191200(xy, it + 0x170);
            c[0] = (int)xy[0] / 5000;
            c[1] = (int)xy[1] / 5000;
            if (func_0034ECA0(c) == b) {
                s[0] = (int)xy[0] / 1000;
                s[1] = (int)xy[1] / 1000;
                if (func_00352CA0(s) != 0)
                    func_0024C070(it, k);
            }
        }
    }
}

/* 0x0024D070, 0x94 bytes. Drops item `kind` on the ground at `pos` (not kinds 0x11-0x16, nor in
 * the flagged modes), with a sound. */
void func_0024D070(int kind, u32 *pos)
{
    u32 p[4];
    GroundQuery q;
    u8 out[16];

    if (func_0024BC60(kind) != 0 || (*(u32 *)(g_00669D60 + 0x200) & 0x4000010) != 0)
        return;
    SW2E_PSET(q.pos, p);
    p[0] = pos[0];
    p[1] = pos[1];
    p[2] = pos[2];
    p[3] = pos[3];
    func_001F2BF0((unsigned char *)(&q));
    *(float *)&p[1] = q.ground - 50.0f;
    func_0024CE50(q.ground, kind, p, (u32 *)out);
    func_002A6910(8, 0, (u8 *)p);
}

/* 0x0024D110, 0xEC bytes. Heals battle officer `k + 2` by `v` (up to its most life). */
void func_0024D110(float v, int k)
{
    u8 *o = g_00693970 + 0x100C0 + (k + 2) * 0xC0;

    if ((*(u32 *)(o + 0xB8) & 1) != 0) {
        short *l = (short *)(o + 0x80);
        int n = (int)v + l[1];
        short w = n < l[0] ? n : l[0];

        l[1] = (l[0] < w ? l[0] : w) > 0 ? (l[0] < w ? l[0] : w) : 0;
        if (l[2] < l[1])
            l[2] = l[1];
    }
}

/* 0x0024D200, 0xD0 bytes. Fills its musou gauge by `v` (up to its most). */
void func_0024D200(float v, int k)
{
    u8 *o = g_006A3A30[k + 2];

    if ((*(u32 *)(o + 0xB8) & 1) != 0) {
        short most = *(short *)(o + 0x86);
        int n = (int)v + *(short *)(o + 0x88);

        if (n > most)
            n = most;
        if (n < 1)
            n = 0;
        *(short *)(o + 0x88) = n;
    }
}

/* 0x0024D2D0, 0xA4 bytes, matching. The gauge sound when actor `a`'s musou crosses a step (0x23B when it
 * reaches the top, else 0x248). */
void func_0024D2D0(short now, short before, short most, u8 *a)
{
    short step;
    int s;

    if (now == before)
        return;
    step = func_00271210(a);
    s = before / step;
    if (s != now / step)
        func_002A6D20(a[0x14E], s == most / step ? 0x23B : 0x248);
}

/* 0x0024D380, 0x1C bytes, matching. */
void func_0024D380(int kind, int model)
{
    func_0024D3A0(kind, (u8 *)PS2_PTR(model), 1);
}

/* ---- the items lying on the field each frame (0x0024C240) ---- */

int func_0016C070(void *u);
float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */
#define ITEMS ((u8 *)PS2_PTR(0x00753190))              /* 16 items of 0x1A0 bytes */
#define ITEM_SPIN ((const float *)PS2_PTR(0x00752F50)) /* the turn applied each frame */
#define UNITS_AT(k) ((u8 *)PS2_PTR(0x00574DE0 + (k) * 0x630))

/* 0x0024C240, 0x37C bytes. The items on the field: a player on foot or riding that comes within
 * 160 of one, at most 300 below it, takes it (func_0024D380 with the item's kind +0x19D) and it
 * goes (func_0024C070); each item turns (its matrix +0x120 by the turn at 0x752F50), bobs 20 up
 * and down around its height +0x190 with its timer, fades in its last 750 (+0x19E) and goes when
 * the timer +0x198 runs out. */
void func_0024C240(float dt)
{
    int i, p, r, c;

    for (i = 0; i < 0x10; i++) {
        u8 *it = ITEMS + i * 0x1A0;

        if ((it[0x19F] & 1) == 0)
            continue;
        for (p = 0; p < 2; p++) {
            u8 *u = UNITS_AT(p);
            u8 *mount = (u8 *)PS2_PTR(*(u32 *)(u + 0x288));
            float y, dx, dz;

            if ((u[0x198] & 2) == 0 || func_0016C070(u) != 0)
                continue;
            y = *(u32 *)(u + 0x288) != 0 ? *(float *)(mount + 0x44) : *(float *)(u + 0x94);
            y = y + *(float *)((u8 *)PS2_PTR(*(u32 *)(u + 0x114)) + 0x80);
            dx = *(float *)(u + 0x90) - *(float *)(it + 0x150);
            dz = *(float *)(u + 0x98) - *(float *)(it + 0x158);
            if (dx * dx + dz * dz < 25600.0f) {
                float h = *(float *)(it + 0x154) - y;

                if (-300.0f < h && h < 0.0f) {
                    func_0024D380(it[0x19D], PS2_ADDR(u));
                    func_0024C070(it, i);
                }
            }
        }
    }
    for (i = 0; i < 0x10; i++) {
        u8 *it = ITEMS + i * 0x1A0;
        float *m = (float *)(it + 0x120), old[16], t;

        if ((it[0x19F] & 1) == 0)
            continue;
        t = *(float *)(it + 0x198);
        for (r = 0; r < 16; r++)
            old[r] = m[r];
        for (r = 0; r < 4; r++)
            for (c = 0; c < 4; c++)
                m[r * 4 + c] = old[c] * ITEM_SPIN[r * 4] + old[4 + c] * ITEM_SPIN[r * 4 + 1]
                               + old[8 + c] * ITEM_SPIN[r * 4 + 2] + old[12 + c] * ITEM_SPIN[r * 4 + 3];
        *(float *)(it + 0x154) = vu0_sin((float)((int)t % 0x168 - 0xB4) * 3.1415927f / 180.0f) * 20.0f
                                 + *(float *)(it + 0x190) + 0.0f;
        t = *(float *)(it + 0x198) - dt;
        *(float *)(it + 0x198) = t;
        if (t < 750.0f)
            it[0x19E] = (u8)(u32)(t / 750.0f * 128.0f);
        else
            it[0x19E] = 0x80;
        if (*(float *)(it + 0x198) < 0.0001f)
            func_0024C070(it, i);
    }
}

/* ---- an item taken (0x0024D3A0) ---- */

void func_0033E290(int side, int v);
void func_0024D110(float v, int side);
void func_0024D200(float v, int side);
void func_0024D2D0(short old, short now, short max, unsigned char *u);
void func_00253A60(unsigned char *u);
void func_002539F0(unsigned char *u);
void func_00247FA0(int who, int what, int level);
void func_002F00F0(int who, int k);
void func_0035F7B0(int side, int k);
int func_0019CD70(int side, unsigned int v, int k);
void func_0019E1E0(int side);
void func_0019E820(void);
int func_0036DC80(int officer, int skill);
int func_0036DBA0(int officer, int skill);
void func_002A6D20(unsigned int who, int sound);

#define OFFICER_REC(i) ((u8 *)PS2_PTR(0x006A3A30 + (i) * 0xC0))
#define PLAYER_SET(side) ((u8 *)PS2_PTR(0x00669D60 + (side) * 0x48))

/* A gauge (life or musou) raised by `add`, up to `max`; none below 1. */
static short raise_gauge(short cur, int add, short max)
{
    int v = cur + add;
    short s, t;

    if (max < v)
        v = max;
    s = (short)v;
    t = max < s ? max : s;
    if (t < 1)
        return 0;
    return max < s ? max : s;
}

/* A player's timer raised to `v` frames (not lowered). */
static void raise_timer(u8 *set, u32 bit, int at, float v)
{
    u32 t = v < 2.1474836e+09f ? (u32)v : (u32)(int)(v - 2.1474836e+09f) | 0x80000000u;

    *(u32 *)(set + 0xA4) |= bit;
    if (*(u32 *)(set + at) < t)
        *(u32 *)(set + at) = t;
}

/* 0x0024D3A0, 0x1018 bytes. Unit `u` takes an item of kind `kind` (not 0x11-0x16: those are
 * taken elsewhere), with a sound when `sound`: the player's skills (0x1E: more from food,
 * 0x26: longer power-ups) set the strength; kinds 0-3 heal 20 / 50 / 100 / 200 life (4: all),
 * 5 / 6 fill the musou gauge (6 by the player's amount +0xC4), 7 fills both, 8 / 9 / 0xC are the
 * attack / defence / speed power-ups (a player's timer +0xAC / +0xB0 / +0xB8 of 1500 frames,
 * an officer's factor 2), 0xA / 0xB a shorter or longer invincibility (+0xB4), 0xD-0x10 the
 * player's points, 0x11-0x13 money, 0x14 / 0x16 weapons and items found, 0x15 a counter. Each
 * gets its notice (func_00247FA0) and, for a player, the gauge's number (func_0024D110 /
 * func_0024D200). */
void func_0024D3A0(int kind, u8 *u, int sound)
{
    int idx = *(short *)(u + 0x178);
    u8 *rec = OFFICER_REC(idx);
    int side, officer, level = 6;
    float boost = 1.0f, longer = 1.0f;
    short old, v, max;

    if (func_0024BC60(kind) != 0)
        return;
    if ((*(u32 *)(rec + 0xB8) & 4) != 0) {
        side = 0;
        officer = *(int *)PS2_PTR(0x00669DE8);
    } else if ((*(u32 *)(rec + 0xB8) & 8) != 0) {
        side = 1;
        officer = *(int *)PS2_PTR(0x00669E30);
    } else {
        side = 2;
        officer = 0x19F;
    }
    if (sound != 0)
        func_002A6D20(idx, 9);
    if (officer >= 0 && officer < 0x19F) {
        if ((kind == 0 || kind == 1 || kind == 2 || kind == 3 || (u32)(kind - 5) < 2)
            && func_0036DC80(officer, 0x1E) != 0) {
            boost = boost + (float)func_0036DBA0(officer, 0x1E) / (float)*(u8 *)PS2_PTR(0x004282AF);
            level = func_0036DBA0(officer, 0x1E) - 1;
        }
        if ((u32)(kind - 8) < 5 && func_0036DC80(officer, 0x26) != 0) {
            int k = func_0036DBA0(officer, 0x26);

            if (k == 4)
                level = 5;
            else if (k == 3)
                level = 4;
            else if (k == 2)
                level = 3;
            else if (k == 1)
                level = 1;
            longer = (float)func_0036DBA0(officer, 0x26) / (float)*(u8 *)PS2_PTR(0x004282EF) + 1.0f;
        }
    }
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3: {
        static const float heal[4] = { 20.0f, 50.0f, 100.0f, 200.0f };

        boost = boost * heal[kind];
        if (side != 2)
            func_0033E290(side, (int)boost);
        *(short *)(rec + 0x82) = raise_gauge(*(short *)(rec + 0x82), (int)boost, *(short *)(rec + 0x80));
        if (*(short *)(rec + 0x84) < *(short *)(rec + 0x82))
            *(short *)(rec + 0x84) = *(short *)(rec + 0x82);
        func_00247FA0(u[0x14E], kind, level);
        if (side != 2)
            func_0024D110(boost * 0.4f, side);
        break;
    }
    case 4:
        if (side != 2)
            func_0033E290(side, *(short *)(rec + 0x80) - *(short *)(rec + 0x82));
        *(short *)(rec + 0x84) = *(short *)(rec + 0x80);
        *(short *)(rec + 0x82) = *(short *)(rec + 0x80);
        func_00247FA0(u[0x14E], 4, level);
        if (side != 2)
            func_0024D110(boost * 200.0f * 0.4f, side);
        break;
    case 5:
    case 6:
        old = *(short *)(rec + 0x88);
        max = *(short *)(rec + 0x86);
        if (kind == 5)
            boost = boost * 20.0f;
        else
            boost = boost * (float)*(short *)(PLAYER_SET(side) + 0xC4);
        v = (short)(old + (int)boost < max ? old + (int)boost : max);
        *(short *)(rec + 0x88) = raise_gauge(old, (int)boost, max);
        func_00253A60(u);
        func_00247FA0(u[0x14E], kind, level);
        if (side != 2) {
            func_0024D200(boost * 0.4f, side);
            func_0024D2D0(old, v, *(short *)(rec + 0x86), u);
        }
        break;
    case 7:
        old = *(short *)(rec + 0x88);
        *(short *)(rec + 0x84) = *(short *)(rec + 0x80);
        *(short *)(rec + 0x82) = *(short *)(rec + 0x80);
        *(short *)(rec + 0x88) = *(short *)(rec + 0x86);
        func_00253A60(u);
        func_00247FA0(u[0x14E], 7, level);
        if (side != 2) {
            func_0024D110(boost * 200.0f * 0.4f, side);
            func_0024D200(boost * 200.0f * 0.4f, side);
            func_0024D2D0(old, *(short *)(rec + 0x86), *(short *)(rec + 0x86), u);
        }
        break;
    case 8:
    case 9:
        if (side == 2) {
            *(u32 *)(rec + (kind == 8 ? 0x98 : 0x9C)) = 0x40000000;   /* 2.0 */
            *(short *)(rec + 0xA4) = 0x5DC;
        } else {
            raise_timer(PLAYER_SET(side), kind == 8 ? 2 : 4, kind == 8 ? 0xAC : 0xB0, longer * 1500.0f);
        }
        *(u32 *)(rec + 0xBC) |= kind == 8 ? 0x8000000 : 0x10000000;
        func_00247FA0(u[0x14E], kind == 8 ? 8 : 10, level);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], kind == 8 ? 0 : 1);
        break;
    case 10:
    case 11:
        if (side != 2) {
            raise_timer(PLAYER_SET(side), 8, 0xB4, longer * (kind == 10 ? 250.0f : 500.0f));
            func_00247FA0(u[0x14E], kind == 10 ? 0xC : 0xD, level);
            func_0024D2D0(*(short *)(rec + 0x88), *(short *)(rec + 0x86), *(short *)(rec + 0x86), u);
            func_002539F0(u);
        }
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 3);
        break;
    case 0xC:
        if (side == 2) {
            rec[0xA9] = 1;
            *(short *)(rec + 0xA4) = 0x5DC;
        } else {
            raise_timer(PLAYER_SET(side), 0x10, 0xB8, longer * 1500.0f);
        }
        *(u32 *)(rec + 0xBC) |= 0x20000000;
        func_00247FA0(u[0x14E], 0xE, level);
        if (u[0x14E] < 2)
            func_002F00F0(u[0x14E], 2);
        break;
    case 0xD:
        func_0035F7B0(side, 5);
        func_00247FA0(side, 0x10, level);
        break;
    case 0xE:
        func_0035F7B0(side, 0x19);
        func_00247FA0(side, 0x11, level);
        break;
    case 0xF:
        func_0035F7B0(side, 0x32);
        func_00247FA0(side, 0x12, level);
        break;
    case 0x10:
        func_0035F7B0(side, 100);
        func_00247FA0(side, 0x13, level);
        break;
    case 0x11:
        if (side != 2)
            func_0019CD70(side, 0x32, 0);
        break;
    case 0x12:
        if (side != 2)
            func_0019CD70(side, 100, 0);
        break;
    case 0x13:
        if (side != 2)
            func_0019CD70(side, 200, 0);
        break;
    case 0x14:
        if (side != 2) {
            func_0019E1E0(side);
            func_00247FA0(u[0x14E], 0x1B, 6);
        }
        break;
    case 0x15:
        if (*(u8 *)PS2_PTR(0x005BD745) < 0xFF)
            *(u8 *)PS2_PTR(0x005BD745) += 1;
        break;
    case 0x16:
        if (side != 2) {
            func_0019E820();
            func_00247FA0(u[0x14E], 0x1B, 6);
        }
        break;
    }
}
