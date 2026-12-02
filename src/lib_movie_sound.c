/*
 * lib_movie_sound.c - Sony "ezmpeg"-style movie decoder (video input buffer with time stamps,
 * decoder wrapper and its sceMpeg callbacks, decoded picture queue, IPU picture upload packets,
 * vblank pacing), the vblank handler list, and the SIF RPC clients of the IOP sound driver.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_MOVIE_SOUND_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* ---------------------------------------------------------------------------------------------
 * Structures
 * ------------------------------------------------------------------------------------------ */

/* A time stamp of the video input buffer (ezmpeg TimeStamp?), 0x18 bytes. */
typedef struct {
    long long pts;            /* 0x00, -1 = none */
    long long dts;            /* 0x08, -1 = none */
    int pos;                  /* 0x10, byte position in the ring */
    int len;                  /* 0x14, bytes still covered */
} TimeStamp;

/* The video input ring buffer fed to the IPU (ezmpeg ViBuf?), 0x60 bytes. */
typedef struct {
    u32 *data;                /* 0x00, ring of n * 2048 bytes */
    u32 *tag;                 /* 0x04, DMA tags */
    int n;                    /* 0x08, ring size in 2 KB units */
    int dmaStart;             /* 0x0C */
    int dmaN;                 /* 0x10 */
    int readBytes;            /* 0x14 */
    int buffSize;             /* 0x18 */
    u32 env[9];               /* 0x1C, sceIpuDmaEnv (env[7] = ipubp at 0x38) */
    int sema;                 /* 0x40 */
    int isActive;             /* 0x44 */
    long long totalBytes;     /* 0x48 */
    TimeStamp *ts;            /* 0x50, time stamp ring */
    int n_ts;                 /* 0x54 */
    int count_ts;             /* 0x58 */
    int wt_ts;                /* 0x5C, write index */
} ViBuf;

/* The decoder: sceMpeg (0x48 bytes) + input buffer + state (ezmpeg VideoDec?). */
typedef struct {
    int width;                /* 0x00, sceMpeg.width */
    int height;               /* 0x04, sceMpeg.height */
    int frameCount;           /* 0x08, sceMpeg.frameCount */
    u8 mpeg_rest[0x3C];       /* 0x0C, rest of sceMpeg */
    ViBuf vibuf;              /* 0x48 */
    int state;                /* 0xA8: 0 running, 1 stop asked, 2 end code sent, 3 finished */
} VideoDec;

/* One decoded picture slot, 0x48 bytes. */
typedef struct {
    int state;                /* 0x00, 2 = picture ready */
    u8 pad04[0x3C];
    void *packet[2];          /* 0x40, upload DMA chains, one per display buffer */
} ImgItem;

/* The decoded picture queue (at player context + 0x91144). */
typedef struct {
    void **bufs;              /* 0x00, picture buffers (RGB32 macroblocks) */
    ImgItem *items;           /* 0x04 */
    int wp;                   /* 0x08, write index */
    int count;                /* 0x0C */
    int size;                 /* 0x10 */
} ImgQueue;

/* The movie parameter block at 0x00400C78 (shared with the game's movie code). */
typedef struct {
    u32 screen_w;             /* 0x00 */
    u32 screen_h;             /* 0x04 */
    u32 fbp[2];               /* 0x08, frame buffer base per display buffer */
    u32 fbw;                  /* 0x10 */
    u32 width;                /* 0x14, movie width */
    u32 height;               /* 0x18, movie height */
    u8 pad1c[3];
    u8 frame_div;             /* 0x1F, vblanks per picture */
    u32 pad20[3];             /* 0x20 (0x24 begin, 0x28 end callbacks) */
    void (*on_header)(u32 *hdr);   /* 0x2C */
    void *pad30;              /* 0x30, stop callback */
    void (*on_frame)(int n);  /* 0x34 */
    void (*on_vblank)(int buf);    /* 0x38 */
    u32 pad3c[2];
    int irq_result;           /* 0x44, value returned by the vblank handler */
} MovieParams;

/* A pending copy done by the end callback of an RPC call (0x00400CE0). */
typedef struct {
    void *src;
    void *dst;                /* 0 = nothing pending */
    int size;
} PendingCopy;

/* A vblank handler list node (0x00560840, 10 nodes). */
typedef struct IntcNode {
    struct IntcNode *next;
    int (*fn)(int cause);
    int id;                   /* 1..10, 0 = free */
} IntcNode;

/* EE kernel semaphore parameters. */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} EeSema;

/* ---------------------------------------------------------------------------------------------
 * Globals
 * ------------------------------------------------------------------------------------------ */

extern u8 *g_0045CC08;                 /* (small data) the movie player context */
extern u8 g_0045CC20[4];               /* (small data) MPEG sequence end code 00 00 01 B7 */
extern int g_0045CC24;                 /* (small data) sound RPC lock semaphore A */
extern int g_0045CC28;                 /* (small data) sound RPC lock semaphore B */
extern int g_0045CC2C;                 /* (small data) last result of the 0x560D28 client */
extern int g_0045CC30;                 /* (small data) sound stream RPC lock semaphore */
extern int g_0045CC34;                 /* (small data) second stream semaphore */
extern int g_0045CC38;                 /* (small data) stream call done flag */
extern int g_0045CC3C;                 /* (small data) stream start (0x96) pending */
extern int g_0045CC40;                 /* (small data) stream client bound */

extern MovieParams g_00400C78;
extern int g_00400CD0[3];              /* display buffer index, dropped vblanks, last vblank count */
extern PendingCopy g_00400CE0;

extern IntcNode *g_00560830;           /* vblank handler list head */
extern IntcNode g_00560840[10];
extern u32 g_005608C0[0x80];           /* send buffer of the 0x560D00 client */
extern u32 g_00560AC0[0x80];           /* receive buffer of the 0x560D00 client */
extern u32 g_00560CC0[0x10];           /* send / receive buffer of the 0x560D28 client */
extern u8 g_00560D00[0x28];            /* sceSifClientData */
extern u8 g_00560D28[0x28];            /* sceSifClientData, server 0x4B534E45 */
extern u32 g_00560D80[0x20];           /* send buffer of the stream client */
extern u32 g_00560E00[0x20];           /* receive buffer of the stream client */
extern u8 g_00560E80[0x28];            /* sceSifClientData, server 0x4B534E47 */
extern u8 g_00560EA8[0x28];            /* sceSifClientData, server 0x4B534E48 */

#define CTX                 g_0045CC08
#define CTX_Q               ((ImgQueue *)(CTX + 0x91144))
#define CTX_VD              ((VideoDec *)(CTX + 0x91158))
#define CTX_INT(o)          (*(volatile int *)(CTX + (o)))
#define CTX_VBLANK_ON       CTX_INT(0x912C0)     /* vblank pacing running */
#define CTX_VBLANK_COUNT    CTX_INT(0x912C4)     /* vblanks since the last picture */
#define CTX_FRAME_READY     CTX_INT(0x912C8)     /* a picture is waiting for its vblank */
#define CTX_STATUS          CTX_INT(0x912E8)     /* -1 after a decode error */

