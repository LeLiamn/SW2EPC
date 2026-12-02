/*
 * event_misc.c - effect object placement, a photo-mode-like side view, counter chances, base
 * officer guards, event sparks and item slots, event rope collisions and troop target moves.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_EVENT_MISC_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 (atan2 x, z) */
u8 *func_0014F810(u8 *m, u8 k);                  /* (model.c) a node's matrix for this frame */

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

#define SETTINGS_FLAGS (*(u32 *)PS2_PTR(0x00669F60))
#define PLAYER_NO (*(int *)PS2_PTR(0x0045D3E0))      /* (small data) the player */
#define CAMERA_A (*(u32 *)PS2_PTR(0x0045D2C0))       /* (small data) the current camera (an address) */
#define SP_LIST (*(int *)PS2_PTR(0x70000D60))
#define SEED (*(u32 *)PS2_PTR(0x7000015C))
#define RANDOM100() (SEED = SEED * 0x41C64E6D + 0x3039, ((SEED >> 16) & 0xFFFF) % 100)

/* The officer record of officer id `i` (game state 0x00693970 + 0x100C0). */
#define OFFICER(i) ((u8 *)PS2_PTR(0x006A3A30 + (i) * 0xC0))

/* Per player event state (0x38 bytes): +0 the actors (addresses), +0x18 their kinds (u16). */
#define EV_STATE() ((u8 *)PS2_PTR(0x00730DE0 + PLAYER_NO * 0x38))
#define EV_ACTOR(k) ((u8 *)PS2_PTR(*(u32 *)((u8 *)PS2_PTR(*(u32 *)EV_STATE()) + (k) * 4)))
#define EV_KIND(k) (*(u16 *)((u8 *)PS2_PTR(*(u32 *)(EV_STATE() + 0x18)) + (k) * 2))

/* Reads the event command's next argument into `out` (as in event_cmds.c). */
#ifdef SW2E_PC
#define ARG_NEXT(f) ({ u8 *q_ = PS2_LOADP(u8 *, (f)); PS2_STOREP(u8 *, (f), q_ + 1); *q_; })
#else
#define ARG_NEXT(f) (*(PS2_LOADP(u8 *, (f)))++)
#endif
#define ARG(p, out) do {                                                \
    u8 t_ = ARG_NEXT((p) + 0x10);                                       \
    u8 s_ = ARG_NEXT((p) + 0x14);                                       \
    *(u32 *)((p) + 0xC) = func_001D6BD0((unsigned int *)((out)), (unsigned int *)PS2_PTR(*(u32 *)((p) + 0xC)), t_, s_); \
} while (0)

/* The player's draw flags for event models. */
#define PLAYER_FLAGS(f) (PLAYER_NO == 0 ? (f) | 0x40 : PLAYER_NO == 1 ? (f) | 0x80 : (f))

/* The rotation matrix of `rot` (VU0 micro subroutine 0x40) into m. */
#ifdef SW2E_PC
#define ROT_MATRIX(m, rot) sw2e_vu0_rotation((float *)(m), (const float *)(rot))
#else
#define ROT_MATRIX(m, rot)                                              \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n"                               \
                     "vcallms 0x40\n"                                   \
                     "qmfc2.i $9, $vf1\n"                               \
                     "sqc2 $vf16, 0x00(%0)\n"                           \
                     "sqc2 $vf17, 0x10(%0)\n"                           \
                     "sqc2 $vf18, 0x20(%0)\n"                           \
                     "sqc2 $vf19, 0x30(%0)\n"                           \
                     : : "r"(m), "r"(rot) : "$9", "memory")
#endif

static float dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* v scaled to length 1 (VU0: x, y, z by 1 / sqrt, w cleared). */
static void normalize3(float *out, const float *v)
{
    float q = 1.0f / sqrtf(dot3(v, v));

    out[0] = v[0] * q;
    out[1] = v[1] * q;
    out[2] = v[2] * q;
    out[3] = 0.0f;
}

/* out = a x b (w cleared). */
static void cross3(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - b[1] * a[2];
    float y = a[2] * b[0] - b[2] * a[0];
    float z = a[0] * b[1] - b[0] * a[1];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = 0.0f;
}

/* out = v (row vector) times the 4 x 4 matrix m. */
static void mul_vm(float *out, const float *v, const float *m)
{
    float r[4];
    int i;

    for (i = 0; i < 4; i++)
        r[i] = v[0] * m[i] + v[1] * m[4 + i] + v[2] * m[8 + i] + v[3] * m[12 + i];
    for (i = 0; i < 4; i++)
        out[i] = r[i];
}

