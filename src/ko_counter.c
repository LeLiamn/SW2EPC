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
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define PI_F 3.1415927f

#define RAND_SEED (*(u32 *)PS2_PTR(0x7000015C))     /* (scratchpad) the LCG random seed */
#define FRAME_SET (*(u32 *)PS2_PTR(0x70000150))     /* (scratchpad) the frame buffer set in use */
#define Y_SCALE (*(int *)PS2_PTR(0x70000154))       /* (scratchpad) the vertical scale divisor */

/* The per-player counter records: 0x2C bytes each at g_00732220 + 0x3C8 (+0x14 value to reach, +0x1C value shown,
 * +0x25 timer, +0x26 state). */
extern u8 g_00732220[];
extern u32 g_00669F60[];
extern u8 g_0076F3A0[], g_0076F3D0[];     /* the main menu: +0xC its image pack; its choice, windows */
extern u8 g_00693970[];
extern u32 g_00732500[];                 /* packet of each frame (PS2 addresses) */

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

/* A digit cell at whole screen coordinates. */
static inline void put_cell(u8 *s, int x, int y, int w, int h, int u, int t, u64 c)
{
    P64(s, 0x20) = c;
    P64(s, 0x28) = UV_LOW;
    P64(s, 0x38) = UV_HIGH;
    P64(s, 0x30) = XYZ_AT(x, LINE_448(y));
    P64(s, 0x40) = XYZ_AT(x + w, LINE_448(y) + h);
}

/* 0x00266370, 0x1994 bytes, matching. Updates the KO counter of player `p` in the frame's packet: the
 * header sprite (popping in at phase 0, pulsing at phase 4), then each digit of the shown count
 * (phase 0 zoom in, phase 2 grow and fade, phase 3 shrink, otherwise a digit that rolls to the
 * next value). When the timer runs out the phase moves on and the shown count steps 100, 10 or 1
 * toward the target. */
