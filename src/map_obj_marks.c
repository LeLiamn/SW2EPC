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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
u8 *func_0014F810(u8 *m, u8 k);                  /* (model.c) a node's matrix for this frame */
float func_002BB7E0(float *half, float *d);      /* squared distance of d outside a box of half sizes */
void func_002F0490(u8 *o);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
float sqrtf(float x);

/* Own functions used before their definition. */
int func_00247E10(float *out, float *in);

#define CAM ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0)))   /* (small data) the camera */
#define DMA_AT (*(u32 *)PS2_PTR(0x70000158))               /* (scratchpad) the DMA chain's cursor */
#define SPAD_BUF (*(int *)PS2_PTR(0x70000150))             /* (scratchpad) the packet buffer in use */
#define ZERO_VEC 0x700000C0u                               /* (scratchpad) a zero vector */
#define SHADOW_RGBA ((float *)PS2_PTR(0x00574D90))         /* a colour (w: alpha) */
#define ITEM_GLOW(k) (*(u32 *)PS2_PTR(0x00754FE0 + (k) * 4))  /* the items' glow records? */

/* Map object class tables, indexed by the object kind (func_001FF100(id, 0xB)). */
#define OBJ_FLAGS(kind) (*(u32 *)PS2_PTR(0x00412C60 + (kind) * 4))
#define OBJ_BREAK_FN(kind) (*(u32 *)PS2_PTR(0x00412C00 + (kind) * 4))
#define OBJ_AFTER_FN(kind) (*(u32 *)PS2_PTR(0x00442C40 + (kind) * 4))
#define OBJ_STATE_FN(n) (*(u32 *)PS2_PTR(0x0045CF38 + (n) * 4))   /* (small data) by state +0x67 */

/* out = v x m (VU0 vmula / vmadda over the four rows); out may be v. */
static void mat_vec(float *out, const float *m, const float *v)
{
    float t[4];
    int j;

    for (j = 0; j < 4; j++)
        t[j] = m[j] * v[0] + m[4 + j] * v[1] + m[8 + j] * v[2] + m[12 + j] * v[3];
    for (j = 0; j < 4; j++)
        out[j] = t[j];
}

static float fabs_f(float f)
{
    return f < 0.0f ? -f : f;
}

/* Whether a clip-space point is outside the -w..w box on x, y or z. */
static int clip_outside(const float *v)
{
    float w = v[3];

    if (w < v[0] || v[0] < -w)
        return 1;
    if (w < v[1] || v[1] < -w)
        return 1;
    if (w < v[2] || v[2] < -w)
        return 1;
    return 0;
}

/* The GS XYZ2 value of a point (VU0 vftoi4: fixed point 12.4 for x and y, integer z). */
static u64 gs_xyz(const float *p)
{
    int ix = (int)(p[0] * 16.0f), iy = (int)(p[1] * 16.0f), iz = (int)(p[2] * 16.0f);

    return (u64)(long long)ix | ((u64)(long long)iy << 16) | ((u64)(long long)(iz >> 4) << 32);
}

/* The RGBAQ value of a grey sprite (0x80, 0x80, 0x80, alpha `a`, q 1.0). */
static u64 grey_rgbaq(int a)
{
    return ((u64)(long long)a << 24) | 0x3F80000000808080ULL;
}

/* A part of screen `screen`'s packet in packet buffer `which` (0x00732500 / 0x00732504) or the
 * buffer in use (-1). */
static u8 *screen_part(int which, int screen, u32 off)
{
    u32 buf = which < 0 ? *(u32 *)PS2_PTR(0x00732500 + SPAD_BUF * 4)
                        : *(u32 *)PS2_PTR(0x00732500 + which * 4);

    return (u8 *)PS2_PTR(buf + screen * 0x250 + off);
}

/* Hides the marker sprite at `off` of screen `screen` in both packet buffers. */
static void mark_hide(int screen, u32 off)
{
    int b;

    for (b = 0; b < 2; b++) {
        u8 *p = screen_part(b, screen, off);

        *(u64 *)(p + 0x30) = 0;
        *(u64 *)(p + 0x40) = 0;
    }
}

