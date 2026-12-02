/*
 * lib_dma_stdio.c - libcdvd stream commands, libdma channel control, and newlib pieces (abs, atoi,
 * calloc, close, the dtoa digit generator, exit, fflush, stdio stream set-up, free).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_DMA_STDIO_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* ---------------------------------------------------------------------------------------------- */
/* Callees outside this packet (library code, not in sw2e_protos.h).                              */
/* ---------------------------------------------------------------------------------------------- */

int func_001197C0(int cmd);              /* libcdvd: take the command lock (0 = busy) */
int func_0012AAC8(const char *fmt, ...); /* scePrintf */
void func_0012B2F0(void *addr, int size); /* data cache write-back of a range */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *end_arg); /* sceSifCallRpc */
int func_00127E00(int sema);             /* SignalSema (syscall 0x42) */
int func_00131EA0(void);                 /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                /* EI */
long func_00121038(const char *s, char **end, int base); /* strtol */
int func_001284C8(int fd);               /* _close stub (always returns -1) */
void func_00100218(int code);            /* _exit */
int func_0011DA48(void *reent, int (*fn)(void *)); /* _fwalk */
void *func_0011E2A8(void *reent, u32 size); /* _malloc_r */
void func_0011ED38(void *p, int c, int n); /* memset */
void func_0011EB80(void *dst, const void *src, int n); /* memcpy */
void func_0011EDF8(void);                /* __malloc_lock */
void func_0011EE78(void);                /* __malloc_unlock */
int func_0011D498(void *reent, u32 pad); /* _malloc_trim_r */
int func_00120540(void *cookie, char *buf, int n);       /* __sread */
int func_001205A8(void *cookie, const char *buf, int n); /* __swrite */
int func_00120628(void *cookie, int offset, int whence); /* __sseek */
int func_00120690(void *cookie);                         /* __sclose */

/* ---------------------------------------------------------------------------------------------- */
/* This packet.                                                                                   */
/* ---------------------------------------------------------------------------------------------- */

typedef struct Bigint Bigint;
typedef struct DmaChan DmaChan;
typedef struct DmaEnv DmaEnv;

int func_0011AD90(int lsn, int nsectors, void *buf, int cmd, const u8 *mode);
void func_0011AEF8(DmaChan *chan);
void func_0011AF68(DmaChan *chan, u32 addr, int timeout);
u32 func_0011AFF0(u32 addr);
void func_0011B018(void *p, int n);
int func_0011B158(const DmaEnv *env);
u32 func_0011B690(DmaChan *chan);
int func_0011B890(Bigint *b, Bigint *S);
int func_0011CDE8(void *fp);
void func_0011D110(u8 *reent);
void *func_0011CF60(u8 *reent, int n);
int func_0011D0D0(u8 *reent);

/* Big-number helpers of newlib's mprec.c (not in this packet). */
Bigint *func_0011EEC8(u8 *reent, int k);                    /* Balloc */
void func_0011EF70(u8 *reent, Bigint *v);                   /* Bfree */
Bigint *func_0011EFA0(u8 *reent, Bigint *b, int m, int a);  /* multadd */
int func_0011F1D8(u32 x);                                   /* hi0bits */
Bigint *func_0011F318(u8 *reent, int i);                    /* i2b */
Bigint *func_0011F350(u8 *reent, Bigint *a, Bigint *b);     /* mult */
Bigint *func_0011F560(u8 *reent, Bigint *b, int k);         /* pow5mult */
Bigint *func_0011F660(u8 *reent, Bigint *b, int k);         /* lshift */
int func_0011F7B8(Bigint *a, Bigint *b);                    /* cmp */
Bigint *func_0011F820(u8 *reent, Bigint *a, Bigint *b);     /* diff */
Bigint *func_0011FC18(u8 *reent, double d, int *e, int *bits); /* d2b */

/* ============================================================================================== */
/* libcdvd: stream commands                                                                        */
/* ============================================================================================== */

#define CD_DEBUG (*(volatile int *)0x00401690)       /* debug print level */
#define CD_SEMA (*(volatile int *)0x004016A8)        /* command semaphore (taken by 0x1197C0) */
#define CD_ST_PAUSED (*(volatile int *)0x00403238)   /* stream paused? */
#define CD_ST_SEND ((u8 *)0x00401780)                /* 0x14-byte stream command record */
#define CD_ST_RECV ((void *)0x00401700)              /* 4-byte reply */
#define CD_ST_RECV_UNCACHED (*(volatile int *)0x20401700)
#define CD_ST_CLIENT ((void *)0x00402850)            /* SifRpcClientData of the stream server */
#define CD_ST_MODE ((const u8 *)0x005635D8)          /* default read mode (sceCdRMode) */

/* 0x0011ACA0, 0x50 bytes. sceCdStPause: clears the paused flag (sic) and sends stream command 7. */
int func_0011ACA0(void)
{
    CD_ST_PAUSED = 0;
    if (CD_DEBUG > 0) {
        func_0012AAC8("sceCdStPause call\n");
    }
    return func_0011AD90(0, 0, 0, 7, CD_ST_MODE);
}

/* 0x0011ACF0, 0x54 bytes. sceCdStResume: sets the paused flag (sic) and sends stream command 8. */
int func_0011ACF0(void)
{
    CD_ST_PAUSED = 1;
    if (CD_DEBUG > 0) {
        func_0012AAC8("sceCdStResume call\n");
    }
    return func_0011AD90(0, 0, 0, 8, CD_ST_MODE);
}

/* 0x0011AD48, 0x48 bytes. sceCdStStat: sends stream command 6 and returns the buffered sector
   count the server answers. */
int func_0011AD48(void)
{
    if (CD_DEBUG > 0) {
        func_0012AAC8("sceCdStStat call\n");
    }
    return func_0011AD90(0, 0, 0, 6, CD_ST_MODE);
}

/* 0x0011AD90, 0x168 bytes. Stream command call (libcdvd's internal sceCdStream-like helper):
   takes the command lock, fills the record (lsn, sectors, buffer, command, 3 mode bytes), calls
   RPC function 9 of the stream server and returns its answer (0 when busy or on RPC failure). */
