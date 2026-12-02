/*
 * cdvd_rpc.c - libcdvd S-command and extended RPC wrappers, SIF DMA helpers, library start-up,
 * the sound driver RPC client (commands 0x17-0x23) and its 10-byte command record builders.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_CDVD_RPC_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Library state in small data (gp = 0x464BF0). */
#define CD_SCMD_SEMA (*(volatile int *)0x0045CC30)  /* -32704(gp): S-command semaphore */
#define CD_EXT_SEMA (*(volatile int *)0x0045CC34)   /* -32700(gp): extended RPC semaphore */
#define CD_NO_DISC_REGS (*(volatile int *)0x0045CC3C) /* -32692(gp): status registers faked? */
#define LIB_READY (*(volatile int *)0x0045CC40)     /* -32688(gp): set by func_0010D0D0 */
#define SND_SEMA (*(volatile int *)0x0045CC44)      /* -32684(gp): sound RPC semaphore */

/* libcdvd buffers: S-command parameters at 0x560D80, extended RPC buffer at +0xC0. */
#define CD_BUF ((volatile u8 *)0x00560D80)
#define CD_BUF_W(off) (*(volatile int *)(CD_BUF + (off)))
#define CD_EXT_CLIENT ((void *)0x00560EA8)          /* SifRpcClientData */
#define SND_CLIENT ((void *)0x00560ED0)             /* SifRpcClientData */

/* Sound RPC: reply copy request at 0x400D00 (src, dst, size), send/receive buffer at 0x400D40. */
#define SND_COPY ((volatile u32 *)0x00400D00)
#define SND_BUF ((volatile u32 *)0x00400D40)
#define SND_BUF_SIZE 0x440

/* Kernel syscall stubs and other library functions (not in sw2e_protos.h). */
int func_00127DF0(int sema);           /* DeleteSema (syscall 0x41) */
int func_00127E00(int sema);           /* SignalSema (syscall 0x42) */
int func_00127E20(int sema);           /* WaitSema (syscall 0x44) */
int func_00127E30(int sema);           /* PollSema (syscall 0x45) */
void func_00128060(int mode);          /* FlushCache (syscall 0x64) */
int func_00128180(int id);             /* sceSifDmaStat (syscall 0x76) */
u32 func_001281A0(void *dma, int n);   /* sceSifSetDma (syscall 0x77) */
u32 func_0012ABF8(int reg);            /* sceSifGetReg? (EE-side copy of SIF registers, 0x564500) */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *end_arg); /* sceSifCallRpc */
int func_0012BF28(void *client);       /* sceSifCheckStatRpc */
int func_0010BA08(int mode);           /* libcdvd: S-command channel busy? */
int func_0010BA60(int mode, int cmd, int size); /* libcdvd: send S-command cmd with size bytes */
int func_0010B460(void);               /* libcdvd: already initialised? */
int func_0010BB48(void *init);         /* libcdvd: initialise */
int func_0010FAC8(void);               /* other library start-up */
int func_00113F40(void);               /* other library start-up */
void func_0011EB80(void *dst, const void *src, int n); /* memcpy */
void func_0011ED38(void *p, int c, int n);             /* memset */
int func_0010B530(void);
int func_0010BD08(void);

/* This packet. */
int func_0010C538(void);
int func_0010C9E8(int mode);
int func_0010CA40(int mode, int fno, int size);
int func_0010CFC8(int sema, int mode);
int func_0010D028(u32 src, u8 *dst, int max);
int func_0010D0D0(int *init);
void func_0010D5A0(void *arg);
int func_0010D758(int mode, int fno);
int func_0010D808(int mode);
int func_0010DBD0(int v, int shift, int bits);
void func_0010DBE8(u8 *buf, int index, int shift, int bits, int value);

