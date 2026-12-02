/*
 * lib_mpeg_demux.c - libmpeg: PES packet header parser, PSS demultiplexer and stream callbacks,
 * IPU stop / error reporting helpers; libmc: sceMcInit.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * libmpeg objects: the sceMpeg object keeps its private part at +0x40 ("sys" below): stream
 * callback table at sys +0x60 (64 entries of 0x20 bytes), entry count at sys +0x64, the sceMpeg
 * object itself again at sys +0x868. Field names are hypotheses.
 */

#define SW2E_FILE_LIB_MPEG_DEMUX_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* ---- hardware registers ---- */
#define IPU_CTRL   (*(volatile u32 *)0x10002010)
#define D3_CHCR    (*(volatile u32 *)0x1000B000)    /* from IPU */
#define D3_QWC     (*(volatile u32 *)0x1000B020)
#define D4_CHCR    (*(volatile u32 *)0x1000B400)    /* to IPU */
#define D4_QWC     (*(volatile u32 *)0x1000B420)
#define D_ENABLER  (*(volatile u32 *)0x1000F520)
#define D_ENABLEW  (*(volatile u32 *)0x1000F590)

/* A bit reader over a ring buffer (built on the stack by the demultiplexer). */
typedef struct {
    u64 bits;           /* 0x00 next bits, MSB first */
    u64 pos;            /* 0x08 bits consumed since the start of the data */
    u8 *base;           /* 0x10 start of the data */
    u8 *ptr;            /* 0x14 next byte to load */
    int count;          /* 0x18 valid bits in `bits` */
    u8 *start;          /* 0x1C ring start */
    u8 *end;            /* 0x20 ring end */
    int size;           /* 0x24 ring size */
} BitStream;

/* What the PES header parser reports. */
typedef struct {
    u64 id;             /* 0x00 stream_id << 32 | sub-stream id (private streams) */
    int length;         /* 0x08 PES_packet_length */
    int scrambling;     /* 0x0C PES_scrambling_control */
    u64 pts;            /* 0x10 -1 if none */
    u64 dts;            /* 0x18 -1 if none */
    int data_pos;       /* 0x20 bit position of the payload */
    int data_len;       /* 0x24 payload bytes */
    int start_pos;      /* 0x28 bit position of the packet start code */
} PesInfo;

/* One stream callback (sys +0x60). */
typedef struct {
    u64 id;             /* 0x00 stream id to match */
    u64 mask;           /* 0x08 mask applied to the packet's id before comparing */
    u32 func;           /* 0x10 callback */
    u32 data;           /* 0x14 its user data */
    u32 gp;             /* 0x18 gp to run it with */
    u32 pad;
} StrCallback;

/* sceMpegCbDataStr: what a stream callback receives. */
typedef struct {
    int type;           /* 0x00 6 = stream data */
    u8 *header;         /* 0x04 packet start */
    u8 *data;           /* 0x08 payload */
    u32 len;            /* 0x0C payload bytes */
    u64 pts;            /* 0x10 */
    u64 dts;            /* 0x18 */
} CbDataStr;

/* sceMpegCbData for errors and plain notifications. */
typedef struct {
    int type;           /* 0 = error message, 2/3 = IPU stop / reset notifications? */
    const char *msg;
} CbDataMsg;

typedef int (*StrCallbackFn)(u8 *mp, CbDataStr *cb, void *data);

#define SYS_CB(sys)    (*(StrCallback **)((sys) + 0x60))
#define SYS_NCB(sys)   (*(int *)((sys) + 0x64))
#define SYS_MPEG(sys)  (*(u8 **)((sys) + 0x868))

/* Stream kinds for sceMpegAddStrCallback: id and mask (0x004052C0, 10 x 16 bytes). */
#define STR_KIND_ID(k)    (((const u64 *)0x004052C0)[(k) * 2])
#define STR_KIND_MASK(k)  (((const u64 *)0x004052C0)[(k) * 2 + 1])

