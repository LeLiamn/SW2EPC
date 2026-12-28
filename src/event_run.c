/*
 * event_run.c - pieces of the event scene runtime (parts of 0x001D8140-0x001DF160): the event
 * scene's frame (set-up, drawing by scene kind 4), the command dispatchers by kind (tables at
 * 0x0040CA30-0x0040CB70), the event file cache (0x0073C7B0), the camera shake records and the
 * three effect pairs (0x00730DA0). Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EVENT_RUN_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001DC490    /* the original passes `i` unmasked */
#define SW2E_OWN_PROTO_func_001DD0F0
int func_001DC490(unsigned short, unsigned short);
void func_001DD0F0(unsigned short, unsigned int, unsigned short, int, int);
/* (the original passes the record on; the callee does not read it) */
#define SW2E_OWN_PROTO_func_001D75D0
void func_001D75D0(unsigned char *);
#define SET_EVENT_VIEW(p) func_001D75D0(p)
#else
#define SET_EVENT_VIEW(p) func_001D75D0()
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001E1380            /* its argument is not masked here */
#define func_001E1380 old_001E1380
#define SW2E_OWN_PROTO_func_0014DFC0            /* its float comes last */
#define func_0014DFC0 old_0014DFC0
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_001E1380
void func_001E1380(int);
#undef func_0014DFC0
void func_0014DFC0(void *, void *, unsigned char **, int, float);
#define EXPR_PLAY(t, a, s, expr, part) func_0014DFC0(a, s, expr, part, t)
#else
#define EXPR_PLAY(t, a, s, expr, part) func_0014DFC0(t, a, s, expr, part)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*EvFn)(u8 *p);

extern int g_0045D374;                   /* (small data) the scene kind */
extern u8 g_0045D3D4;                    /* (small data) the scene kind kept */
extern int g_0045D3E0;                   /* (small data) the player */
#ifdef SW2E_PC
extern ps2ptr g_0045D3E4_a;
#define g_0045D3E4 ((u8 *)PS2_PTR(g_0045D3E4_a))
#define g_0045D3E4_SET(v) (g_0045D3E4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D3E4;
#define g_0045D3E4_a (*(ps2ptr *)&g_0045D3E4)
#define g_0045D3E4_SET(v) (g_0045D3E4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D3E8_a;
#define g_0045D3E8 ((u8 *)PS2_PTR(g_0045D3E8_a))
#define g_0045D3E8_SET(v) (g_0045D3E8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D3E8;
#define g_0045D3E8_a (*(ps2ptr *)&g_0045D3E8)
#define g_0045D3E8_SET(v) (g_0045D3E8 = (v))
#endif
extern u8 *g_0045D3F0[2];                /* (small data) the players' shake records */
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* (small data) the camera */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
extern u8 g_00730570[2][0x240];          /* the players' cameras */
extern u8 g_006CDF50[][0x150];           /* the unit set-up records */
extern u8 g_00730A20[2][0x174];
extern u8 g_00730DA0[3][0x10];           /* the effect pairs */
extern int g_00730E50[];
extern u8 *g_0073C7B0[0x34F];            /* the event file cache */
extern u8 g_0073C7A4[];
extern u8 g_0073C7A5[];
extern char g_00428EE8[];                /* the allocations' source name */
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0;
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern EvFn g_0040CA30[0xD], g_0040CA70[9], g_0040CB30[5], g_0040CB48[3], g_0040CB58[3];
extern EvFn g_0040CB70[8];

#define CMD(p) PS2_LOADP(u8 *, ((p) + 8))
#define CMD_SET(p, v) PS2_STOREP(u8 *, ((p) + 8), v)

void func_001D7760(void);
void func_001D7BD0(void);
void func_001D7920(void);
void func_001D79D0(float dt, u8 *e);
void func_001DA940(u8 *p);
void func_001DB8C0(void);
void func_001DA980(u8 *p);
void func_001D76F0(u8 *c);
void func_001E2150(u8 *p);
void func_001D9750(int k);
void func_001DAEB0(u8 *p);
void func_002E9B70(u8 *p);

/* 0x001D8140, 0x28 bytes, matching. */
void func_001D8140(void)
{
    if (g_0045D3E0 == 0)
        func_003E7310(1);
}

/* 0x001D8DB0, 0x1C bytes, matching. */
void func_001D8DB0(void)
{
    func_00217BC0();
}

/* 0x001D8E30, 0x1C bytes, matching. */
void func_001D8E30(void)
{
    func_002E5ED0();
}

/* 0x001D8E50, 0x34 bytes, matching. Switches the drawing to the event scene kind (4). */
void func_001D8E50(u8 *e)
{
    func_001D7760();
    if (g_0045D374 != 4) {
        g_0045D3D4 = g_0045D374;
        g_0045D374 = 4;
    }
}

/* 0x001D8E90, 0x2C bytes, matching. (`p` unused: its caller passes the event record.) */
void func_001D8E90(u8 *p)
{
    func_001D7BD0();
    func_001D7920();
    func_001C8B30();
}

/* 0x001D8EC0, 0x24 bytes, matching. */
void func_001D8EC0(float dt, u8 *e)
{
    func_001D79D0(dt, e);
    func_001C8A00();
}

/* 0x001D8EF0, 0x1C bytes, matching. */
void func_001D8EF0(int a, int b)
{
    func_001C92D0(b);
}

/* 0x001D8F10, 0x2C bytes, matching. Back to the kept scene kind. */
void func_001D8F10(u8 *p)
{
    func_001C8870(0xB);
    func_001C8870(0xC);
    g_0045D374 = g_0045D3D4;
}

/* 0x001D8F40, 0x4C bytes, matching. Runs command `p` by its kind (+5). */
void func_001D8F40(u8 *p)
{
    u8 b = CMD(p)[5];

    if (b < 0xD && g_0040CA30[b] != 0)
        g_0040CA30[b](p);
}

/* 0x001D91A0, 0x50 bytes, matching. */
void func_001D91A0(u8 *p, int b)
{
    func_001DA940(p);
    func_001DAD50((unsigned int *)(p), (unsigned char *)PS2_PTR(func_0020E7B0()));
    func_001DA9A0(PS2_ADDR(p), b);
}

/* 0x001D9280, 0x54 bytes, matching. Starts the event for the current player. */
void func_001D9280(u8 *p)
{
    func_001D91A0(p, (int)PS2_ADDR(g_00730A20[g_0045D3E0]));
    func_001D91F0((unsigned int *)(p), 1);
}

/* 0x001D92E0, 0x6C bytes, matching. Ends it. */
void func_001D92E0(u8 *p)
{
    func_001DB8C0();
    func_00272C00(p);
    func_001D8F10(p);
    func_001DA980(p);
    func_001D76F0(g_00730570[g_0045D3E0]);
    func_001E3010(PS2_ADDR(p));
    g_0073C7A4[0] = 0;
}

/* 0x001D9350, 0x5C bytes, matching. */
void func_001D9350(u8 *p)
{
    g_0045D2C0_SET(g_00730570[g_0045D3E0]);
    SET_EVENT_VIEW(p);
#ifdef SW2E_PC
    /* (with no event file started (record bit 0 clear, e.g. the end of a battle that had no
     * intro), the original still poses the actor list of the last event, whose files were freed
     * at that battle's tear-down: harmless reads of stale PS2 memory there, a crash here) */
    if ((*(u32 *)p & 1) != 0)
#endif
    func_001E2150(p);
    func_001D8E90(p);
    func_00272B60(p);
}

/* 0x001D9610, 0x58 bytes, matching. Entry `b` of block `a` of the event data. */
u8 *func_001D9610(int a, int b)
{
    u8 *t = func_0020E8B0();
    int *p = (int *)(t + *(int *)(t + a * 4));
    u8 *q = (u8 *)p + *p;

    return q + *(int *)(q + b * 4);
}

/* 0x001D9750, 0x5C bytes, matching. Loads event file `k`. */
void func_001D9750(int k)
{
    g_0073C7B0[k] = func_001026D0(1, k + 0xE3, 0, 1, 0, 0, g_00428EE8, 0x166);
}

/* 0x001D9670, 0x64 bytes, matching. Event file `v` (0x11CF-0x151D), loaded on first use. */
u8 *func_001D9670(int v)
{
    int k = v - 0x11CF;

    if (v < 0x11CF || v > 0x151D)
        return 0;
    if (g_0073C7B0[k] == 0)
        func_001D9750(k);
    return g_0073C7B0[k];
}

extern u8 g_0073C460[];                  /* the event state (the file cache at +0x350) */

/* 0x001D97B0, 0x5C bytes, matching. Frees the cached event files. */
void func_001D97B0(void)
{
    int k;

    for (k = 0; k < 0x34F; k++) {
        u8 *e = g_0073C460 + k * 4;

        if (PS2_LOADP(u8 *, e + 0x350) != 0) {
            func_00102EC0(PS2_LOADP(u8 *, e + 0x350));
            PS2_STOREP(u8 *, e + 0x350, 0);
        }
    }
}

