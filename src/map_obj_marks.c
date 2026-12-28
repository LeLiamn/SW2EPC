/*
 * map_obj_marks.c - map object break-up and touch tests (0x00246C60-0x002470E0), the screen
 * projection of a unit's head (0x00247B90 / 0x00247E10), the per-screen marker sprites above
 * units (0x002493B0-0x0024AF80) and the item models' fading and drawing (0x0024C5C0 /
 * 0x0024CA80).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_MAP_OBJ_MARKS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
u8 *func_0014F810(u8 *m, u8 k);                  /* (model.c) a node's matrix for this frame */
float func_002BB7E0(float *half, float *d);      /* squared distance of d outside a box of half sizes */

/* Own functions used before their definition. */
int func_00247E10(float *out, float *in);

/* (small data) the camera; the break-up handlers by state (+0x67) */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;
#define CAM ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#define CAM g_0045D2C0
#endif
extern u32 g_0045CF38[2];
extern u32 g_00412C60[], g_00412C00[], g_00442C40[], g_00442C98[];
extern u32 g_00669F60[];
extern u8 g_0043D4E0[];

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

/* |x| */
#ifndef SW2E_PC
static inline float f_abs(float x)
{
    float r;

    asm volatile { abs.s r, x }
    return r;
}
#else
float fabsf(float x);
#define f_abs(x) fabsf(x)
#endif
#define SPAD_BUF (*(int *)PS2_PTR(0x70000150))             /* (scratchpad) the packet buffer in use */
#define ZERO_VEC 0x700000C0u                               /* (scratchpad) a zero vector */

/* Map object class tables, indexed by the object kind (func_001FF100(id, 0xB)). */
#define OBJ_FLAGS(kind) g_00412C60[kind]
#define OBJ_BREAK_FN(kind) g_00412C00[kind]
#define OBJ_AFTER_FN(kind) g_00442C40[kind]
#define OBJ_STATE_FN(n) g_0045CF38[n]

/* Whether a clip-space point is outside the -w..w box on x, y or z. */
static inline int clip_outside(const float *v)
{
    float w = v[3], x = v[0], y, z;

    if (x > w || x < -w)
        return 1;
    y = v[1];
    if (y > w || y < -w)
        return 1;
    z = v[2];
    if (z > w || z < -w)
        return 1;
    return 0;
}

/* The same test, low side first. */
static inline int clip_off(const float *v)
{
    float w = v[3], x = v[0], y, z;

    if (x < -w || x > w)
        return 1;
    y = v[1];
    if (y < -w || y > w)
        return 1;
    z = v[2];
    if (z < -w || z > w)
        return 1;
    return 0;
}

/* Returns 0 / 1 from its function: the world point `in` projected to the screen point `out` (camera
 * matrices +0xC0 clip and +0x100 screen, divided by w); 0 outside the clip box or more than 256 /
 * 112 pixels from the screen centre (2048, 2048). */
#define RETURN_PROJECTED(out, in, v)                    \
    do {                                                \
        v4_copy(v, in);                                 \
        m4_apply(v, CAM + 0xC0, v);                     \
        if (clip_outside(v))                            \
            return 0;                                   \
        m4_apply(out, CAM + 0x100, in);                 \
        {                                               \
            float q_ = 1.0f / (out)[3];                 \
                                                        \
            v4_scale(out, out, q_);                     \
        }                                               \
        if (256.0f < f_abs((out)[0] - 2048.0f))         \
            return 0;                                   \
        return !(112.0f < f_abs((out)[1] - 2048.0f));   \
    } while (0)

/* An item model (16 at 0x00753190). */
typedef struct {
    u8 other[0x150];
    float pos[4];                        /* +0x150 */
    u8 h160[4];
    u8 alpha;                            /* +0x164 */
    u8 h165[0xF];
    float y;                             /* +0x174 */
    u8 h178[8];
    float normal[4];                     /* +0x180 */
    u8 h190[8];
    float timer;                         /* +0x198 */
    u8 h19c;
    u8 kind, full_alpha;                 /* +0x19D */
    signed char shown : 1, flags : 7;    /* +0x19F */
} ItemModel;                             /* 0x1A0 bytes */

extern ItemModel g_00753190[0x10];
extern u32 g_00754FE0[];                 /* the items' glow records (PS2 addresses), or 0 */
extern float g_00574D90[4];              /* a colour (w: alpha) */
extern float g_004108D0[], g_00410900[], g_00410930[], g_00410940[], g_00410950[];
extern u8 g_00425CD0[], g_00425CD4[], g_00425CD8[];  /* the target gauges' colours */

