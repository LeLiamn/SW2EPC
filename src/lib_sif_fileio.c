/*
 * lib_sif_fileio.c - libkernl: SIF commands (send, interrupt handler), SIF RPC (bind, call, other
 * data, server queues and request loop) and the EE file I/O client (open, close, lseek and the
 * fileio RPC server set-up).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_SIF_FILEIO_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Field access on library records (all 32-bit on the PS2). */
#define W(p, o) (*(int *)((u8 *)(p) + (o)))
#define UW(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define P(p, o) (*(u8 **)((u8 *)(p) + (o)))

/* Uncached mirror of a main RAM address. */
#define UNCACHED(p) ((u8 *)((u32)(p) | 0x20000000))

/* SIF DMA transfer descriptor (sceSifSetDma). */
typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDma;

/* Kernel semaphore parameters (CreateSema). */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    const char *option;
} SemaParam;

/* SIF command state (0x564358): +0 receive buffer, +8 IOP-side command buffer address,
 * +0xC system handler table, +0x10 its size, +0x14 user handler table, +0x18 its size.
 * Handler entries are 12 bytes: handler, argument, gp of the owner. */
#define SIFCMD ((u8 *)0x00564358)
#define SIFCMD_IOP_BUF (*(void **)0x00564360)

/* SIF RPC state (0x565D80): +0 last packet id, +4 packet table (+8 count), +0x14 reply table
 * (+0x18 count), +0x1C client reply table (+0x20 count), +0x24 next reply index, +0x28 first
 * server queue. Packets are 0x40 bytes. */
#define RPC_DATA ((u8 *)0x00565D80)
#define RPC_INITED (*(int *)0x00403AD0)

/* RPC packet fields: 0x10 rec_id (bit 0 in use, bit 2 has a table slot, slot in the high half),
 * 0x14 packet address, 0x18 rpc id, 0x1C client, 0x20.. per command. */

/* File I/O client state. */
#define FIO_CLIENT ((u8 *)0x00567500)        /* SifRpcClientData, server at +0x24 */
#define FIO_SERVER_VER ((u8 *)0x00567528)    /* 4-character server version */
#define FIO_CMD_DATA ((void *)0x00567540)
#define FIO_CALLBACK ((u8 *)0x00567580)      /* +0 function, +4 argument */
#define FIO_CALLBACK_GP (*(u32 *)0x005675C0)
#define FIO_IOB ((u8 *)0x00567300)           /* 32 x 16 bytes: +0 IOP fd, +4 mode flags */
#define FIO_IOB_END ((u8 *)0x00567500)
#define FIO_REPLY ((u8 *)0x00566A80)         /* 2 x 0x440 reply records from the IOP */
#define FIO_RECV ((u8 *)0x00566A40)          /* RPC receive buffer */
#define FIO_SEND_INIT ((u32 *)0x00565DC0)    /* start-up request */
#define FIO_SEND ((u8 *)0x00565E00)          /* request record: +0 sema, +4 result ptr, +8 size */
#define FIO_REPLY_INDEX (*(int *)0x00403B58)
#define FIO_INITED (*(int *)0x00403B5C)
#define FIO_SERVER_V2 (*(int *)0x00403B60)
#define FIO_SEMA (*(int *)0x00403B64)
#define FIO_IOB_SEMA (*(int *)0x00403B68)
#define FIO_QUE_SEMA (*(int *)0x00403B6C)
#define FIO_VER_ALT (*(const char **)0x00403B70)
#define FIO_LIB_VER ((const char *)0x00403AAC)  /* "3000" of "PsIIlibkernl3000" */
#define FIO_ASYNC_SEMAS ((int *)0x00403AD8)     /* 32 semaphores of no-wait requests, -1 free */

/* Kernel syscall stubs and other library functions (not in sw2e_protos.h). */
void func_00127D00(void);                      /* SleepThread (syscall 0x32) */
int func_00127DE0(SemaParam *param);           /* CreateSema (syscall 0x40) */
int func_00127DF0(int sema);                   /* DeleteSema (syscall 0x41) */
int func_00127E00(int sema);                   /* SignalSema (syscall 0x42) */
int func_00127E10(int sema);                   /* iSignalSema (syscall -0x43) */
int func_00127E20(int sema);                   /* WaitSema (syscall 0x44) */
u32 func_001281A0(SifDma *dma, int count);     /* sceSifSetDma (syscall 0x77) */
u32 func_001281B0(SifDma *dma, int count);     /* isceSifSetDma (syscall -0x77) */
void func_001281D0(void);                      /* isceSifSetDChain (syscall -0x78) */
int func_001281E0(u32 reg, u32 value);         /* sceSifSetReg (syscall 0x79) */
u32 func_001281F0(u32 reg);                    /* sceSifGetReg (syscall 0x7A) */
void func_00128E58(int usec);                  /* short wait */
u32 func_0012ABF8(int reg);                    /* sceSifGetSreg */
void func_0012AC40(void);                      /* sceSifInitCmd */
void func_0012AEC0(void);                      /* sceSifExitCmd */
void func_0012AF28(u32 cmd, void (*handler)(void *, void *), void *data); /* sceSifAddCmdHandler */
void func_0012BC98(void *pkt, void *data);     /* RPC call request handler (0x8000000A) */
int func_00131EA0(void);                       /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                      /* EI */
int func_00133C60(u32 ticks, u32 (*handler)(int, u32, u32, void *), void *arg); /* iSetAlarm */
int func_0011EAE8(const void *a, const void *b, int n); /* memcmp */
void func_0011EB80(void *dst, const void *src, int n);  /* memcpy */
void func_0011ED38(void *p, int c, int n);              /* memset */

