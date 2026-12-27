/*
 * sound_front.c - the game's sound front end between 0x0023A160 and 0x0023AE2C: voices and
 * streamed sounds from the sound table file (0x0074B7D8: a count, then five words per sound),
 * two stream buffers in IOP memory (0x0074B7EC, switched by 0x0074B7F4), the effects banks
 * table (0x0040E9E0, nine words per sound group) and the volumes. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
/* The original code here sees func_00117C90 as returning an int: it does not mask the result
 * (which the function itself masks to a byte). */
#define SW2E_OWN_PROTO_func_00117C90
int func_00117C90(int a);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00117C70   /* the original callers here pass an int */
unsigned int func_00117C70(int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00117280   /* the original callers here see it this way */
void func_00117280(int, int, unsigned int, int, int, int, int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00117360   /* the original callers here see it this way */
void func_00117360(int, int, unsigned int, int);
#endif
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00117410   /* the original callers here see it this way */
void func_00117410(int, int, unsigned int, int, int, int, int);
#endif
#define SW2E_FILE_SOUND_FRONT_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#ifdef SW2E_PC
extern ps2ptr g_0074B7D8_a;                  /* the sound table */
#define g_0074B7D8 ((int *)PS2_PTR(g_0074B7D8_a))
#define g_0074B7D8_SET(v) (g_0074B7D8_a = PS2_ADDR(v))
#else
extern int *g_0074B7D8;
#define g_0074B7D8_a (*(ps2ptr *)&g_0074B7D8)
#define g_0074B7D8_SET(v) (g_0074B7D8 = (v))
#endif
extern int g_0074B7EC[];                 /* the two stream buffers */
extern u32 g_0074B7F4[];                 /* the one in use */
extern int g_0074B7D0[];                 /* [0] IOP memory cursor; the sound object starts here */
typedef struct {
    int iop;                             /* 0x00 IOP memory base (g_0074B7D0) */
    int iop_used;                        /* 0x04 (g_0074B7D4) */
    ps2ptr table;                        /* 0x08 the sound table (g_0074B7D8) */
    int w0C[2];
    int spu;                             /* 0x14 SPU memory base (g_0074B7E4) */
    int spu_used;                        /* 0x18 (g_0074B7E8) */
    int buf[2];                          /* 0x1C the two stream buffers (g_0074B7EC) */
    u32 cur;                             /* 0x24 the one in use (g_0074B7F4) */
} SoundObj;
#define SND ((SoundObj *)g_0074B7D0)
extern int g_0074B7D4[];
extern int g_0074B7E8[];
extern int g_0045D4C4, g_0045D4C8, g_0045D4CC;   /* (small data) */
extern u8 g_00669D60[];                  /* settings: +0x53, +0x54 volumes */
extern int g_00500474[];
#ifdef SW2E_PC
extern ps2ptr g_00500478_a;
#define g_00500478 ((u8 *)PS2_PTR(g_00500478_a))
#define g_00500478_SET(v) (g_00500478_a = PS2_ADDR(v))
#else
extern u8 *g_00500478;
#define g_00500478_a (*(ps2ptr *)&g_00500478)
#define g_00500478_SET(v) (g_00500478 = (v))
#endif
extern int g_0040E9E0[][9];              /* the effects banks */
extern int g_0043D010[0xB], g_0043D040[0xB];
extern char g_0043D070[];

void func_002A7840(void);

void func_0023AA60(int k, u32 dst, int a);
void func_0023AB00(int k, int a);
void func_0023AB70(u32 v);

/* 0x0023A160, 0x8 bytes, matching. */
int func_0023A160(void)
{
    return g_0045D4C4;
}

/* 0x0023A170, 0x8 bytes, matching. */
void func_0023A170(int v)
{
    g_0045D4C4 = v;
}

/* 0x0023A180, 0xE0 bytes, matching. Plays sound `k` on channel `ch` (some voices lower the music). */
void func_0023A180(int k, int ch, int off)
{
    int *e, v;
    int *t = (int *)PS2_PTR(SND->table);  /* the sound table (g_0074B7D8) */

    if (k >= *t)
        return;
#ifdef SW2E_PC
    e = (int *)PS2_PTR(PS2_ADDR(t) + (u32)k * 20u + 8);    /* (32-bit wrap, as on the PS2) */
#else
    e = t + k * 5 + 2;
#endif
    if (ch >= 4)
        return;
    if (k >= 0x1E62 && k < 0x1E71) {
        func_0023AB70(g_00669D60[0x53]);
        func_0023A170(1);
    }
    v = g_00500474[0] != 0 ? *(int *)((u8 *)PS2_PTR(g_00500474[1]) + 0x348) : 0;   /* [1] = g_00500478 */
    func_00117D00((unsigned int *)(e), ch, v, 0, off + func_00117DE0(), 0);
}

/* 0x0023A260, 0x24 bytes, matching. Whether channel 0 is playing. */
int func_0023A260(void)
{
    return func_00117C90(0) == 1;
}

/* 0x0023A290, 0x58 bytes, matching. */
void func_0023A290(int k)
{
    if (func_00102960(0) != 0 && k < 0xA6) {
        func_0023AB00(k, 1);
        func_0023A180(k, 0, 0);
    }
}

/* 0x0023A2F0, 0xDC bytes, matching. Plays streamed sound `a` and preloads `b` in the other buffer. */
int func_0023A2F0(int a, int b, int big)
{
    int lim = big != 0 ? 0x1478 : 0xEC;
    SoundObj *o;

    if (func_00102960(0) == 0)
        return 0;
    o = SND;
    if (a < lim)
        func_0023A180(a + 0xA6, 0, o->buf[o->cur] - func_00117DE0());
    o->cur = o->cur == 0;
    if (b < lim) {
        func_0023AA60(b + 0xA6, o->buf[o->cur], 0);
        func_00102960(0);
    }
    return 1;
}

/* 0x0023A3D0, 0x40 bytes, matching. */
void func_0023A3D0(void)
{
#ifdef SW2E_PC
    g_0074B7EC[0] = func_00117DE0();
    g_0074B7EC[1] = g_0074B7EC[0] + 0x28000;
#else
    u8 *v = (u8 *)func_00117DE0();        /* (an IOP address added as a pointer) */

    g_0074B7EC[0] = (int)v;
    g_0074B7EC[1] = (int)(v + 0x28000);
#endif
    g_0074B7F4[0] = 0;
}

/* 0x0023A410, 0x68 bytes, matching. Whether the voice still plays (stopped after 750 ticks). */
int func_0023A410(void)
{
    int r = func_00117C90(0) == 1;

    if (r && (u32)(func_001020C0() - g_0045D4C8) > 0x2EE) {
        g_0045D4CC = 1;
        r = 0;
        func_00117CE0(0);
    }
    return r;
}

/* 0x0023A480, 0x6C bytes, matching. Plays voice `k`. */
int func_0023A480(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    if (k >= 0xDF8)
        return 1;
    func_0023A180(k + 0x199, 0, 0);
    g_0045D4C8 = func_001020C0();
    return 1;
}

/* 0x0023A4F0, 0x64 bytes, matching. Loads voice `k`. */
int func_0023A4F0(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    if (!(k < 0xDF8))
        return 1;
    func_0023AB00(k + 0x199, 0);
    func_00102960(0);
    return 1;
}

/* 0x0023A560, 0x60 bytes, matching. */
int func_0023A560(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    if (!(k < 7))
        return 1;
    func_0023A180(k + 0x192, 0, 0);
    return 1;
}

/* 0x0023A5C0, 0x64 bytes, matching. */
int func_0023A5C0(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    if (!(k < 7))
        return 1;
    func_0023AB00(k + 0x192, 0);
    func_00102960(0);
    return 1;
}

/* 0x0023A630, 0x24 bytes, matching. */
int func_0023A630(void)
{
    return func_00117C90(0) == 1;
}

/* 0x0023A660, 0x70 bytes, matching. Loads sound `k` into the free stream buffer. */
int func_0023A660(int k)
{
    SoundObj *o;

    if (func_00102960(0) == 0)
        return 0;
    o = SND;
    if (k < 0x1E62) {
        func_0023AA60(k, o->buf[o->cur], 0);
        func_00102960(0);
    }
    return 1;
}

/* 0x0023A6D0, 0x90 bytes, matching. Plays it from there. */
int func_0023A6D0(int k)
{
    SoundObj *o;

    if (func_00102960(0) == 0)
        return 0;
    o = SND;
    if (k < 0x1E62)
        func_0023A180(k, 0, o->buf[o->cur] - func_00117DE0());
    o->cur = o->cur == 0;
    return 1;
}

/* 0x0023A760, 0x64 bytes, matching. */
int func_0023A760(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    if (!(k < 0xF))
        return 1;
    func_0023AB00(k + 0x1E62, 0);
    func_00102960(0);
    return 1;
}

/* 0x0023A7D0, 0x60 bytes, matching. */
int func_0023A7D0(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    if (!(k < 0xF))
        return 1;
    func_0023A180(k + 0x1E62, 0, 0);
    return 1;
}

/* 0x0023A830, 0x24 bytes, matching. */
int func_0023A830(void)
{
    return func_00117C90(0) == 1;
}

/* 0x0023A860, 0x48 bytes, matching. Puts the music volume back once the voice is over. */
void func_0023A860(void)
{
    if (func_0023A830() == 0 && func_0023A160() != 0) {
        func_0023AB70(g_00669D60[0x54]);
        func_0023A170(0);
    }
}

/* 0x0023A8B0, 0x4C bytes, matching. */
int func_0023A8B0(int k)
{
    if (func_00102960(0) == 0)
        return 0;
    func_0023A180(k, 0, 0);
    return 1;
}

/* 0x0023A900, 0x54 bytes, matching. */
int func_0023A900(int k, int a)
{
    if (func_00102960(0) == 0)
        return 0;
    func_0023AB00(k, a);
    return 1;
}

/* 0x0023A960, 0x4C bytes, matching. */
void func_0023A960(int k)
{
    if (func_00102960(0) != 0 && k < 7)
        func_0023A180(k + 0x192, 0, 0);
}

/* 0x0023A9B0, 0x54 bytes, matching. */
int func_0023A9B0(int k, int a)
{
    if (func_00102960(0) == 0)
        return 0;
    func_0023AB00(k + 0x192, a);
    return 1;
}

/* 0x0023AA10, 0x24 bytes, matching. Stops channel `ch`. */
void func_0023AA10(int ch)
{
    if (ch < 4)
        func_00117CE0(ch);
}

/* 0x0023AA40, 0x1C bytes, matching. */
void func_0023AA40(void)
{
    func_00117CC0();
}

/* 0x0023AA60, 0x9C bytes, matching. Loads sound `k` to IOP address `dst` (0: the default buffer). */
void func_0023AA60(int k, u32 dst, int a)
{
    int *t = (int *)PS2_PTR(SND->table);  /* the sound table (g_0074B7D8) */
#ifndef SW2E_PC
    int *e;
#endif

    if (k >= *t)
        return;
#ifndef SW2E_PC
    e = t + k * 5 + 2;
#endif
    if (dst == 0)
        dst = func_00117DE0();
#ifdef SW2E_PC
    {
        /* the PS2's 32-bit address arithmetic: some voice numbers have bit 31 set (0x80000000),
         * and k * 20 wraps around to the table's start there */
        u32 base = PS2_ADDR(t) + (u32)k * 20u;

        func_001026D0(0, 0x69, (void *)PS2_PTR((dst | 0x80000001)), a, *(int *)PS2_PTR(base + 16) << 0xB,
                      *(int *)PS2_PTR(base + 12) << 0xB, g_0043D070, 0x284);
    }
#else
    func_001026D0(0, 0x69, (void *)PS2_PTR((dst | 0x80000001)), a, e[2] << 0xB, e[1] << 0xB, g_0043D070, 0x284);
#endif
}

/* 0x0023AB00, 0x20 bytes, matching. */
void func_0023AB00(int k, int a)
{
    func_0023AA60(k, 0, a);
}

/* 0x0023AB20, 0x44 bytes, matching. Loads the sound table. */
void func_0023AB20(void)
{
    SND->table = PS2_ADDR(func_001026D0(1, 0x569, 0, 1, 0, 0, g_0043D070, 0x290));   /* g_0074B7D8 */
}

/* 0x0023AB70, 0x48 bytes, matching. Sets the music volume (0-15). */
void func_0023AB70(u32 v)
{
    func_00117C70((int)(v & 0xFF) * 0x2CDC / 0xF);
}

/* 0x0023ABC0, 0x74 bytes, matching. The eleven effects groups' volumes and pans. */
void func_0023ABC0(void)
{
    int k;

    for (k = 0; k < 0xB; k++) {
        func_00117A90(k, 100 - g_0043D010[k]);
        func_00117A40(k, g_0043D040[k]);
    }
}

/* 0x0023AC40, 0x2C bytes, matching. */
void func_0023AC40(void)
{
    func_001178A0();
    func_002A7840();
    func_0023ABC0();
}

/* 0x0023AC70, 0x50 bytes, matching. Plays effect `s` (bank by the high byte). */
void func_0023AC70(u32 s, int a, int b, int c, int d)
{
    int *g = g_0040E9E0[(int)s >> 8];

    func_00117280(g[7], g[8], s & 0xFF, a, b, c, d);
}

/* 0x0023ACC0, 0x44 bytes, matching. */
void func_0023ACC0(u32 s, int a)
{
    int *g = g_0040E9E0[(int)s >> 8];

    func_00117360(g[7], g[8], s & 0xFF, a);
}

/* 0x0023AD10, 0x50 bytes, matching. */
void func_0023AD10(u32 s, int a, int b, int c, int d)
{
    int *g = g_0040E9E0[(int)s >> 8];

    func_00117410(g[7], g[8], s & 0xFF, a, b, c, d);
}

/* 0x0023AD60, 0x38 bytes, matching. */
void func_0023AD60(int i)
{
    int *e = g_0040E9E0[i];

    func_00117650(e[7], e[8]);
}

/* 0x0023ADA0, 0x8C bytes, matching. Frees the battle's effects banks. */
void func_0023ADA0(void)
{
    int k;

    for (k = 0; k < 0xCB; k++) {
        int *e = g_0040E9E0[k];

        if (e[7] >= 4 && e[7] < 0xB && e[8] < 0xF) {
            func_00117AE0(e[7], e[8]);
            e[8] = 0xF;
        }
    }
    (*g_0074B7E8) = 0;
    (*g_0074B7D4) = 0;
}

/* ---- Effects banks loading (rows of g_0040E9E0: SPU address, IOP address, -, body offset,
 * body size, head offset, head size, group, slot 0xF none), the battle's stage banks and the
 * stage objects' sounds (parts of 0x0023AE30-0x0023BC48). ---- */

extern int g_0074B7E4;                   /* SPU memory cursor */
extern u8 g_0074B7F8[];                  /* the banks object (0x0074B7F8-0x0074B863) */
typedef struct {
    unsigned long long mask[5];          /* 0x00 bit masks (g_0074B7F8 ... g_0074B818) */
    int w28;                             /* 0x28 (g_0074B820) */
    int bank[4];                         /* 0x2C the stage's four banks (g_0074B824-g_0074B830) */
    ps2ptr objs;                         /* 0x3C u8 *: the stage objects' sounds, 0x10 each */
    ps2ptr ids;                          /* 0x40 int *: their sound ids */
    ps2ptr kinds;                        /* 0x44 u8 *: their kinds */
    int n;                               /* 0x48 their count (g_0074B840) */
    int w4C[8];                          /* 0x4C (g_0074B844-g_0074B860) */
} BankObj;
#define BK ((BankObj *)g_0074B7F8)
#define BK_SET_objs(v) (BK->objs = PS2_ADDR(v))
#define BK_SET_ids(v) (BK->ids = PS2_ADDR(v))
#define BK_SET_kinds(v) (BK->kinds = PS2_ADDR(v))
#define BK_SETO(f, v) (o->f = PS2_ADDR(v))
extern u8 g_006A3A30[][0xC0];
extern u8 g_00574DE0[];                  /* the units, 0x630 bytes each */
extern u8 g_00693970[];                  /* the game state */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} SBits8;
#ifdef SW2E_PC
extern ps2ptr g_005BD724_a;
#define g_005BD724 ((u8 *)PS2_PTR(g_005BD724_a))
#define g_005BD724_SET(v) (g_005BD724_a = PS2_ADDR(v))
#else
extern u8 *g_005BD724;
#define g_005BD724_a (*(ps2ptr *)&g_005BD724)
#define g_005BD724_SET(v) (g_005BD724 = (v))
#endif
extern int g_0043D080[];
extern int g_0043D0F0[];

#define GAME_FLAGS (*(u32 *)(g_00669D60 + 0x200))

u32 func_002D6B50(void);
void func_002A5D70(u32 idx, u8 *e, int v);

/* 0x0023AE30, 0x11C bytes, matching. Loads bank `k` (head to SPU memory, body to IOP memory). */
void func_0023AE30(int k, int wait)
{
    SoundObj *o = SND;
    u32 dst;
    int *e = g_0040E9E0[k];
    int n = e[4] != 0;

    if (n) {
        int u = o->iop_used;
        u32 b = o->iop;

        e[1] = u + 0x2A800;
        dst = b + u;
        o->iop_used = u + (e[4] << 0xB);
    }
    func_001026D0(1, 0x568, (void *)PS2_PTR((e[0] | 2)), wait, e[6] << 0xB, e[5] << 0xB, g_0043D070, 0x327);
    if (n != 0)
        func_001026D0(1, 0x567, (void *)PS2_PTR((dst | 3)), wait, e[4] << 0xB, (e[3] + 0x55) * 0x800,
                      g_0043D070, 0x32B);
    if (wait != 0)
        func_0023AD60(k);
}

/* 0x0023AF50, 0xC4 bytes, matching. Opens bank `k` (once) and loads it while SPU memory lasts. */
void func_0023AF50(int k, int wait)
{
    int *e = g_0040E9E0[k];

    if (e[8] == 0xF) {
        SoundObj *o = SND;
        int r = func_00117B20(e[7], (unsigned int *)(e));

        e[8] = r;
        if (r < 0xF) {
            int base = o->spu, used = o->spu_used;

            e[0] = base + used;
            used += e[6];
            o->spu_used = used;
            if ((u32)(base + used) < 0x1FE0BF)
                func_0023AE30(k, wait);
        }
    }
}

/* 0x0023B320, 0x9C bytes, matching. */
void func_0023B320(void)
{
    int k;
    u8 *u = g_00574DE0;

    for (k = 0; k < 0x8F; k++, u += 0x630) {
        if (((SBits8 *)(u + 0x198))->f1 != 0) {
            func_0016C9B0(u);
            if ((u32)(*(int *)(u + 0x118) - 0x3D) < 3)
                func_00204D20(g_00693970 + *(short *)(u + 0x178) * 0xC0 + 0x100C0);   /* officer record */
        }
    }
}

/* 0x0023B3C0, 0x168 bytes, matching. Switches the stage's ambient banks on or off. */
void func_0023B3C0(int on, int all)
{
    int v = on != 0 ? g_00669D60[0x53] * 0x3FFF / 0xF : 0;
    BankObj *o;

    if (all == 0)
        func_001174F0(g_0040E9E0[2][7], v, 0);
    o = BK;
    if (o->bank[0] != 0xCB) {
        int *e = g_0040E9E0[o->bank[0]];

        func_001174F0(e[7], v, 0);
    }
    if (o->bank[1] != 0xCB) {
        int *e = g_0040E9E0[o->bank[1]];

        func_001174F0(e[7], v, 0);
    }
    if (o->bank[2] != 0xCB) {
        int *e = g_0040E9E0[o->bank[2]];

        func_001174F0(e[7], v, 0);
    }
    if (o->bank[3] != 0xCB) {
        int *e = g_0040E9E0[o->bank[3]];

        func_001174F0(e[7], v, 0);
    }
}

/* 0x0023B530, 0x44 bytes, matching. Sets the effects volume (0-15). */
void func_0023B530(u32 v)
{
    func_00117620((int)(v & 0xFF) * 0x3FFF / 0xF);
}

/* 0x0023B580, 0x40 bytes, matching. Starts the sound system. */
void func_0023B580(void)
{
    func_00114FA0(0x32000, 0x59800);
    func_0023B020();
    func_0023AB20();
    func_002A7970();
}

/* 0x0023B5C0, 0x2C bytes, matching. */
void func_0023B5C0(void)
{
    BankObj *o = BK;

    o->w28 = 0;
    o->mask[2] = o->mask[0];
    o->mask[4] = o->mask[0];
    o->mask[3] = o->mask[1];
    o->mask[1] = 0;
    o->mask[0] = 0;
}

/* 0x0023B5F0, 0x60 bytes, matching. */
void func_0023B5F0(void)
{
    BankObj *o = BK;

    if (o->objs != 0)
        func_00102EC0((u8 *)PS2_PTR(o->objs));
    if (o->ids != 0)
        func_00102EC0((u8 *)PS2_PTR(o->ids));
    if (o->kinds != 0)
        func_00102EC0((u8 *)PS2_PTR(o->kinds));
}

typedef union { int i; u8 b[4]; } SoundId;

/* 0x0023B650, 0x244 bytes, matching. The stage objects' sounds (their kinds 0-4, banks from the stage's
 * four). */
int func_0023B650(void)
{
    u32 j;
    u8 *e;
    int *out;
    SoundId id;
    BankObj *o;
    u32 n;
    u8 *kinds;

    o = BK;
    e = (u8 *)PS2_PTR(o->objs);
    out = (int *)PS2_PTR(o->ids);
    kinds = (u8 *)PS2_PTR(o->kinds);
    id.i = 0x8F;
    n = func_002D6B50();
    for (j = 0; j < n; j++, e += 0x10, out++, kinds++) {
        int b;

        if ((unsigned long)id.i >= 0xF3)
            return 0;
        func_002D6B60(j, PS2_ADDR(e), (unsigned int *)(out));
        func_002A5D70((long)id.i, e, *out);
        switch (*out) {
        case 0x404:
        case 0x405:
        case 0x407:
            *kinds = 1;
            break;
        case 0x40A:
        case 0x40B:
        case 0x40C:
            *kinds = 2;
            break;
        case 0x400:
        case 0x401:
        case 0x408:
        case 0x409:
        case 0x40D:
        case 0x40F:
            *kinds = 3;
            break;
        case 0x60B:
            *kinds = 4;
            break;
        default:
            *kinds = 0;
            break;
        }
        b = *out >> 8;
        switch (b) {
        case 4:
            b = o->bank[0];
            break;
        case 5:
            b = o->bank[1];
            break;
        case 6:
            b = o->bank[2];
            break;
        case 7:
            b = o->bank[3];
            break;
        }
        *out = (b << 8) + (*out & 0xFF);
        id.i = id.i + 1;
    }
    return 1;
}

/* 0x0023B8A0, 0x178 bytes, matching. Loads the stage's banks and its objects' sounds. */
void func_0023B8A0(void)
{
    u32 v, n;
    BankObj *o = BK;

    if ((GAME_FLAGS & 4) != 0)
        v = 0x1C;
    else if ((GAME_FLAGS & 8) != 0)
        v = 0x1B;
    else
        v = *(u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BD724)) + 2);
    o->bank[0] = g_0043D080[v];
    o->bank[1] = v + 0x7E;
    o->bank[3] = v + 0xB0;
    o->bank[2] = g_0043D0F0[v];
    if (o->bank[0] != 0xCB)
        func_0023AF50(o->bank[0], 1);
    func_0023AF50(o->bank[1], 1);
    if (o->bank[2] != 0xCB)
        func_0023AF50(o->bank[2], 1);
    func_0023AF50(o->bank[3], 1);
    o->w4C[3] = 0;
    o->w4C[1] = 0xFF;
    o->w4C[0] = 0xFF;
    o->w4C[2] = 0;
    o->w4C[5] = 0xFF;
    o->w4C[4] = 0xFF;
    o->w4C[7] = 0;
    o->w4C[6] = 0;
    o->objs = 0;
    o->ids = 0;
    o->kinds = 0;
    if ((GAME_FLAGS & 4) != 0)
        return;
    n = func_002D6B50();
    if (n > 100)
        n = 100;
    o->n = n;
    if (n != 0) {
        BK_SETO(objs, func_00102DB0(0x10, n << 4));
        BK_SETO(ids, (int *)(func_00102DB0(0x10, n << 2)));
        BK_SETO(kinds, func_00102DB0(0x10, n));
        func_0023B650();
    }
}

