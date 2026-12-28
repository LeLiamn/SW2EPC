/*
 * cam_route_misc.c - debug camera pad controls, distance to two points with zone boxes and the map's
 * route test cache.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_CAM_ROUTE_MISC_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

float sqrtf(float x);
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

void func_0029E070(u8 *cam, float *move);        /* moves the camera? (reads a0, a1) */
int func_001F3CF0(float *from, float *to);       /* a straight path test? (reads a0, a1) */

void func_0017AFA0(u8 *cam);
void func_0017BB10(u8 *cam);
int func_001811A0(u8 *obj, float *out, float *points, int *use_boxes, int *zone, u8 *boxes,
                  int which);
int func_0018D180(u8 *map, u32 *key, int *result);
void func_0018D2E0(u8 *map, u32 *key, int result);
u32 func_0018D500(u8 *map, u32 *key);

/* A pad (see pad.c). */
typedef struct {
    u8 unknown_00[4];
    u8 raw[0x20];                        /* 0x04 the state read (4, 5: the right stick) */
    u8 unknown_24[0x24];
    u16 held[2];                         /* 0x48 */
    u16 pressed[2];                      /* 0x4C */
    u8 unknown_50[0x14];
    u8 open, connected;                  /* 0x64 */
    u8 unknown_66[0x22];
} PadRec;
extern PadRec g_00500700[2];
typedef enum { PAD_NO, PAD_YES } PadAnswer;
static inline PadAnswer pad_open(void)
{
    return (g_00500700[0].open & 1) == 0 ? PAD_NO : PAD_YES;
}
static inline PadAnswer pad_read(void)
{
    return (g_00500700[0].connected & 1) == 1 ? PAD_YES : PAD_NO;
}
/* Pad 1 plugged in and ready. */
static inline PadAnswer pad_on(void)
{
    return pad_open() == PAD_NO ? PAD_NO : pad_read();
}
static inline u8 same_u8(u8 v)
{
    return v;
}
#define PAD_STICK(k) ((u8)(pad_on() == PAD_NO ? same_u8(0x80) : g_00500700[0].raw[k]))
#define PAD_HELD() ((u16)(pad_on() == PAD_NO ? 0 : g_00500700[0].held[0]))

/* (the same, as func_0017BB10 has it) */
static inline int pad_ready(void)
{
    return (g_00500700[0].open & 1) ? (g_00500700[0].connected & 1) == 1 : 0;
}
static inline u16 pad_held(void)
{
    return pad_ready() ? g_00500700[0].held[0] : 0;
}
static inline u8 pad_stick(int k)
{
    return pad_ready() == 0 ? 0x80 : g_00500700[0].raw[k];
}

typedef struct {
    float x, y, z, w;
} Point;

/* The first unit: the free camera keeps its offsets and its turn angle there? */
typedef struct {
    u8 unknown_00[0x40];
    float side, height;      /* +0x40 */
    u8 unknown_48[0xC];
    float yaw;               /* +0x54 */
} FirstUnit;
extern u8 g_00574DE0[];

#define BF(b, o) (*(float *)((b) + (o)))

/* `a` brought back into (-pi, pi]. */
#define TURN_WRAP(a) (3.14159274f < (a) ? (a) - 6.28318548f \
                      : -3.14159274f >= (a) ? 6.28318548f + (a) : (a))

/* The angle of (x, z), the arguments set in this order. */
#ifndef SW2E_PC
static inline float heading(float x, float z)
{
    float r;

    asm {
        .set noreorder
        mfc1 $9, x
        qmtc2 $9, vf1
        mfc1 $9, z
        qmtc2 $9, vf2
        vcallms 0x30
        qmfc2.i $9, vf1
        mtc1 $9, r
        .set reorder
    }
    return r;
}
#else
#define heading(x, z) f_angle(x, z)
#endif

/* 0x0017AFA0, 0xB6C bytes, matching. Free camera controls on pad 1: buttons 0x1000 / 0x4000 ask
 * func_0029E070 for a vertical move (only while the view is not too steep), 0x8000 / 0x2000 turn
 * (0x00574E34), 4 / 8 tilt cam+0x224 (between 16 and 40 degrees), 0x20 calls func_003E8770, and
 * the left stick moves the offsets 0x00574E20 / 0x00574E24 by 2 per frame. */
