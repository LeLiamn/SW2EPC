/*
 * field.c - the strategic map of the conquest mode (original source file Field.c: its name is
 * passed to the file loader at 0x0018C490). Written so far: simple functions from 0x0018C490.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * A map object is 0x5C8 bytes (one at 0x005BD750, five in mode 2): +0x10 the index of each
 * province by id, +0x50 its province records (0x88 bytes each, +0x54 their count, +0x55 the
 * named ones, +0xF9 the gates?), +0x58 / +0x60 / +0x68 three more tables (count, data).
 */

#define SW2E_FILE_FIELD_C
#ifndef SW2E_PC
#define SW2E_OWN_PROTO_func_0027DE50   /* the original callers here pass bytes */
#endif
#include "sw2e_mem.h"
#include "sw2e_asm.h"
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

float fabsf(float x);
#ifndef SW2E_PC
int func_0027DE50(u8 layer, u8 *a, u8 *b, u8 how);
#endif

#pragma opt_unroll_loops on

extern u8 g_005BD750[5][0x5C8];          /* the map objects */
#ifdef SW2E_PC
extern ps2ptr g_0045D2F0_a;                   /* (small data) the current map */
#define g_0045D2F0 ((u8 *)PS2_PTR(g_0045D2F0_a))
#define g_0045D2F0_SET(v) (g_0045D2F0_a = PS2_ADDR(v))
#else
extern u8 *g_0045D2F0;
#define g_0045D2F0_a (*(ps2ptr *)&g_0045D2F0)
#define g_0045D2F0_SET(v) (g_0045D2F0 = (v))
#endif
extern const char g_004251D0[];          /* "Field.c" */
extern u32 g_00424F20[];                 /* the map files by map number */
extern u32 g_00424FA0[];                 /* the same from map 0x20 (= g_00424F20 + 0x80) */
extern u32 g_00424F30[];                 /* the map files by scenario map */
extern u8 g_00669D60[];                  /* the settings */
extern u32 g_00669F60[4];                /* (settings) +0: the battle flags */
extern u32 g_00669DB8[4];                /* (settings) +0: the game mode */
extern u32 g_00669DC0[2];                /* (settings) +0: the scenario */
extern u32 g_00669DD4[5];                /* (settings) the five maps of mode 2 */
extern u32 g_00669F98[];                 /* (settings) +0: a counter (reached with lui) */
extern int g_00669F6C[4];                /* (settings) +0: the game mode (1: ?) */
#ifdef SW2E_PC
extern ps2ptr g_005BA694_a;                   /* the scenario table's entries (100 bytes each) */
#define g_005BA694 ((u8 *)PS2_PTR(g_005BA694_a))
#define g_005BA694_SET(v) (g_005BA694_a = PS2_ADDR(v))
#else
extern u8 *g_005BA694[];  /* (reached with lui) */
#define g_005BA694 (g_005BA694[0])
#define g_005BA694_a (*(ps2ptr *)&g_005BA694)
#define g_005BA694_SET(v) (g_005BA694 = (v))
#endif

#ifndef SW2E_PC
/* A province: its file record, its gate links (0x10 bytes each), its steps to the neighbours. */
typedef struct {
    u8 pad0[4];
    u16 cell;                /* +4 its cell (x, z) */
    u16 point;               /* +6 */
    u8 pad8[0x1D - 8];
    u8 n_gates;              /* +0x1D its gates */
    u16 first_gate;          /* +0x1E the first one's row in the gate table */
} ProvRec;

typedef struct {
    ProvRec *rec;
    u8 *links;               /* +4 */
    u8 pad8[0x10];
    u8 open[8];              /* +0x18 the flags of its links */
    u8 steps[0xB][8];        /* +0x20 the shortest steps to each neighbour's gates */
    u8 pad78[0x10];
} Prov;

/* The map seen through its members, as the original reaches it. */
typedef struct {
    u8 pad[4];
    u8 **cells;              /* +4 the province entries by cell (32 x 32) */
    u8 pad8[8];
    struct { u8 prov, owner, x, z; } named[16];  /* +0x10 the named provinces */
    u8 *list;                /* +0x50 the province entries (0x88 bytes each) */
    u8 n, n_named;           /* +0x54 */
    u8 flags;                /* +0x56 */
    u8 b57;
    u8 pad58[4];
    u8 *links;               /* +0x5C the gate links (0x10 bytes each) */
    u8 pad60[0xF4 - 0x60];
    u8 *gate_table;          /* +0xF4 a row of 0x80 bytes per gate */
    u8 padF8;
    u8 n_links;              /* +0xF9 */
    u8 padFA[0x10A - 0xFA];
    u8 n_gates;              /* +0x10A */
    u8 pad10B;
    u8 *gates;               /* +0x10C (12 bytes each) */
} MapCellsV;
#endif

void func_0018CAB0(u8 *map, u32 *data, u32 size);
void func_0018CDA0(u8 *map);
void func_0018E210(u8 *map, int m);
void func_0018E870(void);

/* 0x0018C490, 0x70 bytes, matching. Loads map file `entry` into map object `map`. */
void func_0018C490(u8 *map, int entry)
{
    u32 *d = func_001026D0(1, entry, 0, 1, 0, 0, g_004251D0, 0x136);

    func_0018CAB0(map, d, func_00102680(1, entry));
}

/* 0x0018C500, 0x230 bytes, matching. Loads the map for the game: an event's map (func_0032F090, entry
 * 0xB46 + n), the five maps of mode 2, or the scenario's (mode 3: scenario 0x55). */
void func_0018C500(void)
{
    int ev = -1;
    u32 k;
    u8 *map;
    int s;

    if (func_0032E7B0() != 0)
        ev = func_0032F090(func_0032F780());
    map = g_005BD750[0];
#ifndef SW2E_PC
    *(int *)&g_0045D2F0 = (int)map;
#else
    g_0045D2F0_SET(map);
#endif
    if (ev != -1) {
        func_0018C490(map, ev + 0xB46);
        func_0018E210(map, (g_00669DB8[0] != 2 ? g_00669DD4[0] : g_00669DD4[(int)g_00669F98[0] % 5]));
        return;
    }
    if (g_00669DB8[0] == 2) {
        u8 *p = g_00669D60;

        for (k = 0; k < 5; k++, map += 0x5C8, p += 4) {
#ifndef SW2E_PC
            func_0018C490(map, g_00424FA0[*(u32 *)(p + 0x74) - 0x20]);
#else
            func_0018C490(map, g_00424F20[*(u32 *)(p + 0x74)]);
#endif
            func_0018E210(map, *(u32 *)(p + 0x74));
        }
    } else {
        s = g_00669DB8[0] == 2 ? (int)((u32 *)(g_00669D60 + 0x60))[(int)g_00669F98[0] % 5] : (int)((u32 *)(g_00669D60 + 0x60))[0];
        if (g_00669DB8[0] == 2)
            s = 0x54;
        else if (g_00669DB8[0] == 3)
            s = 0x55;
#ifndef SW2E_PC
        map = (u8 *)*(int *)&g_0045D2F0;
#else
        map = g_0045D2F0;
#endif
        func_0018C490(map, g_00424F30[U16(g_005BA694 + s * 100, 2)]);
        func_0018E210(map, (g_00669DB8[0] != 2 ? g_00669DD4[0] : g_00669DD4[(int)g_00669F98[0] % 5]));
    }
    func_0018E870();
}

/* 0x0018C730, 0x74 bytes, matching. Frees the map(s). */
void func_0018C730(void)
{
    if (g_00669DB8[0] == 2) {
        u32 k;
        u8 *map = g_005BD750[0];

        for (k = 0; k < 5; k++, map += 0x5C8)
            func_0018CDA0(map);
    } else {
        func_0018CDA0(g_0045D2F0);
    }
    g_0045D2F0_SET(0);
}

/* 0x0018C7B0, 0xBC bytes, matching. Splits a pack (a count, then offsets) of `size` bytes into a table of
 * (address, size) pairs (*out); returns the count. */
u32 func_0018C7B0(u32 **out, u32 *pack, int size)
{
    u32 *t = (u32 *)(func_00102D30(pack[0] << 3)), i;

    size = size - pack[1];
    for (i = 0; i < pack[0]; i++) {
        t[i * 2] = (u32)PS2_ADDR(pack) + pack[1 + i];
        if (i != 0) {
            u32 d = t[i * 2] - t[i * 2 - 2];

            t[i * 2 - 1] = d;
            size = size - d;
        }
    }
    if (i != 0)
        t[i * 2 - 1] = size;
    *out = t;
    return pack[0];
}

#pragma push
#pragma opt_propagation off
/* 0x0018C870, 0x1DC bytes, matching. Sets the provinces up from their 0x40-byte records (`blk`: data,
 * size): one 0x88-byte entry each (the record, its value, its 8 flag bytes, its link in table
 * +0x5C); named provinces (+8) indexed at +0x10; gates (flag 1 of the 4 bytes) counted at
 * +0xF9; in mode 1 the values come from func_002EFB00(4). */
static void func_0018C870(u8 *map, u32 *blk)
{
#ifndef SW2E_PC
    struct {
        u8 pad0[0x10];
        u8 named[0x40];
        u8 *list;
        u8 n, n_named, pad56[6];
        u8 *links;
        u8 pad60[0x99];
        u8 gates;
    } *m = (void *)map;
    struct {
        u8 *rec;
        u8 *link;
        u8 pad8[8];
        u32 val;
        u8 b14[4];
        u8 flags[8];
    } *e;
    u8 *d;
    u8 i;
    int k;

    d = (u8 *)blk[0];
    m->n = (u8)(blk[1] >> 6);
    m->n_named = 0;
    m->gates = 0;
    {
        u32 n = m->n * 0x88;

        m->list = func_00102D30(n);
        func_00118850(m->list, n);
    }
    i = 0;
    if (m->n > 0) {
        do {
            e = (void *)(m->list + i * 0x88);
            e->rec = d + i * 0x40;
            e->val = *(u32 *)(d + i * 0x40);
            func_00118AC0((unsigned int *)e->flags, e->rec + 0x10, 8);
            func_00118850(e->b14, 3);
            e->link = m->links + *(u16 *)(e->rec + 0x1E) * 0x10;
            if (e->rec[8] != 0xFF) {
                m->named[e->rec[8] * 4] = i;
                m->n_named += 1;
            }
            for (k = 0; k < 4; k++) {
                if (e->flags[k] & 1)
                    m->gates += 1;
            }
            i++;
        } while (i < m->n);
    }
    if (g_00669F6C[0] == 1) {
        u8 *s = (u8 *)func_002EFB00(4);

        i = 0;
        if (m->n > 0) {
            do {
                func_00118AC0((unsigned int *)(m->list + i * 0x88 + 0x10), s, 0x10);
                i++;
                s += 0x10;
            } while (i < m->n);
        }
    }
#else
    u8 *d = (u8 *)PS2_PTR(blk[0]);
    u32 n, i;

    U8(map, 0x54) = (u8)(blk[1] >> 6);
    U8(map, 0x55) = 0;
    U8(map, 0xF9) = 0;
    n = U8(map, 0x54) * 0x88;
    PTR_SET(map, 0x50, func_00102D30(n));
    func_00118850(PTR(map, 0x50), n);
    for (i = 0; i < U8(map, 0x54); i = (i + 1) & 0xFF) {
        u8 *r = d + i * 0x40;
        u8 *e = PTR(map, 0x50) + i * 0x88;
        int k;

        PTR_SET(e, 0, r);
        U32(e, 0x10) = U32(r, 0);
        func_00118AC0((unsigned int *)(e + 0x18), PTR(e, 0) + 0x10, 8);
        func_00118850(e + 0x14, 3);
        PTR_SET(e, 4, PTR(map, 0x5C) + U16(PTR(e, 0), 0x1E) * 0x10);
        if (U8(PTR(e, 0), 8) != 0xFF) {
            U8(map, U8(PTR(e, 0), 8) * 4 + 0x10) = (u8)i;
            U8(map, 0x55) += 1;
        }
        for (k = 0; k < 4; k++) {
            if (U8(e, 0x18 + k) & 1)
                U8(map, 0xF9) += 1;
        }
    }
    if (g_00669F6C[0] == 1) {
        u8 *s = (u8 *)PS2_PTR(func_002EFB00(4));

        for (i = 0; i < U8(map, 0x54); i = (i + 1) & 0xFF, s += 0x10)
            func_00118AC0((unsigned int *)(PTR(map, 0x50) + i * 0x88 + 0x10), s, 0x10);
    }
#endif
}
#pragma pop

/* 0x0018CA50, 0x18 bytes, matching. Table +0x58 (16-byte entries): count and data from `blk`. */
static void func_0018CA50(u8 *map, u32 *blk)
{
    U32(map, 0x58) = blk[1] >> 4;
    U32(map, 0x5C) = blk[0];
}

/* 0x0018CA70, 0x18 bytes, matching. Table +0x60 (16-byte entries). */
static void func_0018CA70(u8 *map, u32 *blk)
{
    U32(map, 0x60) = blk[1] >> 4;
    U32(map, 0x64) = blk[0];
}

/* 0x0018CA90, 0x18 bytes, matching. Table +0x68 (8-byte entries). */
static void func_0018CA90(u8 *map, u32 *blk)
{
    U32(map, 0x68) = blk[1] >> 3;
    U32(map, 0x6C) = blk[0];
}

void func_0018D100(u8 *map);
void func_0018D140(u8 *map);
void func_0018D460(u8 *map);
void func_0018D9B0(u8 *map);
void func_00214FC0(u8 *map);

/* A cell (x, z), copied as one halfword. */
typedef union { u16 xz; u8 b[2]; } CellXZ;
typedef struct {             /* a province's file record */
    u8 pad0[4];
    CellXZ cell, first;      /* +4, +6 */
    u8 pad8;
    u8 part;                 /* +9 */
} FieldRec;
typedef struct {             /* a province entry (0x88 bytes) */
    SW2E_PFIELD(FieldRec *) rec;
    u8 pad4[0x14];
    u8 open[8];              /* +0x18 per direction: the sides that may take it */
    u8 pad20[0x68];
} FieldProv;
typedef struct {             /* a part of the map (0x10 bytes) */
    int used;
    signed char x, z;        /* +4 its place, in 5000-unit cells */
    u8 no;                   /* +6 */
    u8 pad7;
    float px, pz;            /* +8 */
} FieldPart;
typedef struct {             /* the map object, as far as it is needed here */
    SW2E_PFIELD(u32 *) file;
    SW2E_PFIELD(ps2ptr *) grid;      /* +4 */
    SW2E_PFIELD(u16 *) dist[2];      /* +8 */
    u8 pad10[0x40];
    SW2E_PFIELD(FieldProv *) prov;   /* +0x50 */
    u8 n, n_named, flags, b57;       /* +0x54 */
    u8 pad58[0x18];
    FieldPart part[3];               /* +0x70 */
    u8 owned[0x50];                  /* +0xA0 */
    u8 padF0[4];
    SW2E_PFIELD(u8 *) gate_table;    /* +0xF4 */
    u8 n_parts;                      /* +0xF8 */
} FieldMap;
typedef enum { ROW_NONE = -1, ROW_0, ROW_1, ROW_END } StepRow;
static inline FieldProv *prov_no(FieldMap *m, u8 i) { return &SW2E_PGET(FieldProv *, m->prov)[i]; }
static inline FieldPart *part_no(FieldMap *m, u8 i) { return &m->part[i]; }
/* The province at a cell (0 outside the map). */
static inline FieldProv *grid_at(FieldMap *m, u8 *cell)
{
    if (cell == 0 || !((int)cell[0] >= 0 && (int)cell[0] < 0x20) || !((int)cell[1] >= 0 && (int)cell[1] < 0x20))
        return 0;
    return (FieldProv *)PS2_PTR(SW2E_PGET(ps2ptr *, m->grid)[cell[0] + cell[1] * 0x20]);
}


