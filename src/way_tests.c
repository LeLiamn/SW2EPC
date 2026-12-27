/*
 * way_tests.c - troop range and route checks, moving-sphere way tests against the terrain and
 * stage objects, the stage objects' shadow sprites and the drawing of map objects' sub-models.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_WAY_TESTS_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#include "sw2e_asm.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001FD4B0
void func_001FD4B0(unsigned char *o, unsigned int id, unsigned char *m, float f);
#define OBJ_DRAW(f, o, id, m) func_001FD4B0(o, id, (unsigned char *)(m), f)
#else
#define OBJ_DRAW(f, o, id, m) func_001FD4B0(f, PS2_ADDR(o), id, PS2_ADDR(m))
#endif
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

/* The moving-sphere test block in the scratchpad (0x700006E0-0x7000073F): at 0x6E0 the step's
 * vector, 0x6F0 its unit vector, 0x700 its length, 0x708 the test mode, 0x709 the count of cells
 * listed by 0x002E49A0, 0x70C a word (the attack?), then at 0x720 the record the tests take:
 * from / to (addresses), +0x8 unit, +0xC radius, +0x10 range, +0x14 (1.0 at the start), +0x18
 * the result flags. */
#define RAY ((u8 *)PS2_PTR(0x70000700))
#define RAY_F(o) (*(float *)(RAY + (o)))
#define RAY_W(o) (*(u32 *)(RAY + (o)))
#define REC (RAY + 0x20)
#define SCRATCH_ID ((float *)PS2_PTR(0x70000000))   /* the scratchpad's unit matrix */
#define STEP ((float *)PS2_PTR(0x700006E0))         /* the step's vector, */
#define STEP_UNIT ((float *)PS2_PTR(0x700006F0))    /* its unit vector */
#define ZERO4 ((float *)PS2_PTR(0x700000C0))        /* the scratchpad's zero vector */
#define PI 3.1415927f

#ifndef SW2E_PC
/* The box of two points: out[0] the smaller, out[1] the larger coordinates; then a box grown to
 * hold a point. */
static inline void box_of(void *b, void *a, void *out)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 0(b)
        vmini.xyzw vf6, vf4, vf5
        vmax.xyzw vf7, vf4, vf5
        sqc2 vf6, 0(out)
        sqc2 vf7, 16(out)
        .set reorder
    }
}

static inline void box_add(void *p, void *box)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(box)
        lqc2 vf5, 16(box)
        lqc2 vf6, 0(p)
        vmini.xyzw vf7, vf4, vf6
        vmax.xyzw vf8, vf5, vf6
        sqc2 vf7, 0(box)
        sqc2 vf8, 16(box)
        .set reorder
    }
}
#else
static inline void box_of(void *b, void *a, void *out)
{
    float *x = (float *)a, *y = (float *)b, *o = (float *)out;
    int i;

    for (i = 0; i < 4; i++) {
        float p = x[i], q = y[i];

        o[i] = p < q ? p : q;
        o[4 + i] = p < q ? q : p;
    }
}

static inline void box_add(void *p, void *box)
{
    float *x = (float *)p, *o = (float *)box;
    int i;

    for (i = 0; i < 4; i++) {
        if (x[i] < o[i])
            o[i] = x[i];
        if (x[i] > o[4 + i])
            o[4 + i] = x[i];
    }
}
#endif

static float len3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/* The step from `a` to `b` at SP 0x6E0: vector, length (SP 0x700) and unit vector (SP 0x6F0);
 * returns the flat length (x, z). */
static float ray_step(const float *a, const float *b)
{
    float *dir = (float *)(RAY - 0x20), *u = (float *)(RAY - 0x10), q;
    int c;

    for (c = 0; c < 4; c++)
        dir[c] = b[c] - a[c];
    RAY_F(0) = len3(dir);
    q = 1.0f / SW2E_NZ(len3(dir));
    for (c = 0; c < 3; c++)
        u[c] = dir[c] * q;
    u[3] = 0.0f;
    return sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
}

