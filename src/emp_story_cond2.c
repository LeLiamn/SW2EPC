/*
 * emp_story_cond2.c - Empire story event conditions from 0x003D00D0: each returns 1 when its
 * event can play this turn (dates are 0x00327C80 values, 0x00327C70 the turn, 0x00327820 the
 * player's officer, 0x00327D50 the player's force, 0x002F4080 an officer's province, 0x0030AFF0 a
 * province's force). gp 0x0045D820 receives which variant of the event plays. Original file name
 * unknown (next to the conditions of emp_cmd_misc.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_STORY_COND2_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00327E90
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
int func_00327E90(void);
#endif

int func_002F7D90(int k, int (*keep)(), int a, int b, int sort, int unused);   /* (emp_officer.c) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

extern int g_0045D820;                   /* (small data) the variant */

/* A force/province number in range (the original keeps the result in a register). */
static inline int PROVINCE_OK(int p)
{
    return p >= 0 && p < func_0030AB90();
}
#define NEED(x) do { if (!(x)) return 0; } while (0)
/* The date is in [a, b): two separate tests in the original (unsigned). */
#define NEED_DATE(a, b) do {                                            \
    NEED((u32)func_00327C80() >= (a));                                  \
    if ((u32)func_00327C80() > (b) - 1)                                 \
        return 0;                                                       \
} while (0)

/* Whether `v` is non-zero, as a value (kept in a register by the original). */
static inline int is_set(int v)
{
    return !!v;
}

/* 0x003D00D0, 0x1F0 bytes, matching. Still 0x1BC (officer 0x1A). */
int func_003D00D0(void)
{
    int me = func_00327820(), f = func_00327D50();
    int a = func_002F5CC0(0x1A), p = func_002F4080(0x1A);

    NEED(PROVINCE_OK(a));
    NEED(func_003C1850() == 0);
    NEED(func_00329540(0x1BC) == 0);
    NEED(func_00327C70() >= 0xB);
    NEED(func_0032EB40(me, 0x19, 0) != 0);
    NEED(PROVINCE_OK(p));
    NEED(func_0032EB40(me, 0x1A, 1) == 0);
    NEED(func_002F3BB0(0x1A) == 2);
    NEED(func_002F3DC0(0x1A) != 0);
    NEED(func_002F3DC0(0x1A) != 3);
    NEED(func_003C2090(f, a) != 0);
    if (func_00327D50() != func_0030AFF0(0x12) && func_00327D50() != func_0030AFF0(0x15))
        return 0;
    return 1;
}

/* Event 6 / 7 (officers 4 and 8, one of them the player, both strong). */
static inline int pair_event(int k, int me, int other, int mine0, int other0, int mine1, int other1)
{
    int a, b;

    NEED(func_00329680(k) == 0);
    a = func_002F4080(me);
    b = func_002F4080(other);
    NEED(PROVINCE_OK(a));
    NEED(PROVINCE_OK(b));
    NEED(func_0032EE10(other) != 0);
    NEED(func_003C3040() != 0);
    NEED(func_00327C00() != 10);
    NEED(func_00327C00() != 0);
    NEED(func_00327C00() != 1);
    NEED(func_00327C00() != 3);
    NEED(func_00327C00() != 4);
    NEED(func_00327C00() != 5);
    NEED_DATE(0x619, 0x61E);
    NEED(func_00327C70() >= 2);
    NEED(func_00327820() == me);
    NEED(func_002F3770(me) >= 1000);
    NEED(func_003C1460(2, a, 1000) >= 3);
    NEED(func_002F3770(other) >= 1000);
    NEED(func_003C1460(2, b, 1000) >= 3);
    NEED(func_003C1460(1, b, 500) >= 3);
    if (func_00327C00() == 2) {
        NEED(func_0030AFF0(mine0) == func_00327D50());
        NEED(b == func_0030AFF0(other0));
    } else {
        NEED(func_0030AFF0(mine1) == func_00327D50());
        NEED(b == func_0030AFF0(other1));
    }
    if (func_003C1120(other) != 0)
        return 0;
    return 1;
}

/* 0x003D02C0, 0x8 bytes, matching. A story event that never happens: 0. */
int func_003D02C0(void)
{
    return 0;
}

/* 0x003D02D0, 0x334 bytes, matching. Event 6. */
int func_003D02D0(void)
{
    return pair_event(6, 4, 8, 0, 3, 5, 8);
}

