/*
 * unit_light.c - the lights of a unit's model each frame (0x0027A210, between preload.c and the
 * troop choices).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UNIT_LIGHT_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))

#define SETTING_VIEW (*(int *)PS2_PTR(0x00669DB8))      /* 2, 4: special battle views */
#define SETTING_FLAGS (*(u32 *)PS2_PTR(0x00669F60))
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))          /* (scratchpad) the frame index */
#define VEC(a) ((const float *)PS2_PTR(a))

float sqrtf(float x);
void func_0027A0C0(unsigned int *dir, unsigned int *colour, int k);
void func_0027A1B0(unsigned int *colour, int k);
void func_00143268(float *m, const float *l0, const float *l1, const float *l2);
void func_00143328(float *m, const float *c0, const float *c1, const float *c2, const float *a);
int func_003AFB00(unsigned int officer, unsigned int k);
unsigned char *func_0034A740(unsigned char *o);
int func_0033B050(unsigned char **g);
unsigned char *func_00338410(unsigned int k);

/* a = a + (c - a) * w, the four components (VU0 vsub / vmulbc / vadd) */
static void blend_to(float *a, const float *c, float w)
{
    int i;

    for (i = 0; i < 4; i++)
        a[i] = a[i] + (c[i] - a[i]) * w;
}

/* The status colours a unit's ambient light pulses between (officer record +0xBC, its unit's
 * command states, its group's order): the ambient is drawn to each in turn, by the unit's frame
 * count +0x138. Returns 0 when there is none. */
static int status_pulse(u8 *u, float *amb)
{
    u8 *rec = (u8 *)PS2_PTR(0x006A3A30 + S16(u, 0x178) * 0xC0);
    u32 st = U32(rec, 0xBC);
    int a = (st & 0x8000000) != 0, b = (st & 0x10000000) != 0, c = (st & 0x20000000) != 0;
    int own = 0, d = 0, e = 0, n, i, k;
    u8 *o = PTR(rec, 0x10);
    float w[8], f, t, x;

    if ((U32(rec, 0xB8) & 0xC) != 0) {
        u8 p = (signed char)U8(u, 0x19C) < 0 ? U8(u, 0x15B) : U8(u, 0x14E);

        own = (*(u32 *)PS2_PTR(0x00669E04 + p * 0x48) & 8) != 0;
    }
    if (o != 0) {
        u8 id = U8(o, 0x79);
        u8 *g;

        if (func_003AFB00(id, 0) != 0)
            a = 1;
        if (func_003AFB00(id, 1) != 0)
            b = 1;
        if (func_003AFB00(id, 2) != 0)
            c = 1;
        d = func_003AFB00(id, 3) != 0;
        if ((U32(rec, 0xB8) & 0xC) != 0 && func_003AFB00(id, 4) != 0)
            e = 1;
        g = func_0034A740(o);
        if (g != 0 && func_0033B050((unsigned char **)g) != 0) {
            u8 order = func_00338410((u32)(PS2_ADDR(g) - 0x6A1D58) / 0x68)[0x27];

            if (order == 2)
                c = 1;
            else if (order == 1)
                b = 1;
            else if (order == 0)
                a = 1;
        }
    }
    n = a + b + own + c + d + e;
    if (n == 0)
        return 0;
    f = 1.0f / (float)n;
    k = *(int *)PS2_PTR(0x00410DAC + n * 4);
    t = (float)(S32(u, 0x138) % k) / (float)k;
    for (i = 0, x = 0.0f; i < n; i++, x += f) {
        if (t <= x || x + f < t) {
            w[i] = 0.0f;
        } else {
            w[i] = (t - x) / f * 2.0f;
            if (1.0f < w[i])
                w[i] = 2.0f - w[i];
        }
    }
    i = 0;
    if (a)
        blend_to(amb, VEC(0x00410D50), w[i++]);
    if (b)
        blend_to(amb, VEC(0x00410D60), w[i++]);
    if (own)
        blend_to(amb, VEC(0x00410D80), w[i++]);
    if (c)
        blend_to(amb, VEC(0x00410D70), w[i++]);
    if (d)
        blend_to(amb, VEC(0x00410D90), w[i++]);
    if (e)
        blend_to(amb, VEC(0x00410DA0), w[i]);
    return 1;
}

/* 0x0027A210, 0xC60 bytes. A unit's model lights for this frame (and its four weapon slots'):
 * the stage's light (func_0027A0C0 by the unit's ground cell +0xED); the area light the unit
 * stands in (+0xD5, 0x78E010: lights the players by their distance, under 500); the fire or
 * blast light at 0x76F790 within its radius; the ambient of the ground cell (func_0027A1B0),
 * tripled for a unit holding still, pulsing between its status colours, or flashing while it
 * clashes; a unit fixed in place (+0x15A 3) is lit flat. Written to the model's packet for this
 * frame (+0x40 the directions, +0x80 the colours) by func_00143268 / func_00143328. */
