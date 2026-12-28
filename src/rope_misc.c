/*
 * rope_misc.c - event ropes (Verlet strings drawn as camera-facing strips), the line between
 * linked units, turning a free-camera direction, the free camera's stick turn, the window
 * animation record getters and the treasure gallery page wrappers.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_ROPE_MISC_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002B7C30   /* the original callers here see it this way */
int func_002B7C30(unsigned char *, int, int, unsigned char, unsigned char, int);
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float sqrtf(float x);
void vu0_rot_y(float m[4][4], float yaw);                   /* VU0 micro subroutine 0x70 */
void func_0029DF20(float angle, float m[4][4], float *axis); /* rotation about a unit axis */
int func_0011B740(int v);                                   /* abs() */

/* window animation records (0x14 bytes each) and the treasure gallery page state */
extern u8 g_007A219C[], g_007A21B0[], g_007A21C4[], g_007A21D8[], g_007A21EC[], g_007A2200[];
extern u8 g_007A2214[], g_007A2228[], g_007A223C[], g_007A2264[], g_007A2278[], g_007A228C[];
extern u8 g_007A22A0[];
extern u8 g_007A2034[0x28C];                /* +0x284 open count, +0x288 page result */

#define SP_PKT PS2_GETP(u32 *, 0x70000158)      /* (scratchpad) the packet pointer */
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)
#define SP_BUF (*(int *)PS2_PTR(0x70000150))    /* (scratchpad) double-buffer index */
extern ps2ptr g_0045D2C0;                       /* the current camera */
#define CAM ((u8 *)PS2_PTR(g_0045D2C0))
extern const float g_00424D00[4];               /* the up vector */
#define UP_AXIS g_00424D00
extern const float g_00442E00[8], g_00442E20[8]; /* a rope's two edges, seen from each side */

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

/* out = m (4 x 4, rows are the basis vectors) times v: m[0] * v.x + m[1] * v.y + ... */
static void mat_vec(float *out, const float *m, const float *v)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = m[c] * v[0] + m[4 + c] * v[1] + m[8 + c] * v[2] + m[12 + c] * v[3];
    for (c = 0; c < 4; c++)
        out[c] = r[c];
}

#ifndef SW2E_PC
/* f_angle with its arguments in the usual order (this file's OUT_LAST reverses the shared one's). */
static inline float f_angle_xz(float x, float z)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        mfc1 $9, z
        qmtc2 $9, vf2
        vcallms 0x30
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}
#undef f_angle
#define f_angle(x, z) f_angle_xz(x, z)
#endif

