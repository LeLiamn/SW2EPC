/*
 * libmpeg_slice.c - libmpeg (sceMpeg) decoder core: slices, macroblock headers, motion vectors
 * through the IPU (VDEC/FDEC/BDEC), motion compensation lists and the frame buffer set-up.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * `mp` is the decoder's internal object (pointer at +0x40 of the sceMpeg structure). Fields
 * used here (names are hypotheses):
 *   +0x10C/+0x110/+0x114 frame buffers, +0x118 work heap, +0x12C error flag,
 *   +0x134/+0x138 picture width/height, +0x13C/+0x140 width/height in macroblocks,
 *   +0x14C progressive sequence?, +0x160 picture coding type (1 I, 2 P, 3 B),
 *   +0x164/+0x168 MPEG-1 full_pel/f_code forward, +0x16C/+0x170 backward,
 *   +0x174..+0x180 MPEG-2 f_code[2][2], +0x184 picture structure (3 = frame),
 *   +0x18C frame_pred_frame_dct, +0x190 concealment motion vectors, +0x1C0 DC reset,
 *   +0x1C4 quantiser scale code, +0x1F8.. 9 picture descriptors of 0x68 bytes,
 *   +0x5A0 two motion compensation sets of 0x140 bytes (McSet), +0x820 current set,
 *   +0x828 "bit cache dirty", +0x82C class of the last IPU command, +0x830 prediction buffer,
 *   +0x848 top 32 bits of the IPU bit stream, +0x84C bits valid in it, +0x858 MPEG-2 stream,
 *   +0x868 feed callback object, +0x878 abort flag, +0x87C output mode.
 */

#define SW2E_FILE_LIBMPEG_SLICE_C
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
#define IPU_CMD    (*(volatile u32 *)0x10002000)
#define IPU_CMD64  (*(volatile s64 *)0x10002000)   /* bit 63: busy, low word: result */
#define IPU_CTRL   (*(volatile u32 *)0x10002010)
#define IPU_BP     (*(volatile u32 *)0x10002020)
#define IPU_TOP64  (*(volatile s64 *)0x10002030)   /* bit 63: busy, low word: next 32 bits */
#define D3_CHCR    (*(volatile u32 *)0x1000B000)   /* from IPU */
#define D3_MADR    (*(volatile u32 *)0x1000B010)
#define D3_QWC     (*(volatile u32 *)0x1000B020)
#define D4_CHCR    (*(volatile u32 *)0x1000B400)   /* to IPU */
#define D4_QWC     (*(volatile u32 *)0x1000B420)
#define D9_CHCR    (*(volatile u32 *)0x1000D400)   /* to scratchpad */
#define D9_QWC     (*(volatile u32 *)0x1000D420)
#define D9_TADR    (*(volatile u32 *)0x1000D430)
#define D9_SADR    (*(volatile u32 *)0x1000D480)

/* bits still waiting in the IPU input FIFO (IFC + FP quadwords minus the bit pointer) */
#define IPU_FIFO_BITS(bp) \
    ((((bp) & 0xFF00) >> 1) + (((bp) & 0x30000) >> 9) - ((bp) & 0x7F))

/* ---- the decoder object ---- */
#define M32(o)   (*(int *)(mp + (o)))
#define MU32(o)  (*(u32 *)(mp + (o)))

/* One motion compensation request (luma or chroma), read by the copy routines at 0x139AE8.. */
typedef struct McRef {
    int dst;    /* +0x00 destination in the prediction buffer */
    int off;    /* +0x04 position inside the source block (half-pel routines) */
    int n1;     /* +0x08 lines taken from the first source block */
    int n2;     /* +0x0C lines taken from the next block */
    int step;   /* +0x10 source line step */
    int src1;   /* +0x14 first source address */
    int src2;   /* +0x18 second source address */
} McRef;

typedef void (*McFn)(McRef *);

/* A motion compensation set (two at mp + 0x5A0, used in turn per macroblock). */
typedef struct McSet {
    u32 work;           /* +0x000 scratchpad/work copy of the reference blocks */
    u32 residual;       /* +0x004 IDCT output of the macroblock (384 shorts) */
    u32 blk_a[4];       /* +0x008 first reference macroblock per request */
    u32 blk_b[4];       /* +0x018 next reference column per request */
    McFn fn_y[4];       /* +0x028 luma copy routine per request */
    McFn fn_c[4];       /* +0x038 chroma copy routine per request */
    McRef ref_y[4];     /* +0x048 */
    McRef ref_c[4];     /* +0x0B8 */
    u8 *out;            /* +0x128 output macroblock (384 bytes) */
    int count;          /* +0x12C requests */
    int intra;          /* +0x130 */
    int unk134;
    int has_mc;         /* +0x138 run the copy routines */
    int no_coef;        /* +0x13C no residual (skipped / not coded) */
} McSet;

#define MC(mp, i) ((McSet *)((mp) + 0x5A0 + (i) * 0x140))

#define MC_FN_Y ((McFn *)0x00405190)   /* [avg << 2 | half x << 1 | half y] */
#define MC_FN_C ((McFn *)0x004051B0)

