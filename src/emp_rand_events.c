/*
 * emp_rand_events.c - Empire turn events between 0x003300D0 and 0x00334A8C: starting a scene or an
 * event by number (0x0032F770 holds the current one: < 0x1B scenes, < 0x177 story events, < 0x1BE
 * stills), the turn's event dispatcher, and random events (merchants offering stats or horses,
 * officers asking to join, a scripted battle offer). State of the running random event: gp
 * 0x0045D730 (step), 0x0045D738 (an offer was shown), 0x0045D734, 0x0045D72C, 0x0045D728,
 * 0x0045D740 (the chosen officer). Original file name unknown.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EMP_RAND_EVENTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

int func_002F7D90(int k, int (*keep)(), int a, int b, int sort, int unused);   /* (emp_officer.c) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

extern int g_0045D880[];   /* the scene manager (main.c): +0x14 previous, +0x18 current, +0x1C next, +0x20 requested */
#define SCENE_W(o) (g_0045D880[(o) / 4])
extern u8 g_00669DB2[];    /* (settings) a volume */
extern u32 g_00669DB8[];   /* (settings) the game mode */
extern int g_0045D728, g_0045D72C, g_0045D730, g_0045D734, g_0045D738, g_0045D73C;
extern int g_0045D740, g_0045D020;       /* (small data) */
extern char g_0069395E, g_006935DC;
extern u8 g_00500764[], g_00500765[];      /* pad 1 state (reached with lui) */
extern u16 g_0050074C[];
extern char g_007B4E60[];                /* the message text */
extern char *g_0042D3E0[];               /* stat names ("Vitality"...) */
extern char *g_0042DF00[];               /* horse names ("Chestnut"...) */

typedef struct { int v[7]; } Ints7;
typedef struct { int v[8]; } Ints8;
typedef struct { int v[0xA]; } Ints10;
extern int g_00415050[8], g_004150C0[8];
extern int g_00415070[7];
extern int g_00415090[10];

#define PAD1_PRESSED() ((g_00500764[0] & 1) == 0 || (g_00500765[0] & 1) != 1 ? 0 : g_0050074C[0])

void func_00228180(void);
void func_00334670(int k);
int func_00330650(int k);
void func_00331720(int k);
void func_00331860(int k);
void func_003319A0(int k);
void func_003315E0(int k);
int func_001204B0(char *to, const char *f, ...);
int func_001207E0(const char *a, const char *b);
char *func_00120928(char *to, const char *from);
int func_003303B0(int k);
int func_003301A0(int k);

#define PROVINCE_OK(p) ((p) >= 0 && (p) < func_0030AB90())

/* 0x003300D0, 0x8C bytes, matching. Starts still 0x1BC (a message about officer 0x1A). */
int func_003300D0(void)
{
    char name[32];

    func_003303B0(0x1BC);
    func_0032F770(0x1BC);
    func_00120928(name, func_002F8DB0(func_002F4080(0x1A)));
    func_001204B0(g_007B4E60, (const char *)(func_00390760(0x6C)), func_002F2890(0x1A), name);
    func_00374EE0(PS2_ADDR(g_007B4E60));
    func_002F7610(0x1A);
    return 5;
}

/* 0x00330160, 0x40 bytes, matching. Waits for the message box to close. */
int func_00330160(void)
{
    int r = 5;

    if (func_00375B90() == 1) {
        func_0032F770(-1);
        r = 0;
    }
    return r;
}

/* 0x003301A0, 0x14C bytes, matching. Starts scene `k` (< 0x1B). */
int func_003301A0(int k)
{
    func_00228180();
    func_0017E0C0(g_00669DB2[0] * 8 / 10, 0x1E);
    func_0017DEA0(1);
    func_0032F770(k);
    func_0032FAA0();
    func_003638D0();
    g_00669DB8[0] = 0;
    if (SCENE_W(0x1C) >= 0x18 && SCENE_W(0x20) >= 0x18)
        *(volatile int *)&SCENE_W(0x1C) = 9;
    if (SCENE_W(0x20) < 0x18 && SCENE_W(0x18) != SCENE_W(0x20)) {
        SCENE_W(0x14) = SCENE_W(0x18);
        SCENE_W(0x18) = SCENE_W(0x20);
        SCENE_W(0x1C) = 0x18;
    } else {
        SCENE_W(0x14) = SCENE_W(0x18);
        SCENE_W(0x18) = SCENE_W(0x1C);
        SCENE_W(0x1C) = SCENE_W(0x20);
    }
    func_0032E7A0(1);
    func_00334670(k);
    if (k == 0x17)
        g_0045D734 = 1;
    return 1;
}

/* 0x003302F0, 0x2C bytes, matching. */
void func_003302F0(int k)
{
    func_003D32C0(k);
    func_003301A0(k);
}

/* 0x00330320, 0x8C bytes, matching. Starts story event `k` (0x1B..0x176). */
int func_00330320(int k, int a)
{
    if (k < 0x1B || k > 0x176)
        return 0;
    func_00329D70(a);
    func_0023A3D0();
    func_0032B730(k);
    func_0032F770(k);
    func_0032D110();
    func_003698F0();
    func_0032B5B0();
    func_0032FEF0(3);
    func_00334670(k);
    return 1;
}

/* 0x003303B0, 0x88 bytes, matching. Plays still event `k` (0x177..0x1BD) at once, keeping the music. */
int func_003303B0(int k)
{
    int m = func_0017E0A0();

    if (k < 0x177 || k > 0x1BD)
        return 0;
    func_0032F770(k);
    func_0017D8E0(k - 0x177);
    func_00334670(k);
    func_0032F770(-1);
    if (m != 0x69)
        func_0017E010(m);
    return 1;
}

