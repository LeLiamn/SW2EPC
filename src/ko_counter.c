/*
 * ko_counter.c - the battle KO counter (rolling digits of a player's count), a pulsing HUD
 * sprite, a range test between two units, a 3D sound source setter and a nearby-enemy pick.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_KO_COUNTER_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float vu0_sin(float a);                       /* VU0 micro subroutine 0x00 */

#define PI_F 3.1415927f

#define RAND_SEED (*(u32 *)PS2_PTR(0x7000015C))     /* (scratchpad) the LCG random seed */
#define FRAME_SET (*(u32 *)PS2_PTR(0x70000150))     /* (scratchpad) the frame buffer set in use */
#define Y_SCALE (*(int *)PS2_PTR(0x70000154))       /* (scratchpad) the vertical scale divisor */

/* The per-player counter records: 0x2C bytes at 0x7325E8 (+0x14 target count, +0x1C shown count,
 * +0x25 timer, +0x26 phase). */
#define KO_REC(p) (0x007325E8 + (p) * 0x2C)
#define KO_TARGET(p) (*(int *)PS2_PTR(KO_REC(p) + 0x14))
#define KO_SHOWN(p) (*(int *)PS2_PTR(KO_REC(p) + 0x1C))
#define KO_TIMER(p) (*(u8 *)PS2_PTR(KO_REC(p) + 0x25))
#define KO_PHASE(p) (*(u8 *)PS2_PTR(KO_REC(p) + 0x26))

#define RGBA_GREY 0x3F80000000808080ull   /* RGB 0x80, Q 1.0, alpha added above bit 24 */

