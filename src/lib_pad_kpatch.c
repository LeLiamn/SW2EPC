/*
 * lib_pad_kpatch.c - libpad RPC calls (act align, press mode, vref params, port/slot counts) and
 * libkernl kernel patch code (TLB scratchpad expansion, OSD config / ExecPS2 patch, timer 3 alarms).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * The kernel patch functions (0x00403D30 onwards) never run at their link address: libkernl copies
 * three blobs into kernel memory and installs them as syscalls (see lib_kernl_sif.c):
 *   0x00403B88 -> 0x80075000 (0x330 bytes, TLB patch, func_00131770),
 *   0x004041F8 -> 0x80074000 (0x7A8 bytes, OSD config patch, func_00132280),
 *   0x004049C0 -> 0x80076000 (0x740 bytes, timer 3 alarm patch, func_00132638).
 * Their code addresses kernel memory (0x8007xxxx, 0xB000xxxx = uncached hardware registers,
 * 0xBC000000 = IOP RAM) and calls other blob functions at their kernel addresses; calls to blob
 * functions outside this file go through those kernel addresses (K_CALL_* below).
 */

#define SW2E_FILE_LIB_PAD_KPATCH_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* ---------------------------------------------------------------------------------------------
 * libpad
 * ------------------------------------------------------------------------------------------- */

/* Other Sony library functions this code calls. */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
int func_00131EA0(void);                                    /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                                   /* EI */
u8 *func_00170FA0(int port, int slot, u8 *out);             /* libpad: the slot's DMA area (copied to out if not 0) */
int func_00171278(int port, int slot, int state);           /* libpad: sets the slot's request state */

/* our own functions, in address order */
int func_001718A8(int port, int slot, u8 *align);
int func_00171A30(int port, int slot, int mask);
int func_00171AE0(int port, int slot);
int func_00171B60(int port, int slot);
int func_00171C10(int port, int slot, u8 *params);
int func_00171CE0(void);
int func_00171D48(int port);
int func_00171DB0(void);
int func_00171E18(int a);
int func_00171E80(int on);

#define PAD_CLIENT      ((void *)0x00574AC0)                 /* pad command RPC client */
#define PAD_BUF         ((u32 *)0x00574D00)                  /* command send/receive buffer (0x80 bytes) */
#define PAD_BUF8        ((u8 *)0x00574D00)
#define PAD_GP          (*(u32 *)0x00574D80)                 /* $gp saved by func_00171E80 */
#define PAD_OPEN(p, s)  (*(int *)(0x00574B20 + (p) * 0x70 + (s) * 0x1C))   /* slot opened? */
#define PAD_FLAG_18     (*(int *)0x00406698)                 /* state set by command 0x18 */

#define REQ_FAILED      2                                    /* request state set after a failed command */

static u32 read_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

static void set_gp(u32 gp)
{
    __asm__ volatile("move $gp, %0" : : "r"(gp));
}

/* Sends the command in PAD_BUF to the pad module (function 1, waits). */
static int pad_rpc(void)
{
    return func_0012BD28(PAD_CLIENT, 1, 0, PAD_BUF, 0x80, PAD_BUF, 0x80, 0, 0);
}

/* 0x001718A8, 0xD8 bytes. scePadSetActAlign: sends command 8 with the 6 actuator alignment bytes
 * of (port, slot). Returns the module's answer (word 5); 1 also marks the slot's request as
 * failed. Returns 0 if the RPC fails. */
int func_001718A8(int port, int slot, u8 *align)
{
    int i;
    int r;

    PAD_BUF[0] = 8;
    PAD_BUF[1] = port;
    PAD_BUF[2] = slot;
    for (i = 0; i < 6; i++)
        PAD_BUF8[0xC + i] = align[i];
    if (pad_rpc() < 0)
        return 0;
    r = PAD_BUF[5];
    if (r == 1) {
        func_00171278(port, slot, REQ_FAILED);
        r = PAD_BUF[5];
    }
    return r;
}