#define SIF_SERVE(cd)       (*(void **)((cd) + 36))

/* ---------------------------------------------------------------------------------------------
 * Callees outside the packet
 * ------------------------------------------------------------------------------------------ */

int CreateSema(EeSema *p);                                 /* syscall 0x40 */
int DeleteSema(int sema);                                  /* syscall 0x41 */
int SignalSema(int sema);                                  /* syscall 0x42 */
int WaitSema(int sema);                                    /* syscall 0x44 */
void FlushCache(int mode);                                 /* syscall 0x64 */
void func_00107B28(void);                                  /* RotateThreadReadyQueue(prio)? */
void func_00107B48(int a);
void func_00109168(int ch);
int func_001091F8(ViBuf *vb, u32 *data, u32 *tag, int size, TimeStamp *ts, int n_ts); /* viBufCreate? */
int func_00109270(ViBuf *vb);                              /* viBufReset? */
int func_001093B0(ViBuf *vb, void **p0, int *n0, void **p1, int *n1);   /* viBufBeginPut? */
int func_001094A0(ViBuf *vb, int n);                       /* viBufEndPut? */
int func_001094F0(ViBuf *vb);
int func_001096F0(ViBuf *vb);
int func_001097F8(ViBuf *vb);
int func_00109B20(ViBuf *vb);                              /* viBufDelete? */
int func_00109BB8(ViBuf *vb);                              /* viBufIsActive? */
int func_00109C08(ViBuf *vb);                              /* viBufFlush? */
int func_0010C9E8(int mode);
int func_0010CFC8(int sema, int mode);                     /* lock: wait (mode & 1) or poll */
int func_0010D028(u32 src, void *dst, int max);            /* copies a name, returns its size */
void func_0010D1E0(void);
void func_00112170(void);
void *func_0011EB80(void *to, const void *from, int n);    /* memcpy */
void *func_0011ED38(void *p, int c, int n);                /* memset */
int func_00126558(int mode);                               /* sceGsSyncV */
int func_001265F0(int mode, int timeout);                  /* sceGsSyncPath */
int func_00126C70(int (*handler)(int));                    /* installs the vblank handler */
void func_0012AC10(int reg, int value);                    /* sceSifSetReg? */
void func_0012B3A0(int mode);                              /* sceSifInitRpc */
int func_0012BB48(void *cd, u32 server, int mode);         /* sceSifBindRpc */
int func_0012BD28(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end)(void *), void *endpara);     /* sceSifCallRpc */
int func_0012BF28(void *cd);                               /* sceSifCheckStatRpc */
void func_00131EA0(void);                                  /* DI? */
void func_00131EF0(void);                                  /* EI? */
int func_0013BCC8(VideoDec *vd, void *work, int size);     /* sceMpegCreate */
int func_0013C920(VideoDec *vd);                           /* sceMpegDelete */
int func_0013C968(VideoDec *vd, void *rgb32, int mbcount); /* sceMpegGetPicture */
int func_0013CA08(VideoDec *vd);                           /* sceMpegReset */
int func_0013CA88(VideoDec *vd);                           /* sceMpegIsEnd */
int func_0013CA98(VideoDec *vd);                           /* sceMpegIsRefBuffEmpty */
void func_0013CAA8(VideoDec *vd, int ni, int np, int nb);  /* sceMpegSetDecodeMode */
int func_0013CAE0(VideoDec *vd, int type, int (*cb)(void *, void *, void *), void *data); /* sceMpegAddCallback */
int func_00140F60(VideoDec *vd, int type, int ch, void *cb, void *data);   /* sceMpegAddStrCallback? */

/* end callbacks of the RPC clients (outside the packet) */
void func_0010B5A8(void *p);
void func_0010B9F0(void *p);

/* ---------------------------------------------------------------------------------------------
 * Functions of this file, in address order
 * ------------------------------------------------------------------------------------------ */

int func_00109C58(ViBuf *vb, TimeStamp *ts);
int func_00109DC0(ViBuf *vb, TimeStamp *ts);
int func_00109EC0(ViBuf *vb, TimeStamp *ts);
int func_0010A050(VideoDec *vd, void *work, int work_size, u32 *data, u32 *tag, int size,
                  TimeStamp *ts, int n_ts);
void func_0010A150(VideoDec *vd, int ni, int np, int nb);
int func_0010A168(VideoDec *vd, int type, int ch, void *cb, void *data);
int func_0010A188(VideoDec *vd, void **p0, int *n0, void **p1, int *n1);
int func_0010A1A0(VideoDec *vd, int n);
void func_0010A1B8(VideoDec *vd);
int func_0010A1C0(VideoDec *vd);
int func_0010A1F8(VideoDec *vd);
int func_0010A208(VideoDec *vd);
int func_0010A210(VideoDec *vd, int state);
int func_0010A220(VideoDec *vd, long long pts, long long dts, u8 *start, int len);
int func_0010A258(VideoDec *vd);
int func_0010A270(VideoDec *vd);
int func_0010A2A8(VideoDec *vd);
int func_0010A378(VideoDec *vd);
int func_0010A3C0(VideoDec *vd);
void func_0010A430(VideoDec *vd);
int func_0010A538(VideoDec *vd);
int func_0010A840(void *mp, void *cbdata, void *data);
int func_0010A880(void *mp, void *cbdata, void *data);
int func_0010A8B8(void *mp, void *cbdata, void *data);
int func_0010A8E8(void *mp, void *cbdata, void *data);
int func_0010A918(void *mp, void *cbdata, void *data);
int func_0010A968(u8 *ring0, int n0, u8 *ring1, int n1, const u8 *src0, int len0,
                  const u8 *src1, int len1);
void func_0010AA98(ImgQueue *q, void **bufs, ImgItem *items, int size);
void func_0010AAD8(ImgQueue *q);
int func_0010AAE8(ImgQueue *q);
void func_0010AB00(ImgQueue *q);
void **func_0010AB70(ImgQueue *q);
int func_0010ABB0(ImgQueue *q);
ImgItem *func_0010ABC0(ImgQueue *q);
void func_0010AC28(ImgQueue *q);
void func_0010AC48(u32 *hdr, u32 w, u32 h);
void func_0010AD08(u32 *hdr, void *packet, u8 *image, int buf, int w, int h);
int func_0010AF70(int cause);
void func_0010B088(int field);
void func_0010B0D8(void);
int func_0010B0F0(int cause);
int func_0010B158(void);
int func_0010B198(int (*handler)(int), int before);
int func_0010B268(int id);
void func_0010B2E8(void *p);
int func_0010B328(int mode);
int func_0010B380(int mode, int fno, int size);
int func_0010B460(void);
int func_0010B530(void);
int func_0010B5B8(int mode);
int func_0010B610(int mode, int fno, int size);
int func_0010B6E0(int mode, u32 src, int a, u32 b, u32 c);
int func_0010B7B8(int mode, u32 src, int a, u32 b, u32 c);
int func_0010B890(int mode, int a, int b, int c, int d);
int func_0010B948(int mode, int a, int b);
int func_0010BA08(int mode);
int func_0010BA60(int mode, int fno, int size);
int func_0010BB48(const u8 *init);
int func_0010BD08(void);
int func_0010BD90(int mode);
int func_0010BDF0(int mode, int a, int b, int c);
int func_0010BE98(int mode);
int func_0010BEF0(int mode, int a, int b, int c, int d, int e, int f);
int func_0010BFC8(int mode, int a, int b);
int func_0010C060(int mode, u32 src, int a, int b, int c, int d, int e, u32 flags);
int func_0010C170(int mode);
int func_0010C1C8(int mode);
int func_0010C220(int mode);
int func_0010C278(int mode, int a);
int func_0010C2F8(int mode, int a, int b, int c);
int func_0010C3A0(int mode, int a);
int func_0010C420(int mode);

