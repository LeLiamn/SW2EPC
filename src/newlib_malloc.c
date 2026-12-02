/*
 * newlib_malloc.c - newlib: malloc family (dlmalloc 2.6 style: malloc, free/memalign wrappers,
 * top extension, trim), locks, stdio buffer helpers (__sfvwrite, __smakebuf, _fwalk), locale
 * stubs, reentrant syscall wrappers, the SCE quadword mem* routines and the mprec Bigint helpers.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_NEWLIB_MALLOC_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* ---- Data structures (newlib layouts, 32-bit pointers on the PS2) ---- */

/* struct __sFILE, 0x58 bytes. */
typedef struct SFile {
    u8 *p;                      /* 0x00 current position */
    int r;                      /* 0x04 read space left */
    int w;                      /* 0x08 write space left */
    short flags;                /* 0x0C __SLBF 1, __SNBF 2, __SWR 8, __SERR 0x40, __SMBF 0x80,
                                   __SSTR 0x200, __SOPT 0x400, __SNPT 0x800 */
    short file;                 /* 0x0E descriptor */
    u8 *bf_base;                /* 0x10 buffer */
    int bf_size;                /* 0x14 */
    int lbfsize;                /* 0x18 */
    void *cookie;               /* 0x1C */
    int (*read)(void *cookie, char *buf, int n);        /* 0x20 */
    int (*write)(void *cookie, const char *buf, int n); /* 0x24 */
    int (*seek)(void *cookie, int off, int whence);     /* 0x28 */
    int (*close)(void *cookie);                         /* 0x2C */
    u8 *ub_base;                /* 0x30 ungetc buffer */
    int ub_size;                /* 0x34 */
    u8 *up;                     /* 0x38 */
    int ur;                     /* 0x3C */
    u8 ubuf[3];                 /* 0x40 */
    u8 nbuf[1];                 /* 0x43 one-byte buffer for unbuffered streams */
    u8 *lb_base;                /* 0x44 */
    int lb_size;                /* 0x48 */
    int blksize;                /* 0x4C */
    int offset;                 /* 0x50 */
    u8 *data;                   /* 0x54 struct _reent of the stream */
} SFile;

typedef struct SIov {
    const u8 *base;             /* 0x00 */
    u32 len;                    /* 0x04 */
} SIov;

typedef struct SUio {
    SIov *iov;                  /* 0x00 */
    int iovcnt;                 /* 0x04 */
    int resid;                  /* 0x08 */
} SUio;

/* struct _glue: list of FILE arrays hanging from struct _reent + 0x1D8. */
typedef struct SGlue {
    struct SGlue *next;         /* 0x00 */
    int niobs;                  /* 0x04 */
    SFile *iobs;                /* 0x08 */
} SGlue;

/* struct _reent fields used here (offsets). */
#define RE_CATEGORY 0x30        /* _current_category */
#define RE_LOCALE 0x34          /* _current_locale */
#define RE_CLEANUP 0x3C         /* __cleanup */
#define RE_P5S 0x48             /* _p5s: Bigint powers of 5 list */
#define RE_FREELIST 0x4C        /* _freelist: Bigint free lists by k */
#define RE_GLUE 0x1D8           /* __sglue */

/* Malloc chunk (SIZE_SZ 4, MALLOC_ALIGN 16, MINSIZE 16). */
typedef struct MChunk {
    u32 prev_size;              /* 0x00 */
    u32 size;                   /* 0x04 size | PREV_INUSE 1 */
    struct MChunk *fd;          /* 0x08 */
    struct MChunk *bk;          /* 0x0C */
} MChunk;

/* Bigint (mprec.h). */
typedef struct Bigint {
    struct Bigint *next;        /* 0x00 */
    int k;                      /* 0x04 */
    int maxwds;                 /* 0x08 */
    int sign;                   /* 0x0C */
    int wds;                    /* 0x10 */
    u32 x[1];                   /* 0x14 */
} Bigint;

/* ---- Globals ---- */

#define IMPURE_PTR (*(u8 **)0x00403568)             /* _impure_ptr */
#define AV ((u8 *)0x00403578)                       /* __malloc_av_ */
#define BIN_AT(i) ((MChunk *)(AV + (i) * 8))
#define BINBLOCKS (*(u32 *)0x0040357C)              /* av_[1] */
#define TOP (*(MChunk **)0x00403580)                /* av_[2] */
#define INITIAL_TOP ((MChunk *)AV)                  /* bin_at(0) */
#define LAST_REMAINDER BIN_AT(1)                    /* its fd/bk at 0x403588/0x40358C */
#define TOP_PAD (*(long long *)0x00403988)          /* __malloc_top_pad (64-bit) */
#define SBRK_BASE (*(u8 **)0x00403990)              /* __malloc_sbrk_base, -1 at start */
#define MAX_SBRKED_MEM (*(u64 *)0x00403998)         /* __malloc_max_sbrked_mem */
#define MAX_TOTAL_MEM (*(u64 *)0x004039A0)          /* __malloc_max_total_mem */
#define SBRKED_MEM (*(int *)0x004039A8)             /* __malloc_current_mallinfo.arena */
#define LOCK_OWNER (*(int *)0x004039D0)             /* thread holding the malloc lock, -1 none */
#define LOCK_COUNT (*(int *)0x004039D4)             /* recursion count */
#define LOCK_SEMA (*(int *)0x004041F0)              /* malloc lock semaphore */
#define ERRNO (*(int *)0x007BFF44)                  /* errno */

#define STR_C ((char *)0x00422A90)                  /* "C" */
#define STR_EMPTY ((char *)0x00422A80)              /* "" */
#define LCONV ((void *)0x00422A50)                  /* struct lconv of the C locale */
#define P05 ((const int *)0x00422A94)               /* {?, 5, 25, 125}: index (k & 3) */

#define PAGESZ 0x1000
#define MINSIZE 16
#define CHUNKSIZE(c) ((c)->size & ~3u)
#define CHUNK_AT(c, off) ((MChunk *)((u8 *)(c) + (off)))
#define CHUNK2MEM(c) ((void *)((u8 *)(c) + 8))
#define MEM2CHUNK(m) ((MChunk *)((u8 *)(m) - 8))