/* 0x00330440, 0x210 bytes, matching. First-time explanations for screen `s`. */
int func_00330440(int s)
{
    int v = func_00337A10(0xF4);

    switch (s) {
    case 6:
    case 7:
        if (func_00329540(0x1B1) == 0) {
            func_003303B0(0x1B1);
            return 0;
        }
        break;
    case 8:
        if (func_003C0720() == 0) {
            if (func_00329540(0x19) == 0) {
                func_0032FF70(2);
                func_003301A0(0x19);
            }
        } else if (func_00329540(0x1A) == 0) {
            func_0032E8A0(0, 0x10);
            func_003301A0(0x1A);
        }
        break;
    case 9:
        if (func_003C0720() == 0) {
            if (func_00329540(0x1A4) == 0) {
                func_003303B0(0x1A4);
                return 0;
            }
        } else if (func_00329540(0x19) == 0) {
            func_0032FF70(v);
            func_003301A0(0x19);
        }
        break;
    case 10:
        if (func_00329540(0x182) == 0) {
            func_003303B0(0x182);
            return 0;
        }
        break;
    case 0xB:
        if (func_00329540(0x17D) == 0) {
            func_003303B0(0x17D);
            return 0;
        }
        break;
    case 0xC:
    case 0xD:
        if (func_00329540(0x19E) == 0) {
            func_003303B0(0x19E);
            return 0;
        }
        break;
    case 0xE:
        if (func_00329540(0x19) == 0) {
            func_0032FF70(0x10);
            func_003301A0(0x19);
        }
        break;
    case 0xF:
        if (func_00329540(0x1A) == 0) {
            func_0032E8A0(0, 0);
            func_003301A0(0x1A);
        }
        break;
    case 0x10:
    case 0x11:
    case 0x12:
        break;
    }
    if (func_0032F780() == -1) {
        func_0023A3D0();
        func_0030E100();
    }
    return 0;
}

/* 0x00331010, 0x88 bytes, matching. A price step from the player's gold. */
int func_00331010(void)
{
    int g = func_002F9060(func_00327D50()) * 10;

    if (g < 5000)
        return 1000;
    if (g < 10000)
        return 2000;
    if (g < 20000)
        return 5000;
    if (g < 50000)
        return 10000;
    return 20000;
}

#pragma push
#pragma opt_propagation off
/* 0x003310A0, 0x170 bytes, matching. The four allies' message (gp 0x0045D734 steps): their names into
 * message 0x131. */
int func_003310A0(void)
{
    int r = 5;
    char *msg = g_007B4E60;
    char n0[32], n1[32], n2[32], n3[32];

    switch (g_0045D734) {
    case 1:
        func_001204B0(n0, func_002F2890(func_00327AE0(0)));
        func_001204B0(n1, func_002F2890(func_00327AE0(1)));
        func_001204B0(n2, func_002F2890(func_00327AE0(2)));
        func_001204B0(n3, func_002F2890(func_00327AE0(3)));
        func_001204B0(msg, (const char *)func_00390760(0x131), n0, n1, n2, n3);
        func_00374EE0(PS2_ADDR(msg));
        g_0045D734 = 2;
        break;
    case 2:
        {
            int v;

            if ((*(u8 *)PS2_PTR(0x0069395E)) == 0 || (*(u8 *)PS2_PTR(0x0069395E)) == 0xFF)
                v = 0;
            else
                v = 1;
            if (!v)
                g_0045D734 = 3;
        }
        break;
    case 3:
        func_003752D0();
        if (func_00375B90() == 1)
            g_0045D734 = 0;
        break;
    default:
        return 0;
    }
    return r;
}
#pragma pop

/* 0x00331210, 0x34 bytes, matching. Ends the turn's event. */
void func_00331210(void)
{
    func_0023A3D0();
    func_0030E100();
    func_0032FF10(0);
    g_0045D72C = 0;
    g_0045D734 = 0;
}