/* ---- other library functions ---- */
int func_00131EA0(void);                        /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                       /* EI */
int func_0013CBD8(int cb);                      /* calls the feed callback of object cb */
void func_00141148(void);                       /* abort clean-up */
void func_001411E8(u8 *mp);                     /* IPU error clean-up */
void func_001412B0(u8 *mp, const char *msg);    /* error message */
void func_00141308(u8 *mp, const char *fmt, ...); /* formatted error message */
void func_0013B980(u8 *mp);                     /* skips 32 bits */
void func_0013B988(u8 *mp);                     /* aligns the bit stream to a byte */
void func_0013B820(u8 *mp, u32 n);              /* thunk to func_00139620 */
void func_001396F0(u8 *mp, u32 n);              /* thunk to func_00139620 */
void func_0013CEE0(u8 *heap);                   /* resets a work heap */
u32 func_0013CEF0(u8 *mp, u8 *heap, u32 size, int align); /* takes a block from it */
int func_001376C0(u8 *mp, int mb, int incr, u32 type, int mtype, int *pmv, int *fs,
                  int *dmv);                    /* macroblock prediction set-up */

/* ---- this file ---- */
void func_00137910(u8 *mp, int *pic, int y_base, int dst_row, int row_off, int rows,
                   int x_base, int y_off, int mv_x, int mv_y, int field, int avg);
void func_00137D98(u8 *mp, int set);
int func_00137FB8(u8 *mp);
int func_001381F8(u8 *mp, int nmb);
void func_00138528(u8 *mp, int *mv, int *dmv, int r_h, int r_v, int dual, int field,
                   int full_pel);
void func_00138950(u8 *mp, int *pmv, int *dmv, int *fs, int s, int count, int frame_fmt,
                   int r_h, int r_v, int dual, int field);
int func_00138AF0(u8 *mp, u32 *type, int *mtype, int *dct, int *pmv, int *fs, int *dmv);
int func_00139048(u8 *mp);
void func_001391C0(u8 *mp);
s64 func_00139328(u8 *mp);
u32 func_001394A8(u8 *mp, int n);
u32 func_00139590(u8 *mp, int n);
void func_00139620(u8 *mp, u32 n);
void func_001396B8(u8 *mp);
int func_001396F8(u8 *mp, int *pmv, int *mtype, int *fs, u32 *type);
void func_001397B8(u8 *out, const short *pred, const short *res);
void func_001398A8(u8 *out, const short *src);
void func_00139968(u8 *mp);
void func_0013A7D8(u32 addr, int size);
int func_0013A878(u8 *mp, int nmb, int *mb, int *incr, int *pmv);
void func_0013AA18(u8 *m);

/* ---- helpers (inlined in the original) ---- */

/* Keeps the class of the IPU command just written; commands other than BDEC/VDEC/FDEC leave the
 * bit cache dirty. */
static void ipu_cmd_state(u8 *mp, u32 cmd)
{
    u32 cls = cmd & 0xF0000000;

    M32(0x82C) = cls;
    if (cls == 0x20000000 || cls == 0x30000000 || cls == 0x40000000)
        M32(0x828) = 0;
    else
        M32(0x828) = 1;
}

/* Reads the next 32 bits of the stream and how many of them are valid. */
static void ipu_read_top(u8 *mp)
{
    u32 bp = IPU_BP;
    s64 top = IPU_TOP64;

    M32(0x848) = (int)top;
    if (top < 0)
        M32(0x84C) = -(bp & 0x1F) & 0x1F;
    else
        M32(0x84C) = 0x20;
}

/* VDEC with table `cmd`: the decoded code (sign-extended 16 bits); error flag when 0. */
static int ipu_vdec(u8 *mp, u32 cmd)
{
    int r;

    func_001396B8(mp);
    IPU_CMD = cmd;
    M32(0x828) = 0;
    M32(0x82C) = 0x30000000;
    r = (int)func_00139328(mp);
    ipu_read_top(mp);
    M32(0x12C) = (r == 0);
    return (short)r;
}

/* Waits for the from-IPU DMA to drain (feeding the IPU meanwhile); 1 when the IPU has no error
 * (bit stream position read again), 0 after an abort or an IPU error. */
static int ipu_sync(u8 *mp)
{
    if (D3_QWC != 0) {
        while (!(IPU_CTRL & 0x4000)) {
            if (D4_QWC == 0 && !(D4_CHCR & 0x100))
                func_0013CBD8(M32(0x868));
            if (M32(0x878) != 0) {
                func_00141148();
                return 0;
            }
            if (D3_QWC == 0)
                break;
        }
    }
    ipu_read_top(mp);
    if (IPU_CTRL & 0x4000) {
        func_001411E8(mp);
        return 0;
    }
    return 1;
}

/* Adds a decoded motion code to a prediction (MPEG-2 7.6.3.1). */
static int mv_add(int pred, int code, int r_size, int residual)
{
    int f = 16 << r_size;

    if (code > 0) {
        pred = pred + 1 + ((code - 1) << r_size) + residual;
        if (pred >= f)
            pred -= f * 2;
    } else if (code < 0) {
        pred = pred - 1 - ((~code << r_size) + residual);
        if (pred < -f)
            pred += f * 2;
    }
    return pred;
}

