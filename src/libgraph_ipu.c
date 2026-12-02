/*
 * libgraph_ipu.c - libgcc soft-float double division, compare and conversions (dp-bit), libgraph
 * (GS reset, display / drawing / clear / double-buffer environments, image loads, vsync and path
 * sync) and libipu DMA stop / restart / sync, 0x001251A0-0x0012774C.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * Doubles are soft-float and travel as 64-bit integers in one general register: they are written
 * here as u64 bit patterns (see libgcc_soft.c). GS registers are 64-bit (0x12000000..), DMAC / VIF
 * / GIF / IPU registers 32-bit (0x1000xxxx).
 */

#define SW2E_FILE_LIBGRAPH_IPU_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* ---- soft-float numbers (libgcc fp-bit.c fp_number_type, as in libgcc_soft.c) ---- */

enum { CLASS_SNAN = 0, CLASS_QNAN = 1, CLASS_ZERO = 2, CLASS_NUMBER = 3, CLASS_INFINITY = 4 };

typedef struct FpD {            /* double: fraction has IMPLICIT_1 at bit 60, 8 guard bits */
    int cls;                    /* +0x00 */
    int sign;                   /* +0x04 */
    int normal_exp;             /* +0x08 */
    int pad;                    /* +0x0C */
    u64 fraction;               /* +0x10 */
} FpD;

typedef struct FpF {            /* single: fraction has the implicit 1 at bit 30 */
    int cls;
    int sign;
    int normal_exp;
    u32 fraction;
} FpF;

#define D_IMPLICIT_1  0x1000000000000000ULL
#define g_thenan_df   ((FpD *)0x004231F8)           /* __thenan_df */

/* ---- libgraph global parameters (sceGsGParam at 0x004039F0) ---- */

typedef struct GsGParam {
    short interlace;            /* +0x00 */
    short omode;                /* +0x02 2 NTSC, 3 PAL, 0x50 DTV 480p */
    short ffmode;               /* +0x04 1 frame, 0 field */
    short version;              /* +0x06 GS revision (CSR bits 16-23) */
    int (*vsync_func)(int);     /* +0x08 vblank callback (sceGsSyncVCallback) */
    int vsync_id;               /* +0x0C its interrupt handler id */
} GsGParam;

/* GS privileged registers (64-bit) */
#define GS_PMODE     (*(volatile u64 *)0x12000000)
#define GS_SMODE2    (*(volatile u64 *)0x12000020)
#define GS_DISPFB1   (*(volatile u64 *)0x12000070)
#define GS_DISPLAY1  (*(volatile u64 *)0x12000080)
#define GS_DISPFB2   (*(volatile u64 *)0x12000090)
#define GS_DISPLAY2  (*(volatile u64 *)0x120000A0)
#define GS_EXTDATA   (*(volatile u64 *)0x120000B0)
#define GS_BGCOLOR   (*(volatile u64 *)0x120000E0)
#define GS_CSR       (*(volatile u64 *)0x12001000)

/* EE registers (32-bit) */
#define GIF_CTRL     (*(volatile u32 *)0x10003000)
#define GIF_STAT     (*(volatile u32 *)0x10003020)
#define VIF1_STAT    (*(volatile u32 *)0x10003C00)
#define VIF1_FBRST   (*(volatile u32 *)0x10003C10)
#define VIF1_ERR     (*(volatile u32 *)0x10003C20)
#define IPU_CMD      (*(volatile u32 *)0x10002000)
#define IPU_CTRL     (*(volatile u32 *)0x10002010)
#define IPU_BP       (*(volatile u32 *)0x10002020)
#define D1_CHCR      (*(volatile u32 *)0x10009000)
#define D1_MADR      (*(volatile u32 *)0x10009010)
#define D1_QWC       (*(volatile u32 *)0x10009020)
#define D1_TADR      (*(volatile u32 *)0x10009030)
#define D2_CHCR      (*(volatile u32 *)0x1000A000)
#define D2_MADR      (*(volatile u32 *)0x1000A010)
#define D2_QWC       (*(volatile u32 *)0x1000A020)
#define D2_TADR      (*(volatile u32 *)0x1000A030)
#define D3_CHCR      (*(volatile u32 *)0x1000B000)
#define D3_MADR      (*(volatile u32 *)0x1000B010)
#define D3_QWC       (*(volatile u32 *)0x1000B020)
#define D4_CHCR      (*(volatile u32 *)0x1000B400)
#define D4_MADR      (*(volatile u32 *)0x1000B410)
#define D4_QWC       (*(volatile u32 *)0x1000B420)
#define D4_TADR      (*(volatile u32 *)0x1000B430)
#define D_ENABLER    (*(volatile u32 *)0x1000F520)
#define D_ENABLEW    (*(volatile u32 *)0x1000F590)

#define DMA_TIMEOUT  0x1000000

/* DMA address of a buffer: scratchpad addresses (0x70000000..) get the SPR bit. */
#define DMA_ADDR(a)  ((((u32)(a) & 0x70000000) == 0x70000000) \
                      ? (((u32)(a) & 0x0FFFFFFF) | 0x80000000) : ((u32)(a) & 0x0FFFFFFF))

/* ---- callees outside this file ---- */
void func_00124B38(u64 *src, FpD *dst);                           /* unpack_d */
u64 func_00124A60(FpD *src);                                      /* pack_d */
float func_001249F0(int cls, int sign, int exp, u32 fraction);    /* __make_fp */
int func_0012AAC8(const char *fmt, ...);                          /* scePrintf */
int func_0012D168(const char *path, int mode);                    /* open */
int func_0012D7B0(int fd, void *buffer, int size);                /* read */
int func_0012D3F8(int fd);                                        /* close */
int func_0011B758(const char *s);                                 /* atoi */
void func_001279E0(int inter, int omode, int ffmode);             /* SetGsCrt (syscall 0x02) */
int func_00127AC0(int cause, int (*handler)(int), int next);      /* AddIntcHandler (syscall 0x10) */
int func_00127AE0(int cause, int id);                             /* RemoveIntcHandler (syscall 0x11) */
u64 func_00128120(u64 imr);                                       /* GsPutIMR (syscall 0x71) */
void func_00128270(void);                                         /* waits for vblank start (INTC_STAT polling) */
u64 func_00128300(void);                                          /* waits for vblank start, returns the GS CSR seen? */
int func_001288C0(int cause);                                     /* DisableIntc */
int func_00128928(int cause);                                     /* EnableIntc */
int func_00131EA0(void);                                          /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                                         /* EI */

