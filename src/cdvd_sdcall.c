/*
 * cdvd_sdcall.c - sd_call.c (EE client of the IOP sound driver RPC), small bit-field and default
 * set-up helpers, and libcdvd (disc commands, streaming reads, callbacks).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_CDVD_SDCALL_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* A semaphore's parameters (ee_sema_t). */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam;

/* EE kernel calls. */
int CreateSema(SemaParam *p);
int DeleteSema(int sema);
int WaitSema(int sema);
int PollSema(int sema);
int SignalSema(int sema);
int iSignalSema(int sema);
void ExitDeleteThread(void);
void FlushCache(int mode);

/* Other Sony library functions this code calls. */
int func_0010CFC8(int sema, int mode);                      /* sd_call: take the lock (wait or poll by mode)? */
int func_00113560(int a, u32 voice);                        /* sd_call: voice state query? */
void func_00113760(int a, u32 voice);                       /* sd_call: voice stop? */
void func_00112388(void *param);                            /* sd_call: RPC end callback */
void func_0011ED38(void *p, int value, int size);           /* memset */
void func_0011FF40(const char *fmt, ...);                   /* printf */
int func_0011AD90(u32 lsn, u32 sectors, void *buffer, int cmd, void *mode);   /* sceCdStream: result = error << 16 | sectors done */
int func_0012AAC8(const char *fmt, ...);                    /* scePrintf */
void func_0012AF28(u32 cmd, void (*handler)(void *, void *), void *data);   /* sceSifAddCmdHandler */
void func_0012AFA0(u32 cmd);                                /* sceSifRemoveCmdHandler */
void func_0012B2F0(void *addr, int size);                   /* data cache write-back of a range */
void func_0012B3A0(int mode);                               /* sceSifInitRpc */
int func_0012BB48(void *client, u32 rpc_id, int mode);      /* sceSifBindRpc */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
int func_0012BF28(void *client);                            /* sceSifCheckStatRpc */
void func_00128E58(int usec);                               /* short wait */
int func_00131EA0(void);                                    /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                                   /* EI */
void func_00119110(void *param);                            /* libcdvd: sceCdRead end callback */

/* our own functions, in address order */
int func_00113810(int mode, u32 voice, int a, int b, int c, int d);
int func_00113940(int mode, u32 voice, int a, int b, int c, int d, int e, int f, u8 kind, u8 now);
int func_00113B88(int mode, u32 voice, u32 a, u32 b, int c, u32 d, int e, u32 f);
int func_00113CF0(int mode);
int func_00113D70(int mode, int count);
int func_00113E38(int mode, int fno);
int func_00113EE8(int mode);
int func_00113F40(void);
int func_00114030(int mode, u32 voice, int a, int b);
int func_00114118(int mode, u32 voice);
u32 func_001141C8(int value, int shift, int bits);
void func_001141E0(u8 *base, int offset, int shift, int bits, u32 value);
void func_00114240(u8 *p);
void func_00114410(u8 *p);
void func_00114890(u8 *p);
int func_00118E98(int (*callback)(int));
void func_00118F00(int *reason);
void func_00118FA0(void);
void func_001191C8(void);
void func_001192B0(void);
int func_00119350(void (*callback)(void *), void *arg);
void func_001193D0(void *a, void *b);
int func_00119428(void);
int func_001194A0(u8 *file, const char *name, int layer);
int func_001197A0(u8 *file, const char *name);
int func_001197C0(int cmd);
int func_00119918(void);
int func_001199B0(int mode);
int func_00119A50(int mode);
int func_00119AC0(int cmd);
int func_00119CC8(int mode);
int func_00119FB0(int mode);
int func_0011A1C8(int mode);
int func_0011A3E8(u32 lsn, u32 sectors, void *buffer, u8 *mode);
int func_0011A5C8(u32 lsn, u32 sectors, void *buffer, u8 *mode);
int func_0011A720(void);
int func_0011A7D0(void);
int func_0011A868(void);
int func_0011A920(int media);
int func_0011A9F0(void);
int func_0011AA18(u32 bufmax, u32 bankmax, void *iop_buffer);
int func_0011AA48(u32 lsn, void *mode);
int func_0011AA80(u32 lsn);
int func_0011AAB0(u32 lsn);
int func_0011AAE0(void);
u32 func_0011AB18(u32 sectors, u8 *buffer, int mode, u32 *error);

/* ---- sd_call.c state ---- */
#define SD_READY        (*(volatile int *)0x0045CC40)   /* RPC client bound (set elsewhere)? */
#define SD_SEMA         (*(volatile int *)0x0045CC48)   /* lock around RPC calls */
#define SD_STATE        (*(volatile int *)0x0045CC4C)   /* 1 = driver started */
#define SD_COUNT        (*(volatile int *)0x0045CC50)   /* number of voices/ports opened */
#define SD_FLAG         (*(volatile u8 *)0x0045CC54)
#define SD_CLIENT       ((u8 *)0x00560EF8)              /* SifRpcClientData */
#define SD_RECORDS      ((int *)0x00560F20)             /* 4 records of 4 ints */
#define SD_BUFFER       ((int *)0x004011C0)             /* send/receive buffer, 0x200 bytes */
#define SD_USE_CALLBACK (*(volatile int *)0x00401184)

