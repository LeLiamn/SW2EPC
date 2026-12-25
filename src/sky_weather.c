/*
 * sky_weather.c - The sun's glare quads and its far point, the gate view camera, and the rain /
 * snow drops (directions, set-up, per-frame motion and their VU1 packets).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SKY_WEATHER_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float sqrtf(float x);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

#define SP_U32(o) (*(u32 *)PS2_PTR(0x70000000 + (o)))           /* (scratchpad) */
#define SP_PKT PS2_GETP(u32 *, 0x70000158)                      /* the packet pointer */
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))                  /* the double-buffer index */

#define SETTINGS (*(u32 *)PS2_PTR(0x00669F60))                  /* settings flags */
#define VIEW ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0)))       /* the current camera object */
#define SUN_KIND (*(int *)PS2_PTR(0x0045CFB0))                  /* row of the sun table 0x412CC0 */
#define WEATHER (*(int *)PS2_PTR(0x0045CFB8))                   /* 0 rain?, 1 snow? */
#define SPREAD(k) (*(float *)PS2_PTR(0x0045CFC0 + (k) * 4))     /* drop speed spread by kind */
#define STEP(k) (*(float *)PS2_PTR(0x00413C50 + (k) * 8))       /* drop step by kind */
#define DROPS(p) (((u32 *)PS2_PTR(0x0045D630))[p])              /* per view: 100 drops (0x30 each) */
#define DROP_PKT(p) (((u32 *)PS2_PTR(0x0045D640))[p])           /* per view: 2 x 0x660 packets */
#define SHELTERED(p) (((int *)PS2_PTR(0x0045D628))[p])          /* per view: under a roof (0x100)? */
#define DIRS ((float *)PS2_PTR(0x007A05C0))                     /* 8 fall directions */

/* A ray (or swept sphere) test against the scenery (func_001F3930), as camera.c's Ray. */
typedef struct {
    u32 from;                /* PS2 address of the start point */
    u32 to;                  /* PS2 address of the end point */
    u32 who;
    float radius;
    float range;
    u32 pad;
    u8 result;               /* +0x18: hit */
    u8 pad2[3];
    float height;
    float hit[4];
    float normal[4];
} SkyRay;

/* The scratchpad's LCG random number, low 16 bits of the high half. */
static u32 rand16(void)
{
    SP_U32(0x15C) = SP_U32(0x15C) * 0x41C64E6D + 0x3039;
    return SP_U32(0x15C) >> 16 & 0xFFFF;
}

/* Float to unsigned as the original converts it (values from 2^31 up by subtracting 2^31). */
static u32 f2u(float f)
{
    if (2147483648.0f <= f)
        return (u32)(int)(f - 2147483648.0f) | 0x80000000u;
    return (u32)(int)f;
}

/* out = m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3] * v.w (VU0 matrix times vector). */
static void mat_vec(float *out, const float *m, const float *v)
{
    float r[4];
    int c;

    for (c = 0; c < 4; c++)
        r[c] = m[c] * v[0] + m[4 + c] * v[1] + m[8 + c] * v[2] + m[12 + c] * v[3];
    for (c = 0; c < 4; c++)
        out[c] = r[c];
}

/* Each row of `rows` (4 x 4) through matrix `m`, into `out`. */
static void mat_rows(float *out, const float *m, const float *rows)
{
    int i;

    for (i = 0; i < 4; i++)
        mat_vec(out + i * 4, m, rows + i * 4);
}

/* `v` scaled to length 1 (x, y, z), w 0. */
static void norm3(float *out, const float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));

    out[0] = v[0] * q;
    out[1] = v[1] * q;
    out[2] = v[2] * q;
    out[3] = 0.0f;
}

static void identity(float m[4][4])
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i][k] = i == k ? 1.0f : 0.0f;
}