/* Places the 38.4 x 24 marker sprite at `off` of screen `screen` centred on the screen point
 * `pos` (changed), fading with `step` (0-10). */
static void mark_place(int screen, u32 off, float *pos, int step)
{
    u8 *p = screen_part(-1, screen, off);

    pos[0] = pos[0] - 19.2f;
    pos[1] = pos[1] - 12.0f;
    *(u64 *)(p + 0x30) = gs_xyz(pos);
    pos[0] = pos[0] + 38.4f;
    pos[1] = pos[1] + 24.0f;
    *(u64 *)(p + 0x40) = gs_xyz(pos);
    *(u64 *)(p + 0x20) = grey_rgbaq((step << 7) / 10);
}

/* 0x00246C60, 0x208 bytes. Breaks map object `o` (id +0x54): ends its battle objects, runs its
 * state's handler (gp table 0x0045CF38 by +0x67), marks it broken (+0x69 |= 7), then for a real
 * id runs its kind's break handler (0x00412C00: object, `pos` or a zero vector, `unit`'s position
 * or a zero vector, kind, id) and after-break handler (0x00442C40), and on kind flags 0x20 / 0x40
 * the break sound / effect at the centre of its box. `unit` and `pos` are PS2 addresses (0 =
 * none). Kind flag 0x8000 uses the object's second id. */
void func_00246C60(u8 *o, u32 unit, u32 pos)
{
    u32 id = *(u16 *)(o + 0x54), kind, flags, fn;
    u8 *parts = func_001FF140(id);
    float centre[4], *a, *b;
    int i;

    kind = func_001FF100(id, 0xB) & 0xFF;
    flags = OBJ_FLAGS(kind);
    if (flags & 0x8000)
        id = func_001FF120(id);
    id &= 0xFFFF;
    func_002457D0(PS2_ADDR(o));
    fn = OBJ_STATE_FN(o[0x67]);
    if (fn != 0)
        ((void (*)(u8 *))PS2_FUNC(fn))(o);
    o[0x69] |= 7;
    if (id == 0xFFFF)
        return;

    fn = OBJ_BREAK_FN(kind);
    if (fn != 0)
        ((void (*)(u8 *, u32, u32, int, int))PS2_FUNC(fn))(o, pos != 0 ? pos : ZERO_VEC,
                                                           unit != 0 ? unit + 0x90 : ZERO_VEC,
                                                           (int)kind, (int)id);
    fn = OBJ_AFTER_FN(kind);
    if (fn != 0)
        ((void (*)(u8 *, u32, u32))PS2_FUNC(fn))(o, unit, pos);

    /* the centre of the object's box, in the world */
    a = (float *)(parts + 0x10);
    b = (float *)(parts + 0x20);
    for (i = 0; i < 4; i++)
        centre[i] = a[i] * 0.5f + b[i] * 0.5f;
    mat_vec(centre, (float *)o, centre);
    if (flags & 0x20)
        func_00246470((int)id, PS2_ADDR(centre));
    if (flags & 0x40)
        func_00246570((int)id, PS2_ADDR(centre));
}

/* 0x00246E70, 0x1E4 bytes. Touch test of map object `o` against the point `pos`: for each part
 * record of the object's second id (count +4, records from +0x30, next by func_001FF230), the
 * point is brought into the object's frame (turned by -yaw +0x50 about Y) and, when it is within
 * 100 units of the part's box, the part's battle objects end and the kind 0x16 after-break
 * handler runs (object, record, index). */
void func_00246E70(u8 *o, float *pos)
{
    u32 id = *(u16 *)(o + 0x54), second, n, i, fn;
    float m[4][4], half[4], c[4], d[4];
    u8 *parts, *rec, *obj;
    int j;

    second = func_001FF120(id) & 0xFFFF;
    func_001FF140(id);
    parts = func_001FF140(second);
    for (j = 0; j < 16; j++)
        ((float *)m)[j] = ((float *)PS2_PTR(0x70000000))[j];   /* (scratchpad) a base matrix */
    vu0_rot_y(m, -*(float *)(o + 0x50));

    n = *(u16 *)(parts + 4);
    rec = parts + 0x30;
    for (i = 0; i < n; i++) {
        obj = func_00207DC0(*(u16 *)rec);
        if (obj != 0) {
            for (j = 0; j < 4; j++)
                half[j] = (((float *)obj)[4 + j] - ((float *)obj)[j]) * 0.5f;
            mat_vec(c, (float *)o, (float *)(rec + 0x10));
            for (j = 0; j < 4; j++)
                d[j] = pos[j] - c[j];
            mat_vec(d, (float *)m, d);
            if (func_002BB7E0(half, d) < 10000.0f) {
                func_00245960(PS2_ADDR(o), PS2_ADDR(rec));
                fn = OBJ_AFTER_FN(0x16);
                if (fn != 0)
                    ((void (*)(u8 *, u8 *, u32))PS2_FUNC(fn))(o, rec, i);
            }
        }
        rec = func_001FF230(rec);
    }
}