/* ---------------------------------------------------------------------------------------------
 * Video input buffer: time stamps
 * ------------------------------------------------------------------------------------------ */

/* 0x00109C58, 0x168 bytes. Trims the time stamps covered by the new data range `ts` (oldest
 * first): each covered entry loses the overlapping bytes, an emptied one is cleared and the
 * count drops. Always returns 0. */
int func_00109C58(ViBuf *vb, TimeStamp *ts)
{
    TimeStamp *arr = vb->ts;
    int n = vb->n_ts;
    int rd = (vb->wt_ts - vb->count_ts + n) % n;
    int size = vb->n << 11;
    int go = 1;
    int elen, tlen, used, start, cnt;
    TimeStamp *e;

    if (vb->count_ts <= 0)
        return 0;
    e = &arr[rd];
    elen = e->len;
    if (elen == 0)
        return 0;
    tlen = ts->len;
    if (tlen == 0)
        return 0;
    for (;;) {
        start = e->pos;
        used = ts->pos + tlen - start;
        if (elen < used)
            used = elen;
        if ((start + size - ts->pos) % size < tlen) {
            e->len = elen - used;
            e->pos = (start + used) % size;
            if (e->len == 0) {
                if (e->pts >= 0) {
                    e->len = 0;
                    e->pos = 0;
                    e->pts = -1;
                    e->dts = -1;
                }
                cnt = vb->count_ts - 1;
                if (cnt < 0)
                    cnt = 0;
                vb->count_ts = cnt;
            }
            n = vb->n_ts;
        } else {
            go = 0;
        }
        rd = (rd + 1) % n;
        if (!go)
            return 0;
        e = &arr[rd];
        elen = e->len;
        if (elen == 0)
            return 0;
        tlen = ts->len;
        if (tlen == 0)
            return 0;
    }
}

/* 0x00109DC0, 0xFC bytes. viBufPutTs?: adds a time stamp (when there is room): trims the older
 * ones it covers, stores it if it has a pts or a dts. Returns 1 when there was room, else 0. */
int func_00109DC0(ViBuf *vb, TimeStamp *ts)
{
    int ret = 0;
    TimeStamp *e;

    WaitSema(vb->sema);
    if (vb->count_ts < vb->n_ts) {
        func_00109C58(vb, ts);
        if (ts->pts >= 0 || ts->dts >= 0) {
            e = &vb->ts[vb->wt_ts];
            e->pos = ts->pos;
            e->pts = ts->pts;
            e->dts = ts->dts;
            e->len = ts->len;
            vb->count_ts++;
            vb->wt_ts = (vb->wt_ts + 1) % vb->n_ts;
        }
        ret = 1;
    }
    SignalSema(vb->sema);
    return ret;
}

/* 0x00109EC0, 0x190 bytes. viBufGetTs?: finds the time stamp of the data the IPU is reading now
 * (DMA channel 4 address minus the IPU FIFO contents plus the bit position), copies its pts/dts
 * into `ts` (else -1) and removes it. Returns 1. */
int func_00109EC0(ViBuf *vb, TimeStamp *ts)
{
    u32 madr = *(volatile u32 *)0x1000B410;      /* D4_MADR */
    u32 bp = *(volatile u32 *)0x10002020;        /* IPU_BP */
    u32 fifo, pos, size, rem;
    int found = 0;
    int cnt, n, base, i, idx, c;
    TimeStamp *arr, *e;

    WaitSema(vb->sema);
    fifo = (((bp >> 16) & 3) + ((bp & 0xF00) >> 8)) << 4;
    size = vb->n << 11;
    pos = madr - fifo + ((vb->env[7] & 0x7F) >> 3) + size - (u32)vb->data;
    ts->dts = -1;
    ts->pts = -1;
    rem = pos % size;
    cnt = vb->count_ts;
    if (cnt > 0) {
        n = vb->n_ts;
        arr = vb->ts;
        pos = rem + size;
        base = vb->wt_ts - cnt + n;
        i = 0;
        do {
            idx = (base + i) % n;
            i++;
            e = &arr[idx];
            if ((int)(pos - e->pos) % (int)size < e->len) {
                found = 1;
                ts->pts = e->pts;
                c = vb->count_ts;
                ts->dts = e->dts;
                vb->count_ts = c - (c < 2 ? c : 1);
                e->dts = -1;
                e->pts = -1;
            }
        } while (i < cnt && !found);
    }
    SignalSema(vb->sema);
    return 1;
}

/* ---------------------------------------------------------------------------------------------
 * Decoder wrapper
 * ------------------------------------------------------------------------------------------ */

/* 0x0010A050, 0x100 bytes. videoDecCreate?: creates the sceMpeg decoder, adds the callbacks
 * (types 0, 1, 2, 3 and 5), state 0, creates the input buffer. Returns 1. */
int func_0010A050(VideoDec *vd, void *work, int work_size, u32 *data, u32 *tag, int size,
                  TimeStamp *ts, int n_ts)
{
    func_0013BCC8(vd, work, work_size);
    func_0013CAE0(vd, 0, func_0010A840, 0);
    func_0013CAE0(vd, 1, func_0010A880, 0);
    func_0013CAE0(vd, 2, func_0010A8B8, 0);
    func_0013CAE0(vd, 3, func_0010A8E8, 0);
    func_0013CAE0(vd, 5, func_0010A918, 0);
    func_0010A1B8(vd);
    func_001091F8(&vd->vibuf, data, tag, size, ts, n_ts);
    return 1;
}

/* 0x0010A150, 0x14 bytes. videoDecSetDecodeMode?: passes on to sceMpegSetDecodeMode. */
void func_0010A150(VideoDec *vd, int ni, int np, int nb)
{
    func_0013CAA8(vd, ni, np, nb);
}

/* 0x0010A168, 0x20 bytes, matching. videoDecSetStream?: passes its arguments on to 0x00140F60, returns 1. */
int func_0010A168(VideoDec *vd, int type, int ch, void *cb, void *data)
{
    func_00140F60(vd, type, ch, cb, data);
    return 1;
}

/* 0x0010A188, 0x18 bytes. videoDecBeginPut?: the free areas of the input buffer. */
int func_0010A188(VideoDec *vd, void **p0, int *n0, void **p1, int *n1)
{
    return func_001093B0(&vd->vibuf, p0, n0, p1, n1);
}

