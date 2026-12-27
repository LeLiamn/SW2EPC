/*
 * draw_lists.c - the 3D draw lists (parts of 0x001C8780-0x001CC9BC): the frame's drawing by
 * scene kind (0x0045D374), the object pools' release, and the DMA/VIF packet pieces written to
 * the packet pointer kept in the scratchpad (0x70000158). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00229A40   /* the original callers here see it this way */
unsigned int *func_00229A40(unsigned int *, unsigned int);
#endif
#define SW2E_FILE_DRAW_LISTS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
#pragma always_inline on
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"
int func_001C7060(int k, int unit, int n, int kind, int how, int slot);
int func_001C73A0(float *pos, unsigned int chance, float near2, float far2);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern int g_0045D374, g_0045D378;       /* (small data) the scene kind, its argument */
extern int g_0045D344, g_0045D34C, g_0045D354, g_0045D35C, g_0045D364, g_0045D370;
extern int g_0072D0F0[16];               /* the lists switched on (see below) */
extern u8 g_00408500[], g_00408510[], g_00408520[], g_00408530[], g_00408540[], g_00408550[];

#define SP_INT(a) (*(int *)PS2_PTR(a))
#define SP_PKT PS2_GETP(u32 *, 0x70000158)      /* (scratchpad) the packet pointer */
#define SP_PKT_SET(v) PS2_SETP(0x70000158, v)
#define SP_LIST SP_INT(0x70000D60)       /* (scratchpad) the list being drawn */
#define SP_COUNT SP_INT(0x70000D64)

/* One GS quadword (packet writes go through put_qword, which the original inlines). */
typedef struct {
    u64 lo, hi;
} Qword;

static inline Qword *put_qword(Qword *q, u64 lo, u64 hi)
{
    u64 *d = (u64 *)q;

    d[0] = lo;
    d[1] = hi;
    return (Qword *)(d + 2);
}

/* Packet writes (each returns the address after): two words, four, a GS register, a matrix, a
 * quadword, the end. */
static inline u32 *put2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    return p + 2;
}

static inline u32 *put4(u32 *p, u32 a, u32 b, u32 c, u32 d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

static inline u32 *put_reg(u32 *p, u64 value, u64 reg)
{
    ((u64 *)p)[0] = value;
    ((u64 *)p)[1] = reg;
    return p + 4;
}

static inline u32 *put_matrix(u32 *p, const void *m)
{
    u32 *next = p + 16;

    m4_copy(p, m);
    return next;
}

static inline u32 *put_vec(u32 *p, const void *v)
{
    u32 *next = p + 4;

    v4_copy(p, v);
    return next;
}

static inline u32 *put_end(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x14000000;
    return p + 4;
}

void func_002EAB50(void);
void func_0020F690(void);
void func_0021A4A0(void);
void func_00229140(void);
void func_001C9070(void);
void func_001C9E20(int a);
void func_001C9FA0(int a);
void func_001CA150(int a);
void func_001CA2F0(int a);
void func_001CA410(int a);
void func_001CA620(void);
u32 *func_001CCC00(u32 *p);
u32 *func_001CC580(u32 *p, u8 *a, u8 *b, u8 *c);

/* 0x001C8780, 0x2C bytes, matching. */
int func_001C8780(int a, int b, int c, u32 d)
{
    int r;

    if (b != 0)
        r = func_001C7060(a, b, 0, c, d, 1);
    return r;                   /* undefined when b == 0, as in the original */
}

/* 0x001C87B0, 0x54 bytes, matching. */
int func_001C87B0(int a, int b, int c, u32 d)
{
    int r;

    if (b != 0)
        r = func_001C7060(a, b, 0, c, d, 0);
    else
        r = 0;
    if ((d & 1) == 0)
        r = 0;
    return r;
}

/* 0x001C8810, 0x5C bytes, matching. */
int func_001C8810(int a, int b, int c, u32 d)
{
    int r;

    if (b != 0)
        r = func_001C7060(a, 0, b, c, d, 0);
    else
        r = 0;
    if ((d & 1) == 0)
        r = 0;
    return r;
}

/* 0x001C8B30, 0xA8 bytes, matching. The frame's drawing set-up by scene kind. */
void func_001C8B30(void)
{
    if (g_0045D374 == 0)
        func_001C6960();
    else if (g_0045D374 == 1)
        func_001C6AC0();
    else if (g_0045D374 == 2)
        func_001C6C80();
    else if (g_0045D374 == 3)
        func_001C6E40();
    else if (g_0045D374 == 4)
        func_001C6FA0();
    func_002AF1B0();
    SP_LIST = 0;
}

/* 0x001C8E80, 0x48 bytes, matching. */
void func_001C8E80(u8 *p)
{
    while (*(u32 *)(p + 0x40) < 2)
        func_001C10A0(p);
}

/* 0x001C9260, 0x68 bytes, matching. */
void func_001C9260(void)
{
    int k = g_0045D374;

    if (k != 4 && ((k != 1) & (k != 3))) {
        func_002EAB50();
        func_00208FF0();
        func_0020F690();
        func_0021A4A0();
        func_00229140();
    }
}

/* 0x001C92D0, 0xBC bytes, matching. Draws the frame by scene kind. */
void func_001C92D0(int a)
{
    int k = g_0045D374;

    g_0045D378 = a;
    func_001C9070();
    if (k == 0)
        func_001C9E20(a);
    else if (k == 1)
        func_001C9FA0(a);
    else if (k == 2)
        func_001CA150(a);
    else if (k == 3)
        func_001CA2F0(a);
    else if (k == 4)
        func_001CA410(a);
    SP_LIST = 0;
}

void func_001C9A40(void);
void func_001C9A90(void);

/* 0x001C9870, 0x54 bytes, matching. Draws list 4 alone. */
void func_001C9870(int a)
{
    if (g_0072D0F0[4] != 0) {
        g_0045D378 = a;
        func_001C9070();
        func_001C9A40();
        SP_LIST = 4;
        func_001CA620();
        func_001C9A90();
    }
    SP_LIST = 0;
}

/* 0x001C99B0, 0x84 bytes, matching. Writes the end-of-list packet. */
u32 *func_001C99B0(u32 *p)
{
    Qword *q;

    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000002;
    q = (Qword *)p + 1;
    q = put_qword(q, 0x1000000000008001ULL, 0xE);
    q = put_qword(q, (u64)(u32)func_00100FE0() | 0x3A000000, 0x4E);
    return (u32 *)q;
}

/* 0x001C9A40, 0x48 bytes, matching. Writes the start-of-list packets. */
void func_001C9A40(void)
{
    SP_PKT_SET(func_001CC580(func_001CCC00(SP_PKT), g_00408530, g_00408510, g_00408550));
}

/* 0x001C9A90, 0x28 bytes, matching. */
void func_001C9A90(void)
{
    SP_PKT_SET(func_001C99B0(SP_PKT));
}

/* 0x001CB3D0, 0x14 bytes, matching. Gives back an entry of the first pool (0x110 bytes). */
void func_001CB3D0(u8 *p)
{
    *(int *)(p + 0xF8) = 0;
    g_0045D370++;
}

/* 0x001CB4A0, 0x14 bytes, matching. Of the second (0x120 bytes). */
void func_001CB4A0(u8 *p)
{
    *(int *)(p + 0xFC) = 0;
    g_0045D344++;
}

/* 0x001CB570, 0x14 bytes, matching. */
void func_001CB570(u8 *p)
{
    p[0x104] = 0;
    g_0045D364++;
}

/* 0x001CB640, 0x14 bytes, matching. */
void func_001CB640(u8 *p)
{
    *(int *)(p + 0x18) = 0;
    g_0045D35C++;
}

/* 0x001CB720, 0x14 bytes, matching. */
void func_001CB720(u8 *p)
{
    *(int *)(p + 0x1C) = 0;
    g_0045D354++;
}

/* 0x001CB7F0, 0x14 bytes, matching. */
void func_001CB7F0(u8 *p)
{
    *(int *)(p + 0x20) = 0;
    g_0045D34C++;
}

/* 0x001CB970, 0x64 bytes, matching. */
void func_001CB970(u8 *t, int a, int b, int c)
{
    u8 *img = func_00106F10(t);

    func_001068F0(img + *(u16 *)(img + 0xC), a, 1, 0, 0, 0, b, c);
}

/* 0x001CC7C0, 0x50 bytes, matching. A packet calling VU1 block `q` (numbered). */
u32 *func_001CC7C0(u32 *p, u8 *q)
{
    u32 a = SP_COUNT * 0x12 | 0x8000;

    *(u32 *)(q + 0xC) = a | 0x6C120000;
    p[0] = 0x30000013;
    p[1] = (u32)PS2_ADDR(q);
    p[2] = 0;
    p[3] = 0;
    SP_COUNT++;
    return p + 4;
}

/* 0x001CC810, 0x70 bytes, matching. Closes a VU1 batch: its block count, strength `f` and fog `c`,
 * then a kick (MSCNT). */
u32 *func_001CC810(float f, u32 *p, u32 c)
{
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x6C010018;
    p[4] = SP_COUNT;
    p[5] = *(u32 *)&f;
    p[6] = 0;
    p[7] = c;
    SP_COUNT = 0;
    {
        u32 *q = p + 8;

        q[0] = 0x10000000;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0x17000000;
        return q + 4;
    }
}

/* 0x001CC970, 0x2C bytes, matching. */
u32 *func_001CC970(u32 *p, u8 *q)
{
    *(u32 *)(q + 0xC) = 0x6C128004;
    p[0] = 0x30000013;
    p[1] = (u32)PS2_ADDR(q);
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

/* 0x001CC9A0, 0x20 bytes, matching. */
u32 *func_001CC9A0(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* ---- The draw lists proper (parts of 0x001C8340-0x001CB960). Each list L (0x350 bytes from
 * 0x0072D130) has four object chains: +0xF4 (next at +0xF4), +0x22C (next at +0x11C), +0x33C
 * (next at +0x10C) and +0x344 (the objects added this frame, links +0x118/+0x11C); the frame's
 * passes draw the lists that are switched on (g_0072D0F0[L]). Objects keep two copies of their
 * matrices (+0x60 + buffer * 0x50, buffer = scratchpad 0x70000150). ---- */

extern u8 g_0072D130[];
extern int g_0072D0F0[16];               /* the lists switched on */
extern u8 *g_0072C870[];                 /* the loaded model files */
extern u8 g_00669D60[];
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;                   /* (small data) the camera */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D340_a;                   /* (small data) the camera kept aside */
#define g_0045D340 ((u8 *)PS2_PTR(g_0045D340_a))
#define g_0045D340_SET(v) (g_0045D340_a = PS2_ADDR(v))
#else
extern u8 *g_0045D340;
#define g_0045D340_a (*(ps2ptr *)&g_0045D340)
#define g_0045D340_SET(v) (g_0045D340 = (v))
#endif
extern float g_0045D330;                 /* (small data) a fade */
extern int g_0045D37C;
extern int g_0045D328;                   /* (small data) the next trail slot */
extern u8 *g_006D3370[5];
extern u8 g_006D3390[0x240];             /* a camera copy */
extern u8 g_006D35D0[];
extern int g_0045D348, g_0045D350, g_0045D358, g_0045D360, g_0045D368, g_0045D36C;
/* (small data) the fades of the six kinds of objects: a value and two times each. */
extern u32 g_0045CD40, g_0045CD4C, g_0045CD58, g_0045CD64, g_0045CD70, g_0045CD7C;
extern float g_0045CD44, g_0045CD50, g_0045CD5C, g_0045CD68, g_0045CD74, g_0045CD80;
extern float g_0045CD48, g_0045CD54, g_0045CD60, g_0045CD6C, g_0045CD78, g_0045CD84;
extern u8 g_00728250[], g_00724C50[], g_00722A50[], g_0070DA50[], g_006D4DE0[], g_006D35E0[];
extern u8 g_0072CEB0[2][0x120];

#define SP_BUF SP_INT(0x70000150)
#define LIST(l) (g_0072D130 + (l) * 0x350)
#define HEAD(l, o) PS2_LOADP(u8 *, (LIST(l) + (o)))
#define NEXT(p, o) PS2_LOADP(u8 *, ((p) + (o)))
#define NEXT_SET(p, o, v) PS2_STOREP(u8 *, ((p) + (o)), v)
#define FL34(p) (*(u32 *)((p) + 0x34))
#define FL38(p) (*(u32 *)((p) + 0x38))
#define GAME_FLAGS (*(u32 *)(g_00669D60 + 0x200))


/* Draws with a copy of the camera (field of view 15 degrees). */
#define TEMP_CAMERA_BEGIN() do {                                        \
    g_0045D340_SET(g_0045D2C0);                                            \
    func_00118AC0((unsigned int *)(g_006D3390), g_0045D2C0, 0x240);                       \
    g_0045D2C0_SET(g_006D3390);                                         \
    *(u32 *)(g_0045D2C0 + 0x224) = 0x3E860A92;                          \
    *(u32 *)(g_0045D2C0 + 0x220) = 0;                                   \
    func_0017AC50(g_006D3390);                                          \
} while (0)
#define TEMP_CAMERA_END() do {                                          \
    g_0045D2C0_SET(g_0045D340);                                            \
    func_0017AC50(g_0045D2C0);                                          \
} while (0)

void func_0017AC50(u8 *cam);
u8 *func_001CB3F0(void);
void func_001C6010(u8 *o);
int func_001C72F0(int k, int a, int b, int c);
u8 *func_001C7FC0(int k, int a, int b, u32 f);
int func_001C8BE0(int k, int x);
u32 *func_001CC9C0(u32 *p);
void func_001C9CB0(void);
void func_001C9D50(void);
u32 *func_001CCD20(u32 *p, int a, u32 b);
u32 *func_001CCA90(u32 *p, u8 *m);
u32 *func_001CCAC0(u32 *p);
u32 *func_001CCAE0(u32 *p);
u32 *func_001CCCD0(u32 *p);
u32 *func_001CC880(u32 *p, u8 *a, u8 *b, u8 *c);
u32 *func_00229340(u32 *p, int a, int b);
#ifdef SW2E_PC
u32 *func_00229A40(u32 *p);
#endif
u32 *func_001CA720(u32 *p, u8 *o, int a);
void func_002AF470(int a, u8 *b, u8 *c, u8 *d);
void func_001C9AC0(void);
void func_001C9BB0(void);

/* Copies an object's current matrices to the other buffer. */
static inline void KEEP_MATRICES(u8 *o)
{
    u8 *from = o + SP_BUF * 0x50 + 0x60;

    m4_copy(o + (SP_BUF ^ 1) * 0x50 + 0x60, from);
}

/* Adds object `o` to list `l`'s chain of new objects. */
#define LINK_NEW(l, o) do {                                             \
    NEXT_SET(PS2_LOADP(u8 *, (l) + 0x344), 0x11C, (o));                 \
    NEXT_SET(o, 0x118, PS2_LOADP(u8 *, (l) + 0x344));                   \
    PS2_STOREP(u8 *, (l) + 0x344, (o));                                 \
    NEXT_SET(o, 0x11C, 0);                                              \
} while (0)

