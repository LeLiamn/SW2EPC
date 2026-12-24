/*
 * sc_ctrl.c - scenario control (original source file sc_ctrl.c: its name is passed to the file
 * loader at 0x00185D10, from line 1922 of the original, so the file starts well before it).
 * Written so far: simple functions from 0x00185CA0.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * The officers' records here are the 0x88-byte ones at 0x00693970 (+0x80 flags); id 0x1AD means
 * none, 0x1AE / 0x1AF stand for a player's officer.
 */

#define SW2E_FILE_SC_CTRL_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027F160   /* the original callers here see it this way */
void func_0027F160(int, unsigned char);
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define U8(o, off)  (*(u8 *)((u8 *)(o) + (off)))
#define U16(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define U32(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define S32(o, off) (*(int *)((u8 *)(o) + (off)))
#define PTR(o, off) PS2_LOADP(u8 *, ((u8 *)(o) + (off)))
#define PTR_SET(o, off, v) PS2_STOREP(u8 *, ((u8 *)(o) + (off)), v)

#pragma opt_unroll_loops on

/* A table file: a count, then the entries. */
typedef struct {
    SW2E_PFIELD(u32 *) data;
    SW2E_PFIELD(u32 *) entries;  /* data + 1 */
    u32 count;
    u8 pad[0x1B10 - 0xC];
    u32 timers[0x18][2];     /* +0x1B10 */
    int vars[0x10];          /* +0x1BD0 */
} ScTable;

extern ScTable g_005BA690;               /* LINKDATA entry 0x35 */
extern u32 g_005BA6A4[5];
extern u8 g_00693970[][0x88];            /* the officers' records (+0x80 flags) */
extern int g_00669F6C[4];                /* +0: the game mode (1: ?), inside the settings */
extern const char g_00424E40[];          /* "sc_ctrl.c" */


/* 0x00185CA0, 0x40 bytes, matching. The scenario's frame: func_00185390 in mode 1, else func_001854C0. */
void func_00185CA0(void)
{
    if (g_00669F6C[0] == 1)
        func_00185390();
    else
        func_001854C0();
}

/* 0x00185CE0, 0x8 bytes, matching. Nothing. */
void func_00185CE0(void)
{
}

/* 0x00185CF0, 0x20 bytes, matching. Frees the table. */
void func_00185CF0(void)
{
    func_00102EC0((unsigned char *)SW2E_PGET(u32 *, g_005BA690.data));
}

/* 0x00185D10, 0x5C bytes, matching. Loads the table (LINKDATA entry 0x35). */
void func_00185D10(void)
{
    SW2E_PSET(g_005BA690.data, func_001026D0(1, 0x35, 0, 1, 0, 0, g_00424E40, 0x782));
    g_005BA690.count = *SW2E_PGET(u32 *, g_005BA690.data);
    SW2E_PSET(g_005BA690.entries, SW2E_PGET(u32 *, g_005BA690.data) + 1);
}

/* 0x00185D70, 0x2C bytes, matching. Shuts the scenario control down. */
void func_00185D70(void)
{
    func_0023ED70();
    func_0019A790();
    func_00185CF0();
}

/* 0x00185DA0, 0x54 bytes, matching. Starts the scenario control. */
void func_00185DA0(void)
{
    func_00185D10();
    func_0019A7B0();
    func_0023ED90();
    g_005BA6A4[0] = 0;
    g_005BA6A4[1] = 0;
    g_005BA6A4[2] = 0;
    g_005BA6A4[3] = 0;
    g_005BA6A4[4] = 0;
}

/* 0x00185EC0, 0xC bytes, matching. Whether `id` is 0x1AF. */
int func_00185EC0(u32 id)
{
    return id == 0x1AF;
}

/* 0x00185ED0, 0x5C bytes, matching. The real officer of `id` (0x1AD / 0x1AE: the players' officers). */
u32 func_00185ED0(u32 id)
{
    if (id <= 0x1AC)
        return id;
    if (id == 0x1AD)
        return func_0035DC70(0) & 0xFFFF;
    if (id == 0x1AE)
        return func_0035DC70(1) & 0xFFFF;
    return id;
}

/* 0x00185E00, 0xC0 bytes, matching. The officer `id` stands for, if it is on the field (flag 1, none of
 * 0x8C40002; with `free`, not flags 0x30 either); 0x1AD for none. */
u32 func_00185E00(u32 id, int free)
{
    u32 f;
    int ok;

    id = func_00185ED0(id);
    if (func_00185EC0(id) != 0)
        return 0x1AD;
    ok = 0;
    f = U32(g_00693970[id], 0x80);
    if (f & 1)
        if ((f & 0x8C40002) ? 0 : 1)
            ok = 1;
    if (!ok)
        return 0x1AD;
    if (free != 0 && (f & 0x30))
        return 0x1AD;
    return id;
}

/* 0x00185F30, 0x80 bytes, matching. Marks command `a` done (flag 2) and applies its `a[5]` entries
 * (0x10 bytes each, from `c`) with `b[1]`. */
void func_00185F30(u8 *a, u8 *b, u8 *c, int x)
{
    u8 n;
    u32 v, i;

    a[0] |= 2;
    n = a[5];
    v = b[1];
    for (i = 0; i < n; i++, c += 0x10)
        func_0018A290((short int *)(c), v, x);
}

/* 0x00185FB0, 0x94 bytes, matching. Tests command `a`'s condition `b` (twice with `both`); marks it met
 * (flag 1). Whether it was. */
int func_00185FB0(u8 *a, u8 *b, int both)
{
    if (a[4] > 0) {
        if (both != 0) {
            func_0019A4F0(b, 1);
            if ((b[1] & 3) == 0)
                return 0;
        }
        func_0019A4F0(b, 0);
        if ((b[1] & 3) == 0)
            return 0;
    }
    a[0] |= 1;
    return 1;
}

/* The scenario's commands (0x005BA7CC): command i is at data + the offset at data + 0xC + 4i;
 * each has a list of conditions (0x12 bytes each, +1 its state) and entries. */
typedef struct {
    SW2E_PFIELD(u8 *) data;
    u32 count;
    u32 pad[2];
    SW2E_PFIELD(u8 **) conds;    /* +0x10 (a table of PS2 addresses) */
    SW2E_PFIELD(u8 **) entries;  /* +0x14 (a table of PS2 addresses) */
} ScCommands;

/* fields and table entries of the PS2 data (4-byte addresses on the PC too) */
#define SCC_DATA(t) SW2E_PGET(u8 *, (t)->data)
#define SCC_COND(t, i) PS2_LOADP(u8 *, (u8 *)SW2E_PGET(u8 **, (t)->conds) + (i) * 4)
#define SCC_ENTRY(t, i) PS2_LOADP(u8 *, (u8 *)SW2E_PGET(u8 **, (t)->entries) + (i) * 4)

extern ScCommands g_005BA7CC;

#define SC_CMD(i) (SCC_DATA(&g_005BA7CC) + *(u32 *)(SCC_DATA(&g_005BA7CC) + (i) * 4 + 0xC))

/* 0x00186050, 0x134 bytes, matching. Each frame (unless func_0032E7B0), the commands not yet met or done
 * and not of the second kind (+2) are tested; met ones run their entries (+3), or ask
 * func_00183410 first and are cleared if refused. */
void func_00186050(void)
{
    ScCommands *t;
    u32 n, i;

    if (func_0032E7B0() != 0)
        return;
    t = (void *)&g_005BA7CC;
    n = t->count;
    for (i = 0; i < n; i++) {
        u8 *c = SCC_DATA(t) + *(u32 *)(SCC_DATA(t) + i * 4 + 0xC);

        if ((c[0] & 3) == 0 && !(c[2] ? 1 : 0)) {
            u8 *cond = SCC_COND(t, i);

            if (func_00185FB0(c, cond, 1) != 0) {
                if (c[3] ? 1 : 0) {
                    func_00185F30(c, cond, SCC_ENTRY(t, i), 0);
                } else {
                    if (func_00183410(0, i, cond[1], c[1], 0) == 0)
                        c[0] &= ~3;
                }
            }
        }
    }
}

/* 0x00186190, 0xEC bytes, matching. Runs the commands of the second kind (+2) whose conditions are met
 * (func_0027DEA0 when there are none). */
void func_00186190(void)
{
    ScCommands *t = (void *)&g_005BA7CC;
    u32 n = t->count, i;

    if (n == 0) {
        func_0027DEA0(0, 2);
        return;
    }
    for (i = 0; i < n; i++) {
        u8 *c = SCC_DATA(t) + *(u32 *)(SCC_DATA(t) + i * 4 + 0xC);

        if (c[2] ? 1 : 0) {
            u8 *cond = SCC_COND(t, i);

            if (func_00185FB0(c, cond, 0) != 0)
                func_00185F30(c, cond, SCC_ENTRY(t, i), 1);
        }
    }
}

/* 0x00186280, 0xF8 bytes, matching. Restores the commands' states from a save (`p`); returns the end. */
u8 *func_00186280(u8 *p)
{
    ScCommands *t = (void *)&g_005BA7CC;
    u32 n = t->count, i, j;

    for (i = 0; i < n; i++) {
        u8 *cond = SCC_COND(t, i);
        u8 *c = SCC_DATA(t) + *(u32 *)(SCC_DATA(t) + i * 4 + 0xC);
        u32 m = c[4];

        c[0] = *p++;
        for (j = 0; j < m; j++) {
            cond[1] = *p++;
            cond += 0x12;
        }
    }
    return p;
}

/* 0x00186380, 0xF8 bytes, matching. Saves the commands' states into `p`; returns the end. */
u8 *func_00186380(u8 *p)
{
    ScCommands *t = (void *)&g_005BA7CC;
    u32 n = t->count, i, j;

    for (i = 0; i < n; i++) {
        u8 *cond = SCC_COND(t, i);
        u8 *c = SCC_DATA(t) + *(u32 *)(SCC_DATA(t) + i * 4 + 0xC);
        u32 m = c[4];

        *p++ = c[0];
        for (j = 0; j < m; j++) {
            *p++ = cond[1];
            cond += 0x12;
        }
    }
    return p;
}

/* 0x00186480, 0x24 bytes, matching. Whether bit 0 of `x` is clear. */
int func_00186480(int x)
{
    u8 b = x;

    switch (b & 1) {
    case 0:
        return 1;
    }
    return 0;
}

/* The game state object at 0x00693970 holds the 0x88-byte officer records (+0), 0x68-byte
 * base records (+0xE3E8, 0x47 of them?) and the battle officers (0xC0 each, +0x100C0). */
#define REC88(i) (g_00693970[0] + (i) * 0x88)
#define BASE68(v) (g_00693970[0] + 0xE3E8 + (v) * 0x68)

extern u8 g_006A3A30[][0xC0];            /* the battle officers (game state +0x100C0) */

void func_001EE3A0(u8 *o);
void func_001EE9C0(u8 *o, u8 a);
void func_002075A0(float yaw, u8 *r, float *out, int a);
void func_001EE3B0(u8 *o);

/* 0x001864B0, 0x2C8 bytes. Moves officer record `o` to `pos` facing `yaw` (wrapped to -pi..pi):
 * its map cells (5000 and 1000 units), its links reset; an officer on the field (flag 0x20000)
 * places its units, and their companions, around the point. `keep`: keep its state. */
