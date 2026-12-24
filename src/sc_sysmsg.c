/*
 * sc_sysmsg.c - the battle's system messages: a queue of 0x40 requests of 8 bytes at 0x005BC3A8
 * (u16 kind 1-0x14, 0x15 = free, then three u16 parameters) turned into officer lines and
 * announcements in the message window (original source file sc_sysmsg.c, referenced at
 * 0x0023ED90). Written so far: 0x0023C190-0x0023EF4C.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The message window object (`w`, 0x005BBF18) used here: +0x108 the announcement window kind,
 * +0x110 the officer line window kind, +0x114 the speaking officer, +0x118 / +0x120 / +0x124 line
 * flags, +0x11C the portrait, +0x128 the map marker kind, +0x12C / +0x12E the marker's name ids,
 * +0x130 the side, +0x134, +0x138 / +0x13C the marker position, +0x144 a number, +0x14C the
 * window mode.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002C4AE0   /* the original callers here pass the text pointer */
void func_002C4AE0(unsigned int *, char *);
#define TEXT_ARG(s) (s)
#else
#define TEXT_ARG(s) PS2_ADDR(s)
#endif
#define SW2E_FILE_SC_SYSMSG_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
extern ps2ptr g_005BA6BC_a;   /* message text tables */
#define g_005BA6BC ((u8 *)PS2_PTR(g_005BA6BC_a))
#define g_005BA6BC_SET(v) (g_005BA6BC_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6BC[];
#define g_005BA6BC (g_005BA6BC[0])
#define g_005BA6BC_a (*(ps2ptr *)&g_005BA6BC)
#define g_005BA6BC_SET(v) (g_005BA6BC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA6C0_a;   /* message text tables */
#define g_005BA6C0 ((u8 *)PS2_PTR(g_005BA6C0_a))
#define g_005BA6C0_SET(v) (g_005BA6C0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6C0[];
#define g_005BA6C0 (g_005BA6C0[0])
#define g_005BA6C0_a (*(ps2ptr *)&g_005BA6C0)
#define g_005BA6C0_SET(v) (g_005BA6C0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7B0_a;   /* message text tables */
#define g_005BA7B0 ((u8 *)PS2_PTR(g_005BA7B0_a))
#define g_005BA7B0_SET(v) (g_005BA7B0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7B0[];
#define g_005BA7B0 (g_005BA7B0[0])
#define g_005BA7B0_a (*(ps2ptr *)&g_005BA7B0)
#define g_005BA7B0_SET(v) (g_005BA7B0 = (v))
#endif
extern u8 *g_005BA6C4[];                 /* the officers' line texts, by kind */
extern u8 *g_005BA76C[];                 /* more line texts, by func_0023C190's group */
extern u8 g_005BD740[];                  /* scenario switches (8) */
extern u8 g_005BD742[];
extern u8 g_005BBF18[];                  /* the message window */
extern char g_005BBF20[];                /* its text */
extern u16 g_005BC3A8[0x40][4];          /* the message requests */
extern u8 g_005BA690[];                  /* the scenario object (the requests at +0x1D18) */
extern u32 g_005BA7BC[];                 /* the last officer kind that spoke */
extern u8 g_00669D60[];                  /* the settings */
extern u8 g_00669FAE[];
extern const char *g_0042E260[];         /* the sides' army names */
extern u32 g_0043D160[0x1A][4], g_0043D300[0x1A][2];
extern short g_0045CDE0;                 /* (small data) the generic officer name */
extern int g_0045D2A8;
extern int g_006AA5D8[];                 /* an int */
extern const char g_0043D3D0[], g_0043D3D8[], g_0043D410[];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)
#define UNIT(i) (g_00693970 + (i) * 0x88)
#define UNIT_FLAGS(u) (*(u32 *)((u) + 0x80))
#define TEXT(t, k) ((char *)(t) + ((int *)((t) + 4))[k])
#define W(w, off) (*(int *)((w) + (off)))
#define SETTINGS_FLAGS (*(u32 *)(g_00669D60 + 0x200))

void func_001204B0(char *to, const char *format, ...);
void func_00120928(char *to, const char *from);
int func_002D6F80(u16 a, u16 b);
int func_002D6F90(u16 a, u8 *o, u8 *pos, int side, u32 f);

int func_0023D6C0(u16 n);

/* Unit `u` is on the field (and not leaving, fleeing...). */
static inline int unit_active(u8 *u)
{
    int ok = 0;

    if ((UNIT_FLAGS(u) & 1) != 0) {
        if ((!((UNIT_FLAGS(u) & 0x8C40002) ? 1 : 0)) != 0)
            ok = 1;
    }
    return ok;
}
#define UNIT_ACTIVE(u) unit_active(u)

/* Unit `u`'s map position (where it stands or rides). */
static inline u8 *unit_pos(u8 *u)
{
    return (UNIT_FLAGS(u) & 0x20000) != 0 ? u + 0x30 : u + 0x28;
}

/* A map position (x, z) copied as one 64-bit value. */
typedef struct { u32 v[2]; } __attribute__((aligned(8))) Pos2;

/* Shows the announcement text (window mode 0, +0x134 `b`). */
static inline void show_sys(u8 *box, u8 *w, int b)
{
    W(w, 0x14C) = 0;
    W(w, 0x134) = b;
    func_0022EF90(box, W(w, 0x108), 0);
}

/* Shows officer `o`'s line (window mode 1). */
#define show_line(box, w, o, a120, a118, side) do { \
    W(w, 0x14C) = 1; \
    W(w, 0x114) = ((o) - g_005BA6A0) / 0x2C; \
    W(w, 0x11C) = (o)[6]; \
    W(w, 0x120) = (a120); \
    W(w, 0x118) = (a118); \
    W(w, 0x124) = 0; \
    W(w, 0x130) = (side); \
    func_0022EF90(box, W(w, 0x110), 1); \
} while (0)

/* Puts line `line` of kind `k` into `text` unless the lines are off; whether it did. */
static inline int say_line(u8 *w, char *text, u32 k, int line)
{
    if (g_005BD740[0] != 0)
        return 0;
    func_0022F120(w, (unsigned char *)(text), (u8 *)TEXT(g_005BA6C4[k], line), 0, 0);
    return 1;
}