/* out = a - b, the operands set up first */
#ifndef SW2E_PC
static inline void v4_sub_from(const void *a, const void *b, void *out)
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
static inline void m4_apply_to(const void *m, const void *v, void *out)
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
static inline void m4_mul_by(const void *a, void *out, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_by(a, out, b) m4_mul(out, a, b)
#define m4_apply_to(m, v, out) m4_apply(out, m, v)
#define v4_sub_from(a, b, out) v4_sub(out, a, b)
#endif

/* An event rope. */
typedef struct {
    float push[4];
    ps2ptr pts, prev;                        /* +0x10: float [n][4] */
    ps2ptr hook;                             /* +0x18: a code address */
    int n;                                   /* +0x1C */
    float rest;                              /* +0x20 */
    int passes;                              /* +0x24 */
    int unknown_28;
    u8 left;                                 /* +0x2C */
} Rope;
#define ROPE_PTS(r) ((float *)PS2_PTR((r)->pts))
#define ROPE_PREV(r) ((float *)PS2_PTR((r)->prev))

/* The line between a player's unit and another one. */
typedef struct {
    int shown, unknown_4;
    ps2ptr other;                            /* +8: the other unit */
    u8 unknown_C[0x374];                     /* +0x30: two buffers of points for each end */
} UnitLink;
typedef struct { s8 b0 : 1, b1 : 1, b2 : 6; } UnitBits;
#define UNIT_BITS(u, off) ((UnitBits *)((u) + (off)))
#define MODEL_FLAGS(u) (*(u32 *)((u8 *)PS2_PTR(*(u32 *)((u) + 0x210)) + 0x18))
#define NODE_POS(u, n) ((const float *)((u8 *)func_0016A170(u, n) + 0x30))
extern u8 g_00574DE0[], g_007A0640[], g_007A1B40[];
extern u8 g_003FFCD0[];                      /* VU1 microcode call */

/* A camera move: a direction, its tilt, its turn and its length, each with its frames. */
typedef struct {
    float dir[4], unknown_10[4];
    float len0, len1;                        /* +0x20 */
    float tilt0, tilt1;                      /* +0x28 */
    float yaw;                               /* +0x30 */
    u32 tilt_at, tilt_frames;                /* +0x34 */
    u32 yaw_at, yaw_frames;                  /* +0x3C */
    u32 len_at, len_frames;                  /* +0x44 */
} CamMove;
#define CAM_MOVE(obj) ((CamMove *)(obj))

/* Words at the end of the scratchpad packet. */
#ifndef SW2E_PC
#define PKT_AS(T) (*(T **)0x70000158)
#define PKT_PUT(v) (*PKT_AS(u32)++ = (v))
#define PKT_PUT2(a, b) { u32 v = (a); u32 *p = PKT_AS(u32); p[0] = v; p[1] = (b); PKT_AS(u32) = p + 2; }
#define PKT_PUT4(a, b) { u64 v = (a); u64 *p = PKT_AS(u64); p[0] = v; p[1] = (b); PKT_AS(u64) = p + 2; }
#else
#define PKT_PUT(v) { u32 *p = SP_PKT; SP_PKT_SET(p + 1); p[0] = (v); }
#define PKT_PUT2(a, b) { u32 *p = SP_PKT; SP_PKT_SET(p + 2); p[0] = (a); p[1] = (b); }
#define PKT_PUT4(a, b) { u32 *p = SP_PKT; SP_PKT_SET(p + 4); *(u64 *)p = (a); *(u64 *)(p + 2) = (b); }
#endif

/* out = m with rows and columns swapped */
#ifndef SW2E_PC
static inline void m4_transpose(void *out, const void *m)
{
    asm volatile {
        .set noreorder
        lq t0, 0(m)
        lq t1, 16(m)
        lq t2, 32(m)
        lq t3, 48(m)
        pextlw t4, t1, t0
        pextuw t5, t1, t0
        pextlw t6, t3, t2
        pextuw t7, t3, t2
        pcpyld t0, t6, t4
        pcpyud t1, t4, t6
        pcpyld t2, t7, t5
        pcpyud t3, t5, t7
        sq t0, 0(out)
        sq t1, 16(out)
        sq t2, 32(out)
        sq t3, 48(out)
    }
}
#else
static inline void m4_transpose(void *out, const void *m)
{
    float r[16];
    int i;

    for (i = 0; i < 16; i++)
        r[i] = ((const float *)m)[(i & 3) * 4 + (i >> 2)];
    m4_copy(out, r);
}
#endif

/* 1 when a clip-space point lies outside -w..w on x, y or z. */
static inline int clip_out(const float *v)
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

/* The length of the x, y, z part. */
static float len3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/* v = its x, y, z part made unit, w = 0. */
static void normalize3(float *v)
{
    float q = 1.0f / (0.0f + len3(v));

    v[0] *= q;
    v[1] *= q;
    v[2] *= q;
    v[3] = 0.0f;
}

/* 0x002E9840, 0x324 bytes, matching. Steps rope `r` (Verlet): every point moves by its last move plus the
 * rope's push (+0x00), then +0x24 passes of the optional hook (+0x18, a code address) and the
 * length constraints (+0x20 rest length between neighbours). Sets +0x2C when the camera sees the
 * rope turn left (the angle from its first point to the camera is 0..pi past the angle to its
 * last point). Points +0x10, previous points +0x14, count +0x1C. */
void func_002E9840(u8 *obj)
{
    Rope *r = (Rope *)obj;
    u8 *cam = CAM;
    float d[4], move[4], last[4], eye[4];
    float *pts, *a, *b, *prev;
    float f, diff;
    int i, it, k;

    for (i = 0; i < r->n; i++) {
        prev = ROPE_PREV(r) + i * 4;
        pts = ROPE_PTS(r) + i * 4;
        v4_sub(move, pts, prev);
        v4_copy(prev, pts);
        v4_add(move, move, r->push);
        pts = ROPE_PTS(r) + i * 4;
        v4_add(pts, pts, move);
    }

    for (it = 0; it < r->passes; it++) {
        if (r->hook != 0)
            ((void (*)(u8 *))PS2_FUNC(r->hook))(obj);
        for (i = 0; i < r->n - 1; i++) {
            k = i + 1;
            a = (float *)PS2_PTR(r->pts);
            b = a + k * 4;
            a += i * 4;
            f = 0.5f * (v_dist(a, b) - r->rest);
            v4_sub(d, b, a);
            v4_normal(d, d);
            v4_scale(d, d, f);
            v4_add(a, a, d);
            b = ROPE_PTS(r) + (i + 1) * 4;
            v4_sub(b, b, d);
        }
    }

    pts = ROPE_PTS(r);
    a = pts + (r->n - 1) * 4;
    v4_sub(last, a, pts);
    v4_sub_from(cam + 0x1C0, pts, eye);
    diff = f_angle(eye[0], eye[2]) - f_angle(last[0], last[2]);
    if (diff > PI_F)
        diff -= TWO_PI_F;
    else if (diff < -PI_F)
        diff += TWO_PI_F;
    r->left = 0.0f < diff && diff <= PI_F;
}

/* 0x002E9B70, 0x428 bytes. Draws rope `r` as a strip of +0x1C x 2 vertices facing the camera:
 * a GIF packet (RGBAQ + XYZ2 per vertex, colour 0x14/0x0A/0x05/0x80) appended at the scratchpad
 * packet pointer, the two edge points of each rope point from table 0x442E00 (+0x2C set) or
 * 0x442E20. When a point is off screen the rest of the strip is filled with 0x80 bytes. */
void func_002E9B70(u8 *obj)
{
    Rope *r = (Rope *)obj;
    u8 *cam = CAM;
    const float *edge = r->left ? g_00442E00 : g_00442E20;
    float v[4], q[4][4], m[4][4], t[4][4];
    int iv[4];
    int i, j;

    m4_transpose(t, cam);
    t[0][3] = 0.0f;
    t[1][3] = 0.0f;
    t[2][3] = 0.0f;
    PKT_PUT2(0x10000000 | (r->n * 4 + 1), 0);
    PKT_PUT(0x13000000);
    PKT_PUT((r->n * 4 + 1) | 0x51000000);
    PKT_PUT4((u64)(r->n << 1) | 0x2026400000008000ULL, 0x41);

    for (i = 0; i < r->n; i++) {
        m4_move(m, t, ROPE_PTS(r) + i * 4);
        m4_apply_to(cam + 0xC0, m[3], v);
        if (clip_out(v)) {
            func_001185E0((u8 *)SP_PKT, (r->n - i) * 0x40, 0x80);
            SP_PKT_SET((u8 *)SP_PKT + (r->n - i) * 0x40);
            return;
        }
        m4_mul_by(cam + 0x100, q, m);
        for (j = 0; j < 2; j++) {
            m4_apply_to(q, edge + j * 4, v);
            v4_scale(v, v, 1.0f / v[3]);
            PKT_PUT(0x14);
            PKT_PUT(0x0A);
            PKT_PUT(0x05);
            PKT_PUT(0x80);
            v4_ftoi4(iv, v);
            PKT_PUT(iv[0]);
            PKT_PUT(iv[1]);
            PKT_PUT(iv[2]);
            PKT_PUT(0);
        }
    }
}

extern const float g_00442E40[4], g_00442E50[4];   /* where the two ropes start */

/* How high a rope of func_002E9FA0 leaves its start. */
#define ROPE_RISE(at, node) (slope * (reach - v_dist(at, (node) + 0x30)))
/* One rope of func_002E9FA0: a Hermite curve from `at` to the position of `node` (+0x30),
 * starting straight up by ROPE_RISE (at least 0), ending sideways (`w` along the cross
 * product with the up vector, lowered by half the rise). */
#define ROPE_CURVE(r, node, w) { \
    v4_copy(start, at); \
    v4_copy(end, (node) + 0x30); \
    rise = 0.0f > ROPE_RISE(at, node) ? 0.0f : ROPE_RISE(at, node); \
    up[0] = 0.0f; \
    up[1] = rise; \
    up[2] = 0.0f; \
    up[3] = 0.0f; \
    { float *out = side; v4_sub(out, at, (node) + 0x30); } \
    v4_cross(side, side, UP_AXIS); \
    v4_normal(side, side); \
    v4_scale(side, side, w); \
    rise = -rise; \
    side[1] = 0.5f * rise; \
    t = 0.0f; \
    step = 1.0f / (float)((r)->n - 1); \
    for (i = 0; i < (r)->n; i++) { \
        t2 = t * t; \
        t3 = t * t2; \
        k[0] = 1.0f + (2.0f * t3 - 3.0f * t2); \
        k[1] = t + (0.0f + t3 - 2.0f * t2); \
        k[2] = t3 - t2; \
        k[3] = 0.0f + 3.0f * t2 + -2.0f * t3; \
        v4_scale(ROPE_PTS(r) + i * 4, start, k[0]); \
        v4_scale(tmp, up, k[1]); \
        v4_add(ROPE_PTS(r) + i * 4, ROPE_PTS(r) + i * 4, tmp); \
        v4_scale(tmp, side, k[2]); \
        v4_add(ROPE_PTS(r) + i * 4, ROPE_PTS(r) + i * 4, tmp); \
        v4_scale(tmp, end, k[3]); \
        v4_add(ROPE_PTS(r) + i * 4, ROPE_PTS(r) + i * 4, tmp); \
        t += step; \
    } }

