/*
 * field_particles.c - a field of 120 particles around the camera (0x002E84B0-0x002E88E4): their
 * set-up and VU1 packets, per player view. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly; VU0 code read with tools/vu0_c.py). Unknown functions and globals keep neutral
 * names (func_/g_ + address).
 */

#define SW2E_FILE_FIELD_PARTICLES_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 w[4]; } __attribute__((aligned(16))) FpQuad;   /* a quadword (lq / sq) */

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))                   /* (scratchpad) the random seed */
extern u8 g_00669D60[];                  /* the settings */
extern float g_005B4D84[];                /* the ground level the particles start from */
extern u32 g_0045D650[2], g_0045D658[2], g_0045D660[2];   /* (small data) per view */

/* The next random number under `n`. */
static inline u32 rnd_to(u32 n)
{
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    return (g_7000015C >> 0x10 & 0xFFFF) % n;
}
#define rnd() rnd_to(0xFFFF)

/* v4_scale, v4_sub with `out` worked out first. */
#ifndef SW2E_PC
static inline void v4_scale_a(void *out, const void *a, float k)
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
static inline void v4_sub_a(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#else
#define v4_sub_a(out, a, b) v4_sub(out, a, b)
#define v4_scale_a(out, a, k) v4_scale(out, a, k)
#endif

/* 0x002E84B0, 0x374 bytes, matching. Sets up the 120 particles in `p` (0x40 bytes each: a start point
 * within 500 of the origin at the ground level - 500, a second point moved from it along a random
 * downward-tilted direction by 0-1093.5) and their VU1 packets in the two halves of `pk` (0x30
 * bytes each: UNPACK header and the second point). */
void func_002E84B0(float *p, u8 *pk)
{
    float step[4], *dir;
    int i, h;
    float *e = p;

    for (i = 0; i < 0x78; i++, e += 0x10) {
        e[0] = 0.015259022f * (float)rnd() - 500.0f;
        e[2] = 0.015259022f * (float)rnd() - 500.0f;
        e[1] = g_005B4D84[0] - 500.0f;
        e[3] = 1.0f;
        v4_copy(e + 4, e);
        e[0xE] = e[1];
        e[8] = 0.00030518044f * (float)rnd();
        e[10] = 0.00015259022f * (float)rnd() - 5.0f;
        e[9] = 50.0f;
        e[0xB] = 0.0f;
        dir = e + 8;
        v4_normal(dir, dir);
        e[9] = 1.0f;
        v4_scale_a(step, dir, 4.5f * (float)rnd_to(0xF4));
        v4_add(e + 4, e + 4, step);
        e[0xC] = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        int k;
        u32 *w = (u32 *)(pk + i * 0x1680);

        e = p;
        for (k = 0; k < 0x78; k++, w += 0xC, e += 0x10) {
            w[0] = 0;
            w[1] = 0;
            w[2] = 0x13000000;
            w[3] = 0x6C010017;
            v4_copy(w + 4, e + 4);
            w[8] = 0;
            w[9] = 0;
            w[10] = 0;
            w[0xB] = 0x14000000;
        }
    }
}

/* 0x002E8830, 0xB8 bytes, matching. For each view (two with two players): its particles (0x1E00 bytes) and
 * packets (0x2D00 bytes) allocated and set up, its counter cleared. */
void func_002E8830(void)
{
    int n = (*(u32 *)(g_00669D60 + 0x200) & 2) != 0 ? 2 : 1, i;

    for (i = 0; i < n; i++) {
        g_0045D658[i] = PS2_ADDR(func_00102DB0(0x10, 0x1E00));
        g_0045D660[i] = PS2_ADDR(func_00102DB0(0x10, 0x2D00));
        func_002E84B0((float *)PS2_PTR(g_0045D658[i]), (u8 *)PS2_PTR(g_0045D660[i]));
        g_0045D650[i] = 0;
    }
}

#ifdef SW2E_PC
extern ps2ptr g_0073C480_a;              /* the view records in mode 0x100000 */
#else
extern u8 *g_0073C480[];
#define g_0073C480_a (*(ps2ptr *)g_0073C480)
#endif
extern u8 g_00730540[][0x10];            /* the views' ground points in that mode */
extern u8 g_005B4BC0[][0x240];           /* the player views (+0x1C0 eye, +0x1D0 target) */

/* 0x002E5C60, 0x1C bytes, matching. The ground's height under `pos` (0x001F2B70). */
float func_002E5C60(float *pos)
{
    return func_001F2B70((u8 *)pos);
}

/* 0x001D7740, 0x14 bytes, matching. View `v`'s ground point in mode 0x100000. */
u8 *func_001D7740(int v)
{
    return g_00730540[v];
}

/* 0x002E8980, 0x544 bytes, matching. Moves each view's particles by step `k`: they fall along their
 * direction around a point 1000 ahead of the eye (kept within 500 of it along x and z), restart
 * at the ground when 1000 below their start, and fade in with age (16 frames), out near the end
 * of their fall (50) and with the view's fade (120 frames in or out by 0x00190610's area flag 0x100
 * under the target). */
void func_002E8980(float k)
{
    int v, i;

    for (v = 0; v < 2; v++) {
        float m[4], c[4], x0, x1, z0, z1, step, x, z, fade, ground, *e;
        u8 *view;

        if (g_0045D658[v] == 0 || func_0036D7E0() != 0)
            continue;
        e = (float *)PS2_PTR(g_0045D658[v]);
        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0)
            view = (u8 *)PS2_PTR(g_0073C480_a) + v * 0x240;
        else
            view = g_005B4BC0[v];
        if (func_00190610(view + 0x1D0, 0x100) != 0) {
            g_0045D650[v]++;
            g_0045D650[v] = g_0045D650[v] > 0x78 ? 0x78 : g_0045D650[v];
        } else if (g_0045D650[v] != 0) {
            if (g_0045D650[v] > 4)
                g_0045D650[v] -= 4;
            else
                g_0045D650[v] = 0;
        }
        if (g_0045D650[v] != 0)
            fade = 128.0f * (1.0f - (float)g_0045D650[v] / 120.0f);
        else
            fade = 128.0f;
        v4_sub(c, view + 0x1D0, view + 0x1C0);
        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0)
            ground = *(float *)(func_001D7740(v) + 4);
        else
            ground = func_002E5C60((float *)(view + 0x1C0));
        c[1] = 0.0f;
        v4_normal(c, c);
        v4_scale(c, c, 1000.0f);
        v4_add(c, c, view + 0x1C0);
        x0 = c[0] - 500.0f;
        x1 = 500.0f + c[0];
        z0 = c[2] - 500.0f;
        z1 = 500.0f + c[2];
        step = 4.5f * k;
        for (i = 0; i < 0x78; i++, e += 0x10) {
            float end, left;

            v4_scale(m, e + 8, 4.5f * k);
            m[0] = 0.0f + m[0] + 1.5f * (e[8] * k);
            m[2] = 0.0f + m[2] + 1.5f * (e[10] * k);
            v4_add(e + 4, e + 4, m);
            if (e[0] < x0)
                e[0] += 1000.0f;
            else if (e[0] > x1)
                e[0] -= 1000.0f;
            if (e[2] < z0)
                e[2] += 1000.0f;
            else if (e[2] > z1)
                e[2] -= 1000.0f;
            if (e[4] < x0) {
                e[4] += 1000.0f;
                e[0xC] = 0.0f;
            } else if (e[4] > x1) {
                e[4] -= 1000.0f;
                e[0xC] = 0.0f;
            }
            if (e[6] < z0) {
                e[6] += 1000.0f;
                e[0xC] = 0.0f;
            } else if (e[6] > z1) {
                e[6] -= 1000.0f;
                e[0xC] = 0.0f;
            }
            e[1] = ground - 1000.0f;
            end = 1000.0f + e[0xE];
            if (e[5] > end) {
                v4_copy(e + 4, e);
                e[0xE] = e[5];
                e[0xC] = 0.0f;
            } else {
                e[0xC] += k;
            }
            e[0xD] = 128.0f * (e[0xC] / 16.0f);
            e[0xD] = e[0xD] > 128.0f ? 128.0f : e[0xD];
            left = end - e[5];
            if (50.0f > left) {
                e[0xD] = 128.0f * (left / 50.0f);
                e[0xD] = e[0xD] > 128.0f ? 128.0f : e[0xD];
            }
            e[0xD] = 0.0f > e[0xD] ? 0.0f : e[0xD];
            e[0xD] = fade > e[0xD] ? e[0xD] : fade;
        }
    }
}