/* A GS XYZ2 from a screen point (VU0 vftoi4 of (x + 1792, y * 7/6 / 2 + 1936, 65534)). */
static u64 hud_xyz(float x, float y)
{
    int ix = (int)((x + 1792.0f) * 16.0f);
    int iy = (int)((y * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
    int iz = (int)(65534.0f * 16.0f);

    return (u64)(long long)(iz >> 4) << 32 | (u64)(long long)ix | (u64)(long long)iy << 16;
}

/* A GS XYZ2 from integer coordinates already in GS units, Z 0xFFFE. */
static u64 hud_xyz_int(int x, int y)
{
    return (u64)(long long)x | (u64)(long long)y << 16 | 0xFFFEull << 32;
}

/* The RGBAQ of the grey colour with alpha `a`. */
static u64 grey_alpha(int a)
{
    return (u64)(long long)a << 24 | RGBA_GREY;
}

/* The UV pair of digit `d` of the counter font: cells 40 x 48 from (200, 0), five per row. */
static u64 digit_uv0(int d)
{
    return (u64)(long long)(((d % 5) * 40 + 200) * 0x10 | 8)
           | (u64)(long long)((d / 5) * 0x300 | 8) << 16;
}

static u64 digit_uv1(int d)
{
    return (u64)(long long)(((d % 5) * 40 + 240) * 0x10 | 8)
           | (u64)(long long)(((d / 5) * 0x30 + 0x30) * 0x10 | 8) << 16;
}

/* 0x00266370, 0x198C bytes. Updates the KO counter of player `p` in the frame's packet: the
 * header sprite (popping in at phase 0, pulsing at phase 4), then each digit of the shown count
 * (phase 0 zoom in, phase 2 grow and fade, phase 3 shrink, otherwise a digit that rolls to the
 * next value). When the timer runs out the phase moves on and the shown count steps 100, 10 or 1
 * toward the target. */
void func_00266370(int p)
{
    int off = 0, digits, shown, next, diff, i;
    u32 pk;
    float t, s, w, h, x, y;
    float a16, y0, a25, a100, d100, d16;
    u64 rgba16;

#define Q(o) (*(u64 *)PS2_PTR(pk + (o)))

    if ((*(u32 *)PS2_PTR(0x00669F60) & 2) != 0 && p != 0)
        off = 0xC0;                       /* the second player's counter lower on the screen */
    digits = func_001A2970(KO_SHOWN(p));
    pk = *(u32 *)PS2_PTR(0x00732500 + FRAME_SET * 4) + p * 0x1380;

    /* The header sprite. */
    if (KO_PHASE(p) == 0) {
        s = 1.0f - (float)KO_TIMER(p) / 16.0f;
        w = s * 7.5000005f + 25.0f;
        h = s * 6.3f + 21.0f;
        x = 480.0f - (w - 25.0f) * 0.5f;
        y = ((float)off + 157.0f + 0.0f) - (h - 21.0f) * 0.5f;
        Q(0x1B7A0) = hud_xyz(x, y);
        Q(0x1B7B0) = hud_xyz(x + w, y + h);
        Q(0x1B790) = grey_alpha((int)(s * 128.0f));
    } else if (KO_PHASE(p) == 4) {
        s = (float)KO_TIMER(p) / 100.0f;
        w = s * 0.2f + 25.0f;
        h = s * 0.2f + 21.0f;
        x = 480.0f - (w - 25.0f) * 0.5f;
        y = ((float)off + 157.0f + 0.0f) - (h - 21.0f) * 0.5f;
        Q(0x1B7A0) = hud_xyz(x, y);
        Q(0x1B7B0) = hud_xyz(x + w, y + h);
        Q(0x1B790) = grey_alpha((int)(s * 128.0f));
    } else {
        Q(0x1B7A0) = hud_xyz(477.0f, (float)off + 153.0f);
        Q(0x1B7B0) = hud_xyz(507.0f, (float)off + 153.0f + 25.0f);
        Q(0x1B790) = 0x3F80000080808080ull;
    }

    /* The value the digits roll to. */
    shown = KO_SHOWN(p);
    diff = KO_TARGET(p) - shown;
    if (diff >= 100)
        next = shown + 100;
    else if (diff >= 10)
        next = shown + 10;
    else if (diff >= 1)
        next = shown + 1;
    else
        next = shown;

    if (digits > 0) {
        t = (float)KO_TIMER(p);
        a16 = 1.0f - t / 16.0f;
        y0 = (float)off + 153.0f;
        a25 = 1.0f - t / 25.0f;
        a100 = 1.0f - t / 100.0f;
        d100 = 1.0f - a100;
        d16 = 1.0f - a16;
        rgba16 = grey_alpha((int)(a16 * 128.0f));
        for (i = 0; i < digits; i++) {
            u32 slot = (u32)(4 - i) * 0x50;          /* digit slots right to left */
            u8 phase = KO_PHASE(p);

            if (phase == 0) {
                w = a16 * 5.4f + 18.0f;
                x = 467.0f - (w - 18.0f);
                h = a16 * 6.3f + 21.0f;
                y = ((float)off + 157.0f) - (h - 21.0f);
                Q(slot + 0x1B7F0) = hud_xyz(x, y);
                Q(slot + 0x1B800) = hud_xyz(x + w, y + h);
                Q(slot + 0x1B7E0) = rgba16;
            } else if (phase == 2) {
                s = (1.0f - a25) * 0.3f + 1.0f;
                w = s * 21.0f;
                h = s * 25.0f;
                x = ((float)(0x1D0 - i * 0x10) + 0.0f) - (w - 21.0f) * 0.5f;
                y = (y0 + 0.0f) - (h - 25.0f) * 0.5f;
                Q(slot + 0x1B7F0) = hud_xyz(x, y);
                Q(slot + 0x1B9A0) = hud_xyz(x, y);
                x += w;
                y += h;
                Q(slot + 0x1B800) = hud_xyz(x, y);
                Q(slot + 0x1B9B0) = hud_xyz(x, y);
                Q(slot + 0x1B7E0) = grey_alpha((int)(a25 * 128.0f));
                Q(slot + 0x1B990) = grey_alpha((int)(a25 * 32.0f));
                Q(slot + 0x1B7E8) = digit_uv0(shown % 10);
                Q(slot + 0x1B7F8) = digit_uv1(shown % 10);
                Q(slot + 0x1B998) = Q(slot + 0x1B7E8);
                Q(slot + 0x1B9A8) = Q(slot + 0x1B7F8);
                Q(0x1B960) = 0x48;
                Q(0x1B968) = 0x43;
            } else if (phase == 3) {
                float x0 = (float)(0x1D0 - i * 0x10), sq;

                s = a100 * 1.4f + 1.0f;
                w = s * 21.0f;
                h = s * 25.0f;
                x = (x0 + 0.0f) - (w - 21.0f) * 0.5f;
                y = (y0 + 0.0f) - (h - 25.0f) * 0.5f;
                Q(slot + 0x1B9A0) = hud_xyz(x, y);
                Q(slot + 0x1B9B0) = hud_xyz(x + w, y + h);
                Q(slot + 0x1B990) = grey_alpha((int)(d100 * 32.0f));
                Q(slot + 0x1B7F0) = hud_xyz(x0 - 0.0f, y0 - 0.0f);
                Q(slot + 0x1B800) = hud_xyz(x0 - 0.0f + 21.0f, y0 - 0.0f + 25.0f);
                sq = d100 * d100;
                if (sq < 0.0f)                       /* (max.s with 0) */
                    sq = 0.0f;
                Q(slot + 0x1B7E0) = grey_alpha((int)(sq * 128.0f));
            } else {
                int d = shown % 10, n = next % 10;
                int x0 = (int)(float)(0x1D0 - i * 0x10);
                int gy = ((int)y0 * 640 / 480 * 448) / 512;

                if (n == d) {
                    Q(slot + 0x1B7E0) = 0x3F80000080808080ull;
                    Q(slot + 0x1B7E8) = digit_uv0(d);
                    Q(slot + 0x1B7F8) = digit_uv1(d);
                    Q(slot + 0x1B7F0) = hud_xyz_int(x0 * 0x10 + 0x7000, gy * 8 + 0x7900);
                    Q(slot + 0x1B800) = hud_xyz_int((x0 + 0x15) * 0x10 + 0x7000, (gy + 0x1C) * 8 + 0x7900);
                    Q(slot + 0x1B9A0) = 0;
                    Q(slot + 0x1B9B0) = 0;
                } else {
                    float fx = (float)(0x1D0 - i * 0x10);

                    Q(slot + 0x1B7E0) = grey_alpha((int)(d16 * 128.0f));
                    Q(slot + 0x1B7E8) = digit_uv0(d);
                    Q(slot + 0x1B7F8) = digit_uv1(d);
                    x = d16 * 46.0f + fx + 0.0f;
                    y = (25.0f - a16 * 25.0f) * 0.5f + y0 + 0.0f;
                    Q(slot + 0x1B7F0) = hud_xyz_int(x0 * 0x10 + 0x7000, gy * 8 + 0x7900);
                    Q(slot + 0x1B800) = hud_xyz_int((x0 + 0x15) * 0x10 + 0x7000, (gy + 0x1C) * 8 + 0x7900);
                    Q(slot + 0x1B9A0) = hud_xyz(x, y);
                    Q(slot + 0x1B9B0) = hud_xyz(x + d16 * 21.0f + 21.0f, y + a16 * 25.0f);
                    Q(slot + 0x1B990) = rgba16;
                    Q(slot + 0x1B998) = digit_uv0(n);
                    Q(slot + 0x1B9A8) = digit_uv1(n);
                }
            }
            shown /= 10;
            next /= 10;
        }
    }

    /* The timer and the phase changes. */
    if (KO_TIMER(p) != 0) {
        KO_TIMER(p)--;
        if (KO_TIMER(p) == 0) {
            u8 phase = KO_PHASE(p);

            if (phase == 0) {
                KO_PHASE(p) = 1;
            } else if (phase == 2) {
                KO_SHOWN(p) = KO_TARGET(p);
                KO_TIMER(p) = 100;
                KO_PHASE(p) = 3;
            } else if (phase == 3) {
                KO_PHASE(p) = 4;
                func_002695F0(p);
            } else {
                shown = KO_SHOWN(p);
                diff = KO_TARGET(p) - shown;
                if (diff >= 100)
                    KO_SHOWN(p) = shown + 100;
                else if (diff >= 10)
                    KO_SHOWN(p) = shown + 10;
                else if (diff > 0)
                    KO_SHOWN(p) = shown + 1;
                if (KO_SHOWN(p) < KO_TARGET(p))
                    KO_TIMER(p) = 0x10;
            }
        }
    }
#undef Q
}

/* 0x00271C40, 0xA8 bytes. Range test between soldier `s` and its target (+8, PS2 address; each
 * has its unit at +0x14, position at unit +0x90), on the ground plane (x, z): with `outside` 0,
 * 1 when the target is within `r`; otherwise 1 when it is at `r` or farther. 1 without target. */
int func_00271C40(float r, u8 *s, int outside)
{
    u32 tgt = *(u32 *)(s + 8);
    float *a, *b, dx, dz, d;

    if (tgt == 0)
        return 1;
    b = (float *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(tgt) + 0x14) + 0x90);
    a = (float *)PS2_PTR(*(u32 *)(s + 0x14) + 0x90);
    dx = b[0] - a[0];
    dz = b[2] - a[2];
    d = dx * dx + dz * dz;
    if (outside == 0)
        return d <= r * r ? 1 : 0;
    return d < r * r ? 0 : 1;
}

/* 0x00274550, 0x4C0 bytes. Draws a pulsing sprite (image 0x31 of the pack at 0x76F3AC, grey
 * level 0x46 + 58 * sin of a random phase) over one of two windows (0x76F5D8 when 0x76F3D8 is
 * set, else 0x76F5EC), then two labels in both windows: 0x32 / 0x3B and 0x744C0() + 0x34 / + 0x3C
 * depending on 0x76F3D8. */
void func_00274550(void)
{
    u64 h;
    u8 *pk;
    short rect[4];                      /* x, y, w, h */
    u8 alpha;
    u32 iw, ih;
    short u, v;
    float sn;
    int c, gy0, gy1;
    u8 *win_a = (u8 *)PS2_PTR(0x0076F5D8), *win_b = (u8 *)PS2_PTR(0x0076F5EC);
    int sel = *(int *)PS2_PTR(0x0076F3D8);

    h = func_002790E0(0x31, 1);
    if (sel != 0)
        func_001AE550(1.0f, win_a, rect, &alpha, 0);
    else
        func_001AE550(1.0f, win_b, rect, &alpha, 0);
    func_001AC0A0((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0076F3AC)), 0x31, &iw, &ih);
    u = (short)iw;
    v = (short)ih;
    sn = vu0_sin((float)((u32)func_001020C0() % 50) * PI_F / 50.0f);
    pk = func_00105860(h, 0);
    c = (((int)(sn * 58.0f) & 0xFF) + 0x46) & 0xFF;
    *(u64 *)(pk + 0x20) = (u64)c << 16 | (u64)c | (u64)c << 8 | 0x3F80000080000000ull;
    *(u64 *)(pk + 0x28) = 0x80008;
    *(u64 *)(pk + 0x38) = (u64)(long long)(int)(u << 4 | 8) | (u64)(long long)(int)(v << 4 | 8) << 16;
    gy0 = (rect[1] * 640 / 480 * 448) / 512;
    *(u64 *)(pk + 0x30) = (u64)(long long)(rect[0] * 0x10 + 0x7000)
                          | (u64)(long long)((gy0 * 0x10 - 0xE00) / Y_SCALE + 0x8000) << 16
                          | 0xFFFEull << 32;
    gy1 = (rect[3] * 640 / 480 * 448) / 512;
    *(u64 *)(pk + 0x40) = (u64)(long long)((rect[2] + rect[0]) * 0x10 + 0x7000)
                          | (u64)(long long)(((gy1 + gy0) * 0x10 - 0xE00) / Y_SCALE + 0x8000) << 16
                          | 0xFFFEull << 32;
    func_00105900(pk, 1);
    if (sel != 0) {
        func_001AE550(1.0f, win_a, rect, &alpha, 0);
        func_00278FC0(func_002744C0() + 0x34, (u16 *)rect, alpha, 0, 1);
        func_001AE550(1.0f, win_b, rect, &alpha, 0);
        func_00278FC0(0x3B, (u16 *)rect, alpha, 0, 1);
    } else {
        func_001AE550(1.0f, win_a, rect, &alpha, 0);
        func_00278FC0(0x32, (u16 *)rect, alpha, 0, 1);
        func_001AE550(1.0f, win_b, rect, &alpha, 0);
        func_00278FC0(func_002744C0() + 0x3C, (u16 *)rect, alpha, 0, 1);
    }
}

