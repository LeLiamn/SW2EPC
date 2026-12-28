/*
 * event_misc.c - effect object placement, a photo-mode-like side view, counter chances, base
 * officer guards, event sparks and item slots, event rope collisions and troop target moves.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EVENT_MISC_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 (atan2 x, z) */
u8 *func_0014F810(u8 *m, u8 k);                  /* (model.c) a node's matrix for this frame */
u8 *func_001D78D0(u16 k);                        /* (event_run.c) a spark slot for id `k` */

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

extern u32 g_00669D60[];                 /* the settings */
#define SETTINGS_FLAGS g_00669D60[0x80]
#define GAME_CLOCK (*(int *)&g_00669D60[0x8F])
extern int g_0045D3E0;                   /* (small data) the player */
#define PLAYER_NO g_0045D3E0
extern u32 g_0045D2C0, g_0045D340;       /* (small data) the current camera, the one kept (addresses) */
#define CAMERA_A g_0045D2C0
#define CAMERA ((u8 *)PS2_PTR(g_0045D2C0))
extern int g_0045D378;                   /* (small data) */
extern u8 g_006D3390[];                  /* a camera copy */
extern u8 g_0072D110[];
extern float g_00424D00[4];              /* up */
#define SP_LIST (*(int *)PS2_PTR(0x70000D60))
#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM100() (SEED = SEED * 0x41C64E6D + 0x3039, ((SEED >> 16) & 0xFFFF) % 100)

typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

/* The officer record of officer id `i` (game state 0x00693970 + 0x100C0). */
extern float g_004084F0[4];              /* up */
extern u8 g_00693970[];
#define OFFICER(i) (g_00693970 + (i) * 0xC0 + 0x100C0)

/* Per player event state (0x38 bytes): +0 the actors (addresses), +0x18 their kinds (u16). */
extern u8 g_00730DE0[];
#define EV_STATE() (g_00730DE0 + PLAYER_NO * 0x38)
#define EV_ACTOR(k) ((u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(*(u32 *)EV_STATE()) + (k) * 4)))
#define EV_KIND(k) (*(u16 *)((u8 *)PS2_PTR(*(u32 *)(EV_STATE() + 0x18)) + (k) * 2))

/* Reads the event command's next argument into `out` (as in event_cmds.c). */
#ifdef SW2E_PC
#define ARG_NEXT(f) ({ u8 *q_ = PS2_LOADP(u8 *, (f)); PS2_STOREP(u8 *, (f), q_ + 1); *q_; })
#else
#define ARG_NEXT(f) (*(PS2_LOADP(u8 *, (f)))++)
#endif
#define ARG(p, out) do {                                                \
    u8 *t_ = PS2_LOADP(u8 *, (p) + 0x10), *s_;                          \
    PS2_STOREP(u8 *, (p) + 0x10, t_ + 1);                               \
    s_ = PS2_LOADP(u8 *, (p) + 0x14);                                   \
    PS2_STOREP(u8 *, (p) + 0x14, s_ + 1);                               \
    *(u32 *)((p) + 0xC) = func_001D6BD0((unsigned int *)((out)), (unsigned int *)PS2_PTR(*(u32 *)((p) + 0xC)), *t_, *s_); \
} while (0)

extern float g_007309F0[];               /* the shared spark point */
extern u32 g_0040C9F0[];                 /* the event models' draw flags */
extern u16 g_0040C940[];                 /* the event models' files */

/* The player's draw flags for event models. */

/* The rotation matrix of `rot` (VU0 micro subroutine 0x40) into m. */
#ifdef SW2E_PC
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

/* 0x001C7FC0, 0x168 bytes, matching. A new effect object of model file `k` at position `a` (a PS2
 * address): without direction `b`, the scratchpad matrix (0x70000000) moved there; with it, a
 * frame whose third row is the direction, first row direction x up (0x004084F0), second row
 * first x third. 0 without a position. */