/* ---- The weather of the battle (rain, wind) ---- */

extern int g_0045CFBC;                   /* (small data) the weather sound on */
extern int g_0045D448, g_0045D450, g_0045D454;   /* (small data) the gust state, the light reset, the fade state */
extern float g_0045D44C, g_0045D458;     /* (small data) the gust and sway phases */
extern int g_0045D464;                   /* (small data) the stage's look kind */
extern float g_0045D468[1];              /* (small data) per player: the fog ratio (the second is g_0045D46C) */
extern int g_0045D46C, g_0045D470, g_0045D48C;                /* (small data) */
extern float g_0045CD9C, g_0045CDA0;     /* (small data) */
extern u32 g_0045D460;                   /* (small data) the wind (address of two vectors) */
#define WIND() ((float *)PS2_PTR(g_0045D460))
extern float g_0040D830[4];
extern int g_0040DA20[];                 /* per look kind: the rain effect */
typedef struct { float v0, v1, v2, v3; } Fv4;
extern Fv4 g_0073DF50;                    /* the fade */
extern Fv4 g_0073DF60;                    /* the light direction */
extern Fv4 g_0073DF70;                    /* the flicker sway */
extern u32 g_0073DF40[16];
extern u32 g_0073E1E0[4];
extern float g_0073E000[2][4];           /* per player: the rain's point */
extern u32 g_0073E030[2][11], g_0073E090[2][5];
extern float g_0073EDB0[6][30][4];
extern u32 g_0073DFA0[10], g_0073DFD0[10];
extern u8 g_00574DE0[][0x630];           /* the players' battle units */

/* 0x002E6A50, 0x8 bytes, matching. */
int func_002E6A50(void)
{
    return g_0045CFBC;
}

/* 0x002E6A60, 0x8 bytes, matching. */
void func_002E6A60(int v)
{
    g_0045CFBC = v;
}

/* v4_copy with `out` worked out first. */
#ifndef SW2E_PC
static inline void v4_copy_a(void *out, const void *a)
{
    asm {
        .set noreorder
        lq $6, 0(a)
        sq $6, 0(out)
        .set reorder
    }
}
#else
#define v4_copy_a(out, a) v4_copy(out, a)
#endif

typedef struct {                         /* a battle unit's flag byte */
    u8 pad[0x198];
    signed char b0 : 1, rain : 1;
} UnitBits;

#pragma push
#pragma opt_unroll_loops on
/* 0x00216DF0, 0x3EC bytes. Starts the battle's weather: its state cleared, the wind (when the
 * stage has one: its second vector kept, its first made 3800 long; the weather sound by
 * g_0045D48C), then per player the rain effect at their unit pushed by the wind (looks 5 and 6,
 * not in game mode 2), and the drop tables (two times ten 16-byte slots from 0x0073F530 /
 * 0x0073F710). */
void func_00216DF0(void)
{
    u32 p, i, k;

    func_002E6A60(0);
    g_0040D830[0] = 50.0f;
    g_0045D468[0] = 0;
    g_0040D830[1] = 0.0f;
    g_0045D46C = 0;
    g_0040D830[2] = 0.0f;
    g_0045D448 = 0;
    g_0040D830[3] = 0.0f;
    g_0045D44C = 0;
    g_0073DF40[0] = 0;
    g_0045D458 = 0;
    g_0073DF40[1] = 0;
    g_0045D450 = 0;
    g_0073DF40[2] = 0;
    g_0073DF40[3] = 0;
    g_0073DF40[4] = 0;
    g_0073DF40[5] = 0;
    g_0073DF40[6] = 0;
    g_0073DF40[7] = 0;
    g_0073DF40[8] = 0;
    g_0073DF40[9] = 0;
    g_0073DF40[10] = 0;
    g_0073DF40[11] = 0;
    g_0073DF40[12] = 0;
    g_0073DF40[13] = 0;
    g_0073DF40[14] = 0;
    g_0073DF40[15] = 0;
    g_0045CD9C = 1.0f;
    g_0045CDA0 = 2.0f;
    g_0045D454 = 0;
    if (g_0045D460 != 0) {
        *(int *)PS2_PTR(0x70000D60) = 2;
        g_0045D470 = 0;
        v4_copy_a(g_0073E1E0, WIND() + 4);
        if ((u32)(g_0045D48C - 2) < 2) {
            func_002E6A60(1);
            func_002E5ED0();
        } else if (func_002E6A50() != 0) {
            func_002E6A60(0);
        }
        v4_normal(WIND(), WIND());
        v4_scale(WIND(), WIND(), 3800.0f);
    }
    for (p = 0; p < 2; p++) {
        u32 fl = p == 0 ? 0x40 : 0x80;

        for (i = 0; i < 5; i++)
            g_0073E090[p][i] = 0;
        for (i = 0; i < 11; i++)
            g_0073E030[p][i] = 0;
        if (((UnitBits *)g_00574DE0[p])->rain) {
            float *u = (float *)(g_00574DE0[p] + 0x40);

#ifdef SW2E_PC
            static float none[4];        /* (the original reads PS2 address 0 without wind) */

            v4_add(g_0073E000[p], u, g_0045D460 != 0 ? WIND() : none);
#else
            v4_add(g_0073E000[p], u, WIND());
#endif
            g_0073E000[p][3] = 1.0f;
            if (*(int *)(g_00669D60 + 0x58) != 2 && g_0045D464 >= 5 && g_0045D464 < 7) {
                *(int *)PS2_PTR(0x70000D60) = 4;
                g_0073E090[p][2] = PS2_ADDR(func_001C8340(g_0040DA20[g_0045D464], (u8 *)g_0073E000[p],
                                                          0, fl | 0x80009));
                *(int *)PS2_PTR(0x70000D60) = 0;
            }
        }
    }
    for (k = 0; k < 10; k++) {
        g_0073DFD0[k] = PS2_ADDR(g_0073EDB0[4][k]);
        g_0073DFA0[k] = PS2_ADDR(g_0073EDB0[5][k]);
    }
}
#pragma pop