u8 *func_001CB320(void);
u8 *func_001CB4C0(void);
extern u8 g_0074B868[][0x70];            /* the actors' effect slots (+0x50 the 8 objects) */


/* 0x001C7560, 0xBC bytes, matching. Starts object `o` with model file `k`: its fields cleared (scale +0x2C
 * 1, +0x38 / +0x40 1), and with `ident` its two matrices (+0x60, +0xB0) unit. */
static void func_001C7560(int k, u8 *o, u32 ident)
{
    *(u32 *)(o + 0x28) = 0;
    *(u32 *)(o + 0x20) = *(u32 *)((u8 *)g_0072C870 + k * 4);   /* (its address as stored) */
    *(int *)(o + 0x24) = k;
    *(u32 *)(o + 0x3C) = 0;
    *(float *)(o + 0x2C) = 1.0f;
    *(u32 *)(o + 0x40) = 1;
    *(u32 *)(o + 0x48) = 0;
    *(u32 *)(o + 0x4C) = 0;
    *(u32 *)(o + 0x38) = 1;
    ((u32 *)o)[0] = 0;
    ((u32 *)o)[1] = 0;
    ((u32 *)o)[2] = 0;
    ((u32 *)o)[3] = 0;
    ((u32 *)o)[4] = 0;
    ((u32 *)o)[5] = 0;
    ((u32 *)o)[6] = 0;
    ((u32 *)o)[7] = 0;
    if (ident != 0) {
        m4_unit(o + 0x60);
        m4_unit(o + 0xB0);
    }
}

/* 0x001C7060, 0x290 bytes, matching. A new list object (list 0x348, 0x001CB4C0) with model file `k` for unit
 * `u` or node `n`; `kind` and flags `how`. With `slot` it also takes one of the unit's 8 places
 * (0x0074B868, rows of 0x70), unless one already holds a live object of the same model and kind.
 * Answers the object or 0. */
int func_001C7060(int k, int unit, int n, int kind, int how, int slot)
{
    u8 *u = (u8 *)PS2_PTR(unit);
    u8 *l = LIST(SP_LIST);
    u8 *o = 0;
    int ok = 1;

    if ((u32)kind < 0x2E && g_0072C870[k] != 0) {
        if (slot != 0 && u != 0)
            ok = func_00240420(u[0x14E]);
        if (u != 0) {
            if (*(u32 *)(u + 0x11C) == 0)
                ok = 0;
        } else if (n == 0) {
            ok = 0;
        }
        if (ok != 0) {
            if (u != 0 && slot != 0) {
                ps2ptr *p = (ps2ptr *)g_0074B868[u[0x14E]];
                u32 i;

                for (i = 0; i < 8; i++) {
                    u8 *a = (u8 *)PS2_PTR(p[i + 0x14]);

                    if (a != 0 && *(int *)(a + 0xF8) == kind && *(int *)(a + 0x24) == k
                        && (FL38(a) & 0xC) == 0) {
                        int ends = (FL34(a) & 0x400) || (FL34(a) & 0x800);

                        if (!ends)
                            ok = 0;
                    }
                }
            }
            o = 0;
            if (ok == 0)
                goto done;
            o = func_001CB4C0();
            if (o != 0) {
                PS2_STOREP(u8 *, o + 0xF0, u);
                *(int *)(o + 0xF4) = n;
                *(u32 *)(o + 0xF8) = kind;
                *(int *)(o + 0xFC) = slot;
                FL34(o) = how;
                func_001C7560(k, o, how & 0x10);
                if (how & 0x4000) {
                    *(u32 *)(o + 0x3C) = -1;
                    FL34(o) &= ~0x4000;
                }
                func_001C66C0(o);
                KEEP_MATRICES(o);
                NEXT_SET(NEXT(l, 0x348), 0x10C, o);
                NEXT_SET(o, 0x108, NEXT(l, 0x348));
                PS2_STOREP(u8 *, l + 0x348, o);
                *(u32 *)(o + 0x10C) = 0;
                if (slot != 0)
                    func_00240450(u[0x14E], o);
            }
        }
    }
done:
    return PS2_ADDR(o);
}

/* 0x001C7DB0, 0x17C bytes, matching. A new object of model file `k` placed by matrix `m` (lowered 100 with
 * flag 0x20000), flags `f`: linked at the head of the current list's chain (+0x340, links +0xF0 /
 * +0xF4). The object when `f` has bit 0, else 0. */
