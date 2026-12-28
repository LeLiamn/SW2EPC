/*
 * sc_ubase.c - scenario units and bases (original source file sc_ubase.c: its name is passed to
 * the file loader at 0x0019A7B0, where it opens LINKDATA entry 0x33, the officer table).
 * Written so far: 0x0019A7B0-0x001A2968. The file
 * holds the officer table, the players' stats, levels, skills learnt in battle, weapons found,
 * the horses, the settings (0x00669D60, 0x25310 bytes) and the save image (0x005D30D0).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Officer ids: below 0x2D3 the named officers (names table at 0x0042C730), 0x2D3-0x2F0 the
 * created officers (two per slot), 0x2F1-0x2F8 the items' wearers; 0x2D2 stands for the player.
 */

#ifndef SW2E_PC
/* The original callers here pass the size last (same registers: a0, a1 then f12). */
#define SW2E_OWN_PROTO_func_002F4820   /* 0x0019C170 passes a full word level */
void func_002F4820(unsigned int, int, int);
#define SW2E_OWN_PROTO_func_001AA320
int func_001AA320(unsigned char *font, unsigned int c, float size);
#define TEXT_WIDTH(size, font, c) func_001AA320(font, c, size)
/* The original caller here (0x0019CD70) passes the new level as a byte. */
#define SW2E_OWN_PROTO_func_001F9AC0
void func_001F9AC0(int, unsigned char, int, int);
#else
#define TEXT_WIDTH(size, font, c) func_001AA320(size, font, c)
#endif
#define SW2E_FILE_SC_UBASE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

extern u8 g_004053F0[];                  /* the names' font */
#ifdef SW2E_PC
extern ps2ptr g_005BA69C_a;                   /* the officer table's file */
#define g_005BA69C ((u8 *)PS2_PTR(g_005BA69C_a))
#define g_005BA69C_SET(v) (g_005BA69C_a = PS2_ADDR(v))
#else
extern u8 *g_005BA69C[];
#define g_005BA69C (g_005BA69C[0])
#define g_005BA69C_a (*(ps2ptr *)&g_005BA69C)
#define g_005BA69C_SET(v) (g_005BA69C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;                   /* the officer table (0x2C bytes each, from +4) */
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7C4_a;                  /* +0: the number of 0x20-byte unit records */
#define g_005BA7C4 ((u32 *)PS2_PTR(g_005BA7C4_a))
#define g_005BA7C4_SET(v) (g_005BA7C4_a = PS2_ADDR(v))
#else
extern u32 *g_005BA7C4[];
#define g_005BA7C4 (g_005BA7C4[0])
#define g_005BA7C4_a (*(ps2ptr *)&g_005BA7C4)
#define g_005BA7C4_SET(v) (g_005BA7C4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA7C8_a;                   /* the unit records */
#define g_005BA7C8 ((u8 *)PS2_PTR(g_005BA7C8_a))
#define g_005BA7C8_SET(v) (g_005BA7C8_a = PS2_ADDR(v))
#else
extern u8 *g_005BA7C8[];
#define g_005BA7C8 (g_005BA7C8[0])
#define g_005BA7C8_a (*(ps2ptr *)&g_005BA7C8)
#define g_005BA7C8_SET(v) (g_005BA7C8 = (v))
#endif
extern u32 g_00669DB8[4];                /* (settings) +0: the game mode */
extern const char g_00425688[];          /* "sc_ubase.c" */
extern const char g_00425740[];          /* "" */
extern const char g_00425748[];          /* the "name (title)" format */
extern const char *g_0042C730[0x2D3];    /* the named officers' names */
extern const char *g_0042EE20[];         /* the troop kinds' names (6 per kind) */
extern float g_00424EC0[8];              /* the eight facing angles */
extern float g_004256A0[12], g_004256D0[12];   /* offsets around a unit (sides, ahead) */
extern int g_00425700[8], g_00425720[8]; /* the eight directions (x, z) */
extern u8 g_00428138[];

void func_00120928(char *to, const char *from);
void func_001204B0(char *to, const char *format, ...);
void vu0_sincos(float a, float *s, float *c);    /* VU0 micro subroutine 0x20 */
u8 *func_0019FBC0(int item);

/* 0x0019A7B0, 0x50 bytes, matching. Loads the officer table (LINKDATA entry 0x33). */
void func_0019A7B0(void)
{
    u8 *f = func_001026D0(1, 0x33, 0, 1, 0, 0, g_00425688, 0xF5);

    g_005BA69C_SET(f);
    g_005BA6A0_SET(f + 4);
}

/* Puts map coordinate `v` (in 100ths) at `to`, kept within 0-0x63F. */
static inline void put_coord(short *to, short v)
{
    *to = (v > 0x63F ? 0x63F : v) > 0 ? (v > 0x63F ? 0x63F : v) : 0;
}

/* Puts map coordinate `f` (in 100ths) at `to`. */
static inline void put_point(short *to, float *f)
{
    short v = (short)(*f / 100.0f);

    put_coord(to, v);
}

/* The cell of point `p`. */
static inline void cell_of(u8 *c, float *p)
{
    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
}

/* Whether the point `p` (cell `cell`) can be stood on and reached from cell `from`. */
#define CAN_PLACE(p, cell, from) \
    (cell_of(cell, p), func_0018C0E0(p) != 0) && func_0018C2A0(p) != 0 \
        && func_00215480(PS2_ADDR(cell)) == 0 \
        && (u16)func_0018F6F0((unsigned short *)(from), (unsigned short *)(cell), 0) != 0xFFF

/* 0x0019A800, 0x588 bytes, matching. Places unit `u` (+0xE its facing) at spot `k` around the point
 * (x, z) x 100: the spot itself if it can be stood on and reached, else the first good one of
 * five rings of eight directions (in a random order). Its point goes to +2 / +4. Whether one was
 * found. */
int func_0019A800(u8 *u, int k, int x, int z)
{
    u8 cell[2];
    float p[2];
    u8 from[2];
    float at[2];
    float s, c;
    int i, j;
    int r1, r2;

    at[0] = (float)x * 100.0f;
    at[1] = (float)z * 100.0f;
    cell_of(from, at);
    f_sincos(g_00424EC0[u[0xE]], &s, &c);
    {
        float ax = g_004256A0[k], az = g_004256D0[k];

        p[0] = at[0] + 1000.0f * (s * az + c * ax);
        p[1] = at[1] + 1000.0f * (c * az - s * ax);
    }
    if (CAN_PLACE(p, cell, from)) {
        put_point((short *)(u + 2), &p[0]);
        put_point((short *)(u + 4), &p[1]);
        return 1;
    }
    r1 = RANDOM() % 5;
    for (i = 0; i < 5; i++) {
        int ring = (r1 + i) % 5;

        r2 = RANDOM() & 7;
        for (j = 0; j < 8; j++) {
            int d = (r2 + j) % 8;

            p[0] = at[0] + (float)(ring * g_00425700[d] * 1000);
            p[1] = at[1] + (float)(ring * g_00425720[d] * 1000);
            if (CAN_PLACE(p, cell, from)) {
                put_point((short *)(u + 2), &p[0]);
                put_point((short *)(u + 4), &p[1]);
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0019AD90, 0x80 bytes, matching. Loads the unit records from `p`; returns the end. */
u8 *func_0019AD90(u8 *p)
{
#ifdef SW2E_PC
    u32 n = *g_005BA7C4, k;
    u8 *r = g_005BA7C8;
#else
    u32 **b = (u32 **)&g_005BA7C4;
    u32 n = *b[0], k;
    u8 *r = (u8 *)b[1];
#endif

    for (k = 0; k < n; k++, p += 0x20, r += 0x20)
        func_00118AC0((unsigned int *)(r), (u8 *)p, 0x20);
    return p;
}

/* 0x0019AE10, 0x80 bytes, matching. Saves them to `p`; returns the end. */
u8 *func_0019AE10(u8 *p)
{
#ifdef SW2E_PC
    u32 n = *g_005BA7C4, k;
    u8 *r = g_005BA7C8;
#else
    u32 **b = (u32 **)&g_005BA7C4;
    u32 n = *b[0], k;
    u8 *r = (u8 *)b[1];
#endif

    for (k = 0; k < n; k++, p += 0x20, r += 0x20)
        func_00118AC0((unsigned int *)(p), r, 0x20);
    return p;
}

/* 0x0019AE90, 0x60 bytes, matching. The title shown for title `t` (0x2D2, the player's: 0x17, or 0x18
 * outside mode 1 when func_00328230 says no). */
u32 func_0019AE90(u32 t)
{
    if (t == 0x2D2) {
        if (g_00669DB8[0] == 1)
            return 0x17;
        if (func_00328230() != 0)
            return 0x17;
        return 0x18;
    }
    return t;
}

/* 0x0019AEF0, 0x20 bytes, matching. The same, always 0x17. */
static u32 func_0019AEF0(u32 t)
{
    if (t != 0x2D2)
        goto out;
    return 0x17;
out:
    return t;
}

/* 0x0019AF10, 0xB4 bytes, matching. Width at size `size` of name `n` with title `t` (when they differ,
 * both and a gap). */
int func_0019AF10(float size, u32 t, u32 n)
{
    u8 *f = g_004053F0;
    int w;

    t = func_0019AE90(t);
    w = TEXT_WIDTH(size, f, t);
    if (t != n) {
        int x = TEXT_WIDTH(size, f, n);

        w += x + (int)(size * 8.0f / 20.0f);
    }
    return w + 1;
}

/* 0x0019AFD0, 0xE8 bytes, matching. Officer `id`'s name ("" for created officers and horses when
 * `blank`). */
const char *func_0019AFD0(u32 id, int blank)
{
    if (id < 0x2D3)
        return g_0042C730[id];
    if (id < 0x2F1) {
        u32 k = id - 0x2D3;
        int even = (k & 1) == 0;
        u32 i = k >> 1;

        if (blank == 0) {
            if (even)
                return (const char *)func_0039E680(i);
            return (const char *)func_0039E6A0(i);
        }
        return g_00425740;
    }
    if (id < 0x2F9) {
        u8 *h = func_0019FBC0(((int)id - 0x2F1) / 2);

        if (blank == 0)
            return (const char *)(h + 0x13);
        return g_00425740;
    }
    return g_00425740;
}

/* 0x0019B0C0, 0x1C bytes, matching. */
const char *func_0019B0C0(u32 id)
{
    return func_0019AFD0(id, 0);
}

/* 0x0019B0E0, 0x48 bytes, matching. Copies title `t`'s name to `out`. */
char *func_0019B0E0(char *out, u32 t)
{
    t = func_0019AE90(t);
    func_00120928(out, func_0019AFD0(t, 0));
    return out;
}

/* 0x0019B130, 0x3C bytes, matching. Copies officer `id`'s name to `out`. */
char *func_0019B130(char *out, u32 id)
{
    func_00120928(out, func_0019AFD0(id, 0));
    return out;
}

/* 0x0019B170, 0x8C bytes, matching. Writes name `n` with title `t` ("name (title)" when they differ). */
char *func_0019B170(char *out, u32 t, u32 n)
{
    t = func_0019AE90(t);
    func_00120928(out, func_0019AFD0(n, 0));
    if (t != n)
        func_001204B0(out, g_00425748, out, func_0019AFD0(t, 0));
    return out;
}

/* 0x0019B200, 0x38 bytes, matching. The same with the player's title as 0x17. */
char *func_0019B200(char *out, u32 t, u32 n)
{
    func_0019B170(out, func_0019AEF0(t), n);
    return out;
}

/* 0x0019B240, 0x38 bytes, matching. */
char *func_0019B240(char *out, u32 t)
{
    func_0019B0E0(out, func_0019AEF0(t));
    return out;
}

/* 0x0019B280, 0x58 bytes, matching. Officer `id`'s name and title (from its table record). */
char *func_0019B280(char *out, u32 id)
{
    u16 *r = (u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0)) + func_002F27D0(id) * 0x2C);

    return func_0019B170(out, r[0], r[1]);
}

/* 0x0019B2E0, 0x58 bytes, matching. The same with the player's title as 0x17. */
void func_0019B2E0(char *out, u32 id)
{
    u16 *r = (u16 *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0)) + func_002F27D0(id) * 0x2C);

    func_0019B200(out, r[0], r[1]);
}

/* 0x0019B340, 0xC8 bytes, matching. The name of officer `id`'s troop kind (0 outside 0-0x19):
 * entry kind * 6 + level / 10 (func_002F41E0), or the 6th name for level 0x13. */
const char *func_0019B340(int id)
{
    u8 i, t;

    if (id >= 0 && id <= 0x19)
        id = func_0019A5A0(func_002F27D0(id));
    else
        id = 0;
    t = func_002F41E0(id);
    if (t == 0x13)
        i = id * 6 + 5;
    else
        i = id * 6 + t / 10;
    return g_0042EE20[i & 0xFF];
}

extern u8 g_00426620[];
typedef struct { u8 b[20]; } Bonus20;         /* a bonus record (copied whole) */
typedef struct { u8 pad[0x1B18]; u8 t[0x100]; } KindTwoTable;   /* g_00428138 = +0x1B18 */

