/*
 * troop_targets.c - foot soldiers picking an enemy officer to attack (nearest, second nearest,
 * weakest, nearest to themselves), closing in and thrusting; the gate test on a province border;
 * and three Empire menu drawers (army attack slots, tactic help line, attack growth text).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Soldier record (`s`, 0xC0 bytes, like the battle officers at 0x006A3A30): +0x08 its target
 * record, +0x10 its group (+0x79 side, +0x84 flags), +0x14 its actor (+0x40 position), +0x78 a
 * wait (u16), +0x7D its order, +0x82 life (short), +0xB8 flags, +0xBC order bits.
 */

#define SW2E_FILE_TROOP_TARGETS_C
#ifndef SW2E_PC
/* the originals (and their callers) take the float last */
#define SW2E_OWN_PROTO_func_0027BB70
#define SW2E_OWN_PROTO_func_0027C690
#define SW2E_OWN_PROTO_func_0027CD70
#define SW2E_OWN_PROTO_func_0027D340
#define func_0027BB70(lim, s, cmd) func_0027BB70(s, cmd, lim)
#define func_0027C690(lim, s, cmd) func_0027C690(s, cmd, lim)
#define func_0027CD70(lim, s, cmd) func_0027CD70(s, cmd, lim)
#define func_0027D340(lim, s, cmd) func_0027D340(s, cmd, lim)
/* the original callers here pass the texture word as 64 bits */
#define SW2E_OWN_PROTO_func_002CC560
void func_002CC560(unsigned char *, unsigned long long, int, int, int, int, int, int, int, int, int, int, int, int, int);
#define SW2E_OWN_PROTO_func_002863E0
void func_002863E0(unsigned long long, int, int, int, int, int, int);
/* the outlined text call, as seen here: the last (unused) argument is not passed, the size last */
#define SW2E_OWN_PROTO_func_002C5160
void func_002C5160(char *, int, int, int, int, int, float);
#define CALL_002C5160(s, t, x, y, w, h, a, b) func_002C5160(t, x, y, w, h, a, s)
#else
#define CALL_002C5160(s, t, x, y, w, h, a, b) func_002C5160(s, t, x, y, w, h, a, b)
#endif
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);

extern u8 g_00693970[];                                /* the game state (battle officers at +0x100C0) */
extern u8 g_006A3A30[];                                /* the battle officers */
int func_001204B0(char *buf, const char *fmt, ...);   /* sprintf */
void func_00120928(char *to, const char *from);       /* strcpy */
void func_002D37C0(int x, int y, int z, int w, int h, int r, int g, int layer, int id, int extra);

#ifndef SW2E_PC
int func_0027D960(u8 layer, u8 *a, u8 *b, int (*fn)(u8 *u, u8 *ctx), u8 *ctx);   /* (not masked) */
#else
int func_0027D960(int layer, u8 *a, u8 *b, int (*fn)(u8 *u, u8 *ctx), u8 *ctx);
#endif
int func_0027E030(u8 *u, u8 *ctx);
void func_002861D0(unsigned long long tex, u8 *bank, int x, int y, int layer, int kind);
void func_00286230(u8 *bank, int x, int y, int layer, u8 v);

#define SEED (*(u32 *)PS2_PTR(0x7000015C))               /* (scratchpad) the random seed */
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define P(p, o) ((u8 *)PS2_PTR(*(u32 *)((p) + (o))))     /* the record a 32-bit field points to */
#define F(p, o) (*(float *)((p) + (o)))
#define FLAGS(s) (*(u32 *)((s) + 0xB8))
#define ORDERS(s) (*(u32 *)((s) + 0xBC))
#define REC(i) (g_00693970 + (i) * 0xC0 + 0x100C0)       /* battle officer i (0, 1: the commanders) */
#define NEAR_LIMIT (*(float *)PS2_PTR(0x70000170))       /* (scratchpad) a squared distance */

