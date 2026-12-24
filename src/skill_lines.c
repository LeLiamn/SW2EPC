/*
 * skill_lines.c - officer screen parts: skill lines (0x002CE1B0) and the army page (0x003DC300).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SKILL_LINES_C
#include "sw2e_mem.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_002D5FE0   /* the original caller here also passes the level (unused) */
/* The original callers list the scale after the position (same registers), byte skill and level. */
void func_002D5FE0(int, int, int, float, int, int, int, u8, u8);
#define SW2E_OWN_PROTO_func_002D5C90
void func_002D5C90(int, int, int, float, int, int, int, int, u8);
#define SW2E_OWN_PROTO_func_002C4F40
void func_002C4F40(char *, int, int, float, int, int, int);
#define DRAW_NUMBER(f, text, x, y, z, a, b) func_002C4F40(text, x, y, f, z, a, b)
#define SW2E_OWN_PROTO_func_002D5CB0
void func_002D5CB0(int, int, int, float, int, int, int, int, u8);
#define DRAW_OWN_SKILL(f, x, y, a, b, c, layer, own, level) func_002D5FE0(x, y, a, f, b, c, layer, own, level)
#define DRAW_SKILL(f, x, y, a, b, c, layer, skill, level) func_002D5C90(x, y, a, f, b, c, layer, skill, level)
#define DRAW_LEARNT_SKILL(f, x, y, a, b, c, layer, skill, level) \
    func_002D5CB0(x, y, a, f, b, c, layer, skill, level)
#else
#define DRAW_NUMBER func_002C4F40
#define DRAW_SKILL func_002D5C90
#define DRAW_LEARNT_SKILL func_002D5CB0
#define DRAW_OWN_SKILL(f, x, y, a, b, c, layer, own, level) func_002D5FE0(f, x, y, a, b, c, layer, own)
#endif
#include "sw2e_protos.h"

/* ---- a skill line of the officer screens (0x002CE1B0) ---- */

int func_001204B0(char *out, const char *format, ...);   /* sprintf */
extern int g_0056CCA4[], g_0056CCA8[], g_0056CCAC[], g_0056CCB0[];   /* the text colour */
extern float g_0056CCC0[], g_0056CCC4[];                            /* the text size */
extern int g_0056CCB8[];
extern u32 g_00799A68[];
extern ps2ptr g_0043C120[];                                         /* the texts */
extern u64 g_0068F0F8[];
extern int g_0045CF60[];
typedef struct {
    u8 pad_0[0x1B98];
    struct { u8 b[8]; } e[0x28];         /* +0x1B98: skills, +5 the kind */
} SkillKinds;
extern SkillKinds g_00426620[];
#define g_70000154 (*(int *)PS2_PTR(0x70000154))
#define SL_COLOUR(c) (g_0056CCA4[0] = (c), g_0056CCA8[0] = (c), g_0056CCAC[0] = (c), g_0056CCB0[0] = (c))
#define SL_SIZE(s) (g_0056CCC0[0] = (s), g_0056CCC4[0] = (s))

/* 0x002CE1B0, 0x6FC bytes, matching. Draws skill `skill` of officer `officer` at (x, y) on layer `layer`
 * with alpha `alpha` (0xFF: the officer's special skill, its own page 0x28+): its level (from the
 * officer, the learnt skills `learnt`, or the table `table`: level in bits 0-6, new in bit 7), the
 * window (func_002C7310, a red frame for kind 3 skills), unless `no_text` its icon and level
 * (func_002D5FE0 / func_002D5C90 / func_002D5CB0) and its name or description (func_00146B40),
 * and a "new" mark when the skill was just learnt (a sprite at x + 0x130). `no_text` only marks
 * the window flag 0x56CCB8. */
#define TEXT_ENTRY(n) (*(ps2ptr *)((n) * 4 + (u8 *)g_0043C120))
static inline ps2ptr text_at(int n)
{
    return g_0043C120[n];
}

