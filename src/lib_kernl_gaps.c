/*
 * lib_kernl_gaps.c - libkernl kernel-call stubs, TLB exception handlers and kernel patch copy
 * routines, timer helpers, libmpeg motion compensation copies and DMA end handlers, libmc end
 * callbacks: code only reached through tables or never called (gaps between known functions).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_KERNL_GAPS_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

/* ---- hardware registers ---- */
#define T2_MODE    (*(volatile u32 *)0x10001010)
#define IPU_CMD    (*(volatile u32 *)0x10002000)
#define D3_CHCR    (*(volatile u32 *)0x1000B000)   /* from IPU */
#define D3_MADR    (*(volatile u32 *)0x1000B010)
#define D3_QWC     (*(volatile u32 *)0x1000B020)
#define D4_CHCR    (*(volatile u32 *)0x1000B400)   /* to IPU */
#define D4_MADR    (*(volatile u32 *)0x1000B410)
#define D4_QWC     (*(volatile u32 *)0x1000B420)
#define D_STAT     (*(volatile u32 *)0x1000E010)

/* ---- library state ---- */
#define KERNEL_ARGS (*(volatile u32 *)0x00403F00)  /* kernel area for Exec arguments */
#define LIBC_EH_SEMA (*(volatile int *)0x004041F4)
#define TS_INTC_ID (*(volatile int *)0x00405170)   /* timer module INTC handler id, < 0 = off */

/* Callback table entry (16 bytes), as in lib_timer_math.c. */
typedef struct {
    void (*fn)(void *arg, void *own);   /* +0x00 */
    void *own;                          /* +0x04 */
    u32 gp;                             /* +0x08 */
    u32 pad;                            /* +0x0C */
} TableEntry;

#define TS_TABLE (*(TableEntry * volatile *)0x00405188)   /* callback table set by the game */
#define TS_TABLE_COUNT (*(volatile u32 *)0x0040518C)
#define DEFAULT_TABLE ((TableEntry *)0x0056B0C8)           /* 32 built-in entries */

/* libmpeg stream kinds: 10 entries of (id, mask), 64-bit each. */
#define STR_KIND_ID(k)    (((const u64 *)0x004052C0)[(k) * 2])
#define STR_KIND_MASK(k)  (((const u64 *)0x004052C0)[(k) * 2 + 1])

/* libmc (as in libmc_vu0_pad.c). */
#define MC_CLIENT ((void *)0x0056B500)
#define MC_BOUND (*(int *)0x0056B524)
#define MC_INFO_TYPE (*(int **)0x0056B528)
#define MC_INFO_FREE (*(int **)0x0056B52C)
#define MC_INFO_FORMAT (*(int **)0x0056B530)
#define MC_CMD ((int *)0x0056B580)
#define MC_RESULT_BUF ((void *)0x0056CAC0)
#define MC_LAST_CMD (*(int *)0x00405370)   /* command under way (0 = none) */
#define MC_LOCK (*(int *)0x00405374)       /* one command at a time */
#define MC_DONE (*(int *)0x00405378)       /* signalled by the end callbacks */
#define MC_ERR_NOT_BOUND (-100)
#define MC_ERR_BUSY (-200)
#define MC_ERR_RPC (-91)

/* Uncached (KSEG1-like) view of an address: the memory card end callbacks read the RPC
 * receive buffer through it. */
#define UNCACHED(p) ((u8 *)((u32)(p) | 0x20000000))

/* ---- other library functions ---- */
void func_00127A30(void *entry, void *gp, int argc, char **argv);   /* ExecPS2 (syscall 0x07) */
int func_00127E00(int sema);                                /* SignalSema */
int func_00127E10(int sema);                                /* iSignalSema */
int func_00127E30(int sema);                                /* PollSema */
void func_0011ED38(void *p, int c, int n);                  /* memset */
unsigned long long func_001247B0(float x);                  /* __fixunssfdi */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
int func_00131EA0(void);                                    /* DI (1 if interrupts were on) */
int func_00131EF0(void);                                    /* EI */
int func_001318F8(void);                                    /* TLB set-up */
u32 func_00132380(const char *name, int argc, char **argv); /* copies Exec arguments to the kernel area */
void func_00139620(u8 *mp, u32 n);                          /* libmpeg flushbits */

/* ---- this file, in address order ---- */
int func_00131718(u32 *dst, const u32 *src, u32 size);
int func_00131750(int num);
int func_00131760(int num, u32 addr);
int func_00131838(u32 mask, u32 hi, u32 lo0, u32 lo1);
int func_00131848(u32 mask, u32 hi, u32 lo0, u32 lo1);
int func_00131858(int index, u32 mask, u32 hi, u32 lo0, u32 lo1);
int func_00131898(int index, u32 mask, u32 hi, u32 lo0, u32 lo1);
int func_001318A8(int index, u32 *mask, u32 *hi, u32 *lo0, u32 *lo1);
int func_001318B8(int index, u32 *mask, u32 *hi, u32 *lo0, u32 *lo1);
int func_001318C8(u32 hi, u32 *mask, u32 *lo0, u32 *lo1);
int func_001318D8(u32 hi, u32 *mask, u32 *lo0, u32 *lo1);
int func_001318E8(u32 page);
void func_00131B40(void);
void func_00131C80(void);
void func_00131D80(void);
int func_00131F68(void);
int func_00131F88(u32 *dst, const u32 *src, u32 size);
u32 *func_00131FC0(u32 *start, u32 *end, u32 value);
int func_00132148(int num, u32 addr);
int func_001321B0(int num, u32 addr);
int func_001321D0(u32 *dst, const u32 *src, u32 size);
int func_00132208(int num);
int func_00132340(u8 *dst, const u8 *src, u32 size);
int func_00132370(int num, u32 addr);
void func_00132498(void);
void func_001324A0(void *entry, void *gp, int argc, char **argv);
int func_001325D0(int num, u32 addr);
int func_001325F0(u32 *dst, const u32 *src, u32 size);
int func_00132628(int num);
void func_00132778(void);
u32 func_001329C0(void);
u64 func_00133A48(float hz);
TableEntry *func_00133E98(TableEntry *table, u32 count);
int func_00133FD0(int index);
void func_001396F0(u8 *mp, u32 n);
int func_0013E120(int ch, void *arg, void *addr);
int func_0013E268(int ch, void *arg, void *addr);
u64 func_00141090(int kind, s64 ch);
void func_001415C8(void *param);
int func_001415D8(int arg);
void func_00141A58(void *param);
void func_00141E60(void *param);