/* 0x0010A1A0, 0x18 bytes. videoDecEndPut?: commits n bytes to the input buffer. */
int func_0010A1A0(VideoDec *vd, int n)
{
    return func_001094A0(&vd->vibuf, n);
}

/* 0x0010A1B8, 0x8 bytes, matching. Sets the decoder state to 0 (running). */
void func_0010A1B8(VideoDec *vd)
{
    vd->state = 0;
}

/* 0x0010A1C0, 0x34 bytes. videoDecDelete?: deletes the input buffer and the decoder, returns 1. */
int func_0010A1C0(VideoDec *vd)
{
    func_00109B20(&vd->vibuf);
    func_0013C920(vd);
    return 1;
}

/* 0x0010A1F8, 0xC bytes, matching. videoDecAbort?: state 1 (stop asked), returns 1. */
int func_0010A1F8(VideoDec *vd)
{
    vd->state = 1;
    return 1;
}

/* 0x0010A208, 0x8 bytes, matching. The decoder state. */
int func_0010A208(VideoDec *vd)
{
    return vd->state;
}

/* 0x0010A210, 0xC bytes, matching. Sets the decoder state, returns the old one. */
int func_0010A210(VideoDec *vd, int state)
{
    int old = vd->state;

    vd->state = state;
    return old;
}

/* 0x0010A220, 0x38 bytes. videoDecPutTs?: adds a time stamp for the data at `start` (made
 * relative to the input ring). */
int func_0010A220(VideoDec *vd, long long pts, long long dts, u8 *start, int len)
{
    TimeStamp ts;

    ts.pts = pts;
    ts.dts = dts;
    ts.pos = (int)(start - (u8 *)vd->vibuf.data);
    ts.len = len;
    return func_00109DC0(&vd->vibuf, &ts);
}

/* 0x0010A258, 0x18 bytes. Passes on to 0x00109BB8 for the input buffer. */
int func_0010A258(VideoDec *vd)
{
    return func_00109BB8(&vd->vibuf);
}

/* 0x0010A270, 0x34 bytes. videoDecInputSpaceSize?: free bytes of the input buffer (both areas). */
int func_0010A270(VideoDec *vd)
{
    void *p0, *p1;
    int n0, n1;

    func_0010A188(vd, &p0, &n0, &p1, &n1);
    return n0 + n1;
}

/* 0x0010A2A8, 0xCC bytes. videoDecPutEndCode?: writes the sequence end code into the input
 * buffer (uncached), flushes it, state 0 -> 2. Returns 0 when there is no room, else 1. */
int func_0010A2A8(VideoDec *vd)
{
    u8 code[4];
    void *p0, *p1;
    int n0, n1, n;

    code[0] = g_0045CC20[0];
    code[1] = g_0045CC20[1];
    code[2] = g_0045CC20[2];
    code[3] = g_0045CC20[3];
    func_0010A188(vd, &p0, &n0, &p1, &n1);
    if (n0 + n1 < 4)
        return 0;
    n = func_0010A968((u8 *)(((u32)p0 & 0x0FFFFFFF) | 0x20000000), n0,
                      (u8 *)(((u32)p1 & 0x0FFFFFFF) | 0x20000000), n1, code, 4, 0, 0);
    func_0010A1A0(vd, n);
    func_00109C08(&vd->vibuf);
    if (vd->state == 0)
        vd->state = 2;
    return 1;
}

/* 0x0010A378, 0x48 bytes. True when 0x00109BB8 gives 0 for the input buffer and the decoder's
 * reference buffers are empty. */
int func_0010A378(VideoDec *vd)
{
    int r = 0;

    if (func_0010A258(vd) == 0)
        r = func_0013CA98(vd) != 0;
    return r;
}

/* 0x0010A3C0, 0x70 bytes. videoDecMain?: resets the input buffer and the picture queue, decodes
 * the whole stream, waits for the queue to drain, state 3. Returns the old state. */
int func_0010A3C0(VideoDec *vd)
{
    func_00109270(&vd->vibuf);
    func_0010AAD8(CTX_Q);
    func_0010A538(vd);
    while (((volatile ImgQueue *)CTX_Q)->count != 0)
        ;
    return func_0010A210(vd, 3);
}

/* 0x0010A430, 0x108 bytes. On the first picture: computes the upload rectangle, gives it to the
 * header callback, then builds the upload DMA chains of every queue slot for both display
 * buffers. */
void func_0010A430(VideoDec *vd)
{
    u32 hdr[8];
    ImgQueue *q;
    int i, j;

    func_0010AC48(hdr, vd->width, vd->height);
    if (g_00400C78.on_header != 0)
        g_00400C78.on_header(hdr);
    for (i = 0; i < CTX_Q->size; i++) {
        for (j = 0; j < 2; j++) {
            q = CTX_Q;
            func_0010AD08(hdr, q->items[i].packet[j], (u8 *)q->bufs[i], j, vd->width,
                          vd->height);
        }
    }
}

/* 0x0010A538, 0x304 bytes. The decode loop: takes a free picture slot, decodes a picture into
 * it (an error stops the decoder and sets the context status -1), queues it, waits for the
 * previous picture's vblank, then starts the GIF DMA of the upload chain and calls the frame
 * callback. Stops at the stream end or when asked (then returns -1, else 1); waits for the last
 * picture to be shown. */
int func_0010A538(VideoDec *vd)
{
    MovieParams *prm = &g_00400C78;
    int ret = 1;
    void **slot;
    int r, st;

    while (func_0013CA88(vd) == 0) {
        if (func_0010A208(vd) == 1) {
            ret = -1;
            break;
        }
        while ((slot = func_0010AB70(CTX_Q)) == 0)
            func_00107B28();
        r = func_0013C968(vd, *slot, (((prm->width >> 4) * prm->height) >> 4));
        if (r < 0) {
            func_0010A1F8(CTX_VD);
            CTX_STATUS = -1;
        } else {
            if (vd->frameCount == 0) {
                func_0010A430(vd);
                if (vd->frameCount == 0)
                    func_00107B48(0x20);
            }
            func_0010AB00(CTX_Q);
            if (CTX_FRAME_READY != 0) {
                while (CTX_VBLANK_ON == 0)
                    func_00107B28();
                while (CTX_FRAME_READY != 0)
                    ;
            }
            func_001265F0(0, 0);
            *(volatile u32 *)0x1000A030 =                          /* D2_TADR */
                (u32)CTX_Q->items[0].packet[g_00400CD0[0]] & 0x0FFFFFFF;
            *(volatile u32 *)0x1000A020 = 0;                       /* D2_QWC */
            *(volatile u32 *)0x1000A000 = 0x105;                   /* D2_CHCR: chain, start */
            if (prm->on_frame != 0)
                prm->on_frame(vd->frameCount);
            func_001265F0(0, 0);
            CTX_Q->items[0].state = 0;
            CTX_FRAME_READY = 1;
            func_0010AC28(CTX_Q);
        }
        func_00107B28();
    }
    if (CTX_FRAME_READY != 0) {
        st = func_0010A208(vd);
        if (st == 0 || st == 2) {
            while (CTX_VBLANK_ON == 0)
                ;
            while (CTX_FRAME_READY != 0)
                ;
        }
    }
    func_0013CA08(vd);
    return ret;
}

