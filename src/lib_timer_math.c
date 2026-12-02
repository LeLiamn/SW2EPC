/*
 * lib_timer_math.c - libkernl timer counters and alarms on EE timer 2 (sceSDK "timer" module:
 * Alloc/Free/Start/Stop/Set/GetTimer*, SetTimerHandler, SetTimerAlarm, bus clock conversions),
 * a small callback table, and newlib libm __ieee754_pow / __ieee754_sqrt (soft-float doubles)
 * and __ieee754_atan2f, 0x00132D50-0x00135514.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * The libm functions follow the fdlibm algorithms (Copyright (C) 1993 by Sun Microsystems, Inc.
 * Permission to use, copy, modify, and distribute this software is freely granted, provided that
 * this notice is preserved). The EE has no double FPU: doubles travel as 64-bit bit patterns
 * (u64) through the libgcc soft-float routines (see libgcc_soft.c), which truncate instead of
 * rounding, so every operation is written as the call the original makes, with its operand order.
 * Constants are the bit patterns the original reads (several are folded or truncated by the
 * original build, e.g. huge * huge became DBL_MAX).
 */

#define SW2E_FILE_LIB_TIMER_MATH_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* ---- callees outside this file ---- */

int func_00131EA0(void);                      /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                     /* EI */
void *func_0011ED38(void *p, int c, int n);   /* memset */
u64 func_00123A20(u64 a, u64 b);              /* __udivdi3 */
float func_001245B0(s64 v);                   /* __floatdisf */
u64 func_00124E58(u64 a, u64 b);              /* __adddf3 */
u64 func_00124EB0(u64 a, u64 b);              /* __subdf3 */
u64 func_00124F18(u64 a, u64 b);              /* __muldf3 */
u64 func_001251A0(u64 a, u64 b);              /* __divdf3 */
int func_00125400(u64 a, u64 b);              /* __cmpdf2 */
u64 func_00125450(int v);                     /* __floatsidf */
double func_001200E0(double x, int n);        /* scalbn (lib_newlib_printf.c) */
u64 func_001367E8(u64 x);                     /* fabs */
float func_00136820(float x);                 /* atanf */
float func_00136B88(float x);                 /* fabsf */

/* ---- timer module ---- */

#define T2_COUNT (*(volatile u32 *)0x10001000)
#define T2_MODE (*(volatile u32 *)0x10001010)

#define T2_MODE_EQUF 0x400                  /* compare reached (write 1 to clear) */
#define T2_MODE_OVFF 0x800                  /* counter overflowed (write 1 to clear) */

#define TIMER_ERR_NOT_READY ((int)0x80008001)  /* module not set up */
#define TIMER_ERR_BAD_ID ((int)0x80008002)     /* id does not name a live counter / alarm */
#define TIMER_ERR_NONE_FREE ((int)0x80008005)  /* no free counter / alarm */
#define TIMER_ERR_BUSY ((int)0x80000010)       /* counter's handler is running */
#define TIMER_ERR_INVAL ((int)0x80000016)      /* null handler */
#define TABLE_ERR_RANGE ((int)0x80000069)      /* callback index out of range */

#define COUNTER_COUNTING 1                  /* flags: counter running */
#define COUNTER_SCHEDULED 2                 /* flags: handler set (counter in the schedule list) */

/* Counter handler: returns the clock until the next call, 0 to stop calling, -1 to free the
 * counter. */
typedef u64 (*TimerHandler)(int id, u64 schedule, u64 actual, void *arg, void *pc);

/* One timer counter (0x40 bytes, 64-byte aligned: its id is (address << 4) | key). */
typedef struct TimerCounter {
    struct TimerCounter *next;      /* +0x00 free list / schedule list */
    struct TimerCounter *prev;      /* +0x04 schedule list */
    u32 key;                        /* +0x08 (generation << 1) | 1, 0 when free */
    u32 flags;                      /* +0x0C COUNTER_* */
    u64 base;                       /* +0x10 system time when last started */
    u64 count;                      /* +0x18 count accumulated before base */
    u64 schedule;                   /* +0x20 count at which the handler runs */
    TimerHandler handler;           /* +0x28 */
    u32 gp;                         /* +0x2C $gp of the code that set the handler */
    void *arg;                      /* +0x30 */
    u32 pad[3];                     /* +0x34 */
} TimerCounter;

/* Callback table entry (16 bytes). */
typedef struct TableEntry {
    void (*fn)(void *arg, void *own); /* +0x00 */
    void *own;                      /* +0x04 */
    u32 gp;                         /* +0x08 */
    u32 pad;                        /* +0x0C */
} TableEntry;

typedef struct TimerState {
    u64 overflows;                  /* +0x00 high part of the system time */
    int intc_id;                    /* +0x08 interrupt handler id, < 0 = module not set up */
    u32 generation;                 /* +0x0C key generator */
    int used;                       /* +0x10 counters in use */
    TimerCounter *free_list;        /* +0x14 */
    TimerCounter *active;           /* +0x18 schedule list, soonest first */
    int running_id;                 /* +0x1C id whose handler is running, -1 = none */
    TableEntry *table;              /* +0x20 callback table set by the game */
    u32 table_count;                /* +0x24 */
} TimerState;

#define TS (*(TimerState *)0x00405168)

/* One alarm (16 bytes): a counter whose handler calls the alarm handler. */
typedef struct TimerAlarm {
    struct TimerAlarm *next;        /* +0x00 free list */
    int counter;                    /* +0x04 counter id, 0 when free */
    TimerHandler handler;           /* +0x08 */
    void *arg;                      /* +0x0C */
} TimerAlarm;

#define ALARMS ((TimerAlarm *)0x0056ACC0)          /* 64 alarms */
#define ALARM_FREE (*(TimerAlarm **)0x0056B0C0)    /* free list */
#define DEFAULT_TABLE ((TableEntry *)0x0056B0C8)   /* 32 built-in callback entries */

#define BUS_CLOCK 147456000                        /* EE bus clock, Hz */

