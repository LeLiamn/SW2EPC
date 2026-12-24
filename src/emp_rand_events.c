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
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002FAA50   /* the original callers here pass an int level */
void func_002FAA50(int, unsigned int, int);
#endif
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

typedef struct { int v[8]; } Ints8;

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

/* 0x00331E70, 0x794 bytes, matching. The travelling merchant (event 0x41: answers 0x42/0x43). */
int func_00331E70(void)
{
    int o = func_00327D50();
    int r1 = RANDOM() % 10;
    int r2 = RANDOM() % 100;
    int st;
    int stats[7] = { 0x1F, 0x20, 0x22, 0x23, 0x24, 0x26, 0x28 };
    int horses[7] = { 0, 1, 4, 5, 8, 9, 0x10 };
    u32 n;                                  /* (r1 is reused as the stat level) */
    int i;
    int k;
    int free;
    int s;
    char *name;
    char *msg = g_007B4E60;

    st = 0x28;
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
        if (r1 >= func_00327E90())
            return 0;
        if (func_002FABC0(o) == 1000)
            return 0;
        if (func_002FAAD0(o) == 1000)
            return 0;
        if (func_001A06D0() != 0 || func_002FA9E0(o, 0x1E) < 3 || func_002FA9E0(o, 0x1F) < 3
            || func_002FA9E0(o, 0x20) < 3 || func_002FA9E0(o, 0x22) < 3
            || func_002FA9E0(o, 0x23) < 3 || func_002FA9E0(o, 0x24) < 3
            || func_002FA9E0(o, 0x26) < 3) {
            func_0030E140(0x41, -1, -1, -1);
            g_0045D730 = 1;
            func_003292D0(0x41, 6);
            g_0045D738 = 1;
        } else {
            return 0;
        }
        break;
    case 1:
        if (func_0030E1F0() == 2) {
            if (*(int *)(((u8 *)func_0030E0F0()) + 0x10) != 0) {
                func_0030E100();
                func_0030E140(0x42, -1, -1, -1);
                g_0045D730 = 2;
            } else {
                func_0030E100();
                func_0030E140(0x43, -1, -1, -1);
                g_0045D730 = 3;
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
            r1 = 1000 - func_002FABC0(o) > 1000 - func_002FAAD0(o) ? 1000 - func_002FAAD0(o) : 1000 - func_002FABC0(o);
            r1 = r1 < 5 ? r1 : 5;
            func_002FAB40(o, r1 + func_002FAAD0(o));
            func_001204B0(msg, (const char *)func_00390760(0x88), func_0030CB80(r1));
            func_00374EE0(PS2_ADDR(msg));
            break;
        } else {
        g_0045D730 = 6;
        func_002FAB40(o, func_002FAAD0(o) + 1);
        func_001204B0(msg, (const char *)func_00390760(0x89), func_0030CB80(1));
        func_00374EE0(PS2_ADDR(msg));
        }
        break;
    case 5:
        func_003752D0();
        if (func_00375B90() == 1) {
            if (func_001A06D0() != 0) {
                do {
                    free = 1;
                    s = horses[RANDOM() % 6];
                    name = g_0042DF00[s];
                    for (k = 0; k < 4; k++) {
                        if (func_001207E0((char *)func_0019FBC0(k) + 0x13, name) == 0) {
                            free = 0;
                            break;
                        }
                    }
                    if (free)
                        break;
                } while (!free);
                func_001A0020(s);
                func_001204B0(msg, (const char *)func_00390760(9), name);
                func_00374EE0(PS2_ADDR(msg));
                g_0045D730 = 6;
            } else {
                for (r1 = 0; r1 < 3; r1++) {
                    for (i = 0; stats[i] != 0x28; i++) {
                        if (r1 == func_002FA9E0(o, stats[i])) {
                            st = stats[i];
                            break;
                        }
                    }
                    if (st != 0x28)
                        break;
                }
                if (st != 0x28) {
                    n = r1 + 1;
                    func_002FAA50(o, st, n);
                    func_001204B0(msg, (const char *)func_00390760(8), g_0042D3E0[st], func_0030CB80(n));
                    func_00374EE0(PS2_ADDR(msg));
                    g_0045D730 = 6;
                } else {
                    g_0045D730 = 0;
                    return 0;
                }
            }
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

#pragma push
#pragma opt_dead_assignments off
/* 0x00332610, 0x8AC bytes, matching. The rich merchant (event 0x3E: answers 0x3F/0x40). */
int func_00332610(void)
{
    int o = func_00327D50();
    int r1 = RANDOM() % 10;
    int r2 = RANDOM() % 100;
    int st;
    int stats[10] = { 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x28 };
    int horses[7] = { 2, 3, 6, 7, 10, 11, 0x10 };
    u32 n;                                  /* (r1 is reused as the stat level) */
    int i;
    int k;
    int free;
    int s;
    char *name;
    char *msg = g_007B4E60;

    st = 0x28;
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
        if (r1 >= func_00327E90())
            return 0;
        if (RANDOM() % 100 >= (u32)func_002FABC0(o))
            return 0;
        if (func_002FABC0(o) == 1000)
            return 0;
        if (func_002FAAD0(o) == 1000)
            return 0;
        if (func_001A06D0() != 0 || func_002FA9E0(o, 0x14) < 3 || func_002FA9E0(o, 0x15) < 3
            || func_002FA9E0(o, 0x16) < 3 || func_002FA9E0(o, 0x17) < 3
            || func_002FA9E0(o, 0x18) < 3 || func_002FA9E0(o, 0x19) < 3
            || func_002FA9E0(o, 0x1A) < 3 || func_002FA9E0(o, 0x1B) < 3
            || func_002FA9E0(o, 0x1C) < 3) {
            func_0030E140(0x3E, -1, -1, -1);
            g_0045D730 = 1;
            func_003292D0(0x3E, 6);
            break;
        }
        return 0;
    case 1:
        if (func_0030E1F0() == 2) {
            if (*(int *)(((u8 *)func_0030E0F0()) + 0x10) != 0) {
                func_0030E100();
                func_0030E140(0x3F, -1, -1, -1);
                g_0045D730 = 2;
            } else {
                func_0030E100();
                func_0030E140(0x40, -1, -1, -1);
                g_0045D730 = 3;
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
            r2 = 1000 - func_002FABC0(o) > 1000 - func_002FAAD0(o) ? 1000 - func_002FAAD0(o) : 1000 - func_002FABC0(o);
            r2 = r2 < 5 ? r2 : 5;
            func_002FAB40(o, r2 + func_002FAAD0(o));
            func_001204B0(msg, (const char *)func_00390760(0x8B), func_0030CB80(r2));
            func_00374EE0(PS2_ADDR(msg));
        } else {
            g_0045D730 = 6;
            r2 = 1000 - func_002FABC0(o) > 1000 - func_002FAAD0(o) ? 1000 - func_002FAAD0(o) : 1000 - func_002FABC0(o);
            r2 = r2 < 2 ? r2 : 2;
            func_002FAB40(o, r2 + func_002FAAD0(o));
            func_001204B0(msg, (const char *)func_00390760(0x8C), func_0030CB80(r2));
            func_00374EE0(PS2_ADDR(msg));
        }
        break;
    case 5:
        func_003752D0();
        if (func_00375B90() == 1) {
            if (func_001A06D0() != 0) {
                do {
                    free = 1;
                    s = horses[RANDOM() % 6];
                    name = g_0042DF00[s];
                    for (k = 0; k < 4; k++) {
                        if (func_001207E0((char *)func_0019FBC0(k) + 0x13, name) == 0) {
                            free = 0;
                            break;
                        }
                    }
                    if (free)
                        break;
                } while (!free);
                func_001A0020(s);
                func_001204B0(msg, (const char *)func_00390760(9), name);
                func_00374EE0(PS2_ADDR(msg));
                g_0045D730 = 6;
            } else {
                for (r2 = 0; r2 < 3; r2++) {
                    for (i = 0; stats[i] != 0x28; i++) {
                        if (r2 == func_002FA9E0(o, stats[i])) {
                            st = stats[i];
                            break;
                        }
                    }
                    if (st != 0x28)
                        break;
                }
                if (st != 0x28) {
                    n = r2 + 1;
                    func_002FAA50(o, st, n);
                    func_001204B0(msg, (const char *)func_00390760(8), g_0042D3E0[st], func_0030CB80(n));
                    func_00374EE0(PS2_ADDR(msg));
                    g_0045D730 = 6;
                } else {
                    g_0045D730 = 0;
                    return 0;
                }
            }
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
#pragma pop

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

/* 0x00334A90, 0x570 bytes, matching. The text of news item `k` (< 100) about `a` and `b` into `out`. */
void func_00334A90(char *out, int k, int a, int b)
{
    u8 h[8];
    char t1[0x20], t2[0x20];
    int id = -1;
    char *s2;
    char *s1;
    int ok;

    ok = k >= 0;
    if (ok)
        ok = k < 100;
    if (!ok)
        return;
    s2 = 0;
    s1 = 0;
    switch (k) {
    case 0x3:
        id = 0x63;
        s1 = func_0030ABF0(a);
        break;
    case 0x4:
        id = 0x64;
        s1 = func_0030ABF0(a);
        break;
    case 0xE:
        id = 0x65;
        s1 = func_0030ABF0(a);
        break;
    case 0xF:
        id = 0x66;
        s1 = func_0030ABF0(a);
        break;
    case 0x12:
        id = 0x67;
        func_002CAD90(h);
        s1 = (char *)func_0019FBC0(h[a]) + 0x13;
        break;
    case 0x14:
        id = 0x68;
        s1 = func_002F2890(a);
        break;
    case 0x15:
        id = 0x69;
        s1 = func_002F2890(a);
        break;
    case 0x16:
        id = 0x6A;
        s1 = func_002F2890(a);
        break;
    case 0x1F:
    case 0x20:
        id = 0x6B;
        s1 = func_002F2890(a);
        s2 = func_0030ABF0(func_002F5CC0(a));
        break;
    case 0x22:
        id = 0x6C;
        s1 = func_002F2890(a);
        s2 = func_0030ABF0(func_002F5CC0(a));
        break;
    case 0x23:
        id = 0x6D;
        s1 = func_002F2890(a);
        break;
    case 0x24:
        id = 0x6E;
        func_00120928(t1, func_002F2890(a));
        func_00120928(t2, func_002F2890(b));
        s1 = t1;
        s2 = t2;
        break;
    case 0x25:
        id = 0x6F;
        func_00120928(t1, func_002F2890(a));
        func_00120928(t2, func_002F2890(b));
        s1 = t1;
        s2 = t2;
        break;
    case 0x26:
        id = 0x70;
        func_00120928(t1, func_002F2890(a));
        func_00120928(t2, func_002F2890(b));
        s1 = t1;
        s2 = t2;
        break;
    case 0x27:
        id = 0x71;
        func_00120928(t1, func_002F2890(a));
        func_00120928(t2, func_002F2890(b));
        s1 = t1;
        s2 = t2;
        break;
    case 0x2B:
        id = 0x72;
        s1 = func_002F8DB0(a);
        break;
    case 0x2C:
        id = 0x73;
        s1 = func_002F8DB0(a);
        break;
    case 0x2D:
        id = 0x74;
        s1 = func_002F8DB0(a);
        break;
    case 0x2E:
        id = func_002F9C90(func_00327D50(), a) == 3 ? 0x76 : 0x75;
        s1 = func_002F8DB0(a);
        break;
    case 0x2F:
        id = 0x77;
        s1 = func_002F8DB0(a);
        break;
    case 0x34:
        id = 0x78;
        s1 = func_002F2890(a);
        s2 = func_0030ABF0(func_002F5CC0(a));
        break;
    case 0x35:
        id = 0x79;
        s1 = func_0030ABF0(a);
        break;
    case 0x36:
        id = 0x7A;
        s1 = func_0030ABF0(a);
        break;
    case 0x37:
        id = 0x7B;
        s1 = func_002F8DB0(a);
        break;
    case 0x39:
        id = 0x7C;
        func_00120928(t1, func_002F8DB0(func_002F4080(a)));
        func_00120928(t2, func_002F2890(a));
        s1 = t2;
        s2 = t1;
        break;
    case 0x3A:
        id = 0x7D;
        s1 = func_002F8DB0(a);
        break;
    case 0x63:
        id = 0x7E;
        break;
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

/* 0x00330650, 0x9C0 bytes, matching. The next id of list k (from the cursor g_0045D73C, kept by
 * 0x0032FF20 / 0x0032FF10) that 0x003D2F80 accepts; the cursor then moved past it (list 6:
 * back to 0). None left: -1, cursor and 0x0032FEF0 cleared. Lists 12 and 13 are empty. */
#pragma push
#pragma opt_unroll_loops on
int func_00330650(int k)
{
    int l[0x80];
    int i, v;

    g_0045D73C = func_0032FF20();
    for (i = 0; i < 0x80; i++)
        l[i] = -1;
    switch (k) {
    case 0:
        l[0] = 0xC;
        l[1] = 0xD;
        l[2] = 0xE;
        break;
    case 5:
        l[0] = 0x10B;
        l[1] = 0x122;
        l[2] = 0x16B;
        l[3] = 0x1B6;
        l[4] = 0x1BC;
        l[5] = 0xF2;
        l[6] = 0xF3;
        l[7] = 0x8A;
        l[8] = 0x8B;
        l[9] = 0x90;
        l[10] = 0x93;
        l[11] = 0x94;
        l[12] = 0x96;
        l[13] = 0x97;
        l[14] = 0x9B;
        l[15] = 0x9C;
        l[16] = 0x9D;
        l[17] = 0x9F;
        l[18] = 0xA2;
        l[19] = 0xA3;
        l[20] = 0xA4;
        l[21] = 0xA5;
        l[22] = 0xAA;
        l[23] = 0xAE;
        l[24] = 0xAF;
        l[25] = 0xB0;
        l[26] = 0xB1;
        l[27] = 0xB2;
        l[28] = 0xBC;
        l[29] = 0xBF;
        l[30] = 0xEF;
        l[31] = 0xC0;
        l[32] = 0xF0;
        l[33] = 0xC1;
        l[34] = 0xC2;
        l[35] = 0xC3;
        l[36] = 0xC4;
        l[37] = 0xC6;
        l[38] = 0xC7;
        l[39] = 0xC8;
        l[40] = 0xC9;
        l[41] = 0xCA;
        l[42] = 0xD1;
        l[43] = 0xD4;
        l[44] = 0xD8;
        l[45] = 0xEB;
        l[46] = 0xEC;
        l[47] = 0xED;
        l[48] = 0xF1;
        l[49] = 0xF4;
        l[50] = 0xF5;
        l[51] = 0xF6;
        l[52] = 0x101;
        l[53] = 0x104;
        l[54] = 0x105;
        l[55] = 0x106;
        l[56] = 0x108;
        l[57] = 0x109;
        l[58] = 0x10A;
        l[59] = 0x10D;
        l[60] = 0x110;
        l[61] = 0x111;
        l[62] = 0x112;
        l[63] = 0x115;
        l[64] = 0x116;
        l[65] = 0x117;
        l[66] = 0x119;
        l[67] = 0x11B;
        l[68] = 0x11C;
        l[69] = 0x11D;
        l[70] = 0x11E;
        l[71] = 0x11F;
        l[72] = 0x121;
        l[73] = 0x123;
        l[74] = 0x12E;
        l[75] = 0x12F;
        l[76] = 0x132;
        l[77] = 0x137;
        l[78] = 0x138;
        l[79] = 0x13C;
        l[80] = 0x13B;
        l[81] = 0x142;
        l[82] = 0x143;
        l[83] = 0x145;
        l[84] = 0x146;
        l[85] = 0x148;
        l[86] = 0x149;
        l[87] = 0x14A;
        l[88] = 0x14E;
        l[89] = 0x14F;
        l[90] = 0x154;
        l[91] = 0x155;
        l[92] = 0x157;
        l[93] = 0x158;
        l[94] = 0x159;
        l[95] = 0x15B;
        l[96] = 0x15C;
        l[97] = 0x15D;
        l[98] = 0x168;
        l[99] = 0x169;
        l[100] = 0x16A;
        l[101] = 0x16C;
        break;
    case 1:
        l[0] = 0x14;
        l[1] = 0x15;
        l[2] = 0x16;
        break;
    case 4:
        l[0] = 0x10;
        l[1] = 0x11;
        l[2] = 0x12;
        break;
    case 2:
        l[0] = 0x36;
        l[1] = 0x17;
        break;
    case 3:
        l[0] = 0x35;
        l[1] = 0x34;
        l[2] = 0x77;
        l[3] = 0x78;
        break;
    case 6:
        l[0] = 0x87;
        l[1] = 0x92;
        l[2] = 0xAB;
        l[3] = 0xB3;
        l[4] = 0xB4;
        l[5] = 0xB5;
        l[6] = 0xD0;
        l[7] = 0xD2;
        l[8] = 0xEA;
        l[9] = 0xEE;
        l[10] = 0xFA;
        l[11] = 0xFB;
        l[12] = 0xFC;
        l[13] = 0xFD;
        l[14] = 0xFE;
        l[15] = 0x10F;
        l[16] = 0x114;
        l[17] = 0x11A;
        l[18] = 0x12C;
        l[19] = 0x141;
        l[20] = 0x28;
        break;
    case 7:
        l[0] = 0x1A0;
        l[1] = 0x178;
        l[2] = 0x186;
        l[3] = 0x196;
        l[4] = 0x1AD;
        l[5] = 0x89;
        l[6] = 0x8C;
        l[7] = 0x8D;
        l[8] = 0x8F;
        l[9] = 0x91;
        l[10] = 0x95;
        l[11] = 0x9E;
        l[12] = 0xA0;
        l[13] = 0xA1;
        l[14] = 0xA6;
        l[15] = 0xA7;
        l[16] = 0xA8;
        l[17] = 0xA9;
        l[18] = 0xAC;
        l[19] = 0xAD;
        l[20] = 0xB6;
        l[21] = 0xB7;
        l[22] = 0xB8;
        l[23] = 0xB9;
        l[24] = 0xBA;
        l[25] = 0xBB;
        l[26] = 0xBD;
        l[27] = 0xBE;
        l[28] = 0xC5;
        l[29] = 0xCB;
        l[30] = 0xCE;
        l[31] = 0xD5;
        l[32] = 0xD6;
        l[33] = 0xD7;
        l[34] = 0xDA;
        l[35] = 0xDB;
        l[36] = 0xDE;
        l[37] = 0xE0;
        l[38] = 0xE1;
        l[39] = 0xE4;
        l[40] = 0xE5;
        l[41] = 0xE6;
        l[42] = 0xE7;
        l[43] = 0xE8;
        l[44] = 0xF8;
        l[45] = 0xF9;
        l[46] = 0x100;
        l[47] = 0x107;
        l[48] = 0x10C;
        l[49] = 0x10E;
        l[50] = 0x113;
        l[51] = 0x120;
        l[52] = 0x125;
        l[53] = 0x127;
        l[54] = 0x128;
        l[55] = 0x129;
        l[56] = 0x12A;
        l[57] = 0x12B;
        l[58] = 0x130;
        l[59] = 0x131;
        l[60] = 0x13A;
        l[61] = 0x13D;
        l[62] = 0x13E;
        l[63] = 0x13F;
        l[64] = 0x147;
        l[65] = 0x14B;
        l[66] = 0x14C;
        l[67] = 0x14D;
        l[68] = 0x156;
        l[69] = 0x15A;
        l[70] = 0x15E;
        l[71] = 0x15F;
        l[72] = 0x160;
        l[73] = 0x161;
        l[74] = 0x162;
        l[75] = 0x163;
        l[76] = 0x164;
        l[77] = 0x165;
        l[78] = 0x167;
        l[79] = 0x88;
        l[80] = 0x98;
        l[81] = 0xCC;
        l[82] = 0xCD;
        l[83] = 0xD3;
        l[84] = 0xD9;
        l[85] = 0xDC;
        l[86] = 0xDD;
        l[87] = 0xDF;
        l[88] = 0xE2;
        l[89] = 0xE3;
        l[90] = 0xE9;
        l[91] = 0xF7;
        l[92] = 0xFF;
        l[93] = 0x118;
        l[94] = 0x124;
        l[95] = 0x126;
        l[96] = 0x134;
        l[97] = 0x136;
        l[98] = 0x139;
        l[99] = 0x144;
        l[100] = 0x150;
        l[101] = 0x151;
        l[102] = 0x152;
        l[103] = 0x153;
        l[104] = 0x166;
        l[105] = 0x22;
        l[106] = 0x23;
        l[107] = 0x24;
        l[108] = 0x25;
        break;
    case 8:
        l[0] = 0x3B;
        l[1] = 0x3C;
        break;
    case 9:
        l[0] = 0x3A;
        break;
    case 10:
        l[0] = 0x19C;
        l[1] = 0x8E;
        l[2] = 0x99;
        l[3] = 0x9A;
        l[4] = 0x102;
        l[5] = 0x103;
        l[6] = 0x12D;
        l[7] = 0x133;
        break;
    case 11:
        l[0] = 0x135;
        l[1] = 0xCF;
        l[2] = 0x140;
        break;
    case 14:
        l[0] = 0x18;
        l[1] = 0x14;
        break;
    }
    if (l[0] != -1) {
        while (l[g_0045D73C] != -1) {
            v = -1;
            if (func_003D2F80(l[g_0045D73C]) != 0)
                v = l[g_0045D73C];
            g_0045D73C = g_0045D73C + 1;
            func_0032FF10(g_0045D73C);
            if (v != -1) {
                if (k == 6)
                    func_0032FF10(0);
                return v;
            }
            if (g_0045D73C >= 0x80)
                break;
        }
    }
    func_0032FF10(0);
    func_0032FEF0(0);
    return -1;
}
#pragma pop
