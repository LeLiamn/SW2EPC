/*
 * emp_cmd_state.c - the Empire command state's small accessors between 0x0032E760 and
 * 0x0032EE08: the chosen officers (five slots at 0x007B5E50), the chosen provinces and
 * forces (gp 0x0045D004-0x0045D01C), the menus' open and close glue and the "same force
 * officers" checks. Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_CMD_STATE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#ifdef SW2E_PC
extern ps2ptr g_007B5E4C_a;
#define g_007B5E4C ((int *)PS2_PTR(g_007B5E4C_a))
#define g_007B5E4C_SET(v) (g_007B5E4C_a = PS2_ADDR(v))
#else
extern int *g_007B5E4C[];               /* (reached with lui) */
#define g_007B5E4C (g_007B5E4C[0])
#define g_007B5E4C_a (*(ps2ptr *)&g_007B5E4C)
#define g_007B5E4C_SET(v) (g_007B5E4C = (v))
#endif
#ifdef SW2E_PC
extern short g_007B5E44;
#else
extern short g_007B5E44[];
#define g_007B5E44 (g_007B5E44[0])
#endif
extern short g_007B5E46[];
extern int g_007B5E24[];
extern int g_007B5E50[5];
extern int g_0045D6FC;                   /* (small data) */
extern u32 g_0045D004;
extern int g_0045D010, g_0045D014, g_0045D018, g_0045D01C;

void func_0032F770(int a);

/* 0x0032E760, 0x20 bytes, matching. The officer under the list's cursor. */
int func_0032E760(void)
{
    return g_007B5E4C[g_007B5E44];
}

/* 0x0032E780, 0x10 bytes, matching. */
void func_0032E780(void)
{
    (*g_007B5E24) = 1;
}

/* 0x0032E790, 0xC bytes, matching. */
short func_0032E790(void)
{
    return (*g_007B5E46);
}

/* 0x0032E7A0, 0x8 bytes, matching. */
void func_0032E7A0(int v)
{
    g_0045D6FC = v;
}

/* 0x0032E7B0, 0x8 bytes, matching. */
int func_0032E7B0(void)
{
    return g_0045D6FC;
}

/* 0x0032E7C0, 0x34 bytes, matching. */
void func_0032E7C0(void)
{
    func_0032BAF0();
    func_003D3980();
    func_003D36D0();
    func_0032F770(-1);
}

/* 0x0032E800, 0x2C bytes, matching. */
void func_0032E800(void)
{
    func_003D3770();
    func_003D3A40();
    func_0032BB30();
}

/* 0x0032E830, 0x34 bytes, matching. */
void func_0032E830(void)
{
    func_0032BB10();
    func_003D39F0();
    func_003D3720();
    func_0032F770(-1);
}

/* 0x0032E870, 0x2C bytes, matching. */
void func_0032E870(void)
{
    func_003D3770();
    func_003D3A40();
    func_0032BB30();
}

/* 0x0032E8A0, 0x34 bytes, matching. */
void func_0032E8A0(int k, int o)
{
    if (k < 5 && o < 0x19F)
        g_007B5E50[k] = o;
}

/* 0x0032E8E0, 0x30 bytes, matching. */
int func_0032E8E0(int k)
{
    if (k >= 5)
        return 0;
    return g_007B5E50[k];
}

/* 0x0032E910, 0x3C bytes, matching. Chooses officer `o`. */
/* Whether `o` is a valid officer index (inlined). */
static inline int officer_valid(int o)
{
    return o >= 0 && o < 0x19F;
}

void func_0032E910(int o)
{
    if (officer_valid(o)) {
        g_0045D004 = o;
        func_0032E8A0(0, o);
    }
}

/* 0x0032E950, 0x8 bytes, matching. */
u32 func_0032E950(void)
{
    return g_0045D004;
}

/* Whether `p` is a valid force index (inlined). */
static inline int force_valid(int p)
{
    return p >= 0 && p < func_0030AB90();
}

/* 0x0032E960, 0x78 bytes, matching. Chooses province `p` (and its lord). */
void func_0032E960(int p)
{
    if (force_valid(p)) {
        int o;

        g_0045D010 = p;
        o = func_002F8F20(p);
        if (officer_valid(o))
            func_0032E8A0(0, o);
    }
}

/* 0x0032E9E0, 0x48 bytes, matching. */
void func_0032E9E0(int p)
{
    if (force_valid(p))
        g_0045D014 = p;
}

/* 0x0032EA30, 0x48 bytes, matching. */
void func_0032EA30(int p)
{
    if (force_valid(p))
        g_0045D018 = p;
}

