/*
 * duel_parts.c - a two-player battle sequence (0x00259740), the flashing player markers
 * (0x0025B880) and an officer list window of the Empire screens (0x00298A00).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_PARTS_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_001C8620
#define SW2E_OWN_PROTO_func_00164440
#define SW2E_OWN_PROTO_func_002C4C50
#endif
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_00254C60(u8 *o, u8 *cam);
void func_00254610(float f, u8 *unit);
void func_0017AA80(u8 *cam, int b);
char *func_00120928(char *to, const char *from);  /* strcpy */
float vu0_sin(float a);                       /* VU0 micro subroutine 0x00 */

/* Scratchpad words. */
#define SPAD32(a) (*(int *)PS2_PTR(a))

/* A GS XYZ value (z in bits 32-47) and a GS UV value, built as the original does (each part is a
 * sign-extended 32-bit int). */
static u64 gs_xyz(int x, int y, u32 z)
{
    return (u64)(long long)x | ((u64)(long long)y << 16) | ((u64)z << 32);
}

static u64 gs_uv(int u, int v)
{
    return (u64)(long long)u | ((u64)(long long)v << 16);
}

/* A 480-line coordinate on the 448-line screen. */
static int screen_y(int y)
{
    return (y * 640 / 480) * 448 / 512;
}

/* ---- the battle sequence of two players (0x00259740) ---- */

/* A running sequence: +0 kind, +4 player being run (0/1), +8 frame time, +0xC the players' step
 * timers, +0x24 their steps, +0x38 four unit addresses, +0x5C a float per unit, +0x6C steps to
 * restart (bit per slot), +0x6D busy, +0x90 / +0xC0 two views, +0x150 / +0x270 / +0x5D0 effect
 * slots. */
#define SEQ_BIT(k) (1 << (k))
typedef struct Seq {
    int kind;
    int idx;
    float dt;
    float timer[4];
    float t1C;
    float t20;
    int step[4];
    int place;
    ps2ptr unit[4];
    int f48;
    float f4C[4];
    float dist[4];
    u8 restart;
    u8 busy;
    u8 pad6E[0x22];
    u8 view0[0x30];
    u8 view1[0x90];
    u8 fx0[0x120];
    u8 fx1[0x360];
    u8 fx2[0x120];
} Seq;

typedef struct { float v[10][8]; } PlaceSet;         /* 0x140 bytes */
typedef struct { u8 b[0x1C0]; u8 eye[0x80]; } SeqCam;    /* 0x240 bytes */
typedef struct { u8 b[0x120]; } FxSlot;
typedef struct { int w[0x3C]; } FollowCam;            /* 0xF0 bytes */
typedef struct { u8 b[0x630]; } SeqUnit;
typedef struct {
    signed char f0 : 1;
    signed char f1 : 1;
    signed char f2 : 1;
    signed char f3 : 1;
    signed char f4 : 1;
    signed char f5 : 1;
    signed char f6 : 1;
    signed char f7 : 1;
} SFlags8;

extern PlaceSet g_0076E9C0_s[];          /* the players' camera places */
extern SeqCam g_005B4BC0_s[];            /* the cameras */
extern float g_00410AD0_s[][4];          /* the effects' places */
extern FxSlot g_0072CEB0_s[];
extern FollowCam g_005B49E0_s[];
extern SeqUnit g_00574DE0_s[];           /* the units */
extern u32 g_00669F60_s[4];              /* settings flags */
extern int g_0045CC80;
extern u32 g_0072C750_s[][2];            /* the players' lasting marks */
extern u8 g_0076EE60[];
extern float g_0076EC60_f[4];
extern float g_0076EC64_f[4];
extern float g_0076EC68_f[4];
extern float g_0076EC6C_f[4];
extern float g_0076EC70_f[4];
extern float g_0076EC74_f[4];
extern float g_0076EC78_f[4];
extern float g_0076EC7C_f[4];
extern float g_005B4D80_f[4];
extern float g_005B4D84_f[4];
extern float g_005B4D88_f[4];
extern float g_005B4D8C_f[4];
extern float g_005B4D90_f[4];
extern float g_005B4D94_f[4];
extern float g_005B4D98_f[4];
extern float g_005B4D9C_f[4];
extern float g_005B4DE0_f[4];
extern float g_005B4DE4_f[4];
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;              /* the camera the effects use */
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#else
extern u8 *g_0045D2C0;
#endif
#define EFFECT_CAM (g_0045D2C0 + 0x1C0)
#define SP_LAYER (*(int *)PS2_PTR(0x70000D60))      /* (scratchpad) the effect layer */