/* Officer `o`'s line kind (0x21 and up shifted down by 9; 0x2A for none). */
static inline u32 line_kind(u8 *o)
{
    u32 k = o[5];

    if (k > 0x21)
        k -= 9;
    return k;
}

/* 0x0023C190, 0x164 bytes, matching. Officer `o`'s group of reply lines (by its kind). */
static u32 func_0023C190(u8 *o)
{
    u32 r;

    switch (o[5]) {
    case 6:
        r = 0;
        break;
    case 0xC:
        r = 1;
        break;
    case 0x1A:
        r = 2;
        break;
    case 0x1B:
        r = 3;
        break;
    case 0x1C:
        r = 4;
        break;
    case 0x1D:
        r = 5;
        break;
    case 0x1E:
        r = 6;
        break;
    case 0x1F:
        r = 7;
        break;
    case ' ':
        r = 8;
        break;
    case '!':
        r = 9;
        break;
    case '$':
        r = 0xA;
        break;
    case '%':
        r = 0xB;
        break;
    case '&':
        r = 0xC;
        break;
    case 0x27:
        r = 0xD;
        break;
    case '(':
        r = 0xE;
        break;
    case ')':
        r = 0xF;
        break;
    case '*':
        r = 0x10;
        break;
    default:
        r = 0xD;
        break;
    }
    return r;
}

/* 0x0023C300, 0x104 bytes, matching. Whether officer `a` has a special line for officer `b` (its line
 * number moves by three for each table step). */