/* 0x003D0610, 0x334 bytes, matching. Event 7. */
int func_003D0610(void)
{
    return pair_event(7, 8, 4, 3, 0, 8, 5);
}

/* 0x003D0950, 0x160 bytes, matching. Whether four provinces have their expected owners. */
int func_003D0950(int a, int b, int c, int d)
{
    NEED(PROVINCE_OK(a));
    NEED(PROVINCE_OK(b));
    NEED(PROVINCE_OK(c));
    NEED(PROVINCE_OK(d));
    NEED(a == func_0030AFF0(0xB));
    NEED(a == func_0030AFF0(0xC));
    NEED(b == func_0030AFF0(10));
    NEED(d == func_0030AFF0(7));
    if (c == func_0030AFF0(0xD))
        return 1;
    return 0;
}

/* The common part of events 8 and 9 (officers 2, 0x10, 0x12 and the text record 0xF4's). */
#define TRIO_COMMON(o, a, b, c, d) do {                                 \
    a = func_002F4080(2);                                               \
    b = func_002F4080(0x10);                                            \
    c = func_002F4080(0x12);                                            \
    d = func_002F4080(o);                                               \
    NEED(PROVINCE_OK(a));                                               \
    NEED(PROVINCE_OK(b));                                               \
    NEED(PROVINCE_OK(c));                                               \
    NEED(PROVINCE_OK(d));                                               \
    NEED(func_0032EE10(2) != 0);                                        \
    NEED(func_0032EE10(0x10) != 0);                                     \
    NEED(func_0032EE10(0x12) != 0);                                     \
    NEED(func_0032EE10(o) != 0);                                        \
    NEED(func_003C3040() != 0);                                         \
    NEED(func_003C1850() == 0);                                         \
    NEED(func_00327C00() != 10);                                        \
    NEED_DATE(0x622, 0x627);                                            \
    NEED(func_00327C70() >= 2);                                         \
} while (0)

/* 0x003D0AB0, 0x56C bytes, matching. Event 8 (as officer 2 or 0x10). */
int func_003D0AB0(void)
{
    int o = func_00337A10(0xF4), a, b, c, d;

    NEED(func_00329680(8) == 0);
    TRIO_COMMON(o, a, b, c, d);
    NEED(func_002F3770(2) >= 1000);
    NEED(func_002F3770(0x10) >= 1000);
    if (func_00327820() == 2) {
        NEED(func_003C1460(2, a, 1000) >= 3);
        NEED(func_003C1460(2, b, 1000) >= 1);
        NEED(func_002F3770(0x12) >= 1000);
        NEED(func_002F3770(5) >= 1000);
        NEED(func_002F3770(o) >= 1000);
        NEED(func_003C1460(2, c, 1000) >= 3);
        NEED(func_003C1460(1, c, 500) >= 3);
        NEED(func_003D0950(a, b, c, d) != 0);
        NEED(func_003C0C60(a, b) != 0);
        NEED(func_003C0C60(a, c) == 0);
        NEED(func_003C0C60(a, d) == 0);
        g_0045D820 = 0;
        return 1;
    }
    if (func_00327820() == 0x10) {
        NEED(func_003C1460(2, b, 1000) >= 2);
        NEED(func_003C1460(2, a, 1000) >= 2);
        NEED(func_002F3770(0x12) >= 1000);
        NEED(func_002F3770(5) >= 1000);
        NEED(func_002F3770(o) >= 1000);
        NEED(func_003C1460(2, c, 1000) >= 3);
        NEED(func_003C1460(1, c, 500) >= 3);
        NEED(func_003D0950(a, b, c, d) != 0);
        NEED(func_003C0C60(b, a) != 0);
        NEED(func_003C0C60(b, c) == 0);
        NEED(func_003C0C60(b, d) == 0);
        g_0045D820 = 1;
        return 1;
    }
    return 0;
}

