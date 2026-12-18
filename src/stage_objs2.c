/*
 * stage_objs2.c - pieces between 0x002B8790 and 0x002BCADC: a map screen's frame, cached
 * values of scripted objects (+0x11C their class, +0x128/+0x80 the cached results, +0x12C what
 * is cached), stage switches (players in a box, falling distances, sounds) and a free list of
 * 16 records. Original file names unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_STAGE_OBJS2_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027F160   /* the original callers here see it this way */
void func_0027F160(int, char);
#endif
#include "sw2e_mem.h"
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
#define SW2E_OWN_PROTO_func_0027E990   /* the original callers here see it this way */
void *func_0027E990(unsigned int kind, unsigned char *u, unsigned int arg);
#endif
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

u32 func_002BC110(u8 *u, u32 f);
int func_002BC030(float r, float *pos);
u32 func_002BBEB0(void);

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
extern u8 g_00799520[];                 /* the effect slots (0x20 bytes each) */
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
    u8 rgba[4];
} LinePoint;

/* 0x002B8790, 0x248 bytes. Draws a map screen's frame, a line across it (func_002CC9B0) and
 * its corners. */
int func_002B8790(u8 *t)
{
    LinePoint a = { 0, 0xBF, 0, { 0xFF, 0xFF, 0xFF, 0x80 } };     /* (template at 0x004121D0) */
    LinePoint b = { 0x200, 0xBF, 0, { 0xFF, 0xFF, 0xFF, 0x80 } }; /* (template at 0x004121E0) */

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

/* 0x002BA6E0, 0x60 bytes. The object's scale (at least 1, cached). */
float func_002BA6E0(u8 *o)
{
    if ((*(u32 *)(o + 0x12C) & 1) == 0) {
        float f = ((float (*)(u8 *))PS2_FUNC(*(u32 *)(PS2_LOADP(u8 *, (o + 0x11C)) + 4)))(o);

        if (f < 1.0f)
            f = 1.0f;
        *(float *)(o + 0x128) = f;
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

/* 0x002BBC60, 0x98 bytes. A new projectile at `pos`. */
u32 *func_002BBC60(int a, int b, u32 *pos, int c)
{
    u32 *o = (u32 *)(func_00177ED0());
    int k;

    if (o != 0) {
        func_001ACA70((u8 *)o, (u8 *)PS2_PTR(a), (float *)PS2_PTR(b), (float *)PS2_PTR(c), 0);
        for (k = 0; k < 4; k++) {
            o[k] = pos[k];
            o[0xC + k] = pos[k];
            o[0x10 + k] = pos[k];
        }
    }
    return o;
}

/* 0x002BBF60, 0xC4 bytes. Whether a player stands in the box (`lo`, `hi`). */
int func_002BBF60(float *lo, float *hi)
{
    int k;

    for (k = 0; k < 2; k++) {
        if ((g_005B4DF0[k * 0x240] & 1) != 0) {
            float x = *(float *)PS2_PTR(0x574E20 + k * 0x630), z = *(float *)PS2_PTR(0x574E28 + k * 0x630);

            if (lo[0] <= x && x <= hi[0] && lo[1] <= z && z <= hi[1])
                break;
        }
    }
    return k != 2;
}

/* 0x002BC2B0, 0xFC bytes. Whether the moving object `b` has covered the distance of switch `a`
 * (s = v t + a t / 2 per frame count). */
int func_002BC2B0(u8 *a, int *b)
{
    float d, v, acc, t;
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
    v = t * (0.0f + v + 0.5f * acc * t);
    return fabsf(v) >= fabsf(d);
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
extern u8 g_007994E0[][0x20];
extern u8 g_00799410[4][0x10];
extern u8 g_00796040[][0xC60];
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
    u8 *g = g_007994E0[r[0]];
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
        g = g_007994E0[func_0027F120((u8)func_001FF100(*(u16 *)(o + 0x54), 10))[0]];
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

/* 0x002BE2C0, 0x84 bytes, matching. Starts the object's sound at `pos`. */
void func_002BE2C0(u8 *a, float *pos)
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
void func_002BE350(u8 *a)
{
    u8 *q = func_002BBF40(a[0xB]);

    if (q != 0 && *(int *)(q + 4) != 0x107) {
        func_002A5B10(*(u32 *)(q + 4));
        *(int *)(q + 4) = 0x107;
    }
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
    d = g_00799410[0];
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
    s = g_00796040[r[10]];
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

/* 0x002C2E50, 0x90 bytes, matching. Drops the models of the objects at the height of `u`. */
void func_002C2E50(u8 *u)
{
    u32 k;
    u32 n;
    u8 *a;
    u8 *b;
    float lo;
    float y;
    float top;

    n = g_0045D5BC;
    for (k = 0; k < n; k++) {
        a = g_00795690[k];
        b = g_00795610[k];
        lo = *(float *)(a + 0x10);
        top = lo + *(float *)(a + 0x14);
        y = *(float *)(u + 4);
        if (lo < y && y <= top) {
            u8 *o = PS2_LOADP(u8 *, (b + 8));

            if (o != 0)
                *(u32 *)(o + 0x38) |= 8;
            o = PS2_LOADP(u8 *, (b + 0xC));
            if (o != 0)
                *(u32 *)(o + 0x38) |= 8;
        }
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

/* 0x002C49D0, 0x108 bytes. Whether object `o` is the current target switch (it becomes the
 * active one going forward). */
extern u8 g_004123A0[];                  /* +5 the current target, +0x10 the targets (0x30 bytes) */

int func_002C49D0(u8 *o, char c)
{
    u8 *r;
    u32 i = g_004123A0[5];
    u8 *e = g_004123A0 + i * 0x30 + 0x10;
    u32 v;

    r = e;
    if (e[0x11] != i)
        r = 0;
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
    u32 k;
    u32 *n;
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
            n = (u32 *)PS2_PTR(func_001945E0(k, bx + x, row));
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

/* 0x002C12C0, 0x188 bytes. Province walk of 0x002C1260: the provinces with the object's flag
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

/* 0x002C1880, 0x160 bytes. Province walk of 0x002C1830: the provinces with bit `data[0]`. */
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

/* 0x002C3EF0, 0x98 bytes. Before: opening takes a record, closing clears its flag. */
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

/* 0x002C3F90, 0x98 bytes. After: a record left in state 0 is freed; whether the record is there
 * (opening) or gone (closing). */
int func_002C3F90(int k, u8 *data, int how)
{
    u8 *r = func_002C3DC0(data[0]);

    if (r != 0 && r[1] == 0) {          /* (the original reads r[1] even for none) */
        func_002C3E00(r);
        r = 0;
    }
    if (how_opens(how))
        return r != 0;
    return r == 0;
}

/* 0x002C4250, 0x68 bytes. Reset: state `v` (0 frees the record). */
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

#ifdef SW2E_PC
extern ps2ptr g_0045D5E4_a;                   /* (small data) the free effect slots */
#define g_0045D5E4 ((u8 *)PS2_PTR(g_0045D5E4_a))
#define g_0045D5E4_SET(v) (g_0045D5E4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D5E4;
#define g_0045D5E4_a (*(ps2ptr *)&g_0045D5E4)
#define g_0045D5E4_SET(v) (g_0045D5E4 = (v))
#endif
float sqrtf(float x);                    /* (VU0 vsqrt) */

/* ---- Gate objects (map object kind 0): their apply handler and its sounds ---- */

/* 0x002BC030, 0xD4 bytes. Whether a player (flag bit 0 of 0x005B4DF0 + i * 0x240) stands
 * within `r` of `pos` (their units at 0x00574DE0, 0x630 bytes, position +0x40). */
int func_002BC030(float r, float *pos)
{
    int i;

    for (i = 0; i < 2; i++) {
        if ((*((u8 *)PS2_PTR(0x005B4DF0) + i * 0x240) & 1) != 0) {
            float *p = (float *)((u8 *)PS2_PTR(0x00574E20) + i * 0x630);
            float x = p[0] - pos[0], y = p[1] - pos[1], z = p[2] - pos[2];

            if (sqrtf(x * x + y * y + z * z) <= r)
                break;
        }
    }
    return i != 2;
}

/* 0x002BBEB0, 0x4C bytes, matching. Takes a free effect slot (0x20 bytes at 0x00799520; +4 its sound
 * channel, set to none): its index, 0xFF when none is left. */
u32 func_002BBEB0(void)
{
    u8 *e = g_0045D5E4;
    u32 k;

    if (e == 0)
        return 0xFF;
    g_0045D5E4_SET(PS2_LOADP(u8 *, e));
    *(u32 *)(e + 4) = 0x107;
    k = (u8)((e - g_00799520) / 0x20);
    return k;
}

/* 0x002BC110, 0x198 bytes. Plays stage unit u's sound `f` (low 6 bits added to its kind's base
 * sound, info byte 8; bit 6 keeps it in an effect slot; only with bit 7) when a player is within
 * 5000. The effect slot taken, or 0xFF. */
u32 func_002BC110(u8 *u, u32 f)
{
    u32 slot = 0xFF, c, id, h;
    float *pos = (float *)(u + 0x40);

    f &= 0xFF;
    if ((f & 0x80) == 0 || func_002BC030(5000.0f, pos) == 0)
        return slot;
    c = func_001FF100(*(u16 *)(u + 0x54), 8) & 0xFF;
    if (c == 0)
        id = 0xFF;
    else if (c < 0x30)
        id = c + 0x6FF;
    else if (c < 0x78)
        id = c + 0x1D0;
    else if (c < 0x84)
        id = c + 0x588;
    else
        id = 0xFF;
    if (id == 0xFF)
        return slot;
    id += f & 0x3F;
    if ((f & 0x40) != 0) {
        slot = func_002BBEB0() & 0xFF;
        if (slot == 0xFF) {
            h = 0x107;
        } else {
            u8 *e = func_002BBF40(slot);

            *(u32 *)(e + 0x10) = ((u32 *)pos)[0];
            *(u32 *)(e + 0x14) = ((u32 *)pos)[1];
            *(u32 *)(e + 0x18) = ((u32 *)pos)[2];
            *(u32 *)(e + 0x1C) = ((u32 *)pos)[3];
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
    return slot;
}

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
    rec = g_007994E0[d[0]];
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