/* 0x00137910, 0x488 bytes. Adds one motion compensation request to the current set: the
 * reference macroblock pair of picture `pic` (pic[0] address, pic[4] macroblocks per column),
 * the lines split between the two blocks, luma and chroma, and the half-pel copy routines from
 * the tables at 0x405190 / 0x4051B0 (`avg` picks the averaging group). */
void func_00137910(u8 *mp, int *pic, int y_base, int dst_row, int row_off, int rows,
                   int x_base, int y_off, int mv_x, int mv_y, int field, int avg)
{
    int cur = M32(0x820);
    McSet *mc = MC(mp, cur);
    int k = mc->count;
    int pred = M32(0x830);
    McRef *ry = &mc->ref_y[k];
    McRef *rc = &mc->ref_c[k];
    int x, y, bx, by, mb, blk1, blk2, base, n;
    int cx, cy, cbx, cby, half_y2, off, o;

    /* luma */
    x = (mv_x >> 1) + x_base;
    y = mv_y >> 1;
    if (field)
        y <<= 1;
    y = y + y_off + row_off + y_base;
    bx = x >> 4;
    by = y >> 4;
    mb = bx * pic[4] + by;
    blk1 = pic[0] + mb * 0x180;
    ry->off = x - bx * 16;
    blk2 = (mb + pic[4]) * 0x180 + pic[0];
    y -= by * 16;
    mc->blk_a[k] = blk1;
    mc->blk_b[k] = blk2;
    ry->dst = pred + (dst_row + row_off) * 0x20;
    if (mv_y & 1) {
        if (y + (rows << field) < 16) {
            ry->n1 = rows;
            ry->n2 = 0;
        } else {
            n = (16 >> field) - (y >> field) - 1;
            ry->n1 = n;
            ry->n2 = rows - n;
        }
    } else {
        if (y + (rows << field) < 17) {
            ry->n1 = rows;
            ry->n2 = 0;
        } else {
            n = (16 >> field) - (y >> field);
            ry->n1 = n;
            ry->n2 = rows - n;
        }
    }
    if (M32(0x87C) == 0) {
        base = MC(mp, M32(0x820))->work + k * 0x600;
        ry->src1 = base + y * 16;
        ry->src2 = base + y * 16 + 0x300;
    } else {
        ry->src2 = blk2 + y * 16;
        ry->src1 = blk1 + y * 16;
        base = blk1;
    }
    ry->step = 16 << field;

    /* chroma (half size) */
    rows >>= 1;
    row_off >>= 1;
    cx = ((mv_x / 2) >> 1) + (x_base >> 1);
    cy = (mv_y / 2) >> 1;
    if (field)
        cy *= 2;
    cy = cy + (y_off >> 1) + row_off + y_base;
    cbx = cx >> 3;
    cby = cy >> 3;
    cy -= cby * 8;
    half_y2 = (mv_y / 2) & 1;
    rc->off = cx - cbx * 8;
    rc->dst = pred + (dst_row + row_off) * 0x10 + 0x200;
    if (half_y2) {
        if (cy + (rows << field) < 8) {
            rc->n1 = rows;
            rc->n2 = 0;
        } else {
            n = (8 >> field) - (cy >> field) - 1;
            rc->n1 = n;
            rc->n2 = rows - n;
        }
    } else {
        if (cy + (rows << field) < 9) {
            rc->n1 = rows;
            rc->n2 = 0;
        } else {
            n = (8 >> field) - (cy >> field);
            rc->n1 = n;
            rc->n2 = rows - n;
        }
    }
    off = ((cbx - bx) * 2 + (cby - by)) * 0x180;
    if (M32(0x87C) == 0) {
        rc->src2 = base + off + cy * 8 + 0x400;
        rc->src1 = base + off + cy * 8 + 0x100;
    } else {
        o = cy * 8 + 0x100;
        if ((u32)(off + o) < 0x301)
            rc->src1 = blk1 + off + o;
        else
            rc->src1 = blk2 + off + o - 0x300;
        rc->src2 = blk2 + off + cy * 8 + 0x100;
    }
    rc->step = 8 << field;

    mc = MC(mp, M32(0x820));
    mc->fn_y[k] = MC_FN_Y[(avg << 2) | ((mv_x & 1) << 1) | (mv_y & 1)];
    mc->fn_c[k] = MC_FN_C[(avg << 2) | (((mv_x / 2) & 1) << 1) | half_y2];
    mc->count = mc->count + 1;
}

/* 0x00137D98, 0x21C bytes. Finishes macroblock set `set`: runs its motion compensation copies,
 * then writes the output macroblock: the clamped residual (intra), the clamped prediction (no
 * residual) or prediction + residual. */
void func_00137D98(u8 *mp, int set)
{
    McSet *mc = MC(mp, set);
    int i;

    if (mc->has_mc != 0) {
        for (i = 0; i < mc->count; i++) {
            mc->fn_y[i](&mc->ref_y[i]);
            mc->fn_c[i](&mc->ref_c[i]);
        }
    }
    if (mc->intra != 0 && mc->no_coef != 0)
        func_001412B0(mp, "intra && skip MB");
    if (mc->intra != 0) {
        func_001398A8(mc->out, (const short *)mc->residual);
        return;
    }
    if (mc->no_coef != 0) {
        func_001398A8(mc->out, (const short *)M32(0x830));
        return;
    }
    func_001397B8(mc->out, (const short *)M32(0x830), (const short *)mc->residual);
}