static int func_0023C300(int *line, u8 *a, u8 *b)
{
    u32 ka, kb, k;

    if (g_005BD742[0] != 0)
        return 0;
    ka = a[6];
    kb = b[6];
    if (ka < 0x1A) {
        for (k = 0; k < 4; k++) {
            if (kb == g_0043D160[ka][k]) {
                *line += k * 3;
                return 1;
            }
            if (ka == 7 && k == 0) {
                switch (kb) {
                case 5:
                case 6:
                case 10:
                case 0xF:
                case 0x15:
                case 0x17:
                    *line += k * 3;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* 0x0023C410, 0x1B4 bytes, matching. A side 0 unit (groups 0x46-) of an officer bound to player `p`'s
 * officer (or whether unit `u` is one). */
static u8 *func_0023C410(int p, u8 *u)
{
    u32 kind, k;

    if (g_005BD742[0] != 0)
        return 0;
    kind = *(u32 *)(g_00669D60 + p * 0x48 + 0x88);
    if (kind >= 0x1A)
        return 0;
    if (u != 0) {
        u8 *o = PS2_LOADP(u8 *, (u + 8));

        for (k = 0; k < 2; k++) {
            if (o[6] == g_0043D300[kind][k])
                return u;
        }
    } else {
        u32 r = RANDOM() & 1;

        for (k = 0; k < 2; k++) {
            u32 o = g_0043D300[kind][(r + k) & 1], j;
            u8 **g;

            if (o >= 0x19F)
                continue;
            for (g = (u8 **)g_006A1D58[0x46], j = 0x46; j < 0x47; j++, g = (u8 **)((u8 *)g + 0x68)) {
                u8 *x;

                if ((((u32 *)g)[0x19] & 1) == 0)
                    continue;
                x = PS2_LOADP(u8 *, g);
                if (UNIT_ACTIVE(x) && (UNIT_FLAGS(x) & 4) == 0 && x[0x79] == 0 && o == (PS2_LOADP(u8 *, (x + 8)))[6])
                    return x;
            }
        }
    }
    return 0;
}

/* 0x0023C5D0, 0xC4 bytes, matching. Request 0x14: a player's group event (kept while it waits). */
int func_0023C5D0(u8 *t, u16 *a)
{
    u8 *u;

    if (g_0045D2A8 != 0 && a[1] == g_006AA5D8[0])
        return 0;
    u = UNIT(a[1]);
    if ((UNIT_FLAGS(u) & 1) == 0)
        return 1;
    if (func_002D6F80(a[0], a[1]) == 0)
        return 1;
    if ((UNIT_FLAGS(u) & 6) == 0)
        return 1;
    *t |= 0x10;
    return 1;
}

/* 0x0023C6A0, 0xCC bytes, matching. Request 0x13: a side 1 unit's event. */
void func_0023C6A0(u8 *t, u16 *a)
{
    u8 *u = UNIT(a[1]);
    u32 f = UNIT_FLAGS(u);

    if (UNIT_ACTIVE(u) && (f & 4) == 0 && u[0x79] != 0) {
        u16 id = a[0];
        u8 *o = PS2_LOADP(u8 *, (u + 8));
        u32 g = f & 0x200;

        if (func_002D6F90(id, o, unit_pos(u), u[0x79], g) != 0)
            *t |= 0x10;
    }
}

/* 0x0023C770, 0xA4 bytes, matching. Request 0x12: announcement 0x13 with player 0's officer. */
void func_0023C770(u8 *box, u8 *w, char *text)
{
    char name[256], fmt[256];
    u8 *u;

    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6BC, 0x13), 0, 0);
    u = func_0035DCD0(0);
    func_0019B170(name, *PS2_LOADP(u16 *, (u + 8)), (PS2_LOADP(u16 *, (u + 8)))[1]);
    func_001204B0(text, fmt, name);
    show_sys(box, w, 1);
}

/* 0x0023C820, 0x6C bytes, matching. Request 0x11: announcement 0x12. */
void func_0023C820(u8 *box, u8 *w, char *text)
{
    func_0022F120(w, (unsigned char *)(text), (u8 *)TEXT(g_005BA6BC, 0x12), 0, 0);
    show_sys(box, w, 1);
}

/* 0x0023C890, 0x1B4 bytes, matching. Request 0x10: a side 1 officer's challenge (lines 0xB-0xD). */
void func_0023C890(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *u = UNIT(a[0]), *o;
    u32 k;

    if (!UNIT_ACTIVE(u))
        return;
    if ((UNIT_FLAGS(u) & 4) != 0)
        return;
    if (u[0x79] == 0)
        return;
    o = PS2_LOADP(u8 *, (u + 8));
    k = line_kind(o);
    if (k >= 0x2A)
        return;
    if (!say_line(w, text, k, RANDOM() % 3 + 0xB))
        return;
    show_line(box, w, o, 0, 1, u[0x79]);
}

/* 0x0023CA50, 0x200 bytes. Request 0xF: a side 0 officer answers a player (lines 9, 10, 0x10 or a
 * special one). */
void func_0023CA50(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *u = UNIT(a[1]), *o, *p;
    u32 k;
    int line;

    if (!UNIT_ACTIVE(u))
        return;
    if ((UNIT_FLAGS(u) & 4) != 0)
        return;
    if (u[0x79] != 0)
        return;
    o = PS2_LOADP(u8 *, (u + 8));
    p = PS2_LOADP(u8 *, (func_0035DCD0(a[0]) + 8));
    k = line_kind(o);
    if (k >= 0x2A)
        return;
    if (func_0023C410(a[0], u) != 0) {
        line = 0x10;
        func_0023C300(&line, o, p);
    } else if (o[4] < p[4])
        line = 9;
    else
        line = 10;
    if (!say_line(w, text, k, line))
        return;
    show_line(box, w, o, 1, 0, u[0x79]);
}

/* 0x0023CC50, 0xE0 bytes, matching. Request 0xE: the narrator's line at unit `a`. */
void func_0023CC50(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *u;

    func_0022F120(w, (unsigned char *)(text), (u8 *)TEXT(g_005BA7B0, 0), 0, 0);
    u = UNIT(a[0]);
    func_00183670(PS2_ADDR((float *)unit_pos(u)));
    W(w, 0x14C) = 1;
    W(w, 0x114) = 0x1E4;
    W(w, 0x11C) = g_005BA6A0[0x5336];
    W(w, 0x120) = 0;
    W(w, 0x118) = 0;
    W(w, 0x124) = 0;
    W(w, 0x130) = u[0x79];
    func_0022EF90(box, W(w, 0x110), 1);
}

/* 0x0023CD30, 0x128 bytes, matching. Request 0xD: unit `a`'s officer's reply (one of two). */
void func_0023CD30(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *o = PS2_LOADP(u8 *, (UNIT(a[0]) + 8));
    u32 k = func_0023C190(o);
    int line;

#ifdef SW2E_PC
    line = (RANDOM() & 1) == 0 ? 0 : 1;
#else
    line = (int)((RANDOM() & 1) == 0 ? (void *)0 : (void *)1);
#endif
    func_0022F120(w, (unsigned char *)(text), (u8 *)TEXT(g_005BA76C[k], line), 0, 0);
    W(w, 0x14C) = 1;
    W(w, 0x114) = (o - g_005BA6A0) / 0x2C;
    W(w, 0x11C) = o[6];
    W(w, 0x120) = 3;
    W(w, 0x118) = 0;
    W(w, 0x124) = 0;
    func_0022EF90(box, W(w, 0x110), 1);
}

/* 0x0023CE60, 0x100 bytes, matching. Request 0xC: announcement 5 with unit `a`'s officer. */
void func_0023CE60(u8 *box, u8 *w, char *text, u16 *a)
{
    Pos2 pos;
    char name[264], fmt[256];
    u8 *u;

    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6BC, 5), 0, 0);
    u = UNIT(a[0]);
    func_0019B170(name, *PS2_LOADP(u16 *, (u + 8)), (PS2_LOADP(u16 *, (u + 8)))[1]);
    func_001204B0(text, fmt, name);
    pos = *(Pos2 *)unit_pos(u);
    func_00183670(PS2_ADDR((float *)pos.v));
    func_002C4AE0(pos.v, TEXT_ARG(text));
    show_sys(box, w, 1);
}

/* 0x0023CF60, 0x224 bytes, matching. Request 0xB: a player's officer (or a bound one, or player 1's) on its
 * merit `a[1]` (lines 1-3, 0xE). */
void func_0023CF60(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *pu = func_0035DCD0(a[0]), *po = PS2_LOADP(u8 *, (pu + 8)), *o = po;
    int line;
    u32 k;

    if (a[1] % 1000 < 100) {
        if ((SETTINGS_FLAGS & 4) != 0) {
            line = 1;
        } else {
            u8 *x = func_0023C410(a[0], 0);

            if (x != 0) {
                o = PS2_LOADP(u8 *, (x + 8));
                line = 0xE;
                func_0023C300(&line, o, po);
                goto speak;
            }
            {
                u8 *q = func_001B9330(0);

                if (q != 0 && pu != q) {
                    line = 2;
                    pu = q;
                    o = PS2_LOADP(u8 *, (q + 8));
                } else {
                    line = 1;
                }
            }
        }
    } else {
        line = 3;
    }
speak:
    k = line_kind(o);
    if (k >= 0x2A)
        return;
    if (!say_line(w, text, k, line))
        return;
    if ((*(u32 *)(pu + 0x84) & 0x8000) == 0)
        func_00183670(PS2_ADDR((float *)unit_pos(pu)));
    show_line(box, w, o, 1, 0, pu[0x79]);
}

/* 0x0023D190, 0x11C bytes, matching. Request 10: announcement 6 with a player's officer and its count (in
 * hundreds). */
void func_0023D190(u8 *box, u8 *w, char *text, u16 *a)
{
    char name[256], fmt[256];
    u8 *u = func_0035DCD0(a[0]);
    u16 *n = PS2_LOADP(u16 *, (u + 8));

    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6BC, 6), 0, 0);
    func_0019B170(name, n[0], n[1]);
    func_001204B0(text, fmt, name, a[1] / 100 * 100);
    func_00183670(PS2_ADDR((float *)unit_pos(u)));
    show_sys(box, w, 0);
}

/* 0x0023D2B0, 0x244 bytes, matching. Request 9: a unit's count (in fifties) with a map marker (texts
 * 0x11-0x13 by side). */
