/*
 * scene_edit.c - scene 0x14, the officer editor (original source file StateEdit.c, probable: its
 * string is passed to the file loader at 0x003767A0). The whole file is decompiled
 * (0x003766C0-0x0037DA64): the accessors and helpers, the page handlers (0x003789B0-0x0037BB5C,
 * table 0x004169A0), the scene and the page set-ups.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly: Ghidra loses many registers here, because the small accessors 0x003766C0... are
 * known to the compiler not to touch them). Unknown functions and globals keep neutral names
 * (func_/g_ + address); comments with a question mark are hypotheses.
 *
 * The editor keeps its state in a 0xBA0-byte block (g_0045D7C8): the officer being edited at
 * +0x404 (a 0x38-byte record: +0x18 body, +0x1C colour, +0x20 weapon, +0x24, +0x2A-0x2E choices),
 * a copy at +0x43C to undo a page, and per page a cursor and its scroll. A model of the officer is
 * shown on the right (unit 0x00574DE0) and follows the record.
 */

#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_00165C60   /* the original callers here see it this way */
void func_00165C60(unsigned char *, int, int, int, int, int, unsigned char, int);
#endif
#define SW2E_FILE_SCENE_EDIT_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scene manager (0x0045D880, see main.c): one object, reached through lui / %lo. */
extern struct {
    float update_arg;
    u32 result;
    int quit, skip_update_test, force_draw;
    int previous;            /* 0x0045D894 */
    int current;             /* 0x0045D898 */
    int return_to;           /* 0x0045D89C state to return to */
    int requested;           /* 0x0045D8A0 requested state (0x18 = none) */
} g_0045D880;
#define g_0045D894 (g_0045D880.previous)
#define g_0045D898 (g_0045D880.current)
#define g_0045D89C (g_0045D880.return_to)
#define g_0045D8A0 (g_0045D880.requested)

/* The editor's state (small data: two blocks of 0xBA0 and 0x780 bytes). */
#ifdef SW2E_PC
extern ps2ptr g_0045D7C8_a;
#define g_0045D7C8 ((u8 *)PS2_PTR(g_0045D7C8_a))
#define g_0045D7C8_SET(v) (g_0045D7C8_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7C8;
#define g_0045D7C8_a (*(ps2ptr *)&g_0045D7C8)
#define g_0045D7C8_SET(v) (g_0045D7C8 = (v))
#endif
#ifdef SW2E_PC
extern ps2ptr g_0045D7CC_a;
#define g_0045D7CC ((u8 *)PS2_PTR(g_0045D7CC_a))
#define g_0045D7CC_SET(v) (g_0045D7CC_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7CC;
#define g_0045D7CC_a (*(ps2ptr *)&g_0045D7CC)
#define g_0045D7CC_SET(v) (g_0045D7CC = (v))
#endif
#define ES(off, type) (*(type *)(g_0045D7C8 + (off)))
#define ES_RECORD     (g_0045D7C8 + 0x404)          /* the officer being edited */
#define ES_BACKUP     (g_0045D7C8 + 0x43C)          /* its copy when the page opened */
#define ES_REQUESTED  ES(0xB0, int)                 /* page asked for */
#define ES_PAGE       ES(0xB4, int)                 /* page shown (0-11) */
#define ES_PREVIOUS   ES(0xB8, int)
#define ES_PHASE      ES(0x9A4, int)                /* 0 open, 1 in, 2 out, 3 running */
#define ES_TIMER      ES(0x9A8, int)
#define ES_DIRTY      ES(0xB97, u8)                 /* 1: the page changed the record */
#define ES_SHOWN      ES(0xB98, int)                /* a model is shown */
#define ES_HEIGHT     ES(0xB9C, float)              /* the model's view height */

/* Shared menu flags (0x00799A24, see scene_shop.c). */
extern struct {
    u8 g_00799A24;
    u8 pad_0;
    u8 g_00799A26;
    u8 pad_1;
    int g_00799A28;
    int g_00799A2C;
    u8 pad_2[0xC];
    u8 g_00799A3C;
    u8 pad_3;
    u8 g_00799A3E;
    u8 pad_4;
    int g_00799A40;
    int g_00799A44;
} s_00799A24;
#define g_00799A24 (s_00799A24.g_00799A24)
#define g_00799A26 (s_00799A24.g_00799A26)
#define g_00799A28 (s_00799A24.g_00799A28)
#define g_00799A2C (s_00799A24.g_00799A2C)
#define g_00799A3C (s_00799A24.g_00799A3C)
#define g_00799A3E (s_00799A24.g_00799A3E)
#define g_00799A40 (s_00799A24.g_00799A40)
#define g_00799A44 (s_00799A24.g_00799A44)

/* After a page set-up: the list starts (inlined in the original). */
#define LIST_START() do {                       \
        g_00799A40 = 1;                         \
        g_00799A44 = 0;                         \
        g_00799A3C = g_00799A3E;                \
    } while (0)
#define LIST_START_ALT() do {                   \
        g_00799A44 = 1;                         \
        g_00799A40 = 0;                         \
        g_00799A3C = g_00799A3E;                \
    } while (0)

/* The same flags seen from 0x00799A38 (the page set-ups reach them through one base). */
typedef struct {
    u8 pad_0[4];
    u8 shown;                                   /* 0x00799A3C */
    u8 pad_1;
    u8 first;                                   /* 0x00799A3E */
    u8 pad_2;
    int on;                                     /* 0x00799A40 */
    int alt;                                    /* 0x00799A44 */
} ListFlags;
#ifdef SW2E_PC
#define LIST ((ListFlags *)((u8 *)&s_00799A24 + 0x14))
#else
extern ListFlags g_00799A38[];
#define LIST g_00799A38
#endif
#define LIST_START_B() do {                     \
        ListFlags *l_ = (void *)LIST;           \
        l_->on = 1;                             \
        l_->alt = 0;                            \
        l_->shown = l_->first;                  \
    } while (0)
#define LIST_START_ALT_B() do {                 \
        ListFlags *l_ = (void *)LIST;           \
        l_->alt = 1;                            \
        l_->on = 0;                             \
        l_->shown = l_->first;                  \
    } while (0)
#define LIST_START_ALT_B2() do {                \
        ListFlags *l_ = (void *)LIST;           \
        l_->on = 0;                             \
        l_->alt = 1;                            \
        l_->shown = l_->first;                  \
    } while (0)

/* The model view (0x007B9E40): position and size words, colour bytes. */
extern struct {
    u16 g_007B9E40, g_007B9E42, g_007B9E44, g_007B9E46;
    u16 g_007B9E48, g_007B9E4A, g_007B9E4C, g_007B9E4E;
    u8 g_007B9E50, g_007B9E51, g_007B9E52, g_007B9E53;
} s_007B9E40;

/* Units (see scene_battle_initialize.c): the player unit and the model's battle unit. */
extern u8 g_005B4BC0[2][0x240];
extern u8 g_00574DE0[2][0x630];
#ifdef SW2E_PC
extern ps2ptr g_0045D2C0_a;
#define g_0045D2C0 ((u8 *)PS2_PTR(g_0045D2C0_a))
#define g_0045D2C0_SET(v) (g_0045D2C0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2C0;
#define g_0045D2C0_a (*(ps2ptr *)&g_0045D2C0)
#define g_0045D2C0_SET(v) (g_0045D2C0 = (v))
#endif

/* The game state's officer records (0x00669D60 + 0x254, 15 of 0x38 bytes). */
extern u8 g_00669D60[];

/* Tables (0x00416720-0x004169A0). */
typedef struct { int v[22]; } Ints22;   /* a copied table of 22 ints */
extern int g_00416720[22], g_00416780[22];  /* weapons, and their model height offsets */
extern int g_004167E0[13];                  /* bodies of page 1 */
extern int g_00416820[16], g_00416860[18], g_004168B0[15];   /* page 2 lists by body group */
extern int g_004168F0[4], g_00416900[4];    /* page 4 lists by body group */
extern u32 g_00416910[12], g_00416940[12], g_00416970[11];   /* page 5 lists by weapon */
extern void (*g_004169A0[12])(void);        /* the page handlers */

int func_00377330(int i);
int func_00377380(int i);
u8 *func_003766C0(void);
static int func_003773F0(int weapon);
static int func_003774A0(int model, int a);
void func_003774E0(int value);
void func_00182C30(void);
int func_00120A40(const u8 *text);
void func_0011EB80(void *dst, const void *src, int size);
void func_003767A0(int value);
void func_003776D0(void);
int func_0017DDA0(void);
void func_0017DF10(void);
void func_003767E0(void);
void func_001784E0(float dt);
void func_00179320(void);
void func_00278A20(void);

/* The motion slot of entry `i` of the model lists (26 of 4 bytes, then three more). */
static inline int motion_slot(int i)
{
#ifdef SW2E_PC
    int r = 0x70;
#else
    int r;
#endif

    if (i < 0x1A)
        r = i * 4;
    else if (i == 0x1A)
        r = 0x68;
    else if (i == 0x1B)
        r = 0x6C;
    else if (i == 0x1C || i == 0x1D)
        r = 0x70;
    return r;
}

/* The model kind of a weapon: weapons 0-0x19 their own, the ranges 0x3E-0x48, 0x49-0x53,
 * 0x54-0x5C and 0x5D-0x67 share the models 0x26, 0x2A, 0x20 and 0x21 (inlined, four times). */
static inline int weapon_kind(int weapon)
{
    int kind;

    if (weapon < 0x1A)
        kind = weapon;
    else if (weapon >= 0x3E && weapon < 0x49)
        kind = 0x26;
    else if (weapon >= 0x49 && weapon < 0x54)
        kind = 0x2A;
    else if (weapon >= 0x54 && weapon < 0x5D)
        kind = 0x20;
    else if (weapon >= 0x5D && weapon < 0x68)
        kind = 0x21;
    else
        kind = weapon;
    return kind;
}

void func_0037BE30(int body, int colour, int kind, int model);

/* Shows the model of officer record `rec` (inlined in the original). */
static inline void show_record(const u8 *rec)
{
    int weapon = *(int *)(rec + 0x20);
    int kind;
    int model;

    if (weapon < 0x1A)
        kind = weapon;
    else if (weapon >= 0x3E && weapon < 0x49)
        kind = 0x26;
    else if (weapon >= 0x49 && weapon < 0x54)
        kind = 0x2A;
    else if (weapon >= 0x54 && weapon < 0x5D)
        kind = 0x20;
    else if (weapon >= 0x5D && weapon < 0x68)
        kind = 0x21;
    else
        kind = weapon;
    model = func_003774A0(func_003773F0(weapon), 0);
    func_0037BE30(*(int *)(rec + 0x18), rec[0x1C], kind, model);
}

/* ---- The accessors, helpers and page handlers (0x003766C0-0x0037BB60) ---- */

/* 0x00500700: the controllers' state, 0x88 bytes per controller (see scene_config.c). */
typedef struct {
    u8 unknown_00[0x4C];
    unsigned short pressed;  /* +0x4C buttons pressed this frame */
    unsigned short held;     /* +0x4E pressed or repeating */
    u8 unknown_50[0x14];
    u8 ready;                /* +0x64 bit 0 */
    u8 connected;            /* +0x65 bit 0 */
    u8 unknown_66[0x22];
} PadState;
extern PadState g_00500700[2];
#define pad1_ready() ((g_00500700[0].ready & 1) ? (g_00500700[0].connected & 1) == 1 : 0)
#define pad1_pressed() ((unsigned short)(pad1_ready() ? g_00500700[0].pressed : 0))
#define pad1_held() ((unsigned short)(pad1_ready() ? g_00500700[0].held : 0))
#define pad_ready(ps) (((ps)->ready & 1) ? ((ps)->connected & 1) == 1 : 0)
/* The same through a port variable (the original indexes the pads by a port kept in a register;
 * those functions are built with opt_propagation off). */
#define PAD_HELD(ps, port) ((unsigned short)(pad_ready(ps) ? g_00500700[port].held : 0))
#define PAD_PRESSED(ps, port) ((unsigned short)(pad_ready(ps) ? g_00500700[port].pressed : 0))

#define BTN_L      0x0004
#define BTN_R      0x0008
#define BTN_CANCEL 0x0010
#define BTN_EXTRA  0x0020
#define BTN_OK     0x0040
#define BTN_EXTRA2 0x0080
#define BTN_START  0x0800
#define BTN_UP     0x1000
#define BTN_RIGHT  0x2000
#define BTN_DOWN   0x4000
#define BTN_LEFT   0x8000

#define SE(kind) func_0023AD10((kind), 0, 0x2CDC, 0x2CDC, 0x1000)   /* 0 move, 1 OK, 2 back, 4 refused */

/* The message boxes' object (0x0068F3E0, see scene_shop.c): box n's state at +0x40D3 +
 * n * 0x128, its answer at +0x40D4 + n * 0x128 (4 yes, 5 no). */
