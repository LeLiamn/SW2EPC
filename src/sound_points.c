/*
 * sound_points.c - sounds placed in the battlefield (parts of 0x002A5A60-0x002A69C4): the
 * channels 0xF3-0x106 of the sound records (0x70 bytes at 0x007732B0), each following a point
 * (its address at record +0x190, or a copy in the 16-byte slots at 0x0077BF00). Original file
 * name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address).
 */

#define SW2E_FILE_SOUND_POINTS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002D6A40   /* the original callers here see it this way */
#define SW2E_OWN_PROTO_func_002D6AE0
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#define func_002A5C40 old_002A5C40
#define func_002A63E0 old_002A63E0
#define func_002A6430 old_002A6430
#define func_002A6A00 old_002A6A00
#include "sw2e_protos.h"
#undef func_002A5C40
#undef func_002A63E0
#undef func_002A6430
#undef func_002A6A00
#ifndef SW2E_PC
int func_002D6A40(unsigned char *);
int func_002D6AE0(unsigned char *, int);
#define CELL_ARG(c) (c)
#else
#define CELL_ARG(c) PS2_ADDR(c)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_007732B0[];                  /* the two listener records (0xA0 bytes) */
#define LISTENER(k) (((u8 (*)[0xA0])g_007732B0)[k])
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

/* What a unit is playing (0x70 bytes). */
typedef struct {
    u8 _0[0x50];
    ps2ptr pos;                         /* +0x50: its place (four floats) */
    int f54;
    u8 _58[0xC];
    int voice;                          /* +0x64: its voice, 0xFF: none */
    u8 _68[8];
} UnitSound;
/* A 3D voice slot (0x20 bytes, at 0x0077BE70). */
typedef struct {
    float at[4];
    int channel;                        /* +0x10 */
    int sound;                          /* +0x14 */
    int taken;                          /* +0x18 */
    int _1C;
} VoiceSlot;
/* The 3D sound object at 0x007732B0. */
typedef struct {
    u8 _0[0x140];
    UnitSound unit[0x13C];
    u8 _8B80[0x40];
    VoiceSlot slot[4];                  /* +0x8BC0 */
    int next;                           /* +0x8C40: the next point channel (from 0xF3) */
} Sounds;
extern u8 g_0077BE70[];                 /* the four voice slots */
extern u8 g_005B4BC0[2][0x240];         /* the cameras (+0x1E0 the direction) */
extern u8 g_00693970[];                 /* the game's state */
extern int g_0074B7DC[];                /* the players' voice banks */
extern u8 g_0074B7F8[];                 /* the music object (+0x28: the officers' voices said) */
#define OFFICER_OF(unit) (*(ps2ptr *)(g_00693970 + (unit) * 0xC0 + 0x10000 + 0x128))

extern u8 g_00440DA0[0xE4];
extern u8 g_00440FB0[0x1F4];
extern u8 g_0077A72C[];
extern u8 g_0077A730[];
extern u8 g_0077A734[];
extern u8 g_0077A738[];
extern u8 g_0077BEF4[];

#define VF(v, o) (*(float *)((v) + (o)))
#define RAND16() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10) & 0xFFFF)
#define POINT_SOUNDS (*(int *)PS2_PTR(0x0077BEF0))   /* point channels in use */

/* 0x00114470, 0x14 bytes, matching (sound library). Sets a voice's distance curve: +0x20 near, +0x24
 * far, +0x40 / +0x44. */
void func_00114470(u8 *v, float near, float far, float a, float b)
{
    *(float *)(v + 0x20) = near;
    *(float *)(v + 0x24) = far;
    *(float *)(v + 0x40) = a;
    *(float *)(v + 0x44) = b;
}

void func_002A5B10(u32 h);

/* 0x002A5A60, 0xB0 bytes, matching. Sets channel h's distance curve (near, far, a, b), level `vol` and a
 * random pitch offset (-50..49). */