/* ---- libcdvd state ---- */
#define CD_DEBUG        (*(volatile int *)0x00401690)   /* > 0: print traces */
#define CD_CB_THREAD    (*(volatile int *)0x00401694)   /* callback thread id (0 = none) */
#define CD_SCMD_CUR     (*(volatile int *)0x00401698)
#define CD_NCMD_CUR     (*(volatile int *)0x0040169C)
#define CD_CB_SEMA      (*(volatile int *)0x004016A0)
#define CD_POFF_BUSY    (*(volatile int *)0x004016A4)
#define CD_NCMD_SEMA    (*(volatile int *)0x004016A8)
#define CD_SCMD_SEMA    (*(volatile int *)0x004016AC)
#define CD_RCMD_SEMA    (*(volatile int *)0x004016B0)
#define CD_NCMD_BUSY    (*(volatile int *)0x004016B4)
#define CD_READ_FLAGS   (*(volatile int *)0x004016B8)   /* bit 0: skip the ready test, bit 1: no write-back */
#define CD_NCMD_BOUND   (*(volatile int *)0x004016BC)   /* < 0: not bound yet */
#define CD_OLD_READY    (*(volatile int *)0x004016C0)
#define CD_INIT_DONE    (*(volatile int *)0x004016C4)
#define CD_POFF_SET     (*(volatile int *)0x004016C8)
#define CD_SEARCH_BOUND (*(volatile int *)0x004016CC)
#define CD_READY_BOUND  (*(volatile int *)0x004016D0)
#define CD_SCMD_BOUND   (*(volatile int *)0x004016D4)
#define CD_INIT_BOUND   (*(volatile int *)0x004016D8)
#define CD_INIT_COUNT   (*(volatile int *)0x004016DC)
#define CD_CB_REASON    (*(volatile int *)0x004016E0)
#define CD_CB_LAST      (*(volatile int *)0x004016E4)
#define CD_CALLBACK     (*(int (* volatile *)(int))0x00563340)
#define CD_CALLBACK_GP  (*(volatile u32 *)0x00563344)
#define CD_POFF_FUNC    (*(void (* volatile *)(void *))0x00563348)
#define CD_POFF_GP      (*(volatile u32 *)0x0056334C)
#define CD_POFF_ARG     (*(void * volatile *)0x00563350)
#define CD_CB_THREAD2   (*(volatile int *)0x00563354)
#define CD_ST_ON        (*(volatile int *)0x00403238)   /* streaming started */

#define CD_NCMD_CLIENT   ((u8 *)0x00402850)
#define CD_SCMD_CLIENT   ((u8 *)0x00403200)
#define CD_SEARCH_CLIENT ((u8 *)0x00563540)
#define CD_INIT_CLIENT   ((u8 *)0x00563568)
#define CD_READY_CLIENT  ((u8 *)0x00563590)
#define CD_ST_MODE       ((void *)0x005635D8)
#define CD_RECV          ((int *)0x00402880)

#define UNCACHED(p) ((volatile int *)((u32)(p) | 0x20000000))

static void cd_delay(void)
{
    volatile int i;

    for (i = 0x100000; --i != -1;) {
    }
}

static u32 read_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

/* Calls f(arg) with $gp set to the value the callback's owner had. */
static void call_with_gp(void (*f)(int), int arg, u32 gp)
{
    u32 saved = read_gp();

    __asm__ volatile("move $gp, %0" : : "r"(gp));
    f(arg);
    __asm__ volatile("move $gp, %0" : : "r"(saved));
}

/* Binds an RPC client to a server, retrying (with a delay) until the server answers. */
static void cd_bind(u8 *client, u32 id, const char *error)
{
    for (;;) {
        if (func_0012BB48(client, id, 0) < 0) {
            if (CD_DEBUG > 0)
                func_0012AAC8(error);
            cd_delay();
            continue;
        }
        if (*(volatile int *)(client + 0x24) != 0)
            break;
        cd_delay();
    }
}

/* 0x00113810, 0x130 bytes. sd_call: sends command 1 for a voice (two values in -0x3FFF..0x3FFF and
 * two small flags); returns the driver's answer or a negative error. */
int func_00113810(int mode, u32 voice, int a, int b, int c, int d)
{
    signed char sc = (signed char)c;
    signed char sd = (signed char)d;
    int r;

    if (voice >= 4 || (u32)(a + 0x3FFF) >= 0x7FFF || (u32)(b + 0x3FFF) >= 0x7FFF
        || (u8)sc >= 2 || (u32)(sd - 1) >= 2)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)voice > SD_COUNT - 1)
        return -0x32;
    r = func_0010CFC8(SD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        SD_BUFFER[0] = voice;
        SD_BUFFER[1] = a;
        SD_BUFFER[2] = b;
        SD_BUFFER[3] = sc;
        SD_BUFFER[4] = sd;
        r = func_00113E38(mode, 1);
    }
    SignalSema(SD_SEMA);
    return r;
}

/* 0x00113940, 0x248 bytes. sd_call: command 8 for a voice: checks the range against the voice's
 * record (kind 1 or 2), optionally (now == 1) starts the data transfer first. */
int func_00113940(int mode, u32 voice, int a, int b, int c, int d, int e, int f, u8 kind, u8 now)
{
    int *rec;
    int r;

    if (voice >= 4 || b < 0 || c < 0 || d < 0 || e < 0 || f <= 0)
        return -0x33;
    if ((int)voice > SD_COUNT - 1)
        return -0x32;
    if (now >= 2 || (u8)(kind - 1) >= 2)
        return -0x33;
    rec = SD_RECORDS + voice * 4;
    if (kind == 2 && rec[0] == 0)
        return -0x32;
    if (SD_STATE != 1)
        return -0x35;
    if (kind == 2 && rec[2] < e)
        return -0x39;
    if (kind == 1 && rec[3] < e)
        return -0x39;
    if (now == 1) {
        if (kind == 1) {
            if ((u8)func_00113560(1, voice) == 1)
                func_00113760(1, voice);
            func_0010B7B8(1, a, c, rec[1], e);
        } else if (kind == 2) {
            func_0010B6E0(1, a, c, rec[0], d);   /* the 5th argument is d (t0 left from entry) */
        }
    }
    r = func_0010CFC8(SD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        SD_BUFFER[0] = voice;
        SD_BUFFER[3] = kind;
        SD_BUFFER[1] = e;
        SD_BUFFER[2] = f;
        r = func_00113E38(mode, 8);
    }
    SignalSema(SD_SEMA);
    return r;
}

