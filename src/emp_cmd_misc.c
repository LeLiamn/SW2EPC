/*
 * emp_cmd_misc.c - Empire mode: small state machines of the command screens and helpers about
 * officers, forces and regions. Original file name unknown (0x003C0060-).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses. Officers are 0-0x19E, forces 0-func_0030AB90().
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00327E90   /* the original callers here see it this way */
int func_00327E90(void);
#endif
#define SW2E_FILE_EMP_CMD_MISC_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define SEED (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (SEED = SEED * 0x41C64E6D + 0x3039, (SEED >> 16) & 0xFFFF)

extern u32 g_007BEAD4[];
extern int g_0045D818[2];                /* (small data) a step and a value */
extern int g_0045D81C;
/* The scene manager (0x0045D880, see main.c): one object, reached through lui / %lo. */
extern struct {
    float update_arg;
    u32 result;
    int quit, skip_update_test, force_draw;
    int previous;            /* 0x0045D894 */
    int current;             /* 0x0045D898 */
    int return_to;           /* 0x0045D89C state to return to */
    int requested;           /* 0x0045D8A0 requested state (0x18 = none) */
} g_0045D880;
extern int g_0045D820;
extern u8 g_0069395E[];
extern u32 g_007BEBB0[6];

void func_002DB570(int a);
void func_002DB700(void);
int func_0017DDA0(void);
void func_0017DF10(void);
int func_003C1850(void);

int func_003C0830(int o);
int func_003C0C60(int f, int g);

/* Whether `o` is an officer number. */
static inline int officer_ok(int o)
{
    return o >= 0 && o < 0x19F;
}

/* Whether `f` is a force number. */
static inline int force_ok(int f)
{
    return f >= 0 && f < func_0030AB90();
}

/* 0x003C0060, 0xC bytes, matching. */
u32 func_003C0060(void)
{
    return (*g_007BEAD4);
}

/* 0x003C0070, 0x8 bytes, matching. */
int *func_003C0070(void)
{
    return g_0045D818;
}

/* 0x003C0080, 0xC bytes, matching. Resets a step pair. */
void func_003C0080(int *p)
{
    p[0] = 0;
    p[1] = 0;
}

/* 0x003C0090, 0x3C bytes, matching. Step 0: starts fade 6. */
void func_003C0090(void)
{
    int *st = PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6BC));

    func_003A9070(1);
    func_002DB570(6);
    *st = 1;
}

/* 0x003C00D0, 0x38 bytes, matching. Step 1: waits for the fade. */
void func_003C00D0(void)
{
    int *st = PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6BC));

    if (func_002DB750() == 0)
        *st = 2;
}

/* 0x003C0110, 0x40 bytes, matching. Step 2 (first kind). */
void func_003C0110(void)
{
    int *p = (int *)func_002FC2C0();

    func_003C0080((int *)PS2_PTR(p[0x1AF]));
    func_002FC560();
    func_003A9070(0);
    *p = 0;
}

/* 0x003C0150, 0x40 bytes, matching. Step 2 (second kind). */
void func_003C0150(void)
{
    int *p = (int *)func_002FC2C0();

    func_003C0080((int *)PS2_PTR(p[0x1AF]));
    func_002FC660();
    func_003A9070(0);
    *p = 0;
}

/* 0x003C0190, 0x40 bytes, matching. */
void func_003C0190(void)
{
    switch (*PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6BC))) {
    case 1:
        func_002DB700();
        break;
    }
}

/* 0x003C01D0, 0x78 bytes, matching. */
int func_003C01D0(void)
{
    switch (*PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6BC))) {
    case 0:
        func_003C0090();
        break;
    case 1:
        func_003C00D0();
        break;
    case 2:
        func_003C0110();
        break;
    }
    return 5;
}

/* 0x003C0250, 0x40 bytes, matching. */
void func_003C0250(void)
{
    switch (*PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6BC))) {
    case 1:
        func_002DB700();
        break;
    }
}

/* 0x003C0290, 0x78 bytes, matching. */
int func_003C0290(void)
{
    switch (*PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6BC))) {
    case 0:
        func_003C0090();
        break;
    case 1:
        func_003C00D0();
        break;
    case 2:
        func_003C0150();
        break;
    }
    return 5;
}

/* 0x003C0310, 0x24 bytes, matching. */
void func_003C0310(void)
{
    func_002DB570(5);
    g_0045D818[0] = 1;
}

/* 0x003C0340, 0x34 bytes, matching. */
void func_003C0340(void)
{
    int *p = g_0045D818;

    if (func_002DB750() == 0)
        *p = 2;
}

/* Pushes `next` into the scene history. */
static inline void push_scene(void)
{
    if (g_0045D880.requested < 0x18 && g_0045D880.current != g_0045D880.requested) {
        g_0045D880.previous = g_0045D880.current;
        g_0045D880.current = g_0045D880.requested;
        g_0045D880.return_to = 0x18;
    } else {
        g_0045D880.previous = g_0045D880.current;
        g_0045D880.current = g_0045D880.return_to;
        g_0045D880.return_to = g_0045D880.requested;
    }
}

/* 0x003C0380, 0x244 bytes, matching. Leaves for the next scene (by func_00327E20's mode). */
void func_003C0380(void)
{
    int *st = g_0045D818;
    int m = func_00327E20();

    if (g_0045D81C != 0) {
        if (m == 0) {
            func_0030E090(0x10);
            func_002FC2D0();
            if (g_0045D880.return_to >= 0x18 && g_0045D880.requested >= 0x18)
                g_0045D880.return_to = 0x12;
        } else if (m == 1) {
            func_0030E090(0x15);
            func_002FC630();
            if (g_0045D880.return_to >= 0x18 && g_0045D880.requested >= 0x18)
                g_0045D880.return_to = 0x12;
        } else if (m == 2) {
            func_0030E090(0x1F);
            if (g_0045D880.return_to >= 0x18 && g_0045D880.requested >= 0x18)
                g_0045D880.return_to = 0x12;
        }
        push_scene();
    } else {
        if (g_0045D880.return_to >= 0x18 && g_0045D880.requested >= 0x18)
            g_0045D880.return_to = 1;
        push_scene();
    }
    func_003C0080(st);
}

/* 0x003C05D0, 0x34 bytes, matching. */
void func_003C05D0(void)
{
    switch (g_0045D818[0]) {
    case 1:
        func_002DB700();
        break;
    }
}

/* 0x003C0610, 0x10C bytes, matching. The leaving steps: fade, wait, then the next scene. */
int func_003C0610(void)
{
    int r = 5;
    int *st = g_0045D818;

    switch (st[0]) {
    case 0:
        func_003C0310();
        break;
    case 1:
        func_003C0340();
        break;
    case 2:
        func_0017DF10();
        func_001B8F60(0, 6, 8);
        st[0] = 3;
        break;
    case 3: {
        int busy;

        if (g_0069395E[0] == 0 || g_0069395E[0] == 0xFF)
            busy = 0;
        else
            busy = 1;

        if (!busy && func_0017DDA0() == 0)
            st[0] = 4;
        break;
    }
    case 4:
        func_003C0380();
        r = 0;
        break;
    }
    return r;
}

/* 0x003C0720, 0x8 bytes, matching. */
int func_003C0720(void)
{
    return g_0045D820;
}

/* 0x003C0730, 0x38 bytes, matching. */
void func_003C0730(void)
{
    g_007BEBB0[0] = 0x19F;
    g_007BEBB0[1] = 0x19F;
    g_007BEBB0[2] = 0x19F;
    g_007BEBB0[3] = 0x19F;
    g_007BEBB0[4] = 0x19F;
    g_007BEBB0[5] = 0x19F;
}

/* 0x003C0770, 0x1C bytes, matching. */
void func_003C0770(void)
{
    func_003C0730();
}

/* 0x003C0790, 0x40 bytes, matching. */
int func_003C0790(int o)
{
    int ok;

    ok = o >= 0 && o < 0x19F;
    if (ok == 0)
        return 0;
    return func_002F2840(o) != 0;
}

/* 0x003C07D0, 0x5C bytes, matching. Officer `o`'s rank from its merit (-1 for none). */
int func_003C07D0(int o)
{
    int ok;

    ok = o >= 0 && o < 0x19F;
    if (ok == 0)
        return -1;
    return (int)func_002F34E0(o) / 10000 + 2;
}

/* 0x003C0830, 0x60 bytes, matching. Whether officer `o` may rise. */
int func_003C0830(int o)
{
    int ok;

    ok = o >= 0 && o < 0x19F;
    if (ok == 0)
        return 0;
    return func_002F33F0(o) >= func_003C07D0(o);
}

#pragma push
#pragma opt_propagation off
/* 0x003C0890, 0x6C bytes, matching. */
int func_003C0890(int a)
{
    int k;
    int n = 0;

    for (k = 0; k < 8; k++) {
        if (func_0030C7F0(a, k) != 0)
            n++;
    }
    return n;
}
#pragma pop

/* 0x003C0900, 0xB0 bytes, matching. The four officers of the screen (defaults 0x28, 0x2E, 0x151, 0x29). */
void func_003C0900(void)
{
    int v;
    u32 t[4];
    u8 *p = func_003B5E90();
    int k;
    u32 *q;
    int ok;

    t[0] = func_00337A10(0x28);
    t[1] = func_00337A10(0x2E);
    t[2] = func_00337A10(0x151);
    t[3] = func_00337A10(0x29);
    for (k = 0, q = t; k < 4; k++, p += 4, q++) {
        v = *(int *)(p + 0x72C);
        ok = v >= 0 && v < 0x19F;
        if (ok)
            *q = v;
        func_0032E8A0(k, *q);
    }
}

/* 0x003C09B0, 0x2AC bytes, matching. The rank force `f` may take (by its size and holdings). */
int func_003C09B0(int f)
{
    u8 buf[112];
    u16 v = func_002F9550(f);
    int n;

    func_0030BBD0(func_002FB2D0(f), 1);
    n = func_0030B3B0((int *)(buf));
    func_0030B330();
    if (func_003C1850() == 0 && v >= 0x38 && v < 0x40 && func_003C0890(f) >= 7)
        return 0x40;
    if (func_003C1850() == 0 && v >= 0x30 && v < 0x38 && func_003C0890(f) >= 6)
        return 0x38;
    if (func_003C1850() == 0 && v >= 0x28 && v < 0x30 && func_003C0890(f) >= 5)
        return 0x30;
    if (func_003C1850() == 0 && v >= 0x20 && v < 0x28 && func_003C0890(f) >= 4)
        return 0x28;
    if (func_003C1850() == 0 && v >= 0x16 && v < 0x20 && func_003C0890(f) >= 3)
        return 0x20;
    if (func_003C1850() == 0 && v >= 0xC && v < 0x16 && func_003C0890(f) >= 2)
        return 0x16;
    if (func_003C1850() == 0 && v >= 0 && v < 0xC && func_003C0890(f) >= 2 && n >= 3)
        return 0xC;
    if (v == 100) {
        if (func_003C1850() != 0) {
            if (n >= 3)
                return 0;
        } else if (func_003C0890(f) > 0)
            return 0;
    }
    return 100;
}

/* 0x003C0C60, 0xBC bytes, matching. Whether forces `f` and `g` are allied (relation 1-3). */
int func_003C0C60(int f, int g)
{
    int ok;

    ok = f >= 0 && f < func_0030AB90();
    if (ok == 0)
        return 0;
    ok = g >= 0 && g < func_0030AB90();
    if (ok == 0)
        return 0;
    switch (func_002F9C90(f, g)) {
    case 1:
    case 2:
    case 3:
        return 1;
    }
    return 0;
}

/* Whether `o` is an officer number (the form kept in a register). */
static inline int officer_ok3(int o)
{
    int ok = 0;

    if (o < 0)
        ;
    else if (o < 0x19F)
        ok = 1;
    return ok;
}

/* 0x003C0D20, 0x214 bytes, matching. An officer for the player's ruler: one of the five set ones if
 * possible, else the one with the most merit who may rise, else the first possible (0x29 for
 * none). */
int func_003C0D20(int skip)
{
    int me = func_00327820(), best = -1, k, top;
    int a = func_00327AE0(0), b = func_00327AE0(1), c = func_00327AE0(2), d = func_00327AE0(3);
    int e = func_00327870();

    top = best;

    for (k = 0; k < 0x19F; k++) {
        if (!officer_ok3(k) || k == me || k == skip || func_0032EB40(me, k, 0) == 0)
            continue;
        if (k == a)
            return k;
        if (k == b)
            return k;
        if (k == c)
            return k;
        if (k == d)
            return k;
        if (k == e)
            return k;
        if (func_003C0830(k) != 0) {
            int m = func_002F34E0(k);

            if (top < m) {
                best = k;
                top = m;
            }
        }
    }
    if (best == -1) {
        for (k = 0; k < 0x19F; k++) {
            if (officer_ok3(k) && k != me && k != skip && func_0032EB40(me, k, 0) != 0) {
                best = k;
                break;
            }
        }
    }
    if (best == -1)
        best = func_00337A10(0x29);
    return best;
}

/* 0x003C0F40, 0x9C bytes, matching. Whether regions `a` and `b` have the same owner. */
int func_003C0F40(int a, int b)
{
    int ok;

    ok = a >= 0 && a < func_0030AB90();
    if (ok == 0)
        return 0;
    if (b >= 0) {
        if (b >= func_0030AB90())
            return 0;
        ok = func_0030AFF0(a) == func_0030AFF0(b);
        return ok;
    }
    return 0;
}

/* 0x003C0FE0, 0x9C bytes, matching. Whether force `f` is at war (relation 3) with region `r`'s owner. */
int func_003C0FE0(int f, int r)
{
    int ok;

    ok = f >= 0 && f < func_0030AB90();
    if (ok == 0)
        return 0;
    ok = r >= 0 && r < func_0030AB90();
    if (ok == 0)
        return 0;
    return func_002F9C90(f, func_0030AFF0(r)) == 3;
}

/* 0x003C1080, 0xA0 bytes, matching. Whether regions `a` and `b`'s owners are allied. */
int func_003C1080(int a, int b)
{
    int ok;

    ok = a >= 0 && a < func_0030AB90();
    if (ok == 0)
        return 0;
    ok = b >= 0 && b < func_0030AB90();
    if (ok == 0)
        return 0;
    return func_003C0C60(func_0030AFF0(a), func_0030AFF0(b));
}

/* 0x003C1120, 0xDC bytes, matching. Whether officer `o` serves a force allied to the player's. */
int func_003C1120(int o)
{
    int me, f, g, ok;

    ok = o >= 0 && o < 0x19F;
    if (ok == 0)
        return 0;
    if (func_002F3BB0(o) == 0)
        return 0;
    if (func_002F3BB0(o) == 3)
        return 0;
    if (func_002F4080(o) >= 0x19)
        return 0;
    me = func_00327820();
    f = func_002F4080(me);
    g = func_002F4080(o);
    if (o == me)
        return 0;
    return func_003C0C60(f, g);
}

