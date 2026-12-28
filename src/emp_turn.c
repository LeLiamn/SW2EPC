/*
 * emp_turn.c - the Empire mode's turn steps after emp_cq_main.c: two small choice menus, the
 * end-of-turn updates (relations, officers, provinces). Original file name unknown (it lies
 * between emp_cq_main.c and emp_ev_still.c). Written so far: parts of 0x00320060-.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_003241C0   /* the original caller 0x00325710 passes the list as a pointer */
int func_003241C0(int, int, int, int *, unsigned int *, unsigned int *, int, unsigned int *, int *);
#endif
#define SW2E_FILE_EMP_TURN_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))                   /* (scratchpad) the random seed */
#ifdef SW2E_PC
extern ps2ptr g_0043C560_a;      /* help texts */
#define g_0043C560 ((u8 *)PS2_PTR(g_0043C560_a))
#define g_0043C560_SET(v) (g_0043C560_a = PS2_ADDR(v))
#else
extern u8 *g_0043C560[];
#define g_0043C560 (g_0043C560[0])
#define g_0043C560_a (*(ps2ptr *)&g_0043C560)
#define g_0043C560_SET(v) (g_0043C560 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C730_a;      /* help texts */
#define g_0043C730 ((u8 *)PS2_PTR(g_0043C730_a))
#define g_0043C730_SET(v) (g_0043C730_a = PS2_ADDR(v))
#else
extern u8 *g_0043C730[];
#define g_0043C730 (g_0043C730[0])
#define g_0043C730_a (*(ps2ptr *)&g_0043C730)
#define g_0043C730_SET(v) (g_0043C730 = (v))
#endif
extern u8 g_007B5C90[];                  /* the end-of-turn steps' state */
extern int (*g_00414CC0[5])(void);       /* the end-of-turn steps */

float sqrtf(float x);
int func_0039B980(void);

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, (g_7000015C >> 0x10) & 0xFFFF)

#define MENU() ((u8 *)PS2_PTR(func_002FC2C0()[0x1A5]))
#define MI(o) (*(int *)(MENU() + (o)))

void func_00388710(void);
void func_00320120(void);
void func_00320790(void);

/* 0x00320060, 0x50 bytes, matching. */
void func_00320060(void)
{
    func_00388710();
    if (func_003DC2D0(6) == 0)
        func_0037EB40((u8 *)func_0030D7D0(), func_003890A0() + 7, -1);
}

/* 0x003200B0, 0x64 bytes, matching. Whether officer `o` fits the current force's limit. */
int func_003200B0(int o)
{
    int s = func_00327D50();
    int v = func_00313DB0(o, s);
    int g = func_002F9190(s);

    if (v != -1 && g < v)
        return 0;
    return 1;
}

/* 0x00320260, 0x4C bytes, matching. How many of the entries 7-10 are available. */
int func_00320260(void)
{
    u8 *m = MENU();
    int k, n = 0;

    for (k = 7; k < 0xB; k++) {
        if (*(int *)(m + 0x1E0 + k * 4) > 0)
            n++;
    }
    return n;
}

/* 0x003202B0, 0xEC bytes, matching. Draws the first choice menu and its help line. */
void func_003202B0(void)
{
    u8 *m = MENU();

    switch (*(int *)(m + 0x220)) {
    case 0:
        func_00320060();
        if (func_00320260() == 1)
            func_001A7DC0((const char *)(g_0043C560), 0x80, 2);
        else
            func_001A7DC0((const char *)(g_0043C730), 0x80, 2);
        break;
    case 1:
        func_00320120();
        if (((int *)(m + 0x1E0))[*(int *)(m + 0x218)] == 1)
            func_001A7DC0((const char *)(g_0043C560), 0x80, 2);
        else
            func_001A7DC0((const char *)(g_0043C730), 0x80, 2);
        break;
    }
}

/* 0x003203A0, 0xA4 bytes, matching. The first choice menu's step 0: an entry picked opens its page. */
void func_003203A0(void)
{
    int *st = func_002FC2C0();
    u8 *m = (u8 *)PS2_PTR(st[0x1A5]);
    int v = func_00389050();

    if (v == 1) {
        int i;

        func_003890C0(1);
        i = func_00389090();
        if (((int *)(m + 0x1E0))[i] != 0) {
            *(int *)(m + 0x214) = 0;
            *(int *)(m + 0x210) = i + 7;
            *(int *)(m + 0x218) = i + 7;
            *(int *)(m + 0x21C) = -1;
            func_0031DF40(1);
        }
    } else if (v == 0) {
        func_002FC560();
        st[0] = 0;
        *(int *)(m + 0x210) = 0;
    }
}

/* 0x003206F0, 0x94 bytes, matching. The first choice menu's update. */
int func_003206F0(void)
{
    switch (MI(0x220)) {
    case 0:
        func_003203A0();
        break;
    case 1:
        func_00320450();
        break;
    case 7:
        func_0031FDD0(1);
        break;
    case 8:
        func_0031FF20();
        break;
    }
    return 5;
}

/* 0x003209D0, 0x84 bytes, matching. Draws the second choice menu. */
void func_003209D0(void)
{
    u8 *m = MENU();

    switch (*(int *)(m + 0x220)) {
    case 1:
        func_00320790();
        if (*(int *)(m + 0x20C) == 1)
            func_001A7DC0((const char *)(g_0043C560), 0x80, 2);
        else
            func_001A7DC0((const char *)(g_0043C730), 0x80, 2);
        break;
    }
}

/* 0x00320A60, 0x98 bytes, matching. Opens the second menu's two windows. */
void func_00320A60(void)
{
    int r[5];

    r[1] = 0x50;
    r[2] = 0xD8;
    r[3] = 0x18;
    r[4] = 0x80;
    r[0] = 0;
    func_003DC090(0x10, r);
    func_003DC0E0(0x10, 1, 1);
    r[0] = 0x154;
    r[1] = 0x68;
    r[2] = 0x98;
    r[3] = 0xD8;
    r[4] = 0x80;
    func_003DC090(0x11, r);
    func_003DC0E0(0x11, 2, 1);
}

/* 0x00320B00, 0x48 bytes, matching. The second menu's step 0. */
void func_00320B00(void)
{
    u8 *m = MENU();

    func_00320A60();
    *(int *)(m + 0x214) = 0;
    *(int *)(m + 0x210) = 0xB;
    *(int *)(m + 0x218) = 0xB;
    *(int *)(m + 0x21C) = -1;
    func_0031DF40(1);
}

/* 0x00320E40, 0x94 bytes, matching. The second choice menu's update. */
int func_00320E40(void)
{
    switch (MI(0x220)) {
    case 0:
        func_00320B00();
        break;
    case 1:
        func_00320B50();
        break;
    case 7:
        func_0031FDD0(2);
        break;
    case 8:
        func_0031FF20();
        break;
    }
    return 5;
}

/* 0x00320EE0, 0x20 bytes, matching. */
void func_00320EE0(int *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
}

/* 0x00320F00, 0xC bytes, matching. */
u8 *func_00320F00(void)
{
    return g_007B5C90;
}

/* 0x00320F10, 0x50 bytes, matching. Raises func_00327E50's value to func_00309FB0's; whether it did. */
int func_00320F10(void)
{
    int r = 0, a = func_00327E50(), b = func_00309FB0();

    if (a < b) {
        func_00327E30(b);
        r = 1;
    }
    return r;
}

#pragma push
#pragma opt_propagation off
/* 0x003210E0, 0x9C bytes, matching. Clears every force's war state. */
int func_003210E0(void)
{
    int i;

    for (i = 0; i < func_0030AB90(); i++) {
        if (func_002F8CB0(i) != 0) {
            func_002FA500(i, 0x19);
            func_002F91C0(i, 0x19F);
            func_002FA610(i, 0x19);
            func_002FA720(i, 0);
            func_002FA800(i, 0);
        }
    }
    return 0;
}
#pragma pop

/* 0x00321180, 0x80 bytes, matching. Runs the end-of-turn steps (5 while busy, 0 when all are done). */
int func_00321180(void)
{
    int r = 5;
    u8 *s = func_00320F00();

    if (g_00414CC0[*(int *)(s + 4)]() == 0 && ++*(int *)(s + 4) >= 5) {
        *(int *)(s + 4) = 0;
        r = 0;
        *(int *)(s + 8) = 0;
    }
    return r;
}

#pragma push
#pragma opt_propagation off
/* 0x00321200, 0x90 bytes, matching. Raises every force's value to func_002FB9D0's. */
int func_00321200(void)
{
    int i;

    for (i = 0; i < func_0030AB90(); i++) {
        if (func_002F8CB0(i) != 0) {
            int a = func_002FB9D0(i);

            if (func_002FA970(i) < a)
                func_002FA8E0(i, a);
        }
    }
    return 0;
}
#pragma pop

/* 0x00321290, 0x30 bytes, matching. */
int func_00321290(void)
{
    func_003280C0(func_002FA970(func_00327D50()));
    return 0;
}