/* 0x0018CAB0, 0x2E8 bytes, matching. Opens map file `d` (`size` bytes) into `map`: its four tables (the
 * provinces last), the province tables (+8, +0xC: n x n), a 0x14000-byte work area (+0xF4),
 * the up to three map parts (+0x70: their offsets in 5000-unit cells, from the first province
 * of each), the 32 x 32 grid of provinces by cell (+4), then the map's other parts. */
void func_0018CAB0(u8 *map, u32 *d, u32 size)
{
    FieldMap *m = (FieldMap *)map;
    u32 *t;
    CellXZ a, b, c;
    int h, n2;
    StepRow k;
    u8 i;

    SW2E_PSET(m->file, d);
    h = func_00103000(0);
    func_0018C7B0(&t, d, size);
    h = func_00103000(h);
    func_0018CA50(map, t + 2);
    func_0018CA90(map, t + 6);
    func_0018CA70(map, t + 4);
    func_0018C870(map, t);
    h = func_00103000(h);
    func_00102EC0((unsigned char *)(t));
    func_00103000(h);
    n2 = m->n * m->n;
    m->flags = 0;
    func_00118850(m->owned, 0x50);
    SW2E_PSET(m->dist[0], (u16 *)func_00102D30(n2 * 4));
    SW2E_PSET(m->gate_table, func_00102D30(0x14000));
    for (k = ROW_1; k < ROW_END; k++)
        SW2E_PSET(m->dist[k], SW2E_PGET(u16 *, m->dist[0]) + n2 * k);
    func_0018D100(map);
    func_00118850((u8 *)m->part, 0x30);
    for (i = 0; i < m->n; i++) {
        FieldRec *r = SW2E_PGET(FieldRec *, prov_no(m, i)->rec);
        int p = r->part;

        a.xz = r->cell.xz;
        b.xz = r->first.xz;
        if (m->part[p].used == 0) {
            m->part[p].x = a.b[0] - b.b[0];
            m->part[p].z = a.b[1] - b.b[1];
            m->part[p].used = 1;
        }
    }
    SW2E_PSET(m->grid, (ps2ptr *)func_00102D30(0x1000));
    func_00118850((u8 *)SW2E_PGET(ps2ptr *, m->grid), 0x1000);
    for (i = 0; i < m->n; i++) {
        FieldProv *e = prov_no(m, i);

        c.xz = SW2E_PGET(FieldRec *, e->rec)->cell.xz;
        SW2E_PGET(ps2ptr *, m->grid)[c.b[0] + c.b[1] * 0x20] = PS2_ADDR(e);
    }
    for (i = 0; i < 3; i++) {
        FieldPart *p = part_no(m, i);

        if (p->used == 0)
            break;
        p->px = (float)(p->x * 5000);
        p->pz = (float)(p->z * 5000);
        p->no = i;
    }
    m->n_parts = i;
    func_0018D9B0(map);
    func_0022B950(map);
    func_00214FC0(map);
    func_0034FDF0(map);
    func_003535B0(map);
}

/* 0x0018CDA0, 0x60 bytes, matching. Frees a map's tables and file. */
void func_0018CDA0(u8 *map)
{
    func_0018D140(map);
    func_00102EC0(PS2_LOADP(u8 *, (map + 8)));
    PS2_STOREP(u8 *, (map + 8), 0);
    func_00102EC0(PS2_LOADP(u8 *, (map + 0xF4)));
    PS2_STOREP(u8 *, (map + 0xF4), 0);
    func_00102EC0(PS2_LOADP(u8 *, (map + 4)));
    PS2_STOREP(u8 *, (map + 4), 0);
    func_00102EC0(PS2_LOADP(u8 *, (map + 0x50)));
    PS2_STOREP(u8 *, (map + 0x50), 0);
    func_00102EC0(PS2_LOADP(u8 *, (map + 0)));
    PS2_STOREP(u8 *, (map + 0), 0);
}

/* 0x0018CE00, 0x204 bytes. Saves the map's provinces: the named ones' owners (+0x17 from the
 * index table's second byte) are set first, then each province's 16 bytes (+0x10) are copied to
 * `p`; returns the end. */
u8 *func_0018CE00(u8 *p)
{
#ifndef SW2E_PC
    MapCellsV *m = (void *)g_0045D2F0;
    u32 n, i;

    n = m->n_named;
    for (i = 0; i < n; i++)
        (m->list + m->named[i].prov * 0x88)[0x17] = m->named[i].owner;
    n = m->n;
    for (i = 0; i < n; i++) {
        func_00118AC0((unsigned int *)p, m->list + i * 0x88 + 0x10, 0x10);
        p += 0x10;
    }
#else
    u8 *m = g_0045D2F0;
    u32 n = U8(g_0045D2F0, 0x55), i;

    for (i = 0; i < n; i++)
        U8(PTR(g_0045D2F0, 0x50) + U8(g_0045D2F0, 0x10 + i * 4) * 0x88, 0x17)
            = U8(g_0045D2F0, 0x11 + i * 4);
    n = U8(g_0045D2F0, 0x54);
    for (i = 0; i < n; i++, p += 0x10)
        func_00118AC0((unsigned int *)(p), PTR(m, 0x50) + i * 0x88 + 0x10, 0x10);
#endif
    return p;
}

/* 0x0018D010, 0x88 bytes. A key's hash: the sum of the first two words, minus (one less than)
 * the second's, xored with 0x1895F7C2 for flag 1. */
u32 func_0018D010(u32 *k)
{
    unsigned long long a = *(unsigned long long *)PS2_PTR(k[0]);
    unsigned long long b = *(unsigned long long *)PS2_PTR(k[1]);
    u32 h = 0;

    h += (int)(a >> 32);
    h += (int)(a & 0xFFFFFFFF);
    h += ~(int)(b >> 32);
    h += ~(int)(b & 0xFFFFFFFF);
    if (k[2] & 1)
        h ^= 0x1895F7C2;
    return h;
}

/* 0x0018D0A0, 0x60 bytes, matching. Whether two keys are the same. */
int func_0018D0A0(u32 *a, u32 *b)
{
    if (*(unsigned long long *)PS2_PTR(a[0]) != *(unsigned long long *)PS2_PTR(b[0]))
        return 0;
    if (*(unsigned long long *)PS2_PTR(a[1]) != *(unsigned long long *)PS2_PTR(b[1]))
        return 0;
    return ((a[2] ^ b[2]) & 1) == 0;
}

/* 0x0018D100, 0x40 bytes, matching. Allocates the map's two work tables (+0x100, +0x104). */
void func_0018D100(u8 *map)
{
    PTR_SET(map, 0x100, func_00102D30(0x800));
    PTR_SET(map, 0x104, func_00102D30(0x57));
    func_0018D460(map);
}

/* 0x0018D140, 0x38 bytes, matching. Frees them. */
void func_0018D140(u8 *map)
{
    func_00102EC0(PS2_LOADP(u8 *, (map + 0x100)));
    PS2_STOREP(u8 *, (map + 0x100), 0);
    func_00102EC0(PS2_LOADP(u8 *, (map + 0x104)));
    PS2_STOREP(u8 *, (map + 0x104), 0);
}

void func_0018DA60(u8 *map, u8 *e, int side);

/* 0x0018D460, 0x98 bytes, matching. Resets the map's route cache: 64 entries of 0x20 bytes (+0x100) in a
 * list from +0x108 (head 0, tail 0x3F; +0xD the next one, +4 the link pointing at it), 0x57
 * hash buckets (+0x104) empty. */