/* ---- functions of this file ---- */
u64 func_001251A0(u64 a, u64 b);
int func_001252E0(FpD *a, FpD *b);
int func_00125400(u64 a, u64 b);
u64 func_00125450(int v);
int func_00125508(u64 a);
u64 func_001255A8(int cls, int sign, int exp, u64 fraction);
float func_001255D8(u64 a);
u32 func_00125630(u64 a);
void func_001256D0(short mode, short inter, short omode, short ffmode);
GsGParam *func_00125860(void);
void func_00125870(void);
int func_001258D8(void);
void func_00125978(int omode, int *dx1, int *dy1, int *dx2, int *dy2);
void func_00125988(u64 *disp, short psm, short w, short h, short dx, short dy);
void func_00125D00(u64 *disp);
int func_00125DC0(short psm, short w, short h);
int func_00125E88(u64 *draw, short psm, short w, short h, short ztest, short zpsm);
int func_00126070(u64 *clear, short ztest, short x, short y, short w, short h, u8 r, u8 g, u8 b,
                  u8 a, u32 z);
int func_00126178(u64 *giftag);
void func_00126260(u8 *db, short psm, short w, short h, short ztest, short zpsm, short clear);
void func_001264F8(u8 *db, int id);
int func_00126558(int mode);
int func_001265F0(int mode, int timeout);
int func_00126908(u64 *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int func_00126AF0(u64 *lp, void *src);
int (*func_00126C70(int (*func)(int)))(int);
void func_00126D10(u64 *draw, short cx, short cy, short halfoff);
int func_00126D98(u64 *draw, short psm, short w, short h, short ztest, short zpsm);
void func_00126F78(u64 *draw, short cx, short cy, short halfoff);
void func_00127000(u8 *db, short psm, short w, short h, short ztest, short zpsm, short clear);
void func_001272E8(u8 *db, int id);
void func_00127348(u32 chcr);
void func_001273C0(u32 chcr);
void func_00127438(u32 *env);
void func_00127520(u32 *env);
int func_00127670(int mode, int timeout);
void func_001276D8(u32 chcr);

/* ======================================================================= soft-float double */

/* 0x001251A0, 0x140 bytes. __divdf3: soft-float double division (_fpdiv_parts inlined): NaNs
 * pass through, inf/inf and 0/0 give the shared NaN, x/inf gives zero, x/0 gives infinity, else
 * a 61-step restoring division of the fractions without rounding. */
u64 func_001251A0(u64 a, u64 b)
{
    FpD na;
    FpD nb;
    FpD *res;
    u64 num;
    u64 den;
    u64 bit;
    u64 quo;

    func_00124B38(&a, &na);
    func_00124B38(&b, &nb);

    if ((u32)na.cls < 2) {
        res = &na;
    } else if ((u32)nb.cls < 2) {
        res = &nb;
    } else {
        na.sign ^= nb.sign;
        res = &na;
        if (na.cls == CLASS_INFINITY || na.cls == CLASS_ZERO) {
            if (na.cls == nb.cls) {
                res = g_thenan_df;
            }
        } else if (nb.cls == CLASS_INFINITY) {
            na.fraction = 0;
            na.normal_exp = 0;
        } else if (nb.cls == CLASS_ZERO) {
            na.cls = CLASS_INFINITY;
        } else {
            na.normal_exp -= nb.normal_exp;
            num = na.fraction;
            den = nb.fraction;
            if (num < den) {
                na.normal_exp--;
                num <<= 1;
            }
            quo = 0;
            for (bit = D_IMPLICIT_1; bit != 0; bit >>= 1) {
                if (num >= den) {
                    quo |= bit;
                    num -= den;
                }
                num <<= 1;
            }
            na.fraction = quo;
        }
    }
    return func_00124A60(res);
}

/* 0x001252E0, 0x120 bytes. __fpcmp_parts_d: compares two unpacked doubles: -1, 0 or 1 (1 when
 * either is a NaN). Infinities and zeros by class and sign, then exponent, then fraction. */
int func_001252E0(FpD *a, FpD *b)
{
    if ((u32)a->cls < 2 || (u32)b->cls < 2) {
        return 1;
    }
    if (a->cls == CLASS_INFINITY) {
        if (b->cls == CLASS_INFINITY) {
            return b->sign - a->sign;
        }
        return a->sign ? -1 : 1;
    }
    if (b->cls == CLASS_INFINITY) {
        return b->sign ? 1 : -1;
    }
    if (a->cls == CLASS_ZERO) {
        if (b->cls == CLASS_ZERO) {
            return 0;
        }
        return b->sign ? 1 : -1;
    }
    if (b->cls == CLASS_ZERO) {
        return a->sign ? -1 : 1;
    }
    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp > b->normal_exp) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp < b->normal_exp) {
        return a->sign ? 1 : -1;
    }
    if (a->fraction > b->fraction) {
        return a->sign ? -1 : 1;
    }
    if (a->fraction < b->fraction) {
        return a->sign ? 1 : -1;
    }
    return 0;
}

/* 0x00125400, 0x4C bytes. __cmpdf2: unpacks both doubles and compares them (__fpcmp_parts_d). */
int func_00125400(u64 a, u64 b)
{
    FpD na;
    FpD nb;

    func_00124B38(&a, &na);
    func_00124B38(&b, &nb);
    return func_001252E0(&na, &nb);
}

/* 0x00125450, 0xB8 bytes. __floatsidf: 32-bit signed integer to double (INT_MIN directly as
 * -2^31; else the magnitude normalised so the implicit 1 sits at bit 60). */
