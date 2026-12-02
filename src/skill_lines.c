/*
 * skill_lines.c - officer screen parts: skill lines (0x002CE1B0) and the army page (0x003DC300).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_SKILL_LINES_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* ---- a skill line of the officer screens (0x002CE1B0) ---- */

void func_002D5C90(float scale, int x, int y, int a, int b, int c, int layer, int skill, int level);
void func_002D5CB0(float scale, int x, int y, int a, int b, int c, int layer, int skill, int level);
#define TEXT_STYLE(o) (*(u32 *)PS2_PTR(0x0056CCA0 + (o)))
int func_001204B0(char *out, const char *format, ...);   /* sprintf */
#define STRING_AT(a) ((const unsigned char *)PS2_PTR(*(u32 *)PS2_PTR(a)))

/* The skill text's style: weight `w` on the four sides, 16 x 16 letters. */
static void skill_text_style(u32 w)
{
    TEXT_STYLE(4) = w;
    TEXT_STYLE(8) = w;
    TEXT_STYLE(0xC) = w;
    TEXT_STYLE(0x10) = w;
    TEXT_STYLE(0x20) = 0x41800000;
    TEXT_STYLE(0x24) = 0x41800000;
}

/* 0x002CE1B0, 0x6FC bytes. Draws skill `skill` of officer `officer` at (x, y) on layer `layer`
 * with alpha `alpha` (0xFF: the officer's special skill, its own page 0x28+): its level (from the
 * officer, the learnt skills `learnt`, or the table `table`: level in bits 0-6, new in bit 7), the
 * window (func_002C7310, a red frame for kind 3 skills), unless `no_text` its icon and level
 * (func_002D5FE0 / func_002D5C90 / func_002D5CB0) and its name or description (func_00146B40),
 * and a "new" mark when the skill was just learnt (a sprite at x + 0x130). `no_text` only marks
 * the window flag 0x56CCB8. */
