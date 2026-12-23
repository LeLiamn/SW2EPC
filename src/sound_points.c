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
#include "sw2e_protos.h"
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

extern u8 g_00440DA0[0xE4];
extern u8 g_00440FB0[0x1F4];
extern u8 g_0077A72C[];
extern u8 g_0077A730[];
extern u8 g_0077A734[];
extern u8 g_0077A738[];
extern u8 g_0077BEF4[];

#define RAND16() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10) & 0xFFFF)
#define SOUND_REC(h) ((u8 *)PS2_PTR(0x007732B0) + (h) * 0x70)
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

/* 0x002A6910, 0xB4 bytes. Plays sound `id` on a free point channel at `pos` (followed when
 * `follow`, else a copy of it); the channel, or 0x107 for none. */
u32 func_002A6910(u32 id, int follow, u8 *pos)
{
    u32 h = func_002A5C40(PS2_ADDR(pos));

    if (h == 0x107)
        return 0x107;
    if (follow == 0) {
        u8 *slot = (u8 *)PS2_PTR(0x0077BF00) + (h - 0xF3) * 0x10;

        *(u32 *)slot = *(u32 *)pos;
        *(u32 *)(slot + 4) = *(u32 *)(pos + 4);
        *(u32 *)(slot + 8) = *(u32 *)(pos + 8);
        *(u32 *)(slot + 0xC) = *(u32 *)(pos + 0xC);
        *(u32 *)(SOUND_REC(h) + 0x190) = PS2_ADDR(slot);
    }
    if (func_002A6550(h, id, 1) != 0)
        return h;
    func_002A5B10(h);
    return 0x107;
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
extern u8 g_0074B7F8[];                  /* the music object (+0x2C: g_0074B824) */
extern u8 g_00669D60[];                  /* the settings */
extern u8 g_0073E020[10];                /* per light entry: flickers */

float sqrtf(float x);

#define MUSIC_OBJ ((u8 *)PS2_PTR(0x0074B7F8))
#define LISTENER_REC ((u8 *)PS2_PTR(0x007732B0))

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

/* 0x002A6D50, 0x294 bytes. The ambient sounds of music object `obj` (+0x3C points, +0x40 ids,
 * +0x44 kinds, +0x48 count), on channels 0x8F..: an idle channel within its range of the
 * listener starts its sound (kind 0 always, 1-3 at chances of 1/300, 1/500, 1/1000, 4 never); a
 * playing one whose two fades are over is stopped. */
void func_002A6D50(u8 *obj, u8 *rec)
{
    float *pos = *(u32 *)(obj + 0x3C) != 0 ? (float *)PS2_PTR(*(u32 *)(obj + 0x3C)) : 0;
    u32 *ids = *(u32 *)(obj + 0x40) != 0 ? (u32 *)PS2_PTR(*(u32 *)(obj + 0x40)) : 0;
    char *kind = *(u32 *)(obj + 0x44) != 0 ? (char *)PS2_PTR(*(u32 *)(obj + 0x44)) : 0;
    u32 n, i;
    int h = 0x8F;

    if (pos == 0 || ids == 0 || kind == 0)
        return;
    n = *(u32 *)(obj + 0x48);
    for (i = 0; i < n; i++, h++, pos += 4, ids++, kind++) {
        u8 *r = SOUND_REC(h);

        if (*(int *)(r + 0x194) < 1) {
            float *l = (float *)PS2_PTR(*(u32 *)(rec + 0x90)), x, y, z;
            int play;

            x = pos[0] - l[0];
            y = pos[1] - l[1];
            z = pos[2] - l[2];
            if (!(sqrtf(x * x + y * y + z * z) < *(float *)(r + 0x184)))
                continue;
            switch (*kind) {
            case 0:
                play = 1;
                break;
            case 1:
                play = RAND16() % 300 == 0x32;
                break;
            case 2:
                play = RAND16() % 500 == 0x32;
                break;
            case 3:
                play = RAND16() % 1000 == 0x32;
                break;
            default:
                play = 0;
                break;
            }
            if (play)
                func_002A6D20(h, *ids);
        } else if (*(float *)(r + 0x174) <= 0.0f && *(float *)(r + 0x178) <= 0.0f) {
            func_002A6770(h, *ids);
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

extern u8 g_005B4BC0[2][0x240];          /* the players' views (+0x1E0 the view direction) */
extern u32 g_0073C480;                   /* the event views (an address) */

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

/* 0x001142A0, 0x170 bytes (sound library). Listener `r`'s view matrix (+0) from its point
 * (+0x40), front (+0x50) and up (+0x60): the axes right = up x front, front, front x right as
 * columns, the point moved to the origin. */
void func_001142A0(u8 *r)
{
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
}

/* 0x002A60C0, 0x1D0 bytes. The two listeners each frame: at the point they follow, facing the
 * player's view direction (the event view's in event battles; straight ahead +z when it is
 * zero), up being -y. */
void func_002A60C0(void)
{
    int k, c;

    for (k = 0; k < 2; k++) {
        u8 *r = LISTENER_REC + k * 0xA0;
        float *v, n[4];

        if (*(u32 *)(r + 0x90) == 0)
            continue;
        for (c = 0; c < 3; c++)
            ((float *)(r + 0x40))[c] = ((float *)PS2_PTR(*(u32 *)(r + 0x90)))[c];
        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) == 0)
            v = (float *)(g_005B4BC0[k] + 0x1E0);
        else
            v = (float *)((u8 *)PS2_PTR(g_0073C480) + k * 0x240 + 0x1E0);
        unit_xyz(n, v);
        if (0.0f == n[0] && 0.0f == n[1] && 0.0f == n[2])
            for (c = 0; c < 3; c++)
                n[c] = ((float *)PS2_PTR(0x70000020))[c];
        for (c = 0; c < 3; c++)
            ((float *)(r + 0x50))[c] = n[c];
        *(float *)(r + 0x60) = 0.0f;
        *(float *)(r + 0x64) = -1.0f;
        *(float *)(r + 0x68) = 0.0f;
        func_001142A0(r);
    }
}

/* ---- 3D voices (at sound record +0x140: +0 point, +0x10 velocity, +0x20 near, +0x24 far,
 * +0x28 roll-off, +0x2C Doppler factor, +0x30 level, +0x34 / +0x38 left / right out, +0x3C
 * pitch ratio out, +0x40 centre radius, +0x44 fade end) ---- */

#define VF(v, o) (*(float *)((v) + (o)))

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

/* 0x002A5880, 0x164 bytes. The 0x107 sound records' voices each frame: those playing at a
 * point take its position and are heard by the nearer listener (the second one when it has a
 * point and is at most as far). */
void func_002A5880(void)
{
    u32 h;

    for (h = 0; h < 0x107; h++) {
        u8 *v = SOUND_REC(h) + 0x140, *l = LISTENER_REC;
        float *pt, *l0, *l1, a, b, d[3];
        int c;

        if (*(u32 *)(v + 0x50) == 0 || *(int *)(v + 0x54) <= 0)
            continue;
        pt = (float *)PS2_PTR(*(u32 *)(v + 0x50));
        for (c = 0; c < 3; c++)
            VF(v, c * 4) = pt[c];
        if (*(u32 *)(LISTENER_REC + 0xA0 + 0x90) != 0) {
            static const float zero[4];  /* (the original reads PS2 address 0 without a point) */

            l0 = *(u32 *)(LISTENER_REC + 0x90) != 0 ? (float *)PS2_PTR(*(u32 *)(LISTENER_REC + 0x90))
                                                     : (float *)zero;
            l1 = (float *)PS2_PTR(*(u32 *)(LISTENER_REC + 0xA0 + 0x90));
            for (c = 0; c < 3; c++)
                d[c] = l0[c] - pt[c];
            a = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            for (c = 0; c < 3; c++)
                d[c] = l1[c] - pt[c];
            b = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            if (b <= a)
                l = LISTENER_REC + 0xA0;
        }
        func_00114490(v, l);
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
