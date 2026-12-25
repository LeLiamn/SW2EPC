/*
 * action_choice.c - the unit's next action from the controls (0x00241250), projectile volleys
 * aimed at a unit (0x00243F10, 0x00244260), copying the action of another unit (0x00244BE0,
 * 0x00244D20), a per-player seen bit (0x00245ED0) and a wobbling object draw (0x002468A0).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_ACTION_CHOICE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_002DCAF0(float f, u8 *obj);         /* reads f12, a0 */
float vu0_angle(float x, float z);            /* VU0 micro subroutine 0x30 */
float vu0_sin(float a);                       /* VU0 micro subroutine 0x00 */
float sqrtf(float x);

/* Functions of this file used before their definition. */
static u8 *func_00244BE0(u8 *self, int lo1, int hi1, int lo2, int hi2);
void func_00244D20(u8 *u, u8 *hit);

#define U8(p, o)  (*(u8 *)((p) + (o)))
#define S8(p, o)  (*(signed char *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S16(p, o) (*(short *)((p) + (o)))
#define U32(p, o) (*(u32 *)((p) + (o)))
#define S32(p, o) (*(int *)((p) + (o)))
#define F32(p, o) (*(float *)((p) + (o)))

/* Units: 0x630 bytes each from 0x574DE0. */
#define UNIT(i) ((u8 *)PS2_PTR(0x00574DE0 + (i) * 0x630))

/* Player settings records (0x48 bytes from 0x669D60): +0x88 officer id, +0xC8 a kind. */
#define PLAYER_OFFICER(i) (*(u32 *)PS2_PTR(0x00669DE8 + (i) * 0x48))
#define PLAYER_KIND(i)    (*(u16 *)PS2_PTR(0x00669E28 + (i) * 0x48))
#define GAME_MODE         (*(int *)PS2_PTR(0x00669DB8))

#define PI_F     3.1415927f
#define TWO_PI_F 6.2831855f

/* The game's LCG random (scratchpad word 0x7000015C); gives the upper 16 bits. */
static u32 rand16(void)
{
    u32 s = *(u32 *)PS2_PTR(0x7000015C) * 0x41C64E6D + 0x3039;

    *(u32 *)PS2_PTR(0x7000015C) = s;
    return (s >> 16) & 0xFFFF;
}

/* A random "stand" action from the table at 0x43D488 (4 u16). */
static u32 random_idle_action(void)
{
    return *(u16 *)PS2_PTR(0x0043D488 + (rand16() & 3) * 2);
}

/* The unit's model kind (+0x1C of the model at +0x110), 0x6A without a model. */
static int unit_kind(u8 *u)
{
    u32 m = U32(u, 0x110);

    return m != 0 ? U8((u8 *)PS2_PTR(m), 0x1C) : 0x6A;
}

/* Clears bit 7 and sets bit 1 of the flags +0x27C, zeroes +0x224, scales +0x228 by the squared
 * ground distance of the position +0x1D0 from the origin, saves the position at +0x200 and starts
 * a 4.0 blend (?). */
static void start_jump(u8 *u)
{
    float x, z;

    U8(u, 0x27C) = (U8(u, 0x27C) & 0xFD) | 2;
    U8(u, 0x27C) = U8(u, 0x27C) & 0x7F;
    F32(u, 0x224) = 0.0f;
    x = 0.0f - F32(u, 0x1D0);
    z = 0.0f - F32(u, 0x1D8);
    F32(u, 0x228) = F32(u, 0x228) * (x * x + z * z);
    U32(u, 0x200) = U32(u, 0x1D0);
    U32(u, 0x204) = U32(u, 0x1D4);
    U32(u, 0x208) = U32(u, 0x1D8);
    U32(u, 0x20C) = U32(u, 0x1DC);
    func_00155EF0(4.0f, u);
}

/* The direction action for the stick flags of +0x13C (0x4000000 / 0x8000000 / 0x10000000 /
 * 0x20000000), `none` without any. */
static u32 dir_action(u32 f, u32 a, u32 b, u32 c, u32 d, u32 none)
{
    if (f & 0x4000000)
        return a;
    if (f & 0x8000000)
        return b;
    if (f & 0x10000000)
        return c;
    if (f & 0x20000000)
        return d;
    return none;
}