#pragma push
#pragma opt_propagation off
/* 0x003212C0, 0x1F0 bytes, matching. Turn step 9, the season's income: each force's gold limit becomes
 * (its value 0x002F9820 + 100 + its provinces' (level x 5 / 10) x 10 + 50, doubled in the
 * second mode for provinces whose 0x0030B240 is 2) / 10; the player's figures go to notice 0
 * and the screen changes (0x00376100). */
int func_003212C0(void)
{
    int f;
#ifdef SW2E_PC
    int a = 0;      /* the original leaves them unset when no force is the player's */
    int b = 0;
    int c = 0;
#else
    int a;
    int b;
    int c;
#endif
    int mode2 = func_00327CC0() == 2;

    for (f = 0; f < func_0030AB90(); f++) {
        int base, p, sum;

        if (func_002F8CB0(f) == 0)
            continue;
        base = (short)func_002F9820(f);
        sum = 0;
        for (p = 0; p < func_0030AB90(); p++) {
            int v;

            p = func_0030C1C0(p, f);
            if (p >= func_0030AB90())
                break;
            v = func_0030AD80(p) * 5 / 10 * 10 + 0x32;
            if (mode2 && func_0030B240(p, 0) == 2)
                v *= 2;
            sum += v;
        }
        if (func_002FB2A0(f) != 0) {
            a = base + 100;
            b = sum;
            c = func_002F9190(f);
        }
        func_002F90D0(f, (sum + (base + 100)) / 10);
    }
    func_0030E390(0, a, b, c, 0, 0);
    func_00376100(4, 4, -1);
    return 0;
}
#pragma pop

/* 0x003214B0, 0x8 bytes, matching. Turn step 10: nothing. */
int func_003214B0(void)
{
    return 0;
}

/* 0x003214C0, 0x128 bytes, matching. Unless event 0x32, picks one of the 6 neighbours of
 * func_00327F60's province at random (not 0x19). */
int func_003214C0(void)
{
    int f, n, j;

    if (func_0030CB50(0x32) != 0)
        return 0;
    f = func_00327F60();
    if (f >= func_0030AB90())
        return 0;
    for (j = n = 0; j < 6; j++) {
        if (func_0030AD20(f, j) < func_0030AB90())
            n++;
    }
    if (n == 0)
        return 0;
    n = func_0030AD20(f, n != 0 ? RANDOM() % n : 0);
    if (n == 0x19)
        return 0;
    func_00327F00(n);
    return 0;
}

/* End-of-turn steps (parts of 0x00322030-0x0032367C). */

#ifdef SW2E_PC
extern ps2ptr g_0043CE80_a;                   /* "New artwork has been added ..." */
#define g_0043CE80 ((u8 *)PS2_PTR(g_0043CE80_a))
#define g_0043CE80_SET(v) (g_0043CE80_a = PS2_ADDR(v))
#else
extern u8 *g_0043CE80[];
#define g_0043CE80 (g_0043CE80[0])
#define g_0043CE80_a (*(ps2ptr *)&g_0043CE80)
#define g_0043CE80_SET(v) (g_0043CE80 = (v))
#endif
extern int (*g_00414CE0[0x17])(void);    /* the turn's steps */

int func_002F7D90(int a, int (*fn)(), int b, int c, int d, int e);
void func_002F87D0(int *list, int n, int (*fn)(), int a, int b);
int func_00322720(int v);
int func_00327140(int a, int b);
int func_00327170(int a);
void func_0039F920(int a, int b);
void func_003236F0(int a);
int func_003A3F20(void);

/* 0x00321B10, 0x514 bytes, matching. Turn step 14 (first mode only), new officers: each officer of the
 * list func_002F87A0 whose debut month (0x002F2F40) has come joins a relative's side: a
 * relative of rank 1-2 (0x002F3BB0) by 0x002F77A0 first, else the first family list
 * (0x002F77F0) or the second (0x002F78C0), preferring one with 0x002F3DC0 3, then the lowest
 * 0x002F2FE0 (lowest number on ties). With no relative, or one with 0x002F3DC0 0, it appears
 * on its own (0x00321A20). A relative on a computer force takes it in (0x00309C30) while that
 * force has fewer than 6 officers per province and fewer than 3 found per province (0x002F80C0),
 * else it appears near the relative; one on the player's force is offered by notice 8 (the last
 * such officer). */
static inline int new_ofc_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

static inline int new_rel_ok(int r)
{
    int ok = 0;

    if (r < 0)
        ;
    else if (r < 0x19F)
        ok = 1;
    return ok;
}

typedef enum { FLAG_OFF, FLAG_ON } Flag;
int func_00321B10(void)
{
    int m;
    int rel;
    u32 fresh[0x1A0];
    int near;
    int prov;
    int fam1[0x1A0];
    int nf;
    int j;
    int offer;
    u32 *offs;
    int offer_rel;
    int n1;
    int offer_near;
    int i;
    int f;
    int cnt;
    int found;
    int *l;
    int k;
    int fam2[0x1A0];
    Flag stop;
    int solo;
    int r;
    int n2;

    stop = 0;
    offs = func_002F7B10();
    if (func_00327CC0() != 0)
        return 0;
    nf = 0;
    r = func_002F7D90(0, func_002F87A0, 0, 0, 0, 0);
    for (j = 0; j < r; j++, offs++) {
        if (new_ofc_ok(*offs) && func_002F2F40(*offs) <= (u32)func_00327C80())
            fresh[nf++] = *offs;
    }
    if (nf == 0)
        return 0;
    offer_near = 0;
    offer = 0x19F;
    offer_rel = 0x19F;
    for (k = 0; k < nf; k++) {
        if (!new_ofc_ok(fresh[k]))
            continue;
        cnt = 0;
        found = 0;
        n1 = 0;
        n2 = 0;
        for (r = 0; r < 0x19F; r++) {
            if (new_rel_ok(r) && func_002F3BB0(r) > 0 && func_002F3BB0(r) < 3) {
                if (func_002F77A0(fresh[k], r) != 0) {
                    found = 1;
                    rel = r;
                    cnt = found;
                    break;
                }
                if (func_002F77F0(fresh[k], r) != 0) {
                    fam1[n1++] = r;
                }
                if (func_002F78C0(fresh[k], r) != 0) {
                    fam2[n2++] = r;
                }
            }
        }
        if (!found) {
            if (n1 == 0 && n2 == 0) {
                cnt = 0;
            } else {
                if (n1 > 0) {
                    l = fam1;
                    cnt = n1;
                } else if (n2 > 0) {
                    l = fam2;
                    cnt = n2;
                }
                for (i = 0; i < cnt; i++) {
                    if (func_002F3DC0(l[i]) == 3) {
                        rel = l[i];
                        break;
                    }
                    if (i == 0)
                        rel = l[i];
                    else if ((int)func_002F2FE0(l[i]) < (int)func_002F2FE0(l[i - 1]))
                        rel = l[i];
                    else if ((int)func_002F2FE0(l[i]) == (int)func_002F2FE0(l[i - 1]) && l[i] < l[i - 1])
                        rel = l[i];
                }
            }
        }
        if (cnt != 0) {
            near = 1;
            if (func_002F3DC0(rel) == 0)
                solo = 1;
            else
                solo = 0;
        } else {
            near = 0;
            solo = 1;
        }
        if (solo)
            func_00321A20(fresh[k], rel, near);
        if (!solo) {
            if (func_002FB2A0(func_002F4080(rel)) != 0) {
                offer_near = near;
                offer_rel = rel;
                offer = fresh[k];
            } else {
                prov = func_002F5CC0(rel);
                f = func_002F4080(rel);
                m = func_002F7D90(0, func_002F80C0, f, 0, 1, 0);

                if (func_002FB430(f) >= func_002FB3B0(f) * 6)
                    func_00321A20(fresh[k], rel, near);
                else if (m >= func_002FB3B0(f) * 3)
                    func_00321A20(fresh[k], rel, near);
                else
                    func_00309C30(fresh[k], func_0030AFF0(prov), prov);
            }
            if (stop)
                break;
        }
    }
    if (new_ofc_ok(offer))
        func_0030E390(8, offer, offer_rel, offer_near, 0, 0);
    return 0;
}

/* 0x00322030, 0x74 bytes, matching. Sets the other forces' func_003C09B0 values (100: none). */
int func_00322030(void)
{
    int i;

    for (i = 0; i < 0x19; i++) {
        u32 v;

        if (func_002F8CB0(i) != 0 && i != func_00327D50() && (v = func_003C09B0(i)) != 100)
            func_002F94C0(i, v & 0xFFFF);
    }
    return 0;
}

/* 0x003220B0, 0x20 bytes, matching. */
int func_003220B0(void)
{
    func_00329400();
    return 0;
}

/* 0x003220D0, 0x100 bytes, matching. Notice 0x10 for the ruler's age 3, 7 or 11 years before the
 * scenario's end year. */