void func_0023D2B0(u8 *box, u8 *w, char *text, u16 *a)
{
    Pos2 pos, at;
    char name[256], fmt[256];
    u8 *u = UNIT(a[0]);
    u32 side;
    u16 n0, n1;
    int k, v;

    if (!UNIT_ACTIVE(u))
        return;
    side = u[0x79];
    switch (side) {
    case 0:
        k = 0x11;
        break;
    case 1:
        k = 0x12;
        break;
    case 2:
        k = 0x13;
        break;
    default:
        return;
    }
    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6C0, k), 0, 0);
    n0 = (PS2_LOADP(u16 *, (u + 8)))[0];
    n1 = (PS2_LOADP(u16 *, (u + 8)))[1];
    func_0019B170(name, n0, n1);
    v = a[1] / 0x32 * 0x32;
    func_001204B0(text, fmt, name, v);
    if ((*(u32 *)(u + 0x84) & 0x8000) != 0) {
        *(float *)&pos.v[0] = -1.0f;
        *(float *)&pos.v[1] = -1.0f;
        at = pos;
    } else {
        pos = *(Pos2 *)unit_pos(u);
        func_001F0960((float *)pos.v, (float *)&at.v[0], (float *)&at.v[1]);
    }
    W(w, 0x128) = 5;
    *(u16 *)(w + 0x12C) = n0;
    *(u16 *)(w + 0x12E) = n1;
    W(w, 0x130) = side;
    W(w, 0x120) = 1;
    *(float *)(w + 0x138) = *(float *)&at.v[0];
    *(float *)(w + 0x13C) = *(float *)&at.v[1];
    W(w, 0x144) = v;
    func_002C4AE0(pos.v, TEXT_ARG(text));
    W(w, 0x14C) = 3;
    func_0022EF90(box, 0, 3);
}

/* 0x0023D500, 0x1BC bytes, matching. Request 8: a side 0 officer's line 9. */
void func_0023D500(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *u = UNIT(a[0]), *o;
    u32 k;

    if (!UNIT_ACTIVE(u))
        return;
    if ((UNIT_FLAGS(u) & 4) != 0)
        return;
    if (u[0x79] != 0)
        return;
    o = PS2_LOADP(u8 *, (u + 8));
    k = line_kind(o);
    if (k >= 0x2A)
        return;
    if (!say_line(w, text, k, 8))
        return;
    if ((*(u32 *)(u + 0x84) & 0x8000) == 0)
        func_00183670(PS2_ADDR((float *)unit_pos(u)));
    show_line(box, w, o, 3, 0, u[0x79]);
}

/* 0x0023D6C0, 0x44 bytes, matching. Whether name id `n` is the generic officer's. */
int func_0023D6C0(u16 n)
{
    u16 ids[1];
    u32 k;

    ids[0] = g_0045CDE0;
    for (k = 0; k < 1; k++) {
        if (n == ids[k])
            return 1;
    }
    return 0;
}

/* 0x0023D710, 0x1B4 bytes, matching. Request 7: announcement 4 with a side 0 officer ("A ..." for the
 * generic one). */
void func_0023D710(u8 *box, u8 *w, char *text, u16 *a)
{
    Pos2 pos;
    char name[264], fmt[256];
    u8 *u = UNIT(a[0]);
    u16 *n;
    u16 id;
    u32 f = UNIT_FLAGS(u);

    if (!UNIT_ACTIVE(u))
        return;
    if ((f & 4) != 0)
        return;
    if (u[0x79] != 0)
        return;
    n = PS2_LOADP(u16 *, (u + 8));
    if ((*(u32 *)(u + 0x84) & 0x8000) != 0) {
        *(float *)&pos.v[0] = -1.0f;
        *(float *)&pos.v[1] = -1.0f;
    } else
        pos = *(Pos2 *)unit_pos(u);
    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6BC, 4), 0, 0);
    id = n[0];
    func_0019B170(name, id, n[1]);
    func_001204B0(text, fmt, name);
    if (func_0023D6C0(id) != 0) {
        func_001204B0(fmt, g_0043D3D0, text);
        func_00120928(text, fmt);
    }
    if ((*(u32 *)(u + 0x84) & 0x8000) == 0)
        func_00183670(PS2_ADDR((float *)pos.v));
    func_002C4AE0(pos.v, TEXT_ARG(text));
    show_sys(box, w, 0);
}

/* 0x0023D8D0, 0x2B0 bytes. Request 6: group `a`'s leader with a map marker (texts 10-0xF by side
 * and `a[1]`). */
void func_0023D8D0(u8 *box, u8 *w, char *text, u16 *a)
{
    char fmt[256], name[256];
    u8 **g = (u8 **)g_006A1D58[a[0]], *u;
    u16 *n;
    u32 side, pos[2], at[2];
    int k;

    if ((((u32 *)g)[0x19] & 1) == 0 || (u = PS2_LOADP(u8 *, g)) == 0 || !UNIT_ACTIVE(u))
        return;
    side = u[0x79];
    n = PS2_LOADP(u16 *, (u + 8));
    if (side == 2)
        k = a[1] == 0 ? 0xF : 0xC;
    else if (side == 1)
        k = a[1] == 0 ? 0xE : 0xB;
    else if (side == 0)
        k = a[1] == 0 ? 0xD : 10;
    else
        return;
    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6C0, k), 0, 0);
    func_0019B170(name, n[0], n[1]);
    func_001204B0(text, fmt, name);
    pos[0] = ((u32 *)unit_pos(u))[0];
    pos[1] = ((u32 *)unit_pos(u))[1];
    W(w, 0x11C) = *(u8 *)(n + 3);
    if (a[1] == 0) {
        W(w, 0x128) = 4;
        W(w, 0x120) = 3;
    } else {
        W(w, 0x128) = 3;
        W(w, 0x120) = 1;
    }
    *(u16 *)(w + 0x12C) = n[0];
    *(u16 *)(w + 0x12E) = n[1];
    W(w, 0x130) = side;
    if ((*(u32 *)(u + 0x84) & 0x8000) == 0) {
        func_001F0960((float *)(pos), (float *)&at[0], (float *)&at[1]);
    } else {
        *(float *)&pos[0] = -1.0f;
        *(float *)&pos[1] = -1.0f;
        *(float *)&at[0] = -1.0f;
        *(float *)&at[1] = -1.0f;
    }
    W(w, 0x138) = at[0];
    W(w, 0x13C) = at[1];
    W(w, 0x14C) = 3;
    func_002C4AE0(pos, TEXT_ARG(text));
    func_0022EF90(box, 0, 3);
}

