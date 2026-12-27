/*
 * small_missing.c - small functions the generator left out because their callers declare them in
 * different ways (pointer or int results, missing arguments): getters of fixed objects, field
 * setters and wrappers. Written by hand from the machine code; the callers were brought in line.
 */

#define SW2E_FILE_SMALL_MISSING_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"
float func_002B9DC0(float a, float b);

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00747930[];                 /* Empire relations state (reward cards) */
extern u8 g_007A219C[], g_007A21B0[], g_007A21C4[], g_007A21D8[], g_007A21EC[], g_007A2200[];
extern u8 g_007A2214[], g_007A2228[], g_007A223C[], g_007A2264[], g_007A2278[], g_007A228C[];
extern u8 g_007A22A0[];                 /* window animation records, 0x14 bytes each */
extern u8 g_00772674[], g_00772678[];
typedef struct { u32 file[4]; } TextFiles;
typedef struct { u32 count; u32 off[1]; } TextFile;   /* a text file: count, offsets */
extern TextFiles g_005BBF18;              /* battle text files: [0] system, [1] scenario */
extern int g_0045D2F0;                  /* ($gp -0x7900) */

/* 0x0017E060, 0x1C bytes, matching. Plays a music track once. */
void func_0017E060(int track)
{
    func_0017DF30(track, 1);
}

/* 0x0021A630, 0xC bytes, matching. */
u8 *func_0021A630(void)
{
    return g_00747930;
}

/* 0x0022CD70, 0x28 bytes, matching. */
int func_0022CD70(u8 *a, u8 *b)
{
    return func_0022C690(g_0045D2F0, PS2_ADDR(a), (unsigned long long *)b);
}

/* 0x0022F450, 0x54 bytes, matching. Text number `text` of the scenario text file, into `to`. */
void func_0022F450(char *to, u32 text)
{
    u8 *b = (u8 *)&g_005BBF18;
    TextFile *file = (TextFile *)PS2_PTR(*(u32 *)(b + 4));
    u32 *tab = file->off;

    if (text < file->count)
        func_0022F120(b, (u8 *)to, (u8 *)file + tab[text], 0, 0);
}

/* 0x0022F4B0, 0x54 bytes, matching. The same from the system text file. */
void func_0022F4B0(char *to, u32 text)
{
    u8 *b = (u8 *)&g_005BBF18;
    TextFile *file = (TextFile *)PS2_PTR(*(u32 *)b);
    u32 *tab = file->off;

    if (text < file->count)
        func_0022F120(b, (u8 *)to, (u8 *)file + tab[text], 0, 0);
}

/* A flag byte: the original writes its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

/* 0x002454E0, 0x24 bytes, matching. A unit hit by a fire attack: burning (flag 8), 500 frames. */
void func_002454E0(u8 *u, u8 *hit)
{
    (void)hit;
    ((Bits8 *)(u + 0x19E))->f3 = 1;
    *(u16 *)(u + 0x15E) = 500;
}

/* 0x00245510, 0xC bytes, matching. A unit hit by a stunning attack: 500 frames. */
void func_00245510(u8 *u, u8 *hit)
{
    (void)hit;
    *(u16 *)(u + 0x192) = 500;
}

/* 0x002872B0, 0x24 bytes, matching. */
void func_002872B0(void)
{
    g_00772674[0] = 0;
    g_00772674[1] = 0;
    g_00772674[2] = 0;
    *(int *)g_00772678 = 0;
}

/* 0x0029D200, 0xC bytes, matching. */
u32 func_0029D200(u8 *state, u32 i)
{
    return state[i + 0xD];
}

/* 0x002A85C0, 0x8 bytes, matching. */
int func_002A85C0(int officer)
{
    (void)officer;
    return 0;
}

/* 0x002D6F80, 0x8 bytes, matching. */
int func_002D6F80(u16 a, u16 b)
{
    (void)a;
    (void)b;
    return 0;
}

/* 0x002D6F90, 0x8 bytes, matching. */
int func_002D6F90(u16 a, u8 *o, u8 *pos, int side, u32 f)
{
    (void)a;
    (void)o;
    (void)pos;
    (void)side;
    (void)f;
    return 0;
}


/* 0x00380E80, 0x24 bytes, matching. Draws a picture at full strength. */
void func_00380E80(int pic, int o, int x, int y)
{
    func_00380EB0(1.0f, pic, o, x, y, 0);
}