u8 *func_001C7DB0(int k, float *m, u32 f)
{
    u8 *l = LIST(SP_LIST), *o = 0;

    if (m != 0 && g_0072C870[k] != 0 && (o = func_001CB320()) != 0) {
        if ((f & 0x20000) != 0)
            m[0xD] = m[0xD] + -100.0f;
        m4_copy(o + 0x60, m);
        m4_copy(o + 0xB0, m);
        *(u32 *)(o + 0x34) = f;
        *(u32 *)(o + 0x100) = 0xFF;
        *(u32 *)(o + 0x104) = 0;
        *(u32 *)(o + 0x108) = 5;
        func_001C7560(k, o, f & 0x10);
        if ((f & 0x4000) != 0) {
            *(int *)(o + 0x3C) = -1;
            *(u32 *)(o + 0x34) &= ~0x4000u;
        }
        NEXT_SET(PS2_LOADP(u8 *, l + 0x340), 0xF4, o);
        NEXT_SET(o, 0xF0, PS2_LOADP(u8 *, l + 0x340));
        PS2_STOREP(u8 *, l + 0x340, o);
        NEXT_SET(o, 0xF4, 0);
    }
    if ((f & 1) == 0 && o != 0)
        o = 0;
    return o;
}

/* 0x001C7F30, 0x90 bytes, matching. The same placed at `pos` (with rotation `rot` when given). */
u8 *func_001C7F30(int k, float *pos, float *rot, u32 f)
{
    u8 *o = 0;
    float m[16];

    if (pos != 0) {
        if (rot == 0)
            m4_move(m, PS2_PTR(0x70000000), pos);
        else
            m4_rot_pos(m, rot, pos);
        o = func_001C7DB0(k, m, f);
    }
    return o;
}

/* 0x001C8340, 0x170 bytes, matching. A new object drawing model `m` of file `k` (part `a`). */
u8 *func_001C8340(int k, u8 *m, int a, u32 f)
{
    u8 *l = LIST(SP_LIST), *o = 0;

    if (m != 0 && g_0072C870[k] != 0) {
        o = func_001CB3F0();
        if (o != 0) {
            PS2_STOREP(u8 *, (o + 0xF0), m);
            *(int *)(o + 0xF4) = a;
            *(int *)(o + 0xF8) = 0;
            *(int *)(o + 0x110) = 0x40;
            *(int *)(o + 0x114) = 0x40;
            FL34(o) = f;
            func_001C7560(k, o, f & 0x10);
            if ((f & 0x4000) != 0) {
                *(int *)(o + 0x3C) = -1;
                FL34(o) &= ~0x4000;
            }
            func_001C6010(o);
            KEEP_MATRICES(o);
            LINK_NEW(l, o);
        }
    }
    return o;
}

/* 0x001C84B0, 0x170 bytes, matching. The same with the other part field. */
u8 *func_001C84B0(int k, u8 *m, int a, u32 f)
{
    u8 *l = LIST(SP_LIST), *o = 0;

    if (m != 0 && g_0072C870[k] != 0) {
        o = func_001CB3F0();
        if (o != 0) {
            PS2_STOREP(u8 *, (o + 0xF0), m);
            *(int *)(o + 0xF4) = 0;
            *(int *)(o + 0xF8) = a;
            *(int *)(o + 0x110) = 0x40;
            *(int *)(o + 0x114) = 0x40;
            FL34(o) = f;
            func_001C7560(k, o, f & 0x10);
            if ((f & 0x4000) != 0) {
                *(int *)(o + 0x3C) = -1;
                FL34(o) &= ~0x4000;
            }
            func_001C6010(o);
            KEEP_MATRICES(o);
            LINK_NEW(l, o);
        }
    }
    return o;
}

/* 0x001C8620, 0x158 bytes, matching. Sets up the caller's object `o` (or, already set up, drops it). */
void func_001C8620(u8 *o, int k, u8 *m, int a, u32 f)
{
    u8 *l = LIST(SP_LIST);

    if (*(int *)(o + 0xFC) == 0) {
        f |= 0x8000000;
        if (m != 0 && g_0072C870[k] != 0 && o != 0) {
            *(int *)(o + 0xFC) = 1;
            PS2_STOREP(u8 *, (o + 0xF0), m);
            *(int *)(o + 0xF4) = a;
            *(int *)(o + 0xF8) = 0;
            *(int *)(o + 0x110) = 0x40;
            *(int *)(o + 0x114) = 0x40;
            FL34(o) = f;
            func_001C7560(k, o, f & 0x10);
            if ((f & 0x4000) != 0) {
                *(int *)(o + 0x3C) = -1;
                FL34(o) &= ~0x4000;
            }
            func_001C6010(o);
            KEEP_MATRICES(o);
            LINK_NEW(l, o);
        }
    } else {
        FL38(o) |= 8;
    }
}

#ifndef SW2E_PC
extern u8 g_00574DE0[][0x630];           /* the units */
#endif

/* 0x001C8130, 0x210 bytes, matching. A unit's effect object (some kinds use one of five trail slots). */
void func_001C8130(int k, int a, int b, u32 f, int u)
{
#ifdef SW2E_PC
    int trail = 0, c = b, x = a;
#else
    int trail, c = b, x = a;             /* (left unset for the other kinds, as in the original) */
#endif
    u8 *o, *p;

    switch (k) {
    case 4:
    case 0x55:
    case 0x56:
        x = 0;
        trail = 1;
        break;
    case 1:
    case 2:
    case 0x4D:
    case 0x4E:
    case 0x53:
    case 0x54:
    case 0x50:
    case 0x52:
    case 0xF0:
    case 5:
        x = 0;
        trail = 0;
        break;
    case 3:
        c = 4;
        trail = 1;
        break;
    }
    {
        int ok = func_001C72F0(k, x, c, u);

        if (ok)
            ok = func_001C8BE0(0, a);
        if (ok == 0)
            return;
    }
#ifdef SW2E_PC
    if (func_0016C040((u8 *)PS2_PTR(0x574DE0) + u * 0x630) != 0)
#else
    if (func_0016C040(g_00574DE0[u]) != 0)
#endif
        f |= 0x200;
    o = func_001C7FC0(k, a, b, f | 1);
    if (o == 0)
        return;
    *(int *)(o + 0x104) = u;
    FL34(o) &= ~1;
    if (trail != 0) {
        *(int *)(o + 0x108) = g_0045D328;
        p = g_006D3370[g_0045D328];
        if (p != 0)
            FL34(p) |= 0x800;
        p = (u8 *)&g_006D3370[g_0045D328];
        g_0045D328 = (u32)(g_0045D328 + 1) % 5;
        PS2_STOREP(u8 *, p, o);
    }
}

/* 0x001C8870, 0xD8 bytes, matching. Drops every object of list `l`. */
void func_001C8870(int l)
{
    int keep = SP_LIST;
    u8 *o;

    SP_LIST = l;
    for (o = HEAD(l, 0xF4); o != 0; o = NEXT(o, 0xF4))
        FL38(o) |= 8;
    for (o = HEAD(l, 0x22C); o != 0; o = NEXT(o, 0x11C))
        FL38(o) |= 8;
    for (o = HEAD(l, 0x33C); o != 0; o = NEXT(o, 0x10C))
        FL38(o) |= 8;
    func_001C1230();
    func_001C1230();
    func_001C1230();
    SP_LIST = keep;
}

/* 0x001C8950, 0xA4 bytes, matching. Hides every object of list `l`. */
void func_001C8950(int l)
{
    u8 *o, *b;
    int s = SP_LIST;

    SP_LIST = l;
    b = LIST(l);
    for (o = PS2_LOADP(u8 *, b + 0xF4); o != 0; o = NEXT(o, 0xF4))
        FL34(o) |= 0x800;
    for (o = PS2_LOADP(u8 *, b + 0x22C); o != 0; o = NEXT(o, 0x11C))
        FL34(o) |= 0x800;
    for (o = PS2_LOADP(u8 *, b + 0x33C); o != 0; o = NEXT(o, 0x10C))
        FL34(o) |= 0x800;
    SP_LIST = s;
}

/* 0x001C8A00, 0x130 bytes, matching. Draws the frame by scene kind, then steps the fade. */
void func_001C8A00(void)
{
    int kind = g_0045D374, h;
    int flag[2];                 /* (flag[0] is cleared too but never used) */

    flag[1] = 0;
    flag[0] = 0;
#ifdef SW2E_PC
    h = func_00102360(0x16E68, (void *)PS2_PTR(0x1C9060), &flag[1]);
#else
    h = func_00102360(0x16E68, (void *)func_001C9060, &flag[1]);
#endif
    if (kind == 0)
        func_001C0610();
    else if (kind == 1)
        func_001C06E0();
    else if (kind == 2)
        func_001C07A0();
    else if (kind == 3)
        func_001C08B0();
    else if (kind == 4)
        func_001C0940();
    func_00102340((void *)PS2_PTR(h));
    if (g_0045D330 >= 1.0f)
        g_0045D37C = 0;
    else
        g_0045D330 += 0.04f;
    if (flag[1] != 0) {
        g_0045D330 = 0.0f;
        g_0045D37C = 1;
    }
    SP_LIST = 0;
}

/* 0x001C8BE0, 0x108 bytes, matching. */
int func_001C8BE0(int k, int x)
{
    if (k >= 6)
        return 1;
    if (k == 0)
        return func_001C73A0((float *)PS2_PTR(x), g_0045CD40, g_0045CD44, g_0045CD48);
    if (k == 5)
        return func_001C73A0((float *)PS2_PTR(x), g_0045CD7C, g_0045CD80, g_0045CD84);
    if (k == 1)
        return func_001C73A0((float *)PS2_PTR(x), g_0045CD4C, g_0045CD50, g_0045CD54);
    if (k == 4)
        return func_001C73A0((float *)PS2_PTR(x), g_0045CD70, g_0045CD74, g_0045CD78);
    if (k == 2)
        return func_001C73A0((float *)PS2_PTR(x), g_0045CD58, g_0045CD5C, g_0045CD60);
    {
        int r = 1;

        if (k == 3)
            r = func_001C73A0((float *)PS2_PTR(x), g_0045CD64, g_0045CD68, g_0045CD6C);
        return r;
    }
}