/* ---------------------------------------------------------------------------------------------
 * EE kernel calls
 * ------------------------------------------------------------------------------------------ */

/* A kernel call: v1 = number, arguments in a0-a3 and t0, result in v0. (The original stubs are
 * `addiu v1, zero, N; syscall; jr ra`, the arguments pass through untouched.) */
static int ksyscall(int num, u32 a0, u32 a1, u32 a2, u32 a3, u32 t0)
{
    int r;

    __asm__ volatile("move $3, %1\n"
                     "\tmove $4, %2\n"
                     "\tmove $5, %3\n"
                     "\tmove $6, %4\n"
                     "\tmove $7, %5\n"
                     "\tmove $8, %6\n"
                     "\tsyscall 0\n"
                     "\tmove %0, $2"
                     : "=r"(r)
                     : "r"(num), "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(t0)
                     : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "memory");
    return r;
}

/* ---------------------------------------------------------------------------------------------
 * Kernel patch: TLB calls
 * ------------------------------------------------------------------------------------------ */

/* 0x00131718, 0x38 bytes. Word copy of `size` bytes (rounded down to words), returns 0. Runs
 * in kernel mode: func_00131770 installs it as syscall 0x5A (kernel memory copy). */
int func_00131718(u32 *dst, const u32 *src, u32 size)
{
    u32 n = size >> 2;
    u32 i;

    for (i = 0; i < n; i++)
        *dst++ = *src++;
    return 0;
}

/* 0x00131750, 0x10 bytes. Syscall 0x5B: entry address of kernel patch entry `num`. */
int func_00131750(int num)
{
    return ksyscall(0x5B, (u32)num, 0, 0, 0, 0);
}

/* 0x00131760, 0x10 bytes. SetSyscall (syscall 0x74): installs `addr` as kernel call `num`. */
int func_00131760(int num, u32 addr)
{
    return ksyscall(0x74, (u32)num, addr, 0, 0, 0);
}

/* 0x00131838, 0x10 bytes. PutTLBEntry (syscall 0x55). */
int func_00131838(u32 mask, u32 hi, u32 lo0, u32 lo1)
{
    return ksyscall(0x55, mask, hi, lo0, lo1, 0);
}

/* 0x00131848, 0x10 bytes. iPutTLBEntry (syscall -0x55). */
int func_00131848(u32 mask, u32 hi, u32 lo0, u32 lo1)
{
    return ksyscall(-0x55, mask, hi, lo0, lo1, 0);
}

/* 0x00131858, 0x10 bytes. SetTLBEntry (syscall 0x56): writes TLB entry `index`. */
int func_00131858(int index, u32 mask, u32 hi, u32 lo0, u32 lo1)
{
    return ksyscall(0x56, (u32)index, mask, hi, lo0, lo1);
}

/* 0x00131898, 0x10 bytes. iSetTLBEntry (syscall -0x56). */
int func_00131898(int index, u32 mask, u32 hi, u32 lo0, u32 lo1)
{
    return ksyscall(-0x56, (u32)index, mask, hi, lo0, lo1);
}

/* 0x001318A8, 0x10 bytes. GetTLBEntry (syscall 0x57): reads TLB entry `index`. */
int func_001318A8(int index, u32 *mask, u32 *hi, u32 *lo0, u32 *lo1)
{
    return ksyscall(0x57, (u32)index, (u32)mask, (u32)hi, (u32)lo0, (u32)lo1);
}

/* 0x001318B8, 0x10 bytes. iGetTLBEntry (syscall -0x57). */
int func_001318B8(int index, u32 *mask, u32 *hi, u32 *lo0, u32 *lo1)
{
    return ksyscall(-0x57, (u32)index, (u32)mask, (u32)hi, (u32)lo0, (u32)lo1);
}

/* 0x001318C8, 0x10 bytes. ProbeTLBEntry (syscall 0x58): finds the entry mapping `hi`. */
int func_001318C8(u32 hi, u32 *mask, u32 *lo0, u32 *lo1)
{
    return ksyscall(0x58, hi, (u32)mask, (u32)lo0, (u32)lo1, 0);
}

/* 0x001318D8, 0x10 bytes. iProbeTLBEntry (syscall -0x58). */
int func_001318D8(u32 hi, u32 *mask, u32 *lo0, u32 *lo1)
{
    return ksyscall(-0x58, hi, (u32)mask, (u32)lo0, (u32)lo1, 0);
}

/* 0x001318E8, 0x10 bytes. ExpandScratchPad (syscall 0x59). */
int func_001318E8(u32 page)
{
    return ksyscall(0x59, page, 0, 0, 0, 0);
}

/* ---------------------------------------------------------------------------------------------
 * TLB / exception handlers (hand-written assembly in the library). Written here as one asm
 * block each, with the original instructions. Doubts: the compiled C function adds a frame the
 * original does not have, the return addresses 0x00131C40 / 0x00131E7C written to EPC are the
 * ORIGINAL addresses of the code after `eret`, and the jalr delay slots are moved before the
 * calls. The save area is 0x00568A80 (registers at +0x10.., hi/hi1/lo/lo1/sa at +0x200..,
 * EPC at +0x228); the user handlers live at 0x00403EB8 (TLB) and 0x00403EC0 + 4 * ExcCode.
 * ------------------------------------------------------------------------------------------ */