/* out = v x m (row vector times matrix). */
static void mat_vec(float *out, const float *m, const float *v)
{
    float r[4];
    int k;

    for (k = 0; k < 4; k++)
        r[k] = m[k] * v[0] + m[4 + k] * v[1] + m[8 + k] * v[2] + m[12 + k] * v[3];
    for (k = 0; k < 4; k++)
        out[k] = r[k];
}

/* out = a x m (each row of a times m); out may be a. */
static void mat_mul(float out[4][4], float a[4][4], const float *m)
{
    int i;

    for (i = 0; i < 4; i++)
        mat_vec(out[i], m, a[i]);
}

static void mat_copy(float out[4][4], const float *m)
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            out[i][k] = m[i * 4 + k];
}

static void cross3(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = 0.0f;
}

/* The 5000-unit area cell of a point (x, z) into the two bytes of `c`. */
static void area_cell(u16 *c, const float *p)
{
    u8 *b = (u8 *)c;

    b[0] = (u8)((int)p[0] / 5000);
    b[1] = (u8)((int)p[1] / 5000);
}

extern u8 g_00693970[];                    /* the game state */

/* A ground point (copied as one doubleword) and a map cell. */
typedef union { float f[2]; unsigned long long all; } GroundPos;
typedef union { u8 b[2]; u16 all; } MapCell;

/* The troop record's fields used here. */
typedef struct {
    u8 head[0x14];
    int officer;                     /* +0x14 */
    u8 pad_18[0x28 - 0x18];
    GroundPos pos, front, goal;      /* +0x28, +0x30 (used with TROOP_IN_FRONT), +0x38 */
    u8 pad_40[0x46 - 0x40];
    u16 cell;                        /* +0x46 */
    u8 pad_48[0x70 - 0x48];
    u32 side;                        /* +0x70 */
    u8 pad_74[0x79 - 0x74];
    u8 b79, b7a, kind, b7c, reach;   /* +0x79 .. +0x7D */
    u8 pad_7e[2];
    u32 flags, flags2;               /* +0x80, +0x84 */
} TroopRec;
#define TROOP_IN_FRONT 0x20000
#define TROOP_POS(t) (((t)->flags & TROOP_IN_FRONT) ? &(t)->front : &(t)->pos)

/* The map cell of `p`, for cells of `size` units. */
#define SET_CELL(c, p, size) ((c).b[0] = (int)(p).f[0] / (size), (c).b[1] = (int)(p).f[1] / (size))
#define TROOP_OFFICER(t) (g_00693970 + (t)->officer * 0xC0 + 0x100C0)

/* The original callers here pass plain pointers to the two route tests. */
#ifdef SW2E_PC
#define ROUTE_BY_GATE(t, from, over, to) func_001EF850(PS2_ADDR(t), PS2_ADDR(from), PS2_ADDR(over), PS2_ADDR(to))
#define ROUTE_CLEAR(t, v, from, to) func_001EF6B0(t, v, PS2_ADDR(from), PS2_ADDR(to))
#define TROOP_RANGE(k, w) func_001F1140((char)(k), w)
#else
int func_001F1140_int(int, int);       /* (the kind is not extended) */
#define TROOP_RANGE func_001F1140_int
int func_001EF850_p(u8 *, u8 *, u8 *, u8 *);
int func_001EF6B0_p(u8 *, u8 *, u8 *, u8 *);
#define ROUTE_BY_GATE func_001EF850_p
#define ROUTE_CLEAR func_001EF6B0_p
#endif

/* 0x001EF900, 0x444 bytes, matching. Whether troop record `u` can reach troop record `v` this turn: v's
 * area cell (+0x28, or +0x30 with flag 0x20000 of +0x80) must be free (0x00190590 kind 2); units
 * of kinds 3-4 (+0x7B) go from their target point (+0x38) with the shortcuts of 0x001EF850
 * (flag 0x80000 of +0x84) and need flag 0x100000; a route must exist (0x0018F6F0, side +0x70);
 * then the cell distance (0x0018C420 on +0x46) must be within the troop's range (0x001F1140, or
 * an officer's view distance / 1000 for officers with flag 0x2000). */
