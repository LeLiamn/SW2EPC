/*
 * model_manager.c - the battle's models (original source file ModelManager.c: its name is
 * passed to the file loader at 0x001BC8C0 and 0x001BD180...). Complete: 0x001BC8C0-0x001BEAA8.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * Character slots: 0x40 of 0x150 bytes at 0x006CDF50 (+0 the loaded file, +4 set up, +0x10 the
 * skeleton, +0xB0 / +0xE0 two meshes, +0x110 a motion pack, +0x130 / +0x140 two more), described
 * by a 16-byte table at 0x00406C50 (LINKDATA entries, sizes, flags). Object slots: 0xD6 meshes of
 * 0x30 bytes at 0x006C3590, described by a table at 0x00407050, with their files at 0x006AAAE0
 * and their textures shared through slot lists (0x006AA9B0, 0x006AA630 in mode 2). Model actors
 * (0x220 bytes) and objects (0x170 bytes) come from fixed pools.
 */

#define SW2E_FILE_MODEL_MANAGER_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
#include "sw2e_asm.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* A character slot's description (0x00406C50, 16 bytes). */
typedef struct {
    u16 entry, entry2;
    u32 size, size2;
    u16 kept;
    u8 motions, extra;
} ModelDesc;

/* An object's description (0x00407050, 16 bytes). */
typedef struct {
    int tex, mesh;
    int pad;
    u8 colour;
    u8 b[1];
    u16 kept;
} ObjectDesc;

/* A model's colour description (0x00407DB0, 12 bytes). */
typedef struct {
    u16 a, b;
    u8 c[7];
    u8 pad;
} ColourDesc;

/* A file and texture slot (0x10 bytes). */
typedef struct {
    u32 id;
    u32 pad;
    u64 tex;
} TexSlot;

extern ModelDesc g_00406C50[0x40];
extern ObjectDesc g_00407050[0xD6];
extern ColourDesc g_00407DB0[];
extern float g_00406740[10][4];          /* ten directions (none, then eight by 45 degrees) */
extern u8 g_004066F0[];
#define CONSTS ((DrawConsts *)g_004066F0)
extern u8 g_006CDF50[0x40][0x150];
extern u8 g_006C3590[0xD6][0x30];
#ifndef SW2E_PC
extern u8 g_006C3598[];           /* (g_006C3590 + 8, as one function addresses it) */
extern u8 g_006CDF54[];           /* (g_006CDF50 + 4, the same) */
#define SLOT_FILE_AT(o) (g_006CDF54 + (o))
#else
#define SLOT_FILE_AT(o) (g_006CDF50[0] + 4 + (o))
#endif
#ifdef SW2E_PC
typedef ps2ptr ObjFile;                  /* (a PS2 address) */
#else
typedef u8 *ObjFile;
#endif
extern ObjFile g_006AAAE0[0xD6][4];      /* per object: its texture file, id, mesh file, id */
#define OF(f, i) SW2E_PGET(u8 *, (f)[i])
extern TexSlot g_006AA9B0[0x12], g_006AA630[0x38];
extern int g_006AAAD0[4];                /* texture memory used (two banks), next CLUT */
extern u16 g_006AAADC[];
#ifdef SW2E_PC
extern ps2ptr g_0045D300_a;                   /* the slots' colours (0xA0 each) */
#define g_0045D300 ((u8 *)PS2_PTR(g_0045D300_a))
#define g_0045D300_SET(v) (g_0045D300_a = PS2_ADDR(v))
#else
extern u8 *g_0045D300;
#define g_0045D300_a (*(ps2ptr *)&g_0045D300)
#define g_0045D300_SET(v) (g_0045D300 = (v))
#endif
extern u64 g_0045D308, g_0045D310, g_0045D318;   /* TEX0 values: objects, item models, slot 0x3C */
extern u8 g_006D2EC0[], g_006D2EF0[];
extern u32 g_00669DB8[4];
extern float g_0045CDA4, g_0045CDA8;
extern const char g_00425E70[];          /* "ModelManager.c" */
extern u8 g_00425E00[], g_00425E30[], g_00425E60[];

/* The actor pools (0x220 bytes) and object pools (0x170 bytes). */
extern u8 g_006CC5D0[0xC][0x220], g_006C6630[0x2D][0x220], g_006C5DB0[4][0x220];
extern u8 g_006AE040[2][0x220], g_006AFB80[0x18][0x220], g_006AB840[8][0x220];
extern u8 g_006B2E80[0xB7][0x170], g_006AC940[0x10][0x170], g_006AE480[0x10][0x170];

