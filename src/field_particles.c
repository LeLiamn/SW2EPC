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
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))                   /* (scratchpad) the random seed */
extern u8 g_00669D60[];                  /* the settings */
extern float g_005B4D84;                 /* the ground level the particles start from */
extern u32 g_0045D650[2], g_0045D658[2], g_0045D660[2];   /* (small data) per view */

float sqrtf(float x);

/* The next random number (0-0xFFFE). */
static u32 rnd(void)
{
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    return (g_7000015C >> 0x10) % 0xFFFF;
}

/* 0x002E84B0, 0x374 bytes. Sets up the 120 particles in `p` (0x40 bytes each: a start point
 * within 500 of the origin at the ground level - 500, a second point moved from it along a random
 * downward-tilted direction by 0-1093.5) and their VU1 packets in the two halves of `pk` (0x30
 * bytes each: UNPACK header and the second point). */
void func_002E84B0(float *p, u8 *pk)
{
    int i, h;

    for (i = 0; i < 0x78; i++) {
        float *e = p + i * 0x10, q, d;
        int c;

        e[0] = (float)rnd() * 0.015259022f - 500.0f;
        e[2] = (float)rnd() * 0.015259022f - 500.0f;
        e[1] = g_005B4D84 - 500.0f;
        e[3] = 1.0f;
        for (c = 0; c < 4; c++)
            e[4 + c] = e[c];
        e[0xE] = e[1];
        e[8] = (float)rnd() * 0.00030518044f;
        e[10] = (float)rnd() * 0.00015259022f - 5.0f;
        e[9] = 50.0f;
        e[0xB] = 0.0f;
        q = 1.0f / SW2E_NZ(sqrtf(e[8] * e[8] + e[9] * e[9] + e[10] * e[10]));
        for (c = 0; c < 4; c++)
            e[8 + c] = e[8 + c] * q;
        e[9] = 1.0f;
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        d = (float)((g_7000015C >> 0x10) % 0xF4) * 4.5f;
        for (c = 0; c < 4; c++)
            e[4 + c] = e[4 + c] + e[8 + c] * d;
        e[0xC] = 0.0f;
    }
    for (h = 0; h < 2; h++) {
        u32 *w = (u32 *)(pk + h * 0x1680);

        for (i = 0; i < 0x78; i++, w += 0xC) {
            float *e = p + i * 0x10;
            int c;

            w[0] = 0;
            w[1] = 0;
            w[2] = 0x13000000;
            w[3] = 0x6C010017;
            for (c = 0; c < 4; c++)
                ((float *)w)[4 + c] = e[4 + c];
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
extern u8 *g_0073C480;
#define g_0073C480_a (*(ps2ptr *)&g_0073C480)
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

/* 0x002E8980, 0x544 bytes. Moves each view's particles by step `k`: they fall along their
 * direction around a point 1000 ahead of the eye (kept within 500 of it along x and z), restart
 * at the ground when 1000 below their start, and fade in with age (16 frames), out near the end
 * of their fall (50) and with the view's fade (120 frames in or out by 0x00190610's area flag 0x100
 * under the target). */
void func_002E8980(float k)
{
    int v, i;

    for (v = 0; v < 2; v++) {
        float *e, fade, ground, d[4], c[4], q;
        u8 *view;
        u32 *cnt = &g_0045D650[v];
        int j;

        if (g_0045D658[v] == 0 || func_0036D7E0() != 0)
            continue;
        e = (float *)PS2_PTR(g_0045D658[v]);
        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0)
            view = g_005B4BC0[v];
        else
            view = (u8 *)PS2_PTR(g_0073C480_a) + v * 0x240;
        if (func_00190610(view + 0x1D0, 0x100) == 0) {
            if (*cnt != 0)
                *cnt = *cnt < 5 ? 0 : *cnt - 4;
        } else {
            *cnt = *cnt + 1 > 0x78 ? 0x78 : *cnt + 1;
        }
        fade = *cnt == 0 ? 128.0f : (1.0f - (float)*cnt / 120.0f) * 128.0f;
        for (j = 0; j < 4; j++)
            d[j] = ((float *)(view + 0x1D0))[j] - ((float *)(view + 0x1C0))[j];
        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0)
            ground = func_002E5C60((float *)(view + 0x1C0));
        else
            ground = *(float *)(func_001D7740(v) + 4);
        d[1] = 0.0f;
        q = 1.0f / SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
        for (j = 0; j < 4; j++)
            c[j] = d[j] * q * 1000.0f + ((float *)(view + 0x1C0))[j];
        for (i = 0; i < 0x78; i++, e += 0x10) {
            float m[4], start, a, rem;

            for (j = 0; j < 4; j++)
                m[j] = e[8 + j] * (4.5f * k);
            m[0] = e[8] * k * 1.5f + m[0] + 0.0f;
            m[2] = e[10] * k * 1.5f + (m[2] + 0.0f);
            for (j = 0; j < 4; j++)
                e[4 + j] = e[4 + j] + m[j];
            if (e[0] < c[0] - 500.0f)
                e[0] += 1000.0f;
            else if (c[0] + 500.0f < e[0])
                e[0] -= 1000.0f;
            if (e[2] < c[2] - 500.0f)
                e[2] += 1000.0f;
            else if (c[2] + 500.0f < e[2])
                e[2] -= 1000.0f;
            if (e[4] < c[0] - 500.0f) {
                e[4] += 1000.0f;
                e[0xC] = 0.0f;
            } else if (c[0] + 500.0f < e[4]) {
                e[4] -= 1000.0f;
                e[0xC] = 0.0f;
            }
            if (e[6] < c[2] - 500.0f) {
                e[6] += 1000.0f;
                e[0xC] = 0.0f;
            } else if (c[2] + 500.0f < e[6]) {
                e[6] -= 1000.0f;
                e[0xC] = 0.0f;
            }
            e[1] = ground - 1000.0f;
            start = e[0xE];
            if (1000.0f + start < e[5]) {
                for (j = 0; j < 4; j++)
                    e[4 + j] = e[j];
                e[0xE] = e[5];
                e[0xC] = 0.0f;
            } else {
                e[0xC] += k;
            }
            a = (e[0xC] / 16.0f) * 128.0f;
            if (a > 128.0f)
                a = 128.0f;
            rem = (1000.0f + start) - e[5];
            if (rem < 50.0f) {
                a = (rem / 50.0f) * 128.0f;
                if (a > 128.0f)
                    a = 128.0f;
            }
            if (a < 0.0f)
                a = 0.0f;
            if (fade <= a)
                a = fade;
            e[0xD] = a;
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
extern float g_0040D830[4];
extern int g_0040DA20[];                 /* per look kind: the rain effect */
extern u32 g_0073DF40[16];
extern u32 g_0073E1E0[4];
extern float g_0073E000[2][4];           /* per player: the rain's point */
extern u32 g_0073E030[2][11], g_0073E090[2][5];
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

/* 0x00216DF0, 0x3EC bytes. Starts the battle's weather: its state cleared, the wind (when the
 * stage has one: its second vector kept, its first made 3800 long; the weather sound by
 * g_0045D48C), then per player the rain effect at their unit pushed by the wind (looks 5 and 6,
 * not in game mode 2), and the drop tables (two times ten 16-byte slots from 0x0073F530 /
 * 0x0073F710). */
void func_00216DF0(void)
{
    u32 p, i;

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
    for (i = 2; i < 16; i++)
        g_0073DF40[i] = 0;
    g_0045CD9C = 1.0f;
    g_0045CDA0 = 2.0f;
    g_0045D454 = 0;
    if (g_0045D460 != 0) {
        float *w = (float *)PS2_PTR(g_0045D460), q;
        int c;

        *(int *)PS2_PTR(0x70000D60) = 2;
        g_0045D470 = 0;
        for (c = 0; c < 4; c++)
            g_0073E1E0[c] = ((u32 *)w)[4 + c];
        if ((u32)(g_0045D48C - 2) < 2) {
            func_002E6A60(1);
            func_002E5ED0();
        } else if (func_002E6A50() != 0) {
            func_002E6A60(0);
        }
        q = 1.0f / SW2E_NZ(sqrtf(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]));
        for (c = 0; c < 4; c++)
            w[c] = w[c] * q * 3800.0f;
    }
    for (p = 0; p < 2; p++) {
        u32 fl = p == 0 ? 0x40 : 0x80;

        for (i = 0; i < 5; i++)
            g_0073E090[p][i] = 0;
        for (i = 0; i < 11; i++)
            g_0073E030[p][i] = 0;
        if ((g_00574DE0[p][0x198] & 2) != 0) {
            static float none[4];        /* (the original reads PS2 address 0 without wind) */
            float *w = g_0045D460 != 0 ? (float *)PS2_PTR(g_0045D460) : none;
            float *u = (float *)(g_00574DE0[p] + 0x40);
            int c;

            for (c = 0; c < 4; c++)
                g_0073E000[p][c] = u[c] + w[c];
            g_0073E000[p][3] = 1.0f;
            if (*(int *)(g_00669D60 + 0x58) != 2 && g_0045D464 > 4 && g_0045D464 < 7) {
                *(int *)PS2_PTR(0x70000D60) = 4;
                g_0073E090[p][2] = PS2_ADDR(func_001C8340(g_0040DA20[g_0045D464], (u8 *)g_0073E000[p],
                                                          0, fl | 0x80009));
                *(int *)PS2_PTR(0x70000D60) = 0;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        g_0073DFA0[i] = 0x0073F710 + i * 0x10;
        g_0073DFD0[i] = 0x0073F530 + i * 0x10;
    }
}

/* ---- The weather each frame: gusts, the lighting fade, area effects, lightning, fog ---- */

/* Thirty light entries in six colour arrays of 0x1E0 bytes: the base values, their per-frame
 * steps and what is used this frame (arrays 0-2 colours up to 2.0, 3 the bytes, 5 up to 255). */
extern float g_0073EDB0[6][30][4], g_0073F8F0[6][30][4], g_0073E270[6][30][4];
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
extern int g_0073C790;                   /* the current event scene */
extern int g_0045D478[2], g_0045D480[2]; /* (small data) entries 10 and 20 toggles */
extern float g_0045CDA8;                 /* (small data) light entry 0's alpha */

#define DF ((float *)g_0073DF40)         /* +0 gust, +0x10 fade, +0x20 light, +0x30 flicker */
#define WIND() ((float *)PS2_PTR(g_0045D460))

float func_00136C88(float x);            /* sinf */
float func_001F2B70(u8 *pos);
u8 *func_001C7F30(int k, float *pos, float *rot, u32 f);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

/* An angle brought back to (-pi, pi]. */
static float wrap_pi(float a)
{
    if (3.1415927f < a)
        a -= 6.2831855f;
    else if (a <= -3.1415927f)
        a += 6.2831855f;
    return a;
}

/* Normalises `v`'s x, y and z; w = 0. */
static void unit3(float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));

    v[0] *= q;
    v[1] *= q;
    v[2] *= q;
    v[3] = 0.0f;
}

/* The area effect in slot `slot` of player `p` (an effect object's address): stopped. */
static void stop_effect(u32 *slot)
{
    if (*slot != 0) {
        u8 *e = (u8 *)PS2_PTR(*slot);

        *(u32 *)(e + 0x34) &= ~1u;
        *slot = 0;
    }
}

/* Player `p`'s effect point: `pos` on the ground. */
static void ground_point(int p, float *pos)
{
    int c;

    for (c = 0; c < 4; c++)
        g_0073E0C0[p][c] = pos[c];
    g_0073E0C0[p][1] = func_001F2B70((u8 *)pos);
}

/* 0x00215F70, 0xA14 bytes. Player `p`'s weather (unit `u`; their point is the unit's, or the
 * event camera's in event battles not in scene 0xB6). Outside event battles: area effects 1-9
 * where the point's area has bit 8+k (7 not while settings bit 1), started or stopped; in
 * thunder (weather 3, one player) a 2% x 2% chance of a lightning strike at the point turned by
 * -45..45 degrees (the light then flashes and the strike's sound plays); effect 0x114 while
 * the unit's light entry flickers. Then the point on the ground, the rain point (unit + wind),
 * light entry 0's alpha, and the fog moved by 0.005 toward the stage look's fog (slot 7 on) or 1.0,
 * with the far plane (4500 or 10000) and the fog ratio. */
void func_00215F70(int p, u8 *u)
{
    u32 fl = p == 0 ? 0x40 : 0x80;
    u32 *slots = g_0073E030[p];
    float *pos;
    int stage, c;
    u16 look;

    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0 || g_0073C790 == 0xB6)
        pos = (float *)(u + 0x40);
    else
        pos = (float *)func_001D7740(p);
    if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0) {
        if (g_0045D48C == 0 || g_0045D48C == 1) {
            u32 k;

            for (k = 1; k < 10; k++) {
                int id = g_0040D840[k], in;

                if (id == 0x18B)
                    continue;
                if (k == 7 && (*(u32 *)(g_00669D60 + 0x200) & 2) != 0)
                    in = 0;
                else
                    in = func_00190610(pos, 0x100 << k);
                if (in == 0) {
                    stop_effect(&slots[k]);
                } else if (slots[k] == 0) {
                    *(int *)PS2_PTR(0x70000D60) = 2;
                    ground_point(p, pos);
                    slots[k] = PS2_ADDR(func_001C8340(id, (u8 *)g_0073E0C0[p], 0,
                                                      fl | 0x31 | g_0040D870[k]));
                }
            }
        } else if (g_0045D48C == 3 && (g_00574DE0[1][0x198] & 2) == 0
                   && (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10 & 0xFFFF) % 100 < 2)
                   && (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10 & 0xFFFF) % 100 < 2)) {
            float off[4], rot[4], at[4], m[4][4];
            int i;

            for (c = 0; c < 4; c++)
                off[c] = g_0040DB40[c];
            *(int *)PS2_PTR(0x70000D60) = 4;
            for (c = 0; c < 4; c++)
                rot[c] = ((float *)PS2_PTR(0x700000C0))[c];
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            rot[1] = (((float)((g_7000015C >> 0x10 & 0xFFFF) % 90) - 45.0f) * 3.1415927f) / 180.0f;
            func_001C7F30(0x12A, g_0073E0C0[p], rot, fl | 0x80020);
            for (i = 0; i < 4; i++)
                for (c = 0; c < 4; c++)
                    m[i][c] = ((float *)PS2_PTR(0x70000000))[i * 4 + c];
            vu0_rot_y(m, rot[1]);
            for (c = 0; c < 4; c++)
                at[c] = m[0][c] * off[0] + m[1][c] * off[1] + m[2][c] * off[2] + m[3][c] * off[3];
            g_0045D450 = 1;
            g_0045CDA0 = 0.0f;
            g_0045D454 = 0;
            for (c = 0; c < 4; c++)
                DF[8 + c] = at[c] * -1.0f;
            DF[9] = 0.0f;
            unit3(&DF[8]);
            for (c = 0; c < 4; c++)
                at[c] = g_0073E0C0[p][c] + at[c];
            {
                u32 h = func_002A6910(0x60B, 0, (u8 *)at);

                if (h != 0x107)
                    func_002A5A60(h, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
            }
        }
        if (g_0073E020[u[0xED]] == 0) {
            stop_effect(&slots[10]);
        } else if (slots[10] == 0) {
            *(int *)PS2_PTR(0x70000D60) = 2;
            ground_point(p, pos);
            slots[10] = PS2_ADDR(func_001C8340(0x114, (u8 *)g_0073E0C0[p], 0, fl | 0x31 | g_0040D870[10]));
            if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0 && slots[10] != 0)
                func_001C8E80((u8 *)PS2_PTR(slots[10]));
        }
    }
    ground_point(p, pos);
    {
        static float none[4];            /* (the original reads PS2 address 0 without wind) */
        float *w = g_0045D460 != 0 ? WIND() : none;

        for (c = 0; c < 4; c++)
            g_0073E000[p][c] = ((float *)(u + 0x40))[c] + w[c];
    }
    g_0045CDA8 = g_0073EDB0[3][0][3];
    if (*(int *)(g_00669D60 + 0x58) == 2)
        stage = 0x54;
    else if (*(int *)(g_00669D60 + 0x58) == 3)
        stage = 0x55;
    else
        stage = *(int *)(g_00669D60 + 0x60);
    look = *(u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694)) + stage * 100 + 2);
    if (look < 0x1B) {
        u8 *v = g_005B4BC0[p];
        float fog = *(float *)(v + 0x238), aim = g_0040D960[look];
        int moved = 0;

        if (slots[7] != 0) {
            if (!(fog <= aim)) {
                fog = fog - 0.005f;
                fog = fog > aim ? fog : aim;
                moved = 1;
            }
        } else if (fog < 1.0f) {
            fog = fog + 0.005f;
            fog = fog < 1.0f ? fog : 1.0f;
            moved = 1;
        }
        if (moved) {
            *(float *)(v + 0x238) = fog;
            *(float *)(v + 0x23C) = (v[0x230] & 4) != 0 ? fog * 4500.0f : fog * 10000.0f;
            if (aim < 1.0f)
                g_0045D468[p] = 1.0f - (fog - aim) / (1.0f - aim);
            else
                g_0045D468[p] = 0.0f;
        }
    }
    *(int *)PS2_PTR(0x70000D60) = 0;
}