/* This packet. */
u32 func_0012AFF0(u32 cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size);
u32 func_0012B128(u32 cid, void *pkt, int pktsize, void *src, void *dest, int size);
u32 func_0012B168(u32 cid, void *pkt, int pktsize, void *src, void *dest, int size);
int func_0012B1A8(int channel);
void func_0012B2F0(void *addr, int size);
void func_0012B3A0(int mode);
void func_0012B540(void);
u8 *func_0012B568(u8 *rpc);
void func_0012B610(u8 *pkt);
u8 *func_0012B630(u8 *rpc);
u8 *func_0012B660(u8 *rpc, int slot);
void func_0012B6A0(void *pkt, void *data);
u32 func_0012B770(int id, u32 t0, u32 t1, void *arg);
void func_0012B7B0(void *pkt, void *data);
int func_0012B880(u8 *rd, void *src, void *dest, int size, int mode);
u8 *func_0012B9E8(int sid, u8 *rpc);
u32 func_0012BA38(int id, u32 t0, u32 t1, void *arg);
void func_0012BA78(void *pkt, void *data);
int func_0012BB48(void *client, u32 rpc_number, int mode);
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *end_arg);
int func_0012BF28(void *client);
void func_0012BF68(u8 *queue, int thread_id);
u8 *func_0012C0D0(u8 *server, u8 *queue);
u8 *func_0012C168(u8 *queue);
u8 *func_0012C1F8(u8 *queue);
void func_0012C250(u8 *server);
void func_0012C418(u8 *queue);
void func_0012C458(void);
int func_0012C4C8(void);
u8 *func_0012C548(void);
int func_0012C5D0(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *end_arg, int nowait);
u8 *func_0012C6C0(u32 fd);
void func_0012C730(void *pkt, void *data);
void func_0012CAE8(void);
int func_0012CB40(int op);
void func_0012CB70(void);
void func_0012CC20(void *pkt, void *data);
int func_0012CC68(void);
int func_0012CE70(void);
int func_0012CF00(void);
int func_0012CF38(u32 addr, u32 count);
int func_0012D078(u32 value);
int func_0012D168(const char *path, int mode, int arg);
int func_0012D3F8(int fd);
int func_0012D570(int fd, int offset, int whence);

/* gp register helpers: callbacks run with the gp of the library that registered them. */
static u32 read_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

static void write_gp(u32 gp)
{
    __asm__ volatile("move $gp, %0" : : "r"(gp));
}

/* Back from an interrupt-time handler: sync.l + ei. */
static void sync_ei(void)
{
    __asm__ volatile("sync.l");
    __asm__ volatile("ei");
}

/* Data cache write-back and invalidate of the 64-byte line at p (cache 0x18). */
static void dcache_wbin_line(u32 p)
{
    __asm__ volatile("sync.l");
    __asm__ volatile("cache 0x18, 0(%0)" : : "r"(p) : "memory");
    __asm__ volatile("sync.l");
}

/* Busy wait of about one million loop turns. */
static void spin_wait(void)
{
    volatile int i;

    for (i = 0xFFFFF; i != -1; i--) {
    }
}

static int create_sema(int init, const char *name)
{
    SemaParam sp;

    sp.max_count = 1;
    sp.init_count = init;
    sp.option = name;
    return func_00127DE0(&sp);
}

/* 0x0012AFF0, 0x134 bytes. Sends a SIF command to the IOP (sceSifSendCmd core): packet header
 * gets size/dest/cid, an optional data block src -> dest goes first, mode bit 0 = from an
 * interrupt (isceSifSetDma), bit 2 = write the data block back from the cache first. Returns the
 * DMA id (0 = failed, also for a packet size outside 16..0x70). */
u32 func_0012AFF0(u32 cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size)
{
    SifDma dma[2];
    u8 *hdr = (u8 *)pkt;
    int n;

    if ((u32)(pktsize - 0x10) > 0x60)
        return 0;
    n = 0;
    if (size > 0) {
        UW(hdr, 4) = (u32)dest;
        UW(hdr, 0) = hdr[0] | ((u32)size << 8);
        dma[0].src = src;
        dma[0].dest = dest;
        dma[0].size = size;
        dma[0].attr = 0;
        n = 1;
        if (mode & 4)
            func_0012B2F0(src, size);
    } else {
        UW(hdr, 4) = 0;
        UW(hdr, 0) = hdr[0];
    }
    dma[n].src = hdr;
    dma[n].dest = SIFCMD_IOP_BUF;
    dma[n].size = pktsize;
    UW(hdr, 8) = cid;
    hdr[0] = (u8)pktsize;
    dma[n].attr = 0x44;
    func_0012B2F0(hdr, pktsize);
    n++;
    if (mode & 1)
        return func_001281B0(dma, n);
    return func_001281A0(dma, n);
}

/* 0x0012B128, 0x3C bytes. sceSifSendCmd: sends a SIF command from a thread. */
u32 func_0012B128(u32 cid, void *pkt, int pktsize, void *src, void *dest, int size)
{
    return func_0012AFF0(cid, 0, pkt, pktsize, src, dest, size);
}

/* 0x0012B168, 0x3C bytes. isceSifSendCmd: sends a SIF command from an interrupt handler. */
u32 func_0012B168(u32 cid, void *pkt, int pktsize, void *src, void *dest, int size)
{
    return func_0012AFF0(cid, 1, pkt, pktsize, src, dest, size);
}

/* 0x0012B1A8, 0x148 bytes. SIF command DMA interrupt handler: copies the received packet out of
 * the receive buffer (clearing its size byte), re-arms the DMA chain, then calls the handler
 * registered for its command id (bit 31 = system table) with that handler's gp. */
int func_0012B1A8(int channel)
{
    u32 buf[64];
    u32 *src = *(u32 **)SIFCMD;
    u32 *dst = buf;
    int n;
    u32 cid, idx;
    u8 *entry;

    (void)channel;
    if (*(u8 *)src == 0)
        return 0;
    n = (*(u8 *)src + 15) >> 4;
    *(u8 *)src = 0;
    while (n != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        n--;
        src += 4;
        dst += 4;
    }
    func_001281D0();
    cid = buf[2];
    entry = 0;
    if ((int)cid < 0) {
        idx = cid & 0x7FFFFFFF;
        if ((int)idx < W(SIFCMD, 0x10))
            entry = P(SIFCMD, 0x0C) + idx * 12;
    } else {
        idx = cid;
        if ((int)idx < W(SIFCMD, 0x18))
            entry = P(SIFCMD, 0x14) + idx * 12;
    }
    if (entry != 0 && P(entry, 0) != 0) {
        u32 saved = read_gp();

        write_gp(UW(entry, 8));
        ((void (*)(void *, void *))P(entry, 0))(buf, P(entry, 4));
        write_gp(saved);
    }
    sync_ei();
    return 0;
}