/* 0x0019B410, 0xC8 bytes, matching. Sum of the bonuses of kind `kind` in record func_0035DEC0(a,
 * func_002F5730()) (eight kinds at +2 and values at +10; kind 2 adds the table's value for
 * byte 0). */
short func_0019B410(u32 a, u32 kind)
{
    Bonus20 rec;
    short sum;
    int k;

    rec = *(Bonus20 *)func_0035DEC0(a, (u8)func_002F5730(a));
    sum = 0;
    for (k = 0; k < 8; k++) {
        if (kind == rec.b[2 + k])
            sum += rec.b[10 + k];
    }
    if (kind == 2)
        sum += ((KindTwoTable *)g_00426620)->t[rec.b[0]];     /* g_00428138[rec.b[0]] */
    return sum;
}

/* 0x0019B4E0, 0x8 bytes, matching. */
int func_0019B4E0(int a, int b)
{
    return 0;
}

extern u8 g_00669D60[];                  /* the settings (per player 0x48 bytes from +0x88) */
extern u8 g_006A3A30[][0xC0];            /* the battle officers (game state +0x100C0) */
extern u8 g_004281C7[], g_00428207[], g_0042825F[], g_00428267[];   /* skill bonuses per level */
extern u8 g_00693970[];                  /* the game state (officers at +0x100C0) */

int func_001A2070(u32 id);
int func_001A2120(u32 id);
int func_001A21D0(u32 id);
int func_001A2270(u32 id);
int func_001A2310(u32 id);
int func_001A23B0(u32 id);
int func_001A2450(u32 id);
int func_001A24F0(u32 id);

/* Player `p`'s settings word at `off`. */
#define PSET(p, off) (*(u32 *)(g_00669D60 + (p) * 0x48 + (off)))

#ifdef SW2E_PC
#define BOOL_NZ(v) ((v) == 0 ? 0 : 1)
#else
#define BOOL_NZ(v) ((int)((v) == 0 ? (void *)0 : (void *)1))   /* (set by branches) */
#endif

/* The players' values in the officer table: written while the record is open (bit 31). */
typedef struct {
    u8 pad_0[9];
    u8 weapon;               /* +0x09 */
    u8 pad_a[2];
    short life, musou, attack, defence, mounted, speed, jump, luck;   /* +0x0C-+0x1A */
    u8 pad_1c[0xC];
    u32 bits;                /* +0x28 */
} OffStat;
#define KEEP_IN(v, top) (((v) > (top) ? (top) : (v)) > 1 ? ((v) > (top) ? (top) : (v)) : 1)
#define STAT_SETTER(name, field, top) \
    static inline void name(OffStat *r, short v) \
    { \
        if (r->bits & 0x80000000) \
            r->field = KEEP_IN(v, top); \
    }
STAT_SETTER(stat_life, life, 0x1CC)
STAT_SETTER(stat_musou, musou, 0x1CC)
STAT_SETTER(stat_attack, attack, 400)
STAT_SETTER(stat_defence, defence, 350)
STAT_SETTER(stat_mounted, mounted, 350)
STAT_SETTER(stat_speed, speed, 350)
STAT_SETTER(stat_jump, jump, 350)
STAT_SETTER(stat_luck, luck, 350)

typedef struct { u8 b[20]; } Rec20;

static inline void put_1000(short *to, short v)
{
    *to = KEEP_IN(v, 1000);
}
static inline void put_350(short *to, short v)
{
    *to = KEEP_IN(v, 350);
}

/* `v` / 10 kept within 1-24. */
static inline float speed_of(short v)
{
    float f = 0.1f;
    float w = (float)v;

    f = f * w;
    f = f_min(f, 24.0f);
    return f_max(f, 1.0f);
}

/* 0x0019B4F0, 0x89C bytes, matching. Player `p`'s officer stats: life, musou, attack, defence, two
 * speeds, two more (into its officer table record 0x24E + p, +0xC-+0x1A, and with `battle`
 * into its battle officer), its weapon and a gauge value (its settings +0x3C). */
void func_0019B4F0(int p, int battle)
{
    short *b = (short *)(g_00693970 + BOOL_NZ(p) * 0xC0 + 0x100C0 + 0x80);
    u8 *set = g_00669D60 + p * 0x48;
    u32 id = *(u32 *)(set + 0x88);
    OffStat *r = (OffStat *)(g_005BA6A0 + (p + 0x24E) * 0x2C);
    Rec20 rec;
    short v;
    u32 m;
    int step;

    r->bits |= 0x80000000;
    v = func_001A2070(id);
    stat_life(r, v);
    if (battle != 0)
        b[0] = v;

    m = func_002F5E80(id) / 3 > func_002F4C40(id) ? func_002F4C40(id) : func_002F5E80(id) / 3;
    step = func_002F4C40(id) / m;
    if (func_0036DC80(id, 9) != 0)
    {
        int n = func_0036DBA0(id, 9);

        m += (short)((u32)(n * g_00428207[0]) / step);
    }
    if (func_0036DC80(id, 1) != 0)
    {
        int n = func_0036DBA0(id, 1);

        m += (short)((u32)(n * g_004281C7[0]) / step);
    }
    *(short *)(set + 0xC4) = m + (short)(func_0019B410(id, 1) / step);

    v = func_001A2120(id);
    stat_musou(r, v);
    if (battle != 0)
        b[3] = v;

    v = func_001A21D0(id);
    v = v - (400 - v) / 8;
    stat_attack(r, v);
    if (battle != 0)
        put_1000(&b[5], v);

    v = func_001A2270(id);
    v = v - (350 - v) / 7;
    stat_defence(r, v);
    if (battle != 0)
        put_1000(&b[6], v);

    v = func_001A2310(id);
    v = v - (350 - v) / 7;
    stat_mounted(r, v);
    if (battle != 0)
        put_350(&b[7], v);

    v = func_001A23B0(id);
    v = v / 3 + 0x50;
    stat_speed(r, v);
    if (battle != 0)
        *(float *)&b[8] = speed_of(v);

    v = func_001A2450(id);
    v = v / 3 + 0x50;
    stat_jump(r, v);
    if (battle != 0)
        *(float *)&b[10] = speed_of(v);

    v = func_001A24F0(id);
    v = v - (350 - v) / 7;
    stat_luck(r, v);

    rec = *(Rec20 *)func_0035DEC0(id, (u8)func_002F5730(id));
    step = func_0016CCE0(id, rec.b[0]);
    if (r->bits & 0x80000000)
        r->weapon = step;
    r->bits &= 0x7FFFFFFF;
    func_00347E70(p);
}

/* A skill's level (0 without it). */
#define SKILL(id, k) (func_0036DC80(id, k) == 0 ? 0 : func_0036DBA0(id, k))
#define SKILL_NZ(id, k) (func_0036DC80(id, k) != 0)

/* 0x0019BD90, 0x3D8 bytes, matching. Player `p`'s battle officer's skill values (+0x98-+0xB4), a flag
 * (bit 0 of its settings +0x1C, skill 0x27), its element and two record bytes. */
void func_0019BD90(int p)
{
    u8 *set = g_00669D60 + p * 0x48;
    u32 id = *(u32 *)(set + 0x88);
    u8 *b;
    u8 *s;
    int q;
    Rec20 rec;

#ifdef SW2E_PC
    q = p != 0;
#else
    q = (int)(p == 0 ? (void *)0 : (void *)1);
#endif
    b = g_00693970 + q * 0xC0 + 0x100C0 + 0x98;
    *(float *)(b + 0) = 1.0f;
    *(float *)(b + 4) = 1.0f;
    b[0x11] = 0;
    if (func_0036DC80(id, 0x14) != 0) {
        int n = func_0036DBA0(id, 0x14);
        u32 v = n * g_0042825F[0];

        *(float *)(b + 8) = (float)(u32)(v + func_0019B410(id, 9));
    } else
        *(float *)(b + 8) = (float)func_0019B410(id, 9);
    if (SKILL_NZ(id, 0x15)) {
        int n = func_0036DBA0(id, 0x15);

        b[0xF] = (u8)(n * g_00428267[0]);
    } else
        b[0xF] = 0;
    if (SKILL_NZ(id, 0x16))
        b[0x10] = func_0036DBA0(id, 0x16);
    else
        b[0x10] = 0;
    if (SKILL_NZ(id, 0x17))
        b[0x12] = func_0036DBA0(id, 0x17);
    else
        b[0x12] = 0;
    if (SKILL_NZ(id, 0x18))
        b[0x13] = func_0036DBA0(id, 0x18);
    else
        b[0x13] = 0;
    if (SKILL_NZ(id, 0x19))
        b[0x14] = func_0036DBA0(id, 0x19);
    else
        b[0x14] = 0;
    if (SKILL_NZ(id, 0x1A))
        b[0x15] = func_0036DBA0(id, 0x1A);
    else
        b[0x15] = 0;
    if (SKILL_NZ(id, 0x1B))
        b[0x16] = func_0036DBA0(id, 0x1B);
    else
        b[0x16] = 0;
    if (SKILL_NZ(id, 0x1C))
        b[0x17] = func_0036DBA0(id, 0x1C);
    else
        b[0x17] = 0;
    if (SKILL_NZ(id, 0x1D))
        b[0x18] = func_0036DBA0(id, 0x1D);
    else
        b[0x18] = 0;
    if (SKILL_NZ(id, 8))
        b[0xE] = func_0036DBA0(id, 8);
    else
        b[0xE] = 0;
    if (SKILL_NZ(id, 0x21))
        b[0x19] = func_0036DBA0(id, 0x21);
    else
        b[0x19] = 0;
    if (func_0036DC80(id, 0x27) != 0)
        *(u32 *)(set + 0xA4) |= 1;
    else
        *(u32 *)(set + 0xA4) &= ~1u;
    if (func_0036DC80(id, func_002F6A60(id)) != 0)
        b[0x1A] = (u8)func_002F6A60(id);
    else
        b[0x1A] = 0x35;
    b[0x1B] = func_0035DE00(id);
    s = func_0035DEC0(id, (u8)func_002F5730(id));
    rec = *(Rec20 *)s;
    b[0x1C] = rec.b[1];
}

extern u32 g_00669F60[4];                /* (settings) +0: the battle flags */
extern float g_00669F94[];                /* (settings) set to func_00183840() on a level up */
extern u8 g_00574DE0[][0x630];           /* the units */
extern u32 g_00428348[0x14];             /* the experience needed per level */
extern u8 g_00426620[];                  /* (the level table g_00428348 is at +0x1D28) */
extern u8 g_00428257, g_004282EF[];      /* skill bonuses per level */

int func_002F6E00(u32 id, int k);
u32 func_002F6EF0(u32 id, int k);
void func_0025CD50(int p);


/* The sum of the raise and the stat, in 64 bits as in the original. */
#define RAISED(get) ((unsigned long long)add + get(id))

/* Raises stat `n` (read by `get`, written by `set`) of officer `id` by the level's table plus skill
 * 0xA + `n`: up to `cap` for the officers func_002F59A0 names, up to their own maximum (`max`) for the
 * others. */
#define RAISE_STAT(n, get, max, set, cap)                                     \
    {                                                                         \
        u32 add = func_0036DC80(id, 10 + (n)) != 0 ? func_0036DBA0(id, 10 + (n)) : 0; \
                                                                              \
        add += func_002F7040(id, n);                                          \
        if (func_002F59A0(id) != 0)                                           \
            set(id, RAISED(get) > (cap) ? (cap) : RAISED(get));               \
        else                                                                  \
            set(id, RAISED(get) > max(id) ? max(id) : RAISED(get));           \
    }

/* 0x0019C170, 0xA18 bytes, matching. Officer `id` reaches level `level`: its eight stats grow (by the
 * level's table plus skills 0xA-0x11); with `learn`, odd levels may raise a skill and its own
 * level may teach its element. Whether a skill was learnt. */
int func_0019C170(u32 id, u8 level, int learn)
{
    int learnt;

    func_002F67B0(id);
    learnt = 0;
    func_002F40F0(id, level);
    if (g_00669DB8[0] != 3 && g_00669DB8[0] != 0)
        g_00669F94[0] = func_00183840();
    RAISE_STAT(0, func_002F39F0, func_002F5D30, func_002F3960, 350);
    RAISE_STAT(1, func_002F4C40, func_002F5E80, func_002F4BB0, 350);
    RAISE_STAT(2, func_002F4DD0, func_002F5FD0, func_002F4D40, 250);
    RAISE_STAT(3, func_002F4F60, func_002F6120, func_002F4ED0, 250);
    RAISE_STAT(4, func_002F50F0, func_002F6270, func_002F5060, 250);
    RAISE_STAT(5, func_002F5280, func_002F63C0, func_002F51F0, 250);
    RAISE_STAT(6, func_002F5410, func_002F6510, func_002F5380, 250);
    RAISE_STAT(7, func_002F55A0, func_002F6660, func_002F5510, 250);
    if (learn != 0) {
        if ((level + 1) % 2 == 0) {
            int k = (level + 1) / 2 - 1;
            int skill = func_002F6E00(id, k);

            if (skill < 0x28) {
                int lv = (u8)func_002F6EF0(id, k);

                if (func_002F47A0(id, skill) < lv) {
                    func_002F4820(id, skill, lv);
                    learnt = 1;
                }
            }
        }
        if (level == func_002F6B40(id)) {
            func_002F4820(id, func_002F6A60(id), 1);
            learnt = 1;
        }
    }
    return learnt;
}



