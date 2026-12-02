/*
 * libgcc_soft.c - newlib stdio helpers (_write_r, __swsetup) and libgcc run-time support: 64-bit
 * integer multiply / divide, soft-float double (dp-bit) and single (fp-bit) pack / unpack, add,
 * subtract, multiply and conversions, 0x00122B10-0x0012518C.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * The EE has a single-precision FPU only: doubles are soft-float and travel as 64-bit integers in
 * one general register (a0, a1, v0). They are written here as u64 bit patterns. This dp-bit build
 * flushes denormals to zero and truncates (no rounding); the fp-bit single build knows only zero
 * and normal numbers.
 */

#define SW2E_FILE_LIBGCC_SOFT_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

/* ---- newlib structures (offsets from the machine code) ---- */

typedef struct SBuf {
    u8 *base;                   /* +0x00 */
    int size;                   /* +0x04 */
} SBuf;

typedef struct SFile {
    u8 *p;                      /* +0x00 current position */
    int r;                      /* +0x04 read space left */
    int w;                      /* +0x08 write space left */
    short flags;                /* +0x0C __SLBF 1, __SNBF 2, __SRD 4, __SWR 8, __SRW 0x10, __SEOF 0x20 */
    short file;                 /* +0x0E */
    SBuf bf;                    /* +0x10 buffer */
    int lbfsize;                /* +0x18 */
    void *cookie;               /* +0x1C */
    void *read;                 /* +0x20 */
    void *write;                /* +0x24 */
    void *seek;                 /* +0x28 */
    void *close;                /* +0x2C */
    SBuf ub;                    /* +0x30 ungetc buffer */
    u8 *up;                     /* +0x38 */
    int ur;                     /* +0x3C */
    u8 ubuf[3];                 /* +0x40 */
    u8 nbuf[1];                 /* +0x43 */
    SBuf lb;                    /* +0x44 */
    int blksize;                /* +0x4C */
    int offset;                 /* +0x50 */
    u8 *data;                   /* +0x54 struct _reent * */
} SFile;

#define REENT_ERRNO(r)    (*(int *)((r) + 0x00))
#define REENT_DIDINIT(r)  (*(int *)((r) + 0x38))   /* __sdidinit */

#define g_errno       (*(int *)0x007BFF44)          /* global errno set by the system calls */
#define g_impure_ptr  (*(u8 **)0x00403568)          /* _impure_ptr */

/* ---- soft-float numbers (libgcc fp-bit.c fp_number_type) ---- */

enum { CLASS_SNAN = 0, CLASS_QNAN = 1, CLASS_ZERO = 2, CLASS_NUMBER = 3, CLASS_INFINITY = 4 };

typedef struct FpD {            /* double: fraction has IMPLICIT_1 at bit 60, 8 guard bits */
    int cls;                    /* +0x00 */
    int sign;                   /* +0x04 */
    int normal_exp;             /* +0x08 */
    int pad;                    /* +0x0C */
    u64 fraction;               /* +0x10 */
} FpD;

typedef struct FpF {            /* single: fraction has the implicit 1 at bit 30, 7 guard bits */
    int cls;                    /* +0x00 */
    int sign;                   /* +0x04 */
    int normal_exp;             /* +0x08 */
    u32 fraction;               /* +0x0C */
} FpF;

#define D_IMPLICIT_1  0x1000000000000000ULL
#define D_IMPLICIT_2  0x2000000000000000ULL
#define D_QUIET_NAN   0x0008000000000000ULL
#define D_FRACMASK    0x000FFFFFFFFFFFFFULL

#define g_thenan_df   ((FpD *)0x004231F8)           /* __thenan_df: the NaN returned by 0*inf etc. */

#define DBL_65536     0x40F0000000000000ULL         /* 65536.0 */
#define DBL_2POW32    0x41F0000000000000ULL         /* 4294967296.0 */
#define DBL_2POWM32   0x3DF0000000000000ULL         /* 1.0 / 4294967296.0 */

/* ---- callees outside this file ---- */
int func_001283A8(int fd, void *buf, int len);                    /* _write (host stdout/stderr) */
void func_0011D110(u8 *reent);                                    /* __sinit */
void func_0011D1A0(u8 *reent, void *p);                           /* _free_r */
void func_0011DC28(SFile *fp);                                    /* __smakebuf */
u64 func_00125450(int v);                                         /* __floatsidf */
int func_00125400(u64 a, u64 b);                                  /* __cmpdf2 */
int func_00125630(u64 a);                                         /* __fixdfsi */
u64 func_001255A8(int cls, int sign, int exp, u64 fraction);      /* __make_dp */
float func_001255D8(u64 a);                                       /* __truncdfsf2 */