void func_002A5A60(u32 h, float a, float near, float far, float b, float vol)
{
    if (h < 0x107) {
        u8 *r = g_007732B0 + h * 0x70;
        u8 *c = r + 0x140;

        *(int *)(r + 0x198) = RAND16() % 100 - 0x32;
        *(u32 *)(r + 0x1A0) = 0;
        *(u32 *)(r + 0x19C) = 0;
        *(u32 *)(r + 0x1A4) = 0xFF;
        func_00114470(c, near, far, a, b);
        *(float *)(c + 0x28) = vol;
    }
}

/* 0x002A5B10, 0xCC bytes, matching. Frees point channel h (0xF3-0x106): curve back to the default, its
 * point cleared, one channel fewer in use. */
void func_002A5B10(u32 h)
{
    u8 *g, *c;

    if (h < 0xF3 || !(h < 0x107))
        return;
    func_002A5A60(h, 100.0f, 600.0f, 3000.0f, 3600.0f, 1.0f);
    g = g_007732B0;
    c = g + h * 0x70 + 0x140;
    if (*(u32 *)(c + 0x50) != 0) {
        *(u32 *)(c + 0x50) = 0;
        if (POINT_SOUNDS > 0)
            *(int *)(g + 0x8C40) -= 1;
    }
}

