/*
 * strings_units_misc.c - newlib string routines (strcat, strcmp, strcpy, strlen, strncpy,
 * strtok_r), weapon line packets, a unit's move against walls, a units-in-view count and the
 * duel camera set-up.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_STRINGS_UNITS_MISC_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define F32(p, o) (*(float *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))

float func_00136D70(float a);                     /* tanf (libm) */
void vu0_rot_y(float m[4][4], float yaw);         /* VU0 micro subroutine 0x70 */
float vu0_angle(float x, float z);                /* VU0 micro subroutine 0x30 */
float sqrtf(float x);
float fabsf(float x);

/* The C library string routines. The original is newlib's word-at-a-time version (8 or 16
 * bytes at a time with the "has a zero byte" test when both pointers are aligned); the
 * results are the same as the plain byte loops below. The PC port has its own versions
 * (port/sw2e/ps2_libc.c), so these are built for the PS2 only. */
#ifndef SW2E_PC

char *func_00120928();

/* 0x001206B0, 0x12C bytes. strcat: appends `from` to the string `to` (strcpy at its end);
 * returns `to`. */
char *func_001206B0(to, from)
    char *to;
    const char *from;
{
    char *end = to;

    while (*end != 0)
        end++;
    func_00120928(end, from);
    return to;
}

/* 0x001207E0, 0x144 bytes. strcmp: the difference of the first differing bytes (as unsigned
 * chars), 0 for equal strings. */
int func_001207E0(a, b)
    const char *a;
    const char *b;
{
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    return (u8)*a - (u8)*b;
}

/* 0x00120928, 0x114 bytes. strcpy: copies `from` with its end zero into `to`; returns `to`. */
char *func_00120928(to, from)
    char *to;
    const char *from;
{
    char *d = to;
    char c;

    do {
        c = *from++;
        *d++ = c;
    } while (c != 0);
    return to;
}

/* 0x00120A40, 0x138 bytes. strlen. */
u32 func_00120A40(s)
    const char *s;
{
    const char *p = s;

    while (*p != 0)
        p++;
    return (u32)(p - s);
}

/* 0x00120B78, 0x1BC bytes. strncpy: copies at most `n` bytes of `from`, then fills the rest of
 * the `n` with zeros; returns `to`. */
char *func_00120B78(to, from, n)
    char *to;
    const char *from;
    u32 n;
{
    char *d = to;
    char c;

    while (n != 0) {
        c = *from++;
        *d++ = c;
        n--;
        if (c == 0) {
            while (n != 0) {
                *d++ = 0;
                n--;
            }
            break;
        }
    }
    return to;
}

/* 0x00120D38, 0xC4 bytes. strtok_r: the next token of `s` (or of the saved place when `s` is
 * 0) split by any byte of `delim`; the place after it goes to *save (0 at the string's end). */
char *func_00120D38(s, delim, save)
    char *s;
    const char *delim;
    char **save;
{
    const char *d;
    char *tok;
    char c, sc;

    if (s == 0) {
        s = *save;
        if (s == 0)
            return 0;
    }
    /* skip the leading separators */
    for (;;) {
        c = *s++;
        for (d = delim; (sc = *d++) != 0;)
            if (c == sc)
                break;
        if (sc == 0)
            break;
    }
    if (c == 0) {
        *save = 0;
        return 0;
    }
    tok = s - 1;
    /* find the token's end */
    for (;;) {
        c = *s++;
        d = delim;
        do {
            sc = *d++;
            if (sc == c) {
                if (c == 0)
                    s = 0;
                else
                    s[-1] = 0;
                *save = s;
                return tok;
            }
        } while (sc != 0);
    }
}

#endif /* !SW2E_PC */

/* out = m * v with the VU0 macro pattern (vmula/vmadda): m's 4 rows weighted by v's x/y/z/w. */
static void mat_vec4(float *out, const float *m, const float *v)
{
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i] * v[3];
    for (i = 0; i < 4; i++)
        out[i] = r[i];
}

