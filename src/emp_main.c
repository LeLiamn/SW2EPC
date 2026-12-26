/*
 * emp_main.c - the Empire mode's turn menus and command budget (0x002FC220-..., before
 * emp_cq_main.c; the original file's name is unknown). Written so far: from 0x002FC220.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The turn state (0x007A2D60): +0 the page shown (0-9 commands, 0xA-0xE reports, 0xF leaving),
 * then 0x197 words of choices (-1: none), then the pages' own states.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00327E90   /* the original callers here see it this way */
int func_00327E90(void);
#define SW2E_OWN_PROTO_func_002F95C0   /* (a short getter; the callers here do not extend it) */
int func_002F95C0(int);
#endif
#define SW2E_FILE_EMP_MAIN_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#include "sw2e_draw.h"

extern int g_007A2D60[0x1B2];            /* the turn state (+0 the page) */
extern u8 g_007A2CF0[], g_007A3AF0[];
extern u32 g_007A33F4[0xD];              /* each page's state block */
#ifdef SW2E_PC
extern ps2ptr g_0043C5F0_a;           /* a caption */
#define g_0043C5F0 ((const char *)PS2_PTR(g_0043C5F0_a))
#define g_0043C5F0_SET(v) (g_0043C5F0_a = PS2_ADDR(v))
#else
extern const char *g_0043C5F0[];
#define g_0043C5F0 (g_0043C5F0[0])
#define g_0043C5F0_a (*(ps2ptr *)&g_0043C5F0)
#define g_0043C5F0_SET(v) (g_0043C5F0 = (v))
#endif
extern int g_007A3AD0[8], g_007A3AB0[8]; /* two short lists of officers */
extern int g_0045D688, g_0045D68C, g_0045D690, g_0045D69C, g_0045D6A0;   /* (small data) */

int func_0030AB90(void);
int func_0030C1C0(int f, int g);
int func_0030AD80(int f);
int func_002F7D90(int k, int (*keep)(u32, int, int), int a, int b, int sort, int p5);

/* 0x002FC220, 0x8C bytes, matching. The sum of func_0030AD80 over the forces func_0030C1C0 lists for
 * `g`. */
int func_002FC220(int g)
{
    int s = 0, f = 0;

    while (f < func_0030AB90()) {
        int h = func_0030C1C0(f, g);

        if (h < func_0030AB90()) {
            s += func_0030AD80(h);
            f = h + 1;
        } else
            break;
    }
    return s;
}

/* 0x002FC2B0, 0xC bytes, matching. */
u8 *func_002FC2B0(void)
{
    return g_007A2CF0;
}

/* 0x002FC2C0, 0xC bytes, matching. The turn state. */
int *func_002FC2C0(void)
{
    return g_007A2D60;
}

void func_002FC560(void);
u32 func_002FCD60(void); void func_002FCD20(u32 *s);
u32 func_00307230(void); void func_003071E0(u32 s);

#pragma push
#pragma opt_unroll_loops on
/* 0x002FC2D0, 0x1C4 bytes, matching. Resets the turn: page 0, the choices cleared, each page's state
 * block found and reset, then the command list. */
void func_002FC2D0(void)
{
    int k;

    g_007A2D60[0] = 0;
    g_007A2D60[1] = 0;
    g_007A2D60[2] = 0;
    g_007A2D60[0x1B1] = 0;
    for (k = 0; k < 0x19F; k++)
        g_007A2D60[3 + k] = -1;
    g_007A33F4[0] = PS2_ADDR(func_0031D6C0());
    func_0031D830((void *)PS2_PTR(g_007A33F4[0]));
    g_007A33F4[1] = PS2_ADDR(func_00329890());
    func_003298A0((int *)PS2_PTR(g_007A33F4[1]));
    g_007A33F4[2] = PS2_ADDR(func_00335050());
    func_00335060((void *)PS2_PTR(g_007A33F4[2]));
    g_007A33F4[3] = PS2_ADDR(func_00335EE0());
    func_00335EF0((int *)PS2_PTR(g_007A33F4[3]));
    g_007A33F4[5] = PS2_ADDR(func_00323F00());
    func_00323E60((unsigned int *)PS2_PTR(g_007A33F4[5]));
    g_007A33F4[4] = PS2_ADDR(func_0039BA50());
    func_0039BA60((int *)PS2_PTR(g_007A33F4[4]));
    g_007A33F4[6] = PS2_ADDR(func_0039BC10());
    func_0039BC20((unsigned int *)PS2_PTR(g_007A33F4[6]));
    g_007A33F4[10] = PS2_ADDR(func_003C0070());
    func_003C0080((int *)PS2_PTR(g_007A33F4[10]));
    g_007A33F4[7] = func_002FCD60();
    func_002FCD20((u32 *)PS2_PTR(g_007A33F4[7]));
    g_007A33F4[8] = func_00307230();
    func_003071E0(g_007A33F4[8]);
    g_007A33F4[9] = PS2_ADDR(func_00326490());
    func_003263F0((unsigned int *)PS2_PTR(g_007A33F4[9]));
    g_007A33F4[11] = PS2_ADDR(func_00320F00());
    func_00320EE0((int *)PS2_PTR(g_007A33F4[11]));
    func_002FC560();
}
#pragma pop

/* 0x002FC4A0, 0x54 bytes, matching. Whether one of events 0x3B-0x59 is on. */
int func_002FC4A0(void)
{
    int k;

    for (k = 0x3B; k <= 0x59; k++) {
        if (func_00328190(k))
            return 1;
    }
    return 0;
}