u8 *func_001C7FC0(int k, int a, int b, u32 f)
{
    float m[4][4];
    u8 *o = 0;
    u8 *pos = (u8 *)PS2_PTR(a), *dir = (u8 *)PS2_PTR(b);
    u32 how = f;

    if (pos != 0) {
        if (dir == 0) {
            float *out = m[0];

            m4_move(out, PS2_PTR(0x70000000), pos);
        } else {
            v4_copy(m[3], pos);
            v4_normal(m[2], dir);
            v4_cross(m[0], m[2], g_004084F0);
            v4_cross(m[1], m[0], m[2]);    /* (from the first row before it is normalized) */
            v4_normal(m[0], m[0]);
            v4_normal(m[1], m[1]);
        }
        o = func_001C7DB0(k, m[0], how);
    }
    return o;
}

/* Whether the settings hide the screen effects. */
static inline int screen_off(void)
{
    int off = 1;

    if ((SETTINGS_FLAGS & 0x20000) == 0 && (SETTINGS_FLAGS & 0x40000) == 0)
        off = 0;
    return off;
}

/* 0x001C95C0, 0x2A8 bytes, matching. Draws the effect lists again (list 8) through a copy of the current
 * camera (0x006D3390, view angle 15 degrees) moved sideways: `mode` 0 / 1 by +55 / -55 along
 * the side axis, 2 / 3 by +25 / -25 and -15 / +15 along up (0x00424D00). Skipped when the
 * settings flags 0x20000, 0x40000 or 0x100000 are set or 0x0072D110 is 0. `a` is kept at
 * 0x0045D378, the camera at 0x0045D340. */
void func_001C95C0(int a, int mode)
{
    float s[4], d[4];
    u8 *eye, *at;
    int off = screen_off();
    u32 paused = SETTINGS_FLAGS & 0x100000;

    if (off == 0 && paused == 0 && *(int *)g_0072D110 != 0) {
        g_0045D378 = a;
        SP_LIST = 8;
        g_0045D340 = CAMERA_A;
        func_00118AC0((u32 *)g_006D3390, CAMERA, 0x240);
        CAMERA_A = PS2_ADDR(g_006D3390);
        *(float *)(CAMERA + 0x224) = 0.2617994f;
        *(u32 *)(CAMERA + 0x220) = 0;
        eye = CAMERA + 0x1C0;
        at = CAMERA + 0x1D0;
        v4_sub(d, at, eye);
        v4_cross(s, d, g_00424D00);
        v4_normal(s, s);
        if (mode == 0) {
            v4_scale(s, s, 55.0f);
        } else if (mode == 1) {
            v4_scale(s, s, -55.0f);
        } else if (mode == 2) {
            v4_scale(s, s, 25.0f);
            v4_scale(d, g_00424D00, -15.0f);
            v4_add(s, d, s);
        } else {
            v4_scale(s, s, -25.0f);
            v4_scale(d, g_00424D00, 15.0f);
            v4_add(s, d, s);
        }
        v4_add(CAMERA + 0x1C0, CAMERA + 0x1C0, s);
        v4_add(CAMERA + 0x1D0, CAMERA + 0x1D0, s);
        func_0017AC50(g_006D3390);
        func_001C9070();
        func_001C9A40();
        func_001CA620();
        func_001C9A90();
        CAMERA_A = g_0045D340;
        func_0017AC50(CAMERA);
    }
    SP_LIST = 0;
}

/* Whether an officer of weapon kind `k` can counter (kinds 8 to 11). */
static inline int is_counter_kind(u8 k)
{
    int ok = 0;

    if (k >= 8 && k < 0xC)
        ok = 1;
    return ok;
}

/* `n` chances in 100. */
static inline int chance(u32 n)
{
    return RANDOM100() < n ? 1 : 0;
}

/* 0x001D0FF0, 0x174 bytes, matching. Whether unit `u` (an officer of kinds 8-11 whose weapon data +0x18
 * has bit 2) counters the hit `hit` from computer unit `v` (player byte +0x14E >= 2), facing it
 * (its direction +0x70 against `dir` not negative): hit flags +0x28 need 0x40000000 without
 * 0x4000000; chance from func_002051F0 in percent. */
