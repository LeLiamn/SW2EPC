/*
 * libkernl_misc.c - Sony libkernl (and libipu start-up): IPU initialisation, newlib system call
 * glue (_write / _read on the DECI2 TTY, _sbrk, _fstat stubs), V-blank wait, D-cache range
 * write-back / invalidation, interrupt-safe INTC/DMAC enables, the "top thread" that runs
 * WakeupThread / RotateThreadReadyQueue / SuspendThread requested from interrupt handlers,
 * DelayThread, StartThread with a cleared context, DECI2 calls and the DECI2 TTY, the small
 * libkernl printf (scePrintf / sio printf / snprintf) and the SIF command layer set-up
 * (sceSifInitCmd, command handlers, software registers), 0x00127750-0x0012AFEC.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIBKERNL_MISC_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/*
 * Argument lists as the library sees them: the EE GCC EABI (64-bit registers) spills the unnamed
 * arguments into consecutive 8-byte slots and passes the address of the first one; every
 * argument (int, pointer, long long, double) takes one slot.
 */
typedef u8 *VaList;
#define VA_START(ap, last) ((ap) = (VaList)__builtin_next_arg(last))
#define VA_SLOT(ap, T)     (*(T *)(((ap) += 8) - 8))

/* ---------------------------------------------------------------------------------------------
 * Hardware registers
 * ------------------------------------------------------------------------------------------ */

#define IPU_CMD     (*(volatile u32 *)0x10002000)
#define IPU_CTRL    (*(volatile int *)0x10002010)      /* bit 31 = busy */
#define IPU_IN_FIFO ((volatile u8 *)0x10007010)
#define D_STAT      (*(volatile u32 *)0x1000E010)
#define D5_CHCR     (*(volatile u32 *)0x1000C000)      /* SIF0 channel */
#define INTC_STAT   (*(volatile u32 *)0x1000F000)
#define SIO_ISR     (*(volatile u32 *)0x1000F130)
#define SIO_TXFIFO  (*(volatile u8 *)0x1000F180)

#define STATUS_EIE  0x10000

/* ---------------------------------------------------------------------------------------------
 * Structures (layouts from the field offsets the code uses)
 * ------------------------------------------------------------------------------------------ */

/* Kernel semaphore parameters (CreateSema). */
typedef struct SemaParam {
    int count;                  /* +0x00 */
    int max_count;              /* +0x04 */
    int init_count;             /* +0x08 */
    int wait_threads;           /* +0x0C */
    u32 attr;                   /* +0x10 */
    const char *option;         /* +0x14 */
} SemaParam;

/* Kernel thread parameters / status (CreateThread, ReferThreadStatus). */
typedef struct ThreadParam {
    int status;                 /* +0x00 0x10 = dormant */
    void *func;                 /* +0x04 */
    u8 *stack;                  /* +0x08 */
    int stack_size;             /* +0x0C */
    void *gp_reg;               /* +0x10 */
    int initial_priority;       /* +0x14 */
    int current_priority;       /* +0x18 */
    u32 attr;                   /* +0x1C */
    const char *option;         /* +0x20 */
} ThreadParam;

/* Requests from interrupt handlers to the top thread (0x00563A08): a 512-entry ring. */
typedef struct KRequest {
    u8 kind;                    /* 0 WakeupThread, 1 RotateThreadReadyQueue, 2 SuspendThread */
    u8 arg;                     /* thread id or priority */
} KRequest;

typedef struct KRing {
    u32 rd;                     /* +0x00 */
    u32 wr;                     /* +0x04 */
    KRequest e[512];            /* +0x08 */
} KRing;

/* TTY input queue (0x00563E40). */
typedef struct TtyQueue {
    int size;                   /* +0x00 */
    int count;                  /* +0x04 */
    u8 *rptr;                   /* +0x08 */
    u8 *wptr;                   /* +0x0C */
    u8 data[1];                 /* +0x10 */
} TtyQueue;

/* DECI2 TTY state (0x00563F50), also the option of the DECI2 socket. */
typedef struct TtyInfo {
    int socket;                 /* +0x00 */
    int wlen;                   /* +0x04 bytes left to send */
    int rlen;                   /* +0x08 bytes received in the current packet */
    int busy;                   /* +0x0C a write is in progress */
    u8 *wbuf;                   /* +0x10 send position (uncached) */
    u8 *rbuf;                   /* +0x14 receive buffer (uncached) */
    TtyQueue *queue;            /* +0x18 */
} TtyInfo;

/* SIF command handler slot (12 bytes). */
typedef struct SifHandler {
    void (*handler)(void *pkt, void *arg);
    void *arg;
    void *gp;
} SifHandler;

/* SIF command layer state (0x00564358). */
typedef struct SifCmdData {
    void *pktbuf;               /* +0x00 */
    void *unused;               /* +0x04 */
    int iopbuf;                 /* +0x08 IOP command buffer address */
    SifHandler *sys;            /* +0x0C */
    int nsys;                   /* +0x10 */
    SifHandler *usr;            /* +0x14 */
    int nusr;                   /* +0x18 */
    int *sregs;                 /* +0x1C */
} SifCmdData;

typedef int (*PutFn)(void *arg, int *max, int c);

/* ---------------------------------------------------------------------------------------------
 * Globals
 * ------------------------------------------------------------------------------------------ */

#define g_ipu_iq_tables     ((u8 *)0x00403A30)          /* 8 qwords: intra + non-intra matrices */
#define g_ipu_vq_clut       ((u8 *)0x00403A80)          /* 2 qwords */
#define g_tty_ready         (*(int *)0x00403AB0)
#define g_heap_end          (*(u8 **)0x00403AB4)
#define g_top_tid           (*(int *)0x00403AB8)
#define g_tty_line_len      (*(int *)0x00403AC0)
#define g_sifcmd_ready      (*(int *)0x00403AC8)
#define g_top_sema          (*(int *)0x00563A00)
#define g_top_stack         ((u8 *)0x00563600)
#define g_kring             ((KRing *)0x00563A08)
#define g_deci2_tty_buf     ((u8 *)0x20563E10)          /* uncached */
#define g_tty_queue         ((TtyQueue *)0x00563E40)
#define g_tty               ((TtyInfo *)0x00563F50)
#define g_tty_send_pkt      ((u8 *)0x20563F80)          /* uncached */
#define g_tty_recv_buf      ((u8 *)0x205640C0)          /* uncached */
#define g_tty_line          ((char *)0x00564200)        /* 128 bytes */
#define g_sif_pktbuf        ((u8 *)0x00564280)
#define g_sif_pktbuf_u      ((u8 *)0x20564280)
#define g_sif_unused_u      ((u8 *)0x20564300)
#define g_sif_init_pkt      ((u32 *)0x00564340)         /* 0x14 bytes */
#define g_sif_dmac_id       (*(int *)0x00564354)
#define g_sifcmd            ((SifCmdData *)0x00564358)
#define g_sif_sys_handlers  ((SifHandler *)0x00564380)  /* 32 */
#define g_sif_sregs         ((int *)0x00564500)         /* 32 */

#define S_INTERNAL_ERROR    ((const char *)0x00423578)  /* "## internel error in libkernl.a!\n" */
#define S_TOP_THREAD        ((const char *)0x004235A0)  /* "SceKerneltopThread" */
#define S_DELAY_THREAD      ((const char *)0x004235B8)  /* "SceKernelDelayThread" */
#define S_TTY_TOO_BIG       ((const char *)0x004235D0)  /* "TTY: packet size larger than expect\n" */
#define S_TTY_RECV_ERR      ((const char *)0x004235F8)  /* "TTY: receive error" */
#define S_TTY_SEND_ERR      ((const char *)0x00423610)  /* "TTY: send err %d\n" */
#define S_TTY_WLEN_ERR      ((const char *)0x00423628)  /* "TTY: err ti->wlen=%08x\n" */
#define S_FMT_FRACTION      ((const char *)0x00423640)  /* "0.%d" */
#define S_FMT_EXP_PLUS      ((const char *)0x00423648)  /* "e+%d" */
#define S_FMT_EXP           ((const char *)0x00423650)  /* "e%d" */
#define S_HEX_LOWER         ((const char *)0x00423670)  /* "0123456789abcdef" */
#define S_HEX_UPPER         ((const char *)0x00423688)  /* "0123456789ABCDEF" */

/* ---------------------------------------------------------------------------------------------
 * Callees outside the packet
 * ------------------------------------------------------------------------------------------ */

