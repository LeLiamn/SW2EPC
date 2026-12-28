/*
 * event_cmds.c - event scene commands between 0x001D8170 and 0x001D9C7C. A command reads its
 * arguments from the event reader `p` (+4 the file, +0xC the cursor, +0x10 the argument types,
 * +0x14 their sizes) through func_001D6BD0. Also the event scene's frame and its letterbox.
 * Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0032F420   /* the original callers here see it this way */
int func_0032F420(unsigned short);
#endif
#define SW2E_FILE_EVENT_CMDS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001B8800
#endif
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern int g_0045D3E0;                   /* (small data) the player */
extern int g_0045D470;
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
extern u8 g_00730730[];
extern int g_0073C790[];
extern u8 g_0073C7A4[];
extern float g_00730560[];               /* a colour (three floats) */
extern u8 g_0073C79D[];
extern u8 g_0073C460[];
extern u8 *g_0073C7B0[0x34F];            /* the event file cache */
extern u8 *g_0072C870[];                 /* the loaded model files */
extern u16 g_0040C940[];                 /* event model -> model file */
extern u32 g_0040C9F0[];                 /* event model flags */
extern int g_0040CAA0[0x22];
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0;
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif

#define SP_LIST (*(int *)PS2_PTR(0x70000D60))
#define SP_PKT PS2_GETP(u32 *, 0x70000158)
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)
#define FL38(o) (*(u32 *)((o) + 0x38))

/* Reads the command's next argument into `out`. */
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

/* The same, added to `f` (a variable). */
#define ADD_PLAYER_FLAGS(f) do {                                        \
        if (g_0045D3E0 == 0)                                            \
            (f) |= 0x40;                                                \
        else if (g_0045D3E0 == 1)                                       \
            (f) |= 0x80;                                                \
    } while (0)

/* The player's draw flags for event models. */
#define PLAYER_FLAGS(f) (g_0045D3E0 == 0 ? (f) | 0x40 : g_0045D3E0 == 1 ? (f) | 0x80 : (f))

u8 *func_001D78D0(u16 k);
u8 *func_0014F810(u8 *m, u8 k);
void func_001E2100(void);
void func_001E1A20(u32 *e, int x);
void func_001D7470(float dt, u32 *e);
void func_001DADC0(u8 *e);
void func_0022E5D0(void);
void func_001E29C0(u32 *e, int k);
void func_001DB6B0(u32 *e);
void func_0022ECD0(int k);

/* 0x001D8170, 0x25C bytes, matching. Attaches model `b` to part `d` of event actor `a` (or to the actor
 * itself), as event object `e`. */
void func_001D8170(u8 *p)
{
    u16 a, b, c, d, e;
    u16 f;
    u8 *o, *m;

    ARG(p, &a);
    ARG(p, &b);
    ARG(p, &c);
    ARG(p, &d);
    ARG(p, &e);
    ARG(p, &f);
    o = func_001D78D0(e);
    m = (u8 *)PS2_PTR(func_001E17E0(a));
    if (m == 0 || o == 0)
        return;
    {
        u8 *part = func_0014F810(m, (u8)d);

        SP_LIST = 0xB;
        if (f != 0) {
            u32 fl = g_0040C9F0[c];

            ADD_PLAYER_FLAGS(fl);
            PS2_STOREP(u8 *, (o + 0x18), (u8 *)PS2_PTR(func_001C8810(g_0040C940[b], PS2_ADDR(m), d, fl)));
        } else {
            u32 fl = g_0040C9F0[c];

            ADD_PLAYER_FLAGS(fl);
            PS2_STOREP(u8 *, (o + 0x14), func_001C7DB0(g_0040C940[b], (float *)part, fl));
        }
    }
}

/* 0x001D8490, 0xF4 bytes, matching. Registers a model embedded in event file 0xB6. */
void func_001D8490(u8 *p)
{
    u16 a;
    int b;

    if ((*g_0073C790) != 0xB6)
        return;
    ARG(p, &a);
    ARG(p, &b);
    a = g_0040C940[a];
    if (g_0072C870[a] == 0) {
        u8 *m = PS2_LOADP(u8 *, (p + 4)) + b + 4;

        if (a < 0x18B)
            g_0072C870[a] = m;
        func_001C8CF0(a);
    }
}

/* 0x001D8940, 0x80 bytes, matching. Draws `n` frames at once. */
void func_001D8940(u8 *p)
{
    u16 n;
    u16 k;

    ARG(p, &n);
    for (k = 0; k < n; k++)
        func_001C8A00();
}

/* 0x001D89C0, 0x288 bytes, matching. Places event object `e` at part `d` of actor `a` with model `b`. */
void func_001D89C0(u8 *p)
{
    u16 a, b, c, d, e;
    u16 f;
    u8 *o, *m, *part;

    ARG(p, &a);
    ARG(p, &b);
    ARG(p, &c);
    ARG(p, &d);
    ARG(p, &e);
    ARG(p, &f);
    o = func_001D78D0(e);
    m = (u8 *)PS2_PTR(func_001E17E0(a));
    if (m == 0 || o == 0)
        return;
    part = func_0014F810(m, (u8)d);
    PS2_STOREP(u8 *, o + 0x10, part);
    v4_copy(o, part + 0x30);
    *(float *)(o + 4) = *(float *)(p + 0x34) - 1.0f;
    SP_LIST = 0xB;
    if (f != 0) {
        u32 fl = g_0040C9F0[c];

        ADD_PLAYER_FLAGS(fl);
        PS2_STOREP(u8 *, o + 0x1C, func_001C8340(g_0040C940[b], o, 0, fl));
        o[0x27] = 2;
    } else {
        u32 fl = g_0040C9F0[c];

        ADD_PLAYER_FLAGS(fl);
        PS2_STOREP(u8 *, o + 0x14, func_001C7F30(g_0040C940[b], (float *)o, 0, fl));
    }
}

/* 0x001D8C50, 0x15C bytes, matching. A model seen through the player's own camera. */
void func_001D8C50(u8 *p)
{
    u16 a, b, c;
    u8 *o;
    u32 f;

    ARG(p, &a);
    ARG(p, &b);
    ARG(p, &c);
    o = func_001D78D0(c);
    f = g_0040C9F0[b] | 0x80024;
    SP_LIST = 0xC;
    if (o != 0) {
        int pl = g_0045D3E0;
        u8 *cam = g_00730570[pl];

        if (pl == 0)
            f |= 0x40;
        else if (pl == 1)
            f |= 0x80;
        PS2_STOREP(u8 *, (o + 0x1C), func_001C8340(g_0040C940[a], cam + 0x1C0, 0, f));
    }
    SP_LIST = 0xB;
}

/* 0x001D8DD0, 0x5C bytes, matching. */
void func_001D8DD0(u8 *p)
{
    u16 v;

    ARG(p, &v);
    g_0073C7A4[0] = v;
}

#ifndef SW2E_PC
/* A DMA tag (`tag`, `addr`) then the VIF codes 0x13000000 and `vif`, one word at a time through
 * the scratchpad cursor (inlined). */
static inline void ev_tag(u32 tag, u32 addr, u32 vif)
{
    u32 **c = (u32 **)0x70000158;
    u32 *d = *c;

    d[0] = tag;
    d[1] = addr;
    *c = d + 2;
    *(*c)++ = 0x13000000;
    *(*c)++ = vif;
}
#endif