/* Bits to skip for the ES_rate / DSM_trick_mode / additional_copy_info / PES_CRC flags
 * (copy of the table at 0x004247D0). */
static const u8 s_flag_bits[16] = {
    0, 16, 8, 24, 8, 24, 16, 32, 24, 40, 32, 48, 32, 48, 40, 56
};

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
int SignalSema(int sema);

/* Other Sony library functions this code calls. */
void func_0013E710(BitStream *bs, u8 *pack);                /* libmpeg: pack header parser */
int func_0013CB60(u8 *mp, void *cb);                        /* libmpeg: calls the user callback */
int func_0012AA10(char *buf, int size, const char *fmt, ...);   /* snprintf */
int func_0012AAC8(const char *fmt, ...);                    /* scePrintf */
void func_0012B3A0(int mode);                               /* sceSifInitRpc */
int func_0012BB48(void *client, u32 rpc_id, int mode);      /* sceSifBindRpc */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
int func_00131EA0(void);                                    /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                                   /* EI */
int func_00141D98(int a, int *b, int *c);                   /* libmc: sceMcSync-like wait? */

/* our own functions, in address order */
int func_0013EDB8(u8 *sys, BitStream *bs, PesInfo *pes);
u32 func_00140B60(u8 *mp, u8 *data, int size, u8 *ring, int ring_size);
u32 func_00140F40(u8 *mp, u8 *data, int size);
u32 func_00140F60(u8 *mp, int kind, int ch, void *cb, void *data);
int func_00141138(const char *msg);
void func_00141148(void);
void func_001411E8(u8 *sys);
void func_001412B0(u8 *sys, const char *msg);
void func_00141308(u8 *sys, const char *fmt, int arg);
int func_00141348(void);

/* ---- bit reader (inlined everywhere in the original) ---- */

/* Loads bytes until more than 56 bits are held; wraps at the ring end. */
static void bs_refill(BitStream *b)
{
    while (b->count < 0x39) {
        b->bits |= (u64)*b->ptr << (0x38 - b->count);
        b->ptr++;
        if (b->ptr >= b->end)
            b->ptr = b->start;
        b->count += 8;
    }
}

/* Takes the next n bits (1..48). */
static u64 bs_get(BitStream *b, int n)
{
    u64 v = b->bits >> (64 - n);

    b->bits <<= n;
    b->count -= n;
    bs_refill(b);
    b->pos += n;
    return v;
}

/* Skips n bits (1..56). */
static void bs_skip(BitStream *b, int n)
{
    b->bits <<= n;
    b->count -= n;
    bs_refill(b);
    b->pos += n;
}

/* Jumps n bytes forward: restarts the reader at the new byte position. */
static void bs_skip_bytes(BitStream *b, int n)
{
    b->pos += (s64)(n << 3);
    b->bits = 0;
    b->count = 0;
    b->ptr = b->base + (int)(b->pos >> 3);
    if (b->ptr >= b->end)
        b->ptr -= b->size;
    bs_refill(b);
}

/* Reads a 33-bit time stamp ('001x' prefix, 3 + 15 + 15 bits with markers). */
static u64 bs_get_timestamp(BitStream *b)
{
    u64 hi, mid, lo;

    bs_skip(b, 4);
    hi = bs_get(b, 3);
    bs_skip(b, 1);
    mid = bs_get(b, 15);
    bs_skip(b, 1);
    lo = bs_get(b, 15);
    bs_skip(b, 1);
    return (hi << 30) | (mid << 15) | lo;
}

/* 0x0013EDB8, 0x1DA8 bytes. libmpeg PES packet header parser: reads the start code, stream id
 * and length, then for audio/video/private stream 1 the MPEG-2 optional header (scrambling,
 * PTS/DTS, ESCR, rate/trick/copy/CRC fields, extension), skips the stuffing and leaves the
 * reader after the packet. Private stream 1 and 2 also get their 32-bit sub-stream id. Returns
 * 1, or 0 when pack_header_field_flag is set (not allowed in PSS). */