void vu0_sincos(float a, float *s, float *c);    /* VU0 micro subroutine 0x20 */

u16 func_001BE870(int k); u16 func_001BE890(int k); u32 func_001BE8B0(int k);
u32 func_001BE8D0(int k); u32 func_001BE8F0(int k); u32 func_001BE910(int k);
u32 func_001BE930(int k); ObjectDesc *func_001BE950(int k); u32 func_001BE970(int k);
int func_001BD180(int k, int alt, int a, int v);
int func_001BD2C0(int k);
int func_001BD5D0(int k);
int func_001BD9B0(int k, int a);
int func_001BDAE0(int k, int h, int bank);
void func_001BE0F0(int k);
void func_001BCF00(void);

/* Each pool's set-up and freeing (`k` numbers the actors). */
#define POOL_220(pool, n, f)  do { int i_; for (i_ = 0; i_ < (n); i_++) f(pool[i_]); } while (0)

/* The angle `a` between -pi and pi. */
static inline float wrap_angle(float a)
{
    return 3.1415927f < a ? a - 6.2831855f : -3.1415927f >= a ? 6.2831855f + a : a;
}

/* The battle's drawing constants (15 quadwords): ten directions at +0x50. */
typedef struct {
    u8 pad_00[0x50];
    float dirs[10][4];
} DrawConsts;

/* Resets the model actors (0x220 bytes) of a pool and numbers them: on from `n`, or from 0. */
#define RESET_ACTORS(pool, count)                                                         \
    for (p = pool[0], k = 0; k < (count); k++, n++, p += 0x220) {                         \
        func_001486A0(p);                                                                 \
        p[0x202] = n;                                                                     \
    }
#define RESET_ACTORS_0(pool, count)                                                       \
    for (p = pool[0], k = 0; k < (count); k++, p += 0x220) {                              \
        func_001486A0(p);                                                                 \
        p[0x202] = k;                                                                     \
    }
/* Resets the model objects (0x170 bytes) of a pool and numbers them. */
#define RESET_OBJECTS(pool, count)                                                        \
    for (p = pool[0], k = 0; k < (count); k++, p += 0x170) {                              \
        func_0014F850(p);                                                                 \
        p[0x166] = k;                                                                     \
    }

/* 0x001BC8C0, 0x59C bytes, matching. Sets the battle's models up: the slots' colours (LINKDATA 0x56A),
 * the ten directions, the shadow textures (0x570) and object textures (0x68E), clears every
 * slot, pool and texture list, and loads the kept slots and objects. */
void func_001BC8C0(void)
{
    float m[4][4];
    u8 *f;
    int k;
    int n;
    u8 *p;

    func_00102680(1, 0x56A);
    g_0045D300_SET(func_001026D0(1, 0x56A, 0, 1, 0, 0, g_00425E70, 0xDC));
    g_00406740[0][0] = 0.0f;
    g_00406740[0][1] = 0.0f;
    g_00406740[0][2] = 0.0f;
    g_00406740[0][3] = 1.0f;
    for (k = 1; k < 10; k++) {
        float a = 0.7853982f * (float)k;

        a = wrap_angle(a);

        g_00406740[k][0] = 0.0f;          /* (0, 0, 1.5, 1) turned by a */
        g_00406740[k][1] = 0.0f;
        g_00406740[k][2] = 1.5f;
        g_00406740[k][3] = 1.0f;
        m4_unit(m);
        m4_turn_y(m, m, a);
        m4_apply(CONSTS->dirs[k], m, CONSTS->dirs[k]);
    }
    f = func_001026D0(1, 0x570, 0, 1, 0, 0, g_00425E70, 0xF0);
    g_0045D310 = func_00107440(f, 0x2920, 0x3CE4);
    g_0045D318 = func_00107440(f, 0x2920, 0x3CE0);
    func_00102EC0(f);
    for (k = 0, p = g_006CDF50[0]; k < 0x40; k++, p += 0x150) {
        func_00147D20((unsigned int *)(p + 0x10));
        func_00148130(p + 0xB0);
        func_00148130(p + 0xE0);
        func_001477C0(p + 0x110);
        func_00147BB0(p + 0x130);
        func_00147BB0(p + 0x140);
    }
    for (k = 0; k < 0x40; k++) {
        if (func_001BE8F0(k)) {
            func_001BD180(k, 0, 1, 0);
            func_001BD2C0(k);
        }
    }
    n = 0;
    RESET_ACTORS(g_006CC5D0, 0xC)
    RESET_ACTORS(g_006C6630, 0x2D)
    RESET_ACTORS(g_006C5DB0, 4)
    RESET_ACTORS(g_006AE040, 2)
    for (k = 0, p = g_006C3590[0]; k < 0xD6; k++, p += 0x30)
        func_00148130(p);
    f = func_001026D0(1, 0x68E, 0, 1, 0, 0, g_00425E70, 0x12E);
    g_0045D308 = func_00107440(f, 0x2A20, 0x3ED0);
    func_00102EC0(f);
    func_001BC540();
    for (k = 0; k < 0xD6; k++) {
        if (func_001BE970(k)) {
            func_001BD9B0(k, 1);
            func_001BDAE0(k, -1, 0);
        }
    }
    RESET_OBJECTS(g_006B2E80, 0xB7)
    RESET_ACTORS_0(g_006AFB80, 0x18)
    RESET_OBJECTS(g_006AC940, 0x10)
    RESET_ACTORS_0(g_006AB840, 8)
    RESET_OBJECTS(g_006AE480, 0x10)
    func_001BC710();
    func_001BC690();
    func_001BC540();
    func_002AD4C0();
}