int func_00131EA0(void);                                /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                               /* EI */
int *func_0011CD28(void);                               /* __errno */
void func_001276D8(int mode);                           /* IPU / DMA reset helper */
int func_00127AF0(int ch, void *handler, int next);     /* AddDmacHandler (syscall 0x12) */
int func_00127B10(int ch, int id);                      /* RemoveDmacHandler (syscall 0x13) */
int func_00127B20(int ch);                              /* EnableIntc (syscall 0x14) */
int func_00127B30(int ch);                              /* DisableIntc (syscall 0x15) */
int func_00127B40(int ch);                              /* EnableDmac (syscall 0x16) */
int func_00127B50(int ch);                              /* DisableDmac (syscall 0x17) */
int func_00127B80(int ch);                              /* iEnableIntc (syscall -0x1A) */
int func_00127B90(int ch);                              /* iDisableIntc (syscall -0x1B) */
int func_00127BA0(int ch);                              /* iEnableDmac (syscall -0x1C) */
int func_00127BB0(int ch);                              /* iDisableDmac (syscall -0x1D) */
int func_00127BE0(ThreadParam *p);                      /* CreateThread (syscall 0x20) */
int func_00127C00(int tid, void *arg);                  /* StartThread (syscall 0x22) */
int func_00127C70(int tid, int prio);                   /* ChangeThreadPriority (syscall 0x29) */
int func_00127C90(int prio);                            /* RotateThreadReadyQueue (syscall 0x2B) */
int func_00127CD0(void);                                /* GetThreadId (syscall 0x2F) */
int func_00127CE0(int tid, ThreadParam *st);            /* ReferThreadStatus (syscall 0x30) */
int func_00127D10(int tid);                             /* WakeupThread (syscall 0x33) */
int func_00127D20(int tid);                             /* iWakeupThread (syscall -0x34) */
int func_00127D50(int tid);                             /* SuspendThread (syscall 0x37) */
int func_00127D60(int tid);                             /* iSuspendThread (syscall -0x38) */
u8 *func_00127DC0(void);                                /* EndOfHeap (syscall 0x3E) */
int func_00127DE0(SemaParam *p);                        /* CreateSema (syscall 0x40) */
int func_00127DF0(int sema);                            /* DeleteSema (syscall 0x41) */
int func_00127E10(int sema);                            /* iSignalSema (syscall -0x43) */
int func_00127E20(int sema);                            /* WaitSema (syscall 0x44) */
void func_00128060(int mode);                           /* FlushCache (syscall 0x64) */
int func_00128150(u32 *flag, u64 *value);               /* SetVSyncFlag (syscall 0x73) */
int func_001281C0(void);                                /* sceSifSetDChain (syscall 0x78) */
int func_001281E0(u32 reg, u32 value);                  /* sceSifSetReg (syscall 0x79) */
u32 func_001281F0(u32 reg);                             /* sceSifGetReg (syscall 0x7A) */
int func_00128210(int func, u32 *param);                /* Deci2Call (syscall 0x7C) */
void func_0012B1A8(void);                               /* SIF0 DMA interrupt handler */
u32 func_0012B128(u32 cid, void *pkt, int size, void *src, void *dest, int extra);
                                                        /* sceSifSendCmd */
void func_00132558(int status);                         /* _exit */
u64 func_00133980(int hi, int usec);                    /* microseconds to bus clocks */
u32 func_00133B30(u64 clocks, void *handler, int arg);  /* alarm: calls handler later */

/* ---------------------------------------------------------------------------------------------
 * Functions of this file, declared before use
 * ------------------------------------------------------------------------------------------ */

int func_001288B0(void);
int func_00128990(int ch);
int func_001289F8(int ch);
void func_00128630(u32 start, u32 end);
void func_00128770(u32 start, u32 end);
int func_00128F20(int tid, void *arg);
int func_00129098(int id, int time, int a2, int sema);
int func_001290C0(int proto, void *opt, void *handler);
int func_00129130(int s, int dest);
int func_00129160(int s);
int func_001291E0(int s, u8 *buf, int len);
int func_00129218(int s, u8 *buf, int len);
int func_001292D0(const char *s);
TtyQueue *func_001292F8(int size);
void func_00129320(TtyQueue *q);
void func_00129360(TtyQueue *q);
void func_001293A0(int event, int param, TtyInfo *ti);
int func_00129538(const char *buf, int len);
int func_001296B0(char *buf, int len);
int func_00129780(void);
int func_00129840(int c);
void func_00129878(int c);
int func_00129928(int c);
int func_00129BC8(PutFn put, void *arg, int max, const char *fmt, VaList ap);
int func_0012A988(PutFn put, void *arg, int *remain, const char *fmt, ...);
int func_0012A8E0(char **pp, int *count, int c);
int func_0012A938(void *arg, int *max, int c);
int func_0012A960(void *arg, int *max, int c);
int func_0012AB48(const char *fmt, ...);
void func_0012ABC8(u8 *pkt, SifCmdData *cd);
void func_0012ABE8(u8 *pkt, SifCmdData *cd);
void func_00128AE0(KRing *ring);

/* ---------------------------------------------------------------------------------------------
 * CPU helpers (inline asm)
 * ------------------------------------------------------------------------------------------ */

static u32 cop0_status(void)
{
    u32 r;

    __asm__ volatile("mfc0 %0, $12" : "=r"(r));
    return r;
}

static u32 cop0_taglo(void)
{
    u32 r;

    __asm__ volatile("mfc0 %0, $28" : "=r"(r));
    return r;
}

static void cpu_sync(void)
{
    __asm__ volatile("sync");
}

static void cpu_di(void)
{
    __asm__ volatile("di");
}

static void cpu_ei(void)
{
    __asm__ volatile("ei");
}

static void *cpu_gp(void)
{
    void *gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

/* One quadword store into a FIFO. */
static void qword_copy(volatile u8 *dst, const u8 *src)
{
    __asm__ volatile("lq $8, 0(%0)\n\tsq $8, 0(%1)" : : "r"(src), "r"(dst) : "$8", "memory");
}

/* Kernel call -0x2F with a0 left holding `a0` (the code passes the target thread id). */
static int syscall_m2f(int a0)
{
    int r;

    /* separate statements: CodeWarrior refuses one multi-line block with mixed operands */
    __asm__ volatile("move $4, %0" : : "r"(a0) : "$4");
    __asm__ volatile("addiu $3, $0, -47" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

static void ipu_wait(void)
{
    while (IPU_CTRL < 0) {
    }
}

/* ---------------------------------------------------------------------------------------------
 * IPU
 * ------------------------------------------------------------------------------------------ */

/* 0x00127750, 0x238 bytes. sceIpuInit: resets the IPU, clears its input (BCLR), loads the
 * intra and non-intra quantiser matrices (SETIQ, 8 quadwords from 0x403A30), the VQ colour table
 * (SETVQ, 2 quadwords from 0x403A80) and zero thresholds (SETTH), then resets again. */
void func_00127750(void)
{
    func_001276D8(1);
    IPU_CTRL = 0x40000000;                  /* reset */
    ipu_wait();
    IPU_CMD = 0;                            /* BCLR */
    ipu_wait();

    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x00);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x10);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x20);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x30);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x40);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x40);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x40);
    qword_copy(IPU_IN_FIFO, g_ipu_iq_tables + 0x40);
    IPU_CMD = 0x50000000;                   /* SETIQ intra */
    ipu_wait();
    IPU_CMD = 0x58000000;                   /* SETIQ non-intra */
    ipu_wait();

    qword_copy(IPU_IN_FIFO, g_ipu_vq_clut + 0x00);
    qword_copy(IPU_IN_FIFO, g_ipu_vq_clut + 0x10);
    IPU_CMD = 0x60000000;                   /* SETVQ */
    ipu_wait();
    IPU_CMD = 0x90000000;                   /* SETTH 0, 0 */
    ipu_wait();

    IPU_CTRL = 0x40000000;
    ipu_wait();
    IPU_CMD = 0;
    ipu_wait();
}

/* ---------------------------------------------------------------------------------------------
 * newlib system call glue
 * ------------------------------------------------------------------------------------------ */

/* 0x00128260, 0xC bytes. Forgets that the DECI2 TTY was opened. */
void func_00128260(void)
{
    g_tty_ready = 0;
}

/* 0x00128270, 0x90 bytes. Waits for the next V-blank start: clears the INTC V-blank status (with
 * interrupts off), spins until it is set again, and clears it once more. */