/* 0x001C8ED0, 0x188 bytes, matching. Drops the objects belonging to side `s`. */
void func_001C8ED0(u8 s)
{
    u8 *o, *u, *b;

    b = LIST(1);
    for (o = PS2_LOADP(u8 *, b + 0xF4); o != 0; o = NEXT(o, 0xF4)) {
        if (*(u32 *)(o + 0x104) == s)
            FL38(o) |= 0x10;
    }
    for (o = HEAD(0, 0x33C); o != 0; o = NEXT(o, 0x10C)) {
        u = PS2_LOADP(u8 *, (o + 0xF0));
        if (u != 0 && u[0x14E] == s) {
            switch (*(int *)(o + 0x24)) {
            case 0x1D:
            case 0x20:
            case 0x3B:
            case 0x3C:
            case 0x3D:
            case 0x3E:
            case 0x3F:
            case 0x40:
            case 0x41:
            case 0x42:
                if (u[0x14E] >= 2)
                    FL38(o) |= 0x10;
                break;
            default:
                FL38(o) |= 0x10;
                break;
            }
        }
    }
    b = LIST(3);
    for (o = PS2_LOADP(u8 *, b + 0x33C); o != 0; o = NEXT(o, 0x10C)) {
        u = PS2_LOADP(u8 *, (o + 0xF0));
        if (u != 0 && u[0x14E] == s)
            FL38(o) |= 0x10;
    }
}

#define BATTLE_PAUSED() ((GAME_FLAGS & 0x20000) != 0 || (GAME_FLAGS & 0x40000) != 0)

/* 0x001C9390, 0x140 bytes, matching. Draws lists 6, 14 and 10. */
void func_001C9390(void)
{
    int paused = BATTLE_PAUSED();
    u32 hide = GAME_FLAGS & 0x100000;

    if (!paused && hide == 0) {
        if (g_0072D0F0[6] != 0 || g_0072D0F0[14] != 0)
            SP_PKT_SET(func_001CCC00(SP_PKT));
        if (g_0072D0F0[6] != 0) {
            SP_PKT_SET(func_001CC9C0(SP_PKT));
            SP_LIST = 6;
            func_001C9CB0();
        }
        if (g_0072D0F0[14] != 0)
            func_001C9D50();
        if (g_0072D0F0[6] != 0 || g_0072D0F0[14] != 0)
            func_001C9A90();
    }
    if (!paused && g_0072D0F0[10] != 0) {
        func_001C9A40();
        SP_LIST = 10;
        func_001CA620();
        func_001C9A90();
    }
    SP_LIST = 0;
}

/* 0x001C94D0, 0xE4 bytes, matching. Draws list 7 with its own camera. */
void func_001C94D0(int a)
{
    int paused = BATTLE_PAUSED();
    u32 hide = GAME_FLAGS & 0x100000;

    if (!paused && hide == 0 && g_0072D0F0[7] != 0) {
        g_0045D378 = a;
        SP_LIST = 7;
        TEMP_CAMERA_BEGIN();
        func_001C9070();
        func_001C9A40();
        func_001CA620();
        func_001C9A90();
        TEMP_CAMERA_END();
    }
    SP_LIST = 0;
}

/* 0x001C98D0, 0xD8 bytes, matching. Packets for object `o`'s meshes (matrix, then each mesh). */
u32 *func_001C98D0(u32 *p, u8 *o)
{
    u8 *m;

    if ((FL38(o) & 0xC) == 0) {
        for (m = PS2_LOADP(u8 *, (o + 0x18)); m != 0; m = NEXT(m, 0x264)) {
            int b = SP_BUF;

            p[0] = 0x30000005;
            p[1] = (u32)PS2_ADDR((o + b * 0x50 + 0x50));
            p[2] = 0;
            p[3] = 0;
            p = func_001CCD20(p + 4, *(int *)(m + 0x27C), *(u32 *)(m + 0x270));
            p = func_001CCD20(p, *(int *)(m + 0x27C), *(u32 *)(m + 0x270));
            p = func_001CCA90(p, m + SP_BUF * 0x130);
            p = func_001CCAC0(p);
        }
    }
    return p;
}

/* The original passes the object's word +0x24 on as a second argument 0x00229A40 never reads. */
#ifdef SW2E_PC
#define CALL_00229A40(p, o) func_00229A40(p)
#else
#define CALL_00229A40(p, o) func_00229A40(p, *(u32 *)((o) + 0x24))
#endif

/* 0x001C9AC0, 0xE4 bytes, matching. Draws list 3 (the shadowed objects?). */
void func_001C9AC0(void)
{
    u32 *p;
    u8 *l;
    u8 *o;

    p = SP_PKT;
    l = LIST(3);
    SP_LIST = 3;
    p = func_00229340(p, 2, 0x6F);
    for (o = PS2_LOADP(u8 *, l + 0x22C); o != 0; o = NEXT(o, 0x11C)) {
        p = (u32 *)PS2_PTR(func_00229800(p));
        p = func_001CCCD0(p);
        p = func_001CA720(p, o, 0);
        p = CALL_00229A40(p, o);
    }
    for (o = PS2_LOADP(u8 *, l + 0x33C); o != 0; o = NEXT(o, 0x10C)) {
        p = (u32 *)PS2_PTR(func_00229800(p));
        p = func_001CCCD0(p);
        p = func_001CA720(p, o, 0);
        p = CALL_00229A40(p, o);
    }
    SP_PKT_SET(func_001CCCD0(p));
}

/* 0x001C9BB0, 0xF8 bytes, matching. Draws list 13. */
void func_001C9BB0(void)
{
    u32 *p;
    u8 *o, *m;
    u8 *l = LIST(13);

    p = SP_PKT;
    SP_LIST = 0xD;
    if (PS2_LOADP(u8 *, l + 0x22C) != 0) {
        p = func_001CC880(p, g_00408530, g_00408510, g_00408550);
        for (o = PS2_LOADP(u8 *, l + 0x22C); o != 0; o = NEXT(o, 0x11C)) {
            if ((FL34(o) & 0x20000000) == 0 && (m = PS2_LOADP(u8 *, (o + 0x18))) != 0) {
                p = func_001CCD20(p, *(int *)(m + 0x27C), *(u32 *)(m + 0x270));
                p = func_002A81C0(*(float *)(o + 0x2C), p, m + SP_BUF * 0x130, *(int *)(m + 0x2A4));
            }
        }
        p = (u32 *)PS2_PTR(func_0024FA80(PS2_ADDR(p)));
    }
    SP_PKT_SET(p);
}

/* 0x001C9CB0, 0x9C bytes, matching. */
void func_001C9CB0(void)
{
    u32 *p = SP_PKT;
    u8 *l = LIST(SP_LIST);
    u8 *o;

    for (o = PS2_LOADP(u8 *, l + 0xF4); o != 0; o = NEXT(o, 0xF4))
        p = func_001C98D0(p, o);
    for (o = PS2_LOADP(u8 *, l + 0x22C); o != 0; o = NEXT(o, 0x11C))
        p = func_001C98D0(p, o);
    SP_PKT_SET(p);
}

/* 0x001C9D50, 0xC4 bytes, matching. Draws list 14. */
void func_001C9D50(void)
{
    u32 *p, *q;
    u8 *o, *m;
    u8 *l = LIST(14);

    p = SP_PKT;
    SP_LIST = 0xE;
    if (PS2_LOADP(u8 *, l + 0x22C) != 0) {
        p = func_001CCAE0(p);
        for (o = PS2_LOADP(u8 *, l + 0x22C); o != 0; o = NEXT(o, 0x11C)) {
            m = PS2_LOADP(u8 *, (o + 0x18));
            if (m != 0) {
                q = func_001CCD20(p, *(int *)(m + 0x27C), *(u32 *)(m + 0x270));
                p = func_002A83C0(*(float *)(o + 0x2C), q, m + SP_BUF * 0x130, *(int *)(m + 0x2A4));
            }
        }
    }
    SP_PKT_SET(p);
}

#define DRAW_LIST(l) do {                                               \
    if (g_0072D0F0[l] != 0) {                                           \
        SP_LIST = (l);                                                  \
        func_001CA620();                                                \
    }                                                                   \
} while (0)

/* List 5 with its own camera. */
#define DRAW_LIST5() do {                                               \
    if (g_0072D0F0[5] != 0) {                                           \
        SP_LIST = 5;                                                    \
        TEMP_CAMERA_BEGIN();                                            \
        func_001C9070();                                                \
        func_001C9A40();                                                \
        func_001CA620();                                                \
        TEMP_CAMERA_END();                                              \
    }                                                                   \
} while (0)

#define DRAW_LIST3(a) do {                                              \
    if (g_0072D0F0[3] != 0)                                             \
        func_001C9AC0();                                                \
    func_002AF470((a), g_00408550, g_00408530, g_006D35D0);             \
} while (0)

/* 0x001C9E20, 0x174 bytes, matching. A frame's passes (first order). */
void func_001C9E20(int a)
{
    func_001C9A40();
    DRAW_LIST(2);
    DRAW_LIST(0);
    DRAW_LIST(1);
    DRAW_LIST5();
    func_0024FA00();
    func_002AF340(a, (float *)(g_006D35D0));
    DRAW_LIST3(a);
    if (g_0072D0F0[13] != 0)
        func_001C9BB0();
    func_001C9260();
    func_001C9A90();
}

/* 0x001C9FA0, 0x1A4 bytes, matching. */
void func_001C9FA0(int a)
{
    func_001C9A40();
    DRAW_LIST(2);
    DRAW_LIST(0);
    DRAW_LIST(1);
    if (g_0072D0F0[9] != 0) {
        SP_LIST = 9;
        func_001CA620();
    }
    func_002AF340(a, (float *)(g_006D35D0));
    func_0024FA00();
    func_002AF340(a, (float *)(g_006D35D0));
    DRAW_LIST5();
    DRAW_LIST3(a);
    if (g_0072D0F0[13] != 0)
        func_001C9BB0();
    func_001C9260();
    func_001C9A90();
}