/* The point (x, y, z) into the three floats at `d`. */
static inline void set3(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

/* 0x002A5C40, 0xC0 bytes, matching. Gives the point `p` (its address, PS2) a free point channel (0xF3-0x106);
 * the channel, or 0x107 when all are in use. */
static int func_002A5C40(u32 p)
{
    Sounds *s = (Sounds *)g_007732B0;
    u32 i, n;

    if (POINT_SOUNDS >= 0x107)
        return 0x107;
    i = s->next;
    for (n = 0xF3; n < 0x107; n++) {
        UnitSound *c = &s->unit[i];
        if (c->pos == 0) {
            c->pos = p;
            c->f54 = 0;
            break;
        }
        i++;
        if (i >= 0x107)
            i = 0xF3;
    }
    if (n >= 0x107)
        return 0x107;
    s->next++;
    return i;
}

/* 0x002A6910, 0xB4 bytes, matching. Plays sound `id` on a free point channel at `pos` (followed when
 * `follow`, else a copy of it); the channel, or 0x107 for none. */
u32 func_002A6910(u32 id, int follow, u8 *pos)
{
    int h = func_002A5C40(PS2_ADDR(pos));
    u8 *g, *v;

    if (h == 0x107)
        return 0x107;
    g = g_007732B0;
    v = g + h * 0x70 + 0x140;
    if (follow == 0) {
        u8 *slot = g + (h - 0xF3) * 0x10 + 0x8C50;

        v4_copy(slot, pos);
        *(u32 *)(v + 0x50) = PS2_ADDR(slot);
    }
    if (func_002A6550(h, id, 1) != 0)
        return h;
    func_002A5B10(h);
    return 0x107;
}

/* 0x002A63E0, 0x50 bytes, matching. Puts sound `a` in voice slot `k` at `v` (copied), on a point channel;
 * `b`: what the slot is taken for. */
static void func_002A63E0(int k, u8 *v, int a, int b)
{
    VoiceSlot *s = &((Sounds *)g_007732B0)->slot[k];

    v4_copy(s->at, v);
    s->channel = func_002A5C40(PS2_ADDR(s));
    s->sound = a;
    s->taken = b;
}

/* 0x002A6430, 0x38 bytes, matching. The first free voice slot (4: none). */
static int func_002A6430(void)
{
    int i;

    for (i = 0; i < 4; i++)
        if (*(int *)(g_0077BE70 + i * 0x20 + 0x18) <= 0)
            break;
    return i;
}

/* Whether voice `voice` is said for the first time in the battle. */
static inline int first_time(int voice)
{
    u32 *w = (u32 *)g_0074B7F8;         /* (word 10: a bit per voice) */
    int fresh = 1;
    u32 bit = 1 << voice;

    if ((w[10] & bit) != 0)
        fresh = 0;
    else
        w[10] = w[10] | bit;
    return fresh;
}

/* 0x002A6A00, 0x31C bytes, matching. Plays voice `voice` of unit `unit` (< 0x7A), stopping its previous
 * one. Players' voices 5 and 6 are played twice, 150 units left and right of the unit across the
 * player's view, when two voice slots are free; other units' voices come from their officer
 * record (+5 byte), each voice once per battle. */
void func_002A6A00(u32 unit, int voice)
{
    float pos[4] __attribute__((aligned(16))), side[4] __attribute__((aligned(16)));
    int slots[2];
    UnitSound *s;
    float *ahead;
    int who, base, v, k, fresh;
    u32 n, i;

    if (unit >= 0x7A)
        return;
    s = &((Sounds *)g_007732B0)->unit[unit];
    if (s->voice != 0xFF) {
        func_002A6770(unit, s->voice);
        s->voice = 0xFF;
    }
    if (unit == 0)
        who = 0;
    else if (unit == 1)
        who = 1;
    else
        who = 2;

    if (who != 2) {
        base = g_0074B7DC[who];
        if ((u32)(voice - 5) < 2) {
            for (n = 0; n < 2; n++) {
                k = func_002A6430();
                if (k >= 4)
                    break;
                slots[n] = k;
                ((Sounds *)g_007732B0)->slot[k].taken = 1;
            }
            if (n >= 2) {
                s->voice = (base << 8) + voice;
                ahead = (float *)(g_005B4BC0[who] + 0x1E0);
                v4_cross(side, ahead, PS2_PTR(0x70000010));     /* (the view matrix's up) */
                v4_normal(side, side);
                v4_scale(side, side, 150.0f);
                for (i = 0; i < 2; i++) {
                    v4_add(pos, PS2_PTR(s->pos), side);
                    func_002A63E0(slots[i], (u8 *)pos, s->voice, i * 4 + 1);
                    v4_scale(side, side, -1.0f);
                }
                return;
            }
        }
    } else {
        fresh = first_time(voice);
        if (!fresh)
            return;
        v = ((u8 *)PS2_PTR(OFFICER_OF(unit)))[5];
        if (v < 0 || !(v < 0x33))
            base = 0xCB;
        else
            base = v + 0x33;
        if (base == 0x56 && RAND16() % 3 == 0)
            base = 0x55;
    }
    s->voice = (base << 8) + voice;
    func_002A6550(unit, s->voice, 0);
}

/* 0x002A62B0, 0x20 bytes, matching. Sets listener `k`'s point (an address; 0xA0-byte records at
 * 0x00773340). */
void func_002A62B0(int k, u32 pos)
{
    *(u32 *)(LISTENER(k) + 0x90) = pos;
}

/* 0x002A5FD0, 0x6C bytes, matching. Makes channel `h` (below 0x8F, a unit's voice) follow point `pos` (an
 * address), with the unit voices' distance curve. */
void func_002A5FD0(u32 h, u32 pos)
{
    if (h < 0x8F) {
        u8 *r = g_007732B0 + h * 0x70;

        *(u32 *)(r + 0x190) = pos;
        *(u32 *)(r + 0x194) = 0;
        func_002A5A60(h, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
    }
}

/* ---- The battle's area music and ambient sounds (the music object at 0x0074B7F8) ---- */

extern int g_0074B824[4];                /* the music groups 4-7 stand for */
extern u8 g_00669D60[];                  /* the settings */
extern u8 g_0073E020[10];                /* per light entry: flickers */

float sqrtf(float x);

#define MUSIC_OBJ ((u8 *)PS2_PTR(0x0074B7F8))

/* A music id of an area table (group << 8 | tune), groups 4-7 standing for the stage's own. */
static int music_id(int v)
{
    int g = v >> 8, t = v & 0xFF;

    if (g == 7)
        g = g_0074B824[3];
    else if (g == 6)
        g = g_0074B824[2];
    else if (g == 5)
        g = g_0074B824[1];
    else if (g == 4)
        g = g_0074B824[0];
    return g * 0x100 + t;
}

/* The same, as a switch (the shape the original inlines in 0x002A71A0). */
static inline int music_id_sw(int v)
{
    int g = v >> 8;
    int t = v & 0xFF;
    u8 *m = g_0074B7F8;

    switch (g) {
    case 4:
        return (*(int *)(m + 0x2C) << 8) + t;
    case 5:
        return (*(int *)(m + 0x30) << 8) + t;
    case 6:
        return (*(int *)(m + 0x34) << 8) + t;
    case 7:
        return (*(int *)(m + 0x38) << 8) + t;
    }
    return (g << 8) + t;
}

/* 0x002A6D20, 0x24 bytes, matching. Plays sound `id` on channel `h` (below 0x107) once. */
void func_002A6D20(u32 h, int id)
{
    if (h < 0x107)
        func_002A6550(h, id, 1);
}

/* 0x002A71A0, 0x104 bytes, matching. Under a flickering light (the ground's light entry under the
 * listener, below 10): the stage's group 5 tune 8 is wanted instead; `cur` otherwise. */
#pragma push
#pragma opt_propagation off
int func_002A71A0(u8 *obj, u8 *rec, int cur)
{
    u32 t[0x10];
    int on;
    int v;

    t[0] = *(u32 *)(rec + 0x90);
    func_001F2BF0((u8 *)t);
    on = 0;
    if (((u8 *)t)[0x1D] < 10)
        on = g_0073E020[((u8 *)t)[0x1D]];
    if (on == 0)
        return cur;
    v = 0x508;
    func_002A6FF0(obj, music_id_sw(v));
    return 1;
}
#pragma pop

/* Whether an ambient sound of kind `kind` starts now. */
static inline int ambient_starts(u8 kind)
{
    switch (kind) {
    case 0:
        return 1;
    case 1:
        return RAND16() % 300 == 0x32;
    case 2:
        return RAND16() % 500 == 0x32;
    case 3:
        return RAND16() % 1000 == 0x32;
    case 4:
    default:
        return 0;
    }
}

/* 0x002A6D50, 0x294 bytes, matching. The ambient sounds of music object `obj` (+0x3C points, +0x40 ids,
 * +0x44 kinds, +0x48 count), on channels 0x8F..: an idle channel within its range of the
 * listener starts its sound (kind 0 always, 1-3 at chances of 1/300, 1/500, 1/1000, 4 never); a
 * playing one whose two fades are over is stopped. */
void func_002A6D50(u8 *obj, u8 *rec)
{
    u32 n, i;
    int h;
    u8 *pos = PS2_LOADP(u8 *, obj + 0x3C);
    u32 *ids = PS2_LOADP(u32 *, obj + 0x40);
    u8 *kind = PS2_LOADP(u8 *, obj + 0x44);

    if (pos == 0 || ids == 0 || kind == 0)
        return;
    n = *(u32 *)(obj + 0x48);
    h = 0x8F;
    for (i = 0; i < n; i++, h++, pos += 0x10, ids++, kind++) {
        u8 *v = g_007732B0 + h * 0x70 + 0x140;

        if (*(int *)(v + 0x54) > 0) {
            if (VF(v, 0x34) <= 0.0f && VF(v, 0x38) <= 0.0f)
                func_002A6770(h, *ids);
        } else if (v_dist(PS2_LOADP(u8 *, rec + 0x90), pos) < VF(v, 0x44)) {
            if (ambient_starts(*kind))
                func_002A6D20(h, *ids);
        }
    }
}

/* 0x002A7560, 0x284 bytes, matching. The battle's music each frame (not while 0x0032E7B0 holds it; in
 * story battles only when 0x0020E140 / 0x0020E170 allow): the tune of the area cell under the
 * listener (0x002D6A40 / 0x002D6AE0), unless a story tune (0x002A72B0) or a flickering light
 * (0x002A71A0) takes over; cells of kind 2 then have a second tune, others none (0xFF); then the
 * ambient sounds. */
void func_002A7560(void)
{
    int v;
    int k;
    struct { float xz[3]; u8 cell[2]; } s;
    u8 *m;
    u8 *l;

    if ((*(u32 *)(g_00669D60 + 0x200) & 0x8000000) != 0 && func_0020E140() == 0
        && func_0020E170() == 0)
        return;
    if (func_0032E7B0() != 0)
        return;
    m = g_0074B7F8;
    l = g_007732B0;
    func_00191200(s.xz, (void *)PS2_PTR(*(u32 *)(l + 0x90)));
    s.cell[0] = (u8)((int)s.xz[0] / 5000);
    s.cell[1] = (u8)((int)s.xz[1] / 5000);
    k = func_002D6A40(CELL_ARG(s.cell));
    if (k == 0)
        return;
    func_002A73F0(m, music_id_sw(func_002D6AE0(CELL_ARG(s.cell), 0)));
    v = func_002A72B0(PS2_ADDR(m), PS2_ADDR(l), 0);
    if (func_002A71A0(m, l, v) == 0) {
        if (k == 2)
            v = music_id_sw(func_002D6AE0(CELL_ARG(s.cell), 1));
        else
            v = 0xFF;
        func_002A6FF0(m, v);
    }
    func_002A6D50(m, l);
}

/* ---- The two listeners (0xA0-byte records at 0x007732B0: +0 view matrix, +0x40 point,
 * +0x50 front, +0x60 up, +0x90 the point followed) ---- */

extern u32 g_0073C480[];                 /* the event views (an address) */

/* `v` normalized (x, y, z; w 0). A zero vector stays zero (the VU0 divide gives its largest
 * value, times 0). */
static void unit_xyz(float *o, const float *v)
{
    float l = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]), q = l != 0.0f ? 1.0f / l : 0.0f;

    o[0] = v[0] * q;
    o[1] = v[1] * q;
    o[2] = v[2] * q;
    o[3] = 0.0f;
}

