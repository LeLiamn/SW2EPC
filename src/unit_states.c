/*
 * unit_states.c - battle unit state changes between 0x001CE800 and 0x001CF428: knock-downs,
 * officer states (byte +0x7D of the 0xC0-byte battle officer records at 0x006A3A30, timer at
 * +0x78), duels (partners at +0x0C, the two duelling officers at 0x006AA59C/0x006AA5A0) and their
 * end. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UNIT_STATES_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_006A3A30[][0xC0];            /* battle officers */
extern u8 g_00669D60[];
/* The duelling officers (first, second side). */
#ifdef SW2E_PC
extern ps2ptr g_006AA59C_a;
extern ps2ptr g_006AA5A0_a;
#define g_006AA59C ((u8 *)PS2_PTR(g_006AA59C_a))
#define g_006AA5A0 ((u8 *)PS2_PTR(g_006AA5A0_a))
#define g_006AA59C_SET(v) (g_006AA59C_a = PS2_ADDR(v))
#define g_006AA5A0_SET(v) (g_006AA5A0_a = PS2_ADDR(v))
#else
/* Both slots as one object: the original reloads them after each store. */
extern struct {
    u8 *first, *second;
    u32 more[2];
} g_006AA59C_s;
#define g_006AA59C g_006AA59C_s.first
#define g_006AA5A0 g_006AA59C_s.second
#define g_006AA59C_SET(v) (g_006AA59C = (v))
#define g_006AA5A0_SET(v) (g_006AA5A0 = (v))
#endif
extern short g_0040C790[][2];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
#define GAME_FLAGS (*(u32 *)(g_00669D60 + 0x200))
#define OFF(u) g_006A3A30[*(short *)((u) + 0x178)]
/* The same through the game state object (0x00693970 + 0x100C0), as some functions address it. */
#define OFF_GS(u) (g_00693970 + *(short *)((u) + 0x178) * 0xC0 + 0x100C0)
extern u8 g_00693970[];

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} UsBits8;
#define SBIT(lv, n) (((UsBits8 *)&(lv))->f##n)
#define FL_B8(o) (*(u32 *)((o) + 0xB8))
#define FL_BC(o) (*(u32 *)((o) + 0xBC))
#define LIFE_MAX(o) (*(short *)((o) + 0x80))
#define LIFE(o) (*(short *)((o) + 0x82))
#define LIFE_SHOWN(o) (*(short *)((o) + 0x84))

/* Sets officer `o`'s state `s` (clearing the state bits). */
#define SET_STATE(o, s) do {                                            \
    FL_BC(o) &= 0xFFF8003F;                                             \
    (o)[0x7D] = (s);                                                    \
} while (0)

/* A timer of `v` frames at 60 Hz in 50 Hz frames (at least 1). */
#define SET_TIMER(o, v) do {                                            \
    u32 v_ = (v) & 0xFFFF;                                              \
    if (v_ == 0) {                                                      \
        *(short *)((o) + 0x78) = 0;                                     \
    } else {                                                            \
        u32 t_ = v_ * 0x32 / 0x3C;                                      \
        *(short *)((o) + 0x78) = (t_ & 0xFFFF) == 0 ? 1 : t_;           \
    }                                                                   \
} while (0)

/* The same with signed values (some functions). */
#define SET_TIMER_S(o, v) do {                                          \
    int v_ = (v) & 0xFFFF;                                              \
    if (v_ == 0) {                                                      \
        *(short *)((o) + 0x78) = 0;                                     \
    } else {                                                            \
        int t_ = v_ * 0x32 / 0x3C & 0xFFFF;                             \
        if (t_ <= 0)                                                    \
            t_ = 1;                                                     \
        *(short *)((o) + 0x78) = t_;                                    \
    }                                                                   \
} while (0)


/* 0x001CE800, 0x19C bytes, matching. Unit `u` is knocked down. */
void func_001CE800(u8 *u)
{
    u8 *o;
    int v;
    int h;

    if (SBIT(u[0x19C], 7))
        return;
    o = OFF_GS(u);
    SET_STATE(o, 3);
    v = 0x32 - o[0x7B];
    h = v / 2;
    v += h != 0 ? RANDOM() % h : 0;
    SET_TIMER_S(o, v);
    if ((FL_B8(o) & 2) != 0) {
        ((UsBits8 *)&u[0x19C])->f2 = 1;
        ((UsBits8 *)&u[0x19C])->f3 = 0;
        *(short *)(u + 0x12C) = 0x20;
        *(short *)(u + 0x12E) = 0x20;
        if (u[0x14E] < 2)
            GAME_FLAGS |= 0x20000000;
    }
}

/* 0x001CE9A0, 0x80 bytes, matching. */
void func_001CE9A0(u8 *u)
{
    u8 *o;

    if (SBIT(u[0x19C], 7))
        return;
    o = OFF_GS(u);
    SET_STATE(o, 4);
    if (*(int *)(u + 0x11C) != 0)
        func_00253300(2, u);
}

/* 0x001CEA20, 0x20 bytes, matching. */
void func_001CEA20(u8 *u)
{
    func_00253690(2, u);
}

/* 0x001CEA40, 0x20 bytes, matching. */
void func_001CEA40(u8 *u)
{
    func_00253300(7, u);
}

