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
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Callees not decompiled yet (arguments from the registers they read). */
int func_00254470(u8 *cam, float *pos, u8 *m, u8 *t);   /* reads a0, a1 only */
void func_00254A60(u8 *a, u8 *b);
void func_00254C60(u8 *o, u8 *cam);
void func_00254610(float f, u8 *unit);
float vu0_sin(float a);                  /* VU0 micro subroutine 0x00 */
float vu0_cos(float a);                  /* VU0 micro subroutine 0x10 */

/* A sequence object `s`: +0 kind, +4 camera place index (set to the unit being placed), +8 step,
 * +0xC / +0x10 the two units' timers, +0x1C / +0x20 times, +0x24 / +0x28 the two units' phases,
 * +0x34 camera place index, +0x38 four unit addresses, +0x48 the camera place file, +0x5C a float
 * per unit, +0x6C restart bits, +0x6D busy, +0x70 a motion, +0x90 / +0xC0 two views,
 * +0x150 / +0x270 / +0x5D0 effect slots. */
#define SEQ_UNIT(s, i) ((u8 *)PS2_PTR(*(u32 *)((s) + 0x38 + (i) * 4)))
#define SEQ_INT(s, o) (*(int *)((s) + (o)))
#define SEQ_F32(s, o) (*(float *)((s) + (o)))
#define SPAD_D60 (*(int *)PS2_PTR(0x70000D60))
#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))
#define CAM_5B4BC0 ((u8 *)PS2_PTR(0x005B4BC0))
#define CUR_VIEW (*(u32 *)PS2_PTR(0x0045D2C0))      /* the camera the effects use */
#define GP_INT(a) (*(int *)PS2_PTR(a))
#define CAMERA_K(k) ((u8 *)PS2_PTR(func_00254080(k)))

/* The camera back to its saved place (0x0076EC60 -> 0x005B4D80..). */
static void restore_camera(void)
{
    *(float *)PS2_PTR(0x005B4D80) = *(float *)PS2_PTR(0x0076EC60);
    *(float *)PS2_PTR(0x005B4D84) = *(float *)PS2_PTR(0x0076EC64);
    *(float *)PS2_PTR(0x005B4D8C) = 1.0f;
    *(float *)PS2_PTR(0x005B4D88) = *(float *)PS2_PTR(0x0076EC68);
    *(float *)PS2_PTR(0x005B4D90) = *(float *)PS2_PTR(0x0076EC6C);
    *(float *)PS2_PTR(0x005B4D9C) = 1.0f;
    *(float *)PS2_PTR(0x005B4D94) = *(float *)PS2_PTR(0x0076EC70);
    *(float *)PS2_PTR(0x005B4D98) = *(float *)PS2_PTR(0x0076EC74);
    *(float *)PS2_PTR(0x005B4DE4) = *(float *)PS2_PTR(0x0076EC78);
    *(float *)PS2_PTR(0x005B4DE0) = *(float *)PS2_PTR(0x0076EC7C);
}

/* The lasting effects of unit `u`'s side (0x0072C750 + side * 8, two words) for the lead unit's
 * kind `kind`: two 0x168 effects for kind 2, one 0x167 for kind 1. */
static void side_effects(u8 *u, int kind, u32 flag)
{
    u8 *a, *b;

    if (kind == 2) {
        SPAD_D60 = 9;
        a = func_001C8340(0x168, (u8 *)PS2_PTR(CUR_VIEW + 0x1C0), 0, flag | 0x325);
        *(u32 *)PS2_PTR(0x0072C750 + u[0x14E] * 8) = PS2_ADDR(a);
        b = func_001C8340(0x168, (u8 *)PS2_PTR(CUR_VIEW + 0x1C0), 0, flag | 0x325);
        *(u32 *)PS2_PTR(0x0072C754 + u[0x14E] * 8) = PS2_ADDR(b);
    } else if (kind == 1) {
        SPAD_D60 = 9;
        a = func_001C8340(0x167, (u8 *)PS2_PTR(CUR_VIEW + 0x1C0), 0, flag | 0x325);
        *(u32 *)PS2_PTR(0x0072C750 + u[0x14E] * 8) = PS2_ADDR(a);
        *(u32 *)PS2_PTR(0x0072C754 + u[0x14E] * 8) = 0;
    }
}

