/*
 * duel_parts.c - a two-player battle sequence (0x00259740), the flashing player markers
 * (0x0025B880) and an officer list window of the Empire screens (0x00298A00).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_PARTS_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Callees not defined in src/ yet (arguments as the machine code reads them). */
void func_00254470(u8 *o, u8 *src);           /* reads a0, a1 only (callers also set a2, a3) */
void func_00254A60(u8 *a, u8 *b);
void func_00254C60(u8 *o, u8 *cam);
void func_00257CD0(u8 *o);
void func_00258310(u8 *o, u8 *cam);
void func_002586E0(u8 *o, u8 *cam);
void func_00254610(float f, u8 *unit);
void func_0017AA80(u8 *cam, int b);
void func_0020EFF0(float dt, float *block);
void func_0028EED0(float *out, float *pos);   /* a1 is passed on to func_001911A0 */
void func_00295070(int x, int y, int w, float *mark, int layer, int kind, int mode, int marked);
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

/* Object fields (hypotheses): +4 player being run (0/1), +8 frame time, +0xC / +0x10 the players'
 * step timers, +0x24 / +0x28 their steps, +0x38..+0x44 four unit addresses, +0x5C.. a float per
 * unit, +0x6C steps to restart (bit per slot), +0x6D a flag, +0x90 / +0xC0 float blocks. */
#define O_INT(o, off) (*(int *)((o) + (off)))
#define O_F32(o, off) (*(float *)((o) + (off)))
#define O_UNIT(o, k) (*(u32 *)((o) + 0x38 + (k) * 4))
#define CAMERA ((u8 *)PS2_PTR(0x005B4BC0))
#define SETTINGS_FLAGS (*(u32 *)PS2_PTR(0x00669F60))
#define SPRITE_BANK (*(u32 *)PS2_PTR(0x0045D2C0))

/* The id of the table 0x00410B20 for `n` units (1-4). */
static int unit_count_id(int n)
{
    return *(int *)PS2_PTR(0x00410B20 + (n - 1) * 4);
}

/* The kind byte of unit `u` (+0x110 record, +0x1C), 0x6A without a record. */
static u8 unit_kind(u8 *u)
{
    u32 r = *(u32 *)(u + 0x110);

    return r == 0 ? 0x6A : ((u8 *)PS2_PTR(r))[0x1C];
}

/* The two marks of a player's unit `u` of kind `kind` (2: two, 1: one), kept at 0x0072C750 +
 * player * 8. */
static void set_marks(u8 *u, int kind, u32 flags)
{
    u8 *m;

    if (kind == 2) {
        SPAD32(0x70000D60) = 9;
        m = func_001C8340(0x168, (u8 *)PS2_PTR(SPRITE_BANK + 0x1C0), 0, flags | 0x325);
        *(u32 *)PS2_PTR(0x0072C750 + u[0x14E] * 8) = PS2_ADDR(m);
        m = func_001C8340(0x168, (u8 *)PS2_PTR(SPRITE_BANK + 0x1C0), 0, flags | 0x325);
        *(u32 *)PS2_PTR(0x0072C754 + u[0x14E] * 8) = PS2_ADDR(m);
    } else if (kind == 1) {
        SPAD32(0x70000D60) = 9;
        m = func_001C8340(0x167, (u8 *)PS2_PTR(SPRITE_BANK + 0x1C0), 0, flags | 0x325);
        *(u32 *)PS2_PTR(0x0072C750 + u[0x14E] * 8) = PS2_ADDR(m);
        *(u32 *)PS2_PTR(0x0072C754 + u[0x14E] * 8) = 0;
    }
}

/* 0x00259740, 0xE10 bytes. One frame of a sequence shown for two players (a duel or joint
 * special attack?): each player runs its own step machine (+0x24 for the first, +0x28 for the
 * second: wait, effects 0x221/0x324, camera move, unit gathering, end), then every unit, and the
 * bodyguards of the player whose unit kind is 4, get their frame (func_0015EE10) with a time
 * scaled by the step. Returns 1. */