/* 0x003D1020, 0x570 bytes, matching. Event 9 (as officer 0x12 or the text record 0xF4's). */
int func_003D1020(void)
{
    int o = func_00337A10(0xF4), a, b, c, d;

    NEED(func_00329680(9) == 0);
    TRIO_COMMON(o, a, b, c, d);
    NEED(func_002F3770(0x12) >= 1000);
    NEED(func_002F3770(5) >= 1000);
    NEED(func_002F3770(o) >= 1000);
    if (func_00327820() == 0x12) {
        NEED(func_003C1460(2, c, 1000) >= 3);
        NEED(func_003C1460(2, d, 1000) >= 1);
        NEED(func_002F3770(2) >= 1000);
        NEED(func_002F3770(0x10) >= 1000);
        NEED(func_003C1460(2, a, 1000) >= 3);
        NEED(func_003C1460(1, a, 500) >= 3);
        NEED(func_003D0950(a, b, c, d) != 0);
        NEED(func_003C0C60(c, d) != 0);
        NEED(func_003C0C60(c, a) == 0);
        NEED(func_003C0C60(c, b) == 0);
        NEED(func_0032EB40(0x12, 5, 0) != 0);
        g_0045D820 = 0;
        return 1;
    }
    if (o == func_00327820()) {
        NEED(func_003C1460(2, c, 1000) >= 2);
        NEED(func_003C1460(2, d, 1000) >= 2);
        NEED(func_002F3770(2) >= 1000);
        NEED(func_002F3770(0x10) >= 1000);
        NEED(func_003C1460(2, a, 1000) >= 3);
        NEED(func_003C1460(1, a, 500) >= 3);
        NEED(func_003D0950(a, b, c, d) != 0);
        NEED(func_003C0C60(d, c) != 0);
        NEED(func_003C0C60(d, a) == 0);
        NEED(func_003C0C60(d, b) == 0);
        g_0045D820 = 1;
        return 1;
    }
    return 0;
}

/* 0x003D1590, 0x338 bytes, matching. Event 10 (as officer 3, officers 2, 0xD, 0x1B). */
int func_003D1590(void)
{
    int a, b, c, d;

    NEED(func_00329680(10) == 0);
    a = func_002F4080(3);
    b = func_002F4080(2);
    c = func_002F4080(0xD);
    d = func_002F4080(0x1B);
    NEED(PROVINCE_OK(a));
    NEED(PROVINCE_OK(b));
    NEED(PROVINCE_OK(c));
    NEED(PROVINCE_OK(d));
    NEED(func_0032EE10(2) != 0);
    NEED(func_0032EE10(0xD) != 0);
    NEED(func_0032EE10(0x1B) != 0);
    NEED(func_003C3040() != 0);
    NEED(func_003C1850() == 0);
    NEED(func_00327C00() != 10);
    NEED_DATE(0x62E, 0x633);
    NEED(func_00327C70() >= 2);
    NEED(func_00327820() == 3);
    NEED(func_002F3770(3) >= 1000);
    NEED(func_003C1460(2, a, 1000) >= 3);
    NEED(func_003C1460(1, a, 500) >= 3);
    NEED(func_002F3770(2) >= 1000);
    NEED(func_003C1460(2, b, 1000) >= 3);
    NEED(a == func_0030AFF0(0xE));
    NEED(func_003C0C60(a, b) != 0);
    NEED(func_003C0C60(a, c) == 0);
    return !is_set(func_003C0C60(a, d));
}

/* The common start of events 0xC/0xD (officers 0x10, 0x11, text records 0xAB and 0xC1). */
#define QUAD_COMMON(o1, o2, a, b, c, d) do {                            \
    a = func_002F4080(o1);                                              \
    b = func_002F4080(0x10);                                            \
    c = func_002F4080(0x11);                                            \
    d = func_002F4080(o2);                                              \
    NEED(PROVINCE_OK(a));                                               \
    NEED(PROVINCE_OK(b));                                               \
    NEED(PROVINCE_OK(c));                                               \
    NEED(PROVINCE_OK(d));                                               \
    NEED(func_003C3040() != 0);                                         \
    NEED(func_003C1850() == 0);                                         \
    NEED(func_00327C00() != 10);                                        \
    NEED_DATE(0x640, 0x645);                                            \
    NEED(func_00327C70() >= 2);                                         \
} while (0)