/* 0x001BCE60, 0x94 bytes, matching. Frees every model, the kept ones too, and the colours. */
void func_001BCE60(void)
{
    int k;

    func_002AD610();
    func_001BCF00();
    for (k = 0; k < 0x40; k++) {
        if (func_001BE8F0(k))
            func_001BD5D0(k);
    }
    for (k = 0; k < 0xD6; k++) {
        if (func_001BE970(k))
            func_001BE0F0(k);
    }
    func_00102EC0(g_0045D300);
    g_0045D300_SET(0);
}

/* Frees a pool's actors that hold a model (+0x1F8). */
#define FREE_ACTORS(pool, n) \
    do { int i_; for (i_ = 0; i_ < (n); i_++) if (*(u32 *)(pool[i_] + 0x1F8) != 0) func_001494F0(pool[i_]); } while (0)

#define FREE_ACTORS_K(pool, n) \
    for (k = 0; k < (n); k++) if (*(u32 *)(pool[k] + 0x1F8) != 0) func_001494F0(pool[k])

/* 0x001BCF00, 0x250 bytes, matching. Frees the models not kept between battles, the pools' models and
 * the texture lists. */
void func_001BCF00(void)
{
    int k;
    int j;

    for (k = 0; k < 0x40; k++) {
        if (func_001BE8F0(k) == 0)
            func_001BD5D0(k);
    }
    FREE_ACTORS_K(g_006CC5D0, 0xC);
    FREE_ACTORS(g_006C6630, 0x2D);
    FREE_ACTORS(g_006C5DB0, 4);
    FREE_ACTORS(g_006AE040, 2);
    for (k = 0; k < 0xD6; k++) {
        if (func_001BE970(k) == 0)
            func_001BE0F0(k);
    }
    for (k = 0; k < 0xB7; k++)
        func_0014F950(g_006B2E80[k]);
    FREE_ACTORS(g_006AFB80, 0x18);
    for (j = 0; j < 0x10; j++)
        func_0014F950(g_006AC940[j]);
    FREE_ACTORS(g_006AB840, 8);
    {
        int i;

        for (i = 0; i < 0x10; i++)
            func_0014F950(g_006AE480[i]);
    }
    if (g_00669DB8[0] == 2)
        func_001BC710();
    else
        func_001BC690();
    func_002AD690();
}

/* 0x001BD150, 0x28 bytes, matching. Whether slot `k` has no model. */
int func_001BD150(int k)
{
    return (u16)func_001BE870(k) == 0xFFFF;
}

/* 0x001BD180, 0x13C bytes, matching. Loads slot `k`'s file (its second one with `alt`, variant `v` 0 / 1)
 * when it is not loaded. */
int func_001BD180(int k, int alt, int a, int v)
{
    u32 *s;

    if (v >= 2)
        v = 0;
    s = (u32 *)g_006CDF50[k];
    if (s[0] != 0 || *(u32 *)SLOT_FILE_AT(k * 0x150) != 0)
        return 1;
    if (func_001BD150(k) != 0)
        return 1;
    if (alt != 0)
        s[0] = (u32)PS2_ADDR(func_001026D0(1, v + func_001BE890(k), 0, a, 0, 0, g_00425E70, 0x1FD));
    else
        s[0] = (u32)PS2_ADDR(func_001026D0(1, v + func_001BE870(k), 0, a, 0, 0, g_00425E70, 0x201));
    return 1;
}