/* 0x00331250, 0x390 bytes, matching. Runs the event of turn phase `ph`: 5 while one is running. */
int func_00331250(int ph)
{
    int k, r = 0;

    func_00327C70();
    if (func_0032FF00() == 0) {
        switch (ph) {
        case 1:
            func_003D3280();
            if (func_00329370(0x14) > 0 || func_00329370(0x15) > 0 || func_00329370(0x16) > 0) {
                func_00331210();
                return 0;
            }
            break;
        case 2:
            if (g_0045D734 != 0) {
                r = func_003310A0();
                if (r == 5)
                    return r;
            }
            if (func_0032EAC0() == 1) {
                func_00331210();
                return r;
            }
            break;
        case 3:
            if (g_0045D72C != 0) {
                func_00331210();
                return 0;
            }
            break;
        case 4:
            if (func_00329370(0x10) > 0 || func_00329370(0x11) > 0 || func_00329370(0x12) > 0) {
                func_00331210();
                return 0;
            }
            break;
        case 0:
        case 5:
            if (func_0032F780() == 0x1BC)
                return func_00330160();
            if (func_0032EAC0() == 1)
                func_003292D0(0, 1);
            if (func_00329370(0) > 0) {
                func_00331210();
                return 0;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            if (g_0045D72C != 0) {
                func_00331210();
                return 0;
            }
            break;
        case 10:
        case 0xB:
            if (func_00329370(0x3A) > 0) {
                func_00331210();
                return 0;
            }
            break;
        case 0xC:
        case 0xD:
            if (g_0045D72C != 0) {
                func_00331210();
                return 0;
            }
            break;
        }
        k = func_00330650(ph);
        if (k != -1) {
            func_0032F770(k);
            func_0032EFC0();
            func_003D32C0(k);
            if (ph == 0 || ph == 5)
                func_003292D0(0, 2);
            if (ph == 4 || ph == 1)
                func_003292D0(k, 1);
            if (ph == 9)
                func_003292D0(k, 1);
            g_0045D72C = 1;
            if (func_0032F780() == 0x1BC)
                return func_003300D0();
            if (k < 0x1B) {
                func_0032FEF0(1);
                if (func_003301A0(k) != 0)
                    func_0032FEF0(0);
            } else if (k < 0x177) {
                func_00330320(k, 0);
            } else if (k < 0x1BE) {
                func_003303B0(k);
                return 0;
            }
        }
    }
    if (func_0032F780() == -1) {
        func_00331210();
    } else if (func_0032F780() != -1) {
        func_0030E240();
        func_0030E210();
        r = 5;
    }
    return r;
}

/* 0x00331AE0, 0x1C8 bytes, matching. A queued event with a yes/no answer (gp 0x0045D728 steps). */
int func_00331AE0(void)
{
    int r = 5, a;

    switch (g_0045D728) {
    case 0:
        a = func_003D31F0();
        if (a != -1) {
            g_0045D020 = a;
            func_003315E0(a);
            g_0045D728 = 1;
            func_00376100(4, 5, -1);
        } else {
            r = 0;
        }
        break;
    case 1:
        func_003752D0();
        if (func_00375B90() == 1) {
            func_003319A0(g_0045D020);
            g_0045D728 = 2;
        }
        break;
    case 2:
        func_003752D0();
        a = func_00375B90();
        if (a != 5) {
            if (a == 2) {
                g_0045D728 = 3;
                func_00331720(g_0045D020);
            } else if (a == 3) {
                g_0045D728 = 4;
                func_00331860(g_0045D020);
            }
        }
        break;
    case 3:
        func_003752D0();
        if (func_00375B90() == 1) {
            g_0045D728 = 0;
            func_003295F0(g_0045D020, 1);
            r = 0;
            g_0045D020 = -1;
        }
        break;
    case 4:
        func_003752D0();
        if (func_00375B90() == 1) {
            func_00376100(4, -1, -1);
            g_0045D728 = 0;
            func_003EAC10(g_0045D020);
            func_003295F0(g_0045D020, 2);
            r = 0;
            g_0045D020 = -1;
        }
        break;
    }
    return r;
}

/* 0x00331CB0, 0x1B8 bytes, matching. Picks new random provinces for the four rumour slots (50%). */
void func_00331CB0(void)
{
    int k, i, p;

#ifdef SW2E_PC
    p = 0;   /* (the original leaves it unset when there is no province) */
#endif
    for (k = 0; k < 4; k++) {
        if (RANDOM() % 100 < 0x32)
            continue;
        for (i = 0; i < func_0030AB90() * 5; i++) {
            int n = func_0030AB90();

            p = n != 0 ? RANDOM() % n : 0;
            if (p != func_00327F60() && p != func_00327FD0() && p != func_00328040()
                && p != func_003280B0())
                break;
        }
        switch (k) {
        case 0:
            func_00327F00(p);
            break;
        case 1:
            func_00327F70(p);
            break;
        case 2:
            func_00327FE0(p);
            break;
        case 3:
            func_00328050(p);
            break;
        }
    }
}

/* A merchant's gain: how far the closer of the two prices is from 1000, at most `cap`. */
static inline int merchant_gain(int o, int cap)
{
    int a = func_002FABC0(o), v;

    if (1000 - func_002FAAD0(o) < 1000 - a)
        v = func_002FAAD0(o);
    else
        v = func_002FABC0(o);
    v = 1000 - v;
    if (v > cap - 1)
        v = cap;
    return v;
}

/* A merchant's gift: a stat from list `stats` (0x28 ends it) the player has lowest (0-2), or, when
 * 0x001A06D0 is set, a horse from `horses` not yet in the stable; 0 when there is none. */
static inline int merchant_gift(int o, int *stats, int *horses)
{
    int s = 0x28, lv, i;

    if (func_001A06D0() == 0) {
        lv = 0;
        do {
            if (stats[0] != 0x28) {
                for (i = 0; stats[i] != 0x28; i++) {
                    if (lv == func_002FA9E0(o, stats[i])) {
                        s = stats[i];
                        break;
                    }
                }
            }
        } while (s == 0x28 && ++lv < 3);
        if (s == 0x28)
            return 0;
        func_002FAA50(o, s, lv + 1);
        func_001204B0(g_007B4E60, (const char *)(func_00390760(8)), g_0042D3E0[s], func_0030CB80(lv + 1));
        func_00374EE0(PS2_ADDR(g_007B4E60));
    } else {
        int free;
        char *name;

        do {
            free = 1;
            s = horses[RANDOM() % 6];
            name = g_0042DF00[s];
            for (i = 0; i < 4; i++) {
                if (func_001207E0((char *)func_0019FBC0(i) + 0x13, name) == 0) {
                    free = 0;
                    break;
                }
            }
        } while (!free);
        func_001A0020(s);
        func_001204B0(g_007B4E60, (const char *)(func_00390760(9)), name);
        func_00374EE0(PS2_ADDR(g_007B4E60));
    }
    return 1;
}

/* 0x00331E70, 0x794 bytes. The travelling merchant (event 0x41: answers 0x42/0x43). */
int func_00331E70(void)
{
    int o = func_00327D50(), v;
    int r1 = (RANDOM() & 0xFFFF) % 10;
    int r2 = (RANDOM() & 0xFFFF) % 100;
    Ints8 stats = *(Ints8 *)g_00415050;
    Ints7 horses = *(Ints7 *)g_00415070;

    if (func_00329370(0) > 0) {
        g_0045D738 = 0;
        return 0;
    }
    switch (g_0045D730) {
    case 0:
        func_00331CB0();
        g_0045D738 = 0;
        if (func_00329370(0x41) > 0)
            return 0;
        if (func_003293C0() == 10)
            return 0;
        if (func_0030C250(func_00327F60()) == 0)
            return 0;
        if (func_002F9060(func_00327D50()) < 0x32)
            return 0;
        if (func_00327E90() <= r1)
            return 0;
        if (func_002FABC0(o) == 1000)
            return 0;
        if (func_002FAAD0(o) == 1000)
            return 0;
        if (func_001A06D0() == 0 && func_002FA9E0(o, 0x1E) > 2 && func_002FA9E0(o, 0x1F) > 2
            && func_002FA9E0(o, 0x20) > 2 && func_002FA9E0(o, 0x22) > 2
            && func_002FA9E0(o, 0x23) > 2 && func_002FA9E0(o, 0x24) > 2
            && func_002FA9E0(o, 0x26) > 2)
            return 0;
        func_0030E140(0x41, -1, -1, -1);
        g_0045D730 = 1;
        func_003292D0(0x41, 6);
        g_0045D738 = 1;
        break;
    case 1:
        if (func_0030E1F0() == 2) {
            if (*(int *)(((u8 *)func_0030E0F0()) + 0x10) == 0) {
                func_0030E100();
                func_0030E140(0x43, -1, -1, -1);
                g_0045D730 = 3;
            } else {
                func_0030E100();
                func_0030E140(0x42, -1, -1, -1);
                g_0045D730 = 2;
            }
        }
        break;
    case 2:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            g_0045D730 = 4;
        }
        break;
    case 3:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            g_0045D730 = 0;
            return 0;
        }
        break;
    case 4:
        func_002F9130(o, 0x32);
        if (func_00327E90() * 2 + 5 < r2) {
            g_0045D730 = 5;
            v = merchant_gain(o, 5);
            func_002FAB40(o, v + func_002FAAD0(o));
            func_001204B0(g_007B4E60, (const char *)(func_00390760(0x88)), func_0030CB80(v));
            func_00374EE0(PS2_ADDR(g_007B4E60));
            return 5;
        }
        g_0045D730 = 6;
        func_002FAB40(o, func_002FAAD0(o) + 1);
        func_001204B0(g_007B4E60, (const char *)(func_00390760(0x89)), func_0030CB80(1));
        func_00374EE0(PS2_ADDR(g_007B4E60));
        break;
    case 5:
        func_003752D0();
        if (func_00375B90() == 1) {
            if (!merchant_gift(o, stats.v, horses.v)) {
                g_0045D730 = 0;
                return 0;
            }
            g_0045D730 = 6;
        }
        break;
    case 6:
        func_003752D0();
        if (func_00375B90() == 1) {
            g_0045D730 = 0;
            return 0;
        }
        break;
    }
    return 5;
}

