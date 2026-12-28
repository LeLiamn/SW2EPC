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
#define SW2E_OWN_PROTO_func_002AEE90
void func_002AEE90(int, int, float);
#define FLAG_DRAW(f, k, side) func_002AEE90(k, side, f)
#else
#define OBJ_DRAW(f, o, id, m) func_001FD4B0(f, PS2_ADDR(o), id, PS2_ADDR(m))
#define FLAG_DRAW(f, k, side) func_002AEE90(f, k, side)
#endif
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

/* m4_mul with the arguments evaluated in order, the second one read through a copy. */
#ifndef SW2E_PC
static inline void m4_mul_s(void *out, const void *a, const void *b)
{
    const void *s = b;

    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(s)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi s, s, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}

/* m4_mul with the output evaluated first, then b, then a. */
static inline void m4_mul_o_(const void *a, const void *b, void *out)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#define m4_mul_o(out, a, b) m4_mul_o_(a, b, out)
#else
#define m4_mul_s(out, a, b) m4_mul(out, a, b)
#define m4_mul_o(out, a, b) m4_mul(out, a, b)
#endif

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

/* 0x001F0CD0, 0x2E4 bytes, matching. Picks a free 1000-unit cell behind troop `t`'s unit (+0x14: point
 * +0x40, facing +0x70): ten tries, 500 or 1000 behind and sideways by the five offsets of the
 * table at 0x0040CD80; a try is taken when its cell is free (0x0018C160) and the route back to
 * the unit is short (0x0018F6F0 under 3). Else a free cell of the 5x5 block of +0x10's +0x40
 * (0x001F1640). */