void func_001864B0(float yaw, u8 *o, float *pos, int keep)
{
    float x, y, a;

    if (keep == 0) {
        if ((U32(o, 0x80) & 2) == 0) {
            if (U32(o, 0x80) & 0x40000)
                func_001EEBF0(PS2_ADDR(o));
            func_001F1910(o);
        } else {
            func_001EE3A0(o);
        }
    } else {
        func_001F1910(o);
    }
    x = pos[0];
    y = pos[1];
    *(float *)(o + 0x28) = pos[0];
    *(float *)(o + 0x2C) = pos[1];
    *(float *)(o + 0x30) = pos[0];
    *(float *)(o + 0x34) = pos[1];
    U8(o, 0x40) = (u8)((int)x / 5000);
    U8(o, 0x41) = (u8)((int)y / 5000);
    U8(o, 0x46) = (u8)((int)x / 1000);
    U8(o, 0x47) = (u8)((int)y / 1000);
    if (3.1415927f < yaw)
        a = yaw - 6.2831855f;
    else if (yaw <= -3.1415927f)
        a = yaw + 6.2831855f;
    else
        a = yaw;
    *(float *)(o + 0x20) = a;
    func_001EE9C0(o, U8(o, 0x7B));
    if (PTR(o, 0x18) != 0) {
        func_001ED160(PS2_ADDR(o), PS2_ADDR(PTR(o, 0x18)), 0);
        PTR_SET(o, 0x18, 0);
        U32(o, 0x84) |= 0x10;
    }
    PTR_SET(o, 0x1C, 0);
    U32(o, 0x84) |= 0x10;
    U8(o, 0x42) = 0;
    U8(o, 0x43) = 0;
    U8(o, 0x7A) = 0;
    if (U32(o, 0x80) & 0x20000) {
        u8 *r;

        for (r = g_006A3A30[U32(o, 0x14)]; r != 0; r = PTR(r, 4)) {
            u8 *u;
            float p[4];
            int k;

            func_00207260(r, (unsigned char *)(pos));
            u = PTR(r, 0x14);
            *(float *)(u + 0x238) = yaw;
            U8(u, 0x27C) &= ~1;
            *(float *)(u + 0x54) = yaw;
            for (k = 0; k < 4; k++)
                p[k] = *(float *)(r + 0x20 + k * 4);
            func_002075A0(yaw, r, p, 0);
            func_001660C0(u, p);
            if (PTR(r, 0xC) != 0)
                func_001660C0(PTR(PTR(r, 0xC), 0x14), p);
        }
    }
    func_001F1A30(o);
}

/* 0x00186780, 0xD0 bytes, matching. Command: send officer cmd[1] (if free and on the field) to its base
 * (cmd[0] = 0, a base under 0x47), else func_001EEC50. */
void func_00186780(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[1]);

    if (func_00185EC0(id) == 0) {
        u8 *o = REC88(id);
        u32 f = U32(o, 0x80);

        if ((f & 0x30) == 0 && (f & 0x840002) == 0) {
            f = U32(o, 0x10);
            if (cmd[0] == 0 && f < 0x47)
                func_001D4C20(BASE68(f), 1);
            else
                func_001EEC50(PS2_ADDR(o));
        }
    }
}

/* 0x001869F0, 0xD4 bytes, matching. Command: the reverse for officer cmd[1] (its base's func_001D4FB0,
 * else func_001D4C00 and func_001EE3B0). */
void func_001869F0(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[1]);

    if (func_00185EC0(id) == 0) {
        u8 *o = REC88(id);

        if ((U32(o, 0x80) & 0x30) == 0 && (U32(o, 0x80) & 0x840002) == 0) {
            u32 b = U32(o, 0x10);

            if (cmd[0] == 0 && b < 0x47) {
                func_001D4FB0(BASE68(b));
            } else {
                func_001D4C00(o);
                func_001EE3B0(o);
            }
        }
    }
}

extern u8 g_00669D70[];                  /* the scenario's event bits (in the settings) */


/* Whether officer record `o` of side `side` stands in the area of cells x0-x1, z0-z1. */
static inline int in_area(u8 *o, u16 side, int x0, int z0, int x1, int z1)
{
    u16 c;
    int x, z;

    if (side != U8(o, 0x79))
        return 0;
    c = U16(o, 0x40);
    x = ((u8 *)&c)[0];
    z = ((u8 *)&c)[1];
    return !(x < x0) && !(x1 < x) && !(z < z0) && !(z1 < z);
}

/* 0x00186850, 0x194 bytes. Command: the base 0x46 (when active) and the officer 0x1AC, if
 * their officer stands in the area cmd[1]-cmd[4] with side cmd[0], get func_001D4FB0 /
 * func_001EE3B0. */
void func_00186850(u16 *cmd)
{
    int x0 = (u8)cmd[1], z0 = (u8)cmd[2], x1 = (u8)cmd[3], z1 = (u8)cmd[4];
    u8 *b = BASE68(0x46), *o;
    u32 f;
    int ok;

    if (U32(b, 0x64) & 1) {
        o = PTR(b, 0);
        f = U32(o, 0x80);
        ok = 0;
        if ((f & 1) && ((f & 0x8C40002) != 0) ^ 1)
            ok = 1;
        if (ok && in_area(o, cmd[0], x0, z0, x1, z1))
            func_001D4FB0(b);
    }
    o = REC88(0x1AC);
    f = U32(o, 0x80);
    ok = 0;
    if ((f & 1) && ((f & 0x8C40002) != 0) ^ 1)
        ok = 1;
    if (ok && in_area(o, cmd[0], x0, z0, x1, z1))
        func_001EE3B0(o);
}

/* 0x00186AD0, 0x1AC bytes. The same with func_001D5060 / func_001EE570, not for officers
 * with flag 0x8000. */
void func_00186AD0(u16 *cmd)
{
    int x0 = (u8)cmd[1], z0 = (u8)cmd[2], x1 = (u8)cmd[3], z1 = (u8)cmd[4];
    u8 *b = BASE68(0x46), *o;
    u32 f;
    int ok;

    if (U32(b, 0x64) & 1) {
        o = PTR(b, 0);
        f = U32(o, 0x80);
        ok = 0;
        if ((f & 1) && ((f & 0x8C40002) != 0) ^ 1)
            ok = 1;
        if (ok && cmd[0] == U8(o, 0x79) && (f & 0x8000) == 0
            && in_area(o, cmd[0], x0, z0, x1, z1))
            func_001D5060(b);
    }
    o = REC88(0x1AC);
    f = U32(o, 0x80);
    ok = 0;
    if ((f & 1) && ((f & 0x8C40002) != 0) ^ 1)
        ok = 1;
    if (ok && cmd[0] == U8(o, 0x79) && (f & 0x8000) == 0 && in_area(o, cmd[0], x0, z0, x1, z1))
        func_001EE570(PS2_ADDR(o));
}

/* 0x00186C80, 0xD0 bytes, matching. Command: officer cmd[1]'s base (cmd[0] = 0) gets func_001D5060,
 * else the officer func_001EE570. */
void func_00186C80(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[1]);

    if (func_00185EC0(id) == 0) {
        u8 *o = REC88(id);
        u32 f = U32(o, 0x80);

        if ((f & 0x30) == 0 && (f & 0x840002) == 0) {
            if (cmd[0] == 0 && U32(o, 0x10) < 0x47)
                func_001D5060(BASE68(U32(o, 0x10)));
            else
                func_001EE570(PS2_ADDR(o));
        }
    }
}

/* 0x00186D50, 0xCC bytes, matching. Command: officer cmd[0] (not beaten or away) gets its troops back:
 * +0x52 = +0x4E, at most +0x50; +0x74 cleared. */
void func_00186D50(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[0]);

    if (func_00185EC0(id) == 0) {
        u8 *o = REC88(id);

        if ((U32(o, 0x80) & 6) == 0 && (U32(o, 0x80) & 0x30) == 0) {
            short v, m, w;

            U8(o, 0x74) = 0;
            v = *(short *)(o + 0x4E);
            m = *(short *)(o + 0x50);
            w = m < v ? m : v;
            *(short *)(o + 0x52) = w > 0 ? (m < v ? m : v) : 0;
        }
    }
}

/* 0x00186E20, 0x98 bytes, matching. Command: sets (cmd[1]) or clears event bit cmd[0]. */
void func_00186E20(u16 *cmd)
{
    int k = cmd[0];

    if (cmd[1] != 0)
        g_00669D70[k >> 3] |= 1 << (k % 8);
    else
        g_00669D70[k >> 3] &= ~(u8)(1 << (k % 8));
}

/* 0x00186EC0, 0x154 bytes, matching. Command: changes value cmd[2] (0, 1, 2) by cmd[3] for officer
 * cmd[1]'s base (cmd[0] = 0) or the officer itself. */
void func_00186EC0(short *cmd)
{
    u32 id = func_00185ED0((u16)cmd[1]);

    if (func_00185EC0(id) == 0) {
        u8 *o = REC88(id);

        if ((U32(o, 0x80) & 0x30) == 0) {
            if ((u16)cmd[0] == 0 && U32(o, 0x10) < 0x47) {
                u8 *b = BASE68(U32(o, 0x10));

                switch ((u16)cmd[2]) {
                case 0:
                    func_001D4EA0(b, cmd[3]);
                    break;
                case 1:
                    func_001D4E40(b, cmd[3]);
                    break;
                case 2:
                    func_001D4DE0(b, cmd[3]);
                    break;
                }
                return;
            } else {
                switch ((u16)cmd[2]) {
                case 0:
                    func_001EEEE0(o, cmd[3]);
                    break;
                case 1:
                    func_001EEDE0(PS2_ADDR(o), cmd[3]);
                    break;
                case 2:
                    func_001EECE0(PS2_ADDR(o), cmd[3]);
                    break;
                }
            }
        }
    }
}

/* 0x00187020, 0x8 bytes, matching. Nothing. */
void func_00187020(void)
{
}

extern u8 g_005BD740[];                  /* scenario switches 0, 5, 9 (+0, +1, +2), 4 (+4) */
extern u8 g_00669FA9[0x10];              /* in the settings: switches 2, 3 (+0, +1), 6-8 (+8-+0xA) */
extern u8 g_0073DCA3[], g_0073DF33[];    /* the two players' records (bit 2: no camera follow) */
extern u32 g_00669F60[4];                /* +0: the battle flags */
extern float g_00424EE0[];               /* the eight facing angles */

void func_001EE3B0(u8 *o);

/* A flag byte written as one-bit fields (LSB first). */
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} ScBits;

/* 0x00187030, 0x12C bytes, matching. Command: sets scenario switch cmd[0] to (cmd[1] == 1); switch 1 is
 * the players' camera follow (not with battle flag 0x10). */
void func_00187030(u16 *cmd)
{
    int on = cmd[1] == 1;

    switch (cmd[0]) {
    case 0:
        g_005BD740[0] = on != 0;
        break;
    case 1:
        if ((g_00669F60[0] & 0x10) == 0) {
            ((ScBits *)g_0073DCA3)->b2 = (((on != 0) ^ 1) != 0) ^ 1;
            ((ScBits *)g_0073DF33)->b2 = (((on != 0) ^ 1) != 0) ^ 1;
        }
        break;
    case 2:
        g_00669FA9[0] = on != 0;
        break;
    case 3:
        g_00669FA9[1] = on != 0;
        break;
    case 4:
        g_005BD740[4] = on != 0;
        break;
    case 5:
        g_005BD740[1] = on != 0;
        break;
    case 6:
        g_00669FA9[8] = on != 0;
        break;
    case 7:
        g_00669FA9[9] = on != 0;
        break;
    case 8:
        g_00669FA9[0xA] = on != 0;
        break;
    case 9:
        g_005BD740[2] = on != 0;
        break;
    }
}

/* 0x00187160, 0x68 bytes, matching. Command: by cmd[2], func_00186780, func_001869F0 or func_00186C80. */
void func_00187160(u16 *cmd)
{
    switch (cmd[2]) {
    case 0:
        func_00186C80(cmd);
        break;
    case 1:
        func_001869F0(cmd);
        break;
    case 2:
        func_00186780(cmd);
        break;
    default:
        return;
    }
}

