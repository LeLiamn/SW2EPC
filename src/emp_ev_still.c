/*
 * emp_ev_still.c - the Empire mode's still-picture event scenes: a small script of 0x20-byte
 * commands (two speakers, portraits, text lines, waits) read from an event file. Name from the
 * "emp_ev_still.c" string the code references. Written so far: parts of 0x00329D20-0x0032C040.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_EV_STILL_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The script state at 0x007B5DD0. */
typedef struct {
    int arg;                 /* +0x00 */
    int until;               /* +0x04 */
    int now;                 /* +0x08 */
    SW2E_PFIELD(u16 *) start; /* +0x0C */
    SW2E_PFIELD(u16 *) pc;    /* +0x10 */
    int left, right;         /* +0x14 the two speakers (0x37F: none) */
    int other;               /* +0x1C */
    int count;               /* +0x20 */
    SW2E_PFIELD(u8 *) text[2]; /* +0x24 */
    int unknown_2C[6];       /* +0x2C (+0x34: the run state) */
} EvStill;

typedef u16 *(*EvCmd)(u16 *c);
typedef struct { EvCmd f[14]; } EvCmds;   /* (copied as one block) */

extern EvStill g_007B5DD0;
#ifdef SW2E_PC
extern ps2ptr g_0045D6D0_a;                   /* (small data) the event file */
#define g_0045D6D0 ((u8 *)PS2_PTR(g_0045D6D0_a))
#define g_0045D6D0_SET(v) (g_0045D6D0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D6D0;
#define g_0045D6D0_a (*(ps2ptr *)&g_0045D6D0)
#define g_0045D6D0_SET(v) (g_0045D6D0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6D4_a;                   /* (small data) the current event */
#define g_0045D6D4 ((u8 *)PS2_PTR(g_0045D6D4_a))
#define g_0045D6D4_SET(v) (g_0045D6D4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D6D4;
#define g_0045D6D4_a (*(ps2ptr *)&g_0045D6D4)
#define g_0045D6D4_SET(v) (g_0045D6D4 = (v))
#endif
extern int g_0045D6D8, g_0045D6DC, g_0045D6E4;
extern int g_0045CFEC;
extern int g_0056CCA4[4];                /* the text colours */
extern float g_0056CCC0[], g_0056CCC4[];  /* the text size */
extern int g_0045D898[];
extern u8 g_00447A10[];                  /* "" */
extern char g_00447A20[];                /* "emp_ev_still.c" (the allocations' source name) */
extern EvCmd g_00414D70[14], g_00414DB0[14];
extern u8 g_00669D60[];

#define EV g_007B5DD0
#define SPEAKER(s) ((s) == 0 ? EV.left : EV.right)

u32 func_00120A40(const char *s);
int func_0032F420(int v);
u8 *func_0032C9D0(void);
u8 *func_0032C050(void);
void func_0032C8C0(void);
void func_0032CE80(void);
void func_0032CFC0(void);
void func_0032D0E0(void);
char *func_0032D270(int s);
int func_0032D180(int s);

/* 0x00329D20, 0x14 bytes, matching. The current event's part `k`. */
u8 *func_00329D20(int k)
{
#ifdef SW2E_PC
    return PS2_LOADP(u8 *, (g_0045D6D4 + k * 8 + 4));
#else
    struct { int a; u8 *p; } *t = (void *)g_0045D6D4;
    return t[k].p;
#endif
}

/* 0x00329D40, 0x20 bytes, matching. Its script. */
u16 *func_00329D40(void)
{
    return PS2_LOADP(u16 *, (func_00329D20(0) + 4));
}

/* 0x00329D60, 0xC bytes, matching. */
EvStill *func_00329D60(void)
{
    return &EV;
}

/* 0x00329D70, 0x8 bytes, matching. */
void func_00329D70(int v)
{
    g_0045D6E4 = v;
}

/* 0x00329D80, 0x8 bytes, matching. */
static void func_00329D80(int v)
{
    g_0045D6D8 = v;
}

/* 0x00329D90, 0x8 bytes, matching. */
int func_00329D90(void)
{
    return g_0045D6D8;
}

/* 0x0032A170, 0x58 bytes, matching. */
int func_0032A170(int side, int x)
{
    int u = EV.left;

    if (side != 0)
        u = EV.right;
    if (func_0032A040(u, func_0032F420((u16)x)) != 0)
        return 1;
    return 0;
}

/* 0x0032A1D0, 0x50 bytes, matching. */
int func_0032A1D0(int side)
{
    int a = EV.left, b = EV.right;

    if (side != 0) {
        a = EV.right;
        b = EV.left;
    }
    if (func_0032A040(a, b) != 0)
        return 1;
    return 0;
}

/* 0x0032A220, 0x38 bytes, matching. Text `k` of the event's second part. */
char *func_0032A220(int k)
{
    u8 *t = func_00329D20(1);

    return (char *)(t + *(int *)(t + k * 4));
}

/* 0x0032A260, 0x54 bytes, matching. Text `b` of group `a` of its third part. */
char *func_0032A260(int a, int b)
{
    u8 *t = func_00329D20(2);

    t += *(int *)(t + a * 4);
    return (char *)(t + *(int *)(t + b * 4));
}

/* 0x0032A2C0, 0x8C bytes, matching. The voice number stored after text `s` (-1: none). */
void func_0032A2C0(char *s, int *out)
{
    *out = -1;
    if (func_00120A40(s) < 0x14A && func_00120A40(s) != 0) {
        char *e = s + func_00120A40(s) + 1;
        int *p = (int *)PS2_PTR(((u32)PS2_ADDR((e + 3)) & ~3u));

        if (p[0] == 0)
            *out = p[1];
        else
            *out = p[0];
    }
}

