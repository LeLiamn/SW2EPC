/*
 * lib_gap_misc.c - small Sony SDK / newlib functions Ghidra did not mark: movie/sound RPC end
 * callbacks, libcdvd callback thread set-up, sceCdRead end callback and internal getter, libdma
 * environment/stall helpers, newlib _cleanup and __ulp, the EE kernel system call stubs, libsif
 * RPC server helpers, file I/O callback, sceSifLoadElf and the exception handler setter.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_GAP_MISC_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Other Sony library functions (PS2-only files, not in sw2e_protos.h). */
void func_00118F00(int *reason);                /* libcdvd: N-command end callback */
void func_00118FA0(void);                       /* libcdvd: callback thread */
int func_0011D0D0(u8 *reent);                   /* _cleanup_r */
int func_00128CA8(int tid);                     /* iWakeupThread workaround */
int func_00128F20(int tid, void *arg);          /* StartThread that clears the saved context */
int func_0012CB40(int op);                      /* file I/O lock */
void func_0012CB70(void);                       /* file I/O unlock */
int func_0012CC68(void);                        /* file I/O client start-up */
int func_00131020(const char *path, const char *section, int *data, int fno);  /* loadfile call */
int func_00131EA0(void);                        /* DI (1 if interrupts were on) */
void func_00131EF0(void);                       /* EI */

/* Kernel call stubs defined further down (address order). */
int func_00127A90(int cause, void *handler);    /* SetVTLBRefillHandler */
int func_00127AA0(int cause, void *handler);    /* SetVCommonHandler */
int func_00127BE0(void *param);                 /* CreateThread */
int func_00127C70(int tid, int prio);           /* ChangeThreadPriority */

/* mpeg_player.c / lib_movie_sound.c small data */
#define G_AC3_A         (*(volatile int *)0x0045CC10)   /* AC-3 output opened in advance */
#define G_SND_RESULT    (*(volatile int *)0x0045CC2C)   /* last result of the 0x560D28 client */
#define G_STREAM_DONE   (*(volatile int *)0x0045CC38)   /* stream call done flag */
#define G_STREAM_START  (*(volatile int *)0x0045CC3C)   /* stream start (0x96) pending */

/* libcdvd state (see cdvd_sdcall.c) */
#define CD_CB_THREAD    (*(volatile int *)0x00401694)   /* callback thread id (0 = none) */
#define CD_CB_REASON_P  ((int *)0x004016E0)
#define CD_CB_PARAM     ((u32 *)0x00563358)             /* ee_thread_t of the callback thread */

/* file I/O (see lib_sif_fileio.c) */
#define FIO_CB_FUNC     (*(void * volatile *)0x00567580)
#define FIO_CB_ARG      (*(void * volatile *)0x00567584)
#define FIO_CB_GP       (*(volatile u32 *)0x005675C0)
#define FIO_INITED      (*(volatile int *)0x00403B5C)

#define IMPURE_PTR      (*(u8 **)0x00403568)            /* _impure_ptr */
#define EXC_HANDLERS    ((u32 *)0x00403EC0)             /* user handlers by exception cause */
#define EXC_DISPATCH    ((void *)0x00131D80)            /* common dispatcher installed in the kernel */

#define D_STADR         (*(volatile u32 *)0x1000E060)   /* DMAC stall address */

static u32 read_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

/* 0x001076A8, 0xC bytes. Whether the AC-3 output was opened in advance (func_00107628). */
int func_001076A8(void)
{
    return G_AC3_A != 0;
}

/* 0x0010B5A8, 0x10 bytes. End callback of the non-waiting 0x560D28 client calls: keeps the
 * first answer word. */
void func_0010B5A8(void *p)
{
    G_SND_RESULT = *(int *)p;
}

/* 0x0010B9E0, 0xC bytes. Last result of the 0x560D28 client. */
int func_0010B9E0(void)
{
    return G_SND_RESULT;
}

/* 0x0010B9F0, 0x14 bytes. End callback of the stream client calls: sets the done flag and
 * clears the pending start. */
void func_0010B9F0(void *p)
{
    (void)p;
    G_STREAM_DONE = 1;
    G_STREAM_START = 0;
}

/* 0x00119070, 0x9C bytes. libcdvd sceCdInitEeCB?: creates and starts the callback thread
 * (entry func_00118FA0, "SceCdCallbackThread") with priority prio and the given stack; when it
 * already exists only changes its priority. Returns 1 when the thread was created, else 0. */
int func_00119070(int prio, void *stack, int stack_size)
{
    u32 *tp = CD_CB_PARAM;

    if (CD_CB_THREAD == 0) {
        tp[3] = stack_size;                 /* stack_size */
        tp[1] = (u32)func_00118FA0;         /* func */
        tp[2] = (u32)stack;                 /* stack */
        tp[5] = prio;                       /* initial_priority */
        tp[8] = (u32)"SceCdCallbackThread"; /* option: the name (string at 0x004224E8) */
        tp[4] = 0;                          /* gp_reg */
        CD_CB_THREAD = func_00127BE0(tp);
        func_00128F20(CD_CB_THREAD, 0);
        return 1;
    }
    func_00127C70(CD_CB_THREAD, prio);
    return 0;
}