/* 0x001871D0, 0x234 bytes. Command: puts officer cmd[1] (on the field; with `any`, even away)
 * in cell (cmd[2], cmd[3]) facing angle cmd[4]; for a base command (cmd[0] = 0) its 12
 * garrison officers go to their places around it (func_0019A800), or leave when there is
 * none. */
void func_001871D0(short *cmd, int any)
{
    u32 id = func_00185ED0((u16)cmd[1]);
    float pos[2], yaw, x, z;
    u8 *o, *b;
    u32 k;

    if (func_00185EC0(id) != 0)
        return;
    o = REC88(id);
    if ((U32(o, 0x80) & 1) == 0 || (any == 0 && (U32(o, 0x80) & 0x30)))
        return;
    pos[0] = (float)(int)*(u8 *)&cmd[2] * 1000.0f + 500.0f;
    pos[1] = (float)(int)*(u8 *)&cmd[3] * 1000.0f + 500.0f;
    yaw = g_00424EE0[(u16)cmd[4]];
    func_001864B0(yaw, o, pos, 0);
    if (cmd[0] != 0 || U32(o, 0x10) >= 0x47)
        return;
    x = pos[0] / 100.0f;
    b = BASE68(U32(o, 0x10));
    z = pos[1] / 100.0f;
    for (k = 0; k < 0xC; k++, b += 4) {
        u8 *g = PTR(b, 4);

        if (g != 0) {
            short out[4];

            if (func_0019A800((unsigned char *)(out), k, (int)x, (int)z) == 0) {
                func_001D4C00(g);
                func_001EE3B0(g);
            } else {
                pos[0] = (float)out[1] * 100.0f;
                pos[1] = (float)out[2] * 100.0f;
                func_001864B0(yaw, g, pos, 0);
            }
        }
    }
}

/* 0x00187410, 0xD0 bytes, matching. Command: officer cmd[1] (not away) leaves its base (cmd[0] = 0) or
 * the map (func_001EEBF0); a beaten one gets func_001EE3A0. */
void func_00187410(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[1]);

    if (func_00185EC0(id) == 0) {
        u8 *o = REC88(id);
        u32 f = U32(o, 0x80);

        if ((f & 0x30) == 0) {
            if (f & 2) {
                func_001EE3A0(o);
            } else {
                if (cmd[0] == 0)
                    func_001D4C20(BASE68(U32(o, 0x10)), 0);
                else
                    func_001EEBF0(PS2_ADDR(o));
            }
        }
    }
}

/* The scenario's message window (0x005BC3A0) and its text (0x005BBF20). */
extern u8 g_005BC3A0[];
extern char g_005BBF20[];
extern char *g_005BC260[];               /* texts by index */
extern u32 g_005BC020, g_005BC028;       /* window kinds */
extern u32 g_005BC02C, g_005BC030, g_005BC034, g_005BC038, g_005BC03C, g_005BC048, g_005BC04C;
extern u32 g_005BC064;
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
extern u32 g_005BD728, g_005BD72C;
#else
extern u32 g_005BD728[], g_005BD72C[];
#define g_005BD728 (g_005BD728[0])
#define g_005BD72C (g_005BD72C[0])
#endif
#ifdef SW2E_PC
extern ps2ptr g_005BA6A0_a;                   /* officer table (0x2C bytes each, +6 a portrait?) */
#define g_005BA6A0 ((u8 *)PS2_PTR(g_005BA6A0_a))
#define g_005BA6A0_SET(v) (g_005BA6A0_a = PS2_ADDR(v))
#else
extern u8 *g_005BA6A0[];
#define g_005BA6A0 (g_005BA6A0[0])
#define g_005BA6A0_a (*(ps2ptr *)&g_005BA6A0)
#define g_005BA6A0_SET(v) (g_005BA6A0 = (v))
#endif
extern u8 g_00669DB0[0x10];              /* in the settings: +0 bit 5 a display flag */
extern u32 g_00669DE8[][0x12];           /* per player settings (+0: the player's officer list) */

void func_002D6FA0(u8 *who, u8 *pos, int a);
void func_0022F4B0(char *to, u32 text);
void func_001204B0(char *to, const char *format, ...);   /* sprintf */
void func_00120928(char *to, const char *from);         /* strcpy */
void func_0018AEB0(u8 a, int b, int c, char *text);
void func_0018ADA0(u8 a, int b);
void func_0018AE70(u8 a, char *text);
void func_0022F450(char *to, u32 text);

/* An officer's record for scenario id `id`, the player's own officer for the player ids. */
static inline u8 *sc_officer(u32 id, int player)
{
    id = func_00185ED0(id);
    if (func_00185EC0(id) != 0)
        id = func_0035DC70(func_00186480(player)) & 0xFFFF;
    return REC88(id);
}

/* 0x001874E0, 0x10C bytes, matching. Command: a speech bubble (text cmd[0] + 1) over officer cmd[1]
 * (unless the display flag 0x20 of the settings is set, for cmd[2] other than 1). */
void func_001874E0(u16 *cmd, int player)
{
    u32 id;
    u8 *o;

    if (((struct { u8 f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1; } *)g_00669DB0)->f5
        && cmd[2] != 1)
        return;
    id = func_00185ED0(cmd[1]);
    if (func_00185EC0(id) != 0) {
        o = REC88(func_0035DC70(func_00186480(player)) & 0xFFFF);
    } else {
        o = REC88(id);
        if ((U32(o, 0x80) & 1) == 0)
            return;
    }
    {
        u8 *p = PTR(o, 8);

        func_002D6FA0(p, (U32(o, 0x80) & 0x20000) ? o + 0x30 : o + 0x28, cmd[0] + 1);
    }
    g_005BC3A0[0] |= 0x10;
}

/* The text of message `t` with the name `name` and the extra text `extra` by form `f`. */
static inline void sc_format(char *t, char *name, char *extra, short f)
{
    if (f == 4)
        func_001204B0(g_005BBF20, t, extra, name);
    else if (f == 3)
        func_001204B0(g_005BBF20, t, name, extra);
    else if (f == 2)
        func_001204B0(g_005BBF20, t, extra);
    else if (f == 1)
        func_001204B0(g_005BBF20, t, name);
    else
        func_00120928(g_005BBF20, t);
}

/* Opens the message window for `cmd`: with a speaker (+2: 0 a fixed one, 1 or 2 by name). */
static inline void sc_open(u8 *cmd)
{
    u32 kind;

    if (*(short *)(cmd + 2) == 0) {
        func_0018AEB0(cmd[0], 0, 2, g_005BBF20);
        kind = 5;
    } else {
        func_0018ADA0(cmd[0], *(short *)(cmd + 2) == 1);
        kind = *(short *)(cmd + 2) == 1 ? 6 : 2;
    }
    func_0022EF90(g_005BC3A0, kind, 2);
}

/* 0x001875F0, 0x1F0 bytes. Command: a message (text +4) naming officer +6, with extra text
 * +8, by form +0xA. */
void func_001875F0(u8 *cmd)
{
    char t[0x100], name[0x100];
    char *extra;
    u16 *r;

    func_0022F4B0(t, *(u16 *)(cmd + 4));
    g_005BC064 = 2;
    extra = g_005BC260[*(u16 *)(cmd + 8)];
    r = (u16 *)PTR(sc_officer(*(u16 *)(cmd + 6), 0), 8);
    func_0019B170(name, r[0], r[1]);
    sc_format(t, name, extra, *(short *)(cmd + 0xA));
    sc_open(cmd);
}

/* 0x001877E0, 0x138 bytes, matching. Command: a plain message (text +6, the next one for the players'
 * officer 0xD with form 1); speaker kind 3 shows it in the window of +0. */
#ifdef SW2E_PC
#define MSGWIN_877E0 ((u8 *)PS2_PTR(0x005BBF18))
#else
typedef struct { u8 b[0x150]; } MsgWin_877E0;
extern MsgWin_877E0 g_005BBF18_obj;     /* the message window object 0x005BBF18 */
#define MSGWIN_877E0 ((void *)&g_005BBF18_obj)
#endif
void func_001877E0(u8 *cmd)
{
    char t[0x100];
    u8 *w = MSGWIN_877E0;
    char *text = (char *)(w + 8);
    int k;

    if (*(u16 *)(cmd + 0xA) == 1 && (U8(g_005BD724, 5) ? 1 : 0) != 0
        && (g_00669DE8[0][0] == 0xD || g_00669DE8[1][0] == 0xD))
        *(u16 *)(cmd + 6) += 1;
    if (*(u16 *)(cmd + 2) == 3) {
        func_0022F4B0(t, *(u16 *)(cmd + 6));
        func_0018AE70(cmd[0], t);
        return;
    }
    func_0022F4B0(text, *(u16 *)(cmd + 6));
    *(u32 *)(w + 0x14C) = 2;
    if (*(u16 *)(cmd + 2) == 0) {
        func_0018AEB0((u32)cmd[0], cmd[4], cmd[8], text);
        k = 5;
    } else {
        func_0018ADA0(cmd[0], *(u16 *)(cmd + 2) == 1);
        k = *(u16 *)(cmd + 2) == 1 ? 6 : 2;
    }
    func_0022EF90(g_005BC3A0, k, 2);
}

/* 0x00187920, 0x148 bytes, matching. Command: an officer's introduction (officer cmd[0]: 0x25 becomes
 * 0xF for the players' officer 0xD; text cmd[1]) for a special officer, or one on the field. */
void func_00187920(u16 *cmd)
{
    u32 id = cmd[0];
    u8 *o;

    if (id == 0x25 && cmd[2] == 0
        && (g_00669DE8[0][0] == 0xD || ((g_00669F60[0] & 2) && g_00669DE8[1][0] == 0xD)))
        id = 0xF;
    o = func_0034B0D0(id);
    if (id > 0x1A3 || cmd[5] != 0 || o != 0) {
        u8 *w = MSGWIN_877E0;
        u32 v;

        func_0022F450((char *)(w + 8), cmd[1]);
        *(u32 *)(w + 0x114) = id;
        *(u32 *)(w + 0x14C) = 1;
        *(u32 *)(w + 0x11C) = U8(g_005BA6A0 + id * 0x2C, 6);
        *(u32 *)(w + 0x120) = cmd[3];
        *(u32 *)(w + 0x124) = cmd[4] == 1;
        v = 1;
        if (cmd[2] == 0)
            v = 0;
        *(u32 *)(w + 0x118) = v;
        if (o != 0)
            *(u32 *)(w + 0x130) = U8(o, 0x79);
        func_0022EF90(g_005BC3A0, *(u32 *)(w + 0x110), 1);
    }
}

/* 0x00187A70, 0x21C bytes. Command: a message in the large window (text cmd[0], the next for
 * the players' officer 0xD with cmd[4] = 1) naming officer cmd[1], extra text cmd[2], form
 * cmd[3]. */
void func_00187A70(short *cmd, int player)
{
    char t[0x100], name[0x100];
    u16 *r;
    u16 k = cmd[0];

    if (cmd[4] == 1 && U8(g_005BD724, 5) != 0
        && (g_00669DE8[0][0] == 0xD || g_00669DE8[1][0] == 0xD))
        k = k + 1;
    func_0022F4B0(t, k);
    r = (u16 *)PTR(sc_officer((u16)cmd[1], player), 8);
    if (r == 0)
        return;
    func_0019B170(name, r[0], r[1]);
    if (cmd[3] == 4)
        func_001204B0(g_005BBF20, t, g_005BC260[(u16)cmd[2]], name);
    else if (cmd[3] == 3 || cmd[3] == 1)
        func_001204B0(g_005BBF20, t, name);   /* form 3 passes no extra text, as in the original */
    else if (cmd[3] == 2)
        func_001204B0(g_005BBF20, t, g_005BC260[(u16)cmd[2]]);
    else
        func_00120928(g_005BBF20, t);
    g_005BC064 = 0;
    g_005BC04C = 0;
    func_002C4AE0((unsigned int *)((u8 *)&g_005BD728), PS2_ADDR(g_005BBF20));
    g_005BD72C = 0;
    g_005BD728 = 0;
    func_0022EF90(g_005BC3A0, g_005BC020, 0);
}

