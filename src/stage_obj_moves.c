/*
 * stage_obj_moves.c - map object handlers between 0x002BD860 and 0x002C107C: turning and sliding
 * gates (draw handlers of table 0x00412490, their sounds), bridges and lifts, and the objects
 * that drop out of broken map objects (records of 0xC60 bytes at 0x00796040: +4 state, +5 kind,
 * +8 the ball handle, +0xC delay, +0x10 list link, +0x18 sound, +0x20 the falling body, parts
 * from +0x60, 0x60 bytes each: matrix, velocity +0x40, spin +0x50).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_STAGE_OBJ_MOVES_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not in sw2e_protos.h (arguments as the machine code reads them). */
void func_001FF310(float m[4][4], u8 *n);                 /* stage_nodes.c: a node's matrix */
void func_002BBDB0(float f, u8 *o, float *m);             /* draws o with its matrix times m */
void func_002BAE40(float dt, u8 *body);                   /* steps a falling body */
int func_002BAF90(float dt, u8 *body, float *contact);    /* its collision; 1 on a hit */
void func_002BB490(u8 *body, u8 *o);                      /* o's matrix from the body */
void func_002BBA20(float *m, float *src, float *rot);     /* turns a matrix by a rotation vector */
float sqrtf(float x);
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* VU0 micro subroutine 0x70 */

/* This file's functions used before their definition. */
int func_002C0010(u8 *a);
int func_002C0400(u8 *a);
void func_002C0750(u8 *a);
void func_002C0980(u8 *a, float *hit, float *push);
void func_002C0C80(u8 *a);

/* The matrix of rotation `rot` (VU0 micro subroutine 0x40) into m. */
#ifdef SW2E_PC
#include "sw2e_pc.h"
#define ROT_MATRIX(m, rot) sw2e_vu0_rotation((float *)(m), (const float *)(rot))
#else
#define ROT_MATRIX(m, rot)                                              \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "vcallms 0x40\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot) : "$9", "memory")
#endif

#define SPAD_M ((float (*)[4])PS2_PTR(0x70000000))       /* (scratchpad) the base matrix */
#define SPAD_ZERO ((float *)PS2_PTR(0x700000C0))         /* (scratchpad) the zero vector */
#define F32(a) (*(float *)PS2_PTR(a))
#define OBJ(a) ((u8 *)PS2_PTR(*(u32 *)(a)))               /* an action record's object */
#define PLAYER_ON(i) ((*(signed char *)PS2_PTR(0x005B4DF0 + (i) * 0x240) & 1) != 0)
#define UNIT_POS(i) ((float *)PS2_PTR(0x00574E20 + (i) * 0x630))
extern u8 g_00796040[], g_007991C0[];
extern int g_0045D5CC, g_0045D5D0, g_0045D5D4;          /* (small data) */
#define HID_REC(k) (g_00796040 + (k) * 0xC60)
#define HID_KIND(k) (g_007991C0 + (k) * 0x60)
#define HID_HEAD (*(u32 *)&g_0045D5CC)                   /* (small data) the placed list */
#define HID_COUNT g_0045D5D0
#define HID_FREE (*(u32 *)&g_0045D5D4)
/* A bridge's full swing time (0x007993C4 / 0x007993CC + 0x007993C4 / 0x007993C8). */
#define CYCLE (g_007993C4[0] / g_007993CC[0] + g_007993C4[0] / g_007993C8[0])
#define SND_POS g_00441EE0
extern float g_007993C4[], g_007993C8[], g_007993CC[], g_007993D4[], g_007993D8[];   /* bridge times */
extern float g_00441EE0[];                                 /* the bridge sound's position */

/* The frame's time step. */
static float frame_step(void)
{
    return func_0027F2B0();
}

static float abs_f(float x)
{
    return x < 0.0f ? -x : x;
}

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* out.xyz = v / |v|, out.w = 0. */
static void normalize3(float *out, const float *v)
{
    float q = 1.0f / SW2E_NZ(sqrtf(dot3(v, v)));
    float x = v[0] * q, y = v[1] * q, z = v[2] * q;

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = 0.0f;
}