/* 0x001CA150, 0x194 bytes, matching. */
void func_001CA150(int a)
{
    func_001C9A40();
    DRAW_LIST(2);
    DRAW_LIST(0);
    DRAW_LIST(1);
    DRAW_LIST(9);
    func_0024FA00();
    func_002AF340(a, (float *)(g_006D35D0));
    DRAW_LIST5();
    DRAW_LIST3(a);
    if (g_0072D0F0[13] != 0)
        func_001C9BB0();
    func_001C9260();
    func_001C9A90();
}

/* 0x001CA2F0, 0x118 bytes, matching. */
void func_001CA2F0(int a)
{
    func_001C9A40();
    DRAW_LIST(9);
    DRAW_LIST(2);
    DRAW_LIST(0);
    DRAW_LIST(1);
    func_0024FA00();
    func_002AF340(a, (float *)(g_006D35D0));
    DRAW_LIST3(a);
    if (g_0072D0F0[13] != 0)
        func_001C9BB0();
    func_001C9260();
    func_001C9A90();
}

/* 0x001CA410, 0x108 bytes, matching. */
void func_001CA410(int a)
{
    func_001C9A40();
    DRAW_LIST(2);
    DRAW_LIST(11);
    func_002AF340(a, (float *)(g_006D35D0));
    SP_LIST = 0xC;
    TEMP_CAMERA_BEGIN();
    func_001C9070();
    func_001C9A40();
    func_001CA620();
    TEMP_CAMERA_END();
    func_002AF470(a, g_00408550, g_00408530, g_006D35D0);
    func_001C9A90();
}

/* 0x001CA620, 0xF4 bytes, matching. Draws the current list's objects. */
void func_001CA620(void)
{
    u32 *p = SP_PKT;
    u8 *l = LIST(SP_LIST), *o;

    for (o = NEXT(l, 0xF4); o != 0; o = NEXT(o, 0xF4)) {
        if ((FL34(o) & 0x20000000) == 0)
            p = func_001CA720(p, o, 0);
    }
    for (o = NEXT(l, 0x22C); o != 0; o = NEXT(o, 0x11C)) {
        if ((FL34(o) & 0x20000000) == 0)
            p = func_001CA720(p, o, *(int *)(o + 0xF4));
    }
    for (o = NEXT(l, 0x33C); o != 0; o = NEXT(o, 0x10C))
        p = func_001CA720(p, o, 0);
    SP_PKT_SET(p);
}

/* 0x001CAF50, 0x98 bytes, matching. Draws object `o` alone with its own camera. */
void func_001CAF50(u8 *o)
{
    TEMP_CAMERA_BEGIN();
    func_001C9070();
    func_001C9A40();
    SP_PKT_SET(func_001CA720(SP_PKT, o, *(int *)(o + 0xF4)));
    func_001C9A90();
    TEMP_CAMERA_END();
}

/* A matrix packet header (UNPACK of 4 qwords). */
#define MATRIX_HEADER(p) do {                                           \
    *(u32 *)((p) + 0x50) = 0; *(u32 *)((p) + 0x54) = 0;                 \
    *(u32 *)((p) + 0x58) = 0x11000000; *(u32 *)((p) + 0x5C) = 0x6C040013; \
    *(u32 *)((p) + 0xA0) = 0; *(u32 *)((p) + 0xA4) = 0;                 \
    *(u32 *)((p) + 0xA8) = 0x11000000; *(u32 *)((p) + 0xAC) = 0x6C040013; \
} while (0)

/* A mesh's two packet buffers (GIF tag and identity scales). */
#define MESH_BUFFERS(p, o, b_, j_) do {                                 \
    for (j_ = 0, b_ = (p); j_ < 2; j_++, b_ += 0x130) {                 \
        *(u32 *)(b_ + (o) + 0) = 0; *(u32 *)(b_ + (o) + 4) = 0;         \
        *(u32 *)(b_ + (o) + 8) = 0x11000000;                            \
        *(u64 *)(b_ + (o) + 0x60) = 0x303E400000008004ULL;              \
        *(u64 *)(b_ + (o) + 0x68) = 0x412;                              \
        *(float *)(b_ + (o) + 0x9C) = 1.0f; *(float *)(b_ + (o) + 0x78) = 1.0f; *(u32 *)(b_ + (o) + 0x7C) = 0; \
        *(float *)(b_ + (o) + 0xCC) = 1.0f; *(float *)(b_ + (o) + 0xA8) = 1.0f; *(u32 *)(b_ + (o) + 0xAC) = 0; \
        *(float *)(b_ + (o) + 0xFC) = 1.0f; *(float *)(b_ + (o) + 0xD8) = 1.0f; *(u32 *)(b_ + (o) + 0xDC) = 0; \
        *(float *)(b_ + (o) + 0x12C) = 1.0f; *(float *)(b_ + (o) + 0x108) = 1.0f; *(u32 *)(b_ + (o) + 0x10C) = 0; \
    }                                                                   \
} while (0)

void func_001CB810(u8 *p, int k);

/* 0x001CAFF0, 0x328 bytes, matching. Clears the object pools. */
#pragma push
#pragma opt_strength_reduction off
void func_001CAFF0(void)
{
    u8 *p4;
    u32 k1;
    u8 *p3;
    u8 *p1;
    u8 *p6;
    u32 k7;
    u8 *p2;
    u32 k2;
    u8 *p5;
    u32 k5;
    u32 k3;
    u32 k4;
    u32 k6;
    u32 j4;
    u8 *b4;
    u8 *b5;
    u32 j5;

    g_0045D370 = 0x40;
    g_0045D36C = 0;
    g_0045D344 = 0x30;
    g_0045D368 = 0;
    g_0045D364 = 0x20;
    g_0045D360 = 0;
    g_0045D35C = 0x60;
    g_0045D358 = 0;
    g_0045D354 = 0xFF;
    g_0045D350 = 0;
    g_0045D34C = 0x80;
    g_0045D348 = 0;
    for (k1 = 0, p1 = g_00728250; k1 < 0x40; k1++, p1 += 0x110) {
        func_00118850(p1, 0x110);
        *(u32 *)(p1 + 0xFC) = k1;
        MATRIX_HEADER(p1);
    }
    for (k2 = 0, p2 = g_00724C50; k2 < 0x30; k2++, p2 += 0x120) {
        func_00118850(p2, 0x120);
        *(u32 *)(p2 + 0x100) = k2;
        MATRIX_HEADER(p2);
    }
    for (k3 = 0, p3 = g_00722A50; k3 < 0x20; k3++, p3 += 0x110) {
        func_00118850(p3, 0x110);
        *(u32 *)(p3 + 0x100) = k3;
        MATRIX_HEADER(p3);
    }
    for (k4 = 0, p4 = g_0070DA50; k4 < 0x60; k4++, p4 += 0x380) {
        func_00118850(p4, 0x380);
        *(u32 *)(p4 + 0x1C) = k4;
        MESH_BUFFERS(p4, 0x20, b4, j4);
    }
    for (k5 = 0, p5 = g_006D4DE0; k5 < 0xFF; k5++, p5 += 0x390) {
        func_00118850(p5, 0x390);
        *(u32 *)(p5 + 0x20) = k5;
        MESH_BUFFERS(p5, 0x30, b5, j5);
    }
    for (k6 = 0, p6 = g_006D35E0; k6 < 0x80; k6++, p6 += 0x30) {
        func_00118850(p6, 0x30);
        *(u32 *)(p6 + 0x24) = k6;
    }
    for (k7 = 0; k7 < 2; k7++)
        func_001CB810(g_0072CEB0[k7], 0x30);
}
#pragma pop

/* Takes a free record from a pool (from the cursor on, wrapping). */
#define POOL_TAKE(pool, size, used, utype, index, last, cursor, left, min) do {       \
    u8 *p_;                                                                           \
    if ((u32)(left) > (min) - 1) {                                                    \
        p_ = (pool) + (cursor) * (size);                                              \
        while (*(utype *)(p_ + (used)) != 0) {                                        \
            if (*(u32 *)(p_ + (index)) >= (last))                                     \
                p_ = (pool);                                                          \
            else                                                                      \
                p_ += (size);                                                         \
        }                                                                             \
        *(utype *)(p_ + (used)) = 1;                                                  \
        (cursor) = *(u32 *)(p_ + (index)) >= (last) ? 0 : *(u32 *)(p_ + (index)) + 1; \
        (left)--;                                                                     \
        return p_;                                                                    \
    }                                                                                 \
    return 0;                                                                         \
} while (0)

/* 0x001CB320, 0xAC bytes, matching. */
u8 *func_001CB320(void)
{
    POOL_TAKE(g_00728250, 0x110, 0xF8, int, 0xFC, 0x3F, g_0045D36C, g_0045D370, 6);
}

/* 0x001CB3F0, 0xAC bytes, matching. */
u8 *func_001CB3F0(void)
{
    POOL_TAKE(g_00724C50, 0x120, 0xFC, int, 0x100, 0x2F, g_0045D368, g_0045D344, 1);
}

/* 0x001CB4C0, 0xAC bytes, matching. */
u8 *func_001CB4C0(void)
{
    POOL_TAKE(g_00722A50, 0x110, 0x104, u8, 0x100, 0x1F, g_0045D360, g_0045D364, 1);
}

/* 0x001CB590, 0xAC bytes, matching. */
u8 *func_001CB590(void)
{
    POOL_TAKE(g_0070DA50, 0x380, 0x18, int, 0x1C, 0x5F, g_0045D358, g_0045D35C, 6);
}

