/*
 * stage_obj_moves.c - (with the old stage_script2.c and stage_objs2.c) map object handlers between 0x002BD860 and 0x002C107C: turning and sliding
 * gates (draw handlers of table 0x00412490, their sounds), bridges and lifts, and the objects
 * that drop out of broken map objects (records of 0xC60 bytes at 0x00796040: +4 state, +5 kind,
 * +8 the ball handle, +0xC delay, +0x10 list link, +0x18 sound, +0x20 the falling body, parts
 * from +0x60, 0x60 bytes each: matrix, velocity +0x40, spin +0x50).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */


#define SW2E_FILE_STAGE_OBJ_MOVES_C
#define SW2E_FILE_STAGE_OBJS2_C
#define SW2E_FILE_STAGE_SCRIPT2_C
#ifndef SW2E_PC
#pragma always_inline on
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00375C20   /* the original call here passes a pointer */
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027F160   /* the original callers here see it this way */
void func_0027F160(int, char);
#endif
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0-a2 then f12). */
#define SW2E_OWN_PROTO_func_001FD4B0
void func_001FD4B0(unsigned char *o, unsigned int id, unsigned char *p, float f);
#define OBJ_MOVE(f, o, id, p) func_001FD4B0(o, id, p, f)
#else
#define OBJ_MOVE(f, o, id, p) func_001FD4B0(f, PS2_ADDR(o), id, PS2_ADDR(p))
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002AEE00   /* the original callers here see it this way */
void func_002AEE00(unsigned int, unsigned int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027E990   /* the original's callers pass `how` whole */
#define SW2E_OWN_PROTO_func_0027E8C0
void *func_0027E990(int, unsigned char *, unsigned int);
void *func_0027E8C0(int, unsigned int);
#endif
#define func_00246470 func_00246470_old
#define func_00246570 func_00246570_old
#include "sw2e_protos.h"
#undef func_00246470
#undef func_00246570
#ifndef SW2E_PC
void func_00246470(int, unsigned char *);   /* (the original sees a pointer) */
void func_00246570(int, unsigned char *);
#define BODY_ARG(p) (p)
#else
void func_00246470(int, int);
void func_00246570(int, int);
#define BODY_ARG(p) PS2_ADDR(p)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 g_007991C0[];

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))                   /* (scratchpad) the random seed */
extern u8 g_007993E0[], g_00799450[], g_00799480[], g_007994B0[];
extern u8 g_00799520[0x20][0x20];        /* the effect slots */
extern u8 g_007994E0[], g_007993A0_bytes[], g_00796040[];
extern float g_007993C8[];
extern float g_007993CC[];
extern float g_007993C4[];
#ifdef SW2E_PC
extern ps2ptr g_0045D5E4_a;                   /* (small data) the free effect slots */
#define g_0045D5E4 ((u8 *)PS2_PTR(g_0045D5E4_a))
#define g_0045D5E4_SET(v) (g_0045D5E4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5E4;
#define g_0045D5E4_a (*(ps2ptr *)&g_0045D5E4)
#define g_0045D5E4_SET(v) (g_0045D5E4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D5D4_a;
#define g_0045D5D4 ((u8 *)PS2_PTR(g_0045D5D4_a))
#define g_0045D5D4_SET(v) (g_0045D5D4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5D4;
#define g_0045D5D4_a (*(ps2ptr *)&g_0045D5D4)
#define g_0045D5D4_SET(v) (g_0045D5D4 = (v))
#endif
extern u32 g_0045D5E0;
extern u8 g_00412290[];
#ifndef SW2E_PC
void func_00375C20(int, int, int, u8 *, int);
#endif
extern int g_00412294[];

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

void func_002BC3B0(float f, u8 *t, u8 *a);  /* (f12 passes through) */

/* The original keeps these in this file only; here others call them too. */
#ifdef SW2E_PC
#define FILE_LOCAL
#else
#define FILE_LOCAL static
#endif

/* 0x002B9DC0, 0x80 bytes, matching. A random value between `a` and `b`. */
FILE_LOCAL float func_002B9DC0(float a, float b)
{
    u32 r = RANDOM();
    float d = b - a;

    return a + d * (float)r / 65535.0f;
}

/* 0x002BBEB0, 0x4C bytes, matching. Takes a free effect slot (0x20 bytes at 0x00799520; +4 its sound
 * channel, set to none): its index, 0xFF when none is left. */
static u32 func_002BBEB0(void)
{
    u8 *e = g_0045D5E4;
    u32 k;

    if (e == 0)
        return 0xFF;
    g_0045D5E4_SET(PS2_LOADP(u8 *, e));
    *(u32 *)(e + 4) = 0x107;
    k = (u8)((e - g_00799520[0]) / 0x20);
    return k;
}

/* 0x002BBF00, 0x34 bytes, matching. Gives slot `k` back. */
static void func_002BBF00(u8 k)
{
    if ((k & 0xFF) != 0xFF) {
        u8 *e = g_00799520[k & 0xFF];

        PS2_STOREP(u8 *, e, g_0045D5E4);
        g_0045D5E4_SET(e);
    }
}

/* 0x002BBF40, 0x18 bytes, matching. */
static u8 *func_002BBF40(u32 k)
{
    return g_00799520[k & 0xFF];
}

/* 0x002BE2C0, 0x84 bytes, matching. Starts the object's sound at `pos`. */
static void func_002BE2C0(u8 *a, float *pos)
{
    u8 *q = func_002BBF40(a[0xB]);

    if (q != 0 && *(int *)(q + 4) == 0x107) {
        int h;

        *(int *)(q + 4) = h = func_002A6910(*(u16 *)(q + 8), 1, q + 0x10);
        if (h != 0x107)
            func_002A5A60(h, pos[0], pos[1], pos[2], pos[3], pos[4]);
    }
}

/* 0x002BE350, 0x50 bytes, matching. Stops it. */
static void func_002BE350(u8 *a)
{
    u8 *q = func_002BBF40(a[0xB]);

    if (q != 0 && *(int *)(q + 4) != 0x107) {
        func_002A5B10(*(u32 *)(q + 4));
        *(int *)(q + 4) = 0x107;
    }
}


u8 func_002BC110(u8 *u, u32 f);

#include "sw2e_draw.h"

float fabsf(float x);

/* Whether a switch state is one of the "on" ones (0 or 2). */
static inline int state_on(u8 s)
{
    int r;

    switch (s) {
    default:
        r = 0;
        break;
    case 0:
    case 2:
        r = 1;
        break;
    case 1:
    case 3:
        r = 0;
        break;
    }
    return r;
}

extern u8 g_005B4DF0[];                  /* the players' cameras' flags (0x240 apart) */
extern u8 g_00799920[0x100];
#ifdef SW2E_PC
extern ps2ptr g_0045D5E8_a;                   /* (small data) the free list */
#define g_0045D5E8 ((u8 *)PS2_PTR(g_0045D5E8_a))
#define g_0045D5E8_SET(v) (g_0045D5E8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5E8;
#define g_0045D5E8_a (*(ps2ptr *)&g_0045D5E8)
#define g_0045D5E8_SET(v) (g_0045D5E8 = (v))
#endif

void func_002C7310(int x, int y, int a, int w, int h, int b, int c);
void func_002A5B10(u32 h);

/* A point of a drawn line (func_002CC9B0): position and colour. */
typedef struct {
    int x, y, z;
    u8 r, g, b, a;               /* colour (separate bytes: the copies go field by field) */
} LinePoint;

/* 0x002B8790, 0x248 bytes, matching. Draws a map screen's frame, a line across it (func_002CC9B0) and
 * its corners. */
int func_002B8790(u8 *t)
{
    LinePoint a = { 0, 0xBF, 0, 0xFF, 0xFF, 0xFF, 0x80 };     /* (template at 0x004121D0) */
    LinePoint b = { 0x200, 0xBF, 0, 0xFF, 0xFF, 0xFF, 0x80 }; /* (template at 0x004121E0) */

    func_001ABE40(t, 0x35, 0x58, 0x48, 0, 0x150, 0x90, 0x80, 2, 0);
    func_002CC9B0((int *)&a, (int *)&b, 2);
    func_002C7310(0x58, 0xF2, 0, 0x150, 0x5C, 0x80, 2);
    func_001ABE40(t, 0x2A, 0x60, 0xF4, 0, 0x140, 0x54, 0x80, 2, 0);
    func_001ABE40(t, 0x37, 0xB, 0xB, 0, 0x40, 0x40, 0x80, 2, 0);
    func_001ABE40(t, 0x38, 0x1B5, 0xB, 0, 0x40, 0x40, 0x80, 2, 0);
    func_001ABE40(t, 0x39, 0xB, 0x135, 0, 0x40, 0x40, 0x80, 2, 0);
    func_001ABE40(t, 0x3A, 0x1B5, 0x135, 0, 0x40, 0x40, 0x80, 2, 0);
    func_001ABE40(t, 0x3B, 0xE0, 0xA0, 0, 0x40, 0x40, 0x80, 2, 0);
    return 0;
}

/* 0x002BA6E0, 0x60 bytes, matching. The object's scale (at least 1, cached). */
float func_002BA6E0(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 1) == 0) {
        float f = ((float (*)(u8 *))PS2_FUNC(*(u32 *)(PS2_LOADP(u8 *, (o + 0x11C)) + 4)))(o);

        *(float *)(o + 0x128) = f_max(1.0f, f);
        *(u32 *)(o + 0x12C) |= 1;
    }
    return *(float *)(o + 0x128);
}

/* 0x002BA740, 0x4C bytes, matching. Its matrix (cached). */
u8 *func_002BA740(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 2) == 0) {
        ((void (*)(u8 *, u8 *))PS2_FUNC(*(u32 *)(PS2_LOADP(u8 *, (o + 0x11C)) + 8)))(o, o + 0x80);
        *(u32 *)(o + 0x12C) |= 2;
    }
    return o + 0x80;
}

/* 0x002BBC60, 0x98 bytes, matching. A new projectile at `pos`. */
u32 *func_002BBC60(int a, int b, u32 *pos, int c)
{
    u32 *o = (u32 *)(func_00177ED0());

    if (o != 0) {
        func_001ACA70((u8 *)o, (u8 *)PS2_PTR(a), (float *)PS2_PTR(b), (float *)PS2_PTR(c), 0);
        v4_copy(o, pos);
        v4_copy(o + 0xC, pos);
        v4_copy(o + 0x10, pos);
    }
    return o;
}

/* The two players, as the loop below sees them: the units (0x630 bytes) and cameras (0x240). */
typedef enum { PLAYER_1, PLAYER_2, PLAYER_COUNT } PlayerIndex;
typedef struct { u8 head[0x40]; float x, y, z; u8 rest[0x630 - 0x4C]; } PlayerUnit;
typedef struct { u8 head[0x230]; signed char on : 1; u8 rest[0x240 - 0x231]; } PlayerCam;
extern PlayerUnit g_00574DE0_units[];
extern PlayerCam g_005B4BC0_cams[];
#define PLAYER_UNITS g_00574DE0_units
#define PLAYER_CAMS g_005B4BC0_cams

/* 0x002BBF60, 0xC4 bytes, matching. Whether a player stands in the box (`lo`, `hi`). */
FILE_LOCAL int func_002BBF60(float *lo, float *hi)
{
    PlayerIndex k;

    for (k = 0; k < 2; k++) {
        if (PLAYER_CAMS[k].on) {
            if (!(PLAYER_UNITS[k].x < lo[0]) && !(hi[0] < PLAYER_UNITS[k].x) &&
                !(PLAYER_UNITS[k].z < lo[1]) && !(hi[1] < PLAYER_UNITS[k].z))
                break;
        }
    }
    return k != 2;
}