/* 0x001C7FC0, 0x168 bytes. A new effect object of model file `k` at position `a` (a PS2
 * address): without direction `b`, the scratchpad matrix (0x70000000) moved there; with it, a
 * frame whose third row is the direction, first row direction x up (0x004084F0), second row
 * first x third. 0 without a position. */
u8 *func_001C7FC0(int k, int a, int b, u32 f)
{
    float m[16];
    const float *pos;
    int i;

    if (a == 0)
        return 0;
    pos = (const float *)PS2_PTR(a);
    if (b == 0) {
        const float *s = (const float *)PS2_PTR(0x70000000);

        for (i = 0; i < 12; i++)
            m[i] = s[i];
        for (i = 0; i < 3; i++)
            m[12 + i] = s[12 + i] + pos[i];
        m[15] = s[15];
    } else {
        const float *up = (const float *)PS2_PTR(0x004084F0);

        for (i = 0; i < 4; i++)
            m[12 + i] = pos[i];
        normalize3(&m[8], (const float *)PS2_PTR(b));
        cross3(&m[0], &m[8], up);
        cross3(&m[4], &m[0], &m[8]);       /* (from the first row before it is normalized) */
        normalize3(&m[0], &m[0]);
        normalize3(&m[4], &m[4]);
    }
    return func_001C7DB0(k, m, f);
}

/* 0x001C95C0, 0x2A8 bytes. Draws the effect lists again (list 8) through a copy of the current
 * camera (0x006D3390, view angle 15 degrees) moved sideways: `mode` 0 / 1 by +55 / -55 along
 * the side axis, 2 / 3 by +25 / -25 and -15 / +15 along up (0x00424D00). Skipped when the
 * settings flags 0x20000, 0x40000 or 0x100000 are set or 0x0072D110 is 0. `a` is kept at
 * 0x0045D378, the camera at 0x0045D340. */
void func_001C95C0(int a, int mode)
{
    u32 f = SETTINGS_FLAGS;
    int off_screen = 1;

    if ((f & 0x20000) == 0 && (f & 0x40000) == 0)
        off_screen = 0;
    if (off_screen == 0 && (f & 0x100000) == 0 && *(int *)PS2_PTR(0x0072D110) != 0) {
        u8 *cam = (u8 *)PS2_PTR(0x006D3390);
        const float *up = (const float *)PS2_PTR(0x00424D00);
        float *eye, *at, d[4], s[4], off[4];
        u32 saved;
        int i;

        *(int *)PS2_PTR(0x0045D378) = a;
        SP_LIST = 8;
        saved = CAMERA_A;
        *(u32 *)PS2_PTR(0x0045D340) = saved;
        func_00118AC0((u32 *)cam, (u8 *)PS2_PTR(saved), 0x240);
        CAMERA_A = 0x006D3390;
        *(float *)(cam + 0x224) = 0.2617994f;
        *(u32 *)(cam + 0x220) = 0;
        eye = (float *)((u8 *)PS2_PTR(CAMERA_A) + 0x1C0);
        at = (float *)((u8 *)PS2_PTR(CAMERA_A) + 0x1D0);
        for (i = 0; i < 4; i++)
            d[i] = at[i] - eye[i];
        cross3(s, d, up);
        normalize3(s, s);
        if (mode == 0) {
            for (i = 0; i < 4; i++)
                off[i] = s[i] * 55.0f;
        } else if (mode == 1) {
            for (i = 0; i < 4; i++)
                off[i] = s[i] * -55.0f;
        } else if (mode == 2) {
            for (i = 0; i < 4; i++)
                off[i] = up[i] * -15.0f + s[i] * 25.0f;
        } else {
            for (i = 0; i < 4; i++)
                off[i] = up[i] * 15.0f + s[i] * -25.0f;
        }
        eye = (float *)((u8 *)PS2_PTR(CAMERA_A) + 0x1C0);
        for (i = 0; i < 4; i++)
            eye[i] = eye[i] + off[i];
        at = (float *)((u8 *)PS2_PTR(CAMERA_A) + 0x1D0);
        for (i = 0; i < 4; i++)
            at[i] = at[i] + off[i];
        func_0017AC50(cam);
        func_001C9070();
        func_001C9A40();
        func_001CA620();
        func_001C9A90();
        saved = *(u32 *)PS2_PTR(0x0045D340);
        CAMERA_A = saved;
        func_0017AC50((u8 *)PS2_PTR(saved));
    }
    SP_LIST = 0;
}