/* 0x002FC500, 0x54 bytes, matching. Whether one of events 0x5A-0x62 is on. */
int func_002FC500(void)
{
    int k;

    for (k = 0x5A; k <= 98; k++) {
        if (func_00328190(k))
            return 1;
    }
    return 0;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x002FC560, 0xC8 bytes, matching. The command menu: nine entries, only the first three and, by the
 * events, entries 4 and 5 outside the first turn. */
void func_002FC560(void)
{
    int *st = func_002FC2C0();
    u32 on[9];
    int k;

    func_00388200(0, st[1]);
    for (k = 0; k < 9; k++)
        on[k] = 1;
    if (func_003280E0() == 0) {
        on[0] = 0;
        on[1] = 0;
        on[2] = 0;
        on[3] = 0;
        on[4] = 0;
    }
    if (func_002FC4A0() == 0)
        on[3] = 0;
    if (func_002FC500() == 0)
        on[4] = 0;
    func_003882C0((int *)(on));
    if (st[0x1B1] == 0)
        func_00376100(4, -1, -1);
}
#pragma pop

void func_002FC660(void);

/* 0x002FC630, 0x24 bytes, matching. */
void func_002FC630(void)
{
    func_002FC2D0();
    func_002FC660();
}

#pragma push
#pragma opt_unroll_loops on
/* 0x002FC660, 0x90 bytes, matching. The report menu: seven entries, three of them by what happened. */
void func_002FC660(void)
{
    u32 on[7];
    int k;

    func_00388200(3, 0);
    for (k = 0; k < 7; k++)
        on[k] = 1;
    if (func_003237C0() == 0)
        on[1] = 0;
    if (func_00323730(0) == 0)
        on[2] = 0;
    if (func_00323730(1) == 0)
        on[3] = 0;
    func_003882C0((int *)(on));
    func_00376100(5, -1, -1);
}
#pragma pop

void func_0039E380(void);

/* 0x002FC6F0, 0xE0 bytes, matching. Draws the current command page (page 0 also the caption). */
void func_002FC6F0(void)
{
    switch (g_007A2D60[0]) {
    case 0:
        func_0031DA90();
        func_001A7DC0(g_0043C5F0, 0x80, 1);
        break;
    case 1:
        func_00335DA0();
        break;
    case 2:
        func_00329C20();
        break;
    case 3:
        func_0031EA10();
        break;
    case 4:
        func_003202B0();
        break;
    case 5:
        func_003209D0();
        break;
    case 6:
        func_0039BB40();
        break;
    case 7:
        func_0039E380();
        break;
    case 8:
        func_003C0190();
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
}

/* 0x002FC7D0, 0x30 bytes, matching. Leaves the commands for the reports. */
int func_002FC7D0(void)
{
    func_003762C0();
    func_002FC630();
    func_003A9010(1);
    return 0;
}

/* 0x002FC800, 0x58 bytes, matching. The "end the turn?" question: yes leaves, no goes back. */
int func_002FC800(void)
{
    int r = 5, a = func_00375B90();

    if (a == 2)
        r = func_002FC7D0();
    else if (a == 3)
        g_007A2D60[0] = 0;
    return r;
}

int func_0039D4A0(void);

/* 0x002FC860, 0x138 bytes, matching. Steps the current command page; page 9 ends the turn (asking
 * first when commands are left). */
int func_002FC860(void)
{
    int r = 5;

    switch (g_007A2D60[0]) {
    case 0: r = func_0031DDB0(); break;
    case 1: r = func_00335DE0(); break;
    case 2: r = func_00329C70(); break;
    case 3: r = func_0031FF80(); break;
    case 4: r = func_003206F0(); break;
    case 5: r = func_00320E40(); break;
    case 6: r = func_0039BB80(); break;
    case 7: r = func_0039D4A0(); break;
    case 8: r = func_003C01D0(); break;
    case 9:
        if (func_003280E0() != 0) {
            func_00375140(0x100, 200, 1, PS2_ADDR(func_00390760(0x111)));
            g_007A2D60[0] = 0xF;
        } else {
            r = func_002FC7D0();
        }
        break;
    case 0xF:
        r = func_002FC800();
        break;
    }
    return r;
}

void func_0039E470(void);

/* 0x002FC9A0, 0x118 bytes, matching. Draws the current report page. */
void func_002FC9A0(void)
{
    switch (g_007A2D60[0]) {
    case 0:
        func_00337D30();
        if (func_003F1160(1) == 0)
            func_001A7DC0(g_0043C5F0, 0x80, 1);
        break;
    case 10:
        func_00337ED0();
        break;
    case 0xB:
        func_003380F0();
        break;
    case 0xC:
        func_00338250();
        break;
    case 0xD:
        func_003383B0();
        break;
    case 7:
        func_0039E470();
        break;
    case 8:
        func_003C0250();
        break;
    case 9:
        break;
    case 0xE:
        break;
    }
}

/* 0x002FCAC0, 0x30 bytes, matching. Leaves the reports for the commands. */
int func_002FCAC0(void)
{
    func_003762C0();
    func_002FC2D0();
    func_003A9010(1);
    return 0;
}

/* 0x002FCAF0, 0x58 bytes, matching. The "leave the reports?" question. */
int func_002FCAF0(void)
{
    int r = 5, a = func_00375B90();

    if (a == 2)
        r = func_002FCAC0();
    else if (a == 3)
        g_007A2D60[0] = 0;
    return r;
}

int func_0039E500(void);

/* 0x002FCB50, 0x1C8 bytes, matching. Steps the current report page; when the page's step gives 0 (done),
 * 0x003A9170 runs (whatever the page). */
int func_002FCB50(void)
{
    int r = 5;

    switch (g_007A2D60[0]) {
    case 0:
        if (func_00323730(0) != 0) {
            if (func_003F1070(4) == 0 && func_00323730(1) != 0)
                func_003F1070(5);
        } else if (func_00323730(1) != 0) {
            func_003F1070(5);
        }
        r = func_00337E00();
        break;
    case 0xA:
        r = func_00337F30();
        break;
    case 0xB:
        r = func_00338030();
        break;
    case 0xC:
        r = func_00338190();
        break;
    case 0xD:
        r = func_003382F0();
        break;
    case 7:
        r = func_0039E500();
        break;
    case 8:
        r = func_003C0290();
        break;
    case 9:
        if (func_003237C0() != 0) {
            func_00375140(0x100, 200, 1, PS2_ADDR(func_00390760(0xA9)));
            g_007A2D60[0] = 0xE;
        } else {
            r = func_002FCAC0();
        }
        break;
    case 0xE:
        r = func_002FCAF0();
        break;
    }
    if (r == 0)
        func_003A9170();
    return r;
}

void func_002FD490(void);

/* 0x002FCD20, 0x40 bytes, matching. Resets a page state block. */
void func_002FCD20(u32 *s)
{
    s[0] = 0;
    s[1] = 0;
    s[2] = 0;
    s[3] = 0;
    s[4] = 0;
    s[5] = (u32)PS2_ADDR(func_002FC2B0());
    func_002FD490();
}

/* 0x002FCD60, 0xC bytes, matching. */
u32 func_002FCD60(void)
{
    return (u32)PS2_ADDR(g_007A3AF0);
}

/* 0x002FCD70, 0xC8 bytes, matching. Sorts officer list `l` of `n` by soldiers, most first. */
void func_002FCD70(u32 *l, int n)
{
    int x, y;

    for (x = 0; x < n; x++) {
        int s = func_002F3770(l[x]);

        for (y = x + 1; y < n; y++) {
            int t = func_002F3770(l[y]);

            if (s < t) {
                u32 u = l[x];

                l[x] = l[y];
                l[y] = u;
                s = t;
            }
        }
    }
}

/* 0x002FCE40, 0xD4 bytes, matching. Force `f`'s upkeep: a tenth of the soldiers of its eight largest
 * units, rounded down to tens. */
int func_002FCE40(int f)
{
    int n;
    int k;
    int s;
    u32 *l;

    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    l = func_002F7B10();
    func_002FCD70(l, n);
    n = n < 8 ? n : 8;
    s = 0;
    for (k = 0; k < n; k++, l++)
        s += func_002F3770(*l);
    return s / 100 * 10;
}

/* 0x002FCF20, 0x8C bytes, matching. The player's spendable gold this turn: its gold less the upkeep
 * and 500 (at least 0). */
void func_002FCF20(void)
{
    int f = func_00327D50(), g = func_002F9190(f), u = func_002FCE40(f);
    int v;

    if ((u < g ? g : u) - u - 500 > 0)
        v = (u < g ? g : u) - u - 500;
    else
        v = 0;
    g_0045D688 = v;
}

/* 0x002FCFB0, 0xC bytes, matching. Empties the two short lists. */
static void func_002FCFB0(void)
{
    g_0045D68C = 0;
    g_0045D690 = 0;
}

/* 0x002FCFC0, 0x34 bytes, matching. Adds officer `i` to the first list (at most 8). */
void func_002FCFC0(int i)
{
    if (g_0045D68C < 8)
        g_007A3AD0[g_0045D68C++] = i;
}

/* 0x002FD000, 0x44 bytes, matching. Whether officer `i` is in the first list. */
static int func_002FD000(int i)
{
    int k;

    for (k = 0; k < g_0045D68C; k++) {
        if (i == g_007A3AD0[k])
            return 1;
    }
    return 0;
}

/* 0x002FD050, 0x8C bytes, matching. Whether more than two officers of the first list share officer `i`'s
 * func_00313B30. */
int func_002FD050(int i)
{
    int a = func_00313B30(i);
    int k;
    int n = 0;

    for (k = 0; k < g_0045D68C; k++) {
        if (a == func_00313B30(g_007A3AD0[k]))
            n++;
    }
    return n > 2;
}

/* 0x002FD0E0, 0x34 bytes, matching. Adds officer `i` to the second list. */
void func_002FD0E0(int i)
{
    if (g_0045D690 < 8)
        g_007A3AB0[g_0045D690++] = i;
}

/* 0x002FD120, 0x44 bytes, matching. Whether officer `i` is in the second list. */
static int func_002FD120(int i)
{
    int k;

    for (k = 0; k < g_0045D690; k++) {
        if (i == g_007A3AB0[k])
            return 1;
    }
    return 0;
}

/* 0x002FD170, 0x10 bytes, matching. No command cost and no command chosen. */
void func_002FD170(void)
{
    g_0045D69C = 0;
    g_0045D6A0 = 100;
}

/* 0x002FD180, 0x48 bytes, matching. Command `c` (for `a`) is chosen: its cost for the player. */
void func_002FD180(int c, int a)
{
    g_0045D6A0 = c;
    g_0045D69C = func_00313FC0(c, a, func_00327D50());
}

/* 0x002FD1D0, 0xB0 bytes, matching. Whether force `f` can pay for command `c` (`a`): the computer's
 * forces on the first two turns always, else from its gold; the player within this turn's
 * budget. */
int func_002FD1D0(int f, int c, int a)
{
    int r;

    if (func_002FB2A0(f) == 0) {
        int x;

        r = (int)func_00327C40() < 2 ? 1 : (x = func_002F9190(f), func_00313FC0(c, a, f) <= x);
    } else {
        r = g_0045D69C + func_00313FC0(c, a, f) <= g_0045D688;
    }
    return r;
}

/* Whether `c` is one of the commands 0x3B-0x59. */
static inline int limited_command(int c)
{
    int ok = c >= 0x3B;

    if (ok)
        ok = c < 0x5A;
    return ok;
}

/* 0x002FD280, 0x84 bytes, matching. Whether force `f` may give command `c` (the player cannot give two
 * commands of 0x3B-0x59 past the third use). */
int func_002FD280(int f, int c)
{
    if (func_002FB2A0(f) == 0)
        return 1;
    if (!(limited_command(g_0045D6A0) && limited_command(c)))
        return 1;
    return func_00328570() < 4;
}

extern int g_00446500[4][2];             /* pairs of commands that cannot follow each other */
extern int g_0045D694, g_0045D698;       /* (small data) two command counts */

void func_0030B540(int f);
void func_0030B330(void);
int func_0030B2F0(int f);
int func_0030AFF0(int f);
int func_0030C7F0(int f, int k);
int func_0030AC50(int k);
int func_0030CB50(int pct);
int func_0011B740(int v);
int func_0030C6E0(int *out, int f, int n);

/* Whether `f` is a force in play. */
static inline int is_force2(int f)
{
    return f >= 0 && f < func_0030AB90();
}

static inline int is_force(int f)
{
    int ok = f >= 0;

    if (ok)
        ok = f < func_0030AB90();
    return ok;
}
#define IS_FORCE(f) is_force2(f)

/* 0x002FD310, 0xA8 bytes, matching. Whether the player may give command `c` after the one chosen (not
 * one of four forbidden pairs). */
int func_002FD310(int f, int c)
{
    int k;

    if (func_002FB2A0(f) == 0)
        return 1;
    if (g_0045D6A0 == 100)
        return 1;
    for (k = 0; k < 4; k++) {
        if (g_0045D6A0 == g_00446500[k][0] && c == g_00446500[k][1])
            return 0;
        if (g_0045D6A0 == g_00446500[k][1] && c == g_00446500[k][0])
            return 0;
    }
    return 1;
}

/* 0x002FD3C0, 0x6C bytes, matching. Whether command `c` is of the same group as the one chosen. */
static inline int command_valid(int v)
{
    return v >= 0 && v < 100;
}

int func_002FD3C0(int c)
{
    int r = 0;

    if (command_valid(g_0045D6A0) && func_00313CB0(g_0045D6A0) == func_00313CB0(c))
        r = 1;
    return r;
}

/* 0x002FD430, 0x2C bytes, matching. The count of commands 0x2B-0x2F (0 for others). */
static int func_002FD430(int c)
{
    if (c >= 0x2B && c <= 0x2F)
        return g_0045D698;
    return 0;
}

/* 0x002FD460, 0x2C bytes, matching. The count of commands 0x34-0x3A. */
static int func_002FD460(int c)
{
    if (c >= 0x34 && c <= 0x3A)
        return g_0045D694;
    return 0;
}

/* 0x002FD490, 0x2C bytes, matching. Resets the turn's command bookkeeping. */
void func_002FD490(void)
{
    func_002FCFB0();
    func_002FD170();
    g_0045D698 = 0;
    g_0045D694 = 0;
}

#pragma push
#pragma opt_propagation off
/* 0x002FD4C0, 0xC0 bytes, matching. The bordering forces of force `f` that belong to no region (into
 * `out`); returns how many. */
int func_002FD4C0(int f, int *out)
{
    int g, n = 0;

    func_0030B540(func_002FB2D0(f));
    for (g = 0; g < 0x19; g++) {
        if (func_0030B2F0(g) != 0 && !IS_FORCE(func_0030AFF0(g))) {
            *out = g;
            n++;
            out++;
        }
    }
    func_0030B330();
    return n;
}
#pragma pop

/* 0x002FD580, 0x1C bytes, matching. */
int func_002FD580(int f)
{
    int tmp[28];

    return func_002FD4C0(f, tmp);
}

/* 0x002FD5A0, 0xBC bytes, matching. Splits force `f`'s eight traits into those it has (`yes`, count in
 * `ny`) and those it lacks (`no`, `nn`). */
void func_002FD5A0(int f, int *yes, int *no, int *ny, int *nn)
{
    int k;

    *nn = 0;
    *ny = 0;
    for (k = 0; k < 8; k++) {
        if (func_0030C7F0(f, k) != 0)
            yes[(*ny)++] = k;
        else
            no[(*nn)++] = k;
    }
}

/* 0x002FD660, 0x80 bytes, matching. The other forces in play (into `out`); returns how many. */
int func_002FD660(int f, int *out)
{
    int g, n = 0;

    for (g = 0; g < 0x19; g++) {
        if (func_002F8CB0(g) != 0 && f != g) {
            out[n] = g;
            n++;
        }
    }
    return n;
}

/* 0x002FD6E0, 0x50 bytes, matching. Whether force `f` can attack force `g` (no relation, a border). */
int func_002FD6E0(int f, int g)
{
    return !func_002FAFA0(f, g) && func_002FB500(f, g) != 0;
}

/* 0x002FD730, 0x90 bytes, matching. The forces `f` can attack (into `out`); returns how many. */
int func_002FD730(int f, int *out)
{
    int g, n = 0;

    for (g = 0; g < 0x19; g++) {
        if (func_002F8CB0(g) != 0 && f != g && func_002FD6E0(f, g) != 0) {
            out[n] = g;
            n++;
        }
    }
    return n;
}

/* 0x002FD7C0, 0xEC bytes, matching. The forces `f` can attack that hold a region of kind `kind`. */
int func_002FD7C0(int f, int kind, int *out)
{
    int g, n = 0, r[28];

    for (g = 0; g < 0x19; g++) {
        if (func_002F8CB0(g) != 0 && f != g && func_002FD6E0(f, g) != 0) {
            int m = func_002FB320(g, r), k;

            for (k = 0; k < m; k++) {
                if (kind == func_0030AC50(k)) {
                    out[n] = g;
                    n++;
                    break;
                }
            }
        }
    }
    return n;
}

/* 0x002FD8B0, 0x140 bytes, matching. Of forces `l` (`n`), the one with the fewest regions, then the
 * lowest +0x75, then a named leader, then at random (0x19 for none). */
int func_002FD8B0(int *l, int n)
{
    int best;
    int k;
    int b;
    int m;
    int most;
    int *p;
    int a;

    best = 0x19;
    k = 0;
    most = best;
    if (0 < n) {
        p = l;
        do {
            m = func_002FB3B0(*p);
            if (!IS_FORCE(best) || m < most) {
                best = *p;
                most = m;
            } else if (m == most) {
                a = func_002FA490(best);
                b = func_002FA490(*p);
                if (b < a) {
                    best = *p;
                } else if (a == b) {
                    a = (int)func_002F8F20(best) < 0x1C;
                    b = (int)func_002F8F20(*p) > 0x1C;
                    if (a > b || (a == b && func_0030CB50(0x32) != 0))
                        best = *p;
                }
            }
            p++;
        } while (++k < n);
    }
    return best;
}

/* 0x002FD9F0, 0x1AC bytes, matching. Of forces `l` (`n`), the one closest in size to force `f`, then the
 * larger, then the closest in +0x75, then the lower +0x75, then at random. */
int func_002FD9F0(int f, int *l, int n)
{
    int best = 0x19, k, gap = 0, mine = func_002FB3B0(f), my75 = func_002FA490(f);

    for (k = 0; k < n; k++, l++) {
        int d = func_0011B740(mine - func_002FB3B0(*l));

        if (!IS_FORCE(best) || d < gap) {
            best = *l;
            gap = d;
        } else if (d == gap) {
            int a = func_002FB3B0(best), b = func_002FB3B0(*l);

            if (a < b) {
                best = *l;
            } else if (a == b) {
                int x = func_002FA490(best), y = func_002FA490(*l);
                int dx = func_0011B740(my75 - x), dy = func_0011B740(my75 - y);

                if (dy < dx)
                    best = *l;
                else if (dx == dy) {
                    if (x > y || (x == y && func_0030CB50(0x32) != 0))
                        best = *l;
                }
            }
        }
    }
    return best;
}

/* 0x002FDBA0, 0x108 bytes, matching. Of forces `l` (`n`), the one with the fewest active officers, then
 * the most regions, then at random. */
int func_002FDBA0(int *list, int n)
{
    int best = 0x19, k, low = 0, m, *l;

    for (k = 0; k < n; k++) {
        l = &list[k];
        m = func_002FB430(*l);
        if (!IS_FORCE(best) || m < low) {
            best = *l;
            low = m;
        } else if (m == low) {
            int a = func_002FB3B0(best), b = func_002FB3B0(*l);

            if (a < b || (a == b && func_0030CB50(0x32) != 0))
                best = *l;
        }
    }
    return best;
}

/* 0x002FDCB0, 0xE0 bytes, matching. Of forces `l`, those `f` can attack with less than half its
 * regions: the best by func_002FD8B0 (0x19 for none). */
int func_002FDCB0(int f, int *l, int n)
{
    int c[28];
    int mine = func_002FB3B0(f);
    int k;
    int m = 0;

    for (k = 0; k < n; k++, l++) {
        if (func_002FD6E0(f, *l) != 0 && func_002FB3B0(*l) * 2 < mine)
            c[m++] = *l;
    }
    return m != 0 ? func_002FD8B0(c, m) : 0x19;
}

/* 0x002FDD90, 0xE4 bytes, matching. Of forces `l`, those `f` can attack within two regions of its
 * size: the best by func_002FD9F0. */
int func_002FDD90(int f, int *l, int n)
{
    int c[28];
    int mine = func_002FB3B0(f);
    int k;
    int m = 0;

    for (k = 0; k < n; k++, l++) {
        if (func_002FD6E0(f, *l) != 0 && func_0011B740(mine - func_002FB3B0(*l)) < 3)
            c[m++] = *l;
    }
    return m != 0 ? func_002FD9F0(f, c, m) : 0x19;
}

/* 0x002FDE80, 0xBC bytes, matching. Whether one of force `g`'s eight neighbours is free or attackable by
 * force `f`. */
int func_002FDE80(int f, int g)
{
    int l[28];
    int n;
    int r;
    int k;

    n = func_0030C6E0(l, g, 8);
    for (k = 0; k < n; k++) {
        r = func_0030AFF0(l[k]);
        if (!IS_FORCE(r) || func_002FD6E0(f, r) != 0)
            return 1;
    }
    return 0;
}

/* 0x002FDF40, 0x34 bytes, matching. Force `f`'s plan becomes 3 (no target). */
void func_002FDF40(int f)
{
    func_002F9E10(f, 3);
    func_002F9F40(f, 0xFF);
}

extern int g_00446520[][4];              /* per region kind: the traits wanted in order */

int func_0030C7A0(int a, int b);
int func_0030CB00(int n);
int func_0030B090(int f);
int func_0030ACE0(int f);
int func_0030C440(int a, int f);
int func_0030C9C0(int r);

/* 0x002FDF80, 0x2B4 bytes, matching. A force of kind 5 or more is reset (func_002FDF40). From year 6 on,
 * only a kind 2 force whose trait target func_0030C7F0 accepts goes on (else it returns at once):
 * with fewer than three traits it picks its next trait to gain (a missing one that goes with
 * those it has, else one of its regions' kinds, else at random). Then a kind 4 force is reset
 * when it holds region 14 (year 6 on) or region 1 in year 3. */
void func_002FDF80(int f)
{
    int have[10];
    int lack[8];
    int reg[28];
    int nh;
    int nl;
    int *p;
    int *q;
    int n;
    int t;
    int pick;
    int k;
    int j;

    if (func_002F9EA0(f) >= 5)
        func_002FDF40(f);
    if ((int)func_00327C00() >= 6) {
        if (func_002F9EA0(f) != 2)
            return;
        if (func_0030C7F0(f, func_002FA060(f)) == 0)
            return;
        func_002FD5A0(f, have, lack, &nh, &nl);
        if (nh < 3) {
            pick = 8;
            for (k = 0; k < nl; k++) {
                for (j = 0; j < nh; j++) {
                    if (func_0030C7A0(lack[k], have[j]) != 0)
                        break;
                }
                if (j != nh && (pick == 8 || func_0030CB50(0x32) != 0))
                    pick = lack[k];
            }
            if (pick < 8) {
                n = func_002FB320(f, reg);
                k = 0;
                if (0 < n) {
                    p = reg;
                    do {
                        t = func_0030AC50(*p);
                        j = 0;
                        if (0 < nl) {
                            q = lack;
                            do {
                                if (t == *q && (pick == 8 || func_0030CB50(0x32) != 0))
                                    pick = *q;
                                q++;
                                j++;
                            } while (j < nl);
                        }
                        p++;
                        k++;
                    } while (k < n);
                }
            }
            if (pick < 8)
                pick = lack[func_0030CB00(nl)];
            func_002F9F40(f, pick);
        }
    }
    if (func_002F9EA0(f) == 4) {
        if ((int)func_00327C00() >= 6) {
            if (f == func_0030AFF0(0xE))
                func_002FDF40(f);
        } else if (func_00327C00() == 3 && f == func_0030AFF0(1)) {
            func_002FDF40(f);
        }
    }
}

/* 0x002FE240, 0xA4 bytes, matching. The officers of list `l` (`n`): their average soldiers in percent of
 * their maximum. */
int func_002FE240(u32 *l, int n)
{
    int k;
    int s = 0;
    u32 o;

    if (n != 0) {
        for (k = 0; k < n; k++) {
            o = l[k];
            s += func_002F3770(o) * 100 / func_002F38F0(o);
        }
        s = s / n;
    }
    return s;
}

/* 0x002FE2F0, 0x1B0 bytes, matching. Whether computer force `f` is ready to attack: its leader's region's
 * officers at 80% or more, the others' at 60% or more, three or more officers per region, and
 * its regions' forces more than 60% full. */
int func_002FE2F0(int f)
{
    int home = func_002FB2D0(f), reg[28], nr, k, n0, n, s;
    u32 *l;

    n0 = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, home, 0, 1, 0);
    l = func_002F7B10();
    if (func_002FE240(l, n0) < 0x50)
        return 0;
    nr = func_002FB320(f, reg);
    for (n = 0, k = 0; k < nr; k++) {
        int r = reg[k];

        if (r != home)
            n += func_002F7D90(n, (int (*)(u32, int, int))func_002F7EC0, r, 0, 1, 0);
    }
    if (n != 0 && func_002FE240(l, n) <= 0x3B)
        return 0;
    if (nr != 0 && (n0 + n) / nr <= 2)
        return 0;
    for (s = 0, k = 0; k < nr; k++) {
        int r = reg[k];

        s += func_0030B090(r) * 100 / func_0030ACE0(r);
    }
    return s > 0x3B;
}

/* 0x002FE4A0, 0x164 bytes, matching. A plan of kind 1 for force `f`: against the weaker of regions 3 and
 * 4's forces (by size, +0x75, func_0030C9C0, then at random), or region 1. */
int func_002FE4A0(int f)
{
    int t;

    if (func_0030C440(1, f) != 0) {
        func_002FA0D0(f, 1);
        func_002FA220(f, 1);
        return 1;
    }
    func_002FA0D0(f, 1);
    {
        int a = func_0030AFF0(3), b = func_0030AFF0(4);
        int sa = func_002FB3B0(a), sb = func_002FB3B0(b);

        if (sa < sb) {
            t = 3;
        } else if (sb < sa) {
            t = 4;
        } else {
            sa = func_002FA490(a);
            sb = func_002FA490(b);
            if (sa < sb) {
                t = 3;
            } else if (sb < sa) {
                t = 4;
            } else {
                int ca = func_0030C9C0(3), cb = func_0030C9C0(4);

                if (ca == 0 && cb != 0)
                    t = 3;
                else if (ca != 0 && cb == 0)
                    t = 4;
                else
                    t = func_0030CB00(2) + 3;
            }
        }
    }
    func_002FA220(f, t);
    return 1;
}

/* 0x002FE610, 0xB0 bytes, matching. A plan of kind 2 for force `f`: the first trait of its home's region
 * kind it lacks (4 when it has them all). */
int func_002FE610(int f)
{
    int k, t = 4, h = func_0030AC50(func_002FB2D0(f));

    for (k = 0; k < 4; k++) {
        t = g_00446520[h][k];
        if (t == 8) {
            t = 4;
            break;
        }
        if (func_0030C7F0(f, t) == 0)
            break;
    }
    func_002FA0D0(f, 2);
    func_002FA220(f, t);
    return 1;
}

/* 0x002FE6C0, 0x16C bytes, matching. Force `f`'s plan when it cannot attack: by its kind and the year
 * (kind 4: early regions, later traits; kind 3 waits; kinds 1-2 a trait; kind 0 its home). */
void func_002FE6C0(int f)
{
    int done = 0, k = func_002F9EA0(f), t;

    switch (k) {
    case 0:
        func_002FA0D0(f, 0);
        func_002FA220(f, func_002FB2D0(f));
        done = 1;
        break;
    case 1:
    case 2:
        t = func_002FA060(f);
        if (func_0030C7F0(f, t) == 0) {
            func_002FA0D0(f, 2);
            func_002FA220(f, t);
            done = 1;
        }
        break;
    case 3:
        func_002FA0D0(f, 7);
        func_002FA220(f, 0xFF);
        done = 1;
        break;
    case 4:
        if (func_00327C00() == 3)
            done = func_002FE4A0(f);
        else if ((int)func_00327C00() >= 6)
            done = func_002FE610(f);
        break;
    }
    if (done == 0) {
        func_002FA0D0(f, 0);
        func_002FA220(f, func_002FB2D0(f));
    }
}

/* Plans to take one of the free bordering forces `l` (`n`). */
static inline void take_free(int f, int *l, int n)
{
    func_002FA0D0(f, 1);
    func_002FA220(f, l[func_0030CB00(n)]);
}

/* 0x002FE830, 0x468 bytes, matching. Force `f`'s plan when it is ready to attack, by its kind: free
 * bordering forces first; kind 1 / 2 the traits they want; kind 3 a weaker or a similar
 * neighbour (4, 5 or 6), else waiting (7). Kinds 1 and 2 fall through into the next kind's
 * choice (as in the original), so the last one made stands. */
void func_002FE830(int f)
{
    int free[26], others[28], have[8], lack[8], nh, nl, n, t, o, no, g;

    if (func_002FE2F0(f) == 0)
        return;
    switch (func_002F9EA0(f)) {
    case 0:
        if ((n = func_002FD4C0(f, free)) != 0) {
            take_free(f, free, n);
        } else {
            func_002FA0D0(f, 0);
            func_002FA220(f, func_002FB2D0(f));
        }
        break;
    case 1:
        t = func_002FA060(f);
        if (func_0030C7F0(f, t) == 0) {
            func_002FA0D0(f, 2);
            func_002FA220(f, t);
        } else if ((n = func_002FD4C0(f, free)) != 0) {
            take_free(f, free, n);
        } else {
            func_002FA0D0(f, 3);
            func_002FA220(f, t);
        }
    case 2:
        t = func_002FA060(f);
        o = func_0030AC50(func_002FB2D0(f));
        if (func_0030C7F0(f, t) == 0) {
            func_002FA0D0(f, 2);
            func_002FA220(f, t);
        } else if (func_0030C7F0(f, o) == 0) {
            func_002FA0D0(f, 2);
            func_002FA220(f, o);
        } else if ((n = func_002FD4C0(f, free)) != 0) {
            take_free(f, free, n);
        } else {
            func_002FA0D0(f, 3);
            func_002FA220(f, t);
        }
    case 3:
        o = func_0030AC50(func_002FB2D0(f));
        func_002FD5A0(f, have, lack, &nh, &nl);
        no = func_002FD660(f, others);
        if ((n = func_002FD4C0(f, free)) != 0) {
            take_free(f, free, n);
        } else if (func_0030C7F0(f, o) == 0) {
            func_002FA0D0(f, 2);
            func_002FA220(f, o);
        } else if (nh >= 4) {
            func_002FA0D0(f, 7);
            func_002FA220(f, 0xFF);
        } else {
            g = func_002FDCB0(f, others, no);
            if (no + 1 >= 10 && IS_FORCE(g)) {
                func_002FA0D0(f, 4);
                func_002FA220(f, g);
            } else if (IS_FORCE(g = func_002FDD90(f, others, no))) {
                func_002FA0D0(f, 5);
                func_002FA220(f, g);
            } else if (IS_FORCE(t = func_002FDD90(f, others, no))) {
                func_002FA0D0(f, 6);
                func_002FA220(f, t);
            }
        }
        break;
    }
}

/* 0x002FECA0, 0x94 bytes, matching. Plan 0 kept while its target is the force's own region; replanned
 * when the target is no force (a target held by another force is left as it is). */
void func_002FECA0(int f)
{
    int t = func_002FA390(f);

    if (!IS_FORCE(t)) {
        func_002FE6C0(f);
    } else if (f == func_0030AFF0(t)) {
        func_002FA0D0(f, 0);
        func_002FA220(f, func_002FB2D0(f));
    }
}

/* 0x002FED40, 0x60 bytes, matching. Plan 2 done once the trait is had. */
void func_002FED40(int f)
{
    int t = func_002FA390(f);

    if (t >= 8)
        func_002FE6C0(f);
    else if (func_0030C7F0(f, t) != 0)
        func_002FA0D0(f, 3);
}

/* 0x002FEDA0, 0x98 bytes, matching. Plan 1 kept while its target force can still be reached. */
void func_002FEDA0(int f)
{
    int t = func_002FA390(f);

    if (func_002FE2F0(f) == 0)
        return;
    if (t >= 8)
        func_002FE6C0(f);
    else if (func_002FDE80(f, t) != 0) {
        func_002FA0D0(f, 2);
        func_002FA220(f, t);
    } else
        func_002FE6C0(f);
}

extern void (*g_004147C0[7])(int f);     /* the plan steppers by plan kind */
extern int g_004147E0[];                 /* command base values */
extern int g_00414800[][2], g_00414830[][2];   /* by officer kind group: two values each */

int func_0030AD80(int f);
int func_0030AE80(int f);
int func_0030AAD0(int g);
static int func_002FD000(int i);
int func_002FD3C0(int c);
int func_002FD050(int i);
int func_002FD1D0(int f, int c, int a);

/* Keeps force `f`'s plan target `pick` of its home region kind's candidates (replans when
 * none). */
static inline void keep_target(int f, int by_list, int (*pick)(int *, int), int (*pick2)(int, int *, int))
{
    int l[28], t = func_002FA390(f), n;

    if (IS_FORCE(t) && func_002F8CB0(t) != 0)
        return;
    n = func_002FD7C0(f, func_0030AC50(func_002FB2D0(f)), l);
    t = by_list ? pick(l, n) : pick2(f, l, n);
    if (IS_FORCE(t))
        func_002FA220(f, t);
    else
        func_002FE6C0(f);
}

/* 0x002FEE40, 0xD4 bytes, matching. Plan 4: a new target when the old one is gone (the largest). */
void func_002FEE40(int f)
{
    keep_target(f, 1, func_002FD8B0, 0);
}

/* 0x002FEF20, 0xD8 bytes, matching. Plan 5: the same, the most similar. */
void func_002FEF20(int f)
{
    keep_target(f, 0, 0, func_002FD9F0);
}

/* 0x002FF000, 0xD4 bytes, matching. Plan 6: the same, the fewest officers. */
void func_002FF000(int f)
{
    keep_target(f, 1, func_002FDBA0, 0);
}

/* 0x002FF0E0, 0x4C bytes, matching. Steps force `f`'s plan. */
void func_002FF0E0(int f)
{
    int k = func_002FA160(f);

    if (k < 7)
        g_004147C0[k](f);
}

/* 0x002FF130, 0x7C bytes, matching. Officer `i`'s kind's row (0-5). */
int func_002FF130(u32 i)
{
    int r = 6;

    switch (func_002F2EA0(i)) {
    case 0: case 1: case 2:
        r = 0;
        break;
    case 3: case 4: case 5:
        r = 1;
        break;
    case 6: case 7: case 8:
        r = 2;
        break;
    case 9: case 10: case 11:
        r = 3;
        break;
    case 12:
        r = 4;
        break;
    case 13:
        r = 5;
        break;
    }
    return r;
}

/* 0x002FF1B0, 0x74 bytes, matching. Officer `i`'s kind's column (0-4). */
int func_002FF1B0(u32 i)
{
    int r = 5;

    switch (func_002F2EA0(i)) {
    case 1: case 4: case 7: case 10:
        r = 0;
        break;
    case 0: case 3: case 6: case 9:
        r = 1;
        break;
    case 2: case 5: case 8: case 11:
        r = 2;
        break;
    case 12:
        r = 3;
        break;
    case 13:
        r = 4;
        break;
    }
    return r;
}

/* 0x002FF230, 0xF8 bytes, matching. How much officer `i` wants command `c`: its base plus its
 * kind's values (the first pair for func_00313F40 commands, the second for func_00313F80 ones). */
int func_002FF230(int c, u32 i)
{
    int r = func_002FF130(i), col = func_002FF1B0(i), v = g_004147E0[func_00313BF0(c)];

    if (func_00313F40(c) != 0)
        v += g_00414800[r][0] + g_00414830[col][0];
    else if (func_00313F80(c) != 0)
        v += g_00414800[r][1] + g_00414830[col][1];
    return v;
}

/* 0x002FF330, 0x110 bytes, matching. Sorts commands `c` by their values `v` (`n`), highest first, ties at
 * random. */
void func_002FF330(int *c, int *v, int n)
{
    int a;
    int b;
    int x;
    int y;
    int t;

    for (x = 0; x < n; x++) {
        a = v[x];

        for (y = x + 1; y < n; y++) {
            b = v[y];

            if (a < b || (a == b && func_0030CB50(0x32) != 0)) {
                t = c[x];

                c[x] = c[y];
                c[y] = t;
                a = b;
            }
        }
    }
}

/* 0x002FF440, 0x150 bytes, matching. Force `f`'s region that lacks the most (more than its power / 200 +
 * 5 for kind 4); -1 for none. */
int func_002FF440(int f, int kind)
{
    int reg[28];
    int n;
    int d;
    int best;
    int k;
    int most;

    n = func_002FB320(f, reg);
    best = 0x19;
    most = 0;
    for (k = 0; k < n; k++) {
        d = func_0030AD80(reg[k]);    /* what it has, then what it lacks */
        if (d != func_0030AE80(reg[k])) {
            d = func_0030AE80(reg[k]) - d;
            if (kind != 4 || func_002FAD90(f) / 200 + 5 < d) {
                if (!IS_FORCE(best) || most < d) {
                    best = reg[k];
                    most = d;
                }
            }
        }
    }
    if (best < 0 || best >= func_0030AB90())
        best = -1;
    return best;
}

/* 0x002FF590, 0xA8 bytes, matching. 0 when force `f` (two regions or more) has three regions lacking,
 * else -1. */
int func_002FF590(int f)
{
    int reg[28], n = func_002FB320(f, reg), k, m;

    if (n < 2)
        return -1;
    m = 0;
    for (k = 0; k < n; k++) {
        if (func_0030AD80(reg[k]) < func_0030AE80(reg[k]))
            m++;
    }
    return m < 3 ? -1 : 0;
}

/* 0x002FF640, 0x80 bytes, matching. 0 when the player's force can pay a fifth of `a`'s cost, else -1
 * (the computer: -1). */
int func_002FF640(int f, int a)
{
    if (func_002FB2A0(f) == 0)
        return -1;
    return func_00313DB0(a, f) / 5 < func_002F9190(f) ? 0 : -1;
}

/* 0x002FF6C0, 0x44 bytes, matching. -1 for command 9 of a computer force, else 0. */
int func_002FF6C0(int f, int c)
{
    if (func_002FB2A0(f) == 0 && c == 9)
        return -1;
    return 0;
}

#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
/* 0x002FF710, 0x278 bytes, matching. Officer `i`'s first ten commands it may give this turn, sorted by
 * how much it wants them; the first one with a target goes into slot `k` of `out`. */
void func_002FF710(int *out, u32 i, int k, int a, int b)
{
    int cmd[100];
    int val[100];
    int c;
    int f;
    int j;
    int n;
    int *pc;
    int *pj;
    int *pv;

    f = func_002F4080(i);
    c = 0;
    n = 0;
    if (c < 10) {
        pc = cmd;
        pv = val;
        do {
            if (func_002FD000(c) == 0 && func_002FD3C0(c) == 0 && func_002FD310(f, c) != 0
                && func_002FD050(c) == 0 && func_002FD1D0(f, c, 0) != 0
                && func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) != 0
                && (c != 5 || func_00327C00() == 1 || func_00328190(c) != 0)) {
                *pc = c;
                *pv = func_002FF230(c, i);
                pc++;
                pv++;
                n++;
            }
        } while (++c <= 9);
    }
    if (n == 0)
        return;
    func_002FF330(cmd, val, n);
    j = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t;

            if (*pj != 6 && func_002F9060(f) >= 60000)
                continue;
            t = -1;
            switch (*pj) {
            case 0: case 1: case 2: t = 0; break;
            case 3: case 4: t = func_002FF440(f, *pj); break;
            case 5: t = func_002FF590(f); break;
            case 6: case 8: t = func_002FF640(f, *pj); break;
            case 7: case 9: t = func_002FF6C0(f, *pj); break;
            }
            if (t != -1) {
                out[k + 1] = cmd[j];
                out[k + 3] = t;
                return;
            }
        } while (pj++, ++j < n);
    }
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off
/* 0x002FF990, 0xE0 bytes, matching. 0 when force `f` may raise its value for command 10-12 (below grade
 * 5 and one of officers `l` (`n`) has the weapon group of that value), else -1. */
int func_002FF990(int f, int c, u32 *l, int n)
{
    int v = 3, k;

    if (c == 10)
        v = 0;
    else if (c == 11)
        v = 1;
    else if (c == 12)
        v = 2;
    if (v == 3)
        return -1;
    if (func_002F9480(f, v) >= 5)
        return -1;
    k = 0;
    if (n > 0) {
        do {
            if (v == func_0030AAD0(func_002F5890(*l)))
                return 0;
            l++;
        } while (++k < n);
    }
    return -1;
}
#pragma pop

int func_0030C4E0(int r, int *out);
void func_0030BBD0(int f, int a);
void func_0030B440(int f);

/* 0x002FFA70, 0xF8 bytes, matching. How many of region `r`'s neighbours its force can attack. */
int func_002FFA70(int r)
{
    int n;
    int l[8];
    int g;
    int f;
    int k;
    int m;

    f = func_0030AFF0(r);
    if (!IS_FORCE(f))
        return 0;
    m = 0;
    n = func_0030C4E0(r, l);
    for (k = 0; k < n; k++) {
        g = func_0030AFF0(l[k]);

        if (IS_FORCE(g) && func_002FD6E0(f, g) != 0)
            m++;
    }
    return m;
}

/* 0x002FFB70, 0x1EC bytes, matching. Force `f`'s region that most needs troops (for command 0xF only
 * those lacking two or more): the largest lack, then the most threatened, then its home, then
 * the largest, then at random; -1 for none. */
int func_002FFB70(int f, int c)
{
    int reg[28];
    int n;
    int home;
    int best;
    int k;
    int lack;
    int thr;
    int isHome;
    int size;
    int d;
    int t;
    int h;

    n = func_002FB320(f, reg);
    home = func_002FB2D0(f);
    thr = -1;
    best = 0x19;
    lack = 0;
    isHome = thr;
    size = thr;
    for (k = 0; k < n; k++) {
        d = func_0030B090(reg[k]);
        if (d == func_0030ACE0(reg[k]))
            continue;
        d = func_0030ACE0(reg[k]) - d;
        if (c == 0xF && d <= 1)
            continue;
        if (!IS_FORCE(best) || lack < d) {
            best = reg[k];
            lack = d;
        } else if (d == lack) {
            t = func_002FFA70(reg[k]);
            if (thr < t) {
                best = reg[k];
                thr = t;
            } else if (t == thr) {
                h = home == reg[k];
                if (isHome < h) {
                    best = reg[k];
                    isHome = h;
                } else if (h == isHome) {
                    d = func_0030ACE0(reg[k]);
                    if (d > size || (d == size && func_0030CB50(0x32) != 0)) {
                        best = reg[k];
                        size = d;
                    }
                }
            }
        }
    }
    if (best < 0 || best >= func_0030AB90())
        best = -1;
    return best;
}

