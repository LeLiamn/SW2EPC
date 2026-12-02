/*
 * fx_show_ai_steps.c - stage object effect requests made visible (0x002AE5B0-0x002AEBAC: a drawn
 * slot or a placed model per request, see obj_effects.c) and battle officer AI steps
 * (0x002AFC20-0x002B319C: dodges, attack runs, charges toward the target, group members turning
 * to face it; officers are the 0xC0-byte records at 0x006A3A30, see troop_ai3.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_FX_SHOW_AI_STEPS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float vu0_angle(float x, float z);      /* VU0 micro subroutine 0x30 (atan2 of x, z) */
float sqrtf(float x);

void func_002A6A00(int a, int b);       /* plays sound `b` for unit sound slot `a`? */

/* The matrix of rotation `rot` and position `pos` (VU0 micro subroutine 0x50) into m. */
#ifdef SW2E_PC
#include "sw2e_pc.h"
#define FX_MATRIX(m, rot, pos) sw2e_vu0_matrix((float *)(m), (const float *)(rot), (const float *)(pos))
#else
#define FX_MATRIX(m, rot, pos)                                          \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "lqc2 $vf2, 0(%2)\n"                               \
                     "vcallms 0x50\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot), "r"(pos) : "$9", "memory")
#endif

#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define F32(p, o) (*(float *)((p) + (o)))
#define FL_B8(o) (*(u32 *)((o) + 0xB8))
#define FL_BC(o) (*(u32 *)((o) + 0xBC))
#define TARGET(o) PS2_LOADP(u8 *, ((o) + 8))
#define UNIT(o) PS2_LOADP(u8 *, ((o) + 0x14))
#define POS(u) ((float *)((u) + 0x40))
#define OFFICER(i) ((u8 *)PS2_PTR(0x006A3A30 + (i) * 0xC0))
/* The officer leading `o`'s troop. */
#define LEADER_OF(o) OFFICER(*(int *)(PS2_LOADP(u8 *, ((o) + 0x10)) + 0x14))
#define FX_SLOT(k) ((u8 *)PS2_PTR(0x00792070 + (k) * 0x60))
#define FX_KIND_MODEL(k) (*(int *)PS2_PTR(0x004412F0 + (k) * 4))
#define FX_KIND_SOUND(k) (*(u32 *)PS2_PTR(0x00441390 + (k) * 4))
#define FX_KIND_OBJ(k) (*(u32 *)PS2_PTR(0x00791FD0 + (k) * 4))
/* The officer kind chance table (7 bytes per kind). */
#define KIND_CHANCE(o, n) (*(u8 *)PS2_PTR(0x00441D40 + (o)[0x7B] * 7 + (n)))

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f
#define QUARTER_PI_F 0.7853982f
#define DEG4_F 0.06981317f

/* Stops the unit's move. */
#define STOP_MOVE(u) do {                                               \
    const u32 *z_ = (const u32 *)PS2_PTR(0x700000C0);                   \
    *(int *)((u) + 0x13C) = 0;                                          \
    ((u32 *)((u) + 0x1D0))[0] = z_[0];                                  \
    ((u32 *)((u) + 0x1D0))[1] = z_[1];                                  \
    ((u32 *)((u) + 0x1D0))[2] = z_[2];                                  \
    ((u32 *)((u) + 0x1D0))[3] = z_[3];                                  \
} while (0)

/* out = a x b (w cleared). */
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

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static float absf(float v)
{
    return v < 0.0f ? -v : v;
}

/* ---------------------------------------------------------------------------------------- */
/* Effect requests (0x40 bytes each at 0x0078E010: +0x00 index, +0x04 rotation vector address,
 * +0x08 yaw offset, +0x0D drawn slot, +0x10 sound, +0x14 model, +0x18 kind, +0x1C state,
 * +0x30 position). */

/* Gives request `req` a drawn slot when it has none, and sets the slot's matrix from the
 * request's rotation (yaw plus +0x08) and position; the slot, or 0. `rot` gets the rotation. */