/* 0x0019CB90, 0x1D4 bytes, matching. Fills player `p`'s four gauges (+0xAC-+0xB8 of its settings, flags
 * 2, 4, 8, 0x10) to at least 250 (more with skill 0x26). */
void func_0019CB90(int p)
{
    u8 *s = g_00669D60 + p * 0x48;
    u8 *q = s + 0x88;
    u32 id = *(u32 *)q;
    float f = 1.0f;
    u32 v;
    u32 *flags;
    u32 *t;

    if (func_0036DC80(id, 0x26) != 0) {
        f += (float)func_0036DBA0(id, 0x26) / (float)(u32)g_004282EF[0];
        func_0036DBA0(id, 0x26);
    }
    flags = (u32 *)(s + 0xA4);
    *flags |= 2;
    t = (u32 *)(q + 0x24);
    v = 250.0f * f;
    if (*t < v)
        *t = v;
    *flags |= 4;
    t = (u32 *)(q + 0x28);
    if (*t < v)
        *t = v;
    *flags |= 0x10;
    t = (u32 *)(q + 0x30);
    if (*t < v)
        *t = v;
    *flags |= 8;
    t = (u32 *)(q + 0x2C);
    if (*t < v)
        *t = v;
    func_001D1980(PS2_ADDR(g_00574DE0[p]));
}

/* 0x0019CD70, 0x464 bytes, matching. Player `p` gains `exp` experience (more with skill 0x13; not in
 * modes 8 / 0x10): into +0x98 (up to 99999), +0xC6 (up to 5000) and the officer's own; on
 * reaching the next level it levels up (unless `quiet`: stats, skills, full gauges, the
 * level-up display). Past level 19 half a level's worth fills the gauges. Whether it levelled
 * up. */
int func_0019CD70(int p, u32 exp, int quiet)
{
    u8 *s = g_00669D60 + p * 0x48;
    u32 id = *(u32 *)(s + 0x88);
    u32 *pid = (u32 *)(s + 0x88);
    u32 *pexp;
    int need;
    u8 level;
    int cur;

    func_002F34E0(id);
    level = func_002F41E0(id);
    need = level >= 0x13 ? 100000 : *(int *)(g_00426620 + 0x1D28 + (u8)(level + 1) * 4);
    cur = (u8)func_002F41E0(id);
    if (g_00669F60[0] & 0x18)
        return 0;
    /* (the bonus is asked once more and dropped) */
    if (quiet == 0 && func_0036DC80(*pid, 0x13) != 0)
        func_0036DBA0(id, 0x13);
    if (func_0036DC80(*pid, 0x13) != 0) {
        int n;
        float e;

        n = func_0036DBA0(*pid, 0x13);
        n *= *(u8 *)PS2_PTR(0x00428257);
        e = (float)(int)exp;
        exp = exp + (int)(e * (float)(u32)n * 0.1f);
    }
    {
        unsigned long long v = (unsigned long long)(int)exp + *(u32 *)(s + 0x98);
        u16 *pg;

        pexp = (u32 *)(s + 0x98);
        *pexp = (int)(v > 99999 ? 99999 : v);
        pg = (u16 *)(s + 0xC6);
        v = (unsigned long long)(int)exp + (u32)*(u16 *)(s + 0xC6);
        *pg = (u16)(v > 5000 ? 5000 : v);
    }
    func_002F3440(id, (int)((unsigned long long)exp + (int)func_002F34E0(id) > 99999
                            ? 99999 : (unsigned long long)exp + (int)func_002F34E0(id)));
    if ((u8)cur >= 0x13) {
        u32 v = (g_00428348[19] - g_00428348[18]) >> 1;
        u32 x = *pexp;

        if (x < v)
            return 0;
        {
            unsigned long long a = x;
            long long b = (int)v;

            *pexp = (int)((b < a ? a : b) - b);
        }
        if (quiet == 0)
            func_0019CB90(p);
        return 0;
    }
    {
        u32 learnt;
        u8 nl;

        if (func_002F34E0(id) < need)
            return 0;
        nl = cur + 1;
        learnt = func_0019C170(*pid, nl, 1);
        if (quiet == 0) {
            int q;
            u8 *b;
            int m;
            short *pc;

#ifdef SW2E_PC
            q = p != 0;
#else
            q = (int)(p == 0 ? (void *)0 : (void *)1);
#endif
            b = g_00693970 + q * 0xC0 + 0x100C0 + 0x80;
            pc = (short *)(s + 0xC4);
            m = *(short *)(b + 6) / *pc;
            func_0019B4F0(p, 1);
            if (m < *(short *)(b + 6) / *pc)
                func_0025CD50(p);
            func_0019BD90(p);
            func_0019CB90(p);
            {
                unsigned long long a = *pexp;
                long long n = need;

                *pexp = (int)((n < a ? a : n) - n);
            }
            func_001F9AC0(p, nl, nl % 2 == 0 && nl < 0xD, learnt);
            *(u32 *)PS2_PTR(0x70000D60) = 0;
            func_001C8780(0x25, PS2_ADDR(g_00574DE0[p]), 0, 0x204);
        }
    }
    return 1;
}

/* 0x0019D1E0, 0x17C bytes, matching. When player `p`'s battle officer `b` (life at 80% or more; not in
 * modes 4 / 8 / 0x10) has a table record with a skill (one of three at +0x22 / +0x25) the
 * player lacks, it becomes the officer being studied (+0xBC; counters +0xC0 / +0xC2 reset). */
extern u8 g_00693970[];                  /* the game state (officers at +0x100C0) */

void func_0019D1E0(int p, int b)
{
    u8 *o = g_00693970 + b * 0xC0 + 0x100C0, *r;
    int i, k;
    short *l = (short *)(o + 0x80);

    if (g_00669F60[0] & 0x1C)
        return;
    if ((l[0] * 0x50) / 100 > l[2])
        return;
    r = PS2_LOADP(u8 *, (o + 0x68));
    i = (r - ((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0)))) / 0x2C;
    if (i == (int)PSET(p, 0xBC))
        return;
    for (k = 0; k < 3; k++) {
        u32 lv = r[k + 0x25];
        int s = r[k + 0x22];

        if (lv != 0 && s < 0x28 && func_002F47A0(PSET(p, 0x88), s) < (int)lv)
            break;
    }
    if (k < 3) {
        PSET(p, 0xBC) = i;
        *(u16 *)(g_00669D60 + p * 0x48 + 0xC0) = 0;
        *(u16 *)(g_00669D60 + p * 0x48 + 0xC2) = 0;
    }
}

/* 0x0019D360, 0xA8 bytes, matching. Adds `n` to player `p`'s study points while officer `b` is the one
 * studied. */
void func_0019D360(int p, int b, short n)
{
    u8 *s;

    if (g_00669F60[0] & 0x1C)
        return;
    s = g_00669D60 + p * 0x48;
    if (*(int *)(s + 0xBC) != -1
        && *(int *)(s + 0xBC) == (PS2_LOADP(u8 *, (g_00693970 + b * 0xC0 + 0x100C0 + 0x68))
                                   - (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0))) / 0x2C)
        *(u16 *)(s + 0xC2) += n;
}

/* 0x0019D410, 0x6C bytes, matching. Counts player `p`'s study time; after 9000 frames it stops. */
void func_0019D410(int p)
{
    u8 *s;
    int *id;
    u16 *t;

    if (g_00669F60[0] & 0x1C)
        return;
    s = g_00669D60 + p * 0x48;
    id = (int *)(s + 0xBC);
    if (*id != -1) {
        t = (u16 *)(s + 0xC0);
        *t += 1;
        if (*t >= 9000u) {
            *id = -1;
            *t = 0;
            *(u16 *)(s + 0xC2) = 0;
        }
    }
}

/* A skill being offered: its id, its level, who gets it (2: none). */
typedef struct {
    int skill;
    u8 level;
    u8 who;
    u8 pad[2];
} SkillOffer;

extern u8 g_00669E78[8][0x15];           /* (settings +0x118) the weapons found (+0x14 who, 2 none) */
extern SkillOffer g_00669F20[8];         /* (settings +0x1C0) the skills learnt in battle */
extern const int g_004069A0[4];          /* chance by skill level (from 1) */
extern const float g_004069B0[4];        /* by levels missing (from 1) */
extern const float g_004069C0[3];        /* by study time and by study points */
extern const float g_004069D0[4];        /* by the level of skill 0x23 */
extern const float g_004069E0[4];        /* by stat 7 in 50s */
extern u8 g_00669D81[0x10];              /* (settings) +0: a scenario value */

extern u8 g_00426620[];                  /* a table block: +0x1B9C the skills (group, kind: 3 special) */
typedef struct { int v[4]; } SkillInts;
typedef struct { float v[4]; } SkillFour;
typedef struct { float v[3]; } SkillThree;
typedef struct { u8 group, kind; u8 pad[6]; } SkillKind;
typedef struct { u8 pad[0x1B9C]; SkillKind k[0x28]; } SkillBlock;   /* the block the skills are in */
#define PICK(n) ((n) != 0 ? RANDOM() % (n) : 0)
#define AT_MOST(v, top) ((v) < (top) ? (v) : (top))
#define SKILL_KIND(k) (*(u8 *)(g_00426620 + (k) * 8 + 0x1B9D))
#define SKILL_GROUP(k) (*(u8 *)(g_00426620 + (k) * 8 + 0x1B9C))

/* Player `p` studies nobody. */
static inline void stop_study(int p)
{
    *(int *)(g_00669D60 + p * 0x48 + 0xBC) = -1;
    *(u16 *)(g_00669D60 + p * 0x48 + 0xC0) = 0;
    *(u16 *)(g_00669D60 + p * 0x48 + 0xC2) = 0;
}

/* Battle officer `b` and an officer's table record. */
static inline u8 *off_record(u8 *o)
{
    return PS2_LOADP(u8 *, o + 0x68);
}
static inline u8 *battle_off(int b)
{
    return g_00693970 + b * 0xC0 + 0x100C0;
}

/* Whether a player studies battle officer `b` (the counters are kept at 0 for who studies nobody). */
static inline int being_studied(int b)
{
    int i;
    int found;

    found = 0;
    for (i = 0; i < 2; i++) {
        u8 *s = g_00669D60 + i * 0x48;

        if (*(int *)(s + 0xBC) == -1) {
            *(int *)(s + 0xBC) = -1;
            *(u16 *)(s + 0xC0) = 0;
            *(u16 *)(s + 0xC2) = 0;
        } else if (*(int *)(s + 0xBC) == (off_record(battle_off(b)) - g_005BA6A0) / 0x2C) {
            found = 1;
        }
    }
    return found;
}

/* Whether player settings `s` study a named officer. */
static inline int studies_named(u8 *s)
{
    int r = 0;

    if (*(u32 *)(s + 0xBC) < 0x1D)
        r = 1;
    return r;
}

/* The skills of record `r` officer `id` lacks (or has at a lower level), for player `who`: how many. */
static inline u32 gather_offers(SkillOffer *offers, u8 *r, u32 id, int who)
{
    u32 n;
    int k;
    SkillOffer *e = offers, *w;

    n = 0;
    for (k = 0, w = e; k < 3; k++, e++) {
        int s;
        u8 lv;

        e->skill = 0x28;
        e->level = 0;
        e->who = 2;
        s = r[k + 0x22];
        lv = r[k + 0x25];
        if (s < 0x28 && func_002F47A0(id, s) < lv) {
            n++;
            w->skill = s;
            w->level = lv;
            w->who = who;
            w++;
        }
    }
    return n;
}

/* 0x0019D480, 0x894 bytes, matching. After beating battle officer `b` while it is studied, player `p`
 * may learn one of its skills (+0x22 ids, +0x25 levels, picked at random): special skills need
 * the right conditions, others at most two levels above the player's; the chance grows with the
 * study time and points, skill 0x23 and stat 7 (at most 100%). Whether one was learnt (it goes
 * into a free slot of the battle's learnt skills). */
