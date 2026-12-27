/*
 * stage_fx_digits.c - battlefield scripted object steps (falling pieces, thrown rocks, launched
 * effects, drifting particles, spawned debris) and some 2D menu parts (cursor bars, stat gauge
 * ratios, number and timer drawing, a 4 x 10 item grid).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_STAGE_FX_DIGITS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC
/* The original callers set the floats up in the callee's real order (same registers). */
#define SW2E_OWN_PROTO_func_001ABCE0
void func_001ABCE0(unsigned char *, int, float *, const unsigned int *, float, float, int, int);
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(p, id, pos, rgba, f1, f2, a, b)
#else
#define DRAW_IMAGE_RGBA(f1, f2, p, id, pos, rgba, a, b) func_001ABCE0(f1, f2, p, id, pos, rgba, a, b)
#endif
#ifndef SW2E_PC
/* The original caller does not mask the last argument of this one. */
#define func_0027E990 func_0027E990_byte
/* The direction is a pointer for it. */
#define func_001C84B0 func_001C84B0_address
/* The time step (f12) is set last for these. */
#define func_002BAF70 func_002BAF70_step_first
#define func_002BAF90 func_002BAF90_step_first
#endif
#include "sw2e_protos.h"
float func_002B9DC0(float a, float b);
#ifndef SW2E_PC
#undef func_0027E990
#undef func_001C84B0
#undef func_002BAF70
#undef func_002BAF90
void *func_0027E990(int, unsigned char *, int);
unsigned char *func_001C84B0(int, unsigned char *, const void *, int);
#define START_1C84B0(id, pos, dir, mode) func_001C84B0(id, pos, dir, mode)
void func_002BAF70(unsigned char *, float);
int func_002BAF90(unsigned char *, float *, float);
#define STEP_2BAF70(dt, body) func_002BAF70(body, dt)
#define STEP_2BAF90(dt, body, m) func_002BAF90(body, m, dt)
#else
#define STEP_2BAF70(dt, body) func_002BAF70(dt, body)
#define STEP_2BAF90(dt, body, m) func_002BAF90(dt, body, m)
#define START_1C84B0(id, pos, dir, mode) func_001C84B0(id, pos, PS2_ADDR(dir), mode)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* Callees not in sw2e_protos.h (arguments as the machine code reads them). */
int func_001204B0(char *buf, const char *fmt, ...);    /* sprintf */

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define W32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define H16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define SX(v) ((u64)(s64)(int)(v))

#define SEED (*(u32 *)PS2_PTR(0x7000015C))            /* (scratchpad) the random seed */
#define SPAD_D60 (*(int *)PS2_PTR(0x70000D60))        /* (scratchpad) a draw mode? */
#define SCREEN_SCALE (*(int *)PS2_PTR(0x70000154))    /* (scratchpad) the screen's vertical scale */
#ifdef SW2E_PC
#define G_0045D2FC (*(u32 *)PS2_PTR(0x0045D2FC))      /* (small data) PS2 address of a 0x48-byte record table */
#define G_0045D5C4 (*(u8 *)PS2_PTR(0x0045D5C4))       /* (small data) */
#define G_0045D5BC (*(u32 *)PS2_PTR(0x0045D5BC))      /* (small data) number of launched effects */
#define G_0045D5C0 (*(int *)PS2_PTR(0x0045D5C0))      /* (small data) next block of 0x7957A0 */
#define G_0045D590 (*(u32 *)PS2_PTR(0x0045D590))      /* (small data) used particle list */
#define G_0045D598 (*(float *)PS2_PTR(0x0045D598))    /* (small data) time of the next particle */
#define G_0045D5A0 (*(u32 *)PS2_PTR(0x0045D5A0))      /* (small data) the particle source object */
#define G_0045CF50 (*(u32 *)PS2_PTR(0x0045CF50))      /* (small data) the digit font record */
#else
extern int g_0045D2FC;
#define G_0045D2FC g_0045D2FC
extern u8 g_0045D5C4;
#define G_0045D5C4 g_0045D5C4
extern u32 g_0045D5BC;
#define G_0045D5BC g_0045D5BC
extern int g_0045D5C0;
#define G_0045D5C0 g_0045D5C0
extern u32 g_0045D590;
#define G_0045D590 g_0045D590
extern float g_0045D598;
#define G_0045D598 g_0045D598
extern u32 g_0045D5A0;
#define G_0045D5A0 g_0045D5A0
extern u32 g_0045CF50;
#define G_0045CF50 g_0045CF50
#endif
#define G_0068F0F8 (*(u64 *)PS2_PTR(0x0068F0F8))      /* TEX0 base of the menu textures */

/* The scripted object set-up copied by func_002C1C90 (0x40 bytes at 0x00795FC0): +0 record of
 * the first launcher, +1 record of the second, +2 sound offset, +4 chance of the first, +8/+0xC
 * interval range, +0x10/+0x20 the first launcher's start and target (object space), +0x30 the
 * area (x0, z0, x1, z1) of the second. */
