/*
 * fld_event_cmd.c - the battlefield's queued event commands (camera targets, battle messages,
 * scenario calls) and the helpers that queue them. Original file name unknown; this code follows
 * emp_fld_base.c's unit placement (0x00355FE0-0x0035D55C).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * A command is 8 bytes: u16 kind (1-10, 0xB = free), then three u16 parameters. Up to 0x20 are
 * queued at 0x007B6B20; 0x007B6C20 is the next one to run and 0x007B6C21 the number queued.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0033BA90   /* the original callers here see it this way */
unsigned int func_0033BA90(unsigned char **);
#endif
#define SW2E_FILE_FLD_EVENT_CMD_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 kind;
    u16 a, b, c;
} EvCmd;

/* Two words copied as one block. */
typedef struct { u32 v[2]; } U32x2;
typedef struct { u32 v[3]; } U32x3;
typedef struct { u32 v[4]; } U32x4;

extern EvCmd g_007B6B20[0x20];
extern u8 g_007B6C21[];
extern u8 g_007B6C20[];
extern u8 g_00693970[];                  /* the game state (unit records first, 0x88 bytes) */
extern u8 g_006A1D58[][0x68];            /* the soldier groups */
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;                   /* the officer table (0x2C bytes each) */
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA6BC_a;                   /* the battle message texts */
#define g_005BA6BC ((u8 *)PS2_PTR(g_005BA6BC_a))
#define g_005BA6BC_SET(v) (g_005BA6BC_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6BC[];
#define g_005BA6BC (g_005BA6BC[0])
#define g_005BA6BC_a (*(ps2ptr *)&g_005BA6BC)
#define g_005BA6BC_SET(v) (g_005BA6BC = (v))
#endif
extern u8 *g_005BA6C4[];                 /* the officers' line texts, by kind */
#ifdef SW2E_PC
extern ps2ptr g_005BA7B4_a;      /* two more text tables */
#define g_005BA7B4 ((u8 *)PS2_PTR(g_005BA7B4_a))
#define g_005BA7B4_SET(v) (g_005BA7B4_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7B4[];
#define g_005BA7B4 (g_005BA7B4[0])
#define g_005BA7B4_a (*(ps2ptr *)&g_005BA7B4)
#define g_005BA7B4_SET(v) (g_005BA7B4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7B8_a;      /* two more text tables */
#define g_005BA7B8 ((u8 *)PS2_PTR(g_005BA7B8_a))
#define g_005BA7B8_SET(v) (g_005BA7B8_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7B8[];
#define g_005BA7B8 (g_005BA7B8[0])
#define g_005BA7B8_a (*(ps2ptr *)&g_005BA7B8)
#define g_005BA7B8_SET(v) (g_005BA7B8 = (v))
#endif
extern u8 g_005BBF18[];                  /* the message formatter */
extern char g_005BBF20[];                /* the message text */
extern u32 g_005BC020, g_005BC028;       /* window kinds */
extern u32 g_005BC02C, g_005BC030, g_005BC034, g_005BC038, g_005BC03C, g_005BC048, g_005BC04C;
extern u32 g_005BC064;
extern u8 g_005BC3A0[];
extern u8 g_005BD740[];                  /* scenario switches (8) */
extern u32 g_005BD728[];                 /* the camera target (x, z) */
extern void (*g_00415628[])(u16 a, u16 b);   /* the scenario calls */
extern u8 g_00415640[0xC3];              /* the messages that also go to the log */
extern u32 g_00415708[3];
extern short g_0045D070, g_0045D074;     /* (small data) */
extern const char g_004480B8[], g_004480C0[], g_004480E8[], g_004480F0[];

#define UNIT(i) (g_00693970 + (i) * 0x88)
#define UNIT_INDEX(u) (((u8 *)(u) - g_00693970) / 0x88)
#define UNIT_FLAGS(u) (*(u32 *)((u) + 0x80))
#define TEXT(t, k) ((char *)(t) + ((int *)((t) + 4))[k])
/* A word of the message formatter g_005BBF18 through a base `m` (0x108 kind, 0x110 kind, 0x114 officer,
 * 0x118, 0x11C, 0x120, 0x124 flags, 0x130 side, 0x134, 0x14C window state). */
#define MSG_W(m, off) (*(u32 *)((m) + (off)))
typedef struct {
    u8 head[8];
    char text[0x100];
    u32 w[0x12];
} MsgFmt;
#define MSG_F(m, off) ((m)->w[((off) - 0x108) / 4])

void func_0036F9D0(u32 a, u32 b, u32 c);
void func_0036FAE0(u32 a, u32 b);
void func_00120928(char *to, const char *from);
void func_001204B0(char *to, const char *format, ...);
int func_001207E0(const char *a, const char *b);

EvCmd *func_00356060(u32 k);
int func_00356EF0(void);
int func_00356D50(EvCmd *c);

#pragma push
#pragma opt_unroll_loops on
/* 0x00355FE0, 0x68 bytes, matching. Empties the queue. */
void func_00355FE0(void)
{
    EvCmd *c = func_00356060(0);
    u32 k;

    for (k = 0; k < 0x20; k++, c++)
        c->kind = 0xB;
    (*g_007B6C20) = 0;
    (*g_007B6C21) = 0;
}
#pragma pop

/* 0x00356050, 0x8 bytes, matching. */
void func_00356050(void)
{
}

/* 0x00356060, 0x2C bytes, matching. Command slot `k`. */
EvCmd *func_00356060(u32 k)
{
    if (k >= 0x20)
        return 0;
    return &g_007B6B20[k];
}

/* 0x00356090, 0x38 bytes, matching. Loads the queue from a save image at `p`; the end of it. */
u8 *func_00356090(u8 *p)
{
    func_00118AC0((unsigned int *)(g_007B6B20), p, 0x102);
    return p + 0x102;
}

/* 0x003560D0, 0x34 bytes, matching. Saves it. */
u8 *func_003560D0(u8 *p)
{
    func_00118AC0((unsigned int *)(p), (unsigned char *)(g_007B6B20), 0x102);
    return p + 0x102;
}

/* 0x00356110, 0xC0 bytes, matching. Command 1: the camera looks at unit `a` (in use). */
void func_00356110(EvCmd *c)
{
    u8 *u = UNIT(c->a);
    u32 f = UNIT_FLAGS(u);
    unsigned long long t;
    int ok;

    if ((f & 1) == 0)
        return;
    ok = (f & 1) != 0;
    if (ok)
        ok = !(f & 0x8C40002);
    if (!ok)
        return;
    if ((*(u32 *)(u + 0x84) & 0x8000) != 0) {
        ((float *)&t)[0] = -1.0f;
        ((float *)&t)[1] = -1.0f;
    } else {
        unsigned long long *p = (f & 0x20000) != 0 ? (unsigned long long *)(u + 0x30) : (unsigned long long *)(u + 0x28);

        t = *p;
        func_00183670(PS2_ADDR((float *)&t));
    }
    *(unsigned long long *)g_005BD728 = t;
}

/* 0x003561D0, 0xC0 bytes, matching. Command 2: the camera looks at base `a`. */
void func_003561D0(EvCmd *c)
{
    if ((u32)c->a < 0x14) {
        u8 *b = (u8 *)PS2_PTR(func_0034EC80(c->a));

        if (func_0034EE50(b) != 0) {
            u8 xy[2];
            struct { float x, y; } __attribute__((aligned(8))) t;
            int x, y;

            func_0034ED90(b, xy);
            x = xy[0];
            y = xy[1];
            t.x = (float)x * 5000.0f + 2500.0f;
            t.y = (float)y * 5000.0f + 2500.0f;
            func_00183670(PS2_ADDR(&t));
            *(__typeof__(t) *)g_005BD728 = t;
        }
    }
}

/* 0x00356290, 0x74 bytes, matching. Command 3: the camera looks at sub-cell (`a`, `b`). */
void func_00356290(EvCmd *c)
{
    struct { float x, y; } __attribute__((aligned(8))) t;
    int a = (u8)c->a, b = (u8)c->b;

    t.x = (float)a * 1000.0f + 500.0f;
    t.y = (float)b * 1000.0f + 500.0f;
    func_00183670(PS2_ADDR(&t));
    *(__typeof__(t) *)g_005BD728 = t;
}

/* 0x00356310, 0x7C bytes, matching. Command 4: the camera looks at cell (`a`, `b`). */
void func_00356310(EvCmd *c)
{
    struct { float x, y; } __attribute__((aligned(8))) t;
    int a = (u8)c->a, b = (u8)c->b;

    t.x = (float)a * 5000.0f + 2500.0f;
    t.y = (float)b * 5000.0f + 2500.0f;
    func_00183670(PS2_ADDR(&t));
    *(__typeof__(t) *)g_005BD728 = t;
}

/* 0x00356390, 0x30 bytes, matching. */
void func_00356390(u16 v)
{
    func_0036F9D0(v & 0xF, (v & 0xF0u) >> 4, (v & 0xF00u) >> 8);
}

/* 0x003563C0, 0x28 bytes, matching. */
void func_003563C0(u16 v)
{
    func_0036FAE0(v & 0xF, (v & 0xF0u) >> 4);
}

/* 0x003563F0, 0x1C bytes, matching. */
void func_003563F0(u16 v)
{
    func_003F5610(v);
}

/* 0x00356410, 0x3C bytes, matching. Command 5: scenario call `a` with (`b`, `c`). */
void func_00356410(EvCmd *c)
{
    g_00415628[c->a](c->b, c->c);
}

/* 0x00356450, 0x164 bytes, matching. A message subject of kind `kind` (0 unit, 1 group, 2 side, 3 name,
 * 4 ..., 5 number) and id `id`: its text into `out`, its colour into `colour`. */
void func_00356450(u32 kind, u16 id, u32 *colour, char *out)
{
    switch (kind) {
    case 0: {
        u8 *u = UNIT(id);

        *colour = u[0x79];
        func_003DD710(PS2_ADDR(out), u);
        break;
    }
    case 1: {
        u8 *g = g_00693970 + id * 0x68 + 0xE3E8;

        *colour = (PS2_LOADP(u8 *, g))[0x79];
        func_003DD730(PS2_ADDR(out), g);
        break;
    }
    case 2:
        *colour = id;
        func_00120928(out, func_00362A20(id));
        break;
    case 3:
        *colour = 3;
        func_00120928(out, func_003DD7D0(id));
        break;
    case 4:
        *colour = 3;
        func_00120928(out, func_00372D30(id));
        break;
    case 5:
        *colour = 3;
        func_001204B0(out, g_004480B8, id);
        break;
    default:
        *colour = 3;
        func_00120928(out, g_004480C0);
        break;
    }
}

/* 0x003565C0, 0x54 bytes, matching. Whether battle message `k` also goes to the log. */
typedef struct {
    u8 b[0xC3];
} MsgLogTable;

u32 func_003565C0(u32 k)
{
    MsgLogTable t = *(MsgLogTable *)g_00415640;

    return k < 0xC3 ? t.b[k] : 0;
}

/* 0x00356620, 0x6C bytes, matching. Puts an article before name `s` ("A %s" when `cap`, else "a %s"). */
void func_00356620(char *s, int cap)
{
    char buf[256];

    if (cap != 0) {
        func_001204B0(buf, g_004480E8, s);
        func_00120928(s, buf);
    } else {
        func_001204B0(buf, g_004480F0, s);
        func_00120928(s, buf);
    }
}

/* 0x00356690, 0xB8 bytes. For messages 0x1A-0x1C: the subjects named like the generic officer
 * get an article (the first one capitalised for message 0x1A). */
void func_00356690(int k, char *a, char *b)
{
    int cap = 0;
    char buf[272];
    short y = g_0045D074;
    short x = g_0045D070;

    if (k == 0x1A)
        cap = 1;
    else if (k != 0x1B && k != 0x1C)
        return;
    func_0019B170(buf, (u16)x, (u16)y);
    if (func_001207E0(a, buf) == 0)
        func_00356620(a, cap);
    if (func_001207E0(b, buf) == 0)
        func_00356620(b, 0);
}

/* 0x00356750, 0x110 bytes, matching. Command 6: battle message `a & 0xFF` with two subjects (kinds in bits
 * 8-10 and 11-13, ids `b` and `c`). */