int func_001D0FF0(u8 *u, u8 *v, u8 *hit, float *dir)
{
    u8 *off = OFFICER(*(short *)(u + 0x178));
    u32 fl, n;
    float zero;

    if (!is_counter_kind(PS2_LOADP(u8 *, off + 0x68)[0x1C]))
        return 0;
    if ((*(u32 *)(PS2_LOADP(u8 *, u + 0x210) + 0x18) & 2) == 0)
        return 0;
    if (v[0x14E] >= 2)
        return 0;
    fl = *(u32 *)(hit + 0x28);
    if ((fl & 0x40000000) == 0)
        return 0;
    if ((fl & 0x4000000) != 0)
        return 0;
    zero = 0.0f;
    if (!(zero <= v_dot(u + 0x70, dir)))
        return 0;
    func_001F14E0(off);
    n = func_002051F0(off, 1);
    if (!chance(n))
        return 0;
    return 1;
}

/* 0x001D1170, 0x1F0 bytes, matching. Whether computer unit `u` (an officer of kinds 8-11, weapon data
 * +0x18 without 0x8000000, +0x1C with 0x400) counters the hit `hit` from player unit `v`:
 * unless the hit flags +0x28 have 0x4000000 or 0x8000000 it must not face away (direction
 * +0x70 against `dir` positive means no); full chance when `v` has flag bit 1 at +0x19C or
 * the hit flag 0x40000000, half with +0x2C bit 0x400, else none. */
int func_001D1170(u8 *u, u8 *v, u8 *hit, float *dir)
{
    u8 *off, *w;
    u32 fl, n;
    float zero;

    if (u[0x14E] < 2)
        return 0;
    off = OFFICER(*(short *)(u + 0x178));
    if (!is_counter_kind(PS2_LOADP(u8 *, off + 0x68)[0x1C]))
        return 0;
    w = PS2_LOADP(u8 *, u + 0x210);
    if (*(u32 *)(w + 0x18) & 0x8000000)
        return 0;
    if ((*(u32 *)(w + 0x1C) & 0x400) == 0)
        return 0;
    if (v[0x14E] >= 2)
        return 0;
    fl = *(u32 *)(hit + 0x28);
    if (!(fl & 0x4000000) && !(fl & 0x8000000)) {
        zero = 0.0f;
        if (zero < v_dot(u + 0x70, dir))
            return 0;
    }
    if (((Bits8 *)(v + 0x19C))->f1)
        n = func_002051F0(off, 1);
    else if (fl & 0x40000000)
        n = func_002051F0(off, 1);
    else if (*(u32 *)(hit + 0x2C) & 0x400)
        n = (u32)func_002051F0(off, 1) >> 1;
    else
        return 0;
    if (!chance(n))
        return 0;
    return 1;
}

/* A ground position, copied whole; what 0x001B9430 reads for a new officer. */
typedef union {
    long long all;
    float xz[2];
} Place;
typedef struct {
    u32 f00[2];
    u32 f08;
    u32 f0c[5];
    float angle;                     /* +0x20 */
    u32 f24;
    Place from, to;                  /* +0x28, +0x30 */
    u32 f38[16];
    u8 f78, f79, f7a[6];
    u32 flags;                       /* +0x80 */
    u32 f84;
} GuardRec;
extern ps2ptr g_006AA59C[];              /* the players' guards */
#define WRAP_PI(a) (PI_F < (a) ? (a) - TWO_PI_F : -PI_F >= (a) ? TWO_PI_F + (a) : (a))

static inline u32 has(ps2ptr p)
{
    return p != 0;
}

/* 0x001D1610, 0x36C bytes, matching. Player `p`'s unit `u` calls a guard officer: two effects (0x45,
 * 0x46) at the unit; then (not in the modes of settings flags 0x1400000C, and when the place
 * passes func_00190610) the player's guard (table 0x006AA59C) is reused, or a free one taken
 * (func_001D1540), or a new one placed at the unit's cell (func_001B9430); marked 0x1000000,
 * sent to the unit (func_002072C0) unless an old one is already close (squared distance <=
 * scratchpad 0x70000170), and given player officer record `p` (+8). Failures set bit 6 of
 * +0x19F. */
