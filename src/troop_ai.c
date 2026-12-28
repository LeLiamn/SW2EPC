/*
 * troop_ai.c - the foot soldiers' choices in battle (attack, guard, back off, use an item), drawn
 * from the chance table of their kind (func_001F14E0), and the map objects that act on the stage
 * units around them. Original file name unknown (parts of 0x0027B610-0x0027DF8C).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Soldier (`s`): +0x08 its target link, +0x14 its actor, +0x78 a wait (u16), +0x7C its stance
 * (0 attack, 1 guard, 2-3 flee), +0x7D its order, +0xA4, +0xB8 flags (0x20: side 1), +0xBC its
 * order bits (bits 6-18 the current order).
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001F0520   /* the original callers here see it this way */
unsigned int func_001F0520(unsigned char *);
#endif
#ifndef SW2E_PC
/* The original callers here pass the float last (same registers: a0, a1 then f12). */
#define SW2E_OWN_PROTO_func_0027B350
int func_0027B350(unsigned char *s, unsigned char *cmd, float lim);
#define GO_TO(f, s, c) func_0027B350(s, c, f)
#else
#define GO_TO(f, s, c) func_0027B350(f, s, c)
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00190060   /* the original caller here passes an int */
void func_00190060(int kind);
#endif
#define SW2E_FILE_TROOP_AI_C
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_006A3A30[][0xC0];            /* the battle officers (0 and 1: the commanders) */
extern u8 g_00753190[0x10][0x1A0];       /* the items */
extern u8 g_00440418[];
extern u8 g_00693970[];                  /* the game state (battle officers at +0x100C0) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
#define UNITS PS2_GETP(u8 *, 0x700001D0)       /* (scratchpad) the stage units (0x70 bytes each) */
#define UNITS_SET(v) PS2_SETP(0x700001D0, v)
#define g_700001E0 ((u8 *)PS2_PTR(0x700001E0))    /* (scratchpad) a unit bit set */

void func_00204D00(u8 *s, int a);
void func_00206080(u8 *s);
void func_002AFC20(u8 *s);
void func_00204B60(u8 *s, u32 f);
void func_00238AE0(u8 *s, int t);
void func_00204BB0(u8 *s);
int func_0027D6B0(u8 *u, int how);
int func_0027D960(int layer, u8 *a, u8 *b, int (*fn)(u8 *u, u8 *ctx), u8 *ctx);

void func_0027B730(u8 *s);
void func_0027C030(u8 *s);
void func_0027C210(u8 *s, int f);

/* Sets soldier `s`'s order to 2 (its order bits cleared). */
static inline void order2(u8 *s)
{
    *(u32 *)(s + 0xBC) &= 0xFFF8003F;
    s[0x7D] = 2;
}

/* The commander of soldier `s`'s side. */
#define SIDE_CMD(s) (g_006A3A30[(*(u32 *)((s) + 0xB8) & 0x20) == 0])
/* The same side as an index (0/1) set with branches as the original does. */
#ifdef SW2E_PC
#define SIDE_IDX(s) ((*(u32 *)((s) + 0xB8) & 0x20) == 0)
#else
#define SIDE_IDX(s) ((int)((*(u32 *)((s) + 0xB8) & 0x20) ? (void *)0 : (void *)1))
#endif
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)

/* Soldier `s`'s actor forgets its move target. */
static inline void stop_target(u8 *a)
{
    *(u32 *)(a + 0x13C) = 0;
    v4_copy(a + 0x1D0, PS2_PTR(0x700000C0));
}

/* 0x0027B610, 0x9C bytes, matching. Soldier `s` charges (alone or with others, by chance). */
void func_0027B610(u8 *s)
{
    u8 *t = func_001F14E0(s);

    int c;

    order2(s);
    c = t[1];
    if (RANDOM() % 100 < c)
        func_00204D00(s, 2);
    else
        func_00204D00(s, 1);
}

/* 0x0027B6B0, 0x7C bytes, matching. */
void func_0027B6B0(u8 *s)
{
    u8 *t = func_001F14E0(s);

    int c = t[3];

    if (RANDOM() % 100 < c)
        func_00236DD0(PS2_ADDR(s));
    else
        func_0027B730(s);
}

/* The weapon kind a troop's action uses ('j' without one). */
static inline u8 weapon_of(u8 *a)
{
    u8 *m = PS2_LOADP(u8 *, a + 0x110);

    return m != 0 ? m[0x1C] : 'j';
}

/* Is the weapon kind `x` or `y`? */
static inline int is_kind(u8 *a, int x, int y)
{
    u8 w = weapon_of(a);
    int ok = w == x;

    if (!ok)
        ok = w == y;
    return ok;
}

/* The commander's life left, under a half: 0 at a half to 1 at none. */
static inline float life_lost(short *life)
{
    if (life[1] <= life[0] / 2) {
        float p, q;

        p = 100.0f * ((float)life[1] / (float)life[0]);
        p = 50.0f - p;
        return p / 50.0f;
    }
    return 0.0f;
}

/* 0x0027B730, 0x238 bytes, matching. Soldier `s` with a target: charges by chance (more when its side's
 * commander is hurt; half for some weapon kinds). */
void func_0027B730(u8 *s)
{
    u8 *t = func_001F14E0(s), *a;
    u32 f;
    float k, hurt;
    int c;
    u32 r;

    if (func_00236F30(s) == 0)
        return;
    func_00236ED0(s);
    f = *(u32 *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (s + 8)) + 0x14)) + 0x210)) + 0x18);
    if ((f & 0x800) != 0 || (f & 0x2000) != 0)
        return;
    a = PS2_LOADP(u8 *, (s + 0x14));
    if (is_kind(a, ',', 0x1F))
        k = 1.0f;
    else if (is_kind(a, '-', 0x1E))
        k = 0.5f;
    else
        k = 1.0f;
    hurt = life_lost((short *)(a[0x14E] == 3 ? g_006A3A30[1] + 0x80 : g_006A3A30[0] + 0x80));
    c = (int)((float)(int)t[8] * k);
    c += (int)((float)c * hurt);
    if (RANDOM() % 100 < (u32)c)
        func_0027B610(s);
    else
        func_00206080(s);
}

/* 0x0027B970, 0x74 bytes, matching. A soldier's choice by stance (target kind 1). */
void func_0027B970(u8 *s)
{
    switch (s[0x7C]) {
    case 0:
        func_0027B6B0(s);
        break;
    case 1:
        func_0027B730(s);
        break;
    case 2:
    case 3:
        func_00239780(s, 1);
        break;
    }
}

/* 0x0027B9F0, 0xF4 bytes, matching. An archer's choice: shoot, volley, step back or wait. */
void func_0027B9F0(u8 *s)
{
    u32 c;
    u8 *t = func_001F14E0(s);

    if (c = t[0], c > RANDOM() % 100)
        func_002B0180(s, 0);
    else if (c = t[1], c > RANDOM() % 100)
        func_002B0180(s, 1);
    else if (c = t[3], c > RANDOM() % 100)
        func_002AFC20(s);
    else
        func_00206080(s);
}

/* 0x0027BAF0, 0x74 bytes, matching. */
void func_0027BAF0(u8 *s)
{
    switch (s[0x7C]) {
    case 0:
        func_0027B9F0(s);
        break;
    case 1:
        func_002396B0(PS2_ADDR(s), 1);
        break;
    case 2:
    case 3:
        func_00239780(s, 1);
        break;
    }
}

/* 0x0027BE70, 0x1C0 bytes, matching. Whether soldier `s` goes for a healing item (its commander below half
 * life, no item of kind 5 already lying around). */
