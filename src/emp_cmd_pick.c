/*
 * emp_cmd_pick.c - Empire command pieces between 0x00335000 and 0x00336AD4: the officer choice
 * command (block at 0x007B5E70: four records of 7 ints (officer, two kinds, their arguments), +0x70
 * count, +0x74 the chosen one; the command state's +0x69C points at {step, counter, records}), the
 * 0x007B5F00 slots, and helpers picking the best officer of a force or a list (officers are
 * 0..0x19E, 0x19F = none). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_CMD_PICK_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F8E50   /* the original callers here use its result unmasked */
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#ifndef SW2E_PC
int func_002F8E50(int);
#endif
int func_001204B0();

int func_002F7D90(int k, int (*keep)(), int a, int b, int sort, int unused);   /* (emp_officer.c) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 g_00417330[];
extern u8 g_00417380[];
extern u8 g_004173D0[];
extern u8 g_00417420[];
extern char g_00459540[];
extern u8 g_0056CCCC[];

#include "sw2e_draw.h"
typedef unsigned long long u64;

#ifdef SW2E_PC
extern u32 g_7000015C;                   /* (scratchpad) the random seed */
#else
#define g_7000015C (*(u32 *)0x7000015C)                   /* (scratchpad) the random seed */
#endif
#ifdef SW2E_PC
extern u8 g_00500764;
#else
extern u8 g_00500764[];
#define g_00500764 (g_00500764[0])
#endif
#ifdef SW2E_PC
extern u8 g_00500765;
#else
extern u8 g_00500765[];
#define g_00500765 (g_00500765[0])
#endif
#ifdef SW2E_PC
extern u16 g_0050074C;
#else
extern u16 g_0050074C[];
#define g_0050074C (g_0050074C[0])
#endif
#ifdef SW2E_PC
extern u16 g_0050074E;
#else
extern u16 g_0050074E[];
#define g_0050074E (g_0050074E[0])
#endif
extern u32 g_0045D744;                   /* (small data) the highlighted record */
extern char g_007B4E60[];
extern int g_0056CCA4[4];
#ifdef SW2E_PC
extern float g_0056CCC0;
#else
extern float g_0056CCC0[];
#define g_0056CCC0 (g_0056CCC0[0])
#endif
#ifdef SW2E_PC
extern float g_0056CCC4;
#else
extern float g_0056CCC4[];
#define g_0056CCC4 (g_0056CCC4[0])
#endif
extern int g_007B5E70[];
extern int g_007B5F00[9][3];
extern int g_007B5F30[];
#ifdef SW2E_PC
extern ps2ptr g_0043C560_a;
#define g_0043C560 ((u8 *)PS2_PTR(g_0043C560_a))
#define g_0043C560_SET(v) (g_0043C560_a = PS2_ADDR(v))
#else
extern u8 *g_0043C560[];
#define g_0043C560 (g_0043C560[0])
#define g_0043C560_a (*(ps2ptr *)&g_0043C560)
#define g_0043C560_SET(v) (g_0043C560 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C578_a;
#define g_0043C578 ((u8 *)PS2_PTR(g_0043C578_a))
#define g_0043C578_SET(v) (g_0043C578_a = PS2_ADDR(v))
#else
extern u8 *g_0043C578[];
#define g_0043C578 (g_0043C578[0])
#define g_0043C578_a (*(ps2ptr *)&g_0043C578)
#define g_0043C578_SET(v) (g_0043C578 = (v))
#endif

#define PAD1_PRESSED() ((g_00500764 & 1) == 0 || (g_00500765 & 1) != 1 ? 0 : g_0050074C)
#define PAD1_REPEAT() ((g_00500764 & 1) == 0 || (g_00500765 & 1) != 1 ? 0 : g_0050074E)
#define FONT_COLOUR(c) (g_0056CCA4[3] = g_0056CCA4[2] = g_0056CCA4[1] = g_0056CCA4[0] = (c))

/* The command's block: step, counter, records. */
typedef struct {
    int step;
    int count;
    SW2E_PFIELD(int *) recs;
} PickCmd;

#define PROVINCE_OK_F(p) ((p) >= 0 && (p) < func_0030AB90())
#define PICK() PS2_LOADP(PickCmd *, ((u8 *)((u8 *)func_002FC2C0()) + 0x69C))
#define PICK_SET(v) PS2_STOREP(PickCmd *, ((u8 *)((u8 *)func_002FC2C0()) + 0x69C), v)
#define REC_COUNT(r) ((r)[0x1C])
#define REC_CHOSEN(r) ((r)[0x1D])

void func_002C7310(int x, int y, int a, int w, int h, int c, int d);
void func_0037E480(int c, int k, int x, int y, int a, char *t, int isnew, int mark, int noedge);
void func_0037E920(int c, int k, int x, int y, int a, char *t, int noedge);

/* 0x00335000, 0x50 bytes, matching. Clears the records. */
static void func_00335000(int *r)
{
    int k;

    REC_COUNT(r) = 0;
    REC_CHOSEN(r) = 4;
    for (k = 0; k < 4; k++, r += 7) {
        r[0] = 0x19F;
        r[1] = 100;
        r[3] = -1;
        r[5] = -1;
        r[2] = 100;
        r[4] = -1;
        r[6] = -1;
    }
}

/* 0x00335050, 0xC bytes, matching. */
int *func_00335050(void)
{
    return &g_007B5E70[0x1E];
}

/* 0x00335060, 0x30 bytes, matching. */
void func_00335060(PickCmd *c)
{
    c->step = 0;
    c->count = 0;
    SW2E_PSET(c->recs, g_007B5E70);
    func_00335000(g_007B5E70);
}

/* Whether `o` is an officer index (the original's inlined test, kept in a register). */
static inline int officer_v(int o)
{
    int ok = o >= 0;

    if (ok)
        ok = o < 0x19F;
    return ok;
}

/* 0x00335090, 0x268 bytes, matching. Fills the records: maybe the player's officer, then up to four of the
 * force's officers. */