static u8 *fx_take_slot(u8 *req, float *rot)
{
    const float *r;
    u8 *b;

    if (req[0xD] < 0x40)
        return 0;
    req[0xD] = func_002AE170();
    if (req[0xD] >= 0x40)
        return 0;
    b = FX_SLOT(req[0xD]);
    *(short *)(b + 0x5C) = (short)*(u32 *)req;
    r = (const float *)PS2_PTR(*(u32 *)(req + 4));
    rot[0] = r[0];
    rot[1] = r[1] + F32(req, 8);
    rot[2] = r[2];
    rot[3] = r[3];
    FX_MATRIX(b + 0x10, rot, req + 0x30);
    return b;
}

/* 0x002AE5B0, 0xCC bytes. Shows request `req` (kind 0x1B) in a drawn slot with the packet at
 * 0x00793870. */
void func_002AE5B0(u8 *req)
{
    float rot[4];
    u8 *b = fx_take_slot(req, rot);

    if (b == 0)
        return;
    *(u32 *)(b + 0x50) = 0x00793870;
    (*(int *)PS2_PTR(0x0045D588))++;
}

/* 0x002AE680, 0xCC bytes. Shows request `req` (kind 0x15) in a drawn slot with the packet at
 * 0x00793D70. */
void func_002AE680(u8 *req)
{
    float rot[4];
    u8 *b = fx_take_slot(req, rot);

    if (b == 0)
        return;
    *(u32 *)(b + 0x54) = 0x00793D70;
    (*(int *)PS2_PTR(0x0045D584))++;
}

/* 0x002AE750, 0x174 bytes. Shows request `req` in a drawn slot of its kind's shared model (the
 * model is made on first use with flags `f` | 1, and started when `start` is set); also starts
 * the kind's sound. */
void func_002AE750(u8 *req, u32 f, int start)
{
    int kind = *(int *)(req + 0x18);
    float rot[4];
    u8 *b = fx_take_slot(req, rot), *m;

    if (b == 0)
        return;
    b[0x58] = kind;
    if (FX_KIND_SOUND(kind) != 0xFF)
        *(u32 *)(req + 0x10) = func_002A6910(FX_KIND_SOUND(kind), 0, req + 0x30);
    if (FX_KIND_OBJ(kind) != 0)
        return;
    m = func_001C7F30(FX_KIND_MODEL(kind), (float *)(req + 0x30), rot, f | 1);
    FX_KIND_OBJ(kind) = m != 0 ? PS2_ADDR(m) : 0;
    if (m != 0 && start != 0)
        func_001C8E80(m);
}

/* Whether `p` lies outside the clip box of the 4 x 4 matrix `m` (rows; v = p x m, outside when
 * a coordinate is not within -w..w). */
static int fx_outside(const float *m, const float *p)
{
    float v[4];
    int i;

    for (i = 0; i < 4; i++)
        v[i] = m[i] * p[0] + m[4 + i] * p[1] + m[8 + i] * p[2] + m[12 + i] * p[3];
    for (i = 0; i < 3; i++) {
        if (v[i] < -v[3] || !(v[i] < v[3]))
            return 1;
    }
    return 0;
}

/* 0x002AE8D0, 0x2E0 bytes. Places request `req`'s own model (flags `f` | 3, started when
 * `start` is set) unless it is kind 3 and off screen in every view; strength `s` goes to the
 * model's +0x2C unless the request's state is 2 (then the request keeps the model). */