#define SC ((u8 *)PS2_PTR(0x00795FC0))
/* The same set-up as a symbol (some functions reach it with lui per access). */
#ifdef SW2E_PC
#define SCA SC
#else
extern u8 g_00795FC0[];
#define SCA g_00795FC0
#endif

/* The frame's time step. */
static float frame_step(void)
{
    return func_0027F2B0();
}

/* ------------------------------------------------------------------------------------------- */

/* 0x002C1A60, 0x128 bytes, matching. Spawner handler (table at 0x004122D0): for scripted object `a` (an
 * action record: +0 the object, PS2 address) runs effect 2 on each of its model's parts (from the
 * object's +0x5A), then plays sound 0x219 at the middle of the model's two points (+0x10, +0x20)
 * moved by the object's matrix; when a sound handle is returned (not 0x107) its 3D range is set
 * (600, 3000, 5000, 0.5). */
void func_002C1A60(int e, int *a)
{
    u8 *o = (u8 *)PS2_PTR(a[0]);
    u32 first = o[0x5A];
    u16 *md = (u16 *)func_001FF140(H16(o, 0x54));
    float pos[4];
    u32 i;
    int h;

    (void)e;
    for (i = 0; i < md[1]; i++) {
        int k = first + i;

        func_002AEE00(k, 2);
    }
    v4_lerp(pos, md + 0x10, md + 8, 0.5f);
    m4_apply(pos, o, pos);
    h = func_002A6910(0x219, 0, (u8 *)pos);
    if (h != 0x107)
        func_002A5A60(h, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
}

/* 0x002C1CC0, 0xF8 bytes, matching. Launches a projectile of record SC[0] (table G_0045D2FC + 0x10, 0x48
 * bytes each) from the set-up's start point to its target, both moved by matrix `m` (object
 * space -> world), and plays sound 0x700 + SC[2] at the start. */
void func_002C1CC0(u8 *m)
{
    int k = SCA[0];
    u8 *tab = (u8 *)PS2_PTR(G_0045D2FC) + 0x10, *rec = tab + k * 0x48;
    float from[4], to[4];
    u8 *p;

    m4_apply(from, m, SCA + 0x10);
    m4_apply(to, m, SCA + 0x20);
    p = func_00177ED0();
    if (p != 0) {
        func_001ACA70(p, rec, from, to, 0);
        H16(p, 0x96) = G_0045D5C4;
        func_002A6910(SCA[2] + 0x700, 0, (u8 *)from);
    }
}

/* The projectile kinds (0x48 bytes each). */
static inline u8 *shot_kinds(void)
{
    return (u8 *)PS2_PTR(G_0045D2FC) + 0x10;
}

/* 0x002C1DC0, 0xB4 bytes, matching. Launches a projectile of record SC[1] at a random point of the
 * set-up's area (x in +0x30..+0x38, z in +0x34..+0x3C, ground height from func_001911A0),
 * falling from the scratchpad vector at 0x70000020. */
void func_002C1DC0(void)
{
    float xz[2];
    float at[4];
    u8 *p;
    u8 *rec;

    xz[0] = func_002B9DC0(F32(SCA, 0x30), F32(SCA, 0x38));
    xz[1] = func_002B9DC0(F32(SCA, 0x34), F32(SCA, 0x3C));
    func_001911A0(at, xz);
    rec = shot_kinds() + SCA[1] * 0x48;
    p = func_00177ED0();
    if (p != 0) {
        func_001ACA70(p, rec, at, (float *)PS2_PTR(0x70000020), 0);
        H16(p, 0x96) = G_0045D5C4;
    }
}

/* 0x002C1EF0, 0x188 bytes, matching. Kind step (table 0x0043FE40 +0x18) of action `a` (+0 object, +4 time,
 * +0xA random byte): each time an interval (from +8 to +0xC by the random byte / 255) passes and
 * the area is near, launches with chance +4 from the object (func_002C1CC0) or else into the area
 * (func_002C1DC0), then picks a new random byte. Returns 0 when the object has flag 8 at +0x69. */
int func_002C1EF0(u8 *a)
{
    float now = F32(a, 4);
    float prev = now - frame_step();
    float interval;

    for (;;) {
        if (prev <= 0.0f && 0.0f < now) {
            if (func_002C1E80() != 0) {
                if (func_002B9DC0(0.0f, 1.0f) < F32(SC, 4))
                    func_002C1CC0((u8 *)PS2_PTR(W32(a, 0)));
                else
                    func_002C1DC0();
            }
            SEED = SEED * 0x41C64E6D + 0x3039;
            a[10] = (u8)(SEED >> 16);
        }
        interval = F32(SC, 8) + ((float)a[10] * (F32(SC, 0xC) - F32(SC, 8))) / 255.0f;
        if (!(interval <= now))
            break;
        prev -= interval;
        now -= interval;
    }
    *(float *)(a + 4) = now;
    return !(((u8 *)PS2_PTR(W32(a, 0)))[0x69] & 8);
}

/* A free piece of a broken object. */
typedef struct {
    float pos[4], turn[4];               /* position, rotation quaternion */
    float vel[4], spin[4];
} Piece;

/* The rigid body made from one for a step. */
typedef struct {
    float m[16], inv[16], x_80[0x90 / 4];
    u32 piece, model, set, handlers;     /* PS2 addresses */
    float x_120, x_124;
    u32 x_128, x_12c;
} Body;

extern Piece g_007957A0[][0x10];         /* blocks of free pieces */
extern u8 g_00795FA0[], g_00441F10[];

/* Quaternion q normalised. */
#define quat_normal(q)                                              \
    do {                                                            \
        float s_[4];                                                \
                                                                    \
        v4_mul(s_, q, q);                                           \
        v4_div(q, q, v_sqrt(s_[3] + (s_[2] + (s_[0] + s_[1]))));    \
    } while (0)

#pragma push
#pragma opt_loop_invariants off
/* 0x002C25B0, 0x1FC bytes, matching. Kind step (table 0x0043FE40 +0x18): moves the free pieces of
 * action `a`'s object (block 0x7957A0 + a[0xA] * 0x400, 0x40 bytes per model part: +0 position,
 * +0x10 rotation quaternion, +0x20 velocity, +0x30 spin): position += velocity * dt, rotation
 * turned by spin * dt and normalised, then a rigid body (0x130 bytes on the stack: +0x110 the
 * piece, +0x114 the part's model, +0x118 0x795FA0, +0x11C the handler table 0x441F10, +0x120 /
 * +0x124 from 0x795FB4 / 0x795FB8) is set up from it and stepped (func_002BAF70 / func_002BAF90). */
int func_002C25B0(u8 *a)
{
    Piece *base = g_007957A0[a[10]];
    u8 *md = func_001FF140(H16(PS2_PTR(W32(a, 0)), 0x54));
    float dt = func_0027F2B0();
    u32 n, i;
    u8 *e;

    n = H16(md, 4);
    i = 0;
    e = md + 0x30;
    for (; i < n; i++) {
        float move[4], spin[4], turn[4];
        Piece old;
        Body b;
        Piece *p;

        b.piece = PS2_ADDR(&base[i]);
        b.model = PS2_ADDR(func_00207D60(H16(e, 0)));
        b.set = PS2_ADDR(g_00795FA0);
        b.x_12c = 0;
        b.handlers = PS2_ADDR(g_00441F10);
        b.x_124 = F32(g_00795FA0, 0x18);
        b.x_120 = F32(g_00795FA0, 0x14);
        p = (Piece *)PS2_PTR(b.piece);
        func_00118AC0((u32 *)&old, (u8 *)p, 0x40);
        v4_scale(move, old.vel, dt);
        p = (Piece *)PS2_PTR(b.piece);
        v4_add(p->pos, old.pos, move);
        v4_scale(spin, old.spin, dt);
        func_002BA300(turn, spin);      /* the turn by spin * dt as a quaternion */
        func_002B9F40(((Piece *)PS2_PTR(b.piece))->turn, old.turn, turn);
        {
            float *q = ((Piece *)PS2_PTR(b.piece))->turn;

            quat_normal(q);
        }
        func_002BA140(b.m, b.inv, ((Piece *)PS2_PTR(b.piece))->turn);
        STEP_2BAF70(dt, (u8 *)&b);
        STEP_2BAF90(dt, (u8 *)&b, 0);   /* (returns a value not used here) */
        e = func_001FF230(e);
    }
    return 0;
}
#pragma pop

extern u8 g_00795FB0[];                  /* how much a new piece is lowered */
extern u8 g_00669F60[];                  /* settings flags (0x100000: effects on?) */

/* Whether an object broken `how` breaks into free pieces. */
static inline int breaks_up(u8 how)
{
    switch (how) {
    case 0:
    case 2:
        return 1;
    case 1:
    case 3:
        return 0;
    }
    return 0;
}

/* 0x002C27B0, 0x260 bytes, matching. Kind apply (table 0x0043FE40 +0x1C) for object `u`: with `how` 0 or
 * 2 breaks it into free pieces (next block of 0x7957A0, counter G_0045D5C0): each model part's
 * piece starts at the part's point moved by the object's matrix (or at the object's position
 * when the part has flag 1), lowered by 0x795FB0, turned by the object's angle (+0x50) about the
 * up vector and, without flag 2, by the part's own angle (+4); velocity and spin are cleared; the
 * object then gets state 0 with flags 7 (func_0027E6A0). Any other `how` sets state 0xB, clears
 * the flags and starts action 0x14 (its +0xA = the block). Returns 1. */
int func_002C27B0(u8 *u, int how)
{
    if (breaks_up(how)) {
        u8 *base, *md;
        u32 n;
        float angle;
        u32 i;
        u8 *e, *p;

        base = (u8 *)g_007957A0[G_0045D5C0];
        md = func_001FF140(H16(u, 0x54));
        angle = F32(u, 0x50);
        i = 0;
        n = H16(md, 4);
        e = md + 0x30;
        for (; i < n; i++) {
            float v[4];

            if ((W32(e, 0xC) & 1) == 0)
                m4_apply(base + i * 0x40, u, e + 0x10);
            else
                v4_copy(base + i * 0x40, u + 0x30);
            p = base + i * 0x40;
            F32(p, 4) = F32(p, 4) - *(float *)(g_00795FB0);
            v4_scale(v, PS2_PTR(0x70000010), angle);
            func_002BA300((float *)(p + 0x10), v);
            if ((W32(e, 0xC) & 2) == 0) {
                v4_scale(v, PS2_PTR(0x70000010), F32(e, 4));
                p = base + i * 0x40;
                func_002BA300((float *)(p + 0x10), v);
            }
            v4_copy(p + 0x20, PS2_PTR(0x700000C0));
            v4_copy(base + i * 0x40 + 0x30, PS2_PTR(0x700000C0));
            e = func_001FF230(e);
        }
        u[0x68] = 0;
        u[0x69] |= 7;
        func_0027E6A0(u);
    } else {
        u8 *act;

        u[0x68] = 0xB;
        u[0x69] &= 0xF8;
        act = (u8 *)func_0027E990(0x14, u, how);
        if (act != 0)
            act[10] = (u8)G_0045D5C0;
    }
    G_0045D5C0 = G_0045D5C0 + 1;
    return 1;
}

/* A launched effect: its files, times, speed, landing point and direction. */
typedef struct {
    u32 x_00, trail1, trail2, landing;
    float start, time, speed, gravity;
    float to[4], dir[4];
} Launched;

/* The flight of one. */
typedef struct {
    float step, fall;                   /* length of a step, vertical speed */
    u32 trail1, trail2;                 /* PS2 addresses of the two trails */
    float pos[4];
} Flight;

extern Launched g_00795690[];
extern Flight g_00795610[];

/* 0x002C2FC0, 0x298 bytes, matching. Kind step (table 0x0043FE40 +0x18) of the launched effects (when the
 * effects setting is on; returns 1 otherwise or when all are done). Records at 0x795690 (0x40
 * bytes: +4/+8/+0xC effect files, +0x10 start time, +0x14 flight time, +0x18 speed, +0x1C
 * gravity, +0x20 landing point, +0x30 direction), state at 0x795610 (0x20 bytes: +0 step length,
 * +4 vertical speed, +8/+0xC the two trail effects, +0x10 position). At the start time the
 * effect is placed back along its path (so it lands on time) and its two trails start; at the
 * end the trails stop and the landing effect starts; in between it flies under gravity.
 * Returns 0 while one is still flying. */
int func_002C2FC0(u8 *a)
{
    int done = 1;
    float dt = func_0027F2B0(), now = F32(a, 4), prev = now - dt;
    u32 n = G_0045D5BC, i;

    if (W32(g_00669F60, 0) & 0x100000)
        SPAD_D60 = 0xB;
    else
        return done;
    for (i = 0; i < n; i++) {
        Launched *r = &g_00795690[i];
        Flight *s = &g_00795610[i];
        float start = r->start, dur = r->time, end = start + dur;

        if (prev <= start && start < now) {
            float v[4], speed = r->speed;

            v3_scale(v, r->dir, speed * dur);
            v4_sub(s->pos, r->to, v);
            s->pos[1] = s->pos[1] - r->gravity * (0.5f * dur * dur);
            s->step = speed * dt;
            s->fall = 0.0f;
            s->trail1 = PS2_ADDR(START_1C84B0(r->trail1 + 0xE5, (u8 *)s->pos, r->dir, 1));
            s->trail2 = PS2_ADDR(START_1C84B0(r->trail2 + 0xE5, (u8 *)s->pos, r->dir, 0x2001));
        }
        if (prev <= end && end < now) {
            if (s->trail1 != 0)
                W32(PS2_PTR(s->trail1), 0x38) |= 8;
            if (s->trail2 != 0)
                W32(PS2_PTR(s->trail2), 0x38) |= 8;
            func_001C7FC0(r->landing + 0xE5, PS2_ADDR(r->to), 0, 0);
        }
        if (now <= end) {
            done = 0;
            if (!(prev <= start)) {
                float v[4];

                v3_scale(v, r->dir, s->step);
                s->fall = s->fall + r->gravity * dt;
                v[1] = v[1] + s->fall * dt;
                v4_add(s->pos, s->pos, v);
            }
        }
    }
    return done;
}

extern u8 g_00795460[], g_00795470[], g_00795480[], g_00795490[];     /* the particles' set-up */
#define RANDOM_F() (SEED = SEED * 0x41C64E6D + 0x3039, (float)((SEED >> 16) & 0xFFFF))

/* 0x002C46B0, 0x320 bytes. Kind step (table 0x0043FE40 +0x18) of drifting particles (when the
 * effects setting is on; returns 1 otherwise, else 0). Moves each used node (0x40 bytes: +0 next,
 * +4 effect, +8 life, +0x10 position, +0x20 velocity) and frees those whose life ran out or that
 * have no effect (func_002C4530). When the time of action `a` reaches the next particle time and
 * a source object is set, takes a free node at the source's position with a random velocity in
 * the box 0x795470..0x795480 (times dt), direction 0x795490, effect file 0x795460 + 0x115, life
 * 0x795464, picks the next time in 0x795468..0x79546C and restarts the action's time. */
int func_002C46B0(u8 *a)
{
    float dt = func_0027F2B0(), box[4], p[4];
    u8 *n, *link;

    if (W32(g_00669F60, 0) & 0x100000)
        SPAD_D60 = 0xB;
    else
        return 1;
    link = (u8 *)&G_0045D590;
    while ((n = PS2_LOADP(u8 *, link)) != 0) {
        if (F32(n, 8) <= 0.0f || W32(n, 4) == 0) {
            func_002C4530((u32 *)link);     /* unlinks *link: look at the same link again */
        } else {
            F32(n, 8) = F32(n, 8) - dt;
            v4_add(n + 0x10, n + 0x10, n + 0x20);
            link = n;
        }
    }
    if (G_0045D5A0 != 0 && !(F32(a, 4) < G_0045D598)) {
        n = func_002C4500();                /* the free head, moved to the used list */
        if (n != 0) {
            v4_copy(n + 0x10, (u8 *)PS2_PTR(G_0045D5A0) + 0x30);
            v4_sub(box, g_00795480, g_00795470);
            box[0] = box[0] * RANDOM_F() / 65535.0f;
            box[1] = box[1] * RANDOM_F() / 65535.0f;
            box[2] = box[2] * RANDOM_F() / 65535.0f;
            v4_add(p, box, g_00795470);
            v4_scale(n + 0x20, p, dt);
            v4_copy(n + 0x30, g_00795490);
            W32(n, 4) = PS2_ADDR(func_001C8340(W32(g_00795460, 0) + 0x115, n + 0x10, PS2_ADDR(n + 0x30), 0));
            F32(n, 8) = F32(g_00795460, 4);
            G_0045D598 = func_002B9DC0(F32(g_00795460, 8), F32(g_00795460, 0xC));
            F32(a, 4) = 0.0f;
        }
    }
    return 0;
}

/* The players' marks: their place in the texture and the texture's number (- 0x3F53). */
typedef struct { int u, v, tex; } PlayerMark;
extern PlayerMark g_00442030[];

/* A line of the 480-line layout on the screen; GS positions and texture coordinates. */
#define MARK_LINE(v) ((v) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define MARK_XYZ(x, y)                                                          \
    ((long long)((x) * 0x10 + 0x7000)                                           \
     | (long long)((MARK_LINE(y) * 0x10 - 0xE00) / SCREEN_SCALE + 0x7FFF + 1) << 16 \
     | (long long)0xFFFE << 32)
#define MARK_UV(u, v) ((u64)((u) << 4 | 8) | ((long long)((v) << 4 | 8) << 16))

/* 0x002C5C60, 0x3D8 bytes, matching. A menu cursor bar for player `k` (two players' bars side by side):
 * the bar (func_002C65C0 with x, y, w, h, layer, alpha), then the player's mark (texture
 * 0x3F53 + table 0x442030 row k: +0 u, +4 v, +8 texture) as a 30 x 22 sprite at (sx, sy)
 * twice: once opaque grey, once with `alpha` and the other blend set (0x8000000044). */
void func_002C5C60(int x, int y, int w, int h, int k, int sx, int sy, int layer, int alpha)
{
    u8 *s;
    int tex;
    u8 *t;
    u64 uv0, uv1;
    int v, u;

    func_002C65C0(x, y, w, h, layer, (u8)alpha);
    tex = g_00442030[k].tex + 0x3F53;
    s = func_00105860(func_00106C90(G_0068F0F8, tex), 0);
    *(u64 *)(s + 0x18) = func_00106C90(G_0068F0F8, tex);
    v = g_00442030[k].v;
    u = g_00442030[k].u;
    *(u64 *)(s + 0x20) = 0x3F80000080808080ULL;
    *(u64 *)(s + 0x28) = uv0 = MARK_UV(u, v);
    *(u64 *)(s + 0x38) = uv1 = MARK_UV(u + 0x1E, v + 0x16);
    *(u64 *)(s + 0x30) = MARK_XYZ(sx, sy);
    *(u64 *)(s + 0x40) = MARK_XYZ(sx + 0x20, sy + 0x18);
    func_00105900(s, layer + 1);
    s = func_001050F0();
    *(u64 *)(s + 0x10) = 0x48;
    *(u64 *)(s + 0x18) = 0x43;
    func_00105230(s, layer + 1);

    t = func_00105860(func_00106C90(G_0068F0F8, tex), 0);
    *(u64 *)(t + 0x18) = func_00106C90(G_0068F0F8, tex);
    *(u64 *)(t + 0x20) = (long long)(int)(alpha & 0xFF) << 24 | 0x3F80000000808080ULL;
    *(u64 *)(t + 0x28) = uv0;
    *(u64 *)(t + 0x38) = uv1;
    *(u64 *)(t + 0x30) = MARK_XYZ(sx, sy);
    *(u64 *)(t + 0x40) = MARK_XYZ(sx + 0x20, sy + 0x18);
    func_00105900(t, layer + 1);
    t = func_001050F0();
    *(u64 *)(t + 0x10) = 0x8000000044ULL;
    *(u64 *)(t + 0x18) = 0x43;
    func_00105230(t, layer + 1);
}

/* 0x002C98E0, 0x10C bytes, matching. A framed box (texture 0x3F5C, three sprites filled by func_002C92A0)
 * at (x, y, z) of size w x h with colour `rgb` (PS2 address of an RGB word) and the two alphas
 * a1 / a2, on layer `layer`. */
void func_002C98E0(int x, int y, int z, int w, int h, int rgb, int a1, int a2, int layer)
{
    u64 tex = func_00106C90(G_0068F0F8, 0x3F5C);
    u8 *spr[3];
    int i;

    for (i = 0; i < 3; i++)
        spr[i] = func_00105B40(tex, 0);
    func_002C92A0(spr[0], x, y, z, w, h, (int *)PS2_PTR(rgb), a1, a2);
    for (i = 0; i < 3; i++)
        func_00105BE0(spr[i], layer);
}

/* 0x002CA730, 0x35C bytes, matching. Officer `officer`'s stat `stat` as a gauge ratio: 0-7 the stats
 * (func_001A2070 .. func_001A24F0) over 460, 460, 400, 350, 350, 350, 350, 350; 8 the
 * experience? (func_002F34E0) over 99999; -1.0 for others. */
float func_002CA730(u32 officer, int stat)
{
    switch ((u32)stat) {
    case 8:
        return (float)func_002F34E0(officer) / 99999.0f;
    case 0:
        return (float)(u32)(int)func_001A2070(officer) / 460.0f;
    case 1:
        return (float)(u32)(int)func_001A2120(officer) / 460.0f;
    case 2:
        return (float)(u32)(int)func_001A21D0(officer) / 400.0f;
    case 3:
        return (float)(u32)(int)func_001A2270(officer) / 350.0f;
    case 4:
        return (float)(u32)(int)func_001A2310(officer) / 350.0f;
    case 5:
        return (float)(u32)(int)func_001A23B0(officer) / 350.0f;
    case 6:
        return (float)(u32)(int)func_001A2450(officer) / 350.0f;
    case 7:
        return (float)(u32)(int)func_001A24F0(officer) / 350.0f;
    }
    return -1.0f;
}

/* 0x002CAA90, 0x1A0 bytes, matching. Whether officer `officer`'s value `k` (func_002CA640) has reached
 * its limit: 0-7 the limits func_002F5D30 .. func_002F6660, 8 at least 99999, 9 at least 20. */
int func_002CAA90(u32 officer, int k)
{
    u32 v;

    switch ((u32)k) {
    case 8:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < 99999);
    case 9:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < 20);
    case 0:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F5D30(officer));
    case 1:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F5E80(officer));
    case 2:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F5FD0(officer));
    case 3:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F6120(officer));
    case 4:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F6270(officer));
    case 5:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F63C0(officer));
    case 6:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F6510(officer));
    case 7:
        v = func_002CA640(officer & 0xFF, k & 0xFF);
        return !(v < (u32)func_002F6660(officer));
    }
    return 0;
}