void func_0018D460(u8 *map)
{
    u8 k;
    u8 *q;
    u8 n;
    u8 *e;
#ifndef SW2E_PC
    struct { u8 pad[0x100]; u8 *cache; u8 *buckets; u8 head, tail; } *m = (void *)map;

    func_00118850(m->cache, 0x800);
    func_001185E0(m->buckets, 0x57, 0xFF);
    m->head = 0;
    m->tail = 0x3F;
    e = m->cache;
    *(u8 **)(e + 4) = &m->head;
#else
    func_00118850(PTR(map, 0x100), 0x800);
    func_001185E0(PTR(map, 0x104), 0x57, 0xFF);
    U8(map, 0x108) = 0;
    U8(map, 0x109) = 0x3F;
    e = PTR(map, 0x100);
    PTR_SET(e, 4, map + 0x108);
#endif
    for (k = 1, n = 0x40; --n > 0; e = q) {
        q = e + 0x20;
        U8(e, 0xD) = k;
        k++;
        PTR_SET(q, 4, e + 0xD);
    }
    U8(e, 0xD) = 0xFF;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* 0x0018D9B0, 0xA4 bytes, matching. Builds both sides' data (func_0018DA60) for every province. */
void func_0018D9B0(u8 *map)
{
    u32 i;
    int s;

    i = 0;
    if (U8(map, 0x54) > 0) {
        do {
            for (s = 0; s < 2; s++)
                func_0018DA60(map, PTR(map, 0x50) + (u8)i * 0x88, s);
            i = (u8)(i + 1);
        } while ((int)i < U8(map, 0x54));
    }
}
#pragma pop

extern short g_004251E0[];               /* the route cost added per link kind */
extern u32 g_0042A2C0[];                 /* the first step per link kind */
extern u8 g_00446310[0x14];              /* mode 2: the maps that have gates */
extern u8 g_00446330[0x14];              /* their gate counts */
extern u8 *g_00414180[0x14];             /* their gate tables (12 bytes each) */
extern u8 g_00445AA0[0x27];              /* the other maps' gate counts */
extern u8 *g_004140B0[0x27];             /* their gate tables */

/* A route table entry: the cost of the way (0xFFF none) and its first step. */
typedef struct {
    u16 cost : 12;
    u16 step : 4;
} RouteEnt;

/* 0x0018E060, 0x1A8 bytes. Relaxes both sides' route tables (+8, +0xC: n x n entries of a
 * 12-bit cost, 0xFFF none, and a 4-bit first step) through the link from province `from` to
 * `via` of kind `kind` (its cost g_004251E0, its first step g_0042A2C0). */
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
static void func_0018E060(u8 *map, u32 from, u32 via, int kind)
{
#ifndef SW2E_PC
    struct { u8 pad[8]; RouteEnt *tab[2]; u8 pad2[0x54 - 0x10]; u8 n; } *m = (void *)map;
#define ROUTE_TAB(k) m->tab[k]
#define ROUTE_N m->n
#else
#define ROUTE_TAB(k) ((RouteEnt *)PTR(map, 8 + (k) * 4))
#define ROUTE_N U8(map, 0x54)
#endif
    u16 add = g_004251E0[kind];
    int side;
    u32 step0 = g_0042A2C0[kind];
    u8 i;
    u8 j;
    RouteEnt *t;
    RouteEnt *e;
    u16 c;
    RouteEnt *row;
    RouteEnt *rv;
    u16 step;
    u16 d;
    u16 cur;

    for (side = 0; side < 2; side++) {
        row = ROUTE_TAB(side);
        rv = row + (u8)via * ROUTE_N;
        i = 0;
        if (ROUTE_N > 0) {
            do {
                e = row + (u8)from;
                c = e->cost;
                step = (u8)from == i ? step0 : e->step;
                if (0xFFF != c) {
                    j = 0;
                    if (ROUTE_N > 0) {
                        do {
                            t = &*(row + (j));
                            cur = t->cost;
                            d = rv[j].cost;
                            if (d != 0xFFF) {
                                d = d + (c + add);
                                if (d < cur) {
                                    t->cost = d;
                                    t->step = step;
                                }
                            }
                            j++;
                        } while (j < ROUTE_N);
                    }
                }
                row += ROUTE_N;
                i++;
            } while (i < ROUTE_N);
        }
    }
}
#pragma pop

/* 0x0018E210, 0x13C bytes, matching. The map's gates (+0x10A their count, +0x10C their table) for map
 * `m` (in mode 2 found by (m - 0x20) % 0x46). */
static inline u8 gate_count2(int k) { return k < 0x14 ? g_00446330[k] : 0; }
static inline u8 *gate_table2(int k) { return k < 0x14 ? g_00414180[k] : 0; }
static inline u8 gate_count(int m) { return m < 0x27 ? g_00445AA0[m] : 0; }
static inline u8 *gate_table(int m) { return m < 0x27 ? g_004140B0[m] : 0; }
void func_0018E210(u8 *map, int m)
{
    if (g_00669DB8[0] == 2) {
        int k;

        for (k = 0; k < 0x14; k++) {
            if ((m - 0x20) % 0x46 == g_00446310[k])
                break;
        }
        if (k >= 0 && k < 0x14) {
            U8(map, 0x10A) = gate_count2(k);
            PTR_SET(map, 0x10C, gate_table2(k));
        } else {
            U8(map, 0x10A) = 0;
            PTR_SET(map, 0x10C, 0);
        }
    } else if (m >= 0 && m < 0x27) {
        U8(map, 0x10A) = gate_count(m);
        PTR_SET(map, 0x10C, gate_table(m));
    } else {
        U8(map, 0x10A) = 0;
        PTR_SET(map, 0x10C, 0);
    }
}

/* The map's gates (+0x10C, +0x10A of them): 12 bytes each, +8 / +9 their cell, +10 flags (1 the
 * direction, 0x20 shown, 0x40 a door, 0x80 open when blocked), +0xB their owner (-1 none).
 * Their open states are kept as bits in both players' records. */
extern u8 g_0073DC98[], g_0073DF28[];
extern u8 g_0073DA20[];
extern int g_00424EF0[], g_00424F10[];   /* cell steps by direction (x, z) */

int func_0018F730(u8 *map, u8 *cell, int dir, int a);
int func_0018EC60(u8 *g);
int func_0018ED40(u8 *g);
int func_0018ECA0(u8 *g);

/* The map's province entry at `cell` (0 outside the map). */
static inline u8 *province_at(u8 *map, u8 *cell)
{
    if (cell == 0 || !((int)cell[0] >= 0 && (int)cell[0] < 0x20) || !((int)cell[1] >= 0 && (int)cell[1] < 0x20))
        return 0;
    return PS2_LOADP(u8 *, (PTR(map, 4) + (cell[0] + cell[1] * 0x20) * 4));
}

#ifndef SW2E_PC
static inline u8 *province_at_v(MapCellsV *map, u8 *cell)
{
    u8 x = cell[0];
    if (cell == 0 || !((int)x >= 0 && (int)x < 0x20) || !((int)cell[1] >= 0 && (int)cell[1] < 0x20))
        return 0;
    return map->cells[x + cell[1] * 0x20];
}

/* The same without the byte copy (the original has both forms). */
static inline u8 *province_at_m(MapCellsV *map, u8 *cell)
{
    if (cell == 0 || !((int)cell[0] >= 0 && (int)cell[0] < 0x20) || !((int)cell[1] >= 0 && (int)cell[1] < 0x20))
        return 0;
    return map->cells[cell[0] + cell[1] * 0x20];
}
#else
/* (the port reaches the members by offset: they hold PS2 addresses) */
#define province_at_m province_at
#endif

/* Sets (or clears) gate `k`'s open bit for both players. */
static inline void gate_bit(u32 k, int on)
{
    u8 b = 1 << (k & 7);

    if (on) {
        g_0073DC98[k >> 3] |= b;
        g_0073DF28[k >> 3] |= b;
    } else {
        g_0073DC98[k >> 3] &= ~b;
        g_0073DF28[k >> 3] &= ~b;
    }
}

/* Whether gate `k`'s doors have to move for the state `r` (the first player's bit differs). */
static inline int gate_moves(int k, int r)
{
    return ((g_0073DA20 + (k >> 3))[0x278] & (u8)(1 << k % 8)) ? (r != 0) ^ 1 : r;
}

/* Sets (or clears) gate `k`'s open bit for both players. */
static inline void gate_bit_i(int k, int on)
{
    if (on) {
        (g_0073DA20 + (k >> 3))[0x278] |= (u8)(1 << k % 8);
        (g_0073DA20 + (k >> 3))[0x508] |= (u8)(1 << k % 8);
    } else {
        (g_0073DA20 + (k >> 3))[0x278] &= (u8)~(u8)(1 << k % 8);
        (g_0073DA20 + (k >> 3))[0x508] &= (u8)~(u8)(1 << k % 8);
    }
}

/* 0x0018E6C0, 0x1B0 bytes, matching. Opens (`open`) or closes the free doors (flags 0x60): their
 * province blocked (0x1000000) or back to its file state; their bits. */
void func_0018E6C0(int open)
{
#ifndef SW2E_PC
    MapCellsV *m = (void *)g_0045D2F0;
    u32 n = m->n_gates;
#else
    u8 *m = g_0045D2F0;
    u32 n = U8(m, 0x10A);
#endif
    int k;
    u8 c[2];
    u8 *g, *e;

    for (k = 0; k < n; k++) {
#ifndef SW2E_PC
        g = m->gates + k * 0xC;
#else
        g = PTR(m, 0x10C) + k * 0xC;
#endif
        if (U8(g, 0xB) != 0xFF || (U8(g, 10) & 0x60) != 0x60)
            continue;
        c[0] = U8(g, 8);
        c[1] = U8(g, 9);
        e = province_at_m(m, c);
        if (e != 0) {
            if (open) {
                U32(e, 0x10) |= 0x1000000;
            } else {
                U32(e, 0x10) &= ~0x1000000;
                U32(e, 0x10) |= U32(PTR(e, 0), 0);
            }
        }
        gate_bit_i(k, open);
    }
}

/* Updates the free gates whose test (`test`) changed (shown ones open the doors). The open bits
 * are the mini-map objects' (0x0073DA20, 0x290 bytes per player, bits at +0x278). */
static inline void gates_update(int doors_too)
{
#ifndef SW2E_PC
    struct { u8 pad[0x10A]; u8 n; u8 pad2; u8 *list; } *m = (void *)g_0045D2F0;
    u32 n = m->n;
#else
    u8 *m = g_0045D2F0;
    u32 n = U8(m, 0x10A);
#endif
    int k;

    for (k = 0; k < n; k++) {
#ifndef SW2E_PC
        u8 *g = m->list + k * 0xC;
#else
        u8 *g = PTR(m, 0x10C) + k * 0xC;
#endif
        int x, r, t;
        u8 b;

        if (U8(g, 0xB) != 0xFF)
            continue;
        if (!doors_too && (U8(g, 10) & 0x40))
            continue;
        x = U8(g, 8);
        if (x < 0 || x >= 0x20)
            continue;
        x = U8(g, 9);
        if (x < 0 || x >= 0x20)
            continue;
        r = doors_too ? func_0018EC60(g) : func_0018ED40(g);
        if (U8(PTR(g_0045D2F0, 0x10C) + (u32)k * 0xC, 10) & 0x20) {
            t = (g_0073DA20[(k >> 3) + 0x278] & (u8)(1 << (k % 8))) ? (r != 0) ^ 1 : r;
            if (t)
                func_0018E6C0(r);
        } else if (r) {
            g_0073DA20[(k >> 3) + 0x278] |= (u8)(1 << (k % 8));
            g_0073DA20[(k >> 3) + 0x508] |= (u8)(1 << (k % 8));
        } else {
            b = 1 << (k % 8);
            g_0073DA20[(k >> 3) + 0x278] &= ~b;
            g_0073DA20[(k >> 3) + 0x508] &= ~b;
        }
    }
}
/* 0x0018E870, 0x1E4 bytes, matching. Updates all the free gates. */
void func_0018E870(void)
{
    gates_update(1);
}

/* 0x0018EA60, 0x1F4 bytes, matching. Updates the free gates that are not doors. */
void func_0018EA60(void)
{
    gates_update(0);
}

/* 0x0018EC60, 0x3C bytes, matching. A gate's state: a door's (func_0018ECA0) or a passage's. */
int func_0018EC60(u8 *g)
{
    if (U8(g, 10) & 0x40)
        return func_0018ECA0(g);
    return func_0018ED40(g);
}

/* 0x0018ECA0, 0x98 bytes, matching. Whether a door's province is blocked. */
int func_0018ECA0(u8 *g)
{
    u8 *m = g_0045D2F0;
    u8 c[2];
    u8 *e;

    c[0] = g[8];
    c[1] = g[9];
    e = province_at(m, c);
    if (e == 0)
        return 0;
    return (U32(e, 0x10) & 0x1000000) != 0;
}

/* 0x0018ED40, 0x1C8 bytes, matching. Whether a passage gate is open: both provinces on its two sides
 * exist, neither cut off (0x2000000), not two blocked towns (0x40 without 0x1000000), and the
 * route across (func_0018F730) agrees with flag 0x80. */
int func_0018ED40(u8 *g)
{
    u8 *m = g_0045D2F0;
    u8 f = U8(g, 10), c[2], d[2];
    int keep = (f & 0x80) != 0;
    int dir = (f & 1) == 0 ? 0 : 2;
    u8 *a, *b;
    u32 o, x;
    int r;

    c[0] = U8(g, 8);
    c[1] = U8(g, 9);
    d[0] = c[0] + g_00424EF0[dir];
    d[1] = *(volatile u8 *)&c[1] + g_00424F10[dir];
    a = province_at(m, c);
    b = province_at(m, d);
    if (a == 0 || b == 0)
        return 0;
    x = U32(a, 0x10) & U32(b, 0x10);
    o = U32(a, 0x10) | U32(b, 0x10);
    if (o & 0x2000000)
        return 0;
    if ((x & 0x40) && (o & 0x1000000) == 0)
        return 0;
    r = func_0018F730(m, c, dir, 0);
    return keep ? r : (r != 0) ^ 1;
}

/* 0x0018EF10, 0xB0 bytes, matching. Cuts the province at `cell` off (0x2000000), or (`back`) puts it
 * back to its file state. */
void func_0018EF10(u8 *cell, int back)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return;
    switch (!(back != 0)) {
    default:
        U32(e, 0x10) |= 0x2000000;
        break;
    case 0:
        U32(e, 0x10) &= ~0x2000000;
        U32(e, 0x10) |= U32(PTR(e, 0), 0);
        break;
    }
}

/* 0x0018EFC0, 0xC0 bytes, matching. Blocks the province at `cell` (0x1000000); for a town (0x40) the gates
 * are updated and the map told (func_0027DC90). */
void func_0018EFC0(u8 *cell)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e != 0) {
        u32 *f = (void *)(e + 0x10);

        if (!(*(volatile u32 *)(e + 0x10) & 0x1000000)) {
            *(volatile u32 *)(e + 0x10) |= 0x1000000;
            if (*f & 0x40) {
                func_0018E870();
                func_0027DC90(cell);
            }
        }
    }
}

/* A route query: the side (0 / 1), the cell it leaves from, the cell it goes to. */
typedef struct {
    u32 side;
    u8 from[2];              /* +4 */
    u8 to[2];                /* +6 */
} RouteQuery;

/* A step of a route: moves `cell` one step (by its own way, with `arg`); whether it could. */
typedef int (*StepFn)(u8 *map, u16 *in, u16 *out, u32 arg);

extern int g_0042A290[];                 /* per first step: the province flag byte it needs (0-7, else none) */
extern u8 g_004251F0[];                  /* per side: the flag bit of a link */
typedef struct {
    SW2E_PFIELD(StepFn) fn;              /* (a code address) */
    u32 arg;
} STEPREC;
extern STEPREC g_0042A2E0[];             /* the step functions */

/* A route table cell: the next province (12 bits) and the first step's kind (4 bits). */
typedef struct {
    u8 lo;
    u8 hi : 4, step : 4;
} RouteCell;
#define STEP_FN(i) ((StepFn)PS2_FUNC(g_0042A2E0[i].fn))

/* The index of a province entry. */
#define PROV_INDEX(map, e) ((((e) - PTR(map, 0x50)) / 0x88) & 0xFF)

/* 0x0018F080, 0x13C bytes, matching. Blocks every province, then updates the gates and the map. */
void func_0018F080(void)
{
#ifndef SW2E_PC
    struct { u8 pad[0x50]; u8 *list; u8 n; } *m = (void *)g_0045D2F0;
    u32 n = m->n, i;

    for (i = 0; i < n; i++)
        U32(m->list + i * 0x88, 0x10) |= 0x1000000;
#else
    u8 *m = g_0045D2F0;
    u32 n = U8(m, 0x54), i;

    for (i = 0; i < n; i++)
        U32(PTR(m, 0x50) + i * 0x88, 0x10) |= 0x1000000;
#endif
    func_0018E870();
    func_0027DDE0();
}

/* 0x0018F1C0, 0x1C bytes, matching. Resets the current map's route cache. */
void func_0018F1C0(void)
{
    func_0018D460(g_0045D2F0);
}

/* 0x0018F1E0, 0x320 bytes, matching. The next cell of the route `q` (*next; the start when there is no
 * route), and its first-step kind (*kind, with `kind` given). Whether there is a next step
 * the side may take (sides barred by +0x56 have none). */
int func_0018F1E0(u8 *map, RouteQuery *q, u16 *next, u32 *kind)
{
    u32 side = q->side, step;
    u8 *a, *b;
    int ok = 1;

    if (U8(map, 0x56) & 1 << side) {
        *next = *(u16 *)q->from;
        if (kind != 0)
            *kind = 0;
        return 0;
    }
    a = province_at(map, q->from);
    b = province_at(map, q->to);
    if (a == 0 || b == 0) {
        *next = *(u16 *)q->from;
        if (kind != 0)
            *kind = 0;
        return 0;
    }
    if (a == b) {
        *next = *(u16 *)q->from;
        step = 0;
    } else {
        u8 *base = PTR(map, 0x50);
        u32 ia = ((a - base) / 0x88) & 0xFF;
        u32 ib = ((b - base) / 0x88) & 0xFF;
        u16 *t = (u16 *)PS2_LOADP(u8 *, ((u32 *)(map + 8) + side)) + ia * U8(map, 0x54) + ib;
        int need;
        u16 c[2];
        STEPREC *s;

        if ((*t & 0xFFF) == 0xFFF) {
            *next = *(u16 *)q->from;
            if (kind != 0)
                *kind = 0;
            return 0;
        }
        step = ((RouteCell *)t)->step;
        need = g_0042A290[step];
        if (need >= 0 && need < 8) {
            u32 m = g_004251F0[side];
#ifdef SW2E_PC
            u32 v = U8(a, need + 0x18);
#else
            u32 v = *(u8 *)((u32)(need + 0x18) + (u32)a);   /* (the original's operand order) */
#endif

            if ((v & m) == 0)
                ok = 0;
        }
        s = &g_0042A2E0[step];
        c[0] = U16(PTR(a, 0), 4);
        if (((StepFn)PS2_FUNC(s->fn))(map, c, c, s->arg) == 0)
            a = 0;
        else
            a = province_at(map, (u8 *)c);
        *next = U16(PTR(a, 0), 4);
    }
    if (kind != 0)
        *kind = step;
    return ok;
}

/* 0x0018F500, 0x14C bytes, matching. The cost of route `q` (0xFFF for none). */
u16 func_0018F500(u8 *map, RouteQuery *q)
{
    u8 *a = province_at(map, q->from), *b = province_at(map, q->to);
    u8 *base;
    u32 ia, ib;

    if (a == 0 || b == 0)
        return 0xFFF;
    base = PTR(map, 0x50);
    ia = ((a - base) / 0x88) & 0xFF;
    ib = ((b - base) / 0x88) & 0xFF;
    return *((u16 *)PS2_LOADP(u8 *, ((u32 *)(map + 8) + q->side)) + ia * U8(map, 0x54) + ib) & 0xFFF;
}

/* 0x0018F650, 0x30 bytes, matching. The same, 0xFFF past 0x100. */
u32 func_0018F650(u8 *map, RouteQuery *q)
{
    int c = func_0018F500(map, q);

    if (c > 0x100)
        c = 0xFFF;
    return c;
}

/* 0x0018F680, 0x64 bytes, matching. The next cell from `from` towards `to` for side `side` on the
 * current map (*next = `from` when there is none). */
void func_0018F680(u16 *next, u16 *from, u16 *to, u32 side)
{
    RouteQuery q;

    *(u16 *)q.from = *from;
    *(u16 *)q.to = *to;
    q.side = side;
    if (func_0018F1E0(g_0045D2F0, &q, next, 0) == 0)
        *next = *from;
}

/* 0x0018F6F0, 0x34 bytes, matching. The cost from `from` to `to` for side `side` on the current map. */
u32 func_0018F6F0(u16 *from, u16 *to, u32 side)
{
    RouteQuery q;

    *(u16 *)q.from = *from;
    *(u16 *)q.to = *to;
    q.side = side;
    return func_0018F650(g_0045D2F0, &q);
}