/* 0x00332610, 0x8AC bytes. The rich merchant (event 0x3E: answers 0x3F/0x40). */
int func_00332610(void)
{
    int o = func_00327D50(), v;
    int r1 = (RANDOM() & 0xFFFF) % 10;
    int r2 = (RANDOM() & 0xFFFF) % 100;
    Ints10 stats = *(Ints10 *)g_00415090;
    Ints8 horses = *(Ints8 *)g_004150C0;

    if (func_00329370(0) > 0)
        return 0;
    switch (g_0045D730) {
    case 0:
        if (g_0045D738 != 0)
            return 0;
        if (func_00329370(0x3E) != 0)
            return 0;
        if (func_003293C0() == 10)
            return 0;
        if (func_0030C250(func_00327F60()) == 0)
            return 0;
        if (func_002F9060(func_00327D50()) < 100)
            return 0;
        if (func_00327E90() <= r1)
            return 0;
        if ((u32)func_002FABC0(o) <= RANDOM() % 100)
            return 0;
        if (func_002FABC0(o) == 1000)
            return 0;
        if (func_002FAAD0(o) == 1000)
            return 0;
        if (func_001A06D0() == 0 && func_002FA9E0(o, 0x14) > 2 && func_002FA9E0(o, 0x15) > 2
            && func_002FA9E0(o, 0x16) > 2 && func_002FA9E0(o, 0x17) > 2
            && func_002FA9E0(o, 0x18) > 2 && func_002FA9E0(o, 0x19) > 2
            && func_002FA9E0(o, 0x1A) > 2 && func_002FA9E0(o, 0x1B) > 2
            && func_002FA9E0(o, 0x1C) > 2)
            return 0;
        func_0030E140(0x3E, -1, -1, -1);
        g_0045D730 = 1;
        func_003292D0(0x3E, 6);
        return 5;
    case 1:
        if (func_0030E1F0() == 2) {
            if (*(int *)(((u8 *)func_0030E0F0()) + 0x10) == 0) {
                func_0030E100();
                func_0030E140(0x40, -1, -1, -1);
                g_0045D730 = 3;
            } else {
                func_0030E100();
                func_0030E140(0x3F, -1, -1, -1);
                g_0045D730 = 2;
            }
        }
        break;
    case 2:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            g_0045D730 = 4;
        }
        break;
    case 3:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            g_0045D730 = 0;
            return 0;
        }
        break;
    case 4:
        func_002F9130(o, 100);
        if (func_00327E90() * 2 + 5 < r2) {
            g_0045D730 = 5;
            v = merchant_gain(o, 5);
            func_002FAB40(o, v + func_002FAAD0(o));
            func_001204B0(g_007B4E60, (const char *)(func_00390760(0x8B)), func_0030CB80(v));
        } else {
            g_0045D730 = 6;
            v = merchant_gain(o, 2);
            func_002FAB40(o, v + func_002FAAD0(o));
            func_001204B0(g_007B4E60, (const char *)(func_00390760(0x8C)), func_0030CB80(v));
        }
        func_00374EE0(PS2_ADDR(g_007B4E60));
        break;
    case 5:
        func_003752D0();
        if (func_00375B90() == 1) {
            if (!merchant_gift(o, stats.v, horses.v)) {
                g_0045D730 = 0;
                return 0;
            }
            g_0045D730 = 6;
        }
        break;
    case 6:
        func_003752D0();
        if (func_00375B90() == 1) {
            g_0045D730 = 0;
            return 0;
        }
        break;
    }
    return 5;
}

/* A rumour province's event `k`: shown when the province is valid, ours?, the event not seen yet and
 * 0x002F7D90 counts something there. */
/* Whether `p` is a province number. */
static inline int prov_ok(int p)
{
    return p >= 0 && p < func_0030AB90();
}

static inline void rumour_event(int p, int k)
{
    if (prov_ok(p) && func_0030C250(p) != 0 && func_00329370(k) == 0
        && func_002F7D90(0, func_002F86B0, p, 0, 0, 0) > 0) {
        func_0030E140(k, -1, -1, -1);
        g_0045D730 = 10;
        func_003292D0(k, 5);
    }
}

/* 0x00332EC0, 0x2CC bytes, matching. Rumours about three provinces (events 0x74-0x76). */
int func_00332EC0(void)
{
    func_00327D50();
    if (func_00329370(0) > 0)
        return 0;
    if (g_0045D730 != 10) {
        if (g_0045D730 != 0)
            return 5;
        if (func_003293C0() == 10)
            return 0;
        if (func_00327E90() < 5)
            return 0;
        rumour_event(func_00327FD0(), 0x74);
        if (g_0045D730 == 0)
            rumour_event(func_00328040(), 0x75);
        if (g_0045D730 == 0)
            rumour_event(func_003280B0(), 0x76);
        if (g_0045D730 == 0) {
            g_0045D730 = 0;
            return 0;
        }
    } else {
        if (func_0030E1F0() == 2) {
            func_0030E100();
            g_0045D730 = 0;
            return 0;
        }
    }
    return 5;
}

/* Whether `c` is an officer number. */
static inline int ofc_ok(int c)
{
    return c >= 0 && c < 0x19F;
}