/* 0x0023DB80, 0x54 bytes, matching. Request 5: a map marker only (kind 6 / 7). */
void func_0023DB80(u8 *box, u8 *w, u16 *a)
{
    W(w, 0x128) = !a[1] ? 7 : 6;
    W(w, 0x130) = a[0];
    *(float *)(w + 0x138) = -1.0f;
    *(float *)(w + 0x13C) = -1.0f;
    W(w, 0x14C) = 3;
    func_0022EF90(box, 0, 3);
}

/* 0x0023DBE0, 0x1F8 bytes, matching. Request 4: side `a[2]`'s army at a base (texts 5, 7, 9). */
void func_0023DBE0(u8 *box, u8 *w, char *text, u16 *a)
{
    char fmt[256];
    u8 *b;
    float at[2];
    int k;
    int one = a[2] == 1;      /* (side 1 tested once more in each case) */

    switch (a[2]) {
    case 0:
        k = 7;
        break;
    case 1:
        k = one ? 5 : 8;
        break;
    case 2:
        k = one ? 6 : 9;
        break;
    default:
        return;
    }
    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6C0, k), 0, 0);
    func_001204B0(text, fmt, g_0042E260[g_00669FAE[a[2]]]);
    b = UNIT(a[0]);
    W(w, 0x128) = 0;
    W(w, 0x130) = a[2];
    b = (u8 *)PS2_PTR(func_00215480(PS2_ADDR(b + 0x40)));
    if (b != 0) {
        u8 c[4];

        func_00215520(b, (short unsigned int *)(c));
        at[0] = (float)(int)c[0] * 5000.0f + 2500.0f;
        at[1] = (float)(int)c[1] * 5000.0f + 2500.0f;
    } else {
        at[0] = -1.0f;
        at[1] = -1.0f;
    }
    *(float *)(w + 0x138) = at[0];
    *(float *)(w + 0x13C) = at[1];
    func_002C4AE0((unsigned int *)(at), TEXT_ARG(text));
    W(w, 0x14C) = 3;
    func_0022EF90(box, 0, 3);
}

/* 0x0023DDE0, 0x3F0 bytes. Request 3: unit `a[1]` beat (or, `a[0]`, lost to) the unit it was
 * fighting (texts 7-0x11 by side). */
void func_0023DDE0(u8 *box, u8 *w, char *text, short *a)
{
    char tmp[256], fmt[256], nb[256], na[264];
    u8 *u = UNIT((u16)a[1]), *t;
    u16 ti = *(u16 *)(u + 0x4A), *n, *m;
    u32 f800, pos[2];
    int lost, k;
    u8 side;

    if (ti == 0x1AD)
        return;
    t = UNIT(ti);
    f800 = UNIT_FLAGS(t) & 0x800;
    side = u[0x79];
    lost = a[0] != 0;
    if (side == 2) {
        if (f800 == 0)
            k = lost ? 0x11 : 10;
        else
            k = lost ? 0xC : 8;
    } else if (side == 1) {
        if (f800 == 0)
            k = lost ? 0x10 : 9;
        else
            k = lost ? 0xE : 7;
    } else if (side == 0) {
        if (f800 == 0)
            k = 0xF;
        else
            k = a[0] == 1 ? 0xB : 0xD;
    } else {
        return;
    }
    func_0022F120(w, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6BC, k), 0, 0);
    n = PS2_LOADP(u16 *, (u + 8));
    if ((UNIT_FLAGS(t) & 0x180) != 0)
        t = func_0035DCD0((UNIT_FLAGS(t) & 0x80) == 0);
    m = PS2_LOADP(u16 *, (t + 8));
    func_0019B170(na, n[0], n[1]);
    func_0019B170(nb, m[0], m[1]);
    switch (k) {
    case 7:
    case 8:
        if (func_0023D6C0(n[1]) != 0) {
            func_001204B0(tmp, g_0043D3D8, na);
            func_00120928(na, tmp);
        }
        if (func_0023D6C0(m[1]) != 0) {
            func_001204B0(tmp, g_0043D3D0, nb);
            func_00120928(nb, tmp);
        }
        func_001204B0(text, fmt, nb, na);
        break;
    case 9:
    case 10:
        func_001204B0(text, fmt, na);
        break;
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
        if (func_0023D6C0(n[1]) != 0) {
            func_001204B0(tmp, g_0043D3D0, na);
            func_00120928(na, tmp);
        }
        if (func_0023D6C0(m[1]) != 0) {
            func_001204B0(tmp, g_0043D3D8, nb);
            func_00120928(nb, tmp);
        }
        func_001204B0(text, fmt, na, nb);
        break;
    case 0xF:
    case 0x10:
    case 0x11:
        if (func_0023D6C0(n[1]) != 0) {
            func_001204B0(fmt, g_0043D3D0, text);
            func_00120928(text, fmt);
        }
        func_001204B0(text, fmt, na);
        break;
    default:
        return;
    }
    pos[0] = ((u32 *)unit_pos(u))[0];
    pos[1] = ((u32 *)unit_pos(u))[1];
    if ((*(u32 *)(u + 0x84) & 0x8000) == 0)
        func_00183670(PS2_ADDR((float *)pos));
    func_002C4AE0(pos, TEXT_ARG(text));
    show_sys(box, w, 0);
}

/* 0x0023E620, 0x220 bytes, matching. Request 1: officer kind `a[0] + 0x24E` speaks to a player, then the
 * player's reaction above unit `a[1]`. */