void func_00356750(EvCmd *c)
{
    MsgFmt *m = (MsgFmt *)g_005BBF18;
    u32 v = c->a;
    char buf[264];
    u32 ca;
    char a[32];
    u32 k = v & 0xFF;
    u16 ib = c->c;
    char b[32];
    u32 cb;
    char *text = m->text;

    func_00356450((int)(v & 0x700) >> 8, c->b, &ca, a);
    func_00356450((int)(v & 0x3800) >> 0xB, ib, &cb, b);
    func_00356690(k, a, b);
    func_0022F120((u8 *)m, (unsigned char *)(buf), (u8 *)TEXT(g_005BA6BC, k), ca, cb);
    func_001204B0(text, buf, a, b);
    if (func_003565C0(k) != 0)
        func_002C4AE0(g_005BD728, PS2_ADDR(text));
    MSG_F(m, 0x14C) = 0;
    MSG_F(m, 0x134) = 0;
    func_0022EF90(g_005BC3A0, MSG_F(m, 0x108), 0);
}

/* Three window kinds, copied as floats by the original (a struct copy). */
typedef union { float f[3]; u32 w[3]; } Kinds3;

/* 0x00356860, 0x13C bytes, matching. Command 7: the same in one of three windows (bits 14-15). */
void func_00356860(EvCmd *c)
{
    MsgFmt *m = (MsgFmt *)g_005BBF18;
    u32 v = c->a;
    u32 ca;
    u32 cb;
    Kinds3 kinds;
    char buf[264];
    char a[32];
    u32 k;
    u16 ib = c->c;
    char b[32];
    char *text = m->text;
    int w;

    kinds = *(Kinds3 *)g_00415708;
    k = v & 0xFF;
    w = (int)(v & 0xC000) >> 0xE;
    func_00356450((int)(v & 0x700) >> 8, c->b, &ca, a);
    func_00356450((int)(v & 0x3800) >> 0xB, ib, &cb, b);
    func_0022F120((u8 *)m, (unsigned char *)(buf), (u8 *)TEXT(g_005BA6BC, k), ca, cb);
    func_001204B0(text, buf, a, b);
    if (func_003565C0(k) != 0)
        func_002C4AE0(g_005BD728, PS2_ADDR(text));
    MSG_F(m, 0x14C) = 2;
    MSG_F(m, 0x134) = 0;
    func_0022EF90(g_005BC3A0, kinds.w[w], 2);
}

/* 0x003569A0, 0x164 bytes, matching. Command 8: officer line `a` spoken by unit `b` (flags `c`: bits 0-1,
 * 2 and 3). */
void func_003569A0(EvCmd *c)
{
    u32 ln = c->a;
    u32 fl = c->c;
    u32 b = c->b;
    u32 lo = fl & 3;
    int f4 = (int)(fl & 4) >> 2;
    int f8 = (int)(fl & 8) >> 3;
    u8 *u = UNIT(b), *o = PS2_LOADP(u8 *, (u + 8));
    int idx = (o - g_005BA6A0) / 0x2C;
    u32 kind = o[5];
    MsgFmt *m = (MsgFmt *)g_005BBF18;
    char *text = m->text;
    char buf[256];

    if (kind > 0x21)
        kind -= 9;
    if (g_005BD740[0] == 0)
        func_0022F120((u8 *)m, (unsigned char *)(buf), (u8 *)TEXT(g_005BA6C4[kind], ln), 0, 0);
    func_00120928(text, buf);
    MSG_F(m, 0x114) = idx;
    MSG_F(m, 0x14C) = 1;
    MSG_F(m, 0x11C) = o[6];
    MSG_F(m, 0x130) = u[0x79];
    MSG_F(m, 0x120) = lo;
    MSG_F(m, 0x124) = f8;
    MSG_F(m, 0x118) = f4;
    func_0022EF90(g_005BC3A0, MSG_F(m, 0x110), 1);
}

/* 0x00356B10, 0x118 bytes, matching. Command 9: line `a` of table 0x005BA7B4 by officer `b & 0x3FFF` (side
 * in bits 14-15). */
void func_00356B10(EvCmd *c)
{
    u32 v;
    u32 a;
    MsgFmt *m;
    u8 *t;
    char *text;
    u32 i;
    u32 fl;
    int side;
    int f4;
    int f8;
    u8 *o;
    char buf[256];

    t = g_005BA6A0;
    a = c->a;
    v = c->b;
    i = v & 0x3FFF;
    side = (int)(v & 0xC000) >> 0xE;
    fl = c->c;
    f4 = (int)(fl & 4) >> 2;
    f8 = (int)(fl & 8) >> 3;
    o = t + i * 0x2C;
    m = (MsgFmt *)g_005BBF18;
    text = m->text;
    if (g_005BD740[0] == 0)
        func_0022F120((u8 *)m, (unsigned char *)(buf), (u8 *)TEXT(g_005BA7B4, a), 0, 0);
    func_00120928(text, buf);
    MSG_F(m, 0x114) = i;
    MSG_F(m, 0x14C) = 1;
    MSG_F(m, 0x11C) = o[6];
    MSG_F(m, 0x124) = f8;
    MSG_F(m, 0x118) = f4;
    MSG_F(m, 0x130) = side;
    MSG_F(m, 0x120) = 0;
    func_0022EF90(g_005BC3A0, MSG_F(m, 0x110), 1);
}

/* 0x00356C30, 0x118 bytes, matching. Command 10: the same from table 0x005BA7B8. */
void func_00356C30(EvCmd *c)
{
    u32 v;
    u32 a;
    MsgFmt *m;
    u8 *t;
    char *text;
    u32 i;
    u32 fl;
    int side;
    int f4;
    int f8;
    u8 *o;
    char buf[256];

    t = g_005BA6A0;
    a = c->a;
    v = c->b;
    i = v & 0x3FFF;
    side = (int)(v & 0xC000) >> 0xE;
    fl = c->c;
    f4 = (int)(fl & 4) >> 2;
    f8 = (int)(fl & 8) >> 3;
    o = t + i * 0x2C;
    m = (MsgFmt *)g_005BBF18;
    text = m->text;
    if (g_005BD740[0] == 0)
        func_0022F120((u8 *)m, (unsigned char *)(buf), (u8 *)TEXT(g_005BA7B8, a), 0, 0);
    func_00120928(text, buf);
    MSG_F(m, 0x114) = i;
    MSG_F(m, 0x14C) = 1;
    MSG_F(m, 0x11C) = o[6];
    MSG_F(m, 0x124) = f8;
    MSG_F(m, 0x118) = f4;
    MSG_F(m, 0x130) = side;
    MSG_F(m, 0x120) = 0;
    func_0022EF90(g_005BC3A0, MSG_F(m, 0x110), 1);
}

/* 0x00356D50, 0xEC bytes, matching. Runs command `c` and frees its slot. */
int func_00356D50(EvCmd *c)
{
    switch (c->kind) {
    case 1:
        func_00356110(c);
        break;
    case 2:
        func_003561D0(c);
        break;
    case 3:
        func_00356290(c);
        break;
    case 4:
        func_00356310(c);
        break;
    case 5:
        func_00356410(c);
        break;
    case 6:
        func_00356750(c);
        break;
    case 7:
        func_00356860(c);
        break;
    case 8:
        func_003569A0(c);
        break;
    case 9:
        func_00356B10(c);
        break;
    case 10:
        func_00356C30(c);
        break;
    }
    c->kind = 0xB;
    return 1;
}

/* 0x00356E40, 0xAC bytes, matching. Runs the next queued command; whether the queue is done. */
int func_00356E40(void)
{
    EvCmd *c;

    if (func_00356EF0() == 0)
        return 1;
    c = func_00356060((*g_007B6C20));
    if (c->kind >= 0xB)
        return 1;
    func_00356D50(c);
    c->kind = 0xB;
    (*g_007B6C20)++;
    if ((*g_007B6C20) >= (*g_007B6C21)) {
        (*g_007B6C21) = 0;
        return 1;
    }
    return 0;
}

/* 0x00356EF0, 0x10 bytes, matching. Whether commands are queued. */
int func_00356EF0(void)
{
    return (*g_007B6C21) > 0;
}

/* 0x00356F00, 0x14 bytes, matching. Drops the queued commands. */
void func_00356F00(void)
{
    (*g_007B6C20) = 0;
    (*g_007B6C21) = 0;
}

/* 0x00356F20, 0x4C bytes, matching. The first free slot (0x20 for none). */
u32 func_00356F20(void)
{
    EvCmd *c = func_00356060(0);
    u32 k;

    for (k = 0; k < 0x20; k++, c++) {
        if (c->kind >= 11)
            return k;
    }
    return 0x20;
}

/* 0x00356F70, 0x60 bytes, matching. Queues command `c`. */
void func_00356F70(EvCmd *c)
{
    u32 k = func_00356F20();

    if (k < 0x20) {
        func_00118AC0((unsigned int *)(func_00356060(k)), (unsigned char *)(c), 8);
        (*g_007B6C21)++;
    }
}

/* 0x00356FD0, 0x28 bytes, matching. Queues "look at unit `i`". */
void func_00356FD0(int i)
{
    EvCmd c;

    c.kind = 1;
    c.a = i;
    func_00356F70(&c);
}

/* 0x00357000, 0x68 bytes, matching. Queues "look at group `g`'s leader". */
void func_00357000(int g)
{
    func_00356FD0(UNIT_INDEX(PS2_LOADP(u8 *, g_00693970 + g * 0x68 + 0xE3E8)));
}

/* 0x00357070, 0x28 bytes, matching. Queues "look at base `b`". */
void func_00357070(int b)
{
    EvCmd c;

    c.kind = 2;
    c.a = b;
    func_00356F70(&c);
}

/* 0x003570A0, 0x30 bytes, matching. Queues scenario call `k` (`a`, `b`). */
void func_003570A0(int k, int a, int b)
{
    EvCmd c;

    c.kind = 5;
    c.a = k;
    c.b = a;
    c.c = b;
    func_00356F70(&c);
}

/* 0x003570D0, 0x40 bytes, matching. Queues battle message `k` with subjects (`ka`, `a`) and (`kb`, `b`). */
void func_003570D0(int k, int ka, int a, int kb, int b)
{
    EvCmd c;

    c.b = a;
    c.c = b;
    c.kind = 6;
    c.a = kb << 0xB | (k | ka << 8);
    func_00356F70(&c);
}

/* 0x00357110, 0x28 bytes, matching. */
void func_00357110(int k)
{
    func_003570D0(k, 6, 0, 6, 0);
}

/* 0x00357140, 0x28 bytes, matching. */
void func_00357140(int k, int a)
{
    func_003570D0(k, 0, a, 6, 0);
}

/* 0x00357170, 0x28 bytes, matching. */
void func_00357170(int k, int a)
{
    func_003570D0(k, 1, a, 6, 0);
}

/* 0x003571A0, 0x2C bytes, matching. */
void func_003571A0(int k, int a, int b)
{
    func_003570D0(k, 1, a, 1, b);
}

/* 0x003571D0, 0x28 bytes, matching. */
void func_003571D0(int k, int a)
{
    func_003570D0(k, 2, a, 6, 0);
}

/* 0x00357200, 0x28 bytes, matching. */
void func_00357200(int k, int a)
{
    func_003570D0(k, 3, a, 6, 0);
}

/* 0x00357230, 0x2C bytes, matching. */
void func_00357230(int k, int a, int b)
{
    func_003570D0(k, 4, a, 4, b);
}

/* 0x00357260, 0x2C bytes, matching. */
void func_00357260(int k, int a, int b)
{
    func_003570D0(k, 5, a, 5, b);
}

/* 0x00357290, 0x2C bytes, matching. */
void func_00357290(int k, int a, int b)
{
    func_003570D0(k, 1, a, 2, b);
}

/* 0x003572C0, 0x48 bytes, matching. Queues battle message `k` in window `w`. */
void func_003572C0(int k, int w, int ka, int a, int kb, int b)
{
    EvCmd c;

    c.b = a;
    c.c = b;
    c.kind = 7;
    c.a = w << 0xE | (kb << 0xB | (k | ka << 8));
    func_00356F70(&c);
}

/* 0x00357310, 0x28 bytes, matching. */
void func_00357310(int k, int w)
{
    func_003572C0(k, w, 6, 0, 6, 0);
}

/* 0x00357340, 0x28 bytes, matching. */
void func_00357340(int k, int w, int a)
{
    func_003572C0(k, w, 1, a, 6, 0);
}

/* 0x00357370, 0x28 bytes, matching. */
void func_00357370(int k, int w, int a)
{
    func_003572C0(k, w, 5, a, 6, 0);
}

/* 0x003573A0, 0x78 bytes, matching. Queues officer line `k` by unit `i` (`side` 2: the unit's side). */
void func_003573A0(int k, int i, int fl, int side, int e)
{
    EvCmd c;

    if (side == 2) {
        u8 *u = UNIT(i);
        if (u[0x79] == 0)
            side = 0;
        else
            side = 1;
    }
    c.a = k;
    c.kind = 8;
    c.b = i;
    c.c = e << 3 | (fl | side << 2);
    func_00356F70(&c);
}

