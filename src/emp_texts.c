/*
 * emp_texts.c - the Empire mode's text tables (lists of string pointers: menu labels, ranks,
 * seasons, tactics, messages ...) and their getters, plus small turn and menu helpers around
 * them (parts of 0x00370140-0x003764A4). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00327C00   /* the original callers here see it this way */
int func_00327C00(void);
#endif
#define SW2E_FILE_EMP_TEXTS_C
#include "sw2e_mem.h"
#ifndef SW2E_PC
/* the original callers here pass the group numbers unmasked */
#define func_0035CD20 func_0035CD20_u16
#define func_0035CD50 func_0035CD50_u16
#define func_0035CD80 func_0035CD80_u16
#define func_0035CDB0 func_0035CDB0_u16
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0035CD20
#undef func_0035CD50
#undef func_0035CD80
#undef func_0035CDB0
void func_0035CD20(int);
void func_0035CD50(int);
void func_0035CD80(int);
void func_0035CDB0(int, int, int);
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern char g_004484C0[];                /* "" */
extern char *g_004484C8[];               /* the empty text's pointer */
extern char *g_00448CD0[];
extern char *g_00448D70[];
extern char *g_00448DC0[];
extern char *g_00448DE0[];
extern char *g_00448E10[];
extern char *g_00448E50[];
extern char *g_00448E80[];

extern char *g_004160F0[];
extern char *g_00416110[];
extern char *g_00416190[];
extern char *g_00448A50[];
extern char *g_00448EE0[];
extern char *g_00448F00[];
extern char *g_00448F10[];
extern char *g_00448F20[];
extern char *g_00448F40[];
extern char *g_00448F58[];
extern char *g_004490B0[];
extern char *g_00449190[];
extern char *g_004491D8[];
extern char *g_00449240[];
extern char *g_0044B0E0[];
extern char *g_0044C980[];
extern char *g_0044D750[];
extern char *g_0044D918[];
extern char *g_0044D930[];
extern char *g_0044D9C0[];
extern char *g_0044D9F0[];
extern char *g_0044DA20[];
extern char *g_0044E100[];
extern char *g_0044E1D8[];
extern char *g_0044E1E8[];
extern char *g_0044E3C0[];
extern char *g_0044E460[];
extern char *g_0044E5E0[];
extern char *g_004512D0[];
extern char *g_00451850[];
extern char *g_00451858[];
extern char *g_00451868[];
extern char *g_00451898[];
extern char *g_00456328[];
extern char *g_004563F0[];
extern char *g_00456420[];
extern char *g_00456540[];
extern char *g_00456880[];
extern char *g_00456930[];
extern char *g_00457E10[];
extern char *g_00457EA0[];
extern char *g_00457ED8[];
extern char *g_00458490[];
extern char *g_00458644[];
extern char *g_00458740[];
extern char *g_004587E0[];
extern char *g_00458848[];
extern char *g_00458878[];
extern char *g_00458CC0[];
extern char *g_00458CF8[];
extern char *g_00458F40[];

extern int g_00669F9C[];
extern int g_0045D098[2];                /* (small data) */
extern int (*g_0044F060[6])(void);
extern short g_007B9980[];
extern u8 g_007B9982[];
extern int g_007B98A4[];
extern int g_007B98B4[];
extern int g_007B99F4, g_007B99FC;
extern int g_007B99F8[];
extern int g_007B99F0[];
#ifdef SW2E_PC
extern ps2ptr g_0045D7C0_a;                   /* (small data) the current menu */
#define g_0045D7C0 ((u8 *)PS2_PTR(g_0045D7C0_a))
#define g_0045D7C0_SET(v) (g_0045D7C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7C0;
#define g_0045D7C0_a (*(ps2ptr *)&g_0045D7C0)
#define g_0045D7C0_SET(v) (g_0045D7C0 = (v))
#endif

void func_00370020(void);
void func_003703A0(void);
void func_00370A00(void);
void func_00371030(void);
static void func_00376370(u8 *p);

/* 0x00372250, 0x18 bytes, matching. */
char *func_00372250(int k)
{
    return g_00448A50[k];
}

