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

#define SW2E_FILE_MISC_PARTS37_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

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

/* out = m (4 columns of 4 floats) times v, as the VU0 vmula/vmadda chain computes it. */
static void mat_vec(float *out, const float *m, const float *v)
{
    int i;

    for (i = 0; i < 4; i++)
        out[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i] * v[3];
}

/* 0x002EFC80, 0x410 bytes. Steps a flying marker record (8 records of 0x70 at 0x007A22C0):
 * each of its 4 markers moves on a cubic Bezier curve from the start point (+0x60) through two
 * control points (tables 0x413F30/0x413F70, or per player 0x413FB0.. / 0x414030.. with settings
 * flag 2 of 0x00669F60) to its slot on the screen (0x0076F380 / 0x0076F360 halved), written at
 * +0x20 + k * 0x10. Time +4 grows by 1/15 per frame; from 1.0 the markers are redrawn at their
 * slot (func_001C7F30), from 1.1333 their old effect is closed (flag 0x400) and from 1.4667 the
 * record is freed (func_002EFC40). */
void func_002EFC80(u8 *o)
{
    float ctl1[4] = { 0.0f, 0.0f, 0.0f, 0.0f }, ctl2[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    u32 k;

    for (k = 0; k < 4; k++) {
        float t, s, w[4], m[16], end[4];
        int i, half;

        if (W32(0x00413EC0 + o[0x1D] * 0x10 + (k & 0xFF) * 4) == 0x18B)
            continue;
        t = *(float *)(o + 4);
        if (1.0f <= t) {
            t = 1.0f;
            s = 0.0f;
        } else {
            s = 1.0f - t;
        }
        w[0] = s * s * s;
        w[1] = s * (3.0f * t * s);
        w[2] = s * (3.0f * t * t);
        w[3] = t * t * t;
        /* the control points stay from the previous marker when no table applies */
        if ((U32(0x00669F60) & 2) == 0) {
            for (i = 0; i < 4; i++) {
                ctl1[i] = *(float *)PS2_PTR(0x00413F30 + k * 0x10 + i * 4);
                ctl2[i] = *(float *)PS2_PTR(0x00413F70 + k * 0x10 + i * 4);
            }
        } else if (o[0x1C] == 0) {
            for (i = 0; i < 4; i++) {
                ctl1[i] = *(float *)PS2_PTR(0x00413FB0 + k * 0x10 + i * 4);
                ctl2[i] = *(float *)PS2_PTR(0x00413FF0 + k * 0x10 + i * 4);
            }
        } else if (o[0x1C] == 1) {
            for (i = 0; i < 4; i++) {
                ctl1[i] = *(float *)PS2_PTR(0x00414030 + k * 0x10 + i * 4);
                ctl2[i] = *(float *)PS2_PTR(0x00414070 + k * 0x10 + i * 4);
            }
        }
        half = W32(0x0076F360 + o[0x1C] * 0x10 + k * 4) / 2;
        end[0] = (float)W32(0x0076F380 + o[0x1C] * 0x10 + k * 4);
        end[1] = (float)half;
        end[2] = 0.0f;
        end[3] = 1.0f;
        for (i = 0; i < 4; i++) {
            m[i] = *(float *)(o + 0x60 + i * 4);
            m[4 + i] = ctl1[i];
            m[8 + i] = ctl2[i];
            m[12 + i] = end[i];
        }
        mat_vec((float *)(o + 0x20 + k * 0x10), m, w);
    }
    *(float *)(o + 4) = *(float *)(o + 4) + 0.06666667f;
    if (*(float *)(o + 4) < 1.0f)
        return;
    W32(0x70000D60) = 6;
    for (k = 0; k < 4; k++) {
        u32 fx = *(u32 *)(o + 0xC + k * 4);
        int kind;

        if (fx == 0)
            continue;
        if (!(*(float *)(o + 4) < 1.1333333f)) {
            *(u32 *)((u8 *)PS2_PTR(fx) + 0x34) |= 0x400;
            *(u32 *)(o + 0xC + k * 4) = 0;
        }
        kind = W32(0x00413EC0 + o[0x1D] * 0x10 + (k & 0xFF) * 4);
        if (kind != 0x18B) {
            float pos[4];

            pos[0] = (float)W32(0x0076F380 + o[0x1C] * 0x10 + k * 4);
            pos[1] = (float)(W32(0x0076F360 + o[0x1C] * 0x10 + k * 4) / 2);
            pos[2] = 0.0f;
            pos[3] = 1.0f;
            func_001C7F30(kind + 1, pos, 0, 0x200);
        }
    }
    W32(0x70000D60) = 0;
    if (!(*(float *)(o + 4) < 1.4666667f))
        func_002EFC40((int)PS2_ADDR(o));
}

/* 0x002F00F0, 0x2B4 bytes. Starts a flying marker set `k` (0-4?) for player `who`: takes a free
 * record (func_002EFBC0), plays the unit's sounds/effects (func_001C8780 x 9, table 0x413F10),
 * then for each of the 4 markers of the kind (table 0x413EC0, 0x18B = none) projects the unit's
 * node 10 to the screen (player 0 matrix 0x005B4CC0, player 1 0x005B4F00), moves it by
 * (-1792, -1936), keeps it as the start point (+0x60) and opens the marker effect
 * (func_001C8340) whose handle goes to +0xC + k * 4. */
void func_002F00F0(int who, int k)
{
    u32 unit = 0x00574DE0 + who * 0x630;
    u8 *o;
    u32 i;

    o = (u8 *)PS2_PTR(func_002EFBC0());
    if (PS2_ADDR(o) == 0)
        return;
    o[0x1C] = (u8)who;
    o[0x1D] = (u8)k;
    *(float *)(o + 4) = 0.0f;
    if (W32(unit + 0x11C) != 0) {
        int fx = W32(0x00413F10 + k * 4);

        W32(0x70000D60) = 0;
        for (i = 0; i < 7; i++)
            func_001C8780(fx, (int)unit, *(u8 *)PS2_PTR(0x0045CFE0 + i), 0x208);
        func_001C8780(fx + 1, (int)unit, 0, 0x208);
        func_001C8780(fx + 2, (int)unit, 0xB, 0x208);
        for (i = 0; i < 4; i++) {
            int kind = W32(0x00413EC0 + k * 0x10 + (i & 0xFF) * 4);
            float *p, *node, inv;
            int c;

            if (kind == 0x18B) {
                *(u32 *)(o + 0xC + i * 4) = 0;
                continue;
            }
            p = (float *)(o + 0x20 + i * 0x10);
            node = func_0016A170(PS2_PTR(unit), 10);
            if (who == 1)
                mat_vec(p, (float *)PS2_PTR(0x005B4F00), node + 12);
            else
                mat_vec(p, (float *)PS2_PTR(0x005B4CC0), node + 12);
            inv = 1.0f / p[3];
            for (c = 0; c < 4; c++)
                p[c] = p[c] * inv;
            p[0] = p[0] - 1792.0f;
            p[1] = p[1] - 1936.0f;
            p[2] = 0.0f;
            for (c = 0; c < 4; c++)
                *(float *)(o + 0x60 + c * 4) = p[c];
            W32(0x70000D60) = 0xE;
            *(u32 *)(o + 0xC + i * 4) = PS2_ADDR(func_001C8340(kind, (u8 *)p, 0, 0x201));
        }
    }
}

/* 0x002F0490, 0x34 bytes. Runs func_002F0410 on the object's vector at +0x30 and returns its
 * result (the original keeps a call to func_002E6800 behind an always-taken branch). */
int func_002F0490(u8 *o)
{
    return func_002F0410((float *)(o + 0x30));
}

/* 0x002F04D0, 0x33C bytes. Escort choice of a troop (o: its record, +8 the officer it follows,
 * +0x10 its group, +0x14 its actor): clears its actor's state (+0x13C, vector +0x1D0) and looks
 * for the first battle officer (0x006A3D30.., ids 4-0x8E) with flag 0x8000. If found and that
 * officer's group is not flagged 2, follows it (func_00206290); within 600 units (flat
 * distance) picks one of 6 actions by chance (tables 0x414150, row by flag 0x200), else goes
 * near it (func_00207930). Otherwise drops the officer it followed. */
void func_002F04D0(u8 *o)
{
    int chances[12];
    u8 *actor = (u8 *)PS2_PTR(*(u32 *)(o + 0x14));
    u8 *t = (u8 *)PS2_PTR(0x006A3D30);
    u32 id;
    int i;

    for (i = 0; i < 12; i++)
        chances[i] = W32(0x00414150 + i * 4);
    *(u32 *)(actor + 0x13C) = 0;
    for (i = 0; i < 4; i++)
        *(u32 *)(actor + 0x1D0 + i * 4) = U32(0x700000C0 + i * 4);
    for (id = 4; id < 0x8F; id++, t += 0xC0) {
        if ((*(u32 *)(t + 0xB8) & 0x8000) != 0)
            break;
    }
    if (id < 0x8F && (*(u32 *)((u8 *)PS2_PTR(*(u32 *)(t + 0x10)) + 0x84) & 2) == 0) {
        float *a, *b, dx, dz, d;

        if (*(u32 *)(o + 8) != PS2_ADDR(t))
            *(u32 *)(o + 0xBC) &= ~2u;
        *(u32 *)(o + 8) = PS2_ADDR(t);
        func_00206290(o);
        a = (float *)((u8 *)PS2_PTR(*(u32 *)(o + 0x14)) + 0x40);
        b = (float *)((u8 *)PS2_PTR(*(u32 *)(t + 0x14)) + 0x40);
        dx = b[0] - a[0];
        dz = b[2] - a[2];
        d = dx * dx + dz * dz;
        if (d < 360000.0f) {
            u32 seed, r, sum = 0;
            int *row = chances + ((*(u32 *)(o + 0xB8) & 0x200) == 0) * 6;
            u32 n;

            seed = U32(0x7000015C) * 0x41C64E6D + 0x3039;
            U32(0x7000015C) = seed;
            r = ((seed >> 16) & 0xFFFF) % 100;
            for (n = 0; n < 6; n++) {
                sum += row[n];
                if (r < sum)
                    break;
            }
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
    } else {
        u32 g = *(u32 *)(o + 0x10);

        if (g != 0)
            *(u32 *)((u8 *)PS2_PTR(g) + 0x84) &= ~0x200u;
        if (*(u32 *)(o + 8) != 0)
            *(u32 *)(o + 0xBC) &= ~2u;
        *(u32 *)(o + 8) = 0;
    }
}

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

/* 0x0036FBE0, 0x38 bytes. Stores three bytes in the record func_0036FBD0 returns. */
void func_0036FBE0(int kind, u32 k, u32 h)
{
    func_0036FBD0()[0] = (u8)kind;
    func_0036FBD0()[1] = (u8)k;
    func_0036FBD0()[2] = (u8)h;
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

/* 0x0038A010, 0x31C bytes. Command step of the current menu (m: menu, +0x68C entry, 0x184
 * bytes each from +0x7C, +0x690 step): from step 4, while the step lies in the window of the
 * command's message (func_00389D60 start, func_00389AC0 length), copies the chosen pair (+0x80
 * of the entry, index func_00389D90) to `pair`; when its order (pair[2]) is not set yet, sorts
 * the pair (func_00318A90), keeps it in the entry, notes whether the bigger value is at least
 * twice the smaller (+0x78) and refreshes the window (func_00389E40). Then formats the
 * message with the two names (func_002F2890) into the entry (+0xFC), stores the steps left
 * in *left and returns 1; otherwise returns 0. Kinds 0x28-0x2A of the menu force *kind to
 * 0x24-0x26. */
int func_0038A010(u8 *m, u32 *kind, u32 *left, int *pair)
{
    int step = *(int *)(m + 0x690);
    u8 *e = m + *(int *)(m + 0x68C) * 0x184 + 0x7C;
    u8 *s2 = e + 4;
    int start, i, cur;
    char name1[32], name2[32];

    if (step < 4)
        return 0;
    switch (*(int *)(m + 8)) {
    case 0x2A: *kind = 0x26; break;
    case 0x29: *kind = 0x25; break;
    case 0x28: *kind = 0x24; break;
    }
    start = func_00389D60((int)*kind, *(int *)(s2 + 0x38));
    if (step < start)
        return 0;
    if (!(step < start + func_00389AC0((int)*kind)))
        return 0;
    i = func_00389D90((int)PS2_ADDR(m));
    pair[0] = *(int *)(s2 + i * 4);
    pair[1] = *(int *)(s2 + i * 4 + 4);
    if (!(pair[2] >= 0 && pair[2] < 0x19F)) {
        int a, b, hi, lo, big;

        if (func_00318A90((u32)pair[0], (u32)pair[0], *(int *)(m + 8), &a, &b) != 0) {
            pair[2] = pair[0];
            pair[3] = pair[1];
            cur = func_00389DE0((int)PS2_ADDR(m), pair[0]);
        } else {
            pair[2] = pair[1];
            pair[3] = pair[0];
            cur = func_00389DE0((int)PS2_ADDR(m), pair[1]);
        }
        *(int *)(s2 + *(int *)(s2 + 0x38) * 4 + 0x3C) = pair[2];
        *(int *)(s2 + *(int *)(s2 + 0x38) * 4 + 0x58) = pair[3];
        if (func_0030CB00(2) != 0) {
            *(int *)(s2 + 0x10) = pair[0];
            *(int *)(s2 + 0x14) = pair[1];
        } else {
            *(int *)(s2 + 0x10) = pair[1];
            *(int *)(s2 + 0x14) = pair[0];
        }
        hi = a;
        lo = b;
        if (a < b) {
            hi = b;
            lo = a;
        }
        big = 1;
        if (!(hi < lo * 2))
            big = 0;
        *(int *)(s2 + 0x74) = big;
        func_00389E40(m, (u8 *)func_0030D7D0(), cur);
    }
    func_00120928(name1, func_002F2890((u32)pair[0]));
    func_00120928(name2, func_002F2890((u32)pair[1]));
    {
        int who;
        int t = func_00389F90(*(int *)(m + 8), *(int *)(s2 + 0x38), &who);

        if (who != 0) {
            const char *fmt = (const char *)func_00390760(t);

            func_001204B0((char *)(e + 0x80), fmt, func_0030CB80(who), name1, name2);
        } else {
            func_001204B0((char *)(e + 0x80), (const char *)func_00390760(t), name1, name2);
        }
    }
    *left = (u32)(step - start);
    return 1;
}

/* 0x0039AD50, 0x4C bytes. Swaps the entries (16-bit) of the current slot (0x007BA8C4) and slot
 * `slot` (func_0039AAB0 gives their addresses), then refreshes the list (func_0039AC20,
 * func_0039A880). */
void func_0039AD50(int slot)
{
    u16 *b = (u16 *)PS2_PTR(func_0039AAB0(slot));
    u16 *a = (u16 *)PS2_PTR(func_0039AAB0(W32(0x007BA8C4)));
    u16 v = *b;

    *b = *a;
    *a = v;
    func_0039AC20();
    func_0039A880(0);
}

/* 0x0039DB70, 0x3B8 bytes. Draws the memory card file list (menu st[0x1AB]: +4 mode, +8 chosen
 * sub-entry, +0x1C cursor, +0x1E top): 10 rows from the top (func_0039D9D0 with the row's text
 * func_0039D950), the scroll bar (func_001A3460), and its help line. Mode 0 places the rows
 * from the layout 0xC slots (func_003DC180) and highlights only when no window is open
 * (func_003DC2D0); mode 1 also lists the chosen file's sub-entries (func_0039C9E0 of them,
 * texts table 0x42DC10) and the file's description (func_002CFF50). */
void func_0039DB70(void)
{
    u8 *m = STATE_PTR(0x1AB);
    int chosen = *(int *)(m + 8);
    int top = *(short *)(m + 0x1E);
    int mode = *(int *)(m + 4);
    int cur = (short)func_0039C9A0(*(short *)(m + 0x1C));
    int text, i, y, idx;

    if (mode == 1) {
        int n;

        for (i = 0, y = 0x54, idx = top; i < 10; i++, y += 0x18, idx++) {
            int v = func_0039C9A0(idx);

            func_0039D9D0(8, y, 0, 0x8E, 0x16, 10, 3, 0x10, 6, 0x80, 1,
                          (int)PS2_ADDR(func_0039D950(v)), cur == v, 1);
        }
        func_001A3460(0x90, 0x54, 0, 0x10, 0xEE, 0x80, 0x1E, 10, top, 1);
        n = func_0039C9E0();
        if (n > 0) {
            func_002C7310(0x9E, 0x54, 0, 0x82, n * 0x1A + 0xE, 0x80, 1);
            for (i = 0, y = 0x5D; i < n; i++, y += 0x1A) {
                int v = func_0039C960(cur, i);

                func_0039D9D0(0xA6, y, 0, 0x76, 0x18, 6, 3, 0x10, 6, 0x80, 1,
                              W32(0x0042DC10 + v * 4), chosen == i, 0);
            }
        }
        {
            u8 *desc = func_00328B30(func_0039C960(cur, chosen));
            u8 *a = (u8 *)func_0030D7D0();
            u8 *b = (u8 *)func_0030D7F0();

            func_002CFF50((int)PS2_ADDR(a), (int)PS2_ADDR(b), 0x124, 0x54, 0xDC, 200, 1, desc,
                          0, 0, 1);
        }
        text = n == 1 ? 0x10F : 0x14A;
    } else if (mode == 0) {
        for (i = 0, y = 0x54, idx = top; i < 10; i++, y += 0x18, idx++) {
            int slot[8];
            int x, v, hi;

            func_003DC180(0xC, i, slot);
            x = slot[0];
            v = func_0039C9A0(idx);
            hi = func_003DC2D0(0xC) == 0;
            if (hi)
                hi = cur == v;
            func_0039D9D0(x, y, 0, 0x8E, 0x16, 10, 3, 0x10, 6, 0x80, 1,
                          (int)PS2_ADDR(func_0039D950(v)), hi, 0);
        }
        if (func_003DC2D0(0xC) == 0)
            func_001A3460(0x90, 0x54, 0, 0x10, 0xEE, 0x80, 0x1E, 10, top, 1);
        text = 0x122;
    } else {
        /* the original then shows the text its caller left in s0 (no defined value) */
        return;
    }
    func_001A7DC0(SCREEN_TEXT(text), 0x80, 1);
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

/* 0x003A53A0, 0x30 bytes. Sets an edit entry's motion (func_003A0AF0(a, b, c)) and its second
 * value (func_003A0C10(a, b, d)). */
void func_003A53A0(u8 *a, int b, int c, int d)
{
    func_003A0AF0(a, b, (u8)c);
    func_003A0C10(a, b, d);
}

/* Shows memory card help text `k` (texts 0x43C120) in the 6/16 style, then restores style 5. */
static void card_help(int k, int alpha)
{
    W32(0x0056CCA4) = 6;
    W32(0x0056CCA8) = 6;
    W32(0x0056CCAC) = 6;
    W32(0x0056CCB0) = 6;
    *(float *)PS2_PTR(0x0056CCC0) = 16.0f;
    *(float *)PS2_PTR(0x0056CCC4) = 16.0f;
    func_00146B40((const u8 *)SCREEN_TEXT(k), 0x18, 0xDE, 0x1D8, 0x10, alpha, 0);
    *(float *)PS2_PTR(0x0056CCC0) = 16.0f;
    *(float *)PS2_PTR(0x0056CCC4) = 16.0f;
    W32(0x0056CCA4) = 5;
    W32(0x0056CCA8) = 5;
    W32(0x0056CCAC) = 5;
    W32(0x0056CCB0) = 5;
}

/* 0x003B4180, 0x5A0 bytes. Draws the memory card options window (st +0x20: open state, `press`
 * 1 advances states 0 and 2): while closed or closing (0, 2, 3) only the box `rect` and the
 * help of the current row; when open the panel (func_001A3C20), the title of `mode`
 * (0x0045B6D0), the slot choice (func_003B4E50), two choices of `sel0` (0x0045B6B8) and three
 * of `sel1` (0x0045B6C0) from the screen textures (0x0045D7FC), the row marks, lines and the
 * help of the row (texts 0x2D7 + sel0 in mode 0, 0x2D9 + sel1 in mode 1). */
void func_003B4180(int alpha, int mode, int sel0, int sel1, int *p5, u16 *rect, u8 *st, int press)
{
    int i;

    if ((st[0x20] == 0 || st[0x20] == 2) && press == 1)
        st[0x20] = st[0x20] + 1;
    if (st[0x20] == 0 || (u32)(st[0x20] - 2) < 2) {
        func_002C7310((short)rect[0], (short)rect[1], 0, (short)rect[2], (short)rect[3], 0x80, 1);
        if (mode == 0)
            card_help(sel0 + 0x2D7, alpha);
        else if (mode == 1)
            card_help(sel1 + 0x2D9, alpha);
        return;
    }
    func_001A3C20(0, 0x8A, 0, 0x200, 0x6C, 0x80, alpha);
    func_002C6040(-0x3C, *(short *)PS2_PTR(0x0045B6D0 + mode * 2), 0x100, 0x20, alpha, 0x80);
    func_003B4E50(0x18, 0x9A, 0, alpha, 0, mode == 0, *p5 == 0);
    for (i = 0; i < 2; i++) {
        short *xy = (short *)PS2_PTR(0x0045B6B8 + i * 4);

        func_001ABEA0((u8 *)PS2_PTR(U32(0x0045D7FC)), sel0 == i ? 0xE : 0xD, xy[0], xy[1], 0,
                      0x58, 0x20, 0, i * 0x20, 0x58, 0x20, 0x80, alpha, 0);
    }
    func_003B3E70(W32(0x0045D7FC), 5, 0x18, 0xBA, 0, 0x80, 0x20, 0, 0, mode == 1);
    for (i = 0; i < 3; i++) {
        short *xy = (short *)PS2_PTR(0x0045B6C0 + i * 4);

        func_001ABEA0((u8 *)PS2_PTR(U32(0x0045D7FC)), sel1 == i ? 7 : 6, xy[0], xy[1], 0,
                      0x58, 0x20, 0, i * 0x20, 0x58, 0x20, 0x80, alpha, 0);
    }
    func_002CA490(0, 0xBA, 0, 0x200, 8, 0x80, 1);
    func_002CA490(0, 0xDA, 0, 0x200, 8, 0x80, 1);
    func_003B3E70(W32(0x0045D7FC), 10, 0x18, 0x144, 0, 0x78, 0x18, 0, 0, mode == 2);
    if (mode == 0)
        card_help(sel0 + 0x2D7, alpha);
    else if (mode == 1)
        card_help(sel1 + 0x2D9, alpha);
}

/* 0x003BC150, 0x2F8 bytes. Picks the 4 strongest other officers of the player's clan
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

void func_003BC150(void)
{
    u8 *a = func_003B5E90();
    u8 *b = func_00329850();
    u32 shown = *(u32 *)(a + 0x724);
    u32 best[4] = { 0x19F, 0x19F, 0x19F, 0x19F };   /* (template at 0x0041C400) */
    u32 clan;
    int id;
    u32 k;
    u32 level;
    u8 *row;
    u32 *p;

    clan = func_00327D50();
    for (id = level = 0; id < 0x19F; id++) {
        if ((u32)func_002F4080((u32)id) != clan || shown == (u32)id)
            continue;
        if ((u32)func_002F33F0((u32)id) == func_00327C70() - 1)
            continue;
        for (k = 0, p = best; k < 4; k++, p++) {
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
        }
    }
    for (k = 0, p = best, row = b; k < 4; k++, p++, row += 0x20) {
        u32 who, value;
        u8 j;
        int extra;

        if (!officer_ok(*(int *)p))
            continue;
        func_003BA8F0((int)k + 9, (int)*p, -1, -1, -1);
        who = func_002F3380(*p);
        value = (u32)func_00327140((int)func_00327C00(), (int)who);
        extra = func_00327170((int)who);
        for (j = 0; j < 5; j++) {
            u32 lim;

            if (j >= 4)
                break;
            lim = *(u32 *)(b + j * 0x18 + 0x5A0);
            if (lim == 0)
                continue;
            if (lim != 0) {
                if (value >= lim)
                    level = j;
                if (value < lim)
                    break;
            }
        }
        if ((u8)level >= 5)
            level = 4;
        row[0x125] = (u8)level;
        *(u32 *)(row + 0x120) = value;
        row[0x124] = (u8)extra;
        row[0x127] = 0;
        if (func_003BAB40(8) != 0 && func_003BB660((k + 9) & 0xFF, 8) != 0)
            row[0x127] = 1;
    }
}

/* 0x003BCAE0, 0x4C bytes. The bigger of entries k and k + 1 of the table func_003BCAA0 reads. */
int func_003BCAE0(int k)
{
    int a = func_003BCAA0(k);

    if (func_003BCAA0(k + 1) < a)
        return func_003BCAA0(k);
    return func_003BCAA0(k + 1);
}

/* 0x003BF8F0, 0x94 bytes. Index of the cache slot (12 x 0x10 at 0x007BC1E0: +0 buffer, +4 a,
 * +8 b) holding key (a, b); a new key takes the first free slot (a == 0) with the next buffer
 * (func_003BF8B0). Returns 12 when full. */
int func_003BF8F0(int a, int b)
{
    u8 *e;
    int i;

    for (i = 0, e = (u8 *)PS2_PTR(0x007BC1E0); i < 12; i++, e += 0x10) {
        if (*(int *)(e + 4) == a && *(int *)(e + 8) == b)
            return i;
    }
    for (i = 0, e = (u8 *)PS2_PTR(0x007BC1E0); i < 12; i++, e += 0x10) {
        if (*(int *)(e + 4) == 0) {
            *(int *)(e + 4) = a;
            *(int *)(e + 8) = b;
            *(u32 *)e = PS2_ADDR(func_003BF8B0());
            return i;
        }
    }
    return 12;
}