int func_003220D0(void)
{
    int s = func_00327C00(), d, o, ok;

    if (func_00327900() != 0)
        d = 200;
    else
        d = s == 7 ? 0x6BC : s == 8 ? 0x68C : s == 9 ? 0x644 : 0x6E0;
    o = func_00327820();
    ok = o >= 0 && o < 0x19F;
    if (!ok)
        return 0;
    d -= func_00327C70();
    if (d == 0xB || d == 7 || d == 3)
        func_0030E390(0x10, o, d + 1, -1, 0, 0);
    return 0;
}

/* 0x003221D0, 0x58 bytes, matching. The season (year modulo 4). */
int func_003221D0(void)
{
    if (func_003296F0() != 0x13)
        return 0;
    func_003DA8B0((int)func_00327C70() % 4);
    return 0;
}

/* 0x00322230, 0x50 bytes, matching. */
int func_00322230(void)
{
    int r = 5;

    if (func_003296F0() != 0x13)
        return 0;
    if (func_003DAA60() != 0)
        r = 0;
    return r;
}

/* 0x00322280, 0x100 bytes, matching. In season 0x13 a new year begins (the date moves on); the yearly updates run in any case. */
int func_00322280(void)
{
    int other = 0;

    if (func_003296F0() == 0x13) {
        int y;

        func_00327C50(func_00327C70() + 1);
        y = func_00327C70();
        func_0039F920(func_00327140(func_00327C00(), y), func_00327170(y));
    } else {
        other = 1;
    }
    func_003137C0();
    func_003A7D90();
    func_00329740();
    func_003236F0(1);
    if (func_00320F10() != 0)
        func_0030E390(0xF, -1, -1, -1, 0, 0);
    if (func_00327C70() == 1 || other)
        return 0xB;
    return func_0030DFA0();
}

/* 0x00322380, 0x8 bytes, matching. Turn step 3: nothing. */
int func_00322380(void)
{
    return 0;
}

/* 0x00322390, 0x8 bytes, matching. Turn step 19: nothing. */
int func_00322390(void)
{
    return 0;
}

/* 0x003223A0, 0x3C bytes, matching. Steps a (phase, force) counter over the 25 forces. */
int func_003223A0(int *p)
{
    if (++p[3] >= 0x19) {
        p[3] = 0;
        p[2]++;
        return 0;
    }
    return 1;
}

#pragma push
#pragma opt_propagation off
/* 0x003225E0, 0x138 bytes, matching. The officers' growth values for the player's force: `*a` by the
 * difficulty, `*b` by its size, `*c` its best officers' mean (6 at most); whether it has any. */
int func_003225E0(int *a, int *b, int *c)
{
    int n;
    int k;
    int *list = (int *)func_002F7B10();

    *a = func_00322720(func_00327C40());
    *b = func_002FB3B0(func_00327D50()) / 5 + 1;
    n = func_002F7D90(0, func_002F8160, func_00327D50(), 0, 1, 0);
    if (n == 0)
        return 0;
    func_002F87D0(list, n, func_002F8B20, -1, -1);
    n = n < 6 ? n : 6;
    k = 0;
    if (n > 0) {
        do {
            *c += func_002F41E0(*list);
            list++;
        } while (++k < n);
    }
    *c /= n;
    return 1;
}
#pragma pop