void func_002CE1B0(int x, int y, int a3, int a4, u8 alpha, int layer, unsigned int officer, u8 skill,
                   int no_text, int learnt, int table)
{
    u32 who = *(u32 *)PS2_PTR(0x00799A68);
    int level, fresh = 0, mark = 0;
    u32 k = skill;
    char text[128];

    if (table == 0) {
        if (skill == 0xFF)
            level = (u8)func_0036DC00((int)officer);
        else if (learnt == 0)
            level = (u8)func_002F47A0(officer, skill);
        else
            level = (u8)func_0036DBA0((int)officer, skill);
    } else {
        u8 b = *(u8 *)PS2_PTR(table + (skill == 0xFF ? (func_002F6A60(officer) & 0xFF) : skill));

        level = b & 0x7F;
        fresh = b & 0x80;
    }
    if (level == 0 || !(k < 0x28 || 0xFE < k))
        return;
    func_002C7310(x, y, 0, a3, a4, alpha, layer);
    if (k < 0x28 && *(u8 *)PS2_PTR(0x004281BD + k * 8) == 3)
        func_002D2790(x, y, 0, a3, a4, (int *)PS2_PTR(0x0045CF60), 0, 0x32);
    if (no_text != 0) {
        *(u32 *)PS2_PTR(0x0056CCB8) = 1;
        return;
    }
    if (k == 0xFF) {
        u32 own = (u32)(func_002F6A60(officer) - 0x28) & 0xFF;

        func_002D5FE0(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, own);
        if (own == 0)
            func_001204B0(text, (const char *)STRING_AT(0x0043C524),
                          (const char *)func_002C5980((int)who, 0));
        else if (own == 4)
            func_001204B0(text, (const char *)STRING_AT(0x0043C534),
                          (const char *)func_002C5980((int)who, 1));
        else
            func_001204B0(text, (const char *)STRING_AT(0x0043C120 + (own + 0x101) * 4));
        skill_text_style(6);
        func_00146B40((const unsigned char *)text, x + 0x10, y + 0x17, 0x150, 0x10, layer, 0);
        skill_text_style(5);
        mark = func_002F4900(officer, func_002F6A60(officer));
    } else {
        if (table == 0) {
            if (learnt == 0 || func_0036DC30((int)officer, k) == 0)
                func_002D5C90(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, k,
                              (u8)func_002F47A0(officer, k));
            else
                func_002D5CB0(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, k,
                              (u8)func_0036DBA0((int)officer, k));
        } else {
            func_002D5C90(1.25f, x + 0x10, y + 3, 0, 0x80, 0x80, layer, k, level);
        }
        skill_text_style(6);
        func_00146B40(STRING_AT(0x0043C120 + (k + 0xD9) * 4), x + 0x10, y + 0x17, 0x150, 0x10, layer, 0);
        skill_text_style(5);
        mark = func_002F4900(officer, k);
    }
    if (table != 0)
        mark = fresh;
    if (mark != 0) {
        unsigned long long tex = func_00106C90(*(unsigned long long *)PS2_PTR(0x0068F0F8), 0x3F7E);
        u8 *p = func_00105860(tex, 0);
        int y0 = (((y - 8) * 0x280) / 0x1E0) * 0x1C0, y1 = (((y + 0x20) * 0x280) / 0x1E0) * 0x1C0;
        int s = *(int *)PS2_PTR(0x70000154);

        if (y0 < 0)
            y0 += 0x1FF;
        if (y1 < 0)
            y1 += 0x1FF;
        *(unsigned long long *)(p + 0x18) = func_00106C90(*(unsigned long long *)PS2_PTR(0x0068F0F8), 0x3F7E);
        *(unsigned long long *)(p + 0x20) = (unsigned long long)alpha << 0x18 | 0x3F80000000808080ULL;
        *(unsigned long long *)(p + 0x28) = 0x8C81088;
        *(unsigned long long *)(p + 0x38) = 0xB481488;
        *(unsigned long long *)(p + 0x30) = (unsigned long long)(long long)((x + 0x130) * 0x10 + 0x7000)
            | (unsigned long long)(long long)(((y0 >> 9) * 0x10 - 0xE00) / s + 0x8000) << 0x10 | 0xFFFE00000000ULL;
        *(unsigned long long *)(p + 0x40) = (unsigned long long)(long long)((x + 0x170) * 0x10 + 0x7000)
            | (unsigned long long)(long long)(((y1 >> 9) * 0x10 - 0xE00) / s + 0x8000) << 0x10 | 0xFFFE00000000ULL;
        func_00105900(p, layer);
    }
}

/* ---- the battle result screen's army page (0x003DC300) ---- */

void func_002CDB70(float v, int x, int y, int w, int z, int layer);
#define TEXT_STYLE2(o) (*(u32 *)PS2_PTR(0x0056CCA0 + (o)))

static void army_text_style(u32 w)
{
    TEXT_STYLE2(4) = w;
    TEXT_STYLE2(8) = w;
    TEXT_STYLE2(0xC) = w;
    TEXT_STYLE2(0x10) = w;
    TEXT_STYLE2(0x20) = 0x41800000;
    TEXT_STYLE2(0x24) = 0x41800000;
}

/* 0x003DC300, 0x6DC bytes. Draws the army page of the screen object (func_0021A630): unless a
 * box slides in (+0x1154: then only the sliding box, func_001AE550 / func_00287A10), the frame and
 * its labels (bank +0x24 pictures 4-0xF), the lines, the side's banner (+0x1804), up to nine
 * officers with their count (two columns from y 0x86), the battle time (the clock 0x669F9C,
 * capped by 0x669FA0), the five totals (+0x1130..+0x1148, the last only without +0x1654), the
 * strength factor (x %.1f) and, past page 6, the side's crest. */