/* ---------------------------------------------------------------------------------------------
 * sceMpeg callbacks of the player's decoder (context + 0x91158)
 * ------------------------------------------------------------------------------------------ */

/* 0x0010A840, 0x40 bytes. Error callback: stops the decoder, context status -1. */
int func_0010A840(void *mp, void *cbdata, void *data)
{
    func_0010A1F8(CTX_VD);
    CTX_STATUS = -1;
    return 1;
}

/* 0x0010A880, 0x34 bytes. Callback type 1: yields, then 0x001094F0 on the input buffer. */
int func_0010A880(void *mp, void *cbdata, void *data)
{
    func_00107B28();
    func_001094F0(&CTX_VD->vibuf);
    return 1;
}

/* 0x0010A8B8, 0x2C bytes. Callback type 2: 0x001096F0 on the input buffer. */
int func_0010A8B8(void *mp, void *cbdata, void *data)
{
    func_001096F0(&CTX_VD->vibuf);
    return 1;
}

/* 0x0010A8E8, 0x2C bytes. Callback type 3: 0x001097F8 on the input buffer. */
int func_0010A8E8(void *mp, void *cbdata, void *data)
{
    func_001097F8(&CTX_VD->vibuf);
    return 1;
}

/* 0x0010A918, 0x4C bytes. Time stamp callback: the pts and dts of the data being decoded go to
 * the callback data (+8, +0x10). */
int func_0010A918(void *mp, void *cbdata, void *data)
{
    TimeStamp ts;

    func_00109EC0(&CTX_VD->vibuf, &ts);
    *(long long *)((u8 *)cbdata + 8) = ts.pts;
    *(long long *)((u8 *)cbdata + 16) = ts.dts;
    return 1;
}

/* 0x0010A968, 0x12C bytes. Copies len0 bytes of src0 then len1 bytes of src1 into a ring area
 * made of two parts (ring0/n0, then ring1/n1). Returns len0 + len1, or 0 when it does not fit. */
int func_0010A968(u8 *ring0, int n0, u8 *ring1, int n1, const u8 *src0, int len0,
                  const u8 *src1, int len1)
{
    int total = len0 + len1;
    int left;

    if (n0 + n1 < total)
        return 0;
    if (len0 < n0) {
        left = n0 - len0;
        if (len1 < left) {
            func_0011EB80(ring0, src0, len0);
            func_0011EB80(ring0 + len0, src1, len1);
        } else {
            func_0011EB80(ring0, src0, len0);
            func_0011EB80(ring0 + len0, src1, left);
            func_0011EB80(ring1, src1 + left, len1 - left);
        }
    } else {
        func_0011EB80(ring0, src0, n0);
        func_0011EB80(ring1, src0 + n0, len0 - n0);
        func_0011EB80(ring1 + len0 - n0, src1, len1);
    }
    return total;
}

/* ---------------------------------------------------------------------------------------------
 * Decoded picture queue
 * ------------------------------------------------------------------------------------------ */

/* 0x0010AA98, 0x3C bytes. Sets up the queue: buffers, slots (all states 0), size. */
void func_0010AA98(ImgQueue *q, void **bufs, ImgItem *items, int size)
{
    q->count = 0;
    q->bufs = bufs;
    q->wp = 0;
    q->items = items;
    q->size = size;
    while (size > 0) {
        size--;
        items->state = 0;
        items++;
    }
}

/* 0x0010AAD8, 0xC bytes, matching. Empties the queue. */
void func_0010AAD8(ImgQueue *q)
{
    q->count = 0;
    q->wp = 0;
}

/* 0x0010AAE8, 0x14 bytes. True when the queue is full. */
int func_0010AAE8(ImgQueue *q)
{
    return q->count == q->size;
}

/* 0x0010AB00, 0x70 bytes. Queues the slot at the write index (state 2), interrupts off. */
void func_0010AB00(ImgQueue *q)
{
    func_00131EA0();
    q->items[q->wp].state = 2;
    q->count++;
    q->wp = (q->wp + 1) % q->size;
    func_00131EF0();
}

/* 0x0010AB70, 0x3C bytes. The buffer entry of the write index, or 0 when the queue is full. */
void **func_0010AB70(ImgQueue *q)
{
    if (func_0010AAE8(q))
        return 0;
    return &q->bufs[q->wp];
}

/* 0x0010ABB0, 0xC bytes. True when the queue is empty. */
int func_0010ABB0(ImgQueue *q)
{
    return q->count == 0;
}

/* 0x0010ABC0, 0x64 bytes. The oldest queued slot, or 0 when the queue is empty. */
ImgItem *func_0010ABC0(ImgQueue *q)
{
    if (func_0010ABB0(q))
        return 0;
    return &q->items[(q->wp - q->count + q->size) % q->size];
}

/* 0x0010AC28, 0x20 bytes. Removes the oldest slot (count - 1 when not empty). */
void func_0010AC28(ImgQueue *q)
{
    if (q->count > 0)
        q->count--;
}

/* ---------------------------------------------------------------------------------------------
 * Picture upload
 * ------------------------------------------------------------------------------------------ */

/* 0x0010AC48, 0xC0 bytes. The upload rectangle in macroblocks of a w x h picture on the
 * screen of the parameter block: hdr[0..1] picture size, hdr[2..3] blocks drawn, hdr[4..5]
 * first source block (picture larger than the screen), hdr[6..7] screen offset in pixels
 * (picture smaller: centred). */
void func_0010AC48(u32 *hdr, u32 w, u32 h)
{
    MovieParams *prm = &g_00400C78;
    u32 mbw = w >> 4, mbh = h >> 4;
    u32 sw = prm->screen_w >> 4;
    u32 sh = prm->screen_h >> 4;

    hdr[2] = mbw;
    hdr[3] = mbh;
    hdr[0] = mbw;
    hdr[1] = mbh;
    hdr[7] = 0;
    hdr[6] = 0;
    hdr[5] = 0;
    hdr[4] = 0;
    if (prm->screen_w < w) {
        hdr[4] = (mbw - sw) >> 1;
        hdr[2] = sw;
    } else {
        hdr[6] = (sw - mbw) >> 1;
    }
    if (prm->screen_h < h) {
        hdr[5] = (mbh - sh) >> 1;
        hdr[3] = sh;
    } else {
        hdr[7] = (sh - mbh) >> 1;
    }
    hdr[6] <<= 4;
    hdr[7] <<= 4;
}

/* 0x0010AD08, 0x264 bytes. Builds the DMA chain (written uncached at `packet`) uploading a
 * decoded picture (RGB32 macroblocks of 1 KB, stored column by column) to display buffer
 * `buf`: BITBLTBUF + TRXREG 16x16, then per drawn block TRXPOS + TRXDIR + an IMAGE GIF tag and
 * a DMA ref to the block (EOP on the last one), then a DMA end tag. */