/* 0x0032A350, 0x74 bytes, matching. Command: a speaker by officer number. */
u16 *func_0032A350(u16 *c)
{
    if (c[2] != 0) {
        EV.right = c[1];
        func_0032C940(c[3], c[1], 1, 1, 0);
    } else {
        EV.left = c[1];
        func_0032C940(c[3], c[1], 0, 1, 0);
    }
    return c + 0x10;
}

/* 0x0032A3D0, 0x98 bytes, matching. Command: a speaker by role. */
u16 *func_0032A3D0(u16 *c)
{
    if (c[2] != 0) {
        int v = func_0032F420(c[1]);

        EV.right = v;
        func_0032C940(c[3], v, 1, 1, 0);
    } else {
        int v = func_0032F420(c[1]);

        EV.left = v;
        func_0032C940(c[3], v, 0, 1, 0);
    }
    func_0032D270(func_0032F420(c[1]));
    return c + 0x10;
}

/* 0x0032A470, 0x74 bytes, matching. Command: a speaker leaves. */
u16 *func_0032A470(u16 *c)
{
    if (c[1] != 0) {
        EV.right = 0x37F;
        func_0032C940(c[2], 0x37F, 1, 0, 0);
    } else {
        EV.left = 0x37F;
        func_0032C940(c[2], 0x37F, 0, 0, 0);
    }
    return c + 0x10;
}

/* 0x0032A650, 0xF4 bytes, matching. Copies the first line of `src` (`second`: the rest after "\n");
 * whether the text had more lines (first line only). */
int func_0032A650(char *dst, char *src, int second)
{
    u32 n, o;
    int nl, seen;

    n = func_00120A40(src);
    seen = 0;
    o = 0;

    if (n != 0) {
        do {
            u8 *p = (u8 *)src;

            nl = 0;
            if (*p++ == 0x5C) {
                if (*p == 'n') {
                    if (second == 0) {
                        dst[o] = 0;
                        return 1;
                    }
                    seen = 1;
                    nl = 1;
                    src = (char *)p;
                }
            }
            if (!nl) {
                if (second == 0)
                    dst[o++] = *(u8 *)src;
                else if (seen == 1)
                    dst[o++] = *(u8 *)src;
            }
            src++;
        } while (o < n);
    }
    dst[o] = 0;
    return 0;
}

/* 0x0032A750, 0x9C bytes, matching. Marks force `f`'s provinces on the map. */
void func_0032A750(int f)
{
    int i;

    func_003A7C10();
    for (i = 0; i < func_0030AB90(); i++) {
        if (f == func_0030AFF0(i)) {
            func_003A78E0(i, func_002F9990(func_0030AFF0(i)), 1);
            func_003A80F0(i, 1);
        }
    }
    func_003A80A0(1);
}

/* 0x00329DA0, 0x2A0 bytes, matching. The system message `v` of the still-event scripts, with its officer, region
 * or item names (0x45: by the pending decision; without a target there, it only ends the wait). */
void func_00329DA0(int v)
{
    u8 text[256];
    int o;
    int target;
    u8 *fmt;
    char *name;
    char *other;
    int *e;

    o = func_00337A10(func_0032F420(0));
    func_002F4080(o);
    e = func_0030E0F0();
    fmt = func_00390760(v);
    switch (v) {
    case 0x45:
        switch (func_0032F780()) {
        case 0x36:
            target = e[2];
            if (target != -1 && target != 100) {
                name = func_002F2890(o);
                other = func_003725F0(target);
                func_001204B0(text, fmt, name, other);
            } else {
                g_0045CFEC = -1;
                func_00329D80(1);
                return;
            }
            break;
        case 0x37:
            name = func_002F2890(o);
            other = func_00372680(2);
            func_001204B0(text, fmt, name, other);
            break;
        case 0x38:
            name = func_002F2890(o);
            other = func_00372680(1);
            func_001204B0(text, fmt, name, other);
            break;
        case 0x39:
            name = func_002F2890(o);
            other = func_00372680(0);
            func_001204B0(text, fmt, name, other);
            break;
        }
        break;
    case 0x83:
    case 0x81:
    case 0x80:
    case 0x82:
        func_001204B0(text, fmt, func_002F2890(o));
        break;
    case 0x84:
    case 0x85:
    case 0x86:
        name = func_00372660(func_00327CC0());
        other = func_0030CB80(func_00327C80());
        func_001204B0(text, fmt, name, other);
        break;
    case 0x5E:
        func_001204B0(text, fmt, func_002F2A30(e[1]));
        break;
    default:
        return;
    }
    func_00374EE0(PS2_ADDR(text));
}

/* 0x0032AD20, 0x9C bytes, matching. Command: a system message. */
u16 *func_0032AD20(u16 *c)
{
    u8 *w = func_0032C9D0(), *x = func_0032C050();

    if (g_0045D6E4 != 0) {
        func_00329D80(1);
    } else {
        int v;

        func_00390760(c[1]);
        *(int *)(w + 0xC2C4) = 2;
        *(int *)(x + 0x4EC8) = 2;
        *(int *)(x + 0x4ECC) = 2;
        func_00369880(0);
        func_0023AA10(0);
        v = c[1];
        g_0045CFEC = v;
        func_00329DA0(v);
    }
    return c + 0x10;
}

/* 0x0032ADC0, 0x9C bytes, matching. Command: a message window. */
u16 *func_0032ADC0(u16 *c)
{
    u8 *x = func_0032C050(), *w = func_0032C9D0();

    *(int *)(w + 0xC2C4) = 2;
    *(int *)(x + 0x4EC8) = 2;
    *(int *)(x + 0x4ECC) = 2;
    if (g_0045D6E4 != 0) {
        func_00329D80(1);
        return c + 0x10;
    }
    func_00369880(0);
    func_0023AA10(0);
    func_001AE9F0(1, (const char *)(func_00390760(c[1])), 1);
    g_0045D6DC = 1;
    return c + 0x10;
}