/* ---- Callees (library functions, not in sw2e_protos.h) ---- */

int func_00127CD0(void);                            /* GetThreadId (syscall) */
int func_00127E00(int sema);                        /* SignalSema */
int func_00127E20(int sema);                        /* WaitSema */
u8 *func_001202C8(void *reent, int incr);           /* _sbrk_r */
void func_0011D1A0(void *reent, void *mem);         /* _free_r */
int func_0011CDE8(SFile *fp);                       /* fflush */
int func_00122B70(SFile *fp);                       /* __swsetup */
int func_001207E0(const char *a, const char *b);    /* strcmp */
void *func_0011B780(void *reent, int n, int size);  /* _calloc_r */
int func_00128598(int fd, void *st);                /* _fstat stub: st_mode = S_IFCHR */
int func_001284D8(int fd, int off, int whence);     /* _lseek stub: returns -1 */
int func_00128590(int fd);                          /* isatty stub: returns 1 */
int func_00120628(void *cookie, int off, int whence); /* __sseek */
void func_0011D0D0(void *reent);                    /* _cleanup_r */

/* ---- Functions of this file, declared before use ---- */

int func_0011D608(u8 *reent, int fd, void *st);
int func_0011D668(SFile *fp, SUio *uio);
char *func_0011DAE0(u8 *reent, int category, const char *locale);
void *func_0011DB70(u8 *reent);
int func_0011DBC8(u8 *reent, int fd, int off, int whence);
void *func_0011DDE8(u8 *reent, u32 alignment, u32 bytes);
void func_0011E050(u8 *reent, u32 nb);
void *func_0011E2A8(u8 *reent, u32 bytes);
const u8 *func_0011EA08(const u8 *s, int c, u32 n);
void *func_0011EB80(void *to, const void *from, u32 n);
void *func_0011EC30(void *to, const void *from, u32 n);
void func_0011EDF8(void *reent);
void func_0011EE78(void *reent);
Bigint *func_0011EEC8(u8 *reent, int k);
void func_0011EF70(u8 *reent, Bigint *v);
Bigint *func_0011EFA0(u8 *reent, Bigint *b, int m, int a);
int func_0011F1D8(u32 x);
Bigint *func_0011F318(u8 *reent, int i);
Bigint *func_0011F350(u8 *reent, Bigint *a, Bigint *b);
int func_0011F7B8(Bigint *a, Bigint *b);

/* request2size: bytes + SIZE_SZ + MALLOC_ALIGN_MASK rounded, at least MINSIZE. */
static u32 request2size(u32 bytes)
{
    if (bytes + 0x13 < 0x1F)
        return 0x10;
    return (bytes + 0x13) & ~0xFu;
}

/* bin_index for sizes >= 0x200 (large bins); small sizes use size >> 3. */
static u32 bin_index(u32 sz)
{
    u32 n = sz >> 9;

    if (n == 0)
        return sz >> 3;
    if (n < 5)
        return (sz >> 6) + 0x38;
    if (n < 0x15)
        return n + 0x5B;
    if (n < 0x55)
        return (sz >> 12) + 0x6E;
    if (n < 0x155)
        return (sz >> 15) + 0x77;
    if (n < 0x555)
        return (sz >> 18) + 0x7C;
    return 0x7E;
}

/* 0x0011D498, 0x16C bytes. _malloc_trim_r: gives the free memory at the top of the heap back to
 * sbrk, keeping pad bytes. Returns 1 when memory was released. */
int func_0011D498(u8 *reent, u32 pad)
{
    u32 top_size;
    int extra;
    u8 *brk;

    func_0011EDF8(reent);
    top_size = CHUNKSIZE(TOP);
    extra = (int)((((top_size - pad) + (PAGESZ - MINSIZE - 1)) >> 12) - 1) * PAGESZ;
    if (extra >= PAGESZ) {
        brk = func_001202C8(reent, 0);
        if (brk == (u8 *)TOP + top_size) {
            if (func_001202C8(reent, -extra) != (u8 *)-1) {
                TOP->size = (top_size - extra) | 1;
                SBRKED_MEM -= extra;
                func_0011EE78(reent);
                return 1;
            }
            /* sbrk failed: re-read the break and fix the top size. */
            brk = func_001202C8(reent, 0);
            if ((int)(brk - (u8 *)TOP) >= MINSIZE) {
                SBRKED_MEM = brk - SBRK_BASE;
                TOP->size = (u32)(brk - (u8 *)TOP) | 1;
            }
        }
    }
    func_0011EE78(reent);
    return 0;
}

/* 0x0011D608, 0x5C bytes. _fstat_r: calls _fstat, copies errno into the reentrancy structure
 * when it failed and set errno. */
int func_0011D608(u8 *reent, int fd, void *st)
{
    int ret;

    ERRNO = 0;
    ret = func_00128598(fd, st);
    if (ret == -1 && ERRNO != 0)
        *(int *)reent = ERRNO;
    return ret;
}

/* 0x0011D668, 0x3E0 bytes. __sfvwrite: writes the iovec list of uio into the stream, through its
 * buffer (fully, line or not buffered, or a string stream). Returns 0, or -1 with __SERR set. */