/* 0x002CB550, 0x58 bytes. func_002CB5B0 with the colour word built here: RGB from (small data)
 * 0x45CF58 / 0x45CF5A and alpha `alpha` (the 12th argument). */
void func_002CB550(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3,
                   int s0, int s1, int s2, u8 alpha, int s4)
{
    union { u32 w; u16 h[2]; u8 b[4]; } rgba;

    rgba.h[0] = *(u16 *)PS2_PTR(0x0045CF58);
    rgba.b[2] = *(u8 *)PS2_PTR(0x0045CF5A);
    rgba.b[3] = alpha;
    func_002CB5B0(a0, a1, a2, a3, t0, t1, t2, t3, s0, s1, s2, &rgba.w, s4);
}

/* 10 to the power n as the original computes it (soft-float pow). */
static double pow10_d(int n)
{
    double r = 1.0;

    while (n-- > 0)
        r *= 10.0;
    return r;
}

#ifdef SW2E_PC
#define POW10(n) pow10_d(n)
#else
double func_00136DE8(double x, double y);   /* pow (libm) */
#define POW10(n) func_00136DE8(10.0, (double)(n))
#endif

#pragma push
#pragma opt_unroll_loops on
/* 0x002CD5E0, 0x1A0 bytes. Draws the digits of `value` (as many as func_001A2970 counts) from
 * the left, one glyph (func_002CCE60) every w pixels from x. */