#ifndef SW2E_PC
/* Sony's VU0 library (libvu0), inline in the sound library: vectors and 4 x 4 matrices, rows, the
 * translation last. */
/* m = the identity. */
static inline void vu0_unit(void *m)
{
    asm volatile {
        vsub.xyzw vf4, vf0, vf0
        vadd.w vf4, vf4, vf0
        vmr32.xyzw vf5, vf4
        vmr32.xyzw vf6, vf5
        vmr32.xyzw vf7, vf6
        sqc2 vf4, 48(m)
        sqc2 vf5, 32(m)
        sqc2 vf6, 16(m)
        sqc2 vf7, 0(m)
    }
}
/* out = a x b. */
static inline void vu0_cross(void *out, const void *a, const void *b)
{
    asm volatile {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vopmula.xyz ACC, vf4, vf5
        vopmsub.xyz vf6, vf5, vf4
        vsub.w vf6, vf6, vf6
        sqc2 vf6, 0(out)
    }
}
/* out = a at length 1. */
static inline void vu0_normal(void *out, const void *a)
{
    asm volatile {
        lqc2 vf4, 0(a)
        vmul.xyz vf5, vf4, vf4
        vaddy.x vf5, vf5, vf5y
        vaddz.x vf5, vf5, vf5z
        vsqrt Q, vf5x
        vwaitq
        vaddq.x vf5, vf0, Q
        vnop
        vnop
        vdiv Q, vf0w, vf5x
        vsub.xyzw vf6, vf0, vf0
        vwaitq
        vmulq.xyz vf6, vf4, Q
        sqc2 vf6, 0(out)
    }
}
/* out = a - b. */
static inline void vu0_sub(void *out, const void *a, const void *b)
{
    asm volatile {
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vsub.xyzw vf6, vf4, vf5
        sqc2 vf6, 0(out)
    }
}
/* out = m moved by v. */
static inline void vu0_move(void *out, const void *m, const void *v)
{
    asm volatile {
        lqc2 vf4, 0(v)
        lqc2 vf5, 48(m)
        lq $7, 0(m)
        lq $8, 16(m)
        lq $9, 32(m)
        vadd.xyz vf5, vf5, vf4
        sq $7, 0(out)
        sq $8, 16(out)
        sq $9, 32(out)
        sqc2 vf5, 48(out)
    }
}
/* out = the inverse of m (turns and a move only). */
static inline void vu0_inverse(void *out, const void *m)
{
    asm volatile {
        lq $8, 0(m)
        lq $9, 16(m)
        lq $10, 32(m)
        lqc2 vf4, 48(m)
        vmove.xyzw vf5, vf4
        vsub.xyz vf4, vf4, vf4
        vmove.xyzw vf9, vf4
        qmfc2 $11, vf4
        pextlw $12, $9, $8
        pextuw $13, $9, $8
        pextlw $14, $11, $10
        pextuw $15, $11, $10
        pcpyld $8, $14, $12
        pcpyud $9, $12, $14
        pcpyld $10, $15, $13
        qmtc2 $8, vf6
        qmtc2 $9, vf7
        qmtc2 $10, vf8
        vmulax.xyz ACC, vf6, vf5x
        vmadday.xyz ACC, vf7, vf5y
        vmaddz.xyz vf4, vf8, vf5z
        vsub.xyz vf4, vf9, vf4
        sq $8, 0(out)
        sq $9, 16(out)
        sq $10, 32(out)
        sqc2 vf4, 48(out)
    }
}
#endif