/* The shadow colour (0x00574D90, alpha 255) to VU1: a DMA tag and a VIF UNPACK of one quadword
 * at the scratchpad write cursor (0x70000158). */
static void shadow_colour_packet(void)
{
    u32 *p = (u32 *)PS2_PTR(*(u32 *)PS2_PTR(0x70000158));
    float *c = (float *)PS2_PTR(0x00574D90);
    int k;

    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x6C010001;                   /* VIF UNPACK V4-32, 1 to 1 */
    c[3] = 255.0f;
    for (k = 0; k < 4; k++)
        p[4 + k] = (u32)(int)(c[k] * 16.0f);     /* (VU0 vftoi4) */
    *(u32 *)PS2_PTR(0x70000158) += 0x20;
}

/* The middle of unit `u`'s nodes 7 and 6 (their positions at +0x30). */
static void node_middle(float *out, u8 *u)
{
    float *a = func_0016A170(u, 7) + 12;
    float *b = func_0016A170(u, 6) + 12;
    int k;

    for (k = 0; k < 4; k++)
        out[k] = (b[k] - a[k]) * 0.5f + a[k];
}

/* The officer slot of officer `k` (0..0x19), else 0. */
static int officer_slot(u32 k)
{
    if (k < 0x1A)
        return (int)func_0019A5A0(func_002F27D0(k));
    return 0;
}

/* Camera place `slot` of the place file (+0x48: +4 offset of the 0x140-byte officer blocks),
 * entry +4 (0x20 bytes each). */
static float *seq_place(u8 *s, int slot)
{
    u8 *base = (u8 *)PS2_PTR(*(u32 *)(s + 0x48));

    return (float *)(base + *(int *)(base + 4) + slot * 0x140 + SEQ_INT(s, 4) * 0x20);
}

/* The kind byte (+0x1C) of unit `u`'s record (+0x110), 0x6A without one. */
static u32 unit_kind(u8 *u)
{
    u32 r = *(u32 *)(u + 0x110);

    return r != 0 ? ((u8 *)PS2_PTR(r))[0x1C] : 0x6A;
}

/* The camera place of the second unit `o`: by its player's officer for players (side < 2), by
 * its record's kind otherwise (kinds 0x1A-0x23, 0x26, 0x2A in a second table of 0x40-byte blocks
 * at place file +0x10). */
static float *other_place(u8 *s, u8 *o)
{
    u8 *base;
    u32 k;

    if (o[0x14E] < 2)
        return seq_place(s, officer_slot(*(u32 *)PS2_PTR(0x00669D60 + o[0x14E] * 0x48 + 0x88)));
    k = unit_kind(o);
    if (k < 0x1A)
        return seq_place(s, officer_slot(k));
    if (k < 0x24)
        k = (k - 0x1A) & 0xFF;
    else if (k == 0x26)
        k = 10;
    else if (k == 0x2A)
        k = 11;
    base = (u8 *)PS2_PTR(*(u32 *)(s + 0x48));
    return (float *)(base + *(int *)(base + 0x10) + k * 0x40 + SEQ_INT(s, 4) * 0x20);
}

/* A turn of matrix `m`'s rows about the Z axis (VU0 micro subroutine 0x80, assumed). */
static void rot_z(float m[4][4], float a)
{
    float c = vu0_cos(a), s = vu0_sin(a);
    int i;

    for (i = 0; i < 4; i++) {
        float x = m[i][0], y = m[i][1];

        m[i][0] = x * c - y * s;
        m[i][1] = x * s + y * c;
    }
}

/* 0x00255620, 0x4D8 bytes. One frame of duel kind 0 (one unit, `s` the duel state): before
 * phase 4 the two cameras are placed; phases 0-5 show the start effect (by the unit's kind
 * +0x182), wait 25, show the place effect, run the view 55 frames (unit slowed to 3/55), then put
 * the camera back and give the unit its end effects, and finally follow it (0x00164440). Returns
 * 1. */
