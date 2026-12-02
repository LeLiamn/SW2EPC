/*
 * lib_kernl_sif.c - libkernl: readlink and IOP heap / loadfile RPC clients, IOP reboot, start-up
 * kernel patches (syscall table, TLB, OSD config, Exec/Exit wrappers), interrupt enable helpers
 * and the timer 2 alarm system.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_KERNL_SIF_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* A semaphore's parameters (ee_sema_t). */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    const char *option;
} SemaParam;

/* One SIF DMA transfer (sceSifDmaData). */
typedef struct {
    u32 src;
    u32 dest;
    int size;
    int attr;
} SifDma;

/* One entry of a kernel patch table: syscall number and handler address. */
typedef struct {
    int num;
    u32 addr;
} SysPatch;

/* A timer alarm record (list sorted by due time). */
typedef struct Alarm {
    struct Alarm *next;     /* +0x00 */
    struct Alarm *prev;     /* +0x04 */
    int pad[2];
    u64 t10;                /* +0x10 */
    u64 t18;                /* +0x18 */
    u64 t20;                /* +0x20 */
} Alarm;

/* Due time of an alarm: +0x20 + +0x10 - +0x18. */
#define ALARM_DUE(a) ((a)->t20 + (a)->t10 - (a)->t18)

/* Readlink request (0x80C bytes sent to the file I/O server). */
#define RL_REQ ((u8 *)0x00565E00)
#define RL_W(o) (*(int *)(RL_REQ + (o)))       /* +0 sema, +4 result ptr, +8 4, +0xC size, +0x10 buf */
#define RL_PATH (RL_REQ + 0x14)                 /* char[0x400] */
#define FIO_CLIENT ((void *)0x00567500)
#define FIO_RECV ((int *)0x00566A40)
#define FIO_RECV_UNCACHED (*(volatile int *)0x20566A40)
#define FIO_READY (*(volatile int *)0x00403B5C)

/* IOP heap RPC client (server 0x80000003). */
#define HEAP_CLIENT ((u8 *)0x00567600)
#define HEAP_RECV ((int *)0x00567640)
#define HEAP_SEND ((int *)0x00567680)
#define HEAP_PATH_REQ ((u8 *)0x005676C0)
#define HEAP_READY (*(volatile int *)0x00403B78)

/* Loadfile RPC client (server 0x80000006). */
#define LF_CLIENT ((u8 *)0x005679C0)
#define LF_BUF ((u8 *)0x005677C0)
#define LF_W(o) (*(int *)(LF_BUF + (o)))
#define LF_READY (*(volatile int *)0x00403B80)
#define LF_VERSION ((u8 *)0x005679E8)           /* 4 bytes from the server */
#define LF_VER_A ((const u8 *)0x00403AAC)       /* "3000" */
#define LF_VER_B (*(const u8 **)0x00403B84)     /* "...." */

/* IOP reset packet. */
#define RESET_PKT ((u8 *)0x00567A00)

/* Kernel patch tables and results. */
#define PATCH_TLB ((SysPatch *)0x00403F08)
#define PATCH_FIND ((SysPatch *)0x004041E0)
#define PATCH_OSDCFG ((SysPatch *)0x004049A0)
#define PATCH_ARGS ((SysPatch *)0x004049B8)
#define PATCH_T3 ((SysPatch *)0x00405128)
#define KERNEL_ARGS (*(volatile u32 *)0x00403F00)  /* kernel area for Exec arguments */
#define SYSCALL_TABLE (*(volatile u32 *)0x004041D8)
#define LIBC_SEMA (*(volatile int *)0x004041F0)
#define LIBC_EH_SEMA (*(volatile int *)0x004041F4)
#define TLB_USER_HANDLER (*(void * volatile *)0x00403EB8)

/* TLB set-up table: counts then entry lists (16 bytes per entry). */
typedef struct {
    int kernel_count;       /* +0x00 */
    int default_count;      /* +0x04 */
    int extended_count;     /* +0x08 */
    int wired;              /* +0x0C */
    u32 *kernel;            /* +0x10 */
    u32 *defaults;          /* +0x14 */
    u32 *extended;          /* +0x18 */
} TlbTable;
#define TLB_TABLE ((TlbTable *)0x004041B8)

/* Timer 2 (alarms) registers and state. */
#define T2_COUNT (*(volatile u32 *)0x10001000)
#define T2_MODE (*(volatile u32 *)0x10001010)
#define T3_MODE (*(volatile u32 *)0x10001810)
#define TS_TIME (*(volatile u64 *)0x00405168)     /* overflow count */
#define TS_HANDLER (*(volatile int *)0x00405170)  /* INTC handler id, -1 = not started */
#define TS_USERS (*(volatile int *)0x00405178)
#define TS_POOL (*(u8 * volatile *)0x0040517C)    /* 128 alarm records of 0x40 bytes */
#define TS_HEAD (*(Alarm * volatile *)0x00405180)
#define TS_HOLD (*(volatile int *)0x00405184)     /* >= 0: do not program the compare */
#define ALARM_POOL ((u8 *)0x00568CC0)

/* EE kernel calls (syscall stubs elsewhere in the library). */
void func_00127A00(int status);                             /* Exit (syscall 0x04) */
void func_00127A20(const char *file, int argc, char **argv);    /* LoadExecPS2 (syscall 0x06) */
int func_00127A90(int cause, void *handler);                /* SetVTLBRefillHandler (syscall 0x0D) */
int func_00127AD0(int cause, int (*handler)(int), int next, void *arg);  /* AddIntcHandler (0x10) */
int func_00127AE0(int cause, int id);                       /* RemoveIntcHandler (syscall 0x11) */
int func_00127DE0(SemaParam *p);                            /* CreateSema (syscall 0x40) */
int func_00127DF0(int sema);                                /* DeleteSema (syscall 0x41) */
int func_00127E20(int sema);                                /* WaitSema (syscall 0x44) */
void func_00127E80(u32 *param);                             /* SetOsdConfigParam (syscall 0x4A) */
void func_00127E90(u32 *param);                             /* GetOsdConfigParam (syscall 0x4B) */
void func_00128060(int mode);                               /* FlushCache (syscall 0x64) */
void func_001280B0(void);                                   /* sceSifStopDma */
u32 func_001281A0(SifDma *dma, int n);                      /* sceSifSetDma (syscall 0x77) */
int func_001281E0(u32 reg, u32 value);                      /* sceSifSetReg */
u32 func_001281F0(u32 reg);                                 /* sceSifGetReg */
void func_00128200(int argc, char **argv);                  /* ExecOSD (syscall 0x7B) */
int func_00128240(void);                                    /* GetMemorySize (syscall 0x7F) */
int func_00128250(void);                                    /* kernel TLB set-up (syscall 0x82) */
void func_00128260(void);                                   /* SIF: after the IOP reset? */
int func_001288C0(int cause);                               /* DisableIntc */
int func_00128928(int cause);                               /* EnableIntc */
void func_00128BB8(void);                                   /* libkernl start-up part */
int func_00131750(int num);                                 /* syscall 0x5B: entry address of a patch */
int func_00131760(int num, u32 addr);                       /* SetSyscall (syscall 0x74) */
int func_00131858(int index, u32 mask, u32 hi, u32 lo0, u32 lo1);   /* SetTLBEntry (syscall 0x56) */
int func_00132148(int num, u32 addr);                       /* SetSyscall (syscall 0x74) */
int func_001321B0(int num, u32 addr);                       /* SetSyscall (syscall 0x74) */
int func_00132208(int num);                                 /* syscall 0x5B */
int func_00132370(int num, u32 addr);                       /* SetSyscall (syscall 0x74) */
void func_00132498(void);                                   /* jumps to func_001318F8 (TLB again) */
int func_001325D0(int num, u32 addr);                       /* SetSyscall (syscall 0x74) */
int func_00132628(int num);                                 /* syscall 0x5B */