/* 0x003D2060, 0x470 bytes, matching. Event 0xD. */
int func_003D2060(void)
{
    int o1 = func_00337A10(0xAB), o2 = func_00337A10(0xC1), a, b, c, d;

    NEED(func_00329680(0xD) == 0);
    QUAD_COMMON(o1, o2, a, b, c, d);
    NEED(func_0032EE10(o1) != 0);
    NEED(func_0032EE10(0x10) != 0);
    NEED(func_0032EE10(0x11) != 0);
    NEED(func_0032EE10(o2) != 0);
    NEED(o1 == func_00327820() || func_003C1120(o1) != 0);
    NEED(func_002F3770(0x11) >= 1000);
    NEED(func_002F3770(0x13) >= 1000);
    NEED(func_002F3770(o2) >= 1000);
    NEED(func_003C16F0(2, a, 1000) >= 3);
    NEED(func_003C16F0(1, a, 500) >= 3);
    NEED(func_002F3770(0x10) >= 1000);
    NEED(func_002F3770(0xE) >= 1000);
    NEED(func_002F3770(0xF) >= 1000);
    NEED(func_003C16F0(1, b, 500) >= 3);
    NEED(func_003C0C60(a, b) == 0);
    NEED(func_003C0C60(c, b) == 0);
    NEED(func_003C0C60(d, b) == 0);
    NEED(func_003C0C60(c, a) != 0);
    NEED(func_003C0C60(d, a) != 0);
    NEED(func_0032EB40(0x10, 0xE, 0) != 0);
    NEED(func_0032EB40(0x11, 0x13, 0) != 0);
    NEED(func_0032EB40(0x10, 0xF, 0) != 0);
    return 1;
}

/* 0x003D24D0, 0x498 bytes, matching. Event 0xC. */
int func_003D24D0(void)
{
    int o1 = func_00337A10(0xAB), o2 = func_00337A10(0xC1), a, b, c, d;

    NEED(func_00329680(0xC) == 0);
    QUAD_COMMON(o1, o2, a, b, c, d);
    NEED(func_0032EE10(0x10) != 0);
    NEED(func_0032EE10(o1) != 0);
    NEED(func_0032EE10(0x11) != 0);
    NEED(func_0032EE10(o2) != 0);
    NEED(func_00327820() == 0x10 || func_003C1120(0x10) != 0);
    NEED(func_002F3770(0x10) >= 1000);
    NEED(func_002F3770(0xE) >= 1000);
    NEED(func_002F3770(0xF) >= 1000);
    NEED(func_003C16F0(2, b, 1000) >= 3);
    NEED(func_003C16F0(1, b, 500) >= 3);
    NEED(func_002F3770(0x11) >= 1000);
    NEED(func_002F3770(0x13) >= 1000);
    NEED(func_002F3770(o2) >= 1000);
    NEED(func_003C16F0(2, b, 1000) >= 3);
    NEED(func_003C16F0(1, b, 500) >= 3);
    NEED(func_003C0C60(b, a) == 0);
    NEED(func_003C0C60(c, b) == 0);
    NEED(func_003C0C60(d, b) == 0);
    NEED(func_003C0C60(c, a) != 0);
    NEED(func_003C0C60(d, a) != 0);
    NEED(func_0032EB40(0x10, 0xE, 0) != 0);
    NEED(func_0032EB40(0x11, 0x13, 0) != 0);
    NEED(func_0032EB40(0x10, 0xF, 0) != 0);
    return 1;
}

/* 0x003D2970, 0x308 bytes, matching. Event 0xE (officer 0x10 and the text record 0xAB's). */
int func_003D2970(void)
{
    int o = func_00337A10(0xAB), a, b;

    NEED(func_00329680(0xE) == 0);
    a = func_002F4080(0x10);
    b = func_002F4080(o);
    NEED(PROVINCE_OK(a));
    NEED(PROVINCE_OK(b));
    NEED(func_0032EE10(o) != 0);
    NEED(func_0032EE10(0x10) != 0);
    NEED(func_003C3040() != 0);
    NEED(func_003C1850() == 0);
    NEED(func_00327C00() != 10);
    NEED_DATE(0x64F, 0x654);
    NEED(func_00327C70() >= 2);
    NEED(func_00327820() == 0x10 || func_003C1120(0x10) != 0);
    NEED(func_0032EB40(o, 0, 0) != 0);
    NEED(func_002F3770(0x10) >= 1000);
    NEED(func_003C16F0(2, a, 1000) >= 3);
    NEED(func_003C16F0(1, a, 500) >= 3);
    NEED(func_002F3770(o) >= 1000);
    NEED(func_002F3770(0) >= 1000);
    NEED(func_003C1460(2, b, 1000) >= 3);
    NEED(func_003C1460(1, b, 500) >= 3);
    NEED(b == func_0030AFF0(0xF));
    if (func_002FB3B0(b) > 2)
        return 0;
    return !is_set(func_003C0C60(a, b));
}