/* 0x001D8F90, 0x20C bytes, matching. The letterbox (two black bands). */
void func_001D8F90(void)
{
#ifndef SW2E_PC
    u64 *q;

    ev_tag(0x10000000, 0, 0);
    q = (u64 *)(func_00105190());
    q[2] = 0x8000000044ULL;
    q[3] = 0x43;
    q[4] = 0x3000D;
    q[5] = 0x48;
    q[6] = 0;
    q[7] = 9;
    q[8] = 0x8000008001ULL;
    q[9] = 0x3B;
    ev_tag(0x30000005, (u32)q, 0x51000005);
    q = (u64 *)(func_00105410());
    q[3] = 0x3F80000080000000ULL;
    q[4] = 0xFFFE79007000ULL;
    q[5] = 0xFFFE7A809000ULL;
    ev_tag(0x30000003, (u32)q, 0x51000003);
    q = (u64 *)(func_00105410());
    q[3] = 0x3F80000080000000ULL;
    q[4] = 0xFFFE84807000ULL;
    q[5] = 0xFFFE87009000ULL;
    ev_tag(0x30000003, (u32)q, 0x51000003);
#else
    u32 *p = SP_PKT;
    u64 *q;

    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0;
    SP_PKT_SET(p + 4);
    q = (u64 *)(func_00105190());
    q[2] = 0x8000000044ULL;
    q[3] = 0x43;
    q[4] = 0x3000D;
    q[5] = 0x48;
    q[6] = 0;
    q[7] = 9;
    q[8] = 0x8000008001ULL;
    q[9] = 0x3B;
    p = SP_PKT;
    p[0] = 0x30000005;
    p[1] = (u32)PS2_ADDR(q);
    p[2] = 0x13000000;
    p[3] = 0x51000005;
    SP_PKT_SET(p + 4);
    q = (u64 *)(func_00105410());
    q[3] = 0x3F80000080000000ULL;
    q[4] = 0xFFFE79007000ULL;
    q[5] = 0xFFFE7A809000ULL;
    p = SP_PKT;
    p[0] = 0x30000003;
    p[1] = (u32)PS2_ADDR(q);
    p[2] = 0x13000000;
    p[3] = 0x51000003;
    SP_PKT_SET(p + 4);
    q = (u64 *)(func_00105410());
    q[3] = 0x3F80000080000000ULL;
    q[4] = 0xFFFE84807000ULL;
    q[5] = 0xFFFE87009000ULL;
    p = SP_PKT;
    p[0] = 0x30000003;
    p[1] = (u32)PS2_ADDR(q);
    p[2] = 0x13000000;
    p[3] = 0x51000003;
    SP_PKT_SET(p + 4);
#endif
}

/* 0x001D91F0, 0x84 bytes, matching. The event scene's actors' frame. */
void func_001D91F0(u32 *e, int x)
{
    if ((*e & 1) == 0)
        return;
    func_001E2100();
    func_001E1A20(e, x);
    func_001D7670(PS2_ADDR(g_00730570[g_0045D3E0]));
    func_001D8E50((unsigned char *)(e));
    func_001DB8A0((unsigned char *)(e));
    func_00272C80((unsigned char *)(e));
}

/* 0x001D93B0, 0xD8 bytes, matching. The event scene's time; whether it goes on. */
int func_001D93B0(u32 *e, float *dt)
{
    float *f = (float *)e;

    if ((*e & 1) == 0)
        return 0;
    g_0045D2C0_SET(g_00730570[g_0045D3E0]);
    func_001D7470(*dt, e);
#ifdef SW2E_PC
    func_001E2360(*dt);
#else
    {
        void func_001E2360(float, u32 *);   /* the original passes `e` on too */

        func_001E2360(*dt, e);
    }
#endif
    func_001D8EC0(*dt, (unsigned char *)(e));
    func_00272C60(*dt, (unsigned char *)(e));
    {
        float d = *dt;

        if (f[0x10] < 0.0f)
            f[0x10] = 0.0f;
        else
            f[0x10] = f[0x10] + d;
    }
    func_001DADC0((u8 *)e);
    return !(f[0x12] < f[0x10]);
}

/* 0x001D9490, 0x178 bytes, matching. Draws the event scene (`k`: 0 full screen, 1 or 2 a player's half). */
void func_001D9490(u32 *e, int k)
{
    int b, a;

#ifdef SW2E_PC
    a = b = 0;   /* (left unset by the original when k is not 1 or 2) */
#endif
    g_0045D2C0_SET(g_00730570[g_0045D3E0]);
    if (k == 1) {
        b = 0;
        a = 2;
    } else if (k == 2) {
        a = 3;
        b = 1;
    }
    if (k == 0) {
        func_0022E5D0();
        func_00191240(1);
        func_00195C60();
        func_00195CE0();
        func_001F5150();
        func_001F5260();
        func_001E29C0(e, 0);
        func_002E5E10(0, 0);
        func_001D8EF0(PS2_ADDR(e), 0);
        func_001DB6B0(e);
    } else {
        func_0017A400(b);
        func_0022ECD0(b);
        func_0017A400(b);
        g_0045D470 = b;
        func_00191240(a);
        func_00195C60();
        func_00195CE0();
        func_001F5150();
        func_001F5260();
        func_001E29C0(e, b);
        func_002E5E10(b, 0);
        func_001D8EF0(PS2_ADDR(e), b);
    }
    if ((*g_0073C790) == 0xB6 && (*e & 4) == 0)
        func_001D8F90();
}

/* The event state (g_0073C460) seen as one object: the file cache g_0073C7B0 is at +0x350. */
typedef struct { u8 pad[0x350]; u32 cache[0x34F]; } EvState_1D96E0;
#ifndef SW2E_PC
extern EvState_1D96E0 g_0073C460_obj;
#endif

#pragma push
#pragma opt_unroll_loops on
/* 0x001D96E0, 0x6C bytes, matching. Clears the event file cache. */
void func_001D96E0(void)
{
    u32 k;

    for (k = 0; k < 0x34F; k++)
#ifdef SW2E_PC
        g_0073C7B0[k] = 0;
#else
        g_0073C460_obj.cache[k] = 0;
#endif
}
#pragma pop

/* 0x001D9850, 0x1E8 bytes, matching. Moves the camera's target (skipped on some maps' other routes). */
void func_001D9850(u8 *p)
{
    int v = func_0032F780();
    u32 idx, cond;
    float x, z, ang;

    ARG(p, &x);
    ARG(p, &z);
    ARG(p, &ang);
    ARG(p, &idx);
    ARG(p, &cond);
    if ((v != 0xC && v != 0xD && v != 0xE && v != 0x14) || cond < 0x50 || cond > 0x61
        || cond - 0x50 == (u32)func_0032F090(v)) {
        *(float *)(p + 0x30) = x;
        *(float *)(p + 0x38) = z;
        *(float *)(p + 0x2C) = ang;
        *(float *)(p + 0x34) = func_001934E0(idx < func_00190D50() ? idx : func_00190D50());
        *(float *)(p + 0x34) = func_001F2B70(p + 0x30);
        *(int *)(p + 0x3C) = 0;
    }
}

/* 0x001D9A40, 0x68 bytes, matching. */
void func_001D9A40(u8 *p)
{
    if (func_00190B90((unsigned int *)(p + 0x30), g_0073C460 + (*g_0073C79D) * 0x10) == 0)
        func_00190C00((unsigned int *)(p + 0x30), 0);
    *(int *)(p + 0x2C) = 0;
    *(float *)(p + 0x34) = func_001F2B70(p + 0x30);
    *(int *)(p + 0x3C) = 0;
}