/* 0x002E9FA0, 0x660 bytes, matching. Lays out two ropes as curves from points of matrix `m` to node
 * `node`: rope `a` from point 0x442E40 (sideways -120), then rope `b` from point 0x442E50
 * (sideways 150). */
void func_002E9FA0(u8 *b, u8 *a, u8 *node, float *m)
{
    float at[4], k[4], tmp[4], end[4], side[4], up[4], start[4];
    int i;
    float rise;
    float slope;
    float w;
    float t3;
    float reach;
    float t;
    float step;
    float t2;

    m4_apply(at, m, g_00442E40);
    w = -120.0f;
    slope = 1.8f;
    reach = 200.0f;
    ROPE_CURVE((Rope *)a, node, w);
    m4_apply(at, m, g_00442E50);
    w = 150.0f;
    ROPE_CURVE((Rope *)b, node, w);
}

static inline u32 *put2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    return p + 2;
}
static inline u32 *put4(u32 *p, const float *v)
{
    u32 *next = p + 4;

    v4_copy(p, v);
    return next;
}

/* 0x002EAB50, 0x598 bytes, matching. Draws the links of the two players' units: for each of the 3 link
 * records of a player (0x7A0640 + p * 0xA80 + k * 0x380; +0 drawn?, +8 the other unit) whose
 * units are both shown and on screen (nodes 0x12 / 0x13 of both inside the clip volume of the
 * camera matrix +0x180), appends to the scratchpad packet a VU1 chain (set-up once: microcode
 * call 0x3FFCD0, the camera matrix +0x100) with two segments, each two node positions and 13
 * quadwords of the record's buffer for this frame. */
