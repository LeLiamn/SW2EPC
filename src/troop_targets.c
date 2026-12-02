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
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
int func_001204B0(char *buf, const char *fmt, ...);   /* sprintf */
void func_00120928(char *to, const char *from);       /* strcpy */
void func_002D37C0(int x, int y, int z, int w, int h, int r, int g, int layer, int id, int extra);

int func_0027D960(int layer, u8 *a, u8 *b, int (*fn)(u8 *u, u8 *ctx), u8 *ctx);
int func_0027E030(u8 *u, u8 *ctx);
void func_002861D0(int tex, u8 *bank, int x, int y, int layer, int kind);
void func_00286230(u8 *bank, int x, int y, int layer, u32 v);

#define SEED (*(u32 *)PS2_PTR(0x7000015C))               /* (scratchpad) the random seed */
#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)
#define P(p, o) ((u8 *)PS2_PTR(*(u32 *)((p) + (o))))     /* the record a 32-bit field points to */
#define F(p, o) (*(float *)((p) + (o)))
#define FLAGS(s) (*(u32 *)((s) + 0xB8))
#define ORDERS(s) (*(u32 *)((s) + 0xBC))
#define REC(i) ((u8 *)PS2_PTR(0x006A3A30 + (i) * 0xC0))  /* battle officer i (0, 1: the commanders) */
#define NEAR_LIMIT (*(float *)PS2_PTR(0x70000170))       /* (scratchpad) a squared distance */

/* The font state (0x0056CCA4): four corner colours, then the size at 0x0056CCC0. */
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
static void set_target(u8 *s, u8 *t)
{
    if (*(u32 *)(s + 8) != PS2_ADDR(t))
        ORDERS(s) &= ~2;
    *(u32 *)(s + 8) = PS2_ADDR(t);
}

/* Sets soldier `s`'s order (its order bits 6-18 cleared). */
static void set_order(u8 *s, int o)
{
    ORDERS(s) &= 0xFFF8003F;
    s[0x7D] = o;
}

/* Soldier `s` waits `frames` (60 Hz) frames, stored as 50 Hz frames (at least 1). */
static void set_wait(u8 *s, u32 frames)
{
    u32 w;

    frames &= 0xFFFF;
    if (frames == 0) {
        *(u16 *)(s + 0x78) = 0;
        return;
    }
    w = (u32)((int)(frames * 50) / 60) & 0xFFFF;
    if (w == 0)
        w = 1;
    *(u16 *)(s + 0x78) = w;
}

/* Copies the 16-byte position of record `r`'s actor. */
static void actor_pos(float *out, u8 *r)
{
    float *p = (float *)(P(r, 0x14) + 0x40);

    out[0] = p[0];
    out[1] = p[1];
    out[2] = p[2];
    out[3] = p[3];
}

/* The province cell (x, z bytes, 5000 units each) of position `pos`. */
static void cell_of(u8 *cell, float *pos)
{
    float xz[2];

    func_00191200(xz, pos);
    cell[0] = (int)xz[0] / 5000;
    cell[1] = (int)xz[1] / 5000;
}

/* Squared flat (x, z) distance between the points `a` and `b`. */
static float hdist2(const float *a, const float *b)
{
    float x = a[0] - b[0], z = a[2] - b[2];

    return x * x + z * z;
}

/* Squared distance between the points `a` and `b`. */
static float dist2(const float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];

    return x * x + y * y + z * z;
}

/* Whether record `r` is a live enemy officer for side `side` (alive, not leaving, other side,
 * group without flag 2). */
static int is_foe(u8 *r, u32 side)
{
    u8 *g;

    if ((FLAGS(r) & 1) == 0 || (FLAGS(r) & 2) != 0)
        return 0;
    g = P(r, 0x10);
    if (side == g[0x79])
        return 0;
    return (*(u32 *)(g + 0x84) & 2) == 0;
}

/* Whether position `pos` is reachable from province cell `home` (func_00190610 says 0 there and
 * the route between the cells is shorter than 4). */
static int reachable(u16 *home, float *pos)
{
    u16 cell;

    if (func_00190610(pos, 2) != 0)
        return 0;
    cell_of((u8 *)&cell, pos);
    return (func_0018F6F0(home, &cell, 0) & 0xFFFF) < 4;
}

