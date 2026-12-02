/*
 * crt0.c - the start-up code of the executable (CodeWarrior / Sony runtime crt0): register
 * reset, BSS clear, thread and heap set-up, then main and exit.
 *
 * Decompiled by reading the original machine code (checked against the disassembly). The register
 * work has no C form, so it stays inline assembly. Built for the PS2 only: the PC port enters the
 * game through port/sw2e/sw2e_entry.c instead.
 */

#define SW2E_FILE_CRT0_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u128 __attribute__((mode(TI)));

void func_00132158(void);               /* the library start-up (_InitSys?) */
void func_00128060(int mode);           /* FlushCache */
int func_00102A20(int argc, char **argv);       /* main */
void func_0011CD38(int code);           /* exit */
void func_00132558(int code);           /* Exit (kernel) */
void func_00100220(void);

#define BSS_START 0x0045D180
#define BSS_END 0x007C0000
#define ARGS 0x0056CB00                 /* argc, then argv, filled by the kernel's SetupThread */

/* 0x00100008, 0x210 bytes. The entry point: clears every general register (128-bit), HI/LO,
 * HI1/LO1, SA and the 32 FPU registers, clears the BSS (0x45D180-0x7C0000: bytes up to a 16-byte
 * boundary, quadwords, then bytes), sets gp to 0x464BF0 and gets the stack from SetupThread
 * (syscall 0x3C: stack 0x70001000? size 0x3000, arguments at 0x56CB00, root 0x100220), sets up the
 * heap (syscall 0x3D: from 0x7C0000, size -1 = all), runs the library start-up, flushes the cache,
 * enables interrupts and calls main(argc, argv); its result goes to exit. */
void func_00100008(void)
{
    u8 *p, *end;

    __asm__ volatile(
        "por $1, $0, $0\n"  "por $2, $0, $0\n"  "por $3, $0, $0\n"  "por $4, $0, $0\n"
        "por $5, $0, $0\n"  "por $6, $0, $0\n"  "por $7, $0, $0\n"  "por $8, $0, $0\n"
        "por $9, $0, $0\n"  "por $10, $0, $0\n" "por $11, $0, $0\n" "por $12, $0, $0\n"
        "por $13, $0, $0\n" "por $14, $0, $0\n" "por $15, $0, $0\n" "por $16, $0, $0\n"
        "por $17, $0, $0\n" "por $18, $0, $0\n" "por $19, $0, $0\n" "por $20, $0, $0\n"
        "por $21, $0, $0\n" "por $22, $0, $0\n" "por $23, $0, $0\n" "por $24, $0, $0\n"
        "por $25, $0, $0\n" "por $28, $0, $0\n" "por $29, $0, $0\n" "por $30, $0, $0\n"
        "por $31, $0, $0\n"
        "mthi $0\n" "mthi1 $0\n" "mtlo $0\n" "mtlo1 $0\n" "mtsah $0, 0\n");
    __asm__ volatile(
        "mtc1 $0, $f0\n"  "mtc1 $0, $f1\n"  "mtc1 $0, $f2\n"  "mtc1 $0, $f3\n"
        "mtc1 $0, $f4\n"  "mtc1 $0, $f5\n"  "mtc1 $0, $f6\n"  "mtc1 $0, $f7\n"
        "mtc1 $0, $f8\n"  "mtc1 $0, $f9\n"  "mtc1 $0, $f10\n" "mtc1 $0, $f11\n"
        "mtc1 $0, $f12\n" "mtc1 $0, $f13\n" "mtc1 $0, $f14\n" "mtc1 $0, $f15\n"
        "mtc1 $0, $f16\n" "mtc1 $0, $f17\n" "mtc1 $0, $f18\n" "mtc1 $0, $f19\n"
        "mtc1 $0, $f20\n" "mtc1 $0, $f21\n" "mtc1 $0, $f22\n" "mtc1 $0, $f23\n"
        "mtc1 $0, $f24\n" "mtc1 $0, $f25\n" "mtc1 $0, $f26\n" "mtc1 $0, $f27\n"
        "mtc1 $0, $f28\n" "mtc1 $0, $f29\n" "mtc1 $0, $f30\n" "mtc1 $0, $f31\n"
        "adda.s $f0, $f1\n"
        "sync.p\n"
        "ctc1 $0, $31\n");

    /* the BSS */
    p = (u8 *)BSS_START;
    end = (u8 *)BSS_END;
    while (((u32)p & 0xF) != 0)
        *p++ = 0;
    while (p != (u8 *)((u32)end & 0xFFFFFFF0)) {
        *(u128 *)p = 0;
        p += 16;
    }
    while (p != end)
        *p++ = 0;

    /* gp, the main thread's stack (SetupThread) and the heap (SetupHeap) */
    __asm__ volatile(
        "lui $4, 0x46\n"        "addiu $4, $4, 0x4BF0\n"
        "lui $5, 0x7000\n"      "addiu $5, $5, 0x1000\n"
        "lui $6, 0x0\n"         "addiu $6, $6, 0x3000\n"
        "lui $7, 0x57\n"        "addiu $7, $7, -0x3500\n"
        "lui $8, 0x10\n"        "addiu $8, $8, 0x220\n"
        "or $28, $4, $0\n"
        "addiu $3, $0, 0x3C\n"
        "syscall 0\n"
        "or $29, $2, $0\n"
        "lui $4, 0x7C\n"        "addiu $4, $4, 0x0\n"
        "lui $5, 0x0\n"         "addiu $5, $5, -0x1\n"
        "addiu $3, $0, 0x3D\n"
        "syscall 0\n");
    func_00132158();
    func_00128060(0);
    __asm__ volatile("ei\n");
    func_0011CD38(func_00102A20(*(int *)ARGS, (char **)(ARGS + 4)));
}

#pragma push
#pragma tailcall on
/* 0x00100218, 0x8 bytes, matching. _exit: the kernel's Exit with the same code (a tail jump). */
void func_00100218(int code)
{
    func_00132558(code);
}
#pragma pop

/* 0x00100220, 0x18 bytes. The main thread's root function given to SetupThread: ExitThread
 * (syscall 0x23). */
void func_00100220(void)
{
    __asm__ volatile("addiu $3, $0, 0x23\n" "syscall 0\n");
}

/* 0x00100240, 0x14 bytes, matching. Sets the scratchpad flag 0x70000174 to (v >= 0x107). */
void func_00100240(u32 v)
{
    *(u32 *)0x70000174 = (v < 0x107) ^ 1;
}

#endif /* SW2E_PC */