void func_002EAB50(void)
{
    u32 *p = SP_PKT;
    int started = 0;
    u32 pl, k, j;

    for (pl = 0; pl < 2; pl++) {
        u8 *u = g_00574DE0 + pl * 0x630;

        for (k = 0; k < 3; k++) {
            UnitLink *rec = (UnitLink *)(g_007A0640 + pl * 0xA80) + k;
            const float *pts[4];
            float v[4];
            int ok;

            if (UNIT_BITS(u, 0x198)->b1) {
                u8 *o = (u8 *)PS2_PTR(rec->other);

                ok = o != 0
                     && *(u32 *)(u + 0x11C) != 0
                     && *(u32 *)(o + 0x11C) != 0
                     && func_00271300(u) != 0
                     && !UNIT_BITS(u, 0x19C)->b1
                     && !UNIT_BITS(o, 0x19C)->b1
                     && !(MODEL_FLAGS(u) & 0x8000000)
                     && !(MODEL_FLAGS(o) & 0x8000000)
                     && (MODEL_FLAGS(u) & 0x400000) != 0
                     && (MODEL_FLAGS(o) & 0x400000) != 0;
                if (ok) {
                    u8 *self = g_00574DE0 + pl * 0x630;

                    pts[0] = NODE_POS(self, 0x13);
                    pts[1] = NODE_POS(self, 0x12);
                    pts[3] = NODE_POS((u8 *)PS2_PTR(rec->other), 0x13);
                    pts[2] = NODE_POS((u8 *)PS2_PTR(rec->other), 0x12);
                    for (j = 0; j < 4; j++) {
                        m4_apply_to(CAM + 0x180, pts[j], v);
                        if (clip_out(v)) {
                            ok = 0;
                            break;
                        }
                    }
                }
            } else {
                ok = 0;
            }
            if (ok && rec->shown != 0) {
                if (!started) {
                    u32 *next;

                    started = 1;
                    p = put2(p, 0x30000003, PS2_ADDR(g_007A1B40));
                    p = put2(p, 0x13000000, 0x51000003);
                    p = put2(p, 0x50000000, PS2_ADDR(g_003FFCD0));
                    p = put2(p, 0x11000000, 0);
                    p = put2(p, 0x10000000, 0);
                    p = put2(p, 0, 0x14000000);
                    p = put2(p, 0x10000004, 0);
                    p = put2(p, 0x11000000, 0x6C040000);
                    next = p + 16;
                    m4_copy(p, CAM + 0x100);
                    p = next;
                }
                for (j = 0; j < 2; j++) {
                    int data = SP_BUF * 0xD0 + (int)PS2_ADDR((u8 *)rec + j * 0x1B0) + 0x30;

                    p = put2(p, 0x10000002, 0);
                    p = put2(p, 0x11000000, 0x6C028000);
                    if (j == 0) {
                        p = put4(p, pts[0]);
                        p = put4(p, pts[2]);
                    } else {
                        p = put4(p, pts[1]);
                        p = put4(p, pts[3]);
                    }
                    p = put2(p, 0x3000000D, data);
                    p = put2(p, 0x11000000, 0x6C0D8002);
                    p = put2(p, 0x10000000, 0);
                    p = put2(p, 0, 0x17000000);
                }
            }
        }
    }
    SP_PKT_SET(p);
}