/* 0x0012B2F0, 0xAC bytes. Writes back and invalidates the data cache lines of addr..addr+size
 * (SifWriteBackDCache): first size%8 lines one by one, then 8 lines per turn. */
void func_0012B2F0(void *addr, int size)
{
    u32 p, lines, rest;

    if (size <= 0)
        return;
    p = (u32)addr & 0xFFFFFFC0;
    lines = (((((u32)addr + size - 1) & 0xFFFFFFC0) - p) >> 6) + 1;
    rest = lines & 7;
    lines >>= 3;
    while (rest != 0) {
        dcache_wbin_line(p);
        rest--;
        p += 0x40;
    }
    while (lines != 0) {
        lines--;
        dcache_wbin_line(p);
        dcache_wbin_line(p + 0x40);
        dcache_wbin_line(p + 0x80);
        dcache_wbin_line(p + 0xC0);
        dcache_wbin_line(p + 0x100);
        dcache_wbin_line(p + 0x140);
        dcache_wbin_line(p + 0x180);
        dcache_wbin_line(p + 0x1C0);
        p += 0x200;
    }
}

/* 0x0012B3A0, 0x19C bytes. sceSifInitRpc: once only; starts the SIF commands, sets up the RPC
 * packet tables (uncached, 32 x 0x40 each), adds the RPC command handlers (end 0x80000008, bind
 * 0x80000009, call 0x8000000A, other data 0x8000000C) and, if the IOP side is not ready yet
 * (SIF register 0x80000002), sends the init command and waits for it. */
void func_0012B3A0(int mode)
{
    u8 *pkt;

    (void)mode;
    func_00131EA0();
    if (RPC_INITED != 0) {
        func_00131EF0();
        return;
    }
    RPC_INITED = 1;
    func_00131EF0();
    func_0012AC40();
    func_00131EA0();
    W(RPC_DATA, 0x00) = 1;
    P(RPC_DATA, 0x04) = UNCACHED(0x00564580);
    W(RPC_DATA, 0x08) = 0x20;
    W(RPC_DATA, 0x0C) = 0;
    W(RPC_DATA, 0x10) = 0;
    P(RPC_DATA, 0x14) = UNCACHED(0x00564D80);
    W(RPC_DATA, 0x18) = 0x20;
    P(RPC_DATA, 0x1C) = UNCACHED(0x00565580);
    W(RPC_DATA, 0x20) = 0x20;
    W(RPC_DATA, 0x24) = 0;
    func_0012AF28(0x80000008, func_0012B6A0, RPC_DATA);
    func_0012AF28(0x80000009, func_0012BA78, RPC_DATA);
    func_0012AF28(0x8000000A, func_0012BC98, RPC_DATA);
    func_0012AF28(0x8000000C, func_0012B7B0, RPC_DATA);
    func_00131EF0();
    if (func_001281F0(0x80000002) != 0)
        return;
    pkt = (u8 *)0x00564580 + 0x40;
    W(pkt, 0x0C) = 1;
    func_0012B128(0x80000002, pkt, 0x10, 0, 0, 0);
    while (func_0012ABF8(0) == 0) {
    }
    func_001281E0(0x80000002, 1);
}

/* 0x0012B540, 0x24 bytes. sceSifExitRpc: stops the SIF commands, RPC can be started again. */
void func_0012B540(void)
{
    func_0012AEC0();
    RPC_INITED = 0;
}

/* 0x0012B568, 0xA8 bytes. Takes a free RPC packet from the table (interrupts off): marks it in
 * use with its slot, gives it the next packet id (the id wraps past 1; on the wrap the packet
 * keeps id 1 while the counter goes to 2). Returns 0 when all are in use. */
u8 *func_0012B568(u8 *rpc)
{
    int count, i;
    u8 *pkt;

    func_00131EA0();
    count = W(rpc, 8);
    pkt = P(rpc, 4);
    for (i = 0; i < count; i++, pkt += 0x40) {
        int id, next;

        if (W(pkt, 0x10) & 1)
            continue;
        W(pkt, 0x10) = (i << 16) | 5;
        id = W(rpc, 0);
        next = id + 1;
        W(rpc, 0) = next;
        if (next == 1) {
            W(rpc, 0) = id + 2;
            next = 1;
        }
        P(pkt, 0x14) = pkt;
        W(pkt, 0x18) = next;
        func_00131EF0();
        return pkt;
    }
    func_00131EF0();
    return 0;
}

/* 0x0012B610, 0x1C bytes. Gives an RPC packet back (clears its in-use bit and id). */
void func_0012B610(u8 *pkt)
{
    W(pkt, 0x18) = 0;
    W(pkt, 0x10) &= ~1;
}

/* 0x0012B630, 0x30 bytes. Next packet of the reply ring (index modulo the ring size). */
u8 *func_0012B630(u8 *rpc)
{
    int i = W(rpc, 0x24) % W(rpc, 0x18);

    W(rpc, 0x24) = i + 1;
    return P(rpc, 0x14) + i * 0x40;
}

/* 0x0012B660, 0x40 bytes. Reply packet of a client slot, or the next ring packet when the slot
 * is out of range. */
u8 *func_0012B660(u8 *rpc, int slot)
{
    if (slot < 0 || slot >= W(rpc, 0x20))
        return func_0012B630(rpc);
    return P(rpc, 0x1C) + slot * 0x40;
}

/* 0x0012B6A0, 0xCC bytes. RPC end command handler (0x80000008): for a call reply runs the
 * client's end function (with its gp), for a bind reply stores the server and its buffer, then
 * wakes the waiting thread and frees the client's packet. */
void func_0012B6A0(void *pkt, void *data)
{
    u32 cid = UW(pkt, 0x20);
    u8 *client = P(pkt, 0x1C);

    (void)data;
    if (cid == 0x8000000A) {
        if (P(client, 0x1C) != 0) {
            u32 saved = read_gp();

            write_gp(UW(client, 0x18));
            ((void (*)(void *))P(client, 0x1C))(P(client, 0x20));
            write_gp(saved);
            client = P(pkt, 0x1C);
        }
    } else if (cid == 0x80000009) {
        P(client, 0x24) = P(pkt, 0x24);
        P(client, 0x14) = P(pkt, 0x28);
    }
    if (W(client, 8) >= 0)
        func_00127E10(W(client, 8));
    func_0012B610(P(client, 0));
    P(client, 0) = 0;
}