int func_001EF900(u8 *u, u8 *v)
{
    TroopRec *t = (TroopRec *)u, *to = (TroopRec *)v;
    MapCell ucell, cur, vcell, ua, va;
    GroundPos p, *q;
    int range;

    q = TROOP_POS(to);
    SET_CELL(vcell, *q, 5000);
    if (func_00190590(vcell.b, 2) != 0)
        return 0;
    if ((u32)(t->kind - 3) < 2) {
        p = t->goal;
        SET_CELL(ucell, p, 5000);
        q = TROOP_POS(t);
        SET_CELL(cur, *q, 5000);
        if ((t->flags2 & 0x80000) &&
            ROUTE_BY_GATE(u, ucell.b, cur.b, vcell.b) != 0)
            return 1;
        if (!(t->flags2 & 0x100000))
            return 0;
        if (func_00190590(cur.b, 2) != 0)
            return 0;
    } else {
        p = *TROOP_POS(t);
        SET_CELL(ucell, p, 5000);
        if (func_00190590(ucell.b, 2) != 0)
            return 0;
    }
    if ((u16)func_0018F6F0(&ucell.all, &vcell.all, t->side) == 0xFFF)
        return 0;
    range = t->reach;
    if (t->flags & TROOP_IN_FRONT) {
        u8 *rec = TROOP_OFFICER(t);

        if (*(u32 *)(rec + 0xB8) & 0x2000) {
            float view[3];

            func_001F1370(rec, 0, (unsigned int *)view);
            range = (int)view[0] / 1000;
        } else {
            if (t->b79 == 0 && !(t->flags & 0x800) && ucell.all != vcell.all &&
                func_001F17B0(vcell.b, 0) == 0)
                return 0;
            if ((t->flags & 0x4000000) &&
                ROUTE_CLEAR(u, v, ucell.b, vcell.b) != 0)
                return 1;
            range = TROOP_RANGE(range, to->flags & 0x30);
        }
    } else {
        range = TROOP_RANGE(range, 0);
    }
    ua.all = t->cell;
    va.all = to->cell;
    return func_0018C420(ua.b, va.b) <= range;
}


/* 0x001F0CD0, 0x2E4 bytes. Picks a free 1000-unit cell behind troop `t`'s unit (+0x14: point
 * +0x40, facing +0x70): ten tries, 500 or 1000 behind and sideways by the five offsets of the
 * table at 0x0040CD80; a try is taken when its cell is free (0x0018C160) and the route back to
 * the unit is short (0x0018F6F0 under 3). Else a free cell of the 5x5 block of +0x10's +0x40
 * (0x001F1640). */
void func_001F0CD0(u8 *t, u8 *cell)
{
    u8 *u = (u8 *)PS2_PTR(*(u32 *)(t + 0x14));
    float *pos = (float *)(u + 0x40), *fw = (float *)(u + 0x70);
    const float *upv = (const float *)PS2_PTR(0x70000010);
    float sideways[5], back[4], side[4], p[4], out[4];
    u32 k;
    int c;

    for (c = 0; c < 5; c++)
        sideways[c] = ((float *)PS2_PTR(0x0040CD80))[c];
    for (c = 0; c < 4; c++)
        back[c] = fw[c] * -1.0f;
    cross3(side, back, upv);
    for (k = 0; k < 10; k++) {
        float d = (k & 1) != 0 ? 1000.0f : 500.0f;
        u16 a, b;

        for (c = 0; c < 4; c++)
            p[c] = pos[c] + (back[c] * d + side[c] * sideways[k >> 1]);
        func_00191200(out, p);
        cell[0] = (u8)((int)out[0] / 1000);
        cell[1] = (u8)((int)out[1] / 1000);
        if (func_0018C160(cell) != 0) {
            area_cell(&a, out);
            func_00191200(out, pos);
            area_cell(&b, out);
            if ((func_0018F6F0(&a, &b, 0) & 0xFFFF) < 3)
                return;
        }
    }
    func_001F1640((u8 *)PS2_PTR(*(u32 *)(t + 0x10)) + 0x40, (short *)cell);
}