/* 0x003AEF30, 0x104 bytes, matching. A frame (0x003B5970) with two pictures and a number (0x002CD780)
 * between them: the battle phase's counter box. */
void func_003AEF30(int n)
{
    func_003B5970(0x160, 0x34, 0, 0xD0, 0x14, 0x80, 1);
    func_001ABEA0(func_0030D7D0(), 7, 0x178, 0x32, 0, 0x80, 0x18, 0, 0x48, 0x80, 0x18, 0x80, 1, 0);
    func_002CD780(n, 0, 0x1E2, 0x38, 0, 0xC, 0xC, 0x80, 1);
    func_001ABEA0(func_0030D7D0(), 7, 0x1E1, 0x32, 0, 0x80, 0x18, 0, 0xD8, 0x80, 0x18, 0x80, 1, 0);
}

/* 0x003EF930, 0x48 bytes, matching. Draws digit `digit` (8 x 12 pixels from the font picture, row 0x151 of
 * `pic`). The height in t2 is passed through untouched from the callers in the original (they
 * leave 0xC there); written out here. */
void func_003EF930(int pic, int digit, int x, int y, int z, int alpha)
{
    func_001ABEA0((u8 *)PS2_PTR(pic), 0x151, x, y, z, 8, 0xC, digit * 8, 0, 8, 0xC, 0x80, alpha, 0);
}

/* 0x00211BF0, 0x3BC bytes. View `v` (0x290-byte records at 0x0073DA28) of the battle map:
 * keeps the centre (+0x238 / +0x23C) within 20,000 x 10,000 world units of the target
 * (+0x240 / +0x244) at scale +0x220, places the picture (+0x248 / +0x24C), and with `scissor`
 * writes the two corners into the current packet (+0x1860 / +0x1870) as GS XYZ values (VU0
 * vftoi4: x 16). The second view's top is 192 lines lower. */