/* 0x0027A080, 0x40 bytes. Sets the 3D sound source at 0x76F790: position (16 bytes from `pos`),
 * the parameters of kind `kind` (table 0x43FDB0, 16 bytes each), `value` twice (+0x20, +0x24)
 * and the radius (+0x28). */
void func_0027A080(float radius, u8 *pos, int kind, int value)
{
    u32 *src = (u32 *)PS2_PTR(0x0076F790);
    u32 *tab = (u32 *)PS2_PTR(0x0043FDB0 + kind * 0x10);
    int k;

    for (k = 0; k < 4; k++)
        src[k] = ((u32 *)pos)[k];
    for (k = 0; k < 4; k++)
        src[4 + k] = tab[k];
    *(float *)(src + 10) = radius;
    src[8] = (u32)value;
    src[9] = (u32)value;
}

/* 0x0027B350, 0x2B4 bytes. Picks a target for soldier `s` among the 118 officer records from a
 * random start (0x6A3A30 + (k + 4) * 0xC0): active (+0xB8 bit 0, not bit 1), another side (unit
 * +0x79) and not down (unit +0x84 bit 1), within `dist2` (squared, x/z plane) of the command
 * position `cmd` (+0x14 -> +0x40), not blocked (0x190610) and fewer than 4 field cells away by
 * route (0x18F6F0). Stores it in +8 (clearing +0xBC bit 1 when it changes) and returns 1, else 0. */
