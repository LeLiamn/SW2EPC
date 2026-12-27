/*
 * duel_views.c - two-player battle sequence helpers: actors gathered in a ring, the opening camera
 * and its turn, the split-screen views, and two pop-up icon sprites of the battle HUD.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_VIEWS_C
#define SW2E_OWN_PROTO_func_0025C3C0
#define SW2E_OWN_PROTO_func_0025C850
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_00257B20(u8 *o);                    /* reads a0 only */
void func_00254610(float f, u8 *unit);        /* reads f12, a0 */
float func_00136C88(float x);                 /* sinf */
float func_00136AB0(float x);                 /* cosf */
float vu0_atan2(float y, float x);            /* VU0 micro subroutine 0x30 */
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* VU0 micro subroutine 0x70 */
#ifdef SW2E_PC
float vu0_sin(float a);                       /* VU0 micro subroutine 0x00 */
#else
/* The VU0 micro subroutine 0x00, as a polynomial: the original's inline code keeps the caller's
 * registers, a call would not. */
static inline float vu0_sin(float a)
{
    float b = a * a;

    return a * (1.0f + b * (-0.16666667f + b * (0.008333333f + b * -0.0001984127f)));
}
#endif
float vu0_cos(float a);                       /* VU0 micro subroutine 0x10 */
float sqrtf(float x);

/* Own functions used before their definition. */
u8 *func_002582D0(u8 *o);

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

#define RAND_SEED (*(u32 *)PS2_PTR(0x7000015C))        /* (scratchpad) the LCG random seed */
#define DMA_AT (*(u32 *)PS2_PTR(0x70000158))           /* (scratchpad) the DMA chain's write cursor */
#define VIEW_MTX ((float *)PS2_PTR(0x70000000))        /* (scratchpad) a 4 x 4 matrix (the view?) */
#define TURN_DONE (*(float *)PS2_PTR(0x0045D528))      /* degrees the opening camera has turned */
#define DRAW_SET (*(u32 *)PS2_PTR(0x0045D4C0))         /* the drawing settings in use (PS2 address) */
#define SHADOW_RGBA ((float *)PS2_PTR(0x00574D90))     /* the shadows' colour (w: alpha) */

/* The duel's actor k (0..3; 0 = none) as a native pointer, or NULL. */
static u8 *duel_actor(u8 *o, u32 k)
{
    u32 a = *(u32 *)(o + 0x38 + k * 4);

    return a != 0 ? (u8 *)PS2_PTR(a) : (u8 *)0;
}

static u32 lcg_percent(void)
{
    RAND_SEED = RAND_SEED * 0x41C64E6D + 0x3039;
    return ((RAND_SEED >> 16) & 0xFFFF) % 100;
}

/* out = v x m (VU0 vmula / vmadda over the four rows) */
static void mat_vec(float *out, float m[4][4], const float *v)
{
    float t[4];
    int j;

    for (j = 0; j < 4; j++)
        t[j] = m[0][j] * v[0] + m[1][j] * v[1] + m[2][j] * v[2] + m[3][j] * v[3];
    for (j = 0; j < 4; j++)
        out[j] = t[j];
}

/* The scratchpad matrix with its translation moved by `off` (x, y, z). */
static void view_moved(float m[4][4], const float *off)
{
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = VIEW_MTX[i * 4 + j];
    for (j = 0; j < 3; j++)
        m[3][j] += off[j];
}

/* The DMA cnt + VIF UNPACK V4-32 (1 quadword to VU1 address 1) of the shadow colour, alpha 255
 * (VU0 vftoi4). */
static void shadow_colour_packet(void)
{
    u32 *p = (u32 *)PS2_PTR(DMA_AT);
    int k;

    p[0] = 0x10000001;                  /* DMA cnt, 1 quadword */
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x6C010001;                  /* VIF UNPACK V4-32, 1 to 1 */
    SHADOW_RGBA[3] = 255.0f;
    for (k = 0; k < 4; k++)
        p[4 + k] = (u32)(int)(SHADOW_RGBA[k] * 16.0f);
    DMA_AT = PS2_ADDR(p + 8);
}

/* 0x00257CD0, 0x37C bytes. Places the duel's actors in a ring: their mean position, then actor k
 * moved 80 units from it at angle k * 360 / n degrees (n = actors present), when the move test
 * (0x001F2EF0) is clear, and turned to face along that angle. As in the original, the second loop
 * runs over the first n slots only. */
