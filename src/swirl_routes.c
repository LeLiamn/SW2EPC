/*
 * swirl_routes.c - swirling ribbon effects (0x00219020-0x0021A318), unit group placement and a
 * screen effect release (0x002281B0, 0x002284E0), and field map route building
 * (0x0022A010-0x0022CC00).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SWIRL_ROUTES_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);

#define PI_F 3.1415927f

#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(int *)((u8 *)(p) + (o)))
#define F32(p, o) (*(float *)((u8 *)(p) + (o)))

/* The game's LCG random (scratchpad 0x7000015C): the new seed's high half. */
#define SW_SEED (*(u32 *)PS2_PTR(0x7000015C))
static inline u32 sw_rand16(void)
{
    SW_SEED = SW_SEED * 0x41C64E6D + 0x3039;
    return (SW_SEED >> 16) & 0xFFFF;
}

/* ======================================================================================== */
/* ---- ribbon effects (0x00219020-0x0021A318) ----
 *
 * Effect object (0x1D00 bytes, 4 at 0x740530, taken by func_00218F30):
 *   +0x04 ring head, +0x08 ring length (points), +0x0C in use, +0x10 effect kind, +0x14 kind record,
 *   +0x18 life (0..1), +0x1C life step, +0x20 fade start, +0x24 fade step, +0x28 speed,
 *   +0x2C rise speed, +0x30 turn speed (degrees), +0x34 radius, +0x38 texture frame, +0x3C frame
 *   step, +0x40 fade accumulator, +0x44 frame count, +0x48 unit (PS2 address), +0x4C unit node,
 *   +0x50 matrix (4 rows), +0x90 centre, +0xA0/+0xB0 the two edge points (local), +0xC0 ring of
 *   64 points, +0x4C0 + buffer * 0xC20 vertex buffers (GIF tag +0x10, 64 x 0x30-byte vertices at
 *   +0x20: STQ, RGBA, XYZW).
 * Kind record (0x80 bytes at 0x40DB50 + kind * 0x80): +0x00/+0x10 edge points, +0x20 colour,
 *   +0x2C fade amount, +0x30 count, +0x34 sub-steps, +0x38 texture, +0x44 animated, +0x48 frame
 *   step on, +0x4C frame speed, +0x50/+0x54 tilt X/Z (degrees), +0x58 rise, +0x5C rise accel,
 *   +0x60 speed, +0x64 accel, +0x68 turn, +0x6C turn accel, +0x70 radius, +0x74 start tilt Z,
 *   +0x78 fade start, +0x7C life.
 */

extern const u8 g_004260E0[], g_00426150[];   /* texture atlas rows and columns per texture */
extern const unsigned long long g_0040C3F0[];   /* TEX0 per texture */
extern u32 g_0045CDAC;                   /* free effect objects */
extern ps2ptr g_0045D2C0;                /* the camera */
#define SP_FRAME (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) the buffer being built */
#define SP_UNIT PS2_PTR(0x70000000)              /* (scratchpad) the identity matrix */

typedef struct {
    float edge[2][4];                    /* the ribbon's two edge points */
    int colour[4];                       /* +0x20 (the last: the fade amount) */
    u32 count;                           /* +0x30 */
    int steps;                           /* +0x34: sub-steps per frame */
    int tex;                             /* +0x38 */
    int unknown_3C[2];
    u32 animated;                        /* +0x44 */
    u32 frame_on;                        /* +0x48 */
    float frame_speed;                   /* +0x4C */
    float tilt_x, tilt_z;                /* +0x50 (degrees) */
    float rise, rise_accel;              /* +0x58 */
    float speed, accel;                  /* +0x60 */
    float turn, turn_accel;              /* +0x68 */
    float radius;                        /* +0x70 */
    float start_tilt;                    /* +0x74 */
    float fade_start;                    /* +0x78 */
    float life;                          /* +0x7C */
} SwirlKind;

typedef struct { float stq[4]; int colour[4]; float at[4]; } SwirlVertex;
typedef struct {
    u32 unknown_0[4];
    unsigned long long tag, regs;
    SwirlVertex v[64];
} SwirlBuffer;

typedef struct {
    int unknown_0;
    int head;                            /* +4: ring head */
    u32 length;                          /* +8: ring length (points) */
    int used;
    int kind;                            /* +0x10 */
    ps2ptr def;                          /* +0x14: SwirlKind */
    float life, life_step;               /* +0x18 */
    float fade_start, fade_step;         /* +0x20 */
    float speed, rise, turn, radius;     /* +0x28 */
    float frame, frame_step;             /* +0x38 */
    float fade;                          /* +0x40 */
    u32 frames;                          /* +0x44 */
    ps2ptr unit;                         /* +0x48 */
    int node;                            /* +0x4C */
    float m[4][4];                       /* +0x50 */
    float centre[4];                     /* +0x90 */
    float edge[2][4];                    /* +0xA0 */
    float ring[64][4];                   /* +0xC0 */
    SwirlBuffer buf[2];                  /* +0x4C0 */
} Swirl;
#define KIND(o) ((SwirlKind *)PS2_PTR((o)->def))
#define DEG(a) (PI_F * (a) / 180.0f)

#pragma push
#pragma always_inline on                 /* the vector helpers are inlined whatever their size */
#ifndef SW2E_PC
/* m4_apply and m4_mul with their arguments in the order this file's code needs. */
static inline void swirl_apply(const void *v, void *out, const void *m)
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