/* 0x00241250, 0x16B0 bytes. Picks the unit's next action from its current action (+0x210),
 * the control bits (+0x13C) and the unit state; `*queue` is set when the new action must start
 * at once (?). `late` skips the attack button tests. Returns the action id; the caller compares
 * it with the current one. */
int func_00241250(u8 *u, int *queue, int late)
{
    u8 *act = (u8 *)PS2_PTR(U32(u, 0x210));
    u32 a = U16(act, 0);
    u32 cur;
    int special;
    int mode;
    int found;
    u8 *p;

    special = func_001BEA30(U8((u8 *)PS2_PTR(U32(u, 0x110)), 0x1C));

    /* Attack strength level from the player's officer (0..7). */
    if (GAME_MODE == 4) {
        mode = 6;
    } else if (F32(u, 0x168) > 0.0001f && U8(u, 0x18B) == 2) {
        mode = 7;
    } else {
        int v;

        if (U8(u, 0x14E) < 2)
            v = func_002F41E0(PLAYER_OFFICER(U8(u, 0x14E))) & 0xFF;
        else if ((U8(u, 0x19C) >> 7) & 1)
            v = func_002F41E0(PLAYER_OFFICER(U8(u, 0x15B))) & 0xFF;
        else
            v = 0x13;
        mode = v / 2;
        if (mode >= 6)
            mode = 6;
    }

    *queue = 0;

    if (!(a >= 6 && a <= 10) && (U32(act, 0x18) & 2) && (U32(u, 0x13C) & 0x80000))
        a = 6;

    if ((U8(u, 0x19E) >> 2) & 1) {
        if ((U32(u, 0x13C) & 8) && !(a >= 0x48 && a <= 0x4C) && (U32(act, 0x18) & 0x2000000))
            a = func_002450D0(u) & 0xFFFF;
    } else if ((!((U8(u, 0x19C) >> 7) & 1) || U8(u, 0x15A) != 1) && (U32(u, 0x13C) & 0x40000)) {
        if (!(a >= 0x48 && a <= 0x4C) && (U32(act, 0x18) & 0x2000000))
            a = 0x47;
    }

    if (*(int *)PS2_PTR(0x70000174) == 0 || U8(u, 0x14E) < 2 || U8(u, 0x1BA) < 5) {
        if (late == 0) {
            u32 q = U32(u, 0x218);
            u32 r = q != 0 ? U32((u8 *)PS2_PTR(q), 0x14) : 0;

            if (q == 0 || r == 0 || (U32((u8 *)PS2_PTR(r), 0x28) & 1) == 0) {
                if (U32(u, 0x13C) & 0x8000)
                    a = func_00240E70(u, a, -1, mode) & 0xFFFF;
                if (U32(u, 0x13C) & 1)
                    a = func_00240E70(u, a, 1, mode) & 0xFFFF;
            }
            if (U32(u, 0x13C) & 0x10000)
                a = func_00240E70(u, a, -2, mode) & 0xFFFF;
            if (U32(u, 0x13C) & 2) {
                a = func_00240E70(u, a, 2, mode) & 0xFFFF;
                if (func_002730E0(u) != 0)
                    a = 0xCD;
            }
            if (U32(u, 0x13C) & 0x100000)
                a = func_00240E70(u, a, -0x20, mode) & 0xFFFF;
            if (U32(u, 0x13C) & 0x20)
                a = func_00240E70(u, a, 0x20, mode) & 0xFFFF;
            if (U8(u, 0x14E) >= 2 && (U32(u, 0x13C) & 0x1000000) && !((U8(u, 0x19E) >> 2) & 1)) {
                if (U32(u, 0x13C) & 0x8000)
                    a = func_00240E70(u, a, -0x41, mode) & 0xFFFF;
                if (U32(u, 0x13C) & 1)
                    a = func_00240E70(u, a, 0x41, mode) & 0xFFFF;
                if (U32(u, 0x13C) & 0x10000)
                    a = func_00240E70(u, a, -0x42, mode) & 0xFFFF;
                if (U32(u, 0x13C) & 2)
                    a = func_00240E70(u, a, 0x42, mode) & 0xFFFF;
                if (U32(u, 0x13C) & 0x100000)
                    a = func_00240E70(u, a, -0x60, mode) & 0xFFFF;
                if (U32(u, 0x13C) & 0x20)
                    a = func_00240E70(u, a, 0x60, mode) & 0xFFFF;
            }
        }

        if (special != 0) {
            if ((U32(u, 0x13C) & 0x20000) && func_00271300(u) == 0 && (U32(act, 0x18) & 8) &&
                !(U32(act, 0x18) & 0x20)) {
                a = 0x6D;
            } else if (func_00240C00(u) != 0) {
                a = func_00240E70(u, a, 4, mode) & 0xFFFF;
                U8(u, 0x182) = 0;
            }
        } else if ((U8(u, 0x19C) >> 1) & 1) {
            if (U32(u, 0x13C) & 0x20000)
                a = func_00240E70(u, a, -4, mode) & 0xFFFF;
        } else if (func_00240C00(u) != 0) {
            U8(u, 0x19C) = (U8(u, 0x19C) & 0xFD) | 2;
            S32(u, 0x244) = 0;
            *queue = 1;
            func_001514C0(u);
            a = func_00271440(u) & 0xFFFF;
        } else if (func_00271300(u) == 0) {
            u32 f = U32((u8 *)PS2_PTR(U32(u, 0x210)), 0x18);

            if ((f & 8) && !(f & 0x20) && (U32(u, 0x13C) & 0x20000))
                a = 0x6D;
        }
    }

    /* A new action: forget the move speed unless the new action keeps it. */
    if (a != U16((u8 *)PS2_PTR(U32(u, 0x210)), 0)) {
        u8 *e = (u8 *)PS2_PTR(U32((u8 *)PS2_PTR(U32(u, 0x110)), 8) + a * 0x20);
        u32 r = U32(e, 0x14);

        if (r == 0 || !(U32((u8 *)PS2_PTR(r), 0x28) & 0x80) || (U32((u8 *)PS2_PTR(r), 0x28) & 1))
            S32(u, 0x228) = 0;
        return a;
    }

    /* Same action: jump (?) when +0x13C bit 0x10 is held and nothing is in flight. */
    found = 0;
    if (U32(u, 0x13C) & 0x10) {
        u8 *c = (u8 *)PS2_PTR(U32(u, 0x210));

        if (F32(u, 0x224) <= 0.0f) {
            if (func_00273010(u) != 0)
                found = 1;
            else if ((U32(c, 0x18) & 0x20) && (U32(c, 0x18) & 0x1000))
                found = 1;
        }
    }
    if (found) {
        F32(u, 0x224) = 20.0f;
        U8(u, 0x27C) = (U8(u, 0x27C) & 0xFD) | 2;
        U32(u, 0x200) = U32(u, 0x1D0);
        U32(u, 0x204) = U32(u, 0x1D4);
        U32(u, 0x208) = U32(u, 0x1D8);
        U32(u, 0x20C) = U32(u, 0x1DC);
        func_00155EF0(8.0f, u);
        a = 0x45;
    }

    if (U32(u, 0x13C) & 0x40) {
        if (func_001BEA70(unit_kind(u)) == 0 &&
            (func_002732F0(u) != 0 ||
             ((U32(act, 0x1C) & 0x400) && !(U32(act, 0x18) & 0x20)))) {
            float x = F32(u, 0x1D0);
            float z = F32(u, 0x1D8);

            if ((x < 0.0f ? -x : x) > 0.0001f && (z < 0.0f ? -z : z) > 0.0001f)
                F32(u, 0x54) = vu0_angle(x, z);
            a = 0x78;
            *queue = 1;
        }
    }

    if (U8(u, 0x14E) < 2) {
        if ((U32(u, 0x13C) & 0x80000) && (U32(u, 0x13C) & 1) && func_00272D50(u) != 0) {
            func_0016C0B0(u);
            *(int *)PS2_PTR(0x70000D60) = 1;
            func_001C7F30(9, (float *)(u + 0x90), 0, 0x208);
        }
        if ((U32(u, 0x13C) & 0x40000) && func_00273420(u) != 0) {
            a = 0x47;
            *queue = 1;
        }
    }

    if (U32(u, 0x13C) & 0x20) {
        found = 0;
        p = func_00240CA0(u);
        if (p != 0) {
            if ((U8(u, 0x19E) >> 2) & 1)
                a = func_002450D0(u) & 0xFFFF;
            else
                a = func_001511C0(u, p, 1) & 0xFFFF;
            found = 1;
        }
        if (!found && func_001BEA50(unit_kind(u)) == 0) {
            if (func_002731E0(u) != 0 && !(U32(act, 0x18) & 0x20)) {
                start_jump(u);
                a = 0xB;
                *queue = 1;
            } else if (U32(act, 0x18) & 8) {
                if (!(U32(act, 0x18) & 0x20)) {
                    start_jump(u);
                    a = 0xB;
                } else if (!((U8(u, 0x19E) >> 2) & 1)) {
                    u32 b = U8(u, 0x14E);

                    if (b < 2 || (b > 0x88 && b < 0x8F)) {
                        u8 *tbl = (u8 *)PS2_PTR(U32((u8 *)PS2_PTR(U32(u, 0x110)), 8) + 0x1000);
                        int guard = U8(u, 0x14E) > 0x88 && U8(u, 0x14E) < 0x8F;
                        u32 who = guard ? PLAYER_OFFICER(U8(u, 0x15B)) : PLAYER_OFFICER(U8(u, 0x14E));
                        int has;

                        if (GAME_MODE == 4) {
                            u32 k = PLAYER_KIND(U8(u, 0x14E));

                            has = k == 0xB || k == 0x18 || k == 0x17;
                        } else {
                            has = func_0036DC80(who, 0x27);
                        }
                        if (U16(tbl, 2) != 0xFFFF && (unit_kind(u) == 6 || has != 0)) {
                            if (unit_kind(u) == 6 && has == 0) {
                                F32(u, 0x224) = 0.0f;
                                a = 0x82;
                            } else {
                                a = 0x80;
                                F32(u, 0x224) = 24.0f;
                            }
                            if ((U8(u, 0x27C) >> 7) & 1) {
                                u8 *pl = (u8 *)PS2_PTR(0x005B49E0 + U8(u, 0x14E) * 0xF0);

                                U8(pl, 0x3C) = (U8(pl, 0x3C) & 0xFD) | 2;
                                U8(u, 0x27C) = U8(u, 0x27C) & 0x7F;
                            }
                            func_00155EF0(4.0f, u);
                            func_001D0FD0(PS2_ADDR(u));
                        }
                    }
                }
            }
        }
    }

    /* Bodyguards switch between the plain move (5) and their three variants. */
    if (U8(u, 0x14E) >= 2 && !((U8(u, 0x19E) >> 2) & 1)) {
        if (a == 5) {
            if (U32(u, 0x13C) & 0x1000000)
                a = rand16() % 3 + 0x8D;
        } else if (a >= 0x8D && a <= 0x8F && !(U32(u, 0x13C) & 0x1000000)) {
            a = 5;
        }
    }

    if (U32(act, 0x18) & 0x4000000) {
        if (U32(u, 0x13C) & 1)
            a = 0x4E;
        else if (U32(u, 0x13C) & 2)
            a = 0x4F;
    }
    if (!(U32(act, 0x18) & 0x80000000))
        S32(u, 0x240) = 0;

    /* Follow-up action of the attack buttons (+8 / +10 of the action entry). */
    if ((U32(act, 0x1C) & 0x10000000) && U32(u, 0x250) == 0) {
        if (U32(u, 0x13C) & 1) {
            if (U16(act, 8) != 0xFFFF) {
                U32(u, 0x250) = U32((u8 *)PS2_PTR(U32(u, 0x110)), 8) + U16(act, 8) * 0x20;
                S32(u, 0x254) = 0;
            }
        } else if ((U32(u, 0x13C) & 2) && U16(act, 10) != 0xFFFF) {
            U32(u, 0x250) = U32((u8 *)PS2_PTR(U32(u, 0x110)), 8) + U16(act, 10) * 0x20;
            S32(u, 0x254) = 0;
        }
    }

    cur = U16((u8 *)PS2_PTR(U32(u, 0x210)), 0);
    if (a != cur)
        return a;

    /* Still the same action: the follow-ups of a few actions. */
    switch (cur) {
    case 0x62:
        if (U32(u, 0x13C) & 1) {
            U8(u, 0x159) = U8(u, 0x159) + 1;
            if (U8(u, 0x14E) < 2) {
                int k = func_003B0310((u8 *)PS2_PTR(0x006A3A30 + S16(u, 0x178) * 0xC0));

                if (k >= 0 && k < 0x19F && func_0036DC80(k, 0x22) != 0) {
                    int v = func_0036DBA0(k, 0x22);

                    if (v > 0 && rand16() % 100 < (u32)(v * 30))
                        U8(u, 0x159) = U8(u, 0x159) + 1;
                }
            }
        }
        break;
    case 0x39:
    case 0x38: {
        u32 next = cur == 0x39 ? 0x71 : 0x6F;

        if (func_0016C070(u) != 0 || ((U8(u, 0x19C) >> 5) & 1))
            a = cur;
        else if (S32(u, 0x220) >= 6)
            a = next;
        else if (U16(u, 0x190) == 0 && (U32(u, 0x13C) & 0x783F))
            a = next;
        if (U16(u, 0x190) != 0)
            U16(u, 0x190) = U16(u, 0x190) - 1;
        break;
    }
    case 0x6D:
        if (func_00271300(u) != 0 || !(U32(u, 0x13C) & 0x20000))
            a = random_idle_action();
        break;
    case 0x4C:
    case 0x4B:
    case 0x4A:
    case 0x49:
    case 0x48:
        if (U32(act, 0x18) & 0x4000000) {
            float d = F32(u, 0x238) - F32(u, 0x54);

            if (d > PI_F)
                d = d - TWO_PI_F;
            else if (d < -PI_F)
                d = d + TWO_PI_F;
            if (d < 0.0f)
                d = -d;
            a = d < 0.008726646f ? 0x48 : 0x49;
        } else {
            a = dir_action(U32(u, 0x13C), 0x49, 0x4A, 0x4B, 0x4C, 0x48);
        }
        if (!(U32(u, 0x13C) & 0x40000))
            a = 0x4D;
        break;
    case 0x24:
        if (S32(u, 0x220) >= 4)
            a = 0x3E;
        else if (S32(u, 0x220) > 0 && (U32(u, 0x13C) & 0x783F))
            a = 0x3E;
        break;
    case 0xB:
        if (!(U32(u, 0x13C) & 0x100000))
            a = 0xC;
        break;
    case 10:
    case 9:
    case 8:
    case 7:
    case 6:
        a = dir_action(U32(u, 0x13C), 7, 8, 9, 10, 6);
        if (!(U32(u, 0x13C) & 0x80000))
            a = random_idle_action();
        break;
    case 4:
    case 3:
    case 2:
    case 1:
    case 0x8F:
    case 0x8E:
    case 0x8D:
    case 5:
        if (!(U32(u, 0x13C) & 0x3C000000))
            a = random_idle_action();
        break;
    case 0x75:
    case 0x74:
    case 0x73:
    case 0:
        a = dir_action(U32(u, 0x13C), 1, 2, 3, 4, a);
        break;
    default:
        break;
    }
    return a;
}