/* ---- The weather each frame: gusts, the lighting fade, area effects, lightning, fog ---- */

/* Thirty light entries in six colour arrays of 0x1E0 bytes: the base values, their per-frame
 * steps and what is used this frame (arrays 0-2 colours up to 2.0, 3 the bytes, 5 up to 255). */
extern float g_0073F8F0[6][30][4], g_0073E270[6][30][4];
extern int g_007404B0[30];               /* per entry: a change running */
extern float g_0073E160[30], g_0073E0E0[30];   /* per entry: its progress and its rate */
extern u8 g_0073E1F0[30][4];             /* per entry: array 3 as bytes (x 128) */
extern u8 g_0073E020[10];                /* per entry: flickers (the gust added) */
extern float g_0073E0C0[2][4];           /* per player: the area effects' point */
extern float g_0040DB30[4];              /* the wind with the gust */
extern float g_0040DB40[4];              /* the lightning's offset */
extern int g_0040D840[11];               /* per area effect: its effect (0x18B none) */
extern u32 g_0040D870[11];               /* per area effect: its flags */
extern float g_0040D960[27];             /* per stage look: the fog */
extern int g_0073C790[];                 /* the current event scene */
extern int g_0045D478[2], g_0045D480[2]; /* (small data) entries 10 and 20 toggles */
extern float g_0045CDA8;                 /* (small data) light entry 0's alpha */

#define DF ((float *)g_0073DF40)         /* +0 gust, +0x10 fade, +0x20 light, +0x30 flicker */

float func_00136C88(float x);            /* sinf */
float func_001F2B70(u8 *pos);
u8 *func_001C7F30(int k, float *pos, float *rot, u32 f);

