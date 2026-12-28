/*
 * battle_minimap.c - the battle's mini-map (original source file MiniMap.c; its name string is
 * referenced from 0x0020FA70). One state per player, 0x290 bytes from 0x0073DA20.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_BATTLE_MINIMAP_C
#define SW2E_OWN_PROTO_func_00211FB0
#define SW2E_OWN_PROTO_func_00212380
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define SP_FRAME (*(int *)PS2_PTR(0x70000150))         /* (scratchpad) the frame index */

void func_00212C00(int p);
void func_002136F0(int p);
void func_00210580(int p, int a, int frame);
static void func_002102C0(float r, int p, float *pos);
static void func_0020FFC0(int p, int frame);

typedef struct { u8 f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } MapFlags;

/* A mark of the map: frames left (an alarm: from 200), the frames left of its rings, its place. */
typedef struct {
    int left;
    int ring[3];
    float x, z;
    int kind;                               /* its colour */
} MapMark;

/* A player's mini-map: the fields used here. */
typedef struct {
    u8 unknown_0[8];
    ps2ptr packet[2];                       /* +8 */
    MapMark alarms[12];                    /* +0x10: the alarm marks */
    MapMark marks[8];                     /* +0x160: the other marks */
    float scale, step;                      /* +0x240, +0x244 */
    float w, h;                             /* +0x248: the map size */
    float x, z;                             /* +0x250: the frame */
    float mid_x, mid_z;                     /* +0x258: the map's middle */
    float unit_x, unit_z;                   /* +0x260: the player's place */
    int icons;                              /* +0x268 */
    int unknown_26C, unknown_270;
    ps2ptr piece;                           /* +0x274: the land pieces' records */
    u8 unknown_278, unknown_279, unknown_27A, unknown_27B, unknown_27C, unknown_27D;
    volatile u8 pieces;                     /* +0x27E */
    u8 unknown_27F;
    u8 unknown_280, unknown_281, unknown_282;
    MapFlags flags;                         /* +0x283 */
    u8 unknown_284[0xC];
} MiniMap;
/* A land piece: its rectangle on the map and in the texture. */
typedef struct {
    u8 x0, y0, x1, y1;
    u8 u0, v0, u1, v1;
    u8 unknown_8[4];
} MapPiece;
#define PIECE(m, k) (&((MapPiece *)PS2_PTR((m)->piece))[k])
typedef struct {
    int unknown_0;
    ps2ptr stages;                          /* the stage records, 100 bytes each */
    int unknown_8[2];
} StageData;
/* A pad: its state bytes and the buttons just pressed. */
typedef struct {
    u8 unknown_0[0x4C];
    u16 pressed;                            /* +0x4C */
    u8 unknown_4E[0x16];
    u8 state, state2;                       /* +0x64, +0x65: bit 0 = ready */
    u8 unknown_66[0x22];
} Pad;
typedef struct {
    u8 unknown_0[0x2C];
    u8 keys[2][0x12];                       /* +0x2C: each player's button functions */
} Settings;
/* A battle unit: its direction and its place. */
typedef struct {
    u8 unknown_0[0x50];
    float angle[4];                         /* +0x50 */
    u8 unknown_60[0x30];
    float at[4];                            /* +0x90 */
    u8 unknown_A0[0x590];
} MapUnit;
extern Pad g_00500700[];
extern Settings g_00669D60;
extern MapUnit g_00574DE0[];                     /* the units, 0x630 bytes each */
extern StageData g_005BA690;
extern MiniMap g_0073DA20[2];
extern int g_00669DB8[];                    /* (settings) the game mode; 2, 3: special views */
extern int g_00669DD4[], g_00669F98[];
extern u8 g_00446310[], g_00446330[], g_00445AA0[];
extern u32 g_00414180[], g_004140B0[];
extern u32 g_00669F60[];                    /* (settings) bit 1: scaled mini-map */

/* The special views: far (flag 6) or near (flag 7). */
static inline void map_view(MapFlags *f, int a, int b)
{
    f->f6 = a;
    f->f7 = b;
}

/* The frame's place: at the right, the second player's lower. */
static inline void map_place(MiniMap *m, int p)
{
    m->step = m->scale / 500.0f;
    m->x = 496.0f - m->w * m->scale * 0.5f - m->w * m->scale * 0.5f;
    m->z = 52.0f + m->h * m->scale * 0.5f + m->h * m->scale * 0.5f;
    if (p == 1)
        m->z += 192.0f;
}

typedef unsigned long long u64;
int func_00100FB0(void);                 /* the screen width */
int func_00100FC0(void);                 /* the screen height */
extern u64 g_0068F0F0[];
extern const u8 g_00429B0C[];                     /* the frame's colour */
#define TEX_TABLE g_0068F0F0
#define Q(b, o) (*(u64 *)((b) + (o)))

void func_00210ED0(int p, int big);
void func_002128B0(int p, int frame);
void func_00212790(int p, int cell, int frame);
void func_00211110(int p, int frame);
void func_00211BF0(int p, int a);
static void func_00212380(int p, int *mark, u8 *s);
void func_002116F0(int p);
static void func_00211FB0(int p, int *mark, u8 *s);


unsigned long long func_001247B0(float x);   /* __fixunssfdi */

#define F_BITS(f) (*(u32 *)&(f))               /* the bits of a float variable */
#define SCISSOR(x0, x1, y0, y1) \
    ((u64)(long long)(y0) << 32 | ((long long)(x0) | (long long)(x1) << 16) | (u64)(long long)(y1) << 48)

/* A point of the 640 x 480 screen. */
typedef struct {
    float x, y, z, w;
} ScrPoint;

