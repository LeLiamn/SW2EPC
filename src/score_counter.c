/*
 * score_counter.c - an animated on-screen number counter (rolling digits drawn as GS sprites).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SCORE_COUNTER_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Counter records: 0x2C bytes each from 0x7325E8. */
#define CNT_REC(n) ((u8 *)PS2_PTR(0x007325E8 + (n) * 0x2C))
#define CNT_TARGET(c) (*(int *)((c) + 0x14))   /* value to reach? */
#define CNT_VALUE(c) (*(int *)((c) + 0x1C))    /* value shown */
#define CNT_TIMER(c) (*(u8 *)((c) + 0x25))
#define CNT_STATE(c) (*(u8 *)((c) + 0x26))

#define Q64(p, o) (*(u64 *)((p) + (o)))

/* An RGBAQ: grey 0x80 colour, alpha `a`, Q = 1.0. */
static u64 cnt_rgba(int a)
{
    return (u64)(long long)a << 24 | 0x3F80000000808080ULL;
}

/* A GS XYZ2 from GS window coordinates, z 65534 (VU0 vftoi4: x/y times 16, z kept whole). */
static u64 cnt_gs_xyz(float gx, float gy)
{
    int ix = (int)(gx * 16.0f), iy = (int)(gy * 16.0f), iz = (int)(65534.0f * 16.0f);

    return (u64)(long long)(iz >> 4) << 32 | (u64)(long long)ix | (u64)(long long)iy << 16;
}

/* Screen point (640 x 448 space, y scaled 7/6 * 1/2) to GS XYZ2 at window (1792, 1936). */
static u64 cnt_xyz(float x, float y)
{
    return cnt_gs_xyz(x + 1792.0f, y * 1.1666666f * 0.5f + 1936.0f);
}

/* Texture coordinates of digit `d` in the digit sheet: cells 40 x 48 from u 200, 5 per row
 * (UV fixed point 4 bits, plus half a texel). */
static u64 cnt_uv0(int d)
{
    int u = (d % 5) * 40 + 200, v = d / 5 * 48;

    return (u64)(long long)(u * 16 | 8) | (u64)(long long)(v * 16 | 8) << 16;
}

static u64 cnt_uv1(int d)
{
    int u = (d % 5) * 40 + 240, v = d / 5 * 48 + 48;

    return (u64)(long long)(u * 16 | 8) | (u64)(long long)(v * 16 | 8) << 16;
}

/* Value plus one step toward the target (100, 10 or 1 depending on the distance). */
static int cnt_step(int value, int target)
{
    int diff = target - value;

    if (diff >= 100)
        return value + 100;
    if (diff >= 10)
        return value + 10;
    if (diff >= 1)
        return value + 1;
    return value;
}

/* 0x002649C0, 0x19A4 bytes. Updates counter `n`'s sprites in the current packet buffer: a header
 * sprite (zooms in in state 0, grows in state 4), then one digit sprite per digit, which zoom in
 * (state 0), pop out with a ghost (states 2 and 3) or roll toward the target value (other states,
 * old digit fading out while the new one grows). Then counts the timer down and advances the
 * state or the value. */