/* The font state (0x0056CCA4): four corner colours, then the size at 0x0056CCC0. */
/* The same through the symbol (one lui per store, as some callers have it). */
extern u8 g_0056CCA4[];
#define FONT_COLOUR_G(c) do {                                           \
        (*(int *)(g_0056CCA4 + 0x0)) = (c);                             \
        (*(int *)(g_0056CCA4 + 0x4)) = (c);                             \
        (*(int *)(g_0056CCA4 + 0x8)) = (c);                             \
        (*(int *)(g_0056CCA4 + 0xC)) = (c);                             \
    } while (0)
#define FONT_SIZE_G(v) do {                                             \
        (*(float *)(g_0056CCA4 + 0x1C)) = (v);                          \
        (*(float *)(g_0056CCA4 + 0x20)) = (v);                          \
    } while (0)

#define FONT_COLOUR(c) do {                                             \
        *(int *)PS2_PTR(0x0056CCA4) = (c);                              \
        *(int *)PS2_PTR(0x0056CCA8) = (c);                              \
        *(int *)PS2_PTR(0x0056CCAC) = (c);                              \
        *(int *)PS2_PTR(0x0056CCB0) = (c);                              \
    } while (0)
#define FONT_SIZE(v) do {                                               \
        *(float *)PS2_PTR(0x0056CCC0) = (v);                            \
        *(float *)PS2_PTR(0x0056CCC4) = (v);                            \
    } while (0)

/* Text table entry `i` (32-bit string addresses from 0x0043C120). */
#define TEXT(i) ((char *)PS2_PTR(((u32 *)PS2_PTR(0x0043C120))[i]))

/* Soldier `s` targets record `t` (bit 1 of its orders cleared when the target changes). */
static inline void set_target(u8 *s, u8 *t)
{
    if (P(s, 8) != t)
        ORDERS(s) &= ~2;
    *(u32 *)(s + 8) = PS2_ADDR(t);
}

/* Sets soldier `s`'s order (its order bits 6-18 cleared). */
static inline void set_order(u8 *s, int o)
{
    ORDERS(s) &= 0xFFF8003F;
    s[0x7D] = o;
}

/* Soldier `s` waits `frames` (60 Hz) frames, stored as 50 Hz frames (at least 1). */
static inline void set_wait(u8 *s, u16 frames)
{
    if (frames == 0) {
        *(u16 *)(s + 0x78) = 0;
    } else {
        int n = (u16)((int)(frames * 50) / 60);

        if (n <= 0)
            n = 1;
        *(u16 *)(s + 0x78) = n;
    }
}

/* The position of record `r`'s actor. */
#define ACTOR_POS(r) (P(r, 0x14) + 0x40)

/* The province cell (5000 units a side) of the place `xz` (x, z). */
static inline void area_cell(u8 *cell, const float *xz)
{
    cell[0] = (int)xz[0] / 5000;
    cell[1] = (int)xz[1] / 5000;
}

/* Whether record `r` is a live enemy officer for side `side` (alive, not leaving, other side,
 * group without flag 2). */
#define IS_FOE(r, side)                                                     \
    ((FLAGS(r) & 1) != 0 && (FLAGS(r) & 2) == 0 && (side) != P(r, 0x10)[0x79] \
     && (*(u32 *)(P(r, 0x10) + 0x84) & 2) == 0)

/* Whether the pointer `p` is set. */
static inline u32 is_set(u8 *p)
{
    return p != 0;
}

/* The number of soldier `s`'s side's commander (0 or 1). */
static inline int commander_of(u8 *s)
{
    if ((FLAGS(s) & 0x20) != 0)
        return 0;
    return 1;
}

/* 0x0027BB70, 0x2F4 bytes, matching. Soldier `s` picks the nearest enemy officer (within squared flat
 * distance `lim` of the record `cmd`, reachable from cmd's cell), or the second nearest when the
 * nearest is busy. 1 when one was found. */