/* The GS XYZ2 value of a point. */
static inline u64 gs_point(const ScrPoint *at)
{
    int i[4];
    ScrPoint v;

    v4_copy(&v, at);
    v.x += 1792.0f;
    v.y += 1936.0f;
    v.z = 65534.0f - v.z;
    v4_ftoi4(i, &v);
    i[2] >>= 4;
    return (u64)(long long)i[0] | (u64)(long long)i[1] << 16 | (u64)(long long)i[2] << 32;
}

/* The same with y squeezed from 384 lines to the 448 of the half height picture. */
static inline u64 screen_point(const ScrPoint *at)
{
    ScrPoint p;

    v4_copy(&p, at);
    p.y = 0.5f * (1.1666666f * p.y);
    return gs_point(&p);
}

/* The same, the squeeze in two steps. */
static inline float mm_half(float y) { return 0.5f * y; }
static inline u64 ring_point(const ScrPoint *at)
{
    ScrPoint p;

    v4_copy(&p, at);
    p.y = mm_half(1.1666666f * p.y);
    return gs_point(&p);
}

/* 0x0020FFC0, 0x2F4 bytes, matching. The land pieces' corners on the map in packet `frame` (+0x360 / +0x370,
 * 0x70 apart): from each record's rectangle (bytes 0-3; x past 0xB9 moved by 0x40) scaled by the
 * map's scale from its corner. */
static void func_0020FFC0(int p, int frame)
{
    MiniMap *m = &g_0073DA20[p];
    u8 *b = (u8 *)PS2_PTR(m->packet[frame]);
    float v[4];
    int i;

    v[2] = 7.0f;
    v[3] = 1.0f;
    for (i = 0; m->pieces > i; i++) {
        int k = m->pieces - i - 1;
        int x0 = PIECE(m, k)->x0, x1 = PIECE(m, k)->x1;

        if (x0 >= 0xBA) {
            x0 += 0x40;
            x1 += 0x40;
        }
        v[0] = m->x + (float)x0 * m->scale;
        v[1] = 1.0f + (m->z - m->scale * (float)(PIECE(m, k)->y1 + 1));
        Q(i * 0x70 + b, 0x360) = ring_point((ScrPoint *)v);
        v[0] = m->x + (float)(x1 + 1) * m->scale;
        v[1] = 2.0f + (m->z - m->scale * (float)PIECE(m, k)->y0);
        Q(i * 0x70 + b, 0x370) = ring_point((ScrPoint *)v);
    }
}

/* 0x002102C0, 0x2B4 bytes, matching. The five range circles of player p in this frame's packet (+0x70 the
 * centre, +0x80 nine points each, 0x80 apart): radius r around pos (x, y, depth, q); r <= 0
 * clears them. */
static void func_002102C0(float r, int p, float *pos)
{
    MiniMap *m = &g_0073DA20[p];
    u8 *b = (u8 *)PS2_PTR(m->packet[SP_FRAME]);
    int i, j;

    for (i = 0; i < 5; i++) {
        u64 *c = (u64 *)(b + i * 0x80 + 0x50);

        if (0.0f >= r) {
            c[4] = 0;
            c[6] = 0;
            c[7] = 0;
            c[8] = 0;
            c[9] = 0;
            c[10] = 0;
            c[11] = 0;
            c[12] = 0;
            c[13] = 0;
            c[14] = 0;
        } else {
            ScrPoint v;

            v4_copy(&v, pos);
            c[4] = ring_point(&v);
            for (j = 0; j < 9; j++) {
                float sn, cs;

                f_sincos(3.1415927f - 6.2831855f * (float)(j + i * 8) / 40.0f, &sn, &cs);
                v4_copy(&v, pos);
                v.x = v.x + sn * r;
                v.y = v.y + cs * r;
                c[6 + j] = ring_point(&v);
            }
        }
    }
}

/* 0x00210580, 0x8C4 bytes, matching. Places player p's mini-map in packet `frame`: when shown in its corner
 * (`big` 0), the frame sprite around the map (+0x40 / +0x48), the scissor of the scaled view (flag 3
 * of +0x283: a 120-pixel window, the second player's 192 lower) or of the whole screen, the map
 * picture's ST (its size over 256) and corners, then the units and marks (func_002102C0,
 * func_0020FFC0); `big`: the large view frame at x 2188-2288. */