u64 func_00125450(int v)
{
    FpD n;
    u64 fraction;
    int exp;

    n.cls = CLASS_NUMBER;
    n.sign = (u32)v >> 31;
    if (v == 0) {
        n.cls = CLASS_ZERO;
    } else {
        n.normal_exp = 60;
        if (n.sign != 0) {
            if (v == (int)0x80000000) {
                return 0xC1E0000000000000ULL;       /* -2147483648.0 */
            }
            n.fraction = (u64)(s64)(-v);
        } else {
            n.fraction = (u64)(s64)v;
        }
        fraction = n.fraction;
        if (fraction < D_IMPLICIT_1) {
            exp = n.normal_exp;
            do {
                fraction <<= 1;
                exp--;
            } while (fraction < D_IMPLICIT_1);
            n.normal_exp = exp;
            n.fraction = fraction;
        }
    }
    return func_00124A60(&n);
}

/* 0x00125508, 0x9C bytes. __fixdfsi: double to 32-bit signed integer, truncated toward zero;
 * NaN, zero and |x| < 1 give 0, infinity and |x| >= 2^31 saturate to INT_MAX / INT_MIN. */
int func_00125508(u64 a)
{
    FpD n;
    int v;

    func_00124B38(&a, &n);
    if (n.cls == CLASS_ZERO || (u32)n.cls < 2) {
        return 0;
    }
    if (n.cls != CLASS_INFINITY) {
        if (n.normal_exp < 0) {
            return 0;
        }
        if (n.normal_exp < 31) {
            v = (int)(n.fraction >> (60 - n.normal_exp));
            return n.sign ? -v : v;
        }
    }
    return n.sign ? (int)0x80000000 : 0x7FFFFFFF;
}

/* 0x001255A8, 0x2C bytes. __make_dp: packs (class, sign, exponent, fraction) into a double. */
u64 func_001255A8(int cls, int sign, int exp, u64 fraction)
{
    FpD n;

    n.cls = cls;
    n.sign = sign;
    n.normal_exp = exp;
    n.fraction = fraction;
    return func_00124A60(&n);
}

/* 0x001255D8, 0x54 bytes. __truncdfsf2: double to float: the fraction moved down 30 bits, with
 * a sticky low bit when any of the dropped bits was set. */
float func_001255D8(u64 a)
{
    FpD n;
    u32 fraction;

    func_00124B38(&a, &n);
    fraction = (u32)(n.fraction >> 30);
    if ((n.fraction & 0x3FFFFFFF) != 0) {
        fraction |= 1;
    }
    return func_001249F0(n.cls, n.sign, n.normal_exp, fraction);
}

/* 0x00125630, 0xA0 bytes. __fixunsdfsi: double to 32-bit unsigned integer, truncated; NaN,
 * zero, negative numbers and values below 1 give 0, +infinity and values >= 2^32 give
 * 0xFFFFFFFF. */
u32 func_00125630(u64 a)
{
    FpD n;

    func_00124B38(&a, &n);
    if (n.cls == CLASS_ZERO || (u32)n.cls < 2 || n.sign != 0) {
        return 0;
    }
    if (n.cls == CLASS_INFINITY) {
        return 0xFFFFFFFF;
    }
    if (n.normal_exp < 0) {
        return 0;
    }
    if (n.normal_exp >= 32) {
        return 0xFFFFFFFF;
    }
    if (n.normal_exp < 61) {
        return (u32)(n.fraction >> (60 - n.normal_exp));
    }
    return (u32)(n.fraction << (n.normal_exp - 60));   /* never reached (exponent < 32 here) */
}

/* ======================================================================= libgraph */

/* 0x001256D0, 0x190 bytes. sceGsResetGraph: mode 0 resets the GS (CSR reset, IMR 0xFF00, any
 * vsync callback removed), mode 1 only flushes it (CSR FLUSH), mode 5 keeps the GS; modes 0 and
 * 5 record interlace / video mode / frame-field mode and the GS revision and set the CRT. */
void func_001256D0(short mode, short inter, short omode, short ffmode)
{
    GsGParam *gp;

    if (mode == 1) {
        GS_CSR = 0x100;
        return;
    }
    if (mode == 0) {
        gp = func_00125860();
        GS_CSR = 0x200;
        gp->interlace = inter;
        gp->omode = omode;
        gp->version = (u16)((GS_CSR >> 16) & 0xFF);
        func_00128120(0xFF00);
        gp->ffmode = ffmode != 0;
        if (gp->vsync_func != 0) {
            func_001288C0(2);
            func_00127AE0(2, gp->vsync_id);
            gp->vsync_id = 0;
            gp->vsync_func = 0;
        }
        func_001279E0(inter & 1, omode & 0xFF, ffmode & 1);
        return;
    }
    if (mode == 5) {
        gp = func_00125860();
        gp->ffmode = ffmode != 0;
        gp->interlace = inter;
        gp->omode = omode;
        gp->version = (u16)((GS_CSR >> 16) & 0xFF);
        func_001279E0(inter & 1, omode & 0xFF, ffmode & 1);
    }
}

/* 0x00125860, 0xC bytes. sceGsGetGParam: the libgraph global parameters. */
GsGParam *func_00125860(void)
{
    return (GsGParam *)0x004039F0;
}

/* 0x00125870, 0x68 bytes. sceGsResetPath: resets VIF1 (FBRST, ERR), resets VU1 (FBRST bit 9 of
 * VU0's control register 28), sends the two reset quadwords at 0x00403A00 through the VIF1 FIFO
 * and resets the GIF. */