void func_0027A210(u8 *u)
{
    float l0[4], c0[4], l1[4] = { 0, 0, 0, 0 }, c1[4] = { 0, 0, 0, 1.0f };
    float l2[4] = { 0, 0, 0, 0 }, c2[4] = { 0, 0, 0, 1.0f }, amb[4];
    int fixed = (signed char)U8(u, 0x19C) < 0 && U8(u, 0x15A) == 3;
    int i;
    u8 *s;

    if (S32(u, 0x11C) == 0)
        return;
    func_0027A0C0((unsigned int *)l0, (unsigned int *)c0, U8(u, 0xED));
    if (U8(u, 0xD5) != 0xFF) {
        u8 *area = (u8 *)PS2_PTR(0x0078E010 + U8(u, 0xD5) * 0x40);

        if (SETTING_VIEW == 4 || SETTING_VIEW == 2) {
            /* none: the defaults */
        } else if (area[0xC] != 0) {
            const float *lp = (const float *)(area + 0x30);
            float len;

            for (i = 0; i < 4; i++)
                l1[i] = F32(u, 0x40 + i * 4) - lp[i];
            l1[1] = 0.0f;
            if (U8(u, 0x14E) < 2) {
                float k = (500.0f - sqrtf(l1[0] * l1[0] + l1[2] * l1[2])) / 500.0f;

                if (1.0f < k)
                    k = 1.0f;
                if (k < 0.0f)
                    k = 0.0f;
                for (i = 0; i < 4; i++)
                    c1[i] = VEC(0x0040DB30)[i] * k;
            } else {
                for (i = 0; i < 4; i++)
                    c1[i] = VEC(0x0040DB30)[i];
            }
            len = SW2E_NZ(sqrtf(l1[0] * l1[0] + l1[1] * l1[1] + l1[2] * l1[2]));
            for (i = 0; i < 3; i++)
                l1[i] = l1[i] * (1.0f / len);
            l1[3] = 0.0f;
        }
    }
    if ((SETTING_FLAGS & 0x800000) == 0 && (SETTING_FLAGS & 0x2000000) == 0
        && *(int *)PS2_PTR(0x0076F7B0) >= 1) {
        const float *fp = VEC(0x0076F790);
        float len, k = 0.0f, r = *(float *)PS2_PTR(0x0076F7B8);

        for (i = 0; i < 4; i++)
            l2[i] = F32(u, 0x90 + i * 4) - fp[i];
        len = sqrtf(l2[0] * l2[0] + l2[1] * l2[1] + l2[2] * l2[2]);
        if (0.0001f < len)
            for (i = 0; i < 4; i++)
                l2[i] = l2[i] * (1.0f / len);
        if (len < r)
            k = 1.0f - len / r;
        k = k * ((float)*(int *)PS2_PTR(0x0076F7B4) / (float)*(int *)PS2_PTR(0x0076F7B0)) * 128.0f;
        for (i = 0; i < 4; i++)
            c2[i] = VEC(0x0076F7A0)[i] * k;
    }
    if (!fixed) {
        func_0027A1B0((unsigned int *)amb, U8(u, 0xED));
        if ((SETTING_FLAGS & 0x800000) == 0 && (SETTING_FLAGS & 0x2000000) == 0) {
            if ((signed char)U8(u, 0x19C) < 0 && (U8(u, 0x15A) == 0 || U8(u, 0x15A) == 1)) {
                for (i = 0; i < 3; i++)
                    amb[i] = amb[i] * 3.0f < 255.0f ? amb[i] * 3.0f : 255.0f;
            } else if (status_pulse(u, amb) == 0) {
                int t = S32(u, 0x138) % 0x20;

                if ((U8(u, 0x19C) & 2) != 0 && SETTING_VIEW != 4) {
                    if (0x10 < t)
                        t = 0x20 - t;
                    blend_to(amb, VEC(0x00410DD0), (float)t / 16.0f);
                }
            }
        }
    } else {
        amb[0] = 242.25f;
        amb[1] = 242.25f;
        amb[2] = 242.25f;
        amb[3] = 1.0f;
    }
    {
        u8 *m = PTR(u, 0x11C) + SP_FRAME * 0xD0;

        func_00143268((float *)(m + 0x40), l0, l1, l2);
        func_00143328((float *)(m + 0x80), c0, c1, c2, amb);
    }
    for (i = 0, s = u; i < 4; i++, s += 0x70) {
        if ((U8(s, 0x2DC) & 1) != 0 && (U8(s, 0x2DC) & 4) != 0) {
            u8 *w = PTR(s, 0x2D4) + SP_FRAME * 0xD0;

            func_00143268((float *)(w + 0x40), l0, l1, l2);
            func_00143328((float *)(w + 0x80), c0, c1, c2, amb);
        }
    }
}