/* 0x0032EA80, 0x18 bytes, matching. */
void func_0032EA80(int k)
{
    if (k < 5)
        g_0045D01C = k;
}

/* 0x0032EAA0, 0x8 bytes, matching. */
int func_0032EAA0(void)
{
    return g_0045D01C;
}

/* 0x0032EAB0, 0xC bytes, matching. */
void func_0032EAB0(int a, int *b, int *c)
{
    *b = 0;
    *c = 0;
}

/* 0x0032EAC0, 0x1C bytes, matching. */
int func_0032EAC0(void)
{
    return func_00327C70();
}

/* 0x0032EAE0, 0x1C bytes, matching. */
int func_0032EAE0(int f)
{
    return func_002F8CB0(f);
}

/* 0x0032EB00, 0x8 bytes, matching. */
int func_0032EB00(void)
{
    return 0;
}

/* 0x0032EB10, 0x24 bytes, matching. */
int func_0032EB10(void)
{
    return func_00327C00() != 10;
}

/* 0x0032EB40, 0x108 bytes, matching. Whether officers `a` and `b` serve the same force (`c`: `a` may be
 * `b`). */
int func_0032EB40(int a, int b, int c)
{
    if (!officer_valid(a))
        return 0;
    if (!officer_valid(b))
        return 0;
    if (func_002F2840(a) == 0)
        return 0;
    if (func_002F2840(b) == 0)
        return 0;
    if (func_002F3DC0(a) != 3)
        return 0;
    if (c == 0 && a == b)
        return 0;
    if (func_002F4080(a) != func_002F4080(b))
        return 0;
    return 1;
}

/* 0x0032EC50, 0xDC bytes, matching. Whether `a` serves with both `b` and `c`. */
/* The same test written with a result variable (inlined). */
static inline int officer_valid2(int o)
{
    int r = 0;

    if (o < 0)
        ;
    else if (o < 0x19F)
        r = 1;
    return r;
}

int func_0032EC50(int a, int b, int c, int d)
{
    if (!officer_valid(a))
        return 0;
    if (!officer_valid(b))
        return 0;
    if (!officer_valid2(c))
        return 0;
    if (func_0032EB40(a, b, d) == 0 || func_0032EB40(a, c, d) == 0)
        return 0;
    return 1;
}

/* 0x0032ED30, 0xD8 bytes, matching. Whether `a` serves with exactly one of `b` and `c`. */
int func_0032ED30(int a, int b, int c, int d)
{
    if (!officer_valid(a))
        return 0;
    if (func_0032EB40(a, b, d) != 0 && func_0032EB40(a, c, d) == 0)
        return 1;
    if (func_0032EB40(a, b, d) == 0 && func_0032EB40(a, c, d) != 0)
        return 1;
    return 0;
}

extern u8 g_00669D60[];
#ifdef SW2E_PC
extern ps2ptr g_0045D718_a;                  /* (small data) the six command values */
#define g_0045D718 ((int *)PS2_PTR(g_0045D718_a))
#define g_0045D718_SET(v) (g_0045D718_a = PS2_ADDR(v))
#else
extern int *g_0045D718;
#define g_0045D718_a (*(ps2ptr *)&g_0045D718)
#define g_0045D718_SET(v) (g_0045D718 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D71C_a;                   /* (small data) records of 0x3C bytes */
#define g_0045D71C ((u8 *)PS2_PTR(g_0045D71C_a))
#define g_0045D71C_SET(v) (g_0045D71C_a = PS2_ADDR(v))
#else
extern u8 *g_0045D71C;
#define g_0045D71C_a (*(ps2ptr *)&g_0045D71C)
#define g_0045D71C_SET(v) (g_0045D71C = (v))
#endif
extern int (*g_00414EF0[6])(void);
extern int g_00414EA0[0x12];

/* 0x0032EE10, 0x9C bytes, matching. Whether officer `o` is the lord of a force still in the game. */
int func_0032EE10(int o)
{
    int f = func_002F4080(o);

    if (!force_valid(f))
        return 0;
    if (func_002F8CB0(f) == 0)
        return 0;
    if (func_0032EAE0(f) == 0)
        return 0;
    return o == (int)func_002F8F20(f);
}

/* 0x0032EEB0, 0x1C bytes, matching. */
int func_0032EEB0(void)
{
    return func_00327820();
}

/* 0x0032EED0, 0x44 bytes, matching. The player's officer when in the battle (0x19F: none). */
u32 func_0032EED0(void)
{
    if (func_0030D370() == 0 || func_0036B280(0) == 0)
        return 0x19F;
    return *(u32 *)(g_00669D60 + 0x88);
}