void func_00125870(void)
{
    u32 fbrst;
    const u8 *q = (const u8 *)0x00403A00;

    VIF1_FBRST = 1;
    VIF1_ERR = 2;
    __asm__ volatile("sync.l");
    __asm__ volatile("cfc2 %0, $vi28" : "=r"(fbrst));
    fbrst |= 0x200;
    __asm__ volatile("ctc2 %0, $vi28" : : "r"(fbrst));
    __asm__ volatile("sync.p");
    __asm__ volatile(
        "lq $8, 0(%0)\n"
        "sq $8, 0(%1)\n"
        "lq $8, 16(%0)\n"
        "sq $8, 0(%1)\n"
        :
        : "r"(q), "r"(0x10005000)
        : "$8", "memory");
    GIF_CTRL = 1;
}

/* 0x001258D8, 0xA0 bytes. Reads "rom0:ROMVER" and tells whether the console ROM is newer than
 * August 2001 (the 8 date digits before the string end, as an integer > 20010800); -1 when the
 * file cannot be opened. */
int func_001258D8(void)
{
    char buf[256];
    char *p = buf;
    u32 n;
    int fd;

    fd = func_0012D168("rom0:ROMVER", 1);
    if (fd < 0) {
        return -1;
    }
    for (n = 0; n < 0x100; n++) {
        func_0012D7B0(fd, p, 1);
        if (*p++ == '\0') {
            break;
        }
    }
    func_0012D3F8(fd);
    return func_0011B758(buf + n - 9) > 20010800;
}

/* 0x00125978, 0x10 bytes, matching. Kernel call 0x80 (probably _GetGsDxDyOffset): fills the display
 * offsets of the given video mode for both circuits. The arguments stay in a0-t0. */
void func_00125978(int omode, int *dx1, int *dy1, int *dx2, int *dy2)
{
    __asm__ volatile("addiu $3, $0, 0x80");
    __asm__ volatile("syscall 0");
}

/* 0x00125988, 0x374 bytes. sceGsSetDefDispEnv: builds a display environment (PMODE, SMODE2,
 * DISPFB, DISPLAY, BGCOLOR) for a w x h frame buffer of pixel format psm shown at (dx, dy), for
 * NTSC / PAL (interlaced frame or field) or DTV 480p; the ROM display offsets apply to other
 * modes on new ROMs only. */
void func_00125988(u64 *disp, short psm, short w, short h, short dx, short dy)
{
    GsGParam *gp;
    int off[4];                 /* dx1, dy1, dx2, dy2 */
    int omode;
    int magh;
    int x0;
    int y0;
    u64 dh;

    gp = func_00125860();
    if ((u32)((u16)gp->omode - 2) < 2 || func_001258D8() == 0) {
        off[3] = 0;
        off[2] = 0;
        off[1] = 0;
        off[0] = 0;
    } else {
        func_00125978(gp->omode, &off[0], &off[1], &off[2], &off[3]);
    }
    omode = gp->omode;

    disp[0] = 0x66;                                         /* PMODE: circuit 2, alpha */
    if (gp->interlace == 0) {
        disp[1] = 2;
    } else if (gp->ffmode == 0) {
        disp[1] = 1;
    } else {
        disp[1] = 3;
    }
    disp[2] = ((u64)(psm & 0xF) << 15) | ((u64)(((w + 63) >> 6) & 0x3F) << 9);

    if (omode == 2 || omode == 3) {
        magh = (w + 0x9FF) / w;
        x0 = (omode == 2) ? 0x27C : 0x290;
        if (gp->interlace == 1) {
            y0 = (omode == 2) ? 0x32 : 0x48;
            dh = (gp->ffmode != 0) ? (u64)(s64)(h * 2 - 1) : (u64)(s64)(h - 1);
        } else {
            y0 = (omode == 2) ? 0x19 : 0x24;
            dh = (u64)(s64)(h - 1);
        }
        disp[3] = ((u64)(s64)(magh - 1) << 23) | ((u64)(s64)(magh * w - 1) << 32)
                | ((u64)((s64)(dx * magh) + off[0] + x0) & 0xFFF) | (dh << 44)
                | ((u64)((dy + off[1] + y0) & 0xFFF) << 12);
    } else if (omode == 0x50) {
        disp[3] = ((u64)(s64)(h - 1) << 44) | ((u64)(s64)(w * 2 - 1) << 32)
                | ((u64)((s64)(((0x2D0 - w) / 2) * 2) + off[0] + (s64)(dx * 2) + 0xE8) & 0xFFF)
                | 0x800000 | ((u64)((dy + off[1] + 0x23) & 0xFFF) << 12);
    } else {
        func_0012AAC8("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n");
    }
    disp[4] = 0;                                            /* BGCOLOR */
}

/* 0x00125D00, 0xBC bytes. sceGsPutDispEnv: writes a display environment to the GS (circuit 1
 * with EXTDATA when the GS revision field reads 1, else circuit 2 with SMODE2 and BGCOLOR). */
void func_00125D00(u64 *disp)
{
    GsGParam *gp = func_00125860();

    if (gp->version == 1) {
        GS_PMODE = disp[0];
        GS_DISPFB1 = disp[2];
        GS_DISPLAY1 = disp[3];
        GS_EXTDATA = disp[4];
    } else {
        GS_PMODE = disp[0];
        GS_SMODE2 = disp[1];
        GS_DISPFB2 = disp[2];
        GS_DISPLAY2 = disp[3];
        GS_BGCOLOR = disp[4];
    }
}

/* 0x00125DC0, 0xC8 bytes. sceGszbufaddr: the page address (in 2048-word pages) just after a
 * w x h frame buffer (pages of 64 x 32, or 64 x 64 for 16-bit formats), doubled unless the
 * output is interlaced field mode. */
int func_00125DC0(short psm, short w, short h)
{
    GsGParam *gp = func_00125860();
    int wb = (w + 63) / 64;
    int hb;

    if (psm & 2) {
        hb = (h + 63) / 64;
    } else {
        hb = (h + 31) / 32;
    }
    if (gp->interlace == 1 && gp->ffmode == 0) {
        return (short)(wb * hb);
    }
    return (short)(wb * hb * 2);
}