extern u8 g_0068F3E0[];
#define BOX_STATE(n) (g_0068F3E0[0x40D3 + (n) * 0x128])
#define BOX_ANSWER(n) (g_0068F3E0[0x40D4 + (n) * 0x128])

/* The text table at 0x0043C120 (messages by number, see scene_config.c). */
extern const char *g_0043C120[];
#define MESSAGE(id) (g_0043C120[id])
extern const char *g_0043CC54[];          /* "Saving data. Proceed?", "Deleting officer...", ... */
#define TEXT_SAVE     (g_0043CC54[0])     /* 0x0043CC54 */
#define TEXT_LOST     (g_0043CC54[1])     /* 0x0043CC58 "Changes will be lost if data is not saved..." */
#define TEXT_DELETE   (g_0043CC54[2])     /* 0x0043CC5C "Deleting officer. Proceed?" */
#define TEXT_IN_USE   (g_0043CC54[3])     /* 0x0043CC60 "This officer is currently in use..." */
#define TEXT_OFFICER  (g_0043CC54[8])     /* 0x0043CC74 "Officer" */
#define TEXT_NEW      (g_0043CC54[9])     /* 0x0043CC78 "New" */
extern const char g_004594C8[];           /* an empty name */
#ifdef SW2E_PC
extern ps2ptr g_0045C478_a;            /* the name grid: 17 characters a row, '@' = none */
#define g_0045C478 ((const char *)PS2_PTR(g_0045C478_a))
#define g_0045C478_SET(v) (g_0045C478_a = PS2_ADDR(v))
#else
extern const char *g_0045C478[];
#define g_0045C478 (g_0045C478[0])
#define g_0045C478_a (*(ps2ptr *)&g_0045C478)
#define g_0045C478_SET(v) (g_0045C478 = (v))
#endif
extern int g_00416460[64];                /* voices: 8 per voice kind */
extern int g_00416560[13], g_004165A0[16], g_004165E0[18], g_00416630[15];
extern int g_00416670[8], g_00416690[12], g_004166C0[12], g_004166F0[11];

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))   /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 0xFFFF)

/* Two window layouts of a page's list (inlined): the list in front, or the grid. */
#define SHOW_GRID(es) do {                                              \
        (es)[0x978] = (es)[0x97A];                                      \
        *(int *)((es) + 0x97C) = 0;                                     \
        *(int *)((es) + 0x980) = 1;                                     \
        (es)[0x990] = (es)[0x992];                                      \
        *(int *)((es) + 0x994) = 1;                                     \
        *(int *)((es) + 0x998) = 0;                                     \
    } while (0)
#define SHOW_LIST(es) do {                                              \
        (es)[0x978] = (es)[0x97A];                                      \
        *(int *)((es) + 0x97C) = 1;                                     \
        *(int *)((es) + 0x980) = 0;                                     \
        (es)[0x990] = (es)[0x992];                                      \
        *(int *)((es) + 0x994) = 0;                                     \
        *(int *)((es) + 0x998) = 1;                                     \
    } while (0)

/* Asks `text` in message box `box`, with the list's windows in front (inlined). */
#define ASK(box, text) do {                                             \
        func_001204B0(buffer, (text));                                  \
        func_001AE9F0((box), buffer, 1);                                \
        func_001AFC50(box);                                             \
    } while (0)
#define BOX_CLOSED() do {                                               \
        g_00799A24 = g_00799A26;                                        \
        g_00799A28 = 1;                                                 \
        g_00799A2C = 0;                                                 \
    } while (0)
#define BOX_OPENED() do {                                               \
        g_00799A24 = g_00799A26;                                        \
        g_00799A28 = 0;                                                 \
        g_00799A2C = 1;                                                 \
    } while (0)

#ifdef SW2E_PC
extern ps2ptr g_0045D7C4_a;                    /* (small data) the editor's file */
#define g_0045D7C4 ((u8 *)PS2_PTR(g_0045D7C4_a))
#define g_0045D7C4_SET(v) (g_0045D7C4_a = PS2_ADDR(v))
#else
extern u8 *g_0045D7C4;
#define g_0045D7C4_a (*(ps2ptr *)&g_0045D7C4)
#define g_0045D7C4_SET(v) (g_0045D7C4 = (v))
#endif
void func_00120928(char *to, const char *from);
void func_003A53D0(u8 *a, int b);
void func_003A53A0(u8 *a, int b, int c, int d);
int func_0011EAE8(const void *a, const void *b, int size);
void func_0011ED38(void *to, int value, int size);
void func_001204B0(char *to, const char *from, ...);
void func_002DBAA0(void);
void func_002D8060(int a);

/* 0x003766C0, 0x8 bytes, matching. */
u8 *func_003766C0(void)
{
    return g_0045D7C8;
}

/* 0x003766D0, 0x8 bytes, matching. */
u8 *func_003766D0(void)
{
    return g_0045D7CC;
}

/* 0x003766E0, 0x8 bytes, matching. Page 0's state (at the block's start). */
u8 *func_003766E0(void)
{
    return g_0045D7C8;
}

/* 0x003766F0-0x00376790: the other pages' states. */
u8 *func_003766F0(void) { return g_0045D7C8 + 0x30; }   /* 0x003766F0, 0xC bytes, matching. page 1 */
static u8 *func_00376700(void) { return g_0045D7C8 + 0x40; }   /* 0x00376700, 0xC bytes, matching. page 2 */
static u8 *func_00376710(void) { return g_0045D7C8 + 0x4C; }   /* 0x00376710, 0xC bytes, matching. page 4 */
static u8 *func_00376720(void) { return g_0045D7C8 + 0x5C; }   /* 0x00376720, 0xC bytes, matching. page 5 */
static u8 *func_00376730(void) { return g_0045D7C8 + 0x64; }   /* 0x00376730, 0xC bytes, matching. page 3 */
static u8 *func_00376740(void) { return g_0045D7C8 + 0x6C; }   /* 0x00376740, 0xC bytes, matching. page 7 */
static u8 *func_00376750(void) { return g_0045D7C8 + 0x74; }   /* 0x00376750, 0xC bytes, matching. page 6 */
static u8 *func_00376760(void) { return g_0045D7C8 + 0x7C; }   /* 0x00376760, 0xC bytes, matching. page 8 */
static u8 *func_00376770(void) { return g_0045D7C8 + 0x84; }   /* 0x00376770, 0xC bytes, matching. page 9 */
static u8 *func_00376780(void) { return g_0045D7C8 + 0x9C; }   /* 0x00376780, 0xC bytes, matching. page 10 */
static u8 *func_00376790(void) { return g_0045D7C8 + 0xA4; }   /* 0x00376790, 0xC bytes, matching. page 11 */

/* 0x003767A0, 0x40 bytes, matching. Loads the editor's file (LINKDATA entry 0x8A). */
void func_003767A0(int value)
{
    g_0045D7C4_SET(func_001026D0(1, 0x8A, 0, value, 0, 0, "StateEdit.c", 0xEA));
}

/* 0x003767E0, 0x2C bytes, matching. */
void func_003767E0(void)
{
    if (g_0045D7C4 != 0) {
        func_00102EC0(g_0045D7C4);
        g_0045D7C4_SET(0);
    }
}

/* 0x00376810, 0x8 bytes, matching. */
u8 *func_00376810(void)
{
    return g_0045D7C4;
}

static u8 *func_00376820(void) { return g_0045D7C8 + 0x404; }  /* 0x00376820, 0xC bytes, matching. the record */
static u8 *func_00376830(void) { return g_0045D7C8 + 0x43C; }  /* 0x00376830, 0xC bytes, matching. its backup */
static u8 *func_00376840(void) { return g_0045D7C8 + 0x474; }  /* 0x00376840, 0xC bytes, matching. when opened */
static u8 *func_00376850(void) { return g_0045D7C8 + 0x8E4; }  /* 0x00376850, 0xC bytes, matching. its extra data */
static u8 *func_00376860(void) { return g_0045D7C8 + 0x92C; }  /* 0x00376860, 0xC bytes, matching. */

/* 0x00376870, 0x3C bytes, matching. The length of a name (at most `most`), -1 without an end. */
static int func_00376870(const char *name, int most)
{
    int i;

    for (i = 0; i <= most; i++)
        if (*(const u8 *)(name + i) == 0)
            return i;
    return -1;
}

/* 0x003768B0, 0x268 bytes, matching. Inserts `c` in an 8-character name at the cursor. */
#pragma push
#pragma opt_unroll_loops on
int func_003768B0(u8 *name, u8 *cursor, int c)
{
    u8 copy[16];
    int at = *cursor;
    int len = func_00376870((const char *)name, 8);
    int i;

    if (len == -1)
        name[7] = 0;
    if (len >= 8)
        return -1;
    if (name[at] == 0) {
        u8 *q = name + at;

        q[0] = c;
        q[1] = 0;
        at++;
    } else {
        func_00120928((char *)copy, (char *)name);
        for (i = len; i >= at; i--)
            copy[i + 1] = copy[i];
        copy[8] = 0;
        func_00120928((char *)name, (char *)copy);
        name[at] = c;
        at++;
    }
    if (at > 7)
        at = 7;
    *cursor = at;
    return at;
}
#pragma pop

/* 0x00376B20, 0x200 bytes, matching. Deletes the character at the cursor (or before it at the end). */
#pragma push
#pragma opt_unroll_loops on
int func_00376B20(char *name_, u8 *cursor)
{
    u8 *name = (u8 *)name_;
    int at = *cursor;
    int len = func_00376870((const char *)name, 8);
    int i;

    if (len == -1)
        name[7] = 0;
    if (len == 0)
        return -1;
    if (name[at] == 0) {
        name[at - 1] = 0;
        at--;
    } else {
        for (i = at + 1; i <= len; i++)
            name[i - 1] = name[i];
    }
    if (at < 0)
        at = 0;
    *cursor = at;
    return at;
}
#pragma pop

/* 0x00376D20, 0x80 bytes, matching. The cursor right in a name (up to its end, at most 7). */
void func_00376D20(const char *name, u8 *cursor)
{
    int end = func_00147070((const unsigned char *)(name)) > 7 ? 7 : func_00147070((const unsigned char *)(name));

    if (*cursor < end) {
        (*cursor)++;
        SE(0);
    }
}

/* 0x00376DA0, 0x40 bytes, matching. The cursor left in a name. */
void func_00376DA0(u8 *cursor)
{
    if (*cursor > 0) {
        (*cursor)--;
        SE(0);
    }
}

/* 0x00376DE0, 0x1C bytes, matching. */
void func_00376DE0(u8 *extra, int value)
{
    func_003A53D0(extra, value);
}

/* 0x00376E00, 0xBC bytes, matching. Sets the four motions of a weapon (with the variant of the four
 * weapons with variants). */
void func_00376E00(u8 *extra, int weapon, int variant)
{
    int motion;
    int i;
    int w;

    if (weapon == 0x3E || weapon == 0x49 || weapon == 0x54 || weapon == 0x5D)
        weapon += variant;
    w = weapon;
    for (i = 0; i < 4; i++) {
        motion = func_0039E880(w, i);

        if (motion < 0x35)
            func_003A53A0(extra, motion, func_0039E8A0(w, i), 1);
    }
}

void func_00377190(int weapon);
void func_00377210(u8 value);
void func_00377230(int voice);

/* 0x00376EC0, 0x20 bytes, matching. */
void func_00376EC0(u8 value)
{
    func_00376820()[0x13] = value;
}

/* The weapon and voice a body group cannot keep (inlined three times). */
#define FIX_CHOICES(rec, female) do {                                   \
        if (*(int *)((rec) + 0x20) == 0x5D)                             \
            func_00377190(0x54);                                        \
        if ((u32)(*(int *)((rec) + 0x24) - 0x2F) < 4)                   \
            func_00377230(0x2B);                                        \
        if ((u32)((rec)[0x2B] - 9) < 2)                                 \
            func_00377210(0);                                           \
    } while (0)

/* 0x00376EE0, 0x28C bytes, matching. Sets the body, and the gender of its group (0x1C-0x21 / 0x30,
 * 0x33-0x35: male; 0x36-0x38: female), dropping the weapon, voice and accessory the other group
 * uses. */
void func_00376EE0(int body)
{
    u8 *rec = func_00376820();
    int w;

    *(int *)(rec + 0x18) = body;
    switch (body) {
    case 0x36:
    case 0x37:
    case 0x38:
        func_00376EC0(1);
        w = *(int *)(rec + 0x20);
        if (w == 0 || w == 0x11 || w == 0x13)
            func_00377190(0x3E);
        if (*(int *)(rec + 0x20) == 0x54)
            func_00377190(0x5D);
        if ((u32)(*(int *)(rec + 0x24) - 0x2B) < 4)
            func_00377230(0x2F);
        break;
    case 0x33:
    case 0x34:
    case 0x35:
        func_00376EC0(0);
        w = *(int *)(rec + 0x20);
        if (w == 6 || w == 0x0A || w == 0x0F || w == 0x15 || w == 0x17)
            func_00377190(0x3E);
        FIX_CHOICES(rec, 0);
        break;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        func_00376EC0(0);
        w = *(int *)(rec + 0x20);
        if (w == 0x0C || w == 6 || w == 0x0A || w == 0x0F || w == 0x15 || w == 0x17)
            func_00377190(0x3E);
        FIX_CHOICES(rec, 0);
        break;
    }
}

