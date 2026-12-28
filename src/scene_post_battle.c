/*
 * scene_post_battle.c - scene 0x0A, after a battle (original source file StatePostBattle.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Work in progress: enter and leave so far. The scene's state is the object at 0x00747930
 * (0x1C00 bytes); the battle's results come from the game state at 0x00669D60.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002F57F0   /* the original callers here pass an int */
int func_002F57F0(int w);
#endif
#define SW2E_FILE_SCENE_POST_BATTLE_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0028A420   /* the original caller here (0x00220150) passes unsigned values */
void func_0028A420(unsigned int, unsigned int, void *, int);
#define SW2E_OWN_PROTO_func_00285D50   /* the original caller here (0x00220150) passes a byte unmasked */
void func_00285D50(unsigned int, int, unsigned char, int);
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scene manager (0x0045D880, see main.c): one object, reached through lui / %lo. */
extern struct {
    float update_arg;
    u32 result;
    int quit, skip_update_test, force_draw;
    int previous;            /* 0x0045D894 */
    int current;             /* 0x0045D898 */
    int return_to;           /* 0x0045D89C state to return to */
    int requested;           /* 0x0045D8A0 requested state (0x18 = none) */
} g_0045D880;
#define g_0045D894 (g_0045D880.previous)
#define g_0045D898 (g_0045D880.current)
#define g_0045D89C (g_0045D880.return_to)
#define g_0045D8A0 (g_0045D880.requested)

/* 0x7000015C: random seed in the scratchpad (see main.c). */
#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))

/* ---- The game state (0x00669D60): what this scene reads ---------------------------------------- */

/* One record per player (0x48 bytes, at 0x00669DE8 and 0x00669E30). */
typedef struct {
    u32 data_0;              /* +0x00 given to func_002CAC30 */
    u32 value_4;             /* +0x04 above 999: see func_0021C5F0 */
    u32 value_8;
    u32 value_c;             /* +0x0C */
    u8 unknown_10[0x8];
    int active;              /* +0x18 non-zero for a player in the game */
    u8 unknown_1c[0x2C];
} PlayerRecord;

extern struct {
    u8 unknown_0[0x58];
    int g_00669DB8;              /* +0x058 (0 for the Empire game?) */
    u8 unknown_5c[0x2C];
    PlayerRecord players[2];     /* +0x088 0x00669DE8, 0x00669E30 */
    u8 unknown_118[0xE8];
    u32 g_00669F60;              /* +0x200 bit 1: two players */
    u8 unknown_204[0xC];
    u32 g_00669F70;              /* +0x210 how the battle ended? (0, 1-4, 5-7) */
} g_00669D60;
#define g_00669DB8 (g_00669D60.g_00669DB8)
#define g_00669F60 (g_00669D60.g_00669F60)
#define g_00669F70 (g_00669D60.g_00669F70)
/* Loops over the players use an enumeration (kept entry test, no strength reduction). */
typedef enum { PLAYER_1, PLAYER_2, PLAYER_COUNT } PlayerIndex;

/* A field of the scene's state (0x00747930) by offset, plus a byte index. */
#define STATE_AT(T, off, k) (*(T *)((u8 *)&s_00747930 + (k) + (off)))
#define TWO_PLAYERS() ((g_00669F60 & 2) != 0)

/* ---- The scene's state (0x00747930) ------------------------------------------------------------ */

/* An officer's results (0xA0 bytes, 8 per side, 0x500 bytes per side, at 0x00747F5C). */
typedef struct {
    int level;               /* +0x00 level + 1 */
    int stats[9];            /* +0x04 func_002F34E0 ... func_002F55A0 */
    u8 unknown_28[0x78];
} OfficerResult;

/* An entry of the list of officers shown (0x24 bytes, at 0x00748DC8). */
typedef struct {
    int side;
    int slot;
    int officer;
    int value_c;             /* func_00362260 */
    int value_10;
    int value_14;            /* func_0036B340 */
    int value_18;            /* func_0036BA20 */
    int value_1c;            /* 1 when func_0036BA40 / func_0036BA60 gives 2 */
    int value_20;
} ShownOfficer;

/* Globals 0x00747930-0x00747970: one object in the original (not reached through $gp). */
extern struct {
    int g_00747930;
    int g_00747934;
    int g_00747938;
    int g_0074793C;
    int g_00747940;
    char pad_0[0x8];
    int g_0074794C;
    u32 g_00747950;
    u32 g_00747954;
    u32 g_00747958;
    u32 g_0074795C;
    u32 g_00747960;
    u32 g_00747964;
    u32 g_00747968;
    int g_0074796C;
} s_00747930;
extern u8 g_00747930_b[];                 /* the same object as bytes (the game's accesses may alias) */
#define g_00747930 (s_00747930.g_00747930)
#define g_00747934 (s_00747930.g_00747934)
#define g_00747938 (s_00747930.g_00747938)
#define g_0074793C (s_00747930.g_0074793C)
#define g_00747940 (s_00747930.g_00747940)
#define g_0074794C (s_00747930.g_0074794C)
#define g_00747950 (s_00747930.g_00747950)
#define g_00747954 (s_00747930.g_00747954)
#define g_00747958 (s_00747930.g_00747958)
#define g_0074795C (s_00747930.g_0074795C)
#define g_00747960 (s_00747930.g_00747960)
#define g_00747964 (s_00747930.g_00747964)
#define g_00747968 (s_00747930.g_00747968)
#define g_0074796C (s_00747930.g_0074796C)

/* A player's results (0xA0 bytes, at 0x00747DF8 and 0x00747E98). */
typedef struct {
    u8 unknown_0[0x24];
    int level;               /* +0x24 level + 1 (func_003DCB00) */
    int stats[9];            /* +0x28 func_003DCBB0 ... func_003DCD30 */
    int now[10];             /* +0x4C filled by func_002CA590: level + 1 and nine stats (0x28 bytes) */
    int value_74;
    int rating_points;       /* +0x78 points scaled by the difficulty (0x00747E70) */
    int value_7c;
    int value_80;            /* +0x80 game state player +0x04 */
    int value_84;            /* +0x84 0x00669F9C */
    int value_88;            /* +0x88 game state player +0x0C */
    int points;              /* +0x8C 0..0xFFFF (0x00747E84) */
    int value_90;
    u8 rank;                 /* +0x94 0 (best) .. 4 */
    u8 pad_95[3];
    int shown;               /* +0x98 (0x00747E90) */
    int value_9c;            /* +0x9C (0x00747E94) */
} PlayerResult;

extern PlayerResult g_00747DF8[2];
#define g_00747E90 (g_00747DF8[0].shown)
#define g_00747F30 (g_00747DF8[1].shown)

/* Globals 0x00748A30-0x00748A49: one object in the original (not reached through $gp). */
extern struct {
    int g_00748A30;
    int g_00748A34;
    int g_00748A38;
    int g_00748A3C;
    int g_00748A40;
    int g_00748A44;
    u8 g_00748A48;
} s_00748A30;
#define g_00748A30 (s_00748A30.g_00748A30)
#define g_00748A34 (s_00748A30.g_00748A34)
#define g_00748A38 (s_00748A30.g_00748A38)
#define g_00748A3C (s_00748A30.g_00748A3C)
#define g_00748A40 (s_00748A30.g_00748A40)
#define g_00748A44 (s_00748A30.g_00748A44)
#define g_00748A48 (s_00748A30.g_00748A48)

/* Globals 0x00748F0C-0x00748FA4: one object in the original (not reached through $gp). */
extern struct {
    int g_00748F0C;                           /* entries in g_00748DC8 */
    int g_00748F10;                           /* experience shown on the level-up step */
    int g_00748F14;
    int g_00748F18;
    int g_00748F1C[9][2];                     /* (side, slot) of the officers that levelled up */
    int g_00748F64;                           /* their number */
    int g_00748F68;
    u8 g_00748F6C;
    char pad_2[0x3];
    u8 g_00748F70;
    u8 g_00748F71;
    u8 g_00748F72;
    u8 g_00748F73;
    u8 g_00748F74;
    char pad_3[0x1];
    u8 g_00748F76;
    char pad_4[0x9];
    int g_00748F80;
    int g_00748F84;
    int g_00748F88;
    int g_00748F8C;
    int g_00748F90;
    int g_00748F94;
    int g_00748F98;
    int g_00748F9C;
    u32 g_00748FA0;                           /* random seed when the scene started */
} s_00748F0C;
#define g_00748F0C (s_00748F0C.g_00748F0C)
#define g_00748F10 (s_00748F0C.g_00748F10)
#define g_00748F14 (s_00748F0C.g_00748F14)
#define g_00748F18 (s_00748F0C.g_00748F18)
#define g_00748F1C (s_00748F0C.g_00748F1C)
#define g_00748F64 (s_00748F0C.g_00748F64)
#define g_00748F68 (s_00748F0C.g_00748F68)
#define g_00748F6C (s_00748F0C.g_00748F6C)
#define g_00748F70 (s_00748F0C.g_00748F70)
#define g_00748F71 (s_00748F0C.g_00748F71)
#define g_00748F72 (s_00748F0C.g_00748F72)
#define g_00748F73 (s_00748F0C.g_00748F73)
#define g_00748F74 (s_00748F0C.g_00748F74)
#define g_00748F76 (s_00748F0C.g_00748F76)
#define g_00748F80 (s_00748F0C.g_00748F80)
#define g_00748F84 (s_00748F0C.g_00748F84)
#define g_00748F88 (s_00748F0C.g_00748F88)
#define g_00748F8C (s_00748F0C.g_00748F8C)
#define g_00748F90 (s_00748F0C.g_00748F90)
#define g_00748F94 (s_00748F0C.g_00748F94)
#define g_00748F98 (s_00748F0C.g_00748F98)
#define g_00748F9C (s_00748F0C.g_00748F9C)
#define g_00748FA0 (s_00748F0C.g_00748FA0)

/* Globals 0x00749434-0x00749530: one object in the original (not reached through $gp). */
extern struct {
    int g_00749434;
    char pad_0[0xF0];
    int g_00749528;
    int g_0074952C;
} s_00749434;
#define g_00749434 (s_00749434.g_00749434)
#define g_00749528 (s_00749434.g_00749528)
#define g_0074952C (s_00749434.g_0074952C)

/* Globals 0x007729FC-0x00772D50: one object in the original (not reached through $gp). */
extern struct {
    int g_007729FC;
    int g_00772A00;
    char pad_0[0x348];
    int g_00772D4C;
} s_007729FC;
#define g_007729FC (s_007729FC.g_007729FC)
#define g_00772A00 (s_007729FC.g_00772A00)
#define g_00772D4C (s_007729FC.g_00772D4C)

extern OfficerResult g_00747F5C[2][8];
extern u8 g_00748938[], g_0074898A[];
extern ShownOfficer g_00748DC8[];
extern int g_00748FA4[];                         /* officer of each player (0x19F = none), two words */
extern int g_00749180[];                         /* per player, added up for the gold */
extern int g_007494D8[2];
extern int g_00749520[];                         /* per player (2), not in $gp */

extern const char g_00429CB0[];                  /* "StatePostBattle.c" (__FILE__ for the loader) */

int func_0021BE80(void);
void func_002D68F0(void);
void func_003AD790(void);
void func_0021BFC0(int player);
void func_0021A840(int player);

/* The officers page's object, at 0x00748D14. */
typedef struct {
    u8 pad_0[0x12];
    u8 total, now;                         /* +0x12 0x00748D26: level-up animation, busy while they differ */
    u8 pad_14[0xA0];
    ShownOfficer shown[9];                 /* +0xB4 g_00748DC8 */
    int count;                             /* +0x1F8 g_00748F0C */
    int experience;                        /* +0x1FC g_00748F10 */
    int army_level_up;                     /* +0x200 g_00748F14 */
    int step;                              /* +0x204 g_00748F18 */
    struct { int side, slot; } risen[9];                       /* +0x208 g_00748F1C: (side, slot) */
    int risen_count;                       /* +0x250 g_00748F64 */
    int at;                                /* +0x254 g_00748F68 */
    u8 blink;                              /* +0x258 g_00748F6C */
} OfficersPage;
extern u8 g_00748D14[];
/* The army page's counters, at 0x00748A30. */
typedef struct {
    int v[5];                              /* targets g_00749410.. */
    int step;
    u8 blink;
} ArmyPage;

extern u8 g_00747930_bytes[];              /* the scene state object, as bytes */
extern int g_00669DE8[];                   /* g_00669D60.players[0].data_0 */