/* 0x00243F10, 0x34C bytes. Fires a projectile of the volley entry `idx` (table at the address in
 * 0x45D2FC, 0x48-byte entries after 0x10 bytes) down onto the unit: it starts 400 above and 400
 * behind the unit's facing (+0x70) with a random +-50 spread and flies to a point 600 ahead with
 * a random +-200 spread; plays the entry's sound (+0x1A) at the start. */
void func_00243F10(u8 *u, int idx)
{
    u8 *e = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC) + 0x10 + idx * 0x48);
    float *face = (float *)(u + 0x70);
    float *pos = (float *)(u + 0x40);
    float start[4], target[4], dir[4], back[4], ahead[4];
    float inv;
    int i;
    int snd;

    for (i = 0; i < 4; i++)
        back[i] = face[i] * -400.0f;
    start[0] = (float)(int)(rand16() % 100) - 50.0f;
    start[2] = (float)(int)(rand16() % 100) - 50.0f;
    start[1] = 0.0f - 400.0f;
    start[3] = 0.0f;
    for (i = 0; i < 4; i++) {
        back[i] = back[i] + pos[i];
        start[i] = start[i] + back[i];
    }

    for (i = 0; i < 4; i++)
        ahead[i] = face[i] * 600.0f;
    target[0] = (float)(int)(rand16() % 400) - 200.0f;
    target[1] = 0.0f;
    target[2] = (float)(int)(rand16() % 400) - 200.0f;
    target[3] = 0.0f;
    for (i = 0; i < 4; i++) {
        ahead[i] = ahead[i] + pos[i];
        target[i] = target[i] + ahead[i];
    }

    for (i = 0; i < 4; i++)
        dir[i] = target[i] - start[i];
    inv = 1.0f / SW2E_NZ(sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]));
    dir[0] = dir[0] * inv;
    dir[1] = dir[1] * inv;
    dir[2] = dir[2] * inv;
    dir[3] = 0.0f;

    if (U8(e, 0x1A) != 0xFF) {
        func_0015E890(&snd, U8(e, 0x1A));
        func_002A6910(snd, 0, (u8 *)start);
    }
    func_001ACA70(func_00177ED0(), e, start, dir, u);
}