int func_0027BB70(float lim, u8 *s, u8 *cmd)
{
    u8 home[4];
    u8 cell[4];
    float xz[2];
    float home_pos[4];
    float pos[4];
    u32 i;
    float d, t, best = lim, second;
    u8 *r, *b, *n, *c;
    u8 *from;
    u32 side = P(s, 0x10)[0x79];

    from = ACTOR_POS(cmd);
    v4_copy(home_pos, from);
    func_00191200(xz, home_pos);
    area_cell(home, xz);
    n = 0;
    b = 0;
    second = best;
    for (r = g_006A3A30 + 4 * 0xC0, i = 0; i < 0x76; i++, r += 0xC0) {
        if (!IS_FOE(r, side))
            continue;
        v4_copy(pos, ACTOR_POS(r));
        if (func_00190610(pos, 2) != 0)
            continue;
        func_00191200(xz, pos);
        area_cell(cell, xz);
        if ((int)(u16)func_0018F6F0((u16 *)home, (u16 *)cell, 0) >= 4)
            continue;
        d = v_distxz2(pos, home_pos);
        c = r;
        if (d < best) {
            t = best;
            c = b;
            best = d;
            b = r;
            d = t;
        }
        if (d < second) {
            second = d;
            n = c;
        }
    }
    if (b != 0) {
        if (n == 0 || (FLAGS(b) & 0x200) == 0 || !is_set(P(b, 8)) || (FLAGS(P(b, 8)) & 0xC) == 0)
            set_target(s, b);
        else
            set_target(s, n);
        return 1;
    }
    return 0;
}

/* 0x0027C030, 0x198 bytes, matching. Soldier `s` closes in on its target: within 300 units it takes order
 * 2 and waits 60-89 frames, else it moves toward it for 40-79 frames (func_00238AE0). */
void func_0027C030(u8 *s)
{
    if (v_dist2(ACTOR_POS(s), ACTOR_POS(P(s, 8))) <= 90000.0f) {
        set_order(s, 2);
        func_00204C50(s);
        ORDERS(s) |= 0x10000;
        set_wait(s, RANDOM() % 30 + 60);
    } else {
        func_00238AE0(s, (u16)(RANDOM() % 40 + 40));
    }
}

/* 0x0027C210, 0x1CC bytes. Soldier `s` thrusts (order 2): with `item` set and a reason to fetch
 * a healing item (func_0027BE70) it marks order bit 0x1000000; it faces its target (or its side's
 * commander) and waits 180-239 frames. */
void func_0027C210(u8 *s, int item)
{
    float d[4];
    u8 *a;

    set_order(s, 2);
    if (item != 0 && func_0027BE70(s) != 0)
        func_00204CD0(s, 0x1000000);
    func_00204D00(s, 1);
    a = P(s, 8);
    if (is_set(a)) {
        a = P(a, 0x14);
    } else {
        a = P(REC(commander_of(s)), 0x14);
    }
    v4_sub(d, ACTOR_POS(s), a + 0x40);
    v4_normal(d, d);
    d[1] = 0.0f;
    func_00204CB0(s, d);
    ORDERS(s) |= 0x10000;
    set_wait(s, RANDOM() % 60 + 180);
}

/* 0x0027C690, 0x274 bytes, matching. Soldier `s` picks the weakest (lowest life, below 1000) enemy officer
 * within squared flat distance `lim` of the record `cmd` and reachable from its cell. 1 when one
 * was found. */