/* 0x00131B40, 0x11C bytes. TLB refill / invalid handler (set by func_00131620 for causes 1-3):
 * saves every register, hi/lo (both pipelines) and SA in the save area, then leaves the
 * exception level (EPC = 0x00131C40, IE off, eret) and calls the user TLB handler
 * (status, cause, EPC, BadVAddr, frame) on the save area stack; syscall -0x54 (func_00131C80)
 * then goes back to the faulting code. */
void func_00131B40(void)
{
    __asm__ volatile(
        "lui $26, 0x57\n"   /* 00131b40 */
        "addiu $26, $26, -0x7580\n"   /* 00131b44 */
        "sq $1, 16($26)\n"   /* 00131b48 */
        "sq $2, 32($26)\n"   /* 00131b4c */
        "sq $3, 48($26)\n"   /* 00131b50 */
        "sq $4, 64($26)\n"   /* 00131b54 */
        "sq $5, 80($26)\n"   /* 00131b58 */
        "sq $6, 96($26)\n"   /* 00131b5c */
        "sq $7, 112($26)\n"   /* 00131b60 */
        "sq $8, 128($26)\n"   /* 00131b64 */
        "sq $9, 144($26)\n"   /* 00131b68 */
        "sq $10, 160($26)\n"   /* 00131b6c */
        "sq $11, 176($26)\n"   /* 00131b70 */
        "sq $12, 192($26)\n"   /* 00131b74 */
        "sq $13, 208($26)\n"   /* 00131b78 */
        "sq $14, 224($26)\n"   /* 00131b7c */
        "sq $15, 240($26)\n"   /* 00131b80 */
        "sq $16, 256($26)\n"   /* 00131b84 */
        "sq $17, 272($26)\n"   /* 00131b88 */
        "sq $18, 288($26)\n"   /* 00131b8c */
        "sq $19, 304($26)\n"   /* 00131b90 */
        "sq $20, 320($26)\n"   /* 00131b94 */
        "sq $21, 336($26)\n"   /* 00131b98 */
        "sq $22, 352($26)\n"   /* 00131b9c */
        "sq $23, 368($26)\n"   /* 00131ba0 */
        "sq $24, 384($26)\n"   /* 00131ba4 */
        "sq $25, 400($26)\n"   /* 00131ba8 */
        "sq $28, 448($26)\n"   /* 00131bac */
        "sq $29, 464($26)\n"   /* 00131bb0 */
        "sq $30, 480($26)\n"   /* 00131bb4 */
        "sq $31, 496($26)\n"   /* 00131bb8 */
        "mfhi $2\n"   /* 00131bbc */
        "lui $1, 0x57\n"   /* 00131bc0 */
        "sd $2, -29568($1)\n"   /* 00131bc4 */
        "mfhi1 $2\n"   /* 00131bc8 */
        "lui $1, 0x57\n"   /* 00131bcc */
        "sd $2, -29560($1)\n"   /* 00131bd0 */
        "mflo $2\n"   /* 00131bd4 */
        "lui $1, 0x57\n"   /* 00131bd8 */
        "sd $2, -29552($1)\n"   /* 00131bdc */
        "mflo1 $2\n"   /* 00131be0 */
        "lui $1, 0x57\n"   /* 00131be4 */
        "sd $2, -29544($1)\n"   /* 00131be8 */
        "mfsa $2\n"   /* 00131bec */
        "lui $1, 0x57\n"   /* 00131bf0 */
        "sd $2, -29536($1)\n"   /* 00131bf4 */
        "mfc0 $4, $12\n"   /* 00131bf8 */
        "mfc0 $5, $13\n"   /* 00131bfc */
        "mfc0 $6, $14\n"   /* 00131c00 */
        "mfc0 $7, $8\n"   /* 00131c04 */
        "lui $8, 0x57\n"   /* 00131c08 */
        "addiu $8, $8, -0x7580\n"   /* 00131c0c */
        "lui $1, 0x57\n"   /* 00131c10 */
        "sw $6, -29528($1)\n"   /* 00131c14 */
        "lui $1, 0x13\n"   /* 00131c18 */
        "addiu $1, $1, 0x1c40\n"   /* 00131c1c */
        "mtc0 $1, $14\n"   /* 00131c20 */
        "sync\n"   /* 00131c24 */
        "mfc0 $1, $12\n"   /* 00131c28 */
        "addiu $2, $0, -0x2\n"   /* 00131c2c */
        "and $1, $1, $2\n"   /* 00131c30 */
        "mtc0 $1, $12\n"   /* 00131c34 */
        "sync\n"   /* 00131c38 */
        "eret\n"   /* 00131c3c */
        "lui $1, 0x40\n"   /* 00131c40 */
        "lw $1, 16056($1)\n"   /* 00131c44 */
        "lui $29, 0x57\n"   /* 00131c48 */
        "addiu $29, $29, -0x7580\n"   /* 00131c50 */
        "jalr $31, $1\n"   /* 00131c4c */
        "nop\n"   /* (delay slot moved before the call) */
        "addiu $3, $0, -0x54\n"   /* 00131c54 */
        "syscall 0\n"   /* 00131c58 */
        );
}

/* 0x00131C80, 0xF4 bytes. Kernel call 0x54 of the TLB patch (table 0x403F08): returns from
 * func_00131B40's user handler: clears Status ERL/KSU, restores EPC, hi/lo, SA and every
 * register from the save area, sets Status EXL | IE | user mode and returns (eret) to the
 * faulting instruction. */