/* 0x0023BBE0, 0x8 bytes, matching. */
void func_0023BBE0(void)
{
}

/* 0x0023BBF0, 0x28 bytes, matching. Officer kind `k`'s voice bank. */
int func_0023BBF0(int k)
{
    int v;

    if (k < 0 || k >= 0x33)
        v = 0xCB;
    else
        v = k + 0x33;
    return v - 0x2A;
}

/* 0x0023BC20, 0x28 bytes, matching. */
int func_0023BC20(int k)
{
    int v;

    if (k < 0 || k >= 0x33)
        v = 0xCB;
    else
        v = k + 0x33;
    return v - 0x33;
}

typedef struct { int officer; u8 pad4[0x14]; int used; u8 pad1C[0x2C]; } PlayerSet;     /* 0x48 bytes */
typedef struct { u8 pad0[0x88]; PlayerSet player[2]; } GameSettings;
typedef struct { u8 pad0[5]; u8 voice; u8 pad6[0x26]; } OfficerKind;     /* 0x2C bytes */
extern int g_00669DE8[];                 /* the first player's officer (settings +0x88) */
extern ps2ptr g_005BA6A0[];              /* the officers' kind records */


#define SET ((GameSettings *)g_00669D60)
#define VOICE_KIND(o) (((OfficerKind *)PS2_PTR(g_005BA6A0[0]))[func_002F27D0(o)].voice)