int func_0027C690(float lim, u8 *s, u8 *cmd)
{
    u8 home[4];
    u8 cell[4];
    float xz[2];
    float home_pos[4];
    float pos[4];
    u32 i;
    u8 *r, *b;
    int life;
    u8 *from;
    u32 side = P(s, 0x10)[0x79];

    from = ACTOR_POS(cmd);
    v4_copy(home_pos, from);
    func_00191200(xz, home_pos);
    area_cell(home, xz);
    b = 0;
    life = 1000;
    for (r = g_006A3A30 + 4 * 0xC0, i = 0; i < 0x76; i++, r += 0xC0) {
        if (!IS_FOE(r, side))
            continue;
        v4_copy(pos, ACTOR_POS(r));
        if (!(v_distxz2(pos, home_pos) <= lim))
            continue;
        if (func_00190610(pos, 2) != 0)
            continue;
        func_00191200(xz, pos);
        area_cell(cell, xz);
        if ((int)(u16)func_0018F6F0((u16 *)home, (u16 *)cell, 0) >= 4)
            continue;
        if (*(short *)(r + 0x82) < life) {
            life = *(short *)(r + 0x82);
            b = r;
        }
    }
    if (b != 0) {
        set_target(s, b);
        return 1;
    }
    return 0;
}

/* 0x0027CD70, 0x2D4 bytes, matching. Soldier `s` picks the enemy officer nearest to itself among those
 * within squared flat distance `lim` of the record `cmd` and reachable from its cell. 1 when one
 * was found. */
int func_0027CD70(float lim, u8 *s, u8 *cmd)
{
    u8 home[4];
    u8 cell[4];
    float xz[2];
    float self_pos[4];
    float home_pos[4];
    float pos[4];
    u32 i;
    float d, best;
    u8 *r, *b;
    u8 *from;
    u32 side = P(s, 0x10)[0x79];

    from = ACTOR_POS(s);
    v4_copy(self_pos, from);
    from = ACTOR_POS(cmd);
    v4_copy(home_pos, from);
    func_00191200(xz, home_pos);
    area_cell(home, xz);
    b = 0;
    best = NEAR_LIMIT;
    for (r = g_006A3A30 + 4 * 0xC0, i = 0; i < 0x76; i++, r += 0xC0) {
        if (!IS_FOE(r, side))
            continue;
        v4_copy(pos, ACTOR_POS(r));
        if (!(v_distxz2(pos, home_pos) <= lim))
            continue;
        if (func_00190610(pos, 2) != 0)
            continue;
        func_00191200(xz, pos);
        area_cell(cell, xz);
        if ((int)(u16)func_0018F6F0((u16 *)home, (u16 *)cell, 0) >= 4)
            continue;
        d = v_distxz2(pos, self_pos);
        if (d < best) {
            best = d;
            b = r;
        }
    }
    if (b != 0) {
        set_target(s, b);
        return 1;
    }
    return 0;
}

/* 0x0027D340, 0x368 bytes, matching. Soldier `s` picks the enemy officer nearest to itself (or the second
 * nearest when the nearest is busy) among those within squared flat distance `lim` of the record
 * `cmd` and reachable from its cell. 1 when one was found. */
int func_0027D340(float lim, u8 *s, u8 *cmd)
{
    u8 home[4];
    u8 cell[4];
    float xz[2];
    float self_pos[4];
    float home_pos[4];
    float pos[4];
    u32 i;
    float d, t, best, second;
    u8 *r, *b, *n, *c;
    u8 *from;
    u32 side = P(s, 0x10)[0x79];

    from = ACTOR_POS(s);
    v4_copy(self_pos, from);
    from = ACTOR_POS(cmd);
    v4_copy(home_pos, from);
    func_00191200(xz, home_pos);
    area_cell(home, xz);
    n = 0;
    b = 0;
    second = NEAR_LIMIT;
    best = second;
    for (r = g_006A3A30 + 4 * 0xC0, i = 0; i < 0x76; i++, r += 0xC0) {
        if (!IS_FOE(r, side))
            continue;
        v4_copy(pos, ACTOR_POS(r));
        if (!(v_distxz2(pos, home_pos) <= lim))
            continue;
        if (func_00190610(pos, 2) != 0)
            continue;
        func_00191200(xz, pos);
        area_cell(cell, xz);
        if ((int)(u16)func_0018F6F0((u16 *)home, (u16 *)cell, 0) >= 4)
            continue;
        d = v_distxz2(pos, self_pos);
        c = r;
        if (d < best) {
            t = best;
            c = b;
            best = d;
            b = r;
            d = t;
        }
        if (d < second) {
            second = d;
            n = c;
        }
    }
    if (b != 0) {
        if (n == 0 || (FLAGS(b) & 0x200) == 0 || !is_set(P(b, 8)) || (FLAGS(P(b, 8)) & 0xC) == 0)
            set_target(s, b);
        else
            set_target(s, n);
        return 1;
    }
    return 0;
}