/* 0x00137FB8, 0x240 bytes. Decodes the slices of a picture (or field): repeats the slice loop
 * while it asks to, waits for the IPU, finishes the last macroblock. 1 when decoded, 4 on
 * abort, else 0 ("skip to the next picture"). */
int func_00137FB8(u8 *mp)
{
    int nmb, r;

    M32(0x820) = 0;
    nmb = M32(0x13C) * M32(0x140);
    M32(0x824) = 0;
    if (M32(0x184) != 3)
        nmb >>= 1;
    do {
        r = func_001381F8(mp, nmb);
    } while (r == 1 || r == 3);

    func_001396B8(mp);
    func_001396B8(mp);
    if (!ipu_sync(mp)) {
        if (M32(0x878) != 0)
            return 4;
        r = 2;
    }
    while (D9_CHCR & 0x100)
        ;
    if (r == 0)
        func_00137D98(mp, M32(0x820) == 0);
    if ((u32)(r - 1) < 2)
        func_001412B0(mp, "= Skip to the next picture =");
    return r == 0;
}

/* 0x001381F8, 0x32C bytes. Decodes one slice (_sceMpegSliceA0?): slice header, then macroblock
 * after macroblock (address increment, header or skipped macroblock, prediction set-up),
 * finishing each previous macroblock while the IPU works on the next. 0 when the picture is
 * done, 1/3 to call again (next slice), 2 on error, 4 on abort. */
int func_001381F8(u8 *mp, int nmb)
{
    int pmv[8];
    int fs[4];
    int dmv[4];
    int mb = 0;
    int incr = 0;
    u32 type;
    int mtype;
    int dct;
    int r;

    r = func_0013A878(mp, nmb, &mb, &incr, pmv);
    if (r != 0)
        return r;
    M32(0x12C) = 0;
    while (mb < nmb) {
        MC(mp, M32(0x820))->no_coef = 0;
        func_001396B8(mp);
        if (!ipu_sync(mp))
            return M32(0x878) != 0 ? 4 : 2;
        if (incr == 0) {
            if (func_00139590(mp, 23) == 0) {
                M32(0x12C) = 0;
                return 3;
            }
            if (M32(0x12C) != 0) {
                M32(0x12C) = 0;
                return 3;
            }
            incr = func_00139048(mp);
            if (M32(0x12C) != 0) {
                M32(0x12C) = 0;
                return 1;
            }
        }
        if (mb >= nmb) {
            func_001412B0(mp, "Too many macroblocks in picture");
            return 2;
        }
        if (incr == 1) {
            if (!func_00138AF0(mp, &type, &mtype, &dct, pmv, fs, dmv)) {
                M32(0x12C) = 0;
                return 1;
            }
        } else if (!func_001396F8(mp, pmv, &mtype, fs, &type)) {
            M32(0x12C) = 0;
            return 2;
        }
        if (!func_001376C0(mp, mb, incr, type, mtype, pmv, fs, dmv)) {
            M32(0x12C) = 0;
            return 2;
        }
        if (mb != 0)
            func_00137D98(mp, M32(0x820) ^ 1);
        mb++;
        M32(0x820) ^= 1;
        incr--;
    }
    return 0;
}

/* 0x00138528, 0x428 bytes. Decodes one motion vector (both components) into mv[0..1] with the
 * IPU motion code table (VDEC 0x38000000), r_size bits of residual, wrap-around; dual prime
 * differentials (VDEC 0x3C000000) into dmv[0..1] when `dual`; `field` halves the vertical
 * prediction, `full_pel` works in whole pels (MPEG-1). */
void func_00138528(u8 *mp, int *mv, int *dmv, int r_h, int r_v, int dual, int field,
                   int full_pel)
{
    int code, res, pred;

    /* horizontal */
    code = ipu_vdec(mp, 0x38000000);
    if (r_h != 0 && code != 0)
        res = func_001394A8(mp, r_h);
    else
        res = 0;
    pred = mv[0];
    if (full_pel)
        pred = mv[0] >> 1;
    pred = mv_add(pred, code, r_h, res);
    mv[0] = full_pel ? pred << 1 : pred;
    if (dual)
        dmv[0] = ipu_vdec(mp, 0x3C000000);

    /* vertical */
    code = ipu_vdec(mp, 0x38000000);
    if (r_v != 0 && code != 0)
        res = func_001394A8(mp, r_v);
    else
        res = 0;
    if (field)
        mv[1] = mv[1] >> 1;
    pred = mv[1];
    if (full_pel)
        pred >>= 1;
    pred = mv_add(pred, code, r_v, res);
    mv[1] = full_pel ? pred << 1 : pred;
    if (field)
        mv[1] = mv[1] << 1;
    if (dual)
        dmv[1] = ipu_vdec(mp, 0x3C000000);
}

/* 0x00138950, 0x19C bytes. MPEG-2 motion vectors of direction `s` (0 forward, 1 backward):
 * one vector (copied to the second slot; field select read unless frame format or dual prime)
 * or two field vectors each with its field select bit. pmv is [2][2][2] ints, fs [2][2]. */
