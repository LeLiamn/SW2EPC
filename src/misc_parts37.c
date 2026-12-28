/*
 * misc_parts37.c - assorted small parts: treasure status page wrapper, a pack-offset builder, the
 * flying marker effects of the battle units (Bezier flights), an officer escort choice, Empire
 * window drawers (counts, tactics, item cells, memory card lists, option pages), Empire ranking
 * picks and a small id cache.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002E6800   /* the original caller here sees an int result */
int func_002E6800(int, int, int, float *);
#endif
#define SW2E_FILE_MISC_PARTS37_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Sony libc (not in src/). */
char *func_00120928(char *to, const char *from);          /* strcpy */
int func_001204B0(char *to, const char *format, ...);     /* sprintf */

/* Fixed words. */
#define W32(a) (*(int *)PS2_PTR(a))
#define U32(a) (*(u32 *)PS2_PTR(a))

/* The text table of the Empire screens (0x0043C120, PS2 addresses of strings). */
#define SCREEN_TEXT(k) ((const char *)PS2_PTR(U32(0x0043C120 + (k) * 4)))

/* The Empire game state block (func_002FC2C0) word k, as a native pointer. */
#define STATE_PTR(k) ((u8 *)PS2_PTR((u32)func_002FC2C0()[k]))

/* Memory card window data: font state, Empire screen texts, screen textures, layout tables. */
#ifdef SW2E_PC
#define CARD_C0 W32(0x0056CCA4)
#define CARD_C1 W32(0x0056CCA8)
#define CARD_C2 W32(0x0056CCAC)
#define CARD_C3 W32(0x0056CCB0)
#define CARD_W (*(float *)PS2_PTR(0x0056CCC0))
#define CARD_H (*(float *)PS2_PTR(0x0056CCC4))
#define CARD_TEXT(k) SCREEN_TEXT(k)
#define CARD_TEX U32(0x0045D7FC)
#define CARD_TITLE(m) (*(short *)PS2_PTR(0x0045B6D0 + (m) * 2))
#define CARD_XY0(i) ((short *)PS2_PTR(0x0045B6B8 + (i) * 4))
#define CARD_XY1(i) ((short *)PS2_PTR(0x0045B6C0 + (i) * 4))
#else
extern int g_0056CCA4[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];
extern float g_0056CCC0[], g_0056CCC4[];
extern u32 g_0043C120[];
extern u32 g_0045D7FC;
extern short g_0045B6D0[], g_0045B6B8[][2], g_0045B6C0[][2];
#define CARD_C0 (g_0056CCA4[0])
#define CARD_C1 (g_0056CCA8[0])
#define CARD_C2 (g_0056CCAC[0])
#define CARD_C3 (g_0056CCB0[0])
#define CARD_W (g_0056CCC0[0])
#define CARD_H (g_0056CCC4[0])
#define CARD_TEXT(k) ((const char *)g_0043C120[k])
#define CARD_TEX g_0045D7FC
#define CARD_TITLE(m) (g_0045B6D0[m])
#define CARD_XY0(i) (g_0045B6B8[i])
#define CARD_XY1(i) (g_0045B6C0[i])
#endif

/* ------------------------------------------------------------------------------------------ */

/* 0x002EF360, 0x24 bytes, matching. Treasure screen page wrapper: draws the status page
 * (func_002B6F80) with the screen's packs and keeps its result at 0x007A22BC. */
void func_002EF360(u32 pack, u32 pack2, void *a2, u32 mode, u8 sel, u8 cur)
{
    W32(0x007A22BC) = func_002B6F80((u8 *)PS2_PTR(pack), (u8 *)PS2_PTR(pack2), (int)PS2_ADDR(a2),
                                    (int)mode, sel, cur);
}

/* 0x002EFA70, 0x8C bytes, matching. Lays out 10 parts after a 0x30-byte header: word 1+i of the header
 * gets part i's offset from base + 0x30; each part's size comes from its builder in `fns`
 * (code addresses; a builder takes the current address and returns the end), rounded to 16. */
void func_002EFA70(u8 *base, u32 *fns)
{
#ifndef SW2E_PC
    u8 *cur = base + 0x30;
    int i;
    u32 *f = fns;
    u32 *o = (u32 *)base;

    for (i = 0; i < 10; i++) {
        u8 *(*fn)(u8 *) = (u8 *(*)(u8 *))*f;

        o[1] = cur - (base + 0x30);
        if (fn != 0)
            cur = fn(cur);
        cur = (u8 *)(((u32)cur + 0xF) & ~0xF);
        f++;
        o++;
    }
#else
    u32 start = PS2_ADDR(base) + 0x30;
    u32 cur = start;
    int i;

    for (i = 0; i < 10; i++) {
        u32 fn = fns[i];

        *(u32 *)(base + 4 + i * 4) = cur - start;
        if (fn != 0)
            cur = PS2_ADDR(((u8 *(*)(u8 *))PS2_FUNC(fn))((u8 *)PS2_PTR(cur)));
        cur = (cur + 0xF) & ~0xFu;
    }
#endif
}