/* 0x003724D0, 0x18 bytes, matching. */
char *func_003724D0(int k)
{
    return g_004490B0[k];
}

/* 0x00372580, 0x18 bytes, matching. */
char *func_00372580(int k)
{
    return g_0044B0E0[k];
}

/* 0x00372630, 0x18 bytes, matching. */
char *func_00372630(int k)
{
    return g_0044D918[k];
}

/* 0x00372660, 0x18 bytes, matching. */
char *func_00372660(int k)
{
    return g_0044D9C0[k];
}

/* 0x003727B0, 0x18 bytes, matching. */
char *func_003727B0(int k)
{
    return g_00416110[k];
}

/* 0x00372A10, 0x18 bytes, matching. */
char *func_00372A10(int k)
{
    return g_00451898[k];
}

/* 0x00372DB0, 0x18 bytes, matching. */
char *func_00372DB0(int k)
{
    return g_00458490[k];
}

/* 0x00372DD0, 0x18 bytes, matching. */
char *func_00372DD0(int k)
{
    return g_00458644[k];
}

/* 0x00372DF0, 0x18 bytes, matching. */
char *func_00372DF0(int k)
{
    return g_00458740[k];
}

/* 0x00372E10, 0x18 bytes, matching. */
char *func_00372E10(int k)
{
    return g_004587E0[k];
}

/* 0x00372E30, 0x18 bytes, matching. */
char *func_00372E30(int k)
{
    return g_00458848[k];
}

/* 0x00372FF0, 0x18 bytes, matching. */
char *func_00372FF0(int k)
{
    return g_00458CC0[k];
}

/* 0x00373010, 0x18 bytes, matching. */
char *func_00373010(int k)
{
    return g_00458CF8[k];
}

/* 0x00373030, 0x18 bytes, matching. */
char *func_00373030(int k)
{
    return g_00458F40[k];
}

/* 0x003727D0, 0x1C bytes, matching. */
char *func_003727D0(int k)
{
    int i = k - 0x22;

    return g_0044E3C0[i];
}

/* 0x00372450, 0xC bytes, matching. */
char *func_00372450(void)
{
    return g_00448F00[0];
}

/* 0x00372460, 0xC bytes, matching. */
char *func_00372460(void)
{
    return g_00448F10[0];
}

/* 0x00372470, 0xC bytes, matching. */
char *func_00372470(void)
{
    return g_00448F20[0];
}

/* 0x003724C0, 0xC bytes, matching. */
char *func_003724C0(void)
{
    return g_00448F58[0];
}

/* 0x00372530, 0xC bytes, matching. */
char *func_00372530(void)
{
    return g_004491D8[0];
}

/* 0x00372650, 0xC bytes, matching. */
char *func_00372650(void)
{
    return g_0044D930[0];
}

/* 0x00372740, 0xC bytes, matching. */
char *func_00372740(int k)
{
    return g_0044E1E8[0];
}

/* 0x00372890, 0xC bytes, matching. */
char *func_00372890(void)
{
    return g_0044E5E0[0];
}

/* 0x003729F0, 0xC bytes, matching. */
char *func_003729F0(void)
{
    return g_00451858[0];
}

/* 0x00372A00, 0xC bytes, matching. */
char *func_00372A00(void)
{
    return g_00451868[0];
}

/* 0x00372B30, 0xC bytes, matching. */
char *func_00372B30(void)
{
    return g_00456328[0];
}

/* 0x00372E50, 0xC bytes, matching. */
char *func_00372E50(void)
{
    return g_00458878[0];
}

/* 0x00372410, 0x3C bytes, matching. */
char *func_00372410(int k)
{
    if (k < 0 || k > 5)
        return g_004484C8[0];
    return g_00448EE0[k];
}

/* 0x00372480, 0x34 bytes, matching. */
char *func_00372480(int k)
{
    if (k > 2)
        return g_004484C0;
    return g_00448F40[k];
}

/* 0x003724F0, 0x34 bytes, matching. */
char *func_003724F0(int k)
{
    if (k < 5)
        return g_00449190[k];
    return g_00449190[0];
}