/* 0x0032B020, 0x80 bytes, matching. Command: a speaker by special portrait (0x253 + n). */
u16 *func_0032B020(u16 *c)
{
    int v = c[1] + 0x253;

    if (c[2] != 0) {
        EV.right = v;
        func_0032C940(c[3], v, 1, 1, 0);
    } else {
        EV.left = v;
        func_0032C940(c[3], v, 0, 1, 0);
    }
    func_00372540(c[1]);
    return c + 0x10;
}

/* 0x0032B0A0, 0x14 bytes, matching. Command: waits until time `c[1]`. */
u16 *func_0032B0A0(u16 *c)
{
    EV.until = c[1];
    return c + 0x10;
}

/* 0x0032B000, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B000(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B010, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B010(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B1C0, 0x30 bytes, matching. Command: speaker `c[1]` on the right (`c[2]`) or left, quietly. */
u16 *func_0032B1C0(u16 *c)
{
    if (c[2] != 0)
        EV.right = c[1];
    else
        EV.left = c[1];
    return c + 0x10;
}

/* 0x0032B240, 0x30 bytes, matching. Command: no speaker on the right (`c[1]`) or left. */
u16 *func_0032B240(u16 *c)
{
    if (c[1] != 0)
        EV.right = 0x37F;
    else
        EV.left = 0x37F;
    return c + 0x10;
}

/* 0x0032B3F0, 0x12C bytes, matching. Command: a voice of text `c[1]` by speaker `c[2]`, or text `c[7]`
 * when the speakers' standing says so (0x0032A1D0, or 0x0032A170 with `c[6]` when `c[5]`). */
u16 *func_0032B3F0(u16 *c)
{
    u32 id = c[1];
    char *s = func_0032A260(func_0032F7D0(c[2] != 0 ? EV.right : EV.left), id);
    int v;

    if (c[5] != 0) {
        if (func_0032A170(c[2], c[6]) != 0)
            s = func_0032A260(func_0032F7D0(c[2] != 0 ? EV.right : EV.left), c[7]);
    } else if (func_0032A1D0(c[2]) != 0) {
        s = func_0032A260(func_0032F7D0(c[2] != 0 ? EV.right : EV.left), c[7]);
    }
    func_0032A2C0(s, &v);
    if (v != -1)
        func_00369890(v, c[9]);
    return c + 0x10;
}

/* 0x0032B520, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B520(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B530, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B530(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B540, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B540(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B550, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B550(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B560, 0x8 bytes, matching. Command: does nothing. */
u16 *func_0032B560(u16 *c)
{
    return c + 0x10;
}

/* 0x0032B570, 0x38 bytes, matching. Command: speaker by special portrait (0x253 + `c[1]`) on the right
 * (`c[2]`) or left, quietly. */
u16 *func_0032B570(u16 *c)
{
    if (c[2] != 0)
        EV.right = c[1] + 0x253;
    else
        EV.left = c[1] + 0x253;
    return c + 0x10;
}

/* 0x0032B0C0, 0xAC bytes, matching. Resets the script (to the event's start). */
void func_0032B0C0(int arg)
{
    EV.arg = arg;
    EV.until = 0;
    EV.now = 0;
    SW2E_PSET(EV.start, func_00329D40());
    SW2E_PSET(EV.pc, SW2E_PGET(u16 *, EV.start));
    EV.left = 0x37F;
    EV.right = 0x37F;
    EV.other = 0x37F;
    EV.count = 0;
    SW2E_PSET(EV.text[0], g_00447A10);
    SW2E_PSET(EV.text[1], g_00447A10);
    EV.unknown_2C[0] = 0;
    EV.unknown_2C[1] = 0;
    EV.unknown_2C[2] = 0;
    EV.unknown_2C[3] = 0;
    EV.unknown_2C[4] = 0;
    EV.unknown_2C[5] = 0;
}

/* 0x0032B170, 0xC bytes, matching. */
int func_0032B170(void)
{
    return EV.now;
}

/* 0x0032B180, 0x34 bytes, matching. Which text slot is current. */
int func_0032B180(void)
{
    return func_0032B170() % 2;
}

/* 0x0032B1F0, 0x50 bytes, matching. Command: a speaker by role, quietly. */
u16 *func_0032B1F0(u16 *c)
{
    if (c[2] != 0)
        EV.right = func_0032F420(c[1]);
    else
        EV.left = func_0032F420(c[1]);
    return c + 0x10;
}

/* 0x0032B270, 0x50 bytes, matching. Command: a voice of text `c[1]`. */
u16 *func_0032B270(u16 *c)
{
    int v;

    func_0032A2C0(func_0032A220(c[1]), &v);
    if (v != -1)
        func_00369890(v, c[6]);
    return c + 0x10;
}

/* 0x0032B2C0, 0x78 bytes, matching. Command: a voice of the speaker's own text. */
u16 *func_0032B2C0(u16 *c)
{
    int v;

    func_0032A2C0(func_0032A260(func_0032F7D0(c[2] != 0 ? EV.right : EV.left), c[1]), &v);
    if (v != -1)
        func_00369890(v, c[6]);
    return c + 0x10;
}

/* 0x0032B340, 0xA8 bytes, matching. Command: a voice picked by the speakers' standing. */
u16 *func_0032B340(u16 *c)
{
    char *s = func_0032A220(c[1]);
    int v;

    if (c[5] != 0) {
        if (func_0032A170(c[2], c[6]) != 0)
            s = func_0032A220(c[7]);
    } else {
        if (func_0032A1D0(c[2]) != 0)
            s = func_0032A220(c[7]);
    }
    func_0032A2C0(s, &v);
    if (v != -1)
        func_00369890(v, c[9]);
    return c + 0x10;
}