/* 0x00113B88, 0x164 bytes. sd_call: command 7: sets a voice's record (buffers and sizes) and sends
 * it to the driver. */
int func_00113B88(int mode, u32 voice, u32 a, u32 b, int c, u32 d, int e, u32 f)
{
    int *rec;
    int r;

    if (voice >= 4 || a >= 2 || b >= 0x18 || d < 0x5010)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)voice > SD_COUNT - 1)
        return -0x32;
    if (f < 0x1000)
        return -0x33;
    rec = SD_RECORDS + voice * 4;
    rec[1] = d;
    rec[0] = c;
    rec[2] = e;
    rec[3] = f;
    r = func_0010CFC8(SD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        SD_BUFFER[0] = voice;
        SD_BUFFER[6] = e;
        SD_BUFFER[1] = a;
        SD_BUFFER[2] = b;
        SD_BUFFER[3] = d;
        SD_BUFFER[4] = c;
        SD_BUFFER[5] = f;
        r = func_00113E38(mode, 7);
    }
    SignalSema(SD_SEMA);
    return r;
}

/* 0x00113CF0, 0x7C bytes. sd_call: command 11 (stop the driver), then marks it stopped. */
int func_00113CF0(int mode)
{
    int r = func_0010CFC8(SD_SEMA, mode);

    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0)
        r = func_00113E38(mode, 11);
    SignalSema(SD_SEMA);
    SD_STATE = -1;
    SD_COUNT = 0;
    SD_FLAG = 0;
    return r;
}

/* 0x00113D70, 0x0C4 bytes. sd_call: command 10 (start the driver with 1-4 voices), clears the
 * voice records. */
int func_00113D70(int mode, int count)
{
    int r;

    if ((u32)(count - 1) >= 4)
        return -0x33;
    if (SD_STATE == 1)
        return -0x34;
    r = func_0010CFC8(SD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        SD_BUFFER[0] = count;
        r = func_00113E38(mode, 10);
    }
    SignalSema(SD_SEMA);
    if (r == 0)
        SD_STATE = 1;
    SD_COUNT = count;
    SD_FLAG = 0;
    func_0011ED38(SD_RECORDS, 0, 0x40);
    return r;
}

/* 0x00113E38, 0x0AC bytes. sd_call: calls RPC function fno with the 0x200-byte buffer; blocking
 * when (mode & 3) == 1 (then returns the buffer's first word), else asynchronous (returns 0). */
int func_00113E38(int mode, int fno)
{
    int m = mode & 3;
    int r = func_00113EE8(mode);

    if (r != 0)
        return r;
    r = func_0012BD28(SD_CLIENT, fno, m != 1, SD_BUFFER, 0x200, SD_BUFFER, 0x200,
                      SD_USE_CALLBACK != 0 ? func_00112388 : 0, SD_BUFFER);
    if (r == 0 && m != 1)
        return 0;
    return SD_BUFFER[0];
}

/* 0x00113EE8, 0x54 bytes. sd_call: checks that no RPC call is running (waits when mode & 1);
 * -10 when not bound, -1 when busy. */
int func_00113EE8(int mode)
{
    if (SD_READY == 0)
        return -10;
    for (;;) {
        if (func_0012BF28(SD_CLIENT) == 0)
            return 0;
        if ((mode & 1) == 0)
            return -1;
    }
}

/* 0x00113F40, 0xEC bytes. sd_call: binds the RPC client to the sound driver server (id
 * 0x4B534E4A), creates the lock semaphore. */
int func_00113F40(void)
{
    SemaParam s;
    volatile int i;

    for (;;) {
        if (func_0012BB48(SD_CLIENT, 0x4B534E4A, 0) < 0) {
            func_0011FF40("EE sd_call.c -- Error ee SifBindRpc\n");
            for (;;) {
            }
        }
        if (*(volatile int *)(SD_CLIENT + 0x24) != 0)
            break;
        for (i = 0xFFFB; i != -1; i -= 4) {
        }
    }
    s.init_count = 1;
    s.max_count = 1;
    s.option = 0;
    SD_SEMA = CreateSema(&s);
    FlushCache(0);
    return 0;
}

/* 0x00114030, 0x0E8 bytes. sd_call: command 3 for a voice with two values in -0x3FFF..0x3FFF. */
int func_00114030(int mode, u32 voice, int a, int b)
{
    int r;

    if (voice >= 4 || (u32)(a + 0x3FFF) >= 0x7FFF || (u32)(b + 0x3FFF) >= 0x7FFF)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)voice > SD_COUNT - 1)
        return -0x32;
    r = func_0010CFC8(SD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        SD_BUFFER[2] = b;
        SD_BUFFER[0] = voice;
        SD_BUFFER[1] = a;
        r = func_00113E38(mode, 3);
    }
    SignalSema(SD_SEMA);
    return r;
}

/* 0x00114118, 0x0AC bytes. sd_call: command 5 for a voice. */
int func_00114118(int mode, u32 voice)
{
    int r;

    if (voice >= 4)
        return -0x33;
    if (SD_STATE != 1)
        return -0x35;
    if ((int)voice > SD_COUNT - 1)
        return -0x32;
    r = func_0010CFC8(SD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        SD_BUFFER[0] = voice;
        r = func_00113E38(mode, 5);
    }
    SignalSema(SD_SEMA);
    return r;
}

/* 0x001141C8, 0x18 bytes. Reads a bit field: (value >> shift) & ((1 << bits) - 1). */
u32 func_001141C8(int value, int shift, int bits)
{
    return (u32)(value >> shift) & ((1u << bits) - 1);
}