void func_001F0CD0(u8 *t, u8 *cell)
{
    MapCell there, here;
    GroundPos out;
    float at[4], p[4], back[4], shift[4], side[4], sideways[5] = {0.0f, 500.0f, -500.0f, 1000.0f, -1000.0f};
    u32 k;
    float *pos, *fw;
    u8 *u;

    u = (u8 *)PS2_PTR(*(u32 *)(t + 0x14));
    pos = (float *)(u + 0x40);
    fw = (float *)(u + 0x70);
    v4_scale(back, fw, -1.0f);
    v4_cross(side, back, PS2_PTR(0x70000010));
    for (k = 0; k < 10; k++) {
        v4_scale(p, back, (k & 1) == 0 ? 500.0f : 1000.0f);
        v4_scale(shift, side, sideways[k >> 1]);
        v4_add(p, p, shift);
        v4_add(at, pos, p);
        func_00191200(out.f, at);
        cell[0] = (int)out.f[0] / 1000;
        cell[1] = (int)out.f[1] / 1000;
        if (func_0018C160(cell) != 0) {
            SET_CELL(there, out, 5000);
            func_00191200(out.f, pos);
            SET_CELL(here, out, 5000);
            if ((u16)func_0018F6F0(&there.all, &here.all, 0) <= 2)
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

#pragma push
#pragma opt_loop_invariants off
/* 0x001F3CF0, 0x2C4 bytes, matching. Whether a sphere of radius 45 moves from `a` to `b` without stopping:
 * steps of about 1250 units, each tested 50 lower against the terrain walls (0x002E41F0 mode 0)
 * and the stage objects (0x0020DDF0 kind 5). A way under 0.1 passes. */
int func_001F3CF0(float *a, float *b)
{
    float cur[4], next[4];
    int n, i;

    RAY_F(0) = v_dist(a, b);
    if (0.1f > RAY_F(0))
        return 1;
    v4_copy(next, a);
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x24) = PS2_ADDR(next);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = 45.0f;
    RAY_W(0x30) = 0;
    RAY[8] = 0;
    n = (int)(0.0008f * RAY_F(0)) + 1;
    i = 0;
    if (i < n) {
        float one = 1.0f, low = -50.0f;

        do {
            v4_copy(cur, next);
            v4_lerp(next, b, a, (float)(i + 1) / (float)n);
            RAY_W(0x38) = 0;
            RAY_F(0x34) = one;
            v4_sub(STEP, PS2_PTR(RAY_W(0x24)), PS2_PTR(RAY_W(0x20)));
            RAY_F(0) = v_dist(STEP, ZERO4);
            v4_normal(STEP_UNIT, STEP);
            RAY[9] = func_002E49A0(REC);
            if (RAY[9] != 0) {
                cur[1] += low;
                next[1] += low;
                func_002E41F0(REC, 0);
                func_0020DDF0(PS2_ADDR(REC), 5);
                if (RAY[0x38] != 0)
                    break;
                next[1] -= low;
            }
            i++;
        } while (i < n);
    }
    return i == n;
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
/* 0x001F4280, 0x258 bytes, matching. Walks a sphere of radius 40 (range 40) from `a` to `b` in steps of
 * about 1250 units through the stage objects (0x0020DDF0 kind 2) without stopping (pushes them
 * aside?). */
void func_001F4280(u8 *a, u8 *b)
{
    float cur[4], next[4];
    int n, i;

    v4_sub(STEP, b, a);
    RAY_F(0) = v_dist(STEP, ZERO4);
    v4_normal(STEP_UNIT, STEP);
    RAY[8] = 0;
    v4_copy(next, a);
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x24) = PS2_ADDR(next);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = 40.0f;
    RAY_F(0x30) = 40.0f;
    n = (int)(0.0008f * RAY_F(0)) + 1;
    i = 0;
    if (i < n) {
        float one = 1.0f;

        do {
            v4_copy(cur, next);
            v4_lerp(next, b, a, (float)(i + 1) / (float)n);
            RAY_W(0x38) = 0;
            RAY_F(0x34) = one;
            v4_sub(STEP, PS2_PTR(RAY_W(0x24)), PS2_PTR(RAY_W(0x20)));
            RAY_F(0) = v_dist(STEP, ZERO4);
            RAY[9] = func_002E49A0(REC);
            if (RAY[9] != 0)
                func_0020DDF0(PS2_ADDR(REC), 2);
            i++;
        } while (i < n);
    }
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
/* 0x001F45E0, 0x290 bytes, matching. Whether a sphere of radius 10 moves from `a` to `b` without stopping:
 * steps of about 1250 units against the terrain walls (0x002E41F0 mode 2) and the stage objects
 * (0x0020DDF0 kind 0). A way under 0.1 passes. */
int func_001F45E0(float *a, float *b)
{
    float cur[4], next[4];
    int n, i;

    RAY_F(0) = v_dist(a, b);
    if (0.1f > RAY_F(0))
        return 1;
    v4_copy(next, a);
    RAY_W(0x20) = PS2_ADDR(cur);
    RAY_W(0x24) = PS2_ADDR(next);
    RAY_W(0x28) = 0;
    RAY_F(0x2C) = 10.0f;
    RAY_W(0x30) = 0;
    RAY[8] = 0;
    n = (int)(0.0008f * RAY_F(0)) + 1;
    i = 0;
    if (i < n) {
        float one = 1.0f;

        do {
            v4_copy(cur, next);
            v4_lerp(next, b, a, (float)(i + 1) / (float)n);
            RAY_W(0x38) = 0;
            RAY_F(0x34) = one;
            v4_sub(STEP, PS2_PTR(RAY_W(0x24)), PS2_PTR(RAY_W(0x20)));
            RAY_F(0) = v_dist(STEP, ZERO4);
            v4_normal(STEP_UNIT, STEP);
            RAY[9] = func_002E49A0(REC);
            if (RAY[9] != 0) {
                func_002E41F0(REC, 2);
                func_0020DDF0(PS2_ADDR(REC), 0);
                if (RAY[0x38] != 0)
                    break;
            }
            i++;
        } while (i < n);
    }
    return i == n;
}
#pragma pop

/* A sub-model of a map object. */
typedef struct {
    u16 id, pad2;
    float turn;              /* +4 */
    u8 pad08[4];
    int place;               /* +0xC 1 turned, 2 moved, 3 as the object, else both */
    float at[4];             /* +0x10 */
} SubModel;

/* A map object's sub-models. */
typedef struct {
    u16 h0, flags, count;    /* +2 how many flags, +4 sub-models */
    u8 pad06[0x2A];
} SubModels;

/* The packet cursor, and one word added at it. */
#ifndef SW2E_PC
#define PKT (*(u32 **)0x70000158)
#define PKT_SET(p) (PKT = (p))
#define put(v) (*PKT++ = (v))
#else
#define PKT PS2_GETP(u32 *, 0x70000158)
#define PKT_SET(p) PS2_SETP(0x70000158, p)
static inline void put(u32 v)
{
    u32 *p = PKT;

    *p = v;
    PKT_SET(p + 1);
}
#endif

/* A DMA tag (`tag`, no address) at the cursor. */
static inline void put_tag(u32 tag)
{
    u32 *p = PKT;

    p[0] = tag;
    p[1] = 0;
    PKT_SET(p + 2);
}

extern float g_00574D90[4];              /* the sprites' colour, [3] its opacity */

/* One shadow sprite into the VIF packet at SP 0x70000158: a matrix turned to face along `axis`,
 * as wide as 0.27 `size`, placed at `pos`, then the colour 0x00574D90 (w = `alpha`) in 4-bit
 * fixed point with its third word replaced by `strength` / 128, then the microprogram start
 * (MSCAL 0). */
static inline void shadow_packet(float *axis, float *pos, float size, float alpha, float strength)
{
    float q, a[4], b[4], grow[4][4], m[4][4];
    u32 *p;

    m4_unit(grow);
    size = 0.75f * (0.35355338f * size);
    grow[0][0] = grow[1][1] = grow[2][2] = size;
    v4_cross(a, axis, SCRATCH_ID);
    v4_cross(b, a, axis);
    b[3] = 0.0f;
    a[3] = 0.0f;
    v4_copy(m[0], a);
    v4_copy(m[1], axis);
    v4_copy(m[2], b);
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    m4_mul_s(m, grow, m);
    m4_move(m, m, pos);

    put_tag(0x10000005);
    put(0x13000000);
    put(0x6C058000);                 /* UNPACK V4-32 x5 */
    p = PKT;
    {
        u32 *e = p + 16;

        m4_copy(p, m);
        PKT_SET(e);
    }
    g_00574D90[3] = alpha;
    v4_ftoi4(PKT, g_00574D90);
    q = strength / 128.0f;
    PKT[2] = *(u32 *)&q;
    PKT_SET(PKT + 4);
    put_tag(0x10000000);
    put(0);
    put(0x14000000);                 /* MSCAL 0 */
}

/* Whether a point through the camera's matrix falls outside the view. */
static inline int off_view(float *v)
{
    float w = v[3];

    if (v[0] < -w || v[0] > w)
        return 1;
    if (v[1] < -w || v[1] > w)
        return 1;
    if (v[2] < -w || v[2] > w)
        return 1;
    return 0;
}

/* A stage's shown objects. */
typedef struct {
    u8 pad000[0x648];
    u32 count;               /* +0x648 */
    ps2ptr obj[32];          /* +0x64C */
    float shade[33];         /* +0x6CC how dark their shadows are */
} StageShown;

extern StageShown g_00732670[];
extern ps2ptr g_0045D2C0;                /* the camera */

/* What the ground search 0x001F2BF0 takes and gives. */
typedef struct {
    SW2E_PFIELD(float *) at; /* the point */
    u8 pad04[12];
    float height;            /* +0x10 of the ground below */
    u8 pad14[0x1C];
    float normal[4];         /* +0x30 the ground's */
} GroundBelow;

/* 0x001FC020, 0x7DC bytes, matching. Draws the shadows of the current stage's shown objects (list at
 * 0x00732CBC + stage * 0x750, count before it, strengths at +0x80 from the list): for each
 * sub-model of an object with a positive strength, its box centre placed by the object's matrix
 * and dropped on the ground (0x001F2BF0), kept when inside the view (camera matrix +0x140), then
 * a sprite as wide as the box (x, z) faded with the depth (0x00200130's range). Objects of kind
 * '6' (0x001FF100 field 10) lie along the ground's slope, the others flat. */
void func_001FC020(void)
{
    GroundBelow below;
    float at[4], range[4], seen[4];
    StageShown *st = &g_00732670[*(int *)PS2_PTR(0x7000088C)];
    u32 count = st->count;
    float *shade;
    u32 i, j;
    ps2ptr *obj;
    float far, fade;

    func_00200130(range);
    far = range[0] * (range[2] - range[3]);
    obj = st->obj;
    shade = st->shade;
    for (i = 0; i < count; i++, obj++, shade++) {
        float none = 0.0f;

        if (none < *shade) {
            SubModels *set = (SubModels *)func_001FF140(*(u16 *)((u8 *)PS2_PTR(*obj) + 0x54));
            u8 *part = (u8 *)set + 0x30;

            for (j = 0; j < set->count; j++, part = func_001FF230(part)) {
                float *box = (float *)func_00207DC0(*(u16 *)part);
                float size;

                if (box == 0)
                    continue;
                v4_lerp(at, box, box + 4, 0.5f);
                m4_apply(at, PS2_PTR(*obj), at);
                SW2E_PSET(below.at, at);
                func_001F2BF0((u8 *)&below);
                at[1] = below.height;
                m4_apply(seen, (u8 *)PS2_PTR(g_0045D2C0) + 0x140, at);
                if (off_view(seen))
                    continue;
                size = v_distxz(box, box + 4);
                at[1] -= size / 20.0f;
                fade = seen[2] - range[1];
                fade = fade * range[0];
                fade = f_max(fade, none);
                fade = f_min(fade, far);
                fade = 255.0f - fade;
                if ((u8)func_001FF100(*(u16 *)((u8 *)PS2_PTR(*obj) + 0x54), 10) == 0x36)
                    shadow_packet(below.normal, at, size, fade, *shade);
                else
                    shadow_packet((float *)PS2_PTR(0x70000130), at, size, fade, *shade);
            }
        }
    }
}

extern u8 g_00574DE0[];                  /* the units (0x630 bytes each) */

/* 0x001FF6E0, 0x80 bytes, matching. Sorts the `n` node addresses of `list` by the nodes' first
 * halfword (an insertion sort). */
static void func_001FF6E0(int n, u32 *list)
{
    u16 *node;
    int i, k;
    u32 *next, *at;

    i = 1;
    if (1 < n) {
        next = list + 1;
        do {
            k = i - 1;
            node = (u16 *)PS2_PTR(*next);
            if (k >= 0) {
                at = list + k;
                do {
                    at[1] = *at;
                    if (*(u16 *)PS2_PTR(*at) <= *node)
                        break;
                    k--;
                    at--;
                } while (k >= 0);
            }
            i++;
            list[k + 1] = PS2_ADDR(node);
            next++;
        } while (i < n);
    }
}

/* 0x001FF760, 0x184 bytes, matching. Draws map object `obj`'s sub-models on the nodes of its unit (+0x6B;
 * when it has a model): each node's matrix (0x0016A190) turned half a turn about Y, times the
 * unit's matrix, strength `f` (0x001FD4B0). */
void func_001FF760(float f, u8 *obj)
{
    float m[4][4];
    u8 *unit = &g_00574DE0[obj[0x6B] * 0x630], *e, *node;
    u32 i;
    u32 list[16], n, k;

    if (*(u32 *)(unit + 0x11C) == 0)
        return;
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
        m4_mul_s(m, unit, m);
        e = (u8 *)PS2_PTR(list[i]);
        OBJ_DRAW(f, obj, *(u16 *)e, m);
    }
}

/* 0x001FF8F0, 0x164 bytes, matching. Draws map object `obj`'s sub-models on the nodes of model `u`
 * (+0x208: nodes of 0x70 bytes, matrix at +0x20) turned half a turn about Y, times u's matrix
 * (+0x1A0), at full strength. */
void func_001FF8F0(u8 *obj, u8 *u)
{
    float m[4][4];
    u32 list[16], n, k;
    u8 *e, *node;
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
        m4_mul_o(m, u + 0x1A0, m);
        e = (u8 *)PS2_PTR(list[i]);
        OBJ_DRAW(1.0f, obj, *(u16 *)e, m);
    }
}

/* Whether sub-model `k` of a base is one of those lit apart. */
#define IS_LIT(k) (((k) >= 4 && (k) <= 7) || ((k) >= 12 && (k) <= 15) || ((k) >= 20 && (k) <= 23))

/* 0x001FFAC0, 0x434 bytes, matching. Draws a base's 27 sub-models (map object `obj`, strength `f`) shown
 * for its state (row of the table at 0x0040CDC0: owner kind 0x0034EDB0 and 0x0034EE60), each
 * placed by its own kind (+0xC: 3 the object's matrix, 1 turned by +4, 2 moved by +0x10, else
 * both) times the object's matrix; sub-models 4-7, 12-15 and 20-23 inside 0x003BF990 /
 * 0x003BF9C0. Then the flags (0x002AEE90) from +0x5A unless +0x69 bit 0x10. Nothing while
 * 0x0032E7B0 or without a base (0x00353280). */
void func_001FFAC0(float f, u8 *obj)
{
    float m[4][4];
    /* the sub-models shown: free, held, neither, then the first two while attacked */
    int shown[5][27] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    };
    u32 n;
    SubModel *part;
    int side;
    u32 k;
    u8 *base;
    u32 first;
    SubModels *g;
    u32 id;
    int row;

    if (func_0032E7B0() != 0)
        return;
    base = func_00353280(obj);
    if (base == 0)
        return;
    switch (func_0034EDB0(base)) {
    default:
        row = 2;
        break;
    case 0:
        row = func_0034EE60(base) ? 3 : 0;
        break;
    case 1:
        row = func_0034EE60(base) ? 4 : 1;
        break;
    }
    g = (SubModels *)func_001FF140(*(u16 *)(obj + 0x54));
    n = g->count;
    if (n != 27)
        return;
    part = (SubModel *)((u8 *)g + 0x30);
    for (k = 0; k < n; k++, part = (SubModel *)func_001FF230((u8 *)part)) {
        if (shown[row][k] != 0) {
            id = part->id;

            if (func_00207CE0(id) != 0) {
                if (IS_LIT(k))
                    func_003BF990(PS2_ADDR(obj), k);
                if (part->place == 3) {
                    OBJ_DRAW(f, obj, id, obj);
                } else {
                    if (part->place == 1) {
                        m4_turn_y(m, SCRATCH_ID, part->turn);
                    } else if (part->place == 2) {
                        m4_move(m, SCRATCH_ID, part->at);
                    } else {
                        m4_turn_y(m, SCRATCH_ID, part->turn);
                        m4_move(m, m, part->at);
                    }
                    m4_mul_s(m, obj, m);
                    OBJ_DRAW(f, obj, id, m);
                }
                if (IS_LIT(k))
                    func_003BF9C0();
            }
        }
    }
    if (!(obj[0x69] & 0x10)) {
        first = obj[0x5A];
        if (first != 0xFF) {
            side = obj[0x69] & 0x20 ? 1 : 2;

            for (k = 0; k < g->flags; k++)
                FLAG_DRAW(f, first + k, side);
        }
    }
}