/* 0x0032B5B0, 0x88 bytes, matching. Runs the whole script at once, then resets it. */
void func_0032B5B0(void)
{
    EvCmd fn[14];
#ifdef SW2E_PC
    int k;

    for (k = 0; k < 14; k++)
        fn[k] = g_00414D70[k];
#else
    *(EvCmds *)fn = *(EvCmds *)g_00414D70;
#endif
    for (;;) {
        u16 *c = SW2E_PGET(u16 *, EV.pc);

        if (*c == 0xFFFF)
            break;
        SW2E_PSET(EV.pc, fn[*c](c));
    }
    func_0032B0C0(EV.arg);
}

/* 0x0032B640, 0x20 bytes, matching. */
void func_0032B640(void)
{
    func_0032B0C0(EV.arg);
}

/* 0x0032B660, 0xC4 bytes, matching. Runs the script up to the current step (run state 2 at its end). */
void func_0032B660(void)
{
    EvCmd fn[14];
#ifdef SW2E_PC
    int k;

    for (k = 0; k < 14; k++)
        fn[k] = g_00414DB0[k];
#else
    *(EvCmds *)fn = *(EvCmds *)g_00414DB0;
#endif
    while (EV.now >= EV.until) {
        u16 *c = SW2E_PGET(u16 *, EV.pc);

        if (*c == 0xFFFF) {
            EV.unknown_2C[2] = 2;
            break;
        }
        SW2E_PSET(EV.pc, fn[*c](c));
    }
}

/* 0x0032B730, 0x30 bytes, matching. Selects event `k` of the file. */
void func_0032B730(int k)
{
    g_0045D6D4_SET(g_0045D6D0 + ((int *)(g_0045D6D0 - 0xD4))[k * 2]);
    func_0032B0C0(k);
}

/* 0x0032B760, 0x44 bytes, matching. Frees the event file. */
void func_0032B760(void)
{
    if (g_0045D6D0 != 0) {
        func_00102EC0(g_0045D6D0);
        g_0045D6D0_SET(0);
    }
    g_0045D6D4_SET(0);
    func_0032C8C0();
    func_0032CE80();
    func_0032CFC0();
}

/* 0x0032B950, 0x40 bytes, matching. Starts loading the event file. */
void func_0032B950(void)
{
    g_0045D6D0_SET(func_001026D0(1, 0xAC, 0, 0, 0, 0, g_00447A20, 0x787));
}

/* 0x0032BAF0, 0x1C bytes, matching. */
void func_0032BAF0(void)
{
    func_0032B7B0();
}

/* 0x0032BB10, 0x1C bytes, matching. */
void func_0032BB10(void)
{
    func_0032B950();
}

/* 0x0032BB30, 0x34 bytes, matching. Leaves: the music volume back, the file freed. */
void func_0032BB30(void)
{
    func_0023AA40();
    func_0017E0C0(g_00669D60[0x52], 0xF);
    func_0032B760();
}

/* 0x0032BB70, 0x54 bytes, matching. The event's frame: the voice queue stops once all the script's voices
 * were played, then it steps, and the portraits, text window and texts are stepped. */
int func_0032BB70(void)
{
    if (EV.count == func_00369810())
        func_00369880(0);
    func_00369AB0();
    func_0032D0E0();
    func_0032CFF0();
    return 0;
}

/* 0x0032BBD0, 0x5C bytes, matching. Steps the script once. */
void func_0032BBD0(void)
{
    EvStill *e = func_00329D60();

    func_00329D80(0);
    func_00369880(1);
    func_0032B660();
    e->now++;
    if (e->unknown_2C[2] == 0)
        e->unknown_2C[2] = 1;
}

/* 0x0032BFF0, 0x54 bytes, matching. Step `t` of `n` from `a` to `b`. */
static int func_0032BFF0(int a, int b, int t, int n)
{
    n = n > 1 ? n : 1;
    if (n < t)
        t = n;
    if (t < 0)
        t = 0;
    return a + t * (b - a) / n;
}

/* The portrait and text windows (parts of 0x0032C050-0x0032D9BC): two portraits (state at
 * +0x4EC8: 0 opening, 1 shown, 2 closing, 3 closed; 8 frames each way) and one text window. */

#ifdef SW2E_PC
extern ps2ptr g_0045D6EC_a;                   /* (small data) the portraits */
#define g_0045D6EC ((u8 *)PS2_PTR(g_0045D6EC_a))
#define g_0045D6EC_SET(v) (g_0045D6EC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D6EC;
#define g_0045D6EC_a (*(ps2ptr *)&g_0045D6EC)
#define g_0045D6EC_SET(v) (g_0045D6EC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6F0_a;                   /* (small data) the text window */
#define g_0045D6F0 ((u8 *)PS2_PTR(g_0045D6F0_a))
#define g_0045D6F0_SET(v) (g_0045D6F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D6F0;
#define g_0045D6F0_a (*(ps2ptr *)&g_0045D6F0)
#define g_0045D6F0_SET(v) (g_0045D6F0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D6F4_a;                   /* (small data) */
#define g_0045D6F4 ((u8 *)PS2_PTR(g_0045D6F4_a))
#define g_0045D6F4_SET(v) (g_0045D6F4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D6F4;
#define g_0045D6F4_a (*(ps2ptr *)&g_0045D6F4)
#define g_0045D6F4_SET(v) (g_0045D6F4 = (v))
#endif
extern int g_007B5E38[];
extern int g_007B5E34[];
extern int g_007B5E30[];
extern int g_007B5E28[];
extern u8 g_007B5E4A[], g_007B5E4B[];

void func_00120928(u8 *to, const u8 *from);
void func_0032B640(void);
void func_0032CEB0(void);

#define PI(p, o, k) (*(int *)((p) + (o) + (k) * 4))
#define TW(o) (*(int *)(g_0045D6F0 + (o)))

/* 0x0032C050, 0x8 bytes, matching. */
u8 *func_0032C050(void)
{
    return g_0045D6EC;
}

/* 0x0032C060, 0x18 bytes, matching. */
void func_0032C060(int v)
{
    if (g_0045D6EC != 0)
        *(int *)(g_0045D6EC + 0x4EE0) = v;
}