/* 0x00333190, 0x4B8 bytes, matching. An officer asks to join (event 0x1D). */
int func_00333190(void)
{
    int d = func_00327D50(), me = func_00327820(), n2 = 0, o, n1 = 0, w, ok, c, t0;
    char *msg = g_007B4E60;
    int list2[0x19F], list1[0x19F];
    char t[0x80], name[0x20], name2[0x20];

    if (func_00329370(0) > 0)
        return 0;
    switch (g_0045D730) {
    case 0:
        if (func_00329370(0x1D) > 0)
            return 0;
        if (func_003293C0() == 10)
            return 0;
        c = func_00327870();
        if (ofc_ok(c) && func_002F4450(c) + func_002F45A0(c) < 7)
            return 0;
        if (func_002FB430(d) < 5)
            return 0;
        for (o = 0; o < 0x19F; o++) {
            ok = 0;
            if (o < 0)
                ;
            else if (o < 0x19F)
                ok = 1;
            if (!ok)
                continue;
            if (o == me)
                continue;
            if (func_0032EB40(me, o, 0) == 0)
                continue;
            if (func_002F3DC0(o) != 2)
                continue;
            if (func_002F41E0(o) < 5)
                continue;
            t0 = func_002F3380(o);
            if (!(0x14 < (u32)(func_00327C70() - t0)))
                continue;
            if (func_002F42F0(o) < 0xF)
                continue;
            if (func_00327B10(o) != 4)
                continue;
            if (o == (int)func_00327870())
                continue;
            if (o < 0x1C || o >= 0x190)
                list1[n1++] = o;
            else
                list2[n2++] = o;
        }
        if (n1 > 0) {
            w = n1 != 0 ? (RANDOM() & 0xFFFF) % (u32)n1 : 0;
            g_0045D740 = list1[w];
        } else if (n2 > 0) {
            w = n2 != 0 ? (RANDOM() & 0xFFFF) % (u32)n2 : 0;
            g_0045D740 = list2[w];
        } else {
            return 0;
        }
        func_001AEDB0(0, -1, 0x116, 0);
        func_001204B0(t, (const char *)(func_00390760(0x8E)), func_002F2890(g_0045D740));
        func_001AE9F0(1, t, 1);
        func_001AFC50(1);
        g_0045D730 = 1;
        break;
    case 1:
        if (*(u8 *)PS2_PTR(0x006935DC) == 4) {
            func_001AFFB0(1);
            func_0030E100();
            func_0030E140(0x1D, g_0045D740, me, -1);
            func_00327830(g_0045D740);
            func_003292D0(0x1D, 7);
            g_0045D730 = 2;
        } else if (*(u8 *)PS2_PTR(0x006935DC) == 5) {
            func_001AFFB0(1);
            func_003292D0(0x1D, 7);
            g_0045D730 = 0;
            return 0;
        }
        break;
    case 2:
        if (func_0030E1F0() == 2) {
            func_0030E100();
            func_001204B0(name, func_002F2890(g_0045D740));
            func_001204B0(name2, func_002F2A30(me));
            func_001204B0(msg, (const char *)(func_00390760(0x8F)), name, name2);
            func_00374EE0(PS2_ADDR(msg));
            g_0045D730 = 10;
        }
        break;
    case 10:
        func_003752D0();
        if (func_00375B90() == 1) {
            g_0045D730 = 0;
            return 0;
        }
        break;
    }
    return 5;
}

/* 0x00333650, 0x3EC bytes, matching. The scripted alliance battle offer (still 0x1B1, officers 4 and 8). */
int func_00333650(void)
{
    int a = 0x19, b = a;
    char *msg = g_007B4E60;
    int p1 = 5, p2 = 8;

    if (func_003C1850() != 0) {
        if (func_00327C00() == 2) {
            p1 = 0;
            p2 = 3;
        } else {
            return 0;
        }
    }
    if (g_0045D730 < 10) {
        if (func_0032EE10(4) == 0)
            return 0;
        a = func_002F4080(4);
        if (func_0032EE10(8) == 0)
            return 0;
        b = func_002F4080(8);
        if (!prov_ok(a))
            return 0;
        if (!prov_ok(b))
            return 0;
    }
    switch (g_0045D730) {
    case 0:
        if (func_00327C00() == 10)
            return 0;
        if (func_00329540(0x1B1) != 0)
            return 0;
        if (func_00327C80() != 0x619)
            return 0;
        if ((u32)func_00327C70() < 2)
            return 0;
        if (func_00327820() == 4)
            return 0;
        if (func_00327820() == 8)
            return 0;
        if (func_0030AFF0(p1) != func_002F4080(4))
            return 0;
        if (func_0030AFF0(p2) != func_002F4080(8))
            return 0;
        if (func_003C0C60(a, b) != 0)
            return 0;
        func_001204B0(msg, (const char *)(func_00390760(0x112)));
        func_00374EE0(PS2_ADDR(msg));
        func_003A90E0(0, p1, p2);
        g_0045D730 = 1;
        break;
    case 1:
        func_003752D0();
        if (func_00375B90() == 1) {
            func_003303B0(0x1B1);
            func_003A93B0(p1, p2, 0);
            g_0045D730 = 2;
        }
        break;
    case 2:
        if (func_003A9460() != 0 && ((u16)(((g_00500764[0] & 1) ? (g_00500765[0] & 1) == 1 : 0) ? g_0050074C[0] : 0) & 0x40) == 0)
            break;
        func_0023AA40();
        func_003A9440();
        g_0045D730 = 3;
        break;
    case 3:
        func_001204B0(msg, (const char *)(func_00390760(0x113)));
        func_00374EE0(PS2_ADDR(msg));
        g_0045D730 = 10;
        break;
    case 10:
        func_003752D0();
        if (func_00375B90() == 1) {
            func_003A9170();
            func_003A7D90();
            g_0045D730 = 0;
            return 0;
        }
        break;
    }
    return 5;
}

/* Whether force `f` is a real force. */
static inline int ev_force_ok(int f)
{
    return f >= 0 && f < func_0030AB90();
}

/* 0x00333A40, 0x5BC bytes, matching. Empire screen 12: a historical event (still 0x1A4), like 0x00334000.
 * Checked each turn (step 0, gp 0x0045D730): the player's officer is none of 2, 0x10, 0x12, 0xE8,
 * outside scenario mode 2, 0x003C1850 and turn 10, not seen, in month 0x622 from the second year,
 * provinces 0xC and 0xB held by officer 2's force, 10 by officer 0x10's, 7 by officer 0xE8's and
 * 0xD by officer 0x12's, officers 2 / 0x10 and 0x12 / 0xE8 allied but not across, and officer 5
 * at hand of officer 0x12 (0x0032EB40): message 0x114 and the map on provinces 0xC / 0xD (step 1);
 * the still (step 2); after the cross button message 0x115 (step 10); then the map is redrawn
 * (0x003A7D90) and back to 0. Returns 5 while running, 0 otherwise. */