#ifdef SW2E_PC
#define g_006A3D30 ((u8 *)PS2_PTR(0x006A3D30))   /* the battle officers */
#define g_00574DE0 ((u8 *)PS2_PTR(0x00574DE0))   /* the players' units */
#define g_005B4CC0 ((float *)PS2_PTR(0x005B4CC0))   /* each player's screen matrix */
#define g_005B4F00 ((float *)PS2_PTR(0x005B4F00))
#else
extern u8 g_006A3D30[], g_00574DE0[];
extern float g_005B4CC0[], g_005B4F00[];
#endif
/* The effects of the markers: 4 per kind (0x00413EC0, 0x18B = none), and the first of each kind. */
#ifdef SW2E_PC
#define g_00413EC0 ((int (*)[4])PS2_PTR(0x00413EC0))
#define g_00413F10 ((int *)PS2_PTR(0x00413F10))
#define g_0045CFE0 ((u8 *)PS2_PTR(0x0045CFE0))
#else
extern int g_00413EC0[][4];
extern int g_00413F10[];
extern u8 g_0045CFE0[8];
#endif

static inline int marker_effect(int kind, u8 i)
{
    return g_00413EC0[kind][i];
}

/* The Bezier control points of the markers: the first and second ones, alone on the screen and for each
 * of two players; and where each player's markers end (x, and y in half lines). */
#ifdef SW2E_PC
#define MARKER_PATHS(a) ((float (*)[4])PS2_PTR(a))
#define g_00413F30 MARKER_PATHS(0x00413F30)
#define g_00413F70 MARKER_PATHS(0x00413F70)
#define g_00413FB0 MARKER_PATHS(0x00413FB0)
#define g_00413FF0 MARKER_PATHS(0x00413FF0)
#define g_00414030 MARKER_PATHS(0x00414030)
#define g_00414070 MARKER_PATHS(0x00414070)
#define g_0076F380 ((int (*)[4])PS2_PTR(0x0076F380))
#define g_0076F360 ((int (*)[4])PS2_PTR(0x0076F360))
#define g_00669F60 ((u32 *)PS2_PTR(0x00669F60))
#else
extern float g_00413F30[][4], g_00413F70[][4], g_00413FB0[][4], g_00413FF0[][4], g_00414030[][4], g_00414070[][4];
extern int g_0076F380[][4], g_0076F360[][4];
extern u32 g_00669F60[];
#endif

/* The smaller of `a` and `b`. */
static inline float at_most(float a, float b)
{
    return !(b > a) ? b : a;
}

/* 0x002EFC80, 0x410 bytes, matching. Steps a flying marker record (8 records of 0x70 at 0x007A22C0):
 * each of its 4 markers moves on a cubic Bezier curve from the start point (+0x60) through two
 * control points (tables 0x413F30/0x413F70, or per player 0x413FB0.. / 0x414030.. with settings
 * flag 2 of 0x00669F60) to its slot on the screen (0x0076F380 / 0x0076F360 halved), written at
 * +0x20 + k * 0x10. Time +4 grows by 1/15 per frame; from 1.0 the markers are redrawn at their
 * slot (func_001C7F30), from 1.1333 their old effect is closed (flag 0x400) and from 1.4667 the
 * record is freed (func_002EFC40). */