int func_00259740(u8 *o)
{
    u8 *u1 = (u8 *)PS2_PTR(O_UNIT(o, 0));
    u8 *u2 = (u8 *)PS2_PTR(O_UNIT(o, 1));
    float dt1, dt2, dt_guards = 0.0f;
    u8 kind, n;
    int effect, id, k, flag;
    u32 flags;
    u8 *leader;

    if (*(u32 *)(o + 0x24) < 5) {
        O_INT(o, 4) = 0;
        func_00254470((u8 *)PS2_PTR(func_00254080(0)),
                      (u8 *)PS2_PTR(0x0076E9C0 + u1[0x14E] * 0x140 + O_INT(o, 4) * 0x20));
        O_INT(o, 4) = 1;
        func_00254470((u8 *)PS2_PTR(func_00254080(1)),
                      (u8 *)PS2_PTR(0x0076E9C0 + u2[0x14E] * 0x140 + O_INT(o, 4) * 0x20));
    }
    dt1 = O_F32(o, 8);
    dt2 = dt1;
    kind = u1[0x182];
    if (kind == 2)
        effect = 0x15E;
    else if (kind == 1)
        effect = 0x159;
    else
        effect = 0x154;
    id = unit_count_id(func_00254550((int)PS2_ADDR(o)));

    for (k = 0; k < 4; k++) {
        u32 bit = 1u << k;

        if (o[0x6C] & bit) {
            O_INT(o, 0x24 + k * 4) = 0;
            o[0x6C] &= (u8)~bit;
        }
    }

    /* The first player. */
    O_INT(o, 4) = 0;
    n = u1[0x14E];
    flags = n == 0 ? 0x40 : 0x80;
    switch (O_INT(o, 0x24)) {
    case 0:
        O_INT(o, 0x24)++;
        O_F32(o, 0xC) = 0.0f;
        break;
    case 1:
        if (25.0f <= O_F32(o, 0xC)) {
            O_INT(o, 0x24)++;
            O_F32(o, 0xC) = 0.0f;
        }
        break;
    case 2:
        /* (the original tests the second player's number here) */
        if (u2[0x14E] < 2) {
            SPAD32(0x70000D60) = 7;
            func_001C8620(o + 0x150, id, (u8 *)PS2_PTR(0x005B4D80 + u1[0x14E] * 0x240),
                          0x00410AD0 + O_INT(o, 4) * 0x10, flags | 0x221);
            SPAD32(0x70000D60) = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CEB0 + u1[0x14E] * 0x120), 0x145,
                          (u8 *)PS2_PTR(0x005B4D80 + u1[0x14E] * 0x240), 0, flags | 0x324);
        } else {
            SPAD32(0x70000D60) = 7;
            func_001C8620(o + 0x150, id, (u8 *)PS2_PTR(0x005B4D80),
                          0x00410AD0 + O_INT(o, 4) * 0x10, 0x261);
            SPAD32(0x70000D60) = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CEB0), 0x145, (u8 *)PS2_PTR(0x005B4D80), 0, 0x364);
        }
        O_INT(o, 0x24)++;
        O_F32(o, 0xC) = 0.0f;
        break;
    case 3:
        dt1 *= 0.054545455f;
        func_0020EFF0(O_F32(o, 8), (float *)(o + 0x90));
        if (55.0f <= O_F32(o, 0xC)) {
            O_INT(o, 0x24)++;
            O_F32(o, 0xC) = 0.0f;
        }
        break;
    case 4:
        dt1 = 0.0f;
        flag = 0;
        if (O_INT(o, 0x28) == 4) {
            flag = 1;
        } else {
            if (!(25.0f <= O_F32(o, 0xC)) || O_INT(o, 0x28) != 8)
                break;
            if ((u32)func_00254550((int)PS2_ADDR(o)) >= 3) {
                func_00254580((int)PS2_ADDR(o), 1);
                flag = 1;
            }
        }
        if (flag == 0) {
            u1[0x19D] &= ~0x20;
            func_00258050(o);
            O_INT(o, 0x24)++;
            O_F32(o, 0xC) = 0.0f;
            O_INT(o, 0x24)++;
            O_F32(o, 0xC) = 0.0f;
            break;
        }
        func_00258050(o);
        {
            u32 first = O_UNIT(o, 0);

            if (func_00254550((int)PS2_ADDR(o)) == 2) {
                if (first != 0) {
                    for (k = 0; k < 4; k++) {
                        u32 u = O_UNIT(o, k);

                        if (u != 0) {
                            O_F32(o, 0x5C + k * 4) = func_002545C0((u8 *)PS2_PTR(u));
                            if (u != first)
                                func_00254A60((u8 *)PS2_PTR(first), (u8 *)PS2_PTR(u));
                        }
                    }
                }
                func_00254C60(o, CAMERA);
            } else {
                func_00257CD0(o);
                func_00258310(o, CAMERA);
            }
        }
        o[0x6D] = 1;
        id = unit_count_id(func_00254550((int)PS2_ADDR(o)));
        SPAD32(0x70000D60) = 7;
        func_001C8620(o + 0x5D0, id, (u8 *)PS2_PTR(func_002540A0()), 0x00410AD0, 0x221);
        O_INT(o, 0x24)++;
        O_F32(o, 0xC) = 0.0f;
        if (func_00254550((int)PS2_ADDR(o)) == 2)
            O_F32(o, 0xC) = 60.0f;
        break;
    case 5:
        dt1 = 0.0f;
        func_002586E0(o, CAMERA);
        if (120.0f <= O_F32(o, 0xC)) {
            O_INT(o, 0x24)++;
            O_F32(o, 0xC) = 0.0f;
        }
        break;
    case 6: {
        float *cam = (float *)PS2_PTR(0x005B4D80);
        float *src = (float *)PS2_PTR(0x0076EC60);

        O_F32(o, 0x20) = O_F32(o, 0x1C) + 15.0f;
        if (SETTINGS_FLAGS & 2)
            func_0017AA80(CAMERA, 0);
        else
            func_0017A920(CAMERA);
        /* the camera's position and target (w = 1) and two more floats */
        cam[0] = src[0];
        cam[1] = src[1];
        cam[3] = 1.0f;
        cam[2] = src[2];
        cam[4] = src[3];
        cam[5] = src[4];
        cam[7] = 1.0f;
        cam[6] = src[5];
        cam[0x19] = src[6];      /* 0x005B4DE4 */
        cam[0x18] = src[7];      /* 0x005B4DE0 */
        o[0x6D] = 0;
        *(int *)PS2_PTR(0x0045CC80) = 8;
        func_00254610(O_F32(o, 0x4C), u1);
        SPAD32(0x70000D60) = 0;
        func_001C8780(effect, (int)PS2_ADDR(u1), 10, flags | 0x208);
        func_00253300(4, u1);
        set_marks(u1, kind, flags);
        func_002580C0(o);
        O_INT(o, 0x24)++;
        O_F32(o, 0xC) = 0.0f;
        SETTINGS_FLAGS &= ~0x200u;
        break;
    }
    case 7:
        func_00164440(O_F32(o, 8), 50.0f, (int *)PS2_PTR(0x005B49E0 + n * 0xF0));
        break;
    }

    /* The second player. */
    O_INT(o, 4) = 1;
    n = u2[0x14E];
    flags = n == 0 ? 0x40 : 0x80;
    switch (O_INT(o, 0x28)) {
    case 0:
        O_INT(o, 0x28)++;
        O_F32(o, 0x10) = 0.0f;
        break;
    case 1:
        if (25.0f <= O_F32(o, 0x10)) {
            O_INT(o, 0x28)++;
            O_F32(o, 0x10) = 0.0f;
        }
        break;
    case 2:
        if (n < 2) {
            SPAD32(0x70000D60) = 7;
            func_001C8620(o + 0x270, id, (u8 *)PS2_PTR(0x005B4D80 + u2[0x14E] * 0x240),
                          0x00410AD0 + O_INT(o, 4) * 0x10, flags | 0x221);
            SPAD32(0x70000D60) = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CEB0 + u2[0x14E] * 0x120), 0x145,
                          (u8 *)PS2_PTR(0x005B4D80 + u2[0x14E] * 0x240), 0, flags | 0x324);
        } else {
            SPAD32(0x70000D60) = 7;
            func_001C8620(o + 0x270, id, (u8 *)PS2_PTR(0x005B4D80),
                          0x00410AD0 + O_INT(o, 4) * 0x10, 0x2A1);
            SPAD32(0x70000D60) = 8;
            func_001C8620((u8 *)PS2_PTR(0x0072CFD0), 0x145, (u8 *)PS2_PTR(0x005B4D80), 0, 0x3A4);
        }
        O_INT(o, 0x28)++;
        O_F32(o, 0x10) = 0.0f;
        break;
    case 3:
        dt2 *= 0.054545455f;
        func_0020EFF0(O_F32(o, 8), (float *)(o + 0xC0));
        if (O_F32(o, 0xE0) <= 0.0f)
            SETTINGS_FLAGS |= 0x200;
        if (55.0f <= O_F32(o, 0x10)) {
            O_INT(o, 0x28)++;
            O_F32(o, 0x10) = 0.0f;
        }
        break;
    case 4:
        O_INT(o, 0x28)++;
        dt2 = 0.0f;
        O_F32(o, 0x10) = 0.0f;
        if (func_00254550((int)PS2_ADDR(o)) == 2)
            O_F32(o, 0x10) = 60.0f;
        break;
    case 5:
        dt2 = 0.0f;
        if (120.0f <= O_F32(o, 0x10)) {
            O_INT(o, 0x28)++;
            O_F32(o, 0x10) = dt2;
        }
        break;
    case 6:
        SPAD32(0x70000D60) = 0;
        func_001C8780(effect, (int)PS2_ADDR(u2), 10, flags | 0x208);
        func_00253300(4, u2);
        if (u2[0x14E] < 2)
            set_marks(u2, kind, flags);    /* (the first player's unit kind) */
        func_00254610(O_F32(o, 0x50), u2);
        O_INT(o, 0x28)++;
        O_F32(o, 0x10) = 0.0f;
        break;
    case 7:
        if (n < 2)
            func_00164440(O_F32(o, 8), 50.0f, (int *)PS2_PTR(0x005B49E0 + n * 0xF0));
        break;
    default:
        dt2 = 0.0f;
        break;
    }

    /* Every unit's frame; the second one runs on the second player's time. */
    for (k = 0; k < 4; k++) {
        u32 a = O_UNIT(o, k);
        u8 *u;

        if (a == 0)
            continue;
        u = (u8 *)PS2_PTR(a);
        func_00150290(u, (const float *)PS2_PTR(0x700000C0), 0);
        if (k != 0 && u[0x14E] < 2) {
            func_00177530(u[0x14E]);
            *(u32 *)(u + 0x13C) &= 4;
        }
        func_0015EE10(k == 1 ? dt2 : dt1, 1.0f, u);
    }

    /* The bodyguards of the player whose unit kind is 4. */
    if (unit_kind(u1) == 4) {
        dt_guards = dt1;
        leader = u1;
    } else if (unit_kind(u2) == 4) {
        dt_guards = dt2;
        leader = u2;
    } else {
        leader = 0;
    }
    if (leader != 0) {
        for (k = 0; k < 3; k++) {
            u32 a = 0x00574DE0 + (k + leader[0x14E] * 3 + 0x89) * 0x630;
            u8 *g = (u8 *)PS2_PTR(a);

            if (a != 0 && (g[0x198] & 2) && g[0x15A] == 3)
                func_0015EE10(dt_guards, 1.0f, g);
        }
    }

    func_0020F040((float *)(o + 0x90), (u8 *)PS2_PTR(func_00254080(0)), u1[0x14E], 1);
    func_0020F040((float *)(o + 0xC0), (u8 *)PS2_PTR(func_00254080(1)), u2[0x14E], 1);
    func_001C8A00();
    return 1;
}