/* The context func_0027DF90 hands to func_0027E030 (16-aligned on the stack). */
typedef struct {
    float normal[4];     /* the border direction crossed with up */
    float *pos;           /* out: the gate position */
    float *dir;           /* out: the border direction (x, 0, z, 0) */
    float best;          /* the best distance along dir so far */
    int found;
} GateCtx;

/* 0x0027DF90, 0x94 bytes, matching. The gate between province cells `a` and `b` on layer `layer`: `dir`
 * becomes the direction from a to b, and func_0027E030 runs on the stage units along that border
 * to fill `pos`. */
void func_0027DF90(u8 layer, u16 *a, u16 *b, float *pos, float *dir)
{
    GateCtx ctx;
    u8 *ca = (u8 *)a, *cb = (u8 *)b;

    dir[0] = (float)(cb[0] - ca[0]);
    dir[1] = 0.0f;
    dir[2] = (float)(cb[1] - ca[1]);
    dir[3] = 0.0f;
    v4_cross(ctx.normal, dir, PS2_PTR(0x70000010));     /* (scratchpad) the up vector */
    ctx.pos = pos;
    ctx.dir = dir;
    ctx.found = 0;
    func_0027D960(layer, ca, cb, func_0027E030, (u8 *)&ctx);
}

/* 0x0027E030, 0x1E4 bytes, matching. For stage unit `u` on a border (func_0027DF90's context `ctx`): the
 * segment between the two points of its object kind (func_001FF140, +0x10 and +0x20) in the
 * unit's matrix; the nearest such segment along the border direction gives the gate position
 * (its middle, pushed along the normal, raised by half its height). Always 1 (keep going). */
int func_0027E030(u8 *u, u8 *ctx)
{
    GateCtx *g = (GateCtx *)ctx;
    float q[4];
    float p[4];
    float e[4];
    float foot[4];
    float v[4];
    float t;
    float lim;
    u8 *kind = func_001FF140(*(u16 *)(u + 0x54));

    m4_apply(p, u, kind + 0x10);
    m4_apply(q, u, kind + 0x20);
    v4_sub(e, q, p);
    lim = 0.0f;
    t = v_dot(g->dir, e);
    if (!(t <= lim)) {
        v4_copy(foot, p);
    } else {
        v4_scale(v, g->dir, t);
        v4_add(foot, p, v);
    }
    t = v_dot(g->dir, foot);
    if (g->found == 0 || !(g->best <= t)) {
        g->best = t;
        lim = 0.0f;
        t = 0.5f * v_dot(g->normal, e);
        v4_scale(v, g->normal, t);
        v4_add(g->pos, foot, v);
        g->pos[1] = 0.0f + g->pos[1] + 0.5f * e[1];
        g->found = 1;
    }
    return 1;
}

/* 0x002861D0, 0x58 bytes, matching. Draws icon `kind` (16-pixel cells of a 0x30 x 0x10 strip) of texture
 * `tex` / bank `bank` at (x, y) (func_002CC560). */
void func_002861D0(unsigned long long tex, u8 *bank, int x, int y, int layer, int kind)
{
    func_002CC560(bank, tex, x, y, 0, 0x30, 0x10, 0, kind << 4, 0x30, 0x10, 0x80, layer, 0, 0);
}