/* 0x001D9AB0, 0x10C bytes, matching. Sets a position and an angle (in degrees). */
void func_001D9AB0(u8 *p)
{
    ARG(p, p + 0x30);
    ARG(p, p + 0x34);
    ARG(p, p + 0x38);
    ARG(p, p + 0x2C);
    *(float *)(p + 0x2C) = *(float *)(p + 0x2C) * 3.1415927f / 180.0f;
    *(int *)(p + 0x3C) = 0;
}

/* 0x001D9BC0, 0xBC bytes, matching. Officer `o`'s event motion set. */
typedef struct {
    int w[0x22];
} MotionSets;

int func_001D9BC0(int o)
{
    MotionSets t;
    int b = ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0)))[o * 0x2C + 6];

    t = *(MotionSets *)g_0040CAA0;
    if (b < 0x22)
        return t.w[b];
    switch (b) {
    case 0x30:
    case 0x33:
    case 0x34:
    case 0x35:
        return 0;
    case 0x36:
    case 0x37:
    case 0x38:
        return 2;
    default:
        return 0;
    }
}

extern u8 *g_0045D3F8[2];                /* (small data) the players' item model lists */
extern u8 g_00730D10[];
extern u8 g_00730DA0[3][0x10];           /* the effect pairs */
extern u8 g_0073C79B[];

float func_001D6C70(u8 *c);
void func_002723B0(u8 *p, int shot, int a);
void func_002E9840(u8 *p);

/* The next command of event `e` (file + its offset). */
#define EV_SEEK(e, c) do {                                              \
    PS2_STOREP(u8 *, ((e) + 8), (c));                                            \
    PS2_STOREP(u8 *, ((e) + 0xC), (c) + (c)[(c)[6] + 7] + 7);                    \
    PS2_STOREP(u8 *, ((e) + 0x10), (c) + 7);                                     \
    PS2_STOREP(u8 *, ((e) + 0x14), (c) + (c)[6] + 8);                            \
} while (0)

/* Tests the word at file offset `off` against the event's value (mode +0x50: 0 bits, 1 equal). */
#define EV_TEST(e, x) ((e)[0x50] == 0 ? *(x) & *(u32 *)((e) + 0x18) :                     \
                       (e)[0x50] == 1 ? *(x) == *(u32 *)((e) + 0x18) : 0)

/* 0x001DA200, 0x140 bytes, matching. Whether every condition of the command holds. */
void func_001DA200(u8 *p)
{
    u8 n = (PS2_LOADP(u8 *, (p + 8)))[6] / 3, k;
    u8 r = 1;

    for (k = 0; k < n; k++) {
        u16 a, c;
        u32 b;

        ARG(p, &a);
        ARG(p, &b);
        ARG(p, &c);
        if ((u8)func_001D9C80(p, a, b, c) != 1) {
            r = 0;
            break;
        }
    }
    p[0x51] = r;
}

/* 0x001DA340, 0x140 bytes, matching. Whether one of them holds. */
void func_001DA340(u8 *p)
{
    u8 n = (PS2_LOADP(u8 *, (p + 8)))[6] / 3, k;
    u8 r = 0;

    for (k = 0; k < n; k++) {
        u16 a, c;
        u32 b;

        ARG(p, &a);
        ARG(p, &b);
        ARG(p, &c);
        if ((u8)func_001D9C80(p, a, b, c) == 1) {
            r = 1;
            break;
        }
    }
    p[0x51] = r;
}

/* 0x001DAD50, 0x68 bytes, matching. Starts event file `f`. */
void func_001DAD50(u32 *e, u8 *f)
{
    u8 *c;

    if (f == 0)
        return;
    e[1] = (u32)PS2_ADDR(f);
    e[2] = (u32)PS2_ADDR(f);
    ((float *)e)[0x12] = 0.5f;
    e[0] |= 1;
    c = (u8 *)PS2_PTR(e[2]);
    e[3] = e[2] + ((u8 *)PS2_PTR(e[2] + c[6]))[7] + 7;
    c = (u8 *)PS2_PTR(e[2]);
    e[4] = (u32)PS2_ADDR((c + 7));
    c = (u8 *)PS2_PTR(e[2]);
    e[5] = (u32)PS2_ADDR((c + c[6] + 8));
}

/* 0x001DADC0, 0xD8 bytes, matching. Runs the commands due (up to a wait not reached or the end). */
void func_001DADC0(u8 *e)
{
    u8 *c;
    u32 t;

    while ((t = (c = PS2_LOADP(u8 *, (e + 8)))[4]) != 0xFF) {
        int ok = t == 0;

        if (ok)
            ok = c[5] == 0;
        if (ok) {
            if (*(float *)(e + 0x40) < func_001D6C70(c))
                return;
        }
        func_001DA7E0(e);
        c = PS2_LOADP(u8 *, (e + 4)) + *PS2_LOADP(int *, (e + 8));
        PS2_STOREP(u8 *, (e + 8), c);
        PS2_STOREP(u8 *, (e + 0xC), c + c[c[6] + 7] + 7);
        PS2_STOREP(u8 *, (e + 0x10), PS2_LOADP(u8 *, (e + 8)) + 7);
        c = PS2_LOADP(u8 *, (e + 8));
        PS2_STOREP(u8 *, (e + 0x14), c + c[6] + 8);
    }
}

static inline int ev_test(u8 *e, u32 *x)
{
    int r;

    if (e[0x50] == 0)
        r = *x & *(u32 *)(e + 0x18);
    else if (e[0x50] == 1)
        r = *x == *(u32 *)(e + 0x18);
    else
        r = 0;
    return r;
}

/* 0x001DB0A0, 0xF8 bytes, matching. Jumps after the first of the listed words that passes the test. */
void func_001DB0A0(u8 *p, u32 *x)
{
    u8 i;

    for (i = 0; i < (PS2_LOADP(u8 *, (p + 8)))[6]; i++) {
        int off;

        ARG(p, &off);
        x = (u32 *)(PS2_LOADP(u8 *, (p + 4)) + off);
        if (ev_test(p, x) != 0)
            break;
    }
    if (i != (PS2_LOADP(u8 *, (p + 8)))[6])
        PS2_STOREP(u32 *, (p + 0x20), x + 1);
}

/* 0x001DB1E0, 0xD8 bytes, matching. */
void func_001DB1E0(u8 *p)
{
    u16 a;
    int off;
    u32 *x;

    ARG(p, &a);
    ARG(p, &off);
    x = (u32 *)(PS2_LOADP(u8 *, (p + 4)) + off);
    if (EV_TEST(p, x) != 0)
        PS2_STOREP(u32 *, (p + 0x24), x + 1);
}

/* 0x001DB520, 0x138 bytes, matching. Plays officer `b`'s line `c` (and its voice). */
void func_001DB520(u8 *p)
{
    u16 a, b, c;
    int r;

    ARG(p, &a);
    ARG(p, &b);
    ARG(p, &c);
    func_0032FDD0(PS2_ADDR(func_001D9610(func_0032F7D0(func_0032F420(b)), c)), g_00730D10, (unsigned int *)(&r));
    func_002723B0(p, (r - 0xA6) & 0xFFFF, 1);
    PS2_STOREP(u8 *, (p + 0x20), g_00730D10);
    if (!(r < 0x11CF) && r < 0x151E)
        func_001DF1C0((unsigned int *)(p), a, PS2_ADDR(func_001D9670(r)));
}

/* 0x001DBA70, 0x58 bytes, matching. The player's item model shown for `k` (0: none). */
static u8 *func_001DBA70(u16 k)
{
    u8 *r = g_0045D3F8[g_0045D3E0];
    int i;

    for (i = 0; i < 4; i++, r += 0x18) {
        if (r[0x17] != 0 && *(u16 *)(r + 0x14) == (u16)k)
            return r;
    }
    return 0;
}