#ifdef SW2E_PC
#define FX_PLACE(p) ((int)PS2_ADDR(p))
#define FOLLOW_CAM(cam, dt, a) func_00164440(dt, a, cam)
#else
/* (the PS2 callers see a pointer for the effect's place, and the camera before the floats) */
void func_001C8620(u8 *o, int id, u8 *cam, float *place, u32 flags);
void func_00164440(int *cam, float dt, float a);
#define FX_PLACE(p) (p)
#define FOLLOW_CAM(cam, dt, a) func_00164440(cam, dt, a)
/* Only this file's callers see these on the PS2: they keep registers across the calls. */
static int func_002540A0(void);
static int func_00254550(int param_1);
static void func_00254580(int param_1, int param_2);
static void func_00258050(u8 *o);
#endif

/* 0x002540A0, 0xC bytes, matching. The camera of the closing effect. */
int func_002540A0(void)
{
    return PS2_ADDR(g_0076EE60);
}

/* 0x00254550, 0x30 bytes, matching. The number of units of a sequence. */
int func_00254550(int param_1)
{
    int iVar1;
    u32 uVar2;

    iVar1 = 0;
    uVar2 = 0;
    do {
        if (*(int *)PS2_PTR((param_1 + 0x38)) != 0) {
            iVar1 = iVar1 + 1;
        }
        uVar2 = uVar2 + 1;
        param_1 = param_1 + 4;
    } while (uVar2 < 4);
    return iVar1;
}

/* 0x00254580, 0x40 bytes, matching. Takes unit `param_2` out of a sequence. */
void func_00254580(int param_1, int param_2)
{
    int iVar1;

    if ((u32)param_2 < 3) {
        iVar1 = param_1 + param_2 * 4;
        do {
            if ((u32)param_2 < 3) {
                *(u32 *)PS2_PTR((iVar1 + 0x38)) = *(u32 *)PS2_PTR((iVar1 + 0x3C));
            }
            param_2 = param_2 + 1;
            iVar1 = iVar1 + 4;
        } while ((u32)param_2 < 3);
    }
    *(u32 *)PS2_PTR((param_1 + 0x44)) = 0;
}

typedef struct { long long a, b; } Quad;

static inline u8 *seq_unit(u8 *o, u32 k)
{
    return (u8 *)PS2_PTR(*(ps2ptr *)(o + k * 4 + 0x38));
}

static inline u8 *seq_keep(u8 *o, u32 k)
{
    return o + k * 0x10;
}

/* 0x00258050, 0x68 bytes. Keeps the places of the sequence's units: +0x40 at +0xB70, +0x90 at
 * +0xBB0, +0x50 at +0xBF0 (the original copies quadwords). */
void func_00258050(u8 *o)
{
    int k;
    u8 *u;
    u8 *d;
    Quad *p;
    Quad *q;

    for (k = 0; k < 4; k++) {
        u = seq_unit(o, k);
        if (u != 0) {
            d = seq_keep(o, k);
            q = (Quad *)(d + 0xB70); p = (Quad *)(u + 0x40);
            *q = *p;
            q = (Quad *)(d + 0xBB0); p = (Quad *)(u + 0x90);
            *q = *p;
            q = (Quad *)(d + 0xBF0); p = (Quad *)(u + 0x50);
            *q = *p;
        }
    }
}

/* The end effect of a unit of kind `kind` (+0x182). */
static inline int seq_effect(int kind)
{
    if (kind == 2)
        return 0x15E;
    if (kind == 1)
        return 0x159;
    return 0x154;
}

/* Player `k`'s next step. */
static inline void next_step(Seq *s, int k)
{
    s->step[k]++;
    s->timer[k] = 0.0f;
}

/* The kind byte of unit `u` (+0x110 record, +0x1C), 0x6A without a record. */
static inline u8 kind_of(u8 *u)
{
    return *(ps2ptr *)(u + 0x110) != 0 ? ((u8 *)PS2_PTR(*(ps2ptr *)(u + 0x110)))[0x1C] : 0x6A;
}