/* 0x001142A0, 0x170 bytes, matching (sound library). Listener `r`'s view matrix (+0) from its point
 * (+0x40), front (+0x50) and up (+0x60): the inverse of the matrix with the axes right =
 * up x front, front x right, front, at the point. */
void func_001142A0(u8 *r)
{
#ifndef SW2E_PC
    float m[4][4];
    float side[4];

    vu0_unit(m);
    vu0_cross(side, r + 0x60, r + 0x50);
    vu0_normal(m[0], side);
    vu0_normal(m[2], r + 0x50);
    vu0_cross(m[1], m[2], m[0]);
    vu0_move(m, m, r + 0x40);
    vu0_inverse(r, m);
#else
    float *p = (float *)(r + 0x40), *fr = (float *)(r + 0x50), *up = (float *)(r + 0x60);
    float c[4], x[4], f[4], y[4], *m = (float *)r;
    int i;

    c[0] = up[1] * fr[2] - fr[1] * up[2];
    c[1] = up[2] * fr[0] - fr[2] * up[0];
    c[2] = up[0] * fr[1] - fr[0] * up[1];
    c[3] = 0.0f;
    unit_xyz(x, c);
    unit_xyz(f, fr);
    y[0] = f[1] * x[2] - x[1] * f[2];
    y[1] = f[2] * x[0] - x[2] * f[0];
    y[2] = f[0] * x[1] - x[0] * f[1];
    y[3] = 0.0f;
    for (i = 0; i < 3; i++) {
        m[i * 4 + 0] = x[i];
        m[i * 4 + 1] = y[i];
        m[i * 4 + 2] = f[i];
        m[i * 4 + 3] = 0.0f;
    }
    for (i = 0; i < 3; i++)
        m[12 + i] = -(m[i] * p[0] + m[4 + i] * p[1] + m[8 + i] * p[2]);
    m[15] = 1.0f;
#endif
}