/* 0x0032C7F0, 0x98 bytes, matching. Steps the two portraits' open and close. */
void func_0032C7F0(void)
{
    int k;
    u8 *p = g_0045D6EC;

    if (p == 0)
        return;
    for (k = 0; k < 2; k++, p += 4) {
        if (PI(p, 0x4EC8, 0) == 3)
            continue;
        PI(p, 0x4EC0, 0)++;
        if (PI(p, 0x4EC8, 0) == 0) {
            if (PI(p, 0x4EC0, 0) >= 8)
                PI(p, 0x4EC8, 0) = 1;
        } else if (PI(p, 0x4EC8, 0) == 2 && PI(p, 0x4EC0, 0) >= 8) {
            PI(p, 0x4EC8, 0) = 3;
            PI(p, 0x4ED0, 0) = 0x37F;
        }
    }
}

/* 0x0032C890, 0x30 bytes, matching. Closes both portraits. */
void func_0032C890(void)
{
    u8 *p = g_0045D6EC;

    *(int *)(p + 0x4EC0) = 0;
    *(int *)(p + 0x4ED8) = 0;
    *(int *)(p + 0x4EC8) = 3;
    *(int *)(p + 0x4ED0) = 0x37F;
    *(int *)(p + 0x4EC4) = 0;
    *(int *)(p + 0x4EDC) = 0;
    *(int *)(p + 0x4ECC) = 3;
    *(int *)(p + 0x4ED4) = 0x37F;
}

/* 0x0032C8C0, 0x2C bytes, matching. */
void func_0032C8C0(void)
{
    if (g_0045D6EC != 0) {
        func_00102EC0(g_0045D6EC);
        g_0045D6EC_SET(0);
    }
}

/* 0x0032C8F0, 0x30 bytes, matching. */
void func_0032C8F0(void)
{
    if (g_0045D6EC == 0)
        g_0045D6EC_SET(func_00102DB0(0x10, 0x4EF0));
}

/* 0x0032C920, 0x14 bytes, matching. Portrait `k`'s state. */
int func_0032C920(int k)
{
    return ((int *)(g_0045D6EC + 0x4EC8))[k];
}

/* 0x0032C9D0, 0x8 bytes, matching. */
u8 *func_0032C9D0(void)
{
    return g_0045D6F0;
}

/* 0x0032CD60, 0xB0 bytes, matching. Steps the text window's open and close. */
void func_0032CD60(void)
{
    u8 *w = g_0045D6F0;
#define W(o) (*(int *)(w + (o)))

    if (W(0xC2C4) == 3)
        return;
    W(0xC2C0)++;
    if (W(0xC2C4) == 0) {
        if (W(0xC2C0) >= 8)
            W(0xC2C4) = 1;
    } else if (W(0xC2C4) == 2 && W(0xC2C0) >= 8) {
        W(0xC2C4) = 3;
    }
#undef W
}

/* 0x0032CE10, 0x70 bytes, matching. Resets the text window (closed). */
void func_0032CE10(void)
{
    u8 *w;
#define W(o) (*(int *)(w + (o)))

    func_0032CEB0();
    w = g_0045D6F0;
    W(0xC2C0) = 0;
    W(0xC2C4) = 3;
    W(0xC2C8) = 0x37F;
    w[0xC2CC] = 0;
    W(0xC418) = 0;
    W(0xC41C) = 0;
#undef W
}

/* 0x0032CE80, 0x2C bytes, matching. */
void func_0032CE80(void)
{
    if (g_0045D6F0 != 0) {
        func_00102EC0(g_0045D6F0);
        g_0045D6F0_SET(0);
    }
}

/* 0x0032CEB0, 0x30 bytes, matching. */
void func_0032CEB0(void)
{
    if (g_0045D6F0 == 0)
        g_0045D6F0_SET(func_00102DB0(0x10, 0xC420));
}

/* 0x0032CEE0, 0x14 bytes, matching. */
int func_0032CEE0(void)
{
    return TW(0xC2C4);
}

/* 0x0032CF00, 0x28 bytes, matching. Sets the speaker name shown. */
void func_0032CF00(const u8 *s)
{
    func_00120928(g_0045D6F0 + 0xC2CC, s);
}

/* 0x0032CFC0, 0x2C bytes, matching. */
void func_0032CFC0(void)
{
    if (g_0045D6F4 != 0) {
        func_00102EC0(g_0045D6F4);
        g_0045D6F4_SET(0);
    }
}

/* The portraits' state (g_0045D6EC): per side k (+k*4) its step +0x4EC0, mode +0x4EC8 (0 coming
 * in, 1 shown, 2 going out, 3 hidden) and animation +0x4ED8 (0 slide, 1 zoom from the map,
 * else fade); +0x4EE0 the side speaking (the other one is darkened). */

#ifdef SW2E_PC
#define TEXT_EMPTY ((const u8 *)PS2_PTR(0x00447A30))
#else
extern u8 g_00447A30[];
#define TEXT_EMPTY g_00447A30
#endif
extern int g_0056CCA4_c[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];     /* the text colours, one by one */

/* The portraits' state, per side. */
typedef struct {
    u8 unknown_0000[0x4EC0];
    int step[2];
    int mode[2];                                /* (+0x4EC8) 0 coming in, 1 shown, 2 going out, 3 hidden */
    int unknown_4ED0[2];
    int anim[2];                                /* (+0x4ED8) 0 slide, 1 zoom from the map, else fade */
    int side;                                   /* (+0x4EE0) the side speaking */
} StillPorts;

static inline void still_rgba(u8 *c, u8 r, u8 g, u8 b, u8 a)
{
    c[0] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
}

#define SLIDE(a, b) func_0032BFF0(a, b, st->step[k], 8)
#define PORT_X (0x24 + k * 0x118)
#define PORT_OUT (-0xA0 + k * 0x2A0)
#define PLATE_OUT (-0xB8 + k * 0x2B8)