int func_0027BE70(u8 *s)
{
    short *l = (short *)(g_00693970 + SIDE_IDX(s) * 0xC0 + 0x10140);
    float life = (float)l[1], most = (float)l[0];
    u8 *t;
    u32 k;
    u32 n;
    float f;

    if (!(life * 2.0f <= most))
        return 0;
    t = func_001F14E0(s);
    n = t[9];
    f = ((50.0f - life / most * 100.0f) * 0.01f + 1.0f);
    if (RANDOM() % 100 >= (u32)(int)(f * (float)n))
        return 0;
    for (k = 0; k < 0x10; k++) {
        if (BIT(g_00753190[k], 0x19F, 0) != 0 && g_00753190[k][0x19D] == 5)
            return 0;
    }
    return 1;
}

/* 0x0027C1D0, 0x34 bytes, matching. */
void func_0027C1D0(u8 *s)
{
    order2(s);
    func_00204B60(s, 2);
}

/* 0x0027C3E0, 0x38 bytes, matching. */
void func_0027C3E0(u8 *s)
{
    order2(s);
    func_00204B60(s, 0x200);
}

/* 0x0027C420, 0x38 bytes, matching. */
void func_0027C420(u8 *s)
{
    order2(s);
    func_00271A10(PS2_ADDR(s), 7);
}

/* 0x0027C460, 0xF0 bytes, matching. A spearman's choice: thrust, attack, close in or wait. */
void func_0027C460(u8 *s)
{
    u32 c;
    u8 *t = func_001F14E0(s);

    if (c = t[0], c > RANDOM() % 100)
        func_0027C210(s, 1);
    else if (c = t[1], c > RANDOM() % 100)
        func_0027C1D0(s);
    else if (c = t[3], c > RANDOM() % 100)
        func_0027C030(s);
    else
        func_00206080(s);
}

/* 0x0027C550, 0xB4 bytes, matching. Its guard choice. */
void func_0027C550(u8 *s)
{
    u8 *t = func_001F14E0(s);

    int c = t[0];
    int d;

    if (RANDOM() % 100 < c)
        func_0027C420(s);
    else if (d = t[1], RANDOM() % 100 < d)
        func_0027C3E0(s);
    else
        func_00239830(s);
}

/* 0x0027C610, 0x74 bytes, matching. */
void func_0027C610(u8 *s)
{
    switch (s[0x7C]) {
    case 0:
        func_0027C460(s);
        break;
    case 1:
        func_0027C550(s);
        break;
    case 2:
    case 3:
        func_00239780(s, 1);
        break;
    }
}

/* 0x0027C910, 0xB0 bytes, matching. Chance `c` raised when the soldier's life is below half (at most 50). */
static int func_0027C910(u8 *s, int c)
{
    float life = (float)*(short *)(s + 0x82), most = (float)*(short *)(s + 0x80);

    if (life * 2.0f < most) {
        c += (int)((float)c * (0.02f * (50.0f - life / most * 100.0f)));
        c = c > 0x32 ? 0x32 : c;
    }
    return c;
}

/* 0x0027C9C0, 0x9C bytes, matching. */
void func_0027C9C0(u8 *s)
{
    u8 *t = func_001F14E0(s);

    int c = t[4];

    if (RANDOM() % 100 < c) {
        order2(s);
        func_00271A10(PS2_ADDR(s), 2);
    } else {
        func_00238AE0(s, 0x28);
    }
}

/* 0x0027CA60, 0x88 bytes, matching. An attack (`strong`: 0x1000001; else 1 or 2 at random). */
void func_0027CA60(u8 *s, int strong)
{
    u32 f = 2;

    order2(s);
    if (strong != 0) {
        f = 0x1000001;
    } else {
        if (RANDOM() % 100 < 0x32)
            f = 1;
    }
    func_00204B60(s, f);
}

/* 0x0027CAF0, 0x120 bytes, matching. A swordsman's choice (bolder when hurt). */
void func_0027CAF0(u8 *s)
{
    u32 c;
    u8 *t = func_001F14E0(s);

    if (c = func_0027C910(s, t[0]), RANDOM() % 100 < c)
        func_0027CA60(s, 0);
    else if (c = func_0027C910(s, t[1]), RANDOM() % 100 < c)
        func_0027CA60(s, 1);
    else if (c = t[3], c > RANDOM() % 100)
        func_0027C9C0(s);
    else
        func_00206080(s);
}

/* 0x0027CC10, 0xD8 bytes, matching. Its guard choice. */
void func_0027CC10(u8 *s)
{
    u8 *l = PS2_LOADP(u8 *, (s + 8)), *t;
    int c;

    if (l == 0)
        return;
    t = func_001F14E0(s);
    c = *(int *)(l + 0xC) != 0;
    if (!c && (c = t[6], RANDOM() % 100 < c)) {
        order2(s);
        func_00271A10(PS2_ADDR(s), 2);
    } else {
        func_00204BB0(s);
        *(u32 *)(s + 0xBC) &= 0xFFF8003F;
        s[0x7D] = 1;
    }
}

/* 0x0027CCF0, 0x74 bytes, matching. */
void func_0027CCF0(u8 *s)
{
    switch (s[0x7C]) {
    case 0:
        func_0027CAF0(s);
        break;
    case 1:
        func_0027CC10(s);
        break;
    case 2:
    case 3:
        func_00239780(s, 1);
        break;
    }
}

/* 0x0027D050, 0x14C bytes, matching. Now and then a soldier drops a healing item (8 or 9) for its
 * commander below a quarter of its life (or 50). */
int func_0027D050(u8 *s, u8 *t)
{
    short *l;
    int lim;
    u32 n = t[9];

    if (RANDOM() % 100 >= n)
        return 0;
    lim = *(u16 *)(s + 0xA4) > 0;
    if (lim)
        return 0;
    l = (short *)(g_00693970 + SIDE_IDX(s) * 0xC0 + 0x10140);
    lim = l[0] / 4;
#ifdef SW2E_PC
    lim = lim < 0x32 ? lim : 0x32;
#else
    lim = (int)(lim < 0x32 ? (void *)lim : (void *)0x32);
#endif
    if (l[1] >= lim)
        return 0;
    func_0024D380((RANDOM() & 1) == 0 ? 8 : 9, PS2_ADDR(PS2_LOADP(u8 *, (s + 0x14))));
    func_00206080(s);
    return 1;
}

/* 0x0027D1A0, 0x114 bytes, matching. A supply soldier's choice. */
void func_0027D1A0(u8 *s)
{
    u32 c;
    u8 *t = func_001F14E0(s);

    if (func_0027D050(s, t) != 0)
        return;
    if (c = t[0], c > RANDOM() % 100)
        func_002B0180(s, 0);
    else if (c = t[1], c > RANDOM() % 100)
        func_002B0180(s, 1);
    else if (c = t[3], c > RANDOM() % 100)
        func_002AFC20(s);
    else
        func_00206080(s);
}

/* 0x0027D2C0, 0x74 bytes, matching. */
void func_0027D2C0(u8 *s)
{
    switch (s[0x7C]) {
    case 0:
        func_0027D1A0(s);
        break;
    case 1:
        func_002396B0(PS2_ADDR(s), 1);
        break;
    case 2:
    case 3:
        func_00239780(s, 1);
        break;
    }
}

extern int g_0045D55C;                          /* (small data) the set of object classes (bits) */
extern int g_0045D540;                          /* (small data) the objects (3 bytes each) */
extern u8 g_0043FE40[][0x30];                   /* the object kinds */

/* Whether two bit masks share a bit. */
static inline int bits_both(int a, int b)
{
    return (a & b) != 0;
}

/* Whether bit `c` of the set `s` is on (class 0 never is). */
static inline int in_class_set(int c)
{
    u8 *s = (u8 *)PS2_PTR(g_0045D55C);

    u32 b;

    if (c == 0)
        return 0;
    b = s[(u32)c >> 3];
    return bits_both(1 << c % 8, b);
}