void func_00211BF0(int v, int scissor)
{
    u8 *r = (u8 *)PS2_PTR(0x0073DA28 + v * 0x290);
    float *f = (float *)(r + 0x238);       /* 0x0073DC60 + v * 0x290 */
    float s = f[0];
    float c;

    c = f[8];
    if (c < (f[6] + 0.0f) - s * 40.0f * 500.0f)
        f[6] = s * 20000.0f + c + 0.0f;
    else if (s * 40.0f * 500.0f + f[6] + 0.0f < c)
        f[6] = (c + 0.0f) - s * 20000.0f;
    f[4] = (496.0f - f[0] * 120.0f * 0.5f) - f[6] * f[1];
    s = f[0];
    if (f[9] < (f[7] + 0.0f) - s * 20.0f * 500.0f)
        f[7] = s * 10000.0f + f[9] + 0.0f;
    else if (s * 20.0f * 500.0f + f[7] + 0.0f < f[9])
        f[7] = (f[9] + 0.0f) - s * 10000.0f;
    f[5] = f[7] * f[1] + f[0] * 120.0f * 0.5f + 52.0f;
    if (v == 1)
        *(float *)PS2_PTR(0x0073DF04) += 192.0f;
    if (scissor != 0) {
        u8 *pk = (u8 *)PS2_PTR(*(int *)(r + *(int *)PS2_PTR(0x70000150) * 4));
        int x, y, z = (int)(65527.0f * 16.0f);

        x = (int)((f[4] + 1792.0f) * 16.0f);
        y = (int)((((f[5] + 0.0f) - f[3] * f[0]) * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
        *(unsigned long long *)(pk + 0x1860) =
            (unsigned long long)(long long)(z >> 4) << 32 | (unsigned long long)(long long)x
            | (unsigned long long)(long long)y << 16;
        x = (int)((f[2] * f[0] + f[4] + 0.0f + 1792.0f) * 16.0f);
        y = (int)((f[5] * 1.1666666f * 0.5f + 1936.0f) * 16.0f);
        *(unsigned long long *)(pk + 0x1870) =
            (unsigned long long)(long long)(z >> 4) << 32 | (unsigned long long)(long long)x
            | (unsigned long long)(long long)y << 16;
    }
}

/* Hidden items of the battlefield (0xC60-byte records from 0x00796040; free list at $gp
 * 0x0045D5D4, the placed ones linked from 0x0045D5CC, 0x0045D5D0 of them; item kinds at
 * 0x007991C0, 0x60 bytes each, 0x0045D5D8 of them). */
#define HID_REC(k) ((u8 *)PS2_PTR(0x00796040 + (k) * 0xC60))
#define HID_FREE (*(int *)PS2_PTR(0x0045D5D4))
#define HID_COUNT (*(int *)PS2_PTR(0x0045D5D0))
#define HID_KINDS (*(u32 *)PS2_PTR(0x0045D5D8))
#define SPAD_RANDOM (*(u32 *)PS2_PTR(0x7000015C))

/* 0x002BFD30, 0x23C bytes. Picks the item hidden in object `o` (its record +10): the first kind
 * whose size threshold (+8) the object's largest box side reaches and whose chance (+4, a share
 * of what is left) the random draw takes, else the last kind; then links the record at a random
 * place of the placed list. */
void func_002BFD30(u8 *o)
{
    u8 *rec = HID_REC(o[10]);
    u8 *box = func_001FF140(*(u16 *)((u8 *)PS2_PTR(*(int *)o) + 0x54));
    float dx = *(float *)(box + 0x20) - *(float *)(box + 0x10);
    float dy = *(float *)(box + 0x24) - *(float *)(box + 0x14);
    float dz = *(float *)(box + 0x28) - *(float *)(box + 0x18);
    float side = dx > dy ? dx : dy, left = 1.0f;
    u32 k = 0;
    u8 *kind = (u8 *)PS2_PTR(0x007991C0);
    int n, *link;

    if (dz > side)
        side = dz;
    if (HID_KINDS > 1) {
        do {
            if (*(float *)(kind + 8) <= side) {
                float c = *(float *)(kind + 4) - left;

                if (c < 0.0f)
                    c = -c;
                if (c < 0.0001f)
                    break;
                c = *(float *)(kind + 4) * 100.0f / left;
                SPAD_RANDOM = SPAD_RANDOM * 0x41C64E6D + 0x3039;
                if ((SPAD_RANDOM >> 16) % 100 < (u32)c)
                    break;
                left -= *(float *)(kind + 4);
            }
            k = (k + 1) & 0xFF;
            kind += 0x60;
        } while (k + 1 < HID_KINDS);
    }
    rec[5] = (u8)k;
    *(float *)(rec + 0xC) = func_002B9DC0(*(float *)(kind + 0x50), *(float *)(kind + 0x54));
    rec[4] = 0;
    if (HID_COUNT + 1 == 0) {
        n = 0;
    } else {
        SPAD_RANDOM = SPAD_RANDOM * 0x41C64E6D + 0x3039;
        n = (int)(SPAD_RANDOM >> 16) % (HID_COUNT + 1);
    }
    link = (int *)PS2_PTR(0x0045D5CC);
    for (; n != 0; n--)
        link = (int *)PS2_PTR(*link);
    *(int *)(rec + 0x14) = PS2_ADDR(o);
    *(int *)(rec + 0x10) = *link;
    *link = PS2_ADDR(rec + 0x10);
    HID_COUNT++;
}

typedef struct {
    u8 b[0xC60];
} HiddenRec;
extern HiddenRec g_00796040[];
extern int g_0045D5D4;                  /* ($gp) the first free record */

/* 0x002C1080, 0x19C bytes, matching. Map object kind handler (table 0x00440120 slot 3): for an object of
 * kind 0x8F, events 1 / 3 hide an item in it (when it has none and a record is free), events 0 / 2
 * take it out again (freeing its picture). 1 when handled. */
int func_002C1080(u8 *o, u8 ev)
{
    switch (ev) {
    case 0:
    case 2:
        if (o[0x6B] == 0x8F) {
            o[0x69] |= 7;
        } else {
            u8 *h = (u8 *)func_0027E660(o);

            o[0x69] &= 0xF8;
            func_001F5420(0);
            if (h != 0) {
                u8 *rec = &g_00796040[h[10]].b[0];

                if (*(int *)(rec + 8) != 0) {
                    func_001AE090((u8 *)PS2_PTR(*(int *)(rec + 8)));
                    *(int *)(rec + 8) = 0;
                }
                rec[4] = 0;
            }
        }
        return 1;
    case 3:
    case 1:
        if (o[0x6B] == 0x8F && func_0027E660(o) == 0 && g_0045D5D4 != 0) {
            u8 *it;
            int r;

            o[0x69] |= 7;
            func_001F52D0();
            it = (u8 *)func_0027E990(0xF, o, ev);
            if (it == 0)
                return 0;
            r = g_0045D5D4;
            g_0045D5D4 = *(int *)PS2_PTR(r);
            it[10] = (u8)((HiddenRec *)PS2_PTR(r) - g_00796040);
            func_002BFD30(it);
            return 1;
        }
    }
    return 0;
}

typedef struct { int x0, y0, x1, y1; } MapRect;
typedef struct { int x, y; } MapPoint;
typedef struct { float x, y; } __attribute__((aligned(8))) MapPos;

extern int g_00669DB8[], g_00669DD4[], g_00669F98[];
extern MapRect g_00440960[];             /* the closed areas' rectangles */
extern const MapPoint g_00440A90[];            /* their exit points */

/* Whether `p` lies strictly inside rectangle `r`. */
static inline int pos_in_rect(MapPos *p, MapRect *r)
{
    if (p->x > (float)r->x0 && p->x < (float)r->x1 && p->y > (float)r->y0 && p->y < (float)r->y1)
        return 1;
    return 0;
}

/* Point `e` into `out`. */
static inline void pos_set(MapPos *out, const MapPoint *e)
{
    float x = (float)e->x;
    float y = (float)e->y;

    out->x = x;
    out->y = y;
}

#define IN_AREA(k) pos_in_rect(&p, &g_00440960[k])
#define LEAVE_BY(k)                      \
    {                                    \
        pos_set((MapPos *)out, &g_00440A90[k]);    \
        return 1;                        \
    }

/* 0x00291F10, 0xB78 bytes, matching. Where a unit standing on the map cell (+0x46, +0x47; 1,000 units a
 * cell, its centre) heads on the battlefields that have closed areas (the stage kind of the
 * battle's map, 0x001941C0: 1, 2, 3, 5, 6): inside one of an area's rectangles it gets that area's
 * exit point and 1; else its own position and 0. */
int func_00291F10(u8 *u, float *out)
{
    MapPos p;
    int map, in;

    if (g_00669DB8[0] != 2)
        map = g_00669DD4[0];
    else
        map = g_00669DD4[g_00669F98[0] % 5];
    map = func_001941C0(map);
    p.x = (float)(int)u[0x46] * 1000.0f + 500.0f;
    p.y = (float)(int)u[0x47] * 1000.0f + 500.0f;
    switch (map) {
    case 1:
        if (IN_AREA(0))
            LEAVE_BY(0);
        in = IN_AREA(1) || IN_AREA(2) || IN_AREA(3);
        if (in)
            LEAVE_BY(1);
        break;
    case 2:
        in = IN_AREA(4) || IN_AREA(5) || IN_AREA(6);
        if (in)
            LEAVE_BY(2);
        in = IN_AREA(7) || IN_AREA(8);
        if (in)
            LEAVE_BY(3);
        break;
    case 3:
        in = IN_AREA(9) || IN_AREA(10) || IN_AREA(11) || IN_AREA(12);
        if (in)
            LEAVE_BY(4);
        break;
    case 5:
        in = IN_AREA(13) || IN_AREA(14) || IN_AREA(15);
        if (in)
            LEAVE_BY(5);
        break;
    case 6:
        in = IN_AREA(16) || IN_AREA(17) || IN_AREA(18);
        if (in)
            LEAVE_BY(6);
        break;
    case 0: case 4:                     /* every kind has its place in the original's jump table */
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37:
    case 38:
        break;
    }
    *(MapPos *)out = p;
    return 0;
}

#ifdef SW2E_PC
extern ps2ptr g_0045D7FC_a;              /* (small data) the screen textures */
#define g_0045D7FC ((u8 *)PS2_PTR(g_0045D7FC_a))
#else
extern u8 *g_0045D7FC;
#endif

/* 0x003B4F50, 0x8C bytes, matching. Draws icon `k` (24 x 23 pixels; six to a row, two rows) of the picture
 * at $gp 0x0045D7FC, in its first (`set` 0, row 0xF) or second set (row 0x10). */
void func_003B4F50(u32 set, int k, int x, int y, int z, int alpha)
{
    int c = k;

    if (k >= 6)
        c -= 6;
    func_001ABEA0(g_0045D7FC, set == 0 ? 0xF : 0x10, x, y, z,
                  0x18, 0x18, c * 0x18, k >= 6 ? 0x18 : 0, 0x18, 0x17, 0x80, alpha, 0);
}