/* Writes to the DMA chain (cursor in the scratchpad): one word, two words, `n` bytes left as they
 * are. */
#define DMA_PUT(v)                                      \
    do {                                                \
        u32 *w_ = PS2_LOADP(u32 *, PS2_PTR(0x70000158)); \
                                                        \
        PS2_STOREP(u32 *, PS2_PTR(0x70000158), w_ + 1); \
        w_[0] = (v);                                    \
    } while (0)
#define DMA_PUT2(a, b)                                  \
    do {                                                \
        u32 *w_ = PS2_LOADP(u32 *, PS2_PTR(0x70000158)); \
                                                        \
        w_[0] = (a);                                    \
        w_[1] = (b);                                    \
        PS2_STOREP(u32 *, PS2_PTR(0x70000158), w_ + 2); \
    } while (0)
#define DMA_SKIP(n) PS2_STOREP(u8 *, PS2_PTR(0x70000158), PS2_LOADP(u8 *, PS2_PTR(0x70000158)) + (n))

/* Sets item `k`'s glow strength. */
#define ITEM_GLOW_SET(k, v)                             \
    do {                                                \
        u32 g_ = g_00754FE0[k];                         \
                                                        \
        if (g_ != 0)                                    \
            *(float *)PS2_PTR(g_ + 0x2C) = (v);         \
    } while (0)

/* A marker sprite in a packet: its colour and its two corners (GS XYZ2). */
typedef struct {
    u64 tag[4], rgbaq, uv0, xyz0, uv1, xyz1, end;
} Mark;                                  /* 0x50 bytes */
typedef struct {
    u8 other[0x18650];
    struct {
        Mark feet, head, head2;
        Mark wide[2], narrow[2];         /* +0xF0, +0x190 the two banners' halves */
        u8 rest[0x20];
    } screen[2];
} MarkPacket;

extern u8 g_00732220[];                  /* the display state; +0x2E0 its two packets */
extern ps2ptr g_00732500[];              /* the same packets */
extern u8 g_00574DE0[][0x630];           /* the units */

/* Marker `m` of the screen whose markers start 0x18650 bytes after `b`. */
#define MARK_AT(b, m) (&((MarkPacket *)(b))->screen[0].m)

/* Hides marker `m` of screen `s` in both packets (`st`: the display state). */
#define MARK_HIDE(st, s, m)                                     \
    do {                                                        \
        u8 *b_ = PS2_LOADP(u8 *, (st) + 0x2E0);                 \
        int o_ = (s) * (int)sizeof(((MarkPacket *)0)->screen[0]);\
        Mark *k_;                                               \
                                                                \
        b_ += o_;                                               \
        k_ = MARK_AT(b_, m);                                    \
        k_->xyz0 = 0;                                           \
        k_->xyz1 = 0;                                           \
        b_ = PS2_LOADP(u8 *, (st) + 0x2E4);                     \
        b_ += o_;                                               \
        k_ = MARK_AT(b_, m);                                    \
        k_->xyz0 = 0;                                           \
        k_->xyz1 = 0;                                           \
    } while (0)