int func_00255620(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0);
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    float step;
    int fx_a, fx_b, fx_end;
    u8 kind;

    if (*(u32 *)(s + 0x24) < 4) {
        func_00254470(CAMERA_K(0),
                      (float *)PS2_PTR(0x0076E9C0 + lead[0x14E] * 0x140 + SEQ_INT(s, 4) * 0x20),
                      lead, lead + 0x40);
        func_00254470(CAM_5B4BC0,
                      (float *)PS2_PTR(0x0076EA40 + lead[0x14E] * 0x140 + SEQ_INT(s, 0x34) * 0x20),
                      lead, lead + 0x40);
    }

    kind = lead[0x182];
    step = SEQ_F32(s, 8);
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
    if (lead[0x19D] & 0x20)
        fx_b = 0x164;

    switch (*(u32 *)(s + 0x24)) {
    case 0:
        SPAD_D60 = 5;
        func_001C8620((u8 *)PS2_PTR(0x0072CEB0 + lead[0x14E] * 0x120), fx_a,
                      (u8 *)PS2_PTR(CUR_VIEW + 0x1C0), 0, flag | 0x324);
        s[0x6D] = 1;
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 2:
        SPAD_D60 = 7;
        func_001C8620(s + 0x150, fx_b, (u8 *)PS2_PTR(CUR_VIEW + 0x1C0),
                      0x00410AD0 + SEQ_INT(s, 4) * 0x10, flag | 0x221);
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        break;
    case 3:
        step = step * 0.054545455f;   /* 3 / 55 */
        func_0020EFF0(SEQ_F32(s, 8), s + 0x90);
        if (55.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 4:
        restore_camera();
        s[0x6D] = 0;
        GP_INT(0x0045CC80) = 8;
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        side_effects(lead, kind, flag);
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        break;
    case 5:
        func_00164440(SEQ_F32(s, 8), 50.0f, (int *)PS2_PTR(0x005B49E0));
        break;
    }

    func_00150290(lead, (const float *)PS2_PTR(0x700000C0), 0);
    func_0015EE10(step, 1.0f, lead);
    func_0020F040((float *)(s + 0x90), CAMERA_K(0), 0, 0);
    func_001C8A00();
    return 1;
}

/* 0x00255B00, 0x1FC bytes. Draws duel kind 0 (unless in phase 5): the screen quads of the
 * current camera place (place file +8 offset, 0x60 bytes per place: up to three quads by the
 * flags 0x0045CDF4..0x0045CDFC, the second and third blended by the word at 0x0040C618) and a
 * full-screen one (flag 0x0045D524), then the shadow colour and the unit in the shadow pass. */