/* Turns direction `o` (+0x00) by `angle` about the flat axis across it (-o x up) and gives it
 * length `len` in `out` (w = 0). */
#define TURN_ACROSS(o, angle, len, out) { \
    v4_scale(neg, o, -1.0f); \
    v4_cross(axis, neg, UP_AXIS); \
    v4_normal(axis, axis); \
    func_0029DF20(angle, m, axis); \
    m4_apply(out, m, o); \
    v4_normal(out, out); \
    v4_scale(out, out, len); }

/* The length of a camera move object: +0x20 growing to +0x24 over frames +0x44 of +0x48. */
static inline float move_length(const CamMove *c)
{
    float a, b, q, d;

    if (c->len_at >= c->len_frames)
        return c->len1;
    a = c->len0;
    b = c->len1;
    q = (float)c->len_at / (float)c->len_frames;
    d = b - a;
    return 0.0f + a + d * q;
}

/* 0x002EB270, 0x380 bytes, matching. The offset of camera move `obj` for this frame in `out`: direction
 * +0x00 tilted up / down by the angle +0x28..+0x2C (reached over frames +0x34 of +0x38), with the
 * length of move_length. Returns 1 (and counts the frame) while the tilt is still moving. */
int func_002EB270(u8 *obj, float *out)
{
    float m[4][4], axis[4], neg[4];
    float len = move_length(CAM_MOVE(obj));
    float angle, q;

    if (CAM_MOVE(obj)->tilt_at >= CAM_MOVE(obj)->tilt_frames) {
        angle = CAM_MOVE(obj)->tilt1 - CAM_MOVE(obj)->tilt0;
        TURN_ACROSS(CAM_MOVE(obj)->dir, angle, len, out);
        return 0;
    }
    q = (float)CAM_MOVE(obj)->tilt_at / (float)CAM_MOVE(obj)->tilt_frames;
    angle = (CAM_MOVE(obj)->tilt1 - CAM_MOVE(obj)->tilt0);
    angle *= q;
    TURN_ACROSS(CAM_MOVE(obj)->dir, angle, len, out);
    CAM_MOVE(obj)->tilt_at++;
    return 1;
}

/* 0x002EB5F0, 0x4A8 bytes. Turns offset `out` of camera move `obj` about Y by the angle +0x30
 * (reached over frames +0x3C of +0x40) starting from matrix 0x413E80, then gives it the length
 * of move_length (w = 0). Returns 1 (and counts the frame) while the turn is still moving. */