void func_00128270(void)
{
    int was_on;

    was_on = func_00131EA0();
    INTC_STAT = 4;
    cpu_sync();
    if (was_on != 0) {
        func_00131EF0();
    }
    while ((INTC_STAT & 4) == 0) {
    }
    was_on = func_00131EA0();
    INTC_STAT = 4;
    cpu_sync();
    if (was_on != 0) {
        func_00131EF0();
    }
}

/* 0x00128300, 0xA4 bytes. Waits for the next V-blank start or the kernel's v-sync flag
 * (SetVSyncFlag), clears the INTC V-blank status and returns the 64-bit value the kernel stored
 * with the flag. */
u64 func_00128300(void)
{
    u32 flag;
    u64 value;
    int was_on;

    flag = 0;
    func_00128150(&flag, &value);
    was_on = func_00131EA0();
    INTC_STAT = 4;
    cpu_sync();
    if (was_on != 0) {
        func_00131EF0();
    }
    while ((INTC_STAT & 4) == 0 && flag == 0) {
    }
    was_on = func_00131EA0();
    INTC_STAT = 4;
    cpu_sync();
    if (was_on != 0) {
        func_00131EF0();
    }
    return value;
}

/* 0x001283A8, 0x7C bytes. _write: stdout and stderr (1, 2) go to the DECI2 TTY (opened on first
 * use); other descriptors fail with -1. */
int func_001283A8(int fd, const char *buf, int len)
{
    if ((u32)(fd - 1) < 2) {
        if (g_tty_ready == 0) {
            if (func_00129780() == 0) {
                return -1;
            }
            g_tty_ready = 1;
        }
        return func_00129538(buf, len);
    }
    return -1;
}

/* 0x00128428, 0x74 bytes. _read: stdin (0) reads from the DECI2 TTY (opened on first use);
 * other descriptors fail with -1. */
int func_00128428(int fd, char *buf, int len)
{
    if (fd == 0) {
        if (g_tty_ready == 0) {
            if (func_00129780() == 0) {
                return -1;
            }
            g_tty_ready = 1;
        }
        return func_001296B0(buf, len);
    }
    return -1;
}

/* 0x001284A0, 0x28 bytes. System call stub: errno = EIO (5), returns -1 (_open?). */
int func_001284A0(void)
{
    *func_0011CD28() = 5;
    return -1;
}

/* 0x001284C8, 0x8 bytes, matching. System call stub: returns -1 (_close?). */
int func_001284C8(int fd)
{
    return -1;
}

/* 0x001284D8, 0x8 bytes, matching. System call stub: returns -1 (_lseek?). */
int func_001284D8(int fd, int off, int whence)
{
    return -1;
}

/* 0x001284E0, 0xAC bytes. _sbrk: moves the heap end by `incr` with interrupts disabled; fails
 * with errno = ENOMEM (12) and -1 when it would pass EndOfHeap(). Returns the old end. */
u8 *func_001284E0(int incr)
{
    u32 eie;
    u8 *old;
    u8 *end;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        do {
            cpu_di();
            cpu_sync();
        } while ((cop0_status() & STATUS_EIE) != 0);
    }
    old = g_heap_end;
    end = old + incr;
    if (func_00127DC0() < end) {
        *func_0011CD28() = 12;
        if (eie != 0) {
            cpu_ei();
        }
        return (u8 *)-1;
    }
    g_heap_end = end;
    if (eie != 0) {
        cpu_ei();
    }
    return old;
}

/* 0x00128590, 0x8 bytes, matching. System call stub returning 1 (isatty?). */
int func_00128590(int fd)
{
    return 1;
}

/* 0x00128598, 0x14 bytes. _fstat: every file is a character device (st_mode? = 0x2000, the
 * 64-bit field at +0x48 cleared). */
int func_00128598(int fd, u8 *st)
{
    *(u64 *)(st + 0x48) = 0;
    *(int *)(st + 0x04) = 0x2000;
    return 0;
}

/* 0x001285B0, 0x8 bytes, matching. System call stub returning 1 (_getpid?). */
int func_001285B0(void)
{
    return 1;
}

/* 0x001285B8, 0x28 bytes, matching. _kill?: sending a signal to process 1 (ourselves) exits with the
 * signal number as status; returns 0. */
int func_001285B8(int pid, int sig)
{
    if (pid == 1) {
        func_00132558(sig);
    }
    return 0;
}

/* 0x001285E0, 0x28 bytes. System call stub: errno = EIO (5), returns -1. */
int func_001285E0(void)
{
    *func_0011CD28() = 5;
    return -1;
}

/* 0x00128608, 0x28 bytes. System call stub: errno = EIO (5), returns -1. */
int func_00128608(void)
{
    *func_0011CD28() = 5;
    return -1;
}

/* ---------------------------------------------------------------------------------------------
 * Data cache
 * ------------------------------------------------------------------------------------------ */

/* 0x00128630, 0xA4 bytes. Writes back and invalidates the data cache lines holding addresses in
 * [start, end]: walks the 64 sets of both ways, reads each tag (index load tag) and writes back /
 * invalidates the line by index when its address is in range. */
void func_00128630(u32 start, u32 end)
{
    int i;
    u32 addr;

    for (i = 0; i < 0x1000; i += 0x40) {
        cpu_sync();
        __asm__ volatile("cache 0x10, 0(%0)" : : "r"(i));          /* DXLTG way 0 */
        cpu_sync();
        addr = (cop0_taglo() & 0xFFFFF000) + i;
        if (!(addr < start) && !(end < addr)) {
            cpu_sync();
            __asm__ volatile("cache 0x14, 0(%0)" : : "r"(i));      /* DXWBIN way 0 */
            cpu_sync();
        }
        cpu_sync();
        __asm__ volatile("cache 0x10, 1(%0)" : : "r"(i));          /* DXLTG way 1 */
        cpu_sync();
        addr = (cop0_taglo() & 0xFFFFF000) + i;
        if (!(addr < start) && !(end < addr)) {
            cpu_sync();
            __asm__ volatile("cache 0x14, 1(%0)" : : "r"(i));      /* DXWBIN way 1 */
            cpu_sync();
        }
        cpu_sync();
    }
}

/* 0x001286D8, 0x7C bytes. SyncDCache: writes back the data cache over [start, end] (64-byte
 * aligned), with interrupts off when they were on. */
void func_001286D8(u32 start, u32 end)
{
    u32 eie;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        func_00131EA0();
    }
    func_00128630(start & 0xFFFFFFC0, end & 0xFFFFFFC0);
    if (eie != 0) {
        func_00131EF0();
    }
}

/* 0x00128758, 0x14 bytes. iSyncDCache: func_00128630 on the 64-byte aligned range, for
 * interrupt handlers (no interrupt switching). */
void func_00128758(u32 start, u32 end)
{
    func_00128630(start & 0xFFFFFFC0, end & 0xFFFFFFC0);
}

/* 0x00128770, 0xA4 bytes. Invalidates (without write-back) the data cache lines holding
 * addresses in [start, end], both ways, by index (same walk as func_00128630). */
void func_00128770(u32 start, u32 end)
{
    int i;
    u32 addr;

    for (i = 0; i < 0x1000; i += 0x40) {
        cpu_sync();
        __asm__ volatile("cache 0x10, 0(%0)" : : "r"(i));          /* DXLTG way 0 */
        cpu_sync();
        addr = (cop0_taglo() & 0xFFFFF000) + i;
        if (!(addr < start) && !(end < addr)) {
            cpu_sync();
            __asm__ volatile("cache 0x16, 0(%0)" : : "r"(i));      /* DXIN way 0 */
            cpu_sync();
        }
        cpu_sync();
        __asm__ volatile("cache 0x10, 1(%0)" : : "r"(i));          /* DXLTG way 1 */
        cpu_sync();
        addr = (cop0_taglo() & 0xFFFFF000) + i;
        if (!(addr < start) && !(end < addr)) {
            cpu_sync();
            __asm__ volatile("cache 0x16, 1(%0)" : : "r"(i));      /* DXIN way 1 */
            cpu_sync();
        }
        cpu_sync();
    }
}

/* 0x00128818, 0x7C bytes. InvalidDCache: invalidates the data cache over [start, end] (64-byte
 * aligned), with interrupts off when they were on. */