/* 0x001CEA60, 0xCC bytes, matching. */
void func_001CEA60(u8 *u, u8 *v)
{
    u8 *o = OFF_GS(u);

    SET_STATE(o, 5);
    SET_TIMER_S(o, func_001F1280() * 3);
}

/* 0x001CEB30, 0x8C bytes, matching. A random item drop (0x17: none; 0x10 rarest). */
int func_001CEB30(void)
{
    u32 v = RANDOM() % 1000;

    if (v < 3)
        return 0x10;
    if (v < 0xD)
        return 0xF;
    if (v < 0x3F)
        return 0xE;
    if (v < 0x14D)
        return 0xD;
    return 0x17;
}

/* Lets a duelling officer go. */
#define DUEL_RELEASE(o) do {                                            \
    FL_B8(o) &= 0xFFF9FFFF;                                             \
    FL_BC(o) &= 0xFEFFFFFF;                                             \
} while (0)

/* Lets the duelling officer of a side go. */
static inline u8 duel_on(u8 *o)
{
    return o != 0 ? 1 : 0;
}

#define DUEL_LEAVE(g) do {                                              \
    if (duel_on(g)) {                                                   \
        DUEL_RELEASE(g);                                                \
        g##_SET(0);                                                     \
    }                                                                   \
} while (0)

/* The same slots by address (the original stores them after the officer's flags). */
#define DUEL_SLOT(k) (*(ps2ptr *)PS2_PTR(0x006AA59C + (k) * 4))

#define MIN_LIFE(a, b) ((a) < (b) ? (a) : (b))

/* 0x001CF000, 0x298 bytes, matching. Units `u` and `w` start a duel (`w`'s officer at full life). */
void func_001CF000(u8 *u, u8 *w)
{
    u8 *a = OFF_GS(u);
    u8 *b = OFF_GS(w);
    short *st;
    int m;
    short v;

    PS2_STOREP(u8 *, (a + 0xC), b);
    PS2_STOREP(u8 *, (b + 0xC), a);
    st = (short *)(b + 0x80);
    m = st[0];
    v = m > 0 ? m : 0;
    st[1] = v;
    if (st[2] < v)
        st[2] = v;
    st[2] = (short)MIN_LIFE(st[0], m) > 0 ? (short)MIN_LIFE(st[0], m) : 0;
    SET_STATE(b, 0);
    if ((FL_B8(a) & 0xC) != 0) {
        if ((FL_B8(a) & 4) != 0) {
            if (g_006AA5A0 == b)
                DUEL_LEAVE(g_006AA5A0);
            DUEL_LEAVE(g_006AA59C);
            FL_B8(b) |= 0x20000;
            DUEL_SLOT(0) = PS2_ADDR(b);
        } else {
            if (g_006AA59C == b)
                DUEL_LEAVE(g_006AA59C);
            DUEL_LEAVE(g_006AA5A0);
            FL_B8(b) |= 0x40000;
            DUEL_SLOT(1) = PS2_ADDR(b);
        }
        b[0xA6] = a[0xA6];
    }
}

/* 0x001CF2A0, 0x140 bytes. Ends the duel between units `u` and `w`. */
void func_001CF2A0(u8 *u, u8 *w, int k)
{
    u8 *a, *b;

    if ((signed char)u[0x19C] < 0)
        return;
    a = OFF(u);
    b = OFF(w);
    if ((FL_B8(a) & 0xC) != 0)
        b[0xA6] = 0;
    PS2_STOREP(u8 *, (a + 0xC), 0);
    PS2_STOREP(u8 *, (b + 0xC), 0);
    SET_STATE(b, 1);
    *(short *)(b + 0x78) = 0xFA;
    if (*(int *)(b + 8) != 0) {
        FL_BC(b) &= ~2;
        *(int *)(b + 8) = 0;
    }
    LIFE_SHOWN(b) = LIFE_MAX(b);
    LIFE(b) = LIFE_MAX(b);
    SET_STATE(a, 0);
    FL_BC(a) &= 0xFFF8003F;
    *(short *)(a + 0x78) = 0xFA;
    if (k != 0)
        *(u32 *)(PS2_LOADP(u8 *, (a + 0x10)) + 0x80) &= ~0x80000;
    *(int *)(u + 0x13C) = 0;
    *(u32 *)(u + 0x1D0) = *(u32 *)PS2_PTR(0x700000C0);
    *(u32 *)(u + 0x1D4) = *(u32 *)PS2_PTR(0x700000C4);
    *(u32 *)(u + 0x1D8) = *(u32 *)PS2_PTR(0x700000C8);
    *(u32 *)(u + 0x1DC) = *(u32 *)PS2_PTR(0x700000CC);
    *(int *)(w + 0x13C) = 0;
    *(u32 *)(w + 0x1D0) = *(u32 *)PS2_PTR(0x700000C0);
    *(u32 *)(w + 0x1D4) = *(u32 *)PS2_PTR(0x700000C4);
    *(u32 *)(w + 0x1D8) = *(u32 *)PS2_PTR(0x700000C8);
    *(u32 *)(w + 0x1DC) = *(u32 *)PS2_PTR(0x700000CC);
}

/* 0x001CF3E0, 0x48 bytes, matching. Plays unit `u`'s voice `k`. */
void func_001CF3E0(u8 *u, int k)
{
    if (u[0xD4] < 0x11)
        func_002A6D20(u[0x14E], ((u16 (*)[2])g_0040C790)[u[0xD4]][k]);
}