/* 0x001141E0, 0x58 bytes. Writes a bit field of a byte at base + offset. */
void func_001141E0(u8 *base, int offset, int shift, int bits, u32 value)
{
    u8 *p = base + offset;
    int mask;

    if (shift == 0 && bits == 8) {
        *p = (u8)value;
        return;
    }
    mask = (signed char)((1 << bits) - 1);
    *p = (u8)((*p & ~(mask << shift)) | ((value & mask) << shift));
}

/* 0x00114240, 0x60 bytes, matching. Default values of a camera-like block at +0x40..+0x8C (up axis,
 * direction (0, 0, -1), colour 1/1/1, 340.0)? */
void func_00114240(u8 *p)
{
    float *f = (float *)(p + 0x40);

    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 1.0f;
    f[4] = 0.0f;
    f[5] = 0.0f;
    f[6] = 1.0f;
    f[7] = 0.0f;
    f[8] = 0.0f;
    f[9] = -1.0f;
    f[10] = 0.0f;
    f[11] = 0.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    f[15] = 0.0f;
    f[16] = 1.0f;
    f[17] = 1.0f;
    f[18] = 1.0f;
    f[19] = 340.0f;
}

/* 0x00114410, 0x60 bytes, matching. Default values of a 0x48-byte block (far value 1e9, two 0.7071
 * components). */
void func_00114410(u8 *p)
{
    float *f = (float *)p;

    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 1.0f;
    f[4] = 0.0f;
    f[5] = 0.0f;
    f[6] = 0.0f;
    f[7] = 0.0f;
    f[8] = 1.0f;
    f[9] = 1.0e9f;
    f[10] = 1.0f;
    f[11] = 1.0f;
    f[12] = 1.0f;
    f[16] = 0.0f;
    f[17] = 0.0f;
    f[14] = 0.70710677f;
    f[13] = 0.70710677f;
    f[15] = 1.0f;
}

/* 0x00114890, 0x3C bytes, matching. Default values of an 11-word block (two 0x1000 ints, two 0.7071
 * floats). */
void func_00114890(u8 *p)
{
    int *w = (int *)p;
    float *f = (float *)p;

    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[4] = 0;
    w[3] = 0;
    w[5] = 0x1000;
    f[7] = 0.70710677f;
    f[6] = 0.70710677f;
    w[8] = 0x1000;
    w[9] = 0;
    w[10] = 0;
}

/* 0x00118E98, 0x68 bytes. libcdvd sceCdCallback: sets the end-of-command callback (keeping the
 * caller's $gp), returns the previous one; 0 while an N command runs. */
int func_00118E98(int (*callback)(int))
{
    int (*old)(int);
    int was_on;

    if (func_001199B0(1) != 0)
        return 0;
    was_on = func_00131EA0();
    old = CD_CALLBACK;
    CD_CALLBACK = callback;
    CD_CALLBACK_GP = read_gp();
    if (was_on)
        func_00131EF0();
    return (int)old;
}

/* 0x00118F00, 0x0A0 bytes. libcdvd: RPC end callback of N commands: records the reason, frees the
 * N-command lock and wakes the callback thread (or clears the busy flag). */
void func_00118F00(int *reason)
{
    CD_CB_REASON = *reason;
    CD_CB_LAST = CD_CB_REASON;
    if (CD_CB_REASON == 11) {
        CD_CB_REASON = 0;
        CD_NCMD_BUSY = 0;
        return;
    }
    iSignalSema(CD_NCMD_SEMA);
    if (CD_CB_THREAD != 0 && CD_CALLBACK != 0)
        iSignalSema(CD_CB_SEMA);
    else
        CD_NCMD_BUSY = 0;
    CD_CB_REASON = 0;
}

/* 0x00118FA0, 0x0D0 bytes. libcdvd: callback thread: waits for the callback semaphore, calls the
 * user callback with the last reason (under its $gp); reason -1 ends the thread. */
void func_00118FA0(void)
{
    for (;;) {
        WaitSema(CD_CB_SEMA);
        if (CD_CB_REASON == -1) {
            CD_NCMD_BUSY = 0;
            CD_CB_REASON = 0;
            CD_CB_THREAD = 0;
            CD_CB_THREAD2 = 0;
            ExitDeleteThread();
        }
        if (CD_DEBUG > 0)
            func_0012AAC8("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", CD_CALLBACK, CD_CB_LAST);
        if (CD_CALLBACK != 0 && CD_CB_LAST != 0)
            call_with_gp((void (*)(int))CD_CALLBACK, CD_CB_LAST, CD_CALLBACK_GP);
        CD_NCMD_BUSY = 0;
    }
}

/* 0x001191C8, 0x0E4 bytes. libcdvd: creates the N/S/R command locks and the callback semaphore
 * when one of them is missing. */
void func_001191C8(void)
{
    SemaParam s;

    if (CD_NCMD_SEMA != -1 && CD_SCMD_SEMA != -1 && CD_RCMD_SEMA != -1)
        return;
    s.max_count = 1;
    s.option = (u32)"SceCdNcmdSema";
    s.init_count = 1;
    CD_NCMD_SEMA = CreateSema(&s);
    s.option = (u32)"SceCdScmdSema";
    CD_SCMD_SEMA = CreateSema(&s);
    s.option = (u32)"SceCdRcmdSema";
    CD_RCMD_SEMA = CreateSema(&s);
    s.option = (u32)"SceCdCallbackSema";
    s.init_count = 0;
    CD_CB_SEMA = CreateSema(&s);
    CD_NCMD_BUSY = 0;
}

/* 0x001192B0, 0x0A0 bytes. libcdvd: shut-down: ends the callback thread, deletes the semaphores,
 * removes the power-off command handler. */
void func_001192B0(void)
{
    int was_on;

    if (CD_CB_THREAD != 0) {
        CD_CB_REASON = -1;
        SignalSema(CD_CB_SEMA);
    }
    DeleteSema(CD_NCMD_SEMA);
    DeleteSema(CD_SCMD_SEMA);
    DeleteSema(CD_RCMD_SEMA);
    DeleteSema(CD_CB_SEMA);
    was_on = func_00131EA0();
    func_0012AFA0(0x80000012);
    if (was_on)
        func_00131EF0();
}