void func_00138950(u8 *mp, int *pmv, int *dmv, int *fs, int s, int count, int frame_fmt,
                   int r_h, int r_v, int dual, int field)
{
    u32 v;

    if (count == 1) {
        if (frame_fmt == 0 && dual == 0) {
            v = func_001394A8(mp, 1);
            fs[s + 2] = v;
            fs[s] = v;
        }
        func_00138528(mp, &pmv[s * 2], dmv, r_h, r_v, dual, field, 0);
        pmv[s * 2 + 4] = pmv[s * 2];
        pmv[s * 2 + 5] = pmv[s * 2 + 1];
        return;
    }
    fs[s] = func_001394A8(mp, 1);
    func_00138528(mp, &pmv[s * 2], dmv, r_h, r_v, dual, field, 0);
    fs[s + 2] = func_001394A8(mp, 1);
    func_00138528(mp, &pmv[s * 2 + 4], dmv, r_h, r_v, dual, field, 0);
}

/* 0x00138AF0, 0x558 bytes. Decodes a macroblock header: macroblock_type (VDEC 0x34000000),
 * motion type, DCT type, quantiser scale, the forward/backward motion vectors, then starts the
 * block decode (BDEC into the set's residual buffer by DMA) for coded macroblocks. 1 on
 * success, 0 on error. */
int func_00138AF0(u8 *mp, u32 *type, int *mtype, int *dct, int *pmv, int *fs, int *dmv)
{
    int count, frame_fmt, dual, field_fmt, ps, v, r;
    u32 cmd;
    McSet *mc;

    IPU_CTRL = (IPU_CTRL & 0xF8FFFFFF) | (M32(0x160) << 24);   /* picture coding type */
    *type = ipu_vdec(mp, 0x34000000);
    if (*type == 0) {
        func_001412B0(mp, "Invalid macroblock_type code: 0");
        M32(0x12C) = 1;
        return 0;
    }
    if (*type & 0xC) {
        if (M32(0x184) == 3 && M32(0x18C) != 0)
            *mtype = 2;
        else
            *mtype = func_001394A8(mp, 2);
    } else if (*type & 1) {
        if (M32(0x190) != 0)
            *mtype = M32(0x184) == 3 ? 2 : 1;
    }

    ps = M32(0x184);
    if (ps == 3) {
        count = *mtype == 1 ? 2 : 1;
        frame_fmt = *mtype == 2;
    } else {
        frame_fmt = 0;
        count = *mtype == 2 ? 2 : 1;
    }
    dual = *mtype == 3;
    field_fmt = 0;
    if (!frame_fmt)
        field_fmt = ps == 3;

    if (ps == 3 && M32(0x18C) == 0 && (*type & 3))
        v = func_001394A8(mp, 1);
    else
        v = 0;
    *dct = v;
    if (*type & 0x10)
        M32(0x1C4) = func_001394A8(mp, 5);

    /* forward */
    if ((*type & 8) || ((*type & 1) && M32(0x190) != 0)) {
        if (M32(0x858) != 0) {
            func_00138950(mp, pmv, dmv, fs, 0, count, frame_fmt, M32(0x174) - 1, M32(0x178) - 1,
                          dual, field_fmt);
        } else {
            r = M32(0x168) - 1;
            func_00138528(mp, pmv, dmv, r, r, 0, 0, M32(0x164));
        }
    }
    if (M32(0x12C) != 0)
        return 0;

    /* backward */
    if (*type & 4) {
        if (M32(0x858) != 0) {
            func_00138950(mp, pmv, dmv, fs, 1, count, frame_fmt, M32(0x17C) - 1, M32(0x180) - 1,
                          0, field_fmt);
        } else {
            r = M32(0x170) - 1;
            func_00138528(mp, pmv + 2, dmv, r, r, 0, 0, M32(0x16C));
        }
    }
    if (M32(0x12C) != 0)
        return 0;

    if ((*type & 1) && M32(0x190) != 0)
        func_001396F0(mp, 1);   /* marker bit */

    mc = MC(mp, M32(0x820));
    if (*type & 3) {
        func_0013A7D8(mc->residual, 0x300);
        func_001396B8(mp);
        cmd = ((*type & 1) << 27) | (*dct << 25) | (M32(0x1C0) << 26) | (M32(0x1C4) << 16) |
              0x20000000;
        IPU_CMD = cmd;
        ipu_cmd_state(mp, cmd);
    } else {
        mc->no_coef = 1;
    }
    M32(0x1C0) = 0;
    if (M32(0x12C) != 0)
        return 0;

    if (!(*type & 1)) {
        M32(0x1C0) = 1;
    } else if (M32(0x190) == 0) {
        pmv[5] = 0;
        pmv[4] = 0;
        pmv[1] = 0;
        pmv[0] = 0;
        pmv[7] = 0;
        pmv[6] = 0;
        pmv[3] = 0;
        pmv[2] = 0;
    }
    if (M32(0x160) == 2 && !(*type & 9)) {
        /* P picture, no motion: zero vector */
        pmv[0] = 0;
        pmv[5] = 0;
        pmv[4] = 0;
        pmv[1] = 0;
        if (M32(0x184) == 3) {
            *mtype = 2;
        } else {
            *mtype = 1;
            fs[0] = M32(0x184) == 2;
        }
    }
    return 1;
}