/* 0x0021C5F0, 0xA54 bytes, matching. Scene enter: loads the scene's data (7 LINKDATA entries), takes the
 * battle's results (officers' levels and stats, rewards, the gold earned when g_00669DB8 is 0),
 * chooses the music, or for results 5-7 leaves at once, then builds the list of officers shown
 * (side 0, and one officer of side 1). */
void func_0021C5F0(void)
{
    int officer, side, slot, total, player, special;
    PlayerIndex p, q, i;
    ArmyPage *army;
    OfficersPage *st;
    OfficerResult *r;
    ShownOfficer *e;

    func_00101470(1);
    func_003F1580();
    g_00747950 = PS2_ADDR(func_001026D0(1, 0x38, 0, 1, 0, 0, g_00429CB0, 1303));
    g_00747954 = PS2_ADDR(func_001026D0(1, 0x8D, 0, 1, 0, 0, g_00429CB0, 1304));
    g_00747958 = PS2_ADDR(func_001026D0(1, 0x36, 0, 1, 0, 0, g_00429CB0, 1305));
    g_0074795C = PS2_ADDR(func_001026D0(1, 0x39, 0, 1, 0, 0, g_00429CB0, 1306));
    g_00747964 = PS2_ADDR(func_001026D0(1, 0x37, 0, 1, 0, 0, g_00429CB0, 1307));
    g_00747968 = PS2_ADDR(func_001026D0(1, 0x81, 0, 1, 0, 0, g_00429CB0, 1308));
    g_00747960 = PS2_ADDR(func_001026D0(1, func_0021BE80(), 0, 1, 0, 0, g_00429CB0, 1309));
    func_002D6890();

    g_00748F84 = g_00669DB8;
    g_00748F88 = 0;
    g_00748F8C = 1;
    g_00748F90 = TWO_PLAYERS();
    switch (func_0036B330()) {
    case 0:
    case 1:
    case 2:
        g_00748F94 = 1;
        break;
    case 3:
    case 4:
    case 5:
        g_00748F94 = 0;
        break;
    default:
        g_00748F94 = 1;
        break;
    }
    g_00748F98 = g_00748F90 != 0 ? 2 : 1;
    g_00748F9C = func_003623B0();
    g_00748FA0 = g_7000015C;

    for (player = 0; player < 2; player++) {
        if (g_00669D60.players[player].active != 0)
            STATE_AT(int, 0x1674, player * 4) = func_003620E0(0, func_00362320(player));   /* g_00748FA4 */
        else
            STATE_AT(int, 0x1674, player * 4) = 0x19F;
    }

    for (p = 0; p < 2; p++) {
        if ((int)func_003294A0(p) < 4 && func_0036D310() == 0) {
            if (func_0019FBC0(func_003294A0(p))[4] != 4)
                STATE_AT(int, 0x1BF0, p * 4) = 1;        /* g_00749520 */
            else
                STATE_AT(int, 0x1BF0, p * 4) = 0;
        } else {
            STATE_AT(int, 0x1BF0, p * 4) = 0;
        }
    }

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot < 8; slot++) {
            officer = func_003620E0(side, slot);
            if (func_003637D0(side, slot) == 0 && officer < 0x19F) {
                r = (OfficerResult *)(g_00747930_bytes + side * 0x500 + slot * 0xA0 + 0x608);   /* g_00747F5C - 0x24 */
                ((int *)r)[9] = func_002F41E0(officer) + 1;
                ((int *)r)[10] = func_002F34E0(officer);
                ((int *)r)[11] = func_002F39F0(officer);
                ((int *)r)[12] = func_002F4C40(officer);
                ((int *)r)[13] = func_002F4DD0(officer);
                ((int *)r)[14] = func_002F4F60(officer);
                ((int *)r)[15] = func_002F50F0(officer);
                ((int *)r)[16] = func_002F5280(officer);
                ((int *)r)[17] = func_002F5410(officer);
                ((int *)r)[18] = func_002F55A0(officer);
            }
        }
    }

    g_0074952C = 0;
    func_002CAC30(g_00748938, g_00669DE8[0]);
    if (TWO_PLAYERS())
        func_002CAC30(g_0074898A, g_00669D60.players[1].data_0);
    func_003ACC90();
    func_003AA920();
    func_003AE420();
    func_003AC340();

    for (q = 0; q < 2; q++) {
        STATE_AT(int, 0x1BA8, q * 4) = 0;                /* g_007494D8 */
        if (g_00669D60.players[q].active != 0 && g_00669D60.players[q].value_4 >= 1000) {
            if (func_002F59A0(func_003620E0(0, func_00362320(q))) == 0) {
                STATE_AT(int, 0x1BA8, q * 4) = 1;
                func_002F5930(func_003620E0(0, func_00362320(q)), 1);
            }
        }
    }

    if (g_00669DB8 == 0) {                      /* gold earned (in tens) */
        u32 force = func_00327D50();
        total = 0;
        for (i = 0; i < g_00748F98; i++)
            total += STATE_AT(int, 0x1850, i * 4);            /* g_00749180 */
        func_002F90D0(force, (total + g_00749434) / 10);
    }
    func_003AD790();
    func_003AE2D0();

    g_00747930 = 0;
    g_00747934 = 0;
    g_00747938 = 1;
    g_0074793C = 0x0E;
    g_00747940 = 7;
    g_00748F71 = 0;
    g_00748F72 = 0;
    g_00748F73 = 0;
    g_0074796C = 0;
    g_0074794C = 0;
    g_00772D4C = 0;
    g_00748F74 = 0;
    g_00748F76 = 0;
    g_00748F80 = 1;
    g_00749528 = 0;
    switch (g_00669F70) {
    case 0:
        g_00747E90 = 1;
        if (TWO_PLAYERS())
            g_00747F30 = 1;
        else
            g_00747F30 = 0;
        func_0017E010(0x1A);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        func_0017E010(0x1A);
        g_00747E90 = 0;
        g_00747F30 = 0;
        g_007729FC = 0;
        break;
    case 5:
    case 6:
    case 7:                                     /* leave at once */
        if (g_0045D89C >= 0x18 && g_0045D8A0 >= 0x18)
            g_0045D89C = 1;
        if (g_0045D8A0 < 0x18 && g_0045D898 != g_0045D8A0) {
            g_0045D894 = g_0045D898;
            g_0045D898 = g_0045D8A0;
            g_0045D89C = 0x18;
        } else {
            g_0045D894 = g_0045D898;
            g_0045D898 = g_0045D89C;
            g_0045D89C = g_0045D8A0;
        }
        g_00747E90 = 0;
        g_00747F30 = 0;
        break;
    case 8:
    case 9:
        break;
    }

    func_0021BFC0(0);
    func_0021A840(0);
    func_002857E0(0);
    if (TWO_PLAYERS()) {
        func_0021BFC0(1);
        func_0021A840(1);
    }
    army = (ArmyPage *)&s_00748A30;
    army->v[0] = 0;
    army->v[1] = 0;
    army->v[2] = 0;
    army->v[3] = 0;
    army->v[4] = 0;
    army->step = 0;
    army->blink = 0;
    st = (OfficersPage *)g_00748D14;
    st->step = 0;
    st->count = 0;
    st->army_level_up = 0;
    st->blink = 0;

    /* The officers shown: those of side 0 (except a special one, see func_0036B940), then the
     * special officer of side 1. */
    special = func_0036B8C0(0);
    for (slot = 0; slot < 8; slot++) {
        if ((special != slot || func_0036B940(0, special) == 0) && (int)func_003620E0(0, slot) < 0x19F) {
            e = &st->shown[st->count];
            e->side = 0;
            e->slot = slot;
            e->officer = func_003620E0(0, slot);
            e->value_c = func_00362260(0, slot);
            e->value_10 = 0;
            e->value_14 = func_0036B340(0, slot);
            e->value_18 = func_0036BA20(0, slot);
            if (func_0036BA40(slot) == 2) {
                e->value_1c = 1;
                st->army_level_up = 1;
            } else {
                e->value_1c = 0;
            }
            e->value_20 = 1;
            st->count++;
        }
    }
    slot = func_0036B8C0(1);
    if (slot < 8 && func_0036B940(1, slot) != 0) {
        e = &st->shown[st->count];
        e->side = 1;
        e->slot = slot;
        e->officer = func_003620E0(1, slot);
        e->value_c = func_00362260(1, slot);
        e->value_10 = 0;
        e->value_14 = func_0036B340(1, slot);
        e->value_18 = func_0036BA20(1, slot);
        if (func_0036BA60(slot) == 2) {
            e->value_1c = 1;
            st->army_level_up = 1;
        } else {
            e->value_1c = 0;
        }
        e->value_20 = 1;
        st->count++;
    }
    g_00772A00 = 0;
    st->at = 0;
    func_001B8F60(1, 6, 8);
}

/* 0x0021D050, 0x78 bytes, matching. Scene leave: frees the scene's data. */
void func_0021D050(void)
{
    func_002D68F0();
    func_00102EC0(PS2_PTR(g_00747960));
    func_00102EC0(PS2_PTR(g_0074795C));
    func_00102EC0(PS2_PTR(g_00747958));
    func_00102EC0(PS2_PTR(g_00747950));
    func_00102EC0(PS2_PTR(g_00747954));
    func_00102EC0(PS2_PTR(g_00747964));
    func_00102EC0(PS2_PTR(g_00747968));
    func_001A2960();
}

/* ---- Helpers (0x0021A720-0x0021BC80) ------------------------------------------------------------ */

extern int g_00749110[];                  /* per officer slot: points earned in the battle */
#ifdef SW2E_PC
extern int g_0074941C;                    /* points added to every player */
extern char g_00669D81;                   /* difficulty (0..4) */
extern u32 g_00669F9C;
#else
extern int g_0074941C[];                  /* (not in $gp) */
#define g_0074941C (g_0074941C[0])
extern char g_00669D81[];
#define g_00669D81 (g_00669D81[0])
extern u32 g_00669F9C[];
#define g_00669F9C (g_00669F9C[0])
#endif

extern u32 g_00428348[];                  /* 20 thresholds (u32) */

/* 0x0021A720, 0x9C bytes, matching. Fills a 0x14-byte item record: the item, its kind, 8 pairs of values,
 * then two more values (func_003A0EC0 ... func_003A1260). */
void func_0021A720(u8 *out, u32 item)
{
    int i;

    out[0] = (u8)item;
    out[1] = func_003A0EC0(item);
    for (i = 0; i < 8; i++) {
        out[i + 2] = func_003A1070(item, i);
        out[i + 10] = func_003A1180(item, i);
    }
    out[0x12] = func_003A0F60(item);
    out[0x13] = func_003A1260(item);
}

extern const u8 g_00426620[];            /* tables: g_00428348 at +0x1D28, the item kinds' defaults at +0x2558 */
typedef struct { u8 pad[0x1D28]; u32 band[20]; } BandTable;   /* g_00426620 viewed for g_00428348 */

/* 0x0021A7C0, 0x80 bytes, matching. Index (0..18) of the band of g_00428348 that holds `value`, else 19. */
u8 func_0021A7C0(u32 value)
{
    u8 r = 0;
    int i;

    for (i = 0; i < 0x13; i++) {
        const BandTable *bt = (const BandTable *)g_00426620;
        u8 b = i + 1;
        const u32 *pb = &bt->band[b];
        u8 a = i;

        if (!(value < bt->band[a]) && value < *pb) {
            r = a;
            break;
        }
    }
    if (i >= 0x13)
        r = 0x13;
    return r;
}

/* 0x0021A840, 0x350 bytes, matching. Fills player `player`'s results: level, nine stats, the game state's
 * values, and the battle points (own slot + g_0074941C, between 0 and 0xFFFF), their rank (4 below
 * 2000 points ... 0 from 10000) and the rating points scaled by the difficulty. */