/* 0x00119350, 0x80 bytes. libcdvd sceCdPOffCallback: sets the power-off callback and its argument
 * (installing the SIF command handler first if needed), returns the previous callback. */
int func_00119350(void (*callback)(void *), void *arg)
{
    void (*old)(void *);
    int was_on;

    if (CD_POFF_SET < 0)
        func_00119428();
    was_on = func_00131EA0();
    old = CD_POFF_FUNC;
    CD_POFF_ARG = arg;
    CD_POFF_FUNC = callback;
    CD_POFF_GP = read_gp();
    if (was_on)
        func_00131EF0();
    return (int)old;
}

/* 0x001193D0, 0x54 bytes. libcdvd: SIF command handler 0x80000012 (power off): calls the power-off
 * callback under its $gp unless the handler is being installed. */
void func_001193D0(void *a, void *b)
{
    (void)a;
    (void)b;
    if (CD_POFF_FUNC != 0 && CD_POFF_BUSY == 0)
        call_with_gp((void (*)(int))CD_POFF_FUNC, (int)CD_POFF_ARG, CD_POFF_GP);
}

/* 0x00119428, 0x78 bytes. libcdvd: installs the power-off SIF command handler; returns 1. */
int func_00119428(void)
{
    int was_on;

    CD_POFF_BUSY = 1;
    was_on = func_00131EA0();
    func_0012AF28(0x80000012, func_001193D0, 0);
    if (was_on)
        func_00131EF0();
    CD_POFF_BUSY = 0;
    CD_POFF_SET = 1;
    return 1;
}

/* 0x001194A0, 0x2FC bytes. libcdvd sceCdLayerSearchFile: asks the IOP for a file's entry (sceCdlFILE,
 * 36 bytes: lsn, size, name, date) by its path; returns the server's answer (0 on failure). */
int func_001194A0(u8 *file, const char *name, int layer)
{
    u8 *req = (u8 *)0x005633C0;   /* sceCdlFILE (36) + name[256] + dest + layer = 300 bytes */
    volatile u8 *res;
    int i;
    int r;

    func_001191C8();
    if (PollSema(CD_NCMD_SEMA) != CD_NCMD_SEMA)
        return 0;
    CD_NCMD_CUR = 1;
    if (func_001199B0(1) == 0) {
        func_0012B3A0(0);
        if (CD_SEARCH_BOUND < 0) {
            cd_bind(CD_SEARCH_CLIENT, 0x80000597, "Libcdvd bind err CdSearchFile\n");
            CD_SEARCH_BOUND = 0;
        }
        i = 0;
        req[0x24] = name[0];
        if (name[0] != 0) {
            for (i = 1; i < 0x100; i++) {
                req[0x24 + i] = name[i];
                if (name[i] == 0)
                    break;
            }
        }
        if (i == 0x100)
            req[0x123] = 0;
        if (CD_DEBUG > 0)
            func_0012AAC8("ee call cmd search %s\n", req + 0x24);
        *(u32 *)(req + 0x124) = (u32)req;
        *(int *)(req + 0x128) = layer;
        func_0012B2F0(req, 300);
        if (func_0012BD28(CD_SEARCH_CLIENT, 0, 0, req, 300, (void *)0x00563500, 4, 0, 0) >= 0) {
            res = (volatile u8 *)((u32)req | 0x20000000);
            for (i = 0; i < 36; i++)
                file[i] = res[i];
            if (CD_DEBUG > 0) {
                func_0012AAC8("search name %s\n", file + 8);
                if (CD_DEBUG > 0) {
                    func_0012AAC8("search size %d\n", *(int *)(file + 4));
                    if (CD_DEBUG > 0)
                        func_0012AAC8("search loc lbn %d\n", *(int *)file);
                }
            }
            r = *UNCACHED(0x00563500);
            SignalSema(CD_NCMD_SEMA);
            return r;
        }
    }
    SignalSema(CD_NCMD_SEMA);
    return 0;
}

/* 0x001197A0, 0x1C bytes, matching. libcdvd sceCdSearchFile: layer 0. */
int func_001197A0(u8 *file, const char *name)
{
    return func_001194A0(file, name, 0);
}

/* 0x001197C0, 0x158 bytes. libcdvd: takes the N-command lock for command cmd and binds the
 * N-command client; 1 on success (lock held), 0 when busy. */