/* 0x00377170, 0x20 bytes, matching. */
void func_00377170(u8 colour)
{
    func_00376820()[0x1C] = colour;
}

/* 0x00377190, 0x74 bytes, matching. Sets the weapon (dropping the choices 0x0C and 8 the weapon does not
 * allow). */
void func_00377190(int weapon)
{
    u8 *rec = func_00376820();

    *(int *)(rec + 0x20) = weapon;
    if (weapon != 2 && weapon != 0x15 && rec[0x2A] == 0x0C)
        rec[0x2A] = 0;
    if (weapon != 7 && weapon != 0x0F && rec[0x2A] == 8)
        rec[0x2A] = 0;
}

void func_00377210(u8 value) { func_00376820()[0x2B] = value; }             /* 0x00377210, 0x20 bytes, matching. */
void func_00377230(int voice) { *(int *)(func_00376820() + 0x24) = voice; }  /* 0x00377230, 0x20 bytes, matching. */
void func_00377250(u8 value) { func_00376820()[0x2A] = value; }             /* 0x00377250, 0x20 bytes, matching. */
void func_00377270(u8 value) { func_00376820()[0x2C] = value; }             /* 0x00377270, 0x20 bytes, matching. */

/* 0x00377290, 0x34 bytes, matching. */
void func_00377290(u8 value)
{
    u8 *rec = func_00376820();

    rec[0x2D] = value;
    func_00376DE0(func_00376850(), rec[0x2D]);
}

void func_003772D0(u8 value) { func_00376820()[0x2E] = value; }             /* 0x003772D0, 0x20 bytes, matching. */
void func_003772F0(u8 value) { func_00376820()[0x2F] = value; }             /* 0x003772F0, 0x20 bytes, matching. */
void func_00377310(u8 value) { func_00376820()[0x30] = value; }             /* 0x00377310, 0x20 bytes, matching. */

/* 0x00377330, 0x44 bytes, matching. The editor's models: bodies 0x1C-0x21, 0x33-0x38, 0x30. */
int func_00377330(int i)
{
    int v = 0;

    switch (i) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        v = i + 0x1C;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        v = i + 0x2D;
        break;
    case 12:
        v = 0x30;
        break;
    }
    return v;
}

/* 0x00377380, 0x70 bytes, matching. The editor's weapons: 0-0x19, then 0x26, 0x2A, 0x20, 0x21. */
int func_00377380(int i)
{
    int v = 0;

    if (i >= 0 && i <= 0x19)
        v = i;
    else if (i == 0x1A)
        v = 0x26;
    else if (i == 0x1B)
        v = 0x2A;
    else if (i == 0x1C)
        v = 0x20;
    else if (i == 0x1D)
        v = 0x21;
    return v;

}

/* 0x003773F0, 0xA8 bytes, matching. The motion set of a weapon. */
static int func_003773F0(int weapon)
{
    int set = 0;

    if (weapon >= 0 && weapon <= 0x19)
        set = weapon;
    else if ((weapon >= 0x3E && weapon <= 0x48) || weapon == 0x26)
        set = 0x1A;
    else if ((weapon >= 0x49 && weapon <= 0x53) || weapon == 0x2A)
        set = 0x1B;
    else if ((weapon >= 0x54 && weapon <= 0x67) || (u32)(weapon - 0x20) < 2)
        set = 0x1C;
    return set;
}

/* 0x003774A0, 0x38 bytes, matching. The motion slot of `motion` in set `set`. */
static int func_003774A0(int set, int motion)
{
    int r;

    if (set == 0x1D) {
        if (motion == 3)
            r = 0x78;
        else
            r = motion + 0x68;
    }
    else
        r = motion + set * 4;
    return r;
}

/* The model view's first set-up: position and size from (x, y), no offsets, colours 0x80. */
static inline void view_init(u8 *v, int x, int y)
{
    *(u16 *)(v + 0) = x;
    *(u16 *)(v + 6) = 0;
    *(u16 *)(v + 0xC) = 0;
    *(u16 *)(v + 8) = x;
    *(u16 *)(v + 0xE) = 0;
    *(u16 *)(v + 2) = y;
    *(u16 *)(v + 4) = 0;
    v[0x12] = 0;
    *(u16 *)(v + 0xA) = y;
    v[0x13] = 0;
    v[0x10] = 0x80;
    v[0x11] = 0x80;
}

/* The model view's size `w` and height `h` (colour byte 0x19 / 0x80, no offsets). */
static inline void view_size(u8 *v, int w, int h)
{
    s_007B9E40.g_007B9E48 = w;
    s_007B9E40.g_007B9E4A = h;
    s_007B9E40.g_007B9E4C = 0;
    s_007B9E40.g_007B9E4E = 0;
    s_007B9E40.g_007B9E51 = 0x80;
    s_007B9E40.g_007B9E52 = 0x19;
}

/* 0x003774E0, 0x1E4 bytes, matching. The model view: 2 hides it, 1 / 0 shows it small / large. */
void func_003774E0(int mode)
{
    u8 *es = func_003766C0();
    u8 *mu = g_00574DE0[0];

    switch (mode) {
    case 0:
        view_init((u8 *)&s_007B9E40, (int)*(float *)(mu + 0x40), (int)*(float *)(mu + 0x44));
        view_size((u8 *)&s_007B9E40, 0x28, (int)*(float *)(es + 0xB9C));
        break;
    case 1:
        view_init((u8 *)&s_007B9E40, (int)*(float *)(mu + 0x40), (int)*(float *)(mu + 0x44));
        view_size((u8 *)&s_007B9E40, 4, (int)*(float *)(es + 0xB9C));
        break;
    case 2:
        *(int *)(mu + 0x54) = 0;
        break;
    }
}

/* 0x003776D0, 0x5C bytes, matching. Resets the editor's state. */
void func_003776D0(void)
{
    u8 *es = func_003766C0();

    *(int *)(es + 0xB4) = 0x0B;
    *(int *)(es + 0xB0) = 0x0B;
    *(int *)(es + 0xB8) = 0x0C;
    *(int *)(es + 0x9A8) = 0;
    *(int *)(es + 0x9A4) = 0;
    *(int *)(es + 0xB8C) = 0;
    *(int *)(es + 0xB90) = 0;
    es[0xB94] = 0;
    es[0xB95] = 0;
    es[0xB96] = 0;
    es[0xB97] = 0;
    *(int *)(es + 0xB98) = 0;
    *(float *)(es + 0xB9C) = 90.0f;
}

typedef struct { int v[64]; } Voices;

/* 0x00377730, 0x48 bytes, matching. */
int func_00377730(int i)
{
    Voices voices = *(Voices *)g_00416460;

    return voices.v[i];
}

