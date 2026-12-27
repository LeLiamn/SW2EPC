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
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#define SW2E_OWN_PROTO_func_002E7D00     /* static here */
#define SW2E_OWN_PROTO_func_002E6A70     /* the float comes last */
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define SP_PKT PS2_GETP(u32 *, 0x70000158)                      /* the packet pointer */
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))                  /* the double-buffer index */

#pragma always_inline on                 /* the vector helpers are inlined whatever their size */

typedef struct { float x, y, z, w; } Vec;
typedef struct { float lo, hi; } Range;
typedef struct {
    float head[4], tail[4];
    float start_y;                       /* +0x20: the tail's height at its start */
    float speed;                         /* +0x24: speed factor */
    int phase, state;                    /* +0x28 */
} Drop;                                  /* 0x30 bytes */
typedef struct {
    u32 vif[4];
    u64 tag, regs;
    float at[100][4];
} DropPacket;                            /* 0x660 bytes */
typedef struct { u16 unknown_0, sun; u8 unknown_4[0x60]; } StageEntry;   /* 100 bytes */
typedef struct { float eye[3], target[3], unknown_18, unknown_1C; } GateView;
extern Vec g_007A05C0[];                 /* the 8 fall directions */
extern Range g_00413C60[];               /* per kind: x range of the directions */
extern Range g_00413C70[];               /* per kind: z range */
extern float g_00413C50[][2];            /* per kind: the drop step */
extern const float g_00413C80[][4];      /* tile offsets of kind 0 */
extern const float g_00413D10[][4];      /* tile offsets of kind 1 */
extern const float g_00412D80[][4];      /* sun directions */
extern float g_0045CFC0[2];              /* per kind: the spread of the speeds */
extern int g_0045CFB8;                   /* the kind: 0 rain?, 1 snow? */
extern int g_0045D628[2];                /* per view: under a roof (0x100)? */
extern ps2ptr g_0045D630[2];             /* per view: 100 drops */
extern ps2ptr g_0045D640[2];             /* per view: two packets */
extern ps2ptr g_0045D648;                /* the tile offsets in use */
extern ps2ptr g_0045D2C0;                /* the current camera object */
extern int g_0045D620;
extern ps2ptr g_0073C480[];              /* the event scenes' camera objects */
extern u8 g_00669D60[];
extern u8 g_005BA690[];
extern u8 g_005B4BC0[][0x240];           /* the views' camera objects */
extern u8 g_007A0360[];
extern float g_007A0310[4][4];
extern float g_007A0350[4];
extern u32 g_007A05A0[];
#define SET(o) (*(int *)(g_00669D60 + (o)))
#define SEED (*(u32 *)PS2_PTR(0x7000015C))

/* The vector helpers of sw2e_asm.h with other argument orders (the order decides the registers). */
#ifndef SW2E_PC
static inline void sky_mul_mid(const void *a, void *out, const void *b)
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
#define MUL_MID(out, a, b) sky_mul_mid(a, out, b)

static inline void sky_apply_last(const void *v, const void *m, void *out)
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
#define APPLY_LAST(out, m, v) sky_apply_last(v, m, out)

static inline void sky_apply_mid(const void *m, void *out, const void *v)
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
#define APPLY_MID(out, m, v) sky_apply_mid(m, out, v)

static inline void sky_copy_last(const void *a, void *out)
{
    asm {
        .set noreorder
        lq $6, 0(a)
        sq $6, 0(out)
        .set reorder
    }
}
#define COPY_LAST(out, a) sky_copy_last(a, out)

static inline void sky_normal_first(void *out, const void *a)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        vmul.xyz vf2, vf1, vf1
        vaddy.x vf2, vf2, vf2y
        vaddz.x vf2, vf2, vf2z
        vsqrt Q, vf2x
        vwaitq
        vaddq.x vf2, vf0, Q
        vnop
        vnop
        vdiv Q, vf0w, vf2x
        vsub.xyzw vf3, vf0, vf0
        vwaitq
        vmulq.xyz vf3, vf1, Q
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#define NORMAL_FIRST(out, a) sky_normal_first(out, a)