/* 0x001DBAD0, 0x74 bytes, matching. The player's item model record with id `k` (0x18 bytes, four of
 * them): the existing one, else a free one taken (+0x17 in use, +0x14 id); 0 for none. */
static u8 *func_001DBAD0(u16 k)
{
    u8 *r = func_001DBA70(k);
    int i;

    if (r != 0)
        return r;
    r = g_0045D3F8[g_0045D3E0];
    for (i = 0; i < 4; i++, r += 0x18) {
        if (r[0x17] == 0) {
            r[0x17] = 1;
            *(short *)(r + 0x14) = k;
            return r;
        }
    }
    return 0;
}

/* 0x001DBB50, 0x70 bytes, matching. */
void func_001DBB50(void)
{
    int i;

#ifdef SW2E_PC
    if (g_0045D3F8_ps2arr[g_0045D3E0] == 0)   /* (no event scene started: the original works on
                                                 * the low PS2 memory; the PC skips) */
        return;
#endif
    for (i = 0; i < 4; i++) {
        u8 *r = g_0045D3F8[g_0045D3E0] + i * 0x18;

        func_002AD8B0((unsigned char **)(r));
        func_00118850(r, 0x18);
    }
}

/* 0x001DBBC0, 0x34 bytes, matching. Item model record `k` shows item `item` (+0x16): actors taken for
 * its five parts (func_002AD760). */
void func_001DBBC0(u16 k, int item)
{
    u8 *r = func_001DBAD0(k);

    if (r != 0) {
        r[0x16] = (u8)item;
        func_002AD760(r[0x16], (unsigned char **)r);
    }
}

/* 0x001DC2B0, 0x7C bytes, matching. Sets up a trail effect. */
void func_001DC2B0(u32 *p)
{
    p[7] = 0x1C;
    p[4] = (u32)PS2_ADDR(func_0020EC50(p[7] << 4));
    p[5] = (u32)PS2_ADDR(func_0020EC50(p[7] << 4));
    p[0] = 0;
    ((float *)p)[1] = 0.98f;
    p[2] = 0;
    p[3] = 0;
    p[9] = 0x24;
    ((float *)p)[8] = 4.6f;
    p[6] = (u32)PS2_CODE(func_001DC040);
}

/* 0x001DC330, 0x84 bytes, matching. The three effect pairs of event file 0xB6. */
void func_001DC330(void)
{
    int k;

    if ((*g_0073C790) != 0xB6)
        return;
    func_001DBCF0();
    for (k = 0; k < 3; k++) {
        u32 *e = (u32 *)g_00730DA0[k];

        e[0] = (u32)PS2_ADDR(func_0020EC50(0x30));
        e[1] = (u32)PS2_ADDR(func_0020EC50(0x30));
        func_001DC2B0((u32 *)PS2_PTR(e[0]));
        func_001DC2B0((u32 *)PS2_PTR(e[1]));
    }
}

/* 0x001DC3C0, 0x6C bytes, matching. Draws them. */
void func_001DC3C0(void)
{
    int k;

    for (k = 0; k < 3; k++) {
        u32 *e = (u32 *)g_00730DA0[k];

        if (g_00730DA0[k][0xE] != 0) {
            PS2_STOREP(u32 *, PS2_PTR((e[0] + 0x28)), e);
            func_002E9840((u8 *)PS2_PTR(e[0]));
            PS2_STOREP(u32 *, PS2_PTR((e[1] + 0x28)), e);
            func_002E9840((u8 *)PS2_PTR(e[1]));
        }
    }
}

/* 0x001DC650, 0x88 bytes, matching. Clears a list of `p[0]` 16-byte records. */
void func_001DC650(u32 *p)
{
    u32 k;

    for (k = 0; k < p[0]; k++) {
        *(u32 *)((u8 *)PS2_PTR(p[1]) + k * 0x10) = 0;
        *(u32 *)((u8 *)PS2_PTR(p[1]) + k * 0x10 + 8) = 0;
        *(u32 *)((u8 *)PS2_PTR(p[1]) + k * 0x10 + 4) = 0;
        ((u8 *)PS2_PTR(p[1]) + k * 0x10)[0xC] = 0;
        ((u8 *)PS2_PTR(p[1]) + k * 0x10)[0xD] = 0x2E;
        ((u8 *)PS2_PTR(p[1]) + k * 0x10)[0xE] = 0xFF;
        ((u8 *)PS2_PTR(p[1]) + k * 0x10)[0xF] = 0;
    }
}

/* 0x001DCDE0, 0xC4 bytes, matching. An event's actor id: special values for the player, the scene's
 * officers and the force's members. */
u32 func_001DCDE0(u32 v)
{
    int w = (u16)v;
    int ok;
#ifndef SW2E_PC
    int func_0032F420(int);   /* seen here with a full word */
#endif

    if (w == 1000) {
        if (g_0045D3E0 == 0)
            w = 0x41;
        else
            w = 0x42;
    } else if (w == 0x3E9)
        w = g_0073C79B[(*g_0073C79D)];
    else if (w == 0x3EA)
        w = 0x43;
    else if (w == 900)
        w = func_0020E310(func_0032F420(0));
    else {
        ok = w < 0x3B6;
        if (!ok && w < 0x3BB)
            w = func_0020E310(func_0032F420(w - 0x3B5));
    }
    return w;
}

#ifdef SW2E_PC
extern u16 g_0073C794, g_0073C796;       /* the scene's two forces */
extern u8 g_0073C7A2[], g_0073C7A5;
#else
extern u16 g_0073C794[], g_0073C796[];
extern u8 g_0073C7A2[], g_0073C7A5[];
#define g_0073C794 (g_0073C794[0])
#define g_0073C796 (g_0073C796[0])
#define g_0073C7A5 (g_0073C7A5[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D3E8_a;                   /* (small data) the caption buffer */
#define g_0045D3E8 ((u8 *)PS2_PTR(g_0045D3E8_a))
#define g_0045D3E8_SET(v) (g_0045D3E8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D3E8;
#define g_0045D3E8_a (*(ps2ptr *)&g_0045D3E8)
#define g_0045D3E8_SET(v) (g_0045D3E8 = (v))
#endif
extern char *g_0042E260[], *g_0042C730[];
#ifdef SW2E_PC
extern ps2ptr g_0043CB80_a;
#define g_0043CB80 ((char *)PS2_PTR(g_0043CB80_a))
#define g_0043CB80_SET(v) (g_0043CB80_a = PS2_ADDR(v))
#else
extern char *g_0043CB80[];
#define g_0043CB80 (g_0043CB80[0])
#define g_0043CB80_a (*(ps2ptr *)&g_0043CB80)
#define g_0043CB80_SET(v) (g_0043CB80 = (v))
#endif
extern char g_00428F50[], g_00428F60[], g_00428F70[], g_00428F78[];
extern u8 g_00669D60[];
extern u8 g_00730DE0[2][0x38];
extern float g_0056CCC0[], g_0056CCC4[];   /* the text's size */
#ifdef SW2E_PC
#define SUBTITLE_TEXT(x, y, z) func_001B8800((const char *)buf, (x), (y), (z), h)
#else
/* The original sets no fifth argument (the register holds the height at the first text only). */
void func_001B8800(const char *, int, int, int);
#define SUBTITLE_TEXT(x, y, z) func_001B8800((const char *)buf, (x), (y), (z))
#endif

int func_001204B0(void *buf, const char *fmt, ...);