void func_002EFC80(u8 *o)
{
    float pos[4], w[4], curve[4][4], m[4][4];
    u32 k;

    for (k = 0; k < 4; k++) {
        if (marker_effect(o[0x1D], k) != 0x18B) {
            float t = *(float *)(o + 4);
            float s;

            t = at_most(t, 1.0f);
            s = 1.0f - t;
            w[0] = s * (s * s);
            w[1] = s * (3.0f * t * s);
            w[2] = s * (3.0f * t * t);
            w[3] = t * (t * t);
            v4_copy(curve[0], o + 0x60);
            if ((g_00669F60[0] & 2) == 0) {
                v4_copy(curve[1], g_00413F30[k]);
                v4_copy(curve[2], g_00413F70[k]);
            } else if (o[0x1C] == 0) {
                v4_copy(curve[1], g_00413FB0[k]);
                v4_copy(curve[2], g_00413FF0[k]);
            } else if (o[0x1C] == 1) {
                v4_copy(curve[1], g_00414030[k]);
                v4_copy(curve[2], g_00414070[k]);
            }
            curve[3][0] = g_0076F380[o[0x1C]][k];
            curve[3][1] = g_0076F360[o[0x1C]][k] / 2;
            curve[3][2] = 0.0f;
            curve[3][3] = 1.0f;
            m4_copy(m, curve);
            m4_apply(o + 0x20 + k * 0x10, m, w);
        }
    }
    *(float *)(o + 4) += 0.06666666f;
    if (*(float *)(o + 4) >= 1.0f) {
        W32(0x70000D60) = 6;
        for (k = 0; k < 4; k++) {
            u8 *fx = (u8 *)PS2_PTR(*(u32 *)(o + 0xC + k * 4));
            int kind;

            if (fx != 0) {
                if (*(float *)(o + 4) >= 1.1333333f) {
                    *(u32 *)(fx + 0x34) |= 0x400;
                    *(u32 *)(o + 0xC + k * 4) = 0;
                }
                kind = marker_effect(o[0x1D], k);
                if (kind != 0x18B) {
                    pos[0] = g_0076F380[o[0x1C]][k];
                    pos[1] = g_0076F360[o[0x1C]][k] / 2;
                    pos[2] = 0.0f;
                    pos[3] = 1.0f;
                    func_001C7F30(kind + 1, pos, 0, 0x200);
                }
            }
        }
        W32(0x70000D60) = 0;
        if (*(float *)(o + 4) >= 1.4666667f)
            func_002EFC40((int)PS2_ADDR(o));
    }
}

/* 0x002F00F0, 0x2B4 bytes, matching. Starts a flying marker set `k` (0-4?) for player `who`: takes a free
 * record (func_002EFBC0), plays the unit's sounds/effects (func_001C8780 x 9, table 0x413F10),
 * then for each of the 4 markers of the kind (table 0x413EC0, 0x18B = none) projects the unit's
 * node 10 to the screen (player 0 matrix 0x005B4CC0, player 1 0x005B4F00), moves it by
 * (-1792, -1936), keeps it as the start point (+0x60) and opens the marker effect
 * (func_001C8340) whose handle goes to +0xC + k * 4. */
void func_002F00F0(int who, int k)
{
    u8 *unit;
    u8 *o;
    u32 i;
    int fx;
    int kind;
    float *p;
    float *second;
    u8 *node;

    unit = g_00574DE0 + who * 0x630;
    o = (u8 *)PS2_PTR(func_002EFBC0());
    if (o != 0) {
        o[0x1C] = who;
        o[0x1D] = k;
        *(float *)(o + 4) = 0.0f;
        if (*(int *)(unit + 0x11C) != 0) {
            fx = g_00413F10[k];
            W32(0x70000D60) = 0;
            for (i = 0; i < 7; i++)
                func_001C8780(fx, (int)PS2_ADDR(unit), g_0045CFE0[i], 0x208);
            func_001C8780(fx + 1, (int)PS2_ADDR(unit), 0, 0x208);
            func_001C8780(fx + 2, (int)PS2_ADDR(unit), 0xB, 0x208);
            for (i = 0, second = g_005B4F00; i < 4; i++) {
                kind = marker_effect(k, i);
                if (kind != 0x18B) {
                    p = (float *)(o + 0x20 + i * 0x10);
                    node = (u8 *)func_0016A170(unit, 10);
                    if (who == 1)
                        m4_apply(p, second, node + 0x30);
                    else
                        m4_apply(p, g_005B4CC0, node + 0x30);
                    v4_scale(p, p, 1.0f / p[3]);
                    p[0] -= 1792.0f;
                    p[1] -= 1936.0f;
                    p[2] = 0.0f;
                    v4_copy(o + 0x60, p);
                    W32(0x70000D60) = 0xE;
                    *(u32 *)(o + 0xC + i * 4) = PS2_ADDR(func_001C8340(kind, (u8 *)p, 0, 0x201));
                } else {
                    *(u32 *)(o + 0xC + i * 4) = 0;
                }
            }
        }
    }
}

/* 0x002F0410, 0x7C bytes, matching. 1 when `p`[0] lies in 20000..40000 or at 60000 and up, else 0
 * (moved here from gen21_180000.c: only func_002F0490 calls it). */
static int func_002F0410(float *param_1)
{
    float fVar2;
    u32 uVar1;

    fVar2 = *param_1;
    if (!(20000.0f <= fVar2))
        uVar1 = 0;
    else if (!(40000.0f <= fVar2))
        uVar1 = 1;
    else if (!(60000.0f <= fVar2))
        uVar1 = 0;
    else
        uVar1 = 1;
    return uVar1;
}