/* 0x0023BC50, 0x2B4 bytes, matching. Picks and loads each player's voice bank by their officer (settings
 * +0x88 + p * 0x48, when +0xA0 is set): the main officers by 0x0019A5A0, the others by their kind
 * byte (+5 of their kind record), kept at 0x0074B7DC + p * 4; the second player's only when it
 * differs from the first's. */
void func_0023BC50(void)
{
    int p, v, o;

#ifdef SW2E_PC
    v = 0;                   /* (the original starts with whatever the register held) */
#endif
    for (p = 0; p < 2; p++) {
        if (SET->player[p].used == 0)
            continue;
        o = SET->player[p].officer;
        if (o >= 0 && o < 0x1A)
            v = func_0019A5A0(func_002F27D0(o)) + 9;
        else if (o == 0x1A)
            v = VOICE_KIND(o) + 9;
        else if (o == 0x1B)
            v = VOICE_KIND(o) + 9;
        else if (o == 0x65 || o == 0x18E)
            v = func_0023BBF0(VOICE_KIND(o));
        else if (o == 0x135 || o == 0x141 || o == 0x16D)
            v = func_0023BC20(VOICE_KIND(o));
        else if (o >= 0x1C && o < 400)
            v = func_0023BBF0(VOICE_KIND(o));
        else if (o >= 400 && o < 0x19F)
            v = func_0023BC20(VOICE_KIND(o));
        /* (others: the previous player's value stays) */
        SND->w0C[p] = v;
        if (p == 0)
            func_0023AF50(v, 1);
        else if (o != g_00669DE8[0])
            func_0023AF50(v, 1);
    }
}

