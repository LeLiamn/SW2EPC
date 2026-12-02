/*
 * lib_kpatch_tlb.c - libkernl TLB kernel patch, first part: the syscall lookup and the TLB entry
 * calls (PutTLBEntry, SetTLBEntry, GetTLBEntry, ProbeTLBEntry) run in kernel mode.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * This code never runs at its link address: func_00131770 (lib_kernl_sif.c) copies the 0x330 bytes
 * at 0x00403B88 to kernel memory at 0x80075000 and installs the functions as syscalls, so file
 * address F runs at 0x80075000 + (F - 0x00403B88). The lookup table it reads (file 0x00403E88,
 * kernel 0x80075300) is in lib_data_sony.c; ExpandScratchPad (0x00403D30) is in lib_pad_kpatch.c.
 */

#define SW2E_FILE_LIB_KPATCH_TLB_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The patch's syscall lookup table (kernel address of file 0x00403E88): 6 x (id, address). */
#define K_TLB_LOOKUP    ((u32 *)0x80075300)

/* our own functions, in address order */
u32 func_00403B88(u32 id);
int func_00403BC0(u32 pagemask, u32 hi, u32 lo0, u32 lo1);
int func_00403C50(u32 index, u32 pagemask, u32 hi, u32 lo0, u32 lo1);
int func_00403C90(u32 index, u32 *pagemask, u32 *hi, u32 *lo0, u32 *lo1);
int func_00403CE0(u32 hi, u32 *pagemask, u32 *lo0, u32 *lo1);

static void k_sync(void)
{
    __asm__ volatile("sync");
}

static void cop0_set_index(u32 v)
{
    __asm__ volatile("mtc0 %0, $0" : : "r"(v));
}

static u32 cop0_index(void)
{
    u32 v;

    __asm__ volatile("mfc0 %0, $0" : "=r"(v));
    return v;
}

static void cop0_set_pagemask(u32 v)
{
    __asm__ volatile("mtc0 %0, $5" : : "r"(v));
}

static u32 cop0_pagemask(void)
{
    u32 v;

    __asm__ volatile("mfc0 %0, $5" : "=r"(v));
    return v;
}

static void cop0_set_entryhi(u32 v)
{
    __asm__ volatile("mtc0 %0, $10" : : "r"(v));
}

static u32 cop0_entryhi(void)
{
    u32 v;

    __asm__ volatile("mfc0 %0, $10" : "=r"(v));
    return v;
}

static void cop0_set_entrylo0(u32 v)
{
    __asm__ volatile("mtc0 %0, $2" : : "r"(v));
}

static u32 cop0_entrylo0(void)
{
    u32 v;

    __asm__ volatile("mfc0 %0, $2" : "=r"(v));
    return v;
}

static void cop0_set_entrylo1(u32 v)
{
    __asm__ volatile("mtc0 %0, $3" : : "r"(v));
}

static u32 cop0_entrylo1(void)
{
    u32 v;

    __asm__ volatile("mfc0 %0, $3" : "=r"(v));
    return v;
}

/* 0x00403B88, 0x38 bytes. TLB patch syscall lookup (kernel 0x80075000): returns the kernel
 * address paired with `id` in the patch's 6-entry table at 0x80075300 (ids 0x55-0x59 and 3),
 * or 0 when the id is not there. */
u32 func_00403B88(u32 id)
{
    u32 *e = K_TLB_LOOKUP;
    int i;

    for (i = 0; i < 6; i++, e += 2) {
        if (e[0] == id)
            return e[1];
    }
    return 0;
}

/* 0x00403BC0, 0x90 bytes. PutTLBEntry (kernel 0x80075038, syscall 0x55): writes a random TLB
 * entry (tlbwr) for a virtual address in the user areas 0x00000000-0x0FFFFFFF,
 * 0x20000000-0x2FFFFFFF, 0x30000000-0x3FFFFFFF or 0x40000000-0x4FFFFFFF, then probes it and
 * returns the index it landed at; -1 for any other area. */
int func_00403BC0(u32 pagemask, u32 hi, u32 lo0, u32 lo1)
{
    switch ((hi >> 24) & 0xF0) {
    case 0x00:
    case 0x20:
    case 0x30:
    case 0x40:
        break;
    default:
        return -1;
    }
    cop0_set_pagemask(pagemask);
    cop0_set_entryhi(hi);
    cop0_set_entrylo0(lo0);
    cop0_set_entrylo1(lo1);
    k_sync();
    __asm__ volatile("tlbwr");
    k_sync();
    __asm__ volatile("tlbp");
    k_sync();
    return cop0_index();
}

/* 0x00403C50, 0x40 bytes. SetTLBEntry (kernel 0x800750C8, syscall 0x56): writes TLB entry
 * `index` (0-47) with tlbwi; returns the index, or -1 when it is out of range. */
int func_00403C50(u32 index, u32 pagemask, u32 hi, u32 lo0, u32 lo1)
{
    if (index >= 0x30)
        return -1;
    cop0_set_index(index);
    cop0_set_pagemask(pagemask);
    cop0_set_entryhi(hi);
    cop0_set_entrylo0(lo0);
    cop0_set_entrylo1(lo1);
    k_sync();
    __asm__ volatile("tlbwi");
    k_sync();
    return index;
}

/* 0x00403C90, 0x50 bytes. GetTLBEntry (kernel 0x80075108, syscall 0x57): reads TLB entry
 * `index` (0-47) with tlbr into the four outputs; returns the index, or -1 when it is out of
 * range. */
int func_00403C90(u32 index, u32 *pagemask, u32 *hi, u32 *lo0, u32 *lo1)
{
    if (index >= 0x30)
        return -1;
    cop0_set_index(index);
    k_sync();
    __asm__ volatile("tlbr");
    k_sync();
    *pagemask = cop0_pagemask();
    *hi = cop0_entryhi();
    *lo0 = cop0_entrylo0();
    *lo1 = cop0_entrylo1();
    return index;
}

/* 0x00403CE0, 0x50 bytes. ProbeTLBEntry (kernel 0x80075158, syscall 0x58): looks up the entry
 * mapping EntryHi `hi` (tlbp); when found, reads it (tlbr) into the outputs and returns its
 * index, else returns -1 with the outputs untouched. */
int func_00403CE0(u32 hi, u32 *pagemask, u32 *lo0, u32 *lo1)
{
    int index;

    cop0_set_entryhi(hi);
    k_sync();
    __asm__ volatile("tlbp");
    k_sync();
    index = (int)cop0_index();
    if (index < 0)
        return -1;
    __asm__ volatile("tlbr");
    k_sync();
    *pagemask = cop0_pagemask();
    *lo0 = cop0_entrylo0();
    *lo1 = cop0_entrylo1();
    return index;
}

#endif /* SW2E_PC */