/* 0x0032C080, 0x764 bytes, matching. Draws the two speakers of a still event: each portrait (frame
 * 0x0032D180, 0xA0 x 0xA0 at y 0x48) slides, zooms or fades in or out over 8 steps
 * (0x0032BFF0), then its name plate (0x003D37B0) and its name (0x0032D270, centred, size 20). */
void func_0032C080(void)
{
    int y;
    StillPorts *st = (StillPorts *)g_0045D6EC;
    EvStill *e = func_00329D60();
    int ax, ay;
    u8 rgba[4];
    int ids[2];
    int base[2];
    int px[2] = {28, 300};                      /* per side: the name plate's x, the name's from it */
    int nx[2] = {5, 20};
    int ph;
    int fr;
    int ply;
    int alpha;
    int x;
    int plx;
    int frame;
    char *name;
    int w;
    int id;
    int h;
    int k;
    int pw;

    base[1] = e->unknown_2C[5];
    base[0] = e->unknown_2C[4];
    ids[1] = e->right;
    ids[0] = e->left;
    if (st == 0)
        return;
    for (k = 0; k < 2; k++) {
        if (st->mode[k] == 3)
            continue;
        id = ids[k];
        if (id == 0x37F)
            continue;
        fr = func_0032D180(id);
        if (st->anim[k] == 0) {
            h = w = 0xA0;
            if (st->mode[k] == 0) {
                x = SLIDE(PORT_OUT, PORT_X);
                alpha = SLIDE(0, 0x80);
            } else if (st->mode[k] == 2) {
                x = SLIDE(PORT_X, PORT_OUT);
                alpha = SLIDE(0x80, 0);
            } else {
                x = PORT_X;
                alpha = 0x80;
            }
            y = 0x48;
        } else if (st->anim[k] == 1) {
            func_0032EAB0(id, &ax, &ay);
            if (st->mode[k] == 0) {
                w = SLIDE(0, 0xA0);
                h = SLIDE(0, 0xA0);
                x = SLIDE(ax, PORT_X);
                y = SLIDE(ay, 0x48);
                alpha = SLIDE(0, 0x80);
            } else if (st->mode[k] == 2) {
                w = SLIDE(0xA0, 0);
                h = SLIDE(0xA0, 0);
                x = SLIDE(PORT_X, ax);
                y = SLIDE(0x48, ay);
                alpha = SLIDE(0x80, 0);
            } else {
                h = w = 0xA0;
                x = PORT_X;
                y = 0x48;
                alpha = 0x80;
            }
        } else {
            h = w = 0xA0;
            x = PORT_X;
            y = 0x48;
            if (st->mode[k] == 0)
                alpha = SLIDE(0, 0x80);
            else if (st->mode[k] == 2)
                alpha = SLIDE(0x80, 0);
            else
                alpha = 0x80;
        }
        if (fr < 0x29)
            frame = fr * 4 + base[k];
        else
            frame = fr + 0x7B;
        still_rgba(rgba, 0x80, 0x80, 0x80, alpha);
        if (k != st->side)
            still_rgba(rgba, 0x30, 0x30, 0x30, alpha);
        func_001ABB00(func_003D3960(), frame, frame, x, y, 0, w, h, 0, 0, w, h, (const u32 *)rgba, 3, 0);
        if (st->anim[k] == 0) {
            pw = 0xB8;
            ph = 0x24;
            if (st->mode[k] == 0)
                plx = SLIDE(PLATE_OUT, px[k]);
            else if (st->mode[k] == 2)
                plx = SLIDE(px[k], PLATE_OUT);
            else
                plx = px[k];
            ply = 0xDC;
        } else {
            if (st->mode[k] == 0) {
                pw = SLIDE(0, 0xB8);
                ph = SLIDE(0, 0x24);
            } else if (st->mode[k] == 2) {
                pw = SLIDE(0xB8, 0);
                ph = SLIDE(0x24, 0);
            } else {
                pw = 0xB8;
                ph = 0x24;
            }
            plx = (0xB8 - pw) / 2 + px[k];
            ply = (0x24 - ph) / 2 + 0xDC;
        }
        func_003D37B0(k, plx, ply, pw, ph, 0x80, 3, k != st->side);
        name = func_0032D270(ids[k]);
        if (st->anim[k] == 0) {
            if (st->mode[k] == 0)
                SLIDE(PLATE_OUT, nx[k] + px[k]);            /* (result unused) */
            else if (st->mode[k] == 2)
                SLIDE(nx[k] + px[k], PLATE_OUT);
            x = (0xA0 - func_00146D00(20.0f, (const u8 *)name, 0x98)) / 2;
            x += px[k] + nx[k];
            y = 0xE2;
        } else {
            if (st->mode[k] != 1)
                name = (char *)TEXT_EMPTY;
            x = (0xA0 - func_00146D00(20.0f, (const u8 *)name, 0x98)) / 2;
            x += px[k] + nx[k];
            y = 0xE2;
        }
        g_0056CCA4_c[0] = 6;
        g_0056CCA8[0] = 6;
        g_0056CCAC[0] = 6;
        g_0056CCB0[0] = 6;
        g_0056CCC0[0] = 20.0f;
        g_0056CCC4[0] = 20.0f;
        func_00146B40((const u8 *)name, x, y, 0x98, 0x14, 4, 0);
        g_0056CCC0[0] = 16.0f;
        g_0056CCC4[0] = 16.0f;
        g_0056CCA4_c[0] = 5;
        g_0056CCA8[0] = 5;
        g_0056CCAC[0] = 5;
        g_0056CCB0[0] = 5;
    }
}

typedef struct { int v[29]; } Int29;
#ifdef SW2E_PC
#define PORTRAIT_KINDS (*(Int29 *)PS2_PTR(0x00414DF0))
#else
extern int g_00414DF0[];                 /* frames of the kinds 0x1C-0x38 */
#define PORTRAIT_KINDS (*(Int29 *)g_00414DF0)
#endif