/* Part `x` (an offset with flags in its low bits) of file `f`. */
#define PART(f, x) ((u8 *)(f) + ((x) & ~3))

/* 0x001BD2C0, 0x27C bytes, matching. Sets slot `k` up from its file: skeleton, meshes (slot 0x3C with the
 * shadow textures), a second mesh for 6-part files, motions, extras. */
int func_001BD2C0(int k)
{
    u8 *s;
    int *p;
    int *f;
    u8 *col;
    int n;

    if (*(u32 *)SLOT_FILE_AT(k * 0x150) != 0)
        return 1;
    if (func_001BD150(k) != 0)
        return 1;
    s = g_006CDF50[k];
    col = g_0045D300 + k * 0xA0;
    f = PS2_LOADP(int *, s);
    n = f[0];
    if (g_00669DB8[0] == 2)
        func_00147D30((unsigned int *)PART(f, f[1]), s + 0x10, 0x25A0, func_001BE8D0(k));
    else
        func_00147D30((unsigned int *)PART(f, f[1]), s + 0x10, func_001BE8B0(k), func_001BE8D0(k));
    if (k == 0x3C)
        func_001482F0((unsigned int *)PART(f, f[2]), s + 0xB0, g_0045D318);
    else
        func_001482F0((unsigned int *)PART(f, f[2]), s + 0xB0, *(u64 *)(s + 0xA0));
    p = f + 3;
    func_00148420(s + 0xB0, col);
    if (n == 6) {
        if (k == 0x3C)
            func_001482F0((unsigned int *)PART(f, p[0]), s + 0xE0, g_0045D318);
        else
            func_001482F0((unsigned int *)PART(f, p[0]), s + 0xE0, *(u64 *)(s + 0xA0));
        p++;
        func_001483F0(s + 0xE0, col[0x96], col[0x97], 0, 0, 0, 0);
    }
    if (func_001BE910(k) != 0) {
        func_001477E0((unsigned int *)PART(f, p[0]), (unsigned int *)(s + 0x110));
        p++;
    }
    if (func_001BE930(k) != 0) {
        func_00147BD0(PART(f, p[0]), (unsigned char **)(s + 0x130));
        func_00147BD0(PART(f, p[1]), (unsigned char **)(s + 0x140));
    }
    *(u32 *)(s + 4) = 1;
    return 1;
}

/* 0x001BD540, 0x84 bytes, matching. Frees the loaded files of slots not set up nor kept. */
void func_001BD540(void)
{
    int k;

    typedef struct { u32 file, set; u8 rest[0x148]; } Slot;

    for (k = 0; k < 0x40; k++) {
        u32 *s = (u32 *)g_006CDF50[k];

        if (func_001BE8F0(k) == 0 && s[1] == 0 && s[0] != 0) {
            func_00102EC0((void *)PS2_PTR(((Slot *)g_006CDF50)[k].file));
            ((Slot *)g_006CDF50)[k].file = 0;
        }
    }
}

/* 0x001BD5D0, 0x100 bytes, matching. Frees slot `k`'s parts and file. */
int func_001BD5D0(int k)
{
    u8 *s;
    int o = k * 0x150;

    if (*(u32 *)SLOT_FILE_AT(o) == 0)
        return 1;
    if (func_001BD150(k) != 0)
        return 1;
    s = g_006CDF50[0] + o;
    {
        if (*(u32 *)(s + 0x10) != 0)
            func_00147D20((unsigned int *)(s + 0x10));
        if (*(u32 *)(s + 0xB8) != 0)
            func_001483B0(s + 0xB0);
        if (*(u32 *)(s + 0xE8) != 0)
            func_001483B0(s + 0xE0);
        if (*(u32 *)(s + 0x110) != 0)
            func_001477C0(s + 0x110);
        if (*(u32 *)(s + 0x130) != 0)
            func_00147BB0(s + 0x130);
        if (*(u32 *)(s + 0x140) != 0)
            func_00147BB0(s + 0x140);
        func_00102EC0(PS2_LOADP(void *, s));
        *(u32 *)s = 0;
        *(u32 *)(s + 4) = 0;
    }
    return 1;
}

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x001BD6D0, 0x120 bytes, matching. Loads slot `k`'s two variants into slots `k` and `k` + 1 (only the
 * first for slots past 0x1B). */