/* 0x00357420, 0x68 bytes, matching. The same by group `g`'s leader. */
void func_00357420(int k, int g, int fl, int side, int e)
{
    func_003573A0(k, UNIT_INDEX(PS2_LOADP(u8 *, g_00693970 + g * 0x68 + 0xE3E8)), fl, side, e);
}

/* 0x00357490, 0x44 bytes, matching. Queues line `k` of table 0x005BA7B4 by officer `o`. */
void func_00357490(int k, int o, int s, int side, int e)
{
    EvCmd c;

    c.b = o | s << 0xE;
    c.c = side << 2 | e << 3;
    c.kind = 9;
    c.a = k;
    func_00356F70(&c);
}

/* 0x003574E0, 0x84 bytes, matching. The same by unit `i`'s officer. */
void func_003574E0(int k, int i, int side, int e)
{
    u8 *u = UNIT(i);
    u32 s = u[0x79];

    if (side == 2) {
        if (s == 0)
            side = 0;
        else
            side = 1;
    }
    func_00357490(k, (PS2_LOADP(u8 *, (u + 8)) - g_005BA6A0) / 0x2C, s, side, e);
}

/* 0x00357570, 0x44 bytes, matching. Queues line `k` of table 0x005BA7B8 by officer `o`. */
void func_00357570(int k, int o, int s, int side, int e)
{
    EvCmd c;

    c.b = o | s << 0xE;
    c.c = side << 2 | e << 3;
    c.kind = 10;
    c.a = k;
    func_00356F70(&c);
}

/* 0x003575C0, 0x84 bytes, matching. The same by unit `i`'s officer. */
void func_003575C0(int k, int i, int side, int e)
{
    u8 *u = UNIT(i);
    u32 s = u[0x79];

    if (side == 2) {
        if (s == 0)
            side = 0;
        else
            side = 1;
    }
    func_00357570(k, (PS2_LOADP(u8 *, (u + 8)) - g_005BA6A0) / 0x2C, s, side, e);
}

/* 0x00357650, 0x68 bytes, matching. The same by group `g`'s leader. */
void func_00357650(int k, int g, int side, int e)
{
    func_003575C0(k, UNIT_INDEX(PS2_LOADP(u8 *, g_00693970 + g * 0x68 + 0xE3E8)), side, e);
}

/* 0x003576C0, 0xAC bytes, matching. Formats battle message `k` with two subjects into `out`. */
void func_003576C0(char *out, int k, u32 ka, u16 a, u32 kb, u16 b)
{
    u32 ca, cb;
    u8 f[344];
    char sa[32], sb[32];
    char fmt[256];

    func_00356450(ka, a, &ca, sa);
    func_00356450(kb, b, &cb, sb);
    func_0022F120(f, (unsigned char *)(fmt), g_005BA6BC + ((int *)(g_005BA6BC + 4))[k], ca, cb);
    func_001204B0(out, fmt, sa, sb);
}

/* The second queue (0x00357770-): 0x20 commands of 8 bytes at 0x007B6C30 (kind 0x31 = free). */

extern EvCmd g_007B6C30[0x20];
extern u8 g_00669D60[];                  /* the settings (+0x210: how the battle ended) */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)
#define BATTLE_END (*(int *)(g_00669D60 + 0x210))

EvCmd *func_003577E0(u32 k);

#pragma push
#pragma opt_unroll_loops on
/* 0x00357770, 0x58 bytes, matching. Empties the second queue. */
void func_00357770(void)
{
    u32 k;
    EvCmd *c = func_003577E0(0);

    for (k = 0; k < 0x20; k++, c++)
        c->kind = 0x31;
}
#pragma pop

/* 0x003577D0, 0x8 bytes, matching. */
void func_003577D0(void)
{
}

/* 0x003577E0, 0x2C bytes, matching. Its slot `k`. */
EvCmd *func_003577E0(u32 k)
{
    if (k >= 0x20)
        return 0;
    return &g_007B6C30[k];
}

/* 0x00357810, 0x38 bytes, matching. Loads it from a save image. */
u8 *func_00357810(u8 *p)
{
    func_00118AC0((unsigned int *)(g_007B6C30), p, 0x100);
    return p + 0x100;
}

/* 0x00357850, 0x34 bytes, matching. Saves it. */
u8 *func_00357850(u8 *p)
{
    func_00118AC0((unsigned int *)(p), (unsigned char *)(g_007B6C30), 0x100);
    return p + 0x100;
}

/* 0x00357890, 0x14C bytes, matching. Another active group of `g`'s side that func_0033CC20 accepts (one at
 * random among them), else 0. */
u8 **func_00357890(u8 **g)
{
    u8 side = PS2_LOADP(u8 *, g)[0x79];
    u32 k;
    u8 **best = 0;

    for (k = 0; k < 0x10; k++) {
        u8 **h = func_0033EF80(k);
        u32 f;
        int ok;

        if (h == g || (((u32 *)h)[0x19] & 1) == 0)
            continue;
        f = UNIT_FLAGS(PS2_LOADP(u8 *, h));
        if ((f & 0x30) != 0)
            continue;
        ok = (f & 1) != 0 && !(f & 0x8C40002);
        if (ok)
            ok = !(f & 4);
        if (ok && side == PS2_LOADP(u8 *, h)[0x79]
            && func_0033CC20(h, g) != 0 && (best == 0 || (RANDOM() & 0xFFFF) % 100 < 0x32))
            best = h;
    }
    return best;
}

/* 0x003579E0, 0x1C0 bytes, matching. Whether group `a` should give way to group `b` (when
 * func_0036D2E0: by the officers' relation, then their kinds; then by their ranks). */
int func_003579E0(u8 **a, u8 **b)
{
    if (func_0036D2E0() != 0) {
        int ia = func_0033BD10(a), ib = func_0033BD10(b);

        if (ia >= 0 && ia < 0x19 && ib >= 0 && ib < 0x19) {
            int r = func_002F9C90(ia, ib);

            if (r == 2)
                return 1;
            if (r == 3)
                return 0;
        }
        if (func_0033B3B0(b) != 0)
            return !(func_0033B3B0(a) != 0);
        if (func_0033B440(b) != 0 || func_0033B4E0(b) != 0)
            return !(func_0033B3B0(a) != 0 || func_0033B440(a) != 0 || func_0033B4E0(a) != 0);
        if (func_0033B3B0(a) != 0)
            return 0;
        if (func_0033B440(a) != 0 || func_0033B4E0(a) != 0)
            return func_0033B3B0(b);
    }
    if (func_0033B140(b) != 0)
        return 1;
    if (func_0033B140(a) != 0)
        return 0;
    return func_0033BA90(a) < func_0033BA90(b);
}

/* 0x00357BA0, 0x74 bytes, matching. Whether group `b` is far stronger than `a`. */
int func_00357BA0(u8 **a, u8 **b)
{
    if (func_0033BA90(a) + 10 < func_0033BA90(b))
        return 1;
    return func_0033B740(a) * 3 < func_0033B740(b);
}

/* 0x00357C20, 0x8 bytes, matching. */
void func_00357C20(void)
{
}

/* 0x00357C30, 0x5C bytes, matching. The battle ends (message 0x75 when won, else 0x77). */
void func_00357C30(int won)
{
    if (won != 0)
        func_00357110(0x75);
    else
        func_00357110(0x77);
    BATTLE_END = won != 0 ? 0 : 3;
}

/* 0x00357C90, 0x94 bytes, matching. The same with messages 0x73 / 0x74 (the player's group named). */
void func_00357C90(int won)
{
    if (won != 0) {
        func_00357110(0x73);
    } else {
        u8 **g = func_0033F110(0);

        func_00357170(0x74, ((u8 *)g - g_006A1D58[0]) / 0x68 & 0xFFFF);
    }
    BATTLE_END = won != 0 ? 0 : 3;
}

/* 0x00357D30, 0x94 bytes, matching. The same (a second ending kind). */
void func_00357D30(int won)
{
    if (won != 0) {
        func_00357110(0x73);
    } else {
        u8 **g = func_0033F110(0);

        func_00357170(0x74, ((u8 *)g - g_006A1D58[0]) / 0x68 & 0xFFFF);
    }
    BATTLE_END = won != 0 ? 0 : 3;
}

/* 0x00357DD0, 0x94 bytes, matching. The same with messages 0x78 / 0x79 (ending 4). */
void func_00357DD0(int won)
{
    if (won != 0) {
        func_00357110(0x78);
    } else {
        u8 **g = func_0033F110(0);

        func_00357170(0x79, ((u8 *)g - g_006A1D58[0]) / 0x68 & 0xFFFF);
    }
    BATTLE_END = won != 0 ? 0 : 4;
}

/* 0x00357E70, 0x88 bytes, matching. An ending command: kind `a` (0-3), result `b`. */
void func_00357E70(EvCmd *c)
{
    int v = c->b;
    int k = c->a;

    switch (k) {
    case 0:
        func_00357C30(v);
        break;
    case 1:
        func_00357C90(v);
        break;
    case 2:
        func_00357D30(v);
        break;
    case 3:
        func_00357DD0(v);
        break;
    }
}

/* 0x00357F00, 0x118 bytes, matching. Now and then (30% below 50, 10% below 100 of the player's strength)
 * group `g`'s leader comments on meeting player `p` (lines 0x59 / 0x5A). */
void func_00357F00(int p, u8 **g)
{
    u32 m = 0x5C;
    u32 chance;
    u8 **pg = func_0035DD10(p);
    u32 v;

    chance = 0;
    v = func_0033B740(pg);

    if (v < 0x32)
        chance = 0x1E;
    else if (v < 100)
        chance = 10;
    if ((RANDOM() & 0xFFFF) % 100 < chance)
        m = func_003579E0(g, pg) != 0 ? 0x59 : 0x5A;
    if (m < 0x5C)
        func_00357420(m, ((u8 *)g - g_006A1D58[0]) / 0x68, 0, 2, 0);
}

extern int g_00669F9C[];                 /* the battle's frame counter */

#define GROUP(i) ((u8 **)(g_00693970 + (i) * 0x68 + 0xE3E8))
#define GROUP_INDEX(g) (((u8 *)(g) - g_006A1D58[0]) / 0x68)
#define SIDE_STATE(s) (g_00693970 + 0x16C84 + (s) * 0x10)

/* Whether unit `u` is active (in use, not down or leaving, without flag 4). */
static inline int unit_active(u8 *u)
{
    u32 f = UNIT_FLAGS(u);
    int ok2 = 0, ok = 0;

    if (f & 1)
        if ((f & 0x8C40002) ? 0 : 1)
            ok = 1;
    if (ok)
        if ((f & 4) ? 0 : 1)
            ok2 = 1;
    return ok2;
}

#define UNIT_ACTIVE(u) unit_active(u)
/* The same written as one expression (some callers test it this way). */
#define UNIT_ACTIVE_X(u) ((UNIT_FLAGS(u) & 1) != 0 && (UNIT_FLAGS(u) & 0x8C40002) == 0 \
                          && (UNIT_FLAGS(u) & 4) == 0)

/* The game's random number as the original takes it (16 bits, masked). */
#define RANDOM16() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10) & 0xFFFF)

/* 0x00358020, 0x1B4 bytes, matching. Player `p` meets side 1's group `g`: its leader's greeting (0xB, or
 * 0xB-0xD for officer kinds 0x1C-0x21), then the player's group comments (0x30, 0x38-0x3A). */
void func_00358020(int p, u8 **g)
{
    int line;
    u32 pg;
    int gi;
    u32 kind;
    u32 m;

    pg = (u16)func_0035DCB0(p);
    gi = GROUP_INDEX(g);
    line = 0xB;
    kind = func_0033BFD0(g);
    if (kind > 0x21)
        kind -= 9;
    if (kind < 0x1C) {
    } else if (kind < 0x22) {
        line = RANDOM16() % 3 + 0xB;
    }
    func_00357420(line, gi, 0, 2, 0);
    m = 0x5C;
    if (func_0033B150(g) != 0)
        m = 0x30;
    else if (func_0033CD90(g) == 0)
        m = RANDOM16() % 100 < 0x32 ? 0x38 : 0x39;
    else if (func_00357BA0(func_0035DD10(p), g) != 0)
        m = 0x3A;
    if (m < 0x5C)
        func_00357420(m, pg, 0, 2, 0);
}

/* 0x003581E0, 0xC8 bytes, matching. Command: player `a` meets group `b` (when active). */
void func_003581E0(EvCmd *c)
{
    u32 b = c->b, a = c->a;
    u8 **g = GROUP(b), *u = PS2_LOADP(u8 *, g);

    if (!UNIT_ACTIVE(u))
        return;
    if (u[0x79] == 0)
        func_00357F00(a, g);
    else
        func_00358020(a, g);
}