/* Whether a clip-space point lies outside -w..w on x, y or z. */
static int clip_outside(const float *c)
{
    float w = c[3], nw = -w;
    int i;

    for (i = 0; i < 3; i++)
        if (c[i] < nw || !(c[i] <= w))
            return 1;
    return 0;
}

/* The 4 corners of a band from `a` to `b` facing the camera (the camera at 0x45D2C0: eye +0x1C0,
 * target +0x1D0): the sides are a and b moved by +-half along the unit vector across the
 * view; order a+, a-, b+, b-. */
static void band_corners(float p[4][4], const float *a, const float *b, float half)
{
    u8 *cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
    float v[4], dir[4], n[4], k;
    int i;

    for (i = 0; i < 4; i++) {
        v[i] = b[i] - a[i];
        dir[i] = F32(cam, 0x1D0 + i * 4) - F32(cam, 0x1C0 + i * 4);
    }
    n[0] = dir[1] * v[2] - v[1] * dir[2];
    n[1] = dir[2] * v[0] - v[2] * dir[0];
    n[2] = dir[0] * v[1] - v[0] * dir[1];
    k = 1.0f / SW2E_NZ(sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]));
    n[0] *= k;
    n[1] *= k;
    n[2] *= k;
    n[3] = 0.0f;
    for (i = 0; i < 4; i++) {
        p[0][i] = a[i] + n[i] * half;
        p[2][i] = b[i] + n[i] * half;
        p[1][i] = a[i] + n[i] * -half;
        p[3][i] = b[i] + n[i] * -half;
    }
}

/* Whether all 4 corners are inside the camera's clip matrix (+0xC0). */
static int band_visible(float p[4][4])
{
    u8 *cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
    float c[4];
    int k;

    for (k = 0; k < 4; k++) {
        mat_vec4(c, (float *)(cam + 0xC0), p[k]);
        if (clip_outside(c))
            return 0;
    }
    return 1;
}

/* 0x0016F9B0, 0x344 bytes. Adds to the GS packet at `d` a flat-coloured band (1 wide, a
 * triangle strip: RGBAQ + 4 XYZ2) from `a` to `b` facing the camera, colour r/g/bl/al; nothing
 * when a corner is clipped. Returns the packet's new end. */
u32 *func_0016F9B0(u32 *d, float *a, float *b, int r, int g, int bl, int al)
{
    u8 *cam;
    float p[4][4], s[4], q;
    int k;

    band_corners(p, a, b, 0.5f);
    if (!band_visible(p))
        return d;
    d[0] = 0x10000006;                    /* DMA cnt, 6 qwords */
    d[1] = 0;
    d[2] = 0x13000000;                    /* VIF FLUSHA */
    d[3] = 0x50000006;                    /* VIF DIRECT 6 */
    *(unsigned long long *)(d + 4) = 0x5022400000008001ULL;
    *(unsigned long long *)(d + 6) = 0x44441;
    d[8] = r & 0xFF;
    d[9] = g & 0xFF;
    d[10] = bl & 0xFF;
    d[11] = al & 0xFF;
    d += 12;
    for (k = 0; k < 4; k++) {
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        mat_vec4(s, (float *)(cam + 0x100), p[k]);
        q = 1.0f / s[3];
        d[0] = (u32)(int)(s[0] * q * 16.0f);
        d[1] = (u32)(int)(s[1] * q * 16.0f);
        d[2] = (u32)(int)(s[2] * q * 16.0f);
        d[3] = 0;
        d += 4;
    }
    return d;
}

/* 0x0016FD00, 0x3A0 bytes. Adds to the GS packet at `d` a textured band (2 wide, ST + RGBAQ +
 * XYZ2 per corner, texture corners from the table at 0x406600) from `a` to `b` facing the
 * camera, colour r/g/bl/al; nothing when a corner is clipped. Returns the packet's new end. */