void func_002AE8D0(float s, u8 *req, u32 f, int start)
{
    int kind = *(int *)(req + 0x18);
    float *pos = (float *)(req + 0x30);
    const float *r;
    float rot[4];
    int out;
    u8 *m;

    if (kind == 3) {
        out = fx_outside((const float *)PS2_PTR(0x005B4C80), pos);
        /* second view (two players?) */
        if (*(signed char *)PS2_PTR(0x005755A8) & 2) {
            int out2 = fx_outside((const float *)PS2_PTR(0x005B4EC0), pos);

            if (out)
                out = out2;
        }
    } else {
        out = 0;
    }
    if (out)
        return;
    r = (const float *)PS2_PTR(*(u32 *)(req + 4));
    rot[0] = r[0];
    rot[1] = r[1] + F32(req, 8);
    rot[2] = r[2];
    rot[3] = r[3];
    m = func_001C7F30(FX_KIND_MODEL(kind), pos, rot, f | 3);
    if (m == 0)
        return;
    if (kind == 0x11)
        *(u32 *)(m + 0x38) |= 0x20;
    if (start != 0)
        func_001C8E80(m);
    if (FX_KIND_SOUND(kind) != 0xFF)
        *(u32 *)(req + 0x10) = func_002A6910(FX_KIND_SOUND(kind), 0, (u8 *)pos);
    if (*(int *)(req + 0x1C) == 2) {
        *(u32 *)(m + 0x100) = *(u32 *)req;
        *(u32 *)(req + 0x14) = PS2_ADDR(m);
    } else {
        u32 t = *(u32 *)(m + 0x34);

        F32(m, 0x2C) = s;
        *(u32 *)(m + 0x34) = t & ~1u;
        *(u32 *)(m + 0x34) = t & ~3u;
    }
}

/* ---------------------------------------------------------------------------------------- */
/* Officer AI steps. */

/* 0x002AFC20, 0x1A4 bytes. A side step by the chance table of the officer's kind: away from a
 * close target (within 100), sideways (random side) within 200, toward it beyond; otherwise
 * waits 60 frames. */
void func_002AFC20(u8 *o)
{
    u8 *c = func_001F14E0(o);

    if (RANDOM() % 100 < (u32)c[10]) {
        float *own = POS(UNIT(o));
        float *tp = POS(UNIT(TARGET(o)));
        float dx = own[0] - tp[0], dz = own[2] - tp[2];
        float d = sqrtf(dx * dx + dz * dz);
        float v[4];
        int i;

        for (i = 0; i < 4; i++)
            v[i] = tp[i] - own[i];
        v[1] = 0.0f;
        if (d <= 100.0f) {
            for (i = 0; i < 4; i++)
                v[i] = v[i] * -1.0f;
        } else if (d <= 200.0f) {
            cross3(v, v, (const float *)PS2_PTR(0x70000010));
            if ((RANDOM() & 1) == 0) {
                for (i = 0; i < 4; i++)
                    v[i] = v[i] * -1.0f;
            }
        }
        func_00204C90(o, v, 0x40);
    } else {
        func_00238AE0(o, 0x3C);
    }
}

/* 0x002AFDD0, 0x174 bytes. A combo whose length (6 + the dice successes, up to 12) comes from
 * the kind's chance table; with no success: runs at a far target (action 0x25, beyond 150) or
 * attacks (2). Stops when the unit is busy (0x00240E20). */
void func_002AFDD0(u8 *o)
{
    u8 *c = func_001F14E0(o);
    int n = 6;
    u32 i;

    for (i = 0; i < 6; i++) {
        if (!(RANDOM() % 100 < (u32)c[4]))
            break;
        n++;
    }
    if (n < 7) {
        if (o[0x7C] == 0) {
            float *own = POS(UNIT(o));
            float *tp = POS(UNIT(TARGET(o)));
            float dx = tp[0] - own[0], dz = tp[2] - own[2];

            if (!(dx * dx + dz * dz <= 22500.0f)) {
                func_00271A10(PS2_ADDR(o), 0x25);
                return;
            }
        }
        func_00204B60(o, 2);
    } else if (func_00240E20(*(int *)(o + 0x14)) == 0) {
        func_00271A10(PS2_ADDR(o), n);
    } else {
        u8 *u = UNIT(o);

        STOP_MOVE(u);
    }
}

/* 0x002AFF50, 0x180 bytes. A combo of up to `k` - 1 hits by the kind's chance table (action =
 * successes - 1); with no success: runs at a far target (action 0x24, beyond 150) or attacks
 * (1). Stops when the unit is busy. */