/* 0x003582B0, 0xD4 bytes, matching. The message after group `g` beat group `h` (0x1D / 0x1E, or 0x1F
 * naming both). */
void func_003582B0(u8 **g, u8 **h)
{
    u32 gi = GROUP_INDEX(g), hi = GROUP_INDEX(h);

    if (func_0033B050(g) != 0) {
        func_003571A0(0x1F, gi & 0xFFFF, hi & 0xFFFF);
        return;
    }
    if (func_0033B090(g) == 0)
        return;
    if (PS2_LOADP(u8 *, g)[0x79] == 0)
        func_00357170(0x1D, hi & 0xFFFF);
    else
        func_00357170(0x1E, hi & 0xFFFF);
}

/* 0x00358390, 0xCC bytes, matching. Another group of `g`'s side comments on its defeat (0x41 / 0x42). */
void func_00358390(u8 **g)
{
    u8 **h = func_00357890(g);

    if (h == 0)
        return;
    if (func_003579E0(h, g) != 0)
        func_00357420(0x41, GROUP_INDEX(h), 1, 2, 0);
    else
        func_00357420(0x42, GROUP_INDEX(h), 1, 2, 0);
}

/* 0x00358460, 0x26C bytes, matching. Command: group `a` defeated group `b`'s leader. */
void func_00358460(EvCmd *c)
{
    u32 ai = c->a, bi = c->b;
    u8 **g = GROUP(ai), **h = GROUP(bi);
    u8 *gu = PS2_LOADP(u8 *, g), *hu = PS2_LOADP(u8 *, h);
    u8 **by = func_0033D0B0(h);

    if (PS2_LOADP(u8 *, h)[0x79] == 1) {
        func_00357420(0x22, bi, 3, 2, 0);
        if (func_0033B050(g) != 0 && (UNIT_FLAGS(gu) & 0x20000) != 0)
            func_00357420(0, ai, 1, 2, 0);
    } else if ((UNIT_FLAGS(hu) & 0x20000) != 0) {
        if (func_003579E0(h, by) != 0)
            func_00357420(0x29, bi, 3, 2, 0);
        else
            func_00357420(0x2A, bi, 3, 2, 0);
    } else {
        func_00357420(0x27, bi, 3, 2, 0);
    }
    func_00357000(ai);
    func_003582B0(g, h);
    if (func_0033B150(h) == 0) {
        if (PS2_LOADP(u8 *, h)[0x79] == 0)
            func_00357170(0x71, GROUP_INDEX(h) & 0xFFFF);
        else
            func_00357170(0x83, GROUP_INDEX(h) & 0xFFFF);
    }
    if (func_0033B150(h) == 0 && (UNIT_FLAGS(PS2_LOADP(u8 *, g)) & 0x30) != 0)
        func_00358390(g);
}

/* 0x003586D0, 0x1A8 bytes, matching. Command: group `a`'s leader withdrew from group `b`. */
void func_003586D0(EvCmd *c)
{
    u32 ai = c->a, bi = c->b;
    u8 **g = GROUP(ai), **h = GROUP(bi), *gu = PS2_LOADP(u8 *, g);

    if (gu[0x79] == 0) {
        func_00357420(0x28, bi, 3, 2, 0);
        if (func_0033B050(g) != 0 && (UNIT_FLAGS(gu) & 0x20000) != 0)
            func_00357420(0x23, ai, 1, 2, 0);
    }
    func_00357000(ai);
    func_003582B0(g, h);
    if (PS2_LOADP(u8 *, g)[0x79] == 0)
        func_00357170(0x7A, GROUP_INDEX(h) & 0xFFFF);
    else
        func_00357170(0x7B, GROUP_INDEX(h) & 0xFFFF);
    if (func_0033B150(h) == 0 && (UNIT_FLAGS(PS2_LOADP(u8 *, g)) & 0x30) != 0)
        func_00358390(g);
}

/* 0x00358880, 0x88 bytes, matching. Side `side`'s commander group when active, else 0. */
u8 **func_00358880(int side)
{
    u8 **g = func_0033F110(side);

    if (!UNIT_ACTIVE(PS2_LOADP(u8 *, g)))
        return 0;
    return g;
}

/* 0x00358910, 0x248 bytes, matching. Command: unit `c` took base `a` (how: byte `b`, 0-3). */
void func_00358910(EvCmd *c)
{
    int b;
    int how;
    int ui;
    u8 *u;
    u8 **g;
    u32 m;

    ui = c->c;
    b = c->a;
    how = *(u8 *)&c->b;
    u = UNIT(ui);
    g = (u8 **)func_0034A740(u);

    if ((UNIT_FLAGS(u) & 0x30) != 0)
        func_003573A0(0x24, ui, 0, 2, 0);
    func_00357070(b);
    m = 0xC3;
    switch (how) {
    case 0: m = 0x1B; break;
    case 1: m = 0x1C; break;
    case 3: m = 0x1A; break;
    }
    if (m < 0xC3)
        func_00357140(m, (u16)ui);
    if (how == 1) {
        u8 **h;

        if ((UNIT_FLAGS(u) & 0x30) != 0) {
            h = func_00357890(g);
            if (h != 0) {
                if (func_003579E0(h, g) != 0)
                    func_00357420(0x25, GROUP_INDEX(h) & 0xFFFF, 1, 2, 0);
                else
                    func_00357420(0x26, GROUP_INDEX(h) & 0xFFFF, 1, 2, 0);
            }
        }
        h = func_00358880(how);
        if (h != 0 && (RANDOM() & 0xFFFF) % 100 < 0x1E)
            func_00357420(0x2B, GROUP_INDEX(h), 3, 2, 0);
    }
}

/* 0x00358B60, 0xD4 bytes, matching. Command: group `a` was beaten (when still active). */
void func_00358B60(EvCmd *c)
{
    int ai = c->a;

    if (!UNIT_ACTIVE(PS2_LOADP(u8 *, GROUP(ai))))
        return;
    func_00357420(4, ai, 0, 2, 0);
    func_00357000(ai);
    func_00357170(0x72, (u16)ai);
}

/* 0x00358C40, 0x164 bytes, matching. Command: group `a` attacks group `b` of the other side. */
void func_00358C40(EvCmd *c)
{
#ifndef SW2E_PC
    void func_003571A0(int, u16, u16);
#endif
    int ai = c->a, bi = c->b;
    u8 **h = GROUP(bi);
    u8 *gu = PS2_LOADP(u8 *, GROUP(ai)), *hu;

    if (!(UNIT_ACTIVE(gu) && (hu = PS2_LOADP(u8 *, h), UNIT_ACTIVE(hu))))
        return;
    if (gu[0x79] != hu[0x79]) {
        func_00357000(ai);
        func_003571A0(0x14, ai, bi);
    }
}

/* 0x00358DB0, 0x5C bytes, matching. Command: group `a` (`b`: 0x15 / 0x16). */
void func_00358DB0(EvCmd *c)
{
    int ai = c->a;
    int v = c->b;

    func_00357000(ai);
    if (v != 0)
        func_00357170(0x15, (u16)ai);
    else
        func_00357170(0x16, (u16)ai);
}

/* 0x00358E10, 0x40 bytes, matching. Command: side `a` (`b`: 0x17 / 0x18). */
void func_00358E10(EvCmd *c)
{
    int a = c->a;

    if (c->b != 0)
        func_003571D0(0x17, (u16)a);
    else
        func_003571D0(0x18, (u16)a);
}

/* 0x00358E50, 0xB8 bytes, matching. Side `side`'s first hidden reserve group (6-8) still waiting. */
u8 **func_00358E50(int side)
{
    u8 **g;
    u32 k;

    if ((u32)side >= 2)
        return 0;
    for (k = 6; k <= 8; k++) {
        g = func_0033EF80(side * 8 + k);
        if ((((u32 *)g)[0x19] & 1) != 0 && (UNIT_FLAGS(PS2_LOADP(u8 *, g)) & 0x40000) != 0
            && func_00362F40(side, k) == 0)
            return g;
    }
    return 0;
}

/* 0x00358F10, 0xB8 bytes, matching. Command: side `a`'s reserve arrives at its base (0x21 / 0x22). */
void func_00358F10(EvCmd *c)
{
    u32 s = c->a;
    u32 b = func_0035F520(s);
    u8 **g = func_00358E50(s);

    if (g == 0 || s >= 2 || b >= 0x14)
        return;
    func_00357070(b);
    func_00357170(0x21, GROUP_INDEX(g) & 0xFFFF);
    func_003571D0(0x22, (u16)s);
}

/* 0x00358FD0, 0x19C bytes, matching. Command: side `a`'s hidden groups (6-7) set out for its
 * reserve base (func_0035F520 below 0x14), else for its main base. */
void func_00358FD0(EvCmd *c)
{
    u32 s = c->a, k, b;
    u8 cell[4];

    b = func_0035F520(s);
    if (b >= 0x14)
        b = func_0035F200(s);
    func_0034ED90((u8 *)PS2_PTR(func_0034EC80(b)), cell);
    for (k = 6; k < 8; k++) {
        u8 **g = func_0033EF80(s * 8 + k);

        if ((((u32 *)g)[0x19] & 1) != 0 && (UNIT_FLAGS(PS2_LOADP(u8 *, g)) & 0x40000) != 0
            && func_00362F40(s, k) == 0) {
            func_0033DDC0(g, cell);
            if (s == func_0035F0C0())
                func_00357420(0x2D, GROUP_INDEX(g), 0, 2, 0);
            else
                func_00357420(0x2C, GROUP_INDEX(g), 0, 2, 0);
            func_00357000(GROUP_INDEX(g));
            func_00357170(0x25, GROUP_INDEX(g) & 0xFFFF);
        }
    }
}

/* 0x00359170, 0x80 bytes, matching. Command: side `a`'s reserve is ready (0x23 / 0x24). */
void func_00359170(EvCmd *c)
{
    int s = c->a;
    u8 **g = func_00358E50(s);

    if (g == 0)
        return;
    if (s == 0)
        func_00357110(0x23);
    else
        func_00357170(0x24, GROUP_INDEX(g) & 0xFFFF);
}

/* 0x003591F0, 0x154 bytes, matching. Command: group `a` turns against its side. */
void func_003591F0(EvCmd *c)
{
    u32 ai = c->a;
    u8 **g;
    int side;
    u32 i;

    if (ai >= 0x47)
        return;
    g = GROUP(ai);
    if (g == 0 || (((u32 *)g)[0x19] & 1) == 0)
        return;
    if (!UNIT_ACTIVE(PS2_LOADP(u8 *, g)))
        return;
    side = PS2_LOADP(u8 *, g)[0x79];
    func_0033F110(side);
    func_0033DF10(g, func_0035D5A0(side));
    i = GROUP_INDEX(g);
    func_00357420(0x2F, i, 0, 2, 0);
    func_00357000(i);
    func_00357290(0x5E, (u16)i, (u16)side);
}

/* 0x00359350, 0x264 bytes, matching. Command: side `a`'s reinforcements (when none, a wait of
 * frames/3000 + 1-3). */
void func_00359350(EvCmd *c)
{
    u32 s = c->a, k;
    u8 **g;

    if (s >= 2)
        return;
    if (func_00361540(s) == 0) {
#ifdef SW2E_PC
        k = g_00669F9C[0] / 3000;
        func_0035F560(s, k + RANDOM16() % 3 + 1);
#else
        /* the original reuses g's register for the minutes */
        g = (u8 **)(g_00669F9C[0] / 3000);
        func_0035F560(s, (int)g + RANDOM16() % 3 + 1);
#endif
        return;
    }
    g = func_0033F0C0(s, 0);
    if (s == func_0035F0C0())
        func_00357650(1, ((u8 *)(g) - (g_00693970 + 0xE3E8)) / 0x68, 2, 0);
    else
        func_00357650(0, ((u8 *)(g) - (g_00693970 + 0xE3E8)) / 0x68, 2, 0);
    for (k = 0; k < 3; k++) {
        u8 **h = func_0033F0C0(s, k);

        if (UNIT_ACTIVE(PS2_LOADP(u8 *, h)))
            func_00357000(((u8 *)(h) - (g_00693970 + 0xE3E8)) / 0x68);
    }
    if (func_0036F390(s, 4) != 0)
        func_00357170(0x20, ((u8 *)(func_0033F110(s)) - (g_00693970 + 0xE3E8)) / 0x68 & 0xFFFF);
}