/* 0x001F3150, 0x1C4 bytes, matching. Tests record `r` (a PS2 address: from, to) against the terrain walls
 * (0x002E41F0 mode 2) and, unless `keep` is set while the settings flag 8 (0x00669F60) is on, the
 * stage objects (0x0020DDF0 kind 0); sight blocking (SP 0x708 = 2) with `keep`. A flat way under
 * 0.1 is flag 0x8000. The second argument is not used. */
void func_001F3150(int r, int unused, int keep)
{
    u8 *rec = (u8 *)PS2_PTR(r);

    (void)unused;
    *(u32 *)(rec + 0x18) = 0;
    *(float *)(rec + 0x14) = 1.0f;
    {
        u8 *from = (u8 *)PS2_PTR(*(u32 *)rec), *to = (u8 *)PS2_PTR(*(u32 *)(rec + 4));

        v4_sub(STEP, to, from);
    }
    RAY_F(0) = v_dist(STEP, ZERO4);
    v4_normal(STEP_UNIT, STEP);
    if (0.1f > v_distxz(STEP, ZERO4)) {
        *(u32 *)(rec + 0x18) = 0x8000;
        return;
    }
    RAY[8] = keep != 0 ? 2 : 0;
    RAY[9] = func_002E49A0(rec);
    if (RAY[9] != 0) {
        func_002E41F0(rec, 2);
        if (keep == 0 || (*(u32 *)PS2_PTR(0x00669F60) & 8) == 0)
            func_0020DDF0(r, 0);
    }
}

/* 0x001F3360, 0x188 bytes, matching. A weapon sphere's way (`probe`: from, to, unit, radius, range) against
 * the stage objects (0x0020DDF0 kind 3) with attack `atk` (SP 0x70C); SP 0x708 is set when the
 * way is flat (under 0.1). Returns flag 0x200 of the scratchpad record's result (an object
 * struck?). */
int func_001F3360(void *probe, u8 *atk)
{
    u8 *rec = (u8 *)probe, *from, *to;

    *(u32 *)(rec + 0x18) = 0;
    *(float *)(rec + 0x14) = 1.0f;
    from = (u8 *)PS2_PTR(*(u32 *)rec);
    to = (u8 *)PS2_PTR(*(u32 *)(rec + 4));
    v4_sub(STEP, to, from);
    v4_normal(STEP_UNIT, STEP);
    RAY_F(0) = v_dist(STEP, ZERO4);
    RAY[8] = 0;
    RAY_W(0xC) = PS2_ADDR(atk);
    if (0.1f > v_distxz(STEP, ZERO4))
        RAY[8] = RAY[8] | 1;
    RAY[9] = func_002E49A0(rec);
    if (RAY[9] != 0)
        func_0020DDF0(PS2_ADDR(rec), 3);
    return RAY_W(0x38) & 0x200;
}

#pragma push
#pragma opt_loop_invariants off
/* 0x001F34F0, 0x20C bytes, matching. A weapon blade `obj` (two points +0x40 / +0x50, two +0x20 / +0x30) of
 * unit `u` against the stage objects: the cells around the box of the four points are listed
 * (0x002E49A0), then the four ways (+0x40 or +0x50 to +0x20 or +0x30) longer than 0.1 tested
 * (0x0020DDF0 kind 3, attack `atk`) until one strikes (flag 0x200, returned). */
int func_001F34F0(u8 *obj, u8 *u, u8 *atk)
{
    float box[2][4], min;
    int i;

    RAY_W(0x28) = PS2_ADDR(u);
    RAY_W(0x2C) = 0;
    RAY_W(0x30) = 0;
    RAY_W(0x38) = 0;
    RAY_F(0x34) = 1.0f;
    box_of(obj + 0x50, obj + 0x40, box);
    box_add(obj + 0x20, box);
    box_add(obj + 0x30, box);
    RAY_W(0x20) = PS2_ADDR(box[0]);
    RAY_W(0x24) = PS2_ADDR(box[1]);
    RAY[8] = 0;
    RAY[9] = func_002E49A0(REC);
    RAY_W(0xC) = PS2_ADDR(atk);
    if (RAY[9] != 0) {
        min = 0.1f;
        for (i = 0; i <= 3; i++) {
            RAY_W(0x20) = PS2_ADDR(obj + (i >> 1) * 0x10 + 0x40);
            RAY_W(0x24) = PS2_ADDR(obj + (i & 1) * 0x10 + 0x20);
            v4_sub(STEP, PS2_PTR(RAY_W(0x24)), PS2_PTR(RAY_W(0x20)));
            RAY_F(0) = v_dist(STEP, ZERO4);
            if (min <= RAY_F(0)) {
                v4_normal(STEP_UNIT, STEP);
                func_0020DDF0(PS2_ADDR(REC), 3);
                if (RAY_W(0x38) & 0x200)
                    break;
            }
        }
    }
    return RAY_W(0x38) & 0x200;
}
#pragma pop