/* The distance from a to b. */
static float dist3(const float *a, const float *b)
{
    float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* The distance from a to b on the ground (x, z). */
static float dist_xz(const float *a, const float *b)
{
    float dx = b[0] - a[0], dz = b[2] - a[2];

    return sqrtf(dx * dx + dz * dz);
}

/* out = a x b (rows times matrix, as the VU0 loops do); out may be a or b. */
static void mat_mul(float out[4][4], float a[4][4], float b[4][4])
{
    float t[4][4];
    int i, c;

    for (i = 0; i < 4; i++)
        for (c = 0; c < 4; c++)
            t[i][c] = a[i][0] * b[0][c] + a[i][1] * b[1][c] + a[i][2] * b[2][c] + a[i][3] * b[3][c];
    for (i = 0; i < 4; i++)
        for (c = 0; c < 4; c++)
            out[i][c] = t[i][c];
}

/* Copies a 4 x 4 matrix. */
static void copy_m(float d[4][4], float s[4][4])
{
    int i, c;

    for (i = 0; i < 4; i++)
        for (c = 0; c < 4; c++)
            d[i][c] = s[i][c];
}

/* Whether an action argument opens (2 or 0) rather than closes (3 or 1). */
static int opens(u32 c)
{
    c &= 0xFF;
    if (c == 3 || c == 1)
        return 0;
    return c == 2 || c == 0;
}

/* 0x002BD860, 0x3D8 bytes. Map object draw handler (table 0x00412490 slot 4): a two-leaf gate.
 * Each of the first two parts of object `o`'s kind is turned about Y by the opening (the
 * action's time times the speed of record 0x007994E0, at most its +4 width; the closing way
 * counts down) times the leaf's direction (0x00441ED0), placed by its node matrix and the
 * object's matrix, lowered by the opening share of its stage unit's height (0x00207DC0 +0x18 -
 * +8), and drawn with strength `f`. Then the object's effects get state 1 (bit 0x20) or 2. */
void func_002BD860(float f, u8 *o)
{
    u8 *r = (u8 *)func_0027E660(o);
    u8 *d = (u8 *)PS2_PTR(0x007994E0 + func_0027F120(func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF)[0] * 0x20);
    u8 *b, *m, *u;
    u32 ids[2];
    u32 n, j;
    float dist, ratio, t[4][4], mm[4][4];

    /* the original clears these 8 bytes, fills them below and never reads them */
    for (j = 0; j < 8; j++)
        ((u8 *)ids)[j] = 0;
    if (r == 0) {
        ratio = 1.0f;
        dist = *(float *)(d + 4);
    } else {
        int fwd = opens(r[9]);
        float v = *(float *)(r + 4) * *(float *)(d + 8 + !fwd * 4);

        if (fwd) {
            dist = v < *(float *)(d + 4) ? v : *(float *)(d + 4);
        } else {
            dist = *(float *)(d + 4) - v;
            if (dist < 0.0f)
                dist = 0.0f;
        }
        ratio = dist / *(float *)(d + 4);
    }
    b = func_001FF140(*(u16 *)(o + 0x54));
    n = *(u16 *)(b + 4);
    m = b + 0x30;
    for (j = 0; j < n && j < 2; j++) {
        ids[j] = *(u16 *)m;
        m = func_001FF230(m);
    }
    m = b + 0x30;
    for (j = 0; j < n && j < 2; j++) {
        u = func_00207DC0(*(u16 *)m);
        vu0_rotate(t, SPAD_M, dist * ((float *)PS2_PTR(0x00441ED0))[j]);
        func_001FF310(mm, m);
        mat_mul(mm, t, mm);
        if (u != 0)
            mm[3][2] = (mm[3][2] + 0.0f) - ratio * (*(float *)(u + 0x18) - *(float *)(u + 8));
        mat_mul(mm, mm, (float (*)[4])o);
        func_001FD4B0(f, PS2_ADDR(o), *(u16 *)m, PS2_ADDR(mm));
        m = func_001FF230(m);
    }
    if ((o[0x69] & 0x10) == 0 && o[0x5A] < 0xFF) {
        int s = o[0x5A], how = (o[0x69] & 0x20) != 0 ? 1 : 2;

        for (j = 0; j < *(u16 *)(b + 2); j++)
            func_002AEE90(f, s + j, how);
    }
}

/* 0x002BE4F0, 0x12C bytes. Map object kind 3 step (table 0x0043FE40 +0x18): the action's sound
 * (slot a[11]) plays while a player's unit is within 5000 of it, else stops. 0. */
int func_002BE4F0(u8 *a)
{
    u8 *q = func_002BBF40(a[0xB]);
    int i;

    for (i = 0; i < 2; i++) {
        if (PLAYER_ON(i) && dist3(UNIT_POS(i), (float *)(q + 0x10)) < 5000.0f)
            break;
    }
    if (i == 2)
        func_002BE350(a);
    else
        func_002BE2C0(a, SND_POS);
    return 0;
}

/* 0x002BE620, 0x35C bytes. Map object kind 3 apply (table 0x0043FE40 +0x1C): sets object `o`'s
 * effects to `how`; when its kind has a sound (0x001FF100 field 8: 1-0x2F -> +0x6FF, 0x30-0x77
 * -> +0x1D0, 0x78-0x83 -> +0x588), opening takes an action record and a sound slot if there is
 * none, then the sound source moves to the mean position of the open objects sharing it (closing
 * takes `o` back out of the mean). 1. */
int func_002BE620(u8 *o, u32 how)
{
    u16 id = *(u16 *)(o + 0x54);
    u32 s = func_001FF100(id, 8) & 0xFF;
    int snd, k, i;
    u8 *r, *q;
    float *pos, *opos = (float *)(o + 0x30);

    if (s == 0)
        snd = 0xFF;
    else if (s < 0x30)
        snd = s + 0x6FF;
    else if (s < 0x78)
        snd = s + 0x1D0;
    else if (s < 0x84)
        snd = s + 0x588;
    else
        snd = 0xFF;
    func_002C3560(o, how);
    if (snd == 0xFF)
        return 1;
    func_001FF140(id);
    k = func_001FF100(id, 10) & 0xFF;
    r = (u8 *)func_0027E5F0(k);
    if (r == 0 && opens(how)) {
        r = (u8 *)func_0027E8C0(k, (u8)how);
        if (r != 0) {
            u32 slot = func_002BBEB0() & 0xFF;

            if (slot == 0xFF) {
                func_0027E610(k);
                r = 0;
            } else {
                q = func_002BBF40(slot);
                r[10] = 0;
                r[11] = (u8)slot;
                *(int *)(q + 4) = 0x107;
            }
        }
    }
    if (r == 0)
        return 1;
    q = func_002BBF40(r[0xB]);
    pos = (float *)(q + 0x10);
    if (opens(how)) {
        *(short *)(q + 8) = (short)snd;
        if ((o[0x69] & 8) == 0) {
            u32 c;
            float w;

            r[10]++;
            c = r[10];
            w = (float)(int)(c - 1);
            for (i = 0; i < 4; i++)
                pos[i] = (pos[i] * w + opos[i]) * (1.0f / (float)c);
        }
    } else if ((o[0x69] & 8) != 0) {
        u32 c;

        r[10]--;
        c = r[10];
        if (c != 0) {
            float w = (float)(int)(c + 1);

            for (i = 0; i < 4; i++)
                pos[i] = (pos[i] * w - opos[i]) * (1.0f / (float)c);
        }
    }
    return 1;
}

/* 0x002BE980, 0x158 bytes. Map object draw handler (table 0x00412490 slot 8): a lift. Object `o`
 * is drawn (0x002BBDB0, strength `f`) raised by y: from record 0x00799410 (+4 the travel, +8 the
 * up speed, +0xC the down speed) and the action's time; open without an action: the full travel;
 * closed without one: 0 (and o[0x68] cleared). */
void func_002BE980(float f, u8 *o)
{
    int open = o[0x69] & 8;
    u32 k = func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF;
    u8 *r = (u8 *)func_0027E5F0(k);
    u8 *d = (u8 *)PS2_PTR(0x00799410 + func_0027F120(k)[0] * 0x10);
    float lim = *(float *)(d + 4), y, m[4][4];
    int i;

    if (r == 0) {
        if (open) {
            y = lim;
        } else {
            o[0x68] = 0;
            y = 0.0f;
        }
    } else if (open) {
        y = *(float *)(r + 4) * *(float *)(d + 8);
        if (!(abs_f(y) <= abs_f(lim)))
            y = lim;
    } else {
        float v = *(float *)(r + 4) * *(float *)(d + 0xC);

        y = abs_f(v) <= abs_f(lim) ? v + lim : 0.0f;
    }
    copy_m(m, SPAD_M);
    for (i = 0; i < 3; i++)
        m[3][i] = SPAD_M[3][i] + (i == 1 ? y : 0.0f);
    func_002BBDB0(f, o, &m[0][0]);
}

/* 0x002BF050, 0x1DC bytes. Map object draw handler (table 0x00412490 slot 10): a drawbridge.
 * Object `o` is turned about the pivot 0x007993A0 by the angles 0x007993B0 times a: 0x007993D4
 * without an action, else from the action's time (opening: 0x002BF000 of it; closing: below 0
 * 0x002BF000 of time + the swing time, else time * 0x007993D8), then drawn (0x002BBDB0). */
void func_002BF050(float f, u8 *o)
{
    u8 *r = (u8 *)func_0027E660(o);
    float a, off[4], rot[4], R[4][4], T[4][4];
    float *pivot = (float *)PS2_PTR(0x007993A0), *axis = (float *)PS2_PTR(0x007993B0);
    int i;

    if (r == 0) {
        a = g_007993D4[0];
    } else if ((OBJ(r)[0x69] & 8) != 0) {
        float t = *(float *)(r + 4);

        if (t < 0.0f)
            a = func_002BF000(CYCLE + t);
        else
            a = t * g_007993D8[0];
    } else {
        a = func_002BF000(*(float *)(r + 4));
    }
    for (i = 0; i < 4; i++) {
        off[i] = pivot[i] * -1.0f;
        rot[i] = axis[i] * a;
    }
    ROT_MATRIX(R, rot);
    copy_m(T, SPAD_M);
    for (i = 0; i < 3; i++)
        T[3][i] = SPAD_M[3][i] + off[i];
    mat_mul(T, T, R);
    for (i = 0; i < 3; i++)
        T[3][i] += pivot[i];
    func_002BBDB0(f, o, &T[0][0]);
}

/* 0x002BC030, 0xD4 bytes. Whether a player (flag bit 0 of 0x005B4DF0 + i * 0x240) stands
 * within `r` of `pos` (their units at 0x00574DE0, 0x630 bytes, position +0x40). */
static int func_002BC030(float r, float *pos)
{
    int i;

    for (i = 0; i < 2; i++) {
        if ((*((u8 *)PS2_PTR(0x005B4DF0) + i * 0x240) & 1) != 0) {
            float *p = (float *)((u8 *)PS2_PTR(0x00574E20) + i * 0x630);
            float x = p[0] - pos[0], y = p[1] - pos[1], z = p[2] - pos[2];

            if (sqrtf(x * x + y * y + z * z) <= r)
                break;
        }
    }
    return i != 2;
}

/* 0x002BC110, 0x198 bytes. Plays stage unit u's sound `f` (low 6 bits added to its kind's base
 * sound, info byte 8; bit 6 keeps it in an effect slot; only with bit 7) when a player is within
 * 5000. The effect slot taken, or 0xFF. */
u32 func_002BC110(u8 *u, u32 f)
{
    u32 slot = 0xFF, c, id, h;
    float *pos = (float *)(u + 0x40);

    f &= 0xFF;
    if ((f & 0x80) == 0 || func_002BC030(5000.0f, pos) == 0)
        return slot;
    c = func_001FF100(*(u16 *)(u + 0x54), 8) & 0xFF;
    if (c == 0)
        id = 0xFF;
    else if (c < 0x30)
        id = c + 0x6FF;
    else if (c < 0x78)
        id = c + 0x1D0;
    else if (c < 0x84)
        id = c + 0x588;
    else
        id = 0xFF;
    if (id == 0xFF)
        return slot;
    id += f & 0x3F;
    if ((f & 0x40) != 0) {
        slot = func_002BBEB0() & 0xFF;
        if (slot == 0xFF) {
            h = 0x107;
        } else {
            u8 *e = func_002BBF40(slot);

            *(u32 *)(e + 0x10) = ((u32 *)pos)[0];
            *(u32 *)(e + 0x14) = ((u32 *)pos)[1];
            *(u32 *)(e + 0x18) = ((u32 *)pos)[2];
            *(u32 *)(e + 0x1C) = ((u32 *)pos)[3];
            h = func_002A6910(id, 1, e + 0x10);
            *(u32 *)(e + 4) = h;
            if (h == 0x107) {
                func_002BBF00(slot);
                slot = 0xFF;
            }
        }
    } else {
        h = func_002A6910(id, 0, (u8 *)pos);
    }
    if (h != 0x107)
        func_002A5A60(h, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
    return slot;
}

/* 0x002BF230, 0x1A8 bytes, matching. Map object kind 13 step (table 0x0043FE40 +0x18): the drawbridge's
 * time. Closing (bit 8 of +0x69): done (sound off, slot freed, 1) once the time reaches
 * 0x007993D4 / 0x007993D8, its sound plays while the camera sees it (0x002BC030, 2250). Opening:
 * each full swing time a one-shot sound (0x700 + 0x007993C0) when not muted (bit 1). 0 while
 * running. */
int func_002BF230(u8 *a)
{
    u8 *o = OBJ(a);
    int loud = ((o[0x69] & 1) != 0) ^ 1;

    if ((o[0x69] & 8) != 0) {
        if (!((*(float *)(a + 4)) < g_007993D4[0] / g_007993D8[0])) {
            func_002BE350(a);
            func_002BBF00(a[0xB]);
            return 1;
        }
        if (!((*(float *)(a + 4)) < 0.0f)) {
            if (loud && func_002BC030(2250.0f, (float *)(o + 0x40)) != 0)
                func_002BE2C0(a, SND_POS);
            else
                func_002BE350(a);
        }
        return 0;
    }
    if (!((*(float *)(a + 4)) < CYCLE)) {
        u8 *pos = o + 0x40;

        *(float *)(a + 4) -= CYCLE;
        if (loud && func_002BC030(2250.0f, (float *)pos) != 0) {
            u32 h = func_002A6910(*(u8 *)PS2_PTR(0x007993C0) + 0x700, 0, pos);

            if (h != 0x107)
                func_002A5A60(h, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
        }
    }
    return 0;
}

/* 0x002BF3E0, 0x138 bytes. Map object kind 13 apply (table 0x0043FE40 +0x1C): frees the action's
 * sound slot, then 3/1 start the action (o[0x68] = 10, kind 0xD), 2 ends it, 0 turns it back
 * (time less one swing) with a new sound slot (sound 0x700 + 0x007993D0 at the object). 1 when
 * handled. */
int func_002BF3E0(u8 *o, u32 how)
{
    u8 *r = (u8 *)func_0027E660(o);

    if (r != 0) {
        func_002BBF00(r[0xB]);
        r[0xB] = 0xFF;
    }
    switch (how & 0xFF) {
    case 3:
    case 1:
        o[0x68] = 10;
        func_0027E990(0xD, o, (u8)how);
        return 1;
    case 2:
        func_0027E6A0(o);
        return 1;
    case 0:
        if (r != 0) {
            u32 s = func_002BBEB0();

            *(float *)(r + 4) -= CYCLE;
            r[0xB] = (u8)s;
            if ((s & 0xFF) != 0xFF) {
                u8 *q = func_002BBF40(s & 0xFF);
                int i;

                *(int *)(q + 4) = 0x107;
                *(u16 *)(q + 8) = *(u8 *)PS2_PTR(0x007993D0) + 0x700;
                for (i = 0; i < 4; i++)
                    ((u32 *)(q + 0x10))[i] = ((u32 *)(o + 0x40))[i];
            }
        }
        return 1;
    }
    return 0;
}

/* 0x002BF520, 0x46C bytes. Falling body class (table 0x00441F00 +0xC): where body `o` (+0x110
 * its state, +0x114 its box) should be pushed out of plane `n` (normal, d at +0xC): `out` = the
 * plane's normal, when the body moves faster than 150 nudged by random amounts and (3 times in 4)
 * away from the nearby segments of the path 0x00799350 (count 0x0079934C, within 3000), then
 * scaled by minus half the box's largest side. Returns the plane distance of the body's
 * position moved by `out`. */
float func_002BF520(u8 *o, float *n, float *out)
{
    float *box = (float *)PS2_PTR(*(u32 *)(o + 0x114));
    float *pos = (float *)PS2_PTR(*(u32 *)(o + 0x110));
    float d[4], half, ax = 0.0f, az = 0.0f, t[4];
    int k;

    for (k = 0; k < 4; k++)
        d[k] = box[4 + k] - box[k];
    half = d[0] > d[1] ? d[0] : d[1];
    half = (half > d[2] ? half : d[2]) * 0.5f;
    if (func_002B9DC0(0.0f, 1.0f) < 0.75f) {
        u32 cnt = *(u32 *)PS2_PTR(0x0079934C), i;

        for (i = 0; i + 1 < cnt; i++) {
            float *p = (float *)PS2_PTR(0x00799350 + i * 8);
            float a[4], b[4], dir[4], foot[4], diff[4], da, db, dp;

            a[0] = p[0];
            a[1] = 0.0f;
            a[2] = p[1];
            a[3] = 1.0f;
            b[0] = p[2];
            b[1] = 0.0f;
            b[2] = p[3];
            b[3] = 1.0f;
            for (k = 0; k < 4; k++)
                dir[k] = b[k] - a[k];
            normalize3(dir, dir);
            da = dot3(a, dir);
            db = dot3(b, dir);
            dp = dot3(pos, dir);
            if (da <= dp && dp <= db) {
                float dist;

                for (k = 0; k < 4; k++) {
                    foot[k] = dir[k] * (dp - da) + a[k];
                    diff[k] = foot[k] - pos[k];
                }
                dist = dist_xz(diff, SPAD_ZERO);
                normalize3(diff, diff);
                if (0.0f < dist && dist < 3000.0f) {
                    ax = 0.0f + ax + 0.75f * diff[0];
                    az = 0.0f + az + 0.75f * diff[2];
                }
            }
        }
    }
    normalize3(out, n);
    out[3] = 0.0f;
    if (!(dist3(SPAD_ZERO, pos + 8) <= 150.0f)) {
        out[0] += ax + func_002B9DC0(-0.15f, 0.15f);
        out[2] += az + func_002B9DC0(-0.15f, 0.15f);
        out[1] += func_002B9DC0(-0.15f, 0.15f);
    }
    for (k = 0; k < 3; k++)
        out[k] *= -half;
    for (k = 0; k < 4; k++)
        t[k] = pos[k] + out[k];
    return dot3(n, t) - n[3];
}

/* 0x002C0010, 0x3B0 bytes. Drops the object hidden in action `a`'s map object (table 0x00410720
 * +0x10): unless no players' unit is within 5000 of the drop point (kind record 0x007991C0 +0x10
 * / +0x14), the next delay is drawn (kind +0x58..+0x5C), a ball (0x00177ED0) starts at the drop
 * point on the ground (0x001934E0, 0x001F2B70, kind +0x18..+0x1C) with the kind's velocity
 * (+0x20) and model (0x0045D2FC + 0x10 + kind +0xE * 0x48), and the record moves to state 1.
 * 0 when nothing could be dropped. */
int func_002C0010(u8 *a)
{
    u8 *r = (u8 *)func_0027E5F0(func_001FF100(*(u16 *)(OBJ(a) + 0x54), 10) & 0xFF);
    u8 *rec, *kind, *b, *model, *ball;
    float pt[4], d[4], size, h, top[4];
    int i;

    if (func_002BFF70(a) == 0)
        return 0;
    rec = HID_REC(a[10]);
    kind = HID_KIND(rec[5]);
    *(float *)(r + 4) = -func_002B9DC0(*(float *)(kind + 0x58), *(float *)(kind + 0x5C));
    pt[0] = *(float *)(kind + 0x10);
    pt[1] = 0.0f;   /* not set by the original (only x and z are used) */
    pt[2] = *(float *)(kind + 0x14);
    pt[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        if (PLAYER_ON(i) && dist_xz(UNIT_POS(i), pt) < 5000.0f)
            return 0;
    }
    b = func_001FF140(*(u16 *)(OBJ(a) + 0x54));
    for (i = 0; i < 4; i++)
        d[i] = *(float *)(b + 0x20 + i * 4) - *(float *)(b + 0x10 + i * 4);
    size = d[0] > d[1] ? d[0] : d[1];
    size = size > d[2] ? size : d[2];
    model = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC) + 0x10 + *(u16 *)(kind + 0xE) * 0x48);
    ball = func_00177ED0();
    if (ball == 0)
        return 1;
    *(float *)(rec + 0x20) = *(float *)(kind + 0x10);
    *(float *)(rec + 0x24) = func_001934E0(0);
    *(float *)(rec + 0x28) = *(float *)(kind + 0x14);
    *(float *)(rec + 0x2C) = 1.0f;
    h = func_002B9DC0(*(float *)(kind + 0x18), *(float *)(kind + 0x1C));
    h += func_001F2B70(rec + 0x20);
    *(float *)(rec + 0x24) = (0.0f + h) - 0.5f * size;
    for (i = 0; i < 4; i++) {
        ((u32 *)(rec + 0x40))[i] = ((u32 *)(kind + 0x20))[i];
        ((u32 *)(rec + 0x30))[i] = ((u32 *)PS2_PTR(0x70000030))[i];
        ((u32 *)(rec + 0x50))[i] = ((u32 *)SPAD_ZERO)[i];
    }
    func_002BB490(rec + 0x20, OBJ(a));
    for (i = 0; i < 4; i++)
        top[i] = *(float *)(rec + 0x20 + i * 4);
    top[1] = 0.0f + top[1] + 0.5f * size;
    func_001ACA70(ball, model, top, (float *)(rec + 0x40), (u8 *)0);
    func_001AD090(ball);
    func_001AE1A0(ball);
    for (i = 0; i < 4; i++)
        ((u32 *)(ball + 0x20))[i] = ((u32 *)SPAD_ZERO)[i];
    *(float *)(ball + 0x78) = 0.8f * (0.5f * size);
    *(float *)(ball + 0x80) = size;
    OBJ(a)[0x69] &= 0xF8;
    *(int *)(ball + 0x84) = 0;
    ball[0x8C] |= 2;
    ball[0x8C] |= 4;
    *(u32 *)(rec + 8) = PS2_ADDR(ball);
    *(int *)(rec + 0x18) = 0x107;
    rec[4] = 1;
    return 1;
}

/* 0x002C0400, 0x34C bytes. One frame of a dropped object's fall: its body (class 0x00441F00,
 * gravity 3600) steps and collides (0x002BAE40 / 0x002BAF90 / 0x002BAF70), the ball and the map
 * object follow; out of the kind's area (+0x30..+0x3C) it is in state 2. On the first hit the
 * landing sound starts (0x700 + kind +0xC); a hit in state 2, or one against its way (contact
 * normal . velocity < -0.5, unless it lies on a floor: . up <= -0.8) breaks it (0x002C0980, 0).
 * 1 while it keeps falling. */
int func_002C0400(u8 *a)
{
    float dt = frame_step();
    u8 *o = OBJ(a);
    u8 *rec = HID_REC(a[10]);
    u8 *ball = (u8 *)PS2_PTR(*(u32 *)(rec + 8));
    u8 *kind = HID_KIND(rec[5]);
    u8 *b = func_001FF140(*(u16 *)(o + 0x54));
    u8 body[0x130];
    float d[4], size, vdir[4], contact[4];
    int hit, i;

    for (i = 0; i < 4; i++)
        d[i] = *(float *)(b + 0x20 + i * 4) - *(float *)(b + 0x10 + i * 4);
    size = d[0] > d[1] ? d[0] : d[1];
    size = size > d[2] ? size : d[2];
    *(u32 *)(body + 0x110) = PS2_ADDR(rec + 0x20);
    *(u32 *)(body + 0x114) = PS2_ADDR(b + 0x10);
    *(u32 *)(body + 0x118) = PS2_ADDR(kind + 0x40);
    *(u32 *)(body + 0x11C) = 0x00441F00;
    *(float *)(body + 0x120) = 3600.0f;
    *(u32 *)(body + 0x124) = 0;
    *(u32 *)(body + 0x12C) = 0;
    func_002BAE40(dt, body);
    normalize3(vdir, (float *)(rec + 0x40));
    hit = func_002BAF90(dt, body, contact);
    func_002BAF70(dt, body);
    for (i = 0; i < 4; i++)
        ((u32 *)(ball + 0x30))[i] = ((u32 *)(rec + 0x20))[i];
    *(float *)(ball + 0x34) = 0.0f + *(float *)(ball + 0x34) + 0.5f * size;
    func_002BB490(rec + 0x20, o);
    if (*(float *)(o + 0x30) < *(float *)(kind + 0x30) || *(float *)(kind + 0x38) < *(float *)(o + 0x30)
        || *(float *)(o + 0x38) < *(float *)(kind + 0x34) || *(float *)(kind + 0x3C) < *(float *)(o + 0x38))
        rec[4] = 2;
    if (hit != 0 && *(int *)(rec + 0x18) == 0x107) {
        u32 h = func_002A6910(*(u16 *)(kind + 0xC) + 0x700, 1, rec + 0x20);

        *(u32 *)(rec + 0x18) = h;
        func_002A5A60(h, 1.0f, 300.0f, 7000.0f, 7500.0f, 1.0f);
    }
    if (hit == 0)
        return 1;
    if (rec[4] == 2) {
        func_002C0980(a, SPAD_ZERO, SPAD_ZERO);
        return 0;
    }
    if (dot3(contact, SPAD_M[1]) <= -0.8f)
        return 1;
    if (dot3(contact, vdir) < -0.5f) {
        func_002C0980(a, SPAD_ZERO, SPAD_ZERO);
        return 0;
    }
    return 1;
}

/* 0x002C0750, 0x228 bytes. When the hidden object's kind can be hit (0x00412C60 bit 0, by
 * 0x001FF100 field 11) and a players' unit's weapon part (unit +0x290, 2 x 0x70, bit 1 of +0x2DC)
 * touches the ball (0x001AE230), the object breaks (0x002C0980) at the middle of the weapon's
 * first segment, pushed along the weapon (x 100000). */
void func_002C0750(u8 *a)
{
    u8 *rec, *ball, *part = 0, *w;
    int found = 0, i, j, k;
    float o1[4], o2[4], p1[4], p2[4], push[4];

    if ((*(u32 *)PS2_PTR(0x00412C60 + (func_001FF100(*(u16 *)(OBJ(a) + 0x54), 11) & 0xFF) * 4) & 1) == 0)
        return;
    rec = HID_REC(a[10]);
    ball = *(u32 *)(rec + 8) != 0 ? (u8 *)PS2_PTR(*(u32 *)(rec + 8)) : (u8 *)0;
    for (i = 0; i < 2 && !found; i++) {
        u8 *u;

        if (!PLAYER_ON(i))
            continue;
        u = (u8 *)PS2_PTR(0x00574DE0 + i * 0x630);
        for (j = 0; j < 2; j++, u += 0x70) {
            part = u + 0x290;
            if ((((signed char)u[0x2DC] >> 1) & 1) != 0 && func_001AE230(ball, part, o1, o2) != 0) {
                found = 1;
                break;
            }
        }
    }
    if (!found)
        return;
    w = (u8 *)PS2_PTR(*(u32 *)(part + 0x50));
    for (k = 0; k < 4; k++) {
        p1[k] = ((float *)(w + 0x20))[k] * 0.5f + ((float *)(w + 0x30))[k] * (1.0f - 0.5f);
        p2[k] = ((float *)(w + 0x40))[k] * 0.5f + ((float *)(w + 0x50))[k] * (1.0f - 0.5f);
        push[k] = (p1[k] - p2[k]) * 100000.0f;
    }
    func_002C0980(a, p1, push);
}

/* 0x002C0980, 0x2FC bytes. Breaks the hidden object of action `a`: its sound stops; a kind with
 * no broken pieces (0x001FF120 -1) is hidden again (0x002BFD30); else each piece gets its matrix
 * (turned by its +4 angle, placed at its +0x10 offset, times the map object's matrix), the
 * body's velocity at that point plus `push` * 1e-8 and a spin from where it was hit
 * ((hit - point) x push * 3.2e-9), and the record goes to state 3. The ball is freed. */
void func_002C0980(u8 *a, float *hit, float *push)
{
    u8 *rec = HID_REC(a[10]);
    u32 ball = *(u32 *)(rec + 8);
    u32 k;

    if (*(int *)(rec + 0x18) != 0x107) {
        func_002A5B10(*(u32 *)(rec + 0x18));
        *(int *)(rec + 0x18) = 0x107;
    }
    k = func_001FF120(*(u16 *)(OBJ(a) + 0x54)) & 0xFFFF;
    if (k == 0xFFFF) {
        func_002BFD30(a);
    } else {
        u8 *b, *p;
        float (*om)[4];
        u32 n, j;

        func_00246470(k, PS2_ADDR(rec + 0x20));
        func_00246570(k, PS2_ADDR(rec + 0x20));
        b = func_001FF140(k);
        n = *(u16 *)(b + 4);
        p = b + 0x30;
        om = (float (*)[4])OBJ(a);
        *(int *)(a + 4) = 0;
        for (j = 0; j < n; j++) {
            u8 *s = rec + 0x60 + j * 0x60;
            float (*m)[4] = (float (*)[4])s;
            float *off = (float *)(p + 0x10), *vel = (float *)(s + 0x40), *spin = (float *)(s + 0x50);
            float w[4], r[4];
            int c;

            vu0_rotate(m, SPAD_M, *(float *)(p + 4));
            for (c = 0; c < 3; c++)
                m[3][c] += off[c];
            mat_mul(m, om, m);
            for (c = 0; c < 4; c++)
                w[c] = om[0][c] * off[0] + om[1][c] * off[1] + om[2][c] * off[2] + om[3][c] * off[3];
            /* (the original also works out w - the object's position here, unused) */
            func_002BA5A0((float *)(rec + 0x20), off, vel);
            for (c = 0; c < 4; c++) {
                vel[c] += push[c] * 1e-8f;
                r[c] = hit[c] - w[c];
            }
            spin[0] = r[1] * push[2] - push[1] * r[2];
            spin[1] = r[2] * push[0] - push[2] * r[0];
            spin[2] = r[0] * push[1] - push[0] * r[1];
            spin[3] = 0.0f;
            for (c = 0; c < 4; c++)
                spin[c] *= 3.2e-9f;
            p = func_001FF230(p);
        }
        rec[4] = 3;
    }
    func_001AE090(ball != 0 ? (u8 *)PS2_PTR(ball) : (u8 *)0);
    *(u32 *)(rec + 8) = 0;
}

/* 0x002C0C80, 0x258 bytes. One frame of the broken pieces of action `a`'s object: once the
 * action's time reaches 1 the object is hidden again (0x002BFD30); else each piece stops on the
 * ground (0x001F2BF0; its velocity loses 1.5 x its part into the ground), turns by its spin and
 * moves by its velocity times the frame step, and falls faster (gravity 3600). */
void func_002C0C80(u8 *a)
{
    u8 *rec = HID_REC(a[10]);
    u8 *b, *p;
    u32 n, j;
    float dt;

    if (!(*(float *)(a + 4) < 1.0f)) {
        func_002BFD30(a);
        return;
    }
    b = func_001FF140(func_001FF120(*(u16 *)(OBJ(a) + 0x54)) & 0xFFFF);
    dt = frame_step();
    n = *(u16 *)(b + 4);
    p = b + 0x30;
    for (j = 0; j < n; j++) {
        u8 *s = rec + 0x60 + j * 0x60;
        float *pos = (float *)(s + 0x30), *vel = (float *)(s + 0x40), *spin = (float *)(s + 0x50);
        u8 q[0x40];
        float old[4], rot[4], step[4];
        int c;

        *(u32 *)q = PS2_ADDR(pos);
        func_001F2BF0(q);
        if (*(float *)(q + 0x10) < pos[1]) {
            float *nrm = (float *)(q + 0x30);
            float dv;

            pos[1] = *(float *)(q + 0x10);
            dv = dot3(vel, nrm);
            if (dv < 0.0f) {
                float f = 1.5f * -dv;

                for (c = 0; c < 4; c++)
                    vel[c] += nrm[c] * f;
            }
        }
        for (c = 0; c < 4; c++) {
            old[c] = pos[c];
            pos[c] = SPAD_M[3][c];
            rot[c] = spin[c] * dt;
        }
        func_002BBA20((float *)s, (float *)s, rot);
        for (c = 0; c < 4; c++) {
            step[c] = vel[c] * dt;
            old[c] += step[c];
        }
        for (c = 0; c < 3; c++)
            pos[c] += old[c];
        vel[1] = 0.0f + vel[1] + 3600.0f * dt;
        p = func_001FF230(p);
    }
}

/* 0x002C0EE0, 0x19C bytes, matching. Map object kind 15 step (table 0x0043FE40 +0x18). The timer action
 * (no object, kind 0xF): when the first placed hidden object's delay has passed, it is taken off
 * the placed list and dropped (0x002C0010; hidden again when it cannot be). An object's action:
 * its record goes back to the free list when the object is gone (kind 0x8F) or has no action
 * (1); else it falls (states 1/2) or its pieces move (state 3). */
int func_002C0EE0(u8 *a)
{
    u32 owner = *(u32 *)a;
    u8 *rec, *o;

    if (owner == 0) {
        if (a[8] == 0xF) {
            if (HID_COUNT != 0) {
                u8 *h = (u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(HID_HEAD) + 4));
                float wait = *(float *)(HID_REC(h[10]) + 0xC);

                if (!(*(float *)(a + 4) < wait)) {
                    *(float *)(a + 4) -= wait;
                    HID_HEAD = *(u32 *)PS2_PTR(HID_HEAD);
                    HID_COUNT--;
                    if (func_002C0010(h) == 0)
                        func_002BFD30(h);
                }
            }
            return 0;
        }
        return 1;
    }
    rec = HID_REC(a[10]);
    o = (u8 *)PS2_PTR(owner);
    if (o[0x6B] == 0x8F) {
        *(u32 *)rec = HID_FREE;
        HID_FREE = PS2_ADDR(rec);
        return 1;
    }
    if (func_0027E5F0(func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF) == 0) {
        *(u32 *)rec = HID_FREE;
        HID_FREE = PS2_ADDR(rec);
        return 1;
    }
    switch (rec[4]) {
    case 0:
        break;
    case 1:
    case 2:
        func_002C03C0((int)PS2_ADDR(a));
        break;
    case 3:
        func_002C0C80(a);
        break;
    }
    return 0;
}