/* 0x003595C0, 0xA4 bytes, matching. Side 1's commander heads for its main base. */
void func_003595C0(void)
{
    u8 **g = func_0033F110(1);
    u8 cell[4];
    u32 i;

    func_0034ED90((u8 *)PS2_PTR(func_0034EC80(func_0035F200(1))), cell);
    func_0033DDC0(g, cell);
    i = GROUP_INDEX(g);
    func_00357420(0x2E, i, 0, 2, 0);
    func_00357000(i);
    func_00357170(0x68, i & 0xFFFF);
}

/* 0x00359670, 0x6C bytes, matching. Command: player `a` fell (battle lost). */
void func_00359670(EvCmd *c)
{
    u8 **g = func_0035DD10(c->a);

    func_00357420(0x1D, GROUP_INDEX(g) & 0xFFFF, 3, 2, 0);
    BATTLE_END = 3;
}

/* 0x003596E0, 0x134 bytes, matching. Command: group `a`'s side gets order `b` (0-3; lines 0x1E-0x21). */
void func_003596E0(EvCmd *c)
{
    int i = c->a;
    u32 v = c->b;
    u8 **g = GROUP(i), *st;
    u32 m;

    if (g == 0)
        return;
    st = SIDE_STATE(PS2_LOADP(u8 *, g)[0x79]);
    if (st == 0)
        return;
    m = 0x5C;
    switch (v) {
    case 0:
        func_0034B5D0(st, 0, 0xFF);
        m = 0x1E;
        break;
    case 1:
        func_0034B5D0(st, 1, 0xFF);
        m = 0x1F;
        break;
    case 2:
        func_0034B5D0(st, 2, i);     /* the original passes the group index here */
        m = 0x20;
        break;
    case 3:
        func_0034B5D0(st, 3, 0xFF);
        m = 0x21;
        break;
    }
    if (m < 0x5C)
        func_00357420(m, GROUP_INDEX(g), 0, 2, 0);
}

/* 0x00359820, 0x104 bytes, matching. Whether group `g` is active (and group `h` too when given). */
static int func_00359820(u8 **g, u8 **h)
{
    if (g == 0 || (((u32 *)g)[0x19] & 1) == 0)
        return 0;
    if (!unit_active(PS2_LOADP(u8 *, g)))
        return 0;
    if (h != 0 && !unit_active(PS2_LOADP(u8 *, h)))
        return 0;
    return 1;
}

/* 0x00359930, 0xB0 bytes, matching. Command: group `a` (in state 2) gets order 0 (lines 0x55, 0x5F). */
void func_00359930(EvCmd *c)
{
    int i = c->a;
    u8 **g = GROUP(i);

    if (func_00359820(g, 0) != 0 && PS2_LOADP(u8 *, g)[0x7A] == 2) {
        func_003701E0(i, 0, 1, 0xFF);
        func_00357420(0x55, i, 0, 2, 0);
        func_00357000(i);
        func_00357170(0x5F, (u16)i);
    }
}

/* 0x003599E0, 0xB0 bytes, matching. The same with order 1 (lines 0x53, 0x60). */
void func_003599E0(EvCmd *c)
{
    int i = c->a;
    u8 **g = GROUP(i);

    if (func_00359820(g, 0) != 0 && PS2_LOADP(u8 *, g)[0x7A] == 2) {
        func_003701E0(i, 1, 1, 0xFF);
        func_00357420(0x53, i, 0, 2, 0);
        func_00357000(i);
        func_00357170(0x60, (u16)i);
    }
}

/* The battle officers (0x8F records of 0xC0 bytes at 0x00693970 + 0x100C0): +0x10 its unit,
 * +0x14 its model, +0x80 / +0x82 / +0x84 most life, life, highest life, +0xB8 flags. */
#define OFFICER(k) (g_00693970 + 0x100C0 + (k) * 0xC0)

#ifdef SW2E_PC
extern void (*g_00415720[10])(int side, u32 g);   /* order replies, by order 0x15-0x1E */
#else
typedef struct { float w[10]; } OrderReplies;   /* (the original copies it as one block) */
extern OrderReplies g_00415720[];               /* order replies, by order 0x15-0x1E */
#endif
extern void (*g_00415750[10])(int won);           /* side order replies */
extern u32 g_00415780[4], g_00415790[3];

void func_0024D3A0(int kind, unsigned char *u, int sound);

/* 0x00359A90, 0x98 bytes, matching. The same with order 2 (lines 0x54, 0x61). */
void func_00359A90(EvCmd *c)
{
    int i = c->a;

    if (func_00359820(GROUP(i), 0) != 0) {
        func_003701E0(i, 2, 1, 0xFF);
        func_00357420(0x54, i, 0, 2, 0);
        func_00357000(i);
        func_00357170(0x61, (u16)i);
    }
}

/* 0x00359B30, 0x1D8 bytes, matching. Command: group `a` ordered to deal with group `b` (`c`: 0 attack, else
 * help) when `b`'s strength is above 70. */
void func_00359B30(EvCmd *c)
{
#ifndef SW2E_PC
    void func_00357170(int, u16);
    void func_003571A0(int, u16, u16);
#endif
    int ai = c->a, bi = c->b;
    int how = c->c;
    u8 **h = GROUP(bi);

    if (func_00359820(GROUP(ai), h) == 0)
        return;
    if (func_00338410(GROUP_INDEX(h))[0x2A] < 0x47u)
        return;
    func_003701E0(ai, 3, how, bi);
    func_00357420(0x56, ai, 0, 2, 0);
    if (how != 0)
        func_00357420(0x57, bi, 2, 2, 0);
    else
        func_00357420(0x58, bi, 0, 2, 0);
    func_00357000(ai);
    func_00357170(0x62, ai);
    if (how != 0) {
        if (PS2_LOADP(u8 *, h)[0x79] == 1)
            func_00357170(99, bi);
        else
            func_00357170(0x86, bi);
    } else if (PS2_LOADP(u8 *, h)[0x79] == 1) {
        func_003571A0(100, ai, bi);
    } else {
        func_003571A0(0x87, ai, bi);
    }
}

/* 0x00359D10-0x0035A060: the order replies (by side 0 / 1). */
/* 0x00359D10, 0x5C bytes, matching. */
void func_00359D10(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x26, (u16)g);
    else
        func_00357170(0x27, (u16)g);
}

/* 0x00359D70, 0x5C bytes, matching. */
void func_00359D70(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x28, (u16)g);
    else
        func_00357170(0x29, (u16)g);
}

/* 0x00359DD0, 0x5C bytes, matching. */
void func_00359DD0(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x2A, (u16)g);
    else
        func_00357170(0x2B, (u16)g);
}

/* 0x00359E30, 0x5C bytes, matching. */
void func_00359E30(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x2C, (u16)g);
    else
        func_00357170(0x84, (u16)g);
}

/* 0x00359E90, 0x5C bytes, matching. */
void func_00359E90(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x2D, (u16)g);
    else
        func_00357170(0x85, (u16)g);
}

/* 0x00359EF0, 0x5C bytes, matching. */
void func_00359EF0(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x2E, (u16)g);
    else
        func_00357170(0x2F, (u16)g);
}

/* 0x00359F50, 0x5C bytes, matching. */
void func_00359F50(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x32, (u16)g);
    else
        func_00357170(0x33, (u16)g);
}

/* 0x00359FB0, 0x5C bytes, matching. */
void func_00359FB0(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x30, (u16)g);
    else
        func_00357170(0x31, (u16)g);
}

/* 0x0035A010, 0x48 bytes, matching. */
void func_0035A010(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357110(0x34);
    else
        func_00357110(0x7D);
}

/* 0x0035A060, 0x5C bytes, matching. */
void func_0035A060(int side, u32 g)
{
    func_00357000(g);
    if (side == 0)
        func_00357170(0x7F, (u16)g);
    else
        func_00357170(0x80, (u16)g);
}

/* 0x0035A0C0, 0x1D0 bytes. Command: side `a` gives order `b` to its group `c` (refused when the
 * group is not active or not of that side). */
void func_0035A0C0(EvCmd *c)
{
#ifdef SW2E_PC
    void (*t[10])(int, u32);
#else
    OrderReplies t;
#endif
    u32 s = c->a, o = c->b, gi = c->c, k;
    u8 *u;
    u16 w;

#ifdef SW2E_PC
    for (k = 0; k < 10; k++)
        t[k] = g_00415720[k];
#else
    t = g_00415720[0];
#endif
    u = PS2_LOADP(u8 *, GROUP(gi));
    if (!UNIT_ACTIVE(u) || s != u[0x79]) {
        func_0036DF30(s, o);
        return;
    }
    w = 0;
    w |= (u16)s;
    w |= (u16)(o << 4);
    w |= (u16)(gi << 8);
    func_003570A0(0, w, 0);
    func_00357420(0x52, gi, 0, 2, 0);
#ifdef SW2E_PC
    t[func_0036DD30(s, o) - 0x15](s, gi);
#else
    ((void (**)(int, u32))&t)[func_0036DD30(s, o) - 0x15](s, gi);
#endif
}

/* 0x0035A290, 0x30 bytes, matching. The side order replies. */
void func_0035A290(int won)
{
    if (won == 0)
        func_00357110(0x48);
    else
        func_00357110(0x47);
}

/* 0x0035A2C0, 0x8 bytes, matching. */
void func_0035A2C0(int won)
{
}

/* 0x0035A2D0, 0x8 bytes, matching. */
void func_0035A2D0(int won)
{
}

/* 0x0035A2E0, 0x8 bytes, matching. */
void func_0035A2E0(int won)
{
}

/* 0x0035A2F0, 0x8 bytes, matching. */
void func_0035A2F0(int won)
{
}

/* 0x0035A300, 0x8 bytes, matching. */
void func_0035A300(int won)
{
}

/* 0x0035A310, 0x8 bytes, matching. */
void func_0035A310(int won)
{
}

/* 0x0035A320, 0x30 bytes, matching. */
void func_0035A320(int won)
{
    if (won == 0)
        func_00357110(0x4A);
    else
        func_00357110(0x49);
}

/* 0x0035A350, 0x30 bytes, matching. */
void func_0035A350(int won)
{
    if (won == 0)
        func_00357110(0x4B);
    else
        func_00357110(0x7E);
}

/* 0x0035A380, 0x30 bytes, matching. */
void func_0035A380(int won)
{
    if (won == 0)
        func_00357110(0x81);
    else
        func_00357110(0x82);
}

/* 0x0035A3B0, 0xFC bytes, matching. Command: side `a` gives order `b` to the whole side. */
void func_0035A3B0(EvCmd *c)
{
#ifdef SW2E_PC
    void (*t[10])(int);
    u16 o = c->b;
    u16 s = c->a;
    u32 k;

    for (k = 0; k < 10; k++)
        t[k] = g_00415750[k];
    func_0036DD30(s, o);
    func_003570A0(1, s | o << 4, 0);
    t[func_0036DD30(s, o) - 0x15](s);
#else
    typedef struct { u32 f[10]; } Fn10;
    Fn10 t = *(Fn10 *)g_00415750;
    int o = c->b;
    int s = c->a;
    u16 w;

    func_0036DD30(s, o);
    w = 0;
    w |= s;
    w |= o << 4;
    func_003570A0(1, w, 0);
    ((void (*)(int))t.f[func_0036DD30(s, o) - 0x15])(s);
#endif
}

/* 0x0035A4B0, 0x168 bytes, matching. Command: group `a` reached situation `b` (1-5; lines 0x43-0x47,
 * messages 0x6D / 0x6E). */
void func_0035A4B0(EvCmd *c)
{
#ifndef SW2E_PC
    void func_00357170(int, u16);
#endif
    int i = c->a;
    u32 k = c->b;
    u8 *u = PS2_LOADP(u8 *, GROUP(i));
    u32 msg, m;

    if (!UNIT_ACTIVE(u))
        return;
    msg = 0xC3;
    m = 0x5C;
    switch (k) {
    case 1:
        m = 0x43;
        msg = 0x6D;
        break;
    case 3:
        m = 0x45;
        break;
    case 2:
        m = 0x44;
        msg = 0x6E;
        break;
    case 4:
        m = 0x46;
        break;
    case 5:
        m = 0x47;
        break;
    }
    if (m < 0x5C)
        func_00357420(m, i, 0, 2, 0);
    func_00357000(i);
    if (msg < 0xC3)
        func_00357170(msg, i);
}