/* An angle brought back to (-pi, pi]. */
static inline float wrap_pi(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* The area effect in slot `slot` of player `p` (an effect object's address): stopped. */
static inline void stop_effect(u32 *slot)
{
    if (*slot != 0) {
        u8 *e = (u8 *)PS2_PTR(*slot);

        *(u32 *)(e + 0x34) &= ~1u;
        *slot = 0;
    }
}

/* Player `p`'s effect point: `pos` on the ground. */
static inline void ground_point(int p, float *pos)
{
    v4_copy(g_0073E0C0[p], pos);
    g_0073E0C0[p][1] = func_001F2B70((u8 *)pos);
}


/* v4_add with the order of the arguments the original has. */
#ifndef SW2E_PC
static inline void v4_add_by(const void *a, void *out, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#else
#define v4_add_by(a, out, b) v4_add(out, a, b)
#endif

/* It rains on battle unit `i` (its flag bit 1). */
static inline int unit_in_rain(int i)
{
    UnitBits *u = (UnitBits *)g_00574DE0[i];

    return u->rain;
}

/* Sets a vector (from its last part). */
static inline void v4_set(float *o, float w, float z, float y, float x)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
    o[3] = w;
}

/* Two times in a hundred. */
static inline int rare(void)
{
    int hit;

    if (rnd_to(100) <= 1)
        hit = 1;
    else
        hit = 0;
    return hit;
}

typedef struct {                         /* a player view's flag byte */
    signed char b0 : 1, b1 : 1, indoors : 1;
} ViewBits;

/* Player `p`'s fog `fog` (the stage look's: `aim`): the far plane and the fog ratio. */
static inline void set_fog(int p, float fog, float aim)
{
    u8 *v = g_005B4BC0[p];

    *(float *)(v + 0x238) = fog;
    if (((ViewBits *)(v + 0x230))->indoors)
        *(float *)(v + 0x23C) = 4500.0f * fog;
    else
        *(float *)(v + 0x23C) = 10000.0f * fog;
    if (aim >= 1.0f)
        g_0045D468[p] = 0.0f;
    else
        g_0045D468[p] = 1.0f - (fog - aim) / (1.0f - aim);
}

/* 0x00215F70, 0xA14 bytes, matching. Player `p`'s weather (unit `u`; their point is the unit's, or the
 * event camera's in event battles not in scene 0xB6). Outside event battles: area effects 1-9
 * where the point's area has bit 8+k (7 not while settings bit 1), started or stopped; in
 * thunder (weather 3, one player) a 2% x 2% chance of a lightning strike at the point turned by
 * -45..45 degrees (the light then flashes and the strike's sound plays); effect 0x114 while
 * the unit's light entry flickers. Then the point on the ground, the rain point (unit + wind),
 * light entry 0's alpha, and the fog moved by 0.005 toward the stage look's fog (slot 7 on) or 1.0,
 * with the far plane (4500 or 10000) and the fog ratio. */
void func_00215F70(int p, u8 *u)
{
    u32 area = 0x100;
    int id;
    u32 k;
    u32 fl;
    float *pos;
    int stage;
    u32 look;

    if (p == 0)
        fl = 0x40;
    else
        fl = 0x80;
    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0 && g_0073C790[0] != 0xB6)
        pos = (float *)func_001D7740(p);
    else
        pos = (float *)(u + 0x40);
    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0) {
        if (g_0045D48C == 0 || g_0045D48C == 1) {
            for (k = 1; k < 10; k++) {
                int in;

                id = g_0040D840[k];

                if (id == 0x18B)
                    continue;
                if (k == 7 && (*(u32 *)(g_00669D60 + 0x200) & 2) != 0)
                    in = 0;
                else
                    in = func_00190610(pos, area << k);
                if (in != 0) {
                    if (g_0073E030[p][k] == 0) {
                        *(int *)PS2_PTR(0x70000D60) = 2;
                        ground_point(p, pos);
                        g_0073E030[p][k] = PS2_ADDR(func_001C8340(id, (u8 *)g_0073E0C0[p], 0,
                                                                  fl | 0x31 | g_0040D870[k]));
                    }
                } else {
                    stop_effect(&g_0073E030[p][k]);
                }
            }
        } else if (g_0045D48C == 3 && (*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0
                   && !unit_in_rain(1) && rare() && rare()) {
            float rot[4], m[4][4], off[4];
            u32 h;

            *(FpQuad *)off = *(FpQuad *)g_0040DB40;
            v4_set(off, g_0040DB40[3], g_0040DB40[2], g_0040DB40[1], g_0040DB40[0]);
            v4_set(off, g_0040DB40[3], g_0040DB40[2], g_0040DB40[1], g_0040DB40[0]);
            *(int *)PS2_PTR(0x70000D60) = 4;
            v4_copy(rot, PS2_PTR(0x700000C0));
            rot[1] = 3.1415927f * ((float)(int)rnd_to(90) - 45.0f) / 180.0f;
            func_001C7F30(0x12A, g_0073E0C0[p], rot, fl | 0x80020);
            m4_turn_y(m, PS2_PTR(0x70000000), rot[1]);
            m4_apply(off, m, off);
            g_0045D450 = 1;
            g_0045CDA0 = 0.0f;
            g_0045D454 = 0;
            v4_scale(g_0073DF40 + 8, off, -1.0f);
            DF[9] = 0.0f;
            v4_normal(g_0073DF40 + 8, g_0073DF40 + 8);
            v4_add(off, g_0073E0C0[p], off);
            h = func_002A6910(0x60B, 0, (u8 *)off);
            if (h != 0x107)
                func_002A5A60(h, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
        }
        if (g_0073E020[u[0xED]] != 0) {
            if (g_0073E030[p][10] == 0) {
                *(int *)PS2_PTR(0x70000D60) = 2;
                ground_point(p, pos);
                g_0073E030[p][10] = PS2_ADDR(func_001C8340(0x114, (u8 *)g_0073E0C0[p], 0,
                                                           fl | 0x31 | g_0040D870[10]));
                if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0 && g_0073E030[p][10] != 0)
                    func_001C8E80((u8 *)PS2_PTR(g_0073E030[p][10]));
            }
        } else {
            stop_effect(&g_0073E030[p][10]);
        }
    }
    ground_point(p, pos);
#ifdef SW2E_PC
    {
        static float none[4];            /* (the original reads PS2 address 0 without wind) */

        v4_add(g_0073E000[p], u + 0x40, g_0045D460 != 0 ? WIND() : none);
    }
#else
    v4_add_by(u + 0x40, g_0073E000[p], WIND());
#endif
    g_0045CDA8 = g_0073EDB0[3][0][3];
    if (*(int *)(g_00669D60 + 0x58) == 2)
        stage = ((int *)(g_00669D60 + 0x60))[*(int *)(g_00669D60 + 0x238) % 5];
    else
        stage = *(int *)(g_00669D60 + 0x60);
    if (*(int *)(g_00669D60 + 0x58) == 2)
        stage = 0x54;
    else if (*(int *)(g_00669D60 + 0x58) == 3)
        stage = 0x55;
    look = *(u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694)) + stage * 100 + 2);
    if (look <= 0x1A) {
        float fog = *(float *)(g_005B4BC0[p] + 0x238), aim = 1.0f;

        if (look <= 0x1A)
            aim = g_0040D960[look];
        if (g_0073E030[p][7] != 0) {
            if (fog > aim) {
                fog = f_max(fog - 0.005f, aim);
                set_fog(p, fog, aim);
            }
        } else if (fog < 1.0f) {
            fog += 0.005f;
            fog = f_min(fog, 1.0f);
            set_fog(p, fog, aim);
        }
    }
    *(int *)PS2_PTR(0x70000D60) = 0;
}

/* Light entry `i` flickers (only the first ten can). */
static inline int light_flickers(int i)
{
    int on = 0;

    if (i < 10)
        on = g_0073E020[i];
    return on;
}

typedef enum { ENTRY_0, ENTRY_LAST = 29 } Entry;   /* an entry's number (an enum: its loops test at the start) */