/* 0x002470E0, 0x168 bytes. Breaks map object `o` with its effects: releases its effect layers
 * (+0x5A, one per part, unless 0xFF), breaks it (func_00246C60), and when its kind holds an item
 * (func_001FF100(id, 9)) drops it at the centre of the object's box and starts its item effect;
 * with settings flag 8 (0x00669F60) also runs func_002F0490. */
void func_002470E0(u8 *o, u32 unit, u32 pos)
{
    u32 id = *(u16 *)(o + 0x54), item, layer, i;
    u8 *parts;
    float centre[4], *a, *b;
    int j;

    item = func_001FF100(id, 9) & 0xFF;
    layer = o[0x5A];
    parts = func_001FF140(id);
    if (layer < 0xFF && *(u16 *)(parts + 2) != 0) {
        i = 0;
        do {
            func_002AF120(layer + i);
            i++;
        } while (i < *(u16 *)(parts + 2));
    }
    func_00246C60(o, unit, pos);
    func_0018F1C0();
    if (item != 0) {
        a = (float *)(parts + 0x10);
        b = (float *)(parts + 0x20);
        for (j = 0; j < 4; j++)
            centre[j] = a[j] * 0.5f + b[j] * 0.5f;
        mat_vec(centre, (float *)o, centre);
        func_0024D070((int)item - 1, (u32 *)centre);
        func_002456C0(PS2_ADDR(o), 0x0043D4E0, 0);
    }
    if (*(u32 *)PS2_PTR(0x00669F60) & 8)
        func_002F0490(o);
}

/* 0x00247B90, 0x280 bytes. Projects the point `h` units above node 10 (the head?) of `unit`'s
 * model (+0x11C) onto screen `screen` into `out` (func_00247E10). Returns 0 for a unit in state
 * 60 or more (+0x118), without a model, hidden on that screen (+0x198 bit 6 / 7) or off screen. */