/* The sun's point for camera object `cam`: its eye (+0x1C0) on the ground (func_001F2B70) plus
 * 30000 units along the sun direction of the stage (table 0x412D80, index +2 of the stage entry
 * 0x5BA694 + n * 100; n from the settings: 0x54 in mode 2, 0x55 in mode 3, else 0x669DC0). */
static void sun_point(u8 *cam, float *out)
{
    float pos[4], dir[4];
    int mode = *(int *)PS2_PTR(0x00669DB8), n, c;
    u8 *entry;

    for (c = 0; c < 4; c++)
        pos[c] = ((float *)(cam + 0x1C0))[c];
    pos[1] = func_001F2B70((u8 *)pos);
    if (mode == 2) {
        n = 0x54;
    } else {
        n = *(int *)PS2_PTR(0x00669DC0);
        if (mode == 3)
            n = 0x55;
    }
    entry = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA694) + n * 100);
    norm3(dir, (float *)PS2_PTR(0x00412D80 + *(u16 *)(entry + 2) * 0x10));
    for (c = 0; c < 4; c++)
        out[c] = pos[c] + dir[c] * 30000.0f;
}

/* 0x002E4AD0, 0x16C bytes. The sun's point for view `k` (camera object 0x5B4BC0 + k * 0x240)
 * into `out`: its eye on the ground plus 30000 units along the stage's sun direction. */
void func_002E4AD0(int k, float *out)
{
    sun_point((u8 *)PS2_PTR(0x005B4BC0 + k * 0x240), out);
}

/* 0x002E4C40, 0x694 bytes. Appends the sun's two glare quads (sizes and colours from row 0x45CFB0
 * of the table 0x412CC0, texture coordinates 0x413920) to the scratchpad packet: square quads
 * facing the current camera (0x45D2C0) at the sun's point, as GS triangle strips; a vertex whose
 * last three vertices left the clip volume (camera +0xC0) gets the no-draw bit. */
void func_002E4C40(void)
{
    u8 *cam = VIEW;
    float quad[2][4][4], sun[4], fwd[4], m[4][4], scr[4][4], clip[4][4], v[4], c[4], q;
    float *row = (float *)PS2_PTR(0x00412CC0 + SUN_KIND * 0x20);
    u32 *p, *st, out = 0;
    u8 *col;
    int k, j, i;

    for (k = 0; k < 2; k++, row += 4) {
        float s = row[0];

        for (j = 0; j < 4; j++) {
            quad[k][j][0] = j < 2 ? -s : s;
            quad[k][j][1] = (j & 1) ? s : -s;
            quad[k][j][2] = 0.0f;
            quad[k][j][3] = 1.0f;
        }
    }
    sun_point(cam, sun);
    /* The billboard matrix: right, up, forward (to the camera's target), at the sun's point. */
    for (i = 0; i < 4; i++)
        fwd[i] = ((float *)(cam + 0x1D0))[i] - ((float *)(cam + 0x1C0))[i];
    {
        float *up = (float *)PS2_PTR(0x00424D00);

        m[0][0] = fwd[1] * up[2] - up[1] * fwd[2];
        m[0][1] = fwd[2] * up[0] - up[2] * fwd[0];
        m[0][2] = fwd[0] * up[1] - up[0] * fwd[1];
        m[0][3] = 0.0f;
    }
    m[1][0] = m[0][1] * fwd[2] - fwd[1] * m[0][2];
    m[1][1] = m[0][2] * fwd[0] - fwd[2] * m[0][0];
    m[1][2] = m[0][0] * fwd[1] - fwd[0] * m[0][1];
    m[1][3] = 0.0f;
    norm3(m[0], m[0]);
    norm3(m[1], m[1]);
    norm3(m[2], fwd);
    for (i = 0; i < 4; i++)
        m[3][i] = sun[i];
    mat_rows(&scr[0][0], (float *)(cam + 0x100), &m[0][0]);
    mat_rows(&clip[0][0], (float *)(cam + 0xC0), &m[0][0]);

    p = SP_PKT;
    for (k = 0; k < 2; k++) {
        p[0] = 0x1000000D;
        p[1] = 0;
        p[2] = 0x13000000;
        p[3] = 0x5000000D;
        *(u64 *)(p + 4) = 0x302E400000008004ULL;    /* GIF tag: 4 vertices, strip */
        *(u64 *)(p + 6) = 0x412;                    /* ST, RGBAQ, XYZ2 */
        p += 8;
        st = (u32 *)PS2_PTR(0x00413920);
        for (j = 0; j < 4; j++, st += 4) {
            int xyz[3];

            mat_vec(v, &scr[0][0], quad[k][j]);
            q = 1.0f / v[3];
            for (i = 0; i < 3; i++)
                xyz[i] = (int)(v[i] * q * 16.0f);
            mat_vec(c, &clip[0][0], quad[k][j]);
            if (c[0] < -c[3] || !(c[0] <= c[3]) || c[1] < -c[3] || !(c[1] <= c[3])
                || c[2] < -c[3] || !(c[2] <= c[3]))
                out |= 1;
            col = (u8 *)PS2_PTR(0x00412CC0 + SUN_KIND * 0x20 + k * 0x10);
            p[0] = st[0];
            p[1] = st[1];
            ((float *)p)[2] = 1.0f;
            p[3] = 0;
            p[4] = col[4];
            p[5] = col[5];
            p[6] = col[6];
            p[7] = col[7];
            p[8] = (u32)xyz[0];
            p[9] = (u32)xyz[1];
            p[10] = (u32)xyz[2];
            p[11] = (out & 7) != 0 ? 0xFFFFFFFF : 0;
            p += 12;
            out <<= 1;
        }
    }
    SP_PKT_SET(p);
}