/* 0x003D2C80, 0x2E8 bytes, matching. Event 0xF (as the text record 0xAB's officer). */
int func_003D2C80(void)
{
    int o = func_00337A10(0xAB), a, b;

    NEED(func_00329680(0xF) == 0);
    a = func_002F4080(o);
    b = func_002F4080(0x10);
    NEED(PROVINCE_OK(a));
    NEED(PROVINCE_OK(b));
    NEED(func_003C3040() != 0);
    NEED(func_003C1850() == 0);
    NEED(func_00327C00() != 10);
    NEED_DATE(0x64F, 0x654);
    NEED(func_00327C70() >= 2);
    NEED(o == func_00327820());
    NEED(func_0032EE10(0x10) != 0);
    NEED(func_002F3770(o) >= 1000);
    NEED(func_002F3770(0) >= 1000);
    NEED(func_003C1460(2, a, 1000) >= 3);
    NEED(func_003C1460(1, a, 500) >= 3);
    NEED(func_002F3770(0x10) >= 1000);
    NEED(func_003C16F0(2, b, 1000) >= 3);
    NEED(func_003C16F0(1, b, 500) >= 3);
    NEED(func_0030AFF0(0xF) == func_00327D50());
    if (func_002FB3B0(a) > 2)
        return 0;
    if (func_003C0C60(a, b) != 0)
        return 0;
    return func_0032EB40(o, 0, 0) != 0;
}

/* ---- Running the events: a function table per event (0x0041C470), the random events after the
 * story ones, and what happens when an event ends. ---- */

typedef int (*EventFn)(void);
extern EventFn g_0041C470[0x1BE];        /* event starters */
extern EventFn g_0041CB70[10];           /* story event conditions 6..15 */
#ifdef SW2E_PC
extern u32 g_7000015C;                   /* (scratchpad) the random seed */
#else
#define g_7000015C (*(u32 *)0x7000015C)                   /* (scratchpad) the random seed */
#endif


/* 0x003D2F80, 0x60 bytes, matching. Starts event `k`. */
int func_003D2F80(int k)
{
    if (k < 0 || k >= 0x1be)
        return 0;
    func_0032F790();
    return g_0041C470[k]();
}

/* An officer number (0x19F = none). */
static inline int officer_ok(int o)
{
    return o >= 0 && o < 0x19F;
}

/* 0x003D2FE0, 0x210 bytes, matching. The random event of the turn (0x10-0x12), -1 for none. */
int func_003D2FE0(void)
{
    int d = func_00327C80(), r;
    int o = func_00327820();
    int s1, s2;
    u32 v;

    if (!officer_ok(o))
        return -1;
    s1 = func_002F34E0(o);
    s2 = func_002F3770(o);
    if (func_0030AB90() <= func_0030CA50())
        return -1;
    if (func_00329370(1) >= 1)
        return -1;
    if (func_00327C70() < 5)
        return -1;
    if (func_002F9060(func_00327D50()) * 10 < 2000)
        return -1;
    if (func_002F7D90(0, func_002F8630, func_00327D50(), 0, 0, 0) < 1)
        return -1;
    if (func_00327E90() >= 1)
        return -1;
    r = (d + s1 + s2) % 0xC;
    if (func_00327E90() > -5) {
        if (r != 0)
            return -1;
    } else if (r != 0 && r != 6) {
        return -1;
    }
    func_003292D0(1, 4);
    g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
    v = (g_7000015C >> 0x10 & 0xFFFF) % 10;
    if (v < 7)
        return 0x10;
    if (v < 9)
        return 0x11;
    return 0x12;
}

/* 0x003D31F0, 0x84 bytes, matching. The event to play: the first story event whose condition holds, else a
 * random one. */
int func_003D31F0(void)
{
    int k;

    for (k = 0; k < 10; k++) {
        if (!g_0041CB70[k]())
            continue;
        return k + 6;
    }
    k = func_003D2FE0();
    if (k != -1)
        return k;
    return -1;
}

/* 0x003D3280, 0x34 bytes, matching. */
void func_003D3280(void)
{
    if (func_003CF030() != 0) {
        func_00334670(0x16D);
        func_003BAB70(1);
    }
}

#define NONE (-1)