/* 0x00322720, 0x5C bytes, matching. */
int func_00322720(int v)
{
    int r;

    switch (v) {
    default:
        r = 5;
        break;
    case 0:
    case 1:
        r = 5;
        break;
    case 2:
        r = 6;
        break;
    case 3:
    case 4:
        r = 8;
        break;
    }
    return r;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00322780, 0xC8 bytes, matching. Lists the 0x19F officers in order, then shuffles the first 0x2C and
 * the rest apart. */
void func_00322780(int *p)
{
    int i;

    for (i = 0; i < 0x19F; i++)
        p[i] = i;
    func_002F7C40((unsigned int *)(p), 0x2C);
    func_002F7C40((unsigned int *)(p + 0x2C), 0x173);
}
#pragma pop

/* 0x00322E80, 0x1B8 bytes, matching. In scenario mode 3, each province of force `f` holding fewer than 6
 * officers has a 1 in 2 chance (0x0030CB50(0x32)) to take on the first free officer of `list`
 * (n), like 0x00322C70. */
#pragma push
#pragma opt_propagation off
void func_00322E80(int f, int n, u32 *list)
{
    int p;

    if (func_00327CC0() != 3)
        return;
    for (p = 0; p < func_0030AB90(); p++) {
        int have = func_0030C660(p), few, found, k;
        u32 *l;
#ifdef SW2E_PC
        int how = 0;
        u32 o = 0;
#else
        int how;
        u32 o;
#endif

        if (f != func_0030AFF0(p) || have >= 6 || func_0030CB50(0x32) == 0)
            continue;
        few = have - func_0030C6A0(p) < 3;
        found = 0;
        l = list;
        k = 0;
        if (n > 0) {
            do {
                o = *l;
                if (func_002F3BB0(o) == 2 && func_0030C250(func_002F5CC0(o)) == 0 && func_002F3DC0(o) == 0
                    && (!few || func_002F3F20(o) == 0)) {
                    found = 1;
                    how = func_002F3F20(o) != 0 || !few ? 2 : 1;
                    break;
                }
                l++;
            } while (++k < n);
        }
        if (found)
            func_002F7300(o, f, p, how);
    }
}
#pragma pop

/* 0x00323040, 0x104 bytes, matching. In scenario modes 0 and 2, 1 in 30 times force `f` gains 20 in one
 * of its values or all three (0x002F9410: kinds 0, 1, 2 by a draw of 4). */
void func_00323040(int f)
{
    int bits;

#ifdef SW2E_PC
    bits = 1;                /* (the draw is 0-3; the original leaves other values unset) */
#endif
    if (func_00327CC0() != 0 && func_00327CC0() != 2)
        return;
    if (func_0030CB50(0x1E) == 0)
        return;
    switch (func_0030CB00(4)) {
    case 0: bits = 1; break;
    case 1: bits = 2; break;
    case 2: bits = 4; break;
    case 3: bits = 7; break;
    }
    if (bits & 1)
        func_002F9410(f, 0, 0x14);
    if (bits & 2)
        func_002F9410(f, 1, 0x14);
    if (bits & 4)
        func_002F9410(f, 2, 0x14);
}

#pragma push
#pragma opt_propagation off
/* 0x00322C70, 0x208 bytes, matching. Officers join force `f`: for each of its provinces with fewer than 5
 * officers (0x0030C660), 1 in 5 times the first free officer of `list` (n) of rank 2 whose
 * province is not taken (0x0030C250) and who is free (0x002F3DC0), unless they refuse
 * (0x002F3F20) while the province has 3 or more (0x0030C6A0), joins (0x002F7300: 1 when they do
 * not refuse and the province has room for 3 more, else 2). */
void func_00322C70(int f, int n, u32 *list)
{
    int strict;
    int p;
    int few;
    int found;
    int room;
    int k;
    int how;
    u32 *q;
    int small;
    int have;
    u32 o;

    for (p = 0; p < func_0030AB90(); p++) {
        have = func_0030C660(p);
        if (f != func_0030AFF0(p))
            continue;
        if (have >= 5)
            continue;
        if (func_0030CB50(0x14) == 0)
            continue;
        small = func_0030C6A0(p);
        strict = 0;
        few = small < 3;
        found = 0;
        room = have - small < 3;
        room = !room;
        for (;;) {
            q = list;
            k = 0;
            if (n > 0) do {
                o = *q;
                if (func_002F3BB0(o) != 2)
                    continue;
                if (func_0030C250(func_002F5CC0(o)) != 0)
                    continue;
                if (func_002F3DC0(o) != 0)
                    continue;
                if (strict != 0 && f != func_0030AFF0(func_002F5CC0(o)))
                    continue;
                if (func_002F3F20(o) != 0 && few == 0)
                    continue;
                found = 1;
                how = func_002F3F20(o) != 0 || room != 0 ? 2 : found;
                break;
            } while (q++, ++k < n);
            if (found || !strict)
                break;
            strict = 0;
        }
        if (found)
            func_002F7300(o, f, p, how);
    }
}
#pragma pop

/* 0x00322850, 0x9C bytes, matching. */
void func_00322850(int *p)
{
    int o;
    int v;
    int n;
    int *d;
    int *s;

    d = p;
    for (o = 0; o < 0x19F; o++) {
        n = 0;
        s = d;
        for (v = 0; v < 0x14; v++) {
            if (v == func_002F41E0(o)) {
                *d++ = o;
                n++;
            }
        }
        func_002F7C40((unsigned int *)(s), n);
    }
}

/* 0x00322B00, 0x16C bytes. The yearly pay of officers `list` (5% on the easy levels for a small
 * force, else 10%). */
void func_00322B00(int n, int *list)
{
    int k;
    int pct;

    if (func_002FB3B0(func_00327D50()) >= 0xD) {
        pct = 10;
    } else {
        switch (func_00327C40()) {
        case 3:
        case 4:
            pct = 10;
            break;
        case 0:
        case 1:
        case 2:
            pct = 5;
            break;
        default:
            pct = 10;
            break;
        }
    }
    for (k = 0; k < n; k++, list++) {
        int o = *list;

        func_002F37E0(o, pct * func_002F38F0(o) / 100);
        if (func_00327CC0() == 0) {
            int f = func_002F4080(o);

            if (func_002F8CB0(f) != 0)
                func_002F4B70(o, func_002FABC0(f) / 0x226 + 1);
        }
    }
}

/* 0x00323150, 0x11C bytes, matching. The player's force ends a truce (state 2) with a smaller force once
 * it has 4 and more provinces. */
int func_00323150(void)
{
    int i, n;
    int f = func_00327D50();
    int g = 0x19;

    if (func_002FB120(f) == 0)
        return 0;
    for (i = 0; i < 0x19; i++) {
        if (f != i && func_002F8CB0(i) != 0 && func_002F9C90(f, i) == 2) {
            g = i;
            break;
        }
    }
    if (g == 0x19)
        return 0;
    n = func_002FB3B0(f);
    if (n < func_002FB3B0(g))
        return 0;
    if (n < 4)
        return 0;
    func_002FAF30(f, g);
    func_0030E390(0x12, f, g, 0, 0, 0);
    return 0;
}

static inline int ok_00323270(int v) { return v >= 0 && v < 0x19F; }

#pragma push
#pragma opt_propagation off
/* 0x00323270, 0x194 bytes, matching. Each force keeps 3 officers of each list at most (the last ones that
 * pass func_002F3E70 are let go). */
void func_00323270(void)
{
    int *list = (int *)func_002F7B10();
    int f;
    int j;
    int k;
    int n;
    int i;

    for (f = 0; f < func_0030AB90(); f++) {
        j = 0;
        do {
            if (j == 0)
                n = func_002F7D90(0, func_002F80C0, f, 0, 1, 0);
            else
                n = func_002F7D90(0, func_002F8110, f, 0, 0, 0);
            if (n > 3)
                while (n > 3) {
                    i = n;
                    k = 0;
                    if (n > 0)
                        do {
                            i = n - k - 1;
                            if (ok_00323270(list[i]) && func_002F3E70(list[i]) == 0)
                                break;
                        } while (++k < n);
                    if (i < n) {
                        func_002F7410(list[i]);
                        n--;
                        list[i] = 0x19F;
                    }
                }
        } while (++j < 2);
    }
}
#pragma pop

/* 0x00323410, 0x84 bytes, matching. Officers serving a force away from their province's owner leave. */
void func_00323410(void)
{
    int o;

    for (o = 0; o < 0x19F; o++) {
        if (func_002F2840(o) != 0) {
            int f = func_002F4080(o);

            if (func_002F8CB0(f) != 0 && f != func_0030AFF0(func_002F5CC0(o)))
                func_002F7410(o);
        }
    }
}

/* 0x003234A0, 0xC4 bytes, matching. Tells the player when new artwork was added to the gallery. */
int func_003234A0(void)
{
    int r = 5;
    u8 *s = func_00320F00();

    if (*(int *)(s + 8) == 0) {
        if (func_003A3F20() != 0) {
            func_00374EE0(PS2_ADDR(g_0043CE80));
            func_0023AD10(9, 0, 0x2CDC, 0x2CDC, 0x1000);
            *(int *)(s + 8) += 1;
        } else {
            *(int *)(s + 8) = 2;
        }
    } else if (*(int *)(s + 8) == 1) {
        if (func_00375B90() == 1)
            *(int *)(s + 8) += 1;
    } else {
        *(int *)(s + 8) = 0;
        r = 0;
    }
    return r;
}

/* 0x00323570, 0x28 bytes, matching. */
int func_00323570(void)
{
    func_00323270();
    func_00323410();
    return 0;
}

/* 0x003235A0, 0xDC bytes, matching. Runs the turn's 0x17 steps (0xB skips to step 0x15; 6, 7 and 10 end
 * the turn at once). */
int func_003235A0(void)
{
    int *p = (int *)func_00320F00();
    int r = 5;
    int v = g_00414CE0[*p]();

    if (v == 0xB) {
        if (v == 0) {        /* (never true: the original keeps this test) */
            *p = 0;
            r = 0;
        } else if (*p != 0x15)
            *p = 0x15;
    } else {
        if (v == 6 || v == 7 || v == 10)
            return v;
        if (v == 0 && ++*p >= 0x17) {
            *p = 0;
            r = 0;
        }
    }
    return r;
}

/* Alliances and small turn helpers (parts of 0x00323680-0x003256A4). The 12 alliance slots:
 * func_00329160(k, &a, &b) gives the two forces of slot `k`. */

/* 0x00323680, 0x1C bytes, matching. */
void func_00323680(void)
{
    func_003DA8D0();
}

/* 0x003236A0, 0x44 bytes, matching. */
int func_003236A0(void)
{
    if (func_00320F10() != 0)
        func_0030E390(0xF, -1, -1, -1, 0, 0);
    return 0;
}

/* 0x003236F0, 0x3C bytes, matching. */
void func_003236F0(int all)
{
    func_00328CB0();
    func_00328E70();
    if (all != 0)
        func_00329030();
}

#pragma push
#pragma opt_propagation off
/* 0x00323730, 0x90 bytes, matching. Whether a force passes func_00328DE0 (`k` 0) or func_00328FA0 (1). */
int func_00323730(int k)
{
    int i;

    for (i = 0; i < 0x19; i++) {
        if (func_002F8CB0(i) != 0
            && ((k == 0 && func_00328DE0(i) != 0) || (k == 1 && func_00328FA0(i) != 0)))
            break;
    }
    return i < 0x19;
}
#pragma pop

/* 0x003237C0, 0x74 bytes, matching. Whether an alliance's second force owns the player's force's
 * province. */
int func_003237C0(void)
{
    int f = func_00327D50(), k, a, b;

    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0 && f == func_0030AFF0(b))
            return 1;
    }
    return 0;
}

/* 0x00323840, 0x84 bytes, matching. Ends force `p`'s alliance. */
void func_00323840(int p)
{
    int k, a, b;

    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0 && (a == p || b == p)) {
            func_00329090(k, 0x19, 0x19);
            break;
        }
    }
}

/* 0x00323BD0, 0x8C bytes, matching. Force `p`'s ally (0x19: none). */
int func_00323BD0(int p)
{
    int r = 0x19, k, a, b;

    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0) {
            if (a == p)
                r = b;
            else if (b == p)
                r = a;
        }
    }
    return r;
}

/* 0x00323C60, 0x6C bytes, matching. The ally force `p` leads (0x19: none). */
int func_00323C60(int p)
{
    int k, a, b;

    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &a, &b) != 0 && a == p)
            return b;
    }
    return 0x19;
}

extern u8 g_007B5D40[];

/* 0x00323F00, 0xC bytes, matching. */
u8 *func_00323F00(void)
{
    return g_007B5D40;
}

#pragma push
#pragma opt_propagation off
/* 0x00324060, 0x70 bytes, matching. */
int func_00324060(int a, int *list, int n)
{
    int r;
    int k;

    r = 0;
    func_0032EA30(a);
    k = 0;
    if (n > 0) {
        do {
            func_0032E9E0(*list);
            if (r != 0)
                break;
            list++;
        } while (++k < n);
    }
    return 0;
}
#pragma pop

/* Whether `v` is an officer (0-0x19E). */
static inline int turn_ofc_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

/* 0x003240D0, 0xF0 bytes, matching. Moves the first officer of `list` that passes func_002F3E70 to its
 * end. */
void func_003240D0(u32 *list, int n)
{
    int k;
    int keep = 0x19F;

    for (k = 0; k < n - 1; k++) {
        if (!turn_ofc_ok(keep) && func_002F3E70(list[k]) != 0)
            keep = list[k];
        if (turn_ofc_ok(keep))
            list[k] = list[k + 1];
    }
    if (turn_ofc_ok(keep))
        list[n - 1] = keep;
}

/* Whether `p` is a force (0 to func_0030AB90). */
static inline int turn_force_ok(int p)
{
    return p >= 0 && p < func_0030AB90();
}

/* 0x003247E0, 0xBC bytes, matching. Whether force `f` has func_002FAFA0 with the owner of one of the
 * provinces `list`. */
int func_003247E0(int f, int *list, int n)
{
    int p;
    int k;

    for (k = 0; k < n; k++) {
        p = func_0030AFF0(list[k]);

        if (turn_force_ok(p) && f != p && func_002FAFA0(f, p) != 0)
            return 1;
    }
    return 0;
}