/* 0x001D9810, 0x38 bytes, matching. */
void func_001D9810(u8 *p)
{
    u8 *q = CMD(p);

    u8 *r = q + q[6];

    func_001D6BD0((unsigned int *)(p + 0x48), (unsigned int *)(q + r[7] + 7), q[7], r[7]);
}

/* 0x001DA7E0, 0x6C bytes, matching. */
void func_001DA7E0(u8 *p)
{
    u8 b;

    if (p[0x51] == 0 && CMD(p)[4] != 8)
        return;
    b = CMD(p)[4];
    if (b < 9 && g_0040CA70[b] != 0)
        g_0040CA70[b](p);
}

/* 0x001DA850, 0x4C bytes, matching. */
void func_001DA850(u8 *p)
{
    u8 b = CMD(p)[5];

    if (b < 5 && g_0040CB30[b] != 0)
        g_0040CB30[b](p);
}

/* 0x001DA8A0, 0x4C bytes, matching. */
void func_001DA8A0(u8 *p)
{
    u8 b = CMD(p)[5];

    if (b < 3 && g_0040CB48[b] != 0)
        g_0040CB48[b](p);
}

/* 0x001DA8F0, 0x4C bytes, matching. */
void func_001DA8F0(u8 *p)
{
    u8 b = CMD(p)[5];

    if (b < 3 && g_0040CB58[b] != 0)
        g_0040CB58[b](p);
}

/* 0x001DA940, 0x40 bytes, matching. Resets an event runner. */
void func_001DA940(u8 *p)
{
    func_00118850(p, 0x60);
    *(int *)(p + 0x18) = -1;
    p[0x51] = 1;
    *(float *)(p + 0x40) = -1.0f;
}

/* 0x001DA980, 0x14 bytes, matching. */
void func_001DA980(u8 *p)
{
    *(u32 *)p &= 0xFFFFFFFE;
}

/* 0x001DB1B0, 0x28 bytes, matching. */
void func_001DB1B0(u8 *p)
{
    if (*(int *)(p + 0x20) == 0)
        func_001DAEB0(p);
}

extern u32 g_7000015C;                   /* (scratchpad) the random seed */
extern u8 g_00669D60[];                  /* the settings */
extern char g_00428F80[];                /* the source file name (for the loader's messages) */

/* 0x001DB660, 0x4C bytes, matching. */
void func_001DB660(u8 *p)
{
    u8 b = CMD(p)[5];

    if (b < 8 && g_0040CB70[b] != 0)
        g_0040CB70[b](p);
}

/* 0x001DB8A0, 0x20 bytes, matching. */
void func_001DB8A0(u8 *e)
{
    g_0045D3E8_SET(func_0020EC50(0x100));
}

/* 0x001DB8C0, 0xC bytes, matching. */
void func_001DB8C0(void)
{
    (*g_0073C7A5) = 0;
}

/* 0x001DB8D0, 0x8 bytes, matching. */
u8 *func_001DB8D0(void)
{
    return g_0045D3E4;
}

/* 0x001DB9F0, 0x2C bytes, matching. */
void func_001DB9F0(void)
{
    if (g_0045D3E4 != 0) {
        func_00102EC0(g_0045D3E4);
        g_0045D3E4_SET(0);
    }
}

/* 0x001DBA20, 0x48 bytes, matching. */
static char func_001DBA20(int v)
{
    if (v < 0x39)
        return 0;
    if (v < 0x3D)
        return 1;
    if (v < 0x40)
        return 2;
    return 0;
}

/* ---- The event scene's actors each frame (per player 0x38-byte lists at 0x00730DE0: +0 actors,
 * +4 motion states (0x20), +8 expression records (0x10), +0xC their motion states, +0x10 / +0x14
 * motion / expression times, +0x18 kinds (u16), +0x1C sub-actor set, +0x24 flags, +0x28 sub-actor
 * tables, +0x34 count; addresses all) ---- */

/* The event scene's actor lists as a record (all addresses). */
typedef struct {
    ps2ptr actors, motions, exprs, expr_states, times, expr_times;
    ps2ptr kinds;                               /* (+0x18) */
    ps2ptr set;                                 /* (+0x1C) */
    ps2ptr unknown_20;
    ps2ptr flags;                               /* (+0x24) */
    ps2ptr parts[2];                            /* (+0x28) */
    ps2ptr unknown_30;
    int count;                                  /* (+0x34) */
} EvActors;
extern EvActors g_00730DE0[2];

#ifdef SW2E_PC
#include "sw2e_pc.h"
#endif

#define EVL() (((u8 (*)[0x38])g_00730DE0)[g_0045D3E0])
#define EVW(o) (*(u32 *)(EVL() + (o)))
#define EVA(o, i, sz) ((u8 *)PS2_PTR(EVW(o)) + (i) * (sz))

/* A sub-actor's record. */
typedef struct {
    u32 obj;                                    /* the sub-actor's object */
    ps2ptr motion;                              /* its motion state */
    float time;                                 /* (+8) in that motion */
    u8 model;                                   /* (+0xC) not 0: a model */
    u8 unknown_0D[2];
    u8 flags;                                   /* (+0xF) 2: drawn */
} EvPart;
typedef struct { u32 n; ps2ptr parts; } EvParts;       /* parts: EvPart records */
#define EV_ACTORS ((EvActors *)(void *)g_00730DE0)