/* 0x0032EF20, 0x1C bytes, matching. */
int func_0032EF20(void)
{
    return func_0032E8E0(0);
}

/* 0x0032EF40, 0x1C bytes, matching. */
int func_0032EF40(void)
{
    return func_0032E8E0(1);
}

/* 0x0032EF60, 0x1C bytes, matching. */
int func_0032EF60(void)
{
    return func_0032E8E0(2);
}

/* 0x0032EF80, 0x1C bytes, matching. */
int func_0032EF80(void)
{
    return func_0032E8E0(3);
}

/* 0x0032EFA0, 0x1C bytes, matching. */
int func_0032EFA0(void)
{
    return func_0032E8E0(4);
}

void func_0011ED38(void *to, int value, int size);   /* memset (libc) */

/* 0x0032EFC0, 0x78 bytes, matching. Fills the six command values. */
void func_0032EFC0(void)
{
    int unused[6];   /* an unused local the original clears */
    int k;

    func_0011ED38(unused, 0, sizeof(unused));
    for (k = 0; k < 6; k++)
        g_0045D718[k] = g_00414EF0[k]();
}

/* 0x0032F040, 0x18 bytes, matching. */
u8 *func_0032F040(int k)
{
    return g_0045D71C + k * 0x3C;
}

/* 0x0032F090, 0xAC bytes, matching. The special stage of scenario kind `k` (0: none). */
int func_0032F090(int k)
{
    switch (k) {
    case 0xC:
    case 0xD:
    case 0xE:
        return func_00334720() - 0x1E;
    case 0x10:
    case 0x11:
    case 0x12:
        return 10;
    case 0x14:
        return func_003C1850() != 0 ? 0xD : 0xB;
    case 0x15:
        return 0xC;
    case 0x16:
        return 0xD;
    case 0x17:
        return 0xE;
    case 0x18:
        return 0xF;
    case 0x19:
        return 0x10;
    case 0x1A:
        return 0x11;
    default:
        return 0;
    }
}

/* 0x0032F140, 0x30 bytes, matching. */
int func_0032F140(int k)
{
    if (k >= 0x12)
        return 0x11;
    return g_00414EA0[k];
}

/* 0x0032F060, 0x24 bytes, matching. */
int func_0032F060(int k)
{
    return func_0032F140(func_0032F090(k));
}

/* 0x0032F170, 0x30 bytes, matching. */
int func_0032F170(int a, int i)
{
    return *(int *)(func_0032F040(a) + i * 4);
}

/* 0x0032F1A0, 0x30 bytes, matching. */
int func_0032F1A0(int a, int i)
{
    return ((int *)(func_0032F040(a) + 0x20))[i];
}

/* ---- The command state's buffers, text helpers and Empire flags (parts of 0x0032F1D0-
 * 0x0032FF64). ---- */

#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];                /* (reached with lui) */
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern int (*g_00447AD0[0x18])(void), (*g_00447BB0[0x8D])(void);
#ifdef SW2E_PC
extern ps2ptr g_0045D710_a;      /* (small data) */
#define g_0045D710 ((u8 *)PS2_PTR(g_0045D710_a))
#define g_0045D710_SET(v) (g_0045D710_a = PS2_ADDR(v))
#else
extern u8 *g_0045D710;
#define g_0045D710_a (*(ps2ptr *)&g_0045D710)
#define g_0045D710_SET(v) (g_0045D710 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D714_a;      /* (small data) */
#define g_0045D714 ((u8 *)PS2_PTR(g_0045D714_a))
#define g_0045D714_SET(v) (g_0045D714_a = PS2_ADDR(v))
#else
extern u8 *g_0045D714;
#define g_0045D714_a (*(ps2ptr *)&g_0045D714)
#define g_0045D714_SET(v) (g_0045D714 = (v))
#endif
extern int g_0045D700, g_0045D704, g_0045D708, g_0045D70C;
extern u32 g_0045D000, g_0045D008, g_0045D00C;
extern int g_0045D020, g_0045D720, g_0045D724, g_0045D728, g_0045D72C, g_0045D730, g_0045D738;
extern char g_00447B50[];
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */

#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

u32 func_00120A40(const char *s);

/* Officer kinds folded into their group's kind. */
static inline int kind_fold(int k)
{
    if (k <= 0x19)
        return k;
    if (k >= 0x3E && k < 0x49)
        return 0x26;
    if (k >= 0x49 && k < 0x54)
        return 0x2A;
    if (k >= 0x54 && k < 0x5D)
        return 0x20;
    if (k >= 0x5D && k < 0x68)
        return 0x21;
    return k;
}