/* 0x00286230, 0x188 bytes, matching. Draws the two-digit number `v` (tens digit only when not 0) at
 * (x + 0x1B, y) with the digit sprites of bank `bank`, coloured by its range (1-9, 10-15,
 * 16-20: colours at 0x00412738). */
extern u32 g_00412738[];
void func_00286230(u8 *bank, int x, int y, int layer, u8 v)
{
    float pos[4];
    int c;
    int tens;

#ifdef SW2E_PC
    c = 2;     /* the original leaves it unset (a register) for 21 and above */
#endif
    if (v > 0 && v < 10)
        c = 0;
    else if (v < 0x10)
        c = 1;
    else if (v < 0x15)
        c = 2;
    tens = (u8)(v / 10);
    if (tens != 0) {
        pos[0] = (float)(x + 0x1B);
        pos[1] = (float)y;
        pos[2] = 0.0f;
        *(u32 *)&pos[3] = 0x3F800000;     /* 1.0f */
        func_001ABCE0(1.0f, 1.0f, bank, tens + 0x10, pos, g_00412738 + c, layer, 0);
    }
    pos[0] = (float)(x + 0x22);
    pos[1] = (float)y;
    pos[2] = 0.0f;
    *(u32 *)&pos[3] = 0x3F800000;
    func_001ABCE0(1.0f, 1.0f, bank, (u8)(v % 10) + 0x10, pos, g_00412738 + c, layer, 0);
}

extern u32 g_0042DC10[];     /* PS2 addresses of the weapon names */
extern u8 g_00428138[];      /* base attack value per weapon */
extern char g_004407C8[];    /* "%d" */

#pragma push
#pragma opt_loop_invariants off
/* 0x00286420, 0x48C bytes, matching. Draws an army attack window at (x, y) for the record `rec` (selected
 * window when `sel`): its weapon name (outlined for kinds 3 / 0x78), the attack value, the weapon
 * icon, the bar, then the eight attack slots (icons of the filled ones, empty ones up to
 * rec[0x12]) with their levels. Records with a kind of 0x7F or more show a single emblem. */
void func_00286420(int win, int icons, int bank, int x, int y, int layer, u8 *rec, int sel)
{
    unsigned long long tex2, tex;
    char text[128];
    u8 *b;
    u8 q, k1, n1, k, n;
    int kind;

    if (sel == 0)
        func_002C7310(x, y, 0, 0xEC, 0x40, 0x80, layer);
    else
        func_002C7A30(x, y, 0, 0xEC, 0x40, 0x80, layer);
    kind = rec[0];
    if (kind >= 0x7F) {
        int e = func_002863C0(PS2_ADDR(&tex), bank);

        func_002863E0(tex, e, x + 0x5D, y + 9, 0x30, 0x30, 0);
        return;
    }
    q = kind == 0x78 ? 3 : kind % 4;
    if (q >= 3) {
        CALL_002C5160(16.0f, (char *)PS2_PTR(g_0042DC10[kind]), x + 0x34, y + 6, 0x80, layer, 0, 0);
    } else {
        FONT_COLOUR_G(6);
        FONT_SIZE_G(16.0f);
        func_00146B40((const u8 *)PS2_PTR(g_0042DC10[rec[0]]), x + 0x34, y + 6, 0x80, 0x10, layer, 0);
        FONT_SIZE_G(16.0f);
        FONT_COLOUR_G(5);
    }
    func_001204B0(text, g_004407C8, g_00428138[rec[0]] + (signed char)rec[0x13]);
    func_002C5020(16.0f, text, x + 0xDB, y + 6, layer, 0, 6);
    func_001ABE40((u8 *)PS2_PTR(icons), rec[0], x + 0x10, y + 6, 0, 0x20, 0x18, 0x80, 0, 0);
    func_002CDD90(win, x + 0x10, y + 0x20, 0x18, 0x14, layer, rec[1]);
    b = func_002CC130(&tex2, bank, 0xF, 0);
    for (k1 = 0, n1 = 0; k1 < 8; k1++) {
        if (rec[k1 + 2] < 10) {
            int dx = n1 % 4 * 0x2D, dy = ((u32)n1 >> 2) * 0xF;

            func_002861D0(tex2, b, x + 0x27 + dx, y + 0x20 + dy, layer, rec[k1 + 2]);
            n1++;
        }
    }
    for (k1 = n1; k1 < rec[0x12]; k1++) {
        int dx = k1 % 4 * 0x2D, dy = ((u32)k1 >> 2) * 0xF;

        func_002861D0(tex2, b, x + 0x27 + dx, y + 0x20 + dy, layer, 10);
    }
    for (k = 0, n = 0; k < 8; k++) {
        if (rec[k + 2] < 10) {
            int dx = n % 4 * 0x2D, dy = ((u32)n >> 2) * 0xF;

            func_00286230((u8 *)PS2_PTR(bank), x + 0x27 + dx, y + 0x23 + dy, layer, rec[k + 10]);
            n++;
        }
    }
}