/* Whether entry `i` has an actor. */
static inline int ev_actor_on(u16 i)
{
    return (int)i < EV_ACTORS[g_0045D3E0].count ? ((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i] != 0 : 0;
}

/* Entry `i`'s sub-actors: a count and their records (its set by +0x1C). */
#define EV_PARTS(i) (&((EvParts *)PS2_PTR(EV_ACTORS[g_0045D3E0].parts[((u8 *)PS2_PTR(EV_ACTORS[g_0045D3E0].set))[i]]))[i])
/* Their count (the list's address kept: the loop over them starts from it). */
static inline u32 ev_part_count(u16 i)
{
    EvActors *l = &EV_ACTORS[g_0045D3E0];

    return ((EvParts *)PS2_PTR(l->parts[((u8 *)PS2_PTR(EV_ACTORS[g_0045D3E0].set))[i]]))[i].n;
}

/* Sub-actor `k` of entry `i`. */
static inline EvPart *ev_part_at(u16 i, u16 k)
{
    return &((EvPart *)PS2_PTR(EV_PARTS(i)->parts))[k];
}

/* Whether it is there / there and drawn; whether it is a model (0 when not there). */
static inline int ev_part_on(u16 i, u16 k)
{
    if (ev_actor_on(i)) {
        if (k < EV_PARTS(i)->n)
            return ((EvPart *)PS2_PTR(EV_PARTS(i)->parts))[k].obj != 0;
    }
    return 0;
}

static inline u32 ev_part_shown(u16 i, u16 k)
{
    return ev_part_on(i, k) ? ((EvPart *)PS2_PTR(EV_PARTS(i)->parts))[k].flags & 2 : 0;
}

static inline u32 ev_part_model(u16 i, u16 k)
{
    return ev_part_on(i, k) ? ((EvPart *)PS2_PTR(EV_PARTS(i)->parts))[k].model : 0;
}

/* The sub-actor's motion state when it is a model (0: none). */
static inline u32 ev_part_motion(u16 i, u16 k)
{
    return ev_part_model(i, k) ? ev_part_at(i, k)->motion : 0;
}

typedef struct { signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1; } EvBits;
typedef struct { ps2ptr motion; u32 unknown_04[7]; } EvMotion;     /* a motion state */
typedef struct { ps2ptr file; u32 unknown_04[3]; } EvExpr;         /* an expression record */

/* Whether entry `i` has an actor and a motion / an expression. */
static inline int ev_motion_on(u16 i)
{
    return ev_actor_on(i) ? ((EvMotion *)PS2_PTR(EV_ACTORS[g_0045D3E0].motions))[i].motion != 0 : 0;
}

static inline int ev_expr_on(u16 i)
{
    return ev_actor_on(i) ? ((EvExpr *)PS2_PTR(EV_ACTORS[g_0045D3E0].exprs))[i].file != 0 : 0;
}

/* `t` kept within lo .. hi. The original has two versions, whose arguments are worked out (last to
 * first) in different orders: EV_WITHIN_BODY is their common body. */
#ifndef SW2E_PC
#define EV_WITHIN_BODY                                  \
    float r;                                            \
                                                        \
    asm {                                               \
        .set noreorder;                                 \
        max.s r, t, lo;                                 \
        min.s r, r, hi;                                 \
        .set reorder;                                   \
    }                                                   \
    return r;
#else
#define EV_WITHIN_BODY return f_min(f_max(t, lo), hi);
#endif
static inline float ev_within(float hi, float t, float lo)
{
    EV_WITHIN_BODY
}
static inline float ev_within2(float lo, float hi, float t)
{
    EV_WITHIN_BODY
}

/* Time `t` kept within `n` frames (0 .. n - 1). */
#define EV_IN_FRAMES(t, n) ev_within((float)((u32)(n) - 1), t, 0.0f)
#define EV_FRAMES(m) (*(u32 *)((u8 *)PS2_PTR((m)->motion) + 8))

#pragma push
#pragma always_inline on                 /* (the track helper has a loop) */
/* A node of an actor (0x70 bytes). */
typedef struct {
    float pos[4], rot[4];
    float matrix[16];                           /* (+0x20) */
    u32 unknown_60[2];
    u8 dirty;                                   /* (+0x68) */
    u8 unknown_69[7];
} EvNode;

/* The value of a motion track of kind `size` (0 none, 1 constant, else that many words a key: its
 * end time and four coefficients) at time `t`. */
static inline float ev_track_value(const float *p, u32 size, float t)
{
    const float *k;
    float prev, s;
    int o;

    if (size == 0)
        return 0.0f;
    if (size == 1)
        return *p;
    o = 0;
    prev = 0.0f;
    while (p[o] <= t) {
        prev = p[o];
        o += size;
    }
    k = p + o;
    s = *k - prev;
    s = (t - prev) / s;
    return k[4] + (k[1] * (s * (s * s)) + k[2] * (s * s) + s * k[3]);
}

/* Sets component `comp` of a node (0-2 rotation, 3-5 translation) and marks it changed. */
static inline void ev_node_set(EvNode *n, float v, u32 comp)
{
    n->dirty = 1;
    switch (comp) {
    case 0: n->rot[0] = v; break;
    case 1: n->rot[1] = v; break;
    case 2: n->rot[2] = v; break;
    case 3: n->pos[0] = v; break;
    case 4: n->pos[1] = v; break;
    case 5: n->pos[2] = v; break;
    }
}

/* The track `w` (its component in bits 8-12) at time `t` into node `node`. */
static inline void ev_track_apply(EvNode *nodes, u32 w, u32 node, const float *key, u32 size, float t)
{
    u32 comp = w >> 8 & 0x1F;
    float v = ev_track_value(key, size, t);

    ev_node_set((EvNode *)((u8 *)nodes + node * 0x70), v, comp);
}

/* Whether entry `i` has an actor and a motion (the limit read before the test). */
static inline int ev_actor_on2(u16 i)
{
    int n = EV_ACTORS[g_0045D3E0].count;

    return (int)i < n ? ((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i] != 0 : 0;
}

static inline int ev_motion_on2(u16 i)
{
    return ev_actor_on2(i) ? ((EvMotion *)PS2_PTR(EV_ACTORS[g_0045D3E0].motions))[i].motion != 0 : 0;
}

/* The nodes of actor `a` (its second list when it has it and uses it). */
static inline EvNode *ev_nodes(u8 *a)
{
    if (((EvBits *)(a + 0x20C))->b1) {
        u32 second = *(u32 *)(a + 0x1F4);

        if (second != 0)
            return (EvNode *)PS2_PTR(second);
    }
    return (EvNode *)PS2_PTR(*(u32 *)(a + 0x1F0));
}

/* 0x001DFE70, 0x360 bytes, matching. Event horse `i` (kinds 0x3D-0x3F): its motion's tracks evaluated by
 * hand at its time into its first 6 (kind 0x3E) or 8 nodes (rotation x/y/z, position x/y/z, cubic
 * keys), then those nodes' matrices. */
void func_001DFE70(u16 i)
{
    u32 n;

    if (((u16 *)PS2_PTR(EV_ACTORS[g_0045D3E0].kinds))[i] == 0x3E)
        n = 6;
    else
        n = 8;

    if (ev_motion_on2(i)) {
        u8 *a = (u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i]);
        EvNode *nodes = ev_nodes(a);
        float t = ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].times))[i];
        u32 *m = (u32 *)PS2_PTR(((EvMotion *)PS2_PTR(EV_ACTORS[g_0045D3E0].motions))[i].motion);
        const float *p = (const float *)(m + 3);
        u32 k, j;

        for (k = 0; k < m[1]; k++) {
            u32 w = *(const u32 *)p;
            const float *key;
            u32 size, node, count;
            int beyond;

            size = w >> 13 & 7;
            node = w & 0xFF;
            count = w >> 18 & 0x3FFF;
            key = p + 1;
            beyond = n < node;
            if (!beyond) {
                ev_track_apply(nodes, w, node, key, size, t);
            }
            p = key + size * count;
        }
        nodes = ev_nodes(a);
        *(u32 *)(a + 0x208) = (u32)PS2_ADDR(nodes);
        for (j = 0; j < n; j++, nodes++) {
            if (nodes->dirty != 0) {
                float *matrix = nodes->matrix, *rot = nodes->rot;

                nodes->dirty = 0;
                m4_rot_pos(matrix, rot, nodes->pos);
            }
        }
    }
}

#pragma pop

/* 0x001E01D0, 0x6F0 bytes, matching. Event actor `i` at time `t` past its times: its motion (0x0014D9A0)
 * and, but for kind 0x30, its expression's three parts (0x0014DFC0); posed (0x0014D6C0), its
 * root reset when flagged (0x40), shown (+0x20C bit 4) with its kind's lighting (0x0014D390); then
 * its sub-actors (weapons, flags...: on, flag 2) the same, lit as 3. */
void func_001E01D0(float t, u16 i)
{
    u8 *a = (u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i]);
    u16 k;

    if (ev_motion_on(i)) {
        func_0014D9A0(EV_IN_FRAMES(t + ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].times))[i], EV_FRAMES(&((EvMotion *)PS2_PTR(EV_ACTORS[g_0045D3E0].motions))[i])), a, &((EvMotion *)PS2_PTR(EV_ACTORS[g_0045D3E0].motions))[i]);
    }
    if (ev_expr_on(i) && ((u16 *)PS2_PTR(EV_ACTORS[g_0045D3E0].kinds))[i] != 0x30) {
        float f = t + ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_times))[i];
        u8 **r = (u8 **)&((EvExpr *)PS2_PTR(EV_ACTORS[g_0045D3E0].exprs))[i];
        u32 n;

        n = func_00147BF0(r);
        f = ev_within2(0.0f, (float)(n - 1), f);
        EXPR_PLAY(f, a, (u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_states))[i]), r, 0);
        EXPR_PLAY(f, a, (u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_states))[i]), r, 1);
        EXPR_PLAY(f, a, (u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_states))[i]), r, 2);
    }
    func_0014D6C0(a);
    if (((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].flags))[i] & 0x40) {
        u8 *n = (u8 *)PS2_PTR(*(u32 *)(a + 0x208)) + 10 * 0x70;

        func_00118850(n + 0x20, 0x40);
        *(float *)(n + 0x5C) = 1.0f;
    }
    ((EvBits *)(a + 0x20C))->b4 = 1;
    func_0014D390(a, func_001DBA20(((u16 *)PS2_PTR(EV_ACTORS[g_0045D3E0].kinds))[i]));
    for (k = 0; k < ev_part_count(i); k++) {
        if (ev_part_shown(i, k) && ev_part_model(i, k)) {
            EvPart *q = ev_part_at(i, k);

            if (ev_part_motion(i, k)) {
                EvMotion *m = (EvMotion *)PS2_PTR(q->motion);

                func_0014D9A0(EV_IN_FRAMES(q->time + t, EV_FRAMES(m)), PS2_PTR(q->obj), m);
            }
            func_0014D6C0(PS2_PTR(q->obj));
            func_0014D390(PS2_PTR(q->obj), 3);
        }
    }
}

/* Time `t` one step on, kept where it is at the last of `frames` frames. */
static inline float ev_next(float t, u32 frames, float dt)
{
    t += dt;
    if ((float)(frames - 1) < t)
        t -= dt;
    return t;
}

/* 0x001DBC30, 0x30 bytes, matching. The shake record's strength +0x14 one step on. */
static void func_001DBC30(float f)
{
    u8 *p = g_0045D3F0[g_0045D3E0];

    *(float *)(p + 0x14) = *(float *)(p + 0x18) * f + *(float *)(p + 0x14) + 0.0f;
}

/* 0x001E2360, 0x658 bytes, matching. Advances the event actors' times by `dt` (expressions by dt / 2;
 * each held at its motion's last frame; flagged expressions 0x20 stay at 0) and those of
 * their shown sub-actors, all marked shown (+0x20C bit 4); then 0x001DBC30. */