void func_002CD5E0(int value, int col, int x, int y, int z, int w, int h, int alpha, int layer)
{
    int n = func_001A2970(value);
    int i;
    int digit;
    u32 p;
    int k;

    for (i = n; i > 0; i--) {
        digit = (int)((double)value / POW10(i - 1));
        func_002CCE60(digit, col, x + w * (n - i), y, z, w, h, alpha, layer);
        p = 1;
        for (k = i - 1; k > 0; k--)
            p *= 10;
        value = value % (int)p;
    }
}
#pragma pop

/* Splits time `t` (frames, 50 a second) into hundredths, seconds and minutes (each output may
 * be null); inlined by the original. */
static inline void time_parts(float t, int *cs, int *ss, int *mm)
{
    if (cs != 0)
        *cs = (int)t % 50 * 1000 / 50;
    if (ss != 0)
        *ss = (int)t / 50 % 60;
    if (mm != 0)
        *mm = (int)t / 50 / 60;
}

/* 0x002CD940, 0x230 bytes, matching. Draws time `t` (frames, 50 a second) as mm'ss"cc with glyphs of
 * width `w` from x: minutes, mark 4, seconds, mark 5, hundredths (two digits each). */
void func_002CD940(float t, int x, int y, int w, int layer, int col)
{
    int mm;
    int ss;
    int cs;

    time_parts(t, &cs, &ss, &mm);
    func_002CD480(x, y, col, layer, mm, 2, w);
    func_002CD080(4, 0, x + w * 2, y, 0, w, w, 0x80, layer);
    func_002CD480(x + w * 3, y, col, layer, ss, 2, w);
    func_002CD080(5, 0, x + w * 5, y, 0, w, w, 0x80, layer);
    func_002CD480(x + w * 6, y, col, layer, cs / 10, 2, w);
}