void func_00131C80(void)
{
    __asm__ volatile(
        "mfc0 $1, $12\n"   /* 00131c80 */
        "addiu $26, $0, -0x1c\n"   /* 00131c84 */
        "and $1, $1, $26\n"   /* 00131c88 */
        "mtc0 $1, $12\n"   /* 00131c8c */
        "sync\n"   /* 00131c90 */
        "lui $2, 0x57\n"   /* 00131c94 */
        "lw $2, -29528($2)\n"   /* 00131c98 */
        "mtc0 $2, $14\n"   /* 00131c9c */
        "sync\n"   /* 00131ca0 */
        "lui $2, 0x57\n"   /* 00131ca4 */
        "ld $2, -29568($2)\n"   /* 00131ca8 */
        "mthi $2\n"   /* 00131cac */
        "lui $2, 0x57\n"   /* 00131cb0 */
        "ld $2, -29560($2)\n"   /* 00131cb4 */
        "mthi1 $2\n"   /* 00131cb8 */
        "lui $2, 0x57\n"   /* 00131cbc */
        "ld $2, -29552($2)\n"   /* 00131cc0 */
        "mtlo $2\n"   /* 00131cc4 */
        "lui $2, 0x57\n"   /* 00131cc8 */
        "ld $2, -29544($2)\n"   /* 00131ccc */
        "mtlo1 $2\n"   /* 00131cd0 */
        "lui $2, 0x57\n"   /* 00131cd4 */
        "ld $2, -29536($2)\n"   /* 00131cd8 */
        "mtsa $2\n"   /* 00131cdc */
        "sync\n"   /* 00131ce0 */
        "lui $26, 0x57\n"   /* 00131ce4 */
        "addiu $26, $26, -0x7580\n"   /* 00131ce8 */
        "lq $1, 16($26)\n"   /* 00131cec */
        "lq $2, 32($26)\n"   /* 00131cf0 */
        "lq $3, 48($26)\n"   /* 00131cf4 */
        "lq $4, 64($26)\n"   /* 00131cf8 */
        "lq $5, 80($26)\n"   /* 00131cfc */
        "lq $6, 96($26)\n"   /* 00131d00 */
        "lq $7, 112($26)\n"   /* 00131d04 */
        "lq $8, 128($26)\n"   /* 00131d08 */
        "lq $9, 144($26)\n"   /* 00131d0c */
        "lq $10, 160($26)\n"   /* 00131d10 */
        "lq $11, 176($26)\n"   /* 00131d14 */
        "lq $12, 192($26)\n"   /* 00131d18 */
        "lq $13, 208($26)\n"   /* 00131d1c */
        "lq $14, 224($26)\n"   /* 00131d20 */
        "lq $15, 240($26)\n"   /* 00131d24 */
        "lq $16, 256($26)\n"   /* 00131d28 */
        "lq $17, 272($26)\n"   /* 00131d2c */
        "lq $18, 288($26)\n"   /* 00131d30 */
        "lq $19, 304($26)\n"   /* 00131d34 */
        "lq $20, 320($26)\n"   /* 00131d38 */
        "lq $21, 336($26)\n"   /* 00131d3c */
        "lq $22, 352($26)\n"   /* 00131d40 */
        "lq $23, 368($26)\n"   /* 00131d44 */
        "lq $24, 384($26)\n"   /* 00131d48 */
        "lq $25, 400($26)\n"   /* 00131d4c */
        "lq $28, 448($26)\n"   /* 00131d50 */
        "lq $29, 464($26)\n"   /* 00131d54 */
        "lq $30, 480($26)\n"   /* 00131d58 */
        "lq $31, 496($26)\n"   /* 00131d5c */
        "mfc0 $26, $12\n"   /* 00131d60 */
        "ori $26, $26, 0x13\n"   /* 00131d64 */
        "mtc0 $26, $12\n"   /* 00131d68 */
        "sync\n"   /* 00131d6c */
        "eret\n"   /* 00131d70 */
        );
}

/* 0x00131D80, 0x11C bytes. Common exception handler installed by func_00131680 (causes 1-13):
 * saves the registers like func_00131B40 (EPC is not kept), leaves the exception level
 * (EPC = 0x00131E7C) and calls the handler of the exception code from the table at 0x00403EC0
 * with (status, cause, EPC, BadVAddr, BadPAddr, frame). Breaks if the handler returns. */