int func_00247B90(float h, int screen, float *out, u8 *unit)
{
    static const float origin[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float t[4], *m;
    int j;

    if (*(int *)(unit + 0x118) >= 60)
        return 0;
    if (*(u32 *)(unit + 0x11C) == 0)
        return 0;
    if (screen == 0) {
        if (unit[0x198] & 0x40)
            return 0;
    } else if (screen == 1) {
        if (unit[0x198] & 0x80)
            return 0;
    }
    out[0] = 0.0f;
    out[1] = -h;
    out[2] = 0.0f;
    out[3] = 0.0f;
    m = (float *)func_0014F810((u8 *)PS2_PTR(*(u32 *)(unit + 0x11C)), 10);
    mat_vec(t, m, origin);
    for (j = 0; j < 4; j++)
        out[j] = out[j] + t[j];
    return func_00247E10(out, out);
}

/* 0x00247E10, 0x18C bytes. Projects the world point `in` to the screen point `out` (camera
 * matrices +0xC0 clip and +0x100 screen, divided by w). Returns 0 when the point is outside the
 * clip box or more than 256 / 112 pixels from the screen centre (2048, 2048). */
int func_00247E10(float *out, float *in)
{
    float v[4], inv;
    int j;

    mat_vec(v, (float *)(CAM + 0xC0), in);
    if (clip_outside(v))
        return 0;
    mat_vec(out, (float *)(CAM + 0x100), in);
    inv = 1.0f / out[3];
    for (j = 0; j < 4; j++)
        out[j] = out[j] * inv;
    if (256.0f < fabs_f(out[0] - 2048.0f))
        return 0;
    return !(112.0f < fabs_f(out[1] - 2048.0f));
}

/* 0x002493B0, 0x2B4 bytes. The marker sprite of screen `screen` (+0x18650) 100 units above the
 * feet of unit `unit` (index, 0x00574DE0 + unit * 0x630, position +0x90), fading with `step`;
 * step 1 or an off-screen unit hides it. */
void func_002493B0(int screen, int unit, int step)
{
    float in[4], pos[4];
    float *p = (float *)PS2_PTR(0x00574DE0 + (unit & 0xFF) * 0x630 + 0x90);
    int j;

    step &= 0xFF;
    if (step == 1) {
        mark_hide(screen, 0x18650);
        return;
    }
    for (j = 0; j < 4; j++)
        in[j] = p[j];
    in[1] = in[1] - 100.0f;
    if (func_00247E10(pos, in) == 0) {
        mark_hide(screen, 0x18650);
        return;
    }
    mark_place(screen, 0x18650, pos, step);
}

/* 0x00249810, 0x2C0 bytes. The marker sprite of screen `screen` (+0x186A0) above the head of
 * unit `unit` (100 units, 40 for units 0x7A-0x88), fading with `step`; step 1 or an off-screen
 * unit hides it. */
void func_00249810(int screen, int unit, int step)
{
    float pos[4], h = 100.0f;

    unit &= 0xFF;
    step &= 0xFF;
    if (step == 1) {
        mark_hide(screen, 0x186A0);
        return;
    }
    if (unit >= 0x7A && unit < 0x89)
        h = 40.0f;
    if (func_00247B90(h, screen, pos, (u8 *)PS2_PTR(0x00574DE0 + unit * 0x630)) == 0) {
        mark_hide(screen, 0x186A0);
        return;
    }
    mark_place(screen, 0x186A0, pos, step);
}

/* 0x00249AF0, 0x290 bytes. The marker sprite of screen `screen` (+0x186F0) 100 units above the
 * head of unit `unit`, fading with `step`; step 1 or an off-screen unit hides it. */
void func_00249AF0(int screen, int unit, int step)
{
    float pos[4];

    unit &= 0xFF;
    step &= 0xFF;
    if (step == 1) {
        mark_hide(screen, 0x186F0);
        return;
    }
    if (func_00247B90(100.0f, screen, pos, (u8 *)PS2_PTR(0x00574DE0 + unit * 0x630)) == 0) {
        mark_hide(screen, 0x186F0);
        return;
    }
    mark_place(screen, 0x186F0, pos, step);
}

/* 0x00249D80, 0x4E4 bytes. The two-sprite banner of screen `screen` above `unit`'s head (model
 * +0x114 height +0x84 times 0.3): steps 0-19 grow it in (scale 2 down to 1, rising 30 units,
 * fading in), steps 20-79 hold it (rising 6 units), steps 80-99 fade it out (rising 6 more).
 * `big` picks the wide banner (+0x18740 / +0x18790, 64 + 104 wide) instead of the narrow one
 * (+0x187E0 / +0x18830, 64 + 80 wide). Returns 0 when the unit is off screen. */
int func_00249D80(int screen, u8 *unit, int step, int big)
{
    float h, scale, t, w, hh, pos[4], q[4];
    int alpha;
    u8 *p;

    h = *(float *)((u8 *)PS2_PTR(*(u32 *)(unit + 0x114)) + 0x84) * 0.3f;
    if (step < 20) {
        t = (float)step / 20.0f;
        alpha = (int)(128.0f * t);
        scale = 1.0f + (1.0f - t);
        h = (0.0f + h) - 30.0f * (1.0f - t);
    } else if (step < 80) {
        t = (float)(step - 20) / 60.0f;
        alpha = 0x80;
        scale = 1.0f;
        h = (0.0f + h) + 6.0f * t;
    } else {
        t = (float)(step - 80) / 20.0f;
        scale = 1.0f;
        alpha = (int)(128.0f * (1.0f - t));
        h = (0.0f + (6.0f + h)) + 6.0f * t;
    }
    if (func_00247B90(h, screen, pos, unit) == 0)
        return 0;

    w = (big != 0 ? 168.0f : 144.0f) * scale;   /* the whole banner's width */
    hh = 32.0f * scale;                         /* its height */

    /* the left sprite, 64 wide */
    p = screen_part(-1, screen, big != 0 ? 0x18740 : 0x187E0);
    *(u64 *)(p + 0x20) = grey_rgbaq(alpha);
    q[0] = pos[0] + 0.5f * -w;
    q[1] = (0.0f + pos[1]) + 1.1666666f * (0.5f * (0.5f * -hh));
    q[2] = pos[2];
    q[3] = pos[3];
    *(u64 *)(p + 0x30) = gs_xyz(q);
    q[0] = (0.0f + q[0]) + 64.0f * scale;
    q[1] = (0.0f + q[1]) + 1.1666666f * (0.5f * hh);
    *(u64 *)(p + 0x40) = gs_xyz(q);

    /* the right sprite, from 64 on */
    p = screen_part(-1, screen, big != 0 ? 0x18790 : 0x18830);
    *(u64 *)(p + 0x20) = grey_rgbaq(alpha);
    q[0] = pos[0] + ((0.0f + 0.5f * -w) + 64.0f * scale);
    q[1] = (0.0f + pos[1]) + 1.1666666f * (0.5f * (0.5f * -hh));
    q[2] = pos[2];
    q[3] = pos[3];
    *(u64 *)(p + 0x30) = gs_xyz(q);
    q[0] = (0.0f + q[0]) + (big != 0 ? 104.0f : 80.0f) * scale;
    q[1] = (0.0f + q[1]) + 1.1666666f * (0.5f * hh);
    *(u64 *)(p + 0x40) = gs_xyz(q);
    return 1;
}

/* 0x0024AF80, 0x3A4 bytes. The life bar of a target gauge (state 0x00732508, records of 0x5D0
 * bytes in the packet buffer in use) at the screen point `pos`: a dark 3-pixel frame
 * 0.8 * (4 + max * 0.15) wide (+0x40..+0x70) and the bar 0.8 * value * 0.15 wide (at least 1)
 * in colour `colour` (0-2: the RGB triples at 0x00425CD0, else the PS2 address of a triple),
 * with alpha `alpha`. Nothing for value 0. */
void func_0024AF80(u32 colour, int value, int max, float *pos, u32 alpha)
{
    float frame = ((float)max * 150.0f) / 1000.0f;
    float bar = ((float)value * 150.0f) / 1000.0f;
    float q[4], w, x0;
    u8 *rec, *c;
    u64 rgbaq;
    int j;

    if (value == 0)
        return;
    rec = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x00732500 + SPAD_BUF * 4)
                        + *(u32 *)PS2_PTR(0x00732508) * 0x5D0);

    /* the frame: four corners of a quad */
    for (j = 0; j < 4; j++)
        q[j] = pos[j];
    w = 0.8f * (4.0f + frame);
    q[0] = (0.0f + q[0]) - 0.5f * w;
    x0 = q[0];
    *(u64 *)(rec + 0x40) = gs_xyz(q);
    q[0] = x0 + w;
    *(u64 *)(rec + 0x50) = gs_xyz(q);
    q[0] = q[0] - w;
    q[1] = q[1] + 3.0f;
    *(u64 *)(rec + 0x60) = gs_xyz(q);
    q[0] = q[0] + w;
    *(u64 *)(rec + 0x70) = gs_xyz(q);
    rgbaq = ((u64)(long long)(int)((alpha & 0xFF) >> 1) << 24) | 0x3F80000000080808ULL;
    *(u64 *)(rec + 0x38) = rgbaq;
    *(u64 *)(rec + 0x48) = rgbaq;
    *(u64 *)(rec + 0x58) = rgbaq;
    *(u64 *)(rec + 0x68) = rgbaq;

    /* the bar */
    if (colour == 0)
        colour = 0x00425CD0;
    else if (colour == 1)
        colour = 0x00425CD4;
    else if (colour == 2)
        colour = 0x00425CD8;
    c = (u8 *)PS2_PTR(colour);
    *(u64 *)(rec + 0xA0) = ((u64)(alpha & 0xFF) << 24)
                           | (u64)(c[0] | (c[1] << 8) | (c[2] << 16)) | 0x3F80000000000000ULL;
    for (j = 0; j < 4; j++)
        q[j] = pos[j];
    q[0] = ((0.0f + q[0]) - 0.5f * w) + 1.6f;
    q[1] = q[1] + 1.0f;
    *(u64 *)(rec + 0xB0) = gs_xyz(q);
    bar = 0.8f * bar;
    q[0] = q[0] + (bar > 1.0f ? bar : 1.0f);
    q[1] = q[1] + 1.0f;
    *(u64 *)(rec + 0xC0) = gs_xyz(q);
}