/* 0x001F3CF0, 0x2C4 bytes. Whether a sphere of radius 45 moves from `a` to `b` without stopping:
 * steps of about 1250 units, each tested 50 lower against the terrain walls (0x002E41F0 mode 0)
 * and the stage objects (0x0020DDF0 kind 5). A way under 0.1 passes. */
int func_001F3CF0(float *a, float *b)
{
    float cur[4], next[4], d[4];
    int n, i, c;

    for (c = 0; c < 4; c++)
        d[c] = b[c] - a[c];
    RAY_F(0) = len3(d);
    if (RAY_F(0) < 0.1f)
        return 1;
    RAY_W(0x24) = PS2_ADDR(next);
    for (c = 0; c < 4; c++)
        next[c] = a[c];
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = 45.0f;
    RAY_W(0x30) = 0;
    RAY[8] = 0;
    n = (int)(0.0008f * RAY_F(0)) + 1;
    for (i = 0; i < n; i++) {
        float t = (float)(i + 1) / (float)n;

        for (c = 0; c < 4; c++)
            cur[c] = next[c];
        for (c = 0; c < 4; c++)
            next[c] = b[c] * t + a[c] * (1.0f - t);
        RAY_W(0x38) = 0;
        RAY_F(0x34) = 1.0f;
        ray_step(cur, next);
        RAY[9] = (u8)func_002E49A0(REC);
        if (RAY[9] != 0) {
            cur[1] += -50.0f;
            next[1] += -50.0f;
            func_002E41F0(REC, 0);
            func_0020DDF0(PS2_ADDR(REC), 5);
            if (RAY[0x38] != 0)
                break;
            next[1] -= -50.0f;
        }
    }
    return i == n;
}

/* 0x001F4280, 0x258 bytes. Walks a sphere of radius 40 (range 40) from `a` to `b` in steps of
 * about 1250 units through the stage objects (0x0020DDF0 kind 2) without stopping (pushes them
 * aside?). */
void func_001F4280(u8 *a, u8 *b)
{
    float *pa = (float *)a, *pb = (float *)b, cur[4], next[4], *dir = (float *)(RAY - 0x20);
    int n, i, c;

    ray_step(pa, pb);
    RAY[8] = 0;
    RAY_W(0x24) = PS2_ADDR(next);
    for (c = 0; c < 4; c++)
        next[c] = pa[c];
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = 40.0f;
    RAY_F(0x30) = 40.0f;
    n = (int)(0.0008f * RAY_F(0)) + 1;
    for (i = 0; i < n; i++) {
        float t = (float)(i + 1) / (float)n;

        for (c = 0; c < 4; c++)
            cur[c] = next[c];
        for (c = 0; c < 4; c++)
            next[c] = pb[c] * t + pa[c] * (1.0f - t);
        RAY_W(0x38) = 0;
        RAY_F(0x34) = 1.0f;
        for (c = 0; c < 4; c++)
            dir[c] = next[c] - cur[c];
        RAY_F(0) = len3(dir);
        RAY[9] = (u8)func_002E49A0(REC);
        if (RAY[9] != 0)
            func_0020DDF0(PS2_ADDR(REC), 2);
    }
}

/* 0x001F45E0, 0x290 bytes. Whether a sphere of radius 10 moves from `a` to `b` without stopping:
 * steps of about 1250 units against the terrain walls (0x002E41F0 mode 2) and the stage objects
 * (0x0020DDF0 kind 0). A way under 0.1 passes. */