/* The scenario's integer variables (the scenario object's +0x1BD0; the same table as the
 * texts by index). */
#define SC_VAR(i) (*(int *)((u8 *)&g_005BA690 + (i) * 4 + 0x1BD0))

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)

extern u32 g_005BD73C[];
extern u8 g_00669D60[];                  /* the settings (per player 0x48 bytes from +0x88) */

void func_0017DE50(void);

/* 0x00188C00, 0x7C bytes, matching. Command: variable cmd[3] = cmd[0] + or x (cmd[2] 0 / 1) cmd[1]. */
void func_00188C00(u16 *cmd)
{
    int a = SC_VAR(cmd[0]), b = SC_VAR(cmd[1]), r;

    switch (cmd[2]) {
    case 0:
        r = a + b;
        break;
    case 1:
        r = a * b;
        break;
    default:
        return;
    }
    SC_VAR(cmd[3]) = r;
}

/* 0x00188C80, 0x8C bytes, matching. Command: variable cmd[0] = a random number between cmd[1] and cmd[2]. */
void func_00188C80(u16 *cmd)
{
    short a = cmd[1], b = cmd[2];
    int lo, n;

    if (b <= a) {
        n = a - b + 1;
        lo = b;
    } else {
        n = b - a + 1;
        lo = a;
    }
    if (n != 0)
        n = (RANDOM() & 0xFFFF) % n;
    else
        n = 0;
    SC_VAR(cmd[0]) = lo + n;
}

/* 0x00188D10, 0x3C bytes, matching. Command: variable cmd[0] = player cmd[1]'s setting value. */
void func_00188D10(u16 *cmd)
{
    SC_VAR(cmd[0]) = *(short *)(g_00669D60 + cmd[1] * 0x48 + 0x8C);
}

/* 0x00188D50, 0x7C bytes, matching. Command: plays music cmd[0] (not in battle state 0x4000000, nor
 * while the music players are in state 0x16); kept as the scenario's music. */
void func_00188D50(u16 *cmd)
{
    if (g_00669F60[0] & 0x4000000)
        return;
    if (func_0017E0A0() != 0x16 && func_0017E0B0() != 0x16) {
        func_0017DE50();
        func_0017DE70(cmd[0]);
    }
    (*g_005BD73C) = cmd[0];
}

/* 0x00188DD0, 0xBC bytes, matching. Command: marks an area (cells cmd[3]-cmd[4] to cmd[5]-cmd[6]) on the
 * map: kinds 1-3 with colour cmd[1] (bit `kind`), kind 0 the flag 0x8000 (on with cmd[2]). */
void func_00188DD0(u16 *cmd)
{
    u8 a[2], b[2];
    int on;
    int k, c;

    a[0] = (u8)cmd[3];
    a[1] = (u8)cmd[4];
    b[0] = (u8)cmd[5];
    b[1] = (u8)cmd[6];
    on = cmd[2] == 1;
    switch (cmd[0]) {
    case 0:
        func_001906B0(a, b, 0x8000, on);
        break;
    case 1:
    case 2:
    case 3:
        c = (u8)cmd[1];
        k = cmd[0];
        if (k < 0 || k >= 8)
            k = 8;
        func_00190860(a, b, c, 1 << k, on);
        break;
    }
}

/* A strength scaled from one unit kind's factor to another's, between 1 and 1000. */
static inline short scale_stat(short v, float from, float to)
{
    short s = (short)(int)(to * ((float)(int)v / from));

    if (s > 1000)
        s = 1000;
    if (s < 2)
        s = 1;
    return s;
}

/* 0x00188E90, 0x1EC bytes. Command: officer cmd[0] (free) changes its troop kind (+0x7E) to
 * cmd[1]; in battle its two strengths are scaled to the new kind and its unit told. */
void func_00188E90(u16 *cmd)
{
    u32 id = func_00185E00(cmd[0], 1);
    u8 *o, old, nw;

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    old = U8(o, 0x7E);
    U8(o, 0x7E) = (u8)cmd[1];
    nw = U8(o, 0x7E);
    if (U32(o, 0x80) & 0x20000) {
        float a, b;
        u8 *bo;

        func_001F11E0(old, &a);
        func_001F11E0(nw, &b);
        bo = g_006A3A30[U32(o, 0x14)];
        if (U32(bo, 0xB8) & 0x80) {
            *(short *)(bo + 0x8A) = scale_stat(*(short *)(bo + 0x8A), a, b);
            *(short *)(bo + 0x8C) = scale_stat(*(short *)(bo + 0x8C), a, b);
            func_00253B50(PTR(bo, 0x14), nw);
        }
    }
}

void func_0018ACA0(u8 *cell);
void func_0018AD30(int id);

/* 0x00189080, 0xD0 bytes. Command: officer cmd[1]'s base (cmd[0] = 0) gets value cmd[2]
 * (func_001D4D90), else the officer's +0x24 becomes cmd[2] kept between 1 and 20. */
void func_00189080(short *cmd)
{
    u32 id = func_00185E00((u16)cmd[1], 1);
    u8 *o;

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    if (cmd[0] == 0 && U32(o, 0x10) < 0x47) {
        func_001D4D90((float)cmd[2], BASE68(U32(o, 0x10)));
    } else {
        float v = (float)cmd[2];

        v = v < 20.0f ? v : 20.0f;
        *(float *)(o + 0x24) = 1.0f < v ? v : 1.0f;
    }
}

/* 0x00189150, 0xB8 bytes, matching. Command: value cmd[2] for officer cmd[1]'s base (func_001D4CA0) or
 * the officer (func_001EF190, with cmd[3] and cmd[4]). */
void func_00189150(short *cmd)
{
    u16 *c = (u16 *)cmd;
    u32 id = func_00185E00(c[1], 1);
    u8 *o;
    int a, b;

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    a = c[3] == 1;
    b = c[4] == 1;
    if (c[0] == 0 && U32(o, 0x10) < 0x47)
        func_001D4CA0(BASE68(U32(o, 0x10)), cmd[2], a, b);
    else
        func_001EF190(o, cmd[2], a, b);
}

/* 0x00189210, 0x104 bytes, matching. Command: officer cmd[0] (on the field, not beaten nor away) gets
 * cmd[1] (on with cmd[2]) for its base (cmd[3] = 0) or itself. */
void func_00189210(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[0]);
    u8 *o;
    u32 f;

    if (func_00185EC0(id) != 0)
        return;
    o = REC88(id);
    f = U32(o, 0x80);
    if ((f & 1) && (f & 2) == 0) {
        if (f & 4)
            return;
    } else
        return;
    if ((f & 0x30) == 0) {
        if (cmd[3] == 0 && U32(o, 0x10) < 0x47)
            func_001D4D20(BASE68(U32(o, 0x10)), cmd[1], cmd[2] == 1);
        else
            func_001EC900(o, cmd[1], cmd[2] == 1);
        return;
    }
}

/* 0x00189320, 0xC0 bytes, matching. Command: officer cmd[0] (on the field) gets byte cmd[1] for its base
 * (func_001D50C0) or itself (func_001EE6B0). */
void func_00189320(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[0]);
    u8 *o;

    if (func_00185EC0(id) != 0)
        return;
    o = REC88(id);
    if ((U32(o, 0x80) & 1) && (U32(o, 0x80) & 0x30) == 0) {
        if (U32(o, 0x10) < 0x47)
            func_001D50C0(BASE68(U32(o, 0x10)), *(u8 *)&cmd[1]);
        else
            func_001EE6B0(PS2_ADDR(o), *(u8 *)&cmd[1]);
    }
}

/* 0x001893E0, 0xC0 bytes, matching. The same with func_001D5120 / func_001EE750. */
void func_001893E0(u16 *cmd)
{
    u32 id = func_00185ED0(cmd[0]);
    u8 *o;

    if (func_00185EC0(id) != 0)
        return;
    o = REC88(id);
    if ((U32(o, 0x80) & 1) && (U32(o, 0x80) & 0x30) == 0) {
        if (U32(o, 0x10) < 0x47)
            func_001D5120(BASE68(U32(o, 0x10)), *(u8 *)&cmd[1]);
        else
            func_001EE750(PS2_ADDR(o), *(u8 *)&cmd[1]);
    }
}

/* 0x001894A0, 0x38 bytes, matching. Command: command cmd[0] (from the first of this group, +8) may be
 * met again. */
void func_001894A0(u16 *cmd)
{
    ScCommands *t = (void *)&g_005BA7CC;
    u8 *c = SCC_DATA(t) + *(u32 *)(SCC_DATA(t) + (cmd[0] + t->pad[0]) * 4 + 0xC);

    c[0] &= ~3;
}

/* 0x001894E0, 0x108 bytes, matching. Command: one of two rates (cmd[1]) of officer cmd[2]'s base, or of
 * the officer itself (+0x58 / +0x5C), becomes cmd[3] percent. */
void func_001894E0(u16 *cmd)
{
    u32 id = func_00185E00(cmd[2], 1);
    u8 *o;

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    if (cmd[0] == 0 && U32(o, 0x10) < 0x47) {
        u8 *b = BASE68(U32(o, 0x10));

        if (cmd[1] == 0)
            func_001D51F0(b, (short)cmd[3]);
        else
            func_001D51A0(b, (short)cmd[3]);
        return;
    } else if (cmd[1] == 0) {
        *(float *)(o + 0x58) = (float)(short)cmd[3] * 0.01f;
    } else {
        *(float *)(o + 0x5C) = (float)(short)cmd[3] * 0.01f;
    }
}

/* 0x001895F0, 0x2C bytes, matching. Command: func_0018ACA0 on cell (cmd[0], cmd[1]). */
void func_001895F0(u16 *cmd)
{
    u8 c[2];

    c[0] = (u8)cmd[0];
    c[1] = (u8)cmd[1];
    func_0018ACA0(c);
}

/* 0x00189620, 0xB4 bytes, matching. Command: func_0018AD30 for officer cmd[0] if it is on the field
 * (the player's own for the player ids). */
void func_00189620(u16 *cmd, int player)
{
    u32 id = func_00185ED0(cmd[0]);

    if (func_00185EC0(id) != 0) {
        id = func_0035DC70(func_00186480(player)) & 0xFFFF;
    } else {
        u32 f;
        int ok;

        ok = 0;
        f = U32(g_00693970[id], 0x80);

        if (f & 1)
            if ((f & 0x8C40002) ? 0 : 1)
                ok = 1;
        if (!ok)
            return;
    }
    func_0018AD30(id);
}

/* 0x001896E0, 0x74 bytes, matching. Command: the point of cell (cmd[0], cmd[2] bytes) for
 * func_00183670, kept at 0x005BD728. */
void func_001896E0(u8 *cmd)
{
    struct { float x, y; } __attribute__((aligned(8))) p;

    int a = cmd[0], b = cmd[2];

    p.x = (float)a * 1000.0f + 500.0f;
    p.y = (float)b * 1000.0f + 500.0f;
    func_00183670(PS2_ADDR(&p));
    *(__typeof__(p) *)&g_005BD728 = p;
}

extern u32 g_005BC1A0[][2];              /* scenario timers (the scenario object's +0x1B10) */
#define SC_TIMER(k) (g_005BA690.timers[k])

u8 *func_001EE150(u8 *o);

/* Whether a record is on the field: flag 1 and none of 0x8C40002. */
static inline int on_field(u32 f)
{
    return (f & 1) && (f & 0x8C40002) == 0;
}