void func_002CE1B0(int x, int y, int a3, int a4, u8 alpha, int layer, unsigned int officer, u8 skill,
                   int no_text, int learnt, int table)
{
    int yy;
    int mark;
    u64 *p;
    u8 level;
    u8 own;
    char text[128];
    int fresh;
    u32 who;

    who = g_00799A68[0];
    if (table != 0) {
        if (skill == 0xFF) {
            u8 b = *(u8 *)PS2_PTR(table + (func_002F6A60(officer) & 0xFF));

            level = b & 0x7F;
            fresh = b & 0x80;
        } else {
            u8 b = *(u8 *)PS2_PTR(table + skill);

            level = b & 0x7F;
            fresh = b & 0x80;
        }
    } else if (skill == 0xFF) {
        level = func_0036DC00(officer);
    } else if (learnt != 0) {
        level = func_0036DBA0(officer, skill);
    } else {
        level = func_002F47A0(officer, skill);
    }
    if (level > 0 && (skill < 0x28 || skill >= 0xFF)) {
        func_002C7310(x, y, 0, a3, a4, alpha, layer);
        if (skill < 0x28 && ((SkillKinds *)g_00426620)->e[(int)skill].b[5] == 3)
            func_002D2790(x, y, 0, a3, a4, g_0045CF60, 0, 0x32);
        if (no_text != 0) {
            g_0056CCB8[0] = 1;
            return;
        }
        if (skill == 0xFF && level > 0) {
            own = func_002F6A60(officer) - 0x28;
            DRAW_OWN_SKILL(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, own, level);
            if (own == 0)
                func_001204B0(text, (const char *)PS2_PTR(((ps2ptr *)g_0043C120)[(int)(own + 0x101)]), func_002C5980(who, 0));
            else if (own == 4)
                func_001204B0(text, (const char *)PS2_PTR(((ps2ptr *)g_0043C120)[(int)(own + 0x101)]), func_002C5980(who, 1));
            else
                func_001204B0(text, (const char *)PS2_PTR(((ps2ptr *)g_0043C120)[(int)(own + 0x101)]));
            SL_COLOUR(6);
            SL_SIZE(16.0f);
            func_00146B40((const unsigned char *)text, x + 0x10, y + 0x17, 0x150, 0x10, layer, 0);
            SL_SIZE(16.0f);
            SL_COLOUR(5);
            mark = func_002F4900(officer, func_002F6A60(officer));
        } else if (skill < 0x28 && level > 0) {
            if (table == 0) {
                if (learnt != 0 && func_0036DC30(officer, skill) != 0)
                    DRAW_LEARNT_SKILL(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, skill,
                                  (u8)func_0036DBA0(officer, skill));
                else
                    DRAW_SKILL(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, skill,
                                  (u8)func_002F47A0(officer, skill));
            } else {
                DRAW_SKILL(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, skill, level);
            }
            SL_COLOUR(6);
            SL_SIZE(16.0f);
            func_00146B40((const unsigned char *)PS2_PTR(TEXT_ENTRY(skill + 0xD9)), x + 0x10, y + 0x17, 0x150,
                          0x10, layer, 0);
            SL_SIZE(16.0f);
            SL_COLOUR(5);
            mark = func_002F4900(officer, skill);
        }
        if (table != 0)
            mark = fresh;
        if (mark != 0) {
            p = (u64 *)func_00105860(func_00106C90(g_0068F0F8[0], 0x3F7E), 0);
            p[3] = func_00106C90(g_0068F0F8[0], 0x3F7E);
            p[4] = (u64)alpha << 0x18 | 0x3F80000000808080ULL;
            p[5] = 0x8C81088;
            p[7] = 0xB481488;
            yy = (y - 8) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
            p[6] = (long long)((x + 0x130) * 0x10 + 0x7000)
                | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | (u64)0xFFFE << 0x20;
            yy = (y + 0x20) * 0x280 / 0x1E0 * 0x1C0 / 0x200;
            p[8] = (long long)((x + 0x170) * 0x10 + 0x7000)
                | (long long)((yy * 0x10 - 0xE00) / g_70000154 + 0x8000) << 0x10 | (u64)0xFFFE << 0x20;
            func_00105900((u8 *)p, layer);
        }
    }
}

/* ---- the battle result screen's army page (0x003DC300) ---- */

void func_002CDB70(float v, int x, int y, int w, int z, int layer);
extern u32 g_00669F9C[], g_00669FA0[];   /* the battle clock and its limit */
extern ps2ptr g_005BA6A0[];              /* the officer names' table (0x2C bytes each) */
extern ps2ptr g_004562F8[];              /* "x %.1f" */
extern char g_0045C558[];                /* "%d" */
/* One line of a side: the officer (0x252: none) and his count. */
typedef struct {
    int who;
    u8 count;
    u8 pad_5[3];
} ArmyLine;
/* The part of the screen object at +0x111C. */
typedef struct {
    u8 pad_0[0x14];
    int total[4];                        /* +0x14 */
    u8 pad_24[4];
    int total2[2];                       /* +0x28 */
    int page;                            /* +0x30 */
    u8 pad_34[4];
    int slide;                           /* +0x38 */
    int slide_pic;                       /* +0x3C */
} ArmyPart;
#define AR_MAX0(x) ((x) > 0 ? (x) : 0)
#define AR_LABEL(pic, y) func_001ABE40((u8 *)PS2_PTR(*(ps2ptr *)(o + 0x24)), pic, 0x4D, y, 0, 0x60, 0x10, 0x80, 0, 0)