/* 0x00139048, 0x178 bytes. Decodes macroblock_address_increment (VDEC 0x30000000): stuffing
 * codes skipped, escapes add 33. On an invalid code: error flag, 1. */
int func_00139048(u8 *mp)
{
    int incr = 0;
    int code;
    u32 v;

    for (;;) {
        code = ipu_vdec(mp, 0x30000000);
        if (code == 0x22)
            continue;                   /* macroblock stuffing */
        if (code == 0x23) {
            incr += 0x21;               /* macroblock escape */
            continue;
        }
        if (code == 0) {
            v = func_00139590(mp, 11);
            if (M32(0x858) != 0 && v == 0xF) {
                func_001396F0(mp, 11);
                continue;
            }
            func_00141308(mp, "Invalid macroblock_address_increment code(0x%08x)", code);
            M32(0x12C) = 1;
            return 1;
        }
        return incr + code;
    }
}

/* 0x001391C0, 0x168 bytes. Waits while the IPU is busy without error, feeding it when its FIFO
 * runs low during a decode command (or every 5000 rounds); leaves on abort. */
void func_001391C0(u8 *mp)
{
    int n = 0;
    u32 bp;
    int cls;

    while ((IPU_CTRL & 0x80004000) == 0x80000000) {
        bp = IPU_BP;
        cls = M32(0x82C);
        if ((cls == 0x20000000 || cls == 0x30000000 || cls == 0x40000000) &&
            IPU_FIFO_BITS(bp) < 0x20 && D4_QWC == 0) {
            func_0013CBD8(M32(0x868));
            n = 0;
            if (M32(0x878) != 0)
                goto abort;
        }
        if (n > 5000) {
            func_0013CBD8(M32(0x868));
            n = 0;
            if (M32(0x878) != 0)
                goto abort;
        } else {
            n++;
        }
    }
    M32(0x82C) = 0;
    return;
abort:
    func_00141148();
    M32(0x82C) = 0;
}

/* 0x00139328, 0x180 bytes. Waits for the IPU command result (same feeding as func_001391C0,
 * every 500 rounds) and returns IPU_CMD (bit 63 busy, low word the result). */
s64 func_00139328(u8 *mp)
{
    int n = 0;
    u32 bp;
    int cls;
    s64 r = IPU_CMD64;

    if (r >= 0 || (IPU_CTRL & 0x4000)) {
        M32(0x82C) = 0;
        return r;
    }
    do {
        bp = IPU_BP;
        cls = M32(0x82C);
        if ((cls == 0x20000000 || cls == 0x30000000 || cls == 0x40000000) &&
            IPU_FIFO_BITS(bp) < 0x20 && D4_QWC == 0) {
            func_0013CBD8(M32(0x868));
            n = 0;
            if (M32(0x878) != 0)
                goto abort;
        }
        if (n > 500) {
            func_0013CBD8(M32(0x868));
            n = 0;
            if (M32(0x878) != 0)
                goto abort;
        } else {
            n++;
        }
        r = IPU_CMD64;
        if (r >= 0)
            break;
    } while (!(IPU_CTRL & 0x4000));
    M32(0x82C) = 0;
    return r;
abort:
    func_00141148();
    M32(0x82C) = 0;
    return r;
}

/* 0x001394A8, 0xE8 bytes. getbits: the next `n` bits of the stream, then skips them (FDEC n). */
u32 func_001394A8(u8 *mp, int n)
{
    u32 v;
    u32 cmd;

    func_001396B8(mp);
    if (M32(0x828) != 0 || M32(0x84C) < n) {
        IPU_CMD = 0x40000000;
        M32(0x828) = 0;
        M32(0x82C) = 0x40000000;
        M32(0x848) = (int)func_00139328(mp);
    }
    M32(0x84C) = 0x20;
    v = MU32(0x848);
    cmd = n | 0x40000000;
    IPU_CMD = cmd;
    ipu_cmd_state(mp, cmd);
    M32(0x848) = (int)func_00139328(mp);
    return v >> ((32 - n) & 31);
}

/* 0x00139590, 0x8C bytes. showbits: the next `n` bits of the stream (refreshed when needed). */
u32 func_00139590(u8 *mp, int n)
{
    if (M32(0x828) != 0 || M32(0x84C) < n) {
        func_001396B8(mp);
        IPU_CMD = 0x40000000;
        M32(0x828) = 0;
        M32(0x82C) = 0x40000000;
        M32(0x848) = (int)func_00139328(mp);
        M32(0x84C) = 0x20;
    }
    return MU32(0x848) >> (-n & 31);
}

/* 0x00139620, 0x94 bytes. flushbits: skips `n` bits (FDEC n) and keeps the next 32. */
void func_00139620(u8 *mp, u32 n)
{
    u32 cmd;
    int r;

    func_001396B8(mp);
    cmd = n | 0x40000000;
    IPU_CMD = cmd;
    ipu_cmd_state(mp, cmd);
    r = (int)func_00139328(mp);
    M32(0x84C) = 0x20;
    M32(0x848) = r;
}