/* 0x001D0FF0, 0x174 bytes. Whether unit `u` (an officer of kinds 8-11 whose weapon data +0x18
 * has bit 2) counters the hit `hit` from computer unit `v` (player byte +0x14E >= 2), facing it
 * (its direction +0x70 against `dir` not negative): hit flags +0x28 need 0x40000000 without
 * 0x4000000; chance from func_002051F0 in percent. */
int func_001D0FF0(u8 *u, u8 *v, u8 *hit, float *dir)
{
    u8 *off = OFFICER(*(short *)(u + 0x178));
    u8 kind = ((u8 *)PS2_PTR(*(u32 *)(off + 0x68)))[0x1C];
    int ok = 0;
    u32 chance;

    if (kind >= 8 && kind < 0xC)
        ok = 1;
    if (ok == 0)
        return 0;
    if ((*(u32 *)((u8 *)PS2_PTR(*(u32 *)(u + 0x210)) + 0x18) & 2) == 0)
        return 0;
    if (v[0x14E] >= 2)
        return 0;
    if ((*(u32 *)(hit + 0x28) & 0x40000000) == 0)
        return 0;
    if ((*(u32 *)(hit + 0x28) & 0x4000000) != 0)
        return 0;
    if (!(0.0f <= dot3((float *)(u + 0x70), dir)))
        return 0;
    func_001F14E0(off);
    chance = (u32)func_002051F0(off, 1);
    if (RANDOM100() < chance)
        return 1;
    return 0;
}

/* 0x001D1170, 0x1F0 bytes. Whether computer unit `u` (an officer of kinds 8-11, weapon data
 * +0x18 without 0x8000000, +0x1C with 0x400) counters the hit `hit` from player unit `v`:
 * unless the hit flags +0x28 have 0x4000000 or 0x8000000 it must not face away (direction
 * +0x70 against `dir` positive means no); full chance when `v` has flag bit 1 at +0x19C or
 * the hit flag 0x40000000, half with +0x2C bit 0x400, else none. */
int func_001D1170(u8 *u, u8 *v, u8 *hit, float *dir)
{
    u8 *off, *w;
    u8 kind;
    int ok = 0;
    u32 fl, chance;

    if (u[0x14E] < 2)
        return 0;
    off = OFFICER(*(short *)(u + 0x178));
    kind = ((u8 *)PS2_PTR(*(u32 *)(off + 0x68)))[0x1C];
    if (kind >= 8 && kind < 0xC)
        ok = 1;
    if (ok == 0)
        return 0;
    w = (u8 *)PS2_PTR(*(u32 *)(u + 0x210));
    if ((*(u32 *)(w + 0x18) & 0x8000000) != 0)
        return 0;
    if ((*(u32 *)(w + 0x1C) & 0x400) == 0)
        return 0;
    if (v[0x14E] >= 2)
        return 0;
    fl = *(u32 *)(hit + 0x28);
    if ((fl & 0x4000000) == 0 && (fl & 0x8000000) == 0) {
        if (0.0f < dot3((float *)(u + 0x70), dir))
            return 0;
    }
    if ((v[0x19C] & 2) != 0) {
        chance = (u32)func_002051F0(off, 1);
    } else if ((fl & 0x40000000) != 0) {
        chance = (u32)func_002051F0(off, 1);
    } else if ((*(u32 *)(hit + 0x2C) & 0x400) != 0) {
        chance = (u32)func_002051F0(off, 1) >> 1;
    } else {
        return 0;
    }
    if (RANDOM100() < chance)
        return 1;
    return 0;
}

/* 0x001D1610, 0x36C bytes. Player `p`'s unit `u` calls a guard officer: two effects (0x45,
 * 0x46) at the unit; then (not in the modes of settings flags 0x1400000C, and when the place
 * passes func_00190610) the player's guard (table 0x006AA59C) is reused, or a free one taken
 * (func_001D1540), or a new one placed at the unit's cell (func_001B9430); marked 0x1000000,
 * sent to the unit (func_002072C0) unless an old one is already close (squared distance <=
 * scratchpad 0x70000170), and given player officer record `p` (+8). Failures set bit 6 of
 * +0x19F. */