/* Other Sony library functions this code calls. */
int func_0011EAE8(const void *a, const void *b, int n);     /* memcmp */
void func_0011EB80(void *dst, const void *src, int n);      /* memcpy */
void func_0011ED38(void *p, int c, int n);                  /* memset */
int func_00120A40(const char *s);                           /* strlen */
char *func_00120B78(char *dst, const char *src, int n);     /* strncpy */
int func_0012AAC8(const char *fmt, ...);                    /* scePrintf */
int func_0012AB48(const char *fmt, ...);                    /* kernel printf (Kprintf?) */
void func_0012B2F0(void *addr, int size);                   /* data cache write-back of a range */
void func_0012B3A0(int mode);                               /* sceSifInitRpc */
void func_0012B540(void);                                   /* sceSifExitRpc? */
int func_0012BB48(void *client, u32 rpc_id, int mode);      /* sceSifBindRpc */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
int func_0012C5D0(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param, int no_retry);  /* file I/O RPC call */
int func_0012CB40(void);                                    /* file I/O lock (callers pass 0x11 in a0, unused) */
void func_0012CB70(void);                                   /* file I/O unlock */
void func_0012CC68(void);                                   /* file I/O init (sceFsInit?) */
void func_00131B40(void);                                   /* TLB refill exception handler */
int func_00131FC0(void);                                    /* kernel FindAddress handler (installed) */
int func_00131F88(void);                                    /* kernel word copy handler (installed) */
int func_00132D50(int cause);                               /* timer 2 interrupt handler */
u64 func_00132FF8(void);                                    /* current alarm system time */
void func_00133A80(void);                                   /* timer: other set-up */
int func_00133E70(void);                                    /* libkernl start-up, last part */
int func_00134028(int a, int b);                            /* SIF: unknown (called before/after IOP reset) */

/* our own functions, in address order */
int func_0012FEB0(const char *path, char *buf, u32 size);
int func_00130090(void);
u32 func_00130118(u32 size);
u32 func_00130188(u32 a, u32 b, u32 c);
int func_00130208(u32 iop_addr);
int func_00130280(u32 iop_addr);
int func_001302A0(const char *path, u32 iop_addr);
int func_00130390(void);
int func_00130400(void);
int func_00130470(void);
int func_001304E0(u32 a);
int func_00130560(u32 a);
int func_001305E0(void);
int func_001306E0(void);
int func_00130770(void);
int func_001307A8(u32 iop_addr, int arg_len, const char *args, int *result);
int func_001309B0(int id, int arg_len, const char *args, int *result);
int func_00130BB8(int id);
int func_00130C48(const char *name);
int func_00130CE8(u32 iop_addr);
int func_00130D78(u32 iop_addr, int arg_len, const char *args);
int func_00130D98(u32 iop_addr, int arg_len, const char *args, int *result);
int func_00130DB8(const char *path, int arg_len, const char *args, int *result, int fno);
int func_00130FE0(const char *path, int arg_len, const char *args);
int func_00131000(const char *path, int arg_len, const char *args, int *result);
int func_00131020(const char *path, const char *section, int *data, int fno);
int func_00131128(const char *path, const char *section, int *data);
int func_00131170(u32 iop_addr, void *out, int type);
int func_00131260(u32 iop_addr, const void *value, int type);
int func_00131340(const char *arg, int mode);
int func_00131498(void);
int func_001314C0(void);
int func_00131510(const char *image);
void *func_00131620(void *handler);
int func_00131708(void *dst, const void *src, int size);
void func_00131770(void);
int func_00131868(int index, u32 mask, u32 hi, u32 lo0, u32 lo1);
int func_001318F8(void);
int func_00131938(void);
int func_00131EA0(void);
int func_00131EF0(void);
void func_00131F08(void);
int func_00131F78(void *dst, const void *src, int size);
u32 func_00132000(u32 start, u32 end, u32 value);
int func_00132010(int num);
void func_00132048(void);
int func_00132158(void);
int func_001321C0(void *dst, const void *src, int size);
int func_00132218(void);
void func_00132280(void);
int func_00132330(void *dst, const void *src, int size);
u32 func_00132380(const char *name, int argc, char **argv);
void func_00132510(const char *file, int argc, char **argv);
void func_00132558(int status);
void func_00132580(int argc, char **argv);
int func_001325E0(void *dst, const void *src, int size);
void func_00132638(void);
void func_00132710(volatile u32 *reg, u32 value);
void func_00132780(u32 value);
void func_00132790(u32 value);
void func_001327A0(u32 value);
int func_001327B0(u32 mode);
int func_00132908(void);
int func_001329F0(void);
int func_00132A80(void);
void func_00132B00(u64 now);
void func_00132C90(Alarm *a);
Alarm *func_00132D18(Alarm *a);

/* The spin wait of the RPC bind loops: 0x100001 turns of four nops. */
static void spin_wait(void)
{
    int i = 0x100000;
    do {
        i--;
        __asm__ volatile("nop");
    } while (i != -1);
}

/* The inlined 252-byte block copy of the loadfile requests. */
static void copy252(u8 *dst, const u8 *src)
{
    int i;
    for (i = 0; i < 0xFC; i++)
        dst[i] = src[i];
}

/* 0x0012FEB0, 0x1E0 bytes. readlink: copies the path (at most 0x400 bytes) and the buffer into
 * the request, makes a completion semaphore and sends the file I/O call 0x19; waits on the
 * semaphore when the server accepted it. Returns the server's result or -11. */