void func_0021A840(int player)
{
    PlayerResult *r = (PlayerResult *)((u8 *)&s_00747930 + player * 0xA0 + 0x4C8);   /* g_00747DF8[player] */
    struct { u8 pad[0x88]; PlayerRecord p; } *ps;
    int points, band;

    r->value_9c = 0;
    r->level = func_003DCB00(player) + 1;
    r->stats[0] = func_003DCBB0(player);
    r->stats[1] = func_003DCBE0(player);
    r->stats[2] = func_003DCC10(player);
    r->stats[3] = func_003DCC40(player);
    r->stats[4] = func_003DCC70(player);
    r->stats[5] = func_003DCCA0(player);
    r->stats[6] = func_003DCCD0(player);
    r->stats[7] = func_003DCD00(player);
    r->stats[8] = func_003DCD30(player);
    ps = (void *)((u8 *)&g_00669D60 + player * 0x48);
    func_002CA590(ps->p.data_0, r->now);
    r->value_80 = ps->p.value_4;
    r->value_88 = ps->p.value_c;
    r->value_84 = g_00669F9C;

#define PA_PTS ((int)((u32 *)g_00749110)[func_00362320(player)] - -g_0074941C)   /* (this form gives the original operand order) */
#define PA_MAX0(x) ((x) > 0 ? (x) : 0)
    points = PA_MAX0(PA_PTS) > 0xFFFF ? 0xFFFF : PA_MAX0(PA_PTS);
    r->points = points;

    if (points >= 0 && points < 2000)
        band = 0;
    else if (points >= 2000 && points < 3000)
        band = 1;
    else if (points >= 3000 && points < 4000)
        band = 2;
    else if (points >= 4000 && points < 10000)
        band = 3;
    else
        band = 4;
    switch (band) {
    case 0: r->rank = 4; break;
    case 1: r->rank = 3; break;
    case 2: r->rank = 2; break;
    case 3: r->rank = 1; break;
    case 4: r->rank = 0; break;
    }

    switch (*(u8 *)&g_00669D81) {
    case 0:
    case 1:
    case 2:
        r->rating_points = r->points / 3;
        break;
    case 3:
        r->rating_points = r->points;
        break;
    case 4:
        r->rating_points = r->points * 2;
        break;
    }
#undef PA_PTS
#undef PA_MAX0
}

/* 0x0021AB90, 0xC8 bytes, matching. Non-zero when the player's level (halved, at most 6) is below the
 * officer's (func_002F41E0, halved, at most 6): a new rank of something? */
int func_0021AB90(int player)
{
    u8 a, b;
    PlayerRecord *ps;

    a = (int)func_003DCB00(player) / 2 > 6 ? 6 : (int)func_003DCB00(player) / 2;
    ps = &g_00669D60.players[player];
    b = (int)((u32)(func_002F41E0(ps->data_0) & 0xFF) >> 1) > 6 ? 6 : (u32)(func_002F41E0(ps->data_0) & 0xFF) >> 1;
    return a < b;
}

/* A skill on a player's list (8 bytes). */
typedef struct {
    int skill;               /* 0xFF = none */
    u8 level;
    u8 state;
    u8 pad[2];
} SkillEntry;

/* 0x0021AC60, 0xAC bytes, matching. Gives `player`'s officer the skills of the list `list` (except skills
 * 0x28-0x34). */
void func_0021AC60(int player, SkillEntry *list)
{
    int i;
    u8 *l = (u8 *)list;

    for (i = 0; i < l[0x148]; i++)
        if (list[i].skill < 0x28 || list[i].skill >= 0x35)
            func_002F4820(g_00669D60.players[player].data_0, list[i].skill, (int)list[i].level);
}

/* A skill on a player's list (8 bytes); each player has 0x14C bytes of them at 0x00747B60, the
 * count in the byte at +0x148. */
typedef struct {
    SkillEntry entries[41];
    u8 count;                /* +0x148 */
    u8 pad[3];
} SkillList;
extern SkillList g_00747B60[2];

extern u8 g_00428B79[];                   /* default item records, 0x13 bytes per kind */
extern u8 g_00748C30[];                   /* per player, 0x14 bytes: the item being offered */
extern u8 g_00748C58[];                   /* per player, 0x14 bytes: the item it replaces */
extern u8 g_007489DC[], g_007489F0[], g_00748AC8[];
extern int g_00748FAC[];                  /* two words */
extern int g_00747948[];
extern int g_007729DC[];
extern u8 g_00748A2C[];                   /* two bytes, not in $gp: +1 = g_00748A2D */
#define g_00748A2D (g_00748A2C[1])
#ifdef SW2E_PC
extern int g_00669F6C;
#else
extern int g_00669F6C[];                  /* (not in $gp) */
#define g_00669F6C (g_00669F6C[0])
#endif
extern u8 g_006935DB[];               /* message box 1 state (see scene_shop.c) */
#define g_006935DB_state (g_006935DB[0])
#ifdef SW2E_PC
extern ps2ptr g_0043C31C_a;            /* "Saving here will update your per..." */
#define g_0043C31C ((const char *)PS2_PTR(g_0043C31C_a))
#define g_0043C31C_SET(v) (g_0043C31C_a = PS2_ADDR(v))
#else
extern const char *g_0043C31C[];
#define g_0043C31C (g_0043C31C[0])
#define g_0043C31C_a (*(ps2ptr *)&g_0043C31C)
#define g_0043C31C_SET(v) (g_0043C31C = (v))
#endif

void func_0021C090(void);
void func_0021C0D0(void);
void func_0021C1D0(void);
void func_0021C1F0(void);
void func_0021C280(void);
void func_0011EB80(void *dst, const void *src, int size);
void func_0017DF10(void);
void func_002EFB40(void);
void func_0028C310(void);
void func_001204B0(char *dst, const char *format, ...);

/* 0x0021B270, 0x104 bytes, matching. Gives the player item `item` with the default values of its kind
 * (table 0x00428B79, 0x13 bytes per kind). */
#pragma push
#pragma opt_unroll_loops on
void func_0021B270(int item)
{
    const u8 *def;
    u8 *rec;
    int i;

    func_00328BA0(item, 1);
    def = g_00426620 + 0x2558 + func_002F57A0(item & 0xFF) * 0x13;
    rec = func_00328B30(item);
    rec[1] = def[1];                       /* (byte 2 of the default is not used) */
    for (i = 0; i < 8; i++) {
        rec[2 + i] = def[3 + i];
        rec[10 + i] = def[11 + i];
    }
    rec[0x12] = func_002F5840(func_002F57F0(item));
    rec[0x13] = 0;
}
#pragma pop

/* 0x0021B380, 0x1A8 bytes, matching. Non-zero (and the item is given, func_0021B270) when the current
 * player earns the item of their last result: not in the Empire game (g_00748F84), when the item
 * is not owned yet, the force has at least 4 of its kind and items are allowed (g_00748F94). */
int func_0021B380(void)
{
    u8 *rec;
    int officer;
    int n;
    int kind;
    int item;
    int player;

    switch (g_00749528) {
    case 0:
        player = 0;
        break;
    default:
        player = 1;
        break;
    }
    rec = (u8 *)&s_00747930 + player * 0x52 + 0x1008;      /* g_00748938 */
    kind = func_002F57A0(rec[rec[0x51] * 0x14]);

    officer = g_00748FA4[player];
    if (officer == 0x1A) {
        kind = 0x1D;
        item = 0x78;
    } else {
        item = kind * 4 + 3;
    }
    if (g_00748F84 != 0)
        return 0;
    if (func_002F59A0(officer) == 0 && (func_003278B0() == 0 || func_003A02F0(item) == 0) &&
        *(u32 *)((u8 *)&g_00669D60 + player * 0x48 + 0x8C) < 500)
        return 0;
    if (func_00328C00(item) != 0)
        return 0;
    n = func_00327D50();
    if (func_002F9480(n, func_0030AAD0(kind)) < 4)
        return 0;
    if (g_00748F94 == 0)
        return 0;
    func_0021B270(item);
    return 1;
}

extern u8 g_00748A8C[];               /* the object holding g_00748C90-g_00748C9C and the words at +0x204... */

/* 0x0021B530, 0x110 bytes, matching. Non-zero when the item offered to the current player differs from the
 * one it replaces (kind, values or the last byte). */
int func_0021B530(void)
{
    u8 *r = &g_00748A8C[g_0074794C * 0x14];
    u8 *a = r + 0x1A4;                     /* g_00748C30 */
    u8 *b = r + 0x1CC;                     /* g_00748C58 */
    int i;

    if (func_003A02F0(a[0]) == 0)
        return 0;
    if (a[1] != b[1])
        return 1;
    for (i = 0; i < func_002F5840(func_002F57F0(a[0])); i++)
        if (a[i + 2] != b[i + 2] || a[i + 10] != b[i + 10])
            return 1;
    return (signed char)a[0x13] != (signed char)b[0x13];
}

/* 0x0021B640, 0x20 bytes, matching. */
int func_0021B640(void)
{
    return g_00749520[g_0074794C];
}

/* 0x0021B660, 0x3D8 bytes, matching. Goes to page `page` of the results (0 summary ... 10 leaving), or
 * skips it when it has nothing to show, and starts the page's window (func_002857E0). */
void func_0021B660(int page)
{
    int p = g_0074794C;
    SkillList *rec = (SkillList *)((u8 *)&s_00747930 + p * 0x14C + 0x230);   /* g_00747B60[p] */
    u8 *o = g_00748A8C;

    g_00772A00 = 1;
    switch (page) {
    case 0:
        g_00747938 = page;
        func_002857E0(10);
        break;
    case 1:
        if (func_0021B380() == 0) {
            func_0021C090();
            func_0021B660(2);
        } else {
            g_00747938 = page;
            func_002857E0(0x0B);
        }
        break;
    case 2:
        g_00747938 = page;
        func_002857E0(0);
        break;
    case 3:
        if (func_0021AB90(p) == 0) {
            func_0021B660(4);
        } else {
            g_00747938 = page;
            func_002857E0(0x0D);
        }
        break;
    case 4:
        if (rec->count == 0) {
            func_0021C0D0();
            func_0021C1D0();
            func_0021B660(5);
        } else {
            g_00747938 = page;
            func_002857E0(9);
        }
        break;
    case 5:
        if (g_00748FAC[p] == 0) {
            if (p == 1 && g_00748F98 == 2) {
                u8 *src = (void *)&g_007489DC;
                u8 *dst = (void *)&g_007489F0;

                if (src[0] == dst[0])
                    func_0011EB80(dst, src, 0x14);
            }
            func_0021B660(7);
        } else {
            func_002857E0(0x0F);
            g_00747938 = page;
            g_00748F70 = 0;
            g_00748F71 = 0;
            g_00748F72 = 0;
            g_00748F73 = 0;
        }
        break;
    case 6:
        func_0011EB80((u8 *)&s_00747930 + p * 0x14 + 0x10AC, o + 0x3C, 0x14);   /* g_007489DC[p], g_00748AC8 */
        func_0019DDC0((u8 *)&s_00747930 + g_0074794C * 0x14 + 0x10AC);
        if (func_0021B530() == 0) {
            func_0021C280();
            func_0021B660(7);
        } else {
            g_00747938 = page;
            func_002857E0(0x10);
        }
        break;
    case 7:
        if (func_0021B640() == 0) {
            func_0021B660(8);
        } else {
            func_0021C1F0();
            g_00747938 = page;
            func_002857E0(0x11);
        }
        break;
    case 8:
        if (TWO_PLAYERS() && p == 0) {
            g_00749528 = 1;
            func_0021B660(1);
        } else {
            g_00747938 = page;
            func_002857E0(0x12);
        }
        break;
    case 9:
        if (g_00748F84 == 1) {
            func_0017DF10();
            g_00747938 = page;
        } else if (g_00748F84 == 0) {
            func_0017DF10();
            func_0021B660(10);
        }
        break;
    case 10:
        if (g_00748F84 == 1 && func_0019FB90() != 0 &&
            (func_0036B2F0() != 0 || (g_00669F6C == 0 && g_0074952C != 0)))
            func_002EFB40();
        g_00747938 = page;
        break;
    case 11:
        g_00747938 = page;
        break;
    }
    g_00747940 = 2;
}

/* 0x0021BA40, 0x234 bytes, matching. Moves to the page asked for (g_00747938); pages 9-11 leave the scene. */
void func_0021BA40(void)
{
    g_0074793C = g_00747934;
    g_00747934 = g_00747938;
    g_00748F80 = 1;
    g_00772A00 = 0;
    if (TWO_PLAYERS() && g_00749528 != 0) {
        g_0074794C = 1;
        g_00772D4C = 1;
    }
    if (g_00747934 == 9) {
        if (g_0045D89C >= 0x18 && g_0045D8A0 >= 0x18)
            g_0045D89C = 1;
    } else if (g_00747934 == 10) {
        if (g_00669DB8 == 0 && g_0045D89C >= 0x18 && g_0045D8A0 >= 0x18)
            g_0045D89C = 0x12;
        if (g_0045D8A0 < 0x18 && g_0045D898 != g_0045D8A0) {
            g_0045D894 = g_0045D898;
            g_0045D898 = g_0045D8A0;
            g_0045D89C = 0x18;
        } else {
            g_0045D894 = g_0045D898;
            g_0045D898 = g_0045D89C;
            g_0045D89C = g_0045D8A0;
        }
    } else if (g_00747934 == 11) {
        if (g_0045D89C >= 0x18 && g_0045D8A0 >= 0x18)
            g_0045D89C = 1;
        if (g_0045D8A0 < 0x18 && g_0045D898 != g_0045D8A0) {
            g_0045D894 = g_0045D898;
            g_0045D898 = g_0045D8A0;
            g_0045D89C = 0x18;
        } else {
            g_0045D894 = g_0045D898;
            g_0045D898 = g_0045D89C;
            g_0045D89C = g_0045D8A0;
        }
    }
}