int func_002EB5F0(u8 *obj, float *out)
{
    float m[4][4];
    float len, yaw;
    u32 c, f;
    int moving, k;

    for (k = 0; k < 16; k++)
        (&m[0][0])[k] = ((const float *)PS2_PTR(0x00413E80))[k];
    len = move_length((const CamMove *)obj);
    c = *(u32 *)(obj + 0x3C);
    f = *(u32 *)(obj + 0x40);
    moving = c < f;
    if (moving)
        yaw = *(float *)(obj + 0x30) * ((float)c / (float)f);
    else
        yaw = *(float *)(obj + 0x30);
    vu0_rot_y(m, yaw);
    mat_vec(out, &m[0][0], out);
    normalize3(out);
    for (k = 0; k < 4; k++)
        out[k] *= len;
    if (moving)
        *(u32 *)(obj + 0x3C) += 1;
    return moving;
}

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
/* The free camera (0x7A1C30). */
typedef struct {
    float unknown_0[0x70];
    float eye[4], at[4];                     /* +0x1C0 */
    float unknown_1E0[0x18];
} __attribute__((aligned(16))) FreeCam;
extern FreeCam g_007A1C30;

extern int g_00669DB8[], g_00669DD4[], g_00669F98[];
/* The stage of the settings (in mode 2 one of five by 0x669F98). */
static inline int setting_stage(void)
{
    if (g_00669DB8[0] != 2)
        return g_00669DD4[0];
    return g_00669DD4[g_00669F98[0] % 5];
}

/* 0.0001 in a register, not in the small data */
static inline float eps(void)
{
#ifndef SW2E_PC
    float r;
    int e = 0x38D1B717;

    asm { mtc1 e, r }
    return r;
#else
    return 0.0001f;
#endif
}
/* The two limits of the free camera's height, per stage. */
extern const float g_00442EA4[][4], g_00442FF4[][4], g_00443530[][3], g_00443534[][3];
#define CAM_LOW_A (g_00442EA4[setting_stage()][0] * g_00443530[setting_stage()][0])
#define CAM_LOW_B (g_00442FF4[setting_stage()][0] * g_00443534[setting_stage()][0])

extern u8 g_00500700[][0x88];               /* the pads */
extern u8 g_00500704[][0x88];               /* their own reports: sticks at +4 */
static inline int pad_ready(int port)
{
    const u8 *p = (u8 *)g_00500700 + port * 0x88;

    return (p[0x64] & 1) ? (p[0x65] & 1) == 1 : 0;
}
static inline u8 pad_stick(int port, int k)
{
    u32 off = port * 0x88;
    const u8 *raw;

    if (!pad_ready(port))
        return 0x80;
    raw = (u8 *)g_00500704 + off;
    return raw[k];
}

static inline void clear_bytes(void *out, u32 n)
{
    u8 *p = (u8 *)out;
    u32 k = n;

    if (p != 0) {
        while (k != 0) {
            *p++ = 0;
            k--;
        }
    }
}

#pragma push
#pragma optimize_for_size on
/* 0x002ECB80, 0x5C8 bytes, matching. Turns the free camera (0x7A1C30: eye +0x1C0, target +0x1D0) with the
 * right stick of pad `port`: x past 0x40 from centre turns it about Y (func_0029E070); y past
 * 0x40 tilts a copy, kept only when the turn moved the eye sideways and its height over the
 * target stays above minus the stage's floor value (larger of 0x442EA4 * 0x443530 and
 * 0x442FF4 * 0x443534 for the stage). */
void func_002ECB80(int port)
{
    float eye_to[4], turned[4], move[4], tilt[4];
    FreeCam tmp;
    FreeCam *cam = &g_007A1C30;
    float low;
    int dx, dy;

    low = CAM_LOW_A > CAM_LOW_B ? CAM_LOW_A : CAM_LOW_B;
    dx = -(pad_stick(port, 4) - 0x80);
    dy = -(pad_stick(port, 5) - 0x80);
    if (func_0011B740(dx) > 0x40) {
        clear_bytes(move, 0x10);
        move[0] = (float)dx / 128.0f;
        func_0029E070((u8 *)cam, move);
    }
    if (func_0011B740(dy) > 0x40) {
        clear_bytes(tilt, 0x10);
        tmp = *cam;
        tilt[2] = (float)dy / 128.0f;
        v4_sub_by(cam->eye, cam->at, eye_to);
        if (v_distxz2(tilt, PS2_PTR(0x700000C0)) > eps()) {
            func_0029E070((u8 *)&tmp, tilt);
            v4_sub_by(tmp.eye, tmp.at, turned);
            if (eye_to[0] * turned[0] > 0.0f && turned[1] + low > 0.0f)
                *cam = tmp;
        }
    }
}