void func_00266370(int p)
{
    u8 *r = g_00732220 + p * 0x2C + 0x3C8;
    u8 *pk = (u8 *)PS2_PTR(g_00732500[FRAME_SET]);
    int off = 0;
    int digits;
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

    if (g_00669F60[0] & 2)
        off = p == 0 ? 0 : 0xC0;
    digits = func_001A2970(*(int *)(r + 0x1C));
    v.z = 0.0f;
    v.w = 0.0f;
    if (r[0x26] == 0) {
        k = 1.0f - (float)r[0x25] / 16.0f;
        w = 25.0f + 7.5000005f * k;
        h = 21.0f + 6.3f * k;
        v.x = 480.0f - 0.5f * (w - 25.0f);
        v.y = 157.0f + (float)off - 0.5f * (h - 21.0f);
        s = pk + p * 0x1380 + 0x1B770;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * k);
    } else if (r[0x26] == 4) {
        k = (float)r[0x25] / 100.0f;
        w = 25.0f + 0.2f * k;
        h = 21.0f + 0.2f * k;
        v.x = 480.0f - 0.5f * (w - 25.0f);
        v.y = 157.0f + (float)off - 0.5f * (h - 21.0f);
        s = pk + p * 0x1380 + 0x1B770;
        P64(s, 0x30) = screen_point(&v);
        v.x += w;
        v.y += h;
        P64(s, 0x40) = screen_point(&v);
        P64(s, 0x20) = ALPHA(128.0f * k);
    } else {
        w = 30.0f;
        h = 25.0f;
        v.x = 477.0f;
        v.y = 153.0f + (float)off;
        s = pk + p * 0x1380 + 0x1B770;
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
            w = 18.0f + 5.4f * k;
            h = 21.0f + 6.3f * k;
            v.x = 467.0f - (w - 18.0f);
            v.y = 157.0f + (float)off - (h - 21.0f);
            s = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
            P64(s, 0x30) = screen_point(&v);
            v.x += w;
            v.y += h;
            P64(s, 0x40) = screen_point(&v);
            P64(s, 0x20) = ALPHA(128.0f * k);
        } else if (r[0x26] == 2) {
            k = 1.0f - (float)left / 25.0f;
            v.x = (float)(0x1D0 - i * 0x10);
            v.y = 153.0f + (float)off;
            s = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
            g = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B970;
            w = 21.0f * (1.0f + 0.3f * (1.0f - k));
            h = 25.0f * (1.0f + 0.3f * (1.0f - k));
            v.x -= 0.5f * (w - 21.0f);
            v.y -= 0.5f * (h - 25.0f);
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
            s = pk + p * 0x1380 + 0x1B960;
            P64(s, 0) = 0x48;
            P64(s, 8) = 0x43;
        } else if (r[0x26] == 3) {
            v.x = (float)(0x1D0 - i * 0x10);
            k = 1.0f - (float)left / 100.0f;
            v.y = 153.0f + (float)off;
            v4_copy(&o, &v);
            w = 21.0f * (1.0f + 1.4f * k);
            h = 25.0f * (1.0f + 1.4f * k);
            o.x -= 0.5f * (w - 21.0f);
            o.y -= 0.5f * (h - 25.0f);
            s = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
            g = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B970;
            P64(g, 0x30) = screen_point(&o);
            o.x += w;
            o.y += h;
            P64(g, 0x40) = screen_point(&o);
            P64(g, 0x20) = ALPHA(32.0f * (1.0f - k));
            f = (1.0f - k) * (1.0f - k);
            w = 21.0f;
            h = 25.0f;
            v.x -= 0.5f * (w - 21.0f);
            v.y -= 0.5f * (h - 25.0f);
            P64(s, 0x30) = screen_point(&v);
            v.x += w;
            v.y += h;
            P64(s, 0x40) = screen_point(&v);
            P64(s, 0x20) = ALPHA(128.0f * f_max(0.0f, f));
        } else {
            v.x = (float)(0x1D0 - i * 0x10);
            v.y = 153.0f + (float)off;
            d = value % 10;
            u = d % 5 * 0x28 + 200;
            t = d / 5 * 0x30;
            e = next % 10;
            if (e == d) {
                s = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
                put_cell(s, (int)v.x, (int)v.y, 0x15, 0x1C, u, t, 0x3F80000080808080);
                g = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B970;
                P64(g, 0x30) = 0;
                P64(g, 0x40) = 0;
            } else {
                k = 1.0f - (float)left / 16.0f;
                s = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B7C0;
                put_cell(s, (int)v.x, (int)v.y, 0x15, 0x1C, u, t, ALPHA(128.0f * (1.0f - k)));
                w = 21.0f + 21.0f * (1.0f - k);
                h = 25.0f * k;
                v.x += 46.0f * (1.0f - k);
                v.y += 0.5f * (25.0f - h);
                u = e % 5 * 0x28 + 200;
                t = e / 5 * 0x30;
                g = pk + p * 0x1380 + (4 - i) * 0x50 + 0x1B970;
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
                func_002695F0(p);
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

/* 0x00271C40, 0xA8 bytes, matching. Range test between soldier `s` and its target (+8, PS2 address; each
 * has its unit at +0x14, position at unit +0x90), on the ground plane (x, z): with `outside` 0,
 * 1 when the target is within `r`; otherwise 1 when it is at `r` or farther. 1 without target. */
static int func_00271C40(float r, u8 *s, int outside)
{
    int in = PS2_LOADP(u8 *, s + 8) != 0;

    if (in) {
        float r2 = r * r;
        float d = v_distxz2(PS2_LOADP(u8 *, s + 0x14) + 0x90, PS2_LOADP(u8 *, PS2_LOADP(u8 *, s + 8) + 0x14) + 0x90);
        in = outside ? d >= r2 : d <= r2;
    } else {
        in = 1;
    }
    return in;
}

/* A flag byte tested as signed bit fields. */
typedef struct {
    signed char b0 : 1, b1 : 1, : 6;
} GuardBits8;

#define KO_PTR(p, o) PS2_LOADP(u8 *, (p) + (o))

/* Whether the unit's guard (+0x27C bit 1) has run its time (+0x224). */
static inline int guard_over(u8 *u)
{
    int r;

    if (((GuardBits8 *)(u + 0x27C))->b1 != 0)
        r = !(*(float *)(u + 0x224) <= 0.0f) ? 0 : 1;
    else
        r = 0;
    return r;
}

/* Whether the soldier's target is behind its unit's facing (+0x70). */
static inline int target_behind(u8 *s)
{
    ScrPoint d;
    float zero, dot;

    v4_sub(&d, KO_PTR(KO_PTR(s, 8), 0x14) + 0x90, KO_PTR(s, 0x14) + 0x90);
    zero = 0.0f;
    dot = v_dot(KO_PTR(s, 0x14) + 0x70, &d);
    return dot < zero ? 1 : 0;
}

/* 0x00271CF0, 0x174 bytes, matching. Whether soldier `s`'s order `cmd` (bit 23 aside) is over: 0x80001 its
 * unit's guard (+0x27C bit 1) has run its time (+0x224); 0x80002-0x80004 the target is at least
 * 500 / 200 / 150 away; 0x80005 it is within 150, or behind the unit; 1 for the others. */
int func_00271CF0(u8 *s, int cmd)
{
    u8 *u = KO_PTR(s, 0x14);
    int over;

    switch (cmd & 0xFF7FFFFF) {
    case 0x80001:
        over = guard_over(u);
        break;
    case 0x80002:
        over = func_00271C40(500.0f, s, 1);
        break;
    case 0x80003:
        over = func_00271C40(200.0f, s, 1);
        break;
    case 0x80004:
        over = func_00271C40(150.0f, s, 1);
        break;
    case 0x80005:
        over = func_00271C40(150.0f, s, 0);
        if (over == 0)
            over = target_behind(s);
        break;
    default:
        over = 1;
        break;
    }
    return over;
}

/* A screen corner (x 12.4, y in lines x 16) at depth 0xFFFE. */
#define MENU_XYZ(x, y) ((long long)(x) | (long long)((y) / Y_SCALE + 0x7FFF + 1) << 16 | 0xFFFELL << 32)

/* A 480 line y on the 448 lines of the picture. */
static inline int hud_y(int y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}

/* 0x00274550, 0x4C0 bytes, matching. Draws a pulsing sprite (image 0x31 of the pack at 0x76F3AC, grey
 * level 0x46 + 58 * sin of a random phase) over one of two windows (0x76F5D8 when 0x76F3D8 is
 * set, else 0x76F5EC), then two labels in both windows: 0x32 / 0x3B and 0x744C0() + 0x34 / + 0x3C
 * depending on 0x76F3D8. */
void func_00274550(void)
{
    u8 *pack = g_0076F3A0;
    u8 *m = g_0076F3D0;
    u64 h;
    u8 alpha;
    u32 iw, ih;
    short rect[4];                      /* x, y, w, h */
    short image[4];
    u8 *pk;
    u8 c;
    int hy;
    float sn;

    h = func_002790E0(0x31, 1);
    if (*(int *)(m + 8) != 0)
        func_001AE550(1.0f, m + 0x208, rect, &alpha, 0);
    else
        func_001AE550(1.0f, m + 0x21C, rect, &alpha, 0);
    func_001AC0A0((u8 *)PS2_PTR(*(u32 *)(pack + 0xC)), 0x31, &iw, &ih);
    image[0] = 0;
    image[1] = 0;
    image[2] = iw;
    image[3] = ih;
    sn = f_sin((float)((u32)func_001020C0() % 50) * PI_F / 50.0f);
    pk = func_00105860(h, 0);
    c = 0x46 + (u8)(58.0f * sn);
    *(u64 *)(pk + 0x20) = (long long)c | (long long)c << 8 | (long long)c << 16 | 0x3F80000080000000;
    *(u64 *)(pk + 0x28) = 0x80008;
    *(u64 *)(pk + 0x38) = (long long)(image[2] << 4 | 8) | (long long)(image[3] << 4 | 8) << 16;
    *(u64 *)(pk + 0x30) = MENU_XYZ(rect[0] * 0x10 + 0x7000, hud_y(rect[1]) * 0x10 - 0xE00);
    hy = hud_y(rect[3]);
    *(u64 *)(pk + 0x40) = MENU_XYZ((rect[2] + rect[0]) * 0x10 + 0x7000,
                                   (hy + hud_y(rect[1])) * 0x10 - 0xE00);
    func_00105900(pk, 1);
    if (*(int *)(m + 8) != 0) {
        func_001AE550(1.0f, m + 0x208, rect, &alpha, 0);
        func_00278FC0(func_002744C0() + 0x34, (u16 *)rect, alpha, 0, 1);
        func_001AE550(1.0f, m + 0x21C, rect, &alpha, 0);
        func_00278FC0(0x3B, (u16 *)rect, alpha, 0, 1);
    } else {
        func_001AE550(1.0f, m + 0x208, rect, &alpha, 0);
        func_00278FC0(0x32, (u16 *)rect, alpha, 0, 1);
        func_001AE550(1.0f, m + 0x21C, rect, &alpha, 0);
        func_00278FC0(func_002744C0() + 0x3C, (u16 *)rect, alpha, 0, 1);
    }
}

extern u8 g_0076F790[0x30];               /* the 3D sound source */
extern u8 g_0043FDB0[][0x10];             /* its parameters by kind */

/* 0x0027A080, 0x40 bytes, matching. Sets the 3D sound source at 0x76F790: position (16 bytes from `pos`),
 * the parameters of kind `kind` (table 0x43FDB0, 16 bytes each), `value` twice (+0x20, +0x24)
 * and the radius (+0x28). */
void func_0027A080(float radius, u8 *pos, int kind, int value)
{
    u8 *s = g_0076F790;

    v4_copy(s, pos);
    v4_copy(s + 0x10, g_0043FDB0[kind]);
    *(float *)(s + 0x28) = radius;
    *(int *)(s + 0x20) = value;
    *(int *)(s + 0x24) = value;
}

/* 0x0027B350, 0x2B8 bytes, matching. Picks a target for soldier `s` among the 118 officer records from a
 * random start (0x6A3A30 + (k + 4) * 0xC0): active (+0xB8 bit 0, not bit 1), another side (unit
 * +0x79) and not down (unit +0x84 bit 1), within `dist2` (squared, x/z plane) of the command
 * position `cmd` (+0x14 -> +0x40), not blocked (0x190610) and fewer than 4 field cells away by
 * route (0x18F6F0). Stores it in +8 (clearing +0xBC bit 1 when it changes) and returns 1, else 0. */
int func_0027B350(float dist2, u8 *s, u8 *cmd)
{
    int side = ((u8 *)PS2_PTR(*(u32 *)(s + 0x10)))[0x79];
    u8 own_cell[2];
    u8 cell2[2];
    float cell[2];
    float own[4], pos[4];
    u32 n;
    u32 k;
    u8 *r;
    u8 *unit;
    u8 *at;

    at = (u8 *)PS2_PTR(*(u32 *)(cmd + 0x14)) + 0x40;
    v4_copy(own, at);
    func_00191200(cell, own);
    own_cell[0] = (int)cell[0] / 5000;
    own_cell[1] = (int)cell[1] / 5000;
    RAND_SEED = RAND_SEED * 0x41C64E6D + 0x3039;
    k = (RAND_SEED >> 16 & 0xFFFF) % 0x76;
    for (n = 0; n < 0x76; n++) {
        r = g_00693970 + (k + 4) * 0xC0 + 0x100C0;
        if (k < 0x75)
            k++;
        else
            k = 0;
        if (!(*(u32 *)(r + 0xB8) & 1))
            continue;
        if (*(u32 *)(r + 0xB8) & 2)
            continue;
        unit = (u8 *)PS2_PTR(*(u32 *)(r + 0x10));
        if (side == unit[0x79])
            continue;
        if (*(u32 *)(unit + 0x84) & 2)
            continue;
        v4_copy(pos, PS2_PTR(*(u32 *)(r + 0x14) + 0x40));
        if (!(v_distxz2(pos, own) <= dist2))
            continue;
        if (func_00190610(pos, 2) != 0)
            continue;
        func_00191200(cell, pos);
        cell2[0] = (int)cell[0] / 5000;
        cell2[1] = (int)cell[1] / 5000;
        if ((u16)func_0018F6F0((u16 *)own_cell, (u16 *)cell2, 0) < 4) {
            if ((u8 *)PS2_PTR(*(u32 *)(s + 8)) != r)
                *(u32 *)(s + 0xBC) &= ~2;
            *(u32 *)(s + 8) = PS2_ADDR(r);
            return 1;
        }
    }
    return 0;
}
