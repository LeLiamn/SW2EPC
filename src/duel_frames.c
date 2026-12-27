/*
 * duel_frames.c - the frames and drawing of the duel sequences of kinds 0-2 (the duel state at
 * 0x007315E0, run by 0x001F2240 / drawn by 0x001F23A0) and a cut-in drawer shared by kinds 3-4.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_FRAMES_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC       /* the original callers here see these otherwise */
#define func_0020F1D0 old_0020F1D0
#define func_00254080 old_00254080
#define func_003E2640 old_003E2640
#define SW2E_OWN_PROTO_func_00164440
#endif
#include "sw2e_protos.h"
#ifndef SW2E_PC
#undef func_0020F1D0
#undef func_00254080
#undef func_003E2640
int func_003E2640(unsigned char *);
void func_00164440(int *follower, float step, float speed);
#define FOLLOW(f, step, speed) func_00164440(f, step, speed)
void func_0020F1D0(float *view, float *quad, float a, float b, unsigned long long blend);
unsigned char *func_00254080(int k);
#define SCREEN_QUAD(view, quad, a, b, blend) func_0020F1D0(view, quad, a, b, blend)
#else
#define FOLLOW(f, step, speed) func_00164440(step, speed, f)
#define SCREEN_QUAD(view, quad, a, b, blend) func_0020F1D0(a, b, view, quad, blend)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not decompiled yet (arguments from the registers they read). */
void func_00254C60(u8 *o, u8 *cam);
void func_00254610(float f, u8 *unit);

/* A sequence object `s`: +0 kind, +4 camera place index (set to the unit being placed), +8 step,
 * +0xC / +0x10 the two units' timers, +0x1C / +0x20 times, +0x24 / +0x28 the two units' phases,
 * +0x34 camera place index, +0x38 four unit addresses, +0x48 the camera place file, +0x5C a float
 * per unit, +0x6C restart bits, +0x6D busy, +0x70 a motion, +0x90 / +0xC0 two views,
 * +0x150 / +0x270 / +0x5D0 effect slots. */
typedef struct {
    u8 _0[0x24];
    int phase[4];
    u8 _34[4];
    ps2ptr unit[4];
    u8 _48[0x14];
    float time[4];
    u8 _6C[0xE4];
    u8 effect[2][0x120];
} Seq;
#define SEQ_UNIT(s, i) ((u8 *)PS2_PTR(*(u32 *)((s) + 0x38 + (i) * 4)))
#define SEQ_INT(s, o) (*(int *)((s) + (o)))
#define SEQ_F32(s, o) (*(float *)((s) + (o)))
#define SPAD_D60 (*(int *)PS2_PTR(0x70000D60))
#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))
#define CAM_5B4BC0 ((u8 *)PS2_PTR(0x005B4BC0))
#define CUR_VIEW (*(u32 *)PS2_PTR(0x0045D2C0))      /* the camera the effects use */
#define GP_INT(a) (*(int *)PS2_PTR(a))
#ifndef SW2E_PC
#define CAMERA_K(k) func_00254080(k)
#else
#define CAMERA_K(k) ((u8 *)PS2_PTR(func_00254080(k)))
#endif

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)
#define SP_CURSOR (*(ps2ptr *)PS2_PTR(0x70000158))   /* the packet write cursor */
#ifndef SW2E_PC
#define DMA_PUT(v) (*(*(u32 **)PS2_PTR(0x70000158))++ = (v))
#else
#define DMA_PUT(v) (*(u32 *)PS2_PTR(SP_CURSOR) = (v), SP_CURSOR += 4)
#endif
typedef struct {
    float x, y;
} ScreenPoint;
extern float g_00574D90[4];              /* the shadows' colour (w: alpha) */
extern unsigned long long g_0040C618[2]; /* a blending mode (GS ALPHA) */
extern int g_0045CE10, g_0045CE14, g_0045CE18, g_0045CE1C;   /* (small data) */
extern int g_0045CDF4, g_0045CDF8, g_0045CDFC, g_0045D524;   /* (small data) */
extern u32 g_0045D2C0;                   /* (small data) the camera the effects use */
extern u8 g_005B4BC0[2][0x240], g_0076ECA0[], g_0076EE60[], g_00410AD0[];