void func_001E2360(float dt)
{
    u16 i, k;

    for (i = 0; i < EV_ACTORS[g_0045D3E0].count; i++) {
        if (ev_actor_on(i)) {
            if (ev_motion_on(i))
                ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].times))[i] = ev_next(((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].times))[i], *(u32 *)((u8 *)PS2_PTR(((EvMotion *)PS2_PTR(EV_ACTORS[g_0045D3E0].motions))[i].motion) + 8), dt);
            if (ev_expr_on(i)) {
                float v = ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_times))[i];

                v += dt * 0.5f;
                if ((float)((u32)func_00147BF0((u8 **)&((EvExpr *)PS2_PTR(EV_ACTORS[g_0045D3E0].exprs))[i]) - 1) < v)
                    v -= dt * 0.5f;
                ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_times))[i] = v;
                if (((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].flags))[i] & 0x20)
                    ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_times))[i] = 0;
            }
            ((EvBits *)((u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i]) + 0x20C))->b4 = 1;
        }
        for (k = 0; k < ev_part_count(i); k++) {
            if (ev_part_shown(i, k) && ev_part_motion(i, k)) {
                EvPart *q = ev_part_at(i, k);

                q->time = ev_next(q->time, *(u32 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(q->motion)) + 8), dt);
                ((EvBits *)((u8 *)PS2_PTR(q->obj) + 0x20C))->b4 = 1;
            }
        }
    }
    func_001DBC30(dt);
}

/* 0x001E2150, 0x208 bytes, matching. The event actors each frame: those on (flag 2) are posed (horses by
 * 0x001DFE70, the others by 0x001E01D0 at their own time) and, the first time (flag 0x80), lit
 * (kinds below 0x1C: 0x0014D560, 50); then 0x001DC3C0. */
/* Whether entry `i` has an actor (the test kept as a value). */
static inline int ev_on(u32 i)
{
    return (int)i < (int)EVW(0x34) ? *(u32 *)EVA(0, i, 4) != 0 : 0;
}

void func_001E2150(u8 *p)
{
    u16 i;

    for (i = 0; i < (int)EVW(0x34); i++) {
        int ok = ev_on(i);

        ok = ok ? *(u32 *)EVA(0x24, i, 4) & 2 : 0;
        if (ok) {
            if ((u32)(*(u16 *)EVA(0x18, i, 2) - 0x3D) < 3) {
                func_001DFE70(i);
            } else {
                func_001E01D0(0.0f, i);
                if ((*(u32 *)EVA(0x24, i, 4) & 0x80) == 0) {
                    u8 *a;

                    a = (u8 *)PS2_PTR(*(u32 *)EVA(0, i, 4));
                    func_001DBA20(*(u16 *)EVA(0x18, i, 2));
                    if (*(u16 *)EVA(0x18, i, 2) < 0x1C)
                        func_0014D560(a, (char)func_001DBA20(*(u16 *)EVA(0x18, i, 2)), 0x32);
                    *(u32 *)EVA(0x24, i, 4) |= 0x80;
                }
            }
        }
    }
    func_001DC3C0();
}

/* ---- Setting the event scene's actors up ---- */

u32 func_001DCEB0(int k);

float sqrtf(float x);

typedef struct { u8 unknown_00[6], kind, unknown_07[0x25]; } EvOfficer;     /* the officer table */
typedef struct { ps2ptr leader; u32 unknown_04[0x18]; u32 flags; } EvBase;  /* a battle base */
extern ps2ptr g_005BA6A0_t[];
extern u8 g_0073C79B[], g_0073C79D[];
extern u8 g_006A39C8[];                 /* base 0x46 */
extern u32 g_00669F60_f[];
#define OFFICERS_T ((EvOfficer *)PS2_PTR(g_005BA6A0_t[0]))

/* 0x001DCC10, 0x1CC bytes, matching. The officer (model) an event id stands for: 1000 the player's
 * (0x24E / 0x24F), 0x3E9 the army's, 0x3EA 0x252, 900 / 0x3B6-0x3BA the scene's officers
 * (0x0032F420; none: 0); an officer of the event's kind present in base 0x46 keeps itself,
 * else the players' kinds become the player's officer. (The original also returns v0 as it
 * found it when that is 0x1A4-0x1B3 for the other ids; not on the PC.) */
u32 func_001DCC10(u32 id)
{
#ifdef SW2E_PC
    int r = -1;
#else
    int r;                                      /* (used unset for the other ids) */
#endif
    u32 kind;
    EvBase *b;
    int j;

    if ((u16)id == 1000)
        return g_0045D3E0 == 0 ? 0x24E : 0x24F;
    if ((u16)id == 0x3E9)
        return func_0020E230(g_0073C79B[g_0073C79D[0]]);
    if ((u16)id == 0x3EA)
        return 0x252;
    if ((u16)id == 900) {
        r = func_0032F420(0);
        if (r < 0)
            return 0;
        id = (u16)r;
    } else if ((u16)id >= 0x3B6 && (u16)id < 0x3BB) {
        r = func_0032F420((u16)id - 0x3B5);
        if (r < 0)
            return 0;
        id = (u16)r;
    }
    if (r >= 0x1A4 && r < 0x1B4)
        return (u16)r;
    kind = OFFICERS_T[(u16)id].kind;
    for (b = (EvBase *)g_006A39C8, j = 0x46; j < 0x47; j++, b++) {
        u8 *o;

        if ((b->flags & 1) == 0)
            continue;
        o = (u8 *)PS2_PTR(b->leader);
        if (o[0x79] != 0 && (int)kind < 0x1C && kind == ((u8 *)PS2_PTR(*(u32 *)(o + 8)))[6])
            return id;
    }
    if (kind == OFFICERS_T[0x24E].kind)
        return 0x24E;
    if ((g_00669F60_f[0] & 2) != 0 && kind == OFFICERS_T[0x24F].kind)
        return 0x24F;
    return id;
}

extern u32 g_006CDF54[];                /* the model slots' second word (0x150 bytes apart) */

/* Entry `i`'s kind, actor and used sub-actor set. */
static inline void ev_set_kind(u16 i, u16 kind)
{
    ((u16 *)PS2_PTR(EV_ACTORS[g_0045D3E0].kinds))[i] = kind;
}

