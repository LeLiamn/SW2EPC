/*
 * unit_damage.c - a unit taking a hit (life loss, mount, kill events, hit effects), and two
 * pieces of HUD drawing: the name plate of a target gauge and four blinking icons.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_UNIT_DAMAGE_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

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
int func_00247B90(float height, int screen, float *out, u8 *unit);
void func_0029EE20(u8 *msg, u8 *killer, u8 *victim);
void func_0027A080(float radius, u8 *pos, int a, int b);
float vu0_sin(float a);                  /* stand-in for VU0 micro 0x00 */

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

/* The GS XYZ2 value of a point given as floats (fixed point 12.4 for x and y, integer z). */
static u64 gauge_xyz(float x, float y, float z)
{
    int ix = (int)(x * 16.0f), iy = (int)(y * 16.0f), iz = (int)(z * 16.0f);

    return ((u64)(long long)ix | ((u64)(long long)iy << 16)) | ((u64)(u32)(iz >> 4) << 32);
}

/* The widths of the name plate's characters (6-byte records at 0x004106E0, width at +4). */
#define CHAR_W(c) ((float)U16(PS2_PTR(0x004106E0 + (c) * 6), 4))

/* 0x002486A0, 0x668 bytes. Places the name plate of target gauge `k` (state `g`, 0x00732508)
 * above `unit` in screen `screen`'s packet `buf`: two title sprites, five name sprites and four
 * rank sprites (character codes from the tables at 0x004107B0 and 0x00410880), fading in with the
 * gauge's step (+0x0C). Returns 0 when the unit is not on the screen. */
int func_002486A0(int screen, int k, u8 *unit, u8 *g, u8 *buf)
{
    u8 kind = U8(g, 0x34 + k), rank = U8(g, 0x3E + k), c;
    int step = S32(g, 0x0C + k * 4), j;
    float pos[4], h, x, y, y2, cx, dy, w, scale;
    u64 rgbaq;
    u8 *q, *codes;

    h = F32(PTR(unit, 0x114), 0x84) * 0.3f;
    if (step < 40)
        h = (h - 100.0f) + ((float)step * 100.0f) / 40.0f;
    if (func_00247B90(h, screen, pos, unit) == 0)
        return 0;

    /* the title: two sprites */
    if (kind >= 0x10 && kind <= 0x16)
        cx = -60.0f;
    else if (kind >= 0x17 && kind <= 0x1A)
        cx = -50.0f;
    else
        cx = -40.0f;
    dy = -30.0f;
    rgbaq = ((u64)(long long)func_00248120(step, 5) << 24) | 0x3F80000000808080ULL;
    codes = (u8 *)PS2_PTR(0x004107B0 + kind * 7);
    for (j = 0; j < 2; j++) {
        c = codes[j];
        scale = c == 0x19 ? 1.4f : 1.0f;
        if (c < 0x1C) {
            q = buf + k * 0x390 + j * 0x50;
            x = pos[0] + cx;
            y = pos[1] + 1.1666666f * (0.5f * dy);
            *(u64 *)(q + 0x162E0) = gauge_xyz(x, y, pos[2]);
            y2 = y + 11.666666f * scale;
            w = CHAR_W(c) * scale;
            cx += w;
            *(u64 *)(q + 0x162F0) = gauge_xyz(x + w, y2, pos[2]);
            *(u64 *)(q + 0x162D0) = rgbaq;
        }
    }

    /* the name: five sprites */
    cx = 10.0f;
    if (kind >= 0x10 && kind <= 0x16)
        ;
    else if (kind >= 0x17 && kind <= 0x1A)
        cx = 0.0f;
    else
        dy = -12.0f;
    rgbaq = ((u64)(long long)func_00248120(step, 0xF) << 24) | 0x3F80000000808080ULL;
    for (j = 0; j < 5; j++) {
        c = codes[2 + j];
        if (c < 0x1C) {
            q = buf + k * 0x390 + j * 0x50;
            x = pos[0] + cx;
            y = pos[1] + 1.1666666f * (0.5f * dy);
            *(u64 *)(q + 0x16380) = gauge_xyz(x, y, pos[2]);
            w = CHAR_W(c);
            cx += w;
            *(u64 *)(q + 0x16390) = gauge_xyz(x + w, y + 11.666666f, pos[2]);
            *(u64 *)(q + 0x16370) = rgbaq;
        }
    }

    /* the rank: four sprites */
    if (rank < 6) {
        codes = (u8 *)PS2_PTR(0x00410880 + rank * 4);
        for (j = 0; j < 4; j++) {
            c = codes[j];
            if (c < 0x1C) {
                q = buf + k * 0x390 + j * 0x50;
                x = pos[0] + cx;
                y = pos[1] + 1.1666666f * (0.5f * dy);
                *(u64 *)(q + 0x16510) = gauge_xyz(x, y, pos[2]);
                w = CHAR_W(c);
                cx += w;
                *(u64 *)(q + 0x16520) = gauge_xyz(x + w, y + 11.666666f, pos[2]);
                *(u64 *)(q + 0x16500) = rgbaq;
            }
        }
    }
    return 1;
}