int func_0011D668(SFile *fp, SUio *uio)
{
    const u8 *p = 0;
    u32 len;
    int w;
    int s;
    int nldist = 0;
    int nlknown;
    const u8 *nl;
    SIov *iov;

    if (uio->resid == 0)
        return 0;
    /* cantwrite */
    if (((fp->flags & 8) == 0 || fp->bf_base == 0) && func_00122B70(fp) != 0)
        return -1;

    iov = uio->iov;
    len = 0;
    if (fp->flags & 2) {
        /* Unbuffered: write directly, at most BUFSIZ at a time. */
        do {
            while (len == 0) {
                p = iov->base;
                len = iov->len;
                iov++;
            }
            w = fp->write(fp->cookie, (const char *)p, len < 0x401 ? len : 0x400);
            if (w <= 0)
                goto err;
            p += w;
            len -= w;
        } while ((uio->resid -= w) != 0);
    } else if ((fp->flags & 1) == 0) {
        /* Fully buffered (or string). */
        do {
            while (len == 0) {
                p = iov->base;
                len = iov->len;
                iov++;
            }
            w = fp->w;
            if (fp->flags & 0x200) {
                if (len < (u32)w)
                    w = len;
                func_0011EC30(fp->p, p, w);
                fp->w -= w;
                fp->p += w;
                w = len; /* pretend all was copied */
            } else if (fp->p > fp->bf_base && len > (u32)w) {
                func_0011EC30(fp->p, p, w);
                fp->p += w;
                if (func_0011CDE8(fp) != 0)
                    goto err;
            } else if (len >= (u32)(w = fp->bf_size)) {
                w = fp->write(fp->cookie, (const char *)p, w);
                if (w <= 0)
                    goto err;
            } else {
                w = len;
                func_0011EC30(fp->p, p, w);
                fp->w -= w;
                fp->p += w;
            }
            p += w;
            len -= w;
        } while ((uio->resid -= w) != 0);
    } else {
        /* Line buffered: flush at each newline. */
        nlknown = 0;
        do {
            if (len == 0) {
                nlknown = 0;
                do {
                    p = iov->base;
                    len = iov->len;
                    iov++;
                } while (len == 0);
            }
            if (!nlknown) {
                nl = func_0011EA08(p, '\n', len);
                nldist = nl != 0 ? (int)(nl + 1 - p) : (int)len + 1;
                nlknown = 1;
            }
            s = (u32)nldist <= len ? nldist : (int)len;
            w = fp->w + fp->bf_size;
            if (fp->p > fp->bf_base && s > w) {
                func_0011EC30(fp->p, p, w);
                fp->p += w;
                if (func_0011CDE8(fp) != 0)
                    goto err;
            } else if (s >= (w = fp->bf_size)) {
                w = fp->write(fp->cookie, (const char *)p, w);
                if (w <= 0)
                    goto err;
            } else {
                w = s;
                func_0011EC30(fp->p, p, w);
                fp->w -= w;
                fp->p += w;
            }
            if ((nldist -= w) == 0) {
                if (func_0011CDE8(fp) != 0)
                    goto err;
                nlknown = 0;
            }
            p += w;
            len -= w;
        } while ((uio->resid -= w) != 0);
    }
    return 0;

err:
    fp->flags |= 0x40;
    return -1;
}

/* 0x0011DA48, 0x94 bytes. _fwalk: calls function on every open stream (flags != 0) of all glue
 * blocks of reent, returns the OR of the results. */
int func_0011DA48(u8 *reent, int (*function)(SFile *fp))
{
    SGlue *g;
    SFile *fp;
    int n;
    int ret = 0;

    for (g = (SGlue *)(reent + RE_GLUE); g != 0; g = g->next) {
        fp = g->iobs;
        for (n = g->niobs - 1; n >= 0; n--, fp++) {
            if (fp->flags != 0)
                ret |= function(fp);
        }
    }
    return ret;
}

/* 0x0011DAE0, 0x8C bytes. _setlocale_r: only the "C" (or "") locale exists. Records the request
 * and returns "C", or 0 for any other locale name. */
char *func_0011DAE0(u8 *reent, int category, const char *locale)
{
    if (locale != 0) {
        if (func_001207E0(locale, STR_C) != 0 && func_001207E0(locale, STR_EMPTY) != 0)
            return 0;
        *(const char **)(reent + RE_LOCALE) = locale;
        *(int *)(reent + RE_CATEGORY) = category;
    }
    return STR_C;
}

/* 0x0011DB70, 0xC bytes. _localeconv_r: returns the C locale's struct lconv. */
void *func_0011DB70(u8 *reent)
{
    return LCONV;
}

/* 0x0011DB80, 0x24 bytes. setlocale: _setlocale_r on _impure_ptr. */
char *func_0011DB80(int category, const char *locale)
{
    return func_0011DAE0(IMPURE_PTR, category, locale);
}

/* 0x0011DBA8, 0x1C bytes. localeconv: _localeconv_r on _impure_ptr. */
void *func_0011DBA8(void)
{
    return func_0011DB70(IMPURE_PTR);
}

/* 0x0011DBC8, 0x60 bytes. _lseek_r: calls _lseek (a stub returning -1 here), copies errno into
 * the reentrancy structure on failure. */
int func_0011DBC8(u8 *reent, int fd, int off, int whence)
{
    int ret;

    ERRNO = 0;
    ret = func_001284D8(fd, off, whence);
    if (ret == -1 && ERRNO != 0)
        *(int *)reent = ERRNO;
    return ret;
}

/* 0x0011DC28, 0x154 bytes. __smakebuf: gives the stream a BUFSIZ (0x400) buffer from malloc, or
 * its one-byte buffer when unbuffered or out of memory. Character devices that are ttys become
 * line buffered. */
void func_0011DC28(SFile *fp)
{
    u8 st[0x70];                /* struct stat; st_mode at +4 */
    u8 *buf;
    int couldbetty;
    int size = 0x400;

    if (fp->flags & 2) {
        fp->bf_size = 1;
        fp->bf_base = fp->nbuf;
        fp->p = fp->nbuf;
        return;
    }
    if (fp->file < 0 || func_0011D608(fp->data, fp->file, st) < 0) {
        couldbetty = 0;
        fp->flags |= 0x800;
    } else {
        u32 mode = *(u32 *)(st + 4) & 0xF000;

        couldbetty = mode == 0x2000;            /* S_IFCHR */
        if (mode == 0x8000 && fp->seek == func_00120628) {   /* S_IFREG */
            fp->blksize = 0x400;
            fp->flags |= 0x400;
        } else {
            fp->flags |= 0x800;
        }
    }

    buf = func_0011E2A8(fp->data, size);
    if (buf == 0) {
        fp->bf_base = fp->nbuf;
        fp->bf_size = 1;
        fp->flags |= 2;
        fp->p = fp->nbuf;
        return;
    }
    fp->bf_base = buf;
    *(void (**)(void *))(fp->data + RE_CLEANUP) = func_0011D0D0;
    fp->flags |= 0x80;
    fp->bf_size = size;
    fp->p = buf;
    if (couldbetty && func_00128590(fp->file) != 0)
        fp->flags |= 1;
}