/* The two marks of a player's unit `u` of kind `kind` (2: two, 1: one). */
static inline void put_marks(u8 *u, int kind, u32 flags)
{
    if (kind == 2) {
        SP_LAYER = 9;
        flags |= 0x325;
        g_0072C750_s[u[0x14E]][0] = PS2_ADDR(func_001C8340(0x168, EFFECT_CAM, 0, flags));
        g_0072C750_s[u[0x14E]][1] = PS2_ADDR(func_001C8340(0x168, EFFECT_CAM, 0, flags));
    } else if (kind == 1) {
        SP_LAYER = 9;
        g_0072C750_s[u[0x14E]][0] = PS2_ADDR(func_001C8340(0x167, EFFECT_CAM, 0, flags | 0x325));
        g_0072C750_s[u[0x14E]][1] = 0;
    }
}

/* Bit 5 of +0x19D. */
static inline void set_19D_5(u8 *u, int v)
{
    ((SFlags8 *)(u + 0x19D))->f5 = v;
}

/* 0x00259740, 0xE10 bytes, matching. One frame of a sequence shown for two players (a duel or joint
 * special attack?): each player runs its own step machine (+0x24 for the first, +0x28 for the
 * second: wait, effects 0x221/0x324, camera move, unit gathering, end), then every unit, and the
 * bodyguards of the player whose unit kind is 4, get their frame (func_0015EE10) with a time
 * scaled by the step. Returns 1. */