/* Whether `o` is an officer number (another form). */
static inline int officer_ok2(int o)
{
    int ok = 0;

    if (o < 0)
        goto done;
    if (o >= 0x19F)
        goto done;
    ok = 1;
done:
    return ok;
}

/* 0x003C1200, 0x124 bytes, matching. Officers of region `r`'s owner placed in `r`, of rank kind 2,
   with at least `v`. */
int func_003C1200(int r, int v)
{
    int n = 0, f, k;
    int ok;

    ok = r >= 0 && r < func_0030AB90();
    if (ok == 0)
        return 0;
    f = func_0030AFF0(r);
    for (k = 0; k < 0x19F; k++) {
        if (officer_ok2(k) && func_002F3BB0(k) != 0 && func_002F3BB0(k) != 3 && f == func_002F4080(k)
            && r == func_002F5CC0(k) && func_002F3E30(k) == 2 && func_002F3770(k) >= v)
            n++;
    }
    return n;
}

/* 0x003C1330, 0x124 bytes, matching. The same for rank kind 1. */
int func_003C1330(int r, int v)
{
    int n = 0, f, k;
    int ok;

    ok = r >= 0 && r < func_0030AB90();
    if (ok == 0)
        return 0;
    f = func_0030AFF0(r);
    for (k = 0; k < 0x19F; k++) {
        if (officer_ok2(k) && func_002F3BB0(k) != 0 && func_002F3BB0(k) != 3 && f == func_002F4080(k)
            && r == func_002F5CC0(k) && func_002F3E30(k) == 1 && func_002F3770(k) >= v)
            n++;
    }
    return n;
}

extern int g_007BEBD0[0x19];             /* a force's connected regions (0x19 ends the list) */

#pragma push
#pragma opt_propagation off
/* 0x003C1460, 0x114 bytes, matching. Force `f`'s officers of rank kind `kind` with at least `v`. */
int func_003C1460(int kind, int f, int v)
{
    int n = 0;
    int k;
    int ok;

    ok = f >= 0 && f < func_0030AB90();
    if (ok == 0)
        return 0;
    for (k = 0; k < 0x19F; k++) {
        if (officer_ok(k) && func_002F3BB0(k) != 0 && func_002F3BB0(k) != 3 && f == func_002F4080(k)
            && kind == func_002F3E30(k) && func_002F3770(k) >= v)
            n++;
    }
    return n;
}

/* 0x003C1580, 0x164 bytes, matching. The same leaving out four officers. */
int func_003C1580(int kind, int f, int v, u32 x1, u32 x2, u32 x3, u32 x4)
{
    int n = 0;
    int k;
    int ok;

    ok = f >= 0 && f < func_0030AB90();
    if (ok == 0)
        return 0;
    for (k = 0; k < 0x19F; k++) {
        if (officer_ok(k) && func_002F3BB0(k) != 0 && func_002F3BB0(k) != 3 && f == func_002F4080(k)
            && kind == func_002F3E30(k) && func_002F3770(k) >= v && k != x1 && k != x2 && k != x3
            && k != x4)
            n++;
    }
    return n;
}

/* 0x003C16F0, 0x158 bytes, matching. The same for `f` and its allies. */
int func_003C16F0(int kind, int f, int v)
{
    int n = 0;
    int k;
    int ok;

    ok = f >= 0 && f < func_0030AB90();
    if (ok == 0)
        return 0;
    for (k = 0; k < 0x19F; k++) {
        int g = func_002F4080(k);

        if (force_ok(g) && officer_ok(k) && func_002F3BB0(k) != 0
            && func_002F3BB0(k) != 3 && (func_003C0C60(f, g) != 0 || f == g)
            && kind == func_002F3E30(k) && func_002F3770(k) >= v)
            n++;
    }
    return n;
}
#pragma pop

/* 0x003C1850, 0x50 bytes, matching. Whether the game mode is 0-5. */
int func_003C1850(void)
{
    switch (func_00327C00()) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return 1;
    default:
        return 0;
    }
}

/* 0x003C18A0, 0xE4 bytes, matching. Whether one of the 12 pending moves goes from region `a` to `b`. */
int func_003C18A0(int a, int b)
{
    int x = 0x19, y = 0x19, k;

    if (!force_ok(a))
        return 0;
    if (!force_ok(b))
        return 0;
    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &x, &y) != 0 && a == x && b == y)
            return 1;
    }
    return 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003C1990, 0x3C bytes, matching. */
void func_003C1990(void)
{
    int k;

    for (k = 0; k < 0x19; k++)
        g_007BEBD0[k] = 0x19;
}
#pragma pop

/* 0x003C19D0, 0x1A0 bytes, matching. Force `f`'s regions linked to its ruler's region. */
void func_003C19D0(int f)
{
    int j;
    int home = func_002F5CC0(func_002F8F20(f)), n, i;

    func_003C1990();
    g_007BEBD0[0] = home;
    i = 0;
    n = 1;
    do {
        int r = g_007BEBD0[i++];

        for (j = 0; j < 6; j++) {
            int x = func_0030AD20(r, j), o, k, seen;

            if (!force_ok(x))
                continue;
            o = func_0030AFF0(x);
            if (!force_ok(o))
                continue;
            if (x == home)
                continue;
            if (o != f)
                continue;
            seen = 0;
            for (k = 0; k < n; k++) {
                if (x == g_007BEBD0[k])
                    seen = 1;
            }
            if (!seen)
                g_007BEBD0[n++] = x;
        }
    } while (i != n);
}

/* 0x003C1B70, 0x4C bytes, matching. Whether region `r` is in that list. */
int func_003C1B70(int r)
{
    int *p;

    if (g_007BEBD0[0] != 0x19) {
        p = g_007BEBD0;
        do {
            if (r == *p)
                return 1;
            p++;
        } while (*p != 0x19);
    }
    return 0;
}

/* 0x003C1BC0, 0x304 bytes. Whether force `f` reaches region `b` from region `a` through regions
 * of forces it is at war with. */
#pragma push
#pragma opt_unroll_loops on
int func_003C1BC0(int f, int a, int b)
{
    int m;
    int n;
    int r;
    int i;
    int t[28];
    int x;
    int k;
    int seen;
    int j;
    int o;

    if (!force_ok(f))
        return 0;
    if (!force_ok(a))
        return 0;
    if (!force_ok(b))
        return 0;
    if (a == b)
        return 0;
    o = func_0030AFF0(b);
    if (f == o)
        return 0;
    if (func_003C0C60(f, o) != 0)
        return 0;
    if (func_0030B240(a, 3) == 2)
        return 0;
    if (func_0030B240(b, 3) == 2)
        return 0;
    for (k = 0; k < 0x19; k++)
        t[k] = 0x19;
    t[0] = a;
    i = 0;
    n = 1;
    do {
        r = t[i++];
        for (j = 0; j < 6; j++) {
            x = func_0030AD20(r, j);
            if (!force_ok(x))
                continue;
            if (x == a)
                continue;
            if (func_0030B240(x, 3) == 2)
                continue;
            if (func_003C0FE0(f, x) == 0)
                continue;
            seen = 0;
            for (m = 0; m < n; m++) {
                if (x == t[m])
                    seen = 1;
            }
            if (!seen)
                t[n++] = x;
        }
    } while (i != n);
    if (n == 1)
        return 0;
    for (j = 1; j < n; j++) {
        if (((func_0030C280(t[j], b) != 0) ^ 1) == 0)
            return 1;
    }
    return 0;
}
#pragma pop

/* 0x003C1ED0, 0x1B8 bytes, matching. Whether region `a`'s owner may attack region `b` from it. */
int func_003C1ED0(int a, int b)
{
    int f = func_0030AFF0(a), reach;

    func_003C19D0(f);
    reach = func_003C1B70(a) != 0 ? func_003C1BC0(f, a, b) : 0;
    if (!force_ok(a))
        return 0;
    if (!force_ok(b))
        return 0;
    if (func_0030B240(a, 3) == 2)
        return 0;
    if (func_0030B240(b, 3) == 2)
        return 0;
    if (func_003C0F40(a, b) != 0)
        return 0;
    if (func_003C1200(a, 0) == 0)
        return 0;
    if (func_003C18A0(b, a) != 0)
        return 0;
    if (func_003C1080(a, b) != 0)
        return 0;
    if (func_002FA790(f) == 0 && func_0030C280(a, b) == 0 && reach == 0)
        return 0;
    return 1;
}

/* 0x003C2090, 0xE8 bytes, matching. Whether force `f` may attack region `b` from one of its regions. */
#pragma push
#pragma opt_propagation off
int func_003C2090(int f, int b)
{
    int n = func_0030AB90(), r;

    if (!force_ok(f))
        return 0;
    for (r = 0; r < n; r++) {
        if (force_ok(r) && f == func_0030AFF0(r) && func_003C1ED0(r, b) != 0)
            return 1;
    }
    return 0;
}
#pragma pop

/* Whether `f` is a force number (another form). */
static inline int force_ok2(int f)
{
    int ok = 0;

    if (f < 0)
        goto done;
    if (f >= func_0030AB90())
        goto done;
    ok = 1;
done:
    return ok;
}

/* 0x003C2180, 0x194 bytes. How many regions the player's force may attack. */
#pragma push
#pragma opt_unroll_loops on
int func_003C2180(void)
{
    int c = 0;
    int n = func_0030AB90();
    int f = func_00327D50();
    int own = func_002FB3B0(f);
    int t[28];
    int k;
    int j;
    int r;
    int *p;

    for (k = 0; k < 0x19; k++)
        t[k] = n;
    k = 0;
    if (0 < n) {
        p = t;
        do {
            if (force_ok2(k) && f == func_0030AFF0(k))
                *p++ = k;
            k++;
        } while (k < n);
    }
    for (r = 0; r < n; r++) {
        if (!force_ok2(r) || f == func_0030AFF0(r))
            continue;
        for (j = 0; j < own; j++) {
            if (!func_003C1ED0(t[j], r))
                continue;
            c++;
            break;
        }
    }
    return c;
}
#pragma pop

/* 0x003C2320, 0x3C bytes, matching. */
int func_003C2320(void)
{
    if (func_00329870() == 0)
        return 0;
    return func_003635F0() == 0;
}

/* 0x003C2360, 0x38 bytes, matching. */
int func_003C2360(void)
{
    if (func_003C2320() == 0)
        return 0;
    return func_0036B260() != 0;
}

/* 0x003C23A0, 0xF0 bytes, matching. Whether the player's officer knows one of the two commanders. */
int func_003C23A0(void)
{
    int a = func_003620E0(0, 0), b = func_003620E0(1, 0);
    int me = func_00327820();

    if (!officer_ok(a))
        return 0;
    if (!officer_ok(b))
        return 0;

    if (func_00329870() == 0)
        return 0;
    if (func_0032EB40(me, a, 1) != 0 || func_0032EB40(me, b, 1) != 0)
        return 1;
    return 0;
}

/* 0x003C2490, 0xE0 bytes, matching. Whether force `f`'s ruler knows one of the two commanders. */
int func_003C2490(int f)
{
    int a = func_003620E0(0, 0), b = func_003620E0(1, 0);
    int r = func_002F8F20(f);

    if (!officer_ok(a))
        return 0;
    if (!officer_ok(b))
        return 0;
    if (func_0032EB40(r, a, 1) != 0 || func_0032EB40(r, b, 1) != 0)
        return 1;
    return 0;
}

/* 0x003C2570, 0x6C bytes, matching. */
int func_003C2570(void)
{
    u32 k = func_00362570();

    if (func_00329870() == 0)
        return 0;
    switch (k) {
    case 0:
    case 2:
    case 4:
        return 1;
    case 1:
    case 3:
    case 5:
        break;
    }
    return 0;
}

/* 0x003C25E0, 0xDC bytes, matching. Whether officer `o`'s force fights on the player's side. */
int func_003C25E0(int o)
{
    int f = func_002F4080(o);

    if (!officer_ok(o))
        return 0;
    if (func_0030D370() == 0)
        return 0;
    if (func_003C2490(f) == 0)
        return 0;
    if (func_003635F0() == 0 && f == func_00327D50())
        return 1;
    if (func_003635F0() == 1 && f != func_00327D50())
        return 1;
    return 0;
}

/* 0x003C26C0, 0xDC bytes, matching. Whether it fights on the other side. */
int func_003C26C0(int o)
{
    int f = func_002F4080(o);

    if (!officer_ok(o))
        return 0;
    if (func_0030D370() == 0)
        return 0;
    if (func_003C2490(f) == 0)
        return 0;
    if (func_003635F0() == 1 && f == func_00327D50())
        return 1;
    if (func_003635F0() == 0 && f != func_00327D50())
        return 1;
    return 0;
}

/* 0x003C27A0, 0x144 bytes, matching. How many of side `s`'s first six slots hold one of four officers. */
int func_003C27A0(int s, u32 a, u32 b, u32 c, u32 d)
{
    int n = 0;
    u32 k;

    for (k = 0; k < 6; k++) {
        if ((a == func_003620E0(s, k) && officer_ok(a)) || (b == func_003620E0(s, k) && officer_ok(b))
            || (c == func_003620E0(s, k) && officer_ok(c)) || (d == func_003620E0(s, k) && officer_ok(d)))
            n++;
    }
    return n;
}

/* 0x003C28F0, 0xC4 bytes, matching. Side `s`'s officers (slots 6-7 too when `all`). */
int func_003C28F0(int s, int all)
{
    int n = 0;
    u32 k;

    if (all != 0) {
        for (k = 0; k < 8; k++) {
            if (officer_ok(func_003620E0(s, k)))
                n++;
        }
    } else {
        for (k = 0; k < 6; k++) {
            if (officer_ok(func_003620E0(s, k)))
                n++;
        }
    }
    return n;
}

/* 0x003C29C0, 0x9C bytes, matching. How many of side 0's officers the player knows. */
int func_003C29C0(void)
{
    int n = 0;
    u32 k;

    for (k = 0; k < 8; k++) {
        int o = func_003620E0(0, k);

        if (officer_ok(o) && func_0032EB40(func_00327820(), o, 1) != 0)

            n++;
    }
    return n;
}

/* 0x003C2A60, 0x80 bytes, matching. The first officer the player knows of kind `kind` (-1 for none). */
int func_003C2A60(int kind)
{
    int k;

    for (k = 0; k < 0x19F; k++) {
        if (func_0032EB40(func_00327820(), k, 0) != 0 && kind == func_0032F7D0(func_002F27D0(k)))
            return k;
    }
    return -1;
}