/* 0x001DB2D0, 0x248 bytes, matching. The caption naming the battle's two forces. */
void func_001DB2D0(u32 *e)
{
#define ARMY g_0042E260[g_00669D60[0x24E + g_0073C7A2[(*g_0073C79D)]]]
    if ((*e & 0x10) == 0)
        return;
    g_0073C794 = func_0019AE90(g_0073C794);
    if (g_0073C7A5 != 0) {
        if (g_0073C794 != g_0073C796)
            func_001204B0(g_0045D3E8, g_00428F50, ARMY, g_0043CB80, g_0042C730[g_0073C794],
                          g_0042C730[g_0073C796]);
        else
            func_001204B0(g_0045D3E8, g_00428F60, ARMY, g_0043CB80, g_0042C730[g_0073C794]);
    } else if (g_0073C794 != g_0073C796) {
        func_001204B0(g_0045D3E8, g_00428F70, ARMY, g_0042C730[g_0073C794],
                      g_0042C730[g_0073C796]);
    } else {
        func_001204B0(g_0045D3E8, g_00428F78, ARMY, g_0042C730[g_0073C794]);
    }
    e[9] = (u32)PS2_ADDR(g_0045D3E8);
#undef ARMY
}

/* The place that centres a text of width `w`. */
static inline int centre_x(int w)
{
    return (0x200 - w) >> 1;
}

/* Line `y` of the text screen on the picture. */
static inline int scale_y(int y)
{
    return y * 0x200 / 0x280 * 0x1E0 / 0x1C0;
}

/* The settings byte +0x50: the subtitles in its two high bits. */
typedef struct {
    u8 low : 6, on : 2;
} SubBits;

/* 0x001DB6B0, 0x1F0 bytes, matching. Draws the subtitles (when switched on in the settings). */
void func_001DB6B0(u32 *ev)
{
    u8 *e = (u8 *)ev;
    u8 buf[264];
    int w, h;
    int both = 0;

    if ((((SubBits *)(g_00669D60 + 0x50))->on) == 0)
        return;
    g_0056CCC0[0] = 20.0f;
    g_0056CCC4[0] = 20.0f;
    if (*(u32 *)(e + 0x24) != 0) {
        func_00147160((u8 *)PS2_PTR(*(u32 *)(e + 0x24)), buf, 0x200, 0, 0);
        func_001B8920((const char *)buf, &w, &h);
        SUBTITLE_TEXT(centre_x(w), scale_y(0x330 - (0x1C0 - (0x330 - h >> 1)) - h >> 1), 0);
        both = 1;
    }
    if (*(u32 *)(e + 0x20) != 0) {
        func_00147160((u8 *)PS2_PTR(*(u32 *)(e + 0x20)), buf, 0x200, 0, 0);
        func_001B8920((const char *)buf, &w, &h);
        SUBTITLE_TEXT(centre_x(w), (both ? 4 : 0) + scale_y(0x330 - h >> 1), 0);
    }
    g_0056CCC0[0] = 16.0f;
    g_0056CCC4[0] = 16.0f;
}

/* 0x001DC9A0, 0x264 bytes, matching. Allocates the player's particle buffers (the original reads the
 * player's record again for each one). */
void func_001DC9A0(void)
{
#define EV_ALLOC(off, sh) do {                                          \
        b = g_00730DE0[g_0045D3E0];                                     \
        PS2_STOREP(void *, (b + (off)), func_0020EC50(*(int *)(b + 0x34) << (sh))); \
    } while (0)
    u8 *b = g_00730DE0[g_0045D3E0];
    int k;

    if (*(int *)(b + 0x34) == 0)
        return;
    PS2_STOREP(void *, (b + 0x00), func_0020EC50(*(int *)(b + 0x34) << 2));
    EV_ALLOC(0x04, 5);
    EV_ALLOC(0x08, 4);
    EV_ALLOC(0x0C, 2);
    EV_ALLOC(0x10, 2);
    EV_ALLOC(0x20, 1);
    EV_ALLOC(0x14, 2);
    EV_ALLOC(0x18, 1);
    EV_ALLOC(0x1C, 0);
    EV_ALLOC(0x30, 3);
    EV_ALLOC(0x24, 2);
    for (k = 0; k < 2; k++) {
        b = g_00730DE0[g_0045D3E0];
        PS2_STOREP(void *, (b + k * 4 + 0x28), func_0020EC50(*(int *)(b + 0x34) << 3));
    }
    func_001DC6E0();
#undef EV_ALLOC
}

/* ---- Event command: placing an actor ---- */

extern u8 g_00730A20[2][0x174];          /* per player: event state (+0x68 linked actors bits,
                                          * +0xF0 placed bits, +0xF4 / +0x134 the u16 pairs) */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

typedef struct { u32 w[4]; } __attribute__((aligned(16))) EvQword;   /* a quadword (lq / sq) */
extern u8 g_006CDF50[][0x150];           /* the unit set-up records */

#define EV_LIST(o) (*(u32 *)(g_00730DE0[g_0045D3E0] + (o)))
#define EV_AT(o, i, sz) ((u8 *)PS2_PTR(EV_LIST(o)) + (i) * (sz))

/* Fields of event actor `j`: its address, expression record, flags, kind and linked actors. */
static inline u32 *ev_actor(u16 j)
{
    return (u32 *)EV_AT(0, j, 4);
}
static inline u32 *ev_face(u16 j)
{
    return (u32 *)EV_AT(0xC, j, 4);
}
static inline u32 *ev_flags(u16 j)
{
    return (u32 *)EV_AT(0x24, j, 4);
}
static inline u16 ev_kind(u16 j)
{
    return *(u16 *)EV_AT(0x18, j, 2);
}
static inline u16 ev_link(u16 j, int k)
{
    return *(u16 *)(EV_AT(0x30, j, 8) + k * 2);
}
/* Whether actor `j` has linked actors. */
static inline int ev_linked(u16 j)
{
    return ((1 << j) & *(u32 *)(g_00730A20[g_0045D3E0] + 0x68)) != 0;
}
/* Whether event actor `i` exists. */
static inline int ev_on(u16 i)
{
    return (int)i < (int)EV_LIST(0x34) ? *(u32 *)EV_AT(0, i, 4) != 0 : 0;
}

/* Actor `i` takes matrix `m` (+0x1A0) and its kind's expression record. */
static inline void ev_place(u16 i, float m[4][4])
{
    u8 *a = (u8 *)PS2_PTR(*(u32 *)EV_AT(0, i, 4));

    m4_copy(a + 0x1A0, m);
    *(u32 *)EV_AT(0xC, i, 4) = PS2_ADDR(&g_006CDF50[*(u16 *)EV_AT(0x18, i, 2)][0x110]);
}

/* A player's event state. */
typedef struct {
    u8 unknown_0[0x68];
    u32 linked;                          /* +0x68: the actors with linked ones */
    u8 unknown_6c[0x84];
    u32 kept;                            /* +0xF0: the actors with values */
    u16 a[0x20], b[0x20];                /* +0xF4, +0x134 */
} EvState;
extern EvState g_00730A20_state[];
#define STATE (&g_00730A20_state[g_0045D3E0])

#pragma push
#pragma inline_depth(8)
/* 0x001DD830, 0x548 bytes, matching. Event command: actor `i` with two values `a`, `b` (kept once per
 * actor in the player's event state, without flag 0x10), or (flag 0x10) placed at (x, z)
 * facing `angle`, in the event's frame (its angle +0x2C, origin +0x30): its matrix, turned on
 * (flag 2), and copied to its up to four linked actors (+0x30 table) when it has them. */