extern int g_00669DB8[];                        /* the game mode */
typedef struct { u8 kind, turn, b2; } ObjClass;  /* a map object of the class table */
typedef struct { u8 pad0[0x10]; u32 flags; u8 pad14[8]; u32 apply; u8 pad20[0x10]; } KindRow;

/* Whether the class's object stands the other way round (in game mode 2: with any turn). */
static inline int obj_turned(ObjClass *o)
{
    int turn = o->turn;

    if (g_00669DB8[0] == 2)
        return turn != 0;
    return turn == 1;
}

/* The door action for a map object that stands the other way round. */
static inline u8 door_swap(u8 how)
{
    switch (how) {
    case 0:
        return 1;
    case 2:
        return 3;
    case 1:
        return 0;
    case 3:
        return 2;
    }
    return how;
}

/* Whether a door action opens (0 / 2). */
static inline int door_opens(u8 how)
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

/* 0x0027D6B0, 0x2B0 bytes, matching. Stage unit `u` takes action `how` (0/2 open, 1/3 shut) of its map
 * object, if its object is in the set at g_0045D55C and its kind's apply handler
 * (table 0x0043FE40 +0x1C) agrees; reversed objects (byte 1: 1, or any in game mode 2) swap
 * 0<->1 and 2<->3 for that handler. Kind 0 (gates) sets its door boxes (0x001F5570), the others
 * their flags 2/4 (+0x69); kinds with flag 1 also flag 8. 1 when done. */
int func_0027D6B0(u8 *u, int how)
{
    u8 c = func_001FF100(*(u16 *)(u + 0x54), 10);

    if (in_class_set(c)) {
        ObjClass *o = &((ObjClass *)PS2_PTR(g_0045D540))[c];
        u8 kind = o->kind;
        KindRow *t;
        int a;

        if (obj_turned(o))
            a = door_swap(how);
        else
            a = how & 0xFF;
        t = &((KindRow *)g_0043FE40)[kind];
        if (t->apply == 0 || ((int (*)(u8 *, int))PS2_FUNC(t->apply))(u, a) != 0) {
            if (door_opens(how)) {
                if (kind == 0)
                    func_001F5570(u, 1);
                else
                    u[0x69] |= 6;
                if (t->flags & 1)
                    u[0x69] |= 8;
            } else {
                if (kind == 0)
                    func_001F5570(u, 0);
                else
                    u[0x69] &= 0xF9;
                if (t->flags & 1)
                    u[0x69] &= 0xF7;
            }
            {
                int on = u[0x69] & 1;

                func_0027E6E0(u, door_opens(how), !(on != 0));
            }
            return 1;
        }
    }
    return 0;
}

/* 0x0027DC00, 0x40 bytes, matching. */
int func_0027DC00(u8 *u, u8 *c)
{
    if (func_0027D6B0(u, c[0]) != 0)
        c[1]++;
    return 1;
}

/* 0x0027DC40, 0x48 bytes, matching. Stage units of object 0x6E get flag 0x40. */
void func_0027DC40(u8 *u)
{
    if ((u8)func_001FF100(*(u16 *)(u + 0x54), 10) == 'n')
        u[0x69] |= 0x40;
}

/* 0x0027DC90, 0x14C bytes, matching. The same for the stage units in map cell `c` (once each). */
void func_0027DC90(u8 *c)
{
    int x1;
    int y1;
    u32 *p;
    int x;
    int y;
    int x0;

    x0 = c[0] * 10 + 2;
    x1 = x0 + 6;
    y = c[1] * 10 + 2;
    y1 = y + 6;
    func_001185B0(g_700001E0, 0x50);
    for (; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            for (p = (u32 *)PS2_PTR(func_001945E0(0, x, y)); p != 0; p = (u32 *)PS2_PTR(p[1])) {
                u32 n = *p;
                u8 *q = &g_700001E0[n >> 3];
                u8 m = 1 << (n & 7);

                if ((m & *q) == 0) {
                    *q |= m;
                    func_0027DC40(UNITS + *p * 0x70);
                }
            }
        }
    }
}

/* 0x0027DDE0, 0x68 bytes, matching. The same for all stage units. */
void func_0027DDE0(void)
{
    u32 k = 0;
    u32 n = func_00196A10();

    for (; k < n; k++)
        func_0027DC40(UNITS + k * 0x70);
}

/* 0x0027DEA0, 0xF0 bytes, matching. The gate objects' state `v` (0: both kinds, 1: the map, 2: the stage
 * units of object 2). */
void func_0027DEA0(int k, int v)
{
    switch (k) {
    case 0:
    case 1:
        func_00190060(v);
    }
    switch (k) {
    case 0:
    case 2: {
        u32 n = func_00196A10(), j;

        for (j = 0; j < n; j++) {
            u8 *u = UNITS + j * 0x70;

            if ((u8)func_001FF100(*(u16 *)(u + 0x54), 10) == 2)
                func_0027D6B0(u, g_00440418[v & 0xFF]);
        }
    }
    }
}

/* 0x0027AE70, 0x7C bytes, matching. A healer soldier goes to its commander. */
void func_0027AE70(u8 *s)
{
    int k;

    switch (*(u32 *)(s + 0xB8) & 0x20) {
    case 0:
        k = 1;
        break;
    default:
        k = 0;
    }
    GO_TO(func_001F1360(s, 1), s, g_00693970 + k * 0xC0 + 0x100C0);
}

/* 0x0027AEF0, 0x34 bytes, matching. Soldier `s` takes order `k`. */
void func_0027AEF0(u8 *s, int k)
{
    order2(s);
    func_00271A10(PS2_ADDR(s), k);
}

/* 0x0027AF30, 0x114 bytes, matching. A healer's choice (orders 0x1B-0x1D or going to its commander). */
void func_0027AF30(u8 *s, u8 *t)
{
    u32 c;
    if (c = t[0], c > RANDOM() % 100)
        func_0027AEF0(s, 0x1C);
    else if (c = t[1], c > RANDOM() % 100)
        func_0027AEF0(s, 0x1D);
    else if (c = t[2], c > RANDOM() % 100)
        func_0027AE70(s);
    else if (c = t[3], c > RANDOM() % 100)
        func_0027AEF0(s, 0x1B);
    else
        func_0027AE70(s);
}

/* 0x0027B050, 0x158 bytes, matching. Now and then a hurt soldier drops a healing item (0xC) for itself. */
int func_0027B050(u8 *s, u8 *t)
{
    float life, most;
    u32 c;

    if ((u8)(*(u16 *)(s + 0xA4) > 0))
        return 0;
    life = (float)*(short *)(s + 0x82);
    most = (float)*(short *)(s + 0x80);
    if (!(life * 2.0f <= most))
        return 0;
    life = (50.0f - life / most * 100.0f) * 0.01f + 1.0f;
    c = (int)(life * (float)t[9]);
    if (RANDOM() % 100 >= c)
        return 0;
    func_0024D380(0xC, PS2_ADDR(PS2_LOADP(u8 *, (s + 0x14))));
    func_00206080(s);
    return 1;
}

/* 0x0027B1B0, 0x118 bytes, matching. The healer's attack choice. */
void func_0027B1B0(u8 *s)
{
    u8 *t = func_001F14E0(s);
    u32 c;

    if (func_0027B050(s, t) != 0)
        return;
    if (c = t[0], RANDOM() % 100 < c)
        func_002B0180(s, 0);
    else if (c = t[3], RANDOM() % 100 < c)
        func_0027AF30(s, t);
    else if (c = t[1], RANDOM() % 100 < c)
        func_002B0180(s, 1);
    else
        func_00206080(s);
}