void func_001D1610(u8 *u, int p)
{
    u32 fx = 0, *slot, rec[0x22];
    u8 *g, *r = (u8 *)rec;
    float cell[2], a;
    int had;

    if (func_0016C040(u) != 0)
        fx = 0x200;
    if ((SETTINGS_FLAGS & 2) == 0) {
        SP_LIST = 3;
        func_001C8780(0x45, (int)PS2_ADDR(u), 0xB, fx);
    }
    SP_LIST = 0;
    func_001C8780(0x46, (int)PS2_ADDR(u), 0xB, fx);
    if ((SETTINGS_FLAGS & 0x1400000C) != 0) {
        u[0x19F] |= 0x40;
        return;
    }
    if (func_00190610(u + 0x40, 8) != 0) {
        u[0x19F] |= 0x40;
        return;
    }
    slot = (u32 *)PS2_PTR(0x006AA59C + p * 4);
    had = *slot != 0;
    if (had) {
        g = (u8 *)PS2_PTR(*slot);
    } else {
        u32 ga = (u32)func_001D1540();

        if (ga != 0) {
            g = (u8 *)PS2_PTR(ga);
            had = 1;
        } else {
            func_00191200(cell, u + 0x40);
            ((float *)(r + 0x28))[0] = cell[0];
            ((float *)(r + 0x28))[1] = cell[1];
            ((float *)(r + 0x30))[0] = cell[0];
            ((float *)(r + 0x30))[1] = cell[1];
            a = *(float *)(u + 0x54);
            if (PI_F < a)
                a = a - TWO_PI_F;
            else if (!(-PI_F < a))
                a = TWO_PI_F + a;
            *(float *)(r + 0x20) = a;
            r[0x79] = 0;
            *(u32 *)(r + 0x08) = 0;
            *(u32 *)(r + 0x84) = 0;
            *(u32 *)(r + 0x80) = 0;
            g = func_001B9430(r, 0);
            if (g == 0) {
                u[0x19F] |= 0x40;
                return;
            }
            if ((*(u32 *)(r + 0x80) & 0x20000) != 0) {
                *(u32 *)(g + 0x30) = *(u32 *)(r + 0x30);
                *(u32 *)(g + 0x34) = *(u32 *)(r + 0x34);
            } else {
                *(u32 *)(g + 0x30) = *(u32 *)(r + 0x28);
                *(u32 *)(g + 0x34) = *(u32 *)(r + 0x2C);
            }
        }
        if (*slot != 0) {
            u8 *old = (u8 *)PS2_PTR(*slot);

            *(u32 *)(old + 0xB8) &= 0xFFF9FFFF;
            *(u32 *)((u8 *)PS2_PTR(*slot) + 0xBC) &= 0xFEFFFFFF;
            *slot = 0;
        }
        *(u32 *)(g + 0xB8) |= p == 0 ? 0x20000 : 0x40000;
        *slot = PS2_ADDR(g);
    }
    *(u32 *)(g + 0xBC) |= 0x1000000;
    if (had) {
        float *to = (float *)((u8 *)PS2_PTR(*(u32 *)(g + 0x14)) + 0x40), *at = (float *)(u + 0x40);
        float dx = to[0] - at[0], dy = to[1] - at[1], dz = to[2] - at[2];

        if (!(dx * dx + dy * dy + dz * dz <= *(float *)PS2_PTR(0x70000170)))
            func_002072C0(g, (int)PS2_ADDR(u + 0x40));
    } else {
        func_002072C0(g, (int)PS2_ADDR(u + 0x40));
    }
    if (*(u32 *)(g + 8) != 0x006A3A30 + p * 0xC0)
        *(u32 *)(g + 0xBC) &= ~2u;
    *(u32 *)(g + 8) = 0x006A3A30 + p * 0xC0;
}

/* 0x001D77F0, 0x7C bytes. A spark slot for a new effect: a free one, else the first slot in
 * use in state 3, freed and reused; 0 for none. */
u8 *func_001D77F0(void)
{
    u8 *s;
    int k;

    s = func_001D77B0();
    if (s != 0)
        return s;
#ifdef SW2E_PC
    if (*(u32 *)PS2_PTR(0x0045D3D8 + PLAYER_NO * 4) == 0)   /* (no slots: the original reads low
                                                             * PS2 memory; the PC stops) */
        return 0;
#endif
    s = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D3D8 + PLAYER_NO * 4));
    for (k = 0; k < 0x10; k++, s += 0x30) {
        if (s[0x26] != 0 && s[0x27] == 3) {
            func_001D7790(s);
            return s;
        }
    }
    return 0;
}

/* 0x001D78D0, 0x4C bytes. The spark slot with id `k` (an existing one, else a new one):
 * id +0x24, in use +0x26, time +0x20 = 10000. */
