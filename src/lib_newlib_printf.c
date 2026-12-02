/*
 * lib_newlib_printf.c - newlib (libc/libm): printf family (_vfprintf_r and its helpers cvt and
 * exponent, printf, _printf_r, sprintf, _sprintf_r, vfprintf, __sbprintf, __sprint), stdio cookie
 * functions (__sread, __swrite, __sseek, __sclose), reentrant system call wrappers (_read_r,
 * _sbrk_r), strtoll / _strtoll_r, toupper, and double / float helpers (mprec d2b, ratio, tens,
 * copysign, isinf, isnan, scalbn, copysignf, scalbnf).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_NEWLIB_PRINTF_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* ---------------------------------------------------------------------------------------------
 * newlib structures (layouts read from the field offsets the code uses)
 * ------------------------------------------------------------------------------------------ */

/* struct __sFILE (0x58 bytes). */
typedef struct SFile {
    u8 *p;                  /* 0x00 current position in the buffer */
    int r;                  /* 0x04 read space left */
    int w;                  /* 0x08 write space left */
    short flags;            /* 0x0C __SWR 0x8, __SNBF 0x2, __SRW 0x10, __SERR 0x40, __SAPP 0x100,
                               __SSTR 0x200, __SOFF 0x1000 */
    short file;             /* 0x0E file descriptor */
    u8 *bf_base;            /* 0x10 buffer */
    int bf_size;            /* 0x14 */
    int lbfsize;            /* 0x18 */
    void *cookie;           /* 0x1C */
    int (*read)();          /* 0x20 */
    int (*write)();         /* 0x24 */
    int (*seek)();          /* 0x28 */
    int (*close)();         /* 0x2C */
    u8 *ub_base;            /* 0x30 ungetc buffer */
    int ub_size;            /* 0x34 */
    u8 *up;                 /* 0x38 */
    int ur;                 /* 0x3C */
    u8 ubuf[3];             /* 0x40 */
    u8 nbuf[1];             /* 0x43 */
    u8 *lb_base;            /* 0x44 fgetline buffer */
    int lb_size;            /* 0x48 */
    int blksize;            /* 0x4C */
    int offset;             /* 0x50 current file offset (valid with __SOFF) */
    struct Reent *data;     /* 0x54 reentrancy structure of the stream */
} SFile;

#define SF_NBF 0x0002
#define SF_WR  0x0008
#define SF_RW  0x0010
#define SF_ERR 0x0040
#define SF_APP 0x0100
#define SF_STR 0x0200
#define SF_OFF 0x1000

/* struct _reent: only the fields used here. */
typedef struct Reent {
    int err;                /* 0x00 _errno */
    SFile *in;              /* 0x04 _stdin */
    SFile *out;             /* 0x08 _stdout */
    SFile *errf;            /* 0x0C _stderr */
    u8 pad10[0x28];
    int sdidinit;           /* 0x38 __sdidinit */
} Reent;

/* mprec big integer. */
typedef struct Bigint {
    struct Bigint *next;    /* 0x00 */
    int k;                  /* 0x04 */
    int maxwds;             /* 0x08 */
    int sign;               /* 0x0C */
    int wds;                /* 0x10 */
    u32 x[1];               /* 0x14 */
} Bigint;

/* One output piece of __sprint / __sfvwrite. */
typedef struct {
    const char *base;
    int len;
} Iov;

typedef struct {
    Iov *iov;
    int iovcnt;
    int resid;
} Uio;

/* A double seen as its two words (little endian: w[1] holds sign, exponent and high mantissa). */
typedef union {
    double d;
    u32 w[2];
} DBits;

typedef union {
    float f;
    u32 w;
} FBits;

/*
 * Argument lists as the library sees them: the EE GCC EABI (64-bit registers) spills the unnamed
 * arguments a0-a3/t0-t3 into consecutive 8-byte slots and passes the address of the first one;
 * every argument (int, pointer, long long, double) takes one slot.
 */
typedef u8 *VaList;
#define VA_START(ap, last) ((ap) = (VaList)__builtin_next_arg(last))
#define VA_SLOT(ap, T)     (*(T *)(((ap) += 8) - 8))

/* ---------------------------------------------------------------------------------------------
 * Globals
 * ------------------------------------------------------------------------------------------ */

extern Reent *g_00403568;           /* _impure_ptr */
extern int g_00403570;              /* __mb_cur_max */
extern const char g_004228E0[];     /* _ctype_ (indexed from +1: 1 upper, 2 lower, 4 digit,
                                       8 space) */
extern const double g_00422AA8[];   /* mprec tens: 1e0 .. 1e22 */
extern int g_007BFF44;              /* errno of the system call layer */

#define CTYPE(c) ((u8)g_004228E0[1 + (c)])

/* ---------------------------------------------------------------------------------------------
 * Callees outside the packet
 * ------------------------------------------------------------------------------------------ */

char *func_0011BAC0(Reent *ptr, double d, int mode, int ndigits, int *decpt, int *sign,
                    char **rve);                                    /* _dtoa_r */