void func_003DC300(void)
{
    u8 *o = func_0021A630();
    int cur = *(int *)(o + 0x1C), side, i, n;
    u32 t, clock = *(u32 *)PS2_PTR(0x00669F9C), limit = *(u32 *)PS2_PTR(0x00669FA0);
    u8 *line;
    char text[32];

    side = (int)func_00362320(cur);
    t = clock == 0 ? 0 : clock;
    if (limit < t)
        t = limit;
    if (*(int *)(o + 0x1154) != 0) {
        short at[4];                    /* (func_001AE550 writes a whole rectangle) */
        u8 k;

        func_001AE550(1.0f, o + 0x111C, at, &k, 0);
        func_00287A10(*(int *)(o + 0x1158), 0, (int)func_00362320(*(int *)(o + 0x1C)), at[0], at[1], 1);
        return;
    }
    func_001A3C20(0x3D, 0x3C, 0, 0x186, 0x11A, 0x80, 0);
    {
        static const struct { u8 pic; short y; } labels[7] = {
            { 0xF, 0x44 }, { 4, 0x5A }, { 5, 0x70 }, { 6, 0xEA }, { 0xE, 0xFC }, { 7, 0x112 }, { 8, 0x128 },
        };
        u8 *bank = (u8 *)PS2_PTR(*(u32 *)(o + 0x24));

        for (i = 0; i < 7; i++)
            func_001ABE40(bank, labels[i].pic, 0x4D, labels[i].y, 0, 0x60, 0x10, 0x80, 0, 0);
        if (*(int *)(o + 0x1654) == 0)
            func_001ABE40(bank, 10, 0x4D, 0x13E, 0, 0x60, 0x10, 0x80, 0, 0);
    }
    {
        static const short ys[6] = { 0x56, 0x6C, 0xE6, 0x10E, 0x124, 0x13A };

        for (i = 0; i < 6; i++)
            func_002CA490(0x3D, ys[i], 0, 0x186, 2, 0x80, 0);
    }
    func_002856D0(*(int *)(o + side * 4 + 0x1804), 0x15B, 0x5C, 0xE, 0, 1);
    line = o + side * 0x48;
    for (i = 0, n = 0; i < 9; i++, line += 8) {
        int col, row;

        if (*(int *)(line + 0x1858) == 0x252 || line[0x185C] == 0)
            continue;
        {
            u16 *b = (u16 *)PS2_PTR(*(u32 *)PS2_PTR(0x005BA6A0) + *(int *)(line + 0x1858) * 0x2C);

            func_0019B170(text, b[0], b[1]);
        }
        army_text_style(6);
        col = n % 2;
        row = (n / 2) * 0x12;
        func_00146B40((const unsigned char *)text, col == 0 ? 0x59 : 0x10D, row + 0x86, 0x7A, 0x10, 0, 0);
        army_text_style(5);
        func_001204B0(text, (const char *)PS2_PTR(0x0045C558), line[0x185C]);
        func_002C4F40(14.0f, text, col == 0 ? 0xD9 : 0x18D, row + 0x87, 0, 0, 6);
        n++;
    }
    func_002CDB70((float)t, 0xFB, 0xEC, 0xE, 0, 6);
    func_002856D0(*(int *)(o + 0x1AEC), 0x1B3, 0x46, 0xE, 0, 1);
    func_002856D0(*(int *)(o + 0x1130), 0x1B3, 0x5C, 0xE, 0, 1);
    func_002856D0(*(int *)(o + 0x1134), 0x1B3, 0xD6, 0xE, 0, 1);
    func_002856D0(*(int *)(o + 0x1138), 0x1B3, 0xEC, 0xE, 0, 1);
    func_002856D0(*(int *)(o + 0x113C), 0x1B3, 0xFE, 0xE, 0, 1);
    side = (int)func_00362320(*(int *)(o + 0x1C));
    func_001204B0(text, (const char *)PS2_PTR(*(u32 *)PS2_PTR(0x004562F8)),
                  (double)((float)*(int *)(o + side * 4 + 0x17BC) / 10.0f));
    func_002C5020(14.0f, text, 0x1B3, 0x114, 0, 0, 6);
    func_002856D0(*(int *)(o + 0x1144), 0x1B3, 0x12A, 0xE, 0, 1);
    if (*(int *)(o + 0x1654) == 0)
        func_002856D0(*(int *)(o + 0x1148), 0x1B3, 0x140, 0xE, 0, 1);
    if (6 < *(int *)(o + 0x114C))
        func_00286CA0(*(int *)(o + 0x20), 0, o[cur * 0xA0 + 0x55C]);
}