/* ---- functions of this file ---- */
int func_00122B10(u8 *reent, int fd, void *buf, int cnt);
int func_00122B70(SFile *fp);
s64 func_00122C80(s64 a, s64 b);
s64 func_00122CF8(s64 a, s64 b);
s64 func_00123390(s64 a, s64 b);
u64 func_00123A20(u64 a, u64 b);
u64 func_00123FA0(u64 a, u64 b);
u64 func_00124508(s64 v);
float func_001245B0(s64 v);
u64 func_00124698(u64 a);
u64 func_001247B0(float f);
float func_001248D8(FpF *src);
void func_00124990(u32 *src, FpF *dst);
float func_001249F0(int cls, int sign, int exp, u32 fraction);
u64 func_00124A20(float f);
u64 func_00124A60(FpD *src);
void func_00124B38(u64 *src, FpD *dst);
FpD *func_00124BF8(FpD *a, FpD *b, FpD *tmp);
u64 func_00124E58(u64 a, u64 b);
u64 func_00124EB0(u64 a, u64 b);
u64 func_00124F18(u64 a, u64 b);

/* 0x00122B10, 0x60 bytes. _write_r: clears errno, calls _write(fd, buf, cnt) and, when it fails
 * with errno set, copies errno into the reentrancy structure. Returns _write's result. */
int func_00122B10(u8 *reent, int fd, void *buf, int cnt)
{
    int ret;

    g_errno = 0;
    ret = func_001283A8(fd, buf, cnt);
    if (ret == -1 && g_errno != 0) {
        REENT_ERRNO(reent) = g_errno;
    }
    return ret;
}

/* 0x00122B70, 0x10C bytes. __swsetup: makes a stream ready for writing (runs __sinit once, drops
 * read state and the ungetc buffer, allocates a buffer, sets the write space). Returns 0, or -1
 * when the stream cannot be written. */
int func_00122B70(SFile *fp)
{
    u8 *data;

    data = fp->data;
    if (data == 0) {
        data = g_impure_ptr;
        fp->data = data;
    }
    if (REENT_DIDINIT(data) == 0) {
        func_0011D110(data);
    }

    if ((fp->flags & 0x8) == 0) {               /* not __SWR yet */
        if ((fp->flags & 0x10) == 0) {          /* not __SRW: read only */
            return -1;
        }
        if (fp->flags & 0x4) {                  /* __SRD: drop the read state */
            if (fp->ub.base != 0) {
                if (fp->ub.base != fp->ubuf) {
                    func_0011D1A0(fp->data, fp->ub.base);
                }
                fp->ub.base = 0;
            }
            fp->flags &= ~0x24;                 /* ~(__SRD | __SEOF) */
            fp->r = 0;
            fp->p = fp->bf.base;
        }
        fp->flags |= 0x8;
    }

    if (fp->bf.base == 0) {
        func_0011DC28(fp);
    }

    if (fp->flags & 0x1) {                      /* __SLBF: line buffered */
        fp->w = 0;
        fp->lbfsize = -fp->bf.size;
    } else if (fp->flags & 0x2) {               /* __SNBF: unbuffered */
        fp->w = 0;
    } else {
        fp->w = fp->bf.size;
    }
    return 0;
}

/* 0x00122C80, 0x74 bytes. __muldi3: low 64 bits of a 64 x 64-bit product, from the 32-bit halves
 * (multu low x low, plus both cross products into the high word). */
s64 func_00122C80(s64 a, s64 b)
{
    u32 al = (u32)a;
    u32 ah = (u32)((u64)a >> 32);
    u32 bl = (u32)b;
    u32 bh = (u32)((u64)b >> 32);
    u64 low;
    u32 high;

    low = (u64)al * (u64)bl;
    high = (u32)(low >> 32) + al * bh + ah * bl;
    return (s64)(((u64)high << 32) | (u32)low);
}

/* Unsigned 64-bit division with remainder, shared by the four division helpers below. The
 * original is libgcc's __udivmoddi4 (32-bit words, normalisation by the __clz_tab table at
 * 0x00420000 region); any exact algorithm gives the same results. For a zero divisor the original
 * divides by zero (R5900 divu gives undefined values, no trap): here the quotient is all ones and
 * the remainder is the dividend. */