void func_0023E620(u8 *box, u8 *w, char *text, u16 *a)
{
    Pos2 pos;
    u8 f[344];
    char name[256], fmt[256], out[256];
    u8 *o = g_005BA6A0 + (a[0] + 0x24E) * 0x2C, *p, *u;
    u32 k = line_kind(o);
    int t;

    if (k >= 0x2A)
        return;
    if (!say_line(w, text, k, 0))
        return;
    p = func_0035DCD0(a[0]);
    func_00183670(PS2_ADDR((float *)unit_pos(p)));
    u = UNIT(a[1]);
    pos = *(Pos2 *)unit_pos(u);
    t = (int)(u[0x79] == 1 ? (void *)0 : (void *)1);
    func_0022F120(f, (unsigned char *)(fmt), (u8 *)TEXT(g_005BA6C0, t), 0, 0);
    func_0019B170(name, (PS2_LOADP(u16 *, (u + 8)))[0], (PS2_LOADP(u16 *, (u + 8)))[1]);
    func_001204B0(out, fmt, name);
    func_002C4AE0(pos.v, TEXT_ARG(out));
    show_line(box, w, o, 1, 0, p[0x79]);
}

/* 0x0023E1D0, 0x450 bytes. Request 2: an officer's comment. Picks, among the 0x47
 * battle bases, an active allied unit of the speaker's side (a[0] -> 0x35DCD0) holding a base other
 * than the last one commented (0x5BA7BC), by rolls; chooses the line (0x23C300, else 5/6/7),
 * points the camera? at the unit (0x183670) and shows the line. */
void func_0023E1D0(u8 *box, u8 *w, char *text, u16 *a)
{
    u8 *me;
    u8 *po;
    u8 *u;
    u8 *o;
    u8 **g;
    u8 *x;
    u8 *xo;
    u32 side;
    u32 f;
    u32 k;
    int line;
    int picked;
    u32 i;

    if ((SETTINGS_FLAGS & 0x4000000) != 0)
        return;
    me = func_0035DCD0(a[0]);
    po = PS2_LOADP(u8 *, (me + 8));
    side = me[0x79];
    u = 0;
    picked = 0;
    for (g = (u8 **)g_006A1D58, i = 0; i < 0x47; i++, g = (u8 **)((u8 *)g + 0x68)) {
        if ((((u32 *)g)[0x19] & 1) == 0)
            continue;
        x = PS2_LOADP(u8 *, g);
        f = UNIT_FLAGS(x);
        if ((f & 0x30) != 0)
            continue;
        if ((f & 0x180) != 0)
            continue;
        if (!((f & 1) != 0 && ((f & 0x8C40002) != 0) ^ 1))
            continue;
        if (side != x[0x79])
            continue;
        if ((f & 0x400) == 0)
            continue;
        xo = PS2_LOADP(u8 *, (x + 8));
        if (g_005BA7BC[0] == xo[6])
            continue;
        o = xo;
        u = x;
        line = 0xF;
        if (func_0023C300(&line, xo, po) != 0 && RANDOM() % 100 < 40) {
            picked = 1;
            break;
        }
        if ((UNIT_FLAGS(x) & 0x200) != 0 && RANDOM() % 100 < 40)
            break;
        if ((u32)((PS2_LOADP(u8 *, (x + 8)) - g_005BA6A0) / 0x2C) < 40 && RANDOM() % 100 < 40)
            break;
        if (RANDOM() % 100 < 20)
            break;
    }
    if (u == 0)
        return;
    if (!picked) {
        line = 0xF;
        if (func_0023C300(&line, o, po) == 0) {
            if (o[4] < po[4])
                line = 5;
            else
                line = (RANDOM() & 1) != 0 ? 6 : 7;
        }
    }
    k = line_kind(o);
    if (k >= 0x2A)
        return;
    if (!say_line(w, text, k, line))
        return;
    if ((*(u32 *)(u + 0x84) & 0x8000) == 0)
        func_00183670(PS2_ADDR((float *)unit_pos(u)));
    W(w, 0x14C) = 1;
    W(w, 0x114) = (o - g_005BA6A0) / 0x2C;
    W(w, 0x11C) = o[6];
    W(w, 0x120) = 1;
    W(w, 0x118) = 0;
    W(w, 0x124) = 0;
    W(w, 0x130) = u[0x79];
    g_005BA7BC[0] = o[6];
    func_0022EF90(box, W(w, 0x110), 1);
}

#ifndef SW2E_PC
/* The message window (its text at +0x8) and the scenario object, as the original sees them. */
typedef struct {
    u8 head[8];
    char text[256];
} MsgWindowView;
extern MsgWindowView g_005BBF18_w;
extern struct { u8 b[0x2000]; } g_005BA690_o;
#endif

/* 0x0023E840, 0x2C0 bytes, matching. Runs message request `t[2]` (timer `t`); whether it is done. */
int func_0023E840(u8 *t)
{
#ifdef SW2E_PC
    u16 *r = g_005BC3A8[t[2]];
    u8 *w = g_005BBF18;
    char *s = g_005BBF20;
#else
    u16 *r = (u16 *)((u8 *)&g_005BA690_o + t[2] * 8 + 0x1D18);
    u8 *w = (u8 *)&g_005BBF18_w;
    char *s = (char *)w + 8;
#endif

    func_00120928(s, g_0043D410);
    switch (r[0]) {
    case 1:
        func_0023E620(t, w, s, r + 1);
        break;
    case 2:
        func_0023E1D0(t, w, s, r + 1);
        break;
    case 3:
        func_0023DDE0(t, w, s, (short *)(r + 1));
        break;
    case 4:
        func_0023DBE0(t, w, s, r + 1);
        break;
    case 5:
        func_0023DB80(t, w, r + 1);
        break;
    case 6:
        func_0023D8D0(t, w, s, r + 1);
        break;
    case 7:
        func_0023D710(t, w, s, r + 1);
        break;
    case 8:
        func_0023D500(t, w, s, r + 1);
        break;
    case 9:
        func_0023D2B0(t, w, s, r + 1);
        break;
    case 10:
        func_0023D190(t, w, s, r + 1);
        break;
    case 0xB:
        func_0023CF60(t, w, s, r + 1);
        break;
    case 0xC:
        func_0023CE60(t, w, s, r + 1);
        break;
    case 0xD:
        func_0023CD30(t, w, s, r + 1);
        break;
    case 0xE:
        func_0023CC50(t, w, s, r + 1);
        break;
    case 0xF:
        func_0023CA50(t, w, s, r + 1);
        break;
    case 0x10:
        func_0023C890(t, w, s, r + 1);
        break;
    case 0x11:
        func_0023C820(t, w, s);
        break;
    case 0x12:
        func_0023C770(t, w, s);
        break;
    case 0x13:
        func_0023C6A0(t, r + 1);
        break;
    case 0x14:
        if (func_0023C5D0(t, r + 1) == 0)
            return 0;
        break;
    }
    r[0] = 0x15;
    return 1;
}