/* 0x0027B2D0, 0x74 bytes, matching. */
void func_0027B2D0(u8 *s)
{
    switch (s[0x7C]) {
    case 0:
        func_0027B1B0(s);
        break;
    case 1:
        func_002396B0(PS2_ADDR(s), 1);
        break;
    case 2:
    case 3:
        func_00239780(s, 1);
        break;
    }
}

/* The soldiers' basic orders (0x00204BB0-0x002054B8): soldiers here are battle officer records
 * (0xC0 bytes at 0x006A3A30) of foot soldiers; +0x04 the next in the group, +0x10 the unit,
 * +0x68 its officer table entry. */

#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;                   /* the officer table (0x2C bytes each) */
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];  /* (reached with lui) */
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern u8 g_00669D60[];

/* 0x00204BB0, 0x40 bytes, matching. Soldier `s` turns towards its target point (+0x20), on the ground
 * plane (a VU0 vector subtraction in the original). */
void func_00204BB0(u8 *s)
{
    float d[4];

    v4_sub(d, s + 0x20, PS2_LOADP(u8 *, (s + 0x14)) + 0x40);
    d[1] = 0.0f;
    func_001505B0(PS2_LOADP(u8 *, (s + 0x14)), d);
}

/* 0x00204C50, 0x40 bytes, matching. The same, turning away from it. */
void func_00204C50(u8 *s)
{
    float d[4];

    v4_sub(d, PS2_LOADP(u8 *, (s + 0x14)) + 0x40, s + 0x20);
    d[1] = 0.0f;
    func_001505B0(PS2_LOADP(u8 *, (s + 0x14)), d);
}

/* 0x00204C90, 0x1C bytes, matching. */
void func_00204C90(u8 *s, void *pos, u32 f)
{
    func_00150290(PS2_LOADP(u8 *, (s + 0x14)), pos, f);
}

/* 0x00204CB0, 0x1C bytes, matching. */
void func_00204CB0(u8 *s, const float *dir)
{
    func_001505B0(PS2_LOADP(u8 *, (s + 0x14)), dir);
}

/* 0x00204CD0, 0x28 bytes, matching. Soldier `s`'s attack flags. */
void func_00204CD0(u8 *s, u32 f)
{
    func_00150910(PS2_LOADP(u8 *, (s + 0x14)), f & 0x3FFF8000);
}

/* 0x00204D00, 0x20 bytes, matching. Its charge. */
void func_00204D00(u8 *s, int f)
{
    func_001508F0(PS2_LOADP(u8 *, (s + 0x14)), f & 0x7FFF);
}

/* 0x00204D20, 0x90 bytes, matching. Stops soldier `s`'s marching sounds. */
void func_00204D20(u8 *s)
{
    if ((*(u32 *)(s + 0xBC) & 0x40000000) != 0) {
        int k = (s - g_006A3A30[0]) / 0xC0;

        func_002A6770(k, 0x717);
        func_002A6770(k, 0x719);
        *(u32 *)(s + 0xBC) &= ~0x40000000;
    }
}

/* 0x00204DB0, 0xF0 bytes, matching. Starts them (for the drum and horn soldiers, kinds 0x239-0x23B). */
void func_00204DB0(u8 *s, int alt)
{
    int k, o;

    if ((*(u32 *)(s + 0xBC) & 0x40000000) != 0)
        return;
    k = (s - g_006A3A30[0]) / 0xC0;
    o = (PS2_LOADP(u8 *, (s + 0x68)) - g_005BA6A0) / 0x2C;
    switch (o) {
    case 0x239:
        func_002A6D20(k, alt != 0 ? 0x719 : 0x717);
        break;
    case 0x23A:
    case 0x23B:
        func_002A6D20(k, 0x717);
        break;
    }
    *(u32 *)(s + 0xBC) |= 0x40000000;
}

/* 0x00204EA0, 0xC8 bytes, matching. Soldier `s`'s whole group stops and forgets its target. */
void func_00204EA0(u8 *s)
{
    u8 *a;

    if ((*(u32 *)(s + 0xB8) & 0x180) == 0)
        s = g_00693970 + *(int *)(PS2_LOADP(u8 *, (s + 0x10)) + 0x14) * 0xC0 + 0x100C0;
    while (s != 0) {
        *(u32 *)(s + 0xB8) &= 0xFFFF9FFF;
        *(u32 *)(s + 0xBC) &= 0xFFDEFFFF;
        func_00206080(s);
        a = PS2_LOADP(u8 *, (s + 0x14));
        stop_target(a);
        s = PS2_LOADP(u8 *, (s + 4));
    }
}

/* 0x002051A0, 0x4C bytes, matching. Soldier `s`'s formation slot (0x17 for none). */
u32 func_002051A0(u8 *s)
{
    if ((*(u32 *)(s + 0xB8) & 0x80) == 0 || (*(u32 *)(g_00669D60 + 0x200) & 0x4000000) != 0)
        return 0x17;
    return func_001F0520(PS2_LOADP(u8 *, (s + 0x10)));
}

/* 0x002051F0, 0x16C bytes, matching. Soldier `s`'s guard chance (`hit`: when struck), less when hurt for
 * kind 0x10, a third for kinds below 8. */
int func_002051F0(u8 *s, int hit)
{
    u32 kind = (PS2_LOADP(u8 *, (s + 0x68)))[0x1C];
    int c;

    if (kind == 2) {
        int m = 2;

        if (hit != 0)
            m = 3;
        c = m * (s[0x7B] + 2);
    } else {
        u8 *t = func_001F14E0(s);

        if (hit != 0)
            c = t[0xC];
        else
            c = t[0xB];
        if (kind == 0x10) {
            float life = (float)*(short *)(s + 0x82), most = (float)*(short *)(s + 0x80);

            if (life < most * 0.5f) {
                c -= (int)((float)c * ((50.0f - life / most * 100.0f) / 100.0f));
                c = c > 0 ? c : 0;
            }
        }
    }
    hit = (int)(c * func_003E6D90()) / 100;
    if (kind < 8)
        hit /= 3;
    return hit;
}

/* 0x00205360, 0x120 bytes, matching. Whether a hit of kind `k` (power `p`) on soldier `t` knocks it down
 * (`*down` set). */