static inline void swirl_mul(void *out, const void *a, const void *b)
{
    void *o;
    const void *q;

    o = out;
    q = b;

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
        sqc2 vf9, 0(o)
        addi $7, $7, -1
        addi q, q, 16
        addi o, o, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#define APPLY(out, m, v) swirl_apply(v, out, m)
#define MUL(out, a, b) swirl_mul(out, a, b)
#else
#define APPLY(out, m, v) m4_apply(out, m, v)
#define MUL(out, a, b) m4_mul(out, a, b)
#endif

/* How many frames texture `tex`'s atlas has. */
static inline int tex_frames(int tex)
{
    int rows = g_004260E0[tex];
    int cols = g_00426150[tex];

    return cols * rows;
}

/* Puts the effect's two edge points, through its matrix, at the ring head. */
static inline void ring_push(Swirl *o)
{
    APPLY(o->ring[o->head], o->m, o->edge[0]);
    APPLY(o->ring[o->head + 1], o->m, o->edge[1]);
}

/* 0x00219020, 0x660 bytes, matching. Starts the `count` ribbons of effect kind `kind` (record `def`,
 * 0x40DB50 + kind * 0x80) round centre `pos` (the scratchpad's (0, 0, 0, 1) when null), spread
 * evenly round from a random angle; `unit` / `node` (or 0) is the unit the ribbons follow. Returns
 * 0 when there are fewer free effect objects than ribbons, else 1. */
/* The game's vector: its constant initialiser is copied once per member kind. */
typedef union {
    float f[4];
    __int128 q;
    struct { float x, y, z, w; } s;
    struct { float r, g, b, a; } c;
} Vec4;
int func_00219020(u8 *pos, u8 *unit, int node, u8 *kind_record, int kind)
{
#define DEF ((SwirlKind *)kind_record)
    float turn[4][4];
    Vec4 dir = { { 0.0f, 0.0f, 1.0f, 0.0f } };
    int ok = 1;
    float step;
    float angle;
    u32 v, j, i;
    Swirl *o;

    if (pos == 0)
        pos = (u8 *)PS2_PTR(0x70000030);
    if (DEF != 0) {
        step = 360.0f / (float)DEF->count;
        angle = (float)(sw_rand16() % 360);
        if (g_0045CDAC >= DEF->count) {
            for (i = 0; i < DEF->count; i++) {
                o = (Swirl *)PS2_PTR(func_00218F30());
                if (o == 0)
                    continue;
                o->head = 0x3E;
                o->length = 2;
                /* the edge points turned by the start tilt and the ribbon's angle */
                {
                    float t = DEG(DEF->start_tilt);

                    m4_turn_z(turn, SP_UNIT, t);
                    t = DEG(angle);
                    m4_turn_y(turn, turn, t);
                }
                APPLY(o->edge[0], turn, DEF->edge[0]);
                APPLY(o->edge[1], turn, DEF->edge[1]);
                /* matrix: centre + turned start vector * radius */
                v4_copy(o->centre, pos);
                m4_unit(o->m);
                m4_turn_y(turn, SP_UNIT, DEG(angle));
                APPLY(o->m[3], turn, dir.f);
                v4_scale(o->m[3], o->m[3], DEF->radius);
                v4_add(o->m[3], o->m[3], o->centre);
                o->kind = kind;
                o->def = PS2_ADDR(DEF);
                o->speed = DEF->speed;
                o->rise = DEF->rise;
                o->turn = DEF->turn;
                o->radius = DEF->radius;
                o->life = 0.0f;
                o->life_step = 0.02f / DEF->life;
                o->fade_start = DEF->fade_start / DEF->life;
                o->fade_step = (float)DEF->colour[3] * (o->life_step / (1.0f - o->fade_start));
                o->fade = 0.0f;
                o->unit = PS2_ADDR(unit);
                o->node = (u8)node;
                o->frames = tex_frames(DEF->tex);
                if (DEF->animated != 0) {
                    u32 n = o->frames;
                    int first = n != 0 ? sw_rand16() % n : 0;

                    o->frame = (float)first;
                } else {
                    o->frame = 0.0f;
                }
                if (DEF->frame_on != 0)
                    o->frame_step = DEF->frame_speed / 50.0f;
                /* per sub-step amounts */
                o->speed /= (float)DEF->steps;
                o->rise /= (float)DEF->steps;
                o->turn /= (float)DEF->steps;
                o->frame_step /= (float)DEF->steps;
                o->life_step /= (float)DEF->steps;
                ring_push(o);
                /* the colour of every vertex of both buffers */
                for (v = 0; v < 0x40; v++) {
                    for (j = 0; j < 4; j++) {
                        o->buf[0].v[v].colour[j] = ((int *)(kind_record + 0x20))[j];
                        o->buf[1].v[v].colour[j] = ((int *)(kind_record + 0x20))[j];
                    }
                }
                angle += step;
                if (!(angle < 180.0f))
                    angle -= 360.0f;
                if (unit != 0)
                    func_002405A0(unit[0x14E], (u8 *)o);
            }
        } else {
            ok = 0;
        }
    }
    return ok;
#undef DEF
}

/* 0x00219680, 0x4A0 bytes, matching. One frame of ribbon effect `o` in sub-steps: speeds and turn grow,
 * the centre turns round its axis and widens, the texture frame advances, the ring takes two new
 * points; then the effect ends past its life (func_00218FB0) or fades its vertices past the fade
 * start (alpha of the buffer being built = the other buffer's minus the faded amount). */
void func_00219680(u8 *effect)
{
    Swirl *o = (Swirl *)effect;
    SwirlKind *def;
    float turn[4][4];
    int i;
    u32 v;
    int alpha;

    if (o == 0)
        return;
    def = KIND(o);
    for (i = 0; i < def->steps; i++) {
        o->speed += def->accel / (float)def->steps;
        o->rise += def->rise_accel / (float)def->steps;
        o->turn += def->turn_accel / (float)def->steps;
        if (o->turn > 180.0f)
            o->turn -= 360.0f;
        else if (o->turn < -180.0f)
            o->turn += 360.0f;
        m4_turn_y(turn, SP_UNIT, DEG(o->turn));
        /* widen the circle by the speed */
        v4_sub(o->m[3], o->m[3], o->centre);
        v4_scale(o->m[3], o->m[3], (o->radius + o->speed) / o->radius);
        o->radius += o->speed;
        v4_add(o->m[3], o->m[3], o->centre);
        /* turn the matrix round the centre */
        v4_sub(o->m[3], o->m[3], o->centre);
        MUL(o->m, turn, o->m);
        v4_add(o->m[3], o->m[3], o->centre);
        if (KIND(o)->frame_on != 0) {
            o->frame += o->frame_step;
            if (o->frame > (float)tex_frames(def->tex))
                o->frame = 0.0f;
        }
        o->m[3][1] += o->rise;
        o->life += o->life_step;
        if (o->length < 0x40)
            o->length += 2;
        if (o->head == 0)
            o->head = 0x3E;
        else
            o->head -= 2;
        ring_push(o);
    }
    if (o->life > 1.0f) {
        func_00218FB0(PS2_ADDR(o));
    } else if (o->life > o->fade_start) {
        o->fade += o->fade_step;
        for (v = 0; v < 0x40; v++) {
            if (SP_FRAME == 0) {
                alpha = o->buf[1].v[v].colour[3] - (int)o->fade;
                alpha = alpha < 0 ? 0 : alpha;
                o->buf[SP_FRAME].v[v].colour[3] = alpha;
            } else {
                alpha = o->buf[0].v[v].colour[3] - (int)o->fade;
                alpha = alpha < 0 ? 0 : alpha;
                o->buf[SP_FRAME].v[v].colour[3] = alpha;
            }
        }
        o->fade -= (float)(int)o->fade;
    }
}

/* 0x00219B20, 0xB8 bytes, matching. Whether point `p` falls outside the view: x, y or z of p through the
 * camera's matrix (camera 0x45D2C0 + 0x180) outside [-w, w]. */
int func_00219B20(const float *p)
{
    float v[4];

    APPLY(v, (u8 *)PS2_PTR(g_0045D2C0) + 0x180, p);
    if (v[0] < -v[3] || !(v[0] <= v[3]))
        return 1;
    if (v[1] < -v[3] || !(v[1] <= v[3]))
        return 1;
    if (v[2] < -v[3] || !(v[2] <= v[3]))
        return 1;
    return 0;
}

#define PUT(v) (*p++ = (v))
#define PUTQ(v) (*(unsigned long long *)p = (v), p += 2)
#define VERTEX(b, k) ((SwirlVertex *)((u8 *)(b) + 0x20))[k]
#define COPY_WORD(to, from) (*(int *)&(to) = *(int *)&(from))
#define CAMERA ((u8 *)PS2_PTR(g_0045D2C0))
static inline u32 *put_m4(u32 *p, const void *m)
{
    u32 *next = p + 16;

    m4_copy(p, m);
    return next;
}

static inline u32 *put_v4(u32 *p, const void *v)
{
    u32 *next = p + 4;

    v4_copy(p, v);
    return next;
}

/* The depth words that follow the matrices. */
static inline u32 *put_depth(u32 *p, int z)
{
    PUT(z);
    PUT(z | 0x8000);
    PUT(0);
    PUT(0x3F800000);                         /* 1.0f */
    return p;
}

/* 0x00219BE0, 0x73C bytes, matching. Builds ribbon effect `o`'s draw packet at `p` (at least 3 ring points):
 * the vertex buffer of this frame (ring points as a strip, texture frame cells in u, the frame's
 * rows in v along the strip), a texture set-up, the camera matrices and the effect's own matrix
 * (tilts X/Z, placed between unit nodes 6 and 7 on the ground for node 0x2E, else through the unit
 * node's matrix, or at the centre without a unit), the depth, then a reference to the buffer.
 * Returns the address after the packet. */
u32 *func_00219BE0(u32 *p, u8 *effect)
{
    Swirl *o = (Swirl *)effect;
    float m[4][4];
    float half_way[4];
    float uv[2][2];
    int z;
    int col;
    int cols;
    int row;
    u32 k;
    float dv;
    u32 n;
    SwirlBuffer *buf;
    int rows;
    int tex;
    u32 head;
    int frame;
    SwirlKind *kind = KIND(o);

    cols = g_00426150[kind->tex];
    rows = g_004260E0[kind->tex];
    frame = (int)o->frame;
    col = frame % cols;
    row = frame / cols;
    uv[0][0] = (float)col / (float)cols;
    uv[0][1] = (float)row / (float)rows;
    uv[1][0] = (float)(col + 1) / (float)cols;
    uv[1][1] = (float)(row + 1) / (float)rows;
    n = o->length;
    if (n > 2) {
        buf = &o->buf[SP_FRAME];
        dv = (uv[1][1] - uv[0][1]) / (float)((int)(o->length - 2) / 2);
        m4_unit(m);
        if (KIND(o)->tilt_x > 0.0f || KIND(o)->tilt_x < 0.0f) {
            float a = DEG(KIND(o)->tilt_x);

            m4_turn_x(m, m, a);
        }
        if (KIND(o)->tilt_z > 0.0f || KIND(o)->tilt_z < 0.0f) {
            float a = DEG(KIND(o)->tilt_z);

            m4_turn_z(m, m, a);
        }
        if (o->unit != 0) {
            if (*(u8 *)&o->node == 0x2E) {
                /* half way between nodes 6 and 7, on the ground */
                float *a = func_0016A170(PS2_PTR(o->unit), 6) + 12;
                float *b = func_0016A170(PS2_PTR(o->unit), 7) + 12;

                v4_sub(half_way, b, a);
                v4_scale(half_way, half_way, 0.5f);
                a = func_0016A170(PS2_PTR(o->unit), 6) + 12;
                v4_add(m[3], half_way, a);
                m[3][1] = func_001F2B70((u8 *)m[3]);
            } else {
                float *a = func_0016A170(PS2_PTR(o->unit), *(u8 *)&o->node);

                MUL(m, a, m);
            }
        }
        /* the strip: ring points, s = column edge, t along the rows */
        head = o->head;
        for (k = 0; k < o->length; k++, head++) {
            float st[2];

            if (head >= 0x40)
                head = 0;
            COPY_WORD(VERTEX(buf, k).at[0], o->ring[head][0]);
            COPY_WORD(VERTEX(buf, k).at[1], o->ring[head][1]);
            COPY_WORD(VERTEX(buf, k).at[2], o->ring[head][2]);
            VERTEX(buf, k).at[3] = 1.0f;
            if ((k & 1) == 0)
                st[1] = uv[0][0];
            else
                st[1] = uv[1][0];
            st[0] = uv[0][1] + dv * (float)(k >> 1);
            COPY_WORD(VERTEX(buf, k).stq[0], st[1]);
            COPY_WORD(VERTEX(buf, k).stq[1], st[0]);
            VERTEX(buf, k).stq[2] = 1.0f;
            VERTEX(buf, k).stq[3] = 0.0f;
        }
        buf->tag = (unsigned long long)o->length | 0x302E400000008000ULL;
        buf->regs = 0x412;
        /* texture set-up */
        PUT(0x10000002);
        PUT(0);
        PUT(0x11000000);
        PUT(0x50000002);
        PUTQ(0x1000000000008001ULL);
        PUTQ(0xE);
        PUTQ(g_0040C3F0[KIND(o)->tex]);
        PUTQ(6);
        PUT(0x1000000D);
        PUT(0);
        PUT(0x11000000);
        PUT(0x6C0D0000);
        /* camera matrices, the effect's matrix, depth */
        if (o->unit != 0) {
            z = func_001CC6C0(0, m[3]);
            p = put_m4(p, CAMERA + 0x100);
            p = put_m4(p, CAMERA + 0xC0);
            p = put_m4(p, m);
            p = put_depth(p, z);
        } else {
            z = func_001CC6C0(0, o->centre);
            p = put_m4(p, CAMERA + 0x100);
            p = put_m4(p, CAMERA + 0xC0);
            p = put_v4(p, m[0]);
            p = put_v4(p, m[1]);
            p = put_v4(p, m[2]);
            p = put_v4(p, PS2_PTR(0x70000030));
            p = put_depth(p, z);
        }
        /* the vertex buffer by reference, then the end */
        PUT(0x300000C2);
        PUT(PS2_ADDR(buf));
        PUT(0);
        PUT(0);
        PUT(0x10000000);
        PUT(0);
        PUT(0);
        PUT(0x17000000);
    }
    return p;
}
#pragma pop

/* ======================================================================================== */
/* ---- unit group placement, screen effect release ---- */

/* 0x002281B0, 0x164 bytes, matching. Puts the 13 units of `group` (PS2 addresses, 0 = none) on base
 * `base`'s position for the first unit's side (func_00355BD0): same x, z for both position pairs,
 * map cells (/5000) and fine cells (/1000), movement cleared, flag 0x10 at +0x84 set; then
 * func_0028EFC0(0x7496F0). */
typedef struct { u8 x, y; } GridCell;
typedef struct { float x, z; } __attribute__((aligned(8))) GridPos;
typedef struct {
    u8 w0[0x28];
    GridPos pos, pos2;
    u32 w38, w3C;
    GridCell cell, to;
    u8 b44, b45;
    GridCell fine;
    u8 b48, b49;
    u8 w4A[0x3A];
    u32 flags;
} GridUnit;
extern int g_007496F0[];
void func_002281B0(u32 *group, u8 *base)
{
    GridCell cell;
    GridCell fine;
    GridPos p;
    u32 i;
    GridUnit *u;

    func_00355BD0(base, (float *)&p, *((u8 *)PS2_PTR(group[0]) + 0x79));
    cell.x = (int)p.x / 5000;
    cell.y = (int)p.z / 5000;
    fine.x = (int)p.x / 1000;
    fine.y = (int)p.z / 1000;
    for (i = 0; i < 13; i++) {
        u = (GridUnit *)PS2_PTR(group[i]);
        if (u != 0) {
            func_001F1910((u8 *)u);
            *(long long *)&u->pos = *(long long *)&p;
            *(long long *)&u->pos2 = *(long long *)&p;
            *(u16 *)&u->cell = *(u16 *)&cell;
            u->to.x = 0;
            u->to.y = 0;
            *(u16 *)&u->fine = *(u16 *)&fine;
            u->w38 = 0;
            u->w3C = 0;
            u->flags |= 0x10;
            u->b44 = 0;
            u->b45 = 0;
            u->b48 = 0;
            u->b49 = 0;
            func_001F1A30((u8 *)u);
            func_00354600((u8 *)u);
        }
    }
    func_0028EFC0(g_007496F0);
}

extern u32 g_0045D4A0;                   /* (small data) the lowest free index */
extern u32 g_0045CDB8;                   /* (small data) the free count */

/* 0x002284E0, 0xA0 bytes, matching. Frees screen effect object `o` (in-use word 0, lowest free index
 * 0x45D4A0, free count 0x45CDB8); a repeating one (+0x38) starts its kind (+0x34, record +0x30)
 * again with func_00228580 while its repeat time (+0x3C, step record +0x2C, end record +0x34) is
 * not over, else its time goes back to 0. */
#pragma push
#pragma opt_common_subs off
void func_002284E0(u8 *o)
{
    u32 def;
    u32 k;

    if (o == 0)
        return;
    U32(o, 0) = 0;
    k = U32(o, 4);
    if (!(g_0045D4A0 < k))
        g_0045D4A0 = k;
    g_0045CDB8 += 1;
    if (U32(o, 0x38) != 0) {
        def = U32(o, 0x30);
        if (F32(o, 0x3C) + F32((u8 *)PS2_PTR(def), 0x2C) < F32((u8 *)PS2_PTR(def), 0x34)) {
            func_00228580(S32(o, 0x34), def);
            F32(o, 0x3C) += F32((u8 *)PS2_PTR(U32(o, 0x30)), 0x2C);
            return;
        }
    }
    F32(o, 0x3C) = 0.0f;
}
#pragma pop

/* ======================================================================================== */
/* ---- field map routes (0x0022A010-0x0022CC00) ----
 *
 * Route work area `pf`: +0x00 map (PS2 address), +0x08 link list, +0x0C sorted list, +0x10 start
 * (x, z), +0x18 goal (x, z), +0x20/+0x24 first branch point / its node, +0x30.. links (0x10 each:
 * next, from node, to node, direction), nodes at +0x70, +0x100, +0x190, +0x220 (0x90 each) and the
 * branch node +0x2B0 (cell, first child, 1, then 0x10-byte children: next, cell entry, 0, 3).
 */

/* The order test the sorted list uses. */
#ifdef SW2E_PC
#define RT_CMP ((u8 *)PS2_PTR(0x00229F60))
#else
#define RT_CMP ((u8 *)func_00229F60)
#endif

/* The route work area. */
typedef struct {
    ps2ptr map;
    u32 w4;
    ps2ptr links;
    int sorted;
    float from[2], to[2];
    ps2ptr w20, w24;
    u32 pad28[2];
    u32 link[4][4];
    u32 node[6][0x24];
    u32 rec[0x80][4];                    /* the draw records of func_0022A200 */
    u32 wBD0[2];
} RtWork;

/* A step byte of a cell entry. */
typedef struct { u8 kind : 4, w4 : 3, on : 1; } RtStep;

/* A map cell (also read as one u16). */
typedef struct { u8 x, y; } RtCell;

extern int g_0042A290[];                 /* per direction: the province flag byte it needs (0-7, else none) */
extern int g_00429FD0[][0x10];           /* the turn table: the next direction by direction and step kind */
extern const u8 g_004251F0[];            /* per side: the flag bit of a link */

/* The cell record at map cell `c` (x, y bytes), 0 without one or outside the 32 x 32 grid. */
typedef struct { u32 w0; ps2ptr cells; } RtMap;
static inline u32 rt_cell(u8 *map, const u8 *c)
{
    RtMap *m = (RtMap *)map;

    if (c == 0 || c[0] < 0 || c[0] >= 0x20 || c[1] < 0 || !(c[1] < 0x20))
        return 0;
    return ((u32 *)PS2_PTR(m->cells))[c[0] + c[1] * 0x20];
}

/* The route query func_0018F1E0 takes (layout of the original's stack record). */
typedef struct {
    u32 side;
    u16 from;
    u16 to;
} RtQuery;

/* 0x00229FA0, 0x14 bytes, matching. Starts child `o` of a branch node (+4 the cell entry, +8 0, +0xC 3). */
static void func_00229FA0(u8 *o, int entry)
{
    S32(o, 4) = entry;
    S32(o, 8) = 0;
    S32(o, 0xC) = 3;
}

/* 0x0022A000, 0xC bytes, matching. Makes a node for cell record `v` (no child). */
static void func_0022A000(u32 *o, int v)
{
    o[0] = v;
    o[2] = 0;
#ifdef SW2E_PC
    o[1] = 0;                                /* (not set by the original: with no cell record its list
                                              * starts at whatever the stack holds) */
#endif
}

/* 0x0022A1F0, 0x10 bytes, matching. Sets link `o` (+4 from node, +8 to node, +0xC direction). */
static void func_0022A1F0(u32 *o, u32 *from, u32 *to, int dir)
{
    o[1] = PS2_ADDR(from);
    o[2] = PS2_ADDR(to);
    o[3] = dir;
}

/* 0x0022A010, 0xD0 bytes, matching. Makes branch node `node` for cell record `cell`: one child (after
 * +0x10, linked from +4) per cell entry (0x10 each) with a step of kind `kind` (0 = any) among
 * its four step bytes (+0xC, bit 7 = present, low nibble = kind). */
static void func_0022A010(u8 *node, int cell, int kind)
{
    u8 *c = (u8 *)PS2_PTR(cell);
    u32 i;
    u8 *e;
    u8 *link;
    u32 n;
    u32 j;
    int found;

    link = node + 4;
    U32(node, 0) = cell;
    U32(node, 8) = 1;
    n = *((u8 *)PS2_PTR(U32(c, 0)) + 0x1D);
    node += 0x10;
    for (i = 0; i < n; i++) {
        e = (u8 *)PS2_PTR(U32(c, 4)) + i * 0x10;
        found = 0;
        for (j = 0; j < 4; j++) {
            RtStep *s = (RtStep *)(e + 0xC + j);

            if (s->on == 0)
                break;
            if (kind == 0 || kind == s->kind) {
                found = 1;
                break;
            }
        }
        if (found) {
            func_00229FA0(node, PS2_ADDR(e));
            U32(link, 0) = PS2_ADDR(node);
            link = node;
            node += 0x10;
        }
    }
    U32(link, 0) = 0;
}

/* 0x0022A0E0, 0x3C bytes, matching. Makes branch node `node` for cell record `cell` with the single child
 * cell entry `entry`. */
void func_0022A0E0(u8 *node, int cell, int entry)
{
    u8 *child = node + 0x10;

    U32(node, 0) = cell;
    U32(node, 8) = 1;
    func_00229FA0(child, entry);
    U32(child, 0) = 0;
    U32(node, 4) = PS2_ADDR(child);
}

/* 0x0022A480, 0x160 bytes, matching. Whether link `link` (+4 edge, +0xC/+0xD point indices) can be used:
 * its first point must be reachable from the start (func_0018D500, remembered in the point's
 * flags +0xC: bit 0 tested, bit 1 reachable), its second must reach the goal (with radius 500).
 * The first usable point of an edge ending at node +0x220 is kept at +0x20/+0x24. */
typedef struct { float x, z; } __attribute__((aligned(8))) RoutePt;
typedef struct { ps2ptr w0, pt, w8; u32 flags; } RoutePoint;
typedef struct { ps2ptr w0, a, b; } RouteEdge;
typedef struct { ps2ptr map; u32 w4[3]; RoutePt from, to; ps2ptr pt, edge; } RouteFind;
typedef struct { ps2ptr from, to; u32 flags; float radius; } RouteKey;
typedef struct { u32 w0; ps2ptr edge; u32 w8; u8 ia, ib; } RouteLink;
int func_0022A480(u8 *pf, u8 *link)
{
    RoutePt pa;
    RoutePt pb;
    RouteKey ka;
    RouteKey kb;
    u8 *map;
    RouteEdge *edge;
    RoutePoint *a;
    RoutePoint *b;
    u32 f;
    RouteLink *l = (RouteLink *)link;
    RouteFind *r = (RouteFind *)pf;

    map = (u8 *)PS2_PTR(r->map);
    edge = (RouteEdge *)PS2_PTR(l->edge);
    a = (RoutePoint *)PS2_PTR(edge->a) + l->ia + 1;
    b = (RoutePoint *)PS2_PTR(edge->b) + l->ib + 1;
    f = a->flags;
    if ((f & 1) == 0) {
        *(long long *)&pa = *(long long *)PS2_PTR(a->pt);
        ka.from = PS2_ADDR(&r->from);
        ka.to = PS2_ADDR(&pa);
        ka.flags = 0;
#ifdef SW2E_PC
        ka.radius = 0.0f;                        /* (not set by the original; unused with flags 0) */
#endif
        if (func_0018D500(map, (u32 *)&ka) != 0)
            f = 2;
        a->flags = f | 1;
    }
    if ((f & 2) != 0) {
        f = b->flags;
        if (r->pt == 0) {
            if (edge->b == PS2_ADDR(pf + 0x220)) {
                r->pt = a->pt;
                r->edge = PS2_ADDR(edge);
            }
        }
        if ((f & 1) == 0) {
            *(long long *)&pb = *(long long *)PS2_PTR(b->pt);
            kb.from = PS2_ADDR(&pb);
            kb.to = PS2_ADDR(&r->to);
            kb.flags = 3;
            kb.radius = 500.0f;
            if (func_0018D500(map, (u32 *)&kb) != 0)
                f = 2;
            b->flags = f | 1;
        }
        return (f & 2) != 0;
    }
    return 0;
}

/* 0x0022A6B0, 0xC4 bytes, matching. Route nodes inside one cell `c`: +0x70 linked to +0x220 (link +0x30). */
void func_0022A6B0(int work, int c)
{
    RtWork *w = (RtWork *)PS2_PTR(work);
    u32 cell = rt_cell((u8 *)PS2_PTR(w->map), (u8 *)PS2_PTR(c));

    func_0022A000(w->node[0], (int)cell);
    func_0022A000(w->node[3], (int)cell);
    func_0022A1F0(w->link[0], w->node[0], w->node[3], 0);
    w->links = 0;
    w->sorted = 0;
    func_0022A200((int *)w, (u8 *)w->link[0]);
    w->sorted = func_00229E50(w->sorted, RT_CMP);
}

/* 0x0022A780, 0x17C bytes, matching. Sets up the route nodes for a one-step route `q` (side, from cell,
 * to cell): nodes +0x70/+0x190 on the from cell, +0x100/+0x220 on the to cell, links +0x30
 * (+0x70 -> +0x190), +0x40 (+0x100 -> +0x220), +0x50 (+0x70 -> +0x220, `dir`,
 * the only one on the list +8), then sorts (func_0022A200, func_00229E50). */
void func_0022A780(u8 *pf, u8 *q, int dir)
{
    RtWork *w = (RtWork *)pf;
    u32 from = rt_cell((u8 *)PS2_PTR(w->map), q + 4);
    u32 to = rt_cell((u8 *)PS2_PTR(w->map), q + 6);

    func_0022A000(w->node[0], (int)from);
    func_0022A000(w->node[1], (int)to);
    func_0022A000(w->node[2], (int)from);
    func_0022A000(w->node[3], (int)to);
    func_0022A1F0(w->link[0], w->node[0], w->node[2], 0);
    func_0022A1F0(w->link[1], w->node[1], w->node[3], 0);
    func_0022A1F0(w->link[2], w->node[0], w->node[3], dir);
    w->links = PS2_ADDR(w->link[2]);
    w->link[2][0] = 0;
    w->sorted = 0;
    func_0022A200((int *)w, (u8 *)w->link[0]);
    func_0022A200((int *)w, (u8 *)w->link[1]);
    w->sorted = func_00229E50(w->sorted, RT_CMP);
}

/* 0x0022A900, 0xC4 bytes, matching. Route nodes from cell `c` to the steps of kind `kind` (the branch node
 * +0x2B0). */
void func_0022A900(int work, int c, int kind)
{
    RtWork *w = (RtWork *)PS2_PTR(work);
    u32 cell = rt_cell((u8 *)PS2_PTR(w->map), (u8 *)PS2_PTR(c));

    func_0022A000(w->node[0], (int)cell);
    func_0022A010((u8 *)w->node[4], (int)cell, kind);
    func_0022A1F0(w->link[0], w->node[0], w->node[4], 0);
    w->links = 0;
    w->sorted = 0;
    func_0022A200((int *)w, (u8 *)w->link[0]);
    w->sorted = func_00229E50(w->sorted, RT_CMP);
}

/* Pushes link `n` on the list. */
/* (read through volatile: the original loads it again for the second link) */
#define VDIR (*(volatile int *)&dir[k])
static inline u32 *rt_push(RtWork *w, int n)
{
    u32 *l = w->link[n];

    l[0] = w->links;
    w->links = PS2_ADDR(l);
    return l;
}

/* 0x0022A9D0, 0x598 bytes. Follows the route `route` (side u32, from, to cells) from cell *pos
 * (at most 0x100 steps, func_0018F1E0) with two direction trackers (first starts at `first`)
 * until both are blocked, the goal is reached or a step needs a province flag (table 0x42A290,
 * mask byte 0x4251F0) the cell lacks; blocked trackers make branch nodes (func_0022A010). Then
 * sets up the six nodes at +0x70 (0x90 bytes each) and the links between them (list +8). Returns
 * 0 when nothing could be made (too many steps, or no step at all). */
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
int func_0022A9D0(u8 *pf, u8 *route, u16 *pos, int first)
{
    RtCell ends[2];
    RtCell next;
    u32 kind[2];                         /* (the second word unused) */
    int dir[2];
    int done[2];
    RtQuery q;
    RtWork *w = (RtWork *)pf;
    RtQuery *rt = (RtQuery *)route;
    u8 *map;
    u16 goal;
    int blocked;
    u32 steps;
    int ok;
    int need;
    int i;
    int n;
    int t;
    int d;
    u32 e2;
    u32 e;
    u32 *node;
    u32 *link;
    u32 c;
    u8 mask;
    int k;

    map = (u8 *)PS2_PTR(w->map);
    goal = rt->to;
    blocked = 0;
    steps = 0;
    *(u16 *)&ends[0] = rt->from;
    *(u16 *)&ends[1] = *pos;
    q.side = rt->side;
    q.from = *pos;
    q.to = goal;
    done[0] = 0;
    dir[1] = 0;
    done[1] = 0;
    dir[0] = first;
    ok = func_0018F1E0(map, &q, (u16 *)&next, kind);
    if (ok != 0) {
        mask = g_004251F0[0];
        do {
            if (steps > 0xFF)
                return 0;
            need = g_0042A290[first];
            c = rt_cell(map, (u8 *)&q.from);
            if (need >= 0 && need < 8 && (g_004251F0[0] & *(u8 *)PS2_PTR(need + c + 0x18)) == 0) {
                ok = 0;
                break;
            }
            blocked = 1;
            for (i = 0; i < 2; i++) {
                if (done[i] == 0) {
                    t = g_00429FD0[dir[i]][*(volatile u32 *)kind];
                    if (t >= 0 && t < 11) {
                        blocked = 0;
                        if (*(u16 *)&next != goal)
                            dir[i] = t;
                    } else {
                        func_0022A010((u8 *)w->node[i + 4], (int)c, (int)kind[0]);
                        done[i] = 1;
                    }
                }
            }
            if (blocked)
                break;
            if (*(u16 *)&next == goal)
                break;
            q.from = *(u16 *)&next;
            steps++;
            ok = func_0018F1E0(map, &q, (u16 *)&next, kind);
        } while (ok != 0);
    }
    if (ok != 0) {
        if (!blocked) {
            u32 a = rt_cell(map, (u8 *)&q.from);
            u32 b = rt_cell(map, (u8 *)&q.to);

            func_0022A000(w->node[2], (int)a);
            func_0022A000(w->node[3], (int)b);
        }
    } else {
        if (*(volatile u32 *)kind == 0)
            return 0;
        e2 = rt_cell(map, (u8 *)&q.from);
        for (i = 0; i < 2; i++) {
            if (done[i] == 0) {
                func_0022A010((u8 *)w->node[i + 4], (int)e2, (int)kind[0]);
                done[i] = 1;
            }
        }
    }
    w->links = 0;
    n = 0;
    for (k = 0; k < 2; k++) {
        e = rt_cell(map, (u8 *)&ends[k]);
        node = w->node[k];
        func_0022A000(node, (int)e);
        if (done[k] != 0) {
            d = dir[k];
            link = w->link[n++];
            link[0] = w->links;
            w->links = PS2_ADDR(link);
            func_0022A1F0(link, node, w->node[k + 4], d);
        } else {
            func_0022A1F0(rt_push(w, n), node, w->node[3], g_00429FD0[VDIR][*(volatile u32 *)kind]);
            d = VDIR;
            link = w->link[n + 1];
            n += 2;
            link[0] = w->links;
            w->links = PS2_ADDR(link);
            func_0022A1F0(link, node, w->node[2], d);
        }
    }
    w->sorted = 0;
    return 1;
}
#pragma pop

/* 0x0022AF70, 0x448 bytes, matching. Follows route `r` (+8 the goal cell, +0xA the side, +0xC its first cell
 * entry) at most 0x100 steps (func_0018F1E0) with one direction tracker until the goal, a step
 * that needs a province flag (table 0x42A290, mask 0x4251F0) the cell lacks, or a direction that
 * cannot turn it makes the branch node +0x2B0. Then sets up the start node +0x70 and its links
 * (to the branch node, or to the end nodes +0x220 / +0x190). Returns 0 when nothing came out. */
/* A route being followed: its cells, its side and its first cell entry (PS2 address). */
typedef struct { u32 w0, w4; u16 goal; u8 side, b; ps2ptr first; } RtRoute;
int func_0022AF70(u8 *pf, u8 *r)
{
    RtCell first;
    RtCell next;
    u32 kind[2];
    RtQuery q;
    RtWork *w = (RtWork *)pf;
    RtRoute *rt = (RtRoute *)r;
    u8 *map;
    u16 goal;
    int dir;
    int built;
    u32 steps;
    int ok;
    int need;
    int t;
    u32 c;
    u8 mask;

    map = (u8 *)PS2_PTR(w->map);
    dir = 0;
    built = 0;
    steps = 0;
    *(u16 *)&first = *(u16 *)((u8 *)PS2_PTR(rt->first) + 8);
    goal = rt->goal;
    q.side = rt->side;
    q.from = *(u16 *)&first;
    q.to = goal;
    ok = func_0018F1E0(map, &q, (u16 *)&next, kind);
    if (ok != 0) {
        mask = g_004251F0[0];
        do {
            need = g_0042A290[dir];
            if (steps > 0xFF)
                return 0;
            c = rt_cell(map, (u8 *)&q.from);
            if (need >= 0 && need < 8 && (mask & *(u8 *)PS2_PTR(need + c + 0x18)) == 0) {
                ok = 0;
                break;
            }
            t = g_00429FD0[dir][*(volatile u32 *)&kind[0]];
            if (t >= 0 && t < 11) {
                if (*(u16 *)&next != goal)
                    dir = t;
            } else {
                func_0022A010((u8 *)w->node[4], (int)c, (int)kind[0]);
                built = 1;
                break;
            }
            if (*(u16 *)&next == goal)
                break;
            q.from = *(u16 *)&next;
            steps++;
            ok = func_0018F1E0(map, &q, (u16 *)&next, kind);
        } while (ok != 0);
    }
    if (!built) {
        if (ok != 0) {
            u32 a = rt_cell(map, (u8 *)&q.from);
            u32 b = rt_cell(map, (u8 *)&q.to);

            func_0022A000(w->node[2], (int)a);
            func_0022A000(w->node[3], (int)b);
        } else {
            if (*(volatile u32 *)kind == 0)
                return 0;
            func_0022A010((u8 *)w->node[4], (int)rt_cell(map, (u8 *)&q.from), (int)kind[0]);
            built = 1;
        }
    }
    w->links = 0;
    func_0022A0E0((u8 *)w->node[0], (int)rt_cell(map, (u8 *)&first), rt->first);
    if (built) {
        w->link[0][0] = w->links;
        w->links = PS2_ADDR(w->link[0]);
        func_0022A1F0(w->link[0], w->node[0], w->node[4], dir);
        w->sorted = 0;
    } else {
        w->link[0][0] = w->links;
        w->links = PS2_ADDR(w->link[0]);
        func_0022A1F0(w->link[0], w->node[0], w->node[3], g_00429FD0[dir][kind[0]]);
        w->link[1][0] = w->links;
        w->links = PS2_ADDR(w->link[1]);
        func_0022A1F0(w->link[1], w->node[0], w->node[2], dir);
        w->sorted = 0;
    }
    return 1;
}

/* 0x0022C370, 0x320 bytes, matching. Plans route `r` on map `map` from point `from` to point `to` (x, z):
 * straight when both are in one cell, or one step apart, and nothing is in the way (radius 500,
 * func_0022B800); else builds the route nodes in a work area (one cell func_0022A6B0, no step
 * func_0022A900, one step func_0022A780, longer ones func_0022A9D0 when the cell has the
 * province flag the first direction needs) and finishes with func_0022B3C0. */
int func_0022C370(u8 *map, u8 *r, float *from, float *to)
{
    RtCell cf;
    RtCell ct;
    u32 kind;
    RtCell next;
    RtQuery q;
    RtWork w;
    RouteKey ka;
    RouteKey kb;
    u32 a;
    u32 b;
    int need;
    u32 c;

    cf.x = (int)from[0] / 5000;
    cf.y = (int)from[1] / 5000;
    ct.x = (int)to[0] / 5000;
    ct.y = (int)to[1] / 5000;
    w.map = PS2_ADDR(map);
    w.w4 = 0;
    *(long long *)w.from = *(long long *)from;
    *(long long *)w.to = *(long long *)to;
    a = *(u16 *)&cf;
    b = *(u16 *)&ct;
    if (a == b) {
        ka.from = PS2_ADDR(from);
        ka.to = PS2_ADDR(to);
        ka.flags = 1;
        ka.radius = 500.0f;
        if (func_0018D500(map, (u32 *)&ka) != 0) {
            func_0022B800((unsigned long long *)r, (unsigned long long *)to);
            return 1;
        }
        func_0022A6B0((int)PS2_ADDR(&w), (int)PS2_ADDR(&cf));
        return func_0022B3C0((u8 *)&w, (unsigned long long *)r);
    }
    q.side = r[10];
    q.from = a;
    q.to = b;
    if (func_0018F1E0(map, &q, (u16 *)&next, &kind) != 0) {
        if (*(u16 *)&next == b) {
            kb.from = PS2_ADDR(from);
            kb.to = PS2_ADDR(to);
            kb.flags = 1;
            kb.radius = 500.0f;
            if (func_0018D500(map, (u32 *)&kb) != 0) {
                func_0022B800((unsigned long long *)r, (unsigned long long *)to);
                return 1;
            }
            func_0022A780((u8 *)&w, (u8 *)&q, (int)kind);
            return func_0022B3C0((u8 *)&w, (unsigned long long *)r);
        }
        c = rt_cell(map, (u8 *)&cf);
        need = g_0042A290[kind];
        if (need < 0 || need >= 8 || (g_004251F0[0] & *(u8 *)PS2_PTR(need + 0x18 + c)) != 0)
            return func_0022A9D0((u8 *)&w, (u8 *)&q, (u16 *)&next, (int)kind) != 0
                   && func_0022B3C0((u8 *)&w, (unsigned long long *)r) != 0;
        return 0;
    }
    if (kind == 0)
        return 0;
    func_0022A900((int)PS2_ADDR(&w), (int)PS2_ADDR(&cf), kind);
    return func_0022B3C0((u8 *)&w, (unsigned long long *)r);
}

/* 0x0022C950, 0x84 bytes, matching. The distance between points a and b in the (x, z) plane (two floats
 * each). */
#pragma push
#pragma always_inline on
float func_0022C950(const float *a, const float *b)
{
    GridPos from = *(const GridPos *)a;
    float q[4];
    float p[4];

    p[0] = b[0];
    p[2] = b[1];
    q[0] = from.x;
    q[2] = from.z;
    return v_distxz(p, q);
}
#pragma pop

/* 0x0022C9E0, 0x224 bytes, matching. The next point of a route after cell entry `link` (PS2 address, +8 its
 * cell) toward direction byte *dir (low nibble, high nibble): unless the cell is blocked (bit
 * array map + 0xA0 by cell record index, records 0x88 bytes from map + 0x50), the step table
 * (map + 0xF4, 0x80 bytes per entry) gives the step (bit 0 = possible, bits 1-3 = which of the
 * entry's step bytes); the step function (table 0x42A2E0) moves to the next cell, whose entry
 * (bits 4-6 of the step byte) goes to out[0] and that index to byte 6 of out. Returns 1 then,
 * else 0. */
typedef struct { u8 lo : 4, hi : 4; } RtDir;
typedef struct { u8 on : 1, idx : 3, w4 : 4; } RtTurn;
typedef struct { ps2ptr fn; int arg; } RtMove;
extern RtMove g_0042A2E0[];              /* the step functions, with their argument */
int func_0022C9E0(u8 *map, int link, u8 *dir, int *out)
{
    RtCell xy;
    RtCell pos;
    u32 cell;
    u8 *l;
    u8 *base;
    u32 idx;
    u32 k;
    u32 row;
    RtTurn *t;
    u8 *e;
    u32 next;
    RtMove *m;

    l = (u8 *)PS2_PTR(link);
    *(u16 *)&xy = *(u16 *)(l + 8);
    cell = rt_cell(map, (u8 *)&xy);
    base = (u8 *)PS2_PTR(U32(PS2_PTR(cell), 0));
    idx = (u8)((link - S32(PS2_PTR(cell), 4)) / 16);
    row = *(u16 *)(base + 0x1E) + idx;
    k = (u8)(((int)cell - S32(map, 0x50)) / 0x88);
    if (((map[0xA0 + (k >> 3)] >> (k & 7)) & 1) != 0)
        return 0;
    t = (RtTurn *)&((u8 (*)[16][8])PS2_PTR(U32(map, 0xF4)))[row][((RtDir *)dir)->lo][((RtDir *)dir)->hi];
    if (t->on == 0)
        return 0;
    e = l + t->idx + 0xC;
    m = &g_0042A2E0[((RtStep *)e)->kind];
    *(u16 *)&pos = *(u16 *)(base + 4);
    next = ((int (*)(u8 *, u8 *, u8 *, int))PS2_FUNC(m->fn))(
               map, (u8 *)&pos, (u8 *)&pos, m->arg) == 0
           ? 0 : rt_cell(map, (u8 *)&pos);
    ((u8 *)out)[6] = ((RtStep *)e)->w4;
    out[0] = S32(PS2_PTR(next), 4) + ((u8 *)out)[6] * 0x10;
    return 1;
}
