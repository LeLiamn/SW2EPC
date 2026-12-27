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
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define F32(p, o) (*(float *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))

float func_00136D70(float a);                     /* tanf (libm) */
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

extern ps2ptr g_0045D2C0;                         /* the current camera */
#define CAM ((u8 *)PS2_PTR(g_0045D2C0))
extern const float g_00406600[4][4];              /* a band's texture corners */
extern u8 g_005B0D80[];                           /* the units' grid */
#define F_BITS(f) (*(u32 *)&(f))                  /* the bits of a float variable */

/* |x| */
#ifndef SW2E_PC
static inline float f_abs(float x)
{
    float r;

    asm volatile { abs.s r, x }
    return r;
}
#else
#define f_abs(x) fabsf(x)
#endif

/* Whether a clip-space point lies outside -w..w on x, y or z. */
static inline int clip_outside(const float *v)
{
    float w = v[3], x;

    x = v[0];
    if (x < -w || !(x <= w))
        return 1;
    x = v[1];
    if (x < -w || !(x <= w))
        return 1;
    x = v[2];
    if (x < -w || !(x <= w))
        return 1;
    return 0;
}

/* m4_apply with its arguments the other way round */
#ifndef SW2E_PC
static inline void m4_apply_by(const void *v, const void *m, void *out)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(m)
        lqc2 vf2, 16(m)
        lqc2 vf3, 32(m)
        lqc2 vf4, 48(m)
        lqc2 vf5, 0(v)
        vmulax.xyzw ACC, vf1, vf5x
        vmadday.xyzw ACC, vf2, vf5y
        vmaddaz.xyzw ACC, vf3, vf5z
        vmaddw.xyzw vf6, vf4, vf5w
        sqc2 vf6, 0(out)
        .set reorder
    }
}
#else
#define m4_apply_by(v, m, out) m4_apply(out, m, v)
#endif

/* The 4 corners `p` of a band from `a` to `b` facing the camera: the sides are a and b moved by
 * +-half along the unit vector across the view (n); order a+, a-, b+, b-. */
#define BAND_CORNERS(p, n, v, a, b, half) \
    v4_sub(v, b, a); \
    v4_sub(n, CAM + 0x1D0, CAM + 0x1C0); \
    v4_cross(n, n, v); \
    v4_normal(n, n); \
    v4_copy(p[0], a); \
    v4_copy(p[1], a); \
    v4_copy(p[2], b); \
    v4_copy(p[3], b); \
    v4_scale(v, n, half); \
    v4_add(p[0], p[0], v); \
    v4_add(p[2], p[2], v); \
    v4_scale(v, n, -half); \
    v4_add(p[1], p[1], v); \
    v4_add(p[3], p[3], v)

/* Leaves with `d` when a corner is outside the camera's clip matrix (+0xC0). */
#define BAND_CLIP(p, v, d) \
    for (k = 0; k < 4; k++) { \
        m4_apply(v, CAM + 0xC0, p[k]); \
        if (clip_outside(v)) \
            return d; \
    }

static inline u32 *put2(u32 *d, u32 a, u32 b)
{
    d[0] = a;
    d[1] = b;
    return d + 2;
}
static inline u32 *put4(u32 *d, u32 a, u32 b, u32 c, u32 e)
{
    d[0] = a;
    d[1] = b;
    d[2] = c;
    d[3] = e;
    return d + 4;
}
static inline u32 *put_tag(u32 *d, u64 a, u64 b)
{
    ((u64 *)d)[0] = a;
    ((u64 *)d)[1] = b;
    return d + 4;
}

/* 0x0016F9B0, 0x344 bytes, matching. Adds to the GS packet at `d` a flat-coloured band (1 wide, a
 * triangle strip: RGBAQ + 4 XYZ2) from `a` to `b` facing the camera, colour r/g/bl/al; nothing
 * when a corner is clipped. Returns the packet's new end. */
u32 *func_0016F9B0(u32 *d, float *a, float *b, int r, int g, int bl, int al)
{
    float p[4][4], n[4], v[4];
    int iv[4];
    int k;

    BAND_CORNERS(p, n, v, a, b, 0.5f);
    BAND_CLIP(p, v, d);
    d = put2(d, 0x10000006, 0);           /* DMA cnt, 6 qwords */
    d = put2(d, 0x13000000, 0x50000006);  /* VIF FLUSHA, DIRECT 6 */
    d = put_tag(d, 0x5022400000008001ULL, 0x44441);
    d = put4(d, (u8)r, (u8)g, (u8)bl, (u8)al);
    for (k = 0; k < 4; k++) {
        m4_apply_by(p[k], CAM + 0x100, v);
        v4_div(v, v, v[3]);
        v4_ftoi4(iv, v);
        d[0] = iv[0];
        d[1] = iv[1];
        d[2] = iv[2];
        d[3] = 0;
        d += 4;
    }
    return d;
}