extern const char g_00442188[];         /* "%2d'%02d\"%02d" */

/* Splits time `t` into minutes, seconds and thousandths (each where wanted). */
static inline void split_time(float t, int *min, int *sec, int *ms)
{
    if (ms != 0)
        *ms = (int)t % 50 * 1000 / 50;
    if (sec != 0)
        *sec = (int)t / 50 % 60;
    if (min != 0)
        *min = (int)t / 50 / 60;
}

/* 0x002CDB70, 0x1C8 bytes, matching. Draws time `t` (frames, 50 a second) as text "%2d'%02d\"%02d"
 * (format at 0x442188) at size `size` with func_002C4F40. */
void func_002CDB70(float t, int x, int y, int size, int layer, int col)
{
    char buf[36];
    int mm, ss, ms;

    split_time(t, &mm, &ss, &ms);
    func_001204B0(buf, g_00442188, mm, ss, ms / 10);
    func_002C4F40((float)(u32)size, buf, x, y, layer, 0, col);
}

/* 0x002CEF60, 0x404 bytes, matching. A 4 x 10 grid of items (columns 0x78 apart, rows 0x14) for `who`
 * (item counts from func_002F47A0, or func_0036DBA0 when `alt`, or the bytes of `list` (PS2
 * address, low 7 bits) when given): the frame (func_002C7310), three headers (0x412710: x, y, id),
 * four labels (ids 0x13-0x16 at 0x4126F0 offsets), then each cell (func_002D3490 with the count,
 * full brightness when func_002F4900 agrees, else an empty cell func_002D6300) and the cursor
 * cell when `cursor` (a byte) < 40. Nothing but the frame when `hide`. */