int func_00259740(u8 *o)
{
    float dt1;
    float dt2;
    float dt_guards;
    int kind;
    int effect;
    u8 *u;
    int id;
    int k;
    u32 j;
    int q;
    u8 *lead;
    u8 *un;
    int m;
    int n;
    int flag;
    u32 flags;
    u8 *first;
    Seq *s = (Seq *)o;
    int ids[4] = {0x164, 0x164, 0x165, 0x166};
    u8 *u1 = (u8 *)PS2_PTR(s->unit[0]);
    u8 *u2 = (u8 *)PS2_PTR(s->unit[1]);

    if ((u32)s->step[0] < 5) {
        s->idx = 0;
        func_00254470((u8 *)PS2_PTR(func_00254080(0)), g_0076E9C0_s[u1[0x14E]].v[s->idx], u1, u1 + 0x40);
        s->idx = 1;
        func_00254470((u8 *)PS2_PTR(func_00254080(1)), g_0076E9C0_s[u2[0x14E]].v[s->idx], u2, u2 + 0x40);
    }
    dt1 = s->dt;
    dt2 = dt1;
    kind = u1[0x182];
    effect = seq_effect(kind);
    id = ids[func_00254550((int)PS2_ADDR(o)) - 1];
    for (k = 0; k < 4; k++) {
        if (s->restart & SEQ_BIT(k)) {
            s->step[k] = 0;
            s->restart &= (u8)~SEQ_BIT(k);
        }
    }

    /* The first player. */
    s->idx = 0;
    n = u1[0x14E];
    flags = n == 0 ? 0x40 : 0x80;
    switch (s->step[0]) {
    case 0:
        next_step(s, 0);
        break;
    case 1:
        if (25.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 2:
        /* (the original tests the second player's number here) */
        if (u2[0x14E] < 2) {
            SP_LAYER = 7;
            func_001C8620(s->fx0, id, g_005B4BC0_s[u1[0x14E]].eye, FX_PLACE(g_00410AD0_s[s->idx]), flags | 0x221);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[u1[0x14E]].b, 0x145, g_005B4BC0_s[u1[0x14E]].eye, 0, flags | 0x324);
        } else {
            SP_LAYER = 7;
            func_001C8620(s->fx0, id, g_005B4BC0_s[0].eye, FX_PLACE(g_00410AD0_s[s->idx]), 0x261);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[0].b, 0x145, g_005B4BC0_s[0].eye, 0, 0x364);
        }
        next_step(s, 0);
        break;
    case 3:
        dt1 *= 0.054545455f;             /* 3 / 55 */
        func_0020EFF0(s->dt, s->view0);
        if (55.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 4:
        dt1 = 0.0f;
        flag = 0;
        if (s->step[1] == 4) {
            flag = 1;
        } else if (25.0f <= s->timer[0] && s->step[1] == 8) {
            if ((u32)func_00254550((int)PS2_ADDR(o)) > 2) {
                func_00254580((int)PS2_ADDR(o), 1);
                flag = 1;
            }
        } else {
            break;
        }
        if (flag) {
            func_00258050(o);
            first = (u8 *)PS2_PTR(s->unit[0]);
            if (func_00254550((int)PS2_ADDR(o)) == 2) {
                if (first != 0) {
                    for (j = 0; j < 4; j++) {
                        u = (u8 *)PS2_PTR(s->unit[j]);
                        if (u != 0) {
                            s->dist[j] = func_002545C0(u);
                            if (u != first)
                                func_00254A60(first, u);
                        }
                    }
                }
                func_00254C60(o, g_005B4BC0_s[0].b);
            } else {
                func_00257CD0(o);
                func_00258310(o, g_005B4BC0_s[0].b);
            }
            s->busy = 1;
            id = ids[func_00254550((int)PS2_ADDR(o)) - 1];
            SP_LAYER = 7;
            func_001C8620(s->fx2, id, (u8 *)PS2_PTR(func_002540A0()), FX_PLACE(g_00410AD0_s[0]), 0x221);
            next_step(s, 0);
            if (func_00254550((int)PS2_ADDR(o)) == 2)
                s->timer[0] = 60.0f;
        } else {
            set_19D_5(u1, 0);
            func_00258050(o);
            next_step(s, 0);
            next_step(s, 0);
        }
        break;
    case 5:
        dt1 = 0.0f;
        func_002586E0(o, g_005B4BC0_s[0].b);
        if (120.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 6:
        s->t20 = 15.0f + s->t1C;
        if (g_00669F60_s[0] & 2)
            func_0017AA80(g_005B4BC0_s[0].b, 0);
        else
            func_0017A920(g_005B4BC0_s[0].b);
        g_005B4D80_f[0] = g_0076EC60_f[0];
        g_005B4D84_f[0] = g_0076EC64_f[0];
        g_005B4D88_f[0] = g_0076EC68_f[0];
        g_005B4D8C_f[0] = 1.0f;
        g_005B4D90_f[0] = g_0076EC6C_f[0];
        g_005B4D94_f[0] = g_0076EC70_f[0];
        g_005B4D98_f[0] = g_0076EC74_f[0];
        g_005B4D9C_f[0] = 1.0f;
        g_005B4DE4_f[0] = g_0076EC78_f[0];
        g_005B4DE0_f[0] = g_0076EC7C_f[0];
        s->busy = 0;
        g_0045CC80 = 8;
        func_00254610(s->f4C[0], u1);
        SP_LAYER = 0;
        func_001C8780(effect, (int)PS2_ADDR(u1), 10, flags | 0x208);
        func_00253300(4, u1);
        put_marks(u1, kind, flags);
        func_002580C0(o);
        next_step(s, 0);
        g_00669F60_s[0] &= ~0x200;
        break;
    case 7:
        FOLLOW_CAM(g_005B49E0_s[n].w, s->dt, 50.0f);
        break;
    }

    /* The second player. */
    s->idx = 1;
    n = u2[0x14E];
    flags = n == 0 ? 0x40 : 0x80;
    switch (s->step[1]) {
    case 0:
        next_step(s, 1);
        break;
    case 1:
        if (25.0f <= s->timer[1])
            next_step(s, 1);
        break;
    case 2:
        if (n < 2) {
            SP_LAYER = 7;
            func_001C8620(s->fx1, id, g_005B4BC0_s[u2[0x14E]].eye, FX_PLACE(g_00410AD0_s[s->idx]), flags | 0x221);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[u2[0x14E]].b, 0x145, g_005B4BC0_s[u2[0x14E]].eye, 0, flags | 0x324);
        } else {
            SP_LAYER = 7;
            func_001C8620(s->fx1, id, g_005B4BC0_s[0].eye, FX_PLACE(g_00410AD0_s[s->idx]), 0x2A1);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[1].b, 0x145, g_005B4BC0_s[0].eye, 0, 0x3A4);
        }
        next_step(s, 1);
        break;
    case 3:
        dt2 *= 0.054545455f;
        func_0020EFF0(s->dt, s->view1);
        if (*(float *)(s->view1 + 0x20) <= 0.0f)
            g_00669F60_s[0] |= 0x200;
        if (55.0f <= s->timer[1])
            next_step(s, 1);
        break;
    case 4:
        dt2 = 0.0f;
        next_step(s, 1);
        if (func_00254550((int)PS2_ADDR(o)) == 2)
            s->timer[1] = 60.0f;
        break;
    case 5:
        dt2 = 0.0f;
        if (120.0f <= s->timer[1]) {
            s->step[1]++;
            s->timer[1] = dt2;
        }
        break;
    case 6:
        SP_LAYER = 0;
        func_001C8780(effect, (int)PS2_ADDR(u2), 10, flags | 0x208);
        func_00253300(4, u2);
        if (u2[0x14E] < 2)
            put_marks(u2, kind, flags);  /* (the first player's unit kind) */
        func_00254610(s->f4C[1], u2);
        next_step(s, 1);
        break;
    case 7:
        if (n < 2)
            FOLLOW_CAM(g_005B49E0_s[n].w, s->dt, 50.0f);
        break;
    default:
        dt2 = 0.0f;
        break;
    }

    /* Every unit's frame; the second one runs on the second player's time. */
    for (k = 0; k < 4; k++) {
        un = (u8 *)PS2_PTR(s->unit[k]);
        if (un != 0) {
            func_00150290(un, (const float *)PS2_PTR(0x700000C0), 0);
            if (k != 0 && un[0x14E] < 2) {
                func_00177530(un[0x14E]);
                *(u32 *)(un + 0x13C) &= 4;
            }
            if (k == 1)
                func_0015EE10(dt2, 1.0f, un);
            else
                func_0015EE10(dt1, 1.0f, un);
        }
    }

    /* The bodyguards of the player whose unit kind is 4. */
    if (kind_of(u1) == 4) {
        dt_guards = dt1;
        lead = u1;
    } else if (kind_of(u2) == 4) {
        dt_guards = dt2;
        lead = u2;
    } else {
        lead = 0;
    }
    if (lead != 0) {
        for (q = 0; q < 3; q++) {
            u8 *g = g_00574DE0_s[q + (lead[0x14E] * 3 + 0x89)].b;

            if (g != 0 && ((SFlags8 *)(g + 0x198))->f1 && g[0x15A] == 3)
                func_0015EE10(dt_guards, 1.0f, g);
        }
    }

    func_0020F040((float *)s->view0, (u8 *)PS2_PTR(func_00254080(0)), u1[0x14E], 1);
    func_0020F040((float *)s->view1, (u8 *)PS2_PTR(func_00254080(1)), u2[0x14E], 1);
    func_001C8A00();
    return 1;
}