void func_00210580(int p, int big, int frame)
{
    MiniMap *m = &g_0073DA20[p];
    ScrPoint v;
    float s0, t0;
    u64 q;
    long long rest;

    if (big != 0) {
        u8 *b = (u8 *)PS2_PTR(m->packet[frame]);

        v.x = 396.0f;
        v.y = 52.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (p == 1)
            v.y += 192.0f;
        Q(b, 0x40) = screen_point(&v);
        v.x = 496.0f;
        v.y = 152.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (p == 1)
            v.y += 192.0f;
        Q(b, 0x48) = screen_point(&v);
        v.x = 396.0f;                       /* the scissor: x 396-495, y 52-152 */
        v.y = 496.0f;
        v.z = 52.0f;
        v.w = 152.0f;
        if (p == 1) {
            v.z += 192.0f;
            v.w += 192.0f;
        }
        q = (long long)(int)(1.1666666f * (1.0f + 0.5f * v.z)) << 32;
        q |= (long long)(int)v.x | (long long)((int)v.y - 1) << 16;
        Q(b, 0x2E0) = (long long)(int)(1.1666666f * (0.5f * v.w)) << 48 | q;
        Q(b, 0x2E8) = 0x41;
    } else {
        u8 *b = (u8 *)PS2_PTR(m->packet[frame]);

        v.x = m->x;
        v.y = m->z - m->h * m->scale;
        v.z = 8.0f;
        v.w = 0.0f;
        Q(b, 0x40) = screen_point(&v);
        v.x = m->x + m->w * m->scale;
        v.y = m->z;
        v.z = 8.0f;
        v.w = 0.0f;
        Q(b, 0x48) = screen_point(&v);
        if (m->flags.f3) {
            float low = 0.0f;

            if (p == 1)
                low = 192.0f;

            q = (long long)(int)(1.1666666f * (0.5f * (52.0f + low + 120.0f * m->scale) - 1.0f)) << 48;
            rest = (long long)(int)(496.0f - 120.0f * m->scale) | 0x1EF0000 | (long long)(int)(1.1666666f * (0.5f * (52.0f + low))) << 32;
            Q(b, 0x2E0) = rest | q;
            Q(b, 0x2E8) = 0x41;
            q = (long long)(int)(1.1666666f * (0.5f * (52.0f + low + 120.0f * m->scale) - 1.0f)) << 48;
            rest = (long long)(int)(496.0f - 120.0f * m->scale) | 0x1EF0000 | (long long)(int)(1.1666666f * (0.5f * (52.0f + low))) << 32;
            Q(b, 0x18E0) = rest | q;
            Q(b, 0x18E8) = 0x41;
        } else {
            Q(b, 0x2E0) = (u64)(long long)(func_00100FB0() - 1) << 16 | (u64)(long long)(func_00100FC0() - 1) << 48;
            Q(b, 0x2E8) = 0x41;
            Q(b, 0x18E0) = (u64)(long long)(func_00100FB0() - 1) << 16 | (u64)(long long)(func_00100FC0() - 1) << 48;
            Q(b, 0x18E8) = 0x41;
        }
        s0 = 0.0f;
        t0 = (256.0f - m->h) / 256.0f;
        Q(b, 0x1858) = (u64)F_BITS(s0) | (u64)F_BITS(t0) << 32;
        s0 = m->w / 256.0f;
        t0 = 1.0f;
        Q(b, 0x1868) = (u64)F_BITS(s0) | (u64)F_BITS(t0) << 32;
        v.x = m->x;
        v.y = m->z - m->h * m->scale;
        v.z = 7.0f;
        v.w = 0.0f;
        Q(b, 0x1860) = screen_point(&v);
        v.x = m->x + m->w * m->scale;
        v.y = m->z;
        v.z = 7.0f;
        v.w = 0.0f;
        Q(b, 0x1870) = screen_point(&v);
        func_002102C0(0.0f, p, &v.x);        /* no circles */
        func_0020FFC0(p, frame);
    }
}

/* 0x002116F0, 0x4FC bytes, matching. The large view's map picture around the player (ST corners at +0x1858
 * / +0x1868: the place over 500 within 256, half width 100 / scale / 2; inside a province (flag 4
 * of +0x283) the place starts 32000 further), its screen corners (x 2188-2288, y 52-152, the
 * second player's 192 lower), the scissor, the range circles at (446, 102) and the map's origin. */
void func_002116F0(int p)
{
    MiniMap *m = &g_0073DA20[p];
    float h = 100.0f / m->scale * 0.5f;
    u8 *b = (u8 *)PS2_PTR(m->packet[SP_FRAME]);
    u8 *s = b + 0x1830;
    float u, t;
    ScrPoint v;
    ScrPoint v2;

    if (m->flags.f4) {
        u32 left, right;
        float x = (m->unit_x - 32000.0f) / 500.0f;

        u = (x - h) / 256.0f;
        left = F_BITS(u);
        u = ((m->unit_x - 32000.0f) / 500.0f + h) / 256.0f;
        right = F_BITS(u);
        t = (256.0f - m->unit_z / 500.0f - h) / 256.0f;
        Q(s, 0x28) = (u64)left | (u64)F_BITS(t) << 32;
        t = (256.0f - m->unit_z / 500.0f + h) / 256.0f;
        Q(s, 0x38) = (u64)right | (u64)F_BITS(t) << 32;
    } else {
        u = (m->unit_x / 500.0f - h) / 256.0f;
        t = (256.0f - m->unit_z / 500.0f - h) / 256.0f;
        Q(s, 0x28) = (u64)F_BITS(u) | (u64)F_BITS(t) << 32;
        u = (m->unit_x / 500.0f + h) / 256.0f;
        t = (256.0f - m->unit_z / 500.0f + h) / 256.0f;
        Q(s, 0x38) = (u64)F_BITS(u) | (u64)F_BITS(t) << 32;
    }
    v.x = 396.0f;
    v.y = 52.0f;
    v.z = 7.0f;
    v.w = 0.0f;
    if (p == 1)
        v.y += 192.0f;
    Q(s, 0x30) = screen_point(&v);
    v2.x = 496.0f;
    v2.y = 152.0f;
    v2.z = 7.0f;
    v2.w = 0.0f;
    if (p == 1)
        v2.y += 192.0f;
    Q(s, 0x40) = screen_point(&v2);
    Q(b, 0x18E0) = SCISSOR((int)v.x, (int)v2.x - 1, (int)(1.1666666f * (0.5f * v.y)),
                           (int)(1.1666666f * (0.5f * v2.y - 1.0f)));
    Q(b, 0x18E8) = 0x41;
    v.x = 446.0f;
    v.y = 102.0f;
    v.z = 8.0f;
    v.w = 0.0f;
    if (p == 1)
        v.y += 192.0f;
    func_002102C0(50.0f, p, &v.x);
    m->x = 446.0f - m->unit_x * m->step;
    m->z = 102.0f + m->unit_z * m->step;
    if (p == 1)
        m->z += 192.0f;
    func_0020FFC0(p, SP_FRAME);
}

/* 0x00211BF0, 0x3BC bytes, matching. Player p's scaled mini-map (a 120-point window): keeps the map's middle within 20
 * points of the player's place (20,000 x 10,000 world units at the scale), places the picture
 * for it and, with `draw`, writes its two corners into this frame's packet (+0x1860 / +0x1870);
 * the second player's window is 192 points lower. */
