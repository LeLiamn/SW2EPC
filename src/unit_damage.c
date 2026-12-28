/*
 * unit_damage.c - a unit taking a hit (life loss, mount, kill events, hit effects), and a piece of
 * HUD drawing: a panel with four blinking icons.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UNIT_DAMAGE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define S16(o, off) (*(short *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define F32(o, off) (*(float *)((u8 *)(o) + (off)))
#define PTR(o, off) ((u8 *)PS2_PTR(U32(o, off)))

/* The officer record of a unit (0xC0 bytes each). */
#define OFFICER(u) ((u8 *)PS2_PTR(0x006A3A30 + S16(u, 0x178) * 0xC0))

#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))       /* game settings flags */
#define SLOW_TIMER (*(int *)PS2_PTR(0x0045D2A8))         /* (small data) kill slow-motion? */
#define SPR_D60 (*(int *)PS2_PTR(0x70000D60))            /* (scratchpad) effect flag */
#define SPR_SEED (*(u32 *)PS2_PTR(0x7000015C))           /* (scratchpad) the random seed */

/* Callees not defined in src/ yet. */
void func_0029EE20(u8 *msg, u8 *killer, u8 *victim);
void func_0027A080(float radius, u8 *pos, int a, int b);

/* Whether the unit's description says it is a guarding object (+0x1C ':')? */
static int unit_is_guard(u8 *u)
{
    return U8(PTR(u, 0x110), 0x1C) == ':';
}

/* The life loss of record `rec` (+0x80 maximum, +0x82 life, +0x84 highest, +0xB8 flags) for a hit
 * of `dmg` given by `other` (may be 0) to unit `u`. With `guard`, the unit's own guard points
 * (+0x1B8) take the hit instead. `dealt` gets the damage really dealt when the hit does not
 * take all of the life, `killed` is set when the record dies. */
static void record_take_hit(u8 *rec, short dmg, u8 *u, u8 *other, u8 *hit, int guard,
                            short *dealt, int *killed)
{
    u32 f = U32(rec, 0xB8);
    short life = S16(rec, 0x82), v = life, max;

    if (life != 0) {
        if (guard && unit_is_guard(u)) {
            if (dmg < S16(u, 0x1B8))
                S16(u, 0x1B8) -= dmg;
            else
                S16(u, 0x1B8) = 0;
        } else if (dmg < life) {
            v = life - dmg;
        } else if ((f & 0x400) && !(f & 0x800)) {
            v = 0;
            *killed = 1;
        } else if (other == 0 || S32(other, 0x118) >= 0x3C
                   || (U32(hit, 0x28) & 0x100000) || unit_is_guard(u)) {
            /* not a killing hit: one point of life left */
            *dealt = life > 0 ? life - 1 : 0;
            v = 1;
        } else {
            *dealt = life;
            *killed = 1;
            v = 0;
            if (f & 0xC) {
                if (SETTINGS_F60 & 0x10) {
                    v = 1;
                    *killed = 0;
                } else {
                    /* a player's officer: once, revived with part of its life? */
                    u8 *once = (u8 *)PS2_PTR(0x00669E2C + ((f & 4) ? 0 : 1) * 0x48);

                    if ((*once & 1) == 0) {
                        u8 n = U8(rec, 0xB1);

                        *once = (*once & ~1) | 1;
                        if (n > 0) {
                            func_002A6D20(U8(u, 0x14E), 6);
                            *killed = 0;
                            v = ((n * n + 1) * S16(rec, 0x80)) / 10;
                        }
                    }
                }
            } else if (f & 0x80) {
                u8 *a = PTR(OFFICER(other), 0x10), *b = PTR(rec, 0x10);

                if (a != 0 && b != 0 && (U32(b, 0x80) & 0x2000) && U8(a, 0x79) == U8(b, 0x79)) {
                    v = 1;
                    if (life > 0)
                        *dealt = life - 1;
                    *killed = 0;
                }
            }
        }
    }
    max = S16(rec, 0x80);
    if (v > max)
        v = max;
    if (v < 1)
        v = 0;
    S16(rec, 0x82) = v;
    if (S16(rec, 0x84) < v)
        S16(rec, 0x84) = v;
}