/* 0x00372540, 0x34 bytes, matching. */
char *func_00372540(u32 k)
{
    if (k >= 9)
        return g_00449240[0];
    return g_00449240[k];
}

/* 0x003725A0, 0x4C bytes, matching. */
char *func_003725A0(int k)
{
    if (k >= 100)
        return g_004484C8[0];
    if (k == -1)
        return g_004484C8[0];
    return g_0044C980[k];
}

/* 0x003725F0, 0x34 bytes, matching. */
char *func_003725F0(int k)
{
    if (k >= 0x65)
        return g_004484C8[0];
    return g_0044D750[k];
}

/* 0x00372680, 0x30 bytes, matching. */
char *func_00372680(int k)
{
    if (k >= 0x3)
        return 0;
    return g_0044D9F0[k];
}

/* 0x003726B0, 0x30 bytes, matching. */
char *func_003726B0(int k)
{
    if (k >= 0xA)
        return 0;
    return g_0044DA20[k];
}

/* 0x003726E0, 0x30 bytes, matching. */
char *func_003726E0(int k)
{
    if (k >= 0x2D)
        return 0;
    return g_0044E100[k];
}

/* 0x00372710, 0x30 bytes, matching. */
char *func_00372710(int k)
{
    if (k >= 0x2)
        return 0;
    return g_0044E1D8[k];
}

/* 0x00372780, 0x30 bytes, matching. */
char *func_00372780(int k)
{
    if (k >= 0x5)
        return 0;
    return g_004160F0[k];
}

/* 0x003728A0, 0x30 bytes, matching. */
char *func_003728A0(int k)
{
    if (k >= 0x6)
        return 0;
    return g_00416190[k];
}

/* 0x00372990, 0x30 bytes, matching. */
char *func_00372990(int k)
{
    if (k >= 0x15C)
        return 0;
    return g_004512D0[k];
}

/* 0x003729C0, 0x30 bytes, matching. */
char *func_003729C0(int k)
{
    if (k >= 0x2)
        return 0;
    return g_00451850[k];
}

/* 0x003727F0, 0x38 bytes, matching. */
char *func_003727F0(int k)
{
    if (k < 0 || k >= 10)
        return 0;
    return g_0044E460[k];
}

/* 0x00372B40, 0x3C bytes, matching. */
char *func_00372B40(int k)
{
    if (k < 0 || k >= 7)
        return g_004484C0;
    return g_004563F0[k];
}

/* 0x00372B80, 0x3C bytes, matching. */
char *func_00372B80(int k)
{
    if (k < 0 || k >= 5)
        return g_004484C0;
    return g_00456420[k];
}

/* 0x00372BC0, 0x3C bytes, matching. */
char *func_00372BC0(int k)
{
    if (k < 0 || k >= 5)
        return g_004484C0;
    return g_00456540[k];
}

/* 0x00372C00, 0x3C bytes, matching. */
char *func_00372C00(int k)
{
    if (k < 0 || k >= 32)
        return g_004484C0;
    return g_00456880[k];
}

/* 0x00372C40, 0x3C bytes, matching. */
char *func_00372C40(int k)
{
    if (k < 0 || k >= 2)
        return g_004484C0;
    return g_00456930[k];
}

/* 0x00372CF0, 0x3C bytes, matching. */
char *func_00372CF0(int k)
{
    if (k < 0 || k >= 12)
        return g_004484C0;
    return g_00457E10[k];
}

/* 0x00372D30, 0x3C bytes, matching. */
char *func_00372D30(int k)
{
    if (k < 0 || k >= 10)
        return g_004484C0;
    return g_00457EA0[k];
}

/* 0x00372D70, 0x3C bytes, matching. */
char *func_00372D70(int k)
{
    if (k < 0 || k > 1)
        return g_004484C0;
    return g_00457ED8[k];
}