void func_00255B00(u8 *s)
{
    int blend = *(int *)PS2_PTR(0x0040C618);   /* (the original loads it as a doubleword) */
    u8 *lead = SEQ_UNIT(s, 0);
    float *view = (float *)(s + 0x90);
    float *quads;
    u8 *base;

    if (SEQ_INT(s, 0x24) == 5)
        return;
    base = (u8 *)PS2_PTR(*(u32 *)(s + 0x48));
    quads = (float *)(base + *(int *)(base + 8) + SEQ_INT(s, 4) * 0x60);
    func_0020F130();
    if (GP_INT(0x0045CDF4) != 0)
        func_0020F1D0(0.0f, 0.0f, view, quads, 0);
    if (GP_INT(0x0045CDF8) != 0)
        func_0020F1D0(0.03125f, 1.0f, view, quads + 8, blend);
    if (GP_INT(0x0045CDFC) != 0)
        func_0020F1D0(0.03125f, 1.0f, view, quads + 16, blend);
    if (GP_INT(0x0045D524) != 0) {
        float full[8] = { 0.0f, 0.0f, 512.0f, 0.0f, 0.0f, 448.0f, 512.0f, 448.0f };

        func_0020F1D0(0.0f, 1.0f, view, full, 0);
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

/* 0x00255EA0, 0x45C bytes. One frame of duel kind 1: the camera (0x005B4BC0) is placed from the
 * duel state's place (+0x34, the 8-float record at 0x0076E9C0 + side * 0x140 + 0xE0), moved
 * while the motion (+0x70) lasts by its components 3-5 turned by the record's angle (word 7)
 * through the view matrix; phase 0 shows the unit's effect (at its node middle or position when
 * the unit has nodes, 0x001C7F30, else on the camera 0x001C8340) and skips to phase 2; phase 1
 * waits 10, phase 2 holds the unit 50 frames. Returns 1. */
int func_00255EA0(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0);
    float step = SEQ_F32(s, 8);
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    float pos[8], c[4];
    const float *src;
    u8 *mot;
    int k;

    /* (the original falls back to the record at 0x0076EC40 when this address is 0: never) */
    src = (const float *)PS2_PTR(0x0076E9C0 + lead[0x14E] * 0x140 + SEQ_INT(s, 0x34) * 0x20 + 0xE0);
    for (k = 0; k < 8; k++)
        pos[k] = src[k];

    mot = (u8 *)PS2_PTR(*(u32 *)(s + 0x70));
    if (SEQ_F32(s, 0x1C) <= (float)(u32)(*(int *)(mot + 8) - 1)) {
        float key[8], m[4][4], v[4], r[4];
        const float *spm = (const float *)PS2_PTR(0x70000000);    /* (scratchpad) view matrix */
        int i, j;

        func_001479D0(SEQ_F32(s, 0x1C), s + 0x70, key);
        v[0] = key[3];
        v[1] = key[4];
        v[2] = key[5];
        v[3] = 0.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                m[i][j] = spm[i * 4 + j];
        rot_z(m, pos[7]);
        for (j = 0; j < 4; j++)
            r[j] = m[0][j] * v[0] + m[1][j] * v[1] + m[2][j] * v[2] + m[3][j] * v[3];
        pos[3] += r[0];
        pos[4] += r[1];
        pos[5] += r[2];
    }
    func_00254470(CAM_5B4BC0, pos, lead, lead + 0x40);

    switch (SEQ_INT(s, 0x24)) {
    case 0:
        s[0x6D] = 1;
        step = 0.0f;
        SPAD_D60 = 0;
        if (func_003E23E0(lead) == 0) {
            u8 *eye;

            SPAD_D60 = 9;
            eye = (u8 *)PS2_PTR(CUR_VIEW + 0x1C0);
            func_001C8340(func_003E2390(lead), eye, 0, flag | 0x228);
        } else {
            if (*(u32 *)(lead + 0x11C) == 0) {
                for (k = 0; k < 4; k++)
                    c[k] = ((float *)(lead + 0x40))[k];
            } else {
                node_middle(c, lead);
            }
            if (func_003E2510(lead) != 0)
                flag |= 8;
            SPAD_D60 = 9;
            func_001C7F30(func_003E2390(lead), c, 0, flag | 0x220);
        }
        /* (two steps on: phase 1 is skipped) */
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        break;
    case 1:
        if (10.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24) = 2;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 2:
        step = 0.0f;
        if (50.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24) = 3;
            SEQ_F32(s, 0xC) = 0.0f;
        }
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
    u8 *lead = SEQ_UNIT(s, 0), *other = SEQ_UNIT(s, 1), *u, *g;
    u32 officer = *(u32 *)PS2_PTR(0x00669D60 + lead[0x14E] * 0x48 + 0x88);
    float step_a, step_b, guard_step;
    float c[4];
    u32 flag, i;
    int fx_end, k;
    u8 kind;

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
            SEQ_INT(s, 0x24 + k * 4) = 0;
            s[0x6C] &= (u8)~(1 << k);
        }
    }

    /* ---- the lead unit ---- */
    SEQ_INT(s, 4) = 0;
    flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    switch (*(u32 *)(s + 0x24)) {
    case 0:
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 2:
        if (other[0x14E] < 2) {
            SPAD_D60 = 7;
            func_001C8620(s + 0x150, 0x164, (u8 *)PS2_PTR(0x005B4D80 + lead[0x14E] * 0x240),
                          0x00410AD0 + SEQ_INT(s, 4) * 0x10, flag | 0x221);
            SPAD_D60 = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CEB0 + lead[0x14E] * 0x120), 0x145,
                          (u8 *)PS2_PTR(0x005B4D80 + lead[0x14E] * 0x240), 0, flag | 0x324);
        } else {
            SPAD_D60 = 7;
            func_001C8620(s + 0x150, 0x164, (u8 *)PS2_PTR(0x005B4D80),
                          0x00410AD0 + SEQ_INT(s, 4) * 0x10, 0x261);
            SPAD_D60 = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CEB0), 0x145, (u8 *)PS2_PTR(0x005B4D80), 0, 0x364);
        }
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        break;
    case 3:
        step_a = step_a * 0.054545455f;   /* 3 / 55 */
        func_0020EFF0(SEQ_F32(s, 8), s + 0x90);
        if (55.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 4:
        step_a = 0.0f;
        if (SEQ_INT(s, 0x28) == 4) {
            u8 *first = SEQ_UNIT(s, 0);

            if (*(u32 *)(s + 0x38) != 0) {
                for (i = 0; i < 4; i++) {
                    if (*(u32 *)(s + 0x38 + i * 4) == 0)
                        continue;
                    u = SEQ_UNIT(s, i);
                    SEQ_F32(s, 0x5C + i * 4) = func_002545C0(u);
                    if (u != first)
                        func_00254A60(first, u);
                }
            }
            func_00254C60(s, CAM_5B4BC0);
            s[0x6D] = 1;
            if (((u8 *)PS2_PTR(0x00425FA0))[officer] != 0) {
                node_middle(c, lead);
                SPAD_D60 = 9;
                func_001C7F30(*(int *)PS2_PTR(0x00425F30 + officer_slot(officer) * 4), c, 0, 0x220);
                node_middle(c, other);
                func_001C7F30(*(int *)PS2_PTR(0x00425F30 + officer_slot(officer) * 4), c, 0, 0x220);
            } else {
                SPAD_D60 = 9;
                func_001C8340(*(int *)PS2_PTR(0x00425F30 + officer_slot(officer) * 4),
                              (u8 *)PS2_PTR(0x005B4D80), 0, 0x228);
            }
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        } else if (25.0f <= SEQ_F32(s, 0xC) && SEQ_INT(s, 0x28) == 8) {
            lead[0x19D] &= ~0x20;
            /* (two steps on: phase 5 is skipped) */
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 5:
        step_a = 0.0f;
        if (60.0f <= SEQ_F32(s, 0xC)) {
            SEQ_INT(s, 0x24)++;
            SEQ_F32(s, 0xC) = 0.0f;
        }
        break;
    case 6:
        SEQ_F32(s, 0x20) = SEQ_F32(s, 0x1C) + 15.0f;
        if (SETTINGS_F60 & 2)
            func_0017AA80(CAM_5B4BC0, 0);
        else
            func_0017A920(CAM_5B4BC0);
        restore_camera();
        s[0x6D] = 0;
        GP_INT(0x0045CC80) = 8;
        func_00254610(SEQ_F32(s, 0x4C), lead);
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        side_effects(lead, kind, flag);
        SEQ_INT(s, 0x24)++;
        SEQ_F32(s, 0xC) = 0.0f;
        SETTINGS_F60 &= ~0x200u;
        break;
    case 7:
        func_00164440(SEQ_F32(s, 8), 50.0f, (int *)PS2_PTR(0x005B49E0 + lead[0x14E] * 0xF0));
        break;
    }

    /* ---- the second unit ---- */
    SEQ_INT(s, 4) = 1;
    flag = other[0x14E] == 0 ? 0x40 : 0x80;
    switch (*(u32 *)(s + 0x28)) {
    case 0:
        SEQ_INT(s, 0x28)++;
        SEQ_F32(s, 0x10) = 0.0f;
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0x10)) {
            SEQ_INT(s, 0x28)++;
            SEQ_F32(s, 0x10) = 0.0f;
        }
        break;
    case 2:
        if (other[0x14E] < 2) {
            SPAD_D60 = 7;
            func_001C8620(s + 0x270, 0x164, (u8 *)PS2_PTR(0x005B4D80 + other[0x14E] * 0x240),
                          0x00410AD0 + SEQ_INT(s, 4) * 0x10, flag | 0x221);
            SPAD_D60 = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CEB0 + other[0x14E] * 0x120), 0x145,
                          (u8 *)PS2_PTR(0x005B4D80 + other[0x14E] * 0x240), 0, flag | 0x324);
        } else {
            SPAD_D60 = 7;
            func_001C8620(s + 0x270, 0x164, (u8 *)PS2_PTR(0x005B4D80),
                          0x00410AD0 + SEQ_INT(s, 4) * 0x10, 0x2A1);
            SPAD_D60 = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CFD0), 0x145, (u8 *)PS2_PTR(0x005B4D80), 0, 0x3A4);
        }
        SEQ_INT(s, 0x28)++;
        SEQ_F32(s, 0x10) = 0.0f;
        break;
    case 3:
        step_b = step_b * 0.054545455f;   /* 3 / 55 */
        func_0020EFF0(SEQ_F32(s, 8), s + 0xC0);
        if (SEQ_F32(s, 0xE0) <= 0.0f)
            SETTINGS_F60 |= 0x200;
        if (55.0f <= SEQ_F32(s, 0x10)) {
            SEQ_INT(s, 0x28)++;
            SEQ_F32(s, 0x10) = 0.0f;
        }
        break;
    case 4:
        SEQ_INT(s, 0x28)++;
        step_b = 0.0f;
        SEQ_F32(s, 0x10) = 0.0f;
        break;
    case 5:
        step_b = 0.0f;
        if (60.0f <= SEQ_F32(s, 0x10)) {
            SEQ_INT(s, 0x28)++;
            SEQ_F32(s, 0x10) = 0.0f;
        }
        break;
    case 6:
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(other), 10, flag | 0x208);
        func_00253300(4, other);
        if (other[0x14E] < 2)
            side_effects(other, kind, flag);
        func_00254610(SEQ_F32(s, 0x50), other);
        SEQ_INT(s, 0x28)++;
        SEQ_F32(s, 0x10) = 0.0f;
        break;
    case 7:
        if (other[0x14E] < 2)
            func_00164440(SEQ_F32(s, 8), 50.0f, (int *)PS2_PTR(0x005B49E0 + other[0x14E] * 0xF0));
        break;
    default:
        step_b = 0.0f;
        break;
    }

    /* ---- the units ---- */
    for (i = 0; i < 4; i++) {
        if (*(u32 *)(s + 0x38 + i * 4) == 0)
            continue;
        u = SEQ_UNIT(s, i);
        func_00150290(u, (const float *)PS2_PTR(0x700000C0), 0);
        if (i != 0 && u[0x14E] < 2) {
            func_00177530(u[0x14E]);
            *(u32 *)(u + 0x13C) &= 4;
        }
        func_0015EE10(step_a, 1.0f, u);
    }

    /* the bodyguards (units 0x89 + side * 3 + k) of a unit of kind 4 */
    g = 0;
    guard_step = 0.0f;
    if (unit_kind(lead) == 4) {
        guard_step = step_a;
        g = lead;
    } else if (unit_kind(other) == 4) {
        guard_step = step_b;
        g = other;
    }
    if (g != 0) {
        for (k = 0; k < 3; k++) {
            u8 *b = (u8 *)PS2_PTR(0x00574DE0 + (k + g[0x14E] * 3 + 0x89) * 0x630);

            /* (the original also skips a null unit address, which this never is) */
            if ((b[0x198] & 2) && b[0x15A] == 3)
                func_0015EE10(guard_step, 1.0f, b);
        }
    }

    func_0020F040((float *)(s + 0x90), CAMERA_K(0), lead[0x14E], 1);
    func_0020F040((float *)(s + 0xC0), CAMERA_K(1), other[0x14E], 1);
    func_001C8A00();
    return 1;
}