void func_00131D80(void)
{
    __asm__ volatile(
        "lui $26, 0x57\n"   /* 00131d80 */
        "addiu $26, $26, -0x7580\n"   /* 00131d84 */
        "sq $1, 16($26)\n"   /* 00131d88 */
        "sq $2, 32($26)\n"   /* 00131d8c */
        "sq $3, 48($26)\n"   /* 00131d90 */
        "sq $4, 64($26)\n"   /* 00131d94 */
        "sq $5, 80($26)\n"   /* 00131d98 */
        "sq $6, 96($26)\n"   /* 00131d9c */
        "sq $7, 112($26)\n"   /* 00131da0 */
        "sq $8, 128($26)\n"   /* 00131da4 */
        "sq $9, 144($26)\n"   /* 00131da8 */
        "sq $10, 160($26)\n"   /* 00131dac */
        "sq $11, 176($26)\n"   /* 00131db0 */
        "sq $12, 192($26)\n"   /* 00131db4 */
        "sq $13, 208($26)\n"   /* 00131db8 */
        "sq $14, 224($26)\n"   /* 00131dbc */
        "sq $15, 240($26)\n"   /* 00131dc0 */
        "sq $16, 256($26)\n"   /* 00131dc4 */
        "sq $17, 272($26)\n"   /* 00131dc8 */
        "sq $18, 288($26)\n"   /* 00131dcc */
        "sq $19, 304($26)\n"   /* 00131dd0 */
        "sq $20, 320($26)\n"   /* 00131dd4 */
        "sq $21, 336($26)\n"   /* 00131dd8 */
        "sq $22, 352($26)\n"   /* 00131ddc */
        "sq $23, 368($26)\n"   /* 00131de0 */
        "sq $24, 384($26)\n"   /* 00131de4 */
        "sq $25, 400($26)\n"   /* 00131de8 */
        "sq $28, 448($26)\n"   /* 00131dec */
        "sq $29, 464($26)\n"   /* 00131df0 */
        "sq $30, 480($26)\n"   /* 00131df4 */
        "sq $31, 496($26)\n"   /* 00131df8 */
        "mfhi $2\n"   /* 00131dfc */
        "lui $1, 0x57\n"   /* 00131e00 */
        "sd $2, -29568($1)\n"   /* 00131e04 */
        "mfhi1 $2\n"   /* 00131e08 */
        "lui $1, 0x57\n"   /* 00131e0c */
        "sd $2, -29560($1)\n"   /* 00131e10 */
        "mflo $2\n"   /* 00131e14 */
        "lui $1, 0x57\n"   /* 00131e18 */
        "sd $2, -29552($1)\n"   /* 00131e1c */
        "mflo1 $2\n"   /* 00131e20 */
        "lui $1, 0x57\n"   /* 00131e24 */
        "sd $2, -29544($1)\n"   /* 00131e28 */
        "mfsa $2\n"   /* 00131e2c */
        "lui $1, 0x57\n"   /* 00131e30 */
        "sd $2, -29536($1)\n"   /* 00131e34 */
        "mfc0 $4, $12\n"   /* 00131e38 */
        "mfc0 $5, $13\n"   /* 00131e3c */
        "mfc0 $6, $14\n"   /* 00131e40 */
        "mfc0 $7, $8\n"   /* 00131e44 */
        "mfc0 $8, $23\n"   /* 00131e48 */
        "lui $9, 0x57\n"   /* 00131e4c */
        "addiu $9, $9, -0x7580\n"   /* 00131e50 */
        "lui $1, 0x13\n"   /* 00131e54 */
        "addiu $1, $1, 0x1e7c\n"   /* 00131e58 */
        "mtc0 $1, $14\n"   /* 00131e5c */
        "sync\n"   /* 00131e60 */
        "mfc0 $1, $12\n"   /* 00131e64 */
        "addiu $2, $0, -0x2\n"   /* 00131e68 */
        "and $1, $1, $2\n"   /* 00131e6c */
        "mtc0 $1, $12\n"   /* 00131e70 */
        "sync\n"   /* 00131e74 */
        "eret\n"   /* 00131e78 */
        "andi $2, $5, 0x7c\n"   /* 00131e7c */
        "lui $1, 0x40\n"   /* 00131e80 */
        "addu $1, $1, $2\n"   /* 00131e84 */
        "lw $1, 16064($1)\n"   /* 00131e88 */
        "lui $29, 0x57\n"   /* 00131e8c */
        "addiu $29, $29, -0x7580\n"   /* 00131e94 */
        "jalr $31, $1\n"   /* 00131e90 */
        "nop\n"   /* (delay slot moved before the call) */
        ".word 0x0000000D\n"   /* 00131e98 break */
        );
}

/* ---------------------------------------------------------------------------------------------
 * libkernl start-up patches
 * ------------------------------------------------------------------------------------------ */

/* 0x00131F68, 0xC bytes. The libc exception semaphore ("SceKernelLibcEh"). */
int func_00131F68(void)
{
    return LIBC_EH_SEMA;
}

/* 0x00131F88, 0x38 bytes. Word copy (kernel mode), installed as syscall 0x5A while the
 * syscall table is searched (func_00132048). Returns 0. */
int func_00131F88(u32 *dst, const u32 *src, u32 size)
{
    u32 n = size >> 2;
    u32 i;

    for (i = 0; i < n; i++)
        *dst++ = *src++;
    return 0;
}

/* 0x00131FC0, 0x40 bytes. FindAddress (kernel mode, installed as syscall 0x83): the first word
 * equal to `value` from `start` (the word at `end` is still tested but not returned). Returns
 * its address or 0. */
u32 *func_00131FC0(u32 *start, u32 *end, u32 value)
{
    u32 *p = start;

    for (;;) {
        if (*p == value)
            return p < end ? p : 0;
        if (p >= end)
            return 0;
        p++;
    }
}

/* 0x00132148, 0x10 bytes. SetSyscall (syscall 0x74). */
int func_00132148(int num, u32 addr)
{
    return ksyscall(0x74, (u32)num, addr, 0, 0, 0);
}

/* 0x001321B0, 0x10 bytes. SetSyscall (syscall 0x74). */
int func_001321B0(int num, u32 addr)
{
    return ksyscall(0x74, (u32)num, addr, 0, 0, 0);
}

/* 0x001321D0, 0x38 bytes. Word copy (kernel mode, syscall 0x5A of the OSD config patch).
 * Returns 0. */
int func_001321D0(u32 *dst, const u32 *src, u32 size)
{
    u32 n = size >> 2;
    u32 i;

    for (i = 0; i < n; i++)
        *dst++ = *src++;
    return 0;
}

/* 0x00132208, 0x10 bytes. Syscall 0x5B: entry address of kernel patch entry `num`. */
int func_00132208(int num)
{
    return ksyscall(0x5B, (u32)num, 0, 0, 0, 0);
}

/* 0x00132340, 0x30 bytes. Byte copy (kernel mode, syscall 0x5A of the Exec arguments patch).
 * Returns 0. */
int func_00132340(u8 *dst, const u8 *src, u32 size)
{
    u32 i;

    for (i = 0; i < size; i++)
        *dst++ = *src++;
    return 0;
}

/* 0x00132370, 0x10 bytes. SetSyscall (syscall 0x74). */
int func_00132370(int num, u32 addr)
{
    return ksyscall(0x74, (u32)num, addr, 0, 0, 0);
}

#pragma push
#pragma tailcall on
/* 0x00132498, 0x8 bytes, matching. Sets the TLB up again (jumps to func_001318F8). */
void func_00132498(void)
{
    func_001318F8();
}
#pragma pop

/* 0x001324A0, 0x70 bytes. ExecPS2 wrapper: copies the arguments to the kernel area (empty
 * name), sets the TLB up again and calls the kernel ExecPS2 with the copied argument list. */