/* 0x00370140, 0x70 bytes, matching. Every 50 frames, both sides' counters go up (0xFF at most). */
void func_00370140(void)
{
    u32 s;

    if ((*g_00669F9C) % 0x32 != 0)
        return;
    for (s = 0; s < 2; s++) {
        u32 v = func_0036FD70(s);

        if (v < 0xFF)
            func_0036FD30(s, v + 1);
    }
}

/* 0x003701B0, 0x24 bytes, matching. */
void func_003701B0(void)
{
    func_00370020();
    func_00370140();
}

/* 0x003710C0, 0x2C bytes, matching. */
void func_003710C0(void)
{
    func_003703A0();
    func_00370A00();
    func_00371030();
}

/* 0x00371230, 0x88 bytes, matching. Raises officer `o`'s value to `v`. */
void func_00371230(u32 o, int v)
{
    int ok = (int)o >= 0;

    if (ok)
        ok = (int)o < 0x19F;
    if (!ok)
        return;
    if (func_002F2840(o) == 0)
        return;
    func_002F46D0(o, v < func_002F4660(o) ? func_002F4660(o) : v);
}

/* 0x003712C0, 0x50 bytes, matching. */
void func_003712C0(int a, int b, int c, int v)
{
    if (b == a || c == a) {
        func_00371230(b, v);
        func_00371230(c, v);
    }
}

/* 0x00372200, 0x24 bytes, matching. */
int func_00372200(void)
{
    func_00371850();
    return func_00371F00();
}

/* 0x00372230, 0x1C bytes, matching. */
int func_00372230(void)
{
    return func_00372200();
}

/* 0x00372750, 0x2C bytes, matching. */
int func_00372750(int k)
{
    if (k >= 2)
        return 0;
    return g_0045D098[k];
}

/* 0x003728D0, 0xC0 bytes, matching. */
#ifdef SW2E_PC
int func_003728D0(u32 k, int v)
{
    /* the jump table at 0x0044F060 is a switch: value v of one of six int tables */
    static const u32 tabs[6] = { 0x004161B0, 0x004161E0, 0x00416240, 0x00416290, 0x004162C0, 0x0045D0A0 };

    if (k < 6)
        return *(int *)PS2_PTR(tabs[k] + v * 4);
    return 0;
}
#else
extern int g_004161B0[], g_004161E0[], g_00416240[], g_00416290[], g_004162C0[];
extern int g_0045D0A0[2];   /* (small data; longer in fact) */

int func_003728D0(u32 k, int v)
{
    /* the jump table at 0x0044F060 is a switch: value v of one of six int tables */
    switch (k) {
    case 0:
        return g_004161B0[v];
    case 1:
        return g_004161E0[v];
    case 2:
        return g_00416240[v];
    case 3:
        return g_00416290[v];
    case 4:
        return g_004162C0[v];
    case 5:
        return g_0045D0A0[v];
    }
    return 0;
}
#endif

/* 0x00373640, 0x64 bytes, matching. */
int func_00373640(void)
{
    if ((int)func_00327C00() >= 6) {
        switch ((*g_007B9980)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
            return 1;
        }
    }
    return 0;
}

/* 0x003736B0, 0x68 bytes, matching. */
int func_003736B0(void)
{
    if (func_00327C00() >= 6) {
        switch (*g_007B9980) {
        case 6:
        case 0xC:
        case 10:
            return 1;
        }
    }
    return 0;
}

/* 0x00373720, 0x68 bytes, matching. */
int func_00373720(void)
{
    if (func_00327C00() >= 6) {
        switch (*g_007B9980) {
        case 5:
        case 8:
        case 9:
            return 1;
        }
    }
    return 0;
}

/* 0x00373790, 0x10 bytes, matching. */
void func_00373790(int v)
{
    (*g_007B9982) = v != 0;
}

/* 0x003737A0, 0x40 bytes, matching. */
int func_003737A0(void)
{
    if (g_007B98A4[0] == 0x11)
        return 1;
    if (g_007B98A4[0] == 0xF)
        return 1;
    return g_007B98A4[0] == 0xD;
}