/* 0x002E6280, 0xEC bytes. Places the gate view's camera: record `o` (0x7A05A0) holds the path
 * entry (+8: eye x, y, z, target x, y, z, then two words), the camera object (+0xC), the offset
 * (+0x10) and the turn matrix (+0x14); eye (+0x1C0) and target (+0x1D0) = matrix x point +
 * offset; the two words go to +0x224 and +0x220. */
void func_002E6280(u8 *o)
{
    float *src = (float *)PS2_PTR(*(u32 *)(o + 8));
    u8 *cam = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
    float v[4], r[4], *add;
    int c;

    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = 0.0f;
    mat_vec(r, (float *)PS2_PTR(*(u32 *)(o + 0x14)), v);
    add = (float *)PS2_PTR(*(u32 *)(o + 0x10));
    for (c = 0; c < 4; c++)
        ((float *)(cam + 0x1C0))[c] = r[c] + add[c];
    v[0] = src[3];
    v[1] = src[4];
    v[2] = src[5];
    v[3] = 0.0f;
    mat_vec(r, (float *)PS2_PTR(*(u32 *)(o + 0x14)), v);
    add = (float *)PS2_PTR(*(u32 *)(o + 0x10));
    for (c = 0; c < 4; c++)
        ((float *)(cam + 0x1D0))[c] = r[c] + add[c];
    *(float *)(cam + 0x224) = src[6];
    *(float *)(cam + 0x220) = src[7];
}

/* 0x002E6410, 0xFC bytes. Starts the gate view (field.c, a gate opening): clears 0x45D620 and the
 * record 0x7A05A0 (func_002E6370), sets up its camera object 0x7A0360 (func_0017A920,
 * func_002E63B0), the offset 0x7A0350 = `pos`, the path entry `entry` (0x20 bytes) of the file at
 * +0x18 (from its offset word +4), and the matrix 0x7A0310 turned about Y by `yaw`. */