static int func_00205360(int a, int k, int p, u8 *o, u8 *t, int *down)
{
    u32 n;
    int lim;

    if ((*(u32 *)(t + 0xB8) & 0x846C) != 0)
        return 0;
    if ((*(u32 *)(t + 0xB8) & 0x80) != 0 && (*(u32 *)(PS2_LOADP(u8 *, (t + 0x10)) + 0x80) & 0x800) != 0)
        return 0;
    if (a == 2)
        return 1;
    if (k == 5 && p > 0) {
        short *v;

        n = g_00669D60[0x21] + 4;
        v = (short *)(o + 0x80);
        lim = v[0] / 4;
#ifdef SW2E_PC
        lim = lim < 0x32 ? lim : 0x32;
#else
        lim = (int)(lim < 0x32 ? (void *)lim : (void *)0x32);
#endif
        if (!(v[1] < lim))
            n *= 2;
        n = n != 0 ? RANDOM() % n : 0;
        if (!((u32)(p - 1) < n)) {
            *down = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x00205480, 0x38 bytes, matching. Whether soldier `s` is in a formation that holds. */
static int func_00205480(u8 *s)
{
    if ((*(u32 *)(s + 0xB8) & 0x80) != 0 && (*(u32 *)(PS2_LOADP(u8 *, (s + 0x10)) + 0x84) & 0x800) != 0)
        return 1;
    return 0;
}

/* f_max that keeps its first operand in a register of its own. */
#ifndef SW2E_PC
static inline float f_max_first(float a, float b)
{
    register float p = a, q = b, r;

    asm {
        max.s r, p, q
    }
    return r;
}

static inline float f_min_first(float a, float b)
{
    register float p = a, q = b, r;

    asm {
        min.s r, p, q
    }
    return r;
}
#else
#define f_max_first(a, b) f_max(a, b)
#define f_min_first(a, b) f_min(a, b)
#endif

/* A battle officer or soldier, its record and its unit: the fields used here (PS2 addresses). */
typedef struct { signed char f0 : 1, f1 : 1, f2 : 6; } FightBits;
typedef struct {
    short max, life, shown;     /* +0, +2, +4 */
    short musou_max, musou;     /* +6, +8 */
    short attack, defence;      /* +0xA, +0xC */
    short range;                /* +0xE */
} FightStats;
typedef struct {
    u8 unknown_0[0xC];
    ps2ptr horse;               /* +0xC */
    ps2ptr rec, unit;           /* +0x10, +0x14 */
    u8 unknown_18[0x50];
    ps2ptr def;                 /* +0x68 */
    u8 unknown_6C[0x14];
    FightStats stats;           /* +0x80 */
    u8 unknown_90[0xC];
    float defence_rate;         /* +0x9C */
    u8 unknown_A0[6];
    u8 skill_A6;                /* +0xA6 */
    u8 unknown_A7[3];
    u8 skill_AA;                /* +0xAA */
    u8 unknown_AB[5];
    u8 skill_B0;                /* +0xB0 */
    u8 unknown_B1[7];
    u32 flags, state;           /* +0xB8, +0xBC */
} Fighter;
typedef struct {
    u8 unknown_0[0x79];
    u8 side;                    /* +0x79 */
    u8 unknown_7A[6];
    u32 flags;                  /* +0x80 */
} FightRecord;
typedef struct {
    u8 unknown_0[0x168];
    float time_168;             /* +0x168 */
    u8 unknown_16C[6];
    u16 time_172;               /* +0x172 */
    u16 unknown_174, time_176;  /* +0x176 */
    u8 unknown_178[0x13];
    u8 stage_18B;               /* +0x18B */
    u8 unknown_18C[0x10];
    FightBits bits_19C, bits_19D, bits_19E;     /* +0x19C-+0x19E */
    u8 unknown_19F[0x71];
    ps2ptr action;              /* +0x210 */
} FighterUnit;
#define LIFE(f) ((short *)((u8 *)(f) + 0x80))         /* its life: most, now, shown */
#define RECORD(f) ((FightRecord *)PS2_PTR((f)->rec))

extern u32 g_00669F60[];              /* 0x00669F60 */
extern float g_00669F8C[];            /* 0x00669F8C */
extern u8 g_00669D81[];               /* 0x00669D81 */
extern float g_006AA5DC[];            /* 0x006AA5DC */

static inline int has_horse(Fighter *f)
{
    return f->horse ? 1 : 0;
}

/* Whether the life is under a quarter (at most 50) / under half (at most 100). */
static inline u8 life_weak(short *v)
{
    return v[1] < (v[0] / 4 < 50 ? v[0] / 4 : 50);
}

static inline u8 life_low(short *v)
{
    return v[1] < (v[0] / 2 < 100 ? v[0] / 2 : 100);
}

typedef enum { PLAYER_1, PLAYER_2 } FightPlayer;

static inline int musou_on(FighterUnit *u)
{
    if (u->time_168 > 0.0001f)
        return u->stage_18B >= 1;
    return 0;
}

extern int g_0045D2A8;
/* 0x002054C0, 0xBBC bytes, matching. The damage of hit `hit` (its power at +4) of attacker `a` (0 for none)
 * on `b`: 0 when it cannot be hurt; `kind` 5 the hit's own power, 0-2 a blow (from horseback with
 * the horse's strength), 3 a ride over, 4 a guarded one; then the players' kill count, the
 * difficulty, both units' states, the element (`fx` 4 / 5 of level `level`), the tactics cards and
 * the soldiers' factors, 1-32767. `how` 2 always fells; `*(int *)down` tells a felling hit, which takes the
 * whole life. */
int func_002054C0(Fighter *a, Fighter *b, u8 *hit, int kind, int how, int fx, int level,
                  int down)
{
    FighterUnit *ub, *ua;
    float d;
    u32 pa, pb;

    if (g_00669F60[0] & 0x14280000)
        return 0;
    if (b->state & 0x4000000)
        return 0;
    if (g_0045D2A8 != 0 && (b->flags & 0x80000))
        return 0;
    if (kind == 5) {
        if (func_00205480((u8 *)b) != 0)
            return 0;
        d = f_max_first(hit[4] * g_00669F8C[0], 1.0f);
    } else {
        if (a == 0)
            return 0;
        if ((a->flags & 0xC) == 0 && func_00205480((u8 *)b) != 0)
            return 0;
        if (func_00205360(how, fx, level, (u8 *)a, (u8 *)b, (int *)PS2_PTR(down)) != 0) {
            d = b->stats.max;
        } else {
            switch (kind) {
            case 0:
            case 2:
            case 1:
                d = hit[4] * func_003AFE50((u8 *)a);
                d /= func_003AFF70((u8 *)b);
                if (has_horse(a))
                    d *= 0.0025f * (200 + a->stats.range);
                if (has_horse(b))
                    d /= 0.0025f * (200 + b->stats.range);
                break;
            case 3:
                if (has_horse(a)) {
                    d = 250.0f * (5.0f + func_003AFE50((u8 *)PS2_PTR(a->horse)));
                    d /= func_003AFF70((u8 *)b);
                    d *= 0.0025f * (200.0f + (1.0f + 0.5f * a->skill_A6) * a->stats.range);
                } else {
                    d = 250.0f * (5.0f + func_003AFE50((u8 *)a));
                    d /= func_003AFF70((u8 *)b);
                }
                break;
            case 4:
                d = 5.0f * (200.0f + a->stats.defence * a->defence_rate) / (b->stats.defence * b->defence_rate);
                break;
            default:
                d = 0.0f;
                break;
            }
            if (a->flags & 0xC) {
                int p = (a->flags & 4) ? PLAYER_1 : PLAYER_2;
                int n = *(int *)(g_00669D60 + p * 0x48 + 0x90);

                if (n >= 20) {
                    n = n < 300 ? n : 300;
                    d *= 1.0f + 0.00055555557f * (n * a->skill_AA);
                }
                if (g_00669D81[0] == 0)
                    d *= 2.0f;
                if (g_00669D81[0] == 1)
                    d *= 1.25f;
            }
            if (b->flags & 0xC) {
                if (life_weak(LIFE(b)))
                    d *= 0.5f;
                else if (life_low(LIFE(b)))
                    d *= 0.75f;
                d *= g_006AA5DC[0];
                if (g_00669D81[0] == 0)
                    d *= 0.5f;
                if (g_00669D81[0] == 1)
                    d *= 0.8f;
            }
            ua = (FighterUnit *)PS2_PTR(a->unit);
            ub = (FighterUnit *)PS2_PTR(b->unit);
            if (how == 1)
                d *= 1.5f;
            if (how == 2)
                d *= 1.5f;
            if (ua->time_176 > 0)
                d *= 1.5f;
            if (ub->time_176 > 0)
                d *= 1.5f;
            if (ua->bits_19E.f0)
                d *= 1.2f;
            if (ub->bits_19E.f0)
                d *= 1.2f;
            if (((u32 *)PS2_PTR(ub->action))[6] & 0x20)
                d *= 0.5f;
            if (ua->bits_19C.f1 && a->skill_B0 > 0)
                d *= 1.2f;
            if (ua->time_168 > 0.0001f) {
                if (musou_on(ua))
                    d *= 1.1f;
                if (func_00273A20((u8 *)ua) != 0)
                    d *= 1.2f;
            }
            if (func_003E2DC0(PS2_ADDR(ua)) != 0)
                d *= func_003E2F10(PS2_ADDR(ua));
            if (((FighterUnit *)PS2_PTR(b->unit))->time_172 > 0)
                d += 1.0f + 0.06666667f * level;
            switch (fx) {
            case 4:
                d += 2.0f * level;
                break;
            case 5:
                if (level > 0) {
                    float x = (float)b->stats.life / (g_00669D81[0] + 6);

                    if ((b->flags & 0x80) && ((u8 *)PS2_PTR(b->rec))[0x7C] < 3)
                        x *= 0.5f;
                    d += f_max_first(x, 1.0f);
                }
                break;
            }
            pa = func_003B0430((u8 *)a);
            pb = func_003B0430((u8 *)b);
            if (pa < 2) {
                if (func_003F7780(pa, 1) != 0)
                    d *= 1.5f;
                if (func_003F7780(pa, 2) != 0)
                    d *= 2.0f;
                if (func_003F7780(pa, 3) != 0)
                    d *= 2.5f;
                if (func_003F7780(pa, 9) != 0)
                    d *= 1.5f;
            }
            if (pb < 2) {
                if (func_003F7780(pb, 4) != 0)
                    d *= 0.75f;
                if (func_003F7780(pb, 5) != 0)
                    d *= 0.6666667f;
                if (func_003F7780(pb, 6) != 0)
                    d *= 0.5f;
                if (func_003F7780(pb, 9) != 0)
                    d *= 0.75f;
            }
            d = f_max_first(d, 1.0f);
            if ((a->flags & 0xC) == 0 && (b->flags & 0x6C) == 0) {
                if (b->flags & 0x200) {
                    if ((a->flags & 0x200) == 0)
                        d = f_max_first(0.5f * d, 1.0f);
                    if ((RECORD(b)->flags & 0x200) && RECORD(b)->side != 0) {
                        if (b->stats.life * 3 < b->stats.max)
                            d = 0.0f;
                        else
                            d = b->stats.life - 1 < (int)d ? b->stats.life - 1 : (int)d;
                    }
                } else if (a->flags & 0x200) {
                    if (RECORD(a)->flags & 0x200)
                        d *= 4.0f;
                    else if ((u32)(((u8 *)PS2_PTR(a->def) - g_005BA6A0) / 0x2C) < 0x28)
                        d *= 4.0f;
                    else
                        d *= 3.0f;
                } else {
                    d *= 2.0f;
                }
            }
            d = f_min_first(d, 32767.0f);
        }
    }
    return (short)d;
}

/* The soldiers' running orders (0x002018B0-0x00201F7C). */

int func_00271E70(u8 *s);
void func_00237B70(u8 *s);
void func_00201990(u8 *s);

/* A 16-byte copy (the original's vector copy). */
static inline void copy_qword(void *d, void *s)
{
    typedef struct { __int128 q; } Q;

    *(Q *)d = *(Q *)s;
}

/* 0x002018B0, 0x60 bytes, matching. Order 0x10000 (wait): ends with its timer. */
void func_002018B0(u8 *s)
{
    if (*(u16 *)(s + 0x78) > 0) {
        func_00204C50(s);
    } else {
        *(u32 *)(s + 0xBC) &= ~0x10000;
        stop_target(PS2_LOADP(u8 *, (s + 0x14)));
    }
}

/* 0x00201910, 0x78 bytes, matching. Order 0x4000 (follow): ends with its timer or its target. */
void func_00201910(u8 *s)
{
    u8 *a = PS2_LOADP(u8 *, (s + 0x14));

    if (*(u16 *)(s + 0x78) == 0 || func_00271E70(s) == 0) {
        *(u32 *)(s + 0xBC) &= ~0x4000;
        *(u32 *)(s + 0x6C) = 0;
        *(int *)(s + 0x74) = -1;
        stop_target(a);
    }
}

/* Whether time counter `t` (+6 the count, +8 its end) has run out. */
typedef struct { short pad0[3], end, now; } Timer;
static inline u8 time_left(Timer *t)
{
    short end = t->end;

    return t->now < end;
}

/* 0x00201780, 0x124 bytes, matching. Order 0x20000 (rest): a healing item at its end; called off when
 * struck. */
void func_00201780(u8 *s)
{
    u8 *a = PS2_LOADP(u8 *, (s + 0x14));
    Timer *t;

    if ((*(u32 *)(PS2_LOADP(u8 *, (a + 0x210)) + 0x18) & 0x800) != 0) {
        *(u32 *)(s + 0xBC) &= ~0x20000;
        func_00253690(0xB, a);
        stop_target(a);
        *(u32 *)(s + 0xBC) &= 0xFFF8003F;
        s[0x7D] = 0;
    } else {
        t = (Timer *)(s + 0x80);
        if (*(u16 *)(s + 0x78) > 0 && time_left(t))
            return;
        *(u32 *)(s + 0xBC) &= ~0x20000;
        func_00253690(0xB, a);
        stop_target(a);
        func_0024D380((RANDOM() & 1) == 0 ? 8 : 9, PS2_ADDR(a));
    }
}

/* 0x00201C30, 0x70 bytes, matching. Order 0x100: keeps pushing. */
void func_00201C30(u8 *s)
{
    func_00204B60(s, 0x20004);
    if (((struct { signed char b0 : 1; signed char b1 : 1; } *)(PS2_LOADP(u8 *, (s + 0x14)) + 0x19C))->b1 == 0) {
        *(u32 *)(s + 0xBC) &= ~0x100;
        stop_target(PS2_LOADP(u8 *, (s + 0x14)));
    }
}

/* 0x00201CA0, 0x88 bytes, matching. Order 0x80: at its end (when the actor holds) fills its gauge and
 * pushes. */
void func_00201CA0(u8 *s)
{
    if (*(u16 *)(s + 0x78) > 0)
        return;
    if ((*(u32 *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (s + 0x14)) + 0x210)) + 0x18) & 0x400000) != 0) {
        *(u32 *)(s + 0xBC) &= ~0x80;
        *(short *)(s + 0x88) = *(short *)(s + 0x86);
        func_00204B60(s, 0x20004);
        *(u32 *)(s + 0xBC) |= 0x100;
    } else {
        *(u32 *)(s + 0xBC) &= ~0x80;
    }
}