/* 0x002FFD60, 0xA8 bytes, matching. 0 when force `f` (two regions or more) has three regions short of
 * troops, else -1. */
int func_002FFD60(int f)
{
    int reg[28], n = func_002FB320(f, reg), k, m;

    if (n < 2)
        return -1;
    m = 0;
    for (k = 0; k < n; k++) {
        if (func_0030B090(reg[k]) < func_0030ACE0(reg[k]))
            m++;
    }
    return m < 3 ? -1 : 0;
}

/* 0x002FFE10, 0x28 bytes, matching. 0 when a stable slot is free, else -1. */
int func_002FFE10(void)
{
    return func_001A06D0() ? 0 : -1;
}

/* 0x002FFE40, 0xB8 bytes, matching. A random horse of the stable below level 9 (-1 for none). */
int func_002FFE40(void)
{
    u8 st[8];
    int ok[6];
    int k;
    int n = 0;

    func_002CAD90(st);
    for (k = 0; k < st[4]; k++) {
        if (func_0019FBC0(st[k])[8] < 9)
            ok[n++] = k;
    }
    if (n == 0)
        return -1;
    return ok[func_0030CB00(n)];
}

#pragma push
#pragma opt_propagation off
/* 0x002FFF00, 0x2B8 bytes, matching. The same as func_002FF710 for commands 10-18. */
void func_002FFF00(int *out, u32 i, int k, int a, int b)
{
    int f = func_002F4080(i), cmd[100], val[100], n, c, j;
    int *pc, *pv, *pj;

    c = 10;
    n = 0;
    if (c <= 0x12) {
        pc = cmd;
        pv = val;
        do {
            if (func_002FD000(c) == 0 && func_002FD3C0(c) == 0 && func_002FD310(f, c) != 0
                && func_002FD1D0(f, c, 0) != 0 && func_002FD050(c) == 0
                && func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) != 0
                && (c != 0x12 || (g_0045D6A0 != 8 && g_0045D6A0 != 0x32 && g_0045D6A0 != 0x33))) {
                *pc = c;
                *pv = func_002FF230(c, i);
                pc++;
                pv++;
                n++;
            }
        } while (++c <= 0x12);
    }
    if (n == 0)
        return;
    func_002FF330(cmd, val, n);
    j = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t = -1, g, m;

            switch (*pj) {
            case 10: case 11: case 12:
                t = func_002FF990(f, *pj, (u32 *)PS2_PTR(a), b);
                break;
            case 0xD:
                m = 0;
                g = 0;
                do {
                    if (func_002F9480(f, g) >= 5)
                        m++;
                } while (++g < 3);
                if (m < 2)
                    t = 0;
                break;
            case 0xE: case 0xF:
                t = func_002FFB70(f, *pj);
                break;
            case 0x10:
                t = func_002FFD60(f);
                break;
            case 0x11:
                t = func_002FFE10();
                break;
            case 0x12:
                t = func_002FFE40();
                break;
            }
            if (t != -1) {
                out[k + 1] = cmd[j];
                out[k + 3] = t;
                return;
            }
            pj++;
        } while (++j < n);
    }
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003001C0, 0xB0 bytes, matching. Whether one of the forces bordering the player's home has five
 * active officers or fewer. */
int func_003001C0(void)
{
    int g, r;

#ifdef SW2E_PC
    r = 0;   /* (the original leaves it unset: it returns what the caller had in s0) */
#endif

    func_0030BBD0(func_002FB2D0(func_00327D50()), 1);
    for (g = 0; g < 0x19; g++) {
        if (func_0030B2F0(g) != 0
            && func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, g, 0, 1, 0) <= 5) {
            r = 1;
            break;
        }
    }
    func_0030B330();
    return r;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x00300270, 0x150 bytes, matching. Whether force `f`'s neighbours lack officers of role 2 or more
 * (`a`, the first in `fa`) or of role 0-1 (`b`, the first in `fb`). */
void func_00300270(int f, int *a, int *fa, int *b, int *fb)
{
    int g;

    *b = 0;
    *a = 0;
    if (fa != 0)
        *fa = 0x19;
    if (fb != 0)
        *fb = 0x19;
    func_0030BBD0(func_002FB2D0(f), 1);
    for (g = 0; g < 0x19; g++) {
        if (func_0030B2F0(g) == 0)
            continue;
        if (*a == 0 && func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, g, 0, 1, 0) < 3) {
            *a = 1;
            if (fa != 0)
                *fa = g;
        }
        if (*b == 0 && func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, g, 0, 0, 0) < 3) {
            *b = 1;
            if (fb != 0)
                *fb = g;
        }
    }
    func_0030B330();
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003003C0, 0x1A0 bytes, matching. How many officers the player's force may still take (its limit less
 * its officers), and the neighbours short of officers of each kind with how many each needs. */
int func_003003C0(int *fa, int *fb, int *na, int *nb)
{
    int f, room, g, m, d;

    f = func_00327D50();
    m = func_002FB430(f);
    room = (int)func_00327E50() - m;
    if (fa != 0)
        *fa = 0x19;
    if (fb != 0)
        *fb = 0x19;
    if (na != 0)
        *na = 0;
    if (nb != 0)
        *nb = 0;
    func_0030BBD0(func_002FB2D0(f), 1);
    for (g = 0; g < 0x19; g++) {
        if (func_0030B2F0(g) == 0)
            continue;
        m = func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, g, 0, 1, 0);
        if (m < 3) {
            d = 3 - m;
            if (fa != 0)
                *fa = g;
            if (na != 0)
                *na += d;
        }
        m = func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, g, 0, 0, 0);
        if (m < 3) {
            d = 3 - m;
            if (fb != 0)
                *fb = g;
            if (nb != 0)
                *nb += d;
        }
    }
    func_0030B330();
    return room;
}
#pragma pop

/* 0x00300560, 0x20 bytes, matching. */
int func_00300560(int *fa, int *fb)
{
    return func_003003C0(fa, fb, 0, 0);
}

/* 0x00300580, 0x40 bytes, matching. 0 when region `r` has officers of rank 1, else -1. */
int func_00300580(int r)
{
    return func_002F7D90(0, (int (*)(u32, int, int))func_002F8740, r, 0, 0, 0) == 0 ? -1 : 0;
}

/* 0x003005C0, 0x40 bytes, matching. 0 when there are officers of rank 1, else -1. */
int func_003005C0(int r)
{
    return func_002F7D90(0, (int (*)(u32, int, int))func_002F8710, r, 0, 0, 0) == 0 ? -1 : 0;
}

/* 0x00300600, 0xE8 bytes, matching. The first free officer near force `f` (named ones only when `named`,
 * others only when `other`); -1 for none. */
int func_00300600(int f, int named, int other)
{
    int n, k;
    u32 *l;

    func_0030B440(func_002FB2D0(f));
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8570, 0, 0, 0, 0);
    l = func_002F7B10();
    for (k = 0; k < n; k++, l++) {
        if (func_002F3F20(*l) != 0) {
            if (named != 0)
                break;
        } else if (other != 0)
            break;
    }
    l = func_002F7B10();
    return k < n ? (int)l[k] : -1;
}

int func_00308980(u32 i, int f);
void func_002F87D0(u32 *l, int n, int (*less)(u32, u32, int, int), int a, int b);

/* Whether officer `i` is named or created (not a generic one). */
#define SPECIAL(i) ((int)(i) < 0x1C || (int)(i) > 399)

static inline int officer_no_ok(int o)
{
    return o >= 0 && o < 0x19F;
}

/* 0x003006F0, 0x22C bytes, matching. The officer of list `l` (`n`) force `f` would recruit: of the
 * computer's or free officers (named ones when `named`, others when `other`, below level 19),
 * by a random rule (most soldiers, highest level or a special one), if func_00308980 allows;
 * -1 for none. */
int func_003006F0(int f, int named, int other, u32 *l, int n)
{
    int best;
    int rule;
    int v, lv;
    int k;
    int top;

    if (n == 0)
        return -1;
    best = 0x19F;
    top = 0;
    rule = func_0030CB00(3);
    for (k = 0; k < n; l++, k++) {
        v = func_002F4080(*l);
        if (IS_FORCE(v) && func_002FB2A0(v) != 0)
            continue;
        if (func_002F3F20(*l) != 0) {
            if (named == 0)
                continue;
        } else if (other == 0) {
            continue;
        }
        lv = func_002F41E0(*l);
        if (lv >= 0x13)
            continue;
        v = 0;
        switch (rule) {
        case 0:
            if ((int)*l < 0x1C || !((int)*l < 0x190)) {
                v = 1;
            } else {
                v = 0;
            }
            break;
        case 1:
            v = lv;
            break;
        case 2:
            v = func_002F3770(*l);
            break;
        }
        if (!officer_no_ok(best) || v > top || (v == top && func_0030CB50(0x32) != 0)) {
            best = *l;
            top = v;
        }
    }
    if (officer_no_ok(best)) {
        best = func_00308980(best, f) != 0 ? best : -1;
        return best;
    }
    return -1;
}

/* 0x00300920, 0xBC bytes, matching. The officer force `f` would recruit among the free officers of its
 * region and its neighbours. */
int func_00300920(int f, int named, int other)
{
    int n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8630, f, 0, 0, 0);

    func_0030B540(func_002FB2D0(f));
    n += func_002F7D90(n, (int (*)(u32, int, int))func_002F8480, 0, 0, 1, 0);
    func_0030B330();
    return func_003006F0(f, named, other, func_002F7B10(), n);
}

/* 0x003009E0, 0xA4 bytes, matching. The same among all free officers and the other forces' officers. */
int func_003009E0(int f, int named, int other)
{
    int n = func_002F7D90(0, (int (*)(u32, int, int))func_002F85E0, 0, 0, 0, 0);

    n += func_002F7D90(n, (int (*)(u32, int, int))func_002F8430, f, 0, 0, 0);
    return func_003006F0(f, named, other, func_002F7B10(), n);
}

#pragma push
#pragma opt_propagation off
/* 0x00300A90, 0x2F0 bytes, matching. The same as func_002FF710 for the recruiting commands 0x1D-0x22
 * (the player's force only while it has room for officers or a neighbour lacks them). */
void func_00300A90(int *out, u32 i, int k, int a, int b)
{
    int cmd[100];
    int val[100];
    int c;
    int f;
    int n;
    int j;
    int ok;
    int *pj;
    int *pc;
    int *pv;
    int na, nb;

    ok = 1;
    f = func_002F4080(i);
    if (func_002FB2A0(f) != 0) {
        if (b >= (int)func_00327E50()) {
            ok = 0;
        } else {
            if (func_003001C0() == 0)
                ok = 0;
        }
    }
    c = 0x1D;
    n = 0;
    if (c < 0x23) {
        pc = cmd;
        pv = val;
        do {
            if (ok && func_002FD000(c) == 0 && func_002FD3C0(c) == 0 && func_002FD310(f, c) != 0
                && func_002FD050(c) == 0 && func_002FD1D0(f, c, 0) != 0
                && func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) != 0
                && (c != 0x22 || func_00327C00() == 2 || func_00328190(c) != 0)) {
                *pc = c;
                *pv = func_002FF230(c, i);
                pc++;
                pv++;
                n++;
            }
        } while (++c <= 0x22);
    }
    if (n == 0)
        return;
    func_00300270(f, &na, 0, &nb, 0);
    func_002FF330(cmd, val, n);
    j = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t = -1;

            switch (*pj) {
            case 0x1D: t = func_00300580(f); break;
            case 0x1E: t = func_003005C0(f); break;
            case 0x21: t = func_00300600(f, na, nb); break;
            case 0x1F: t = func_00300920(f, na, nb); break;
            case 0x20: t = func_003009E0(f, na, nb); break;
            case 0x22: t = func_00300920(f, na, nb); break;
            }
            if (t != -1) {
                out[k + 1] = cmd[j];
                out[k + 3] = t;
                return;
            }
            pj++;
        } while (++j < n);
    }
}
#pragma pop

/* 0x00300D80, 0x16C bytes, matching. An officer of list `l` (`n`, below level 19) by a random rule (at
 * random, highest level or a special one); -1 for none. */
int func_00300D80(u32 *l, int n)
{
    int best = 0x19F;
    int k, top = 0, rule = func_0030CB00(3), lv, v, ok;

    for (k = 0; k < n; k++, l++) {
        lv = func_002F41E0(*l);
        if (lv >= 0x13)
            continue;
        v = 0;
        switch (rule) {
        case 0:
            if ((int)*l < 0x1C || (int)*l >= 400)
                v = 1;
            else
                v = 0;
            break;
        case 1:
            v = lv;
            break;
        case 2:
            v = func_0030CB00(0x19F);
            break;
        }
        ok = !(best < 0) && best < 0x19F;
        if (!ok || v > top || (v == top && func_0030CB50(0x32) != 0)) {
            best = *l;
            top = v;
        }
    }
    if (best < 0 || best >= 0x19F)
        best = -1;
    return best;
}

/* 0x00300EF0, 0x88 bytes, matching. Order: special officers first, else at random. */
int func_00300EF0(int i, int j)
{
    if ((i < 0x1C || i >= 400) && !SPECIAL(j))
        return 1;
    if ((j < 0x1C || j >= 400) && !SPECIAL(i))
        return 0;
    return func_0030CB00(2);
}

/* 0x00300F80, 0x60 bytes, matching. Order: lower level first, else at random. */
int func_00300F80(u32 i, u32 j)
{
    int a = func_002F41E0(i), b = func_002F41E0(j);

    if (a < b)
        return 1;
    if (b < a)
        return 0;
    return func_0030CB00(2);
}

/* 0x00300FE0, 0x60 bytes, matching. Order: higher level first, else at random. */
int func_00300FE0(u32 i, u32 j)
{
    int a = func_002F41E0(i), b = func_002F41E0(j);

    if (b < a)
        return 1;
    if (a < b)
        return 0;
    return func_0030CB00(2);
}

/* Whether `i` is an officer (the original's inlined range test, kept in a register). */
static inline int officer_in_range(int i)
{
    int ok = !(i < 0);

    if (ok)
        ok = i < 0x19F;
    return ok;
}

/* The same test written as one expression (where the original has no extra nop). */
static inline int officer_in_range2(int i)
{
    return !(i < 0) && i < 0x19F;
}

/* 0x00301040, 0x248 bytes, matching. For the training commands 0x24-0x2A: the pair of officers of list
 * `l` (`n`, two or more) to train, sorted by a random rule, when force `f` has twice the cost
 * and the trained value is below 1000; the first is returned (-1 when not) and the second goes
 * into `second`. */
int func_00301040(int f, int c, u32 *l, int n, u32 *second)
{
    int rule = func_0030CB00(3), first, ok;

    if (n < 2)
        return -1;
    if (func_002F9190(f) <= func_00313FC0(c, 0, f) / 2)
        return -1;
    switch (c) {
    case 0x24: case 0x28:
        if ((int)func_003297D0() >= 1000)
            return -1;
        break;
    case 0x25: case 0x29:
        if ((int)func_00329810() >= 1000)
            return -1;
        break;
    case 0x26: case 0x2A:
        if ((int)func_00329790() >= 1000)
            return -1;
        break;
    case 0x27:
        if ((int)func_003297D0() >= 1000 && (int)func_00329810() >= 1000 && (int)func_00329790() >= 1000)
            return -1;
        break;
    }
    if (rule == 0)
        func_002F87D0(l, n, (int (*)(u32, u32, int, int))func_00300EF0, 0, 0);
    else if (rule == 1)
        func_002F87D0(l, n, (int (*)(u32, u32, int, int))func_00300F80, 0, 0);
    else
        func_002F87D0(l, n, (int (*)(u32, u32, int, int))func_00300FE0, 0, 0);
    first = l[0];
    *second = l[1];
    ok = 0;
    if (first < 0)
        ;
    else if (first < 0x19F)
        ok = 1;
    if (ok && officer_in_range(*second))
        return first;
    return -1;
}

#pragma push
#pragma opt_propagation off
/* 0x00301290, 0x248 bytes, matching. The same as func_002FF710 for commands 0x23-0x2A (training). */
void func_00301290(int *out, u32 i, int k, int a, int b)
{
    int cmd[100];
    int val[100];
    int c;
    int f;
    int n;
    int *pj;
    int *pc;
    int *pv;
    u32 second;

    f = func_002F4080(i);
    c = 0x23;
    n = 0;
    if (c < 0x2B) {
        pc = cmd;
        pv = val;
        do {
            if (func_002FD000(c) == 0 && func_002FD3C0(c) == 0 && func_002FD310(f, c) != 0
                && func_002FD050(c) == 0 && func_002FD1D0(f, c, 0) != 0
                && func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) != 0
                && (c != 0x27 || func_00327C00() == 3 || func_00328190(c) != 0)) {
                *pc = c;
                *pv = func_002FF230(c, i);
                pc++;
                pv++;
                n++;
            }
        } while (++c <= 0x2A);
    }
    if (n == 0)
        return;
    func_002FF330(cmd, val, n);
    c = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t = -1;

            switch (*pj) {
            case 0x23:
                t = func_00300D80((u32 *)PS2_PTR(a), b);
                break;
            case 0x24: case 0x25: case 0x26: case 0x27:
                t = func_00301040(f, *pj, (u32 *)PS2_PTR(a), b, &second);
                break;
            case 0x28: case 0x29: case 0x2A:
                t = -1;
                break;
            }
            if (t != -1) {
                out[k + 1] = cmd[c];
                out[k + 3] = t;
                out[k + 5] = second;
                return;
            }
            pj++;
        } while (++c < n);
    }
}
#pragma pop

/* 0x003014E0, 0xD0 bytes, matching. Whether computer force `f` is at peace with the player and every
 * other computer force is not. */
int func_003014E0(int f)
{
    int l[28], p, n, k;

    if (func_002FB2A0(f) != 0)
        return 0;
    p = func_00327D50();
    if (func_002FAFA0(f, p) == 0)
        return 0;
    n = func_002FD660(f, l);
    for (k = 0; k < n; k++) {
        if (func_002FB2A0(l[k]) == 0 && func_002FAFA0(l[k], p) == 0)
            return 0;
    }
    return 1;
}

/* 0x003015B0, 0x80 bytes, matching. Whether force `f` has a relation with every other force. */
int func_003015B0(int f)
{
    int l[28], n = func_002FD660(f, l), k;

    for (k = 0; k < n; k++) {
        if (func_002FAFA0(f, l[k]) == 0)
            return 0;
    }
    return 1;
}

static int func_002FD120(int i);
int func_002FC220(int g);

/* The value of force `g` by random rule `rule` (2: a leader with a low number, 1: +0x75,
 * 0: its regions). */
static inline int force_value(int g, int rule)
{
    if (rule == 2)
        return 0x19F - func_002F8F20(g);
    if (rule == 1)
        return func_002FA490(g);
    if (rule == 0)
        return func_002FB3B0(g);
    return 0;
}

/* 0x00301630, 0x35C bytes, matching. The force computer force `f` would ally with (diplomacy): only while
 * it has no kind 2 relation and fewer than three, at least two other forces, most neighbours not
 * yet allied, from year 188 on scaled by the player's size, and two or more regions bordered;
 * then the best by a random rule among the free neighbours (not its plan's target, not the
 * second list). -1 for none. */
int func_00301630(int f)
{
    int l[28];
    int rule;
    int plan;
    int best;
    int n;
    int m;
    int tgt;
    int y;
    int top;
    int k;
    int v;
    int h;

    h = func_002FB2A0(f);
    plan = func_002FA160(f);
    if (h == 0 && (u32)(plan - 1) < 2)
        return -1;
    if (func_002FB120(f) != 0)
        return -1;
    if (func_002FB100(f) >= 3)
        return -1;
    if (func_002FD660(f, l) < 2)
        return -1;
    n = func_002FB5A0(f, l);
    if (n == 0)
        return -1;
    m = 0;
    for (k = 0; k < n; k++) {
        if (func_002FAFA0(f, l[k]) != 0)
            m++;
    }
    if (m * 10 / n > 5)
        return -1;
    y = (u32)func_00327C70() < 0xBC ? 0xBC : func_00327C70();
    if ((u32)(y - func_00327C70()) < (u32)(0x19 - func_002FB3B0(func_00327D50())))
        return -1;
    if (func_002FB6D0(f) < 2)
        return -1;
    if (n - m == 1)
        return -1;
    tgt = 0x19;
    if (h == 0 && func_002FA210(plan) != 0)
        tgt = func_002FA390(f);
    best = 0x19;
    top = 0;
    rule = func_0030CB00(3);
    for (k = 0; k < n; k++) {
        if (func_002FB120(l[k]) != 0)
            continue;
        if (func_002FAFA0(f, l[k]) != 0)
            continue;
        if (tgt == l[k])
            continue;
        if (func_002FD120(l[k]) != 0)
            continue;
        v = 0;
        switch (rule) {
        case 0:
            v = func_002FB3B0(l[k]);
            break;
        case 1:
            v = func_002FA490(l[k]);
            break;
        case 2:
            v = 0x19F - func_002F8F20(l[k]);
            break;
        }
        if (!IS_FORCE(best) || v > top || (v == top && func_0030CB50(0x32) != 0)) {
            best = l[k];
            top = v;
        }
    }
    if (best < 0)
        goto none;
    if (best < func_0030AB90())
        goto done;
none:
    best = -1;
done:
    return best;
}

/* 0x00301990, 0x1DC bytes, matching. The force computer force `f` (without an ally) would make its ally,
 * among the computer forces it has a relation with (when it has an attackable neighbour). */
int func_00301990(int f)
{
    int l[28], n, best, rule, k, top, v;

    if (IS_FORCE(func_002FA5A0(f)))
        return -1;
    if (func_002FD660(f, l) < 2)
        return -1;
    if (func_002FD730(f, l) == 0)
        return -1;
    n = func_002FB040(f, l);
    best = 0x19;
    top = 0;
    rule = func_0030CB00(3);
    for (k = 0; k < n; k++) {
        if (func_002FB2A0(l[k]) != 0)
            continue;
        v = 0;
        switch (rule) {
        case 0:
            v = func_002FB3B0(l[k]);
            break;
        case 1:
            v = func_002FA490(l[k]);
            break;
        case 2:
            v = 0x19F - func_002F8F20(l[k]);
            break;
        }
        if (!IS_FORCE(best) || v > top || (v == top && func_0030CB50(0x32) != 0)) {
            best = l[k];
            top = v;
        }
    }
    return IS_FORCE(best) ? best : -1;
}

/* 0x00301B70, 0x220 bytes, matching. The small computer force (a seventh of `f`'s regions or less, a
 * neighbour without a kind 3 relation and free or tied to the player) large force `f` (eight
 * regions or more, four forces or more, one of them small) would swallow, 30% of the time. */
int func_00301B70(int f)
{
    int l[28], n = func_002FD660(f, l), mine, best, top, k;

    if (n + 1 < 4)
        return -1;
    if (func_002FB120(f) != 0)
        return -1;
    for (k = 0; k < n; k++) {
        if (func_002FB3B0(l[k]) <= 3)
            break;
    }
    if (k == n)
        return -1;
    mine = func_002FB3B0(f);
    if (mine < 8)
        return -1;
    best = 0x19;
    top = 0;
    for (k = 0; k < n; k++) {
        int s, a;

        if (func_002FB2A0(l[k]) != 0)
            continue;
        s = func_002FB3B0(l[k]);
        if (s * 7 >= mine || func_002FB500(f, l[k]) == 0 || func_002FB220(l[k]) != 0)
            continue;
        a = func_002FB1A0(l[k]);
        if (a != 0x19 && func_002FB2A0(a) == 0)
            continue;
        if (!IS_FORCE(best) || s > top || (s == top && func_0030CB50(0x32) != 0)) {
            best = l[k];
            top = s;
        }
    }
    if (best < 0)                        /* (no force: straight to the -1 of the chance test) */
        goto none;
    if (best >= func_0030AB90()) {
        best = -1;
    } else if (func_0030CB50(0x1E) == 0) {
none:
        best = -1;
    }
    return best;
}