void func_001D1610(u8 *u, int p)
{
    Place cell;
    GuardRec r;
    ps2ptr *slot;
    u8 *g, *me, *old;
    u32 fx;
    int had;

    fx = func_0016C040(u) != 0 ? 0x200 : 0;
    if ((g_00669D60[0x80] & 2) == 0) {
        SP_LIST = 3;
        func_001C8780(0x45, PS2_ADDR(u), 0xB, fx);
    }
    SP_LIST = 0;
    func_001C8780(0x46, PS2_ADDR(u), 0xB, fx);
    if ((g_00669D60[0x80] & 0x1400000C) != 0) {
        ((Bits8 *)(u + 0x19F))->f6 = 1;
        return;
    }
    if (func_00190610(u + 0x40, 8) != 0) {
        ((Bits8 *)(u + 0x19F))->f6 = 1;
        return;
    }
    slot = &g_006AA59C[p];
    old = (u8 *)PS2_PTR(*slot);
    had = old != 0;
    if (had) {
        g = old;
    } else {
        g = (u8 *)PS2_PTR(func_001D1540());
        if (g != 0) {
            had = 1;
        } else {
            func_00191200((float *)&cell, u + 0x40);
            r.from.all = cell.all;
            r.to.all = cell.all;
            r.angle = WRAP_PI(*(float *)(u + 0x54));
            r.f79 = 0;
            r.f08 = 0;
            r.f84 = 0;
            r.flags = 0;
            g = func_001B9430((u8 *)&r, 0);
            if (g == 0) {
                ((Bits8 *)(u + 0x19F))->f6 = 1;
                return;
            }
            *(long long *)(g + 0x30) = ((r.flags & 0x20000) != 0 ? &r.to : &r.from)->all;
        }
        if (has(*slot)) {
            *(u32 *)((u8 *)PS2_PTR(*slot) + 0xB8) &= 0xFFF9FFFF;
            *(u32 *)((u8 *)PS2_PTR(*slot) + 0xBC) &= 0xFEFFFFFF;
            *slot = 0;
        }
        *(u32 *)(g + 0xB8) |= p == 0 ? 0x20000 : 0x40000;
        *slot = PS2_ADDR(g);
    }

    *(u32 *)(g + 0xBC) |= 0x1000000;
    if (had) {
        u8 *to = PS2_LOADP(u8 *, g + 0x14) + 0x40;

        if (v_dist2(u + 0x40, to) <= *(float *)PS2_PTR(0x70000170))
            goto close;
    }
    func_002072C0(g, PS2_ADDR(u + 0x40));
close:
    me = OFFICER(p);
    if (PS2_LOADP(u8 *, g + 8) != me)
        *(u32 *)(g + 0xBC) &= ~2u;
    PS2_STOREP(u8 *, g + 8, me);
}

/* 0x001D7D90, 0x3A8 bytes, matching. Event command: spark object `e` gets event model `b` (flags of
 * entry `c`) placed at (x, y, z) turned by three angles in degrees, in the event's frame (its
 * angle +0x2C, origin +0x30), drawn in list 0xB. */
void func_001D7D90(u8 *p)
{
    u16 b, c, e;
    float pos[4], rot[4], m[4][4];
    u8 *o;

    ARG(p, &b);
    ARG(p, &c);
    ARG(p, &pos[0]);
    ARG(p, &pos[1]);
    ARG(p, &pos[2]);
    pos[3] = 1.0f;
    ARG(p, &rot[0]);
    rot[0] = PI_F * rot[0] / 180.0f;
    ARG(p, &rot[1]);
    rot[1] = PI_F * rot[1] / 180.0f;
    ARG(p, &rot[2]);
    rot[2] = PI_F * rot[2] / 180.0f;
    rot[3] = 0.0f;
    ARG(p, &e);
    o = func_001D78D0(e);
    m4_unit(m);
    m4_rot(m, rot);
    m4_move(m, m, pos);
    m4_turn_y(m, m, *(float *)(p + 0x2C));
    m4_move(m, m, p + 0x30);
    SP_LIST = 0xB;
    if (o != 0) {
        u32 f = g_0040C9F0[c];

        if (PLAYER_NO == 0)
            f |= 0x40;
        else if (PLAYER_NO == 1)
            f |= 0x80;
        PS2_STOREP(u8 *, o + 0x14, func_001C7DB0(g_0040C940[b], m[0], f));
    }
}