/* ---- flashing markers (0x0025B880) ---- */

/* 0x0025B880, 0x5FC bytes. Places the four markers of set `slot` around (x, y) in the sprite
 * packet `pkt` (0xA0 bytes per marker): each marker's frame corners (+0x80 / +0x90), its centre
 * kept at 0x0076F380 / 0x0076F360; a marker turned on this frame (state byte +0x14 of the set at
 * 0x00732570, 1 slow or 2 fast) gets its icon (texture 0x3EE3+) and a grey level that pulses with
 * a sine; then every state byte is cleared. */
void func_0025B880(int slot, u8 *pkt, int x, int y)
{
    u8 *set = (u8 *)PS2_PTR(0x00732570 + slot * 0x1C);
    int i;

    for (i = 0; i < 4; i++) {
        int px = x + *(short *)PS2_PTR(0x0043F540 + i * 4);
        int py = y + *(short *)PS2_PTR(0x0043F542 + i * 4);
        u8 *q = pkt + i * 0xA0;

        *(u64 *)(q + 0x80) = gs_xyz(px * 16 + 0x7000, screen_y(py) * 8 + 0x7900, 0xFFFD);
        *(u64 *)(q + 0x90) =
            gs_xyz((px + 16) * 16 + 0x7000, (screen_y(py) + 0x12) * 8 + 0x7900, 0xFFFD);
        *(int *)PS2_PTR(0x0076F380 + slot * 16 + i * 4) = px + 8;
        *(int *)PS2_PTR(0x0076F360 + slot * 16 + i * 4) = screen_y(py + 8);
        if (set[0x14 + i] == 0) {
            *(u64 *)(q + 0xD0) = 0;
            *(u64 *)(q + 0xE0) = 0;
            *(int *)(set + 4 + i * 4) = 0;
        } else {
            u8 *icon = (u8 *)PS2_PTR(0x0043F550 + i * 6);   /* u, v, texture */
            int u = *(u16 *)icon, v = *(u16 *)(icon + 2);
            int *time = (int *)(set + 4 + i * 4);
            int period = set[0x14 + i] == 2 ? 25 : 50;
            int grey;

            *(u64 *)(q + 0xB8) =
                func_00106C90(*(u64 *)PS2_PTR(0x0068F0F0), *(u16 *)(icon + 4) + 0x3EE3);
            *(u64 *)(q + 0xC8) = gs_uv(u << 4 | 8, v << 4 | 8);
            *(u64 *)(q + 0xD8) = gs_uv((u + 16) * 16 | 8, (v + 16) * 16 | 8);
            *(u64 *)(q + 0xD0) = gs_xyz(px * 16 + 0x7000, screen_y(py) * 8 + 0x7900, 0xFFFD);
            *(u64 *)(q + 0xE0) =
                gs_xyz((px + 16) * 16 + 0x7000, (screen_y(py) + 0x12) * 8 + 0x7900, 0xFFFD);
            *time = *time % period;
            grey = (int)(vu0_sin(3.1415927f * (float)*time / (float)period) * 95.0f) + 0x20;
            *(u64 *)(q + 0xC0) = (u64)(long long)grey << 24 | (u64)(long long)grey << 16 |
                                 (u64)(long long)grey | (u64)(long long)grey << 8 |
                                 0x3F80000000000000ULL;
            *time = (*time + 1) % period;
        }
        set[0x14 + i] = 0;
    }
}