int func_0019D480(int b, int p)
{
    u8 *bo;
    float sum, f;
    SkillOffer offers[3];
    u8 *r;
    u8 t;
    int named;
    int pick;
    int j;
    SkillInts byLevel;
    u8 *set;
    int who;
    u32 id;
    int i;
    int c;
    u32 n;
    int k;
    SkillOffer *o;
    SkillThree byTime;
    SkillFour byMissing, bySkill, byStat;

    if (g_00669F60[0] & 0x1C)
        return 0;
    if (!being_studied(b))
        return 0;
    bo = g_00693970 + b * 0xC0 + 0x100C0;
    if (p == 0) {
        who = 0;
    } else if (p == 1) {
        who = 1;
    } else {
        stop_study(0);
        stop_study(1);
        return 0;
    }
    set = g_00669D60 + who * 0x48;
    id = *(u32 *)(set + 0x88);
    for (i = 0; i < 8; i++) {
        if (g_00669D60[i * 8 + 0x1C5] == 2)
            break;
    }
    if (i >= 8)
        return 0;

    r = off_record(battle_off(b));
    n = gather_offers(offers, r, id, who);
    if (n == 0)
        return 0;
    pick = PICK(n);
    o = offers + pick;
    {
        u32 level = offers[pick].level;
        int skill = o->skill;
        u8 group;

        if (skill >= 0x28)
            return 0;
        if (SKILL_KIND(skill) == 3 && (u8)level == 3 && g_00669D60[0x21] < 3)
            return 0;
        if (skill == 0x21) {
            c = 0;
            for (j = 0; j < 0x28; j++) {
                if (SKILL_KIND(j) == 3 && (u8)level <= func_002F47A0(id, j))
                    c++;
            }
            if (c < 2)
                return 0;
        } else if (SKILL_KIND(skill) == 3) {
            c = 0;
            group = ((SkillBlock *)g_00426620)->k[skill].group;
            for (j = 0; j < 0x28; j++) {
                if (group == SKILL_GROUP(j) && SKILL_KIND(j) != 3
                    && func_002F47A0(id, j) < (u8)level) {
                    c++;
                    break;
                }
            }
            if (c != 0)
                return 0;
        } else if ((u8)level - func_002F47A0(id, skill) >= 3) {
            return 0;
        }
    }

    byLevel = *(const SkillInts *)g_004069A0;
    byMissing = *(const SkillFour *)g_004069B0;
    byTime = *(const SkillThree *)g_004069C0;
    bySkill = *(const SkillFour *)g_004069D0;
    byStat = *(const SkillFour *)g_004069E0;
    named = studies_named(set) != 0;
    f = (float)byLevel.v[o->level - 1];
    k = (u8)(o->level - func_002F47A0(id, o->skill)) - 1;
    f *= byMissing.v[AT_MOST(k, 3)];
    sum = f;
    if (named)
        t = *(u16 *)(set + 0xC0) / 1000u;
    else
        t = *(u16 *)(set + 0xC0) / 750u;
    sum += f * byTime.v[AT_MOST(t, 2)];
    if (named || (*(u32 *)(PS2_LOADP(u8 *, bo + 0x10) + 0x80) & 0x200))
        t = *(u16 *)(set + 0xC2) / 50u;
    else
        t = *(u16 *)(set + 0xC2) / 25u;
    sum += f * byTime.v[AT_MOST(t, 2)];
    if (func_0036DC80(id, 0x23) != 0) {
        t = func_0036DBA0(id, 0x23);
        sum += f * bySkill.v[AT_MOST(t, 3)];
    }
    t = (u32)func_002F55A0(id) / 50;
    sum += f * byStat.v[AT_MOST(t, 3)];
    sum = f_min(100.0f, sum);
    if (RANDOM() % 100 >= (u32)sum)
        return 0;
    for (i = 0; i < 8; i++) {
        if (g_00669D60[i * 8 + 0x1C5] == 2)
            break;
    }
    *(SkillOffer *)(g_00669D60 + i * 8 + 0x1C0) = *o;
    func_00247FA0(*(u8 *)((u8 *)g_00574DE0 + who * 0x630 + 0x14E), 0x1C, 6);
    return 1;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0019DD20, 0x48 bytes, matching. Clears the weapons found. */
void func_0019DD20(void)
{
    int k;

    for (k = 0; k < 8; k++)
        g_00669E78[k][0x14] = 2;
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x0019DD70, 0x48 bytes, matching. Clears the battle's learnt skills. */
void func_0019DD70(void)
{
    int k;

    for (k = 0; k < 8; k++)
        g_00669F20[k].who = 2;
}
#pragma pop

/* One sort key (copied as a record in the original). */
typedef struct { int v; } SortKey;
/* The record's part it sorts. */
typedef struct { u8 head[2]; u8 rank[8]; u8 val[8]; } SortRec;

/* 0x0019DDC0, 0x414 bytes, matching. Sorts a record's eight (rank +2, value +10) pairs: lowest rank first,
 * then the largest value. */
#pragma push
#pragma opt_unroll_loops on
void func_0019DDC0(u8 *r)
{
    SortRec *rec = (SortRec *)r;
    SortKey key[8];
    int i, j;

    for (i = 0; i < 8; i++)
        key[i].v = rec->val[i] + (10 - rec->rank[i]) * 100;
    for (i = 1; i < 8; i++) {
        SortKey v;

        v.v = key[i].v;

        for (j = i - 1; j >= 0 && key[j].v < v.v; j--)
            key[j + 1] = key[j];
        key[j + 1].v = v.v;
    }
    for (i = 0; i < 8; i++) {
        rec->rank[i] = 10 - key[i].v / 100;
        rec->val[i] = key[i].v % 100;
    }
}
#pragma pop



extern u32 g_00669F84, g_00669F88;       /* (settings) the difficulty and a weapon level */
extern u8 g_004069F0[8][2];              /* rank chances by difficulty */
extern u8 g_0045CCA0[5], g_0045CCA8[8], g_0045CCB0[4];   /* kind, rank and attribute chances */
extern u8 g_004282DF, g_004282B7[];
extern u32 g_00669DC0[4];                /* (settings) +0: the scenario's stage */
extern u8 g_00428B78[][0x13];            /* the stages' fixed weapons */
/* 16 bytes copied as one quadword (no alignment promise on the PC). */
#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16A;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16A;
#endif
extern u8 g_00669D84[];                  /* (settings) flags: +0 bits 1, 2, 5, 6, 7; +1 bits 0, 1 */

/* Flag bytes the original tests as one-bit fields (LSB first). */
typedef struct {
    unsigned char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} UBits8;

#define UBIT(lv, n) (((UBits8 *)&(lv))->f##n)
extern u32 g_0045D2A8;
extern u8 g_0069395E[];                 /* message box 1 state (0 or 0xFF: closed) */
extern u8 g_00732584[2][0x1C];           /* per player boost icons (+0-+3) */
extern u8 g_00732220[];                  /* (the object holding them at +0x364) */
extern u32 g_00669D6C[];                 /* (settings) the time played */
extern u32 g_00669F64[];                 /* (settings) battle flags to set */
extern u32 g_00669F68[];                 /* (settings) battle flags to clear */

void func_002695F0(int p);

/* Index of the first threshold of `t` (n of them) above `roll` (n when none is). */
static inline int pick_by(const u8 *t, int n, u32 roll)
{
    int k;

    for (k = 0; k < n; k++) {
        if (roll % 100 < t[k])
            break;
    }
    return k;
}

/* Byte records copied whole (struct copies). */
typedef union { u8 b[16]; u8 r[8][2]; } WRank;
typedef struct { u8 b[8]; } WAtt;
typedef struct { u8 b[5]; } WKind;
typedef union {
    u8 b[0x15];
    struct {
        u8 weapon, kind;         /* +0 officer * 4 + rank, +1 */
        u8 id[8], val[8];        /* +2, +0xA the attributes */
        u8 count, rest, player;  /* +0x12, +0x13, +0x14 */
    } s;
} WFound;

/* 0x0019E1E0, 0x640 bytes, matching. Player `p` finds a weapon: its rank (by the difficulty, raised by
 * skill 0x24 and the beaten officer's luck), kind, number of attributes and their ids and
 * values; it goes into the first free slot of the weapons found. */
void func_0019E1E0(int p)
{
    u8 na[4];
    WKind kind;
    WAtt att;
    WRank rank;
    WFound w;
    u8 *b;
    int d;
    int q;
    int k;
    int n;
    int j, same;
    int slot;

    rank = *(WRank *)g_004069F0;
    kind = *(WKind *)g_0045CCA0;
    att = *(WAtt *)g_0045CCA8;
    na[0] = g_0045CCB0[0];
    na[1] = g_0045CCB0[1];
    na[2] = g_0045CCB0[2];
    na[3] = g_0045CCB0[3];
    d = *(u8 *)PS2_PTR(0x00669F84);
#ifdef SW2E_PC
    q = p != 0;
#else
    q = (int)(p == 0 ? (void *)0 : (void *)1);
#endif
    b = g_00693970 + q * 0xC0 + 0x100C0;
    for (slot = 0; slot < 8; slot++) {
        if ((g_00669D60 + 0x118)[slot * 0x15 + 0x14] == 2)
            break;
    }
    if (slot >= 8)
        return;

    w.s.player = (u8)p;
    {
        u32 roll = RANDOM() % 100;

        for (k = 0; k < 2; k++) {
            if (roll < rank.r[(u8)d][k])
                break;
        }
    }
    if ((k < 2 && (u8)d >= 2) || (k <= 0 && (u8)d < 2)) {
        int s = func_0036DBA0(PSET(p, 0x88), 0x24);
        int t = s * *(u8 *)PS2_PTR(0x004282DF);

        t = (u32)(*(short *)(PS2_LOADP(u8 *, (b + 0x68)) + 0x1A) / 10) + t;

        if (RANDOM() % 100 < t)
            k++;
    }
    w.s.weapon = (u8)(k + PSET(p, 0x88) * 4);
    w.s.kind = (u8)pick_by(kind.b, 5, RANDOM());
    w.s.count = (u8)pick_by(att.b, 8, RANDOM());
    if (w.s.count < 8) {
        int s = func_0036DBA0(PSET(p, 0x88), 0x24);
        int t = s * *(u8 *)PS2_PTR(0x004282DF);

        t = (u32)(*(short *)(PS2_LOADP(u8 *, (b + 0x68)) + 0x1A) / 10) + t;

        if (RANDOM() % 100 < t)
            w.s.count++;
    }
    w.s.count = func_002F5840(func_002F57F0(w.s.weapon));
    n = pick_by(na, 4, RANDOM());
    n = w.s.count < n ? w.s.count : n;
    same = 1;
    for (j = 0; j < 8; j++) {
        if (j < n) {
            int v;
            u32 g, m;

            w.s.id[j] = RANDOM() % 10;
            if (w.s.id[j] != w.s.id[j - 1 < 0 ? 0 : j - 1])
                same = 0;
            if (j >= 3 && same) {
                w.s.id[j] += (u8)(RANDOM() % 9 + 1);
                w.s.id[j] %= 10;
            }
            g = *(u32 *)PS2_PTR(0x00669F88);
            m = g + 0x12;
            v = (m != 0 ? RANDOM() % m : 0);
            v = (v + g + 4) >> 1;
            w.s.val[j] = v < 0x14 ? v : 0x14;
        } else {
            w.s.id[j] = 10;
            w.s.val[j] = 0;
        }
    }
    func_0019DDC0(w.b);
    *(WFound *)(g_00669D60 + slot * 0x15 + 0x118) = w;
}

/* 0x0019E820, 0x380 bytes, matching. In the story mode (scenario value 3 or more), gives the fixed weapon
 * of the current stage (24 stages) into the first free slot. */
void func_0019E820(void)
{
    WFound w;
    u8 *r, *e;
    int i, none, k, slot, stage;
    int mode;

    none = 0;
    i = 0;
    mode = *(int *)g_00669DB8;

    if (mode != 0)
        return;
    if (g_00669D81[0] < 3)
        return;
    /* (dead: the mode is 0 here) */
    if (mode == 2)
        stage = *(int *)((u8 *)g_00669DC0 + *(int *)PS2_PTR(0x00669F98) % 5 * 4);
    else
        stage = *(int *)g_00669DC0;
    switch (stage) {
    default:
        none = 1;
        break;
    case 0xC:
        i = 0;
        break;
    case 0x3D:
        i = 1;
        break;
    case 0x36:
        i = 2;
        break;
    case 2:
        i = 3;
        break;
    case 0x20:
        i = 4;
        break;
    case 0x27:
        i = 5;
        break;
    case 0x18:
        i = 7;
        break;
    case 0x3A:
        i = 8;
        break;
    case 0x4E:
        i = 9;
        break;
    case 0x48:
        i = 10;
        break;
    case 4:
        i = 11;
        break;
    case 0x26:
        i = 13;
        break;
    case 0x47:
        i = 14;
        break;
    case 0x14:
        i = 15;
        break;
    case 0x2A:
        i = 16;
        break;
    case 7:
        i = 17;
        break;
    case 0xF:
        i = 18;
        break;
    case 0x2C:
        i = 19;
        break;
    case 0x32:
        i = 20;
        break;
    case 0x1F:
        i = 21;
        break;
    case 0x1E:
        i = 22;
        break;
    case 0x23:
        i = 23;
        break;
    case 0x13:
        i = 24;
        break;
    case 0x4B:
        i = 25;
        break;
    }
    if (none)
        return;
    r = g_00426620 + 0x2558 + i * 0x13;
    w.b[0x14] = 0;
    w.b[0x12] = 8;
    w.b[0] = r[0];
    w.b[1] = r[1];
    for (k = 0; k < 8; k++) {
        u8 a = r[k + 3];

        if (a < 10) {
            w.b[2 + k] = a;
            w.b[10 + k] = r[k + 0xB];
        } else {
            w.b[2 + k] = 10;
            w.b[10 + k] = 0;
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if ((g_00669D60 + 0x118)[slot * 0x15 + 0x14] == 2)
            break;
    }
    if (slot < 8) {
        func_0019DDC0(w.b);
        *(WFound *)(g_00669D60 + slot * 0x15 + 0x118) = w;
    }
}


/* What skill 0x1F of officer `id` gives back (`k` per level). */
static inline int heal(u32 id, int k)
{
    int n = func_0036DBA0(id, 0x1F);

    n *= k;
    return n;
}

/* Life `v` for the officer (`b`: most, now, highest shown), 0 to the most. */
static inline void set_life(short *b, int v)
{
    short n = v;

    b[1] = (b[0] < n ? b[0] : n) > 0 ? (b[0] < n ? b[0] : n) : 0;
    if (b[2] < b[1])
        b[2] = b[1];
}

/* 0x0019EBA0, 0x1F8 bytes, matching. Player `p` beats `n` more (+0x8C of its settings, up to 9999): every
 * 100 skill 0x1F gives back life; then the counters and the 300-mark notice. */
void func_0019EBA0(int p, u32 n)
{
    u8 *s = g_00669D60 + p * 0x48;
    u32 v;
    u32 before;

    v = (unsigned long long)n + *(u32 *)(s + 0x8C) > 9999 ? 9999 : (unsigned long long)n + *(u32 *)(s + 0x8C);
    *(u32 *)(s + 0x8C) = v;
    if ((u32)v % 100 == 0) {
        u32 id = *(u32 *)(s + 0x88);

        if (func_0036DC80(id, 0x1F) != 0) {
            short *b = (short *)(g_00693970 + BOOL_NZ(p) * 0xC0 + 0x100C0 + 0x80);
            int k = g_004282B7[0];
            int t, m;

            t = heal(id, k);
            m = b[0];
            m = (u32)(b[1] + t) < (u32)m ? b[1] + heal(id, k) : m;
            set_life(b, m);
        }
    }
    func_002695F0(p);
    before = v - n;
    if (before < 300 && (u32)v >= 300)
        func_00361640();
    func_00361FB0(v, before);
    func_003F7C60(v, before);
}

/* 0x0019EDA0, 0x1C bytes, matching. */
int func_0019EDA0(void)
{
    return !UBIT(g_00669D84[0], 1);
}

/* 0x0019EDC0, 0x1C bytes, matching. */
int func_0019EDC0(void)
{
    return !UBIT(g_00669D84[0], 2);
}

/* 0x0019EDE0, 0x1C bytes, matching. */
int func_0019EDE0(void)
{
    return !UBIT(g_00669D84[0], 5);
}

/* 0x0019EE00, 0x1C bytes, matching. */
int func_0019EE00(void)
{
    return !UBIT(g_00669D84[0], 6);
}

/* 0x0019EE20, 0x50 bytes, matching. Whether (flag 0x80 not yet set) player 1 has skill 9 at level 3+. */
int func_0019EE20(void)
{
    u32 id = PSET(0, 0x88);

    if (UBIT(g_00669D84[0], 7))
        return 0;
    return (u8)func_002F47A0(id, 9) > 2;
}

/* 0x0019EE70, 0x4C bytes, matching. The same for flag 0x100 and skill 0x13. */
int func_0019EE70(void)
{
    u32 id = PSET(0, 0x88);

    if (UBIT(g_00669D84[1], 0))
        return 0;
    return (u8)func_002F47A0(id, 0x13) > 2;
}

/* 0x0019EEC0, 0x50 bytes, matching. The same for flag 0x200 and skill 0x25. */
int func_0019EEC0(void)
{
    u32 id = PSET(0, 0x88);

    if (UBIT(g_00669D84[1], 1))
        return 0;
    return (u8)func_002F47A0(id, 0x25) > 2;
}

/* 0x0019EF10, 0xBC bytes, matching. Player `p`'s experience towards the next level (+0x98; 0 for created
 * officers and at the last level). */
void func_0019EF10(int p)
{
    int id = PSET(p, 0x88);

    if (id < 0x1A) {
        if ((u8)func_002F41E0(id) < 0x13) {
            u8 lv = func_002F41E0(id);
            u32 e = func_002F34E0(id) - *(u32 *)(g_00426620 + lv * 4 + 0x1D28);

            if (e < 100000)
                PSET(p, 0x98) = e;
        } else {
            PSET(p, 0x98) = 0;
        }
    } else {
        PSET(p, 0x98) = 0;
    }
}

static inline int box1_open(void)
{
    int open;
    u8 s = g_0069395E[0];

    if (s == 0 || s == 0xFF)
        open = 0;
    else
        open = 1;
    return open;
}

/* 0x0019EFD0, 0x378 bytes, matching. Each frame: (in battle, not paused) the players' study timers and
 * their timed boosts (+0xA4 bits 0-4 with times at +0xA8: 1 attack x2, 2 defence x2, 3 musou
 * kept, 4 a flag); the time played; the pending battle flags. */
typedef struct {             /* a player's settings block (0x48 apart) */
    u8 pad_0[0xA4];
    u32 bits;                /* +0xA4 timed boosts */
    u32 time[5];             /* +0xA8 their times */
    u8 pad_bc[0xCB - 0xBC];
    u8 kind;                 /* +0xCB */
} BoostSet;
typedef struct { float a, b; u8 pad[9]; u8 f11; } Boost;
typedef struct {             /* a battle officer (0xC0 bytes) */
    u8 pad_0[0xBC];
    u32 flags;               /* +0xBC */
} BoostOfficer;
/* One timed boost's count-down (to 0; 0xFFFFFFFF: for good). */
static inline void boost_tick(BoostSet *s, int k)
{
#ifdef SW2E_PC
    u8 *q = (u8 *)s + k * 4;
    u32 *t;
#else
    u8 *q = (u8 *)(k * 4);
    u32 *t;
    q += (u32)s;
#endif
    t = (u32 *)(q + 0xA8);
    if (*t != 0xFFFFFFFF)
        *t = (*t > 1 ? *t : 1) - 1;
}
void func_0019EFD0(void)
{
    int p, k;
    BoostSet *ps;
    u8 *pi;

    if (g_0045D2A8 == 0 && (g_00669F60[0] & 0x2BE0000) == 0 && !box1_open()) {
        for (p = 0, ps = (BoostSet *)g_00669D60, pi = g_00732220; p < 2; p++, ps = (BoostSet *)((u8 *)ps + 0x48), pi += 0x1C) {
            u8 *b;
            BoostOfficer *w;
            Boost *mul;
            short *ms;

            func_0019D410(p);
            b = g_00693970 + BOOL_NZ(p) * 0xC0 + 0x100C0;
            w = (BoostOfficer *)b;
            *(float *)(b + 0x98) = 1.0f;
            *(float *)(b + 0x9C) = 1.0f;
            b[0xA9] = 0;
            w->flags &= 0xC7FFFFFF;
            ms = (short *)(b + 0x80);
            mul = (Boost *)(b + 0x98);
            for (k = 0; k < 5; k++) {
                u32 bit = 1 << k;
                enum {E0,E1,E2} s;

                if ((bit & ps->bits) == 0)
                    continue;
                boost_tick(ps, k);
                if (ps->time[k] == 0) {
                    ps->bits &= ~bit;
                } else {
                    if (ps->time[k] < 0xFA) s = E2; else s = E1;
                    if (k == 1) {
                        pi[0x364] = s;
                        mul->a = 2.0f;
                        w->flags |= 0x8000000;
                    } else if (k == 2) {
                        pi[0x365] = s;
                        mul->b = 2.0f;
                        w->flags |= 0x10000000;
                    } else if (k == 3) {
                        pi[0x367] = s;
                        ms[4] = ms[3];
                    } else if (k == 4) {
                        pi[0x366] = s;
                        mul->f11 = 1;
                        w->flags |= 0x20000000;
                    }
                }
            }
            if ((g_00669F60[0] & 8) && ps->kind == 9) {
                short v = ms[3];

                /* (the original clamps the musou to 0-0) */
                ms[4] = (short)(v < 0 ? v : 0) > 0 ? (short)(v < 0 ? v : 0) : 0;
            }
        }
    }
    g_00669D6C[0] = (unsigned long long)g_00669D6C[0] + 1 > 0xCDFE5C4 ? 0xCDFE5C4
                                                                       : (unsigned long long)g_00669D6C[0] + 1;
    if (g_00669DB8[0] == 0)
        func_003276D0();
    {
        g_00669F60[0] &= ~g_00669F68[0];
        g_00669F60[0] |= g_00669F64[0];
        g_00669F68[0] = 0;
        g_00669F64[0] = 0;
    }
}

/* The settings' word / half / byte at `off`. */
#define SET32(off) (*(u32 *)(g_00669D60 + (off)))
#define SET16(off) (*(u16 *)(g_00669D60 + (off)))
#define SET8(off)  (*(u8 *)(g_00669D60 + (off)))

#ifdef SW2E_PC
extern ps2ptr g_0045D2F8_a;                   /* (small data) the settings in use (0: the main ones) */
#define g_0045D2F8 ((u8 *)PS2_PTR(g_0045D2F8_a))
#define g_0045D2F8_SET(v) (g_0045D2F8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F8;
#define g_0045D2F8_a (*(ps2ptr *)&g_0045D2F8)
#define g_0045D2F8_SET(v) (g_0045D2F8 = (v))
#endif
extern u32 g_006725B0[];
extern u32 g_005DF9A0[];
extern u8 g_0068DDE0[];

void func_001A28F0(void);
void func_001A1D10(void);
void func_0011EB80(void *d, const void *s, u32 n);
u8 *func_001A1840(int k);

/* A player's record in the settings (from +0x88, 0x48 bytes). */
typedef struct {
    u32 officer, beaten, w90, w94, w98, w9c, wa0;
    u32 boosts;              /* +0xA4 bits 0-4, their times below */
    u32 time[5];
    int bc;
    u16 c0, c2, c4, c6;
    u8 c8, c9, ca, cb;
    u8 cc_0 : 1, cc_1 : 7;
    u8 cd[3];
} PlayerRec;
#define PLAYER(p) (((struct { u8 head[0x88]; PlayerRec players[2]; } *)g_00669D60)->players[p])

/* Resets player `p`'s boosts and study. The original's unrolled loop computes every step from the same
 * flags, so only its last store counts: it leaves bits 1-3 set (and bit 0 in 0x0019F550). */
static inline void clear_boosts(int p)
{
    int k;
#ifdef SW2E_PC
    u32 left = PLAYER(p).boosts & 0xFFFFFFEF;
#endif

    for (k = 0; k < 5; k++) {
        PLAYER(p).boosts &= ~(1 << k);
        PLAYER(p).time[k] = 0;
    }
#ifdef SW2E_PC
    PLAYER(p).boosts = left;
#endif
    PLAYER(p).bc = -1;
    PLAYER(p).c0 = 0;
    PLAYER(p).c2 = 0;
}

/* 0x0019F350, 0xA8 bytes, matching. Clears the settings (0x25310 bytes) for mode 8 with no officers. */
void func_0019F350(void)
{
    func_00118850(g_00669D60, 0x25310);
    func_001A28F0();
    g_00669DB8[0] = 8;
    PSET(0, 0x88) = 0x19F;
    PSET(0, 0xBC) = -1;
    U16(g_00669D60, 0xC0) = 0;
    U16(g_00669D60, 0xC2) = 0;
    U16(g_00669D60, 0xC6) = 0;
    SET8(0xCA) = 0;
    PSET(1, 0x88) = 0x19F;
    PSET(1, 0xBC) = -1;
    U16(g_00669D60, 0x48 + 0xC0) = 0;
    U16(g_00669D60, 0x48 + 0xC2) = 0;
    U16(g_00669D60, 0x48 + 0xC6) = 0;
    SET8(0x48 + 0xCA) = 0;
    func_001A1D10();
}

/* 0x0019F400, 0x8 bytes, matching. Nothing. */
void func_0019F400(void)
{
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0019F410, 0x140 bytes, matching. Before a battle: the players' counts, experience to go, boosts,
 * study and a flag; the weapons and skills found; three counters (not in mode 3: player 2 off). */
void func_0019F410(void)
{
    int p;

    if (g_00669DB8[0] != 3) {
        SET8(0xCA) = 0;
        SET8(0x48 + 0xCA) = 1;
    }
    for (p = 0; p < 2; p++) {
        PLAYER(p).beaten = 0;
        PLAYER(p).w90 = 0;
        if (PLAYER(p).w94 < PLAYER(p).w90)
            PLAYER(p).w94 = PLAYER(p).w90;
        PLAYER(p).w94 = 0;
        func_0019EF10(p);
        clear_boosts(p);
#ifdef SW2E_PC
        PLAYER(p).boosts &= ~1;
#endif
        PLAYER(p).cc_0 = 0;
        PLAYER(p).c6 = 0;
    }
    func_0019DD20();
    func_0019DD70();
    SET32(0x210) = 0;
    SET32(0x23C) = 0;
    SET32(0x240) = 0;
}
#pragma pop

#pragma push
#pragma opt_unroll_loops on
/* 0x0019F550, 0x120 bytes, matching. For a new game: both players without officers, their counts and
 * boosts cleared, the found lists, the battle flags, the mode and the stage reached. */
void func_0019F550(void)
{
    int p;

    SET8(0xCA) = 0;
    SET8(0x48 + 0xCA) = 1;
    for (p = 0; p < 2; p++) {
        PLAYER(p).officer = 0x19F;
        PLAYER(p).beaten = 0;
        PLAYER(p).w90 = 0;
        if (PLAYER(p).w94 < PLAYER(p).w90)
            PLAYER(p).w94 = PLAYER(p).w90;
        PLAYER(p).w94 = 0;
        PLAYER(p).w98 = 0;
        clear_boosts(p);
        PLAYER(p).c6 = 0;
        PLAYER(p).ca = 0;
    }
    func_0019DD20();
    func_0019DD70();
    SET32(0x200) = 0;
    SET32(0x20C) = 0;
    SET32(0x210) = 0;
    SET32(0x238) = 0;
    SET32(0x23C) = 0;
    SET32(0x240) = 0;
}
#pragma pop

/* 0x0019F670, 0xD4 bytes, matching. Saves the game settings to `p`; returns the end (0x148 bytes). */
u8 *func_0019F670(u8 *p)
{
    func_00118AC0((unsigned int *)(p), g_00669D60 + 0x58, 4);
    func_00118AC0((unsigned int *)(p + 4), g_00669D60 + 0x60, 0x14);
    func_00118AC0((unsigned int *)(p + 0x18), g_00669D60 + 0x74, 0x14);
    func_00118AC0((unsigned int *)(p + 0x2C), g_00669D60 + 0x88, 0x90);
    func_00118AC0((unsigned int *)(p + 0xBC), g_00669D60 + 0x1C0, 0x40);
    func_00118AC0((unsigned int *)(p + 0xFC), g_00669D60 + 0x200, 4);
    func_00118AC0((unsigned int *)(p + 0x100), g_00669D60 + 0x204, 4);
    func_00118AC0((unsigned int *)(p + 0x104), g_00669D60 + 0x208, 4);
    func_00118AC0((unsigned int *)(p + 0x108), g_00669D60 + 0x214, 0x40);
    return p + 0x148;
}

void func_0019F920(u8 *d, const u8 *s);

/* 0x0019F750, 0xF4 bytes, matching. Loads them from `p`, then the scenario value from the save header. */
void func_0019F750(u8 *p)
{
    u8 h[0xC];

    func_00118AC0((unsigned int *)(g_00669D60 + 0x58), (u8 *)p, 4);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x60), p + 4, 0x14);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x74), p + 0x18, 0x14);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x88), p + 0x2C, 0x90);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x1C0), p + 0xBC, 0x40);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x200), p + 0xFC, 4);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x204), p + 0x100, 4);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x208), p + 0x104, 4);
    func_00118AC0((unsigned int *)(g_00669D60 + 0x214), p + 0x108, 0x40);
    func_0019F920(h, (const u8 *)PS2_PTR(func_002EFB00(0)));
    g_00669D81[0] = h[9];
}