void func_00211BF0(int p, int draw)
{
    MiniMap *m = &g_0073DA20[p];
    ScrPoint v;
    float at[4];

    at[0] = m->unit_x;
    at[1] = m->unit_z;
    v.x = m->mid_x - 500.0f * (40.0f * m->scale);
    v.y = m->mid_x + 500.0f * (40.0f * m->scale);
    if (!(v.x <= at[0]))
        m->mid_x = at[0] + 20000.0f * m->scale;
    else if (v.y < at[0])
        m->mid_x = at[0] - 20000.0f * m->scale;
    m->x = 496.0f - 0.5f * (120.0f * m->scale) - m->mid_x * m->step;
    v.z = m->mid_z - 500.0f * (20.0f * m->scale);
    v.w = m->mid_z + 500.0f * (20.0f * m->scale);
    if (!(v.z <= at[1]))
        m->mid_z = m->unit_z + 10000.0f * m->scale;
    else if (v.w < at[1])
        m->mid_z = m->unit_z - 10000.0f * m->scale;
    m->z = 52.0f + 0.5f * (120.0f * m->scale) + m->mid_z * m->step;
    if (p == 1)
        m->z += 192.0f;
    if (draw != 0) {
        u8 *b = (u8 *)PS2_PTR(m->packet[SP_FRAME]);

        v.x = m->x;
        v.y = m->z - m->h * m->scale;
        v.z = 7.0f;
        v.w = 0.0f;
        Q(b, 0x1860) = screen_point(&v);
        v.x = m->x + m->w * m->scale;
        v.y = m->z;
        v.z = 7.0f;
        v.w = 0.0f;
        Q(b, 0x1870) = screen_point(&v);
    }
}

/* Is the place (x, z) out of the large view's round, 50 points around the player? */
static inline int out_of_view(MiniMap *m, float x, float z)
{
    float r, dz, dx;

    dx = x - m->unit_x;
    dz = z - m->unit_z;
    r = 50.0f / m->step;
    return r * r <= dx * dx + dz * dz;
}

/* 0x00211FB0, 0x3D0 bytes, matching. Alarm mark `mark` (a countdown from 200, three rings at +4..+0xC, the
 * place at +0x10 / +0x14) in its three sprites at s: every 20 frames above 50 a ring
 * restarts at 50; each ring grows (32 x its share of 50) and fades; hidden out of the large view's
 * range. */
static void func_00211FB0(int p, int *mark, u8 *s)
{
    MiniMap *m = &g_0073DA20[p];
    MapMark *a = (MapMark *)mark;
    int past = 200 - a->left;
    int step = past % 20;
    int ring = past / 20 % 3;
    int i;
    float x;
    float t;
    ScrPoint at;
    float z;
    int far;
    float h;

    if (a->left > 50 && step == 0)
        a->ring[ring] = 50;
    far = 0;
    if (m->flags.f0 && out_of_view(m, a->x, a->z))
        far = 1;
    x = m->x + a->x * m->step;
    z = m->z - a->z * m->step;
    a->left--;
    for (i = 0; i < 3; i++, s += 0x50) {
        if (a->left == 0) {
            a->ring[i] = 0;
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
            continue;
        }
        if (a->ring[i] <= 0) {
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
            continue;
        }
        if (!far) {
            t = (float)a->ring[i] / 50.0f;
            h = 32.0f * t;
            at.x = x - h;
            at.y = z - h;
            at.z = 3.0f;
            at.w = 0.0f;
            Q(s, 0x30) = screen_point(&at);
            at.x = x + h;
            at.y = z + h;
            at.z = 3.0f;
            at.w = 0.0f;
            Q(s, 0x40) = screen_point(&at);
            Q(s, 0x20) = (long long)(u8)(108.0f * (1.0f - t)) << 24 | 0x3F80000000808080;
        } else {
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        }
        a->ring[i]--;
    }
}

#define MARK_COLOUR(a, c) ((long long)(a) << 24 | 0x3F80000000000000 | (c))

/* 0x00212380, 0x40C bytes, matching. Map mark `mark` (its counter runs up, three rings at +4..+0xC, its place,
 * its kind) in its three sprites at s: every 20 frames a ring restarts at 25; each ring grows to
 * 12.5 and fades, in the colour of the kind; hidden out of the large view's range. */
static void func_00212380(int p, int *mark, u8 *s)
{
    MiniMap *m = &g_0073DA20[p];
    MapMark *a = (MapMark *)mark;
    int step = a->left % 20;
    int ring = a->left / 20 % 3;
    int i;
    float x;
    float t;
    ScrPoint at;
    float z;
    int far;
    float h;
    u8 alpha;

    if (step == 0)
        a->ring[ring] = 25;
    far = 0;
    if (m->flags.f0 && out_of_view(m, a->x, a->z))
        far = 1;
    x = m->x + a->x * m->step;
    z = m->z - a->z * m->step;
    a->left++;
    for (i = 0; i < 3; i++, s += 0x50) {
        if (a->ring[i] <= 0) {
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
            continue;
        }
        if (!far) {
            t = (float)a->ring[i] / 25.0f;
            h = 12.5f * t;
            at.x = x - h;
            at.y = z - h;
            at.z = 3.0f;
            at.w = 0.0f;
            Q(s, 0x30) = screen_point(&at);
            at.x = x + h;
            at.y = z + h;
            at.z = 3.0f;
            at.w = 0.0f;
            Q(s, 0x40) = screen_point(&at);
            alpha = (u8)(168.0f * (1.0f - t));
            if (a->kind == 0)
                Q(s, 0x20) = MARK_COLOUR(alpha, 0xC0C020);
            else if (a->kind == 1)
                Q(s, 0x20) = MARK_COLOUR(alpha, 0x2040DD);
            else
                Q(s, 0x20) = MARK_COLOUR(alpha, 0x20DDA0);
        } else {
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        }
        a->ring[i]--;
    }
}