/* Which unit, view and camera a screen half shows: the unit on side `side` among the two (the
 * lead with view +0x90 and camera 0, else the second unit with view +0xC0 and camera 1). */
static u8 *half_pick(u8 *s, int side, u8 **view, int *cam)
{
    u8 *lead = SEQ_UNIT(s, 0);

    if (lead[0x14E] == side) {
        *view = s + 0x90;
        *cam = func_00254080(0);
        return lead;
    }
    *view = s + 0xC0;
    *cam = func_00254080(1);
    return SEQ_UNIT(s, 1);
}

/* 0x002577C0, 0x354 bytes. Draws duel kind 2 split screen (before phase 6, and not while the
 * sequence's waiting phases 5-6 run: the second unit's for kinds 2 and 4, the lead's for kind 3):
 * the top half (flag 0x0045CE10) for the unit on side 0 and the bottom half (flag 0x0045CE14,
 * camera 0x005B4E00 for two players) for side 1, each by 0x002576A0; with a computer second unit
 * both halves use the camera 0x005B4BC0 and the extra passes 0x001C95C0 (0, 2) / (1, 3) by the
 * flags 0x0045CE18 / 0x0045CE1C. */
void func_002577C0(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0), *other = SEQ_UNIT(s, 1), *u, *view;
    u32 phase = *(u32 *)(s + 0x24);
    int kind, skip, cam;
    float rect[8];

    if (phase >= 6)
        return;
    kind = SEQ_INT(s, 0);
    if (kind == 4 || kind == 2)
        skip = SEQ_INT(s, 0x28) == 5 || SEQ_INT(s, 0x28) == 6;
    else if (kind == 3)
        skip = phase == 5 || phase == 6;
    else
        skip = 0;
    if (skip)
        return;

    if (GP_INT(0x0045CE10) != 0) {
        u = half_pick(s, 0, &view, &cam);
        shadow_colour_packet();
        rect[0] = 0.0f;
        rect[1] = 0.0f;
        rect[2] = 512.0f;
        rect[3] = 0.0f;
        rect[4] = 0.0f;
        rect[5] = 224.0f;
        rect[6] = 512.0f;
        rect[7] = 224.0f;
        CUR_VIEW = 0x005B4BC0;
        if (other[0x14E] < 2)
            func_002576A0((int)PS2_ADDR(u), (int)PS2_ADDR(view), (int)PS2_ADDR(rect), cam, 0,
                          lead[0x14E] == 0 ? 0 : 1);
        else
            func_002576A0((int)PS2_ADDR(u), (int)PS2_ADDR(view), (int)PS2_ADDR(rect), cam, 0, 4);
    }

    if (GP_INT(0x0045CE14) != 0) {
        u = half_pick(s, 1, &view, &cam);
        rect[0] = 0.0f;
        rect[1] = 224.0f;
        rect[2] = 512.0f;
        rect[3] = 224.0f;
        rect[4] = 0.0f;
        rect[5] = 448.0f;
        rect[6] = 512.0f;
        rect[7] = 448.0f;
        if (other[0x14E] < 2) {
            CUR_VIEW = 0x005B4E00;
            func_002576A0((int)PS2_ADDR(u), (int)PS2_ADDR(view), (int)PS2_ADDR(rect), cam, 1,
                          lead[0x14E] == 1 ? 0 : 1);
        } else {
            CUR_VIEW = 0x005B4BC0;
            func_002576A0((int)PS2_ADDR(u), (int)PS2_ADDR(view), (int)PS2_ADDR(rect), cam, 1, 4);
        }
    }

    if (other[0x14E] >= 2) {
        CUR_VIEW = 0x005B4BC0;
        if (GP_INT(0x0045CE18) != 0)
            func_001C95C0(0, 2);
        if (GP_INT(0x0045CE1C) != 0)
            func_001C95C0(1, 3);
    }
}