#pragma push
#pragma opt_propagation off
void func_00335090(int *r)
{
    int f = func_00327D50();
    int k;
    int list[4];
    int c;
    int c2;
    int n;
    int *l;

    func_00335000(r);
    func_002FD490();
    n = func_002F7D90(0, func_002F82A0, f, 0, 1, 0);
    l = (int *)(func_002F7B10());
    func_002F7C40((unsigned int *)(l), n);
    c = func_00327870();
    c2 = 0x19F;                          /* (a second candidate: always none here) */
    if (officer_v(c) && func_002F3EC0(c) == 0)
        c = 0x19F;
    if (officer_v(c2) && func_002F3EC0(0x19F) == 0)
        c2 = 0x19F;
    REC_COUNT(r) = 0;
    if ((officer_v(c) || officer_v(c2)) && func_0030CB50(0x32) != 0) {
        if (officer_v(c) && officer_v(c2)) {
            list[0] = c = func_0030CB50(0x46) != 0 ? c : c2;
        } else {
            if (!(c >= 0 && c < 0x19F))
                c = c2;
            list[0] = c;
        }
        REC_COUNT(r)++;
    }
    k = 0;
    if (n > 0) {
        do {
            if (REC_COUNT(r) == 0 || list[0] != *l) {
                list[REC_COUNT(r)] = *l;
                if (++REC_COUNT(r) > 3)
                    break;
            }
            l++;
        } while (++k < n);
    }
    k = 0;
    if (REC_COUNT(r) > 0) {
        int *q = list, *e = r;

        do {
            func_00304DE0(e, *q, 1);
            q++;
            e += 7;
        } while (++k < REC_COUNT(r));
    }
}
#pragma pop

/* 0x00335300, 0x1C4 bytes, matching. Draws record `i`: frame, portrait, name and the two kind icons. */
void func_00335300(int c, int o, int k1, int k2, int i, int sel)
{
    int box[5], k, x;                    /* func_003DC180 fills 5 ints */
    int bx, y;

    func_003DC180(2, i, box);
    bx = box[0];
    y = i * 0x3C + 0x58;
    if (sel != 0)
        func_002C7A30(bx, y, 0, 0xC0, 0x38, 0x80, 1);
    else
        func_002C7310(bx, y, 0, 0xC0, 0x38, 0x80, 1);
    func_00382690(bx + 0xE, y + 5, 0, 0x28, 0x2E, 1, o);
    FONT_COLOUR(6);
    g_0056CCC0 = 16.0f;
    g_0056CCC4 = 16.0f;
    func_00146B40((const unsigned char *)(func_002F2890(o)), bx + 0x3C, y + 5, 0x7A, 0x10, 1, 0);
    g_0056CCC0 = 16.0f;
    g_0056CCC4 = 16.0f;
    FONT_COLOUR(5);
    for (k = 0, x = 0x44; k < 2; k++, x += 0x28) {
        int kind = k1;

        if (k == 1)
            kind = k2;
        func_003B5820(kind, bx + x, y + 0x1B, 0, 0x80, 1);
    }
}

/* 0x003354D0, 0x1F8 bytes, matching. Draws the records and the highlighted one's two texts and cost. */
void func_003354D0(void)
{
    int box[5];                          /* func_003DC180 fills 5 ints */
    int *r = SW2E_PGET(int *, PICK()->recs);
    int k;
    int *s = 0;
    int sel;
    int *p;
    int a;
    int b;

    func_003DC180(3, 0, box);
    k = 0;
    if (k < REC_COUNT(r)) {
        p = r;
        do {
            sel = 0;
            if (k == (int)g_0045D744) {
                s = p;
                sel = 1;
            }
            func_00335300(PS2_ADDR(func_0030D7D0()), p[0], p[1], p[2], k, sel);
            k++;
            p += 7;
        } while (k < REC_COUNT(r));
    }
    if (s != 0) {
        func_00334A90(g_007B4E60, s[1], s[3], s[5]);
        func_0037E920(PS2_ADDR(func_0030D7D0()), s[1], box[0], 0x68, 0x80, g_007B4E60, 1);
        func_00334A90(g_007B4E60, s[2], s[4], s[6]);
        func_0037E920(PS2_ADDR(func_0030D7D0()), s[2], box[0] + 0x9C, 0x68, 0x80, g_007B4E60, 1);
        a = func_00313DB0(s[1], func_00327D50());
        if (a < 0)
            a = 0;
        b = func_00313DB0(s[2], func_00327D50());
        if (b < 0)
            b = 0;
        func_00383050((unsigned char *)func_0030D7D0(), 0x141, 0x34, 0, 1, a + b);
        if (REC_COUNT(r) < 2)
            func_001A7DC0((const char *)(g_0043C560), 0x80, 1);
        else
            func_001A7DC0((const char *)(g_0043C578), 0x80, 1);
    }
}

/* 0x003356D0, 0xF8 bytes, matching. Step 0: fills the records with a fixed seed and opens the windows. */
void func_003356D0(void)
{
    PickCmd *c = PICK();
    u32 seed = g_7000015C;
    int *r = SW2E_PGET(int *, c->recs);
    int b1[5], b2[5];

    g_7000015C = func_003276A0() | 1;
    func_002FCF20();
    func_00335090(r);
    g_0045D744 = 0;
    c->step = 1;
    b1[1] = 0x58;
    b1[0] = 0;
    b1[2] = 0xC0;
    b1[3] = 0x38;
    b1[4] = 0x80;
    func_003DC090(2, b1);
    func_003DC0E0(2, 1, REC_COUNT(r));
    b2[0] = 0xC0;
    b2[1] = 0x68;
    b2[2] = 0x1CC;
    b2[3] = 0xD8;
    b2[4] = 0x80;
    func_003DC090(3, b2);
    func_003DC0E0(3, 2, 1);
    g_7000015C = seed | 1;
}

#define PK_READY() ((g_00500764 & 1) ? (g_00500765 & 1) == 1 : 0)