/* 0x00189760, 0x158 bytes. Command: the point of officer cmd[0] (beaten ones too with
 * cmd[1] = 1) for func_00183670, kept at 0x005BD728; (-1, -1) for a hidden officer. */
void func_00189760(u16 *cmd, int player)
{
    u32 id = func_00185ED0(cmd[0]);
    u8 *o;
    float p[2];

    if (func_00185EC0(id) == 0) {
        u32 f;

        o = REC88(id);
        f = U32(o, 0x80);
        if (cmd[1] == 1) {
            if ((f & 1) == 0)
                return;
            if ((f & 0x8C40002) && (f & 2) == 0)
                return;
        } else if ((f & 1) == 0 || (f & 0x8C40002)) {
            return;
        }
    } else {
        o = func_0035DCD0(func_00186480(player));
    }
    if ((U32(o, 0x84) & 0x8000) == 0) {
        float *q = (U32(o, 0x80) & 0x20000) ? (float *)(o + 0x30) : (float *)(o + 0x28);

        p[0] = q[0];
        p[1] = q[1];
        func_00183670(PS2_ADDR(p));
    } else {
        p[0] = -1.0f;
        p[1] = -1.0f;
    }
    ((float *)&g_005BD728)[0] = p[0];
    ((float *)&g_005BD728)[1] = p[1];
}

/* 0x001898C0, 0x19C bytes, matching. Command: officer cmd[1] (free) or its base gets a destination cell
 * (cmd[2], cmd[3]: a map cell, or with `fine` a 1000-unit cell). */
void func_001898C0(short *cmd, int fine)
{
    u32 id = func_00185E00(((u16 *)cmd)[1], 1);
    u8 d[4], c[4];
    struct { float x, z; } __attribute__((aligned(8))) pos;
    u8 *o;

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    if (fine != 0) {
        d[0] = ((u16 *)cmd)[2];
        d[1] = ((u16 *)cmd)[3];
        c[0] = (int)d[0] / 5;
        c[1] = (int)d[1] / 5;
    } else {
        c[0] = ((u16 *)cmd)[2];
        c[1] = ((u16 *)cmd)[3];
        func_001F1640(c, (short int *)d);
    }
    pos.x = (float)(int)d[0] * 1000.0f + 500.0f;
    pos.z = (float)(int)d[1] * 1000.0f + 500.0f;
    if (((u16 *)cmd)[0] == 0 && U32(o, 0x10) < 0x47) {
        func_001D4F00(BASE68(U32(o, 0x10)), (const long long unsigned int *)&pos, (const short unsigned int *)c);
    } else {
        *(__typeof__(pos) *)(o + 0x38) = pos;
        U32(o, 0x84) |= 0x10;
        *(u16 *)(o + 0x44) = *(u16 *)c;
    }
}

/* 0x00189A60, 0x16C bytes, matching. Command: officer cmd[1] (free) or its base targets officer cmd[2]
 * (on the field; one that is away targets func_001EE150's). */
void func_00189A60(short *cmd, int player)
{
    u8 *target;
    u8 *o;
    u32 t;
    u32 id = func_00185E00((u16)cmd[1], 1);

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    t = func_00185ED0((u16)cmd[2]);
    if (func_00185EC0(t) != 0) {
        target = func_0035DCD0(func_00186480(player));
    } else {
        u8 *r = REC88(t);
        u32 f;
        int ok = 0;

        target = r;
        f = U32(r, 0x80);
        if (f & 1)
            if ((f & 0x8C40002) ? 0 : 1)
                ok = 1;
        if (!ok)
            return;
        if (f & 0x30)
            target = func_001EE150(target);
    }
    if ((u16)cmd[0] == 0 && U32(o, 0x10) < 0x47) {
        func_001D4F60(BASE68(U32(o, 0x10)), PS2_ADDR(target));
    } else {
        PTR_SET(o, 0x1C, target);
        U32(o, 0x84) |= 0x10;
    }
}

/* 0x00189BD0, 0xA0 bytes, matching. Command: byte cmd[2] for officer cmd[1]'s base (func_001D5240) or the
 * officer (func_001EE9C0). */
void func_00189BD0(u16 *cmd)
{
    u32 id = func_00185E00(cmd[1], 1);
    u8 *o;

    if (id >= 0x1AD)
        return;
    o = REC88(id);
    if (cmd[0] == 0 && U32(o, 0x10) < 0x47)
        func_001D5240(BASE68(U32(o, 0x10)), (u8)cmd[2]);
    else
        func_001EE9C0(o, (u8)cmd[2]);
}

/* 0x00189C70, 0x88 bytes, matching. Command: func_0033BDC0 with cmd[1] for officer cmd[0]'s base. */
void func_00189C70(u16 *cmd)
{
    u32 id = func_00185E00(cmd[0], 1);

    if (id < 0x1AD && U32(REC88(id), 0x10) < 0x47)
        func_0033BDC0((void *)BASE68(U32(REC88(id), 0x10)), (short)cmd[1]);
}

/* 0x00189D00, 0x28 bytes, matching. Command: func_0033BE80(cmd[0], cmd[1], 0). */
void func_00189D00(u16 *cmd)
{
    func_0033BE80(cmd[0], (short)cmd[1], 0);
}

/* 0x00189D30, 0xA4 bytes, matching. Command (unless func_0032E7B0): an effect on cell (cmd[0], cmd[1])
 * for 2 x cmd[2] frames: kinds 0-3 (func_0018F890), 4 / 5 (func_0018FC00 off / on). */
void func_00189D30(u16 *cmd)
{
    u8 c[2];
    int k;
    int n;
#ifndef SW2E_PC
    int func_0018F890(unsigned char *, int, unsigned char);   /* seen here with a byte kind */
#endif

    if (func_0032E7B0() != 0)
        return;
    k = cmd[3];
    n = cmd[2] << 1;
    c[0] = (u8)cmd[0];
    c[1] = (u8)cmd[1];
    if (k < 4) {
        func_0018F890(c, n, k);
    } else {
        switch (k) {
        case 4:
            func_0018FC00(c, n, 0);
            break;
        case 5:
            func_0018FC00(c, n, 1);
            break;
        }
    }
}

/* 0x00189DE0, 0x58 bytes, matching. Command: func_0027F160 for the slot of entry cmd[0] (in the scenario
 * header +0x2C) with cmd[1]; func_0032E7B0 when there is none. */
void func_00189DE0(u16 *cmd)
{
    u8 c = (g_005BD724 + cmd[0])[0x2C];

    if (c == 0xFF) {
        if (func_0032E7B0() == 0)
            return;
    } else
        func_0027F160(c, (u8)cmd[1]);
}

/* 0x00189E40, 0x6C bytes, matching. Command: variable cmd[0] += cmd[1] (cmd[2] = 1) or = cmd[1] (0). */
void func_00189E40(u16 *cmd)
{
    switch (cmd[2]) {
    case 0:
        SC_VAR(cmd[0]) = (short)cmd[1];
        break;
    case 1:
        SC_VAR(cmd[0]) = SC_VAR(cmd[0]) + (short)cmd[1];
        break;
    }
}

/* 0x00189EB0, 0x5C bytes, matching. Command: pair cmd[0] at 0x005BC1A0: its second word cleared (2), its
 * first cleared (1) or set (0). */
void func_00189EB0(u16 *cmd)
{
    u32 *p = SC_TIMER(cmd[0]);

    switch (cmd[1]) {
    case 0:
        p[0] = 1;
        break;
    case 1:
        p[0] = 0;
        break;
    case 2:
        p[1] = 0;
        break;
    }
}

/* 0x00189F10, 0x114 bytes. Command: func_00349AF0 (cmd[5]) for every officer of side cmd[0] on
 * the field standing in cells cmd[1]-cmd[3] x cmd[2]-cmd[4]. */
void func_00189F10(u16 *cmd)
{
    u8 *o = REC88(0);
    u32 k;
    u32 side = cmd[0], x0 = cmd[1], y0 = cmd[2], x1 = cmd[3], y1 = cmd[4], v = cmd[5];

    for (k = 0; k < 0x1AD; k++, o += 0x88) {
        u32 f = U32(o, 0x80);
        int ok;
        u8 *pos;

        if ((f & 1) == 0)
            continue;
        ok = (f & 1) != 0;
        if (ok)
            ok = ((f & 0x8C40002) != 0) ^ 1;
        if (!ok)
            continue;
        if (side != U8(o, 0x79))
            continue;
        pos = o + 0x40;
        if (pos[0] < x0)
            continue;
        if (pos[0] > x1)
            continue;
        if (pos[1] < y0)
            continue;
        if (pos[1] > y1)
            continue;
        func_00349AF0(o, v);
    }
}

/* 0x0018A030, 0xFC bytes. Command: for officer cmd[0] in battle, its battle officers (those
 * of the 143 whose record is it, alive) get func_0024D380 with cmd[1]. */
void func_0018A030(u16 *cmd)
{
    u8 *o = REC88(cmd[0]), *b;
    u32 f = U32(o, 0x80), k, v;
    int ok;

    if ((f & 1) == 0)
        return;
    ok = (f & 1) != 0;
    if (ok)
        ok = ((f & 0x8C40002) != 0) ^ 1;
    if (!ok)
        return;
    if ((f & 0x20000) == 0)
        return;
    v = cmd[1];
    b = g_00693970[0];
    for (k = 0; k < 0x8F; k++, b += 0xC0) {
        u8 *c = b + 0x100C0;
        if ((U32(c, 0xB8) & 1) && PTR(c, 0x10) == o && (U32(c, 0xB8) & 2) == 0)
            func_0024D380(v, PS2_ADDR(PTR(c, 0x14)));
    }
}

/* 0x0018A130, 0x70 bytes, matching. func_0018A030 for a named officer (scenario officer cmd[0], found by
 * func_0034B0D0; the command copy is 16 bytes on the stack). */
void func_0018A130(u16 *cmd)
{
    u8 *o = func_0034B0D0(cmd[0]);
    u16 c[8];

    if (o != 0) {
        c[0] = (o - REC88(0)) / 0x88;
        c[1] = cmd[1];
        func_0018A030(c);
    }
}

/* 0x0018A1A0, 0x7C bytes, matching. func_00189760 for a named officer. */
void func_0018A1A0(u16 *cmd, int player)
{
    u8 *o = func_0034B0D0(cmd[0]);
    u16 c[8];

    if (o != 0) {
        c[0] = (o - REC88(0)) / 0x88;
        c[1] = cmd[1];
        func_00189760(c, player);
    }
}

/* 0x0018A220, 0x70 bytes, matching. func_001893E0 for a named officer. */
void func_0018A220(u16 *cmd)
{
    u8 *o = func_0034B0D0(cmd[0]);
    u16 c[8];

    if (o != 0) {
        c[0] = (o - REC88(0)) / 0x88;
        c[1] = cmd[1];
        func_001893E0(c);
    }
}

/* The scenario's objectives (0x005BA7E8): 16 records of 0x170 bytes ([0] state, [1] id, [2]
 * kind, [3] result, +4 the frame it started, +8 the frame it ended, +0xC its number of points,
 * +0xD its number of officers, +0xE a byte, +0x10 8 points (x, z), +0x50 8 officer ids, +0x70
 * its text); then +0x1700 their count, +0x1704 the 8 map markers in use, +0x1724 the current
 * one, +0x1728 a timer. */