/* 0x001D8590, 0x3A8 bytes, matching. Event command: spark object `e` follows the shared spark point
 * (0x007309F0: position read here, then velocity +0x10 and acceleration +0x20) with event
 * model `a` (flags of entry `b`); the position is turned into the event's frame (angle +0x2C,
 * origin +0x30). The object goes to state 1. */
void func_001D8590(u8 *p)
{
#ifndef SW2E_PC
    u8 *func_001C84B0(int k, u8 *m, float *v, u32 f);   /* (a pointer here) */
#define START_SPARK(k, m, v, f) func_001C84B0(k, m, v, f)
#else
#define START_SPARK(k, m, v, f) func_001C84B0(k, m, PS2_ADDR(v), f)
#endif
    u16 e, a, b;
    u8 *o;
    float *s, m[4][4];
    u32 f;

    ARG(p, &a);
    ARG(p, &b);
    ARG(p, &e);
    o = func_001D78D0(e);
    if (o == 0)
        return;
    s = g_007309F0;
    ARG(p, &s[0]);
    ARG(p, &s[1]);
    ARG(p, &s[2]);
    s[3] = 1.0f;
    ARG(p, &s[4]);
    ARG(p, &s[5]);
    ARG(p, &s[6]);
    s[7] = 0.0f;
    ARG(p, &s[8]);
    ARG(p, &s[9]);
    ARG(p, &s[10]);
    s[11] = 0.0f;
    m4_unit(m);
    m4_turn_y(m, m, *(float *)(p + 0x2C));
    m4_apply(s, m, s);
    v4_add(s, s, p + 0x30);
    SP_LIST = 0xB;
    f = g_0040C9F0[b];
    if (PLAYER_NO == 0)
        f |= 0x40;
    else if (PLAYER_NO == 1)
        f |= 0x80;
    PS2_STOREP(u8 *, o + 0x1C, START_SPARK(g_0040C940[a], (u8 *)s, s + 4, f));
    o[0x27] = 1;
}

static inline u8 *ev_actor(int k) { return EV_ACTOR(k); }
/* 0x001DBD50, 0x2F0 bytes, matching. Pushes the points of rope `o` (+0x10 the points, +0x1C their count)
 * out of the capsule (radius 17.4) along the actor's bone from node 0x11 to twice the way to
 * node 0x10; the actor is the event actor of record `r`'s second end (+8, its +0x14). */
void func_001DBD50(u8 *r, u8 *o)
{
    float a[4], b[4], d[4], c[4], e[4];
    float one = 1.0f;
    u8 *actor, *m;
    int k;

    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = 0.0f;
    a[3] = 1.0f;
    b[0] = 0.0f;
    b[1] = 0.0f;
    b[2] = 0.0f;
    b[3] = 1.0f;
    actor = ev_actor(*(u16 *)(PS2_LOADP(u8 *, r + 8) + 0x14));
    m = func_0014F810(actor, 0x11);
    m4_apply(a, m, a);
    m = func_0014F810(actor, 0x10);
    m4_apply(b, m, b);
    v4_sub(d, b, a);
    v4_add(b, b, d);
    v4_scale(d, d, 2.0f);
    for (k = 0; k < *(int *)(o + 0x1C); k++) {
        u8 *p;
        float t;

        v4_sub(c, p = PS2_LOADP(u8 *, o + 0x10) + k * 16, a);
        t = v_dot(c, d) / v_dot(d, d);
        if (0.0f < t && t < one) {
            v4_scale(c, d, t);
            v4_add(c, c, a);
            v4_sub(e, p, c);
            if (v_dist(e, PS2_PTR(0x700000C0)) < 17.4f) {
                v4_normal(e, e);
                v4_scale(e, e, 17.4f);
                v4_add(p, e, c);
            }
        }
    }
}