/* 0x00119110, 0xB8 bytes. libcdvd: sceCdRead end callback: copies the unaligned head and tail
 * bytes the IOP sent in the (uncached) parameter block to their destinations, both through
 * the uncached mirror and the cached address, then runs the N-command end callback. Block:
 * +0 head count, +4 tail count, +8 head destination, +0xC tail destination, +0x10 head bytes,
 * +0x50 tail bytes. */
void func_00119110(void *param)
{
    volatile int *p = (volatile int *)((u32)param | 0x20000000);
    volatile u8 *src;
    u8 *dst;
    int i;

    if (p[0] > 0) {
        dst = (u8 *)p[2];
        src = (volatile u8 *)p + 0x10;
        for (i = 0; i < p[0]; i++) {
            u8 v = src[i];

            *(volatile u8 *)(((u32)dst | 0x20000000) + i) = v;
            dst[i] = v;
        }
    }
    if (p[1] > 0) {
        dst = (u8 *)p[3];
        src = (volatile u8 *)p + 0x50;
        for (i = 0; i < p[1]; i++) {
            u8 v = src[i];

            *(volatile u8 *)(((u32)dst | 0x20000000) + i) = v;
            dst[i] = v;
        }
    }
    func_00118F00(CD_CB_REASON_P);
}

/* 0x00119C18, 0xB0 bytes. libcdvd debug getter: *out = an internal object for id (0x8001 N-cmd
 * lock, 0x8002/0x8003 buffers 0x401780/0x401700, 0x8004 N-cmd client, 0x8011 S-cmd lock,
 * 0x8012 0x402CC0, 0x8013 receive buffer 0x402880, 0x8014 S-cmd client; others 0). Returns 1. */
int func_00119C18(int id, u32 *out)
{
    u32 v;

    switch (id) {
    case 0x8001:
        v = *(volatile u32 *)0x004016A8;
        break;
    case 0x8003:
        v = 0x00401700;
        break;
    case 0x8002:
        v = 0x00401780;
        break;
    case 0x8004:
        v = 0x00402850;
        break;
    case 0x8011:
        *out = *(volatile u32 *)0x004016AC;
        return 1;
    case 0x8013:
        v = 0x00402880;
        break;
    case 0x8012:
        v = 0x00402CC0;
        break;
    case 0x8014:
        v = 0x00403200;
        break;
    default:
        v = 0;
        break;
    }
    *out = v;
    return 1;
}

/* 0x0011B330, 0x38 bytes. libdma sceDmaGetEnv?: copies the last environment set (20 bytes at
 * 0x5635E0, kept by sceDmaPutEnv) to env; returns env. */
void *func_0011B330(void *env)
{
    const u8 *s = (const u8 *)0x005635E0;
    u8 *d = (u8 *)env;
    int i;

    for (i = 0; i < 20; i++)
        d[i] = s[i];
    return env;
}

/* 0x0011B368, 0x14 bytes. libdma sceDmaPutStallAddr: sets D_STADR, returns the old value. */
u32 func_0011B368(u32 addr)
{
    u32 old = D_STADR;

    D_STADR = addr;
    return old;
}

/* 0x0011B728, 0x14 bytes. libdma sceDmaRestart?: writes back a channel's CHCR (as returned by
 * sceDmaPause); returns the STR bit (8) the channel had before. */
u32 func_0011B728(volatile u32 *chcr, u32 value)
{
    u32 old = *chcr;

    *chcr = value;
    return (old >> 8) & 1;
}

/* 0x0011D0F0, 0x1C bytes. newlib _cleanup: _cleanup_r(_impure_ptr). */
int func_0011D0F0(void)
{
    return func_0011D0D0(IMPURE_PTR);
}

/* 0x0011F9B0, 0xD0 bytes. newlib __ulp: the value of one unit in the last place of x. */
double func_0011F9B0(double x)
{
    union {
        double d;
        u32 w[2];               /* little endian: w[0] low word, w[1] high word */
    } u, a;
    int L;

    u.d = x;
    L = (int)(u.w[1] & 0x7FF00000) - 0x3400000;    /* - (53 - 1) << 20 */
    if (L > 0) {
        a.w[1] = L;
        a.w[0] = 0;
    } else {
        L = -L >> 20;
        if (L < 20) {
            a.w[1] = 0x80000 >> L;
            a.w[0] = 0;
        } else {
            a.w[1] = 0;
            L -= 20;
            a.w[0] = L >= 31 ? 1 : 1u << (31 - L);
        }
    }
    return a.d;
}

/* ---- EE kernel system call stubs (0x001279C0-0x0012825C): each loads the call number in
 * $v1 and runs `syscall`, passing a0-a3/t0-t3 through and returning the kernel's $v0. ---- */