/* 0x0011DD80, 0x64 bytes. memalign: _memalign_r on _impure_ptr under the malloc lock. */
void *func_0011DD80(u32 alignment, u32 bytes)
{
    void *mem;

    func_0011EDF8(IMPURE_PTR);
    mem = func_0011DDE8(IMPURE_PTR, alignment, bytes);
    func_0011EE78(IMPURE_PTR);
    return mem;
}

/* 0x0011DDE8, 0x1C8 bytes. _memalign_r: allocates bytes aligned on alignment (plain malloc up
 * to 16); over-allocates, frees the leading and trailing parts. */
void *func_0011DDE8(u8 *reent, u32 alignment, u32 bytes)
{
    u32 nb;
    u8 *m;
    MChunk *p;
    MChunk *newp;
    u8 *brk;
    u32 leadsize;
    u32 newsize;
    int remainder_size;

    if (alignment < 0x11)
        return func_0011E2A8(reent, bytes);
    if (alignment < MINSIZE)
        alignment = MINSIZE;
    nb = request2size(bytes);
    m = func_0011E2A8(reent, nb + alignment + MINSIZE);
    if (m == 0)
        return 0;

    func_0011EDF8(reent);
    p = MEM2CHUNK(m);
    if ((u32)m % alignment != 0) {          /* func_00123FA0: unsigned modulo helper */
        brk = (u8 *)MEM2CHUNK((u32)(m + alignment - 1) & -alignment);
        if ((int)(brk - (u8 *)p) < MINSIZE)
            brk += alignment;
        newp = (MChunk *)brk;
        leadsize = brk - (u8 *)p;
        newsize = CHUNKSIZE(p) - leadsize;
        newp->size = newsize | 1;
        CHUNK_AT(newp, newsize)->size |= 1;
        p->size = (p->size & 1) | leadsize;
        func_0011D1A0(reent, m);
        p = newp;
    }

    remainder_size = (int)(CHUNKSIZE(p) - nb);
    if (remainder_size >= MINSIZE) {
        MChunk *remainder = CHUNK_AT(p, nb);

        remainder->size = remainder_size | 1;
        p->size = (p->size & 1) | nb;
        func_0011D1A0(reent, CHUNK2MEM(remainder));
    }
    func_0011EE78(reent);
    return CHUNK2MEM(p);
}

/* 0x0011DFB0, 0x54 bytes. malloc: _malloc_r on _impure_ptr under the malloc lock. */
void *func_0011DFB0(u32 bytes)
{
    void *mem;

    func_0011EDF8(IMPURE_PTR);
    mem = func_0011E2A8(IMPURE_PTR, bytes);
    func_0011EE78(IMPURE_PTR);
    return mem;
}

/* 0x0011E008, 0x48 bytes. free: _free_r on _impure_ptr under the malloc lock. */
void func_0011E008(void *mem)
{
    func_0011EDF8(IMPURE_PTR);
    func_0011D1A0(IMPURE_PTR, mem);
    func_0011EE78(IMPURE_PTR);
}

/* 0x0011E050, 0x258 bytes. malloc_extend_top: grows the heap with sbrk for a request of nb
 * bytes; aligns a non-contiguous new area, frees the old top into the bins, updates the memory
 * statistics. */
void func_0011E050(u8 *reent, u32 nb)
{
    MChunk *old_top = TOP;
    u32 old_top_size = CHUNKSIZE(old_top);
    u8 *old_end = (u8 *)old_top + old_top_size;
    int sbrk_size;
    int correction;
    u8 *brk;
    u8 *new_brk;
    u32 front_misalign;
    u64 total;

    sbrk_size = (int)(nb + TOP_PAD + MINSIZE);
    if (SBRK_BASE != (u8 *)-1)
        sbrk_size = (int)((sbrk_size + PAGESZ - 1) & ~(PAGESZ - 1));

    brk = func_001202C8(reent, sbrk_size);
    if (brk == (u8 *)-1)
        return;
    /* Someone else moved the break below our end: give up (unless nothing is held yet). */
    if (brk < old_end && old_top != INITIAL_TOP)
        return;

    SBRKED_MEM += sbrk_size;
    if (brk == old_end) {
        /* Contiguous: just grow the top chunk. */
        TOP->size = (sbrk_size + old_top_size) | 1;
    } else {
        if (SBRK_BASE == (u8 *)-1)
            SBRK_BASE = brk;
        else
            SBRKED_MEM += brk - old_end;

        front_misalign = (u32)(brk + 8) & 0xF;
        if (front_misalign != 0) {
            correction = 0x10 - front_misalign;
            brk += correction;
        } else {
            correction = 0;
        }
        correction += PAGESZ - ((u32)(brk + sbrk_size) & (PAGESZ - 1));

        new_brk = func_001202C8(reent, correction);
        if (new_brk == (u8 *)-1)
            return;
        SBRKED_MEM += correction;
        TOP = (MChunk *)brk;
        TOP->size = (u32)(new_brk - brk + correction) | 1;

        if (old_top != INITIAL_TOP) {
            if (old_top_size < MINSIZE) {
                TOP->size = 1;
                return;
            }
            /* Keep two fenceposts after the old top, free what is left of it. */
            old_top_size = (old_top_size - 12) & ~0xFu;
            old_top->size = (old_top->size & 1) | old_top_size;
            *(u32 *)((u8 *)old_top + old_top_size + 8) = 5;   /* fencepost sizes */
            CHUNK_AT(old_top, old_top_size)->size = 5;
            if (old_top_size >= MINSIZE)
                func_0011D1A0(reent, CHUNK2MEM(old_top));
        }
    }

    total = (u64)(long long)SBRKED_MEM;
    if (MAX_SBRKED_MEM < total)
        MAX_SBRKED_MEM = total;
    if (MAX_TOTAL_MEM < total)
        MAX_TOTAL_MEM = total;
}

/* Unlinks chunk p from its bin. */
#define UNLINK(p) do { MChunk *bk_ = (p)->bk; MChunk *fd_ = (p)->fd; \
                       fd_->bk = bk_; bk_->fd = fd_; } while (0)