/* 0x00171A30, 0xB0 bytes. scePadSetButtonInfo: sends command 10 with the pressure-sensitive
 * button mask of (port, slot). Returns the answer (word 4); 1 also marks the request as failed.
 * Returns 0 if the RPC fails. */
int func_00171A30(int port, int slot, int mask)
{
    int r;

    PAD_BUF[3] = mask;
    PAD_BUF[0] = 10;
    PAD_BUF[1] = port;
    PAD_BUF[2] = slot;
    if (pad_rpc() < 0)
        return 0;
    r = PAD_BUF[4];
    if (r == 1) {
        func_00171278(port, slot, REQ_FAILED);
        r = PAD_BUF[4];
    }
    return r;
}

/* 0x00171AE0, 0x80 bytes. scePadInfoPressMode: 1 when the opened slot's controller is in a
 * stable state (byte 0x72 == 1), reports at least 2 mode entries (byte 0x64) and supports
 * pressure mode (bit 1 of byte 0x66); 0 otherwise. */
int func_00171AE0(int port, int slot)
{
    u8 data[0x90];

    if (PAD_OPEN(port, slot) == 0)
        return 0;
    func_00170FA0(port, slot, data);
    if (data[0x72] != 1)
        return 0;
    if (data[0x64] < 2)
        return 0;
    if ((data[0x66] & 2) == 0)
        return 0;
    return 1;
}

/* 0x00171B60, 0x54 bytes. scePadEnterPressMode: button info 0xFFF (all buttons pressure
 * sensitive) on an opened slot; 0 if the slot is not open. */
int func_00171B60(int port, int slot)
{
    if (PAD_OPEN(port, slot) == 0)
        return 0;
    return func_00171A30(port, slot, 0xFFF);
}

/* 0x00171C10, 0xCC bytes. scePadSetVrefParam: sends command 11 with 12 parameter bytes for
 * (port, slot). Returns the answer (word 7); 1 also marks the request as failed. Returns 0 if
 * the RPC fails. */
int func_00171C10(int port, int slot, u8 *params)
{
    int i;
    int r;

    PAD_BUF[1] = port;
    PAD_BUF[0] = 11;
    PAD_BUF[2] = slot;
    for (i = 0; i < 12; i++)                                /* unaligned 8 + 4 byte copy */
        PAD_BUF8[0xC + i] = params[i];
    if (pad_rpc() < 0)
        return 0;
    r = PAD_BUF[7];
    if (r == 1) {
        func_00171278(port, slot, REQ_FAILED);
        r = PAD_BUF[7];
    }
    return r;
}

/* 0x00171CE0, 0x64 bytes. scePadGetPortMax: command 12, returns word 3 of the answer (0 if
 * the RPC fails). */
int func_00171CE0(void)
{
    PAD_BUF[0] = 12;
    if (pad_rpc() < 0)
        return 0;
    return PAD_BUF[3];
}

/* 0x00171D48, 0x68 bytes. scePadGetSlotMax: command 13 for a port, returns word 3 of the
 * answer (0 if the RPC fails). */
int func_00171D48(int port)
{
    PAD_BUF[0] = 13;
    PAD_BUF[1] = port;
    if (pad_rpc() < 0)
        return 0;
    return PAD_BUF[3];
}

/* 0x00171DB0, 0x64 bytes. scePadGetModVersion?: command 0x12, returns word 3 of the answer (0 if
 * the RPC fails). */
int func_00171DB0(void)
{
    PAD_BUF[0] = 0x12;
    if (pad_rpc() < 0)
        return 0;
    return PAD_BUF[3];
}

/* 0x00171E18, 0x68 bytes. Pad command 0x14 with one value (game calls it with 0 after the pad
 * set-up), returns word 2 of the answer (0 if the RPC fails). */
int func_00171E18(int a)
{
    PAD_BUF[0] = 0x14;
    PAD_BUF[1] = a;
    if (pad_rpc() < 0)
        return 0;
    return PAD_BUF[2];
}