/* 0x001CB660, 0xB4 bytes, matching. */
u8 *func_001CB660(void)
{
    POOL_TAKE(g_006D4DE0, 0x390, 0x1C, int, 0x20, 0xFE, g_0045D350, g_0045D354, 0x15);
}

/* 0x001CB740, 0xAC bytes, matching. */
u8 *func_001CB740(void)
{
    POOL_TAKE(g_006D35E0, 0x30, 0x20, int, 0x24, 0x7F, g_0045D348, g_0045D34C, 1);
}

/* 0x001CB810, 0x64 bytes, matching. */
void func_001CB810(u8 *p, int k)
{
    func_00118850(p, 0x120);
    *(int *)(p + 0x100) = k;
    MATRIX_HEADER(p);
}

/* 0x001CB880, 0xE8 bytes, matching. The size in qwords of a `w` x `h` image of GS pixel format `f`. */
static int func_001CB880(int f, int w, int h)
{
    int n = 0;

    switch (f) {
    case 0:
    case 0x30:
        n = w * h >> 2;
        break;
    case 1:
    case 0x31:
        n = w * h * 3 >> 4;
        break;
    case 2:
    case 10:
    case 0x32:
    case 0x3A:
        n = w * h >> 3;
        break;
    case 0x13:
    case 0x1B:
        n = w * h >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        n = w * h >> 5;
        break;
    }
    return n;
}

/* ---- Texture tables and VIF/GIF packet pieces (parts of 0x001CB9E0-0x001CD05C). The packet
 * writer caches the last texture (0x0045CD8C), light set (0x0045CD88) and fog flag
 * (0x0045CD90) to skip repeated state. ---- */

extern int g_0045CD88, g_0045CD8C, g_0045CD90, g_0045CD94;
#ifdef SW2E_PC
extern ps2ptr g_0045D384_a;      /* (small data) texture files being set up */
#define g_0045D384 ((u8 *)PS2_PTR(g_0045D384_a))
#define g_0045D384_SET(v) (g_0045D384_a = PS2_ADDR(v))
#else
extern u8 *g_0045D384;
#define g_0045D384_a (*(ps2ptr *)&g_0045D384)
#define g_0045D384_SET(v) (g_0045D384 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D388_a;      /* (small data) texture files being set up */
#define g_0045D388 ((u8 *)PS2_PTR(g_0045D388_a))
#define g_0045D388_SET(v) (g_0045D388_a = PS2_ADDR(v))
#else
extern u8 *g_0045D388;
#define g_0045D388_a (*(ps2ptr *)&g_0045D388)
#define g_0045D388_SET(v) (g_0045D388 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D38C_a;      /* (small data) texture files being set up */
#define g_0045D38C ((u8 *)PS2_PTR(g_0045D38C_a))
#define g_0045D38C_SET(v) (g_0045D38C_a = PS2_ADDR(v))
#else
extern u8 *g_0045D38C;
#define g_0045D38C_a (*(ps2ptr *)&g_0045D38C)
#define g_0045D38C_SET(v) (g_0045D38C = (v))
#endif
extern u8 g_00426070[];                  /* texture id -> kind (0x11: none) */
extern int g_00426230[0x11], g_00426280[0x3F];
extern u8 g_004261C0[0x6F];
extern u64 g_0040C3F0[0x6F];             /* TEX0 values */
extern ps2ptr g_0072C760[0x3F];         /* u8 *: the model textures */
extern u8 *g_0072C860[4];
extern u8 g_00426420[], g_00426560[], g_00426580[], g_00426380[], g_004263F0[];
extern u8 g_003FCEB0[], g_003FFF70[], g_003FF550[], g_00400280[];

extern u32 g_007302E0[0x1C];
extern u8 g_00693970[];                 /* the game state: the officers at +0x100C0 */


#pragma push
#pragma opt_unroll_loops on
static inline int image_size(int k)
{
    int n = 0x169;

    if (k < 0x11)
        n = g_00426230[k];
    return n;
}

static inline int image_slot(int b)
{
    int n = 0x14;

    if (b < 0x3F)
        n = g_00426280[b];
    return n;
}

/* 0x001CB9E0, 0x1B8 bytes, matching. Uploads the common textures, then sets the TEX0 table. */
void func_001CB9E0(void)
{
    ps2ptr *e;                           /* the file's offsets, made into addresses */
    u32 k;

    func_00103000(0);
    if (g_0045D38C != 0) {
        e = (ps2ptr *)(g_0045D38C + 4);
        for (k = 0; k < 9; k++, e += 2)
            *e = g_0045D38C_a + *e;
        e = (ps2ptr *)(g_0045D38C + 4);
        for (k = 2; k < 9; k++, e += 2)
            func_00107440((u8 *)PS2_PTR(*e), image_size(k) << 5, 0);
        for (k = 0; k < 2; k++, e += 2)
            func_00107440((u8 *)PS2_PTR(*e), image_size(k) << 5, 0);
        func_00102EC0(g_0045D38C);
        g_0045D38C_SET(0);
    }
    for (k = 0; k < 0x6F; k++) {
        if (g_004261C0[k] == 0x3F)
            g_0040C3F0[k] |= 0x2840000000000ULL;
        else
            g_0040C3F0[k] |= (u64)(long long)image_slot(g_004261C0[k]) << 0x25;
    }
    func_00103000(1);
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
static inline void keep_texture(int k, ps2ptr t)
{
    if (k < 0x3F)
        g_0072C760[k] = t;
}

/* 0x001CBCE0, 0x2D0 bytes, matching. Sets up the two sets of model textures. */
void func_001CBCE0(void)
{
    u32 *keep = SP_PKT;
    ps2ptr *e;                           /* the files' offsets, made into addresses */
    u32 k;

    func_00103000(0);
    if (g_0045D388 != 0) {
        e = (ps2ptr *)(g_0045D388 + 4);
        for (k = 0; k < 0x18; k++, e += 2)
            *e = g_0045D388_a + *e;
        e = (ps2ptr *)(g_0045D388 + 4);
        for (k = 0; k < 0x18; k++, e += 2) {
            keep_texture(k, *e);
            func_001CB970((u8 *)PS2_PTR(*e), image_slot(k), 8, 2);
        }
    }
    if (g_0045D384 != 0) {
        e = (ps2ptr *)(g_0045D384 + 4);
        for (k = 0; k < 0x27; k++, e += 2)
            *e = g_0045D384_a + *e;
        e = (ps2ptr *)(g_0045D384 + 4);
        for (k = 0x18; k < 0x3F; k++, e += 2) {
            keep_texture(k, *e);
            func_001CB970((u8 *)PS2_PTR(*e), image_slot(k), 0x10, 0x10);
        }
    }
    SP_PKT_SET(keep);
    if (g_0045D388 != 0) {
        func_00102EC0(g_0045D388);
        g_0045D388_SET(0);
    }
    if (g_0045D384 != 0) {
        func_00102EC0(g_0045D384);
        g_0045D384_SET(0);
    }
    func_00103000(1);
}
#pragma pop

/* 0x001CC220, 0x188 bytes, matching. Selects texture `k` (TEX0). */
static u32 *func_001CC220(u32 *p, int k)
{
    u8 b;
    u8 *t;
    long long v;
    u64 s;
    Qword *q;

    if (k != g_0045CD8C) {
        b = g_00426070[k];
        if (b != 0x11) {
            t = 0;
            if (b >= 0xD && b < 0x11)
                t = g_0072C860[b - 0xD];
            v = (int)func_00106F40(t);
            s = (v == 0x100 ? 8LL : 7LL) << 0x1E;
            p[0] = 0x10000002;
            p[1] = 0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            q = (Qword *)p + 1;
            q = put_qword(q, 0x1000000000008001ULL, 0xE);
            q = put_qword(q, s | g_0040C3F0[k], 6);
            p = (u32 *)q;
        } else {
            p[0] = 0x10000002;
            p[1] = 0;
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            q = (Qword *)p + 1;
            q = put_qword(q, 0x1000000000008001ULL, 0xE);
            q = put_qword(q, g_0040C3F0[k], 6);
            p = (u32 *)q;
        }
        g_0045CD8C = k;
    }
    return p;
}

static inline int bit_on(u32 m, u32 j)
{
    return (m & 1 << j) != 0;
}

/* 0x001CC3B0, 0x98 bytes, matching. Selects the light set of flags `f` (bits 16-25). */
static u32 *func_001CC3B0(u32 *p, u32 f)
{
    u32 k = 10, j;

    for (j = 0; j < 10; j++) {
        int off = !bit_on(f >> 0x10 & 0x3FF, j);

        if (!off) {
            k = j;
            break;
        }
    }
    if (k != (u32)g_0045CD88) {
        g_0045CD88 = k;
        p[0] = 0x30000002;
        p[1] = (u32)PS2_ADDR((g_00426420 + k * 0x20));
        p[2] = 0x13000000;
        p[3] = 0x51000002;
        p += 4;
    }
    return p;
}

/* 0x001CC450, 0xA4 bytes, matching. Switches fog (flag 0x10). */
static u32 *func_001CC450(u32 *p, u32 f)
{
    f &= 0x10;
    if ((f != 0 && g_0045CD90 == 0) || (f == 0 && g_0045CD90 != 0)) {
        if (f != 0) {
            p[0] = 0x30000002;
            p[1] = (u32)PS2_ADDR(g_00426560);
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            p += 4;
        } else {
            p[0] = 0x30000002;
            p[1] = (u32)PS2_ADDR(g_00426580);
            p[2] = 0x13000000;
            p[3] = 0x51000002;
            p += 4;
        }
        g_0045CD90 = f;
    }
    return p;
}

/* 0x001CC500, 0x7C bytes, matching. The shadow matrices block (scratchpad matrix, then `a` and `b`). */
extern u32 g_007302E4[], g_007302E8[], g_007302EC[];   /* (each its own symbol) */
extern u32 g_007302F0[], g_00730330[], g_00730340[];

void func_001CC500(u32 *a, u32 *b)
{
    g_007302E0[0] = 0;
    g_007302E4[0] = 0;
    g_007302E8[0] = 0x11000000;
    g_007302EC[0] = 0x6C060000;
    m4_copy(g_007302F0, PS2_PTR(0x70000000));
    v4_copy(g_00730330, a);
    v4_copy(g_00730340, b);
}

/* Four floats copied to and from the stack in one piece. */
#ifdef SW2E_PC
typedef struct { float x, y, z, w; } Vec4;
#else
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
#endif

#define VEC_SET(v, a) do {                                              \
    (v).x = (a).x; (v).y = (a).y; (v).z = (a).z; (v).w = (a).w;         \
} while (0)