/* 0x0035A620, 0x138 bytes, matching. The same for situations 6-7 (lines 0x48-0x49, messages 0x6F / 0x88). */
void func_0035A620(EvCmd *c)
{
#ifndef SW2E_PC
    void func_00357170(int, u16);
#endif
    int i = c->a;
    u32 k = c->b;
    u8 *u = PS2_LOADP(u8 *, GROUP(i));
    u32 msg, m;

    if (!UNIT_ACTIVE(u))
        return;
    msg = 0xC3;
    m = 0x5C;
    switch (k) {
    case 7:
        m = 0x48;
        break;
    case 6:
        m = 0x49;
        msg = u[0x79] == 0 ? 0x6F : 0x88;
        break;
    }
    if (m < 0x5C)
        func_00357420(m, i, 0, 2, 0);
    func_00357000(i);
    if (msg < 0xC3)
        func_00357170(msg, i);
}

/* 0x0035A760, 0xE4 bytes, matching. Command: a guard of base `a` speaks (one of four lines). */
void func_0035A760(EvCmd *c)
{
    U32x4 t;
    u8 *b, *u;
    u32 o;

    t = *(U32x4 *)g_00415780;
    b = (u8 *)PS2_PTR(func_0034EC80(c->a));
    o = func_0034EDB0(b);
    if (o < 2 && (u = (u8 *)PS2_PTR(func_00352850(b, o))) != 0)
        func_003574E0(t.v[RANDOM() & 3], UNIT_INDEX(u), 2, 0);
}

/* 0x0035A850, 0xB4 bytes, matching. Command: a guard of side `b`'s base `a` calls for help (line 4). */
void func_0035A850(EvCmd *c)
{
    int k = c->a, w = c->b;
    u8 *b = (u8 *)PS2_PTR(func_0034EC80(k)), *u;
    u32 o = func_0034EDB0(b);

    if (o < 2 && o == w && (u = (u8 *)PS2_PTR(func_00352850(b, o))) != 0) {
        func_00357070(k);
        func_003574E0(4, UNIT_INDEX(u), 2, 0);
    }
}

/* An officer's life (+0x80): the most, now, and the highest reached. */
typedef struct Life3 {
    short most;
    short now;
    short high;
} Life3;
/* `n` kept between 0 and `most`. */
static inline short life_clamp(short n, short most)
{
    return (most < n ? most : n) > 0 ? (most < n ? most : n) : 0;
}

/* 0x0035A910, 0x200 bytes, matching. Command: base `a`'s guard heals its side's officers at the base by
 * half their most life (line 5). */
void func_0035A910(EvCmd *c)
{
    u32 o;
    u8 *u;
    u8 *r;
    u32 k;
    u8 *b;

    b = (u8 *)PS2_PTR(func_0034EC80(c->a));
    o = func_0034EDB0(b);
    if (o < 2 && (u = (u8 *)PS2_PTR(func_00352850(b, o))) != 0) {
        func_003574E0(5, UNIT_INDEX(u), 2, 0);
        for (k = 0; k < 0x8F; k++) {
            r = OFFICER(k);
            if ((*(u32 *)(r + 0xB8) & 1) != 0 && (*(u32 *)(r + 0xB8) & 2) == 0 && PS2_LOADP(u8 *, r + 0x10) != 0
                && o == PS2_LOADP(u8 *, r + 0x10)[0x79] && func_003B0370(r, PS2_ADDR(b)) != 0) {
                Life3 *l = (Life3 *)(r + 0x80);
                int n;
                int gain;

                gain = l->most * 50 / 100;
                n = gain + l->now;
                n = n > 1 ? n : 1;
                n = l->most < n ? l->most : n;
                l->now = life_clamp(n, l->most);
                if (l->high < l->now)
                    l->high = l->now;
            }
        }
    }
}

/* Shows effect `kind` on base `b`'s officers of side `o` (the first with sound); uses the
 * caller's `k` and `first`. */
#define BASE_EFFECT(b, o, kind)                                                                 \
    do {                                                                                        \
        first = 1;                                                                              \
        for (k = 0; k < 0x8F; k++) {                                                            \
            u8 *r = OFFICER(k);                                                                 \
            u32 f = *(u32 *)(r + 0xB8);                                                         \
                                                                                                \
            if ((f & 1) != 0 && (f & 2) == 0 && PS2_LOADP(u8 *, (r + 0x10)) != 0                \
                && (o) == (PS2_LOADP(u8 *, (r + 0x10)))[0x79]                                   \
                && func_003B0370(r, PS2_ADDR(b)) != 0 && *(int *)(r + 0x14) != 0) {             \
                func_0024D3A0((kind), (unsigned char *)PS2_PTR(*(int *)(r + 0x14)), first);     \
                first = 0;                                                                      \
            }                                                                                   \
        }                                                                                       \
    } while (0)

/* 0x0035AB10, 0x14C bytes, matching. Command: base `a`'s guard boosts its side's officers (line 6,
 * effect 8). */
void func_0035AB10(EvCmd *c)
{
    u32 o;
    u8 *u;
    u32 k;
    u8 *b;
    int first;

    b = (u8 *)PS2_PTR(func_0034EC80(c->a));
    o = func_0034EDB0(b);
    if (o < 2 && (u = (u8 *)PS2_PTR(func_00352850(b, o))) != 0) {
        func_003574E0(6, UNIT_INDEX(u), 2, 0);
        BASE_EFFECT(b, o, 8);
    }
}

/* 0x0035AC60, 0x14C bytes, matching. The same with line 7, effect 9. */
void func_0035AC60(EvCmd *c)
{
    u32 o;
    u8 *u;
    u32 k;
    u8 *b;
    int first;

    b = (u8 *)PS2_PTR(func_0034EC80(c->a));
    o = func_0034EDB0(b);
    if (o < 2 && (u = (u8 *)PS2_PTR(func_00352850(b, o))) != 0) {
        func_003574E0(7, UNIT_INDEX(u), 2, 0);
        BASE_EFFECT(b, o, 9);
    }
}

/* 0x0035ADB0, 0xA4 bytes, matching. The battle's opening message (by battle kind) at the main base. */
void func_0035ADB0(void)
{
    int m;
    u32 b;

    switch (func_00362570()) {
    case 0:
    case 1:
        m = 0x65;
        b = func_0035F200(1);
        break;
    case 2:
    case 3:
        m = 0x66;
        b = func_0035F200(1);
        break;
    case 4:
    case 5:
        m = 0x67;
        b = func_0035F200(0);
        break;
    default:
        m = 0x66;
        b = func_0035F200(1);
        break;
    }
    func_00357070(b);
    func_00357110(m);
}

/* 0x0035AE60, 0x38 bytes, matching. The opening message with func_0036D310. */
void func_0035AE60(void)
{
    func_00357260(0x92, (u16)func_00361F50(), (u16)func_00361E90());
}

/* 0x0035AEA0, 0x3C bytes, matching. */
void func_0035AEA0(void)
{
    if (func_0036D310() != 0)
        func_0035AE60();
    else
        func_0035ADB0();
}

/* 0x0035AEE0, 0x84 bytes, matching. The player's opening line by side 0's strength. */
void func_0035AEE0(void)
{
    u32 v = func_003615C0(0);
    int m, how;

    if (v > 0x41) {
        m = 0x1A;
        how = 1;
    } else if (v > 0x23) {
        m = 0x1B;
        how = 0;
    } else {
        m = 0x1C;
        how = 3;
    }
    func_00357420(m, func_0035DCB0(0), how, 2, 0);
}

extern void (*g_004157A0[13])(u8 **g, u8 **h);   /* the group comments */
extern u32 g_004157E0[8], g_00415800[20];
extern u32 g_0045D078[2];                /* (small data) */
extern u8 g_005BC2A0[0x40][4];           /* the timers (flags, ?, id, ?) */
extern u8 g_005BA690[];                   /* the scenario object (its timers at +0x1C10 = 0x005BC2A0) */

#define SETTINGS_FLAGS (*(u32 *)(g_00669D60 + 0x200))
#define SETTINGS_B2 (g_00669D60[0x252])
#define SETTINGS_FA0 (*(int *)(g_00669D60 + 0x240))

u32 func_003F55E0(void);
u32 func_003F5600(void);

/* 0x0035AF70, 0xF0 bytes, matching. Side 0's first reserve announces itself (when waiting); with event
 * 0x14, a second line. */
void func_0035AF70(void)
{
    u8 **g = func_0033F020(0, 0);

    if ((((u32 *)g)[0x19] & 1) != 0)
        func_00357650(2, GROUP_INDEX(g), 2, 0);
    if (func_0036F390(0, 0x14) != 0) {
        U32x3 t;

        t = *(U32x3 *)g_00415790;
        func_00357570(3, t.v[(RANDOM() & 0xFFFF) % 3], 0, 0, 0);
    }
}

/* 0x0035B060, 0x128 bytes, matching. A side 0 group at side 0's main base speaks (0x31), then message 0x69
 * there. */
void func_0035B060(void)
{
    u8 *b = (u8 *)PS2_PTR(func_0034EC80(func_0035F200(0)));
    u8 **g = 0;
    int list[16];
    u32 n;

    n = func_0033F4D0(PS2_ADDR(b), 0, (unsigned int *)(list), 0x10);
    if (n != 0)
        g = GROUP(list[n != 0 ? RANDOM16() % n : 0]);
    if (g != 0)
        func_00357420(0x31, GROUP_INDEX(g), 3, 0, 0);
    func_00357070(func_0034ED40(b));
    func_00357110(0x69);
}

/* 0x0035B190, 0x3C bytes, matching. Message 0x6A at side 0's main base. */
void func_0035B190(void)
{
    func_00357070(func_0034ED40((u8 *)PS2_PTR(func_0034EC80(func_0035F200(0)))));
    func_00357110(0x6A);
}

/* 0x0035B1D0, 0x3C bytes, matching. Message 0x6B at side 1's main base. */
void func_0035B1D0(void)
{
    func_00357070(func_0034ED40((u8 *)PS2_PTR(func_0034EC80(func_0035F200(1)))));
    func_00357110(0x6B);
}

/* 0x0035B210-0x0035B9D0: group comments (`g` the speaker, `h` the other group). */
/* 0x0035B210, 0xFC bytes, matching. */
void func_0035B210(u8 **g, u8 **h)
{
    func_00357420(0x32, GROUP_INDEX(h), 0, 2, 0);
    if (func_003579E0(g, h) != 0)
        func_00357420(0x33, GROUP_INDEX(g), 0, 2, 0);
    else
        func_00357420(0x34, GROUP_INDEX(g), 0, 2, 0);
}

/* The same index, written from the game state base (the compiler keeps 0xE3E8 in a register). */
#define GROUP_INDEX2(g) (((u8 *)(g) - (g_00693970 + 0xE3E8)) / 0x68)

/* 0x0035B310, 0x108 bytes, matching. */
void func_0035B310(u8 **g, u8 **h)
{
    if (func_003579E0(g, h) != 0)
        func_00357420(0x4A, GROUP_INDEX2(g), 0, 2, 0);
    else
        func_00357420(0x4B, GROUP_INDEX2(g), 0, 2, 0);
    func_00357420(0x4E, GROUP_INDEX2(h), 0, 2, 0);
}

/* 0x0035B420, 0x164 bytes, matching. */
void func_0035B420(u8 **g, u8 **h)
{
    if (func_003579E0(g, h) != 0)
        func_00357420(0x4C, GROUP_INDEX2(g), 0, 2, 0);
    else
        func_00357420(0x4D, GROUP_INDEX2(g), 0, 2, 0);
    if (func_003579E0(h, g) != 0)
        func_00357420(0x33, GROUP_INDEX2(h), 0, 2, 0);
    else
        func_00357420(0x34, GROUP_INDEX2(h), 0, 2, 0);
}

/* 0x0035B590, 0x54 bytes, matching. */
void func_0035B590(u8 **g, u8 **h)
{
    func_00357420(0x4E, GROUP_INDEX(g), 0, 2, 0);
}

/* 0x0035B5F0, 0x54 bytes, matching. */
void func_0035B5F0(u8 **g, u8 **h)
{
    func_00357420(0x4F, GROUP_INDEX(g), 0, 2, 0);
}

/* 0x0035B650, 0x54 bytes, matching. */
void func_0035B650(u8 **g, u8 **h)
{
    func_00357420(0x50, GROUP_INDEX(g), 0, 2, 0);
}

/* 0x0035B6B0, 0xA0 bytes, matching. */
void func_0035B6B0(u8 **g, u8 **h)
{
    u32 i = GROUP_INDEX(g);

    func_00357420(0x51, i, 0, 2, 0);
    func_003571A0(0x70, i & 0xFFFF, GROUP_INDEX(h) & 0xFFFF);
}

/* 0x0035B750, 0x54 bytes, matching. */
void func_0035B750(u8 **g, u8 **h)
{
    func_00357420(0x37, GROUP_INDEX(g), 0, 2, 0);
}

/* 0x0035B7B0, 0x54 bytes, matching. */
void func_0035B7B0(u8 **g, u8 **h)
{
    func_00357420(0x35, GROUP_INDEX(g), 3, 2, 0);
}