#pragma pop

/* 0x002EE530-0x002EE600: the window animation records. */

/* 0x002EE530, 0xC bytes, matching. A window animation record. */
u8 *func_002EE530(void) { return g_007A22A0; }

/* 0x002EE540, 0xC bytes, matching. A window animation record. */
u8 *func_002EE540(void) { return g_007A219C; }

/* 0x002EE550, 0xC bytes, matching. A window animation record. */
u8 *func_002EE550(void) { return g_007A21B0; }

/* 0x002EE560, 0xC bytes, matching. A window animation record. */
u8 *func_002EE560(void) { return g_007A21C4; }

/* 0x002EE570, 0xC bytes, matching. A window animation record. */
u8 *func_002EE570(void) { return g_007A21D8; }

/* 0x002EE580, 0xC bytes, matching. A window animation record. */
u8 *func_002EE580(void) { return g_007A21EC; }

/* 0x002EE590, 0xC bytes, matching. A window animation record. */
u8 *func_002EE590(void) { return g_007A2200; }

/* 0x002EE5A0, 0xC bytes, matching. A window animation record. */
u8 *func_002EE5A0(void) { return g_007A2214; }

/* 0x002EE5B0, 0xC bytes, matching. A window animation record. */
u8 *func_002EE5B0(void) { return g_007A2228; }

/* 0x002EE5C0, 0xC bytes, matching. A window animation record. */
u8 *func_002EE5C0(void) { return g_007A223C; }

/* 0x002EE5D0, 0xC bytes, matching. A window animation record. */
u8 *func_002EE5D0(void) { return g_007A228C; }

/* 0x002EE5F0, 0xC bytes, matching. A window animation record. */
u8 *func_002EE5F0(void) { return g_007A2264; }

/* 0x002EE600, 0xC bytes, matching. A window animation record. */
u8 *func_002EE600(void) { return g_007A2278; }

/* The window step of the gallery pages below: result = 1 while the window record 0x7A2034 has
 * been opened fewer than 30 times (counting), else 0. */
static inline void gallery_window_step(void)
{
    u8 alpha;

    *(u32 *)(g_007A2034 + 0x288) = func_001AE550(1.0f, g_007A2034, 0, &alpha, 0);
    if (*(u32 *)(g_007A2034 + 0x284) < 0x1E) {
        *(u32 *)(g_007A2034 + 0x288) = 1;
        *(u32 *)(g_007A2034 + 0x284) += 1;
    } else {
        *(u32 *)(g_007A2034 + 0x288) = 0;
    }
}

/* 0x002EF150, 0x24 bytes, matching. Gallery mode 4: the page result = func_003EEF60(). The arguments the
 * callers pass are not read. */
void func_002EF150(u32 a, u32 b, u32 c, u32 d, u32 e, void *f, u8 g, u8 h, u8 i)
{
    *(u32 *)(g_007A2034 + 0x288) = func_003EEF60();
}

/* 0x002EF180, 0x78 bytes, matching. Gallery mode 12: func_00397330, then the gallery window step. The
 * argument the caller passes is not read. */
void func_002EF180(u32 a)
{
    func_00397330();
    gallery_window_step();
}

/* 0x002EF200, 0x78 bytes, matching. Gallery mode 13: func_003E4DA0, then the gallery window step. The
 * arguments the caller passes are not read. */
void func_002EF200(u32 a, u32 b, int c, void *d, u32 e, u8 f, u8 g, u8 h)
{
    func_003E4DA0();
    gallery_window_step();
}

/* 0x002EF300, 0x24 bytes, matching. Gallery mode 6: the page result = the record page of `id`
 * (func_002B7C30 with its alternative text). */
void func_002EF300(u32 pack, void *a1, u32 mode, u8 sel, u8 id)
{
    *(u32 *)(g_007A2034 + 0x288) = func_002B7C30((u8 *)PS2_PTR(pack), (int)PS2_ADDR(a1), mode, sel, id, 1);
}

/* 0x002EF330, 0x24 bytes, matching. Gallery mode 11: the page result = the skill page (func_002B7200). */
void func_002EF330(u32 pack, void *a1, u32 mode, u8 sel, u8 cursor, u8 cur)
{
    *(u32 *)(g_007A2034 + 0x288) = func_002B7200((u8 *)PS2_PTR(pack), (int)PS2_ADDR(a1), mode, sel, cursor, cur);
}