/* Soldier `s` targets `best`, or `second` when `best` (flag 0x200) is busy with its own target
 * (flags 0xC). */
static void pick_best_or_second(u8 *s, u8 *best, u8 *second)
{
    u8 *t = best;

    if (second != 0 && (FLAGS(best) & 0x200) != 0 && *(u32 *)(best + 8) != 0
        && (FLAGS(P(best, 8)) & 0xC) != 0)
        t = second;
    set_target(s, t);
}

/* 0x0027BB70, 0x2F4 bytes. Soldier `s` picks the nearest enemy officer (within squared flat
 * distance `lim` of the record `cmd`, reachable from cmd's cell), or the second nearest when the
 * nearest is busy. 1 when one was found. */
int func_0027BB70(float lim, u8 *s, u8 *cmd)
{
    u32 side = P(s, 0x10)[0x79];
    float home_pos[4], pos[4], d, t, best = lim, second = lim;
    u8 *r, *b = 0, *n = 0, *c;
    u16 home;
    u32 i;

    actor_pos(home_pos, cmd);
    cell_of((u8 *)&home, home_pos);
    for (i = 0, r = REC(4); i < 0x76; i++, r += 0xC0) {
        if (!is_foe(r, side))
            continue;
        actor_pos(pos, r);
        if (!reachable(&home, pos))
            continue;
        d = hdist2(home_pos, pos);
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
    if (b == 0)
        return 0;
    pick_best_or_second(s, b, n);
    return 1;
}

/* 0x0027C030, 0x198 bytes. Soldier `s` closes in on its target: within 300 units it takes order
 * 2 and waits 60-89 frames, else it moves toward it for 40-79 frames (func_00238AE0). */
void func_0027C030(u8 *s)
{
    float a[4], b[4];

    actor_pos(a, s);
    actor_pos(b, P(s, 8));
    if (dist2(b, a) <= 90000.0f) {
        set_order(s, 2);
        func_00204C50(s);
        ORDERS(s) |= 0x10000;
        set_wait(s, RANDOM() % 30 + 60);
    } else {
        func_00238AE0(s, RANDOM() % 40 + 40);
    }
}

/* 0x0027C210, 0x1CC bytes. Soldier `s` thrusts (order 2): with `item` set and a reason to fetch
 * a healing item (func_0027BE70) it marks order bit 0x1000000; it faces its target (or its side's
 * commander) and waits 180-239 frames. */
void func_0027C210(u8 *s, int item)
{
    u8 *a;
    float d[4], here[4], there[4], len;

    set_order(s, 2);
    if (item != 0 && func_0027BE70(s) != 0)
        func_00204CD0(s, 0x1000000);
    func_00204D00(s, 1);
    if (*(u32 *)(s + 8) != 0)
        a = P(P(s, 8), 0x14);
    else
        a = P(REC((FLAGS(s) & 0x20) == 0), 0x14);
    actor_pos(here, s);
    there[0] = F(a, 0x40);
    there[1] = F(a, 0x44);
    there[2] = F(a, 0x48);
    there[3] = F(a, 0x4C);
    d[0] = here[0] - there[0];
    d[1] = here[1] - there[1];
    d[2] = here[2] - there[2];
    len = 1.0f / sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= len;
    d[1] *= len;
    d[2] *= len;
    d[3] = 0.0f;
    func_00204CB0(s, d);
    ORDERS(s) |= 0x10000;
    set_wait(s, RANDOM() % 60 + 180);
}

/* 0x0027C690, 0x274 bytes. Soldier `s` picks the weakest (lowest life, below 1000) enemy officer
 * within squared flat distance `lim` of the record `cmd` and reachable from its cell. 1 when one
 * was found. */
int func_0027C690(float lim, u8 *s, u8 *cmd)
{
    u32 side = P(s, 0x10)[0x79];
    float home_pos[4], pos[4];
    u8 *r, *b = 0;
    short life = 1000;
    u16 home;
    u32 i;

    actor_pos(home_pos, cmd);
    cell_of((u8 *)&home, home_pos);
    for (i = 0, r = REC(4); i < 0x76; i++, r += 0xC0) {
        if (!is_foe(r, side))
            continue;
        actor_pos(pos, r);
        if (!(hdist2(home_pos, pos) <= lim))
            continue;
        if (!reachable(&home, pos))
            continue;
        if (*(short *)(r + 0x82) < life) {
            b = r;
            life = *(short *)(r + 0x82);
        }
    }
    if (b == 0)
        return 0;
    set_target(s, b);
    return 1;
}

/* 0x0027CD70, 0x2D4 bytes. Soldier `s` picks the enemy officer nearest to itself among those
 * within squared flat distance `lim` of the record `cmd` and reachable from its cell. 1 when one
 * was found. */
int func_0027CD70(float lim, u8 *s, u8 *cmd)
{
    u32 side = P(s, 0x10)[0x79];
    float self_pos[4], home_pos[4], pos[4], d, best;
    u8 *r, *b = 0;
    u16 home;
    u32 i;

    actor_pos(self_pos, s);
    actor_pos(home_pos, cmd);
    cell_of((u8 *)&home, home_pos);
    best = NEAR_LIMIT;
    for (i = 0, r = REC(4); i < 0x76; i++, r += 0xC0) {
        if (!is_foe(r, side))
            continue;
        actor_pos(pos, r);
        if (!(hdist2(home_pos, pos) <= lim))
            continue;
        if (!reachable(&home, pos))
            continue;
        d = hdist2(self_pos, pos);
        if (d < best) {
            best = d;
            b = r;
        }
    }
    if (b == 0)
        return 0;
    set_target(s, b);
    return 1;
}

/* 0x0027D340, 0x368 bytes. Soldier `s` picks the enemy officer nearest to itself (or the second
 * nearest when the nearest is busy) among those within squared flat distance `lim` of the record
 * `cmd` and reachable from its cell. 1 when one was found. */
int func_0027D340(float lim, u8 *s, u8 *cmd)
{
    u32 side = P(s, 0x10)[0x79];
    float self_pos[4], home_pos[4], pos[4], d, t, best, second;
    u8 *r, *b = 0, *n = 0, *c;
    u16 home;
    u32 i;

    actor_pos(self_pos, s);
    actor_pos(home_pos, cmd);
    cell_of((u8 *)&home, home_pos);
    best = NEAR_LIMIT;
    second = NEAR_LIMIT;
    for (i = 0, r = REC(4); i < 0x76; i++, r += 0xC0) {
        if (!is_foe(r, side))
            continue;
        actor_pos(pos, r);
        if (!(hdist2(home_pos, pos) <= lim))
            continue;
        if (!reachable(&home, pos))
            continue;
        d = hdist2(self_pos, pos);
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
    if (b == 0)
        return 0;
    pick_best_or_second(s, b, n);
    return 1;
}

/* The context func_0027DF90 hands to func_0027E030 (16-aligned on the stack). */
typedef struct {
    float normal[4];     /* the border direction crossed with up */
    float *pos;          /* out: the gate position */
    float *dir;          /* out: the border direction (x, 0, z, 0) */
    float best;          /* the best distance along dir so far */
    int found;
} GateCtx;

/* 0x0027DF90, 0x94 bytes. The gate between province cells `a` and `b` on layer `layer`: `dir`
 * becomes the direction from a to b, and func_0027E030 runs on the stage units along that border
 * to fill `pos`. */
void func_0027DF90(u8 layer, u16 *a, u16 *b, float *pos, float *dir)
{
    const float *up = (const float *)PS2_PTR(0x70000010);   /* (scratchpad) the up vector */
    u8 *ca = (u8 *)a, *cb = (u8 *)b;
    GateCtx ctx;

    dir[0] = (float)(int)(cb[0] - ca[0]);
    dir[1] = 0.0f;
    dir[2] = (float)(int)(cb[1] - ca[1]);
    dir[3] = 0.0f;
    ctx.normal[0] = dir[1] * up[2] - up[1] * dir[2];
    ctx.normal[1] = dir[2] * up[0] - up[2] * dir[0];
    ctx.normal[2] = dir[0] * up[1] - up[0] * dir[1];
    ctx.normal[3] = 0.0f;
    ctx.pos = pos;
    ctx.dir = dir;
    ctx.found = 0;
    func_0027D960(layer, ca, cb, func_0027E030, (u8 *)&ctx);
}

/* 0x0027E030, 0x1E4 bytes. For stage unit `u` on a border (func_0027DF90's context `ctx`): the
 * segment between the two points of its object kind (func_001FF140, +0x10 and +0x20) in the
 * unit's matrix; the nearest such segment along the border direction gives the gate position
 * (its middle, pushed along the normal, raised by half its height). Always 1 (keep going). */
int func_0027E030(u8 *u, u8 *ctx)
{
    GateCtx *g = (GateCtx *)ctx;
    float *m = (float *)u;
    u8 *kind = func_001FF140(*(u16 *)(u + 0x54));
    float *v0 = (float *)(kind + 0x10), *v1 = (float *)(kind + 0x20);
    float p[4], q[4], e[4], t, h;
    int i;

    for (i = 0; i < 4; i++) {
        p[i] = m[i] * v0[0] + m[4 + i] * v0[1] + m[8 + i] * v0[2] + m[12 + i] * v0[3];
        q[i] = m[i] * v1[0] + m[4 + i] * v1[1] + m[8 + i] * v1[2] + m[12 + i] * v1[3];
    }
    for (i = 0; i < 4; i++)
        e[i] = q[i] - p[i];
    t = g->dir[0] * e[0] + g->dir[1] * e[1] + g->dir[2] * e[2];
    if (t <= 0.0f) {
        for (i = 0; i < 4; i++)
            p[i] += g->dir[i] * t;
    }
    t = g->dir[0] * p[0] + g->dir[1] * p[1] + g->dir[2] * p[2];
    if (g->found == 0 || t < g->best) {
        g->best = t;
        h = (g->normal[0] * e[0] + g->normal[1] * e[1] + g->normal[2] * e[2]) * 0.5f;
        for (i = 0; i < 4; i++)
            g->pos[i] = p[i] + g->normal[i] * h;
        g->pos[1] = 0.0f + g->pos[1] + 0.5f * e[1];
        g->found = 1;
    }
    return 1;
}

/* 0x002861D0, 0x58 bytes, matching. Draws icon `kind` (16-pixel cells of a 0x30 x 0x10 strip) of texture
 * `tex` / bank `bank` at (x, y) (func_002CC560). */
void func_002861D0(int tex, u8 *bank, int x, int y, int layer, int kind)
{
    func_002CC560(bank, tex, x, y, 0, 0x30, 0x10, 0, kind << 4, 0x30, 0x10, 0x80, layer, 0, 0);
}

/* 0x00286230, 0x188 bytes. Draws the two-digit number `v` (tens digit only when not 0) at
 * (x + 0x1B, y) with the digit sprites of bank `bank`, coloured by its range (1-9, 10-15,
 * 16-20: colours at 0x00412738). */
void func_00286230(u8 *bank, int x, int y, int layer, u32 v)
{
    const u32 *colours = (const u32 *)PS2_PTR(0x00412738);
    float pos[4];
    int c = 2;     /* the original leaves it unset for 21 and above */
    int tens;

    v &= 0xFF;
    if (v != 0 && v < 10)
        c = 0;
    else if (v < 0x10)
        c = 1;
    else if (v < 0x15)
        c = 2;
    tens = ((int)v / 10) & 0xFF;
    if (tens != 0) {
        pos[0] = (float)(x + 0x1B);
        pos[1] = (float)y;
        pos[2] = 0.0f;
        *(u32 *)&pos[3] = 0x3F800000;     /* 1.0f */
        func_001ABCE0(1.0f, 1.0f, bank, tens + 0x10, pos, colours + c, layer, 0);
    }
    pos[0] = (float)(x + 0x22);
    pos[1] = (float)y;
    pos[2] = 0.0f;
    *(u32 *)&pos[3] = 0x3F800000;
    func_001ABCE0(1.0f, 1.0f, bank, ((int)v % 10 & 0xFF) + 0x10, pos, colours + c, layer, 0);
}

/* 0x00286420, 0x48C bytes. Draws an army attack window at (x, y) for the record `rec` (selected
 * window when `sel`): its weapon name (outlined for kinds 3 / 0x78), the attack value, the weapon
 * icon, the bar, then the eight attack slots (icons of the filled ones, empty ones up to
 * rec[0x12]) with their levels. Records with a kind of 0x7F or more show a single emblem. */
void func_00286420(int win, int icons, int bank, int x, int y, int layer, u8 *rec, int sel)
{
    char text[128];
    unsigned long long tex, tex2;
    u8 *b;
    u32 k, n, kind;
    u32 *names = (u32 *)PS2_PTR(0x0042DC10);

    if (sel == 0)
        func_002C7310(x, y, 0, 0xEC, 0x40, 0x80, layer);
    else
        func_002C7A30(x, y, 0, 0xEC, 0x40, 0x80, layer);
    kind = rec[0];
    if (kind >= 0x7F) {
        int e = func_002863C0(PS2_ADDR(&tex), bank);

        func_002863E0((int)tex, e, x + 0x5D, y + 9, 0x30, 0x30, 0);
        return;
    }
    if (kind == 0x78)
        k = 3;
    else
        k = (int)kind % 4 & 0xFF;
    if (k < 3) {
        FONT_COLOUR(6);
        FONT_SIZE(16.0f);
        func_00146B40((const u8 *)PS2_PTR(names[rec[0]]), x + 0x34, y + 6, 0x80, 0x10, layer, 0);
        FONT_SIZE(16.0f);
        FONT_COLOUR(5);
    } else {
        func_002C5160(16.0f, (char *)PS2_PTR(names[kind]), x + 0x34, y + 6, 0x80, layer, 0, 0);
    }
    func_001204B0(text, (const char *)PS2_PTR(0x004407C8),
                  ((u8 *)PS2_PTR(0x00428138))[rec[0]] + (signed char)rec[0x13]);
    func_002C5020(16.0f, text, x + 0xDB, y + 6, layer, 0, 6);
    func_001ABE40((u8 *)PS2_PTR(icons), rec[0], x + 0x10, y + 6, 0, 0x20, 0x18, 0x80, 0, 0);
    func_002CDD90(win, x + 0x10, y + 0x20, 0x18, 0x14, layer, rec[1]);
    b = func_002CC130(&tex2, bank, 0xF, 0);
    for (k = 0, n = 0; k < 8; k++) {
        if (rec[k + 2] < 10) {
            func_002861D0((int)tex2, b, x + 0x27 + (n & 3) * 0x2D, y + 0x20 + (n >> 2) * 0xF, layer,
                          rec[k + 2]);
            n = (n + 1) & 0xFF;
        }
    }
    while (n < rec[0x12]) {
        func_002861D0((int)tex2, b, x + 0x27 + (n & 3) * 0x2D, y + 0x20 + (n >> 2) * 0xF, layer, 10);
        n = (n + 1) & 0xFF;
    }
    for (k = 0, n = 0; k < 8; k++) {
        if (rec[k + 2] < 10) {
            func_00286230((u8 *)PS2_PTR(bank), x + 0x27 + (n & 3) * 0x2D, y + 0x23 + (n >> 2) * 0xF,
                          layer, rec[k + 10]);
            n = (n + 1) & 0xFF;
        }
    }
}

/* 0x00288660, 0x330 bytes. Draws the help line window at (x, y) for tactic / command `id`:
 * below 0x28 its text (ids whose table entry 0x004281BD + id * 8 is 3 get a frame) and icon
 * (func_002D37C0); 0x28-0x34 the icon of func_002D5CE0 and a text, ids 0x28 and 0x2C with the
 * name of the current musou attack (func_002C5980). `a`, `b` are not used. */
void func_00288660(int a, int b, int x, int y, int layer, int id, int extra)
{
    u32 who = *(u32 *)PS2_PTR(0x007729DC);
    char text[256];

    (void)a;
    (void)b;
    func_002C7310(x, y, 0, 0x160, 0x3A, 0x80, layer);
    if (id < 0x28 && ((u8 *)PS2_PTR(0x004281BD))[id * 8] == 3)
        func_002D2790(x, y, 0, 0x160, 0x3A, (int *)PS2_PTR(0x0045CF60), 0, 0x32);
    if (id < 0x28) {
        FONT_COLOUR(6);
        FONT_SIZE(16.0f);
        func_00146B40((const u8 *)TEXT(id + 0xD9), x + 0x10, y + 0x22, 0x140, 0x10, layer, 0);
        FONT_SIZE(16.0f);
        FONT_COLOUR(5);
        func_002D37C0(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, layer, id, extra);
    } else if (id < 0x35) {
        func_002D5CE0(x + 0x10, y + 8, 0, 0x92, 0x1A, 0x80, 0x80, layer, (id - 0x28) & 0xFF, extra);
        if (id == 0x28)
            func_001204B0(text, TEXT(id + 0xD9), func_002C5980(who, 0));
        else if (id == 0x2C)
            func_001204B0(text, TEXT(id + 0xD9), func_002C5980(who, 1));
        else
            func_001204B0(text, TEXT(id + 0xD9));
        FONT_COLOUR(6);
        FONT_SIZE(16.0f);
        func_00146B40((const u8 *)text, x + 0x10, y + 0x22, 0x140, 0x10, layer, 0);
        FONT_SIZE(16.0f);
        FONT_COLOUR(5);
    }
}

/* Whether the first entry of `tab` (n bytes) above `from` is at most `to`. */
static int first_above_u8(const u8 *tab, int n, u32 from, u32 to)
{
    int i;

    for (i = 0; i < n; i++)
        if (from < tab[i])
            return tab[i] <= to;
    return 0;
}

/* The same over n ints. */
static int first_above_int(const int *tab, int n, int from, int to)
{
    int i;

    for (i = 0; i < n; i++)
        if (from < tab[i])
            return tab[i] <= to;
    return 0;
}

/* 0x0028CC20, 0x4AC bytes. Writes into `out` the "attack growth" text for going from level
 * `from` to level `to` with weapon kind `mode` (0-2): the kinds of attacks gained (normal, charge,
 * special), from the level tables at 0x00440638-0x004406BF. Returns `out`. */
char *func_0028CC20(u8 to, u8 from, int mode, char *out)
{
    char list[256];
    int normal = 0, charge = 0, special = 0;
    int i, j;

    if (mode == 2) {
        normal = first_above_u8((const u8 *)PS2_PTR(0x00440650), 7, from, to);
        if (first_above_u8((const u8 *)PS2_PTR(0x00440658), 3, from, to))
            charge = 1;
        if (first_above_u8((const u8 *)PS2_PTR(0x00440660), 4, from, to))
            charge = 1;
        for (i = 0; i < 2; i++) {
            u32 t = ((const u8 *)PS2_PTR(0x00440668))[i];

            if (from < t && t <= to) {
                special = 1;
                break;
            }
        }
    } else if (mode == 1) {
        normal = first_above_u8((const u8 *)PS2_PTR(0x00440638), 11, from, to);
        charge = first_above_u8((const u8 *)PS2_PTR(0x00440648), 7, from, to);
    } else if (mode == 0) {
        normal = first_above_int((const int *)PS2_PTR(0x00440670), 7, from, to);
        charge = first_above_u8((const u8 *)PS2_PTR(0x00440690), 3, from, to);
        if (!charge) {
            const int *pairs = (const int *)PS2_PTR(0x004406A0);

            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2; j++) {
                    int t = pairs[i * 2 + j];

                    if ((int)from < t) {
                        if ((int)to < t)
                            break;
                        charge = 1;
                    }
                }
                if (charge)
                    break;
            }
        }
    }
    for (i = 0; i < 0x100; i++)
        list[i] = 0;
    if (normal) {
        func_001204B0(out, (const char *)PS2_PTR(charge || special ? 0x00440808 : 0x00440810), list,
                      (const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043CB28)));    /* "Normal" */
        func_00120928(list, out);
    }
    if (charge) {
        func_001204B0(out, (const char *)PS2_PTR(special ? 0x00440808 : 0x00440810), list,
                      (const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043CB2C)));    /* "Charge" */
        func_00120928(list, out);
    }
    if (special) {
        func_001204B0(out, (const char *)PS2_PTR(0x00440810), list,
                      (const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043CB30)));    /* "Special" */
        func_00120928(list, out);
    }
    func_001204B0(out, (const char *)PS2_PTR(0x00440810),
                  (const char *)PS2_PTR(*(u32 *)PS2_PTR(0x0043CB24)), list);  /* "Attack Growth: " */
    return out;
}