/* 0x001279C0, 0x10 bytes, matching. RFU000_FullReset (syscall 0x0). */
void func_001279C0(void)
{
    __asm__ volatile("addiu $3, $0, 0x0" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001279D0, 0x10 bytes. ResetEE (syscall 0x1). */
int func_001279D0(int init_bits)
{
    int r;

    (void)init_bits;
    __asm__ volatile("addiu $3, $0, 0x1" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001279E0, 0x10 bytes, matching. SetGsCrt (syscall 0x2). */
void func_001279E0(int inter, int omode, int ffmode)
{
    (void)inter;
    (void)omode;
    (void)ffmode;
    __asm__ volatile("addiu $3, $0, 0x2" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001279F0, 0x10 bytes, matching. RFU003 (syscall 0x3). */
void func_001279F0(void)
{
    __asm__ volatile("addiu $3, $0, 0x3" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127A00, 0x10 bytes, matching. Exit (syscall 0x4). */
void func_00127A00(int status)
{
    (void)status;
    __asm__ volatile("addiu $3, $0, 0x4" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127A10, 0x10 bytes, matching. RFU005 (syscall 0x5). */
void func_00127A10(void)
{
    __asm__ volatile("addiu $3, $0, 0x5" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127A20, 0x10 bytes, matching. LoadExecPS2 (syscall 0x6). */
void func_00127A20(const char *file, int argc, char **argv)
{
    (void)file;
    (void)argc;
    (void)argv;
    __asm__ volatile("addiu $3, $0, 0x6" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127A30, 0x10 bytes. ExecPS2 (syscall 0x7). */
int func_00127A30(void *entry, void *gp, int argc, char **argv)
{
    int r;

    (void)entry;
    (void)gp;
    (void)argc;
    (void)argv;
    __asm__ volatile("addiu $3, $0, 0x7" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127A40, 0x10 bytes, matching. RFU008 (syscall 0x8). */
void func_00127A40(void)
{
    __asm__ volatile("addiu $3, $0, 0x8" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127A50, 0x10 bytes, matching. RFU009 (syscall 0x9). */
void func_00127A50(void)
{
    __asm__ volatile("addiu $3, $0, 0x9" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127A60, 0x10 bytes. AddSbusIntcHandler (syscall 0xA). */
int func_00127A60(int cause, void *handler)
{
    int r;

    (void)cause;
    (void)handler;
    __asm__ volatile("addiu $3, $0, 0xA" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127A70, 0x10 bytes. RemoveSbusIntcHandler (syscall 0xB). */
int func_00127A70(int cause)
{
    int r;

    (void)cause;
    __asm__ volatile("addiu $3, $0, 0xB" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127A80, 0x10 bytes. Interrupt2Iop (syscall 0xC). */
int func_00127A80(int cause)
{
    int r;

    (void)cause;
    __asm__ volatile("addiu $3, $0, 0xC" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127A90, 0x10 bytes. SetVTLBRefillHandler (syscall 0xD). */
int func_00127A90(int cause, void *handler)
{
    int r;

    (void)cause;
    (void)handler;
    __asm__ volatile("addiu $3, $0, 0xD" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127AA0, 0x10 bytes. SetVCommonHandler (syscall 0xE). */
int func_00127AA0(int cause, void *handler)
{
    int r;

    (void)cause;
    (void)handler;
    __asm__ volatile("addiu $3, $0, 0xE" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127AB0, 0x10 bytes. SetVInterruptHandler (syscall 0xF). */
int func_00127AB0(int cause, void *handler)
{
    int r;

    (void)cause;
    (void)handler;
    __asm__ volatile("addiu $3, $0, 0xF" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127AC0, 0x10 bytes. AddIntcHandler (syscall 0x10). */
int func_00127AC0(int cause, int (*handler)(int), int next)
{
    int r;

    (void)cause;
    (void)handler;
    (void)next;
    __asm__ volatile("addiu $3, $0, 0x10" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127AD0, 0x10 bytes. AddIntcHandler2 (syscall 0x10). */
int func_00127AD0(int cause, int (*handler)(int), int next, void *arg)
{
    int r;

    (void)cause;
    (void)handler;
    (void)next;
    (void)arg;
    __asm__ volatile("addiu $3, $0, 0x10" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127AE0, 0x10 bytes. RemoveIntcHandler (syscall 0x11). */
int func_00127AE0(int cause, int id)
{
    int r;

    (void)cause;
    (void)id;
    __asm__ volatile("addiu $3, $0, 0x11" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127AF0, 0x10 bytes. AddDmacHandler (syscall 0x12). */
int func_00127AF0(int ch, void *handler, int next)
{
    int r;

    (void)ch;
    (void)handler;
    (void)next;
    __asm__ volatile("addiu $3, $0, 0x12" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B00, 0x10 bytes. AddDmacHandler2 (syscall 0x12). */
int func_00127B00(int ch, void *handler, int next, void *arg)
{
    int r;

    (void)ch;
    (void)handler;
    (void)next;
    (void)arg;
    __asm__ volatile("addiu $3, $0, 0x12" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B10, 0x10 bytes. RemoveDmacHandler (syscall 0x13). */
int func_00127B10(int ch, int id)
{
    int r;

    (void)ch;
    (void)id;
    __asm__ volatile("addiu $3, $0, 0x13" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B20, 0x10 bytes. EnableIntc (syscall 0x14). */
int func_00127B20(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, 0x14" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B30, 0x10 bytes. DisableIntc (syscall 0x15). */
int func_00127B30(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, 0x15" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B40, 0x10 bytes. EnableDmac (syscall 0x16). */
int func_00127B40(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, 0x16" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B50, 0x10 bytes. DisableDmac (syscall 0x17). */
int func_00127B50(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, 0x17" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B60, 0x10 bytes. SetAlarm (patched number, timer 3 alarms) (syscall 0xFC). */
int func_00127B60(u16 time, void *handler, void *arg)
{
    int r;

    (void)time;
    (void)handler;
    (void)arg;
    __asm__ volatile("addiu $3, $0, 0xFC" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B70, 0x10 bytes. ReleaseAlarm (patched number) (syscall 0xFD). */
int func_00127B70(int id)
{
    int r;

    (void)id;
    __asm__ volatile("addiu $3, $0, 0xFD" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B80, 0x10 bytes. iEnableIntc (syscall -0x1A). */
int func_00127B80(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, -0x1A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127B90, 0x10 bytes. iDisableIntc (syscall -0x1B). */
int func_00127B90(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, -0x1B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127BA0, 0x10 bytes. iEnableDmac (syscall -0x1C). */
int func_00127BA0(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, -0x1C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127BB0, 0x10 bytes. iDisableDmac (syscall -0x1D). */
int func_00127BB0(int ch)
{
    int r;

    (void)ch;
    __asm__ volatile("addiu $3, $0, -0x1D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127BC0, 0x10 bytes. iSetAlarm (patched number) (syscall -0xFE). */
int func_00127BC0(u16 time, void *handler, void *arg)
{
    int r;

    (void)time;
    (void)handler;
    (void)arg;
    __asm__ volatile("addiu $3, $0, -0xFE" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127BD0, 0x10 bytes. iReleaseAlarm (patched number) (syscall -0xFF). */
int func_00127BD0(int id)
{
    int r;

    (void)id;
    __asm__ volatile("addiu $3, $0, -0xFF" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127BE0, 0x10 bytes. CreateThread (syscall 0x20). */
int func_00127BE0(void *param)
{
    int r;

    (void)param;
    __asm__ volatile("addiu $3, $0, 0x20" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127BF0, 0x10 bytes. DeleteThread (syscall 0x21). */
int func_00127BF0(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x21" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C00, 0x10 bytes. StartThread (syscall 0x22). */
int func_00127C00(int tid, void *arg)
{
    int r;

    (void)tid;
    (void)arg;
    __asm__ volatile("addiu $3, $0, 0x22" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C10, 0x10 bytes, matching. ExitThread (syscall 0x23). */
void func_00127C10(void)
{
    __asm__ volatile("addiu $3, $0, 0x23" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127C20, 0x10 bytes, matching. ExitDeleteThread (syscall 0x24). */
void func_00127C20(void)
{
    __asm__ volatile("addiu $3, $0, 0x24" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127C30, 0x10 bytes. TerminateThread (syscall 0x25). */
int func_00127C30(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x25" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C40, 0x10 bytes. iTerminateThread (syscall -0x26). */
int func_00127C40(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, -0x26" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C50, 0x10 bytes. DisableDispatchThread (syscall 0x27). */
int func_00127C50(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x27" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C60, 0x10 bytes. EnableDispatchThread (syscall 0x28). */
int func_00127C60(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x28" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C70, 0x10 bytes. ChangeThreadPriority (syscall 0x29). */
int func_00127C70(int tid, int prio)
{
    int r;

    (void)tid;
    (void)prio;
    __asm__ volatile("addiu $3, $0, 0x29" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C80, 0x10 bytes. iChangeThreadPriority (syscall -0x2A). */
int func_00127C80(int tid, int prio)
{
    int r;

    (void)tid;
    (void)prio;
    __asm__ volatile("addiu $3, $0, -0x2A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127C90, 0x10 bytes. RotateThreadReadyQueue (syscall 0x2B). */
int func_00127C90(int prio)
{
    int r;

    (void)prio;
    __asm__ volatile("addiu $3, $0, 0x2B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127CA0, 0x10 bytes. iRotateThreadReadyQueue (syscall -0x2C). */
int func_00127CA0(int prio)
{
    int r;

    (void)prio;
    __asm__ volatile("addiu $3, $0, -0x2C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127CB0, 0x10 bytes. ReleaseWaitThread (syscall 0x2D). */
int func_00127CB0(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x2D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127CC0, 0x10 bytes. iReleaseWaitThread (syscall -0x2E). */
int func_00127CC0(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, -0x2E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127CD0, 0x10 bytes. GetThreadId (syscall 0x2F). */
int func_00127CD0(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x2F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127CE0, 0x10 bytes. ReferThreadStatus (syscall 0x30). */
int func_00127CE0(int tid, void *status)
{
    int r;

    (void)tid;
    (void)status;
    __asm__ volatile("addiu $3, $0, 0x30" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127CF0, 0x10 bytes. iReferThreadStatus (syscall -0x31). */
int func_00127CF0(int tid, void *status)
{
    int r;

    (void)tid;
    (void)status;
    __asm__ volatile("addiu $3, $0, -0x31" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D00, 0x10 bytes, matching. SleepThread (syscall 0x32). */
void func_00127D00(void)
{
    __asm__ volatile("addiu $3, $0, 0x32" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127D10, 0x10 bytes. WakeupThread (syscall 0x33). */
int func_00127D10(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x33" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D20, 0x10 bytes. iWakeupThread (syscall -0x34). */
int func_00127D20(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, -0x34" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D30, 0x10 bytes. CancelWakeupThread (syscall 0x35). */
int func_00127D30(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x35" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D40, 0x10 bytes. iCancelWakeupThread (syscall -0x36). */
int func_00127D40(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, -0x36" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D50, 0x10 bytes. SuspendThread (syscall 0x37). */
int func_00127D50(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x37" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D60, 0x10 bytes. iSuspendThread (syscall -0x38). */
int func_00127D60(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, -0x38" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D70, 0x10 bytes. ResumeThread (syscall 0x39). */
int func_00127D70(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, 0x39" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D80, 0x10 bytes. iResumeThread (syscall -0x3A). */
int func_00127D80(int tid)
{
    int r;

    (void)tid;
    __asm__ volatile("addiu $3, $0, -0x3A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127D90, 0x10 bytes. RFU059 (JoinThread?) (syscall 0x3B). */
int func_00127D90(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x3B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127DA0, 0x10 bytes. SetupThread (syscall 0x3C). */
void * func_00127DA0(void *gp, void *stack, int stack_size, void *args, void *root)
{
    void * r;

    (void)gp;
    (void)stack;
    (void)stack_size;
    (void)args;
    (void)root;
    __asm__ volatile("addiu $3, $0, 0x3C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127DB0, 0x10 bytes. SetupHeap (syscall 0x3D). */
void * func_00127DB0(void *heap, int size)
{
    void * r;

    (void)heap;
    (void)size;
    __asm__ volatile("addiu $3, $0, 0x3D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127DC0, 0x10 bytes. EndOfHeap (syscall 0x3E). */
u8 * func_00127DC0(void)
{
    u8 * r;

    __asm__ volatile("addiu $3, $0, 0x3E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127DD0, 0x10 bytes. RFU063 (syscall 0x3F). */
int func_00127DD0(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x3F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127DE0, 0x10 bytes. CreateSema (syscall 0x40). */
int func_00127DE0(void *param)
{
    int r;

    (void)param;
    __asm__ volatile("addiu $3, $0, 0x40" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127DF0, 0x10 bytes. DeleteSema (syscall 0x41). */
int func_00127DF0(int sema)
{
    int r;

    (void)sema;
    __asm__ volatile("addiu $3, $0, 0x41" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E00, 0x10 bytes. SignalSema (syscall 0x42). */
int func_00127E00(int sema)
{
    int r;

    (void)sema;
    __asm__ volatile("addiu $3, $0, 0x42" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E10, 0x10 bytes. iSignalSema (syscall -0x43). */
int func_00127E10(int sema)
{
    int r;

    (void)sema;
    __asm__ volatile("addiu $3, $0, -0x43" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E20, 0x10 bytes. WaitSema (syscall 0x44). */
int func_00127E20(int sema)
{
    int r;

    (void)sema;
    __asm__ volatile("addiu $3, $0, 0x44" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E30, 0x10 bytes. PollSema (syscall 0x45). */
int func_00127E30(int sema)
{
    int r;

    (void)sema;
    __asm__ volatile("addiu $3, $0, 0x45" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E40, 0x10 bytes. iPollSema (syscall -0x46). */
int func_00127E40(int sema)
{
    int r;

    (void)sema;
    __asm__ volatile("addiu $3, $0, -0x46" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E50, 0x10 bytes. ReferSemaStatus (syscall 0x47). */
int func_00127E50(int sema, void *status)
{
    int r;

    (void)sema;
    (void)status;
    __asm__ volatile("addiu $3, $0, 0x47" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E60, 0x10 bytes. iReferSemaStatus (syscall -0x48). */
int func_00127E60(int sema, void *status)
{
    int r;

    (void)sema;
    (void)status;
    __asm__ volatile("addiu $3, $0, -0x48" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E70, 0x10 bytes. RFU073 (syscall 0x49). */
int func_00127E70(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x49" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127E80, 0x10 bytes, matching. SetOsdConfigParam (syscall 0x4A). */
void func_00127E80(u32 *param)
{
    (void)param;
    __asm__ volatile("addiu $3, $0, 0x4A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127E90, 0x10 bytes, matching. GetOsdConfigParam (syscall 0x4B). */
void func_00127E90(u32 *param)
{
    (void)param;
    __asm__ volatile("addiu $3, $0, 0x4B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127EA0, 0x10 bytes, matching. GetGsHParam (syscall 0x4C). */
void func_00127EA0(int *p0, int *p1, int *p2, int *p3)
{
    (void)p0;
    (void)p1;
    (void)p2;
    (void)p3;
    __asm__ volatile("addiu $3, $0, 0x4C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127EB0, 0x10 bytes, matching. GetGsVParam (syscall 0x4D). */
void func_00127EB0(int *p0, int *p1, int *p2, int *p3)
{
    (void)p0;
    (void)p1;
    (void)p2;
    (void)p3;
    __asm__ volatile("addiu $3, $0, 0x4D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127EC0, 0x10 bytes, matching. SetGsHParam (syscall 0x4E). */
void func_00127EC0(int p0, int p1, int p2, int p3)
{
    (void)p0;
    (void)p1;
    (void)p2;
    (void)p3;
    __asm__ volatile("addiu $3, $0, 0x4E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127ED0, 0x10 bytes, matching. SetGsVParam (syscall 0x4F). */
void func_00127ED0(int p0, int p1, int p2, int p3)
{
    (void)p0;
    (void)p1;
    (void)p2;
    (void)p3;
    __asm__ volatile("addiu $3, $0, 0x4F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00127EE0, 0x10 bytes. RFU080 (CreateEventFlag?) (syscall 0x50). */
int func_00127EE0(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x50" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127EF0, 0x10 bytes. RFU081 (DeleteEventFlag?) (syscall 0x51). */
int func_00127EF0(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x51" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F00, 0x10 bytes. RFU082 (SetEventFlag?) (syscall 0x52). */
int func_00127F00(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x52" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F10, 0x10 bytes. RFU083 (iSetEventFlag?) (syscall -0x53). */
int func_00127F10(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, -0x53" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F20, 0x10 bytes. RFU084 (ClearEventFlag?) (syscall 0x54). */
int func_00127F20(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x54" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F30, 0x10 bytes. RFU085 (iClearEventFlag?) (syscall -0x55). */
int func_00127F30(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, -0x55" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F40, 0x10 bytes. RFU086 (WaitEventFlag?) (syscall 0x56). */
int func_00127F40(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x56" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F50, 0x10 bytes. RFU087 (PollEventFlag?) (syscall 0x57). */
int func_00127F50(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x57" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F60, 0x10 bytes. RFU088 (iPollEventFlag?) (syscall -0x58). */
int func_00127F60(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, -0x58" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F70, 0x10 bytes. RFU089 (ReferEventFlagStatus?) (syscall 0x59). */
int func_00127F70(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x59" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F80, 0x10 bytes. RFU090 (iReferEventFlagStatus?) (syscall -0x5A). */
int func_00127F80(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, -0x5A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127F90, 0x10 bytes. RFU091 (GetEntryAddress?) (syscall 0x5B). */
int func_00127F90(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x5B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127FA0, 0x10 bytes. EnableIntcHandler (syscall 0x5C). */
int func_00127FA0(int cause, int id)
{
    int r;

    (void)cause;
    (void)id;
    __asm__ volatile("addiu $3, $0, 0x5C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127FB0, 0x10 bytes. iEnableIntcHandler (syscall -0x5C). */
int func_00127FB0(int cause, int id)
{
    int r;

    (void)cause;
    (void)id;
    __asm__ volatile("addiu $3, $0, -0x5C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127FC0, 0x10 bytes. DisableIntcHandler (syscall 0x5D). */
int func_00127FC0(int cause, int id)
{
    int r;

    (void)cause;
    (void)id;
    __asm__ volatile("addiu $3, $0, 0x5D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127FD0, 0x10 bytes. iDisableIntcHandler (syscall -0x5D). */
int func_00127FD0(int cause, int id)
{
    int r;

    (void)cause;
    (void)id;
    __asm__ volatile("addiu $3, $0, -0x5D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127FE0, 0x10 bytes. EnableDmacHandler (syscall 0x5E). */
int func_00127FE0(int ch, int id)
{
    int r;

    (void)ch;
    (void)id;
    __asm__ volatile("addiu $3, $0, 0x5E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00127FF0, 0x10 bytes. iEnableDmacHandler (syscall -0x5E). */
int func_00127FF0(int ch, int id)
{
    int r;

    (void)ch;
    (void)id;
    __asm__ volatile("addiu $3, $0, -0x5E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128000, 0x10 bytes. DisableDmacHandler (syscall 0x5F). */
int func_00128000(int ch, int id)
{
    int r;

    (void)ch;
    (void)id;
    __asm__ volatile("addiu $3, $0, 0x5F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128010, 0x10 bytes. iDisableDmacHandler (syscall -0x5F). */
int func_00128010(int ch, int id)
{
    int r;

    (void)ch;
    (void)id;
    __asm__ volatile("addiu $3, $0, -0x5F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128020, 0x10 bytes, matching. KSeg0 (syscall 0x60). */
void func_00128020(int on)
{
    (void)on;
    __asm__ volatile("addiu $3, $0, 0x60" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128030, 0x10 bytes. EnableCache (syscall 0x61). */
int func_00128030(int cache)
{
    int r;

    (void)cache;
    __asm__ volatile("addiu $3, $0, 0x61" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128040, 0x10 bytes. DisableCache (syscall 0x62). */
int func_00128040(int cache)
{
    int r;

    (void)cache;
    __asm__ volatile("addiu $3, $0, 0x62" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128050, 0x10 bytes. GetCop0 (syscall 0x63). */
u32 func_00128050(int reg)
{
    u32 r;

    (void)reg;
    __asm__ volatile("addiu $3, $0, 0x63" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128060, 0x10 bytes, matching. FlushCache (syscall 0x64). */
void func_00128060(int mode)
{
    (void)mode;
    __asm__ volatile("addiu $3, $0, 0x64" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128070, 0x10 bytes. CpuConfig (syscall 0x66). */
u32 func_00128070(u32 config)
{
    u32 r;

    (void)config;
    __asm__ volatile("addiu $3, $0, 0x66" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128080, 0x10 bytes. iGetCop0 (syscall -0x67). */
u32 func_00128080(int reg)
{
    u32 r;

    (void)reg;
    __asm__ volatile("addiu $3, $0, -0x67" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128090, 0x10 bytes, matching. iFlushCache (syscall -0x68). */
void func_00128090(int mode)
{
    (void)mode;
    __asm__ volatile("addiu $3, $0, -0x68" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001280A0, 0x10 bytes. iCpuConfig (syscall -0x6A). */
u32 func_001280A0(u32 config)
{
    u32 r;

    (void)config;
    __asm__ volatile("addiu $3, $0, -0x6A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001280B0, 0x10 bytes, matching. sceSifStopDma (syscall 0x6B). */
void func_001280B0(void)
{
    __asm__ volatile("addiu $3, $0, 0x6B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001280C0, 0x10 bytes, matching. SetCPUTimerHandler (syscall 0x6C). */
void func_001280C0(void *handler)
{
    (void)handler;
    __asm__ volatile("addiu $3, $0, 0x6C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001280D0, 0x10 bytes, matching. SetCPUTimer (syscall 0x6D). */
void func_001280D0(int compare)
{
    (void)compare;
    __asm__ volatile("addiu $3, $0, 0x6D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001280E0, 0x10 bytes, matching. SetOsdConfigParam2 (syscall 0x6E). */
void func_001280E0(void *config, int size, int offset)
{
    (void)config;
    (void)size;
    (void)offset;
    __asm__ volatile("addiu $3, $0, 0x6E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001280F0, 0x10 bytes, matching. GetOsdConfigParam2 (syscall 0x6F). */
void func_001280F0(void *config, int size, int offset)
{
    (void)config;
    (void)size;
    (void)offset;
    __asm__ volatile("addiu $3, $0, 0x6F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128100, 0x10 bytes. GsGetIMR (syscall 0x70). */
u64 func_00128100(void)
{
    u64 r;

    __asm__ volatile("addiu $3, $0, 0x70" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128110, 0x10 bytes. iGsGetIMR (syscall -0x70). */
u64 func_00128110(void)
{
    u64 r;

    __asm__ volatile("addiu $3, $0, -0x70" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128120, 0x10 bytes. GsPutIMR (syscall 0x71). */
u64 func_00128120(u64 imr)
{
    u64 r;

    (void)imr;
    __asm__ volatile("addiu $3, $0, 0x71" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128130, 0x10 bytes. iGsPutIMR (syscall -0x71). */
u64 func_00128130(u64 imr)
{
    u64 r;

    (void)imr;
    __asm__ volatile("addiu $3, $0, -0x71" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128140, 0x10 bytes, matching. SetPgifHandler (syscall 0x72). */
void func_00128140(void *handler)
{
    (void)handler;
    __asm__ volatile("addiu $3, $0, 0x72" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128150, 0x10 bytes. SetVSyncFlag (syscall 0x73). */
int func_00128150(u32 *flag, u64 *value)
{
    int r;

    (void)flag;
    (void)value;
    __asm__ volatile("addiu $3, $0, 0x73" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128160, 0x10 bytes, matching. SetSyscall (syscall 0x74). */
void func_00128160(int number, void *address)
{
    (void)number;
    (void)address;
    __asm__ volatile("addiu $3, $0, 0x74" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128170, 0x10 bytes, matching. _print (kernel printf) (syscall 0x75). */
void func_00128170(const char *fmt)
{
    (void)fmt;
    __asm__ volatile("addiu $3, $0, 0x75" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128180, 0x10 bytes. sceSifDmaStat (syscall 0x76). */
int func_00128180(u32 id)
{
    int r;

    (void)id;
    __asm__ volatile("addiu $3, $0, 0x76" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128190, 0x10 bytes. isceSifDmaStat (syscall -0x76). */
int func_00128190(u32 id)
{
    int r;

    (void)id;
    __asm__ volatile("addiu $3, $0, -0x76" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001281A0, 0x10 bytes. sceSifSetDma (syscall 0x77). */
u32 func_001281A0(void *dma, int count)
{
    u32 r;

    (void)dma;
    (void)count;
    __asm__ volatile("addiu $3, $0, 0x77" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001281B0, 0x10 bytes. isceSifSetDma (syscall -0x77). */
u32 func_001281B0(void *dma, int count)
{
    u32 r;

    (void)dma;
    (void)count;
    __asm__ volatile("addiu $3, $0, -0x77" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001281C0, 0x10 bytes. sceSifSetDChain (syscall 0x78). */
int func_001281C0(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x78" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001281D0, 0x10 bytes, matching. isceSifSetDChain (syscall -0x78). */
void func_001281D0(void)
{
    __asm__ volatile("addiu $3, $0, -0x78" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x001281E0, 0x10 bytes. sceSifSetReg (syscall 0x79). */
int func_001281E0(u32 reg, u32 value)
{
    int r;

    (void)reg;
    (void)value;
    __asm__ volatile("addiu $3, $0, 0x79" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001281F0, 0x10 bytes. sceSifGetReg (syscall 0x7A). */
u32 func_001281F0(u32 reg)
{
    u32 r;

    (void)reg;
    __asm__ volatile("addiu $3, $0, 0x7A" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128200, 0x10 bytes, matching. ExecOSD (syscall 0x7B). */
void func_00128200(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    __asm__ volatile("addiu $3, $0, 0x7B" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128210, 0x10 bytes. Deci2Call (syscall 0x7C). */
int func_00128210(int func, u32 *param)
{
    int r;

    (void)func;
    (void)param;
    __asm__ volatile("addiu $3, $0, 0x7C" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128220, 0x10 bytes, matching. PSMode (syscall 0x7D). */
void func_00128220(void)
{
    __asm__ volatile("addiu $3, $0, 0x7D" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
}

/* 0x00128230, 0x10 bytes. MachineType (syscall 0x7E). */
int func_00128230(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x7E" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128240, 0x10 bytes. GetMemorySize (syscall 0x7F). */
int func_00128240(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x7F" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x00128250, 0x10 bytes. kernel TLB set-up (RFU130?) (syscall 0x82). */
int func_00128250(void)
{
    int r;

    __asm__ volatile("addiu $3, $0, 0x82" : : : "$3");
    __asm__ volatile("syscall 0" : : : "$2", "memory");
    __asm__ volatile("move %0, $2" : "=r"(r));
    return r;
}

/* 0x001284D0, 0x8 bytes, matching. System call stub: returns -1 (_fstat? / _isatty?; no caller). */
int func_001284D0(int fd)
{
    (void)fd;
    return -1;
}

/* 0x0012B39C, 0x4 bytes. A lone `jr ra` after the cache write-back function, with no caller: its
 * delay slot is the next function's first instruction (dead code; written as an empty
 * function). */
void func_0012B39C(void)
{
}

/* 0x0012BC98, 0x8C bytes. libsif RPC call request handler (command 0x8000000A): queues the
 * server data of the request on its data queue, copies the request (packet address, client,
 * function number, sizes, buffers, mode, record id) into it and wakes the server thread when
 * it is waiting. Server data: +0x0C size, +0x1C client, +0x20 packet, +0x24 function, +0x28
 * receive, +0x2C rsize, +0x30 rmode, +0x34 rid, +0x3C link, +0x40 queue; queue: +0 thread,
 * +4 active, +0x0C first, +0x10 last. */
void func_0012BC98(void *pkt, void *data)
{
    u8 *p = (u8 *)pkt;
    u8 *sd = *(u8 **)(p + 0x34);
    u8 *qd = *(u8 **)(sd + 0x40);

    (void)data;
    if (*(u8 **)(qd + 0x0C) != 0)
        *(u8 **)(*(u8 **)(qd + 0x10) + 0x3C) = sd;
    else
        *(u8 **)(qd + 0x0C) = sd;
    *(u8 **)(qd + 0x10) = sd;
    *(u32 *)(sd + 0x20) = *(u32 *)(p + 0x14);
    *(u32 *)(sd + 0x1C) = *(u32 *)(p + 0x1C);
    *(u32 *)(sd + 0x24) = *(u32 *)(p + 0x20);
    *(u32 *)(sd + 0x0C) = *(u32 *)(p + 0x24);
    *(u32 *)(sd + 0x28) = *(u32 *)(p + 0x28);
    *(u32 *)(sd + 0x2C) = *(u32 *)(p + 0x2C);
    *(u32 *)(sd + 0x30) = *(u32 *)(p + 0x30);
    *(u32 *)(sd + 0x34) = *(u32 *)(p + 0x10);
    if (*(int *)(qd + 0) < 0 || *(int *)(qd + 4) != 0)
        return;
    func_00128CA8(*(int *)(qd + 0));
}

/* 0x0012C000, 0xD0 bytes. libsif sceSifRegisterRpc: with interrupts off, fills the server data
 * (+0 id, +4 function, +8 buffer, +0x10 cancel function, +0x14 cancel buffer, +0x38 next,
 * +0x3C link, +0x40 queue) and appends it to the queue's server list (queue +8). */
void func_0012C000(u8 *sd, int sid, void *func, void *buf, void *cfunc, void *cbuf, u8 *qd)
{
    u8 *s;

    func_00131EA0();
    *(u32 *)(sd + 0x3C) = 0;
    *(u32 *)(sd + 0x38) = 0;
    *(int *)(sd + 0x00) = sid;
    *(void **)(sd + 0x04) = func;
    *(void **)(sd + 0x08) = buf;
    *(void **)(sd + 0x10) = cfunc;
    *(void **)(sd + 0x14) = cbuf;
    *(u8 **)(sd + 0x40) = qd;
    s = *(u8 **)(qd + 8);
    if (s == 0) {
        *(u8 **)(qd + 8) = sd;
    } else {
        while (*(u8 **)(s + 0x38) != 0)
            s = *(u8 **)(s + 0x38);
        *(u8 **)(s + 0x38) = sd;
    }
    func_00131EF0();
}

/* 0x0012CB80, 0xA0 bytes. File I/O: sets the callback the 0x80000013 command handler calls
 * (function, argument and the caller's gp), starting the client first when needed. Under the
 * file I/O lock (command 0x1B). Returns the previous function. */
void *func_0012CB80(void *func, void *arg)
{
    void *old;
    int was_on;

    func_0012CB40(0x1B);
    if (FIO_INITED == 0)
        func_0012CC68();
    was_on = func_00131EA0();
    old = FIO_CB_FUNC;
    FIO_CB_ARG = arg;
    FIO_CB_FUNC = func;
    FIO_CB_GP = read_gp();
    if (was_on != 0)
        func_00131EF0();
    func_0012CB70();
    return old;
}

/* 0x00131148, 0x28 bytes. sceSifLoadElf: func_00131020 with section "all" (string at
 * 0x00423AF8) and call 1, like sceSifLoadElfPart. */
int func_00131148(const char *path, int *data)
{
    return func_00131020(path, "all", data, 1);
}

/* 0x00131680, 0x84 bytes. Sets the user handler of exception cause 1..13 (table 0x403EC0) and
 * points the kernel vector at the common dispatcher 0x00131D80 (causes 1-3 through
 * SetVTLBRefillHandler, the others through SetVCommonHandler). Returns the old handler, or -1
 * for a bad cause. */
int func_00131680(int cause, void *handler)
{
    int old;

    if ((u32)(cause - 1) >= 13)
        return -1;
    old = (int)EXC_HANDLERS[cause];
    EXC_HANDLERS[cause] = (u32)handler;
    if ((u32)(cause - 1) < 3)
        func_00127A90(cause, EXC_DISPATCH);
    else
        func_00127AA0(cause, EXC_DISPATCH);
    return old;
}

#endif /* SW2E_PC */