/* 0x003357D0, 0x23C bytes, matching. The list input: 1 chosen, 0 cancelled, 2 still choosing. */
int func_003357D0(void)
{
    int *r = SW2E_PGET(int *, PICK()->recs);
    int n;
    int pr, rp;

    if (func_003DC2D0(2) != 0 || func_003DC2D0(3) != 0)
        return 2;
    n = REC_COUNT(r);
    pr = (unsigned short)(PK_READY() ? g_0050074C : 0);
    rp = (unsigned short)(PK_READY() ? g_0050074E : 0);
    if (pr & 0x40) {
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 1;
    }
    if (pr & 0x10) {
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    if (n < 2)
        return 2;
    if (rp & 0x4000) {
        if ((int)g_0045D744 < n - 1) {
            g_0045D744++;
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (pr & 0x4000) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_0045D744 = 0;
        }
        return 2;
    }
    if (rp & 0x1000) {
        if ((int)g_0045D744 > 0) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_0045D744--;
        } else if (pr & 0x1000) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            g_0045D744 = (n - 1) & 0xFF;
        }
        return 2;
    }
    return 2;
}

/* 0x00335A10, 0x8C bytes, matching. Step 1. */
void func_00335A10(void)
{
    PickCmd *c = PICK();
    int *r = SW2E_PGET(int *, c->recs);
    int a = func_003357D0();

    if (a == 1) {
        func_00376100(func_003760C0(), func_003760E0(), -1);
        REC_CHOSEN(r) = g_0045D744;
        c->step = 2;
    } else if (a == 0) {
        c->step = 4;
    }
}

/* 0x00335AA0, 0x1FC bytes, matching. Step 2: the chosen officer gets the post, the others are released. */
void func_00335AA0(void)
{
    PickCmd *c;
    int *r;
    int *p2;
    int k1;
    int x2;
    int o1;
    int k2;
    int *p1;
    int x1;
    int buf[28];
    c = PICK();
    r = SW2E_PGET(int *, c->recs);
    if (REC_CHOSEN(r) < REC_COUNT(r)) {
        if (func_0030E1F0() == 0) {
            k1 = 0;
            if (REC_COUNT(r) > 0) {
                p1 = r;
                do {
                    x1 = p1[0];
                    if (officer_v(x1)) {
                        if (k1 == (u32)REC_CHOSEN(r)) {
                            func_002F4360(x1, 1);
                            func_002F4510(x1, 0);
                            func_002F4760(x1, 0x14);
                        } else {
                            func_002F4610(x1);
                        }
                    }
                    k1++;
                    p1 += 7;
                } while ((int)k1 < REC_COUNT(r));
            }
            o1 = r[REC_CHOSEN(r) * 7];
            if (func_0030CB50(0x46) != 0)
                func_0030E140(0x1C, o1, func_002F8F20(func_00327D50()), -1);
            else
                func_0030E140(0x1B, o1, func_002F8F20(func_00327D50()), -1);
            return;
        }
        if (func_0030E1F0() == 2) {
            func_0030E100();
            func_002FB320(func_00327D50(), buf);
            c->step = 3;
            return;
        }
    } else {
        k2 = 0;
        if (REC_COUNT(r) > 0) {
            p2 = r;
            do {
                x2 = p2[0];
                if (officer_v(x2))
                    func_002F4610(x2);
                k2++; p2 += 7;
            } while ((int)k2 < REC_COUNT(r));
        }
    }
    c->step = 4;
}

/* 0x00335CA0, 0xBC bytes, matching. Step 3: applies the chosen record's two effects, then ends. */
void func_00335CA0(void)
{
    PickCmd *c = PICK();
    int *r = SW2E_PGET(int *, c->recs);
    int e[0x1A4], *q;                  /* a command record (0x690 bytes) */

    if (c->count < 2) {
        q = r + r[0x1D] * 7;
        func_00315510(e, func_00327D50());
        e[1] = q[c->count + 1];
        e[2] = q[c->count + 3];
        e[3] = q[c->count + 5];
        func_0031BD90(e, c->count);
        c->count++;
    } else {
        func_003280C0(func_003280E0() - 1);
        func_0039F960();
        c->step = 4;
    }
}

/* 0x00335D60, 0x38 bytes, matching. Step 4: resets the block and leaves. */
void func_00335D60(void)
{
    int *s = (int *)func_002FC2C0();

    func_00335060((PickCmd *)PS2_PTR(s[0x1A7]));
    func_002FC560();
    s[0] = 0;
}

/* 0x00335DA0, 0x40 bytes, matching. Draw. */
void func_00335DA0(void)
{
    switch (PICK()->step) {
    case 1:
        func_003354D0();
        break;
    }
}

/* 0x00335DE0, 0xB0 bytes, matching. Update. */
int func_00335DE0(void)
{
    switch (PICK()->step) {
    case 0:
        func_003356D0();
        break;
    case 1:
        func_00335A10();
        break;
    case 2:
        func_00335AA0();
        break;
    case 3:
        func_00335CA0();
        break;
    case 4:
        func_00335D60();
        break;
    }
    return 5;
}
/* 0x00335E90, 0x4C bytes, matching. Clears the four target slots (0x007B5F00-0x007B5F2C); the command
 * state that follows at 0x007B5F30 is left alone. */
void func_00335E90(void)
{
    int k;

    g_007B5F00[0][0] = -1;
    g_007B5F00[0][1] = -1;
    g_007B5F00[0][2] = -1;
    for (k = 0; k < 9; k += 3) {
        ((int *)g_007B5F00)[k + 3] = -1;
        ((int *)g_007B5F00)[k + 4] = -1;
        ((int *)g_007B5F00)[k + 5] = -1;
    }
}

/* 0x00335EE0, 0xC bytes, matching. */
int *func_00335EE0(void)
{
    return g_007B5F30;
}

/* 0x00335EF0, 0x24 bytes, matching. */
void func_00335EF0(int *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    func_00335E90();
}

/* 0x00335F20, 0x98 bytes, matching. */
int func_00335F20(int k)
{
    int v = -1;

    switch (k) {
    case 0:
        v = 0;
        if (func_0030D560(1) != 0)
            v = 2;
        break;
    case 1:
        v = 4;
        break;
    case 2:
        v = 1;
        if (func_0030D560(v) != 0)
            v = 3;
        break;
    case 3:
        v = 5;
        break;
    }
    return v;
}
/* 0x00335FC0, 0x80 bytes, matching. */
void func_00335FC0(void)
{
    int n = func_002F7D90(0, func_002F8160, func_00327D50(), 0, 1, 0);
    int k, *l = (int *)func_002F7B10();

    for (k = 0; k < n; k++, l++)
        func_002F44C0(*l);
}