int func_001F45E0(float *a, float *b)
{
    float cur[4], next[4], d[4];
    int n, i, c;

    for (c = 0; c < 4; c++)
        d[c] = b[c] - a[c];
    RAY_F(0) = len3(d);
    if (RAY_F(0) < 0.1f)
        return 1;
    RAY_W(0x24) = PS2_ADDR(next);
    for (c = 0; c < 4; c++)
        next[c] = a[c];
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = 10.0f;
    RAY_W(0x30) = 0;
    RAY[8] = 0;
    n = (int)(0.0008f * RAY_F(0)) + 1;
    for (i = 0; i < n; i++) {
        float t = (float)(i + 1) / (float)n;

        for (c = 0; c < 4; c++)
            cur[c] = next[c];
        for (c = 0; c < 4; c++)
            next[c] = b[c] * t + a[c] * (1.0f - t);
        RAY_W(0x38) = 0;
        RAY_F(0x34) = 1.0f;
        ray_step(cur, next);
        RAY[9] = (u8)func_002E49A0(REC);
        if (RAY[9] != 0) {
            func_002E41F0(REC, 2);
            func_0020DDF0(PS2_ADDR(REC), 0);
            if (RAY[0x38] != 0)
                break;
        }
    }
    return i == n;
}

/* One shadow sprite into the VIF packet at SP 0x70000158: a matrix turned to face along `axis`,
 * scaled by `s`, placed at `pos`, then the colour 0x00574D90 (w = `alpha`) in 4-bit fixed point
 * with its third word replaced by `strength` / 128, then the microprogram start (MSCAL 0). */
static void shadow_packet(const float *axis, const float *pos, float s, float alpha, float strength)
{
    float r[4][4], a[4], b[4];
    const float *col = (const float *)PS2_PTR(0x00574D90);
    u32 p = *(u32 *)PS2_PTR(0x70000158);
    u8 *pk = (u8 *)PS2_PTR(p);
    int i, c;

    cross3(a, axis, SCRATCH_ID);
    cross3(b, a, axis);
    for (c = 0; c < 4; c++) {
        r[0][c] = a[c];
        r[1][c] = axis[c];
        r[2][c] = b[c];
        r[3][c] = c == 3 ? 1.0f : 0.0f;
    }
    /* times diag(s, s, s, 1) */
    for (i = 0; i < 4; i++)
        for (c = 0; c < 3; c++)
            r[i][c] *= s;
    for (c = 0; c < 3; c++)
        r[3][c] += pos[c];

    *(u32 *)(pk + 0x0) = 0x10000005;      /* DMA cnt, 5 qwords */
    *(u32 *)(pk + 0x4) = 0;
    *(u32 *)(pk + 0x8) = 0x13000000;
    *(u32 *)(pk + 0xC) = 0x6C058000;      /* UNPACK V4-32 x5 */
    for (i = 0; i < 4; i++)
        for (c = 0; c < 4; c++)
            *(float *)(pk + 0x10 + i * 0x10 + c * 4) = r[i][c];
    *(float *)PS2_PTR(0x00574D9C) = alpha;
    for (c = 0; c < 4; c++)
        *(int *)(pk + 0x50 + c * 4) = (int)(col[c] * 16.0f);
    *(float *)(pk + 0x58) = strength / 128.0f;
    *(u32 *)(pk + 0x60) = 0x10000000;
    *(u32 *)(pk + 0x64) = 0;
    *(u32 *)(pk + 0x68) = 0;
    *(u32 *)(pk + 0x6C) = 0x14000000;     /* MSCAL 0 */
    *(u32 *)PS2_PTR(0x70000158) = p + 0x70;
}

/* 0x001FC020, 0x7DC bytes. Draws the shadows of the current stage's shown objects (list at
 * 0x00732CBC + stage * 0x750, count before it, strengths at +0x80 from the list): for each
 * sub-model of an object with a positive strength, its box centre placed by the object's matrix
 * and dropped on the ground (0x001F2BF0), kept when inside the view (camera matrix +0x140), then
 * a sprite as wide as the box (x, z) faded with the depth (0x00200130's range). Objects of kind
 * '6' (0x001FF100 field 10) face another axis. */