/* 0x00373A10, 0x60 bytes, matching. */
int func_00373A10(void)
{
    if (g_007B98A4[0] >= 0x13 && g_007B98A4[0] <= 0x19)
        return 1;
    if (g_007B98A4[0] == 6)
        return 1;
    if (g_007B98A4[0] == 8)
        return 1;
    return g_007B98A4[0] == 9;
}

/* 0x00373F60, 0x44 bytes, matching. */
void func_00373F60(void)
{
    if ((*g_007B9982) == 0) {
        func_003A92D0();
        func_003A80A0(0);
        func_003A7D90();
        func_003A9010(0);
    }
}

/* 0x00374E00, 0xC bytes, matching. */
u32 func_00374E00(void)
{
    return (*g_007B9980);
}

/* 0x00374E10, 0xC bytes, matching. */
int func_00374E10(void)
{
    return (*g_007B98B4);
}

/* 0x00375B90, 0x60 bytes, matching. The message window's answer (5: none open). */
int func_00375B90(void)
{
    u8 *b = (u8 *)g_007B99F0;
    int v;

    if (g_007B99F0[0] == 0)
        return 5;
    v = *(int *)(b + 12);
    if (v != 5 && v != 4)
        func_00374E20();
    return v;
}

/* 0x00375BF0, 0x14 bytes, matching. */
int func_00375BF0(void)
{
    return (*g_007B99F0) == 1;
}

/* 0x00375C10, 0xC bytes, matching. */
int func_00375C10(void)
{
    return (*g_007B99F8);
}

/* 0x00375CF0, 0x34 bytes, matching. */
void func_00375CF0(void)
{
    func_00375C20(0, PS2_ADDR(func_0030D7D0()), 0xD1, 0, -1);
}

/* 0x00375D30, 0x2C bytes, matching. */
void func_00375D30(int t)
{
    func_00375C20(0, t, 0xD1, 0, -1);
}

/* 0x00375D60, 0x2C bytes, matching. */
void func_00375D60(void)
{
    func_00375C20(0, 0, -1, 0, -1);
}

/* 0x003760C0, 0x20 bytes, matching. */
int func_003760C0(void)
{
    if (!g_0045D7C0)
        return -1;
    return *(int *)(g_0045D7C0 + 0x24);
}

/* 0x003760E0, 0x20 bytes, matching. */
int func_003760E0(void)
{
    if (!g_0045D7C0)
        return -1;
    return *(int *)(g_0045D7C0 + 0x28);
}

/* 0x003762C0, 0x24 bytes, matching. */
void func_003762C0(void)
{
    if (g_0045D7C0 != 0) {
        *(int *)(g_0045D7C0 + 0x44) = 3;
        *(int *)(g_0045D7C0 + 0x54) = 3;
    }
}

/* 0x00376490, 0x14 bytes, matching. */
void func_00376490(int a, int b)
{
    *(int *)(g_0045D7C0 + 4) = a;
    *(int *)(g_0045D7C0 + 0x10) = b;
}

/* Event results and province picks (parts of 0x00370020-0x00373A08). */

extern char *g_00456080[], *g_00454E60[];

/* Whether `f` is a force. */
static inline int is_force(int f)
{
    int ok = f >= 0;

    if (ok)
        ok = f < func_0030AB90();
    return ok;
}

/* 0x00370020, 0x114 bytes, matching. Sends the pending battle request (kinds 0-3) and marks it sent. */
void func_00370020(void)
{
    int k, g;

    if (func_0036FC90() == 0)
        return;
    k = func_0036FC60();
    g = func_0036FCD0();
    switch (k) {
    case 0:
        func_0035CD20(g);
        break;
    case 1:
        func_0035CD50(g);
        break;
    case 2:
        func_0035CD80(g);
        break;
    case 3: {
        int h = func_0036FD00();

        func_0035CDB0(g, h, func_0036FEF0(g, h));
        break;
    }
    }
    func_00338410(g * 0x68 / 0x68)[0x2B] |= 0x80;   /* (the original divides a record offset back) */
    func_0036FC20();
}