/* 0x0023EB00, 0x40 bytes, matching. The first free request (0x40 for none). */
static u32 func_0023EB00(void)
{
    u32 k;

    for (k = 0; k < 0x40; k++) {
        if (g_005BC3A8[k][0] >= 0x15)
            return k;
    }
    return 0x40;
}

/* 0x0023EB40, 0xEC bytes, matching. Queues message request `r` to show after `delay` (only some kinds in
 * the flag-4 mode, none in the flag-8 one). */
void func_0023EB40(short *r, int delay, int c)
{
    u32 k;

    if ((SETTINGS_FLAGS & 8) != 0)
        return;
    if ((SETTINGS_FLAGS & 4) != 0) {
        switch (*(u16 *)r) {
        case 1:
        case 0xC:
        case 0xD:
        case 0x11:
        case 0x12:
            break;
        default:
            return;
        }
    }
    k = func_0023EB00();
    if (k >= 0x40)
        return;
    func_00118AC0((unsigned int *)(g_005BA690 + k * 8 + 0x1D18), (unsigned char *)(r), 8);
    func_00183410(1, k, 3, delay, c);
}

#ifdef SW2E_PC
extern ps2ptr g_005BA6B8_a;                   /* the battle text file */
#define g_005BA6B8 ((u8 *)PS2_PTR(g_005BA6B8_a))
#define g_005BA6B8_SET(v) (g_005BA6B8_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6B8[];
#define g_005BA6B8 (g_005BA6B8[0])
#define g_005BA6B8_a (*(ps2ptr *)&g_005BA6B8)
#define g_005BA6B8_SET(v) (g_005BA6B8 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7B4_a;
#define g_005BA7B4 ((u8 *)PS2_PTR(g_005BA7B4_a))
#define g_005BA7B4_SET(v) (g_005BA7B4_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7B4[];
#define g_005BA7B4 (g_005BA7B4[0])
#define g_005BA7B4_a (*(ps2ptr *)&g_005BA7B4)
#define g_005BA7B4_SET(v) (g_005BA7B4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7B8_a;
#define g_005BA7B8 ((u8 *)PS2_PTR(g_005BA7B8_a))
#define g_005BA7B8_SET(v) (g_005BA7B8_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7B8[];
#define g_005BA7B8 (g_005BA7B8[0])
#define g_005BA7B8_a (*(ps2ptr *)&g_005BA7B8)
#define g_005BA7B8_SET(v) (g_005BA7B8 = (v))
#endif
extern const char g_0043D478[];

/* 0x0023EC30, 0x64 bytes, matching. Loads the requests from a save image; its end. */
u8 *func_0023EC30(u8 *p)
{
    u32 k;
    u8 *r = g_005BA690;

    for (k = 0; k < 0x40; k++, p += 8, r += 8)
        func_00118AC0((unsigned int *)(r + 0x1D18), p, 8);
    return p;
}

/* 0x0023ECA0, 0x64 bytes, matching. Saves them. */
u8 *func_0023ECA0(u8 *p)
{
    u32 k;
    u8 *r = g_005BA690;

    for (k = 0; k < 0x40; k++, p += 8, r += 8)
        func_00118AC0((unsigned int *)(p), r + 0x1D18, 8);
    return p;
}