/* ---- flashing markers (0x0025B880) ---- */

/* 0x0025B880, 0x5F8 bytes. Places the four markers of set `slot` around (x, y) in the sprite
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

#define TEXT_STYLE(o) (*(u32 *)PS2_PTR(0x0056CCA0 + (o)))
#define SETTING(a) (*(int *)PS2_PTR(a))

static void list_text_style(u32 w)
{
    TEXT_STYLE(4) = w;
    TEXT_STYLE(8) = w;
    TEXT_STYLE(0xC) = w;
    TEXT_STYLE(0x10) = w;
}

static void list_text_size16(void)
{
    *(float *)PS2_PTR(0x0056CCC0) = 16.0f;
    *(float *)PS2_PTR(0x0056CCC4) = 16.0f;
}

/* A 16 x 16 arrow sprite: entry `e` of the sprite table (u, v, texture - 0x3F53), alpha
 * `alpha`, from x0 to x1 and screen rows y0 / y1 (already in the list's GS form). */
static void list_arrow(const int *e, u32 alpha, int x0, int x1, int y0, int y1, int layer)
{
    int div = SPAD32(0x70000154);
    u64 tex1 = *(u64 *)PS2_PTR(0x0068F0F8);
    u8 *p = func_00105860(func_00106C90(tex1, e[2] + 0x3F53), 0);

    *(u64 *)(p + 0x18) = func_00106C90(tex1, e[2] + 0x3F53);
    *(u64 *)(p + 0x20) = (u64)(long long)(int)alpha << 24 | 0x3F80000000808080ULL;
    *(u64 *)(p + 0x28) = gs_uv(e[0] << 4 | 8, e[1] << 4 | 8);
    *(u64 *)(p + 0x38) = gs_uv((e[0] + 0xF) * 16 | 8, (e[1] + 0xF) * 16 | 8);
    *(u64 *)(p + 0x30) = gs_xyz(x0 * 16 + 0x7000, y0 / div + 0x8000, 0xFFFE);
    *(u64 *)(p + 0x40) = gs_xyz(x1 * 16 + 0x7000, y1 / div + 0x8000, 0xFFFE);
    func_00105900(p, layer);
}