/* The texture sprite `pic` at s: filter off, colour c, corners (u0, v0) - (u1, v1), no place yet. */
#define ST(u, v) ((u64)F_BITS(u) | (u64)F_BITS(v) << 32)
typedef struct { u8 b0; u8 low : 7, high : 1; } PacketFlags;
#define RGBA(r, g, b, a) ((long long)(r) | (long long)(g) << 8 | (long long)(b) << 16 | (long long)(a) << 24 \
                          | 0x3F80000000000000)
/* A 480 line y on the 448 lines of the picture. */
static inline int hud_y(int y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}

#define TITLE_XYZ(x, y) ((long long)((y) * 8 + 0x7900) << 16 | ((x) | 0xFFFELL << 32))
/* A register of an A+D packet: value, number. */
#define PUT_AD(o, v0, r0) \
    do { \
        s = b + (o); \
        Q(s, 0) = v0; \
        Q(s, 8) = r0; \
    } while (0)

/* 0x00212C00, 0xAE4 bytes, matching. Builds player p's two mini-map packets (one per frame, +8 / +0xC): the
 * register set-up with the scissor of the frame, the background (0x3F2F, 4 corners), the frame
 * (0x3F2E), 0x1AD unit dots, 6 base marks, 8 x 3 and 12 x 3 icons (0x3F2D), 8 gate marks (0x3F30),
 * 0x21 small marks (0x3F32), the closing registers with the full-screen scissor, and the two halves
 * of the title (0x3EED) at the top of its screen half. */
void func_00212C00(int p)
{
    MiniMap *m = &g_0073DA20[p];
    int f;
    int i;
    int j;
    u8 *b;
    u8 *s;
    u8 *s2;
    int low = 0;
    float u, v;
    u64 all;

    if (p == 1)
        low = 0xC0;
    m->icons = 0;
    m->unknown_26C = 0;
    m->unknown_270 = 0;
    m->unknown_27F = 0;
    for (f = 0; f < 2; f++) {
        b = (u8 *)PS2_PTR(m->packet[f]);
        func_001050D0(b + 0x18A0);
        ((PacketFlags *)(b + 0x18A0))->high = 0;
        Q(b, 0x18B0) = 0x44;
        Q(b, 0x18B8) = 0x43;
        Q(b, 0x18C0) = 0x60;
        Q(b, 0x18C8) = 0x15;
        Q(b, 0x18D0) = 0x5000D;
        Q(b, 0x18D8) = 0x48;
        Q(b, 0x18E0) = (long long)(int)m->x | 0x1E01EF0000
                       | (long long)(int)(1.1666666f * (0.5f * m->z - 1.0f)) << 48;
        Q(b, 0x18E8) = 0x41;
        s = b + 0xC0C0;
        func_00105A30(s, func_00106C90(TEX_TABLE[0], 0x3F2F), 1);
        ((PacketFlags *)s)->high = 0;
        Q(s, 0x20) = 0x3F80000080208020;
        u = 0.546875f;
        v = 0.75390625f;
        Q(s, 0x28) = ST(u, v);
        u = 0.578125f;
        v = 0.75390625f;
        Q(s, 0x38) = ST(u, v);
        u = 0.546875f;
        v = 0.8125f;
        Q(s, 0x48) = ST(u, v);
        u = 0.578125f;
        v = 0.8125f;
        Q(s, 0x58) = ST(u, v);
        Q(s, 0x30) = 0;
        Q(s, 0x40) = 0;
        Q(s, 0x50) = 0;
        Q(s, 0x60) = 0;
        s2 = b + 0xAB30;
        func_001057F0(s2, func_00106C90(TEX_TABLE[0], 0x3F2E), 1);
        ((PacketFlags *)s2)->high = 0;
        Q(s2, 0x20) = RGBA(g_00429B0C[0], g_00429B0C[1], g_00429B0C[2], 0x80);
        u = 0.515625f;
        v = 0.75390625f;
        Q(s2, 0x28) = ST(u, v);
        u = 0.546875f;
        v = 0.8125f;
        Q(s2, 0x38) = ST(u, v);
        Q(s2, 0x30) = 0;
        Q(s2, 0x40) = 0;
        for (i = 0; i < 0x1AD; i++) {
            s = b + i * 0x50 + 0x22F0;
            func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F2E), 1);
            ((PacketFlags *)s)->high = 0;
            Q(s, 0x20) = 0x3F80000080808080;
            u = 0.515625f;
            v = 0.75390625f;
            Q(s, 0x28) = ST(u, v);
            u = 0.546875f;
            v = 0.8125f;
            Q(s, 0x38) = ST(u, v);
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        }
        for (i = 0; i < 6; i++) {
            s = b + i * 0x50 + 0xA900;
            func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F2E), 1);
            ((PacketFlags *)s)->high = 0;
            Q(s, 0x20) = 0x3F80000080804040;
            u = 0.515625f;
            v = 0.75390625f;
            Q(s, 0x28) = ST(u, v);
            u = 0.546875f;
            v = 0.8125f;
            Q(s, 0x38) = ST(u, v);
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 3; j++) {
                s = b + i * 0xF0 + j * 0x50 + 0xAB80;
                func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F2D), 1);
                ((PacketFlags *)s)->high = 0;
                Q(s, 0x20) = 0x3F80000000000000;
                u = 0.453125f;
                v = 0.75f;
                Q(s, 0x28) = ST(u, v);
                u = 0.515625f;
                v = 0.875f;
                Q(s, 0x38) = ST(u, v);
                Q(s, 0x30) = 0;
                Q(s, 0x40) = 0;
            }
        }
        for (i = 0; i < 8; i++) {
            s = b + i * 0x50 + 0xB300;
            func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F30), 1);
            ((PacketFlags *)s)->high = 0;
            Q(s, 0x20) = 0x3F80000000000000;
            u = 0.578125f;
            v = 0.75f;
            Q(s, 0x28) = ST(u, v);
            u = 0.609375f;
            v = 0.8125f;
            Q(s, 0x38) = ST(u, v);
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        }
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 3; j++) {
                s = b + i * 0xF0 + j * 0x50 + 0xB580;
                func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F2D), 1);
                ((PacketFlags *)s)->high = 0;
                Q(s, 0x20) = 0x3F80000080804040;
                u = 0.453125f;
                v = 0.75f;
                Q(s, 0x28) = ST(u, v);
                u = 0.515625f;
                v = 0.875f;
                Q(s, 0x38) = ST(u, v);
                Q(s, 0x30) = 0;
                Q(s, 0x40) = 0;
            }
        }
        s = b + 0xAAE0;
        func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F32), 1);
        ((PacketFlags *)s)->high = 0;
        Q(s, 0x20) = 0x3F80000080808080;
        u = 0.642578125f;
        v = 0.75f;
        Q(s, 0x28) = ST(u, v);
        u = 0.671875f;
        v = 0.8125f;
        Q(s, 0x38) = ST(u, v);
        Q(s, 0x30) = 0;
        Q(s, 0x40) = 0;
        for (i = 0; i < 0x20; i++) {
            s = b + i * 0x50 + 0x18F0;
            func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3F32), 1);
            ((PacketFlags *)s)->high = 0;
            Q(s, 0x20) = 0x3F80000080808080;
            u = 0.609375f;
            v = 0.75f;
            Q(s, 0x28) = ST(u, v);
            u = 0.640625f;
            v = 0.8125f;
            Q(s, 0x38) = ST(u, v);
            Q(s, 0x30) = 0;
            Q(s, 0x40) = 0;
        }
        func_001050D0(b + 0xC130);
        PUT_AD(0xC140, 0x8000000044, 0x43);
        PUT_AD(0xC150, 0x5000D, 0x48);
        PUT_AD(0xC160, 0x60, 0x15);
        all = (long long)(func_00100FB0() - 1) << 16 | (long long)(func_00100FC0() - 1) << 48;
        PUT_AD(0xC170, all, 0x41);
        s = b + 0xC180;
        func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3EED), 0);
        ((PacketFlags *)s)->high = 0;
        Q(s, 0x20) = 0x3F80000000000000;
        Q(s, 0x28) = 0x9880F08;
        Q(s, 0x38) = 0xB081088;
        Q(s, 0x30) = TITLE_XYZ(0x87C0, hud_y(low + 0x38));
        Q(s, 0x40) = TITLE_XYZ(0x8940, hud_y(low + 0x38) + 0x1C);
        s = b + 0xC1D0;
        func_001057F0(s, func_00106C90(TEX_TABLE[0], 0x3EED), 0);
        Q(s, 0x20) = 0x3F80000000000000;
        Q(s, 0x28) = 0x80C88;
        Q(s, 0x38) = 0x3080F08;
        Q(s, 0x30) = TITLE_XYZ(0x86C0, hud_y(low + 0x38));
        Q(s, 0x40) = TITLE_XYZ(0x8800, hud_y(low + 0x38) + 0x1C);
    }
}