/* 0x0035B810, 0x54 bytes, matching. */
void func_0035B810(u8 **g, u8 **h)
{
    func_00357420(0x36, GROUP_INDEX(g), 1, 2, 0);
}

/* 0x0035B870, 0xAC bytes, matching. */
void func_0035B870(u8 **g, u8 **h)
{
    if (func_003579E0(g, h) != 0)
        func_00357420(0x3D, GROUP_INDEX(g), 1, 2, 0);
    else
        func_00357420(0x3E, GROUP_INDEX(g), 1, 2, 0);
}

/* 0x0035B920, 0xAC bytes, matching. */
void func_0035B920(u8 **g, u8 **h)
{
    if (func_003579E0(g, h) != 0)
        func_00357420(0x3B, GROUP_INDEX(g), 0, 2, 0);
    else
        func_00357420(0x3C, GROUP_INDEX(g), 0, 2, 0);
}

/* 0x0035B9D0, 0x54 bytes, matching. */
void func_0035B9D0(u8 **g, u8 **h)
{
    func_00357420(0x40, GROUP_INDEX(g), 0, 2, 0);
}

#ifndef SW2E_PC
typedef struct { void (*f[13])(u8 **, u8 **); } CommentFns;
#endif

/* 0x0035BA30, 0xC4 bytes, matching. Command: group comment `a` by group `b` about group `c`. */
void func_0035BA30(EvCmd *c)
{
#ifndef SW2E_PC
    CommentFns t = *(CommentFns *)g_004157A0;
    u32 a = c->a;
    u32 b = c->b;
    u32 hi = c->c;

    if (a < 0xD) {
        u8 **g = GROUP(b);

        t.f[a](g, hi < 0x47 ? GROUP(hi) : 0);
    }
#else
    void (*t[13])(u8 **, u8 **);
    u16 hi = c->c;
    int k;

    for (k = 0; k < 13; k++)
        t[k] = g_004157A0[k];
    if (c->a < 0xD)
        t[c->a](GROUP(c->b), hi < 0x47 ? GROUP(hi) : 0);
#endif
}

/* 0x0035BB00, 0x34 bytes, matching. Message 0x89 with func_0036F900's value (below 0x1F). */
void func_0035BB00(void)
{
    u32 v = func_0036F900();

    if (v < 0x1F)
        func_00357200(0x89, v & 0xFFFF);
}

/* 0x0035BB40, 0x28 bytes, matching. */
void func_0035BB40(void)
{
    func_00357110(0x34);
    SETTINGS_B2 = 1;
}

/* 0x0035BB70, 0x38 bytes, matching. Adds 250 to the score (message 0x91). */
void func_0035BB70(void)
{
    SETTINGS_FA0 += 0xFA;
    func_00357260(0x91, 0x32, 5);
}

/* 0x0035BBB0, 0x1C bytes, matching. */
void func_0035BBB0(void)
{
    func_00357110(0x93);
}

/* 0x0035BBD0, 0x198 bytes, matching. Command: group `a`'s mission event (messages 0x9E-0xA1, then the
 * mission's own line). */
typedef struct { u32 v[8]; } Words8;

void func_0035BBD0(EvCmd *c)
{
    Words8 t = *(Words8 *)g_004157E0;
    int i = c->a;
    u32 k, m;
#ifndef SW2E_PC
    void func_00357170(int, u16);
    void func_00357340(int, int, u16);
    void func_00357370(int, int, u16);
#endif

    func_00357000(i);
    if ((PS2_LOADP(u8 *, GROUP(i)))[0x79] == 1) {
        func_00357170(0x9E, i);
        func_00357170(0x9F, i);
    } else {
        func_00357170(0xA0, i);
        func_00357170(0xA1, i);
    }
    k = func_003F55E0();
    if (k < 8) {
        m = t.v[k];
        switch (k) {
        case 0:
        case 1:
        case 3:
        case 4:
            func_00357370(m, 0, func_003F5600());
            break;
        case 5:
        case 6:
            func_00357340(m, 0, i);
            break;
        case 2:
        case 7:
            func_00357310(m, 0);
            break;
        }
    }
    func_003570A0(2, 1, 0);
}

/* 0x0035BD70, 0x190 bytes, matching. Command: group `a` changes sides (`b` won, else its side's view). */
void func_0035BD70(EvCmd *c)
{
    u32 i = c->a, won = c->b;
    u8 *u;
    u32 side;

    if (i >= 0x47)
        return;
    u = PS2_LOADP(u8 *, GROUP(i));
    side = u[0x79];
    if (!UNIT_ACTIVE(u))
        won = side == 0;
    if ((side == 1 && won != 0) || (side == 0 && won == 0)) {
        EvCmd d;

        d.kind = 0xD;
        d.a = i;
        func_003591F0(&d);
    }
    if (side == 1) {
        if (won != 0)
            func_00357340(0x8A, 1, (u16)i);
        else
            func_00357340(0x8B, 2, (u16)i);
    } else if (won != 0) {
        func_00357340(0x8C, 1, (u16)i);
    } else {
        func_00357340(0x8D, 2, (u16)i);
    }
    func_003F5610(won != 0 ? 3 : 4);
}

/* 0x0035BF00, 0x80 bytes, matching. Command: a mission result `a` (1-3; messages 0x8E-0x90). */
void func_0035BF00(EvCmd *c)
{
    int v = c->a;
    u32 m;

    if (func_003F5650() == 0)
        return;
    switch (v) {
    case 1:
        m = 0x90;
        break;
    case 2:
        m = 0x8F;
        break;
    case 3:
        m = 0x8E;
        break;
    default:
        return;
    }
    func_00357110(m);
}

/* 0x0035BF80, 0x78 bytes, matching. The score message (both sides' counts). */
void func_0035BF80(void)
{
    u32 a = func_003F6C10(0), b = func_003F6C10(1);
    int m;
    int r = func_003F7090(a, b);

    if (r >= 1)
        m = 0xBE;
    else if (r == 0)
        m = 0xBF;
    else
        m = 0xC0;
    func_00357230(m, a & 0xFFFF, b & 0xFFFF);
}

#pragma push
#pragma opt_common_subs off
/* 0x0035C000, 0x88 bytes, matching. Command: side `a` scores `b` (messages 0xAA-0xBD). */
void func_0035C000(EvCmd *c)
{
    int s = c->a;
    u32 k = c->b;
    u32 n = func_003F6CA0(s, k);

    if (n < 10) {
        func_003F74E0(s, k);
        func_00357110(s == 0 ? n * 2 + 0xAA : n * 2 + 0xAB);
        func_0035BF80();
    }
}
#pragma pop

/* 0x0035C090, 0x1C bytes, matching. */
void func_0035C090(void)
{
    func_0035BF80();
}

/* 0x0035C0B0, 0xA8 bytes, matching. Command: side `a` loses a point. */
void func_0035C0B0(EvCmd *c)
{
    typedef struct { U32x2 r[10]; } Pairs10;
    Pairs10 t;                            /* a copy of the table (10 pairs) */
    u16 s;
    u32 n;

    t = *(Pairs10 *)g_00415800;
    s = c->a;
    n = func_003F6C10(s);
    if (n < 10) {
        func_003F75F0(s);
        if (t.r[n].v[s] < 0xC3)
            func_00357110(t.r[n].v[s]);
        func_0035BF80();
    }
}

/* 0x0035C160, 0x60 bytes, matching. The same with a fixed message per side. */
void func_0035C160(EvCmd *c)
{
    U32x2 t;
    u16 s = c->a;

    t = *(U32x2 *)g_0045D078;
    func_003F75F0(s);
    if (t.v[s] < 0xC3)
        func_00357110(t.v[s]);
    func_0035BF80();
}

/* 0x0035C1C0, 0x34C bytes, matching. Runs a command of the second queue. */
int func_0035C1C0(EvCmd *c)
{
    switch (c->kind) {
    case 0: func_00357C20(); break;
    case 1: func_00357E70(c); break;
    case 2: func_003581E0(c); break;
    case 3: func_00358460(c); break;
    case 4: func_003586D0(c); break;
    case 5: func_00358910(c); break;
    case 6: func_00358B60(c); break;
    case 7: func_00358C40(c); break;
    case 8: func_00358DB0(c); break;
    case 9: func_00358E10(c); break;
    case 10: func_00358F10(c); break;
    case 0xB: func_00358FD0(c); break;
    case 0xC: func_00359170(c); break;
    case 0xD: func_003591F0(c); break;
    case 0xE: func_00359350(c); break;
    case 0xF: func_003595C0(); break;
    case 0x10: func_00359670(c); break;
    case 0x11: func_003596E0(c); break;
    case 0x12: func_00359930(c); break;
    case 0x13: func_003599E0(c); break;
    case 0x14: func_00359A90(c); break;
    case 0x15: func_00359B30(c); break;
    case 0x16: func_0035A0C0(c); break;
    case 0x17: func_0035A3B0(c); break;
    case 0x18: func_0035A4B0(c); break;
    case 0x19: func_0035A620(c); break;
    case 0x1B: func_0035A760(c); break;
    case 0x1C: func_0035A850(c); break;
    case 0x1D: func_0035A910(c); break;
    case 0x1E: func_0035AB10(c); break;
    case 0x1F: func_0035AC60(c); break;
    case 0x20: func_0035AEA0(); break;
    case 0x21: func_0035AEE0(); break;
    case 0x22: func_0035AF70(); break;
    case 0x23: func_0035B060(); break;
    case 0x24: func_0035B190(); break;
    case 0x25: func_0035B1D0(); break;
    case 0x1A: func_0035BA30(c); break;
    case 0x26: func_0035BB00(); break;
    case 0x27: func_0035BB40(); break;
    case 0x28: func_0035BB70(); break;
    case 0x29: func_0035BBB0(); break;
    case 0x2A: func_0035BBD0(c); break;
    case 0x2B: func_0035BD70(c); break;
    case 0x2C: func_0035BF00(c); break;
    case 0x2D: func_0035C000(c); break;
    case 0x2E: func_0035C090(); break;
    case 0x2F: func_0035C0B0(c); break;
    case 0x30: func_0035C160(c); break;
    }
    return 1;
}

/* 0x0035C510, 0x4C bytes, matching. The second queue's first free slot (0x20 for none). */
u32 func_0035C510(void)
{
    EvCmd *c = func_003577E0(0);
    u32 k;

    for (k = 0; k < 0x20; k++, c++) {
        if (c->kind >= 0x31)
            return k;
    }
    return 0x20;
}

/* 0x0035C560, 0x78 bytes, matching. Queues command `c` to run after `delay` (timer 0x32 + slot). */
void func_0035C560(EvCmd *c, int delay)
{
    u32 k = func_0035C510();

    if (k < 0x20) {
        func_00118AC0((unsigned int *)(func_003577E0(k)), (unsigned char *)(c), 8);
        func_00183410(1, k + 0x32, 3, delay, 0);
    }
}

/* 0x0035C5E0, 0x144 bytes, matching. Cancels the waiting commands that `test` (with `a`, `b`) picks. */
void func_0035C5E0(int (*test)(EvCmd *, int, int), int a, int b)
{
    u32 k;
    u32 j;
    u8 *p;
    EvCmd *c;

    if (test == 0)
        return;
    k = 0;
    do {
        p = g_005BA690 + k * 4 + 0x1C10;
        if ((p[0] & 1) == 0) {
            k++;
            continue;
        }
        if (p[2] < 0x32u) {
            k++;
            continue;
        }
        c = func_003577E0(p[2] - 0x32);
        if (c == 0) {
            k++;
            continue;
        }
        if (test(c, a, b) != 0) {
            c->kind = 0x31;
            *p &= 0xFC;     /* the timer removal (the later ones move down), inlined */
            for (j = k; j < 0x3F; j++) {
                func_00118AC0((unsigned int *)(p), p + 4, 4);
                p += 4;
            }
            p[0] = 0;
            p[3] = 0;
        } else
            k++;
    } while (k < 0x40);
}

/* 0x0035C730, 0x2C bytes, matching. Whether `c` is order command 0x11 for group `g`. */
int func_0035C730(EvCmd *c, int g)
{
    if (c->kind != 0x11)
        return 0;
    return c->a == g;
}

/* 0x0035C760, 0x28 bytes, matching. */
void func_0035C760(int g)
{
    func_0035C5E0((int (*)(EvCmd *, int, int))func_0035C730, g, 0);
}

/* 0x0035C790, 0x70 bytes, matching. Whether `c` is situation command 0x18 / 0x19 for group `g` (or
 * comment 0x1A by it). */