void func_00257CD0(u8 *o)
{
    float sum[4], dir[4], to[4], d[4];
    u32 rec[0x10];
    u32 n, k;
    int j;
    float step, a, diff;
    u8 *u;

    for (j = 0; j < 4; j++)
        sum[j] = 0.0f;
    n = 0;
    for (k = 0; k < 4; k++) {
        u = duel_actor(o, k);
        if (u != 0) {
            n++;
            for (j = 0; j < 4; j++)
                sum[j] += *(float *)(u + 0x90 + j * 4);
        }
    }
    if (n == 0)
        return;
    {
        float inv = 1.0f / (float)n;

        for (j = 0; j < 4; j++)
            sum[j] *= inv;
    }
    step = ((360.0f / (float)n) * PI_F) / 180.0f;
    for (k = 0; k < n; k++) {
        u = duel_actor(o, k);
        if (u == 0)
            continue;
        a = step * (float)k;
        dir[0] = func_00136C88(a);
        dir[1] = 0.0f;
        dir[2] = func_00136AB0(a);
        dir[3] = 0.0f;
        for (j = 0; j < 4; j++)
            dir[j] *= 80.0f;
        for (j = 0; j < 4; j++)
            to[j] = sum[j] + dir[j];
        {
            u8 *body = (u8 *)PS2_PTR(*(u32 *)(u + 0x114));

            rec[0] = PS2_ADDR(u + 0x90);
            rec[1] = PS2_ADDR(to);
            rec[2] = PS2_ADDR(u);
            ((float *)rec)[3] = *(float *)(body + 0x88);
            ((float *)rec)[4] = *(float *)(body + 0x84) - 50.0f;
        }
        func_001F2EF0((u8 *)rec);
        if (((u8 *)rec)[0x18] != 0)
            continue;
        for (j = 0; j < 4; j++) {
            d[j] = to[j] - *(float *)(u + 0x90 + j * 4);
            *(float *)(u + 0x90 + j * 4) += d[j];
            *(float *)(u + 0x40 + j * 4) += d[j];
        }
        diff = vu0_atan2(dir[0], dir[2]) - *(float *)(u + 0x54);
        if (diff > PI_F)
            diff -= TWO_PI_F;
        else if (diff < -PI_F)
            diff += TWO_PI_F;
        func_00254610(*(float *)(u + 0x54) + diff, u);
    }
}

/* 0x002582D0, 0x3C bytes. The camera offsets (two vectors: eye, target) for the duel's actor
 * count and its first actor's kind (+0x14E): table 0x0076E940, rows of 0x20 bytes. */
u8 *func_002582D0(u8 *o)
{
    int n = func_00254550((int)PS2_ADDR(o));
    u8 *a = (u8 *)PS2_PTR(*(u32 *)(o + 0x38));

    return (u8 *)PS2_PTR(0x0076E940 + ((n - 3) + a[0x14E] * 2) * 0x20);
}

/* 0x00258310, 0x3D0 bytes. Sets the duel's opening camera: target the actors' mean position,
 * eye 300 units out from it toward one of the player actors (+0x14E below 2, picked at random),
 * turned 90 degrees either way when there are two actors, both at that actor's height - 20, plus
 * the offsets of 0x002582D0; then the camera matrices (0x0017A920) and the turn counter reset. */
void func_00258310(u8 *o, u8 *cam)
{
    float sum[4], d[4], eye[4], tgt[4];
    u32 n = 0, k;
    int j;
    u8 *pick = 0;
    u8 *u;
    u8 *offs;
    float deg, rad, c, s, len, x, z;

    for (j = 0; j < 4; j++)
        sum[j] = 0.0f;
    for (k = 0; k < 4; k++) {
        u = duel_actor(o, k);
        if (u == 0)
            continue;
        for (j = 0; j < 4; j++)
            sum[j] += *(float *)(u + 0x90 + j * 4);
        n++;
        if (u[0x14E] < 2 && (pick == 0 || lcg_percent() < 50))
            pick = u;
    }
    if (n != 0) {
        float inv = 1.0f / (float)n;

        for (j = 0; j < 4; j++)
            sum[j] *= inv;
    }
    /* the unit vector (x, z) from the mean position to the picked actor (no player actor: the
     * original reads address 0x90) */
    if (pick == 0)
        pick = (u8 *)PS2_PTR(0);
    for (j = 0; j < 4; j++)
        d[j] = *(float *)(pick + 0x90 + j * 4) - sum[j];
    d[1] = 0.0f;
    len = 1.0f / SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
    d[0] *= len;
    d[1] *= len;
    d[2] *= len;
    d[3] = 0.0f;

    deg = 0.0f;
    if (n == 2)
        deg = lcg_percent() < 50 ? 90.0f : -90.0f;
    rad = (deg * PI_F) / 180.0f;
    if (rad > PI_F)
        rad -= TWO_PI_F;
    else if (!(rad > -PI_F))
        rad += TWO_PI_F;
    c = vu0_cos(rad);
    s = vu0_sin(rad);
    x = d[0];
    z = d[2];
    d[0] = s * z + c * x;
    d[2] = c * z - s * x;
    for (j = 0; j < 4; j++)
        d[j] *= 300.0f;

    for (j = 0; j < 4; j++)
        tgt[j] = sum[j];
    tgt[1] = *(float *)(pick + 0x94) - 20.0f;
    for (j = 0; j < 4; j++)
        eye[j] = sum[j] + d[j];
    eye[1] = tgt[1];

    offs = func_002582D0(o);
    for (j = 0; j < 4; j++) {
        eye[j] += *(float *)(offs + j * 4);
        tgt[j] += *(float *)(offs + 0x10 + j * 4);
    }
    func_0017A920(cam);
    for (j = 0; j < 4; j++) {
        *(float *)(cam + 0x1D0 + j * 4) = tgt[j];
        *(float *)(cam + 0x1C0 + j * 4) = eye[j];
    }
    *(u32 *)PS2_PTR(0x0045D528) = 0;
}

/* 0x002586E0, 0x238 bytes. Turns the duel's opening camera: while the sequence runs (+8 > 0) with
 * 3 or more actors, the eye (+0x1C0) turns 4 degrees a frame about the Y axis of the scratchpad
 * matrix moved to the target (+0x1D0), slowing down over the last 30 of 360 degrees. The
 * matrix inverse is the original's transpose of the rotation rows plus the turned-back
 * translation (orthonormal rows assumed). */