/* 0x003D32C0, 0x3F4 bytes, matching. The after-effects of event `k`. */
void func_003D32C0(int k)
{
    int me = func_00327820(), f = func_00327D50(), o, i;
    u8 *ev = (u8 *)(func_0030E0F0());

    switch (k) {
    case 0xC:
    case 0xD:
    case 0xE:
        func_00334670(0xC);
        func_00334670(0xD);
        func_00334670(0xE);
        func_003BAB70(0);
        return;
    case 0x10:
    case 0x11:
    case 0x12:
        func_00334670(0x10);
        func_00334670(0x11);
        func_00334670(0x12);
        func_003BA8F0(0x21, func_0032E8E0(1), NONE, NONE, NONE);
        break;
    case 0x14:
        if (func_003C1850() == 0)
            func_003BAB70(1);
        break;
    case 0x15:
        func_003BAB70(2);
        break;
    case 0x16:
        func_003BAB70(3);
        break;
    case 0x17:
        for (i = 0; i < 4; i++) {
            if (officer_ok(func_0032E8E0(i)))
                func_00327A80(func_0032E8E0(i), i);
        }
        func_003292D0(0x17, 4);
        func_003BA8F0(0x12, func_0032E8E0(0), NONE, NONE, NONE);
        break;
    case 0x27:
        func_003BAB70(4);
        break;
    case 0x2A:
        o = func_0032E8E0(0);
        if (f == func_002F4080(o))
            func_003BA8F0(4, o, NONE, NONE, NONE);
        break;
    case 0x2B: {
        int t;

        o = func_0032E8E0(0);
        t = func_002F5CC0(o);
        if (f == func_002F4080(o))
            func_003BA8F0(1, t, o, NONE, NONE);
        break;
    }
    case 0x34:
        func_00327EA0(-1);
        func_003BA8F0(0x11, NONE, NONE, NONE, NONE);
        break;
    case 0x35:
        func_00327EA0(1);
        func_003BA8F0(0x10, NONE, NONE, NONE, NONE);
        break;
    case 0x36:
        *(u32 *)(ev + 8) = func_002F9550(f) & 0xFFFF;
        break;
    case 0x37:
        func_003BA8F0(0xF, me, 2, NONE, NONE);
        break;
    case 0x38:
        func_003BA8F0(0xF, me, 1, NONE, NONE);
        break;
    case 0x39:
        func_003BA8F0(0xF, me, 0, NONE, NONE);
        break;
    case 0x3A:
        func_003BA8F0(0x20, NONE, NONE, NONE, NONE);
        break;
    case 0x3E:
        func_003BA8F0(0x13, NONE, NONE, NONE, NONE);
        break;
    case 0x77:
        func_00327EA0(1);
        break;
    case 0x78:
        func_00327EA0(-1);
        break;
    case 0x10B:
        func_00328290(1);
        func_003BA8F0(0xD, func_00337A10(0x8C), 0xF, NONE, NONE);
        break;
    case 0x122:
        func_00328240(1);
        func_003BA8F0(0xD, 0x12, 5, NONE, NONE);
        func_002F3F70(5, func_002F4080(0x12));
        func_002F5BE0(5, func_002F5CC0(0x12));
        break;
    case 0x16B:
        func_00328240(3);
        func_003BA8F0(0xD, 0x1B, 5, NONE, NONE);
        break;
     /* The other events (the original lists them: its jump table covers 0xC..0x1BD). */
    case 0xF: case 0x13: case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x28:
    case 0x29: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30:
    case 0x31: case 0x32: case 0x33: case 0x3B: case 0x3C: case 0x3D:
    case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
    case 0x45: case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A:
    case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50:
    case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56:
    case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C:
    case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61: case 0x62:
    case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: case 0x68:
    case 0x69: case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E:
    case 0x6F: case 0x70: case 0x71: case 0x72: case 0x73: case 0x74:
    case 0x75: case 0x76: case 0x79: case 0x7A: case 0x7B: case 0x7C:
    case 0x7D: case 0x7E: case 0x7F: case 0x80: case 0x81: case 0x82:
    case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: case 0x88:
    case 0x89: case 0x8A: case 0x8B: case 0x8C: case 0x8D: case 0x8E:
    case 0x8F: case 0x90: case 0x91: case 0x92: case 0x93: case 0x94:
    case 0x95: case 0x96: case 0x97: case 0x98: case 0x99: case 0x9A:
    case 0x9B: case 0x9C: case 0x9D: case 0x9E: case 0x9F: case 0xA0:
    case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6:
    case 0xA7: case 0xA8: case 0xA9: case 0xAA: case 0xAB: case 0xAC:
    case 0xAD: case 0xAE: case 0xAF: case 0xB0: case 0xB1: case 0xB2:
    case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB7: case 0xB8:
    case 0xB9: case 0xBA: case 0xBB: case 0xBC: case 0xBD: case 0xBE:
    case 0xBF: case 0xC0: case 0xC1: case 0xC2: case 0xC3: case 0xC4:
    case 0xC5: case 0xC6: case 0xC7: case 0xC8: case 0xC9: case 0xCA:
    case 0xCB: case 0xCC: case 0xCD: case 0xCE: case 0xCF: case 0xD0:
    case 0xD1: case 0xD2: case 0xD3: case 0xD4: case 0xD5: case 0xD6:
    case 0xD7: case 0xD8: case 0xD9: case 0xDA: case 0xDB: case 0xDC:
    case 0xDD: case 0xDE: case 0xDF: case 0xE0: case 0xE1: case 0xE2:
    case 0xE3: case 0xE4: case 0xE5: case 0xE6: case 0xE7: case 0xE8:
    case 0xE9: case 0xEA: case 0xEB: case 0xEC: case 0xED: case 0xEE:
    case 0xEF: case 0xF0: case 0xF1: case 0xF2: case 0xF3: case 0xF4:
    case 0xF5: case 0xF6: case 0xF7: case 0xF8: case 0xF9: case 0xFA:
    case 0xFB: case 0xFC: case 0xFD: case 0xFE: case 0xFF: case 0x100:
    case 0x101: case 0x102: case 0x103: case 0x104: case 0x105: case 0x106:
    case 0x107: case 0x108: case 0x109: case 0x10A: case 0x10C: case 0x10D:
    case 0x10E: case 0x10F: case 0x110: case 0x111: case 0x112: case 0x113:
    case 0x114: case 0x115: case 0x116: case 0x117: case 0x118: case 0x119:
    case 0x11A: case 0x11B: case 0x11C: case 0x11D: case 0x11E: case 0x11F:
    case 0x120: case 0x121: case 0x123: case 0x124: case 0x125: case 0x126:
    case 0x127: case 0x128: case 0x129: case 0x12A: case 0x12B: case 0x12C:
    case 0x12D: case 0x12E: case 0x12F: case 0x130: case 0x131: case 0x132:
    case 0x133: case 0x134: case 0x135: case 0x136: case 0x137: case 0x138:
    case 0x139: case 0x13A: case 0x13B: case 0x13C: case 0x13D: case 0x13E:
    case 0x13F: case 0x140: case 0x141: case 0x142: case 0x143: case 0x144:
    case 0x145: case 0x146: case 0x147: case 0x148: case 0x149: case 0x14A:
    case 0x14B: case 0x14C: case 0x14D: case 0x14E: case 0x14F: case 0x150:
    case 0x151: case 0x152: case 0x153: case 0x154: case 0x155: case 0x156:
    case 0x157: case 0x158: case 0x159: case 0x15A: case 0x15B: case 0x15C:
    case 0x15D: case 0x15E: case 0x15F: case 0x160: case 0x161: case 0x162:
    case 0x163: case 0x164: case 0x165: case 0x166: case 0x167: case 0x168:
    case 0x169: case 0x16A: case 0x16C: case 0x16D: case 0x16E: case 0x16F:
    case 0x170: case 0x171: case 0x172: case 0x173: case 0x174: case 0x175:
    case 0x176: case 0x177: case 0x178: case 0x179: case 0x17A: case 0x17B:
    case 0x17C: case 0x17D: case 0x17E: case 0x17F: case 0x180: case 0x181:
    case 0x182: case 0x183: case 0x184: case 0x185: case 0x186: case 0x187:
    case 0x188: case 0x189: case 0x18A: case 0x18B: case 0x18C: case 0x18D:
    case 0x18E: case 0x18F: case 0x190: case 0x191: case 0x192: case 0x193:
    case 0x194: case 0x195: case 0x196: case 0x197: case 0x198: case 0x199:
    case 0x19A: case 0x19B: case 0x19C: case 0x19D: case 0x19E: case 0x19F:
    case 0x1A0: case 0x1A1: case 0x1A2: case 0x1A3: case 0x1A4: case 0x1A5:
    case 0x1A6: case 0x1A7: case 0x1A8: case 0x1A9: case 0x1AA: case 0x1AB:
    case 0x1AC: case 0x1AD: case 0x1AE: case 0x1AF: case 0x1B0: case 0x1B1:
    case 0x1B2: case 0x1B3: case 0x1B4: case 0x1B5: case 0x1B6: case 0x1B7:
    case 0x1B8: case 0x1B9: case 0x1BA: case 0x1BB: case 0x1BC: case 0x1BD:
        break;
    }
}