u32 *func_0016FD00(u32 *d, float *a, float *b, int r, int g, int bl, int al)
{
    u8 *cam;
    float p[4][4], s[4], q, *uv;
    int k, i;

    band_corners(p, a, b, 1.0f);
    if (!band_visible(p))
        return d;
    d[0] = 0x1000000D;                    /* DMA cnt, 13 qwords */
    d[1] = 0;
    d[2] = 0x13000000;                    /* VIF FLUSHA */
    d[3] = 0x5000000D;                    /* VIF DIRECT 13 */
    *(unsigned long long *)(d + 4) = 0x302E400000008004ULL;
    *(unsigned long long *)(d + 6) = 0x412;
    d += 8;
    for (k = 0; k < 4; k++) {
        cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0));
        mat_vec4(s, (float *)(cam + 0x100), p[k]);
        q = 1.0f / s[3];
        for (i = 0; i < 4; i++)
            s[i] = s[i] * q;
        q = 1.0f / s[3];                  /* as in the original: w is 1 here already */
        for (i = 0; i < 4; i++)
            s[i] = s[i] * q;
        uv = (float *)PS2_PTR(0x00406600 + k * 0x10);
        *(float *)&d[0] = q * uv[0];
        *(float *)&d[1] = q * uv[1];
        *(float *)&d[2] = q;
        d[3] = 0;
        d[4] = r & 0xFF;
        d[5] = g & 0xFF;
        d[6] = bl & 0xFF;
        d[7] = al & 0xFF;
        d[8] = (u32)(int)(s[0] * 16.0f);
        d[9] = (u32)(int)(s[1] * 16.0f);
        d[10] = (u32)(int)(s[2] * 16.0f);
        d[11] = 0;
        d += 12;
    }
    return d;
}

/* Moves unit `u` to `p` (+0x90), shifting its other position +0x40 by the same amount, then
 * sets the heights +0x94 / +0x44. */
static void unit_move_to(u8 *u, const float *p, float y, float ground)
{
    float delta[4];
    int i;

    for (i = 0; i < 4; i++)
        delta[i] = F32(u, 0x90 + i * 4) - p[i];
    for (i = 0; i < 4; i++)
        F32(u, 0x90 + i * 4) = p[i];
    for (i = 0; i < 4; i++)
        F32(u, 0x40 + i * 4) = F32(u, 0x40 + i * 4) - delta[i];
    F32(u, 0x94) = y;
    F32(u, 0x44) = ground;
}

/* Whether unit `u` may not be put back (part flag 0x8000000 of +0x210 +0x18, or a carried
 * unit +0x284 with +0x275 not 0xFF). */
static int unit_stays(u8 *u)
{
    if (U32(PS2_PTR(U32(u, 0x210)), 0x18) & 0x8000000)
        return 1;
    if (U32(u, 0x284) != 0 && u[0x275] < 0xFF)
        return 1;
    return 0;
}

/* 0x00173430, 0x540 bytes. Checks unit `u`'s move from its previous place (+0xB0) to its new
 * one (+0x90) against the terrain and walls (func_001F2EF0, at 50 below the height +0x44):
 * blocked (0x8000) puts it back; a wall hit slides the move along the wall (1.05 x the depth)
 * and checks again; a slope hit (0x100) lifts the heights; a nearly flat normal may let
 * func_00151DE0 settle it at the hit. Sets the wall flags (bit 2 of +0x19D, bit 6 of +0x19F of
 * a mount) and counts the slides in +0x188. */