static inline void ev_set_actor(u16 i, int a)
{
    ((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i] = a;
}

static inline void ev_use_set(u16 i, u8 k)
{
    ((u8 *)PS2_PTR(EV_ACTORS[g_0045D3E0].set))[i] = k;
}

/* 0x001DD350, 0x1EC bytes, matching. Event actor `i` of kind `kind` (none for 0x40; a loaded model slot or
 * a horse 0x3D-0x3F): its kind kept, its actor made (0x001DC490), both its sub-actor sets set up
 * for officer `who` (0x001DD0F0); set 0 shown, set 1 for kind 0x18. */
void func_001DD350(u16 i, u16 kind, u16 who)
{
    u8 k;

    if ((u16)kind == 0x40)
        return;
    if (g_006CDF54[(u16)kind * 0x54] == 0 && (u32)((u16)kind - 0x3D) >= 3)
        return;
    ev_set_kind(i, kind);
    ev_set_actor(i, func_001DC490(i, kind));
    for (k = 0; k < 2; k++) {
        ev_use_set(i, k);
        func_001DD0F0(i, PS2_ADDR(EV_PARTS(i)), who,
                      ((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i], ((u8 *)PS2_PTR(EV_ACTORS[g_0045D3E0].set))[i]);
    }
    ev_use_set(i, 0);
    if ((u16)kind == 0x18)
        ev_use_set(i, 1);
}

#ifdef SW2E_PC                /* the event scene's light record */
extern ps2ptr g_0045D460_a;
#define g_0045D460 ((u8 *)PS2_PTR(g_0045D460_a))
#else
extern u8 *g_0045D460;
#endif
extern u8 g_00730DD0[0x10];               /* the light's direction */
extern float g_00424D00[4];               /* (0, -1, 0, 0) */

/* 0x001E19B0, 0x68 bytes, matching. The event scene's light direction (0x00730DD0): the light's
 * (+0x10 of the light record) minus 0x00424D00, normalized. */
static void func_001E19B0(void)
{
    u8 *l = g_0045D460 + 0x10, *d = g_00730DD0;

    v4_sub(d, l, g_00424D00);
    v4_normal(d, d);
}

/* 0x001E1A20, 0x6E0 bytes, matching. Sets the event's actors up (event record `e` on, at most two actors
 * with linked ones): their count (the placed ones, 4 more per linked one), particle buffers
 * (0x001DC9A0, 0x001DF170 when `full`), each placed actor's model (special ids by 0x001DCC10,
 * else by its kind 0x001DCDE0 / 0x001DCEB0) and expression file when flagged (+0x6C), the
 * free actors taken for the linked ones (4 each), their models; the draw colours and the light
 * direction. */
/* An event record (0x174 bytes, two at 0x00730A20). */
typedef struct {
    u8 unknown_00[0x68];
    u32 links;                                  /* the entries with linked ones */
    u32 has_expr;                               /* (+0x6C) those with an expression */
    ps2ptr exprs[32];                           /* (+0x70) */
    u32 placed;                                 /* (+0xF0) the entries used */
    u16 ids[32];                                /* (+0xF4) */
    u16 officers[32];                           /* (+0x134) */
} EvEvent;
extern EvEvent g_00730A20_ev[2];
#define EV_EVENTS g_00730A20_ev
typedef struct { u16 id[4]; } EvLinks;          /* an entry's linked ones */
typedef struct { u8 r, g, b, a; } EvColour;
extern EvColour g_0045D3EC;                     /* (small data) the shadow colour */

void func_001E1A20(u32 *e, int full)
{
#ifndef SW2E_PC
    void func_001DEFB0(unsigned short, unsigned short);     /* (as the original calls it) */
#endif
    int nl = 0;
    u32 links[2] = {0};
    int n, j, cnt;
    u16 i;
    u16 kind;
    u16 who;
    int id;
    u32 *l;

    if ((*e & 1) == 0)
        return;
    n = func_001D6CB0(((EvEvent *)g_00730A20 + g_0045D3E0)->placed);
    for (i = 0; i < n; i++)
        if (EV_EVENTS[g_0045D3E0].links & (1 << i))
            nl++;
    if (nl > 2)
        return;
    l = links;
    EV_ACTORS[g_0045D3E0].count = n + nl * 4;
    func_001DC9A0();
    if (full)
        func_001DF170();
    for (i = 0; i < EV_ACTORS[g_0045D3E0].count; i++) {
        if ((1 << i) & EV_EVENTS[g_0045D3E0].placed) {
            if ((1 << i) & EV_EVENTS[g_0045D3E0].links)
                *l++ = PS2_ADDR(&((EvLinks *)PS2_PTR(EV_ACTORS[g_0045D3E0].unknown_30))[i]);
            id = EV_EVENTS[g_0045D3E0].ids[i];
            kind = 0x40;
            func_001DEFB0(i, id);
            switch ((u16)id) {
            case 0x384:
            case 0x3B6:
            case 0x3B7:
            case 0x3B8:
            case 0x3B9:
            case 0x3BA:
                who = func_001DCC10(id);
                if (who >= 0x1A4 && who < 0x1B4)
                    kind = *(u16 *)(func_0019FBA0(who - 0x1A4) + 0x18);
                break;
            }
            if (kind == 0x40) {
                kind = func_001DCEB0(func_001DCDE0(EV_EVENTS[g_0045D3E0].ids[i]));
                who = func_001DCC10(EV_EVENTS[g_0045D3E0].officers[i]);
            }
            func_001DD350(i, kind, who);
            if (kind != 0x30 && ((1 << i) & EV_EVENTS[g_0045D3E0].has_expr)) {
                EvExpr *x = &((EvExpr *)PS2_PTR(EV_ACTORS[g_0045D3E0].exprs))[i];

                func_00147BB0((u8 *)x);
                func_00147BD0((u8 *)PS2_PTR(EV_EVENTS[g_0045D3E0].exprs[i]), (u8 **)x);
                ((float *)PS2_PTR(EV_ACTORS[g_0045D3E0].expr_times))[i] = 0;
                ((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].flags))[i] |= 0x20;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        if (links[j] == 0)
            break;
        cnt = 0;
        for (i = 0; i < EV_ACTORS[g_0045D3E0].count; i++) {
            if ((EV_EVENTS[g_0045D3E0].placed & (1 << i)) == 0) {
                ((u16 *)PS2_PTR(links[j]))[cnt] = i;
                cnt++;
                EV_EVENTS[g_0045D3E0].placed |= 1 << i;
                if (cnt >= 4)
                    break;
            }
        }
    }
    for (i = 0; i < EV_ACTORS[g_0045D3E0].count; i++) {
        if ((1 << i) & EV_EVENTS[g_0045D3E0].links) {
            kind = func_001DCEB0(func_001DCDE0(EV_EVENTS[g_0045D3E0].ids[i]));
            who = func_001DCC10(EV_EVENTS[g_0045D3E0].officers[i]);
            for (j = 0; j < 4; j++)
                func_001DD350(((EvLinks *)PS2_PTR(EV_ACTORS[g_0045D3E0].unknown_30))[i].id[j], kind, who);
        }
    }
    g_0045D3EC.r = 0x20;
    g_0045D3EC.a = 0x50;
    g_0045D3EC.g = 0x20;
    g_0045D3EC.b = 0x20;
    func_001E19B0();
}

/* ---- Element sparks on event actors (per player 16 slots of 0x30 bytes: +0x18 the effect,
 * +0x20 its time, +0x24 its id, +0x26 in use, +0x27 its state) ---- */

extern u32 g_0045D3D8[2];                /* (small data) per player: the spark slots (an address) */

#define SPARK(k) ((u8 *)PS2_PTR(g_0045D3D8[g_0045D3E0]) + (k) * 0x30)
/* No slots before an event scene has started (0x001D7760): the original then reads the low
 * PS2 memory at address 0; the PC skips. */
#define NO_SPARKS() (g_0045D3D8[g_0045D3E0] == 0)

/* 0x001E1900, 0x24 bytes, matching. The number of event actors. */
int func_001E1900(void)
{
    return *(int *)((u8 *)&g_00730DE0[g_0045D3E0] + 0x34);
}

/* 0x001D77B0, 0x40 bytes, matching. A free spark slot; 0 for none. */
static u8 *func_001D77B0(void)
{
    int k;
    u8 *p;
    u8 *r;

#ifdef SW2E_PC
    if (NO_SPARKS())
        return 0;
#endif
    p = SPARK(0);
    for (k = 0; k < 0x10; k++, p += 0x30) {
        r = p;
        if (p[0x26] == 0)
            break;
        r = 0;
    }
    return r;
}

/* 0x001D7870, 0x58 bytes, matching. The spark slot in use with id `id`; 0 for none. */
static u8 *func_001D7870(u16 id)
{
    int k;
    u8 *p;
    u8 *r;

#ifdef SW2E_PC
    if (NO_SPARKS())
        return 0;
#endif
    p = SPARK(0);
    for (k = 0; k < 0x10; k++, p += 0x30) {
        r = p;
        if (p[0x26] != 0 && *(u16 *)(p + 0x24) == (u16)id)
            break;
        r = 0;
    }
    return r;
}

extern float g_0045CDA4;                  /* (small data) the far value */
extern u32 g_0045D3D0;                    /* (small data) the camera kept */
extern float g_00730560[];                /* a colour */

/* 0x001D76F0, 0x48 bytes, matching. Back from an event scene: the camera kept (g_0045D3D0) is the current
 * one again, the far value 1000, light entry 0 from the colour at 0x00730560 (0x00218710). */
void func_001D76F0(u8 *c)
{
    g_0045D2C0_SET((u8 *)PS2_PTR(g_0045D3D0));
    g_0045CDA4 = 1000.0f;
    func_00218710(g_00730560[0], g_00730560[1], g_00730560[2], g_00730560[3]);
}

/* 0x001D7760, 0x30 bytes, matching. The player's 16 spark slots from the event heap. */
void func_001D7760(void)
{
    g_0045D3D8[g_0045D3E0] = PS2_ADDR(func_0020EC50(0x300));
}

/* 0x001D7790, 0x1C bytes, matching. Frees spark slot `s`. */
static void func_001D7790(u8 *s)
{
    s[0x26] = 0;
    s[0x27] = 0;
    *(u32 *)(s + 0x14) = 0;
    *(u32 *)(s + 0x18) = 0;
    *(u32 *)(s + 0x1C) = 0;
    *(u32 *)(s + 0x20) = 0;
}

/* 0x001D77F0, 0x7C bytes, matching. A spark slot for a new effect: a free one, else the first slot in
 * use in state 3, freed and reused; 0 for none. */
static u8 *func_001D77F0(void)
{
    u8 *s;
    u8 *r;
    int k;

    r = func_001D77B0();
    if (r == 0) {
#ifdef SW2E_PC
        if (NO_SPARKS())   /* (no slots: the original reads low PS2 memory; the PC stops) */
            return 0;
#endif
        s = SPARK(0);
        for (k = 0; k < 0x10; k++, s += 0x30) {
            r = s;
            if (s[0x26] != 0 && s[0x27] == 3) {
                func_001D7790(s);
                break;
            }
            r = 0;
        }
    }
    return r;
}

/* 0x001D78D0, 0x4C bytes, matching. The spark slot with id `k` (an existing one, else a new one):
 * id +0x24, in use +0x26, time +0x20 = 10000. */
u8 *func_001D78D0(u16 k)
{
    u8 *s = func_001D7870(k);

    if (s == 0)
        s = func_001D77F0();
    if (s != 0) {
        *(u16 *)(s + 0x24) = k;
        s[0x26] = 1;
        *(float *)(s + 0x20) = 10000.0f;
    }
    return s;
}

/* An event command's next argument into `out` (as event_cmds.c's ARG). */
#define EV_ARG(p, out) do {                                                 u8 *t_ = PS2_LOADP(u8 *, (p) + 0x10), *s_;                              PS2_STOREP(u8 *, (p) + 0x10, t_ + 1);                                   s_ = PS2_LOADP(u8 *, (p) + 0x14);                                       PS2_STOREP(u8 *, (p) + 0x14, s_ + 1);                                   *(u32 *)((p) + 0xC) = func_001D6BD0((unsigned int *)((out)), (unsigned int *)PS2_PTR(*(u32 *)((p) + 0xC)), *t_, *s_); } while (0)
#define EV_FL38(o) (*(u32 *)((o) + 0x38))

/* 0x001D83D0, 0xB4 bytes, matching. Drops event object `a`'s models. */
void func_001D83D0(u8 *p)
{
    u16 a;
    u8 *o, *m;

    EV_ARG(p, &a);
    o = func_001D7870(a);
    if (o == 0)
        return;
    m = PS2_LOADP(u8 *, (o + 0x14));
    if (m != 0) {
        EV_FL38(m) |= 8;
        PS2_STOREP(u8 *, (o + 0x14), 0);
    }
    m = PS2_LOADP(u8 *, (o + 0x18));
    if (m != 0) {
        EV_FL38(m) |= 8;
        PS2_STOREP(u8 *, (o + 0x18), 0);
    }
    m = PS2_LOADP(u8 *, (o + 0x1C));
    if (m != 0) {
        EV_FL38(m) |= 8;
        PS2_STOREP(u8 *, (o + 0x1C), 0);
    }
}

/* 0x001D7920, 0xA4 bytes, matching. Frees the spark slots in use with no effect left or whose time is
 * over. */
void func_001D7920(void)
{
    int k;

#ifdef SW2E_PC
    if (NO_SPARKS())
        return;
#endif
    for (k = 0; k < 0x10; k++) {
        u8 *s = SPARK(k);

        if (s[0x26] == 0)
            continue;
        if (*(u32 *)(s + 0x14) == 0 && *(u32 *)(s + 0x18) == 0 && *(u32 *)(s + 0x1C) == 0)
            func_001D7790(s);
        else if (*(float *)(s + 0x20) <= 0.0f)
            func_001D7790(s);
    }
}

/* Actor `a`'s position: its matrix +0x1A0 on the origin, divided by w. */
#define actor_point(pos, a)                             \
    do {                                                \
        (pos)[0] = 0.0f;                                \
        (pos)[1] = 0.0f;                                \
        (pos)[2] = 0.0f;                                \
        (pos)[3] = 1.0f;                                \
        m4_apply(pos, (a) + 0x1A0, pos);                \
        v4_scale(pos, pos, 1.0f / (pos)[3]);            \
    } while (0)
#define WEATHER (*(int *)(g_00669D60 + 0x244))

extern struct { float pos[4], speed[4], change[4]; } g_007309F0;             /* the shared spark point, its velocity, its change */

extern float g_00730A00[4];                /* its velocity alone */

#define F32(o, off) (*(float *)((u8 *)(o) + (off)))

/* 0x001D79D0, 0x110 bytes, matching. The sparks each frame (`dt`): state 1 moves the shared spark point
 * (0x007309F0, by its velocity 0x00730A00, itself by 0x00730A10), state 2 follows its effect's
 * position (+0x30, at the event object `e`'s height +0x34 - 1); times (+0x20) run down. */
void func_001D79D0(float dt, u8 *e)
{
    float v[4];
    int k;

#ifdef SW2E_PC
    if (NO_SPARKS())
        return;
#endif
    for (k = 0; k < 0x10; k++) {
        u8 *s = SPARK(k);

        if (s[0x26] != 0) {
            if (s[0x27] == 1) {
                float *p = (float *)&g_007309F0;
                float *w = v;

                v4_scale(w, g_00730A00, dt);
                v4_add(p, p, w);
                v4_scale(w, p + 8, dt);
                v4_add(p + 4, p + 4, w);
            } else if (s[0x27] == 2) {
                v4_copy(s, (u8 *)PS2_PTR(*(u32 *)(s + 0x10)) + 0x30);
                *(float *)(s + 4) = *(float *)(e + 0x34) - 1.0f;
            }
            *(float *)(s + 0x20) -= dt;
        }
    }
}

/* 0x001D7AE0, 0xE4 bytes, matching. Maybe starts a spark of colour `c` (0xB, 0xD, 0xC) and kind `k` on
 * event actor `i` (`a`): always when `now`, else at a 1 in 100 chance, unless one with its id
 * (i + 10 c + 1000) runs: 0x00253E40 into a free slot (time 72). */
void func_001D7AE0(int i, u8 *a, u8 k, u8 c, int now)
{
    u16 id = (u16)((i & 0xFFFF) + (c * 10 + 1000));
    u8 *s;

    *(int *)PS2_PTR(0x70000D60) = 0xB;
    (*(u32 *)PS2_PTR(0x7000015C)) = (*(u32 *)PS2_PTR(0x7000015C)) * 0x41C64E6D + 0x3039;
    if (((*(u32 *)PS2_PTR(0x7000015C)) >> 0x10 & 0xFFFF) % 100 != 0 && now == 0)
        return;
    if (func_001D7870(id) != 0)
        return;
    s = func_001D77B0();
    if (s == 0)
        return;
    *(u32 *)(s + 0x18) = PS2_ADDR(func_00253E40(a, k, c));
    s[0x26] = 1;
    *(u16 *)(s + 0x24) = id;
    s[0x27] = 3;
    *(float *)(s + 0x20) = 72.0f;
}

/* 0x001D7BD0, 0x1B8 bytes, matching. The event actors' sparks in the rain (weather 2-3, outside area
 * bit 8 at the actor's root): three colours each, at once for an actor at time 0; in weather 4-5
 * only the effect layer is set. */
void func_001D7BD0(void)
{
    int i;

    for (i = 0; i < func_001E1900(); i = (u16)(i + 1)) {
        u8 *a = (u8 *)PS2_PTR(func_001E1860(i));

        if (a != 0) {
            float p[4];
            int now;

            actor_point(p, a);
            now = (int)func_001E1970(i);
            if ((u32)(WEATHER - 2) < 2 && func_00190610(p, 0x100) == 0) {
                now = !now;
                func_001D7AE0(i, a, func_001E1930(i), 0xB, now);
                func_001D7AE0(i, a, func_001E1930(i), 0xD, now);
                func_001D7AE0(i, a, func_001E1930(i), 0xC, now);
            } else if ((u32)(WEATHER - 4) < 2) {
                *(int *)PS2_PTR(0x70000D60) = 0xB;
            }
        }
    }
}

/* 0x001DBC00, 0x30 bytes, matching. */
void func_001DBC00(void)
{
    func_00118850(g_0045D3F0[g_0045D3E0], 0x30);
}

/* 0x001DBC60, 0x3C bytes, matching. A free effect pair. */
u8 *func_001DBC60(void)
{
    u8 *p = g_00730DA0[0];
    int k;

    for (k = 0; k < 3; k++, p += 0x10) {
        if (p[0xE] == 0)
            return p;
    }
    return 0;
}

/* 0x001DBCA0, 0x4C bytes, matching. The effect pair with id `v`. */
u8 *func_001DBCA0(u16 v)
{
    u8 *p;
    int k;

    for (k = 0, p = g_00730DA0[0]; k < 3; k++, p += 0x10) {
        if (p[0xE] != 0 && *(u16 *)(p + 0xC) == v)
            return p;
    }
    return 0;
}

/* 0x001DBCF0, 0x54 bytes, matching. */
void func_001DBCF0(void)
{
    u8 *p;

    *(int *)(g_00730DA0[0] + 8) = 0;
    *(short *)(g_00730DA0[0] + 0xC) = 0;
    g_00730DA0[0][0xE] = 0;
    g_00730DA0[0][0xF] = 0;
    p = g_00730DA0[1];
    *(int *)(p + 8) = 0;
    *(short *)(p + 0xC) = 0;
    p[0xE] = 0;
    p[0xF] = 0;
    p = g_00730DA0[2];
    *(int *)(p + 8) = 0;
    *(short *)(p + 0xC) = 0;
    p[0xE] = 0;
    p[0xF] = 0;
}

/* 0x001DC430, 0x5C bytes, matching. */
void func_001DC430(void)
{
    int k;

    for (k = 0; k < 3; k++) {
        if (g_00730DA0[k][0xE] != 0) {
            func_002E9B70(PS2_LOADP(u8 *, g_00730DA0[k]));
            func_002E9B70(PS2_LOADP(u8 *, (g_00730DA0[k] + 4)));
        }
    }
}

/* 0x001DCEB0, 0x58 bytes, matching. The current speaker's look kind (0x40 for the narrator). */
u32 func_001DCEB0(int k)
{
    u32 v = func_0020E230(k) & 0xFFFF;

    if (v == 0x252)
        return 0x40;
    return ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0)))[v * 0x2C + 6];
}