/* 0x00377780, 0x7C bytes, matching. A cursor up over `n` lines (wrapping when `wrap`). */
int func_00377780(int *cursor, int n, int wrap)
{
    if (*cursor == 0) {
        if (wrap != 0) {
            *cursor = n - 1;
            SE(0);
            return 1;
        }
    } else {
        (*cursor)--;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x00377800, 0x7C bytes, matching. A cursor down. */
int func_00377800(int *cursor, int n, int wrap)
{
    if (*cursor == n - 1) {
        if (wrap != 0) {
            *cursor = 0;
            SE(0);
            return 1;
        }
    } else {
        (*cursor)++;
        SE(0);
        return 1;
    }
    return 0;

}

/* 0x00377880, 0xA4 bytes, matching. A scrolled cursor up (`shown` lines of `n`). */
int func_00377880(int *cursor, int *scroll, int shown, int n, int wrap)
{
    if (*cursor == 0) {
        if (wrap != 0) {
            *scroll = n - shown;
            *cursor = n - 1;
            SE(0);
            return 1;
        }
    } else {
        if (*cursor == *scroll && --*scroll < 0)
            *scroll = 0;
        (*cursor)--;
        SE(0);
        return 1;
    }
    return 0;

}

/* 0x00377930, 0xB0 bytes, matching. A scrolled cursor down. */
int func_00377930(int *cursor, int *scroll, int shown, int n, int wrap)
{
    int cur = *cursor;

    if (cur == n - 1) {
        if (wrap != 0) {
            *scroll = 0;
            *cursor = 0;
            SE(0);
            return 1;
        }
    } else {
        int s = *scroll;

        if (cur == s + shown - 1) {
            *scroll = ++s;
            if (n - shown < s)
                *scroll = n - shown;
        }

        (*cursor)++;
        SE(0);
        return 1;
    }
    return 0;

}

/* 0x003779E0, 0xBC bytes, matching. Stores the record in slot `slot` (the weapon with its variant). */
void func_003779E0(int slot)
{
    u8 *es = func_003766C0();
    u8 *saved = es + slot * 0x38 + 0xBC;
    int w;

    func_0011EB80(saved, es + 0x404, 0x38);
    w = *(int *)(saved + 0x20);
    if (w == 0x3E || w == 0x49 || w == 0x54 || w == 0x5D)
        *(u32 *)(saved + 0x20) = w + saved[0x2B];
    func_0011EB80(es + slot * 0x48 + 0x4AC, es + 0x8E4, 0x48);
}

/* 0x00377AA0, 0x118 bytes, matching. A new officer: empty names, body 0x33, weapon 0x3E, voice 0x2B, a
 * random value. */
void func_00377AA0(void)
{
    u8 *es = func_003766C0();
    u8 *rec = func_00376820();
    u8 *extra = func_00376850();
    u8 *r;

    rec[0] = 1;
    r = es + 0x404;
    func_00120928((char *)r + 1, g_004594C8);
    func_00120928((char *)r + 0xA, g_004594C8);
    r[0x13] = 0;
    *(int *)(r + 0x18) = 0x33;
    r[0x1C] = 0;
    *(int *)(r + 0x20) = 0x3E;
    *(int *)(r + 0x24) = 0x2B;
    r[0x28] = (u8)(RANDOM() % 0x7F);
    r[0x29] = r[0x28] % 5 + 1;
    r[0x2A] = 0;
    r[0x2B] = 0;
    r[0x2C] = 0;
    r[0x2D] = 0;
    r[0x2E] = 0;
    r[0x2F] = 0;
    r[0x30] = 0;
    func_00376DE0(extra, r[0x2D]);
    *(u16 *)(extra + 4) = es[0xB94] + 400;
    es[0xB95] = 1;

}

/* 0x00377BC0, 0x150 bytes, matching. Opens slot `slot`: the record (its weapon's variant split off), and
 * a copy to see whether it changed. */
void func_00377BC0(int slot)
{
    u8 *es = func_003766C0();
    u8 *rec;
    int w;

    func_0011EB80(es + 0x404, es + slot * 0x38 + 0xBC, 0x38);
    func_0011EB80(es + 0x8E4, es + slot * 0x48 + 0x4AC, 0x48);
    rec = g_0045D7C8 + 0x404;            /* (accessor 0x00376820, inlined) */
    w = *(int *)(rec + 0x20);
    if (w >= 0x3E && w <= 0x48) {
        rec[0x2B] = w - 0x3E;
        *(int *)(rec + 0x20) = 0x3E;
    } else if (w >= 0x49 && w <= 0x53) {
        rec[0x2B] = w - 0x49;
        *(int *)(rec + 0x20) = 0x49;
    } else if (w >= 0x54 && w <= 0x5C) {
        rec[0x2B] = w - 0x54;
        *(int *)(rec + 0x20) = 0x54;
    } else if (w >= 0x5D && w <= 0x67) {
        rec[0x2B] = w - 0x5D;
        *(int *)(rec + 0x20) = 0x5D;
    } else {
        rec[0x2B] = 0;
    }
    func_0011EB80(func_00376840(), func_00376820(), 0x38);
    es[0xB95] = 0;
}

/* 0x00377D10, 0x38 bytes, matching. Deletes slot `slot`. */
void func_00377D10(int slot)
{
    func_003766C0()[slot * 0x38 + 0xBC] = 0;
}

/* 0x00377D50, 0x30 bytes, matching. Whether the officer is a new one. */
int func_00377D50(void)
{
    u8 *es = func_003766C0();
    int r = 0;

    if (es[0xB95] == 1)
        r = 1;
    return r;
}

/* 0x00377D80, 0x6C bytes, matching. Whether the weapon variant can be chosen (a new officer with one of
 * the four weapons with variants). */
int func_00377D80(void)
{
    u8 *es = func_003766C0();
    int w = *(int *)(func_00376820() + 0x20);
    int r = 0;

    if (w == 0x3E || w == 0x49 || w == 0x54 || w == 0x5D)
        r = 1;
    if (es[0xB95] == 0)
        r = 0;
    return r;
}

/* 0x00377DF0, 0x30 bytes, matching. */
int func_00377DF0(void)
{
    u8 *es = func_003766C0();
    int r = 0;

    if (es[0xB95] == 1)
        r = 1;
    return r;
}

/* 0x00377E20, 0x4C bytes, matching. Whether the record changed since it was opened. */
int func_00377E20(void)
{
    int r;

    func_003766C0();
    r = 0;
    if (func_0011EAE8(func_00376820(), func_00376840(), 0x38) != 0)
        r = 1;
    return r;
}

/* 0x00377E70, 0x9C bytes, matching. Whether edited officer `slot` is free (not placed in the battle's
 * sides). */
int func_00377E70(int slot)
{
    u32 side, i;

    if (func_0019FB80() != 0) {
        func_001A1CD0();
        func_00362E20();
        for (side = 0; side < 2; side++)
            for (i = 0; i < 8; i++)
                if (slot + 400 == func_003620E0(side, i))
                    return 0;
    }
    return 1;
}

/* 0x00377F10, 0xC4 bytes, matching. Whether a cell of the name grid holds no character (a lead byte, '@'
 * or 0). */
static int func_00377F10(int col, int row, const u8 *grid)
{
    int r = 1;
    int a = 1;
    int b = 1;
    int d = 1;
    int lead = 0;
    int i = col + row * 0x11;
    int c = grid[i];

    if (c < 0x80)
        ;
    else if (c < 0xA0)
        lead = 1;
    if (!lead) {
        int in = !(c < 0xE0);

        if (in)
            in = c < 0xF0;
        if (!in)
            d = 0;
    }
    if (!d) {
        int in = !(c < 0xFA);

        if (in)
            in = c < 0xFD;
        if (!in)
            b = 0;
    }
    if (!b) {
        if (c != 0x40)
            a = 0;
    }
    if (!a) {
        if (c != 0)
            r = 0;
    }
    return r;
}

/* 0x00377FE0, 0xB4 bytes, matching. The name grid's cursor up (column `col` - 1), skipping empty cells. */
int func_00377FE0(int col, int *row, int rows, const u8 *grid, int wrap)
{
    if (col != 0) {
        int r = *row;
        int c = col - 1;
        int k;

        for (k = 0; k < rows; k++) {
            r = (r + (rows - 1)) % rows;
            if (func_00377F10(c, r, grid) == 0)
                break;
        }
        if (r != *row && (wrap != 0 || r < *row)) {
            *row = r;
            SE(0);
            return 1;
        }
    }
    return 0;
}

/* 0x003780A0, 0xAC bytes, matching. The name grid's cursor down. */
int func_003780A0(int col, int *row, int rows, const u8 *grid, int wrap)
{
    if (col != 0) {
        int r = *row, c = col - 1, k;

        for (k = 0; k < rows; k++) {
            r = (r + 1) % rows;
            if (func_00377F10(c, r, grid) == 0)
                break;
        }
        if (r != *row && (wrap != 0 || *row < r)) {
            *row = r;
            SE(0);
            return 1;
        }
    }
    return 0;
}

/* 0x00378150, 0xBC bytes, matching. The name grid's cursor left (column 0 = the side buttons). */
int func_00378150(int *col, int *row, int cols, const u8 *grid, int wrap)
{
    int n = cols + 1;
    int c = *col, k;
    int r = *row;

    for (k = 0; k < n; k++) {
        c = (c + (n - 1)) % n;
        if (c == 0)
            break;
        if (func_00377F10(c - 1, r, grid) == 0)
            break;
    }
    if (c != *col && (wrap != 0 || c < *col)) {
        *col = c;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x00378210, 0xB4 bytes, matching. The name grid's cursor right. */
int func_00378210(int *col, int *row, int cols, const u8 *grid, int wrap)
{
    int n = cols + 1;
    int c = *col, k;
    int r = *row;

    for (k = 0; k < n; k++) {
        c = (c + 1) % n;
        if (c == 0)
            break;
        if (func_00377F10(c - 1, r, grid) == 0)
            break;
    }
    if (c != *col && (wrap != 0 || *col < c)) {
        *col = c;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x003782D0, 0xF4 bytes, matching. A 14-wide grid of `n` cells: up a row. */
int func_003782D0(int *col, int *row, int n, int wrap)
{
    int rows = n / 0x0E;

    if (n % 0x0E > 0)
        rows++;
    {
        int r = *row;
        int c = *col;
        int up = r - 1;
        int pos = c + up * 0x0E;

        if (r == 0 || pos < 0) {
            if (wrap != 0) {
                if (c + (rows - 1) * 0x0E >= n)
                    *row = rows - 2;
                else
                    *row = rows - 1;
                SE(0);
                return 1;
            }
        } else {
            *row = r - 1;
            SE(0);
            return 1;
        }
    }
    return 0;
}

/* 0x003783D0, 0x90 bytes, matching. Down a row. */
int func_003783D0(int *col, int *row, int n, int wrap)
{
    if (*col + (*row + 1) * 0x0E >= n) {
        if (wrap != 0) {
            *row = 0;
            SE(0);
            return 1;
        }
    } else {
        (*row)++;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x00378460, 0xB4 bytes, matching. Left. */
int func_00378460(int *col, int *row, int n, int wrap)
{
    if (*col == 0) {
        int c, i;

        if (wrap != 0) {
            i = *row * 0x0E + 0x0D;
            c = 0x0D;
            for (; i >= n; i--)
                c--;

            *col = c;
            SE(0);
            return 1;
        }
    } else {
        (*col)--;
        SE(0);
        return 1;
    }
    return 0;

}

/* 0x00378520, 0x98 bytes, matching. Right. */
int func_00378520(int *col, int *row, int n, int wrap)
{
    int r = *row * 0x0E;
    int x = *col;
    int c = x + 1;
    int t = c + r;

    if (x == 0x0D || t >= n) {
        if (wrap != 0) {
            *col = 0;
            SE(0);
            return 1;
        }
    } else {
        *col = c;
        SE(0);
        return 1;
    }
    return 0;

}

/* Page 9's colour grid (13 wide, 0x8E colours; 8 rows shown): +8 column, +0xC row, +0x10
 * scroll. */
#define P9_COL(s)    (*(int *)((s) + 8))
#define P9_ROW(s)    (*(int *)((s) + 0x0C))
#define P9_SCROLL(s) (*(int *)((s) + 0x10))

/* 0x003785C0, 0xE4 bytes, matching. Page 9: up a row. */
int func_003785C0(int wrap)
{
    u8 *s = func_00376770();
    int col = P9_COL(s);
    int row = P9_ROW(s);
    int scroll = P9_SCROLL(s);
    int i = col + (row - 1) * 0x0D;

    if (row == 0 || i < 0) {
        if (wrap != 0) {
            P9_ROW(s) = col + 0x82 >= 0x8E ? 9 : 10;
            P9_SCROLL(s) = 7;
            SE(0);
            return 1;
        }
    } else {
        if (row == scroll && --scroll < 0)
            scroll = 0;
        P9_ROW(s) = row - 1;
        P9_SCROLL(s) = scroll;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x003786B0, 0x134 bytes, matching. Page 9: down a row (the last rows only scroll). */
int func_003786B0(int wrap)
{
    u8 *s = func_00376770();
    int col = P9_COL(s);
    int row = P9_ROW(s);
    int scroll = P9_SCROLL(s);
    int i = col + (row + 1) * 13u;

    if (i >= 0x8E) {
        if (wrap != 0) {
            if (scroll < 7) {
                P9_SCROLL(s) = 7;
                SE(0);
            } else {
                P9_ROW(s) = 0;
                P9_SCROLL(s) = 0;
                SE(0);
            }
            return 1;
        } else {
            if (scroll < 7) {
                P9_SCROLL(s) = 7;
                SE(0);
                return 1;
            }
        }
    } else {
        if (row == scroll + 3 && ++scroll > 7)
            scroll = 7;
        P9_ROW(s) = row + 1;
        P9_SCROLL(s) = scroll;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x003787F0, 0xBC bytes, matching. Page 9: left. */
int func_003787F0(int wrap)
{
    u8 *s = func_00376770();
    int col = P9_COL(s), row = P9_ROW(s);

    if (col == 0) {
        if (wrap != 0) {
            int c;

            wrap = row * 0x0D + 0x0C;
            for (c = 0x0C; wrap >= 0x8E; wrap--)
                c--;
            P9_COL(s) = c;
            SE(0);
            return 1;
        }
    } else {
        P9_COL(s) = col - 1;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x003788B0, 0xA4 bytes, matching. Page 9: right. */
int func_003788B0(int wrap)
{
    u8 *s = func_00376770();
    int row = P9_ROW(s), col = P9_COL(s);
    int i = (col + 1) + row * 0x0D;

    if (col == 0x0C || i >= 0x8E) {
        if (wrap != 0) {
            P9_COL(s) = 0;
            SE(0);
            return 1;
        }
    } else {
        P9_COL(s) = col + 1;
        SE(0);
        return 1;
    }
    return 0;
}

/* 0x00378960, 0x50 bytes, matching. Whether both names are set. */
int func_00378960(void)
{
    u8 *rec = func_00376820();

    if (func_00147070((const unsigned char *)((char *)rec + 1)) > 0 && func_00147070((const unsigned char *)((char *)rec + 10)) > 0)
        return 1;
    return 0;
}

/* Page 0's state (the block's start): +0 mode (0 the lines, 1 the grid), +4, +8 line, +0xC
 * column, +0x10 row, +0x20, +0x21 the name being typed, +0x22 its cursors. */
#define P0_MODE(s)   (*(int *)((s) + 0))
#define P0_LINE(s)   (*(int *)((s) + 8))
#define P0_COL(s)    (*(int *)((s) + 0x0C))
#define P0_ROW(s)    (*(int *)((s) + 0x10))
#define P0_WHICH(s)  ((s)[0x21])
#define P0_CURSOR(s) ((s) + P0_WHICH(s) + 0x22)

/* Back from a page to the menu (page 10) (inlined). */
#define TO_MENU(es) (*(int *)((es) + 0xB0) = 10)

#pragma push
#pragma opt_propagation off
/* 0x003789B0, 0x5BC bytes, matching. Page 0, the names: three lines (the two names, OK); on a name the
 * grid of characters (Start the side buttons, L / R move in the name, the extra button
 * deletes, OK types or, on the side buttons, goes back to the lines). */
int func_003789B0(void)
{
    u8 *es = func_003766C0();
    u8 *rec = func_00376820();
    char buffer[0x400];
    u8 *s;
    int port;
    PadState *ps;
    unsigned short held, pressed;

    func_0011ED38(buffer, 0, 0x400);
    s = func_003766E0();
    port = 0;
    ps = &g_00500700[port];
    held = PAD_HELD(ps, port);
    pressed = PAD_PRESSED(ps, port);
    switch (P0_MODE(s)) {
    case 0: {
        int line = P0_LINE(s);

        if (pressed & BTN_OK) {
            SE(1);
            if (line == 2) {
                TO_MENU(es);
                func_003774E0(0);
                return 0;
            }
            SHOW_GRID(es);
            P0_WHICH(s) = line;
            P0_COL(s) = 1;
            P0_ROW(s) = 0;
            s[0x20] = 0;
            *(int *)(s + 4) = 0;
            P0_MODE(s) = 1;
        } else if (pressed & BTN_CANCEL) {
            es[0xB97] = 1;
            TO_MENU(es);
            func_003774E0(0);
            SE(2);
            return 0;
        } else if (held & BTN_UP) {
            func_00377780(&line, 3, pressed & BTN_UP);
            if (func_00378960() == 0 && line == 2)
                line = 1;
        } else if (held & BTN_DOWN) {
            func_00377800(&line, 3, pressed & BTN_DOWN);
            if (func_00378960() == 0 && line == 2)
                line = 0;
        }
        P0_LINE(s) = line;
        break;
    }
    case 1: {
        const u8 *grid;
        int col, row;
        char *name;
        int k;

        if (*(int *)(s + 4) == 4)
            *(int *)(s + 4) = 0;
        grid = (const u8 *)g_0045C478;
        col = P0_COL(s);
        row = P0_ROW(s);
        name = P0_WHICH(s) == 1 ? (char *)rec + 1 : (char *)rec + 10;
        if (pressed & BTN_OK) {
            if (col == 0) {
                SE(1);
                SHOW_LIST(es);
                P0_MODE(s) = 0;
            } else {
                k = col - 1 + row * 0x11;
                if (func_00147070((const unsigned char *)(name)) >= 8) {
                    SE(4);
                } else {
                    func_003768B0((u8 *)name, P0_CURSOR(s), grid[k]);
                    SE(1);
                }
            }
        } else if (pressed & BTN_EXTRA2) {
            if (func_00147070((const unsigned char *)(name)) > 0) {
                SE(2);
                func_00376B20(name, P0_CURSOR(s));
            }
        } else if (pressed & BTN_START) {
            col = 0;
            SE(1);
        } else if (pressed & BTN_L) {
            func_00376DA0(P0_CURSOR(s));
        } else if (pressed & BTN_R) {
            func_00376D20(name, P0_CURSOR(s));
        } else {
            if (held & BTN_UP) {
                if (func_00377FE0(col, &row, 6, grid, pressed & BTN_UP) != 0)
                    func_003D4770(func_003766C0() + 0x98C);
            } else if (held & BTN_DOWN) {
                if (func_003780A0(col, &row, 6, grid, pressed & BTN_DOWN) != 0)
                    func_003D4770(func_003766C0() + 0x98C);
            }
            if (held & 0x8000u) {           /* BTN_LEFT */
                if (func_00378150(&col, &row, 0x11, grid, pressed & BTN_LEFT) != 0)
                    func_003D4770(func_003766C0() + 0x98C);
            } else if (held & BTN_RIGHT) {
                if (func_00378210(&col, &row, 0x11, grid, pressed & BTN_RIGHT) != 0)
                    func_003D4770(func_003766C0() + 0x98C);
            }
        }
        P0_COL(s) = col;
        P0_ROW(s) = row;
    }
    }
    return 1;
}
#pragma pop

/* A list page (inlined in each): OK keeps the choice, Cancel undoes the page (the flag makes
 * the menu restore the record), Up / Down move; the choice is shown at once. */
#define LIST_CANCEL(es) do {                                            \
        (es)[0xB97] = 1;                                                \
        TO_MENU(es);                                                    \
        SE(2);                                                          \
    } while (0)
#define RESTORE_RECORD() func_0011EB80(func_00376820(), func_00376830(), 0x38)

typedef struct { int v[13]; } Bodies;

#pragma push
#pragma opt_propagation off
/* 0x00378F70, 0x308 bytes, matching. Page 1, the body (13, 10 shown), Left / Right its colour (10). */
int func_00378F70(void)
{
    u8 *es = func_003766C0();
    int *s = (int *)func_003766F0();
    Bodies bodies = *(Bodies *)g_00416560;
    int cursor = s[0], scroll, colour;
    int port = 0;
    PadState *ps = &g_00500700[port];
    unsigned short held, pressed;

    colour = s[2];
    scroll = s[1];
    held = (unsigned short)(pad_ready(ps) ? g_00500700[port].held : 0);
    pressed = (unsigned short)(pad_ready(ps) ? g_00500700[port].pressed : 0);

    s[3] = 0;
    if (pressed & BTN_OK) {
        RESTORE_RECORD();
        func_00376EE0(bodies.v[cursor]);
        func_00377170((u8)colour);
        TO_MENU(es);
        SE(1);
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        LIST_CANCEL(es);
        return 0;
    }
    if (held & BTN_UP) {
        if (func_00377880(&cursor, &scroll, 10, 0x0D, pressed & BTN_UP) != 0)
            s[3] = 1;
    } else if (held & BTN_DOWN) {
        if (func_00377930(&cursor, &scroll, 10, 0x0D, pressed & BTN_DOWN) != 0)
            s[3] = 1;
    }
    if (held & 0x8000u) {           /* BTN_LEFT */
        if (func_00377780(&colour, 10, pressed & BTN_LEFT) != 0) {
            func_003D4770(func_003766C0() + 0x974);
            s[3] = 1;
        }
    } else if (held & BTN_RIGHT) {
        if (func_00377800(&colour, 10, pressed & BTN_RIGHT) != 0) {
            func_003D4770(func_003766C0() + 0x974);
            s[3] = 1;
        }
    }
    s[0] = cursor;
    s[2] = colour;
    s[1] = scroll;
    RESTORE_RECORD();
    func_00376EE0(bodies.v[cursor]);
    func_00377170((u8)colour);
    return 1;
}
#pragma pop

/* The body groups (inlined): 0 male, 1 female, 2 the others. */
#define BODY_MALE(b) ((b) == 0x30 || (b) == 0x21 || (b) == 0x20 || (b) == 0x1F || (b) == 0x1E || \
                      (b) == 0x1D || (b) == 0x1C)
#define BODY_FEMALE(b) ((b) == 0x38 || (b) == 0x37 || (b) == 0x36)
#define BODY_OTHER(b) ((b) == 0x35 || (b) == 0x34 || (b) == 0x33)

typedef struct { int v[16]; } List16;
typedef struct { int v[18]; } List18;
typedef struct { int v[15]; } List15;
typedef struct { int v[12]; } List12;
typedef struct { int v[4]; } List4;
typedef struct { int v[11]; } List11;
typedef struct { int v[13]; } List13;

#pragma push
#pragma opt_propagation off
/* 0x00379280, 0x3A0 bytes, matching. Page 2, the weapon: the list of the body's group (10 shown). */
int func_00379280(void)
{
    u8 *es = func_003766C0();
    int *s = (int *)func_00376700();
    List16 other = *(List16 *)g_004165A0;
    List18 female = *(List18 *)g_004165E0;
    List15 male = *(List15 *)g_00416630;
    int cursor = s[0], scroll = s[1];
    int body = *(int *)(es + 0x41C);
    int n;
    int *list;
    int port;
    PadState *ps;
    unsigned short held, pressed;

    switch (body) {
    case 0x33:
    case 0x34:
    case 0x35:
        list = other.v;
        n = 0x10;
        break;
    case 0x36:
    case 0x37:
    case 0x38:
        list = female.v;
        n = 0x12;
        break;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        list = male.v;
        n = 0x0F;
        break;
    }
    port = 0;
    ps = &g_00500700[port];
    held = PAD_HELD(ps, port);
    pressed = PAD_PRESSED(ps, port);
    s[2] = 0;
    if (pressed & BTN_OK) {
        RESTORE_RECORD();
        func_00377190(list[cursor]);
        TO_MENU(es);
        SE(1);
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        LIST_CANCEL(es);
        return 0;
    }
    if (held & BTN_UP) {
        if (func_00377880(&cursor, &scroll, 10, n, pressed & BTN_UP) != 0)
            s[2] = 1;
    } else if (held & BTN_DOWN) {
        if (func_00377930(&cursor, &scroll, 10, n, pressed & BTN_DOWN) != 0)
            s[2] = 1;
    }
    s[0] = cursor;
    s[1] = scroll;
    RESTORE_RECORD();
    func_00377190(list[cursor]);
    return 1;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x00379620, 0x280 bytes, matching. Page 3 (record +0x2B): 9 choices, 11 for the female group. */
int func_00379620(void)
{
    u8 *es = func_003766C0();
    int *s = (int *)func_00376730();
    int cursor = s[0], scroll = s[1];
    int body = *(int *)(es + 0x41C);
    int n;
    int port;
    PadState *ps;
    unsigned short held, pressed;

    switch (body) {
    case 0x36:
    case 0x37:
    case 0x38:
        n = 0x0B;
        break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        n = 9;
        break;
    }
    port = 0;
    ps = &g_00500700[port];
    held = PAD_HELD(ps, port);
    pressed = PAD_PRESSED(ps, port);
    if (pressed & BTN_OK) {
        TO_MENU(es);
        SE(1);
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        LIST_CANCEL(es);
        return 0;
    }
    if (held & BTN_UP)
        func_00377880(&cursor, &scroll, 4, n, pressed & BTN_UP);
    else if (held & BTN_DOWN)
        func_00377930(&cursor, &scroll, 4, n, pressed & BTN_DOWN);
    s[0] = cursor;
    s[1] = scroll;
    func_00377210((u8)cursor);
    return 1;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x003798A0, 0x3AC bytes, matching. Page 4, the voice (four of the group); the extra button plays one of
 * its eight samples (func_00377730) when none is playing. */
int func_003798A0(void)
{
    u8 *es = func_003766C0();
    int *s = (int *)func_00376710();
    List4 female = *(List4 *)g_00416670;
    List4 male = *(List4 *)(g_00416670 + 4);
    int *list;
    int n, base;
    int cursor = s[0];
    int body = *(int *)(es + 0x41C);
    int port;
    PadState *ps;
    unsigned short held, pressed;

    switch (body) {
    case 0x36:
    case 0x37:
    case 0x38:
        list = female.v;
        n = 4;
        base = 0x20;
        break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        list = male.v;
        n = 4;
        base = 0;
        break;
    }
    if (s[1] >= 0xF91 && s[1] < 0x151E && func_0023A8B0(s[1]) != 0)
        s[1] = 0;
    port = 0;
    ps = &g_00500700[port];
    held = PAD_HELD(ps, port);
    pressed = PAD_PRESSED(ps, port);
    if (pressed & BTN_OK) {
        TO_MENU(es);
        SE(1);
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        LIST_CANCEL(es);
        func_0023AA40();
        return 0;
    }
    if (pressed & BTN_EXTRA) {
        if (s[1] < 0xF91 || s[1] >= 0x151E) {
            s[1] = func_00377730((g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10 & 7)
                                 + (base + cursor * 8));
            if (func_0023A900(s[1], 0) == 0)
                s[1] = 0;
        }
    } else if (held & BTN_UP) {
        func_00377780(&cursor, n, pressed & BTN_UP);
    } else if (held & BTN_DOWN) {
        func_00377800(&cursor, n, pressed & BTN_DOWN);
    }
    s[0] = cursor;
    func_00377230(list[cursor]);
    return 1;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x00379C50, 0x3D0 bytes, matching. Page 5 (record +0x2A): the list of the weapon's kind (10 shown). */
int func_00379C50(void)
{
    u8 *es = func_003766C0();
    int *s = (int *)func_00376720();
    List12 a = *(List12 *)g_00416690;
    List12 b = *(List12 *)g_004166C0;
    List11 c = *(List11 *)g_004166F0;
    int *list;
    int n, weapon;
    int cursor, scroll;
    u8 *rec;
    int port;
    PadState *ps;
    unsigned short held, pressed;

    rec = func_00376820();
    cursor = s[0];
    scroll = s[1];
    weapon = *(int *)(rec + 0x20);
    switch (weapon) {
    case 2:
    case 0x15:
        list = a.v;
        n = 0x0C;
        break;
    case 7:
    case 0x0F:
        list = b.v;
        n = 0x0C;
        break;
    default:
        list = c.v;
        n = 0x0B;
        break;
    }
    port = 0;
    ps = &g_00500700[port];
    held = PAD_HELD(ps, port);
    pressed = PAD_PRESSED(ps, port);
    if (pressed & BTN_OK) {
        TO_MENU(es);
        SE(1);
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        LIST_CANCEL(es);
        return 0;
    }
    if (held & BTN_UP)
        func_00377880(&cursor, &scroll, 10, n, pressed & BTN_UP);
    else if (held & BTN_DOWN)
        func_00377930(&cursor, &scroll, 10, n, pressed & BTN_DOWN);
    s[0] = cursor;
    s[1] = scroll;
    func_00377250((u8)list[cursor]);
    return 1;
}
#pragma pop

/* A simple list page of `n` lines calling `set` (inlined: pages 6 and 7). */
#define SIMPLE_PAGE(state, n, set) do {                                 \
        u8 *es = func_003766C0();                                       \
        int *s = (int *)(state);                                        \
        int cursor = s[0];                                              \
        int port = 0;                                                   \
        PadState *ps = &g_00500700[port];                               \
        unsigned short held = PAD_HELD(ps, port);                       \
        unsigned short pressed = PAD_PRESSED(ps, port);                 \
                                                                        \
        if (pressed & BTN_OK) {                                         \
            TO_MENU(es);                                                \
            SE(1);                                                      \
            return 0;                                                   \
        }                                                               \
        if (pressed & BTN_CANCEL) {                                     \
            LIST_CANCEL(es);                                            \
            return 0;                                                   \
        }                                                               \
        if (held & BTN_UP)                                              \
            func_00377780(&cursor, (n), pressed & BTN_UP);              \
        else if (held & BTN_DOWN)                                       \
            func_00377800(&cursor, (n), pressed & BTN_DOWN);            \
        s[0] = cursor;                                                  \
        set((u8)cursor);                                                \
        return 1;                                                       \
    } while (0)

#pragma push
#pragma opt_propagation off
/* 0x0037A020, 0x1A0 bytes, matching. Page 6 (record +0x2D): 7 lines. */
int func_0037A020(void)
{
    SIMPLE_PAGE(func_00376750(), 7, func_00377290);
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0037A1C0, 0x1A0 bytes, matching. Page 7 (record +0x2C): 4 lines. */
int func_0037A1C0(void)
{
    SIMPLE_PAGE(func_00376740(), 4, func_00377270);
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0037A360, 0x2A8 bytes, matching. Page 8 (record +0x2E): a 14-wide grid of 0x43. */
int func_0037A360(void)
{
    u8 *es = func_003766C0();
    u32 *s = (u32 *)func_00376760();
    int v = *s;
    int col = v % 0x0E, row = v / 0x0E;
    int port = 0;
    PadState *ps = &g_00500700[port];
    unsigned short held = PAD_HELD(ps, port);
    unsigned short pressed = PAD_PRESSED(ps, port);

    if (pressed & BTN_OK) {
        TO_MENU(es);
        SE(1);
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        LIST_CANCEL(es);
        return 0;
    }
    if (held & BTN_UP) {
        if (func_003782D0(&col, &row, 0x43, pressed & BTN_UP) != 0)
            func_003D4770(func_003766C0() + 0x974);
    } else if (held & BTN_DOWN) {
        if (func_003783D0(&col, &row, 0x43, pressed & BTN_DOWN) != 0)
            func_003D4770(func_003766C0() + 0x974);
    }
    if (held & 0x8000u) {           /* BTN_LEFT */
        if (func_00378460(&col, &row, 0x43, pressed & BTN_LEFT) != 0)
            func_003D4770(func_003766C0() + 0x974);
    } else if (held & BTN_RIGHT) {
        if (func_00378520(&col, &row, 0x43, pressed & BTN_RIGHT) != 0)
            func_003D4770(func_003766C0() + 0x974);
    }
    v = col + row * 0x0E;
    *s = v;
    func_003772D0((u8)v);
    return 1;
}
#pragma pop

typedef enum { PORT_FIRST, PORT_SECOND } PagePort;

#pragma push
#pragma opt_loop_invariants off
/* 0x0037A610, 0x53C bytes, matching. Page 9, the two colours (record +0x2F, +0x30): three lines (the two
 * colours, OK); the extra button picks two different random colours; on a colour, its grid. */
int func_0037A610(void)
{
    u8 *rec = func_00376820();
    u8 *es = func_003766C0();
    int *s = (int *)func_00376770();
    PagePort port = PORT_FIRST;
    PadState *ps = &g_00500700[port];
    unsigned short held = PAD_HELD(ps, port);
    unsigned short pressed = PAD_PRESSED(ps, port);

    switch (s[0]) {
    case 0: {
        int line = s[1];

        if (pressed & BTN_OK) {
            int colour;

            SE(1);
            if (line == 2) {
                TO_MENU(es);
                func_003774E0(0);
                return 0;
            }
            if (line == 0)
                colour = rec[0x2F];
            else
                colour = rec[0x30];
            SHOW_GRID(es);
            ((u8 *)s)[0x14] = line;
            s[2] = colour % 0x0D;
            s[3] = colour / 0x0D;
            s[4] = colour < 0x34 ? 0 : (colour - 0x34) / 0x0D + 1;
            ((u8 *)s)[0x15] = 0;
            s[0] = 1;
        } else if (pressed & BTN_CANCEL) {
            es[0xB97] = 1;
            TO_MENU(es);
            func_003774E0(0);
            SE(2);
            return 0;
        } else if (pressed & BTN_EXTRA2) {
            u32 second;

            func_003772F0((u8)(RANDOM() % 0x8E));
            second = RANDOM() % 0x8E;
            while (second == func_00376820()[0x2F])
                second = RANDOM() % 0x8E;
            func_00377310((u8)second);
            SE(1);
        } else if (held & BTN_UP) {
            func_00377780(&line, 3, pressed & BTN_UP);
        } else if (held & BTN_DOWN) {
            func_00377800(&line, 3, pressed & BTN_DOWN);
        }
        s[1] = line;
        break;
    }
    case 1: {
        int col = s[2], row = s[3];

        if (pressed & BTN_OK) {
            u32 colour = col + row * 0x0D;

            if (((u8 *)s)[0x14] == 0)
                func_003772F0((u8)colour);
            else
                func_00377310((u8)colour);
            SHOW_LIST(es);
            s[0] = 0;
            SE(1);
            break;
        }
        if (pressed & BTN_CANCEL) {
            SHOW_LIST(es);
            s[0] = 0;
            SE(2);
            break;
        }
        if (held & BTN_UP) {
            if (func_003785C0(pressed & BTN_UP) != 0)
                func_003D4770(func_003766C0() + 0x98C);
        } else if (held & BTN_DOWN) {
            if (func_003786B0(pressed & BTN_DOWN) != 0)
                func_003D4770(func_003766C0() + 0x98C);
        }
        if (held & 0x8000u) {           /* BTN_LEFT */
            if (func_003787F0(pressed & BTN_LEFT) != 0)
                func_003D4770(func_003766C0() + 0x98C);
        } else if (held & BTN_RIGHT) {
            if (func_003788B0(pressed & BTN_RIGHT) != 0)
                func_003D4770(func_003766C0() + 0x98C);
        }
        break;
    }
    }
    return 1;
}
#pragma pop

/* Which message box is open (inlined): 0, 1, or 5 = none; and its answer. */
#define OPEN_BOX() (BOX_STATE(0) != 0 ? 0 : BOX_STATE(1) != 0 ? 1 : 5)

#pragma push
#pragma opt_propagation off
/* 0x0037AB50, 0x724 bytes, matching. Page 10, the menu (11 lines: pages 0-9, then done). Lines 1, 2 and
 * 5 only for a new officer, 3 only with a weapon variant, 6 only for a new officer. Done (or
 * Cancel) asks to keep the changes (messages 0x2D1-0x2D4), then goes back to the list. */
int func_0037AB50(void)
{
    u8 *es = func_003766C0();
    int box = 5;
    int *s = (int *)func_00376780();
    int answer;
    char buffer[256];
    int line;
    u8 *name;
    int port;
    PadState *ps;
    unsigned short held, pressed;

    if (BOX_STATE(0) != 0)
        box = 0;
    else if (BOX_STATE(1) != 0)
        box = 1;
    answer = box == 5 ? 0 : ((u8 (*)[0x128])g_0068F3E0)[box][0x40D4];
    if (box == 0)
        return 1;
    if (box == 1) {
        if (*(int *)(es + 0xB8C) == 0x2D1) {
            if (answer == 4) {
                *(int *)(es + 0xB0) = 0x0B;
                func_001AFE20(box);
                BOX_CLOSED();
                return 0;
            }
            if (answer == 5) {
                func_001AFE20(box);
                BOX_CLOSED();
            }
            return 1;
        }
        if (*(int *)(es + 0xB8C) == 0x2D2) {
            if (answer == 4) {
            name = es + 0x404;
            if (name[1] == 0)
                func_00120928((char *)name + 1, TEXT_OFFICER);
            if (name[0x0A] == 0)
                func_00120928((char *)name + 0x0A, TEXT_NEW);
            if (es[0xB95] == 1)
                func_00376E00(func_00376850(), *(int *)(name + 0x20), name[0x2B]);
            if (func_00377E20() != 0)
                es[0xB96] = 1;
            func_003779E0(es[0xB94]);
            func_003774E0(2);
            *(int *)(es + 0xB0) = 0x0B;
            func_001AFE20(box);
            BOX_CLOSED();
            return 0;
            }
            if (answer == 5) {
                func_001AFE20(box);
                BOX_CLOSED();
            }
            return 1;
        }
    }
    line = s[0];
    port = 0;
    ps = &g_00500700[port];
    held = PAD_HELD(ps, port);
    pressed = PAD_PRESSED(ps, port);
    if (pressed & BTN_OK) {
        SE(1);
        if (line == 10) {
            if (func_00377E20() != 0) {
                int id = es[0xB95] != 0 ? 0x2D2 : 0x2D4;

                *(int *)(es + 0xB8C) = 0x2D2;
                ASK(1, MESSAGE(id));
                BOX_OPENED();
                return 1;
            }
            func_003774E0(2);
            *(int *)(es + 0xB0) = 0x0B;
        } else {
            *(int *)(es + 0xB0) = line;
            if (line == 0 || line == 9)
                func_003774E0(1);
        }
        return 0;
    }
    if (pressed & BTN_CANCEL) {
        int id;

        SE(2);
        if (func_00377E20() != 0) {
            id = es[0xB95] != 0 ? 0x2D1 : 0x2D3;
            *(int *)(es + 0xB8C) = 0x2D1;
            ASK(1, MESSAGE(id));
            BOX_OPENED();
        } else {
            func_003774E0(2);
            *(int *)(es + 0xB0) = 0x0B;
            return 0;
        }
    } else if (pressed & BTN_START) {
        line = 10;
        SE(1);
    } else if (held & BTN_UP) {
        func_00377780(&line, 0x0B, pressed & BTN_UP);
        if (line == 6 && func_00377DF0() == 0)
            line--;
        if (line == 5 && func_00377D50() == 0)
            line--;
        if (line == 3 && func_00377D80() == 0)
            line--;
        if (line == 2 && func_00377D50() == 0)
            line--;
        if (line == 1 && func_00377D50() == 0)
            line--;
    } else if (held & BTN_DOWN) {
        func_00377800(&line, 0x0B, pressed & BTN_DOWN);
        if (line == 1 && func_00377D50() == 0)
            line++;
        if (line == 2 && func_00377D50() == 0)
            line++;
        if (line == 3 && func_00377D80() == 0)
            line++;
        if (line == 5 && func_00377D50() == 0)
            line++;
        if (line == 6 && func_00377DF0() == 0)
            line++;
    }
    s[0] = line;
    return 1;
}
#pragma pop

#pragma push
#pragma opt_propagation off
/* 0x0037B280, 0x8DC bytes, matching. Page 11, the list of the 15 edited officers (10 shown): OK edits
 * one (or makes a new one), the extra button deletes one (unless in use), Cancel saves (asked)
 * and leaves; then the save dialog (func_002DAC30). */
int func_0037B280(void)
{
    u8 *es = func_003766C0();
    u8 *saved = func_003766D0();
    int box = 5;
    int *s = (int *)func_00376790();
    int answer;
    char buffer[256];
    int i;

    s[2] = 0;
    if (BOX_STATE(0) != 0)
        box = 0;
    else if (BOX_STATE(1) != 0)
        box = 1;
    answer = box == 5 ? 0 : ((u8 (*)[0x128])g_0068F3E0)[box][0x40D4];
    if (*(int *)(es + 0xB90) == 2) {
        int r = func_002DAC30();

        if (r == 1) {
            func_002D8160();
            *(int *)(es + 0xB90) = 1;
            *(int *)(es + 0xB0) = 0x0C;
            LIST_START_B();
            return 0;
        }
        if (r == 2) {
            u8 *set, *extra;

            func_002D8160();
            set = g_00669D60;
            i = 0;
            extra = saved;
            do {                                       /* the save failed: back to the copies */
                func_0011EB80(set + 0x254, saved, 0x38);
                {
                    u8 *p = extra + 0x348;

                    func_003A5320(p, 400 + i);
                }
                i++;
                saved += 0x38;
                set += 0x38;
                extra += 0x48;
            } while (i < 0x0F);
            *(int *)(es + 0xB90) = 1;
            func_001037F0(1);
            LIST_START_B();
        }
        return 1;
    }
    if (box == 0) {
        if (answer == 1)
            LIST_START_B();
        return 1;
    }
    if (box == 1) {
        int asked = *(int *)(es + 0xB8C);

        if (asked == 0x2CD) {                          /* save? */
            if (answer == 4) {
                u8 *set, *extra, *e, *copy;
                int off;

                func_001037F0(0);
                set = g_00669D60;
                i = 0;
                extra = saved;
                e = es;
                off = 0;
                do {
                    func_0011EB80(saved, set + 0x254, 0x38);
                    copy = extra + 0x348;
                    func_003A5360(copy, 400 + i);
                    copy = e + 0xBC;
                    func_0011EB80(set + 0x254, copy, 0x38);
                    if (*copy != 0)
                        func_003A5320(g_0045D7C8 + off + 0x4AC, i + 400);
                    i++;
                    set += 0x38;
                    saved += 0x38;
                    extra += 0x48;
                    e += 0x38;
                    off += 0x48;
                } while (i < 0x0F);
                func_002DBAA0();
                func_002D8060(0);
                *(int *)(es + 0xB90) = 2;
                func_001AFE20(box);
                return 0;
            }
            if (answer == 5) {
                func_001AFE20(box);
                func_001AEE10(box, -1, -1);
                func_001AEDB0(box, -1, -1, 0);
                *(int *)(es + 0xB8C) = 0x2CE;
                ASK(1, TEXT_LOST);
                return 1;
            }
            return 1;
        }
        if (asked == 0x2CE) {                          /* leave without saving? */
            if (answer == 4) {
                *(int *)(es + 0xB0) = 0x0C;
                func_001AFE20(box);
                LIST_START_B();
                return 0;
            }
            if (answer == 5) {
                func_001AFE20(box);
                LIST_START_B();
            }
            return 1;
        }
        if (asked == 0x2CF) {                          /* delete? */
            if (answer == 4) {
                func_00377D10(s[0]);
                es[0xB96] = 1;
                s[2] = 1;
                func_001AFE20(box);
                LIST_START_B();
                return 0;
            }
            if (answer == 5) {
                func_001AFE20(box);
                LIST_START_B();
            }
            return 1;
        }
    }
    {
        int port = 0;
        int cursor = s[0], scroll = s[1];
        PadState *ps = &g_00500700[port];
        unsigned short held = PAD_HELD(ps, port);
        unsigned short pressed = PAD_PRESSED(ps, port);

        if (held & BTN_UP) {
            if (func_00377880(&cursor, &scroll, 10, 0x0F, pressed & BTN_UP) != 0)
                s[2] = 1;
        } else if (held & BTN_DOWN) {
            if (func_00377930(&cursor, &scroll, 10, 0x0F, pressed & BTN_DOWN) != 0)
                s[2] = 1;
        } else if (pressed & BTN_OK) {
            SE(1);
            es[0xB94] = cursor;
            if (es[cursor * 0x38 + 0xBC] != 0) {
                if (func_00377E70(cursor) != 0) {
                    func_00377BC0(cursor);
                } else {
                    *(int *)(es + 0xB8C) = 0x2D0;
                    ASK(0, TEXT_IN_USE);
                    LIST_START_ALT_B2();
                    return 1;
                }
            } else {
                func_00377AA0();
            }
            func_003774E0(2);
            *(int *)(es + 0xB0) = 10;
            {
                u8 *rec = es + 0x404;
                int weapon = *(int *)(rec + 0x20);
                int kind;

                if (weapon < 0x1A)
                    kind = weapon;
                else if (weapon >= 0x3E && weapon < 0x49)
                    kind = 0x26;
                else if (weapon >= 0x49 && weapon < 0x54)
                    kind = 0x2A;
                else if (weapon >= 0x54 && weapon < 0x5D)
                    kind = 0x20;
                else if (weapon >= 0x5D && weapon < 0x68)
                    kind = 0x21;
                else
                    kind = weapon;
                func_0037BE30(*(int *)(rec + 0x18), rec[0x1C], kind,
                              func_003774A0(func_003773F0(weapon), 0));
            }
            *(int *)(es + 0xB98) = 1;
            return 0;
        } else if (pressed & BTN_CANCEL) {
            SE(2);
            if (es[0xB96] == 1) {
                *(int *)(es + 0xB8C) = 0x2CD;
                ASK(1, TEXT_SAVE);
                LIST_START_ALT_B2();
            } else {
                *(int *)(es + 0xB0) = 0x0C;
                return 0;
            }
            return 1;
        } else if ((pressed & BTN_EXTRA2) && es[cursor * 0x38 + 0xBC] != 0) {
            SE(1);
            if (func_00377E70(cursor) != 0) {
                *(int *)(es + 0xB8C) = 0x2CF;
                ASK(1, TEXT_DELETE);
                LIST_START_ALT_B();
            } else {
                *(int *)(es + 0xB8C) = 0x2D0;
                ASK(0, TEXT_IN_USE);
                LIST_START_ALT_B();
            }
        }
        s[0] = cursor;
        s[1] = scroll;
    }
    return 1;
}
#pragma pop

/* 0x0037BB60, 0x110 bytes, matching. Loads the models and motions of the editor. */
void func_0037BB60(void)
{
    int i;

    func_001BE1A0();
    for (i = 0; i < 0x0D; i++)
        func_001BD2C0(func_00377330(i));
    for (i = 0; i < 0x1E; i++)
        func_0017C7D0(func_00377380(i));
    func_001BE030();
    for (i = 0; i < 0x1E; i++)
        func_0016D060(motion_slot(i), (void *)PS2_PTR(-1), 0);
    func_001BC540();
}

/* 0x0037BC70, 0x1B8 bytes, matching. Sets the model view's height for `kind` (90, plus the weapon's offset;
 * 6 lower for body 0x30 with models 0x26, 0x2A and 0x20) and resets the view. */
void func_0037BC70(int body, int kind)
{
    u8 *es = func_003766C0();
    Ints22 weapons, offsets;
    int i, found = -1;
    int h;

    weapons = *(Ints22 *)g_00416720;
    offsets = *(Ints22 *)g_00416780;
    for (i = 0; i < 0x16; i++)
        if (kind == weapons.v[i]) {
            found = i;
            break;
        }
    if (found == -1) {
        *(float *)(es + 0xB9C) = 90.0f;
    } else {
        *(float *)(es + 0xB9C) = (float)offsets.v[found] + 90.0f;
        if (body == 0x30 && (kind == 0x26 || kind == 0x2A || kind == 0x20))
            *(float *)(es + 0xB9C) -= 6.0f;
    }
    h = (int)*(float *)(es + 0xB9C);
    s_007B9E40.g_007B9E40 = 0x28;
    s_007B9E40.g_007B9E44 = 0;
    s_007B9E40.g_007B9E42 = h;
    s_007B9E40.g_007B9E46 = 0;
    s_007B9E40.g_007B9E53 = 0;
    s_007B9E40.g_007B9E50 = 0x80;
    s_007B9E40.g_007B9E48 = 0x28;
    s_007B9E40.g_007B9E4A = h;
    s_007B9E40.g_007B9E4C = 0;
    s_007B9E40.g_007B9E4E = 0;
    s_007B9E40.g_007B9E51 = 0x80;
    s_007B9E40.g_007B9E52 = 0;
}

/* 0x0037BE30, 0x9C bytes, matching. Shows the model of an officer (body, colour, weapon kind, model). */
void func_0037BE30(int body, int colour, int kind, int model)
{
    func_003766C0();
    func_0037BC70(body, kind);
    func_00166160(g_00574DE0[0]);
    func_00165C60(g_00574DE0[0], body, kind, model, 0x11, 0, colour, 1);
    func_00165180(g_00574DE0[0], 1, 0);
}

/* 0x0037BED0, 0x28 bytes, matching. Hides the model. */
void func_0037BED0(void)
{
    func_003766C0();
    func_00166160(g_00574DE0[0]);
}

/* 0x0037BF00, 0x120 bytes, matching. Shows the first officer record's model (if it is set). */
void func_0037BF00(void)
{
    u8 *es = func_003766C0();
    u8 *rec = es + 0xBC;

    func_001BE4F0();
    func_001646C0(g_00574DE0[0], 0);
    if (rec[0] != 0) {
        int weapon = *(int *)(rec + 0x20);
        int kind = weapon_kind(weapon);

        func_0037BE30(*(int *)(rec + 0x18), rec[0x1C], kind, func_003774A0(func_003773F0(weapon), 0));
        *(int *)(es + 0xB98) = 1;
    } else {
        *(int *)(es + 0xB98) = 0;
    }
}

/* 0x0037C020, 0x8C bytes, matching. Places the player unit and the model for the editor's view. */
void func_0037C020(void)
{
    u8 *unit = g_005B4BC0[0];

    func_0017A920(unit);
    *(float *)(unit + 0x1C0) = 0.0f;
    *(float *)(unit + 0x1C4) = -60.0f;
    *(float *)(unit + 0x1C8) = 520.0f;
    *(float *)(unit + 0x1CC) = 1.0f;
    *(float *)(unit + 0x1D0) = 0.0f;
    *(float *)(unit + 0x1D4) = 0.0f;
    *(float *)(unit + 0x1D8) = 0.0f;
    *(float *)(unit + 0x1DC) = 1.0f;
    *(float *)(g_00574DE0[0] + 0x40) = 40.0f;
    *(float *)(g_00574DE0[0] + 0x44) = 90.0f;
    func_003774E0(0);
}

/* 0x0037C0B0, 0x78 bytes, matching. Prepares the model and the view. */
void func_0037C0B0(void)
{
    func_0019F550();
    func_00101470(0);
    func_0037BB60();
    func_0037BF00();
    func_00182C30();
    func_0017A920(g_005B4BC0[0]);
    {
        struct { signed char f0 : 1, f1 : 7; } *b = (void *)(g_005B4BC0[0] + 0x230);

        b->f0 = 1;
    }
    g_0045D2C0_SET(g_005B4BC0[0]);
    func_0037C020();
}

/* 0x0037C130, 0x24 bytes, matching. */
void func_0037C130(void)
{
    func_00178460();
    func_00182C20();
}

/* 0x0037C160, 0x38 bytes, matching. The scroll of a list of `count` entries showing `shown`, with the
 * cursor on `index`. */
static int func_0037C160(int count, int shown, int index)
{
    if (!(shown < count))
        return 0;
    if (index < shown)
        return 0;
    return index - shown + 1;
}

/* Finds `value` in `list` (-1 when absent). */
static inline int find_in(const int *list, int count, int value)
{
    int i;

    for (i = 0; i < count; i++)
        if (value == list[i])
            return i;
    return -1;
}

/* 0x0037C1A0, 0xD4 bytes, matching. Page 1 set-up (the body): the cursor on the record's body. */
void func_0037C1A0(void)
{
    u8 *es = func_003766C0();
    int body = *(int *)(func_00376820() + 0x18);
    int found = -1;
    List13 list = *(List13 *)g_004167E0;
    int i;

    for (i = 0; i < 13; i++)
        if (body == list.v[i]) {
            found = i;
            break;
        }
    if (found >= 0) {
        int v = func_0037C160(0x0D, 10, found);

        *(int *)(es + 0x30) = found;
        *(int *)(es + 0x34) = v;
        *(int *)(es + 0x38) = func_00376820()[0x1C];
    }
    LIST_START_B();
    func_003D4770(func_003766C0() + 0x974);
}

/* 0x0037C280, 0x1FC bytes, matching. Page 2 set-up (the weapon): the list by body group, the cursor on
 * the record's weapon. */
void func_0037C280(void)
{
    u8 *es = func_003766C0();
    int weapon = *(int *)(func_00376820() + 0x20);
    int body = *(int *)(func_00376820() + 0x18);
    int found = -1;
    List16 list_a = *(List16 *)g_00416820;
    List18 list_b = *(List18 *)g_00416860;
    List15 list_c = *(List15 *)g_004168B0;
#ifdef SW2E_PC
    int *list = 0, count = 0;           /* (left unset by the original for other bodies) */
#else
    int *list, count;                   /* (left unset by the original for other bodies) */
#endif
    int i;

    switch (body) {
    case 0x33:
    case 0x34:
    case 0x35:
        list = list_a.v;
        count = 0x10;
        break;
    case 0x36:
    case 0x37:
    case 0x38:
        list = list_b.v;
        count = 0x12;
        break;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        list = list_c.v;
        count = 0x0F;
        break;
    }
    for (i = 0; i < count; i++)
        if (weapon == list[i]) {
            found = i;
            break;
        }
    if (found >= 0) {
        int v = func_0037C160(count, 10, found);

        *(int *)(es + 0x40) = found;
        *(int *)(es + 0x44) = v;
    }
    LIST_START_B();
}

/* 0x0037C480, 0x11C bytes. Page 3 set-up: the cursor on choice +0x2B (9 or 11 entries by body
 * group). */
void func_0037C480(void)
{
    u8 *es = func_003766C0();
    int body = *(int *)(func_00376820() + 0x18);
    int value = func_00376820()[0x2B];
#ifdef SW2E_PC
    int count = 0;                      /* (left unset by the original for other bodies) */
#else
    int count;                          /* (left unset by the original for other bodies) */
#endif
    int v;

    switch (body) {
    case 0x36:
    case 0x37:
    case 0x38:
        count = 0x0B;
        break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        count = 9;
        break;
    }
    v = func_0037C160(count, 4, (u8)value);
    *(int *)(es + 0x64) = value;
    *(int *)(es + 0x68) = v;
    LIST_START_B();
}

/* 0x0037C5A0, 0x1AC bytes, matching. Page 4 set-up: the cursor on choice +0x24 (two lists of 4 by body
 * group). */
void func_0037C5A0(void)
{
    u8 *es = func_003766C0();
    int body = *(int *)(func_00376820() + 0x18);
    int value = *(int *)(func_00376820() + 0x24);
    int found = -1;
    List4 list_b = *(List4 *)g_004168F0;
    List4 list_a = *(List4 *)g_00416900;
#ifdef SW2E_PC
    int *list = 0, count = 0;           /* (left unset by the original for other bodies) */
#else
    int *list, count;                   /* (left unset by the original for other bodies) */
#endif
    int i;

    switch (body) {
    case 0x36:
    case 0x37:
    case 0x38:
        list = list_b.v;
        count = 4;
        break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x30:
        list = list_a.v;
        count = 4;
        break;
    }
    for (i = 0; i < count; i++)
        if (value == list[i]) {
            found = i;
            break;
        }
    if (found >= 0)
        *(int *)(es + 0x4C) = found;
    LIST_START_B();
}

/* 0x0037C750, 0x288 bytes, matching. Page 5 set-up: the cursor on choice +0x2A (lists by weapon). */
void func_0037C750(void)
{
    u8 *es = func_003766C0();
    int weapon = *(int *)(func_00376820() + 0x20);
    u8 choice = func_00376820()[0x2A];
    int found = -1;
    List12 list_a = *(List12 *)g_00416910;
    List12 list_b = *(List12 *)g_00416940;
    List11 list_c = *(List11 *)g_00416970;
    int *list = list_c.v;
    int count, i;

    switch (weapon) {
    case 2:
    case 0x15:
        list = list_a.v;
        count = 0x0C;
        break;
    case 7:
    case 0x0F:
        list = list_b.v;
        count = 0x0C;
        break;
    default:
        count = 0x0B;
        break;
    }
    for (i = 0; i < count; i++)
        if (choice == list[i]) {
            found = i;
            break;
        }
    if (found >= 0) {
        int v = func_0037C160(count, 10, found);

        *(int *)(es + 0x5C) = found;
        *(int *)(es + 0x60) = v;
    }
    LIST_START_B();
}

/* 0x0037C9E0, 0x48 bytes, matching. Page 6 set-up: the cursor on choice +0x2D. */
void func_0037C9E0(void)
{
    u8 *es = func_003766C0();

    *(int *)(es + 0x74) = func_00376820()[0x2D];
    LIST_START_B();
}

/* 0x0037CA30, 0x48 bytes, matching. Page 7 set-up: the cursor on choice +0x2C. */
void func_0037CA30(void)
{
    u8 *es = func_003766C0();

    *(int *)(es + 0x6C) = func_00376820()[0x2C];
    LIST_START_B();
}

/* 0x0037CA80, 0x54 bytes, matching. Page 8 set-up: the cursor on choice +0x2E. */
void func_0037CA80(void)
{
    u8 *es = func_003766C0();

    *(int *)(es + 0x7C) = func_00376820()[0x2E];
    LIST_START_B();
    func_003D4770(func_003766C0() + 0x974);
}

/* 0x0037CAE0, 0x20 bytes, matching. The length of a name (func_00120A40). */
u8 func_0037CAE0(const u8 *text)
{
    return func_00120A40(text);
}

#pragma push
#pragma opt_strength_reduction off
/* 0x0037CB00, 0x10C bytes, matching. Page 0 set-up (the name): clears the input state and reads the two
 * name parts' lengths (at most 7). */
void func_0037CB00(void)
{
    u32 *p = (u32 *)func_003766E0();              /* (the same block as 0x003766C0) */
    int i;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 1;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    ((u8 *)p)[0x20] = 0;
    ((u8 *)p)[0x21] = 0;
    for (i = 0; i < 2; i++) {
        u8 *t;
        int len;
        if (i == 1)
            t = func_00376820() + 1;
        else
            t = func_00376820() + 10;
        len = func_0037CAE0(t);
        ((u8 *)p)[0x22 + i] = len > 7 ? 7 : len;
    }
    LIST_START_ALT_B();
    func_003D4770(func_003766C0() + 0x974);
    func_003D4770(func_003766C0() + 0x98C);
    p = (u32 *)func_003766C0();
    ((u8 *)p)[0x990] = ((u8 *)p)[0x992];
    p[0x994 / 4] = 0;
    p[0x998 / 4] = 1;
}
#pragma pop

/* 0x0037CC10, 0x8C bytes, matching. Page 9 set-up. */
void func_0037CC10(void)
{
    u32 *p = (u32 *)func_00376770();

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    ((u8 *)p)[0x14] = 0;
    ((u8 *)p)[0x15] = 0;
    LIST_START_ALT_B();
    func_003D4770(func_003766C0() + 0x974);
    func_003D4770(func_003766C0() + 0x98C);
    p = (u32 *)func_003766C0();
    ((u8 *)p)[0x990] = ((u8 *)p)[0x992];
    p[0x994 / 4] = 0;
    p[0x998 / 4] = 1;
}

/* 0x0037CCA0, 0x294 bytes, matching. Opens the page asked for: keeps a copy of the record (to undo the
 * page) and sets the page's cursor up; 10 and 11 are the two confirmations. */
void func_0037CCA0(void)
{
    u8 *es = func_003766C0();

    switch (*(int *)(es + 0xB0)) {
    case 11:
        if (*(int *)(es + 0xB8) == 0x0C) {
            *(int *)(es + 0xA4) = 0;
            *(int *)(es + 0xA8) = 0;
        }
        *(int *)(es + 0xAC) = 1;
        LIST_START_B();
        break;
    case 10:
        if (*(int *)(es + 0xB8) == 0x0B)
            *(int *)(es + 0x9C) = 0;
        *(int *)(es + 0xA0) = 1;
        g_00799A24 = g_00799A26;
        g_00799A28 = 1;
        g_00799A2C = 0;
        break;
    case 0:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037CB00();
        break;
    case 1:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037C1A0();
        break;
    case 2:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037C280();
        break;
    case 3:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037C480();
        break;
    case 4:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        *(int *)(es + 0x50) = 0;
        func_0037C5A0();
        break;
    case 5:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037C750();
        break;
    case 6:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0011EB80(func_00376860(), func_00376850(), 0x48);
        func_0037C9E0();
        break;
    case 7:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037CA30();
        break;
    case 8:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037CA80();
        break;
    case 9:
        func_0011EB80(func_00376830(), func_00376820(), 0x38);
        func_0037CC10();
        break;
    }
}

/* 0x0037CF40, 0x114 bytes, matching. Frees the editor's models and motions. */
void func_0037CF40(void)
{
    int i;

    func_003767A0(0);
    for (i = 0; i < 0x0D; i++)
        func_001BD180(func_00377330(i), 0, 0, 0);
    for (i = 0; i < 0x1E; i++)
        func_0017CC40(func_00377380(i), 0);
    func_001BC540();
    for (i = 0; i < 0x1E; i++)
        func_0016CFB0(motion_slot(i), 0);
}

/* 0x0037D060, 0xEC bytes, matching. Scene 0x14 enter: allocates the editor's state and goes through the
 * loading screen (0x0F), back here. */
void func_0037D060(void)
{
    func_001037F0(0);
    func_003F8B30(3);
    g_0045D7C8_SET(func_00102DB0(0x10, 0xBA0));
    g_0045D7CC_SET(func_00102DB0(0x10, 0x780));
    func_00118850(g_0045D7C8, 0xBA0);
    func_00118850(g_0045D7CC, 0x780);
    func_0037CF40();
    func_002F15E0(0, 0);
    *(volatile int *)&g_0045D89C = 0x0F;          /* to the loading screen, then back */

    g_0045D8A0 = g_0045D898;
    if (g_0045D8A0 < 0x18 && g_0045D898 != g_0045D8A0) {
        g_0045D894 = g_0045D898;
        g_0045D898 = g_0045D8A0;
        g_0045D89C = 0x18;
    } else {
        g_0045D894 = g_0045D898;
        g_0045D898 = g_0045D89C;
        g_0045D89C = g_0045D8A0;
    }
}

/* 0x0037D150, 0xEC bytes, matching. Scene 0x14 enter_alt (back from the loading screen): copies the 15
 * officer records of the game state, prepares the model and starts music 0x32. */
void func_0037D150(void)
{
    int i;

    func_00102960(1);
    func_002F1660();
    func_001A2040();
    for (i = 0; i < 0x0F; i++) {
        func_0011EB80(g_0045D7C8 + i * 0x38 + 0xBC, g_00669D60 + 0x254 + i * 0x38, 0x38);
        func_003A5360(g_0045D7C8 + i * 0x48 + 0x4AC, i + 400);
    }
    func_0037C0B0();
    func_003776D0();
    func_003D8280();
    if (func_0017DDA0() == 0)
        func_0017E010(0x32);
    func_001037F0(1);
    func_001B8F60(1, 6, 8);
}

/* 0x0037D240, 0x8 bytes, matching. Scene 0x14 leave_alt: empty (not found by Ghidra). */
void func_0037D240(void)
{
}

/* 0x0037D250, 0x6C bytes, matching. Scene 0x14 leave: frees the editor. */
void func_0037D250(void)
{
    func_0023AA40();
    func_0017DF10();
    func_00375D60();
    func_0037C130();
    func_003767E0();
    if (g_0045D7CC != 0)
        func_00102EC0(g_0045D7CC);
    g_0045D7CC_SET(0);
    if (g_0045D7C8 != 0)
        func_00102EC0(g_0045D7C8);
    g_0045D7C8_SET(0);
    func_003F8B80();
}

/* 0x0037D2C0, 0x90 bytes, matching. Undoes the page's changes (pages other than 10-12, when changed). */
void func_0037D2C0(void)
{
    u8 *es = func_003766C0();

    if ((u32)(*(int *)(es + 0xB4) - 10) <= 2)
        return;
    if (es[0xB97] != 1)
        return;
    func_0011EB80(func_00376820(), func_00376830(), 0x38);
    if (*(int *)(es + 0xB4) == 6)
        func_0011EB80(func_00376850(), func_00376860(), 0x48);
    es[0xB97] = 0;
}

/* 0x0037D350, 0x690 bytes, matching. Scene 0x14 update: runs the page (phase 3), its transitions (in /
 * out over a timer; page 12 leaves the editor for the title, scene 1), then updates the model
 * when the shown officer changed (page 11: the officer list's choice; pages 10, 1 and 2: the
 * record) and the view. */
int func_0037D350(float dt)
{
    u8 *es = func_003766C0();
    int *list = (int *)func_00376790();
    u8 *p10 = func_00376780();
    u8 *p1 = func_003766F0();
    u8 *p2 = func_00376700();
    u8 *mu = g_00574DE0[0];
    u8 flag;
    short pos[4];                       /* (func_001AE550 writes a whole rectangle) */

    func_00376450();
    switch (*(int *)(es + 0x9A4)) {
    case 0:
        func_0037CCA0();
        func_003D8DF0();
        break;
    case 1:
        func_003D93F0();
        break;
    case 2:
        if (--*(int *)(es + 0x9A8) < 0) {
            int to = *(int *)(es + 0xB0);
            int cur = *(int *)(es + 0xB4);
            if (to != cur) {
                if (to == 0x0C) {        /* leave the editor */
                    *(int *)(es + 0xB8) = *(int *)(es + 0xB4);
                    *(int *)(es + 0xB4) = *(int *)(es + 0xB0);
                    if (g_0045D89C >= 0x18 && g_0045D8A0 >= 0x18)
                        g_0045D89C = 1;
                    if (g_0045D8A0 < 0x18 && g_0045D898 != g_0045D8A0) {
                        g_0045D894 = g_0045D898;
                        g_0045D898 = g_0045D8A0;
                        g_0045D89C = 0x18;
                    } else {
                        g_0045D894 = g_0045D898;
                        g_0045D898 = g_0045D89C;
                        g_0045D89C = g_0045D8A0;
                    }
                } else {
                    func_0037D2C0();
                    *(int *)(es + 0xB8) = *(int *)(es + 0xB4);
                    *(int *)(es + 0xB4) = *(int *)(es + 0xB0);
                    *(int *)(es + 0x9A4) = 0;
                    func_0037CCA0();
                    func_003D8DF0();
                }
            } else {
                *(int *)(es + 0x9A4) = 3;
            }
        }
        break;
    case 3:
        g_004169A0[*(int *)(es + 0xB4)]();
        if (*(int *)(es + 0xB0) != *(int *)(es + 0xB4))
            *(int *)(es + 0x9A4) = 1;
        break;
    }

    if (*(int *)(es + 0xB4) == 0x0B) {
        if (list[2] != 0) {
            u8 *rec = es + list[0] * 0x38 + 0xBC;

            if (rec[0] != 0) {
                show_record(rec);
                func_003774E0(2);
                *(int *)(es + 0xB98) = 1;
            } else {
                func_0037BED0();
                func_003774E0(2);
                *(int *)(es + 0xB98) = 0;
            }
            list[2] = 0;
        }
    } else if (*(int *)(es + 0xB4) == 10) {
        if ((u32)(*(int *)(es + 0xB8) - 1) < 2 && *(int *)(p10 + 4) != 0) {
            u8 *rec = es + 0x404;

            show_record(rec);
            *(int *)(es + 0xB98) = 1;
            *(int *)(p10 + 4) = 0;
        }
    } else if (*(int *)(es + 0xB4) == 1) {
        if (*(int *)(p1 + 0xC) != 0) {
            u8 *rec = es + 0x404;

            show_record(rec);
            *(int *)(es + 0xB98) = 1;
            *(int *)(p1 + 0xC) = 0;
        }
    } else if (*(int *)(es + 0xB4) == 2 && *(int *)(p2 + 8) != 0) {
        u8 *rec = es + 0x404;

        show_record(rec);
        *(int *)(es + 0xB98) = 1;
        *(int *)(p2 + 8) = 0;
    }
    func_001AE550(1.0f, &s_007B9E40, pos, &flag, 1);
    *(float *)(mu + 0x40) = (float)(int)pos[0];
    *(float *)(mu + 0x44) = (float)(int)pos[1];
    if (*(int *)(es + 0xB98) != 0)
        func_001784E0(dt);
    return 1;
}

/* 0x0037D9E0, 0x30 bytes, matching. Scene 0x14 step. */
void func_0037D9E0(void)
{
    if (*(int *)(func_003766C0() + 0xB98) != 0)
        func_00179320();
}

/* 0x0037DA10, 0x54 bytes, matching. Scene 0x14 draw: the editor's screen, then the model. */
void func_0037DA10(void)
{
    u8 *es = func_003766C0();

    func_00278A20();
    func_003F8C00();
    func_003D8230();
    if (*(int *)(es + 0xB98) != 0) {
        g_0045D2C0_SET(g_005B4BC0[0]);
        func_001796D0();
    }
}