/* Timer module helpers outside this packet. */
void func_00132790(u32 mode);                      /* writes T2_MODE */
void func_00132B00(u64 now);                       /* programs the next compare interrupt */
void func_00132C90(TimerCounter *c);               /* inserts c into the schedule list */
TimerCounter *func_00132D18(TimerCounter *c);      /* unlinks c, returns its old next */

/* This packet's functions, in address order. */
int func_00132D50(int cause, void *arg, void *addr);
u64 func_00132FF8(void);
u64 func_00133048(void);
int func_001330C8(void);
int func_00133138(void);
int func_00133180(int id);
int func_00133220(int id);
int func_00133270(int *used, int *unused);
int func_001332C0(int *used, int *unused);
int func_00133320(int id);
int func_001333D0(int id);
int func_00133420(int id);
int func_001334E8(int id);
u64 func_00133538(int id, u64 count);
u64 func_00133608(int id);
u64 func_00133650(int id);
u64 func_001336A0(int id);
u64 func_00133710(int id);
int func_00133760(int id, u64 schedule, TimerHandler handler, void *arg);
int func_00133858(int id, u64 schedule, TimerHandler handler, void *arg);
void func_001338D8(u64 clock, int *sec, int *usec);
u64 func_00133980(u32 sec, u32 usec);
float func_001339F0(u64 clock);
int func_00133A80(void);
u64 func_00133AD0(int id, u64 schedule, u64 actual, TimerAlarm *a, void *pc);
int func_00133B30(u64 clock, TimerHandler handler, void *arg);
int func_00133C60(u64 clock, TimerHandler handler, void *arg);
int func_00133D50(int id);
int func_00133DF8(int id);
void func_00133E70(void);
int func_00133F18(int index, void (*fn)(void *, void *), void *own);
void func_00134028(int use_default, void *arg);
u64 func_001340D0(u64 x, u64 y);
u64 func_00135020(u64 x);
float func_00135340(float y, float x);

static u32 read_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

static void write_gp(u32 gp)
{
    __asm__ volatile("move $gp, %0" : : "r"(gp));
}

/* Counter of an id: the id holds the 64-byte aligned address shifted left by 4. */
static TimerCounter *counter_of(int id)
{
    return (TimerCounter *)(((u32)id >> 10) << 6);
}

/* 1 when id names a live counter. */
static int counter_valid(int id, TimerCounter *c)
{
    return id >= 0 && (u32)(id & 0x3FF) == c->key;
}

/* System time as the interrupt handler reads it: an overflow is accounted (and its flag
 * cleared) on the spot. */
static u64 timer_now_isr(void)
{
    u32 count = T2_COUNT;
    u32 mode = T2_MODE;

    if (mode & T2_MODE_OVFF) {
        TS.overflows++;
        func_00132790(mode & ~T2_MODE_EQUF);
        count = T2_COUNT;
    }
    return ((TS.overflows << 16) | count) << ((mode & 3) << 2);
}

/* Puts a counter back on the free list. */
static void counter_release(TimerCounter *c)
{
    c->key = 0;
    c->flags = 0;
    c->next = TS.free_list;
    TS.used--;
    TS.free_list = c;
}

/* Puts an alarm back on the free list. */
static void alarm_release(TimerAlarm *a)
{
    a->next = ALARM_FREE;
    ALARM_FREE = a;
    a->counter = 0;
}

/* 0x00132D50, 0x2A4 bytes. Timer 2 interrupt handler: runs the handlers of every scheduled
 * counter whose count has reached its schedule (with that counter's $gp), then reschedules
 * (return value = clock to the next call, at least 0x3999), stops (0) or frees (-1) it, and
 * programs the next compare. */
int func_00132D50(int cause, void *arg, void *addr)
{
    TimerCounter *c;
    TimerCounter *next;
    u64 target;
    u64 now;
    u64 ret;
    u32 count;
    u32 mode;
    int id;

    if ((T2_MODE & T2_MODE_EQUF) != 0 && (c = TS.active) != 0) {
        do {
            count = T2_COUNT;
            mode = T2_MODE;
            target = c->schedule + c->base - c->count;
            if (mode & T2_MODE_OVFF) {
                TS.overflows++;
                func_00132790(mode & ~T2_MODE_EQUF);
                count = T2_COUNT;
            }
            now = ((TS.overflows << 16) | count) << ((mode & 3) << 2);
            if (now < target) {
                break;
            }
            next = func_00132D18(c);
            id = (int)(((u32)c << 4) | c->key);
            TS.running_id = id;
            write_gp(c->gp);
            ret = c->handler(id, c->schedule, now + c->count - c->base, c->arg, addr);
            if (ret == 0) {
                c->flags &= ~COUNTER_SCHEDULED;
            } else if (ret == (u64)-1) {
                counter_release(c);
            } else {
                if (ret <= 0x3998) {
                    ret = 0x3999;
                }
                c->schedule += ret;
                func_00132C90(c);
            }
            c = next;
        } while (c != 0);
    }
    TS.running_id = -1;
    func_00132B00(timer_now_isr());
    (void)timer_now_isr();
    __asm__ volatile("sync.l");
    __asm__ volatile("ei");
    return 0;
}

/* 0x00132FF8, 0x4C bytes. iGetTimerSystemTime: system time in bus clocks (overflow count and
 * timer 2 count, scaled by the clock divider), without touching the overflow flag. */
u64 func_00132FF8(void)
{
    u64 count = T2_COUNT;
    u32 mode = T2_MODE;
    u64 overflows = TS.overflows;
    u32 shift;

    if (mode & T2_MODE_OVFF) {
        count = T2_COUNT;
        overflows++;
    }
    shift = (mode & 3) != 0 ? (2u << (mode & 3)) : 0;
    return (count | (overflows << 16)) << shift;
}

/* 0x00133048, 0x7C bytes. GetTimerSystemTime: func_00132FF8 with interrupts off (inlined in
 * the original). */
u64 func_00133048(void)
{
    int was_on = func_00131EA0();
    u64 now = func_00132FF8();

    if (was_on) {
        func_00131EF0();
    }
    return now;
}