/* The GS XYZ2 value of point `point` (12.4 fixed point for x and y, integer z). */
static inline u64 gs_xyz2(const float *point)
{
    int i[4], *o = i;
    const float *p = point;

#ifndef SW2E_PC
    asm {
        .set noreorder
        lqc2 vf1, 0(p)
        vftoi4.xyzw vf2, vf1
        sqc2 vf2, 0(o)
        .set reorder
    }
#else
    v4_ftoi4(o, p);
#endif
    i[2] >>= 4;
    return (long long)i[0] | (long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* The RGBAQ value of the colour `rgb` (0xBBGGRR) with alpha `a`, q 1.0. */
#define GS_RGBAQ(rgb, a) ((u64)(long long)(a) << 24 | ((u64)(rgb) | (u64)0x3F800000 << 32))

/* Places the 38.4 x 24 marker `k` centred on the screen point `pos` (changed), its alpha
 * following `step` (0-10). */
#define MARK_PLACE(k, pos, step)                        \
    do {                                                \
        int a_ = ((step) << 7) / 10;                    \
        Mark *m_ = (k);                                 \
                                                        \
        (pos)[0] = (pos)[0] - 19.2f;                    \
        (pos)[1] = (pos)[1] - 12.0f;                    \
        m_->xyz0 = gs_xyz2(pos);                        \
        (pos)[0] = (pos)[0] + 38.4f;                    \
        (pos)[1] = (pos)[1] + 24.0f;                    \
        m_->xyz1 = gs_xyz2(pos);                        \
        m_->rgbaq = GS_RGBAQ(0x808080, a_);             \
    } while (0)

/* Whether unit `k` is one of the 15 lower ones (0x7A-0x88). */
static inline int is_low_unit(u32 k)
{
    return k >= 0x7A && k < 0x89;
}

/* 0x00246C60, 0x208 bytes, matching. Breaks map object `o` (id +0x54): ends its battle objects, runs its
 * state's handler (gp table 0x0045CF38 by +0x67), marks it broken (+0x69 |= 7), then for a real
 * id runs its kind's break handler (0x00412C00: object, `pos` or a zero vector, `unit`'s position
 * or a zero vector, kind, id) and after-break handler (0x00442C40), and on kind flags 0x20 / 0x40
 * the break sound / effect at the centre of its box. `unit` and `pos` are PS2 addresses (0 =
 * none). Kind flag 0x8000 uses the object's second id. */
void func_00246C60(u8 *o, u32 unit, u32 pos)
{
    u32 id = *(u16 *)(o + 0x54), kind, flags, fn;
    u8 *parts = func_001FF140(id);
    float centre[4];

    kind = func_001FF100(id, 0xB) & 0xFF;
    flags = OBJ_FLAGS(kind);
    id = (flags & 0x8000) == 0 ? id : func_001FF120(id);
    id = (u16)id;
    func_002457D0(PS2_ADDR(o));
    fn = OBJ_STATE_FN(o[0x67]);
    if (fn != 0)
        ((void (*)(u8 *))PS2_FUNC(fn))(o);
    o[0x69] |= 7;
    if ((u16)id != 0xFFFF) {
        fn = OBJ_BREAK_FN(kind);
        if (fn != 0)
            ((void (*)(u8 *, u32, u32, int, int))PS2_FUNC(fn))(o, pos == 0 ? ZERO_VEC : pos,
                                                               unit == 0 ? ZERO_VEC : unit + 0x90,
                                                               (int)kind, (int)id);
        fn = OBJ_AFTER_FN(kind);
        if (fn != 0)
            ((void (*)(u8 *, u32, u32))PS2_FUNC(fn))(o, unit, pos);

        /* the centre of the object's box, in the world */
        v4_lerp(centre, parts + 0x10, parts + 0x20, 0.5f);
        m4_apply(centre, o, centre);
        if (flags & 0x20)
            func_00246470((int)id, PS2_ADDR(centre));
        if (flags & 0x40)
            func_00246570((int)id, PS2_ADDR(centre));
    }
}

/* The after-break handler of map object kind 0x16 + k. */
static inline u32 part_after_fn(u8 k)
{
    return g_00442C98[k];
}

/* 0x00246E70, 0x1E4 bytes, matching. Touch test of map object `o` against the point `pos`: for each part
 * record of the object's second id (count +4, records from +0x30, next by func_001FF230), the
 * point is brought into the object's frame (turned by -yaw +0x50 about Y) and, when it is within
 * 100 units of the part's box, the part's battle objects end and the kind 0x16 after-break
 * handler runs (object, record, index). */
void func_00246E70(u8 *o, float *pos)
{
    u32 second, n, i, fn, id = *(u16 *)(o + 0x54);
    float m[4][4], half[4], c[4], d[4];
    u8 *parts, *rec, *obj;

    second = (u16)func_001FF120(id);
    func_001FF140(id);
    parts = func_001FF140(second);
    m4_turn_y(m, PS2_PTR(0x70000000), -*(float *)(o + 0x50));
    n = *(u16 *)(parts + 4);
    i = 0;
    rec = parts + 0x30;
    for (; i < n; i++, rec = func_001FF230(rec)) {
        obj = func_00207DC0(*(u16 *)rec);
        if (obj != 0) {
            v4_sub(half, obj + 0x10, obj);
            v4_scale(half, half, 0.5f);
            m4_apply(c, o, rec + 0x10);
            v4_sub(d, pos, c);
            m4_apply(d, m, d);
            if (func_002BB7E0(half, d) < 10000.0f) {
                func_00245960(PS2_ADDR(o), PS2_ADDR(rec));
                {
                    int k = 0;

                    fn = part_after_fn(k);
                }
                if (fn != 0)
                    ((void (*)(u8 *, u8 *, u32))PS2_FUNC(fn))(o, rec, i);
            }
        }
    }
}

/* 0x002470E0, 0x168 bytes, matching. Breaks map object `o` with its effects: releases its effect layers
 * (+0x5A, one per part, unless 0xFF), breaks it (func_00246C60), and when its kind holds an item
 * (func_001FF100(id, 9)) drops it at the centre of the object's box and starts its item effect;
 * with settings flag 8 (0x00669F60) also runs func_002F0490. */
void func_002470E0(u8 *o, u32 unit, u32 pos)
{
    u32 id = *(u16 *)(o + 0x54), item, layer, i;
    u8 *parts;

    item = func_001FF100(id, 9) & 0xFF;
    layer = o[0x5A];
    parts = func_001FF140(id);
    if (layer < 0xFF) {
        for (i = 0; i < *(u16 *)(parts + 2); i++)
            func_002AF120(layer + i);
    }
    func_00246C60(o, unit, pos);
    func_0018F1C0();
    if (item != 0) {
        float centre[4];

        v4_lerp(centre, parts + 0x10, parts + 0x20, 0.5f);
        m4_apply(centre, o, centre);
        func_0024D070((int)item - 1, (u32 *)centre);
        func_002456C0(PS2_ADDR(o), PS2_ADDR(g_0043D4E0), 0);
    }
    if (g_00669F60[0] & 8)
        func_002F0490(o);
}

/* 0x00247B90, 0x280 bytes, matching. Projects the point `h` units above node 10 (the head?) of `unit`'s
 * model (+0x11C) onto screen `screen` into `out` (func_00247E10). Returns 0 for a unit in state
 * 60 or more (+0x118), without a model, hidden on that screen (+0x198 bit 6 / 7) or off screen. */
int func_00247B90(float h, int screen, float *out, u8 *unit)
{
    float v[4];
    u8 *m;

    if (*(int *)(unit + 0x118) >= 60)
        return 0;
    if (*(u32 *)(unit + 0x11C) == 0)
        return 0;
    if (screen == 0) {
        if (BIT(unit, 0x198, 6))
            return 0;
    } else if (screen == 1) {
        if (BIT(unit, 0x198, 7))
            return 0;
    }
    out[0] = 0.0f;
    out[1] = -h;
    out[2] = 0.0f;
    out[3] = 0.0f;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    m = (u8 *)func_0014F810(PS2_LOADP(u8 *, unit + 0x11C), 10);
    m4_apply(v, m, v);
    v4_add(out, out, v);
    RETURN_PROJECTED(out, out, v);
}

/* 0x00247E10, 0x18C bytes, matching. Projects the world point `in` to the screen point `out` (camera
 * matrices +0xC0 clip and +0x100 screen, divided by w). Returns 0 when the point is outside the
 * clip box or more than 256 / 112 pixels from the screen centre (2048, 2048). */
int func_00247E10(float *out, float *in)
{
    float v[4];

    RETURN_PROJECTED(out, in, v);
}

/* 0x002493B0, 0x2B4 bytes, matching. The marker sprite of screen `screen` (+0x18650) 100 units above the
 * feet of unit `unit` (index, 0x00574DE0 + unit * 0x630, position +0x90), fading with `step`;
 * step 1 or an off-screen unit hides it. */
void func_002493B0(int screen, int unit, int step)
{
    u8 *st = g_00732220;
    MarkPacket *pk = PS2_LOADP(MarkPacket *, &g_00732500[SPAD_BUF]);
    float h = 100.0f;

    if ((u8)step == 1) {
        MARK_HIDE(st, screen, feet);
    } else {
        float pos[4], in[4];

        v4_copy(in, g_00574DE0[(u8)unit] + 0x90);
        in[1] = in[1] - h;
        if (func_00247E10(pos, in) == 0)
            MARK_HIDE(st, screen, feet);
        else
            MARK_PLACE(&pk->screen[screen].feet, pos, (u8)step);
    }
}

/* 0x00249810, 0x2C0 bytes, matching. The marker sprite of screen `screen` (+0x186A0) above the head of
 * unit `unit` (100 units, 40 for units 0x7A-0x88), fading with `step`; step 1 or an off-screen
 * unit hides it. */
void func_00249810(int screen, int unit, int step)
{
    u8 *st = g_00732220;
    MarkPacket *pk = PS2_LOADP(MarkPacket *, &g_00732500[SPAD_BUF]);
    float h = 100.0f, pos[4];

    step = (u8)step;
    if (step == 1) {
        MARK_HIDE(st, screen, head);
    } else {
        unit = (u8)unit;
        if (is_low_unit(unit))
            h = 40.0f;
        if (func_00247B90(h, screen, pos, g_00574DE0[unit]) == 0)
            MARK_HIDE(st, screen, head);
        else
            MARK_PLACE(&pk->screen[screen].head, pos, step);
    }
}

/* 0x00249AF0, 0x290 bytes, matching. The marker sprite of screen `screen` (+0x186F0) 100 units above the
 * head of unit `unit`, fading with `step`; step 1 or an off-screen unit hides it. */
void func_00249AF0(int screen, int unit, int step)
{
    u8 *st = g_00732220;
    MarkPacket *pk = PS2_LOADP(MarkPacket *, &g_00732500[SPAD_BUF]);
    float h = 100.0f, pos[4];

    step = (u8)step;
    if (step == 1) {
        MARK_HIDE(st, screen, head2);
    } else {
        if (func_00247B90(h, screen, pos, g_00574DE0[(u8)unit]) == 0)
            MARK_HIDE(st, screen, head2);
        else
            MARK_PLACE(&pk->screen[screen].head2, pos, step);
    }
}

/* 0x00249D80, 0x4E4 bytes, matching. The two-sprite banner of screen `screen` above `unit`'s head (model
 * +0x114 height +0x84 times 0.3): steps 0-19 grow it in (scale 2 down to 1, rising 30 units,
 * fading in), steps 20-79 hold it (rising 6 units), steps 80-99 fade it out (rising 6 more).
 * `big` picks the wide banner (+0x18740 / +0x18790, 64 + 104 wide) instead of the narrow one
 * (+0x187E0 / +0x18830, 64 + 80 wide). Returns 0 when the unit is off screen. */
int func_00249D80(int screen, u8 *unit, int step, int big)
{
    MarkPacket *pk = PS2_LOADP(MarkPacket *, &g_00732500[SPAD_BUF]);
    float left, top, hh, h, scale, t, w, pos[4], q[4];
    int alpha;
    Mark *m;

    w = *(float *)(PS2_LOADP(u8 *, unit + 0x114) + 0x84);
    h = 0.3f * w;
    if (step < 20) {
        t = (float)step / 20.0f;
        scale = 1.0f + (1.0f - t);
        h = 0.0f + h - 30.0f * (1.0f - t);
        alpha = (int)(128.0f * t);
    } else if (step < 80) {
        t = (float)(step - 20) / 60.0f;
        alpha = 0x80;
        h = 0.0f + h + 6.0f * t;
        scale = 1.0f;
    } else {
        t = (float)(step - 80) / 20.0f;
        h = 0.0f + (6.0f + h) + 6.0f * t;
        scale = 1.0f;
        alpha = (int)(128.0f * (1.0f - t));
    }
    if (func_00247B90(h, screen, pos, unit) == 0)
        return 0;

    if (big)
        w = 168.0f * scale;              /* the whole banner's width */
    else
        w = 144.0f * scale;
    hh = 32.0f * scale;                  /* its height */
    left = 0.5f * -w;
    top = 0.5f * -hh;

    /* the left sprite, 64 wide */
    if (big)
        m = &pk->screen[screen].wide[0];
    else
        m = &pk->screen[screen].narrow[0];
    m->rgbaq = GS_RGBAQ(0x808080, alpha);
    v4_copy(q, pos);
    q[0] = q[0] + left;
    q[1] = 0.0f + q[1] + 1.1666666f * (0.5f * top);
    m->xyz0 = gs_xyz2(q);
    q[0] = 0.0f + q[0] + 64.0f * scale;
    q[1] = 0.0f + q[1] + 1.1666666f * (0.5f * hh);
    m->xyz1 = gs_xyz2(q);
    left = 0.0f + left + 64.0f * scale;

    /* the right sprite, from 64 on */
    if (big)
        m = &pk->screen[screen].wide[1];
    else
        m = &pk->screen[screen].narrow[1];
    m->rgbaq = GS_RGBAQ(0x808080, alpha);
    v4_copy(q, pos);
    q[0] = q[0] + left;
    q[1] = 0.0f + q[1] + 1.1666666f * (0.5f * top);
    m->xyz0 = gs_xyz2(q);
    if (big)
        q[0] = 0.0f + q[0] + 104.0f * scale;
    else
        q[0] = 0.0f + q[0] + 80.0f * scale;
    q[1] = 0.0f + q[1] + 1.1666666f * (0.5f * hh);
    m->xyz1 = gs_xyz2(q);
    return 1;
}

/* 0x0024AF80, 0x3A4 bytes, matching. The life bar of a target gauge (state 0x00732508, records of 0x5D0
 * bytes in the packet buffer in use) at the screen point `pos`: a dark 3-pixel frame
 * 0.8 * (4 + max * 0.15) wide (+0x40..+0x70) and the bar 0.8 * value * 0.15 wide (at least 1)
 * in colour `colour` (0-2: the RGB triples at 0x00425CD0, else the PS2 address of a triple),
 * with alpha `alpha`. Nothing for value 0. */
void func_0024AF80(u32 colour, int value, int max, float *pos, u32 alpha)
{
    int *st = (int *)&g_00732500[2];
    u8 *pk = PS2_LOADP(u8 *, &g_00732500[SPAD_BUF]);
    float frame = 150.0f * (float)max / 1000.0f;
    float bar = 150.0f * (float)value / 1000.0f;

    if (value != 0) {
        u8 *rec = pk + *st * 0x5D0;
        u64 *a = (u64 *)(rec + 0x20), *b = (u64 *)(rec + 0x80);
        float q[4], w;
        u64 dark;
        u8 *c;

        /* the frame: four corners of a quad */
        v4_copy(q, pos);
        frame = 0.8f * (4.0f + frame);
        q[0] = 0.0f + q[0] - 0.5f * frame;
        a[4] = gs_xyz2(q);
        q[0] = q[0] + frame;
        a[6] = gs_xyz2(q);
        q[0] = q[0] - frame;
        q[1] = q[1] + 3.0f;
        a[8] = gs_xyz2(q);
        q[0] = q[0] + frame;
        a[10] = gs_xyz2(q);
        dark = GS_RGBAQ(0x080808, (int)((alpha & 0xFF) >> 1));
        a[3] = dark;
        a[5] = dark;
        a[7] = dark;
        a[9] = dark;

        /* the bar */
        if (colour == 0)
            c = g_00425CD0;
        else if (colour == 1)
            c = g_00425CD4;
        else if (colour == 2)
            c = g_00425CD8;
        else
            c = (u8 *)PS2_PTR(colour);
        b[4] = (u64)(u8)alpha << 24 | ((u64)c[0] | (u64)c[1] << 8 | (u64)c[2] << 16) | (u64)0x3F800000 << 32;
        v4_copy(q, pos);
        q[0] = 0.0f + q[0] - 0.5f * frame;
        q[0] = q[0] + 1.6f;
        q[1] = q[1] + 1.0f;
        b[6] = gs_xyz2(q);
        q[0] = q[0] + f_max(1.0f, 0.8f * bar);
        q[1] = q[1] + 1.0f;
        b[8] = gs_xyz2(q);
    }
}

/* 0x0024C5C0, 0x4BC bytes, matching. Draw pass of the 16 item models (0x00753190, 0x1A0 bytes each, drawn
 * when +0x19F bit 0 is set): sets the light direction from the camera's look (+0x1C0 to +0x1D0,
 * at 0x004108D0, func_0014FB30), then for each item on screen (camera +0x140 clip) sends its
 * shadow colour (alpha from func_001BE7C0 of its depth and `far`), fades it beyond 7000 units
 * (alpha +0x164 from +0x19E, glow strength +0x2C of its glow record), picks its lighting (kind
 * 0x16 +0x19D: a pulsing light from its timer +0x198) and draws it (func_0014F970). Items
 * off screen, or nearer than 400 with camera flag +0x230 bit 1, get glow strength 0. */
void func_0024C5C0(float far)
{
    float view[4], d[4], v[4];
    int k;
    ItemModel *it;

    {
        u8 *from = CAM + 0x1C0, *to = CAM + 0x1D0;

        v4_sub(d, to, from);
    }
    v4_normal(g_004108D0, d);
    func_0014FB30((unsigned char *)g_004108D0, (unsigned char *)g_00410900, g_00410930);
    for (it = g_00753190, k = 0; k < 0x10; k++, it++) {
        float z;

        if (!it->shown)
            continue;
        m4_apply(v, CAM + 0x140, it->pos);
        if (clip_off(v)) {
            ITEM_GLOW_SET(k, 0.0f);
            continue;
        }
        m4_apply(view, CAM, it->pos);
        z = view[2];
        if (BIT(CAM, 0x230, 1) && z < 400.0f) {
            ITEM_GLOW_SET(k, 0.0f);
            continue;
        }

        /* the shadow colour */
        {
            float a = func_001BE7C0(z, far);

            DMA_PUT2(0x10000001, 0);
            DMA_PUT(0);
            DMA_PUT(0x6C010001);
            g_00574D90[3] = a;
            v4_ftoi4(PS2_LOADP(u8 *, PS2_PTR(0x70000158)), g_00574D90);
            DMA_SKIP(16);
        }

        /* the fade with distance */
        if (7000.0f < z) {
            float t = 1.0f - (z - 7000.0f) / 3000.0f, f = 128.0f * t;
            u8 a = it->full_alpha;

            a = (u8)f > a ? a : (u8)f;
            it->alpha = a;
            ITEM_GLOW_SET(k, t);
        } else {
            it->alpha = it->full_alpha;
            ITEM_GLOW_SET(k, 1.0f);
        }

        if (it->kind == 0x16) {
            int n = (int)it->timer & 0x7F;

            if (n >= 0x40)
                n = 0x7F - n;
            g_00410940[0] = (float)(n * 2 + 0x20);
            func_0014FC40((const unsigned int *)g_00410940);
        } else {
            func_0014FC40((const unsigned int *)g_00410930);
        }
        func_0014F970((u8 *)it);
    }
}

/* m4_mul with its arguments evaluated first to last (this file is SW2E_ASM_OUT_LAST). */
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

/* 0x0024CA80, 0x3CC bytes, matching. Sends the glow quad of each item model on screen (camera +0x140
 * clip): a matrix with rows a = n x (0, 0, 1), n (+0x180), b = a x n scaled by 22.5, placed at
 * (+0x150, +0x174, +0x158), then the colour 0x00574D90 at full alpha with the item's alpha
 * (+0x164) / 128 in z, as a VU1 batch on the DMA chain. */
void func_0024CA80(void)
{
    float pos[4], v[4], side[4], up[4], s[4][4], r[4][4], a;
    int k;
    ItemModel *it = g_00753190;

    for (k = 0; k < 0x10; k++, it++) {
        if (!it->shown)
            continue;
        m4_apply(v, CAM + 0x140, it->pos);
        if (clip_off(v))
            continue;
        v4_copy(pos, it->pos);
        pos[1] = it->y;
        a = (float)it->alpha;

        /* the frame of the item's normal, scaled by 22.5 */
        m4_unit(s);
        s[2][2] = 22.5f;
        s[1][1] = 22.5f;
        s[0][0] = 22.5f;
        v4_cross(side, it->normal, g_00410950);
        v4_cross(up, side, it->normal);
        up[3] = 0.0f;
        side[3] = 0.0f;
        v4_copy(r[0], side);
        v4_copy(r[1], it->normal);
        v4_copy(r[2], up);
        r[3][0] = 0.0f;
        r[3][1] = 0.0f;
        r[3][2] = 0.0f;
        r[3][3] = 1.0f;
        m4_mul_first(r, s, r);
        m4_move(r, r, pos);

        /* the VU1 batch: header, matrix, colour */
        DMA_PUT2(0x10000005, 0);
        DMA_PUT(0x13000000);
        DMA_PUT(0x6C058000);
        {
            u8 *m = PS2_LOADP(u8 *, PS2_PTR(0x70000158)), *next = m + 0x40;

            m4_copy(m, r);
            PS2_STOREP(u8 *, PS2_PTR(0x70000158), next);
        }
        g_00574D90[3] = 255.0f;
        v4_ftoi4(PS2_LOADP(u8 *, PS2_PTR(0x70000158)), g_00574D90);
        {
            union {
                float f;
                u32 u;
            } glow;

            glow.f = a / 128.0f;
            PS2_LOADP(u32 *, PS2_PTR(0x70000158))[2] = glow.u;
        }
        DMA_SKIP(16);
        DMA_PUT2(0x10000000, 0);
        DMA_PUT(0);
        DMA_PUT(0x14000000);
    }
}