/* 0x00171E80, 0x124 bytes. Pad command 0x18 on/off: with on == 0 clears the state and sends
 * 0x18(0) (retrying until the RPC goes through); otherwise sends 0x18(1) if it was off, then,
 * with interrupts disabled, saves the caller's $gp and stores `on` as the state. Returns the
 * previous state. */
int func_00171E80(int on)
{
    int old = PAD_FLAG_18;
    int was_on;

    if (on == 0) {
        PAD_BUF[0] = 0x18;
        PAD_FLAG_18 = 0;
        PAD_BUF[1] = 0;
        while (pad_rpc() < 0)
            ;
        return old;
    }
    if (old == 0) {
        PAD_BUF[0] = 0x18;
        PAD_BUF[1] = 1;
        while (pad_rpc() < 0)
            ;
    }
    was_on = func_00131EA0();
    PAD_GP = read_gp();
    PAD_FLAG_18 = on;
    if (was_on == 1)
        func_00131EF0();
    return old;
}

/* ---------------------------------------------------------------------------------------------
 * libkernl kernel patches (run in kernel mode at 0x8007xxxx)
 * ------------------------------------------------------------------------------------------- */

/* Blob functions outside this file, called at their kernel addresses. */
#define K_CALL_TLB_PROBE \
    ((int (*)(u32 hi, u32 *pagemask, u32 *lo0, u32 *lo1))0x80075158)   /* file 0x00403CE0: tlbp + tlbr */
#define K_CALL_UNWRAP \
    ((int (*)(int now, int t))0x80076038)                   /* file 0x004049F8: t < now ? t | 0x10000 : t */
#define K_CALL_SET_COMPARE \
    ((void (*)(int t))0x80076460)                           /* file 0x00404E20: T3_COMP = t, T3_MODE = 0x583 */
#define K_CALL_USER \
    ((void (*)(void *stub, void *handler, int id, int t, void *arg))0x80076680)   /* file 0x00405040 */

/* our own functions, in address order */
int func_00403D30(u32 page);
void func_004043E0(void);
void func_004045C0(void);
int func_00404690(u32 entry, u32 gp, int argc, u32 *argv);
int func_00404A18(int now, int key);
int func_00404B20(u32 time, void *handler, void *arg);
int func_00404C60(int id);
int func_00404E00(u32 time, void *handler, void *arg);
void func_00404E48(void);

static void k_sync(void)
{
    __asm__ volatile("sync");
}

static u32 cop0_wired(void)
{
    u32 v;

    __asm__ volatile("mfc0 %0, $6" : "=r"(v));
    return v;
}

static void cop0_set_wired(u32 v)
{
    __asm__ volatile("mtc0 %0, $6" : : "r"(v));
}

/* Writes TLB entry `index` (PageMask 0). */
static void tlb_write(u32 index, u32 hi, u32 lo0, u32 lo1)
{
    __asm__ volatile("mtc0 %0, $0" : : "r"(index));
    __asm__ volatile("mtc0 $0, $5");
    __asm__ volatile("mtc0 %0, $10" : : "r"(hi));
    __asm__ volatile("mtc0 %0, $2" : : "r"(lo0));
    __asm__ volatile("mtc0 %0, $3" : : "r"(lo1));
    k_sync();
    __asm__ volatile("tlbwi");
    k_sync();
}

#define SPR_EXT_VADDR   0x70004000                           /* 8 KB after the 16 KB scratchpad */

/* 0x00403D30, 0x130 bytes. ExpandScratchPad (TLB patch, syscall 0x59 at 0x800751A8): maps the
 * 8 KB at 0x70004000 to physical memory at `page` (4 KB aligned, 0 or >= 1 MB; else -1). Reuses
 * the entry already mapping 0x70004000, or takes a new wired entry. With page 0, unmaps (gives
 * the entry back) and returns 0. Returns the TLB index used. */