/* 0x0018F730, 0x94 bytes, matching. Whether the province at `cell` has link `dir` for side `side`. */
int func_0018F730(u8 *map, u8 *cell, int dir, int side)
{
    u8 *e = province_at(map, cell);

    if (e == 0)
        return 0;
#ifdef SW2E_PC
    return (g_004251F0[side] & U8(e, dir + 0x18)) != 0;
#else
    return (g_004251F0[side] & *(u8 *)(dir + 0x18 + (u32)e)) != 0;
#endif
}

/* 0x0018F7D0, 0x2C bytes, matching. The same on the current map. */
int func_0018F7D0(u8 *cell, int dir, int side)
{
    return func_0018F730(g_0045D2F0, cell, dir, side);
}

/* 0x0018F800, 0x84 bytes, matching. Whether the province at `cell` has link `dir` at all (bit 0). */
int func_0018F800(u8 *cell, int dir)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return 0;
#ifdef SW2E_PC
    return (U8(e, dir + 0x18) & 1) != 0;
#else
    return (*(u8 *)(dir + 0x18 + (u32)e) & 1) != 0;
#endif
}

#define g_7000015C (*(u32 *)PS2_PTR(0x7000015C))          /* (scratchpad) the random seed */
#define RANDOM() (g_7000015C = g_7000015C * 0x41C64E6D + 0x3039, g_7000015C >> 0x10)

static void func_0018E350(u8 *cell, int dir);
static void func_0022B9B0(u8 *map, u8 *cell, u8 *next);
void func_0027DF90(u8 a, u16 *p, u16 *q, float *pos, float *dir);
void func_0018F9A0(u8 *cell, u32 dir);
int func_0018FC00(u8 *cell, int dir, u8 kind);
void func_0018FF30(u8 *cell, int dir, float *pos, float *v);
void func_001902D0(int a);

/* The current map number (mode 2: one of five by the counter). */
#define CUR_MAP() (g_00669DB8[0] == 2 ? (int)g_00669DD4[g_00669F98[0] % 5] : (int)g_00669DD4[0])

/* 0x0018F890, 0x10C bytes, matching. Opens or closes (`kind`) the link `dir` of `cell`; on the first 39
 * maps an opening (kinds 0, 1) is shown (func_0018F9A0). Whether it changed. */
int func_0018F890(u8 *cell, int dir, u8 kind)
{
    int show;

    if (func_0018FC00(cell, dir, kind) != 0) {
    if ((g_00669DB8[0] != 2 ? (int)g_00669DD4[0] : (int)g_00669DD4[(int)g_00669F98[0] % 5]) < 0x27) {
        switch ((u8)kind) {
        case 0:
        case 1:
            show = 1;
            break;
        case 2:
        case 3:
            show = 0;
            break;
        default:
            show = 0;
            break;
        }
    } else {
        show = 0;
    }
    if (show)
        func_0018F9A0(cell, dir);
    return 1;
    }
    return 0;
}

/* A flag byte the original tests as unsigned one-bit fields (LSB first). */
typedef struct {
    u8 f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} UBits8;

/* 0x0018F9A0, 0x260 bytes. Shows the gate at link `dir` of `cell` opening (once: battle flag
 * 0x400000): the camera looks at it along the link's direction. */
void func_0018F9A0(u8 *cell, u32 dir)
{
    u8 *map;
    u8 c[2], c2[2], *e, *b;
    float pos[4], v[4], yaw;

    if (g_00669F60[0] & 0x400000)
        return;
    map = g_0045D2F0;
    if ((int)dir < 4) {
        *(u16 *)c = *(u16 *)cell;
    } else {
        c[0] = cell[0] + g_00424EF0[dir];
        c[1] = cell[1] + g_00424F10[dir];
        dir = (dir + 4) & 7;
    }
    e = province_at(map, c);
    b = PTR(e, 0) + dir + 0x28;
    if (!((UBits8 *)b)->f6) {
        func_0018FF30(c, dir, pos, v);
    } else {
        c2[0] = c[0] + g_00424EF0[dir];
        c2[1] = c[1] + g_00424F10[dir];
        func_0018FF30(c2, (dir + 4) & 7, pos, v);
    }
    if (fabsf(v[2] - 1.0f) < 0.0001f)
        yaw = 0.0f;
    else if (fabsf(v[0] - 1.0f) < 0.0001f)
        yaw = 1.5707964f;
    else if (fabsf(v[2] + 1.0f) < 0.0001f)
        yaw = 3.1415927f;
    else if (fabsf(v[0] + 1.0f) < 0.0001f)
        yaw = -1.5707964f;
    else
        yaw = 0.0f;
    g_00669F60[0] |= 0x400000;
    func_002E6410(yaw, pos, *b & 0x3F);
}

/* Whether a link change opens (kinds 0 and 2) rather than closes (1 and 3). */
static inline int kind_open(u8 kind)
{
    switch (kind) {
    case 0:
    case 2:
        return 1;
    case 1:
    case 3:
        return 0;
    }
    return 0;
}

/* The flags of link `d` of province entry `p` (the original adds the offsets first). */
#ifndef SW2E_PC
#define LINK_FLAG(p, d) ((u8 *)((d) + 0x18 + (u32)(p)))
#else
#define LINK_FLAG(p, d) ((p) + (d) + 0x18)
#endif

/* One end of a link: the province and its index. */
typedef struct {
    u8 *prov;
    u32 idx;
} LinkEnd;

/* 0x0018FC00, 0x32C bytes, matching. Opens (`kind` 0 or 2) or closes (1 or 3) the link `dir` between
 * `cell` and its neighbour (flags 0x18 of both sides); an opening relaxes the route tables, a
 * closing restores the links' file state and marks the routes to be rebuilt (+0x56). Whether
 * it changed. */
int func_0018FC00(u8 *cell, int dir, u8 kind)
{
    u8 d[2];
    u16 pa[2], pb[2];
    struct {
        u8 *map;
        u32 layer;
    } w;
    LinkEnd a, b;
    int open;
    u32 back;

    w.map = g_0045D2F0;
    d[0] = cell[0] + g_00424EF0[dir];
    d[1] = cell[1] + g_00424F10[dir];
    a.prov = province_at(w.map, cell);
    b.prov = province_at(w.map, d);
    if (a.prov == 0 || b.prov == 0)
        return 0;
    open = kind_open(kind);
    a.idx = PROV_INDEX(w.map, a.prov);
    b.idx = PROV_INDEX(w.map, b.prov);
    pa[0] = U16(PTR(a.prov, 0), 6);
    w.layer = U8(PTR(b.prov, 0), 9);
    pb[0] = U16(PTR(b.prov, 0), 6);
    if ((*LINK_FLAG(a.prov, dir) & 0x18) == 0) {
        if (open == 0)
            return 0;
        func_0027DE50(w.layer, (u8 *)pa, (u8 *)pb, kind);
        back = (dir + 4) & 7;
        (a.prov + dir)[0x18] |= 0x18;
        (b.prov + back)[0x18] |= 0x18;
        func_0018E060(w.map, a.idx, b.idx, dir);
        func_0018E060(w.map, b.idx, a.idx, back);
    } else {
        if (open)
            return 0;
        func_0027DE50(w.layer, (u8 *)pa, (u8 *)pb, kind);
        (a.prov + dir)[0x18] &= 0xE7;
        (a.prov + dir)[0x18] = (a.prov + dir)[0x18] | (PTR(a.prov, 0) + dir)[0x10];
        back = (dir + 4) & 7;
        (b.prov + back)[0x18] &= 0xE7;
        (b.prov + back)[0x18] = (b.prov + back)[0x18] | (PTR(b.prov, 0) + back)[0x10];
        U8(w.map, 0x56) |= 3;
        U8(w.map, 0x57) = 0;
    }
    func_0018E350(cell, dir);
    func_0022B9B0(w.map, cell, d);
    return 1;
}

/* 0x0018FF30, 0x12C bytes. The position and direction of the gate at link `dir` of `cell`
 * (func_0027DF90). */
void func_0018FF30(u8 *cell, int dir, float *pos, float *v)
{
    u8 *map = g_0045D2F0;
    u8 d[2], *a, *b;
    u16 pa[2], pb[2];

    d[0] = cell[0] + g_00424EF0[dir];
    d[1] = cell[1] + g_00424F10[dir];
    a = province_at(map, cell);
    b = province_at(map, d);
    pa[0] = U16(PTR(a, 0), 6);
    pb[0] = U16(PTR(b, 0), 6);
    func_0027DF90(U8(PTR(b, 0), 9), pa, pb, pos, v);
}

/* Whether `kind` opens a link (0, 1; 2 and 3 close). */
static inline int kind_opens(u8 kind)
{
    int v;

    switch (kind) {
    case 0:
    case 1:
        v = 1;
        break;
    case 2:
    case 3:
        v = 0;
        break;
    default:
        return 0;
    }
    return v;
}

#pragma push
#pragma opt_propagation off
/* 0x00190060, 0x240 bytes, matching. Opens or closes (`kind`) every gate link of the map; on the first
 * 39 maps one of the opened ones, at random, is shown. */
void func_00190060(u8 kind)
{
#ifndef SW2E_PC
    MapCellsV *m = (void *)g_0045D2F0;
    u32 n = m->n_links;
#define MAP_LIST m->list
#define MAP_N m->n
#else
    u8 *m = g_0045D2F0;
    u32 n = U8(g_0045D2F0, 0xF9);
#define MAP_LIST PTR(m, 0x50)
#define MAP_N U8(m, 0x54)
#endif
    u32 i;
    int show;
    u16 *cells;
    int d;
    u32 o;
    int k;
    u16 *cp;
    u8 *dirs;
    u16 c[2];
    int found;
    u8 *e;

    if (n == 0)
        return;
    cells = (u16 *)func_00102D30(n * 2);
    dirs = func_00102D30(n);
    found = 0;
    i = 0;
    if (MAP_N != 0) {
        cp = cells;
        o = 0;
        do {
            e = MAP_LIST + o;
            for (d = 0; d < 4; d++) {
                c[0] = U16(PTR(e, 0), 4);
                if (((e + d)[0x18] & 1) && func_0018FC00((u8 *)c, d, kind) != 0) {
                    *cp = c[0];
                    dirs[found] = d;
                    found++;
                    cp++;
                }
            }
            i++;
            o += 0x88;
        } while (i < MAP_N);
    }
    if ((g_00669DB8[0] != 2 ? (int)g_00669DD4[0] : (int)g_00669DD4[(int)g_00669F98[0] % 5]) < 0x27)
        switch (kind) {
        case 0:
        case 1:
            show = 1;
            break;
        case 2:
        case 3:
            show = 0;
            break;
        default:
            show = 0;
            break;
        }
    else
        show = 0;
    if (show) {
        k = found != 0 ? (RANDOM() & 0xFFFF) % found : 0;
        func_0018F9A0((u8 *)&cells[k], dirs[k]);
    }
    func_00102EC0((unsigned char *)(cells));
    func_00102EC0(dirs);
#undef MAP_LIST
#undef MAP_N
}
#pragma pop

/* 0x001902A0, 0x10 bytes, matching. Whether the routes must be rebuilt. */
int func_001902A0(void)
{
    return U8(g_0045D2F0, 0x56) != 0;
}

/* 0x001902B0, 0x20 bytes, matching. func_001902D0(480000). */
void func_001902B0(void)
{
    func_001902D0(480000);
}

void func_0022BC70(u8 *map, u32 a);
void func_0022BF40(u8 *map, u32 gate, u8 *flags, u8 *dist);
void func_00191200(float *out, void *p);

/* 0x001902D0, 0x1AC bytes, matching. Rebuilds the routes marked at +0x56 one province at a time (+0x57),
 * then the work marked by flag 0x80 (the bits at +0xA0 from +0xF0), within the time budget
 * `budget` (none for 0): stops when the budget runs out. */
void func_001902D0(int budget)
{
#ifndef SW2E_PC
    struct {
        u8 pad0[0x50];
        u8 *list;
        u8 n, pad55, flags, cur;
        u8 pad58[0x48];
        u8 bits[0x50];
        u32 idx;
    } *m = (void *)g_0045D2F0;
    int side = 0;
    u32 t = (u32)-1;
    int stop = 0;

    if (budget != 0)
        t = func_00102360(480000, (void *)func_00191230, &stop);
    while (side < 2 && stop == 0) {
        u8 f = m->flags;
        int bit = 1 << side;

        if (f & bit) {
            if (m->cur != m->n) {
                func_0018DA60((u8 *)m, m->list + m->cur * 0x88, side);
                m->cur += 1;
            } else {
                side++;
                m->flags = f & (u8)~bit;
                m->cur = 0;
            }
        } else {
            side++;
        }
    }
    if (m->flags & 0x80) {
        while (((stop != 0) ^ 1) != 0) {
            func_0022BC70((u8 *)m, m->idx);
            m->bits[m->idx >> 3] &= ~(1 << (m->idx & 7));
            if (func_0022B890(m->bits, &m->idx) == 0) {
                m->flags &= 0x7F;
                break;
            }
        }
    }
    if (budget != 0)
        func_00102340((void *)PS2_PTR(t));
#else
    u8 *m = g_0045D2F0;
    u32 side = 0, t = (u32)-1;
    int stop = 0;

    if (budget != 0)
        t = func_00102360(480000, (void *)0x191230, &stop);
    while ((int)side < 2 && stop == 0) {
        u8 bit = 1 << side;

        if ((U8(m, 0x56) & bit) == 0) {
            side++;
        } else if (U8(m, 0x57) == U8(m, 0x54)) {
            side++;
            U8(m, 0x56) &= ~bit;
            U8(m, 0x57) = 0;
        } else {
            func_0018DA60(m, PTR(m, 0x50) + U8(m, 0x57) * 0x88, side);
            U8(m, 0x57) += 1;
        }
    }
    if (U8(m, 0x56) & 0x80) {
        do {
            if (stop != 0)
                goto out;
            func_0022BC70(m, U32(m, 0xF0));
            U8(m, 0xA0 + (U32(m, 0xF0) >> 3)) &= ~(1 << (U32(m, 0xF0) & 7));
        } while (func_0022B890(m + 0xA0, (u32 *)(m + 0xF0)) != 0);
        U8(m, 0x56) &= 0x7F;
    }
out:
    if (budget != 0)
        func_00102340((void *)PS2_PTR(t));
#endif
}

/* 0x00190480, 0x60 bytes, matching. Whether `cell` is on the map. */
int func_00190480(u8 *cell)
{
    return province_at(g_0045D2F0, cell) != 0;
}

/* 0x001904E0, 0xA4 bytes, matching. Whether `fn` holds for every province's cell. */
int func_001904E0(int (*fn)(u16 *cell, void *a), void *a)
{
    u8 *m = g_0045D2F0;
    u32 i;

    for (i = 0; i < *(u8 *)(m + 0x54); i++) {
        u16 c[2];

        c[0] = U16(PTR(PS2_LOADP(u8 *, (m + 0x50)) + i * 0x88, 0), 4);
        if (fn(c, a) == 0)
            return 0;
    }
    return 1;
}