/* 0x002136F0, 0x448 bytes, matching. The map's land pieces for the battlefield (+0x27E pieces, records of
 * 12 bytes at +0x274): from the stage of the settings (0x00669DD4; in mode 2 one of five by
 * 0x00669F98, looked up in 0x00446310 for its piece count 0x00446330 and table 0x00414180; mode 3
 * none; else by stage 0x00445AA0 / 0x004140B0). Each piece's texture register (+0x320: u, v from
 * bytes 4-7, flipped in v, and a size field) and its ST corners (+0x358 / +0x368, 1/256 units), in
 * both packets, last record first. */
void func_002136F0(int p)
{
    MiniMap *m = &g_0073DA20[p];
    int stage;
    int i;
    int f;
    int k;
    int j;
    u64 v;
    u64 v2;
    int n;
    u8 *b;
    u8 *s;
    u8 *q;
    MapPiece *r;
    float st[4];

    if (g_00669DB8[0] != 2)
        stage = g_00669DD4[0];
    else
        stage = g_00669DD4[g_00669F98[0] % 5];
    m->pieces = 0;
    m->piece = 0;
    switch (*(volatile int *)g_00669DB8) {
    case 2:
        for (i = 0; i < 20; i++)
            if ((stage - 0x20) % 70 == g_00446310[i])
                break;
        if (i < 20) {
            m->pieces = i < 20 ? g_00446330[i] : 0;
            m->piece = i < 20 ? g_00414180[i] : 0;
        }
        break;
    case 3:
        break;
    default:
        m->pieces = stage < 0x27 ? g_00445AA0[stage] : 0;
        m->piece = stage < 0x27 ? g_004140B0[stage] : 0;
        break;
    }
    if (m->pieces == 0)
        return;
    for (f = 0; f < 2; f++) {
        b = (u8 *)PS2_PTR(m->packet[f]);
        for (k = 0; (n = m->pieces) > k; k++) {
            j = n - k;
            j = j - 1;
            n = j;
            st[0] = (float)(u32)PIECE(m, n)->u0;
            st[1] = 256.0f - (1.0f + (float)(u32)PIECE(m, n)->v1);
            st[2] = 0.9f + (float)(u32)PIECE(m, n)->u1;
            st[3] = 0.9f + (256.0f - (float)(u32)PIECE(m, n)->v0);
            s = b + k * 0x70;
            q = s + 0x320;
            v = (long long)(int)st[1] << 24
                | ((long long)(int)st[0] << 4 | 10 | (long long)(int)st[2] << 14);
            v2 = (u64)func_001247B0((float)(int)st[3] - 1.0f) << 34;
            Q(q, 0) = v2 | v;
            Q(q, 8) = 9;
            q = s + 0x330;
            v4_scale(st, st, 1.0f / 256.0f);
            Q(q, 0x28) = (u64)F_BITS(st[0]) | (u64)F_BITS(st[1]) << 32;
            Q(q, 0x38) = (u64)F_BITS(st[2]) | (u64)F_BITS(st[3]) << 32;
        }
    }
}