/* A screen y (0-0x1E0 field lines) scaled to the 448-line frame. */
static int icon_y(int y)
{
    return ((y * 0x280) / 0x1E0 * 0x1C0) / 512;
}

/* The GS XYZ2 value (z 0xFFFD) of screen point (x, y), y already scaled. */
static u64 icon_xyz(int x, int y)
{
    return (u64)(long long)(x * 16 + 0x7000) | ((u64)(long long)(y * 8 + 0x7900) << 16)
           | 0xFFFD00000000ULL;
}

/* 0x0025AD70, 0x74C bytes. Fills player `p`'s panel at (x, y) in packet `buf`: the frame corners
 * and four slots (offsets at 0x0043F530) with alpha `alpha`; a slot whose state byte (0x00732570
 * + p * 0x1C, +0x14) is set also gets its icon (texture coordinates at 0x0043F550), pulsing
 * (period 25 frames for state 2, else 50). The slot centres are kept at 0x0076F380 / 0x0076F360.
 * The state bytes are cleared. */
void func_0025AD70(int p, u8 *buf, int x, int y, int alpha)
{
    u8 *st = (u8 *)PS2_PTR(0x00732570 + p * 0x1C);
    int i;

    *(u64 *)(buf + 0x30) = icon_xyz(x + 0x1F, icon_y(y + 0x128));
    *(u64 *)(buf + 0x40) = icon_xyz(x + 0x57, icon_y(y + 0x128) + 0x40);
    for (i = 0; i < 4; i++) {
        int bx = x + 0x1F + *(short *)PS2_PTR(0x0043F530 + i * 4);
        int by = y + 0x128 + *(short *)PS2_PTR(0x0043F532 + i * 4);
        u8 *q = buf + i * 0xA0;
        int *timer = (int *)(st + 4 + i * 4);

        *(u64 *)(q + 0x80) = icon_xyz(bx, icon_y(by));
        *(u64 *)(q + 0x90) = icon_xyz(bx + 0x10, icon_y(by) + 0x12);
        *(u64 *)(q + 0x70) = ((u64)(long long)alpha << 24) | 0x3F80000000808080ULL;
        *(int *)PS2_PTR(0x0076F380 + p * 0x10 + i * 4) = bx + 8;
        *(int *)PS2_PTR(0x0076F360 + p * 0x10 + i * 4) = icon_y(by + 8);
        if (st[0x14 + i] == 0) {
            *(u64 *)(q + 0xD0) = 0;
            *(u64 *)(q + 0xE0) = 0;
            *timer = 0;
        } else {
            u32 u = U16(PS2_PTR(0x0043F550 + i * 6), 0), v = U16(PS2_PTR(0x0043F552 + i * 6), 0);
            int period = st[0x14 + i] == 2 ? 25 : 50, c;
            u64 cc;

            *(u64 *)(q + 0xB8) = func_00106C90(*(u64 *)PS2_PTR(0x0068F0F0),
                                               U16(PS2_PTR(0x0043F554 + i * 6), 0) + 0x3EE3);
            *(u64 *)(q + 0xC8) = (u64)(long long)(int)(u << 4 | 8)
                                 | ((u64)(long long)(int)(v << 4 | 8) << 16);
            *(u64 *)(q + 0xD8) = (u64)(long long)(int)((u + 0x10) << 4 | 8)
                                 | ((u64)(long long)(int)((v + 0x10) << 4 | 8) << 16);
            *(u64 *)(q + 0xD0) = icon_xyz(bx, icon_y(by));
            *(u64 *)(q + 0xE0) = icon_xyz(bx + 0x10, icon_y(by) + 0x12);
            *timer = *timer % period;
            c = (int)(vu0_sin(3.1415927f * (float)*timer / (float)period) * 95.0f) + 0x20;
            cc = (u64)(long long)c;
            *(u64 *)(q + 0xC0) = (cc << 24) | (cc << 16) | cc | (cc << 8) | 0x3F80000000000000ULL;
            *timer = (*timer + 1) % period;
        }
        st[0x14 + i] = 0;
    }
}