int func_0011B838(Reent *ptr, int fd);                              /* _close_r */
int func_0011CDE8(SFile *fp);                                       /* fflush */
void func_0011D110(Reent *ptr);                                     /* __sinit */
int func_0011D668(SFile *fp, Uio *uio);                             /* __sfvwrite */
char **func_0011DBA8(void);                                         /* localeconv (first field =
                                                                       decimal_point) */
int func_0011DBC8(Reent *ptr, int fd, int offset, int whence);      /* _lseek_r */
int func_0011E9D0(Reent *ptr, int *wc, const char *s, int n, int *state); /* _mbtowc_r */
void *func_0011EA08(const void *s, int c, int n);                   /* memchr */
Bigint *func_0011EEC8(Reent *ptr, int k);                           /* _Balloc */
int func_0011F1D8(u32 x);                                           /* hi0bits */
int func_0011F258(u32 *y);                                          /* lo0bits */
double func_0011FA80(Bigint *a, int *e);                            /* b2d */
int func_00120A40(const char *s);                                   /* strlen */
int func_00122B10(Reent *ptr, int fd, const void *buf, int n);      /* _write_r */
int func_00122B70(SFile *fp);                                       /* __swsetup */
int func_00128428(int fd, void *buf, int n);                        /* read */
void *func_001284E0(int incr);                                      /* sbrk */

/* Functions of this file, in address order. */
Bigint *func_0011FC18(Reent *ptr, double d, int *e, int *bits);
double func_0011FDA0(Bigint *a, Bigint *b);
double func_0011FE70(int k);
int func_0011FEE0(Reent *ptr, const char *fmt, ...);
int func_0011FF40(const char *fmt, ...);
int func_0011FFB0(Reent *ptr, int fd, void *buf, int n);
double func_00120010(double x, double y);
int func_00120058(double x);
int func_001200A0(double x);
double func_001200E0(double x, int n);
void *func_001202C8(Reent *ptr, int incr);
float func_00120320(float x, float y);
float func_00120360(float x, int n);
int func_00120428(Reent *ptr, char *str, const char *fmt, ...);
int func_001204B0(char *str, const char *fmt, ...);
int func_00120540(SFile *fp, char *buf, int n);
int func_001205A8(SFile *fp, const char *buf, int n);
int func_00120628(SFile *fp, int offset, int whence);
int func_00120690(SFile *fp);
long long func_00120E00(Reent *ptr, const char *nptr, char **endptr, int base);
long long func_00121038(const char *nptr, char **endptr, int base);
int func_00121068(int c);
int func_00121088(SFile *fp, Uio *uio);
int func_001210D0(SFile *fp, const char *fmt, VaList ap);
int func_00121188(SFile *fp, const char *fmt, VaList ap);
int func_00121200(Reent *data, SFile *fp, const char *fmt0, VaList ap);
char *func_00122870(Reent *data, double value, int ndigits, int flags, char *sign, int *decpt,
                    int ch, int *length);
int func_00122A30(char *p0, int exp, int fmtch);

/* ---------------------------------------------------------------------------------------------
 * mprec helpers (used by dtoa / strtod)
 * ------------------------------------------------------------------------------------------ */

/* 0x0011FC18, 0x184 bytes. _d2b: splits the double d into a new big integer (mantissa bits, with
 * the hidden bit for normal numbers), the binary exponent *e and the number of significant bits
 * *bits. */
Bigint *func_0011FC18(Reent *ptr, double d, int *e, int *bits)
{
    Bigint *b;
    DBits u;
    u32 *x;
    u32 y, z;
    int de, i, k;

    b = func_0011EEC8(ptr, 1);
    u.d = d;
    z = u.w[1] & 0xFFFFF;
    u.w[1] &= 0x7FFFFFFF;
    de = (int)(u.w[1] >> 20);
    x = b->x;
    if (de != 0)
        z |= 0x100000;
    if ((y = u.w[0]) != 0) {
        k = func_0011F258(&y);
        if (k != 0) {
            x[0] = y | (z << (32 - k));
            z >>= k;
        } else {
            x[0] = y;
        }
        x[1] = z;
        i = (z != 0) ? 2 : 1;
        b->wds = i;
    } else {
        k = func_0011F258(&z);
        x[0] = z;
        i = 1;
        b->wds = 1;
        k += 32;
    }
    if (de != 0) {
        *e = de - 1075 + k;
        *bits = 53 - k;
    } else {
        *e = k - 1074;
        *bits = 32 * i - func_0011F1D8(x[i - 1]);
    }
    return b;
}

/* 0x0011FDA0, 0xCC bytes. ratio: a / b of two big integers as a double (exponents of both
 * mantissas brought together first). */
double func_0011FDA0(Bigint *a, Bigint *b)
{
    DBits da, db;
    int ka, kb, k;

    da.d = func_0011FA80(a, &ka);
    db.d = func_0011FA80(b, &kb);
    k = ka - kb + 32 * (a->wds - b->wds);
    if (k > 0)
        da.w[1] += k * 0x100000;
    else
        db.w[1] -= k * 0x100000;
    return da.d / db.d;
}

/* 0x0011FE70, 0x70 bytes. _mprec_tens access: 10^k from the table for k < 24, else multiplied
 * out. */