/* 0x00190590, 0x7C bytes, matching. Whether the province at `cell` has one of `flags`. */
int func_00190590(u8 *cell, u32 flags)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return 0;
    return (flags & U32(e, 0x10)) != 0;
}

/* 0x00190610, 0x94 bytes, matching. The same for the 5000-unit cell of a point (func_00191200). */
int func_00190610(void *a, u32 flags)
{
    float p[2];
    u8 c[2];

    func_00191200(p, a);
    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
    return func_00190590(c, flags);
}

static inline u8 *province_at_1906B0(u8 *map, u8 *cell)
{
    u8 x = cell[0];
    if (cell == 0 || !((int)x >= 0 && (int)x < 0x20) || !((int)cell[1] >= 0 && (int)cell[1] < 0x20))
        return 0;
    return PS2_LOADP(u8 *, (PTR(map, 4) + (x + cell[1] * 0x20) * 4));
}

/* 0x001906B0, 0x128 bytes, matching. Sets (`on`) or puts back to the file state `flags` of the provinces
 * in cells `a` to `b`. */
void func_001906B0(u8 *a, u8 *b, u32 flags, int on)
{
    u8 c[2];

    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            u8 *e = province_at_1906B0(g_0045D2F0, c);

            if (e != 0) {
                if (on != 0) {
                    U32(e, 0x10) |= flags;
                } else {
                    U32(e, 0x10) &= ~flags;
                    U32(e, 0x10) |= U32(PTR(e, 0), 0);
                }
            }
        }
    }
}

/* 0x001907E0, 0x7C bytes, matching. Byte `k` of +0x14 of the province at `cell` (0 outside). */
u8 func_001907E0(u8 *cell, u32 k)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return 0;
    return U8(e + (k & 0xFF), 0x14);
}

/* 0x00190860, 0x130 bytes, matching. Sets (`on`) or clears bits `mask` of byte `k` of +0x14 for the
 * provinces in cells `a` to `b` (the map areas of the scenario). */
void func_00190860(u8 *a, u8 *b, u32 k, int mask, int on)
{
    u8 c[2];
#ifndef SW2E_PC
    MapCellsV *m = (void *)g_0045D2F0;
#define province_at_1906B0 province_at_v
#else
    u8 *m = g_0045D2F0;
#endif

    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            u8 *e = province_at_1906B0(m, c);

            if (e != 0) {
                if (on != 0)
                    (e + 0x14)[k & 0xFF] |= (u8)mask;
                else
                    (e + 0x14)[k & 0xFF] &= ~(u8)mask;
            }
        }
    }
#undef province_at_1906B0
}

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* 0x00190990, 0x180 bytes, matching. The terrain of the province at `cell` (+0xC, 0xF none); a named
 * province without one takes the first linked neighbour's (links 0, 2, 4, 6 with flags 0x11). */
int func_00190990(u8 *cell)
{
    u8 *m = g_0045D2F0;
    u8 *e = province_at(m, cell), *r;
    int t;
    int k;

    if (e == 0)
        return 0xF;
    r = PTR(e, 0);
    t = U8(r, 0xC);
    if (t == 0xF && U8(r, 8) != 0xFF) {
        for (k = 0; k < 4; k++) {
            int d = k * 2;

            if ((U8(e + d, 0x18) & 0x11) != 0) {
                u8 c[2], *n;

                *(u16 *)c = *(u16 *)(r + 4);
                c[0] = c[0] + g_00424EF0[d];
                c[1] = c[1] + g_00424F10[d];
                n = province_at(m, c);
                if (n != 0)
                    t = U8(PTR(n, 0), 0xC);
                break;
            }
        }
    }
    return t;
}
#pragma pop

int func_00190990(u8 *cell);

/* 0x00190B10, 0x80 bytes, matching. The terrain at a point (func_00191200's 5000-unit cell). */
int func_00190B10(void *a)
{
    float p[2];
    u8 c[2];

    func_00191200(p, a);
    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
    return func_00190990(c);
}

/* A 16-byte entry copied as one quadword. */
#ifdef SW2E_PC
typedef struct { u32 w[4]; } Q16F;
#else
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Q16F;
#endif

/* 0x00190B90, 0x6C bytes. The first entry of table +0x64 for a point with a terrain. */
int func_00190B90(u32 *out, void *a)
{
    u8 *m = g_0045D2F0;
    u32 *e;

    if (func_00190B10(a) == 0xF)
        return 0;
    if (U32(m, 0x60) == 0)
        return 0;
    e = (u32 *)PTR(m, 0x64);
    v4_copy(out, e);
    return 1;
}

/* 0x00190C00, 0x30 bytes, matching. Entry `i` of table +0x64. */
void func_00190C00(u32 *out, u32 i)
{
    if (i < U32(g_0045D2F0, 0x60))
        v4_copy(out, PTR(g_0045D2F0, 0x64) + i * 0x10);
}

/* 0x00190C30, 0xC bytes, matching. The size of table +0x64. */
u32 func_00190C30(void)
{
    return U32(g_0045D2F0, 0x60);
}

/* 0x00190C40, 0x88 bytes, matching. Bit `k` of the file record's +0x24 of the province at `cell`. */
int func_00190C40(u8 *cell, u32 k)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return 0;
    return (U32(PTR(e, 0), 0x24) & 1 << k) != 0;
}

/* 0x00190CD0, 0x80 bytes, matching. Whether that word has one of `mask`. */
int func_00190CD0(u8 *cell, u32 mask)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return 0;
    return (U32(PTR(e, 0), 0x24) & mask) != 0;
}

/* 0x00190D50, 0xC bytes, matching. The number of map parts. */
u32 func_00190D50(void)
{
    return U8(g_0045D2F0, 0xF8);
}

/* 0x00190D60, 0x78 bytes, matching. The map part of the province at `cell`. */
u32 func_00190D60(u8 *cell)
{
    u8 *e = province_at(g_0045D2F0, cell);

    if (e == 0)
        return 0;
    return U8(PTR(e, 0), 9);
}

/* 0x00190DE0, 0x68 bytes, matching. `cell` in its part's own cells. */
void func_00190DE0(char *out, u8 *cell)
{
    u8 *m = g_0045D2F0;
    u8 *p = m + func_00190D60(cell) * 0x10;

    out[0] = cell[0] - (char)*(u8 *)(p + 0x74);
    out[1] = cell[1] - (char)*(u8 *)(p + 0x75);
}

/* The map part of a point (by its 5000-unit cell). */
static inline u8 *part_of(u8 *map, float *p)
{
    u8 c[2], *e;

    c[0] = (u8)((int)p[0] / 5000);
    c[1] = (u8)((int)p[1] / 5000);
    e = province_at(map, c);
    return map + (e == 0 ? 0 : U8(PTR(e, 0), 9)) * 0x10;
}

/* 0x00190E50, 0x180 bytes, matching. A map point (x, z) as a 3D point on the ground (out: x, height, z,
 * 1), in its map part's own space when the map has several. */
void func_00190E50(u8 *map, float *out, float *p)
{
    if (1 < U8(map, 0xF8)) {
        u8 c[2], *e, k;
        u8 *part;

        c[0] = (u8)((int)p[0] / 5000);
        c[1] = (u8)((int)p[1] / 5000);
        e = province_at(map, c);
        k = e == 0 ? 0 : U8(PTR(e, 0), 9);
        part = map + k * 0x10;
        {
            float *q = (float *)(part + 0x70);

            out[0] = p[0] - q[2];
            out[1] = func_001934E0(U8(part, 0x76));
            out[2] = p[1] - q[3];
        }
        out[3] = 1.0f;
        out[1] = func_001F2B70((unsigned char *)(out));
    } else {
        out[0] = p[0];
        out[2] = p[1];
        out[3] = 1.0f;
        out[1] = func_001F2B70((unsigned char *)(out));
    }
}

/* 0x00190FD0, 0x13C bytes, matching. The same at height 0. */
void func_00190FD0(u8 *map, float *out, float *p)
{
    if (1 < U8(map, 0xF8)) {
        u8 c[2], *e, k;
        u8 *part;

        c[0] = (u8)((int)p[0] / 5000);
        c[1] = (u8)((int)p[1] / 5000);
        e = province_at(map, c);
        k = e == 0 ? 0 : U8(PTR(e, 0), 9);
        part = map + k * 0x10;
        {
            float *q = (float *)(part + 0x78);

            out[0] = p[0] - q[0];
            out[1] = 0.0f;
            out[2] = p[1] - q[1];
        }
        out[3] = 1.0f;
    } else {
        out[0] = p[0];
        out[1] = 0.0f;
        out[2] = p[1];
        out[3] = 1.0f;
    }
}

/* 0x00191110, 0x8C bytes, matching. A 3D point back to a map point (x, z), adding its part's offset. */
void func_00191110(u8 *map, float *out, float *p)
{
    if (U8(map, 0xF8) > 1) {
        u8 *part = map + (func_00193570(p) & 0xFF) * 0x10;

        float *q = (float *)(part + 0x78);

        out[0] = p[0] + q[0];
        out[1] = p[2] + q[1];
    } else {
        out[0] = p[0];
        out[1] = p[2];
    }
}

/* 0x001911A0, 0x28 bytes, matching. func_00190E50 on the current map. */
void func_001911A0(float *out, float *p)
{
    func_00190E50(g_0045D2F0, out, p);
}

/* 0x001911D0, 0x28 bytes, matching. func_00190FD0 on the current map. */
void func_001911D0(float *out, float *p)
{
    func_00190FD0(g_0045D2F0, out, p);
}

/* 0x00191200, 0x28 bytes, matching. func_00191110 on the current map. */
void func_00191200(float *out, void *p)
{
    func_00191110(g_0045D2F0, out, (float *)p);
}

#define g_70000888 (*(u32 *)PS2_PTR(0x70000888))          /* (scratchpad) the current layer */
#define g_7000088C (*(u32 *)PS2_PTR(0x7000088C))          /* (scratchpad) its bank (layers 3, 4: 1) */

/* 0x00191240, 0x1C bytes, matching. Selects layer `k`. */
void func_00191240(u32 k)
{
    g_70000888 = k;
    g_7000088C = 0x18 >> k & 1;
}

/* 0x00191260, 0x44 bytes, matching. Sets colour `i` of the scratchpad table at 0x70000B90. */
u8 *func_00191260(int i, u8 r, u8 g, u8 b, u8 a)
{
    u8 *t = PS2_PTR(0x70000000);

    t[i * 4 + 0xB90] = r;
    t[i * 4 + 0xB91] = g;
    t[i * 4 + 0xB92] = b;
    t[i * 4 + 0xB93] = a;
    return t + i * 4 + 0xB90;
}

extern u8 g_005BF440[];                  /* the bit grids (two banks of 0x98D0 bytes) */

/* 0x001912B0, 0x2C bytes, matching. Bit grid `i` of the current bank (0x1E90 bytes each). */
u8 *func_001912B0(int i)
{
    return g_005BF440 + g_7000088C * 0x98D0 + i * 0x1E90;
}

/* 0x001912E0, 0x44 bytes, matching. Whether cell (x, z) of a 250-wide bit grid is clear. */
int func_001912E0(u8 *grid, int x, int z)
{
    u32 k = x + z * 0xFA;
    u8 *b = grid + ((int)k >> 3);

    return ((*b & (u8)(1 << (k & 7))) != 0) ^ 1;
}

/* 0x00191330, 0x78 bytes, matching. Whether cell `c` is in rectangle `r` (x0, z0, x1, z1; the ends
 * excluded). */
static int func_00191330(u8 *r, u8 *c)
{
    int in = 0, b = 0, a = 0;

    if (c[0] < r[2] && r[3] > c[1])
        a = 1;
    if (a && !(c[0] < r[0]))
        b = 1;
    if (b && !(c[1] < r[1]))
        in = 1;
    return in;
}

/* 0x001913B0, 0x98 bytes, matching. Sets the bits of rectangle `r` in a 250-wide grid. */
static void func_001913B0(u8 *grid, u8 *r)
{
    u32 z, x;

    for (z = r[1]; (int)z < (int)r[3]; z++) {
        for (x = r[0]; (int)x < (int)r[2]; x++) {
            u32 k = x + z * 0xFA;

            grid[(int)k >> 3] |= 1 << (k & 7);
        }
    }
}

/* 0x00191450, 0xA0 bytes, matching. Clears them. */
static void func_00191450(u8 *grid, u8 *r)
{
    u32 z, x;

    for (z = r[1]; (int)z < (int)r[3]; z++) {
        for (x = r[0]; (int)x < (int)r[2]; x++) {
            u32 k = x + z * 0xFA;

            grid[(int)k >> 3] &= ~(1 << (k & 7));
        }
    }
}

/* 0x001914F0, 0x78 bytes, matching. Grid `grid` gets rectangle `b` when cell `c` is in rectangle `a`, or
 * `a` when it is in `b`; whether either. */
static int func_001914F0(u8 *grid, u8 *a, u8 *b, u8 *c)
{
    if (func_00191330(a, c) != 0) {
        func_001913B0(grid, b);
        return 1;
    }
    if (func_00191330(b, c) != 0) {
        func_001913B0(grid, a);
        return 1;
    }
    return 0;
}

/* The fixed rectangles of the layer rules (4 bytes each: x0, z0, x1, z1). */
extern u8 g_004251F8[], g_00425200[], g_00425208[], g_00425210[];
extern u8 g_00425218[], g_00425220[], g_00425228[], g_00425230[];
extern u8 g_00425238[], g_00425240[], g_00425248[], g_00425250[];
extern u8 g_00425258[], g_00425260[], g_00425268[], g_00425270[];
extern u8 g_00425278[], g_00425280[], g_00425288[], g_00425290[];
extern u8 g_00425298[], g_004252A0[], g_004252A8[], g_004252B0[];
extern u8 g_004252B8[], g_004252C0[], g_004252C8[], g_004252D0[];
extern u8 g_004252D8[], g_004252E0[], g_004252E8[], g_004252F0[];
extern u8 g_004252F8[], g_00425300[], g_00425308[], g_00425310[];
extern u8 g_00425318[], g_00425320[], g_00425328[], g_00425330[];
extern u8 g_00425338[], g_00425340[], g_00425348[], g_00425350[];
extern u8 g_00425358[], g_00425360[], g_00425368[], g_00425370[];
extern u8 g_00425378[], g_00425380[], g_00425388[], g_00425390[];
extern u8 g_00425398[], g_004253A0[], g_004253A8[], g_004253B0[];
extern u8 g_004253B8[], g_004253C0[], g_004253C8[];

/* Sets rectangle `r` to (x0, z0, x1, z1). */
static inline u8 *layer_rect(u8 *r, u8 x0, u8 z0, u8 x1, u8 z1)
{
    r[0] = x0;
    r[1] = z0;
    r[2] = x1;
    r[3] = z1;
    return r;
}