/* 0x00201D30, 0xF4 bytes, matching. Order 0x40 (charge up): turns into order 0x80 at its end; called off
 * when struck. */
void func_00201D30(u8 *s)
{
    u8 *a = PS2_LOADP(u8 *, (s + 0x14));
    Timer *t;

    if ((*(u32 *)(PS2_LOADP(u8 *, (a + 0x210)) + 0x18) & 0x800) != 0) {
        *(u32 *)(s + 0xBC) &= ~0x40;
        func_00253690(0xB, a);
        stop_target(a);
        *(u32 *)(s + 0xBC) &= 0xFFF8003F;
        s[0x7D] = 0;
    } else {
        t = (Timer *)(s + 0x80);
        if (*(u16 *)(s + 0x78) > 0 && time_left(t))
            return;
        *(u32 *)(s + 0xBC) &= ~0x40;
        func_00253690(0xB, a);
        stop_target(a);
        *(u32 *)(s + 0xBC) |= 0x80;
        *(u16 *)(s + 0x78) = 1;
    }
}

/* 0x00201E30, 0x150 bytes, matching. Steps soldier `s`'s running order (or waits without a target). */
void func_00201E30(u8 *s)
{
    u32 f = *(u32 *)(s + 0xBC);

    if ((f & 0x7FFC0) != 0) {
        if ((f & 0x200) != 0) {
            func_00201990(s);
        } else if ((f & 0x4000) != 0) {
            func_00201910(s);
        } else if ((f & 0x10000) != 0) {
            func_002018B0(s);
        } else if ((f & 0x40) != 0) {
            func_00201D30(s);
        } else if ((f & 0x80) != 0) {
            func_00201CA0(s);
        } else if ((f & 0x100) != 0) {
            func_00201C30(s);
        } else if ((f & 0x8000) != 0) {
            func_00237B70(s);
        } else if ((f & 0x20000) != 0) {
            func_00201780(s);
        } else if ((f & 0x40000) != 0) {
            func_002015A0(s);
        }
        return;
    }
    if (*(int *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (s + 0x14)) + 0x210)) + 0x14) == 0)
        func_00206080(s);
}