/* Common shape of the simple S-command wrappers: lock, send, unlock. */
static int cd_scmd_simple(int cmd)
{
    int r;

    func_0010CFC8(CD_SCMD_SEMA, 1);
    r = func_0010BA60(1, cmd, 0);
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* Common shape of the simple extended RPC wrappers. */
static int cd_ext_simple(int fno)
{
    int r;

    func_0010CFC8(CD_EXT_SEMA, 1);
    r = func_0010CA40(1, fno, 0);
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010C478, 0x54 bytes. Sends libcdvd S-command 0x9E (sceCdPause? the game calls it when the
 * disc status shows a paused/spinning state) with the semaphore taken in the given mode. */
int func_0010C478(int mode)
{
    int r;

    r = func_0010CFC8(CD_SCMD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x9E, 0);
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C4D0, 0x68 bytes. Sends S-command 0x9F (sceCdStandby?) and, when it was accepted,
 * returns the drive status from func_0010C538. */
int func_0010C4D0(int mode)
{
    int r;

    r = func_0010CFC8(CD_SCMD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x9F, 0);
    if (r >= 0)
        r = func_0010C538();
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C538, 0x38 bytes. Drive status from SIF register 0x18 (sceCdStatus?); when the flag at
 * 0x45CC3C is set, bits 5-7 are cleared and the status forced to 5. */
int func_0010C538(void)
{
    u32 v = func_0012ABF8(0x18);

    if (CD_NO_DISC_REGS != 0)
        v = (v & ~0xE0) | 5;
    return v;
}

/* 0x0010C570, 0xA8 bytes. Reads SIF register 0x19 as a size (bits 20+ times 0x800) and a
 * position (low 20 bits times 16), stores them when the pointers are given and returns the
 * position in percent of the size (0 when the size is 0). Stream buffer fill level? */
u32 func_0010C570(u32 *size, u32 *pos)
{
    u32 total;
    u32 done;

    if (CD_NO_DISC_REGS != 0) {
        done = 0;
        total = 0;
    } else {
        u32 v = func_0012ABF8(0x19);

        total = (v >> 20) << 11;
        done = (v & 0xFFFFF) << 4;
    }
    if (size != 0)
        *size = total;
    if (pos != 0)
        *pos = done;
    if (total == 0)
        return 0;
    return (done * 100) / total;
}

/* 0x0010C618, 0x48 bytes. Sends S-command 0xAD (blocking). */
int func_0010C618(void)
{
    return cd_scmd_simple(0xAD);
}

/* 0x0010C660, 0x48 bytes. Sends S-command 0xAE (blocking). */
int func_0010C660(void)
{
    return cd_scmd_simple(0xAE);
}

/* 0x0010C6A8, 0x48 bytes. Sends S-command 0xAF (blocking). */
int func_0010C6A8(void)
{
    return cd_scmd_simple(0xAF);
}

/* 0x0010C6F0, 0x54 bytes. Sends S-command 0xA0 with the semaphore taken in the given mode. */
int func_0010C6F0(int mode)
{
    int r;

    r = func_0010CFC8(CD_SCMD_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0xA0, 0);
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C748, 0x90 bytes. Sends S-command 0xA1 with three words of parameters (when the
 * S-command channel is free). */
int func_0010C748(int a, int b, int c)
{
    int r;

    func_0010CFC8(CD_SCMD_SEMA, 1);
    r = func_0010BA08(1);
    if (r == 0) {
        CD_BUF_W(8) = c;
        CD_BUF_W(0) = a;
        CD_BUF_W(4) = b;
        r = func_0010BA60(1, 0xA1, 0xC);
    }
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C7D8, 0x48 bytes. Sends S-command 0xA2 (blocking). */
int func_0010C7D8(void)
{
    return cd_scmd_simple(0xA2);
}

/* 0x0010C820, 0xA0 bytes. Sends S-command 0xA3 with a word and a value or string packed by
 * func_0010D028 (bit 31 of the address = string, kept in the command number); -2 when the
 * string does not fit. */
int func_0010C820(u32 src, int a)
{
    int r;
    int n;

    func_0010CFC8(CD_SCMD_SEMA, 1);
    r = func_0010BA08(1);
    if (r == 0) {
        CD_BUF_W(0) = a;
        n = func_0010D028(src, (u8 *)(CD_BUF + 4), 0x6C);
        r = -2;
        if (n >= 0)
            r = func_0010BA60(1, (src & 0x80000000) | 0xA3, n + 4);
    }
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C8C0, 0xB4 bytes. Sends S-command 0xA4 with three words, flushing the data cache
 * first, and returns the reply word at 0x560E10 through out. */
int func_0010C8C0(int a, int b, int c, int *out)
{
    int r;

    func_0010CFC8(CD_SCMD_SEMA, 1);
    r = func_0010BA08(1);
    if (r == 0) {
        CD_BUF_W(0) = a;
        CD_BUF_W(4) = b;
        CD_BUF_W(8) = c;
        func_00128060(0);
        r = func_0010BA60(1, 0xA4, 0xC);
        *out = CD_BUF_W(0x90);
    }
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C978, 0x6C bytes. Sends S-command 0xA5 with one word. */
int func_0010C978(int a)
{
    int r;

    func_0010CFC8(CD_SCMD_SEMA, 1);
    r = func_0010BA08(1);
    if (r == 0) {
        CD_BUF_W(0) = a;
        r = func_0010BA60(1, 0xA5, 4);
    }
    func_00127E00(CD_SCMD_SEMA);
    return r;
}

/* 0x0010C9E8, 0x54 bytes. Waits for the extended libcdvd RPC client to be idle (mode bit 0
 * set = wait); -1 when busy and not waiting, -10 before the library is started. */
int func_0010C9E8(int mode)
{
    if (LIB_READY == 0)
        return -10;
    while (func_0012BF28(CD_EXT_CLIENT) != 0) {
        if ((mode & 1) == 0)
            return -1;
    }
    return 0;
}

/* 0x0010CA40, 0xB4 bytes. Calls function fno of the extended libcdvd RPC server with size bytes
 * from 0x560E40 (reply in the same buffer). Mode 1 = blocking call, returns the first reply
 * word; other modes return 0 (asynchronous). -99 when the call fails. */
int func_0010CA40(int mode, int fno, int size)
{
    int kind = mode & 3;
    int r;

    r = func_0010C9E8(mode);
    if (r != 0)
        return r;
    r = func_0012BD28(CD_EXT_CLIENT, fno, kind != 1, (void *)(CD_BUF + 0xC0), size,
                      (void *)(CD_BUF + 0xC0), 0x20, 0, 0);
    if (r != 0) {
        CD_BUF_W(0xC0) = -99;
        return -99;
    }
    if (kind == 1)
        return CD_BUF_W(0xC0);
    return 0;
}

/* 0x0010CAF8, 0x5C bytes. Waits for (or polls) the end of an asynchronous extended RPC call
 * and returns its first reply word (sceCdSync-like). */
int func_0010CAF8(int mode)
{
    int r;

    r = func_0010CFC8(CD_EXT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010C9E8((mode & 3) == 1);
    if (r == 0)
        r = CD_BUF_W(0xC0);
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010CB58, 0x78 bytes. Extended RPC 0xB0; returns the two reply words through a and b. */
int func_0010CB58(int *a, int *b)
{
    int r;

    func_0010CFC8(CD_EXT_SEMA, 1);
    r = func_0010CA40(1, 0xB0, 0);
    *a = CD_BUF_W(0xD0);
    *b = CD_BUF_W(0xD4);
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010CBD0, 0x48 bytes. Extended RPC 0xB2 (blocking, no parameters). */
int func_0010CBD0(void)
{
    return cd_ext_simple(0xB2);
}

/* 0x0010CC18, 0x80 bytes. Extended RPC 0xB1 with two words. */
int func_0010CC18(int a, int b)
{
    int r;

    func_0010CFC8(CD_EXT_SEMA, 1);
    r = func_0010C9E8(1);
    if (r == 0) {
        CD_BUF_W(0xC4) = b;
        CD_BUF_W(0xC0) = a;
        r = func_0010CA40(1, 0xB1, 8);
    }
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010CC98, 0x48 bytes. Extended RPC 0xB3 (blocking, no parameters). */
int func_0010CC98(void)
{
    return cd_ext_simple(0xB3);
}

/* 0x0010CCE0, 0x48 bytes. Extended RPC 0xB4 (blocking, no parameters). */
int func_0010CCE0(void)
{
    return cd_ext_simple(0xB4);
}

/* 0x0010CD28, 0x6C bytes. Extended RPC 0xB5 with one word, started in mode 3 (asynchronous). */
int func_0010CD28(int a)
{
    int r;

    func_0010CFC8(CD_EXT_SEMA, 1);
    r = func_0010C9E8(1);
    if (r == 0) {
        CD_BUF_W(0xC0) = a;
        r = func_0010CA40(3, 0xB5, 4);
    }
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010CD98, 0xA0 bytes. Extended RPC 0xB6 with one word; returns the two reply words
 * through b and c. */
int func_0010CD98(int a, int *b, int *c)
{
    int r;

    func_0010CFC8(CD_EXT_SEMA, 1);
    r = func_0010C9E8(1);
    if (r == 0) {
        CD_BUF_W(0xC0) = a;
        r = func_0010CA40(1, 0xB6, 4);
        *b = CD_BUF_W(0xD0);
        *c = CD_BUF_W(0xD4);
    }
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010CE38, 0x48 bytes. Extended RPC 0xB7 (blocking, no parameters). */
int func_0010CE38(void)
{
    return cd_ext_simple(0xB7);
}

/* 0x0010CE80, 0x48 bytes. Extended RPC 0xBB (blocking, no parameters). */
int func_0010CE80(void)
{
    return cd_ext_simple(0xBB);
}

/* 0x0010CEC8, 0x48 bytes. Extended RPC 0xB8 (blocking, no parameters). */
int func_0010CEC8(void)
{
    return cd_ext_simple(0xB8);
}

/* 0x0010CF10, 0x48 bytes. Extended RPC 0xB9 (blocking, no parameters). */
int func_0010CF10(void)
{
    return cd_ext_simple(0xB9);
}

/* 0x0010CF58, 0x6C bytes. Extended RPC 0xBA with one word, started in mode 3 (asynchronous). */
int func_0010CF58(int a)
{
    int r;

    func_0010CFC8(CD_EXT_SEMA, 1);
    r = func_0010C9E8(1);
    if (r == 0) {
        CD_BUF_W(0xC0) = a;
        r = func_0010CA40(3, 0xBA, 4);
    }
    func_00127E00(CD_EXT_SEMA);
    return r;
}

/* 0x0010CFC8, 0x60 bytes. Takes a library semaphore: mode bit 0 set = wait (returns 0),
 * otherwise poll (0 when taken, -1 when busy). -10 before start-up or for a bad semaphore. */
int func_0010CFC8(int sema, int mode)
{
    if (LIB_READY == 0 || sema < 0)
        return -10;
    if (mode & 1) {
        func_00127E20(sema);
        return 0;
    }
    if (func_00127E30(sema) != -1)
        return 0;
    return -1;
}

/* 0x0010D028, 0x64 bytes. Packs a command argument: a plain value (bit 31 clear) is stored as
 * one word (returns 4); with bit 31 set the rest is the address of a string copied with its
 * terminator, up to max bytes (returns its length, -1 when too long or empty). */
int func_0010D028(u32 src, u8 *dst, int max)
{
    const u8 *p;
    int n = 0;
    u8 c;

    if ((int)src >= 0) {
        *(u32 *)dst = src;
        return 4;
    }
    p = (const u8 *)(src & 0x7FFFFFFF);
    do {
        n++;
        if (max < n)
            return -1;
        c = *p++;
        *dst++ = c;
    } while (c != 0);
    return n < 2 ? -1 : n;
}

/* 0x0010D090, 0x3C bytes. Starts the libraries with a zeroed 20-byte set-up block whose first
 * word is mode. */
int func_0010D090(int mode)
{
    int init[5];

    func_0011ED38(init, 0, 0x14);
    init[0] = mode;
    return func_0010D0D0(init);
}

/* 0x0010D0D0, 0x5C bytes. Library start-up (once): libcdvd (unless already up), then two more
 * libraries, then marks the RPC wrappers of this file ready. Returns 0 when already started. */
int func_0010D0D0(int *init)
{
    int r;

    if (LIB_READY != 0)
        return 0;
    if (func_0010B460() == 0)
        func_0010BB48(init);
    func_0010FAC8();
    r = func_00113F40();
    LIB_READY = 1;
    return r;
}

/* 0x0010D130, 0x2C bytes. Calls func_0010BD08 when func_0010B530 returns 0 (library shut-down
 * or reset?); returns the last result. */
int func_0010D130(void)
{
    int r = func_0010B530();

    if (r == 0)
        r = func_0010BD08();
    return r;
}

/* 0x0010D160, 0x68 bytes. Starts one SIF DMA transfer to the IOP (src, dst, size, mode 0);
 * wait == 1 waits for it and returns 0, otherwise returns the transfer id. */
int func_0010D160(u32 src, u32 dst, int size, int wait)
{
    struct {
        u32 data;
        u32 addr;
        int size;
        int mode;
    } dma;
    int id;

    dma.data = src;
    dma.addr = dst;
    dma.size = size;
    dma.mode = 0;
    id = func_001281A0(&dma, 1);
    if (wait != 1)
        return id;
    while (func_00128180(id) >= 0)
        ;
    return 0;
}

/* 0x0010D1C8, 0x14 bytes. State of a SIF DMA transfer (sceSifDmaStat). */
int func_0010D1C8(int id)
{
    return func_00128180(id);
}

/* 0x0010D1E0, 0x3C bytes. Sound RPC shut-down: waits for the client, deletes the semaphore. */
int func_0010D1E0(void)
{
    func_0010CFC8(SND_SEMA, 1);
    func_0010D808(1);
    func_00127DF0(SND_SEMA);
    SND_SEMA = -1;
    return 0;
}

/* 0x0010D220, 0x90 bytes. Sound RPC 0x23: asks for 0x40 bytes of state, copied to dst by the
 * end callback func_0010D5A0. */
int func_0010D220(int mode, u32 dst)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        SND_COPY[1] = dst;
        SND_COPY[0] = 0x00400D40;
        SND_COPY[2] = 0x40;
        r = func_0010D758(mode, 0x23);
    }
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D2B0, 0x6C bytes. Sound RPC 0x20 (no parameters). */
int func_0010D2B0(int mode)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0)
        r = func_0010D758(mode, 0x20);
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D320, 0xC0 bytes. Sound RPC 0x1F with five words (the first a 16-bit value). */
int func_0010D320(int mode, u16 a, int b, int c, int d, int e)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        SND_BUF[4] = e;
        SND_BUF[0] = a;
        SND_BUF[1] = b;
        SND_BUF[2] = c;
        SND_BUF[3] = d;
        r = func_0010D758(mode, 0x1F);
    }
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D3E0, 0x6C bytes. Sound RPC 0x1D (no parameters). */
int func_0010D3E0(int mode)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0)
        r = func_0010D758(mode, 0x1D);
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D450, 0x6C bytes. Sound RPC 0x1E (no parameters). */
int func_0010D450(int mode)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0)
        r = func_0010D758(mode, 0x1E);
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D4C0, 0x6C bytes. Sound RPC 0x21 (blocking) and packs the 24 reply words into a mask:
 * sum of word i shifted left by i (one bit per voice?). */
int func_0010D4C0(void)
{
    int r;
    int sum;
    int i;

    r = func_0010CFC8(SND_SEMA, 1);
    if (r != 0)
        return r;
    func_0010D758(1, 0x21);
    func_00127E00(SND_SEMA);
    sum = 0;
    for (i = 0; i < 24; i++)
        sum += SND_BUF[i] << i;
    return sum;
}

/* 0x0010D530, 0x6C bytes. Sound RPC 0x22 (blocking), reply packed like func_0010D4C0. */
int func_0010D530(void)
{
    int r;
    int sum;
    int i;

    r = func_0010CFC8(SND_SEMA, 1);
    if (r != 0)
        return r;
    func_0010D758(1, 0x22);
    func_00127E00(SND_SEMA);
    sum = 0;
    for (i = 0; i < 24; i++)
        sum += SND_BUF[i] << i;
    return sum;
}

/* 0x0010D5A0, 0x40 bytes. End callback of the sound RPC calls: copies the reply to the
 * destination asked for at 0x400D00 (once). */
void func_0010D5A0(void *arg)
{
    (void)arg;
    if (SND_COPY[1] != 0) {
        func_0011EB80((void *)SND_COPY[1], (void *)SND_COPY[0], SND_COPY[2]);
        SND_COPY[1] = 0;
    }
}

/* 0x0010D5E0, 0x88 bytes. Sound RPC 0x1C with a mode byte below 3 (-40 otherwise). */
int func_0010D5E0(int mode, u8 value)
{
    int r;

    if (value >= 3)
        return -40;
    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        SND_BUF[0] = value;
        r = func_0010D758(mode, 0x1C);
    }
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D668, 0x90 bytes. Sound RPC 0x19 with two words. */
int func_0010D668(int mode, int a, int b)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        SND_BUF[1] = b;
        SND_BUF[0] = a;
        r = func_0010D758(mode, 0x19);
    }
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D6F8, 0x5C bytes. Waits for (or polls) the end of an asynchronous sound RPC call and
 * returns its first reply word. */
int func_0010D6F8(int mode)
{
    int r;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808((mode & 3) == 1);
    if (r == 0)
        r = SND_BUF[0];
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010D758, 0xAC bytes. Calls function fno of the sound RPC server with the 0x440-byte
 * buffer at 0x400D40 both ways; the end callback func_0010D5A0 is passed when a reply copy is
 * pending. Mode 1 = blocking (returns the first reply word); a failed call also returns it. */
int func_0010D758(int mode, int fno)
{
    int kind = mode & 3;
    int r;

    r = func_0010D808(mode);
    if (r != 0)
        return r;
    r = func_0012BD28(SND_CLIENT, fno, kind != 1, (void *)SND_BUF, SND_BUF_SIZE, (void *)SND_BUF,
                      SND_BUF_SIZE, SND_COPY[1] != 0 ? func_0010D5A0 : 0, (void *)SND_BUF);
    if (r != 0 || kind == 1)
        return SND_BUF[0];
    return 0;
}

/* 0x0010D808, 0x54 bytes. Waits for the sound RPC client to be idle (mode bit 0 set = wait);
 * -1 when busy and not waiting, -10 before the library is started. */
int func_0010D808(int mode)
{
    if (LIB_READY == 0)
        return -10;
    while (func_0012BF28(SND_CLIENT) != 0) {
        if ((mode & 1) == 0)
            return -1;
    }
    return 0;
}

/* 0x0010D860, 0xD0 bytes. Sound RPC 0x1A: sends count (1-255) and count*8 bytes from src; the
 * reply (count words) is copied to dst by the end callback. Returns the idle check result (the
 * call's own result is dropped). */
int func_0010D860(int mode, const void *src, u32 dst, u32 count)
{
    int r;
    int busy;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    busy = func_0010D808(mode);
    if (busy == 0 && count < 0x100 && count != 0) {
        SND_BUF[0] = count;
        func_0011EB80((void *)(SND_BUF + 1), (void *)src, count * 8);
        SND_COPY[1] = dst;
        SND_COPY[0] = 0x00400D44;
        SND_COPY[2] = count * 4;
        func_0010D758(mode, 0x1A);
    }
    func_00127E00(SND_SEMA);
    return busy;
}

/* 0x0010D930, 0x120 bytes. Sound RPC 0x1B: like func_0010D860 with a 24-bit mask word; refused
 * when (bits set in the mask) * count * 4 does not fit the buffer. */
int func_0010D930(int mode, const void *src, u32 dst, u32 count, u32 mask)
{
    int r;
    int busy;
    int bits;
    int i;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    busy = func_0010D808(mode);
    if (busy == 0 && count < 0x100 && count != 0) {
        bits = 0;
        for (i = 0; i < 24; i++) {
            if (mask & (1 << i))
                bits++;
        }
        if ((u32)(bits * count * 4) < 0x43C) {
            SND_BUF[1] = mask;
            SND_BUF[0] = count;
            func_0011EB80((void *)(SND_BUF + 2), (void *)src, count * 8);
            SND_COPY[1] = dst;
            SND_COPY[0] = 0x00400D44;
            SND_COPY[2] = count * 4;
            func_0010D758(mode, 0x1B);
        }
    }
    func_00127E00(SND_SEMA);
    return busy;
}

/* 0x0010DA50, 0xA4 bytes. Sound RPC 0x18 with a 20-byte parameter block. */
int func_0010DA50(int mode, const u8 *params)
{
    int r;
    int i;

    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        for (i = 0; i < 20; i++)
            ((volatile u8 *)SND_BUF)[i] = params[i];
        r = func_0010D758(mode, 0x18);
    }
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010DAF8, 0xD8 bytes. Sound RPC 0x17: clears the buffer, then sends size (below 0x439),
 * 8 zero bytes and size bytes of data. */
int func_0010DAF8(int mode, u32 size, const void *data)
{
    int r;
    int i;

    if (size >= 0x439)
        return -40;
    r = func_0010CFC8(SND_SEMA, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        func_0011ED38((void *)SND_BUF, 0, SND_BUF_SIZE);
        SND_BUF[0] = size;
        for (i = 4; i < 12; i++)
            ((volatile u8 *)SND_BUF)[i] = 0;
        func_0011EB80((void *)((volatile u8 *)SND_BUF + 12), (void *)data, size);
        r = func_0010D758(mode, 0x17);
    }
    func_00127E00(SND_SEMA);
    return r;
}

/* 0x0010DBD0, 0x18 bytes. Bit field of v: bits shift .. shift+bits-1 (arithmetic shift). */
int func_0010DBD0(int v, int shift, int bits)
{
    return (v >> shift) & ((1 << bits) - 1);
}

/* 0x0010DBE8, 0x58 bytes. Writes value into bits shift .. shift+bits-1 of buf[index] (a whole
 * byte store for shift 0, 8 bits). */
void func_0010DBE8(u8 *buf, int index, int shift, int bits, int value)
{
    u8 *p = buf + index;
    int mask;

    if (shift == 0 && bits == 8) {
        *p = (u8)value;
        return;
    }
    mask = (signed char)((1 << bits) - 1);
    *p = (u8)((*p & ~(mask << shift)) | ((value & mask) << shift));
}

/* Range check shared by the record builders: pitch-like value g, with bit 0x4000 selecting the
 * range 0xB50..0x14B0 instead of 0x800..0x2000. */
static int g_value_ok(u32 g)
{
    if (g & 0x4000)
        return (g & ~0x4000) - 0xB50 <= 0x960;
    return (g & ~0x4000) - 0x800 <= 0x1800;
}

/* Packs the common part of a 10-byte sound driver record: kind in the top nibble of byte 0,
 * then a (4 bits), b (4 bits), c (7 bits), d (11 bits). */
static void rec_head(u8 *rec, int kind, u8 a, u8 b, u8 c, u32 d)
{
    int i;

    for (i = 9; i >= 0; i--)
        rec[i] = 0;
    func_0010DBE8(rec, 0, 4, 4, kind);
    func_0010DBE8(rec, 0, 0, 4, a);
    func_0010DBE8(rec, 1, 4, 4, b);
    func_0010DBE8(rec, 1, 0, 4, func_0010DBD0(c, 3, 4));
    func_0010DBE8(rec, 2, 5, 3, func_0010DBD0(c, 0, 3));
    func_0010DBE8(rec, 2, 0, 5, func_0010DBD0(d, 6, 5));
    func_0010DBE8(rec, 3, 2, 6, func_0010DBD0(d, 0, 6));
}

/* Packs e (sign bit + 14 bits) into bytes 3-5. */
static void rec_e(u8 *rec, int e)
{
    if (e < 0) {
        e = -e;
        func_0010DBE8(rec, 3, 1, 1, 1);
    }
    func_0010DBE8(rec, 3, 0, 1, func_0010DBD0(e, 13, 1));
    func_0010DBE8(rec, 4, 0, 8, func_0010DBD0(e, 5, 8));
    func_0010DBE8(rec, 5, 3, 5, func_0010DBD0(e, 0, 5));
}

/* Packs f (sign bit + 14 bits) into bytes 5-7. */
static void rec_f(u8 *rec, int f)
{
    if (f < 0) {
        f = -f;
        func_0010DBE8(rec, 5, 2, 1, 1);
    }
    func_0010DBE8(rec, 5, 0, 2, func_0010DBD0(f, 12, 2));
    func_0010DBE8(rec, 6, 0, 8, func_0010DBD0(f, 4, 8));
    func_0010DBE8(rec, 7, 4, 4, func_0010DBD0(f, 0, 4));
}

/* Packs g (15 bits) into bytes 7-9. */
static void rec_g(u8 *rec, int g)
{
    func_0010DBE8(rec, 7, 0, 4, func_0010DBD0(g, 11, 4));
    func_0010DBE8(rec, 8, 0, 8, func_0010DBD0(g, 3, 8));
    func_0010DBE8(rec, 9, 5, 3, func_0010DBD0(g, 0, 3));
}

/* Shared argument checks: -41 a, -42 b, -43 c, -45 d, 0 when fine. */
static int rec_check(u8 a, u8 b, u8 c, u32 d)
{
    if (a >= 0x10)
        return -41;
    if (b >= 0xF)
        return -42;
    if (c & 0x80)
        return -43;
    if (d >= 0x800)
        return -45;
    return 0;
}

/* 0x0010DC40, 0x3D4 bytes. Builds a 10-byte sound driver record of kind 1 (a, b, c, d, signed
 * e and f within +-0x3FFF, g checked by range); returns its size 10, or -41..-47 for a bad
 * argument (-46 e or f, -47 g). */
int func_0010DC40(u8 *rec, u8 a, u8 b, u8 c, u32 d, int e, int f, int g)
{
    int r = rec_check(a, b, c, d);

    if (r != 0)
        return r;
    if ((u32)(e + 0x3FFF) >= 0x7FFF || (u32)(f + 0x3FFF) >= 0x7FFF)
        return -46;
    if (!g_value_ok(g))
        return -47;
    rec_head(rec, 1, a, b, c, d);
    rec_e(rec, e);
    rec_f(rec, f);
    rec_g(rec, g);
    return 10;
}

/* 0x0010E018, 0x3D4 bytes. Same as func_0010DC40 with record kind 4. */
int func_0010E018(u8 *rec, u8 a, u8 b, u8 c, u32 d, int e, int f, int g)
{
    int r = rec_check(a, b, c, d);

    if (r != 0)
        return r;
    if ((u32)(e + 0x3FFF) >= 0x7FFF || (u32)(f + 0x3FFF) >= 0x7FFF)
        return -46;
    if (!g_value_ok(g))
        return -47;
    rec_head(rec, 4, a, b, c, d);
    rec_e(rec, e);
    rec_f(rec, f);
    rec_g(rec, g);
    return 10;
}

/* 0x0010E3F0, 0x390 bytes. Kind 4 record without g: sets the "g unchanged" bit (byte 9 bit 4)
 * and stores 0x7FFF as g. */
int func_0010E3F0(u8 *rec, u8 a, u8 b, u8 c, u32 d, int e, int f)
{
    int r = rec_check(a, b, c, d);

    if (r != 0)
        return r;
    if ((u32)(e + 0x3FFF) >= 0x7FFF || (u32)(f + 0x3FFF) >= 0x7FFF)
        return -46;
    rec_head(rec, 4, a, b, c, d);
    rec_e(rec, e);
    rec_f(rec, f);
    func_0010DBE8(rec, 9, 4, 1, 1);
    rec_g(rec, 0x7FFF);
    return 10;
}

/* 0x0010E780, 0x39C bytes. Kind 4 record without e and f: both stored as -0x7FFF (sign bits
 * set, 0x7FFF magnitude) and the "e/f unchanged" bit (byte 9 bit 3) set. */
int func_0010E780(u8 *rec, u8 a, u8 b, u8 c, u32 d, int g)
{
    int r = rec_check(a, b, c, d);

    if (r != 0)
        return r;
    if (!g_value_ok(g))
        return -47;
    rec_head(rec, 4, a, b, c, d);
    func_0010DBE8(rec, 3, 1, 1, 1);
    func_0010DBE8(rec, 3, 0, 1, func_0010DBD0(0x7FFF, 13, 1));
    func_0010DBE8(rec, 4, 0, 8, func_0010DBD0(0x7FFF, 5, 8));
    func_0010DBE8(rec, 5, 3, 5, func_0010DBD0(0x7FFF, 0, 5));
    func_0010DBE8(rec, 5, 2, 1, 1);
    func_0010DBE8(rec, 5, 0, 2, func_0010DBD0(0x7FFF, 12, 2));
    func_0010DBE8(rec, 6, 0, 8, func_0010DBD0(0x7FFF, 4, 8));
    func_0010DBE8(rec, 7, 4, 4, func_0010DBD0(0x7FFF, 0, 4));
    rec_g(rec, g);
    func_0010DBE8(rec, 9, 3, 1, 1);
    return 10;
}

#endif /* SW2E_PC */