/* 0x00244260, 0x1C4 bytes. Fires a projectile of the volley entry `idx` from a point 300 along
 * the unit's facing with a random +-400 spread on the ground plane, in the facing direction;
 * plays the entry's sound (+0x1A) there. */
void func_00244260(u8 *u, int idx)
{
    u8 *e = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2FC) + 0x10 + idx * 0x48);
    float *face = (float *)(u + 0x70);
    float *pos = (float *)(u + 0x40);
    float start[4], ahead[4];
    int i;
    int snd;

    for (i = 0; i < 4; i++)
        ahead[i] = face[i] * 300.0f;
    start[0] = (float)(int)(rand16() % 800) - 400.0f;
    start[2] = (float)(int)(rand16() % 800) - 400.0f;
    start[1] = 0.0f;
    start[3] = 0.0f;
    for (i = 0; i < 4; i++) {
        ahead[i] = ahead[i] + pos[i];
        start[i] = start[i] + ahead[i];
    }

    if (U8(e, 0x1A) != 0xFF) {
        func_0015E890(&snd, U8(e, 0x1A));
        func_002A6910(snd, 0, (u8 *)start);
    }
    func_001ACA70(func_00177ED0(), e, start, face, u);
}

/* A flag byte: the original tests and sets its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8_244D20;
#define BITS(p, o) ((Bits8_244D20 *)((p) + (o)))
/* The units again, from their symbol (lui / addiu). */
extern u8 g_00574DE0[];
#define UNIT_AT(i) (g_00574DE0 + (i) * 0x630)
/* The random seed and the LCG step as the original inlines it here. */
#define g_7000015C_AC (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM_AC() (g_7000015C_AC = g_7000015C_AC * 0x41C64E6D + 0x3039, g_7000015C_AC >> 0x10 & 0xFFFF)