/* 0x001DF110, 0x58 bytes, matching. */
int func_001DF110(u32 k, int j)
{
    int i = k & 0xFFFF;

    if (i >= 0x20)
        return 0;
    if (g_00730E50[i] >= 10)
        return 0;
    return g_00730E50[i + j];
}

extern u8 *g_0045D3F8[2];                /* (small data) the players' item model lists */

/* 0x001E2100, 0x50 bytes, matching. Starts the player's event scene parts: the item slots (0x60 bytes,
 * g_0045D3F8) and shake records (0x30, g_0045D3F0) from the event heap, then the effect pairs
 * (0x001DC330). */
void func_001E2100(void)
{
    g_0045D3F8[g_0045D3E0] = func_0020EC50(0x60);
    g_0045D3F0[g_0045D3E0] = func_0020EC50(0x30);
    func_001DC330();
}

/* ---- The event scene's camera (the player's camera +0x1C0 eye, +0x1D0 target, +0x220 roll,
 * +0x224 field of view) ---- */

/* 0x001D6CE0, 0x100 bytes, matching. Moves the camera's eye and target into event `e`'s frame (turned by
 * its angle +0x2C, moved to its origin +0x30). */
static void func_001D6CE0(u32 *e)
{
    float m[16];
    u8 *cam, *eye, *at;

    m4_unit(m);
    m4_turn_y(m, m, ((float *)e)[0xB]);
    cam = g_00730570[g_0045D3E0];
    eye = cam + 0x1C0;
    m4_apply(eye, m, eye);
    at = cam + 0x1D0;
    m4_apply(at, m, at);
    v4_add(eye, eye, e + 0xC);
    v4_add(at, at, e + 0xC);
}

