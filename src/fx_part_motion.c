/*
 * fx_part_motion.c - battle officer restore from a save block (the effect particle motion steps
 * that were here are in effect_parts.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_FX_PART_MOTION_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

typedef struct {
    float x, z;
} __attribute__((aligned(8))) SavePoint;
typedef struct {
    u8 unknown_0[8];
    u32 def;                    /* +8 table record (PS2 address) */
    u8 unknown_C[8];
    int slot;                   /* +0x14 battle officer */
    u8 unknown_18[8];
    float yaw;                  /* +0x20 */
    u8 unknown_24[4];
    SavePoint home;             /* +0x28 */
    SavePoint at;               /* +0x30 */
    u8 way[8];                  /* +0x38 */
    u8 unknown_40[0x39];
    u8 side;                    /* +0x79 */
    u8 unknown_7A[6];
    u32 flags;                  /* +0x80 */
    u32 state;                  /* +0x84 */
} SaveRecord;
typedef struct {
    u8 unknown_0[8];
    u8 skin;                    /* +8 */
    u8 unknown_9[0x1F];
    u32 flags;                  /* +0x28 */
} SaveDef;
typedef struct { signed char f0 : 1, f1 : 7; } SBits8;
extern SaveRecord g_00693970[];
extern u8 g_00574DE0[][0x630];
extern u32 g_005BA6A0[];
/* A battle officer (0xC0 bytes, the fields used here). */
typedef struct {
    u8 unknown_0[8];
    u32 host;                   /* +8 (PS2 address) */
    u8 unknown_C[8];
    u32 unit;                   /* +0x14 (PS2 address) */
    u8 unknown_18[0x18];
    SavePoint at;               /* +0x30 */
    u8 unknown_38[0x80];
    u32 flags;                  /* +0xB8 */
    u32 state;                  /* +0xBC */
} SaveUnit;
#define GAME(o) ((u32 *)((u8 *)g_00693970 + (o)))
#define GAME_AT(k, o) (*(u32 *)((u8 *)&((u32 *)g_00693970)[k] + (o)))

/* The game state object's part behind the battle officers. */
typedef struct {
    u8 unknown_0[0x16C10];
    u32 pick[6];                /* the records that can be picked (PS2 addresses) */
    u32 picks;                  /* their count */
} SaveGame;
extern SaveGame g_00693970_t;

/* Sets the appearance of a changed table record. */
static inline void def_skin(SaveDef *d, u32 v)
{
    if (d->flags & 0x80000000)
        d->skin = v;
}

/* Side `k`'s leading reinforcement: none, then `b`. */
static inline void leader_free(int k)
{
    u32 *l = &GAME_AT(k, 0x16C2C);

    if (*l ? 1 : 0) {
        ((SaveUnit *)PS2_PTR(*l))->flags &= 0xFFF9FFFF;
        ((SaveUnit *)PS2_PTR(*l))->state &= 0xFEFFFFFF;
        *l = 0;
    }
}

static inline void leader_set(int k, SaveUnit *b)
{
    leader_free(k);
    b->flags |= k == 0 ? 0x20000 : 0x40000;
    GAME_AT(k, 0x16C2C) = PS2_ADDR(b);
}

/* Player `k`'s table record. */
static inline SaveDef *def_of(int k)
{
    return (SaveDef *)PS2_PTR(g_005BA6A0[0] + (k + 0x24E) * 0x2C);
}

/* Player `k`'s unit. */
static inline u8 *player_unit(int k)
{
    return g_00574DE0[k];
}

/* An angle brought back into (-pi, pi]. */
static inline float yaw_wrap(float a)
{
    return PI_F < a ? a - TWO_PI_F : -PI_F >= a ? TWO_PI_F + a : a;
}

#define HOST_SET(b, h) \
    do { \
        u32 h_ = (h); \
        if (b->host != h_) \
            b->state &= ~2; \
        b->host = h_; \
    } while (0)

static inline void unit_turn(u8 *u, float yaw, int f)
{
    *(float *)(u + 0x238) = yaw;
    ((SBits8 *)(u + 0x27C))->f0 = f;
    *(float *)(u + 0x54) = yaw;
}

/* 0x001BB7F0, 0x6A8 bytes, matching. Restores the battle officers from the save block: the four counters, the
 * records that can be picked (g_006AA598 of six), the two players' reinforcements (0x2C bytes
 * each: the unit is made again by func_001B9430 at its place, then taken by the player's
 * bodyguards or kept as the side's leading one), the timers and difficulty words, the officer
 * under player control, put back where he was, and the base state. With `skip` set only the
 * plain words are read. */