int func_0011AD90(int lsn, int nsectors, void *buf, int cmd, const u8 *mode)
{
    int result;

    if (func_001197C0(0xF) == 0) {
        return 0;
    }
    if (CD_DEBUG > 0) {
        func_0012AAC8("call cdreadstm call\n");
    }
    *(int *)(CD_ST_SEND + 0x0) = lsn;
    *(int *)(CD_ST_SEND + 0x4) = nsectors;
    *(void **)(CD_ST_SEND + 0x8) = buf;
    *(int *)(CD_ST_SEND + 0xC) = cmd;
    if (mode != 0) {
        CD_ST_SEND[0x10] = mode[0];
        CD_ST_SEND[0x11] = mode[1];
        CD_ST_SEND[0x12] = mode[2];
    }
    if (CD_DEBUG > 0) {
        func_0012AAC8("call cdreadstm cmd\n");
    }
    func_0012B2F0(CD_ST_SEND, 0x14);
    if (func_0012BD28(CD_ST_CLIENT, 9, 0, CD_ST_SEND, 0x14, CD_ST_RECV, 4, 0, 0) < 0) {
        func_00127E00(CD_SEMA);
        return 0;
    }
    if (CD_DEBUG > 0) {
        func_0012AAC8("cdread end\n");
    }
    result = CD_ST_RECV_UNCACHED;
    func_00127E00(CD_SEMA);
    return result;
}

/* ============================================================================================== */
/* libdma                                                                                          */
/* ============================================================================================== */

/* DMA channel registers (0x1000x000). */
struct DmaChan {
    volatile u32 chcr;      /* 0x00: bit 8 = STR (busy) */
    u32 pad04[3];
    volatile u32 madr;      /* 0x10 */
    u32 pad14[3];
    volatile u32 qwc;       /* 0x20 */
    u32 pad24[3];
    volatile u32 tadr;      /* 0x30 */
    u32 pad34[3];
    volatile u32 asr0;      /* 0x40 */
    u32 pad44[3];
    volatile u32 asr1;      /* 0x50 */
    u32 pad54[11];
    volatile u32 sadr;      /* 0x80 */
};

/* sceDmaEnv. */
struct DmaEnv {
    u8 sts;                 /* 0x00 */
    u8 std;                 /* 0x01 */
    u8 mfd;                 /* 0x02 */
    u8 rcycle;              /* 0x03 */
    u16 express;            /* 0x04 */
    u16 notify;             /* 0x06 */
    u16 sqwc;               /* 0x08 */
    u16 tqwc;               /* 0x0A */
    void *rbadr;            /* 0x0C */
    u32 rbmsk;              /* 0x10 */
};

#define D_CTRL (*(volatile u32 *)0x1000E000)
#define D_STAT (*(volatile u32 *)0x1000E010)
#define D_PCR (*(volatile u32 *)0x1000E020)
#define D_SQWC (*(volatile u32 *)0x1000E030)
#define D_RBSR (*(volatile u32 *)0x1000E040)
#define D_RBOR (*(volatile u32 *)0x1000E050)
#define D_ENABLER (*(volatile u32 *)0x1000F520)
#define D_ENABLEW (*(volatile u32 *)0x1000F590)

#define DMA_CHANNELS ((DmaChan **)0x00403250)     /* 10 channel register blocks */
#define DMA_RESET_CHANNEL ((const int *)0x00422888) /* channels cleared by sceDmaReset */
#define DMA_STS_BITS ((const u8 *)0x004228B0)      /* CTRL.STS value per channel id */
#define DMA_STD_BITS ((const u8 *)0x004228C0)      /* CTRL.STD value per channel id */
#define DMA_MFD_BITS ((const u8 *)0x004228D0)      /* CTRL.MFD value per channel id */
#define DMA_ENV_COPY (*(DmaEnv *)0x005635E0)       /* last environment set */

/* 0x0011AEF8, 0x70 bytes. Waits until the channel is idle (STR clear); after 0x1000000 polls it
   prints "libdma: sync timeout" and forces the channel to stop on each further poll. */
void func_0011AEF8(DmaChan *chan)
{
    int count = 0x1000000;

    while (chan->chcr & 0x100) {
        if (--count < 0) {
            func_0012AAC8("libdma: sync timeout\n");
            func_0011B690(chan);
        }
    }
}

/* 0x0011AF68, 0x84 bytes. Waits until the channel's MADR reaches addr (timeout 0 = 0x1000000
   polls), forcing the channel to stop after the timeout. */
void func_0011AF68(DmaChan *chan, u32 addr, int timeout)
{
    int count = 0x1000000;

    if (timeout != 0) {
        count = timeout;
    }
    while (chan->madr < addr) {
        if (--count < 0) {
            func_0012AAC8("libdma: sync timeout\n");
            func_0011B690(chan);
        }
    }
}

/* 0x0011AFF0, 0x28 bytes. DMA address of a pointer: scratchpad addresses (0x7xxxxxxx) get the
   SPR bit (0x80000000), others are returned as they are. */
u32 func_0011AFF0(u32 addr)
{
    if (addr >> 28 == 7) {
        addr = (addr & 0x0FFFFFFF) | 0x80000000;
    }
    return addr;
}

/* 0x0011B018, 0x34 bytes. Clears n bytes (libdma's own bzero). */
void func_0011B018(void *p, int n)
{
    u8 *q = (u8 *)p;

    while (n-- != 0) {
        *q++ = 0;
    }
}

/* 0x0011B050, 0x28 bytes. sceDmaGetChan: register block of channel id (0-9), 0 for others. */
DmaChan *func_0011B050(u32 id)
{
    if (id < 10) {
        return DMA_CHANNELS[id];
    }
    return 0;
}

/* 0x0011B078, 0x0DC bytes. sceDmaReset: clears the registers of the channels marked in the table
   at 0x422888, clears the DMAC status, sets an all-zero environment, enables the DMAC when
   enable == 1, and returns the previous DMAC enable bit. */
int func_0011B078(int enable)
{
    DmaEnv env;
    u32 old = D_CTRL;
    int i;

    for (i = 0; i < 10; i++) {
        if (DMA_RESET_CHANNEL[i] != 0) {
            DmaChan *c = DMA_CHANNELS[i];

            c->sadr = 0;
            c->chcr = 0;
            c->tadr = 0;
            c->madr = 0;
            c->asr1 = 0;
            c->asr0 = 0;
        }
    }
    D_STAT = 0xFF1F;
    D_STAT = D_STAT & 0xFF1F0000;
    func_0011B018(&env, sizeof(env));
    func_0011B158(&env);
    if (enable == 1) {
        D_CTRL = D_CTRL | 1;
    }
    return old & 1;
}