void func_0010AD08(u32 *hdr, void *packet, u8 *image, int buf, int w, int h)
{
    MovieParams *prm = &g_00400C78;
    u64 *pk = (u64 *)(((u32)packet & 0x0FFFFFFF) | 0x20000000);
    int mbh = h / 16;
    u32 cols, rows, x, y;
    u64 dsax, last;
    u32 dsay;
    int skip;

    *pk++ = 0x10000003;                                   /* DMA cnt, 3 qwords */
    *pk++ = 0;
    *pk++ = 0x1000000000000002ULL;                        /* GIF tag A+D, 2 regs */
    *pk++ = 0xE;
    *pk++ = ((u64)prm->fbp[buf] << 32) | ((u64)prm->fbw << 48);
    *pk++ = 0x50;                                         /* BITBLTBUF */
    *pk++ = 0x0000001000000010ULL;
    *pk++ = 0x52;                                         /* TRXREG 16 x 16 */
    image += (hdr[4] * mbh + hdr[5]) << 10;
    cols = hdr[2];
    if (cols != 0) {
        rows = hdr[3];
        skip = (mbh - (int)rows) << 10;
        for (x = 0; x < cols; x++) {
            if (rows != 0) {
                dsax = (u64)(x * 16 + hdr[6]) << 32;
                dsay = hdr[7];
                for (y = 0; y < rows; y++) {
                    last = 0;
                    if (x == cols - 1)
                        last = (y == rows - 1);
                    *pk++ = 0x10000004;                   /* DMA cnt, 4 qwords */
                    *pk++ = 0;
                    *pk++ = 0x1000000000000002ULL;
                    *pk++ = 0xE;
                    *pk++ = dsax | ((u64)dsay << 48);
                    *pk++ = 0x51;                         /* TRXPOS */
                    dsay += 16;
                    *pk++ = 0;
                    *pk++ = 0x53;                         /* TRXDIR host -> local */
                    *pk++ = (last << 15) | 0x0800000000000040ULL;   /* IMAGE, 64 qwords */
                    *pk++ = 0;
                    *pk++ = ((u64)((u32)image & 0x0FFFFFFF) << 32) | 0x30000040;  /* DMA ref */
                    image += 0x400;
                    *pk++ = 0;
                }
            }
            image += skip;
        }
    }
    pk[1] = 0;
    pk[0] = 0x70000000;                                   /* DMA end */
}

/* 0x0010AF70, 0x114 bytes. The vblank pacing handler: while running, counts vblanks; once a
 * picture is waiting and frame_div vblanks went by (more = one more dropped), flips the display
 * buffer index and calls the vblank callback with it, keeps the count, clears the wait.
 * Returns the parameter block's handler result. */
int func_0010AF70(int cause)
{
    MovieParams *prm = &g_00400C78;
    int div = prm->frame_div;

    if (CTX_VBLANK_ON != 0) {
        CTX_VBLANK_COUNT++;
        if (CTX_FRAME_READY != 0 && CTX_VBLANK_COUNT >= div) {
            if (div < CTX_VBLANK_COUNT)
                g_00400CD0[1]++;
            if (prm->on_vblank != 0) {
                g_00400CD0[0] ^= 1;
                prm->on_vblank(g_00400CD0[0]);
            }
            g_00400CD0[2] = CTX_VBLANK_COUNT;
            CTX_VBLANK_COUNT = 0;
            CTX_FRAME_READY = 0;
        }
    }
    return g_00400C78.irq_result;
}

/* 0x0010B088, 0x4C bytes. Waits for the field to change from `field`, then starts the vblank
 * pacing (count 0). */
void func_0010B088(int field)
{
    while (func_00126558(0) == field)
        ;
    CTX_VBLANK_COUNT = 0;
    CTX_VBLANK_ON = 1;
}

/* 0x0010B0D8, 0x14 bytes. Stops the vblank pacing. */
void func_0010B0D8(void)
{
    CTX_VBLANK_ON = 0;
}

/* ---------------------------------------------------------------------------------------------
 * Vblank handler list
 * ------------------------------------------------------------------------------------------ */

/* 0x0010B0F0, 0x64 bytes. The installed interrupt handler: calls the listed handlers in order
 * until one returns -1, then re-enables interrupts. Returns the last result (0 if none). */
int func_0010B0F0(int cause)
{
    IntcNode *n = g_00560830;
    int r = 0;

    while (n != 0) {
        r = n->fn(cause);
        if (r == -1)
            break;
        n = n->next;
    }
    __asm__ volatile("sync.l");
    __asm__ volatile("ei");
    return r;
}

/* 0x0010B158, 0x40 bytes. Clears the handler list and its nodes, installs 0x0010B0F0.
 * Returns 0. */
int func_0010B158(void)
{
    g_00560830 = 0;
    func_0011ED38(g_00560840, 0, 0x78);
    func_00126C70(func_0010B0F0);
    return 0;
}

/* 0x0010B198, 0xCC bytes. Adds a handler: takes a free node (id = its index + 1); inserted at
 * the head when `before` is 0, before the node with id `before`, or at the end when `before` is
 * -1. Returns the new id, or -1 (no free node, `before` not found). */
int func_0010B198(int (*handler)(int), int before)
{
    IntcNode *node = g_00560840;
    IntcNode **link;
    IntcNode *n;
    int id;

    for (id = 1; node->id != 0; node++) {
        id++;
        if (id >= 11)
            return -1;
    }
    link = &g_00560830;
    if (before != 0) {
        n = *link;
        while (n != 0 && n->id != before) {
            link = &n->next;
            n = *link;
        }
        if (n == 0 && before != -1)
            return -1;
    }
    func_00131EA0();
    node->fn = handler;
    node->id = id;
    node->next = *link;
    *link = node;
    func_00131EF0();
    return id;
}

/* 0x0010B268, 0x7C bytes. Removes the handler with this id (node cleared). Returns 0, or -1
 * when not found. */
int func_0010B268(int id)
{
    IntcNode **link = &g_00560830;
    IntcNode *n = *link;

    while (n != 0) {
        if (n->id == id) {
            func_00131EA0();
            *link = n->next;
            n->fn = 0;
            n->id = 0;
            n->next = 0;
            func_00131EF0();
            return 0;
        }
        link = &n->next;
        n = n->next;
    }
    return -1;
}

/* ---------------------------------------------------------------------------------------------
 * Sound driver RPC clients
 * ------------------------------------------------------------------------------------------ */

/* Busy wait between two bind attempts. */
static void rpc_delay(void)
{
    volatile int i;

    for (i = 0x10000; i != 0; i -= 0x20)
        ;
}

/* 0x0010B2E8, 0x40 bytes. RPC end callback: does the pending copy of 0x00400CE0, if any. */
void func_0010B2E8(void *p)
{
    if (g_00400CE0.dst != 0) {
        func_0011EB80(g_00400CE0.dst, g_00400CE0.src, g_00400CE0.size);
        g_00400CE0.dst = 0;
    }
}

/* 0x0010B328, 0x54 bytes. Waits (mode bit 0) or polls for the 0x560D00 client to be idle.
 * Returns 0 when idle, -1 when busy and not waiting, -10 when the stream client is not bound. */
int func_0010B328(int mode)
{
    if (g_0045CC40 == 0)
        return -10;
    while (func_0012BF28(g_00560D00) != 0) {
        if ((mode & 1) == 0)
            return -1;
    }
    return 0;
}