void func_00128818(u32 start, u32 end)
{
    u32 eie;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        func_00131EA0();
    }
    func_00128770(start & 0xFFFFFFC0, end & 0xFFFFFFC0);
    if (eie != 0) {
        func_00131EF0();
    }
}

/* 0x00128898, 0x14 bytes. iInvalidDCache: func_00128770 on the 64-byte aligned range, for
 * interrupt handlers. */
void func_00128898(u32 start, u32 end)
{
    func_00128770(start & 0xFFFFFFC0, end & 0xFFFFFFC0);
}

/* ---------------------------------------------------------------------------------------------
 * Interrupt-safe INTC / DMAC enables
 * ------------------------------------------------------------------------------------------ */

/* 0x001288B0, 0x10 bytes. Returns 1 when the Status IE bit is clear (interrupts masked, e.g.
 * inside a handler), else 0. */
int func_001288B0(void)
{
    return (cop0_status() ^ 1) & 1;
}

/* 0x001288C0, 0x68 bytes. DisableIntc(ch) with interrupts off around the kernel call. */
int func_001288C0(int ch)
{
    u32 eie;
    int r;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        func_00131EA0();
    }
    r = func_00127B30(ch);
    cpu_sync();
    if (eie != 0) {
        func_00131EF0();
    }
    return r;
}

/* 0x00128928, 0x68 bytes. EnableIntc(ch) with interrupts off around the kernel call. */
int func_00128928(int ch)
{
    u32 eie;
    int r;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        func_00131EA0();
    }
    r = func_00127B20(ch);
    cpu_sync();
    if (eie != 0) {
        func_00131EF0();
    }
    return r;
}

/* 0x00128990, 0x68 bytes. DisableDmac(ch) with interrupts off around the kernel call. */
int func_00128990(int ch)
{
    u32 eie;
    int r;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        func_00131EA0();
    }
    r = func_00127B50(ch);
    cpu_sync();
    if (eie != 0) {
        func_00131EF0();
    }
    return r;
}

/* 0x001289F8, 0x68 bytes. EnableDmac(ch) with interrupts off around the kernel call. */
int func_001289F8(int ch)
{
    u32 eie;
    int r;

    eie = cop0_status() & STATUS_EIE;
    if (eie != 0) {
        func_00131EA0();
    }
    r = func_00127B40(ch);
    cpu_sync();
    if (eie != 0) {
        func_00131EF0();
    }
    return r;
}

/* 0x00128A60, 0x20 bytes. iEnableIntc(ch) followed by a sync. */
int func_00128A60(int ch)
{
    int r;

    r = func_00127B80(ch);
    cpu_sync();
    return r;
}

/* 0x00128A80, 0x20 bytes. iDisableIntc(ch) followed by a sync. */
int func_00128A80(int ch)
{
    int r;

    r = func_00127B90(ch);
    cpu_sync();
    return r;
}

/* 0x00128AA0, 0x20 bytes. iEnableDmac(ch) followed by a sync. */
int func_00128AA0(int ch)
{
    int r;

    r = func_00127BA0(ch);
    cpu_sync();
    return r;
}

/* 0x00128AC0, 0x20 bytes. iDisableDmac(ch) followed by a sync. */
int func_00128AC0(int ch)
{
    int r;

    r = func_00127BB0(ch);
    cpu_sync();
    return r;
}

/* ---------------------------------------------------------------------------------------------
 * Top thread: thread requests made from interrupt handlers
 * ------------------------------------------------------------------------------------------ */

/* 0x00128AE0, 0xD8 bytes. Body of the top thread ("SceKerneltopThread"): waits on its semaphore,
 * takes the next request of the ring and runs it with the thread-level call (WakeupThread,
 * RotateThreadReadyQueue, SuspendThread); an unknown kind prints an internal error. Never
 * returns. */
void func_00128AE0(KRing *ring)
{
    u32 i;
    KRequest *e;

    for (;;) {
        func_00127E20(g_top_sema);
        i = ring->rd & 0x1FF;
        ring->rd = i + 1;
        e = &ring->e[i];
        switch (e->kind) {
        case 1:
            func_00127C90(e->arg);
            break;
        case 0:
            func_00127D10(e->arg);
            break;
        case 2:
            func_00127D50(e->arg);
            break;
        default:
            func_0012AB48(S_INTERNAL_ERROR);
            break;
        }
    }
}

/* 0x00128BB8, 0xEC bytes. Starts the top thread once: semaphore (max 255), thread at priority 0
 * on a 1 KB stack at 0x563600, empty request ring, then lowers the caller to priority 1.
 * Returns the thread id, or -1 when it already runs or a kernel call fails. */
int func_00128BB8(void)
{
    ThreadParam tp;
    SemaParam sp;

    if (g_top_tid > 0) {
        return -1;
    }
    sp.max_count = 0xFF;
    sp.init_count = 0;
    sp.option = S_TOP_THREAD;
    g_top_sema = func_00127DE0(&sp);
    if (g_top_sema < 0) {
        return -1;
    }
    tp.func = (void *)func_00128AE0;
    tp.stack = g_top_stack;
    tp.stack_size = 0x400;
    tp.gp_reg = (void *)0x00464BF0;
    tp.option = S_TOP_THREAD;
    tp.initial_priority = 0;
    g_top_tid = func_00127BE0(&tp);
    if (g_top_tid < 0) {
        func_00127DF0(g_top_sema);
        return -1;
    }
    g_kring->rd = 0;
    g_kring->wr = 0;
    func_00128F20(g_top_tid, g_kring);
    func_00127C70(func_00127CD0(), 1);
    return g_top_tid;
}

/* 0x00128CA8, 0x94 bytes. iWakeupThread(tid) workaround: when the interrupted thread is the
 * target the kernel call is made at once; otherwise a WakeupThread request is queued for the top
 * thread. The queued id is the value kernel call -0x2F returned (as in the machine code). */
int func_00128CA8(int tid)
{
    int id;
    u32 i;

    id = syscall_m2f(tid);
    if (id == tid) {
        return func_00127D20(tid);
    }
    if ((u32)id >= 0x100 || g_top_tid == 0) {
        return -1;
    }
    i = g_kring->wr & 0x1FF;
    g_kring->wr = i + 1;
    g_kring->e[i].kind = 0;
    g_kring->e[i].arg = (u8)id;
    func_00127E10(g_top_sema);
    return id;
}

/* 0x00128D40, 0x7C bytes. iRotateThreadReadyQueue(prio): queues the request for the top thread
 * (priorities below 0x80 only). Returns prio, or -1. */
int func_00128D40(int prio)
{
    u32 i;

    if ((u32)prio >= 0x80 || g_top_tid == 0) {
        return -1;
    }
    i = g_kring->wr & 0x1FF;
    g_kring->wr = i + 1;
    g_kring->e[i].kind = 1;
    g_kring->e[i].arg = (u8)prio;
    func_00127E10(g_top_sema);
    return prio;
}

/* 0x00128DC0, 0x98 bytes. iSuspendThread(tid) workaround: like func_00128CA8 with
 * iSuspendThread / a SuspendThread request. */
int func_00128DC0(int tid)
{
    int id;
    u32 i;

    id = syscall_m2f(tid);
    if (id == tid) {
        return func_00127D60(tid);
    }
    if ((u32)id >= 0x100 || g_top_tid == 0) {
        return -1;
    }
    i = g_kring->wr & 0x1FF;
    g_kring->wr = i + 1;
    g_kring->e[i].kind = 2;
    g_kring->e[i].arg = (u8)id;
    func_00127E10(g_top_sema);
    return id;
}

/* 0x00128E58, 0xC8 bytes. DelayThread(usec): sleeps on a fresh semaphore that an alarm signals
 * after `usec` microseconds. Returns 0, 0x80008008 when interrupts are disabled, 0x80008003 when
 * no semaphore can be made, or the alarm's error. */