void func_002AFF50(u8 *o, int k)
{
    u8 *c;
    int n;
    u32 i;

    if (func_00240E20(*(int *)(o + 0x14)) != 0) {
        u8 *u = UNIT(o);

        STOP_MOVE(u);
        return;
    }
    c = func_001F14E0(o);
    n = -1;
    for (i = 0; i < (u32)(k - 1); i++) {
        if (!(RANDOM() % 100 < (u32)c[4]))
            break;
        n++;
    }
    if (n >= 0) {
        func_00271A10(PS2_ADDR(o), n);
        return;
    }
    if (o[0x7C] == 0) {
        float *own = POS(UNIT(o));
        float *tp = POS(UNIT(TARGET(o)));
        float dx = tp[0] - own[0], dz = tp[2] - own[2];

        if (!(dx * dx + dz * dz <= 22500.0f)) {
            func_00271A10(PS2_ADDR(o), 0x24);
            return;
        }
    }
    func_00204B60(o, 1);
}

/* 0x002B13F0, 0x240 bytes. A move toward the target: a group member goes to its leader `l`'s
 * spot (when the leader has flag 0x10000); a leader runs 1.2 times the distance along its facing
 * when the target is ahead, within 500 of that line and the way is free (0x001F4580). 1 when a
 * move was set. */
int func_002B13F0(u8 *o, u8 *l)
{
    float v[4], dst[4];
    u8 *tu, *u;
    float *own, *tp, *dir;
    float dt, d;
    int i;

    if ((FL_B8(o) & 0x180) == 0) {
        if ((FL_BC(l) & 0x10000) == 0)
            return 0;
        for (i = 0; i < 4; i++)
            dst[i] = F32(l, 0x20 + i * 4);
        func_002075A0(F32(UNIT(l), 0x54), o, dst, 1);
        func_002071F0(o, dst);
        return 1;
    }
    if (*(u32 *)(o + 8) == 0)
        return 0;
    tu = UNIT(TARGET(o));
    if (*(signed char *)(tu + 0x27C) & 4)
        return 0;
    u = UNIT(o);
    tp = POS(tu);
    own = POS(u);
    dir = (float *)(u + 0x70);
    for (i = 0; i < 4; i++)
        v[i] = tp[i] - own[i];
    dt = dot3(v, dir);
    cross3(v, v, dir);
    if (dt < 0.0f)
        return 0;
    /* squared distance of the target from the facing line */
    if (!(dot3(v, v) <= 250000.0f))
        return 0;
    {
        float dx = tp[0] - own[0], dy = tp[1] - own[1], dz = tp[2] - own[2];

        d = sqrtf(dx * dx + dy * dy + dz * dz) * 1.2f;
    }
    for (i = 0; i < 4; i++)
        dst[i] = own[i] + dir[i] * d;
    if (func_001F4580(own, dst) == 0)
        return 0;
    func_002071F0(o, dst);
    return 1;
}

/* Wraps angle `a` into -pi..pi. */
#define WRAP_ANGLE(a) do {                                              \
    if (PI_F < (a))                                                     \
        (a) -= TWO_PI_F;                                                \
    else if (!(-PI_F < (a)))                                            \
        (a) += TWO_PI_F;                                                \
} while (0)

/* 0x002B19A0, 0x208 bytes. Turns the unit toward its target by at most its turn speed (+0x24C,
 * degrees) when within 45 degrees (and stops its move), else starts a turn (0x00204BB0); the
 * angle left (0 without target). */
float func_002B19A0(u8 *o)
{
    u8 *u;
    float *tp, *own;
    float a, diff, ad, step;

    if (*(u32 *)(o + 8) == 0)
        return 0.0f;
    u = UNIT(o);
    tp = POS(UNIT(TARGET(o)));
    own = POS(u);
    a = vu0_angle(tp[0] - own[0], tp[2] - own[2]);
    diff = a - F32(u, 0x54);
    WRAP_ANGLE(diff);
    ad = absf(diff);
    if (!(ad <= QUARTER_PI_F)) {
        func_00204BB0(o);
        return ad;
    }
    STOP_MOVE(UNIT(o));
    step = 0.017453292f * F32(UNIT(o), 0x24C);
    if (!(ad <= step)) {
        if (diff < 0.0f)
            step = -step;
        a = F32(u, 0x54) + step;
        WRAP_ANGLE(a);
    }
    u = UNIT(o);
    F32(u, 0x238) = a;
    u[0x27C] &= ~1;
    F32(u, 0x54) = a;
    return ad;
}