static u64 udivmod64(u64 n, u64 d, u64 *rem)
{
    u64 q = 0;
    u64 r = 0;
    int i;

    if (d == 0) {
        if (rem != 0) {
            *rem = n;
        }
        return ~(u64)0;
    }
    for (i = 63; i >= 0; i--) {
        r = (r << 1) | ((n >> i) & 1);
        if (r >= d) {
            r -= d;
            q |= (u64)1 << i;
        }
    }
    if (rem != 0) {
        *rem = r;
    }
    return q;
}

/* 0x00122CF8, 0x694 bytes. __divdi3: signed 64-bit quotient (truncated toward zero): both
 * operands made positive, unsigned division, result negated when the signs differ. */
s64 func_00122CF8(s64 a, s64 b)
{
    int neg = 0;
    u64 ua = (u64)a;
    u64 ub = (u64)b;
    u64 q;

    if (a < 0) {
        neg = ~neg;
        ua = (u64)0 - ua;
    }
    if (b < 0) {
        neg = ~neg;
        ub = (u64)0 - ub;
    }
    q = udivmod64(ua, ub, 0);
    if (neg) {
        q = (u64)0 - q;
    }
    return (s64)q;
}

/* 0x00123390, 0x690 bytes. __moddi3: signed 64-bit remainder (sign of the dividend). */
s64 func_00123390(s64 a, s64 b)
{
    int neg = 0;
    u64 ua = (u64)a;
    u64 ub = (u64)b;
    u64 r;

    if (a < 0) {
        neg = ~neg;
        ua = (u64)0 - ua;
    }
    if (b < 0) {
        ub = (u64)0 - ub;
    }
    udivmod64(ua, ub, &r);
    if (neg) {
        r = (u64)0 - r;
    }
    return (s64)r;
}

/* 0x00123A20, 0x57C bytes. __udivdi3: unsigned 64-bit quotient. */
u64 func_00123A20(u64 a, u64 b)
{
    return udivmod64(a, b, 0);
}

/* 0x00123FA0, 0x568 bytes. __umoddi3: unsigned 64-bit remainder. */
u64 func_00123FA0(u64 a, u64 b)
{
    u64 r;

    udivmod64(a, b, &r);
    return r;
}

/* 0x00124508, 0xA8 bytes. __floatdidf: signed 64-bit integer to double, as
 * high word * 65536 * 65536 + low word (taken unsigned). */
u64 func_00124508(s64 v)
{
    u64 hi;
    u64 lo;
    int low = (int)v;

    hi = func_00125450((int)(v >> 32));
    hi = func_00124F18(hi, DBL_65536);
    hi = func_00124F18(hi, DBL_65536);
    lo = func_00125450(low);
    if (low < 0) {
        lo = func_00124E58(lo, DBL_2POW32);
    }
    return func_00124E58(hi, lo);
}

/* 0x001245B0, 0xE8 bytes. __floatdisf: signed 64-bit integer to float. Values beyond +-(2^53 - 1)
 * with low 11 bits set get bit 11 set first (sticky bit so the double step does not lose them),
 * then the double from the halves is narrowed to float. */
float func_001245B0(s64 v)
{
    u64 u = (u64)v;
    u64 hi;
    u64 lo;
    int low;

    if (u + 0x001FFFFFFFFFFFFFULL > 0x003FFFFFFFFFFFFEULL && (u & 0x7FF) != 0) {
        u |= 0x800;
    }
    hi = func_00125450((int)((s64)u >> 32));
    hi = func_00124F18(hi, DBL_65536);
    hi = func_00124F18(hi, DBL_65536);
    low = (int)u;
    lo = func_00125450(low);
    if (low < 0) {
        lo = func_00124E58(lo, DBL_2POW32);
    }
    return func_001255D8(func_00124E58(hi, lo));
}

/* 0x00124698, 0x118 bytes. __fixunsdfdi: double to unsigned 64-bit integer (0 for negative
 * values): high word from a / 2^32, then the rest added or subtracted as a 32-bit value. */