int func_00403D30(u32 page)
{
    u32 e[3];
    u32 lo0, lo1;
    int index;
    u32 wired;

    if ((page & 0xFFF) != 0 || page - 1 <= 0xFFFFE)
        return -1;
    index = K_CALL_TLB_PROBE(SPR_EXT_VADDR, &e[0], &e[1], &e[2]);
    if (index < 0) {
        if (page == 0)
            return 0;
        wired = cop0_wired();
        index = wired;
        cop0_set_wired(wired + 1);
        k_sync();
    } else if (page == 0) {
        /* unmap: park the entry on an unused kseg3 address and release it from the wired set */
        cop0_set_wired(cop0_wired() - 1);
        tlb_write(index, (index - 1) * 0x2000 + 0xE0010000, 0, 0);
        return 0;
    }
    lo0 = ((page & 0xFFFFF000) >> 6) | 0x1F;                 /* cacheable, dirty, valid, global */
    lo1 = (((page + 0x1000) & 0xFFFFF000) >> 6) | 0x1F;
    e[0] = 0;
    e[1] = lo0;
    e[2] = lo1;
    tlb_write(index, SPR_EXT_VADDR, lo0, lo1);
    return index;
}

/* OSD config patch (0x80074000) state. */
#define K_OSD_CONFIG    ((u8 *)0x80074700)                   /* 0x26 bytes of OSD config */
#define K_OSD_CONFIG64  (*(u64 *)0x80074700)
#define K_IOP_CONFIG    (*(volatile u32 *)0xBC0003C0)        /* IOP RAM: where the IOP keeps its copy */
#define K_FN(off)       (*(u32 *)(0x80074000 + (off)))       /* kernel function addresses found at install */

/* 0x004043E0, 0xC0 bytes. OSD config patch (0x800741E8): copies the 0x26 config bytes from the
 * IOP's copy (IOP RAM, pointer at IOP 0x3C0, data at +0xF) into 0x80074700 when the IOP has one;
 * then, when bits 6-8 of the first config word are 0, clears bits 40 and 42-47. */
void func_004043E0(void)
{
    u32 p = K_IOP_CONFIG;
    u8 *src;
    int i;

    if (p != 0) {
        src = (u8 *)(p + 0xBC000000 + 0xF);
        for (i = 0; i < 0x26; i++)
            K_OSD_CONFIG[i] = src[i];
    }
    if (((K_OSD_CONFIG64 >> 6) & 7) == 0)
        K_OSD_CONFIG64 &= 0xFFFF02FFFFFFFFFFull;
}

#define INTC_STAT       (*(volatile u32 *)0x1000F000)

/* 0x004045C0, 0xD0 bytes. OSD config patch (0x800743C8): waits for the next vblank start
 * (INTC bit 2, cleared before and after), then calls the kernel's reset routines found at
 * install: +0x760(), +0x764(1, 2, 1), +0x74C(0xDFFD), +0x750(), +0x75C(0x7F), +0x754(),
 * +0x758() (GS / interrupt / DMA reset?). */
void func_004045C0(void)
{
    INTC_STAT = 4;
    while ((INTC_STAT & 4) == 0)
        ;
    INTC_STAT = 4;
    ((void (*)(void))K_FN(0x760))();
    ((void (*)(int, int, int))K_FN(0x764))(1, 2, 1);
    ((void (*)(int))K_FN(0x74C))(0xDFFD);
    ((void (*)(void))K_FN(0x750))();
    ((void (*)(int))K_FN(0x75C))(0x7F);
    ((void (*)(void))K_FN(0x754))();
    ((void (*)(void))K_FN(0x758))();
}

#define K_THREAD_SIZE   0x4C                                 /* kernel thread control block */
#define K_THREADS       (K_FN(0x748))                        /* address of the TCB table */
#define K_THREAD(i)     ((u8 *)(K_THREADS + (i) * K_THREAD_SIZE))
#define K_ARGS_END      (K_FN(0x778))                        /* argument area cursor */

/* 0x00404690, 0x1E4 bytes. ExecPS2 replacement (OSD config patch, 0x80074498): stops and
 * deletes every other thread (dormant ones, status 0x10, are only deleted), resets kernel
 * state, waits for vblank and resets the hardware (func_004045C0), copies the arguments, then
 * makes the current thread start at `entry` with `gp`, argc and the argument area. Returns
 * `entry`. */