/* 0x00301D90, 0x32C bytes, matching. The force computer force `f` would break with: the player when only
 * tied by kind 2 and the player cannot attack; nobody while an untied force borders it; for the
 * computer, the player when the player is smaller (regions, then policy) or by chance from its
 * policy; otherwise the largest tied force it borders. -1 for none. */
int func_00301D90(int f)
{
    int l[28];
    int p;
    int plan;
    int n;
    int k;
    int best;
    int top;
    int pct;
    int pol;
    int s;

    p = func_00327D50();
    if (func_002F9C90(p, f) == 2 && func_002FD730(p, l) == 0)
        return p;
    plan = func_002FA160(f);
    if (func_002FB2A0(f) == 0) {
        if (plan == 0 || plan == 3)
            return -1;
        if (func_002F9C90(f, p) != 2)
            return -1;
    }
    n = func_002FB5A0(f, l);
    if (n != 0) {
        for (k = 0; k < n; k++) {
            if (func_002FAFA0(f, l[k]) == 0)
                return -1;
        }
    }
    if (func_002FB2A0(f) == 0) {
        if (func_002FB3B0(p) < func_002FB3B0(f))
            return p;
        if (func_002F95C0(p) < func_002F95C0(f))
            return p;
        pol = func_002F95C0(f);
        if (pol >= 0xE || pol < 2)
            pol = 0;
        pct = (100 - pol * 7) / 2;
        if (pct < 4)
            pct = 4;
        if (func_0030CB50(pct) != 0)
            return p;
        goto none;
    }
    n = func_002FB040(f, l);
    if (n == 0)
        return -1;
    best = 0x19;
    top = 0;
    for (k = 0; k < n; k++) {
        if ((func_002F9C90(f, l[k]) == 2 || (int)func_002F9D50(f, l[k]) >= 2 || func_002FB500(f, l[k]) != 0)
            && func_002FD120(l[k]) == 0) {
            s = func_002FB3B0(l[k]);
            if (!IS_FORCE(best) || s > top || (s == top && func_0030CB50(0x32) != 0)) {
                best = l[k];
                top = s;
            }
        }
    }
    if (best < 0)
        goto nobest;
    if (best < func_0030AB90())
        goto done;
nobest:
    best = -1;
done:
    return best;
none:
    return -1;
}

/* 0x003020C0, 0x230 bytes, matching. Whether force `f` can buy a better policy (it can pay
 * command 0x30 and the policy step is not already settled): the player when it has the gold for
 * the next policy (or by chance); the computer when a tied force of similar policy and size can
 * afford its own next one; returns `f` or -1. */
int func_003020C0(int f)
{
    int pol;
    int gold;
    int ok[28];                 /* the last word is the cost call's spare output */
    int n;
    int g;
    int p2;
    int c;

    pol = func_002F95C0(f);
    if (func_002F9060(f) <= func_00313DB0(0x30, f))
        return -1;
    if ((u16)func_002F9550(f) == 100)
        return -1;
    if (0xD < pol)
        return -1;
    gold = func_002FC220(f);
    n = 0;
    for (g = 0; g < 0x19; g++) {
        if (func_002F8CB0(g) != 0 && g != f && g != func_00327D50() && func_002FAFA0(f, g) != 0) {
            p2 = func_002F95C0(g);
            c = func_002FC220(g);
            if (func_002F9690(p2 + 1, &ok[27]) <= c && pol - p2 < 4
                && func_002FB3B0(f) / 3 <= func_002FB3B0(g))
                ok[n++] = g;
        }
    }
    if (func_002F9730(f, (u16)func_002F9550(f), gold) == 100)
        return -1;
    if (func_002FB2A0(f) != 0) {
        if (gold < func_002F9690(pol + 1, &ok[27]) && func_0030CB50(0x32) != 0)
            return -1;
        return f;
    }
    if (n == 0)
        f = -1;
    return f;
}

/* 0x003022F0, 0x8 bytes, matching. Command 0x31 is never chosen: -1. */
int func_003022F0(int f)
{
    return -1;
}

/* 0x00302300, 0x60 bytes, matching. 0 when force `f` has three times command 0x32's cost, else -1. */
int func_00302300(int f)
{
    return func_00313FC0(0x32, 0, f) / 3 < func_002F9190(f) ? 0 : -1;
}

extern int (*g_00414860[9])(int f, u32 i);   /* targets of commands 0x2B-0x33 */
extern int (*g_00414890[7])(int f);          /* targets of commands 0x34-0x3A */

static int func_002FD430(int c);
static int func_002FD460(int c);
int func_0030C660(int r);
int func_00308BF0(u32 i, int f);
int func_00309780(int f);

#pragma push
#pragma opt_propagation off
/* 0x00302360, 0x2D0 bytes, matching. The same as func_002FF710 for the diplomacy commands 0x2B-0x33
 * (computer forces only in the early years; 0x2F against a kind 3 relation with the player skips
 * the func_00314C40 test; 0x2F wanted more at peace). */
void func_00302360(int *out, u32 i, int k, int a, int b)
{
    int cmd[100];
    int val[100];
    int c;
    int f;
    int n;
    int j;
    int player;
    int *pj;
    int *pc;
    int *pv;
    u32 lim;

    f = func_002F4080(i);
    player = func_002FB2A0(f);
    if (player == 0) {
        lim = (int)func_00327C40() < 3 ? 4 : 2;
        if (!(lim < (u32)func_00327C70()))
            return;
    }
    c = 0x2B;
    n = 0;
    if (c < 0x34) {
        pc = cmd;
        pv = val;
        do {
            if (func_002FD000(c) != 0 || func_002FD3C0(c) != 0 || func_002FD310(f, c) == 0
                || func_002FD050(c) != 0 || func_002FD1D0(f, c, 0) == 0 || func_002FD430(c) != 0
                || func_002FD460(c) != 0)
                continue;
            if (c == 0x2F && player == 0 && func_002F9C90(f, func_00327D50()) == 3)
                ;
            else if (func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) == 0)
                continue;
            *pc = c;
            *pv = func_002FF230(c, i);
            if (c == 0x2F) {
                if (func_003014E0(f) != 0)
                    *pv += 10;
                else if (func_003015B0(f) != 0)
                    *pv += 5;
            }
            pc++;
            pv++;
            n++;
        } while (++c <= 0x33);
    }
    if (n == 0)
        return;
    func_002FF330(cmd, val, n);
    j = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t;
            int v = *pj - 0x2B;

            if (v < 9 && (t = g_00414860[v](f, i)) != -1) {
                out[k + 1] = cmd[j];
                out[k + 3] = t;
                return;
            }
            pj++;
        } while (++j < n);
    }
}
#pragma pop

static inline int officer_ok2(int o)
{
    return o >= 0 && o < 0x19F;
}

/* 0x00302630, 0x2CC bytes, matching. The enemy officer (of an attackable neighbour's regions near force
 * `f`'s home, the most soldiers) force `f` would try to win over, while it has no envoy yet,
 * by chance from func_00308BF0; -1 for none. */
int func_00302630(volatile int f)
{
    int l[28];
    int reg[28];
    int best;
    int n;
    int y;
    int c;
    int z;
    int x;
    int pct;
    int m;
    int top;
    int player;
    int v;
    int plan;
    u32 *o;

    func_002F7B10();
    if (officer_ok2(func_002F9260(f)))
        return -1;
    player = func_002FB2A0(f);
    if (player == 0) {
        plan = func_002FA160(f);
        if (plan == 0 || plan == 3)
            return -1;
    }
    n = func_002FD730(f, l);
    func_0030B540(func_002FB2D0(f));
    best = 0x19F;
    top = 0;
    for (x = 0; x < n; x++) {
        if (player == 0 && func_002FB2A0(l[x]) == 0)
            continue;
        m = func_002FB320(l[x], reg);
        for (y = 0; y < m; y++) {
            if (func_0030B2F0(reg[y]) == 0)
                continue;
            c = func_002F7D90(0, (int (*)(u32, int, int))func_002F8070, reg[y], 0, 1, 0);
            o = func_002F7B10();
            for (z = 0; z < c; o++, z++) {
                if ((v = func_002F3770(*o)) != 0
                    && (!officer_ok2(best) || v > top || (v == top && func_0030CB50(0x32) != 0))) {
                    best = *o;
                    top = v;
                }
            }
        }
    }
    func_0030B330();
    if (officer_ok2(best)) {
        pct = func_00308BF0(best, f) * 0x82 / 100;
        pct = pct < 100 ? pct : 100;
        best = func_0030CB50(pct) != 0 ? best : -1;
        return best;
    }
    return -1;
}

/* 0x00302900, 0x204 bytes, matching. The weakly held region (under half its troops) of an attackable
 * neighbour that force `f` can reach: the one with the highest func_0030C660, then the force
 * with the lowest func_002FB470 value; -1 for none. */
int func_00302900(int f)
{
    int player = func_002FB2A0(f);
    int best = 0x19;
    int top = 0;
    int l[28];
    int x;
    int reg[28];
    int y;
    int n;
    int m;
    int v;
    int sz = 0;
    int s;

    n = func_002FD730(f, l);
    for (x = 0; x < n; x++) {
        if (player == 0 && func_002FB2A0(l[x]) == 0)
            continue;
        m = func_002FB320(l[x], reg);
        s = func_002FB470(l[x]);
        for (y = 0; y < m; y++) {
            if (func_0030C440(reg[y], f) == 0)
                continue;
            if (func_0030B090(reg[y]) * 10 / func_0030ACE0(reg[y]) >= 5)
                continue;
            v = 0x19F - func_0030C660(reg[y]);
            if (!IS_FORCE(best) || v < top) {
                best = reg[y];
                top = v;
                sz = s;
            } else if (v == top && (s < sz || (s == sz && func_0030CB50(0x32) != 0))) {
                best = reg[y];
                top = v;
                sz = s;
            }

        }
    }
    return IS_FORCE(best) ? best : -1;
}

/* 0x00302B10, 0x134 bytes, matching. Whether region `r` (not its force's home) holds an officer with no
 * tie to its force's leader. */
int func_00302B10(int r)
{
    int g;
    u32 lead;
    u32 i;
    int n;
    int k;
    u32 *o;

    g = func_0030AFF0(r);
    o = func_002F7B10();

    if (!IS_FORCE(g) || r == func_002FB2D0(g))
        return 0;
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, r, 0, 1, 0);
    if (n == 0)
        return 0;
    lead = func_002F8F20(g);
    for (k = 0; k < n; k++, o++) {
        i = *o;

        if (func_002F77A0(lead, i) == 0 && func_002F77F0(lead, i) == 0 && func_002F78C0(lead, i) == 0)
            return 1;
    }
    return 0;
}

/* 0x00302C50, 0x1D4 bytes, matching. The region of an attackable neighbour (not its home, with an
 * officer not tied to its leader) force `f` would stir up, those it can reach first; by chance
 * (60% for the player). -1 for none. */
int func_00302C50(int f)
{
    int l[28], reg[28], player = func_002FB2A0(f), best = 0x19, n, m, x, y, pct;
    int top = 0;

    n = func_002FD730(f, l);
    for (x = 0; x < n; x++) {
        int home;

        if (player == 0 && func_002FB2A0(l[x]) == 0)
            continue;
        home = func_002FB2D0(l[x]);
        m = func_002FB320(l[x], reg);
        for (y = 0; y < m; y++) {
            int v;

            if (home == reg[y] || func_00302B10(reg[y]) == 0)
                continue;
            v = func_0030C440(reg[y], f) != 0 ? 10 : 0;
            if (!IS_FORCE(best) || v > top || (v == top && func_0030CB50(0x32) != 0)) {
                best = reg[y];
                top = v;
            }
        }
    }
    pct = 0x3C;
    if (player == 0)
        pct = 100;
    if (best < 0)
        goto none;
    if (best >= func_0030AB90())
        best = -1;
    else if (func_0030CB50(pct) == 0)
none:
        best = -1;
    return best;
}

/* 0x00302E30, 0x238 bytes, matching. The attackable neighbour force `f` would attack (no ally, three
 * officers per region, its officers at 80% of their soldiers): the one with the fewest
 * officers, then the smallest; -1 for none. */
int func_00302E30(int f)
{
    int best;
    int nr;
    int a;
    int n;
    int oa;
    int k;
    int s;
    int mx;
    int b;
    int l[28];
    int ob;
    u32 *o = func_002F7B10();
    int c;

    if (IS_FORCE(func_002FA6B0(f)))
        return -1;
    nr = func_002FB3B0(f);
    c = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    if (c / nr < 3)
        return -1;
    s = 0;
    mx = 0;
    for (k = 0; k < c; k++, o++) {
        s += func_002F3770(*o);
        mx += func_002F38F0(*o);
    }
    if (s * 10 / mx < 8)
        return -1;
    n = func_002FD730(f, l);
    best = 0x19;
    a = 0;
    b = 0;
    for (k = 0; k < n; k++) {
        oa = func_002FB430(l[k]);
        ob = func_002FB3B0(l[k]);
        if (!IS_FORCE(best) || oa < a) {
            best = l[k];
            a = oa;
            b = ob;
        } else if (oa == a && (ob < b || (ob == b && func_0030CB50(0x32) != 0))) {
            best = l[k];
            a = oa;
            b = ob;
        }
    }
    return IS_FORCE(best) ? best : -1;
}

/* 0x00303070, 0x48 bytes, matching. 0 when officer `f` has no func_002FA790 link and func_00309780 allows, else
 * -1. */
int func_00303070(int f)
{
    if (func_002FA790(f) != 0)
        return -1;
    return func_00309780(f) ? 0 : -1;
}

/* Whether `i` is an officer (the original's inlined range test, kept in a register). */
static inline int officer_ok(int i)
{
    int ok = i >= 0;

    if (ok)
        ok = i < 0x19F;
    return ok;
}

/* 0x003030C0, 0x354 bytes, matching. The enemy officer force `f` would recruit away (as func_00302630,
 * only in regions with an officer not tied to its leader; the player's force needs room; the
 * computer takes the first of each region's sorted list and has double chance). */
int func_003030C0(int f)
{
    int l[28];
    int reg[28];
    int player;
    int plan;
    int n;
    int m;
    int c;
    int x;
    int best;
    int y;
    int z;
    int top;
    int v;
    u32 *o;

    func_002F7B10();
    if (func_002FB2A0(f) != 0 && func_002FB430(f) >= (int)func_00327E50())
        return -1;
    player = func_002FB2A0(f);
    if (player == 0) {
        plan = func_002FA160(f);
        if (plan == 0 || plan == 3)
            return -1;
    }
    n = func_002FD730(f, l);
    func_0030B540(func_002FB2D0(f));
    best = 0x19F;
    top = 0;
    for (x = 0; x < n; x++) {
        if (player == 0 && func_002FB2A0(l[x]) == 0)
            continue;
        m = func_002FB320(l[x], reg);
        for (y = 0; y < m; y++) {
            if (func_0030B2F0(reg[y]) == 0 || func_00302B10(reg[y]) == 0)
                continue;
            c = func_002F7D90(0, (int (*)(u32, int, int))func_002F8070, reg[y], 0, 1, 0);
            o = func_002F7B10();
            if (player == 0) {
                func_002F87D0(o, c, (int (*)(u32, u32, int, int))func_002F8B60, -1, -1);
                if (best == 0x19F) {
                    best = *o;
                    top = 0;
                } else if (func_0030CB50(0x32) != 0) {
                    best = *o;
                    top = 0;
                }
                continue;
            }
            for (z = 0; z < c; z++, o++) {
                if ((v = func_002F3770(*o)) != 0 && (!officer_ok2(best) || v > top || (v == top && func_0030CB50(0x32) != 0))) {
                    best = *o;
                    top = v;
                }
            }
        }
    }
    func_0030B330();
    if (officer_ok(best)) {
        int pct = func_00308BF0(best, f);

        if (player == 0)
            pct <<= 1;
        pct = pct * 0x82 / 100;
        pct = pct < 100 ? pct : 100;
        best = func_0030CB50(pct) != 0 ? best : -1;
        return best;
    }
    return -1;
}

/* 0x00303420, 0x284 bytes, matching. The force (free of kind 2 relations, not tied to `f`, not its plan's
 * target, not in the second list) that is at odds with three other forces or at war with two,
 * the best by a random rule: the one force `f` would ask to join a war. -1 for none. */
int func_00303420(int f)
{
    int tgt, best, top, rule, g, h, a, w, v;
    int pl, plan;

    pl = func_002FB2A0(f);
    plan = func_002FA160(f);
    tgt = 0x19;
    if (pl == 0 && func_002FA210(plan) != 0)
        tgt = func_002FA390(f);
    best = 0x19;
    top = 0;
    rule = func_0030CB00(3);
    for (g = 0; g < 0x19; g++) {
        if (func_002F8CB0(g) == 0 || g == f || func_002FB120(g) != 0 || func_002FAFA0(f, g) != 0
            || tgt == g)
            continue;
        a = 0;
        w = 0;
        for (h = 0; h < 0x19; h++) {
            if (func_002F8CB0(h) != 0 && g != h && f != h && func_002FAFA0(f, h) == 0) {
                if ((int)func_002F9D50(g, h) >= 4)
                    a++;
                if (func_002F9C90(g, h) == 3)
                    w++;
            }
        }
        if ((a > 2 || w >= 2) && func_002FD120(g) == 0) {
            v = 0;
            switch (rule) {
            case 0:
                v = func_002FB3B0(g);
                break;
            case 1:
                v = func_002FA490(g);
                break;
            case 2:
                v = 0x19F - func_002F8F20(g);
                break;
            }
            if (!IS_FORCE(best) || v > top || (v == top && func_0030CB50(0x1E) != 0)) {
                best = g;
                top = v;
            }
        }
    }
    return IS_FORCE(best) ? best : -1;
}

#pragma push
#pragma opt_propagation off
/* 0x003036B0, 0x280 bytes, matching. The same as func_00302360 for the war commands 0x34-0x3A. */
void func_003036B0(int *out, u32 i, int k, int a, int b)
{
    int cmd[100];
    int val[100];
    int c;
    int f;
    int n;
    int j;
    int *pj;
    int *pc;
    int *pv;
    u32 lim;

    f = func_002F4080(i);
    if (func_002FB2A0(f) == 0) {
        lim = (int)func_00327C40() < 3 ? 4 : 2;
        if (!(lim < (u32)func_00327C70()))
            return;
    }
    c = 0x34;
    n = 0;
    if (c < 0x3B) {
        pc = cmd;
        pv = val;
        do {
            if (func_002FD000(c) != 0 || func_002FD3C0(c) != 0 || func_002FD310(f, c) == 0
                || func_002FD050(c) != 0 || func_002FD1D0(f, c, 0) == 0 || func_002FD430(c) != 0
                || func_002FD460(c) != 0 || func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) == 0)
                continue;
            *pc = c;
            *pv = func_002FF230(c, i);
            if (c == 0x2F) {
                if (func_003014E0(f) != 0)
                    *pv += 10;
                else if (func_003015B0(f) != 0)
                    *pv += 5;
            }
            pc++;
            pv++;
            n++;
        } while (++c <= 0x3A);
    }
    if (n == 0)
        return;
    func_002FF330(cmd, val, n);
    j = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t;
            int v = *pj - 0x34;

            if (v < 7 && (t = g_00414890[v](f)) != -1) {
                out[k + 1] = cmd[j];
                out[k + 3] = t;
                return;
            }
            pj++;
        } while (++j < n);
    }
}
#pragma pop

extern void (*g_004148B0[12])(int *out, u32 i, int k, int a, int b);   /* command group choosers */
extern int g_004148E0[][12];             /* by officer mood: the groups to try in order (-1 end) */

int func_002FD280(int f, int c);

/* Whether force `f`'s officer `i` may give command `c` now (lists `a`, `b`). */
static inline int command_ok(int f, u32 i, int c, int a, int b)
{
    return func_002FD000(c) == 0 && func_002FD3C0(c) == 0 && func_002FD310(f, c) != 0
        && func_002FD050(c) == 0 && func_002FD1D0(f, c, 0) != 0 && func_002FD280(f, c) != 0
        && func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) != 0;
}

/* 0x00303930, 0x184 bytes, matching. For the reinforcing commands 0x14-0x16: the officer of list `l`
 * (`n`) missing more than 0 / 1000 / 2000 soldiers with the fewest soldiers, then the highest
 * func_002F3DC0; -1 for none. */
int func_00303930(int c, u32 *l, int n)
{
    int need, best, top, t2, k, s, v;
    u32 *p;

    if (n == 0)
        return -1;
    if (c == 0x14)
        need = 0;
    else if (c == 0x15)
        need = 1000;
    else
        need = 2000;
    best = 0x19F;
    top = 0;
    t2 = 0;
    k = 0;
    if (0 < n) {
        p = l;
        do {
            s = func_002F3770(*p);
            if (need < func_002F38F0(*p) - s) {
                v = func_002F3DC0(*p);
                if (!officer_in_range2(best) || s < top) {
                    best = *p;
                    top = s;
                    t2 = v;
                } else if (s == top && (v > t2 || (v == t2 && func_0030CB50(0x32) != 0))) {
                    best = *p;
                    top = s;
                    t2 = v;
                }
            }
            p++;
        } while (++k < n);
    }
    if (best < 0 || best >= 0x19F)
        best = -1;
    return best;
}

/* 0x00303AC0, 0x228 bytes, matching. For commands 0x17-0x1A: 0 when enough officers of list `l` (`n`)
 * lack soldiers (0x1A: six missing over 200 and at most 80% filled overall), else -1. */
int func_00303AC0(int c, u32 *l, int n)
{
    int mx;
    int k;
    int ok;
    int s;
    int d;
    int cnt;
    int big;
    int many;
    u32 *p;

    if (n == 0)
        return -1;
    cnt = c == 0x19 ? 6 : 0;
    big = 0;
    many = 0;
    s = 0;
    mx = 0;
    k = 0;
    if (0 < n) {
        p = l;
        do {
            d = func_002F38F0(*p) - func_002F3770(*p);
            s += func_002F3770(*p);
            mx += func_002F38F0(*p);
            switch (c) {
            case 0x17:
                if (d < 1000 && d > 10)
                    cnt++;
                if (d > 500)
                    big++;
                break;
            case 0x18:
                if (d < 2000 && d > 500)
                    cnt++;
                if (d > 1000)
                    big++;
                break;
            case 0x19:
                if (d > 2000)
                    big++;
                /* fall through */
            case 0x1A:
                if (d > 200)
                    many++;
                break;
            }
            p++;
        } while (++k < n);
    }
    if (c == 0x1A) {
        if (!(many < 6) && s * 10 / mx < 9)
            return 0;
        return -1;
    }
    ok = !(cnt < 6);
    if (ok)
        ok = !(big < 3);
    return -(ok ^ 1);
}

/* 0x00303CF0, 0xA0 bytes, matching. 0 when all of the six or more officers `l` (`n`) are 90% full. */
int func_00303CF0(u32 *l, int n)
{
    int k;

    if (n < 6)
        return -1;
    for (k = 0; k < n; k++) {
        if (func_002F3770(l[k]) * 10 / func_002F38F0(l[k]) <= 8)
            break;
    }
    return k != n ? -1 : 0;
}

/* 0x00303D90, 0xC8 bytes, matching. 0 when none of officers `l` (`n`) is over 70% full and six of them
 * lack more than 2000 soldiers. */
int func_00303D90(u32 *l, int n)
{
    int k;
    int m = 0;
    int s;
    int mx;

    for (k = 0; k < n; k++) {
        s = func_002F3770(l[k]);
        mx = func_002F38F0(l[k]);
        if (s * 10 / mx > 7)
            break;
        if (mx - s > 2000)
            m++;
    }
    return k == n && m >= 6 ? 0 : -1;
}

#pragma push
#pragma opt_propagation off
/* 0x00303E60, 0x2A8 bytes, matching. The same as func_002FF710 for the troop commands 0x14-0x1C (those
 * for soldiers wanted more when the officers are under 80% full). */