/* ---- an officer list window (0x00298A00) ---- */

typedef struct { int x0, y0, x1, y1; } MapRect;
typedef struct { u8 b[0x68]; } GroupRec;
typedef struct { u8 u0[0x283]; u8 b0 : 1, b1 : 1, b2 : 1, b3 : 5; u8 u284[0xC]; } MapSide;
extern MapSide g_0073DA20_s[];
extern u8 g_00772D30_b[];
extern int g_00772D4C_b[4];
extern int g_00669DB8_b[4];
extern int g_00669DC0_b[8];
extern int g_00669F98_b[4];
extern u8 g_00669FB3_b[16];
extern const MapRect g_00440B70_r[2];
extern const float g_00440B90_f[4], g_00440B94_f[4];
extern GroupRec g_006A1D58_g[];
extern int g_0056CCA4_c[4], g_0056CCA8_c[4], g_0056CCAC_c[4], g_0056CCB0_c[4];
extern float g_0056CCC0_f[4], g_0056CCC4_f[4];
extern u64 g_0068F0F8_q[4];
#define LIST_COLOUR(c) do { g_0056CCA4_c[0] = (c); g_0056CCA8_c[0] = (c); g_0056CCAC_c[0] = (c); g_0056CCB0_c[0] = (c); } while (0)
#define LIST_SIZE(s) do { g_0056CCC0_f[0] = (s); g_0056CCC4_f[0] = (s); } while (0)
#define LIST_MAP (g_00669DB8_b[0] == 2 ? g_00669DC0_b[g_00669F98_b[0] % 5] : g_00669DC0_b[0])
#define LIST_XYZ(x, y) ((u64)(long long)((x) * 16 + 0x7000) | (u64)(long long)((y) / SPAD32(0x70000154) + 0x8000) << 16 | (u64)0xFFFE << 32)
#define LIST_Y(y) ((y) * 0x280 / 0x1E0 * 0x1C0 / 0x200)
#define LIST_UV(u, v) ((u64)(long long)((u) << 4 | 8) | (u64)(long long)((v) << 4 | 8) << 16)
#define LIST_BLEND(v) do { u64 *b_ = (u64 *)func_001050F0(); b_[2] = (v); b_[3] = 0x43; func_00105230((u8 *)b_, layer); } while (0)
#define LIST_ARROW_TEX(k) do { \
    p = (u64 *)func_00105860(func_00106C90(g_0068F0F8_q[0], sprites[k][2] + 0x3F53), 0); \
    p[3] = func_00106C90(g_0068F0F8_q[0], sprites[k][2] + 0x3F53); } while (0)