/* 0x00191570, 0x2BC bytes, matching. The hand-made layer rules of a castle map (stage kind 1), for
 * bank `bank` when the eye stands on layer `layer` at cell `c`: which layers show (the result: bit
 * per layer, 0x40 the bottom, 0x80 fogged) and which cells of the layer grids (0x005BF440 + bank *
 * 0x98D0, 0x1E90 bytes per layer) are drawn or hidden, by the rectangles the cell is in. */
u8 func_00191570(int bank, int layer, u8 *c)
{
    u8 r[4], q[4];
    u8 on = 0;

    if (layer <= 0) {
        u8 *grid, *up;

        on |= 0x40;
        layer_rect(r, 0x4B, 0x6E, 0x6E, 0x8C);
        layer_rect(q, 0x50, 0x5B, 0x6E, 0x6E);
        if (func_00191330(r, c) == 0 && func_00191330(q, c) == 0) {
            on |= 0x80;
        } else {
            layer_rect(r, 0x6E, 0x6E, 0x78, 0x78);
            if (func_00191330(r, c) != 0)
                on |= 0x80;
        }
        grid = g_005BF440 + bank * 0x98D0;
        layer_rect(r, 0x41, 0x64, 0x5A, 0x81);
        layer_rect(q, 0x5A, 0x6E, 0x73, 0x81);
        func_001914F0(grid, r, q, c);
        layer_rect(r, 0x46, 0x5A, 0x50, 0x6E);
        layer_rect(q, 0x50, 0x5A, 0x5A, 0x6E);
        func_001914F0(grid, r, q, c);
        up = grid + 0x1E90;
        if (func_00191330(g_004251F8, c) != 0) {
            on |= 2;
            func_00191450(up, g_004251F8);
            func_00191450(up, g_00425208);
        } else if (func_00191330(g_00425200, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425200);
            func_00191450(up, g_00425208);
        }
    } else {
        u8 *grid = g_005BF440 + bank * 0x98D0;

        if (func_00191330(g_00425208, c) != 0) {
            on |= 1;
            func_00191450(grid, g_004251F8);
            func_00191450(grid, g_00425200);
        } else if (func_00191330(g_004251F8, c) != 0) {
            on |= 1;
            func_00191450(grid, g_004251F8);
        } else if (func_00191330(g_00425200, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425200);
        }
    }
    return on;
}

/* 0x00191830, 0x5AC bytes, matching. The same for the castle map of stage kind 2. */
u8 func_00191830(int bank, int layer, u8 *c)
{
    u8 r[4], q[4];
    u8 on = 0;

    if (layer <= 0) {
        u8 *grid, *up;

        if (layer == -1) {
            on |= 0xC0;
        } else {
            on |= 0x40;
            if (func_00191330(g_00425210, c) != 0) {
                on |= 0x80;
            } else if (func_00191330(g_00425220, c) != 0) {
                if (func_00191330(g_00425238, c) == 0)
                    on |= 0x80;
            } else if (func_00191330(g_00425268, c) != 0) {
                on |= 0x80;
            }
        }
        grid = g_005BF440 + bank * 0x98D0;
        func_001914F0(grid, g_00425218, g_00425220, c);
        layer_rect(r, 0x3C, 0x5A, 0x50, 0x73);
        func_001914F0(grid, g_00425218, r, c);
        layer_rect(r, 0x3C, 0x3C, 0x50, 0x46);
        func_001914F0(grid, g_00425218, r, c);
        layer_rect(r, 0x50, 0x2D, 0x69, 0x73);
        func_001914F0(grid, g_00425218, r, c);
        layer_rect(r, 0x23, 0x19, 0x3C, 0x3C);
        func_001914F0(grid, g_00425220, r, c);
        layer_rect(r, 0x3C, 0x19, 0x50, 0x31);
        func_001914F0(grid, g_00425220, r, c);
        layer_rect(r, 0x46, 0x3C, 0x5A, 0x46);
        if (func_00191330(g_00425238, c) != 0)
            func_001913B0(grid, r);
        up = grid + 0x1E90;
        layer_rect(q, 0x3D, 0x37, 0x42, 0x3C);
        if (func_00191330(g_00425228, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425228);
            func_00191450(up, g_00425230);
        } else if (func_00191330(g_00425238, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425238);
            func_00191450(up, g_00425240);
        } else if (func_00191330(g_00425268, c) != 0 || func_00191330(q, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425258);
            layer_rect(r, 0x4A, 0x3B, 0x4B, 0x3C);
            func_00191450(up, r);
            layer_rect(r, 0x4D, 0x46, 0x59, 0x47);
            func_00191450(up, r);
        } else {
            layer_rect(q, 0x1E, 0x32, 0x3C, 0x50);
            layer_rect(r, 0x50, 0x28, 0x78, 0x5A);
            if (func_00191330(q, c) != 0) {
                on |= 2;
                func_00191450(up, g_00425258);
            } else if (func_00191330(r, c) != 0) {
                on |= 2;
                func_00191450(up, g_00425258);
            }
        }
    } else if (layer == 1) {
        u8 *grid = g_005BF440 + bank * 0x98D0;

        if (func_00191330(g_00425260, c) != 0) {
            on |= 0x41;
            func_00191450(grid, g_00425268);
            layer_rect(r, 0x32, 0x32, 0x3C, 0x50);
            func_00191450(grid, r);
            layer_rect(r, 0x50, 0x28, 0x64, 0x5A);
            func_00191450(grid, r);
        }
        if (func_00191330(g_00425230, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425228);
        } else if (func_00191330(g_00425240, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425238);
        }
        if (func_00191330(g_00425248, c) != 0) {
            on |= 4;
            func_00191450(grid + 0x3D20, g_00425250);
        }
    } else {
        u8 *up = g_005BF440 + bank * 0x98D0 + 0x1E90;

        if (func_00191330(g_00425250, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425248);
        }
    }
    return on;
}

/* 0x00191DE0, 0x6F4 bytes, matching. The same for the castle map of stage kind 3. */
u8 func_00191DE0(int bank, int layer, u8 *c)
{
    u8 r[4];
    u8 on = 0;

    if (layer <= 0) {
        u8 *grid, *up;

        on |= 0xC0;
        grid = g_005BF440 + bank * 0x98D0;
        layer_rect(r, 0x50, 0x41, 0x73, 0x5A);
        func_001914F0(grid, g_00425270, r, c);
        layer_rect(r, 0x5A, 0x5B, 0x73, 0x7D);
        func_001914F0(grid, g_00425270, r, c);
        layer_rect(r, 0x46, 0x6E, 0x5A, 0x7D);
        func_001914F0(grid, g_00425270, r, c);
        layer_rect(r, 0x37, 0x6E, 0x73, 0x87);
        func_001914F0(grid, g_00425278, r, c);
        layer_rect(r, 0x50, 0x4B, 0x5A, 0x5A);
        func_001914F0(grid, g_00425278, r, c);
        layer_rect(r, 0x5A, 0x4B, 0x73, 0x87);
        func_001914F0(grid, g_00425278, r, c);
        layer_rect(r, 0x64, 0x5A, 0x7D, 0x7D);
        func_001914F0(grid, g_00425280, r, c);
        layer_rect(r, 0x41, 0x5B, 0x59, 0x7D);
        func_001914F0(grid, g_00425280, r, c);
        layer_rect(r, 0x41, 0x4B, 0x59, 0x87);
        func_001914F0(grid, g_00425288, r, c);
        up = grid + 0x1E90;
        if (func_00191330(g_00425290, c) != 0) {
            on |= 2;
            func_00191450(up, g_004252E8);
            func_00191450(up, g_004252F0);
            layer_rect(r, 0x53, 0x5B, 0x5A, 0x5D);
            if (func_00191330(r, c) != 0)
                on &= 0x7F;
        } else if (func_00191330(g_00425298, c) != 0) {
            on |= 2;
            func_00191450(up, g_004252E8);
            func_00191450(up, g_004252F0);
        } else if (func_00191330(g_004252A0, c) != 0) {
            on |= 2;
            func_00191450(up, g_004252D8);
            func_00191450(up, g_004252F0);
            layer_rect(r, 0x56, 0x67, 0x5A, 0x6D);
            if (func_00191330(r, c) != 0)
                on &= 0x7F;
        } else if (func_00191330(g_004252A8, c) != 0) {
            on |= 2;
            func_00191450(up, g_004252D0);
            layer_rect(r, 0x58, 0x67, 0x5C, 0x6D);
            if (func_00191330(r, c) != 0)
                on &= 0x7F;
        }
    } else if (layer == 1) {
        u8 *grid = g_005BF440 + bank * 0x98D0;
        u8 *mid = grid + 0x1E90, *top;

        func_001914F0(mid, g_004252E8, g_004252D0, c);
        func_001914F0(mid, g_004252E8, g_004252D8, c);
        func_001914F0(mid, g_004252E8, g_004252E0, c);
        func_001914F0(mid, g_004252D0, g_004252D8, c);
        func_001914F0(mid, g_004252D0, g_004252E0, c);
        if (func_00191330(g_004252E8, c) != 0) {
            layer_rect(r, 0x50, 0x65, 0x64, 0x66);
            func_00191450(mid, r);
        }
        if (func_00191330(g_004252B0, c) != 0 || func_00191330(g_00425290, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425290);
        } else if (func_00191330(g_004252C8, c) != 0 || func_00191330(g_004252A8, c) != 0) {
            on |= 1;
            func_00191450(grid, g_004252A8);
        }
        if (func_00191330(g_004252B8, c) != 0 || func_00191330(g_00425298, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425298);
        }
        if (func_00191330(g_004252C0, c) != 0 || func_00191330(g_004252A0, c) != 0) {
            on |= 1;
            func_00191450(grid, g_004252A0);
        }
        top = grid + 0x3D20;
        if (func_00191330(g_004252F8, c) != 0) {
            on |= 4;
            layer_rect(r, 0x51, 0x5A, 0x62, 0x64);
            func_00191450(top, r);
            layer_rect(r, 0x51, 0x64, 0x59, 0x6B);
            func_00191450(top, r);
        } else if (func_00191330(g_00425300, c) != 0) {
            on |= 4;
            layer_rect(r, 0x53, 0x64, 0x63, 0x6B);
            func_00191450(top, r);
        }
    } else {
        u8 *up = g_005BF440 + bank * 0x98D0 + 0x1E90;

        on |= 2;
        func_00191450(up, g_004252F8);
        func_00191450(up, g_00425300);
    }
    return on;
}

/* 0x001924E0, 0x4F0 bytes, matching. The same for the castle map of stage kind 5. */
u8 func_001924E0(int bank, int layer, u8 *c)
{
    u8 r[4];
    u8 on = 0;

    if (layer <= 0) {
        u8 *grid, *up;

        on |= 0x40;
        if (layer == -1)
            on |= 0x80;
        else if (func_00191330(g_00425318, c) == 0)
            on |= 0x80;
        grid = g_005BF440 + bank * 0x98D0;
        if (func_00191330(g_00425308, c) != 0) {
            layer_rect(r, 0xA1, 0x3B, 0xAA, 0x5A);
            func_001913B0(grid, r);
            layer_rect(r, 0x8C, 0x3B, 0x96, 0x47);
            func_001913B0(grid, r);
            layer_rect(r, 0x8C, 0x2F, 0xAA, 0x3B);
            func_001913B0(grid, r);
        }
        func_001914F0(grid, g_00425338, g_00425340, c);
        func_001914F0(grid, g_00425338, g_00425350, c);
        func_001914F0(grid, g_00425348, g_00425340, c);
        layer_rect(r, 0x8C, 0x59, 0xAC, 0x66);
        func_001914F0(grid, g_00425338, r, c);
        layer_rect(r, 0x80, 0x5A, 0x96, 0x66);
        func_001914F0(grid, g_00425340, r, c);
        layer_rect(r, 0x80, 0x30, 0x8C, 0x5B);
        func_001914F0(grid, g_00425340, r, c);
        layer_rect(r, 0x76, 0x5A, 0x96, 0x70);
        func_001914F0(grid, g_00425348, r, c);
        layer_rect(r, 0x76, 0x3A, 0x8C, 0x5A);
        func_001914F0(grid, g_00425348, r, c);
        func_001914F0(grid, g_00425350, r, c);      /* (the same rectangle again) */
        if (func_00191330(g_00425348, c) != 0 || func_00191330(g_00425338, c) != 0) {
            layer_rect(r, 0x97, 0x4D, 0x98, 0x4E);
            func_00191450(grid, r);
        }
        up = grid + 0x1E90;
        if (func_00191330(g_00425318, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425318);
            func_00191450(up, g_00425320);
        } else if (func_00191330(g_00425310, c) != 0) {
            on |= 2;
            func_00191450(up, g_00425318);
        }
    } else if (layer == 1) {
        u8 *grid = g_005BF440 + bank * 0x98D0;

        if (func_00191330(g_00425318, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425318);
            func_00191450(grid, g_00425310);
        } else if (func_00191330(g_00425320, c) != 0) {
            on |= 1;
            func_00191450(grid, g_00425318);
        }
        layer_rect(r, 0x96, 0x47, 0xA0, 0x4A);
        if (func_00191330(g_00425328, c) != 0 || func_00191330(r, c) != 0) {
            on |= 4;
            func_00191450(grid + 0x3D20, g_00425330);
        }
    } else {
        u8 *grid = g_005BF440 + bank * 0x98D0, *up;

        func_00191450(grid, g_00425358);
        func_00191450(grid, g_00425360);
        on |= 3;
        up = grid + 0x1E90;
        func_00191450(up, g_00425328);
        if (func_00191330(g_00425328, c) == 0) {
            layer_rect(r, 0x95, 0x47, 0x99, 0x48);
            func_001913B0(up, r);
        }
    }
    return on;
}