/* 0x002F0490, 0x34 bytes, matching. Runs func_002F0410 on the object's vector at +0x30 and returns its
 * result (the original keeps a call to func_002E6800 behind an always-taken branch). */
#pragma push
#pragma opt_propagation off
int func_002F0490(u8 *o)
{
#ifdef SW2E_PC
    return func_002F0410((float *)(o + 0x30));
#else
    float *v = (float *)(o + 0x30);
    int r = func_002F0410(v);
    int k = 6;

    if (k != 6)
        r = func_002E6800(r, k, 0, v);     /* (never: k is 6) */
    else
        return r;
    return r;
#endif
}
#pragma pop

#define g_7000015C U32(0x7000015C)   /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

#ifndef SW2E_PC
#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
#endif
/* 0x002F04D0, 0x33C bytes, matching. Escort choice of a troop (o: its record, +8 the officer it follows,
 * +0x10 its group, +0x14 its actor): clears its actor's state (+0x13C, vector +0x1D0) and looks
 * for the first battle officer (0x006A3D30.., ids 4-0x8E) with flag 0x8000. If found and that
 * officer's group is not flagged 2, follows it (func_00206290); within 600 units (flat
 * distance) picks one of 6 actions by chance (tables 0x414150, row by flag 0x200), else goes
 * near it (func_00207930). Otherwise drops the officer it followed. */
void func_002F04D0(u8 *o)
{
    float *from, *to;
    int chances[2][6] = { { 10, 20, 25, 20, 10, 15 }, { 25, 20, 15, 5, 20, 15 } };
    u8 *actor = (u8 *)PS2_PTR(*(u32 *)(o + 0x14));
    u8 *t;
    u32 id;

    *(u32 *)(actor + 0x13C) = 0;
    v4_copy(actor + 0x1D0, PS2_PTR(0x700000C0));
    t = g_006A3D30;
    id = 4;
    do {
        if ((*(u32 *)(t + 0xB8) & 0x8000) != 0)
            break;
        id++;
        t += 0xC0;
    } while (id < 0x8F);
    if (id >= 0x8F || (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 0x10)) + 0x84) & 2) != 0) {
        if (*(u32 *)(o + 0x10) != 0)
            *(u32 *)((u8 *)PS2_PTR(*(u32 *)(o + 0x10)) + 0x84) &= ~0x200;
        if (*(u32 *)(o + 8) != 0)
            *(u32 *)(o + 0xBC) &= ~2;
        *(u32 *)(o + 8) = 0;
        return;
    }
    if (*(u32 *)(o + 8) != PS2_ADDR(t))
        *(u32 *)(o + 0xBC) &= ~2;
    *(u32 *)(o + 8) = PS2_ADDR(t);
    func_00206290(o);
    to = (float *)((u8 *)PS2_PTR(*(u32 *)(t + 0x14)) + 0x40);
    from = (float *)((u8 *)PS2_PTR(*(u32 *)(o + 0x14)) + 0x40);
    if (v_distxz2(from, to) < 360000.0f) {
        u32 sum;
        u32 n;
        u32 r;
        int which;

        which = !((*(u32 *)(o + 0xB8) & 0x200) != 0);
        r = RANDOM() % 100;
        sum = 0;
        n = 0;
        do {
            sum += chances[which][n];
            if (r < sum)
                break;
            n++;
        } while (n < 6);
        *(u32 *)(o + 0xBC) &= 0xFFF8003F;
        o[0x7D] = 2;
        switch (n) {
        case 0: func_00204B60(o, 1); break;
        case 1: func_00271A10((int)PS2_ADDR(o), 0); break;
        case 2: func_00271A10((int)PS2_ADDR(o), 1); break;
        case 3: func_00271A10((int)PS2_ADDR(o), 2); break;
        case 4: func_00204B60(o, 2); break;
        case 5: func_00271A10((int)PS2_ADDR(o), 7); break;
        }
    } else {
        func_00207930(o);
    }
}
#ifndef SW2E_PC
#pragma pop
#endif

/* 0x00320120, 0x13C bytes, matching. Draws the current command menu's counts window: the menu's title
 * (func_0037EB40), its value box (func_0037E9F0, highlighted when func_003200B0 says so), the
 * clan amount of the chosen entry (func_00313DB0, at least 0) and, when the entry has an
 * officer (func_0031DFE0), that officer's name (func_003725A0). */