/* 0x001330C8, 0x70 bytes. iAllocTimerCounter: takes a free counter, clears it and gives it a
 * new key; returns its id or TIMER_ERR_NONE_FREE. */
int func_001330C8(void)
{
    TimerCounter *c = TS.free_list;

    if (c == 0) {
        return TIMER_ERR_NONE_FREE;
    }
    TS.used++;
    c->handler = 0;
    c->flags = 0;
    TS.free_list = c->next;
    c->count = 0;
    TS.generation++;
    c->key = ((TS.generation << 1) & 0x3FE) | 1;
    return (int)(((u32)c << 4) | c->key);
}

/* 0x00133138, 0x48 bytes. AllocTimerCounter: func_001330C8 with interrupts off. */
int func_00133138(void)
{
    int was_on = func_00131EA0();
    int id = func_001330C8();

    if (was_on) {
        func_00131EF0();
    }
    return id;
}

/* 0x00133180, 0xA0 bytes. iFreeTimerCounter: unschedules and frees a counter (not while its
 * own handler runs). */
int func_00133180(int id)
{
    TimerCounter *c = counter_of(id);

    if (!counter_valid(id, c)) {
        return TIMER_ERR_BAD_ID;
    }
    if (TS.running_id == id) {
        return TIMER_ERR_BUSY;
    }
    if (c->flags & COUNTER_SCHEDULED) {
        func_00132D18(c);
    }
    counter_release(c);
    return 0;
}