void func_001FC020(void)
{
    u8 *st = (u8 *)PS2_PTR(0x00732670 + *(int *)PS2_PTR(0x7000088C) * 0x750);
    u8 *cam = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0)) + 0x140;
    u32 count = *(u32 *)(st + 0x648), i, j;
    float clip[4], far;

    func_00200130(clip);
    far = clip[0] * (clip[2] - clip[3]);
    for (i = 0; i < count; i++) {
        float strength = *(float *)(st + 0x6CC + i * 4);
        u8 *obj, *grp, *part;

        if (!(0.0f < strength))
            continue;
        obj = (u8 *)PS2_PTR(*(u32 *)(st + 0x64C + i * 4));
        grp = func_001FF140(*(u16 *)(obj + 0x54));
        part = grp + 0x30;
        for (j = 0; j < *(u16 *)(grp + 4); j++, part = func_001FF230(part)) {
            u8 *m = func_00207DC0(*(u16 *)part), rec[0x40];
            float *b0, *b1, mid[4], pos[4], v[4], dx, dz, size, fade, s;
            int c;

            if (m == 0)
                continue;
            b0 = (float *)m;
            b1 = (float *)(m + 0x10);
            for (c = 0; c < 4; c++)
                mid[c] = b0[c] * 0.5f + b1[c] * (1.0f - 0.5f);
            mat_vec(pos, (float *)obj, mid);
            *(u32 *)rec = PS2_ADDR(pos);
            func_001F2BF0(rec);
            pos[1] = *(float *)(rec + 0x10);
            mat_vec(v, (float *)cam, pos);
            if (v[0] < -v[3] || !(v[0] <= v[3]) || v[1] < -v[3] || !(v[1] <= v[3]) ||
                v[2] < -v[3] || !(v[2] <= v[3]))
                continue;
            dx = b1[0] - b0[0];
            dz = b1[2] - b0[2];
            size = sqrtf(dx * dx + dz * dz);
            pos[1] -= size / 20.0f;
            fade = (v[2] - clip[1]) * clip[0];
            fade = fade > 0.0f ? fade : 0.0f;
            fade = fade < far ? fade : far;
            s = 0.75f * (0.35355338f * size);
            if ((func_001FF100(*(u16 *)(obj + 0x54), 10) & 0xFF) == 0x36) {
                /* the original reads a stack vector (sp+0x280) this function never writes */
                float axis6[4] = {0.0f, 0.0f, 0.0f, 0.0f};

                shadow_packet(axis6, pos, s, 255.0f - fade, strength);
            } else {
                shadow_packet((float *)PS2_PTR(0x70000130), pos, s, 255.0f - fade, strength);
            }
        }
    }
}

extern u8 g_00574DE0[];                  /* the units (0x630 bytes each) */

/* 0x001FF760, 0x184 bytes. Draws map object `obj`'s sub-models on the nodes of its unit (+0x6B;
 * when it has a model): each node's matrix (0x0016A190) turned half a turn about Y, times the
 * unit's matrix, strength `f` (0x001FD4B0). */
void func_001FF760(float f, u8 *obj)
{
    float m[4][4];
    u8 *unit = &g_00574DE0[obj[0x6B] * 0x630], *e, *node;
    u32 i;
    u32 list[16], n, k;

    if (*(u32 *)(unit + 0x11C) != 0) {
        e = func_001FF140(*(u16 *)(obj + 0x54));
        n = *(u16 *)(e + 4);
        e += 0x30;
        for (k = 0; k < n; ) {
            list[k++] = PS2_ADDR(e);
            e = (u8 *)func_001FF230(e);
        }
        func_001FF6E0(n, list);
        for (i = 0; i < n; i++) {
            node = func_0016A190(unit, i & 0xFF);
            m4_turn_y(m, node, PI);
            m4_mul(m, unit, m);
            e = (u8 *)PS2_PTR(list[i]);
            OBJ_DRAW(f, obj, *(u16 *)e, m);
        }
    }
}