/* 0x001929D0, 0x578 bytes, matching. The same for the castle map of stage kind 6. */
u8 func_001929D0(int bank, int layer, u8 *c)
{
    u8 q[4], r[4];
    u8 on = 0;

    if (layer <= 0) {
        u8 *grid, *up;

        on |= 0xC0;
        grid = g_005BF440 + bank * 0x98D0;
        layer_rect(r, 0x28, 0x25, 0x3C, 0x31);
        func_001914F0(grid, g_00425368, r, c);
        layer_rect(q, 0x46, 0x40, 0x4F, 0x4B);
        layer_rect(r, 0x30, 0x42, 0x3B, 0x57);
        func_001914F0(grid, q, r, c);
        layer_rect(q, 0x46, 0x4B, 0x4F, 0x56);
        layer_rect(r, 0x30, 0x35, 0x3B, 0x50);
        func_001914F0(grid, q, r, c);
        func_001914F0(grid, g_00425370, g_00425378, c);
        func_001914F0(grid, g_00425370, g_00425388, c);
        func_001914F0(grid, g_00425380, g_00425378, c);
        layer_rect(r, 0x28, 0x4F, 0x46, 0x5C);
        func_001914F0(grid, g_00425370, r, c);
        layer_rect(r, 0x1C, 0x50, 0x32, 0x5C);
        func_001914F0(grid, g_00425378, r, c);
        layer_rect(r, 0x1C, 0x26, 0x28, 0x51);
        func_001914F0(grid, g_00425378, r, c);
        layer_rect(r, 0x12, 0x50, 0x32, 0x66);
        func_001914F0(grid, g_00425380, r, c);
        layer_rect(r, 0x12, 0x30, 0x28, 0x50);
        func_001914F0(grid, g_00425380, r, c);
        func_001914F0(grid, g_00425388, r, c);      /* (the same rectangle again) */
        if (func_00191330(g_00425380, c) != 0 || func_00191330(g_00425370, c) != 0) {
            layer_rect(r, 0x33, 0x43, 0x34, 0x44);
            func_00191450(grid, r);
        }
        func_001913B0(grid, g_00425390);
        layer_rect(q, 0x28, 0x46, 0x50, 0x50);
        if (func_00191330(q, c) != 0) {
            layer_rect(r, 0x3E, 0x47, 0x50, 0x4F);
            func_00191450(grid, r);
        }
        up = grid + 0x1E90;
        if (func_00191330(g_004253A0, c) != 0) {
            on |= 2;
            func_00191450(up, g_004253A0);
            func_00191450(up, g_004253A8);
        } else if (func_00191330(g_00425398, c) != 0) {
            on |= 2;
            func_00191450(up, g_004253A0);
        }
    } else if (layer == 1) {
        u8 *grid = g_005BF440 + bank * 0x98D0;

        if (func_00191330(g_004253A0, c) != 0) {
            on |= 1;
            func_00191450(grid, g_004253A0);
            func_00191450(grid, g_00425398);
        } else if (func_00191330(g_004253A8, c) != 0) {
            on |= 1;
            func_00191450(grid, g_004253A0);
        }
        layer_rect(r, 0x32, 0x3D, 0x3C, 0x40);
        if (func_00191330(g_004253B0, c) != 0 || func_00191330(r, c) != 0) {
            on |= 4;
            func_00191450(grid + 0x3D20, g_004253B8);
        }
    } else {
        u8 *grid = g_005BF440 + bank * 0x98D0, *up;

        func_00191450(grid, g_004253C0);
        func_00191450(grid, g_004253C8);
        on |= 3;
        up = grid + 0x1E90;
        func_00191450(up, g_004253B0);
        if (func_00191330(g_004253B0, c) == 0) {
            layer_rect(r, 0x31, 0x3D, 0x35, 0x3E);
            func_001913B0(up, r);
        }
    }
    return on;
}

/* 0x00193450, 0x80 bytes, matching. Whether object `o` (its cell +0x1E, its grid +0x1C) is inside
 * the rectangle of layer `layer` (0x70000B90, one per bank) and on a clear cell. */
int func_00193450(u32 layer, u8 *o)
{
    u32 b = 0x18 >> layer & 1;

    if (func_00191330((u8 *)PS2_PTR(0x70000B90) + b * 4, o + 0x1E) == 0)
        return 0;
    return func_001912E0(g_005BF440 + b * 0x98D0 + o[0x1C] * 0x1E90, o[0x1E], o[0x1F]) != 0;
}

/* ---- Routes between provinces (0x0018DA60) and the link tests of its last two neighbours ---- */

/* 0x0022CC10, 0x10 bytes, matching. Link 0: the same cell. */
int func_0022CC10(u8 *map, u8 *out, u8 *in, int arg)
{
    (void)map;
    (void)arg;
    *(u16 *)out = *(u16 *)in;
    return 1;
}

/* 0x0022CC70, 0xC4 bytes, matching. Link `arg` of the province in cell `in` (byte +0xA + arg of its
 * record; 0xFF none): the linked province's cell. 0 when there is none. */
int func_0022CC70(u8 *map, u8 *out, u8 *in, int arg)
{
    u8 *e = province_at(map, in), *p;
    u32 link;

    if (e == 0)
        return 0;
    link = PTR(e, 0)[arg + 10];
    if (link == 0xFF)
        return 0;
    p = PTR(map, 0x50) + link * 0x88;
    if (p == 0)
        return 0;
    *(u16 *)out = *(u16 *)(PTR(p, 0) + 4);
    return 1;
}

typedef struct {             /* one province of a route table */
    u16 cost : 12;
    u16 step : 4;            /* the first step to take */
} RouteTo;
#define FIELD_CELL(map, x, y) (((x) > 0x1F || (y) > 0x1F) ? 0 : ((u32 *)PS2_PTR(U32(map, 4)))[(x) + (y) * 0x20])
/* The first steps: 1-8 the directions, 9 and 10 the province's links. */
typedef enum { ROUTE_NONE = -1, ROUTE_SAME, ROUTE_FIRST, ROUTE_LAST = 10 } RouteStep;
/* Puts province `v` at place `pos` of the heap (`at`: each province's place). */
static inline void heap_put(u8 *heap, u8 *at, u8 pos, u8 v)
{
    heap[pos] = v;
    at[v] = pos;
}

/* 0x0018DA60, 0x5F8 bytes, matching. Side `side`'s routes from province `e0` (Dijkstra with a binary heap):
 * for each province its cost (low 12 bits) and the first step to take (high 4 bits: the
 * neighbour 1-10 left from e0) in the side's table (+8 / +0xC, a row of +0x54 u16 per province).
 * Neighbours 1-8 are the eight directions (passable when the record's direction flag +0x18 has the
 * side's bit, cost 2 / 3; with only bit 0, 0x100 more); 9 and 10 are the province's links. */
void func_0018DA60(u8 *map, u8 *e0, int side)
{
    FieldMap *m = (FieldMap *)map;
    u8 start = (FieldProv *)e0 - SW2E_PGET(FieldProv *, m->prov);
    RouteTo *dist = (RouteTo *)SW2E_PGET(u16 *, m->dist[side]) + start * m->n;
    u8 mask = g_004251F0[side];
    u8 *heap = func_00102D30(m->n);
    u8 *at = func_00102D30(m->n);
    u8 cnt = 0;
    RouteStep i;

    func_001185E0((u8 *)dist, m->n * 2, 0xFF);
    func_001185E0(at, m->n, 0xFF);
    at[start] = cnt;
    heap[cnt] = start;
    cnt++;
    dist[start].cost = 0;
    dist[start].step = 0;
    while (cnt > 0) {
        u8 cur = heap[0];
        u16 cost = dist[cur].cost;
        u16 step = dist[cur].step;
        FieldProv *e = &SW2E_PGET(FieldProv *, m->prov)[cur];

        cnt--;
        at[cur] = 0xFF;
        if (cnt > 0) {
            u8 v = heap[cnt];
            u16 c = dist[v].cost;
            u8 pos = 0;
            int k = 1;

            heap[0] = v;
            while (k < cnt) {
                u8 b = k;
                u8 w = heap[b];
                u16 cw = dist[w].cost;

                if (k < cnt - 1) {
                    u8 b2 = k + 1;
                    u8 w2 = heap[b2];
                    u16 c2 = dist[w2].cost;

                    if (c2 < cw) {
                        b = b2;
                        w = w2;
                        cw = c2;
                    }
                }
                if (cw >= c)
                    break;
                heap_put(heap, at, pos, w);
                pos = b;
                k = (u8)(pos * 2 + 1);
            }
            heap_put(heap, at, pos, v);
        }
        for (i = ROUTE_FIRST; i <= ROUTE_LAST; i++) {
            int d = g_0042A290[i];
            FieldProv *to;
            u16 add, c;
            u8 no;

            if (d >= 0 && d < 8) {
                u8 open = e->open[d];
                CellXZ cell;

                if (open & mask)
                    add = (u16)g_004251E0[d];
                else if (open & 1)
                    add = (u16)g_004251E0[d] + 0x100;
                else
                    continue;
                cell.xz = SW2E_PGET(FieldRec *, e->rec)->cell.xz;
                cell.b[0] = cell.b[0] + g_00424EF0[d];
                cell.b[1] = cell.b[1] + g_00424F10[d];
                to = grid_at(m, cell.b);
            } else {
                STEPREC *s = &g_0042A2E0[i];
                CellXZ cell;

                cell.xz = SW2E_PGET(FieldRec *, e->rec)->cell.xz;
                if (((StepFn)PS2_FUNC(s->fn))(map, &cell.xz, &cell.xz, s->arg) == 0)
                    to = 0;
                else
                    to = grid_at(m, cell.b);
                if (to == 0)
                    continue;
                add = 2;
            }
#ifdef SW2E_PC
            /* a passable direction with no province there: the original updates entry
             * (0 - base) / 0x88 past the row (and its heap place past the n bytes it
             * allocated); the PC skips it */
            if (to == 0 || (u8)(to - SW2E_PGET(FieldProv *, m->prov)) >= m->n)
                continue;
#endif
            c = cost + add;
            no = to - SW2E_PGET(FieldProv *, m->prov);
            if (c < dist[no].cost) {
                u8 pos = at[no];

                dist[no].cost = c;
                dist[no].step = (u8 *)e == e0 ? i : step;
                if (pos == 0xFF) {
                    pos = cnt;
                    cnt++;
                }
                while (pos > 0) {
                    u8 up = (pos - 1) / 2;
                    u8 w = heap[up];

                    if (dist[w].cost < c)
                        break;
                    heap_put(heap, at, pos, w);
                    pos = up;
                }
                heap_put(heap, at, pos, no);
            }
        }
    }
    func_00102EC0(heap);
    func_00102EC0(at);
}

typedef int (*FieldLink)(u8 *map, u8 *out, u8 *in, int arg);
#define FIELD_LINK(i) ((FieldLink)PS2_FUNC(*(u32 *)PS2_PTR(0x0042A2E0 + (i) * 8)))
#define FIELD_LINK_ARG(i) (*(int *)PS2_PTR(0x0042A2E4 + (i) * 8))

/* The province on the other side of link `slot` of province pe (0 when none). */
static inline u32 random_u16(void) { g_7000015C = g_7000015C * 0x41C64E6D + 0x3039; return (u16)(g_7000015C >> 16); }
static u32 field_linked(u8 *map, u32 pe, int slot)
{
    u16 at = *(u16 *)PS2_PTR(*(u32 *)PS2_PTR(pe) + 4);

    if (FIELD_LINK(slot)(map, (u8 *)&at, (u8 *)&at, FIELD_LINK_ARG(slot)) == 0)
        return 0;
    return FIELD_CELL(map, (u32)(at & 0xFF), (u32)(at >> 8));
}

/* A byte of two 4-bit fields. */
typedef struct {
    u8 lo : 4, hi : 4;
} RouteCell16;

typedef union {
    u8 b;
    RouteCell16 f;
} RouteByte;

/* A gate's exit (bit 7 open, the neighbour slot, the gate there) and its mark in a walk. */
typedef struct {
    u8 slot : 4, gate : 3, open : 1;
} GateExit;

typedef struct {
    u8 reached : 1, first : 3, rest : 4;
} GateFlags;

extern int g_00429FD0[][16];             /* per slot: the slot seen from its neighbour's (none < 0 or > 10) */

/* 0x0022BF40, 0x428 bytes, matching. From gate `gate` of its province, a breadth-first walk over the gates
 * of the province and its neighbours (gate records 0x10 bytes; byte +0xC of each of a gate's four
 * exits: bit 7 open, low 4 the neighbour slot, bits 4-6 the gate there; table 0x00429FD0 maps a
 * slot seen from a slot): `dist` (0x80 bytes, slot * 8 + gate) gets the step counts, `flags` bit 0
 * reached and bits 1-3 the first exit taken. */
#ifndef SW2E_PC
#pragma push
#pragma opt_propagation off
void func_0022BF40(u8 *map, u32 gate, u8 *flags, u8 *dist)
{
    u16 c[2];
    RouteByte e0;
    u16 c2[2];
    RouteByte e;
    RouteByte queue[0x60];
    GateFlags *pf;
    u8 *pd;
    int count;
    GateExit *x;
    u32 k;
    u8 level;
    int g;
    int gg;
    int t;
    u8 next;
    int need;
    int head;
    STEPREC *st;
    int *to;
    struct {
        Prov *prov;
        RouteByte *hp;               /* the queue entry in hand */
    } w;
    int slot;
    RouteByte *tail;
    GateFlags *from;
    u32 mask;
    MapCellsV *m = (void *)map;
    u8 *links;
    Prov *nb;

    count = 0;
    head = 0;
    slot = 0;
    func_00118850(flags, 0x80);
    func_001185E0(dist, 0x80, 0xFF);
    c[0] = *(u16 *)(gate + 8);
    w.prov = (Prov *)province_at_m(m, (u8 *)c);
    g = (((u8 *)gate - w.prov->links) / 0x10) & 0xFF;
    e0.f.lo = slot;
    e0.f.hi = g;
    queue[0].b = e0.b;
    count++;
    ((GateFlags *)(flags + slot * 8 + g))->reached = 1;
    (dist + slot * 8)[g] = 0;
    if (count != 0) {
    w.hp = queue;
    tail = queue + count;
    mask = g_004251F0[0];
    do {
        level = (dist + slot * 8)[g];
        slot = w.hp->f.lo;
        g = w.hp->f.hi;
            st = &g_0042A2E0[slot];
        c2[0] = w.prov->rec->cell;
        if (((StepFn)st->fn)(map, c2, c2, st->arg) == 0)
            nb = 0;
        else
            nb = (Prov *)province_at_m(m, (u8 *)c2);
        links = nb->links + g * 0x10;
        from = (GateFlags *)(flags + slot * 8 + g);
        k = 0;
        to = g_00429FD0[slot];
        do {
            x = (GateExit *)(links + k + 0xC);
            if (!x->open)
                goto next;
            need = g_0042A290[x->slot];
            if (need >= 0 && need < 8 && (mask & nb->open[need]) == 0)
                goto next;
            t = to[x->slot];
            if (t < 0 || t >= 0xB)
                goto next;
            gg = x->gate;
            next = level + 1;
            pd = dist + t * 8 + gg;
            if (next < *pd) {
                *pd = next;
                pf = (GateFlags *)(flags + t * 8 + gg);
                pf->reached = 1;
                pf->first = head == 0 ? (u8)k : from->first;
                e.f.lo = t;
                e.f.hi = gg;
                count++;
                tail->b = e.b;
                tail++;
            }
next:
            k++;
        } while (k < 4);
        head++;
        w.hp++;
    } while (head != count);
    }
}
#pragma pop
#else
void func_0022BF40(u8 *map, u32 gate, u8 *flags, u8 *dist)
{
    u8 queue[0x60], mask = *(u8 *)PS2_PTR(0x004251F0);
    u16 cell = *(u16 *)PS2_PTR(gate + 8);
    u32 prov = FIELD_CELL(map, (u32)(cell & 0xFF), (u32)(cell >> 8));
    u32 g = ((u32)((int)(gate - *(u32 *)PS2_PTR(prov + 4)) / 0x10)) & 0xFF;
    u32 prev_off = 0, prev_g = g;
    int k = 0, count = 1;

    func_00118850(flags, 0x80);
    func_001185E0(dist, 0x80, 0xFF);
    queue[0] = (u8)((g & 0xF) << 4);
    flags[g] = (flags[g] & 0xFE) | 1;
    dist[g] = 0;
    do {
        u8 level = dist[prev_off + prev_g];
        u32 slot = queue[k] & 0xF, gi = queue[k] >> 4, nb, gates, j;

        prev_g = gi;
        prev_off = slot * 8;
        nb = field_linked(map, prov, (int)slot);
        gates = *(u32 *)PS2_PTR(nb + 4);
        for (j = 0; j < 4; j++) {
            u8 b = *(u8 *)PS2_PTR(gates + gi * 0x10 + j + 0xC);
            int s, d, t;

            if ((b & 0x80) == 0)
                continue;
            s = b & 0xF;
            d = *(int *)PS2_PTR(0x0042A290 + s * 4);
            if (!(d < 0 || d > 7 || (mask & *(u8 *)PS2_PTR(nb + d + 0x18)) != 0))
                continue;
            t = *(int *)PS2_PTR(0x00429FD0 + slot * 0x40 + s * 4);
            if (t < 0 || t >= 0xB)
                continue;
            {
                u32 gg = (b & 0x7F) >> 4, v;
                u8 *pd = &dist[t * 8 + gg], *pf;

                if ((u8)(level + 1) < *pd) {
                    *pd = (u8)(level + 1);
                    pf = &flags[t * 8 + gg];
                    *pf = (*pf & 0xFE) | 1;
                    v = k == 0 ? j : (u32)((flags[prev_off + gi] & 0xF) >> 1);
                    count++;
                    *pf = (*pf & 0xF1) | (u8)((v & 7) << 1);
                    queue[count - 1] = (u8)((t & 0xF) | (gg << 4));
                }
            }
        }
        k++;
    } while (k != count);
}
#endif