int func_0012FEB0(const char *path, char *buf, u32 size)
{
    SemaParam s;
    volatile int result;
    int i, sema, accepted;

    func_0012CB40();
    if (FIO_READY == 0)
        func_0012CC68();
    RL_PATH[0] = path[0];
    i = 0;
    if (path[0] != 0) {
        for (i = 1; i < 0x400; i++) {
            RL_PATH[i] = path[i];
            if (path[i] == 0)
                break;
        }
    }
    if (i == 0x400)
        RL_PATH[0x3FF] = 0;
    if (size >= 0x400)
        size = 0x3FF;
    RL_W(0x10) = (int)buf;
    RL_W(0x0C) = size;
    func_0012B2F0(buf, size);
    s.max_count = 1;
    s.option = "SceStdioReadlinkSema";
    s.init_count = 0;
    sema = func_00127DE0(&s);
    RL_W(0x04) = (int)&result;
    RL_W(0x00) = sema;
    RL_W(0x08) = 4;
    if (func_0012C5D0(FIO_CLIENT, 0x19, 0, RL_REQ, 0x80C, FIO_RECV, 4, 0, 0, 0) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return -11;
    }
    accepted = FIO_RECV_UNCACHED;
    func_0012CB70();
    if (accepted == 0) {
        func_00127DF0(sema);
        return -11;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result;
}

/* 0x00130090, 0x88 bytes. sceSifInitIopHeap?: binds the IOP heap server 0x80000003, spinning
 * until it answers. Returns 0, or -1 when the bind fails. */
int func_00130090(void)
{
    for (;;) {
        if (func_0012BB48(HEAP_CLIENT, 0x80000003, 0) < 0)
            return -1;
        if (*(volatile int *)(HEAP_CLIENT + 0x24) != 0)
            break;
        spin_wait();
    }
    HEAP_READY = 0;
    return 0;
}

/* 0x00130118, 0x70 bytes. sceSifAllocIopHeap: heap call 1 with the size. Returns the IOP
 * address, 0 when not ready or on failure. */
u32 func_00130118(u32 size)
{
    if (HEAP_READY < 0)
        return 0;
    HEAP_SEND[0] = size;
    if (func_0012BD28(HEAP_CLIENT, 1, 0, HEAP_SEND, 4, HEAP_RECV, 4, 0, 0) < 0)
        return 0;
    return HEAP_RECV[0];
}

/* 0x00130188, 0x80 bytes. Heap call 4 with three words (sent as b, a, c). Returns the server's
 * word, 0 when not ready or on failure. */
u32 func_00130188(u32 a, u32 b, u32 c)
{
    if (HEAP_READY < 0)
        return 0;
    HEAP_SEND[0] = b;
    HEAP_SEND[1] = a;
    HEAP_SEND[2] = c;
    if (func_0012BD28(HEAP_CLIENT, 4, 0, HEAP_SEND, 12, HEAP_RECV, 4, 0, 0) < 0)
        return 0;
    return HEAP_RECV[0];
}

/* 0x00130208, 0x78 bytes. sceSifFreeIopHeap: heap call 2 with the address. Returns the server's
 * result, -1 on failure, 0 when not ready. */
int func_00130208(u32 iop_addr)
{
    if (HEAP_READY < 0)
        return 0;
    HEAP_SEND[0] = iop_addr;
    if (func_0012BD28(HEAP_CLIENT, 2, 0, HEAP_SEND, 4, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x00130280, 0x1C bytes, matching. Same as func_00130208 (alias). */
int func_00130280(u32 iop_addr)
{
    return func_00130208(iop_addr);
}

/* 0x001302A0, 0xF0 bytes. sceSifLoadIopHeap?: heap call 3 with the IOP address and a path of at
 * most 251 characters. Returns the server's result, -1 on failure, 0 when not ready. */
int func_001302A0(const char *path, u32 iop_addr)
{
    u8 *req = HEAP_PATH_REQ;
    int n;

    if (HEAP_READY < 0)
        return 0;
    req[4] = path[0];
    n = 0;
    if (path[0] != 0) {
        for (n = 1; n < 0xFC; n++) {
            req[4 + n] = path[n];
            if (path[n] == 0)
                break;
        }
    }
    if (n == 0xFC) {
        req[0xFF] = 0;
        n = 0xFB;
    }
    *(u32 *)req = iop_addr;
    req[0xFF] = 0;
    if (func_0012BD28(HEAP_CLIENT, 3, 0, req, n + 5, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x00130390, 0x70 bytes. Heap call 5 without data (free size query?). Returns the server's
 * word, -1 on failure, 0 when not ready. */
int func_00130390(void)
{
    if (HEAP_READY < 0)
        return 0;
    if (func_0012BD28(HEAP_CLIENT, 5, 0, 0, 0, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x00130400, 0x70 bytes. Heap call 6 without data. Returns the server's word, -1 on failure,
 * 0 when not ready. */
int func_00130400(void)
{
    if (HEAP_READY < 0)
        return 0;
    if (func_0012BD28(HEAP_CLIENT, 6, 0, 0, 0, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x00130470, 0x70 bytes. Heap call 7 without data. Returns the server's word, -1 on failure,
 * 0 when not ready. */
int func_00130470(void)
{
    if (HEAP_READY < 0)
        return 0;
    if (func_0012BD28(HEAP_CLIENT, 7, 0, 0, 0, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x001304E0, 0x7C bytes. Heap call 8 with one word. Returns the server's word, -1 on failure,
 * 0 when not ready. */
int func_001304E0(u32 a)
{
    if (HEAP_READY < 0)
        return 0;
    HEAP_SEND[0] = a;
    if (func_0012BD28(HEAP_CLIENT, 8, 0, HEAP_SEND, 4, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x00130560, 0x7C bytes. Heap call 9 with one word. Returns the server's word, -1 on failure,
 * 0 when not ready. */
int func_00130560(u32 a)
{
    if (HEAP_READY < 0)
        return 0;
    HEAP_SEND[0] = a;
    if (func_0012BD28(HEAP_CLIENT, 9, 0, HEAP_SEND, 4, HEAP_RECV, 4, 0, 0) < 0)
        return -1;
    return HEAP_RECV[0];
}

/* 0x001305E0, 0x100 bytes. Loadfile client start-up: binds server 0x80000006 (spinning until
 * it answers), then asks its version (call 0xFF) and keeps the 4 bytes. Returns 0, -1 when the
 * bind fails, 0xFFFEFFFF when the version call fails. */
int func_001305E0(void)
{
    if (LF_READY >= 0)
        return 0;
    for (;;) {
        if (func_0012BB48(LF_CLIENT, 0x80000006, 0) < 0)
            return -1;
        if (*(volatile int *)(LF_CLIENT + 0x24) != 0)
            break;
        spin_wait();
    }
    LF_READY = 0;
    if (func_0012BD28(LF_CLIENT, 0xFF, 0, 0, 0, LF_BUF, 4, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    LF_VERSION[0] = LF_BUF[0];
    LF_VERSION[1] = LF_BUF[1];
    LF_VERSION[2] = LF_BUF[2];
    LF_VERSION[3] = LF_BUF[3];
    return 0;
}

/* 0x001306E0, 0x8C bytes. Loadfile version check: 0 when the server's version is "3000" or the
 * second known string; otherwise whether those two strings differ. */
int func_001306E0(void)
{
    if (func_0011EAE8(LF_VERSION, LF_VER_A, 4) == 0)
        return 0;
    if (func_0011EAE8(LF_VERSION, LF_VER_B, 4) == 0)
        return 0;
    return func_0011EAE8(LF_VER_A, LF_VER_B, 4) != 0;
}

/* 0x00130770, 0x38 bytes. Loadfile client reset: not bound, version cleared. Returns 0. */
int func_00130770(void)
{
    LF_READY = -1;
    func_0011ED38(LF_VERSION, 0, 4);
    return 0;
}

/* 0x001307A8, 0x208 bytes. sceSifLoadModuleBuffer: loadfile call 6 with the IOP address of the
 * module and its arguments (at most 252 bytes). Stores the module result in *result; returns the
 * module id or an error (0xFFFF0000 no client, 0xFFFEFFFC version, 0xFFFEFFFF call). */
int func_001307A8(u32 iop_addr, int arg_len, const char *args, int *result)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    LF_W(0) = iop_addr;
    if (args == 0) {
        LF_W(4) = 0;
    } else if (arg_len >= 0xFD) {
        copy252(LF_BUF + 0x104, (const u8 *)args);
        LF_W(4) = 0xFC;
    } else {
        func_0011EB80(LF_BUF + 0x104, args, arg_len);
        LF_W(4) = arg_len;
    }
    if (func_0012BD28(LF_CLIENT, 6, 0, LF_BUF, 0x200, LF_BUF, 8, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    *result = LF_W(4);
    return LF_W(0);
}

/* 0x001309B0, 0x208 bytes. sceSifStopModule?: loadfile call 7 with a module id and arguments;
 * same shape and results as func_001307A8. */
int func_001309B0(int id, int arg_len, const char *args, int *result)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    LF_W(0) = id;
    if (args == 0) {
        LF_W(4) = 0;
    } else if (arg_len >= 0xFD) {
        copy252(LF_BUF + 0x104, (const u8 *)args);
        LF_W(4) = 0xFC;
    } else {
        func_0011EB80(LF_BUF + 0x104, args, arg_len);
        LF_W(4) = arg_len;
    }
    if (func_0012BD28(LF_CLIENT, 7, 0, LF_BUF, 0x200, LF_BUF, 8, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    *result = LF_W(4);
    return LF_W(0);
}

/* 0x00130BB8, 0x90 bytes. sceSifUnloadModule?: loadfile call 8 with a module id. Returns the
 * server's word or an error. */
int func_00130BB8(int id)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    LF_W(0) = id;
    if (func_0012BD28(LF_CLIENT, 8, 0, LF_BUF, 4, LF_BUF, 4, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    return LF_W(0);
}

/* 0x00130C48, 0xA0 bytes. sceSifSearchModuleByName?: loadfile call 9 with a module name (252
 * bytes at most). Returns the server's word or an error. */
int func_00130C48(const char *name)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    func_00120B78((char *)(LF_BUF + 8), name, 0xFC);
    LF_BUF[0x103] = 0;
    if (func_0012BD28(LF_CLIENT, 9, 0, LF_BUF, 0x200, LF_BUF, 4, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    return LF_W(0);
}

/* 0x00130CE8, 0x90 bytes. sceSifSearchModuleByAddress?: loadfile call 10 with an IOP address.
 * Returns the server's word or an error. */
int func_00130CE8(u32 iop_addr)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    LF_W(0) = iop_addr;
    if (func_0012BD28(LF_CLIENT, 10, 0, LF_BUF, 4, LF_BUF, 4, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    return LF_W(0);
}

/* 0x00130D78, 0x1C bytes. func_001307A8 with the module result thrown away. */
int func_00130D78(u32 iop_addr, int arg_len, const char *args)
{
    int result;
    return func_001307A8(iop_addr, arg_len, args, &result);
}

/* 0x00130D98, 0x1C bytes, matching. Same as func_001307A8 (alias). */
int func_00130D98(u32 iop_addr, int arg_len, const char *args, int *result)
{
    return func_001307A8(iop_addr, arg_len, args, result);
}

/* 0x00130DB8, 0x224 bytes. Loads a module file: loadfile call `fno` with the path (252 bytes at
 * most) and its arguments. Stores the module result in *result; returns the module id or an
 * error (0xFFFF0000 no client, 0xFFFEFFFC version, 0xFFFEFFFF call). */
int func_00130DB8(const char *path, int arg_len, const char *args, int *result, int fno)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    func_00120B78((char *)(LF_BUF + 8), path, 0xFC);
    LF_BUF[0x103] = 0;
    if (args == 0) {
        LF_BUF[0x104] = 0;
        LF_W(0) = 0;
    } else if (arg_len >= 0xFD) {
        copy252(LF_BUF + 0x104, (const u8 *)args);
        LF_W(0) = 0xFC;
    } else {
        func_0011EB80(LF_BUF + 0x104, args, arg_len);
        LF_W(0) = arg_len;
    }
    if (func_0012BD28(LF_CLIENT, fno, 0, LF_BUF, 0x200, LF_BUF, 8, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    *result = LF_W(4);
    return LF_W(0);
}

/* 0x00130FE0, 0x20 bytes. sceSifLoadModule: func_00130DB8 call 0, module result thrown away. */
int func_00130FE0(const char *path, int arg_len, const char *args)
{
    int result;
    return func_00130DB8(path, arg_len, args, &result, 0);
}

/* 0x00131000, 0x1C bytes, matching. func_00130DB8 call 0 with the module result (sceSifLoadStartModule?). */
int func_00131000(const char *path, int arg_len, const char *args, int *result)
{
    return func_00130DB8(path, arg_len, args, result, 0);
}

/* 0x00131020, 0x104 bytes. Loads an ELF (or one section of it) into EE memory: loadfile call
 * `fno` with path and section name. On success data[0] = entry, data[1] = gp; returns 0,
 * 0xFFFEFFFD when the server gives no entry, or an error. */
int func_00131020(const char *path, const char *section, int *data, int fno)
{
    int entry;

    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if (func_001306E0() != 0)
        return (int)0xFFFEFFFC;
    func_00120B78((char *)(LF_BUF + 8), path, 0xFC);
    LF_BUF[0x103] = 0;
    func_00120B78((char *)(LF_BUF + 0x104), section, 0xFC);
    LF_BUF[0x1FF] = 0;
    if (func_0012BD28(LF_CLIENT, fno, 0, LF_BUF, 0x200, LF_BUF, 0x10, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    entry = LF_W(0);
    if (entry == 0)
        return (int)0xFFFEFFFD;
    data[0] = entry;
    data[1] = LF_W(4);
    return 0;
}

/* 0x00131128, 0x1C bytes, matching. sceSifLoadElfPart: func_00131020 with call 1. */
int func_00131128(const char *path, const char *section, int *data)
{
    return func_00131020(path, section, data, 1);
}

/* 0x00131170, 0xEC bytes. sceSifGetIopAddr?: loadfile call 3 reads a byte (type 0), half (1) or
 * word (2) of IOP memory into *out. Returns 0, 0xFFFEFFFE for a bad type, or an error. */
int func_00131170(u32 iop_addr, void *out, int type)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    if ((u32)type >= 3)
        return (int)0xFFFEFFFE;
    LF_W(0) = iop_addr;
    LF_W(4) = type;
    if (func_0012BD28(LF_CLIENT, 3, 0, LF_BUF, 0x20, LF_BUF, 0x20, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    if (type == 0)
        *(u8 *)out = LF_BUF[0];
    else if (type == 1)
        *(u16 *)out = *(u16 *)LF_BUF;
    else if (type == 2)
        *(u32 *)out = LF_W(0);
    else
        return (int)0xFFFEFFFE;
    return 0;
}

/* 0x00131260, 0xDC bytes. sceSifSetIopAddr?: loadfile call 2 writes a byte (type 0), half (1)
 * or word (2) to IOP memory. Returns 0, 0xFFFEFFFE for a bad type, or an error. */
int func_00131260(u32 iop_addr, const void *value, int type)
{
    if (func_001305E0() < 0)
        return (int)0xFFFF0000;
    LF_W(0) = iop_addr;
    LF_W(4) = type;
    if (type == 0)
        LF_BUF[8] = *(const u8 *)value;
    else if (type == 1)
        *(u16 *)(LF_BUF + 8) = *(const u16 *)value;
    else if (type == 2)
        LF_W(8) = *(const u32 *)value;
    else
        return (int)0xFFFEFFFE;
    if (func_0012BD28(LF_CLIENT, 2, 0, LF_BUF, 0x20, LF_BUF, 0x10, 0, 0) > -1)
        return 0;
    return (int)0xFFFEFFFF;
}

/* 0x00131340, 0x154 bytes. sceSifResetIop: stops SIF DMA, builds the reset command packet
 * (command 0x80000003, argument string without its NUL, mode) and sends it to the IOP; on
 * success sets the SIF flags. Returns 1 when the DMA was queued, 0 otherwise. */
int func_00131340(const char *arg, int mode)
{
    u8 *pkt = RESET_PKT;
    SifDma dma;
    u32 dest;
    int n;

    func_00134028(0, 0);
    func_00134028(1, 0);
    func_001280B0();
    dest = func_001281F0(0x80000000);
    *(int *)(pkt + 0x14) = mode;
    n = 0;
    while (arg[n] != 0) {
        pkt[0x18 + n] = arg[n];
        n++;
    }
    *(int *)(pkt + 4) = 0;
    *(int *)(pkt + 0x10) = n;
    *(u32 *)(pkt + 8) = 0x80000003;
    *(u64 *)pkt &= 0xFFFFFFFF000000FFull;
    pkt[0] = 0x68;
    dma.src = (u32)pkt;
    dma.dest = dest;
    dma.size = 0x68;
    dma.attr = 0x44;
    func_0012B2F0(pkt, 0x68);
    func_001281E0(4, 0x40000);
    if (func_001281A0(&dma, 1) == 0)
        return 0;
    func_001281E0(4, 0x10000);
    func_001281E0(4, 0x20000);
    func_001281E0(0x80000002, 0);
    func_001281E0(0x80000000, 0);
    return 1;
}

/* 0x00131498, 0x28 bytes. Whether SIF flag 0x10000 is set (IOP running?). */
int func_00131498(void)
{
    return (func_001281F0(4) & 0x10000) != 0;
}

/* 0x001314C0, 0x50 bytes. sceSifSyncIop: when SIF flag 0x40000 is set (IOP reset done),
 * finishes the SIF set-up and returns 1; otherwise 0. */
int func_001314C0(void)
{
    if ((func_001281F0(4) & 0x40000) == 0)
        return 0;
    func_00128260();
    func_00134028(1, 1);
    func_00134028(0, 1);
    return 1;
}

/* 0x00131510, 0x110 bytes. sceSifRebootIop: restarts the RPC layer and resets the IOP with
 * "rom0:UDNL <image>". Returns func_00131340's result, 0 when the string would be too long. */
int func_00131510(const char *image)
{
    char cmd[80];
    const char *prefix = "rom0:UDNL ";
    char *d = cmd;
    const char *p = image;

    while (*p != 0)
        p++;
    if ((u32)(p - image + 11) > 0x50) {
        func_0012AAC8("too long parameter '%s'\n", image);
        return 0;
    }
    func_0012B3A0(0);
    func_0012B540();
    while (*prefix != 0)
        *d++ = *prefix++;
    while (*image != 0)
        *d++ = *image++;
    *d = 0;
    return func_00131340(cmd, 0);
}

/* 0x00131620, 0x60 bytes. Sets the user TLB handler and installs the library's TLB refill
 * handler for causes 1-3. Returns the handler. */
void *func_00131620(void *handler)
{
    TLB_USER_HANDLER = handler;
    func_00127A90(1, (void *)func_00131B40);
    func_00127A90(2, (void *)func_00131B40);
    func_00127A90(3, (void *)func_00131B40);
    return handler;
}

/* 0x00131708, 0x10 bytes. Syscall 0x5A: kernel memory copy (handler installed by
 * func_00131770). */
int func_00131708(void *dst, const void *src, int size)
{
    int r;
    __asm__ volatile("move $4, %1\n"
                     "\tmove $5, %2\n"
                     "\tmove $6, %3\n"
                     "\taddiu $3, $0, 0x5A\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r) : "r"(dst), "r"(src), "r"(size) : "$2", "$3", "$4", "$5", "$6", "memory");
    return r;
}

/* 0x00131770, 0xC4 bytes. Kernel patch for the TLB calls: installs a word copy as syscall 0x5A,
 * copies 0x330 bytes of patch code to 0x80075000, installs syscalls 0x5B and 0x54 from the
 * table at 0x403F08, then 0x55-0x59 at the addresses the patch gives; keeps entry 3's area. */
void func_00131770(void)
{
    SysPatch *t = PATCH_TLB;
    int i;

    func_00131760(t[0].num, t[0].addr);
    func_00131708((void *)0x80075000, (const void *)0x00403B88, 0x330);
    func_00128060(0);
    func_00128060(2);
    func_00131760(t[1].num, t[1].addr);
    func_00131760(t[2].num, t[2].addr);
    for (i = 3; i < 8; i++)
        func_00131760(t[i].num, func_00131750(t[i].num));
    KERNEL_ARGS = func_00131750(3);
}

/* 0x00131868, 0x30 bytes, matching. SetTLBEntry for indexes 13-47 only; -1 for the others. */
int func_00131868(int index, u32 mask, u32 hi, u32 lo0, u32 lo1)
{
    if ((u32)(index - 13) >= 0x23)
        return -1;
    return func_00131858(index, mask, hi, lo0, lo1);
}

/* 0x001318F8, 0x40 bytes, matching. TLB set-up: the library's own (func_00131938) on a 32 MB machine,
 * the kernel's (syscall 0x82) otherwise. */
int func_001318F8(void)
{
    if (func_00128240() == 0x2000000)
        return func_00131938();
    return func_00128250();
}

/* 0x00131938, 0x1F4 bytes. Fills the TLB from the tables at 0x4041B8: kernel entries, default
 * entries (then Wired = their end), extended entries, then the rest of the 48 entries as unmapped
 * pages from 0xE0000000. Exits on overflow. Returns the entry count << 13. */
int func_00131938(void)
{
    TlbTable *t = TLB_TABLE;
    u32 *e;
    int n, end, k;
    u32 hi;

    func_0012AB48("# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n",
                  t->kernel_count - 1, t->kernel_count,
                  t->kernel_count + t->default_count - 1, t->kernel_count + t->default_count,
                  t->kernel_count + t->default_count + t->extended_count - 1);
    __asm__ volatile("mtc0 $0, $6");
    __asm__ volatile("sync.p");
    end = t->kernel_count;
    n = 0;
    if (end > 0x30) {
        func_0012AB48("# TLB over flow (1)");
        func_00132558(1);
    }
    for (e = t->kernel; n < end; n++, e += 4)
        func_00131858(n, e[0], e[1], e[2], e[3]);
    end = n + t->default_count;
    if (end > 0x30) {
        func_0012AB48("# TLB over flow (2)");
        func_00132558(1);
    }
    for (e = t->defaults; n < end; n++, e += 4)
        func_00131858(n, e[0], e[1], e[2], e[3]);
    t->wired = n;
    __asm__ volatile("mtc0 %0, $6" : : "r"(n));
    __asm__ volatile("sync.p");
    if (t->extended_count > 0) {
        end = n + t->extended_count;
        if (end > 0x30) {
            func_0012AB48("# TLB over flow (3)");
            func_00132558(1);
        }
        for (e = t->extended; n < end; n++, e += 4)
            func_00131858(n, e[0], e[1], e[2], e[3]);
    }
    hi = (u32)(n << 13) + 0xE0000000;
    for (k = n; k < 0x30; k++, hi += 0x2000)
        func_00131858(k, 0, hi, 0, 0);
    return n << 13;
}

/* 0x00131EA0, 0x50 bytes. DI: when interrupts are on (Status.EIE), disables them and waits for
 * the bit to clear. Returns 1 if they were on. */
int func_00131EA0(void)
{
    u32 st;

    __asm__ volatile("mfc0 %0, $12" : "=r"(st));
    if ((st & 0x10000) == 0)
        return 0;
    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(st));
    } while (st & 0x10000);
    return 1;
}

/* 0x00131EF0, 0x18 bytes. EI: enables interrupts. Returns whether they were already on. */
int func_00131EF0(void)
{
    u32 st;

    __asm__ volatile("mfc0 %0, $12" : "=r"(st));
    __asm__ volatile("ei");
    return (st & 0x10000) != 0;
}

/* 0x00131F08, 0x60 bytes. Creates the libc semaphores "SceKernelLibc" and "SceKernelLibcEh"
 * (max 1, initially 1). */
void func_00131F08(void)
{
    SemaParam a, b;

    a.option = "SceKernelLibc";
    b.init_count = 1;
    b.option = "SceKernelLibcEh";
    a.max_count = 1;
    a.init_count = 1;
    b.max_count = 1;
    LIBC_SEMA = func_00127DE0(&a);
    LIBC_EH_SEMA = func_00127DE0(&b);
}

/* 0x00131F78, 0x10 bytes. Syscall 0x5A: kernel memory copy. */
int func_00131F78(void *dst, const void *src, int size)
{
    int r;
    __asm__ volatile("move $4, %1\n"
                     "\tmove $5, %2\n"
                     "\tmove $6, %3\n"
                     "\taddiu $3, $0, 0x5A\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r) : "r"(dst), "r"(src), "r"(size) : "$2", "$3", "$4", "$5", "$6", "memory");
    return r;
}

/* 0x00132000, 0x10 bytes. Syscall 0x83: finds a word equal to `value` in kernel memory from
 * `start` to `end` (FindAddress). Returns its address or 0. */
u32 func_00132000(u32 start, u32 end, u32 value)
{
    u32 r;
    __asm__ volatile("move $4, %1\n"
                     "\tmove $5, %2\n"
                     "\tmove $6, %3\n"
                     "\taddiu $3, $0, 0x83\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r) : "r"(start), "r"(end), "r"(value) : "$2", "$3", "$4", "$5", "$6", "memory");
    return r;
}

/* 0x00132010, 0x34 bytes. Reads entry `num` of the kernel syscall table (found by
 * func_00132048). */
int func_00132010(int num)
{
    int value;
    func_00131F78(&value, (const void *)(SYSCALL_TABLE + num * 4), 4);
    return value;
}

/* 0x00132048, 0xFC bytes. Finds the kernel syscall table: installs known handlers as syscalls
 * 0x83 and 0x5A, searches kernel memory for both addresses until the two hits give the same
 * table start, and keeps it. */
void func_00132048(void)
{
    SysPatch *t = PATCH_FIND;
    u32 a, b, ta, tb;

    func_00132148(t[0].num, t[0].addr);
    func_00132148(t[1].num, t[1].addr);
    a = func_00132000(0x80000000, 0x80080000, (u32)func_00131FC0);
    b = func_00132000(0x80000000, 0x80080000, (u32)func_00131F88);
    ta = a - 0x83 * 4;
    tb = b - 0x5A * 4;
    while (ta != tb) {
        if (ta < tb) {
            a = func_00132000(a + 4, 0x80080000, (u32)func_00131FC0);
            ta = a - 0x83 * 4;
        } else {
            b = func_00132000(b + 4, 0x80080000, (u32)func_00131F88);
            tb = b - 0x5A * 4;
        }
    }
    SYSCALL_TABLE = ta;
}

/* 0x00132158, 0x54 bytes. libkernl start-up: libc semaphores, syscall table, timer 3 patch,
 * alarm timer (mode 2) and its start, other set-ups, OSD config patch, TLB patch. */
int func_00132158(void)
{
    func_00131F08();
    func_00132048();
    func_00132638();
    func_001327B0(2);
    func_001329F0();
    func_00128BB8();
    func_00132280();
    func_00131770();
    return func_00133E70();
}

/* 0x001321C0, 0x10 bytes. Syscall 0x5A: kernel memory copy. */
int func_001321C0(void *dst, const void *src, int size)
{
    int r;
    __asm__ volatile("move $4, %1\n"
                     "\tmove $5, %2\n"
                     "\tmove $6, %3\n"
                     "\taddiu $3, $0, 0x5A\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r) : "r"(dst), "r"(src), "r"(size) : "$2", "$3", "$4", "$5", "$6", "memory");
    return r;
}

/* 0x00132218, 0x68 bytes. Tests the OSD config "version" field (bits 13-15): sets it to 1,
 * reads it back, restores the old value. Returns 1 when it read back 0 (old kernel). */
int func_00132218(void)
{
    u32 cfg[2];

    func_00127E90(&cfg[0]);
    cfg[1] = (cfg[0] & 0xFFFF1FFF) | 0x2000;
    func_00127E80(&cfg[1]);
    func_00127E90(&cfg[1]);
    func_00127E80(&cfg[0]);
    return ((cfg[1] >> 13) & 7) == 0;
}

/* 0x00132280, 0xAC bytes. On an old kernel (func_00132218), installs the OSD config patch:
 * word copy as syscall 0x5A, 0x7A8 bytes of code to 0x80074000, syscall 0x5B, then entry 2 of
 * the table at 0x4049A0 at the address the patch gives. */
void func_00132280(void)
{
    SysPatch *t = PATCH_OSDCFG;
    int i;

    if (func_00132218() == 0)
        return;
    func_001321B0(t[0].num, t[0].addr);
    func_001321C0((void *)0x80074000, (const void *)0x004041F8, 0x7A8);
    func_00128060(0);
    func_00128060(2);
    func_001321B0(t[1].num, t[1].addr);
    for (i = 2; i < 3; i++)
        func_001321B0(t[i].num, func_00132208(t[i].num));
}

/* 0x00132330, 0x10 bytes. Syscall 0x5A: kernel memory copy. */
int func_00132330(void *dst, const void *src, int size)
{
    int r;
    __asm__ volatile("move $4, %1\n"
                     "\tmove $5, %2\n"
                     "\tmove $6, %3\n"
                     "\taddiu $3, $0, 0x5A\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r) : "r"(dst), "r"(src), "r"(size) : "$2", "$3", "$4", "$5", "$6", "memory");
    return r;
}

/* 0x00132380, 0x118 bytes. Copies an Exec argument list into the kernel area (KERNEL_ARGS): a
 * pointer table at the start (name, then at most 15 arguments) and the strings from +0x40.
 * Returns the kernel address of the name. */
u32 func_00132380(const char *name, int argc, char **argv)
{
    u32 slot = KERNEL_ARGS;
    u32 text = slot + 0x40;
    u32 strings = text;
    int len;

    func_00132370(PATCH_ARGS[0].num, PATCH_ARGS[0].addr);
    if (argc >= 16)
        argc = 15;
    func_00132330((void *)slot, &text, 4);
    slot += 4;
    len = func_00120A40(name) + 1;
    func_00132330((void *)text, name, len);
    text += len;
    for (; argc > 0; argc--) {
        func_00132330((void *)slot, &text, 4);
        slot += 4;
        len = func_00120A40(*argv) + 1;
        func_00132330((void *)text, *argv, len);
        argv++;
        text += len;
    }
    return strings;
}

/* 0x00132510, 0x48 bytes. LoadExecPS2 wrapper: copies the arguments to the kernel area, sets
 * the TLB up again and calls the kernel LoadExecPS2 with the copies. */
void func_00132510(const char *file, int argc, char **argv)
{
    u32 name = func_00132380(file, argc, argv);
    func_00132498();
    func_00127A20((const char *)name, argc, (char **)(KERNEL_ARGS + 4));
}

/* 0x00132558, 0x28 bytes. Exit wrapper: sets the TLB up again, then Exit(status). */
void func_00132558(int status)
{
    func_00132498();
    func_00127A00(status);
}

/* 0x00132580, 0x4C bytes. ExecOSD wrapper: copies the arguments to the kernel area, sets the
 * TLB up again and calls the kernel ExecOSD with the copies. */
void func_00132580(int argc, char **argv)
{
    func_00132380("", argc, argv);
    func_00132498();
    func_00128200(argc, (char **)(KERNEL_ARGS + 4));
}

/* 0x001325E0, 0x10 bytes. Syscall 0x5A: kernel memory copy. */
int func_001325E0(void *dst, const void *src, int size)
{
    int r;
    __asm__ volatile("move $4, %1\n"
                     "\tmove $5, %2\n"
                     "\tmove $6, %3\n"
                     "\taddiu $3, $0, 0x5A\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r) : "r"(dst), "r"(src), "r"(size) : "$2", "$3", "$4", "$5", "$6", "memory");
    return r;
}

/* 0x00132638, 0xD4 bytes. Unless timer 3 mode bit 0x100 is set, installs a kernel patch: word
 * copy as syscall 0x5A, 0x740 bytes of code to 0x80076000 and 0x28 bytes to 0x82000, syscall
 * 0x5B, then entries 2-7 of the table at 0x405128 at the addresses the patch gives. */
void func_00132638(void)
{
    SysPatch *t = PATCH_T3;
    int i;

    if (T3_MODE & 0x100)
        return;
    func_001325D0(t[0].num, t[0].addr);
    func_001325E0((void *)0x80076000, (const void *)0x004049C0, 0x740);
    func_001325E0((void *)0x00082000, (const void *)0x00405100, 0x28);
    func_00128060(0);
    func_00128060(2);
    func_001325D0(t[1].num, t[1].addr);
    for (i = 2; i < 8; i++)
        func_001325D0(t[i].num, func_00132628(t[i].num));
}

/* 0x00132710, 0x68 bytes. Writes a timer register in kernel mode: disables interrupts, sets
 * Status.ERL (clears EXL), stores the value, then returns to the caller with eret (ErrorEPC =
 * ra); the restored status keeps the old EIE bit. */
void func_00132710(volatile u32 *reg, u32 value)
{
    u32 st, eie;

    __asm__ volatile("mfc0 %0, $12" : "=r"(st));
    eie = st & 0x10000;
    if (eie != 0) {
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(st));
        } while (st & 0x10000);
    }
    __asm__ volatile("mfc0 %0, $12" : "=r"(st));
    __asm__ volatile("sync.p");
    st = ((st | 6) ^ 2) | eie;
    __asm__ volatile("mtc0 %0, $12" : : "r"(st));
    __asm__ volatile("sync.p");
    *reg = value;
    __asm__ volatile("mtc0 $31, $30");     /* ErrorEPC = return address */
    __asm__ volatile("sync.p");
    __asm__ volatile(".word 0x42000018");  /* eret: back to the caller */
}

/* 0x00132780, 0x10 bytes. Sets the timer 2 count. */
void func_00132780(u32 value)
{
    func_00132710((volatile u32 *)0xB0001000, value);
}

/* 0x00132790, 0x10 bytes. Sets the timer 2 mode. */
void func_00132790(u32 value)
{
    func_00132710((volatile u32 *)0xB0001010, value);
}

/* 0x001327A0, 0x10 bytes. Sets the timer 2 compare value. */
void func_001327A0(u32 value)
{
    func_00132710((volatile u32 *)0xB0001020, value);
}

/* 0x001327B0, 0x154 bytes. Starts the alarm system on timer 2 (prescale `mode`): clears the
 * state, links the 128 alarm records of 0x40 bytes into a free list, installs the timer 2
 * interrupt handler and programs the timer. Returns 0, 0x80008001 if already started,
 * 0x80009021 when the handler cannot be added. */
int func_001327B0(u32 mode)
{
    u8 *pool = ALARM_POOL;
    int i, id, was_on;
    u32 m;

    if (TS_HANDLER >= 0)
        return (int)0x80008001;
    TS_TIME = 0;
    TS_USERS = 0;
    func_0011ED38(pool, 0, 0x2000);
    TS_POOL = pool;
    for (i = 0x7F; i >= 0; i--)
        *(u32 *)(pool + i * 0x40) = (u32)(pool + (i + 1) * 0x40);
    *(u32 *)(pool + 0x1FC0) = 0;
    func_00133A80();
    id = func_00127AD0(11, func_00132D50, 0, 0);
    if (id < 0)
        return (int)0x80009021;
    TS_HANDLER = id;
    was_on = func_00131EA0();
    m = ((T2_MODE & 0xFFFFFFFC) | mode) | 0x300;
    if ((m & 0x80) == 0) {
        func_00132780(0);
        m |= 0xC80;
        func_001327A0(0xFFFF);
    }
    func_00132790(m);
    func_00128928(11);
    if (was_on)
        func_00131EF0();
    return 0;
}

/* 0x00132908, 0xB8 bytes. Stops the alarm system: removes the timer 2 handler (then disables
 * its interrupt and stops the timer). Returns 0, 0x80008001 if not started, 0x80000010 while
 * in use. */
int func_00132908(void)
{
    int was_on;

    if (TS_HANDLER < 0)
        return (int)0x80008001;
    if (TS_USERS != 0)
        return (int)0x80000010;
    was_on = func_00131EA0();
    if (func_00127AE0(11, TS_HANDLER) == 0) {
        func_001288C0(11);
        func_00132790(0xC00);
        func_00132780(0);
    }
    TS_TIME = 0;
    TS_HANDLER = -1;
    if (was_on)
        func_00131EF0();
    return 0;
}

/* 0x001329F0, 0x90 bytes. Starts timer 2 counting (unless it already counts: returns 1) and
 * programs the next alarm from the current time. Returns 0. */
int func_001329F0(void)
{
    int was_on = func_00131EA0();
    u32 m = T2_MODE;

    if (m & 0x80) {
        if (was_on)
            func_00131EF0();
        return 1;
    }
    func_00132790((m & 0xFFFFF3FF) | 0x80);
    func_00132B00(func_00132FF8());
    if (was_on)
        func_00131EF0();
    return 0;
}

/* 0x00132A80, 0x7C bytes. Stops timer 2 counting. Returns 1 if it was counting, else 0. */
int func_00132A80(void)
{
    int was_on = func_00131EA0();
    u32 m = T2_MODE;

    if ((m & 0x80) == 0) {
        if (was_on)
            func_00131EF0();
        return 0;
    }
    func_00132790(m & 0xFFFFF37F);
    if (was_on)
        func_00131EF0();
    return 1;
}

/* 0x00132B00, 0x190 bytes. Programs timer 2's compare for the next alarm: the first alarm's due
 * time, moved on over following alarms due within 0x7333 ticks of it; a due time closer than
 * 0x7333 ticks to `now` is set 0x7333 ticks (scaled by the prescale) after the current count.
 * Without alarms the compare is 0. Does nothing while TS_HOLD >= 0. */
void func_00132B00(u64 now)
{
    Alarm *a = TS_HEAD;
    u32 m;
    u64 due, next;
    int shift;

    if (TS_HOLD >= 0)
        return;
    m = T2_MODE;
    if (a == 0) {
        func_001327A0(0);
        func_00132790(m & 0xFFFFF7FF);
        return;
    }
    due = ALARM_DUE(a);
    for (a = a->next; a != 0; a = a->next) {
        next = ALARM_DUE(a);
        if (next >= due + 0x7333)
            break;
        due = next;
    }
    shift = (m & 3) * 4;
    if ((s64)(due - now) < 0x7333) {
        func_001327A0(T2_COUNT + (int)(0x7333ull >> shift));
        func_00132790(m & 0xFFFFF7FF);
    } else {
        func_00132790(m & 0xFFFFF7FF);
        func_001327A0((int)(due >> shift));
    }
}

/* 0x00132C90, 0x84 bytes. Inserts an alarm into the list sorted by due time (after the ones
 * due at the same time or earlier). */
void func_00132C90(Alarm *a)
{
    u64 due = ALARM_DUE(a);
    Alarm *prev = 0;
    Alarm *cur = TS_HEAD;

    while (cur != 0) {
        if (due < ALARM_DUE(cur))
            break;
        prev = cur;
        cur = cur->next;
    }
    a->prev = prev;
    a->next = cur;
    if (cur != 0)
        cur->prev = a;
    if (prev != 0)
        prev->next = a;
    else
        TS_HEAD = a;
}

/* 0x00132D18, 0x38 bytes. Unlinks an alarm from the list. Returns the alarm that followed it. */
Alarm *func_00132D18(Alarm *a)
{
    Alarm *next = a->next;

    if (a->prev != 0)
        a->prev->next = next;
    else
        TS_HEAD = next;
    if (next != 0)
        next->prev = a->prev;
    a->prev = 0;
    return next;
}

#endif /* SW2E_PC */