/* 0x0011B158, 0x1D8 bytes. sceDmaPutEnv: checks the environment (-1..-4 for a bad sts/std/mfd
   channel or release cycle), writes CTRL (STS/STD/MFD/RELE/RCYC), PCR, SQWC, RBOR, RBSR and keeps
   a copy at 0x5635E0. */
int func_0011B158(const DmaEnv *env)
{
    u32 ctrl = D_CTRL;
    u32 dummy;

    dummy = D_PCR; /* the original reads every register it rewrites */
    dummy = D_SQWC;
    dummy = D_RBOR;
    dummy = D_RBSR;
    (void)dummy;
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcycle >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (DMA_STS_BITS[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (DMA_STD_BITS[env->std] << 6);
    ctrl = (ctrl & ~0x0C) | (DMA_MFD_BITS[env->mfd] << 2);
    if (env->rcycle != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    D_CTRL = ctrl;
    D_PCR = ((u32)env->express << 16) | env->notify;
    D_SQWC = ((u32)env->tqwc << 16) | env->sqwc;
    D_RBOR = (u32)env->rbadr;
    D_RBSR = env->rbmsk;
    DMA_ENV_COPY = *env;
    return 0;
}

/* 0x0011B380, 0x68 bytes. sceDmaSend: waits for the channel, sets TADR to the chain (unless TADR
   reads 0xFFFFFFFF), QWC = 0 and starts it in source-chain mode (CHCR | 0x105). */
void func_0011B380(DmaChan *chan, void *tag)
{
    u32 addr = func_0011AFF0((u32)tag);

    func_0011AEF8(chan);
    if (chan->tadr != 0xFFFFFFFF) {
        chan->tadr = addr;
    }
    chan->qwc = 0;
    chan->chcr = (chan->chcr & ~0xC) | 0x105;
}

/* 0x0011B3E8, 0x74 bytes. sceDmaSendN: normal-mode send of qwc quadwords from addr. */
void func_0011B3E8(DmaChan *chan, void *addr, u32 qwc)
{
    u32 a = func_0011AFF0((u32)addr);

    func_0011AEF8(chan);
    if (chan->madr != 0xFFFFFFFF) {
        chan->madr = a;
    }
    chan->qwc = qwc;
    chan->chcr = (chan->chcr & ~0xC) | 0x101;
}

/* 0x0011B460, 0x74 bytes. sceDmaSendI: interleave-mode send of qwc quadwords from addr. */
void func_0011B460(DmaChan *chan, void *addr, u32 qwc)
{
    u32 a = func_0011AFF0((u32)addr);

    func_0011AEF8(chan);
    if (chan->madr != 0xFFFFFFFF) {
        chan->madr = a;
    }
    chan->qwc = qwc;
    chan->chcr = (chan->chcr & ~0xC) | 0x109;
}

/* 0x0011B4D8, 0x48 bytes. sceDmaRecv: destination-chain receive (QWC = 0, mode 1, direction to
   memory, start). */
void func_0011B4D8(DmaChan *chan)
{
    func_0011AEF8(chan);
    chan->qwc = 0;
    chan->chcr = (((chan->chcr & ~0xC) | 4) & ~1) | 0x100;
}

/* 0x0011B520, 0x7C bytes. sceDmaRecvN: normal-mode receive of qwc quadwords into addr. */
void func_0011B520(DmaChan *chan, void *addr, u32 qwc)
{
    u32 a = func_0011AFF0((u32)addr);

    func_0011AEF8(chan);
    if (chan->madr != 0xFFFFFFFF) {
        chan->madr = a;
    }
    chan->qwc = qwc;
    chan->chcr = (chan->chcr & ~0xC & ~1) | 0x100;
}

/* 0x0011B5A0, 0x80 bytes. sceDmaRecvI: interleave-mode receive of qwc quadwords into addr. */
void func_0011B5A0(DmaChan *chan, void *addr, u32 qwc)
{
    u32 a = func_0011AFF0((u32)addr);

    func_0011AEF8(chan);
    if (chan->madr != 0xFFFFFFFF) {
        chan->madr = a;
    }
    chan->qwc = qwc;
    chan->chcr = (((chan->chcr & ~0xC) | 8) & ~1) | 0x100;
}

/* 0x0011B620, 0x38 bytes, matching. sceDmaSync: mode 1 returns the busy bit; any other mode waits until the
   channel is idle (the timeout argument is not used) and returns 0. */
int func_0011B620(DmaChan *chan, int mode, int timeout)
{
    (void)timeout;
    if (mode == 1) {
        return (chan->chcr >> 8) & 1;
    }
    func_0011AEF8(chan);
    return 0;
}

/* 0x0011B658, 0x34 bytes, matching. sceDmaWatch: mode 1 returns MADR < addr; any other mode waits until
   MADR reaches addr (with the timeout) and returns 0. */
int func_0011B658(DmaChan *chan, u32 addr, int mode, int timeout)
{
    if (mode == 1) {
        return chan->madr < addr;
    }
    func_0011AF68(chan, addr, timeout);
    return 0;
}

/* 0x0011B690, 0x98 bytes. sceDmaPause: with interrupts off, holds all DMA (D_ENABLEW bit 16),
   clears the channel's STR bit, restores D_ENABLEW and returns the old CHCR. */
u32 func_0011B690(DmaChan *chan)
{
    int was_on = func_00131EA0();
    u32 enable = D_ENABLER;
    u32 chcr;
    u32 dummy;

    if ((enable & 0x10000) == 0) {
        D_ENABLEW = enable | 0x10000;
    }
    dummy = D_CTRL;
    (void)dummy;
    chcr = chan->chcr;
    chan->chcr = chcr & ~0x100;
    D_ENABLEW = enable;
    if (was_on != 0) {
        func_00131EF0();
    }
    return chcr;
}

/* ============================================================================================== */
/* newlib                                                                                          */
/* ============================================================================================== */

/* struct _reent (newlib), as offsets: _errno 0x00, __sdidinit 0x38, __cleanup 0x3C, _result 0x40,
   _result_k 0x44, _atexit 0x148, __sglue 0x1D8, __sf[3] 0x1E4. */
#define RE_FIELD(re, off, T) (*(T *)((u8 *)(re) + (off)))
#define IMPURE_PTR (*(u8 **)0x00403568)   /* _impure_ptr */
typedef int (*ReentFn)(u8 *);         /* __cleanup */
#define ERRNO_GLOBAL (*(volatile int *)0x007BFF44) /* errno set by the system call stubs */

/* FILE (newlib), 0x58 bytes. */
typedef struct Sfile {
    u8 *p;                  /* 0x00 _p */
    int r;                  /* 0x04 _r */
    int w;                  /* 0x08 _w */
    short flags;            /* 0x0C _flags */
    short file;             /* 0x0E _file */
    u8 *bf_base;            /* 0x10 _bf._base */
    int bf_size;            /* 0x14 _bf._size */
    int lbfsize;            /* 0x18 _lbfsize */
    void *cookie;           /* 0x1C _cookie */
    int (*read)(void *, char *, int);        /* 0x20 */
    int (*write)(void *, const char *, int); /* 0x24 */
    int (*seek)(void *, int, int);           /* 0x28 */
    int (*close)(void *);                    /* 0x2C */
    u8 *ub_base;            /* 0x30 _ub._base */
    int ub_size;            /* 0x34 _ub._size */
    u8 *up;                 /* 0x38 _up */
    int ur;                 /* 0x3C _ur */
    u8 ubuf[3];             /* 0x40 */
    u8 nbuf[1];             /* 0x43 */
    u8 *lb_base;            /* 0x44 _lb._base */
    int lb_size;            /* 0x48 _lb._size */
    int blksize;            /* 0x4C */
    int offset;             /* 0x50 */
    u8 *data;               /* 0x54 _data (struct _reent *) */
} Sfile;

/* struct _glue. */
typedef struct Glue {
    struct Glue *next;
    int niobs;
    Sfile *iobs;
} Glue;

/* struct _atexit. */
typedef struct Atexit {
    struct Atexit *next;
    int ind;
    void (*fns[32])(void);
} Atexit;

/* 0x0011B740, 0x14 bytes. abs. */
int func_0011B740(int v)
{
    if (v < 0) {
        v = -v;
    }
    return v;
}

/* 0x0011B758, 0x28 bytes, matching. atoi: strtol(s, 0, 10) truncated to int. */
int func_0011B758(const char *s)
{
    return (int)func_00121038(s, 0, 10);
}

/* 0x0011B780, 0xB4 bytes. _calloc_r: allocates n * size bytes and clears the usable size of the
   chunk (inline stores up to 36 bytes, memset above). */
void *func_0011B780(void *reent, int n, int size)
{
    u32 *p = (u32 *)func_0011E2A8(reent, n * size);
    u32 *q;
    u32 len;

    if (p == 0) {
        return 0;
    }
    len = (p[-1] & ~3) - 4;
    if (len < 37) {
        q = p;
        if (len >= 20) {
            p[0] = 0;
            p[1] = 0;
            q = p + 2;
            if (len >= 28) {
                p[2] = 0;
                p[3] = 0;
                q = p + 4;
                if (len >= 36) {
                    p[4] = 0;
                    p[5] = 0;
                    q = p + 6;
                }
            }
        }
        q[0] = 0;
        q[1] = 0;
        q[2] = 0;
    } else {
        func_0011ED38(p, 0, len);
    }
    return p;
}

/* 0x0011B838, 0x58 bytes. _close_r: calls _close and copies the stub's errno into the reent
   structure when it fails. */
int func_0011B838(int *reent, int fd)
{
    int ret;

    ERRNO_GLOBAL = 0;
    ret = func_001284C8(fd);
    if (ret == -1 && ERRNO_GLOBAL != 0) {
        *reent = ERRNO_GLOBAL;
    }
    return ret;
}

/* _Bigint (newlib mprec.h). */
struct Bigint {
    Bigint *next;           /* 0x00 */
    int k;                  /* 0x04 */
    int maxwds;             /* 0x08 */
    int sign;               /* 0x0C */
    int wds;                /* 0x10 */
    u32 x[1];               /* 0x14 */
};

/* 0x0011B890, 0x22C bytes. quorem (dtoa.c): divides b by S in place (b becomes the remainder) and
   returns the quotient digit. As compiled, the trim after the first pass tests the top word of b
   read before the subtraction (the halfword stores were not seen as changing it). */
int func_0011B890(Bigint *b, Bigint *S)
{
    int n;
    int borrow, y, z;
    u32 carry, q, ys, zs, si, top;
    u32 *bx, *bxe, *sx, *sxe;

    n = S->wds;
    if (b->wds < n) {
        return 0;
    }
    sx = S->x;
    sxe = sx + --n;
    bx = b->x;
    bxe = bx + n;
    top = *bxe;
    q = top / (*sxe + 1);
    if (q != 0) {
        borrow = 0;
        carry = 0;
        do {
            si = *sx++;
            ys = (si & 0xFFFF) * q + carry;
            zs = (si >> 16) * q + (ys >> 16);
            carry = zs >> 16;
            y = (int)(*bx & 0xFFFF) - (int)(ys & 0xFFFF) + borrow;
            ((u16 *)bx)[0] = (u16)y;
            borrow = y >> 16;
            z = (int)(*bx >> 16) - (int)(zs & 0xFFFF) + borrow;
            ((u16 *)bx)[1] = (u16)z;
            borrow = z >> 16;
            bx++;
        } while (sx <= sxe);
        if (top == 0) {
            bx = b->x;
            while (--bxe > bx && *bxe == 0) {
                --n;
            }
            b->wds = n;
        }
    }
    if (func_0011F7B8(b, S) >= 0) {
        q++;
        borrow = 0;
        carry = 0;
        bx = b->x;
        sx = S->x;
        do {
            si = *sx++;
            ys = (si & 0xFFFF) + carry;
            zs = (si >> 16) + (ys >> 16);
            carry = zs >> 16;
            y = (int)(*bx & 0xFFFF) - (int)(ys & 0xFFFF) + borrow;
            ((u16 *)bx)[0] = (u16)y;
            borrow = y >> 16;
            z = (int)(*bx >> 16) - (int)(zs & 0xFFFF) + borrow;
            ((u16 *)bx)[1] = (u16)z;
            borrow = z >> 16;
            bx++;
        } while (sx <= sxe);
        bx = b->x;
        bxe = bx + n;
        if (*bxe == 0) {
            while (--bxe > bx && *bxe == 0) {
                --n;
            }
            b->wds = n;
        }
    }
    return (int)q;
}

/* IEEE double access (little endian: word0 = high word). */
typedef union DtoaU {
    double d;
    u32 w[2];
} DtoaU;
#define word0(u) ((u).w[1])
#define word1(u) ((u).w[0])

#define DTOA_TENS ((const double *)0x00422AA8)     /* 1e0 .. 1e22 */
#define DTOA_BIGTENS ((const double *)0x00422B70)  /* 1e16, 1e32, 1e64, 1e128, 1e256 */

/* 0x0011BAC0, 0x1264 bytes. _dtoa_r (newlib dtoa.c, David Gay's algorithm): converts d to its
   shortest (mode 0/1) or ndigits-limited (modes 2-5) decimal digit string in a Bigint buffer
   kept in the reent structure; sets *decpt, *sign and *rve. "Infinity"/"NaN" give *decpt = 9999. */
char *func_0011BAC0(u8 *reent, double d, int mode, int ndigits, int *decpt, int *sign, char **rve)
{
    int bbits, b2, b5, be, dig, i, ieps, ilim, ilim0, ilim1, j, j1, k, k0, k_check;
    int leftright, m2, m5, s2, s5, spec_case, try_quick, denorm, L;
    u32 x;
    Bigint *b, *b1, *delta, *mlo, *mhi, *S, *res;
    DtoaU dv, d2;
    double ds, eps;
    char *s, *s0;

    dv.d = d;
    res = RE_FIELD(reent, 0x40, Bigint *);
    if (res != 0) {
        res->k = RE_FIELD(reent, 0x44, int);
        res->maxwds = 1 << RE_FIELD(reent, 0x44, int);
        func_0011EF70(reent, res);
        RE_FIELD(reent, 0x40, Bigint *) = 0;
    }

    if (word0(dv) & 0x80000000) {
        *sign = 1;
        word0(dv) &= ~0x80000000;
    } else {
        *sign = 0;
    }

    if ((word0(dv) & 0x7FF00000) == 0x7FF00000) {
        *decpt = 9999;
        s = (word1(dv) == 0 && (word0(dv) & 0xFFFFF) == 0) ? "Infinity" : "NaN";
        if (rve != 0) {
            *rve = s[3] ? s + 8 : s + 3;
        }
        return s;
    }
    if (dv.d == 0.0) {
        *decpt = 1;
        s = "0";
        if (rve != 0) {
            *rve = s + 1;
        }
        return s;
    }

    b = func_0011FC18(reent, dv.d, &be, &bbits);
    i = (int)(word0(dv) >> 20 & 0x7FF);
    if (i != 0) {
        d2 = dv;
        word0(d2) &= 0xFFFFF;
        word0(d2) |= 0x3FF00000;
        i -= 1023;
        denorm = 0;
    } else {
        /* d is denormalized */
        i = bbits + be + (1023 + 52 - 1);
        x = i > 32 ? (word0(dv) << (64 - i)) | (word1(dv) >> (i - 32)) : word1(dv) << (32 - i);
        d2.d = (double)x;
        word0(d2) -= 31 * 0x100000;
        i -= (1023 + 52 - 1) + 1;
        denorm = 1;
    }
    ds = (d2.d - 1.5) * 0.289529654602168 + 0.1760912590558 + i * 0.301029995663981;
    k = (int)ds;
    if (ds < 0.0 && ds != k) {
        k--;
    }
    k_check = 1;
    if (k >= 0 && k <= 22) {
        if (dv.d < DTOA_TENS[k]) {
            k--;
        }
        k_check = 0;
    }
    j = bbits - i - 1;
    if (j >= 0) {
        b2 = 0;
        s2 = j;
    } else {
        b2 = -j;
        s2 = 0;
    }
    if (k >= 0) {
        b5 = 0;
        s5 = k;
        s2 += k;
    } else {
        b2 -= k;
        b5 = -k;
        s5 = 0;
    }
    if (mode < 0 || mode > 9) {
        mode = 0;
    }
    try_quick = 1;
    if (mode > 5) {
        mode -= 4;
        try_quick = 0;
    }
    leftright = 1;
    ilim = ilim1 = -1;
    i = 0;
    switch (mode) {
    case 0:
    case 1:
        i = 18;
        ndigits = 0;
        break;
    case 2:
        leftright = 0;
        /* fall through */
    case 4:
        if (ndigits <= 0) {
            ndigits = 1;
        }
        ilim = ilim1 = i = ndigits;
        break;
    case 3:
        leftright = 0;
        /* fall through */
    case 5:
        i = ndigits + k + 1;
        ilim = i;
        ilim1 = i - 1;
        if (i <= 0) {
            i = 1;
        }
        break;
    }
    RE_FIELD(reent, 0x44, int) = 0;
    for (j = 4; j + 20 <= i; j <<= 1) {
        RE_FIELD(reent, 0x44, int)++;
    }
    res = func_0011EEC8(reent, RE_FIELD(reent, 0x44, int));
    RE_FIELD(reent, 0x40, Bigint *) = res;
    s = s0 = (char *)res;

    if (ilim >= 0 && ilim <= 14 && try_quick) {
        /* Try to get by with floating-point arithmetic. */
        i = 0;
        d2 = dv;
        k0 = k;
        ilim0 = ilim;
        ieps = 2; /* conservative */
        if (k > 0) {
            ds = DTOA_TENS[k & 0xF];
            j = k >> 4;
            if (j & 0x10) {
                /* prevent overflows */
                j &= 0xF;
                dv.d /= DTOA_BIGTENS[4];
                ieps++;
            }
            for (; j; j >>= 1, i++) {
                if (j & 1) {
                    ieps++;
                    ds *= DTOA_BIGTENS[i];
                }
            }
            dv.d /= ds;
        } else if ((j1 = -k) != 0) {
            dv.d *= DTOA_TENS[j1 & 0xF];
            for (j = j1 >> 4; j; j >>= 1, i++) {
                if (j & 1) {
                    ieps++;
                    dv.d *= DTOA_BIGTENS[i];
                }
            }
        }
        if (k_check && dv.d < 1.0 && ilim > 0) {
            if (ilim1 <= 0) {
                goto fast_failed;
            }
            ilim = ilim1;
            k--;
            dv.d *= 10.0;
            ieps++;
        }
        {
            DtoaU e;

            e.d = ieps * dv.d + 7.0;
            word0(e) -= (53 - 1) * 0x100000;
            eps = e.d;
        }
        if (ilim == 0) {
            S = mhi = 0;
            dv.d -= 5.0;
            if (dv.d > eps) {
                goto one_digit;
            }
            if (dv.d < -eps) {
                goto no_digits;
            }
            goto fast_failed;
        }
        if (leftright) {
            /* Use Steele & White method of only generating digits needed. */
            eps = 0.5 / DTOA_TENS[ilim - 1] - eps;
            for (i = 0;;) {
                L = (int)dv.d;
                dv.d -= L;
                *s++ = '0' + (int)L;
                if (dv.d < eps) {
                    goto ret1;
                }
                if (1.0 - dv.d < eps) {
                    goto bump_up;
                }
                if (++i >= ilim) {
                    break;
                }
                eps *= 10.0;
                dv.d *= 10.0;
            }
        } else {
            /* Generate ilim digits, then fix them up. */
            eps *= DTOA_TENS[ilim - 1];
            for (i = 1;; i++, dv.d *= 10.0) {
                L = (int)dv.d;
                dv.d -= L;
                *s++ = '0' + (int)L;
                if (i == ilim) {
                    if (dv.d > 0.5 + eps) {
                        goto bump_up;
                    } else if (dv.d < 0.5 - eps) {
                        while (*--s == '0') {
                        }
                        s++;
                        goto ret1;
                    }
                    break;
                }
            }
        }
    fast_failed:
        s = s0;
        dv = d2;
        k = k0;
        ilim = ilim0;
    }

    /* Do we have a "small" integer? */
    if (be >= 0 && k <= 14) {
        ds = DTOA_TENS[k];
        if (ndigits < 0 && ilim <= 0) {
            S = mhi = 0;
            if (ilim < 0 || dv.d <= 5 * ds) {
                goto no_digits;
            }
            goto one_digit;
        }
        for (i = 1;; i++) {
            L = (int)(dv.d / ds);
            dv.d -= L * ds;
            *s++ = '0' + (int)L;
            if (i == ilim) {
                dv.d += dv.d;
                if (dv.d > ds || (dv.d == ds && (L & 1))) {
                bump_up:
                    while (*--s == '9') {
                        if (s == s0) {
                            k++;
                            *s = '0';
                            break;
                        }
                    }
                    ++*s++;
                }
                break;
            }
            dv.d *= 10.0;
            if (dv.d == 0.0) {
                break;
            }
        }
        goto ret1;
    }

    m2 = b2;
    m5 = b5;
    mhi = mlo = 0;
    if (leftright) {
        if (mode < 2) {
            i = denorm ? be + (1023 + (53 - 1) - 1 + 1) : 1 + 53 - bbits;
        } else {
            j = ilim - 1;
            if (m5 >= j) {
                m5 -= j;
            } else {
                s5 += j -= m5;
                b5 += j;
                m5 = 0;
            }
            if ((i = ilim) < 0) {
                m2 -= i;
                i = 0;
            }
        }
        b2 += i;
        s2 += i;
        mhi = func_0011F318(reent, 1);
    }
    if (m2 > 0 && s2 > 0) {
        i = m2 < s2 ? m2 : s2;
        b2 -= i;
        m2 -= i;
        s2 -= i;
    }
    if (b5 > 0) {
        if (leftright) {
            if (m5 > 0) {
                mhi = func_0011F560(reent, mhi, m5);
                b1 = func_0011F350(reent, mhi, b);
                func_0011EF70(reent, b);
                b = b1;
            }
            if ((j = b5 - m5) != 0) {
                b = func_0011F560(reent, b, j);
            }
        } else {
            b = func_0011F560(reent, b, b5);
        }
    }
    S = func_0011F318(reent, 1);
    if (s5 > 0) {
        S = func_0011F560(reent, S, s5);
    }

    /* Check for special case that d is a normalized power of 2. */
    spec_case = 0;
    if (mode < 2) {
        if (word1(dv) == 0 && (word0(dv) & 0xFFFFF) == 0 && (word0(dv) & 0x7FF00000) != 0) {
            /* The special case */
            b2 += 1;
            s2 += 1;
            spec_case = 1;
        }
    }

    /* Arrange for convenient computation of quotients: shift left if necessary so the divisor
       has 4 leading 0 bits. */
    if ((i = ((s5 ? 32 - func_0011F1D8(S->x[S->wds - 1]) : 1) + s2) & 0x1F) != 0) {
        i = 32 - i;
    }
    if (i > 4) {
        i -= 4;
        b2 += i;
        m2 += i;
        s2 += i;
    } else if (i < 4) {
        i += 28;
        b2 += i;
        m2 += i;
        s2 += i;
    }
    if (b2 > 0) {
        b = func_0011F660(reent, b, b2);
    }
    if (s2 > 0) {
        S = func_0011F660(reent, S, s2);
    }
    if (k_check) {
        if (func_0011F7B8(b, S) < 0) {
            k--;
            b = func_0011EFA0(reent, b, 10, 0); /* we botched the k estimate */
            if (leftright) {
                mhi = func_0011EFA0(reent, mhi, 10, 0);
            }
            ilim = ilim1;
        }
    }
    if (ilim <= 0 && mode > 2) {
        if (ilim < 0 || func_0011F7B8(b, S = func_0011EFA0(reent, S, 5, 0)) <= 0) {
            /* no digits, fcvt style */
        no_digits:
            k = -1 - ndigits;
            goto ret;
        }
    one_digit:
        *s++ = '1';
        k++;
        goto ret;
    }
    if (leftright) {
        if (m2 > 0) {
            mhi = func_0011F660(reent, mhi, m2);
        }

        /* Compute mlo -- check for special case that d is a normalized power of 2. */
        mlo = mhi;
        if (spec_case) {
            mhi = func_0011EEC8(reent, mhi->k);
            func_0011EB80(&mhi->sign, &mlo->sign, mlo->wds * 4 + 8); /* Bcopy */
            mhi = func_0011F660(reent, mhi, 1);
        }

        for (i = 1;; i++) {
            dig = func_0011B890(b, S) + '0';
            /* Do we yet have the shortest decimal string that will round to d? */
            j = func_0011F7B8(b, mlo);
            delta = func_0011F820(reent, S, mhi);
            j1 = delta->sign ? 1 : func_0011F7B8(b, delta);
            func_0011EF70(reent, delta);
            if (j1 == 0 && mode == 0 && !(word1(dv) & 1)) {
                if (dig == '9') {
                    goto round_9_up;
                }
                if (j > 0) {
                    dig++;
                }
                *s++ = dig;
                goto ret;
            }
            if (j < 0 || (j == 0 && mode == 0 && !(word1(dv) & 1))) {
                if (j1 > 0) {
                    b = func_0011F660(reent, b, 1);
                    j1 = func_0011F7B8(b, S);
                    if ((j1 > 0 || (j1 == 0 && (dig & 1))) && dig++ == '9') {
                        goto round_9_up;
                    }
                }
                *s++ = dig;
                goto ret;
            }
            if (j1 > 0) {
                if (dig == '9') {
                    /* possible if i == 1 */
                round_9_up:
                    *s++ = '9';
                    goto roundoff;
                }
                *s++ = dig + 1;
                goto ret;
            }
            *s++ = dig;
            if (i == ilim) {
                break;
            }
            b = func_0011EFA0(reent, b, 10, 0);
            if (mlo == mhi) {
                mlo = mhi = func_0011EFA0(reent, mhi, 10, 0);
            } else {
                mlo = func_0011EFA0(reent, mlo, 10, 0);
                mhi = func_0011EFA0(reent, mhi, 10, 0);
            }
        }
    } else {
        for (i = 1;; i++) {
            *s++ = dig = func_0011B890(b, S) + '0';
            if (i >= ilim) {
                break;
            }
            b = func_0011EFA0(reent, b, 10, 0);
        }
    }

    /* Round off last digit */
    b = func_0011F660(reent, b, 1);
    j = func_0011F7B8(b, S);
    if (j > 0 || (j == 0 && (dig & 1))) {
    roundoff:
        while (*--s == '9') {
            if (s == s0) {
                k++;
                *s++ = '1';
                goto ret;
            }
        }
        ++*s++;
    } else {
        while (*--s == '0') {
        }
        s++;
    }
ret:
    func_0011EF70(reent, S);
    if (mhi != 0) {
        if (mlo != 0 && mlo != mhi) {
            func_0011EF70(reent, mlo);
        }
        func_0011EF70(reent, mhi);
    }
ret1:
    func_0011EF70(reent, b);
    *s = 0;
    *decpt = k + 1;
    if (rve != 0) {
        *rve = s;
    }
    return s0;
}

/* 0x0011CD28, 0x0C bytes. Returns _impure_ptr (the global reent structure; __getreent?). */
u8 *func_0011CD28(void)
{
    return IMPURE_PTR;
}

/* 0x0011CD38, 0x0AC bytes. exit: runs the atexit handlers (last registered first, block by
   block), then the reent's __cleanup (stdio flush), then _exit(code). */
void func_0011CD38(int code)
{
    Atexit *p = RE_FIELD(IMPURE_PTR, 0x148, Atexit *);
    ReentFn cleanup;
    int n;

    for (; p != 0; p = p->next) {
        for (n = p->ind - 1; n >= 0; n--) {
            p->fns[n]();
        }
    }
    cleanup = RE_FIELD(IMPURE_PTR, 0x3C, ReentFn);
    if (cleanup != 0) {
        cleanup(IMPURE_PTR);
    }
    func_00100218(code);
}

/* 0x0011CDE8, 0x114 bytes. fflush: with fp == 0 flushes every stream (_fwalk); otherwise writes
   out the pending output of a write stream (sets __SERR and returns -1 if a write fails). */
int func_0011CDE8(void *file)
{
    Sfile *fp = (Sfile *)file;
    u8 *data;
    u8 *p;
    int n, t;
    short flags;

    if (fp == 0) {
        return func_0011DA48(IMPURE_PTR, func_0011CDE8);
    }
    data = fp->data;
    if (data == 0) {
        data = IMPURE_PTR;
        fp->data = data;
    }
    if (RE_FIELD(data, 0x38, int) == 0) {
        func_0011D110(data);
    }
    flags = fp->flags;
    if ((flags & 8) == 0) {
        return 0;
    }
    p = fp->bf_base;
    if (p == 0) {
        return 0;
    }
    n = fp->p - p;
    fp->p = p;
    fp->w = (flags & 3) ? 0 : fp->bf_size;
    while (n > 0) {
        t = fp->write(fp->cookie, (const char *)p, n);
        if (t <= 0) {
            fp->flags |= 0x40;
            return -1;
        }
        p += t;
        n -= t;
    }
    return 0;
}

/* 0x0011CF00, 0x5C bytes. std (findfp.c): sets up one standard stream (flags, file number, the
   __sread/__swrite/__sseek/__sclose functions, cookie = the stream itself). */
static void func_0011CF00(Sfile *fp, int flags, int file, u8 *reent)
{
    fp->data = reent;
    fp->flags = (short)flags;
    fp->file = (short)file;
    fp->read = func_00120540;
    fp->write = func_001205A8;
    fp->seek = func_00120628;
    fp->close = func_00120690;
    fp->p = 0;
    fp->r = 0;
    fp->w = 0;
    fp->bf_base = 0;
    fp->bf_size = 0;
    fp->lbfsize = 0;
    fp->cookie = fp;
}

/* 0x0011CF60, 0x78 bytes. __sfmoreglue: allocates a glue block with n cleared streams. */
void *func_0011CF60(u8 *reent, int n)
{
    Glue *g = (Glue *)func_0011E2A8(reent, n * (int)sizeof(Sfile) + 0xC);

    if (g != 0) {
        g->niobs = n;
        g->next = 0;
        g->iobs = (Sfile *)((u8 *)g + 0xC);
        func_0011ED38(g->iobs, 0, n * (int)sizeof(Sfile));
    }
    return g;
}

/* 0x0011CFD8, 0x0F8 bytes. __sfp: finds a free stream (flags 0) in the glue list, adding a block of
   4 streams when all are used; sets errno ENOMEM (12) and returns 0 when out of memory. */
Sfile *func_0011CFD8(u8 *reent)
{
    Glue *g = (Glue *)(reent + 0x1D8);
    Sfile *fp;
    int n;

    if (RE_FIELD(reent, 0x38, int) == 0) {
        func_0011D110(reent);
    }
    for (;;) {
        for (fp = g->iobs, n = g->niobs; --n >= 0; fp++) {
            if (fp->flags == 0) {
                fp->file = -1;
                fp->data = reent;
                fp->p = 0;
                fp->w = 0;
                fp->r = 0;
                fp->bf_base = 0;
                fp->bf_size = 0;
                fp->lbfsize = 0;
                fp->ub_base = 0;
                fp->ub_size = 0;
                fp->lb_base = 0;
                fp->lb_size = 0;
                fp->flags = 1;
                return fp;
            }
        }
        if (g->next == 0) {
            g->next = (Glue *)func_0011CF60(reent, 4);
            if (g->next == 0) {
                break;
            }
        }
        g = g->next;
    }
    RE_FIELD(reent, 0x00, int) = 12;
    return 0;
}

/* 0x0011D0D0, 0x1C bytes. _cleanup_r: flushes every stream of the reent structure. */
int func_0011D0D0(u8 *reent)
{
    return func_0011DA48(reent, func_0011CDE8);
}

/* 0x0011D110, 0x8C bytes. __sinit: installs _cleanup_r, marks stdio as set up and opens stdin (read),
   stdout (write, line buffered) and stderr (write, unbuffered) as the 3-stream first glue block. */
void func_0011D110(u8 *reent)
{
    Sfile *sf = (Sfile *)(reent + 0x1E4);

    RE_FIELD(reent, 0x3C, ReentFn) = func_0011D0D0;
    RE_FIELD(reent, 0x38, int) = 1;
    func_0011CF00(&sf[0], 4, 0, reent);
    func_0011CF00(&sf[1], 9, 1, reent);
    func_0011CF00(&sf[2], 10, 2, reent);
    RE_FIELD(reent, 0x1D8, Glue *) = 0;
    RE_FIELD(reent, 0x1E0, Sfile *) = sf;
    RE_FIELD(reent, 0x1DC, int) = 3;
}

/* newlib malloc (dlmalloc 2.6) state: av_[] bins at 0x403578; bin_at(i) = 0x403578 + i * 8
   (fd at +8, bk at +0xC); top = av_[2] (0x403580), binblocks = av_[1] (0x40357C),
   last_remainder = bin_at(1) (0x403580). */
#define MCHUNK(p, off) (*(u32 *)((u8 *)(p) + (off)))   /* +0 prev_size, +4 size, +8 fd, +0xC bk */
#define BIN_AT(i) ((u8 *)0x00403578 + (i) * 8)
#define MALLOC_TOP (*(u8 **)0x00403580)
#define MALLOC_BINBLOCKS (*(u32 *)0x0040357C)
#define LAST_REMAINDER ((u8 *)0x00403580)
#define TRIM_THRESHOLD (*(unsigned long long *)0x00403980)
#define TOP_PAD (*(u32 *)0x00403988)

static void chunk_unlink(u8 *p)
{
    u8 *bk = (u8 *)MCHUNK(p, 0xC);
    u8 *fd = (u8 *)MCHUNK(p, 0x8);

    MCHUNK(fd, 0xC) = (u32)bk;
    MCHUNK(bk, 0x8) = (u32)fd;
}

/* 0x0011D1A0, 0x2F4 bytes. _free_r: returns a chunk to the heap, merging it with free neighbours
   (into the top chunk, trimming the heap when top reaches the trim threshold), keeping the last
   remainder, else linking it into its size bin. */
void func_0011D1A0(void *reent, void *mem)
{
    u8 *p, *next, *bck, *fwd;
    u32 hd, sz, nextsz, prevsz;
    int idx, islr;

    if (mem == 0) {
        return;
    }
    func_0011EDF8();
    p = (u8 *)mem - 8;
    hd = MCHUNK(p, 4);
    sz = hd & ~1;
    next = p + sz;
    nextsz = MCHUNK(next, 4) & ~3;

    if (next == MALLOC_TOP) {
        /* merge with top */
        sz += nextsz;
        if (!(hd & 1)) {
            prevsz = MCHUNK(p, 0);
            p -= prevsz;
            sz += prevsz;
            chunk_unlink(p);
        }
        MCHUNK(p, 4) = sz | 1;
        MALLOC_TOP = p;
        if ((unsigned long long)sz >= TRIM_THRESHOLD) {
            func_0011D498(reent, TOP_PAD);
        }
        func_0011EE78();
        return;
    }

    MCHUNK(next, 4) = nextsz; /* clear inuse bit */
    islr = 0;
    if (!(hd & 1)) {
        /* consolidate backward */
        prevsz = MCHUNK(p, 0);
        p -= prevsz;
        sz += prevsz;
        if ((u8 *)MCHUNK(p, 8) == LAST_REMAINDER) {
            islr = 1;
        } else {
            chunk_unlink(p);
        }
    }
    if (!(MCHUNK(next + nextsz, 4) & 1)) {
        /* consolidate forward */
        sz += nextsz;
        if (!islr && (u8 *)MCHUNK(next, 8) == LAST_REMAINDER) {
            islr = 1;
            MCHUNK(LAST_REMAINDER, 8) = (u32)p; /* link_last_remainder */
            MCHUNK(LAST_REMAINDER, 0xC) = (u32)p;
            MCHUNK(p, 8) = (u32)LAST_REMAINDER;
            MCHUNK(p, 0xC) = (u32)LAST_REMAINDER;
        } else {
            chunk_unlink(next);
        }
    }

    MCHUNK(p, 4) = sz | 1;
    MCHUNK(p + sz, 0) = sz;
    if (!islr) {
        /* frontlink */
        if (sz < 0x200) {
            idx = (int)(sz >> 3);
            MALLOC_BINBLOCKS |= 1u << (idx / 4);
            bck = BIN_AT(idx);
            fwd = (u8 *)MCHUNK(bck, 8);
        } else {
            u32 h = sz >> 9;

            if (h == 0) {
                idx = (int)(sz >> 3);
            } else if (h <= 4) {
                idx = 56 + (int)(sz >> 6);
            } else if (h <= 20) {
                idx = 91 + (int)h;
            } else if (h <= 84) {
                idx = 110 + (int)(sz >> 12);
            } else if (h <= 340) {
                idx = 119 + (int)(sz >> 15);
            } else if (h <= 1364) {
                idx = 124 + (int)(sz >> 18);
            } else {
                idx = 126;
            }
            bck = BIN_AT(idx);
            fwd = (u8 *)MCHUNK(bck, 8);
            if (fwd == bck) {
                MALLOC_BINBLOCKS |= 1u << (idx / 4);
            } else {
                while (fwd != bck && sz < (MCHUNK(fwd, 4) & ~3)) {
                    fwd = (u8 *)MCHUNK(fwd, 8);
                }
                bck = (u8 *)MCHUNK(fwd, 0xC);
            }
        }
        MCHUNK(p, 0xC) = (u32)bck;
        MCHUNK(p, 8) = (u32)fwd;
        MCHUNK(fwd, 0xC) = (u32)p;
        MCHUNK(bck, 8) = (u32)p;
    }
    func_0011EE78();
}

#endif /* SW2E_PC */