/* 0x003C2AE0, 0x17C bytes, matching. Whether officers `a` and `b` (neither ruler of the player's force or
 * of the other one) face each other as their sides' only one. */
int func_003C2AE0(int a, int b)
{
    int t[2] = {0}, k, r;   /* the original reloads t[k] after each call (volatile reads) */

    t[0] = a;
    t[1] = b;
    for (k = 0; k < 2; k++) {
        if (func_003C0790(t[k]) == 0)
            return 0;
        r = func_002F9260(func_00327D50());
        if (r == *(volatile int *)&t[k])
            return 0;
        r = func_002F9260(func_0032EB00());
        if (r == *(volatile int *)&t[k])
            return 0;
    }
    if ((func_003C27A0(0, a, 0x19F, 0x19F, 0x19F) == 1 && func_003C27A0(1, b, 0x19F, 0x19F, 0x19F) == 1)
        || (func_003C27A0(1, a, 0x19F, 0x19F, 0x19F) == 1 && func_003C27A0(0, b, 0x19F, 0x19F, 0x19F) == 1))
        return 1;
    return 0;
}

typedef struct { int a, b; } IntPair2;
extern IntPair2 g_0045D0D0, g_0045D0D8;   /* (small data) the two best scores, their officers */
extern int g_0045D834;                   /* (small data) */
extern int g_00669DB8[];

/* 0x003C2C60, 0x168 bytes, matching. Whether side 0 has another officer (not the player's, `a` or `b`)
 * that is free (`free`: of no force and kind 0) or of side 1's commander's force. */
int func_003C2C60(u32 a, u32 b, int free)
{
    u32 me = func_00327820();
    int c = func_003620E0(1, 0);
    int f;
    int o;
    u32 k;
    int g;

    if (!officer_ok(c))
        return 0;
    f = func_002F4080(c);
    if (!force_ok(f))
        return 0;
    for (k = 0; k < 8; k++) {
        o = func_003620E0(0, k);
        if (!officer_ok(o) || o == me || o == a || o == b)
            continue;
        g = func_002F4080(o);
        if (free != 0) {
            if (f == g)
                return 1;
        } else if (g == 0x19 && func_002F3DC0(o) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x003C2DD0, 0xB8 bytes, matching. Whether side 0 has another officer in state 3. */
int func_003C2DD0(u32 a, u32 b)
{
    u32 me = func_00327820(), k;

    for (k = 0; k < 8; k++) {
        int o = func_003620E0(0, k);

        if (officer_ok(o) && o != me && o != a && o != b && func_002F3BB0(o) == 3)
            return 1;
    }
    return 0;
}

/* 0x003C2E90, 0x138 bytes, matching. Whether officer `o` is side 0's best (or, unless `best`, second best)
 * by func_0036BA20. */
int func_003C2E90(int o, int best)
{
    IntPair2 s = *(IntPair2 *)&g_0045D0D0;
    IntPair2 w = *(IntPair2 *)&g_0045D0D8;
    int k;

    if (func_003C0790(o) == 0)
        return 0;
    for (k = 0; k <= 5; k++) {
        if (func_0036B940(0, k) == 0) {
            int x = func_00337A10(func_00362160(0, k)), v = func_0036BA20(0, k);

            if (s.a < v) {
                s.b = s.a;
                w.b = w.a;
                w.a = x;
                s.a = v;
            } else if (s.b < v) {
                s.b = v;
                w.b = x;
            }
        }
    }
    if (best != 0)
        return w.a == o;
    if (w.a == o || w.b == o)
        return 1;
    return 0;
}

/* 0x003C2FD0, 0x64 bytes, matching. The player's force's officers. */
int func_003C2FD0(void)
{
    int k;
    int n = 0;
    int f = func_00327D50();

    for (k = 0; k < 0x19F; k++) {
        if (f == func_002F4080(k))
            n++;
    }
    return n;
}

/* 0x003C3040, 0x14 bytes, matching. */
int func_003C3040(void)
{
    return (*g_00669DB8) == 0;
}

/* 0x003C3060, 0x10C bytes, matching. Whether officer `o` serves side 1's commander's force. */
int func_003C3060(int o)
{
    int c = func_003620E0(1, 0);
    int f, g;

    if (!officer_ok(o))
        return 0;
    if (!officer_ok(c))
        return 0;
    f = func_002F4080(c);
    g = func_002F4080(o);
    if (!force_ok(f))
        return 0;
    if (!force_ok(g))
        return 0;
    if (func_0030D370() != 0) {
        f = f == g;
        return f;
    }
    return 0;
}


/* 0x003C3170, 0x48 bytes, matching. Side 0's commander is the event's first officer. */
void func_003C3170(void)
{
    int o = func_003620E0(0, 0);

    if (officer_ok(o))
        func_0032E8A0(0, o);

}

#pragma push
#pragma opt_unroll_loops on
/* 0x003C31C0, 0x198 bytes. The event's first officer: side 0's hidden officer (kinds 1, 3, 5)
 * or one of side 0's officers the player knows. */
void func_003C31C0(void)
{
    int n = func_003C29C0();
    u32 kind = func_00362570();
    int t[8];
    int r;
    int o;
    int x;
    int k;
    int *p;

#ifdef SW2E_PC
    o = 0x19F;                           /* left unset by the original when no officer is known */
#endif
    r = n != 0 ? RANDOM() % n : 0;
    switch (kind) {
    case 1:
    case 3:
    case 5:
        o = func_003620E0(0, 6);
        break;
    case 0:
    case 2:
    case 4:
    default:
        for (k = 0; k < 8; k++)
            t[k] = 0x19F;
        for (k = 0, p = t; k < 8; k++) {
            x = func_003620E0(0, k);
            if (officer_ok(x) && func_0032EB40(func_00327820(), x, 1) != 0)
                *p++ = x;
        }
        if (n != 0)
            o = t[r];
        break;
    }
    if (officer_ok(o))
        func_0032E8A0(0, o);
}
#pragma pop

/* 0x003C3360, 0x3C bytes, matching. */
void func_003C3360(void)
{
    g_0045D834 = 0;
    if (func_0030D370() != 0 && func_003C2360() != 0)
        g_0045D834 = 1;
}

/* Event `ev` (once) for an officer of kind `kind`. */
static inline int officer_event(int ev, int kind)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_0032F3D0(func_0032F2E0(func_002F27D0(func_0032EEB0()))) != kind)
        return 0;
    func_003BA8F0(0, func_0032EEB0(), func_002F5CC0(func_0032EEB0()), -1, -1);
    return 1;
}

/* 0x003C33A0, 0x98 bytes, matching. */
int func_003C33A0(void)
{
    return officer_event(0xC, 0);
}

/* 0x003C3440, 0x9C bytes, matching. */
int func_003C3440(void)
{
    return officer_event(0xD, 1);
}

/* 0x003C34E0, 0x9C bytes, matching. */
int func_003C34E0(void)
{
    return officer_event(0xE, 2);
}

/* 0x003C3580, 0xC4 bytes, matching. Side 0's commander when the player knows it, func_002F3E70 gives 0
 * for it and it serves force func_00327D50() (0x19F otherwise). */
u32 func_003C3580(void)
{
    int o = func_0032EED0();

    if (func_003C23A0() == 0)
        return 0x19F;
    if (!officer_ok(o))
        return 0x19F;
    if (func_002F3E70(o) != 0)
        return 0x19F;
    if (o != func_00337A10(func_00362160(0, 0)))
        return 0x19F;
    if (func_00327D50() != func_002F4080(o))
        return 0x19F;
    return o;

}

/* Event with that commander of kind `kind`. */
static inline int commander_event(int kind)
{
    u32 o = func_003C3580();

    if (o == 0x19F)
        return 0;
    if (func_0032F3D0(func_0032F2E0(func_002F27D0(o))) != kind)
        return 0;
    func_0032E8A0(0, func_003C0D20(o));
    func_0032E8A0(1, o);
    return 1;
}

/* 0x003C3650, 0x84 bytes, matching. */
int func_003C3650(void)
{
    return commander_event(0);
}

/* 0x003C36E0, 0x88 bytes, matching. */
int func_003C36E0(void)
{
    return commander_event(1);
}

/* 0x003C3770, 0x88 bytes, matching. */
int func_003C3770(void)
{
    return commander_event(2);
}

/* 0x003C3800, 0x178 bytes, matching. Event 0x14 (once, three regions or more), or in mode 6 the known
 * officer with the most merit who may rise. */
int func_003C3800(void)
{
    int best = -1, o = func_00337A10(0x29), me = func_00327820(), k;

    if (func_003C1850() == 0) {
        if (func_00329540(0x14) != 0)
            return 0;
        if (g_0045D834 == 0)
            return 0;
        if (func_002FB3B0(func_00327D50()) < 3)
            return 0;
        goto region;
    }
    if (func_0030DFA0() != 6)
        return 0;
    for (k = 0; k < 0x19F; k++) {
        int m;

        if (officer_ok2(k) && k != me && func_0032EB40(me, k, 0) != 0 && func_003C0830(k) != 0
            && best < (m = func_002F34E0(k))) {
            best = m;
            o = k;
        }
    }
    func_0032E8A0(0, o);
    return 1;
region:
    func_0032E8A0(0, func_003C0D20(0x19F));
    return 1;
}

/* Event `ev` (once) with at least `n` regions. */
static inline int regions_event(int ev, int n)
{
    if (func_003C1850() != 0)
        return 0;
    if (func_00329540(ev) != 0)
        return 0;
    if (g_0045D834 == 0)
        return 0;
    if (func_002FB3B0(func_00327D50()) < n)
        return 0;
    func_0032E8A0(0, func_003C0D20(0x19F));
    return 1;
}

/* 0x003C3980, 0x94 bytes, matching. */
int func_003C3980(void)
{
    return regions_event(0x15, 10);
}

/* 0x003C3A20, 0x94 bytes, matching. */
int func_003C3A20(void)
{
    return regions_event(0x16, 0x14);
}

/* 0x003C3AC0, 0x53C bytes. Event 0x17 (once, none of the four story slots taken by 0x0032EB40):
 * the four best officers of the player's lands (0x0032EB40), going by value 0x002F34E0 (above
 * 0x57E3; on a tie, officers 0x1C-0x18F give way to others), among those over 0x14 by 0x002F33F0,
 * above 4 by 0x002F42F0, in state 2 (0x002F3DC0) and kind 4 (0x00327B10), not the player himself.
 * Only the first six such officers are looked at. With four found they fill the event's slots
 * (0x0032E8A0) and the event happens (1). */
#pragma push
#pragma opt_unroll_loops on
int func_003C3AC0(void)
{
#ifdef SW2E_PC
    int best[5] = { -1, -1, -1, -1, -1 };
#else
    int best[4] = { -1, -1, -1, -1 };
#endif
    int i;
    int o;
    int k;
    int j;
    int v;
    int seen = 0;
    int better;

    for (i = 0; i < 4; i++) {
        int t = func_00327AE0(i);

        if ((func_0032EB40(func_0032EEB0(), t, 0) != 0) ^ 1)
            continue;
        return 0;
    }
    if (func_00329370(0x17) > 0)
        return 0;
    func_003C0730();
    for (o = 0; o < 0x19F; o++) {
        if (func_0032EB40(func_0032EEB0(), o, 0) == 0)
            continue;
        if (func_002F33F0(o) < 0x15)
            continue;
        v = func_002F34E0(o);
        if (v < 0x57E4)
            continue;
        if (func_002F42F0(o) < 5)
            continue;
        if (func_002F3DC0(o) != 2)
            continue;
        if (func_00327B10(o) != 4)
            continue;
        if (o == (int)func_00327870())
            continue;
        for (k = 0; k < 4; k++) {
            better = 0;
            if (best[k] < v)
                better = 1;
            if (v == best[k] && (o < 0x1C || o >= 0x190) && (int)g_007BEBB0[k] >= 0x1C && (int)g_007BEBB0[k] < 0x190)
                better = 1;
            if (better) {
#ifdef SW2E_PC
                for (j = 4; j > k; j--) {   /* (the original also copies [k - 1] to [k]) */
#else
                for (j = 4; j >= k; j--) {
#endif
                    g_007BEBB0[j] = g_007BEBB0[j - 1];
                    best[j] = best[j - 1];
                }
                best[k] = v;
                g_007BEBB0[k] = o;
                break;
            }
        }
        if (++seen >= 6)
            break;
    }
    if (seen < 4)
        return 0;
    for (i = 0; i < 4; i++) {
        if (!officer_ok(g_007BEBB0[i]))
            g_007BEBB0[i] = 0x1C;
        func_0032E8A0(i, g_007BEBB0[i]);
    }
    return 1;
}
#pragma pop

double func_00125450(u32 v);             /* soft-float: int to double */
double func_00124F18(double a, double b);   /* soft-float: multiply */
int func_00143920(double a, double b);   /* soft-float compares */
int func_001438D0(double a, double b);
int func_001438F0(double a, double b);
int func_00143940(double a, double b);

/* 0x003C4000, 0x50 bytes, matching. Event 0x18 (once). */
int func_003C4000(void)
{
    if (func_003C1850() != 0)
        return 0;
    if (func_00329540(0x18) != 0)
        return 0;
    func_003C0900();
    return 1;
}

/* 0x003C40E0, 0x154 bytes, matching. Now and then (30%) when side 0 has fewer officers and its strength
 * times 1.5 is not below side 1's. */
#pragma push
#pragma opt_propagation off
int func_003C40E0(void)
{
    double k;
    int a = func_003C28F0(0, 0), b = func_003C28F0(1, 0);
    u32 sa = func_0030D170(0), sb = func_0030D170(1), r = RANDOM() % 100;

    if (a < 1)
        return 0;
    if (b < 1)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (a >= b)
        return 0;
    k = 1.5;
    if (func_00143920(func_00124F18(k, func_00125450(sa)), func_00125450(sb)) != 0)
        return 0;
    if (r >= 0x1E)
        return 0;
    func_003C3170();
    return 1;
}
#pragma pop

/* 0x003C4240, 0x164 bytes. The same when side 0 has more officers (side 1's strength times
 * 1.2). */
#pragma push
#pragma opt_propagation off
int func_003C4240(void)
{
    double x;
    u32 sa;
    u32 sb;
    u32 r;
    double k;
    int b;
    int a;

    a = func_003C28F0(0, 0);
    b = func_003C28F0(1, 0);
    sa = func_0030D170(0);
    sb = func_0030D170(1);
    r = RANDOM() % 100;

    if (a < 1)
        return 0;
    if (b < 1)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (a <= b)
        return 0;
    x = func_00125450(sa);
    k = 1.2;
    if (func_001438D0(x, func_00124F18(k, func_00125450(sb))) != 0)
        return 0;
    if (r >= 0x1E)
        return 0;
    func_003C3170();
    return 1;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003C43B0, 0x1B4 bytes. The same when the strengths are even for the numbers. */
int func_003C43B0(void)
{
    double k, x;
    int a = func_003C28F0(0, 0), b = func_003C28F0(1, 0);
    u32 sa = func_0030D170(0), sb = func_0030D170(1), r = RANDOM() % 100;

    if (a < 1)
        return 0;
    if (b < 1)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (a < b) {
        k = 1.5;
        if (func_001438F0(func_00124F18(k, func_00125450(sa)), func_00125450(sb)) != 0)
            return 0;
    }
    if (b < a) {
        x = func_00125450(sa);
        k = 1.2;
        if (func_00143940(x, func_00124F18(k, func_00125450(sb))) != 0)
            return 0;
    }
    if (r >= 0x1E)
        return 0;
    func_003C3170();
    return 1;
}
#pragma pop

/* 0x003C4570, 0x38 bytes, matching. */
int func_003C4570(void)
{
    if (func_0030D370() == 0)
        return 0;
    func_003C31C0();
    return 1;
}

/* 0x003C45D0, 0x50 bytes, matching. */
int func_003C45D0(void)
{
    int o = func_0032E950();

    if (!officer_ok(o))
        return 0;
    func_0032E8A0(0, o);
    return 1;
}

/* 0x003C46D0, 0x6C bytes, matching. Event 0x34 (once, after 0x78): late in the game and a low fame. */
int func_003C46D0(void)
{
    if (func_00329540(0x34) != 0)
        return 0;
    if (func_00329540(0x78) == 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    return func_00327E90() < -9;
}

/* 0x003C4740, 0x70 bytes, matching. Event 0x35 (once, after 0x77): late in the game and a high fame. */
int func_003C4740(void)
{
    if (func_00329540(0x35) != 0)
        return 0;
    if (func_00329540(0x77) == 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    return func_00327E90() > 9;
}

/* 0x003C47B0, 0xBC bytes, matching. The player's force takes its new rank (when not already at the top
 * ones). */
int func_003C47B0(void)
{
    int f = func_00327D50();
    u16 p;

    if (!force_ok(f))
        return 0;
    switch ((u16)func_002F9550(f)) {
    case 0x61:
    case 0x62:
    case 0x63:
        return 0;
    }
    p = func_003C09B0(f);
    if (p == 100)
        return 0;
    func_002F94C0(f, p);
    return 1;
}

/* 0x003C48A0, 0x6C bytes, matching. Event 0x3A (once) in mode 0xE. */
int func_003C48A0(void)
{
    if (func_003C1850() != 0)
        return 0;
    if (func_00329540(0x3A) != 0)
        return 0;
    if (func_003C2360() == 0)
        return 0;
    return func_0030D150() == 0xE;
}

/* 0x003C4910, 0x78 bytes, matching. */
int func_003C4910(void)
{
    if (func_003C23A0() == 0)
        return 0;
    if (func_0036B260() == 0)
        return 0;
    return RANDOM() % 100 < 0x1E;
}

/* 0x003C4990, 0x100 bytes, matching. Now and then (30%) without func_0036B260 when the player knows side
 * 0's commander. */
int func_003C4990(void)
{
    int me = func_00327820();
    int c = func_003620E0(0, 0);

    if (!officer_ok(c))
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0036B260() != 0)
        return 0;
    if (func_0032EB40(me, c, 1) == 0)
        return 0;
    if (RANDOM() % 100 >= 0x1E)
        return 0;
    func_003C3170();
    return 1;
}

/* 0x003C4E30, 0x70 bytes, matching. Event 0x77 (once, before 0x35): from turn 11 with a good fame. */
int func_003C4E30(void)
{
    if (func_00329540(0x77) != 0)
        return 0;
    if (func_00329540(0x35) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    return func_00327E90() > 4;
}

/* 0x003C4EA0, 0x6C bytes, matching. Event 0x78 (once, before 0x34): from turn 11 with a bad fame. */
int func_003C4EA0(void)
{
    if (func_00329540(0x78) != 0)
        return 0;
    if (func_00329540(0x34) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    return func_00327E90() < -4;
}

/* 0x003C4FF0, 0x58 bytes, matching. Event 0x87 (once) for officer 8 with no event officer. */
int func_003C4FF0(void)
{
    if (func_00329540(0x87) != 0)
        return 0;
    if (func_00327820() != 8)
        return 0;
    return func_0032E950() == 0;
}

/* 0x003C5050, 0x138 bytes, matching. Event 0x88 (once): side 1's commander's force holds three regions or
 * more and side 0 has officer 0 and officer 0x8E. */
int func_003C5050(void)
{
    int me = func_00327820(), x = func_00337A10(0x8E), f, n;
    int c = func_003620E0(1, 0);
    int ok;

    if (func_003C0790(c) != 0) {
        f = func_002F4080(c);
        ok = f >= 0 && f < func_0030AB90();
        if (ok)
            n = func_002FB3B0(f);
        else
            return 0;
    } else
        return 0;
    if (func_00329540(0x88) != 0)
        return 0;
    if (func_0032EC50(me, 0, x, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0, x, 0x19F, 0x19F) != 2)
        return 0;
    if (n < 3)
        return 0;
    return func_0030D470(1) != 0;
}

/* Event `ev` (once): officers 0 and `o` (of different forces) face each other. */
static inline int duel_event(int ev, int o)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(0) == func_002F4080(o))
        return 0;
    return func_003C2AE0(0, o) != 0;
}

/* 0x003C5190, 0x80 bytes, matching. */
int func_003C5190(void)
{
    return duel_event(0x89, 1);
}

/* 0x003C5210, 0x9C bytes, matching. Event 0x8A (once): from turn 31, officer 9 knows officer 0 (rank 20 or
 * more). */
int func_003C5210(void)
{
    if (func_00329540(0x8A) != 0)
        return 0;
    if (func_00327C70() < 0x1F)
        return 0;
    if (func_00327820() != 9)
        return 0;
    if (func_0032EB40(func_00327820(), 0, 0) == 0)
        return 0;
    return func_002F33F0(0) > 0x13;
}

/* 0x003C52B0, 0xC4 bytes, matching. Event 0x8B (once): from turn 16, the player knows officers 9 and 0 (both
 * rank 10 or more). */
int func_003C52B0(void)
{
    if (func_00329540(0x8B) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (func_0032EB40(func_00327820(), 9, 1) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), 0, 0) == 0)
        return 0;
    if (func_002F33F0(0) < 10)
        return 0;
    return func_002F33F0(9) > 9;
}

/* 0x003C5380, 0xA0 bytes, matching. Event 0x8C (once): officer 0x10 knows 0xB, and 0 faces 0xB. */
int func_003C5380(void)
{
    if (func_00329540(0x8C) != 0)
        return 0;
    if (func_0032EB40(0x10, 0xB, 0) == 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(0) == func_002F4080(0xB))
        return 0;
    return func_003C2AE0(0, 0xB) != 0;
}

/* 0x003C5420, 0x80 bytes, matching. */
int func_003C5420(void)
{
    return duel_event(0x8D, 0x11);
}

/* 0x003C54A0, 0xE0 bytes, matching. Event 0x8E (once): officer 0x10 with officer 0 alone on side 0's
 * front, 0 being side 0's best. */
int func_003C54A0(void)
{
    if (func_00329540(0x8E) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0, 0x10, 1) == 0)
        return 0;
    if (func_00327820() != 0x10)
        return 0;
    if (func_003C27A0(0, 0, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_0036B260() == 0)
        return 0;
    return func_003C2E90(0, 1) != 0;
}

/* 0x003C5580, 0x98 bytes, matching. Event 0x8F (once, after 0x8E): 0 faces 0x19. */
int func_003C5580(void)
{
    if (func_00329540(0x8F) != 0)
        return 0;
    if (func_00329540(0x8E) == 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(0) == func_002F4080(0x19))
        return 0;
    return func_003C2AE0(0, 0x19) != 0;
}

/* 0x003C5620, 0x8C bytes, matching. Event 0x90 (once): the player is officer 0xAB, knows 0, and 0xD is in
 * state 3. */
int func_003C5620(void)
{
    if (func_00329540(0x90) != 0)
        return 0;
    if (func_00337A10(0xAB) != func_00327820())
        return 0;
    if (func_0032EB40(func_00327820(), 0, 0) == 0)
        return 0;
    return func_002F3BB0(0xD) == 3;
}

/* 0x003C56B0, 0xB0 bytes, matching. Event 0x91 (once): func_0032EE10 false for 0 and true for 0x10, and 0
 * faces 0x10. */
int func_003C56B0(void)
{
    if (func_00329540(0x91) != 0)
        return 0;
    if (func_0032EE10(0) != 0)
        return 0;
    if (func_0032EE10(0x10) == 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(0) == func_002F4080(0x10))
        return 0;
    return func_003C2AE0(0, 0x10) != 0;
}

/* Event `ev` (once): from turn `turn`, the player knows officers `a` and `b` (`how` 0 or 1), both
 * of rank `rank` or more. */
static inline int bond_tail(int a, int b, int how, int rank);
static inline int bond_event(int ev, u32 turn, int a, int b, int how, int rank)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (turn != 0 && func_00327C70() < turn)
        return 0;
    return bond_tail(a, b, how, rank);
}

/* The player knows officers `a` and `b` (`how`), both of rank `rank` or more. */
static inline int bond_tail(int a, int b, int how, int rank)
{
    if (func_0032EB40(func_00327820(), a, how) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), b, how) == 0)
        return 0;
    if (func_002F33F0(a) < rank)
        return 0;
    return func_002F33F0(b) >= rank;
}