void func_002586E0(u8 *o, u8 *cam)
{
    float m[4][4], inv[4][4], p[4];
    float step, g;
    int i, j;

    if (!(*(float *)(o + 8) > 0.0f))
        return;
    if ((u32)func_00254550((int)PS2_ADDR(o)) < 3)
        return;
    g = TURN_DONE;
    if (!(g < 360.0f))
        return;
    step = 4.0f;
    if (!(g < 330.0f))
        step = 4.0f * ((360.0f - g) / 30.0f);

    for (j = 0; j < 4; j++)
        p[j] = *(float *)(cam + 0x1C0 + j * 4);

    /* the inverse of the matrix moved to the target */
    view_moved(m, (float *)(cam + 0x1D0));
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            inv[i][j] = m[j][i];
        inv[i][3] = 0.0f;
    }
    for (j = 0; j < 3; j++)
        inv[3][j] = 0.0f - (m[j][0] * m[3][0] + m[j][1] * m[3][1] + m[j][2] * m[3][2]);
    inv[3][3] = m[3][3];

    vu0_rotate(inv, inv, (step * PI_F) / 180.0f);
    mat_vec(p, inv, p);
    view_moved(m, (float *)(cam + 0x1D0));
    mat_vec(p, m, p);
    for (j = 0; j < 4; j++)
        *(float *)(cam + 0x1C0 + j * 4) = p[j];
    TURN_DONE += step;
}

/* 0x00259230, 0x1C4 bytes. Draws a duel view (state +0x24): state 5 by 0x00257B20; states 0-4
 * the frame's three boxes of record +4 (0x60 bytes each, in the file +0x48) at the duel position
 * (+0x90), the drawing set 0x0076ECA0 with the object +0x150, the shadow colour, then the first
 * actor's model drawn with camera 0 (shadow pass 0x0014FCB0 .. 0x001500E0, 0x00147F70,
 * 0x001698D0). */
void func_00259230(int *d)
{
    u8 *o = (u8 *)d;
    int set = *(int *)PS2_PTR(0x0040C618);
    u32 state = *(u32 *)(o + 0x24);
    u8 *a = (u8 *)PS2_PTR(*(u32 *)(o + 0x38));
    float *pos = (float *)(o + 0x90);

    if (state == 5) {
        func_00257B20(o);
    } else if (state < 6) {
        u32 file = *(u32 *)(o + 0x48);
        u8 *box = (u8 *)PS2_PTR(file + *(int *)((u8 *)PS2_PTR(file) + 8) + *(int *)(o + 4) * 0x60);

        func_0020F130();
        func_0020F1D0(0.0f, 0.0f, pos, (float *)box, 0);
        func_0020F1D0(0.03125f, 1.0f, pos, (float *)(box + 0x20), set);
        func_0020F1D0(0.03125f, 1.0f, pos, (float *)(box + 0x40), set);
        func_0020F190();
        DRAW_SET = 0x0076ECA0;
        func_001CAF50(o + 0x150);
        shadow_colour_packet();
        func_0014FCB0((u8 *)PS2_PTR(func_00254080(0)));
        func_0014FE00();
        func_001500E0(100);
        func_00147F70(PS2_PTR(*(u32 *)(a + 0x130)), a[0x14F]);
        func_001698D0(a, 0);
    }
}

/* 0x0025A550, 0x340 bytes. Draws the split-screen duel views (state +0x24; state 5 by
 * 0x00257B20): unless the duel kind (+0) is in its closing step (kinds 2 / 4: step +0x28 is 5 or
 * 6; kind 3: state 5 or 6), the shadow colour, then the top half (0, 0)-(512, 224) and the bottom
 * half (0, 224)-(512, 448) drawn by 0x002576A0, each from one actor's camera and position
 * (+0x90 for camera 0, +0xC0 for camera 1, by the first actor's kind +0x14E), with drawing sets
 * 0x005B4BC0 / 0x005B4E00; when the second actor is not a player (+0x14E 2 or more) both views
 * get 0x001C95C0 last. */
void func_0025A550(int *d)
{
    u8 *o = (u8 *)d;
    u32 a1 = *(u32 *)(o + 0x38);
    u32 a2 = *(u32 *)(o + 0x3C);
    u8 *u1 = (u8 *)PS2_PTR(a1);
    u8 *u2 = (u8 *)PS2_PTR(a2);
    u32 state = *(u32 *)(o + 0x24);
    int skip, cam, pos;
    u32 who;
    float rect[8];

    if (state == 5) {
        func_00257B20(o);
        return;
    }
    if (state >= 6)
        return;
    switch (*(int *)o) {
    case 4:
    case 2:
        skip = *(int *)(o + 0x28) == 5 || *(int *)(o + 0x28) == 6;
        break;
    case 3:
        skip = state == 5 || state == 6;
        break;
    default:
        skip = 0;
        break;
    }
    if (skip)
        return;

    /* top half */
    if (u1[0x14E] == 0) {
        cam = func_00254080(0);
        pos = (int)PS2_ADDR(o + 0x90);
        who = a1;
    } else {
        cam = func_00254080(1);
        pos = (int)PS2_ADDR(o + 0xC0);
        who = a2;
    }
    shadow_colour_packet();
    rect[0] = 0.0f;   rect[1] = 0.0f;
    rect[2] = 512.0f; rect[3] = 0.0f;
    rect[4] = 0.0f;   rect[5] = 224.0f;
    rect[6] = 512.0f; rect[7] = 224.0f;
    DRAW_SET = 0x005B4BC0;
    if (u2[0x14E] < 2)
        func_002576A0((int)who, pos, (int)PS2_ADDR(rect), cam, 0, u1[0x14E] != 0 ? 1 : 0);
    else
        func_002576A0((int)who, pos, (int)PS2_ADDR(rect), cam, 0, 4);

    /* bottom half */
    if (u1[0x14E] == 1) {
        cam = func_00254080(0);
        pos = (int)PS2_ADDR(o + 0x90);
        who = a1;
    } else {
        cam = func_00254080(1);
        pos = (int)PS2_ADDR(o + 0xC0);
        who = a2;
    }
    rect[0] = 0.0f;   rect[1] = 224.0f;
    rect[2] = 512.0f; rect[3] = 224.0f;
    rect[4] = 0.0f;   rect[5] = 448.0f;
    rect[6] = 512.0f; rect[7] = 448.0f;
    if (u2[0x14E] < 2) {
        DRAW_SET = 0x005B4E00;
        func_002576A0((int)who, pos, (int)PS2_ADDR(rect), cam, 1, u1[0x14E] != 1 ? 1 : 0);
    } else {
        DRAW_SET = 0x005B4BC0;
        func_002576A0((int)who, pos, (int)PS2_ADDR(rect), cam, 1, 4);
    }
    if (u2[0x14E] >= 2) {
        DRAW_SET = 0x005B4BC0;
        func_001C95C0(0, 2);
        func_001C95C0(1, 3);
    }
}