/* An officer number (0x19F = none). */
static inline int officer_ok(int k)
{
    return k >= 0 && k < 0x19F;
}

/* 0x00336040, 0x64 bytes, matching. */
void func_00336040(u32 *l)
{
    int k;

    for (k = 0; k < 9; k++) {
        if (officer_ok(l[k]))
            func_002F43C0(l[k], 0);
    }
}

/* 0x003360B0, 0x17C bytes, matching. Force `f`'s best officer: the first 0x2B first, then by 0x002F3770 and
 * 0x002F34E0, ties at random. */
u32 func_003360B0(int f)
{
    int best;
    int o;
    int k;
    int t;
    int a;
    int top;
    int va;
    int n;
    u32 *l;
    int vb;
    int b;

    l = (u32 *)func_002F7B10();
    best = 0x19F;
    n = func_002F7D90(0, func_002F8160, f, 0, 1, 0);
    top = 0;
    a = 0;
    b = 0;
    for (k = 0; k < n; k++, l++) {
        o = *l;
        va = func_002F3770(o);
        vb = func_002F34E0(o);
        t = o < 0x2B;

        if (!officer_v(best) || top < t) {
            best = o;
            top = t;
            a = va;
            b = vb;
        } else if (t == top) {
            if (a < va) {
                best = o;
                a = va;
                b = vb;
            } else if (va == a) {
                if (b < vb) {
                    best = o;
                    b = vb;
                } else if (vb == b && func_0030CB50(0x32) != 0) {
                    best = o;
                }
            }
        }
    }
    return best;
}

/* 0x00336230, 0x164 bytes, matching. The same among other officers of `f`, skipping `skip`. */
u32 func_00336230(int f, u32 skip)
{
    u32 best;
    u32 o;
    int k;
    int a;
    int va;
    int n;
    u32 *l;
    int vb;
    int b;

    l = (u32 *)func_002F7B10();
    best = 0x19F;
    n = func_002F7D90(0, func_002F8340, f, 0, 0, 0);
    if (n == 0)
        return best;
    a = 0;
    b = 0;
    for (k = 0; k < n; k++, l++) {
        o = *l;
        if (o == skip)
            continue;
        va = func_002F3770(o);
        vb = func_002F34E0(o);
        if (!officer_v(best) || a < va) {
            best = o;
            a = va;
            b = vb;
        } else if (va == a) {
            if (b < vb) {
                best = o;
                b = vb;
            } else if (vb == b && func_0030CB50(0x32) != 0) {
                best = o;
            }
        }
    }
    return best;
}

/* 0x003363A0, 0xAC bytes, matching. The better of two officers (`b` when `a` is none, `a` when `b` is none). */
u32 func_003363A0(int a, int b)
{
    int vb;

    if (!officer_ok(a))
        return b;
    if (officer_ok(b)) {
        vb = func_002F3770(b);
        if (func_002F3770(a) < vb)
            return b;
        return a;
    }
    return a;
}
/* A force number in range. */
static inline int force_ok(int f)
{
    return f >= 0 && f < func_0030AB90();
}

/* 0x00336450, 0x108 bytes, matching. The best officer among `f`'s allies (not `x`, not the player, at peace
 * with neither). */
u32 func_00336450(int f, int x)
{
    int me = func_00327D50();
    int l[0x1C];
    int n = func_002FB040(f, l);
    u32 best = 0x19F;
    int k;

    for (k = 0; k < n; k++) {
        if (x != l[k] && me != l[k]) {
            if ((!force_ok(x) || func_002FAFA0(x, l[k]) == 0)
                && func_002FAFA0(me, l[k]) == 0)
                best = func_003363A0(best, func_003360B0(l[k]));
        }
    }
    return best;
}

/* 0x00336560, 0x160 bytes, matching. The same with officer `o`'s province rule, skipping `o`. */
u32 func_00336560(int f, int x, int o)
{
    int me = func_00327D50();
    int l[0x1C];
    int n;
    u32 best;
    int k;
    int p = 0x19;

    if (officer_ok(o))
        p = func_002F4080(o);
    n = func_002FB040(f, l);
    best = 0x19F;
    for (k = 0; k < n; k++) {
        if (x != l[k] && me != l[k]) {
            if ((!force_ok(x) || func_002FAFA0(x, l[k]) == 0)
                && func_002FAFA0(me, l[k]) == 0
                && (func_002F8CB0(p) == 0 || p == l[k]))
                best = func_003363A0(best, func_00336230(l[k], o));
        }
    }
    return best;
}

/* 0x003366C0, 0x2BC bytes. The best of `n` officers from `l` not in `used` (9), with filters;
 * `want` wins at once. Ties by a key (none, player's, first 0x2B, 0x002F34E0, 0x002F4DD0). */
u32 func_003366C0(int f, int must, int free, u32 *l, int n, u32 *used, u32 want)
{
    u32 me = 0x19F, best = 0x19F;
    int a = 0, k, i;

    if (func_002FB2A0(f) != 0)
        me = func_00327870();
    for (k = 0; k < n; k++, l++) {
        u32 o = *l;
        int v;

        if (must == 1 && func_002F3E30(o) != 1)
            continue;
        if (free != 0 && func_002F3E70(o) != 0)
            continue;
        for (i = 0; i < 9; i++) {
            if (o == used[i])
                break;
        }
        if (i <= 8)
            continue;
        if (free == 0 && want < 0x19F && o == want)
            return o;
        v = func_002F3770(o);
        if (best < 0x19F && v <= a) {
            if (v == a) {
                u64 kb = (best == 0x19F ? 0xFFFFFFFF80000000ULL : 0)
                    | (best == me ? 0x40000000 : 0) | ((int)best < 0x2B ? 0x20000000 : 0)
                    | (u64)(long long)(func_002F34E0(best) << 8) | func_002F4DD0(best);
                u64 ko = (o == 0x19F ? 0xFFFFFFFF80000000ULL : 0)
                    | (o == me ? 0x40000000 : 0) | ((int)o < 0x2B ? 0x20000000 : 0)
                    | (u64)(long long)(func_002F34E0(o) << 8) | func_002F4DD0(o);

                if (kb < ko || (ko == kb && func_0030CB50(0x32) != 0))
                    best = o;
            }
        } else {
            a = v;
            best = o;
        }
    }
    return best;
}