/* 0x001FF8F0, 0x164 bytes. Draws map object `obj`'s sub-models on the nodes of model `u`
 * (+0x208: nodes of 0x70 bytes, matrix at +0x20) turned half a turn about Y, times u's matrix
 * (+0x1A0), at full strength. */
void func_001FF8F0(u8 *obj, u8 *u)
{
    float m[4][4];
    u32 list[16], n, k;
    u8 *e, *node, *mat;
    u32 i;

    e = func_001FF140(*(u16 *)(obj + 0x54));
    n = *(u16 *)(e + 4);
    e += 0x30;
    for (k = 0; k < n; ) {
        list[k++] = PS2_ADDR(e);
        e = (u8 *)func_001FF230(e);
    }
    func_001FF6E0(n, list);
    node = (u8 *)PS2_PTR(*(u32 *)(u + 0x208));
    for (i = 0; i < n; i++, node += 0x70) {
        m4_turn_y(m, node + 0x20, PI);
        mat = u + 0x1A0;
        m4_mul(m, mat, m);
        e = (u8 *)PS2_PTR(list[i]);
        OBJ_DRAW(1.0f, obj, *(u16 *)e, m);
    }
}

/* 0x001FFAC0, 0x434 bytes. Draws a base's 27 sub-models (map object `obj`, strength `f`) shown
 * for its state (row of the table at 0x0040CDC0: owner kind 0x0034EDB0 and 0x0034EE60), each
 * placed by its own kind (+0xC: 3 the object's matrix, 1 turned by +4, 2 moved by +0x10, else
 * both) times the object's matrix; sub-models 4-7, 12-15 and 20-23 inside 0x003BF990 /
 * 0x003BF9C0. Then the flags (0x002AEE90) from +0x5A unless +0x69 bit 0x10. Nothing while
 * 0x0032E7B0 or without a base (0x00353280). */
void func_001FFAC0(float f, u8 *obj)
{
    int table[0x87], row;
    u8 *base, *g, *part;
    u32 k;

    for (k = 0; k < 0x87; k++)
        table[k] = ((int *)PS2_PTR(0x0040CDC0))[k];
    if (func_0032E7B0() != 0)
        return;
    base = func_00353280(obj);
    if (base == 0)
        return;
    switch (func_0034EDB0(base)) {
    case 1:
        row = func_0034EE60(base) != 0 ? 4 : 1;
        break;
    case 0:
        row = func_0034EE60(base) != 0 ? 3 : 0;
        break;
    default:
        row = 2;
        break;
    }
    g = func_001FF140(*(u16 *)(obj + 0x54));
    if (*(u16 *)(g + 4) != 0x1B)
        return;
    part = g + 0x30;
    for (k = 0; k < 0x1B; k++, part = func_001FF230(part)) {
        u32 id;
        int lit, kind;

        if (table[row * 0x1B + k] == 0)
            continue;
        id = *(u16 *)part;
        if (func_00207CE0(id) == 0)
            continue;
        lit = (k > 3 && k < 8) || (k > 0xB && k < 0x10) || (k > 0x13 && k < 0x18);
        if (lit)
            func_003BF990(PS2_ADDR(obj), k);
        kind = *(int *)(part + 0xC);
        if (kind == 3) {
            OBJ_DRAW(f, obj, id, obj);
        } else {
            float m[4][4], *at = (float *)(part + 0x10);
            int c;

            mat_copy(m, SCRATCH_ID);
            if (kind == 1) {
                vu0_rot_y(m, *(float *)(part + 4));
            } else if (kind == 2) {
                for (c = 0; c < 3; c++)
                    m[3][c] += at[c];
            } else {
                vu0_rot_y(m, *(float *)(part + 4));
                for (c = 0; c < 3; c++)
                    m[3][c] += at[c];
            }
            mat_mul(m, m, (float *)obj);
            OBJ_DRAW(f, obj, id, m);
        }
        if (lit)
            func_003BF9C0();
    }
    if ((obj[0x69] & 0x10) == 0 && obj[0x5A] != 0xFF) {
        int side = (obj[0x69] & 0x20) != 0 ? 1 : 2;

        for (k = 0; k < *(u16 *)(g + 2); k++)
            func_002AEE90(f, obj[0x5A] + k, side);
    }
}