/* 0x0032D180, 0xE8 bytes, matching. Speaker `s`'s portrait frame: s - 0x22A for the special portraits
 * 0x253-0x25B, 0x23 for none, 0x00337A10 for the first 0x28, else by its record's kind
 * (+6 of the 0x2C-byte records at 0x005BA6A0: table 0x00414DF0 for kinds 0x1C-0x38, else 0x1C). */
int func_0032D180(int s)
{
    Int29 tab = PORTRAIT_KINDS;
    int b;

    if (s >= 0x253 && s < 0x25C)
        return s - 0x22A;
    if (s >= 0x37F || s < 0)
        return 0x23;
    if (s < 0x28)
        return func_00337A10(s);
    b = *(u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0) + s * 0x2C + 6);
    if (b >= 0x1C && b < 0x39)
        return tab.v[b - 0x1C];
    return 0x1C;
}

/* 0x0032D270, 0x74 bytes, matching. Speaker `s`'s name: the special portraits' (0x00372540), else its
 * officer's (0x002F2970 in scene 0xD, else 0x002F2890). */
char *func_0032D270(int s)
{
    if (s >= 0x253 && s < 0x25C)
        return func_00372540(s - 0x253);
    if ((*g_0045D898) == 0xD)
        return func_002F2970(func_00337A10(s));
    return func_002F2890(func_00337A10(s));
}

/* The text window's state (g_0045D6F0): step +0xC2C0, mode +0xC2C4 (0 coming in, 1 shown,
 * 2 going out, 3 hidden), text +0xC2CC, side +0xC418 (0 left, 1 right), animation +0xC41C
 * (0 slide, else open from the speaker's side). */
#define TW(o) (*(int *)(g_0045D6F0 + (o)))

/* The text window's fields through a base, the font state and the empty string 0x00447A30. */
#define TWB(tw, o) (*(int *)((tw) + (o)))

/* 0x0032C9E0, 0x37C bytes, matching. Draws the still event's text window (0x003B3A60, 0x1D0 x 0x58 at y
 * 0xF8): it slides in from its side, or opens from it (width 0 to 0x1D0, height 0x26 to 0x58)
 * over 8 steps; then the text (size 20, from x + 0xC at y 0x102; none while it opens). */
void func_0032C9E0(void)
{
    u8 buf[0x150];
    u8 *tw = g_0045D6F0;
    int x, w, h, y;

    if (tw == 0)
        return;
    if (TWB(tw, 0xC2C4) == 3)
        return;
    if (TWB(tw, 0xC41C) == 0) {
        w = 0x1D0;
        h = 0x58;
        x = TWB(tw, 0xC2C4) == 0 ? func_0032BFF0(TWB(tw, 0xC418) * 0x3D0 - 0x1D0, 0x1C, TWB(tw, 0xC2C0), 8)
          : TWB(tw, 0xC2C4) == 2 ? func_0032BFF0(0x1C, TWB(tw, 0xC418) * 0x3D0 - 0x1D0, TWB(tw, 0xC2C0), 8)
          : 0x1C;
        y = 0xF8;
    } else {
        if (TWB(tw, 0xC2C4) == 0) {
            w = func_0032BFF0(0, 0x1D0, TWB(tw, 0xC2C0), 8);
            h = func_0032BFF0(0x26, 0x58, TWB(tw, 0xC2C0), 8);
        } else if (TWB(tw, 0xC2C4) == 2) {
            w = func_0032BFF0(0x1D0, 0, TWB(tw, 0xC2C0), 8);
            h = func_0032BFF0(0x58, 0x26, TWB(tw, 0xC2C0), 8);
        } else {
            w = 0x1D0;
            h = 0x58;
        }
        x = (0x1D0 - w) * TWB(tw, 0xC418) + 0x1C;
        y = 0xF8;
    }
    func_003B3A60(x, y, 0, 3, w, h, 1);
    func_00147520(20.0f, tw + 0xC2CC, buf, 0x1B0, 0, 0);
    if (TWB(tw, 0xC41C) == 0) {
        if (TWB(tw, 0xC2C4) == 0)
            x = func_0032BFF0(TWB(tw, 0xC418) * 0x3D0 - 0x1D0, 0x1C, TWB(tw, 0xC2C0), 8);
        else if (TWB(tw, 0xC2C4) == 2)
            x = func_0032BFF0(0x1C, TWB(tw, 0xC418) * 0x3D0 - 0x1D0, TWB(tw, 0xC2C0), 8);
        else
            x = 0x1C;
    } else {
        x = 0x1C;
        if (TWB(tw, 0xC2C4) != 1)
            func_00120928(buf, TEXT_EMPTY);
    }
    g_0056CCA4[0] = 6;
    g_0056CCA4[1] = 6;
    g_0056CCA4[2] = 6;
    g_0056CCA4[3] = 6;
    g_0056CCC0[0] = 20.0f;
    g_0056CCC4[0] = 20.0f;
    func_00146270(buf, x + 0xC, 0x102, 3, 0);
    g_0056CCC0[0] = 16.0f;
    g_0056CCC4[0] = 16.0f;
    g_0056CCA4[0] = 5;
    g_0056CCA4[1] = 5;
    g_0056CCA4[2] = 5;
    g_0056CCA4[3] = 5;
}

/* 0x0032D0E0, 0x24 bytes, matching. */
void func_0032D0E0(void)
{
    func_0032C7F0();
    func_0032CD60();
}

/* 0x0032D110, 0x3C bytes, matching. Opens the windows (all closed, the script reset). */
void func_0032D110(void)
{
    func_0032C8F0();
    func_0032CEB0();
    func_0032B640();
    func_0032C890();
    func_0032CE10();
}

/* 0x0032D150, 0x24 bytes, matching. */
void func_0032D150(void)
{
    func_0032C8C0();
    func_0032CE80();
}