/* 0x003DC300, 0x6DC bytes, matching. Draws the army page of the screen object (func_0021A630): unless a
 * box slides in (+0x1154: then only the sliding box, func_001AE550 / func_00287A10), the frame and
 * its labels (bank +0x24 pictures 4-0xF), the lines, the side's banner (+0x1804), up to nine
 * officers with their count (two columns from y 0x86), the battle time (the clock 0x669F9C,
 * capped by 0x669FA0), the five totals (+0x1130..+0x1148, the last only without +0x1654), the
 * strength factor (x %.1f) and, past page 6, the side's crest. */
void func_003DC300(void)
{
    u8 k;
    short at[4];                         /* (func_001AE550 writes a whole rectangle) */
    char text[32];
    u8 *o;
    ArmyPart *w;
    u8 *ent;
    int cur, side, n, i, row;
    u32 clock, t, lim;
    u8 *line;

    o = func_0021A630();
    cur = *(int *)(o + 0x1C);
    w = (ArmyPart *)(o + 0x111C);
    ent = o + cur * 0xA0 + 0x4C8;
    side = func_00362320(cur);
    clock = g_00669F9C[0];
    t = g_00669FA0[0];
    t = t < AR_MAX0(clock) ? t : AR_MAX0(clock);
    if (w->slide != 0) {
        func_001AE550(1.0f, (u8 *)w, at, &k, 0);
        func_00287A10(w->slide_pic, 0, func_00362320(*(int *)(o + 0x1C)), at[0], at[1], 1);
        return;
    }
    func_001A3C20(0x3D, 0x3C, 0, 0x186, 0x11A, 0x80, 0);
    AR_LABEL(0xF, 0x44);
    AR_LABEL(4, 0x5A);
    AR_LABEL(5, 0x70);
    AR_LABEL(6, 0xEA);
    AR_LABEL(0xE, 0xFC);
    AR_LABEL(7, 0x112);
    AR_LABEL(8, 0x128);
    if (*(int *)(o + 0x1654) == 0)
        AR_LABEL(0xA, 0x13E);
    func_002CA490(0x3D, 0x56, 0, 0x186, 2, 0x80, 0);
    func_002CA490(0x3D, 0x6C, 0, 0x186, 2, 0x80, 0);
    func_002CA490(0x3D, 0xE6, 0, 0x186, 2, 0x80, 0);
    func_002CA490(0x3D, 0x10E, 0, 0x186, 2, 0x80, 0);
    func_002CA490(0x3D, 0x124, 0, 0x186, 2, 0x80, 0);
    func_002CA490(0x3D, 0x13A, 0, 0x186, 2, 0x80, 0);
    func_002856D0(((int *)(o + 0x1804))[side], 0x15B, 0x5C, 0xE, 0, 1);
    line = o + side * 0x48;
    for (i = 0, n = 0; i < 9; i++, line += 8) {
        ArmyLine *l = (ArmyLine *)(line + 0x1858);

        if (l->who == 0x252 || l->count == 0) continue; {
            u16 *b = (u16 *)PS2_PTR(g_005BA6A0[0] + l->who * 0x2C);

            func_0019B170(text, b[0], b[1]);
            SL_COLOUR(6);
            SL_SIZE(16.0f);
            row = n / 2 * 0x12;
            func_00146B40((const unsigned char *)text, n % 2 == 0 ? 0x59 : 0x10D, 0x86 + n / 2 * 0x12, 0x7A, 0x10, 0, 0);
            SL_SIZE(16.0f);
            SL_COLOUR(5);
            func_001204B0(text, g_0045C558, l->count);
            DRAW_NUMBER(14.0f, text, n % 2 == 0 ? 0xD9 : 0x18D, n / 2 * 0x12 + 0x87, 0, 0, 6);
            n++;
        }
    }
    func_002CDB70((float)t, 0xFB, 0xEC, 0xE, 0, 6);
    func_002856D0(*(int *)(o + 0x1AEC), 0x1B3, 0x46, 0xE, 0, 1);
    func_002856D0(w->total[0], 0x1B3, 0x5C, 0xE, 0, 1);
    func_002856D0(w->total[1], 0x1B3, 0xD6, 0xE, 0, 1);
    func_002856D0(w->total[2], 0x1B3, 0xEC, 0xE, 0, 1);
    func_002856D0(w->total[3], 0x1B3, 0xFE, 0xE, 0, 1);
    func_001204B0(text, (const char *)PS2_PTR(g_004562F8[0]),
                  ((int *)(o + 0x17BC))[func_00362320(*(int *)(o + 0x1C))] / 10.0f);
    func_002C5020(14.0f, text, 0x1B3, 0x114, 0, 0, 6);
    func_002856D0(w->total2[0], 0x1B3, 0x12A, 0xE, 0, 1);
    if (*(int *)(o + 0x1654) == 0)
        func_002856D0(w->total2[1], 0x1B3, 0x140, 0xE, 0, 1);
    if (w->page >= 7)
        func_00286CA0(*(int *)(o + 0x20), 0, ent[0x94]);
}