/* 0x002B1D00, 0x28C bytes. A charge: a group member follows its leader `l`'s spot (when the
 * leader has flag 0x10000); a leader, by its kind's chance (byte 1), runs along its facing to
 * 500 short of a target ahead and within 500 of that line. Then state 0x1010002 and flag
 * 0x10000. */
void func_002B1D00(u8 *o, u8 *l)
{
    float v[4], dst[4];
    int i;

    if ((FL_B8(o) & 0x180) == 0) {
        if ((FL_BC(l) & 0x10000) == 0)
            return;
        for (i = 0; i < 4; i++)
            dst[i] = F32(l, 0x20 + i * 4);
        func_002075A0(F32(UNIT(l), 0x54), o, dst, 1);
        func_002071F0(o, dst);
    } else {
        u8 *tu, *u;
        float *own, *tp, *dir;
        float dt, d;

        if (!(RANDOM() % 100 < (u32)KIND_CHANCE(o, 1)))
            return;
        if (*(u32 *)(o + 8) == 0)
            return;
        tu = UNIT(TARGET(o));
        if (*(signed char *)(tu + 0x27C) & 4)
            return;
        u = UNIT(o);
        tp = POS(tu);
        own = POS(u);
        dir = (float *)(u + 0x70);
        for (i = 0; i < 4; i++)
            v[i] = tp[i] - own[i];
        dt = dot3(v, dir);
        cross3(v, v, dir);
        if (dt < 0.0f)
            return;
        if (!(dot3(v, v) <= 250000.0f))
            return;
        {
            float dx = tp[0] - own[0], dy = tp[1] - own[1], dz = tp[2] - own[2];

            d = sqrtf(dx * dx + dy * dy + dz * dz) - 500.0f;
        }
        for (i = 0; i < 4; i++)
            dst[i] = own[i] + dir[i] * d;
        if (func_001F4580(own, dst) == 0)
            return;
        func_002071F0(o, dst);
    }
    func_00204B60(o, 0x1010002);
    FL_BC(o) |= 0x10000;
}

/* Turns `o`'s unit toward direction `d` (x, z) by at most 4 degrees times its turn speed when
 * within 45 degrees; with flag 1 of +0xBC it also aims up or down (+0x240, within 30 degrees)
 * at `d` once nearly facing it, and keeps +0x54. */
static void face_dir(u8 *o, const float *d)
{
    u8 *u = UNIT(o);
    float a = vu0_angle(d[0], d[2]);
    float diff = a - F32(u, 0x54), ad, step;

    WRAP_ANGLE(diff);
    ad = absf(diff);
    if (!(ad <= QUARTER_PI_F))
        return;
    step = DEG4_F * F32(UNIT(o), 0x24C);
    if (!(ad <= step)) {
        if (diff < 0.0f)
            step = -step;
        a = F32(u, 0x54) + step;
        WRAP_ANGLE(a);
    }
    u = UNIT(o);
    if (FL_BC(o) & 1) {
        float p;

        if (ad <= DEG4_F)
            p = -vu0_angle(d[1], sqrtf(d[0] * d[0] + d[2] * d[2]));
        else
            p = 0.0f;
        F32(u, 0x238) = a;
        u[0x27C] &= ~1;
        F32(u, 0x230) = 0.034906585f;       /* 2 degrees */
        F32(u, 0x240) = p;
        if (0.5235988f <= p)
            p = 0.5235988f;
        F32(u, 0x240) = p;
        if (-0.5235988f <= p)
            F32(u, 0x240) = p;
        else
            F32(u, 0x240) = -0.5235988f;
    } else {
        F32(u, 0x238) = a;
        u[0x27C] &= ~1;
        F32(u, 0x54) = a;
    }
}