#ifdef SW2E_PC
typedef struct { u32 w[4]; } Quad;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Quad;
#endif

static inline u16 ev_kind(int k)
{
    return EV_KIND(k);
}

/* A node offset (the original copies the whole union, member after member). */
typedef union {
    Quad q;
    float f[4];
    struct { float x, y, z, w; } p;
    struct { float r, g, b, a; } c;
} Offset;
extern Offset g_0040CB90, g_0040CBA0, g_0040CBB0;

/* 0x001DC040, 0x268 bytes, matching. Rope `o`'s ends each frame: owner record `r` (+0x28); the last point
 * at node 0x15 of `r`'s actor (+0xC) with offset 0x0040CBB0 (y negated for actor kind 0x14),
 * after the capsule push (func_001DBD50); the first point at node 0x11 of the other end's actor
 * with offset 0x0040CBA0 when `o` is `r`'s first rope, else 0x0040CB90. */
void func_001DC040(u8 *o)
{
    int bone = 0x15;
    Offset va = g_0040CB90;
    Offset vb = g_0040CBA0;
    Offset vc = g_0040CBB0;
    u8 *r = PS2_LOADP(u8 *, o + 0x28);
    u8 *m;
    float *v;

    m = func_0014F810(ev_actor(*(u16 *)(r + 0xC)), bone);
    func_001DBD50(r, o);
    if (ev_kind(*(u16 *)(r + 0xC)) == 0x14)
        vc.f[1] = -vc.f[1];
    m4_apply(PS2_LOADP(u8 *, o + 0x10) + (*(int *)(o + 0x1C) - 1) * 16, m, vc.f);
    v = PS2_LOADP(u8 *, r) == o ? vb.f : va.f;
    m = func_0014F810(ev_actor(*(u16 *)(PS2_LOADP(u8 *, r + 8) + 0x14)), 0x11);
    m4_apply(PS2_LOADP(u8 *, o + 0x10), m, v);
}

/* |x| by its sign bit. */
#ifdef SW2E_PC
#define f_absbit(x) fabsf(x)
float fabsf(float x);
#else
static inline float f_absbit(float x)
{
    float r;

    asm {
        .set noreorder
        mfc1 $10, x
        lui $9, 0x7FFF
        ori $9, $9, 0xFFFF
        and $10, $10, $9
        mtc1 $10, r
        .set reorder
    }
    return r;
}
#endif

/* The rough distance of two ground points: the longer side plus half the other. */
static inline float rough_dist(float *a, float *b)
{
    float x = f_absbit(a[0] - b[0]);
    float z = f_absbit(a[1] - b[1]);

    return x < z ? 0.0f + z + 0.5f * x : 0.0f + x + 0.5f * z;
}

/* 0x001EB2E0, 0x348 bytes, matching. Moves troop `o`'s position (+0x30) toward point `p` by the time
 * since +0x6C (clock 0x00669F9C) times its speed (func_00349CA0) times 1.2, distances measured
 * as max + min / 2; far targets (over 10000) scale the step, and when 10000 or more away it
 * also faces the point (+0x20). Flags +0x84: 0x40 moved, 0x80 still far. Not in the modes of
 * settings flags 0x10000008. */