#pragma push
#pragma opt_propagation off
/* 0x003704C0, 0xA8 bytes, matching. Lists the provinces without an owner; their count. */
int func_003704C0(int *out)
{
    int p, n = 0;

    for (p = 0; p < func_0030AB90(); p++) {
        int f = func_0030AFF0(p);
        int ok = f >= 0 && f < func_0030AB90();

        if (!ok) {
            *out++ = p;
            n++;
        }
    }
    return n;
}
#pragma pop

/* 0x003707A0, 0x104 bytes. The first of provinces `list` with no free neighbour (else one at
 * random). */
int func_003707A0(int *list, int n)
{
    int j;
    int i;
    int q;
    int p;

    for (i = 0; i < n; i++) {
        p = list[i];
        for (j = 0; j < 6; j++) {
            q = func_0030AD20(p, j);
            if (is_force(q) && !is_force(func_0030AFF0(q)))
                break;
        }
        if (j == 6)
            return i;
    }
    return func_0030CB00(n);
}

/* 0x003708B0, 0xB4 bytes, matching. The first force of officers `list` passing func_0030C440 (else one at
 * random). */
int func_003708B0(int a, int *list, int n)
{
    int f, i;

    for (i = 0; i < n; i++) {
        int off;

        f = func_002F4080(list[i]);
        off = !(func_0030C440(a, f) != 0);
        if (!off)
            return f;
    }
    return func_002F4080(list[func_0030CB00(n)]);
}

/* 0x00370970, 0x84 bytes, matching. Whether an officer of `list` serves force `f`. */
int func_00370970(int *list, int n, int f)
{
    int i;
    int r = 0;

    for (i = 0; i < n; i++) {
        if (f == func_002F4080(list[i])) {
            r = 1;
            break;
        }
    }
    return r;
}

#pragma push
#pragma opt_propagation off
/* 0x00371030, 0x88 bytes, matching. Gives every officer a random temper (and a random province when
 * free). */
void func_00371030(void)
{
    int o;

    for (o = 0; o < 0x19F; o++) {
        if (func_002F2840(o) != 0) {
            func_002F5A10(o, func_0030CB00(4));
            if (func_002F3DC0(o) == 0)
                func_002F5BE0(o, func_0030CB00(0x19));
        }
    }
}
#pragma pop

/* 0x003717A0, 0xAC bytes, matching. The player force's officers (and the ruler's sworn pairs) start with
 * value 20. */
void func_003717A0(void)
{
    int o, r = func_00327820();

    for (o = 0; o < 0x19F; o++) {
        if (func_002F4080(o) == func_00327D50())
            func_00371230(o, 0x14);
    }
    func_003712C0(r, 0xD, 7, 0x14);
    func_003712C0(r, 0x11, 0xAF, 0x14);
    func_003712C0(r, 1, 0x16, 0x14);
}

/* 0x00373970, 0x98 bytes, matching. */
void func_00373970(int k, int a, int b)
{
    int p;

    if (k == 6) {
        p = 0;
    } else {
        int ok;

        p = func_00327D60();
        ok = p >= 0 && p < func_0030AB90();
        if (!ok)
            p = 0;
    }
    func_003737E0(k, a, b, p);
}

/* 0x00372A30, 0xF8 bytes, matching. The unification text `k` for ruler `o` (two versions by the ruler). */
char *func_00372A30(int k, int o)
{
    if (k >= 0x9D)
        return 0;
    if (o == 5 || o == 6 || o == 10 || o == 0xF || o == 0x15 || o == 0x17)
        return g_00456080[k];
    if (o >= 400 && o <= 0x19E && o - 400 >= 0 && func_0039E6C0(o - 400) == 1)
        return g_00456080[k];
    return g_00454E60[k];
}

/* Whether `o` is a custom officer number. */
static inline int custom_ok(int o)
{
    return o >= 400 && o < 0x19F;
}

/* 0x003703A0, 0x11C bytes, matching. Officers without a force (and not states 3 or 4) become free (state
 * 2), except unused custom officers (state 3). */