#define VIEW_EYE(k) (g_005B4BC0[k] + 0x1C0)          /* the same point of player k's camera */
#define EYE ((u8 *)PS2_PTR(g_0045D2C0) + 0x1C0)     /* the point the camera in use looks from */
typedef struct {
    ps2ptr a, b;
} EffectPair;
extern EffectPair g_0072C750[2];         /* the lasting effects of each side */
extern u8 g_0072CEB0[2][0x120];          /* the start effect of each side */
extern int g_0045CC80;                   /* (small data) */

extern int g_005B49E0[2][0x3C];
extern u8 g_00669D60[];                  /* the settings */
#define PLAYER_OFFICER(k) (*(u32 *)(g_00669D60 + (k) * 0x48 + 0x88))
extern u32 g_00669F60[];                 /* setting bits */
extern int g_00425F30[];                 /* an effect per officer slot */
extern const u8 g_00425FA0[];                  /* per officer: whether it shows at the units */
extern u8 g_00574DE0[][0x630];           /* the units */
extern float g_0076EC60[8];              /* the saved camera place */
#define CAM0(o) (*(float *)&g_005B4BC0[0][o])

/* The camera back to its saved place (0x0076EC60 -> 0x005B4D80..). */
static inline void restore_camera(void)
{
    CAM0(0x1C0) = g_0076EC60[0];
    CAM0(0x1C4) = g_0076EC60[1];
    CAM0(0x1C8) = g_0076EC60[2];
    CAM0(0x1CC) = 1.0f;
    CAM0(0x1D0) = g_0076EC60[3];
    CAM0(0x1D4) = g_0076EC60[4];
    CAM0(0x1D8) = g_0076EC60[5];
    CAM0(0x1DC) = 1.0f;
    CAM0(0x220) = g_0076EC60[7];
    CAM0(0x224) = g_0076EC60[6];
}

/* The lasting effects of unit `u`'s side (two words) for the lead unit's kind `kind`: two 0x168
 * effects for kind 2, one 0x167 for kind 1. */
static inline void side_effects(u8 *u, int kind, u32 flag)
{
    if (kind == 2) {
        SPAD_D60 = 9;
        g_0072C750[u[0x14E]].a = PS2_ADDR(func_001C8340(0x168, EYE, 0, flag | 0x325));
        g_0072C750[u[0x14E]].b = PS2_ADDR(func_001C8340(0x168, EYE, 0, flag | 0x325));
    } else if (kind == 1) {
        SPAD_D60 = 9;
        g_0072C750[u[0x14E]].a = PS2_ADDR(func_001C8340(0x167, EYE, 0, flag | 0x325));
        g_0072C750[u[0x14E]].b = 0;
    }
}

/* The shadow colour (0x00574D90, alpha 255) to VU1: a DMA tag and a VIF UNPACK of one quadword
 * at the scratchpad write cursor (0x70000158). */
static inline void shadow_colour_packet(void)
{
    u32 *p = PS2_LOADP(u32 *, PS2_PTR(0x70000158));

    p[0] = 0x10000001;
    p[1] = 0;
    PS2_STOREP(u32 *, PS2_PTR(0x70000158), p + 2);
    DMA_PUT(0);
    DMA_PUT(0x6C010001);                 /* VIF UNPACK V4-32, 1 to 1 */
    g_00574D90[3] = 255.0f;
    v4_ftoi4(PS2_LOADP(u32 *, PS2_PTR(0x70000158)), g_00574D90);
    SP_CURSOR += 0x10;
}

/* The corners of the whole screen (512 x 448). */
static inline void full_screen(float *corners)
{
    ScreenPoint *q = (ScreenPoint *)corners;

    q[0].x = 0.0f;
    q[0].y = 0.0f;
    q[1].x = 512.0f;
    q[1].y = 0.0f;
    q[2].x = 0.0f;
    q[2].y = 448.0f;
    q[3].x = 512.0f;
    q[3].y = 448.0f;
}

/* The middle of unit `u`'s nodes 7 and 6 (their positions at +0x30). */
static inline void node_middle(float *out, u8 *u)
{
    float *a = func_0016A170(u, 7);
    float *b = func_0016A170(u, 6);

    v4_sub(out, b + 12, a + 12);
    v4_scale(out, out, 0.5f);
    v4_add(out, out, a + 12);
}

/* The officer slot of officer `k`, else 0. */
static inline int officer_slot(u32 k)
{
    return k < 0x1A ? func_0019A5A0(func_002F27D0(k)) : 0;
}