int func_00128E58(int usec)
{
    SemaParam sp;
    int sema;
    int r;

    if ((cop0_status() & STATUS_EIE) == 0) {
        return 0x80008008;
    }
    sp.max_count = 1;
    sp.option = S_DELAY_THREAD;
    sp.init_count = 0;
    sema = func_00127DE0(&sp);
    if (sema < 0) {
        return 0x80008003;
    }
    r = (int)func_00133B30(func_00133980(0, usec), (void *)func_00129098, sema);
    if (r < 0) {
        func_00127DF0(sema);
        return r;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return 0;
}

/* 0x00128F20, 0x178 bytes. StartThread(tid, arg) that first clears the saved register context at
 * the top of the dormant thread's stack (stack + size - 0x2A0): all quadwords zero, a0 = arg and
 * gp/sp/fp/ra sign-extended to 64 bits. Returns -1 inside an interrupt context or when the thread
 * is not dormant, else StartThread's result. */
int func_00128F20(int tid, void *arg)
{
    ThreadParam st;
    u8 *ctx;
    int r;
    int i;

    if (func_001288B0() != 0) {
        return -1;
    }
    if (func_00131EA0() == 0) {
        return -1;
    }
    r = func_00127CE0(tid, &st);
    if (r < 0) {
        func_00131EF0();
        return r;
    }
    if (st.status != 0x10) {
        func_00131EF0();
        return -1;
    }
    ctx = st.stack + st.stack_size - 0x2A0;
    for (i = 0; i < 28; i++) {
        *(u64 *)(ctx + i * 16) = 0;
        *(u64 *)(ctx + i * 16 + 8) = 0;
    }
    for (i = 32; i < 40; i++) {
        *(u64 *)(ctx + i * 16) = 0;
        *(u64 *)(ctx + i * 16 + 8) = 0;
    }
    *(s64 *)(ctx + 64) = (s64)(int)arg;                     /* a0 */
    for (i = 28; i < 32; i++) {                             /* gp, sp, fp, ra */
        *(s64 *)(ctx + i * 16) = (s64)*(int *)(ctx + i * 16);
        *(u64 *)(ctx + i * 16 + 8) = 0;
    }
    func_00131EF0();
    return func_00127C00(tid, arg);
}

/* 0x00129098, 0x28 bytes. DelayThread's alarm handler: signals the semaphore (fourth argument),
 * re-enables interrupts and returns 0. */
int func_00129098(int id, int time, int a2, int sema)
{
    func_00127E10(sema);
    cpu_sync();
    cpu_ei();
    return 0;
}

/* ---------------------------------------------------------------------------------------------
 * DECI2 calls (Deci2Call parameter blocks)
 * ------------------------------------------------------------------------------------------ */

/* 0x001290C0, 0x44 bytes. sceDeci2Open(protocol, opt, handler): opens a DECI2 socket with the
 * shared receive buffer at 0x563E10 (uncached). */
int func_001290C0(int proto, void *opt, void *handler)
{
    u32 p[4];

    p[0] = proto & 0xFFFF;
    p[1] = (u32)opt;
    p[2] = (u32)handler;
    p[3] = (u32)g_deci2_tty_buf;
    return func_00128210(1, p);
}

/* 0x00129108, 0x24 bytes. sceDeci2Close(s). */
int func_00129108(int s)
{
    u32 p[1];

    p[0] = s;
    return func_00128210(2, p);
}

/* 0x00129130, 0x30 bytes. sceDeci2ReqSend(s, dest). */
int func_00129130(int s, int dest)
{
    u32 p[2];

    p[0] = s;
    p[1] = (int)(signed char)dest;
    return func_00128210(3, p);
}

/* 0x00129160, 0x24 bytes. sceDeci2Poll(s). */
int func_00129160(int s)
{
    u32 p[1];

    p[0] = s;
    return func_00128210(4, p);
}

/* 0x00129188, 0x30 bytes. DECI2 call 0x20 with (byte, word, word) parameters (purpose
 * unknown). */
int func_00129188(int a, int b, int c)
{
    u32 p[3];

    p[0] = a & 0xFF;
    p[1] = b;
    p[2] = c;
    return func_00128210(0x20, p);
}

/* 0x001291B8, 0x24 bytes. DECI2 call 0x21 with one parameter (purpose unknown). */
int func_001291B8(int a)
{
    u32 p[1];

    p[0] = a;
    return func_00128210(0x21, p);
}

/* 0x001291E0, 0x34 bytes. sceDeci2ExRecv(s, buf, len) (call -5). */
int func_001291E0(int s, u8 *buf, int len)
{
    u32 p[3];

    p[0] = s;
    p[1] = (u32)buf;
    p[2] = len & 0xFFFF;
    return func_00128210(-5, p);
}

/* 0x00129218, 0x34 bytes. sceDeci2ExSend(s, buf, len) (call -6). */
int func_00129218(int s, u8 *buf, int len)
{
    u32 p[3];

    p[0] = s;
    p[1] = (u32)buf;
    p[2] = len & 0xFFFF;
    return func_00128210(-6, p);
}

/* 0x00129250, 0x30 bytes. sceDeci2ExReqSend(s, dest) (call -7). */
int func_00129250(int s, int dest)
{
    u32 p[2];

    p[0] = s;
    p[1] = (int)(signed char)dest;
    return func_00128210(-7, p);
}

/* 0x00129280, 0x24 bytes. sceDeci2ExLock(s) (call -8). */
int func_00129280(int s)
{
    u32 p[1];

    p[0] = s;
    return func_00128210(-8, p);
}

/* 0x001292A8, 0x24 bytes. sceDeci2ExUnLock(s) (call -9). */
int func_001292A8(int s)
{
    u32 p[1];

    p[0] = s;
    return func_00128210(-9, p);
}

/* 0x001292D0, 0x24 bytes. sceDeci2KPuts(s) (call 0x10): prints a string on the host. */
int func_001292D0(const char *s)
{
    u32 p[1];

    p[0] = (u32)s;
    return func_00128210(0x10, p);
}

/* ---------------------------------------------------------------------------------------------
 * DECI2 TTY
 * ------------------------------------------------------------------------------------------ */

/* 0x001292F8, 0x24 bytes. Sets up the TTY input queue at 0x563E40 for `size` bytes (empty, both
 * pointers at the data). */
TtyQueue *func_001292F8(int size)
{
    TtyQueue *q;

    q = g_tty_queue;
    q->size = size;
    q->count = 0;
    q->rptr = q->data;
    q->wptr = q->data;
    return q;
}

/* 0x00129320, 0x3C bytes. Queue push step: one more byte, write pointer forward (wrapping). */
void func_00129320(TtyQueue *q)
{
    q->count++;
    q->wptr++;
    if (q->wptr == q->data + q->size) {
        q->wptr = q->data;
    }
}

/* 0x00129360, 0x3C bytes. Queue pop step: one byte less, read pointer forward (wrapping). */
void func_00129360(TtyQueue *q)
{
    q->count--;
    q->rptr++;
    if (q->rptr == q->data + q->size) {
        q->rptr = q->data;
    }
}

/* 0x001293A0, 0x194 bytes. DECI2 event handler of the TTY socket: READ / READDONE (1, 2) receive
 * the packet (param = bytes waiting; 0 = packet complete, its text from offset 12 goes to the
 * input queue), WRITE (3) sends the next part of the output packet, WRITEDONE (4) ends the
 * write. */
void func_001293A0(int event, int param, TtyInfo *ti)
{
    TtyQueue *q;
    u8 *rbuf;
    int n;
    int i;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if ((u32)(ti->rlen + param) >= 0x141) {
                func_0012AB48(S_TTY_TOO_BIG);
            }
            n = func_001291E0(ti->socket, ti->rbuf + ti->rlen, param & 0xFFFF);
            if (n < 0) {
                func_0012AB48(S_TTY_RECV_ERR);
            }
            ti->rlen += n;
        } else {
            rbuf = ti->rbuf;
            for (i = 12; i < *(u16 *)rbuf; i++) {
                q = ti->queue;
                *q->wptr = ti->rbuf[i];
                func_00129320(ti->queue);
            }
            ti->rlen = 0;
        }
        break;
    case 3:
        n = func_00129218(ti->socket, ti->wbuf, ti->wlen & 0xFFFF);
        if (n < 0) {
            func_0012AB48(S_TTY_SEND_ERR, n);
            ti->busy = 0;
        } else {
            ti->wbuf += n;
            ti->wlen -= n;
        }
        break;
    case 4:
        if (ti->wlen != 0) {
            func_0012AB48(S_TTY_WLEN_ERR, ti->wlen);
        }
        ti->busy = 0;
        break;
    }
}

/* 0x00129538, 0x174 bytes. TTY write: copies up to 256 bytes of `buf` into the output packet
 * after its 12-byte header (each '\n' preceded by '\r'), requests the send and polls the socket
 * until the write is done. Returns the bytes taken from `buf`, or -1 (busy / send refused). */