/* A register packet (ALPHA_2?) with value `value`. */
static void list_alpha(u64 value, int layer)
{
    u8 *p = func_001050F0();

    *(u64 *)(p + 0x10) = value;
    *(u64 *)(p + 0x18) = 0x43;
    func_00105230(p, layer);
}

/* 0x00298A00, 0x1188 bytes. Draws a list window at (x, y): its frame (with a scroll bar when
 * `count` officers do not fit in the `shown` rows), the title of list kind `kind`, then one row
 * per shown officer of `list` (32-bit officer addresses; the window starts at `top - cursor`,
 * row `cursor` highlighted): row frame, a status icon, the officer's name. With `marker`, the
 * chosen officer's place on the map (or a fixed place) is shown by func_00295070; with `arrows`,
 * four flashing arrow sprites (page arrows `page`: 1 or 2 lit) are drawn. */
void func_00298A00(int x, int y, int z, int w, int layer, int kind, u8 *list, int count,
                   int shown, int cursor, int top, int page, int alpha, int marker, int arrows)
{
    int sprites[12];
    u8 left[6], right[6];
    char name[128];
    float mark[4];
    float pos[2];
    int size_w, size_h;
    int scroll, title_kind = 0, i, row_y;
    u32 row = (u8)cursor;

    (void)w;
    for (i = 0; i < 12; i++)
        sprites[i] = *(int *)PS2_PTR(0x004118A0 + i * 4);
    for (i = 0; i < 6; i++) {
        left[i] = *(u8 *)PS2_PTR(0x0045CE48 + i);
        right[i] = *(u8 *)PS2_PTR(0x0045CE50 + i);
    }

    scroll = shown < count;
    if (scroll) {
        func_001A3460(x + 0xB8, y + 0x1B, z, 0x10, 0x100, (u8)alpha, count, shown,
                      (u8)top - (u8)cursor, layer);
        func_002C80A0(x, y, z, 0xD0, 0x18, 0x80, layer);
    } else {
        func_002C80A0(x, y, z, 0xC0, 0x18, 0x80, layer);
    }
    /* (the original leaves this register unset for other kinds) */
    if (kind == 2)
        title_kind = 4;
    else if (kind == 1)
        title_kind = 1;
    else if (kind == 0)
        title_kind = 3;
    func_00120928(name, func_00362A20(kind));
    func_002C4C50(16.0f, name, x + 0x18, y + 4, scroll ? 0xA0 : 0x90, layer, 0, title_kind);

    for (i = 0; i < shown; i++) {
        u8 *officer = (u8 *)PS2_PTR(*(u32 *)(list + ((int)(u8)top - (int)row + i) * 4));
        u8 *group = func_0034A740(officer);
        u8 *names;

        row_y = y + i * 0x18 + 0x18;
        func_002C80A0(x + 8, row_y, z, 0xB0, 0x18, 0x80, layer);
        if ((u32)i == row)
            func_002C8500(x + 8, row_y, z, 0xB0, 0x18, 0x80, layer);
        if (func_0033B3B0((u8 **)group) != 0) {
            u8 *rec = func_00338410((u32)(((int)PS2_ADDR(group) - 0x006A1D58) / 0x68));

            func_003B39A0(x + 0x18, row_y + 1, layer, 0x14, 0x14, func_002F6850(*(u16 *)rec));
        } else if (func_0033B440((u8 **)group) != 0) {
            func_003B51E0(x + 0x18, row_y + 1, 0, layer);
        } else if (func_0033B4E0((u8 **)group) != 0) {
            func_003B5240(x + 0x18, row_y + 1, 0, layer);
        }
        list_text_style(6);
        list_text_size16();
        names = (u8 *)PS2_PTR(*(u32 *)(officer + 8));
        func_00146B40((const u8 *)func_0019B170(name, *(u16 *)names, *(u16 *)(names + 2)),
                      x + 0x2E, row_y + 3, 0x7A, 0x10, layer, 0);
        list_text_size16();
        list_text_style(5);
    }

    if (marker != 0 && count > 0) {
        u8 *officer = (u8 *)PS2_PTR(*(u32 *)(list + (u8)top * 4));
        u8 *side = (u8 *)PS2_PTR(0x0073DA20 + *(int *)PS2_PTR(0x00772D4C) * 0x290);
        int mark_y = y + 0x13 + (row + 1) * 0x18;

        if ((*(u32 *)(officer + 0x84) & 0x8000) || (side[0x283] & 4)) {
            func_00295070(x + 0xE, mark_y, 0xA0, 0, layer, kind, 1, 0);
        } else {
            float fx = 500.0f + 1000.0f * (float)officer[0x46];
            float fy = 500.0f + 1000.0f * (float)officer[0x47];
            int map, inside = 0;
            u8 *names;

            /* the map in use (one of five when the setting at 0x00669DB8 is 2) */
            if (SETTING(0x00669DB8) == 2)
                map = SETTING(0x00669DC0 + (SETTING(0x00669F98) % 5) * 4);
            else
                map = SETTING(0x00669DC0);
            if (map == 3 || map == 4) {
                const int *r = (const int *)PS2_PTR(0x00440B70);

                for (i = 0; i < 2; i++, r += 4) {
                    if ((float)r[0] < fx && fx < (float)r[2] && (float)r[1] < fy &&
                        fy < (float)r[3]) {
                        inside = 1;
                        break;
                    }
                }
            }
            if (inside && *(u8 *)PS2_PTR(0x00669FB3) != 0) {
                pos[0] = *(float *)PS2_PTR(0x00440B90);
                pos[1] = *(float *)PS2_PTR(0x00440B94);
            } else {
                func_00291F10(officer, pos);
            }
            names = (u8 *)PS2_PTR(*(u32 *)(officer + 8));
            func_0019B170(name, *(u16 *)names, *(u16 *)(names + 2));
            func_0028EED0(mark, pos);
            list_text_size16();
            func_00146D80((const u8 *)name, &size_w, &size_h);
            list_text_size16();
            func_00295070(x + 0xE, mark_y, 0xB0, mark, layer, kind, 1, 1);
        }
    }

    if (arrows != 0) {
        u32 glow = func_002C5AE0((u8 *)PS2_PTR(0x00772D30)) & 0xFF;
        u32 pg = (u8)page;
        int y0 = screen_y(y + 3) * 16 - 0xE00;
        int y1 = screen_y(y + 0x13) * 16 - 0xE00;

        /* left arrow pair, then right arrow pair (shifted when there is a scroll bar) */
        list_arrow(&sprites[left[pg * 2] * 3], (u8)alpha, x + 6, x + 0x16, y0, y1, layer);
        list_alpha(0x48, layer);
        list_arrow(&sprites[right[pg * 2] * 3], pg == 1 ? 0x80 : glow, x + 6, x + 0x16, y0, y1,
                   layer);
        list_alpha(0x8000000044ULL, layer);
        if (scroll)
            list_arrow(&sprites[left[pg * 2 + 1] * 3], (u8)alpha, x + 0xBA, x + 0xCA, y0, y1,
                       layer);
        else
            list_arrow(&sprites[left[pg * 2 + 1] * 3], (u8)alpha, x + 0xAA, x + 0xBA, y0, y1,
                       layer);
        list_alpha(0x48, layer);
        if (scroll)
            list_arrow(&sprites[right[pg * 2 + 1] * 3], pg == 2 ? 0x80 : glow, x + 0xBA,
                       x + 0xCA, y0, y1, layer);
        else
            list_arrow(&sprites[right[pg * 2 + 1] * 3], pg == 2 ? 0x80 : glow, x + 0xAA,
                       x + 0xBA, y0, y1, layer);
        list_alpha(0x8000000044ULL, layer);
    }
}