int func_001BD6D0(int k, int a)
{
    u32 *s;
    int v;

    s = (u32 *)g_006CDF50[k];
    if (s[0] != 0 || *(u32 *)SLOT_FILE_AT(k * 0x150) != 0)
        return 1;
    if (func_001BD150(k) != 0)
        return 1;
    for (v = 0; v < 2; v++) {
        s[v * 0x54] = (u32)PS2_ADDR(func_001026D0(1, v + func_001BE870(k), 0, a, 0, 0, g_00425E70, 0x2B4));
        if (k >= 0x1C)
            break;
    }
    return 1;
}
#pragma pop

/* 0x001BD7F0, 0x1C0 bytes, matching. Sets slot `k` + `v` up from its file with slot `k`'s description. */
int func_001BD7F0(int k, int v)
{
    u8 *s;
    int *p;
    int *f;
    u8 *col;
    int n;

    if (func_001BD150(k) != 0)
        return 1;
    s = g_006CDF50[k + v];
    col = g_0045D300 + k * 0xA0;
    f = PS2_LOADP(int *, s);
    n = f[0];
    func_00147D30((unsigned int *)PART(f, f[1]), s + 0x10, func_001BE8B0(k), func_001BE8D0(k));
    func_001482F0((unsigned int *)PART(f, f[2]), s + 0xB0, *(u64 *)(s + 0xA0));
    p = f + 3;
    func_00148420(s + 0xB0, col);
    if (n == 6) {
        func_001482F0((unsigned int *)PART(f, p[0]), s + 0xE0, *(u64 *)(s + 0xA0));
        p++;
        func_001483F0(s + 0xE0, col[0x96], col[0x97], 0, 0, 0, 0);
    }
    if (func_001BE910(k) != 0) {
        func_001477E0((unsigned int *)PART(f, p[0]), (unsigned int *)(s + 0x110));
        p++;
    }
    if (func_001BE930(k) != 0) {
        func_00147BD0(PART(f, p[0]), (unsigned char **)(s + 0x130));
        func_00147BD0(PART(f, p[1]), (unsigned char **)(s + 0x140));
    }
    *(u32 *)(s + 4) = 1;
    return 1;
}

#ifndef SW2E_PC
extern u32 g_006AAAE8[];           /* (g_006AAAE0 + 8: the mesh files) */
#define OBJ_MESH_SET(k) (g_006AAAE8[(k) * 4])
#define OBJ_TEX_AT(k) (*(u32 *)(g_006C3598 + (k) * 0x30))
#else
#define OBJ_MESH_SET(k) (g_006AAAE0[k][2])
#define OBJ_TEX_AT(k) (*(u32 *)(g_006C3590[k] + 8))
#endif

/* 0x001BD9B0, 0x12C bytes, matching. Loads object `k`'s texture file (unless already shared) and mesh
 * file. */
int func_001BD9B0(int k, int a)
{
    ObjFile *f;
    ObjectDesc *d;

    if ((OBJ_MESH_SET(k) ? 1 : 0) != 0 || (OBJ_TEX_AT(k) ? 1 : 0) != 0)
        return 1;
    d = func_001BE950(k);
    f = g_006AAAE0[k];
    if (d->tex != 0xFFFF && func_001BC650(d->tex) == 0) {
        func_00103000(0);
        SW2E_PSET(f[0], func_001026D0(1, d->tex, 0, a, 0, 0, g_00425E70, 0x396));
        SW2E_PSET(f[1], (u8 *)PS2_PTR(d->tex));
        func_00103000(1);
    }
    SW2E_PSET(f[2], func_001026D0(1, d->mesh, 0, a, 0, 0, g_00425E70, 0x39F));
    SW2E_PSET(f[3], (u8 *)PS2_PTR(d->mesh));
    return 1;
}

/* The object textures' memory: words used in the two banks, the next CLUT, whether half a small
 * one is free, their number (0x006AAAD0). */
typedef struct { int used[2]; int clut; short half; short count; } TexMem;
#define TEX_MEM ((TexMem *)g_006AAAD0)

/* 0x001BDAE0, 0x2C4 bytes, matching. Sets object `k` up: its texture uploaded into bank `bank` (or the
 * shared one; height `h` when given must match), its mesh opened with it and coloured. */