/* 0x002171E0, 0x9E0 bytes. The weather each frame: the lighting fade-in (1 - t^2 over 15
 * frames, again after a 0.75 flash), the flicker sway, the gust (a sine of the gust phase times
 * a random rate 4-16, each gust started when the phase crosses 0) added to the wind; the
 * thirty light entries stepped while changing (entries 10 and 20 then toggle their states), the
 * colours used this frame (flickering ones get the sway; others with the fade, the light
 * direction blended back to the stage's; else copied once after a flash or while changing);
 * then each player's weather (0x00215F70). */
void func_002171E0(void)
{
    float fade = 0.0f, a;
    int i, k, c;

    if (g_0045CDA0 < 1.0f) {
        if (g_0045D454 == 0 && 0.75f < g_0045CDA0) {
            g_0045CDA0 = 0.0f;
            g_0045D454 = 1;
        }
        fade = 1.0f - g_0045CDA0 * g_0045CDA0;
        fade = fade < 1.0f ? fade : 1.0f;
        fade = fade > 0.0f ? fade : 0.0f;
        DF[4] = fade;
        DF[5] = fade;
        DF[6] = fade;
        g_0045CDA0 = g_0045CDA0 + 0.06666666f;
    }
    g_0045D458 = wrap_pi(g_0045D458 + 0.028571429f);
    DF[12] = func_00136C88(g_0045D458) * 0.078125f;
    g_0045D44C = wrap_pi(g_0045D44C + 0.028571429f);
    if (g_0045D448 == 0 && (int)wrap_pi(g_0045D44C * g_0045CD9C) == 0) {
        g_0045D448 = 1;
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        g_0045D44C = 0.0f;
        g_0045CD9C = (float)((g_7000015C >> 0x10 & 0xFFFF) % 0xFFFF) * 0.00018310826f + 4.0f;
    } else if (g_0045D448 == 1 && 1.5707964f <= wrap_pi(g_0045D44C * g_0045CD9C)) {
        g_0045D448 = 0;
    }
    a = wrap_pi(g_0045D44C * g_0045CD9C);
    DF[0] = func_00136C88(a) * 20.0f;
    for (c = 0; c < 4; c++)
        g_0040DB30[c] = g_0040D830[c] + DF[c];

    for (i = 0; i < 30; i++) {
        if (g_007404B0[i] != 0) {
            g_0073E160[i] = g_0073E160[i] + g_0073E0E0[i];
            for (k = 0; k < 6; k++)
                for (c = 0; c < 4; c++)
                    g_0073EDB0[k][i][c] = g_0073F8F0[k][i][c] + g_0073EDB0[k][i][c];
            for (c = 0; c < 4; c++)
                g_0073E1F0[i][c] = (u8)(int)(g_0073EDB0[3][i][c] * 128.0f);
            if (0.99f <= g_0073E160[i]) {
                g_007404B0[i] = 0;
                if (i == 10 || i == 20) {
                    int t = i != 10;

                    if (g_0045D478[t] == 1) {
                        g_0045D478[t] = 0;
                        g_0045D480[t] = 3;
                    } else {
                        g_0045D478[t] = 1;
                    }
                }
            }
        }
        if (i < 10 && g_0073E020[i] != 0) {
            for (k = 0; k < 6; k++)
                for (c = 0; c < 4; c++)
                    g_0073E270[k][i][c] = g_0073EDB0[k][i][c] + DF[12 + c];
        } else if (g_0045CDA0 < 1.0f) {
            float *light = (float *)PS2_PTR(g_0045D460) + 4;

            for (k = 0; k < 3; k++)
                for (c = 0; c < 3; c++) {
                    float v = DF[4 + c] + g_0073EDB0[k][i][c];

                    g_0073E270[k][i][c] = v < 2.0f ? v : 2.0f;
                }
            for (c = 0; c < 3; c++) {
                float v = 0.0f + g_0073EDB0[5][i][c] + DF[4 + c] * 128.0f;

                g_0073E270[5][i][c] = v < 255.0f ? v : 255.0f;
            }
            if (g_0045D460 != 0) {       /* (the original writes PS2 address 0x10 without wind) */
                for (c = 0; c < 4; c++)
                    light[c] = DF[8 + c] * fade + ((float *)g_0073E1E0)[c] * (1.0f - fade);
                unit3(light);
            }
        } else if (g_0045D450 == 0) {
            if (g_007404B0[i] != 0)
                for (k = 0; k < 6; k++)
                    for (c = 0; c < 4; c++)
                        g_0073E270[k][i][c] = g_0073EDB0[k][i][c];
        } else {
            static const int copied[4] = {0, 1, 2, 5};

            g_0045D450 = 0;
            for (k = 0; k < 4; k++)
                for (c = 0; c < 4; c++)
                    g_0073E270[copied[k]][i][c] = g_0073EDB0[copied[k]][i][c];
            if (g_0045D460 != 0)
                for (c = 0; c < 4; c++)
                    ((u32 *)PS2_PTR(g_0045D460))[4 + c] = g_0073E1E0[c];
        }
    }
    for (i = 0; i < 2; i++)
        if ((g_00574DE0[i][0x198] & 2) != 0)
            func_00215F70(i, g_00574DE0[i]);
}

