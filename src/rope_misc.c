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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float sqrtf(float x);
float vu0_angle(float x, float z);                          /* VU0 micro subroutine 0x30 */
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
#define CAM ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0)))   /* current camera ($gp -0x7930) */
#define UP_AXIS ((const float *)PS2_PTR(0x00424D00))       /* the up vector */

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

/* 1 when a clip-space point lies outside -w..w on x, y or z. */
static int clip_out(const float *v)
{
    float w = v[3];
    int k;

    for (k = 0; k < 3; k++) {
        if (v[k] < -w || !(v[k] <= w))
            return 1;
    }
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

/* out = a x b (x, y, z), out.w = 0. */
static void cross3(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = 0.0f;
}

/* 0x002E9840, 0x324 bytes. Steps rope `r` (Verlet): every point moves by its last move plus the
 * rope's push (+0x00), then +0x24 passes of the optional hook (+0x18, a code address) and the
 * length constraints (+0x20 rest length between neighbours). Sets +0x2C when the camera sees the
 * rope turn left (the angle from its first point to the camera is 0..pi past the angle to its
 * last point). Points +0x10, previous points +0x14, count +0x1C. */
void func_002E9840(u8 *r)
{
    u8 *cam = CAM;
    float *pts, *prev, *a, *b;
    float d[4], last[4], eye[4];
    float dist, f, diff;
    int n, i, it, k;

    for (i = 0; i < *(int *)(r + 0x1C); i++) {
        prev = (float *)PS2_PTR(*(u32 *)(r + 0x14)) + i * 4;
        pts = (float *)PS2_PTR(*(u32 *)(r + 0x10)) + i * 4;
        for (k = 0; k < 4; k++) {
            d[k] = pts[k] - prev[k];
            prev[k] = pts[k];
        }
        for (k = 0; k < 4; k++)
            d[k] += ((float *)r)[k];
        pts = (float *)PS2_PTR(*(u32 *)(r + 0x10)) + i * 4;
        for (k = 0; k < 4; k++)
            pts[k] += d[k];
    }

    for (it = 0; it < *(int *)(r + 0x24); it++) {
        if (*(u32 *)(r + 0x18) != 0)
            ((void (*)(u8 *))PS2_FUNC(*(u32 *)(r + 0x18)))(r);
        for (i = 0; i < *(int *)(r + 0x1C) - 1; i++) {
            pts = (float *)PS2_PTR(*(u32 *)(r + 0x10));
            a = pts + i * 4;
            b = pts + (i + 1) * 4;
            for (k = 0; k < 4; k++)
                d[k] = b[k] - a[k];
            dist = len3(d);
            f = (dist - *(float *)(r + 0x20)) * 0.5f;
            for (k = 0; k < 4; k++)
                d[k] = b[k] - a[k];
            normalize3(d);
            for (k = 0; k < 4; k++)
                d[k] *= f;
            for (k = 0; k < 4; k++)
                a[k] += d[k];
            b = (float *)PS2_PTR(*(u32 *)(r + 0x10)) + (i + 1) * 4;
            for (k = 0; k < 4; k++)
                b[k] -= d[k];
        }
    }

    pts = (float *)PS2_PTR(*(u32 *)(r + 0x10));
    n = *(int *)(r + 0x1C);
    for (k = 0; k < 4; k++) {
        last[k] = pts[(n - 1) * 4 + k] - pts[k];
        eye[k] = ((float *)(cam + 0x1C0))[k] - pts[k];
    }
    diff = vu0_angle(eye[0], eye[2]) - vu0_angle(last[0], last[2]);
    if (!(diff <= PI_F))
        diff -= TWO_PI_F;
    else if (diff < -PI_F)
        diff += TWO_PI_F;
    r[0x2C] = 0.0f < diff && diff <= PI_F;
}

/* 0x002E9B70, 0x428 bytes. Draws rope `r` as a strip of +0x1C x 2 vertices facing the camera:
 * a GIF packet (RGBAQ + XYZ2 per vertex, colour 0x14/0x0A/0x05/0x80) appended at the scratchpad
 * packet pointer, the two edge points of each rope point from table 0x442E00 (+0x2C set) or
 * 0x442E20. When a point is off screen the rest of the strip is filled with 0x80 bytes. */
void func_002E9B70(u8 *r)
{
    u8 *cam = CAM;
    const float *edge = (const float *)PS2_PTR(r[0x2C] != 0 ? 0x00442E00 : 0x00442E20);
    const float *cm = (const float *)cam;
    float t[4][4], m[4][4], q[4][4], v[4], inv;
    u32 *p = SP_PKT;
    int n = *(int *)(r + 0x1C);
    int i, j, k, c;

    /* the camera's rotation inverted (transposed), no translation column */
    for (k = 0; k < 4; k++) {
        for (c = 0; c < 4; c++)
            t[k][c] = cm[c * 4 + k];
    }
    t[0][3] = 0.0f;
    t[1][3] = 0.0f;
    t[2][3] = 0.0f;

    p[0] = (n * 4 + 1) | 0x10000000;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = (*(int *)(r + 0x1C) * 4 + 1) | 0x51000000;
    *(u64 *)(p + 4) = (u64)(long long)(*(int *)(r + 0x1C) << 1) | 0x2026400000008000ULL;
    *(u64 *)(p + 6) = 0x41;
    p += 8;

    for (i = 0; i < *(int *)(r + 0x1C); i++) {
        const float *pt = (const float *)PS2_PTR(*(u32 *)(r + 0x10)) + i * 4;

        for (k = 0; k < 3; k++) {
            for (c = 0; c < 4; c++)
                m[k][c] = t[k][c];
        }
        m[3][0] = t[3][0] + pt[0];
        m[3][1] = t[3][1] + pt[1];
        m[3][2] = t[3][2] + pt[2];
        m[3][3] = t[3][3];

        mat_vec(v, (const float *)(cam + 0xC0), m[3]);
        if (clip_out(v)) {
            n = *(int *)(r + 0x1C) - i;
            func_001185E0((u8 *)p, n * 0x40, 0x80);
            p = (u32 *)((u8 *)p + (*(int *)(r + 0x1C) - i) * 0x40);
            SP_PKT_SET(p);
            return;
        }
        for (k = 0; k < 4; k++)
            mat_vec(q[k], (const float *)(cam + 0x100), m[k]);
        for (j = 0; j < 2; j++) {
            mat_vec(v, &q[0][0], edge + j * 4);
            inv = 1.0f / v[3];
            for (k = 0; k < 4; k++)
                v[k] *= inv;
            p[0] = 0x14;
            p[1] = 0x0A;
            p[2] = 0x05;
            p[3] = 0x80;
            p[4] = (u32)(int)(v[0] * 16.0f);
            p[5] = (u32)(int)(v[1] * 16.0f);
            p[6] = (u32)(int)(v[2] * 16.0f);
            p[7] = 0;
            p += 8;
        }
    }
    SP_PKT_SET(p);
}

/* One rope of func_002E9FA0: a Hermite curve from the point `table` of matrix `m` to the
 * position of `node` (+0x30), starting tangent straight up by (200 - distance) * 1.8 (at least
 * 0), ending tangent sideways (`side` along the cross product with the up vector, lowered by
 * half the start tangent). */
static void hermite_rope(u8 *rope, const float *m, const float *node, u32 table, float side)
{
    float s[4], p1[4], t0[4], sd[4], d[4];
    float up, t, step, t2, t3, h00, h10, h01, h11;
    float *pt;
    int n, i, k;

    mat_vec(s, m, (const float *)PS2_PTR(table));
    for (k = 0; k < 4; k++) {
        p1[k] = node[0x30 / 4 + k];
        d[k] = p1[k] - s[k];
    }
    up = (200.0f - len3(d)) * 1.8f;
    if (!(0.0f <= up))
        up = 0.0f;
    t0[0] = 0.0f;
    t0[1] = up;
    t0[2] = 0.0f;
    t0[3] = 0.0f;

    for (k = 0; k < 4; k++)
        d[k] = s[k] - p1[k];
    cross3(sd, d, UP_AXIS);
    normalize3(sd);
    for (k = 0; k < 4; k++)
        sd[k] *= side;
    sd[1] = -up * 0.5f;

    n = *(int *)(rope + 0x1C);
    step = 1.0f / (float)(n - 1);
    t = 0.0f;
    for (i = 0; i < *(int *)(rope + 0x1C); i++) {
        t2 = t * t;
        t3 = t * t2;
        h00 = 1.0f + (2.0f * t3 - 3.0f * t2);
        h10 = t + ((0.0f + t3) - 2.0f * t2);
        h01 = (0.0f + 3.0f * t2) + -2.0f * t3;
        h11 = t3 - t2;
        pt = (float *)PS2_PTR(*(u32 *)(rope + 0x10)) + i * 4;
        for (k = 0; k < 4; k++)
            pt[k] = s[k] * h00;
        for (k = 0; k < 4; k++)
            pt[k] += t0[k] * h10;
        for (k = 0; k < 4; k++)
            pt[k] += sd[k] * h11;
        for (k = 0; k < 4; k++)
            pt[k] += p1[k] * h01;
        t += step;
    }
}

/* 0x002E9FA0, 0x660 bytes. Lays out two ropes as curves from points of matrix `m` to node
 * `node`: rope `a` from point 0x442E40 (sideways -120), then rope `b` from point 0x442E50
 * (sideways 150). */
void func_002E9FA0(u8 *b, u8 *a, u8 *node, float *m)
{
    hermite_rope(a, m, (const float *)node, 0x00442E40, -120.0f);
    hermite_rope(b, m, (const float *)node, 0x00442E50, 150.0f);
}

/* 0x002EAB50, 0x598 bytes. Draws the links of the two players' units: for each of the 3 link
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
        u8 *u = (u8 *)PS2_PTR(0x00574DE0 + pl * 0x630);

        for (k = 0; k < 3; k++) {
            u32 rec_a = 0x007A0640 + pl * 0xA80 + k * 0x380;
            u8 *rec = (u8 *)PS2_PTR(rec_a);
            const float *pts[4];
            int ok = 0;

            if (u[0x198] & 2) {
                u32 oa = *(u32 *)(rec + 8);
                u8 *o = (u8 *)PS2_PTR(oa);

                ok = oa != 0;
                if (ok)
                    ok = *(u32 *)(u + 0x11C) != 0;
                if (ok)
                    ok = *(u32 *)(o + 0x11C) != 0;
                if (ok)
                    ok = func_00271300(u) != 0;
                if (ok)
                    ok = !(u[0x19C] & 2);
                if (ok)
                    ok = !(o[0x19C] & 2);
                if (ok)
                    ok = !(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(u + 0x210)) + 0x18) & 0x8000000);
                if (ok)
                    ok = !(*(u32 *)((u8 *)PS2_PTR(*(u32 *)(o + 0x210)) + 0x18) & 0x8000000);
                if (ok)
                    ok = (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(u + 0x210)) + 0x18) & 0x400000) != 0;
                if (ok)
                    ok = (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(o + 0x210)) + 0x18) & 0x400000) != 0;
                if (ok) {
                    u8 *self = (u8 *)PS2_PTR(0x00574DE0 + pl * 0x630);

                    pts[0] = (const float *)((u8 *)func_0016A170(self, 0x13) + 0x30);
                    pts[1] = (const float *)((u8 *)func_0016A170(self, 0x12) + 0x30);
                    o = (u8 *)PS2_PTR(*(u32 *)(rec + 8));
                    pts[3] = (const float *)((u8 *)func_0016A170(o, 0x13) + 0x30);
                    o = (u8 *)PS2_PTR(*(u32 *)(rec + 8));
                    pts[2] = (const float *)((u8 *)func_0016A170(o, 0x12) + 0x30);
                    for (j = 0; j < 4; j++) {
                        float v[4];

                        mat_vec(v, (const float *)(CAM + 0x180), pts[j]);
                        if (clip_out(v)) {
                            ok = 0;
                            break;
                        }
                    }
                }
            }
            if (!ok || *(u32 *)rec == 0)
                continue;

            if (!started) {
                p[0] = 0x30000003;
                started = 1;
                p[1] = 0x007A1B40;
                p[2] = 0x13000000;
                p[3] = 0x51000003;
                p[4] = 0x50000000;
                p[5] = 0x003FFCD0;
                p[6] = 0x11000000;
                p[7] = 0;
                p[8] = 0x10000000;
                p[9] = 0;
                p[10] = 0;
                p[11] = 0x14000000;
                p[12] = 0x10000004;
                p[13] = 0;
                p[14] = 0x11000000;
                p[15] = 0x6C040000;
                for (j = 0; j < 16; j++)
                    p[16 + j] = ((u32 *)(CAM + 0x100))[j];
                p += 32;
            }
            for (j = 0; j < 2; j++) {
                const float *e0 = j == 0 ? pts[0] : pts[1];
                const float *e1 = j == 0 ? pts[2] : pts[3];
                int c;

                p[0] = 0x10000002;
                p[1] = 0;
                p[2] = 0x11000000;
                p[3] = 0x6C028000;
                for (c = 0; c < 4; c++) {
                    ((float *)p)[4 + c] = e0[c];
                    ((float *)p)[8 + c] = e1[c];
                }
                p[12] = 0x3000000D;
                p[13] = rec_a + j * 0x1B0 + SP_BUF * 0xD0 + 0x30;
                p[14] = 0x11000000;
                p[15] = 0x6C0D8002;
                p[16] = 0x10000000;
                p[17] = 0;
                p[18] = 0;
                p[19] = 0x17000000;
                p += 20;
            }
        }
    }
    SP_PKT_SET(p);
}

/* Turns direction `o` (+0x00) by `angle` about the flat axis across it (-o x up) and gives it
 * length `len` in `out` (w = 0). */
static void turn_across(const float *o, float angle, float len, float *out)
{
    float neg[4], axis[4], m[4][4];
    int k;

    for (k = 0; k < 4; k++)
        neg[k] = o[k] * -1.0f;
    cross3(axis, neg, UP_AXIS);
    normalize3(axis);
    func_0029DF20(angle, m, axis);
    mat_vec(out, &m[0][0], o);
    normalize3(out);
    for (k = 0; k < 4; k++)
        out[k] *= len;
}

/* The length of a camera move object: +0x20 growing to +0x24 over frames +0x44 of +0x48. */
static float move_length(u8 *obj)
{
    u32 c = *(u32 *)(obj + 0x44), f = *(u32 *)(obj + 0x48);

    if (c < f)
        return 0.0f + *(float *)(obj + 0x20)
               + (*(float *)(obj + 0x24) - *(float *)(obj + 0x20)) * ((float)c / (float)f);
    return *(float *)(obj + 0x24);
}

/* 0x002EB270, 0x380 bytes. The offset of camera move `obj` for this frame in `out`: direction
 * +0x00 tilted up / down by the angle +0x28..+0x2C (reached over frames +0x34 of +0x38), with the
 * length of move_length. Returns 1 (and counts the frame) while the tilt is still moving. */
int func_002EB270(u8 *obj, float *out)
{
    float len = move_length(obj);
    u32 c = *(u32 *)(obj + 0x34), f = *(u32 *)(obj + 0x38);
    float span = *(float *)(obj + 0x2C) - *(float *)(obj + 0x28);

    if (c < f) {
        turn_across((const float *)obj, span * ((float)c / (float)f), len, out);
        *(u32 *)(obj + 0x34) += 1;
        return 1;
    }
    turn_across((const float *)obj, span, len, out);
    return 0;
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
    len = move_length(obj);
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

/* The stage of the settings (in mode 2 one of five by 0x669F98). */
static int setting_stage(void)
{
    if (*(int *)PS2_PTR(0x00669DB8) == 2)
        return *(int *)PS2_PTR(0x00669DD4 + (*(int *)PS2_PTR(0x00669F98) % 5) * 4);
    return *(int *)PS2_PTR(0x00669DD4);
}

/* 0x002ECB80, 0x5C8 bytes. Turns the free camera (0x7A1C30: eye +0x1C0, target +0x1D0) with the
 * right stick of pad `port`: x past 0x40 from centre turns it about Y (func_0029E070); y past
 * 0x40 tilts a copy, kept only when the turn moved the eye sideways and its height over the
 * target stays above minus the stage's floor value (larger of 0x442EA4 * 0x443530 and
 * 0x442FF4 * 0x443534 for the stage). */
void func_002ECB80(int port)
{
    u8 *cam = (u8 *)PS2_PTR(0x007A1C30);
    u8 *pad = (u8 *)PS2_PTR(0x00500700 + port * 0x88);
    float tmp[0x240 / 4];
    float move[4], d1[4], d2[4];
    float a, b, floor_h, len2;
    int ready, dx, dy, k;

    a = *(float *)PS2_PTR(0x00442EA4 + setting_stage() * 0x10)
        * *(float *)PS2_PTR(0x00443530 + setting_stage() * 0xC);
    b = *(float *)PS2_PTR(0x00442FF4 + setting_stage() * 0x10)
        * *(float *)PS2_PTR(0x00443534 + setting_stage() * 0xC);
    if (b < a)
        floor_h = *(float *)PS2_PTR(0x00442EA4 + setting_stage() * 0x10)
                  * *(float *)PS2_PTR(0x00443530 + setting_stage() * 0xC);
    else
        floor_h = *(float *)PS2_PTR(0x00442FF4 + setting_stage() * 0x10)
                  * *(float *)PS2_PTR(0x00443534 + setting_stage() * 0xC);

    ready = (pad[0x64] & 1) ? (pad[0x65] & 1) == 1 : 0;
    dx = -((ready ? pad[0x08] : 0x80) - 0x80);
    ready = (pad[0x64] & 1) ? (pad[0x65] & 1) == 1 : 0;
    dy = -((ready ? pad[0x09] : 0x80) - 0x80);

    if (func_0011B740(dx) > 0x40) {
        for (k = 0; k < 4; k++)
            move[k] = 0.0f;
        move[0] = (float)dx / 128.0f;
        func_0029E070(cam, move);
    }
    if (func_0011B740(dy) > 0x40) {
        const float *zero = (const float *)PS2_PTR(0x700000C0);

        for (k = 0; k < 4; k++)
            move[k] = 0.0f;
        for (k = 0; k < 0x240 / 4; k++)
            tmp[k] = ((float *)cam)[k];
        move[2] = (float)dy / 128.0f;
        for (k = 0; k < 4; k++)
            d1[k] = ((float *)(cam + 0x1D0))[k] - ((float *)(cam + 0x1C0))[k];
        len2 = (zero[0] - move[0]) * (zero[0] - move[0]) + (zero[2] - move[2]) * (zero[2] - move[2]);
        if (len2 > 0.0001f) {
            func_0029E070((u8 *)tmp, move);
            for (k = 0; k < 4; k++)
                d2[k] = tmp[0x1D0 / 4 + k] - tmp[0x1C0 / 4 + k];
            if (d1[0] * d2[0] > 0.0f && d2[1] + floor_h > 0.0f) {
                for (k = 0; k < 0x240 / 4; k++)
                    ((float *)cam)[k] = tmp[k];
            }
        }
    }
}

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