void func_001DD830(u32 *e)
{
    u8 *p = (u8 *)e;
    u16 i, a, b;
    float angle, pos[4], m[4][4];
    int k;

    ARG(p, &i);
    ARG(p, &a);
    ARG(p, &b);
    if ((*e & 0x10) == 0) {
        EvState *st = STATE;
        int n = i;
        u32 bit = 1 << n;

        if ((bit & st->kept) == 0) {
            st->kept |= bit;
            st->a[(u16)n] = a;
            st->b[(u16)n] = b;
        }
        return;
    }
    ARG(p, &pos[0]);
    ARG(p, &pos[2]);
    pos[1] = 0.0f;
    pos[3] = 1.0f;
    ARG(p, &angle);
    if (ev_on(i)) {
        u8 *act = (u8 *)PS2_PTR(*ev_actor(i));

        m4_unit(m);
        m4_turn_y(m, m, angle);
        m4_move(m, m, pos);
        m4_turn_y(m, m, *(float *)(p + 0x2C));
        m4_move(m, m, p + 0x30);
        m4_copy(act + 0x1A0, m);
        *(u32 *)EV_AT(0xC, i, 4) = PS2_ADDR(&g_006CDF50[ev_kind(i)][0x110]);
        *ev_flags(i) |= 2;
        if (ev_linked(i)) {
            for (k = 0; k < 4; k++) {
                u16 j = ev_link(i, k);

                if (ev_on(j))
                    ev_place(j, m);
            }
        }
    }
}
#pragma pop

/* ---- Small event commands ---- */

/* 0x001DA480, 0xC bytes, matching. Event command: sets the scene's +0x51 flag. */
void func_001DA480(u8 *e)
{
    e[0x51] = 1;
}

/* 0x001DA7C0, 0x10 bytes, matching. Event command: flag 2. */
void func_001DA7C0(u32 *e)
{
    *e |= 2;
}

/* 0x001DA7D0, 0x10 bytes, matching. Event command: flag 4. */
void func_001DA7D0(u32 *e)
{
    *e |= 4;
}

/* 0x001DB1A0, 0x8 bytes, matching. Event command: clears +0x20. */
void func_001DB1A0(u8 *e)
{
    *(u32 *)(e + 0x20) = 0;
}

/* 0x001DB2C0, 0x8 bytes, matching. Event command: clears +0x24. */
void func_001DB2C0(u8 *e)
{
    *(u32 *)(e + 0x24) = 0;
}

/* 0x001D73A0, 0x80 bytes, matching. Event command: light entry 0 at the colour of 0x00730560 with alpha
 * `a` / 128. */
void func_001D73A0(u8 *e)
{
    float a;

    ARG(e, &a);
    a = a / 128.0f;
    func_00218710(g_00730560[0], g_00730560[1], g_00730560[2], a);
}

extern u8 g_00730DD0[0x10];               /* the event light's direction */
extern u16 g_00410B70[][2];               /* the event sound ids (by command argument) */

/* 0x001D7180, 0x1B8 bytes, matching. Event command: the player's event camera point (0x001D7740) set to
 * (x, y, z) in the event's frame (turned by its angle +0x2C, moved to its origin +0x30); flag
 * 0x20 when `s` is 0. */
void func_001D7180(u32 *e)
{
    u8 *p = (u8 *)e;
    float *v = (float *)func_001D7740(g_0045D3E0), m[16];
    u16 s;

    ARG(p, &s);
    ARG(p, &v[0]);
    ARG(p, &v[1]);
    ARG(p, &v[2]);
    m4_unit(m);
    m4_turn_y(m, m, *(float *)(p + 0x2C));
    m4_apply(v, m, v);
    v4_add(v, v, p + 0x30);
    if (s != 0)
        *(u32 *)p &= ~0x20u;
    else
        *(u32 *)p |= 0x20;
}

/* 0x002723B0, 0xB0 bytes, matching. The event scene's camera shot (+0x4C): set to `shot`, or (flag
 * 0x10, one army) when it is the current one, the next shot of the player's list (+0x24, next
 * +0x64 in the event state), started by 0x0023A2F0 (0x1478 when that fails). */
void func_002723B0(u8 *p, int shot, int a)
{
    u32 *e = (u32 *)p;

    if ((*e & 0x10) == 0) {
        e[0x13] = shot & 0xFFFF;
    } else if ((*g_0073C790) == 0xB6 && e[0x13] == (u32)(shot & 0xFFFF)) {
        u8 *st = g_00730A20[g_0045D3E0];
        int n = (*(int *)(st + 0x64))++;

        e[0x13] = ((u32 *)(st + 0x24))[n];
        if (func_0023A2F0(shot & 0xFFFF, e[0x13], a) == 0)
            e[0x13] = 0x1478;
    }
}

/* 0x001DAEA0, 0xC bytes, matching. */
static int func_001DAEA0(int v)
{
    return v > 0x1B;
}

#define EV_SEED (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
extern char g_00428F80[];                /* the source file name (for the loader's messages) */
#ifdef SW2E_PC
extern ps2ptr g_0045D3E4_a;
#define g_0045D3E4_SET(v) (g_0045D3E4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D3E4;
#define g_0045D3E4_SET(v) (g_0045D3E4 = (v))
#endif

/* 0x001DB8E0, 0x110 bytes, matching. For a player officer past the first 0x1C (settings +0x88; its
 * record by 0x002F27D0): loads one of the three voice files of its kind (LINKDATA 0xCBE + kind *
 * 3; the kind byte +5 of its kind record, or +0x24 of a custom officer 400-0x19E; past 0x21 the
 * kind is 9 lower) into ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D3E4))). */
void func_001DB8E0(void)
{
    int o = *(int *)(g_00669D60 + 0x88);
    u32 k = func_002F27D0(o);
    u8 kind;

    if (func_001DAEA0(o) == 0)
        return;
    if (o >= 400 && o < 0x19F)
        kind = func_0019FBA0(k - 0x1A4)[0x24];
    else
        kind = (((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0))) + k * 0x2C)[5];
    if (kind > 0x21)
        kind -= 9;
    EV_SEED = EV_SEED * 0x41C64E6D + 0x3039;
    g_0045D3E4_SET(func_001026D0(1, ((EV_SEED >> 0x10) & 0xFFFF) % 3 + (kind * 3 + 0xCBE), 0, 1, 0, 0,
                                 g_00428F80, 0x17C));
}

/* 0x001DAEB0, 0x1EC bytes, matching. Event command: a branch. Arguments: an id, then one offset per
 * other case (the command's count +6); the first case whose word (at the event data +4 plus
 * the offset) matches the scene's value +0x18 (mode +0x50: 0 any common bit, 1 equal) is
 * taken: its shot (0x002723B0; officer cases 0x6E-0xEB may be replaced by 0x001DB8D0 when
 * 0x001DAEA0 says so), its extra data (0x001DF1C0, one army only), and the commands after it
 * (+0x20). */
/* `c` plus offset `o`, 0 for none. */
#define EV_REL(c, o) ((o) != 0 ? (c) + (o) : 0)