/* 0x0016FD00, 0x3A0 bytes, matching. Adds to the GS packet at `d` a textured band (2 wide, ST + RGBAQ +
 * XYZ2 per corner, texture corners from the table at 0x406600) from `a` to `b` facing the
 * camera, colour r/g/bl/al; nothing when a corner is clipped. Returns the packet's new end. */
u32 *func_0016FD00(u32 *d, float *a, float *b, int r, int g, int bl, int al)
{
    float q, s, t;
    float p[4][4], n[4], v[4];
    int iv[4];
    int k;

    BAND_CORNERS(p, n, v, a, b, 1.0f);
    BAND_CLIP(p, v, d);
    d = put2(d, 0x1000000D, 0);           /* DMA cnt, 13 qwords */
    d = put2(d, 0x13000000, 0x5000000D);  /* VIF FLUSHA, DIRECT 13 */
    d = put_tag(d, 0x302E400000008004ULL, 0x412);
    for (k = 0; k < 4; k++) {
        m4_apply_by(p[k], CAM + 0x100, v);
        v4_div(v, v, v[3]);
        q = 1.0f / v[3];                  /* as in the original: w is 1 here already */
        v4_scale(v, v, q);
        v4_ftoi4(iv, v);
        s = q * g_00406600[k][0];
        t = q * g_00406600[k][1];
        d[0] = F_BITS(s);
        d[1] = F_BITS(t);
        d[2] = F_BITS(q);
        d[3] = 0;
        d[4] = (u8)r;
        d[5] = (u8)g;
        d[6] = (u8)bl;
        d[7] = (u8)al;
        d[8] = iv[0];
        d[9] = iv[1];
        d[10] = iv[2];
        d[11] = 0;
        d += 12;
    }
    return d;
}