int func_00333A40(void)
{
    int f2 = 0x19, f16 = f2, f232 = f2, f18 = f2;
    char *msg = g_007B4E60;

    if (g_0045D730 < 10) {
        if (func_0032EE10(2) == 0)
            return 0;
        f2 = func_002F4080(2);
        if (func_0032EE10(0x10) == 0)
            return 0;
        f16 = func_002F4080(0x10);
        if (func_0032EE10(0xE8) == 0)
            return 0;
        f232 = func_002F4080(0xE8);
        if (func_0032EE10(0x12) == 0)
            return 0;
        f18 = func_002F4080(0x12);
        if (!ev_force_ok(f2))
            return 0;
        if (!ev_force_ok(f16))
            return 0;
        if (!ev_force_ok(f232))
            return 0;
        if (!ev_force_ok(f18))
            return 0;
    }
    switch (g_0045D730) {
    case 0:
            if (func_00327820() == 2)
                return 0;
            if (func_00327820() == 0x10)
                return 0;
            if (func_00327820() == 0x12)
                return 0;
            if (func_00327820() == 0xE8)
                return 0;
            if (func_003C1850() != 0)
                return 0;
            if (func_00327C00() == 10)
                return 0;
            if (func_00329540(0x1A4) != 0)
                return 0;
            if (func_00327C80() != 0x622)
                return 0;
            if (func_00327C70() < 2)
                return 0;
            if (func_0030AFF0(0xC) != func_002F4080(2))
                return 0;
            if (func_0030AFF0(0xB) != func_002F4080(2))
                return 0;
            if (func_0030AFF0(10) != func_002F4080(0x10))
                return 0;
            if (func_0030AFF0(7) != func_002F4080(0xE8))
                return 0;
            if (func_0030AFF0(0xD) != func_002F4080(0x12))
                return 0;
            if (func_003C0C60(f2, f16) == 0)
                return 0;
            if (func_003C0C60(f18, f232) == 0)
                return 0;
            if (func_003C0C60(f2, f18) != 0)
                return 0;
            if (func_003C0C60(f2, f232) != 0)
                return 0;
            if (func_003C0C60(f16, f18) != 0)
                return 0;
            if (func_003C0C60(f16, f232) != 0)
                return 0;
            if (func_0032EB40(0x12, 5, 0) == 0)
                return 0;
            func_001204B0(msg, (const char *)func_00390760(0x114));
            func_00374EE0(PS2_ADDR(msg));
            func_003A90E0(0, 0xC, 0xD);
            g_0045D730 = 1;
        break;
    case 1:
            func_003752D0();
            if (func_00375B90() == 1) {
                func_003303B0(0x1A4);
                func_003A93B0(0xC, 0xD, 0);
                g_0045D730 = 2;
            }
        break;
    case 2:
            if (func_003A9460() != 0 && ((u16)(((g_00500764[0] & 1) ? (g_00500765[0] & 1) == 1 : 0) ? g_0050074C[0] : 0) & 0x40) == 0)
                break;
            func_0023AA40();
            func_003A9440();
            g_0045D730 = 3;
        break;
    case 3:
            func_001204B0(msg, (const char *)func_00390760(0x115));
            func_00374EE0(PS2_ADDR(msg));
            g_0045D730 = 10;
        break;
    case 10:
            func_003752D0();
            if (func_00375B90() == 1) {
                func_003A9170();
                func_003A7D90();
                g_0045D730 = 0;
                return 0;
            }
        break;
    }
    return 5;
}

/* 0x00334000, 0x670 bytes, matching. Empire screen 13: a historical event (still 0x182). Checked each turn
 * (step 0, gp 0x0045D730): outside scenario modes 2 / 3 and 0x003C1850, not at turn 10, not seen,
 * in month 0x62E from the second year, with officer 3's force owning province 0xE, allied
 * (0x003C0C60) with officer 2's and not with officer 0xD's / 0x1B's, officers 10, 0xC and 0xC2 at
 * hand (0x0032EB40), and a 20% draw: message 0x116 and the map on provinces 0xE / 0xD (step 1);
 * the still (step 2); after the cross button, every officer of officer 2's side (but officer 2)
 * goes to a random neighbouring province and officers 10, 0xC, 0xC2 leave (0x002F7610); officer
 * 2's force joins officer 3's (0x0030A030), message 0x117 (step 10); then back to 0. Returns 5
 * while running, 0 otherwise. */