void func_002CEF60(int x, int y, int z, int w, int h, int alpha, int layer, u8 cursor,
                   int who, int hide, int alt, int list)
{
    int labels[4] = {0x13, 0x14, 0x15, 0x16};
    int at[4][2] = {{0x10, 4}, {0x88, 4}, {0x100, 4}, {0x178, 4}};
    int head[3][3] = {{0x83, 2, 0xD2}, {0xFB, 2, 0xD2}, {0x173, 2, 0xD2}};
    u8 shade;
    int ten;
    int i;
    int flag;
    int col;
    int row;
#ifndef SW2E_PC
    void func_002D3490(int, int, int, int, int, u8, int, int, int, int, int);
#endif

    func_002C7310(x, y, z, w, h, alpha & 0xFF, layer);
    if (hide != 0)
        return;
    for (i = 0; i < 3; i++)
        func_002CA060(x + head[i][0], y + head[i][1], 0, 8, head[i][2], alpha & 0xFF, layer);
    for (i = 0; i < 4; i++)
        func_002D67E0(labels[i], x + at[i][0], y + at[i][1], 0, layer, alpha);
    for (col = 0, ten = 0; col < 4; ten += 10, col++) {
        for (row = 0; row < 10; row++) {
            int k = row + ten;
            int v = list != 0 ? ((u8 *)PS2_PTR(list))[k] & 0x7F
                    : alt != 0 ? func_0036DBA0(who, k) : func_002F47A0(who, k);

            if (v > 0) {
                shade = func_002F4900(who, k) != 0 ? 0x80 : 0x4A;
                flag = list != 0 ? 0 : alt != 0 && func_0036DC30(who, k) != 0;
                func_002D3490(x + 0x10 + col * 0x78, row * 0x14 + 0x14 + y, 0, 0x70, 0x14, shade,
                              alpha, layer, k, (u8)v, flag);
            } else {
                func_002D6300(x + 0x10 + col * 0x78, row * 0x14 + 0x14 + y, 0, 0x70, 0x14, 0x80,
                              alpha, layer);
            }
        }
    }
    if (cursor < 0x28)
        func_002C69D0(x + 0xC + cursor / 10 * 0x78, y + 0x12 + cursor % 10 * 0x14, 0, 0x78, 0x18,
                      0x80, layer);
}