/* 0x00125E88, 0x1E4 bytes. sceGsSetDefDrawEnv: drawing environment of context 1 as 8 A+D
 * register pairs: FRAME_1, ZBUF_1 (after the frame buffer, masked when ztest is 0), XYOFFSET_1
 * (centred at 2048), SCISSOR_1, PRMODECONT, COLCLAMP, DTHE (16-bit formats) and TEST_1. */
int func_00125E88(u64 *draw, short psm, short w, short h, short ztest, short zpsm)
{
    draw[1] = 0x4C;
    draw[0] = ((u64)(((w + 63) >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw[3] = 0x4E;
    if (ztest == 0) {
        draw[2] = (u64)(s64)func_00125DC0(psm, w, h) | ((u64)(zpsm & 0xF) << 24) | 0x100000000ULL;
    } else {
        draw[2] = (u64)(s64)func_00125DC0(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
    }
    draw[5] = 0x18;
    draw[4] = ((u64)(0x800 - (s64)(w >> 1)) << 4) | ((u64)(0x800 - (s64)(h >> 1)) << 36);
    draw[7] = 0x40;
    draw[6] = ((u64)(s64)(w - 1) << 16) | ((u64)(s64)(h - 1) << 48);
    draw[9] = 0x1A;
    draw[8] |= 1;
    draw[11] = 0x46;
    draw[10] |= 1;
    draw[13] = 0x45;
    if (psm & 2) {
        draw[12] |= 1;
    } else {
        draw[12] &= ~1ULL;
    }
    draw[15] = 0x47;
    if (ztest == 0) {
        draw[14] = 0x30000;
    } else {
        draw[14] = ((u64)(ztest & 3) << 17) | 0x10000;
    }
    __asm__ volatile("sync.l");
    return 8;
}

/* 0x00126070, 0x104 bytes. sceGsSetDefClear: 6 A+D pairs clearing a rectangle: TEST_1 (z always
 * or the given test), PRIM sprite, RGBAQ (q = 1.0), two XYZ2 corners with depth z, TEST_1
 * restored. */
int func_00126070(u64 *clear, short ztest, short x, short y, short w, short h, u8 r, u8 g, u8 b,
                  u8 a, u32 z)
{
    clear[2] = 6;
    clear[5] = 1;
    clear[4] = (u64)r | 0x3F80000000000000ULL | ((u64)b << 16) | ((u64)g << 8) | ((u64)a << 24);
    clear[6] = (u64)(s64)(x * 16) | ((u64)(s64)(y * 16) << 16) | ((u64)z << 32);
    clear[9] = 5;
    clear[8] = (u64)(s64)((x + w) * 16) | ((u64)(s64)((y + h) * 16) << 16) | ((u64)z << 32);
    clear[11] = 0x47;
    clear[1] = 0x47;
    clear[0] = 0x30000;
    clear[3] = 0;
    clear[7] = 5;
    if (ztest == 0) {
        clear[10] = 0x30000;
    } else {
        clear[10] = ((u64)(ztest & 3) << 17) | 0x10000;
    }
    __asm__ volatile("sync.l");
    return 6;
}

/* 0x00126178, 0xE8 bytes. sceGsPutDrawEnv: sends a GIF packet (tag + NLOOP quadwords) through
 * DMA channel 2 once it is free; -1 with a message after the time-out. */
int func_00126178(u64 *giftag)
{
    u32 count = 0;

    while (D2_CHCR & 0x100) {
        if (count++ > DMA_TIMEOUT) {
            func_0012AAC8("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    D2_QWC = ((u32)giftag[0] & 0x7FFF) + 1;
    D2_MADR = DMA_ADDR(giftag);
    D2_CHCR = 0x101;
    return 0;
}

/* Builds the GIF tag of a draw packet: NLOOP, EOP, NREG 1, register A+D. */
static void set_ad_giftag(u64 *tag, u64 nloop)
{
    tag[0] = 0;
    tag[1] = 0;
    tag[0] = (tag[0] & 0x0FFFFFFFFFFF8000ULL) | nloop | 0x1000000000008000ULL;
    tag[1] = (tag[1] & ~0xFULL) | 0xE;
}

/* 0x00126260, 0x298 bytes. sceGsSetDefDBuff: double buffer (two display environments at +0x00
 * / +0x28, two GIF tag + drawing environment (+ clear) packets at +0x50 / +0x140); the second
 * frame buffer goes after the first one unless the output is interlaced field mode. */
void func_00126260(u8 *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    GsGParam *gp = func_00125860();
    int x0;
    int y0;
    int zb;
    u64 nloop;

    func_00125988((u64 *)db, psm, w, h, 0, 0);
    func_00125988((u64 *)(db + 0x28), psm, w, h, 0, 0);
    func_00125E88((u64 *)(db + 0x60), psm, w, h, ztest, zpsm);
    func_00125E88((u64 *)(db + 0x150), psm, w, h, ztest, zpsm);
    if (clear != 0) {
        y0 = 0x800 - (h >> 1);
        x0 = 0x800 - (w >> 1);
        func_00126070((u64 *)(db + 0xE0), ztest, x0, y0, w, h, 0, 0, 0, 0, 0);
        func_00126070((u64 *)(db + 0x1D0), ztest, x0, y0, w, h, 0, 0, 0, 0, 0);
    }
    nloop = (clear != 0) ? 14 : 8;
    set_ad_giftag((u64 *)(db + 0x50), nloop);
    set_ad_giftag((u64 *)(db + 0x140), nloop);

    zb = func_00125DC0(psm, w, h);
    if ((gp->interlace == 1 && gp->ffmode == 1) || gp->interlace == 0) {
        *(u64 *)(db + 0x60) = (*(u64 *)(db + 0x60) & ~0x1FFULL) | ((zb >> 1) & 0x1FF);
        *(u64 *)(db + 0x38) = (*(u64 *)(db + 0x38) & ~0x1FFULL) | ((short)(zb >> 1) & 0x1FF);
    }
}

/* 0x001264F8, 0x5C bytes. sceGsSwapDBuff: shows display environment id & 1 and sends the
 * matching drawing packet. */
void func_001264F8(u8 *db, int id)
{
    id &= 1;
    func_00125D00((u64 *)(db + id * 0x28));
    if (id) {
        func_00126178((u64 *)(db + 0x140));
    } else {
        func_00126178((u64 *)(db + 0x50));
    }
}

/* 0x00126558, 0x94 bytes. sceGsSyncV: waits for the next vblank; returns the field being shown
 * (CSR bit 13) in interlaced mode, else 1. */
int func_00126558(int mode)
{
    GsGParam *gp = func_00125860();
    u64 csr;

    if (gp->vsync_func == 0) {
        func_00128270();
        if (gp->interlace == 1) {
            return (int)((GS_CSR >> 13) & 1);
        }
        return 1;
    }
    csr = func_00128300();
    if (gp->interlace == 1) {
        return (int)((csr >> 13) & 1);
    }
    return 1;
}

/* 0x001265F0, 0x314 bytes. sceGsSyncPath: mode 0 waits (one shared time-out count) until DMA
 * channels 1 and 2, VIF1, VU1 and the GIF are idle, printing the DMA / VIF1 / GIF state and
 * returning -1 on a time-out; other modes return the busy units as bits (1 D1, 2 D2, 4 VIF1,
 * 8 VU1, 0x10 GIF). The time-out argument is not read. */
int func_001265F0(int mode, int timeout)
{
    u32 count = 0;
    u32 stat;
    int busy;
    const char *msg;

    if (mode != 0) {
        busy = (D1_CHCR & 0x100) != 0;
        if (D2_CHCR & 0x100) {
            busy |= 2;
        }
        if (VIF1_STAT & 0x1F000003) {
            busy |= 4;
        }
        __asm__ volatile("cfc2 %0, $vi29" : "=r"(stat));
        if (stat & 0x100) {
            busy |= 8;
        }
        if (GIF_STAT & 0xC00) {
            busy |= 0x10;
        }
        return busy;
    }

    while (D1_CHCR & 0x100) {
        if (count++ > DMA_TIMEOUT) {
            msg = "sceGsSyncPath: DMA Ch.1 does not terminate\r\n";
            goto timed_out;
        }
    }
    while (D2_CHCR & 0x100) {
        if (count++ > DMA_TIMEOUT) {
            msg = "sceGsSyncPath: DMA Ch.2 does not terminate\r\n";
            goto timed_out;
        }
    }
    while (VIF1_STAT & 0x1F000003) {
        if (count++ > DMA_TIMEOUT) {
            msg = "sceGsSyncPath: VIF1 does not terminate\r\n";
            goto timed_out;
        }
    }
    for (;;) {
        __asm__ volatile("cfc2 %0, $vi29" : "=r"(stat));    /* VPU_STAT: VU1 busy */
        if (!(stat & 0x100)) {
            break;
        }
        if (count++ > DMA_TIMEOUT) {
            msg = "sceGsSyncPath: VU1 does not terminate\r\n";
            goto timed_out;
        }
    }
    while (GIF_STAT & 0xC00) {
        if (count++ > DMA_TIMEOUT) {
            msg = "sceGsSyncPath: GIF does not terminate\r\n";
            goto timed_out;
        }
    }
    return 0;

timed_out:
    func_0012AAC8(msg);
    func_0012AAC8("\t<D1_CHCR=%08x:", D1_CHCR);
    func_0012AAC8("D1_TADR=%08x:", D1_TADR);
    func_0012AAC8("D1_MADR=%08x:", D1_MADR);
    func_0012AAC8("D1_QWC=%08x>\r\n", D1_QWC);
    func_0012AAC8("\t<D2_CHCR=%08x:", D2_CHCR);
    func_0012AAC8("D2_TADR=%08x:", D2_TADR);
    func_0012AAC8("D2_MADR=%08x:", D2_MADR);
    func_0012AAC8("D2_QWC=%08x>\r\n", D2_QWC);
    func_0012AAC8("\t<VIF1_STAT=%08x:", VIF1_STAT);
    func_0012AAC8("GIF_STAT=%08x>\r\n", GIF_STAT);
    return -1;
}

/* 0x00126908, 0x1E4 bytes. sceGsSetDefLoadImage: image upload packet: A+D tag (4 regs),
 * BITBLTBUF, TRXPOS, TRXREG, TRXDIR (host to local), then an IMAGE tag for w x h pixels of
 * format dpsm (in quadwords, must stay below 0x8000; else a message and 0). */
int func_00126908(u64 *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h)
{
    int qwc = 0;

    switch (dpsm) {
    case 0x00:      /* PSMCT32 */
    case 0x30:      /* PSMZ32 */
        qwc = (w * h) >> 2;
        break;
    case 0x01:      /* PSMCT24 */
    case 0x31:      /* PSMZ24 */
        qwc = (w * h * 3) >> 4;
        break;
    case 0x02:      /* PSMCT16 */
    case 0x0A:      /* PSMCT16S */
    case 0x32:      /* PSMZ16 */
    case 0x3A:      /* PSMZ16S */
        qwc = (w * h) >> 3;
        break;
    case 0x13:      /* PSMT8 */
    case 0x1B:      /* PSMT8H */
        qwc = (w * h) >> 4;
        break;
    case 0x14:      /* PSMT4 */
    case 0x24:      /* PSMT4HL */
    case 0x2C:      /* PSMT4HH */
        qwc = (w * h) >> 5;
        break;
    }
    if (qwc > 0x7FFF) {
        func_0012AAC8("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    lp[10] = 0;
    lp[11] = 0;
    lp[0] = 0;
    lp[1] = 0;
    lp[10] = (lp[10] & 0xF3FFFFFFFFFF8000ULL) | (u64)(qwc & 0x7FFF) | 0x0800000000008000ULL;
    lp[0] = (lp[0] & 0x0FFFFFFFFFFF8000ULL) | 0x1000000000000004ULL;
    lp[1] = (lp[1] & ~0xFULL) | 0xE;
    lp[2] = (u64)(((s64)dbp << 48) >> 16) | ((u64)(s64)dbw << 48) | ((u64)(s64)dpsm << 56);
    lp[3] = 0x50;                                           /* BITBLTBUF */
    lp[4] = (u64)(((s64)x << 48) >> 16) | ((u64)(s64)y << 48);
    lp[5] = 0x51;                                           /* TRXPOS */
    lp[6] = (u64)(s64)w | (u64)(((s64)h << 48) >> 16);
    lp[7] = 0x52;                                           /* TRXREG */
    lp[9] = 0x53;                                           /* TRXDIR */
    lp[8] = 0;
    __asm__ volatile("sync.l");
    return 6;
}

/* 0x00126AF0, 0x17C bytes. sceGsExecLoadImage: sends the 6-quadword set-up packet then the
 * image data (IMAGE tag NLOOP quadwords) through DMA channel 2, waiting for it in between (one
 * shared time-out count); -1 with a message after a time-out. */
int func_00126AF0(u64 *lp, void *src)
{
    u32 count = 0;

    while (D2_CHCR & 0x100) {
        if (count++ > DMA_TIMEOUT) {
            goto timed_out;
        }
    }
    D2_QWC = 6;
    D2_MADR = DMA_ADDR(lp);
    D2_CHCR = 0x101;
    while (D2_CHCR & 0x100) {
        if (count++ > DMA_TIMEOUT) {
            goto timed_out;
        }
    }
    D2_QWC = (u32)lp[10] & 0x7FFF;
    D2_MADR = DMA_ADDR(src);
    D2_CHCR = 0x101;
    return 0;

timed_out:
    func_0012AAC8("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
    return -1;
}

/* 0x00126C70, 0xA0 bytes. sceGsSyncVCallback: installs func as the vblank-start interrupt
 * handler (cause 2) in place of the previous one, or removes it when func is 0; returns the
 * previous callback. */
int (*func_00126C70(int (*func)(int)))(int)
{
    GsGParam *gp = func_00125860();
    int (*old)(int) = gp->vsync_func;

    if (func == 0) {
        func_001288C0(2);
        func_00127AE0(2, gp->vsync_id);
        gp->vsync_func = 0;
        gp->vsync_id = 0;
    } else {
        if (old != 0) {
            func_001288C0(2);
            func_00127AE0(2, gp->vsync_id);
        }
        gp->vsync_func = func;
        gp->vsync_id = func_00127AC0(2, func, -1);
        func_00128928(2);
    }
    return old;
}

/* 0x00126D10, 0x88 bytes. sceGsSetHalfOffset: XYOFFSET_1 so that (cx, cy) is the centre of the
 * scissor area, half a pixel lower when halfoff is set (odd field). */
void func_00126D10(u64 *draw, short cx, short cy, short halfoff)
{
    u64 scissor = draw[6];
    s64 ox = (s64)cx - (s64)((u64)(s64)(int)(((u32)(scissor >> 16) & 0x7FF) + 1) >> 1);
    s64 oy = (s64)cy - (s64)((u64)(s64)(int)(((u32)(scissor >> 48) & 0x7FF) + 1) >> 1);
    u64 yfield;

    if (halfoff != 0) {
        yfield = (u64)(oy * 16 + 8) << 32;
    } else {
        yfield = (u64)oy << 36;
    }
    draw[4] = (u64)(ox * 16) | yfield;
}

/* 0x00126D98, 0x1E0 bytes. sceGsSetDefDrawEnv2: drawing environment of context 2 (FRAME_2,
 * ZBUF_2, XYOFFSET_2, SCISSOR_2, PRMODECONT, COLCLAMP, DTHE, TEST_2); unlike context 1 the
 * frame width is w / 64 rounded down. */
int func_00126D98(u64 *draw, short psm, short w, short h, short ztest, short zpsm)
{
    draw[1] = 0x4D;
    draw[0] = ((u64)((w >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw[3] = 0x4F;
    if (ztest == 0) {
        draw[2] = (u64)(s64)(short)func_00125DC0(psm, w, h) | ((u64)(zpsm & 0xF) << 24)
                | 0x100000000ULL;
    } else {
        draw[2] = (u64)(s64)(short)func_00125DC0(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
    }
    draw[5] = 0x19;
    draw[4] = ((u64)(0x800 - (s64)(w >> 1)) << 4) | ((u64)(0x800 - (s64)(h >> 1)) << 36);
    draw[7] = 0x41;
    draw[6] = ((u64)(s64)(w - 1) << 16) | ((u64)(s64)(h - 1) << 48);
    draw[9] = 0x1A;
    draw[8] |= 1;
    draw[11] = 0x46;
    draw[10] |= 1;
    draw[13] = 0x45;
    if (psm & 2) {
        draw[12] |= 1;
    } else {
        draw[12] &= ~1ULL;
    }
    draw[15] = 0x48;
    if (ztest == 0) {
        draw[14] = 0x30000;
    } else {
        draw[14] = ((u64)(ztest & 3) << 17) | 0x10000;
    }
    __asm__ volatile("sync.l");
    return 8;
}

/* 0x00126F78, 0x88 bytes. sceGsSetHalfOffset2: same as sceGsSetHalfOffset for a context 2
 * drawing environment (XYOFFSET_2 at the same place). */
void func_00126F78(u64 *draw, short cx, short cy, short halfoff)
{
    u64 scissor = draw[6];
    s64 ox = (s64)cx - (s64)((u64)(s64)(int)(((u32)(scissor >> 16) & 0x7FF) + 1) >> 1);
    s64 oy = (s64)cy - (s64)((u64)(s64)(int)(((u32)(scissor >> 48) & 0x7FF) + 1) >> 1);
    u64 yfield;

    if (halfoff != 0) {
        yfield = (u64)(oy * 16 + 8) << 32;
    } else {
        yfield = (u64)oy << 36;
    }
    draw[4] = (u64)(ox * 16) | yfield;
}

/* 0x00127000, 0x2E4 bytes. sceGsSetDefDBuffDc: double buffer drawing with both contexts (two
 * display environments, two GIF tag + context 1 + context 2 (+ clear) packets at +0x50 /
 * +0x1C0); the second frame buffer goes after the first unless in interlaced field mode. */
void func_00127000(u8 *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    GsGParam *gp = func_00125860();
    int x0;
    int y0;
    int zb;
    u64 nloop;
    u64 fbp;

    func_00125988((u64 *)db, psm, w, h, 0, 0);
    func_00125988((u64 *)(db + 0x28), psm, w, h, 0, 0);
    func_00125E88((u64 *)(db + 0x60), psm, w, h, ztest, zpsm);
    func_00126D98((u64 *)(db + 0xE0), psm, w, h, ztest, zpsm);
    func_00125E88((u64 *)(db + 0x1D0), psm, w, h, ztest, zpsm);
    func_00126D98((u64 *)(db + 0x250), psm, w, h, ztest, zpsm);
    if (clear != 0) {
        y0 = 0x800 - (h >> 1);
        x0 = 0x800 - (w >> 1);
        func_00126070((u64 *)(db + 0x160), ztest, x0, y0, w, h, 0, 0, 0, 0, 0);
        func_00126070((u64 *)(db + 0x2D0), ztest, x0, y0, w, h, 0, 0, 0, 0, 0);
    }
    nloop = (clear != 0) ? 0x16 : 0x10;
    set_ad_giftag((u64 *)(db + 0x50), nloop);
    set_ad_giftag((u64 *)(db + 0x1C0), nloop);

    zb = func_00125DC0(psm, w, h);
    if ((gp->interlace == 1 && gp->ffmode == 1) || gp->interlace == 0) {
        fbp = (u64)(s64)(zb >> 1) & 0x1FF;
        *(u64 *)(db + 0xE0) = (*(u64 *)(db + 0xE0) & ~0x1FFULL) | fbp;
        *(u64 *)(db + 0x38) = (*(u64 *)(db + 0x38) & ~0x1FFULL) | ((short)(zb >> 1) & 0x1FF);
        *(u64 *)(db + 0x60) = (*(u64 *)(db + 0x60) & ~0x1FFULL) | fbp;
    }
}

/* 0x001272E8, 0x5C bytes. sceGsSwapDBuffDc: shows display environment id & 1 and sends the
 * matching two-context drawing packet. */
void func_001272E8(u8 *db, int id)
{
    id &= 1;
    func_00125D00((u64 *)(db + id * 0x28));
    if (id) {
        func_00126178((u64 *)(db + 0x1C0));
    } else {
        func_00126178((u64 *)(db + 0x50));
    }
}

/* ======================================================================= libipu */

/* 0x00127348, 0x74 bytes. Writes the CHCR of DMA channel 3 (IPU_FROM) with the DMAC suspended
 * (ENABLEW bit 16) and interrupts off. */
void func_00127348(u32 chcr)
{
    int was_on = func_00131EA0();

    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (was_on) {
        func_00131EF0();
    }
}

/* 0x001273C0, 0x74 bytes. Writes the CHCR of DMA channel 4 (IPU_TO) with the DMAC suspended
 * and interrupts off. */
void func_001273C0(u32 chcr)
{
    int was_on = func_00131EA0();

    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (was_on) {
        func_00131EF0();
    }
}

/* 0x00127438, 0xE4 bytes. sceIpuStopDMA: stops the IPU_TO channel and saves its MADR, TADR,
 * QWC, CHCR, waits for the IPU input FIFO to drain, stops IPU_FROM and saves its MADR, QWC,
 * CHCR, then IPU_BP and IPU_CTRL (env = 9 words). */
void func_00127438(u32 *env)
{
    func_001273C0(1);
    env[0] = D4_MADR;
    env[1] = D4_TADR;
    env[2] = D4_QWC;
    env[3] = D4_CHCR;
    while (IPU_CTRL & 0xF0) {
    }
    func_00127348(0);
    env[4] = D3_MADR;
    env[5] = D3_QWC;
    env[6] = D3_CHCR;
    env[7] = IPU_BP;
    env[8] = IPU_CTRL;
}

/* 0x00127520, 0x150 bytes. sceIpuRestartDMA: restarts the IPU_FROM transfer saved by
 * sceIpuStopDMA, re-feeds the bit position (BCLR command with the saved BP), and restarts
 * IPU_TO backed up by the quadwords that were still in the FIFO. */
void func_00127520(u32 *env)
{
    u32 bp = env[7];
    u32 fifo = ((bp >> 16) & 3) + ((bp >> 8) & 0xF);
    u32 qwc = env[2] + fifo;
    u32 madr = env[0] - fifo * 16;

    if (env[4] != 0 && env[5] != 0) {
        D3_MADR = env[4];
        D3_QWC = env[5];
        func_00127348(env[6] | 0x100);
    }
    while ((int)IPU_CTRL < 0) {
    }
    IPU_CMD = bp & 0x7F;
    while ((int)IPU_CTRL < 0) {
    }
    if (madr == 0 || qwc == 0) {
        return;
    }
    D4_MADR = madr;
    D4_TADR = env[1];
    D4_QWC = qwc;
    func_001273C0(env[3] | 0x100);
}

/* 0x00127670, 0x68 bytes. sceIpuSync: mode 0 waits until the IPU is not busy and returns 0;
 * mode 1 returns the busy bit (IPU_CTRL bit 31); other modes 0. The time-out is not read. */
int func_00127670(int mode, int timeout)
{
    if (mode == 0) {
        while ((int)IPU_CTRL < 0) {
        }
        return 0;
    }
    if (mode == 1) {
        return IPU_CTRL >> 31;
    }
    return 0;
}

/* 0x001276D8, 0x74 bytes. Second copy of the IPU_TO CHCR writer (static in another libipu
 * object): writes channel 4's CHCR with the DMAC suspended and interrupts off. */
void func_001276D8(u32 chcr)
{
    int was_on = func_00131EA0();

    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~0x10000;
    if (was_on) {
        func_00131EF0();
    }
}

#endif /* SW2E_PC */