u8 *func_001D78D0(u16 k)
{
    u8 *s = func_001D7870((short)k);

    if (s == 0)
        s = func_001D77F0();
    if (s != 0) {
        *(u16 *)(s + 0x24) = k;
        s[0x26] = 1;
        *(float *)(s + 0x20) = 10000.0f;
    }
    return s;
}

/* 0x001D7D90, 0x3A8 bytes. Event command: spark object `e` gets event model `b` (flags of
 * entry `c`) placed at (x, y, z) turned by three angles in degrees, in the event's frame (its
 * angle +0x2C, origin +0x30), drawn in list 0xB. */
void func_001D7D90(u8 *p)
{
    u16 b, c, e;
    float pos[4], rot[4], m[4][4];
    u8 *o;
    int i;

    ARG(p, &b);
    ARG(p, &c);
    ARG(p, &pos[0]);
    ARG(p, &pos[1]);
    ARG(p, &pos[2]);
    pos[3] = 1.0f;
    ARG(p, &rot[0]);
    rot[0] = rot[0] * PI_F / 180.0f;
    ARG(p, &rot[1]);
    rot[1] = rot[1] * PI_F / 180.0f;
    ARG(p, &rot[2]);
    rot[3] = 0.0f;
    rot[2] = rot[2] * PI_F / 180.0f;
    ARG(p, &e);
    o = func_001D78D0(e);
    ROT_MATRIX(m, rot);
    for (i = 0; i < 3; i++)
        m[3][i] = m[3][i] + pos[i];
    vu0_rot_y(m, *(float *)(p + 0x2C));
    for (i = 0; i < 3; i++)
        m[3][i] = m[3][i] + ((float *)(p + 0x30))[i];
    SP_LIST = 0xB;
    if (o != 0) {
        u32 f = ((u32 *)PS2_PTR(0x0040C9F0))[c];

        *(u32 *)(o + 0x14) = PS2_ADDR(func_001C7DB0(((u16 *)PS2_PTR(0x0040C940))[b], &m[0][0], PLAYER_FLAGS(f)));
    }
}

/* 0x001D8590, 0x3A8 bytes. Event command: spark object `e` follows the shared spark point
 * (0x007309F0: position read here, then velocity +0x10 and acceleration +0x20) with event
 * model `a` (flags of entry `b`); the position is turned into the event's frame (angle +0x2C,
 * origin +0x30). The object goes to state 1. */
void func_001D8590(u8 *p)
{
    u16 a, b, e;
    u8 *o;
    float *s = (float *)PS2_PTR(0x007309F0), m[4][4];
    int r, c;

    ARG(p, &a);
    ARG(p, &b);
    ARG(p, &e);
    o = func_001D78D0(e);
    if (o == 0)
        return;
    ARG(p, &s[0]);
    ARG(p, &s[1]);
    ARG(p, &s[2]);
    s[3] = 1.0f;
    ARG(p, &s[4]);
    ARG(p, &s[5]);
    ARG(p, &s[6]);
    s[7] = 0.0f;
    ARG(p, &s[8]);
    ARG(p, &s[9]);
    ARG(p, &s[10]);
    s[11] = 0.0f;
    for (r = 0; r < 4; r++)
        for (c = 0; c < 4; c++)
            m[r][c] = r == c ? 1.0f : 0.0f;
    vu0_rot_y(m, *(float *)(p + 0x2C));
    mul_vm(s, s, &m[0][0]);
    for (c = 0; c < 4; c++)
        s[c] = s[c] + ((float *)(p + 0x30))[c];
    SP_LIST = 0xB;
    *(u32 *)(o + 0x1C) = PS2_ADDR(func_001C84B0(((u16 *)PS2_PTR(0x0040C940))[a], (u8 *)s, 0x00730A00,
                                                PLAYER_FLAGS(((u32 *)PS2_PTR(0x0040C9F0))[b])));
    o[0x27] = 1;
}

/* 0x001DBAD0, 0x74 bytes. The player's item model record with id `k` (0x18 bytes, four of
 * them): the existing one, else a free one taken (+0x17 in use, +0x14 id); 0 for none. */
u8 *func_001DBAD0(short k)
{
    u8 *r = func_001DBA70(k);
    int i;

    if (r != 0)
        return r;
    r = (u8 *)PS2_PTR(*(u32 *)PS2_PTR(0x0045D3F8 + PLAYER_NO * 4));
    for (i = 0; i < 4; i++, r += 0x18) {
        if (r[0x17] == 0) {
            r[0x17] = 1;
            *(short *)(r + 0x14) = k;
            return r;
        }
    }
    return 0;
}