void func_001EB2E0(u8 *o, float *p)
{
    Place goal, cur;
    float step, dist, far_dist;
    int far;

    if ((SETTINGS_FLAGS & 0x10000008) != 0)
        return;
    step = 1.2f * ((float)(GAME_CLOCK - *(int *)(o + 0x6C)) * func_00349CA0(o));
    goal.all = ((*(u32 *)(o + 0x80) & 0x20000) != 0 ? (Place *)(o + 0x30) : (Place *)(o + 0x28))->all;
    far = 0;
    cur.all = *(long long *)(o + 0x30);
    dist = rough_dist(cur.xz, p);
    far_dist = rough_dist(goal.xz, p);
    if (!(far_dist <= 10000.0f)) {
        far = 1;
        dist = dist * (5000.0f / far_dist);
    }
    if (!(func_0018C3F0(cur.xz, p) < 10000.0f)) {
        float dz = p[1] - cur.xz[1], dx = p[0] - cur.xz[0];
        float a = f_angle(dx, dz);

        *(float *)(o + 0x20) = WRAP_PI(a);
    }
    if (dist < step) {
        far = 0;
        *(long long *)(o + 0x30) = *(long long *)p;
    } else {
        float k = step / dist;

        goal.xz[0] = 0.0f + cur.xz[0] + k * (p[0] - cur.xz[0]);
        goal.xz[1] = 0.0f + cur.xz[1] + k * (p[1] - cur.xz[1]);
        *(long long *)(o + 0x30) = goal.all;
    }
    *(u32 *)(o + 0x84) |= 0x40;
    if (far != 0)
        *(u32 *)(o + 0x84) |= 0x80;
    else
        *(u32 *)(o + 0x84) &= ~0x80;
}

/* 0x001EC530, 0x88 bytes, matching. Troop `o`'s order step by its order kind (+0x7B). */
void func_001EC530(u8 *o)
{
    switch (o[0x7B]) {
    case 0:
        func_001EC4E0((int)PS2_ADDR(o));
        break;
    case 1:
        func_001EC450(o);
        break;
    case 2:
        func_001EC3C0(o);
        break;
    case 3:
        func_001EC380(o);
        break;
    case 4:
        break;
    case 5:
        func_001EC2A0((int)PS2_ADDR(o));
        break;
    }
}

/* A point (x, z), copied as one 64-bit word; a map cell (x, z bytes, compared as one halfword). */
typedef struct { float v[2]; } __attribute__((aligned(8))) TroopPt;
typedef union { u8 b[2]; u16 h; } TroopCell;
typedef struct {
    u32 target;                /* +0x00 the target troop (address) */
    u8 unknown_4[0x18];
    u32 aim;                   /* +0x1C its target point (address) */
    u8 unknown_20[8];
    TroopPt pos;               /* +0x28 */
    TroopPt ride;              /* +0x30 the position used with flag 0x20000 */
    TroopPt goal;              /* +0x38 */
    u8 unknown_40[6];
    u16 cell;                  /* +0x46 */
    u8 unknown_48[0x33];
    u8 order;                  /* +0x7B */
    u8 unknown_7c[4];
    u32 flags;                 /* +0x80 */
    u32 done;                  /* +0x84 */
} Troop;

static inline int goal_set(Troop *t)
{
    int r = 1;

    if (0.0f == t->goal.v[0])
        r = 0;
    return r;
}
/* Flag 1 without 0x08C40002. */
static inline int troop_active(u32 f)
{
    int ok = 0;

    if ((f & 1) && ((f & 0x08C40002 ? 1 : 0) ^ 1))
        ok = 1;
    return ok;
}
/* Where the troop is. */
static inline TroopPt *troop_pos(Troop *t)
{
    return t->flags & 0x20000 ? &t->ride : &t->pos;
}
/* The centre of cell `c` (cells of 1000). */
static inline void troop_centre(TroopPt *p, const TroopCell *c)
{
    float x = (float)(int)c->b[0] * 1000.0f + 500.0f + 0.0f;
    float z = (float)(int)c->b[1] * 1000.0f + 500.0f + 0.0f;

    p->v[0] = x;
    p->v[1] = z;
}

/* 0x001ED580, 0x374 bytes, matching. Troop `o` follows its target troop (+0): when the target is active
 * (flag 1 without 0x08C40002) its target point +0x1C is taken over and `o`'s goal (+0x38) set:
 * the target's goal (or position), for order kind 5 the centre of a cell picked by
 * func_001F1640 near it; when that cell is near `o`'s own (+0x46, func_0018C420 < 5) `o` stays
 * where it is, else the centre of another cell picked near it. A target with flag 0x800000
 * gives a target point from func_001EE210. 1 when `o` got an order. */