void func_0017AFA0(u8 *cam)
{
    float view[4], back[4], turn[4][4];
    Point move = { 0.0f }, shift = { 0.0f };
    float a, len;
    u8 lx = PAD_STICK(4), ly = PAD_STICK(5);
    FirstUnit *u = (FirstUnit *)g_00574DE0;
    float speed = 4.0f;

    v4_sub(view, cam + 0x1D0, cam + 0x1C0);
    len = v_dist(view, PS2_PTR(0x700000C0));
    v4_div(view, view, len);
    if ((PAD_HELD() & 0x1000) && view[1] < 0.99f)
        move.z = 1.0f;
    else if ((PAD_HELD() & 0x4000) && view[1] > 0.12f)
        move.z = -0.9921875f;

    /* a shift along the view turned about Y: the shift stays 0 in the original, so this adds
     * nothing */
    v4_sub(back, cam + 0x1D0, cam + 0x1C0);
    v4_scale(back, back, -1.0f);
    m4_unit(turn);
    a = heading(back[0], back[2]);
    m4_turn_y(turn, turn, a);
    m4_apply(&shift, turn, &shift);
    v4_scale(&shift, &shift, speed);
    v4_add(cam + 0x1C0, &shift, cam + 0x1C0);
    v4_add(cam + 0x1D0, &shift, cam + 0x1D0);
    func_0029E070(cam, &move.x);

    v4_sub(view, cam + 0x1D0, cam + 0x1C0);
    len = v_dist(view, PS2_PTR(0x700000C0));
    v4_div(view, view, len);
    if (PAD_HELD() & 0x8000) {
        move.x = -1.0f;
        a = u->yaw + 0.017453292f;
        u->yaw = TURN_WRAP(a);
    } else if (PAD_HELD() & 0x2000) {
        move.x = 1.0f;
        a = u->yaw - 0.017453292f;
        u->yaw = TURN_WRAP(a);
    }

    if ((PAD_HELD() & 4) && 180.0f * (2.0f * BF(cam, 0x224)) / 3.14159274f < 40.0f) {
        BF(cam, 0x224) = BF(cam, 0x224) + 0.0017453294f;
        BF(cam, 0x224) = BF(cam, 0x224) > 0.0f ? BF(cam, 0x224) : 0.0f;
    } else if ((PAD_HELD() & 8) && 180.0f * (2.0f * BF(cam, 0x224)) / 3.14159274f > 16.0f) {
        BF(cam, 0x224) = BF(cam, 0x224) - 0.0017453294f;
        BF(cam, 0x224) = BF(cam, 0x224) > 3.14159274f ? 3.14159274f : BF(cam, 0x224);
    }

    if (PAD_HELD() & 0x20)
        func_003E8770();

    if (lx != 0x80 && ly != 0x80) {
        int x = PAD_STICK(4) - 0x80;
        int y = -(PAD_STICK(5) - 0x80);

        if (x < -0x40 && u->side < 100.0f)
            u->side += 2.0f;
        if (x > 0x40 && u->side > -100.0f)
            u->side -= 2.0f;
        if (y < -0x40 && u->height < 140.0f)
            u->height += 2.0f;
        if (y > 0x40 && u->height > 80.0f)
            u->height -= 2.0f;
    }
}

/* 0x0017BB10, 0x2F4 bytes, matching. The two-player version: buttons 4 / 8 of pad 1 turn the angle
 * 0x00574E34 by one degree (the view direction and the stick are read but not used). */
void func_0017BB10(u8 *cam)
{
    float view[4];
    Point move = { 0.0f }, shift = { 0.0f };
    FirstUnit *u;
    float a, len;

    (void)pad_stick(4);                  /* (read, not used) */
    (void)pad_stick(5);
    u = (FirstUnit *)g_00574DE0;
    v4_sub(view, cam + 0x1D0, cam + 0x1C0);
    len = v_dist(view, PS2_PTR(0x700000C0));
    v4_div(view, view, len);
    if (pad_held() & 4) {
        move.x = -1.0f;
        a = u->yaw + 0.017453292f;
        u->yaw = TURN_WRAP(a);
    } else if (pad_held() & 8) {
        move.x = 1.0f;
        a = u->yaw - 0.017453292f;
        u->yaw = TURN_WRAP(a);
    }
}

/* A place on the map (x, z). */
typedef struct { float x, z; } MapPlace;

static inline void place_to_vec(float *v, const MapPlace *p)
{
    v[0] = p->x;
    v[1] = 0.0f;
    v[2] = p->z;
    v[3] = 1.0f;
}