void func_002E6410(float yaw, float *pos, int entry)
{
    u8 *o = (u8 *)PS2_PTR(0x007A05A0);
    float *at = (float *)PS2_PTR(0x007A0350);
    u32 file;
    int c;

    *(u32 *)PS2_PTR(0x0045D620) = 0;
    func_002E6370((u32 *)o);
    *(u32 *)(o + 0xC) = 0x007A0360;
    func_0017A920((u8 *)PS2_PTR(0x007A0360));
    func_002E63B0((u8 *)PS2_PTR(*(u32 *)(o + 0xC)));
    *(u32 *)(o + 0x10) = 0x007A0350;
    for (c = 0; c < 4; c++)
        at[c] = pos[c];
    file = *(u32 *)(o + 0x18);
    *(u32 *)(o + 0x14) = 0x007A0310;
    *(u32 *)(o + 8) = file + *(u32 *)PS2_PTR(file + 4) + entry * 0x20;
    identity((float (*)[4])PS2_PTR(0x007A0310));
    vu0_rot_y((float (*)[4])PS2_PTR(0x007A0310), yaw);
}

/* 0x002E6A70, 0x3C8 bytes. Sets up 100 drops of kind `kind` in `d` (12 words each: head x, y, z,
 * w; tail x, y, z, w; the last tail y; speed factor; int phase i % 10; int state -2): random x, z
 * in a `size` square, y 600 above the camera's eye, the tail moved a random number of steps along
 * one of the 8 directions; then the two VU1 packets `pk` (0x660 bytes each: VIF UNPACK of 101
 * quadwords at 0x18, a GIF tag and the 100 tails). */
void func_002E6A70(float size, float *d, u8 *pk, int kind)
{
    float *p = d;
    int *pi;
    u32 n, r;
    int i, k, c;

    for (i = 0; i < 100; i++, p += 12) {
        pi = (int *)p;
        p[0] = size / 65535.0f * (float)(rand16() % 0xFFFF) - 0.5f * size;
        p[2] = size / 65535.0f * (float)(rand16() % 0xFFFF) - 0.5f * size;
        p[1] = *(float *)(VIEW + 0x1C4) - 600.0f;
        p[3] = 1.0f;
        p[8] = p[5];                    /* (the old tail y, as the original) */
        for (c = 0; c < 4; c++)
            p[4 + c] = p[c];
        n = f2u(1320.0f / STEP(kind));
        r = n != 0 ? rand16() % n : 0;
        {
            float *dir = DIRS + (i & 7) * 4;
            float s = (float)r * STEP(kind);

            for (c = 0; c < 4; c++)
                p[4 + c] = p[4 + c] + dir[c] * s;
        }
        r = rand16() % 100;
        p[9] = 1.0f + SPREAD(kind) * ((float)r / 100.0f);
        pi[10] = i % 10;
        pi[11] = -2;
    }
    for (k = 0; k < 2; k++) {
        u32 *q = (u32 *)(pk + k * 0x660);

        q[0] = 0;
        q[1] = 0;
        q[2] = 0x11000000;                          /* FLUSH */
        q[3] = 0x6C650018;                          /* UNPACK V4-32, 101 quadwords at 0x18 */
        *(u64 *)(q + 4) = 0x3024C00000008064ULL;    /* GIF tag: 100 vertices */
        *(u64 *)(q + 6) = 0x441;
        p = d;
        for (i = 0; i < 100; i++, p += 12)
            for (c = 0; c < 4; c++)
                q[8 + i * 4 + c] = ((u32 *)p)[4 + c];
    }
}

/* 0x002E6E40, 0x564 bytes. Starts weather `kind` (0x45CFB8): the 8 fall directions (0x7A05C0)
 * random in the kind's x / z ranges (tables 0x413C60 / 0x413C70) with y 100, normalised (kind 1:
 * the first four turned 40 degrees about Y, the last four from kind 0's ranges plus 20); then per
 * view (2 with settings flag 2) the drops (0x45D630) and their packets (0x45D640), in a 3000 (kind
 * 0) or 1000 square; clears the sheltered flags 0x45D628. */