/* 0x0022BC70, 0x2CC bytes, matching. Province a's gate distances: a walk from each of its gates (+0x1D of
 * its info: their count), then for each link slot the shortest steps to the neighbour's gates
 * (+0x20 + slot * 8 + gate) and, in the map's gate table (+0xF4, a row of 0x80 per gate from the
 * province's first, +0x1E), each gate's extra steps over that shortest (high 4 bits). */
#ifndef SW2E_PC
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
void func_0022BC70(u8 *map, u32 a)
{
    u8 *src;
    int s;
    Prov *nb;
    MapCellsV *m = (void *)map;
    u8 *row;
    u32 gi;
    u32 h;
    u16 c[2];
    int o;
    u8 buf[0x400];
    u32 k;
    u32 j;
    Prov *pe;
    u32 g;
    u8 *ga;
    u8 **links;
    RouteCell16 *dst;
    STEPREC *st;
    u8 *out;
    u8 best;
    u8 *b;

    pe = (Prov *)(m->list + a * 0x88);
    gi = 0;
    if (pe->rec->n_gates != 0) {
        o = 0;
        b = buf;
        links = &pe->links;
        do {
            ga = *links + o;
            func_0022BF40(map, (u32)ga, m->gate_table + (ga - m->links) / 0x10 * 0x80, b);
            gi++;
            o += 0x10;
            b += 0x80;
        } while (gi < pe->rec->n_gates);
    }
    for (s = 0; s < 0xB; s++) {
        st = &g_0042A2E0[s];
        c[0] = pe->rec->cell;
        if (((StepFn)st->fn)(map, c, c, st->arg) == 0)
            nb = 0;
        else
            nb = (Prov *)province_at_m(m, (u8 *)c);
        if (nb != 0) {
            out = (u8 *)pe + s * 8 + 0x20;
            j = 0;
            if (nb->rec->n_gates != 0) {
                do {
                    best = 0xFF;
                    h = 0;
                    if (pe->rec->n_gates != 0) {
                        b = buf + s * 8 + j;
                        do {
                            if (*b < best)
                                best = *b;
                            h++;
                            b += 0x80;
                        } while (h < pe->rec->n_gates);
                    }
                    out[j] = best;
                    j++;
                } while (j < nb->rec->n_gates);
            }
            g = 0;
            if (pe->rec->n_gates != 0) {
                row = buf;
                do {
                    src = row + s * 8;
                    dst = (RouteCell16 *)(m->gate_table + (pe->rec->first_gate + g) * 0x80 + s * 8);
                    k = 0;
                    if ((*(ProvRec *volatile *)&nb->rec)->n_gates != 0) {
                        do {
                            dst[k].hi = src[k] - out[k];
                            k++;
                        } while (k < nb->rec->n_gates);
                    }
                    g++;
                    row += 0x80;
                } while (g < pe->rec->n_gates);
            }
        }
    }
}
#pragma pop
#else
void func_0022BC70(u8 *map, u32 a)
{
    u32 pe = U32(map, 0x50) + a * 0x88;
    u8 *pp = (u8 *)PS2_PTR(pe), buf[0x40C];
    u32 n = *(u8 *)PS2_PTR(*(u32 *)pp + 0x1D), gi, slot, j;

    for (gi = 0; gi < n; gi++) {
        u32 ga = *(u32 *)(pp + 4) + gi * 0x10;

        func_0022BF40(map, ga, (u8 *)PS2_PTR(U32(map, 0xF4) + (u32)((int)(ga - U32(map, 0x5C)) / 0x10) * 0x80),
                      buf + gi * 0x80);
        n = *(u8 *)PS2_PTR(*(u32 *)pp + 0x1D);
    }
    for (slot = 0; slot < 0xB; slot++) {
        u32 nb = field_linked(map, pe, (int)slot), m;

        if (nb == 0)
            continue;
        for (j = 0; j < *(u8 *)PS2_PTR(*(u32 *)PS2_PTR(nb) + 0x1D); j++) {
            u8 best = 0xFF;

            for (gi = 0; gi < *(u8 *)PS2_PTR(*(u32 *)pp + 0x1D); gi++)
                if (buf[gi * 0x80 + slot * 8 + j] < best)
                    best = buf[gi * 0x80 + slot * 8 + j];
            pp[0x20 + slot * 8 + j] = best;
        }
        for (gi = 0; gi < *(u8 *)PS2_PTR(*(u32 *)pp + 0x1D); gi++) {
            u16 first = *(u16 *)PS2_PTR(*(u32 *)pp + 0x1E);

            for (m = 0; m < *(u8 *)PS2_PTR(*(u32 *)PS2_PTR(nb) + 0x1D); m++) {
                u8 *t = (u8 *)PS2_PTR(U32(map, 0xF4) + (first + gi) * 0x80 + slot * 8 + m);

                *t = (u8)((*t & 0xF) | (u8)((buf[gi * 0x80 + slot * 8 + m] - pp[0x20 + slot * 8 + m]) << 4));
            }
        }
    }
}
#endif

/* The sides of a cell. */
typedef enum { SIDE_NONE = -1, SIDE_0, SIDE_1, SIDE_2, SIDE_3 } Side;

#pragma push
#pragma opt_strength_reduction off

/* 0x00214FC0, 0x3F4 bytes, matching. For each named province (+0x55 of them, entries of 4 bytes from +0x10:
 * province, owner, x, y), the 1000-unit cell of its gate: the first side whose flag (0x11) is set
 * gives the neighbouring cell; in it the first free sub-cell (bit clear in both provinces' rows
 * +0x18) along the side, from the middle outwards; else a random free one of the neighbour's. The
 * owner byte is the province's (+0x17) in mode 1, else 0xFF. */
void func_00214FC0(u8 *map)
{
#ifndef SW2E_PC
    MapCellsV *m = (void *)map;
#define MAP_LIST m->list
#define MAP_NAMED m->n_named
#else
    u8 *m = map;
#define MAP_LIST PTR(map, 0x50)
#define MAP_NAMED U8(map, 0x55)
#endif
    u8 i;
    u8 *ent;
    u8 c[2];
    u8 *pe;
    u8 *nb;
    u8 *rec;
    Side side;
    int dir;
    short t;
    short b;
    short *pa;
    short a;
    short *pb;
    int f1;
    short hi;
    short lo;
    u32 x;
    int f2;
    u32 w;
    u32 r;

    i = 0;
    if (MAP_NAMED > 0) do {
        ent = map + i * 4 + 0x10;
        pe = MAP_LIST + ent[0] * 0x88;
        if (g_00669F6C[0] == 1)
            ent[1] = pe[0x17];
        else
            ent[1] = 0xFF;
        dir = 8;
        for (side = 0; side < 4; side++) {
            dir = side * 2;
            if ((pe + dir)[0x18] & 0x11)
                break;
        }
        if (side == 0 || side == 2) {
            pa = &a;
            pb = &b;
        } else {
            pa = &b;
            pb = &a;
        }
        if ((u32)side < 2) {
            hi = 4;
            lo = 0;
        } else {
            hi = 0;
            lo = 4;
        }
        rec = PTR(pe, 0);
        t = 0;
        *(u16 *)c = U16(rec, 4);
        c[0] = c[0] + g_00424EF0[dir];
        c[1] = c[1] + g_00424F10[dir];
        nb = province_at_m(m, c);
        for (;; t++) {
            if (t > 2) {
                r = (u32)(u16)RANDOM() % 0x19;
                *pa = 0;
                *pb = 0;
                for (;;) {
                    x = *pa;
                    w = (PTR(nb, 0) + *pb)[0x18];
                    if ((w & (1 << x)) == 0) {
                        if (r == 0)
                            goto done;
                        r--;
                    }
                    if (++*pa == 5) {
                        *pa = 0;
                        if (++*pb == 5)
                            *pb = 0;
                    }
                }
            }
            if (t != 0) {
                b = t + 2;
                if (b < 5) {
                    a = hi;
                    w = (PTR(pe, 0) + *pb)[0x18];
                    f1 = (w & (1 << *pa)) == 0;
                    a = lo;
                    x = *pa;
                    w = (PTR(nb, 0) + *pb)[0x18];
                    f2 = (w & (1 << x)) == 0;
                    if (f1 && f2)
                        break;
                }
            }
            b = 2 - t;
            a = hi;
            w = (PTR(pe, 0) + *pb)[0x18];
            f1 = (w & (1 << *pa)) == 0;
            a = lo;
            x = *pa;
            w = (PTR(nb, 0) + *pb)[0x18];
            f2 = (w & (1 << x)) == 0;
            if (f1 && f2)
                break;
        }
done:
        ent[2] = *pa + c[0] * 5;
        ent[3] = *pb + c[1] * 5;
        i++;
    } while (i < MAP_NAMED);
#undef MAP_LIST
#undef MAP_NAMED
}
#pragma pop

/* 0x0018E350, 0x368 bytes, matching. After the link `dir` from `cell` changed: the free gates on that
 * border (the west or north side of the pair, direction bit = 1 across x) take the new state of
 * 0x0018ED40; shown ones (0x20) open or close the doors when it differs from their bit. */
static void func_0018E350(u8 *cell, int dir)
{
#ifndef SW2E_PC
    struct { u8 pad[0x10A]; u8 n; u8 pad2; u8 *list; } *m = (void *)g_0045D2F0;
    u32 n = m->n;
#define GATES_M m->list
#else
    u8 *m = g_0045D2F0;
    u32 n = U8(m, 0x10A);
#define GATES_M PTR(m, 0x10C)
#endif
    u8 *a, *b, *g;
    union { u16 v; u8 b[2]; } at;
    u8 d[2], side;
    int k, r;

    a = province_at((u8 *)m, cell);
    d[0] = cell[0] + g_00424EF0[dir];
    d[1] = cell[1] + g_00424F10[dir];
    b = province_at((u8 *)m, d);
    if (a == 0 || b == 0)
        return;
    if (dir < 4) {
        at.v = *(u16 *)cell;
    } else {
        at.v = *(u16 *)d;
        dir = (dir + 4) & 7;
    }
    switch (dir) {
    case 0:
        side = 0;
        break;
    case 2:
        side = 1;
        break;
    default:
        return;
    }
    for (k = 0; k < n; k++) {
        g = GATES_M + k * 0xC;
        if (U8(g, 0xB) != 0xFF || (U8(g, 10) & 0x40) != 0 || (U8(g, 10) & 1) != side
            || U8(g, 8) != at.b[0] || U8(g, 9) != at.b[1])
            continue;
        r = func_0018ED40(g);
        if ((U8(PTR(g_0045D2F0, 0x10C) + (u32)k * 0xC, 10) & 0x20) != 0) {
            if (gate_moves(k, r))
                func_0018E6C0(r);
        } else {
            gate_bit_i(k, r);
        }
    }
}

/* The larger / smaller of two cell coordinates, as a byte. */
#define MAXB(a, b) ((u8)((b) > (a) ? (b) : (a)))
#define MINB(a, b) ((u8)((b) > (a) ? (a) : (b)))

/* 0x0022B9B0, 0x2C0 bytes, matching. Marks the provinces around the pair `cell` / `next` (one cell out,
 * from max - 1 to min + 1) in the map's set at +0xA0 (80 bytes); when the set has one, its first
 * index goes to +0xF0 (0x0022B820) and routes are to be rebuilt (+0x56 bit 7). */
static void func_0022B9B0(u8 *map, u8 *cell, u8 *next)
{
#ifndef SW2E_PC
    MapCellsV *m = (void *)map;
#define PROV_LIST m->list
#else
    u8 *m = map;
#define PROV_LIST PTR(map, 0x50)
#define province_at_v province_at
#endif
    u8 c[2];
    u8 *e;
    u32 i;
    u8 x0, z0, x1, z1;

    x0 = MAXB(next[0], cell[0]) - 1 > 0 ? MAXB(next[0], cell[0]) - 1 : 0;
    z0 = MAXB(next[1], cell[1]) - 1 > 0 ? MAXB(next[1], cell[1]) - 1 : 0;
    x1 = MINB(next[0], cell[0]) + 1 > 0x1F ? 0x1F : MINB(next[0], cell[0]) + 1;
    z1 = MINB(next[1], cell[1]) + 1 > 0x1F ? 0x1F : MINB(next[1], cell[1]) + 1;
    for (c[1] = z0; c[1] <= z1; c[1]++) {
        for (c[0] = x0; c[0] <= x1; c[0]++) {
            e = province_at_v(m, c);
            if (e != 0) {
                i = ((e - PROV_LIST) / 0x88) & 0xFF;
                (map + (i >> 3))[0xA0] |= (u8)(1 << (i & 7));
            }
        }
    }
    if (func_0022B820(PS2_ADDR(map + 0xA0), (int *)(map + 0xF0)) != 0)
        map[0x56] |= 0x80;
#undef PROV_LIST
#ifdef SW2E_PC
#undef province_at_v
#endif
}

/* 0x002D6B50, 0xC bytes, matching. The current map's +0x68 value (a count). */
u32 func_002D6B50(void)
{
    return *(u32 *)(g_0045D2F0 + 0x68);
}