/* Camera place `slot` of the place file (+0x48: +4 offset of the 0x140-byte officer blocks),
 * entry +4 (0x20 bytes each). */
static inline float *seq_place(u8 *s, int slot)
{
    u8 *base = PS2_LOADP(u8 *, s + 0x48);

    return (float *)(base + *(int *)(base + 4) + slot * 0x140 + SEQ_INT(s, 4) * 0x20);
}

/* The kind byte (+0x1C) of unit `u`'s record (+0x110), 0x6A without one. */
static inline u8 unit_kind(u8 *u)
{
    u8 *r = PS2_LOADP(u8 *, u + 0x110);
    u8 k;

    k = r != 0 ? r[0x1C] : 0x6A;
    return k;
}

/* (the same as an int: the original has both) */
static inline int unit_kind_2(u8 *u)
{
    u8 *r = PS2_LOADP(u8 *, u + 0x110);

    return (u8)(r != 0 ? r[0x1C] : 0x6A);
}

/* The camera place of the second unit `o`: by its player's officer for players (side < 2), by
 * its record's kind otherwise (kinds 0x1A-0x23, 0x26, 0x2A in a second table of 0x40-byte blocks
 * at place file +0x10). */
static inline float *other_place(u8 *s, u8 *o)
{
    u8 *base;
    u8 k;

    if (o[0x14E] < 2)
        return seq_place(s, officer_slot(PLAYER_OFFICER(o[0x14E])));
    if ((int)unit_kind(o) >= 0 && (int)unit_kind(o) < 0x1A)
        return seq_place(s, officer_slot(unit_kind(o)));
    k = unit_kind(o);
    if (k >= 0x1A && k < 0x24)
        k = k - 0x1A;
    else if (k == 0x26)
        k = 10;
    else if (k == 0x2A)
        k = 11;
    base = PS2_LOADP(u8 *, s + 0x48);
    return (float *)(base + *(int *)(base + 0x10) + k * 0x40 + SEQ_INT(s, 4) * 0x20);
}

/* The camera follower of side `k`. */
static inline int *follower_of(int k)
{
    return g_005B49E0[k];
}

/* The effect of officer `k`'s slot (0x00425F30). */
static inline int officer_effect(int k)
{
    int slot;

    if (k >= 0 && k < 0x1A)
        slot = func_0019A5A0(func_002F27D0(k));
    else
        slot = 0;
    return g_00425F30[slot];
}

/* A camera place: a point, a second one and an angle (0x20 bytes). */
typedef struct {
    float to[3];
    float at[3];
    float _18;
    float angle;
} Place;
/* The camera places of a side (0x140 bytes). */
typedef struct {
    Place near[4];
    Place start[3];
    Place place[3];
} SidePlaces;
extern SidePlaces g_0076E9C0[2];
extern Place g_0076EC40;

static inline Place *near_of(int side, int k)
{
    return &g_0076E9C0[side].near[k];
}
/* Place `k` of a side. */
static inline Place *place_of(SidePlaces *side, int k)
{
    return &side->place[k];
}

/* Whether time `t` is before the last frame of motion `mo` (+8: its frames). */
static inline int before_end(float t, u8 *mo)
{
    return t <= (float)(u32)(*(int *)(mo + 8) - 1);
}

/* The first unit's next phase, its timer back to 0. */
static inline void next_phase(u8 *s)
{
    SEQ_INT(s, 0x24)++;
    SEQ_F32(s, 0xC) = 0.0f;
}

/* The second unit's next phase, its timer back to 0. */
static inline void next_phase_2(u8 *s)
{
    SEQ_INT(s, 0x28)++;
    SEQ_F32(s, 0x10) = 0.0f;
}

/* 0x00255620, 0x4D8 bytes. One frame of duel kind 0 (one unit, `s` the duel state): before
 * phase 4 the two cameras are placed; phases 0-5 show the start effect (by the unit's kind
 * +0x182), wait 25, show the place effect, run the view 55 frames (unit slowed to 3/55), then put
 * the camera back and give the unit its end effects, and finally follow it (0x00164440). Returns
 * 1. */