void func_001324A0(void *entry, void *gp, int argc, char **argv)
{
    func_00132380("", argc, argv);
    func_00132498();
    func_00127A30(entry, gp, argc, (char **)(KERNEL_ARGS + 4));
}

/* 0x001325D0, 0x10 bytes. SetSyscall (syscall 0x74). */
int func_001325D0(int num, u32 addr)
{
    return ksyscall(0x74, (u32)num, addr, 0, 0, 0);
}

/* 0x001325F0, 0x38 bytes. Word copy (kernel mode, syscall 0x5A of the timer 3 patch).
 * Returns 0. */
int func_001325F0(u32 *dst, const u32 *src, u32 size)
{
    u32 n = size >> 2;
    u32 i;

    for (i = 0; i < n; i++)
        *dst++ = *src++;
    return 0;
}

/* 0x00132628, 0x10 bytes. Syscall 0x5B: entry address of kernel patch entry `num`. */
int func_00132628(int num)
{
    return ksyscall(0x5B, (u32)num, 0, 0, 0, 0);
}

/* ---------------------------------------------------------------------------------------------
 * Timers
 * ------------------------------------------------------------------------------------------ */

/* 0x00132778, 0x8 bytes, matching. Empty function (no caller found). */
void func_00132778(void)
{
}

/* 0x001329C0, 0x2C bytes. Timer 2 prescale (T2_MODE clock bits), or 0x80008001 when the timer
 * module is not set up. */
u32 func_001329C0(void)
{
    if (TS_INTC_ID < 0)
        return 0x80008001;
    return T2_MODE & 3;
}

/* 0x00133A48, 0x34 bytes. TimerFreq2BusClock?: the period in bus clocks of a frequency in Hz
 * (147456000 / hz, converted with __fixunssfdi). */
u64 func_00133A48(float hz)
{
    return func_001247B0(147456000.0f / hz);
}

/* 0x00133E98, 0x7C bytes. Sets the game's callback table (`count` entries of 16 bytes, cleared)
 * with interrupts off. Returns the previous table. */
TableEntry *func_00133E98(TableEntry *table, u32 count)
{
    int was_on = func_00131EA0();
    TableEntry *old = TS_TABLE;

    TS_TABLE_COUNT = count;
    TS_TABLE = table;
    func_0011ED38(table, 0, count * 16);
    if (was_on)
        func_00131EF0();
    return old;
}

/* 0x00133FD0, 0x54 bytes. Clears callback entry `index` (bit 31 set = built-in table of 32).
 * Returns 0, or -0x69 when the index is out of range. */
int func_00133FD0(int index)
{
    TableEntry *table;
    u32 n;

    if (index < 0) {
        index &= 0x7FFFFFFF;
        table = DEFAULT_TABLE;
        n = 0x20;
    } else {
        table = TS_TABLE;
        n = TS_TABLE_COUNT;
    }
    if ((u32)index >= n)
        return -0x69;
    table[index].fn = 0;
    return 0;
}

/* ---------------------------------------------------------------------------------------------
 * libmpeg: bit stream thunk and motion compensation copies
 * ------------------------------------------------------------------------------------------ */

#pragma push
#pragma tailcall on
/* 0x001396F0, 0x8 bytes, matching. Jump stub to the flushbits routine 0x139620 (skips `n` bits). */
void func_001396F0(u8 *mp, u32 n)
{
    func_00139620(mp, n);
}
#pragma pop

/* One motion compensation request (as in libmpeg_slice.c). */
typedef struct McRef {
    int dst;    /* +0x00 destination in the prediction buffer (16-bit values) */
    int off;    /* +0x04 byte position inside the source line pair */
    int n1;     /* +0x08 lines taken from the first source block */
    int n2;     /* +0x0C lines taken from the next block */
    int step;   /* +0x10 source line step (bytes; destination step in values) */
    int src1;   /* +0x14 first source address */
    int src2;   /* +0x18 second source address (the block to the right) */
} McRef;

/*
 * The 16 copy routines (tables 0x00405190 luma / 0x004051B0 chroma, index avg << 2 | half x
 * << 1 | half y) are hand-written MMI assembly (qfsrv with SA = off, pextlb/pextub, paddh,
 * psrlh). They all follow one pattern, written once below:
 * - a source line S is the pair (src1 line, src2 line): 16 + 16 bytes for luma (lq), 8 + 8
 *   bytes for chroma (ld + pcpyld, positions wrap at 16); the predicted value i is S[off + i]
 *   (+ S[off + i + 1] with half x);
 * - half y averages two lines, half x two neighbours, both use (sum of 4 + 2) >> 2; averaging
 *   with the existing destination value is (dst + pred + 1) >> 1 (the original sometimes adds
 *   (sum > 0) instead of 1: the same result for these non-negative sums);
 * - the lines come in two passes: n1 lines, then (if n2 != 0) n2 lines with the sources moved
 *   on by 0x80 (luma) / 0x140 (chroma); without half y the first pass always copies at least
 *   one line (do-while); with half y the line above is read first;
 * - chroma does two planes: the second at dst + 0x80 bytes and sources + 0x40.
 */
static int mc_pel(const u8 *s1, const u8 *s2, int k, int luma)
{
    if (luma) {
        k &= 31;
        return k < 16 ? s1[k] : s2[k - 16];
    }
    k &= 15;
    return k < 8 ? s1[k] : s2[k - 8];
}

static void mc_line(const u8 *s1, const u8 *s2, int off, int luma, int hx, int *v)
{
    int w = luma ? 16 : 8;
    int i;

    for (i = 0; i < w; i++) {
        v[i] = mc_pel(s1, s2, off + i, luma);
        if (hx)
            v[i] += mc_pel(s1, s2, off + i + 1, luma);
    }
}