/* More soldier steps (0x00202B00-0x00203FFC). */

int func_00202C50(u8 *s);
int func_002027F0(u8 *s);
void func_00201F80(u8 *s);
void func_00202F60(u8 *s);
void func_00203C70(u8 *s);
void func_00237200(u8 *s); void func_002E1820(u8 *s);
void func_00237550(u8 *s); void func_0023A0C0(u8 *s); void func_00239E60(u8 *s);
void func_00237410(u8 *s);
void func_002AFB80(u8 *s);
void func_002B31A0(u8 *s); void func_002B27F0(u8 *s);

/* 0x00202B00, 0x14C bytes, matching. Whether soldier `s` counters its attacker (by the difficulty). */
int func_00202B00(u8 *s)
{
    u32 c;
    u8 *a = PS2_LOADP(u8 *, (s + 0x14)), *o;
    u8 *st = PS2_LOADP(u8 *, (a + 0x210)), *st2 = PS2_LOADP(u8 *, (a + 0x214));

    if (!(*(float *)(a + 0x23C) < 2.0f) || (st != 0 && (*(u32 *)(st + 0x18) & 0x10) != 0)
        || (st2 != 0 && (*(u32 *)(st2 + 0x18) & 0x10) == 0))
        return 0;
    if ((*(u32 *)(s + 0xBC) & 0x80000) == 0)
        return 0;
    o = PS2_LOADP(u8 *, (s + 8));
    if (o == 0 || (*(u32 *)(o + 0xB8) & 0xC) == 0)
        return 0;
    if ((PS2_LOADP(u8 *, (s + 0x10)))[0x79] == (PS2_LOADP(u8 *, (o + 0x10)))[0x79])
        return 0;
    if ((*(u32 *)(st + 0x18) & 4) == 0)
        return 0;
    if (c = (*(volatile u8 *)(g_00669D60 + 0x21) + 1) * 0x14, RANDOM() % 100 >= c)

        return 0;
    func_00201F80(s);
    return 1;
}

/* 0x00202EB0, 0x8C bytes, matching. Soldier `s`'s reactions in turn; whether one took it. */
int func_00202EB0(u8 *s)
{
    if (func_00202C50(s) != 0)
        return 1;
    if ((*(u32 *)(g_00669D60 + 0x200) & 8) == 0 || (*(u32 *)(s + 0xB8) & 0x10) != 0) {
        if (func_00202B00(s) != 0)
            return 1;
        if (func_002027F0(s) != 0)
            return 1;
    }
    return 0;
}

/* 0x00202F40, 0x20 bytes, matching. */
int func_00202F40(u8 *s)
{
    return func_00202C50(s) != 0;
}

/* 0x002034F0, 0x10C bytes, matching. Order 4 (keep running) while the actor runs; a new run length of
 * 80-175 frames over the soldier's rank each time it ends. */
void func_002034F0(u8 *s)
{
    if ((*(u32 *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (s + 0x14)) + 0x210)) + 0x18) & 0x200000) == 0) {
        *(u32 *)(s + 0xBC) &= 0xFFF8003F;   /* (order2, its order 2 overwritten) */
        s[0x7D] = 0;
    } else if (*(u16 *)(s + 0x78) <= 0) {
        u16 n;
        int d;

        d = s[0x7B];
        n = (int)((RANDOM() % 0x14) * 5 + 0x50) / (d + 1);
        if (n == 0) {
            *(short *)(s + 0x78) = 0;
        } else {
            n = n * 0x32 / 0x3C;
            *(short *)(s + 0x78) = n <= 0 ? 1 : n;
        }
        func_00204D00(s, 0x783F);
    }
}

/* 0x00203600, 0x5C bytes, matching. Order 3 (keep walking) while the actor walks. */
void func_00203600(u8 *s)
{
    if ((*(u32 *)(PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (s + 0x14)) + 0x210)) + 0x18) & 0x40) == 0) {
        *(u32 *)(s + 0xBC) &= 0xFFF8003F;   /* (order2, its order 2 overwritten) */
        s[0x7D] = 0;
    } else if (*(u16 *)(s + 0x78) <= 0) {
        func_00204D00(s, 0x783F);
    }
}

/* 0x00203660, 0x88 bytes, matching. Steps soldier `s`'s order 3-6. */
void func_00203660(u8 *s)
{
    switch (s[0x7D]) {
    case 3:
        func_00203600(s);
        break;
    case 4:
        func_002034F0(s);
        break;
    case 5:
        func_002032F0(s);
        break;
    case 6:
        func_00202F60(s);
        break;
    }
}

/* 0x002036F0, 0xD8 bytes, matching. Soldier `s`'s timed boosts run out (+0xA4: attack 0x8000000, defence
 * 0x10000000, 0x20000000). */
void func_002036F0(u8 *s)
{
    u8 *b = s + 0x98;          /* the boosts: +0 attack, +4 defence, +0xC time, +0x11 */
    u32 f;
    int on;

    if (*(u16 *)(b + 0xC) > 0)
        (*(u16 *)(b + 0xC))--;
    f = *(u32 *)(s + 0xBC);
    if ((f & 0x8000000) != 0) {
        on = *(u16 *)(b + 0xC) > 0;
        if (!on) {
            *(float *)b = 1.0f;
            *(u32 *)(s + 0xBC) &= 0xF7FFFFFF;
        }
    } else if ((f & 0x10000000) != 0) {
        on = *(u16 *)(b + 0xC) > 0;
        if (!on) {
            *(float *)(b + 4) = 1.0f;
            *(u32 *)(s + 0xBC) &= 0xEFFFFFFF;
        }
    } else if ((f & 0x20000000) != 0) {
        on = *(u16 *)(b + 0xC) > 0;
        if (!on) {
            b[0x11] = 0;
            *(u32 *)(s + 0xBC) &= 0xDFFFFFFF;
        }
    }
}

/* 0x002037D0, 0x15C bytes, matching. Soldier `s`'s choice by its kind. */
void func_002037D0(u8 *s)
{
    switch ((PS2_LOADP(u8 *, (s + 0x68)))[0x1C]) {
    case 0: func_002398A0(s); break;
    case 1: func_00237200(s); break;
    case 2: func_002E1820(s); break;
    case 3: func_00237550(s); break;
    case 4: func_0023A0C0(s); break;
    case 5: func_00239E60(s); break;
    case 6: func_00238570(s); break;
    case 7: func_00237410(s); break;
    case 8: func_002B0980(s); break;
    case 9: func_002B1350(s); break;
    case 10: func_002AFB80(s); break;
    case 0xB: func_002B0E40(s); break;
    case 0xC: func_0027D2C0(s); break;
    case 0xD: func_0027B2D0(s); break;
    case 0xE: func_0027B970(s); break;
    case 0xF: func_0027BAF0(s); break;
    case 0x10: func_0027CCF0(s); break;
    case 0x11: func_0027C610(s); break;
    }
}