/* 0x00133220, 0x4C bytes. FreeTimerCounter: func_00133180 with interrupts off. */
int func_00133220(int id)
{
    int was_on = func_00131EA0();
    int r = func_00133180(id);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x00133270, 0x50 bytes. iGetTimerUsedUnusedCounters: counters in use and free (of 128). */
int func_00133270(int *used, int *unused)
{
    if (TS.intc_id < 0) {
        return TIMER_ERR_NOT_READY;
    }
    if (used != 0) {
        *used = TS.used;
    }
    if (unused != 0) {
        *unused = 0x80 - TS.used;
    }
    return 0;
}

/* 0x001332C0, 0x5C bytes. GetTimerUsedUnusedCounters: func_00133270 with interrupts off. */
int func_001332C0(int *used, int *unused)
{
    int was_on = func_00131EA0();
    int r = func_00133270(used, unused);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x00133320, 0xAC bytes. iStartTimerCounter: starts counting (returns 1 if it already was);
 * a counter with a handler joins the schedule. */
int func_00133320(int id)
{
    TimerCounter *c = counter_of(id);
    u64 now;

    if (!counter_valid(id, c)) {
        return TIMER_ERR_BAD_ID;
    }
    if (TS.running_id == id) {
        return TIMER_ERR_BUSY;
    }
    if (c->flags & COUNTER_COUNTING) {
        return 1;
    }
    now = func_00132FF8();
    c->base = now;
    c->flags |= COUNTER_COUNTING;
    if (c->flags & COUNTER_SCHEDULED) {
        func_00132C90(c);
        func_00132B00(now);
    }
    return 0;
}

/* 0x001333D0, 0x4C bytes. StartTimerCounter: func_00133320 with interrupts off. */
int func_001333D0(int id)
{
    int was_on = func_00131EA0();
    int r = func_00133320(id);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x00133420, 0xC4 bytes. iStopTimerCounter: stops counting (keeps the count; returns 1 if it
 * was counting, 0 if not) and leaves the schedule. */
int func_00133420(int id)
{
    TimerCounter *c = counter_of(id);
    u32 flags;
    u64 now;

    if (!counter_valid(id, c)) {
        return TIMER_ERR_BAD_ID;
    }
    if (TS.running_id == id) {
        return TIMER_ERR_BUSY;
    }
    if ((c->flags & COUNTER_COUNTING) == 0) {
        return 0;
    }
    now = func_00132FF8();
    flags = c->flags;
    c->count += now - c->base;
    c->flags = flags & ~COUNTER_COUNTING;
    if (flags & COUNTER_SCHEDULED) {
        func_00132D18(c);
        func_00132B00(now);
    }
    return 1;
}

/* 0x001334E8, 0x4C bytes. StopTimerCounter: func_00133420 with interrupts off. */
int func_001334E8(int id)
{
    int was_on = func_00131EA0();
    int r = func_00133420(id);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x00133538, 0xCC bytes. SetTimerCount: sets a counter's count (interrupts off) and returns
 * the old one, or -1 for a bad id or a running handler. */
u64 func_00133538(int id, u64 count)
{
    TimerCounter *c = counter_of(id);
    int was_on = func_00131EA0();
    u64 old;
    u64 now;
    u64 base;

    if (!counter_valid(id, c) || TS.running_id == id) {
        if (was_on) {
            func_00131EF0();
        }
        return (u64)-1;
    }
    old = c->count;
    if (c->flags & COUNTER_COUNTING) {
        now = func_00132FF8();
        base = c->base;
        c->count = count;
        c->base = now;
        old += now - base;
    } else {
        c->count = count;
    }
    if (was_on) {
        func_00131EF0();
    }
    return old;
}

/* 0x00133608, 0x48 bytes. iGetTimerBaseTime: system time at which a counting counter would
 * have read 0 (0 when stopped, -1 for a bad id). */
u64 func_00133608(int id)
{
    TimerCounter *c = counter_of(id);

    if (!counter_valid(id, c)) {
        return (u64)-1;
    }
    if (c->flags & COUNTER_COUNTING) {
        return c->base - c->count;
    }
    return 0;
}

/* 0x00133650, 0x4C bytes. GetTimerBaseTime: func_00133608 with interrupts off. */
u64 func_00133650(int id)
{
    int was_on = func_00131EA0();
    u64 r = func_00133608(id);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x001336A0, 0x6C bytes. iGetTimerCount: current count of a counter (-1 for a bad id). */
u64 func_001336A0(int id)
{
    TimerCounter *c = counter_of(id);
    u64 v;

    if (!counter_valid(id, c)) {
        return (u64)-1;
    }
    v = c->count;
    if (c->flags & COUNTER_COUNTING) {
        v += func_00132FF8() - c->base;
    }
    return v;
}

/* 0x00133710, 0x4C bytes. GetTimerCount: func_001336A0 with interrupts off. */
u64 func_00133710(int id)
{
    int was_on = func_00131EA0();
    u64 r = func_001336A0(id);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x00133760, 0xF4 bytes. iSetTimerHandler: sets (or with a null handler clears) the handler
 * called when the count reaches schedule; keeps the caller's $gp for it, reschedules and
 * reprograms the compare. */
int func_00133760(int id, u64 schedule, TimerHandler handler, void *arg)
{
    TimerCounter *c = counter_of(id);
    u32 flags;

    if (!counter_valid(id, c)) {
        return TIMER_ERR_BAD_ID;
    }
    if (TS.running_id == id) {
        return TIMER_ERR_BUSY;
    }
    flags = c->flags;
    if (flags & COUNTER_SCHEDULED) {
        func_00132D18(c);
        flags = c->flags;
    }
    c->handler = handler;
    if (handler == 0) {
        c->flags = flags & ~COUNTER_SCHEDULED;
    } else {
        c->schedule = schedule;
        c->flags = flags | COUNTER_SCHEDULED;
        c->gp = read_gp();
        c->arg = arg;
        if (c->flags & COUNTER_COUNTING) {
            func_00132C90(c);
        }
    }
    func_00132B00(func_00132FF8());
    return 0;
}

/* 0x00133858, 0x7C bytes. SetTimerHandler: func_00133760 with interrupts off. */
int func_00133858(int id, u64 schedule, TimerHandler handler, void *arg)
{
    int was_on = func_00131EA0();
    int r = func_00133760(id, schedule, handler, arg);

    if (was_on) {
        func_00131EF0();
    }
    return r;
}

/* 0x001338D8, 0xA8 bytes. TimerBusClock2USec: splits a bus clock count into seconds and
 * microseconds (either pointer may be null). */
void func_001338D8(u64 clock, int *sec, int *usec)
{
    int s = (int)func_00123A20(clock, BUS_CLOCK);
    u64 rest;

    if (sec != 0) {
        *sec = s;
    }
    if (usec != 0) {
        rest = clock - (u64)(u32)s * BUS_CLOCK;
        *usec = (int)func_00123A20(rest * 1000000, BUS_CLOCK);
    }
}

/* 0x00133980, 0x70 bytes. TimerUSec2BusClock: seconds + microseconds to bus clocks. */
u64 func_00133980(u32 sec, u32 usec)
{
    return (u64)sec * BUS_CLOCK + func_00123A20((u64)usec * BUS_CLOCK, 1000000);
}

/* 0x001339F0, 0x54 bytes. TimerBusClock2Freq: the frequency (Hz) of a period in bus clocks. */
float func_001339F0(u64 clock)
{
    float f;

    if ((s64)clock >= 0) {
        f = func_001245B0((s64)clock);
    } else {
        f = func_001245B0((s64)((clock >> 1) | (clock & 1)));
        f = f + f;
    }
    return 147456000.0f / f;
}

/* 0x00133A80, 0x4C bytes. Sets up the alarm pool: links the 64 alarms into the free list. */
int func_00133A80(void)
{
    int i;

    ALARM_FREE = ALARMS;
    for (i = 63; i >= 0; i--) {
        ALARMS[i].next = &ALARMS[i + 1];
    }
    ALARMS[63].next = 0;
    return 0;
}

/* 0x00133AD0, 0x5C bytes. Counter handler of every alarm: calls the alarm's handler with the
 * alarm id; when it returns 0 the alarm is freed and -1 frees the counter too. */
u64 func_00133AD0(int id, u64 schedule, u64 actual, TimerAlarm *a, void *pc)
{
    u64 r = a->handler((int)(((u32)a << 4) | (id & 0xFE) | 1), schedule, actual, a->arg, pc);

    if (r == 0) {
        alarm_release(a);
        return (u64)-1;
    }
    return r;
}

/* 0x00133B30, 0x12C bytes. SetTimerAlarm: takes an alarm and a counter, makes handler run
 * after clock bus clocks (then every returned clock); returns the alarm id
 * ((address << 4) | counter key bits | 1) or an error. */
int func_00133B30(u64 clock, TimerHandler handler, void *arg)
{
    TimerAlarm *a;
    int was_on;
    int cid;

    if (handler == 0) {
        return TIMER_ERR_INVAL;
    }
    was_on = func_00131EA0();
    a = ALARM_FREE;
    if (a != 0) {
        ALARM_FREE = a->next;
    }
    if (a == 0) {
        if (was_on) {
            func_00131EF0();
        }
        return TIMER_ERR_NONE_FREE;
    }
    cid = func_00133138();
    if (cid < 0) {
        alarm_release(a);
        if (was_on) {
            func_00131EF0();
        }
        return cid;
    }
    a->handler = handler;
    a->arg = arg;
    a->counter = cid;
    func_00133858(cid, clock, (TimerHandler)func_00133AD0, a);
    func_001333D0(cid);
    if (was_on) {
        func_00131EF0();
    }
    return (int)(((u32)a << 4) | (cid & 0xFE) | 1);
}

/* 0x00133C60, 0xF0 bytes. iSetTimerAlarm: func_00133B30 for interrupt context. */
int func_00133C60(u64 clock, TimerHandler handler, void *arg)
{
    TimerAlarm *a;
    int cid;

    if (handler == 0) {
        return TIMER_ERR_INVAL;
    }
    a = ALARM_FREE;
    if (a != 0) {
        ALARM_FREE = a->next;
    }
    if (a == 0) {
        return TIMER_ERR_NONE_FREE;
    }
    cid = func_001330C8();
    if (cid < 0) {
        alarm_release(a);
        return cid;
    }
    a->handler = handler;
    a->arg = arg;
    a->counter = cid;
    func_00133760(cid, clock, (TimerHandler)func_00133AD0, a);
    func_00133320(cid);
    return (int)(((u32)a << 4) | (cid & 0xFE) | 1);
}

/* 0x00133D50, 0xA8 bytes. ReleaseTimerAlarm: frees an alarm and its counter (interrupts off). */
int func_00133D50(int id)
{
    TimerAlarm *a = (TimerAlarm *)(((u32)id >> 8) << 4);
    int was_on = func_00131EA0();

    if (id < 0 || ((id ^ a->counter) & 0xFF) != 0) {
        if (was_on) {
            func_00131EF0();
        }
        return TIMER_ERR_BAD_ID;
    }
    func_00133220(a->counter);
    alarm_release(a);
    if (was_on) {
        func_00131EF0();
    }
    return 0;
}

/* 0x00133DF8, 0x78 bytes. iReleaseTimerAlarm: frees an alarm whose counter could be freed. */
int func_00133DF8(int id)
{
    TimerAlarm *a = (TimerAlarm *)(((u32)id >> 8) << 4);
    int r;

    if (id < 0 || ((id ^ a->counter) & 0xFF) != 0) {
        return TIMER_ERR_BAD_ID;
    }
    r = func_00133180(a->counter);
    if (r == 0) {
        alarm_release(a);
    }
    return r;
}

/* ---- callback table ---- */

/* 0x00133E70, 0x24 bytes. Clears the callback tables: no game table, built-in entries empty. */
void func_00133E70(void)
{
    TS.table = 0;
    TS.table_count = 0;
    func_0011ED38(DEFAULT_TABLE, 0, 0x200);
}

/* 0x00133F18, 0xB8 bytes. Sets callback entry index (bit 31 set = built-in table of 32) to
 * fn(arg, own) with the caller's $gp. */
int func_00133F18(int index, void (*fn)(void *, void *), void *own)
{
    TableEntry *table;
    TableEntry *e;
    u32 n;
    int was_on;

    if (index < 0) {
        index &= 0x7FFFFFFF;
        table = DEFAULT_TABLE;
        n = 32;
    } else {
        table = TS.table;
        n = TS.table_count;
    }
    if ((u32)index >= n) {
        return TABLE_ERR_RANGE;
    }
    was_on = func_00131EA0();
    e = &table[index];
    e->fn = fn;
    e->own = own;
    e->gp = read_gp();
    if (was_on) {
        func_00131EF0();
    }
    return 0;
}

/* 0x00134028, 0xA8 bytes. Calls every set entry of the built-in (use_default != 0) or game
 * table as fn(arg, own) with its $gp, then restores $gp. (The original returns the last $gp
 * used in v0; no caller reads it.) */
void func_00134028(int use_default, void *arg)
{
    TableEntry *e;
    int n;
    u32 saved = read_gp();

    if (use_default != 0) {
        e = DEFAULT_TABLE;
        n = 32;
    } else {
        e = TS.table;
        n = (int)TS.table_count;
    }
    for (; n > 0; n--, e++) {
        if (e->fn != 0) {
            write_gp(e->gp);
            e->fn(arg, e->own);
        }
    }
    write_gp(saved);
}

/* ---- libm (soft-float doubles as bit patterns) ---- */

#define D_ADD(a, b) func_00124E58((a), (b))
#define D_SUB(a, b) func_00124EB0((a), (b))
#define D_MUL(a, b) func_00124F18((a), (b))
#define D_DIV(a, b) func_001251A0((a), (b))
#define D_CMP(a, b) func_00125400((a), (b))

#define D_HI(x) ((int)((x) >> 32))
#define D_LO(x) ((u32)(x))
#define D_HIGH_ONLY(x) ((x) & 0xFFFFFFFF00000000ULL)       /* SET_LOW_WORD(x, 0) */
#define D_MAKE(hi, lo) (((u64)(u32)(hi) << 32) | (u32)(lo))

#define D_ZERO 0x0000000000000000ULL
#define D_ONE 0x3FF0000000000000ULL
#define D_MONE 0xBFF0000000000000ULL
#define D_HALF 0x3FE0000000000000ULL
#define D_QUARTER 0x3FD0000000000000ULL
#define D_TWO 0x4000000000000000ULL
#define D_THREE 0x4008000000000000ULL
#define D_TWO53 0x4340000000000000ULL

/* pow constants (addresses in the original). */
#define POW_HUGE_SQ 0x7FEFFFFFFFFFFFFFULL   /* 0x423CE0 huge * huge as folded: DBL_MAX */
#define POW_HUGE 0x7E37E43C8800759BULL      /* 0x423CE8 1.0e300 */
#define POW_TINY 0x01A56E1FC2F8F358ULL      /* 0x423CF0 1.0e-300 */
#define POW_THIRD 0x3FD5555555555555ULL     /* 0x423CF8 0.333... */
#define POW_IVLN2_H 0x3FF715475FFFFFFFULL   /* 0x423D00 */
#define POW_IVLN2_L 0x3E54AE0BF85DDF44ULL   /* 0x423D08 */
#define POW_IVLN2 0x3FF71547652B82FDULL     /* 0x423D10 1/ln2 */
#define POW_L6 0x3FCA7E284A454EEFULL        /* 0x423D18 */
#define POW_L5 0x3FCD864A93C9DB64ULL        /* 0x423D20 */
#define POW_L4 0x3FD17460A91D4100ULL        /* 0x423D28 */
#define POW_L3 0x3FD55555518F264CULL        /* 0x423D30 */
#define POW_L2 0x3FDB6DB6DB6FABFFULL        /* 0x423D38 */
#define POW_L1 0x3FE3333333333302ULL        /* 0x423D40 */
#define POW_CP_H 0x3FEEC709DFFFFFFFULL      /* 0x423D48 */
#define POW_CP_L 0xBE3E2FE0145B01F4ULL      /* 0x423D50 */
#define POW_CP 0x3FEEC709DC3A03FDULL        /* 0x423D58 2/(3 ln2) */
#define POW_OVT 0x3C971547652B82FEULL       /* 0x423D60 */
#define POW_LG2_H 0x3FE62E4300000000ULL     /* 0x423D68 */
#define POW_LG2 0x3FE62E42FEFA39EFULL       /* 0x423D70 ln2 */
#define POW_LG2_L 0xBE205C610CA86C38ULL     /* 0x423D78 */
#define POW_P5 0x3E66376972BEA4D0ULL        /* 0x423D80 */
#define POW_P4 0xBEBBBD41C5D26BF1ULL        /* 0x423D88 */
#define POW_P3 0x3F11566AAF25DE2BULL        /* 0x423D90 */
#define POW_P2 0xBF66C16C16BEBD92ULL        /* 0x423D98 */
#define POW_P1 0x3FC555555555553EULL        /* 0x423DA0 */

static const u64 pow_bp[2] = { 0x3FF0000000000000ULL, 0x3FF8000000000000ULL };   /* 0x423BD8 */
static const u64 pow_dp_h[2] = { 0x0000000000000000ULL, 0x3FE2B8033FFFFFFFULL }; /* 0x423BE8 */
static const u64 pow_dp_l[2] = { 0x0000000000000000ULL, 0x3E4CFDEB43CFD005ULL }; /* 0x423BF8 */

/* scalbn on a double bit pattern. */
static u64 scalbn_bits(u64 x, int n)
{
    union {
        double d;
        u64 u;
    } v;

    v.u = x;
    v.d = func_001200E0(v.d, n);
    return v.u;
}

/* 0x001340D0, 0xF4C bytes. __ieee754_pow (fdlibm): x ** y on soft-float doubles. Special cases
 * first (y = 0, NaNs, y = +-inf, +-1, 2, 0.5, x = 0 / inf / 1, x < 0 with non-integer y), then
 * log2(x) in two parts, times y, and 2 ** result with over/underflow checks. As in this fdlibm
 * build, the |y| > 2^31 path uses x - 1 (not |x| - 1). */
u64 func_001340D0(u64 x, u64 y)
{
    int hx = D_HI(x);
    int hy = D_HI(y);
    u32 lx = D_LO(x);
    u32 ly = D_LO(y);
    int ix = hx & 0x7FFFFFFF;
    int iy = hy & 0x7FFFFFFF;
    int yisint;
    int neg;
    int k;
    int n;
    int i;
    int j;
    u32 uj;
    u64 ax, z, s, t, t1, t2, u, v, w;
    u64 ss, s2, s_h, s_l, t_h, t_l, r;
    u64 p_h, p_l, z_h, z_l, y1;

    /* y == 0: x ** 0 = 1 */
    if ((iy | ly) == 0) {
        return D_ONE;
    }
    /* NaN operands */
    if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000
        || (iy == 0x7FF00000 && ly != 0)) {
        return D_ADD(x, y);
    }

    /* x < 0: yisint = 0 (not an integer), 1 (odd) or 2 (even) */
    yisint = 0;
    if (hx < 0) {
        if (iy > 0x433FFFFF) {
            yisint = 2;
        } else if (iy > 0x3FEFFFFF) {
            k = (iy >> 20) - 0x3FF;
            if (k > 20) {
                uj = ly >> (52 - k);
                if ((uj << (52 - k)) == ly) {
                    yisint = 2 - (int)(uj & 1);
                }
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) {
                    yisint = 2 - (j & 1);
                }
            }
        }
    }

    /* special y */
    if (ly == 0) {
        if (iy == 0x7FF00000) {
            if (((ix - 0x3FF00000) | lx) == 0) {
                return D_SUB(y, y);
            }
            if (ix > 0x3FEFFFFF) {
                return hy >= 0 ? y : D_ZERO;
            }
            return hy < 0 ? D_SUB(D_ZERO, y) : D_ZERO;
        }
        if (iy == 0x3FF00000) {
            if (hy < 0) {
                return D_DIV(D_ONE, x);
            }
            return x;
        }
        if (hy == 0x40000000) {
            return D_MUL(x, x);
        }
        if (hy == 0x3FE00000 && hx >= 0) {
            return func_00135020(x);
        }
    }

    /* special x: +-0, +-inf, +-1 */
    ax = func_001367E8(x);
    if (lx == 0 && (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000)) {
        z = ax;
        if (hy < 0) {
            z = D_DIV(D_ONE, z);
        }
        if (hx < 0) {
            if (((ix - 0x3FF00000) | yisint) == 0) {
                z = D_SUB(z, z);
                z = D_DIV(z, z);
            } else if (yisint == 1) {
                z = D_SUB(D_ZERO, z);
            }
        }
        return z;
    }

    /* (x < 0) ** non-integer is NaN */
    neg = (int)((u32)hx >> 31);
    if (((neg - 1) | yisint) == 0) {
        z = D_SUB(x, x);
        return D_DIV(z, z);
    }

    if (iy > 0x41E00000) {
        /* |y| > 2^31 */
        if (iy > 0x43F00000) {
            if (ix <= 0x3FEFFFFF) {
                return hy < 0 ? POW_HUGE_SQ : D_ZERO;
            }
            return hy > 0 ? POW_HUGE_SQ : D_ZERO;
        }
        if (ix < 0x3FEFFFFF) {
            return hy < 0 ? POW_HUGE_SQ : D_ZERO;
        }
        if (ix > 0x3FF00000) {
            return hy > 0 ? POW_HUGE_SQ : D_ZERO;
        }
        /* log2(x) for x close to 1 */
        t = D_SUB(x, D_ONE);
        w = D_MUL(D_MUL(t, t), D_SUB(D_HALF, D_MUL(t, D_SUB(POW_THIRD, D_MUL(t, D_QUARTER)))));
        u = D_MUL(t, POW_IVLN2_H);
        v = D_SUB(D_MUL(t, POW_IVLN2_L), D_MUL(w, POW_IVLN2));
        t1 = D_HIGH_ONLY(D_ADD(u, v));
        t2 = D_SUB(v, D_SUB(t1, u));
    } else {
        n = 0;
        if (ix < 0x00100000) {
            /* subnormal x */
            ax = D_MUL(ax, D_TWO53);
            n -= 53;
            ix = D_HI(ax);
        }
        n += (ix >> 20) - 0x3FF;
        j = ix & 0x000FFFFF;
        ix = j | 0x3FF00000;
        if (j <= 0x3988E) {
            k = 0;          /* |x| < sqrt(3/2) */
        } else if (j < 0xBB67A) {
            k = 1;          /* |x| < sqrt(3) */
        } else {
            k = 0;
            n += 1;
            ix -= 0x00100000;
        }
        ax = D_MAKE(ix, D_LO(ax));

        /* ss = (x - 1) / (x + 1) or (x - 1.5) / (x + 1.5) */
        u = D_SUB(ax, pow_bp[k]);
        v = D_DIV(D_ONE, D_ADD(ax, pow_bp[k]));
        ss = D_MUL(u, v);
        s_h = D_HIGH_ONLY(ss);
        t_h = D_MAKE(((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18), 0);
        t_l = D_SUB(ax, D_SUB(t_h, pow_bp[k]));
        s_l = D_MUL(v, D_SUB(D_SUB(u, D_MUL(s_h, t_h)), D_MUL(s_h, t_l)));

        /* log(ax) */
        s2 = D_MUL(ss, ss);
        r = D_MUL(s2, POW_L6);
        r = D_MUL(s2, D_ADD(r, POW_L5));
        r = D_MUL(s2, D_ADD(r, POW_L4));
        r = D_MUL(s2, D_ADD(r, POW_L3));
        r = D_MUL(s2, D_ADD(r, POW_L2));
        r = D_MUL(D_MUL(s2, s2), D_ADD(r, POW_L1));
        r = D_ADD(r, D_MUL(s_l, D_ADD(s_h, ss)));
        s2 = D_MUL(s_h, s_h);
        t_h = D_HIGH_ONLY(D_ADD(D_ADD(s2, D_THREE), r));
        t_l = D_SUB(r, D_SUB(D_SUB(t_h, D_THREE), s2));

        /* u + v = ss * (1 + ...) */
        u = D_MUL(s_h, t_h);
        v = D_ADD(D_MUL(s_l, t_h), D_MUL(t_l, ss));

        /* 2 / (3 log2) * (ss + ...) */
        p_h = D_HIGH_ONLY(D_ADD(u, v));
        p_l = D_SUB(v, D_SUB(p_h, u));
        z_h = D_MUL(p_h, POW_CP_H);
        z_l = D_ADD(D_ADD(D_MUL(p_h, POW_CP_L), D_MUL(p_l, POW_CP)), pow_dp_l[k]);

        /* log2(ax) = n + dp_h + z_h + z_l */
        t = func_00125450(n);
        t1 = D_HIGH_ONLY(D_ADD(D_ADD(D_ADD(z_h, z_l), pow_dp_h[k]), t));
        t2 = D_SUB(z_l, D_SUB(D_SUB(D_SUB(t1, t), pow_dp_h[k]), z_h));
    }

    /* sign of the result: -1 for (x < 0) ** odd integer */
    s = D_ONE;
    if (((neg - 1) | (yisint - 1)) == 0) {
        s = D_MONE;
    }

    /* split y into y1 + y2 and compute (y1 + y2) * (t1 + t2) */
    y1 = D_HIGH_ONLY(y);
    p_l = D_ADD(D_MUL(D_SUB(y, y1), t1), D_MUL(y, t2));
    p_h = D_MUL(y1, t1);
    z = D_ADD(p_l, p_h);
    j = D_HI(z);
    i = (int)D_LO(z);
    if (j >= 0x40900000) {
        /* z >= 1024 */
        if (((j - 0x40900000) | i) != 0 || D_CMP(D_ADD(p_l, POW_OVT), D_SUB(z, p_h)) > 0) {
            return D_MUL(D_MUL(s, POW_HUGE), POW_HUGE);
        }
    } else if ((j & 0x7FFFFFFF) >= 0x4090CC00) {
        /* z <= -1075 */
        if (((j - (int)0xC090CC00) | i) != 0 || D_CMP(p_l, D_SUB(z, p_h)) <= 0) {
            return D_MUL(D_MUL(s, POW_TINY), POW_TINY);
        }
    }

    /* 2 ** (p_h + p_l) */
    i = j & 0x7FFFFFFF;
    k = (i >> 20) - 0x3FF;
    n = 0;
    if (i > 0x3FE00000) {
        /* |z| > 0.5: n = [z + 0.5] */
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7FFFFFFF) >> 20) - 0x3FF;
        t = D_MAKE(n & ~(0x000FFFFF >> k), 0);
        n = ((n & 0x000FFFFF) | 0x00100000) >> (20 - k);
        if (j < 0) {
            n = -n;
        }
        p_h = D_SUB(p_h, t);
    }
    t = D_HIGH_ONLY(D_ADD(p_l, p_h));
    u = D_MUL(t, POW_LG2_H);
    v = D_ADD(D_MUL(D_SUB(p_l, D_SUB(t, p_h)), POW_LG2), D_MUL(t, POW_LG2_L));
    z = D_ADD(u, v);
    w = D_SUB(v, D_SUB(z, u));
    t = D_MUL(z, z);
    t1 = D_MUL(t, POW_P5);
    t1 = D_MUL(t, D_ADD(t1, POW_P4));
    t1 = D_MUL(t, D_ADD(t1, POW_P3));
    t1 = D_MUL(t, D_ADD(t1, POW_P2));
    t1 = D_MUL(t, D_ADD(t1, POW_P1));
    t1 = D_SUB(z, t1);
    r = D_SUB(D_DIV(D_MUL(z, t1), D_SUB(t1, D_TWO)), D_ADD(w, D_MUL(z, w)));
    z = D_SUB(D_ONE, D_SUB(r, z));
    j = D_HI(z) + (n << 20);
    if ((j >> 20) <= 0) {
        z = scalbn_bits(z, n);      /* subnormal result */
    } else {
        z = D_MAKE(j, D_LO(z));
    }
    return D_MUL(s, z);
}

/* 0x00135020, 0x31C bytes. __ieee754_sqrt (fdlibm): bit-by-bit square root of a soft-float
 * double (NaN for x < 0, x for +-0, x * x + x for inf / NaN). The rounding test uses
 * one - tiny and one + tiny, both folded to 1.0 by the original build. As in the original, a
 * subnormal x that needs no normalising shift ORs its whole low word in (shift by 0, not 32). */
u64 func_00135020(u64 x)
{
    int ix0 = D_HI(x);
    u32 ix1 = D_LO(x);
    int m;
    int i;
    int q;
    int s0;
    int t;
    u32 q1;
    u32 s1;
    u32 t1;
    u32 r;
    u64 z;

    /* inf and NaN */
    if ((ix0 & 0x7FF00000) == 0x7FF00000) {
        return D_ADD(D_MUL(x, x), x);
    }
    /* zero and negative */
    if (ix0 <= 0) {
        if (((ix0 & 0x7FFFFFFF) | ix1) == 0) {
            return x;
        }
        if (ix0 < 0) {
            z = D_SUB(x, x);
            return D_DIV(z, z);
        }
    }

    /* normalise x */
    m = ix0 >> 20;
    if (m == 0) {
        while (ix0 == 0) {
            m -= 21;
            ix0 |= ix1 >> 11;
            ix1 <<= 21;
        }
        for (i = 0; (ix0 & 0x00100000) == 0; i++) {
            ix0 <<= 1;
        }
        m -= i - 1;
        ix0 |= ix1 >> ((32 - i) & 31);
        ix1 <<= i;
    }
    m -= 1023;
    ix0 = (ix0 & 0x000FFFFF) | 0x00100000;
    if (m & 1) {
        ix0 += ix0 + (int)((ix1 & 0x80000000) >> 31);
        ix1 += ix1;
    }
    m >>= 1;

    /* generate sqrt(x) bit by bit */
    ix0 += ix0 + (int)((ix1 & 0x80000000) >> 31);
    ix1 += ix1;
    q = 0;
    q1 = 0;
    s0 = 0;
    s1 = 0;
    r = 0x00200000;
    while (r != 0) {
        t = s0 + (int)r;
        if (t <= ix0) {
            s0 = t + (int)r;
            ix0 -= t;
            q += (int)r;
        }
        ix0 += ix0 + (int)((ix1 & 0x80000000) >> 31);
        ix1 += ix1;
        r >>= 1;
    }
    r = 0x80000000;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1)) {
            s1 = t1 + r;
            if ((t1 & 0x80000000) == 0x80000000 && (s1 & 0x80000000) == 0) {
                s0 += 1;
            }
            ix0 -= t;
            if (ix1 < t1) {
                ix0 -= 1;
            }
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + (int)((ix1 & 0x80000000) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    /* rounding (z = one - tiny, then one + tiny: both 1.0 here) */
    if ((ix0 | (int)ix1) != 0) {
        if (D_CMP(D_ONE, D_ONE) >= 0) {
            if (q1 == 0xFFFFFFFF) {
                q1 = 0;
                q += 1;
            } else if (D_CMP(D_ONE, D_ONE) > 0) {
                if (q1 == 0xFFFFFFFE) {
                    q += 1;
                }
                q1 += 2;
            } else {
                q1 += q1 & 1;
            }
        }
    }
    ix0 = (q >> 1) + 0x3FE00000;
    ix1 = q1 >> 1;
    if (q & 1) {
        ix1 |= 0x80000000;
    }
    ix0 += m << 20;
    return D_MAKE(ix0, ix1);
}

static float float_of_bits(u32 b)
{
    union {
        u32 u;
        float f;
    } v;

    v.u = b;
    return v.f;
}

static u32 bits_of_float(float f)
{
    union {
        u32 u;
        float f;
    } v;

    v.f = f;
    return v.u;
}

#define F_PI 0x40490FDA         /* pi (and pi + tiny, folded) */
#define F_PI_O_2 0x3FC90FDA     /* pi / 2 (and pi/2 + tiny, pi/2 + 0.5 * pi_lo, folded) */
#define F_PI_LO 0x34222168      /* 1.5099578832e-07 */

/* 0x00135340, 0x1E0 bytes. __ieee754_atan2f (newlib, built without inf / NaN handling: exponent
 * 0 counts as zero, there is no NaN or infinity case): the angle of (x, y) in -pi..pi. */
float func_00135340(float y, float x)
{
    int hx = (int)bits_of_float(x);
    int hy = (int)bits_of_float(y);
    int ix = hx & 0x7FFFFFFF;
    int iy = hy & 0x7FFFFFFF;
    int m;
    int k;
    float z;

    if (hx == 0x3F800000) {
        return func_00136820(y);                /* x == 1.0 */
    }
    m = (int)((u32)hy >> 31) | ((hx >> 30) & 2);  /* 2 * sign(x) + sign(y) */

    /* y == 0 */
    if (iy <= 0x007FFFFF) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return float_of_bits(F_PI);
        case 3:
            return -float_of_bits(F_PI);
        }
    }
    /* x == 0 */
    if (ix <= 0x007FFFFF) {
        return hy < 0 ? -float_of_bits(F_PI_O_2) : float_of_bits(F_PI_O_2);
    }

    /* y / x */
    k = (iy - ix) >> 23;
    if (k > 60) {
        z = float_of_bits(F_PI_O_2);            /* |y / x| > 2^60 */
    } else if (hx < 0 && k < -60) {
        z = 0.0f;                               /* |y| / x < -2^60 */
    } else {
        z = func_00136820(func_00136B88(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1:
        return float_of_bits(bits_of_float(z) ^ 0x80000000);
    case 2:
        return float_of_bits(F_PI) - (z - float_of_bits(F_PI_LO));
    default:
        return (z - float_of_bits(F_PI_LO)) - float_of_bits(F_PI);
    }
}

#endif /* SW2E_PC */