/* 0x00217F40, 0x124 bytes. Starts light entry i fading toward the light's colour (+0x20 of
 * the wind / light record): steps of 0.008 of it in arrays 0-3, of 128 times it in arrays 4-5;
 * marked switched. */
void func_00217F40(int i)
{
    float *c = (float *)PS2_PTR(g_0045D460) + 8, r;
    int k, j;

    g_0073E160[i] = 0.0f;
    g_0073E0E0[i] = 0.008f;
    r = g_0073E0E0[i];
    g_007404B0[i] = 1;
    for (k = 0; k < 4; k++)
        for (j = 0; j < 4; j++)
            g_0073F8F0[k][i][j] = c[j] * r;
    for (k = 4; k < 6; k++)
        for (j = 0; j < 4; j++)
            g_0073F8F0[k][i][j] = c[j] * 128.0f * r;
    g_0073E020[i] = 1;
}

/* 0x00218710, 0x78 bytes. Sets light entry 0's base colour (array 3) to (r, g, b, a), with its
 * bytes (x 128) and the alpha kept in g_0045CDA8. */
void func_00218710(float r, float g, float b, float a)
{
    g_0073E1F0[0][0] = (u8)(int)(r * 128.0f);
    g_0073E1F0[0][1] = (u8)(int)(g * 128.0f);
    g_0073E1F0[0][2] = (u8)(int)(b * 128.0f);
    g_0073EDB0[3][0][0] = r;
    g_0073E1F0[0][3] = (u8)(int)(a * 128.0f);
    g_0073EDB0[3][0][1] = g;
    g_0073EDB0[3][0][2] = b;
    g_0073EDB0[3][0][3] = a;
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

extern unsigned long long g_0040C5A0;    /* the particles' TEX0 */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;              /* (small data) the camera */
#define FP_CAM ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define FP_CAM g_0045D2C0
#endif
#define FP_PACKET (*(u32 *)PS2_PTR(0x70000158))      /* (scratchpad) the frame's packet */
#define FP_PLAYER (*(u32 *)PS2_PTR(0x70000150))      /* (scratchpad) the player drawn */

typedef struct { u32 w[4]; } __attribute__((aligned(16))) FpQuad;   /* a quadword (lq / sq) */
#ifndef SW2E_PC
extern u8 g_003FF920[];                   /* the particles' VU1 microcode chain */
#endif

/* Puts the quadword (a, b, c, d) into the frame's packet. */
static void fp_q(u32 a, u32 b, u32 c, u32 d)
{
    u32 *w = (u32 *)PS2_PTR(FP_PACKET);

    w[0] = a;
    w[1] = b;
    w[2] = c;
    w[3] = d;
    FP_PACKET = PS2_ADDR(w + 4);
}

/* Puts `n` quadwords from `src` into the frame's packet. */
static void fp_qw(const void *src, int n)
{
    u32 *w = (u32 *)PS2_PTR(FP_PACKET);
    int i;

    for (i = 0; i < n * 4; i++)
        w[i] = ((const u32 *)src)[i];
    FP_PACKET = PS2_ADDR(w + n * 4);
}

/* 0x002E8ED0, 0xA0 bytes. Copies view `v`'s particles' second points (+0x10, w from +0x34) into
 * their packets of the player drawn. */
void func_002E8ED0(int v)
{
    u8 *d = (u8 *)PS2_PTR(g_0045D660[v] + FP_PLAYER * 0x1680);
    u8 *s = (u8 *)PS2_PTR(g_0045D658[v]);
    int i;

    for (i = 0; i < 0x78; i++, s += 0x40, d += 0x30) {
        u32 *o = (u32 *)(d + 0x10), *p = (u32 *)(s + 0x10);

        o[0] = p[0];
        o[1] = p[1];
        o[2] = p[2];

        o[3] = *(u32 *)(s + 0x34);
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

/* 0x002E8FC0, 0x130 bytes. The particles' VU1 constants (10 quadwords to address 0): the
 * tables 0x00413DA0 and 0x00413DE0 (4 quadwords each), the colour 0x80 x 4, their GIF tag. */
#ifndef SW2E_PC
extern FpQuad g_00413DA0[4], g_00413DE0[4];   /* the particles' VU1 constant tables */
#endif

#pragma push
#pragma opt_strength_reduction off
void func_002E8FC0(void)
{
#ifdef SW2E_PC
    u32 *w;

    fp_q(0x1000000A, 0, 0x13000000, 0x6C0A0000);
    fp_qw(PS2_PTR(0x00413DA0), 4);
    fp_qw(PS2_PTR(0x00413DE0), 4);
    fp_q(0x80, 0x80, 0x80, 0x80);
    w = (u32 *)PS2_PTR(FP_PACKET);
    *(unsigned long long *)w = 0x302E400000008004ULL;
    *(unsigned long long *)(w + 2) = 0x412;
    FP_PACKET = PS2_ADDR(w + 4);
#else
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;
    FpQuad *d;
    int i;

    w[0] = 0x1000000A;
    w[1] = 0;
    *c = w + 2;
    *(*c)++ = 0x13000000;
    *(*c)++ = 0x6C0A0000;
    d = (FpQuad *)*c;
    for (i = 0; i < 4; i++) {
        FpQuad *q = d++;

        *q = g_00413DA0[i];
    }
    *c = (u32 *)d;
    d = (FpQuad *)*c;
    for (i = 0; i < 4; i++) {
        FpQuad *q = d++;

        *q = g_00413DE0[i];
    }
    *c = (u32 *)d;
    *(*c)++ = 0x80;
    *(*c)++ = 0x80;
    *(*c)++ = 0x80;
    *(*c)++ = 0x80;
    w = *c;
    *(unsigned long long *)w = 0x302E400000008004ULL;
    *(unsigned long long *)(w + 2) = 0x412;
    *c = w + 4;
#endif
}
#pragma pop

/* 0x002E90F0, 0xC4 bytes. Three matrices to VU1 address 0xB. */
void func_002E90F0(const float *a, const float *b, const float *c)
{
    fp_q(0x1000000C, 0, 0x13000000, 0x6C0C000B);
    fp_qw(a, 4);
    fp_qw(b, 4);
    fp_qw(c, 4);
}

/* 0x002E91C0, 0x60 bytes. One quadword to VU1 address 0xA. */
void func_002E91C0(const u32 *p)
{
#ifdef SW2E_PC
    u32 *w = (u32 *)PS2_PTR(FP_PACKET);

    w[0] = 0x10000001;
    w[1] = 0;
    FP_PACKET = PS2_ADDR(w + 2);
    w = (u32 *)PS2_PTR(FP_PACKET);
    FP_PACKET = PS2_ADDR(w + 1);
    *w = 0x13000000;
    w = (u32 *)PS2_PTR(FP_PACKET);
    FP_PACKET = PS2_ADDR(w + 1);
    *w = 0x6C01000A;
    w = (u32 *)PS2_PTR(FP_PACKET);
    FP_PACKET = PS2_ADDR(w + 4);
    v4_copy(w, p);
#else
    u32 **c = (u32 **)0x70000158;
    u32 *w = *c;
    FpQuad *d;

    w[0] = 0x10000001;
    w[1] = 0;
    *c = w + 2;
    *(*c)++ = 0x13000000;
    *(*c)++ = 0x6C01000A;
    d = (FpQuad *)*c;
    *c = (u32 *)(d + 1);
    *d = *(const FpQuad *)p;
#endif
}

/* 0x002E9220, 0x2C8 bytes, matching. The 120 particle packets of the player drawn (in `pk`, 0x30 bytes
 * each) as DMA ref tags. */
#ifdef SW2E_PC
void func_002E9220(u32 unused, u32 pk)
{
    int i;

    (void)unused;
    for (i = 0; i < 0x78; i++)
        fp_q(0x30000003, pk + FP_PLAYER * 0x1680 + i * 0x30, 0, 0);
}
#else
#pragma push
#pragma opt_unroll_loops on
void func_002E9220(u32 unused, u32 pk)
{
    u32 **c = (u32 **)0x70000158;
    int i;

    for (i = 0; i < 0x78; i++) {
        u32 a = (u32)((u8 *)pk + FP_PLAYER * 0x1680 + i * 0x30);
        u32 *w = *c;

        w[0] = 0x30000003;
        w[1] = a;
        *c = w + 2;
        *(*c)++ = 0;
        *(*c)++ = 0;
    }
}
#pragma pop
#endif

/* Puts the 64-bit pair (value, register) into the frame's packet. */
static void fp_ad(unsigned long long v, unsigned long long r)
{
    unsigned long long *w = (unsigned long long *)PS2_PTR(FP_PACKET);

    w[0] = v;
    w[1] = r;
    FP_PACKET = PS2_ADDR(w + 2);
}

/* `v` scaled to length 1 (w 0). */
static void fp_unit(float *o, const float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));

    o[0] = v[0] * q;
    o[1] = v[1] * q;
    o[2] = v[2] * q;
    o[3] = 0.0f;
}

/* 0x002E94F0, 0x350 bytes. Draws view `v`'s particles: GS set-up (no depth writes, the
 * particles' texture, alpha 0x48), their points, the microcode, the constants, the view's basis
 * (x across, y up, z along the camera's look from +0x1C0 to +0x1D0, up 0x00424D00) and the
 * camera's matrices +0x100 / +0x140, then 6 passes (offsets 0x00413E20) over the 120 packets;
 * then the GS back (depth writes, alpha 0x44). */
void func_002E94F0(int v)
{
    float m[4][4], f[4], x[4], y[4], *up = (float *)PS2_PTR(0x00424D00);
    u8 *cam;
    int i;

    fp_q(0x10000005, 0, 0x13000000, 0x50000005);
    fp_ad(0x1000000000008004ULL, 0xE);
    fp_ad((u32)func_00100FE0() | 0x13A000000ULL, 0x4E);
    fp_ad(g_0040C5A0, 6);
    fp_ad(0x48, 0x42);
    fp_ad(0x5000B, 0x47);
    func_002E8ED0(v);
    cam = FP_CAM;
    for (i = 0; i < 4; i++)
        f[i] = ((float *)(cam + 0x1D0))[i] - ((float *)(cam + 0x1C0))[i];
    x[0] = f[1] * up[2] - up[1] * f[2];
    x[1] = f[2] * up[0] - up[2] * f[0];
    x[2] = f[0] * up[1] - up[0] * f[1];
    x[3] = 0.0f;
    y[0] = x[1] * f[2] - f[1] * x[2];
    y[1] = x[2] * f[0] - f[2] * x[0];
    y[2] = x[0] * f[1] - f[0] * x[1];
    y[3] = 0.0f;
    fp_unit(m[0], x);
    fp_unit(m[1], y);
    fp_unit(m[2], f);
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    func_002E8F70();
    func_002E8FC0();
    cam = FP_CAM;
    func_002E90F0(m[0], (float *)(cam + 0x100), (float *)(cam + 0x140));
    for (i = 0; i < 6; i++) {
        func_002E91C0((u32 *)PS2_PTR(0x00413E20 + i * 0x10));
        func_002E9220(g_0045D658[v], g_0045D660[v]);
    }
    fp_q(0x10000004, 0, 0x13000000, 0x50000004);
    fp_ad(0x1000000000008003ULL, 0xE);
    fp_ad((u32)func_00100FE0() | 0x3A000000ULL, 0x4E);
    fp_ad(0x44, 0x42);
    fp_ad(0x5000B, 0x47);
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