/* 0x0023ED10, 0x8 bytes, matching. */
void func_0023ED10(void)
{
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0023ED20, 0x48 bytes, matching. Empties the requests. */
void func_0023ED20(void)
{
    u32 k;

    for (k = 0; k < 0x40; k++)
        g_005BC3A8[k][0] = 0x15;
}
#pragma pop

/* 0x0023ED70, 0x20 bytes, matching. Frees the battle text file. */
void func_0023ED70(void)
{
    func_00102EC0(g_005BA6B8);
}

#ifndef SW2E_PC
/* The battle texts found in their file (0x005BA6B8). */
typedef struct {
    u8 *file;
    u8 *announce;                    /* (+0x4) 0x005BA6BC */
    u8 *markers;                     /* (+0x8) 0x005BA6C0 */
    u8 *lines[0x2A];                 /* (+0xC) 0x005BA6C4: the officers' lines, by kind */
    u8 *replies[0x11];               /* (+0xB4) 0x005BA76C: the reply groups */
    u8 *more[3];                     /* (+0xF8) 0x005BA7B0 */
    u32 last_kind;                   /* (+0x104) 0x005BA7BC */
} BattleTexts;
extern BattleTexts g_005BA6B8_o;
#endif

/* 0x0023ED90, 0x1B8 bytes, matching. Loads the battle text file and finds its text tables (by offsets):
 * announcements, markers, 42 officer kinds' lines, 17 reply groups and three more. */
#pragma push
#pragma opt_unroll_loops on
void func_0023ED90(void)
{
#ifdef SW2E_PC
    u8 *f = func_001026D0(1, 0x32, 0, 1, 0, 0, g_0043D478, 0x65E);
    int *t;
    u32 k;

    g_005BA6BC_SET(f + *(int *)(f + 4));
    g_005BA6C0_SET(f + *(int *)(f + 0xC));
    g_005BA6B8_SET(f);
    t = (int *)(f + *(int *)(f + 0x14));
    for (k = 0; k < 0x2A; k++)
        g_005BA6C4[k] = (u8 *)t + t[k * 2];
    t = (int *)(f + *(int *)(f + 0x1C));
    for (k = 0; k < 0x11; k++)
        g_005BA76C[k] = (u8 *)t + t[k * 2];
    g_005BA7B0_SET(f + *(int *)(f + 0x24));
    g_005BA7B4_SET(f + *(int *)(f + 0x2C));
    g_005BA7BC[0] = 0x40;
    g_005BA7B8_SET(f + *(int *)(f + 0x34));
#else
    BattleTexts *o = (BattleTexts *)(u8 *)&g_005BA6B8_o;
    u8 *f;
    int *h;
    int *t;
    u32 k;

    f = func_001026D0(1, 0x32, 0, 1, 0, 0, g_0043D478, 0x65E);
    o->file = f;
    h = (int *)(f + 4);
    o->announce = f + h[0];
    o->markers = f + h[2];
    t = (int *)(f + h[4]);
    for (k = 0; k < 0x2A; k++)
        o->lines[k] = (u8 *)t + t[k * 2];
    t = (int *)(f + h[6]);
    for (k = 0; k < 0x11; k++)
        o->replies[k] = (u8 *)t + t[k * 2];
    o->more[0] = f + h[8];
    o->more[1] = f + h[10];
    o->more[2] = f + h[12];
    o->last_kind = 0x40;
#endif
}
#pragma pop

/* ---- the battle message window's set-up (0x0022F730) ---- */

#define MW ((u8 *)PS2_PTR(0x005BBF18))                 /* the battle message window */
#define MW32(o) (*(int *)(MW + (o)))
#define MW16(o) (*(u16 *)(MW + (o)))
#define GS8(a) (*(u8 *)PS2_PTR(a))
#define GS16(a) (*(u16 *)PS2_PTR(a))
#define GS32(a) (*(u32 *)PS2_PTR(a))
int func_0023A480(int k);
int func_0023A560(int k);

/* 0x0022F730, 0x7CC bytes. Opens the battle message of the window at 0x5BBF18 by its kind
 * (+0x14C): 3 a duel offer (its fields copied to 0x692DA0..), 1 an officer's line (the speaker
 * from the base records, both sides' lines at 0x693380..), 2 a centred notice (one or two lines;
 * kind 6 boxed), 0 a plain notice placed by the window's side (+0x10C); then the text
 * (func_00147160 from +8) into window box 2-4 (func_001AE9F0) and its timers. With `start` the
 * speaker / notice voice is played (func_0023A480 / func_0023A560). */
void func_0022F730(int start)
{
    int kind = MW32(0x14C), page = MW32(0x110), who = MW32(0x118);
    int box = 3, duel = 0;
    char text[256];

    if (kind == 3) {
        GS8(0x00692DAC) = (u8)MW32(0x11C);
        GS16(0x00692DAA) = MW16(0x12E);
        GS16(0x00692DA8) = MW16(0x12C);
        GS8(0x00692DAE) = (u8)MW32(0x130);
        duel = 1;
        GS32(0x00692DA4) = (u32)MW32(0x13C);
        GS8(0x00692DAD) = (u8)MW32(0x128);
        GS32(0x00692DA0) = (u32)MW32(0x138);
        GS8(0x00692DAF) = (u8)(MW32(0x144) / 0x32);
        GS8(0x00692DB0) = GS8(0x00692DAE);
    } else if (kind == 1) {
        u16 *base;
        u16 face, line;

        GS8(0x0069338C) = (u8)who;
        base = (u16 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0) + MW32(0x114) * 0x2C);
        face = (u16)func_0019AE90(base[0]);
        line = base[1];
        if (who == 0) {
            GS16(0x00693388) = (u16)((short)MW32(0x11C) + (short)MW32(0x120) * 0x100) & 0x7FFF;
            GS16(0x00693380) = line;
            GS16(0x00693382) = face;
            GS8(0x0069338D) = (u8)MW32(0x130);
        } else {
            GS16(0x0069338A) = (u16)((short)MW32(0x11C) + (short)MW32(0x120) * 0x100) & 0x7FFF;
            GS16(0x00693384) = line;
            GS16(0x00693386) = face;
            GS8(0x0069338E) = (u8)MW32(0x130);
        }
        box = 4;
        if (start != 0 && page >= 0)
            func_0023A480(page);
    } else if (kind == 2) {
        int two = 0, y = 0x1C, x;
        char *p;

        func_00147160(MW + 8, (unsigned char *)text, 0x154, 0, 0);
        for (p = text; *p != '\0'; p++)
            if (*p == '\n') {
                two = 1;
                break;
            }
        GS8(0x00693391) = page == 6 ? 2 : 1;
        func_001AEE40(2, 4, 4, 0x50, 0x50);
        if (GS8(0x00693968) == 1)
            x = two ? 0x9A : 0xB4;
        else
            x = two ? 0xE6 : 0x100;
        if (two)
            y = 0x34;
        func_001AEDB0(2, 0x18, x, 0);
        func_001AEE10(2, 0x1E0, y);
        box = 2;
        if (start != 0)
            func_0023A560(page);
    } else if (kind == 0) {
        switch (MW32(0x10C)) {
        case 3:
            GS8(0x00693390) = 2;
            break;
        case 2:
            GS8(0x00693390) = 1;
            break;
        case 1:
            GS8(0x00693390) = 0;
            break;
        default:
            GS8(0x00693390) = 3;
            break;
        }
        GS8(0x00693391) = 0;
        func_001AEE40(2, 6, 2, 0x10, 0x10);
        if (GS8(0x00693968) == 1)
            func_001AEDB0(2, 0, 0xCC, 0);
        else
            func_001AEDB0(2, 0, 0x120, 0);
        func_001AEE10(2, 0x200, -1);
        GS8(0x00693393) = (u8)MW32(0x134);
        box = 2;
        if (start != 0)
            func_0023A560(page);
    } else {
        return;
    }
    if (duel) {
        func_001AFC50(box);
        func_001AFEC0(box);
    } else {
        if (kind != 2)
            func_00147160(MW + 8, (unsigned char *)text, 0x154, 0, 0);
        func_001AE9F0(box, text, 0);
        func_001AFC50(box);
        func_001AFEC0(box);
        MW32(0x148) = box;
    }
}