int func_001BDAE0(int k, int h, int bank)
{
    TexMem *m;
    u64 t;
    ObjFile *f;
    ObjectDesc *d;
    TexSlot *e;
    u16 *img;
    int at, clut;
    int n;

    m = TEX_MEM;
    t = g_0045D308;
    if ((OBJ_TEX_AT(k) ? 1 : 0) != 0)
        return 1;
    f = g_006AAAE0[k];
    d = func_001BE950(k);
    if (d->tex != 0xFFFF) {
        e = func_001BC7A0(d->tex);
        if (e->id != 0xFFFF) {
            t = e->tex;
        } else {
            if (OF(f, 0) == 0)
                return 1;
            if (bank == 0)
                at = m->used[0] + 0x2AA000;
            else
                at = m->used[1] + 0x2C2000;
            clut = m->clut + 0x2CA000;
            img = (u16 *)(OF(f, 0) + 0x10);
            if (h >= 0 && (h & 0xFFFF) != img[11])
                return 1;
            t = func_00107420(OF(f, 0), 0, 0, img[10], img[11], at / 0x100, clut / 0x100);
            if (g_00669DB8[0] == 4 && k == 0x6C)
                img[11] = 0x40;
            if (img[11] < 0x40) {
                if (m->half == 1) {
                    n = img[10] * 0x60;
                    m->half = 0;
                } else {
                    n = img[10] * img[11] / 2;
                    m->half++;
                }
            } else {
                n = img[10] * img[11];
            }
            m->used[bank] += n;
            m->clut += 0x400;
            func_00103000(0);
            func_00102EC0(OF(f, 0));
            f[0] = 0;
            func_00103000(1);
            e->id = d->tex;
            e->tex = t;
            m->count++;
        }
    }
    func_001482F0((unsigned int *)OF(f, 2), g_006C3590[k], t);
    f[2] = 0;
    func_001483F0(g_006C3590[k], 0, d->colour, 0, 0, 0, 0);
    return 1;
}

/* 0x001BDDB0, 0x27C bytes, matching. The same for mode 2 (one bank, its own list). */
int func_001BDDB0(int k, int h)
{
    TexMem *m;
    u64 t;
    ObjFile *f;
    ObjectDesc *d;
    TexSlot *e;
    u16 *img;
    int at, clut;
    int n;

    m = TEX_MEM;
    t = g_0045D308;
    if ((OBJ_TEX_AT(k) ? 1 : 0) != 0)
        return 1;
    f = g_006AAAE0[k];
    d = func_001BE950(k);
    if (d->tex != 0xFFFF) {
        e = func_001BC830(d->tex);
        if (e->id != 0xFFFF) {
            t = e->tex;
        } else {
            if (OF(f, 0) == 0)
                return 1;
            at = m->used[0] + 0x202000;
            clut = m->clut + 0x248000;
            img = (u16 *)(OF(f, 0) + 0x10);
            if (h >= 0 && (h & 0xFFFF) != img[11])
                return 1;
            t = func_00107420(OF(f, 0), 0, 0, img[10], img[11], at / 0x100, clut / 0x100);
            if (k == 0x2C)
                m->half = 0;
            if (img[11] < 0x40) {
                if (m->half == 1) {
                    n = img[10] * 0x60;
                    m->half = 0;
                } else {
                    n = img[10] * img[11] / 2;
                    m->half++;
                }
            } else {
                n = img[10] * img[11];
            }
            m->used[0] += n;
            m->clut += 0x400;
            func_00103000(0);
            func_00102EC0(OF(f, 0));
            f[0] = 0;
            func_00103000(1);
            e->id = d->tex;
            e->tex = t;
            m->count++;
        }
    }
    func_001482F0((unsigned int *)OF(f, 2), g_006C3590[k], t);
    f[2] = 0;
    func_001483F0(g_006C3590[k], 0, d->colour, 0, 0, 0, 0);
    return 1;
}

/* 0x001BE030, 0xC bytes, matching. */
void func_001BE030(void)
{
    (*g_006AAADC) = 0;
}

/* 0x001BE040, 0xAC bytes, matching. Frees the object files of objects not kept. */
void func_001BE040(void)
{
    int k;

    for (k = 0; k < 0xD6; k++) {
        ObjFile *f = g_006AAAE0[k];

        if (func_001BE970(k))
            continue;
        if (f[0] != 0) {
            func_00103000(0);
            func_00102EC0(OF(f, 0));
            func_00103000(1);
            f[0] = 0;
            SW2E_PSET(f[1], (u8 *)PS2_PTR(0xFFFF));
        }
        if (f[2] != 0) {
            func_00102EC0(OF(f, 2));
            f[2] = 0;
            SW2E_PSET(f[3], (u8 *)PS2_PTR(0xFFFF));
        }
    }
    func_001BC540();
}