/* 0x001D7470, 0x160 bytes, matching. The event camera at time +0x44 (+= dt): from its motion file (+0x1C,
 * while it lasts: 0x001479D0) eye, target, roll and field of view (scaled 224/160 unless flag
 * 4), in the event's frame (0x001D6CE0); unless flag 0x20 the camera point follows the eye. */
void func_001D7470(float dt, u32 *e)
{
    u8 *p = (u8 *)e, *cam = g_00730570[g_0045D3E0], *f;

    *(float *)(p + 0x44) += dt;
    f = PS2_LOADP(u8 *, p + 0x1C);
    if (f != 0) {
        ps2ptr ms[8];
        float out[8];

        ms[0] = PS2_ADDR(f + 4);
        if (*(float *)(p + 0x44) < (float)(*(int *)(f + 0xC) - 1)) {
            func_001479D0(*(float *)(p + 0x44), ms, out);
            F32(cam, 0x1C0) = out[0];
            F32(cam, 0x1C4) = out[1];
            F32(cam, 0x1C8) = out[2];
            F32(cam, 0x1CC) = 1.0f;
            F32(cam, 0x1D0) = out[3];
            F32(cam, 0x1D4) = out[4];
            F32(cam, 0x1D8) = out[5];
            F32(cam, 0x1DC) = 1.0f;
            if ((*(u32 *)p & 4) == 0)
                *(float *)(cam + 0x224) = 224.0f * out[6] / 160.0f;
            else
                *(float *)(cam + 0x224) = out[6];
            *(float *)(cam + 0x220) = out[7];
            func_001D6CE0(e);
        }
    }
    if ((*(u32 *)p & 0x20) == 0) {
        cam = g_00730570[g_0045D3E0];
        v4_copy(func_001D7740(g_0045D3E0), cam + 0x1C0);
    }
}

/* ---- The event scene's actors drawn (0x001DD540, 0x001E08C0-0x001E2FFC, parts) ---- */

void func_00143268(void *m, void *a, void *b, void *c);           /* sceVu0NormalLightMatrix? */
void func_00143328(void *m, void *a, void *b, void *c, void *d);  /* sceVu0LightColorMatrix? */
u8 *func_0014F810(u8 *m, u8 k);

#ifdef SW2E_PC
extern ps2ptr g_0045D300_a;                   /* the model slots' records (0xA0 each) */
#define g_0045D300 ((u8 *)PS2_PTR(g_0045D300_a))
#else
extern u8 *g_0045D300;
#endif



/* A ground probe (0x001F2BF0): the ground under `pos`. */
typedef struct {
    SW2E_PFIELD(float *) pos;
    u32 pad[3];
    float ground;            /* +0x10 the ground height */
    u32 pad2[2];
    u8 area;                 /* +0x1C */
    u8 light;                /* +0x1D the stage light there */
    u8 pad3[0x12];
    float normal[4];         /* +0x30 the ground's normal */
} EvProbe;

/* 0x001DD540, 0x2EC bytes, matching. Sets model `m`'s lighting matrices for the frame (+0x40 normal
 * light matrix, +0x80 colour matrix, in the player's 0xD0 slot): the event light 0x00730DD0
 * (colour: stage light `light` kind 5), straight up (black), and the player's point light
 * (g_0045D3F0: +0 its position, +0x10 its colour 0x00279FF0, +0x14 / +0x1C its strength now /
 * at most, +0x20 its reach, +0x24 its scale) from `pos` when given and lit: its strength by the
 * distance, its colour at most 255; the ambient stage light `light` kind 4. */
void func_001DD540(u8 *m, float *pos, u8 light)
{
    float d2[4], d1[4], d0[4], c2[4], c1[4], c0[4], amb[4];
    float *src;
    u8 *l = g_0045D3F0[g_0045D3E0];

    v4_copy(d0, g_00730DD0);
    src = (float *)PS2_PTR(func_002184D0(5, light));
    v4_copy(c0, src);
    d1[0] = 0.0f;
    d1[1] = 1.0f;
    d1[2] = 0.0f;
    d1[3] = 0.0f;
    c1[0] = 0.0f;
    c1[1] = 0.0f;
    c1[2] = 0.0f;
    c1[3] = 1.0f;
    if (pos != 0 && *(float *)(l + 0x14) < *(float *)(l + 0x1C)) {
        float len, f, s;

        v4_sub(d2, pos, l);
        len = v_dist(d2, PS2_PTR(0x700000C0));
        v4_normal(d2, d2);
        f = 1.0f - len / SW2E_NZ(*(float *)(l + 0x20));
        f = 0.0f > f ? 0.0f : f;
        f *= (*(float *)(l + 0x1C) - *(float *)(l + 0x14)) / SW2E_NZ(*(float *)(l + 0x1C));
        s = f * *(float *)(l + 0x24);
        v4_scale(c2, func_00279FF0(*(int *)(l + 0x10)), s);
        c2[0] = c2[0] > 255.0f ? 255.0f : c2[0];
        c2[1] = c2[1] > 255.0f ? 255.0f : c2[1];
        c2[2] = c2[2] > 255.0f ? 255.0f : c2[2];
    } else {
        d2[0] = 0.0f;
        d2[1] = 1.0f;
        d2[2] = 0.0f;
        d2[3] = 0.0f;
        c2[0] = 0.0f;
        c2[1] = 0.0f;
        c2[2] = 0.0f;
        c2[3] = 1.0f;
    }
    src = (float *)PS2_PTR(func_002184D0(4, light));
    v4_copy(amb, src);
    m += *(u32 *)PS2_PTR(0x70000150) * 0xD0;
    func_00143268(m + 0x40, d0, d1, d2);
    func_00143328(m + 0x80, c0, c1, c2, amb);
}

#define EV_PKT PS2_GETP(u32 *, 0x70000158)              /* (scratchpad) the packet pointer */
#define EV_PKT_SET(v) PS2_SETP(0x70000158, v)

/* Packet pieces: a DMA tag (8 bytes), a word, a 64-bit pair. */
static inline void pkt_tag(u32 v)
{
    u32 *w = EV_PKT;

    w[0] = v;
    w[1] = 0;
    EV_PKT_SET(w + 2);
}

#ifdef SW2E_PC
#define pkt_word(v) do { u32 *w_ = EV_PKT; EV_PKT_SET(w_ + 1); *w_ = (v); } while (0)
#else
#define pkt_word(v) (*(*(u32 **)0x70000158)++ = (v))
#endif

static inline void pkt_pair(unsigned long long lo, unsigned long long hi)
{
    unsigned long long *d = (unsigned long long *)EV_PKT;

    d[0] = lo;
    d[1] = hi;
    EV_PKT_SET(d + 2);
}

/* Alpha blending `alpha` with the alpha and depth tests `test` (3 GIF pairs). */
#define PKT_ALPHA(alpha, test) do {                      \
        pkt_tag(0x10000003);                             \
        pkt_word(0x13000000);                            \
        pkt_word(0x51000003);                            \
        pkt_pair(0x1000000000008002ULL, 0xE);            \
        pkt_pair(0x8000000000ULL | (alpha), 0x42);       \
        pkt_pair(test, 0x47);                            \
    } while (0)

/* 0x001E08C0, 0x280 bytes, matching. The GS set-up before the event actors: alpha blending 0x4A with
 * the alpha test, a black sprite of alpha 0x80 over the screen's alpha only (frame alpha
 * reset for the shadows), then alpha blending 0x44 and the depth test. */
void func_001E08C0(void)
{
    PKT_ALPHA(0x4A, 0x31801);
    pkt_tag(0x10000004);
    pkt_word(0x13000000);
    pkt_word(0x51000004);
    pkt_pair(0x3027400000008001ULL, 0x441);
    pkt_word(0);
    pkt_word(0);
    pkt_word(0);
    pkt_word(0x80);
    pkt_word(0x7000);
    pkt_word(0x7900);
    pkt_word(0);
    pkt_word(0);
    pkt_word(0x9000);
    pkt_word(0x8700);
    pkt_word(0);
    pkt_word(0);
    PKT_ALPHA(0x44, 0x5000D);
}