/* 0x0024C5C0, 0x4B0 bytes. Draw pass of the 16 item models (0x00753190, 0x1A0 bytes each, drawn
 * when +0x19F bit 0 is set): sets the light direction from the camera's look (+0x1C0 to +0x1D0,
 * at 0x004108D0, func_0014FB30), then for each item on screen (camera +0x140 clip) sends its
 * shadow colour (alpha from func_001BE7C0 of its depth and `far`), fades it beyond 7000 units
 * (alpha +0x164 from +0x19E, glow strength +0x2C of its glow record), picks its lighting (kind
 * 0x16 +0x19D: a pulsing light from its timer +0x198) and draws it (func_0014F970). Items
 * off screen, or nearer than 400 with camera flag +0x230 bit 1, get glow strength 0. */
void func_0024C5C0(float far)
{
    float *dir = (float *)PS2_PTR(0x004108D0);
    float *a = (float *)(CAM + 0x1C0), *b = (float *)(CAM + 0x1D0);
    float d[4], v[4], len, z, t, f;
    u8 *rec, alpha;
    u32 g, p;
    int k, j, n;

    for (j = 0; j < 4; j++)
        d[j] = b[j] - a[j];
    len = 1.0f / sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    dir[0] = d[0] * len;
    dir[1] = d[1] * len;
    dir[2] = d[2] * len;
    dir[3] = 0.0f;
    func_0014FB30((unsigned char *)PS2_PTR(0x004108D0), (unsigned char *)PS2_PTR(0x00410900),
                  PS2_PTR(0x00410930));

    for (k = 0; k < 0x10; k++) {
        rec = (u8 *)PS2_PTR(0x00753190 + k * 0x1A0);
        if ((rec[0x19F] & 1) == 0)
            continue;
        mat_vec(v, (float *)(CAM + 0x140), (float *)(rec + 0x150));
        if (clip_outside(v)) {
            g = ITEM_GLOW(k);
            if (g != 0)
                *(float *)PS2_PTR(g + 0x2C) = 0.0f;
            continue;
        }
        mat_vec(v, (float *)CAM, (float *)(rec + 0x150));
        z = v[2];
        if ((CAM[0x230] & 2) != 0 && z < 400.0f) {
            g = ITEM_GLOW(k);
            if (g != 0)
                *(float *)PS2_PTR(g + 0x2C) = 0.0f;
            continue;
        }

        /* the shadow colour */
        SHADOW_RGBA[3] = func_001BE7C0(z, far);
        p = DMA_AT;
        *(u32 *)PS2_PTR(p) = 0x10000001;
        *(u32 *)PS2_PTR(p + 4) = 0;
        *(u32 *)PS2_PTR(p + 8) = 0;
        *(u32 *)PS2_PTR(p + 12) = 0x6C010001;
        for (j = 0; j < 4; j++)
            *(int *)PS2_PTR(p + 16 + j * 4) = (int)(SHADOW_RGBA[j] * 16.0f);
        DMA_AT = p + 32;

        /* the fade with distance */
        if (7000.0f < z) {
            t = 1.0f - (z - 7000.0f) / 3000.0f;
            f = 128.0f * t;
            alpha = rec[0x19E];
            if ((u8)(int)f <= alpha)
                alpha = (u8)(int)f;
            rec[0x164] = alpha;
            g = ITEM_GLOW(k);
            if (g != 0)
                *(float *)PS2_PTR(g + 0x2C) = t;
        } else {
            rec[0x164] = rec[0x19E];
            g = ITEM_GLOW(k);
            if (g != 0)
                *(float *)PS2_PTR(g + 0x2C) = 1.0f;
        }

        if (rec[0x19D] == 0x16) {
            n = (int)*(float *)(rec + 0x198) & 0x7F;
            if (n >= 0x40)
                n = 0x7F - n;
            *(float *)PS2_PTR(0x00410940) = (float)(n * 2 + 0x20);
            func_0014FC40((const unsigned int *)PS2_PTR(0x00410940));
        } else {
            func_0014FC40((const unsigned int *)PS2_PTR(0x00410930));
        }
        func_0014F970(rec);
    }
}