/* 0x001CD060, 0x179C bytes. Unit `u` takes a hit `hit` from `other` (may be 0): the damage
 * (func_002054C0, scaled by the attacker's state), the life loss of its officer and of its mount
 * (+0x0C), kill events (slow motion, messages, records), musou gauge gains, the last attacker
 * kept (+0x08), then the hit effects and sounds at `pos` along `dir`. Returns the damage dealt. */
int func_001CD060(u8 *u, u8 *other, u8 *hit, float *dir, u8 *pos, u32 kind, int how,
                  int guard, int fx, int fx_level)
{
    u8 *rec = OFFICER(u), *orec = other != 0 ? OFFICER(other) : 0, *t;
    short dmg, dealt = 0;
    int killed = 0, done = 0, big = 0, quiet, fx_flag = 0;
    u8 b;

    if (U32(hit, 0x2C) & 0x200000)
        U8(u, 0x19F) = (U8(u, 0x19F) & ~1) | 1;
    if ((U32(rec, 0xB8) & 2) == 0) {
        u32 f;
        short max, life, limit;

        dealt = (short)func_002054C0(PS2_ADDR(orec), rec, hit, kind, how, fx, fx_level,
                                     PS2_ADDR(&fx_flag));
        if (other != 0 && (U8(other, 0x19C) & 0x80))
            dealt = (short)(int)((float)dealt * func_0016CA10(other));
        dmg = dealt;
        f = U32(rec, 0xB8);
        record_take_hit(rec, dmg, u, other, hit, guard, &dealt, &killed);
        if (U32(rec, 0x0C) != 0 && !(f & 0x800) && U32(u, 0x288) != 0
            && func_003DD5B0(U8(PTR(u, 0x288), 0x180), 2) == 0) {
            /* the mount takes the hit too */
            u8 *mount = PTR(rec, 0x0C);
            short mdealt;
            int mkilled;

            if ((U32(rec, 0xB8) & 0xC) && dmg > 0) {
                int id = func_003B0310(rec), n;

                if (id >= 0 && id < 0x19F && func_0036DC80(id, 0x20) != 0
                    && (n = func_0036DBA0(id, 0x20)) > 0) {
                    dmg = dmg - (short)((dmg * n * 30) / 100);
                    if (dmg < 2)
                        dmg = 1;
                }
            }
            if (U8(u, 0x14E) >= 2 || (U32(hit, 0x28) & 0x1000000))
                dmg = S16(mount, 0x80);
            record_take_hit(mount, dmg, u, other, hit, guard, &mdealt, &mkilled);
        }

        if (killed) {
            if (other != 0 && U8(other, 0x14E) < 2 && SLOW_TIMER == 0 && !(SETTINGS_F60 & 4)
                && !(SETTINGS_F60 & 2) && (U32(rec, 0xB8) & 0x80000)) {
                SLOW_TIMER = 100;
                func_00253FC0();
                func_0029EE20((u8 *)PS2_PTR(0x005B49E0 + U8(other, 0x14E) * 0xF0), other, u);
                *(int *)PS2_PTR(0x006AA5D8) = ((int)U32(rec, 0x10) - 0x693970) / 0x88;
            }
            U8(u, 0x19F) = (U8(u, 0x19F) & ~0x10) | 0x10;
            if (S32(u, 0x118) < 0x3C && other != 0 && (U8(other, 0x19E) & 8)
                && !(U8(u, 0x19E) & 0x10))
                U8(u, 0x19E) = (U8(u, 0x19E) & ~0x10) | 0x10;
        }

        /* musou gauges: the attacker's, then the victim's (more when low on life) */
        if (!(guard && unit_is_guard(u)) && kind < 3 && !(U8(other, 0x19C) & 2)) {
            t = PTR(rec, 0x10);
            if (t != 0 && U8(t, 0x7A) == 3)
                func_0016C470(1.0f, other);
            else
                func_0016C470((float)dealt / 13.0f, other);
        }
        max = S16(rec, 0x80);
        life = S16(rec, 0x82);
        limit = max / 4 < 50 ? max / 4 : 50;
        if (life < limit) {
            func_0016C470((float)dealt / 0.8f, u);
        } else {
            limit = max / 2 < 100 ? max / 2 : 100;
            if (life < limit)
                func_0016C470((float)dealt / 1.6f, u);
            else
                func_0016C470((float)dealt / 2.4f, u);
        }

        f = U32(rec, 0xB8);
        if (f & 0x2000) {
            if (f & 0x180) {
                func_00204EA0(rec);
            } else {
                U32(rec, 0xB8) = f & ~0x2000;
                U32(rec, 0xB8) = (f & ~0x2000) | 0x4000;
                func_00206080(rec);
            }
        }

        /* the last attacker (+0x08) */
        if (orec != 0 && (kind == 0 || kind == 2 || kind == 3)) {
            t = PTR(rec, 0x10);
            if (t != 0 && U8(t, 0x7A) == 2 && !(U32(t, 0x84) & 0x200)) {
                u32 cur = U32(rec, 0x08);

                if (cur == 0) {
                    if (U32(orec, 0xB8) & 0x200) {
                        U32(rec, 0xBC) &= ~2;
                        U32(rec, 0x08) = PS2_ADDR(orec);
                    }
                } else if (!(U32(PS2_PTR(cur), 0xB8) & 0xC)
                           || (SPR_SEED = SPR_SEED * 0x41C64E6D + 0x3039,
                               ((SPR_SEED >> 16) & 0xFFFF) % 100 < 25)) {
                    if (cur != PS2_ADDR(orec))
                        U32(rec, 0xBC) &= ~2;
                    U32(rec, 0x08) = PS2_ADDR(orec);
                }
            }
        }
    }

    if (killed) {
        func_001CCFA0(u);
        if (orec != 0 && kind != 4 && kind != 5) {
            u8 *a = PTR(orec, 0x10), *c = PTR(rec, 0x10);

            if (a != 0 && c != 0) {
                int both = 0;

                if ((U32(a, 0x80) & 0x1800) && (U32(orec, 0xB8) & 0x80))
                    both = 1;
                func_0017E600((int *)a, c, 1, U32(rec, 0xB8) & 0x80, both);
            }
        }
        if (U32(rec, 0xB8) & 0x8000) {
            U8(u, 0x19C) = ((U8(u, 0x19C) & ~4) | 4) & ~8;
            S16(u, 0x12C) = 1;
            S16(u, 0x12E) = 1;
        }
    }

    /* special hit effects */
    if (fx > 0 && fx_level > 0) {
        if (fx == 5) {
            if (fx_flag != 0) {
                SPR_D60 = 1;
                func_001C8130(0x56, PS2_ADDR(u + 0x90), 0, 8, U8(u, 0x14E));
                done = 1;
            }
            big = 1;
        } else if (fx != 2) {
            if (fx == 1) {
                func_00253300((fx_level > 2) + 13, u);
            } else if (fx == 3) {
                u32 fl = func_0016C040(u) != 0 ? 0x200 : 0;

                SPR_D60 = 0;
                func_001C8780((fx_level > 2) + 0x4D, PS2_ADDR(u), 0, fl | 8);
            } else if (fx == 4) {
                if (!killed) {
                    SPR_D60 = 1;
                    func_001C8130((fx_level > 2) + 0x53, PS2_ADDR(u + 0x90), 0, 8, U8(u, 0x14E));
                }
            }
            done = 1;
        }
    }

    quiet = fx_flag != 0 ? 0 : killed;
    if ((u32)(S32(u, 0x118) - 0x3D) < 3) {
        if (pos == 0)
            pos = u + 0x90;
    } else {
        pos = u + 0x90;
    }
    SPR_D60 = 1;
    b = U8(u, 0x14E);
    if ((b < 2 && U8(PS2_PTR(0x00669FB1), 0) != 0)
        || (other != 0 && U8(other, 0x14E) < 2 && U8(PS2_PTR(0x00669FB2), 0) != 0)) {
        /* a player hit or got hit: vibration? */
        func_001C8130(0xF0, PS2_ADDR(pos), PS2_ADDR(dir), 4, b);
        if (U8(u, 0x14E) < 2)
            func_0035F7B0(U8(u, 0x14E), -func_0036F620());
        else
            func_0035F7B0(U8(other, 0x14E), func_0036F620());
    } else if (quiet) {
        func_001C8130(3, PS2_ADDR(pos), PS2_ADDR(dir), 0, b);
    } else if (guard && unit_is_guard(u) && S16(u, 0x1B8) > 0) {
        SPR_D60 = 1;
        func_001C8130(5, PS2_ADDR(u + 0x90), 0, 8, U8(u, 0x14E));
    } else if (!done) {
        if (how == 1) {
            func_001C8130(4, PS2_ADDR(pos), 0, 8, b);
        } else if (how == 2) {
            func_001C8130(4, PS2_ADDR(pos), 0, 8, b);
        } else if (guard == 0) {
            func_001C8130(big ? 0x55 : 2, PS2_ADDR(pos), PS2_ADDR(dir), 0, b);
        } else if (unit_is_guard(u)) {
            float at[4], back[4];
            int k;

            func_0016A0D0(u, at, 0x15);
            for (k = 0; k < 4; k++)
                back[k] = dir[k] * -1.0f;
            func_001C8130(1, PS2_ADDR(at), PS2_ADDR(back), 0, U8(u, 0x14E));
        } else {
            func_001C8130(1, PS2_ADDR(pos), PS2_ADDR(dir), 0, b);
        }
    }

    if (guard == 0)
        func_0027A080(500.0f, u + 0x90, 4, 0x10);
    if (kind < 4 && other != 0 && U8(other, 0x14E) < 2) {
        short id = S16(u, 0x178);

        func_00263180(id);
        if (U8(other, 0x14E) == 0)
            func_0019D1E0(0, id);
        else
            func_0019D1E0(1, id);
    }
    if (other != 0) {
        if (U8(u, 0x14E) < 2) {
            if (U8(u, 0x14E) == 0)
                func_0019D360(0, S16(other, 0x178), dealt);
            else
                func_0019D360(1, S16(other, 0x178), dealt);
        }
        if (killed)
            func_0019D480(S16(u, 0x178), S16(other, 0x178));
    }
    if (killed)
        func_00263280((S32(rec, 0x68) - *(int *)PS2_PTR(0x005BA6A0)) / 0x2C);
    return dealt;
}