/* The direction from `o` to its target, shifted sideways by `off` for a group member: the
 * shift is perpendicular to the direction, on the side of `o` away from its leader. */
static void member_dir(u8 *o, float *d, float off)
{
    float own[4], tp[4], n[4], w[4], inv;
    float *lp;
    int i;

    for (i = 0; i < 4; i++) {
        own[i] = POS(UNIT(o))[i];
        tp[i] = POS(UNIT(TARGET(o)))[i];
    }
    for (i = 0; i < 4; i++)
        d[i] = tp[i] - own[i];
    if (off == 0.0f)
        return;
    cross3(n, d, (const float *)PS2_PTR(0x70000010));
    inv = 1.0f / sqrtf(dot3(n, n));
    n[0] *= inv;
    n[1] *= inv;
    n[2] *= inv;
    n[3] = 0.0f;
    lp = POS(UNIT(LEADER_OF(o)));
    for (i = 0; i < 4; i++)
        w[i] = own[i] - lp[i];
    if (dot3(n, w) < 0.0f)
        off = off * -1.0f;
    for (i = 0; i < 4; i++) {
        tp[i] = tp[i] + n[i] * off;
        d[i] = tp[i] - own[i];
    }
}

/* 0x002B20A0, 0x468 bytes. A group member (place +0x7F 1-6, in rows of 2 spaced 30) turns
 * toward a point beside the target. */
void func_002B20A0(u8 *o)
{
    float d[4];
    u8 k;

    if (*(u32 *)(o + 8) == 0)
        return;
    k = o[0x7F];
    if (k != 0 && k < 7)
        member_dir(o, d, (float)(((k + 1) >> 1) * 30));
    else
        member_dir(o, d, 0.0f);
    face_dir(o, d);
}

/* 0x002B2510, 0x28C bytes. A leader's charge order by its kind's chance (byte 2 when its record
 * +0x68 is scenario record 0x22F, else byte 3): when the target is within 45 degrees ahead and
 * reachable (0x001F45E0), plays a shout (0x14 or 0x15) and sets the whole group charging. 1 when
 * ordered. */
int func_002B2510(u8 *o)
{
    u32 ch;
    float *own, *tp;
    float diff;
    u8 *u;

    if ((FL_B8(o) & 0x180) == 0)
        return 0;
    if ((int)(*(u32 *)(o + 0x68) - *(u32 *)PS2_PTR(0x005BA6A0)) / 0x2C == 0x22F)
        ch = KIND_CHANCE(o, 2);
    else
        ch = KIND_CHANCE(o, 3);
    if (!(RANDOM() % 100 < ch))
        return 0;
    if (*(u32 *)(o + 8) == 0)
        return 0;
    u = UNIT(o);
    tp = POS(UNIT(TARGET(o)));
    own = POS(u);
    diff = vu0_angle(tp[0] - own[0], tp[2] - own[2]) - F32(u, 0x54);
    if (!(diff <= PI_F))
        diff -= TWO_PI_F;
    else if (diff < -PI_F)
        diff += TWO_PI_F;
    if (!(absf(diff) <= QUARTER_PI_F))
        return 0;
    if (func_001F45E0(own, tp) == 0)
        return 0;
    func_002A6A00(UNIT(o)[0x14E], (RANDOM() & 1) ? 0x14 : 0x15);
    while (o != 0) {
        FL_BC(o) |= 0x10000;
        func_00204CD0(o, 0x40000);
        func_00204D00(o, 1);
        FL_BC(o) &= ~1u;
        o = *(u32 *)(o + 4) != 0 ? PS2_LOADP(u8 *, (o + 4)) : 0;
    }
    return 1;
}

/* 0x002B27F0, 0x1B8 bytes. The step after an attack: a group member close to its target
 * (within 300) switches to flag 0x4000 and moves on (0x00206080); otherwise, unless flag 0x10000
 * was set (then cleared), the state is reset and by the leader's behaviour (+0x7C) it waits
 * (0x002B27A0) or tries a charge order first (0x002B2510). */