/* 0x002BFF70, 0x9C bytes, matching. The area box of object `param_1`'s zone (5000 around it). */
static int func_002BFF70(u8 *param_1)
{
    float lo[2];
    float hi[2];
    u8 *s = g_00796040 + param_1[10] * 0xC60;
    u8 *e = g_007991C0 + s[5] * 0x60;

    lo[0] = *(float *)(e + 0x30) - 5000.0f;
    lo[1] = *(float *)(e + 0x34) - 5000.0f;
    hi[0] = *(float *)(e + 0x38) + 5000.0f;
    hi[1] = *(float *)(e + 0x3C) + 5000.0f;
    return func_002BBF60(lo, hi);
}


/* The absolute value (inline assembly in the original). */
#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm {
        abs.s r, a
    }
    return r;
}

/* The same, not moved by the scheduler. */
static inline float f_abn(float a)
{
    float r;

    asm {
        .set noreorder
        abs.s r, a
        .set reorder
    }
    return r;
}
#else
float fabsf(float x);
#define f_abs(a) fabsf(a)
#define f_abn(a) fabsf(a)
#endif

/* 0x002BC2B0, 0xFC bytes, matching. Whether the moving object `b` has covered the distance of switch `a`
 * (s = v t + a t / 2 per frame count). */
int func_002BC2B0(u8 *a, int *b)
{
    float d;
    float t;
    float v;
    float acc;
    int fwd;
    int obj = b[0];

    if (a[3] == 0) {
        d = *(float *)(a + 4);
    } else {
        u8 *r = func_001FF140(*(u16 *)PS2_PTR((obj + 0x54)));

        d = *(float *)(r + 0x24) - *(float *)(r + 0x14);
    }
    t = *(float *)(b + 1);
    switch (((u8 *)b)[9]) {
    default:
        fwd = 0;
        break;
    case 0:
    case 2:
        fwd = 1;
        break;
    case 1:
    case 3:
        fwd = 0;
        break;
    }
    v = fwd ? *(float *)(a + 0x10) : *(float *)(a + 0x18);
    acc = fwd ? *(float *)(a + 0x14) : *(float *)(a + 0x1C);
    return f_abn(t * (0.0f + v + 0.5f * acc * t)) >= f_abn(d);
}

/* 0x002BC660, 0x1C bytes, matching. */
void func_002BC660(void *a, const void *b, int n)
{
    func_00118AC0(a, (u8 *)b, 0x30);
}

/* 0x002BC680, 0xEC bytes, matching. Stops object `b` when it has arrived (sound off, next state). */
int func_002BC680(u8 *a, int *b)
{
    typedef struct { u32 obj; u32 t; u8 b8, dir, sw; } Mover;
    Mover *m = (Mover *)b;
    int i;
    u8 *q;

    if (func_002BC2B0(a, b) != 0) {
        if (state_on(((u8 *)b)[9])) {
            i = 1;
        } else {
            i = 3;
            (PS2_LOADP(u8 *, b))[0x68] = 0;     /* (the original clears it only when going back) */
        }
        if (m->sw != 0xFF && (q = func_002BBF40(m->sw)) != 0) {
            func_002A5B10(*(u32 *)(q + 4));
            func_002BBF00(m->sw);
        }
        func_002BC110(PS2_LOADP(u8 *, b), a[i + 8]);
        return 1;
    }
    return 0;
}