/* Whether map cell `c` (x, z) is in a box (x0, z0, x1, z1); in one of four boxes. */
#define IN_BOX(b, c) ((b)[0] <= (c)[0] && (c)[0] <= (b)[2] && (b)[1] <= (c)[1] && (c)[1] <= (b)[3])
#define IN_BOXES(b, c) (IN_BOX(b, c) || IN_BOX((b) + 4, c) || IN_BOX((b) + 8, c) || IN_BOX((b) + 12, c))

/* 0x001811A0, 0x640 bytes, matching. The smaller squared ground distance from the object's position
 * (obj+0x28 when `which`, else obj+0x30: x, z) to the two points `points` (two vec4). Normal
 * objects only measure points whose zone is 0; on zoned maps (obj+0x80 bit 0x4000000) the position
 * is taken into its zone (func_001911D0) and a point counts when it is in the same zone, or (when
 * use_boxes[i]) when the position's cell is in one of that point's four boxes. *out gets the
 * distance (the limit is scratchpad 0x70000170 when nothing counts); returns whether it is under
 * the limit. Objects with bit 0x8000 only record that in bit 0x10000, clear *out and return 1. */
int func_001811A0(u8 *obj, float *out, float *points, int *use_boxes, int *zone, u8 *boxes,
                  int which)
{
    MapPlace pos;
    float at[4];
    float d0, d1;
    u32 flags;

    if (which != 0)
        *(u64 *)&pos = *(u64 *)(obj + 0x28);
    else
        *(u64 *)&pos = *(u64 *)(obj + 0x30);
    d1 = *(float *)PS2_PTR(0x70000170);
    d0 = d1;
    if ((*(u32 *)(obj + 0x80) & 0x4000000) != 0) {
        u8 small[2], cell[2];
        int region;

        cell[0] = (int)pos.x / 5000;
        cell[1] = (int)pos.z / 5000;
        small[0] = (int)pos.x / 1000;
        small[1] = (int)pos.z / 1000;
        region = func_00190D60(cell);
        if (region > 0)
            func_001911D0(at, (float *)&pos);
        else
            place_to_vec(at, &pos);
        if (region == zone[0])
            d0 = v_distxz2(at, points);
        else if (use_boxes[0] != 0 && IN_BOXES(boxes, small))
            d0 = v_distxz2(at, points);
        if (region == zone[1])
            d1 = v_distxz2(at, points + 4);
        else if (use_boxes[1] != 0 && IN_BOXES(boxes + 0x10, small))
            d1 = v_distxz2(at, points + 4);
    } else {
        place_to_vec(at, &pos);
        if (zone[0] == 0)
            d0 = v_distxz2(at, points);
        if (zone[1] == 0)
            d1 = v_distxz2(at, points + 4);
    }
    *out = f_min(d0, d1);
    flags = *(u32 *)(obj + 0x80);
    if ((flags & 0x8000) != 0) {
        if (*out >= *(float *)PS2_PTR(0x70000170))
            *(u32 *)(obj + 0x80) = flags & ~0x10000;
        else
            *(u32 *)(obj + 0x80) = flags | 0x10000;
        *out = 0.0f;
    } else if (*out >= *(float *)PS2_PTR(0x70000170)) {
        return 0;
    }
    return 1;
}

/*
 * The route test cache of a map: 64 entries of 0x20 bytes at map+0x100 (PS2 address), 87 hash
 * buckets (u8 first entry, 0xFF = none) at map+0x104, and a use order from map+0x108 (oldest) to
 * map+0x109 (newest). Entry:
 *   +0x00 address of the byte that points to this entry in its bucket chain
 *   +0x04 address of the byte that points to it in the use order
 *   +0x08 key hash (func_0018D010)
 *   +0x0C next entry in the bucket, +0x0D next newer entry (0xFF = none)
 *   +0x0E bit 0 used, bit 1 the key's flag bit 0, bit 2 the cached answer
 *   +0x10 from (x, z), +0x18 to (x, z)
 * A key (u32 key[4]): from, to (PS2 addresses of x, z pairs), flags (1: radius test, 2: cached),
 * radius (float).
 */
/* An entry of the route cache: two lists of numbers, each entry keeping the address of the byte that
 * names it (0xFF ends a list). */
typedef struct {
    ps2ptr bucket_link;      /* +0x00: the byte naming it in its bucket's list */
    ps2ptr age_link;         /* +0x04: the byte naming it in the use order */
    u32 hash;                /* +0x08 */
    u8 next;                 /* +0x0C: the next of its bucket */
    u8 newer;                /* +0x0D: the next in the use order */
    u8 used : 1;             /* +0x0E */
    u8 flag : 1;             /* the key's flag 1 */
    u8 answer : 1;
    u8 : 5;
    u8 unknown_0F;
    u64 from, to;            /* +0x10 */
} RouteEntry;