/* Officers `a` and `b` (of different forces) face each other. */
static inline int face(int a, int b)
{
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(a) == func_002F4080(b))
        return 0;
    return func_003C2AE0(a, b) != 0;
}

/* 0x003C58B0, 0xC4 bytes, matching. */
int func_003C58B0(void)
{
    return bond_event(0x93, 0x1F, 1, 0x16, 0, 10);
}

/* 0x003C5980, 0xF0 bytes, matching. Event 0x94 (once): from turn 11, officers 1 and 0x17 (rank 5) while
 * officer 0xDD is in play. */
int func_003C5980(void)
{
    int st = func_002F3BB0(func_00337A10(0xDD));

    if (func_00329540(0x94) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (func_0032EB40(func_00327820(), 1, 0) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), 0x17, 0) == 0)
        return 0;
    if (st == 0)
        return 0;
    if (func_002F33F0(1) < 5)
        return 0;
    return func_002F33F0(0x17) > 4;
}

/* 0x003C5A70, 0x80 bytes, matching. */
int func_003C5A70(void)
{
    if (func_00329540(0x95) != 0)
        return 0;
    return face(1, 7);
}

/* 0x003C5AF0, 0xC4 bytes, matching. */
int func_003C5AF0(void)
{
    return bond_event(0x96, 0x10, 1, 7, 0, 5);
}

/* 0x003C5BC0, 0xA8 bytes, matching. */
int func_003C5BC0(void)
{
    return bond_event(0x97, 0, 1, 9, 0, 5);
}

/* 0x003C5C70, 0x78 bytes, matching. Event 0x98 (once): officers 1 and 0x14 together on side 0. */
int func_003C5C70(void)
{
    if (func_00329540(0x98) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 1, 0x14, 1) == 0)
        return 0;
    return func_003C27A0(0, 1, 0x14, 0x19F, 0x19F) == 2;
}

/* 0x003C5CF0, 0xA8 bytes, matching. Event 0x99 (once): officers 1 and 4 together on side 0. */
int func_003C5CF0(void)
{
    if (func_00329540(0x99) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0032EC50(func_00327820(), 1, 4, 1) == 0)
        return 0;
    if (func_003C27A0(0, 1, 4, 0x19F, 0x19F) != 2)
        return 0;
    return func_0036B260() != 0;
}

/* 0x003C5DA0, 0xC0 bytes, matching. Event 0x9A (once): officers 1 and 0x14 together on side 0. */
int func_003C5DA0(void)
{
    if (func_00329540(0x9A) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0032EC50(func_00327820(), 1, 0x14, 1) == 0)
        return 0;
    if (func_003C27A0(0, 1, 0x14, 0x19F, 0x19F) != 2)
        return 0;
    if (func_0032EE10(0x14) != 0)
        return 0;
    return func_0036B260() != 0;
}

/* 0x003C5E60, 0xA8 bytes, matching. */
int func_003C5E60(void)
{
    return bond_event(0x9B, 0, 1, 0x15, 1, 5);
}

/* 0x003C5F10, 0xC4 bytes, matching. */
int func_003C5F10(void)
{
    return bond_event(0x9C, 0xB, 1, 0x11, 1, 5);
}

/* 0x003C5FE0, 0xC4 bytes, matching. */
int func_003C5FE0(void)
{
    return bond_event(0x9D, 0x10, 1, 2, 1, 10);
}

/* 0x003C60B0, 0xBC bytes, matching. */
int func_003C60B0(void)
{
    if (func_00329540(0x9E) != 0)
        return 0;
    if (func_0032EB40(0x12, 5, 0) == 0)
        return 0;
    if (func_00328270() != 1)
        return 0;
    return face(2, 5);
}

/* 0x003C6170, 0xD4 bytes, matching. Event 0x9F (once): the player knows officers 2 and 10, in the same
 * region, both of rank 10. */
int func_003C6170(void)
{
    if (func_00329540(0x9F) != 0)
        return 0;
    if (func_0032EB40(func_00327820(), 2, 1) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), 10, 1) == 0)
        return 0;
    if (func_002F5CC0(2) != func_002F5CC0(10))
        return 0;
    if (func_002F33F0(2) < 10)
        return 0;
    return func_002F33F0(10) > 9;
}

/* 0x003C6250, 0x80 bytes, matching. */
int func_003C6250(void)
{
    if (func_00329540(0xA0) != 0)
        return 0;
    return face(2, 10);
}

/* 0x003C62D0, 0xC0 bytes, matching. */
int func_003C62D0(void)
{
    if (func_00329540(0xA1) != 0)
        return 0;
    if (func_002F4080(0x12) != func_002F4080(5))
        return 0;
    if (func_00328270() != 1)
        return 0;
    return face(2, 0x12);
}

/* 0x003C6390, 0xC4 bytes, matching. Event 0xA2 (once): from turn 11, officers 2 (known 1) and 0x14 (known
 * 0), both of rank 5. */
int func_003C6390(void)
{
    if (func_00329540(0xA2) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (func_0032EB40(func_00327820(), 2, 1) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), 0x14, 0) == 0)
        return 0;
    if (func_002F33F0(2) < 5)
        return 0;
    return func_002F33F0(0x14) > 4;
}