/* 0x00336980, 0x158 bytes, matching. Sorts officers (up to the first none), best first (free ones +10000). */
void func_00336980(u32 *l, int n)
{
    int k, i, v, w;

    for (k = 0; k < n; k++) {
        int o = l[k];

        if (!officer_ok(o))
            return;
        v = func_002F3770(o) + (func_002F3E70(o) != 0 ? 10000 : 0);
        for (i = k + 1; i < n; i++) {
            int q = l[i];

            if (!officer_ok(q))
                break;
            w = func_002F3770(q) + (func_002F3E70(q) != 0 ? 10000 : 0);
            if (v < w) {
                l[k] = q;
                l[i] = o;
                v = w;
                o = q;
            }
        }
    }
}

/* ---- Battle line-ups: 9 officer slots (0-2 and 3-5 two groups, 6 and 7 extra ones), filled from
 * a province's officers and the force's free ones (0x00323CD0 lists them). ---- */

/* 0x00336AE0, 0x4F0 bytes. The defenders of province `p` (force `f`); the lord of `me` is moved
 * out of the first slot. */
#pragma push
#pragma opt_unroll_loops on
void func_00336AE0(int f, int p, int me, u32 *s)
{
    int lord = func_002F9260(me);
    int o;
    int n1;
    int n2;
    int k;
    int cnt;
    u32 *src;
    int *l;

    func_002F7B10();
    for (k = 0; k < 9; k++)
        s[k] = 0x19F;
    n1 = func_002F7D90(0, func_002F80C0, p, 0, 1, 0);
    src = (u32 *)func_002F7B10();
    for (k = 0; k < n1; k++)
        s[k] = *src++;
    n2 = func_002F7D90(0, func_002F8110, p, 0, 0, 0);
    src = (u32 *)func_002F7B10();
    for (k = 0; k < n2; k++)
        s[3 + k] = *src++;
    if (n1 < 3 || n2 < 3) {
        l = (int *)(func_002F7B10());
        cnt = func_00323CD0(1, f, p, l);
        for (k = n1; k < 3; k++) {
            o = func_003366C0(f, 2, 0, (u32 *)l, cnt, s, lord);
            if (officer_ok(o))
                s[n1++] = o;
        }
        for (k = n2; k < 3; k++) {
            o = func_003366C0(f, 1, 0, (u32 *)l, cnt, s, lord);
            if (officer_ok(o))
                s[3 + n2++] = o;
        }
        o = func_003366C0(f, 2, 1, (u32 *)l, cnt, s, lord);
        if (officer_ok(o))
            s[6] = o;
        o = func_003366C0(f, 1, 1, (u32 *)l, cnt, s, lord);
        if (officer_ok(o))
            s[7] = o;
    }
    if (n1 >= 2)
        func_00336980(s, n1);
    if (n2 >= 2)
        func_00336980(s + 3, n2);
    if (!officer_ok(s[0])) {
        s[0] = s[3];
        s[3] = 0x19F;
    }
    if (officer_ok(lord) && lord == s[0]) {
        for (k = 1; k < 6; k++) {
            if (officer_ok(s[k])) {
                s[0] = s[k];
                s[k] = lord;
                return;
            }
        }
    }
}
#pragma pop

/* 0x00336FD0, 0x254 bytes, matching. The attackers of force `f` toward province `p`. */
#pragma push
#pragma opt_unroll_loops on
void func_00336FD0(int f, int p, int me, u32 *s)
{
    int lord = func_002F9260(me);
    int o;
    int cnt;
    int n1;
    int n2;
    int *l = (int *)func_002F7B10();

    for (n1 = 0; n1 < 9; n1++)
        s[n1] = 0x19F;
    cnt = func_00323CD0(0, f, p, l);
    for (n1 = 0; n1 < 3; n1++) {
        o = func_003366C0(f, 2, 0, (u32 *)l, cnt, s, lord);
        if (!officer_ok(o))
            break;
        s[n1] = o;
    }
    for (n2 = 0; n2 < 3; n2++) {
        o = func_003366C0(f, 1, 0, (u32 *)l, cnt, s, lord);
        if (!officer_ok(o))
            break;
        s[3 + n2] = o;
    }
    o = func_003366C0(f, 2, 1, (u32 *)l, cnt, s, 0x19F);
    if (officer_ok(o))
        s[6] = o;
    o = func_003366C0(f, 1, 1, (u32 *)l, cnt, s, 0x19F);
    if (officer_ok(o))
        s[7] = o;
    if (n1 >= 2)
        func_00336980(s, n1);
    if (n2 >= 2)
        func_00336980(s + 3, n2);
    if (officer_ok(lord) && lord == s[0] && n1 >= 2) {
        s[0] = s[1];
        s[1] = lord;
    }
}
#pragma pop

/* Whether `p` is a province index (the original's inlined test, kept in a register). */
static inline int province_ok(int p)
{
    int ok = p >= 0;

    if (ok)
        ok = p < func_0030AB90();
    return ok;
}

/* 0x00337230, 0x36C bytes, matching. Sets up the player's battle: an attack (`att` != 0, from `from` into
 * `p`) or the defence of `p`, with the player's line-up `mine` (9 slots). */