int func_00129538(const char *buf, int len)
{
    TtyInfo *ti;
    u8 *pkt;
    u8 *out;
    int was_on;
    int n;
    int taken;

    ti = g_tty;
    taken = 0;
    n = 0;
    if (ti->busy != 0) {
        return -1;
    }
    was_on = func_00131EA0();
    ti->busy = 1;
    pkt = g_tty_send_pkt;
    ti->wbuf = pkt;
    out = pkt + 12;
    while (--len != -1) {
        if (*buf == '\n') {
            *out++ = '\r';
            n++;
            if (n >= 0x100) {
                break;
            }
        }
        *out++ = *buf++;
        n++;
        taken++;
        if (n >= 0x100) {
            break;
        }
    }
    ti->wlen = n + 12;
    *(u16 *)pkt = ti->wlen;
    if (func_00129130(ti->socket, (signed char)pkt[7]) < 0) {
        ti->busy = 0;
        if (was_on != 0) {
            func_00131EF0();
        }
        return -1;
    }
    while (ti->busy != 0) {
        func_00129160(ti->socket);
    }
    if (was_on != 0) {
        func_00131EF0();
    }
    return taken;
}

/* 0x001296B0, 0xD0 bytes. TTY read: takes bytes from the input queue (spinning while it is
 * empty) until `len` bytes or the end of a line ('\n' or '\r', kept). Returns the count. */
int func_001296B0(char *buf, int len)
{
    TtyQueue *q;
    int i;

    i = 0;
    while (i < len) {
        q = g_tty->queue;
        while (*(volatile int *)&q->count == 0) {
        }
        buf[i] = *g_tty->queue->rptr;
        func_00129360(g_tty->queue);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
        i++;
    }
    return i;
}

/* 0x00129780, 0xBC bytes. Opens the DECI2 TTY: socket for protocol 0x210 with func_001293A0 as
 * handler, empty state, output packet header (protocol 0x210, source 'E', destination 'H'),
 * 256-byte input queue. Returns 1, or 0 when the socket cannot be opened. */
int func_00129780(void)
{
    TtyInfo *ti;
    u8 *pkt;

    func_00128060(0);
    ti = g_tty;
    ti->socket = func_001290C0(0x210, ti, (void *)func_001293A0);
    if (ti->socket < 0) {
        return 0;
    }
    ti->busy = 0;
    ti->wlen = 0;
    ti->rlen = 0;
    ti->rbuf = g_tty_recv_buf;
    pkt = g_tty_send_pkt;
    ti->wbuf = pkt;
    *(u16 *)(pkt + 4) = 0x210;              /* protocol */
    pkt[6] = 'E';                           /* source: EE */
    pkt[7] = 'H';                           /* destination: host */
    *(u32 *)(pkt + 8) = 0;
    *(u16 *)(pkt + 2) = 0;
    ti->queue = func_001292F8(0x100);
    return 1;
}

/* ---------------------------------------------------------------------------------------------
 * Character output
 * ------------------------------------------------------------------------------------------ */

/* 0x00129840, 0x38 bytes. SIO putc: waits for room in the serial transmit FIFO and writes the
 * byte. Returns it. */
int func_00129840(int c)
{
    while ((SIO_ISR & 0x8000) != 0) {
    }
    SIO_TXFIFO = (u8)c;
    return c;
}

/* 0x00129878, 0xB0 bytes. Buffered DECI2 TTY putc: collects characters in the 128-byte line at
 * 0x564200 and prints it (sceDeci2KPuts) at a newline or when it is nearly full. */
void func_00129878(int c)
{
    int n;

    n = g_tty_line_len;
    if (n >= 0x7E) {
        g_tty_line_len = 0;
        g_tty_line[127] = 0;
        func_001292D0(g_tty_line);
        n = g_tty_line_len;
    }
    if (c == '\n') {
        g_tty_line_len = 0;
        g_tty_line[n] = (char)c;
        g_tty_line[n + 1] = 0;
        func_001292D0(g_tty_line);
        return;
    }
    g_tty_line_len = n + 1;
    g_tty_line[n] = (char)c;
}

/* 0x00129928, 0x34 bytes. SIO putc with '\n' sent as "\r\n". */
int func_00129928(int c)
{
    if (c == '\n') {
        func_00129840('\r');
        return func_00129840('\n');
    }
    return func_00129840(c);
}

/* ---------------------------------------------------------------------------------------------
 * printf
 * ------------------------------------------------------------------------------------------ */

/* 0x00129960, 0x90 bytes. Converts the bits of a double to an integer rounded to nearest (ties
 * up): 0 below 2^-53, 9999 from 2^13 on. NOTE: func_001299F0 passes it the result of a
 * double-to-integer conversion, not double bits (kept as in the machine code). */
int func_00129960(u64 bits)
{
    int e;
    u64 m;

    e = (int)(((bits << 1) >> 53)) - 0x433;
    if (e < -0x35) {
        return 0;
    }
    if (e >= 13) {
        return 9999;
    }
    m = ((bits << 12) >> 12) | ((u64)1 << 52);
    if (e < 0) {
        e = -e;
        m >>= (e - 2) & 63;
        if ((m & 3) == 3) {
            m = (m >> 2) + 1;
        } else {
            m >>= 2;
        }
    } else {
        m <<= e;
    }
    return (int)m;
}

/* 0x001299F0, 0x1D8 bytes. Prints a double for %e / %f the short way: sign, then the value scaled
 * into [0.1, 1) as "0.<6 digits>" and the decimal exponent as "e+N" / "e-N". Returns the count
 * of characters output. */
int func_001299F0(PutFn put, void *arg, int *remain, double d)
{
    int count;
    int e;
    int digits;

    count = 0;
    e = 0;
    if (*remain == 0) {
        return 0;
    }
    if (d < 0.0) {
        d = 0.0 - d;
        count = 1;
        put(arg, remain, '-');
        (*remain)--;
    }
    if (d < 0.1) {
        while (d < 0.1) {
            d = d * 10.0;
            e--;
        }
    } else {
        while (d >= 1.0) {
            d = d / 10.0;
            e++;
        }
    }
    d = d * 1000000.0;
    digits = func_00129960((u64)d);
    count += func_0012A988(put, arg, remain, S_FMT_FRACTION, digits);
    if (e >= 0) {
        count += func_0012A988(put, arg, remain, S_FMT_EXP_PLUS, e);
    } else {
        count += func_0012A988(put, arg, remain, S_FMT_EXP, e);
    }
    return count;
}

#define PF_LEFT   0x001     /* '-' */
#define PF_PLUS   0x002     /* '+' */
#define PF_ZERO   0x004     /* '0' */
#define PF_SPACE  0x008     /* ' ' */
#define PF_ALT    0x010     /* '#' */
#define PF_PREC   0x020     /* '.' */
#define PF_LONG   0x040     /* 'l' */
#define PF_SHORT  0x080     /* 'h' */
#define PF_CHAR   0x100     /* %c or a plain character */

#define PF_UVAL(ap, flags) \
    (((flags) & PF_LONG) ? VA_SLOT(ap, u64) : \
     ((flags) & PF_SHORT) ? (u64)(u16)VA_SLOT(ap, int) : (u64)(u32)VA_SLOT(ap, int))
#define PF_SVAL(ap, flags) \
    (((flags) & PF_LONG) ? VA_SLOT(ap, s64) : \
     ((flags) & PF_SHORT) ? (s64)(short)VA_SLOT(ap, int) : (s64)VA_SLOT(ap, int))

/* 0x00129BC8, 0xD14 bytes. The libkernl printf engine: formats `fmt` through put(arg, &max, c)
 * (flags - + 0 space #, width, .precision or .*, h / l sizes, conversions d i u o x X p c s e f;
 * %e and %f both go through func_001299F0). Ends with put(arg, &max, 0). Returns the sum of the
 * put results (the "(null)" text of a null %s and the final 0 are not counted). */