int func_001ED580(u8 *p)
{
    Troop *o = (Troop *)p, *t;
    TroopPt pt, goal;
    TroopCell big, big2, near, cell;
    int x, z;
    u32 f;

    t = (Troop *)PS2_PTR(o->target);
    if (o->target == 0)
        return 0;
    f = t->flags;
    if (!troop_active(f)) {
        if (f & 0x800000) {
            o->aim = func_001EE210((int)PS2_ADDR(o));
            o->done |= 0x10;
            return 1;
        }
        return 0;
    }
    if (t->aim ? 1 : 0) {
        o->aim = t->aim;
        o->done |= 0x10;
    }
    if (goal_set(t))
        goal = t->goal;
    else
        goal = *troop_pos(t);
    if (o->order == 5) {
        big.b[0] = (int)goal.v[0] / 5000;
        big.b[1] = (int)goal.v[1] / 5000;
        func_001F1640(big.b, (short *)&near);
        troop_centre(&pt, &near);
    } else {
        pt = goal;
    }
    x = (int)pt.v[0];
    z = (int)pt.v[1];
    cell.b[0] = x / 1000;
    cell.b[1] = z / 1000;
    near.h = o->cell;
    if (func_0018C420(near.b, cell.b) < 5) {
        o->goal = *troop_pos(o);
        o->done |= 0x10;
    } else {
        big2.b[0] = x / 5000;
        big2.b[1] = z / 5000;
        func_001F1640(big2.b, (short *)&near);
        if (cell.h == near.h)
            func_001F1640(big2.b, (short *)&near);
        troop_centre(&pt, &near);
        o->goal = pt;
        o->done |= 0x10;
    }
    return 1;
}

/* A point of the ground, copied whole; a cell. */
typedef union {
    long long all;
    struct { float x, z; } p;
} Goal;
typedef union {
    u16 all;
    struct { u8 x, z; } p;
} Cell;
#define PLACE(o) ((Goal *)((*(u32 *)((o) + 0x80) & 0x20000) != 0 ? (o) + 0x30 : (o) + 0x28))

/* 0x001EE9C0, 0x1AC bytes, matching. Gives troop `o` order kind `k` (+0x7B): kinds 3 and 4 (hold) take
 * its own position as goal (+0x38) with its cell (+0x48, cells of 1000) and big cell (+0x44,
 * of 5000), flags +0x84 0x100000 without 0x80000; other kinds clear the goal, cells and target
 * point (+0x1C). Flag 0x10 (order changed) always. */
void func_001EE9C0(u8 *o, u8 k)
{
    Goal g;
    Cell cell, big;

    o[0x7B] = k;
    switch (k) {
    case 3:
    case 4:
        *(Goal *)(o + 0x38) = *PLACE(o);
        *(u32 *)(o + 0x84) |= 0x10;
        break;
    }
    switch (k) {
    case 3:
    case 4:
        g = *PLACE(o);
        *(Goal *)(o + 0x38) = g;
        *(u32 *)(o + 0x84) |= 0x10;
        cell.p.x = (int)g.p.x / 1000;
        cell.p.z = (int)g.p.z / 1000;
        big.p.x = (int)g.p.x / 5000;
        big.p.z = (int)g.p.z / 5000;
        *(u16 *)(o + 0x44) = big.all;
        *(u16 *)(o + 0x48) = cell.all;
        *(u32 *)(o + 0x84) &= 0xFFF7FFFF;
        *(u32 *)(o + 0x84) |= 0x100000;
        break;
    default:
        *(u32 *)(o + 0x38) = 0;
        *(u32 *)(o + 0x3C) = 0;
        *(u32 *)(o + 0x84) |= 0x10;
        o[0x44] = 0;
        o[0x45] = 0;
        *(u32 *)(o + 0x1C) = 0;
        *(u32 *)(o + 0x84) |= 0x10;
        o[0x48] = 0;
        o[0x49] = 0;
    }
}