/* 0x00213B40, 0x3F8 bytes, matching. Sets player p's mini-map up for stage `stage`: flags (+0x283: bit 3 for
 * stage kind 0x0F, the view mode 2 / 3 of the settings), scale (+0x240: 1, func_00210E50 with the
 * setting, 2.4 / 10 in the special modes), the frame position from the map size (+0x248 / +0x24C)
 * at the right (496) and top (52; the second player's 192 lower), two 0xC220-byte buffers (+8,
 * +0xC), then its parts (func_002129B0 ... func_00210580). */
void func_00213B40(int p, int stage)
{
    MiniMap *m = &g_0073DA20[p];
    MapFlags *f, *g;
    u8 *rec;
    int i;

    if (g_00669DB8[0] == 2)
        stage = 0x54;
    else if (g_00669DB8[0] == 3)
        stage = 0x55;
    rec = (u8 *)PS2_PTR(g_005BA690.stages) + stage * 100;
    f = &m->flags;
    m->flags.f3 = 0;
    if (*rec == 0x0F)
        f->f3 = 1;
    if (g_00669F60[0] & 2)
        m->scale = func_00210E50();
    else
        m->scale = 1.0f;
    g = &m->flags;
    m->flags.f4 = 0;
    m->flags.f1 = 0;
    if (m->flags.f1 == 0)
        f->f0 = 0;
    map_view(g, 0, 0);
    g->f5 = 0;
    if (g_00669DB8[0] == 2) {
        map_view(g, 1, 0);
        m->scale = 2.4f;
    } else if (g_00669DB8[0] == 3) {
        map_view(g, 0, 1);
        if (g->f1 == 0)
            f->f0 = 1;
        m->scale = 10.0f;
    }
    map_place(m, p);
    m->mid_x = m->w * 500.0f * 0.5f;
    m->mid_z = m->h * 500.0f * 0.5f;
    m->unit_x = 0.0f;
    m->unit_z = 0.0f;
    m->unknown_278 = 0;
    m->unknown_279 = 0;
    m->unknown_27A = 0;
    m->unknown_27B = 0;
    m->unknown_27C = 0;
    m->unknown_27D = 0;
    m->unknown_280 = 0;
    m->unknown_281 = 0;
    m->unknown_282 = 0;
    for (i = 0; i < 2; i++)
        m->packet[i] = PS2_ADDR(func_00102DB0(0x10, 0xC220));
    func_002129B0(p);
    func_00212C00(p);
    func_00212910(p);
    func_002136F0(p);
    func_00210ED0(p, f->f0 != 0);
    func_00210580(p, f->f0 != 0, SP_FRAME ^ 1);
    f->f5 = 0;
    if ((u32)(g_00669DB8[0] - 2) < 2)
        f->f1 = 1;
}

#pragma push
#pragma always_inline on                 /* (helpers inside helpers) */
/* A yes / no answer. */
typedef enum { NO, YES } Flag;

/* A sprite of the frame's packet: its two corners' places (0 = hidden). */
typedef struct { u64 from, reg_1, to, reg_3[7]; } MapSprite;

/* The marks' sprites in the frame's packet. */
typedef struct {
    u8 unknown_0[0xAB80];
    u8 marks[8][0xF0];                      /* +0xAB80 */
    u8 unknown_B300[0x280];
    u8 alarms[12][0xF0];                    /* +0xB580 */
} MapFrame;

/* The flags of player p's mini-map. */
static inline Flag map_large(int p) { return g_0073DA20[p].flags.f0 == 0 ? NO : YES; }
static inline Flag map_scaled(int p) { return g_0073DA20[p].flags.f3 == 0 ? NO : YES; }
static inline Flag map_dirty(int p) { return g_0073DA20[p].flags.f5 == 0 ? NO : YES; }
static inline void map_set_inside(int p, int v) { g_0073DA20[p].flags.f4 = v; }
static inline void map_set_dirty(int p, int v) { g_0073DA20[p].flags.f5 = v; }

/* Pads: ready, the buttons just pressed. */
static inline Flag pad_ready(int port)
{
    Flag on = (((u8 *)&g_00500700[port])[0x64] & 1) == 0 ? NO : YES;

    return on == NO ? NO : (((u8 *)&g_00500700[port])[0x65] & 1) == YES ? YES : NO;
}

static inline u16 pad_pressed(int port)
{
    return pad_ready(port) == NO ? 0 : g_00500700[port].pressed;
}

#define ASPECT 1.1666666f
/* A corner of the arrow, from its GS coordinates. */
static inline u64 arrow_xyz(int x, int y)
{
    u64 b = y;
    int a = x;

    return (u64)a | (long long)b << 16 | (u64)0xFFFC << 32;
}

/* The player's arrow (4 corners at +0xC0F0..+0xC120 of this frame's packet) at map position
 * (x, z) of the field, turned by yaw; the position is kept at +0x260 / +0x264. */