/* 0x001396B8, 0x34 bytes. Waits for the IPU when it is busy without error. */
void func_001396B8(u8 *mp)
{
    if ((IPU_CTRL & 0x80004000) == 0x80000000)
        func_001391C0(mp);
}

/* 0x001396F8, 0xBC bytes. A skipped macroblock: no residual, DC reset, zero vectors in P
 * pictures, default motion type; not allowed in I pictures (0). */
int func_001396F8(u8 *mp, int *pmv, int *mtype, int *fs, u32 *type)
{
    int bad;
    int v;

    MC(mp, M32(0x820))->no_coef = 1;
    M32(0x1C0) = 1;
    if (M32(0x160) == 2) {
        pmv[0] = 0;
        pmv[5] = 0;
        pmv[4] = 0;
        pmv[1] = 0;
    }
    if (M32(0x184) == 3) {
        *mtype = 2;
    } else {
        *mtype = 1;
        v = M32(0x184) == 2;
        fs[0] = v;
        fs[1] = v;
    }
    bad = M32(0x160) == 1;
    if (bad)
        func_001412B0(mp, "skiped macroblock in I picure is not allowed");
    *type &= ~1u;
    return !bad;
}

/* 0x001397B8, 0xEC bytes. out = clamp(pred + res, 0, 255) for one macroblock (384 values; the
 * original adds with 16-bit wrap in MMI halfword lanes). */
void func_001397B8(u8 *out, const short *pred, const short *res)
{
    int i;
    int v;

    for (i = 0; i < 384; i++) {
        v = (short)(pred[i] + res[i]);
        if (v > 255)
            v = 255;
        if (v < 0)
            v = 0;
        out[i] = (u8)v;
    }
}

/* 0x001398A8, 0xC0 bytes. out = clamp(src, 0, 255) for one macroblock (384 values). */
void func_001398A8(u8 *out, const short *src)
{
    int i;
    int v;

    for (i = 0; i < 384; i++) {
        v = src[i];
        if (v > 255)
            v = 255;
        if (v < 0)
            v = 0;
        out[i] = (u8)v;
    }
}

/* 0x00139968, 0x17C bytes. Output mode 0: builds the DMA tag list at 0x56B300 (two REF tags of
 * 0x30 quadwords per request: both reference macroblock pairs, REFE at the end) and starts the
 * to-scratchpad chain DMA into the set's work area. */
void func_00139968(u8 *mp)
{
    int cur, i, n, was_on;
    u64 *tag;
    McSet *mc;

    if (M32(0x87C) != 0)
        return;
    cur = M32(0x820);
    mc = MC(mp, cur);
    n = mc->count;
    tag = (u64 *)((0x0056B300 & 0x0FFFFFFF) | 0x20000000);   /* uncached */
    for (i = 0; i < n; i++) {
        u64 id = (i == n - 1) ? 0 : 3;
        tag[0] = ((u64)(mc->blk_a[i] & 0x0FFFFFFF) << 32) | 0x30000030;
        tag[2] = ((u64)(mc->blk_b[i] & 0x0FFFFFFF) << 32) | (id << 28) | 0x30;
        tag += 4;
    }
    was_on = func_00131EA0();
    __asm__ volatile("sync");
    D9_SADR = MC(mp, M32(0x820))->work;
    D9_TADR = 0x0056B300;
    D9_QWC = 0;
    D9_CHCR = 0x105;
    if (was_on)
        func_00131EF0();
}

/* 0x0013A7D8, 0xA0 bytes. Starts the from-IPU DMA of `size` bytes to `addr` (scratchpad
 * addresses 0x7xxxxxxx get the SPR bit). */
void func_0013A7D8(u32 addr, int size)
{
    int was_on = func_00131EA0();

    if ((addr >> 28) == 7)
        addr = (addr & 0x0FFFFFFF) | 0x80000000;
    else
        addr = addr & 0x0FFFFFFF;
    D3_MADR = addr;
    D3_QWC = size >> 4;
    D3_CHCR = 0x100;
    if (was_on)
        func_00131EF0();
}

/* 0x0013A878, 0x19C bytes. Reads a slice header: byte-aligns, finds the next start code, checks
 * slice_start_code (0x101..0x1AF), reads quantiser scale and extra slice information, the first
 * address increment; sets the macroblock index, DC reset and clears the vectors. 0 on success,
 * 1 on a bad increment, 2 on a bad start code. */
int func_0013A878(u8 *mp, int nmb, int *mb, int *incr, int *pmv)
{
    u32 code;
    int n;

    (void)nmb;
    M32(0x12C) = 0;
    func_0013B988(mp);
    while (func_00139590(mp, 24) != 1 && M32(0x878) == 0)
        func_0013B820(mp, 8);
    code = func_00139590(mp, 32);
    if (code - 0x101 >= 0xAF) {
        func_00141308(mp, "slice_start_code(0x%08x) out of range", code);
        return 2;
    }
    func_0013B980(mp);
    M32(0x1C4) = func_001394A8(mp, 5);
    if (func_001394A8(mp, 1) != 0) {
        func_001394A8(mp, 1);           /* intra_slice */
        func_0013B820(mp, 7);           /* reserved bits */
        while (func_001394A8(mp, 1) != 0)
            func_0013B820(mp, 8);       /* extra_information_slice */
    }
    n = func_00139048(mp);
    *incr = n;
    if (M32(0x12C) != 0) {
        func_001412B0(mp, "_sceMpegSliceA0(): error happens");
        return 1;
    }
    *mb = ((code & 0xFF) - 1) * M32(0x13C) + n - 1;
    *incr = 1;
    M32(0x1C0) = 1;
    pmv[2] = 0;
    pmv[5] = 0;
    pmv[4] = 0;
    pmv[1] = 0;
    pmv[0] = 0;
    pmv[7] = 0;
    pmv[6] = 0;
    pmv[3] = 0;
    return 0;
}