void func_00303E60(int *out, u32 i, int k, int a, int b)
{
    int cmd[100];
    int val[100];
    int avg;
    int c;
    int f;
    int n;
    int j;
    int *pj;
    int *pc;
    int *pv;

    avg = func_002FE240((u32 *)PS2_PTR(a), b);
    f = func_002F4080(i);
    c = 0x14;
    n = 0;
    if (c < 0x1D) {
        pc = cmd;
        pv = val;
        do {
            if (func_002FD000(c) == 0 && func_002FD3C0(c) == 0 && func_002FD310(f, c) != 0
                && func_002FD050(c) == 0 && func_002FD1D0(f, c, 0) != 0
                && func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) != 0
                && (c != 0x1A || func_00327C00() == 4 || func_00328190(c) != 0)) {
                *pc = c;
                *pv = func_002FF230(c, i);
                if (c >= 0x17 && c < 0x1B && avg < 0x50)
                    *pv += 5;
                pc++;
                pv++;
                n++;
            }
        } while (++c <= 0x1C);
    }
    if (n == 0)
        return;
    func_002FF330(cmd, val, n);
    j = 0;
    if (n > 0) {
        pj = cmd;
        do {
            int t = -1;

            switch (*pj) {
            case 0x14: case 0x15: case 0x16:
                t = func_00303930(*pj, (u32 *)PS2_PTR(a), b);
                break;
            case 0x17: case 0x18: case 0x19: case 0x1A:
                t = func_00303AC0(*pj, (u32 *)PS2_PTR(a), b);
                break;
            case 0x1B:
                t = func_00303CF0((u32 *)PS2_PTR(a), b);
                break;
            case 0x1C:
                t = func_00303D90((u32 *)PS2_PTR(a), b);
                break;
            }
            if (t != -1) {
                out[k + 1] = cmd[j];
                out[k + 3] = t;
                return;
            }
            pj++;
        } while (++j < n);
    }
}
#pragma pop

/* The player's officer's most wanted command of `first`..`last`, without a target (`pre` is
 * tested before the usual checks, `cond` after them). */
#define PLAYER_CHOICE(pre, cond)                                                  \
    int cmd[100];                                                                  \
    int val[100];                                                                  \
    int c;                                                                         \
    int f;                                                                         \
    int n;                                                                         \
    int *pc;                                                                       \
    int *pv;                                                                       \
                                                                                   \
    f = func_002F4080(i);                                                          \
    if (func_002FB2A0(f) == 0)                                                     \
        return;                                                                    \
    c = FIRST;                                                                     \
    n = 0;                                                                         \
    if (c < LAST) {                                                                \
        pc = cmd;                                                                  \
        pv = val;                                                                  \
        do {                                                                       \
            if (!(pre) || func_002FD000(c) != 0 || func_002FD3C0(c) != 0           \
                || func_002FD310(f, c) == 0 || func_002FD050(c) != 0               \
                || func_002FD1D0(f, c, 0) == 0 || func_002FD280(f, c) == 0         \
                || func_00314C40(c, i, (unsigned int *)PS2_PTR(a), b) == 0         \
                || !(cond))                                                        \
                continue;                                                          \
            *pc = c;                                                               \
            *pv = func_002FF230(c, i);                                             \
            pc++;                                                                  \
            pv++;                                                                  \
            n++;                                                                   \
        } while (++c <= LAST - 1);                                                 \
    }                                                                              \
    if (n != 0) {                                                                  \
        func_002FF330(cmd, val, n);                                                \
        out[k + 1] = cmd[0];                                                       \
    }

#pragma push
#pragma opt_propagation off
/* 0x00304110, 0x18C bytes, matching. For the player's officers: commands 0x3B-0x40. */
void func_00304110(int *out, u32 i, int k, int a, int b)
{
#define FIRST 0x3B
#define LAST 0x41
    PLAYER_CHOICE(1, 1)
#undef FIRST
#undef LAST
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003042A0, 0x1B8 bytes, matching. Commands 0x41-0x47 (0x43 not while the force holds all regions but
 * one). */
void func_003042A0(int *out, u32 i, int k, int a, int b)
{
#define FIRST 0x41
#define LAST 0x48
    PLAYER_CHOICE(1, c != 0x43 || func_002FB3B0(f) != func_0030AB90() - 1)
#undef FIRST
#undef LAST
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x00304460, 0x1C4 bytes, matching. Commands 0x48-0x4F (0x4F only in year kind 5 or when unlocked). */
void func_00304460(int *out, u32 i, int k, int a, int b)
{
#define FIRST 0x48
#define LAST 0x50
    PLAYER_CHOICE(c != 0x4F || func_00327C00() == 5 || func_00328190(c) != 0, 1)
#undef FIRST
#undef LAST
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x00304630, 0x1BC bytes, matching. Commands 0x50-0x59 (0x58 only in year kind 0 or when unlocked). */
void func_00304630(int *out, u32 i, int k, int a, int b)
{
#define FIRST 0x50
#define LAST 0x5A
    PLAYER_CHOICE(c != 0x58 || func_00327C00() == 0 || func_00328190(c) != 0, 1)
#undef FIRST
#undef LAST
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003047F0, 0x18C bytes, matching. Commands 0x5A-0x62. */
void func_003047F0(int *out, u32 i, int k, int a, int b)
{
#define FIRST 0x5A
#define LAST 99
    PLAYER_CHOICE(1, 1)
#undef FIRST
#undef LAST
}
#pragma pop

/* 0x00304980, 0x64 bytes, matching. 1 with `a`% chance, 2 with `b`%, else 3. */
int func_00304980(int a, int b)
{
    int r = func_0030CB00(100);

    if (r < a)
        return 1;
    if (r < a + b)
        return 2;
    return 3;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x003049F0, 0x88 bytes, matching. 0 with `a`% chance, 1 with `b`%, 2 with `c`%, else 3. */
int func_003049F0(int a, int b, int c)
{
    int r = func_0030CB00(100);

    if (r < a)
        return 0;
    if (r < a + b)
        return 1;
    if (r < a + b + c)
        return 2;
    return 3;
}
#pragma pop

/* 0x00304A80, 0x1BC bytes, matching. Officer `i`'s mood this turn (the row of command groups it tries):
 * 4 for a waiting computer force short of officers, otherwise drawn by its kind's row. */
int func_00304A80(u32 i)
{
    int m = 2, f = func_002F4080(i);

    if (func_002FB2A0(f) == 0) {
        int plan = func_002FA160(f);

        if (plan == 0 || plan == 3) {
            if (func_002FB430(f) / func_002FB3B0(f) < 3)
                m = 4;
            else
                m = func_00304980(0x32, 0x28);
        } else {
            switch (func_002FF130(i)) {
            case 1: case 4: m = func_00304980(0x3C, 0x19); break;
            case 0: case 5: m = func_00304980(0x55, 5); break;
            case 2: m = func_00304980(0x41, 10); break;
            case 3: m = func_00304980(0x46, 0xF); break;
            }
        }
    } else {
        switch (func_002FF130(i)) {
        case 1: case 4: m = func_003049F0(10, 0x1E, 0x28); break;
        case 0: case 5: m = func_003049F0(0x28, 0x1E, 0x14); break;
        case 2: m = func_003049F0(0x14, 10, 0x1E); break;
        case 3: m = func_003049F0(0x19, 0x19, 0x19); break;
        }
    }
    return m;
}

/* 0x00304C40, 0x3C bytes, matching. Whether force `f` is short of gold (its func_002FCE40 + 500 or less). */
int func_00304C40(int f)
{
    int x = func_002FCE40(f);
    return func_002F9190(f) <= x + 500;
}

/* 0x00304C80, 0x15C bytes, matching. Officer `i`'s command into slot `k` of `out`: the command groups of
 * its mood (mood 2 when short of gold) in order until one gives a command (below 100);
 * clamped to 99. */
/* Whether a command value is set (0-99; the original's inlined test, kept in a register). */
static inline int command_set(int v)
{
    int ok = !(v < 0);

    if (ok)
        ok = v < 100;
    return ok;
}

static inline int command_set2(int v)
{
    return v >= 0 && v < 100;
}

void func_00304C80(int *out, u32 i, int k, u32 *a, int b)
{
    int f = func_002F4080(i), m = 2, j;

    if (func_00304C40(f) == 0)
        m = func_00304A80(i);
    if (m < 5) {
        int *g = g_004148E0[m];

        for (j = 0; j < 12; j++, g++) {
            if (*g != -1) {
                g_004148B0[*g](out, i, k, (int)PS2_ADDR(a), b);
                if (command_set2(out[k + 1]))
                    break;
            }
        }
        if (!command_set(out[k + 1]))
            out[k + 1] = 99;
    }
}

extern u32 g_007A3430[];                 /* copy of the officer list for the command choice */
extern int g_0045D694, g_0045D698;       /* (small data) the player was targeted this turn */

int func_0030C250(int f);
void func_002FD180(int c, int a);
void func_002FCFC0(int i);
void func_002FD0E0(int i);
void func_002FD170(void);

/* 0x00304DE0, 0x254 bytes, matching. Officer `i`'s command record `out` for this turn (one command, two
 * when `two`; with two, the first one's target and the diplomacy targets are marked as used,
 * and "none" (99) becomes command 0). */
#pragma push
#pragma opt_unroll_loops on
#pragma opt_loop_invariants off
void func_00304DE0(int *out, u32 i, int two)
{
    int f, n, slots, j, c;
    u32 *l;

    func_002F7B10();
    out[1] = 100;
    out[3] = -1;
    out[5] = -1;
    out[2] = 100;
    out[4] = -1;
    out[6] = -1;
    func_002FD170();
    f = func_002F4080(i);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    l = func_002F7B10();
    for (j = 0; j < n; j++)
        g_007A3430[j] = l[j];
    slots = two != 0 ? 2 : 1;
    out[0] = i;
    for (j = 0; j < slots; j++) {
        func_00304C80(out, i, j, g_007A3430, n);
        if (two != 0) {
            if (j == 0)
                func_002FD180(out[1], out[3]);
            func_002FCFC0(out[j + 1]);
        }
        c = out[j + 1];
        if (c == 0x2B || c == 0x2C || c == 0x2F)
            func_002FD0E0(out[j + 3]);
    }
    if (two != 0 && out[1] == 99)
        out[1] = 0;
}
#pragma pop

/* 0x00305040, 0x164 bytes, matching. Computer officer `i` gives its command: the record is built, the
 * player-targeting flags set, and the command run. */
int func_00305040(u32 i)
{
    int rec[8], cmd[0x1A4], f = func_002F4080(i), player = func_002FB2A0(f), c, a, b, ok;

    func_00304DE0(rec, i, 0);
    if (player != 0)
        func_002FCFC0(rec[1]);
    c = rec[1];
    a = rec[3];
    b = rec[5];
    if (c >= 0x2B && c < 0x30 && func_002FB2A0(a) != 0)
        g_0045D698 = 1;
    if (c == 0x35 && func_0030C250(a) != 0)
        g_0045D694 = 1;
    if (c == 0x36 && func_0030C250(a) != 0)
        g_0045D694 = 1;
    if (c == 0x39) {
        ok = 0;
        if (a < 0)
            ;
        else if (a < 0x19F)
            ok = 1;
        if (ok && func_002FB2A0(func_002F4080(a)) != 0)
            g_0045D694 = 1;
    }
    func_00315510(cmd, f);
    cmd[1] = c;
    cmd[2] = a;
    cmd[3] = b;
    func_0031BD90(cmd, 0);
    return func_0030DFA0();
}

/* A province number. */
typedef enum { PROV_NONE = -1, PROV_0, PROV_COUNT = 0x19 } ProvNo;

/* 0x003051B0, 0x2C8 bytes, matching. Marks force `f`'s regions `r` (`n`) in `mark`: 0 at the front (a
 * neighbour it can attack, or from year 3 on the player's), 1 bordering another force, 2 next to
 * those, 3 deep inside (4 for regions not its own). */
void func_003051B0(int f, int *r, int n, int *mark)
{
    int nb[8];
    int j;
    int g;
    int k;
    ProvNo p;

    for (p = PROV_0; p < 0x19; p++)
        mark[p] = 4;
    for (k = 0; k < n; k++) {
        int at = r[k];
        int m = func_0030C4E0(at, nb);

        for (j = 0; j < m; j++) {
            g = func_0030AFF0(nb[j]);
            if (IS_FORCE(g) && (func_002FD6E0(f, g) != 0 || ((int)func_00327C40() >= 3 && func_002FB2A0(g) != 0))) {
                mark[at] = 0;
                break;
            }
        }
    }
    for (k = 0; k < n; k++) {
        int *q = &mark[r[k]];
        int m;

        if (*q != 4)
            continue;
        m = func_0030C4E0(r[k], nb);
        for (j = 0; j < m; j++) {
            g = func_0030AFF0(nb[j]);
            if (!IS_FORCE(g) || f != g) {
                *q = 1;
                break;
            }
        }
    }
    for (k = 0; k < n; k++) {
        int *q = &mark[r[k]];
        int m;

        if (*q != 4)
            continue;
        m = func_0030C4E0(r[k], nb);
        for (j = 0; j < m; j++) {
            if (mark[nb[j]] < 2) {
                *q = 2;
                break;
            }
        }
        if (j == m)
            *q = 3;
    }
}

/* 0x00305480, 0x1A4 bytes, matching. Moves officer `i` to region `r`; when `r` already has three officers
 * of role 2 or more, the one of them with the lowest func_002F33F0 (then the highest level)
 * goes to `i`'s old region. */
void func_00305480(u32 i, int r)
{
    int old, n, best, k;
    int top;
    u32 *o;

    func_002F4080(i);
    func_002F7B10();
    old = func_002F5CC0(i);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, r, 0, 1, 0);
    o = func_002F7B10();
    if (n < 3) {
        func_002F5BE0(i, r);
        return;
    }
    best = 0x19F;
    top = 0;
    for (k = 0; k < n; k++, o++) {
        int v = func_002F33F0(*o);

        if (!officer_ok(best) || v < top) {
            best = *o;
            top = v;
        } else if (v == top) {
            int a = func_002F41E0(best), b = func_002F41E0(*o);

            if (b < a || (b == a && func_0030CB50(0x32) != 0))
                best = *o;
        }
    }
    if (officer_ok(best)) {
        func_002F5BE0(i, r);
        func_002F5BE0(best, old);
    }
}

/* 0x00305630, 0x240 bytes, matching. A computer force whose leader sits at the front moves its leader
 * back to a neighbouring second-line region (one of its wanted traits first, then the most
 * troops, then the largest). */
void func_00305630(int f, int player, int *mark)
{
    int nb[8];
    int home;
    int best;
    int m;
    int top;
    int v;
    int j;
    int k;
    int a;
    int c;

    if (player != 0)
        return;
    home = func_002FB2D0(f);
    if (mark[home] >= 2)
        return;
    best = 0x19;
    top = 0;
    m = func_0030C4E0(home, nb);
    for (j = 0; j < m; j++) {
        if (mark[nb[j]] != 2)
            continue;
        v = 0;
        k = func_002F9EA0(f);
        if (func_002F9F10(k) != 0 && nb[j] == func_002FA060(f))
            v = 10;
        else if (func_002F9F20(k) != 0 && func_0030AC50(nb[j]) == func_002FA060(f))
            v = 10;
        if (!IS_FORCE(best) || top < v) {
            best = nb[j];
            top = v;
        } else if (v == top) {
            a = func_0030B090(best);
            c = func_0030B090(nb[j]);
            if (a < c) {
                best = nb[j];
            } else if (a == c) {
                a = func_0030ACE0(best);
                c = func_0030ACE0(nb[j]);
                if (a < c || (a == c && func_0030CB50(0x32) != 0))
                    best = nb[j];
            }
        }
    }
    if (IS_FORCE(best))
        func_00305480(func_002F8F20(f), best);
}

/* 0x00305870, 0x78 bytes, matching. The officers wanted in a region marked `mark` (0 front, 1 border,
 * 2 second line, 3 inside); `large` for a large force. */
static int func_00305870(int mark, int large)
{
    int r = 0;

    switch (mark) {
    case 0:
        r = large != 0 ? 6 : 4;
        break;
    case 1:
        r = 4;
        break;
    case 2:
        r = large != 0 ? 2 : 4;
        break;
    case 3:
        break;
    }
    return r;
}

/* 0x003058F0, 0x78 bytes, matching. The same scaled by `have` / `total` officers, at most 6. */
static int func_003058F0(int mark, int large, int total, int have)
{
    int n = have * (func_00305870(mark, large) * 100 / total) / 100;

    return n < 6 ? n : 6;
}

/* 0x00305970, 0x14C bytes, matching. Whether officer `i` is needed in its group `l` (`n`): fewer than
 * three of kind 2 or named ones (counting generic ones past three), or for a generic officer
 * fewer than three others or generic ones. */
int func_00305970(u32 i, u32 *l, int n)
{
    int k2 = 0;
    int oth = 0;
    int named = 0;
    int gen = 0;
    int k;

    for (k = 0; k < n; k++) {
        if (func_002F3E30(l[k]) == 2)
            k2++;
        else
            oth++;
        if (func_002F3F20(l[k]) != 0)
            named++;
        else
            gen++;
    }
    if (gen >= 3)
        named += gen - 3;
    named = named < k2 ? named : k2;
    if (named < 3)
        return 1;
    if (func_002F3F20(i) == 0) {
        gen = gen < oth ? gen : oth;
        if (gen < 3)
            return 1;
    }
    return 0;
}

/* 0x00305AC0, 0x94 bytes, matching. Whether one of officers `o` (`m`) is needed in group `l` (`n`). */
int func_00305AC0(u32 *o, int m, u32 *l, int n)
{
    int k;

    for (k = 0; k < m; k++) {
        if (!(func_00305970(o[k], l, n) != 0) == 0)
            return 1;
    }
    return 0;
}

int func_00309130(u32 i, int f, int r, int a);

static inline int is_officer(int i)
{
    int ok = i >= 0;

    if (ok)
        ok = i < 0x19F;
    return ok;
}
#define IS_OFFICER(i) is_officer(i)

static inline int is_officer2(int i)
{
    return i >= 0 && i < 0x19F;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00305B60, 0x370 bytes, matching. Sends officers of force `f` from region `from` to region `to` (marks
 * `mark`) until `to` has the officers it wants: those `from` can spare (all but its wanted ones
 * kept, sorted first when `from` is the home or at the front), not busy and needed in group
 * `out` (`cnt`, up to six moved officers recorded there), at random. */
void func_00305B60(int f, int large, int *mark, int total, int have, u32 *out, int cnt, int to,
                   int from)
{
    u32 l[8];
    u32 *o;
    u32 *p;
    int best;
    int need;
    int left;
    int keep;
    int n;
    int start;
    int k;
    int at;
    int home;

    func_002F7B10();
    l[0] = 0x19F;
    l[1] = 0x19F;
    l[2] = 0x19F;
    l[3] = 0x19F;
    l[4] = 0x19F;
    l[5] = 0x19F;
    need = func_003058F0(mark[to], large, total, have);
    if (cnt >= need)
        return;
    need -= cnt;
    keep = func_003058F0(mark[from], large, total, have);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, from, 0, 1, 0);
    o = func_002F7B10();
    if (keep >= n)
        return;
    for (k = 0; k < n; k++)
        l[k] = o[k];
    left = n - keep < need ? n - keep : need;
    home = func_002FB2D0(f);
    start = 0;
    if (home == from || mark[from] < 2) {
        func_002FCD70(l, n);
        start = keep;
    }
    p = &out[cnt];
    for (;;) {
        if (left == 0)
            break;
        best = 0x19F;
        at = 0;
        for (k = start; k < n; k++) {
            if (officer_ok2(l[k]) && func_002F3E70(l[k]) == 0 && func_00305970(l[k], out, cnt) != 0
                && (!officer_ok2(best) || func_0030CB50(0x32) != 0)) {
                best = l[k];
                at = k;
            }
        }
        if (!officer_ok2(best) || func_00309130(best, f, to, 0) == 0)
            break;
        if (cnt < 6) {
            cnt++;
            *p++ = best;
        }
        l[at] = 0x19F;
        left--;
    }
}
#pragma pop

/* 0x00305ED0, 0x270 bytes, matching. The index in `r` (`n`) of force `f`'s region that most lacks the
 * officers it wants (the home first, then the front, then the fewest officers); `n` for none. */
int func_00305ED0(int f, int large, int *r, int n, int *mark, int total, int have)
{
    int *p;
    int home;
    int v;
    int best;
    int g;
    int want;
    int k;
    int a;
    int b;
    int top;
    int idx;
    int low;
    int c;

    home = func_002FB2D0(f);
    best = 0x19;
    top = 0;
    low = 6;
    idx = n;
    for (k = 0; k < n; k++, r++) {
        g = *r;
        if (!IS_FORCE(g) || func_0030AFF0(g) != f)
            continue;
        p = &mark[g];
        want = func_003058F0(*p, large, total, have);
        c = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, g, 0, 1, 0);
        if (c >= want)
            continue;
        v = g == home ? 10 : 0;
        if (!IS_FORCE(best) || top < v) {
            best = g;
            low = c;
            top = v;
            idx = k;
        } else if (v == top) {
            a = mark[best] == 0 ? 10 : 0;
            b = *p == 0 ? 10 : 0;
            if (a < b) {
                best = g;
                low = c;
                idx = k;
            } else if (a == b) {
                if (c < low || (c == low && func_0030CB50(0x32) != 0)) {
                    best = g;
                    low = c;
                    idx = k;
                }
            }
        }
    }
    return IS_FORCE(best) ? idx : n;
}

/* 0x00306140, 0x3DC bytes, matching. Force `f`'s region with officers to spare, one of them needed in
 * group `l` (`m`): inside regions first, then (large forces) second-line ones, then the most
 * officers, then the most troops; 0x19 for none. */
#pragma push
#pragma opt_unroll_loops on
int func_00306140(int f, int large, int *r, int n, int *mark, int total, int have, u32 *l, int m)
{
    u32 o8[8];
    int best;
    int cnt;
    int k;
    int top;
    int j;

    func_002F7B10();
    o8[0] = 0x19F;
    o8[1] = 0x19F;
    o8[2] = 0x19F;
    o8[3] = 0x19F;
    o8[4] = 0x19F;
    o8[5] = 0x19F;
    best = 0x19;
    cnt = 0;
    top = 0;
    for (k = 0; k < n; r++, k++) {
        int g = *r, want, c;
        int *p;
        int v;
        u32 *o;

        if (!IS_FORCE(g) || func_0030AFF0(g) != f)
            continue;
        p = &mark[g];
        want = func_003058F0(*p, large, total, have);
        c = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, g, 0, 1, 0);
        func_002F7B10();
        if (want >= c)
            continue;
        o = func_002F7B10();
        for (j = 0; j < c; j++)
            o8[j] = o[j];
        if (func_00305AC0(o8, c, l, m) == 0)
            continue;
        v = *p == 3 ? 10 : 0;
        if (!IS_FORCE(best) || top < v) {
            best = g;
            cnt = c;
            top = v;
        } else if (v == top) {
            int a, b;

            a = (large != 0 && mark[best] == 2) ? 10 : 0;
            b = (large != 0 && *p == 2) ? 10 : 0;

            if (a < b) {
                best = g;
                cnt = c;
            } else if (a == b) {
                if (cnt < c) {
                    best = g;
                    cnt = c;
                } else if (c == cnt) {
                    int x = func_0030B090(best), y = func_0030B090(g);

                    if (x < y || (x == y && func_0030CB50(0x32) != 0))
                        best = g;
                }
            }
        }
    }
    return best;
}
#pragma pop

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

extern int g_007A3B10[];                 /* the computer turn's state block */

void func_002FD490(void);
int func_002FD580(int f);

/* The computer turn's state block: 0 step, 1 command, 2 force index, 3 commands, 4 forces,
 * 5 force list. */
#define CPU_TURN() ((int *)PS2_PTR(func_002FC2C0()[0x1AC]))

/* 0x00306520, 0x74 bytes, matching. The average soldiers of officers `l` (`n`). */
int func_00306520(u32 *l, int n)
{
    int k;
    int s;
    int r = 0;

    if (n != 0) {
        s = 0;
        for (k = 0; k < n; k++)
            s += func_002F3770(l[k]);
        r = s / n;
    }
    return r;
}

/* The first generic officer (func_002F3F20 = 0) of `o`, `n` for none. */
static inline int first_generic(u32 *o, int n)
{
    int r = n;
    int j;

    for (j = 0; j < n; j++) {
        if (func_002F3F20(o[j]) == 0) {
            r = j;
            break;
        }
    }
    return r;
}

#pragma push
#pragma opt_dead_assignments off
/* 0x003065A0, 0x3D0 bytes, matching. Balances the roles in force `f`'s regions: when one role group's
 * officers have more than twice the other's soldiers, a generic officer changes role (then
 * again for regions with a lopsided count of officers). */
void func_003065A0(int f)
{
    int reg[28];
    int nr;
    int k;
    int j;
    int a;
    int b;
    int x;
    int y;
    int idx;
    u32 *o;
    u32 *o2;

    o = func_002F7B10();
    o2 = o + 6;
    nr = func_002FB320(f, reg);
    for (k = 0; k < nr; k++) {
        a = func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, reg[k], 0, 1, 0);
        b = func_002F7D90(6, (int (*)(u32, int, int))func_002F8110, reg[k], 0, 0, 0);
        if (b < 2)
            continue;
        for (j = 0; j < a; j++) {
            if (func_002F3F20(o[j]) == 0)
                break;
        }
        if (j == a)
            continue;
        x = func_00306520(o, a);
        y = func_00306520(o2, b);
        if (y * 2 < x) {
            func_002FCD70(o, a);
            func_002FCD70(o2, b);
            idx = first_generic(o, a);
            if (idx < a) {
                func_002F3CF0(o[idx], 1);
                func_002F3CF0(o2[b - 1], 2);
            }
        } else if (x * 2 < y) {
            func_002FCD70(o, a);
            func_002FCD70(o2, b);
            if (a < 3) {
                func_002F3CF0(o2[0], 2);
            } else {
                idx = a;
                for (j = 0; j < a; j++) {
                    if (func_002F3F20(o[j]) == 0)
                        idx = j;
                }
                if (idx < a) {
                    func_002F3CF0(o[idx], 1);
                    func_002F3CF0(o2[0], 2);
                }
            }
        }
    }
    for (k = 0; k < nr; k++) {
        a = func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, reg[k], 0, 1, 0);
        b = func_002F7D90(6, (int (*)(u32, int, int))func_002F8110, reg[k], 0, 0, 0);
        if (a <= 1 && b < 2)
            continue;
        if (b * 2 < a) {
            func_002FCD70(o, a);
            idx = a;
            for (j = 0; j < a; j++) {
                if (func_002F3F20(*(o + a - j - 1)) == 0)
                    idx = a - j - 1;
            }
            if (idx < a)
                func_002F3CF0(o[idx], 1);
        } else if (a * 2 < b) {
            func_002FCD70(o2, b);
            func_002F3CF0(o2[b - 1], 2);
        }
    }
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x00306970, 0x2FC bytes, matching. A computer force's officer moves at the start of its turn: regions
 * marked, its leader moved back, then each region lacking officers gets them from the region
 * best able to spare them; then the roles are balanced. */
void func_00306970(int f)
{
    int reg[28];
    int large;
    int mark[28];
    u32 l[8];
    int nr;
    int have;
    int total;
    int idx;
    int k;
    int plan;
    int to;
    int c;
    int from;
    u32 *o;

    plan = func_002FA160(f);
    func_002F7B10();
    l[0] = 0x19F;
    l[1] = 0x19F;
    l[2] = 0x19F;
    l[3] = 0x19F;
    l[4] = 0x19F;
    l[5] = 0x19F;
    nr = func_002FB320(f, reg);
    if (nr < 2)
        return;
    large = plan != 0 && plan != 3;
    func_003051B0(f, reg, nr, mark);
    total = 0;
    for (k = 0; k < nr; k++)
        total += func_00305870(mark[reg[k]], large);
    if (total == 0)
        return;
    have = func_002FB430(f);
    func_00305630(f, large, mark);
    for (;;) {
        idx = func_00305ED0(f, large, reg, nr, mark, total, have);
        if (idx >= nr)
            break;
        to = reg[idx];
        reg[idx] = 0x19;
        c = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, to, 0, 1, 0);
        o = func_002F7B10();
        for (k = 0; k < c; k++)
            l[k] = o[k];
        from = func_00306140(f, large, reg, nr, mark, total, have, l, c);
        if (IS_FORCE(from))
            func_00305B60(f, large, mark, total, have, l, c, to, from);
    }
    func_003065A0(f);
}
#pragma pop