typedef struct { signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } SBits8g_x;
/* 0x00244AC0, 0x120 bytes, matching. */
static int func_00244AC0(u8 *param_1)
{
    int a;
    u8 k;

    if (((SBits8g_x *)(param_1 + 0x19C))->f7 != 0)
        return 1;
    a = *(int *)(param_1 + 0x118);
    if (a == 0x27 || a == 0x28 || a == 0x2F || (u32)(a - 0x39) < 7)
        return 1;
    k = *(int *)(param_1 + 0x110) != 0 ? *(u8 *)PS2_PTR((*(int *)(param_1 + 0x110) + 0x1C)) : 0x6A;
    if (k == 0x1C || k == 0x1D || k == 0x22 || k == 0x23 || k == 0x2E || k == 0x2F || k == 0x1E
        || k == 0x1F || k == 0x2C || k == 0x2D || k == 0x33 || (u32)(k - 0x36) < 4)
        return 1;
    return 0;
}

/* One candidate of func_00244BE0 (16 bytes on the original stack). */
typedef struct {
    float action;   /* the unit's action (+0x118) as a float, never read back */
    int index;      /* the unit's number (+0x14E) */
    int pad[2];
} Candidate;

/* 0x00244BE0, 0x138 bytes, matching. Picks at random one of the 0x8F units, other than `self`, that is
 * active (+0x198 bit 1), passes func_00244AC0 == 0 and whose action (+0x118) lies in [lo1, hi1]
 * or [lo2, hi2]. Returns that unit, or 0 when there is none. */