/* Colours of the three classes of numbers (r, g, b, unused). */
extern const u8 g_00412738[][4], g_00412739[][4], g_0041273A[][4];

/* 0x002CF670, 0x38C bytes, matching. Draws number `n` (0-99, two glyphs of the digit font G_0045CF50 +6 of
 * pack `f`, a PS2 address) at (x + 0x2D / 0x39, y + 1, z), the tens only when not 0. Colour from
 * the class of n (1-9, below 16, below 21: table 0x412738, 4 bytes each), halved unless
 * `bright`; `dim` gives black (bright) or grey 0x40 instead; alpha `alpha`. */
void func_002CF670(int f, int x, int y, int z, int layer, int n, int alpha, int bright, int dim)
{
    float pos[4];
    u8 rgba[4];
    int v = (u8)n;
#ifdef SW2E_PC
    int cls = 0;    /* (the original leaves it unset from 21 up) */
#else
    int cls;
#endif
    u8 digit;

    if (v > 0 && v < 10)
        cls = 0;
    else if (v < 0x10)
        cls = 1;
    else if (v < 0x15)
        cls = 2;
    digit = v / 10;
    if (digit != 0) {
        pos[0] = (float)(x + 0x2D);
        pos[1] = (float)(y + 1);
        pos[2] = (float)z;
        pos[3] = 1.0f;
        if (bright != 0) {
            if (dim != 0) {
                rgba[0] = 0;
                rgba[1] = 0;
                rgba[2] = 0;
                rgba[3] = (u8)alpha;
            } else {
                rgba[0] = g_00412738[cls][0];
                rgba[1] = g_00412739[cls][0];
                rgba[2] = g_0041273A[cls][0];
                rgba[3] = (u8)alpha;
            }
        } else if (dim != 0) {
            rgba[0] = 0x40;
            rgba[1] = 0x40;
            rgba[2] = 0x40;
            rgba[3] = (u8)alpha;
        } else {
            rgba[0] = (u32)g_00412738[cls][0] >> 1;
            rgba[1] = (u32)g_00412739[cls][0] >> 1;
            rgba[2] = (u32)g_0041273A[cls][0] >> 1;
            rgba[3] = (u8)alpha;
        }
        DRAW_IMAGE_RGBA(1.0f, 1.0f, (u8 *)PS2_PTR(f), *(short *)((u8 *)PS2_PTR(G_0045CF50) + 6) + digit, pos, (u32 *)rgba, layer, 0);
    }
    digit = v % 10;
    pos[0] = (float)(x + 0x39);
    pos[1] = (float)(y + 1);
    pos[2] = (float)z;
    pos[3] = 1.0f;
    if (bright != 0) {
        if (dim != 0) {
            rgba[0] = 0;
            rgba[1] = 0;
            rgba[2] = 0;
            rgba[3] = (u8)alpha;
        } else {
            rgba[0] = g_00412738[cls][0];
            rgba[1] = g_00412739[cls][0];
            rgba[2] = g_0041273A[cls][0];
            rgba[3] = (u8)alpha;
        }
    } else if (dim != 0) {
        rgba[0] = 0x40;
        rgba[1] = 0x40;
        rgba[2] = 0x40;
        rgba[3] = (u8)alpha;
    } else {
        rgba[0] = (u32)g_00412738[cls][0] >> 1;
        rgba[1] = (u32)g_00412739[cls][0] >> 1;
        rgba[2] = (u32)g_0041273A[cls][0] >> 1;
        rgba[3] = (u8)alpha;
    }
    DRAW_IMAGE_RGBA(1.0f, 1.0f, (u8 *)PS2_PTR(f), *(short *)((u8 *)PS2_PTR(G_0045CF50) + 6) + digit, pos, (u32 *)rgba, layer, 0);
}