/* 0x0024CA80, 0x3CC bytes. Sends the glow quad of each item model on screen (camera +0x140
 * clip): a matrix with rows a = n x (0, 0, 1), n (+0x180), b = a x n scaled by 22.5, placed at
 * (+0x150, +0x174, +0x158), then the colour 0x00574D90 at full alpha with the item's alpha
 * (+0x164) / 128 in z, as a VU1 batch on the DMA chain. */
void func_0024CA80(void)
{
    float s[4][4], r[4][4], v[4], pos[4], a;
    float *n, *up = (float *)PS2_PTR(0x00410950);
    u8 *rec;
    u32 p;
    int k, i, j;

    for (k = 0; k < 0x10; k++) {
        rec = (u8 *)PS2_PTR(0x00753190 + k * 0x1A0);
        if ((rec[0x19F] & 1) == 0)
            continue;
        mat_vec(v, (float *)(CAM + 0x140), (float *)(rec + 0x150));
        if (clip_outside(v))
            continue;

        for (j = 0; j < 4; j++)
            pos[j] = ((float *)(rec + 0x150))[j];
        pos[1] = *(float *)(rec + 0x174);
        a = (float)rec[0x164];

        /* the scale: 22.5 on x, y and z */
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                s[i][j] = i == j ? 1.0f : 0.0f;
        s[0][0] = 22.5f;
        s[1][1] = 22.5f;
        s[2][2] = 22.5f;

        /* the frame of the item's normal */
        n = (float *)(rec + 0x180);
        r[0][0] = n[1] * up[2] - up[1] * n[2];
        r[0][1] = n[2] * up[0] - up[2] * n[0];
        r[0][2] = n[0] * up[1] - up[0] * n[1];
        r[0][3] = 0.0f;
        r[2][0] = r[0][1] * n[2] - n[1] * r[0][2];
        r[2][1] = r[0][2] * n[0] - n[2] * r[0][0];
        r[2][2] = r[0][0] * n[1] - n[0] * r[0][1];
        r[2][3] = 0.0f;
        for (j = 0; j < 4; j++)
            r[1][j] = n[j];
        r[3][0] = 0.0f;
        r[3][1] = 0.0f;
        r[3][2] = 0.0f;
        r[3][3] = 1.0f;
        for (i = 0; i < 4; i++)
            mat_vec(r[i], (float *)s, r[i]);
        r[3][0] = r[3][0] + pos[0];
        r[3][1] = r[3][1] + pos[1];
        r[3][2] = r[3][2] + pos[2];

        /* the VU1 batch: header, matrix, colour */
        p = DMA_AT;
        *(u32 *)PS2_PTR(p) = 0x10000005;
        *(u32 *)PS2_PTR(p + 4) = 0;
        *(u32 *)PS2_PTR(p + 8) = 0x13000000;
        *(u32 *)PS2_PTR(p + 12) = 0x6C058000;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                *(float *)PS2_PTR(p + 16 + i * 16 + j * 4) = r[i][j];
        SHADOW_RGBA[3] = 255.0f;
        for (j = 0; j < 4; j++)
            *(int *)PS2_PTR(p + 80 + j * 4) = (int)(SHADOW_RGBA[j] * 16.0f);
        *(float *)PS2_PTR(p + 88) = a / 128.0f;
        *(u32 *)PS2_PTR(p + 96) = 0x10000000;
        *(u32 *)PS2_PTR(p + 100) = 0;
        *(u32 *)PS2_PTR(p + 104) = 0;
        *(u32 *)PS2_PTR(p + 108) = 0x14000000;
        DMA_AT = p + 112;
    }
}