void func_002649C0(int n)
{
    u8 *c = CNT_REC(n);
    u8 *pk = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x00732500 + *(int *)PS2_PTR(0x70000150) * 4)) + n * 0x1380;
    int digits = func_001A2970(CNT_VALUE(c));
    int value, next, i;

    /* Header sprite. */
    if (CNT_STATE(c) == 0) {
        float k = 1.0f - (float)CNT_TIMER(c) / 16.0f;
        float w = k * 15.000001f + 50.0f;
        float h = k * 12.900001f + 43.0f;
        float x = 455.0f - (w - 50.0f) * 0.5f;
        float y = 319.0f - (h - 43.0f) * 0.5f;

        Q64(pk, 0x1B7A0) = cnt_xyz(x, y);
        Q64(pk, 0x1B7B0) = cnt_xyz(x + w, y + h);
        Q64(pk, 0x1B790) = cnt_rgba((int)(k * 128.0f));
    } else if (CNT_STATE(c) == 4) {
        float k = (float)CNT_TIMER(c) / 100.0f;
        float g = k * 0.2f;
        float h = g + 43.0f;
        float w = g + 50.0f;
        float x = 455.0f - (w - 50.0f) * 0.5f;
        float y = 319.0f - (h - 43.0f) * 0.5f;

        Q64(pk, 0x1B7A0) = cnt_xyz(x, y);
        Q64(pk, 0x1B7B0) = cnt_xyz(x + w, y + h);
        Q64(pk, 0x1B790) = cnt_rgba((int)(k * 128.0f));
    } else {
        Q64(pk, 0x1B7A0) = cnt_gs_xyz(2239.0f, 2118.0f);   /* screen (447, 312) */
        Q64(pk, 0x1B7B0) = cnt_gs_xyz(2299.0f, 2147.75f);  /* screen (507, 363) */
        Q64(pk, 0x1B790) = 0x3F80000080808080ULL;
    }

    value = CNT_VALUE(c);
    next = cnt_step(value, CNT_TARGET(c));

    if (digits > 0) {
        float t = (float)CNT_TIMER(c);
        float in16 = 1.0f - t / 16.0f;       /* 0 -> 1 over 16 frames */
        float in25 = 1.0f - t / 25.0f;
        float scale2 = (1.0f - in25) + 2.2f;
        float w2 = scale2 * 43.0f;
        float h2 = scale2 * 51.0f;
        float in100 = 1.0f - t / 100.0f;
        float out100 = 1.0f - in100;
        float out16 = 1.0f - in16;
        u64 rgba_in16 = cnt_rgba((int)(in16 * 128.0f));

        for (i = 0; i < digits; i++) {
            u8 *s = pk + (4 - i) * 0x50;     /* digit sprites, last digit first */
            int state = CNT_STATE(c);

            if (state == 0) {
                float w = in16 * 10.8f + 36.0f;
                float h = in16 * 12.900001f + 43.0f;
                float x = 428.0f - (w - 36.0f);
                float y = 320.0f - (h - 43.0f);

                Q64(s, 0x1B7F0) = cnt_xyz(x, y);
                Q64(s, 0x1B800) = cnt_xyz(x + w, y + h);
                Q64(s, 0x1B7E0) = rgba_in16;
            } else if (state == 2) {
                float x = ((float)(0x197 - i * 0x43) + 0.0f) - (w2 - 94.6f) * 0.5f;
                float y = 276.0f - (h2 - 112.200005f) * 0.5f;
                int d = value % 10;

                /* The digit and its ghost both get the same rectangle. */
                Q64(s, 0x1B7F0) = cnt_xyz(x, y);
                Q64(s, 0x1B9A0) = cnt_xyz(x, y);
                Q64(s, 0x1B800) = cnt_xyz(x + w2, y + h2);
                Q64(s, 0x1B9B0) = cnt_xyz(x + w2, y + h2);
                Q64(s, 0x1B7E0) = cnt_rgba((int)(in25 * 128.0f));
                Q64(s, 0x1B990) = cnt_rgba((int)(in25 * 32.0f));
                Q64(s, 0x1B7E8) = cnt_uv0(d);
                Q64(s, 0x1B7F8) = cnt_uv1(d);
                Q64(s, 0x1B998) = Q64(s, 0x1B7E8);
                Q64(s, 0x1B9A8) = Q64(s, 0x1B7F8);
                Q64(pk, 0x1B960) = 0x48;     /* ? */
                Q64(pk, 0x1B968) = 0x43;
            } else if (state == 3) {
                float bx = (float)(0x197 - i * 0x43);
                float sc = in100 * 1.4f + 2.2f;
                float w = sc * 43.0f;
                float h = sc * 51.0f;
                float x = (bx + 0.0f) - (w - 94.6f) * 0.5f;
                float y = 276.0f - (h - 112.200005f) * 0.5f;
                float sq;

                /* Ghost shrinks back... */
                Q64(s, 0x1B9A0) = cnt_xyz(x, y);
                Q64(s, 0x1B9B0) = cnt_xyz(x + w, y + h);
                Q64(s, 0x1B990) = cnt_rgba((int)(out100 * 32.0f));
                /* ...while the digit sits at its final place (the original folds the y values). */
                bx = bx - 0.0f;
                Q64(s, 0x1B7F0) = cnt_xyz(bx, 276.0f);
                Q64(s, 0x1B800) = cnt_xyz(bx + 94.6f, 276.0f + 112.200005f);
                sq = out100 * out100;
                if (sq < 0.0f)
                    sq = 0.0f;
                Q64(s, 0x1B7E0) = cnt_rgba((int)(sq * 128.0f));
            } else {
                int d = value % 10;
                int dn = next % 10;
                float fx = (float)(0x1A4 - i * 0x20);
                int ix = (int)fx;
                /* Fixed row: y 312 converted 640/480 then 448/512 (= 364). */
                int iy = (int)312.0f * 640 / 480 * 448 / 512;
                u64 xyz0 = (u64)(long long)(ix * 16 + 0x7000) | (u64)(long long)(iy * 8 + 0x7900) << 16
                           | 0xFFFE00000000ULL;
                u64 xyz1 = (u64)(long long)((ix + 0x2B) * 16 + 0x7000)
                           | (u64)(long long)((iy + 0x3B) * 8 + 0x7900) << 16 | 0xFFFE00000000ULL;

                if (dn == d) {
                    Q64(s, 0x1B7E0) = 0x3F80000080808080ULL;
                    Q64(s, 0x1B7E8) = cnt_uv0(d);
                    Q64(s, 0x1B7F8) = cnt_uv1(d);
                    Q64(s, 0x1B7F0) = xyz0;
                    Q64(s, 0x1B800) = xyz1;
                    Q64(s, 0x1B9A0) = 0;
                    Q64(s, 0x1B9B0) = 0;
                } else {
                    float x = out16 * 92.0f + fx + 0.0f;
                    float y = (51.0f - in16 * 51.0f) * 0.5f + 312.0f;

                    /* Old digit fades out... */
                    Q64(s, 0x1B7E0) = cnt_rgba((int)(out16 * 128.0f));
                    Q64(s, 0x1B7E8) = cnt_uv0(d);
                    Q64(s, 0x1B7F8) = cnt_uv1(d);
                    Q64(s, 0x1B7F0) = xyz0;
                    Q64(s, 0x1B800) = xyz1;
                    /* ...while the new one grows in. */
                    Q64(s, 0x1B9A0) = cnt_xyz(x, y);
                    Q64(s, 0x1B9B0) = cnt_xyz(x + out16 * 43.0f + 43.0f, y + in16 * 51.0f);
                    Q64(s, 0x1B990) = rgba_in16;
                    Q64(s, 0x1B998) = cnt_uv0(dn);
                    Q64(s, 0x1B9A8) = cnt_uv1(dn);
                }
            }
            value /= 10;
            next /= 10;
        }
    }

    if (CNT_TIMER(c) != 0) {
        CNT_TIMER(c)--;
        if (CNT_TIMER(c) == 0) {
            switch (CNT_STATE(c)) {
            case 0:
                CNT_STATE(c) = 1;
                break;
            case 2:
                CNT_VALUE(c) = CNT_TARGET(c);
                CNT_TIMER(c) = 100;
                CNT_STATE(c) = 3;
                break;
            case 3:
                CNT_STATE(c) = 4;
                func_002695F0(n);
                break;
            default:
                CNT_VALUE(c) = cnt_step(CNT_VALUE(c), CNT_TARGET(c));
                if (CNT_VALUE(c) < CNT_TARGET(c))
                    CNT_TIMER(c) = 16;
                break;
            }
        }
    }
}