/* 0x003248A0, 0x68 bytes, matching. The sum of func_002F3770 over officers `list`. */
int func_003248A0(int *list, int n)
{
    int k;
    int s;
    int *p;

    s = 0;
    k = 0;
    if (n > 0) {
        p = list;
        do {
            s += func_002F3770(*p);
            p++;
        } while (++k < n);
    }
    return s;
}

/* 0x003246C0, 0x11C bytes, matching. The officers in province `p` (func_002F7D90 with func_002F7EC0,
 * sorted) copied into `out`; returns their number. */
#pragma push
#pragma opt_unroll_loops on
int func_003246C0(int p, u32 *out)
{
    u32 *src = func_002F7B10();
    int n = func_002F7D90(0, func_002F7EC0, p, 0, 1, 0), k;

    for (k = 0; k < n; k++)
        out[k] = *src++;
    return n;
}
#pragma pop

/* The level (0-19) of an officer with `e` points: the table block at 0x00426620 holds the points of
 * each level at +0x1D28. */
extern u8 g_00426620[];
typedef struct {
    u8 unknown_0[0x1D28];
    u32 exp[20];
} LevelBlock;

static inline u8 turn_level(u32 e)
{
    int i;
    u8 lv = 0;

    for (i = 0; i < 19; i++) {
        u32 *cur = &((LevelBlock *)g_00426620)->exp[(u8)i];
        u32 *next = &((LevelBlock *)g_00426620)->exp[(u8)(i + 1)];

        if (e >= *cur && e < *next) {
            lv = i;
            break;
        }
    }
    if (i >= 19)
        lv = 19;
    return lv;
}

/* The officers `list` (n) after a battle: their troops x `keep` / 10 (at least 100 kept when they
 * had 100), points + `gain` x the square root of the other side's strength `other`, and their level
 * from the points. */
#define TURN_AFTER(list, n, keep, gain, other)                              \
    for (k = 0; k < (n); k++) {                                             \
        t = func_002F3770((list)[k]);                                       \
        func_002F3660((list)[k], t * (keep) / 10);                          \
        if (t >= 100 && func_002F3770((list)[k]) <= 99)                     \
            func_002F3660((list)[k], 100);                                  \
        t = func_002F41E0((list)[k]);                                       \
        func_002F3550((list)[k], (gain) * (int)v_sqrt((float)(other)));     \
        func_002F70A0((list)[k], turn_level(func_002F34E0((list)[k])), t);  \
    }

static inline void list_add(int *list, int *n, int v)
{
    list[*n] = v;
    *n = *n + 1;
}

/* Whether `f` is a force's number. */
static inline int is_force(int f)
{
    return f >= 0 && f < func_0030AB90();
}

/* The neighbours func_0030C4E0 lists (the original leaves room for 8). */
#ifdef SW2E_PC
#define NEAR_MAX 28
#else
#define NEAR_MAX 8
#endif

/* 0x00324910, 0x7FC bytes. A battle between the computer forces, settled without fighting:
 * province `from`'s force (officers `list`, n) attacks province `to` (its officers by
 * 0x003246C0). Strengths: the troops of each side, the defender's x (castle level + 10) / 10,
 * both x (force bonus x 5 + 10) / 10 when neither side is the player's, + the castle level x
 * 2,000 (10,000 for the player's), + 2,000 for a side allied with a neighbour. The winner takes
 * the province (when it attacked); the loser's officers are captured (to `caught`, count
 * `*ncaught`) or flee (0x003241C0). Returns 0x003241C0's result; `*win` / `*lose` the forces. */
int func_00324910(int from, int to, u32 *list, int n, int *caught, int *ncaught, int *win,
                  int *lose, int *a9, int *a10)
{
    int one, taken[27];
    int near[NEAR_MAX];
    u32 there[8], fled[8];
    int res, fa, fb, sa, sb, na, won, nfled, w, l, k, t, all;

    res = 0;
    fa = func_0030AFF0(from);
    fb = func_0030AFF0(to);
    won = 1;
    *ncaught = 0;
    *a10 = 0;
    na = 0;
    sa = 0;
    sb = 0;
    one = 0;
    if (is_force(fb)) {
        int nn;

        na = func_003246C0(to, there);
        sa = func_003248A0((int *)list, n);
        sb = func_003248A0((int *)there, na);
        sb = sb * (func_0030B090(to) + 10) / 10;
        if (func_002FB2A0(fa) == 0 && func_002FB2A0(fb) == 0) {
            sa = sa * (func_002FA490(fa) * 5 + 10) / 10;
            sb = sb * (func_002FA490(fb) * 5 + 10) / 10;
        }
        sb += (func_002FB2A0(fb) != 0 ? 10000 : 2000) * func_0030B090(to);
        nn = func_0030C4E0(to, near);
        if (func_003247E0(fa, near, nn) != 0)
            sa += 2000;
        if (func_003247E0(fb, near, nn) != 0)
            sb += 2000;
        won = sb < sa;
    }
    if (sb != 0) {
        func_0030B150(to, sa >= 10000 ? 2 : 1);
        TURN_AFTER(list, n, won ? 9 : 7, won ? 10 : 5, sb);
        TURN_AFTER(there, na, won ? 7 : 9, won ? 5 : 10, sa);
    }
    if (won) {
        func_0030AF20(to, fa);
        func_00323840(to);
        one = 0;
        list_add(taken, &one, to);
        if (is_force(fb) && func_002FB2D0(fb) == to)
            func_00323F10(fa, fb, &one, (u8 *)taken);
    }
    w = won ? fa : fb;
    l = won ? fb : fa;
    if (is_force(fb)) {
        if (func_002FB2A0(fa) == 0)
            func_002FB2A0(fb);
    }
    func_00320F10();
    if (res == 0) {
        *ncaught = 0;
        nfled = 0;
        if (won && is_force(fb)) {
            int mode = func_003279B0();

#ifdef SW2E_PC   /* the original leaves it unset */
            all = 0;
#endif
            if (func_002FB3B0(fb) == 0)
                all = 1;
            else if (func_002FB2D0(fb) == fb && mode == 0)
                all = 1;
            else if (mode == 1 && func_0030C440(to, fb) == 0)
                all = 1;
            for (k = 0; k < na; k++) {
                if (all != 0 || !((t = func_002F3E70(there[k]) != 0 ? 1 : 2) <= func_0030CB00(10))) {
                    caught[(*ncaught)++] = there[k];
                } else if (func_002F5CC0(there[k]) == to) {
                    fled[nfled++] = there[k];
                }
            }
        }
        if (*ncaught != 0 || nfled != 0)
#ifdef SW2E_PC
            res = func_003241C0(w, l, to, PS2_ADDR(caught), (u32 *)ncaught, fled, nfled,
                                (u32 *)a9, a10);
#else
            res = func_003241C0(w, l, to, (int *)caught, (u32 *)ncaught, fled, nfled,
                                (u32 *)a9, a10);
#endif
    }
    *win = w;
    *lose = l;
    return res;
}


/* 0x00325110, 0x9C bytes, matching. The forces of the battle's two sides (`a` the player's). */
void func_00325110(int *a, int *b)
{
    int x = func_002F4080(func_00337A10(func_00362160(1, 0)));
    int y = func_002F4080(func_00337A10(func_00362160(0, 0)));

    if (func_0036B260() != 0) {
        *a = y;
        *b = x;
    } else {
        *a = x;
        *b = y;
    }
}

/* 0x00325360, 0x44 bytes, matching. Sets the after-battle step (7 starts the province change). */
void func_00325360(int v)
{
    int *p = (int *)PS2_PTR(func_002FC2C0()[0x1AA]);

    p[0] = v;
    if (v == 7)
        func_003AE9F0(p[5], (unsigned int *)(p + 0xD), p[0x13]);
}

/* 0x003253B0, 0x3C bytes, matching. */
void func_003253B0(void)
{
    if (func_0030D370() == 0)
        func_00325360(0xC);
    else
        func_00325360(1);
}

/* 0x00325500, 0xC0 bytes, matching. A reward item kind at random (0x5A-0x62). */
int func_00325500(void)
{
    int v = func_0030CB00(100);

    if (v < 0x11)
        return 0x5A;
    if (v < 0x21)
        return 0x5C;
    if (v < 0x31)
        return 0x5F;
    if (v < 0x3C)
        return 0x60;
    if (v < 0x47)
        return 0x5D;
    if (v < 0x52)
        return 0x5E;
    if (v < 0x58)
        return 0x5B;
    if (v < 0x5E)
        return 0x61;
    return 0x62;
}

/* 0x003255C0, 0xE4 bytes, matching. Gives the battle's reward items (1, or 2 in the second mode, while
 * fewer than 5 are held) and reports them. */
void func_003255C0(void)
{
    int ids[2];
    int k;
    int n = 5 - func_00328970();

    n = n < 0 ? 0 : n;
    if (func_0036B260() != 0)
        n = n < 2 ? n : 2;
    else
        n = n <= 0 ? n : 1;
    if (n != 0) {
        for (k = 0; k < n; k++) {
            ids[k] = func_00325500();
            func_00328670(ids[k]);
        }
#ifdef SW2E_PC
        func_0030E390(0x17, 0, -1, -1, (int *)PS2_PTR((int)PS2_ADDR(ids)), n);
#else
        func_0030E390(0x17, 0, -1, -1, ids, n);
#endif
    }
    func_00325360(3);
}