/* 0x0013AA18, 0x314 bytes. Sets the decoder up for the sequence size of sceMpeg `m` (+0 width,
 * +4 height, +0x40 decoder): MPEG-1 defaults, sizes in macroblocks, and when the size changed
 * the three frame buffers from the work heap and the 9 picture descriptors (frames, top and
 * bottom fields; uncached addresses in output mode 0). */
void func_0013AA18(u8 *m)
{
    u8 *mp = *(u8 **)(m + 0x40);
    int *size = (int *)m;
    int w, h, wmb, hmb, hh, hfmb, fld, n;
    u32 bytes, b0, b1, b2;

    if (M32(0x858) == 0) {
        /* MPEG-1: progressive frames only */
        M32(0x184) = 3;
        M32(0x18C) = 1;
        M32(0x154) = 5;
        M32(0x14C) = 1;
        M32(0x150) = 1;
        M32(0x198) = 1;
    }
    M32(0x13C) = (M32(0x134) + 15) >> 4;
    if (M32(0x858) != 0 && M32(0x14C) == 0)
        n = ((M32(0x138) + 31) >> 5) << 1;
    else
        n = (M32(0x138) + 15) >> 4;
    M32(0x140) = n;
    h = n * 16;
    w = M32(0x13C) * 16;
    if (w == size[0] && h == size[1])
        return;

    size[0] = w;
    size[1] = h;
    bytes = (u32)(w * h * 0x180) >> 8;
    func_0013CEE0(mp + 0x118);
    MU32(0x10C) = func_0013CEF0(mp, mp + 0x118, bytes, 0x40);
    MU32(0x110) = func_0013CEF0(mp, mp + 0x118, bytes, 0x40);
    b2 = func_0013CEF0(mp, mp + 0x118, bytes, 0x40);
    MU32(0x114) = b2;
    if (M32(0x87C) == 0) {
        b0 = (MU32(0x10C) & 0x0FFFFFFF) | 0x20000000;
        b1 = (MU32(0x110) & 0x0FFFFFFF) | 0x20000000;
        b2 = (b2 & 0x0FFFFFFF) | 0x20000000;
        fld = (size[0] * size[1] / 512) * 0x180;
        MU32(0x1F8) = b0;
        MU32(0x260) = b1;
        MU32(0x330) = b0;
        MU32(0x398) = b1;
        MU32(0x2C8) = b2;
        MU32(0x468) = b0 + fld;
        MU32(0x4D0) = b1 + fld;
        MU32(0x538) = b2 + fld;
        MU32(0x400) = b2;
    } else if (M32(0x87C) == 1) {
        b0 = MU32(0x10C);
        b1 = MU32(0x110);
        fld = (size[0] * size[1] / 512) * 0x180;
        MU32(0x1F8) = b0;
        MU32(0x260) = b1;
        MU32(0x330) = b0;
        MU32(0x398) = b1;
        MU32(0x2C8) = b2;
        MU32(0x400) = b2;
        MU32(0x468) = b0 + fld;
        MU32(0x4D0) = b1 + fld;
        MU32(0x538) = b2 + fld;
    }

    /* descriptors: +4 width, +8 height, +0xC width / 16, +0x10 height / 16 */
    wmb = w >> 4;
    hmb = h >> 4;
    hh = h / 2;
    hfmb = hh >> 4;
    M32(0x1FC) = w;  M32(0x200) = h;  M32(0x204) = wmb; M32(0x208) = hmb;    /* frames */
    M32(0x264) = w;  M32(0x268) = h;  M32(0x26C) = wmb; M32(0x270) = hmb;
    M32(0x2CC) = w;  M32(0x2D0) = h;  M32(0x2D4) = wmb; M32(0x2D8) = hmb;
    M32(0x334) = w;  M32(0x338) = hh; M32(0x33C) = wmb; M32(0x340) = hfmb;   /* top fields */
    M32(0x39C) = w;  M32(0x3A0) = hh; M32(0x3A4) = wmb; M32(0x3A8) = hfmb;
    M32(0x404) = w;  M32(0x408) = hh; M32(0x40C) = wmb; M32(0x410) = hfmb;
    M32(0x46C) = w;  M32(0x470) = hh; M32(0x474) = wmb; M32(0x478) = hfmb;   /* bottom fields */
    M32(0x4D4) = w;  M32(0x4D8) = hh; M32(0x4DC) = wmb; M32(0x4E0) = hfmb;
    M32(0x53C) = w;  M32(0x540) = hh; M32(0x544) = wmb; M32(0x548) = hfmb;
}

#endif /* SW2E_PC */