/* A screen y (0-0x1E0 field lines) scaled to the 448-line frame. */
static inline int icon_y(int y)
{
    return y * 0x280 / 0x1E0 * 0x1C0 / 0x200;
}

/* GS values: XYZ2 (y in half lines, z 0xFFFD), UV (texel centre), RGBAQ (q = 1). */
static inline void set_xyz(u64 *o, long long x, long long y, long long z)
{
    long long yy = y << 16;
    *o = x | yy | z << 32;
}
#define SET_XYZ(p, x, y) set_xyz(p, (x) * 16 + 0x7000, (y) * 8 + 0x7900, 0xFFFD)
#define ICON_UV(u, v)  ((long long)((u) << 4 | 8) | (long long)((v) << 4 | 8) << 16)
#define ICON_RGBAQ(r, g, b, a) \
    ((long long)(r) | (long long)(g) << 8 | (long long)(b) << 16 | (long long)(a) << 24 | 0x3F80000000000000LL)

/* A sprite of the packet. */
typedef struct {
    u64 unknown_00[3];
    u64 tex0;                /* +0x18 */
    u64 rgbaq;               /* +0x20 */
    u64 uv0, xyz0;           /* +0x28 */
    u64 uv1, xyz1;           /* +0x38 */
    u64 unknown_48;
} IconSprite;

