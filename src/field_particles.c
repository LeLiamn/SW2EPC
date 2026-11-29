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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 g_7000015C;                   /* (scratchpad) the random seed */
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
        q = 1.0f / sqrtf(e[8] * e[8] + e[9] * e[9] + e[10] * e[10]);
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

/* 0x002E8830, 0xB8 bytes. For each view (two with two players): its particles (0x1E00 bytes) and
 * packets (0x2D00 bytes) allocated and set up, its counter cleared. */
void func_002E8830(void)
{
    int n = (*(u32 *)(g_00669D60 + 0x200) & 2) == 0 ? 1 : 2, i;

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

/* 0x002E5C60, 0x1C bytes. The ground's height under `pos` (0x001F2B70). */
float func_002E5C60(float *pos)
{
    return func_001F2B70((u8 *)pos);
}

/* 0x001D7740, 0x14 bytes. View `v`'s ground point in mode 0x100000. */
u8 *func_001D7740(int v)
{
    return g_00730540[v];
}

/* 0x002E8980, 0x53C bytes. Moves each view's particles by step `k`: they fall along their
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
        q = 1.0f / sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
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
extern int g_0045D448, g_0045D44C, g_0045D450, g_0045D454, g_0045D458;   /* (small data) */
extern int g_0045D464;                   /* (small data) the stage's look kind */
extern int g_0045D468, g_0045D46C, g_0045D470, g_0045D48C;                /* (small data) */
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

/* 0x002E6A50, 8 bytes. */
int func_002E6A50(void)
{
    return g_0045CFBC;
}

/* 0x002E6A60, 8 bytes. */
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
    g_0045D468 = 0;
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
        q = 1.0f / sqrtf(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]);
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

/* ---- The short-lived battle objects (two active lists, a free list) ---- */

extern u32 g_0045D4E4;                   /* (small data) the pool (an address) */
extern u8 g_0045D4D8[5];                 /* (small data) per slot: frames since used (0xFF free) */
extern int g_0045D4E0;                   /* (small data) slots in use */

#define W(a) (*(u32 *)PS2_PTR(a))

/* 0x00246680, 0x90 bytes. Ages the five slots: one after 50 frames is free again. */
void func_00246680(void)
{
    u32 i;

    for (i = 0; i < 5; i++) {
        u8 *s = &g_0045D4D8[i];

        if (*s != 0xFF && 50.0f <= (float)++*s) {
            *s = 0xFF;
            g_0045D4E0--;
        }
    }
}

/* Steps one active list (head at `list`): each object's class (+0xC) step function (+8, with
 * `dt`); a finished object gets its end function (+4), leaves the list (+0 its list, +4 / +8
 * previous / next) and goes back to the pool's free list. */
static void step_list(u32 list, float dt)
{
    u32 o = W(list);

    while (o != 0) {
        u32 cls = W(o + 0xC), next;

        if (((int (*)(float, u8 *))PS2_FUNC(W(cls + 8)))(dt, (u8 *)PS2_PTR(o)) == 0) {
            o = W(o + 8);
            continue;
        }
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

/* 0x00247250, 0x1A4 bytes. Steps the battle objects (both lists, by the scratchpad frame step),
 * then ages the slots. */
void func_00247250(void)
{
    float dt = *(float *)PS2_PTR(0x70000878);

    step_list(g_0045D4E4 + 0x10, dt);
    step_list(g_0045D4E4 + 0x18, dt);
    func_00246680();
}