/* 0x001DBBC0, 0x34 bytes. Item model record `k` shows item `item` (+0x16): actors taken for
 * its five parts (func_002AD760). */
void func_001DBBC0(short k, int item)
{
    u8 *r = func_001DBAD0(k);

    if (r != 0) {
        r[0x16] = (u8)item;
        func_002AD760(r[0x16], (unsigned char **)r);
    }
}

/* 0x001DBD50, 0x2F0 bytes. Pushes the points of rope `o` (+0x10 the points, +0x1C their count)
 * out of the capsule (radius 17.4) along the actor's bone from node 0x11 to twice the way to
 * node 0x10; the actor is the event actor of record `r`'s second end (+8, its +0x14). */
void func_001DBD50(u8 *r, u8 *o)
{
    u8 *actor = EV_ACTOR(*(u16 *)((u8 *)PS2_PTR(*(u32 *)(r + 8)) + 0x14));
    float *m, a[4], b[4], d[4], e[4], c[4], *pt, t;
    int i, k;

    m = (float *)func_0014F810(actor, 0x11);
    for (i = 0; i < 4; i++)
        a[i] = m[12 + i];              /* (the node matrix times (0, 0, 0, 1)) */
    m = (float *)func_0014F810(actor, 0x10);
    for (i = 0; i < 4; i++)
        b[i] = m[12 + i];
    for (i = 0; i < 4; i++)
        d[i] = (b[i] - a[i]) * 2.0f;
    for (k = 0; k < *(int *)(o + 0x1C); k++) {
        pt = (float *)PS2_PTR(*(u32 *)(o + 0x10)) + k * 4;
        for (i = 0; i < 4; i++)
            e[i] = pt[i] - a[i];
        t = dot3(e, d) / dot3(d, d);
        if (0.0f < t && t < 1.0f) {
            for (i = 0; i < 4; i++)
                c[i] = d[i] * t + a[i];
            for (i = 0; i < 4; i++)
                e[i] = pt[i] - c[i];
            if (sqrtf(dot3(e, e)) < 17.4f) {   /* (distance from the scratchpad zero vector) */
                normalize3(e, e);
                for (i = 0; i < 4; i++)
                    pt[i] = e[i] * 17.4f + c[i];
            }
        }
    }
}

/* 0x001DC040, 0x268 bytes. Rope `o`'s ends each frame: owner record `r` (+0x28); the last point
 * at node 0x15 of `r`'s actor (+0xC) with offset 0x0040CBB0 (y negated for actor kind 0x14),
 * after the capsule push (func_001DBD50); the first point at node 0x11 of the other end's actor
 * with offset 0x0040CBA0 when `o` is `r`'s first rope, else 0x0040CB90. */
void func_001DC040(u8 *o)
{
    const float *ca = (const float *)PS2_PTR(0x0040CB90), *cb = (const float *)PS2_PTR(0x0040CBA0);
    const float *cc = (const float *)PS2_PTR(0x0040CBB0);
    float va[4], vb[4], vc[4], *m, *pts;
    u8 *r = (u8 *)PS2_PTR(*(u32 *)(o + 0x28));
    int i;

    for (i = 0; i < 4; i++) {
        va[i] = ca[i];
        vb[i] = cb[i];
        vc[i] = cc[i];
    }
    m = (float *)func_0014F810(EV_ACTOR(*(u16 *)(r + 0xC)), 0x15);
    func_001DBD50(r, o);
    if (EV_KIND(*(u16 *)(r + 0xC)) == 0x14)
        vc[1] = -vc[1];
    pts = (float *)PS2_PTR(*(u32 *)(o + 0x10));
    mul_vm(pts + (*(int *)(o + 0x1C) - 1) * 4, vc, m);
    m = (float *)func_0014F810(EV_ACTOR(*(u16 *)((u8 *)PS2_PTR(*(u32 *)(r + 8)) + 0x14)), 0x11);
    mul_vm((float *)PS2_PTR(*(u32 *)(o + 0x10)), *(u32 *)r == PS2_ADDR(o) ? vb : va, m);
}

/* 0x001EB2E0, 0x348 bytes. Moves troop `o`'s position (+0x30) toward point `p` by the time
 * since +0x6C (clock 0x00669F9C) times its speed (func_00349CA0) times 1.2, distances measured
 * as max + min / 2; far targets (over 10000) scale the step, and when 10000 or more away it
 * also faces the point (+0x20). Flags +0x84: 0x40 moved, 0x80 still far. Not in the modes of
 * settings flags 0x10000008. */