void func_00320120(void)
{
    u8 *m = STATE_PTR(0x1A5);
    int hi = 0;
    int v, who;
    u8 *t;

    if (func_003200B0(func_0031D690(m)) != 0)
        hi = 1;
    func_00388710();
    t = (u8 *)func_0030D7D0();
    func_0037EB40(t, (int)func_003890A0() + 7, *(int *)(m + 0x214));
    t = (u8 *)func_0030D7D0();
    func_0037E9F0((int)PS2_ADDR(t), func_0031D690(m), 0x154, 0x68, 0x80, hi);
    v = func_0031D690(m);
    v = func_00313DB0((u32)v, (int)func_00327D50());
    if (v < 0)
        v = 0;
    func_00383050((u8 *)func_0030D7D0(), 0x141, 0x34, 0, 1, v);
    v = func_0031D690(m);
    who = func_0031DFE0(v, (int)func_00327D50());
    if (who > -1)
        func_003838B0((int)PS2_ADDR(func_003725A0(who)), 1);
}

#ifndef SW2E_PC
typedef void (*TacticFn)(u32, u32);
#define TACTIC_FN(f) ((TacticFn)(f))
#endif

/* 0x0036F9D0, 0xE4 bytes, matching. Runs the start handler of side s / slot k's tactic (func_0036DD30)
 * when it is one of 0x15-0x1E (table 0x416040), then func_003AFD90. The third argument the
 * original callers pass is not read. */
void func_0036F9D0(u32 s, u32 k, u32 unused)
{
#ifndef SW2E_PC
    /* (the original's local table, initialised from its template at 0x00416040) */
    TacticFn fn[10] = {
        TACTIC_FN(func_0036E400), TACTIC_FN(func_0036E430), TACTIC_FN(func_0036E550),
        TACTIC_FN(func_0036E740), TACTIC_FN(func_0036EA60), TACTIC_FN(func_0036EC10),
        TACTIC_FN(func_0036ED70), TACTIC_FN(func_0036EEB0), TACTIC_FN(func_0036EEE0),
        TACTIC_FN(func_0036EF70)
    };
    u32 t = func_0036DD30(s, k);

    (void)unused;
    if (func_0036EFA0(t) != 0) {
        fn[t - 0x15](s, k);
        func_003AFD90();
    }
#else
    u32 t = func_0036DD30(s, k);

    (void)unused;
    if (func_0036EFA0(t) != 0) {
        ((void (*)(u32, u32))PS2_FUNC(U32(0x00416040 + (t - 0x15) * 4)))(s, k);
        func_003AFD90();
    }
#endif
}

/* 0x0036FAE0, 0xE4 bytes, matching. Same for the end handlers of the tactics (table 0x416070). */
void func_0036FAE0(u32 s, u32 k)
{
#ifndef SW2E_PC
    /* (the original's local table, initialised from its template at 0x00416070) */
    TacticFn fn[10] = {
        TACTIC_FN(func_0036E420), TACTIC_FN(func_0036E540), TACTIC_FN(func_0036E670),
        TACTIC_FN(func_0036E8C0), TACTIC_FN(func_0036EB30), TACTIC_FN(func_0036ED60),
        TACTIC_FN(func_0036EEA0), TACTIC_FN(func_0036EED0), TACTIC_FN(func_0036EF20),
        TACTIC_FN(func_0036EF90)
    };
    u32 t = func_0036DD30(s, k);

    if (func_0036EFA0(t) != 0) {
        fn[t - 0x15](s, k);
        func_003AFD90();
    }
#else
    u32 t = func_0036DD30(s, k);

    if (func_0036EFA0(t) != 0) {
        ((void (*)(u32, u32))PS2_FUNC(U32(0x00416070 + (t - 0x15) * 4)))(s, k);
        func_003AFD90();
    }
#endif
}

extern u32 g_0045D7C0;                    /* (small data) the current menu window */

/* 0x003764B0, 0x104 bytes, matching. Draws the current menu window (0x0045D7C0: +0 pack, +4 texture,
 * +8 picture, +0x3C/+0x40 position): its frame, its title, and while the parts are enabled
 * (+0x24, +0x28, +0x2C not negative; +0x44 != 4) its cursor (func_003E4300) and arrows
 * (func_003E43C0). */