/* 0x00306C70, 0x6C bytes, matching. Whether all forces `l` (`n`) are of kind 2 or less. */
int func_00306C70(int *l, int n)
{
    int k;

    for (k = 0; k < n; k++) {
        if (func_002F9EA0(l[k]) > 2)
            return 0;
    }
    return 1;
}

/* 0x00306CE0, 0xF0 bytes, matching. With few forces left, late in the game or only small kinds left, the
 * largest forces become kind 3 with no trait wanted. */
void func_00306CE0(int *l, int n)
{
    int top, k;

    if (n > 4 && (u32)func_00327C70() <= 0x95 && func_00306C70(l, n) == 0)
        return;
    top = 0;
    for (k = 0; k < n; k++) {
        int s = func_002FB3B0(l[k]);

        if (top < s)
            top = s;
    }
    for (k = 0; k < n; k++, l++) {
        if (top == func_002FB3B0(*l)) {
            func_002F9E10(*l, 3);
            func_002F9F40(*l, 0xFF);
        }
    }
}

/* 0x00306DD0, 0x58 bytes, matching. Computer turn step 0: the forces listed. */
void func_00306DD0(void)
{
    int *p = CPU_TURN();

    p[4] = func_002FBAC0((int *)PS2_PTR(p[5]));
    p[2] = 0;
    p[3] = 0;
    p[1] = 0;
    func_00306CE0((int *)PS2_PTR(p[5]), p[4]);
    func_002FD490();
    p[0] = 1;
}

/* 0x00306E30, 0x14C bytes, matching. Step 1: the next force's traits and plan, and how many commands it
 * gives (doubled or halved again by the difficulty), with its own random seed. */
void func_00306E30(void)
{
    int *p = CPU_TURN();
    u32 seed = g_7000015C;
    int g = ((int *)PS2_PTR(p[5]))[p[2]];
    int ok = 0;

    if (g < 0)
        ;
    else if (g < func_0030AB90())
        ok = 1;
    if (!ok) {
        p[0] = 5;
        return;
    }
    if (func_002F8CB0(g) == 0) {
        p[0] = 5;
        return;
    }
    g_7000015C = (g + func_003276A0()) | 1;
    func_002FDF80(g);
    func_002FF0E0(g);
    p[3] = func_002FB9D0(g);
    switch (func_00327C40()) {
    case 3:
        p[3] = p[3] * 3 / 2;
        break;
    case 4:
        p[3] <<= 1;
        break;
    }
    func_002FCFB0();
    g_7000015C = seed | 1;
    p[0] = 2;
}

/* 0x00306F80, 0xBC bytes, matching. Step 2: the force's leader gives a command (step 3 once it is
 * done). */
int func_00306F80(void)
{
    int *p = CPU_TURN(), g = ((int *)PS2_PTR(p[5]))[p[2]];
    int ok = 0;
    int r;

    if (g < 0)
        ;
    else if (g < func_0030AB90())
        ok = 1;
    if (!ok)
        r = p[0] = 5;
    else if (func_002F8CB0(g) == 0)
        r = p[0] = 5;
    else if ((r = func_00305040(func_002F8F20(g))) == 0) {
        p[0] = 3;
        r = 5;
    }
    return r;
}

/* 0x00307040, 0x50 bytes, matching. Step 3: the next command, or step 4. */
void func_00307040(void)
{
    int *p = CPU_TURN();

    if (!(++p[1] < p[3]))
        p[0] = 4;
    else
        p[0] = 2;
}

/* 0x00307090, 0x88 bytes, matching. Step 4: the force's officers move, then the next force (or the
 * end). */
int func_00307090(void)
{
    int *p = CPU_TURN(), r;

    func_00306970(((int *)PS2_PTR(p[5]))[p[2]]);
    r = func_0030DFA0();
    if (r != 0)
        return r;
    if (++p[2] >= p[4])
        p[0] = 5;
    else
        p[0] = 1;
    return 5;
}

/* 0x00307120, 0xAC bytes, matching. Runs the computer turn; 0 once over. */
int func_00307120(void)
{
    int r = 5;

    switch (CPU_TURN()[0]) {
    case 0:
        func_00306DD0();
        break;
    case 1:
        func_00306E30();
        break;
    case 2:
        r = func_00306F80();
        break;
    case 3:
        func_00307040();
        break;
    case 4:
        r = func_00307090();
        break;
    case 5:
        r = 0;
        break;
    }
    return r;
}

/* 0x003071D0, 0x8 bytes, matching. */
void func_003071D0(void)
{
}

/* 0x003071E0, 0x44 bytes, matching. Resets the computer turn's state block `s`. */
void func_003071E0(u32 s)
{
    int *p = (int *)PS2_PTR(s);

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = -1;
    p[4] = 0;
    p[5] = 0;
    p[6] = (int)PS2_ADDR(func_002FC2B0());
}

/* 0x00307230, 0xC bytes, matching. The computer turn's state block. */
u32 func_00307230(void)
{
    return (u32)PS2_ADDR(g_007A3B10);
}

/* 0x00307240, 0xF0 bytes, matching. An ally of force `f` without a relation with it (the player's force
 * first, else one at random); 0x19 for none. */
int func_00307240(int f)
{
    int l[28], g, n;

    for (g = n = 0; g < func_0030AB90(); g++) {
        if (func_002F8CB0(g) != 0 && g != f && func_002FA6B0(g) == f && func_002FAFA0(g, f) == 0) {
            if (func_002FB2A0(g) != 0)
                return g;
            l[n] = g;
            n++;
        }
    }
    return n != 0 ? l[func_0030CB00(n)] : 0x19;
}

/* 0x00307330, 0xF4 bytes, matching. The chance force `f` accepts a proposal: 100 with such an ally or an
 * envoy, else by its plan (30-60, 0 for others) unless func_002FD580. */
int func_00307330(int f)
{
    int g = func_00307240(f), r;

    if (IS_FORCE(g))
        return 100;
    if (IS_OFFICER(func_002F9260(f)))
        return 100;
    if (func_002FD580(f) != 0)
        return 100;
    r = 0;
    switch (func_002FA160(f)) {
    case 1:
        r = 0x1E;
        break;
    case 2: case 5:
        r = 0x28;
        break;
    case 4: case 6:
        r = 0x32;
        break;
    case 7:
        r = 0x3C;
        break;
    case 0: case 3:
        break;
    }
    return r;
}

/* 0x00307430, 0x9C bytes, matching. Whether one of the twelve event slots involves a region of the
 * player's force. */
int func_00307430(void)
{
    int a;
    int r;
    int g;
    int k;

    for (k = 0; k < 12; k++) {
        if (func_00329160(k, &a, &r) != 0) {
            g = func_0030AFF0(r);
            if (IS_FORCE(g) && func_002FB2A0(g) != 0)
                return 1;
        }
    }
    return 0;
}

/* 0x003074D0, 0x78 bytes, matching. Whether one of the twelve event slots involves region `r`. */
int func_003074D0(int r)
{
    int a, b, k;

    for (k = 0; k < 12; k++) {
        if (func_00329160(k, &a, &b) != 0 && (a == r || b == r))
            return 1;
    }
    return 0;
}

/* 0x00307550, 0xBC bytes, matching. Whether region `r` is force `f`'s plan target (the region, its kind
 * or its force, by the plan kind). */
int func_00307550(int f, int r)
{
    int t = func_002FA390(f), plan = func_002FA160(f);

    if (func_002FA1D0(plan) != 0 && r == t)
        return 1;
    if (func_002FA1F0(plan) != 0 && t == func_0030AC50(r))
        return 1;
    if (func_002FA210(plan) != 0 && t == func_0030AFF0(r))
        return 1;
    return 0;
}

extern int g_004149D0[];                 /* by difficulty: the chance (in %) a raid is let through */

int func_0030B240(int r, int a);
int func_0030B3B0(int *out);
int func_0030C590(int r);
int func_0030C320(int r, int t);
void func_001204B0(char *out, const char *format, ...);   /* sprintf */

/* The computer attacks' state block: 0 step, 1 force index, 2 forces, 3 event slot, 4 and 5
 * the player's tied forces involved, 6 force list. */
#define CPU_ATTACK() ((int *)PS2_PTR(func_002FC2C0()[0x1AD]))

/* 0x00307610, 0x354 bytes, matching. The region force `f` would attack this turn among those near its
 * home not already in an event: an unowned one, its ally's or its envoy's first, then its plan
 * target, then the weakest; not the player's ally's regions, nor tied forces'. */
int func_00307610(int f)
{
    int reg[28], er, n, ally, env, ev, best, k;
    int top;

    ev = 0;
    if (func_00307430() != 0)
        ev = 1;
    func_0030B540(func_002FB2D0(f));
    n = func_0030B3B0(reg);
    func_0030B330();
    ally = func_00307240(f);
    env = func_002F9260(f);
    er = 0x19;
    if (officer_in_range(env))
        er = func_002F5CC0(env);
    top = 0;
    best = 0x19;
    for (k = 0; k < n; k++) {
        int r = reg[k], pa, g;
        int v;

        if (func_003074D0(r) != 0 || func_0030B240(r, 3) == 2)
            continue;
        pa = func_002FA6B0(func_00327D50());
        if (pa != 0x19 && !((func_0030C250(r) == 0 || pa == f) && pa != func_0030AFF0(r)))
            continue;
        v = 0;
        g = func_0030AFF0(r);
        if (IS_FORCE(g)) {
            if ((ev != 0 && func_002FB2A0(g) != 0 && g != ally) || func_002FAFA0(f, g) != 0)
                continue;
        } else {
            v = 10000;
        }
        if (IS_FORCE(ally) && g == ally)
            v += 50000;
        if (r == er)
            v += 20000;
        if (v == 0 && func_00307550(f, r) != 0)
            v += 9000;
        if (!IS_FORCE(best) || top < v) {
            best = r;
            top = v;
        } else if (v == top) {
            int a = func_0030C590(best), b = func_0030C590(r);


            if (b < a) {
                best = r;
            } else if (b == a) {
                a = func_0030B090(best);
                b = func_0030B090(r);
                if (b < a) {
                    best = r;
                } else if (b == a) {
                    a = func_0030C660(best);
                    b = func_0030C660(r);
                    if (b < a || (b == a && func_0030CB50(0x32) != 0))
                        best = r;
                }
            }
        }
    }
    return best;
}

/* 0x00307970, 0x160 bytes, matching. Force `f`'s region to attack region `t` from (bordering it, not in
 * an event): the highest func_0030C590, then func_0030C660. */
int func_00307970(int f, int t)
{
    int reg[28], n = func_002FB320(f, reg), best = 0x19, r, k, top = 0, v;

    for (k = 0; k < n; k++) {
        r = reg[k];

        if (func_0030C320(r, t) == 0 || func_003074D0(r) != 0 || func_0030B240(r, 3) == 2)
            continue;
        v = func_0030C590(r);
        if (!IS_FORCE(best) || top < v) {
            best = r;
            top = v;
        } else if (v == top) {
            int a = func_0030C660(best), b = func_0030C660(r);

            if (b > a || (b == a && func_0030CB50(0x32) != 0))
                best = r;
        }
    }
    return best;
}

/* 0x00307AD0, 0x17C bytes, matching. Whether force `f` may attack region `to` from region `from`:
 * always when `to` holds no force; never a tied force's; for its ally's or its envoy's region
 * only `from` must not be empty (func_0030C660); otherwise strong enough and two officers of
 * role 2 or more in `from`. */
int func_00307AD0(int f, int from, int to)
{
    int g = func_0030AFF0(to), env = func_002F9260(f), er = 0x19;

    if (IS_OFFICER(env))
        er = func_002F5CC0(env);
    if (IS_FORCE(g)) {
        if (func_002FAFA0(f, g) != 0)
            return 0;
        if (f == func_002FA6B0(g) || er == to) {
            if (func_0030C660(from) == 0)
                return 0;
        } else {
            if (func_0030C660(from) + 1 < func_0030C660(to))
                return 0;
            if (func_0030C590(from) < func_0030C590(to))
                return 0;
            if (func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, from, 0, 1, 0) < 2)
                return 0;
        }
    }
    return 1;
}

/* 0x00307C50, 0x1B0 bytes, matching. Whether force `f` starts an attack this turn (computer forces in the
 * early years only with an ally; a free event slot; by chance from func_00307330): the event is
 * set up in a slot. */
int func_00307C50(int f)
{
    int *q = CPU_ATTACK(), to, slot, from;

    if (func_002FB2A0(f) == 0 && (u32)func_00327C70() <= (u32)((int)func_00327C40() < 3 ? 4 : 2)
        && !IS_FORCE(func_00307240(f)))
        return 0;
    if ((slot = func_00329220()) >= 12)
        return 0;
    if (func_0030CB50(func_00307330(f)) == 0)
        return 0;
    to = func_00307610(f);
    if (!IS_FORCE(to))
        return 0;
    from = func_00307970(f, to);
    if (!IS_FORCE(from))
        return 0;
    if (func_00307AD0(f, from, to) == 0)
        return 0;
    func_00329090(slot, from, to);
    q[3] = slot;
    return 1;
}

/* 0x00307E00, 0x100 bytes, matching. Raids on the player's regions by forces other than its ally are
 * cancelled by chance (by difficulty). */
void func_00307E00(void)
{
    int reg[28], p = func_00327D50(), pct = g_004149D0[func_00327C40()], n, e, k;

    n = func_002FB320(p, reg);
    for (k = 0; k < n; k++) {
        e = func_00323BD0(reg[k]);

        if (IS_FORCE(e) && func_0030AFF0(e) != func_002FA6B0(p) && func_0030CB50(pct) == 0)
            func_00323840(e);
    }
}

/* 0x00307F00, 0x4C bytes, matching. Attack step 0: the forces listed. */
void func_00307F00(void)
{
    int *q = CPU_ATTACK();

    q[2] = func_002FBAC0((int *)PS2_PTR(q[6]));
    q[1] = 0;
    q[3] = -1;
    q[4] = 0;
    q[5] = 0;
    q[0] = 1;
}

/* 0x00307F50, 0x100 bytes, matching. Step 1: the next force tries an attack (with its own random seed). */
void func_00307F50(void)
{
    int *q = CPU_ATTACK();
    u32 seed = g_7000015C;
    int g = ((int *)PS2_PTR(q[6]))[q[1]];
    int ok;

    ok = 0;
    if (g < 0)
        ;
    else if (g < (int)func_0030AB90())
        ok = 1;
    if (!ok) {
        q[0] = 2;
        return;
    }
    if (func_002F8CB0(g) == 0) {
        q[0] = 2;
        return;
    }
    g_7000015C = (g + func_003276A0()) | 1;
    if (func_00307C50(g) != 0) {
        q[0] = 3;
    } else {
        q[3] = -1;
        q[4] = 0;
        q[5] = 0;
        q[0] = 8;
    }
    g_7000015C = seed | 1;
}

/* 0x00308050, 0x190 bytes, matching. Step 3: whether the attack involves forces tied to the player
 * (attacker: step 4, defender: step 6, none: step 8). */
void func_00308050(void)
{
    int *q = CPU_ATTACK(), a, b, ga, gb, p;

    if (q[3] == -1) {
        q[0] = 8;
        return;
    }
    func_00329160(q[3], &a, &b);
    ga = func_0030AFF0(a);
    gb = func_0030AFF0(b);
    p = func_00327D50();
    if (func_003238D0(b) == 0) {
        if (IS_FORCE(ga) && func_002FAFA0(p, ga) != 0 && func_00328DE0(ga) == 0 && IS_FORCE(gb))
            q[4] = 1;
        if (IS_FORCE(gb) && func_002FAFA0(p, gb) != 0 && func_00328FA0(gb) == 0)
            q[5] = 1;
    }
    if (q[4] != 0)
        q[0] = 4;
    else if (q[5] != 0)
        q[0] = 6;
    else
        q[0] = 8;
}

/* 0x003081E0, 0xE8 bytes, matching. Step 4: the attacker tied to the player asks for help (command 0x2F
 * message); once answered "no" (2), message 0x5F with its name. */
void func_003081E0(void)
{
    int *q = CPU_ATTACK(), a, b, ga;
    char text[1032];

    func_00329160(q[3], &a, &b);
    ga = func_0030AFF0(a);
    func_0030AFF0(b);
    if (func_0030E1F0() == 0) {
        func_00328D00(ga, 1);
        func_0032EA80(3);
        func_0030E140(0x2F, func_002F8F20(ga), ga, -1);
    } else if (func_0030E1F0() == 2) {
        func_0030E100();
        func_001204B0(text, (const char *)func_00390760(0x5F), func_002F8DB0(ga));
        func_00374EE0(PS2_ADDR(text));
        q[0] = 5;
    }
}

/* 0x003082D0, 0xE4 bytes, matching. Step 6: the defender tied to the player asks for help (message 0x60
 * once answered "no"). */
void func_003082D0(void)
{
    int *q = CPU_ATTACK(), a, b, gb;
    char text[1032];

    func_00329160(q[3], &a, &b);
    func_0030AFF0(a);
    gb = func_0030AFF0(b);
    if (func_0030E1F0() == 0) {
        func_00328EC0(gb, 1);
        func_0032EA80(4);
        func_0030E140(0x2F, func_002F8F20(gb), gb, -1);
    } else if (func_0030E1F0() == 2) {
        func_0030E100();
        func_001204B0(text, (const char *)func_00390760(0x60), func_002F8DB0(gb));
        func_00374EE0(PS2_ADDR(text));
        q[0] = 7;
    }
}

/* 0x003083C0, 0x5C bytes, matching. Step 5: once the message is closed, step 6 or 8. */
void func_003083C0(void)
{
    int *q = CPU_ATTACK();

    if (func_00375B90() == 1) {
        func_0030E4E0(0);
        if (q[5] != 0)
            q[0] = 6;
        else
            q[0] = 8;
    }
}

/* 0x00308420, 0x44 bytes, matching. Step 7: once the message is closed, step 8. */
void func_00308420(void)
{
    int *q = CPU_ATTACK();

    if (func_00375B90() == 1) {
        func_0030E4E0(0);
        q[0] = 8;
    }
}

/* 0x00308470, 0x30 bytes, matching. Step 2: raids filtered, then the end. */
void func_00308470(void)
{
    int *q = CPU_ATTACK();

    func_00307E00();
    q[0] = 9;
}

/* 0x003084A0, 0x60 bytes, matching. Step 8: the next force (step 1) or step 2. */
void func_003084A0(void)
{
    int *q = CPU_ATTACK();

    q[3] = -1;
    q[4] = 0;
    q[5] = 0;
    if (!(++q[1] < q[2]))
        q[0] = 2;
    else
        q[0] = 1;
}

/* 0x00308500, 0xEC bytes, matching. Runs the computer attacks; 0 once over. */
int func_00308500(void)
{
    int r = 5;

    switch (CPU_ATTACK()[0]) {
    case 0:
        func_00307F00();
        break;
    case 1: func_00307F50(); break;
    case 3: func_00308050(); break;
    case 4: func_003081E0(); break;
    case 5: func_003083C0(); break;
    case 6: func_003082D0(); break;
    case 7: func_00308420(); break;
    case 8: func_003084A0(); break;
    case 2: func_00308470(); break;
    case 9: r = 0; break;
    }
    return r;
}

/* 0x003085F0, 0x8 bytes, matching. */
void func_003085F0(void)
{
}

#pragma push
#pragma opt_propagation off
/* 0x00308600, 0xBC bytes, matching. Officer `i` stops being anyone's envoy (forces, the event slots, the
 * player's). */
void func_00308600(u32 i)
{
    int g, k;

    for (g = 0; g < func_0030AB90(); g++) {
        if (func_002F8CB0(g) != 0 && func_002F9260(g) == (int)i)
            func_002F91C0(g, 0x19F);
    }
    k = func_00327B10(i);
    if (k < 4)
        func_00327A80(0x19F, k);
    if (func_00327870() == (int)i)
        func_00327830(0x19F);
}
#pragma pop