/* The cache's part of the map. */
typedef struct {
    u8 unknown_000[0x100];
    ps2ptr entry;            /* +0x100 */
    ps2ptr bucket;           /* +0x104: 0x57 first numbers */
    u8 oldest, newest;       /* +0x108 */
} RouteCache;
#define RC_ENTRY(m, i) (&((RouteEntry *)PS2_PTR((m)->entry))[i])
#define RC_BYTE(a) (*(u8 *)PS2_PTR(a))

/* Moves entry `i` (`e`) to the newest end of the use order. */
static inline void rc_make_newest(RouteCache *m, RouteEntry *e, u8 i)
{
    {
        RouteEntry *list = (RouteEntry *)PS2_PTR(m->entry);
        list[e->newer].age_link = e->age_link;
    }
    RC_BYTE(e->age_link) = e->newer;
    e->age_link = PS2_ADDR(&RC_ENTRY(m, m->newest)->newer);
    e->newer = 0xFF;
    RC_BYTE(e->age_link) = i;
    m->newest = i;
}


/* 0x0018D010, 0x88 bytes, matching. A key's hash: the sum of the first two words, minus (one less than)
 * the second's, xored with 0x1895F7C2 for flag 1. */
static u32 func_0018D010(u32 *k)
{
    u32 h = 0;

    h += (int)(*(u64 *)PS2_PTR(k[0]) >> 32);
    h += (int)(*(u64 *)PS2_PTR(k[0]) & 0xFFFFFFFF);
    h += ~(int)(*(u64 *)PS2_PTR(k[1]) >> 32);
    h += ~(int)(*(u64 *)PS2_PTR(k[1]) & 0xFFFFFFFF);
    if (k[2] & 1)
        h ^= 0x1895F7C2;
    return h;
}

/* 0x0018D0A0, 0x60 bytes, matching. Whether two keys are the same. */
static int func_0018D0A0(u32 *a, u32 *b)
{
    if (*(unsigned long long *)PS2_PTR(a[0]) != *(unsigned long long *)PS2_PTR(b[0]))
        return 0;
    if (*(unsigned long long *)PS2_PTR(a[1]) != *(unsigned long long *)PS2_PTR(b[1]))
        return 0;
    return ((a[2] ^ b[2]) & 1) == 0;
}

/* 0x0018D180, 0x158 bytes, matching. Looks the key up in the cache (at most 65 entries of its bucket): when
 * found, makes the entry the newest, sets *result to its answer and returns 1; else 0. */
int func_0018D180(u8 *map, u32 *key, int *result)
{
    RouteCache *m = (RouteCache *)map;
    u32 h = func_0018D010(key);
    u8 i = ((u8 *)PS2_PTR(m->bucket))[h % 0x57];
    u8 n = 0;

    while (i != 0xFF) {
        RouteEntry *e;

        if (n > 0x40)
            return 0;
        e = RC_ENTRY(m, i);
        if (e->used && e->hash == h) {
            u32 k[3];

            k[0] = PS2_ADDR(&e->from);
            k[1] = PS2_ADDR(&e->to);
            k[2] = e->flag != 0;
            if (func_0018D0A0(key, k) != 0) {
                if (e->newer != 0xFF)
                    rc_make_newest(m, e, i);
                *result = e->answer != 0;
                return 1;
            }
        }
        n++;
        i = e->next;
    }
    return 0;
}

/* 0x0018D2E0, 0x17C bytes, matching. Stores the key and its answer in the oldest entry: the entry becomes
 * the newest, leaves its old bucket and heads the key's bucket. */
void func_0018D2E0(u8 *map, u32 *key, int result)
{
    RouteCache *m = (RouteCache *)map;
    u8 i = m->oldest;
    RouteEntry *e = RC_ENTRY(m, i);
    u32 h;

    rc_make_newest(m, e, i);                /* (done even when it is the newest already) */
    if (e->used) {
        if (e->next != 0xFF)
            RC_ENTRY(m, e->next)->bucket_link = e->bucket_link;
        RC_BYTE(e->bucket_link) = e->next;
    }
    h = func_0018D010(key);
    e->from = *(u64 *)PS2_PTR(key[0]);
    e->to = *(u64 *)PS2_PTR(key[1]);
    e->flag = (key[2] & 1) ? 1 : 0;
    e->answer = result ? 1 : 0;
    e->used = 1;
    e->hash = h;
    e->bucket_link = m->bucket + h % 0x57;
    e->next = RC_BYTE(e->bucket_link);
    if (e->next != 0xFF)
        RC_ENTRY(m, e->next)->bucket_link = PS2_ADDR(&e->next);
    RC_BYTE(e->bucket_link) = i;
}