void func_00337230(int att, int from, int p, u32 *mine, int extra)
{
    u32 sub;
    int me = func_00327D50();
    int kind;
    int def;
    u32 s[9];
    u32 o;
    int f;
    int ally;

#ifdef SW2E_PC
    sub = 0x19F;                        /* (the original leaves it unset when slot 0 is taken) */
#endif
    if (att == 0) {
        from = p;
        def = 1;
        kind = 0;
    } else {
        def = 0;
        kind = 4;
    }
    func_0030D010(0, mine, 9);
    func_00336040(mine);
    func_00323840(p);
    func_0030D120(p, kind);
    f = func_0030AFF0(from);
    if (att == 0 && func_003238D0(from) != 0) {
        func_00329090(func_00329220(), func_002F5CC0(mine[0]), from);
        func_00362590(func_00327C40());
        return;
    }
    ally = func_002FA5A0(me);
    if (province_ok(ally) && f != ally) {
        if (!officer_v(func_0030D0C0(0))) {
            sub = func_003360B0(ally);
            if (officer_v(sub))
                func_0030D0A0(0, sub);
        }
        if (!officer_v(func_0030D100(0))) {
            o = func_00336230(ally, sub);
            if (officer_v(o))
                func_0030D0E0(0, o);
        }
    }
    if (def)
        func_00336AE0(f, from, me, s);
    else
        func_00336FD0(f, p, me, s);
    func_0030D010(1, s, 9);
    sub = func_00336450(f, ally);
    if (officer_v(sub)) {
        sub = func_003363A0(sub, func_0030D0C0(1));
        func_0030D0A0(1, sub);
    }
    o = func_00336560(f, ally, sub);
    if (officer_v(o))
        func_0030D0E0(1, func_003363A0(o, func_0030D100(1)));
    func_00362550(func_00335F20(att));
    func_003622F0(0, 0);
    if (extra != 0)
        func_003622F0(1, 1);
    func_0030D2B0();
    func_00362590(func_00327C40());
    func_00362990(0, func_002F8E50(me));
    func_00362990(1, func_002F8E50(f));
    func_00363E20();
    func_00364BF0();
}

/* Side `side` of force `f` against `g`: adds the picked officer and its second. */
static inline void add_pick(int side, int f, int g)
{
    u32 o;

    o = func_00336450(f, g);
    if (officer_v(o)) {
        o = func_003363A0(o, func_0030D0C0(side));
        func_0030D0A0(side, o);
    }
    o = func_00336560(f, g, o);
    if (officer_v(o))
        func_0030D0E0(side, func_003363A0(o, func_0030D100(side)));
}

/* 0x003375A0, 0x300 bytes, matching. Sets up a battle between province `a` attacking `b` (mode 2: the
 * player sides with the defender?). */
void func_003375A0(int mode, int a, int b, u32 *mine)
{
    u32 s[9];
    int fa;
    u32 fb;
    u32 sa;
    int sb;
    u32 *my;
    u32 kind;
    u32 to;
    int def;
    to = b;
    my = mine;
    if (mode == 2) {
        sb = 1;
        sa = 0;
        def = 1;
        kind = 1;
    } else {
        sa = 1;
        sb = 0;
        def = 0;
        kind = 5;
    }
    fa = func_0030AFF0(a);
    fb = func_0030AFF0(to);
    func_00323840(to);
    func_00336FD0(fa, to, fb, s);
    func_0030D010(sa, s, 9);
    if (!def) {
        add_pick(sa, fa, fb);
    }
    func_00336AE0(fb, to, fa, s);
    func_0030D010(sb, s, 9);
    if (def) {
        add_pick(sb, fb, fa);
        if (func_002FAFA0(func_00327D50(), fb) != 0)
            func_00327EA0(-3);
    }
    func_00336040(my);
    func_0030D0A0(0, my[0]);
    func_0030D120(to, kind);
    func_00362550(func_00335F20(mode));
    func_003622F0(0, 6);
    func_0030D2B0();
    func_00362590(func_00327C40());
    func_00362990(sa, func_002F8E50(fa));
    func_00362990(sb, func_002F8E50(fb));
    func_00363E20();
    func_00364BF0();
}

/* ---- The battle command (command state +0x6A0 = {step, a, b}; slots 0x007B5F00). ---- */

#define BCMD() PS2_LOADP(int *, (((u8 *)func_002FC2C0()) + 0x6A0))
#define BCMD_SET(v) PS2_STOREP(int *, (((u8 *)func_002FC2C0()) + 0x6A0), v)

int func_00374250(void);
int func_00337D50(int a);
void func_00335EF0(int *p);

/* 0x003378A0, 0x40 bytes, matching. Step 0: opens the province choice. */
void func_003378A0(void)
{
    int *c = BCMD();

    func_00373970(0, 3, func_00327C00());
    c[0] = 1;
}

/* 0x003378E0, 0xC0 bytes, matching. Step 1: the target province. */
void func_003378E0(void)
{
    u8 *st = (u8 *)(func_002FC2C0());
    int *c = PS2_LOADP(int *, (st + 0x6A0));
    int a;

    func_00327D50();
    a = func_00374250();
    if (a == 1) {
        func_00376100(5, func_00337D50(*(int *)(st + 8)), 0x159);
        g_007B5F00[0][0] = func_00374E00();
        func_00369BB0(*(int *)(st + 8), g_007B5F00[0][0]);
        c[0] = 2;
        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_003A99E0(g_007B5F00[0][0]);
    } else if (a == 0) {
        c[0] = 4;
    }
}

/* 0x003379A0, 0x70 bytes, matching. Step 2: the line-up. */
void func_003379A0(void)
{
    int *c = BCMD();
    int a = func_0036B120();

    if (a == 1) {
        func_0036B170(&g_007B5F00[1][0]);
        c[1] = func_0036B1E0();
        c[2] = func_0036B1F0();
        c[0] = 3;
    } else if (a == 0) {
        c[0] = 4;
    }
}

/* 0x00337A10, 0x58 bytes, matching. The officer whose text record is `k`. */
int func_00337A10(int k)
{
    int o;

    for (o = 0; o < 0x19F; o++) {
        if (k == func_002F27D0(o))
            return o;
    }
    return 0x19F;
}

/* 0x00337A70, 0x38 bytes, matching. Step 4: resets and leaves. */
void func_00337A70(void)
{
    int *s = (int *)func_002FC2C0();

    func_00335EF0((int *)PS2_PTR(s[0x1A8]));
    func_002FC660();
    s[0] = 0;
}

void func_00388710(void);
void func_003890B0(int a);
extern int g_00448050[];

/* Officer id `o` in range (0 to 0x19E). */
static inline int officer_in(int o)
{
    return o >= 0 && o < 0x19F;
}