/* After-battle steps (parts of 0x003256B0-0x00327708): the province change, the captured
 * officers' notices, the turn date and the game state's first fields. */

extern int g_007B5CB0[];                 /* the second after-battle step */
extern int g_00414D40[];                 /* the scenarios' first years */
extern u32 g_0068EFDC[];
extern u32 g_0068EFD8[];

#define AFTER() ((int *)PS2_PTR(func_002FC2C0()[0x1AA]))
#define AFTER2() ((int *)PS2_PTR(func_002FC2C0()[0x1AE]))

int func_001204B0();                     /* sprintf */
char *func_00120928(char *to, const char *from);   /* strcpy */
void func_003AF220(void);
int func_00120A40(u8 *p);

/* 0x003256B0, 0x60 bytes, matching. */
int func_003256B0(int k, int x)
{
    if (k == 1) {
        if (func_0036BA60(x) == 2)
            return 1;
    } else if (k == 0 && func_0036BA40(x) == 2) {
        return 1;
    }
    return 0;
}

/* 0x00325710, 0x3F4 bytes, matching. After-battle step 3: the battle's officers. The officers of both
 * sides that fell in battle (0x0036B940) get 0x002F7410 (the last one is kept apart); the
 * player side's beaten officers that could be caught (0x003256B0, up to 6) go to the captured
 * list (+0x34, count +0x4C), the others of the battle's province to the fled list; then the
 * province's own officers likewise; 0x003241C0 settles them. Next step: message 0xC7 and 4 when
 * +0x30 is set, else 7 / 8 (the force is the player's or not) with captured officers, else 9. */
void func_00325710(void)
{
    int *p = AFTER();
    int force = p[2], prov = p[5], from = p[3];
    int last = 0x19F;
    u32 *offs = func_002F7B10();
    u32 fled[8], *f;
    int nfled, side, k, n, o;

    p[0x13] = 0;
    nfled = 0;
#ifdef SW2E_PC
    side = func_0036B260() != 0 ? 1 : 0;
#else
    side = (int)(func_0036B260() != 0 ? (void *)1 : (void *)0);
#endif
    func_0036B260();
    {
        int q, j;

        for (j = 0; j < 8; j++) {
            q = func_00337A10(func_00362160(0, j));
            if (turn_ofc_ok(q) && func_0036B940(0, j) != 0) {
                last = q;
                func_002F7410(q);
            }
        }
    }
    if (func_0036B260() == 0) {
        for (k = 0; k < 8; k++) {
            o = func_00337A10(func_00362160(1, k));
            if (turn_ofc_ok(o) && func_0036B940(1, k) != 0) {
                last = o;
                func_002F7410(o);
            }
        }
    }
    k = 0;
    f = fled;
    for (; k < 8; k++) {
        o = func_00337A10(func_00362160(side, k));
        if (turn_ofc_ok(o) && last != o) {
            if (p[0x13] < 6 && func_003256B0(side, k) != 0) {
                p[0xD + p[0x13]++] = o;
            } else if (func_002F5CC0(o) == prov) {
                *f = o;
                nfled++;
                f++;
            }
        }
    }
    n = func_002F7D90(0, func_002F8160, from, 0, 1, 0);
    k = 0;
    if (k < n) {
        u32 *g2 = &fled[nfled];

        do {
            int c, i;
            u32 q;

            q = *offs;
            if (func_002F5CC0(q) != prov)
                continue;
            c = p[0x13];
            for (i = 0; i < c; i++) {
                if (q == p[0xD + i])
                    break;
            }
            if (i < c)
                continue;
            for (i = 0; i < nfled; i++) {
                if (q == fled[i])
                    break;
            }
            if (i < nfled)
                continue;
            if (c < 6) {
                p[0xD + p[0x13]++] = q;
            } else {
                *g2 = q;
                g2++;
                nfled++;
            }
        } while (offs++, ++k < n);
    }
#ifdef SW2E_PC
    func_003241C0(force, from, prov, PS2_ADDR(p + 0xD), (u32 *)(p + 0x13), fled, nfled,
                  (u32 *)(p + 6), p + 0xC);
#else
    func_003241C0(force, from, prov, p + 0xD, (u32 *)(p + 0x13), fled, nfled, (u32 *)(p + 6),
                  p + 0xC);
#endif
    if (p[0xC] != 0) {
        func_00374EE0(PS2_ADDR(func_00390760(0xC7)));
        func_00325360(4);
    } else if (p[0x13] != 0) {
        if (func_002FB2A0(force) != 0)
            func_00325360(7);
        else
            func_00325360(8);
    } else {
        func_00325360(9);
    }
}

/* 0x00325B10, 0x30 bytes, matching. */
void func_00325B10(void)
{
    if (func_00375B90() == 1)
        func_00325360(5);
}

/* 0x00325B40, 0xB0 bytes, matching. A province for province `p`'s defeated (the first neighbour that
 * passes func_0030C250, else one of the player's at random). */
int func_00325B40(int p)
{
    int list[28], n = func_0030C4E0(p, list), k;

    if (n != 0) {
        for (k = 0; k < n; k++) {
            if (func_0030C250(list[k]))
                return list[k];
        }
    }
    n = func_002FB320(func_00327D50(), list);
    return list[func_0030CB00(n)];
}

/* 0x00325BF0, 0x68 bytes, matching. */
void func_00325BF0(void)
{
    int *p = AFTER();
    int t = p[5];

    if (func_0030C250(t) == 0)
        t = func_00325B40(t);
    func_003986E0(t, -1, p + 6, p[0xC]);
    func_00325360(6);
}

/* 0x00325C60, 0x30 bytes, matching. Notice 4 about officer `o`. */
void func_00325C60(int o)
{
    func_0030E390(4, o, -1, -1, 0, 0);
}

/* Notice 4 about after-battle officer `p[1]` once (then none). */
static inline void turn_notice(int *p)
{
    int o = p[1];
    int ok = o >= 0 && o < 0x19F;

    if (ok) {
        func_00325C60(o);
        p[1] = -1;
    }
}

/* 0x00325C90, 0xAC bytes, matching. After-battle step 6: once the window answers (0x0039B980 is 1),
 * step 7 / 8 (the force is the player's or not) with captured officers, else the notice and 9. */
void func_00325C90(void)
{
    int *p = AFTER();

    if (func_0039B980() != 1)
        return;
    p[0xC] = 0;
    if (p[0x13] != 0) {
        if (func_002FB2A0(p[2]) != 0)
            func_00325360(7);
        else
            func_00325360(8);
    } else {
        turn_notice(p);
        func_00325360(9);
    }
}

/* 0x00325D40, 0x1C bytes, matching. */
void func_00325D40(void)
{
    func_0039B700();
}

/* 0x00325D60, 0x30 bytes, matching. */
void func_00325D60(void)
{
    if (func_003AF9F0() == 1)
        func_00325360(9);
}

/* 0x00325D90, 0xF0 bytes, matching. After-battle step 8: the captured officers settled (0x00324340);
 * then step 0xB while lists +0x68 / +0x84 hold officers, message 0xC7 and step 4 when +0x30 is
 * set, else the notice and step 9. */
void func_00325D90(void)
{
    int *p = AFTER();

    func_00324340(p[2], p[5], (u32 *)(p + 0xD), p[0x13], (u8 *)(p + 6), p + 0xC, (u32 *)(p + 1),
                  (u8 *)(p + 0x14), p + 0x1A, (u8 *)(p + 0x1B), p + 0x21);
    p[0x13] = 0;
    if (p[0x1A] != 0 || p[0x21] != 0) {
        func_00325360(0xB);
    } else if (p[0xC] != 0) {
        func_00374EE0(PS2_ADDR(func_00390760(0xC7)));
        func_00325360(4);
    } else {
        turn_notice(p);
        func_00325360(9);
    }
}

/* 0x00325E80, 0x84 bytes, matching. Shows message 0x70 about officer `o` (with the mode, the date). */
void func_00325E80(int o)
{
    char buf[96];
    int fmt = PS2_ADDR(func_00390760(0x70));
    int a = PS2_ADDR(func_00372660(func_00327CC0()));
    int b = PS2_ADDR(func_0030CB80(func_00327C80()));

    func_001204B0(buf, PS2_PTR_PC(fmt), PS2_PTR_PC(a), PS2_PTR_PC(b), func_002F2A30(o));
    func_00374EE0(PS2_ADDR((u8 *)buf));
}