/* Whether officers `i` and `j` are tied (func_002F77A0, func_002F78C0 or func_002F7900). */
#define TIED(i, j) (func_002F77A0(i, j) != 0 || func_002F78C0(i, j) != 0 || func_002F7900(i, j) != 0)

/* 0x003086C0, 0x1C8 bytes, matching. Officer `i` and force `f`: 0 when tied to one of its own force's
 * officers, 100 when tied to one of `f`'s, else -1 (to be drawn). */
int func_003086C0(u32 i, int f)
{
    int g;
    u32 x;
    int k;
    u32 *o = func_002F7B10();
    int n;

    if (!officer_ok(i))
        return 0;
    g = func_002F4080(i);
    n = 0;
    if (IS_FORCE(g))
        n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, g, 0, 1, 0);
    for (k = 0; k < n; k++, o++) {
        x = *o;
        if (i != x && TIED(x, i))
            return 0;
    }
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    o = func_002F7B10();
    for (k = 0; k < n; k++, o++) {
        x = *o;
        if (TIED(x, i))
            return 100;
    }
    return -1;
}

/* The player's fame grade for officer chances (0 none or computer, 1 for 1-9, 2 for 10-15). */
static inline int fame_grade(int f)
{
    int m = func_002FB2A0(f) == 0 ? 0 : func_00327E90(), k = 0;

    if (m < 1 || m > 9) {
        if (m > 9 && m < 0x10)
            k = 2;
    } else {
        k = 1;
    }
    return k;
}

/* 0x00308890, 0xEC bytes, matching. Whether free officer `i` joins force `f`: drawn from its liking and
 * `f`'s size (42-100%) unless tied. */
/* fame_grade as func_00308890 has it. */
static inline int fame_grade2(int f)
{
    int m = func_002FB2A0(f) != 0 ? func_00327E90() : 0, k = 0;

    if (m > 0 && m < 10)
        k = 1;
    else if (m >= 10 && m < 0x10)
        k = 2;
    return k;
}

int func_00308890(u32 i, int f)
{
    int v = func_003086C0(i, f);

    if (v == -1) {
        v = func_002F6FE0(i, fame_grade2(f)) + func_002FB3B0(f) * 2;
        v = v > 0x2A ? v : 0x2A;
        v = v > 100 ? 100 : v;
    }
    return func_0030CB50(v);
}

/* 0x00308980, 0x1B8 bytes, matching. The chance (18-100%) officer `i` joins force `f`: its liking, `f`'s
 * size, its values, less a quarter of its years in service and its loyalty grade. */
int func_00308980(u32 i, int f)
{
    int v = func_003086C0(i, f), x, s, a, b, y, e;

    if (v == -1) {
        x = func_002F6FE0(i, fame_grade2(f));
        s = func_002FB3B0(f);
        a = func_002F4450(i);
        b = func_002F45A0(i);
        y = (u32)(func_00327C70() - func_002F3380(i)) < 100 ? func_00327C70() - func_002F3380(i) : 100;
        e = 7 - func_002F4A70(i);
        v = e * 10 + (s + x * 8 / 10 + a * b - y / 4);
        v = v > 0x12 ? v : 0x12;
        v = v > 100 ? 100 : v;
    }
    return v;
}

/* 0x00308B40, 0x24 bytes, matching. Draws func_00308980. */
int func_00308B40(u32 i, int f)
{
    return func_0030CB50(func_00308980(i, f));
}

/* 0x00308B70, 0x80 bytes, matching. `v` cut by the player's fame: 0 from 10, a third from 5, half from
 * 1, kept below. */
int func_00308B70(int v)
{
    int m = func_00327E90();

    if (m >= 10)
        v = 0;
    else if (m >= 5)
        v = v / 3;
    else if (m > 0)
        v = v / 2;
    return v;
}

int func_0030C280(int r, int home);
void func_0030C920(int *l, int n);

/* 0x00308F80, 0x1A4 bytes, matching. The officer of list `l` (`n`, not busy; generic ones only unless
 * `any`) with the lowest func_002F33F0, then func_002F34E0, then soldiers, then the highest
 * number. */
u32 func_00308F80(u32 *l, int n, int any)
{
    int k;
    int a;
    int best;
    int x;
    int v1;
    int v2;
    int b;
    int c;
    int v3;
    a = 0xFFFF;
    b = 99999;
    best = 0x19F;

    func_002F7C40(l, n);
    for (k = 0; k < n; k++, l++) {
        x = *l;
        if (func_002F3E70(x) != 0)
            continue;
        if (any == 0 && func_002F3F20(x) != 0)
            continue;
        v1 = func_002F33F0(x);
        v2 = func_002F34E0(x);
        v3 = func_002F3770(x);
        if (v1 < a || !officer_in_range(best)) {
            a = v1;
            b = v2;
            c = v3;
            best = x;
        } else if (v1 == a) {
            if (v2 < b) {
                b = v2;
                c = v3;
                best = x;
            } else if (v2 == b) {
                if (v3 < c) {
                    c = v3;
                    best = x;
                }
                if (v3 == c) {
                    x = best < x ? x : best;
                    best = x;
                }
            }
        }
    }
    return best;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00309540, 0x1E8 bytes, matching. Splits regions `l` (`n`) into connected groups: `st[2 + r]` is
 * region `r`'s group (-1 for none), `st[1]` the number of groups and `st[0]` the one chosen. */
void func_00309540(int *st, int *l, int n)
{
    int cnt[28], best, x, y, grp;

    for (x = 0; x < 0x19; x++) {
        st[x + 2] = -1;
        cnt[x] = 0;
    }
    grp = 0;
    for (x = 0; x < n; x++) {
        if (st[l[x] + 2] != -1)
            continue;
        func_0030BBD0(l[x], 1);
        for (y = 0; y < n; y++) {
            if (st[l[y] + 2] == -1 && func_0030B2F0(l[y]) != 0) {
                st[l[y] + 2] = grp;
                cnt[grp]++;
            }
        }
        func_0030B330();
        grp++;
    }
    if (grp == 1) {
        best = 0;
    } else {
        best = -1;
        for (x = 0; x < grp; x++) {
            if (best == -1 || cnt[x] > 0 || (cnt[x] == 0 && func_0030CB00(2) != 0))
                best = x;
        }
    }
    st[0] = best;
    st[1] = grp;
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x00309730, 0x48 bytes, matching. The regions of group `grp` of `st` into `out`; their count. */
int func_00309730(int *st, int grp, int *out)
{
    int n, r;

    for (r = 0, n = 0; r < 0x19; r++) {
        if ((st + 2)[r] == grp) {
            *out = r;
            n++;
            out++;
        }
    }
    return n;
}
#pragma pop

/* 0x00309780, 0x48 bytes, matching. Whether force `f`'s regions are split. */
int func_00309780(int f)
{
    int l[28], st[28], n = func_002FB320(f, l);

    if (n == 0)
        return 0;
    func_00309540(st, l, n);
    return st[1] > 1;
}

/* 0x003097D0, 0x23C bytes, matching. Officer `i` leaves its region (when that region keeps
 * enough officers of its role): when the force's home is its own and connected to the region,
 * func_00309130 is tried on the region itself (the machine code passes `r`, not the home); else
 * one of the force's regions (sorted; the chosen group first for the player's force), else it
 * is set free (computer forces); 1 when done. */
int func_003097D0(u32 i)
{
    int l[28], st[28], f = func_002F4080(i), r = func_002F5CC0(i);
    int home;
    int k;
    int n;

    if (f == func_0030AFF0(r)) {
        if (func_002F3F20(i) != 0) {
            if (func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, r, 0, 1, 0) < 4)
                return 1;
        } else {
            if (func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, r, 0, 0, 0) < 4)
                return 1;
        }
        if (func_002FB2A0(f) != 0)
            return 0;
    }
    home = func_002FB2D0(f);
    if (is_force(home) && f == func_0030AFF0(home) && func_0030C280(r, home) != 0
        && func_00309130(i, f, r, 0) != 0)
        return 1;
    if ((n = func_002FB320(f, l)) == 0) {
        func_002F7410(i);
        return 1;
    }
    if (func_002FB2A0(f) != 0) {
        func_00309540(st, l, n);
        n = func_00309730(st, st[0], l);
    }
    func_0030C920(l, n);
    for (k = 0; k < n; k++) {
        if (!func_00309130(i, f, l[k], 0) == 0)
            return 1;
    }
    if (func_002FB2A0(f) == 0) {
        func_002F7410(i);
        return 1;
    }
    return 0;
}

/* 0x00309A10, 0xB0 bytes, matching. Officer `i` joins the player's force in region `r` (no region unless
 * func_002F76B0 gives 1 or 2); whether it got one. */
int func_00309A10(u32 i, int r)
{
    int k;

    if (func_002F3E70(i) != 0)
        func_002F3CF0(i, 2);
    k = func_002F76B0(i, r);
    if (k != 2 && k != 1)
        r = 0x19;
    func_002F7300(i, func_00327D50(), r, k);
    return IS_FORCE(r);
}

/* The list buffer (8 words in the original frame; larger on the PC in case of long lists). */
#ifdef SW2E_PC
#define PLACE_LIST_N 16
#else
#define PLACE_LIST_N 8
#endif

#pragma push
#pragma opt_unroll_loops on
/* 0x00309130, 0x410 bytes, matching. Places officer `i` of force `f` in its region `r` with a role (its
 * own, else 2 for named and 1 for generic ones) where there is room (three per role; a named
 * officer may push a generic one down, a busy computer officer may push one out); with `msg`
 * only the order is given. 1 when placed. */
int func_00309130(u32 i, int f, int r, int msg)
{
    u32 l[PLACE_LIST_N];
    u32 *o;
    int role, a, b, res = 0;
    int x, k, cnt;

    func_002F7B10();
    if (f != func_0030AFF0(r))
        return 0;
    role = func_002F3DC0(i);
    if (role == 0)
        role = func_002F3F20(i) != 0 ? 2 : 1;
    a = func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, r, 0, 0, 0);
    o = func_002F7B10();
    for (k = 0; k < a; k++)
        l[k] = o[k];
    b = func_002F7D90(0, (int (*)(u32, int, int))func_002F8110, r, 0, 0, 0);
    o = func_002F7B10();
    for (k = 0; k < b; k++)
        l[k + 3] = o[k];
    cnt = role >= 2 ? a : b;
    if (cnt < 3) {
        res = 1;
    } else if (role == 1) {
        if (a < 3) {
            res = 1;
            role = 2;
        }
    } else if (role >= 2 && b < 3) {
        if (func_002F3F20(i) == 0) {
            role = 1;
            res = role;
        } else {
            x = func_00308F80(l, a, 0);
            if (officer_in_range(x)) {
                func_002F3CF0(x, 1);
                res = 1;
            }
        }
    }
    if (res == 0 && func_002F3E70(i) != 0 && func_002FB2A0(f) == 0) {
        func_002F7410(func_00308F80(l, a, 1));
        res = 1;
    }
    if (res != 0) {
        if (msg != 0) {
            func_002F7300(i, f, r, role);
            return res;
        }
        func_002F5BE0(i, r);
        if (func_002F3E70(i) == 0 && func_002F3DC0(i) != role)
            func_002F3CF0(i, role);
    }
    return res;
}
#pragma pop

/* 0x00308BF0, 0x35C bytes, matching. The chance (0-95%) force `f` wins over officer `i` of another force:
 * 0 when `i` is tied to an officer of its own force; drawn from 80 / 60 when tied to one of
 * `f`'s; else from its liking (by `f`'s infamy grade), `f`'s size, its values (doubled for the
 * player with an envoy), less a quarter of func_002F33F0, over its loyalty grade + 1 (cut by
 * the player's fame when `i` serves the player). The original keeps walking the officer list
 * of the first loop in the second one (kept). */
int func_00308BF0(u32 i, int f)
{
    int g;
    int n;
    int mul;
    int b;
    int a;
    u32 j;
    int m;
    int v;
    int x;
    int y;
    int s;
    int e;
    int k;
    u32 *o = func_002F7B10();

    if (!officer_in_range(i))
        return 0;
    g = func_002F4080(i);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, g, 0, 1, 0);
    for (k = 0; k < n; k++, o++) {
        j = *o;
        if (i != j && TIED(j, i))
            return 0;
    }
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    v = 0;
    for (k = 0; k < n; k++, o++) {
        j = *o;
        if (!func_002F77A0(j, i) == 0) {
            v = 0x50;
            break;
        }
        if (func_002F78C0(j, i) != 0) {
            v = 0x3C;
            break;
        }
        if (func_002F7900(j, i) != 0) {
            v = 0x50;
            break;
        }
    }
    if (v != 0)
        return func_0030CB50(v);
    m = func_002FB2A0(f) != 0 ? func_00327E90() : 0;
    k = 0;
    if (m >= -10 && m <= -1)
        k = 1;
    else if (m >= -15 && m < -10)
        k = 2;
    x = func_002F6FE0(i, k);
    s = func_002FB3B0(f);
    a = func_002F4450(i);
    b = func_002F45A0(i);
    y = func_002F33F0(i);
    mul = 1;
    if (func_002FB2A0(f) != 0 && officer_in_range(func_00327870()))
        mul = 2;
    e = func_002F4A70(i) + 1;
    v = (x / 3 + s / 2 + mul * (a * b) - y / 4) / e;
    if (func_002FB2A0(g) != 0)
        v = func_00308B70(v);
    v = v > 0 ? v : 0;
    return v > 0x5F ? 0x5F : v;
}

/* 0x00308F50, 0x24 bytes, matching. Draws func_00308BF0. */
int func_00308F50(u32 i, int f)
{
    return func_0030CB50(func_00308BF0(i, f));
}

extern struct { int step, most; } g_004149F0[];   /* by level: officers per region, at most */

void func_0030AF20(int r, int f);

/* 0x00309AC0, 0x84 bytes, matching. Officer `i` joins the player's force in region `r` (shown with the
 * join message). */
int func_00309AC0(u32 i, int r)
{
    u32 v = i;
    int p = func_00327D50();

    func_003986E0(r, -1, &v, 1);
    func_002F7300(v, p, r, func_002F3DC0(v));
    func_0030E390(1, -1, -1, -1, 0, 0);
    return 0;
}

/* 0x00309B50, 0xD4 bytes, matching. Officer `i` joins the player's force: placed in a region connected to
 * `r` (nearest first), else in `r` with the message. */
int func_00309B50(u32 i, int r)
{
    int l[28];
    int p = func_00327D50();
    int k;
    int n;

    func_0030BBD0(r, 1);
    n = func_0030B3B0(l);
    func_0030B330();
    func_0030C920(l, n);
    for (k = 0; k < n; k++) {
        if (func_00309130(i, p, l[k], 1) != 0)
            break;
    }
    if (k < n)
        return 0;
    return func_00309AC0(i, r);
}

/* 0x00309C30, 0x358 bytes, matching. Officer `i` joins force `f`, in region `r` if possible: given a role
 * (2 named, 1 generic) and a region (its home when it had none); the player's full force sends it
 * to a region of its own with the message; else region `r`, its own region, the force's home, any
 * of its regions, or it is set free. */
int func_00309C30(u32 v, int f, int r)
{
    int l[28];
    int role;
    int cur;
    int k;
    int n;
    int home;

    role = func_002F3F20(v) != 0 ? 2 : 1;
    func_002F3CF0(v, role);
    cur = func_002F5CC0(v);
    if (!IS_FORCE(cur)) {
        int h = func_002F3070(v);

        if (IS_FORCE(h))
            func_002F5BE0(v, h);
    }
    if (func_002FB2A0(f) != 0 && (int)func_00327E50() <= (int)func_002FB430(f)) {
        if (!IS_FORCE(r) || f != func_0030AFF0(r)) {
            r = func_002F5CC0(v);
            if (!IS_FORCE(r) || f != func_0030AFF0(r))
                r = func_002FB2D0(f);
        }
        func_003986E0(r, -1, &v, 1);
        func_002F7300(v, f, r, role);
        func_0030E390(1, -1, -1, -1, 0, 0);
        return 0;
    }
    if (IS_FORCE(r) && func_00309130(v, f, r, 1) != 0)
        return 0;
    r = func_002F5CC0(v);
    if (IS_FORCE(r)) {
        if (func_00309130(v, f, r, 1) != 0)
            return 0;
        if (func_002FB2A0(f) != 0 && func_0030AFF0(r) == f)
            return func_00309B50(v, r);
    }
    home = func_002FB2D0(f);
    if (func_00309130(v, f, home, 1) != 0)
        return 0;
    if (func_002FB2A0(f) != 0)
        return func_00309B50(v, home);
    n = func_002FB320(f, l);
    func_0030C920(l, n);
    for (k = 0; k < n; k++) {
        r = l[k];
        if (func_00309130(v, f, r, 1) != 0)
            break;
    }
    if (k == n)
        func_002F7410(v);
    return 0;
}

/* 0x00309F90, 0x20 bytes, matching. Sets officer `i` free. */
int func_00309F90(u32 i)
{
    func_002F7410(i);
    return 0;
}

/* 0x00309FB0, 0x78 bytes, matching. How many officers the player's force may have (by level and size). */
int func_00309FB0(void)
{
    int p = func_00327D50(), lv = func_00327A10();
    int n = g_004149F0[lv].step * (func_002FB3B0(p) - 1) + 6;

    return n < g_004149F0[lv].most ? n : g_004149F0[lv].most;
}

/* 0x0030A030, 0x28C bytes, matching. Force `f` is destroyed: its officers set free, its regions given to
 * force `to` (when it still exists) or to a random neighbouring force (any force when none), its
 * leader cleared. */
int func_0030A030(int f, int to)
{
    int reg[28], nb[28], cand[28], n, k, j, m, c;
    volatile int done[4];                /* (only done[3] is used: a stack word never set elsewhere) */
    u32 *o;

    done[3] = 0;
    o = func_002F7B10();

    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, f, 0, 1, 0);
    for (k = 0; k < n; k++, o++)
        func_002F7410(*o);
    func_002FAFC0(f);
    func_002FB7C0(f);
    n = func_002FB320(f, reg);
    for (k = 0; k < n; k++) {
        if (IS_FORCE(to) && func_002F8CB0(to) != 0) {
            func_0030AF20(reg[k], to);
        } else {
            m = func_0030C4E0(reg[k], nb);
            c = 0;
            for (j = 0; j < m; j++) {
                int g = func_0030AFF0(nb[j]);

                if (IS_FORCE(g) && func_002F8CB0(g) != 0 && g != f)
                    cand[c++] = g;
            }
            if (c == 0) {
                for (j = 0; j < 0x19; j++) {
                    if (func_002F8CB0(j) != 0 && j != f)
                        cand[c++] = j;
                }
            }
            to = cand[func_0030CB00(c)];
            func_0030AF20(reg[k], to);
        }
        func_00323840(reg[k]);
    }
    func_002F8D20(f);
    if (done[3] == 0 && func_002FB2A0(f) == 0)
        func_002F8E80(f, 0x19F);
    func_003A7D90();
    return 0;
}

/* The order value of officer `i` for func_0030A2C0: leaders, then named ones, then level. */
static inline int officer_rank(int i)
{
    int r, q;
    r = func_002F3DC0(i) == 3 ? 100000 : 0;
    q = i < 0x2B ? 10000 : 0;
    r += q;

    r += func_002F41E0(i) * 10;
    return r;
}