/* 0x002A60C0, 0x1D0 bytes, matching. The two listeners each frame: at the point they follow, facing the
 * player's view direction (the event view's in event battles; straight ahead +z when it is
 * zero), up being -y. */
void func_002A60C0(void)
{
    int k;

    for (k = 0; k < 2; k++) {
        u8 *r = g_007732B0 + k * 0xA0, *at = PS2_LOADP(u8 *, r + 0x90);

        if (at != 0) {
            float p[4], n[4];

            v4_copy(p, at);
            set3((float *)(r + 0x40), p[0], p[1], p[2]);
            if (*(u32 *)(g_00669D60 + 0x200) & 0x100000)
                v4_normal(n, (u8 *)PS2_PTR(g_0073C480[0]) + k * 0x240 + 0x1E0);
            else
                v4_normal(n, g_005B4BC0[k] + 0x1E0);
            if (0.0f == n[0] && 0.0f == n[1] && 0.0f == n[2])
                v4_copy(n, PS2_PTR(0x70000020));
            set3((float *)(r + 0x50), n[0], n[1], n[2]);
            set3((float *)(r + 0x60), 0.0f, -1.0f, 0.0f);
            func_001142A0(r);
        }
    }
}

/* ---- 3D voices (at sound record +0x140: +0 point, +0x10 velocity, +0x20 near, +0x24 far,
 * +0x28 roll-off, +0x2C Doppler factor, +0x30 level, +0x34 / +0x38 left / right out, +0x3C
 * pitch ratio out, +0x40 centre radius, +0x44 fade end) ---- */