#define LIST_ARROW(k, a, x0, x1) do { \
    v = sprites[k][1]; u = sprites[k][0]; \
    p[4] = (long long)(int)((a) & 0xFF) << 24 | 0x3F80000000808080ULL; \
    p[5] = LIST_UV(u, v); \
    p[7] = LIST_UV(u + 0xF, v + 0xF); \
    p[6] = LIST_XYZ(x0, LIST_Y(y + 3) * 16 - 0xE00); \
    p[8] = LIST_XYZ(x1, LIST_Y(y + 0x13) * 16 - 0xE00); } while (0)
static inline int in_side_map(float fx, float fy)
{
    int i;

    if (LIST_MAP == 3 || LIST_MAP == 4) {
        for (i = 0; i < 2; i++) {
            if (fx > g_00440B70_r[i].x0 && fx < g_00440B70_r[i].x1 && fy > g_00440B70_r[i].y0 && fy < g_00440B70_r[i].y1)
                return 1;
        }
    }
    return 0;
}

static inline float *mark_place(u8 *officer, float *pos, int inside, int fixed)
{
    if (inside != 0 && fixed != 0) {
        pos[0] = g_00440B90_f[0];
        pos[1] = g_00440B94_f[0];
        return pos;
    }
    func_00291F10(officer, pos);
    return pos;
}

#ifdef SW2E_PC
#define LIST_TITLE func_002C4C50
#else
/* (the callers see the float last) */
void func_002C4C50(char *text, int x, int y, int w, int layer, int a, int kind, float size);
#define LIST_TITLE(size, text, x, y, w, layer, a, kind) func_002C4C50(text, x, y, w, layer, a, kind, size)
#endif

/* 0x00298A00, 0x118C bytes, matching. Draws a list window at (x, y): its frame (with a scroll bar when
 * `count` officers do not fit in the `shown` rows), the title of list kind `kind`, then one row
 * per shown officer of `list` (32-bit officer addresses; the window starts at `top - cursor`,
 * row `cursor` highlighted): row frame, a status icon, the officer's name. With `marker`, the
 * chosen officer's place on the map (or a fixed place) is shown by func_00295070; with `arrows`,
 * four flashing arrow sprites (page arrows `page`: 1 or 2 lit) are drawn. */