extern u8 g_005BA7E8[];
extern u32 g_005BBEE8;                   /* (= +0x1700) the objectives' count */
extern u8 g_0073DB80[8][0x1C];           /* player 1's map markers */
extern u8 g_0073DE10[8][0x1C];           /* player 2's map markers */
#ifdef SW2E_PC
extern ps2ptr g_0073DA28_a;      /* player 1's marker sprites */
#define g_0073DA28 ((u8 *)PS2_PTR(g_0073DA28_a))
#define g_0073DA28_SET(v) (g_0073DA28_a = PS2_ADDR(v))
#else
extern u8 *g_0073DA28[];
#define g_0073DA28 (g_0073DA28[0])
#define g_0073DA28_a (*(ps2ptr *)&g_0073DA28)
#define g_0073DA28_SET(v) (g_0073DA28 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0073DA2C_a;      /* player 1's marker sprites */
#define g_0073DA2C ((u8 *)PS2_PTR(g_0073DA2C_a))
#define g_0073DA2C_SET(v) (g_0073DA2C_a = PS2_ADDR(v))
#else
extern u8 *g_0073DA2C[];
#define g_0073DA2C (g_0073DA2C[0])
#define g_0073DA2C_a (*(ps2ptr *)&g_0073DA2C)
#define g_0073DA2C_SET(v) (g_0073DA2C = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0073DCB8_a;      /* player 2's marker sprites */
#define g_0073DCB8 ((u8 *)PS2_PTR(g_0073DCB8_a))
#define g_0073DCB8_SET(v) (g_0073DCB8_a = PS2_ADDR(v))
#else
extern u8 *g_0073DCB8[];
#define g_0073DCB8 (g_0073DCB8[0])
#define g_0073DCB8_a (*(ps2ptr *)&g_0073DCB8)
#define g_0073DCB8_SET(v) (g_0073DCB8 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0073DCBC_a;      /* player 2's marker sprites */
#define g_0073DCBC ((u8 *)PS2_PTR(g_0073DCBC_a))
#define g_0073DCBC_SET(v) (g_0073DCBC_a = PS2_ADDR(v))
#else
extern u8 *g_0073DCBC[];
#define g_0073DCBC (g_0073DCBC[0])
#define g_0073DCBC_a (*(ps2ptr *)&g_0073DCBC)
#define g_0073DCBC_SET(v) (g_0073DCBC = (v))
#endif
extern int g_00669F9C[];                 /* the battle's frame counter */

#define OBJ(i) (g_005BA7E8 + (i) * 0x170)

/* A map marker cleared (its point at (-1, -1)). */
static inline void marker_clear(u8 *m)
{
    U32(m, 0) = 0;
    U32(m, 4) = 0;
    U32(m, 8) = 0;
    U32(m, 0xC) = 0;
    *(float *)(m + 0x10) = -1.0f;
    *(float *)(m + 0x14) = -1.0f;
    U32(m, 0x18) = 0;
}

/* The two players' mini-map blocks (0x0073DA20 + p * 0x290): +8 / +0xC the marker sprites (PS2
 * addresses), +0x160 the 8 map markers. */
typedef struct {
    u8 unknown_0[8];
    u32 sprites[2];                     /* the marker sprites (PS2 addresses) */
    u8 unknown_10[0x150];
    u8 markers[8][0x1C];                /* the map markers */
    u8 unknown_240[0x50];
} MapBlock;
extern MapBlock g_0073DA20[2];

/* A marker's sprite pair cleared (three qword pairs, 0x50 apart). */
static inline void marker_sprite_clear(u8 *s)
{
    unsigned long long *a = (unsigned long long *)(s + 0xABB0);
    unsigned long long *b = (unsigned long long *)(s + 0xABC0);

    a[0] = 0;
    b[0] = 0;
    a[10] = 0;
    b[10] = 0;
    a[20] = 0;
    b[20] = 0;
}

#pragma push
#pragma opt_unroll_loops off
/* 0x0018A870, 0x198 bytes. Takes the objective markers off the map (both players'). */
static void func_0018A870(u8 *m)
{
    u32 k;
    MapBlock *a = &g_0073DA20[0], *b = &g_0073DA20[1];

    for (k = 0; k < 8; k++, m += 4) {
        int s = S32(m, 0x1704);

        if ((u8)(~s != 0)) {
            marker_clear(a->markers[s]);
            marker_sprite_clear((u8 *)PS2_PTR(a->sprites[0]) + s * 0xF0);
            marker_sprite_clear((u8 *)PS2_PTR(a->sprites[1]) + s * 0xF0);
            s = *(volatile int *)(m + 0x1704);
            if (g_00669F60[0] & 2) {
                marker_clear(b->markers[s]);
                marker_sprite_clear((u8 *)PS2_PTR(b->sprites[0]) + s * 0xF0);
                marker_sprite_clear((u8 *)PS2_PTR(b->sprites[1]) + s * 0xF0);
            }
            *(volatile int *)(m + 0x1704) = -1;
        }
    }
}
#pragma pop

/* A free marker (the first unused, else the oldest one), taken. */
static inline int take_marker(u8 (*mk)[0x1C])
{
    int best = 8, age = 0, i;

    for (i = 0; i < 8; i++) {
        int v = S32(mk[i], 0);

        if (v == 0) {
            best = i;
            break;
        }
        if (age < v) {
            best = i;
            age = v;
        }
    }
    S32(mk[best], 0) = 1;
    return best;
}

#ifndef SW2E_PC
/* A free marker of mini-map `mm` (0x290 bytes each; the markers `p` at +0x160: the first unused,
 * else the oldest one), taken, into `best`. */
#define TAKE_MARKER_OF(mm, best, age, i, p) do { \
    for (i = 0; i < 8; i++, p += 0x1C) { \
        v = S32(p, 0); \
        if (v == 0) { \
            best = i; \
            break; \
        } \
        if (age < v) { \
            age = v; \
            best = i; \
        } \
    } \
    S32((mm) + best * 0x1C, 0x160) = 1; \
} while (0)
typedef struct {
    u8 unknown_000[0x1704];
    int marker[16];
} ObjMarkers;
#endif

/* 0x0018AA10, 0x140 bytes, matching. Gives objective `r`'s officers markers on the map. */
static void func_0018AA10(u8 *m, u8 *r)
{
    u32 n = U8(r, 0xD), k;
#ifndef SW2E_PC
    extern u8 g_0073DA20_m[], g_0073DCB0_m[];
    u8 *m1;
    u8 *m0;
    int best;
    u8 *p2;
    u8 *p;
    int i2;
    int i;
    int best2;
    int age;
    int v;
#endif

#ifdef SW2E_PC
    for (k = 0; k < n; k++, m += 4) {
        S32(m, 0x1704) = g_00669F60[0] & 2 ? take_marker(g_0073DE10) : 8;
        S32(m, 0x1704) = take_marker(g_0073DB80);
    }
#else
    k = 0;
    if (k < n) {
    m1 = g_0073DCB0_m;
    m0 = g_0073DA20_m;
    for (; k < n; k++) {
        p = m1 + 0x160;
        age = 0;
        if ((g_00669F60[0] & 2) == 0) {
            best = 8;
        } else {
            best = 8;
            TAKE_MARKER_OF(m1, best, age, i, p);
        }
        ((ObjMarkers *)m)->marker[k] = best;
        p2 = g_0073DB80[0];
        age = 0;
        best2 = 8;
        TAKE_MARKER_OF(m0, best2, age, i2, p2);
        ((ObjMarkers *)m)->marker[k] = best2;
    }
    }
#endif
}

/* 0x0018AB50, 0x58 bytes, matching. Makes objective `i` the current one. */
static void func_0018AB50(u8 *m, int i)
{
    if ((u8)(*(u32 *)(m + 0x1724) < 0x10))
        func_0018A870(m);
    *(int *)(m + 0x1724) = i;
    *(u32 *)(m + 0x1728) = 0;
    func_0018AA10(m, m + i * 0x170);
}

#pragma push
#pragma opt_strength_reduction off
/* 0x0018ABB0, 0x64 bytes, matching. The next objective after the current one that is not finished
 * (+3); 0x10 for none. */