int func_0013EDB8(u8 *sys, BitStream *bs, PesInfo *pes)
{
    u64 code, id;
    u64 flags_pos, hdr_end;
    int pts_dts, escr, rate_flags, ext, hdr_len, consumed, left;

    pes->start_pos = (int)bs->pos;
    bs_skip(bs, 24);                            /* 0x000001 */
    pes->id = bs_get(bs, 8) << 32;
    pes->length = (int)bs_get(bs, 16);
    pes->pts = (u64)-1;
    pes->dts = (u64)-1;
    id = pes->id;

    if (id != 0xBC00000000ULL && id != 0xBE00000000ULL && id != 0xBF00000000ULL
        && id != 0xF000000000ULL && id != 0xF100000000ULL && id != 0xFF00000000ULL
        && id != 0xF200000000ULL && id != 0xF800000000ULL) {
        /* MPEG-2 PES header */
        flags_pos = bs->pos;
        bs_skip(bs, 2);                         /* '10' */
        pes->scrambling = (int)bs_get(bs, 2);
        bs_skip(bs, 4);                         /* priority, alignment, copyright, original */
        pts_dts = (int)bs_get(bs, 2);
        escr = (int)bs_get(bs, 1);
        rate_flags = (int)bs_get(bs, 4);        /* ES_rate, DSM_trick_mode, copy_info, CRC */
        ext = (int)bs_get(bs, 1);
        hdr_len = (int)bs_get(bs, 8);
        hdr_end = flags_pos + 0x18;

        if (pts_dts & 2)
            pes->pts = bs_get_timestamp(bs);
        if (pts_dts == 3)
            pes->dts = bs_get_timestamp(bs);
        if (escr)
            bs_skip(bs, 48);
        if (rate_flags != 0)
            bs_skip(bs, s_flag_bits[rate_flags]);
        if (ext) {
            int priv, pack, seq, pstd, ext2;

            priv = (int)bs_get(bs, 1);
            pack = (int)bs_get(bs, 1);
            seq = (int)bs_get(bs, 1);
            pstd = (int)bs_get(bs, 1);
            bs_skip(bs, 3);
            ext2 = (int)bs_get(bs, 1);
            if (priv) {                         /* PES_private_data: 128 bits */
                bs_skip(bs, 48);
                bs_skip(bs, 48);
                bs_skip(bs, 32);
            }
            if (pack) {
                func_001412B0(sys, "pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }
            if (seq)
                bs_skip(bs, 16);
            if (pstd)
                bs_skip(bs, 16);
            if (ext2) {
                u32 k, n;

                bs_skip(bs, 1);
                n = (u32)bs_get(bs, 7);
                for (k = 0; k < n; k++)
                    bs_skip(bs, 8);
            }
        }

        /* stuffing bytes up to the end of the header */
        consumed = (int)((bs->pos - hdr_end) >> 3);
        if (hdr_len - consumed != 0)
            bs_skip_bytes(bs, hdr_len - consumed);

        left = pes->length - hdr_len - 3;
        pes->data_len = left;
        pes->data_pos = (int)bs->pos;
        if (pes->id == 0xBD00000000ULL) {       /* private stream 1: sub-stream id */
            pes->id |= bs_get(bs, 32) & 0xFFFFFFFFULL;
            left = pes->length - hdr_len - 7;
        }
        if (left == 0)
            return 1;
        bs_skip_bytes(bs, left);
        return 1;
    }

    if (id != 0xBC00000000ULL && id != 0xBF00000000ULL && id != 0xF000000000ULL
        && id != 0xF100000000ULL && id != 0xFF00000000ULL && id != 0xF200000000ULL
        && id != 0xF800000000ULL) {
        /* padding stream (0xBE) */
        if (id != 0xBE00000000ULL)
            return 1;
        if (pes->length == 0)
            return 1;
        bs_skip_bytes(bs, pes->length);
        return 1;
    }

    /* streams without the optional header */
    left = pes->length;
    if (id == 0xBF00000000ULL) {                /* private stream 2: sub-stream id */
        code = bs_get(bs, 32);
        left -= 4;
        pes->id |= code & 0xFFFFFFFFULL;
    }
    if (left == 0)
        return 1;
    bs_skip_bytes(bs, left);
    return 1;
}

/* Calls a stream callback. The original loads the callback's saved gp (StrCallback.gp) for the
 * call and restores its own after; this executable has one gp, so a plain call does the same. */
static int call_str_callback(u32 func, u8 *mp, CbDataStr *cb, u32 data)
{
    return ((StrCallbackFn)func)(mp, cb, (void *)data);
}

/* Fills the callback data of one PES packet. */
static void fill_cb_data(CbDataStr *cb, BitStream *b, PesInfo *pes)
{
    u8 *p;

    cb->type = 6;
    p = b->base + (pes->start_pos >> 3);
    if (p >= b->end)
        p -= b->size;
    cb->header = p;
    p = b->base + (pes->data_pos >> 3);
    if (p >= b->end)
        p -= b->size;
    cb->data = p;
    cb->len = pes->data_len;
    cb->pts = pes->pts;
    cb->dts = pes->dts;
}

/* 0x00140B60, 0x3E0 bytes. sceMpegDemuxPssRing?: demultiplexes `size` bytes of PSS data at
 * `data` (inside a ring buffer of `ring_size` bytes at `ring`): parses pack headers and PES
 * packets and hands each packet to the matching stream callback (or the private stream 1
 * default 0xBDFF000000 one). Stops at the end code, at the end of the data or when a callback
 * returns 0. Returns the bytes used (up to the end of the last packet handed over). */
u32 func_00140B60(u8 *mp, u8 *data, int size, u8 *ring, int ring_size)
{
    BitStream bs;
    u8 pack[0x18];
    PesInfo pes;
    CbDataStr cb;
    u8 *sys;
    StrCallback *cbs;
    u32 dflt_func, dflt_data, used;
    int size_bits, ok, n, i;
    u32 code;

    sys = *(u8 **)(mp + 0x40);
    cbs = SYS_CB(sys);
    size_bits = size << 3;
    ok = 1;
    dflt_func = 0;
    dflt_data = 0;
    used = 0;

    bs.bits = 0;
    bs.base = data;
    bs.ptr = data;
    bs.count = 0;
    bs.start = ring;
    bs.end = ring + ring_size;
    bs.size = ring_size;
    bs_refill(&bs);
    bs.pos = 0;

    /* default private stream 1 callback */
    n = SYS_NCB(sys);
    i = 0;
    if (n > 0) {
        do {
            if (cbs[i].id == 0xBDFF000000ULL) {
                dflt_func = cbs[i].func;
                dflt_data = cbs[i].data;
            }
            i++;
        } while (dflt_func == 0 && i < n);
    }

    code = (u32)(bs.bits >> 32);
    if (code != 0x1BA)
        goto packets;
    for (;;) {
        func_0013E710(&bs, pack);               /* pack header */
packets:
        while ((bs.bits >> 40) == 1 && (code = (u32)(bs.bits >> 32)) != 0x1BA && code != 0x1B9) {
            if ((int)bs.pos >= size_bits || ok == 0)
                break;
            func_0013EDB8(sys, &bs, &pes);
            if (size_bits < (int)bs.pos)
                break;
            n = SYS_NCB(sys);
            for (i = 0; i < n; i++) {
                if (cbs[i].id == (pes.id & cbs[i].mask)) {
                    fill_cb_data(&cb, &bs, &pes);
                    ok = call_str_callback(cbs[i].func, mp, &cb, cbs[i].data);
                    n = SYS_NCB(sys);
                    break;
                }
            }
            if (i == n && dflt_func != 0) {
                fill_cb_data(&cb, &bs, &pes);
                ok = call_str_callback(dflt_func, mp, &cb, dflt_data);
            }
            if (ok != 0)
                used = (u32)(int)(bs.pos >> 3);
        }
        if (size_bits < (int)bs.pos || (u32)(bs.bits >> 32) != 0x1BA)
            return used;
    }
}

/* 0x00140F40, 0x20 bytes, matching. sceMpegDemuxPss?: demultiplexes linear data (no ring: start 0,
 * size -1). */
u32 func_00140F40(u8 *mp, u8 *data, int size)
{
    return func_00140B60(mp, data, size, (u8 *)0, -1);
}

/* Reads the gp register (saved with each callback). */
static u32 get_gp(void)
{
    u32 g;

    __asm__ volatile("move %0, $gp" : "=r"(g));
    return g;
}

/* 0x00140F60, 0x130 bytes. sceMpegAddStrCallback?: registers a stream callback for stream kind
 * `kind` (0-9, table 0x004052C0) and channel `ch`; replaces the entry with the same id (the
 * count is raised in both cases, as in the original). Returns the callback the id had, or 0. */
u32 func_00140F60(u8 *mp, int kind, int ch, void *cb, void *data)
{
    u8 *sys;
    StrCallback *cbs;
    u64 id, mask;
    u32 old;
    int n, i, shift;

    sys = *(u8 **)(mp + 0x40);
    cbs = SYS_CB(sys);
    old = 0;
    id = 0;
    if ((u32)kind < 10) {
        mask = STR_KIND_MASK(kind);
        shift = -1;
        if (mask == 0xFFFF000000ULL)
            shift = 0x18;
        else if (mask == 0xFF00000000ULL)
            shift = 0x20;
        else if (mask == 0xFFFFFFFFFFULL)
            shift = 0;
        if (shift >= 0)
            id = STR_KIND_ID(kind) | ((u64)(s64)ch << shift);
    }

    n = SYS_NCB(sys);
    for (i = 0; i < n; i++) {
        if (id == cbs[i].id) {
            old = cbs[i].func;
            break;
        }
    }
    if (i < 0x40) {
        cbs[i].id = id;
        cbs[i].func = (u32)cb;
        cbs[i].data = (u32)data;
        cbs[i].mask = STR_KIND_MASK(kind);
        cbs[i].gp = get_gp();
        SYS_NCB(sys) = SYS_NCB(sys) + 1;
    }
    return old;
}

#pragma push
#pragma tailcall on
/* 0x00141138, 0x10 bytes, matching. Prints a libmpeg error message ("[MPEG ERROR]%s\n"). */
int func_00141138(const char *msg)
{
    return func_0012AAC8("[MPEG ERROR]%s\n", msg);
}
#pragma pop

/* 0x00141148, 0x0A0 bytes. Stops both IPU DMA channels (3 from IPU, 4 to IPU) with the DMA
 * suspended and interrupts off, clears their counts and resets the IPU. */
void func_00141148(void)
{
    int was_on;

    was_on = func_00131EA0();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = 0;
    D4_CHCR = 0;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (was_on)
        func_00131EF0();
    D3_QWC = 0;
    D4_QWC = 0;
    IPU_CTRL = 0x40000000;
}

/* 0x001411E8, 0x0C8 bytes. Handles an IPU decode error: reports "Error code detected(BDEC)",
 * notifies the user (callback type 2), resets the IPU, notifies again (type 3) and stops the
 * DMA channel from the IPU. */
void func_001411E8(u8 *sys)
{
    CbDataMsg cb;
    int was_on;

    func_001412B0(sys, "Error code detected(BDEC)");
    cb.type = 2;
    func_0013CB60(SYS_MPEG(sys), &cb);
    IPU_CTRL = 0x40000000;
    cb.type = 3;
    func_0013CB60(SYS_MPEG(sys), &cb);
    was_on = func_00131EA0();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = 0;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (was_on)
        func_00131EF0();
    D3_QWC = 0;
}

/* 0x001412B0, 0x054 bytes. Reports a libmpeg error: through the user's callback (type 0) when
 * the decoder has one, else printed. */
void func_001412B0(u8 *sys, const char *msg)
{
    u8 *mp;
    CbDataMsg cb;

    mp = SYS_MPEG(sys);
    if (mp == 0 || sys == 0 || *(int *)(sys + 0x0C) == 0) {
        func_00141138(msg);
    } else {
        cb.msg = msg;
        cb.type = 0;
        func_0013CB60(mp, &cb);
    }
}

/* 0x00141308, 0x040 bytes. Formats a libmpeg error message (one argument, 256 bytes at most)
 * and reports it. */
void func_00141308(u8 *sys, const char *fmt, int arg)
{
    char text[256];

    func_0012AA10(text, 0x100, fmt, arg);
    func_001412B0(sys, text);
}

/* libmc globals */
#define MC_SEMA_REGS   (*(int *)0x00405374)     /* -1 until created */
#define MC_SEMA_TIMER  (*(int *)0x00405378)
#define MC_CLIENT      ((u8 *)0x0056B500)       /* sceSifClientData; +0x24 = server */
#define MC_SERVER      (*(u32 *)(MC_CLIENT + 0x24))
#define MC_SEND        ((void *)0x0056B580)
#define MC_RECV        ((int *)0x0056CAC0)      /* [0] result, [1] mcserv version, [2] mcman version */

/* 0x00141348, 0x228 bytes. sceMcInit: creates the libmc semaphores, binds the mcserv RPC
 * server (0x80000400, 512 tries), calls its init function (0xFE) and checks the IOP module
 * versions. Returns the server's answer, -101 (semaphore), -91 (RPC), -120 / -121 (mcserv /
 * mcman too old). */
int func_00141348(void)
{
    SemaParam sp;
    int tries, r, k;

    tries = 0;
    if (MC_SEMA_REGS < 0) {
        sp.init_count = 1;
        sp.option = (u32)"sceMc_sema_regs";
        sp.max_count = 1;
        MC_SEMA_REGS = CreateSema(&sp);
        if (MC_SEMA_REGS == -1)
            return -0x65;
        sp.max_count = 1;
        sp.init_count = 0;
        sp.option = (u32)"sceMc_sema_timer";
        r = CreateSema(&sp);
        MC_SEMA_TIMER = r;
        if (r == -1) {
            DeleteSema(MC_SEMA_REGS);
            MC_SEMA_REGS = r;
            return -0x65;
        }
    }
    func_00141D98(0, 0, 0);
    WaitSema(MC_SEMA_REGS);
    func_0012B3A0(0);
    for (;;) {
        if (func_0012BB48(MC_CLIENT, 0x80000400, 0) < 0) {
            func_0012AAC8("bind error libmc \n");
            for (;;)
                ;
        }
        if (MC_SERVER != 0)
            break;
        tries++;
        for (k = 0x100000; k != 0; k--)
            __asm__ volatile("nop");
        if (tries >= 0x200) {
            func_0012AAC8("bind error libmc \n");
            return -0x5B;
        }
    }
    r = func_0012BD28(MC_CLIENT, 0xFE, 0, MC_SEND, 0x30, MC_RECV, 0xC, 0, 0);
    SignalSema(MC_SEMA_REGS);
    if (r < 0) {
        MC_SERVER = 0;
        return -0x5B;
    }
    if (MC_RECV[1] < 0x20A) {
        func_0012AAC8("libmc: too old release of mcserv.irx\n");
        MC_SERVER = 0;
        return -0x78;
    }
    if (MC_RECV[2] < 0x20E) {
        func_0012AAC8("libmc: too old release of mcman.irx\n");
        MC_SERVER = 0;
        return -0x79;
    }
    return MC_RECV[0];
}

#endif /* SW2E_PC */