/* 0x00114490, 0x3FC bytes (sound library). Voice `v` heard by listener `l` (+0x70 its
 * velocity, +0x84 roll-off scale, +0x88 Doppler scale, +0x8C speed of sound): its pan from its
 * side in the listener's view (centred within the centre radius), its level by the distance
 * (full within near; near / (roll-off x (d - near) + near) up to far, then fading to 0 at the
 * fade end when there is one), and its Doppler pitch ratio. */
void func_00114490(u8 *v, u8 *l)
{
    float *m = (float *)l, *p = (float *)v, lp[4], s, lg, rg, d, g, roll, vol, dir[4], q, a;
    int i;

    for (i = 0; i < 4; i++)
        lp[i] = m[i] * p[0] + m[4 + i] * p[1] + m[8 + i] * p[2] + m[12 + i] * p[3];
    s = sqrtf(lp[0] * lp[0] + lp[2] * lp[2]);
    if (s == 0.0f
        || (VF(v, 0x40) != 0.0f && sqrtf(lp[0] * lp[0] + lp[1] * lp[1] + lp[2] * lp[2]) < VF(v, 0x40))) {
        lg = 0.70710677f;
        rg = 0.70710677f;
    } else {
        float t = (lp[0] / s) / 2.0f;

        lg = sqrtf(t + 0.5f);
        rg = sqrtf(0.5f - t);
        if (lp[2] < 0.0f)
            lg = -lg;
    }
    d = sqrtf(lp[0] * lp[0] + lp[1] * lp[1] + lp[2] * lp[2]);
    g = 0.0f;
    roll = VF(v, 0x28) * VF(l, 0x84);
    if (roll <= 0.0f || d < VF(v, 0x20)) {
        g = 1.0f;
    } else {
        float nr = VF(v, 0x20), end = VF(v, 0x44);

        if (end == 0.0f) {
            if (VF(v, 0x24) < d)
                d = VF(v, 0x24);
            g = nr / (roll * (d - nr) + nr + 0.0f);
        } else if (d < end) {
            float fr = VF(v, 0x24);

            if (d <= fr || end <= d)
                g = nr / (roll * (d - nr) + nr + 0.0f);
            else
                g = ((nr / (roll * (fr - nr) + nr + 0.0f)) * (end - d)) / (end - fr);
        }
    }
    vol = VF(v, 0x30);
    VF(v, 0x34) = lg * vol * g;
    VF(v, 0x38) = rg * vol * g;
    for (i = 0; i < 4; i++)
        dir[i] = p[i] - VF(l, 0x40 + i * 4);
    q = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    q = q != 0.0f ? 1.0f / q : 0.0f;
    for (i = 0; i < 3; i++)
        dir[i] *= q;
    a = VF(v, 0x2C) * VF(l, 0x88)
        * (dir[0] * VF(v, 0x10) + dir[1] * VF(v, 0x14) + dir[2] * VF(v, 0x18)) + VF(l, 0x8C) + 0.0f;
    if (0.0f < a)
        a = (VF(v, 0x2C) * VF(l, 0x88)
             * (dir[0] * VF(l, 0x70) + dir[1] * VF(l, 0x74) + dir[2] * VF(l, 0x78)) + VF(l, 0x8C) + 0.0f)
            / a;
    if (a <= 0.0f) {
        VF(v, 0x3C) = 0.0f;
    } else {
        if (a == 0.0f)
            a = 1.0f;
        VF(v, 0x3C) = a;
    }
}

/* The point a listener follows. The original reads address 0 without one: zeros on the PC. */
#ifdef SW2E_PC
#define FOLLOWED(l) (*(u32 *)((l) + 0x90) != 0 ? PS2_LOADP(u8 *, (l) + 0x90) : (u8 *)PS2_PTR(0x700000C0))
#else
#define FOLLOWED(l) PS2_LOADP(u8 *, (l) + 0x90)
#endif

/* 0x002A5880, 0x164 bytes, matching. The 0x107 sound records' voices each frame: those playing at a
 * point take its position and are heard by the nearer listener (the second one when it has a
 * point and is at most as far). */