int func_00334000(void)
{
    int f3 = 0x19, f2 = f3, f13 = f3, f27 = f3;
    char *msg = g_007B4E60;

    if (g_0045D730 < 10) {
        if (func_0032EE10(3) == 0)
            return 0;
        f3 = func_002F4080(3);
        if (func_0032EE10(2) == 0)
            return 0;
        f2 = func_002F4080(2);
        if (func_0032EE10(0xD) == 0)
            return 0;
        f13 = func_002F4080(0xD);
        if (func_0032EE10(0x1B) == 0)
            return 0;
        f27 = func_002F4080(0x1B);
        if (!ev_force_ok(f3))
            return 0;
        if (!ev_force_ok(f2))
            return 0;
        if (!ev_force_ok(f13))
            return 0;
        if (!ev_force_ok(f27))
            return 0;
    }
    switch (g_0045D730) {
    case 0:
            if (func_00327820() == 3)
                return 0;
            if (func_00327820() == 2)
                return 0;
            if (func_003C1850() != 0)
                return 0;
            if (func_00327C00() == 10)
                return 0;
            if (func_00329540(0x182) != 0)
                return 0;
            if (func_00327C80() != 0x62E)
                return 0;
            if (func_00327C70() < 2)
                return 0;
            if (func_0030AFF0(0xE) != f3)
                return 0;
            if (func_003C0C60(f3, f2) == 0)
                return 0;
            if (func_003C0C60(f3, f13) != 0)
                return 0;
            if (func_003C0C60(f3, f27) != 0)
                return 0;
            if (func_0032EB40(2, 10, 0) == 0)
                return 0;
            if (func_0032EB40(2, 0xC, 0) == 0)
                return 0;
            if (func_0032EB40(2, 0xC2, 0) == 0)
                return 0;
            if ((RANDOM() & 0xFFFF) % 100 >= 0x14)
                return 0;
            func_001204B0(msg, (const char *)func_00390760(0x116));
            func_00374EE0(PS2_ADDR(msg));
            func_003A90E0(0, 0xE, 0xD);
            g_0045D730 = 1;
        break;
    case 1:
            func_003752D0();
            if (func_00375B90() == 1) {
                func_003303B0(0x182);
                func_003A93B0(0xE, 0xD, 1);
                g_0045D730 = 2;
            }
        break;
    case 2:
            if (func_003A9460() != 0 && ((u16)(((g_00500764[0] & 1) ? (g_00500765[0] & 1) == 1 : 0) ? g_0050074C[0] : 0) & 0x40) == 0)
                break;
            func_0023AA40();
            func_003A9440();
            g_0045D730 = 3;
        break;
    case 3:
        {
                int list[28], p, o, n;

                func_002F7610(10);
                func_002F7610(0xC);
                func_002F7610(0xC2);
                for (o = 0; o < 0x19F; o++) {
                    if (o == 2 || func_0032EB40(2, o, 0) == 0)
                        continue;
                    for (p = n = 0; p < func_0030AB90(); p++) {
                        if (p != func_002F5CC0(o) && func_0030C280(p, func_002F5CC0(o)) != 0)
                            list[n++] = p;
                    }
                    func_002F3B30(o, 2);
                    func_002F3CF0(o, 0);
                    func_002F3F70(o, 0x19);
                    if (n > 0)
                        func_002F5BE0(o, list[n != 0 ? (RANDOM() & 0xFFFF) % (u32)n : 0]);
                }
                func_002F7610(2);
                func_0030A030(f2, f3);
                func_001204B0(msg, (const char *)func_00390760(0x117));
                func_00374EE0(PS2_ADDR(msg));
                g_0045D730 = 10;
        }
        break;
    case 10:
            func_003752D0();
            if (func_00375B90() == 1) {
                func_003A9170();
                g_0045D730 = 0;
                return 0;
            }
        break;
    }
    return 5;
}

/* 0x00334670, 0x24 bytes, matching. Marks event `k` seen. */
void func_00334670(int k)
{
    func_003294E0(k);
    func_003A4E20();
}

/* 0x003346A0, 0x44 bytes, matching. */
int func_003346A0(void)
{
    if (func_003C1850() != 0)
        return 0;
    return func_002FB3B0(func_00327D50()) > 2;
}

/* 0x003346F0, 0x2C bytes, matching. */
int func_003346F0(void)
{
    return func_002FB3B0(func_00327D50()) > 1;
}

/* 0x00334A50, 0x40 bytes, matching. */
int func_00334A50(void)
{
    if (func_003346A0() != 0 || func_003346F0() != 0)
        return 1;
    return 0;
}

typedef struct { int v[6]; } Ints6;
typedef struct { int v[0x19]; } Ints25;
extern int g_004150E0[6], g_00415100[6], g_00415140[6], g_00415180[6];
extern int g_00415120[8], g_00415160[8];
extern int g_004151A0[0x19];

/* 0x00334720, 0x324 bytes, matching. The music of the Empire map: by season (0x00327D60) and mode, or 0x1E /
 * 0x1F when the player's force is strong. */
int func_00334720(void)
{
    Ints6 m0 = *(Ints6 *)g_004150E0;
    Ints6 m1 = *(Ints6 *)g_00415100;
    Ints8 m2 = *(Ints8 *)g_00415120;
    Ints6 m3 = *(Ints6 *)g_00415140;
    Ints8 m4 = *(Ints8 *)g_00415160;
    Ints6 m5 = *(Ints6 *)g_00415180;
    Ints25 md = *(Ints25 *)g_004151A0;

    if (func_003346A0() != 0)
        return 0x1E;
    if (func_003346F0() != 0)
        return 0x1F;
    switch (func_00327C00()) {
    case 0:
        return m0.v[func_00327D60()];
    case 1:
        return m1.v[func_00327D60()];
    case 2:
        return m2.v[func_00327D60()];
    case 3:
        return m3.v[func_00327D60()];
    case 4:
        return m4.v[func_00327D60()];
    case 5:
        return m5.v[func_00327D60()];
    default:
        return md.v[func_00327D60()];
    }
}

extern char g_00448008[];                /* "" */

char *func_00120928(char *to, const char *from);

/* 0x00334A90, 0x570 bytes. The text of news item `k` (< 100) about `a` and `b` into `out`. */
void func_00334A90(char *out, u32 k, int a, int b)
{
    char *s1 = 0, *s2 = 0;
    char t1[0x20], t2[0x20];
    int id = -1, h[2];

    if (k >= 100)
        return;
    if (k == 99) {
        id = 0x7E;
    } else if (k == 0x3A) {
        id = 0x7D;
        s1 = func_002F8DB0(a);
    } else if (k == 0x39) {
        id = 0x7C;
        func_00120928(t1, func_002F8DB0(func_002F4080(a)));
        func_00120928(t2, func_002F2890(a));
        s1 = t2;
        s2 = t1;
    } else if (k == 0x37) {
        id = 0x7B;
        s1 = func_002F8DB0(a);
    } else if (k == 0x36) {
        id = 0x7A;
        s1 = func_0030ABF0(a);
    } else if (k == 0x35) {
        id = 0x79;
        s1 = func_0030ABF0(a);
    } else if (k == 0x34) {
        id = 0x78;
        s1 = func_002F2890(a);
        s2 = func_0030ABF0(func_002F5CC0(a));
    } else if (k == 0x2F) {
        id = 0x77;
        s1 = func_002F8DB0(a);
    } else if (k == 0x2E) {
        id = func_002F9C90(func_00327D50(), a) == 3 ? 0x76 : 0x75;
        s1 = func_002F8DB0(a);
    } else if (k == 0x2D) {
        id = 0x74;
        s1 = func_002F8DB0(a);
    } else if (k == 0x2C) {
        id = 0x73;
        s1 = func_002F8DB0(a);
    } else if (k == 0x2B) {
        id = 0x72;
        s1 = func_002F8DB0(a);
    } else if (k >= 0x24 && k <= 0x27) {
        id = 0x6E + (k - 0x24);
        func_00120928(t1, func_002F2890(a));
        func_00120928(t2, func_002F2890(b));
        s1 = t1;
        s2 = t2;
    } else if (k == 0x23) {
        id = 0x6D;
        s1 = func_002F2890(a);
    } else if (k == 0x22) {
        id = 0x6C;
        s1 = func_002F2890(a);
        s2 = func_0030ABF0(func_002F5CC0(a));
    } else if (k == 0x20 || k == 0x1F) {
        id = 0x6B;
        s1 = func_002F2890(a);
        s2 = func_0030ABF0(func_002F5CC0(a));
    } else if (k == 0x16) {
        id = 0x6A;
        s1 = func_002F2890(a);
    } else if (k == 0x15) {
        id = 0x69;
        s1 = func_002F2890(a);
    } else if (k == 0x14) {
        id = 0x68;
        s1 = func_002F2890(a);
    } else if (k == 0x12) {
        id = 0x67;
        func_002CAD90((unsigned char *)(h));
        s1 = (char *)func_0019FBC0(h[a]) + 0x13;
    } else if (k == 0xF) {
        id = 0x66;
        s1 = func_0030ABF0(a);
    } else if (k == 0xE) {
        id = 0x65;
        s1 = func_0030ABF0(a);
    } else if (k == 4) {
        id = 100;
        s1 = func_0030ABF0(a);
    } else if (k == 3) {
        s1 = func_0030ABF0(a);
        id = 99;
    }
    if (id == -1) {
        func_00120928(out, func_00372580(k));
    } else {
        if (s2 == 0)
            s2 = g_00448008;
        if (s1 == 0)
            s1 = g_00448008;
        func_001204B0(out, func_00372580(id), s1, s2);
    }
}