/* ---- Event pictures: two loaded files (gp 0x0045D828: a picture bank, a model?). ---- */

extern u8 *g_0045D828[2];                /* (small data) */
/* Its two slots: 4-byte PS2 addresses (the PC build reads them through PIC / PIC_SET). */
#ifdef SW2E_PC
typedef ps2ptr PicSlot;
#define PIC(p, i) ((u8 *)PS2_PTR((p)[i]))
#define PIC_SET(p, i, v) ((p)[i] = PS2_ADDR(v))
#else
typedef u8 *PicSlot;
#define PIC(p, i) ((p)[i])
#define PIC_SET(p, i, v) ((p)[i] = (v))
#endif
extern char g_0045C3F0[];                /* this source file's name */

/* 0x003D36C0, 0x8 bytes, matching. */
PicSlot *func_003D36C0(void)
{
    return g_0045D828;
}

/* 0x003D36D0, 0x50 bytes, matching. Loads file 0x8B (kept). */
void func_003D36D0(void)
{
    PicSlot *p = func_003D36C0();

    PIC_SET(p, 0, func_001026D0(1, 0x8B, 0, 1, 0, 0, g_0045C3F0, 0x1F));
}

/* 0x003D3720, 0x50 bytes, matching. */
void func_003D3720(void)
{
    PicSlot *p = func_003D36C0();

    PIC_SET(p, 0, func_001026D0(1, 0x8B, 0, 0, 0, 0, g_0045C3F0, 0x26));
}