void func_001EB2E0(u8 *o, float *p)
{
    float step, d1, d2, dx, dz, cur[2], goal[2], *src;
    int far = 0;

    if ((SETTINGS_FLAGS & 0x10000008) != 0)
        return;
    d1 = (float)(*(int *)PS2_PTR(0x00669F9C) - *(int *)(o + 0x6C));
    step = 1.2f * (d1 * func_00349CA0(o));
    src = (float *)(o + ((*(u32 *)(o + 0x80) & 0x20000) != 0 ? 0x30 : 0x28));
    goal[0] = src[0];
    goal[1] = src[1];
    cur[0] = ((float *)(o + 0x30))[0];
    cur[1] = ((float *)(o + 0x30))[1];
    dx = cur[0] - p[0];
    dx = dx < 0.0f ? -dx : dx;
    dz = cur[1] - p[1];
    dz = dz < 0.0f ? -dz : dz;
    if (dx < dz)
        d1 = 0.0f + dz + 0.5f * dx;
    else
        d1 = 0.0f + dx + 0.5f * dz;
    dx = goal[0] - p[0];
    dx = dx < 0.0f ? -dx : dx;
    dz = goal[1] - p[1];
    dz = dz < 0.0f ? -dz : dz;
    if (dx < dz)
        d2 = 0.0f + dz + 0.5f * dx;
    else
        d2 = 0.0f + dx + 0.5f * dz;
    if (!(d2 <= 10000.0f)) {
        far = 1;
        d1 = d1 * (5000.0f / d2);
    }
    if (!(func_0018C3F0(cur, p) < 10000.0f)) {
        float a = vu0_angle(p[0] - cur[0], p[1] - cur[1]);

        if (PI_F < a)
            a = a - TWO_PI_F;
        else if (!(-PI_F < a))
            a = TWO_PI_F + a;
        *(float *)(o + 0x20) = a;
    }
    if (d1 < step) {
        ((float *)(o + 0x30))[0] = p[0];
        ((float *)(o + 0x30))[1] = p[1];
        far = 0;
    } else {
        float k = step / d1;

        goal[0] = 0.0f + cur[0] + k * (p[0] - cur[0]);
        goal[1] = 0.0f + cur[1] + k * (p[1] - cur[1]);
        ((float *)(o + 0x30))[0] = goal[0];
        ((float *)(o + 0x30))[1] = goal[1];
    }
    *(u32 *)(o + 0x84) |= 0x40;
    if (far != 0)
        *(u32 *)(o + 0x84) |= 0x80;
    else
        *(u32 *)(o + 0x84) &= ~0x80u;
}

/* 0x001EC530, 0x88 bytes, matching. Troop `o`'s order step by its order kind (+0x7B). */
void func_001EC530(u8 *o)
{
    switch (o[0x7B]) {
    case 0:
        func_001EC4E0((int)PS2_ADDR(o));
        break;
    case 1:
        func_001EC450(o);
        break;
    case 2:
        func_001EC3C0(o);
        break;
    case 3:
        func_001EC380(o);
        break;
    case 4:
        break;
    case 5:
        func_001EC2A0((int)PS2_ADDR(o));
        break;
    }
}

/* The point (x, z) of cell bytes c: its centre (cells of 1000). */
static void cell_centre(float *out, const u8 *c)
{
    out[0] = 0.0f + 500.0f + 1000.0f * (float)c[0];
    out[1] = 0.0f + 500.0f + 1000.0f * (float)c[1];
}

/* 0x001ED580, 0x374 bytes. Troop `o` follows its target troop (+0): when the target is active
 * (flag 1 without 0x08C40002) its target point +0x1C is taken over and `o`'s goal (+0x38) set:
 * the target's goal (or position), for order kind 5 the centre of a cell picked by
 * func_001F1640 near it; when that cell is near `o`'s own (+0x46, func_0018C420 < 5) `o` stays
 * where it is, else the centre of another cell picked near it. A target with flag 0x800000
 * gives a target point from func_001EE210. 1 when `o` got an order. */