static inline void sky_add_last(const void *b, const void *a, void *out)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#define ADD_LAST(out, a, b) sky_add_last(b, a, out)

static inline void sky_add_first(void *out, const void *a, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyzw vf3, vf1, vf2
        sqc2 vf3, 0(out)
        .set reorder
    }
}
#define ADD_FIRST(out, a, b) sky_add_first(out, a, b)

static inline void sky_sub_first(void *out, const void *a, const void *b)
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
#define SUB_FIRST(out, a, b) sky_sub_first(out, a, b)

static inline void sky_mul_loc(void *out, const void *a, const void *b)
{
    void *l_out;
    const void *l_b;

    l_out = out;
    l_b = b;
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(l_b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(l_out)
        addi $7, $7, -1
        addi l_b, l_b, 16
        addi l_out, l_out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#define MUL_LOC(out, a, b) sky_mul_loc(out, a, b)
#else
#define MUL_MID(out, a, b) m4_mul(out, a, b)
#define APPLY_LAST(out, m, v) m4_apply(out, m, v)
#define APPLY_MID(out, m, v) m4_apply(out, m, v)
#define COPY_LAST(out, a) v4_copy(out, a)
#define NORMAL_FIRST(out, a) v4_normal(out, a)
#define ADD_LAST(out, a, b) v4_add(out, a, b)
#define ADD_FIRST(out, a, b) v4_add(out, a, b)
#define SUB_FIRST(out, a, b) v4_sub(out, a, b)
#define MUL_LOC(out, a, b) m4_mul(out, a, b)
#endif

static inline float drop_step(int kind)
{
    return g_00413C50[kind][0];
}
#define DROP_STEP drop_step(kind)

#define STAGE(n) ((StageEntry *)PS2_PTR(*(ps2ptr *)(g_005BA690 + 4)))[n]

/* A ray (or swept sphere) test against the scenery (func_001F3930), as camera.c's Ray. */
typedef struct {
    SW2E_PFIELD(const void *) from;      /* the start point */
    SW2E_PFIELD(const void *) to;        /* the end point */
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
static inline u32 rand16(void)
{
    SEED = SEED * 0x41C64E6D + 0x3039;
    return (SEED >> 16) & 0xFFFF;
}

/* The sun's point seen from `eye`: the eye on the ground (func_001F2B70) plus 30000 units along
 * the sun direction of the stage (table 0x412D80, index +2 of the stage entry 0x5BA694 + n * 100;
 * n from the settings: 0x54 in mode 2, 0x55 in mode 3, else 0x669DC0). */
static inline void sun_point(void *out, const void *eye)
{
    float at[4];
    float far[4];
    float dir[4];
    int n;

    COPY_LAST(at, eye);
    at[1] = func_001F2B70((u8 *)at);
    if (SET(0x58) == 2)
        n = ((int *)(g_00669D60 + 0x60))[SET(0x238) % 5];
    else
        n = SET(0x60);
    {
        int mode = *(volatile int *)(g_00669D60 + 0x58);

        if (mode == 2)
            n = 0x54;
        else if (mode == 3)
            n = 0x55;
    }
    NORMAL_FIRST(dir, g_00412D80[STAGE(n).sun]);
    v4_scale(far, dir, 30000.0f);
    ADD_LAST(out, at, far);
}

/* 0x002E4AD0, 0x16C bytes, matching. The sun's point for view `k` (camera object 0x5B4BC0 + k * 0x240)
 * into `out`: its eye on the ground plus 30000 units along the stage's sun direction. */
void func_002E4AD0(int k, float *out)
{
    u8 *cam = g_005B4BC0[k];

    sun_point(out, cam + 0x1C0);
}

typedef struct { float size; u8 r, g, b, a; u32 unknown_8[2]; } GlareQuad;
extern const GlareQuad g_00412CC0[][2];  /* per kind of sun: the two glare quads */
extern u32 g_00413920[][4][4];     /* their texture coordinates (floats) */
extern const float g_00424D00[4];        /* the up direction */
extern int g_0045CFB0;                   /* the kind of sun */

/* Is `v` outside the clip volume (|x|, |y|, |z| <= w)? */
static inline int clipped(const float *v)
{
    float x = v[0];
    float w = v[3];

    if (x < -w || !(x <= w))
        return 1;
    if (v[1] < -w || !(v[1] <= w))
        return 1;
    if (v[2] < -w || !(v[2] <= w))
        return 1;
    return 0;
}

static inline u32 *put_flag(u32 *p, u32 a)
{
    p[11] = a;
    return p + 12;
}

/* Stores two words at `p`; returns the place after them. */
static inline u32 *put2(u32 *p, u32 a, u32 b)
{
    u32 *next = p + 2;

    p[0] = a;
    p[1] = b;
    return next;
}

static inline u32 *put_u64s(u32 *p, u64 a, u64 b)
{
    u32 *next = p + 4;

    ((u64 *)p)[0] = a;
    ((u64 *)p)[1] = b;
    return next;
}

/* 0x002E4C40, 0x694 bytes, matching. Appends the sun's two glare quads (sizes and colours from row 0x45CFB0
 * of the table 0x412CC0, texture coordinates 0x413920) to the scratchpad packet: square quads
 * facing the current camera (0x45D2C0) at the sun's point, as GS triangle strips; a vertex whose
 * last three vertices left the clip volume (camera +0xC0) gets the no-draw bit. */
void func_002E4C40(void)
{
    float st[4];
    float sun[4];
    float fwd[4];
    int flags;
    float m[4][4];
    u8 *cam = (u8 *)PS2_PTR(g_0045D2C0);
    float screen[4][4];
    float clip[4][4];
    int out = 0;
    float quad[2][4][4];
    float at[4], edge[4];
    int xyz[4];
    int k;
    int j;
    float *corner;
    u32 *uv;
    u32 *p;

    for (j = 0; j < 2; j++) {
        float s = g_00412CC0[g_0045CFB0][j].size;

        quad[j][0][0] = -s;
        quad[j][0][1] = -s;
        quad[j][0][2] = 0.0f;
        quad[j][0][3] = 1.0f;
        quad[j][1][0] = -s;
        quad[j][1][1] = s;
        quad[j][1][2] = 0.0f;
        quad[j][1][3] = 1.0f;
        quad[j][2][0] = s;
        quad[j][2][1] = -s;
        quad[j][2][2] = 0.0f;
        quad[j][2][3] = 1.0f;
        quad[j][3][0] = s;
        quad[j][3][1] = s;
        quad[j][3][2] = 0.0f;
        quad[j][3][3] = 1.0f;
    }
    sun_point(sun, cam + 0x1C0);
    /* The billboard matrix: right, up, forward (to the camera's target), at the sun's point. */
    m4_unit(m);
    SUB_FIRST(fwd, (u8 *)PS2_PTR(g_0045D2C0) + 0x1D0, (u8 *)PS2_PTR(g_0045D2C0) + 0x1C0);
    v4_cross(m[0], fwd, g_00424D00);
    v4_cross(m[1], m[0], fwd);
    v4_normal(m[0], m[0]);
    v4_normal(m[1], m[1]);
    v4_normal(m[2], fwd);
    v4_copy(m[3], sun);
    m4_mul(screen, cam + 0x100, m);
    MUL_LOC(clip, cam + 0xC0, m);
    for (p = SP_PKT, k = 0; k < 2; k++) {
        p = put2(p, 0x1000000D, 0);                 /* DMA cnt, 13 quadwords */
        p = put2(p, 0x13000000, 0x5000000D);        /* FLUSHA, DIRECT */
        p = put_u64s(p, 0x302E400000008004ULL, 0x412);  /* GIF tag: 4 vertices, strip; ST RGBAQ XYZ2 */
        uv = g_00413920[0][0];
        corner = quad[k][0];
        for (j = 0; j < 4; corner += 4, uv += 4, j++) {
            st[3] = 1.0f;
            m4_apply(at, screen, corner);
            v4_div(at, at, at[3]);
            v4_ftoi4(xyz, at);
            m4_apply(edge, clip, corner);
            if (clipped(edge))
                out |= 1;
            flags = out & 7;
            p[0] = uv[0];
            p[1] = uv[1];
            p[2] = ((u32 *)st)[3];
            p[3] = 0;
            p[4] = g_00412CC0[g_0045CFB0][k].r;
            p[5] = g_00412CC0[g_0045CFB0][k].g;
            p[6] = g_00412CC0[g_0045CFB0][k].b;
            p[7] = g_00412CC0[g_0045CFB0][k].a;
            p[8] = xyz[0];
            p[9] = xyz[1];
            p[10] = xyz[2];
            if (flags != 0)
                p = put_flag(p, 0xFFFFFFFF);        /* no drawing */
            else
                p = put_flag(p, 0);
            out <<= 1;
        }
    }
    SP_PKT_SET(p);
}

/* 0x002E6280, 0xEC bytes, matching. Places the gate view's camera: record `o` (0x7A05A0) holds the path
 * entry (+8: eye x, y, z, target x, y, z, then two words), the camera object (+0xC), the offset
 * (+0x10) and the turn matrix (+0x14); eye (+0x1C0) and target (+0x1D0) = matrix x point +
 * offset; the two words go to +0x224 and +0x220. */
void func_002E6280(u8 *o)
{
    u8 *cam;
    float v[4];
    GateView *view;

    cam = (u8 *)PS2_PTR(*(u32 *)(o + 0xC));
    view = (GateView *)PS2_PTR(*(u32 *)(o + 8));
    v[0] = view->eye[0];
    v[1] = view->eye[1];
    v[2] = view->eye[2];
    v[3] = 0.0f;
    APPLY_LAST(v, PS2_PTR(*(u32 *)(o + 0x14)), v);
    ADD_FIRST(cam + 0x1C0, v, PS2_PTR(*(u32 *)(o + 0x10)));
    v[0] = view->target[0];
    v[1] = view->target[1];
    v[2] = view->target[2];
    v[3] = 0.0f;
    APPLY_MID(v, PS2_PTR(*(u32 *)(o + 0x14)), v);
    ADD_FIRST(cam + 0x1D0, v, PS2_PTR(*(u32 *)(o + 0x10)));
    *(float *)(cam + 0x224) = view->unknown_18;
    *(float *)(cam + 0x220) = view->unknown_1C;
}

/* 0x002E6410, 0xFC bytes, matching. Starts the gate view (field.c, a gate opening): clears 0x45D620 and the
 * record 0x7A05A0 (func_002E6370), sets up its camera object 0x7A0360 (func_0017A920,
 * func_002E63B0), the offset 0x7A0350 = `pos`, the path entry `entry` (0x20 bytes) of the file at
 * +0x18 (from its offset word +4), and the matrix 0x7A0310 turned about Y by `yaw`. */
void func_002E6410(float yaw, float *pos, int entry)
{
    u32 *o = g_007A05A0;
    u8 *file;
    void *m;

    g_0045D620 = 0;
    func_002E6370(o);
    o[3] = PS2_ADDR(g_007A0360);
    func_0017A920(g_007A0360);
    func_002E63B0((u8 *)PS2_PTR(o[3]));
    o[4] = PS2_ADDR(g_007A0350);
    v4_copy(g_007A0350, pos);
    file = (u8 *)PS2_PTR(o[6]);
    o[2] = PS2_ADDR(file + *(int *)(file + 4) + entry * 0x20);
    o[5] = PS2_ADDR(g_007A0310);
    m4_unit(g_007A0310);
    m = PS2_PTR(*(volatile ps2ptr *)&o[5]);     /* (read again, as the original) */
    m4_turn_y(m, m, yaw);
}

/* 0x002E6A70, 0x3C8 bytes, matching. Sets up 100 drops of kind `kind` in `d` (12 words each: head x, y, z,
 * w; tail x, y, z, w; the last tail y; speed factor; int phase i % 10; int state -2): random x, z
 * in a `size` square, y 600 above the camera's eye, the tail moved a random number of steps along
 * one of the 8 directions; then the two VU1 packets `pk` (0x660 bytes each: VIF UNPACK of 101
 * quadwords at 0x18, a GIF tag and the 100 tails). */
void func_002E6A70(float *d, u8 *pk, int kind, float size)
{
    int i, k, steps;
    Drop *p = (Drop *)d;
    DropPacket *q;
    u32 n;
    float move[4];
    int j;
    Drop *e;

    for (i = 0; i < 100; i++, p++) {
        p->head[0] = size / 65535.0f * (float)(rand16() % 0xFFFF) - 0.5f * size;
        p->head[2] = size / 65535.0f * (float)(rand16() % 0xFFFF) - 0.5f * size;
        p->head[1] = *(float *)((u8 *)PS2_PTR(g_0045D2C0) + 0x1C4) - 600.0f;
        p->head[3] = 1.0f;
        p->start_y = p->tail[1];         /* (the old tail y, as the original) */
        v4_copy(p->tail, p->head);
        n = 1320.0f / DROP_STEP;
        steps = n != 0 ? rand16() % n : 0;
        v4_scale(move, &g_007A05C0[i % 8], (float)(u32)steps * *(volatile float *)&g_00413C50[kind][0]);
        v4_add(p->tail, p->tail, move);
        p->speed = 1.0f + g_0045CFC0[kind] * ((float)(rand16() % 100) / 100.0f);
        p->phase = i % 10;
        p->state = -2;
    }
    for (k = 0; k < 2; k++) {
        q = &((DropPacket *)pk)[k];
        e = (Drop *)d;
        q->vif[0] = 0;
        q->vif[1] = 0;
        q->vif[2] = 0x11000000;                     /* FLUSH */
        q->vif[3] = 0x6C650018;                     /* UNPACK V4-32, 101 quadwords at 0x18 */
        q->tag = 0x3024C00000008064ULL;             /* GIF tag: 100 vertices */
        q->regs = 0x441;
        for (j = 0; j < 100; j++, e++)
            v4_copy(q->at[j], e->tail);
    }
}

/* 0x002E6E40, 0x564 bytes. Starts weather `kind` (0x45CFB8): the 8 fall directions (0x7A05C0)
 * random in the kind's x / z ranges (tables 0x413C60 / 0x413C70) with y 100, normalised (kind 1:
 * the first four turned 40 degrees about Y, the last four from kind 0's ranges plus 20); then per
 * view (2 with settings flag 2) the drops (0x45D630) and their packets (0x45D640), in a 3000 (kind
 * 0) or 1000 square; clears the sheltered flags 0x45D628. */
void func_002E6E40(int kind)
{
    float x_range, z_range, size;
    int i, views;

    g_0045CFB8 = kind;
    x_range = g_00413C60[kind].hi - g_00413C60[kind].lo;
    z_range = g_00413C70[kind].hi - g_00413C70[kind].lo;
    for (i = 0; i < 8; i++) {
        g_007A05C0[i].x = g_00413C60[g_0045CFB8].lo + x_range / 65535.0f * (float)(rand16() % 0xFFFF);
        g_007A05C0[i].y = 100.0f;
        g_007A05C0[i].z = g_00413C70[g_0045CFB8].lo + z_range / 65535.0f * (float)(rand16() % 0xFFFF);
        g_007A05C0[i].w = 0.0f;
        v4_normal(&g_007A05C0[i], &g_007A05C0[i]);
    }
    if (g_0045CFB8 == 1) {
        float turn[4][4];

        m4_unit(turn);
        m4_turn_y(turn, turn, 0.69813174f);
        for (i = 0; i < 4; i++)
            m4_apply(&g_007A05C0[i], turn, &g_007A05C0[i]);
        for (; i < 8; i++) {
            g_007A05C0[i].x = 20.0f + (g_00413C60[0].lo + x_range / 65535.0f * (float)(rand16() % 0xFFFF));
            g_007A05C0[i].y = 100.0f;
            g_007A05C0[i].z = 20.0f + (g_00413C70[0].lo + z_range / 65535.0f * (float)(rand16() % 0xFFFF));
            g_007A05C0[i].w = 0.0f;
            v4_normal(&g_007A05C0[i], &g_007A05C0[i]);
        }
    }
    if (g_0045CFB8 == 0)
        size = 3000.0f;
    else
        size = 1000.0f;
    views = (SET(0x200) & 2) ? 2 : 1;
    for (i = 0; i < views; i++) {
        g_0045D630[i] = PS2_ADDR(func_00102DB0(0x10, 0x12C0));
        g_0045D640[i] = PS2_ADDR(func_00102DB0(0x10, 0xCC0));
        func_002E6A70((float *)PS2_PTR(g_0045D630[i]), (u8 *)PS2_PTR(g_0045D640[i]), g_0045CFB8, size);
    }
    for (i = 0; i < 2; i++)
        g_0045D628[i] = 0;
}

/* Keeps `*x` between `lo` and `hi` (`size` apart). */
static inline void wrap_in(float *x, float lo, float hi, float size)
{
    if (*x < lo)
        *x += size;
    else if (*x > hi)
        *x -= size;
}

/* 0x002E7570, 0x524 bytes, matching. Moves the drops of each view by `dt`: the view's camera (0x73C480
 * list with settings flag 0x100000, else 0x5B4BC0 + p * 0x240); whether it is sheltered (a ray
 * from its target to as far again, then the map flag 0x100 at the points: func_00190610); the
 * drops' tails fall along their direction, heads and tails kept in the square around the point
 * ahead of the eye, heads 1200 above the ground; a tail 1200 below its start restarts at the head
 * and steps its state (down to -2 while sheltered, else up to / set to its phase). */
void func_002E7570(float dt)
{
    float cell[2];
    float move[4];
    float mid[4];
    float ahead[4];
    SkyRay ray;
    int i;
    float ground;
    float half;
    float x_lo;
    float x_hi;
    u8 *cam;
    Drop *d;
    int p;
    float z_lo;
    float z_hi;
    float size;
    float top;

    if (g_0045CFB8 == 0)
        size = 3000.0f;
    else
        size = 1000.0f;
    for (p = 0; p < 2; p++) {
        if (g_0045D630[p] != 0) {
            if (SET(0x200) & 0x100000)
                cam = (u8 *)PS2_PTR(g_0073C480[0]) + p * 0x240;
            else
                cam = g_005B4BC0[p];
            v4_sub(ahead, cam + 0x1D0, cam + 0x1C0);
            v4_add(ahead, cam + 0x1D0, ahead);
            func_00191200(cell, ahead);
            SW2E_PSET(ray.from, cam + 0x1D0);
            ray.radius = 30.0f;
            SW2E_PSET(ray.to, ahead);
            ray.who = 0;
            ray.range = 100.0f;
            func_001F3930((u8 *)&ray);
            if (func_0018C0E0(cell) != 0 && ray.result == 0) {
                if (func_00190610(ahead, 0x100) != 0 && func_00190610(cam + 0x1D0, 0x100) != 0)
                    g_0045D628[p] = 1;
                else
                    g_0045D628[p] = 0;
            } else {
                if (func_00190610(cam + 0x1D0, 0x100) != 0)
                    g_0045D628[p] = 1;
                else
                    g_0045D628[p] = 0;
            }
            d = (Drop *)PS2_PTR(g_0045D630[p]);
            v4_sub(mid, cam + 0x1D0, cam + 0x1C0);
            if (SET(0x200) & 0x100000)
                ground = *(float *)(func_001D7740(p) + 4);
            else
                ground = func_002E5C60((float *)(cam + 0x1C0));
            mid[1] = 0.0f;
            v4_normal(mid, mid);
            v4_scale(mid, mid, size);
            v4_add(mid, mid, cam + 0x1C0);
            half = 0.5f * size;
            x_lo = mid[0] - half;
            x_hi = mid[0] + half;
            top = ground - 1200.0f;
            z_lo = mid[2] - half;
            z_hi = mid[2] + half;
            for (i = 0; i < 100; i++, d++) {
                v4_scale(move, &g_007A05C0[i % 8], (d->speed * g_00413C50[g_0045CFB8][0]) * dt);
                v4_add(d->tail, d->tail, move);
                wrap_in(&d->head[0], x_lo, x_hi, size);
                wrap_in(&d->head[2], z_lo, z_hi, size);
                wrap_in(&d->tail[0], x_lo, x_hi, size);
                wrap_in(&d->tail[2], z_lo, z_hi, size);
                d->head[1] = ground - 1200.0f;
                if (d->tail[1] > 1200.0f + d->start_y) {
                    v4_copy(d->tail, d->head);
                    d->start_y = d->tail[1];
                    if (g_0045D628[p] != 0) {
                        if (d->state > -2)
                            d->state--;
                    } else if (SET(0x200) & 0x100000) {
                        if (d->phase > d->state)
                            d->state++;
                    } else {
                        d->state = d->phase;
                    }
                }
            }
        }
    }
}

/* Adds two words, or one, to the scratchpad packet. */
static inline void put_pair(u32 a, u32 b)
{
    u32 *p = SP_PKT;

    p[0] = a;
    p[1] = b;
    SP_PKT_SET(p + 2);
}

static inline void put_word(u32 a)
{
#ifdef SW2E_PC
    u32 *p = SP_PKT;

    SP_PKT_SET(p + 1);
    *p = a;
#else
    *(*(u32 **)0x70000158)++ = a;
#endif
}

/* 0x002E7D00, 0x9C bytes, matching. Uploads the two matrices `a` and `b` (16 words each) to VU1 address 0x10
 * (VIF UNPACK V4-32 of 8 quadwords). */
static void func_002E7D00(u32 *a, u32 *b)
{
    u32 *p;

    put_pair(0x10000008, 0);
    put_word(0x13000000);
    put_word(0x6C080010);
    p = SP_PKT;
    m4_copy(p, a);
    p += 16;
    m4_copy(p, b);
    SP_PKT_SET(p + 16);
}

/* 0x002E7DA0, 0x21C bytes, matching. Appends view `p`'s drop draws: for each of the kind's 4 (kind 0, table
 * 0x413C80, scale 3000) or 9 (table 0x413D10, scale 1000) tile offsets (kept at 0x45D648), the
 * camera matrices (+0x100, +0xC0) moved by the offset (func_002E7D00), a DMA ref of this frame's
 * drop packet (0x45D640[p] + 0x660 x 0x70000150), a FLUSH and an MSCAL. */
void func_002E7DA0(int p)
{
    float m[4][4];
    float clip[4][4];
    float screen[4][4];
    int t;
    int n;
    float move[4];
    float scale;

    if (g_0045CFB8 == 0) {
        scale = 3000.0f;
        g_0045D648 = PS2_ADDR(g_00413C80);
        n = 4;
    } else {
        scale = 1000.0f;
        g_0045D648 = PS2_ADDR(g_00413D10);
        n = 9;
    }
    for (t = 0; t < n; t++) {
        v4_scale(move, ((float (*)[4])PS2_PTR(g_0045D648))[t], scale);
        m4_unit(m);
        v4_add(m[3], m[3], move);
        MUL_MID(clip, (u8 *)PS2_PTR(g_0045D2C0) + 0xC0, m);
        MUL_LOC(screen, (u8 *)PS2_PTR(g_0045D2C0) + 0x100, m);
        func_002E7D00((u32 *)screen, (u32 *)clip);
        put_pair(0x30000066, g_0045D640[p] + SP_FRAME * 0x660);     /* DMA ref, 0x66 quadwords */
        put_word(0);
        put_word(0);
        put_pair(0x10000000, 0);                    /* DMA cnt, 0 quadwords */
        put_word(0x11000000);                       /* FLUSH */
        put_word(0x14000000);                       /* MSCAL 0 */
    }
}