/* 0x00337AB0, 0x274 bytes, matching. Step 3: sets up the chosen battle (kind = command state +8: 0 defence,
 * 1 attack, 2/3 battles between others) and pays its cost. */
void func_00337AB0(void)
{
    u8 *st;
    int o;
    int t;
    int *c;
    int to;
    int from;
    int k;
    u32 kind;
    int s[9];

    st = (u8 *)(func_002FC2C0());
    t = g_007B5F00[0][0];
    c = PS2_LOADP(int *, (0x6A0 + st));
    to = 0x19;
    from = 0x19;
    kind = *(u32 *)(st + 8);

    for (k = 0; k < 9; k++) {
        s[k] = -1;
        if ((&g_007B5F00[1][0])[k] != -1)
            s[k] = (&g_007B5F00[1][0])[k];
    }
    switch (kind) {
    case 0:
        to = t;
        from = 0x19;
        func_00329880(1);
        break;
    case 1:
        to = t;
        from = func_00323BD0(t);
        func_00329880(1);
        break;
    case 2:
    case 3:
        o = func_00323C60(t);
        if (province_ok(o)) {
            from = t;
            to = func_00323BD0(t);
        } else {
            from = func_00323BD0(t);
            to = t;
        }
        break;
    }

    if (kind < 2) {
        func_00335FC0();
        func_00337230(kind, from, to, (u32 *)s, c[2]);
    } else if (kind - 2 < 2) {
        func_003375A0(kind, from, to, (u32 *)s);
    }
    func_002F9130(func_00327D50(), c[1] / 10);
    from = func_002F9260(func_00327D50());
    if (officer_v(from)) {
        for (t = 0; t < 8; t++) {
            o = func_003620E0(1, t);
            if (officer_in(o) && o == from)
                func_00362840(1, t, 1);
        }
    }
    func_003638D0();
    c[0] = 4;
    func_00337A70();
}

/* 0x00337D30, 0x1C bytes, matching. */
void func_00337D30(void)
{
    func_00388710();
}

/* 0x00337D50, 0x5C bytes, matching. The text of battle kind `k`. */
int func_00337D50(int k)
{
    int v = -1;

    switch (k) {
    case 0:
        v = 0xC;
        break;
    case 1:
        v = 0xD;
        break;
    case 2:
        v = 0xE;
        break;
    case 3:
        v = 0xF;
        break;
    case 4:
        v = 10;
        break;
    case 5:
        v = 0xB;
        break;
    }
    return v;
}

/* 0x00337DB0, 0x50 bytes, matching. */
static int func_00337DB0(int k)
{
    int v = -1;

    switch (k) {
    case 0:
        v = 0x15C;
        break;
    case 1:
        v = 0x15C;
        break;
    case 2:
        v = 0x15C;
        break;
    case 3:
        v = 0x15C;
        break;
    case 4:
    case 5:
        return v;
    }
    return v;
}

/* 0x00337E00, 0xC4 bytes, matching. The battle kind menu. */
int func_00337E00(void)
{
    int *s = (int *)func_002FC2C0(), k;

    func_003A9010(0);
    func_003A9110();
    func_003890B0(1);
    k = func_00389050();
    func_003890B0(0);
    if (k == 1) {
        k = func_00389090();
        s[2] = k;
        s[0] = g_00448050[k];
        func_00376100(5, func_00337D50(s[2]), func_00337DB0(s[2]));
        if (s[2] == 4)
            func_0031DBE0();
    }
    return 5;
}

/* 0x00337ED0, 0x5C bytes, matching. Draw. */
void func_00337ED0(void)
{
    switch (BCMD()[0]) {
    case 1:
        func_00373B60();
        break;
    case 2:
        func_0036A560();
        break;
    }
}
/* 0x00337F30, 0xB8 bytes, matching. Update. */
int func_00337F30(void)
{
    int r = 5;

    switch (BCMD()[0]) {
    case 0:
        func_003378A0();
        break;
    case 1:
        func_003378E0();
        break;
    case 2:
        func_003379A0();
        break;
    case 3:
        func_00337AB0();
        r = 0;
        break;
    case 4:
        func_00337A70();
        break;
    }
    return r;
}
/* 0x00337FF0, 0x40 bytes, matching. Step 0 of the other battle command. */
void func_00337FF0(void)
{
    int *c = BCMD();

    func_00373970(1, 3, func_00327C00());
    c[0] = 1;
}

/* ---- Item cards (0x0037E230-0x0037E944) ---- */

#define TXT_RGBA(i) (*(u8 *)PS2_PTR(0x0056CCC8 + (i)))   /* the text colour bytes */
#define TXT_SPACING (*(u8 *)g_0056CCCC)         /* the text line spacing */

/* 0x0037E230, 0x248 bytes. Draws frame `k` of bank `c` as a 9-part box at (x, y, z) of size
 * w x h (corners from table 0x00417330, parts 0x00417380, texture places 0x004173D0 /
 * 0x00417420; the right column and bottom row moved to w - 8 / h - 8, the edges stretched to
 * w - 0x18 / h - 0x18), colour `col` x 3 and alpha `alpha`, layer `layer`. */
void func_0037E230(int c, int x, int y, int z, int w, int h, int layer, int k, int col, int alpha)
{
    int pos[9][2], size[9][2], uv[9][2], uv2[9][2], i;
    u8 rgba[4];
    int *t;

    rgba[0] = rgba[1] = rgba[2] = 0;
    rgba[3] = 0;
    rgba[0] = col;
    rgba[3] = alpha;
    rgba[1] = col;
    rgba[2] = col;
    t = (int *)g_00417330;
    for (i = 0; i < 9; i++) {
        pos[i][0] = t[i * 2];
        pos[i][1] = t[i * 2 + 1];
    }
    pos[2][0] = pos[5][0] = pos[8][0] = w - 8;
    pos[6][1] = pos[7][1] = pos[8][1] = h - 8;
    t = (int *)g_00417380;
    for (i = 0; i < 9; i++) {
        size[i][0] = t[i * 2];
        size[i][1] = t[i * 2 + 1];
    }
    size[1][0] = size[4][0] = size[7][0] = w - 0x18;
    size[3][1] = size[4][1] = size[5][1] = h - 0x18;
    t = (int *)g_004173D0;
    for (i = 0; i < 9; i++) {
        uv[i][0] = t[i * 2];
        uv[i][1] = t[i * 2 + 1];
    }
    t = (int *)g_00417420;
    for (i = 0; i < 9; i++) {
        uv2[i][0] = t[i * 2];
        uv2[i][1] = t[i * 2 + 1];
    }
    for (i = 0; i < 9; i++)
        func_001ABB00((u8 *)PS2_PTR(c), 9, k + 10, x + pos[i][0], y + pos[i][1], z, size[i][0],
                      size[i][1], uv[i][0], uv[i][1], uv2[i][0], uv2[i][1], (const u32 *)rgba, layer, 0);
}