static u8 *func_00244BE0(u8 *self, int lo1, int hi1, int lo2, int hi2)
{
    Candidate list[0x8F];
    int n = 0;
    int i;
    Candidate *c = list;
    u8 *o;

    for (i = 0; i < 0x8F; i++) {
        o = UNIT_AT(i);
        if (!BITS(o, 0x198)->f1)
            continue;
        if (self == o)
            continue;
        if (func_00244AC0(o) != 0)
            continue;
        if (S32(o, 0x118) < lo1 || hi1 < S32(o, 0x118)) {
            if (S32(o, 0x118) < lo2 || S32(o, 0x118) > hi2)
                continue;
        }
        c->action = (float)S32(o, 0x118);
        c->index = U8(o, 0x14E);
        n++;
        c++;
    }
    if (n == 0)
        return 0;
    return UNIT_AT(list[n != 0 ? RANDOM_AC() % n : 0].index);
}


/* unit_kind as the original inlines it here (the byte passed on). */
static inline u8 unit_kind_byte(u8 *u)
{
    u32 m = U32(u, 0x110);

    return m != 0 ? U8((u8 *)PS2_PTR(m), 0x1C) : 0x6A;
}

/* 0x00244D20, 0x3B0 bytes, matching. Makes the unit take the look and action of another unit: the unit
 * at +0x15B when +0x19C bit 7 is set (its +0x15A/+0x15B/+0x160/+0x164 are kept), else one picked
 * by func_00244BE0 in an order set by the hit's flags (+0x2C bits 0x20 / 0x10). Without one it
 * only goes to state 0xF. Its bodyguards follow. */