int func_001197C0(int cmd)
{
    func_001191C8();
    if (PollSema(CD_NCMD_SEMA) != CD_NCMD_SEMA) {
        if (CD_DEBUG > 0)
            func_0012AAC8("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, CD_NCMD_CUR);
        return 0;
    }
    CD_NCMD_CUR = cmd;
    if (func_001199B0(1) != 0) {
        SignalSema(CD_NCMD_SEMA);
        return 0;
    }
    func_0012B3A0(0);
    if (CD_NCMD_BOUND >= 0)
        return 1;
    cd_bind(CD_NCMD_CLIENT, 0x80000595, "Libcdvd bind err N CMD\n");
    CD_NCMD_BOUND = 0;
    return 1;
}

/* 0x00119918, 0x98 bytes. libcdvd: N command 0x0E (drive ready state?, 6 = not ready); 0 on
 * failure. */
int func_00119918(void)
{
    int r;

    if (func_001197C0(2) == 0)
        return 0;
    if (func_0012BD28(CD_NCMD_CLIENT, 0x0E, 0, 0, 0, (void *)0x00401700, 4, 0, 0) < 0) {
        SignalSema(CD_NCMD_SEMA);
        return 0;
    }
    r = *UNCACHED(0x00401700);
    SignalSema(CD_NCMD_SEMA);
    return r;
}

/* 0x001199B0, 0xA0 bytes. libcdvd sceCdSync: mode != 0 returns 1 while an N command runs; mode 0
 * waits for it to end. */
int func_001199B0(int mode)
{
    if (mode != 0) {
        if (CD_NCMD_BUSY != 0)
            return 1;
        return func_0012BF28(CD_NCMD_CLIENT) != 0 ? 1 : 0;
    }
    if (CD_DEBUG > 0)
        func_0012AAC8("N cmd wait\n");
    while (CD_NCMD_BUSY != 0 || func_0012BF28(CD_NCMD_CLIENT) != 0)
        func_00128E58(4000);
    return 0;
}

/* 0x00119A50, 0x6C bytes. libcdvd sceCdSyncS: the same for S commands. */
int func_00119A50(int mode)
{
    if (mode != 0)
        return func_0012BF28(CD_SCMD_CLIENT);
    if (CD_DEBUG > 0)
        func_0012AAC8("S cmd wait\n");
    while (func_0012BF28(CD_SCMD_CLIENT) != 0)
        func_00128E58(4000);
    return 0;
}

/* 0x00119AC0, 0x158 bytes. libcdvd: takes the S-command lock for command cmd and binds the
 * S-command client; 1 on success (lock held), 0 when busy. */
int func_00119AC0(int cmd)
{
    func_001191C8();
    if (PollSema(CD_SCMD_SEMA) != CD_SCMD_SEMA) {
        if (CD_DEBUG > 0)
            func_0012AAC8("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, CD_SCMD_CUR);
        return 0;
    }
    CD_SCMD_CUR = cmd;
    if (func_00119A50(1) != 0) {
        SignalSema(CD_SCMD_SEMA);
        return 0;
    }
    func_0012B3A0(0);
    if (CD_SCMD_BOUND >= 0)
        return 1;
    cd_bind(CD_SCMD_CLIENT, 0x80000593, "Libcdvd bind err S cmd\n");
    CD_SCMD_BOUND = 0;
    return 1;
}

/* 0x00119CC8, 0x2E8 bytes. libcdvd sceCdInit: binds the init server and sends the init mode;
 * mode 5 (exit) shuts the library down. Returns 0 on failure, 1, or 2 when the IOP module
 * versions are too old. */
int func_00119CC8(int mode)
{
    int result;
    int type;
    int v1;
    int v2;

    if (func_00119A50(1) != 0)
        return 0;
    func_0012B3A0(0);
    CD_POFF_BUSY = 1;
    CD_INIT_COUNT = CD_INIT_COUNT + 1;
    CD_POFF_SET = -1;
    CD_SEARCH_BOUND = -1;
    CD_NCMD_BOUND = -1;
    CD_SCMD_BOUND = -1;
    CD_READY_BOUND = -1;
    CD_READ_FLAGS = 0;
    CD_INIT_BOUND = -1;
    for (;;) {
        int r = func_0012BB48(CD_INIT_CLIENT, 0x80000592, 0);

        if (r < 0) {
            if (CD_DEBUG > 0)
                func_0012AAC8("Libcdvd bind err %d CD_Init %d\n", r, CD_INIT_COUNT);
            cd_delay();
            continue;
        }
        if (*(volatile int *)(CD_INIT_CLIENT + 0x24) != 0)
            break;
        cd_delay();
    }
    *(int *)0x005635C0 = mode;
    CD_INIT_BOUND = 0;
    func_0012B2F0((void *)0x005635C0, 4);
    if (func_0012BD28(CD_INIT_CLIENT, 0, 0, (void *)0x005635C0, 4, CD_RECV, 0x10, 0, 0) < 0) {
        CD_POFF_BUSY = 0;
        return 0;
    }
    result = 1;
    type = UNCACHED(CD_RECV)[3];
    v1 = UNCACHED(CD_RECV)[1];
    v2 = UNCACHED(CD_RECV)[2];
    if (type != 0xFF) {
        if (type == 0xFE)
            CD_DEBUG = 1;
        else if (v1 / 256 < 2)
            result = 2;
        else if (v2 / 256 < 2)
            result = 2;
    }
    CD_POFF_BUSY = 0;
    if (mode == 5) {
        if (CD_DEBUG > 0)
            func_0012AAC8("Libcdvd Exit\n");
        func_001192B0();
        CD_NCMD_SEMA = -1;
        CD_SCMD_SEMA = -1;
        CD_CB_SEMA = -1;
        CD_INIT_DONE = 0;
    } else {
        func_001191C8();
        func_00119428();
        CD_INIT_DONE = 1;
    }
    return result;
}

/* 0x00119FB0, 0x218 bytes. libcdvd: old sceCdDiskReady (through the S-command lock): returns the
 * drive state (2 ready, 6 not ready); on failure 6 (or -1 for mode 8). */
int func_00119FB0(int mode)
{
    int was_on;
    int r;

    if (CD_DEBUG > 0)
        func_0012AAC8("OLD DiskReady Call\n");
    was_on = func_00131EA0();
    CD_OLD_READY = 1;
    if (was_on)
        func_00131EF0();
    func_001191C8();
    if (PollSema(CD_SCMD_SEMA) != CD_SCMD_SEMA)
        return 6;
    if (func_00119A50(1) == 0) {
        func_0012B3A0(0);
        if (CD_READY_BOUND < 0) {
            cd_bind(CD_READY_CLIENT, 0x8000059A, "Libcdvd bind err CdDiskReady\n");
            CD_READY_BOUND = 0;
        }
        *(int *)0x005635D0 = mode;
        func_0012B2F0((void *)0x005635D0, 4);
        if (func_0012BD28(CD_READY_CLIENT, 0, 0, (void *)0x005635D0, 4, CD_RECV, 4, 0, 0) >= 0) {
            if (CD_DEBUG > 0)
                func_0012AAC8("DiskReady ended\n");
            r = *UNCACHED(CD_RECV);
            SignalSema(CD_SCMD_SEMA);
            return r;
        }
    }
    SignalSema(CD_SCMD_SEMA);
    return mode == 8 ? -1 : 6;
}

/* 0x0011A1C8, 0x220 bytes. libcdvd sceCdDiskReady (new server 0x8000059C, through the R-command
 * lock); falls back to the old call when the new server does not answer after 17 tries. */
int func_0011A1C8(int mode)
{
    int tries;
    int was_on;
    int r;

    if (CD_DEBUG > 0)
        func_0012AAC8("NEW DiskReady Call\n");
    func_001191C8();
    if (PollSema(CD_RCMD_SEMA) != CD_RCMD_SEMA)
        return mode == 8 ? -1 : 6;
    func_0012B3A0(0);
    if (CD_READY_BOUND < 0) {
        tries = 0;
        for (;;) {
            if (func_0012BB48(CD_READY_CLIENT, 0x8000059C, 0) < 0) {
                if (CD_DEBUG > 0)
                    func_0012AAC8("Libcdvd bind err CdDiskReady\n");
                cd_delay();
                continue;
            }
            if (*(volatile int *)(CD_READY_CLIENT + 0x24) != 0)
                break;
            if (tries > 16) {
                SignalSema(CD_RCMD_SEMA);
                return func_00119FB0(mode);
            }
            cd_delay();
            tries++;
        }
        CD_READY_BOUND = 0;
    }
    was_on = func_00131EA0();
    CD_OLD_READY = 0;
    if (was_on)
        func_00131EF0();
    *(int *)0x005635D0 = mode;
    func_0012B2F0((void *)0x005635D0, 4);
    if (func_0012BD28(CD_READY_CLIENT, 0, 0, (void *)0x005635D0, 4, (void *)0x00403100, 4, 0, 0) < 0) {
        SignalSema(CD_RCMD_SEMA);
        return mode == 8 ? -1 : 6;
    }
    if (CD_DEBUG > 0)
        func_0012AAC8("DiskReady ended\n");
    r = *UNCACHED(0x00403100);
    SignalSema(CD_RCMD_SEMA);
    return r;
}

/* 0x0011A3E8, 0x1E0 bytes. libcdvd sceCdRead: starts an asynchronous read of `sectors` sectors
 * from lsn into an EE buffer (mode = try count, speed, data pattern); 1 if started. */
int func_0011A3E8(u32 lsn, u32 sectors, void *buffer, u8 *mode)
{
    int *req = (int *)0x00401780;
    int size;
    u8 pattern;

    if ((CD_READ_FLAGS & 1) == 0 && func_00119918() == 6)
        return 0;
    if (func_001197C0(4) == 0)
        return 0;
    req[0] = lsn;
    req[1] = sectors;
    req[2] = (int)buffer;
    ((u8 *)req)[12] = mode[0];
    ((u8 *)req)[13] = mode[1];
    ((u8 *)req)[14] = mode[2];
    req[4] = 0x00402780;
    req[5] = 0x00402840;
    pattern = mode[2];
    if (pattern == 1)
        size = sectors * 0x918;
    else if (pattern == 2)
        size = sectors * 0x924;
    else
        size = sectors << 11;
    *(int *)0x00402840 = 0;
    if ((CD_READ_FLAGS & 2) == 0)
        func_0012B2F0(buffer, size);
    func_0012B2F0((void *)0x00402780, 0x90);
    func_0012B2F0(req, 0x18);
    func_0012B2F0((void *)0x00402840, 4);
    if (CD_DEBUG > 0)
        func_0012AAC8("call cdread cmd\n");
    CD_CB_REASON = 1;
    CD_NCMD_BUSY = 1;
    if (func_0012BD28(CD_NCMD_CLIENT, 1, 1, req, 0x18, 0, 0, func_00119110, (void *)0x00402780) < 0) {
        CD_CB_REASON = 0;
        CD_NCMD_BUSY = 0;
        SignalSema(CD_NCMD_SEMA);
        return 0;
    }
    if (CD_DEBUG > 0)
        func_0012AAC8("cdread end\n");
    return 1;
}

/* 0x0011A5C8, 0x154 bytes. libcdvd sceCdReadIOPm: starts an asynchronous read into IOP memory;
 * 1 if started. */
int func_0011A5C8(u32 lsn, u32 sectors, void *buffer, u8 *mode)
{
    int *req = (int *)0x00401780;

    if ((CD_READ_FLAGS & 1) == 0 && func_00119918() == 6)
        return 0;
    if (func_001197C0(5) == 0)
        return 0;
    req[0] = lsn;
    req[1] = sectors;
    req[2] = (int)buffer;
    ((u8 *)req)[12] = mode[0];
    ((u8 *)req)[13] = mode[1];
    ((u8 *)req)[14] = mode[2];
    req[4] = 0x00402780;
    req[5] = 0x00402840;
    func_0012B2F0(req, 0x18);
    CD_CB_REASON = 1;
    CD_NCMD_BUSY = 1;
    if (func_0012BD28(CD_NCMD_CLIENT, 0x0D, 1, req, 0x18, 0, 0,
                      (void (*)(void *))func_00118F00, (void *)0x004016E0) < 0) {
        CD_CB_REASON = 0;
        CD_NCMD_BUSY = 0;
        SignalSema(CD_NCMD_SEMA);
        return 0;
    }
    if (CD_DEBUG > 0)
        func_0012AAC8("cdread end\n");
    return 1;
}

/* 0x0011A720, 0xAC bytes. libcdvd sceCdStandby: N command 6 (asynchronous, reason 5); 1 if
 * started. */
int func_0011A720(void)
{
    if (func_00119918() == 6)
        return 0;
    if (func_001197C0(10) == 0)
        return 0;
    CD_CB_REASON = 5;
    CD_NCMD_BUSY = 1;
    if (func_0012BD28(CD_NCMD_CLIENT, 6, 1, 0, 0, 0, 0,
                      (void (*)(void *))func_00118F00, (void *)0x004016E0) >= 0)
        return 1;
    CD_CB_REASON = 0;
    CD_NCMD_BUSY = 0;
    SignalSema(CD_NCMD_SEMA);
    return 0;
}

/* 0x0011A7D0, 0x98 bytes. libcdvd sceCdGetError: S command 4; -1 on failure. */
int func_0011A7D0(void)
{
    int r;

    if (func_00119AC0(3) == 0)
        return -1;
    if (func_0012BD28(CD_SCMD_CLIENT, 4, 0, 0, 0, CD_RECV, 4, 0, 0) < 0) {
        SignalSema(CD_SCMD_SEMA);
        return -1;
    }
    r = *UNCACHED(CD_RECV);
    SignalSema(CD_SCMD_SEMA);
    return r;
}

/* 0x0011A868, 0xB8 bytes. libcdvd sceCdBreak: S command 0x16 (reason 8 while it runs); 0 on
 * failure. */
int func_0011A868(void)
{
    int r;

    if (func_00119AC0(0x1E) == 0)
        return 0;
    CD_CB_REASON = 8;
    if (func_0012BD28(CD_SCMD_CLIENT, 0x16, 0, 0, 0, CD_RECV, 4, 0, 0) < 0) {
        SignalSema(CD_SCMD_SEMA);
        CD_CB_REASON = 0;
        return 0;
    }
    CD_CB_REASON = 0;
    r = *UNCACHED(CD_RECV);
    SignalSema(CD_SCMD_SEMA);
    return r;
}

/* 0x0011A920, 0xD0 bytes. libcdvd sceCdMmode: sets the media type (S command, function number and
 * sizes from the table at 0x403228); 0 on failure. */
int func_0011A920(int media)
{
    int r;

    if (func_00119AC0(0x22) == 0)
        return 0;
    *(int *)0x00402CC0 = media;
    func_0012B2F0((void *)0x00402CC0, 4);
    if (func_0012BD28(CD_SCMD_CLIENT, *(int *)0x00403228, 0, (void *)0x00402CC0, *(int *)0x0040322C,
                      CD_RECV, *(int *)0x00403230, 0, 0) < 0) {
        SignalSema(CD_SCMD_SEMA);
        return 0;
    }
    r = *UNCACHED(CD_RECV);
    SignalSema(CD_SCMD_SEMA);
    return r;
}

/* 0x0011A9F0, 0x24 bytes, matching. libcdvd sceCdChgSys: not supported here; prints an error, returns 2. */
int func_0011A9F0(void)
{
    func_0012AAC8("sceCdChgSys: Illegal_function_call\n");
    return 2;
}

/* 0x0011AA18, 0x2C bytes. libcdvd sceCdStInit: stream command 5 (buffer sizes, IOP buffer); marks
 * the stream stopped. */
int func_0011AA18(u32 bufmax, u32 bankmax, void *iop_buffer)
{
    CD_ST_ON = 0;
    return func_0011AD90(bufmax, bankmax, iop_buffer, 5, CD_ST_MODE);
}

/* 0x0011AA48, 0x34 bytes. libcdvd sceCdStStart: stream command 1 from lsn with a read mode. */
int func_0011AA48(u32 lsn, void *mode)
{
    CD_ST_ON = 1;
    return func_0011AD90(lsn, 0, 0, 1, mode);
}

/* 0x0011AA80, 0x2C bytes. libcdvd sceCdStSeekF: stream command 9. */
int func_0011AA80(u32 lsn)
{
    return func_0011AD90(lsn, 0, 0, 9, CD_ST_MODE);
}

/* 0x0011AAB0, 0x2C bytes. libcdvd sceCdStSeek: stream command 4. */
int func_0011AAB0(u32 lsn)
{
    return func_0011AD90(lsn, 0, 0, 4, CD_ST_MODE);
}

/* 0x0011AAE0, 0x38 bytes. libcdvd sceCdStStop: stream command 3. */
int func_0011AAE0(void)
{
    CD_ST_ON = 0;
    return func_0011AD90(0, 0, 0, 3, CD_ST_MODE);
}

/* 0x0011AB18, 0x188 bytes. libcdvd sceCdStRead: reads sectors from the stream buffer; mode 0 takes
 * what is there, otherwise blocks until all are read or an error stops it. Returns the sectors read,
 * the error goes to *error. */
u32 func_0011AB18(u32 sectors, u8 *buffer, int mode, u32 *error)
{
    u32 done;
    u32 got;
    u32 err;
    u32 last_err = 0;
    u32 r;

    if (CD_DEBUG > 0)
        func_0012AAC8("sceCdStRead call read size= %d mode= %d\n", sectors, mode);
    if (CD_ST_ON == 0)
        return 0;
    func_0012B2F0(buffer, sectors << 11);
    if (mode == 0) {
        r = func_0011AD90(0, sectors, buffer, 2, CD_ST_MODE);
        *error = r >> 16;
        return r & 0xFFFF;
    }
    done = 0;
    for (;;) {
        r = func_0011AD90(0, sectors - done, buffer + done * 0x800, 2, CD_ST_MODE);
        got = r & 0xFFFF;
        err = r >> 16;
        done += got;
        if (err != 0) {
            last_err = err;
            if (CD_DEBUG > 0)
                func_0012AAC8("sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n",
                              done, got, sectors, err);
        } else if (got == 0) {
            func_00128E58(600);
        }
        if (done == sectors)
            break;
        if (err != 0 && got == 0)
            break;
    }
    if (CD_DEBUG > 0)
        func_0012AAC8("sceCdStRead BLK Read Ended\n");
    *error = last_err;
    return done;
}

#endif /* SW2E_PC */