/* Event `ev` (once): from turn `turn`, the player (officer 2) knows `o` of rank above `rank`. */
static inline int player2_event(int ev, u32 turn, int o, int rank)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_00327C70() < turn)
        return 0;
    if (func_00327820() != 2)
        return 0;
    if (func_0032EB40(func_00327820(), o, 0) == 0)
        return 0;
    return func_002F33F0(o) > rank;
}

/* 0x003C6460, 0x9C bytes, matching. */
int func_003C6460(void)
{
    return player2_event(0xA3, 0xB, 0x1B, 9);
}

/* 0x003C6500, 0x9C bytes, matching. */
int func_003C6500(void)
{
    return player2_event(0xA4, 0xB, 0xD, 9);
}

/* 0x003C65A0, 0x9C bytes, matching. */
int func_003C65A0(void)
{
    return player2_event(0xA5, 0x10, 0x10, 0xE);
}

/* 0x003C6640, 0x98 bytes, matching. */
int func_003C6640(void)
{
    if (func_00329540(0xA6) != 0)
        return 0;
    if (func_0032EE10(2) == 0)
        return 0;
    return face(2, 3);
}

/* 0x003C66E0, 0xB0 bytes, matching. */
int func_003C66E0(void)
{
    if (func_00329540(0xA7) != 0)
        return 0;
    if (func_0032EE10(2) == 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(2) == func_002F4080(0xD))
        return 0;
    if (func_003C2AE0(2, 0xD) == 0)
        return 0;
    return func_00328230() != 0;
}

/* 0x003C6790, 0x98 bytes, matching. */
int func_003C6790(void)
{
    if (func_00329540(0xA8) != 0)
        return 0;
    if (func_0032EE10(2) == 0)
        return 0;
    return face(2, 0xC);
}

/* 0x003C6830, 0xB0 bytes, matching. */
int func_003C6830(void)
{
    if (func_00329540(0xA9) != 0)
        return 0;
    if (func_0032EE10(2) == 0)
        return 0;
    if (func_0032EE10(0x10) == 0)
        return 0;
    return face(2, 0x10);
}

/* 0x003C68E0, 0xC4 bytes, matching. */
int func_003C68E0(void)
{
    return bond_event(0xAA, 0x1F, 2, 0x15, 1, 5);
}

/* 0x003C69B0, 0x68 bytes, matching. Event 0xAB (once): the player is officer 2 with officer 0xCE. */
int func_003C69B0(void)
{
    if (func_00329540(0xAB) != 0)
        return 0;
    if (func_00327820() != 2)
        return 0;
    return func_00337A10(0xCE) == func_0032E950();
}

/* 0x003C6A20, 0x98 bytes, matching. Event 0xAC (once, after 0x89). */
int func_003C6A20(void)
{
    if (func_00329540(0xAC) != 0)
        return 0;
    if (func_00329540(0x89) == 0)
        return 0;
    return face(1, 0);
}

/* 0x003C6AC0, 0x80 bytes, matching. */
int func_003C6AC0(void)
{
    if (func_00329540(0xAD) != 0)
        return 0;
    return face(3, 0xB);
}

/* 0x003C6B40, 0xE0 bytes, matching. */
int func_003C6B40(void)
{
    if (func_00329540(0xAE) != 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    if (func_00327820() != 2)
        return 0;
    return bond_tail(3, 0xD, 0, 0xF);
}

/* 0x003C6C20, 0xE0 bytes, matching. */
int func_003C6C20(void)
{
    if (func_00329540(0xAF) != 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    if (func_0032EB40(func_00327820(), 3, 0) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), func_00337A10(0x70), 0) == 0)
        return 0;
    if (func_002F33F0(3) < 10)
        return 0;
    return func_002F33F0(func_00337A10(0x70)) >= 10;
}

/* 0x003C6D00, 0xE0 bytes, matching. */
int func_003C6D00(void)
{
    if (func_00329540(0xB0) != 0)
        return 0;
    if (func_00327C70() < 0x1F)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    return bond_tail(3, 0x17, 0, 0x14);
}