/* 0x003D3770, 0x38 bytes, matching. */
void func_003D3770(void)
{
    PicSlot *p = func_003D36C0();

    if (PIC(p, 0) != 0) {
        func_00102EC0(PIC(p, 0));
        PIC_SET(p, 0, 0);
    }
}

/* 0x003D37B0, 0xF0 bytes, matching. Draws picture `k` of the bank at size (w, h), darkened when `dark`. */
void func_003D37B0(int k, int x, int y, int w, int h, u8 alpha, int layer, int dark)

{
    PicSlot *p = func_003D36C0();
    u8 col[4];

    if (p != 0) {
        col[3] = alpha;
        col[0] = 0x80;
        col[1] = 0x80;
        col[2] = 0x80;
        if (dark != 0) {
            col[3] = alpha;
            col[0] = 0x30;
            col[1] = 0x30;
            col[2] = 0x30;
        }
        func_001ABB00(PIC(p, 0), k + 5, k + 5, x, y, 0, w, h, 0, 0, w, h, (const u32 *)col, layer, 0);
    }
}

/* 0x003D38A0, 0xB8 bytes, matching. */
void func_003D38A0(int k, int a, int b, int c, int d, int e, int f, int p7)
{
    PicSlot *p = func_003D36C0();

    if (p != 0 && k < 5)
        func_001ABE40(PIC(p, 0), k, a, b, c, d, e, f, p7, 0);
}

/* 0x003D3960, 0x20 bytes, matching. */
u8 *func_003D3960(void)
{
    return PIC(func_003D36C0(), 1);
}

/* 0x003D3980, 0x70 bytes, matching. Loads file 0x77 (kept). */
void func_003D3980(void)
{
    u8 *h;

    func_00102960(1);
    h = func_001026D0(1, 0x77, 0, 1, 0, 0, g_0045C3F0, 0x67);
    PIC_SET(func_003D36C0(), 1, h);
    func_00102960(1);
    func_001B8F60(1, 6, 8);
}

/* 0x003D39F0, 0x50 bytes, matching. */
void func_003D39F0(void)
{
    u8 *h = func_001026D0(1, 0x77, 0, 0, 0, 0, g_0045C3F0, 0x78);

    PIC_SET(func_003D36C0(), 1, h);
}

/* 0x003D3A40, 0x38 bytes, matching. */
void func_003D3A40(void)
{
    PicSlot *p = func_003D36C0();

    if (PIC(p, 1) != 0) {
        func_00102EC0(PIC(p, 1));
        PIC_SET(p, 1, 0);
    }
}

/* 0x003D3A80, 0xC4 bytes, matching. Draws the face of officer record `k` (0..0x42). */
void func_003D3A80(int x, int y, int a, int b, int c, int d, int k)
{
    if (k >= 0 && k < 0x43)
        func_001ABEA0(func_00376810(), k + 0x37, x, y, 0, b, c, 0, 0, 0x20, 0x20, d & 0xFF, a, 0);
}