/* 0x001E0B40, 0x318 bytes, matching. Puts entry `i`'s drawn sub-actors in the frame at alpha `alpha`
 * (models 0x0014F0E0, others +0x164 then 0x0014F970); a kind 5 entry of the first set also
 * gets its nodes 0x15 / 0x14 matrices given to 0x001706A0. */
void func_001E0B40(int entry, int alpha)
{
    u16 i = entry;
    u16 k;

    for (k = 0; k < ev_part_count(i); k++) {
        if (ev_part_shown(i, k)) {
            EvPart *q = ev_part_at(i, k);
            u8 *a, *n;

            if (ev_part_model(i, k)) {
                func_0014F0E0((u8 *)PS2_PTR(q->obj), alpha);
            } else {
                u8 *o = (u8 *)PS2_PTR(q->obj);

                o[0x164] = alpha;
                func_0014F970(o);
            }
            a = (u8 *)PS2_PTR(((u32 *)PS2_PTR(EV_ACTORS[g_0045D3E0].actors))[i]);
            if (((u16 *)PS2_PTR(EV_ACTORS[g_0045D3E0].kinds))[i] == 5 && ((u8 *)PS2_PTR(EV_ACTORS[g_0045D3E0].set))[i] == 0) {
                n = (u8 *)func_0014F810(a, 0x15);
                func_001706A0(0, (float *)n, (float *)func_0014F810(a, 0x14));
            }
        }
    }
}

/* 0x001E0E60, 0x270 bytes, matching. Lights entry `i`'s drawn model sub-actors (0x001DD540, no point
 * light) with stage light `light`. */
void func_001E0E60(int entry, u8 light)
{
    u16 i = entry;
    u16 k;

    for (k = 0; k < ev_part_count(i); k++) {
        if (ev_part_shown(i, k)) {
            EvPart *q = ev_part_at(i, k);

            if (ev_part_model(i, k))
                func_001DD540((u8 *)PS2_PTR(q->obj), 0, light);
        }
    }
}

/* 0x001E10D0, 0x2AC bytes, matching. The shadows of entry `i`'s drawn sub-actors: models as their actor
 * (0x0014F4B0, the same light, ground and colour), others 0x0014FA50. */
void func_001E10D0(int entry, const float *light, const float *normal, const float *point,
                   const u8 *colour)
{
    u16 i = entry;
    u16 k;

    for (k = 0; k < ev_part_count(i); k++) {
        if (ev_part_shown(i, k)) {
            EvPart *q = &((EvPart *)PS2_PTR(EV_PARTS(i)->parts))[k];

            if (ev_part_model(i, k))
                func_0014F4B0((u8 *)PS2_PTR(q->obj), light, normal, point, colour);
            else
                func_0014FA50((u8 *)PS2_PTR(q->obj));
        }
    }
}

/* 0x001E1530, 0x144 bytes, matching. Lights the 4 riders of entry `i` (+0x30: 4 entries each) by the
 * ground under them (0x001DD540, their sub-actors 0x001E0E60). */
void func_001E1530(int i)
{
    u8 *a;
    int j;
    int k;

    for (k = 0; k < 4; k++) {
        EvActors *l = &EV_ACTORS[g_0045D3E0];
        float pos[4];
        EvProbe q;

        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        j = ((u16 (*)[4])PS2_PTR(l->unknown_30))[(u16)i][k];
        a = (u8 *)PS2_PTR(((u32 *)PS2_PTR(l->actors))[j]);
        m4_apply(pos, a + 0x1A0, pos);
        v4_scale(pos, pos, 1.0f / pos[3]);
        SW2E_PSET(q.pos, pos);
        func_001F2BF0((u8 *)&q);
        pos[1] = q.ground - 1.0f;
        func_001DD540(a, pos, q.light);
        func_001E0E60(j, q.light);
    }
}

/* The player's actor lists. */
static inline EvActors *ev_list(void)
{
    return &g_00730DE0[g_0045D3E0];
}

/* Whether entry `i` has an actor (from those). */
static inline int ev_listed(u16 i)
{
    return (int)i < ev_list()->count ? ((u32 *)PS2_PTR(ev_list()->actors))[i] != 0 : 0;
}

/* Whether entry `i`'s actor is there and shown; whether it is an event horse (kinds 0x3D-0x3F);
 * whether it is there and of kind `kind`. */
static inline u32 ev_shown(u16 i)
{
    return ev_listed(i) ? ((u32 *)PS2_PTR(ev_list()->flags))[i] & 2 : 0;
}
static inline int ev_is_horse(u16 i)
{
    return (u32)((u16 *)PS2_PTR(ev_list()->kinds))[i] - 0x3D <= 2;
}
static inline int ev_is_kind(u16 i, int kind)
{
    return ev_listed(i) ? ((u16 *)PS2_PTR(ev_list()->kinds))[i] == kind : 0;
}

/* A kind's model (+0x10 of its set-up record). */
typedef struct { u8 _0[10]; u16 frames; } KindModel;

extern float g_00574D90[4];                     /* the shadows' colour (w: alpha) */

/* 0x001E29C0, 0x64C bytes, matching. Draws the event scene's actors (`k` the view, for their motion
 * frames 0x001DF110): the GS set-up (0x001E08C0), the shadow colour (0x00574D90, alpha 255) to
 * VU1, the shadow pass (0x0014FCB0 .. 0x0014FF60): each shown actor (flags +0x24 bit 1, not a
 * horse 0x3D-0x3F) lit by the ground under it, its riders (bit 4), and unless bits 2 / 3 its
 * shadow and its sub-actors'; then each one drawn: its kind's drawing set (+0x99 of the kind's
 * 0xA0 record), at its frame (at most the kind's model frames - 1; 0x001F0570 by its motion
 * when the view has none): event horses 0x3C by 0x001E1380, others 0x001E1480 at alpha 0x80
 * (riders 0x001E1680 in set 0), each closed by a flush. */
void func_001E29C0(u32 *e, int k)
{
    int i;

    func_001E08C0();
    pkt_tag(0x10000001);
    pkt_word(0);
    pkt_word(0x6C010001);
    g_00574D90[3] = 255.0f;
    v4_ftoi4(EV_PKT, g_00574D90);
    EV_PKT_SET(EV_PKT + 4);
    func_0014FCB0(g_00730570[g_0045D3E0]);
    func_0014FEB0();
    func_001501C0();
    for (i = 0; i < ev_list()->count; i = (u16)(i + 1)) {
        EvProbe q;
        float pos[4];
        u8 *a;
        u32 f;

        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        if (!ev_shown(i) || ev_is_horse(i))
            continue;
        a = (u8 *)PS2_PTR(((u32 *)PS2_PTR(ev_list()->actors))[(u16)i]);
        m4_apply(pos, a + 0x1A0, pos);
        v4_scale(pos, pos, 1.0f / SW2E_NZ(pos[3]));
        SW2E_PSET(q.pos, pos);
        func_001F2BF0((u8 *)&q);
        pos[1] = q.ground - 1.0f;
        func_001DD540(a, pos, q.light);
        func_001E0E60(i, q.light);
        if (((u32 *)PS2_PTR(ev_list()->flags))[(u16)i] & 0x10)
            func_001E1530(i);
        f = ((u32 *)PS2_PTR(ev_list()->flags))[(u16)i];
        if ((f & 4) == 0 && (f & 8) == 0) {
            func_0014F4B0(a, (float *)g_00730DD0, q.normal, pos, (u8 *)&g_0045D3EC);
            func_001E10D0(i, (float *)g_00730DD0, q.normal, pos, (u8 *)&g_0045D3EC);
        }
    }
    func_0014FF60(g_00730570[g_0045D3E0]);
    for (i = 0; i < ev_list()->count; i = (u16)(i + 1)) {
        KindModel *m;
        int n;
        u32 a;

        if (!ev_shown(i) || ev_is_horse(i))
            continue;
        func_001500E0(g_0045D300[((u16 *)PS2_PTR(ev_list()->kinds))[(u16)i] * 0xA0 + 0x99]);
        m = (KindModel *)(g_006CDF50[((u16 *)PS2_PTR(ev_list()->kinds))[(u16)i]] + 0x10);
        n = func_001DF110(i, k);
        if (n == -1)
            n = func_001F0570(((u16 *)PS2_PTR(ev_list()->unknown_20))[(u16)i]);
        n = n < m->frames - 1 ? n : m->frames - 1;
        a = ((u32 *)PS2_PTR(ev_list()->actors))[(u16)i];
        if (ev_is_kind(i, 0x3C)) {
            func_001E1380(i);
        } else {
            func_001E1480(i, a, n, 0x80);
            if (((u32 *)PS2_PTR(ev_list()->flags))[(u16)i] & 0x10) {
                func_001500E0(0);
                func_001E1680(i, n);
                func_001500E0(100);
            }
        }
        pkt_tag(0x10000000);
        pkt_word(0x13000000);
        pkt_word(0);
    }
    func_001DC430();
}