/* 0x0030A2C0, 0x1A8 bytes, matching. Sorts officers `l` (`n`) by rank, highest first (ties at random). */
void func_0030A2C0(u32 *l, int n)
{
    int b;
    int x;
    int y;
    int a;
    int va;
    int vb;

    for (x = 0; x < n; x++) {
        a = l[x];
        va = officer_rank(a);

        for (y = x + 1; y < n; y++) {
            b = l[y];
            vb = officer_rank(b);

            if (va < vb || (va == vb && func_0030CB50(0x32) != 0)) {
                l[x] = b;
                l[y] = a;
                va = vb;
                a = b;
            }
        }
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0030A470, 0x3D8 bytes, matching. Force `a` takes force `b`: `b`'s regions go to `a`; a computer `a`
 * keeps `b`'s officers; the player keeps its best six (asked through the join list) when there
 * is room, the others set free; otherwise `b` is destroyed in `a`'s favour. */
int func_0030A470(int a, int b)
{
    int reg[28];
    u32 l[8];
    u32 *first;
    int home;
    int r;
    int n;
    int m;
    int bad;
    int w;
    u32 *q3;
    int k3;
    int g;
    int k;
    u32 *p;
    u32 *pb;
    u32 *pd;
    u32 x;

    r = 0;
    first = func_002F7B10();
    if (a != 0)
        r = 0;
    home = func_002FB2D0(b);
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F8160, b, 0, 1, 0);
    m = func_002FB320(b, reg);
    for (k = 0; k < m; k++) {
        g = reg[k];
        func_0030AF20(g, a);
        func_00323840(g);
    }
    if (func_002FB2A0(a) != 0) {
        func_00320F10();
        if (r == 0) {
            func_0030A2C0(first, n);
            if (n > 6) {
                pd = func_002F7B10();
                x = 6;
                if ((int)x < n) {
                    pd += 6;
                    do {
                        r = func_00309F90(*pd);
                        if (r != 0)
                            break;
                        pd++;
                    } while ((int)++x < n);
                }
            }
            if (r == 0) {
                bad = 0;
                if (n > 6)
                    n = 6;
                q3 = func_002F7B10();
                for (k3 = 0; k3 < n; k3++) {
                    l[k3] = -1;
                    l[k3] = *q3++;
                }
                k = 0;
                if (0 < n) {
                    pb = l;
                    do {
                        x = *pb;
                        if (func_00309A10(x, func_002F5CC0(x)) == 0)
                            bad = 1;
                        pb++;
                    } while (++k < n);
                }
                func_003A7D90();
                if (bad || (int)func_00327E50() < func_002FB430(a)) {
                    for (k = 0; k < n; k++)
                        func_002F5BE0(l[k], 0x19);
                    func_003986E0(home, -1, l, n);
                    func_0030E390(2, b, a, -1, 0, 0);
                    return 0;
                }
            }
        }
    } else {
        p = func_002F7B10();
        for (k = 0; k < n; k++, p++) {
            x = *p;
            w = func_002F3DC0(x) >= 2 ? 2 : 1;
            func_002F7300(x, a, func_002F5CC0(x), w);
        }
        func_003A7D90();
    }
    if (r == 0)
        return func_0030A030(b, a);
    return r;
}
#pragma pop

/* A region record (0x14 bytes, the table returned by func_0030CCD0; record 0x19 = none). */
typedef struct {
    u8 kind;                 /* +0x00 region kind (traits) */
    u8 unknown_1;
    u8 extra[2];             /* +0x02 */
    u8 next[6];              /* +0x04 neighbouring regions (0x19 = none) */
    u8 most;                 /* +0x0A troops wanted at most */
    u8 cap;                  /* +0x0B troop capacity */
    u32 flags;               /* +0x0C 2-bit fields 0-4, bit 15 = mark */
    short owner;             /* +0x10 force */
    u8 wanted;               /* +0x12 */
    u8 troops;               /* +0x13 */
} Region;

extern int g_00414A20[];                 /* by weapon kind: its group */
extern int g_004467C0[];                 /* by scenario: number of regions */
extern char *(*g_00414AA0[])(int a);     /* region names, by scenario */
extern int g_00414AD0[][4];              /* per region kind: the traits that go with it */
extern char g_004467F0[];                /* number format */
extern char g_007A3B30[10][10];          /* ten number strings, used in turn */
extern int g_0045D6AC;                   /* (small data) the next one */
extern int g_007B4E4C[];
extern int g_007B4E50[];
extern int g_007B4E48[];

void func_0030B030(int r, int v);
void func_0011ED38(void *to, int value, int size);
void func_0017DF10(void);
int func_0017DDA0(void);

#define REGIONS ((Region *)func_0030CCD0())   /* the region table */
#define REGION(r) (&REGIONS[r])

/* 0x0030A850, 0x1C bytes, matching. */
void func_0030A850(int f)
{
    func_002F9A00(f, 7);
}

/* 0x0030A870, 0x258 bytes, matching. A new force led by officer `i` rises in region `r` (kind 1: with a
 * policy from func_002FB910; kinds 1-2 halve the region's troops), with officers `l` (`n`);
 * shown when `show`. */
void func_0030A870(int kind, u32 i, int r, u32 *l, int n, int show)
{
    int g, k;

    func_0030AFF0(r);
    g = func_002FB8B0();
    func_002F8E80(g, i);
    func_0030AF20(r, g);
    func_002F7300(i, g, r, 3);
    func_002F94C0(g, 100);
    func_002F8F90(g, 1000);
    if (kind == 1)
        func_002F9900(g, func_002FB910());
    func_0030A850(g);
    func_002FAFC0(g);
    func_002F9E10(g, 3);
    func_002F9F40(g, 0xFF);
    func_002FA0D0(g, 0);
    func_002FA220(g, func_002FB2D0(g));
    func_002FA400(g, 1);
    func_002FA500(g, 0x19);
    func_002FA610(g, 0x19);
    func_002FA720(g, 0);
    func_002FA800(g, 0);
    func_002F91C0(g, 0x19F);
    func_002FA8E0(g, 1);
    for (k = 0; k < 3; k++)
        func_002F92D0(g, k, 0);
    if (l != 0) {
        for (k = 0; k < n; k++, l++) {
            if (is_officer2(*l))
                func_002F7300(*l, g, r, func_002F3DC0(*l));
        }
    }
    func_00323840(r);
    if (kind != 0)
        func_0030B030(r, func_0030ACE0(r) / 2);
    if (show != 0) {
        if (kind == 2)
            func_003A7DA0(r, 0);
        else
            func_003A7D90();
    }
}

/* 0x0030AAD0, 0x44 bytes, matching. The group of weapon kind `k` (3 for 0x1E and above). */
int func_0030AAD0(int k)
{
    if (k == 0x1E)
        return 3;
    if (k < 0x1E)
        return g_00414A20[k];
    return 3;
}

/* 0x0030AB20, 0x24 bytes, matching. The group of weapon `w`. */
int func_0030AB20(u8 w)
{
    return func_0030AAD0(func_002F57A0(w));
}

/* 0x0030AB50, 0x38 bytes, matching. 4 for kinds 9, 0x13 and 0x25, else 3. */
int func_0030AB50(int k)
{
    if (k == 9 || k == 0x13 || k == 0x25)
        return 4;
    return 3;
}

/* 0x0030AB90, 0x30 bytes, matching. The number of regions of the scenario. */
int func_0030AB90(void)
{
    return g_004467C0[func_00327C00()];
}

/* 0x0030ABC0, 0x24 bytes, matching. Region 0x19 (none) belongs to no force. */
void func_0030ABC0(void)
{
    Region *g = REGIONS;

    g[0x19].owner = 0x19;
}

char *func_0030AC20(int a, int k);

/* 0x0030ABF0, 0x30 bytes, matching. Region `a`'s name. */
char *func_0030ABF0(int a)
{
    return func_0030AC20(a, func_00327C00());
}

/* 0x0030AC20, 0x30 bytes, matching. Region `a`'s name in scenario `k`. */
char *func_0030AC20(int a, int k)
{
    return g_00414AA0[k](a);
}

/* 0x0030AC50, 0x38 bytes, matching. Region `r`'s kind. */
int func_0030AC50(int r)
{
    return REGION(r)->kind;
}

/* 0x0030AC90, 0x4C bytes, matching. */
int func_0030AC90(int r, int k)
{
    return *(k + 2 + (u8 *)REGION(r));
}

/* 0x0030ACE0, 0x38 bytes, matching. Region `r`'s troop capacity. */
int func_0030ACE0(int r)
{
    return REGION(r)->cap;
}

/* 0x0030AD20, 0x58 bytes, matching. Region `r`'s neighbour `k` (0x19 past six). */
int func_0030AD20(int r, int k)
{
    Region *q = &REGIONS[r];

    return k >= 6 ? 0x19 : q->next[k];
}

/* 0x0030AD80, 0x38 bytes, matching. */
int func_0030AD80(int r)
{
    return REGION(r)->wanted;
}

/* 0x0030ADC0, 0x80 bytes, matching. Sets region `r`'s +0x12 value (0 to its most). */
void func_0030ADC0(int r, int v)
{
    int m = func_0030AE80(r) < v ? func_0030AE80(r) : v;
    Region *g;

    m = m > 0 ? m : 0;
    g = REGION(r);
    g->wanted = m;
}

/* 0x0030AE80, 0x38 bytes, matching. */
int func_0030AE80(int r)
{
    return REGION(r)->most;
}

/* 0x0030AEC0, 0x60 bytes, matching. Sets the owner of region record `g` (a force or 0x19). */
void func_0030AEC0(Region *g, int f)
{
    if (((f >= 0 && f < func_0030AB90()) || f == 0x19) != 0)
        g->owner = f;
}

/* 0x0030AF20, 0x48 bytes, matching. Region `r` goes to force `f`. */
void func_0030AF20(int r, int f)
{
    func_0030AEC0(REGION(r), f);
}

/* 0x0030AF70, 0x7C bytes, matching. The owner of region record `g` (0x19 for none). */
int func_0030AF70(Region *g)
{
    int r = g - REGIONS;

    return r >= 0 && r < func_0030AB90() ? (u16)g->owner : 0x19;
}

/* 0x0030AFF0, 0x38 bytes, matching. Region `r`'s force. */
int func_0030AFF0(int r)
{
    return func_0030AF70(REGION(r));
}

/* 0x0030B030, 0x60 bytes, matching. Sets region `r`'s troops (0-5). */
void func_0030B030(int r, int v)
{
    if (v < 0 || v > 5)
        return;
    {
        Region *g = REGION(r);

        g->troops = v;
    }
}

/* 0x0030B090, 0x38 bytes, matching. Region `r`'s troops. */
int func_0030B090(int r)
{
    return REGION(r)->troops;
}

/* 0x0030B0D0, 0x78 bytes, matching. Adds `d` troops (up to the capacity). */
void func_0030B0D0(int r, int d)
{
    int c = func_0030ACE0(r);

    func_0030B030(r, d + func_0030B090(r) < c ? d + func_0030B090(r) : func_0030ACE0(r));
}

/* 0x0030B150, 0x5C bytes, matching. Takes `d` troops away (down to 0). */
void func_0030B150(int r, int d)
{
    func_0030B030(r, (d < func_0030B090(r) ? func_0030B090(r) : d) - d);
}

/* 0x0030B1B0, 0x90 bytes, matching. Sets 2-bit field `k` (0-4) of region `r`'s flags. */
void func_0030B1B0(int r, int k, int v)
{
    if (k < 0 || k >= 5)
        return;
    {
        Region *g = REGION(r);
        u32 s = k << 1, f = g->flags & ~(3 << s);

        g->flags = f;
        g->flags = f | v << s;
    }
}

/* 0x0030B240, 0x6C bytes, matching. 2-bit field `k` of region `r`'s flags (0 out of range). */
int func_0030B240(int r, int k)
{
    if (k < 0 || k >= 5)
        return 0;
    return REGION(r)->flags >> (k << 1) & 3;
}

/* 0x0030B2B0, 0x40 bytes, matching. Marks region `r`. */
void func_0030B2B0(int r)
{
    REGION(r)->flags |= 0x8000;
}

/* 0x0030B2F0, 0x3C bytes, matching. Whether region `r` is marked. */
int func_0030B2F0(int r)
{
    return REGION(r)->flags & 0x8000;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0030B330, 0x78 bytes, matching. Clears every region's mark. */
void func_0030B330(void)
{
    Region *g = REGIONS;
    int k;

    for (k = 0; k < 0x19; k++, g++)
        g->flags &= 0xFFFF7FFF;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0030B3B0, 0x84 bytes, matching. The marked regions into `out`; their count. */
int func_0030B3B0(int *out)
{
    int r, n = 0;

    for (r = 0; r < func_0030AB90(); r++) {
        if (func_0030B2F0(r) != 0) {
            *out = r;
            n++;
            out++;
        }
    }
    return n;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0030B440, 0xF4 bytes, matching. Marks the regions of region `r`'s force and their neighbours. */
void func_0030B440(int r)
{
    int g, k, x, n;

    func_0030B330();
    g = func_0030AFF0(r);
    for (x = 0; x < func_0030AB90(); x++) {
        x = func_0030C1C0(x, g);
        if (x >= func_0030AB90())
            return;
        func_0030B2B0(x);
        k = 0;
        do {
            n = func_0030AD20(x, k);
            if (IS_FORCE(n))
                func_0030B2B0(n);
        } while (++k < 6);
    }
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0030B540, 0xFC bytes, matching. Marks the regions bordering region `r`'s force. */
void func_0030B540(int r)
{
    int g, k, x, n;

    func_0030B330();
    g = func_0030AFF0(r);
    for (x = 0; x < func_0030AB90(); x++) {
        x = func_0030C1C0(x, g);
        if (x >= func_0030AB90())
            return;
        k = 0;
        do {
            n = func_0030AD20(x, k);
            if (IS_FORCE(n) && g != func_0030AFF0(n))
                func_0030B2B0(n);
        } while (++k < 6);
    }
}
#pragma pop

/* Whether region `x` is already in `q` (`n`). */
static inline int in_list(int x, int *q, int n)
{
    int k, found = 0;

    for (k = 0; k < n; k++) {
        if (x == q[k])
            found = 1;
    }
    return found;
}

#pragma push
#pragma opt_propagation off
/* 0x0030B640, 0x2B0 bytes, matching. Spreads from region `r` over its force's regions and those of forces
 * at war with it (the original tests the same condition twice); a neighbour of another force
 * not marked yet (0x0030B2F0) is marked (0x0030B2B0). Then marks the regions bordering the
 * force. */
void func_0030B640(int r)
{
    int q[28];
    int head;
    int k;
    int cnt;
    int cur;
    int n;
    int g;
    int o;
    int j;
    int x;
    int *p;
    int found;
    int *e;
    int *t;
    int *w;

    func_0030B330();
    g = func_0030AFF0(r);
    q[0] = r;
    head = 0;
    cnt = 1;
    p = q;
    w = &q[1];
    do {
        cur = *p++;
        head++;
        k = 0;
        t = w;
        do {
            n = func_0030AD20(cur, k);
            if (!is_force2(n))
                continue;
            o = func_0030AFF0(n);
            if (!is_force2(o) || n == r)
                continue;
            if (o != g && func_002F9C90(g, o) != 3) {
                if (func_0030B2F0(n) == 0 && o != g)
                    func_0030B2B0(n);
            } else if (o == g || func_002F9C90(g, o) == 3) {
                found = 0;
                j = 0;
                if (cnt > 0) {
                    e = q;
                    do {
                        if (n == *e)
                            found = 1;
                        e++;
                    } while (++j < cnt);
                }
                if (!found) {
                    *t = n;
                    w++;
                    t++;
                    cnt++;
                }
            }
        } while (++k < 6);
    } while (head != cnt);
    g = func_0030AFF0(r);
    for (cur = 0; cur < func_0030AB90(); cur++) {
        cur = func_0030C1C0(cur, g);
        if (cur >= func_0030AB90())
            return;
        x = 0;
        do {
            o = func_0030AD20(cur, x);
            if (is_force2(o) && g != func_0030AFF0(o))
                func_0030B2B0(o);
        } while (++x < 6);
    }
}
#pragma pop

static inline int in_list2(int x, int *q, int n)
{
    int *p;
    int found = 0;
    int k = 0;

    if (0 < n) {
        p = q;
        do {
            if (x == *p)
                found = 1;
            p++;
            k++;
        } while (k < n);
    }
    return found;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0030B8F0, 0x2DC bytes, matching. Force `f`'s regions reachable from region `r` through regions of `f`
 * or of forces at war with it (not those with flag field 3 = 2), into `out`; their count. */
int func_0030B8F0(int r, int f, int *out)
{
    int cnt;
    int k;
    int q[28];
    int x;
    int ok;
    int head;
    int cur;
    int o;
    int found;
    int n;

    n = 0;
    found = 0;
    for (k = 0; k < 0x19; k++)
        q[k] = 0x19;
    q[0] = r;
    cnt = 1;
    head = 0;
    do {
        cur = q[head++];
        ok = 0;
        if (cur >= 0 && cur < func_0030AB90())
            ok = 1;
        if (!ok)
            break;
        for (k = 0; k < 6; k++) {
            x = func_0030AD20(cur, k);
            if (!is_force2(x))
                continue;
            o = func_0030AFF0(x);
            if (!is_force2(o) || x == r || func_0030B240(x, 3) == 2)
                continue;
            if (o != f && func_002F9C90(f, o) != 3)
                continue;
            if (o != f && func_002F9C90(f, o) != 3)          /* (tested twice in the original) */
                continue;
            if (o != f && !in_list(x, q, cnt))
                q[cnt++] = x;
            if (o == f) {
                if (!in_list2(x, out, n))
                    out[n++] = x;
                found = 1;
            }
        }
    } while (head != cnt || !found);
    return n;
}
#pragma pop

/* 0x0030BBD0, 0x1D8 bytes, matching. Marks the regions of region `r`'s force connected to `r` (through
 * its own regions and those of forces at war with it); `r` itself when `self`. */
void func_0030BBD0(int r, int self)
{
    int q[28];
    int k;
    int cnt;
    int n;
    int cur;
    int g;
    int o;
    int head;

    func_0030B330();
    g = func_0030AFF0(r);
    q[0] = r;
    head = 0;
    if (self != 0)
        func_0030B2B0(r);
    cnt = 1;
    do {
        cur = q[head++];

        for (k = 0; k < 6; k++) {
            n = func_0030AD20(cur, k);

            if (!IS_FORCE(n))
                continue;
            o = func_0030AFF0(n);
            if (!IS_FORCE(o) || !(o == g || func_002F9C90(g, o) == 3) || n == r || func_0030B2F0(n) != 0)
                continue;
            if (o == g)
                func_0030B2B0(n);
            if (!in_list(n, q, cnt))
                q[cnt++] = n;
        }
    } while (head != cnt);
}

#pragma push
#pragma opt_propagation off
/* 0x0030BDB0, 0x124 bytes, matching. Marks the regions of the forces bordering region `r`'s force without a
 * tie to it; whether any. */
int func_0030BDB0(int r)
{
    int l[28], n, x, g, k, o, any = 0;

    func_0030B330();
    g = func_0030AFF0(r);
    n = func_002FB5A0(g, l);
    for (x = 0; x < func_0030AB90(); x++) {
        o = func_0030AFF0(x);

        if (!is_force(o))
            continue;
        k = 0;
        if (n > 0) {
            int *p = l;

            do {
                if (o == *p)
                    break;
                p++;
            } while (++k < n);
        }
        if (k < n && func_002FAFA0(g, o) == 0) {
            func_0030B2B0(x);
            any = 1;
        }
    }
    return any;
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x0030BEE0, 0x140 bytes, matching. Marks the other forces' regions with officers that are not a home;
 * whether any. */
int func_0030BEE0(int r)
{
    int home[25], g, f, x, any = 0;

    func_0030B330();
    g = func_0030AFF0(r);
    func_0011ED38(home, 0, 100);
    for (f = 0; f < 0x19; f++) {
        if (func_002F8CB0(f) != 0)
            home[func_002FB2D0(f)] = 1;
    }
    for (x = 0; x < func_0030AB90(); x++) {
        if (home[x] == 0) {
            int o = func_0030AFF0(x);

            if (IS_FORCE(o) && g != o && func_0030C660(x) != 0) {
                func_0030B2B0(x);
                any = 1;
            }
        }
    }
    return any;
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x0030C020, 0x19C bytes, matching. Marks the other forces' regions with officers (two or more at a home)
 * of forces having func_002F8250 officers; whether any. */
int func_0030C020(int r)
{
    int has[25], g, f, x, any = 0;

    func_0011ED38(has, 0, 100);
    for (f = 0; f < 0x19; f++) {
        if (func_002F8CB0(f) != 0 && func_002F7D90(0, (int (*)(u32, int, int))func_002F8250, f, 0, 1, 0) != 0)
            has[f] = 1;
    }
    func_0030B330();
    g = func_0030AFF0(r);
    for (x = 0; x < func_0030AB90(); x++) {
        int o = func_0030AFF0(x), c;

        if (!IS_FORCE(o) || g == o)
            continue;
        c = func_0030C660(x);
        if (((x == func_002FB2D0(o) && c > 1) || (x != func_002FB2D0(o) && c > 0)) && has[o] != 0) {
            func_0030B2B0(x);
            any = 1;
        }
    }
    return any;
}
#pragma pop

/* 0x0030C1C0, 0x84 bytes, matching. The first region from `x` on owned by force `g` (the count when none). */
int func_0030C1C0(int x, int g)
{
    Region *p = REGION(x);

    for (; x < func_0030AB90(); x++, p++) {
        if (g == func_0030AF70(p))
            break;
    }
    return x;
}

/* 0x0030C250, 0x24 bytes, matching. Whether region `r` is the player's. */
int func_0030C250(int r)
{
    return func_002FB2A0(func_0030AFF0(r));
}

/* 0x0030C280, 0x98 bytes, matching. Whether region `t` borders region `r`. */
int func_0030C280(int r, int t)
{
    int k;

    for (k = 0; k < 6; k++) {
        int n = func_0030AD20(r, k);

        if (IS_FORCE(n) != 0 && n == t)
            return 1;
    }
    return 0;
}

/* 0x0030C320, 0x98 bytes, matching. The same. */
int func_0030C320(int r, int t)
{
    int k;

    for (k = 0; k < 6; k++) {
        int n = func_0030AD20(r, k);

        if (IS_FORCE(n) != 0 && n == t)
            return 1;
    }
    return 0;
}

/* 0x0030C3C0, 0x78 bytes, matching. Whether region `t` is reachable from region `r` by `t`'s force. */
int func_0030C3C0(int t, int r)
{
    int l[28], n = func_0030B8F0(r, func_0030AFF0(t), l), k;

    for (k = 0; k < n; k++) {
        if (t == l[k])
            return 1;
    }
    return 0;
}

/* 0x0030C440, 0xA0 bytes, matching. Whether region `r` borders a region of force `f`. */
int func_0030C440(int r, int f)
{
    int k;

    for (k = 0; k < 6; k++) {
        int n = func_0030AD20(r, k);

        if (IS_FORCE(n) != 0 && f == func_0030AFF0(n))
            return 1;
    }
    return 0;
}

/* 0x0030C4E0, 0xA4 bytes, matching. Region `r`'s neighbours into `out`; their count. */
int func_0030C4E0(int r, int *out)
{
    int k, n = 0;

    for (k = 0; k < 6; k++) {
        int x = func_0030AD20(r, k);

        if (IS_FORCE(x)) {
            out[n] = x;
            n++;
        }
    }
    return n;
}

/* 0x0030C590, 0xC8 bytes, matching. The soldiers of region `r`'s officers (0 when unowned). */
int func_0030C590(int r)
{
    int g = func_0030AFF0(r);
    int n;
    int k;
    int s;
    u32 *o;

    if (!IS_FORCE(g))
        return 0;
    n = func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, r, 0, 1, 0);
    o = func_002F7B10();
    s = 0;
    for (k = 0; k < n; k++, o++)
        s += func_002F3770(*o);
    return s;
}

/* 0x0030C660, 0x34 bytes, matching. Region `r`'s officers. */
int func_0030C660(int r)
{
    return func_002F7D90(0, (int (*)(u32, int, int))func_002F7EC0, r, 0, 1, 0);
}

/* 0x0030C6A0, 0x34 bytes, matching. Region `r`'s officers of role 2 or more. */
int func_0030C6A0(int r)
{
    return func_002F7D90(0, (int (*)(u32, int, int))func_002F80C0, r, 0, 1, 0);
}

/* 0x0030C6E0, 0xB8 bytes, matching. The regions of kind `a` or `b` (into `out` when given); their count. */
int func_0030C6E0(int *out, int a, int b)
{
    int r, n;

    for (r = n = 0; r < func_0030AB90(); r++) {
        int k = func_0030AC50(r);

        if (k == a || k == b) {
            if (out != 0)
                out[n] = r;
            n++;
        }
    }
    return n;
}

/* 0x0030C7A0, 0x44 bytes, matching. Whether trait `x` goes with trait `t`. */
int func_0030C7A0(int t, int x)
{
    int *p = g_00414AD0[t], k;

    for (k = 0; k < 4; k++, p++) {
        if (x == *p)
            return 1;
    }
    return 0;
}

int func_0030C810(int f, int a, int b);

/* 0x0030C7F0, 0x1C bytes, matching. Whether force `f` holds every region of kind `t`. */
int func_0030C7F0(int f, int t)
{
    return func_0030C810(f, t, 8);
}

/* 0x0030C810, 0x80 bytes, matching. Whether force `f` holds every region of kind `a` or `b`. */
int func_0030C810(int f, int a, int b)
{
    int l[28], n = func_0030C6E0(l, a, b), k;

    for (k = 0; k < n; k++) {
        if (f != func_0030AFF0(l[k]))
            return 0;
    }
    return 1;
}

/* 0x0030C890, 0x90 bytes, matching. Whether region `r` is force `f`'s and short of troops. */
int func_0030C890(int r, int f)
{
    int g = func_0030AFF0(r);

    if (!IS_FORCE(f))
        return 0;
    if (f != g)
        return 0;
    return func_0030B090(r) < func_0030ACE0(r);
}

/* 0x0030C920, 0x94 bytes, matching. Shuffles `l` (`n`). */
void func_0030C920(int *l, int n)
{
    int k;

    for (k = 0; k < n; k++) {
        int a = func_0030CB00(n), b = func_0030CB00(n);

        if (a != b) {
            int t = l[a];

            l[a] = l[b];
            l[b] = t;
        }
    }
}

/* 0x0030C9C0, 0x90 bytes, matching. Whether region `r` is where its force's leader is. */
int func_0030C9C0(int r)
{
    int g;

    if (r >= func_0030AB90())
        return 0;
    g = func_0030AFF0(r);
    if (IS_FORCE(g) == 0)
        return 0;
    return r == func_002F5CC0(func_002F8F20(g));
}

/* 0x0030CA50, 0xAC bytes, matching. The number of distinct region owners. */
int func_0030CA50(void)
{
    int l[28];
    int r;
    int n = 0;
    int k;

    for (r = 0; r < func_0030AB90(); r++) {
        int o = func_0030AFF0(r);

        for (k = 0; k < n; k++) {
            if (o == l[k])
                break;
        }
        if (k >= n)
            l[n++] = o;
    }
    return n;
}

/* 0x0030CB00, 0x48 bytes, matching. A random number below `n` (the game's generator). */
int func_0030CB00(int n)
{
    if (n != 0) {
        g_7000015C = g_7000015C * 0x41C64E6D + 0x3039;
        return (g_7000015C >> 0x10 & 0xFFFF) % (u32)n;
    }
    return 0;
}

/* 0x0030CB50, 0x2C bytes, matching. True with `pct`% chance. */
int func_0030CB50(int pct)
{
    return func_0030CB00(100) < pct;
}

/* 0x0030CB80, 0x7C bytes. `v` as text, in the next of ten buffers. */
char *func_0030CB80(int v)
{
    int i = g_0045D6AC + 1;

    g_0045D6AC = i;
    if (!(i < 10))
        g_0045D6AC = 0;
    func_001204B0(g_007A3B30[g_0045D6AC], g_004467F0, v);
    return g_007A3B30[g_0045D6AC];
}

/* 0x0030CC00, 0x20 bytes, matching. */
void func_0030CC00(void)
{
    (*g_007B4E4C) = 0;
    (*g_007B4E48) = 0;
    (*g_007B4E50) = 0x12;
}

/* 0x0030CC20, 0x5C bytes, matching. */
void func_0030CC20(int v)
{
    func_001B8F60(0, 6, 8);
    if (func_0017DDA0() != 0)
        func_0017DF10();
    (*g_007B4E48) = 2;
    (*g_007B4E50) = v;
}

/* 0x0030CC80, 0x2C bytes, matching. */
void func_0030CC80(void)
{
    func_0030CCE0();
    func_0030CF70();
    func_0030CC00();
}
