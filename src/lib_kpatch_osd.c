/*
 * lib_kpatch_osd.c - libkernl kernel patches: OSD config syscalls (Get/SetOsdConfigParam and
 * Get/SetOsdConfigParam2), the patch lookup entries and the timer 3 alarm helpers.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * Like the rest of the kernel patch code (see lib_pad_kpatch.c), these functions never run at
 * their link address: libkernl copies the blobs into kernel memory,
 *   0x004041F8 -> 0x80074000 (OSD config patch), 0x004049C0 -> 0x80076000 (alarm patch),
 * so file address F runs at 0x80074000 + (F - 0x004041F8) or 0x80076000 + (F - 0x004049C0).
 */

#define SW2E_FILE_LIB_KPATCH_OSD_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* OSD config patch state (kernel memory). */
#define K_OSD_CONFIG64      (*(u64 *)0x80074700)            /* first word of the 0x26 config bytes */
#define K_OSD_LOOKUP        ((u32 *)0x80074780)             /* 5 x (syscall id, kernel address); file 0x00404978 */
#define K_OSD_PARAM         (*(u32 *)0x800747A8)            /* OSD config param word (Get/SetOsdConfigParam) */
#define K_OSD_PARAM_HI      (*(u16 *)0x800747AA)            /* its upper half */
#define K_OSD_PARAM2        ((u8 *)0x800747B0)              /* 0x80 bytes (Get/SetOsdConfigParam2) */
#define K_ALARM_LOOKUP      ((u32 *)0x80076710)             /* 6 x (syscall id, kernel address); file 0x004050D0 */
#define K_SAVED_RA          (*(u32 *)0x80076C40)
#define K_SAVED_SP          (*(u32 *)0x80076C50)

#define T3_MODE             (*(volatile u32 *)0xB0001810)   /* timer 3 mode (uncached) */
#define T3_COMP             (*(volatile u32 *)0xB0001820)   /* timer 3 compare (uncached) */

#define EXECPS2_ID          0xFFFFC402u                     /* lookup id of the ExecPS2 replacement */

/* Blob function outside this file, called at its kernel address. */
#define K_CALL_OSD_LOAD     ((void (*)(void))0x800741E8)    /* file 0x004043E0 (lib_pad_kpatch.c) */

/* our own functions, in address order */
u32 func_004041F8(u32 id);
void func_00404280(u32 *param);
void func_00404330(u32 *param);
int func_004044A0(u8 *dst, u32 size, u32 offset);
void func_00404548(u8 *src, u32 size, u32 offset);
u32 func_004049C0(u32 id);
int func_004049F8(int now, int t);
void func_00404E20(int t);
void func_00405040(void *stub, void *handler, int id, int t, void *arg);

static void k_sync(void)
{
    __asm__ volatile("sync");
}

/* Clips an OSD config param2 window to the 0x80-byte area (offset/size by pointer). */
static void param2_clip(u32 *size, u32 *offset)
{
    if (*offset + *size > 0x80) {
        if (*offset < 0x80) {
            *size = 0x80 - *offset;
        } else {
            *offset = 0x80;
            *size = 0;
        }
    }
}

/* 0x004041F8, 0x88 bytes. OSD config patch entry (0x80074000, installed as syscall 0x5B):
 * reloads the OSD config from the IOP (func_004043E0, called with leftover a0 = 0x80074700,
 * a1 = 0x26), then looks `id` up in the patch's 5-entry table (0x4A, 0x4B, 0x6E, 0x6F,
 * 0xFFFFC402) and returns the kernel address of its handler; for 0xFFFFC402 (the ExecPS2
 * replacement) returns a `jal handler` instruction word instead. 0 when not found. */
u32 func_004041F8(u32 id)
{
    u32 *e;
    int i;

    K_CALL_OSD_LOAD();
    e = K_OSD_LOOKUP;
    for (i = 0; i < 5; i++, e += 2) {
        if (id == e[0]) {
            if (id != EXECPS2_ID)
                return e[1];
            return ((e[1] >> 2) & 0x03FFFFFF) | 0x0C000000;
        }
    }
    return 0;
}

/* 0x00404280, 0xAC bytes. GetOsdConfigParam (OSD config patch, 0x80074088, syscall 0x4B):
 * copies the kernel's OSD config param word into *param field by field (bit 0, bits 1-2, bit 3,
 * bit 4, bits 5-12, bits 13-15, then the upper half). */
void func_00404280(u32 *param)
{
    u32 v = *param;

    v = (v & ~0x1u) | (K_OSD_PARAM & 0x1);
    *param = v;
    v = (v & ~0x6u) | (K_OSD_PARAM & 0x6);
    *param = v;
    v = (v & ~0x8u) | (K_OSD_PARAM & 0x8);
    *param = v;
    v = (v & ~0x10u) | (K_OSD_PARAM & 0x10);
    *param = v;
    v = (v & ~0x1FE0u) | (K_OSD_PARAM & 0x1FE0);
    *param = v;
    v = (v & 0xFFFF1FFFu) | (K_OSD_PARAM & 0xE000);
    *param = v;
    ((u16 *)param)[1] = K_OSD_PARAM_HI;
}

/* 0x00404330, 0xAC bytes. SetOsdConfigParam (OSD config patch, 0x80074138, syscall 0x4A):
 * the reverse of func_00404280, stores *param into the kernel's OSD config param word field by
 * field. */