int func_00404690(u32 entry, u32 gp, int argc, u32 *argv)
{
    int cur = *(int *)K_FN(0x728);
    int i;
    int st;
    u32 cursor;
    u8 *t;

    ((void (*)(int))K_FN(0x730))(cur);
    ((void (*)(int, int))K_FN(0x734))(cur, 0);
    for (i = 1; i < 0x100; i++) {
        st = *(int *)(K_THREAD(i) + 8);
        if (st == 0 || i == cur)
            continue;
        if (st == 0x10) {
            ((void (*)(int))K_FN(0x740))(i);
        } else {
            ((void (*)(int))K_FN(0x744))(i);
            ((void (*)(int))K_FN(0x740))(i);
        }
    }
    ((void (*)(void))K_FN(0x73C))();
    ((void (*)(void))K_FN(0x738))();
    *(u32 *)K_FN(0x72C) = 0;
    func_004045C0();                                        /* called at 0x800743C8 */
    cursor = K_ARGS_END;
    for (i = 0; i < argc; i++)                              /* copies each argument string */
        cursor = ((u32 (*)(u32, u32))K_FN(0x770))(cursor, argv[i]);
    t = K_THREAD(cur);
    *(u32 *)(t + 0x38) = K_ARGS_END;
    *(int *)(t + 0x34) = argc;
    *(u32 *)(t + 0x0C) = entry;
    *(u32 *)(t + 0x30) = entry;
    *(u32 *)(t + 0x14) = gp;
    *(u16 *)(t + 0x1A) = 0;
    *(u16 *)(t + 0x18) = 0;
    *(u32 *)(t + 0x24) = 0;
    *(u32 *)(t + 0x1C) = 0;
    *(u32 *)(t + 0x20) = 0;
    ((void (*)(void))K_FN(0x76C))();
    ((void (*)(void))K_FN(0x768))();
    return entry;
}

/* Timer 3 alarm patch (0x80076000) state: alarms sorted by due time. */
typedef struct {
    u16 target;                                             /* due timer 3 count */
    u16 start;                                              /* timer 3 count when set */
    int id;
    void *handler;
    void *arg;
    u32 gp;                                                 /* caller's $gp */
} KAlarm;                                                   /* 0x14 bytes */

#define K_ALARM_COUNT   (*(int *)0x80076700)
#define K_ALARM_MASK    (*(u64 *)0x80076708)                 /* ids in use, one bit each */
#define K_ALARMS        ((KAlarm *)0x80076740)               /* up to 64 */
#define T3_COUNT        (*(volatile u32 *)0xB0001800)
#define T3_MODE         (*(volatile u32 *)0xB0001810)
#define T3_COMP         (*(volatile u32 *)0xB0001820)
#define K_USER_STUB     ((void *)0x00082000)                 /* 0x28-byte user mode call stub */

/* 0x00404A18, 0x104 bytes. Alarm patch (0x80076058): finds where an alarm due at `key` goes
 * (before the first alarm due later, times unwrapped from `now`), moves the alarms from there
 * one place up, and returns that position (the count when it goes last). */
int func_00404A18(int now, int key)
{
    int i;
    int j;

    for (i = 0; i < K_ALARM_COUNT; i++) {
        if (key < K_CALL_UNWRAP(now, K_ALARMS[i].target)) {
            for (j = K_ALARM_COUNT - 1; j >= i; j--)
                K_ALARMS[j + 1] = K_ALARMS[j];
            return i;
        }
    }
    return i;
}

/* 0x00404B20, 0x13C bytes. SetAlarm (alarm patch, 0x80076160): adds an alarm calling
 * handler(id, due count, arg) after `time` timer 3 ticks: takes a free id (64 at most), inserts
 * the record in due order with the caller's $gp, and programs the compare for the first alarm.
 * Returns the id, or -1 if none is free. */