/* 0x0021BC80, 0x200 bytes, matching. Opens page g_00747934 (sets the shown page g_00747930); page 9 asks
 * whether to save. */
void func_0021BC80(void)
{
    char text[256];
    int p = g_0074794C;
    SkillList *rec = (SkillList *)(g_00747930_b + p * 0x14C + 0x230);   /* g_00747B60[p] */
    struct { u8 shown, first; } *sel = (void *)(g_00747930_b + 0x10FC); /* g_00748A2C, g_00748A2D */

    switch (g_00747934) {
    case 0: g_00747930 = 0; break;
    case 1: g_00747930 = 1; break;
    case 2:
        if (g_00747E90 != 0) {
            func_002857E0(0x0C);
            func_002885E0(PS2_ADDR((u8 *)&s_00747930 + g_0074794C * 0xA0 + 0x4C8));   /* g_00747DF8[player] */
        }
        g_00747930 = 2;
        break;
    case 3:
        g_00747930 = 3;
        func_0028C310();
        break;
    case 4:
        sel->first = 0;
        g_007729DC[0] = p;
        if (rec->count == 1) {
            sel->shown = 1;
            sel->first += 1;
        } else {
            sel->shown = 2;
            sel->first += 2;
        }
        g_00747930 = 4;
        func_00289100();
        break;
    case 5:
        *(u8 *)PS2_PTR(0x00748F70) = 0;           /* g_00748F70 */
        g_00747930 = 5;
        break;
    case 6: g_00747930 = 6; break;
    case 7: g_00747930 = 7; break;
    case 8: g_00747930 = 8; break;
    case 9:
        func_0017DF10();
        func_001A2940();
        func_001204B0(text, g_0043C31C);
        func_001B8BF0();
        func_001AE9F0(1, text, 1);
        func_001AFC50(1);
        *(u8 *)PS2_PTR(0x006935DB) = 5;           /* g_006935DB_state */
        *(int *)PS2_PTR(0x00747948) = 0;          /* g_00747948 */
        g_00747930 = 9;
        break;
    case 10:
        g_00747930 = 10;
        break;
    }
}

/* 0x0021BE80, 0x138 bytes, matching. LINKDATA entry loaded by enter for the current scenario (0 when
 * none). */
int func_0021BE80(void)
{
    switch (func_003623B0()) {
    case 0: return 0x56;
    case 1: return 0x44;
    case 2: return 0x52;
    case 3: return 0x4F;
    case 4: return 0x48;
    case 5: return 0x5B;
    case 6: return 0x50;
    case 7: return 0x49;
    case 8: return 0x43;
    case 9: return 0x57;
    case 10: return 0x51;
    case 11: return 0x4C;
    case 12: return 0x47;
    case 13: return 0x46;
    case 14: return 0x58;
    case 15: return 0x53;
    case 16: return 0x54;
    case 17: return 0x45;
    case 18: return 0x4E;
    case 19: return 0x5D;
    case 20: return 0x4D;
    case 21: return 0x42;
    case 22: return 0x4A;
    case 23: return 0x5A;
    case 24: return 0x4B;
    case 28: return 0x5C;
    case 27: return 0x55;
    case 26: return 0x42;
    case 29: return 0x45;
    case 25: return 0x4A;
    }
    return 0;
}

extern u8 g_00748A04[];                   /* per player, 0x14 bytes: the item kept */
void func_002205E0(int player);
void func_002206B0(int player);

typedef struct { u8 rec[4][0x14]; u8 pad, at; } LastItem;
typedef struct {
    u8 head[0x1008];
    LastItem player[2];                    /* g_00748938 */
} LastItems;
/* A player's offered item (g_007489DC) and kept item (g_00748A04), 2 x 0x14 bytes each. */
typedef struct {
    u8 head[0x10AC];
    u8 offered[0x28];
    u8 kept[0x28];
} ItemPair;

/* 0x0021BFC0, 0xD0 bytes. Copies player `player`'s last item (0x00748938 record, index at +0x51)
 * to the offered item (0x007489DC) and to the kept item (0x00748A04), the latter with its default
 * values when the item is known (func_0021A720). */
void func_0021BFC0(int player)
{
    u8 tmp[32];
    u8 *src = ((LastItems *)&s_00747930)->player[player].rec[((LastItem *)g_00748938)[player].at];
    ItemPair *item = (ItemPair *)((u8 *)&s_00747930 + player * 0x14);

    func_0011EB80(item->offered, src, 0x14);
    if (func_003A02F0(src[0]) != 0) {
        func_0021A720(tmp, src[0]);
        func_0011EB80(item->kept, tmp, 0x14);
    } else {
        func_0011EB80(item->kept, item->offered, 0x14);
    }
}

extern int g_00748A60[11];                /* item screen: 0x00748A60-0x00748A88 */
extern u8 g_00748A4C[];                    /* the object holding them (+0x14) */
typedef struct {
    u8 head[0x14];
} ItemScrObj;
#define ITEM_SCR_OBJ (*(ItemScrObj *)g_00748A4C)
extern int g_00748AA4[9];                 /* 0x00748AA4-0x00748AC4 */
extern int g_00748ADC[24];                /* 0x00748ADC-0x00748B38 */
extern int g_00748CAC[];                         /* two words, not in $gp */
typedef struct {
    u8 head[0x220];
    int w[2];                          /* g_00748CAC */
} PostObj;
#define POST_OBJ (*(PostObj *)g_00748A8C)
#define g_00748CB0 (g_00748CAC[1])

/* 0x0021C090, 0x38 bytes, matching. Clears the item screen's values. */
void func_0021C090(void)
{
    u8 *b = ITEM_SCR_OBJ.head;

    *(int *)(b + 0x14) = 0;
    *(int *)(b + 0x18) = 0;
    *(int *)(b + 0x1C) = 0;
    *(int *)(b + 0x20) = 0;
    *(int *)(b + 0x24) = 0;
    *(int *)(b + 0x28) = 0;
    *(int *)(b + 0x2C) = 0;
    *(int *)(b + 0x30) = 0;
    b[0x34] = 0;
    *(int *)(b + 0x3C) = 0;
    *(int *)(b + 0x38) = 0;
}

/* 0x0021C0D0, 0xFC bytes, matching. Prepares the skill screen for the current player: its lists
 * (func_002205E0, func_002206B0), a copy of the offered item, and the screen's default values. */
#pragma push
#pragma opt_unroll_loops on
void func_0021C0D0(void)
{
    int *o = (int *)g_00748A8C;        /* g_00748AA4 at +0x18, g_00748AC8 at +0x3C, g_00748ADC at +0x50 */
    int i;

    func_002205E0(g_0074794C);
    func_002206B0(g_0074794C);
    func_0011EB80((u8 *)o + 0x3C, (u8 *)&s_00747930 + g_0074794C * 0x14 + 0x10AC, 0x14);   /* g_007489DC[player] */
    for (i = 0; i < 3; i++)
        o[6 + i] = 0;
    for (i = 3; i < 9; i++)
        o[6 + i] = 1;
    for (i = 21; i < 24; i++)
        o[0x14 + i] = 8;                                /* 0x00748B30-0x00748B38 */
    for (i = 13; i < 21; i++)
        o[0x14 + i] = 1;                                /* 0x00748B10-0x00748B2C */
    o[0x14] = 0;
    for (i = 0; i < 6; i++) {                           /* 0x00748AE0-0x00748B0C: 6, 8, 6, 8... */
        o[0x15 + i * 2] = 6;
        o[0x16 + i * 2] = 8;
    }
}
#pragma pop

/* 0x0021C1D0, 0x14 bytes, matching. */
void func_0021C1D0(void)
{
    int *p = POST_OBJ.w;

    p[0] = 0;
    p[1] = 0;
}

extern u8 g_00748CB4[];
extern int g_00749438[], g_007494D0[];      /* two words each */
extern u8 g_00749440[];                   /* 0x24 bytes per player */

/* 0x0021C1F0, 0x84 bytes, matching. */
void func_0021C1F0(void)
{
    int player = g_0074794C;
    int t = func_003294A0(player);
    int p2 = *(int *)PS2_PTR(0x0074794C);       /* g_0074794C again */

    func_003DF970(t, g_00748CB4, g_00749438[p2], g_007494D0[p2],
                  (u8 *)&s_00747930 + 0x1B10 + player * 0x24);      /* g_00749440 */
}

/* 0x0021C280, 0x104 bytes, matching. Keeps the item chosen on the item screen (g_00748CB0: 0 keep the new
 * one), and in two-player games copies player 0's item to player 1 when they are the same kind. */
void func_0021C280(void)
{
    u8 *b = POST_OBJ.head;

    if (g_00748CB0 == 0)
        func_0011EB80((u8 *)&s_00747930 + g_0074794C * 0x14 + 0x10D4, b + 0x3C, 0x14);   /* g_00748A04[player], g_00748AC8 */
    else if (g_00748CB0 == 1 && g_0074794C == 1 && g_00748F98 == 2) {
        u8 *src = (void *)&g_007489DC;
        u8 *dst = (void *)&g_007489F0;

        if (dst[0] == src[0])
            func_0011EB80(dst, src, 0x14);
    }
    if (g_0074794C == 0 && g_00748F98 == 2) {
        u8 *src = (void *)&g_00748A04;
        u8 *dst = (void *)&g_00748A04[0x14];

        if (src[0] == dst[0])
            func_0011EB80(dst, src, 0x14);
    }
}


/* 0x0021C390, 0x254 bytes, matching. Saves the battle's results: the kept items (0x00748A04) into the item
 * records, unlocks officers (func_00328A00) of side 0 below 0x1C whose level is above 9 (in the
 * Empire game only when func_002FB2A0 agrees), records the best player's points for the scenario
 * (func_003A4DA0), then the offered items (0x007489DC). */
void func_0021C390(void)
{
    int best, k, officer, points;
    PlayerIndex i;
    u8 *item;

    for (i = 0; i < g_00748F98; i++) {
        item = (u8 *)&s_00747930 + i * 0x14 + 0x10D4;      /* g_00748A04[i] */
        func_0019DDC0(item);
        func_0011EB80(func_00328B30(item[0]), item, 0x14);
    }
    for (k = 0; k < 8; k++) {
        officer = func_003620E0(0, k);
        if (officer < 0x1C) {
            if (g_00748F84 == 0) {
                if (func_002F41E0(officer) >= 10 && func_002FB2A0(func_002F4080(officer)) != 0)
                    func_00328A00(officer, 1);
            } else if (g_00748F84 == 1) {
                if (func_002F41E0(officer) >= 10)
                    func_00328A00(officer, 1);
            }
        }
    }
    best = 0;
    for (i = 0; i < g_00748F98; i++) {
        points = ((int *)((u8 *)&s_00747930 + func_00362320(i) * 4))[0x5F8] - -g_0074941C;   /* g_00749110 (this form gives the original operand order) */
        if (best < points)
            best = points;
    }
    if (best > 0xFFFF)
        best = 0xFFFF;
    func_003A4DA0(func_003623B0(), func_003635F0(), best, g_00748F94);
    for (i = 0; i < g_00748F98; i++) {
        item = (u8 *)&s_00747930 + i * 0x14 + 0x10AC;      /* g_007489DC[i] */
        func_0019DDC0(item);
        func_0011EB80(func_00328B30(item[0]), item, 0x14);
    }
}

/* A skill learnt during the battle, in the game state (8 records of 8 bytes at 0x00669F20). */
typedef struct {
    int skill;
    u8 level;
    u8 player;               /* 2 = a free record */
    u8 field_6;
    u8 pad;
} LearntSkill;
#define g_00669F20 ((LearntSkill *)((u8 *)&g_00669D60 + 0x1C0))

/* The scene's object seen from a player's records (0x14C bytes each): the skill list
 * (0x00747B60), also seen one entry earlier. */