static inline void player_arrow(int p, float x, float z, float yaw)
{
    float px = x;
    float pz = z;
    MiniMap *m = &g_0073DA20[p];
    u8 *s = (u8 *)PS2_PTR(m->packet[SP_FRAME]) + 0xC0C0;
    ScrPoint v;
    float turn[4][4];
    float cx;
    float cz;

    if (!(g_00669F60[0] & 2) && p == 1)
        return;
    if (map_dirty(p))
        return;
    m->unit_x = px;
    m->unit_z = pz;
    v.x = 6.0f;
    v.y = 0.0f;
    v.z = 6.0f;
    v.w = 1.0f;
    m4_unit(turn);
    m4_turn_y(turn, turn, -yaw);
    m4_apply(&v, turn, &v);
    cx = m->x + px * m->step;
    cz = m->z - pz * m->step;
    Q(s, 0x30) = arrow_xyz((int)(cx - v.x) * 16 + 0x7000, (int)(ASPECT * (cz - v.z)) * 8 + 0x7900);
    Q(s, 0x40) = arrow_xyz((int)(cx + v.z) * 16 + 0x7000, (int)(ASPECT * (cz - v.x)) * 8 + 0x7900);
    Q(s, 0x50) = arrow_xyz((int)(cx - v.z) * 16 + 0x7000, (int)(ASPECT * (cz + v.x)) * 8 + 0x7900);
    Q(s, 0x60) = arrow_xyz((int)(cx + v.x) * 16 + 0x7000, (int)(ASPECT * (cz + v.z)) * 8 + 0x7900);
}

/* 0x00214040, 0xDB4 bytes, matching. Player p's mini-map for this frame: the map button (the pad button set
 * to function 7 in the settings, or the end of the +0x280 countdown) switches the large view
 * (flag 0 of +0x283; func_00210ED0); the player's arrow, the province under the player (+0x282,
 * from the field cell, 5000 units), the units' layer (func_002128B0, or func_00212790 inside a
 * province), the marks (func_00211110), clears the icon slots, runs the 12 alarm marks
 * (func_00211FB0) and the 8 other marks (func_00212380), then empties the icon count (+0x268) and
 * +0x27F. Without it the icon count grows every frame and the icons run past the packet. */
void func_00214040(int p)
{
    MiniMap *m = &g_0073DA20[p];
    u8 *b = (u8 *)PS2_PTR(m->packet[SP_FRAME]);
    int big;
    int toggled = 0;
    int inside;
    int i;
    u32 mask;
    Flag port;
    u8 *keys;
    float at[4];
    float angle[4];
    float pos[2];
    u8 cell[2];

    if (!(m->flags.f1 == 0 ? NO : YES)) {
        if (map_dirty(p)) {
            func_00210580(p, map_large(p), SP_FRAME);
            map_set_dirty(p, 0);
        }
        mask = 0;                           /* the button set to function 7 (the map) */
        for (i = 0; i < 16; i++) {
            keys = g_00669D60.keys[p];
            if (keys[i] == 7) {
                mask = 1 << i;
                break;
            }
        }
        port = p == 0 ? NO : YES;
        if (mask & pad_pressed(port)) {
            m->unknown_280 = 0;
            toggled = 1;
        } else if (m->unknown_280 > 0) {
            m->unknown_280--;
            if (m->unknown_280 == 0 && !map_large(p))
                toggled = 1;
        }
    }
    if (map_large(p) != NO)
        big = !toggled;
    else
        big = toggled;
    Q(b, 0xC0F0) = 0;
    Q(b, 0xC100) = 0;
    Q(b, 0xC110) = 0;
    Q(b, 0xC120) = 0;
    {
    MapUnit *u = &g_00574DE0[p];
    v4_copy(at, u->at);
    v4_copy(angle, u->angle);
    }
    func_00191200(pos, at);
    cell[0] = (int)pos[0] / 5000;
    cell[1] = (int)pos[1] / 5000;
    m->unknown_282 = func_00190D60(cell);
    if (big)
        player_arrow(p, pos[0], pos[1], angle[1]);
    else
        player_arrow(p, at[0], at[2], angle[1]);
    if (toggled)
        func_00210ED0(p, big);
    inside = 0;
    if (*(u32 *)(func_0035DCD0(p) + 0x80) & 0x4000000) {
        inside = 1;
        cell[0] = (int)pos[0] / 5000;
        cell[1] = (int)pos[1] / 5000;
        if ((m->unknown_282 = func_00190D60(cell)) > 0)
            map_set_inside(p, 1);
        else
            map_set_inside(p, 0);
    } else {
        map_set_inside(p, 0);
        m->unknown_282 = 0;
    }
    if (big) {
        if (inside)
            func_00212790(p, m->unknown_282, SP_FRAME);
        else
            func_002128B0(p, SP_FRAME);
        func_002116F0(p);
    } else {
        func_002128B0(p, SP_FRAME);
        if (map_scaled(p)) {
            func_00211BF0(p, 1);
            func_0020FFC0(p, SP_FRAME);
        }
    }
    func_00211110(p, SP_FRAME);
    Q(b, 0xAB60) = 0;
    Q(b, 0xAB70) = 0;
    Q(b, 0xAB10) = 0;
    Q(b, 0xAB20) = 0;
    for (i = 0; i < 0x20; i++) {
        ((MapSprite *)(b + 0x1920))[i].from = 0;
        ((MapSprite *)(b + 0x1920))[i].to = 0;
    }
    for (i = 0; i < 8; i++) {
        ((MapSprite *)(b + 0xB330))[i].from = 0;
        ((MapSprite *)(b + 0xB330))[i].to = 0;
    }
    for (i = 0; i < 6; i++) {
        ((MapSprite *)(b + 0xA930))[i].from = 0;
        ((MapSprite *)(b + 0xA930))[i].to = 0;
    }
    for (i = 0; i < 12; i++) {
        if (m->alarms[i].left > 0)
            func_00211FB0(p, (int *)&m->alarms[i], ((MapFrame *)b)->alarms[i]);
    }
    for (i = 0; i < 8; i++) {
        if (m->marks[i].left > 0)
            func_00212380(p, (int *)&m->marks[i], ((MapFrame *)b)->marks[i]);
    }
    m->icons = 0;
    m->unknown_27F = 0;
}
#pragma pop