u64 func_00124698(u64 a)
{
    u64 v;
    u64 d;

    if (func_00125400(a, 0) < 0) {
        return 0;
    }
    v = (u64)(u32)func_00125630(func_00124F18(a, DBL_2POWM32)) << 32;
    if ((s64)v < 0) {
        d = func_00124508((s64)((v >> 1) | (v & 1)));
        d = func_00124E58(d, d);
    } else {
        d = func_00124508((s64)v);
    }
    a = func_00124EB0(a, d);
    if (func_00125400(a, 0) < 0) {
        v -= (u32)func_00125630(func_00124EB0(0, a));
    } else {
        v += (u32)func_00125630(a);
    }
    return v;
}

/* 0x001247B0, 0x128 bytes. __fixunssfdi: float to unsigned 64-bit integer (through a double,
 * same steps as __fixunsdfdi). */
u64 func_001247B0(float f)
{
    u64 a;
    u64 v;
    u64 d;

    a = func_00124A20(f);
    if (func_00125400(a, 0) < 0) {
        return 0;
    }
    v = (u64)(u32)func_00125630(func_00124F18(a, DBL_2POWM32)) << 32;
    if ((s64)v < 0) {
        d = func_00124508((s64)((v >> 1) | (v & 1)));
        d = func_00124E58(d, d);
    } else {
        d = func_00124508((s64)v);
    }
    a = func_00124EB0(a, d);
    if (func_00125400(a, 0) < 0) {
        v -= (u32)func_00125630(func_00124EB0(0, a));
    } else {
        v += (u32)func_00125630(a);
    }
    return v;
}

/* 0x001248D8, 0xB0 bytes. pack_f (single): builds a float from an unpacked number. Zero, a zero
 * fraction or an exponent below -126 give zero; above 128 gives the all-ones exponent with a
 * zero fraction (this build has no NaN / infinity classes). Truncates the 7 guard bits. */
float func_001248D8(FpF *src)
{
    union { u32 i; float f; } out;
    u32 fraction = src->fraction;
    u32 exp = 0;
    int e;

    if (src->cls == CLASS_ZERO) {
        fraction = 0;
    } else if (fraction != 0) {
        e = src->normal_exp;
        if (e < -126) {
            fraction = 0;
        } else if (e > 128) {
            exp = 0xFF;
            fraction = 0;
        } else {
            exp = e + 127;
            if (e == 128 && (int)fraction < 0) {
                fraction = 0;
            } else {
                fraction >>= 7;
            }
        }
    }
    out.i = (fraction & 0x7FFFFF) | ((exp & 0xFF) << 23) | ((u32)src->sign << 31);
    return out.f;
}

/* 0x00124990, 0x5C bytes. unpack_f (single): splits float bits into sign, class (zero when the
 * exponent field is 0, else number), unbiased exponent and fraction with the implicit 1 at bit
 * 30. */
void func_00124990(u32 *src, FpF *dst)
{
    u32 bits = *src;
    u32 exp = (bits >> 23) & 0xFF;

    dst->sign = bits >> 31;
    if (exp == 0) {
        dst->cls = CLASS_ZERO;
        return;
    }
    dst->normal_exp = exp - 127;
    dst->cls = CLASS_NUMBER;
    dst->fraction = ((bits & 0x7FFFFF) << 7) | 0x40000000;
}

/* 0x001249F0, 0x2C bytes. __make_fp: packs (class, sign, exponent, fraction) into a float. */
float func_001249F0(int cls, int sign, int exp, u32 fraction)
{
    FpF n;

    n.cls = cls;
    n.sign = sign;
    n.normal_exp = exp;
    n.fraction = fraction;
    return func_001248D8(&n);
}

/* 0x00124A20, 0x3C bytes. __extendsfdf2: float (f12) to double: unpacks it and rebuilds it as a
 * double with the fraction moved up 30 bits. */
u64 func_00124A20(float f)
{
    union { float f; u32 i; } in;
    FpF n;

    in.f = f;
    func_00124990(&in.i, &n);
    return func_001255A8(n.cls, n.sign, n.normal_exp, (u64)n.fraction << 30);
}

/* 0x00124A60, 0xD8 bytes. pack_d (double): builds double bits from an unpacked number. NaNs keep
 * their fraction with the quiet bit set; infinity and overflow give infinity; zero, a zero
 * fraction or an exponent below -1022 give zero (no denormals); the 8 guard bits are truncated. */