/* Makes chunk p (split off victim at nb, size rem) the last remainder. */
static void link_last_remainder(MChunk *victim, u32 nb, int rem)
{
    MChunk *r = CHUNK_AT(victim, nb);

    victim->size = nb | 1;
    LAST_REMAINDER->bk = r;
    LAST_REMAINDER->fd = r;
    r->size = rem | 1;
    r->fd = LAST_REMAINDER;
    *(u32 *)((u8 *)r + rem) = rem;          /* foot */
    r->bk = LAST_REMAINDER;
}

/* 0x0011E2A8, 0x728 bytes. _malloc_r: dlmalloc allocation: exact small bin, large bin scan, last
 * remainder, binblock scan of bigger bins, then the top chunk (extended with sbrk if needed). */
void *func_0011E2A8(u8 *reent, u32 bytes)
{
    u32 nb = request2size(bytes);
    MChunk *victim;
    MChunk *bin;
    MChunk *q;
    u32 victim_size;
    int remainder_size;
    int idx;
    int startidx;
    u32 block;

    func_0011EDF8(reent);

    if (nb < 0x1F8) {
        /* Small request: exact bin, no traversal. */
        idx = nb >> 3;
        q = BIN_AT(idx);
        victim = q->bk;
        if (victim != q) {
            victim_size = CHUNKSIZE(victim);
            UNLINK(victim);
            CHUNK_AT(victim, victim_size)->size |= 1;
            goto done;
        }
        idx += 2;
    } else {
        idx = bin_index(nb);
        bin = BIN_AT(idx);
        for (victim = bin->bk; victim != bin; victim = victim->bk) {
            victim_size = CHUNKSIZE(victim);
            remainder_size = (int)(victim_size - nb);
            if (remainder_size >= MINSIZE) {
                --idx;  /* too big: leave it for the remainder logic below */
                break;
            }
            if (remainder_size >= 0) {
                UNLINK(victim);
                CHUNK_AT(victim, victim_size)->size |= 1;
                goto done;
            }
        }
        ++idx;
    }

    /* Last remainder. */
    victim = LAST_REMAINDER->fd;
    if (victim != LAST_REMAINDER) {
        victim_size = CHUNKSIZE(victim);
        remainder_size = (int)(victim_size - nb);
        if (remainder_size >= MINSIZE) {
            link_last_remainder(victim, nb, remainder_size);
            goto done;
        }
        LAST_REMAINDER->bk = LAST_REMAINDER;
        LAST_REMAINDER->fd = LAST_REMAINDER;
        if (remainder_size >= 0) {
            CHUNK_AT(victim, victim_size)->size |= 1;
            goto done;
        }
        /* Put it in its bin (frontlink). */
        if (victim_size < 0x200) {
            int i = victim_size >> 3;
            MChunk *b = BIN_AT(i);
            MChunk *f = b->fd;

            BINBLOCKS |= 1u << (i >> 2);
            victim->bk = b;
            victim->fd = f;
            b->fd = victim;
            f->bk = victim;
        } else {
            int i = bin_index(victim_size);
            MChunk *b = BIN_AT(i);
            MChunk *f = b->fd;
            MChunk *bk2 = b;

            if (f == b) {
                BINBLOCKS |= 1u << (i / 4);
            } else {
                while (f != b && victim_size < CHUNKSIZE(f))
                    f = f->fd;
                bk2 = f->bk;
            }
            victim->bk = bk2;
            victim->fd = f;
            f->bk = victim;
            bk2->fd = victim;
        }
    }

    /* Scan the bins of the next non-empty binblocks. */
    block = 1u << (idx / 4);
    if (block <= BINBLOCKS) {
        if ((block & BINBLOCKS) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & BINBLOCKS) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = BIN_AT(idx);
            do {
                for (victim = bin->bk; victim != bin; victim = victim->bk) {
                    victim_size = CHUNKSIZE(victim);
                    remainder_size = (int)(victim_size - nb);
                    if (remainder_size >= MINSIZE) {
                        UNLINK(victim);
                        link_last_remainder(victim, nb, remainder_size);
                        goto done;
                    }
                    if (remainder_size >= 0) {
                        CHUNK_AT(victim, victim_size)->size |= 1;
                        UNLINK(victim);
                        goto done;
                    }
                }
                bin = (MChunk *)((u8 *)bin + 8);
                if (idx < 0x3F) {   /* MALLOC_ALIGN 16: small bins go in pairs */
                    bin = (MChunk *)((u8 *)bin + 8);
                    ++idx;
                }
            } while ((++idx & 3) != 0);

            /* Clear the block bit when all its bins are empty. */
            do {
                if ((startidx & 3) == 0) {
                    BINBLOCKS &= ~block;
                    break;
                }
                --startidx;
                q = (MChunk *)((u8 *)q - 8);
            } while (q->fd == q);

            block <<= 1;
            if (BINBLOCKS < block || block == 0)
                break;
            while ((block & BINBLOCKS) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
    }

    /* Use the top chunk, extending it if needed. */
    remainder_size = (int)(CHUNKSIZE(TOP) - nb);
    if (CHUNKSIZE(TOP) < nb || remainder_size < MINSIZE) {
        func_0011E050(reent, nb);
        remainder_size = (int)(CHUNKSIZE(TOP) - nb);
        if (CHUNKSIZE(TOP) < nb || remainder_size < MINSIZE) {
            func_0011EE78(reent);
            return 0;
        }
    }
    victim = TOP;
    victim->size = nb | 1;
    TOP = CHUNK_AT(victim, nb);
    TOP->size = remainder_size | 1;

done:
    func_0011EE78(reent);
    return CHUNK2MEM(victim);
}

/* 0x0011E9D0, 0x34 bytes. _mbtowc_r for the C locale: one byte is one character. Returns 0 for
 * a null s or a null byte, -1 when n is 0, else 1. */
int func_0011E9D0(u8 *reent, int *pwc, const u8 *s, u32 n)
{
    int dummy;

    if (pwc == 0)
        pwc = &dummy;
    if (s == 0)
        return 0;
    if (n == 0)
        return -1;
    *pwc = *s;
    return *s != 0;
}

/* Quadword (16 bytes) used by the SCE mem* routines (lq/sq on the PS2). */
typedef struct Q128 {
    u64 lo;
    u64 hi;
} Q128;

/* True when one of the 16 bytes at q equals c (the original tests all bytes at once with
 * pxor/psubb/pand). */
static int quad_has_byte(const u8 *q, int c)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (q[i] == c)
            return 1;
    }
    return 0;
}