void func_002E6E40(int kind)
{
    float *x = (float *)PS2_PTR(0x00413C60), *z = (float *)PS2_PTR(0x00413C70);
    float fx, fz, size, *d;
    int i, n;
    u8 *pk;

    WEATHER = kind;
    fx = (x[kind * 2 + 1] - x[kind * 2]) / 65535.0f;
    fz = (z[kind * 2 + 1] - z[kind * 2]) / 65535.0f;
    for (i = 0; i < 8; i++) {
        d = DIRS + i * 4;
        d[0] = x[WEATHER * 2] + fx * (float)(rand16() % 0xFFFF);
        d[1] = 100.0f;
        d[2] = z[WEATHER * 2] + fz * (float)(rand16() % 0xFFFF);
        d[3] = 0.0f;
        norm3(d, d);
    }
    if (WEATHER == 1) {
        float m[4][4];

        identity(m);
        vu0_rot_y(m, 0.69813174f);
        for (i = 0; i < 4; i++)
            mat_vec(DIRS + i * 4, &m[0][0], DIRS + i * 4);
        for (; i < 8; i++) {
            d = DIRS + i * 4;
            d[0] = 20.0f + (x[0] + fx * (float)(rand16() % 0xFFFF));
            d[1] = 100.0f;
            d[2] = 20.0f + (z[0] + fz * (float)(rand16() % 0xFFFF));
            d[3] = 0.0f;
            norm3(d, d);
        }
    }
    size = WEATHER == 0 ? 3000.0f : 1000.0f;
    n = (SETTINGS & 2) != 0 ? 2 : 1;
    for (i = 0; i < n; i++) {
        DROPS(i) = PS2_ADDR(func_00102DB0(0x10, 0x12C0));
        pk = func_00102DB0(0x10, 0xCC0);
        DROP_PKT(i) = PS2_ADDR(pk);
        func_002E6A70(size, (float *)PS2_PTR(DROPS(i)), pk, WEATHER);
    }
    for (i = 0; i < 2; i++)
        SHELTERED(i) = 0;
}

/* `v` kept within lo .. hi by moving it a whole `span`. */
static float wrap(float v, float lo, float hi, float span)
{
    if (v < lo)
        return v + span;
    if (!(v <= hi))
        return v - span;
    return v;
}

/* 0x002E7570, 0x524 bytes. Moves the drops of each view by `dt`: the view's camera (0x73C480
 * list with settings flag 0x100000, else 0x5B4BC0 + p * 0x240); whether it is sheltered (a ray
 * from its target to as far again, then the map flag 0x100 at the points: func_00190610); the
 * drops' tails fall along their direction, heads and tails kept in the square around the point
 * ahead of the eye, heads 1200 above the ground; a tail 1200 below its start restarts at the head
 * and steps its state (down to -2 while sheltered, else up to / set to its phase). */