int func_00404B20(u32 time, void *handler, void *arg)
{
    int now = T3_COUNT;
    int key = (time & 0xFFFF) + now;
    int id;
    int i;
    u32 gp;
    KAlarm *a;

    if (K_ALARM_COUNT >= 0x40)
        return -1;
    for (id = 0; id < 0x40; id++) {
        if (((K_ALARM_MASK >> id) & 1) == 0) {
            K_ALARM_MASK |= (u64)1 << id;
            break;
        }
    }
    if (id >= 0x40)
        id = -1;
    if (id < 0)
        return id;
    gp = read_gp();
    i = func_00404A18(now, key);                            /* called at 0x80076058 */
    a = &K_ALARMS[i];
    a->start = now;
    a->target = key;
    a->id = id;
    a->gp = gp;
    a->handler = handler;
    a->arg = arg;
    K_ALARM_COUNT++;
    K_CALL_SET_COMPARE(K_ALARMS[0].target);
    return a->id;
}

/* 0x00404C60, 0x1A0 bytes. ReleaseAlarm (alarm patch): removes alarm `id`, frees the id,
 * reprograms the compare when it was the first (stops timer 3 interrupts when none is left).
 * Returns the ticks since the alarm was set, -1 if there is no such alarm or if it is the
 * alarm whose interrupt is pending right now. */
int func_00404C60(int id)
{
    int r = -1;
    int i;
    int j;
    u16 start;

    for (i = 0; i < K_ALARM_COUNT; i++) {
        if (K_ALARMS[i].id != id)
            continue;
        if (K_ALARMS[i].target == T3_COMP && (INTC_STAT & 0x1000) != 0)
            return -1;                                      /* firing now (no sync on this path) */
        start = K_ALARMS[i].start;
        for (j = i; j < K_ALARM_COUNT - 1; j++)
            K_ALARMS[j] = K_ALARMS[j + 1];
        K_ALARM_MASK &= ~((u64)1 << id);
        K_ALARM_COUNT--;
        if (i == 0)
            K_CALL_SET_COMPARE(K_ALARMS[0].target);
        if (K_ALARM_COUNT == 0)
            T3_MODE = 0x83;
        r = K_CALL_UNWRAP(start, T3_COUNT) - start;
        break;
    }
    k_sync();
    return r;
}

/* 0x00404E00, 0x20 bytes. Alarm patch (0x80076440): func_00404B20 with a 16-bit time, then a
 * sync; returns its result (syscall entry of SetAlarm?). */
int func_00404E00(u32 time, void *handler, void *arg)
{
    int r = func_00404B20(time & 0xFFFF, handler, arg);     /* called at 0x80076160 */

    k_sync();
    return r;
}

/* 0x00404E48, 0x1E0 bytes. Timer 3 compare interrupt handler (alarm patch): first moves the
 * compare to the first alarm due at another count than the first one; then removes every alarm
 * due at the first alarm's count and calls each handler(id, due count, arg) in user mode through
 * the stub at 0x82000, with the alarm's $gp; finally programs the compare for the next alarm (or
 * sets timer 3 mode 0x483 when none is left) and re-enables interrupts. */
void func_00404E48(void)
{
    KAlarm a;
    int i;
    u32 saved;

    for (i = 0; i < K_ALARM_COUNT; i++) {
        if (K_ALARMS[i].target != K_ALARMS[0].target) {
            K_CALL_SET_COMPARE(K_ALARMS[i].target);
            break;
        }
    }
    for (;;) {
        a = K_ALARMS[0];
        K_ALARM_COUNT--;
        for (i = 0; i < K_ALARM_COUNT; i++)
            K_ALARMS[i] = K_ALARMS[i + 1];
        saved = read_gp();
        set_gp(a.gp);
        K_ALARM_MASK &= ~((u64)1 << a.id);
        K_CALL_USER(K_USER_STUB, a.handler, a.id, a.target, a.arg);
        set_gp(saved);
        if (K_ALARM_COUNT <= 0 || a.target != K_ALARMS[0].target)
            break;
    }
    if (K_ALARM_COUNT > 0)
        K_CALL_SET_COMPARE(K_ALARMS[0].target);
    else
        T3_MODE = 0x483;
    k_sync();
    __asm__ volatile("ei");
}

#endif /* SW2E_PC */