/* 0x0011EA08, 0xE0 bytes. memchr: first byte equal to c in n bytes, or 0; skips 16-byte aligned
 * blocks without a match first. */
const u8 *func_0011EA08(const u8 *s, int c, u32 n)
{
    c &= 0xFF;
    if (n >= 0x10 && ((u32)s & 0xF) == 0) {
        do {
            if (quad_has_byte(s, c))
                break;
            n -= 0x10;
            s += 0x10;
        } while (n >= 0x10);
    }
    while (n-- != 0) {
        if (*s == c)
            return s;
        s++;
    }
    return 0;
}

/* 0x0011EAE8, 0x94 bytes. memcmp: compares 16-byte blocks when both are aligned, then bytes;
 * returns the difference of the first differing bytes. */
int func_0011EAE8(const u8 *a, const u8 *b, u32 n)
{
    if (n >= 0x10 && (((u32)a | (u32)b) & 0xF) == 0) {
        for (;;) {
            const Q128 *qa = (const Q128 *)a;
            const Q128 *qb = (const Q128 *)b;
            int last = n < 0x20;

            if (qa->lo != qb->lo || qa->hi != qb->hi)
                break;
            a += 0x10;
            b += 0x10;
            n -= 0x10;
            if (last)
                break;
        }
    }
    while (n-- != 0) {
        if (*a != *b)
            return *a - *b;
        a++;
        b++;
    }
    return 0;
}

/* Forward copy shared by memcpy and memmove: 32-byte steps (two quadwords) when both pointers are
 * 16-byte aligned and n >= 32, then 8-byte steps, then bytes. */
static void copy_forward(u8 *d, const u8 *s, u32 n)
{
    if (n >= 0x20 && (((u32)s | (u32)d) & 0xF) == 0) {
        do {
            ((Q128 *)d)[0] = ((const Q128 *)s)[0];
            ((Q128 *)d)[1] = ((const Q128 *)s)[1];
            n -= 0x20;
            s += 0x20;
            d += 0x20;
        } while (n >= 0x20);
        while (n >= 8) {
            *(u64 *)d = *(const u64 *)s;
            n -= 8;
            s += 8;
            d += 8;
        }
    }
    while (n-- != 0)
        *d++ = *s++;
}

/* 0x0011EB80, 0xB0 bytes. memcpy: returns to. */
void *func_0011EB80(void *to, const void *from, u32 n)
{
    copy_forward((u8 *)to, (const u8 *)from, n);
    return to;
}

/* 0x0011EC30, 0x104 bytes. memmove: copies backwards byte by byte when the areas overlap with to
 * after from, else like memcpy. Returns to. */
void *func_0011EC30(void *to, const void *from, u32 n)
{
    u8 *d = (u8 *)to;
    const u8 *s = (const u8 *)from;

    if (s < d && d < s + n) {
        s += n;
        d += n;
        while (n-- != 0)
            *--d = *--s;
        return to;
    }
    copy_forward(d, s, n);
    return to;
}

/* 0x0011ED38, 0xC0 bytes. memset: fills with the byte c; quadword then doubleword stores when
 * the destination is 16-byte aligned and n >= 8, then bytes. Returns p. */
void *func_0011ED38(void *p, int c, u32 n)
{
    u8 *d = (u8 *)p;

    if (n >= 8 && ((u32)d & 0xF) == 0) {
        u64 pattern = (u64)(c & 0xFF) * 0x0101010101010101ULL;

        while (n >= 0x20) {
            ((Q128 *)d)[0].lo = pattern;
            ((Q128 *)d)[0].hi = pattern;
            ((Q128 *)d)[1].lo = pattern;
            ((Q128 *)d)[1].hi = pattern;
            n -= 0x20;
            d += 0x20;
        }
        while (n >= 8) {
            *(u64 *)d = pattern;
            n -= 8;
            d += 8;
        }
    }
    while (n-- != 0)
        *d++ = (u8)c;
    return p;
}

/* 0x0011EDF8, 0x7C bytes. __malloc_lock: recursive lock on the malloc semaphore per thread. */
void func_0011EDF8(void *reent)
{
    int thread = func_00127CD0();

    if (LOCK_OWNER != thread) {
        func_00127E20(LOCK_SEMA);
        LOCK_OWNER = thread;
    }
    LOCK_COUNT++;
}

/* 0x0011EE78, 0x4C bytes. __malloc_unlock: releases the semaphore when the count drops to 0. */
void func_0011EE78(void *reent)
{
    if (--LOCK_COUNT == 0) {
        LOCK_OWNER = -1;
        func_00127E00(LOCK_SEMA);
    }
}

/* 0x0011EEC8, 0xA4 bytes. _Balloc: Bigint with 1 << k words, from the free list of reent or
 * calloc; returns 0 when out of memory. */
Bigint *func_0011EEC8(u8 *reent, int k)
{
    Bigint **freelist = *(Bigint ***)(reent + RE_FREELIST);
    Bigint *rv;
    int x;

    if (freelist == 0) {
        freelist = (Bigint **)func_0011B780(reent, 4, 0x10);
        *(Bigint ***)(reent + RE_FREELIST) = freelist;
        if (freelist == 0)
            return 0;
    }
    rv = freelist[k];
    if (rv != 0) {
        freelist[k] = rv->next;
    } else {
        x = 1 << k;
        rv = (Bigint *)func_0011B780(reent, 1, x * 4 + 0x14);
        if (rv == 0)
            return 0;
        rv->k = k;
        rv->maxwds = x;
    }
    rv->wds = 0;
    rv->sign = 0;
    return rv;
}