/* 0x0019F850, 0xC4 bytes, matching. Writes the 12-byte save header (a count, the stage reached, the mode,
 * +0x5C, the stage, the scenario value, both players' officers); returns the end. */
u8 *func_0019F850(u8 *p)
{
    u8 h[0xC];

    *(u32 *)h = SET32(0x23C);
    *(u16 *)(h + 4) = (u16)SET32(0x238);
    h[6] = (u8)g_00669DB8[0];
    h[7] = (u8)SET32(0x5C);
    {
        u32 v;

        if (g_00669DB8[0] == 2)
            v = ((u32 *)(g_00669D60 + 0x60))[(int)SET32(0x238) % 5];
        else
            v = SET32(0x60);
        h[8] = (u8)v;
    }
    h[9] = g_00669D81[0];
    h[10] = (u8)PSET(0, 0x88);
    h[11] = (u8)PSET(1, 0x88);
    func_00118AC0((unsigned int *)(p), h, 0xC);
    return p + 0xC;
}

/* 0x0019F920, 0x1C bytes, matching. Copies a save header. */
void func_0019F920(u8 *d, const u8 *s)
{
    func_00118AC0((unsigned int *)(d), (u8 *)s, 0xC);
}

/* 0x0019F940, 0x8 bytes, matching. Sets the settings in use. */
void func_0019F940(u8 *p)
{
    g_0045D2F8_SET(p);
}