/* 0x002BC770, 0x108 bytes, matching. Sets object `o` moving (`k`: 3 stop, 2 go, 1/0 along a path). */
int func_002BC770(u8 *o, u32 k, u32 s, u8 v)
{
    u8 *r = func_0027E660(o), *q;

    if (r != 0 && r[8] == s && r[10] != 0xFF && (q = func_002BBF40(r[10])) != 0) {
        func_002A5B10(*(u32 *)(q + 4));
        func_002BBF00(r[10]);
    }
    func_0027E6A0(o);
    switch ((u8)k) {
    case 0:
    case 1:
        func_0027E990(s, o, k);
        o[0x68] = v;
        return 1;
    case 2:
        o[0x68] = v;
        return 1;
    case 3:
        o[0x68] = 0;
        return 1;
    }
    return 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x002BC9B0, 0x3C bytes, matching. */
void func_002BC9B0(u8 *p)
{
    int k;

    for (k = 0; k < 4; k++) {
        p[0x10 + k * 0x30] = 0;
        p[0x11 + k * 0x30] = 3;
        p[0x21 + k * 0x30] = 0xFF;
    }
}
#pragma pop

/* 0x002BC9F0, 0x78 bytes, matching. Adds cell `c` to list `l` (21 at most) when it is in the area. */
int func_002BC9F0(short *c, int *l)
{
    if (func_00190C40((unsigned char *)(c), (PS2_LOADP(u8 *, l))[0x13]) != 0) {
        u16 n = *(u16 *)(l + 1);

        if (n == 0x15)
            return 0;
        ((u16 *)(l + 1))[n + 1] = *(u16 *)c;
        (*(u16 *)(l + 1))++;
    }
    return 1;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x002BCA70, 0x6C bytes. Builds the free list. */
void func_002BCA70(void)
{
    u8 *p;
    u32 k;

    func_00118850(g_00799920, 0x100);
    g_0045D5E8_SET(g_00799920);
    p = g_00799920;
    for (k = 0xF; k != 0; k--) {
        u8 *n = p + 0x10;
        PS2_STOREP(u8 *, p, n);
        p = n;
    }
    PS2_STOREP(u8 *, p, 0);
}
#pragma pop

/* ---- Moving stage objects: their switch records by map (0x007994E0, 0x20 bytes each), their
 * sounds and paths (parts of 0x002BCAE0-0x002BFD2C). ---- */

extern u8 g_00669D60[];
extern u8 g_007994E0_rows[][0x20];
extern u8 g_00799410_rows[4][0x10];
extern u8 g_00796040_rows[][0xC60];
extern u32 g_0045D5DC;
extern int g_0045D5CC, g_0045D5D0;

#define MAP_ID() (*(int *)(g_00669D60 + 0x58) != 2 ?                                        \
                  *(u32 *)(g_00669D60 + 0x74) :                                              \
                  *(u32 *)(g_00669D60 + 0x74 + *(int *)(g_00669D60 + 0x238) % 5 * 4))


/* Whether the object moves forward (its direction byte). */
#define FORWARD(b) (((u8 *)(b))[9] == 2 || ((u8 *)(b))[9] == 0)

/* 0x002BCAE0, 0x108 bytes, matching. Loads the map's switch records into `p` (falling heights). */
void func_002BCAE0(u8 *p, u8 *rec, u32 size)
{
    u32 n, k;

    for (n = size >> 5; n != 0; n--, rec += 0x20) {
        if (rec[0] == MAP_ID())
            func_00118AC0((unsigned int *)(p + rec[1] * 0x30 + 0x20), rec, 0x20);
    }
    for (k = 0; k < 4; k++, p += 0x30) {
        u8 *q = p + 0x10;

        if (p[0x21] == k) {
            float f = *(float *)(q + 0x2C) * 50.0f;

            *(float *)(q + 4) = f * 0.5f * f;
        }
    }
}

/* 0x002BDC40, 0xCC bytes, matching. Whether moving object `b` has covered its distance. */
int func_002BDC40(int *b)
{
    int fwd = state_on(((u8 *)b)[9]);
    u8 *r = func_0027F120((u8)func_001FF100(*(u16 *)PS2_PTR((b[0] + 0x54)), 10));
    u8 *g = g_007994E0_rows[r[0]];
    int back;

#ifdef SW2E_PC
    back = fwd ? 0 : 1;
#else
    back = (int)(fwd ? (void *)0 : (void *)1);
#endif
    return *(float *)(b + 1) * ((float *)(g + 8))[back] >= *(float *)(g + 4);
}

/* 0x002BDD10, 0x114 bytes, matching. Stops it when it arrives. */
int func_002BDD10(int *b)
{
    typedef struct { u32 obj; u32 t; u8 b8, dir, sw; } Mover;
    Mover *m = (Mover *)b;
    u8 *o, *g, *q;
    int i;

    if (func_002BDC40(b) != 0) {
        o = (u8 *)PS2_PTR(b[0]);
        g = g_007994E0_rows[func_0027F120((u8)func_001FF100(*(u16 *)(o + 0x54), 10))[0]];
        if (state_on(m->dir)) {
            i = 1;
        } else {
            o[0x68] = 0;
            i = 3;
        }
        if (m->sw != 0xFF && (q = func_002BBF40(m->sw)) != 0) {
            func_002A5B10(*(u32 *)(q + 4));
            func_002BBF00(m->sw);
        }
        func_002BC110(o, g[0x10 + i]);
        return 1;
    }
    return 0;
}

/* 0x002BE3A0, 0x78 bytes, matching. */
static inline int kind_ok_2BE3A0(u8 c)
{
    int r;

    switch (c) {
    case 0:
    case 2:
        r = 1;
        break;
    case 1:
    case 3:
        r = 0;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int func_002BE3A0(int k, int a, char c)
{
    return func_0027E5F0(k) != 0 || kind_ok_2BE3A0(c);
}

/* 0x002BE420, 0xC8 bytes, matching. */
int func_002BE420(int k, int a, char c)
{
    u8 *r = func_0027E5F0(k);
    int ok;

    if (r != 0 && r[10] == 0) {
        func_002BE350(r);
        func_002BBF00(r[0xB]);
        func_0027E610(k);
        r = 0;
    }
    switch ((u8)c) {
    case 0:
    case 2:
        ok = 1;
        break;
    case 1:
    case 3:
        ok = 0;
        break;
    default:
        ok = 0;
        break;
    }
    if (ok)
        return r != 0;
    return r == 0;
}

/* 0x002BEAE0, 0xE0 bytes. Loads the map's four path records. */
void func_002BEAE0(int *rec, u32 size)
{
    u8 *d;
    u32 n;
    int k;

    n = size >> 4;
    d = g_00799410_rows[0];
    g_0045D5DC = 0;
    k = 0;
    while (n != 0 && (unsigned long long)k < 4) {
        if ((u32)rec[0] == MAP_ID()) {
            func_00118AC0((unsigned int *)(d), (unsigned char *)(rec), 0x10);
            d += 0x10;
            k = ++g_0045D5DC;
        }
        rec += 4;
        n--;
    }
}

/* 0x002BEE30, 0xA4 bytes, matching. */
int func_002BEE30(int o, u8 *v, u8 k)
{
#ifndef SW2E_PC
    void *func_0027E8C0(int, unsigned char);   /* (a byte here) */
#endif
    u8 *r;

    func_0027E610(o);
    switch ((u8)k) {
    case 0:
    case 1:
        r = func_0027E8C0(o, k);
        if (r != 0) {
            r[10] = *v;
            return 1;
        }
        break;
    case 2:
    case 3:
        return 1;
    }
    return 0;
}

/* 0x002BFAB0, 0xDC bytes, matching. Moves the object's parts along their paths. */
void func_002BFAB0(float dt, u8 *o)
{
    u8 *r, *s, *b;
    float f;
    u32 n;
    u32 j;
    u16 *m;

    r = func_0027E660(o);
    s = g_00796040_rows[r[10]];
    b = func_001FF140((u16)func_001FF120(*(u16 *)(o + 0x54)));
    f = 1.0f - *(float *)(r + 4);
    j = 0;
    m = (u16 *)(b + 0x30);
    n = *(u16 *)(b + 4);

    for (; j < n; j++) {
        OBJ_MOVE(dt * f, o, *m, s + 0x60);
        m = (u16 *)func_001FF230((u8 *)m);
        s += 0x60;
    }
}

/* 0x002BFCC0, 0x6C bytes, matching. */
int func_002BFCC0(int k, u8 *data, u8 how)
{
#ifndef SW2E_PC
    void *func_0027E8C0(int, unsigned char);   /* (a byte here) */
#endif
    (void)data;
    switch (how) {
    case 0:
    case 2:
        func_0027E610(k);
        g_0045D5D0 = 0;
        g_0045D5CC = 0;
        return 1;
    case 1:
    case 3:
        return func_0027E8C0(k, how) != 0;
    }
    return 0;
}

/* ---- More stage object switches (parts of 0x002C1540-0x002C4AD4). ---- */

extern int g_00441EB0[];
extern u8 g_00795690[][0x40], g_00795610[][0x20];
extern u32 g_0045D5BC;
extern int *g_00412470[];
extern u8 g_0073E020[10];
#ifdef SW2E_PC
extern ps2ptr g_0045D5A0_a;
#define g_0045D5A0 ((u8 *)PS2_PTR(g_0045D5A0_a))
#define g_0045D5A0_SET(v) (g_0045D5A0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5A0;
#define g_0045D5A0_a (*(ps2ptr *)&g_0045D5A0)
#define g_0045D5A0_SET(v) (g_0045D5A0 = (v))
#endif

int func_002C33C0(u8 *o, int a);

/* 0x002C1540, 0xB4 bytes, matching. */
int func_002C1540(u8 *o, int a)
{
    u16 id = *(u16 *)(o + 0x54);
    int k = (u8)func_001FF100(id, 10);
    u8 t = func_001FF100(id, 2);

    if (g_00441EB0[t] != 0)
        return 0;
    if (func_0027F0C0(k) != 0 && func_0027F140(k) == 10)
        return 0;
    return func_002C33C0(o, a);
}

/* 0x002C2240, 0xA4 bytes, matching. */
int func_002C2240(int k, int a, char c)
{
    u8 *r = func_0027E5F0(k);
    int ok;

    if (r == 0)
        return 0;
    switch ((u8)c) {
    case 0:
    case 2:
        ok = 1;
        break;
    case 1:
    case 3:
        ok = 0;
        break;
    default:
        ok = 0;
        break;
    }
    if (ok == 0 || r[0xB] == 0)
        func_0027E610(k);
    return 1;
}

/* 0x002C2D80, 0xC8 bytes, matching. Loads the map's breakable object records. */
void func_002C2D80(int *rec, u32 size)
{
    u8 *d = g_00795690[0];
    u32 n = size >> 6;

    g_0045D5BC = 0;
    while (n--) {
        if ((u32)rec[0] == MAP_ID()) {
            func_00118AC0((unsigned int *)(d), (unsigned char *)(rec), 0x40);
            d += 0x40;
            g_0045D5BC++;
        }
        rec += 0x10;
    }
}

/* 0x002C3560, 0xB8 bytes, matching. Sets the state of object `o`'s effects. */
int func_002C3560(u8 *o, u32 k)
{
    u8 *b = func_001FF140(*(u16 *)(o + 0x54));
    u32 s = o[0x5A];
    u32 j;

    if (s < 0xFF) {
        for (j = 0; j < *(u16 *)(b + 2); j++) {
            u32 i = s + j;

            if ((u8)k == 3)
                func_002AF120(i);
            func_002AEE00(i, k);
        }
        return 1;
    }
    return 0;
}

/* 0x002C3AD0, 0x8C bytes, matching. Whether all the switches of group `k` are on (2) or not (3). */
static int func_002C3AD0(int k)
{
    int *l = g_00412470[k];

    if (l == 0)
        return 3;
    for (; *l < 0x1E; l++) {
        int c = 0;
        int v = *(volatile int *)l;      /* (the original reloads the entry) */

        if (v < 10)
            c = g_0073E020[v];
        if (c == 0)
            return 3;
    }
    return 2;
}

extern u8 g_0045D5B8[2];                 /* (small data) per player: the light group shown */

/* 0x002C37E0, 0x198 bytes, matching. Shows the state of the stage units standing on area `id` (one of
 * their cells, 0x001948A0) whose light group (their info byte 7, none: 0x28) is player `a`'s or
 * player `b`'s: state 2 when it is `b`'s, else 3 (0x002C3560). */
void func_002C37E0(int id, int a, int b)
{
    u8 *u = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x700001D0));
    u32 n, k;

    k = 0;
    n = func_00196A10();
    for (; k < n; k++, u += 0x70) {
        u32 g = func_001FF100(*(u16 *)(u + 0x54), 7) & 0xFF;
        int same, found, x, z;
        u8 *r;

        g = g == 0 ? 0x28 : g - 1;
        found = 0;
        same = g_0045D5B8[b] == g;
        if (g_0045D5B8[a] == g || same) {
            for (z = u[0x6D], r = u + 0x6C; z <= r[3] && !found; z++)
                for (x = r[0]; x <= r[2] && !found; x++)
                    if (id == (int)func_001948A0(u[0x60], x, z))
                        found = 1;
        }
        if (found)
            func_002C3560(u, (u8)(same ? 2 : 3));
    }
}

/* 0x002C3B60, 0xA0 bytes, matching. Map object kind handler (state): the switch group `*data`'s state
 * (0x002C3AD0); in event battles a group all on (or 0/2) also shows on the stage units. */
int func_002C3B60(int k, u8 *data)
{
    u8 id = data[0], s = (u8)func_002C3AD0(id);
    int on;

    switch (s) {
    case 0:
    case 2:
        on = 1;
        break;
    case 1:
    case 3:
        on = 0;
        break;
    default:
        on = 0;
        break;
    }
    if (on && (*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0)
        func_002C37E0(id, 0, 1);
    return s;
}

/* ---- Map object kind 7: light switches (groups of light entries, table 0x00412470) ---- */


/* 0x002C3980, 0x150 bytes, matching. Kind 7, after: the group's lights follow state `s` (3/1: the
 * switched ones back on, 0x002180F0; 2: the others off, 0x00218070; 0: the others fading,
 * 0x00217F40); whether the group exists. */
int func_002C3980(int k, u8 *data, char s)
{
    int *l = g_00412470[data[0]];

    if (l == 0)
        return 0;
    for (; *l < 0x1E; l++) {
        switch ((u8)s) {                 /* (each case reloads the entry) */
        case 0: {
            int v = *(volatile int *)l, c = 0;

            if (v < 10)
                c = g_0073E020[v];
            if (c == 0)
                func_00217F40(v);
            break;
        }
        case 2: {
            int v = *(volatile int *)l, c = 0;

            if (v < 10)
                c = g_0073E020[v];
            if (c == 0)
                func_00218070(v);
            break;
        }
        case 1:
        case 3: {
            int v = *(volatile int *)l, c = 0;

            if (v < 10)
                c = g_0073E020[v];
            if (c != 0)
                func_002180F0(v);
            break;
        }
        }
    }
    return 1;
}

/* 0x002C3650, 0x18C bytes, matching. Kind 7, each: `fn(k, arg)` for each stage unit standing on area
 * `*data` whose light group is the shown one (player 1's in event battles). */
int func_002C3650(u8 *data, u32 fn, u32 arg)
{
    u8 *u = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x700001D0));
    u32 n, k;
    int ev;

    k = 0;
    n = func_00196A10();
#ifdef SW2E_PC
    ev = (*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0;
#else
    ev = (int)((*(u32 *)(g_00669D60 + 0x200) & 0x100000) ? (void *)1 : (void *)0);
#endif
    for (; k < n; k++, u += 0x70) {
        u32 g = func_001FF100(*(u16 *)(u + 0x54), 7) & 0xFF;
        int found, x, z;
        u8 *r;

        g = g == 0 ? 0x28 : g - 1;
        if (*(volatile u8 *)&g_0045D5B8[ev] == g) {
            z = u[0x6D];
            r = u + 0x6C;
            found = 0;
            for (; z <= r[3] && !found; z++)
                for (x = r[0]; x <= r[2] && !found; x++)
                    if (data[0] == func_001948A0(u[0x60], x, z))
                        found = 1;
            if (found)
                ((int (*)(u32, u32))PS2_FUNC(fn))(k, arg);
        }
    }
    return 1;
}

/* 0x002C3C00, 0x158 bytes, matching. Kind 7, reset: object `k` back to state `v`: the switch group's
 * state (0x002C3AD0) is applied to the object when they differ (0x0027F160), and in event
 * battles shown on the stage units for the second view (0x002C37E0). */
void func_002C3C00(int k, u8 *data, char v)
{
    u8 id = data[0];
    u8 s = (u8)func_002C3AD0(id);

    if (state_on(v)) {
        if (!state_on(s))
            func_0027F160(k, v);
        if ((*(u32 *)(g_00669D60 + 0x200) & 0x100000) != 0)
            func_002C37E0(id, 1, 0);
    } else if (state_on(s)) {
        func_0027F160(k, v);
    }
}

/* 0x002C3E20, 0xC4 bytes, matching. Counts the stage objects of kind `*kind` that `fn` accepts. */
int func_002C3E20(char *kind, u32 fn, u32 a)
{
    int c;
    u8 *o;
    u32 k;
    u32 n;

    c = 0;
    o = PS2_GETP(u8 *, 0x700001D0);
    k = 0;
    n = func_00196A10();
    if (n != 0) do {
        u8 v = func_001FF100(*(u16 *)(o + 0x54), 10);

        if (v == *(u8 *)kind && ((int (*)(u32, u32))PS2_FUNC(fn))(k, a) != 0)
            c++;
        k++;
        o += 0x70;
    } while (k < n);
    return c;
}

#pragma push
#pragma opt_common_subs off
#pragma opt_dead_assignments off
#pragma opt_propagation off
/* 0x002C49D0, 0x108 bytes, matching. Whether object `o` is the current target switch (it becomes the
 * active one going forward). */
extern u8 g_004123A0[];                  /* +5 the current target, +0x10 the targets (0x30 bytes) */

int func_002C49D0(u8 *o, char c)
{
    u32 v;
    u8 *r;
    u32 i = g_004123A0[5];

    r = g_004123A0 + i * 0x30 + 0x10;
    r = !(r[0x11] == i) ? 0 : r;
    v = (u8)func_001FF100(*(u16 *)(o + 0x54), 7);
    if (v == 0)
        v = 0x28;
    else
        v = v - 1;
    if (r != 0 && v == r[0x14]) {
        if (state_on(c))
            g_0045D5A0_SET(o);
        else
            g_0045D5A0_SET(0);
        return 1;
    }
    return 0;
}
#pragma pop

/* ---- "For each stage unit concerned" handlers of the map object kinds (+0x14 of their table
 * at 0x0043FE40). `fn` and `arg` are a code address and a PS2 address (the caller's callback and
 * its argument), as the original passes them. The province walks keep them in a context. */

typedef struct {
    ps2ptr data;        /* +0x0 the object's data (byte 0: its province flag / bit) */
    ps2ptr fn;          /* +0x4 int fn(u32 unit, u32 arg) */
    u32 arg;            /* +0x8 */
    int count;          /* +0xC units for which fn said yes */
} EachCtx;

extern u32 g_0045D5C8;   /* (small data) the number of province flags */

int func_001904E0(int (*fn)(u16 *cell, void *a), void *a);

#define EACH_CALL(fn, k, a) (((int (*)(u32, u32))PS2_FUNC(fn))((k), (a)))

/* The units on the ground cells of the 10 x 10 block of province cell `cell` (a list per cell:
 * unit index, next), each once (bits at 0x700001E0). */
static inline void each_unit_of(u8 *cell, EachCtx *c)
{
    char sub[2];
    int bx, bz;
    int k;
    int x;
    int z;
    int row;
#ifndef SW2E_PC
    u32 func_00190DE0(char *, u8 *);   /* it leaves the part of func_00190D60 in v0 */

    k = func_00190DE0(sub, cell);
#else
    k = func_00190D60(cell);
    func_00190DE0(sub, cell);
#endif
    bx = (u8)sub[0] * 10;
    bz = (u8)sub[1] * 10;
    for (z = 0; z < 10; z++) {
        row = bz + z;
        for (x = 0; x < 10; x++) {
            u32 *n = (u32 *)PS2_PTR(func_001945E0(k, bx + x, row));
            for (; n != 0; n = (u32 *)PS2_PTR(n[1])) {
                u32 u = n[0];
                u8 *b = (u8 *)PS2_PTR(0x700001E0) + (u >> 3);
                u8 bit = 1 << (u & 7);

                if ((bit & *b) != 0)
                    continue;
                *b |= bit;
                if (EACH_CALL(c->fn, u, c->arg) != 0)
                    c->count++;
            }
        }
    }
}

/* The province flag table (0x00796000). */
#ifdef SW2E_PC
#define PROVINCE_FLAG_TABLE ((u32 *)PS2_PTR(0x00796000))
#else
extern u32 g_00796000[];
#define PROVINCE_FLAG_TABLE g_00796000
#endif

/* 0x002C12C0, 0x188 bytes, matching. Province walk of 0x002C1260: the provinces with the object's flag
 * (table 0x00796000 by its data byte). */
int func_002C12C0(u16 *cell, EachCtx *c)
{
    func_001185B0((void *)PS2_PTR(0x700001E0), 0x50);
    if (func_00190CD0((u8 *)cell, PROVINCE_FLAG_TABLE[*(u8 *)PS2_PTR(c->data)]) != 0)
        each_unit_of((u8 *)cell, c);
    return 1;
}

/* 0x002C1260, 0x54 bytes, matching. Calls fn for each unit in the provinces of the object's flag. */
int func_002C1260(u8 *data, u32 fn, u32 arg)
{
    EachCtx c;

    if (*data < g_0045D5C8) {
        c.count = 0;
        c.data = PS2_ADDR(data);
        c.fn = fn;
        c.arg = arg;
        func_001904E0((int (*)(u16 *, void *))func_002C12C0, &c);
        return c.count;
    }
    return 0;
}

/* 0x002C1880, 0x160 bytes, matching. Province walk of 0x002C1830: the provinces with bit `data[0]`. */
int func_002C1880(u16 *cell, EachCtx *c)
{
    if (func_00190C40((u8 *)cell, *(u8 *)PS2_PTR(c->data)) != 0)
        each_unit_of((u8 *)cell, c);
    return 1;
}

/* 0x002C1830, 0x48 bytes, matching. Calls fn for each unit in the provinces with bit data[0]. */
int func_002C1830(u8 *data, u32 fn, u32 arg)
{
    EachCtx c;

    c.count = 0;
    c.data = PS2_ADDR(data);
    c.fn = fn;
    c.arg = arg;
    func_001185B0((void *)PS2_PTR(0x700001E0), 0x50);
    func_001904E0((int (*)(u16 *, void *))func_002C1880, &c);
    return c.count;
}

/* ---- Map object kind 26 (handlers in the table at 0x0043FE40): one record per object id from
 * the pool of 0x002C3D90 (+1 its state, +2 a flag; 0x002C3E00 frees it). `how` 0/2 opens,
 * 1/3 closes. ---- */

#define how_opens(how) state_on(how)

#ifdef SW2E_PC
extern ps2ptr g_0045D5A8_a;                   /* (small data) the free list */
#define g_0045D5A8 ((u8 *)PS2_PTR(g_0045D5A8_a))
#define g_0045D5A8_SET(v) (g_0045D5A8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5A8;
#define g_0045D5A8_a (*(ps2ptr *)&g_0045D5A8)
#define g_0045D5A8_SET(v) (g_0045D5A8 = (v))
#endif
extern u8 g_0045D5B0[8];

/* 0x002C3DC0, 0x3C bytes, matching. The record of kind `k` (0: none). */
static u8 *func_002C3DC0(int k)
{
    int n = 1;
    u8 *p = g_0045D5B0;

    while (n--) {
        if (*p == k)
            return p;
    }
    return 0;
}

/* 0x002C3D90, 0x2C bytes, matching. Takes an entry for `v` (0 when none is left). */
static u8 *func_002C3D90(u8 v)
{
    u8 *p = g_0045D5A8;

    if (p == 0)
        return 0;
    g_0045D5A8_SET(PS2_LOADP(u8 *, (p + 4)));
    p[0] = v;
    p[1] = 0;
    return p;
}

/* 0x002C3E00, 0x20 bytes, matching. Gives entry `p` back. */
static void func_002C3E00(u8 *p)
{
    if (p != 0) {
        p[0] = 0;
        PS2_STOREP(u8 *, (p + 4), g_0045D5A8);
        g_0045D5A8_SET(p);
    }
}

/* 0x002C3EF0, 0x98 bytes, matching. Before: opening takes a record, closing clears its flag. */
int func_002C3EF0(int k, u8 *data, int how)
{
    u8 *r = func_002C3DC0(data[0]);

    if (how_opens(how)) {
        if (r == 0)
            r = func_002C3D90(data[0]);
    } else if (r != 0) {
        r[2] = 0;
    }
    return r != 0;
}

/* 0x002C3F90, 0x98 bytes, matching. After: a record left in state 0 is freed; whether the record is there
 * (opening) or gone (closing). */
int func_002C3F90(int k, u8 *data, int how)
{
    u8 *r = func_002C3DC0(data[0]);

#ifdef SW2E_PC
    if (r != 0 && r[1] == 0) {          /* (the original reads r[1] even for none) */
#else
    if (r[1] == 0) {
#endif
        func_002C3E00(r);
        r = 0;
    }
    if (how_opens(how))
        return r != 0;
    return r == 0;
}

/* 0x002C4030, 0x1E8 bytes, matching. */
int func_002C4030(u8 *u, int param_2)
{
    u8 k = param_2;
    u8 *c = func_002C3DC0((u8)func_001FF100(*(u16 *)(u + 0x54), 10));
    int side;
    int d;

    switch (k) {
    case 0:
    case 2:
        side = 1;
        break;
    case 1:
    case 3:
        side = 0;
        break;
    default:
        side = 0;
        break;
    }
    if (side) {
        if ((u[0x69] & 1) != 0)
            return 0;
    } else if ((u[0x69] & 1) == 0) {
        return 0;
    }
    switch (k) {
    case 0:
    case 2:
        if (func_002C33C0(u, 2) != 0) {
            c[1]++;
            return 1;
        }
        return 0;
    case 1:
        d = c[1] - c[2];
        if (d < 0)
            return 0;
        if (d == 0)
            return 0;
        if (d != 0) {
            g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
            d = (g_7000015C >> 0x10 & 0xFFFF) % d;
        } else {
            d = 0;
        }
        if (d != 0) {
            c[2]++;
            return 0;
        }
    case 3:
        if (func_002C33C0(u, 3) != 0) {
            c[1]--;
            c[2] = c[1];
            return 1;
        }
        return 0;
    }
    return 0;
}

/* 0x002C4220, 0x30 bytes, matching. */
u8 func_002C4220(int a, u8 *p)
{
    u8 *r = func_002C3DC0(*p);

    if (r == 0)
        return 0;
    return r[1];
}

/* 0x002C4250, 0x68 bytes, matching. Reset: state `v` (0 frees the record). */
void func_002C4250(int k, u8 *data, u8 v)
{
    u8 *r = func_002C3DC0(data[0]);

    if (v == 0) {
        if (r != 0)
            func_002C3E00(r);
    } else {
        if (r == 0)
            r = func_002C3D90(data[0]);
        if (r != 0)
            r[1] = v;
    }
}

/* ---- Small map object handlers (table 0x0043FE40) the analysis had not found as functions ---- */

extern int g_0045D5C0, g_0045D5C4, g_0045D5D8;   /* (small data) */

/* 0x002BFCB0, 0xC bytes, matching. Kind 15, before: whether g_0045D5D8 is set. */
int func_002BFCB0(int k, u8 *data, int how)
{
    return g_0045D5D8 != 0;
}

/* 0x002C2100, 0x8 bytes, matching. Kind 18, event: keeps `v` (low byte of g_0045D5C4). */
void func_002C2100(int k, u8 *data, int v)
{
    *(u8 *)&g_0045D5C4 = (u8)v;
}

/* 0x002C2120, 0x8 bytes, matching. Kind 18, reset: the same. */
void func_002C2120(int k, u8 *data, u8 v)
{
    *(u8 *)&g_0045D5C4 = v;
}

/* 0x002C2110, 0x8 bytes, matching. Kind 18, state: the kept value. */
int func_002C2110(int k, u8 *data)
{
    return *(u8 *)&g_0045D5C4;
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#else
extern u8 *g_0045D2F0;
#endif
extern u8 g_0073DC98[];                  /* the gates' open bits */

#pragma push
#pragma opt_propagation off
/* 0x002C1600, 0x84 bytes, matching. Kind 16, state: whether the map's gate owned by `*data`
 * (+0xB of the 12-byte gate records, map +0x10C, count +0x10A) is open (its bit at 0x0073DC98). */
int func_002C1600(int k, u8 *data)
{
    int i;
    u8 *map = g_0045D2F0, *g;
    u32 n;

    i = 0;
    n = map[0x10A];
    if (n != 0) {
        g = (u8 *)PS2_PTR(*(u32 *)(map + 0x10C));
        do {
            if (g[0xB] == data[0]) {
                u32 v = g_0073DC98[i >> 3];

                return (v & (u8)(1 << (i % 8))) != 0;
            }
            i++;
            g += 0xC;
        } while ((u32)i < n);
    }
    return 0;
}
#pragma pop

/* 0x002C25A0, 0xC bytes, matching. Kind 20, before: clears g_0045D5C0. */
int func_002C25A0(int k, u8 *data, int how)
{
    g_0045D5C0 = 0;
    return 1;
}

/* 0x002C3500, 0x38 bytes, matching. Kind 10, step of an action record (owner, time): done once its time
 * reaches 1 (the owner's +0x68 cleared). */
int func_002C3500(u8 *a)
{
    if (*(float *)(a + 4) >= 1.0f) {
        ((u8 *)PS2_PTR(*(u32 *)a))[0x68] = 0;
        return 1;
    }
    return 0;
}

/* 0x002C43C0, 0x114 bytes. Kind 28, for each unit: the units whose kind byte 10 is set in the
 * object's bit set (32 bytes at 0x007954A0 + (data[0] + 2) * 0x20). */
#pragma push
#pragma opt_propagation off
int func_002C43C0(u8 *data, u32 fn, u32 arg)
{
#ifndef SW2E_PC
    extern u8 g_007954A0[];
#endif
    int c;
    u8 *o;
    u32 k;
    u32 n;

    c = 0;
    o = PS2_GETP(u8 *, 0x700001D0);
    k = 0;
    n = func_00196A10();
#ifdef SW2E_PC
    data = (u8 *)PS2_PTR(0x007954A0) + (data[0] + 2) * 0x20;
#else
    data = g_007954A0 + (data[0] + 2) * 0x20;
#endif
    if (n != 0) do {
        u32 b = func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF;
        int hit;

        if (b == 0)
            hit = 0;
        else
        {
            int v, m;

            v = data[b >> 3];
            m = 1 << (int)b % 8;
            hit = (m & v) != 0;
        }
        if (hit && EACH_CALL(fn, k, arg) != 0)
            c++;
        k++;
        o += 0x70;
    } while (k < n);
    return c;
}
#pragma pop

float sqrtf(float x);                    /* (VU0 vsqrt) */

/* ---- Gate objects (map object kind 0): their apply handler and its sounds ---- */

/* 0x002BDE30, 0x1BC bytes, matching. Gates (kind 0), apply: stops the gate's sound slot, then `how`
 * 0 opens (state 4) and 1 shuts it with an action record and the sound of byte +0x10 / +0x12 of
 * its record at 0x007994E0; 2 and 3 set it open / shut at once. */
int func_002BDE30(u8 *u, int how)
{
    u8 *d = func_0027F120(func_001FF100(*(u16 *)(u + 0x54), 10) & 0xFF);
    u8 *a = (u8 *)func_0027E660(u);
    u8 *rec;

    if (a != 0 && a[8] == 0 && a[10] != 0xFF) {
        u8 *e = func_002BBF40(a[10]);

        if (e != 0) {
            func_002A5B10(*(u32 *)(e + 4));
            func_002BBF00(a[10]);
        }
    }
    rec = g_007994E0_rows[d[0]];
    func_0027E6A0(u);
    switch (how & 0xFF) {
    case 0:
        func_0027E730(u, 0);
        a = (u8 *)func_0027E990(0, u, how);
        if (a == 0)
            return 0;
        u[0x68] = 4;
        a[10] = (u8)func_002BC110(u, rec[0x10]);
        return 1;
    case 1:
        func_0027E730(u, 1);
        a = (u8 *)func_0027E990(0, u, how);
        if (a == 0)
            return 0;
        a[10] = (u8)func_002BC110(u, rec[0x12]);
        return 1;
    case 2:
        func_0027E730(u, 0);
        u[0x68] = 4;
        return 1;
    case 3:
        func_0027E730(u, 1);
        u[0x68] = 0;
        return 1;
    }
    return 0;
}

/* 0x002BDFF0, 0x24 bytes, matching. */
void func_002BDFF0(float f, u8 *a)
{
    func_002BC3B0(f, g_007994B0, a);
}

/* 0x002BE020, 0x2C bytes, matching. */
void func_002BE020(const u8 *a, int b)
{
    func_002BC660(g_007994B0, (const void *)a, b);
}

/* 0x002BE050, 0x24 bytes, matching. */
void func_002BE050(u8 *a)
{
    func_002BC680(g_007994B0, (int *)a);
}

/* 0x002BE080, 0x60 bytes, matching. Map object kind handler (apply, called through the kind table with
 * unit `u`): whether 0x002BC770 lets it through, then 0x002BC880. */
int func_002BE080(u8 *u, int b)
{
    if (func_002BC770(u, b, 1, 5) != 0)
        return func_002BC880(PS2_ADDR(g_007994B0), PS2_ADDR(u), b);
    return 0;
}

/* 0x002BE0E0, 0x24 bytes, matching. */
void func_002BE0E0(float f, u8 *a)
{
    func_002BC3B0(f, g_00799480, a);
}

/* 0x002BE110, 0x2C bytes, matching. */
void func_002BE110(const u8 *a, int b)
{
    func_002BC660(g_00799480, (const void *)a, b);
}

/* 0x002BE140, 0x24 bytes, matching. */
void func_002BE140(u8 *a)
{
    func_002BC680(g_00799480, (int *)a);
}

/* 0x002BE170, 0x60 bytes, matching. */
int func_002BE170(u8 *a, int b)
{
    if (func_002BC770(a, b, 2, 6) != 0)
        return func_002BC880(PS2_ADDR(g_00799480), PS2_ADDR(a), b);
    return 0;
}

/* 0x002BE1D0, 0x24 bytes, matching. */
void func_002BE1D0(float f, u8 *a)
{
    func_002BC3B0(f, g_00799450, a);
}

/* 0x002BE200, 0x2C bytes, matching. */
void func_002BE200(const u8 *a, int b)
{
    func_002BC660(g_00799450, (const void *)a, b);
}

/* 0x002BE230, 0x24 bytes, matching. */
void func_002BE230(u8 *a)
{
    func_002BC680(g_00799450, (int *)a);
}

/* 0x002BE260, 0x60 bytes, matching. */
int func_002BE260(u8 *a, int b)
{
    if (func_002BC770(a, b, 4, 7) != 0)
        return func_002BC880(PS2_ADDR(g_00799450), PS2_ADDR(a), b);
    return 0;
}

/* 0x002BEEE0, 0x24 bytes, matching. */
void func_002BEEE0(float f, u8 *a)
{
    func_002BC3B0(f, g_007993E0, a);
}

/* 0x002BEF10, 0x2C bytes, matching. */
void func_002BEF10(const u8 *a, int b)
{
    func_002BC660(g_007993E0, (const void *)a, b);
}

/* 0x002BEF40, 0x24 bytes, matching. */
void func_002BEF40(u8 *a)
{
    func_002BC680(g_007993E0, (int *)a);
}

/* 0x002BEF70, 0x60 bytes, matching. */
int func_002BEF70(u8 *a, int b)
{
    if (func_002BC770(a, b, 11, 9) != 0)
        return func_002BC880(PS2_ADDR(g_007993E0), PS2_ADDR(a), b);
    return 0;
}

/* 0x002B9D70, 0x44 bytes, matching. */
void func_002B9D70(int t)
{
#ifdef SW2E_PC
    func_00375C20(0, t, 0x4A, (int)PS2_ADDR(g_00412290), 7);
#else
    func_00375C20(0, t, 0x4A, g_00412290, 7);
#endif
    func_00376100(g_00412294[0], -1, -1);
}

/* 0x002BAF70, 0x20 bytes, matching. */
void func_002BAF70(float f, u8 *p)
{
    float *v = (float *)(PS2_LOADP(u8 *, (p + 0x110)) + 0x24);

    *v = *(float *)(p + 0x120) * f + *v + 0.0f;
}

/* 0x002BBD00, 0x8C bytes, matching. Counts the stage units passing `fn`. */
int func_002BBD00(u8 *a, u32 fn, u32 b)
{
    int c = 0;
    u32 k = 0, n = func_00196A10();

    for (; k < n; k++) {
        if (((int (*)(u32, u32))PS2_FUNC(fn))(k, b) != 0)
            c++;
    }
    return c;
}

/* 0x002BBD90, 0x1C bytes, matching. */
void func_002BBD90(int k)
{
    func_0027F160(k, 3);
}

/* 0x002BBE70, 0x40 bytes, matching. Chains the free effect slots. */
void func_002BBE70(void)
{
    u8 *p;
    int n;

#ifdef SW2E_PC
    g_0045D5E4_SET(g_00799520[0]);
    p = g_00799520[0];
#else
    p = g_0045D5E4 = g_00799520[0];
#endif
    n = 0x20;
    while (--n != 0) {
        PS2_STOREP(u8 *, p, p + 0x20);
        p += 0x20;
    }
    PS2_STOREP(u8 *, p, 0);
}

/* 0x002BCBF0, 0x10 bytes, matching. */
int func_002BCBF0(u8 *p, u8 *q)
{
    p[5] = *q;
    return 1;
}

/* 0x002BD730, 0x1C bytes, matching. */
void func_002BD730(u8 *p, u8 *q, u32 v)
{
    ((u8 (*)[0x30])p)[*q][0x11] = v;
}

/* 0x002BD750, 0x1C bytes, matching. */
u8 func_002BD750(u8 *p, u8 *q)
{
    return ((u8 (*)[0x30])p)[*q][0x11];
}

/* 0x002BD820, 0x34 bytes, matching. */
void func_002BD820(const u8 *src, u32 n)
{
    g_0045D5E0 = n >> 5;
    func_00118AC0((unsigned int *)(g_007994E0), (u8 *)src, n);
}

/* 0x002BEFD0, 0x28 bytes, matching. */
void func_002BEFD0(const u8 *src)
{
    func_00118AC0((unsigned int *)(g_007993A0_bytes), (u8 *)src, 0x40);
}

/* 0x002BF000, 0x50 bytes, matching. A rise then fall curve. */
float func_002BF000(float f)
{
    if (f < (*g_007993C4) / (*g_007993CC))
        return (*g_007993CC) * f;
    return (*g_007993C4) + 0.0f - (*g_007993C8) * (f - (*g_007993C4) / (*g_007993CC));
}

/* 0x002BF990, 0x4C bytes, matching. Chains the four 0xC60-byte object slots. */
void func_002BF990(void)
{
    u8 *p;

    func_00118850(g_00796040, 0x3180);
#ifdef SW2E_PC
    g_0045D5D4_SET(g_00796040);
    p = g_00796040;
#else
    p = g_0045D5D4 = g_00796040;
#endif
    PS2_STOREP(u8 *, p, p + 0xC60);
    *(int *)(p + 0x2520) = 0;
    PS2_STOREP(u8 *, (p + 0xC60), p + 0x18C0);
    PS2_STOREP(u8 *, (p + 0x18C0), p + 0x2520);
}

/* Callees not in sw2e_protos.h (arguments as the machine code reads them). */
void func_001FF310(float m[4][4], u8 *n);                 /* stage_nodes.c: a node's matrix */
void func_002BBDB0(u8 *o, float *m, float f);             /* draws o with its matrix times m */
void func_002BAE40(float dt, u8 *body);                   /* steps a falling body */
int func_002BAF90(float dt, u8 *body, float *contact);    /* its collision; 1 on a hit */
void func_002BB490(u8 *body, u8 *o);                      /* o's matrix from the body */
void func_002BBA20(float *m, float *src, float *rot);     /* turns a matrix by a rotation vector */
float sqrtf(float x);
void vu0_rotate(float out[4][4], float in[4][4], float angle);   /* VU0 micro subroutine 0x70 */

/* This file's functions used before their definition. */
int func_002C0010(u8 *a);
int func_002C0400(u8 *a);
void func_002C0750(u8 *a);
void func_002C0980(u8 *a, float *hit, float *push);
void func_002C0C80(u8 *a);

#define SPAD_M ((float (*)[4])PS2_PTR(0x70000000))       /* (scratchpad) the base matrix */
#define SPAD_ZERO ((float *)PS2_PTR(0x700000C0))         /* (scratchpad) the zero vector */
#define OBJ(a) ((u8 *)PS2_PTR(*(u32 *)(a)))               /* an action record's object */
/* The players' views (0x240 bytes; bit 0 of +0x230: in play) and the units (position +0x40). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
typedef struct {
    u8 head[0x230];
    signed char on : 1;
    u8 rest[0x240 - 0x231];
} FieldCam;
typedef struct {
    u8 head[0x40];
    float pos[4];
    u8 rest[0x630 - 0x50];
} FieldUnit;
extern FieldCam g_005B4BC0[];
extern FieldUnit g_00574DE0[];
#define PLAYER_IN(i) (g_005B4BC0[i].on)
#define UNIT_AT(i) (g_00574DE0[i].pos)
extern u8 g_00796040[], g_007991C0[];
extern int g_0045D5CC, g_0045D5D0, g_0045D5D4_int;          /* (small data) */
#define HID_REC(k) (g_00796040 + (k) * 0xC60)
#define HID_KIND(k) (g_007991C0 + (k) * 0x60)
#define HID_HEAD (*(u32 *)&g_0045D5CC)                   /* (small data) the placed list */
#define HID_COUNT g_0045D5D0
#define HID_FREE (*(u32 *)&g_0045D5D4_int)
/* A bridge's full swing time (0x007993C4 / 0x007993CC + 0x007993C4 / 0x007993C8). */
#define CYCLE (g_007993C4[0] / g_007993CC[0] + g_007993C4[0] / g_007993C8[0])
#define SND_POS g_00441EE0
extern float g_007993C4[], g_007993C8[], g_007993CC[], g_007993D4[], g_007993D8[];   /* bridge times */
extern float g_00441EE0[];                                 /* the bridge sound's position */

extern u8 g_007993D0[], g_00799410[], g_007994E0[], g_00441F00[];
extern float g_007993A0[], g_007993B0[];                   /* the bridge: its pivot, its angles */
extern const float g_00441ED0[];                           /* the gate leaves' directions */
extern const u32 g_00412C60[];                             /* object kinds: bit 0 can be hit */
extern u32 g_0045D2FC;                                     /* (small data) the ball models */
typedef struct {
    u8 b[0x48];
} Model48;
typedef struct {
    u8 head[0x10];
    Model48 m[1];
} ModelTable;

/* Ball model `k`. */
static inline u8 *ball_model(int k)
{
    Model48 *m = ((ModelTable *)PS2_PTR(g_0045D2FC))->m;

    return (u8 *)&m[k];
}

typedef struct {
    u32 id[2];
} PartIds;

/* A broken object's piece. */
typedef struct {
    float m[4][4];
    float vel[4];                    /* +0x40 */
    float spin[4];                   /* +0x50 */
} Piece;

/* A record of a hidden object (see the top of the file). */
typedef struct {
    u8 head[0x60];
    Piece piece[32];                 /* +0x60 */
} HidRec;

/* A ground question (0x001F2BF0): the point, then the height and the normal under it. */
typedef struct {
    ps2ptr pos;
    u32 f04[3];
    float y;                         /* +0x10 */
    float f14[7];
    float normal[4];                 /* +0x30 */
} GroundAt;

/* A falling body (0x002BAE40). */
typedef struct {
    u8 work[0x110];
    ps2ptr state;                    /* +0x110 */
    ps2ptr box;                      /* +0x114 */
    ps2ptr mat;                      /* +0x118 */
    ps2ptr cls;                      /* +0x11C */
    float gravity;                   /* +0x120 */
    int f124;
    int f128;
    int f12c;
} FallBody;


static inline float back(float a, float lim)
{
    if (!(f_abs(a) <= f_abs(lim)))
        return 0.0f;
    return a + lim;
}
#ifndef SW2E_PC
/* m4_mul with its arguments in the usual order (this file's OUT_LAST reverses the shared one's). */
static inline void m4_mul_out(void *out, const void *a, const void *b)
{
    const void *c = b;

    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(c)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi c, c, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_out(out, a, b) m4_mul(out, a, b)
#endif

/* out = m turned about y by `a`. */
static inline void turn_y(void *out, const void *m, float a)
{
    m4_turn_y(out, m, a);
}

/* The way (0x00799340) the falling bodies keep to: its points (x, z). */
typedef struct {
    u32 f00[3];
    u32 count;
    float p[64][2];                  /* +0x10 */
} Way;
extern Way g_00799340;
#define WAY g_00799340

/* A bridge's full swing time. */
static inline float swing_time(void)
{
    float up = g_007993C4[0] / g_007993CC[0];

    return up + g_007993C4[0] / g_007993C8[0];
}

/* The frame's time step. */
static float frame_step(void)
{
    return func_0027F2B0();
}

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* The sound of an object's kind from its info byte 8 (0xFF: none). */
static inline int kind_sound(int s)
{
    if (s <= 0)
        return 0xFF;
    if (s < 0x30)
        return s + 0x6FF;
    if (s < 0x78)
        return s + 0x1D0;
    if (s < 0x84)
        return s + 0x588;
    return 0xFF;
}

/* Whether an action argument opens (2 or 0) rather than closes (3 or 1). */
static inline int opens(u8 c)
{
    switch (c) {
    case 0:
    case 2:
        return 1;
    case 1:
    case 3:
        return 0;
    }
    return 0;
}

/* 0x002BD860, 0x3D8 bytes, matching. Map object draw handler (table 0x00412490 slot 4): a two-leaf gate.
 * Each of the first two parts of object `o`'s kind is turned about Y by the opening (the
 * action's time times the speed of record 0x007994E0, at most its +4 width; the closing way
 * counts down) times the leaf's direction (0x00441ED0), placed by its node matrix and the
 * object's matrix, lowered by the opening share of its stage unit's height (0x00207DC0 +0x18 -
 * +8), and drawn with strength `f`. Then the object's effects get state 1 (bit 0x20) or 2. */
void func_002BD860(float f, u8 *o)
{
    u8 *r = (u8 *)func_0027E660(o);
    PartIds ids = {0};
    u8 *d = g_007994E0 + func_0027F120(func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF)[0] * 0x20;
    float mm[4][4], t[4][4], dist, ratio;
    u8 *b, *m, *u;
    u32 n, j;
#ifndef SW2E_PC
    void func_001FD4B0(u8 *o, u32 part, void *m, float f);   /* (the original sees the float last) */
#define DRAW_PART(o, part, m, f) func_001FD4B0(o, part, m, f)
#else
#define DRAW_PART(o, part, m, f) func_001FD4B0(f, PS2_ADDR(o), part, PS2_ADDR(m))
#endif

    if (r == 0) {
        dist = *(float *)(d + 4);
        ratio = 1.0f;
    } else {
        int fwd = opens(r[9]);
        float v = *(float *)(r + 4) * ((float *)(d + 8))[fwd ? 0 : 1];

        if (fwd) {
            dist = f_min(v, *(float *)(d + 4));
        } else {
            float left = *(float *)(d + 4) - v;

            dist = f_max(left, 0.0f);
        }
        ratio = dist / *(float *)(d + 4);
    }
    b = func_001FF140(*(u16 *)(o + 0x54));
    n = *(u16 *)(b + 4);
    for (j = 0, m = b + 0x30; j < n && j < 2; j++) {
        ids.id[j] = *(u16 *)m;   /* (never read) */
        m = func_001FF230(m);
    }
    for (j = 0, m = b + 0x30; j < n && j < 2; j++) {
        u = func_00207DC0(*(u16 *)m);
        if (j < 2)
            turn_y(t, SPAD_M, dist * g_00441ED0[j]);
        else
            m4_unit(t);
        func_001FF310(mm, m);
        m4_mul_out(mm, mm, t);
        if (u != 0)
            mm[3][2] = 0.0f + mm[3][2] - ratio * (*(float *)(u + 0x18) - *(float *)(u + 8));
        m4_mul_out(mm, o, mm);
        DRAW_PART(o, *(u16 *)m, mm, f);
        m = func_001FF230(m);
    }
    if ((o[0x69] & 0x10) == 0 && o[0x5A] < 0xFFu) {
        u32 s = o[0x5A];
        int how = (o[0x69] & 0x20) != 0 ? 1 : 2;

        for (j = 0; j < *(u16 *)(b + 2); j++)
            func_002AEE90(f, s + j, how);
    }
}

/* 0x002BE4F0, 0x12C bytes, matching. Map object kind 3 step (table 0x0043FE40 +0x18): the action's sound
 * (slot a[11]) plays while a player's unit is within 5000 of it, else stops. 0. */
int func_002BE4F0(u8 *a)
{
    u8 *q = func_002BBF40(a[0xB]);
    PlayerIndex i;

    for (i = 0; i < 2; i++) {
        if (PLAYER_IN(i) && v_dist(UNIT_AT(i), q + 0x10) < 5000.0f)
            break;
    }
    if (i == 2)
        func_002BE350(a);
    else
        func_002BE2C0(a, SND_POS);
    return 0;
}

/* 0x002BE620, 0x35C bytes, matching. Map object kind 3 apply (table 0x0043FE40 +0x1C): sets object `o`'s
 * effects to `how`; when its kind has a sound (0x001FF100 field 8: 1-0x2F -> +0x6FF, 0x30-0x77
 * -> +0x1D0, 0x78-0x83 -> +0x588), opening takes an action record and a sound slot if there is
 * none, then the sound source moves to the mean position of the open objects sharing it (closing
 * takes `o` back out of the mean). 1. */
int func_002BE620(u8 *o, u32 how)
{
    int snd, off, w;
    u32 id = *(u16 *)(o + 0x54);
    u8 *r, *q;
    float sum[4], n;
    u32 c;

    snd = kind_sound(func_001FF100(id, 8) & 0xFF);
    func_002C3560(o, how);
    if (snd != 0xFF) {
        func_001FF140(id);
        id = func_001FF100(id, 10) & 0xFF;
        r = (u8 *)func_0027E5F0(id);
        if (r == 0 && opens(how)) {
            r = (u8 *)func_0027E8C0(id, how);
            if (r != 0) {
                u8 slot = func_002BBEB0();

                if (slot == 0xFF) {
                    func_0027E610(id);
                    r = 0;
                } else {
                    q = func_002BBF40(slot);
                    r[10] = 0;
                    r[11] = slot;
                    *(int *)(q + 4) = 0x107;
                }
            }
        }
        if (r != 0) {
            q = func_002BBF40(r[0xB]);
            off = o[0x69] & 8;
            if (opens(how)) {
                *(short *)(q + 8) = snd;
                if (off == 0) {
                    r[10]++;
                    c = r[10];
                    w = c - 1;
                    v4_scale(sum, q + 0x10, (float)w);
                    v4_add(sum, sum, o + 0x30);
                    n = c;   /* (not used) */
                    v4_div(q + 0x10, sum, (float)c);
                }
            } else if (off != 0) {
                r[10]--;
                c = r[10];
                if ((int)c > 0) {
                    w = c + 1;
                    v4_scale(sum, q + 0x10, (float)w);
                    v4_sub(sum, sum, o + 0x30);
                    n = c;   /* (not used) */
                    v4_div(q + 0x10, sum, (float)c);
                }
            }
        }
    }
    return 1;
}

/* |x| (inline assembly in the original, not moved by the scheduler). */
#ifndef SW2E_PC
static inline float f_abs_v(float x)
{
    asm volatile { abs.s x, x }
    return x;
}
#else
#define f_abs_v(x) fabsf(x)
#endif

/* 0x002BE980, 0x158 bytes, matching. Map object draw handler (table 0x00412490 slot 8): a lift. Object `o`
 * is drawn (0x002BBDB0, strength `f`) raised by y: from record 0x00799410 (+4 the travel, +8 the
 * up speed, +0xC the down speed) and the action's time; open without an action: the full travel;
 * closed without one: 0 (and o[0x68] cleared). */
void func_002BE980(float f, u8 *o)
{
    int open = o[0x69] & 8;
    u32 k = func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF;
    u8 *r = (u8 *)func_0027E5F0(k);
    u8 *d = g_00799410 + func_0027F120(k)[0] * 0x10;
    float a, y, v[4], m[4][4];

    if (r == 0) {
        if (open) {
            y = *(float *)(d + 4);
        } else {
            y = 0.0f;
            o[0x68] = 0;
        }
    } else if (open) {
        y = *(float *)(r + 4) * *(float *)(d + 8);
        if (!(f_abs_v(y) <= f_abs_v(*(float *)(d + 4))))
            y = *(float *)(d + 4);
    } else {
        a = *(float *)(r + 4) * *(float *)(d + 0xC);
        if (!(f_abs_v(a) <= f_abs_v(*(float *)(d + 4))))
            y = 0.0f;
        else
            y = a + *(float *)(d + 4);
    }
    v[0] = 0.0f;
    v[1] = y;
    v[2] = 0.0f;
    v[3] = 1.0f;
    m4_move(m, SPAD_M, v);
    func_002BBDB0(o, &m[0][0], f);
}

/* 0x002BF050, 0x1DC bytes, matching. Map object draw handler (table 0x00412490 slot 10): a drawbridge.
 * Object `o` is turned about the pivot 0x007993A0 by the angles 0x007993B0 times a: 0x007993D4
 * without an action, else from the action's time (opening: 0x002BF000 of it; closing: below 0
 * 0x002BF000 of time + the swing time, else time * 0x007993D8), then drawn (0x002BBDB0). */
void func_002BF050(float f, u8 *o)
{
    u8 *r = (u8 *)func_0027E660(o);
    float T[4][4], R[4][4], off[4], rot[4], a;

    if (r == 0) {
        a = g_007993D4[0];
    } else if ((OBJ(r)[0x69] & 8) != 0) {
        float t = *(float *)(r + 4);

        if (t < 0.0f) {
            float whole = CYCLE;

            a = func_002BF000(whole + t);
        } else {
            a = t * g_007993D8[0];
        }
    } else {
        a = func_002BF000(*(float *)(r + 4));
    }
    v4_scale(off, g_007993A0, -1.0f);
    v4_scale(rot, g_007993B0, a);
    m4_rot(R, rot);
    m4_move(T, SPAD_M, off);
    m4_mul(T, R, T);
    m4_move(T, T, g_007993A0);
    func_002BBDB0(o, &T[0][0], f);
}

/* 0x002BC030, 0xD4 bytes, matching. Whether a player (flag bit 0 of 0x005B4DF0 + i * 0x240) stands
 * within `r` of `pos` (their units at 0x00574DE0, 0x630 bytes, position +0x40). */
static int func_002BC030(float *pos, float r)
{
    PlayerIndex i;

    for (i = 0; i < 2; i++) {
        if (PLAYER_IN(i) && v_dist(pos, UNIT_AT(i)) <= r)
            break;
    }
    return i != 2;
}

/* 0x002BC110, 0x198 bytes, matching. Plays stage unit u's sound `f` (low 6 bits added to its kind's base
 * sound, info byte 8; bit 6 keeps it in an effect slot; only with bit 7) when a player is within
 * 5000. The effect slot taken, or 0xFF. */
u8 func_002BC110(u8 *u, u32 f)
{
    u8 slot = 0xFF;
    float *pos = (float *)(u + 0x40);
    int id;
    u32 h;

    f &= 0xFF;
    if ((f & 0x80) != 0 && func_002BC030(pos, 5000.0f)) {
        id = kind_sound(func_001FF100(*(u16 *)(u + 0x54), 8) & 0xFF);
        if (id != 0xFF) {
            int keep = f & 0x40;

            id += f & 0x3F;
            if (keep != 0) {
                slot = func_002BBEB0();
                if (slot == 0xFF) {
                    h = 0x107;
                } else {
                    u8 *e = func_002BBF40(slot);

                    v4_copy(e + 0x10, pos);
                    h = func_002A6910(id, 1, e + 0x10);
                    *(u32 *)(e + 4) = h;
                    if (h == 0x107) {
                        func_002BBF00(slot);
                        slot = 0xFF;
                    }
                }
            } else {
                h = func_002A6910(id, 0, (u8 *)pos);
            }
            if (h != 0x107)
                func_002A5A60(h, 0.0f, 600.0f, 3000.0f, 5000.0f, 0.5f);
        }
    }
    return slot;
}

/* 0x002BF230, 0x1A8 bytes, matching. Map object kind 13 step (table 0x0043FE40 +0x18): the drawbridge's
 * time. Closing (bit 8 of +0x69): done (sound off, slot freed, 1) once the time reaches
 * 0x007993D4 / 0x007993D8, its sound plays while the camera sees it (0x002BC030, 2250). Opening:
 * each full swing time a one-shot sound (0x700 + 0x007993C0) when not muted (bit 1). 0 while
 * running. */
int func_002BF230(u8 *a)
{
    u8 *o = OBJ(a);
    int loud = ((o[0x69] & 1) != 0) ^ 1;

    if ((o[0x69] & 8) != 0) {
        if (!((*(float *)(a + 4)) < g_007993D4[0] / g_007993D8[0])) {
            func_002BE350(a);
            func_002BBF00(a[0xB]);
            return 1;
        }
        if (!((*(float *)(a + 4)) < 0.0f)) {
            if (loud && func_002BC030((float *)(o + 0x40), 2250.0f) != 0)
                func_002BE2C0(a, SND_POS);
            else
                func_002BE350(a);
        }
        return 0;
    }
    if (!((*(float *)(a + 4)) < CYCLE)) {
        u8 *pos = o + 0x40;

        *(float *)(a + 4) -= CYCLE;
        if (loud && func_002BC030((float *)pos, 2250.0f) != 0) {
            u32 h = func_002A6910(*(u8 *)PS2_PTR(0x007993C0) + 0x700, 0, pos);

            if (h != 0x107)
                func_002A5A60(h, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
        }
    }
    return 0;
}

/* 0x002BF3E0, 0x138 bytes, matching. Map object kind 13 apply (table 0x0043FE40 +0x1C): frees the action's
 * sound slot, then 3/1 start the action (o[0x68] = 10, kind 0xD), 2 ends it, 0 turns it back
 * (time less one swing) with a new sound slot (sound 0x700 + 0x007993D0 at the object). 1 when
 * handled. */
int func_002BF3E0(u8 *o, u32 how)
{
    u8 *r = (u8 *)func_0027E660(o);

    if (r != 0) {
        func_002BBF00(r[0xB]);
        r[0xB] = 0xFF;
    }
    switch (how & 0xFF) {
    case 0:
        if (r != 0) {
            u8 s = func_002BBEB0();

            *(float *)(r + 4) -= swing_time();
            r[0xB] = s;
            if (s != 0xFF) {
                u8 *q = func_002BBF40(s);

                *(int *)(q + 4) = 0x107;
                *(u16 *)(q + 8) = g_007993D0[0] + 0x700;
                v4_copy(q + 0x10, o + 0x40);
            }
        }
        return 1;
    case 2:
        func_0027E6A0(o);
        return 1;
    case 1:
    case 3:
        o[0x68] = 10;
        func_0027E990(0xD, o, how);
        return 1;
    }
    return 0;
}

/* 0x002BF520, 0x46C bytes, matching. Falling body class (table 0x00441F00 +0xC): where body `o` (+0x110
 * its state, +0x114 its box) should be pushed out of plane `n` (normal, d at +0xC): `out` = the
 * plane's normal, when the body moves faster than 150 nudged by random amounts and (3 times in 4)
 * away from the nearby segments of the path 0x00799350 (count 0x0079934C, within 3000), then
 * scaled by minus half the box's largest side. Returns the plane distance of the body's
 * position moved by `out`. */
float func_002BF520(u8 *o, float *n, float *out)
{
    float push[2], d[4], to[4], a[4], b[4], dir[4], foot[4];
    float half;
    float *low = (float *)PS2_PTR(*(u32 *)(o + 0x114));
    float *high = low + 4;
    float *pos;
    u32 i;

    v4_sub(d, high, low);
    half = 0.5f * f_max(f_max(d[0], d[1]), d[2]);
    push[0] = 0.0f;
    push[1] = 0.0f;
    if (func_002B9DC0(0.0f, 1.0f) < 0.75f) {
        for (i = 0; i + 1 < WAY.count; i++) {
            float da, db, at, dist;

            a[0] = WAY.p[i][0];
            a[1] = 0.0f;
            a[2] = WAY.p[i][1];
            a[3] = 1.0f;
            b[0] = WAY.p[i + 1][0];
            b[1] = 0.0f;
            b[2] = WAY.p[i + 1][1];
            b[3] = 1.0f;
            v4_sub(dir, b, a);
            v4_normal(dir, dir);
            da = v_dot(a, dir);
            db = v_dot(b, dir);
            at = v_dot(PS2_PTR(*(u32 *)(o + 0x110)), dir);
            if (da <= at && at <= db) {
                v4_scale(foot, dir, at - da);
                v4_add(foot, a, foot);
                v4_sub(dir, foot, PS2_PTR(*(u32 *)(o + 0x110)));
                dist = v_distxz(dir, SPAD_ZERO);
                v4_normal(dir, dir);
                if (0.0f < dist && dist < 3000.0f) {
                    push[0] = 0.0f + push[0] + 0.75f * dir[0];
                    push[1] = 0.0f + push[1] + 0.75f * dir[2];
                }
            }
        }
    }
    v4_normal(out, n);
    out[3] = 0.0f;
    if (!(v_dist((u8 *)PS2_PTR(*(u32 *)(o + 0x110)) + 0x20, SPAD_ZERO) <= 150.0f)) {
        out[0] += push[0] + func_002B9DC0(-0.15f, 0.15f);
        out[2] += push[1] + func_002B9DC0(-0.15f, 0.15f);
        out[1] += func_002B9DC0(-0.15f, 0.15f);
    }
    v3_scale(out, out, -half);
    pos = (float *)PS2_PTR(*(u32 *)(o + 0x110));
    v4_add(to, pos, out);
    return v_dot(n, to) - n[3];
}

/* 0x002C0010, 0x3B0 bytes, matching. Drops the object hidden in action `a`'s map object (table 0x00410720
 * +0x10): unless no players' unit is within 5000 of the drop point (kind record 0x007991C0 +0x10
 * / +0x14), the next delay is drawn (kind +0x58..+0x5C), a ball (0x00177ED0) starts at the drop
 * point on the ground (0x001934E0, 0x001F2B70, kind +0x18..+0x1C) with the kind's velocity
 * (+0x20) and model (0x0045D2FC + 0x10 + kind +0xE * 0x48), and the record moves to state 1.
 * 0 when nothing could be dropped. */
int func_002C0010(u8 *a)
{
    u8 *r = (u8 *)func_0027E5F0(func_001FF100(*(u16 *)(OBJ(a) + 0x54), 10) & 0xFF);
    float d[4], pt[4], top[4], size, h, half;
    u8 *rec, *kind, *ball, *model;
    float *box;
    PlayerIndex i;

    if (func_002BFF70(a) == 0)
        return 0;
    rec = HID_REC(a[10]);
    kind = HID_KIND(rec[5]);
    *(float *)(r + 4) = -func_002B9DC0(*(float *)(kind + 0x58), *(float *)(kind + 0x5C));
    pt[0] = *(float *)(kind + 0x10);
    pt[2] = *(float *)(kind + 0x14);
    for (i = 0; i < 2; i++) {
        if (PLAYER_IN(i) && v_distxz(UNIT_AT(i), pt) < 5000.0f)
            return 0;
    }
    box = (float *)(func_001FF140(*(u16 *)(OBJ(a) + 0x54)) + 0x10);
    v4_sub(d, box + 4, box);
    size = f_max(f_max(d[0], d[1]), d[2]);
    model = ball_model(*(u16 *)(kind + 0xE));
    ball = func_00177ED0();
    if (ball != 0) {
        *(float *)(rec + 0x20) = *(float *)(kind + 0x10);
        *(float *)(rec + 0x24) = func_001934E0(0);
        *(float *)(rec + 0x28) = *(float *)(kind + 0x14);
        *(float *)(rec + 0x2C) = 1.0f;
        h = func_002B9DC0(*(float *)(kind + 0x18), *(float *)(kind + 0x1C));
        half = 0.5f;
        *(float *)(rec + 0x24) = 0.0f + (h + func_001F2B70(rec + 0x20)) - half * size;
        v4_copy(rec + 0x40, kind + 0x20);
        v4_copy(rec + 0x30, SPAD_M[3]);
        v4_copy(rec + 0x50, SPAD_ZERO);
        func_002BB490(rec + 0x20, OBJ(a));
        v4_copy(top, rec + 0x20);
        top[1] = 0.0f + top[1] + half * size;
        func_001ACA70(ball, model, top, (float *)(rec + 0x40), (u8 *)0);
        func_001AD090(ball);
        func_001AE1A0(ball);
        v4_copy(ball + 0x20, SPAD_ZERO);
        *(float *)(ball + 0x78) = 0.8f * (half * size);
        *(float *)(ball + 0x80) = size;
        OBJ(a)[0x69] &= 0xF8;
        *(int *)(ball + 0x84) = 0;
        ((Bits8 *)(ball + 0x8C))->f1 = 1;
        ((Bits8 *)(ball + 0x8C))->f2 = 1;
        *(u32 *)(rec + 8) = PS2_ADDR(ball);
        *(int *)(rec + 0x18) = 0x107;
        rec[4] = 1;
    }
    return 1;
}

/* 0x002C0400, 0x34C bytes, matching. One frame of a dropped object's fall: its body (class 0x00441F00,
 * gravity 3600) steps and collides (0x002BAE40 / 0x002BAF90 / 0x002BAF70), the ball and the map
 * object follow; out of the kind's area (+0x30..+0x3C) it is in state 2. On the first hit the
 * landing sound starts (0x700 + kind +0xC); a hit in state 2, or one against its way (contact
 * normal . velocity < -0.5, unless it lies on a floor: . up <= -0.8) breaks it (0x002C0980, 0).
 * 1 while it keeps falling. */
int func_002C0400(u8 *a)
{
    float dt = frame_step();
    u8 *rec = HID_REC(a[10]);
    u8 *ball = (u8 *)PS2_PTR(*(u32 *)(rec + 8));
    u8 *kind = HID_KIND(rec[5]);
    u8 *o = OBJ(a);
    float *pos = (float *)(o + 0x30);
    float *box = (float *)(func_001FF140(*(u16 *)(o + 0x54)) + 0x10);
    FallBody body;
    float d[4], contact[4], vdir[4], size;
    int hit;
#ifndef SW2E_PC
    int func_002BAF90(u8 *body, float *contact, float dt);   /* (the float last here) */
#define func_002BAF90(dt, body, c) func_002BAF90(body, c, dt)
#endif

    v4_sub(d, box + 4, box);
    size = f_max(f_max(d[0], d[1]), d[2]);
    body.state = PS2_ADDR(rec + 0x20);
    body.box = PS2_ADDR(box);
    body.mat = PS2_ADDR(kind + 0x40);
    body.cls = PS2_ADDR(g_00441F00);
    body.gravity = 3600.0f;
    body.f124 = 0;
    body.f12c = 0;
    func_002BAE40(dt, (u8 *)&body);
    v4_normal(vdir, rec + 0x40);
    hit = func_002BAF90(dt, (u8 *)&body, contact);
    func_002BAF70(dt, (u8 *)&body);
    v4_copy(ball + 0x30, rec + 0x20);
    *(float *)(ball + 0x34) = 0.0f + *(float *)(ball + 0x34) + 0.5f * size;
    func_002BB490(rec + 0x20, o);
    if (pos[0] < *(float *)(kind + 0x30) || *(float *)(kind + 0x38) < pos[0]
        || pos[2] < *(float *)(kind + 0x34) || *(float *)(kind + 0x3C) < pos[2])
        rec[4] = 2;
    if (hit != 0 && *(int *)(rec + 0x18) == 0x107) {
        u32 h = func_002A6910(*(u16 *)(kind + 0xC) + 0x700, 1, rec + 0x20);

        *(u32 *)(rec + 0x18) = h;
        func_002A5A60(h, 1.0f, 300.0f, 7000.0f, 7500.0f, 1.0f);
    }
    if (hit != 0) {
        if (rec[4] == 2) {
            func_002C0980(a, SPAD_ZERO, SPAD_ZERO);
            return 0;
        }
        if (v_dot(contact, SPAD_M[1]) <= -0.8f)
            return 1;
        if (v_dot(contact, vdir) < -0.5f) {
            func_002C0980(a, SPAD_ZERO, SPAD_ZERO);
            return 0;
        }
        return 1;
    }
    return 1;
}

/* 0x002C0750, 0x228 bytes, matching. When the hidden object's kind can be hit (0x00412C60 bit 0, by
 * 0x001FF100 field 11) and a players' unit's weapon part (unit +0x290, 2 x 0x70, bit 1 of +0x2DC)
 * touches the ball (0x001AE230), the object breaks (0x002C0980) at the middle of the weapon's
 * first segment, pushed along the weapon (x 100000). */
void func_002C0750(u8 *a)
{
    PlayerIndex i;
    u8 *ball;
    u8 *part;
    u8 *w;
    int found;
    float p2[4], p1[4], hit[4], end[4], push[4];
    int j;

    if ((g_00412C60[func_001FF100(*(u16 *)(OBJ(a) + 0x54), 11) & 0xFF] & 1) != 0) {
        ball = (u8 *)PS2_PTR(*(u32 *)(HID_REC(a[10]) + 8));
        found = 0;
        part = 0;
        for (i = 0; i < 2 && !found; i++) {
            if (PLAYER_IN(i)) {
                u8 *u = (u8 *)&g_00574DE0[i];

                for (j = 0; j < 2; j++) {
                    part = u + j * 0x70 + 0x290;
                    if (((Bits8 *)(u + j * 0x70 + 0x2DC))->f1 && func_001AE230(ball, part, p1, p2)) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (found) {
            w = (u8 *)PS2_PTR(*(u32 *)(part + 0x50));
            v4_lerp(hit, w + 0x20, w + 0x30, 0.5f);
            v4_lerp(end, w + 0x40, w + 0x50, 0.5f);
            v4_sub(push, hit, end);
            v4_scale(push, push, 100000.0f);
            func_002C0980(a, hit, push);
        }
    }
}

/* 0x002C0980, 0x2FC bytes, matching. Breaks the hidden object of action `a`: its sound stops; a kind with
 * no broken pieces (0x001FF120 -1) is hidden again (0x002BFD30); else each piece gets its matrix
 * (turned by its +4 angle, placed at its +0x10 offset, times the map object's matrix), the
 * body's velocity at that point plus `push` * 1e-8 and a spin from where it was hit
 * ((hit - point) x push * 3.2e-9), and the record goes to state 3. The ball is freed. */
void func_002C0980(u8 *a, float *hit, float *push)
{
    u8 *rec = HID_REC(a[10]);
    u32 k;
    u32 j;
    float far_push, near_push, at[4], from[4], v[4];
    u8 *place;
    u8 *b;
    u8 *p;
    u8 *o;
    u8 *ball = (u8 *)PS2_PTR(*(u32 *)(rec + 8));
    u32 n;

    if (*(int *)(rec + 0x18) != 0x107) {
        func_002A5B10(*(u32 *)(rec + 0x18));
        *(int *)(rec + 0x18) = 0x107;
    }
    k = func_001FF120(*(u16 *)(OBJ(a) + 0x54)) & 0xFFFF;
    if (k == 0xFFFF) {
        func_002BFD30(a);
    } else {
        func_00246470(k, BODY_ARG(rec + 0x20));
        func_00246570(k, BODY_ARG(rec + 0x20));
        b = func_001FF140(k);
        n = *(u16 *)(b + 4);
        p = b + 0x30;
        o = OBJ(a);
        place = o + 0x30;
        *(int *)(a + 4) = 0;
        for (j = 0, near_push = 1e-8f, far_push = 3.2e-9f; j < n; j++) {
            Piece *s = &((HidRec *)rec)->piece[j];

            m4_turn_y(s->m, SPAD_M, *(float *)(p + 4));
            m4_move(s->m, s->m, p + 0x10);
            m4_mul_out(s->m, s->m, o);
            m4_apply(at, o, p + 0x10);
            v4_sub(from, at, place);   /* (not used) */
            func_002BA5A0((float *)(rec + 0x20), (float *)(p + 0x10), s->vel);
            v4_scale(v, push, near_push);
            v4_add(s->vel, s->vel, v);
            v4_sub(at, hit, at);
            v4_cross(s->spin, at, push);
            v4_scale(s->spin, s->spin, far_push);
            p = func_001FF230(p);
        }
        rec[4] = 3;
    }
    func_001AE090(ball);
    *(u32 *)(rec + 8) = 0;
}

/* 0x002C0C80, 0x258 bytes, matching. One frame of the broken pieces of action `a`'s object: once the
 * action's time reaches 1 the object is hidden again (0x002BFD30); else each piece stops on the
 * ground (0x001F2BF0; its velocity loses 1.5 x its part into the ground), turns by its spin and
 * moves by its velocity times the frame step, and falls faster (gravity 3600). */
void func_002C0C80(u8 *a)
{
    u32 j;
    u8 *rec = HID_REC(a[10]);
    u8 *b;
    u8 *p;
    u32 n;
    float dt;

    if (!(*(float *)(a + 4) < 1.0f)) {
        func_002BFD30(a);
    } else {
        b = func_001FF140(func_001FF120(*(u16 *)(OBJ(a) + 0x54)) & 0xFFFF);
        dt = frame_step();
        for (j = 0, n = *(u16 *)(b + 4), p = b + 0x30; j < n; j++) {
            GroundAt q;
            Piece *s = &((HidRec *)rec)->piece[j];
            float step[4], old[4], rot[4], back[4];

            q.pos = PS2_ADDR(s->m[3]);
            func_001F2BF0((u8 *)&q);
            if (q.y < s->m[3][1]) {
                float d;

                s->m[3][1] = q.y;
                d = v_dot(s->vel, q.normal);
                if (d < 0.0f) {
                    v4_scale(back, q.normal, 1.5f * -d);
                    v4_add(s->vel, s->vel, back);
                }
            }
            v4_copy(old, s->m[3]);
            v4_copy(s->m[3], SPAD_M[3]);
            v4_scale(rot, s->spin, dt);
            func_002BBA20(s->m[0], s->m[0], rot);
            v4_scale(step, s->vel, dt);
            v4_add(old, old, step);
            m4_move(s->m, s->m, old);
            s->vel[1] = 0.0f + s->vel[1] + 3600.0f * dt;
            p = func_001FF230(p);
        }
    }
}

/* 0x002C0EE0, 0x19C bytes, matching. Map object kind 15 step (table 0x0043FE40 +0x18). The timer action
 * (no object, kind 0xF): when the first placed hidden object's delay has passed, it is taken off
 * the placed list and dropped (0x002C0010; hidden again when it cannot be). An object's action:
 * its record goes back to the free list when the object is gone (kind 0x8F) or has no action
 * (1); else it falls (states 1/2) or its pieces move (state 3). */
int func_002C0EE0(u8 *a)
{
    u32 owner = *(u32 *)a;
    u8 *rec, *o;

    if (owner == 0) {
        if (a[8] == 0xF) {
            if (HID_COUNT != 0) {
                u8 *h = (u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(HID_HEAD) + 4));
                float wait = *(float *)(HID_REC(h[10]) + 0xC);

                if (!(*(float *)(a + 4) < wait)) {
                    *(float *)(a + 4) -= wait;
                    HID_HEAD = *(u32 *)PS2_PTR(HID_HEAD);
                    HID_COUNT--;
                    if (func_002C0010(h) == 0)
                        func_002BFD30(h);
                }
            }
            return 0;
        }
        return 1;
    }
    rec = HID_REC(a[10]);
    o = (u8 *)PS2_PTR(owner);
    if (o[0x6B] == 0x8F) {
        *(u32 *)rec = HID_FREE;
        HID_FREE = PS2_ADDR(rec);
        return 1;
    }
    if (func_0027E5F0(func_001FF100(*(u16 *)(o + 0x54), 10) & 0xFF) == 0) {
        *(u32 *)rec = HID_FREE;
        HID_FREE = PS2_ADDR(rec);
        return 1;
    }
    switch (rec[4]) {
    case 0:
        break;
    case 1:
    case 2:
        func_002C03C0((int)PS2_ADDR(a));
        break;
    case 3:
        func_002C0C80(a);
        break;
    }
    return 0;
}