typedef struct { u8 head[0x230]; SkillList list; } PlayerSkills;
typedef enum { SKILL_NEW, SKILL_KNOWN } SkillState;
#define SCENE_PLAYER (*(int *)(g_00747930_b + 0x1C))     /* g_0074794C */
#define LEARNT (((struct { u8 head[0x1C0]; LearntSkill l[8]; } *)&g_00669D60)->l)   /* 0x00669F20 */

static inline SkillState skill_state(int level)
{
    if (level == 0)
        return SKILL_NEW;
    return SKILL_KNOWN;
}

#pragma push
#pragma opt_unroll_loops on
/* 0x0021AD10, 0x554 bytes, matching. Builds player `player`'s list of skills that went up in the battle
 * (0x00747B60): the weapon skill first, then skills 0-0x27 whose level rose, then (when the
 * player's results are shown) the skills learnt in the battle, inserted in skill order (a skill
 * already listed keeps the higher level). Skills 0x28-0x34 are skipped when looking for the place.
 * (The states read from 0x003DCB30 are replaced by 0 at once, as in the original.) */
void func_0021AD10(int player)
{
    SkillList *list;
    SkillEntry *p;
    int officer;
    int skill;
    int now;
    LearntSkill l;
    SkillEntry *q;
    int at;
    SkillEntry *e;
    PlayerSkills *rec;
    int n;
    int i;

    officer = func_003620E0(0, func_00362320(player));
    rec = (PlayerSkills *)(g_00747930_b + player * 0x14C);
    list = &rec->list;
    p = list->entries;
    for (i = 0; i < 41; i++) {
        list->entries[i].skill = 0xFF;
        list->entries[i].state = 2;
        list->entries[i].level = 4;
        list->count = 0;
    }
    list->count = 0;

    now = func_002F47A0(officer, func_002F6A60(officer)) & 0xFF;
    if ((int)func_003DCB30(SCENE_PLAYER, func_002F6A60(g_00748FA4[SCENE_PLAYER])) < now) {
        list->entries[0].skill = func_002F6A60(officer);
        p++;
        list->entries[0].state = 0;
        list->count++;
    }
    for (skill = 0; skill < 0x28; skill++) {
        now = func_002F47A0(officer, skill) & 0xFF;
        if ((int)func_003DCB30(SCENE_PLAYER, skill) < now) {
            p->skill = skill;
            p->level = func_002F47A0(officer, skill);
            p->state = skill_state(func_003DCB30(SCENE_PLAYER, p->skill));
            p->state = 0;
            p++;
            list->count++;
        }
    }

    if (g_00747DF8[player].shown == 0)
        return;
    i = 0;
    e = rec->list.entries;
    do {
        l = LEARNT[i];
        if (l.player != player || LEARNT[i].player == 2)      /* 2 = a free record */
            goto next;
        q = (SkillEntry *)((u8 *)rec + 0x230);
        at = 0;
        for (;;) {
            if (q->skill < l.skill || (q->skill >= 0x28 && q->skill < 0x35)) {
                q++;
                at++;
            } else {
                break;
            }
        }
        if (q->skill == l.skill) {
            q->level = q->level > l.level ? q->level : l.level;
        } else {
            for (n = list->count; n > at; n--) {              /* make room */
                q = &((SkillEntry *)((u8 *)rec + 0x230))[n];
                *q = rec->list.entries[n - 1];
            }
            q = &((SkillEntry *)((u8 *)rec + 0x230))[n];
            q->skill = l.skill;
            q->level = l.level;
            q->state = skill_state(func_003DCB30(SCENE_PLAYER, l.skill));
            p++;
            q->state = 0;
            list->count++;
        }
    next:
        ;
    } while (++i < 8);
}
#pragma pop

/* The item comparison of the item screen, per player (0x2C bytes at 0x00748B80): six values and
 * a copy of the offered item. */
typedef struct {
    int value[6];
    u8 item[0x14];
} ItemCompare;
extern ItemCompare g_00748B80[2];
extern int g_00748B7C;
extern int g_00748C90, g_00748C94, g_00748C98, g_00748C9C;
extern u8 g_00748CA8;

/* 0x002205E0, 0x98 bytes, matching. Copies player `player`'s offered and kept items to the item screen's
 * pair (0x00748C30 / 0x00748C58), the kept one taking the offered one's kind. */
void func_002205E0(int player)
{
    u8 *b = (u8 *)g_00748A8C;
    u8 *r = b + player * 0x14;
    u8 *offered = r + 0x1A4;          /* g_00748C30[player] */
    u8 *kept;

    func_0011EB80(offered, (u8 *)&s_00747930 + player * 0x14 + 0x10AC, 0x14);   /* g_007489DC[player] */
    kept = r + 0x1CC;                 /* g_00748C58[player], the kept item */
    func_0011EB80(kept, (u8 *)&s_00747930 + player * 0x14 + 0x10D4, 0x14);         /* g_00748A04[player] */
    if (offered[0] != kept[0])
        kept[0] = offered[0];
    *(int *)(b + 0x21C) = 0;          /* g_00748CA8, a word */
}

/* 0x00220680, 0x28 bytes, matching. */
u8 *func_00220680(int player)
{
    return g_00748A8C + player * 0x2C + 0x10C;
}

void func_002206F0(int player);

/* 0x002206B0, 0x34 bytes, matching. */
void func_002206B0(int player)
{
    u8 *b = POST_OBJ.head;

    *(int *)(b + 0x208) = 0;
    *(int *)(b + 0x204) = 4;
    *(int *)(b + 0x20C) = 0;
    *(int *)(b + 0x210) = 0;
    func_002206F0(player);
}

/* 0x002206F0, 0x8C bytes, matching. Resets player `player`'s item comparison with the offered item. */
void func_002206F0(int player)
{
    u8 *b = POST_OBJ.head;
    int *v;

    func_0011EB80(func_00220680(player), b + player * 0x14 + 0x1A4, 0x14);   /* g_00748C30[player] */
    v = &((int *)(b + 0xF4))[player * 11];                                   /* g_00748B80[player].value */
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
    v[4] = 0;
    v[5] = 0;
    *(int *)(b + 0xF0) = 0;     /* g_00748B7C */
    *(int *)(b + 0x208) = 0;    /* g_00748C94 */
}

/* 0x00220140, 0x8 bytes, matching. Scene step: empty. */
void func_00220140(void)
{
}

/* The item being edited on the item screen (0x00748AC8, a 0x14-byte item record): +0 item,
 * +1 kind, +2 eight attributes, +10 their values, +0x12 number of attributes, +0x13 a bonus. */
#define g_00748AC9 (g_00748AC8[1])
#define g_00748ADA (g_00748AC8[0x12])
#define g_00748ADB (g_00748AC8[0x13])

/* The choices made on the item screen, per player (0x30 bytes at 0x0074901C): (type, value)
 * pairs. */
typedef struct {
    int type;                /* 10-14 kind, 15 bonus, else an attribute */
    int value;
} ItemChoice;
extern ItemChoice g_0074901C[2][6];
extern u8 g_00428138[];                   /* base bonus of each kind */

/* Kind code of an item choice type: attributes 0-9 as they are, kinds 10-14 mapped, 15 kept. */
static inline int choice_code(int type)
{
    int k = 0;

    if (type >= 0 && type < 10)
        k = type;
    else if (type == 10)
        k = 1;
    else if (type == 11)
        k = 3;
    else if (type == 12)
        k = 2;
    else if (type == 13)
        k = 4;
    else if (type == 14)
        k = 5;
    else if (type == 15)
        k = type;
    return k;
}

/* An item record as the screen edits it (0x14 bytes). */
typedef struct {
    u8 item, kind;
    u8 attribute[8], value[8];
    u8 count;                              /* number of attributes */
    u8 bonus;
} ItemRecord;

/* The item screen's object, at 0x00748A8C. */
typedef struct {
    u8 pad_0[0x12];
    u8 total, now;                         /* +0x12 0x00748A9E: animation, busy while they differ */
    u8 pad_14[4];
    int mode;                              /* +0x18 0 choosing a choice, 1 choosing its slot */
    int cursor;                            /* +0x1C choice (0-5), 6 = done */
    int slot;                              /* +0x20 attribute slot (two columns) */
    int unused[6];                         /* +0x24 choice not used yet */
    ItemRecord rec;                        /* +0x3C g_00748AC8 */
    int count;                             /* +0x50 g_00748ADC: choices made */
    struct { int choice, slot; } made[6];  /* +0x54 */
    int mark[8];                           /* +0x84 slot marks set by func_0021E430 */
} ItemScreen;

/* The scene object (0x00747930) as the item screen sees it. */
typedef struct {
    u8 head[0x1C];
    int player;                             /* the player shown (0x0074794C) */
    u8 pad1[0x10AC - 0x20];
    u8 pair[2][0x14];                       /* the item records as they were */
    u8 pad2[0x115C - 0x10AC - 0x28];
    ItemScreen screen;                      /* 0x00748A8C */
    u8 pad3[0x16EC - 0x115C - sizeof(ItemScreen)];
    ItemChoice c[2][6];                     /* 0x0074901C */
} PostView;
#define PV ((PostView *)g_00747930_b)

#pragma push
#pragma opt_unroll_loops on
/* 0x0021E1F0, 0x234 bytes, matching. Undoes the item screen's choices back to choice `count`: restarts from
 * the offered item and replays the first `count` choices (g_00748ADC: number of choices made,
 * then (choice, slot) pairs). */
void func_0021E1F0(int count)
{
    ItemScreen *st = &PV->screen;     /* g_00748A8C */
    ItemRecord *rec = &st->rec;
    int i, choice;
    ItemChoice *c;
    const u8 *q;

    if (count >= st->count)
        return;
    st->count = count;
    func_0011EB80(rec, PV->pair[PV->player], 0x14);
    for (i = 0; i < 6; i++)
        st->unused[i] = 1;
    for (i = 0; i < count; i++) {
        choice = st->made[i].choice;
        c = &PV->c[*(int *)(g_00747930_b + 0x1C)][choice];   /* g_0074901C */
        st->unused[choice] = 0;
        if (c->type >= 10 && c->type < 15) {
            rec->kind = choice_code(c->type);
        } else if (c->type == 15) {
            choice = rec->item;
            q = g_00426620 + choice;
            rec->bonus = *(u8 *)&c->value - q[0x1B18];    /* g_00428138 */
        } else {
            rec->attribute[st->made[i].slot] = c->type;
            rec->value[st->made[i].slot] = *(u8 *)&c->value;
        }
    }
}
#pragma pop

/* 0x0021E430, 0xF0 bytes, matching. Marks (g_00748ADC[13 + i]) the attributes of the edited item equal to
 * `attribute`; returns the first marked one, or with fewer than 3 marked, clears the marks and
 * returns the first free slot (attribute 10 or more), else 0. */
#pragma push
#pragma opt_unroll_loops on
int func_0021E430(u32 attribute)
{
    ItemScreen *st = (ItemScreen *)g_00748A8C;
    ItemRecord *rec = &st->rec;
    int marked = 0;
    int i;
    int first_free = 8;
    int first_marked = 8;

    for (i = 0; i < rec->count; i++) {
        st->mark[i] = 0;
        if (rec->attribute[i] > 9) {
            first_free = i < first_free ? i : first_free;
        } else if (rec->attribute[i] == attribute) {
            st->mark[i] = 1;
            if (i < first_marked)
                first_marked = i;
            marked++;
        }
    }
    if (marked >= 3)
        return first_marked;
    for (i = 0; i < 8; i++)
        st->mark[i] = 1;
    if (first_free != 8)
        return first_free;
    first_free = 0;
    return first_free;
}
#pragma pop

/* Controllers (see scene_shop.c): 0x88 bytes each at 0x00500700. */
extern u8 g_00500700_pads[];
typedef struct { u8 b0[0x64]; u8 r64, r65; u8 b1[0x22]; } PadRec;
#define PAD_READY(n) ((((PadRec *)g_00500700_pads)[n].r64 & 1) ? (((PadRec *)g_00500700_pads)[n].r65 & 1) == 1 : 0)
extern u8 g_0050074C[], g_0050074E[];     /* pressed and repeating buttons */
#define PAD_PRESSED(n) (*(unsigned short *)(g_0050074C + (n) * 0x88))
#define PAD_NOW(n) ((unsigned short)(PAD_READY(n) ? PAD_PRESSED(n) : 0))