/* 0x0011EF70, 0x2C bytes. _Bfree: puts v back on its free list. */
void func_0011EF70(u8 *reent, Bigint *v)
{
    Bigint **freelist;

    if (v != 0) {
        freelist = *(Bigint ***)(reent + RE_FREELIST);
        v->next = freelist[v->k];
        freelist[v->k] = v;
    }
}

/* 0x0011EFA0, 0x108 bytes. __multadd: b = b * m + a (16-bit half steps), growing b when the
 * carry needs a new word. */
Bigint *func_0011EFA0(u8 *reent, Bigint *b, int m, int a)
{
    int i = 0;
    int wds = b->wds;
    u32 *x = b->x;
    u32 carry = a;
    u32 xi;
    u32 y;
    u32 z;
    Bigint *b1;

    do {
        xi = *x;
        y = (xi & 0xFFFF) * m + carry;
        z = (xi >> 16) * m + (y >> 16);
        carry = z >> 16;
        *x++ = (z << 16) + (y & 0xFFFF);
    } while (++i < wds);

    if (carry != 0) {
        if (wds >= b->maxwds) {
            b1 = func_0011EEC8(reent, b->k + 1);
            func_0011EB80(&b1->sign, &b->sign, b->wds * 4 + 8);
            func_0011EF70(reent, b);
            b = b1;
        }
        b->x[wds] = carry;
        b->wds = wds + 1;
    }
    return b;
}

/* 0x0011F0A8, 0x130 bytes. __s2b: Bigint from the decimal digits s (nd digits, nd0 before the
 * point, the first 9 already in y9). */
Bigint *func_0011F0A8(u8 *reent, const char *s, int nd0, int nd, u32 y9)
{
    Bigint *b;
    int i;
    int k;
    int x;
    int y;

    x = (nd + 8) / 9;
    for (k = 0, y = 1; x > y; y <<= 1, k++)
        ;
    b = func_0011EEC8(reent, k);
    b->x[0] = y9;
    b->wds = 1;

    i = 9;
    if (9 < nd0) {
        s += 9;
        do {
            b = func_0011EFA0(reent, b, 10, *s++ - '0');
        } while (++i < nd0);
        s++;            /* skip the decimal point */
    } else {
        s += 10;
    }
    for (; i < nd; i++)
        b = func_0011EFA0(reent, b, 10, *s++ - '0');
    return b;
}

/* 0x0011F1D8, 0x80 bytes. __hi0bits: number of leading zero bits of x (32 for 0). */
int func_0011F1D8(u32 x)
{
    int k = 0;

    if ((x & 0xFFFF0000) == 0) {
        k = 16;
        x <<= 16;
    }
    if ((x & 0xFF000000) == 0) {
        k += 8;
        x <<= 8;
    }
    if ((x & 0xF0000000) == 0) {
        k += 4;
        x <<= 4;
    }
    if ((x & 0xC0000000) == 0) {
        k += 2;
        x <<= 2;
    }
    if ((x & 0x80000000) == 0) {
        k++;
        if ((x & 0x40000000) == 0)
            return 32;
    }
    return k;
}

/* 0x0011F258, 0xBC bytes. __lo0bits: shifts *y right past its trailing zero bits, returns their
 * count (32 for 0, *y unchanged then). */
int func_0011F258(u32 *y)
{
    int k;
    u32 x = *y;

    if (x & 7) {
        if (x & 1)
            return 0;
        if (x & 2) {
            *y = x >> 1;
            return 1;
        }
        *y = x >> 2;
        return 2;
    }
    k = 0;
    if ((x & 0xFFFF) == 0) {
        k = 16;
        x >>= 16;
    }
    if ((x & 0xFF) == 0) {
        k += 8;
        x >>= 8;
    }
    if ((x & 0xF) == 0) {
        k += 4;
        x >>= 4;
    }
    if ((x & 3) == 0) {
        k += 2;
        x >>= 2;
    }
    if ((x & 1) == 0) {
        k++;
        x >>= 1;
        if (x == 0)
            return 32;
    }
    *y = x;
    return k;
}

/* 0x0011F318, 0x38 bytes. __i2b: one-word Bigint holding i. */
Bigint *func_0011F318(u8 *reent, int i)
{
    Bigint *b = func_0011EEC8(reent, 1);

    b->x[0] = i;
    b->wds = 1;
    return b;
}

/* 0x0011F350, 0x20C bytes. __mult: Bigint product a * b (16-bit half multiplications). */
Bigint *func_0011F350(u8 *reent, Bigint *a, Bigint *b)
{
    Bigint *c;
    Bigint *t;
    int k;
    int wa;
    int wb;
    int wc;
    u32 *x;
    u32 *xa;
    u32 *xae;
    u32 *xb;
    u32 *xbe;
    u32 *xc;
    u32 *xc0;
    u32 y;
    u32 carry;
    u32 z;
    u32 z2;

    if (a->wds < b->wds) {
        t = a;
        a = b;
        b = t;
    }
    k = a->k;
    wa = a->wds;
    wb = b->wds;
    wc = wa + wb;
    if (wc > a->maxwds)
        k++;
    c = func_0011EEC8(reent, k);
    for (x = c->x, xa = x + wc; x < xa; x++)
        *x = 0;

    xa = a->x;
    xae = xa + wa;
    xb = b->x;
    xbe = xb + wb;
    xc0 = c->x;
    for (; xb < xbe; xb++, xc0++) {
        if ((y = *xb & 0xFFFF) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            do {
                z = (*x & 0xFFFF) * y + (*xc & 0xFFFF) + carry;
                carry = z >> 16;
                z2 = (*x++ >> 16) * y + (*xc >> 16) + carry;
                carry = z2 >> 16;
                *xc++ = (z2 << 16) | (z & 0xFFFF);
            } while (x < xae);
            *xc = carry;
        }
        if ((y = *xb >> 16) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            z2 = *xc;
            do {
                z = (*x & 0xFFFF) * y + (*xc >> 16) + carry;
                carry = z >> 16;
                *xc = (z << 16) | (z2 & 0xFFFF);
                xc++;
                z2 = (*x++ >> 16) * y + (*xc & 0xFFFF) + carry;
                carry = z2 >> 16;
            } while (x < xae);
            *xc = z2;
        }
    }
    for (xc0 = c->x, xc = xc0 + wc; wc > 0 && *--xc == 0; --wc)
        ;
    c->wds = wc;
    return c;
}