void func_001DAEB0(u8 *e)
{
    u16 id;
    int off;
    u8 *hit, *c;
    u8 i;
    int shot_mode = 1;

#ifdef SW2E_PC
    hit = 0;
#endif
    ARG(e, &id);
    for (i = 1; i < PS2_LOADP(u8 *, (e + 8))[6]; i++) {
        ARG(e, &off);
        hit = (u8 *)PS2_PTR(*(u32 *)(e + 4)) + off;
        if (ev_test(e, (u32 *)hit) != 0)
            break;
    }
    if (i == PS2_LOADP(u8 *, (e + 8))[6])
        return;
#ifdef SW2E_PC
    if (hit == 0)                   /* (no case: the original goes on with an unset pointer) */
        return;
#endif
    c = hit + 4;
    {
        int k = *(u16 *)c + 0xA6;

        if (k >= 0x114 && k < 0x192) {
            shot_mode = 0;
            if (func_001DAEA0(*(int *)PS2_PTR(0x00669DE8)) != 0)
                c = func_001DB8D0();
        }
    }
    func_002723B0(e, *(u16 *)c, shot_mode);
    {
        int o = *(u16 *)(c + 2);

        if (EV_REL(c, o) != 0 && (*g_0073C790) == 0xB6)
            func_001DF1C0((u32 *)e, *(volatile u16 *)&id, PS2_ADDR(o != 0 ? c + (u16)o : 0));
    }
    *(u32 *)(e + 0x20) = PS2_ADDR(c + 4);
}

/* 0x001D6C70, 0x3C bytes, matching. Command `c`'s time: its first value (type c[7], size after the type
 * list), as a float. */
float func_001D6C70(u8 *c)
{
    float t;
#ifndef SW2E_PC
    /* the original callers see the type as a byte */
    int func_001D6BD0(unsigned int *, unsigned int *, unsigned char, int);
    u8 *l = c + c[6];

    func_001D6BD0((unsigned int *)&t, (unsigned int *)(c + l[7] + 7), c[7], l[7]);
#else
    func_001D6BD0((unsigned int *)&t, (unsigned int *)(c + c[c[6] + 7] + 7), c[7], c[c[6] + 7]);
#endif
    return t;
}

/* The case an event command picks (written out in 0x001DECA0 and 0x001DF330, as the original
 * inlines it): one offset per case after the first (the command's count +6); the first whose
 * word (event data +4 plus the offset) matches the scene's value +0x18 (mode +0x50: 0 any
 * common bit, 1 equal); none when the count is reached. */

/* Event actor `i`'s motion set to the one at `m` (0x001477C0 / 0x001477E0), from its start. */
static inline void ev_motion(u16 i, u8 *m)
{
    u8 *ms = EV_AT(4, i, 0x20);

    func_001477C0(ms);
    func_001477E0((unsigned int *)m, (unsigned int *)ms);
    *(u32 *)EV_AT(0x10, i, 4) = 0;
}

/* 0x001DECA0, 0x310 bytes, matching. Event command: actor `i` (on, flag 2) takes the motion of the case
 * picked (and its four linked actors when it has them). */
/* Whether event actor `j` exists. */
static inline int ev_actor_on(u32 j)
{
    return (int)j < (int)EV_LIST(0x34) ? *(u32 *)EV_AT(0, j, 4) != 0 : 0;
}

void func_001DECA0(u8 *e)
{
    u16 i;
    int off;
    u8 *hit;
    int k;
    u8 *ms;

    ARG(e, &i);
    {
        int ok = ev_actor_on(i) ? (*(u32 *)EV_AT(0x24, (u16)i, 4) & 2) : 0;

        if (!ok)
            return;
    }
    ms = EV_AT(4, i, 0x20);
#ifdef SW2E_PC
    hit = 0;
#endif
    for (k = 1; k < PS2_LOADP(u8 *, (e + 8))[6]; k++) {
        u32 v;

        ARG(e, &off);
        hit = (u8 *)PS2_PTR(*(u32 *)(e + 4)) + off;
        if (e[0x50] == 0)
            v = *(u32 *)hit & *(u32 *)(e + 0x18);
        else if (e[0x50] == 1)
            v = *(u32 *)hit == *(u32 *)(e + 0x18);
        else
            v = 0;
        if (v != 0)
            break;
    }
    if (k == PS2_LOADP(u8 *, (e + 8))[6])
        return;
    func_001477C0(ms);
    func_001477E0((unsigned int *)(hit + 4), (unsigned int *)ms);
    *(u32 *)EV_AT(0x10, i, 4) = 0;
    if (ev_linked(i)) {
        for (k = 0; k < 4; k++) {
            u32 j = ev_link(i, k);

            if (ev_actor_on(j))
                ev_motion(j, hit + 4);
        }
    }
}

/* 0x001DF330, 0x13C bytes, matching. Event command: the extra data of the case picked for actor `i`
 * (0x001DF1C0). */
void func_001DF330(u8 *e)
{
    u16 i;
    u8 *hit;
    u8 k;
    int off;

    ARG(e, &i);
#ifdef SW2E_PC
    hit = 0;
#endif
    for (k = 1; k < PS2_LOADP(u8 *, (e + 8))[6]; k++) {
        u32 v;

        ARG(e, &off);
        hit = (u8 *)PS2_PTR(*(u32 *)(e + 4)) + off;
        if (e[0x50] == 0)
            v = *(u32 *)hit & *(u32 *)(e + 0x18);
        else if (e[0x50] == 1)
            v = *(u32 *)hit == *(u32 *)(e + 0x18);
        else
            v = 0;
        if (v != 0)
            break;
    }
    if (k != PS2_LOADP(u8 *, (e + 8))[6]) {
#ifndef SW2E_PC
        /* the original passes the case's data as a pointer */
        void func_001DF1C0(u32 *, int, u8 *);

        func_001DF1C0((u32 *)e, i, hit + 4);
#else
        func_001DF1C0((u32 *)e, i, PS2_ADDR(hit + 4));
#endif
    }
}

/* ---- Event commands: lights, shadow colour, actor offsets ---- */

extern u8 *g_0045D3F0[2];                /* (small data) the players' point light records */

/* 0x001DE470, 0x260 bytes, matching. Event command: the player's point light (0x30 bytes): its colour
 * id (+0x10), position (+0 x / y / z, in the event's frame: turned by its angle +0x2C, moved
 * by its origin +0x30), its strength at most (+0x1C) and step (+0x18), reach (+0x20), scale
 * (+0x24); its strength now (+0x14) back to 0. */
void func_001DE470(u32 *e)
{
    u8 *p = (u8 *)e, *l = g_0045D3F0[g_0045D3E0];
    float m[16];
    u16 c;

    ARG(p, &c);
    *(u32 *)(l + 0x10) = c;
    ARG(p, l);
    ARG(p, l + 4);
    ARG(p, l + 8);
    ARG(p, l + 0x1C);
    ARG(p, l + 0x18);
    ARG(p, l + 0x20);
    ARG(p, l + 0x24);
    *(float *)(l + 0x14) = 0.0f;
    m4_unit(m);
    m4_turn_y(m, m, *(float *)(p + 0x2C));
    m4_apply(l, m, l);
    v4_add(l, l, p + 0x30);
}

/* 0x001DE6D0, 0xE0 bytes, matching. Event command: the shadow colour (4 bytes, 0x0045D3EC). */
#ifndef SW2E_PC
extern u8 g_0045D3EC[4];                 /* (small data) the shadow colour */
#endif
void func_001DE6D0(u32 *e)
{
#ifdef SW2E_PC
    u8 *p = (u8 *)e, *c = (u8 *)PS2_PTR(0x0045D3EC);
#else
    u8 *p = (u8 *)e, *c = g_0045D3EC;
#endif

    ARG(p, c);
    ARG(p, c + 1);
    ARG(p, c + 2);
    ARG(p, c + 3);
}

/* 0x001DE7B0, 0xFC bytes, matching. Event command: the event light's direction (0x00730DD0: x, y, z),
 * made of length 1. */
void func_001DE7B0(u32 *e)
{
    u8 *p = (u8 *)e;

    ARG(p, g_00730DD0);
    ARG(p, g_00730DD0 + 4);
    ARG(p, g_00730DD0 + 8);
    v4_normal(g_00730DD0, g_00730DD0);
}