void func_003764B0(void)
{
    u32 a = g_0045D7C0;
    u32 *w;

    if (a == 0)
        return;
    w = (u32 *)PS2_PTR(a);
    func_001ABE40((u8 *)PS2_PTR(((int *)w)[0]), ((int *)w)[2], ((int *)w)[15], ((int *)w)[16], 0, -1, -1, 0x80, 2, 0);
    w = (u32 *)PS2_PTR(g_0045D7C0);
    if ((int)w[9] < 0)
        return;
    func_002CBEC0(((int *)w)[1], ((int *)w)[15] + 0x10, ((int *)w)[16] + 0x10, 0, -1, -1, 2, 0x80);
    w = (u32 *)PS2_PTR(g_0045D7C0);
    if ((int)w[10] < 0 || w[17] == 4)
        return;
    func_003E4300(w[15] + w[4], w[16] + 0x10, 0, 2, w[13]);
    w = (u32 *)PS2_PTR(g_0045D7C0);
    if ((int)w[11] < 0)
        return;
    func_003E43C0(w[19] + 0x10, w[20] + 0x34, 0, 2, w[11]);
}

/* 0x003765C0, 0xF4 bytes, matching. Same window drawn with the other set of parts (func_003E4500,
 * func_003E4540, func_003E4610). */
void func_003765C0(void)
{
    u32 a = g_0045D7C0;
    u32 *w;

    if (a == 0)
        return;
    w = (u32 *)PS2_PTR(a);
    func_001ABE40((u8 *)PS2_PTR(((int *)w)[0]), ((int *)w)[2], ((int *)w)[15], ((int *)w)[16], 0, -1, -1, 0x80, 2, 0);
    w = (u32 *)PS2_PTR(g_0045D7C0);
    if ((int)w[9] < 0)
        return;
    func_003E4500(w[15] + 0x10, w[16] + 0x10, 0, 2);
    w = (u32 *)PS2_PTR(g_0045D7C0);
    if ((int)w[10] < 0 || w[17] == 4)
        return;
    func_003E4540(w[15] + w[4], w[16] + 0x10, 0, 2, w[13]);
    w = (u32 *)PS2_PTR(g_0045D7C0);
    if ((int)w[11] < 0)
        return;
    func_003E4610(w[19] + 0x10, w[20] + 0x34, 0, 2, w[11]);
}

typedef struct {
    int n[14];
} ItemGroupSizes;

#ifndef SW2E_PC
extern ItemGroupSizes g_00417480[];      /* the item groups' sizes */
#endif
extern int g_004593A8[];                 /* the special items' cells */

/* 0x00381CA0, 0x144 bytes, matching. Draws the icon of item `k` from pack `pack` (PS2 address): the item
 * groups (sizes at 0x417480, 13 groups) give the picture 0x1E + group and the cell inside it;
 * cell 8 of an item with `b` set uses picture 0x2B cell 0; items 90-98 and 101 use picture
 * 0x29 with their cell from table 0x004593A8. Cells are 24 pixels wide. */
void func_00381CA0(int pack, int x, int y, int k, int b)
{
    ItemGroupSizes sizes;
    int pic = x, i, item;
    int special, in_range;

#ifdef SW2E_PC
    sizes = *(ItemGroupSizes *)PS2_PTR(0x00417480);
#else
    sizes = g_00417480[0];
#endif
    item = k;
    for (i = 0; i < 13; i++) {
        if (k < sizes.n[i]) {
            pic = i + 0x1E;
            break;
        }
        k -= sizes.n[i];
    }
    if (b != 0 && k == 8) {
        pic = 0x2B;
        k = 0;
    }
    special = 1;
    in_range = 0;
    if (item < 0x5A)
        ;
    else if (item < 0x63)
        in_range = 1;
    if (in_range == 0 && item != 0x65)
        special = 0;
    if (special != 0) {
        k = g_004593A8[item];
        pic = 0x29;
    }
    func_001ABEA0((u8 *)PS2_PTR(pack), pic, x, y, 0, 0x60, 0x18, 0, k * 24 + 2, 0x60, 0x16, 0x80,
                  1, 0);
}

/* 0x00383A80, 0x2C bytes, matching. Draws picture 0xD4 + k of pack `pack` (PS2 address) at (x, y) with
 * the given size/alpha arguments of func_001ABE40. */
void func_00383A80(int pack, u32 k, int x, int y, int a4, int a5, int a6, int a8)
{
    func_001ABE40((u8 *)PS2_PTR(pack), (int)(k & 0xFF) + 0xD4, x, y, a4, a5, a6, 0x80, a8, 0);
}

extern u8 g_007BA8B0[];

/* 0x0039AAB0, 0x16C bytes, matching. Address of slot `param_1` (1-3, 4-6: side [0]; 8-10, 11-13: side
 * [4]; 14-19: shared) in the block at 0x7BA8B0. */