/* 0x0010B380, 0xDC bytes. Calls function `fno` of the 0x560D00 client (send 0x5608C0, size
 * bytes; answer 4 bytes at 0x560AC0; end callback 0x0010B2E8 when a copy is pending). Blocking
 * when mode & 3 == 1 (returns the answer), else returns 0; -99 when the call fails. */
int func_0010B380(int mode, int fno, int size)
{
    int r = func_0010B328(mode);

    mode &= 3;
    if (r != 0)
        return r;
    if (func_0012BD28(g_00560D00, fno, mode != 1, g_005608C0, size, g_00560AC0, 4,
                      g_00400CE0.dst != 0 ? func_0010B2E8 : 0, g_00560AC0) != 0) {
        g_00560AC0[0] = -99;
        return -99;
    }
    if (mode == 1)
        return g_00560AC0[0];
    return 0;
}

/* 0x0010B460, 0xCC bytes. Binds the 0x560D28 client (server 0x4B534E45, retried until the
 * server answers), creates its two lock semaphores, clears the pending copy. Returns 0, or -99
 * when the bind fails. */
int func_0010B460(void)
{
    EeSema s;

    func_0012B3A0(0);
    for (;;) {
        if (func_0012BB48(g_00560D28, 0x4B534E45, 0) < 0)
            return -99;
        if (SIF_SERVE(g_00560D28) != 0)
            break;
        rpc_delay();
    }
    s.init_count = 1;
    s.max_count = 1;
    s.option = 0;
    g_0045CC24 = CreateSema(&s);
    g_0045CC28 = CreateSema(&s);
    g_00400CE0.dst = 0;
    return 0;
}

/* 0x0010B530, 0x74 bytes. Shuts the 0x560D28 client down: 0x0010D1E0, 0x00112170, then takes
 * and deletes both semaphores (waiting for the client in between). Returns 0, or -10 when the
 * stream client is not bound. */
int func_0010B530(void)
{
    if (g_0045CC40 == 0)
        return -10;
    func_0010D1E0();
    func_00112170();
    func_0010CFC8(g_0045CC28, 1);
    DeleteSema(g_0045CC28);
    g_0045CC28 = -1;
    func_0010B5B8(1);
    func_0010CFC8(g_0045CC24, 1);
    DeleteSema(g_0045CC24);
    g_0045CC24 = -1;
    return 0;
}

/* 0x0010B5B8, 0x54 bytes. Waits (mode bit 0) or polls for the 0x560D28 client to be idle
 * (0, -1 busy, -10 not bound). */
int func_0010B5B8(int mode)
{
    if (g_0045CC40 == 0)
        return -10;
    while (func_0012BF28(g_00560D28) != 0) {
        if ((mode & 1) == 0)
            return -1;
    }
    return 0;
}

/* 0x0010B610, 0xCC bytes. Calls function `fno` of the 0x560D28 client (buffer 0x560CC0 both
 * ways, answer 4 bytes; non-waiting calls store the answer through end callback 0x0010B5A8).
 * Blocking when mode & 3 == 1: returns the answer (also kept in g_0045CC2C); else 0; -99 when
 * the call fails. */
int func_0010B610(int mode, int fno, int size)
{
    int r = func_0010B5B8(mode);
    int m = mode & 3;

    if (r != 0)
        return r;
    g_0045CC2C = -1;
    if (func_0012BD28(g_00560D28, fno, m != 1, g_00560CC0, size, g_00560CC0, 4,
                      (mode & 1) == 0 ? func_0010B5A8 : 0, g_00560CC0) != 0) {
        g_0045CC2C = -99;
        g_00560CC0[0] = -99;
        return g_0045CC2C;
    }
    if (m != 1)
        return 0;
    g_0045CC2C = g_00560CC0[0];
    return g_0045CC2C;
}

/* 0x0010B6E0, 0xD4 bytes. Sound driver command 0x12 (with bit 31 of `src`): three words and a
 * name copied from `src` (up to 0x34 bytes). Under semaphore B. Returns the call result, -2
 * when the name copy fails. */
int func_0010B6E0(int mode, u32 src, int a, u32 b, u32 c)
{
    int r = func_0010CFC8(g_0045CC28, mode);
    int len;

    if (r != 0)
        return r;
    r = func_0010B5B8(mode);
    if (r == 0) {
        g_00560CC0[0] = a;
        g_00560CC0[1] = b;
        g_00560CC0[2] = c;
        r = -2;
        len = func_0010D028(src, &g_00560CC0[3], 0x34);
        if (len >= 0)
            r = func_0010B610(mode, (src & 0x80000000) | 0x12, len + 0xC);
    }
    SignalSema(g_0045CC28);
    return r;
}

/* 0x0010B7B8, 0xD4 bytes. Same as 0x0010B6E0 with command 0x13. */
int func_0010B7B8(int mode, u32 src, int a, u32 b, u32 c)
{
    int r = func_0010CFC8(g_0045CC28, mode);
    int len;

    if (r != 0)
        return r;
    r = func_0010B5B8(mode);
    if (r == 0) {
        g_00560CC0[0] = a;
        g_00560CC0[1] = b;
        g_00560CC0[2] = c;
        r = -2;
        len = func_0010D028(src, &g_00560CC0[3], 0x34);
        if (len >= 0)
            r = func_0010B610(mode, (src & 0x80000000) | 0x13, len + 0xC);
    }
    SignalSema(g_0045CC28);
    return r;
}

/* 0x0010B890, 0xB4 bytes. Sound driver command 0x14 with four words. Under semaphore B. */
int func_0010B890(int mode, int a, int b, int c, int d)
{
    int r = func_0010CFC8(g_0045CC28, mode);

    if (r != 0)
        return r;
    r = func_0010B5B8(mode);
    if (r == 0) {
        g_00560CC0[3] = d;
        g_00560CC0[0] = a;
        g_00560CC0[1] = b;
        g_00560CC0[2] = c;
        r = func_0010B610(mode, 0x14, 0x10);
    }
    SignalSema(g_0045CC28);
    return r;
}

/* 0x0010B948, 0x94 bytes. Sound driver command 0x15 with two bytes. Under semaphore B. */
int func_0010B948(int mode, int a, int b)
{
    int r;

    a &= 0xFF;
    b &= 0xFF;
    r = func_0010CFC8(g_0045CC28, mode);
    if (r != 0)
        return r;
    r = func_0010B5B8(mode);
    if (r == 0) {
        g_00560CC0[1] = b;
        g_00560CC0[0] = a;
        r = func_0010B610(mode, 0x15, 8);
    }
    SignalSema(g_0045CC28);
    return r;
}

/* 0x0010BA08, 0x54 bytes. Waits (mode bit 0) or polls for the stream client 0x560E80 to be idle
 * (0, -1 busy, -10 not bound). */
int func_0010BA08(int mode)
{
    if (g_0045CC40 == 0)
        return -10;
    while (func_0012BF28(g_00560E80) != 0) {
        if ((mode & 1) == 0)
            return -1;
    }
    return 0;
}