/* 0x0032D2F0, 0xC bytes, matching. */
void func_0032D2F0(int v)
{
    (*g_007B5E28) = v;
}

/* 0x0032D8B0, 0x48 bytes, matching. The list's first mode (with a sound). */
void func_0032D8B0(void)
{
    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
    (*g_007B5E28) = 1;
    (*g_007B5E30) = 0;
    (*g_007B5E34) = 0;
}

/* 0x0032D900, 0x48 bytes, matching. Its second mode. */
void func_0032D900(void)
{
    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
    (*g_007B5E28) = 0;
    (*g_007B5E30) = 1;
    (*g_007B5E34) = 0;
}

/* 0x0032D950, 0x68 bytes, matching. Its third mode. */
void func_0032D950(void)
{
    func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
    (*g_007B5E28) = 0;
    (*g_007B5E30) = 0;
    (*g_007B5E34) = 1;
    g_007B5E38[0] = 1;
    g_007B5E4A[0] = 0;
    g_007B5E4B[0] = 0;
    func_0028D5D0(0xC);
}

extern int g_0045D6E0, g_0045D6E8;   /* (small data) */
extern u8 g_0050074C[0x1A];
extern u8 g_00669DB2[], g_006935DC[];

/* 0x0032AE60, 0x19C bytes, matching. */
u16 *func_0032AE60(u16 *param_1)
{
    char buf[1040];
    int mode = func_0032EAA0();
    u8 *a = func_0032C050();
    u8 *b = func_0032C9D0();
    char *m;
    int o;
    int ok;

    *(u32 *)(b + 0xC2C4) = 2;
    *(u32 *)(a + 0x4EC8) = 2;
    *(u32 *)(a + 0x4ECC) = 2;
    func_00369880(0);
    func_0023AA10(0);
    switch (mode) {
    case 0:
        m = (char *)func_00390760(0x5C);
        break;
    case 1:
        m = (char *)func_00390760(0x5D);
        break;
    case 2:
        m = (char *)func_00390760(0x5E);
        break;
    case 3:
        *(u32 *)(a + 0x4ECC) = 2;
        func_00329D80(1);
        return param_1 + 0x10;
    case 4:
        *(u32 *)(a + 0x4ECC) = 2;
        func_00329D80(1);
        return param_1 + 0x10;
    default:
        return param_1 + 0x10;
    }
    o = func_0032E8E0(0);
    ok = o >= 0;
    if (ok)
        ok = o < 0x19F;
    if (!ok)
        return param_1 + 0x10;
    func_001204B0(buf, m, PS2_ADDR(func_002F2890(func_0032E8E0(0))));
    func_001AE9F0(1, buf, 1);
    g_0045D6DC = 2;
    func_0032A750(func_002F4080(func_0032E8E0(0)));
    g_0045D6E0 = 0x3C;
    return param_1 + 0x10;               /* (0x20 bytes) */
}

/* 0x0032BC30, 0x3B8 bytes, matching. */
int func_0032BC30(void)
{
    int ret;
    u8 *b;
    u8 *p;
    u16 pressed;

    ret = 5;
    b = func_0032C050();
    if (g_0045D6E8 == 0) {
        func_0032BBD0();
        g_0045D6E8 = 1;
        func_003A90D0(1);
        func_0017E0C0((*(u8 *)g_00669DB2 * 0x41) / 100 & 0xFF, 0xF);
    }
    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if ((func_0032CEE0() == 1 || func_0032CEE0() == 3) &&
        (func_0032C920(1) == 1 || func_0032C920(1) == 3) &&
        (func_0032C920(0) == 1 || func_0032C920(0) == 3)) {
        if (g_0045D6DC == 2) {
            g_0045D6E0 = g_0045D6E0 - 1;
            if (g_0045D6E0 < 1) {
                g_0045D6DC = 1;
            }
        }
        else if (g_0045D6DC != 0) {
            p = (u8 *)func_0030E0F0();
            if (g_0045D6DC == 1) {
                func_001AFC50(1);
                g_0045D6DC = 3;
            }
            if (*(u8 *)g_006935DC == 4) {
                *(u32 *)(p + 0x10) = 1;
                g_0045D6DC = 0;
            }
            else if (*(u8 *)g_006935DC == 5) {
                *(u32 *)(p + 0x10) = 0;
                g_0045D6DC = 0;
            }
            if (g_0045D6DC == 0) {
                func_001AFFB0(1);
                *(u32 *)(b + 0x4ECC) = 2;
                func_003A7C10();
                func_00329D80(1);
            }
        }
        else if (g_0045CFEC != -1) {
            func_00375B00();
            func_003752D0();
            if (func_00375B90() == 1) {
                g_0045CFEC = -1;
                func_00329D80(1);
            }
        }
        else if (*(int *)((u8 *)func_00329D60() + 0x34) == 2) {
            if ((pressed & 0x40) != 0) {
                func_00329D80(1);
            }
            if (func_00329D90() != 0) {
                func_0023AA10(0);
                func_00369880(0);
                func_0032C940(*(u32 *)(func_0032C050() + 0x4ED8), 0x37F, 0, 0, 0);
                func_0032C940(*(u32 *)(func_0032C050() + 0x4EDC), 0x37F, 1, 0, 0);
                p = func_0032C9D0();
                func_0032CF30(*(u32 *)(p + 0xC41C), 0x37F, *(u32 *)((u8 *)func_00329D60() + 0x2C), 0);
                func_003A90D0(0);
                func_0017E0C0(*(u8 *)g_00669DB2, 0xF);
            }
        }
        else if ((pressed & 0x40) != 0) {
            func_0032BBD0();
        }
    }
    if (func_0032CEE0() == 3 && func_0032C920(1) == 3 && func_0032C920(0) == 3 &&
        g_0045D6DC == 0 && g_0045CFEC == -1) {
        g_0045D6E8 = 0;
        ret = 0;
    }
    return ret;
}