#pragma pop
extern u32 g_0043C120[];                 /* the text table (32-bit string addresses) */
extern u8 g_00426620[];                  /* the game tables; +0x1B9D + id * 8: the kind of tactic `id` */
extern int g_0045CF60[];                 /* its frame's colour */
typedef struct { u8 head[0x1B9D]; u8 kind; } TacticKind;
#define TEXT_ENTRY(i) ((char *)PS2_PTR(g_0043C120[(u32)(i)]))
#ifdef SW2E_PC
#define DRAW_COMMAND_ICON func_002D5CE0
#else
void func_002D5CE0_int(int, int, int, int, int, int, int, int, u8, int);   /* (`extra` not masked) */
#define DRAW_COMMAND_ICON func_002D5CE0_int
#endif

/* 0x00288660, 0x330 bytes, matching. Draws the help line window at (x, y) for tactic / command `id`:
 * below 0x28 its text (ids whose table entry 0x004281BD + id * 8 is 3 get a frame) and icon
 * (func_002D37C0); 0x28-0x34 the icon of func_002D5CE0 and a text, ids 0x28 and 0x2C with the
 * name of the current musou attack (func_002C5980). `a`, `b` are not used. */
void func_00288660(int a, int b, int x, int y, int layer, int id, int extra)
{
    u32 who = *(u32 *)PS2_PTR(0x007729DC);
    char text[256];
    int n;

    (void)a;
    (void)b;
    func_002C7310(x, y, 0, 0x160, 0x3A, 0x80, layer);
    if (id < 0x28 && ((TacticKind *)(g_00426620 + id * 8))->kind == 3)
        func_002D2790(x, y, 0, 0x160, 0x3A, g_0045CF60, 0, 0x32);
    if (id < 0x28) {
        FONT_COLOUR_G(6);
        FONT_SIZE_G(16.0f);
        func_00146B40((const u8 *)TEXT_ENTRY(id + 0xD9), x + 0x10, y + 0x22, 0x140, 0x10, layer, 0);
        FONT_SIZE_G(16.0f);
        FONT_COLOUR_G(5);
        func_002D37C0(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, layer, id, extra);
    } else if (id < 0x35) {
        DRAW_COMMAND_ICON(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, layer, id - 0x28, extra);
        n = id - 0x28;
        if (n == 0)
            func_001204B0(text, TEXT_ENTRY(id + 0xD9), func_002C5980(who, 0));
        else if (n == 4)
            func_001204B0(text, TEXT_ENTRY(id + 0xD9), func_002C5980(who, 1));
        else
            func_001204B0(text, TEXT_ENTRY(id + 0xD9));
        FONT_COLOUR_G(6);
        FONT_SIZE_G(16.0f);
        func_00146B40((const u8 *)text, x + 0x10, y + 0x22, 0x140, 0x10, layer, 0);
        FONT_SIZE_G(16.0f);
        FONT_COLOUR_G(5);
    }
}