/* 0x0032F1D0, 0xC4 bytes, matching. A weapon kind's model group. */
int func_0032F1D0(int k)
{
    k = kind_fold(k);
    switch (k) {
    default:
        return k;
    case 0x68:
        return 0x26;
    case 0x69:
        return 0x2A;
    }
}

/* 0x0032F2A0, 0x3C bytes, matching. Officer `o`'s one. */
int func_0032F2A0(int o)
{
    u8 *r = o * 0x2C + g_005BA6A0;

    return func_0032F1D0(r[7]);
}

/* 0x0032F3D0, 0x4C bytes, matching. */
int func_0032F3D0(u32 k)
{
    /* the jump table at 0x00447AD0: a switch */
    switch (k) {
    case 4:
    case 5:
    case 6:
    case 10:
    case 11:
    case 14:
    case 15:
        return 0;
    case 0:
    case 1:
    case 2:
    case 3:
    case 9:
    case 16:
    case 21:
    case 22:
    case 23:
        return 1;
    case 7:
    case 8:
    case 12:
    case 13:
    case 17:
    case 18:
    case 19:
    case 20:
        return 2;
    }
    return 0;
}

/* 0x0032F530, 0x64 bytes, matching. */
void func_0032F530(void)
{
    if (g_0045D710 != 0) {
        func_00102EC0(g_0045D710);
        g_0045D710_SET(0);
    }
    if (g_0045D714 != 0) {
        func_00102EC0(g_0045D714);
        g_0045D714_SET(0);
    }
    if (g_0045D718 != 0) {
        func_00102EC0((unsigned char *)(g_0045D718));
        g_0045D718_SET(0);
    }
    g_0045D70C = 0;
    g_0045D708 = 0;
}

/* 0x0032F5A0, 0xA0 bytes, matching. */
void func_0032F5A0(void)
{
    g_0045D718_SET((int *)(func_00102DB0(0x10, 0x18)));
    g_0045D714_SET(func_00102DB0(0x10, 600));
    g_0045D710_SET(func_00102DB0(0x10, 0x240));
    g_007B5E50[0] = 0;
    g_007B5E50[1] = 0;
    g_0045D000 = 0x19F;
    g_007B5E50[2] = 0;
    g_0045D004 = 0x19F;
    g_007B5E50[3] = 0;
    g_0045D008 = 0x19F;
    g_007B5E50[4] = 0;
    g_0045D00C = 0x19F;
    g_0045D010 = 0x19;
    g_0045D014 = 0x19;
    g_0045D018 = 0x19;
    g_0045D01C = 5;
    g_0045D70C = 0;
    g_0045D708 = 0;
}

/* 0x0032F640, 0x2C bytes, matching. */
void func_0032F640(void)
{
    if (g_0045D71C != 0) {
        func_00102EC0(g_0045D71C);
        g_0045D71C_SET(0);
    }
}

/* 0x0032F670, 0x48 bytes, matching. */
void func_0032F670(void)
{
    g_0045D71C_SET(func_001026D0(1, 0xAB, 0, 1, 0, 0, g_00447B50, 0x499));
    func_00102960(1);
}

/* 0x0032F6C0, 0xA4 bytes, matching. Copies a text, dropping the "\n" escapes (the original tests
 * the backslash twice). */
void func_0032F6C0(char *d, char *s)
{
    u32 n, k;
    int nl;

    n = func_00120A40(s);
    k = 0;
    if (n != 0) {
        do {
            u8 *p = (u8 *)s;

            nl = 0;
            if (*p == 0x5C) {
                if (*p++ == 0x5C && *p == 'n') {
                    nl = 1;
                    s = (char *)p;
                }
            }
            if (!nl)
                d[k++] = *(u8 *)s;
            s++;
        } while (k < n);
    }
    d[k] = 0;
}

/* 0x0032F770, 0x8 bytes, matching. */
void func_0032F770(int v)
{
    g_0045D704 = v;
}

/* 0x0032F780, 0x8 bytes, matching. */
int func_0032F780(void)
{
    return g_0045D704;
}

/* 0x0032F790, 0x38 bytes, matching. */
void func_0032F790(void)
{
    g_0045D700 = RANDOM() % 100;
}