void func_002E7570(float dt)
{
    float area = WEATHER == 0 ? 3000.0f : 1000.0f;
    float far[4], mp[2], mid[4], ground, half, xl, xh, zl, zh, top, *eye, *at, *d;
    SkyRay ray;
    u8 *cam;
    int p, i, c, *di;

    for (p = 0; p < 2; p++) {
        if (DROPS(p) == 0)
            continue;
        if ((SETTINGS & 0x100000) != 0)
            cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0073C480) + p * 0x240);
        else
            cam = (u8 *)PS2_PTR(0x005B4BC0 + p * 0x240);
        eye = (float *)(cam + 0x1C0);
        at = (float *)(cam + 0x1D0);
        for (c = 0; c < 4; c++)
            far[c] = at[c] + (at[c] - eye[c]);
        func_00191200(mp, far);
        ray.from = PS2_ADDR(at);
        ray.to = PS2_ADDR(far);
        ray.who = 0;
        ray.radius = 30.0f;
        ray.range = 100.0f;
        func_001F3930((u8 *)&ray);
        if (func_0018C0E0(mp) == 0 || ray.result != 0)
            SHELTERED(p) = func_00190610(at, 0x100) != 0;
        else
            SHELTERED(p) = func_00190610(far, 0x100) != 0 && func_00190610(at, 0x100) != 0;

        d = (float *)PS2_PTR(DROPS(p));
        for (c = 0; c < 4; c++)
            mid[c] = at[c] - eye[c];
        if ((SETTINGS & 0x100000) != 0)
            ground = *(float *)(func_001D7740(p) + 4);
        else
            ground = func_002E5C60(eye);
        mid[1] = 0.0f;
        norm3(mid, mid);
        for (c = 0; c < 4; c++)
            mid[c] = mid[c] * area + eye[c];
        half = 0.5f * area;
        top = ground - 1200.0f;
        xl = mid[0] - half;
        xh = mid[0] + half;
        zl = mid[2] - half;
        zh = mid[2] + half;
        for (i = 0; i < 100; i++, d += 12) {
            float *dir = DIRS + (i & 7) * 4;
            float s = dt * (d[9] * STEP(WEATHER));

            di = (int *)d;
            for (c = 0; c < 4; c++)
                d[4 + c] = d[4 + c] + dir[c] * s;
            d[0] = wrap(d[0], xl, xh, area);
            d[2] = wrap(d[2], zl, zh, area);
            d[4] = wrap(d[4], xl, xh, area);
            d[6] = wrap(d[6], zl, zh, area);
            d[1] = top;
            if (!(d[5] <= 1200.0f + d[8])) {
                for (c = 0; c < 4; c++)
                    d[4 + c] = d[c];
                d[8] = d[5];
                if (SHELTERED(p) != 0) {
                    if (di[11] >= -1)
                        di[11]--;
                } else if ((SETTINGS & 0x100000) != 0) {
                    if (di[11] < di[10])
                        di[11]++;
                } else {
                    di[11] = di[10];
                }
            }
        }
    }
}

/* 0x002E7DA0, 0x21C bytes. Appends view `p`'s drop draws: for each of the kind's 4 (kind 0, table
 * 0x413C80, scale 3000) or 9 (table 0x413D10, scale 1000) tile offsets (kept at 0x45D648), the
 * camera matrices (+0x100, +0xC0) moved by the offset (func_002E7D00), a DMA ref of this frame's
 * drop packet (0x45D640[p] + 0x660 x 0x70000150), a FLUSH and an MSCAL. */
void func_002E7DA0(int p)
{
    float scale, off[4], m[4][4], a[4][4], b[4][4];
    u8 *cam;
    u32 *pk;
    int n, t, c;

    if (WEATHER == 0) {
        *(u32 *)PS2_PTR(0x0045D648) = 0x00413C80;
        scale = 3000.0f;
        n = 4;
    } else {
        n = 9;
        *(u32 *)PS2_PTR(0x0045D648) = 0x00413D10;
        scale = 1000.0f;
    }
    for (t = 0; t < n; t++) {
        float *tile = (float *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D648) + t * 0x10);

        for (c = 0; c < 4; c++)
            off[c] = tile[c] * scale;
        identity(m);
        for (c = 0; c < 4; c++)
            m[3][c] = m[3][c] + off[c];
        cam = VIEW;
        mat_rows(&a[0][0], (float *)(cam + 0xC0), &m[0][0]);
        mat_rows(&b[0][0], (float *)(cam + 0x100), &m[0][0]);
        func_002E7D00((u32 *)&b[0][0], (u32 *)&a[0][0]);
        pk = SP_PKT;
        pk[0] = 0x30000066;                         /* DMA ref, 0x66 quadwords */
        pk[1] = DROP_PKT(p) + SP_FRAME * 0x660;
        pk[2] = 0;
        pk[3] = 0;
        pk[4] = 0x10000000;                         /* DMA cnt, 0 quadwords */
        pk[5] = 0;
        pk[6] = 0x11000000;                         /* FLUSH */
        pk[7] = 0x14000000;                         /* MSCAL 0 */
        SP_PKT_SET(pk + 8);
    }
}