int func_00255620(u8 *s)
{
    int kind, fx_a, fx_b, fx_end;
    u8 *lead = SEQ_UNIT(s, 0);
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    float step;

    if (*(u32 *)(s + 0x24) < 4) {
        func_00254470(CAMERA_K(0), (float *)near_of(lead[0x14E], SEQ_INT(s, 4)), lead,
                      lead + 0x40);
        func_00254470(g_005B4BC0[0], (float *)&g_0076E9C0[lead[0x14E]].start[SEQ_INT(s, 0x34)], lead,
                      lead + 0x40);
    }

    step = SEQ_F32(s, 8);
    kind = lead[0x182];
    if (kind == 2) {
        fx_a = 0x15C;
        fx_b = 0x163;
        fx_end = 0x15E;
    } else if (kind == 1) {
        fx_a = 0x157;
        fx_b = 0x162;
        fx_end = 0x159;
    } else {
        fx_a = 0x152;
        fx_b = 0x161;
        fx_end = 0x154;
    }
    if (func_003E2640(lead) != 0)
        fx_a++;
    if (BIT(lead, 0x19D, 5))
        fx_b = 0x164;

    switch (*(u32 *)(s + 0x24)) {
    case 0:
        SPAD_D60 = 5;
        func_001C8620(g_0072CEB0[lead[0x14E]], fx_a, EYE, 0, flag | 0x324);
        s[0x6D] = 1;
        next_phase(s);
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 2:
        SPAD_D60 = 7;
        func_001C8620(s + 0x150, fx_b, EYE, PS2_ADDR(g_00410AD0 + SEQ_INT(s, 4) * 0x10), flag | 0x221);
        next_phase(s);
        break;
    case 3:
        step *= 3.0f / 55.0f;
        func_0020EFF0(SEQ_F32(s, 8), s + 0x90);
        if (55.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 4:
        restore_camera();
        s[0x6D] = 0;
        g_0045CC80 = 8;
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        side_effects(lead, kind, flag);
        next_phase(s);
        break;
    case 5:
        FOLLOW(g_005B49E0[0], SEQ_F32(s, 8), 50.0f);
        break;
    }

    func_00150290(lead, (const float *)PS2_PTR(0x700000C0), 0);
    func_0015EE10(step, 1.0f, lead);
    func_0020F040((float *)(s + 0x90), CAMERA_K(0), 0, 0);
    func_001C8A00();
    return 1;
}

/* 0x00255B00, 0x1FC bytes, matching. Draws duel kind 0 (unless in phase 5): the screen quads of the
 * current camera place (place file +8 offset, 0x60 bytes per place: up to three quads by the
 * flags 0x0045CDF4..0x0045CDFC, the second and third blended by the word at 0x0040C618) and a
 * full-screen one (flag 0x0045D524), then the shadow colour and the unit in the shadow pass. */
void func_00255B00(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0);
    unsigned long long blend = g_0040C618[0];
    float *view = (float *)(s + 0x90);

    if (SEQ_INT(s, 0x24) != 5) {
        u8 *base = (u8 *)PS2_PTR(*(u32 *)(s + 0x48));
        float *quads = (float *)(base + *(int *)(base + 8) + SEQ_INT(s, 4) * 0x60);

        func_0020F130();
        if (g_0045CDF4 != 0)
            SCREEN_QUAD(view, quads, 0.0f, 0.0f, 0);
        if (g_0045CDF8 != 0)
            SCREEN_QUAD(view, quads + 8, 0.03125f, 1.0f, blend);
        if (g_0045CDFC != 0)
            SCREEN_QUAD(view, quads + 16, 0.03125f, 1.0f, blend);
        if (g_0045D524 != 0) {
            float full[8];

            full_screen(full);
            SCREEN_QUAD(view, full, 0.0f, 1.0f, 0);
        }
        func_0020F190();
        func_001C94D0(0);
        shadow_colour_packet();
        func_0014FCB0(CAMERA_K(0));
        func_0014FE00();
        func_001500E0(100);
        func_00147F70(PS2_PTR(*(u32 *)(lead + 0x130)), lead[0x14F]);
        func_001698D0(lead, 0);
    }
}

/* 0x00255EA0, 0x45C bytes, matching. One frame of duel kind 1: the camera (0x005B4BC0) is placed from the
 * duel state's place (+0x34, the 8-float record at 0x0076E9C0 + side * 0x140 + 0xE0), moved
 * while the motion (+0x70) lasts by its components 3-5 turned by the record's angle (word 7)
 * through the view matrix; phase 0 shows the unit's effect (at its node middle or position when
 * the unit has nodes, 0x001C7F30, else on the camera 0x001C8340) and skips to phase 2; phase 1
 * waits 10, phase 2 holds the unit 50 frames. Returns 1. */