/* 0x0032F950, 0x14C bytes, matching. */
int func_0032F950(u32 k)
{
    /* the jump table at 0x00447BB0: a switch */
    switch (k) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 2;
    case 4:
    case 5:
    case 6:
    case 7:
        return 6;
    case 8:
    case 9:
    case 10:
    case 11:
        return 10;
    case 12:
    case 13:
    case 14:
    case 15:
        return 14;
    case 16:
    case 17:
    case 18:
    case 19:
        return 18;
    case 20:
    case 21:
    case 22:
    case 23:
        return 22;
    case 24:
    case 25:
    case 26:
    case 27:
        return 26;
    case 28:
    case 29:
    case 30:
    case 31:
        return 30;
    case 32:
    case 33:
    case 34:
    case 35:
        return 34;
    case 36:
    case 37:
    case 38:
    case 39:
        return 38;
    case 40:
    case 41:
    case 42:
    case 43:
        return 42;
    case 44:
    case 45:
    case 46:
    case 47:
        return 46;
    case 48:
    case 49:
    case 50:
    case 51:
        return 50;
    case 52:
    case 53:
    case 54:
    case 55:
        return 54;
    case 56:
    case 57:
    case 58:
    case 59:
        return 58;
    case 60:
    case 61:
    case 62:
    case 63:
        return 62;
    case 64:
    case 65:
    case 66:
    case 67:
        return 66;
    case 68:
    case 69:
    case 70:
    case 71:
        return 70;
    case 72:
    case 73:
    case 74:
    case 75:
        return 74;
    case 76:
    case 77:
    case 78:
    case 79:
        return 78;
    case 80:
    case 81:
    case 82:
    case 83:
        return 82;
    case 84:
    case 85:
    case 86:
    case 87:
        return 86;
    case 88:
    case 89:
    case 90:
    case 91:
        return 90;
    case 92:
    case 93:
    case 94:
    case 95:
        return 94;
    case 96:
    case 97:
    case 98:
    case 99:
        return 98;
    case 100:
    case 101:
    case 102:
    case 103:
        return 102;
    case 104:
    case 105:
    case 106:
    case 107:
        return 106;
    case 108:
    case 109:
    case 110:
    case 111:
        return 110;
    case 112:
    case 113:
    case 114:
    case 115:
        return 114;
    case 116:
    case 117:
    case 118:
    case 119:
        return 118;
    case 120:
        return 106;
    case 121:
    case 122:
    case 123:
    case 124:
        return 123;
    case 129:
    case 130:
    case 131:
    case 132:
        return 131;
    case 133:
    case 134:
    case 135:
    case 136:
        return 106;
    case 137:
    case 138:
    case 139:
    case 140:
        return 110;
    case 125:
    case 126:
    case 127:
    case 128:
        break;
    }
    return k;
}

/* 0x0032FEB0, 0x38 bytes, matching. */
void func_0032FEB0(void)
{
    g_0045D020 = -1;
    g_0045D720 = 0;
    g_0045D724 = 0;
    g_0045D728 = 0;
    g_0045D72C = 0;
    g_0045D730 = 0;
    g_0045D738 = 0;
    func_003C0770();
}

/* 0x0032FEF0, 0x8 bytes, matching. */
void func_0032FEF0(int v)
{
    g_0045D720 = v;
}

/* 0x0032FF00, 0x8 bytes, matching. */
int func_0032FF00(void)
{
    return g_0045D720;
}

/* 0x0032FF10, 0x8 bytes, matching. */
void func_0032FF10(int v)
{
    g_0045D724 = v;
}

/* 0x0032FF20, 0x8 bytes, matching. */
int func_0032FF20(void)
{
    return g_0045D724;
}

/* 0x0032FF30, 0x38 bytes, matching. The Empire screens' music and sounds back on. */
void func_0032FF30(void)
{
    func_0017E0C0(g_00669D60[0x52], 0xF);
    func_0017DEA0(0x1E);
    func_0023B3C0(1, 0);
}

/* 0x0032F420, 0x10C bytes, matching. The officer for speaker code v: -1 stays -1, 0-5 are the command's
 * six people (func_0032EEB0 ... func_0032EFA0, as record numbers), other values index the six
 * command values (0x0045D718); 0x19F (nobody) becomes 0x2C. Past 5: 0x19F. */
int func_0032F420(int v)
{
    int r = 0x19F;

    if (v == -1)
        return v;
    if (v < 6) {
        switch ((u32)v) {
        case 0: r = (int)func_002F27D0((u32)func_0032EEB0()); break;
        case 1: r = (int)func_002F27D0((u32)func_0032EF20()); break;
        case 2: r = (int)func_002F27D0((u32)func_0032EF40()); break;
        case 3: r = (int)func_002F27D0((u32)func_0032EF60()); break;
        case 4: r = (int)func_002F27D0((u32)func_0032EF80()); break;
        case 5: r = (int)func_002F27D0((u32)func_0032EFA0()); break;
        default: r = g_0045D718[v]; break;
        }
        if (r == 0x19F)
            r = 0x2C;
    }
    return r;
}