int func_0018ABB0(u8 *m)
{
    u32 c = U32(m, 0x1724);
    u32 n = U32(m, 0x1700), k;

    for (k = 1; k <= n; k++) {
        int i = (c + k) % n;

        if (U8(m + i * 0x170, 3) == 0)
            return i;
    }
    return 0x10;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0018AC20, 0x40 bytes, matching. The objective being added (the next free record); 0 when full. */
static u8 *func_0018AC20(void)
{
    u8 *m = g_005BA7E8;
    u32 n = U32(m, 0x1700);

    if (n < 0x10)
        return m + n * 0x170;
    return 0;
}
#pragma pop

/* 0x0018AC60, 0x3C bytes, matching. The objective with id `id`; 0 for none. */
u8 *func_0018AC60(u32 id)
{
    u8 *r = OBJ(0);
    u32 k;

    for (k = 0; k < 0x10; k++, r += 0x170) {
        if (id == r[1])
            return r;
    }
    return 0;
}

/* 0x0018ACA0, 0x90 bytes, matching. Adds cell `c` as a point of the objective being added. */
void func_0018ACA0(u8 *c)
{
    u8 *r = func_0018AC20();
    u8 *p = r + U8(r, 0xC) * 8;

    *(float *)(p + 0x10) = (float)(int)c[0] * 1000.0f + 500.0f;
    *(float *)(p + 0x14) = (float)(int)c[1] * 1000.0f + 500.0f;
    if (r[0xC] < 8)
        r[0xC]++;
}

/* 0x0018AD30, 0x70 bytes, matching. Adds officer `id` to the objective being added (not hidden ones,
 * flag 0x4000). */
void func_0018AD30(int id)
{
    if ((U32(REC88(id), 0x84) & 0x4000) == 0) {
        u8 *r = func_0018AC20();

        ((int *)(r + 0x50))[r[0xD]] = id;
        if (r[0xD] < 8)
            r[0xD]++;
    }
}

/* 0x0018ADA0, 0xCC bytes, matching. Ends objective `id` (1 won, 2 lost); a won one gives the players a
 * reward by its kind (200, 500, 2000), unless battle flag 4. */
void func_0018ADA0(u8 id, int won)
{
    u8 *r = func_0018AC60(id);

    if (r == 0)
        return;
    if (won != 0) {
        r[3] = 1;
        if ((g_00669F60[0] & 4) == 0) {
            u32 v;

            switch (r[2]) {
            default:
                v = 0;
                break;
            case 0:
                v = 200;
                break;
            case 1:
                v = 500;
                break;
            case 2:
                v = 2000;
                break;
            }
            func_0019B4E0(0, func_001839B0(v));
        }
    } else {
        r[3] = 2;
    }
    S32(r, 8) = g_00669F9C[0];
}

/* 0x0018AE70, 0x3C bytes, matching. Sets objective `id`'s text. */
void func_0018AE70(u8 id, char *text)
{
    u8 *r = func_0018AC60(id);

    if (r != 0)
        func_00120928((char *)(r + 0x70), text);
}

#pragma push
#pragma opt_propagation off
/* 0x0018AEB0, 0x7C bytes, matching. Adds objective `id` of kind `kind` with its text, and makes it the
 * current one. */
void func_0018AEB0(u8 id, int kind, int e, char *text)
{
    u8 *r = func_0018AC20(), *m;
    u32 n;

    if (r == 0)
        return;
    r[0] = 1;
    r[1] = id;
    r[2] = (u8)kind;
    r[0xE] = (u8)e;
    r[3] = 0;
    S32(r, 4) = g_00669F9C[0];
    func_00120928((char *)(r + 0x70), text);
    m = g_005BA7E8;
    n = U32(m, 0x1700);
    if (n < 0x10)
        *(u32 *)(m + 0x1700) = n + 1;
    func_0018AB50(m, n);
}
#pragma pop

/* Used by 0x0018AF30 (byte views of the objectives, officers and map markers). */
extern u32 g_005BBF0C, g_005BBF10;       /* (objectives +0x1724, +0x1728) */
extern u8 g_005BA7EB[0x4];
extern u8 g_005BA7F4[0x4];
extern u8 g_005BA7F5[0x4];
extern u8 g_006939E9[0x4];
extern u8 g_006939F0[0x4];
extern u8 g_0073DB84[0x4];
extern u8 g_0073DB88[0x4];
extern u8 g_0073DB8C[0x4];
extern u8 g_0073DB90[0x4];
extern u8 g_0073DB94[0x4];
extern u8 g_0073DB98[0x4];
extern u8 g_0073DE14[0x4];
extern u8 g_0073DE18[0x4];
extern u8 g_0073DE1C[0x4];
extern u8 g_0073DE20[0x4];
extern u8 g_0073DE24[0x4];
extern u8 g_0073DE28[0x4];
#define g_70000150 (*(int *)PS2_PTR(0x70000150))   /* (scratchpad) */
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif

#pragma push
#pragma opt_unroll_loops off
/* 0x0018AF30, 0x8D4 bytes. The objectives' markers on the map, per frame: the current one
 * (moving on to the next one when it is finished or after 100 frames), its points blinking on
 * both players' maps, its officers followed. (Moved here from the generated files.) */
void func_0018AF30(void)
{
    int bVar1;
    int bVar2;
    int bVar3;
    float fStack_4;
    float fStack_8;
    float fVar17;
    float fVar18;
    float fVar19;
    int iVar11;
    u8 * iVar12;
    int iVar13;
    u8 * iVar14;
    u8 * iVar15;
    int iVar5;
    int iVar6;
    float * pfVar9;
    u32 * puVar10;
    u32 uVar16;
    u32 uVar20;
    unsigned long long uVar4;
    u32 uVar7;
    u32 uVar8;
  iVar15 = g_005BA7E8;
  if (g_005BBF0C < 0x10) {
    iVar5 = g_005BBF0C * 0x170;
    if ((*(char *)(g_005BA7EB + iVar5) != '\0') ||
       (g_005BBF10 = g_005BBF10 + 1, 99 < g_005BBF10)) {
      uVar4 = func_0018ABB0((unsigned char *)PS2_PTR(0x5ba7e8));
      if (0xf < uVar4) {
        func_0018A870((unsigned char *)PS2_PTR(0x5ba7e8));
        g_005BBF0C = 0x10;
        return;
      }
      func_0018AB50((unsigned char *)PS2_PTR(0x5ba7e8), uVar4);
      iVar5 = uVar4;               /* (the original reads v0 left by the call: the index) */
      iVar5 = iVar5 * 0x170;
    }
    iVar14 = (u8 *)PS2_PTR(iVar5 + 0x5ba7e8);
    bVar1 = *(u8 *)(g_005BA7F4 + iVar5);
    pfVar9 = (float *)PS2_PTR((iVar5 + 0x5ba7f8));
    uVar16 = 0;
    if (bVar1 != 0) {
      do {
        func_001F0960(pfVar9,&fStack_4,&fStack_8);
        iVar11 = 0;
        iVar12 = (u8 *)g_0073DA20;
        do {
          bVar2 = *(u8 *)(iVar12 + 0x283);
          if ((bVar2 & 1) == 0) {
            iVar13 = *(int *)(iVar12 + g_70000150 * 4 + 8) + 0xb300;
            if (((g_00669F60[0] & 2) != 0) || (iVar11 != 1)) {
              iVar6 = 0;
              do {
                if (*(long long *)((u8 *)PS2_PTR(iVar13) + 0x30) == 0) break;
                iVar6 = iVar6 + 1;
                iVar13 = iVar13 + 0x50;
              } while (iVar6 < 8);
              if (((bVar2 & 1) == 0) ||
                 (fVar18 = fStack_8 - *(float *)(iVar12 + 0x264),
                 fVar17 = fStack_4 - *(float *)(iVar12 + 0x260),
                 fVar19 = 50.0f / *(float *)(iVar12 + 0x244),
                 fVar17 * fVar17 + fVar18 * fVar18 < fVar19 * fVar19)) {
                fVar18 = fStack_4 * *(float *)(iVar12 + 0x244) + *(float *)(iVar12 + 0x250) + 0.0f;
                fVar19 = (*(float *)(iVar12 + 0x254) + 0.0f) - fStack_8 * *(float *)(iVar12 + 0x244);
                iVar6 = func_001020C0();
                fVar17 = ABS(((float)(iVar6 % 0x4b) * 2.0f) / 75.0f - 1.0f) * 84.0f;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x30) =
                     (long long)((int)(fVar18 - 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 - 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x40) =
                     (long long)((int)(fVar18 + 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 + 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                if (2.1474836e+09f <= fVar17) {
                  fVar17 = fVar17 - 2.1474836e+09f;
                }
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x20) = ((long long)(int)fVar17 & 0xffU) << 0x18 | 0x3f80000000dddddd
                ;
              }
            }
          }
          else {
            iVar13 = *(int *)(iVar12 + g_70000150 * 4 + 8) + 0xb300;
            if (((g_00669F60[0] & 2) != 0) || (iVar11 != 1)) {
              iVar6 = 0;
              do {
                if (*(long long *)((u8 *)PS2_PTR(iVar13) + 0x30) == 0) break;
                iVar6 = iVar6 + 1;
                iVar13 = iVar13 + 0x50;
              } while (iVar6 < 8);
              if (((bVar2 & 1) == 0) ||
                 (fVar18 = pfVar9[1] - *(float *)(iVar12 + 0x264),
                 fVar17 = *pfVar9 - *(float *)(iVar12 + 0x260),
                 fVar19 = 50.0f / *(float *)(iVar12 + 0x244),
                 fVar17 * fVar17 + fVar18 * fVar18 < fVar19 * fVar19)) {
                fVar18 = *pfVar9 * *(float *)(iVar12 + 0x244) + *(float *)(iVar12 + 0x250) + 0.0f;
                fVar19 = (*(float *)(iVar12 + 0x254) + 0.0f) - pfVar9[1] * *(float *)(iVar12 + 0x244)
                ;
                iVar6 = func_001020C0();
                fVar17 = ABS(((float)(iVar6 % 0x4b) * 2.0f) / 75.0f - 1.0f) * 84.0f;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x30) =
                     (long long)((int)(fVar18 - 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 - 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x40) =
                     (long long)((int)(fVar18 + 7.5f) * 0x10 + 0x7000) |
                     (long long)((int)((fVar19 + 7.5f) * 1.1666666f) * 8 + 0x7900) << 0x10 | 0xfffb00000000
                ;
                if (2.1474836e+09f <= fVar17) {
                  fVar17 = fVar17 - 2.1474836e+09f;
                }
                *(unsigned long long *)((u8 *)PS2_PTR(iVar13) + 0x20) = ((long long)(int)fVar17 & 0xffU) << 0x18 | 0x3f80000000dddddd
                ;
              }
            }
          }
          iVar11 = iVar11 + 1;
          iVar12 = iVar12 + 0x290;
        } while (iVar11 < 2);
        uVar16 = uVar16 + 1;
        pfVar9 = pfVar9 + 2;
      } while (uVar16 < bVar1);
    }
    bVar1 = *(u8 *)(g_005BA7F5 + iVar5);
    uVar16 = 0;
    if (bVar1 != 0) {
      do {
        iVar5 = *(int *)(iVar15 + 0x1704);
        iVar11 = *(int *)(iVar14 + 0x50) * 0x88;
        uVar7 = *(u32 *)(g_006939F0 + iVar11);
        bVar3 = 0;
        if (((uVar7 & 1) != 0) && ((uVar7 & 0x8c40002) == 0)) {
          bVar3 = 1;
        }
        if ((bVar3) && ((uVar7 & 4) == 0)) {
          bVar2 = *(u8 *)(g_006939E9 + iVar11);
          if ((uVar7 & 0x20000) == 0) {
            puVar10 = (u32 *)PS2_PTR((iVar11 + 0x693998));
          }
          else {
            puVar10 = (u32 *)PS2_PTR((iVar11 + 0x6939a0));
          }
          func_001F0960((float *)(puVar10),&fStack_4,&fStack_8);
          iVar11 = 0;
          iVar12 = (u8 *)g_0073DA20;
          uVar8 = g_00669F60[0] & 2;
          uVar7 = g_00669F60[0] & 2;
          do {
            if ((*(u8 *)(iVar12 + 0x283) & 1) == 0) {
              if (((uVar7 != 0) || (iVar11 != 1)) &&
                 (iVar13 = PS2_ADDR(iVar12 + iVar5 * 0x1c), 0 < *(int *)((u8 *)PS2_PTR(iVar13) + 0x160))) {
                *(float *)((u8 *)PS2_PTR(iVar13) + 0x170) = fStack_4;
                *(float *)((u8 *)PS2_PTR(iVar13) + 0x174) = fStack_8;
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x178) = (u32)bVar2;
              }
            }
            else {
              uVar20 = puVar10[1];
              if (((uVar8 != 0) || (iVar11 != 1)) &&
                 (iVar13 = PS2_ADDR(iVar12 + iVar5 * 0x1c), 0 < *(int *)((u8 *)PS2_PTR(iVar13) + 0x160))) {
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x170) = *puVar10;
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x174) = uVar20;
                *(u32 *)((u8 *)PS2_PTR(iVar13) + 0x178) = (u32)bVar2;
              }
            }
            iVar11 = iVar11 + 1;
            iVar12 = iVar12 + 0x290;
          } while (iVar11 < 2);
        }
        else if (iVar5 != -1) {
          iVar11 = iVar5 * 0x1c;
          *(u32 *)((u8 *)g_0073DB80 + iVar11) = 0;
          *(u32 *)(g_0073DB84 + iVar11) = 0;
          *(u32 *)(g_0073DB88 + iVar11) = 0;
          *(u32 *)(g_0073DB8C + iVar11) = 0;
          iVar5 = iVar5 * 0xf0;
          *(u32 *)(g_0073DB90 + iVar11) = 0xbf800000;
          *(u32 *)(g_0073DB94 + iVar11) = 0xbf800000;
          *(u32 *)(g_0073DB98 + iVar11) = 0;
          iVar12 = (u8 *)PS2_PTR(g_0073DA28_a + iVar5);
          *(unsigned long long *)(iVar12 + 0xabb0) = 0;
          *(unsigned long long *)(iVar12 + 0xabc0) = 0;
          *(unsigned long long *)(iVar12 + 0xac00) = 0;
          *(unsigned long long *)(iVar12 + 0xac10) = 0;
          *(unsigned long long *)(iVar12 + 0xac50) = 0;
          *(unsigned long long *)(iVar12 + 0xac60) = 0;
          iVar12 = (u8 *)PS2_PTR(g_0073DA2C_a + iVar5);
          *(unsigned long long *)(iVar12 + 0xabb0) = 0;
          *(unsigned long long *)(iVar12 + 0xabc0) = 0;
          *(unsigned long long *)(iVar12 + 0xac00) = 0;
          *(unsigned long long *)(iVar12 + 0xac10) = 0;
          *(unsigned long long *)(iVar12 + 0xac50) = 0;
          *(unsigned long long *)(iVar12 + 0xac60) = 0;
          if ((g_00669F60[0] & 2) != 0) {
            *(u32 *)((u8 *)g_0073DE10 + iVar11) = 0;
            *(u32 *)(g_0073DE14 + iVar11) = 0;
            *(u32 *)(g_0073DE18 + iVar11) = 0;
            *(u32 *)(g_0073DE1C + iVar11) = 0;
            *(u32 *)(g_0073DE20 + iVar11) = 0xbf800000;
            *(u32 *)(g_0073DE24 + iVar11) = 0xbf800000;
            *(u32 *)(g_0073DE28 + iVar11) = 0;
            iVar11 = g_0073DCB8_a + iVar5;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xabb0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xabc0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac00) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac10) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac50) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar11) + 0xac60) = 0;
            iVar5 = g_0073DCBC_a + iVar5;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xabb0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xabc0) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac00) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac10) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac50) = 0;
            *(unsigned long long *)((u8 *)PS2_PTR(iVar5) + 0xac60) = 0;
          }
          *(u32 *)(iVar15 + 0x1704) = 0xffffffff;
        }
        uVar16 = uVar16 + 1;
        iVar15 = iVar15 + 4;
        iVar14 = iVar14 + 4;
      } while (uVar16 < bVar1);
    }
  }
  return;
}
#pragma pop