/* The GS XYZ2 value of screen point (x, y) for these sprites: y squeezed by 7/12, offset to the
 * GS window (1792, 1936), z 65533 (VU0 vftoi4, z in bits 32-63 >> 4). */
typedef struct {
    float x, y, z, w;
} IconVec;

static inline void icon_xyz(u64 *out, const IconVec *p)
{
    IconVec v = *p;
    IconVec w;
    int iv[3];

    v.y = (1.1666666f * v.y) * 0.5f;
    w = v;
    w.x += 1792.0f;
    w.y += 1936.0f;
    w.z = 65534.0f - w.z;
    iv[0] = (int)(w.x * 16.0f);
    iv[1] = (int)(w.y * 16.0f);
    iv[2] = (int)(w.z * 16.0f) >> 4;
    *out = (u64)(long long)iv[0] | ((u64)(long long)iv[1] << 16) | ((u64)(u32)iv[2] << 32);
}

/* The RGBAQ value: grey 0x80, alpha `alpha`, Q 1.0. */
static u64 icon_rgbaq(int alpha)
{
    return 0x3F80000000808080ULL | ((u64)(long long)alpha << 24);
}

/* 0x0025C3C0, 0x384 bytes. Player p's count icon (record 0x00732570 + p * 0x1C: +0x19 count,
 * +0x1A timer): when n rises above the count, a 150-frame pop of the newest icon (14 pixels per
 * icon from x + 8, y + 8): over the first 50 frames it shrinks from 80 to 16 pixels and fades in,
 * then pulses (sine) and fades out. Writes the sprite's RGBAQ / XYZ2 into the packet at +0xBF0,
 * +0xC00, +0xC10. Returns 1 during the pulse, 0 otherwise (also when n did not rise). */
static int func_0025C3C0(u8 *pkt, int n, int p, int x, int y)
{
    u8 *r = (u8 *)PS2_PTR(0x00732570 + p * 0x1C);
    int ret = 0;
    u32 t;
    float alpha, size;
    IconVec pos;

    if (r[0x1A] == 0) {
        if (!((int)r[0x19] < n)) {
            r[0x19] = (u8)n;
            return 0;
        }
        r[0x19] = (u8)n;
        r[0x1A] = 150;
    }
    pos.z = 1.0f;
    pos.w = 0.0f;
    t = r[0x1A];
    if (t >= 101) {
        float f = (float)(int)(t - 100) / 50.0f;

        alpha = 128.0f * (1.0f - f);
        size = 16.0f * (1.0f + 4.0f * f);
    } else {
        float s = vu0_sin(PI_F * ((float)(int)t / 100.0f));

        alpha = 192.0f * s;
        if (alpha > 128.0f)
            alpha = 128.0f;
        size = 16.0f * (1.0f + 0.5f * s);
        ret = 1;
    }
    pos.x = 8.0f + ((float)x + 14.0f * (float)(int)(r[0x19] - 1)) - 0.5f * size;
    pos.y = (8.0f + (float)y) - 0.5f * size;
    icon_xyz((u64 *)(pkt + 0xC00), &pos);
    pos.x += size;
    pos.y += size;
    icon_xyz((u64 *)(pkt + 0xC10), &pos);
    *(u64 *)(pkt + 0xBF0) = icon_rgbaq((int)alpha);
    if (r[0x1A] > 0)
        r[0x1A]--;
    return ret;
}

/* The same, not inlined (the caller of 0x0025C850 relies on the registers it leaves alone). */
static void icon_put(u64 *out, const IconVec *p)
{
    icon_xyz(out, p);
}

/* 0x0025C850, 0x4F4 bytes. Player p's other icon (timer +0x18 of the record 0x00732570 +
 * p * 0x1C, counting down from 50), drawn as icon n (14 pixels per icon from x + 8, y + 8): the
 * first 25 frames it slides in from 100 pixels to the right, shrinking from 48 to 16 pixels and
 * fading in; the last 25 it grows to 32 pixels and fades out. Writes RGBAQ / XYZ2 at +0xB80,
 * +0xB90, +0xBA0 of the packet (timer 0: the two corners cleared). Returns 1 when idle or in the
 * second half, 0 in the first. */