/* 0x0019F950, 0x8 bytes, matching. Nothing. */
void func_0019F950(u8 *img)
{
}

/* 0x0019F960, 0x10 bytes, matching. */
void func_0019F960(u8 *s)
{
    *(u32 *)(s + 0xC8D0) = 0;
}

/* 0x0019F970, 0x1C bytes, matching. */
void func_0019F970(u8 *p)
{
    func_002EFB70(PS2_ADDR(p));
}

/* 0x0019F990, 0x20 bytes, matching. */
void func_0019F990(u8 *s)
{
    func_0019F970(s + 0xC8D0);
}

u8 *func_0019FBA0(int k);
u8 *func_0019FBE0(void);

/* 0x0019F9B0, 0xD4 bytes, matching. Fills slot `k` of save image `s` (+6 the slot): its part, the
 * 0x1280-byte state at 0x0068DDE0, the 0x348-byte records and the 0x90-byte stable. */
void func_0019F9B0(u8 *s, int k)
{
    *(short *)(s + 6) = (short)k;
    func_0030D6B0(s + k * 0x94AC + 0x7A990);
    func_0011EB80(s + k * 0x1280 + 0x3A0, func_0019FBE0(), 0x1280);
    func_0011EB80(s + k * 0x348 + 0x3B20, func_0019FBA0(0), 0x348);
    func_0011EB80(s + k * 0x90 + 0x44F8, func_0019FBC0(0), 0x90);
}

/* 0x0019FA90, 0x68 bytes, matching. The same, and slot `k`'s second part. */
void func_0019FA90(u8 *s, int k)
{
    func_0019F9B0(s, k);
    func_0019F970(s + k * 0x1B830 + 0x28100);
}

/* 0x0019FB00, 0xC bytes, matching. */
u32 func_0019FB00(void)
{
    return SET16(6);
}

/* 0x0019FB10, 0x68 bytes, matching. Whether one of the three save slots holds a game. */
int func_0019FB10(void)
{
    int r = 0, k;

    for (k = 0; k < 3; k++) {
        if (!func_003270F0(func_001A1840(k)) == 0) {
            r = 1;
            break;
        }
    }
    return r;
}

/* 0x0019FB80, 0x10 bytes, matching. */
int func_0019FB80(void)
{
    return (*g_005DF9A0) != 0;
}

/* 0x0019FB90, 0x10 bytes, matching. */
int func_0019FB90(void)
{
    return g_006725B0[0] != 0;
}

/* 0x0019FBA0, 0x20 bytes, matching. Record `k` (0x38 bytes, settings +0x254). */
u8 *func_0019FBA0(int k)
{
    return g_00669D60 + 0x254 + k * 0x38;
}

/* 0x0019FBC0, 0x20 bytes, matching. Item `k` (0x24 bytes, settings +0x5A0; +0x13 its wearer's name). */
u8 *func_0019FBC0(int k)
{
    return g_00669D60 + 0x5A0 + k * 0x24;
}

/* 0x0019FBE0, 0xC bytes, matching. */
u8 *func_0019FBE0(void)
{
    return g_0068DDE0;
}

/* 0x0019FBF0, 0x24 bytes, matching. The settings in use (else the copy at +0x630). */
u8 *func_0019FBF0(void)
{
    if (g_0045D2F8 != 0)
        return g_0045D2F8;
    return g_00669D60 + 0x630;
}

/* 0x0019FC20, 0xC bytes, matching. */
u32 *func_0019FC20(void)
{
    return g_006725B0;
}

/* 0x0019FC30, 0x120 bytes, matching. Empties the four stable slots (state 4, no name). */
void func_0019FC30(void)
{
    int i, k;

    for (i = 0; i < 4; i++) {
        func_0019FBC0(i)[4] = 4;
        func_00120928((char *)func_0019FBC0(i) + 0x13, g_00425740);
        func_0019FBC0(i)[5] = 0;
        func_0019FBC0(i)[6] = 0;
        func_0019FBC0(i)[7] = 0;
        func_0019FBC0(i)[8] = 0;
        func_0019FBC0(i)[9] = 0;
        for (k = 0; k < 5; k++)
            func_0019FBC0(i)[k + 0xE] = 0;
        func_0019FBC0(i)[10] = 0;
        func_0019FBC0(i)[11] = 0;
        func_0019FBC0(i)[12] = 0;
        for (k = 0; k < 4; k++)
            func_0019FBC0(i)[0xD] &= ~(1 << k);
    }
}

/* A horse record (0x24 bytes) copied as a whole. */
typedef struct { u32 w[9]; } Horse36;

/* 0x0019FD50, 0x7C bytes, matching. Stable slot `k` gets horse `src` (with `k` in +4). */
void func_0019FD50(int k, u32 *src)
{
    u32 *d = (u32 *)func_0019FBC0(k);

    *(Horse36 *)d = *(Horse36 *)src;
    *(u8 *)(d + 1) = k;
}

extern const u32 g_00406A00[6], g_00406A20[6];   /* per horse kind: two unit values */
extern const u8 g_00406A40[16], g_00406A50[16], g_00406A60[16], g_00406A70[16], g_00406A80[16];
extern const int g_00406A90[16][5];      /* the special horses' five values (ints) */
typedef struct { u8 b[16]; } HorseRow;
typedef struct { int v[16][5]; } HorseVals;
extern const char *g_0042DF00[16];       /* the special horses' names */
extern const u8 g_00425750[][8];         /* per horse kind: +0, +1, +3 its base values */
extern const u8 g_00425770[4];           /* per coat */

void func_0011ED38(void *p, int c, u32 n);
int func_001A0670(void);
int func_001A06D0(void);

/* 0x0019FDD0, 0x208 bytes, matching. Horse `k`'s unit record in the officer table (0x1B3 + k): its ids
 * (0x2F1 + 2k, 0x2F2 + 2k), fixed values and those from the horse (+6 kind, +8, +10, +11, +12). */
void func_0019FDD0(int k)
{
    u32 a[6] = { 2, 2, 2, 3, 1, 1 };               /* (template at 0x00406A00) */
    u32 b[6] = { 0x82, 0x82, 0x82, 0x8C, 0x64, 0x64 }; /* (template at 0x00406A20) */
    short *r = (short *)((u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0)) + (k + 0x1B3) * 0x2C);
    int kind;

    kind = func_0019FBC0(k)[6];
    r[0] = k * 2 + 0x2F1;
    r[1] = k * 2 + 0x2F2;
    ((u8 *)r)[4] = 0;
    ((u8 *)r)[5] = 0xFA;
    ((u8 *)r)[6] = 0x3C;
    ((u8 *)r)[7] = 0x36;
    ((u8 *)r)[8] = 0;
    ((u8 *)r)[9] = 200;
    ((u8 *)r)[10] = 0;
    r[6] = func_0019FBC0(k)[10];
    r[7] = 0x50;
    r[8] = func_0019FBC0(k)[11] / 10;
    r[9] = 0x19;
    r[10] = (short)a[kind];
    r[11] = func_0019FBC0(k)[12];
    r[12] = (short)b[kind];
    {
        int v = func_0019FBC0(k)[8];

        r[13] = 4 - v / 2;
    }
    ((u8 *)r)[0x1C] = 0;
    ((u8 *)r)[0x1D] = 0;
    ((u8 *)r)[0x1E] = 0;
    ((u8 *)r)[0x1F] = 5;
    r[0x10] = 0xE9;
    ((u8 *)r)[0x22] = 0xFF;
    ((u8 *)r)[0x25] = 0;
    ((u8 *)r)[0x23] = 0xFF;
    ((u8 *)r)[0x26] = 0;
    ((u8 *)r)[0x24] = 0xFF;
    ((u8 *)r)[0x27] = 0;
    *(u32 *)(r + 0x14) = 0;
}

/* 0x0019FFE0, 0x3C bytes, matching. The four horses' unit records. */
void func_0019FFE0(void)
{
    int k;

    for (k = 0; k < 4; k++)
        func_0019FDD0(k);
}

/* 0x001A0020, 0x380 bytes, matching. Gives special horse `k` (below 16) into a free stable slot, with its
 * name and fixed values. */
void func_001A0020(u32 k)
{
    HorseRow t0, t1, t2, t3, t4;
    HorseVals t5;
    u16 lv;
    int i, s;
    int j;

    t0 = *(HorseRow *)g_00406A40;
    t1 = *(HorseRow *)g_00406A50;
    t2 = *(HorseRow *)g_00406A60;
    t3 = *(HorseRow *)g_00406A70;
    t4 = *(HorseRow *)g_00406A80;
    lv = (u8)k;
    t5 = *(HorseVals *)g_00406A90;
    if ((u8)lv >= 0xF)
        lv = 0xE;
    if ((int)k >= 0x10)
        return;
    if (func_001A06D0() == 0)
        return;
    s = func_001A0670();
    func_0019FBC0(s)[4] = (u8)s;
    func_00120928((char *)func_0019FBC0(s) + 0x13, g_0042DF00[k]);
    func_0019FBC0(s)[5] = (u8)lv;
    func_0019FBC0(s)[6] = (u8)((int)k / 4);
    func_0019FBC0(s)[7] = t0.b[k];
    *(u32 *)func_0019FBC0(s) = 99999;
    func_0019FBC0(s)[8] = 9;
    func_0019FBC0(s)[9] = t1.b[k];
    for (i = 0; i < 5; i++)
        func_0019FBC0(s)[i + 0xE] = (u8)t5.v[k][i];
    func_0019FBC0(s)[0x12] = 0xE;
    func_0019FBC0(s)[10] = t2.b[k];
    func_0019FBC0(s)[11] = t3.b[k];
    func_0019FBC0(s)[12] = t4.b[k];
    for (j = 0; j < 4; j++) {
        int on = 0;

        if (k == 0xD && j == 3)
            on = 1;
        if (k == 0xF && j == 2)
            on = 1;
        if (on)
            func_0019FBC0(s)[0xD] |= 1 << j;
        else
            func_0019FBC0(s)[0xD] &= ~(1 << j);
    }
}