void func_00173430(u8 *u)
{
    u8 *kind = (u8 *)PS2_PTR(U32(u, 0x114));
    float y = F32(u, 0x94), ground = F32(u, 0x44), range = F32(kind, 0x84);
    float from[4], to[4], hit[4], slid[4], *n, dn, k;
    u8 rec[0x40], rec2[0x40];
    u32 flags;
    u8 *m;
    int i;

    for (i = 0; i < 4; i++) {
        from[i] = F32(u, 0xB0 + i * 4);
        to[i] = F32(u, 0x90 + i * 4);
    }
    from[1] = to[1] = F32(u, 0x44) - 50.0f;
    U32(rec, 0) = PS2_ADDR(from);
    U32(rec, 4) = PS2_ADDR(to);
    U32(rec, 8) = PS2_ADDR(u);
    F32(rec, 0xC) = F32(kind, 0x88);
    F32(rec, 0x10) = range;
    func_001F2EF0(rec);
    flags = U32(rec, 0x18);
    if (flags & 0x100) {
        float up = y - ground;

        ground = 50.0f + F32(rec, 0x1C);
        y = ground + up;
    }
    if (u[0x14E] < 2) {
        u[0x19D] = (u[0x19D] & ~4) | ((flags & 2) != 0) << 2;
    } else if (U32(u, 0x118) == 0x3C && U32(u, 0x28C) != 0) {
        m = (u8 *)PS2_PTR(U32(u, 0x28C));
        if (m[0x14E] < 2) {
            m[0x19D] = (m[0x19D] & ~4) | ((flags & 2) != 0) << 2;
            m[0x19F] = (m[0x19F] & ~0x40) | ((flags & 4) != 0) << 6;
        } else {
            m[0x19D] &= ~4;
            m[0x19F] &= ~0x40;
        }
    }

    if (flags & 0x8000) {
        if (!unit_stays(u))
            unit_move_to(u, (float *)(u + 0xB0), y, ground);
        return;
    }
    if ((flags & 0xFF) == 0) {
        *(u16 *)(u + 0x188) = 0;
        F32(u, 0x94) = y;
        F32(u, 0x44) = ground;
        return;
    }
    n = (float *)(rec + 0x30);
    if (fabsf(n[1]) < 0.0001f && func_00151DE0(u, (const unsigned int *)n) != 0) {
        unit_move_to(u, (float *)(rec + 0x20), y, ground);
        *(u16 *)(u + 0x188) = 0;
        return;
    }

    /* slide along the wall: to + n * 1.05 * (n.hit - n.to) / (n.n) */
    for (i = 0; i < 4; i++)
        hit[i] = F32(rec, 0x20 + i * 4);
    dn = -1.0f * (n[0] * hit[0] + n[1] * hit[1] + n[2] * hit[2]);
    k = 1.0f / (n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    k = 1.05f * (k * (-dn - (n[0] * to[0] + n[1] * to[1] + n[2] * to[2])));
    for (i = 0; i < 4; i++)
        slid[i] = n[i] * k + to[i];
    U32(rec2, 0) = PS2_ADDR(hit);
    U32(rec2, 4) = PS2_ADDR(slid);
    U32(rec2, 8) = U32(rec, 8);
    U32(rec2, 0xC) = U32(rec, 0xC);
    F32(rec2, 0x10) = range;
    func_001F2EF0(rec2);
    flags = U32(rec2, 0x18);
    if (flags & 0x100) {
        float up = y - ground;

        ground = 50.0f + F32(rec2, 0x1C);
        y = ground + up;
    }
    if (flags & 0x8000) {
        if (!unit_stays(u))
            unit_move_to(u, hit, y, ground);
    } else if ((flags & 0xFF) == 0) {
        unit_move_to(u, slid, y, ground);
    } else {
        unit_move_to(u, (float *)(rec2 + 0x20), y, ground);
    }
    *(u16 *)(u + 0x188) = *(u16 *)(u + 0x188) + 1;
}

/* The unit list func_0017E560 fills (as battle_units.c lays it out). */
typedef struct {
    u8 *found[0xA0];
    u32 count;                            /* +0x280 */
} NearUnits;

/* 0x00174A40, 0x298 bytes. How many units (flag bit 1 of +0x198) stand in the box from `a` to
 * `b`: the units of the grid 0x5B0D80 near the middle, seen in a frame turned along a->b (the
 * scratchpad matrix 0x70000000 turned about Y, origin at a), with |x / w| under `r` and the
 * depth from -50 up to the length a->b. */
int func_00174A40(float r, u8 *a, u8 *b)
{
    float *pa = (float *)a, *pb = (float *)b;
    float dx, dz, ang, half, box[4], m[4][4], t[4][4], v[4];
    NearUnits list;
    int count = 0, i, k;
    u32 j;

    dx = 0.5f * (pb[0] - pa[0]);
    dz = 0.5f * (pb[2] - pa[2]);
    ang = -1.0f * vu0_angle(dx, dz);
    half = sqrtf(dz * dz + dx * dx);
    list.count = 0;
    box[0] = (dx + pa[0]) - half;
    box[1] = (dx + pa[0]) + half;
    box[2] = (dz + pa[2]) - half;
    box[3] = (dz + pa[2]) + half;
    func_0017E560((u8 *)PS2_PTR(0x005B0D80), &list, box);

    for (i = 0; i < 16; i++)
        m[i >> 2][i & 3] = ((float *)PS2_PTR(0x70000000))[i];
    vu0_rot_y(m, ang);
    for (k = 0; k < 4; k++)
        for (i = 0; i < 4; i++)
            t[k][i] = k == i ? 1.0f : 0.0f;
    t[3][0] = -1.0f * pa[0];
    t[3][2] = -1.0f * pa[2];
    for (k = 0; k < 4; k++)
        mat_vec4(t[k], &m[0][0], t[k]);

    for (j = 0; j < list.count; j++) {
        u8 *u = list.found[j];
        float x;

        if (!(u[0x198] & 2))
            continue;
        mat_vec4(v, &t[0][0], (float *)(u + 0x40));
        x = v[0] / v[3];
        if (x <= -r || r <= x)
            continue;
        if (v[2] < -50.0f || 2.0f * half <= v[2])
            continue;
        count++;
    }
    return count;
}

/* 0x0017AA80, 0x1CC bytes. Sets up camera `c` for a duel half screen: eye (0, 0, -100),
 * target 0, the screen centre shifted by a quarter of the height up (`side` 0) or down, near
 * 64 / far 50000, a 15 degree view, far clip 4500 (flag 4 set). */
void func_0017AA80(u8 *c, int side)
{
    F32(c, 0x1C0) = 0.0f;
    F32(c, 0x1C4) = 0.0f;
    F32(c, 0x1C8) = -100.0f;
    F32(c, 0x1CC) = 1.0f;
    F32(c, 0x1D0) = 0.0f;
    F32(c, 0x1D4) = 0.0f;
    F32(c, 0x1D8) = 0.0f;
    F32(c, 0x1DC) = 1.0f;
    F32(c, 0x1F0) = 0.0f;
    F32(c, 0x1F4) = 0.0f;
    F32(c, 0x1F8) = 512.0f;
    F32(c, 0x1FC) = func_00100FD0() * 0.5f;
    if (side == 0) {
        F32(c, 0x200) = 2048.0f;
        F32(c, 0x204) = 2048.0f - 0.5f * F32(c, 0x1FC);
    } else {
        F32(c, 0x200) = 2048.0f;
        F32(c, 0x204) = 2048.0f + 0.5f * F32(c, 0x1FC);
    }
    F32(c, 0x208) = 0.8f;
    F32(c, 0x20C) = 0.4666667f;
    F32(c, 0x210) = 64.0f;
    F32(c, 0x214) = 50000.0f;
    F32(c, 0x218) = 2047.96875f;
    F32(c, 0x21C) = 0.5f * (4095.9375f - func_00100FD0());
    F32(c, 0x220) = 0.0f;
    F32(c, 0x224) = 0.2617994f;
    c[0x230] &= ~2;
    F32(c, 0x22C) = 0.5f * F32(c, 0x1FC);
    F32(c, 0x228) = F32(c, 0x22C) / func_00136D70(0.5f * F32(c, 0x224));
    c[0x230] = (c[0x230] & ~4) | 4;
    F32(c, 0x238) = 1.0f;
    if (c[0x230] & 4)
        F32(c, 0x23C) = 4500.0f;
    else
        F32(c, 0x23C) = 10000.0f;
}