static int func_0039AAB0(int param_1)
{
    if (param_1 >= 1 && param_1 < 4)
        return PS2_ADDR((u8 *)&((short (*)[3])g_007BA8B0)[*(int *)g_007BA8B0][param_1 - 1] + 0x78);
    if (param_1 >= 4 && param_1 < 7)
        return PS2_ADDR((u8 *)&((short (*)[3])g_007BA8B0)[*(int *)g_007BA8B0][param_1 - 4] + 0x10E);
    if (param_1 >= 8 && param_1 < 11)
        return PS2_ADDR((u8 *)&((short (*)[3])g_007BA8B0)[*(int *)(g_007BA8B0 + 4)][param_1 - 8] + 0x78);
    if (param_1 >= 11 && param_1 < 14)
        return PS2_ADDR((u8 *)&((short (*)[3])g_007BA8B0)[*(int *)(g_007BA8B0 + 4)][param_1 - 11] + 0x10E);
    if (param_1 >= 14 && param_1 < 20)
        return PS2_ADDR((u8 *)((short *)g_007BA8B0 + (param_1 - 14)) + 0x1A4);
    return 0;
}

/* 0x0039AD50, 0x4C bytes, matching. Swaps the entries (16-bit) of the current slot (0x007BA8C4) and slot
 * `slot` (func_0039AAB0 gives their addresses), then refreshes the list (func_0039AC20,
 * func_0039A880). */