void func_002A5880(void)
{
    u32 h;
    u8 *l0 = g_007732B0, *l1 = g_007732B0 + 0xA0, *v = g_007732B0 + 0x140;

    for (h = 0; h < 0x107; h++, v += 0x70) {
        u8 *at = PS2_LOADP(u8 *, v + 0x50);
        float p[4];

        if (at != 0 && *(int *)(v + 0x54) > 0) {
            u8 *to, *l;

            v4_copy(p, at);
            set3((float *)v, p[0], p[1], p[2]);
            to = PS2_LOADP(u8 *, l1 + 0x90);
            if (to != 0) {
                if (v_dist2(p, FOLLOWED(l0)) < v_dist2(p, to))
                    l = l0;
                else
                    l = l1;
            } else {
                l = l0;
            }
            func_00114490(v, l);
        }
    }
}

/* 0x002A6290, 0x14 bytes, matching. Both listeners stop following a point. */
void func_002A6290(void)
{
    ((u32 *)LISTENER(1))[0x24] = 0;
    ((u32 *)LISTENER(0))[0x24] = 0;
}

/* 0x002A54F0, 0x29C bytes, matching. Starts sound `s` on 3D channel `k`: takes a free entry (id 0x107) of
 * the 100 0x3C-byte sound slots at 0x0077A700 (+0x2C channel, +0x30 sound, +0x34 level, +0x38),
 * searching from the count in use (0x0077BEF4), with its level from the bank tables 0x00440DA0 /
 * 0x00440FB0 (by s >> 8); whether one was free. */
static int func_002A54F0(int k, int s)
{
    u8 *g = g_007732B0;
    u32 i;
    u32 n;

    if (*(int *)g_0077BEF4 >= 100)
        return 0;
    i = 0;
    n = *(u32 *)(g + 0x8C44);
    do {
        u8 *e = g + n * 0x3C + 0x7450;

        if (*(int *)(e + 0x2C) == 0x107) {
            int bank;
            u32 j;
            float vol;

            *(int *)(e + 0x2C) = k;
            bank = s >> 8;
            *(int *)(e + 0x30) = s;
            j = s & 0xFF;
            if (bank == 0)
                vol = ((float *)g_00440DA0)[j];
            else if (bank == 1)
                vol = ((float *)(g_00440DA0 + 0x40))[j];
            else if (bank == 2)
                vol = ((float *)(g_00440DA0 + 0xE0))[j];
            else if (bank == 4 || (bank >= 0x66 && bank < 0x7E))
                vol = ((float *)(g_00440FB0 + 0x80))[j];
            else if (bank == 5 || (bank >= 0x7E && bank < 0x99))
                vol = ((float *)(g_00440FB0 + 0xC0))[j];
            else if (bank == 6 || (bank >= 0x99 && bank < 0xB0))
                vol = ((float *)(g_00440FB0 + 0x100))[j];
            else if (bank == 7 || (bank >= 0xB0 && bank < 0xCB))
                vol = ((float *)(g_00440FB0 + 0x130))[j];
            else if (bank >= 9 && bank < 0x66)
                vol = 5.0f;
            else if (bank == 3)
                vol = ((float *)g_00440FB0)[j];
            else if (bank == 8)
                vol = ((float *)(g_00440FB0 + 0x1F0))[j];
            else
                vol = 0.0f;
            *(float *)(e + 0x34) = vol;
            *(int *)(e + 0x38) = 0;
            break;
        }
        n++;
        if (n >= 100)
            n = 0;
        i++;
    } while (i < 100);
    if (i >= 100)
        return 0;
    *(u32 *)(g + 0x8C44) += 1;
    return 1;
}

/* 0x002A59F0, 0x64 bytes, matching. Plays sound `s` on 3D sound channel `k` (0x70-byte records from
 * 0x007733F0; +0x50 in use) by 0x002A54F0; counts it (+0x54); whether it started. */
int func_002A59F0(int k, int s)
{
    u8 *c = ((u8 (*)[0x70])g_007732B0)[k] + 0x140;

    if (*(int *)(c + 0x50) != 0 && func_002A54F0(k, s) != 0) {
        *(int *)(c + 0x54) += 1;
        return 1;
    }
    return 0;
}