void func_00244D20(u8 *u, u8 *hit)
{
    int keep = 0;
    u8 *o;
    u8 s2;
    u8 s1;
    float f160;
    float f164;

#ifdef SW2E_PC
    s1 = s2 = 0;   /* the original leaves them unset when not kept */
    f160 = f164 = 0.0f;
#endif
    if (BITS(u, 0x19C)->f7) {
        s2 = U8(u, 0x15A);
        s1 = U8(u, 0x15B);
        f160 = F32(u, 0x160);
        f164 = F32(u, 0x164);
        keep = 1;
        o = UNIT_AT(s1);
    } else if (U32(hit, 0x2C) & 0x20) {
        o = func_00244BE0(u, 0, 0x1B, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0x1C, 0x21, 0x2E, 0x38);
        if (o == 0)
            o = func_00244BE0(u, 0x22, 0x32, 0x40, 0x40);
    } else if (U32(hit, 0x2C) & 0x10) {
        o = func_00244BE0(u, 0x1C, 0x21, 0x2E, 0x38);
        if (o == 0)
            o = func_00244BE0(u, 0, 0x1B, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0x22, 0x32, 0x40, 0x40);
    } else {
        o = func_00244BE0(u, 0x22, 0x32, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0, 0x1B, 0x40, 0x40);
        if (o == 0)
            o = func_00244BE0(u, 0x1C, 0x21, 0x2E, 0x38);
    }

    if (o == 0) {
        func_0015FB50(u, 0xF);
        return;
    }

    {
        int act = S32(o, 0x118);
        u8 b156 = U8(u, 0x156);
        u8 b154 = U8(u, 0x154);
        u8 b14f = U8(u, 0x14F);
        int i;
        u8 kind;

        if (act >= 0 && act < 0x1C)
            b14f = 0;
        else if (!(act < 0x1C) && act < 0x39)
            b14f = U8(o, 0x14F);

        func_00166160(u);
        kind = unit_kind_byte(o);
        func_001656E0(u, S32(o, 0x118), kind, S8(o, 0x158), b156, b154, b14f, 0);
        func_00164DA0(u, 1);
        if (keep) {
            BITS(u, 0x19C)->f7 = 1;
            F32(u, 0x160) = f160;
            F32(u, 0x164) = f164;
            U8(u, 0x15A) = s2;
            U8(u, 0x15B) = s1;
            func_00253CB0(u, s2);
        }
        BITS(u, 0x19E)->f2 = 1;
        func_0015FB50(u, 0xF);
        func_00253C70(u);
        if (U8(u, 0x14E) < 2)
            func_0016C7A0(U8(u, 0x14E));

        if (!BITS(u, 0x19C)->f7) {
            for (i = 0; i < 3; i++) {
                u8 *g = UNIT_AT(i + (U8(u, 0x14E) * 3 + 0x89));

                if (g != 0 && BITS(g, 0x198)->f1)
                    func_00244D20(g, hit);
            }
        }
    }
}