extern u8 g_00693970[];                  /* the game state (units first, 0x88 bytes) */

/* The voice bank of soldier kind `k`; 0xCB: none. */
static inline int kind_bank(int k)
{
    if (k < 0 || k >= 0x33)
        return 0xCB;
    return k + 0x33;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0023BA20, 0x1C0 bytes. Loads the voice banks of the soldier kinds on the field (up to 15
 * different kinds among the living soldiers, flag 0x400; not kinds 0x22-0x26, which have
 * none). */
void func_0023BA20(void)
{
    int kinds[15];
    u32 n, i;

    for (i = 0; i < 15; i++)
        kinds[i] = 0x33;
    n = 0;
    for (i = 0; i < 0x1AD; i++) {
        u8 *u = g_00693970 + i * 0x88;
        u32 f = *(u32 *)(u + 0x80), j;
        int k, bank;

        if ((f & 1) == 0 || (f & 0x400) == 0 || (f & 0x30) != 0 || (f & 0x180) != 0)
            continue;
        k = ((u8 *)PS2_PTR(*(u32 *)(u + 8)))[5];
        bank = kind_bank(k);
        if (bank == 0xCB || (bank >= 0x55 && bank <= 0x59))
            continue;
        for (j = 0; j < n; j++) {
            if (kinds[j] == k)
                break;
        }
        if (j < n)
            continue;
        if (n > 14)
            break;
        kinds[n++] = k;
    }
    for (i = 0; i < n; i++) {
        int bank = kind_bank(kinds[i]);

        if (bank != 0xCB)
            func_0023AF50(bank, 1);
    }
}
#pragma pop

void func_0017DF10(void);
void func_0017DE50(void);
void func_002A7560(void);

/* 0x0023BF10, 0x38 bytes, matching. */
void func_0023BF10(void)
{
    BankObj *o = BK;

    o->mask[3] = 0;
    o->mask[2] = 0;
    o->mask[1] = 0;
    o->mask[0] = 0;
    o->mask[4] = 0;
    o->w28 = 0;
    o->bank[3] = 0xCB;
    o->bank[2] = 0xCB;
    o->bank[1] = 0xCB;
    o->bank[0] = 0xCB;
}

/* 0x0023BF50, 0x44 bytes, matching. Loads the battle's banks. */
void func_0023BF50(void)
{
    func_0023ADA0();
    func_0023BF10();
    func_0023BC50();
    func_0023BBE0();
    func_0023BA20();
    func_0023B8A0();
}

/* 0x0023BFA0, 0x4C bytes, matching. Stops the battle's sounds. */
void func_0023BFA0(void)
{
    func_0017DF10();
    func_0023AC40();
    func_0023AA40();
    func_0023ADA0();
    func_0023B5F0();
    func_002A7870();
    func_00114C90(0);
}

/* 0x0023BFF0, 0x5C bytes, matching. Starts them. */
void func_0023BFF0(void)
{
    func_00114C90(0);
    func_002A78B0();
    func_0023BF50();
    func_0023A3D0();
    func_0017DE50();
    if (func_0032E7B0() == 0) {
        func_0035DAA0();
        func_00114E30();
    }
}

/* 0x0023C050, 0x7C bytes, matching. The speaker set-up (3 mono .. 0 surround?). */
void func_0023C050(int k)
{
    switch (k) {
    case 0:
        func_00114D30(3);
        break;
    case 1:
        func_00114D30(2);
        break;
    case 2:
        func_00114D30(1);
        break;
    case 3:
        func_00114D30(0);
        break;
    }
}

/* 0x0023C0D0, 0x24 bytes, matching. */
void func_0023C0D0(void)
{
    func_002A7560();
    func_002A77F0();
}

/* 0x0023C100, 0x1C bytes, matching. */
void func_0023C100(void)
{
    func_0017DDE0();
}

/* 0x0023C120, 0x24 bytes, matching. */
void func_0023C120(void)
{
    func_0023B580();
    func_0017E130();
}

/* 0x0023C150, 0x8 bytes, matching. */
void func_0023C150(void)
{
}

/* 0x0023C160, 0x24 bytes, matching. */
void func_0023C160(void)
{
    func_0023AC40();
    func_0023ADA0();
}