void func_001BB7F0(int skip)
{
    int id, owned, with_unit, unused;
    SavePoint cell;
    SaveRecord rec;
    float pos[4], rot[4];
    u8 *cur;
    u32 k;

#ifdef SW2E_PC
    for (k = 0; k < sizeof rec; k++)
        ((u8 *)&rec)[k] = 0;        /* (left as it was in the original) */
#endif
    cur = func_001D5B40((u8 *)PS2_PTR(func_002EFB00(2)));
    func_00338F50();
    cur = (u8 *)PS2_PTR(func_001829E0(func_00181F20(PS2_ADDR(cur))));
    func_00118AC0(GAME(0x16C00), cur, 4);
    func_00118AC0(GAME(0x16C04), cur + 4, 4);
    func_00118AC0(GAME(0x16C08), cur + 8, 4);
    func_00118AC0(GAME(0x16C0C), cur + 0xC, 4);
    cur += 0x10;
    for (k = 0; k < g_00693970_t.picks; k++) {
        func_00118AC0((u32 *)&id, cur, 4);
        cur += 4;
        g_00693970_t.pick[k] = PS2_ADDR(&g_00693970[id]);
    }
    for (; k < 6; k++)
        cur += 4;
    func_00118AC0(GAME(0x16C28), cur, 4);
    cur += 4;
    for (k = 0; k < 2; k++) {
        func_00118AC0((u32 *)&id, cur, 4);
        if (id != -1) {
            func_00118AC0((u32 *)&with_unit, cur + 4, 4);
            func_00118AC0((u32 *)&owned, cur + 8, 4);
            func_00118AC0((u32 *)pos, cur + 0xC, 0x10);
            func_00118AC0((u32 *)rot, cur + 0x1C, 0x10);
            cur += 0x2C;
            if (skip == 0) {
                SaveDef *d;
                SaveUnit *b;

                func_00191200((float *)&cell, pos);
                rec.home = cell;
                rec.at = cell;
                rec.yaw = yaw_wrap(rot[1]);
                rec.side = 0;
                rec.state = 0;
                rec.flags = 0;
                d = def_of(k);
                d->flags |= 0x80000000;
                if ((u32)id >= 0x23C && (u32)id < 0x24C)
                    def_skin(d, (u8)(id - 0x23C));
                else if ((u32)id >= 0x1B3 && (u32)id < 0x1B7)
                    def_skin(d, (u8)(id - 0x1A3));
                d->flags &= 0x7FFFFFFF;
                rec.def = PS2_ADDR(d);
                b = (SaveUnit *)func_001B9430((u8 *)&rec, 0);
                b->at = (rec.flags & 0x20000) ? rec.at : rec.home;
                if (with_unit != 0)
                    func_0016BD80(player_unit(k), PS2_PTR(b->unit), 1);
                else
                    leader_set(k, b);
                if (owned != 0) {
                    b->state |= 0x1000000;
                    HOST_SET(b, PS2_ADDR((u8 *)g_00693970 + k * 0xC0 + 0x100C0));
                }
            }
        } else {
            cur += 0x2C;
        }
    }
    func_00118AC0(GAME(0x16C34), cur, 0xC);
    func_00118AC0(GAME(0x16C40), cur + 0xC, 0xC);
    func_00118AC0(GAME(0x16C4C), cur + 0x18, 0xC);
    func_00118AC0(GAME(0x16C58), cur + 0x24, 8);
    func_00118AC0(GAME(0x16C60), cur + 0x2C, 8);
    if (skip == 0) {
        func_00118AC0((u32 *)&id, cur + 0x34, 4);
        if (id != -1) {
            SaveRecord *o = &g_00693970[id];
            SaveUnit *b;

            func_001BAF20((u8 *)o);
            b = (SaveUnit *)((u8 *)g_00693970 + o->slot * 0xC0 + 0x100C0);
            func_00118AC0((u32 *)pos, cur + 0x38, 0x10);
            func_00118AC0((u32 *)rot, cur + 0x48, 0x10);
            cur += 0x58;
            if (o->state & 0x40000) {
                func_002D7C60((u8 *)b, pos, rot[1]);
                func_002071F0((u8 *)b, pos);
            } else {
                u8 *u = (u8 *)PS2_PTR(b->unit);

                func_001660C0(u, pos);
                unit_turn(u, rot[1], 0);
                func_00207260((u8 *)b, o->way);
            }
            func_00191200((float *)&cell, pos);
            b->at = cell;
            o->home = cell;
            o->at = cell;
            b->state &= 0xFFEFFFF5;
            b->state |= 4;
        } else {
            cur += 0x58;
        }
        for (k = 0; k < 0x1AD; k++)
            func_001F1A30((u8 *)&g_00693970[k]);
    } else {
        cur += 0x58;
    }
    func_00118AC0(GAME(0x16C80), cur, 4);
    func_00118AC0(GAME(0x16CB4), func_0034B840(cur + 4), 4);
}