int func_00255EA0(u8 *s)
{
    float mid[4] __attribute__((aligned(16)));
    Place pos;
    float key[8];
    float m[4][4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    u8 *lead = SEQ_UNIT(s, 0);
    float step = SEQ_F32(s, 8);
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    Place *from = place_of(&g_0076E9C0[lead[0x14E]], SEQ_INT(s, 0x34));
    u8 *eye;

    if (from != 0) {
        pos = *from;
    } else {                            /* (never) */
        pos.to[0] = g_0076EC40.to[0];
        pos.to[1] = g_0076EC40.to[1];
        pos.to[2] = g_0076EC40.to[2];
        pos.at[0] = g_0076EC40.at[0];
        pos.at[1] = g_0076EC40.at[1];
        pos.at[2] = g_0076EC40.at[2];
        pos._18 = g_0076EC40._18;
        pos.angle = g_0076EC40.angle;
    }
    if (before_end(SEQ_F32(s, 0x1C), PS2_LOADP(u8 *, s + 0x70))) {
        func_001479D0(SEQ_F32(s, 0x1C), s + 0x70, key);
        v[0] = key[3];
        v[1] = key[4];
        v[2] = key[5];
        v[3] = 0.0f;
        m4_turn_z(m, PS2_PTR(0x70000000), pos.angle);
        m4_apply(v, m, v);
        pos.at[0] += v[0];
        pos.at[1] += v[1];
        pos.at[2] += v[2];
    }
    func_00254470(g_005B4BC0[0], (float *)&pos, lead, lead + 0x40);

    switch (SEQ_INT(s, 0x24)) {
    case 0:
        s[0x6D] = 1;
        step = 0.0f;
        SPAD_D60 = 0;
        if (func_003E23E0(lead) != 0) {
            if (*(u32 *)(lead + 0x11C) != 0)
                node_middle(mid, lead);
            else
                v4_copy(mid, lead + 0x40);
            if (func_003E2510(lead) != 0)
                flag |= 8;
            SPAD_D60 = 9;
            func_001C7F30(func_003E2390(lead), mid, 0, flag | 0x220);
        } else {
            SPAD_D60 = 9;
            eye = (u8 *)PS2_PTR(g_0045D2C0) + 0x1C0;
            func_001C8340(func_003E2390(lead), eye, 0, flag | 0x228);
        }
        next_phase(s);                  /* (two steps on: phase 1 is skipped) */
        next_phase(s);
        break;
    case 1:
        if (10.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 2:
        step = 0.0f;
        if (50.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 3:
        break;
    }

    func_00150290(lead, (const float *)PS2_PTR(0x700000C0), 0);
    func_0015EE10(step, 1.0f, lead);
    func_001C8A00();
    return 1;
}

/* 0x00256620, 0x107C bytes. One frame of duel kind 2 (two units, `s` the duel state): before
 * phase 5 both cameras are placed (by the players' officers, 0x00669D60 + side * 0x48 + 0x88);
 * units whose restart bit (+0x6C) is set start over. The lead unit (phase +0x24, timer +0xC)
 * waits 25, shows the place effects (camera of its side, or fixed ones against a computer unit),
 * runs its view 55 frames (slowed to 3/55), then once the second unit reached phase 4 places all
 * units (0x00254C60) and shows the officer's effect (0x00425F30 table; at both units' node
 * middles when 0x00425FA0 says so), waits 60, puts the camera back and gives the end effects,
 * then follows its unit. The second unit (phase +0x28, timer +0x10) runs the same steps on view
 * +0xC0. Units are updated each frame (the lead's step for all), and the bodyguards of a unit of
 * kind 4 with the step of its side. Returns 1. */
int func_00256620(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0), *other = SEQ_UNIT(s, 1), *u;
    int officer = PLAYER_OFFICER(lead[0x14E]);
    float step_a, step_b, guard_step;
    float c[4];
    int kind, fx_end, k;
    u32 flag, i;

    if (*(u32 *)(s + 0x24) < 5) {
        SEQ_INT(s, 4) = 0;
        func_00254470(CAMERA_K(0), seq_place(s, officer_slot(officer)), lead, lead + 0x40);
        SEQ_INT(s, 4) = 1;
        func_00254470(CAMERA_K(1), other_place(s, other), other, other + 0x40);
    }

    step_a = SEQ_F32(s, 8);
    step_b = step_a;
    kind = lead[0x182];
    if (kind == 2)
        fx_end = 0x15E;
    else if (kind == 1)
        fx_end = 0x159;
    else
        fx_end = 0x154;

    for (k = 0; k < 4; k++) {
        if (s[0x6C] & (1 << k)) {
            ((Seq *)s)->phase[k] = 0;
            s[0x6C] &= (u8)~(1 << k);
        }
    }

    /* ---- the lead unit ---- */
    SEQ_INT(s, 4) = 0;
    flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    switch (*(u32 *)(s + 0x24)) {
    case 0:
        next_phase(s);
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 2:
        if (other[0x14E] < 2) {
            SPAD_D60 = 7;
            func_001C8620(s + 0x150, 0x164, VIEW_EYE(lead[0x14E]),
                          PS2_ADDR(g_00410AD0 + SEQ_INT(s, 4) * 0x10), flag | 0x221);
            SPAD_D60 = 8;
            func_001C8620(g_0072CEB0[lead[0x14E]], 0x145, VIEW_EYE(lead[0x14E]), 0, flag | 0x324);
        } else {
            SPAD_D60 = 7;
            func_001C8620(s + 0x150, 0x164, VIEW_EYE(0),
                          PS2_ADDR(g_00410AD0 + SEQ_INT(s, 4) * 0x10), 0x261);
            SPAD_D60 = 8;
            func_001C8620(g_0072CEB0[0], 0x145, VIEW_EYE(0), 0, 0x364);
        }
        next_phase(s);
        break;
    case 3:
        step_a *= 3.0f / 55.0f;
        func_0020EFF0(SEQ_F32(s, 8), s + 0x90);
        if (55.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 4:
        step_a = 0.0f;
        if (SEQ_INT(s, 0x28) == 4) {
            u8 *first = SEQ_UNIT(s, 0);

            if (first != 0) {
                for (k = 0; k < 4u; k++) {
                    u = (u8 *)PS2_PTR(((Seq *)s)->unit[k]);
                    if (u != 0) {
                        ((Seq *)s)->time[k] = func_002545C0(u);
                        if (u != first)
                            func_00254A60(first, u);
                    }
                }
            }
            func_00254C60(s, g_005B4BC0[0]);
            s[0x6D] = 1;
            if (g_00425FA0[officer] != 0) {
                node_middle(c, lead);
                SPAD_D60 = 9;
                func_001C7F30(officer_effect(officer), c, 0, 0x220);
                node_middle(c, other);
                func_001C7F30(officer_effect(officer), c, 0, 0x220);
            } else {
                SPAD_D60 = 9;
                func_001C8340(officer_effect(officer), VIEW_EYE(0), 0, 0x228);
            }
            next_phase(s);
        } else if (25.0f <= SEQ_F32(s, 0xC) && SEQ_INT(s, 0x28) == 8) {
            BIT(lead, 0x19D, 5) = 0;
            /* (two steps on: phase 5 is skipped) */
            next_phase(s);
            next_phase(s);
        }
        break;
    case 5:
        step_a = 0.0f;
        if (60.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 6:
        SEQ_F32(s, 0x20) = SEQ_F32(s, 0x1C) + 15.0f;
        if (g_00669F60[0] & 2)
            func_0017AA80(g_005B4BC0[0], 0);
        else
            func_0017A920(g_005B4BC0[0]);
        restore_camera();
        s[0x6D] = 0;
        g_0045CC80 = 8;
        func_00254610(SEQ_F32(s, 0x4C), lead);
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        side_effects(lead, kind, flag);
        next_phase(s);
        g_00669F60[0] &= ~0x200;
        break;
    case 7:
        FOLLOW(follower_of(lead[0x14E]), SEQ_F32(s, 8), 50.0f);
        break;
    }

    /* ---- the second unit ---- */
    SEQ_INT(s, 4) = 1;
    flag = other[0x14E] == 0 ? 0x40 : 0x80;
    switch (*(u32 *)(s + 0x28)) {
    case 0:
        next_phase_2(s);
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0x10))
            next_phase_2(s);
        break;
    case 2:
        if (other[0x14E] < 2) {
            SPAD_D60 = 7;
            func_001C8620(((Seq *)s)->effect[1], 0x164, VIEW_EYE(other[0x14E]),
                          PS2_ADDR(g_00410AD0 + SEQ_INT(s, 4) * 0x10), flag | 0x221);
            SPAD_D60 = 8;
            func_001C8620(g_0072CEB0[other[0x14E]], 0x145, VIEW_EYE(other[0x14E]), 0, flag | 0x324);
        } else {
            SPAD_D60 = 7;
            func_001C8620(((Seq *)s)->effect[1], 0x164, VIEW_EYE(0),
                          PS2_ADDR(g_00410AD0 + SEQ_INT(s, 4) * 0x10), 0x2A1);
            SPAD_D60 = 8;
            func_001C8620(g_0072CEB0[1], 0x145, VIEW_EYE(0), 0, 0x3A4);
        }
        next_phase_2(s);
        break;
    case 3:
        step_b *= 3.0f / 55.0f;
        func_0020EFF0(SEQ_F32(s, 8), s + 0xC0);
        if (SEQ_F32(s, 0xE0) <= 0.0f)
            g_00669F60[0] |= 0x200;
        if (55.0f <= SEQ_F32(s, 0x10))
            next_phase_2(s);
        break;
    case 4:
        step_b = 0.0f;
        next_phase_2(s);
        break;
    case 5:
        step_b = 0.0f;
        if (60.0f <= SEQ_F32(s, 0x10))
            next_phase_2(s);
        break;
    case 6:
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(other), 10, flag | 0x208);
        func_00253300(4, other);
        if (other[0x14E] < 2)
            side_effects(other, kind, flag);
        func_00254610(SEQ_F32(s, 0x50), other);
        next_phase_2(s);
        break;
    case 7:
        if (other[0x14E] < 2)
            FOLLOW(follower_of(other[0x14E]), SEQ_F32(s, 8), 50.0f);
        break;
    default:
        step_b = 0.0f;
        break;
    }

    /* ---- the units ---- */
    for (i = 0; i < 4; i++) {
        u = (u8 *)PS2_PTR(((Seq *)s)->unit[i]);
        if (u != 0) {
            func_00150290(u, (const float *)PS2_PTR(0x700000C0), 0);
            if (i != 0 && u[0x14E] < 2) {
                func_00177530(u[0x14E]);
                *(u32 *)(u + 0x13C) &= 4;
            }
            func_0015EE10(step_a, 1.0f, u);
        }
    }

    /* the bodyguards (units 0x89 + side * 3 + k) of a unit of kind 4 */
    if (unit_kind_2(lead) == 4) {
        guard_step = step_a;
        u = lead;
    } else if (unit_kind_2(other) == 4) {
        guard_step = step_b;
        u = other;
    } else {
        u = 0;
    }
    if (u != 0) {
        for (k = 0; k < 3; k++) {
            u8 *b = g_00574DE0[k + (u[0x14E] * 3 + 0x89)];

            if (b != 0 && BIT(b, 0x198, 1) && b[0x15A] == 3)
                func_0015EE10(guard_step, 1.0f, b);
        }
    }

    func_0020F040((float *)(s + 0x90), CAMERA_K(0), lead[0x14E], 1);
    func_0020F040((float *)(s + 0xC0), CAMERA_K(1), other[0x14E], 1);
    func_001C8A00();
    return 1;
}

/* Draws unit `u` (seen by `view` / camera `cam`) in a half of the screen (`rect`). */
#define DRAW_HALF(u, view, rect, cam, half, side)                                              \
    func_002576A0((int)PS2_ADDR(u), (int)PS2_ADDR(view), (int)PS2_ADDR(rect), (int)PS2_ADDR(cam), half, side)

/* 0x002577C0, 0x358 bytes. Draws duel kind 2 split screen (before phase 6, and not while the
 * sequence's waiting phases 5-6 run: the second unit's for kinds 2 and 4, the lead's for kind 3):
 * the top half (flag 0x0045CE10) for the unit on side 0 and the bottom half (flag 0x0045CE14,
 * camera 0x005B4E00 for two players) for side 1, each by 0x002576A0; with a computer second unit
 * both halves use the camera 0x005B4BC0 and the extra passes 0x001C95C0 (0, 2) / (1, 3) by the
 * flags 0x0045CE18 / 0x0045CE1C. */
void func_002577C0(u8 *s)
{
    u8 *u = SEQ_UNIT(s, 0), *other = SEQ_UNIT(s, 1), *lead = u, *u2, *cam;
    float *view;
    u32 phase = *(u32 *)(s + 0x24);
    ScreenPoint rect[4];
    int skip;

    if (phase < 6) {
        switch (SEQ_INT(s, 0)) {
        case 2:
            skip = SEQ_INT(s, 0x28) == 5 || SEQ_INT(s, 0x28) == 6;
            break;
        case 3:
            skip = phase == 5;
            if (!skip)
                skip = phase == 6;
            break;
        case 4:
            skip = SEQ_INT(s, 0x28) == 5 || SEQ_INT(s, 0x28) == 6;
            break;
        default:
            skip = 0;
            break;
        }
        if (skip)
            return;
        if (g_0045CE10 != 0) {
            if (lead[0x14E] == 0) {
                view = (float *)(s + 0x90);
                cam = CAMERA_K(0);
            } else {
                u = other;
                view = (float *)(s + 0xC0);
                cam = CAMERA_K(1);
            }
            shadow_colour_packet();
            rect[0].x = 0.0f;
            rect[0].y = 0.0f;
            rect[1].x = 512.0f;
            rect[1].y = 0.0f;
            rect[2].x = 0.0f;
            rect[2].y = 224.0f;
            rect[3].x = 512.0f;
            rect[3].y = 224.0f;
            g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
            if (other[0x14E] < 2)
                DRAW_HALF(u, view, rect, cam, 0, lead[0x14E] == 0 ? 0 : 1);
            else
                DRAW_HALF(u, view, rect, cam, 0, 4);
        }
        if (g_0045CE14 != 0) {
            if (lead[0x14E] == 1) {
                u2 = lead;
                view = (float *)(s + 0x90);
                cam = CAMERA_K(0);
            } else {
                u2 = other;
                view = (float *)(s + 0xC0);
                cam = CAMERA_K(1);
            }
            rect[0].x = 0.0f;
            rect[0].y = 224.0f;
            rect[1].x = 512.0f;
            rect[1].y = 224.0f;
            rect[2].x = 0.0f;
            rect[2].y = 448.0f;
            rect[3].x = 512.0f;
            rect[3].y = 448.0f;
            if (other[0x14E] < 2) {
                g_0045D2C0 = PS2_ADDR(g_005B4BC0[1]);
                DRAW_HALF(u2, view, rect, cam, 1, lead[0x14E] == 1 ? 0 : 1);
            } else {
                g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
                DRAW_HALF(u2, view, rect, cam, 1, 4);
            }
        }
        if (other[0x14E] >= 2) {
            g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
            if (g_0045CE18 != 0)
                func_001C95C0(0, 2);
            if (g_0045CE1C != 0)
                func_001C95C0(1, 3);
        }
    }
}

/* 0x00257B20, 0x1A8 bytes, matching. Draws a full-screen cut-in (used by duel kinds 3 and 4): the plain
 * screen quad, the effect slot +0x5D0 with its place (+0x6C0 = 0x0076EE60, +0x6C4 = 0x00410AD0)
 * on the camera 0x0076ECA0, then the shadow colour and every unit that has nodes in the shadow
 * pass (flag bit 3 of +0x198 cleared). */
void func_00257B20(u8 *s)
{
    u8 *u, *fx;
    u32 i;
    float spare[8], off[4], rect[8];
    float *unused = spare;              /* (the original keeps this room and never uses it) */

    full_screen(rect);
    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 0.0f;
    off[3] = 0.0f;
    func_0020F130();
    SCREEN_QUAD(off, rect, 0.0f, 0.0f, 0);
    func_0020F190();
    fx = s + 0x5D0;
    *(u32 *)(fx + 0xF0) = PS2_ADDR(g_0076EE60);
    *(u32 *)(fx + 0xF4) = PS2_ADDR(g_00410AD0);
    g_0045D2C0 = PS2_ADDR(g_0076ECA0);
    func_001CAF50(fx);
    shadow_colour_packet();
    func_0014FCB0(g_005B4BC0[0]);
    func_0014FE00();
    func_001500E0(100);
    for (i = 0; i < 4; i++) {
        u = SEQ_UNIT(s, i);
        if (u != 0 && *(u32 *)(u + 0x11C) != 0) {
            BIT(u, 0x198, 3) = 0;
            func_00147F70(PS2_PTR(*(u32 *)(u + 0x130)), u[0x14F]);
            func_001698D0(u, 0);
        }
    }
}