void func_002B27F0(u8 *o)
{
    u8 *l;

    if ((FL_B8(o) & 0x180) != 0) {
        l = o;
    } else {
        if (*(u32 *)(o + 8) != 0) {
            float *tp = POS(UNIT(TARGET(o)));
            float *own = POS(UNIT(o));
            float dx = tp[0] - own[0], dy = tp[1] - own[1], dz = tp[2] - own[2];

            if (dx * dx + dy * dy + dz * dz <= 90000.0f) {
                u32 t = FL_B8(o) & ~0x2000u;

                FL_B8(o) = t;
                FL_B8(o) = t | 0x4000;
                func_00206080(o);
                return;
            }
        }
        l = LEADER_OF(o);
    }
    if (FL_BC(o) & 0x10000) {
        FL_BC(o) &= ~0x10000u;
        return;
    }
    FL_BC(o) &= 0xFFF8003F;
    o[0x7D] = 0;
    switch (l[0x7C]) {
    case 3:
    case 2:
        func_002B27A0(o);
        break;
    case 1:
    case 0:
        if (func_002B2510(o) == 0)
            func_002B27A0(o);
        break;
    }
}

/* 0x002B29B0, 0x490 bytes. A group member (places +0x7F 1-4 and 6-9, two rows of 5 in pairs
 * spaced 40) turns toward a point beside the target. */
void func_002B29B0(u8 *o)
{
    float d[4];
    u8 k;

    if (*(u32 *)(o + 8) == 0)
        return;
    k = o[0x7F];
    if ((k != 0 && k < 5) || (5 < k && k < 10))
        member_dir(o, d, (float)(((k % 5 + 1) >> 1) * 40));
    else
        member_dir(o, d, 0.0f);
    face_dir(o, d);
}

/* 0x002B2E40, 0x360 bytes. A volley order (flag 0x200000): when set, it is cleared and the
 * shot started (0x40000, state 2; back row waits 100 frames); else a leader orders it by its
 * kind's chance (byte 5) at a reachable target within 45 degrees (with a shout), a member
 * follows a leader `l` that has it (front row waits 100 frames). 1 when done. */
int func_002B2E40(u8 *o, u8 *l)
{
    if (FL_BC(o) & 0x200000) {
        u32 t = FL_BC(o) & ~0x200000u;

        FL_BC(o) = t;
        FL_BC(o) = t | 0x10000;
        func_00204CD0(o, 0x40000);
        func_00204D00(o, 2);
        if (o[0x7F] >= 5)
            *(short *)(o + 0x78) = 100;     /* timer of 120 frames at 50 per 60 */
        FL_BC(o) &= ~1u;
        return 1;
    }
    if ((FL_B8(o) & 0x180) == 0) {
        if ((FL_BC(l) & 0x200000) == 0)
            return 0;
    } else {
        float *own, *tp;
        float diff;
        u8 *u;

        if (!(RANDOM() % 100 < (u32)KIND_CHANCE(o, 5)))
            return 0;
        if (*(u32 *)(o + 8) == 0)
            return 0;
        u = UNIT(o);
        tp = POS(UNIT(TARGET(o)));
        own = POS(u);
        diff = vu0_angle(tp[0] - own[0], tp[2] - own[2]) - F32(u, 0x54);
        if (!(diff <= PI_F))
            diff -= TWO_PI_F;
        else if (diff < -PI_F)
            diff += TWO_PI_F;
        if (!(absf(diff) <= QUARTER_PI_F))
            return 0;
        if (func_001F45E0(own, tp) == 0)
            return 0;
        func_002A6A00(UNIT(o)[0x14E], (RANDOM() & 1) ? 0x14 : 0x15);
    }
    FL_BC(o) |= 0x200000;
    if (o[0x7F] < 5)
        *(short *)(o + 0x78) = 100;         /* timer of 120 frames at 50 per 60 */
    return 1;
}