extern u8 g_006934B4_answers[];           /* message box answers, 0x128 bytes per box */
extern u8 g_0068F3E0[];                   /* the message boxes' object: answers at +0x40D4 */
#define BOX_ANSWER(box) (((u8 (*)[0x128])g_0068F3E0)[box][0x40D4])
#ifdef SW2E_PC
extern ps2ptr g_004563A0_a;            /* "This weapon's data will be saved..." */
#define g_004563A0 ((const char *)PS2_PTR(g_004563A0_a))
#define g_004563A0_SET(v) (g_004563A0_a = PS2_ADDR(v))
#else
extern const char *g_004563A0[];
#define g_004563A0 (g_004563A0[0])
#define g_004563A0_a (*(ps2ptr *)&g_004563A0)
#define g_004563A0_SET(v) (g_004563A0 = (v))
#endif

/* 0x0021ED70, 0x1D4 bytes, matching. Item screen, "keep which one" step (controller `pad`, open box `box`):
 * a "yes" in the question box keeps the choice and moves on (page 7); OK asks to confirm, Up or
 * Down switches between the new and the old item (g_00748CB0). Returns 1 while a box is busy. */
int func_0021ED70(int pad, int box)
{
    char text[256];
    int *w = g_00748CAC;               /* step, item kept (g_00748CB0) */
    int pressed = PAD_NOW(pad);
    int answer;

    if (w[0] == 0)
        w[0] = 1;
    if (w[0] == 1) {
        answer = box == 5 ? 0 : BOX_ANSWER(box);
        if (box == 1) {
            if (answer == 4) {
                func_0021C280();
                func_0021B660(7);
            }
            return 1;
        }
        if (pressed & 0x40) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001204B0(text, g_004563A0);
            func_001B8BF0();
            func_001AEDE0(1, 0x96);
            func_001AE9F0(1, text, 1);
            func_001AFC70(1, pad);
            return 1;
        }
        if (pressed & 0x5000) {
            func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (w[1] == 0)
                w[1] = 1;
            else if (w[1] == 1)
                w[1] = 0;
        }
    }
    return 0;
}

typedef unsigned long long u64;

#ifdef SW2E_PC
extern int g_0056CCA4, g_0056CCA8, g_0056CCAC, g_0056CCB0;    /* drawing modes */
#else
extern int g_0056CCA4[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];   /* drawing modes (not $gp) */
#define g_0056CCA4 (g_0056CCA4[0])
#define g_0056CCA8 (g_0056CCA8[0])
#define g_0056CCAC (g_0056CCAC[0])
#define g_0056CCB0 (g_0056CCB0[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BD724_a;
#define g_005BD724 ((u8 *)PS2_PTR(g_005BD724_a))
#define g_005BD724_SET(v) (g_005BD724_a = PS2_ADDR(v))
#else
extern u8 *g_005BD724[];
#define g_005BD724 (g_005BD724[0])
#define g_005BD724_a (*(ps2ptr *)&g_005BD724)
#define g_005BD724_SET(v) (g_005BD724 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C5EC_a;
#define g_0043C5EC ((const char *)PS2_PTR(g_0043C5EC_a))
#define g_0043C5EC_SET(v) (g_0043C5EC_a = PS2_ADDR(v))
#else
extern const char *g_0043C5EC[];
#define g_0043C5EC (g_0043C5EC[0])
#define g_0043C5EC_a (*(ps2ptr *)&g_0043C5EC)
#define g_0043C5EC_SET(v) (g_0043C5EC = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C610_a;
#define g_0043C610 ((const char *)PS2_PTR(g_0043C610_a))
#define g_0043C610_SET(v) (g_0043C610_a = PS2_ADDR(v))
#else
extern const char *g_0043C610[];
#define g_0043C610 (g_0043C610[0])
#define g_0043C610_a (*(ps2ptr *)&g_0043C610)
#define g_0043C610_SET(v) (g_0043C610 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C6E4_a;
#define g_0043C6E4 ((const char *)PS2_PTR(g_0043C6E4_a))
#define g_0043C6E4_SET(v) (g_0043C6E4_a = PS2_ADDR(v))
#else
extern const char *g_0043C6E4[];
#define g_0043C6E4 (g_0043C6E4[0])
#define g_0043C6E4_a (*(ps2ptr *)&g_0043C6E4)
#define g_0043C6E4_SET(v) (g_0043C6E4 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C6E8_a;
#define g_0043C6E8 ((const char *)PS2_PTR(g_0043C6E8_a))
#define g_0043C6E8_SET(v) (g_0043C6E8_a = PS2_ADDR(v))
#else
extern const char *g_0043C6E8[];
#define g_0043C6E8 (g_0043C6E8[0])
#define g_0043C6E8_a (*(ps2ptr *)&g_0043C6E8)
#define g_0043C6E8_SET(v) (g_0043C6E8 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0043C804_a;
#define g_0043C804 ((const char *)PS2_PTR(g_0043C804_a))
#define g_0043C804_SET(v) (g_0043C804_a = PS2_ADDR(v))
#else
extern const char *g_0043C804[];
#define g_0043C804 (g_0043C804[0])
#define g_0043C804_a (*(ps2ptr *)&g_0043C804)
#define g_0043C804_SET(v) (g_0043C804 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_00456368_a;            /* "Please select the weapon whose d..." */
#define g_00456368 ((const char *)PS2_PTR(g_00456368_a))
#define g_00456368_SET(v) (g_00456368_a = PS2_ADDR(v))
#else
extern const char *g_00456368[];
#define g_00456368 (g_00456368[0])
#define g_00456368_a (*(ps2ptr *)&g_00456368)
#define g_00456368_SET(v) (g_00456368 = (v))
#endif

void func_00285E50(u32 a, u32 b, u32 c, int d, int e);
void func_003DACA0(void);
void func_003DAF70(void);
void func_003DC300(void);
void func_003DE580(void);
void func_002DAE50(void);

/* 0x00220150, 0x484 bytes, matching. Scene draw: the background, a darkened band (two GS packets), the
 * current page (with the drawing modes forced to 3), then its button help line. */
void func_00220150(void)
{
    u8 *packet;
    int saved;
    int p = g_0074794C;
    SkillList *rec = (SkillList *)((u8 *)&s_00747930 + p * 0x14C + 0x230);   /* g_00747B60[player] */
    u8 *sel = g_00748A2C;                        /* g_00748A2C, g_00748A2D */
    int *o = (int *)g_00748A8C;                  /* g_00748AA4 at +0x18 */


    if (g_00747934 >= 9) {
        func_002DAE50();
        return;
    }
    func_00285E50(g_00747950, g_00747960, *(u32 *)((u8 *)&g_00669D60 + p * 0x48 + 0x88), 0, (u32)g_0074796C);
    packet = func_001050F0();
    *(u64 *)(packet + 0x10) = 0x32001;
    *(u64 *)(packet + 0x18) = 0x48;
    func_00105390(packet);
    packet = func_00105410();
    *(u64 *)(packet + 0x20) = 0x79007000;
    *(u64 *)(packet + 0x28) = 0x87009000;
    *(u64 *)(packet + 0x18) = 0x3F80000080808080ULL;
    func_00105560(packet);
    packet = func_001050F0();
    *(u64 *)(packet + 0x10) = 0x5000D;
    *(u64 *)(packet + 0x18) = 0x48;
    func_00105390(packet);

    saved = g_0056CCA4;
    g_0056CCA8 = 3;
    g_0056CCA4 = 3;
    g_0056CCAC = 3;
    g_0056CCB0 = 3;
    func_003F11D0();
    switch (g_00747934) {
    case 0:
        if (func_0036B260() != 0)
            func_003DACA0();
        break;
    case 1: func_003DAF70(); break;
    case 6: func_003E0910(); break;
    case 7: func_003E0290(); break;
    case 8: func_003E0730(); break;
    case 2:
        func_003DC300();
        func_002857E0(0x13);
        break;
    case 5: func_003DE580(); break;
    case 3:
        func_0028D0D0(g_00747958, g_00747950, 0, 0, g_0074794C,
                      (PlayerResult *)((u8 *)&s_00747930 + g_0074794C * 0xA0 + 0x4C8));   /* g_00747DF8[player] */
        break;
    case 4:
        func_0028A420(g_00747958, g_00747950, (void *)&rec->entries[sel[1] - sel[0]], sel[0]);
        break;
    case 9: case 10: break;
    }
    g_0056CCA4 = saved;
    g_0056CCA8 = saved;
    g_0056CCAC = saved;
    g_0056CCB0 = saved;

    if (func_003F1160(0) == 0) {
        switch (g_00747934) {
        case 0: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 1: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 2: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 3: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 4: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 5:
            if (o[6] == 0) {
                if (o[7] == 6)
                    func_001A7DC0(g_0043C804, 0x80, 0);
                else
                    func_001A7DC0(g_0043C6E4, 0x80, 0);
            } else {
                func_001A7DC0(g_0043C6E8, 0x80, 0);
            }
            break;
        case 6:
            func_003838B0(PS2_ADDR(g_00456368), 0);
            func_001A7DC0(g_0043C610, 0x80, 0);
            break;
        case 7: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 8: func_001A7DC0(g_0043C5EC, 0x80, 0); break;
        case 9: break;
        }
    }
    func_00285D50(g_00747950, g_00747934, g_005BD724[4], 0);
}
extern u8 g_006934B3[];               /* message box 0 state */
#define g_006934B3_state (g_006934B3[0])
extern u8 g_0069395E[];                   /* box 1 open when neither 0 nor 0xFF (not in $gp) */
#define g_0069395E_state (g_0069395E[0])
static inline int box1_open(void)
{
    if (g_0069395E_state == 0 || g_0069395E_state == 0xFF)
        return 0;
    return 1;
}
#define BOX1_OPEN() box1_open()

extern int g_00747970[];                    /* frames before leaving */
#ifndef SW2E_PC
extern u8 *g_005BA6A0[];                     /* (not in $gp) */
#define g_005BA6A0_bases (g_005BA6A0[0])
#else
extern ps2ptr g_005BA6A0_a;               /* sc_ubase.c records, 0x2C bytes (see MISC.md 0051) */
#define g_005BA6A0_bases ((u8 *)PS2_PTR(g_005BA6A0_a))
#endif
#ifdef SW2E_PC
extern ps2ptr g_00456318_a;            /* "... %s ... %s" (item earned) */
#define g_00456318 ((const char *)PS2_PTR(g_00456318_a))
#define g_00456318_SET(v) (g_00456318_a = PS2_ADDR(v))
#else
extern const char *g_00456318[];
#define g_00456318 (g_00456318[0])
#define g_00456318_a (*(ps2ptr *)&g_00456318)
#define g_00456318_SET(v) (g_00456318 = (v))
#endif
extern const char *g_0042DC10[];          /* item names ("Cross Spear"...) */

int func_0021D0D0(int pad, int box);
int func_0021D6A0(int pad, int box);
int func_0021E520(int pad);
int func_0021EF50(int pad);
int func_003F13E0(void);
void func_00288990(void);
void func_002DBA90(void);
void func_002D8060(int value);


/* Box 0 / box 1 on screen (states 1 and 8). */
static inline int box0_shown(void)
{
    if (g_006934B3_state == 1 || g_006934B3_state == 8)
        return 1;
    return 0;
}
static inline int box1_shown(void)
{
    if (g_006935DB_state == 1 || g_006935DB_state == 8)
        return 1;
    return 0;
}

/* The object seen by the item list loop of func_0021F680. */


/* 0x0021F680, 0xAB4 bytes, matching. Scene update. g_00747940 is the window phase: 0 in use (runs the
 * shown page's handler), 2 closing then fade (6), 3/4 opening, 5 waits for box 1 then opens the
 * page, 6 waits for every box then switches page (func_0021BA40), 7 back to 5. Player 2's
 * controller is used for player 2's pages. */