/* v4_scale with the address of `out` worked out last. */
#ifndef SW2E_PC
static inline void v4_scale_late(void *out, const void *a, float k)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        mfc1 $8, k
        qmtc2 $8, vf2
        vmulx.xyzw vf3, vf1, vf2x
        .set reorder
    }
    asm {
        .set noreorder
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#else
#define v4_scale_late(out, a, k) v4_scale(out, a, k)
#endif

/* The angles a + b and a * b, wrapped. */
static inline float wrap_sum(float a, float b)
{
    a = a + b;
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}
static inline float wrap_mul(float a, float b)
{
    return wrap_pi(a * b);
}
typedef enum { SIDE_0, SIDE_1 } LightSide;   /* which of the two switched lights */

/* 0x002171E0, 0x9E0 bytes, matching. The weather each frame: the lighting fade-in (1 - t^2 over 15
 * frames, again after a 0.75 flash), the flicker sway, the gust (a sine of the gust phase times
 * a random rate 4-16, each gust started when the phase crosses 0) added to the wind; the
 * thirty light entries stepped while changing (entries 10 and 20 then toggle their states), the
 * colours used this frame (flickering ones get the sway; others with the fade, the light
 * direction blended back to the stage's; else copied once after a flash or while changing);
 * then each player's weather (0x00215F70). */
void func_002171E0(void)
{
    float fade, sq;                      /* (fade: only used when set) */
    Entry i;

    if (g_0045CDA0 < 1.0f) {
        if (g_0045D454 == 0 && g_0045CDA0 > 0.75f) {
            g_0045CDA0 = 0.0f;
            g_0045D454 = 1;
        }
        sq = g_0045CDA0 * g_0045CDA0;
        fade = f_min(1.0f, 1.0f - sq);
        fade = f_max(0.0f, fade);
        g_0073DF50.v0 = fade;
        g_0073DF50.v1 = fade;
        g_0073DF50.v2 = fade;
        g_0045CDA0 += 0.06666666f;
    }
    g_0045D458 = wrap_sum(0.028571429f, g_0045D458);
    g_0073DF70.v0 = 0.078125f * func_00136C88(g_0045D458);
    g_0045D44C = wrap_sum(0.028571429f, g_0045D44C);
    if (g_0045D448 == 0 && (int)wrap_pi(g_0045D44C * g_0045CD9C) == 0) {
        g_0045D448 = 1;
        g_0045CD9C = 0.0f + 4.0f + 0.00018310826f * (float)rnd();
        g_0045D44C = 0.0f;
    } else if (g_0045D448 == 1 && wrap_pi(g_0045D44C * g_0045CD9C) >= 1.5707964f) {
        g_0045D448 = 0;
    }
    ((Fv4 *)g_0073DF40)[0].v0 = 20.0f * func_00136C88(wrap_mul(g_0045D44C, g_0045CD9C));
    v4_add(g_0040DB30, g_0040D830, &((Fv4 *)g_0073DF40)[0]);

    for (i = 0; i < 30; i++) {
        if (g_007404B0[i] != 0) {
            float *c, *d;

            g_0073E160[i] += g_0073E0E0[i];
            c = g_0073EDB0[0][i];
            d = g_0073F8F0[0][i];
            v4_add(c, d, c);
            v4_add(c + 0x78, d + 0x78, c + 0x78);
            v4_add(c + 0xF0, d + 0xF0, c + 0xF0);
            v4_add(c + 0x168, d + 0x168, c + 0x168);
            v4_add(c + 0x1E0, d + 0x1E0, c + 0x1E0);
            v4_add(c + 0x258, d + 0x258, c + 0x258);
            g_0073E1F0[i][0] = (int)(128.0f * c[0x168]);
            g_0073E1F0[i][1] = (int)(128.0f * c[0x169]);
            g_0073E1F0[i][2] = (int)(128.0f * c[0x16A]);
            g_0073E1F0[i][3] = (int)(128.0f * c[0x16B]);
            if (g_0073E160[i] >= 0.99f) {
                g_007404B0[i] = 0;
                if (i == 10 || i == 20) {
                    LightSide t;

                    if (i == 10)
                        t = 0;
                    else
                        t = 1;
                    if (g_0045D478[t] == 1) {
                        g_0045D478[t] = 0;
                        g_0045D480[t] = 3;
                    } else {
                        g_0045D478[t] = 1;
                    }
                }
            }
        }
        if (light_flickers(i)) {
            u32 k;

            for (k = 0; k < 6; k++)
                v4_add(g_0073E270[k][i], g_0073EDB0[k][i], &g_0073DF70);
        } else if (g_0045CDA0 < 1.0f) {
            float *c = g_0073EDB0[0][i], *o, tmp[4], v, d0, d1, d2;

            d0 = g_0073DF50.v0;
            v = f_min(2.0f, d0 + c[0]);
            o = g_0073E270[0][i];
            o[0] = v;
            d1 = g_0073DF50.v1;
            o[1] = f_min(2.0f, d1 + c[1]);
            d2 = g_0073DF50.v2;
            o[2] = f_min(2.0f, d2 + c[2]);
            o[0x78] = f_min(2.0f, c[0x78] + d0);
            o[0x79] = f_min(2.0f, c[0x79] + d1);
            o[0x7A] = f_min(2.0f, c[0x7A] + d2);
            o[0xF0] = f_min(2.0f, c[0xF0] + d0);
            o[0xF1] = f_min(2.0f, c[0xF1] + d1);
            o[0xF2] = f_min(2.0f, c[0xF2] + d2);
            o[0x258] = f_min(255.0f, 0.0f + c[0x258] + 128.0f * d0);
            o[0x259] = f_min(255.0f, 0.0f + c[0x259] + 128.0f * d1);
            o[0x25A] = f_min(255.0f, 0.0f + c[0x25A] + 128.0f * d2);
#ifdef SW2E_PC
            if (g_0045D460 != 0)         /* (the original writes PS2 address 0x10 without wind) */
#endif
            {
                v4_scale(WIND() + 4, &g_0073DF60, fade);
                v4_scale_late(tmp, g_0073E1E0, 1.0f - fade);
                v4_add(WIND() + 4, tmp, WIND() + 4);
                v4_normal(WIND() + 4, WIND() + 4);
            }
        } else if (g_0045D450 != 0) {
            float *o = g_0073E270[0][i], *c = g_0073EDB0[0][i];

            g_0045D450 = 0;
            v4_copy(o, c);
            v4_copy(o + 0x78, c + 0x78);
            v4_copy(o + 0xF0, c + 0xF0);
            v4_copy(o + 0x258, c + 0x258);
#ifdef SW2E_PC
            if (g_0045D460 != 0)
#endif
                v4_copy(WIND() + 4, g_0073E1E0);
        } else if (g_007404B0[i] != 0) {
            u32 k;

            for (k = 0; k < 6; k++)
                v4_copy(g_0073E270[k][i], g_0073EDB0[k][i]);
        }
    }
    for (i = 0; i < 2; i++)
        if (((UnitBits *)g_00574DE0[i])->rain)
            func_00215F70(i, g_00574DE0[i]);
}

/* 0x00217F40, 0x124 bytes, matching. Starts light entry i fading toward the light's colour (+0x20 of
 * the wind / light record): steps of 0.008 of it in arrays 0-3, of 128 times it in arrays 4-5;
 * marked switched. */
void func_00217F40(int i)
{
    float *c, r, bytes[4];

    g_0073E160[i] = 0.0f;
    g_0073E0E0[i] = 0.008f;
    g_007404B0[i] = 1;
    r = g_0073E0E0[i];
    c = (float *)PS2_PTR(g_0045D460) + 8;
    v4_scale(g_0073F8F0[0][i], c, r);
    v4_scale(g_0073F8F0[1][i], c, r);
    v4_scale(g_0073F8F0[2][i], c, r);
    v4_scale(g_0073F8F0[3][i], c, r);
    v4_scale(bytes, c, 128.0f);
    v4_scale(g_0073F8F0[4][i], bytes, r);
    v4_scale(g_0073F8F0[5][i], bytes, r);
    g_0073E020[i] = 1;
}

/* 0x00218710, 0x78 bytes, matching. Sets light entry 0's base colour (array 3) to (r, g, b, a), with its
 * bytes (x 128) and the alpha kept in g_0045CDA8. */
void func_00218710(float r, float g, float b, float a)
{
    float *c = g_0073EDB0[3][0];

    g_0073E1F0[0][0] = (int)(128.0f * r);
    g_0073E1F0[0][1] = (int)(128.0f * g);
    g_0073E1F0[0][2] = (int)(128.0f * b);
    g_0073E1F0[0][3] = (int)(128.0f * a);
    c[0] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
    g_0045CDA8 = a;
}

/* ---- The short-lived battle objects (two active lists, a free list) ---- */

extern u32 g_0045D4E4;                   /* (small data) the pool (an address) */
extern u8 g_0045D4D8[5];                 /* (small data) per slot: frames since used (0xFF free) */
extern int g_0045D4E0;                   /* (small data) slots in use */

#define W(a) (*(u32 *)PS2_PTR(a))

/* 0x00246680, 0x90 bytes, matching. Ages the five slots: one after 50 frames is free again. */
static void func_00246680(void)
{
    u32 i;

    for (i = 0; i < 5; i++) {
        u8 *s = &g_0045D4D8[i];

        if (*s != 0xFF) {
            (*s)++;
            if (!((float)*s < 50.0f)) {
                *s = 0xFF;
                g_0045D4E0--;
            }
        }
    }
}

/* Steps one active list (head at `list`): each object's class (+0xC) step function (+8, with
 * `dt`); a finished object gets its end function (+4), leaves the list (+0 its list, +4 / +8
 * previous / next) and goes back to the pool's free list. */
static inline void step_list(u32 list, float dt)
{
    u32 o = W(list);

    while (o != 0) {
        u32 next;

#ifdef SW2E_PC
        if (((int (*)(float, u8 *))PS2_FUNC(W(W(o + 0xC) + 8)))(dt, (u8 *)PS2_PTR(o)) != 0) {
#else
        if (((int (*)(u8 *, float))W(W(o + 0xC) + 8))((u8 *)o, dt) != 0) {   /* (same registers) */
#endif
            if (W(W(o + 0xC) + 4) != 0)
                ((void (*)(u8 *))PS2_FUNC(W(W(o + 0xC) + 4)))((u8 *)PS2_PTR(o));
            next = W(o + 8);
            if (W(o + 4) == 0)
                W(W(o)) = next;
            else
                W(W(o + 4) + 8) = next;
            if (W(o + 8) == 0)
                W(W(o) + 4) = W(o + 4);
            else
                W(W(o + 8) + 4) = W(o + 4);
            W(o + 8) = W(g_0045D4E4);
            W(g_0045D4E4) = o;
            o = next;
        } else
            o = W(o + 8);
    }
}

/* Ends every object of the active list at `list` (its end function), each back to the free
 * list. */
static inline void end_list(u32 list)
{
    u32 o = W(list);

    while (o != 0) {
        u32 cls = W(o + 0xC), next;

        if (W(cls + 4) != 0)
            ((void (*)(u8 *))PS2_FUNC(W(cls + 4)))((u8 *)PS2_PTR(o));
        next = W(o + 8);
        if (W(o + 4) == 0)
            W(W(o)) = next;
        else
            W(W(o + 4) + 8) = next;
        if (W(o + 8) == 0)
            W(W(o) + 4) = W(o + 4);
        else
            W(W(o + 8) + 4) = W(o + 4);
        W(o + 8) = W(g_0045D4E4);
        W(g_0045D4E4) = o;
        o = next;
    }
}

/* 0x00245570, 0x144 bytes, matching. Ends all the objects of pool `pool` (both active lists). */
void func_00245570(u8 *pool)
{
    end_list(PS2_ADDR(pool) + 0x10);
    end_list(PS2_ADDR(pool) + 0x18);
}

extern int g_0074F700[];                 /* the battle objects' pool */

/* 0x00247AF0, 0x24 bytes, matching. Empties the battle objects: the pool back at 0x0074F700. */
void func_00247AF0(void)
{
    g_0045D4E4 = PS2_ADDR(g_0074F700);
    func_00245520(g_0074F700);
}

/* 0x00247250, 0x1B4 bytes, matching. Steps the battle objects (both lists, by the scratchpad frame step),
 * then ages the slots. */
void func_00247250(void)
{
    float dt = *(float *)PS2_PTR(0x70000878);

    step_list(g_0045D4E4 + 0x10, dt);
    step_list(g_0045D4E4 + 0x18, dt);
    func_00246680();
}

u32 func_001FF100(u32 id, int k);

/* 0x002477B0, 0xA0 bytes, matching. Draws the battle objects of the first active list: each object's
 * class (+0xC) draw function (+0xC), for bank 4 only those whose unit (+0x14, its +0x54 id)
 * has value 3 (0x001FF100 kind 4). */
void func_002477B0(void)
{
    u32 bank = *(u32 *)PS2_PTR(0x70000888), o;

    for (o = W(g_0045D4E4 + 0x10); o != 0; o = W(o + 8)) {
        u32 fn = W(W(o + 0xC) + 0xC);
        u8 c = (u8)func_001FF100(*(u16 *)PS2_PTR(W(o + 0x14) + 0x54), 4);

        if (fn != 0 && (bank != 4 || c == 3))
            ((void (*)(u8 *))PS2_FUNC(W(W(o + 0xC) + 0xC)))((u8 *)PS2_PTR(o));
    }
}

/* 0x002E88F0, 0x90 bytes, matching. Frees both players' particle field buffers. */
void func_002E88F0(void)
{
    int p;

    for (p = 0; p < 2; p++) {
        if (g_0045D658[p] != 0) {
            func_00102EC0((u8 *)PS2_PTR(g_0045D658[p]));
            g_0045D658[p] = 0;
        }
        if (g_0045D660[p] != 0) {
            func_00102EC0((u8 *)PS2_PTR(g_0045D660[p]));
            g_0045D660[p] = 0;
        }
        g_0045D650[p] = 0;
    }
}

/* ---- The particles drawn (0x002E8ED0-0x002E983C) ---- */

extern unsigned long long g_0040C5A0[];   /* the particles' TEX0 */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;              /* (small data) the camera */
#define FP_CAM ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define FP_CAM g_0045D2C0
#endif
#define FP_PACKET (*(u32 *)PS2_PTR(0x70000158))      /* (scratchpad) the frame's packet */
#define FP_PLAYER (*(u32 *)PS2_PTR(0x70000150))      /* (scratchpad) the player drawn */

#ifndef SW2E_PC
extern u8 g_003FF920[];                   /* the particles' VU1 microcode chain */
#endif

/* 0x002E8ED0, 0xA0 bytes, matching. Copies view `v`'s particles' second points (+0x10, w from +0x34) into
 * their packets of the player drawn. */
void func_002E8ED0(int v)
{
    int i;
    u8 *s = (u8 *)PS2_PTR(g_0045D658[v]);
    u8 *d = (u8 *)PS2_PTR(g_0045D660[v]);

    for (i = 0; i < 0x78; i++, s += 0x40) {
        v4_copy(d + FP_PLAYER * 0x1680 + i * 0x30 + 0x10, s + 0x10);
        *(float *)(d + FP_PLAYER * 0x1680 + i * 0x30 + 0x1C) = *(float *)(s + 0x34);
    }
}

/* 0x002E8F70, 0x48 bytes, matching. A DMA call to the particles' VU1 microcode chain 0x003FF920. */
void func_002E8F70(void)
{
#ifdef SW2E_PC
    u32 *w = (u32 *)PS2_PTR(FP_PACKET);

    w[0] = 0x50000000;
    w[1] = 0x003FF920;
    FP_PACKET = PS2_ADDR(w + 2);
    w = (u32 *)PS2_PTR(FP_PACKET);
    FP_PACKET = PS2_ADDR(w + 1);
    *w = 0x13000000;
    w = (u32 *)PS2_PTR(FP_PACKET);
    FP_PACKET = PS2_ADDR(w + 1);
    *w = 0;
#else
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;

    w[0] = 0x50000000;
    w[1] = (u32)g_003FF920;
    *c = w + 2;
    *(*c)++ = 0x13000000;
    *(*c)++ = 0;
#endif
}

/* Appends a DMA tag, a VIF word to the frame's packet (SP 0x158). */
#ifdef SW2E_PC
#define FP_WORD(v) (FP_PACKET += 4, *(u32 *)PS2_PTR(FP_PACKET - 4) = (v))
#define FP_PUT2(a, b) (FP_WORD(a), FP_WORD(b))
#else
#define FP_AT (*(u32 **)0x70000158)
#define FP_WORD(v) (*FP_AT++ = (v))
#define FP_PUT2(a, b)                                   \
    do {                                                \
        u32 *w_ = FP_AT;                                \
                                                        \
        w_[0] = (a);                                    \
        w_[1] = (b);                                    \
        FP_AT = w_ + 2;                                 \
    } while (0)
#endif
#define FP_TAG(v) FP_PUT2(v, 0)

/* Appends the GIF tag / A+D quadword (lo, hi). */
static inline void fp_tag(unsigned long long lo, unsigned long long hi)
{
    unsigned long long *q = (unsigned long long *)PS2_PTR(FP_PACKET);

    q[0] = lo;
    q[1] = hi;
    FP_PACKET = PS2_ADDR(q + 2);
}

extern float g_00413DA0[4][4], g_00413DE0[4][4];   /* the particles' VU1 constant tables */

/* 0x002E8FC0, 0x130 bytes, matching. The particles' VU1 constants (10 quadwords to address 0): the
 * tables 0x00413DA0 and 0x00413DE0 (4 quadwords each), the colour 0x80 x 4, their GIF tag. */
void func_002E8FC0(void)
{
    u8 *w;
    int i;

    FP_TAG(0x1000000A);
    FP_WORD(0x13000000);
    FP_WORD(0x6C0A0000);
    w = (u8 *)PS2_PTR(FP_PACKET);
    for (i = 0; i < 4; i++) {
        u8 *q = w;

        w += 0x10;
        v4_copy(q, g_00413DA0[i]);
    }
    FP_PACKET = PS2_ADDR(w);
    for (i = 0; i < 4; i++) {
        u8 *q = w;

        w += 0x10;
        v4_copy(q, g_00413DE0[i]);
    }
    FP_PACKET = PS2_ADDR(w);
    FP_WORD(0x80);
    FP_WORD(0x80);
    FP_WORD(0x80);
    FP_WORD(0x80);
    fp_tag(0x302E400000008004ULL, 0x412);
}

/* 0x002E90F0, 0xC4 bytes, matching. Three matrices to VU1 address 0xB. */
void func_002E90F0(const float *a, const float *b, const float *c)
{
    u8 *w;

    FP_TAG(0x1000000C);
    FP_WORD(0x13000000);
    FP_WORD(0x6C0C000B);
    w = (u8 *)PS2_PTR(FP_PACKET);
    m4_copy(w, a);
    w += 0x40;
    m4_copy(w, b);
    w += 0x40;
    m4_copy(w, c);
    w += 0x40;
    FP_PACKET = PS2_ADDR(w);
}

/* 0x002E91C0, 0x60 bytes, matching. One quadword to VU1 address 0xA. */
static void func_002E91C0(const u32 *p)
{
    u8 *w, *e;

    FP_TAG(0x10000001);
    FP_WORD(0x13000000);
    FP_WORD(0x6C01000A);
    w = (u8 *)PS2_PTR(FP_PACKET);
    e = w + 0x10;
    v4_copy(w, p);
    FP_PACKET = PS2_ADDR(e);
}

#ifdef SW2E_PC
#define AS_BYTES(a) (a)
#else   /* the original has a pointer: the order of the sum */
#define AS_BYTES(a) ((u8 *)(a))
#endif

#pragma push
#pragma opt_unroll_loops on
/* 0x002E9220, 0x2C8 bytes, matching. The 120 particle packets of the player drawn (in `pk`, 0x30 bytes
 * each) as DMA ref tags. */
static void func_002E9220(u32 unused, u32 pk)
{
    int i;

    (void)unused;
    for (i = 0; i < 0x78; i++) {
        u32 a = (u32)(AS_BYTES(pk) + FP_PLAYER * 0x1680 + i * 0x30);

        FP_PUT2(0x30000003, a);
        FP_WORD(0);
        FP_WORD(0);
    }
}
#pragma pop

extern const float g_00424D00[4];        /* up: (0, 1, 0, 0) */
extern const float g_00413E20[6][4];     /* the particles' passes' offsets */

/* 0x002E94F0, 0x350 bytes, matching. Draws view `v`'s particles: GS set-up (no depth writes, the
 * particles' texture, alpha 0x48), their points, the microcode, the constants, the view's basis
 * (x across, y up, z along the camera's look from +0x1C0 to +0x1D0, up 0x00424D00) and the
 * camera's matrices +0x100 / +0x140, then 6 passes (offsets 0x00413E20) over the 120 packets;
 * then the GS back (depth writes, alpha 0x44). */
void func_002E94F0(int v)
{
    float m[4][4], look[4];
    unsigned long long *q;
    int i;

    FP_TAG(0x10000005);
    FP_WORD(0x13000000);
    FP_WORD(0x50000005);
    q = (unsigned long long *)PS2_PTR(FP_PACKET);
    q[0] = 0x1000000000008004ULL;
    q[1] = 0xE;
    q[2] = (u32)func_00100FE0() | 0x13A000000ULL;
    q[3] = 0x4E;
    q[4] = g_0040C5A0[0];
    q[5] = 6;
    q[6] = 0x48;
    q[7] = 0x42;
    q[8] = 0x5000B;
    q[9] = 0x47;
    FP_PACKET = PS2_ADDR(q + 10);
    func_002E8ED0(v);
    v4_sub_a(look, FP_CAM + 0x1D0, FP_CAM + 0x1C0);
    m4_unit(m);
    v4_cross(m[0], look, g_00424D00);
    v4_cross(m[1], m[0], look);
    v4_normal(m[0], m[0]);
    v4_normal(m[1], m[1]);
    v4_normal(m[2], look);
    func_002E8F70();
    func_002E8FC0();
    func_002E90F0(m[0], (float *)(FP_CAM + 0x100), (float *)(FP_CAM + 0x140));
    for (i = 0; i < 6; i++) {
        func_002E91C0((const u32 *)g_00413E20[i]);
        func_002E9220(g_0045D658[v], g_0045D660[v]);
    }
    FP_TAG(0x10000004);
    FP_WORD(0x13000000);
    FP_WORD(0x50000004);
    q = (unsigned long long *)PS2_PTR(FP_PACKET);
    q[0] = 0x1000000000008003ULL;
    q[1] = 0xE;
    q[2] = (u32)func_00100FE0() | 0x3A000000ULL;
    q[3] = 0x4E;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x5000B;
    q[7] = 0x47;
    FP_PACKET = PS2_ADDR(q + 8);
}

/* Ends the objects of the active list at `list` that belong to `owner` (and, with `by_id`, have
 * id `id`): their end function (class +4), then the free list. */
static inline void end_owned(u32 list, int owner, int id, int by_id)
{
    u32 o = W(list);

    while (o != 0) {
        u32 next;

        if ((int)W(o + 0x14) == owner && (!by_id || (int)W(o + 0x18) == id)) {
            if (W(W(o + 0xC) + 4) != 0)
                ((void (*)(u8 *))PS2_FUNC(W(W(o + 0xC) + 4)))((u8 *)PS2_PTR(o));
            next = W(o + 8);
            if (W(o + 4) == 0)
                W(W(o)) = next;
            else
                W(W(o + 4) + 8) = next;
            if (W(o + 8) == 0)
                W(W(o) + 4) = W(o + 4);
            else
                W(W(o + 8) + 4) = W(o + 4);
            W(o + 8) = W(g_0045D4E4);
            W(g_0045D4E4) = o;
            o = next;
        } else
            o = W(o + 8);
    }
}

/* 0x002456F0, 0xE0 bytes, matching. Starts a battle object of class `cls` for `owner` (id `id`): a free
 * object, the class's start function (+0, with `arg`) gives its handle (+0x10; none: back to the
 * free list); it joins the end of the first active list for owners with flag 1 of +0x69 (scale
 * +0x1C 1.0), else the second. Returns the handle. */
int func_002456F0(u8 *owner, int id, u32 *cls, int arg)
{
    u32 o = W(g_0045D4E4), list;
    int h = 0;

    if (o != 0) {
        W(g_0045D4E4) = W(o + 8);
        W(o + 0xC) = PS2_ADDR(cls);
        W(o + 0x14) = PS2_ADDR(owner);
        W(o + 0x18) = id;
        h = ((int (*)(u8 *, int))PS2_FUNC(cls[0]))((u8 *)PS2_PTR(o), arg);
        if (h == 0) {
            W(o + 8) = W(g_0045D4E4);
            W(g_0045D4E4) = o;
        } else {
            W(o + 0x10) = h;
            if (owner[0x69] & 1) {
                W(o + 0x1C) = 0x3F800000;
                list = g_0045D4E4 + 0x10;
            } else {
                list = g_0045D4E4 + 0x18;
            }
            if (W(list) == 0)
                W(list) = o;
            if (W(list + 4) != 0)
                W(W(list + 4) + 8) = o;
            W(o) = list;
            W(o + 4) = W(list + 4);
            W(o + 8) = 0;
            W(list + 4) = o;
        }
    }
    return h;
}

/* 0x002457D0, 0x184 bytes, matching. Ends every battle object of `owner`. */
void func_002457D0(int owner)
{
    end_owned(g_0045D4E4 + 0x10, owner, 0, 0);
    end_owned(g_0045D4E4 + 0x18, owner, 0, 0);
}

/* 0x00245960, 0x1A0 bytes, matching. Ends the battle objects of `owner` with id `id`. */
void func_00245960(int owner, int id)
{
    end_owned(g_0045D4E4 + 0x10, owner, id, 1);
    end_owned(g_0045D4E4 + 0x18, owner, id, 1);
}

/* Calls the class function at `at` (+0x10 / +0x14) of every object of list `l` (+0x10 / +0x18). */
#define CALL_LIST(l, at)                                                            \
    for (o = W(g_0045D4E4 + (l)); o != 0; o = W(o + 8))                             \
        if (W(W(o + 0xC) + (at)) != 0)                                              \
            ((void (*)(u8 *))PS2_FUNC(W(W(o + 0xC) + (at))))((u8 *)PS2_PTR(o))

/* Draws the second list's objects of `owner` whose id test `ID_TEST` holds: value `v` at +0x1C,
 * then the class draw function (+0xC). */
#define DRAW_OWNED(ID_TEST)                                                          \
    for (o = W(g_0045D4E4 + 0x18); o != 0; o = W(o + 8)) {                          \
        if ((int)W(o + 0x14) == owner && W(o + 0x18) ID_TEST &&                     \
            W(W(o + 0xC) + 0xC) != 0) {                                             \
            *(float *)PS2_PTR(o + 0x1C) = v;                                        \
            ((void (*)(u8 *))PS2_FUNC(W(((u32 *)PS2_PTR(o))[3] + 0xC)))((u8 *)PS2_PTR(o)); \
        }                                                                           \
    }

/* 0x00247410, 0x90 bytes, matching. The battle objects' class function +0x10. */
void func_00247410(void)
{
    u32 o;

    CALL_LIST(0x10, 0x10);
    CALL_LIST(0x18, 0x10);
}

/* 0x002474A0, 0x90 bytes, matching. The battle objects' class function +0x14. */
void func_002474A0(void)
{
    u32 o;

    CALL_LIST(0x10, 0x14);
    CALL_LIST(0x18, 0x14);
}

/* 0x00247850, 0x90 bytes, matching. Draws `owner`'s objects of id 0 with value `v`. */
void func_00247850(float v, int owner)
{
    u32 o;

    DRAW_OWNED(== 0)
}

/* 0x002478E0, 0x90 bytes, matching. Draws `owner`'s objects of a non-zero id with value `v`. */
void func_002478E0(float v, int owner)
{
    u32 o;

    DRAW_OWNED(!= 0)
}