/* 0x00325F10, 0x78 bytes, matching. The beaten force falls when it has no province (or no officer) left. */
void func_00325F10(void)
{
    int *st = func_002FC2C0();
    int *p = AFTER();

    if (func_002FB3B0(p[3]) == 0 || func_002FB430(p[3]) == 0) {
        func_00325E80(p[4]);
        func_0030A030(p[3], p[2]);
        func_00325360(10);
    } else {
        func_00325360(0xC);
    }
}

/* 0x00325F90, 0x30 bytes, matching. */
void func_00325F90(void)
{
    if (func_00375B90() == 1)
        func_00325360(0xC);
}

/* 0x00325FC0, 0x38 bytes, matching. Leaves the after-battle steps. */
void func_00325FC0(void)
{
    int *st = func_002FC2C0();

    func_00323E60((unsigned int *)((int *)PS2_PTR(st[0x1AA])));
    func_002FC560();
    st[0] = 0;
}

#ifdef SW2E_PC
#define MSG_BUF_00326000 ((char *)PS2_PTR(0x007B4E60))
#else
extern char g_007B4E60[];
#define MSG_BUF_00326000 g_007B4E60
#endif
static inline int officer_ok_00326000(int o)
{
    int ok = 0;

    if (o < 0)
        ;
    else if (o < 0x19F)
        ok = 1;
    return ok;
}

/* 0x00326000, 0x1BC bytes, matching. Shows the next officer message of the two lists (`*n1` officers in
 * `l1`: message 0xC3 with their new lord, force `force`; else `*n2` in `l2`: message 0xC4).
 * Returns 1 when both lists are done, 0 while a message is shown or waited for. */
int func_00326000(int force, int *n1, int *l1, int *n2, int *l2)
{
    char *buf = MSG_BUF_00326000;
    char a[32], b[32];
    int o;

    if (func_00375BF0() == 0) {
        if (*n1 == 0 && *n2 == 0)
            return 1;
        if (*n1 != 0) {
            o = l1[--*n1];
            if (!officer_ok_00326000(o))
                return 0;
            func_00120928(a, func_002F2890(o));
            func_00120928(b, func_002F2890(func_002F8F20(force)));
            func_001204B0(buf, func_00390760(0xC3), a, b);
        } else if (*n2 != 0) {
            o = l2[--*n2];
            if (!officer_ok_00326000(o))
                return 0;
            func_00120928(a, func_002F2890(o));
            func_001204B0(buf, func_00390760(0xC4), a);
        }
        func_00374EE0(PS2_ADDR(buf));
        return 0;
    }
    func_00375B90();
    return 0;
}

/* 0x003261C0, 0x1A8 bytes, matching. The after-battle steps (state +0x6A8, step at +0): 0 start, 1-10
 * the steps, 0xB the officer messages (0x00326000) then 4 or 9, 0xC the end. Returns 5 while
 * running, 0 at the end. */
int func_003261C0(void)
{
    int r = 5;
    int *p = AFTER();

    switch (p[0]) {
    case 0:
        func_003253B0();
        break;
    case 1:
        func_003253F0();
        break;
    case 2:
        func_003255C0();
        break;
    case 3:
        func_00325710();
        break;
    case 4:
        func_00325B10();
        break;
    case 5:
        func_00325BF0();
        break;
    case 6:
        func_00325C90();
        break;
    case 7:
        func_00325D60();
        break;
    case 8:
        func_00325D90();
        break;
    case 9:
        func_00325F10();
        break;
    case 10:
        func_00325F90();
        break;
    case 0xB:
        if (func_00326000(p[2], p + 0x1A, p + 0x14, p + 0x21, p + 0x1B) != 0) {
            if (p[0xC] != 0) {
                func_00374EE0(PS2_ADDR(func_00390760(0xC7)));
                func_00325360(4);
            } else {
                turn_notice(p);
                func_00325360(9);
            }
        }
        break;
    case 0xC:
        func_00325FC0();
        r = 0;
        break;
    }
    return r;
}

/* 0x00326370, 0x1C bytes, matching. */
void func_00326370(void)
{
    func_003AF220();
}

/* 0x00326390, 0x5C bytes, matching. The after-battle steps' drawing. */
void func_00326390(void)
{
    switch (*AFTER()) {
    case 6:
        func_00325D40();
        break;
    case 7:
        func_00326370();
        break;
    }
}

extern u8 g_0050074C[0x1A];

/* 0x00326490, 0xC bytes, matching. */
int *func_00326490(void)
{
    return g_007B5CB0;
}

/* 0x003264A0, 0xC bytes, matching. */
static void func_003264A0(int v)
{
    g_007B5CB0[0] = v;
}

/* The second after-battle steps' next step: 3 when force `p[3]` is a real force left without
 * provinces or officers, else 1. */
static inline void turn_next2(int *p)
{
    int f = p[3];
    int ok = f >= 0;

    if (ok)
        ok = f < func_0030AB90();
    if (ok && (func_002FB3B0(p[3]) == 0 || func_002FB430(p[3]) == 0))
        func_003264A0(3);
    else
        func_003264A0(1);
}

/* The notice (turn_notice), then the next step (turn_next2) on both paths. */
#define TURN_END2(p) \
    do { \
        int o_ = (p)[1]; \
        int ok_ = o_ >= 0 && o_ < 0x19F; \
 \
        if (ok_) { \
            func_00325C60(o_); \
            (p)[1] = -1; \
            turn_next2(p); \
        } else { \
            turn_next2(p); \
        } \
    } while (0)

/* The common end of 0x003264B0 / 0x003266D0: province `prov` of force `force` settled by
 * 0x00324910 against the officers `list` (n). */
#define TURN_SETTLE(p, prov, to, list, n) \
    do { \
        int same_; \
 \
        func_00324910(prov, to, list, n, (p) + 0xE, (p) + 7, (p) + 2, (p) + 3, (p) + 8, (p) + 6); \
        if (func_002F8CB0((p)[3]) != 0) \
            (p)[4] = func_002F8F20((p)[3]); \
        same_ = 0; \
        if ((p)[2] == func_0030AFF0(prov)) \
            same_ = 1; \
        func_003A93B0(prov, to, same_); \
    } while (0)

/* 0x003264B0, 0x1B0 bytes, matching. Second after-battle step 0: when a computer battle is pending
 * (0x00329160 for one of the 12 slots) and 0x0030D3F0 allows it, the battle's officers (side 0)
 * attack the province 0x00323BD0 picks from theirs: settled by 0x00324910, step 8; else step 1 (none allowed) or 10 (none pending). */
void func_003264B0(void)
{
    int *p = AFTER2();
    u32 list[10];
    int k, n, prov, to;

    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &prov, &to) != 0)
            break;
    }
    if (k == 0xC) {
        func_003264A0(10);
        return;
    }
    if (func_0030D3F0() != 0) {
        for (n = 0, k = 0; k < 8; k++) {
            int o = func_00337A10(func_00362160(0, k));
            int ok = o >= 0 && o < 0x19F;

            if (ok)
                list[n++] = o;
        }
        prov = func_002F5CC0(list[0]);
        to = func_00323BD0(prov);
        func_00323840(prov);
        p[5] = to;
        TURN_SETTLE(p, prov, to, list, n);
        func_003264A0(8);
    } else {
        func_003264A0(1);
    }
}

/* 0x00326660, 0x40 bytes, matching. */
void func_00326660(void)
{
    int *p = AFTER2();

    func_00325E80(p[4]);
    func_0030A030(p[3], p[2]);
    func_003264A0(4);
}

/* 0x003266A0, 0x30 bytes, matching. */
void func_003266A0(void)
{
    int lVar1;

    lVar1 = func_00375B90();
    if (lVar1 == 1) {
        func_003264A0(1);
    }
}

/* 0x003266D0, 0x174 bytes, matching. Second after-battle step 1: unless 0x0030DFA0, one of the pending
 * computer battles at random is settled (its province's officers by 0x003246C0, 0x00324910),
 * step 7; step 10 when none is pending. */
void func_003266D0(void)
{
    int *p = AFTER2();
    int prov, to;
    u32 list[10];
    int slots[12], k, n;

    if (func_0030DFA0() != 0) {
        func_003264A0(10);
        return;
    }
    n = 0;
    for (k = 0; k < 0xC; k++) {
        if (func_00329160(k, &prov, &to) != 0)
            slots[n++] = k;
    }
    if (n == 0) {
        func_003264A0(10);
        return;
    }
    func_00329160(slots[func_0030CB00(n)], &prov, &to);
    func_00323840(prov);
    n = func_003246C0(prov, list);
    p[5] = to;
    TURN_SETTLE(p, prov, to, list, n);
    func_003264A0(7);
}

/* 0x00326850, 0x1C4 bytes, matching. Second after-battle step 2: the captured officers settled
 * (0x00324340); then step 9 while lists +0x70 / +0x8C hold officers, notice 0xD (message 0xC7)
 * and step 5 when +0x18 is set, else the notice and 3 / 1. */