/* 0x00203930, 0xBC bytes, matching. The special soldiers' step by their officer's kind bits. */
void func_00203930(u8 *s)
{
    u32 f = *(u32 *)(PS2_LOADP(u8 *, (s + 0x68)) + 0x28);

    if ((f & 4) != 0)
        func_002B3820(s);
    else if ((f & 8) != 0)
        func_002B3C30(s);
    else if ((f & 0x10) != 0)
        func_002B18D0(s);
    else if ((f & 0x20) != 0)
        func_002B1F90(s);
    else if ((f & 0x40) != 0)
        func_002B27F0(s);
    else if ((f & 0x80) != 0)
        func_002B31A0(s);
}

/* 0x00203F90, 0x70 bytes, matching. */
void func_00203F90(u8 *s)
{
    u32 f = *(u32 *)(g_00669D60 + 0x200);

    if ((f & 0x10) != 0)
        func_00203C70(s);
    else if ((f & 8) != 0 && (f & 0x4000000) != 0)
        stop_target(PS2_LOADP(u8 *, (s + 0x14)));
}

/* Target distances (0x00206480-0x00206DE8). */

/* 0x00206480, 0x108 bytes, matching. Soldier `s`'s stance toward its target by distance (3 when the target
 * is a friend; `far` doubles the distance). */
void func_00206480(u8 *s, u8 *t, int far)
{
    u8 *o = PS2_LOADP(u8 *, (s + 8)), side;
    float d, lim[4];
    u8 has;
    u32 k;

    has = o != 0;
    if (has) {
    side = PS2_LOADP(u8 *, (o + 0x10))[0x79];
    if (PS2_LOADP(u8 *, (s + 0x10))[0x79] == side) {
        s[0x7C] = 3;
        return;
    }
#ifdef SW2E_PC
    if (PS2_LOADP(u8 *, (s + 0x14)) == 0 || PS2_LOADP(u8 *, (o + 0x14)) == 0)
        d = 1.0e30f;                     /* (no unit: the original reads PS2 low memory) */
    else
#endif
    d = v_dist2(PS2_LOADP(u8 *, (s + 0x14)) + 0x40, PS2_LOADP(u8 *, (o + 0x14)) + 0x40);
    if (far != 0)
        d *= 2.0f;
    func_001F1470(s, PS2_ADDR(t), *(u32 *)(o + 0xB8) & 0x8000, lim);
    for (k = 0; k < 3; k++) {
        if (d < lim[k])
            break;
    }
    s[0x7C] = k;
    }
}

/* 0x00206B80, 0xE4 bytes, matching. Whether soldier `s`'s target is a live one it can reach (its group
 * active and not in state 3, the target not in the way of kind 2). */
int func_00206B80(u8 *s)
{
    u8 *o = PS2_LOADP(u8 *, (s + 8)), *g;
    u32 f;
    int ok;

    if ((o ? 1 : 0) == 0)
        return 0;
    f = *(u32 *)(o + 0xB8);
    if ((f & 1) == 0)
        return 0;
    if ((f & 2) != 0)
        return 0;
    g = PS2_LOADP(u8 *, (PS2_LOADP(u8 *, (s + 0x10)) + 0x18));
    if ((g ? 1 : 0) == 0)
        return 0;
    f = *(u32 *)(g + 0x80);
    ok = 0;
    if ((f & 1) != 0) {
        if ((!((f & 0x8C40002) ? 1 : 0)) != 0)
            ok = 1;
    }
    if (ok == 0)
        return 0;
    if (g[0x7A] == 3)
        return 0;
    return (func_00190610(PS2_LOADP(u8 *, (o + 0x14)) + 0x40, 2) != 0) ^ 1;
}

static inline float squared(float x)
{
    x *= x;
    return x;
}

static inline u8 leads_of(u8 *s)
{
    return *(int *)(s + 0xC) != 0;
}

/* 0x00206C70, 0x178 bytes, matching. Whether soldier `s`'s target is within its reach (by its kind and
 * order). */
int func_00206C70(u8 *s)
{
    u32 f;
    float r;

    if ((*(u32 *)(g_00669D60 + 0x200) & 8) != 0) {
        r = 22500.0f;
    } else {
        f = *(u32 *)(s + 0xB8);

        if ((f & 0x60) != 0)
        {
            if ((*(u32 *)(s + 0xBC) & 0x2000000) != 0)
                r = func_001F1360(s, 0);
            else
                r = 90000.0f;
        }
        else if ((f & 0x400) != 0)
            r = squared((*(u32 *)(s + 0xBC) & 0x1000000) != 0 ? 800.0f : 400.0f);
        else if (leads_of(s))
            r = squared(600.0f);
        else
            r = (f & 0x8000) != 0 ? 10000.0f : 90000.0f;
    }
    return v_distxz2(PS2_LOADP(u8 *, (s + 0x14)) + 0x40, s + 0x20) < r;
}

/* 0x0027D960, 0x294 bytes, matching. Calls `fn(unit, ctx)` for each stage unit (once each, bits at
 * 0x700001E0) on the ground cells of layer `layer` along the border between province cells `a`
 * and `b` (cells of 10 x 10 ground cells), when the unit's map object is in the set at
 * g_0045D55C and, for kinds with flag 2, faces that border (quarters 0/2 across x, 1/3 across z).
 * 0 as soon as fn says 0, else 1. */
int func_0027D960(int layer, u8 *a, u8 *b, int (*fn)(u8 *u, u8 *ctx), u8 *ctx)
{
    int z1;
    int z;
    u32 *n;
    int x1;
    int x0;
    int x;
    u8 *u;
    u8 quarters;
    u32 k;
    u8 *bits;
    u32 bit;
    int c;

    if (a[0] == b[0]) {
        x0 = a[0] * 10 + 1;
        x1 = x0 + 8;
        quarters = 5;
        z = (a[1] + b[1]) * 5 + 3;
        z1 = z + 4;
    } else {
        quarters = 10;
        z = a[1] * 10 + 1;
        x0 = (a[0] + b[0]) * 5 + 3;
        x1 = x0 + 4;
        z1 = z + 8;
    }
    func_001185B0((void *)PS2_PTR(0x700001E0), 0x50);
    for (; z < z1; z++) {
        for (x = x0; x < x1; x++) {
            for (n = (u32 *)PS2_PTR(func_001945E0((int)layer, x, z)); n != 0; n = (u32 *)PS2_PTR(n[1])) {
                k = n[0];
                bits = (u8 *)PS2_PTR(0x700001E0) + (k >> 3);
                bit = (u8)(1 << (k & 7));
                if ((bit & *bits) != 0)
                    continue;
                *bits = *bits | bit;
                u = UNITS + k * 0x70;
                c = (u8)func_001FF100(*(u16 *)(u + 0x54), 10);
                if (!in_class_set(c))
                    continue;
                if ((*(u32 *)(g_0043FE40[((u8 *)PS2_PTR(g_0045D540 + (u8)c * 3))[0]] + 0x10) & 2) != 0
                    && (quarters & 1 << u[0x5B]) == 0)
                    continue;
                if (fn(u, ctx) == 0)
                    return 0;
            }
        }
    }
    return 1;
}

extern const u8 g_00440410[];

/* 0x0027DE50, 0x48 bytes, matching. Whether a stage unit on the border between cells `a` and `b` takes
 * the action of `how` (table 0x00440410) (0x0027DC00 counts them). */
int func_0027DE50(int layer, u8 *a, u8 *b, int how)
{
    u8 ctx[2];

    ctx[1] = 0;
    ctx[0] = g_00440410[how & 0xFF];
    func_0027D960(layer, a, b, func_0027DC00, ctx);
    return ctx[1] != 0;
}