/* 0x001A03A0, 0x284 bytes, matching. A random horse in `h` (kind `kind` when below 4, else 3 at 10% or
 * one of 0-2): its temper, values from its kind, coat, a random name; state 4. */
void func_001A03A0(u8 *h, u8 kind)
{
    const char *name;
    u32 k;

    func_0011ED38(h, 0, 0x24);
    if (RANDOM() % 100 < 10)
        h[6] = 3;
    else
        h[6] = RANDOM() % 3;
    if ((int)kind >= 0 && kind < 4)
        h[6] = kind;
    if (RANDOM() % 100 < 50)
        h[7] = 2;
    else if (RANDOM() % 100 < 30)
        h[7] = 0;
    else if (RANDOM() % 100 < 20)
        h[7] = 3;
    else if (RANDOM() % 100 < 10)
        h[7] = 4;
    else
        h[7] = 1;
    *(u32 *)h = 0;
    h[8] = 0;
    h[10] = g_00425750[h[6]][0];
    h[11] = g_00425750[h[6]][1];
    h[12] = g_00425750[h[6]][3];
    h[13] = 0;
    h[9] = RANDOM() & 3;
    h[5] = g_00425770[h[9]];
    for (k = 0; k < 5; k++)
        h[k + 0xE] = 0xFF;
    h[0x12] = 0xE;
    func_00372E60((unsigned int *)(&name), 1);
    func_00120928((char *)h + 0x13, name);
    h[4] = 4;
}

/* 0x001A0630, 0x1C bytes, matching. */
void func_001A0630(u8 *h, u8 kind)
{
    func_001A03A0(h, kind);
}

/* 0x001A0650, 0x1C bytes, matching. A random horse of any kind. */
void func_001A0650(u8 *h)
{
    func_001A03A0(h, 0xFF);
}

/* 0x001A0670, 0x54 bytes, matching. The first free stable slot (-1 for none). */
int func_001A0670(void)
{
    int k;

    for (k = 0; k < 4; k++) {
        if (func_0019FBC0(k)[4] == 4)
            return k;
    }
    return -1;
}

/* 0x001A06D0, 0x24 bytes, matching. Whether a stable slot is free. */
int func_001A06D0(void)
{
    return func_001A0670() != -1;
}

/* 0x001A0700, 0x54 bytes, matching. Whether the stable holds a horse. */
int func_001A0700(void)
{
    int k;

    for (k = 0; k < 4; k++) {
        if (func_0019FBC0(k)[4] != 4)
            return 1;
    }
    return 0;
}

static inline int trick_known(int k, int t)
{
    return ((1 << t) & func_0019FBC0(k)[0xD]) ? 1 : 0;
}

static inline int has_bits(int k, int b)
{
    return (b & func_0019FBC0(k)[0xD]) ? 1 : 0;
}

static inline int horse_flag(int k, int b)
{
    return (func_0019FBC0(k)[0xD] & b) ? 1 : 0;
}

/* 0x001A0760, 0x28C bytes, matching. Officer `id`'s horse `k` may learn a trick (bits 0-3 of +0xD; at
 * most two): the chance is (skill 0x12 + its +8 + its +7) x 5%; the trick is drawn by its
 * temper (+7 = 4: 0-3, else 0-1), never 2 with bit 3 nor 3 with bit 2. */
void func_001A0760(u32 id, int k)
{
    int j;
    int count;
    int roll;
    int skill;
    int temper;
    int pick;
    int bit;
    int trick;

    count = 0;
    for (j = 0; j < 4; j++) {
        if (trick_known(k, j))
            count++;
    }
    roll = (int)(RANDOM() % 100);
    skill = func_0036DBA0(id, 0x12);
    temper = func_0019FBC0(k)[7];
    skill += func_0019FBC0(k)[8];
    if (roll > (skill + temper) * 5)
        return;
    if (count >= 2)
        return;
    do {
        pick = (int)(RANDOM() % 10);
        if (func_0019FBC0(k)[7] == 4) {
            if (pick >= 0 && pick < 3)
                trick = 0;
            else if (pick >= 3 && pick < 6)
                trick = 1;
            else if (pick >= 6 && pick < 8)
                trick = 2;
            else
                trick = 3;
        } else {
            if (pick >= 0 && pick < 5)
                trick = 0;
            else
                trick = 1;
        }
        bit = 1 << trick;
    } while (has_bits(k, bit) || (horse_flag(k, 8) && trick == 2)
             || (horse_flag(k, 4) && trick == 3));
    if (has_bits(k, bit) == 0)
        func_0019FBC0(k)[0xD] |= bit;
}

extern const int g_00425780[4][5][5];    /* per kind and temper: growth ranges of +10 */
extern const int g_00425910[4][5][4];    /* the same for +11 */
extern const int g_00425A50[4][5][5];    /* the same for +12 */
extern const int g_00425BE0[10][5];      /* per horse level: its five values (+0xE) */
extern const int g_00425CB0[5];          /* the five values with trick 2 */

/* `v`, kept within 0-`max`. */
#define NOT_NEGATIVE(v) ((v) > 0 ? (v) : 0)
#define GROWN(v, max) (NOT_NEGATIVE(v) > (max) ? (max) : NOT_NEGATIVE(v))

/* The growth step of one value: `t` holds `n` ranges ([t[i], t[i + 1]) gives i + 1; `step` keeps its
 * value when the roll is outside them), moved up by skill 0x12 (while a range is left) and by skill
 * 8, kept within 0-`max`. The original leaves `step` unset when no range holds the first roll. */
#define GROWTH_STEP(t, n, max)                                                \
    {                                                                         \
        int roll = RANDOM() % 100, i, lv;                                     \
                                                                              \
        for (i = 0; i < (n); i++) {                                           \
            if (roll >= (t)[i] && roll < (t)[i + 1]) {                        \
                step = i + 1;                                                 \
                break;                                                        \
            }                                                                 \
        }                                                                     \
        lv = func_0036DBA0(id, 0x12);                                         \
        if (lv > 0 && func_0036DC80(id, 0x12) != 0) {                         \
            for (i = 0; i < lv; i++) {                                        \
                if (!(step < (n) && (t)[step + 1] != -1))                     \
                    break;                                                    \
                step++;                                                       \
            }                                                                 \
        }                                                                     \
        lv = func_0036DBA0(id, 8);                                            \
        if (lv > 0 && func_0036DC80(id, 8) != 0) {                            \
            step += lv;                                                       \
            step = GROWN(step, max);                                          \
        }                                                                     \
    }

/* Whether horse `k` knows trick `n`. */
static inline int has_trick(int k, int n)
{
    return ((1 << n) & func_0019FBC0(k)[0xD]) ? 1 : 0;
}

/* The number of tricks horse `k` knows. */
static inline int trick_count(int k)
{
    int i, n;

    for (i = 0, n = 0; i < 4; i++) {
        if (has_trick(k, i))
            n++;
    }
    return n;
}

/* 0x001A09F0, 0x800 bytes, matching. One level of growth for officer `id`'s horse `k` (kind `kind`,
 * temper `temper`): its three values +10 (up to 100), +11 (up to 50) and +12 (up to 240) grow
 * by steps drawn from the kind's ranges; it may learn a trick; its five values come from its
 * level (or fixed ones with trick 2). */
void func_001A09F0(u32 id, int k, u8 kind, int temper)
{
    int step;
    int i, n;

    GROWTH_STEP(g_00425780[kind][temper], 4, 8);
    func_0019FBC0(k)[10] = GROWN(step + func_0019FBC0(k)[10], 100);
    GROWTH_STEP(g_00425910[kind][temper], 3, 7);
    func_0019FBC0(k)[11] = GROWN(step + func_0019FBC0(k)[11], 50);
    GROWTH_STEP(g_00425A50[kind][temper], 4, 8);
    func_0019FBC0(k)[12] = GROWN(step + func_0019FBC0(k)[12], 240);

    if (func_0019FBC0(k)[7] >= 3 && func_0019FBC0(k)[7] <= 4) {
        int n, i;

        for (i = 0, n = 0; i < 4; i++) {
            if (has_trick(k, i))
                n++;
        }
        if (n < 2)
            func_001A0760(id, k);
    } else if (func_0019FBC0(k)[7] >= 0 && func_0019FBC0(k)[7] <= 2) {
        for (i = 0, n = 0; i < 4; i++) {
            if (has_trick(k, i))
                n++;
        }
        if (n == 0)
            func_001A0760(id, k);
    }
    if (has_trick(k, 2)) {
        for (i = 0; i < 5; i++)
            func_0019FBC0(k)[i + 0xE] = (u8)g_00425CB0[i];
    } else {
        for (i = 0; i < 5; i++)
            func_0019FBC0(k)[i + 0xE] = (u8)g_00425BE0[func_0019FBC0(k)[8]][i];
    }
}


#pragma push
#pragma always_inline on
/* The experience at which horse level `i` starts. */
static inline int level_start(int i)
{
    int start[10] = {0, 3000, 7500, 14000, 22500, 33000, 45500, 60000, 76500, 95000};

    return start[i];
}

/* The horse level of experience `e` (9 past the table). */
static inline int horse_level(int e)
{
    int i = 0, level = 0;

    for (; i < 9; i++) {
        if (e >= level_start(i) && e < level_start(i + 1)) {
            level = i;
            break;
        }
    }
    if (i >= 9)
        level = 9;
    return level;
}

/* Sets the level of horse `k` from its experience. */
static inline void horse_set_level(int k, int e)
{
    u8 level = horse_level(e);

    func_0019FBC0(k)[8] = level;
}

/* 0x001A11F0, 0x648 bytes, matching. Officer `id`'s horse `k` goes from `before` to `now` experience
 * (kept within 0-99999; the horse as it was copied to `old`): for each level gained it grows
 * (func_001A09F0). Whether it gained one. */
int func_001A11F0(u32 id, int k, int now, int before, u8 *old)
{
    int exp, n, up = 0;

    func_0011EB80(old, func_0019FBC0(k), 0x24);
    exp = (now > 0 ? now : 0) > 99999 ? 99999 : now > 0 ? now : 0;
    *(int *)func_0019FBC0(k) = exp;
    if (horse_level(before) < horse_level(now)) {
        int temper;
        u8 kind;

        up = 1;
        kind = func_0019FBC0(k)[6];
        temper = func_0019FBC0(k)[7];
        horse_set_level(k, now);
        for (n = 0; n < horse_level(now) - horse_level(before); n++)
            func_001A09F0(id, k, kind, temper);
    }
    return up;
}
#pragma pop


/* The save image (0x96C90 bytes): +0 the settings' first 8 bytes and +8 their next 0x50, +0x58
 * the 0x348-byte records, +0x3A0 three slots of the 0x1280-byte state, +0x3B20 their records,
 * +0x44F8 their stables, +0x46A8 the 0x8220-byte settings copy, +0xC8D0, +0x28100 three
 * 0x1B830-byte parts, +0x7A990 three 0x94AC-byte parts, +0x96C80 16 bytes. */
extern u8 g_005D30D0[0x96C90];
extern u8 g_0068F060[16];
extern u8 g_00669D50[16];                /* the 16 bytes just before the settings */

void func_001A1E00(u8 *img, int full);
void func_001A1EB0(u8 *dst);
void func_001A1FA0(u8 *dst);
void func_001A1AC0(void);

/* 0x001A1840, 0x28 bytes, matching. Save slot `k`'s state. */
u8 *func_001A1840(int k)
{
    return g_005D30D0 + 0x3A0 + k * 0x1280;
}

/* 0x001A1870, 0x38 bytes, matching. Save slot `k`'s record `i`. */
u8 *func_001A1870(int k, int i)
{
    return g_005D30D0 + 0x3B20 + k * 0x348 + i * 0x38;
}

/* 0x001A18B0, 0x30 bytes, matching. Save slot `k`'s horse `i`. */
u8 *func_001A18B0(int k, int i)
{
    return g_005D30D0 + 0x44F8 + k * 0x90 + i * 0x24;
}

/* 0x001A18E0, 0x24 bytes, matching. */
u8 *func_001A18E0(int k)
{
    return g_005D30D0 + 0x7A990 + k * 0x94AC;
}

/* 0x001A1910, 0x40 bytes, matching. */
u8 *func_001A1910(int k)
{
    return g_005D30D0 + 0x28100 + k * 0x1B830;
}

/* 0x001A1950, 0xC bytes, matching. */
u8 *func_001A1950(void)
{
    return g_005D30D0 + 0xC8D0;
}

/* 0x001A1960, 0x15C bytes. Prepares save image `img` for memory card operation `op` (slot
 * `k`), with its settings copy in use meanwhile. */