/* A cell of the map (5000 units a side). */
typedef struct {
    u8 x, z;
} MapCell;

/* The map as the route test reads it. */
typedef struct {
    float x, z;              /* where the part's own coordinates start */
    u32 unknown_08[2];
} MapPart;
typedef struct {
    u32 unknown_00;
    ps2ptr cells;            /* +0x04: 32 x 32 record addresses */
    u8 unknown_08[0x70];
    MapPart part[1];         /* +0x78 */
} RouteMap;

/* The record of cell `c`, or 0. */
static inline u8 *map_cell(RouteMap *map, const MapCell *c)
{
    if (c == 0 || c->x < 0 || c->x >= 0x20 || c->z < 0 || c->z >= 0x20)
        return 0;
    return (u8 *)PS2_PTR(((ps2ptr *)PS2_PTR(map->cells))[c->x + c->z * 0x20]);
}

#define MAP_PART(m, p) ((MapPart *)((u8 *)(m) + (p) * 0x10 + 0x78))

/* 0x0018D500, 0x4A4 bytes, matching. Whether one can go straight from key[0] to key[1] (x, z pairs) on the
 * map: both ends are taken into their part's coordinates (part offset at map + part * 0x10 +
 * 0x78, ground height func_001934E0); between two parts the lower end is first raised to the other
 * end's height and must stay above the ground there (func_001F2B70). Then the path test
 * func_001F4580, or with key flag 1 a test that stops `radius` (key[3]) short of the target.
 * Key flag 2: answers come from / go to the route cache. */
u32 func_0018D500(u8 *map, u32 *key)
{
    MapCell cell, goal;
    int result;
    Point a, b, c;
    float mid[4], way[4], step[4];
    RouteMap *m = (RouteMap *)map;
    int cached = (key[2] & 2) != 0;
    float *from, *to, d2, d, rest;
    Point *s, *t, *src, *hi;
    u8 *r, *q;
    int clear;
    u8 part, last;

    if (cached && func_0018D180(map, key, &result) != 0)
        return result;
    from = PS2_LOADP(float *, &key[0]);
    to = PS2_LOADP(float *, &key[1]);
    cell.x = (int)from[0] / 5000;
    cell.z = (int)from[1] / 5000;
    goal.x = (int)to[0] / 5000;
    goal.z = (int)to[1] / 5000;
    r = map_cell(m, &cell);
    if (r == 0)
        return 0;
    q = map_cell(m, &goal);
    if (q == 0)
        return 0;
    part = PS2_LOADP(u8 *, r)[9];
    last = PS2_LOADP(u8 *, q)[9];

    a.x = from[0] - MAP_PART(m, part)->x;
    a.y = 0.0f;
    a.z = from[1] - MAP_PART(m, part)->z;
    a.w = 1.0f;
    a.y = func_001934E0(part);
    a.w = 1.0f;
    b.x = to[0] - MAP_PART(m, last)->x;
    b.y = 0.0f;
    b.z = to[1] - MAP_PART(m, last)->z;
    b.w = 1.0f;
    b.y = func_001934E0(last);
    b.w = 1.0f;

    if (part == last) {
        s = &a;
        t = &b;
    } else {
        if (part > last) {
            src = &b;                       /* b raised to a's height */
            hi = &a;
            s = hi;
            t = &c;
        } else if (part < last) {
            src = &a;                       /* a raised to b's height */
            hi = &b;
            s = &c;
            t = hi;
        }
        v4_copy(&c, src);
        c.y = hi->y;
        if (func_001F2B70((u8 *)&c) <= hi->y)
            return 0;
    }

    d2 = v_distxz2(s, t);
    if (d2 < 0.010000001f)
        return 1;
    if ((key[2] & 1) == 0) {
        result = func_001F4580(&s->x, &t->x);
    } else {
        d = v_sqrt(d2);
        rest = d - *(float *)&key[3];
        if (rest < 0.1f) {
            result = func_001F3CF0(&s->x, &t->x);
        } else {
            v4_sub(way, t, s);
            v4_scale(step, way, rest / d);
            v4_add(mid, s, step);
            clear = func_001F4580(&s->x, mid) != 0;
            if (clear)
                clear = func_001F3CF0(mid, &t->x) != 0;
            result = clear;
        }
    }
    if (cached)
        func_0018D2E0(map, key, result);
    return result;
}
