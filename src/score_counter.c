/*
 * score_counter.c - an animated on-screen number counter (rolling digits drawn as GS sprites).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SCORE_COUNTER_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Counter records: 0x2C bytes each at g_00732220 + 0x3C8 (+0x14 value to reach, +0x1C value shown,
 * +0x25 timer, +0x26 state). */
extern u8 g_00732220[];
extern u32 g_00732500[];                 /* packet of each frame (PS2 addresses) */
#define FRAME_SET (*(int *)PS2_PTR(0x70000150))

/* A point of the 640 x 480 screen. */
typedef struct {
    float x, y, z, w;
} ScrPoint;

static inline u64 gs_point(const ScrPoint *at)
{
    int i[4];
    ScrPoint v;

    v4_copy(&v, at);
    v.x += 1792.0f;
    v.y += 1936.0f;
    v.z = 65534.0f - v.z;
    v4_ftoi4(i, &v);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

static inline u64 screen_point(const ScrPoint *at)
{
    ScrPoint p;

    v4_copy(&p, at);
    p.y = 0.5f * (1.1666666f * p.y);
    return gs_point(&p);
}

static inline long long gs_xyz(int x, int y, long long z)
{
    return (long long)x | (long long)y << 16 | z << 32;
}

#define P64(p, o) (*(u64 *)((p) + (o)))
#define ALPHA(a) ((long long)(int)(a) << 24 | 0x3F80000000808080)
#define LINE_448(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define XYZ_AT(x, y) gs_xyz((x) * 0x10 + 0x7000, (y) * 8 + 0x7900, 0xFFFE)
#define UV_LOW ((long long)(u * 0x10 | 8) | (long long)(t * 0x10 | 8) << 16)
#define UV_HIGH ((long long)((u + 0x28) * 0x10 | 8) | (long long)((t + 0x30) * 0x10 | 8) << 16)

static inline void put_cell(u8 *s, int x, int y, int w, int h, int u, int t, u64 c)
{
    P64(s, 0x20) = c;
    P64(s, 0x28) = UV_LOW;
    P64(s, 0x38) = UV_HIGH;
    P64(s, 0x30) = XYZ_AT(x, LINE_448(y));
    P64(s, 0x40) = XYZ_AT(x + w, LINE_448(y) + h);
}

/* 0x002649C0, 0x19A4 bytes, matching. Updates counter `n`'s sprites in the current packet buffer: a header
 * sprite (zooms in in state 0, grows in state 4), then one digit sprite per digit, which zoom in
 * (state 0), pop out with a ghost (states 2 and 3) or roll toward the target value (other states,
 * old digit fading out while the new one grows). Then counts the timer down and advances the
 * state or the value. */
void func_002649C0(int n)
{
    u8 *r = g_00732220 + n * 0x2C + 0x3C8;
    u8 *pk = (u8 *)PS2_PTR(g_00732500[FRAME_SET]);
    int digits = func_001A2970(*(int *)(r + 0x1C));
    ScrPoint v;
    ScrPoint o;
    u8 *s;
    u8 *g;
    int i;
    int value;
    int next;
    int diff;
    int left;
    int d;
    int e;
    int u;
    int t;
    float k;
    float w;
    float h;
    float f;

    v.z = 0.0f;
    v.w = 0.0f;
    if (r[0x26] == 0) {
        k = 1.0f - (float)r[0x25] / 16.0f;
        w = 50.0f + 15.000001f * k;
        h = 43.0f + 12.900001f * k;
        v.x = 455.0f - 0.5f * (w - 50.0f);
        v.y = 319.0f - 0.5f * (h - 43.0f);
        s = pk + n * 0x1380 + 0x1B770;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * k);
    } else if (r[0x26] == 4) {
        k = (float)r[0x25] / 100.0f;
        w = 50.0f + 0.2f * k;
        h = 43.0f + 0.2f * k;
        v.x = 455.0f - 0.5f * (w - 50.0f);
        v.y = 319.0f - 0.5f * (h - 43.0f);
        s = pk + n * 0x1380 + 0x1B770;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * k);
    } else {
        w = 60.0f;
        h = 51.0f;
        v.x = 447.0f;
        v.y = 312.0f;
        s = pk + n * 0x1380 + 0x1B770;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = 0x3F80000080808080;
    }
    value = *(int *)(r + 0x1C);
    diff = *(int *)(r + 0x14) - value;
    if (diff >= 100)
        next = value + 100;
    else if (diff >= 10)
        next = value + 10;
    else if (diff > 0)
        next = value + 1;
    else
        next = value;
    left = r[0x25];
    for (i = 0; digits > i; i++) {
        if (r[0x26] == 0) {
            k = 1.0f - (float)left / 16.0f;
            w = 36.0f + 10.8f * k;
            h = 43.0f + 12.900001f * k;
            v.x = 428.0f - (w - 36.0f);
            v.y = 320.0f - (h - 43.0f);
            s = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
            P64(s, 0x30) = screen_point(&v);
            v.x += w;
            v.y += h;
            P64(s, 0x40) = screen_point(&v);
            P64(s, 0x20) = ALPHA(128.0f * k);
        } else if (r[0x26] == 2) {
            k = 1.0f - (float)left / 25.0f;
            v.x = (float)(0x197 - i * 0x43);
            v.y = 276.0f;
            s = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
            g = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B970;
            w = 43.0f * (2.2f + (1.0f - k));
            h = 51.0f * (2.2f + (1.0f - k));
            v.x -= 0.5f * (w - 94.6f);
            v.y -= 0.5f * (h - 112.200005f);
            P64(s, 0x30) = screen_point(&v);
            P64(g, 0x30) = screen_point(&v);
            v.x += w;
            v.y += h;
            P64(s, 0x40) = screen_point(&v);
            P64(g, 0x40) = screen_point(&v);
            P64(s, 0x20) = ALPHA(128.0f * k);
            P64(g, 0x20) = ALPHA(32.0f * k);
            d = value % 10;
            u = d % 5 * 0x28 + 200;
            t = d / 5 * 0x30;
            P64(s, 0x28) = UV_LOW;
            P64(s, 0x38) = UV_HIGH;
            P64(g, 0x28) = P64(s, 0x28);
            P64(g, 0x38) = P64(s, 0x38);
            s = pk + n * 0x1380 + 0x1B960;
            P64(s, 0) = 0x48;
            P64(s, 8) = 0x43;
        } else if (r[0x26] == 3) {
            v.x = (float)(0x197 - i * 0x43);
            k = 1.0f - (float)left / 100.0f;
            v.y = 276.0f;
            v4_copy(&o, &v);
            w = 43.0f * (2.2f + 1.4f * k);
            h = 51.0f * (2.2f + 1.4f * k);
            o.x -= 0.5f * (w - 94.6f);
            o.y -= 0.5f * (h - 112.200005f);
            s = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
            g = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B970;
            P64(g, 0x30) = screen_point(&o);
            o.x += w;
            o.y += h;
            P64(g, 0x40) = screen_point(&o);
            P64(g, 0x20) = ALPHA(32.0f * (1.0f - k));
            f = (1.0f - k) * (1.0f - k);
            w = 94.6f;
            h = 112.200005f;
            v.x -= 0.5f * (w - 94.6f);
            v.y -= 0.5f * (h - 112.200005f);
            P64(s, 0x30) = screen_point(&v);
            v.x += w;
            v.y += h;
            P64(s, 0x40) = screen_point(&v);
            P64(s, 0x20) = ALPHA(128.0f * f_max(0.0f, f));
        } else {
            v.x = (float)(0x1A4 - i * 0x20);
            v.y = 312.0f;
            d = value % 10;
            u = d % 5 * 0x28 + 200;
            t = d / 5 * 0x30;
            e = next % 10;
            if (e == d) {
                s = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
                put_cell(s, (int)v.x, (int)v.y, 0x2B, 0x3B, u, t, 0x3F80000080808080);
                g = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B970;
                P64(g, 0x30) = 0;
                P64(g, 0x40) = 0;
            } else {
                k = 1.0f - (float)left / 16.0f;
                s = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
                put_cell(s, (int)v.x, (int)v.y, 0x2B, 0x3B, u, t, ALPHA(128.0f * (1.0f - k)));
                w = 43.0f + 43.0f * (1.0f - k);
                h = 51.0f * k;
                v.x += 92.0f * (1.0f - k);
                v.y += 0.5f * (51.0f - h);
                u = e % 5 * 0x28 + 200;
                t = e / 5 * 0x30;
                g = pk + n * 0x1380 + (4 - i) * 0x50 + 0x1B970;
                P64(g, 0x30) = screen_point(&v);
                v.x += w;
                v.y += h;
                P64(g, 0x40) = screen_point(&v);
                P64(g, 0x20) = ALPHA(128.0f * k);
                P64(g, 0x28) = UV_LOW;
                P64(g, 0x38) = UV_HIGH;
            }
        }
        value /= 10;
        next /= 10;
    }
    if (r[0x25] > 0) {
        r[0x25]--;
        if (r[0x25] == 0) {
            if (r[0x26] == 0) {
                r[0x26] = 1;
            } else if (r[0x26] == 2) {
                *(int *)(r + 0x1C) = *(int *)(r + 0x14);
                r[0x25] = 100;
                r[0x26] = 3;
            } else if (r[0x26] == 3) {
                r[0x26] = 4;
                func_002695F0(n);
            } else {
                diff = *(int *)(r + 0x14) - *(int *)(r + 0x1C);
                if (diff >= 100)
                    *(int *)(r + 0x1C) += 100;
                else if (diff >= 10)
                    *(int *)(r + 0x1C) += 10;
                else if (diff > 0)
                    *(int *)(r + 0x1C) += 1;
                if (*(int *)(r + 0x1C) < *(int *)(r + 0x14))
                    r[0x25] = 16;
            }
        }
    }
}