/* m4_mul that keeps its last operand in a register of its own */
#ifndef SW2E_PC
static inline void m4_mul_first(void *out, const void *a, const void *b)
{
    const void *q = b;

    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(q)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi q, q, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_first(out, a, b) m4_mul(out, a, b)
#endif

/* A move tested against the terrain and walls by func_001F2EF0. */
typedef struct { ps2ptr unit; float height; } __attribute__((aligned(8))) PathUnit;
typedef struct {
    ps2ptr from, to;                      /* float * */
    PathUnit who;                         /* +8 */
    float range;                          /* +0x10 */
    int unknown_14;
    u32 flags;                            /* +0x18: 0x8000 blocked, 0x100 ground, 0xFF walls */
    float ground;
    float hit[4], normal[4];              /* +0x20 */
} PathTest;

typedef struct { s8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } UnitBits;
#define UNIT_BITS(u, off) ((UnitBits *)((u8 *)(u) + (off)))
static inline void unit_wall(u8 *u, u32 on) { UNIT_BITS(u, 0x19D)->b2 = on ? 1 : 0; }
static inline void unit_wall2(u8 *u, u32 on) { UNIT_BITS(u, 0x19F)->b6 = on ? 1 : 0; }

/* v4_sub with its arguments the other way round */
#ifndef SW2E_PC
static inline void v4_sub_by(const void *b, const void *a, void *out)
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
#define v4_sub_by(b, a, out) v4_sub(out, a, b)
#endif

/* Moves unit `u` to `p` (+0x90), shifting its other position +0x40 by the same amount, then
 * sets the heights +0x94 / +0x44. */
#define UNIT_MOVE_TO(u, p) \
    v4_sub_by(p, (u)->pos, move); \
    v4_copy((u)->pos, p); \
    v4_sub((u)->place, (u)->place, move); \
    (u)->pos[1] = y; \
    (u)->place[1] = ground
typedef struct {
    u8 unknown_0[0x40];
    float place[4];                       /* +0x40 */
    u8 unknown_50[0x40];
    float pos[4];                         /* +0x90 */
    u8 unknown_A0[0x10];
    float before[4];                      /* +0xB0: the previous place */
} Walker;
#define PART_FLAGS(u) U32(PS2_PTR(U32(u, 0x210)), 0x18)
/* A carried unit (+0x284) with +0x275 not 0xFF is not put back. */
#define UNIT_CARRIED(u) (U32(u, 0x284) != 0 ? (u)[0x275] < 0xFF : 0)

/* 0x00173430, 0x540 bytes, matching. Checks unit `u`'s move from its previous place (+0xB0) to its new
 * one (+0x90) against the terrain and walls (func_001F2EF0, at 50 below the height +0x44):
 * blocked (0x8000) puts it back; a wall hit slides the move along the wall (1.05 x the depth)
 * and checks again; a slope hit (0x100) lifts the heights; a nearly flat normal may let
 * func_00151DE0 settle it at the hit. Sets the wall flags (bit 2 of +0x19D, bit 6 of +0x19F of
 * a mount) and counts the slides in +0x188. */
void func_00173430(u8 *u)
{
    PathTest first, second;
    float hit[4], slid[4], move[4], from[4], to[4];
    Walker *w = (Walker *)u;
    float y = w->pos[1], ground = w->place[1];
    float range = F32(PS2_PTR(U32(u, 0x114)), 0x84);
    float up, d, k;

    v4_copy(from, w->before);
    v4_copy(to, w->pos);
    to[1] = from[1] = w->place[1] - 50.0f;
    first.from = PS2_ADDR(from);
    first.to = PS2_ADDR(to);
    first.who.unit = PS2_ADDR(u);
    first.who.height = F32(PS2_PTR(U32(u, 0x114)), 0x88);
    first.range = range;
    func_001F2EF0((u8 *)&first);
    if (first.flags & 0x100) {
        up = y - ground;
        ground = 50.0f + first.ground;
        y = ground + up;
    }
    if (u[0x14E] < 2) {
        unit_wall(u, (first.flags & 2) != 0);
    } else if (U32(u, 0x118) == 0x3C && U32(u, 0x28C) != 0) {
        u8 *m = (u8 *)PS2_PTR(U32(u, 0x28C));

        if (m[0x14E] < 2) {
            unit_wall(m, (first.flags & 2) != 0);
            unit_wall2(m, first.flags & 4);
        } else {
            unit_wall(m, 0);
            unit_wall2(m, 0);
        }
    }

    if (first.flags & 0x8000) {
        if (!(PART_FLAGS(u) & 0x8000000) && !UNIT_CARRIED(u)) {
            UNIT_MOVE_TO(w, w->before);
        }
        return;
    }
    if ((first.flags & 0xFF) == 0) {
        *(u16 *)(u + 0x188) = 0;
        w->pos[1] = y;
        w->place[1] = ground;
        return;
    }
    if (f_abs(first.normal[1]) < 0.0001f && func_00151DE0(u, (const unsigned int *)first.normal) != 0) {
        UNIT_MOVE_TO(w, first.hit);
        *(u16 *)(u + 0x188) = 0;
        return;
    }

    /* slide along the wall */
    v4_copy(hit, first.hit);
    d = -1.0f * v_dot(first.normal, hit);
    k = 1.0f / v_dot(first.normal, first.normal);
    k = 1.05f * (k * (-d - v_dot(first.normal, PS2_PTR(first.to))));
    v4_scale(slid, first.normal, k);
    v4_add(slid, slid, PS2_PTR(first.to));
    second.from = PS2_ADDR(hit);
    second.to = PS2_ADDR(slid);
    second.who = first.who;
    second.range = range;
    func_001F2EF0((u8 *)&second);
    if (second.flags & 0x100) {
        up = y - ground;
        ground = 50.0f + second.ground;
        y = ground + up;
    }
    if (second.flags & 0x8000) {
        if (!(PART_FLAGS(u) & 0x8000000) && !UNIT_CARRIED(u)) {
            float *back = (float *)PS2_PTR(second.from);

            UNIT_MOVE_TO(w, back);
        }
    } else if ((second.flags & 0xFF) == 0) {
        UNIT_MOVE_TO(w, slid);
    } else {
        UNIT_MOVE_TO(w, second.hit);
    }
    (*(u16 *)(u + 0x188))++;
}

/* The unit list func_0017E560 fills (as battle_units.c lays it out). */
typedef struct {
    u8 *found[0xA0];
    u32 count;                            /* +0x280 */
} NearUnits;

/* 0x00174A40, 0x298 bytes, matching. How many units (flag bit 1 of +0x198) stand in the box from `a` to
 * `b`: the units of the grid 0x5B0D80 near the middle, seen in a frame turned along a->b (the
 * scratchpad matrix 0x70000000 turned about Y, origin at a), with |x / w| under `r` and the
 * depth from -50 up to the length a->b. */
int func_00174A40(float r, u8 *a, u8 *b)
{
    NearUnits list;
    float box[4], t[4][4], m[4][4], v[4];
    float dx = 0.5f * (F32(b, 0) - F32(a, 0)), dz = 0.5f * (F32(b, 8) - F32(a, 8));
    float turn, half, x, z;
    float (*e)[4];
    int count = 0;
    u32 i;

    turn = -1.0f * f_angle(dx, dz);
    half = v_sqrt(dx * dx + dz * dz);
    list.count = 0;
    x = dx + F32(a, 0);
    z = dz + F32(a, 8);
    box[0] = x - half;
    box[1] = x + half;
    box[2] = z - half;
    box[3] = z + half;
    func_0017E560(g_005B0D80, &list, box);
    e = m;
    m4_turn_y(e, PS2_PTR(0x70000000), turn);
    m4_unit(t);
    t[3][0] = -1.0f * F32(a, 0);
    t[3][2] = -1.0f * F32(a, 8);
    m4_mul_first(t, m, t);
    for (i = 0; i < list.count; i++) {
        u8 *u = list.found[i];

        if (UNIT_BITS(u, 0x198)->b1) {
            m4_apply_by(u + 0x40, t, v);
            v[0] = v[0] / v[3];
            if (v[0] <= -r || r <= v[0])
                continue;
            if (v[2] < -50.0f || 2.0f * half <= v[2])
                continue;
            count++;
        }
    }
    return count;
}

/* A camera (the fields set below). */
typedef struct {
    u8 unknown_0[0x1C0];
    float eye[4], at[4], unknown_1E0[4];     /* +0x1C0 */
    float left, top, width, height;          /* +0x1F0: its window */
    float mid_x, mid_y;                      /* +0x200: its centre on the GS */
    float scale_x, scale_y;
    float near_z, far_z;                     /* +0x210 */
    float gs_x, gs_y;
    float roll, view;                        /* +0x220 */
    float dist, half;
    s8 b0 : 1, b1 : 1, far_set : 1, b3 : 5;  /* +0x230 */
    u8 unknown_231[7];
    float unknown_238, far_clip;             /* +0x238 */
} DuelCam;
static inline void camera_flag1(DuelCam *c, int on) { c->b1 = on; }
/* 0x0017AA80, 0x1CC bytes, matching. Sets up camera `c` for a duel half screen: eye (0, 0, -100),
 * target 0, the screen centre shifted by a quarter of the height up (`side` 0) or down, near
 * 64 / far 50000, a 15 degree view, far clip 4500 (flag 4 set). */
void func_0017AA80(u8 *cam, int side)
{
    DuelCam *c = (DuelCam *)cam;

    c->eye[0] = 0.0f;
    c->eye[1] = 0.0f;
    c->eye[2] = -100.0f;
    c->eye[3] = 1.0f;
    c->at[0] = 0.0f;
    c->at[1] = 0.0f;
    c->at[2] = 0.0f;
    c->at[3] = 1.0f;
    c->left = 0.0f;
    c->top = 0.0f;
    c->width = 512.0f;
    c->height = 0.5f * func_00100FD0();
    if (side == 0) {
        c->mid_x = 2048.0f;
        c->mid_y = 2048.0f - 0.5f * c->height;
    } else {
        c->mid_x = 2048.0f;
        c->mid_y = 2048.0f + 0.5f * c->height;
    }
    c->scale_x = 0.8f;
    c->scale_y = 0.46666667f;
    c->near_z = 64.0f;
    c->far_z = 50000.0f;
    c->gs_x = 2047.96875f;
    c->gs_y = 0.5f * (4095.9375f - func_00100FD0());
    c->roll = 0.0f;
    c->view = 0.2617994f;
    camera_flag1(c, 0);
    c->half = 0.5f * c->height;
    c->dist = c->half / func_00136D70(0.5f * c->view);
    c->far_set = 1;
    c->unknown_238 = 1.0f;
    if (c->far_set)
        c->far_clip = 4500.0f;
    else
        c->far_clip = 10000.0f;
}