double func_0011FE70(int k)
{
    double r;

    if (k < 24)
        return g_00422AA8[k];
    r = 1.0;
    while (k > 0) {
        r = r * 10.0;
        k--;
    }
    return r;
}

/* ---------------------------------------------------------------------------------------------
 * printf front ends
 * ------------------------------------------------------------------------------------------ */

/* 0x0011FEE0, 0x5C bytes. _printf_r: formats to the reentrancy structure's stdout. */
int func_0011FEE0(Reent *ptr, const char *fmt, ...)
{
    VaList ap;

    VA_START(ap, fmt);
    return func_00121200(ptr, ptr->out, fmt, ap);
}

/* 0x0011FF40, 0x70 bytes. printf: formats to stdout of _impure_ptr (the stream's reentrancy
 * structure is set to _impure_ptr first). */
int func_0011FF40(const char *fmt, ...)
{
    VaList ap;
    Reent *r;

    VA_START(ap, fmt);
    r = g_00403568;
    r->out->data = r;
    return func_00121188(r->out, fmt, ap);
}

/* ---------------------------------------------------------------------------------------------
 * Reentrant system call wrappers
 * ------------------------------------------------------------------------------------------ */

/* 0x0011FFB0, 0x60 bytes. _read_r: read(fd, buf, n); on -1 with errno set, copies errno into the
 * reentrancy structure. */
int func_0011FFB0(Reent *ptr, int fd, void *buf, int n)
{
    int ret;

    g_007BFF44 = 0;
    ret = func_00128428(fd, buf, n);
    if (ret == -1 && g_007BFF44 != 0)
        ptr->err = g_007BFF44;
    return ret;
}

/* ---------------------------------------------------------------------------------------------
 * libm helpers
 * ------------------------------------------------------------------------------------------ */

/* 0x00120010, 0x44 bytes. copysign: x with the sign of y. */
double func_00120010(double x, double y)
{
    DBits ux, uy;

    ux.d = x;
    uy.d = y;
    ux.w[1] = (ux.w[1] & 0x7FFFFFFF) | (uy.w[1] & 0x80000000);
    return ux.d;
}

/* 0x00120058, 0x48 bytes. isinf: 1 when x is +/- infinity. */
int func_00120058(double x)
{
    DBits u;
    u32 hx;

    u.d = x;
    hx = (u.w[1] & 0x7FFFFFFF) | ((u.w[0] | (0 - u.w[0])) >> 31);
    hx = 0x7FF00000 - hx;
    return 1 - (int)((hx | (0 - hx)) >> 31);
}

/* 0x001200A0, 0x3C bytes. isnan: 1 when x is a NaN. */
int func_001200A0(double x)
{
    DBits u;
    u32 hx;

    u.d = x;
    hx = (u.w[1] & 0x7FFFFFFF) | ((u.w[0] | (0 - u.w[0])) >> 31);
    return (int)((0x7FF00000 - hx) >> 31);
}

/* 0x001200E0, 0x1E4 bytes. scalbn: x * 2^n by exponent arithmetic (fdlibm), with overflow to
 * huge, underflow to tiny and subnormal results through 2^-54. */
double func_001200E0(double x, int n)
{
    DBits u;
    int k;

    u.d = x;
    k = (int)((u.w[1] & 0x7FF00000) >> 20);
    if (k == 0) {
        if ((u.w[0] | (u.w[1] & 0x7FFFFFFF)) == 0)
            return x;                               /* +-0 */
        u.d = x * 18014398509481984.0;              /* 2^54: normalises a subnormal */
        k = (int)((u.w[1] & 0x7FF00000) >> 20) - 54;
        if (n < -50000)
            return 1.0e-300 * u.d;                  /* underflow */
    }
    if (k == 0x7FF)
        return u.d + u.d;                           /* NaN or Inf */
    k = k + n;
    if (k > 0x7FE)
        return 1.0e300 * func_00120010(1.0e300, u.d);   /* overflow */
    if (k > 0) {
        u.w[1] = (u.w[1] & 0x800FFFFF) | (k << 20);
        return u.d;
    }
    if (k <= -54) {
        if (n > 50000)
            return 1.0e300 * func_00120010(1.0e300, u.d);
        return 1.0e-300 * func_00120010(1.0e-300, u.d);
    }
    k += 54;
    u.w[1] = (u.w[1] & 0x800FFFFF) | (k << 20);
    return u.d * 5.551115123125783e-17;             /* 2^-54 */
}

/* 0x001202C8, 0x58 bytes. _sbrk_r: sbrk(incr); on -1 with errno set, copies errno into the
 * reentrancy structure. */
void *func_001202C8(Reent *ptr, int incr)
{
    void *ret;

    g_007BFF44 = 0;
    ret = func_001284E0(incr);
    if (ret == (void *)-1 && g_007BFF44 != 0)
        ptr->err = g_007BFF44;
    return ret;
}

/* 0x00120320, 0x3C bytes. copysignf: x with the sign of y. */
float func_00120320(float x, float y)
{
    FBits ux, uy;

    ux.f = x;
    uy.f = y;
    ux.w = (ux.w & 0x7FFFFFFF) | (uy.w & 0x80000000);
    return ux.f;
}