int func_0021F680(void)
{
    u8 *page = g_00748A2C;                          /* skills shown now, and up to now */
    u8 *hist = g_00748CB4;
    SkillList *skills = (SkillList *)((u8 *)&s_00747930 + g_0074794C * 0x14C + 0x230);   /* g_00747B60[] */
    int box = 5;                                    /* message box open: 0, 1, or 5 for none */
    int pressed, pad, item, answer;
    u8 *rec, *first, *base;
    int id, r, left;
    PlayerIndex i;
    LastItem *last;
    char text[256], name[32];

    last = &((LastItems *)&s_00747930)->player[g_0074794C];
    item = func_002F57A0(last->rec[last->at][0]);
    if (g_00748FA4[g_0074794C] == 0x1A)
        item = 0x78;
    else
        item = item * 4 + 3;
    if (g_0074794C == 0 || g_00747934 == 0 || g_00747934 == 8)
        pad = 0;
    else if (g_0074794C == 1)
        pad = 1;
    pressed = PAD_NOW(pad);
    if (g_0068F3E0[0x40D3] != 0)
        box = 0;
    else if (g_0068F3E0[0x128 + 0x40D3] != 0)
        box = 1;
    g_0074796C++;

    switch (g_00747940) {
    case 7:
        g_00747940 = 5;
        return 1;
    case 5:
        if (BOX1_OPEN() == 0) {
            func_0021BC80();
            g_00747940 = 0;
        }
        return 1;
    case 0:
        if (g_007729FC == 0) {
            g_00747940 = 1;
        } else if (g_00748F80 != 0 && (pressed & 0x40)) {
            g_00748F80 = 0;
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_002872E0(PS2_ADDR((u8 *)&s_00747930 + g_0074794C * 0xA0 + 0x4C8), g_0074794C);
        }
        if (g_00747930 == 4 && (pressed & 0x40) && g_007729FC != 0) {
            func_0028A3D0();
            g_00747940 = 1;
        }
        return 1;
    case 3:
        if (g_007729FC == 0)
            g_00747940 = 1;
        return 1;
    case 4:
        if (g_007729FC == 0) {
            if (g_00747934 == 5)
                func_002857E0(4);
            g_00747940 = 3;
        }
        return 1;
    case 2:
        if (g_007729FC == 0) {
            if (g_00747970[0] != 0) {
                g_00747970[0]--;
            } else {
                func_001B8F60(0, 6, 8);
                g_00747940 = 6;
            }
        }
        return 1;
    case 6:
        if (box0_shown())
            return 1;
        if (box1_shown())
            return 1;
        if (BOX1_OPEN() == 0) {
            func_0021BA40();
            if (g_00747934 == 6)
                func_003F1070(8);
            g_00747940 = 5;
            func_001B8F60(1, 6, 8);
        }
        return 1;
    default:
        if (func_003F13E0() != 0)
            return 0;
        switch (g_00747930) {
        case 0:
            func_0021D0D0(pad, box);
            break;
        case 1:                                     /* an item was earned */
            answer = box == 5 ? 0 : BOX_ANSWER(box);
            if (box == 0) {
                if (answer == 1) {
                    func_0021C090();
                    func_0021B660(2);
                }
                return 1;
            }
            base = &g_005BA6A0_bases[func_00362160(0, func_00362320(g_0074794C)) * 0x2C];
            func_001204B0(text, g_00456318,
                          func_0019B170(name, ((u16 *)base)[0], ((u16 *)base)[1]),
                          g_0042DC10[item]);
            func_001B8BF0();
            func_001AEDE0(0, 300);
            func_001AE9F0(0, text, 1);
            func_001AFC70(0, pad);
            return 1;
        case 2:
            func_0021D6A0(pad, box);
            return 1;
        case 3:
            if (box == 0)
                return 0;
            if (pressed & 0x40) {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0021B660(4);
            }
            break;
        case 4:                                     /* skills, two at a time */
            if (pressed & 0x40) {
                if (g_007729FC != 0) {
                    func_0028A3D0();
                    func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                } else {
                    left = skills->count - page[1];
                    if (left == 0) {
                        func_0021C0D0();
                        func_0021C1D0();
                        func_0021B660(5);
                        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    } else if (left == 1) {
                        page[0] = 1;
                        page[1]++;
                        func_00288990();
                        func_00289100();
                        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    } else if (left > 1) {
                        page[0] = 2;
                        page[1] += 2;
                        func_00288990();
                        func_00289100();
                        func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    }
                }
            }
            break;
        case 5:
            func_0021E520(pad);
            break;
        case 6:
            func_0021ED70(pad, box);
            return 1;
        case 7:
            if (func_003DFAB0(hist, pad) != 0) {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0021B660(8);
            }
            break;
        case 8:
            func_0021EF50(pad);
            break;
        case 9:                                     /* save? */
            switch (g_00747948[0]) {
            case 0:
                answer = box == 5 ? 0 : BOX_ANSWER(box);
                if (box == 1) {
                    if (answer == 4) {              /* yes: save */
                        func_002DBA90();
                        func_002D8060(0);
                        g_00747948[0] = 1;
                    } else if (answer == 5) {       /* no: keep the items, leave */
                        for (i = 0; i < g_00748F98; i++) {
                            LastItems *e = (LastItems *)((u8 *)&s_00747930 + i * sizeof(LastItem));
                            u8 at = e->player[0].at;
                            if (i == 0) {
                                first = e->player[0].rec[at];
                                id = first[0];
                                func_0011EB80(func_00328B30(id), first, 0x14);
                            } else if (i == 1) {
                                rec = e->player[0].rec[at];
                                if (first[0] == rec[0])
                                    continue;
                                id = rec[0];
                                func_0011EB80(func_00328B30(id), rec, 0x14);
                            }
                            func_003A3CE0(id);
                        }
                        func_0021B660(10);
                    }
                } else {
                    func_001204B0(text, g_0043C31C);
                    func_001B8BF0();
                    func_001AE9F0(1, text, 1);
                    func_001AFC50(1);
                    g_006935DB_state = 5;
                    g_00747948[0] = 0;
                }
                break;
            case 1:
                r = func_002DAC30();
                switch (r) {
                case 0:
                    break;
                case 1:
                    g_0074952C = 1;
                    func_002D8160();
                    func_0021B660(10);
                    break;
                case 2:
                    func_002D8160();
                    func_001204B0(text, g_0043C31C);
                    func_001B8BF0();
                    func_001AE9F0(1, text, 1);
                    func_001AFC50(1);
                    g_006935DB_state = 5;
                    g_00747948[0] = 0;
                    break;
                }
                break;
            case 2:
                break;
            }
            break;
        case 10:
            break;
        }
        break;
    }
    return 1;
}

/* ---- Counting pages: numbers that count up by 8 a frame, with a tick sound every other frame - */

#define PAD_REPEAT(n) (*(unsigned short *)&g_0050074E[(n) * 0x88])

#ifdef SW2E_PC
extern int g_00749410, g_00749414, g_00749418;   /* army page targets (0x00749414 negated) */
#else
extern int g_00749410[], g_00749414[], g_00749418[];   /* (not in $gp) */
#define g_00749410 (g_00749410[0])
#define g_00749414 (g_00749414[0])
#define g_00749418 (g_00749418[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_0044D990_a;            /* "Your army has earned no experience..." */
#define g_0044D990 ((const char *)PS2_PTR(g_0044D990_a))
#define g_0044D990_SET(v) (g_0044D990_a = PS2_ADDR(v))
#else
extern const char *g_0044D990[];
#define g_0044D990 (g_0044D990[0])
#define g_0044D990_a (*(ps2ptr *)&g_0044D990)
#define g_0044D990_SET(v) (g_0044D990 = (v))
#endif

/* One counting step: `value` goes up by 8 towards `target`, with a tick sound on odd frames
 * (`blink`). */
#define COUNT_STEP(value, target, blink)                                \
    do {                                                                \
        if ((blink) % 2 == 1)                                           \
            func_0023AD10(3, 0, 0x2CDC, 0x2CDC, 0x1000);                \
        (value) = (value) + 8 > (target) ? (target) : (value) + 8;      \
        (blink) = ((blink) + 1) % 2;                                    \
    } while (0)

/* A word of the scene's state (0x00747930, one object in the original) by its address. */
#define STATE_INT(a) (*(int *)((u8 *)&s_00747930 + ((a) - 0x00747930)))
#define STATE_INTS(a) ((int *)((u8 *)&s_00747930 + ((a) - 0x00747930)))

/* 0x0021D0D0, 0x5CC bytes, matching. Army experience page (controller `pad`, open box `box`): without
 * results (func_0036B260) shows "no experience" in box 0 and moves on (page 1) on its answer;
 * otherwise counts up five values one after another (g_00748A44 is the one counting; the 4th is
 * skipped when g_00669DB8 is set). OK shows them all at once, then moves on. */
int func_0021D0D0(int pad, int box)
{
    char text[256];
    struct {
        int v[5];                          /* 0x00748A30 */
        int step;                          /* 0x00748A44 */
        u8 blink;                          /* 0x00748A48 */
    } *st = (void *)&s_00748A30;
    int pressed = PAD_NOW(pad);
    int answer = box == 5 ? 0 : BOX_ANSWER(box);

    if (func_0036B260() == 0) {
        if (box == 0) {
            if (answer == 1)
                func_0021B660(1);
            return 1;
        }
        func_001204B0(text, g_0044D990);
        func_001B8BF0();
        func_001AE9F0(0, text, 1);
        func_001AFC50(0);
        return 1;
    }
    if (func_0036B260() != 0) {
        switch (st->step) {
        case 0:
            if (st->v[0] >= g_00749410) {
                st->step = 1;
                st->blink = 0;
            } else {
                COUNT_STEP(st->v[0], g_00749410, st->blink);
            }
            break;
        case 1:
            if (st->v[1] >= -g_00749414) {
                st->step = 2;
                st->blink = 0;
            } else {
                COUNT_STEP(st->v[1], -g_00749414, st->blink);
            }
            break;
        case 2:
            if (st->v[2] >= g_00749418) {
                st->step = 3;
                st->blink = 0;
            } else {
                COUNT_STEP(st->v[2], g_00749418, st->blink);
            }
            break;
        case 3:
            if (st->v[3] >= g_0074941C) {
                if (g_00669DB8 == 0) {
                    st->step = 4;
                    st->blink = 0;
                } else {
                    st->step = 5;
                }
            } else {
                COUNT_STEP(st->v[3], g_0074941C, st->blink);
            }
            break;
        case 4:
            if (st->v[4] >= g_00749434)
                st->step = 5;
            else
                COUNT_STEP(st->v[4], g_00749434, st->blink);
            break;
        }
        if (pressed & 0x40) {
            if (st->step < 5) {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->v[0] = g_00749410;
                st->v[1] = -g_00749414;
                st->v[2] = g_00749418;
                st->v[3] = g_0074941C;
                st->v[4] = g_00749434;
                st->step = 5;
            } else {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0021B660(1);
            }
        }
    }
    return 0;
}

/* The officer results page's counters, in the object at 0x00748A4C. */
typedef struct {
    u8 head[0x14];
    int count[7];                          /* +0x14 0x00748A60 (count[5] points, count[6] gold) */
    int phase;                             /* +0x30 0x00748A7C */
    u8 blink;                              /* +0x34 0x00748A80 */
    u8 pad_35[3];
    int wait;                              /* +0x38 0x00748A84 */
    int level;                             /* +0x3C 0x00748A88: experience shown */
} ResultsPage;

/* Per officer slot targets of the officer results page. */
extern int g_0074907C[], g_007490A0[], g_007490C4[], g_007490C8[];

/* The level gauge (0x00772674): two bytes of colour, a byte and a word. */
extern struct {
    u8 a, b, c, pad;
    int d;
} g_00772674_gauge[];
#define SET_GAUGE(x) (g_00772674_gauge[0].a = (x), g_00772674_gauge[0].b = (x), \
                      g_00772674_gauge[0].c = 0, g_00772674_gauge[0].d = 0)

int func_002861B0(void);

/* 0x0021D6A0, 0xB50 bytes, matching. Officer results page: counts up the officer's values (phases 0-5),
 * runs an animation (6, 7), then on OK either shows a level-up (9 waits for box 1, 10 counts the
 * experience) or stores the skills and opens the skills page (3). OK during the counts shows
 * every value. */
#define PB_SKILLS(p) ((SkillEntry *)((u8 *)&s_00747930 + (p) * 0x14C + 0x230))   /* g_00747B60[p].entries */