/* A player's panel: the frame, then per slot its back and its icon. */
typedef struct {
    IconSprite frame;
    struct { IconSprite back, icon; } slot[4];
} IconPacket;

/* The slots' states (0x00732570, in the object at 0x00732220). */
typedef struct {
    int unknown_0;
    int timer[4];            /* +0x04 */
    u8 state[4];             /* +0x14: 0 no icon, 2 a fast blink, else a slow one */
    int unknown_18;
} IconStates;
extern struct {
    u8 unknown_0[0x350];
    IconStates player[2];
} g_00732220_n;
extern struct { short x, y; } g_0043F530[];          /* the slots' places in the panel */
extern struct { u16 u, v, clut; } g_0043F550[];      /* the slots' icons */
extern int g_0076F380[][4], g_0076F360[][4];         /* the slots' centres on the screen */

/* The pulse of an icon: its timer runs over `period` frames. */
static inline void icon_pulse(IconSprite *s, int *timer, int period)
{
    int c;

    *timer = *timer % period;
    c = (int)(f_sin(3.1415927f * *timer / (float)period) * 95.0f) + 0x20;
    s->rgbaq = ICON_RGBAQ(c, c, c, c);
    *timer = (*timer + 1) % period;
}

extern u64 g_0068F0F0[];
/* 0x0025AD70, 0x74C bytes, matching. Fills player `p`'s panel at (x, y) in packet `buf`: the frame corners
 * and four slots (offsets at 0x0043F530) with alpha `alpha`; a slot whose state byte (0x00732570
 * + p * 0x1C, +0x14) is set also gets its icon (texture coordinates at 0x0043F550), pulsing
 * (period 25 frames for state 2, else 50). The slot centres are kept at 0x0076F380 / 0x0076F360.
 * The state bytes are cleared. */