u64 func_00124A60(FpD *src)
{
    u64 fraction = src->fraction;
    u64 exp = 0;
    int e;

    if ((u32)src->cls < 2) {
        exp = 0x7FF;
        fraction |= D_QUIET_NAN;
    } else if (src->cls == CLASS_INFINITY) {
        exp = 0x7FF;
        fraction = 0;
    } else if (src->cls == CLASS_ZERO) {
        fraction = 0;
    } else if (fraction != 0) {
        e = src->normal_exp;
        if (e < -1022) {
            fraction = 0;
        } else if (e < 1024) {
            exp = (u64)(s64)(e + 1023);
            fraction >>= 8;
        } else {
            exp = 0x7FF;
            fraction = 0;
        }
    }
    return (fraction & D_FRACMASK) | ((exp & 0x7FF) << 52) | ((u64)(s64)src->sign << 63);
}

/* 0x00124B38, 0xBC bytes. unpack_d (double): splits double bits into sign, class, unbiased
 * exponent and fraction (implicit 1 at bit 60, 8 guard bits). A zero exponent field is zero
 * (denormals flushed); 0x7FF is infinity or a quiet / signalling NaN. */
void func_00124B38(u64 *src, FpD *dst)
{
    u64 bits = *src;
    u32 exp = (u32)(bits >> 52) & 0x7FF;
    u64 fraction = bits & D_FRACMASK;

    dst->sign = (int)(bits >> 63);
    if (exp == 0) {
        dst->cls = CLASS_ZERO;
        return;
    }
    if (exp != 0x7FF) {
        dst->fraction = (fraction << 8) | D_IMPLICIT_1;
        dst->normal_exp = exp - 1023;
        dst->cls = CLASS_NUMBER;
        return;
    }
    dst->normal_exp = 1023;
    if (fraction == 0) {
        dst->fraction = D_IMPLICIT_1;
        dst->cls = CLASS_INFINITY;
        return;
    }
    dst->cls = (bits & D_QUIET_NAN) ? CLASS_QNAN : CLASS_SNAN;
    dst->fraction = fraction;
}

/* 0x00124BF8, 0x25C bytes. _fpadd_parts: adds two unpacked doubles. Returns a, b, tmp (filled)
 * or the shared NaN (inf - inf). Exponents are aligned with sticky right shifts; the result is
 * normalised so the implicit 1 sits at bit 60. */
FpD *func_00124BF8(FpD *a, FpD *b, FpD *tmp)
{
    int a_exp;
    int b_exp;
    u64 a_frac;
    u64 b_frac;
    s64 t;
    int diff;

    if ((u32)a->cls < 2) {
        return a;
    }
    if ((u32)b->cls < 2) {
        return b;
    }
    if (a->cls == CLASS_INFINITY) {
        if (b->cls == CLASS_INFINITY && a->sign != b->sign) {
            return g_thenan_df;
        }
        return a;
    }
    if (b->cls == CLASS_INFINITY) {
        return b;
    }
    if (b->cls == CLASS_ZERO) {
        if (a->cls == CLASS_ZERO) {
            *tmp = *a;
            tmp->sign = a->sign & b->sign;
            return tmp;
        }
        return a;
    }
    if (a->cls == CLASS_ZERO) {
        return b;
    }

    a_exp = a->normal_exp;
    b_exp = b->normal_exp;
    a_frac = a->fraction;
    b_frac = b->fraction;

    diff = a_exp - b_exp;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff < 64) {
        while (a_exp > b_exp) {
            b_exp++;
            b_frac = (b_frac & 1) | (b_frac >> 1);
        }
        while (b_exp > a_exp) {
            a_exp++;
            a_frac = (a_frac & 1) | (a_frac >> 1);
        }
    } else if (a_exp > b_exp) {
        b_frac = 0;
    } else {
        a_exp = b_exp;
        a_frac = 0;
    }

    if (a->sign != b->sign) {
        if (a->sign) {
            t = (s64)(b_frac - a_frac);
        } else {
            t = (s64)(a_frac - b_frac);
        }
        if (t < 0) {
            tmp->sign = 1;
            tmp->normal_exp = a_exp;
            tmp->fraction = (u64)-t;
        } else {
            tmp->normal_exp = a_exp;
            tmp->fraction = (u64)t;
            tmp->sign = 0;
        }
        while (tmp->fraction - 1 < D_IMPLICIT_1 - 1) {    /* 0 < fraction < IMPLICIT_1 */
            tmp->fraction <<= 1;
            tmp->normal_exp--;
        }
    } else {
        tmp->sign = a->sign;
        tmp->normal_exp = a_exp;
        tmp->fraction = a_frac + b_frac;
    }
    tmp->cls = CLASS_NUMBER;
    if (tmp->fraction >= D_IMPLICIT_2) {
        tmp->fraction = (tmp->fraction & 1) | (tmp->fraction >> 1);
        tmp->normal_exp++;
    }
    return tmp;
}