/* 0x0012B770, 0x40 bytes. Alarm retry of an other-data reply:
 * resends the packet with its data block; returns 0x800 (alarm again) while the send fails.
 * The alarm passes its argument in the 4th register. */
u32 func_0012B770(int id, u32 t0, u32 t1, void *arg)
{
    u8 *other = (u8 *)arg;

    (void)id;
    (void)t0;
    (void)t1;
    if (func_0012B168(0x80000008, other, 0x40, P(other, 0x24), P(other, 0x28), W(other, 0x2C)) != 0)
        return 0;
    return 0x800;
}

/* 0x0012B7B0, 0xD0 bytes. RPC other-data command handler (0x8000000C, IOP asks for data): fills
 * a reply packet (slot packet when the request has one) and sends the data block src -> dest
 * with it; on failure retries from an alarm. */
void func_0012B7B0(void *pkt, void *data)
{
    u32 rec = UW(pkt, 0x10);
    u8 *other;

    if (rec & 4)
        other = func_0012B660((u8 *)data, rec >> 16);
    else
        other = func_0012B630((u8 *)data);
    P(other, 0x14) = P(pkt, 0x14);
    P(other, 0x1C) = P(pkt, 0x1C);
    UW(other, 0x20) = 0x8000000C;
    P(other, 0x24) = P(pkt, 0x20);
    P(other, 0x28) = P(pkt, 0x24);
    W(other, 0x2C) = W(pkt, 0x28);
    if (func_0012B168(0x80000008, other, 0x40, P(pkt, 0x20), P(pkt, 0x24), W(pkt, 0x28)) == 0)
        func_00133C60(0x800, func_0012B770, other);
}

/* 0x0012B880, 0x164 bytes. sceSifGetOtherData: asks the IOP to copy size bytes from its src to
 * our dest. Mode bit 0 = do not wait. Returns 0, -1 (no packet), -2 (send failed) or -3 (no
 * semaphore). */