/* Event `ev` (once): from turn 16, player `p` with a known officer of kind 0x1F. */
static inline int kind_event(int ev, int p)
{
    int o;

    if (func_00329540(ev) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (func_00327820() != p)
        return 0;
    o = func_003C2A60(0x1F);
    if (o == -1)
        return 0;
    if (!officer_ok2(o))
        return 0;
    func_0032E8A0(0, o);
    return 1;
}

/* 0x003C6DE0, 0xB8 bytes, matching. */
int func_003C6DE0(void)
{
    return kind_event(0xB1, 3);
}

/* 0x003C6EA0, 0xB8 bytes, matching. */
int func_003C6EA0(void)
{
    return kind_event(0xB2, 0xD);
}

/* 0x003C6F60, 0xA8 bytes, matching. Event 0xB3 (once): the player is officer 4 with officer 3, both values
 * of func_002F7550 at 20 or more. */
int func_003C6F60(void)
{
    int a = func_002F7550(4), b = func_002F7550(3);

    if (func_00329540(0xB3) != 0)
        return 0;
    if (func_00327820() != 4)
        return 0;
    if (func_0032E950() != 3)
        return 0;
    if (a < 0x14)
        return 0;
    return b > 0x13;
}

/* 0x003C7010, 0x68 bytes, matching. */
int func_003C7010(void)
{
    if (func_00329540(0xB4) != 0)
        return 0;
    if (func_00327820() != 4)
        return 0;
    return func_00337A10(0x107) == func_0032E950();
}

/* 0x003C7080, 0x58 bytes, matching. */
int func_003C7080(void)
{
    if (func_00329540(0xB5) != 0)
        return 0;
    if (func_00327820() != 4)
        return 0;
    return func_0032E950() == 0x16;
}

/* 0x003C70E0, 0x80 bytes, matching. */
int func_003C70E0(void)
{
    if (func_00329540(0xB6) != 0)
        return 0;
    return face(4, 2);
}

/* 0x003C7160, 0x80 bytes, matching. */
int func_003C7160(void)
{
    if (func_00329540(0xB7) != 0)
        return 0;
    return face(4, 0x18);
}

/* 0x003C71E0, 0x80 bytes, matching. */
int func_003C71E0(void)
{
    if (func_00329540(0xB8) != 0)
        return 0;
    return face(4, 0xB);
}

/* 0x003C7260, 0x80 bytes, matching. */
int func_003C7260(void)
{
    if (func_00329540(0xB9) != 0)
        return 0;
    return face(4, 0xF);
}

/* 0x003C72E0, 0x80 bytes, matching. */
int func_003C72E0(void)
{
    if (func_00329540(0xBA) != 0)
        return 0;
    return face(4, 0x15);
}

/* 0x003C7360, 0x98 bytes, matching. */
int func_003C7360(void)
{
    if (func_00329540(0xBB) != 0)
        return 0;
    if (func_0032EE10(2) == 0)
        return 0;
    return face(4, 2);
}

/* 0x003C7400, 0xC4 bytes, matching. */
int func_003C7400(void)
{
    return bond_event(0xBC, 0xB, 4, 7, 1, 5);
}

/* 0x003C74D0, 0x80 bytes, matching. */
int func_003C74D0(void)
{
    if (func_00329540(0xBD) != 0)
        return 0;
    return face(4, 0x14);
}

#define KNOWS(o, how) (func_0032EB40(func_00327820(), (o), (how)) != 0)
#define NOT_KNOWS(o, how) (func_0032EB40(func_00327820(), (o), (how)) == 0)

/* 0x003C76C0, 0xE0 bytes, matching. */
int func_003C76C0(void)
{
    if (func_00329540(0xBF) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    if (!KNOWS(4, 1))
        return 0;
    if (!KNOWS(func_00337A10(0x56), 0))
        return 0;
    if (func_002F33F0(4) < 5)
        return 0;
    return func_002F33F0(func_00337A10(0x56)) > 4;
}

/* 0x003C77A0, 0x168 bytes, matching. Event 0xC0 (once, after 0xEF, before 0xF0). */
int func_003C77A0(void)
{
    if (func_00329540(0xC0) != 0)
        return 0;
    if (func_00329540(0xEF) == 0)
        return 0;
    if (func_00329540(0xF0) != 0)
        return 0;
    if (!KNOWS(7, 0))
        return 0;
    if (!KNOWS(5, 0))
        return 0;
    if (!KNOWS(0xD, 0))
        return 0;
    if (KNOWS(0x12, 1))
        return 0;
    if (KNOWS(0x1B, 1))
        return 0;
    if (func_00328270() != 0 && func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return 1;
}

/* 0x003C7910, 0x138 bytes, matching. */
int func_003C7910(void)
{
    if (func_00329540(0xC1) != 0)
        return 0;
    if (!KNOWS(0x13, 0))
        return 0;
    if (!KNOWS(5, 1))
        return 0;
    if (KNOWS(0x12, 1))
        return 0;
    if (KNOWS(0x1B, 1))
        return 0;
    if (func_002F33F0(0x13) < 5)
        return 0;
    if (func_002F33F0(5) < 5)
        return 0;
    if (func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return 1;
}

/* 0x003C7A50, 0xE4 bytes, matching. */
int func_003C7A50(void)
{
    if (func_00329540(0xC2) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (NOT_KNOWS(0x12, 1))
        return 0;
    if (NOT_KNOWS(5, 0))
        return 0;
    if (func_00328270() != 0 && func_00328270() != 1)
        return 0;
    if (func_00327CC0() == 3)
        return 0;
    return 1;
}

/* 0x003C7B40, 0x12C bytes, matching. */
int func_003C7B40(void)
{
    if (func_00329540(0xC3) != 0)
        return 0;
    if (!KNOWS(5, 0))
        return 0;
    if (!KNOWS(0xC, 0))
        return 0;
    if (KNOWS(0x12, 1))
        return 0;
    if (func_002F33F0(5) < 5)
        return 0;
    if (func_002F33F0(0xC) < 5)
        return 0;
    if (func_00328270() != 0 && func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return func_00327CC0() != 3;
}

/* 0x003C7C70, 0x8C bytes, matching. */
int func_003C7C70(void)
{
    if (func_00329540(0xC4) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    if (NOT_KNOWS(6, 0))
        return 0;
    return KNOWS(1, 0);
}

/* 0x003C7D00, 0x80 bytes, matching. */
int func_003C7D00(void)
{
    if (func_00329540(0xC5) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(6) == func_002F4080(1))
        return 0;
    return func_003C2AE0(1, 6) != 0;
}

/* 0x003C7D80, 0x64 bytes, matching. */
int func_003C7D80(void)
{
    if (func_00329540(0xC6) != 0)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    return KNOWS(6, 0);
}

/* 0x003C7DF0, 0xE4 bytes, matching. */
int func_003C7DF0(void)
{
    if (func_00329540(199) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (!KNOWS(0x12, 1))
        return 0;
    if (!KNOWS(6, 1))
        return 0;
    if (KNOWS(5, 1))
        return 0;
    if (func_002F3BB0(5) == 0)
        return 0;
    return func_00328270() != 0;
}

/* 0x003C7EE0, 0x8C bytes, matching. */
int func_003C7EE0(void)
{
    if (func_00329540(200) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (NOT_KNOWS(7, 0))
        return 0;
    return KNOWS(0xC, 0);
}

/* 0x003C7F70, 0x8C bytes, matching. */
int func_003C7F70(void)
{
    if (func_00329540(0xC9) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    if (NOT_KNOWS(7, 1))
        return 0;
    return KNOWS(10, 0);
}

/* 0x003C8000, 0x8C bytes, matching. */
int func_003C8000(void)
{
    if (func_00329540(0xCA) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (NOT_KNOWS(7, 1))
        return 0;
    return KNOWS(0x15, 0);
}

/* 0x003C8090, 0x100 bytes, matching. Event 0xCB (once): officers 8 and 4 face each other as the two
 * commanders. */
int func_003C8090(void)
{
    if (func_00329540(0xCB) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(8) == func_002F4080(4))
        return 0;
    if (func_003C2AE0(8, 4) == 0)
        return 0;
    if (func_003620E0(0, 0) != 4 && func_003620E0(1, 0) != 4)
        return 0;
    if (func_003620E0(0, 0) != 8 && func_003620E0(1, 0) != 8)
        return 0;
    return 1;
}

/* 0x003C8190, 0xA4 bytes, matching. Event 0xCC (once; mode 10 or after 0xCD): officers 8 and 4 together on
 * side 0. */
int func_003C8190(void)
{
    if (func_00327C00() != 10 && func_00329540(0xCD) == 0)
        return 0;
    if (func_00329540(0xCC) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 8, 4, 1) == 0)
        return 0;
    return func_003C27A0(0, 8, 4, 0x19F, 0x19F) == 2;
}

/* Event `ev` (once): officers `a` and `b` together on side 0. */
static inline int pair_tail(int a, int b)
{
    if (func_0032EC50(func_00327820(), a, b, 1) == 0)
        return 0;
    return func_003C27A0(0, a, b, 0x19F, 0x19F) == 2;
}

/* Event `ev` (once): officers `a` and `b` together on side 0. */
static inline int pair_event(int ev, int a, int b)
{
    if (func_00329540(ev) != 0)
        return 0;
    return pair_tail(a, b);
}

/* 0x003C8240, 0x94 bytes, matching. Event 0xCD (once, not in mode 10): officers 8 and 4 together on side 0. */
int func_003C8240(void)
{
    if (func_00327C00() == 10)
        return 0;
    return pair_event(0xCD, 8, 4);
}

/* 0x003C82E0, 0xC8 bytes, matching. */
int func_003C82E0(void)
{
    if (func_00329540(0xCE) != 0)
        return 0;
    if (!KNOWS(8, 1))
        return 0;
    if (func_0032EE10(0x10) == 0)
        return 0;
    if (func_0032EB40(0x10, 0xE, 0) == 0)
        return 0;
    if (func_002F4080(8) == func_002F4080(0xE))
        return 0;
    return func_003C2AE0(8, 0xE) != 0;
}

/* 0x003C83B0, 0x100 bytes, matching. Event 0xCF (once): 8 faces 0x10, and either the player knows 8 or
 * func_0036B260 (not both). */
int func_003C83B0(void)
{
    if (func_00329540(0xCF) != 0)
        return 0;
    if (func_003C2570() == 0)
        return 0;
    if (func_002F4080(8) == func_002F4080(0x10))
        return 0;
    if (func_003C2AE0(8, 0x10) == 0)
        return 0;
    if (KNOWS(8, 1) && func_0036B260() != 0)
        return 0;
    if (!KNOWS(8, 1) && func_0036B260() == 0)
        return 0;
    return 1;
}

/* 0x003C84B0, 0x58 bytes, matching. */
int func_003C84B0(void)
{
    if (func_00329540(0xD0) != 0)
        return 0;
    if (func_00327820() != 8)
        return 0;
    return func_0032E950() == 0x15;
}

/* 0x003C8510, 0x70 bytes, matching. */
int func_003C8510(void)
{
    if (func_00329540(0xD1) != 0)
        return 0;
    if (NOT_KNOWS(8, 1))
        return 0;
    return KNOWS(0x14, 0);
}

/* 0x003C8580, 0x68 bytes, matching. */
int func_003C8580(void)
{
    if (func_00329540(0xD2) != 0)
        return 0;
    if (func_00327820() != 8)
        return 0;
    return func_00337A10(0x7A) == func_0032E950();
}

/* 0x003C85F0, 0x94 bytes, matching. */
int func_003C85F0(void)
{
    if (func_00329540(0xD3) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 9, 7, 1) == 0)
        return 0;
    if (func_003C27A0(0, 9, 7, 0x19F, 0x19F) != 2)
        return 0;
    return func_00327820() == 9;
}

/* 0x003C8690, 0xC4 bytes, matching. */
int func_003C8690(void)
{
    return bond_event(0xD4, 0x10, 9, 0x11, 0, 10);
}

/* 0x003C8760, 0x80 bytes, matching. */
int func_003C8760(void)
{
    if (func_00329540(0xD5) != 0)
        return 0;
    return face(3, 10);
}

/* 0x003C87E0, 0x80 bytes, matching. */
int func_003C87E0(void)
{
    if (func_00329540(0xD6) != 0)
        return 0;
    return face(10, 7);
}

/* 0x003C8860, 0x98 bytes, matching. */
int func_003C8860(void)
{
    if (func_00329540(0xD7) != 0)
        return 0;
    if (func_0032EE10(0x13) != 0)
        return 0;
    return face(10, 0x13);
}

/* 0x003C8900, 0xD4 bytes, matching. */
int func_003C8900(void)
{
    if (func_00329540(0xD8) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (!KNOWS(10, 1))
        return 0;
    if (!KNOWS(0x12, 0))
        return 0;
    if (func_002F4080(0x12) != func_002F4080(5))
        return 0;
    return func_00328270() == 1;
}

/* 0x003C89E0, 0x78 bytes, matching. */
int func_003C89E0(void)
{
    return pair_event(0xD9, 10, 0x17);
}

/* 0x003C8A60, 0xE0 bytes, matching. */
int func_003C8A60(void)
{
    if (func_00329540(0xDA) != 0)
        return 0;
    if (func_0032EB40(2, 10, 0) == 0)
        return 0;
    if (func_002F4080(0x12) != func_002F4080(5))
        return 0;
    if (func_00328270() != 1)
        return 0;
    return face(10, 5);
}

/* 0x003C8B40, 0x80 bytes, matching. */
int func_003C8B40(void)
{
    if (func_00329540(0xDB) != 0)
        return 0;
    return face(10, 0x1A);
}

/* 0x003C8BC0, 0x94 bytes, matching. */
int func_003C8BC0(void)
{
    if (func_00329540(0xDC) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0xB, 0x10, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0xB, 0x10, 0x19F, 0x19F) != 2)
        return 0;
    return !func_0032EE10(0xB);
}

/* 0x003C8C60, 0x94 bytes, matching. */
int func_003C8C60(void)
{
    if (func_00329540(0xDD) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0xB, 0xE, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0xB, 0xE, 0x19F, 0x19F) != 2)
        return 0;
    return !func_0032EE10(0xB);
}

/* 0x003C8D00, 0x80 bytes, matching. */
int func_003C8D00(void)
{
    if (func_00329540(0xDE) != 0)
        return 0;
    return face(0xB, 0xE);
}

/* 0x003C8D80, 0x78 bytes, matching. */
int func_003C8D80(void)
{
    return pair_event(0xDF, 0xB, 0x18);
}

/* `a` and `b` of different forces and facing each other (without the commander check). */
static inline int face2(int a, int b)
{
    if (func_002F4080(a) == func_002F4080(b))
        return 0;
    return func_003C2AE0(a, b) != 0;
}

/* 0x003C8E00, 0x80 bytes, matching. */
int func_003C8E00(void)
{
    if (func_00329540(0xE0) != 0)
        return 0;
    return face(0xB, 0x12);
}

/* 0x003C8E80, 0xA0 bytes, matching. */
int func_003C8E80(void)
{
    if (func_00329540(0xE1) != 0)
        return 0;
    if (func_0032EB40(0x10, 0xB, 0) == 0)
        return 0;
    return face(0xB, 0x1A);
}

/* 0x003C8F20, 0x98 bytes, matching. */
int func_003C8F20(void)
{
    if (func_00329540(0xE2) != 0)
        return 0;
    if (func_0032EB40(2, 0xC, 0) == 0)
        return 0;
    return pair_tail(0xC, 2);
}

/* 0x003C8FC0, 0x94 bytes, matching. */
int func_003C8FC0(void)
{
    if (func_00329540(0xE3) != 0)
        return 0;
    if (func_00327820() != 2)
        return 0;
    if (func_0032EC50(func_00327820(), 0xC, 3, 0) == 0)
        return 0;
    return func_003C27A0(0, 0xC, 3, 0x19F, 0x19F) == 2;
}

/* Event `ev` (once): officer 2 knows 0xC, and 0xC faces `o`. */
static inline int c_event(int ev, int o)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_0032EB40(2, 0xC, 0) == 0)
        return 0;
    return face(0xC, o);
}

/* 0x003C9060, 0xA0 bytes, matching. */
int func_003C9060(void)
{
    return c_event(0xE4, 3);
}

/* 0x003C9100, 0xA0 bytes, matching. */
int func_003C9100(void)
{
    return c_event(0xE5, 0xB);
}

/* 0x003C91A0, 0xA0 bytes, matching. */
int func_003C91A0(void)
{
    return c_event(0xE6, 0x18);
}

/* 0x003C9240, 0x100 bytes, matching. */
int func_003C9240(void)
{
    if (func_00329540(0xE7) != 0)
        return 0;
    if (func_0032EB40(2, 0xC, 0) == 0)
        return 0;
    if (func_002F4080(5) == func_002F4080(0x12))
        return 0;
    if (func_002F4080(5) == func_002F4080(0x1B))
        return 0;
    if (func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return face2(0xC, 5);
}

/* 0x003C9340, 0xE0 bytes, matching. */
int func_003C9340(void)
{
    if (func_00329540(0xE8) != 0)
        return 0;
    if (func_0032EB40(2, 0xC, 0) == 0)
        return 0;
    if (func_002F2840(5) == 0)
        return 0;
    if (func_002F4080(5) != func_002F4080(0x12))
        return 0;
    if (func_00328270() != 1)
        return 0;
    return face2(0xC, 0x12);
}

/* 0x003C9420, 0x78 bytes, matching. */
int func_003C9420(void)
{
    return pair_event(0xE9, 0xC, 9);
}

/* 0x003C94A0, 0x58 bytes, matching. */
int func_003C94A0(void)
{
    if (func_00329540(0xEA) != 0)
        return 0;
    if (func_00327820() != 0x10)
        return 0;
    return func_0032E950() == 0xC;
}

/* 0x003C9500, 0xD0 bytes, matching. */
int func_003C9500(void)
{
    if (func_00329540(0xEB) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (NOT_KNOWS(0xC, 0))
        return 0;
    if (NOT_KNOWS(0x11, 1))
        return 0;
    if (NOT_KNOWS(0x13, 0))
        return 0;
    return !(func_0032EE10(0xC) != 0);
}

/* 0x003C95D0, 0xCC bytes, matching. */
int func_003C95D0(void)
{
    if (func_00329540(0xEC) != 0)
        return 0;
    if (func_00329540(0xEB) == 0)
        return 0;
    if (NOT_KNOWS(0xC, 0))
        return 0;
    if (NOT_KNOWS(0x11, 1))
        return 0;
    if (NOT_KNOWS(0x13, 0))
        return 0;
    return !(func_0032EE10(0xC) != 0);
}

/* 0x003C96A0, 0xDC bytes, matching. */
int func_003C96A0(void)
{
    if (func_00329540(0xED) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (func_003C2180() < 1)
        return 0;
    if (!KNOWS(0xC, 0))
        return 0;
    if (!KNOWS(0x16, 0))
        return 0;
    if (func_002F33F0(0xC) < 10)
        return 0;
    return func_002F33F0(0x16) > 9;
}

/* 0x003C9780, 0x7C bytes, matching. */
int func_003C9780(void)
{
    if (func_00329540(0xEE) != 0)
        return 0;
    if (!KNOWS(0xD, 1))
        return 0;
    if (func_002F33F0(0xD) < 1)
        return 0;
    return func_0032E950() == 7;
}

/* The common tail of events 0xC0, 0xEF and 0xF0. */
static inline int trio_tail(void)
{
    int v;

    if (!KNOWS(7, 0))
        return 0;
    if (!KNOWS(5, 0))
        return 0;
    if (!KNOWS(0xD, 0))
        return 0;
    if (KNOWS(0x12, 1))
        return 0;
    if (KNOWS(0x1B, 1))
        return 0;
    if (func_00328270() != 0 && func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return 1;
}

/* 0x003C9800, 0x184 bytes, matching. Event 0xEF (once, before 0xC0 and 0xF0, from turn 6). */
int func_003C9800(void)
{
    if (func_00329540(0xEF) != 0)
        return 0;
    if (func_00329540(0xC0) != 0)
        return 0;
    if (func_00329540(0xF0) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    return trio_tail();
}

/* 0x003C9990, 0x168 bytes, matching. Event 0xF0 (once, after 0xEF and 0xC0). */
int func_003C9990(void)
{
    if (func_00329540(0xF0) != 0)
        return 0;
    if (func_00329540(0xEF) == 0)
        return 0;
    if (func_00329540(0xC0) == 0)
        return 0;
    return trio_tail();
}

/* 0x003C9B00, 0x13C bytes, matching. */
int func_003C9B00(void)
{
    int v;

    if (func_00329540(0xF1) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (!KNOWS(0xD, 0))
        return 0;
    if (!KNOWS(5, 1))
        return 0;
    if (KNOWS(0x12, 1))
        return 0;
    if (func_002F33F0(0xD) < 10)
        return 0;
    if (func_002F33F0(5) < 5)
        return 0;
    if (func_00328270() != 0 && func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return 1;
}

/* 0x003C9C40, 0x64 bytes, matching. */
int func_003C9C40(void)
{
    if (func_00329540(0xF2) != 0)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    return KNOWS(9, 0);
}

/* 0x003C9CB0, 0x78 bytes, matching. */
int func_003C9CB0(void)
{
    if (func_00329540(0xF3) != 0)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    return KNOWS(func_00337A10(0x158), 0);
}

/* 0x003C9D30, 0xA4 bytes, matching. */
int func_003C9D30(void)
{
    int me, f;

    me = func_00327820();
    f = func_00327D50();
    if (func_003C1850() != 0)
        return 0;
    if (func_00329540(0xF4) != 0)
        return 0;
    if (me != 0xD)
        return 0;
    if (func_0032EB40(me, 0x10, 0) == 0)
        return 0;
    return func_003C2090(f, 0xF) != 0;
}

/* 0x003C9DE0, 0xFC bytes, matching. */
int func_003C9DE0(void)
{
    if (func_00329540(0xF5) != 0)
        return 0;
    if (func_00327C70() < 0x1F)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    if (func_0032EB40(func_00327820(), 0x11, 0) == 0)
        return 0;
    if (func_0032EB40(func_00327820(), func_00337A10(0xBB), 0) == 0)
        return 0;
    if (func_002F33F0(0x11) < 0xF)
        return 0;
    return func_002F33F0(func_00337A10(0xBB)) >= 0xF;
}

/* 0x003C9EE0, 0x80 bytes, matching. */
int func_003C9EE0(void)
{
    if (func_00329540(0xF6) != 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    return KNOWS(0x11, 0);
}

/* 0x003C9F60, 0x78 bytes, matching. */
int func_003C9F60(void)
{
    return pair_event(0xF7, 0xD, 0x17);
}

/* 0x003C9FE0, 0x80 bytes, matching. */
int func_003C9FE0(void)
{
    if (func_00329540(0xF8) != 0)
        return 0;
    return face(0xD, 0x16);
}

/* 0x003CA060, 0x80 bytes, matching. */
int func_003CA060(void)
{
    if (func_00329540(0xF9) != 0)
        return 0;
    return face(0xD, 0x18);
}

/* Event `ev` (once): player `p` with officer `x`. */
static inline int with_event(int ev, int p, int x)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_00327820() != p)
        return 0;
    return func_00337A10(x) == func_0032E950();
}

/* 0x003CA0E0, 0x68 bytes, matching. */
int func_003CA0E0(void)
{
    return with_event(0xFA, 0x12, 0xD7);
}

/* 0x003CA150, 0x68 bytes, matching. */
int func_003CA150(void)
{
    return with_event(0xFB, 0xD, 0xD7);
}

/* 0x003CA1C0, 0x68 bytes, matching. */
int func_003CA1C0(void)
{
    return with_event(0xFC, 0xD, 0xAB);
}

/* 0x003CA230, 0x160 bytes, matching. */
int func_003CA230(void)
{
    int v = func_002F7550(0x12);

    if (func_00329540(0xFD) != 0)
        return 0;
    if (func_00327820() != 0x12)
        return 0;
    /* officer value `v` (or func_0032EAC0) high enough (in mode 10: func_0032EAC0 0x29 or more) */
    if (func_00327C00() != 10 && v <= 0x27 && func_0032EAC0() <= 0x28)
        return 0;
    if (func_00327C00() == 10 && func_0032EAC0() < 0x29)
        return 0;
    if (func_00337A10(0xAB) != func_0032E950())
        return 0;
    if (func_002F3BB0(5) == 0)
        return 0;
    if (func_002F3BB0(0xD) == 0)
        return 0;
    if (func_00328270() != 1 && func_00328270() != 2 && func_00328270() != 4)
        return 0;
    return 1;
}

/* 0x003CA390, 0x194 bytes, matching. */
int func_003CA390(void)
{
    int v = func_002F7550(5), k;

    if (func_00329540(0xFE) != 0)
        return 0;
    if (!KNOWS(5, 1))
        return 0;
    /* officer value `v` (or func_0032EAC0) high enough (in mode 10: func_0032EAC0 0x29 or more) */
    if (func_00327C00() != 10 && v <= 0x27 && func_0032EAC0() <= 0x28)
        return 0;
    if (func_00327C00() == 10 && func_0032EAC0() < 0x29)
        return 0;
    if (func_00337A10(0xAB) != func_0032E950())
        return 0;
    if (func_002F3BB0(0x12) == 0)
        return 0;
    if (KNOWS(0x12, 1))
        return 0;
    if (func_002F3BB0(0xD) == 0)
        return 0;
    if (func_00328270() != 2 && func_00328270() != 3 && func_00328270() != 4)
        return 0;
    return 1;
}

/* 0x003CA530, 0x78 bytes, matching. */
int func_003CA530(void)
{
    return pair_event(0xFF, 0xE, 0);
}

/* 0x003CA5B0, 0x80 bytes, matching. */
int func_003CA5B0(void)
{
    if (func_00329540(0x100) != 0)
        return 0;
    return face(0xE, 1);
}

/* 0x003CA630, 0x70 bytes, matching. */
int func_003CA630(void)
{
    if (func_00329540(0x101) != 0)
        return 0;
    if (NOT_KNOWS(0xE, 0))
        return 0;
    return KNOWS(4, 0);
}

/* Event `ev` (once): player `p` with officer 0xE (with `o`) alone at side 0's front, 0xE being
 * side 0's best. */
static inline int lead_event(int ev, int o, int p)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0xE, o, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0xE, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_00327820() != p)
        return 0;
    if (func_0036B260() == 0)
        return 0;
    return func_003C2E90(0xE, 1) != 0;
}

/* 0x003CA6A0, 0xE0 bytes, matching. */
int func_003CA6A0(void)
{
    return lead_event(0x102, 2, 2);
}

/* 0x003CA780, 0xE0 bytes, matching. */
int func_003CA780(void)
{
    return lead_event(0x103, 0xD, 0xD);
}

/* Event `ev` (once): from turn `turn`, player `p` knows `o`. */
static inline int player_knows(int ev, u32 turn, int p, int o)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_00327C70() < turn)
        return 0;
    if (func_00327820() != p)
        return 0;
    return KNOWS(o, 0);
}

/* Event `ev` (once): from turn `turn`, the player knows `a` and `b` (`how`). */
static inline int knows_tail(u32 turn, int a, int b, int how);
static inline int knows2(int ev, u32 turn, int a, int b, int how)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (turn != 0 && func_00327C70() < turn)
        return 0;
    if (!KNOWS(a, how))
        return 0;
    return KNOWS(b, how);
}

/* From turn `turn`, the player knows `a` and `b` (`how`). */
static inline int knows_tail(u32 turn, int a, int b, int how)
{
    if (turn != 0 && func_00327C70() < turn)
        return 0;
    if (!KNOWS(a, how))
        return 0;
    return KNOWS(b, how);
}

/* 0x003CA860, 0x98 bytes, matching. */
int func_003CA860(void)
{
    if (func_00329540(0x104) != 0)
        return 0;
    if (func_00327C70() < 0x1F)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    if (NOT_KNOWS(0xE, 0))
        return 0;
    return func_0032EE10(0x10) != 0;
}

/* 0x003CA900, 0x9C bytes, matching. */
int func_003CA900(void)
{
    if (func_00329540(0x105) != 0)
        return 0;
    if (func_00327C70() < 0x1F)
        return 0;
    if (func_00327820() != 0x10)
        return 0;
    if (NOT_KNOWS(0xE, 0))
        return 0;
    return func_002F33F0(0xE) > 0x13;
}

/* 0x003CA9A0, 0x8C bytes, matching. */
int func_003CA9A0(void)
{
    if (func_00329540(0x106) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (NOT_KNOWS(0x12, 0))
        return 0;
    return KNOWS(0xE, 0);
}

/* 0x003CAA30, 0x80 bytes, matching. */
int func_003CAA30(void)
{
    if (func_00329540(0x107) != 0)
        return 0;
    return face(0xE, 0x15);
}

/* 0x003CAAB0, 0x70 bytes, matching. */
int func_003CAAB0(void)
{
    return knows2(0x108, 0, 0xE, 0x1B, 0);
}

/* 0x003CAB20, 0xEC bytes, matching. */
int func_003CAB20(void)
{
    if (func_00329540(0x109) != 0)
        return 0;
    if (NOT_KNOWS(0xE, 0))
        return 0;
    if (NOT_KNOWS(func_00337A10(0x3A), 0))
        return 0;
    if (NOT_KNOWS(func_00337A10(0x39), 0))
        return 0;
    return KNOWS(func_00337A10(0x2A), 0);
}

/* 0x003CAC10, 0xB0 bytes, matching. */
int func_003CAC10(void)
{
    if (func_00329540(0x10A) != 0)
        return 0;
    if (NOT_KNOWS(0xE, 0))
        return 0;
    if (NOT_KNOWS(func_00337A10(0x2A), 0))
        return 0;
    return func_002F41E0(func_00337A10(0x2A)) < func_002F41E0(0xE);
}

/* 0x003CACC0, 0x110 bytes, matching. */
int func_003CACC0(void)
{
    int me = func_00327820();

    if (func_00329540(0x10B) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    if (func_0032EB40(me, func_00337A10(0x8C), 1) == 0)
        return 0;
    if (func_0032EB40(me, 0xF, 0) == 0)
        return 0;
    if (func_002F5CC0(func_00337A10(0x8C)) != func_002F5CC0(0xF))
        return 0;
    if (func_002F3BB0(0xE) == 0)
        return 0;
    if (func_002F3BB0(0xE) == 3)
        return 0;
    return func_003282C0() == 0;
}

/* 0x003CADD0, 0xE4 bytes, matching. */
int func_003CADD0(void)
{
    if (func_00329540(0x10C) != 0)
        return 0;
    if (func_003282C0() != 0)
        return 0;
    if (func_002F2840(func_00337A10(0x8C)) == 0)
        return 0;
    if (func_002F4080(func_00337A10(0x8C)) != func_002F4080(0))
        return 0;
    return face(0xF, 0);
}

/* 0x003CAEC0, 0xB4 bytes, matching. */
int func_003CAEC0(void)
{
    if (func_00329540(0x10D) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    if (NOT_KNOWS(7, 1))
        return 0;
    if (NOT_KNOWS(0xF, 1))
        return 0;
    return KNOWS(0xE, 1);
}

/* 0x003CAF80, 0x80 bytes, matching. */
int func_003CAF80(void)
{
    if (func_00329540(0x10E) != 0)
        return 0;
    return face(0xF, 7);
}

/* 0x003CB000, 0x64 bytes, matching. */
int func_003CB000(void)
{
    if (func_00329540(0x10F) != 0)
        return 0;
    if (NOT_KNOWS(0xE, 1))
        return 0;
    return func_0032E950() == 0xF;
}

/* 0x003CB070, 0xB4 bytes, matching. */
int func_003CB070(void)
{
    if (func_00329540(0x110) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (NOT_KNOWS(0xF, 1))
        return 0;
    if (NOT_KNOWS(0x17, 1))
        return 0;
    return KNOWS(0xD, 1);
}

/* 0x003CB130, 0x8C bytes, matching. */
int func_003CB130(void)
{
    return knows2(0x111, 0x10, 0xF, 10, 1);
}

/* 0x003CB1C0, 0xC0 bytes, matching. */
int func_003CB1C0(void)
{
    if (func_00329540(0x112) != 0)
        return 0;
    if (NOT_KNOWS(0xF, 1))
        return 0;
    if (NOT_KNOWS(5, 0))
        return 0;
    if (NOT_KNOWS(10, 1))
        return 0;
    return KNOWS(6, 0);
}

/* 0x003CB280, 0x120 bytes, matching. */
int func_003CB280(void)
{
    if (func_00327C00() == 10)
        return 0;
    if (func_003C1850() != 0)
        return 0;
    if (func_00329540(0x113) != 0)
        return 0;
    if (func_00329680(10) == 0 && func_00329680(0xB) == 0 && func_0032EE10(2) != 0
        && (u32)func_00327C80() < 0x62E)
        return 0;
    if (func_0030AFF0(9) == func_002F4080(0x10))
        return 0;
    return face(0x10, 0x13);
}

/* 0x003CB3A0, 0x58 bytes, matching. */
int func_003CB3A0(void)
{
    if (func_00329540(0x114) != 0)
        return 0;
    if (func_00327820() != 0x10)
        return 0;
    return func_0032E950() == 3;
}

/* 0x003CB400, 0x70 bytes, matching. */
int func_003CB400(void)
{
    return knows2(0x115, 0, 8, 0x10, 1);
}

/* 0x003CB470, 0x80 bytes, matching. */
int func_003CB470(void)
{
    return player_knows(0x116, 0x1F, 0x10, 0xD);
}

/* 0x003CB4F0, 0x80 bytes, matching. */
int func_003CB4F0(void)
{
    return player_knows(0x117, 0x1F, 0xD, 0x10);
}

/* 0x003CB570, 0x90 bytes, matching. */
int func_003CB570(void)
{
    if (func_00329540(0x118) != 0)
        return 0;
    if (func_0032EE10(0x10) == 0)
        return 0;
    return pair_tail(0xE, 0x10);
}

/* 0x003CB600, 0xA8 bytes, matching. */
int func_003CB600(void)
{
    if (func_00329540(0x119) != 0)
        return 0;
    if (func_00327820() != 0x10)
        return 0;
    if (NOT_KNOWS(0xF, 0))
        return 0;
    if (NOT_KNOWS(0xE, 0))
        return 0;
    return func_003282C0() == 0;
}

/* 0x003CB6B0, 0x68 bytes, matching. */
int func_003CB6B0(void)
{
    return with_event(0x11A, 0x10, 0x41);
}

/* 0x003CB720, 0x84 bytes, matching. */
int func_003CB720(void)
{
    if (func_00329540(0x11B) != 0)
        return 0;
    if (NOT_KNOWS(0x10, 1))
        return 0;
    return KNOWS(func_00337A10(0x158), 1);
}

/* 0x003CB7B0, 0x9C bytes, matching. */
int func_003CB7B0(void)
{
    if (func_00329540(0x11C) != 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    if (func_00327820() != 0xD)
        return 0;
    if (NOT_KNOWS(0x11, 0))
        return 0;
    return func_002F33F0(0x11) > 0x13;
}

/* 0x003CB850, 0xA8 bytes, matching. */
int func_003CB850(void)
{
    return bond_event(0x11D, 0, 0x11, 0x10, 0, 5);
}

/* 0x003CB900, 0xA8 bytes, matching. */
int func_003CB900(void)
{
    return bond_event(0x11E, 0, 0x11, 0, 0, 10);
}

/* 0x003CB9B0, 0x8C bytes, matching. */
int func_003CB9B0(void)
{
    return knows2(0x11F, 0x15, 0x11, 3, 0);
}

/* 0x003CBA40, 0xBC bytes, matching. */
int func_003CBA40(void)
{
    if (func_00329540(0x120) != 0)
        return 0;
    if (func_0032EE10(0x16) != 0)
        return 0;
    if (func_002F4080(4) != func_002F4080(0x16))
        return 0;
    return face(0x11, 4);
}

/* 0x003CBB00, 0xA8 bytes, matching. */
int func_003CBB00(void)
{
    return bond_event(0x121, 0, 0x11, 0x16, 0, 0x1E);
}

/* 0x003CBDF0, 0xB8 bytes, matching. */
int func_003CBDF0(void)
{
    if (func_00329540(0x123) != 0)
        return 0;
    if (func_00327820() != 0x12)
        return 0;
    if (!KNOWS(5, 0))
        return 0;
    if (func_00328270() != 0 && func_00328270() != 1)
        return 0;
    if (func_00327CC0() != 0)
        return 0;
    return 1;
}

/* 0x003CBEB0, 0xEC bytes, matching. */
int func_003CBEB0(void)
{
    if (func_00329540(0x124) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0x12, 5, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0x12, 5, 0x19F, 0x19F) != 2)
        return 0;
    if (func_003C27A0(1, 2, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_0032EE10(2) == 0)
        return 0;
    if (func_0032EE10(0x12) == 0)
        return 0;
    return func_00328270() == 1;
}

/* 0x003CBFA0, 0xC4 bytes, matching. */
int func_003CBFA0(void)
{
    int v;

    if (func_00329540(0x125) != 0)
        return 0;
    v = func_00328270();
    if (v != 2 && func_00328270() != 3 && func_00328270() != 4)
        return 0;
    return face(0x12, 5);
}

/* 0x003CC070, 0xA8 bytes, matching. */
int func_003CC070(void)
{
    if (func_00329540(0x126) != 0)
        return 0;
    if (func_0032EE10(0x12) != 0)
        return 0;
    if (func_0032EE10(0x10) != 0)
        return 0;
    return pair_tail(0x12, 0x10);
}

/* 0x003CC120, 0xD0 bytes, matching. */
int func_003CC120(void)
{
    if (func_00329540(0x127) != 0)
        return 0;
    if (func_0032EB40(2, 10, 0) == 0)
        return 0;
    if (func_002F3BB0(5) == 0)
        return 0;
    if (func_00328270() == 0)
        return 0;
    return face(0x12, 10);
}

/* 0x003CC1F0, 0x80 bytes, matching. */
int func_003CC1F0(void)
{
    if (func_00329540(0x128) != 0)
        return 0;
    return face(0x12, 0x18);
}

/* 0x003CC270, 0x80 bytes, matching. */
int func_003CC270(void)
{
    if (func_00329540(0x129) != 0)
        return 0;
    return face(0x12, 0x1A);
}

/* 0x003CC2F0, 0x80 bytes, matching. */
int func_003CC2F0(void)
{
    if (func_00329540(0x12A) != 0)
        return 0;
    return face(0x12, 0x19);
}

/* 0x003CC370, 0x80 bytes, matching. */
int func_003CC370(void)
{
    if (func_00329540(299) != 0)
        return 0;
    return face(0x12, 0x1B);
}

/* 0x003CC3F0, 0x7C bytes, matching. */
int func_003CC3F0(void)
{
    if (func_00329540(300) != 0)
        return 0;
    if (!KNOWS(0x11, 1))
        return 0;
    if (func_002F33F0(0x11) < 1)
        return 0;
    return func_0032E950() == 0x13;
}

/* 0x003CC470, 0xE0 bytes, matching. */
int func_003CC470(void)
{
    if (func_00329540(0x12D) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0x11, 0x13, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0x13, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_00327820() != 0x11)
        return 0;
    if (func_0036B260() == 0)
        return 0;
    return func_003C2E90(0x13, 1) != 0;
}

/* 0x003CC550, 0xA8 bytes, matching. */
int func_003CC550(void)
{
    if (func_00329540(0x12E) != 0)
        return 0;
    if (!KNOWS(0x11, 1))
        return 0;
    if (!KNOWS(0x13, 0))
        return 0;
    if (func_002F33F0(0x11) < 5)
        return 0;
    return func_002F33F0(0x13) > 4;
}

/* 0x003CC600, 0xA8 bytes, matching. */
int func_003CC600(void)
{
    if (func_00329540(0x12F) != 0)
        return 0;
    if (!KNOWS(8, 1))
        return 0;
    if (!KNOWS(0x13, 0))
        return 0;
    if (func_002F33F0(8) < 5)
        return 0;
    return func_002F33F0(0x13) > 4;
}

/* 0x003CC6B0, 0x80 bytes, matching. */
int func_003CC6B0(void)
{
    if (func_00329540(0x130) != 0)
        return 0;
    return face(8, 0x13);
}

/* 0x003CC730, 0x80 bytes, matching. */
int func_003CC730(void)
{
    if (func_00329540(0x131) != 0)
        return 0;
    return face(0x13, 4);
}

/* 0x003CC7B0, 0x70 bytes, matching. */
int func_003CC7B0(void)
{
    if (func_00329540(0x132) != 0)
        return 0;
    if (NOT_KNOWS(0x13, 1))
        return 0;
    return KNOWS(0x14, 0);
}

extern int g_0041C460[3];
typedef struct { int v[3]; } Int3;

/* 0x003CC820, 0xE0 bytes, matching. */
int func_003CC820(void)
{
    if (func_00329540(0x133) != 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0x13, 3, 1) == 0)
        return 0;
    if (func_003C27A0(0, 0x13, 3, 0x19F, 0x19F) != 2)
        return 0;
    if (func_0036B260() == 0)
        return 0;
    if (func_003C2E90(0x13, 0) == 0)
        return 0;
    return func_003C2E90(3, 0) != 0;
}

/* Officer 0x14 alone on side 0, as its commander, without officer 0x158. */
static inline int x14_alone(void)
{
    if (!KNOWS(0x14, 1))
        return 0;
    if (func_003C27A0(0, 0x14, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_003620E0(0, 0) != 0x14)
        return 0;
    return func_003C27A0(0, func_00337A10(0x158), 0x19F, 0x19F, 0x19F) != 1;
}

/* 0x003CC900, 0xC8 bytes, matching. */
int func_003CC900(void)
{
    if (func_00329540(0x134) != 0)
        return 0;
    return x14_alone();

}

/* 0x003CC9D0, 0xFC bytes, matching. */
int func_003CC9D0(void)
{
    if (func_00329540(0x135) != 0)
        return 0;
    if (func_00329540(0x134) == 0)
        return 0;
    if (!KNOWS(0x14, 1))
        return 0;
    if (func_003C27A0(0, 0x14, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_003620E0(0, 0) != 0x14)
        return 0;
    if (func_003C27A0(0, func_00337A10(0x158), 0x19F, 0x19F, 0x19F) == 1)
        return 0;
    return !func_0036B260();
}

/* 0x003CCAD0, 0x78 bytes, matching. */
int func_003CCAD0(void)
{
    return pair_event(0x136, 0x14, 2);
}

/* 0x003CCB50, 0x70 bytes, matching. */
int func_003CCB50(void)
{
    return knows2(0x137, 0, 5, 0x14, 1);
}

/* 0x003CCBC0, 0xA8 bytes, matching. */
int func_003CCBC0(void)
{
    if (func_00329540(0x138) != 0)
        return 0;
    if (!KNOWS(0x14, 1))
        return 0;
    if (!KNOWS(0xC, 0))
        return 0;
    if (func_002F33F0(0x14) < 10)
        return 0;
    return func_002F33F0(0xC) > 9;
}

/* 0x003CCC70, 0x74 bytes, matching. */
int func_003CCC70(void)
{
    if (func_00329540(0x139) != 0)
        return 0;
    if (NOT_KNOWS(0x14, 1))
        return 0;
    return func_003C27A0(0, 0x14, 0x19F, 0x19F, 0x19F) == 1;
}

/* 0x003CCCF0, 0x80 bytes, matching. */
int func_003CCCF0(void)
{
    if (func_00329540(0x13A) != 0)
        return 0;
    return face(0x14, 0xE);
}

/* 0x003CCD70, 0xA4 bytes, matching. */
int func_003CCD70(void)
{
    if (func_00329540(0x13B) != 0)
        return 0;
    if (func_00329540(0x13C) != 0)
        return 0;
    return knows_tail(0xB, 0x14, 0xF, 0);
}

/* 0x003CCE20, 0xCC bytes, matching. */
int func_003CCE20(void)
{
    if (func_00329540(0x13C) != 0)
        return 0;
    if (func_00329540(0x13B) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (NOT_KNOWS(0x14, 0))
        return 0;
    if (NOT_KNOWS(0xF, 0))
        return 0;
    return KNOWS(0x15, 0);
}

/* 0x003CCEF0, 0x80 bytes, matching. */
int func_003CCEF0(void)
{
    if (func_00329540(0x13D) != 0)
        return 0;
    return face(0x14, 0xF);
}

/* 0x003CCF70, 0x80 bytes, matching. */
int func_003CCF70(void)
{
    if (func_00329540(0x13E) != 0)
        return 0;
    return face(0x14, 0x15);
}

/* 0x003CCFF0, 0x120 bytes, matching. Event 0x13F (once): officers 0x11, 0xD and 0x10 on side 0 against 0x14
 * alone, with none of those four ruling the forces concerned. */
int func_003CCFF0(void)
{
    Int3 t = *(Int3 *)g_0041C460;
    int k;

    if (func_00329540(0x13F) != 0)
        return 0;
    if (func_003C27A0(0, 0x11, 0xD, 0x10, 0x19F) != 3)
        return 0;
    if (func_003C27A0(1, 0x14, 0x19F, 0x19F, 0x19F) != 1)
        return 0;
    if (func_002F9260(func_00327D50()) == 0x14)
        return 0;
    for (k = 0; k < 3; k++) {
        if (t.v[k] == func_002F9260(func_0032EB00()))
            return 0;
    }
    return 1;
}

/* 0x003CD110, 0x138 bytes, matching. Event 0x140 (once): 0x14 faces 0x12 as a commander, and either the
 * player knows 0x12 or func_0036B260 (not both). */
int func_003CD110(void)
{
    if (func_00329540(0x140) != 0)
        return 0;
    if (func_003C2570() == 0)
        return 0;
    if (func_002F4080(0x14) == func_002F4080(0x12))
        return 0;
    if (func_003C2AE0(0x14, 0x12) == 0)
        return 0;
    if (func_003620E0(0, 0) != 0x12 && func_003620E0(1, 0) != 0x12)
        return 0;
    if (KNOWS(0x12, 1) && func_0036B260() != 0)
        return 0;
    if (!KNOWS(0x12, 1) && func_0036B260() == 0)
        return 0;
    return 1;
}

/* 0x003CD250, 0x74 bytes, matching. */
int func_003CD250(void)
{
    if (func_00329540(0x141) != 0)
        return 0;
    if (NOT_KNOWS(0x14, 1))
        return 0;
    return func_00337A10(0x157) == func_0032E950();
}

/* 0x003CD2D0, 0x190 bytes, matching. Event 0x142 (once): the player knows officers 0x14, 0x153, 0x156 and
 * 0x158, all in 0x14's region. */
int func_003CD2D0(void)
{
    int r = func_002F5CC0(0x14);

    if (!force_ok(r))
        return 0;
    if (func_00329540(0x142) != 0)
        return 0;
    if (!KNOWS(func_00337A10(0x153), 1))
        return 0;
    if (!KNOWS(func_00337A10(0x156), 1))
        return 0;
    if (!KNOWS(0x14, 1))
        return 0;
    if (!KNOWS(func_00337A10(0x158), 1))
        return 0;
    if (r != func_002F5CC0(func_00337A10(0x153)))
        return 0;
    if (r != func_002F5CC0(func_00337A10(0x156)))
        return 0;
    return r == func_002F5CC0(func_00337A10(0x158));
}

/* 0x003CD460, 0xC4 bytes, matching. */
int func_003CD460(void)
{
    if (func_00329540(0x143) != 0)
        return 0;
    if (!KNOWS(0x15, 1))
        return 0;
    if (!KNOWS(0x11, 0))
        return 0;
    if ((u32)func_003C2FD0() < 6)
        return 0;
    if (func_002F33F0(0x15) < 10)
        return 0;
    return func_002F33F0(0x11) > 9;
}

/* 0x003CD530, 0x78 bytes, matching. */
int func_003CD530(void)
{
    return pair_event(0x144, 0x15, 0x14);
}

/* 0x003CD5B0, 0x8C bytes, matching. */
int func_003CD5B0(void)
{
    return knows2(0x145, 0xB, 0, 0x16, 0);
}

/* 0x003CD640, 0x64 bytes, matching. */
int func_003CD640(void)
{
    if (func_00329540(0x146) != 0)
        return 0;
    if (func_00327820() != 4)
        return 0;
    return KNOWS(0x16, 0);
}

/* 0x003CD6B0, 0x80 bytes, matching. */
int func_003CD6B0(void)
{
    if (func_00329540(0x147) != 0)
        return 0;
    return face(0x16, 9);
}

/* 0x003CD730, 0x8C bytes, matching. */
int func_003CD730(void)
{
    return knows2(0x148, 0x1F, 9, 0x16, 0);
}

/* 0x003CD7C0, 0xE0 bytes, matching. */
int func_003CD7C0(void)
{
    if (func_00329540(0x149) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (func_00327820() != 8)
        return 0;
    return bond_tail(9, 0x16, 0, 5);
}

/* 0x003CD8A0, 0xA8 bytes, matching. */
int func_003CD8A0(void)
{
    return bond_event(0x14A, 0, 9, 0x16, 0, 0xF);
}

/* 0x003CD950, 0x80 bytes, matching. */
int func_003CD950(void)
{
    if (func_00329540(0x14B) != 0)
        return 0;
    return face(0x16, 0xB);
}

/* 0x003CD9D0, 0x80 bytes, matching. */
int func_003CD9D0(void)
{
    if (func_00329540(0x14C) != 0)
        return 0;
    return face(0x16, 0x10);
}

/* 0x003CDA50, 0x80 bytes, matching. */
int func_003CDA50(void)
{
    if (func_00329540(0x14D) != 0)
        return 0;
    return face(0x16, 0x11);
}

/* 0x003CDAD0, 0xEC bytes, matching. */
int func_003CDAD0(void)
{
    if (func_00329540(0x14E) != 0)
        return 0;
    if (!KNOWS(0x12, 0))
        return 0;
    if (!KNOWS(0, 0))
        return 0;
    if (!KNOWS(0x16, 0))
        return 0;
    if (func_002F33F0(0x12) < 5)
        return 0;
    if (func_002F33F0(0) < 5)
        return 0;
    return func_002F33F0(0x16) > 4;
}

/* 0x003CDBC0, 0xE0 bytes, matching. */
int func_003CDBC0(void)
{
    if (func_00329540(0x14F) != 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    if (func_00327820() != 2)
        return 0;
    return bond_tail(0x17, 0xD, 0, 0x14);
}

/* Event `ev` (once): `o` (with func_0032EE10 false) together with 0x17 on side 0. */
static inline int x17_pair(int ev, int o)
{
    if (func_00329540(ev) != 0)
        return 0;
    if (func_0032EE10(o) != 0)
        return 0;
    return pair_tail(0x17, o);
}

/* 0x003CDCA0, 0xB4 bytes, matching. */
int func_003CDCA0(void)
{
    if (func_00329540(0x150) != 0)
        return 0;
    if (func_0032EE10(func_00337A10(0x9D)) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0x17, func_00337A10(0x9D), 1) == 0)
        return 0;
    return func_003C27A0(0, 0x17, func_00337A10(0x9D), 0x19F, 0x19F) == 2;
}

/* 0x003CDD60, 0xB4 bytes, matching. */
int func_003CDD60(void)
{
    if (func_00329540(0x151) != 0)
        return 0;
    if (func_0032EE10(func_00337A10(0xB2)) != 0)
        return 0;
    if (func_0032EC50(func_00327820(), 0x17, func_00337A10(0xB2), 1) == 0)
        return 0;
    return func_003C27A0(0, 0x17, func_00337A10(0xB2), 0x19F, 0x19F) == 2;
}

/* 0x003CDE20, 0x90 bytes, matching. */
int func_003CDE20(void)
{
    return x17_pair(0x152, 0x11);
}

/* 0x003CDEB0, 0x78 bytes, matching. */
int func_003CDEB0(void)
{
    return pair_event(0x153, 0x17, 4);
}

/* 0x003CDF30, 0x70 bytes, matching. */
int func_003CDF30(void)
{
    return knows2(0x154, 0, 0x17, 8, 1);
}

/* 0x003CDFA0, 0x8C bytes, matching. */
int func_003CDFA0(void)
{
    return knows2(0x155, 6, 0x17, 0x1A, 1);
}

/* 0x003CE030, 0x80 bytes, matching. */
int func_003CE030(void)
{
    if (func_00329540(0x156) != 0)
        return 0;
    return face(0x17, 0xB);
}

/* 0x003CE0B0, 0x8C bytes, matching. */
int func_003CE0B0(void)
{
    if (func_00329540(0x157) != 0)
        return 0;
    if (func_00327C70() < 0x10)
        return 0;
    if (NOT_KNOWS(0x18, 1))
        return 0;
    return KNOWS(5, 0);
}

/* 0x003CE140, 0x8C bytes, matching. */
int func_003CE140(void)
{
    if (func_00329540(0x158) != 0)
        return 0;
    if (func_00327C70() < 0xB)
        return 0;
    if (NOT_KNOWS(0x18, 1))
        return 0;
    return KNOWS(7, 0);
}

/* 0x003CE1D0, 0x8C bytes, matching. */
int func_003CE1D0(void)
{
    if (func_00329540(0x159) != 0)
        return 0;
    if (func_00327C70() < 0x15)
        return 0;
    if (NOT_KNOWS(1, 1))
        return 0;
    return KNOWS(0x18, 0);
}

/* 0x003CE260, 0x100 bytes, matching. Event 0x15A (once): officer 4 on the player's side faces officer
 * 0x166 on the other one. */
int func_003CE260(void)
{
    if (func_00329540(0x15A) != 0)
        return 0;
    if (func_0032EE10(func_00337A10(0x166)) == 0)
        return 0;
    if (func_0032EE10(4) == 0)
        return 0;
    if (func_003C25E0(4) == 0)
        return 0;
    if (func_003C26C0(func_00337A10(0x166)) == 0)
        return 0;
    if (func_003C23A0() == 0)
        return 0;
    if (func_002F4080(4) == func_002F4080(func_00337A10(0x166)))
        return 0;
    return func_003C2AE0(4, func_00337A10(0x166)) != 0;
}

/* 0x003CE360, 0xCC bytes, matching. */
int func_003CE360(void)
{
    if (func_00329540(0x15B) != 0)
        return 0;
    if (func_00327C70() < 6)
        return 0;
    if (func_00337A10(0x166) != func_00327820())
        return 0;
    if (NOT_KNOWS(func_00337A10(0x176), 0))
        return 0;
    return KNOWS(func_00337A10(0x173), 0);
}