void func_00298A00(int x, int y, int z, int w, int layer, int kind, u8 *list, int count,
                   int shown, int cursor, int top, int page, int alpha, int marker, int arrows)
{
    int sprites[4][3] = {{256, 292, 25}, {432, 336, 25}, {256, 324, 25}, {256, 308, 25}};
    u8 left[3][2] = {{0, 2}, {1, 2}, {0, 3}};
    u8 right[3][2] = {{1, 3}, {0, 3}, {1, 2}};
    int i;
    u8 glow;
    int title_kind;                      /* (unset for other kinds, as in the original) */
    u8 a;
    float *at;
    u8 *officer;
    u8 *group;
    int width_or_y;                      /* the title's width, then a row's y */
    u8 *chosen;
    float mark[4];
    int first;
    u64 *p;
    int v;
    char name[128];
    int scroll;
    int size_w;
    int inside;
    float fx;
    int u;
    float pos[2];
    int size_h;
    float fy;

    scroll = count > shown;
    first = (u8)top - (u8)cursor;
    if (scroll)
        func_001A3460(x + 0xB8, y + 0x1B, z, 0x10, 0x100, (u8)alpha, count, shown, first, layer);
    if (scroll)
        func_002C80A0(x, y, z, 0xD0, 0x18, 0x80, layer);
    else
        func_002C80A0(x, y, z, 0xC0, 0x18, 0x80, layer);
    switch (kind) {
    case 0:
        title_kind = 3;
        break;
    case 1:
        title_kind = 1;
        break;
    case 2:
        title_kind = 4;
        break;
    }
    func_00120928(name, func_00362A20(kind));
    switch (scroll) {
    case 0:
        width_or_y = 0x90;
        break;
    default:
        width_or_y = 0xA0;
        break;
    }
    LIST_TITLE(16.0f, name, x + 0x18, y + 4, width_or_y, layer, 0, title_kind);

    for (i = 0; i < shown; i++) {
        officer = (u8 *)PS2_PTR(((ps2ptr *)list)[first + i]);
        group = func_0034A740(officer);
        width_or_y = y;
        width_or_y += i * 0x18 + 0x18;
        func_002C80A0(x + 8, width_or_y, z, 0xB0, 0x18, 0x80, layer);
        if (i == (u8)cursor)
            func_002C8500(x + 8, width_or_y, z, 0xB0, 0x18, 0x80, layer);
        if (func_0033B3B0((u8 **)group) != 0) {
            func_003B39A0(x + 0x18, width_or_y + 1, layer, 0x14, 0x14,
                          func_002F6850(*(u16 *)func_00338410((GroupRec *)group - g_006A1D58_g)));
        } else if (func_0033B440((u8 **)group) != 0) {
            func_003B51E0(x + 0x18, width_or_y + 1, 0, layer);
        } else if (func_0033B4E0((u8 **)group) != 0) {
            func_003B5240(x + 0x18, width_or_y + 1, 0, layer);
        }
        LIST_COLOUR(6);
        LIST_SIZE(16.0f);
        func_00146B40((const u8 *)func_0019B170(name, ((u16 *)PS2_PTR(*(ps2ptr *)(officer + 8)))[0], ((u16 *)PS2_PTR(*(ps2ptr *)(officer + 8)))[1]),
                      x + 0x2E, width_or_y + 3, 0x7A, 0x10, layer, 0);
        LIST_SIZE(16.0f);
        LIST_COLOUR(5);
    }

    if (marker != 0 && count > 0) {
        chosen = (u8 *)PS2_PTR(((ps2ptr *)list)[(u8)top]);
        if ((*(u32 *)(chosen + 0x84) & 0x8000) || g_0073DA20_s[g_00772D4C_b[0]].b2) {
            func_00295070(x + 0xE, y + 0x13 + ((u8)cursor + 1) * 0x18, 0xA0, 0, layer, kind, 1, 0);
        } else {
            fx = 500.0f + 1000.0f * (int)chosen[0x46];
            fy = 500.0f + 1000.0f * (int)chosen[0x47];
            inside = in_side_map(fx, fy);
            at = mark_place(chosen, pos, inside, g_00669FB3_b[0]);
            func_0019B170(name, ((u16 *)PS2_PTR(*(ps2ptr *)(chosen + 8)))[0], ((u16 *)PS2_PTR(*(ps2ptr *)(chosen + 8)))[1]);
            func_0028EED0(mark, at);
            LIST_SIZE(16.0f);
            func_00146D80((const u8 *)name, &size_w, &size_h);
            LIST_SIZE(16.0f);
            func_00295070(x + 0xE, y + 0x13 + ((u8)cursor + 1) * 0x18, 0xB0, mark, layer, kind, 1, 1);
        }
    }

    if (arrows != 0) {
        glow = func_002C5AE0(g_00772D30_b);
        LIST_ARROW_TEX(left[(u8)page][0]);
        LIST_ARROW(left[(u8)page][0], (u8)alpha, x + 6, x + 0x16);
        func_00105900((u8 *)p, layer);
        a = (u8)page == 1 ? 0x80 : glow;
        LIST_BLEND(0x48);
        LIST_ARROW_TEX(right[(u8)page][0]);
        LIST_ARROW(right[(u8)page][0], a, x + 6, x + 0x16);
        func_00105900((u8 *)p, layer);
        LIST_BLEND(0x8000000044ULL);
        LIST_ARROW_TEX(left[(u8)page][1]);
        if (scroll)
            LIST_ARROW(left[(u8)page][1], (u8)alpha, x + 0xBA, x + 0xCA);
        else
            LIST_ARROW(left[(u8)page][1], (u8)alpha, x + 0xAA, x + 0xBA);
        func_00105900((u8 *)p, layer);
        a = (u8)page == 2 ? 0x80 : glow;
        LIST_BLEND(0x48);
        LIST_ARROW_TEX(right[(u8)page][1]);
        if (scroll)
            LIST_ARROW(right[(u8)page][1], a, x + 0xBA, x + 0xCA);
        else
            LIST_ARROW(right[(u8)page][1], a, x + 0xAA, x + 0xBA);
        func_00105900((u8 *)p, layer);
        LIST_BLEND(0x8000000044ULL);
    }
}