void func_001A1960(int op, u8 *img, int k)
{
    int f = 1;

    if ((u32)(op - 6) < 4)
        f = 0;
    func_001A1E00(img, f);
    func_0019F940(img + 0x46A8);
    if (op == 4) {
        func_003A4D70();
        func_0019F990(img);
    } else if (op == 3) {
        func_003A4D10(func_0036B310());
        func_0019F960(img);
    } else if (op == 6) {
        func_003A4BC0();
        func_0019F9B0(img, k);
    } else if (op == 7) {
        func_003A4D70();
        func_0019FA90(img, k);
    } else if (op == 8) {
        func_003A4C50(1);
    } else if (op == 9) {
        func_003A4C50(0);
    } else if (op == 2) {
        func_0019F950(img);
        func_003A4BA0();
    }
    func_0019F940(0);
}

/* 0x001A1AC0, 0x1C bytes, matching. */
void func_001A1AC0(void)
{
    func_0039EB00();
}

/* 0x001A1AE0, 0x40 bytes, matching. Takes a loaded save image (into the settings, with the records at
 * +0x58). */
void func_001A1AE0(u8 *src)
{
    func_0011EB80(g_005D30D0, src, 0x96C90);
    func_001A1FA0(g_00669D60);
    func_001A1AC0();
}

/* 0x001A1B20, 0x78 bytes, matching. Takes only the options and the settings copy of image `src`. */
void func_001A1B20(u8 *src)
{
    func_0011EB80(g_005D30D0 + 8, src + 8, 0x50);
    func_0011EB80(g_00669D60 + 8, g_005D30D0 + 8, 0x50);
    func_0011EB80(g_005D30D0 + 0x46A8, src + 0x46A8, 0x8220);
    func_0011EB80(g_00669D60 + 0x630, g_005D30D0 + 0x46A8, 0x8220);
}

/* 0x001A1BA0, 0x40 bytes, matching. Takes a loaded save image (with the current slot's records). */
void func_001A1BA0(u8 *src)
{
    func_0011EB80(g_005D30D0, src, 0x96C90);
    func_001A1EB0(g_00669D60);
    func_001A1AC0();
}

/* 0x001A1BE0, 0xF0 bytes, matching. Loads save slot `k` into the game: its part, state, records, the
 * 0x1B830-byte part and its four horses. */
void func_001A1BE0(int k)
{
    u32 i;

    SET16(6) = (u16)k;
    func_0030D580(func_001A18E0(k));
    func_0011EB80(func_0019FBE0(), func_001A1840(k), 0x1280);
    func_0011EB80(func_0019FBA0(0), func_001A1870(k, 0), 0x348);
    func_0011EB80(g_006725B0, func_001A1910(k), 0x1B830);
    for (i = 0; i < 4; i++)
        func_0011EB80(g_00669D60 + 0x5A0 + i * 0x24, func_001A18B0(k, i), 0x24);
    func_001A1AC0();
}

/* 0x001A1CD0, 0x34 bytes, matching. */
void func_001A1CD0(void)
{
    func_0011EB80(g_006725B0, func_001A1950(), 0x1B830);
}

/* 0x001A1D10, 0xEC bytes, matching. A new save: clears the settings (version 0x67, slot 0) and the
 * image, then fills the image and its three slots. */
void func_001A1D10(void)
{
    int k;

    func_0011ED38(g_00669D60, 0, 0x25310);
    SET16(4) = 0x67;
    SET16(6) = 0;
    func_001A28F0();
    func_003273E0();
    func_0039E820();
    func_0019FC30();
    func_003EA010();
    func_0011ED38(g_005D30D0, 0, 0x96C90);
    func_001A1E00(g_005D30D0, 1);
    for (k = 0; k < 3; k++) {
        func_0011EB80(func_001A1840(k), g_0068DDE0, 0x1280);
        func_0011EB80(func_001A1870(k, 0), g_00669D60 + 0x254, 0x348);
    }
    func_003A3260();
}

/* 0x001A1E00, 0xAC bytes, matching. Writes the settings into save image `img` (the records with
 * `full`). */
void func_001A1E00(u8 *img, int full)
{
    *(u32 *)img = SET32(0);
    *(u16 *)(img + 4) = SET16(4);
    *(u16 *)(img + 6) = SET16(6);
    func_0011EB80(img + 8, g_00669D60 + 8, 0x50);
    if (full != 0)
        func_0011EB80(img + 0x58, g_00669D60 + 0x254, 0x348);
    func_0011EB80(img + 0x46A8, g_00669D60 + 0x630, 0x8220);
    *(Q16A *)(img + 0x96C80) = *(Q16A *)g_0068F060;
}

/* 0x001A1EB0, 0xE4 bytes, matching. Reads the saved settings into `dst` (with the current slot's records
 * and horses). */
void func_001A1EB0(u8 *dst)
{
    *(u32 *)dst = *(u32 *)g_005D30D0;
    *(u16 *)(dst + 4) = *(u16 *)(g_005D30D0 + 4);
    *(u16 *)(dst + 6) = *(u16 *)(g_005D30D0 + 6);
    func_0011EB80(dst + 8, g_005D30D0 + 8, 0x50);
    func_0011EB80(dst + 0x254, g_005D30D0 + 0x3B20 + *(u16 *)(dst + 6) * 0x348, 0x348);
    func_0011EB80(dst + 0x5A0, g_005D30D0 + 0x44F8 + *(u16 *)(dst + 6) * 0x90, 0x90);
    func_0011EB80(dst + 0x630, g_005D30D0 + 0x46A8, 0x8220);
    *(Q16A *)(dst + 0x25300) = *(Q16A *)g_00669D50;
}

/* 0x001A1FA0, 0x98 bytes, matching. The same with the records at +0x58. */
void func_001A1FA0(u8 *dst)
{
    *(u32 *)dst = *(u32 *)g_005D30D0;
    *(u16 *)(dst + 4) = *(u16 *)(g_005D30D0 + 4);
    *(u16 *)(dst + 6) = *(u16 *)(g_005D30D0 + 6);
    func_0011EB80(dst + 8, g_005D30D0 + 8, 0x50);
    func_0011EB80(dst + 0x254, g_005D30D0 + 0x58, 0x348);
    func_0011EB80(dst + 0x630, g_005D30D0 + 0x46A8, 0x8220);
    *(Q16A *)(dst + 0x25300) = *(Q16A *)g_00669D50;
}

/* 0x001A2040, 0x2C bytes, matching. Takes the saved records. */
void func_001A2040(void)
{
    func_0011EB80(g_00669D60 + 0x254, g_005D30D0 + 0x58, 0x348);
}

extern u8 g_004281BF[], g_004281CF[], g_004281D7[], g_004281DF[], g_004281E7[], g_004281EF[], g_004281F7[];


/* Officer `id`'s stat `k`: its base, skill 9 (x `all`) and skill `k` (x `per`) and its weapon
 * bonuses. */
#define STAT_TOTAL(id, base, k, all, per)                                   \
    do {                                                                    \
        v = base;                                                           \
        if (func_0036DC80(id, 9) != 0)                                      \
            v += func_0036DBA0(id, 9) * (all);                              \
        if (func_0036DC80(id, k) != 0) {                                    \
            int n = func_0036DBA0(id, k);                                   \
            v += n * (per);                                                 \
        }                                                                   \
        return v + func_0019B410(id, k);                                    \
    } while (0)

/* 0x001A2070, 0xA8 bytes, matching. Officer `id`'s total life. */
int func_001A2070(u32 id)
{
    int v = func_002F39F0(id);

    if (func_0036DC80(id, 9) != 0) {
        int n = func_0036DBA0(id, 9);
        v += n * g_00428207[0];
    }
    if (func_0036DC80(id, 0) != 0) {
        int n = func_0036DBA0(id, 0);
        v += n * g_004281BF[0];
    }
    return v + func_0019B410(id, 0);
}

/* 0x001A2120, 0xA8 bytes, matching. Its total musou. */
int func_001A2120(u32 id)
{
    int v = func_002F4C40(id);

    if (func_0036DC80(id, 1) != 0) {
        int n = func_0036DBA0(id, 1);
        v += n * g_004281C7[0];
    }
    if (func_0036DC80(id, 9) != 0) {
        int n = func_0036DBA0(id, 9);
        v += n * g_00428207[0];
    }
    return v + func_0019B410(id, 1);
}

/* 0x001A21D0, 0xA0 bytes, matching. Its total attack. */
int func_001A21D0(u32 id)
{
    int v;

    STAT_TOTAL(id, func_002F4DD0(id), 2, 4, g_004281CF[0]);
}

/* 0x001A2270, 0xA0 bytes, matching. Its total defence. */
int func_001A2270(u32 id)
{
    int v;

    STAT_TOTAL(id, func_002F4F60(id), 3, 4, g_004281D7[0]);
}

/* 0x001A2310, 0xA0 bytes, matching. Stat 4. */
int func_001A2310(u32 id)
{
    int v;

    STAT_TOTAL(id, func_002F50F0(id), 4, 4, g_004281DF[0]);
}

/* 0x001A23B0, 0xA0 bytes, matching. Stat 5 (a speed). */
int func_001A23B0(u32 id)
{
    int v;

    STAT_TOTAL(id, func_002F5280(id), 5, 4, g_004281E7[0]);
}

/* 0x001A2450, 0xA0 bytes, matching. Stat 6 (a speed). */
int func_001A2450(u32 id)
{
    int v;

    STAT_TOTAL(id, func_002F5410(id), 6, 4, g_004281EF[0]);
}

/* 0x001A24F0, 0xA0 bytes, matching. Stat 7. */
int func_001A24F0(u32 id)
{
    int v;

    STAT_TOTAL(id, func_002F55A0(id), 7, 4, g_004281F7[0]);
}

/* 0x001A2590, 0x8 bytes, matching. Nothing. */
void func_001A2590(void)
{
}

/* 0x001A25A0, 0x38 bytes, matching. An empty loop of 0x69 turns (its body was removed). */
#pragma push
#pragma optimization_level 1
static void func_001A25A0(void)
{
    int k = 0;

    if (k < 0x69) {
        do {
            k++;
        } while (k < 0x69);
    }
}
#pragma pop

/* 0x001A25E0, 0x24 bytes, matching. */
void func_001A25E0(void)
{
    g_00669D81[0] = 2;
    func_001A25A0();
}

#pragma push
#pragma opt_unroll_loops on
/* 0x001A2610, 0xA4 bytes, matching. Pad `p`'s default button map (0x12 bytes each from settings +0x2C:
 * 16 entries 10 by default, then the actions' buttons). */
void func_001A2610(int p)
{
    int k = 0;
    u8 *m = g_00669D60 + p * 0x12;
    u8 *q = m;

    for (; k < 0x10; k++, q++)
        q[0x2C] = 10;
    m[0x33] = 0;
    m[0x30] = 1;
    m[0x31] = 2;
    m[0x2F] = 3;
    m[0x2E] = 4;
    m[0x32] = 5;
    m[0x2D] = 6;
    m[0x2C] = 7;
    m[0x37] = 8;
    m[0x35] = 9;
}
#pragma pop

/* 0x001A26C0, 0xA0 bytes, matching. Pad `p`'s default map and options (+0x3C, +0x3D bits 0-3). */
void func_001A26C0(int p)
{
    u8 *m;

    func_001A2610(p);
    m = g_00669D60 + p * 0x12;
    m[0x3C] = 0;
    UBIT(m[0x3D], 0) = 0;
    UBIT(m[0x3D], 1) = 1;
    UBIT(m[0x3D], 2) = 0;
    UBIT(m[0x3D], 3) = 1;
}

/* The option bits at +0x50 of the settings (b6: the subtitles). */
typedef struct {
    u8 b0 : 1, b1 : 3, b4 : 1, b5 : 1, b6 : 2;
    u8 c0 : 2, c2 : 2, c4 : 1, c5 : 3;
} Opt50;
extern Opt50 g_00669DB0[];
#define OPT (&g_00669DB0[0])

/* 0x001A2760, 0x18C bytes, matching. The default options: both pads, display flags, the volumes (15
 * each, applied) and the screen offset. */
void func_001A2760(void)
{
    int x, y;

    func_001A26C0(0);
    func_001A26C0(1);
    OPT->b0 = 0;
    OPT->b1 = 0;
    OPT->b4 = 1;
    OPT->b5 = 0;
    OPT->b6 = 1;
    OPT->c0 = 1;
    OPT->c2 = 2;
    func_0023C050(2);
    SET8(0x52) = 0xF;
    func_0017E0C0(0xF, 0);
    SET8(0x53) = 0xF;
    func_0023B530(0xF);
    SET8(0x54) = 0xF;
    func_0023AB70(0xF);
    OPT->c4 = 0;
    func_00100F90(&x, &y);
    SET8(0x55) = x;
    SET8(0x56) = y;
}

/* 0x001A28F0, 0x44 bytes, matching. The default options block (0x50 bytes at +8, its first word
 * 0x846). */
void func_001A28F0(void)
{
    func_00118850(g_00669D60 + 8, 0x50);
    SET32(8) = 0x846;
    func_001A2590();
    func_001A25E0();
    func_001A2760();
}

/* 0x001A2940, 0x8 bytes, matching. Nothing. */
void func_001A2940(void)
{
}

/* 0x001A2950, 0x8 bytes, matching. Nothing. */
void func_001A2950(void)
{
}

/* 0x001A2960, 0x8 bytes, matching. Nothing. */
void func_001A2960(void)
{
}