int func_00129BC8(PutFn put, void *arg, int max, const char *fmt, VaList ap)
{
    char buf[32];
    char pre[2];
    char *end;
    char *p;
    const char *s;
    const char *digits;
    int total;
    int flags;
    int width;
    int prec;
    int prelen;
    int len;
    int zeros;
    int pad;
    int c;
    int n;
    int i;
    u64 v;
    s64 sv;
    float f;

    end = &buf[31];
    total = 0;
    while (*fmt != 0) {
        c = (signed char)*fmt;
        flags = 0;
        width = 0;
        prec = 0;
        prelen = 0;
        if (c != '%') {
            total += put(arg, &max, c);
            fmt++;
            continue;
        }

        /* flags, width, precision, size */
        for (;;) {
            fmt++;
            c = *(const u8 *)fmt;
            switch (c) {
            case '-':
                flags |= PF_LEFT;
                continue;
            case '+':
                flags |= PF_PLUS;
                continue;
            case '0':
                flags |= PF_ZERO;
                continue;
            case ' ':
                flags |= PF_SPACE;
                continue;
            case '#':
                flags |= PF_ALT;
                continue;
            case 'l':
                flags |= PF_LONG;
                continue;
            case 'h':
                flags |= PF_SHORT;
                continue;
            case '1': case '2': case '3': case '4': case '5':
            case '6': case '7': case '8': case '9':
                n = 0;
                do {
                    n = n * 10 + (signed char)c - '0';
                    fmt++;
                    c = *(const u8 *)fmt;
                } while ((u32)(c - '0') < 10);
                width = n;
                if (c == 0) {
                    goto next;
                }
                fmt--;
                continue;
            case '.':
                fmt++;
                flags |= PF_PREC;
                if (*fmt == '*') {
                    n = VA_SLOT(ap, int);
                    prec = n > -2 ? n : -1;
                    continue;
                }
                c = *(const u8 *)fmt;
                n = 0;
                while ((u32)(c - '0') < 10) {
                    n = n * 10 + (signed char)c - '0';
                    fmt++;
                    c = *(const u8 *)fmt;
                }
                prec = n > -2 ? n : -1;
                if (c == 0) {
                    goto next;
                }
                fmt--;
                continue;
            }
            break;
        }

        p = end;
        switch (c) {
        case 'o':
            v = PF_UVAL(ap, flags);
            if (v == 0) {
                if (!((flags & PF_PREC) && prec == 0)) {
                    *p-- = '0';
                }
            } else {
                do {
                    *p-- = (char)('0' + (v & 7));
                    v >>= 3;
                } while (v != 0);
                if (flags & PF_ALT) {
                    *p-- = '0';
                }
            }
            s = p + 1;
            len = end - p;
            break;

        case 'x':
        case 'X':
            if (c == 'x') {
                digits = S_HEX_LOWER;
            } else {
                digits = S_HEX_UPPER;
            }
            if (flags & PF_ALT) {
                pre[0] = '0';
                pre[1] = (char)c;
                prelen = 2;
            }
            v = PF_UVAL(ap, flags);
            if (v == 0) {
                prelen = 0;
                if (!((flags & PF_PREC) && prec == 0)) {
                    *p-- = '0';
                }
            } else {
                do {
                    *p-- = digits[v & 15];
                    v >>= 4;
                } while (v != 0);
            }
            s = p + 1;
            len = end - p;
            break;

        case 'p':
            digits = S_HEX_LOWER;
            v = (u64)(u32)VA_SLOT(ap, int);
            if (v == 0) {
                if (!((flags & PF_PREC) && prec == 0)) {
                    *p-- = '0';
                }
            } else {
                do {
                    *p-- = digits[v & 15];
                    v >>= 4;
                } while (v != 0);
            }
            pre[0] = '0';
            pre[1] = 'x';
            prelen = 2;
            s = p + 1;
            len = end - p;
            break;

        case 'd':
        case 'i':
            sv = PF_SVAL(ap, flags);
            if (sv < 0) {
                pre[0] = '-';
                prelen = 1;
            } else if (flags & PF_PLUS) {
                pre[0] = '+';
                prelen = 1;
            } else if (flags & PF_SPACE) {
                pre[0] = ' ';
                prelen = 1;
            }
            if (sv == 0) {
                if (!((flags & PF_PREC) && prec == 0)) {
                    *p-- = '0';
                }
            } else {
                if (!(sv > -1)) {
                    sv = -sv;
                }
                while (sv != 0) {
                    *p-- = (char)('0' + sv % 10);
                    sv = sv / 10;
                }
            }
            s = p + 1;
            len = end - p;
            break;

        case 'u':
            v = PF_UVAL(ap, flags);
            if (v == 0) {
                if (!((flags & PF_PREC) && prec == 0)) {
                    *p-- = '0';
                }
            } else {
                do {
                    *p-- = (char)('0' + v % 10);
                    v = v / 10;
                } while (v != 0);
            }
            s = p + 1;
            len = end - p;
            break;

        case 'e':
        case 'f':
            f = (float)VA_SLOT(ap, double);
            if (f == 0.0f) {
                total += put(arg, &max, '0');
            } else {
                total += func_001299F0(put, arg, &max, (double)f);
            }
            fmt++;
            continue;

        case 's':
            s = (const char *)VA_SLOT(ap, u32);
            if (s == 0) {
                put(arg, &max, '(');
                put(arg, &max, 'n');
                put(arg, &max, 'u');
                put(arg, &max, 'l');
                put(arg, &max, 'l');
                put(arg, &max, ')');
                fmt++;
                continue;
            }
            len = 0;
            if (flags & PF_PREC) {
                if (prec > 0) {
                    while (s[len] != 0) {
                        len++;
                        if (len >= prec) {
                            break;
                        }
                    }
                }
            } else {
                while (s[len] != 0) {
                    len++;
                }
            }
            break;

        case 'c':
            c = (signed char)VA_SLOT(ap, int);
            flags |= PF_CHAR;
            prec = 1;
            *p-- = (char)c;
            s = p + 1;
            len = 1;
            break;

        default:
            if (c == 0) {
                goto next;
            }
            flags |= PF_CHAR;
            prec = 1;
            *p-- = (char)c;
            s = p + 1;
            len = 1;
            break;
        }

        /* padding and output */
        zeros = len < prec ? prec - len : 0;
        width = width - len - prelen - zeros;
        pad = ' ';
        if (flags & PF_CHAR) {
            if ((flags & PF_ZERO) && width >= 1) {
                pad = '0';
            }
        } else if ((flags & (PF_ZERO | PF_PREC)) == PF_ZERO && width >= 1) {
            pad = '0';
        }
        if (flags & PF_LEFT) {
            for (i = 0; i < prelen; i++) {
                total += put(arg, &max, pre[i]);
            }
            for (i = 0; i < zeros; i++) {
                total += put(arg, &max, '0');
            }
            for (i = 0; i < len; i++) {
                total += put(arg, &max, (signed char)s[i]);
            }
            for (i = 0; i < width; i++) {
                total += put(arg, &max, ' ');
            }
        } else {
            if (pad == '0') {
                for (i = 0; i < prelen; i++) {
                    total += put(arg, &max, pre[i]);
                }
                for (i = 0; i < width; i++) {
                    total += put(arg, &max, pad);
                }
            } else {
                for (i = 0; i < width; i++) {
                    total += put(arg, &max, pad);
                }
                for (i = 0; i < prelen; i++) {
                    total += put(arg, &max, pre[i]);
                }
            }
            for (i = 0; i < zeros; i++) {
                total += put(arg, &max, '0');
            }
            for (i = 0; i < len; i++) {
                total += put(arg, &max, (signed char)s[i]);
            }
        }
        fmt++;
    next:
        ;
    }
    put(arg, &max, 0);
    return total;
}

/* 0x0012A8E0, 0x58 bytes. snprintf output callback: stores c at *pp while *count allows (the
 * last place gets 0), counting down. Returns 1, or 0 for a value >= 0x100 (stores 0). */
int func_0012A8E0(char **pp, int *count, int c)
{
    if (*count == 0) {
        return 1;
    }
    if (c < 0x100) {
        if (*count == 1) {
            c = 0;
        }
        **pp = (char)c;
        (*pp)++;
        (*count)--;
        return 1;
    }
    **pp = 0;
    return 0;
}

/* 0x0012A938, 0x28 bytes. Output callback to the buffered DECI2 TTY (func_00129878); the final 0
 * is not printed. Returns 1. */
int func_0012A938(void *arg, int *max, int c)
{
    if (c != 0) {
        func_00129878(c);
    }
    return 1;
}

/* 0x0012A960, 0x28 bytes. Output callback to the serial port (func_00129928); the final 0 is
 * not printed. Returns 1. */
int func_0012A960(void *arg, int *max, int c)
{
    if (c != 0) {
        func_00129928(c);
    }
    return 1;
}

/* 0x0012A988, 0x4C bytes. Nested printf for the float printer: formats with the caller's output
 * and remaining count *remain, then lowers *remain by the result. */