void func_00404330(u32 *param)
{
    u32 v = K_OSD_PARAM;

    v = (v & ~0x1u) | (*param & 0x1);
    K_OSD_PARAM = v;
    v = (v & ~0x6u) | (*param & 0x6);
    K_OSD_PARAM = v;
    v = (v & ~0x8u) | (*param & 0x8);
    K_OSD_PARAM = v;
    v = (v & ~0x10u) | (*param & 0x10);
    K_OSD_PARAM = v;
    v = (v & ~0x1FE0u) | (*param & 0x1FE0);
    K_OSD_PARAM = v;
    v = (v & 0xFFFF1FFFu) | (*param & 0xE000);
    K_OSD_PARAM = v;
    K_OSD_PARAM_HI = ((u16 *)param)[1];
}

/* 0x004044A0, 0xA4 bytes. GetOsdConfigParam2 (OSD config patch, 0x800742A8, syscall 0x6F):
 * copies `size` bytes from offset `offset` of the 0x80-byte param2 area (clipped to it) into
 * dst. Returns 0 when bits 6-8 of the OSD config word are 0, else bits 44-47 of that word
 * (a version number?). */
int func_004044A0(u8 *dst, u32 size, u32 offset)
{
    u32 end;
    int i;

    param2_clip(&size, &offset);
    end = size + offset;
    for (i = 0; offset < end; offset++, i++)
        dst[i] = K_OSD_PARAM2[offset];
    if (((u32)(K_OSD_CONFIG64 >> 6) & 7) == 0)
        return 0;
    return (int)((K_OSD_CONFIG64 >> 44) & 0xF);
}

/* 0x00404548, 0x74 bytes. SetOsdConfigParam2 (OSD config patch, 0x80074350, syscall 0x6E):
 * copies `size` bytes from src into the param2 area at `offset` (clipped to the 0x80 bytes). */
void func_00404548(u8 *src, u32 size, u32 offset)
{
    u32 end;
    int i;

    param2_clip(&size, &offset);
    end = size + offset;
    for (i = 0; offset < end; offset++, i++)
        K_OSD_PARAM2[offset] = src[i];
}

/* 0x004049C0, 0x38 bytes. Alarm patch entry (0x80076000, installed as syscall 0x5B): returns
 * the kernel address of the handler for `id` from the patch's 6-entry table, 0 when absent:
 * 0xFC / 0xFE (SetAlarm / iSetAlarm) -> 0x80076440, 0xFD / 0xFF (ReleaseAlarm / iReleaseAlarm)
 * -> 0x800762A0, 0x12C -> 0x80076488 (timer 3 interrupt handler), 8 -> 0x800766C0 (the return
 * point inside func_00405040, file 0x00405080). */
u32 func_004049C0(u32 id)
{
    u32 *e = K_ALARM_LOOKUP;
    int i;

    for (i = 0; i < 6; i++, e += 2) {
        if (id == e[0])
            return e[1];
    }
    return 0;
}

/* 0x004049F8, 0x1C bytes. Alarm patch (0x80076038): unwraps a 16-bit timer count against
 * `now`: t < now ? t | 0x10000 : t. */
int func_004049F8(int now, int t)
{
    if (t < now)
        return t | 0x10000;
    return t;
}

/* 0x00404E20, 0x24 bytes. Alarm patch (0x80076460): sets timer 3's compare to t, then its mode
 * to 0x583 (count bus clock / 256, zero return on compare, compare interrupt, counting). */
void func_00404E20(int t)
{
    T3_COMP = t;
    k_sync();
    T3_MODE = 0x583;
}

/* 0x00405040, 0x68 bytes. Alarm patch (0x80076680): runs an alarm handler in user mode. Saves
 * ra and sp at 0x80076C40 / 0x80076C50, sets EPC = stub, passes v1 = handler, a0 = id, a1 = t,
 * a2 = arg, sets Status.KSU = user and EXL, and does `eret` into the stub (which calls the
 * handler then makes syscall -8). Execution comes back after the eret, at 0x800766C0 (file
 * 0x00405080, which the alarm patch's lookup table gives as the handler for id 8): KSU/EXL/ERL bits are
 * cleared again, ra and sp restored, and it returns. Register-level context switch: kept as
 * inline assembly. */
void func_00405040(void *stub, void *handler, int id, int t, void *arg)
{
    __asm__ volatile("lui $26, 0x8007\n"
                     "\tsw $31, 0x6C40($26)\n"
                     "\tlui $26, 0x8007\n"
                     "\tsw $29, 0x6C50($26)\n"
                     "\tmtc0 %0, $14\n"
                     "\tsync\n"
                     "\tmove $3, %1\n"
                     "\tmove $4, %2\n"
                     "\tmove $5, %3\n"
                     "\tmove $6, %4\n"
                     "\tmfc0 $26, $12\n"
                     "\tori $26, $26, 0x12\n"
                     "\tmtc0 $26, $12\n"
                     "\tsync\n"
                     "\teret\n"
                     "\tnop\n"
                     "\tmfc0 $1, $12\n"
                     "\taddiu $26, $0, -0x1C\n"
                     "\tand $1, $1, $26\n"
                     "\tmtc0 $1, $12\n"
                     "\tsync\n"
                     "\tlui $26, 0x8007\n"
                     "\tlw $31, 0x6C40($26)\n"
                     "\tlui $26, 0x8007\n"
                     "\tlw $29, 0x6C50($26)"
                     : : "r"(stub), "r"(handler), "r"(id), "r"(t), "r"(arg)
                     : "$1", "$3", "$4", "$5", "$6", "$26", "$31", "memory");
}

#endif /* SW2E_PC */