static int func_0025C850(u8 *pkt, int n, int p, int x, int y)
{
    u8 *r = (u8 *)PS2_PTR(0x00732570 + p * 0x1C);
    int ret = 0;
    int k;
    float px, py, size, e;
    IconVec pos;

    pos.z = 1.0f;
    pos.w = 0.0f;
    px = 8.0f + ((float)x + 14.0f * (float)(n - 1));
    py = 8.0f + (float)y;
    if (r[0x18] == 0) {
        *(u64 *)(pkt + 0xB90) = 0;
        *(u64 *)(pkt + 0xBA0) = 0;
        return 1;
    }
    k = 50 - r[0x18];
    if (k < 25) {
        float f = (float)k / 25.0f;

        e = f * f;
        size = 16.0f * (1.0f + 2.0f * (1.0f - e));
        pos.x = (px + 100.0f * (1.0f - e)) - 0.5f * size;
        pos.y = py - 0.5f * size;
        icon_put((u64 *)(pkt + 0xB90), &pos);
        pos.x += size;
        pos.y += size;
        icon_put((u64 *)(pkt + 0xBA0), &pos);
        *(u64 *)(pkt + 0xB80) = icon_rgbaq((int)(128.0f * e));
    } else if (k < 50) {
        float f = (float)(k - 25) / 25.0f;

        e = f * f;
        size = 16.0f * (1.0f + e);
        pos.x = px - 0.5f * size;
        pos.y = py - 0.5f * size;
        icon_put((u64 *)(pkt + 0xB90), &pos);
        pos.x += size;
        pos.y += size;
        icon_put((u64 *)(pkt + 0xBA0), &pos);
        *(u64 *)(pkt + 0xB80) = icon_rgbaq((int)(128.0f * (1.0f - e)));
        ret = 1;
    }
    if (r[0x18] > 0)
        r[0x18]--;
    return ret;
}

/* ---- the HUD panels ---- */

extern u64 g_0068F0F0[];                 /* TEX0 of the HUD texture sets */
void vu0_sincos(float a, float *s, float *c);   /* VU0 micro subroutine 0x20 */
float vu0_cos(float a);                         /* VU0 micro subroutine 0x10 */


#define P64(o) (*(u64 *)(b + (o)))
#define S16(p, o) (*(short *)((p) + (o)))

/* Per-player settings record (0x669D60 + side * 0x48). */
#define SETTINGS(side) ((u8 *)PS2_PTR(0x00669D60 + (side) * 0x48))

/* A GS XYZ value: x in pixels (12.4 with the 0x7000 offset added here), y already in GS units
 * (16 bits), z 0xFFFD. */
#define XYZ(x, y16) ((u64)(long long)(int)((x) * 16 + 0x7000) | 0xFFFD00000000ULL \
                     | (u64)(u32)(y16) << 16)

/* A screen line converted to GS y (448 of 480 lines, offset 0x7900). */
static int line_y(int y)
{
    return ((0x5AC + y) * 128 / 480) * 448 / 512 * 8 + 0x7900;
}