int func_0021D6A0(int pad, int box)   /* `box` is passed but not read */
{
    ResultsPage *st = (ResultsPage *)g_00748A4C;
    int pressed = PAD_NOW(pad);

    switch (st->phase) {
    case 0:
        if (st->count[0] >= g_0074907C[func_00362320(g_0074794C)]) {
            st->blink = 0;
            st->phase = 1;
        } else {
            COUNT_STEP(st->count[0], g_0074907C[func_00362320(g_0074794C)], st->blink);
        }
        break;
    case 1:
        if (st->count[1] >= g_007490A0[func_00362320(g_0074794C)]) {
            st->blink = 0;
            st->phase = 2;
        } else {
            COUNT_STEP(st->count[1], g_007490A0[func_00362320(g_0074794C)], st->blink);
        }
        break;
    case 2:
        if (st->count[2] >= g_007490C4[0]) {
            st->blink = 0;
            st->phase = 3;
        } else {
            COUNT_STEP(st->count[2], g_007490C4[0], st->blink);
        }
        break;
    case 3:
        if (st->count[3] >= g_007490C8[func_00362320(g_0074794C)]) {
            st->blink = 0;
            st->phase = 4;
        } else {
            COUNT_STEP(st->count[3], g_007490C8[func_00362320(g_0074794C)], st->blink);
        }
        break;
    case 4:
        if (st->count[5] >= g_00749110[func_00362320(g_0074794C)] - -g_0074941C) {
            if (g_00669DB8 == 0)
                st->phase = 5;
            else
                st->phase = 6;
            st->blink = 0;
        } else {
            COUNT_STEP(st->count[5], g_00749110[func_00362320(g_0074794C)] - -g_0074941C, st->blink);
        }
        break;
    case 5:
        if (st->count[6] >= g_00749180[g_0074794C]) {
            st->blink = 0;
            st->phase = 6;
        } else {
            COUNT_STEP(st->count[6], g_00749180[g_0074794C], st->blink);
        }
        break;
    case 6:
        st->phase = 7;
        func_002868F0();
        break;
    case 7:
        if (func_002861B0() != 0)
            st->phase = 8;
        break;
    case 9:
        if (st->wait == 0) {
            if (BOX1_OPEN() == 0) {
                func_001B8F60(1, 6, 8);
                st->wait = 1;
            }
        } else {
            if (BOX1_OPEN() == 0)
                st->phase = 10;
        }
        break;
    case 10:
        if (st->level >= (int)func_002F34E0(g_00748FA4[g_0074794C])) {
            SET_GAUGE(0x40);
            func_0028C310();
            st->phase = 11;
        } else {
            COUNT_STEP(st->level, (int)func_002F34E0(g_00748FA4[g_0074794C]), st->blink);
        }
        break;
    }

    if ((pressed & 0x40) && BOX1_OPEN() == 0) {
        if (st->phase < 6) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            st->count[0] = g_0074907C[func_00362320(g_0074794C)];
            st->count[1] = g_007490A0[func_00362320(g_0074794C)];
            st->count[2] = g_007490C4[0];
            st->count[3] = g_007490C8[func_00362320(g_0074794C)];
            st->count[5] = g_00749110[func_00362320(g_0074794C)] - -g_0074941C;
            st->count[6] = STATE_INTS(0x00749180)[g_0074794C];
            st->phase = 6;
        } else if (st->phase == 8) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            st->wait = 0;
            if (func_0021A7C0(st->count[5] + func_003DCBB0(g_0074794C)) >
                func_0021A7C0(func_003DCBB0(g_0074794C))) {        /* level up */
                st->level = func_003DCBB0(g_0074794C);
                st->phase = 9;
                func_003DC9E0(9);
            } else {
                func_0021AD10(g_0074794C);
                func_0021AC60(g_0074794C, PB_SKILLS(g_0074794C));
                func_0021B660(3);
            }
        } else if (st->phase == 10) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023AD10(7, 0, 0x2CDC, 0x2CDC, 0x1000);
            SET_GAUGE(0x40);
            func_0028C310();
            st->level = func_002F34E0(g_00748FA4[g_0074794C]);
            st->phase = 11;
        } else if (st->phase == 11) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0021AD10(g_0074794C);
            func_0021AC60(g_0074794C, PB_SKILLS(g_0074794C));
            func_0021B660(3);
        }
    }
    return 0;
}

/* ---- Item screen ------------------------------------------------------------------------------ */

/* Non-zero while the item screen's animation runs. */
static inline int item_screen_busy(ItemScreen *st)
{
    if (st->total == 0)
        return 0;
    if (st->now == st->total)
        return 0;
    return 1;
}

/* Clears the slot marks set by func_0021E430. */
#define CLEAR_MARKS(st) \
    do { \
        for (i = 0; i < 8; i++) \
            (st)->mark[i] = 1; \
    } while (0)

#pragma push
#pragma opt_unroll_loops on
/* 0x0021E520, 0x850 bytes, matching. Item screen, choice step: Up/Down pick one of the player's choices
 * (g_00748FAC of them) or "done" (6); OK applies it (kind, bonus, or an attribute: then Left/Right/
 * Up/Down pick the slot, OK writes it); Cancel undoes the last choice, Triangle undoes all. */
int func_0021E520(int pad)
{
    ItemScreen *st = &PV->screen;
    ItemRecord *rec = &st->rec;
    int pressed = PAD_NOW(pad);
    int repeat = (unsigned short)(PAD_READY(pad) ? PAD_REPEAT(pad) : 0);
    int i;
    ItemChoice *c;
    const u8 *q;

    if (item_screen_busy(st))
        return 0;

    if (st->mode == 0) {
        if (pressed & 0x40) {
            if (st->cursor == 6) {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0021B660(6);
                goto end;
            }
            if (st->unused[st->cursor] == 0) {
                func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                c = &PV->c[g_0074794C][st->cursor];
                st->made[st->count].choice = st->cursor;
                if (c->type >= 10 && c->type < 15) {
                    rec->kind = choice_code(c->type);
                    st->unused[st->cursor] = 0;
                    st->made[st->count++].slot = 8;
                } else if (c->type == 15) {
                    pad = rec->item;
                    q = g_00426620 + pad;
                    rec->bonus = *(u8 *)&c->value - q[0x1B18];    /* g_00428138 */
                    st->unused[st->cursor] = 0;
                    st->made[st->count++].slot = 8;
                } else {
                    st->mode = 1;
                    st->slot = func_0021E430(c->type);
                }
            }
        } else if (pressed & 0x10) {                /* cancel: undo the last choice */
            if (st->count > 0) {
                func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0021E1F0(st->count - 1);
            } else {
                func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (pressed & 0x80) {                /* undo every choice */
            func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0021E1F0(0);
        } else if (repeat & 0x1000) {               /* up */
            if (st->cursor == 0) {
                if (pressed & 0x1000) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    st->cursor = 6;
                }
            } else if (st->cursor == 6) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->cursor = g_00748FAC[g_0074794C] - 1;
            } else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->cursor--;
            }
        } else if (repeat & 0x4000) {               /* down */
            if (st->cursor == g_00748FAC[g_0074794C] - 1) {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->cursor = 6;
            } else if (st->cursor == 6) {
                if (pressed & 0x4000) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    st->cursor = 0;
                }
            } else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->cursor++;
            }
        }
    } else if (pressed & 0x40) {                    /* write the attribute in the slot */
        if (st->mark[st->slot] != 0) {
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            c = &PV->c[g_0074794C][st->cursor];   /* g_0074901C */
            rec->attribute[st->slot] = c->type;
            rec->value[st->slot] = *(u8 *)&c->value;
            st->unused[st->cursor] = 0;
            st->mode = 0;
            st->made[st->count++].slot = st->slot;
            CLEAR_MARKS(st);
        } else {
            func_0023AD10(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (pressed & 0x10) {                    /* cancel the slot choice */
        func_0023AD10(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        st->mode = 0;
        CLEAR_MARKS(st);
    } else if (repeat & 0x1000) {                   /* up: previous row (wraps on Up press) */
        if (rec->count > 2) {
            if (st->slot == 0 || st->slot == 1) {
                if (pressed & 0x1000) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    st->slot = (st->slot + (rec->count - 2)) % rec->count;
                }
            } else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->slot = (st->slot + (rec->count - 2)) % rec->count;
            }
        }
    } else if (repeat & 0x4000) {                   /* down: next row */
        if (rec->count > 2) {
            if (st->slot == rec->count - 2 || st->slot == rec->count - 1) {
                if (pressed & 0x4000) {
                    func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    st->slot = (st->slot + 2) % rec->count;
                }
            } else {
                func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                st->slot = (st->slot + 2) % rec->count;
            }
        }
    } else if (pressed & 0xA000) {                  /* left/right: other column */
        func_0023AD10(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (st->slot % 2 == 0)
            st->slot++;
        else
            st->slot--;
    }
end: return 0;
}
#pragma pop

/* ---- Officers page ---------------------------------------------------------------------------- */

#define MAX0(x) ((x) > 0 ? (x) : 0)

typedef struct {
    u8 head[0x62C];
    OfficerResult r[2][8];                 /* g_00747F5C */
} ResultsObj;

/* The entry of the list of officers that levelled up being shown. */
#define RISEN(st) (((OfficersPage *)((u8 *)(st) + (st)->at * 8))->risen[0])

/* Non-zero while the level-up animation runs. */
static inline int level_up_busy(OfficersPage *st)
{
    if (st->total == 0)
        return 0;
    if (st->now == st->total)
        return 0;
    return 1;
}

/* 0x0021EF50, 0x730 bytes, matching. Officers page (controller `pad`): slides the officer rows into place
 * (g_00748F18 = 0), shows the army's level-up (1), then the level-up of each officer in
 * g_00748F1C (3-6, the experience counting up); OK skips each step; at the end (7) opens the save
 * page (9). */
int func_0021EF50(int pad)
{
    OfficersPage *st = (OfficersPage *)g_00748D14;
    int pressed = PAD_NOW(pad);
    int i, officer;

    switch (st->step) {
    case 2:
    case 5:
        break;
    case 0:
        for (i = 0; i < st->count; i++) {
            ShownOfficer *e = &st->shown[i];
            if (e->value_20 != 0) {
                if (e->value_c > e->value_14)
                    e->value_c = MAX0(e->value_c - 0x10) > e->value_c ? e->value_c : MAX0(e->value_c - 0x10);
                else if (e->value_c < e->value_14)
                    e->value_c = MAX0(e->value_c + 0x10) > e->value_14 ? e->value_14 : MAX0(e->value_c + 0x10);
                if (e->value_10 > e->value_18)
                    e->value_10 = MAX0(e->value_10 - 0x10) > e->value_10 ? e->value_10 : MAX0(e->value_10 - 0x10);
                else if (e->value_10 < e->value_18)
                    e->value_10 = MAX0(e->value_10 + 0x10) > e->value_18 ? e->value_18 : MAX0(e->value_10 + 0x10);
                if (e->value_c == e->value_14 && e->value_10 == e->value_18)
                    e->value_20 = 0;
            }
        }
        for (i = 0; i < st->count; i++) {
            if (st->shown[i].value_20 != 0)
                break;
        }
        if (i >= st->count) {
            if (g_00748F84 == 0 && st->army_level_up != 0) {
                func_003E0320(1);
                st->step = 1;
            } else {
                st->step = 2;
            }
        } else {
            if (st->blink % 2 == 1)
                func_0023AD10(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            st->blink = (st->blink + 1) % 2;
        }
        break;
    case 1:
        if (level_up_busy(st) == 0) {
            func_0023AD10(7, 0, 0x2CDC, 0x2CDC, 0x1000);
            st->step = 2;
        }
        break;
    case 3:
        st->step = 4;
        break;
    case 4:
        officer = func_003620E0(RISEN(st).side, RISEN(st).slot);
        if (st->experience >= (int)func_002F34E0(officer)) {
            SET_GAUGE(0x40);
            func_0028C310();
            st->step = 5;
        } else {
            COUNT_STEP(st->experience, (int)func_002F34E0(officer), st->blink);
        }
        break;
    case 6:
        st->at++;
        if (st->at < st->risen_count) {
            st->experience = ((ResultsObj *)&s_00747930)->r[RISEN(st).side][RISEN(st).slot].stats[0];
            func_003E0320(3);
            SET_GAUGE(0);
            func_0028C330(0x12E, 0x44);
            st->step = 3;
        } else {
            st->step = 7;
        }
        break;
    }

    if (pressed & 0x40) {
        switch (st->step) {
        case 0:
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            for (i = 0; i < st->count; i++) {
                st->shown[i].value_c = st->shown[i].value_14;
                st->shown[i].value_10 = st->shown[i].value_18;
            }
            break;
        case 4:
            st->experience = func_002F34E0(func_003620E0(RISEN(st).side, RISEN(st).slot));
            SET_GAUGE(0x40);
            func_0028C310();
            st->step = 5;
            break;
        case 5:
            if (st->at == st->risen_count) {
                func_0021B660(9);
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0021C390();
            } else {
                st->step = 6;
                func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        case 2:
            func_0023AD10(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (st->risen_count > 0)
                st->step = 3;
            else
                st->step = 7;
            break;
        }
    }
    if (st->step == 7) {
        func_0021B660(9);
        func_0021C390();
        g_007729FC = 0;
    }
    return 0;
}