/* 0x001CC580, 0x140 bytes, matching. The shadow pass's microcode and camera block. */
u32 *func_001CC580(u32 *p, u8 *a, u8 *b, u8 *c)
{
    p = put2(p, 0x50000000, (u32)PS2_ADDR(g_003FCEB0));
    p = put2(p, 0x11000000, 0);
    p = put2(p, 0x30000007, (u32)PS2_ADDR(g_007302E0));
    p = put2(p, 0, 0);
    p = put2(p, 0x1000000D, 0);
    p = put2(p, 0x11000000, 0x6C0D0006);
    p = put_matrix(p, g_0045D2C0 + 0x100);
    p = put_matrix(p, g_0045D2C0 + 0xC0);
    p = put_vec(p, g_0045D2C0 + 0x1C0);
    p = put_vec(p, g_0045D2C0 + 0x1D0);
    p = put_vec(p, a);
    p = put_vec(p, b);
    p = put_vec(p, c);
    return put_end(p);
}

/* 0x001CC880, 0xEC bytes, matching. Another pass's microcode and camera block. */
u32 *func_001CC880(u32 *p, u8 *a, u8 *b, u8 *c)
{
    p = put2(p, 0x50000000, (u32)PS2_ADDR(g_003FFF70));
    p = put2(p, 0x11000000, 0);
    p = put2(p, 0x1000000B, 0);
    p = put2(p, 0x11000000, 0x6C0B0000);
    p = put_matrix(p, g_0045D2C0 + 0x100);
    p = put_matrix(p, g_0045D2C0 + 0x140);
    p = put_vec(p, a);
    p = put_vec(p, b);
    p = put_vec(p, c);
    return put_end(p);
}

extern const Vec4 g_0040C770, g_0040C780;

/* 0x001CC9C0, 0xCC bytes. */
u32 *func_001CC9C0(u32 *p)
{
    Vec4 v = g_0040C770;

    VEC_SET(v, g_0040C770);
    p = put2(p, 0x50000000, (u32)PS2_ADDR(g_003FF550));
    p = put2(p, 0x11000000, 0);
    p = put2(p, 0x10000001, 0);
    p = put2(p, 0x11000000, 0x6C010000);
    VEC_SET(v, g_0040C770);
    p = put_vec(p, &v);
    return put_end(p);
}