void func_0039AD50(int slot)
{
    short *a = (short *)PS2_PTR(func_0039AAB0(W32(0x007BA8C4)));
    short *b = (short *)PS2_PTR(func_0039AAB0(slot));
    short v = *a;

    *a = *b;
    *b = v;
    func_0039AC20();
    func_0039A880(0);
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0039EFB0, 0x90 bytes, matching. Opens the 7-entry window `k` (func_00388200(1, k)) with entry i
 * enabled when count i of the current menu (st[0x1A5] +0x1E0..) is positive. */
void func_0039EFB0(int k)
{
    u8 *m = STATE_PTR(0x1A5);
    int on[7];
    int i;

    for (i = 0; i < 7; i++)
        on[i] = 0 < *(int *)(m + 0x1E0 + i * 4);
    func_00388200(1, k);
    func_003882C0(on);
}
#pragma pop

/* Shows memory card help text `k` (texts 0x43C120) in the 6/16 style, then restores style 5. */
static inline void card_help(u32 k, int alpha)
{
    CARD_C0 = 6;
    CARD_C1 = 6;
    CARD_C2 = 6;
    CARD_C3 = 6;
    CARD_W = 16.0f;
    CARD_H = 16.0f;
    func_00146B40((const u8 *)CARD_TEXT(k), 0x18, 0xDE, 0x1D8, 0x10, alpha, 0);
    CARD_W = 16.0f;
    CARD_H = 16.0f;
    CARD_C0 = 5;
    CARD_C1 = 5;
    CARD_C2 = 5;
    CARD_C3 = 5;
}

/* 0x003B4180, 0x5A0 bytes, matching. Draws the memory card options window (st +0x20: open state, `press`
 * 1 advances states 0 and 2): while closed or closing (0, 2, 3) only the box `rect` and the
 * help of the current row; when open the panel (func_001A3C20), the title of `mode`
 * (0x0045B6D0), the slot choice (func_003B4E50), two choices of `sel0` (0x0045B6B8) and three
 * of `sel1` (0x0045B6C0) from the screen textures (0x0045D7FC), the row marks, lines and the
 * help of the row (texts 0x2D7 + sel0 in mode 0, 0x2D9 + sel1 in mode 1). */
void func_003B4180(int alpha, int mode, int sel0, int sel1, int *p5, u16 *rect, u8 *st, int press)
{
    int i;

    if ((st[0x20] == 0 || st[0x20] == 2) && press == 1)
        st[0x20]++;
    if (st[0x20] == 0 || (u32)(st[0x20] - 2) < 2) {
        func_002C7310((short)rect[0], (short)rect[1], 0, (short)rect[2], (short)rect[3], 0x80, 1);
        if (mode == 0)
            card_help(sel0 + 0x2D7, alpha);
        else if (mode == 1)
            card_help(sel1 + 0x2D9, alpha);
        return;
    }
    func_001A3C20(0, 0x8A, 0, 0x200, 0x6C, 0x80, alpha);
    func_002C6040(-0x3C, CARD_TITLE(mode), 0x100, 0x20, alpha, 0x80);
    func_003B4E50(0x18, 0x9A, 0, alpha, 0, mode == 0, (*p5 != 0) ^ 1);
    for (i = 0; i < 2; i++) {
        func_001ABEA0((u8 *)PS2_PTR(CARD_TEX), sel0 == i ? 0xE : 0xD, CARD_XY0(i)[0], CARD_XY0(i)[1], 0,
                      0x58, 0x20, 0, i * 0x20, 0x58, 0x20, 0x80, alpha, 0);
    }
    func_003B3E70(CARD_TEX, 5, 0x18, 0xBA, 0, 0x80, 0x20, 0, 0, mode == 1);
    for (i = 0; i < 3; i++) {
        func_001ABEA0((u8 *)PS2_PTR(CARD_TEX), sel1 == i ? 7 : 6, CARD_XY1(i)[0], CARD_XY1(i)[1], 0,
                      0x58, 0x20, 0, i * 0x20, 0x58, 0x20, 0x80, alpha, 0);
    }
    func_002CA490(0, 0xBA, 0, 0x200, 8, 0x80, 1);
    func_002CA490(0, 0xDA, 0, 0x200, 8, 0x80, 1);
    func_003B3E70(CARD_TEX, 10, 0x18, 0x144, 0, 0x78, 0x18, 0, 0, mode == 2);
    if (mode == 0)
        card_help(sel0 + 0x2D7, alpha);
    else if (mode == 1)
        card_help(sel1 + 0x2D9, alpha);
}

/* 0x003BC150, 0x2F8 bytes, matching. Picks the 4 strongest other officers of the player's clan
 * (func_002F4080 == func_00327D50, not the shown one (+0x724 of func_003B5E90), not of the last
 * rank func_00327C70() - 1), strongest first by func_002F34E0 (table 0x41C400 holds 0x19F =
 * none), and fills their 4 rows (0x20 bytes from +0x120 of func_00329850): portrait slot 9 + k
 * (func_003BA8F0), value (func_00327140), byte func_00327170, the level from the 4 limits at
 * +0x5A0 (stride 0x18; kept from the previous row when none applies, at most 4) and a mark
 * (+0x127) when slot 9 + k shows item 8 (func_003BAB40 / func_003BB660). */
/* Whether `v` is an officer id (0-0x19E). */
static inline int officer_ok(int v)
{
    return v >= 0 && v < 0x19F;
}

#pragma push
#pragma opt_propagation off
void func_003BC150(void)
{
    u8 *a = func_003B5E90();
    u8 *b = func_00329850();
    u32 shown = *(u32 *)(a + 0x724);
    u32 best[4] = { 0x19F, 0x19F, 0x19F, 0x19F };   /* (template at 0x0041C400) */
    int id;
    u32 k;
    u32 *p2;
    u8 level;
    u32 clan;
    u32 *p;
    u8 *row;
    u32 k2;

    clan = func_00327D50();
    level = 0;
    for (id = 0; id < 0x19F; id++) {
        if ((u32)func_002F4080((u32)id) != clan || shown == (u32)id)
            continue;
        if ((int)func_002F33F0((u32)id) == (int)func_00327C70() - 1)
            continue;
        k = 0;
        p = best;
        do {
            if (*p == 0x19F) {
                best[k] = (u32)id;
                break;
            }
            if ((int)func_002F34E0(*p) < (int)func_002F34E0((u32)id)) {
                if (k == 0) {
                    best[3] = best[2];
                    best[2] = best[1];
                    best[1] = best[0];
                } else if (k == 1) {
                    best[3] = best[2];
                    best[2] = best[1];
                } else {
                    best[3] = best[2];
                }
                best[k] = (u32)id;
                break;
            }
            p++;
        } while (++k < 4);
    }
    k2 = 0;
    p2 = best;
    row = b;
    do {
        u32 who, value;
        u8 j;
        int extra;

        if (!officer_ok(*(int *)p2))
            goto next;
        func_003BA8F0((int)k2 + 9, (int)*p2, -1, -1, -1);
        who = func_002F3380(*p2);
        value = (u32)func_00327140((int)func_00327C00(), (int)who);
        extra = func_00327170((int)who);
        j = 0;
        do {
            u32 lim;

            if (j >= 4)
                break;
            lim = *(u32 *)(b + j * 0x18 + 0x5A0);
            if (lim == 0)
                goto more;
            if (lim != 0) {
                if (lim <= value)
                    level = j;
                if (lim > value)
                    break;
            }
more:       ;
        } while (++j < 5);
        if ((u8)level >= 5)
            level = 4;
        row[0x125] = (u8)level;
        *(u32 *)(row + 0x120) = value;
        row[0x124] = (u8)extra;
        row[0x127] = 0;
        if (func_003BAB40(8) != 0 && func_003BB660((k2 + 9) & 0xFF, 8) != 0)
            row[0x127] = 1;
next:
        p2++;
        row += 0x20;
    } while (++k2 < 4);
}
#pragma pop