/* 0x00120360, 0xC8 bytes. scalbnf: x * 2^n by exponent arithmetic; zero and subnormal x are
 * returned unchanged (simplified newlib version), overflow gives huge, underflow tiny. */
float func_00120360(float x, int n)
{
    FBits u;
    u32 ix;
    int k;
    float t;

    u.f = x;
    ix = u.w & 0x7FFFFFFF;
    k = (int)(ix >> 23) + n;
    if (ix > 0x7FFFFF) {
        if (k < 0x100) {
            if (k > 0) {
                u.w = (u.w & 0x807FFFFF) | ((u32)k << 23);
                return u.f;
            }
            t = (n > 50000) ? 1.0e30f : 1.0e-30f;
        } else {
            t = 1.0e30f;
        }
        x = func_00120320(t, x) * t;
    }
    return x;
}

/* ---------------------------------------------------------------------------------------------
 * sprintf and the stdio cookie functions
 * ------------------------------------------------------------------------------------------ */

/* 0x00120428, 0x88 bytes. _sprintf_r: formats into str through a string stream (no length limit)
 * using ptr as its reentrancy structure, then ends the string. Returns the length. */
int func_00120428(Reent *ptr, char *str, const char *fmt, ...)
{
    SFile f;
    VaList ap;
    int ret;

    VA_START(ap, fmt);
    f.flags = SF_WR | SF_STR;
    f.bf_base = f.p = (u8 *)str;
    f.bf_size = f.w = 0x7FFFFFFF;
    f.data = ptr;
    ret = func_00121188(&f, fmt, ap);
    *f.p = 0;
    return ret;
}

/* 0x001204B0, 0x90 bytes. sprintf: formats into str through a string stream (no length limit),
 * then ends the string. Returns the length. */
int func_001204B0(char *str, const char *fmt, ...)
{
    SFile f;
    VaList ap;
    int ret;

    VA_START(ap, fmt);
    f.flags = SF_WR | SF_STR;
    f.bf_base = f.p = (u8 *)str;
    f.bf_size = f.w = 0x7FFFFFFF;
    f.data = g_00403568;
    ret = func_00121188(&f, fmt, ap);
    *f.p = 0;
    return ret;
}

/* 0x00120540, 0x64 bytes. __sread: reads from the stream's file; keeps the stream offset up to
 * date, or marks it unknown on error. */
int func_00120540(SFile *fp, char *buf, int n)
{
    int ret;

    ret = func_0011FFB0(fp->data, fp->file, buf, n);
    if (ret >= 0)
        fp->offset += ret;
    else
        fp->flags &= ~SF_OFF;
    return ret;
}

/* 0x001205A8, 0x80 bytes. __swrite: writes to the stream's file (seeking to the end first in
 * append mode); the stream offset becomes unknown. */
int func_001205A8(SFile *fp, const char *buf, int n)
{
    if (fp->flags & SF_APP)
        func_0011DBC8(fp->data, fp->file, 0, 2);
    fp->flags &= ~SF_OFF;
    return func_00122B10(fp->data, fp->file, buf, n);
}

/* 0x00120628, 0x64 bytes. __sseek: seeks the stream's file and records the new offset (or marks
 * it unknown on error). */
int func_00120628(SFile *fp, int offset, int whence)
{
    int ret;

    ret = func_0011DBC8(fp->data, fp->file, offset, whence);
    if (ret == -1) {
        fp->flags &= ~SF_OFF;
    } else {
        fp->offset = ret;
        fp->flags |= SF_OFF;
    }
    return ret;
}

/* 0x00120690, 0x1C bytes. __sclose: closes the stream's file. */
int func_00120690(SFile *fp)
{
    return func_0011B838(fp->data, fp->file);
}

/* ---------------------------------------------------------------------------------------------
 * strtoll, toupper
 * ------------------------------------------------------------------------------------------ */

/* 0x00120E00, 0x238 bytes. _strtoll_r: converts nptr to a long long in base 0 (auto: 0x / 0 /
 * decimal) or 2..36; saturates and sets ERANGE (34) on overflow; *endptr gets the end of the
 * digits (or nptr when there were none). */
long long func_00120E00(Reent *ptr, const char *nptr, char **endptr, int base)
{
    const char *s;
    u64 acc, cutoff;
    int c, neg, any, cutlim;

    s = nptr;
    neg = 0;
    do {
        c = *s++;
    } while (CTYPE(c) & 8);
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = (c == '0') ? 8 : 10;

    cutoff = neg ? 0x8000000000000000ULL : 0x7FFFFFFFFFFFFFFFULL;
    cutlim = (int)(cutoff % (u64)base);
    cutoff /= (u64)base;
    for (acc = 0, any = 0;; c = *s++) {
        if (CTYPE(c) & 4)
            c -= '0';
        else if (CTYPE(c) & 3)
            c -= (CTYPE(c) & 1) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c >= base)
            break;
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        } else {
            any = 1;
            acc = acc * (u64)base + c;
        }
    }
    if (any < 0) {
        acc = neg ? 0x8000000000000000ULL : 0x7FFFFFFFFFFFFFFFULL;
        ptr->err = 34;
    } else if (neg) {
        acc = 0 - acc;
    }
    if (endptr != 0)
        *endptr = (char *)(any ? s - 1 : nptr);
    return (long long)acc;
}