/* 0x00257B20, 0x1A8 bytes. Draws a full-screen cut-in (used by duel kinds 3 and 4): the plain
 * screen quad, the effect slot +0x5D0 with its place (+0x6C0 = 0x0076EE60, +0x6C4 = 0x00410AD0)
 * on the camera 0x0076ECA0, then the shadow colour and every unit that has nodes in the shadow
 * pass (flag bit 3 of +0x198 cleared). */
void func_00257B20(u8 *s)
{
    float rect[8] = { 0.0f, 0.0f, 512.0f, 0.0f, 0.0f, 448.0f, 512.0f, 448.0f };
    float off[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    u32 i;

    func_0020F130();
    func_0020F1D0(0.0f, 0.0f, off, rect, 0);
    func_0020F190();
    *(u32 *)(s + 0x6C0) = 0x0076EE60;
    *(u32 *)(s + 0x6C4) = 0x00410AD0;
    CUR_VIEW = 0x0076ECA0;
    func_001CAF50(s + 0x5D0);
    shadow_colour_packet();
    func_0014FCB0(CAM_5B4BC0);
    func_0014FE00();
    func_001500E0(100);
    for (i = 0; i < 4; i++) {
        u8 *u;

        if (*(u32 *)(s + 0x38 + i * 4) == 0)
            continue;
        u = SEQ_UNIT(s, i);
        if (*(u32 *)(u + 0x11C) == 0)
            continue;
        u[0x198] &= ~8;
        func_00147F70(PS2_PTR(*(u32 *)(u + 0x130)), u[0x14F]);
        func_001698D0(u, 0);
    }
}