static void mc_store(short *dst, const int *above, const int *cur, int w, int hx, int hy, int avg)
{
    int i, p;

    for (i = 0; i < w; i++) {
        if (hy) {
            p = above[i] + cur[i];
            p = hx ? (p + 2) >> 2 : (p + 1) >> 1;
        } else {
            p = hx ? (cur[i] + 1) >> 1 : cur[i];
        }
        if (avg)
            p = (dst[i] + p + 1) >> 1;
        dst[i] = (short)p;
    }
}

static void mc_run(const McRef *r, int luma, int hx, int hy, int avg)
{
    int planes = luma ? 1 : 2;
    int w = luma ? 16 : 8;
    int jump = luma ? 0x80 : 0x140;
    int above[16], cur[16];
    int plane, pass, n, i;
    short *dst;
    const u8 *s1;
    const u8 *s2;

    for (plane = 0; plane < planes; plane++) {
        dst = (short *)(r->dst + plane * 0x80);
        s1 = (const u8 *)(r->src1 + plane * 0x40);
        s2 = (const u8 *)(r->src2 + plane * 0x40);
        if (hy)
            mc_line(s1, s2, r->off, luma, hx, above);
        for (pass = 0; pass < 2; pass++) {
            n = pass == 0 ? r->n1 : r->n2;
            if (pass == 1) {
                s1 += jump;
                s2 += jump;
                if (n == 0)
                    break;
            } else if (hy && n == 0) {
                continue;
            }
            do {
                if (hy) {
                    s1 += r->step;
                    s2 += r->step;
                    mc_line(s1, s2, r->off, luma, hx, cur);
                    mc_store(dst, above, cur, w, hx, 1, avg);
                    for (i = 0; i < w; i++)
                        above[i] = cur[i];
                } else {
                    mc_line(s1, s2, r->off, luma, hx, cur);
                    mc_store(dst, 0, cur, w, hx, 0, avg);
                    s1 += r->step;
                    s2 += r->step;
                }
                dst += r->step;
            } while (--n > 0);
        }
    }
}

/* 0x00139AE8, 0x74 bytes. Luma prediction, full pel (MC table 0x405190 entry 0). */
void func_00139AE8(McRef *r)
{
    mc_run(r, 1, 0, 0, 0);
}

/* 0x00139B60, 0x94 bytes. Chroma prediction, full pel (table 0x4051B0 entry 0). */
void func_00139B60(McRef *r)
{
    mc_run(r, 0, 0, 0, 0);
}

/* 0x00139BF8, 0xB4 bytes. Luma prediction, half pel vertically (entry 1). */
void func_00139BF8(McRef *r)
{
    mc_run(r, 1, 0, 1, 0);
}

/* 0x00139CB0, 0xCC bytes. Chroma prediction, half pel vertically (entry 1). */
void func_00139CB0(McRef *r)
{
    mc_run(r, 0, 0, 1, 0);
}

/* 0x00139D80, 0xAC bytes. Luma prediction, half pel horizontally (entry 2). */
void func_00139D80(McRef *r)
{
    mc_run(r, 1, 1, 0, 0);
}

/* 0x00139E30, 0xB8 bytes. Chroma prediction, half pel horizontally (entry 2). */
void func_00139E30(McRef *r)
{
    mc_run(r, 0, 1, 0, 0);
}

/* 0x00139EE8, 0xF8 bytes. Luma prediction, half pel both ways (entry 3). */
void func_00139EE8(McRef *r)
{
    mc_run(r, 1, 1, 1, 0);
}

/* 0x00139FE0, 0xFC bytes. Chroma prediction, half pel both ways (entry 3). */
void func_00139FE0(McRef *r)
{
    mc_run(r, 0, 1, 1, 0);
}

/* 0x0013A0E0, 0x9C bytes. Luma, full pel, averaged with the destination (entry 4). */
void func_0013A0E0(McRef *r)
{
    mc_run(r, 1, 0, 0, 1);
}

/* 0x0013A180, 0xAC bytes. Chroma, full pel, averaged with the destination (entry 4). */
void func_0013A180(McRef *r)
{
    mc_run(r, 0, 0, 0, 1);
}

/* 0x0013A230, 0xDC bytes. Luma, half pel vertically, averaged (entry 5). */
void func_0013A230(McRef *r)
{
    mc_run(r, 1, 0, 1, 1);
}

/* 0x0013A310, 0xE4 bytes. Chroma, half pel vertically, averaged (entry 5). */
void func_0013A310(McRef *r)
{
    mc_run(r, 0, 0, 1, 1);
}

/* 0x0013A3F8, 0xD4 bytes. Luma, half pel horizontally, averaged (entry 6). */
void func_0013A3F8(McRef *r)
{
    mc_run(r, 1, 1, 0, 1);
}

/* 0x0013A4D0, 0xD0 bytes. Chroma, half pel horizontally, averaged (entry 6). */
void func_0013A4D0(McRef *r)
{
    mc_run(r, 0, 1, 0, 1);
}

/* 0x0013A5A0, 0x120 bytes. Luma, half pel both ways, averaged (entry 7). */
void func_0013A5A0(McRef *r)
{
    mc_run(r, 1, 1, 1, 1);
}

/* 0x0013A6C0, 0x114 bytes. Chroma, half pel both ways, averaged (entry 7). */
void func_0013A6C0(McRef *r)
{
    mc_run(r, 0, 1, 1, 1);
}

/* ---------------------------------------------------------------------------------------------
 * libmpeg: DMA end handlers of the colour conversion (set by libmpeg_field.c)
 * ------------------------------------------------------------------------------------------ */

/* Interrupt work of the from-IPU chain (as in libmpeg_field.c). */
typedef struct {
    int done;      /* +0x00 chunks finished */
    int error;     /* +0x04 */
    int mbs;       /* +0x08 macroblocks left */
    u32 addr;      /* +0x0C next destination */
    int chunks;    /* +0x10 chunks to wait for */
} CscWork;