int func_0012B880(u8 *rd, void *src, void *dest, int size, int mode)
{
    u8 *pkt = func_0012B568(RPC_DATA);

    if (pkt == 0)
        return -1;
    P(rd, 0) = pkt;
    W(rd, 4) = W(pkt, 0x18);
    P(pkt, 0x20) = (u8 *)src;
    P(pkt, 0x24) = (u8 *)dest;
    W(pkt, 0x28) = size;
    P(pkt, 0x14) = pkt;
    P(pkt, 0x1C) = rd;
    if (mode & 1) {
        W(rd, 8) = -1;
        if (func_0012B128(0x8000000C, pkt, 0x40, 0, 0, 0) != 0)
            return 0;
        func_0012B610(pkt);
        return -2;
    }
    W(rd, 8) = create_sema(0, "SceSifrpcGod");
    if (W(rd, 8) < 0) {
        func_0012B610(pkt);
        return -3;
    }
    if (func_0012B128(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
        func_0012B610(pkt);
        func_00127DF0(W(rd, 8));
        return -2;
    }
    func_00127E20(W(rd, 8));
    func_00127DF0(W(rd, 8));
    return 0;
}

/* 0x0012B9E8, 0x4C bytes. Finds the registered RPC server with id sid in all server queues. */
u8 *func_0012B9E8(int sid, u8 *rpc)
{
    u8 *queue, *server;

    for (queue = P(rpc, 0x28); queue != 0; queue = P(queue, 0x14)) {
        for (server = P(queue, 8); server != 0; server = P(server, 0x38)) {
            if (W(server, 0) == sid)
                return server;
        }
    }
    return 0;
}

/* 0x0012BA38, 0x40 bytes. Alarm retry of a bind reply: resends the packet; returns 0x800 (alarm
 * again) while the send fails. */
u32 func_0012BA38(int id, u32 t0, u32 t1, void *arg)
{
    (void)id;
    (void)t0;
    (void)t1;
    if (func_0012B168(0x80000008, arg, 0x40, 0, 0, 0) != 0)
        return 0;
    return 0x800;
}

/* 0x0012BA78, 0xCC bytes. RPC bind command handler (0x80000009, IOP binds to an EE server):
 * replies with the server found for the id (and its buffer), or zeros. */
void func_0012BA78(void *pkt, void *data)
{
    u8 *other = func_0012B630((u8 *)data);
    u8 *server;

    P(other, 0x1C) = P(pkt, 0x1C);
    P(other, 0x14) = P(pkt, 0x14);
    UW(other, 0x20) = 0x80000009;
    server = func_0012B9E8(W(pkt, 0x20), (u8 *)data);
    if (server != 0) {
        P(other, 0x24) = server;
        P(other, 0x28) = P(server, 8);
    } else {
        P(other, 0x24) = 0;
        P(other, 0x28) = 0;
    }
    if (func_0012B168(0x80000008, other, 0x40, 0, 0, 0) == 0)
        func_00133C60(0x800, func_0012BA38, other);
}

/* 0x0012BB48, 0x14C bytes. sceSifBindRpc: binds a client to the IOP RPC server rpc_number.
 * Mode bit 0 = do not wait. Returns 0, -1 (no packet), -2 (send failed) or -3 (no semaphore). */
int func_0012BB48(void *client, u32 rpc_number, int mode)
{
    u8 *cl = (u8 *)client;
    u8 *pkt;

    W(cl, 0x10) = 0;
    P(cl, 0x24) = 0;
    pkt = func_0012B568(RPC_DATA);
    if (pkt == 0)
        return -1;
    P(cl, 0) = pkt;
    W(cl, 4) = W(pkt, 0x18);
    UW(pkt, 0x20) = rpc_number;
    P(pkt, 0x14) = pkt;
    P(pkt, 0x1C) = cl;
    if (mode & 1) {
        W(cl, 8) = -1;
        if (func_0012B128(0x80000009, pkt, 0x40, 0, 0, 0) != 0)
            return 0;
        func_0012B610(pkt);
        return -2;
    }
    W(cl, 8) = create_sema(0, "SceSifrpcBind");
    if (W(cl, 8) < 0) {
        func_0012B610(pkt);
        return -3;
    }
    if (func_0012B128(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
        func_0012B610(pkt);
        func_00127DF0(W(cl, 8));
        return -2;
    }
    func_00127E20(W(cl, 8));
    func_00127DF0(W(cl, 8));
    return 0;
}

/* 0x0012BD28, 0x200 bytes. sceSifCallRpc: calls function fno of the bound server, sending ssize
 * bytes of send (to the server buffer) and getting rsize bytes back in recv. Mode bit 0 = do not
 * wait (end(end_arg) runs at the end, with our gp), bit 1 = no cache write-back. Returns 0, -1,
 * -2 or -3 like sceSifBindRpc. */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *end_arg)
{
    u8 *cl = (u8 *)client;
    u8 *pkt = func_0012B568(RPC_DATA);

    if (pkt == 0)
        return -1;
    P(cl, 0x20) = (u8 *)end_arg;
    W(cl, 4) = W(pkt, 0x18);
    P(cl, 0) = pkt;
    P(cl, 0x1C) = (u8 *)end;
    UW(cl, 0x18) = read_gp();
    W(pkt, 0x20) = fno;
    W(pkt, 0x24) = ssize;
    P(pkt, 0x28) = (u8 *)recv;
    W(pkt, 0x2C) = rsize;
    P(pkt, 0x14) = pkt;
    P(pkt, 0x1C) = cl;
    P(pkt, 0x34) = P(cl, 0x24);
    if (!(mode & 2)) {
        if (send == recv) {
            func_0012B2F0(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0)
                func_0012B2F0(send, ssize);
            if (rsize > 0)
                func_0012B2F0(recv, rsize);
        }
    }
    if (mode & 1) {
        W(pkt, 0x30) = end != 0 ? 1 : 0;
        W(cl, 8) = -1;
        if (func_0012B128(0x8000000A, pkt, 0x40, send, P(cl, 0x14), ssize) != 0)
            return 0;
        func_0012B610(pkt);
        return -2;
    }
    W(cl, 8) = create_sema(0, "SceSifrpcCall");
    if (W(cl, 8) < 0) {
        func_0012B610(pkt);
        return -3;
    }
    W(pkt, 0x30) = 1;
    if (func_0012B128(0x8000000A, pkt, 0x40, send, P(cl, 0x14), ssize) == 0) {
        func_00127DF0(W(cl, 8));
        func_0012B610(pkt);
        return -2;
    }
    func_00127E20(W(cl, 8));
    func_00127DF0(W(cl, 8));
    return 0;
}

/* 0x0012BF28, 0x3C bytes. sceSifCheckStatRpc: 1 while the client's request is still running. */
int func_0012BF28(void *client)
{
    u8 *pkt = P(client, 0);

    if (pkt != 0 && W(client, 4) == W(pkt, 0x18) && (W(pkt, 0x10) & 1))
        return 1;
    return 0;
}

/* 0x0012BF68, 0x94 bytes. sceSifSetRpcQueue: clears a server queue for thread_id and appends it
 * to the list of queues. */
void func_0012BF68(u8 *queue, int thread_id)
{
    u8 *q;

    func_00131EA0();
    W(queue, 0x00) = thread_id;
    W(queue, 0x04) = 0;
    P(queue, 0x08) = 0;
    P(queue, 0x0C) = 0;
    P(queue, 0x10) = 0;
    P(queue, 0x14) = 0;
    if (P(RPC_DATA, 0x28) == 0) {
        P(RPC_DATA, 0x28) = queue;
    } else {
        q = P(RPC_DATA, 0x28);
        while (P(q, 0x14) != 0)
            q = P(q, 0x14);
        P(q, 0x14) = queue;
    }
    func_00131EF0();
}

/* 0x0012C0D0, 0x94 bytes. sceSifRemoveRpc: unlinks a server from its queue. Returns the server
 * when it was first, the server before it otherwise, 0 when not found. */
u8 *func_0012C0D0(u8 *server, u8 *queue)
{
    u8 *s;

    func_00131EA0();
    s = P(queue, 8);
    if (s == server) {
        P(queue, 8) = P(s, 0x38);
    } else {
        while (s != 0) {
            if (P(s, 0x38) == server) {
                P(s, 0x38) = P(server, 0x38);
                break;
            }
            s = P(s, 0x38);
        }
    }
    func_00131EF0();
    return s;
}

/* 0x0012C168, 0x90 bytes. sceSifRemoveRpcQueue: unlinks a server queue from the queue list.
 * Returns the queue when it was first, the queue before it otherwise, 0 when not found. */
u8 *func_0012C168(u8 *queue)
{
    u8 *q;

    func_00131EA0();
    q = P(RPC_DATA, 0x28);
    if (q == queue) {
        P(RPC_DATA, 0x28) = P(q, 0x14);
    } else {
        while (q != 0) {
            if (P(q, 0x14) == queue) {
                P(q, 0x14) = P(queue, 0x14);
                break;
            }
            q = P(q, 0x14);
        }
    }
    func_00131EF0();
    return q;
}

/* 0x0012C1F8, 0x58 bytes. sceSifGetNextRequest: takes the next pending request of a queue
 * (marks the queue active), or 0 (queue idle). */
u8 *func_0012C1F8(u8 *queue)
{
    u8 *server;

    func_00131EA0();
    server = P(queue, 0x0C);
    if (server != 0) {
        W(queue, 4) = 1;
        P(queue, 0x0C) = P(server, 0x3C);
    } else {
        W(queue, 4) = 0;
    }
    func_00131EF0();
    return server;
}

/* 0x0012C250, 0x1C4 bytes. sceSifExecRequest: runs the server function on the received data and
 * sends the result back: as an end command with data when the client waits for an end
 * function, otherwise by DMA straight into the client's reply packet (retrying until the DMA
 * is queued). */
void func_0012C250(u8 *server)
{
    SifDma dma[2];
    void *ret;
    int size = 0;
    int n;
    u32 rid;
    u8 *rend;

    ret = ((void *(*)(int, void *, int))P(server, 4))(W(server, 0x24), P(server, 8), W(server, 0x0C));
    if (ret != 0)
        size = W(server, 0x2C);
    if (W(server, 0x0C) > 0)
        func_0012B2F0(P(server, 8), W(server, 0x0C));
    if (size > 0)
        func_0012B2F0(ret, size);
    func_00131EA0();
    rid = UW(server, 0x34);
    if (rid & 4)
        rend = func_0012B660(RPC_DATA, rid >> 16);
    else
        rend = func_0012B630(RPC_DATA);
    func_00131EF0();
    UW(rend, 0x20) = 0x8000000A;
    P(rend, 0x1C) = P(server, 0x1C);
    if (W(server, 0x30) != 0) {
        while (func_0012B128(0x80000008, rend, 0x40, ret, P(server, 0x28), size) == 0) {
        }
        return;
    }
    W(rend, 0x18) = 0;
    W(rend, 0x10) = 0;
    n = 0;
    if (size > 0) {
        dma[0].src = ret;
        dma[0].dest = P(server, 0x28);
        dma[0].size = size;
        dma[0].attr = 0;
        n = 1;
    }
    dma[n].src = rend;
    dma[n].dest = P(server, 0x20);
    dma[n].size = 0x40;
    dma[n].attr = 0;
    n++;
    while (func_001281A0(dma, n) == 0)
        spin_wait();
}

/* 0x0012C418, 0x3C bytes. sceSifRpcLoop: server thread loop, runs every pending request then
 * sleeps until woken. Never returns. */
void func_0012C418(u8 *queue)
{
    u8 *server;

    for (;;) {
        while ((server = func_0012C1F8(queue)) != 0)
            func_0012C250(server);
        func_00127D00();
    }
}

/* 0x0012C458, 0x70 bytes. Creates the stdio semaphores once (file table lock, no-wait queue
 * lock). */
void func_0012C458(void)
{
    if (FIO_IOB_SEMA != -1)
        return;
    FIO_IOB_SEMA = create_sema(1, "SceStdioIobSema");
    FIO_QUE_SEMA = create_sema(1, "SceStdioQueSema");
}

/* 0x0012C4C8, 0x7C bytes. Number of open files in the 32-entry file table. */
int func_0012C4C8(void)
{
    int count = 0;
    u8 *p;

    func_0012C458();
    func_00127E20(FIO_IOB_SEMA);
    for (p = FIO_IOB; p < FIO_IOB_END; p += 0x10) {
        if (W(p, 4) != 0)
            count++;
    }
    func_00127E00(FIO_IOB_SEMA);
    return count;
}

/* 0x0012C548, 0x88 bytes. Takes a free file table entry (flags set to 0x10000000), or 0. */
u8 *func_0012C548(void)
{
    u8 *p;

    func_0012C458();
    func_00127E20(FIO_IOB_SEMA);
    for (p = FIO_IOB; p < FIO_IOB_END; p += 0x10) {
        if (W(p, 4) == 0) {
            W(p, 4) = 0x10000000;
            func_00127E00(FIO_IOB_SEMA);
            return p;
        }
    }
    func_00127E00(FIO_IOB_SEMA);
    return 0;
}

/* 0x0012C5D0, 0xEC bytes. sceSifCallRpc with retries for the file I/O client: while the call
 * fails (and nowait is 0) waits 1, 2, 4 ... 128 ms and tries again, up to 101 times. Returns 1
 * when the call failed, 0 otherwise (never negative, so the callers' "< 0" tests never fire). */
int func_0012C5D0(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *end_arg, int nowait)
{
    int tries = 0;
    int wait = 1;
    int failed;

    for (;;) {
        failed = (u32)func_0012BD28(client, fno, mode, send, ssize, recv, rsize, end, end_arg) >> 31;
        if (failed == 0 || nowait != 0)
            break;
        func_00128E58(wait * 1000);
        if (wait < 127)
            wait <<= 1;
        if (++tries >= 101)
            break;
    }
    return failed;
}

/* 0x0012C6C0, 0x6C bytes. File table entry of a descriptor (0 when fd >= 32). */
u8 *func_0012C6C0(u32 fd)
{
    u8 *p;

    func_0012C458();
    func_00127E20(FIO_IOB_SEMA);
    if (fd >= 0x20) {
        func_00127E00(FIO_IOB_SEMA);
        return 0;
    }
    p = FIO_IOB + fd * 0x10;
    func_00127E00(FIO_IOB_SEMA);
    return p;
}

/* Byte copy for the reply records (the original copies with unaligned word/doubleword moves). */
static void copy_bytes(u8 *dst, const u8 *src, int n)
{
    int i;

    for (i = 0; i < n; i++)
        dst[i] = src[i];
}

/* 0x0012C730, 0x3B4 bytes. File I/O reply command handler (0x80000011): reads the reply record
 * (sema, command, result pointer, result size), copies the result, finishes command-specific
 * data (read: unaligned head/tail bytes to both cached and uncached addresses; dread: the
 * 0x144-byte directory entry; getstat: 0x40 bytes; ioctl2/devctl-like 23/25/26: up to 0x400
 * bytes), then wakes the waiting thread, or for a no-wait request frees its semaphore slot. */
void func_0012C730(void *pkt, void *data)
{
    u8 *rec;
    int idx = 0;
    int sema, cmd, size;
    u8 *result;
    int i, n;
    u8 *dst;

    (void)data;
    if (FIO_SERVER_V2 != 0)
        idx = W(pkt, 0x0C);
    FIO_REPLY_INDEX = idx;
    rec = UNCACHED(FIO_REPLY + idx * 0x440);
    sema = W(rec, 0);
    cmd = W(rec, 4);
    result = P(rec, 8);
    size = W(rec, 0x0C);
    if (sema >= 0)
        func_0011EB80(result, rec + 0x10, size);
    switch (cmd) {
    case 2: /* read */
        dst = P(rec, 0x1C);
        for (i = 0; i < W(rec, 0x14); i++) {
            u8 b = rec[0x24 + i];

            UNCACHED(dst)[i] = b;
            dst[i] = b;
        }
        dst = P(rec, 0x20);
        for (i = 0; i < W(rec, 0x18); i++) {
            u8 b = rec[0x64 + i];

            UNCACHED(dst)[i] = b;
            dst[i] = b;
        }
        break;
    case 11: /* dread */
        if (*(int *)result > 0)
            copy_bytes(P(rec, 0x14), rec + 0x18, 0x144);
        break;
    case 12: /* getstat */
        copy_bytes(P(rec, 0x14), rec + 0x18, 0x40);
        break;
    case 23:
    case 25:
    case 26:
        n = W(rec, 0x18);
        if ((u32)n > 0x400)
            n = 0x400;
        func_0011EB80(P(rec, 0x14), rec + 0x1C, n);
        break;
    default:
        break;
    }
    if (sema >= 0) {
        func_00127E10(sema);
        return;
    }
    sema = -sema;
    if (FIO_ASYNC_SEMAS[0] == sema) {
        FIO_ASYNC_SEMAS[0] = -1;
        return;
    }
    for (i = 1; i < 0x20; i++) {
        if (FIO_ASYNC_SEMAS[i] == sema) {
            FIO_ASYNC_SEMAS[i] = -1;
            return;
        }
    }
}

/* 0x0012CAE8, 0x54 bytes. Creates the file I/O lock semaphore once. */
void func_0012CAE8(void)
{
    if (FIO_SEMA != -1)
        return;
    FIO_SEMA = create_sema(1, "SceStdioFioSema");
}

/* 0x0012CB40, 0x2C bytes, matching. Takes the file I/O lock (op = command number, unused). Returns 0. */
int func_0012CB40(int op)
{
    (void)op;
    func_0012CAE8();
    func_00127E20(FIO_SEMA);
    return 0;
}

#pragma push
#pragma tailcall on
/* 0x0012CB70, 0xC bytes, matching. Releases the file I/O lock. */
void func_0012CB70(void)
{
    func_00127E00(FIO_SEMA);
}
#pragma pop

/* 0x0012CC20, 0x44 bytes. File I/O callback command handler (0x80000013): calls the registered
 * callback with its argument and gp. */
void func_0012CC20(void *pkt, void *data)
{
    (void)pkt;
    if (P(data, 0) != 0) {
        u32 saved = read_gp();

        write_gp(FIO_CALLBACK_GP);
        ((void (*)(void *))P(data, 0))(P(data, 4));
        write_gp(saved);
    }
    sync_ei();
}

/* 0x0012CC68, 0x208 bytes. Starts the file I/O client: RPC start-up, command handlers, binds to
 * the IOP fileio server 0x80000001 (waiting until it exists), clears the file table, sends the
 * reply buffer addresses (function 0xFF) and keeps the server version. Returns 0, -22 (bind
 * failed) or 0xFFFEFFFF (call failed, never happens). */
int func_0012CC68(void)
{
    int was_on;
    u8 *p;

    func_0012B3A0(0);
    P(FIO_CALLBACK, 0) = 0;
    P(FIO_CALLBACK, 4) = 0;
    was_on = func_00131EA0();
    func_0012AF28(0x80000011, func_0012C730, FIO_CMD_DATA);
    func_0012AF28(0x80000013, func_0012CC20, FIO_CALLBACK);
    if (was_on != 0)
        func_00131EF0();
    for (;;) {
        if (func_0012BB48(FIO_CLIENT, 0x80000001, 0) < 0)
            return -22;
        if (P(FIO_CLIENT, 0x24) != 0)
            break;
        spin_wait();
    }
    func_0012C458();
    func_00127E20(FIO_IOB_SEMA);
    for (p = FIO_IOB; p < FIO_IOB_END; p += 0x10)
        W(p, 4) = 0;
    func_00127E00(FIO_IOB_SEMA);
    FIO_SEND_INIT[0] = (u32)FIO_REPLY;
    FIO_SEND_INIT[1] = (u32)(FIO_REPLY + 0x440);
    if (func_0012C5D0(FIO_CLIENT, 0xFF, 0, FIO_SEND_INIT, 8, FIO_RECV, 8, 0, 0, 0) < 0)
        return (int)0xFFFEFFFF;
    copy_bytes(FIO_SERVER_VER, UNCACHED(FIO_RECV), 4);
    FIO_INITED = 1;
    FIO_SERVER_V2 = W(UNCACHED(FIO_RECV), 4) == 2;
    return 0;
}

/* 0x0012CE70, 0x8C bytes. 1 when the fileio server version matches neither "3000" nor the
 * alternative version string (and those two differ), 0 otherwise. */
int func_0012CE70(void)
{
    int bad = 0;

    if (func_0011EAE8(FIO_SERVER_VER, FIO_LIB_VER, 4) != 0 &&
        func_0011EAE8(FIO_SERVER_VER, FIO_VER_ALT, 4) != 0)
        bad = func_0011EAE8(FIO_LIB_VER, FIO_VER_ALT, 4) != 0;
    return bad;
}

/* 0x0012CF00, 0x34 bytes. Resets the file I/O client (not started, version cleared). Returns 0. */
int func_0012CF00(void)
{
    FIO_INITED = 0;
    func_0011ED38(FIO_SERVER_VER, 0, 4);
    return 0;
}

/* 0x0012CF38, 0x140 bytes. Fileio server function 0xFE with an IOP address (16 KB aligned,
 * below 1 MB) and a count 1..32 (IOP buffer set-up?), only when no file is open. Returns the
 * server's answer, -16 (files open), -22 (bad arguments), -11 or 0xFFFEFFFC (bad version). */
int func_0012CF38(u32 addr, u32 count)
{
    int r;

    func_0012CB40(0xFE);
    if (FIO_INITED == 0)
        func_0012CC68();
    if (func_0012CE70() != 0) {
        func_0012CB70();
        return (int)0xFFFEFFFC;
    }
    if (func_0012C4C8() != 0) {
        func_0012CB70();
        return -16;
    }
    if ((addr & 0x3FFF) != 0 || addr == 0 || addr > 0xFFFFF || count == 0 || count > 0x20) {
        func_0012CB70();
        return -22;
    }
    UW(FIO_SEND, 0) = addr;
    UW(FIO_SEND, 4) = count;
    if (func_0012C5D0(FIO_CLIENT, 0xFE, 0, FIO_SEND, 8, FIO_RECV, 4, 0, 0, 0) < 0) {
        func_0012CB70();
        return -11;
    }
    r = W(UNCACHED(FIO_RECV), 0);
    func_0012CB70();
    return r;
}

/* 0x0012D078, 0xF0 bytes. Fileio server function 0xFD with one value, only when no file is
 * open. Returns the server's answer, -16, -11 or 0xFFFEFFFC (bad version). */
int func_0012D078(u32 value)
{
    int r;

    func_0012CB40(0xFD);
    if (FIO_INITED == 0)
        func_0012CC68();
    if (func_0012CE70() != 0) {
        func_0012CB70();
        return (int)0xFFFEFFFC;
    }
    if (func_0012C4C8() != 0) {
        func_0012CB70();
        return -16;
    }
    UW(FIO_SEND, 0) = value;
    if (func_0012C5D0(FIO_CLIENT, 0xFD, 0, FIO_SEND, 8, FIO_RECV, 4, 0, 0, 0) < 0) {
        func_0012CB70();
        return -11;
    }
    r = W(UNCACHED(FIO_RECV), 0);
    func_0012CB70();
    return r;
}

/* 0x0012D168, 0x290 bytes. sceOpen: takes a file table entry, sends path (up to 1023
 * characters), mode (bit 31 cleared) and the next argument (the original is variadic: a2 is
 * read as the 3rd argument) to the fileio server (function 0) and waits for the reply. Returns
 * the file table index, the IOP error, -19 (table full), -11 or 0xFFFEFFFC (bad version). */
int func_0012D168(const char *path, int mode, int arg)
{
    u8 *iob;
    int i, index, sema, result;

    func_0012CB40(0);
    if (FIO_INITED == 0)
        func_0012CC68();
    if (func_0012CE70() != 0) {
        func_0012CB70();
        return (int)0xFFFEFFFC;
    }
    iob = func_0012C548();
    if (iob == 0) {
        func_0012CB70();
        return -19;
    }
    for (i = 0; i < 0x400; i++) {
        FIO_SEND[0x14 + i] = path[i];
        if (path[i] == 0)
            break;
    }
    if (i == 0x400)
        FIO_SEND[0x14 + 0x3FF] = 0;
    index = (iob - FIO_IOB) >> 4;
    W(FIO_SEND, 0x0C) = mode & 0x7FFFFFFF;
    W(FIO_SEND, 0x10) = arg;
    W(FIO_SEND, 0x414) = index;
    sema = create_sema(0, "SceStdioOpenSema");
    P(FIO_SEND, 4) = (u8 *)&result;
    W(FIO_SEND, 0) = sema;
    W(FIO_SEND, 8) = 4;
    if (func_0012C5D0(FIO_CLIENT, 0, 0, FIO_SEND, 0x418, FIO_RECV, 4, 0, 0, 0) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return -11;
    }
    i = W(UNCACHED(FIO_RECV), 0);
    func_0012CB70();
    if (i == 0) {
        func_00127DF0(sema);
        return -11;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    if (result < 0) {
        func_00127E20(FIO_IOB_SEMA);
        W(iob, 4) = 0;
        func_00127E00(FIO_IOB_SEMA);
        return result;
    }
    func_00127E20(FIO_IOB_SEMA);
    W(iob, 4) |= mode;
    W(iob, 0) = result;
    func_00127E00(FIO_IOB_SEMA);
    return index;
}

/* 0x0012D3F8, 0x178 bytes. sceClose: sends the IOP descriptor of a file table entry to the
 * fileio server (function 1), frees the entry and waits for the reply. Returns 0, the IOP
 * error, -9 (bad descriptor) or -11. */
int func_0012D3F8(int fd)
{
    u8 *iob = func_0012C6C0(fd);
    int sema, ok, result;

    func_0012CB40(1);
    if (FIO_INITED == 0 || iob == 0 || W(iob, 4) == 0) {
        func_0012CB70();
        return -9;
    }
    W(FIO_SEND, 0x0C) = W(iob, 0);
    W(FIO_SEND, 0x10) = (iob - FIO_IOB) >> 4;
    sema = create_sema(0, "SceStdioCloseSema");
    W(FIO_SEND, 0) = sema;
    P(FIO_SEND, 4) = (u8 *)&result;
    W(FIO_SEND, 8) = 4;
    if (func_0012C5D0(FIO_CLIENT, 1, 0, FIO_SEND, 0x14, FIO_RECV, 4, 0, 0, 0) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return -11;
    }
    W(iob, 4) = 0;
    ok = W(UNCACHED(FIO_RECV), 0);
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return -11;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result > -1 ? 0 : result;
}

/* 0x0012D570, 0x23C bytes. sceLseek: sends descriptor, offset and whence to the fileio server
 * (function 4) and waits for the new position. For a file opened no-wait (mode bit 0x8000) the
 * request's semaphore is parked in a free slot of the no-wait table (sent negated) and 0 is
 * returned at once. Returns the position, the IOP error, -9 or -11. */
int func_0012D570(int fd, int offset, int whence)
{
    u8 *iob = func_0012C6C0(fd);
    int flags, nowait, sema, ok, result;
    int i;

    func_0012CB40(4);
    if (FIO_INITED == 0 || iob == 0 || (flags = W(iob, 4)) == 0) {
        func_0012CB70();
        return -9;
    }
    W(FIO_SEND, 0x0C) = W(iob, 0);
    W(FIO_SEND, 0x10) = offset;
    W(FIO_SEND, 0x14) = whence;
    W(FIO_SEND, 0x18) = (iob - FIO_IOB) >> 4;
    nowait = flags & 0x8000;
    sema = create_sema(0, "SceStdioLseekSema");
    W(FIO_SEND, 8) = 4;
    P(FIO_SEND, 4) = (u8 *)&result;
    W(FIO_SEND, 0) = sema;
    if (nowait != 0) {
        func_00127E20(FIO_QUE_SEMA);
        if (FIO_ASYNC_SEMAS[0] == -1) {
            FIO_ASYNC_SEMAS[0] = W(FIO_SEND, 0);
            W(FIO_SEND, 0) = -W(FIO_SEND, 0);
        } else {
            for (i = 1; i < 0x20; i++) {
                if (FIO_ASYNC_SEMAS[i] == -1) {
                    FIO_ASYNC_SEMAS[i] = W(FIO_SEND, 0);
                    W(FIO_SEND, 0) = -W(FIO_SEND, 0);
                    break;
                }
            }
        }
        func_00127E00(FIO_QUE_SEMA);
    }
    if (func_0012C5D0(FIO_CLIENT, 4, 0, FIO_SEND, 0x1C, FIO_RECV, 4, 0, 0, nowait) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return -11;
    }
    ok = W(UNCACHED(FIO_RECV), 0);
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return -11;
    }
    if (nowait != 0) {
        func_00127DF0(sema);
        return 0;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result;
}

#endif /* SW2E_PC */