/* 0x00121038, 0x2C bytes. strtoll: _strtoll_r with _impure_ptr. */
long long func_00121038(const char *nptr, char **endptr, int base)
{
    return func_00120E00(g_00403568, nptr, endptr, base);
}

/* 0x00121068, 0x20 bytes. toupper: lower case letters to upper case (ctype table). */
int func_00121068(int c)
{
    if (CTYPE(c) & 2)
        return c - 0x20;
    return c;
}

/* ---------------------------------------------------------------------------------------------
 * vfprintf
 * ------------------------------------------------------------------------------------------ */

/* 0x00121088, 0x48 bytes. __sprint: writes the pending pieces of uio to the stream with
 * __sfvwrite and empties the list. */
int func_00121088(SFile *fp, Uio *uio)
{
    int err;

    if (uio->resid == 0) {
        uio->iovcnt = 0;
        return 0;
    }
    err = func_0011D668(fp, uio);
    uio->resid = 0;
    uio->iovcnt = 0;
    return err;
}

/* 0x001210D0, 0xB4 bytes. __sbprintf: formats for an unbuffered stream through a temporary
 * 1 KB buffered copy of it, flushed at the end; copies a write error back. */
int func_001210D0(SFile *fp, const char *fmt, VaList ap)
{
    SFile fake;
    u8 buf[1024];
    int ret;

    fake.flags = fp->flags & ~SF_NBF;
    fake.file = fp->file;
    fake.data = fp->data;
    fake.cookie = fp->cookie;
    fake.write = fp->write;
    fake.bf_base = fake.p = buf;
    fake.bf_size = fake.w = sizeof(buf);
    fake.lbfsize = 0;
    ret = func_00121188(&fake, fmt, ap);
    if (ret >= 0 && func_0011CDE8(&fake) != 0)
        ret = -1;
    if (fake.flags & SF_ERR)
        fp->flags |= SF_ERR;
    return ret;
}

/* 0x00121188, 0x74 bytes. vfprintf: gives the stream a reentrancy structure (_impure_ptr) when
 * it has none, runs __sinit once, then _vfprintf_r. */
int func_00121188(SFile *fp, const char *fmt, VaList ap)
{
    Reent *data;

    data = fp->data;
    if (data == 0) {
        data = g_00403568;
        fp->data = data;
    }
    if (data->sdidinit == 0) {
        func_0011D110(data);
        data = fp->data;
    }
    return func_00121200(data, fp, fmt, ap);
}

/* Conversion flags of _vfprintf_r. */
#define F_ALT       0x001       /* # */
#define F_HEXPREFIX 0x002       /* 0x / 0X prefix */
#define F_LADJUST   0x004       /* - */
#define F_LONGDBL   0x008       /* L (no effect: long double is double) */
#define F_LONGINT   0x010       /* l: 64-bit argument */
#define F_QUADINT   0x020       /* ll / q (no effect: long is already 64-bit) */
#define F_SHORTINT  0x040       /* h */
#define F_ZEROPAD   0x080       /* 0 */
#define F_FPT       0x100       /* floating point number */

#define VF_BUF     348          /* digit buffer: MAXEXP 308 + MAXFRACT 39 + 1 */
#define VF_NIOV    8
#define VF_PADSIZE 16

static const char vf_blanks[VF_PADSIZE] = {
    ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '
};
static const char vf_zeroes[VF_PADSIZE] = {
    '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0'
};

/* Adds a piece to the output list, flushing it when all 8 slots are used. */
#define PRINT(pp_, pl_)                                     \
    do {                                                    \
        iovp->base = (pp_);                                 \
        iovp->len = (pl_);                                  \
        uio.resid += (pl_);                                 \
        iovp++;                                             \
        if (++uio.iovcnt >= VF_NIOV) {                      \
            if (func_00121088(fp, &uio) != 0)               \
                goto error;                                 \
            iovp = iov;                                     \
        }                                                   \
    } while (0)

/* Adds howmany copies of a pad character (16 at a time). */
#define PAD(howmany, with)                                  \
    do {                                                    \
        if ((n = (howmany)) > 0) {                          \
            while (n > VF_PADSIZE) {                        \
                PRINT(with, VF_PADSIZE);                    \
                n -= VF_PADSIZE;                            \
            }                                               \
            PRINT(with, n);                                 \
        }                                                   \
    } while (0)

#define FLUSH()                                             \
    do {                                                    \
        if (uio.resid != 0 && func_00121088(fp, &uio) != 0) \
            goto error;                                     \
        uio.iovcnt = 0;                                     \
        iovp = iov;                                         \
    } while (0)

/* Integer arguments by size flags: signed and unsigned. */
#define SARG()                                                              \
    ((flags & F_LONGINT) ? (u64)VA_SLOT(ap, long long) :                    \
     (flags & F_SHORTINT) ? (u64)(long long)(short)VA_SLOT(ap, int) :       \
     (u64)(long long)VA_SLOT(ap, int))
#define UARG()                                                              \
    ((flags & F_LONGINT) ? (u64)VA_SLOT(ap, long long) :                    \
     (flags & F_SHORTINT) ? (u64)(u16)VA_SLOT(ap, int) :                    \
     (u64)(u32)VA_SLOT(ap, int))