/* 0x00245ED0, 0x4C bytes, matching. Sets the bit of object `obj` (its id at +0x58) in player `player`'s
 * 0x40-byte bit array of the current page (0x75294C) of the table at 0x752950. */
extern u8 g_00752950[];                  /* the bit arrays, 0x100 bytes per page */

void func_00245ED0(int player, u8 *obj)
{
    u32 id = U16(obj, 0x58);
    int page = *(int *)PS2_PTR(0x0075294C);

    (g_00752950 + page * 0x100 + player * 0x40)[id >> 3] |= (u8)(1 << (id & 7));
}

/* 0x002468A0, 0x22C bytes. Draws the object of the draw record `rec` (+0x10 timing, +0x14 the
 * object matrix and data, +0x1C strength) shaken sideways (to the camera at 0x45D2C0 + 0x1C0)
 * by a decaying sine of time +4: the matrix translation is moved for the draw and put back. */
void func_002468A0(u8 *rec)
{
    u8 *t = (u8 *)PS2_PTR(U32(rec, 0x10));
    u8 *obj = (u8 *)PS2_PTR(U32(rec, 0x14));
    float *row3 = (float *)(obj + 0x30);
    float *eye = (float *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D2C0) + 0x1C0);
    float *up = (float *)PS2_PTR(0x70000010);
    u32 flags;
    float time, ang, amp, inv;
    float d[4], side[4];
    u32 saved[16];
    int i;

    flags = *(u32 *)PS2_PTR(0x00412C60 + (func_001FF100(U16(obj, 0x54), 0xB) & 0xFF) * 4);

    time = F32(t, 4);
    ang = time * 81.68141f;
    ang = ang - (float)(int)(ang / TWO_PI_F + 0.5f) * TWO_PI_F;
    if (ang < -PI_F)
        ang = -PI_F;
    if (ang > PI_F)
        ang = PI_F;

    for (i = 0; i < 4; i++)
        d[i] = eye[i] - row3[i];
    inv = 1.0f / SW2E_NZ(sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
    d[0] = d[0] * inv;
    d[1] = d[1] * inv;
    d[2] = d[2] * inv;
    d[3] = 0.0f;

    side[0] = up[1] * d[2] - d[1] * up[2];
    side[1] = up[2] * d[0] - d[2] * up[0];
    side[2] = up[0] * d[1] - d[0] * up[1];
    side[3] = 0.0f;

    amp = (4.0f - time * 20.0f) * vu0_sin(ang);
    for (i = 0; i < 4; i++)
        side[i] = side[i] * amp;

    for (i = 0; i < 16; i++)
        saved[i] = U32(obj, i * 4);
    for (i = 0; i < 3; i++)
        row3[i] = row3[i] + side[i];

    if (flags & 0x4000)
        func_002DCAF0(F32(rec, 0x1C), obj);
    else
        func_001FF450(F32(rec, 0x1C), obj);

    for (i = 0; i < 16; i++)
        U32(obj, i * 4) = saved[i];
}