/* The officer (or event) id at index i of a -1 terminated list: -1 past its end. */
static int list_at(const short *l, int i)
{
    int k;

    for (k = 0; k < i; k++)
        if (l[k] == -1)
            return -1;
    return l[i];
}

/* 0x00330650, 0x9C0 bytes. The next id of list k (from the cursor g_0045D73C, kept by
 * 0x0032FF20 / 0x0032FF10) that 0x003D2F80 accepts; the cursor then moved past it (list 6:
 * back to 0). None left: -1, cursor and 0x0032FEF0 cleared. Lists 12 and 13 are empty. */
int func_00330650(int k)
{
    static const short l0[] = {0xC, 0xD, 0xE, -1};
    static const short l1[] = {0x14, 0x15, 0x16, -1};
    static const short l2[] = {0x36, 0x17, -1};
    static const short l3[] = {0x35, 0x34, 0x77, 0x78, -1};
    static const short l4[] = {0x10, 0x11, 0x12, -1};
    static const short l5[] = {0x10B, 0x122, 0x16B, 0x1B6, 0x1BC, 0xF2, 0xF3, 0x8A, 0x8B, 0x90, 0x93, 0x94, 0x96, 0x97, 0x9B, 0x9C, 0x9D, 0x9F, 0xA2, 0xA3, 0xA4, 0xA5, 0xAA, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xBC, 0xBF, 0xEF, 0xC0, 0xF0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD1, 0xD4, 0xD8, 0xEB, 0xEC, 0xED, 0xF1, 0xF4, 0xF5, 0xF6, 0x101, 0x104, 0x105, 0x106, 0x108, 0x109, 0x10A, 0x10D, 0x110, 0x111, 0x112, 0x115, 0x116, 0x117, 0x119, 0x11B, 0x11C, 0x11D, 0x11E, 0x11F, 0x121, 0x123, 0x12E, 0x12F, 0x132, 0x137, 0x138, 0x13C, 0x13B, 0x142, 0x143, 0x145, 0x146, 0x148, 0x149, 0x14A, 0x14E, 0x14F, 0x154, 0x155, 0x157, 0x158, 0x159, 0x15B, 0x15C, 0x15D, 0x168, 0x169, 0x16A, 0x16C, -1};
    static const short l6[] = {0x87, 0x92, 0xAB, 0xB3, 0xB4, 0xB5, 0xD0, 0xD2, 0xEA, 0xEE, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0x10F, 0x114, 0x11A, 0x12C, 0x141, 0x28, -1};
    static const short l7[] = {0x1A0, 0x178, 0x186, 0x196, 0x1AD, 0x89, 0x8C, 0x8D, 0x8F, 0x91, 0x95, 0x9E, 0xA0, 0xA1, 0xA6, 0xA7, 0xA8, 0xA9, 0xAC, 0xAD, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBD, 0xBE, 0xC5, 0xCB, 0xCE, 0xD5, 0xD6, 0xD7, 0xDA, 0xDB, 0xDE, 0xE0, 0xE1, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xF8, 0xF9, 0x100, 0x107, 0x10C, 0x10E, 0x113, 0x120, 0x125, 0x127, 0x128, 0x129, 0x12A, 0x12B, 0x130, 0x131, 0x13A, 0x13D, 0x13E, 0x13F, 0x147, 0x14B, 0x14C, 0x14D, 0x156, 0x15A, 0x15E, 0x15F, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x167, 0x88, 0x98, 0xCC, 0xCD, 0xD3, 0xD9, 0xDC, 0xDD, 0xDF, 0xE2, 0xE3, 0xE9, 0xF7, 0xFF, 0x118, 0x124, 0x126, 0x134, 0x136, 0x139, 0x144, 0x150, 0x151, 0x152, 0x153, 0x166, 0x22, 0x23, 0x24, 0x25, -1};
    static const short l8[] = {0x3B, 0x3C, -1};
    static const short l9[] = {0x3A, -1};
    static const short lA[] = {0x19C, 0x8E, 0x99, 0x9A, 0x102, 0x103, 0x12D, 0x133, -1};
    static const short lB[] = {0x135, 0xCF, 0x140, -1};
    static const short lE[] = {0x18, 0x14, -1};
    static const short *const tab[15] = {
        l0, l1, l2, l3, l4, l5, l6, l7, l8, l9, lA, lB, 0, 0, lE
    };
    const short *l = (u32)k < 15 ? tab[k] : 0;

    g_0045D73C = func_0032FF20();
    if (l != 0) {
        while (g_0045D73C < 0x80 && list_at(l, g_0045D73C) != -1) {
            int v = -1;

            if (func_003D2F80(list_at(l, g_0045D73C)) != 0)
                v = list_at(l, g_0045D73C);
            g_0045D73C++;
            func_0032FF10(g_0045D73C);
            if (v != -1) {
                if (k == 6)
                    func_0032FF10(0);
                return v;
            }
        }
    }
    func_0032FF10(0);
    func_0032FEF0(0);
    return -1;
}