void func_00326850(void)
{
    int *p = AFTER2();

    func_00324340(p[2], p[5], (u32 *)(p + 0xE), p[7], (u8 *)(p + 8), p + 6, (u32 *)(p + 1),
                  (u8 *)(p + 0x16), p + 0x1C, (u8 *)(p + 0x1D), p + 0x23);
    p[7] = 0;
    if (p[0x1C] != 0 || p[0x23] != 0) {
        func_003264A0(9);
    } else if (p[6] != 0) {
        func_0030E390(0xD, 0xC7, -1, -1, 0, 0);
        func_003264A0(5);
    } else {
        TURN_END2(p);
    }
}

/* 0x00326A20, 0x68 bytes, matching. */
void func_00326A20(void)
{
    int *p = AFTER2();
    int t = p[5];

    if (func_0030C250(t) == 0)
        t = func_00325B40(t);
    func_003986E0(t, -1, p + 8, p[6]);
    func_003264A0(6);
}

/* 0x00326A90, 0x138 bytes. Second after-battle step 6: once the window answers, the notice and
 * step 3 / 1. */
void func_00326A90(void)
{
    int *p = AFTER2();

    if (func_0039B980() != 1)
        return;
    p[6] = 0;
    TURN_END2(p);
}

/* 0x00326BD0, 0x15C bytes, matching. */
void func_00326BD0(void)
{
    u8 *c = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6B8));
    int pressed;
    int x;
    int ok;

    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if (func_003A9460() == 0 || (pressed & 0x40) != 0) {
        func_0023AA40();
        func_003A9440();
        func_003A7ED0();
        if (*(int *)(c + 0x1C) != 0) {
            func_003264A0(2);
        } else {
            x = *(int *)(c + 0xC);
            ok = x >= 0;
            if (ok)
                ok = x < func_0030AB90();
            if (ok && (func_002FB3B0(*(u32 *)(c + 0xC)) == 0 || func_002FB430(*(u32 *)(c + 0xC)) == 0))
                func_003264A0(3);
            else if (*(int *)(c + 0x18) != 0) {
                func_0030E390(0xD, 199, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0, 0);
                func_003264A0(5);
            } else
                func_003264A0(1);
        }
    }
}

/* 0x00326D30, 0x100 bytes, matching. */
void func_00326D30(void)
{
    u8 *c = (u8 *)PS2_PTR(*(int *)((u8 *)func_002FC2C0() + 0x6B8));
    int pressed;
    int x;
    int ok;

    if ((*(u8 *)(g_0050074C + 0x18) & 1) ? (*(u8 *)(g_0050074C + 0x19) & 1) == 1 : 0)
        pressed = (u16)*(u16 *)g_0050074C;
    else
        pressed = 0;
    pressed = (u16)pressed;
    if (func_003A9460() == 0 || (pressed & 0x40) != 0) {
        func_0023AA40();
        func_003A9440();
        x = *(int *)(c + 0xC);
        ok = x >= 0;
        if (ok)
            ok = x < func_0030AB90();
        if (ok && (func_002FB3B0(*(u32 *)(c + 0xC)) == 0 || func_002FB430(*(u32 *)(c + 0xC)) == 0))
            func_003264A0(3);
        else
            func_003264A0(1);
    }
}

/* 0x00326E30, 0x25C bytes, matching. The second after-battle steps (computer battles; state +0x6B8): 0-8
 * the steps, 9 the officer messages (0x00326000) then 5 or 3 / 1, 10 the end. Returns 5 while
 * running, 0 at the end. */
int func_00326E30(void)
{
    int r = 5;
    int *p = AFTER2();

    switch (p[0]) {
    case 0:
        func_003264B0();
        break;
    case 3:
        func_00326660();
        break;
    case 4:
        func_003266A0();
        break;
    case 1:
        func_003266D0();
        break;
    case 2:
        func_00326850();
        break;
    case 5:
        func_00326A20();
        break;
    case 6:
        func_00326A90();
        break;
    case 7:
        func_00326BD0();
        break;
    case 8:
        func_00326D30();
        break;
    case 9:
        if (func_00326000(p[2], p + 0x1C, p + 0x16, p + 0x23, p + 0x1D) != 0) {
            if (p[6] != 0) {
                func_0030E390(0xD, 0xC7, -1, -1, 0, 0);
                func_003264A0(r);
            } else {
                TURN_END2(p);
            }
        }
        break;
    case 10:
        func_003A7ED0();
        r = 0;
        break;
    }
    return r;
}

/* 0x00327090, 0x1C bytes, matching. */
void func_00327090(void)
{
    func_0039B700();
}

/* 0x003270B0, 0x40 bytes, matching. */
void func_003270B0(void)
{
    switch (*AFTER2()) {
    case 6:
        func_00327090();
        break;
    }
}

/* 0x003270F0, 0x50 bytes, matching. Whether save image `p` holds a game (an officer and a valid name). */
int func_003270F0(u8 *p)
{
    int l = *(u16 *)(p + 0x1204);
    int ok = l >= 0 && l < 0x19F;

    if (ok && func_00120A40(p + 0x125F) != 0)
        return 1;
    return 0;
}

#pragma push
#pragma opt_propagation off
/* 0x00327140, 0x30 bytes, matching. The year of turn `t` in scenario `s` (4 turns a year). */
int func_00327140(int s, int t)
{
    u32 y;
    int x;

    if (t == 0)
        t = 1;
    y = (t - 1u) >> 2;
    x = g_00414D40[s];
    return x + y;
}
#pragma pop

/* 0x00327170, 0x18 bytes, matching. The season of turn `t`. */
int func_00327170(int t)
{
    if (t == 0)
        t = 1;
    return (t - 1u) & 3;
}

/* 0x003273D0, 0x8 bytes, matching. */
void func_003273D0(void)
{
}

/* 0x00327690, 0xC bytes, matching. */
void func_00327690(u32 v)
{
    (*g_0068EFD8) = v;
}

/* 0x003276A0, 0xC bytes, matching. */
u32 func_003276A0(void)
{
    return (*g_0068EFD8);
}

/* 0x003276B0, 0xC bytes, matching. */
void func_003276B0(u32 v)
{
    (*g_0068EFDC) = v;
}

/* 0x003276C0, 0xC bytes, matching. */
u32 func_003276C0(void)
{
    return (*g_0068EFDC);
}

/* 0x003276D0, 0x34 bytes, matching. Counts the play time up (to 0xCDFE5C4 at most). */
void func_003276D0(void)
{
    u32 v = *g_0068EFDC + 1;

    if (v > 0xCDFE5C4)
        v = 0xCDFE5C4;
    *g_0068EFDC = v;
}

/* The yearly officer step (0x00329A00-0x00329D1C; its state at FC2C0()[0x1A6]). */

#define STEP3() ((int *)PS2_PTR(func_002FC2C0()[0x1A6]))

int func_0032D9C0(void);
void func_0032D3C0(int a);
void func_003298B0(void);

/* 0x00329A00, 0x78 bytes, matching. */
void func_00329A00(void)
{
    int *p = STEP3();
    int v = func_0032D9C0();

    if (v == 1) {
        func_00376100(func_003760C0(), func_003760E0(), -1);
        p[0] = 2;
    } else if (v == 0) {
        p[0] = 4;
    }
}

/* 0x00329A80, 0xDC bytes, matching. */
void func_00329A80(void)
{
    int *p = STEP3();
    int o = func_0032E760();

    if (func_0030E1F0() == 0) {
        func_002F4360(o, 2);
        func_002F4510(o, 0);
        func_002F4760(o, func_003280E0() * 0xF);
        func_0030E140(0x1C, o, func_002F8F20(func_00327D50()), -1);
    } else if (func_0030E1F0() == 2) {
        int list[28];

        func_0030E100();
        func_002FCF20();
        func_002FB320(func_00327D50(), list);
        p[0] = 3;
    }
}

/* 0x00329B60, 0x74 bytes, matching. */
void func_00329B60(void)
{
    int *p = STEP3();

    if (func_00305040(func_0032E760()) == 0) {
        int v = ++p[1];

        if (v >= (int)func_003280E0()) {
            func_003280C0(0);
            func_0039F960();
            p[0] = 4;
        }
    }
}

/* 0x00329BE0, 0x38 bytes, matching. */
void func_00329BE0(void)
{
    int *st = func_002FC2C0();

    func_003298A0((int *)PS2_PTR(st[0x1A6]));
    func_002FC560();
    st[0] = 0;
}

/* 0x00329C20, 0x48 bytes, matching. */
void func_00329C20(void)
{
    switch (*STEP3()) {
    case 1:
        func_0032D3C0(PS2_ADDR(func_0030D7D0()));
        break;
    }
}

/* 0x00329C70, 0xB0 bytes, matching. */
int func_00329C70(void)
{
    switch (*STEP3()) {
    case 0:
        func_003298B0();
        break;
    case 1:
        func_00329A00();
        break;
    case 2:
        func_00329A80();
        break;
    case 3:
        func_00329B60();
        break;
    case 4:
        func_00329BE0();
        break;
    }
    return 5;
}