/* Two officer lists shown in messages (0x005BC068 and 0x005BC104, 0x9C bytes): six ids, +0x18
 * a byte, +0x19 the list's number, +0x1C its text. */
extern u8 g_005BC068[2][0x9C];
extern u8 g_0045CC98[3];                 /* (small data) the sides' text colours */
extern const char g_00424EA0[];          /* "%c%s"-like: a colour and a name */
extern const char g_00424EB0[];          /* "" */

extern int g_005BBEEC[8];                /* (objectives +0x1704) the markers in use */

/* 0x0018B810, 0x38 bytes, matching. Restores the objectives from a save; returns the end. */
u8 *func_0018B810(u8 *p)
{
    func_00118AC0((unsigned int *)(g_005BA7E8), p, 0x1730);
    return p + 0x1730;
}

/* 0x0018B850, 0x34 bytes, matching. Saves the objectives; returns the end. */
u8 *func_0018B850(u8 *p)
{
    func_00118AC0((unsigned int *)(p), g_005BA7E8, 0x1730);
    return p + 0x1730;
}

/* 0x0018B890, 0x8 bytes, matching. Nothing. */
void func_0018B890(void)
{
}

/* The objectives object (0x005BA7E8) as a pointer the original keeps in one register (an
 * object's address, not an array's, so MWCC does not fold it into each access). */
#ifndef SW2E_PC
extern struct { u8 b[0x172C]; } g_005BA7E8_obj;
#endif
static inline u8 *sc_objs(void)
{
#ifdef SW2E_PC
    return OBJ(0);
#else
    return (u8 *)&g_005BA7E8_obj;
#endif
}

/* 0x0018B8A0, 0x15C bytes, matching. Clears the objectives (all of result 3, none current, no
 * markers). */
void func_0018B8A0(void)
{
    u32 k;
    u8 *r = sc_objs();

    S32(r, 0x1724) = 0x10;              /* g_005BBF0C */
    S32(r, 0x1700) = 0;                 /* g_005BBEE8 */
    S32(r, 0x1728) = 0;                 /* g_005BBF10 */
    for (k = 0; k < 8; k++)
        S32(r, 0x1704 + k * 4) = -1;    /* g_005BBEEC[k] */
    for (k = 0; k < 0x10; k++, r += 0x170) {
        r[0] = 0;
        r[1] = 0;
        r[2] = 0;
        r[3] = 3;
        S32(r, 4) = 0;
        S32(r, 8) = 0;
        r[0xD] = 0;
        r[0xC] = 0;
    }
}

/* 0x0018BA00, 0x114 bytes, matching. The `i`-th officer of list `l` (*id) and its point for
 * func_001911A0 (for officer kind 0x215 the centre of its 5000-unit cell). */
void func_0018BA00(u8 *l, u32 i, int *id, void *x)
{
    struct { float x, y; } __attribute__((aligned(8))) p;
    u8 *o;

    if (i >= U8(l, 0x18))
        return;
    *id = S32(l, i * 4);
    o = REC88(*id);
    if ((PTR(o, 8) - g_005BA6A0) / 0x2C == 0x215) {
        p.x = (float)(int)U8(o, 0x40) * 5000.0f + 2500.0f;
        p.y = (float)(int)U8(o, 0x41) * 5000.0f + 2500.0f;
    } else {
        p = *(__typeof__(p) *)((U32(o, 0x80) & 0x20000) ? o + 0x30 : o + 0x28);
    }
    func_001911A0(x, (float *)&p);
}

/* 0x0018BB20, 0x198 bytes. Fills officer list `k` (0-0xF the first, 0x10-0x1F the second)
 * with six officers and its text (each name in its side's colour, by text func_00372C00(k)). */
void func_0018BB20(u32 k, u32 *ids, u8 b)
{
    char names[6][0x80], name[0x80];
    u8 col[3], *l;
    u32 j;

    col[0] = g_0045CC98[0];
    col[1] = g_0045CC98[1];
    col[2] = g_0045CC98[2];
    if (k < 0x10)
        l = g_005BC068[0];
    else if (k < 0x20)
        l = g_005BC068[1];
    else
        return;
    l[0x19] = (u8)k;
    for (j = 0; j < 6; j++) {
        u32 id = ids[j];

        if (id < 0x1AD) {
            u8 c;

            S32(l, j * 4) = id;
            c = col[U8(REC88(id), 0x79)];
            if ((U32(REC88(id), 0x80) & 0x8000000) != 0)
                func_00120928(name, func_00372C40(U8(REC88(id), 0x79)));
            else
                func_003DD710(PS2_ADDR(name), REC88(id));
            func_001204B0(names[j], g_00424EA0, c, name);
        }
    }
    l[0x18] = b;
    func_001204B0((char *)(l + 0x1C), func_00372C00(k), names[0], names[1], names[2], names[3],
                  names[4], names[5]);
}

/* 0x0018BCC0, 0x38 bytes, matching. Restores the officer lists; returns the end. */
u8 *func_0018BCC0(u8 *p)
{
    func_00118AC0((unsigned int *)(g_005BC068), p, 0x138);
    return p + 0x138;
}

/* 0x0018BD00, 0x34 bytes, matching. Saves the officer lists; returns the end. */
u8 *func_0018BD00(u8 *p)
{
    func_00118AC0((unsigned int *)(p), (unsigned char *)(g_005BC068), 0x138);
    return p + 0x138;
}

/* 0x0018BD40, 0x8 bytes, matching. Nothing. */
void func_0018BD40(void)
{
}

/* 0x0018BD50, 0x4C bytes, matching. Empties an officer list. */
void func_0018BD50(u8 *l)
{
    int k;

    for (k = 0; k < 6; k++)
        S32(l, k * 4) = 0x1AD;
    l[0x18] = 0;
    l[0x19] = 0x20;
    func_00120928((char *)(l + 0x1C), g_00424EB0);
}

/* 0x0018BDA0, 0x34 bytes, matching. Empties both officer lists. */
void func_0018BDA0(void)
{
    struct { u8 b[0x9C]; } *l = (void *)g_005BC068;

    func_0018BD50(l[0].b);
    func_0018BD50(l[1].b);
}

/* 0x0018BDE0, 0x50 bytes, matching. Each frame, the 24 running timers (pairs at 0x005BC1A0) count up. */
void func_0018BDE0(void)
{
    u32 k;
    u32 *t = g_005BC1A0[0];

    for (k = 0; k < 0x18; k++, t += 2) {
        if (t[0] != 0 && t[1] != 0x7FFFFFFF)
            t[1] = t[1] + 1;
    }
}

/* 0x0018BE30, 0x64 bytes, matching. Restores the timers; returns the end. */
u8 *func_0018BE30(u8 *p)
{
    u32 k;

    for (k = 0; k < 0x18; k++) {
        func_00118AC0(SC_TIMER(k), p, 8);
        p += 8;
    }
    return p;
}

/* 0x0018BEA0, 0x64 bytes, matching. Saves the timers; returns the end. */
u8 *func_0018BEA0(u8 *p)
{
    u32 k;

    for (k = 0; k < 0x18; k++) {
        func_00118AC0((unsigned int *)(p), (void *)SC_TIMER(k), 8);
        p += 8;
    }
    return p;
}

/* 0x0018BF10, 0x8 bytes, matching. Nothing. */
void func_0018BF10(void)
{
}

/* 0x0018BF20, 0x78 bytes, matching. Resets the timers (the first one running). */
void func_0018BF20(void)
{
    u32 k;
    struct { u32 w[2]; } *f = (void *)g_005BC1A0;
    u32 *t = g_005BC1A0[1];

    f->w[1] = 0;
    f->w[0] = 1;
    for (k = 1; k < 0x18; k++, t += 2) {
        t[0] = 0;
        t[1] = 0;
    }
}

/* 0x0018BFA0, 0x64 bytes, matching. Restores the 16 variables; returns the end. */
u8 *func_0018BFA0(u8 *p)
{
    u32 k;

    for (k = 0; k < 0x10; k++) {
        func_00118AC0((unsigned int *)(&SC_VAR(k)), p, 4);
        p += 4;
    }
    return p;
}

/* 0x0018C010, 0x64 bytes, matching. Saves the 16 variables; returns the end. */
u8 *func_0018C010(u8 *p)
{
    u32 k;

    for (k = 0; k < 0x10; k++) {
        func_00118AC0((unsigned int *)(p), (unsigned char *)(&SC_VAR(k)), 4);
        p += 4;
    }
    return p;
}

/* 0x0018C080, 0x8 bytes, matching. Nothing. */
void func_0018C080(void)
{
}

#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;                   /* (small data) the map: +4 its 32 x 32 blocks of 5 x 5 cells */
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif

int func_0011B740(int x);                /* abs */

/* 0x0018C090, 0x44 bytes, matching. Clears the 16 variables. */
void func_0018C090(void)
{
    u32 k;

    for (k = 0; k < 0x10; k++)
        *(int *)&g_005BC260[k] = 0;
}

/* 0x0018C0E0, 0x7C bytes, matching. func_00190480 for the 5000-unit cell of point `p`. */
int func_0018C0E0(float *p)
{
    u8 c[2];

    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
    return func_00190480(c);
}

/* 0x0018C160, 0x134 bytes. Whether 1000-unit cell `c` is open on the map (its block's bit
 * clear; never while func_00352CA0). */
int func_0018C160(u8 *c)
{
    u8 *m = g_0045D2F0, *b;

    if (func_00352CA0(c) != 0)
        return 0;
    if (c[0] / 5 > 0x1F || c[1] / 5 > 0x1F)
        b = 0;
    else
        b = PS2_LOADP(u8 *, (PTR(m, 4) + (c[0] / 5 + (c[1] / 5) * 0x20) * 4));
    if (b == 0)
        return 0;
    return (U8(PTR(b, 0), 0x18 + c[1] % 5) & 1 << (c[0] % 5)) == 0;
}

/* 0x0018C2A0, 0x7C bytes, matching. func_0018C160 for the 1000-unit cell of point `p`. */
int func_0018C2A0(float *p)
{
    u8 c[2];

    c[0] = (u8)((int)p[0] / 1000);
    c[1] = (u8)((int)p[1] / 1000);
    return func_0018C160(c);
}

/* 0x0018C320, 0xD0 bytes, matching. The direction (0-7, 8 for the same cell) from cell `a` to `b`. */
int func_0018C320(u8 *a, u8 *b)
{
    if (a[0] == b[0]) {
        if (a[1] < b[1])
            return 2;
        if (b[1] < a[1])
            return 6;
        return 8;
    }
    if (a[0] < b[0]) {
        if (a[1] < b[1])
            return 1;
        if (b[1] < a[1])
            return 7;
        return 0;
    }
    if (a[1] < b[1])
        return 3;
    if (b[1] < a[1])
        return 5;
    return 4;
}

/* 0x0018C3F0, 0x24 bytes, matching. The squared distance between two points. */
float func_0018C3F0(float *a, float *b)
{
    float dx = a[0] - b[0], dy = a[1] - b[1];

    return dx * dx + dy * dy;
}

/* 0x0018C420, 0x6C bytes, matching. The distance in cells between `a` and `b` (the larger of the two
 * differences). */
int func_0018C420(u8 *a, u8 *b)
{
    int x = func_0011B740(a[0] - b[0]);
    int z = func_0011B740(a[1] - b[1]);

    return z < x ? x : z;
}