/* 0x00124E58, 0x58 bytes. __adddf3: soft-float double addition. */
u64 func_00124E58(u64 a, u64 b)
{
    FpD na;
    FpD nb;
    FpD tmp;

    func_00124B38(&a, &na);
    func_00124B38(&b, &nb);
    return func_00124A60(func_00124BF8(&na, &nb, &tmp));
}

/* 0x00124EB0, 0x64 bytes. __subdf3: soft-float double subtraction (addition with b's sign
 * flipped). */
u64 func_00124EB0(u64 a, u64 b)
{
    FpD na;
    FpD nb;
    FpD tmp;

    func_00124B38(&a, &na);
    func_00124B38(&b, &nb);
    nb.sign ^= 1;
    return func_00124A60(func_00124BF8(&na, &nb, &tmp));
}

/* 0x00124F18, 0x284 bytes. __muldf3: soft-float double multiplication (_fpmul_parts inlined):
 * special classes first (NaN, inf x 0 = NaN, inf, zero), then a 64 x 64 -> 128-bit fraction
 * product from four __muldi3 calls, normalised without rounding. */
u64 func_00124F18(u64 a, u64 b)
{
    FpD na;
    FpD nb;
    FpD tmp;
    FpD *res;
    u64 pp_ll, pp_hl, pp_lh, pp_hh;
    u64 mid;
    u64 low;
    u64 high;
    int exp;

    func_00124B38(&a, &na);
    func_00124B38(&b, &nb);

    if ((u32)na.cls < 2) {
        na.sign = na.sign != nb.sign;
        res = &na;
    } else if ((u32)nb.cls < 2) {
        nb.sign = na.sign != nb.sign;
        res = &nb;
    } else if (na.cls == CLASS_INFINITY) {
        if (nb.cls == CLASS_ZERO) {
            res = g_thenan_df;
        } else {
            na.sign = na.sign != nb.sign;
            res = &na;
        }
    } else if (nb.cls == CLASS_INFINITY) {
        if (na.cls == CLASS_ZERO) {
            res = g_thenan_df;
        } else {
            nb.sign = na.sign != nb.sign;
            res = &nb;
        }
    } else if (na.cls == CLASS_ZERO) {
        na.sign = na.sign != nb.sign;
        res = &na;
    } else if (nb.cls == CLASS_ZERO) {
        nb.sign = na.sign != nb.sign;
        res = &nb;
    } else {
        pp_ll = (u64)func_00122C80((s64)(nb.fraction & 0xFFFFFFFFULL), (s64)(na.fraction & 0xFFFFFFFFULL));
        pp_hl = (u64)func_00122C80((s64)(nb.fraction >> 32), (s64)(na.fraction & 0xFFFFFFFFULL));
        pp_lh = (u64)func_00122C80((s64)(nb.fraction & 0xFFFFFFFFULL), (s64)(na.fraction >> 32));
        mid = pp_hl + pp_lh;
        pp_hh = (u64)func_00122C80((s64)(nb.fraction >> 32), (s64)(na.fraction >> 32));
        low = pp_ll + (mid << 32);
        high = ((u64)(mid < pp_hl) << 32) + (u64)(low < pp_ll) + (mid >> 32) + pp_hh;

        exp = na.normal_exp + nb.normal_exp + 4;
        tmp.sign = na.sign != nb.sign;
        while (high >= D_IMPLICIT_2) {
            exp++;
            if (high & 1) {
                low = (low >> 1) | 0x8000000000000000ULL;
            }
            high >>= 1;
        }
        while (high < D_IMPLICIT_1) {
            high <<= 1;
            exp--;
            if (low & 0x8000000000000000ULL) {
                high |= 1;
            }
            low <<= 1;
        }
        tmp.normal_exp = exp;
        tmp.fraction = high;
        tmp.cls = CLASS_NUMBER;
        res = &tmp;
    }
    return func_00124A60(res);
}

#endif /* SW2E_PC */