/* A dial vertex position for step k (12 steps over a quarter turn), 12.4 fixed point, z 65533. */
static u64 dial_pos(int k)
{
    float a = ((float)k * 1.5707964f) / 12.0f;
    float s, c;
    int x, y, z;

    if (a < -3.1415927f)
        a = -3.1415927f;
    if (a > 3.1415927f)
        a = 3.1415927f;
    vu0_sincos(a, &s, &c);
    x = (int)(((48.0f - s * 32.0f) + 1792.0f) * 16.0f);
    y = (int)(((c * 30.0f + 337.0f) * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
    z = (int)(65533.0f * 16.0f) >> 4;
    return (u64)(u32)z << 32 | (u32)x | (u64)(long long)y << 16;
}

/* 0x0025EE30, 0x1148 bytes. Updates the panel packets `b` of the officer record `o` (1-player
 * HUD): mount life bar (from the record at o+0xC), musou gauge blocks, musou bar, life bar with its
 * colour (red under 1/4, yellow under 1/2), the experience dial (filled by experience / the
 * experience needed for the next level), the flashing frame and the musou stock icons. */
void func_0025EE30(u8 *b, u8 *o)
{
    u32 flags = *(u32 *)(o + 0xB8);
    int side = 0;                       /* the original leaves it unset when neither bit is set */
    u8 *st, *set;
    u32 officer, exp, need;
    int mount_w = 0, mount_v = 0;
    int unit, blocks, block_w;
    float max_life, f;
    int x80, x82, x84, x86, x88;
    int red, yellow, lim;
    int i, j, k, count, alpha, stock, full, empty;
    int stocks_ok, gauge_ok, x;

    if (flags & 4)
        side = 0;
    else if (flags & 8)
        side = 1;
    st = (u8 *)PS2_PTR(0x00732570 + side * 0x1C);
    set = SETTINGS(side);
    officer = *(u32 *)(set + 0x88);

    if (*(u32 *)(o + 0xC) != 0) {
        u8 *m = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
        float mmax = (float)S16(m, 0x80);
        float r = mmax / 460.0f;

        mount_w = (int)(250.0f * r);
        mount_v = (int)(250.0f * (r * ((float)S16(m, 0x82) / mmax)));
    }

    unit = S16(set, 0xC4);
    blocks = S16(o, 0x86) / unit;
    max_life = (float)S16(o, 0x80);
    block_w = (int)(250.0f * ((float)unit / 460.0f));
    {
        float r82 = (float)S16(o, 0x82) / max_life;
        float m86 = (float)S16(o, 0x86);
        float r88 = (float)S16(o, 0x88) / m86;
        float w86 = m86 / 460.0f;
        float w80 = max_life / 460.0f;
        float l80 = 250.0f * w80;

        x82 = (int)(250.0f * (w80 * r82));
        x80 = (int)l80;
        x84 = (int)((l80 * (float)S16(o, 0x84)) / max_life);
        x86 = (int)(250.0f * w86);
        x88 = (int)(250.0f * (w86 * r88));
    }

    /* mount life bar */
    if (mount_w > 0) {
        P64(0x5D0) = 0xFFFD84D873F0ULL;
        P64(0x5E0) = 0xFFFD85487570ULL;
        P64(0x620) = 0xFFFD84D87570ULL;
        P64(0x630) = XYZ(mount_w + 0x57, 0x8548);
        P64(0x670) = XYZ(mount_w + 0x57, 0x84D8);
        P64(0x680) = XYZ(mount_w + 0x77, 0x8548);
        P64(0x300) = 0xFFFD84F07570ULL;
        P64(0x310) = XYZ(mount_w + 0x5B, 0x8518);
        P64(0x440) = 0xFFFD84F07570ULL;
        P64(0x450) = XYZ(mount_v + 0x57, 0x8518);
        P64(0x430) = 0x3F8000008008386BULL;
    } else {
        P64(0x5D0) = 0;
        P64(0x5E0) = 0;
        P64(0x620) = 0;
        P64(0x630) = 0;
        P64(0x670) = 0;
        P64(0x680) = 0;
        P64(0x300) = 0;
        P64(0x310) = 0;
        P64(0x440) = 0;
        P64(0x450) = 0;
    }

    /* musou gauge block separators */
    for (i = 0; i < 2; i++) {
        u32 q = 0x500 + i * 0x50;

        if (i < blocks) {
            int w = (i + 1) * block_w;

            P64(q + 0x30) = XYZ(w + 0x53, 0x85C8);
            P64(q + 0x40) = XYZ(w + 0x5B, 0x8620);
        } else {
            P64(q + 0x30) = 0;
            P64(q + 0x40) = 0;
        }
    }

    /* musou bar */
    P64(0x720) = XYZ(x86 + 0x57, 0x8640);
    P64(0x760) = XYZ(x86 + 0x57, 0x85B0);
    P64(0x770) = XYZ(x86 + 0x77, 0x8640);
    P64(0x3B0) = XYZ(x86 + 0x5B, 0x8620);
    P64(0x4F0) = XYZ(x88 + 0x57, 0x8620);
    func_0025C160(b + 0x4B0, S16(o, 0x88) / S16(set, 0xC4));

    /* life bar */
    P64(0x810) = XYZ(x80 + 0x57, 0x85B0);
    P64(0x850) = XYZ(x80 + 0x57, 0x8540);
    P64(0x860) = XYZ(x80 + 0x77, 0x85B0);
    P64(0x360) = XYZ(x80 + 0x5B, 0x85A0);
    P64(0x4A0) = XYZ(x82 + 0x57, 0x8598);
    P64(0x400) = XYZ(x84 + 0x57, 0x8598);

    /* life colour: red under a quarter (at most 50), yellow under a half (at most 100) */
    red = 0;
    yellow = 0;
    lim = S16(o, 0x80) / 4 < 50 ? S16(o, 0x80) / 4 : 50;
    if (S16(o, 0x82) < lim) {
        red = 1;
        P64(0x3E0) = 0x3F80000078272560ULL;
    } else {
        lim = S16(o, 0x80) / 2 < 100 ? S16(o, 0x80) / 2 : 100;
        if (S16(o, 0x82) < lim) {
            yellow = 1;
            P64(0x3E0) = 0x3F800000781E5069ULL;
        } else {
            P64(0x3E0) = 0x3F80000078404F26ULL;
        }
    }
    func_0025BE80(b + 0x460, red, yellow, S16(o, 0x82) == S16(o, 0x80));

    /* experience dial: experience over the experience needed for the next level (table of
     * experience per level at 0x428348) */
    exp = *(u32 *)(set + 0x98);
    if ((u8)func_002F41E0(officer) < 0x13) {
        u32 lv = (u8)func_002F41E0(officer);

        if (lv < 0x13)
            need = *(u32 *)PS2_PTR(0x00428348 + ((lv + 1) & 0xFF) * 4)
                   - *(u32 *)PS2_PTR(0x00428348 + lv * 4);
        else
            need = 100000;
    } else {
        need = (*(u32 *)PS2_PTR(0x00428394) - *(u32 *)PS2_PTR(0x00428390)) >> 1;
    }
    count = (int)(((float)exp / (float)need) * 12.0f);
    k = 0;
    for (i = 0; i < 3; i++) {
        u32 q = 0x9B0 + i * 0x90;

        for (j = 0; j < 5; j++) {
            P64(q + 0x40 + j * 0x10) = dial_pos(k < count ? k : count);
            if (j < 4)
                k++;
        }
    }

    /* frame flash: grows while one of the 4 flags is set, shrinks otherwise */
    empty = 1;
    for (i = 0; i < 4; i++) {
        if (st[0x14 + i] != 0)
            empty = 0;
    }
    if (empty) {
        *(int *)st = *(int *)st < 2 ? 0 : *(int *)st - 1;
        alpha = 0;
    } else {
        int c = *(int *)st + 1;

        if (c > 20)
            c = 20;
        *(int *)st = c;
        alpha = (c << 7) / 10;
        if (alpha > 0x80)
            alpha = 0x80;
    }
    f = vu0_cos(((float)*(int *)st * 1.5707964f) / 20.0f) * 16.0f;
    func_0025AD70(side, b, (int)-f, (int)f, alpha);

    /* musou stock icons */
    x = 0x44;
    stock = S16(o, 0x88) / S16(set, 0xC4);
    stocks_ok = func_0025C850(b, blocks, side, 0x44, 0x16B);
    gauge_ok = func_0025C3C0(b, stock, side, 0x44, 0x16B);
    for (i = 0; i < blocks; i++) {
        u8 *e = b + 0x8C0 + i * 0x50;

        if (stocks_ok == 0 && i == blocks - 1)
            continue;
        full = 0;
        if (gauge_ok == 0 && stock == i + 1)
            full = 1;
        else if (i + 1 < stock)
            full = 1;
        if (full) {
            *(u64 *)(e + 0x18) = func_00106C90(g_0068F0F0[0], 0x3F40);
            func_0025C750(e);
        } else {
            *(u64 *)(e + 0x18) = func_00106C90(g_0068F0F0[0], 0x3F41);
            *(u64 *)(e + 0x20) = 0x3F80000080808080ULL;
        }
        *(u64 *)(e + 0x30) = XYZ(x, line_y(0x16B));
        *(u64 *)(e + 0x40) = XYZ(x + 0x10, line_y(0x16B) + 0x12 * 8);
        x += 0xE;
    }
}

/* A HUD panel sprite: colour and two corners. */
typedef struct {
    u8 pad0[0x18];
    u64 tex0;                   /* +0x18 */
    u64 rgbaq;                  /* +0x20 */
    u64 pad1;
    u64 xyz0;                   /* +0x30 */
    u64 pad2;
    u64 xyz1;                   /* +0x40 */
    u64 pad3;
} HudSprite;

/* The part of an officer's battle record the gauges show (+0x80). */
typedef struct {
    short life_max;
    short life;
    short life_old;
    short gauge_max;
    short gauge;
} HudStats;

typedef struct {
    u8 pad0[0xC4];
    short gauge_unit;           /* +0xC4 */
} HudSettings;

extern u8 g_00669D60[];

/* A screen line (640 x 480) as a line of the 448-line display, and the GS XYZ value of (x, y). */
#define HUD_LINE(y) ((y) * 640 / 480 * 448 / 512)
#define HUD_XYZ(x, y) ((u64)(long long)((x) * 16 + 0x7000) | (u64)(long long)((y) * 8 + 0x7900) << 16 \
                       | (u64)0xFFFD << 32)
#define HUD_SPR(o) ((HudSprite *)(pkt + (o)))

/* 1 if the officer rides. */
static inline u8 hud_has_mount(u8 *o)
{
    return *(u32 *)(o + 0xC) != 0 ? 1 : 0;
}

#define HUD_RGBAQ(c) ((u64)(c) | (u64)0x3F800000 << 32)

/* 0x00261470, 0xCB8 bytes, matching. The same for the 2-player layout (the second player's panel
 * is 0xC0 lines lower): the packets `pkt` of the officer record `o`. */
void func_00261470(u8 *pkt, u8 *o)
{
    int sep_x;
    int sep;
    HudStats *st;
    short *unit;
    HudSprite *s;
    HudSprite *s2;
    HudSprite *gauge;
    int blocks;
    int block_w;
    float w86;
    int icon_x;
    int x;
    int full;
    int n;
    int low;
    int mount_v;
    int mount_w;
    int x80;
    int stocks_ok;
    int red;
    int side;
    int stock;
    int top;
    int x84;
    int x86;
    int x88;
    int x82;
    int x0;
    int yellow;
    int y;
    float w80;
    float max;
    float old;
    float r82;
    float r88;
    float l80;
    float m86;

    if (*(u32 *)(o + 0xB8) & 4)
        side = 0;
    else if (*(u32 *)(o + 0xB8) & 8)
        side = 1;
#ifdef SW2E_PC
    else
        side = 0;               /* the original leaves it unset */
#endif
    top = side == 0 ? 0 : 0xC0;
    if (hud_has_mount(o)) {
        u8 *m = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
        float mmax = (float)*(short *)(m + 0x80);
        float r = mmax / 460.0f;

        mount_w = (int)(250.0f * r);
        mount_v = (int)(250.0f * (r * ((float)*(short *)(m + 0x82) / mmax)));
    } else {
        mount_w = 0;
        mount_v = 0;
    }
    st = (HudStats *)(o + 0x80);
    old = (float)st->life_old;
    unit = &((HudSettings *)(g_00669D60 + side * 0x48))->gauge_unit;
    blocks = st->gauge_max / *unit;
    max = (float)st->life_max;
    r82 = (float)st->life / max;
    w80 = max / 460.0f;
    l80 = 250.0f * w80;
    x80 = (int)l80;
    x84 = (int)(l80 * old / max);
    x82 = (int)(250.0f * (w80 * r82));
    block_w = (int)(250.0f * ((float)*unit / 460.0f));
    m86 = (float)st->gauge_max;
    r88 = (float)st->gauge / m86;
    w86 = m86 / 460.0f;
    x = (int)(250.0f * w86);
    x88 = (int)(250.0f * (w86 * r88));

    x0 = 0x10;

    /* the mount's life bar */
    if (mount_w > 0) {
        s = HUD_SPR(0x5A0);
        y = HUD_LINE(top + 0x86);
        s->xyz0 = HUD_XYZ(-8, y);
        s->xyz1 = HUD_XYZ(0x10, y + 14);
        s2 = HUD_SPR(0x5F0);
        s2->xyz0 = HUD_XYZ(0x10, y);
        n = mount_w + x0;
        s2->xyz1 = HUD_XYZ(n, y + 14);
        s = HUD_SPR(0x640);
        s->xyz0 = HUD_XYZ(n, y);
        s->xyz1 = HUD_XYZ(n + 0x20, y + 14);
        s = HUD_SPR(0x2D0);
        y = HUD_LINE(top + 0x88);
        s->xyz0 = HUD_XYZ(0x10, y);
        s->xyz1 = HUD_XYZ(mount_w + 0x14, y + 5);
        s = HUD_SPR(0x410);
        s->xyz0 = HUD_XYZ(0x10, y);
        s->xyz1 = HUD_XYZ(mount_v + 0x10, y + 4);
        s->rgbaq = HUD_RGBAQ(0x8008386B);
    } else {
        HUD_SPR(0x5A0)->xyz0 = 0;
        HUD_SPR(0x5A0)->xyz1 = 0;
        HUD_SPR(0x5F0)->xyz0 = 0;
        HUD_SPR(0x5F0)->xyz1 = 0;
        HUD_SPR(0x640)->xyz0 = 0;
        HUD_SPR(0x640)->xyz1 = 0;
        HUD_SPR(0x2D0)->xyz0 = 0;
        HUD_SPR(0x2D0)->xyz1 = 0;
        HUD_SPR(0x410)->xyz0 = 0;
        HUD_SPR(0x410)->xyz1 = 0;
    }

    /* the separators of the musou gauge's blocks */
    for (sep = 0; sep < 2; sep++) {
        s = (HudSprite *)(pkt + sep * 0x50 + 0x500);
        if (blocks <= sep) {
            s->xyz0 = 0;
            s->xyz1 = 0;
        } else {
            sep_x = sep * block_w + block_w + 12;
            s->xyz0 = HUD_XYZ(sep_x, HUD_LINE(top + 0x9F));
            s->xyz1 = HUD_XYZ(sep_x + 8, HUD_LINE(top + 0x9F) + 11);
        }
    }

    /* the musou gauge */
    x86 = x + x0;
    s = HUD_SPR(0x6E0);
    s->xyz1 = HUD_XYZ(x86, HUD_LINE(top + 0xA8));
    s = HUD_SPR(0x730);
    y = HUD_LINE(top + 0x9D);
    s->xyz0 = HUD_XYZ(x86, y);
    s->xyz1 = HUD_XYZ(x86 + 0x20, y + 14);
    s = HUD_SPR(0x370);
    s->xyz1 = HUD_XYZ(x86 + 4, HUD_LINE(top + 0xA7));
    x = x88 + x0;
    s = HUD_SPR(0x4B0);
    s->xyz1 = HUD_XYZ(x, HUD_LINE(top + 0xA6));
    func_0025C160((u8 *)s, st->gauge / *unit);

    /* the life bar */
    x = x80 + x0;
    s = HUD_SPR(0x7E0);
    s->xyz0 = HUD_XYZ(x, HUD_LINE(top + 0x9D));
    s2 = HUD_SPR(0x820);
    y = HUD_LINE(top + 0x91);
    s2->xyz0 = HUD_XYZ(x, y);
    s2->xyz1 = HUD_XYZ(x + 0x20, y + 14);
    s = HUD_SPR(0x320);
    s->xyz1 = HUD_XYZ(x + 4, HUD_LINE(top + 0x9B));
    x = x82 + x0;
    gauge = HUD_SPR(0x460);
    gauge->xyz1 = HUD_XYZ(x, HUD_LINE(top + 0x9A));
    x = x84 + x0;
    s = HUD_SPR(0x3C0);
    s->xyz1 = HUD_XYZ(x, HUD_LINE(top + 0x9A));

    /* its colour: red under a quarter (at most 50), yellow under a half (at most 100) */
    red = 0;
    yellow = 0;
    low = st->life < (st->life_max / 4 < 50 ? st->life_max / 4 : 50);
    if (low) {
        s->rgbaq = HUD_RGBAQ(0x78272560);
        red = 1;
    } else {
        low = st->life < (st->life_max / 2 < 100 ? st->life_max / 2 : 100);
        if (low) {
            s->rgbaq = HUD_RGBAQ(0x781E5069);
            yellow = 1;
        } else {
            s->rgbaq = HUD_RGBAQ(0x78404F26);
        }
    }
    full = 0;
    if (st->life == st->life_max)
        full = 1;
    func_0025BE80((u8 *)gauge, red, yellow, full);
    if (mount_w > 0)
        func_0025B880(side, pkt, 0, top - 12);
    else
        func_0025B880(side, pkt, 0, top);

    /* the musou stocks */
    icon_x = 12;
    y = top + 0xA7;
    stock = st->gauge / *unit;
    stocks_ok = func_0025C850(pkt, blocks, side, icon_x, y);
    x = func_0025C3C0(pkt, stock, side, icon_x, y);
    for (n = 0; n < blocks; n++) {
        s2 = (HudSprite *)(pkt + n * 0x50 + 0x8C0);
        if (stocks_ok != 0 || blocks - 1 != n) {
            if (x == 0 && n < stock) {
                s2->tex0 = func_00106C90(g_0068F0F0[0], 0x3F40);
                func_0025C750((u8 *)s2);
            } else {
                s2->tex0 = func_00106C90(g_0068F0F0[0], 0x3F41);
                s2->rgbaq = HUD_RGBAQ(0x80808080);
            }
            s2->xyz0 = HUD_XYZ(icon_x, HUD_LINE(y));
            s2->xyz1 = HUD_XYZ(icon_x + 16, HUD_LINE(y) + 18);
            icon_x += 14;
        }
    }
}