/* 0x0010BA60, 0xE8 bytes. Calls function `fno` of the stream client (send 0x560D80, answer
 * 0x20 bytes at 0x560E00, end callback 0x0010B9F0 sets the done flag; command 0x96 marks a
 * start as pending). Blocking when mode & 3 == 1: returns the first answer word; else 0; -99
 * when the call fails (done flag set). */
int func_0010BA60(int mode, int fno, int size)
{
    int r = func_0010BA08(mode);
    int m = mode & 3;

    if (r != 0)
        return r;
    g_0045CC38 = 0;
    if ((fno & 0xFF) == 0x96)
        g_0045CC3C = 1;
    if (func_0012BD28(g_00560E80, fno, m != 1, g_00560D80, size, g_00560E00, 0x20,
                      func_0010B9F0, &g_00560E00[1]) != 0) {
        g_00560E00[0] = -99;
        g_0045CC38 = 1;
        g_0045CC3C = 0;
        return -99;
    }
    if (m == 1)
        return g_00560E00[0];
    return 0;
}

/* 0x0010BB48, 0x1BC bytes. Starts the stream clients (once): binds servers 0x4B534E47 and
 * 0x4B534E48 (retried until they answer), clears SIF registers 0x18 and 0x19, flushes the
 * cache, creates the two semaphores, sends command 0x90 with 20 bytes from `init`. Returns the
 * call result (0 when already bound, -99 when a bind fails). */
int func_0010BB48(const u8 *init)
{
    EeSema s;
    int r, i;

    if (g_0045CC40 != 0)
        return 0;
    func_0012B3A0(0);
    for (;;) {
        if (func_0012BB48(g_00560E80, 0x4B534E47, 0) < 0)
            return -99;
        if (SIF_SERVE(g_00560E80) != 0)
            break;
        rpc_delay();
    }
    for (;;) {
        if (func_0012BB48(g_00560EA8, 0x4B534E48, 0) < 0)
            return -99;
        if (SIF_SERVE(g_00560EA8) != 0)
            break;
        rpc_delay();
    }
    func_0012AC10(0x18, 0);
    func_0012AC10(0x19, 0);
    FlushCache(0);
    s.max_count = 1;
    s.init_count = 1;
    s.option = 0;
    g_0045CC30 = CreateSema(&s);
    g_0045CC34 = CreateSema(&s);
    g_0045CC40 = 1;
    func_0010CFC8(g_0045CC30, 1);
    for (i = 0; i < 20; i++)
        ((u8 *)g_00560D80)[i] = init[i];
    r = func_0010BA60(1, 0x90, 0x14);
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010BD08, 0x88 bytes. Stops the stream clients: deletes the second semaphore, 0x0010C9E8(1),
 * sends command 0x91, unbound, deletes the first semaphore. Returns the call result (-10 when
 * not bound). */
int func_0010BD08(void)
{
    int r;

    if (g_0045CC40 == 0)
        return -10;
    func_0010CFC8(g_0045CC34, 1);
    DeleteSema(g_0045CC34);
    g_0045CC34 = -1;
    func_0010C9E8(1);
    func_0010CFC8(g_0045CC30, 1);
    r = func_0010BA60(1, 0x91, 0);
    g_0045CC40 = 0;
    DeleteSema(g_0045CC30);
    g_0045CC30 = -1;
    return r;
}

/* 0x0010BD90, 0x5C bytes. The first answer word of the last stream call once the client is idle
 * (waits when mode & 3 == 1), else the idle check result. Under the stream semaphore. */
int func_0010BD90(int mode)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA08((mode & 3) == 1);
    if (r == 0)
        r = g_00560E00[0];
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010BDF0, 0xA4 bytes. Stream command 0x92 with three words. */
int func_0010BDF0(int mode, int a, int b, int c)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[2] = c;
        g_00560D80[0] = a;
        g_00560D80[1] = b;
        r = func_0010BA60(mode, 0x92, 0xC);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010BE98, 0x54 bytes. Stream command 0x93 (no data). */
int func_0010BE98(int mode)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x93, 0);
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010BEF0, 0xD4 bytes. Stream command 0x94 with six words. */
int func_0010BEF0(int mode, int a, int b, int c, int d, int e, int f)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[5] = f;
        g_00560D80[0] = a;
        g_00560D80[1] = b;
        g_00560D80[2] = c;
        g_00560D80[3] = d;
        g_00560D80[4] = e;
        r = func_0010BA60(mode, 0x94, 0x18);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010BFC8, 0x94 bytes. Stream command 0x95 with two bytes. */
int func_0010BFC8(int mode, int a, int b)
{
    int r;

    a &= 0xFF;
    b &= 0xFF;
    r = func_0010CFC8(g_0045CC30, mode);
    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[1] = b;
        g_00560D80[0] = a;
        r = func_0010BA60(mode, 0x95, 8);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C060, 0x10C bytes. Stream command 0x96 (start): five words and a name copied from `src`
 * (up to 0x6C bytes); the command word keeps the upper bits of `flags` and bit 31 of `src`.
 * Returns the call result, -2 when the name copy fails. */
int func_0010C060(int mode, u32 src, int a, int b, int c, int d, int e, u32 flags)
{
    int r = func_0010CFC8(g_0045CC30, mode);
    int len;

    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[0] = b;
        g_00560D80[1] = c;
        g_00560D80[2] = d;
        g_00560D80[3] = e;
        g_00560D80[4] = a;
        r = -2;
        len = func_0010D028(src, &g_00560D80[5], 0x6C);
        if (len >= 0)
            r = func_0010BA60(mode, (flags & ~0xFFu) | (src & 0x80000000) | 0x96, len + 0x14);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C170, 0x54 bytes. Stream command 0x97 (no data). */
int func_0010C170(int mode)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x97, 0);
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C1C8, 0x54 bytes. Stream command 0x98 (no data). */
int func_0010C1C8(int mode)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x98, 0);
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C220, 0x54 bytes. Stream command 0x99 (no data). */
int func_0010C220(int mode)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x99, 0);
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C278, 0x80 bytes. Stream command 0x9A with one word. */
int func_0010C278(int mode, int a)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[0] = a;
        r = func_0010BA60(mode, 0x9A, 4);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C2F8, 0xA4 bytes. Stream command 0x9B with three words. */
int func_0010C2F8(int mode, int a, int b, int c)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[2] = c;
        g_00560D80[0] = a;
        g_00560D80[1] = b;
        r = func_0010BA60(mode, 0x9B, 0xC);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C3A0, 0x80 bytes. Stream command 0x9C with one word. */
int func_0010C3A0(int mode, int a)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA08(mode);
    if (r == 0) {
        g_00560D80[0] = a;
        r = func_0010BA60(mode, 0x9C, 4);
    }
    SignalSema(g_0045CC30);
    return r;
}

/* 0x0010C420, 0x54 bytes. Stream command 0x9D (no data). */
int func_0010C420(int mode)
{
    int r = func_0010CFC8(g_0045CC30, mode);

    if (r != 0)
        return r;
    r = func_0010BA60(mode, 0x9D, 0);
    SignalSema(g_0045CC30);
    return r;
}

#endif /* SW2E_PC */