#pragma push
#pragma opt_propagation off
void func_003703A0(void)
{
    int o;

    for (o = 0; o < 0x19F; o++) {
        if (is_force(func_002F4080(o)) || func_002F3BB0(o) == 3 || func_002F3BB0(o) == 4)
            continue;
        if (custom_ok(o) && (func_0039E650(o - 400) == 0 || func_00327950() == 0)) {
            func_002F3B30(o, 3);
        } else {
            func_002F3B30(o, 2);
            func_002F3CF0(o, 0);
            func_002F3F70(o, 0x19);
        }
    }
}
#pragma pop

/* 0x003762F0, 0x78 bytes, matching. Copies the menu's wanted values (+0x30, +0x18, +0x34, +0x38)
 * into the current ones (+0x24, +0x14, +0x28, +0x2C). */
static void func_003762F0(void)
{
    if (*(int *)(g_0045D7C0 + 0x24) != *(int *)(g_0045D7C0 + 0x30)) {
        *(int *)(g_0045D7C0 + 0x24) = *(int *)(g_0045D7C0 + 0x30);
    }
    if (*(int *)(g_0045D7C0 + 0x14) != *(int *)(g_0045D7C0 + 0x18)) {
        *(int *)(g_0045D7C0 + 0x14) = *(int *)(g_0045D7C0 + 0x18);
    }
    if (*(int *)(g_0045D7C0 + 0x28) != *(int *)(g_0045D7C0 + 0x34)) {
        *(int *)(g_0045D7C0 + 0x28) = *(int *)(g_0045D7C0 + 0x34);
    }
    if (*(int *)(g_0045D7C0 + 0x2C) != *(int *)(g_0045D7C0 + 0x38)) {
        *(int *)(g_0045D7C0 + 0x2C) = *(int *)(g_0045D7C0 + 0x38);
    }
}

/* 0x00376370, 0xE0 bytes, matching. Steps a sliding box (+0 x offset, +8 state): 3 and 4 slide it out to
 * -0x160 by 0x46 a frame (then state 1 / 2), 2 slides it back in to 0 (then state 0, after
 * func_003762F0), 1 keeps it out, 0 in. */
static void func_00376370(u8 *p)
{
    int *b = (int *)p;

    switch (b[2]) {
    case 0:
        b[0] = 0;
        break;
    case 1:
        b[0] = -0x160;
        break;
    case 2:
        func_003762F0();
        b[0] = b[0] + 0x46;
        if (b[0] >= 0) {
            b[0] = 0;
            b[2] = 0;
        }
        break;
    case 3:
        b[0] = b[0] - 0x46;
        if (b[0] < -0x15F) {
            b[0] = -0x160;
            b[2] = 1;
        }
        break;
    case 4:
        b[0] = b[0] - 0x46;
        if (b[0] < -0x15F) {
            b[0] = -0x160;
            b[2] = 2;
        }
        break;
    }
}

/* 0x00376450, 0x34 bytes, matching. */
void func_00376450(void)
{
    if (g_0045D7C0 != 0) {
        func_00376370(g_0045D7C0 + 0x3C);
        func_00376370(g_0045D7C0 + 0x4C);
    }
}

#define MENU_W(i) (((int *)g_0045D7C0)[i])
#define MENU_PACK ((u8 *)PS2_PTR(MENU_W(0)))

/* 0x00375E00, 0x184 bytes, matching. Draws the current menu box (layer 2): its frame picture (+8) at
 * (+0x3C, +0x40), the title (+0x24) inside, the title's mark (+0x14 at +0x1C / +0x20), the
 * caption (+0x28) after the title (func_00375D90: its width) and the help picture (+0x2C) at
 * (+0x4C, +0x50) lower. */