/* 0x00121200, 0x1670 bytes. _vfprintf_r: the newlib printf engine. Parses the format (multibyte
 * aware), converts d i o u x X p c s n e E f g G (with # - + space 0 width precision * h l ll q
 * L), builds up to 8 output pieces at a time and writes them with __sprint. Unbuffered file
 * streams go through __sbprintf. Returns the number of characters written, or -1 on a write
 * error. */
int func_00121200(Reent *data, SFile *fp, const char *fmt0, VaList ap)
{
    const char *fmt;        /* format string position */
    int ch;                 /* character from fmt */
    int n, m;               /* handy integers */
    const char *cp;         /* handy pointer */
    Iov *iovp;              /* next free output piece */
    int flags;              /* flags as above */
    int ret;                /* return value accumulator */
    int width;              /* width from format, or 0 */
    int prec;               /* precision from format, or -1 */
    char sign;              /* sign prefix (' ', '+', '-', or 0) */
    char softsign;          /* temporary negative sign for floats */
    double fpvalue;         /* floating point argument */
    int expt;               /* integer value of exponent */
    int expsize;            /* character count for expstr */
    int ndig;               /* actual number of digits returned by cvt */
    char expstr[7];         /* buffer for exponent string */
    u64 uquad;              /* integer argument */
    int base;               /* base for d, u, o, x: 8, 10, 16 */
    int dprec;              /* a copy of prec when [diouxX], 0 otherwise */
    int realsz;             /* field size expanded by dprec */
    int size;               /* size of converted field or string */
    const char *xdigs;      /* digits for x and X conversions */
    Uio uio;                /* output list for __sprint */
    Iov iov[VF_NIOV];
    char buf[VF_BUF];       /* space for %c, %[diouxX], %[eEfgG] */
    char ox[2];             /* space for 0x hex prefix and e-format "d." */
    int wc;                 /* multibyte character */
    int state;              /* multibyte conversion state */
    char *decimal_point;
    char *bp;

    decimal_point = *func_0011DBA8();
    state = 0;

    /* cantwrite: no write mode or no buffer, and __swsetup fails */
    if (((fp->flags & SF_WR) == 0 || fp->bf_base == 0) && func_00122B70(fp) != 0)
        return -1;

    /* unbuffered file: format into a temporary buffer */
    if ((fp->flags & (SF_NBF | SF_WR | SF_RW)) == (SF_NBF | SF_WR) && fp->file >= 0)
        return func_001210D0(fp, fmt0, ap);

    fmt = fmt0;
    uio.iov = iovp = iov;
    uio.resid = 0;
    uio.iovcnt = 0;
    ret = 0;
    xdigs = 0;

    for (;;) {
        cp = fmt;
        while ((n = func_0011E9D0(g_00403568, &wc, fmt, g_00403570, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = (int)(fmt - cp)) != 0) {
            PRINT(cp, m);
            ret += m;
        }
        if (n <= 0)
            goto done;
        fmt++;              /* skip over '%' */

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

rflag:
        ch = *fmt++;
reswitch:
        switch (ch) {
        case ' ':
            /* "If the space and + flags both appear, the space flag will be ignored." */
            if (sign == '\0')
                sign = ' ';
            goto rflag;
        case '#':
            flags |= F_ALT;
            goto rflag;
        case '*':
            /* a negative field width is the - flag followed by a positive width */
            width = VA_SLOT(ap, int);
            if (width >= 0)
                goto rflag;
            width = -width;
            /* fall through */
        case '-':
            flags |= F_LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = VA_SLOT(ap, int);
                prec = (n < -1) ? -1 : n;
                goto rflag;
            }
            n = 0;
            while ((unsigned)(ch - '0') < 10) {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            }
            prec = (n < -1) ? -1 : n;
            goto reswitch;
        case '0':
            /* "Note that 0 is taken as a flag, not as the beginning of a field width." */
            flags |= F_ZEROPAD;
            goto rflag;
        case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            } while ((unsigned)(ch - '0') < 10);
            width = n;
            goto reswitch;
        case 'L':
            flags |= F_LONGDBL;
            goto rflag;
        case 'h':
            flags |= F_SHORTINT;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= F_QUADINT;
            } else {
                flags |= F_LONGINT;
            }
            goto rflag;
        case 'q':
            flags |= F_QUADINT;
            goto rflag;
        case 'c':
            buf[0] = (char)VA_SLOT(ap, int);
            cp = buf;
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= F_LONGINT;
            /* fall through */
        case 'd':
        case 'i':
            uquad = SARG();
            if ((long long)uquad < 0) {
                uquad = 0 - uquad;
                sign = '-';
            }
            base = 10;
            goto number;
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (prec == -1) {
                prec = 6;
            } else if ((ch == 'g' || ch == 'G') && prec == 0) {
                prec = 1;
            }
            fpvalue = VA_SLOT(ap, double);
            /* do this before tricky precision changes */
            if (func_00120058(fpvalue)) {
                if (fpvalue < 0.0)
                    sign = '-';
                cp = "Inf";
                size = 3;
                break;
            }
            if (func_001200A0(fpvalue)) {
                cp = "NaN";
                size = 3;
                break;
            }
            flags |= F_FPT;
            cp = func_00122870(data, fpvalue, prec, flags, &softsign, &expt, ch, &ndig);
            if (ch == 'g' || ch == 'G') {
                if (expt <= -4 || expt > prec)
                    ch = (ch == 'g') ? 'e' : 'E';
                else
                    ch = 'g';
            }
            if (ch <= 'e') {        /* 'e' or 'E' format */
                --expt;
                expsize = func_00122A30(expstr, expt, ch);
                size = expsize + ndig;
                if (ndig > 1 || (flags & F_ALT))
                    ++size;
            } else if (ch == 'f') { /* f format */
                if (expt > 0) {
                    size = expt;
                    if (prec || (flags & F_ALT))
                        size += prec + 1;
                } else {            /* "0.X" */
                    size = prec + 2;
                }
            } else if (expt >= ndig) { /* fixed g format */
                size = expt;
                if (flags & F_ALT)
                    ++size;
            } else {
                size = ndig + (expt > 0 ? 1 : 2 - expt);
            }
            if (softsign)
                sign = '-';
            break;
        case 'n':
            if (flags & F_LONGINT)
                *VA_SLOT(ap, long long *) = ret;
            else if (flags & F_SHORTINT)
                *VA_SLOT(ap, short *) = (short)ret;
            else
                *VA_SLOT(ap, int *) = ret;
            continue;       /* no output */
        case 'O':
            flags |= F_LONGINT;
            /* fall through */
        case 'o':
            uquad = UARG();
            base = 8;
            goto nosign;
        case 'p':
            /* "The argument shall be a pointer to void. The value of the pointer is converted
             * to a sequence of printable characters, in an implementation-defined manner." */
            uquad = (u64)(long long)VA_SLOT(ap, int);   /* sign-extended, as the original */
            base = 16;
            xdigs = "0123456789abcdef";
            flags |= F_HEXPREFIX;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = VA_SLOT(ap, char *)) == 0)
                cp = "(null)";
            if (prec >= 0) {
                /* can't use strlen: the string may not be terminated within prec */
                bp = (char *)func_0011EA08(cp, 0, prec);
                if (bp != 0) {
                    size = (int)(bp - cp);
                    if (size > prec)
                        size = prec;
                } else {
                    size = prec;
                }
            } else {
                size = func_00120A40(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= F_LONGINT;
            /* fall through */
        case 'u':
            uquad = UARG();
            base = 10;
            goto nosign;
        case 'X':
            xdigs = "0123456789ABCDEF";
            goto hex;
        case 'x':
            xdigs = "0123456789abcdef";
hex:
            uquad = UARG();
            base = 16;
            /* leading 0x / 0X only if the value is not 0 */
            if ((flags & F_ALT) && uquad != 0)
                flags |= F_HEXPREFIX;

nosign:     /* unsigned conversions */
            sign = '\0';

number:     /* "... diouXx conversions ... if a precision is specified, the 0 flag will be
             * ignored." */
            if ((dprec = prec) >= 0)
                flags &= ~F_ZEROPAD;

            /* "The result of converting a zero value with an explicit precision of zero is
             * no characters." */
            bp = buf + VF_BUF;
            if (uquad != 0 || prec != 0) {
                /* unsigned mod is hard, and unsigned mod by a constant is easier than that by
                 * a variable; hence this switch */
                switch (base) {
                case 8:
                    do {
                        *--bp = (char)((uquad & 7) + '0');
                        uquad >>= 3;
                    } while (uquad != 0);
                    /* handle octal leading 0 */
                    if ((flags & F_ALT) && *bp != '0')
                        *--bp = '0';
                    break;
                case 10:
                    while (uquad >= 10) {
                        *--bp = (char)((uquad % 10) + '0');
                        uquad /= 10;
                    }
                    *--bp = (char)(uquad + '0');
                    break;
                case 16:
                    do {
                        *--bp = xdigs[uquad & 15];
                        uquad >>= 4;
                    } while (uquad != 0);
                    break;
                default:
                    cp = "bug in vfprintf: bad base";
                    size = func_00120A40(cp);
                    goto skipsize;
                }
            }
            cp = bp;
            size = (int)(buf + VF_BUF - bp);
skipsize:
            break;
        default:    /* "%?" prints ?, unless ? is NUL */
            if (ch == '\0')
                goto done;
            /* pretend it was %c with argument ch */
            buf[0] = (char)ch;
            cp = buf;
            size = 1;
            sign = '\0';
            break;
        }

        /*
         * All reasonable formats wind up here. At this point cp points to a string which (if
         * not flags & F_LADJUST) should be padded out to width places. If flags & F_ZEROPAD,
         * it should first be prefixed by any sign or other prefix; otherwise, it should be
         * blank padded before the prefix is emitted. After any left-hand padding and
         * prefixing, emit zeroes required by a decimal [diouxX] precision, then print the
         * string proper, then emit zeroes required by any leftover floating precision;
         * finally, if F_LADJUST, pad with blanks.
         */
        realsz = (dprec > size) ? dprec : size;
        if (sign)
            realsz++;
        else if (flags & F_HEXPREFIX)
            realsz += 2;

        /* right-adjusting blank padding */
        if ((flags & (F_LADJUST | F_ZEROPAD)) == 0)
            PAD(width - realsz, vf_blanks);

        /* prefix */
        if (sign) {
            PRINT(&sign, 1);
        } else if (flags & F_HEXPREFIX) {
            ox[0] = '0';
            ox[1] = (char)ch;
            PRINT(ox, 2);
        }

        /* right-adjusting zero padding */
        if ((flags & (F_LADJUST | F_ZEROPAD)) == F_ZEROPAD)
            PAD(width - realsz, vf_zeroes);

        /* leading zeroes from decimal precision */
        PAD(dprec - size, vf_zeroes);

        /* the string or number proper */
        if ((flags & F_FPT) == 0) {
            PRINT(cp, size);
        } else if (ch >= 'f') {     /* 'f' or 'g' */
            if (fpvalue == 0.0) {
                /* kludge for __dtoa irregularity */
                PRINT("0", 1);
                if (expt < ndig || (flags & F_ALT) != 0) {
                    PRINT(decimal_point, 1);
                    PAD(ndig - 1, vf_zeroes);
                }
            } else if (expt <= 0) {
                PRINT("0", 1);
                if (expt != 0 || ndig != 0) {
                    PRINT(decimal_point, 1);
                    PAD(-expt, vf_zeroes);
                    PRINT(cp, ndig);
                }
            } else if (expt >= ndig) {
                PRINT(cp, ndig);
                PAD(expt - ndig, vf_zeroes);
                if (flags & F_ALT)
                    PRINT(".", 1);
            } else {
                PRINT(cp, expt);
                cp += expt;
                PRINT(".", 1);
                PRINT(cp, ndig - expt);
            }
        } else {                    /* 'e' or 'E' */
            if (ndig > 1 || (flags & F_ALT)) {
                ox[0] = *cp++;
                ox[1] = '.';
                PRINT(ox, 2);
                if (fpvalue != 0.0) {
                    PRINT(cp, ndig - 1);
                } else {            /* 0.[0..] */
                    /* __dtoa irregularity */
                    PAD(ndig - 1, vf_zeroes);
                }
            } else {                /* XeYYY */
                PRINT(cp, 1);
            }
            PRINT(expstr, expsize);
        }

        /* left-adjusting padding (always blank) */
        if (flags & F_LADJUST)
            PAD(width - realsz, vf_blanks);

        /* finally, adjust ret */
        ret += (width > realsz) ? width : realsz;

        FLUSH();    /* copy out the output pieces */
    }