int func_0035C790(EvCmd *c, int g)
{
    if (c->kind == 0x18) {
        if (c->a == g)
            return 1;
    } else if (c->kind == 0x19) {
        if (c->a == g)
            return 1;
    } else if (c->kind == 0x1A) {
        if (c->b == g)
            return 1;
    }
    return 0;
}

/* 0x0035C800, 0x28 bytes, matching. */
void func_0035C800(int g)
{
    func_0035C5E0((int (*)(EvCmd *, int, int))func_0035C790, g, 0);
}

/* 0x0035C830, 0x88 bytes, matching. Whether `c` is a defeat command (3, 4) whose group no longer counts. */
int func_0035C830(EvCmd *c)
{
    u32 g = 0x47;

    if (c->kind == 3)
        g = c->b;
    else if (c->kind == 4)
        g = c->b;
    if (g < 0x47 && func_0033B150((u8 **)(g_00693970 + g * 0x68 + 0xE3E8)) != 0)
        return 0;
    return 1;
}

/* 0x0035C8C0, 0x28 bytes, matching. */
void func_0035C8C0(int a)
{
    func_0035C5E0((int (*)(EvCmd *, int, int))func_0035C830, a, 0);
}

/* 0x0035C8F0, 0xE0 bytes, matching. Removes the running timers (but the command ones). */
void func_0035C8F0(void)
{
    u8 *p;
    u32 k = 0;
    int del;
    u32 j;
    u8 *s = g_005BA690;

    do {
        p = s + 0x1C10;
        del = 1;

        if (!(p[0] & 1))
            del = 0;
        if ((p[0] & 2) != 0 && p[2] >= 0x32)
            del = 0;
        if (del) {   /* the timer removal, inlined */
            *p &= 0xFC;
            for (j = k; j < 0x3F; j++) {
                func_00118AC0((unsigned int *)(p), p + 4, 4);
                p += 4;
            }
            p[0] = 0;
            p[3] = 0;
        } else {
            s += 4;
            k++;
        }
    } while (k < 0x40);
}

/* 0x0035C9D0, 0x90 bytes, matching. Ends the battle (`kind`, `won`) after the pending messages; with
 * settings flag 0x10, at once (ending 5). */
void func_0035C9D0(int kind, int won)
{
    EvCmd c;

    if ((SETTINGS_FLAGS & 0x10) != 0) {
        SETTINGS_FLAGS |= 0xC000000;
        BATTLE_END = 5;
        return;
    }
    c.kind = 1;
    c.b = won;
    c.a = kind;
    func_0035C8C0(kind);
    func_0035C8F0();
    func_0035C560(&c, (u8)(won != 0 ? 7 : 8));
}

/* 0x0035CA60-0x0035D438: queue second-queue command kind K (parameters a, b, c) after a
 * delay. */

/* 0x0035CA60, 0x30 bytes, matching. */
void func_0035CA60(u16 a, u16 b)
{
    EvCmd e;

    e.kind = 2;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 5);
}

/* 0x0035CA90, 0x30 bytes, matching. */
void func_0035CA90(u16 a, u16 b)
{
    EvCmd e;

    e.kind = 3;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 6);
}

/* 0x0035CAC0, 0x30 bytes, matching. */
void func_0035CAC0(u16 a, u16 b)
{
    EvCmd e;

    e.kind = 4;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 6);
}

/* 0x0035CAF0, 0x38 bytes, matching. */
void func_0035CAF0(int a, int b, int c2, int d)
{
    EvCmd e;

    e.b = c2 << 8 | b;
    e.kind = 5;
    e.a = a;
    e.c = d;
    func_0035C560(&e, 5);
}

/* 0x0035CB30, 0x28 bytes, matching. */
void func_0035CB30(u16 a)
{
    EvCmd e;

    e.kind = 6;
    e.a = a;
    func_0035C560(&e, 6);
}

/* 0x0035CB60, 0x30 bytes, matching. */
void func_0035CB60(u16 a, u16 b)
{
    EvCmd e;

    e.kind = 7;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 2);
}

/* 0x0035CB90, 0x2C bytes, matching. */
void func_0035CB90(u16 a)
{
    EvCmd e;

    e.kind = 0xA;
    e.a = a;
    func_0035C560(&e, 2);
}

/* 0x0035CBC0, 0x2C bytes, matching. */
void func_0035CBC0(u16 a)
{
    EvCmd e;

    e.kind = 0xB;
    e.a = a;
    func_0035C560(&e, 2);
}

/* 0x0035CBF0, 0x2C bytes, matching. */
void func_0035CBF0(u16 a)
{
    EvCmd e;

    e.kind = 0xC;
    e.a = a;
    func_0035C560(&e, 2);
}

/* 0x0035CC20, 0x2C bytes, matching. */
void func_0035CC20(u16 a)
{
    EvCmd e;

    e.kind = 0xD;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035CC50, 0x2C bytes, matching. */
void func_0035CC50(u16 a)
{
    EvCmd e;

    e.kind = 0xE;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035CC80, 0x28 bytes, matching. */
void func_0035CC80(void)
{
    EvCmd e;

    e.kind = 0xF;
    func_0035C560(&e, 5);
}

/* 0x0035CCB0, 0x2C bytes, matching. */
void func_0035CCB0(u16 a)
{
    EvCmd e;

    e.kind = 0x10;
    e.a = a;
    func_0035C560(&e, 8);
}

/* 0x0035CCE0, 0x34 bytes, matching. */
void func_0035CCE0(int a, int b)
{
    EvCmd e;

    e.kind = 0x11;
    e.a = a;
    e.b = b;
    func_0035C760(a);
    func_0035C560(&e, 6);
}

/* 0x0035CD20, 0x2C bytes, matching. */
void func_0035CD20(u16 a)
{
    EvCmd e;

    e.kind = 0x12;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035CD50, 0x2C bytes, matching. */
void func_0035CD50(u16 a)
{
    EvCmd e;

    e.kind = 0x13;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035CD80, 0x2C bytes, matching. */
void func_0035CD80(u16 a)
{
    EvCmd e;

    e.kind = 0x14;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035CDB0, 0x34 bytes, matching. */
void func_0035CDB0(u16 a, u16 b, u16 c)
{
    EvCmd e;

    e.kind = 0x15;
    e.a = a;
    e.b = b;
    e.c = c;
    func_0035C560(&e, 0);
}

/* 0x0035CDF0, 0x34 bytes, matching. */
void func_0035CDF0(u32 a, u32 b, u32 c)
{
    EvCmd e;

    e.kind = 0x16;
    e.a = a;
    e.b = b;
    e.c = c;
    func_0035C560(&e, 6);
}

/* 0x0035CE30, 0x30 bytes, matching. */
void func_0035CE30(u32 a, u32 b)
{
    EvCmd e;

    e.kind = 0x17;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 6);
}

/* 0x0035CE60, 0x34 bytes, matching. */
void func_0035CE60(int a, int b)
{
    EvCmd e;

    e.kind = 0x18;
    e.a = a;
    e.b = b;
    func_0035C800(a);
    func_0035C560(&e, 2);
}

/* 0x0035CEA0, 0x34 bytes, matching. */
void func_0035CEA0(int a, int b)
{
    EvCmd e;

    e.kind = 0x19;
    e.a = a;
    e.b = b;
    func_0035C800(a);
    func_0035C560(&e, 2);
}

/* 0x0035CEE0, 0x3C bytes, matching. */
void func_0035CEE0(int a, int b, int c)
{
    EvCmd e;

    e.kind = 0x1A;
    e.a = a;
    e.b = b;
    e.c = c;
    func_0035C800(b);
    func_0035C560(&e, 2);
}

/* 0x0035CF20, 0x44 bytes, matching. */
void func_0035CF20(u32 a)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x1B;
    e.a = a;
    func_0035C560(&e, 2);
}

/* 0x0035CF70, 0x54 bytes, matching. */
void func_0035CF70(u16 a, u16 b)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x1C;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 0);
}

/* 0x0035CFD0, 0x44 bytes, matching. */
void func_0035CFD0(u16 a)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x1D;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035D020, 0x44 bytes, matching. */
void func_0035D020(u16 a)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x1E;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035D070, 0x44 bytes, matching. */
void func_0035D070(u16 a)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x1F;
    e.a = a;
    func_0035C560(&e, 0);
}

/* 0x0035D0C0, 0x28 bytes, matching. */
void func_0035D0C0(void)
{
    EvCmd e;

    e.kind = 0x20;
    func_0035C560(&e, 6);
}

/* 0x0035D0F0, 0x28 bytes, matching. */
void func_0035D0F0(void)
{
    EvCmd e;

    e.kind = 0x21;
    func_0035C560(&e, 6);
}

/* 0x0035D120, 0x28 bytes, matching. */
void func_0035D120(void)
{
    EvCmd e;

    e.kind = 0x22;
    func_0035C560(&e, 6);
}

/* 0x0035D150, 0x38 bytes, matching. */
void func_0035D150(void)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x23;
    func_0035C560(&e, 5);
}

/* 0x0035D190, 0x38 bytes, matching. */
void func_0035D190(void)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x24;
    func_0035C560(&e, 5);
}

/* 0x0035D1D0, 0x38 bytes, matching. */
void func_0035D1D0(void)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x25;
    func_0035C560(&e, 5);
}

/* 0x0035D210, 0x28 bytes, matching. */
void func_0035D210(void)
{
    EvCmd e;

    e.kind = 0x26;
    func_0035C560(&e, 6);
}

/* 0x0035D240, 0x28 bytes, matching. */
void func_0035D240(void)
{
    EvCmd e;

    e.kind = 0x27;
    func_0035C560(&e, 6);
}

/* 0x0035D270, 0x28 bytes, matching. */
void func_0035D270(void)
{
    EvCmd e;

    e.kind = 0x28;
    func_0035C560(&e, 6);
}

/* 0x0035D2A0, 0x28 bytes, matching. */
void func_0035D2A0(void)
{
    EvCmd e;

    e.kind = 0x29;
    func_0035C560(&e, 6);
}

/* 0x0035D2D0, 0x2C bytes, matching. */
void func_0035D2D0(u32 a)
{
    EvCmd e;

    e.kind = 0x2A;
    e.a = a;
    func_0035C560(&e, 5);
}

/* 0x0035D300, 0x30 bytes, matching. */
void func_0035D300(u32 a, u32 b)
{
    EvCmd e;

    e.kind = 0x2B;
    e.a = a;
    e.b = b;
    func_0035C560(&e, 6);
}

/* 0x0035D330, 0x2C bytes, matching. */
void func_0035D330(u16 a)
{
    EvCmd e;

    e.kind = 0x2C;
    e.a = a;
    func_0035C560(&e, 5);
}

/* 0x0035D360, 0x34 bytes, matching. */
void func_0035D360(u32 a, u32 b, u32 c)
{
    EvCmd e;

    e.kind = 0x2D;
    e.a = a;
    e.b = b;
    e.c = c;
    func_0035C560(&e, 6);
}

/* 0x0035D3A0, 0x38 bytes, matching. */
void func_0035D3A0(void)
{
    EvCmd e;

    if (func_0036D310() != 0)
        return;
    e.kind = 0x2E;
    func_0035C560(&e, 6);
}

/* 0x0035D3E0, 0x2C bytes, matching. */
void func_0035D3E0(u32 a)
{
    EvCmd e;

    e.kind = 0x2F;
    e.a = a;
    func_0035C560(&e, 6);
}

/* 0x0035D410, 0x2C bytes, matching. */
void func_0035D410(u32 a)
{
    EvCmd e;

    e.kind = 0x30;
    e.a = a;
    func_0035C560(&e, 6);
}

/* 0x0035D440, 0x44 bytes, matching. A plain timer's step (func_0023E840); stops it when it is done. */
int func_0035D440(u8 *t)
{
    if (func_0023E840(t) == 0)
        return 0;
    *t &= 0xFC;
    return 1;
}

/* 0x0035D490, 0x7C bytes, matching. A command timer's step: starts its command when the first queue is
 * idle, frees it once the queue is done. */
int func_0035D490(u8 *t)
{
    EvCmd *c = func_003577E0(t[2] - 0x32);

    if (func_00356EF0() == 0) {
        func_00356F00();
        func_0035C1C0(c);
    }
    if (func_00356E40() != 0) {
        c->kind = 0x31;
        *t &= 0xFC;
    }
    return 1;
}

/* 0x0035D510, 0x50 bytes, matching. A timer's step (returns the step's result). */
int func_0035D510(u8 *t)
{
    int r;

    int v = t[2];

    if (v >= 0 && v < 0x32)
        r = func_0035D440(t);
    else if (v >= 0x32)
        r = func_0035D490(t);
    return r;
}