/* Interrupt work of the to-IPU chain. */
typedef struct {
    u32 qwc;       /* +0x00 quadwords left */
    u32 addr;      /* +0x04 next source */
} FeedWork;

static void sync_ei(void)
{
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}

/* 0x0013E120, 0x148 bytes. DMA channel 3 (from IPU) end handler of func_0013DA88: counts the
 * finished chunk; flags an error if the transfer did not complete; else starts the next CSC
 * chunk of 1023 macroblocks (0xFFC0 quadwords), or the last one with the macroblocks left. */
int func_0013E120(int ch, void *arg, void *addr)
{
    CscWork *w = (CscWork *)arg;

    D_STAT = 8;
    w->done++;
    if (D3_QWC != 0 || (D3_CHCR & 0x100) != 0) {
        w->error = 1;
        sync_ei();
        return 0;
    }
    if (w->done < w->chunks - 1) {
        D3_MADR = w->addr;
        D3_QWC = 0xFFC0;
        D3_CHCR = 0x100;
        IPU_CMD = 0x700003FF;                 /* CSC, 1023 macroblocks */
        w->addr = (w->addr + 0xFFC00) & 0x0FFFFFFF;
    } else if (w->done == w->chunks - 1) {
        w->mbs -= w->done * 0x3FF;
        D3_MADR = w->addr;
        D3_QWC = w->mbs << 6;
        D3_CHCR = 0x100;
        IPU_CMD = w->mbs | 0x70000000;
    }
    sync_ei();
    return 0;
}

/* 0x0013E268, 0xD4 bytes. DMA channel 4 (to IPU) end handler of func_0013DC48: sends the next
 * 0xFFFF quadwords or the rest. Returns 1 when nothing was left, else 0. */
int func_0013E268(int ch, void *arg, void *addr)
{
    FeedWork *w = (FeedWork *)arg;

    D_STAT = 0x10;
    if (w->qwc == 0) {
        sync_ei();
        return 1;
    }
    if (w->qwc > 0xFFFF) {
        D4_MADR = w->addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        w->qwc -= 0xFFFF;
        w->addr = (w->addr + 0xFFFF0) & 0x0FFFFFFF;
    } else {
        D4_MADR = w->addr;
        D4_QWC = w->qwc;
        D4_CHCR = 0x101;
        w->qwc = 0;
    }
    sync_ei();
    return 0;
}

/* 0x00141090, 0xA8 bytes. Stream id of kind `kind` (0-9, table 0x004052C0) and channel `ch`:
 * the kind's id with the channel at bit 24 (mask 0xFFFF000000), bit 32 (0xFF00000000) or bit 0
 * (0xFFFFFFFFFF). 0 for a bad kind or another mask. (No caller found; func_00140F60 has the
 * same code inline.) */
u64 func_00141090(int kind, s64 ch)
{
    u64 mask;
    int shift;

    if ((u32)kind >= 10)
        return 0;
    mask = STR_KIND_MASK(kind);
    if (mask == 0xFFFF000000ULL)
        shift = 0x18;
    else if (mask == 0xFF00000000ULL)
        shift = 0x20;
    else if (mask == 0xFFFFFFFFFFULL)
        shift = 0;
    else
        return 0;
    return STR_KIND_ID(kind) | ((u64)ch << shift);
}

/* ---------------------------------------------------------------------------------------------
 * libmc
 * ------------------------------------------------------------------------------------------ */

#pragma push
#pragma tailcall on
/* 0x001415C8, 0xC bytes, matching. RPC end callback of the asynchronous commands: signals the "done"
 * semaphore. */
void func_001415C8(void *param)
{
    func_00127E10(MC_DONE);
}
#pragma pop

/* 0x001415D8, 0xBC bytes. Starts memory card call 0x14 with `arg` in command word 5 (which
 * sceMc function is unknown); the result comes through sceMcSync. 0, or -100 (not bound),
 * -200 (busy), -91 (RPC failed). */
int func_001415D8(int arg)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[5] = arg;
    if (func_0012BD28(MC_CLIENT, 0x14, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0x14;
    return 0;
}

/* 0x00141A58, 0xB0 bytes. sceMcRead end callback: the server's work block (read uncached)
 * holds the unaligned head (+0: count, +8: destination, bytes at +0x10) and tail (+4: count,
 * +0xC: destination, bytes at +0x50) of the read; copies them to the destination both through
 * the cache and uncached, then signals the "done" semaphore. */
void func_00141A58(void *param)
{
    u8 *w = UNCACHED(param);
    u8 *d;
    u8 *du;
    int i;

    if (*(int *)w != 0) {
        d = (u8 *)*(u32 *)(w + 8);
        du = UNCACHED(d);
        for (i = 0; i < *(int *)w; i++) {
            d[i] = w[0x10 + i];
            du[i] = w[0x10 + i];
        }
    }
    if (*(int *)(w + 4) != 0) {
        d = (u8 *)*(u32 *)(w + 0xC);
        du = UNCACHED(d);
        for (i = 0; i < *(int *)(w + 4); i++) {
            d[i] = w[0x50 + i];
            du[i] = w[0x50 + i];
        }
    }
    func_00127E10(MC_DONE);
}

/* 0x00141E60, 0x58 bytes. sceMcGetInfo end callback: stores the card type (+0), free space
 * (+4) and format (+0x90) of the work block (read uncached) where sceMcGetInfo asked, then
 * signals the "done" semaphore. */
void func_00141E60(void *param)
{
    u8 *w = UNCACHED(param);

    if (MC_INFO_TYPE != 0)
        *MC_INFO_TYPE = *(int *)w;
    if (MC_INFO_FREE != 0)
        *MC_INFO_FREE = *(int *)(w + 4);
    if (MC_INFO_FORMAT != 0)
        *MC_INFO_FORMAT = *(int *)(w + 0x90);
    func_00127E10(MC_DONE);
}

#endif /* SW2E_PC */