void func_0025AD70(int p, u8 *buf, int x, int y, int alpha)
{
    IconPacket *pkt = (IconPacket *)buf;
    IconStates *st = &g_00732220_n.player[p];
    int i;

    SET_XYZ(&pkt->frame.xyz0, x + 0x1F, icon_y(y + 0x128));
    SET_XYZ(&pkt->frame.xyz1, x + 0x57, icon_y(y + 0x128) + 0x40);
    for (i = 0; i < 4; i++) {
        int sx = x + 0x1F + g_0043F530[i].x;
        int sy = y + 0x128 + g_0043F530[i].y;
        IconSprite *s = &pkt->slot[i].back;

        SET_XYZ(&s->xyz0, sx, icon_y(sy));
        SET_XYZ(&s->xyz1, sx + 0x10, icon_y(sy) + 0x12);
        s->rgbaq = ICON_RGBAQ(0x80, 0x80, 0x80, alpha);
        s = &pkt->slot[i].icon;
        g_0076F380[p][i] = sx + 8;
        g_0076F360[p][i] = icon_y(sy + 8);
        if (st->state[i] != 0) {
            int u, v;

            s->tex0 = func_00106C90(g_0068F0F0[0], g_0043F550[i].clut + 0x3EE3);
            u = g_0043F550[i].u;
            v = g_0043F550[i].v;
            s->uv0 = ICON_UV(u, v);
            s->uv1 = ICON_UV(u + 0x10, v + 0x10);
            SET_XYZ(&s->xyz0, sx, icon_y(sy));
            SET_XYZ(&s->xyz1, sx + 0x10, icon_y(sy) + 0x12);
            if (st->state[i] == 2)
                icon_pulse(s, &st->timer[i], 25);
            else
                icon_pulse(s, &st->timer[i], 50);
        } else {
            s->xyz0 = 0;
            s->xyz1 = 0;
            st->timer[i] = 0;
        }
        st->state[i] = 0;
    }
}