int func_0012A988(PutFn put, void *arg, int *remain, const char *fmt, ...)
{
    VaList ap;
    int r;

    VA_START(ap, fmt);
    r = func_00129BC8(put, arg, *remain, fmt, ap);
    *remain -= r;
    return r;
}

/* 0x0012A9D8, 0x38 bytes. vsnprintf(buf, size, fmt, ap). */
int func_0012A9D8(char *buf, int size, const char *fmt, VaList ap)
{
    char *pos;

    pos = buf;
    return func_00129BC8((PutFn)func_0012A8E0, &pos, size, fmt, ap);
}

/* 0x0012AA10, 0x48 bytes. snprintf(buf, size, fmt, ...). */
int func_0012AA10(char *buf, int size, const char *fmt, ...)
{
    VaList ap;
    char *pos;

    VA_START(ap, fmt);
    pos = buf;
    return func_00129BC8((PutFn)func_0012A8E0, &pos, size, fmt, ap);
}

/* 0x0012AA58, 0x70 bytes. vprintf to the DECI2 TTY (scePrintf's va form), with interrupts off. */
int func_0012AA58(const char *fmt, VaList ap)
{
    int unused;
    int was_on;
    int r;

    unused = 0;
    was_on = func_00131EA0();
    r = func_00129BC8(func_0012A938, &unused, -1, fmt, ap);
    if (was_on != 0) {
        func_00131EF0();
    }
    return r;
}

/* 0x0012AAC8, 0x80 bytes. scePrintf: printf to the DECI2 TTY, with interrupts off. */
int func_0012AAC8(const char *fmt, ...)
{
    VaList ap;
    int unused;
    int was_on;
    int r;

    VA_START(ap, fmt);
    unused = 0;
    was_on = func_00131EA0();
    r = func_00129BC8(func_0012A938, &unused, -1, fmt, ap);
    if (was_on != 0) {
        func_00131EF0();
    }
    return r;
}

/* 0x0012AB48, 0x80 bytes. printf to the serial port (kernel / sio printf), with interrupts off;
 * used for the library's own error messages. */
int func_0012AB48(const char *fmt, ...)
{
    VaList ap;
    int unused;
    int was_on;
    int r;

    VA_START(ap, fmt);
    unused = 0;
    was_on = func_00131EA0();
    r = func_00129BC8(func_0012A960, &unused, -1, fmt, ap);
    if (was_on != 0) {
        func_00131EF0();
    }
    return r;
}

/* ---------------------------------------------------------------------------------------------
 * SIF command layer
 * ------------------------------------------------------------------------------------------ */

/* 0x0012ABC8, 0x20 bytes. System command handler "set software register": sregs[pkt+0x10] =
 * pkt+0x14. */
void func_0012ABC8(u8 *pkt, SifCmdData *cd)
{
    cd->sregs[*(int *)(pkt + 0x10)] = *(int *)(pkt + 0x14);
}

/* 0x0012ABE8, 0xC bytes. System command handler "init": keeps the IOP command buffer address
 * sent by the IOP (pkt+0x10). */
void func_0012ABE8(u8 *pkt, SifCmdData *cd)
{
    cd->iopbuf = *(int *)(pkt + 0x10);
}

/* 0x0012ABF8, 0x18 bytes. sceSifGetSreg(i). */
int func_0012ABF8(int i)
{
    return g_sif_sregs[i];
}

/* 0x0012AC10, 0x1C bytes. sceSifSetSreg(i, v): returns v. */
int func_0012AC10(int i, int v)
{
    g_sif_sregs[i] = v;
    return v;
}

/* 0x0012AC30, 0xC bytes. Returns the SIF command layer state (0x564358). */
SifCmdData *func_0012AC30(void)
{
    return g_sifcmd;
}

/* 0x0012AC40, 0x280 bytes. sceSifInitCmd: once, sets up the command layer state (packet buffers,
 * 32 cleared system handler slots with the init / set-sreg handlers in slots 0 and 1, cleared
 * software registers), restarts the SIF0 chain if it is stopped, installs the SIF0 DMA handler,
 * then either sends the init command at once (IOP buffer known) or waits for the IOP, exchanges
 * the buffer addresses through the SIF registers and sends it. */
void func_0012AC40(void)
{
    SifCmdData *cd;
    SifHandler *h;
    u32 *pkt;
    int i;

    func_00131EA0();
    if (g_sifcmd_ready != 0) {
        func_00131EF0();
        return;
    }
    cd = g_sifcmd;
    g_sifcmd_ready = 1;
    cd->pktbuf = g_sif_pktbuf_u;
    cd->sregs = g_sif_sregs;
    cd->unused = g_sif_unused_u;
    cd->nsys = 32;
    cd->iopbuf = 0;
    cd->sys = g_sif_sys_handlers;
    cd->usr = 0;
    cd->nusr = 0;
    for (h = g_sif_sys_handlers; h < g_sif_sys_handlers + 32; h++) {
        h->handler = 0;
        h->arg = 0;
    }
    for (i = 31; i >= 0; i--) {
        g_sif_sregs[i] = 0;
    }
    g_sif_sys_handlers[0].handler = (void (*)(void *, void *))func_0012ABE8;
    g_sif_sys_handlers[1].handler = (void (*)(void *, void *))func_0012ABC8;
    g_sif_sys_handlers[1].arg = cd;
    g_sif_sys_handlers[0].arg = cd;
    func_00131EF0();

    func_00128060(0);
    if (D_STAT & 0x20) {
        D_STAT = 0x20;
    }
    if (!(D5_CHCR & 0x100)) {
        func_001281C0();
    }
    g_sif_dmac_id = func_00127AF0(5, (void *)func_0012B1A8, 0);
    func_001289F8(5);

    pkt = g_sif_init_pkt;
    cd->iopbuf = func_001281F0(0x80000000);
    if (cd->iopbuf != 0) {
        pkt[4] = (u32)g_sif_pktbuf;
        func_0012B128(0x80000000, pkt, 0x14, 0, 0, 0);
        return;
    }
    while ((func_001281F0(4) & 0x20000) == 0) {
    }
    cd->iopbuf = func_001281F0(2);
    func_001281E0(0x80000000, cd->iopbuf);
    func_001281E0(0x80000001, (u32)cd);
    pkt[4] = (u32)g_sif_pktbuf;
    pkt[3] = 0;
    func_0012B128(0x80000002, pkt, 0x14, 0, 0, 0);
}

/* 0x0012AEC0, 0x34 bytes. sceSifExitCmd: disables the SIF0 DMA channel interrupt, removes the
 * handler and allows a new sceSifInitCmd. */
void func_0012AEC0(void)
{
    func_00128990(5);
    func_00127B10(5, g_sif_dmac_id);
    g_sifcmd_ready = 0;
}

/* 0x0012AEF8, 0x18 bytes. sceSifSetCmdBuffer(handlers, n): installs the user handler table,
 * returns the previous one. */
SifHandler *func_0012AEF8(SifHandler *table, int n)
{
    SifHandler *old;

    old = g_sifcmd->usr;
    g_sifcmd->nusr = n;
    g_sifcmd->usr = table;
    return old;
}

/* 0x0012AF10, 0x18 bytes. sceSifSetSysCmdBuffer(handlers, n): installs the system handler table,
 * returns the previous one. */
SifHandler *func_0012AF10(SifHandler *table, int n)
{
    SifHandler *old;

    old = g_sifcmd->sys;
    g_sifcmd->nsys = n;
    g_sifcmd->sys = table;
    return old;
}

/* 0x0012AF28, 0x78 bytes. sceSifAddCmdHandler(cid, handler, arg): system commands (bit 31 set)
 * go to the system table, others to the user table; the caller's gp is kept with the handler. */
void func_0012AF28(int cid, void *handler, void *arg)
{
    SifHandler *h;

    if (cid < 0) {
        h = &g_sifcmd->sys[cid & 0x7FFFFFFF];
    } else {
        h = &g_sifcmd->usr[cid];
    }
    h->arg = arg;
    h->handler = (void (*)(void *, void *))handler;
    h->gp = cpu_gp();
}

/* 0x0012AFA0, 0x4C bytes. sceSifRemoveCmdHandler(cid): clears the handler of the slot. */
void func_0012AFA0(int cid)
{
    if (cid < 0) {
        g_sifcmd->sys[cid & 0x7FFFFFFF].handler = 0;
    } else {
        g_sifcmd->usr[cid].handler = 0;
    }
}

#endif /* SW2E_PC */