/* Event actor `j` (0: none). */
static inline u8 *act_of(u16 j)
{
    return (u8 *)PS2_PTR(*(u32 *)EV_AT(0, j, 4));
}

/* ev_actor_on with the list's address worked out first */
static inline int ev_onx(u32 j)
{
    u32 *t;

    if ((int)j < (int)EV_LIST(0x34)) {
        t = (u32 *)PS2_PTR(EV_LIST(0));
        t += j;
        return *t != 0;
    }
    return 0;
}

/* 0x001DFD30, 0x140 bytes, matching. Event command: moves actor `i` up or down by `y`. */
void func_001DFD30(u32 *e)
{
    u8 *p = (u8 *)e;
    float v[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    u16 i;

    ARG(p, &i);
    ARG(p, &v[1]);
    if (ev_onx(i)) {
        u8 *m = act_of(i) + 0x1A0;

        m4_move(m, m, v);
    }
}

/* 0x00272460, 0x1B0 bytes, matching. Event command: sound `k` (its id in the table 0x00410B70) played
 * at a point (x, y, z in the event's frame: turned by its angle +0x2C, moved by its origin
 * +0x30) in a free sound slot (0x00272160; none: skipped). */
void func_00272460(u32 *e)
{
    u8 *p = (u8 *)e, *r = func_00272160();

    if (r != 0) {
        float m[16];
        u16 k;

        ARG(p, &k);
        ARG(p, r);
        ARG(p, r + 4);
        ARG(p, r + 8);
        m4_unit(m);
        m4_turn_y(m, m, *(float *)(p + 0x2C));
        m4_apply(r, m, r);
        v4_add(r, r, p + 0x30);
        func_002721F0(r, g_00410B70[k][0]);
    }
}

/* 0x00272610, 0x164 bytes, matching. Event command: sound `k` played at node `n` of actor `a`
 * (0x001E17E0, 0x0014F810) in a free sound slot. */
void func_00272610(u32 *e)
{
    u8 *p = (u8 *)e, *r = func_00272160();
    float *s = (float *)r;
    u16 a, k, n;
    int act;

    if (r == 0)
        return;
    ARG(p, &a);
    ARG(p, &k);
    ARG(p, &n);
    act = func_001E17E0(a);
    if (act != 0) {
        u8 *m = (u8 *)func_0014F810((u8 *)PS2_PTR(act), n);

        s[0] = 0.0f;
        s[1] = 0.0f;
        s[2] = 0.0f;
        s[3] = 1.0f;
        m4_apply(s, m, s);
        v4_scale(s, s, 1.0f / s[3]);
        func_002721F0(r, g_00410B70[k][0]);
    }
}

/* 0x001E1380, 0xF4 bytes, matching. Puts event horse `i` in the frame: the effect pair of id `i`
 * (0x001DBA70) gives its colour (+0x16, 0x002AD700) to its kind's model (0x002AD920), its actor
 * (0x0014F0C0), then the pair's 5 objects (0x0014F970). (Moved here from event_run.c: the
 * original calls 0x001DBA70 as a file-local function.) */
void func_001E1380(u16 i)
{
    u8 *r = func_001DBA70(i);
    int k;
    int c;

    if (r == 0)
        return;
    c = func_002AD700(r[0x16]);
    func_002AD920(g_006CDF50[ev_kind(i)] + 0x10, c);
    func_0014F0C0((u8 *)PS2_PTR(*ev_actor(i)));
    for (k = 0; k < 5; k++, r += 4) {
        if (*(u32 *)r != 0)
            func_0014F970((u8 *)PS2_PTR(*(u32 *)r));
    }
}

/* A player's event run (0x00730DE0): its actors and their kinds. */
typedef struct {
    ps2ptr actors;                       /* the actors' addresses */
    u8 unknown_4[0x14];
    ps2ptr kinds;                        /* +0x18 */
    u8 unknown_1c[0x18];
    volatile int count;                  /* +0x34 */
} EvRun;
extern EvRun g_00730DE0_run[];
#define RUN (&g_00730DE0_run[g_0045D3E0])
#define RUN_ACTOR(r, j) (((u32 *)PS2_PTR((r)->actors))[j])

/* A rope: its points now and before. */
typedef struct {
    u8 unknown_0[0x10];
    ps2ptr now, before;                  /* +0x10, +0x14 */
    u8 unknown_18[4];
    int count;                           /* +0x1C */
} EvRope;

/* A rope record. */
typedef struct {
    ps2ptr ropes[2];
    ps2ptr item;                         /* +8 */
    u16 actor;                           /* +0xC */
    u8 on, unknown_f;
} EvRopes;

/* Whether actor `j` exists. */
static inline int run_on(EvRun *r, int j)
{
    if (j < r->count) {
        u32 *l = (u32 *)PS2_PTR(r->actors);

        return l[j] != 0;
    }
    return 0;
}
/* The same, with the kind 0x3C. */
static inline int run_holds(EvRun *r, int j)
{
    if (run_on(r, j)) {
        u16 *l = (u16 *)PS2_PTR(r->kinds);

        return l[(u16)j] == 0x3C;
    }
    return 0;
}
/* Actor `j` of the player. */
static inline u8 *run_actor(u16 j)
{
    EvRun *r = RUN;

    return (u8 *)PS2_PTR(((u32 *)PS2_PTR(r->actors))[j]);
}

#pragma push
#pragma opt_strength_reduction off
/* 0x001DE980, 0x2AC bytes, matching. Event command: rope record (0x001DBC60) between actor +0xC and the
 * item model record of actor `k` (kind 0x3C, +8): both ropes (+0, +4) laid between node 0x15 of
 * the first actor and node 0x11 of the second (0x002E9FA0), their points copied to their
 * previous points (+0x10 -> +0x14, count +0x1C). (Moved here from gen48_180000.c: the original
 * calls 0x001DBA70 as a file-local function.) */
void func_001DE980(u8 *p)
{
    EvRopes *e = (EvRopes *)func_001DBC60();
    u16 k;
    u8 *hand, *foot;
    EvRope *r;
    int i;

    ARG(p, &e->actor);
    ARG(p, &k);
    if (!run_holds(RUN, k) || e == 0 || !run_on(RUN, e->actor))
        return;
    e->item = PS2_ADDR(func_001DBA70(k));
    e->on = 1;
    e->unknown_f = 0;
    func_001E01D0(0.0f, e->actor);
    func_001E01D0(0.0f, *(u16 *)((u8 *)PS2_PTR(e->item) + 0x14));
    hand = func_0014F810(run_actor(e->actor), 0x15);
    foot = func_0014F810(run_actor(*(u16 *)((u8 *)PS2_PTR(e->item) + 0x14)), 0x11);
    func_002E9FA0((u8 *)PS2_PTR(e->ropes[0]), (u8 *)PS2_PTR(e->ropes[1]), hand, (float *)foot);
    for (i = 0; i < ((EvRope *)PS2_PTR(e->ropes[0]))->count; i++)
        v4_copy(&((EvQword *)PS2_PTR(((EvRope *)PS2_PTR(e->ropes[0]))->before))[i], &((EvQword *)PS2_PTR(((EvRope *)PS2_PTR(e->ropes[0]))->now))[i]);
    for (i = 0; i < ((EvRope *)PS2_PTR(e->ropes[1]))->count; i++)
        v4_copy(&((EvQword *)PS2_PTR(((EvRope *)PS2_PTR(e->ropes[1]))->before))[i], &((EvQword *)PS2_PTR(((EvRope *)PS2_PTR(e->ropes[1]))->now))[i]);
    func_001DC3C0();
}
#pragma pop