/* 0x0011F560, 0xFC bytes. __pow5mult: b * 5^k, with the powers 5^(4 * 2^i) cached in the
 * reentrancy structure (_p5s, first 625). */
Bigint *func_0011F560(u8 *reent, Bigint *b, int k)
{
    Bigint *b1;
    Bigint *p5;
    Bigint *p51;
    int i;

    if ((i = k & 3) != 0)
        b = func_0011EFA0(reent, b, P05[i], 0);
    if ((k >>= 2) == 0)
        return b;
    p5 = *(Bigint **)(reent + RE_P5S);
    if (p5 == 0) {
        p5 = func_0011F318(reent, 625);
        *(Bigint **)(reent + RE_P5S) = p5;
        p5->next = 0;
    }
    for (;;) {
        if (k & 1) {
            b1 = func_0011F350(reent, b, p5);
            func_0011EF70(reent, b);
            b = b1;
        }
        if ((k >>= 1) == 0)
            break;
        p51 = p5->next;
        if (p51 == 0) {
            p51 = func_0011F350(reent, p5, p5);
            p5->next = p51;
            p51->next = 0;
        }
        p5 = p51;
    }
    return b;
}

/* 0x0011F660, 0x158 bytes. __lshift: new Bigint b << k; frees b. */
Bigint *func_0011F660(u8 *reent, Bigint *b, int k)
{
    int i;
    int k1;
    int n;
    int n1;
    Bigint *b1;
    u32 *x;
    u32 *x1;
    u32 *xe;
    u32 z;

    n = k >> 5;
    k1 = b->k;
    n1 = n + b->wds + 1;
    for (i = b->maxwds; n1 > i; i <<= 1)
        k1++;
    b1 = func_0011EEC8(reent, k1);
    x1 = b1->x;
    for (i = 0; i < n; i++)
        *x1++ = 0;
    x = b->x;
    xe = x + b->wds;
    if ((k &= 0x1F) != 0) {
        k1 = 32 - k;
        z = 0;
        do {
            *x1++ = (*x << k) | z;
            z = *x++ >> k1;
        } while (x < xe);
        if ((*x1 = z) != 0)
            ++n1;
    } else {
        do {
            *x1++ = *x++;
        } while (x < xe);
    }
    b1->wds = n1 - 1;
    func_0011EF70(reent, b);
    return b1;
}

/* 0x0011F7B8, 0x68 bytes. __mcmp: compares two Bigints, returns <0, 0 or >0. */
int func_0011F7B8(Bigint *a, Bigint *b)
{
    u32 *xa;
    u32 *xa0;
    u32 *xb;
    int i;
    int j;

    i = a->wds;
    j = b->wds;
    if ((i -= j) != 0)
        return i;
    xa0 = a->x;
    xa = xa0 + j;
    xb = b->x + j;
    for (;;) {
        if (*--xa != *--xb)
            return *xa < *xb ? -1 : 1;
        if (xa <= xa0)
            break;
    }
    return 0;
}

/* 0x0011F820, 0x190 bytes. __mdiff: |a - b| as a new Bigint, sign set when a < b. */
Bigint *func_0011F820(u8 *reent, Bigint *a, Bigint *b)
{
    Bigint *c;
    int i;
    int wa;
    int borrow;
    int y;
    int z;
    u32 *xa;
    u32 *xae;
    u32 *xb;
    u32 *xbe;
    u32 *xc;

    i = func_0011F7B8(a, b);
    if (i == 0) {
        c = func_0011EEC8(reent, 0);
        c->wds = 1;
        c->x[0] = 0;
        return c;
    }
    if (i < 0) {
        c = a;
        a = b;
        b = c;
        i = 1;
    } else {
        i = 0;
    }
    c = func_0011EEC8(reent, a->k);
    c->sign = i;
    wa = a->wds;
    xa = a->x;
    xae = xa + wa;
    xb = b->x;
    xbe = xb + b->wds;
    xc = c->x;
    borrow = 0;
    do {
        y = (int)(*xa & 0xFFFF) - (int)(*xb & 0xFFFF) + borrow;
        borrow = y >> 16;
        z = (int)(*xa++ >> 16) - (int)(*xb++ >> 16) + borrow;
        borrow = z >> 16;
        *xc++ = ((u32)z << 16) | (y & 0xFFFF);
    } while (xb < xbe);
    while (xa < xae) {
        y = (int)(*xa & 0xFFFF) + borrow;
        borrow = y >> 16;
        z = (int)(*xa++ >> 16) + borrow;
        borrow = z >> 16;
        *xc++ = ((u32)z << 16) | (y & 0xFFFF);
    }
    while (*--xc == 0)
        wa--;
    c->wds = wa;
    return c;
}

/* 0x0011FA80, 0x198 bytes. __b2d: double nearest to the top bits of a (53 bits), with *e set to
 * the bit count so that a ~= d * 2^e. */
double func_0011FA80(Bigint *a, int *e)
{
    union {
        double d;
        u32 w[2];               /* little endian: w[0] low word, w[1] high word */
    } u;
    u32 *xa;
    u32 *xa0;
    u32 w;
    u32 y;
    u32 z;
    int k;

    xa0 = a->x;
    xa = xa0 + a->wds;
    y = *--xa;
    k = func_0011F1D8(y);
    *e = 32 - k;
    if (k < 11) {
        u.w[1] = 0x3FF00000 | (y >> (11 - k));
        w = xa > xa0 ? *--xa : 0;
        u.w[0] = (y << (32 - 11 + k)) | (w >> (11 - k));
        return u.d;
    }
    z = xa > xa0 ? *--xa : 0;
    if ((k -= 11) != 0) {
        u.w[1] = 0x3FF00000 | (y << k) | (z >> (32 - k));
        y = xa > xa0 ? *--xa : 0;
        u.w[0] = (z << k) | (y >> (32 - k));
    } else {
        u.w[1] = 0x3FF00000 | y;
        u.w[0] = z;
    }
    return u.d;
}

#endif /* SW2E_PC */