void func_00375E00(void)
{
    int w = func_00375D90();

    if (g_0045D7C0 != 0 && MENU_W(2) >= 0) {
        func_001ABE40(MENU_PACK, MENU_W(2), MENU_W(0xF), MENU_W(0x10), 0, -1, -1, 0x80, 2, 0);
        if (MENU_W(9) >= 0) {
            func_001ABE40(MENU_PACK, MENU_W(9), MENU_W(0xF) + 0x10, MENU_W(0x10) + 0x10, 0, -1, -1, 0x80, 2, 0);
            if (MENU_W(5) >= 0)
                func_001ABE40(MENU_PACK, MENU_W(5), MENU_W(0xF) + MENU_W(7) + 0x10,
                              MENU_W(0x10) + MENU_W(8) + 0x10, 0, -1, -1, 0x80, 2, 0);
            if (MENU_W(10) >= 0) {
                func_001ABE40(MENU_PACK, MENU_W(10), MENU_W(0xF) + w, MENU_W(0x10) + 0x10, 0, -1, -1, 0x80, 2, 0);
                if (MENU_W(0xB) >= 0)
                    func_001ABE40(MENU_PACK, MENU_W(0xB), MENU_W(0x13) + 0x10, MENU_W(0x14) + 0x34, 0, -1, -1,
                                  0x80, 2, 0);
            }
        }
    }
}

#ifdef SW2E_PC
#define TITLE_W(i) (((int *)PS2_PTR(0x00459450))[i])
#else
extern int g_00459450[];
#define TITLE_W(i) (g_00459450[i])
#endif

/* 0x00375F90, 0x124 bytes, matching. Draws the current menu box: with +0x10 negative, the built-in frame
 * (func_00383270), title and caption (func_003832E0 / func_00383330, the caption placed by the
 * title's width at 0x00459450) and the help picture; else func_00375E00. */
void func_00375F90(void)
{
    if (g_0045D7C0 != 0) {
        if (MENU_W(4) >= 0) {
            func_00375E00();
        } else {
            func_00383270(MENU_W(0), MENU_W(0xF), MENU_W(0x10), 2);
            if (MENU_W(9) != -1)
                func_003832E0(MENU_W(0), MENU_W(0xF) + 0x10, MENU_W(0x10) + 0x10, MENU_W(9), 2);
            if (MENU_W(10) != -1 && MENU_W(9) >= 0 && MENU_W(9) < 0x2C)
                func_00383330(MENU_W(0), MENU_W(10), MENU_W(0xF) + TITLE_W(MENU_W(9)),
                              MENU_W(0x10) + 0x10, 0, 2);
            if (MENU_W(0xB) >= 0)
                func_001ABE40(MENU_PACK, MENU_W(0xB), MENU_W(0x13) + 0x10, MENU_W(0x14) + 0x34, 0, -1, -1,
                              0x80, 2, 0);
        }
    }
}

/* 0x00372270, 0x18 bytes, matching. Region `k`'s name in one scenario (table 0x00448CD0). */
char *func_00372270(int k)
{
    return g_00448CD0[k];
}

/* 0x00372290, 0x34 bytes, matching. Region `k`'s name in one scenario (table 0x00448D70, the empty text past 6). */
char *func_00372290(int k)
{
    if (k >= 6)
        return g_004484C8[0];
    return g_00448D70[k];
}

/* 0x003722D0, 0x34 bytes, matching. Region `k`'s name in one scenario (table 0x00448DC0, the empty text past 6). */
char *func_003722D0(int k)
{
    if (k >= 6)
        return g_004484C8[0];
    return g_00448DC0[k];
}

/* 0x00372310, 0x34 bytes, matching. Region `k`'s name in one scenario (table 0x00448DE0, the empty text past 8). */
char *func_00372310(int k)
{
    if (k >= 8)
        return g_004484C8[0];
    return g_00448DE0[k];
}

/* 0x00372350, 0x34 bytes, matching. Region `k`'s name in one scenario (table 0x00448E10, the empty text past 6). */
char *func_00372350(int k)
{
    if (k >= 6)
        return g_004484C8[0];
    return g_00448E10[k];
}

/* 0x00372390, 0x34 bytes, matching. Region `k`'s name in one scenario (table 0x00448E50, the empty text past 8). */
char *func_00372390(int k)
{
    if (k >= 8)
        return g_004484C8[0];
    return g_00448E50[k];
}

/* 0x003723D0, 0x34 bytes, matching. Region `k`'s name in one scenario (table 0x00448E80, the empty text past 6). */
char *func_003723D0(int k)
{
    if (k >= 6)
        return g_004484C8[0];
    return g_00448E80[k];
}