int func_001ED580(u8 *o)
{
    u8 *t, big[2], cell[2], big2[2];
    union { short s; u8 b[2]; } w;
    float goal[2], pt[2], *src;
    u32 tf;
    int ok = 0, x, z;

    if (*(u32 *)o == 0)
        return 0;
    t = (u8 *)PS2_PTR(*(u32 *)o);
    tf = *(u32 *)(t + 0x80);
    if ((tf & 1) != 0 && (tf & 0x08C40002) == 0)
        ok = 1;
    if (ok == 0) {
        if ((tf & 0x800000) == 0)
            return 0;
        *(int *)(o + 0x1C) = func_001EE210((int)PS2_ADDR(o));
        *(u32 *)(o + 0x84) |= 0x10;
        return 1;
    }
    *(u32 *)(o + 0x1C) = *(u32 *)(t + 0x1C);
    if (*(u32 *)(t + 0x1C) != 0)
        *(u32 *)(o + 0x84) |= 0x10;
    if (*(float *)(t + 0x38) == 0.0f) {
        src = (float *)(t + ((*(u32 *)(t + 0x80) & 0x20000) != 0 ? 0x30 : 0x28));
        goal[0] = src[0];
        goal[1] = src[1];
    } else {
        goal[0] = ((float *)(t + 0x38))[0];
        goal[1] = ((float *)(t + 0x38))[1];
    }
    if (o[0x7B] == 5) {
        big[0] = (u8)((int)goal[0] / 5000);
        big[1] = (u8)((int)goal[1] / 5000);
        func_001F1640(big, &w.s);
        cell_centre(pt, w.b);
    } else {
        pt[0] = goal[0];
        pt[1] = goal[1];
    }
    x = (int)pt[0];
    z = (int)pt[1];
    cell[0] = (u8)(x / 1000);
    cell[1] = (u8)(z / 1000);
    w.s = *(short *)(o + 0x46);
    if (func_0018C420(w.b, cell) < 5) {
        src = (float *)(o + ((*(u32 *)(o + 0x80) & 0x20000) != 0 ? 0x30 : 0x28));
        ((float *)(o + 0x38))[0] = src[0];
        ((float *)(o + 0x38))[1] = src[1];
        *(u32 *)(o + 0x84) |= 0x10;
    } else {
        big2[0] = (u8)(x / 5000);
        big2[1] = (u8)(z / 5000);
        func_001F1640(big2, &w.s);
        if (cell[0] == w.b[0] && cell[1] == w.b[1])
            func_001F1640(big2, &w.s);
        cell_centre(pt, w.b);
        ((float *)(o + 0x38))[0] = pt[0];
        ((float *)(o + 0x38))[1] = pt[1];
        *(u32 *)(o + 0x84) |= 0x10;
    }
    return 1;
}

/* 0x001EE9C0, 0x1AC bytes. Gives troop `o` order kind `k` (+0x7B): kinds 3 and 4 (hold) take
 * its own position as goal (+0x38) with its cell (+0x48, cells of 1000) and big cell (+0x44,
 * of 5000), flags +0x84 0x100000 without 0x80000; other kinds clear the goal, cells and target
 * point (+0x1C). Flag 0x10 (order changed) always. */
void func_001EE9C0(u8 *o, u8 k)
{
    float *src, x, z;

    o[0x7B] = k;
    if (k == 4 || k == 3) {
        src = (float *)(o + ((*(u32 *)(o + 0x80) & 0x20000) != 0 ? 0x30 : 0x28));
        ((float *)(o + 0x38))[0] = src[0];
        ((float *)(o + 0x38))[1] = src[1];
        *(u32 *)(o + 0x84) |= 0x10;
    }
    if (k == 4 || k == 3) {
        src = (float *)(o + ((*(u32 *)(o + 0x80) & 0x20000) != 0 ? 0x30 : 0x28));
        x = src[0];
        z = src[1];
        ((float *)(o + 0x38))[0] = x;
        ((float *)(o + 0x38))[1] = z;
        *(u32 *)(o + 0x84) |= 0x10;
        o[0x44] = (u8)((int)x / 5000);
        o[0x45] = (u8)((int)z / 5000);
        o[0x48] = (u8)((int)x / 1000);
        o[0x49] = (u8)((int)z / 1000);
        *(u32 *)(o + 0x84) = (*(u32 *)(o + 0x84) & 0xFFF7FFFF) | 0x100000;
    } else {
        *(u32 *)(o + 0x38) = 0;
        *(u32 *)(o + 0x3C) = 0;
        *(u32 *)(o + 0x84) |= 0x10;
        o[0x44] = 0;
        o[0x45] = 0;
        *(u32 *)(o + 0x1C) = 0;
        *(u32 *)(o + 0x84) |= 0x10;
        o[0x48] = 0;
        o[0x49] = 0;
    }
}