/* 0x001CCA90, 0x2C bytes, matching. Sends mesh buffer `m`. */
u32 *func_001CCA90(u32 *p, u8 *m)
{
    *(u32 *)(m + 0xC) = 0x6C128000;
    p[0] = 0x30000013;
    p[1] = (u32)PS2_ADDR(m);
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

/* 0x001CCAC0, 0x20 bytes, matching. */
u32 *func_001CCAC0(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* 0x001CCAE0, 0xCC bytes. */
u32 *func_001CCAE0(u32 *p)
{
    Vec4 v = g_0040C780;

    VEC_SET(v, g_0040C780);
    p = put2(p, 0x50000000, (u32)PS2_ADDR(g_00400280));
    p = put2(p, 0x11000000, 0);
    p = put2(p, 0x10000001, 0);
    p = put2(p, 0x11000000, 0x6C010000);
    VEC_SET(v, g_0040C780);
    p = put_vec(p, &v);
    return put_end(p);
}

/* 0x001CCBB0, 0x2C bytes, matching. */
u32 *func_001CCBB0(u32 *p, u8 *m)
{
    *(u32 *)(m + 0xC) = 0x6C128004;
    p[0] = 0x30000013;
    p[1] = (u32)PS2_ADDR(m);
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}

/* 0x001CCBE0, 0x20 bytes, matching. */
u32 *func_001CCBE0(u32 *p)
{
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x17000000;
    return p + 4;
}

/* 0x001CCC00, 0xD0 bytes, matching. Starts the 3D packets (resets the cached state). */
u32 *func_001CCC00(u32 *p)
{
    Qword *q;

    p[0] = 0x30000007;
    p[1] = (u32)PS2_ADDR(g_00426380);
    p[2] = 0x11000000;
    p[3] = 0x50000007;
    q = (Qword *)(p + 4);
    ((u32 *)q)[0] = 0x10000002;
    ((u32 *)q)[1] = 0;
    ((u32 *)q)[2] = 0x11000000;
    ((u32 *)q)[3] = 0x50000002;
    q++;
    q = put_qword(q, 0x1000000000008001ULL, 0xE);
    q = put_qword(q, (u64)(u32)func_00100FE0() | 0x13A000000ULL, 0x4E);
    g_0045CD8C = 0x6F;
    g_0045CD90 = 1;
    g_0045CD88 = 0;
    g_0045CD94 = 0x1E;
    return (u32 *)q;
}

/* 0x001CCCD0, 0x50 bytes, matching. */
u32 *func_001CCCD0(u32 *p)
{
    p[0] = 0x30000003;
    p[1] = (u32)PS2_ADDR(g_004263F0);
    p[2] = 0x11000000;
    p[3] = 0x50000003;
    g_0045CD8C = 0x6F;
    g_0045CD88 = 0;
    g_0045CD90 = 1;
    g_0045CD94 = 0x1E;
    return p + 4;
}

/* 0x001CCD20, 0x3C bytes, matching. A mesh's state: lights, fog, texture. */
u32 *func_001CCD20(u32 *p, int k, u32 f)
{
    p = func_001CC3B0(p, f);
    p = func_001CC450(p, f);
    return func_001CC220(p, k);
}

/* 0x001CCFA0, 0xBC bytes, matching. Marks unit `u`'s officer as hit down. */
void func_001CCFA0(u8 *u)
{
    u8 *o = g_00693970 + *(short *)(u + 0x178) * 0xC0 + 0x100C0, *w;

    *(u32 *)(o + 0xB8) |= 2;
    w = PS2_LOADP(u8 *, (o + 0x10));
    if (w == 0)
        return;
    if ((*(u32 *)(o + 0xB8) & 0x80) != 0)
        *(u32 *)(w + 0x80) |= 4;
    if ((GAME_FLAGS & 0x4000000) == 0 && w[0x79] != 0 && (*(u32 *)(w + 0x84) & 0x1000) == 0)
        u[0x185] = func_002051A0(o);
}

float sqrtf(float x);

/* 0x001C9070, 0x1E4 bytes, matching. The camera's billboard axes for the draw lists (0x00408500..):
 * the look f (+0x1C0 to +0x1D0) against the up 0x00408540: +0x50 f, +0x30 f x up, +0x00
 * (f x up) x f, +0x20 up x f, +0x10 (up x f) x f, all of length 1; then 0x00200360 on the
 * table 0x006D35D0. */
void func_001C9070(void)
{
    u8 *a = g_00408530, *up = g_00408540, *f = g_00408550;

    v4_sub(f, g_0045D2C0 + 0x1D0, g_0045D2C0 + 0x1C0);
    v4_cross(a, f, up);
    v4_cross(g_00408500, a, f);
    v4_cross(g_00408520, up, f);
    v4_cross(g_00408510, g_00408520, f);
    v4_normal(f, f);
    v4_normal(a, a);
    v4_normal(g_00408520, g_00408520);
    v4_normal(g_00408500, g_00408500);
    v4_normal(g_00408510, g_00408510);
    func_00200360((float *)g_006D35D0);
}

/* 0x001CC6C0, 0xF8 bytes, matching. The fog value (x 16) of point `pos` for objects of flags `f`: 0xFF0
 * (flag 0x80000), 0xB00 (flag 0x1000000), else by 0x001BE7C0 from its depth in the camera
 * (matrix +0; flag 0x4000000: the depth beyond 4000 before the divide by w is skipped) and the
 * camera's fog +0x23C. */
int func_001CC6C0(u32 f, const float *pos)
{
    float p[4], z, fog;
    u8 *cam;

    if ((f & 0x80000) != 0)
        return 0xFF0;
    if ((f & 0x1000000) != 0)
        return 0xB00;
    cam = g_0045D2C0;
    m4_apply(p, cam, pos);
    if ((f & 0x4000000) != 0) {
        z = p[2] - 4000.0f;
        fog = *(float *)(cam + 0x23C);
        z = func_001BE7C0(0.0f > z ? 0.0f : z, fog);
    } else {
        v4_div(p, p, p[3]);
        z = func_001BE7C0(p[2], *(float *)(cam + 0x23C));
    }
    return (int)z << 4;
}

/* ---- One object drawn (0x001CA520-0x001CAF4C, 0x001CBFB0) ---- */



/* 0x001CA520, 0xF4 bytes, matching. Turns object matrix `m` (4 rows) to face the camera (billboard,
 * axes 0x00408530 / 0x00408510 / 0x00408550, the scratchpad matrix's position), turned about
 * its z by the angle +8 of `a` (none: kept as it is); its position row kept. */
static void func_001CA520(float *m, u8 *a)
{
    float r[16], keep[4];

    if (a == 0)
        return;
    v4_copy(keep, m + 12);
    m4_turn_z(r, PS2_PTR(0x70000000), *(float *)(a + 8));
    v4_copy(m, g_00408530);
    v4_copy(m + 4, g_00408510);
    v4_copy(m + 8, g_00408550);
    v4_copy(m + 12, PS2_PTR(0x70000030));
    m4_mul(m, m, r);
    v4_copy(m + 12, keep);
}

/* 0x001CBFB0, 0x270 bytes, matching. A texture upload into the packet `p` (returns the address after):
 * the image of TIM2 file `file` (0x00106F10) to GS page `dbp`, format `psm`, at (x, y), size
 * w x h (its buffer width 0x001069C0, its quadwords 0x001CB880), then its 16 x 16 CLUT to 0x1420. */
u32 *func_001CBFB0(u32 *p, u8 *file, int dbp, int psm, int x, int y, int w, int h)
{
    u8 *t = func_00106F10(file);
    u8 *img = t + *(u16 *)(t + 0xC), *clut = img + *(u32 *)(t + 8);
    int bw = func_001069C0(psm, w);
    u32 q = (u32)func_001CB880(psm, w, h);

    p = put4(p, 0x10000006, 0, 0, 0x51000006);
    p = put_reg(p, 0x1000000000000004ULL, 0xE);
    p = put_reg(p, (u64)(long long)psm << 56 | ((u64)(long long)dbp << 32 | (u64)(long long)bw << 48), 0x50);
    p = put_reg(p, (u64)(long long)x << 32 | (u64)(long long)y << 48, 0x51);
    p = put_reg(p, (u64)(long long)w | (u64)(long long)h << 32, 0x52);
    p = put_reg(p, 0, 0x53);
    p = put_reg(p, q | 0x800000000008000ULL, 0);
    p = put4(p, q | 0x30000000, PS2_ADDR(img), 0, q | 0x51000000);
    p = put4(p, 0x10000006, 0, 0, 0x51000006);
    p = put_reg(p, 0x1000000000000004ULL, 0xE);
    p = put_reg(p, 0x10142000000000ULL, 0x50);
    p = put_reg(p, 0, 0x51);
    p = put_reg(p, 0x1000000010ULL, 0x52);
    p = put_reg(p, 0, 0x53);
    p = put_reg(p, 0x800000000008040ULL, 0);
    return put4(p, 0x30000040, PS2_ADDR(clut), 0, 0x51000040);
}

typedef struct {
    signed char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} Bits8;

/* Whether two meshes (texture, flags) cannot be in one batch. */
static inline long long neq(u32 a, u32 b)
{
    return a != b;
}

static inline int mesh_differs(int ta, u32 fa, int tb, u32 fb)
{
    int r = neq(ta, tb) || neq(fa & 0x3FF0000, fb & 0x3FF0000);

    return r || neq(fa & 0x10, fb & 0x10);
}

static inline int kind_page(int b)
{
    int n = 0x169;

    if (b < 0x11)
        n = g_00426230[b];
    return n;
}


/* 0x001CAC90, 0x2B4 bytes, matching. Object `o`'s meshes (+0x18, next +0x264) at strength `f`, fog
 * `fog`: each mesh's texture (+0x27C) uploaded first when it is a loaded kind (0x00426070 not
 * 0x11: TIM2 file 0x0072C82C, GS page 0x00426230) with a texture flush; meshes with +0x2AC bit 0
 * only close a batch, others their texture and flags (+0x270, 0x001CCD20) and VU1 block
 * (0x001CC7C0, the player's 0x130 one); a batch is closed (0x001CC810) when the next mesh
 * differs (texture, light bits 0x3FF0000, fog bit 0x10), at the last one, or at 0x17 blocks. */
u32 *func_001CAC90(u32 *p, u8 *o, float f, u32 fog)
{
    u8 *m;

    for (m = PS2_LOADP(u8 *, (o + 0x18)); m != 0; m = NEXT(m, 0x264)) {
        u8 *n = NEXT(m, 0x264);
        u32 fl = *(u32 *)(m + 0x270);
        u8 *t;
        int brk, b, page, w;

        if ((u32)SP_COUNT >= 0x17)
            brk = 1;
        else if (n != 0)
            brk = mesh_differs(*(int *)(m + 0x27C), fl, *(int *)(n + 0x27C), *(u32 *)(n + 0x270));
        else
            brk = 1;
        b = g_00426070[*(int *)(m + 0x27C)];
        if (b != 0x11) {
            t = 0;
            if (b >= 0xD && b < 0x11)
                t = g_0072C860[b - 0xD];
            page = kind_page(b);
            w = func_00106F20(t);
            p = func_001CBFB0(p, t, page << 5, 0x13, 0, 0, w, func_00106F40(t));
            p = put4(p, 0x10000002, 0, 0x13000000, 0x51000002);
            p = put_reg(p, 0x1000000000008001ULL, 0xE);
            p = put_reg(p, 0, 0x3F);
        }
        if (!((Bits8 *)(m + 0x2AC))->b0) {
            p = func_001CCD20(p, *(int *)(m + 0x27C), fl);
            p = func_001CC7C0(p, m + SP_BUF * 0x130);
            if (brk)
                p = func_001CC810(f, p, fog);
        } else if (brk) {
            if (SP_COUNT != 0)
                p = func_001CC810(f, p, fog);
        }
    }
    return p;
}

extern u8 g_00425EF0[], g_00425F00[], g_00425F10[];

/* Whether clip point `c` is outside the view (any of x, y, z beyond +-w). */
static inline int outside(const float *c)
{
    float w = c[3], x = c[0], y, z;

    if (x < -w || !(x <= w))
        return 1;
    y = c[1];
    if (y < -w || !(y <= w))
        return 1;
    z = c[2];
    if (z < -w || !(z <= w))
        return 1;
    return 0;
}

/* 0x001CA720, 0x56C bytes, matching. Object `o` into the packet `p` (returns the address after; `a` its
 * billboard turn for list 7, 0x001CA520): shown unless its point (+0x90 of the player's 0x50
 * block) is outside the camera's clip box (flag +0x34 bit 5 draws it anyway) or it is hidden
 * for the list's side (bit 6 side 1, bit 7 side 0; +0x38 bit 1 drawn); drawn when +0x38 has
 * neither bit 2 / 3 nor 4 (bit 0 set): its strength (+0x2C, by the depth fade 0x006D35D0 for
 * +0x38 bit 5), its fog (0x001CC6C0), its matrix block (or the fixed one 0x00425EF0 / F00 /
 * F10 for +0x34 bits 2 / 3 / 4 with its point), its meshes (0x001CAC90); with +0x34 bits 18
 * and 4 also 4 copies 500 apart (x and z) of the scratchpad matrix. */
u32 *func_001CA720(u32 *p, u8 *o, int a)
{
    float turned[16], c[4], fade;
    u32 f = *(u32 *)(o + 0x34);
    float *m = (float *)(o + SP_BUF * 0x50 + 0x60);
    u8 *clip = g_0045D2C0 + 0x180;
    float *e = c;
    u32 k, fog, st;
    int out;

    m4_apply(e, clip, m + 12);
    if (outside(c) && (f & 0x20) == 0)
        out = 1;
    else
        out = 0;
    if (((f & 0x40) != 0 && g_0045D378 == 1) || ((f & 0x80) != 0 && g_0045D378 == 0)) {
        FL38(o) &= ~2u;
    } else {
        FL38(o) |= 2;
        if (SP_LIST == 7)
            func_001CA520(m, (u8 *)PS2_PTR(a));
    }
    st = FL38(o);
    if (!out && (st & 0xC) == 0 && (st & 2) != 0) {
        FL38(o) = st | 1;
        if ((st & 0x10) == 0) {
            if ((st & 0x20) != 0) {
                fade = ((float *)g_006D35D0)[0] * (((float *)g_006D35D0)[3] - c[2]);
                fade = f_min(1.0f, fade);
                fade = f_max(0.0f, fade);
                fade *= *(float *)(o + 0x2C);
            } else {
                fade = *(float *)(o + 0x2C);
            }
            fog = func_001CC6C0(f, m + 12);
            if ((f & 0x1C) != 0) {
                if ((f & 4) != 0) {
                    p = put2(p, 0x30000001, PS2_ADDR(g_00425EF0));
                    p = put2(p, 0x11000000, 0x6C010017);
                } else if ((f & 8) != 0) {
                    p = put2(p, 0x30000001, PS2_ADDR(g_00425F00));
                    p = put2(p, 0x11000000, 0x6C010017);
                } else {
                    p = put2(p, 0x30000001, PS2_ADDR(g_00425F10));
                    p = put2(p, 0x11000000, 0x6C010017);
                }
                p = put2(p, 0x30000001, PS2_ADDR(m + 12));
                p = put2(p, 0x11000000, 0x6C010016);
            } else {
                p = put2(p, 0x30000005, PS2_ADDR(o + SP_BUF * 0x50 + 0x50));
                p = put2(p, 0, 0);
                p = put2(p, 0x30000001, 0x700000C0);
                p = put2(p, 0x11000000, 0x6C010017);
            }
            SP_COUNT = 0;
            p = func_001CAC90(p, o, fade, fog);
            if ((f & 0x40000) != 0 && (f & 0x10) != 0) {
                for (k = 0; k < 4; k++) {
                    p = put2(p, 0x10000004, 0);
                    p = put2(p, 0x11000000, 0x6C040013);
                    m4_copy(turned, PS2_PTR(0x70000000));
                    if (k == 0) {
                        turned[12] += 500.0f;
                        turned[14] += 500.0f;
                    } else if (k == 1) {
                        turned[12] -= 500.0f;
                        turned[14] -= 500.0f;
                    } else if (k == 2) {
                        turned[12] += 500.0f;
                        turned[14] -= 500.0f;
                    } else {
                        turned[12] -= 500.0f;
                        turned[14] += 500.0f;
                    }
                    p = put_matrix(p, turned);
                    p = put2(p, 0x30000001, 0x700000C0);
                    p = put2(p, 0x11000000, 0x6C010017);
                    SP_COUNT = 0;
                    p = func_001CAC90(p, o, fade, fog);
                }
            }
        }
    }
    return p;
}