extern int g_00440670[];     /* weapon kind 0: levels giving a normal attack (7) */
extern u8 g_00440690[];      /* weapon kind 0: levels giving a charge attack (3) */
extern int g_004406A0[][2];   /* weapon kind 0: 4 pairs of levels giving a charge attack */
extern u8 g_00440638[];      /* weapon kind 1: normal (11) */
extern u8 g_00440648[];      /* weapon kind 1: charge (7) */
extern u8 g_00440650[];      /* weapon kind 2: normal (7) */
extern u8 g_00440658[];      /* weapon kind 2: charge (3) */
extern u8 g_00440660[];      /* weapon kind 2: charge (4) */
extern u8 g_00440668[];      /* weapon kind 2: special (2) */
extern u32 g_0043CB24[];     /* "Attack Growth: " */
extern u32 g_0043CB28[];     /* "Normal" */
extern u32 g_0043CB2C[];     /* "Charge" */
extern u32 g_0043CB30[];     /* "Special" */
extern char g_00440808[];    /* "%s%s\n" */
extern char g_00440810[];    /* "%s%s" */

#pragma push
#pragma opt_unroll_loops on

/* 0x0028CC20, 0x4AC bytes, matching. Writes into `out` the "attack growth" text for going from level
 * `from` to level `to` with weapon kind `mode` (0-2): the kinds of attacks gained (normal, charge,
 * special), from the level tables at 0x00440638-0x004406BF. Returns `out`. */
char *func_0028CC20(u8 to, u8 from, int mode, char *out)
{
    char list[256];
    int normal = 0, charge = 0, special = 0;
    int i, j;

    switch (mode) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (from < g_00440670[i]) {
                if (to < g_00440670[i])
                    break;
                normal = 1;
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (from < g_00440690[i]) {
                if (to < g_00440690[i])
                    break;
                charge = 1;
                break;
            }
        }
        if (charge)
            break;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                int t = g_004406A0[i][j];

                if (from < t) {
                    if (to < t)
                        break;
                    charge = 1;
                }
            }
            if (charge == 1)
                break;
        }
        break;
    case 1:
        for (i = 0; i < 11; i++) {
            if (from < g_00440638[i]) {
                if (to < g_00440638[i])
                    break;
                normal = 1;
                break;
            }
        }
        for (i = 0; i < 7; i++) {
            if (from < g_00440648[i]) {
                if (to < g_00440648[i])
                    break;
                charge = 1;
                break;
            }
        }
        break;
    case 2:
        for (i = 0; i < 7; i++) {
            if (from < g_00440650[i]) {
                if (to < g_00440650[i])
                    break;
                normal = 1;
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (from < g_00440658[i]) {
                if (to < g_00440658[i])
                    break;
                charge = 1;
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            if (from < g_00440660[i]) {
                if (to < g_00440660[i])
                    break;
                charge = 1;
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            int t = g_00440668[i];

            if (from < t && !(to < t)) {
                special = 1;
                break;
            }
        }
        break;
    }
    for (i = 0; i < 0x100; i++)
        list[i] = 0;
    if (normal) {
        const char *name = (const char *)PS2_PTR(g_0043CB28[0]);    /* "Normal" */

        func_001204B0(out, charge || special ? g_00440808 : g_00440810, list, name);
        func_00120928(list, out);
    }
    if (charge) {
        const char *name = (const char *)PS2_PTR(g_0043CB2C[0]);    /* "Charge" */

        func_001204B0(out, special ? g_00440808 : g_00440810, list, name);
        func_00120928(list, out);
    }
    if (special) {
        func_001204B0(out, g_00440810, list,
                      (const char *)PS2_PTR(g_0043CB30[0]));    /* "Special" */
        func_00120928(list, out);
    }
    func_001204B0(out, g_00440810,
                  (const char *)PS2_PTR(g_0043CB24[0]), list);  /* "Attack Growth: " */
    return out;
}
#pragma pop