/* 0x0037E480, 0x494 bytes, matching. Draws item `k`'s card at (x, y) with alpha `a` and text `t`: the
 * box (0x0037E230 with the item's frame 0x00313B30), its picture (0x00313B90 + 0x2C), the
 * stars (0x003B58A0), its kind label (0x2A for kind 0xC, else kind + 0x1E; further left for
 * horses 0x5A-0x62 and 0x65), the text, its count for the player (0x00313DB0), the horse badges
 * (0x003B5CC0, 0x003B5DF0), the card's edge unless `noedge`, and the new / owned marks (0x14C
 * when `isnew`, 0x50 when `mark` and the item is not owned yet, 0x00328190). */
extern int g_0056CCA4_t[];
extern int g_0056CCA8_t[];
extern int g_0056CCAC_t[];
extern int g_0056CCB0_t[];
extern u8 g_0056CCC8_t[];
extern u8 g_0056CCC9_t[];
extern u8 g_0056CCCA_t[];
extern u8 g_0056CCCB_t[];
extern u8 g_0056CCCC_t[];
extern float g_0056CCC0_t[];
extern float g_0056CCC4_t[];
static inline int is_horse(int k)
{
    int ok = k >= 0x5A;

    if (ok)
        ok = k < 0x63;
    if (!ok)
        ok = k == 0x65;
    return ok;
}

typedef enum { FLAG_OFF, FLAG_ON } Flag;

/* The same test twice: with enum flags for the first use, with int flags for the second. */
static inline int is_horse_command(int k)
{
    Flag horse = FLAG_ON;
    Flag in = FLAG_OFF;

    if (k >= 0x5A && k < 0x63)
        in = FLAG_ON;
    if (!in && k != 0x65)
        horse = FLAG_OFF;
    return horse;
}

void func_0037E480(int c, int k, int x, int y, int a, char *t, int isnew, int mark, int noedge)
{
    int kind = func_00313CB0(k), badge = func_0037E1B0(k), pic = func_00313B90(k);
    int label;
    char num[16];
    u8 buf[256];

    func_0037E230(c, x, y, 0, 0x98, 0xD8, 1, func_00313B30(k), 0x80, a);
    func_001ABE40((u8 *)PS2_PTR(c), pic + 0x2C, x + 0xC, y + 0xC, 0, 0x80, 0x40, a, 1, 0);
    func_003B58A0(x + 0x10, y + 0x54, 0, a, 1);
    label = kind == 0xC ? 0x2A : kind + 0x1E;
    func_001ABEA0((u8 *)PS2_PTR(c), label, is_horse_command(k) ? x + 0xB : x + 0x1C, y + 0x4E, 0, 0x60, 0x18, 0, badge * 0x18, 0x60, 0x18, a, 1, 0);
    func_00147520(15.0f, (const unsigned char *)t, buf, 0x80, 0, 0);
    g_0056CCCC_t[0] = 0x10;
    g_0056CCA4_t[0] = 6;
    g_0056CCA8_t[0] = 6;
    g_0056CCAC_t[0] = 6;
    g_0056CCB0_t[0] = 6;
    g_0056CCC8_t[0] = a;
    g_0056CCC9_t[0] = a;
    g_0056CCCA_t[0] = a;
    g_0056CCCB_t[0] = a;
    g_0056CCC0_t[0] = 15.0f;
    g_0056CCC4_t[0] = 15.0f;
    func_00146270(buf, x + 0xC, y + 0x68, 1, 0);
    g_0056CCC0_t[0] = 16.0f;
    g_0056CCC4_t[0] = 16.0f;
    g_0056CCC8_t[0] = 0x80;
    g_0056CCC9_t[0] = 0x80;
    g_0056CCCA_t[0] = 0x80;
    g_0056CCCB_t[0] = 0x80;
    g_0056CCA4_t[0] = 5;
    g_0056CCA8_t[0] = 5;
    g_0056CCAC_t[0] = 5;
    g_0056CCB0_t[0] = 5;
    g_0056CCCC_t[0] = 0x14;
    if (func_00313DB0(k, func_00327D50()) != -1) {
        func_001204B0(num, (const char *)g_00459540, func_00313DB0(k, func_00327D50()));
        func_002CD780(func_00313DB0(k, func_00327D50()), 0, x + 0x8A, y + 0x3E, 0, 0xC, 0xC, a, 1);
    }
    if (is_horse(k)) {
        func_003B5CC0(func_00313F20(k), x + 0xE, y + 0x3C, 0, a, 1);
        if (k != 0x65)
            func_003B5DF0(badge, x + 0x66, y + 0x51, 0, a, 1);
    }
    if (noedge == 0)
        func_0037DF90(x, y, 0x98, 0xD8);
    if (k != 99 && k != 0x65) {
        if (isnew != 0)
            func_001ABE40((u8 *)PS2_PTR(c), 0x14C, x + 0x60, y - 0xC, 0, 0x40, 0x28, a, 1, 0);
        else if (mark != 0 && func_00328190(k) == 0)
            func_001ABE40((u8 *)PS2_PTR(c), 0x50, x + 0x60, y - 0xC, 0, 0x40, 0x28, a, 1, 0);
    }
}

/* 0x0037E920, 0x24 bytes, matching. Item `k`'s card with the owned mark (0x0037E480). */
void func_0037E920(int c, int k, int x, int y, int a, char *t, int noedge)
{
    func_0037E480(c, k, x, y, a, t, 0, 1, noedge);
}