/* 0x001BE0F0, 0xAC bytes, matching. Frees object `k`'s mesh and its texture slot. */
void func_001BE0F0(int k)
{
#ifdef SW2E_PC
    if (*(u32 *)(g_006C3590[k] + 8) != 0) {
#else
    if ((*(u32 *)(g_006C3598 + k * 0x30) ? 1 : 0) != 0) {
#endif
        ObjectDesc *d = func_001BE950(k);

        if (d->tex != 0xFFFF) {
            TexSlot *e = g_00669DB8[0] == 2 ? func_001BC830(d->tex) : func_001BC7A0(d->tex);

            if (e != 0) {
                e->id = 0xFFFF;
                e->tex = 0;
            }
        }
        func_00148370(g_006C3590[k]);
    }
}

/* Resets a pool of actors with func_001492A0 and the default lights. */
/* A pool entry's "in use" bit (bit 0, a signed one-bit field). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} MmBits8;
#define IN_USE(p, off) (((MmBits8 *)((p) + (off)))->f0)

#define COMMA ,
#define RESET_ACTORS_K(k, pool, n, a, b) \
    do { for (k = 0; k < (n); k++) { func_001492A0(pool[k], 0, a, b); \
        func_00149590(pool[k], g_00425E00, g_00425E30, g_00425E60); IN_USE(pool[k], 0x20C) = 0; } } while (0)
#define COMMA ,
#define RESET_ACTORS(pool, n, a, b) do { int i_; RESET_ACTORS_K(i_, pool, n, a, b); } while (0)

/* Resets a pool of objects. */
#define RESET_OBJECTS_K(k, pool, n) \
    do { for (k = 0; k < (n); k++) { func_0014F8B0((unsigned int *)(pool[k]), 0); IN_USE(pool[k], 0x168) = 0; } } while (0)
#define RESET_OBJECTS(pool, n) do { int i_; RESET_OBJECTS_K(i_, pool, n); } while (0)

/* 0x001BE1A0, 0x348 bytes, matching. Resets every pool (all free). */
void func_001BE1A0(void)
{
    int k;

    RESET_ACTORS_K(k, g_006CC5D0, 0xC, 0x67, 0x2E);
    for (k = 0; k < 0x2D; k++) {
        func_001493B0(g_006C6630[k], 0, 0, 0x4F, 0x2F, 0x2E);
        func_00149590(g_006C6630[k], g_00425E00, g_00425E30, g_00425E60);
        IN_USE(g_006C6630[k], 0x20C) = 0;
    }
    for (k = 0; k < 4; k++) {
        func_001492A0(g_006C5DB0[k], 0, 10, 8);
        func_00148AB0(g_006C5DB0[k], 10);
        IN_USE(g_006C5DB0[k], 0x20C) = 0;
    }
    RESET_ACTORS_K(k, g_006AE040, 2, 0x67, 0x2E);
    RESET_OBJECTS_K(k, g_006B2E80, 0xB7);
    RESET_ACTORS_K(k, g_006AFB80, 0x18, 0x14, 8);
    RESET_OBJECTS(g_006AC940, 0x10);
    RESET_ACTORS_K(k, g_006AB840, 8, 0x14, 8);
    RESET_OBJECTS(g_006AE480, 0x10);
}

/* The first free actor (bit 0 of +0x20C clear) or object (bit 0 of +0x168) of a pool. */

#define FIRST_FREE(pool, n, off) \
    do { u8 *p_ = pool[0]; int i_; \
         for (i_ = 0; i_ < (n); i_++, p_ += sizeof(pool[0])) \
             if (!((MmBits8 *)(p_ + (off)))->f0) return p_; \
         return 0; } while (0)

/* 0x001BE4F0, 0x44 bytes, matching. */
u8 *func_001BE4F0(void)
{
    FIRST_FREE(g_006CC5D0, 0xC, 0x20C);
}

/* 0x001BE540, 0x44 bytes, matching. */
u8 *func_001BE540(void)
{
    FIRST_FREE(g_006C6630, 0x2D, 0x20C);
}

/* 0x001BE590, 0x44 bytes, matching. */
u8 *func_001BE590(void)
{
    FIRST_FREE(g_006AE040, 2, 0x20C);
}

/* 0x001BE5E0, 0x44 bytes, matching. */
u8 *func_001BE5E0(void)
{
    FIRST_FREE(g_006B2E80, 0xB7, 0x168);
}

/* 0x001BE630, 0x44 bytes, matching. */
u8 *func_001BE630(void)
{
    FIRST_FREE(g_006AFB80, 0x18, 0x20C);
}

/* 0x001BE680, 0x44 bytes, matching. */
u8 *func_001BE680(void)
{
    FIRST_FREE(g_006AC940, 0x10, 0x168);
}

/* 0x001BE6D0, 0x44 bytes, matching. */
u8 *func_001BE6D0(void)
{
    FIRST_FREE(g_006AB840, 8, 0x20C);
}

/* 0x001BE720, 0x44 bytes, matching. */
u8 *func_001BE720(void)
{
    FIRST_FREE(g_006AE480, 0x10, 0x168);
}

/* 0x001BE770, 0x44 bytes, matching. */
u8 *func_001BE770(void)
{
    FIRST_FREE(g_006C5DB0, 4, 0x20C);
}

/* 0x001BE7C0, 0xA8 bytes, matching. A fog alpha for distance `d` with far plane `far` (0-255, 10% more
 * than linear). */
float func_001BE7C0(float d, float far)
{
    float a;

    d = 0.0f > d ? 0.0f : d;
    a = 128.0f * g_0045CDA8 / (far - g_0045CDA4);
    a = a * d;
    a = 255.0f - a;
    a *= 1.1f;
    a = 255.0f > a ? a : 255.0f;
    return 0.0f > a ? 0.0f : a;
}

/* 0x001BE870, 0x18 bytes, matching. */
u16 func_001BE870(int k)
{
    return g_00406C50[k].entry;
}

/* 0x001BE890, 0x18 bytes, matching. */
u16 func_001BE890(int k)
{
    return g_00406C50[k].entry2;
}

/* 0x001BE8B0, 0x18 bytes, matching. */
u32 func_001BE8B0(int k)
{
    return g_00406C50[k].size;
}

/* 0x001BE8D0, 0x18 bytes, matching. */
u32 func_001BE8D0(int k)
{
    return g_00406C50[k].size2;
}

/* 0x001BE8F0, 0x18 bytes, matching. */
u32 func_001BE8F0(int k)
{
    return g_00406C50[k].kept;
}

/* 0x001BE910, 0x18 bytes, matching. */
u32 func_001BE910(int k)
{
    return g_00406C50[k].motions;
}

/* 0x001BE930, 0x18 bytes, matching. */
u32 func_001BE930(int k)
{
    return g_00406C50[k].extra;
}

/* 0x001BE950, 0x14 bytes, matching. */
ObjectDesc *func_001BE950(int k)
{
    return &g_00407050[k];
}

/* 0x001BE970, 0x18 bytes, matching. */
u32 func_001BE970(int k)
{
    return g_00407050[k].kept;
}

/* 0x001BE990, 0x20 bytes, matching. */
u16 func_001BE990(int k)
{
    return g_00407DB0[k].a;
}

/* 0x001BE9B0, 0x20 bytes, matching. */
u16 func_001BE9B0(int k)
{
    return g_00407DB0[k].b;
}

/* 0x001BE9D0, 0x20 bytes, matching. */
u8 func_001BE9D0(int k)
{
    return g_00407DB0[k].c[0];
}

/* 0x001BE9F0, 0x20 bytes, matching. */
u8 func_001BE9F0(int k)
{
    return g_00407DB0[k].c[1];
}

/* 0x001BEA10, 0x20 bytes, matching. */
u8 func_001BEA10(int k)
{
    return g_00407DB0[k].c[2];
}

/* 0x001BEA30, 0x20 bytes, matching. */
u8 func_001BEA30(int k)
{
    return g_00407DB0[k].c[3];
}

/* 0x001BEA50, 0x20 bytes, matching. */
u8 func_001BEA50(int k)
{
    return g_00407DB0[k].c[4];
}

/* 0x001BEA70, 0x20 bytes, matching. */
u8 func_001BEA70(int k)
{
    return g_00407DB0[k].c[5];
}

/* 0x001BEA90, 0x20 bytes, matching. */
u8 func_001BEA90(int k)
{
    return g_00407DB0[k].c[6];
}