int func_0027B350(float dist2, u8 *s, u8 *cmd)
{
    u8 side = *((u8 *)PS2_PTR(*(u32 *)(s + 0x10)) + 0x79);
    float own[4], pos[4], cell[4], dx, dz;
    u16 own_cell, cell2;
    u32 k, n;
    int j;

    for (j = 0; j < 4; j++)
        own[j] = ((float *)PS2_PTR(*(u32 *)(cmd + 0x14) + 0x40))[j];
    func_00191200(cell, own);
    ((u8 *)&own_cell)[0] = (u8)((int)cell[0] / 5000);
    ((u8 *)&own_cell)[1] = (u8)((int)cell[1] / 5000);
    RAND_SEED = RAND_SEED * 0x41C64E6D + 0x3039;
    k = (RAND_SEED >> 16 & 0xFFFF) % 0x76;
    for (n = 0; n < 0x76; n++) {
        u32 rec = 0x006A3A30 + (k + 4) * 0xC0;
        u8 *r = (u8 *)PS2_PTR(rec), *unit;

        if (k < 0x75)
            k++;
        else
            k = 0;
        if ((*(u32 *)(r + 0xB8) & 1) == 0 || (*(u32 *)(r + 0xB8) & 2) != 0)
            continue;
        unit = (u8 *)PS2_PTR(*(u32 *)(r + 0x10));
        if (side == unit[0x79] || (*(u32 *)(unit + 0x84) & 2) != 0)
            continue;
        for (j = 0; j < 4; j++)
            pos[j] = ((float *)PS2_PTR(*(u32 *)(r + 0x14) + 0x40))[j];
        dx = own[0] - pos[0];
        dz = own[2] - pos[2];
        if (!(dx * dx + dz * dz <= dist2))
            continue;
        if (func_00190610(pos, 2) != 0)
            continue;
        func_00191200(cell, pos);
        ((u8 *)&cell2)[0] = (u8)((int)cell[0] / 5000);
        ((u8 *)&cell2)[1] = (u8)((int)cell[1] / 5000);
        if ((func_0018F6F0(&own_cell, &cell2, 0) & 0xFFFF) < 4) {
            if (*(u32 *)(s + 8) != rec)
                *(u32 *)(s + 0xBC) &= ~2u;
            *(u32 *)(s + 8) = rec;
            return 1;
        }
    }
    return 0;
}