done:
    FLUSH();
error:
    return (fp->flags & SF_ERR) ? -1 : ret;
}

/* 0x00122870, 0x1C0 bytes. cvt: converts value with _dtoa_r (mode 3 for 'f', mode 2 with one
 * more digit for 'e'/'E', mode 2 for 'g'/'G'), stores the sign in *sign and returns the digits;
 * pads trailing zeroes up to the precision unless 'g'/'G' without '#'. *length = digit count. */
char *func_00122870(Reent *data, double value, int ndigits, int flags, char *sign, int *decpt,
                    int ch, int *length)
{
    int mode, dsgn;
    char *digits, *bp, *rve;

    if (ch == 'f') {
        mode = 3;
    } else {
        /* to obtain ndigits after the decimal point for the 'e' and 'E' formats, round to
         * ndigits + 1 significant figures */
        if (ch == 'e' || ch == 'E')
            ndigits++;
        mode = 2;
    }
    if (value < 0.0) {
        value = -value;
        *sign = '-';
    } else {
        *sign = '\0';
    }
    digits = func_0011BAC0(data, value, mode, ndigits, decpt, &dsgn, &rve);
    if ((ch != 'g' && ch != 'G') || (flags & F_ALT)) {
        /* print trailing zeros */
        bp = digits + ndigits;
        if (ch == 'f') {
            if (*digits == '0' && value != 0.0)
                *decpt = -ndigits + 1;
            bp += *decpt;
        }
        if (value == 0.0)   /* kludge for __dtoa irregularity */
            rve = bp;
        while (rve < bp)
            *rve++ = '0';
    }
    *length = (int)(rve - digits);
    return digits;
}

/* 0x00122A30, 0xDC bytes. exponent: writes the exponent part "e+05" / "E-123" (at least two
 * digits) for the 'e'/'E' formats; returns its length. */
int func_00122A30(char *p0, int exp, int fmtch)
{
    char *p, *t;
    char expbuf[8];

    p = p0;
    *p++ = (char)fmtch;
    if (exp < 0) {
        exp = -exp;
        *p++ = '-';
    } else {
        *p++ = '+';
    }
    t = expbuf + sizeof(expbuf);
    if (exp > 9) {
        do {
            *--t = (char)(exp % 10 + '0');
        } while ((exp /= 10) > 9);
        *--t = (char)(exp + '0');
        for (; t < expbuf + sizeof(expbuf); *p++ = *t++)
            ;
    } else {
        *p++ = '0';
        *p++ = (char)(exp + '0');
    }
    return (int)(p - p0);
}

#endif /* SW2E_PC */
