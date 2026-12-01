/*
 * cam_route_misc.c - debug camera pad controls, random unit vectors, distance to two points with
 * zone boxes, the map's route test cache and the layer rules of one castle map.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_CAM_ROUTE_MISC_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);
float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 */
void vu0_rot_y(float m[4][4], float yaw);        /* VU0 micro subroutine 0x70 */

void func_0029E070(u8 *cam, float *move);        /* moves the camera? (reads a0, a1) */
int func_001F3CF0(float *from, float *to);       /* a straight path test? (reads a0, a1) */

void func_0017AFA0(u8 *cam);
void func_0017BB10(u8 *cam);
void func_0017BE10(float *v);
int func_001811A0(u8 *obj, float *out, float *points, int *use_boxes, int *zone, u8 *boxes,
                  int which);
int func_0018D180(u8 *map, u32 *key, int *result);
void func_0018D2E0(u8 *map, u32 *key, int result);
u32 func_0018D500(u8 *map, u32 *key);
int func_00191570(int bank, int layer, u8 *c);

/* ---- pad 1 (0x00500700) ---- */

static int pad1_ready(void)
{
    return (*(u8 *)PS2_PTR(0x00500764) & 1) != 0 && (*(u8 *)PS2_PTR(0x00500765) & 1) == 1;
}

/* The held buttons (0 when the pad is not ready). */
static u32 pad1_held(void)
{
    return pad1_ready() ? *(u16 *)PS2_PTR(0x00500748) : 0;
}

/* The left stick (0x80 = centre when the pad is not ready). */
static int pad1_lx(void)
{
    return pad1_ready() ? *(u8 *)PS2_PTR(0x00500708) : 0x80;
}

static int pad1_ly(void)
{
    return pad1_ready() ? *(u8 *)PS2_PTR(0x00500709) : 0x80;
}

/* An angle brought back into (-pi, pi]. */
static float wrap_pi(float a)
{
    if (3.1415927f < a)
        a = a - 6.2831855f;
    else if (a <= -3.1415927f)
        a = a + 6.2831855f;
    return a;
}

/* (cam+0x1D0 - cam+0x1C0) normalized, all four components (VU0: length of xyz, vector * 1/len). */
static void cam_dir(u8 *cam, float *d)
{
    float *eye = (float *)(cam + 0x1C0), *at = (float *)(cam + 0x1D0);
    float len;
    int k;

    for (k = 0; k < 4; k++)
        d[k] = at[k] - eye[k];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    for (k = 0; k < 4; k++)
        d[k] = d[k] * (1.0f / len);
}

/* The player's camera angles? (0x00574DE0: +0x40 / +0x44 offsets, +0x54 the turn angle) */
#define CAMU(off) (*(float *)PS2_PTR(0x00574DE0 + (off)))

/* 0x0017AFA0, 0xB6C bytes. Free camera controls on pad 1: buttons 0x1000 / 0x4000 ask
 * func_0029E070 for a vertical move (only while the view is not too steep), 0x8000 / 0x2000 turn
 * (0x00574E34), 4 / 8 tilt cam+0x224 (between 16 and 40 degrees), 0x20 calls func_003E8770, and
 * the left stick moves the offsets 0x00574E20 / 0x00574E24 by 2 per frame. */
void func_0017AFA0(u8 *cam)
{
    float move[4], shift[4], dir[4], back[4], m[4][4];
    float *eye = (float *)(cam + 0x1C0), *at = (float *)(cam + 0x1D0);
    int lx, ly, sx, sy, i, k;

    for (k = 0; k < 4; k++) {
        move[k] = 0.0f;
        shift[k] = 0.0f;
    }
    lx = pad1_lx();
    ly = pad1_ly();

    cam_dir(cam, dir);
    if ((pad1_held() & 0x1000) != 0 && dir[1] < 0.99f)
        move[2] = 1.0f;
    else if ((pad1_held() & 0x4000) != 0 && 0.12f < dir[1])
        move[2] = -0.9921875f;

    /* A shift along the view turned about Y: the shift vector stays cleared in the original, so
     * this adds nothing (kept as in the machine code). */
    for (k = 0; k < 4; k++)
        back[k] = (at[k] - eye[k]) * -1.0f;
    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i][k] = i == k ? 1.0f : 0.0f;
    vu0_rot_y(m, vu0_angle(back[0], back[2]));
    {
        float v[4];

        for (k = 0; k < 4; k++)
            v[k] = (m[0][k] * shift[0] + m[1][k] * shift[1] + m[2][k] * shift[2] +
                    m[3][k] * shift[3]) * 4.0f;
        for (k = 0; k < 4; k++) {
            eye[k] = v[k] + eye[k];
            at[k] = v[k] + at[k];
        }
    }
    func_0029E070(cam, move);

    cam_dir(cam, dir);                      /* (computed again, not used) */
    if ((pad1_held() & 0x8000) != 0) {
        move[0] = -1.0f;
        CAMU(0x54) = wrap_pi(CAMU(0x54) + 0.017453292f);
    } else if ((pad1_held() & 0x2000) != 0) {
        move[0] = 1.0f;
        CAMU(0x54) = wrap_pi(CAMU(0x54) - 0.017453292f);
    }

    if ((pad1_held() & 4) != 0 && 180.0f * (2.0f * *(float *)(cam + 0x224)) / 3.1415927f < 40.0f) {
        float p = *(float *)(cam + 0x224) + 0.0017453294f;

        *(float *)(cam + 0x224) = p <= 0.0f ? 0.0f : p;
    } else if ((pad1_held() & 8) != 0 &&
               16.0f < 180.0f * (2.0f * *(float *)(cam + 0x224)) / 3.1415927f) {
        float p = *(float *)(cam + 0x224) - 0.0017453294f;

        *(float *)(cam + 0x224) = p <= 3.1415927f ? p : 3.1415927f;
    }

    if ((pad1_held() & 0x20) != 0)
        func_003E8770();

    if ((lx & 0xFF) != 0x80 && (ly & 0xFF) != 0x80) {
        sx = pad1_lx() - 0x80;
        sy = -(pad1_ly() - 0x80);
        if (sx < -0x40 && CAMU(0x40) < 100.0f)
            CAMU(0x40) = CAMU(0x40) + 2.0f;
        if (sx > 0x40 && !(CAMU(0x40) <= -100.0f))
            CAMU(0x40) = CAMU(0x40) - 2.0f;
        if (sy < -0x40 && CAMU(0x44) < 140.0f)
            CAMU(0x44) = CAMU(0x44) + 2.0f;
        if (sy > 0x40 && !(CAMU(0x44) <= 80.0f))
            CAMU(0x44) = CAMU(0x44) - 2.0f;
    }
}

/* 0x0017BB10, 0x2F4 bytes. The two-player version: buttons 4 / 8 of pad 1 turn the angle
 * 0x00574E34 by one degree (the view direction and the stick are read but not used). */
void func_0017BB10(u8 *cam)
{
    float dir[4];

    cam_dir(cam, dir);                      /* (not used) */
    if ((pad1_held() & 4) != 0)
        CAMU(0x54) = wrap_pi(CAMU(0x54) + 0.017453292f);
    else if ((pad1_held() & 8) != 0)
        CAMU(0x54) = wrap_pi(CAMU(0x54) - 0.017453292f);
}

/* One random angle in (-pi, pi] from the LCG (0x7000015C). */
static float random_angle(void)
{
    u32 r;

    r = *(u32 *)PS2_PTR(0x7000015C) * 0x41C64E6D + 0x3039;
    *(u32 *)PS2_PTR(0x7000015C) = r;
    return wrap_pi((float)(((r >> 16) & 0xFFFF) % 0xFFFF) * 9.5875264e-05f);
}

/* 0x0017BE10, 0x2C0 bytes. A random unit vector: three random angles used as x, y, z (w 0),
 * then normalized. */
void func_0017BE10(float *v)
{
    float len;
    int k;

    v[0] = random_angle();
    v[1] = random_angle();
    v[2] = random_angle();
    v[3] = 0.0f;
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    for (k = 0; k < 4; k++)
        v[k] = v[k] * (1.0f / len);
}

/* Squared distance in the ground plane (x, z). */
static float dist_xz2(const float *a, const float *b)
{
    float dx = a[0] - b[0], dz = a[2] - b[2];

    return dx * dx + dz * dz;
}

/* Whether the 1000-unit cell (x, z) is inside one of four boxes (x0, z0, x1, z1). */
static int in_boxes(const u8 *b, u8 x, u8 z)
{
    int k;

    for (k = 0; k < 4; k++, b += 4)
        if (b[0] <= x && x <= b[2] && b[1] <= z && z <= b[3])
            return 1;
    return 0;
}

/* 0x001811A0, 0x640 bytes. The smaller squared ground distance from the object's position
 * (obj+0x28 when `which`, else obj+0x30: x, z) to the two points `points` (two vec4). Normal
 * objects only measure points whose zone is 0; on zoned maps (obj+0x80 bit 0x4000000) the position
 * is taken into its zone (func_001911D0) and a point counts when it is in the same zone, or (when
 * use_boxes[i]) when the position's cell is in one of that point's four boxes. *out gets the
 * distance (the limit is scratchpad 0x70000170 when nothing counts); returns whether it is under
 * the limit. Objects with bit 0x8000 only record that in bit 0x10000, clear *out and return 1. */
int func_001811A0(u8 *obj, float *out, float *points, int *use_boxes, int *zone, u8 *boxes,
                  int which)
{
    float limit = *(float *)PS2_PTR(0x70000170);
    float d0 = limit, d1 = limit, pos[2], p[4];
    u32 flags;

    if (which != 0) {
        pos[0] = *(float *)(obj + 0x28);
        pos[1] = *(float *)(obj + 0x2C);
    } else {
        pos[0] = *(float *)(obj + 0x30);
        pos[1] = *(float *)(obj + 0x34);
    }
    if ((*(u32 *)(obj + 0x80) & 0x4000000) == 0) {
        p[0] = pos[0];
        p[1] = 0.0f;
        p[2] = pos[1];
        p[3] = 1.0f;
        if (zone[0] == 0)
            d0 = dist_xz2(points, p);
        if (zone[1] == 0)
            d1 = dist_xz2(points + 4, p);
    } else {
        u8 cell[8];
        int ix = (int)pos[0], iz = (int)pos[1];
        int region;

        cell[0] = (u8)(ix / 5000);
        cell[1] = (u8)(iz / 5000);
        cell[4] = (u8)(ix / 1000);
        cell[5] = (u8)(iz / 1000);
        region = func_00190D60(cell);
        if (region > 0) {
            func_001911D0(p, pos);
        } else {
            p[0] = pos[0];
            p[1] = 0.0f;
            p[2] = pos[1];
            p[3] = 1.0f;
        }
        if (region == zone[0])
            d0 = dist_xz2(points, p);
        else if (use_boxes[0] != 0 && in_boxes(boxes, cell[4], cell[5]))
            d0 = dist_xz2(points, p);
        if (region == zone[1])
            d1 = dist_xz2(points + 4, p);
        else if (use_boxes[1] != 0 && in_boxes(boxes + 0x10, cell[4], cell[5]))
            d1 = dist_xz2(points + 4, p);
    }
    *out = d0 < d1 ? d0 : d1;

    flags = *(u32 *)(obj + 0x80);
    if ((flags & 0x8000) != 0) {
        if (*out < *(float *)PS2_PTR(0x70000170))
            *(u32 *)(obj + 0x80) = flags | 0x10000;
        else
            *(u32 *)(obj + 0x80) = flags & ~0x10000;
        *out = 0.0f;
        return 1;
    }
    return *out < *(float *)PS2_PTR(0x70000170);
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
#define RC_ENTRY(map, i) ((u8 *)PS2_PTR(*(u32 *)((map) + 0x100) + (i) * 0x20))

/* Moves entry `i` (`e`) to the newest end of the use order. */
static void rc_make_newest(u8 *map, u8 *e, u8 i)
{
    *(u32 *)(RC_ENTRY(map, e[0xD]) + 4) = *(u32 *)(e + 4);
    *(u8 *)PS2_PTR(*(u32 *)(e + 4)) = e[0xD];
    *(u32 *)(e + 4) = PS2_ADDR(RC_ENTRY(map, map[0x109]) + 0xD);
    e[0xD] = 0xFF;
    *(u8 *)PS2_PTR(*(u32 *)(e + 4)) = i;
    map[0x109] = i;
}

/* 0x0018D180, 0x158 bytes. Looks the key up in the cache (at most 65 entries of its bucket): when
 * found, makes the entry the newest, sets *result to its answer and returns 1; else 0. */
int func_0018D180(u8 *map, u32 *key, int *result)
{
    u32 h = func_0018D010((unsigned int **)key);
    u8 i = *(u8 *)PS2_PTR(*(u32 *)(map + 0x104) + h % 0x57);
    u8 n = 0;
    u8 *e;

    while (i != 0xFF) {
        if (n > 0x40)
            return 0;
        e = RC_ENTRY(map, i);
        if ((e[0xE] & 1) != 0 && *(u32 *)(e + 8) == h) {
            u32 k[3];

            k[0] = PS2_ADDR(e + 0x10);
            k[1] = PS2_ADDR(e + 0x18);
            k[2] = (e[0xE] >> 1) & 1;
            if (func_0018D0A0((unsigned int **)key, (unsigned int **)k) != 0) {
                if (e[0xD] != 0xFF)
                    rc_make_newest(map, e, i);
                *result = (e[0xE] >> 2) & 1;
                return 1;
            }
        }
        n++;
        i = e[0xC];
    }
    return 0;
}

/* 0x0018D2E0, 0x17C bytes. Stores the key and its answer in the oldest entry: the entry becomes
 * the newest, leaves its old bucket and heads the key's bucket. */
void func_0018D2E0(u8 *map, u32 *key, int result)
{
    u8 i = map[0x108];
    u8 *e = RC_ENTRY(map, i);
    u8 *head;
    u32 h;

    rc_make_newest(map, e, i);              /* (done even when it is the newest already) */
    if ((e[0xE] & 1) != 0) {
        if (e[0xC] != 0xFF)
            *(u32 *)RC_ENTRY(map, e[0xC]) = *(u32 *)e;
        *(u8 *)PS2_PTR(*(u32 *)e) = e[0xC];
    }
    h = func_0018D010((unsigned int **)key);
    *(unsigned long long *)(e + 0x10) = *(unsigned long long *)PS2_PTR(key[0]);
    *(unsigned long long *)(e + 0x18) = *(unsigned long long *)PS2_PTR(key[1]);
    e[0xE] = (e[0xE] & ~2) | ((key[2] & 1) != 0) << 1;
    e[0xE] = (e[0xE] & ~4) | (result != 0) << 2;
    e[0xE] = (e[0xE] & ~1) | 1;
    *(u32 *)(e + 8) = h;
    head = (u8 *)PS2_PTR(*(u32 *)(map + 0x104) + h % 0x57);
    *(u32 *)e = PS2_ADDR(head);
    e[0xC] = *head;
    if (e[0xC] != 0xFF)
        *(u32 *)RC_ENTRY(map, e[0xC]) = PS2_ADDR(e + 0xC);
    *head = i;
}

/* The map cell record (map+4: 32 x 32 PS2 addresses) of the 5000-unit cell (x, z), or 0. */
static u32 map_cell(u8 *map, u8 x, u8 z)
{
    if (x >= 0x20 || z >= 0x20)
        return 0;
    return *(u32 *)PS2_PTR(*(u32 *)(map + 4) + (x + z * 0x20) * 4);
}

/* 0x0018D500, 0x4A4 bytes. Whether one can go straight from key[0] to key[1] (x, z pairs) on the
 * map: both ends are taken into their part's coordinates (part offset at map + part * 0x10 +
 * 0x78, ground height func_001934E0); between two parts the lower end is first raised to the other
 * end's height and must stay above the ground there (func_001F2B70). Then the path test
 * func_001F4580, or with key flag 1 a test that stops `radius` (key[3]) short of the target.
 * Key flag 2: answers come from / go to the route cache. */
u32 func_0018D500(u8 *map, u32 *key)
{
    int cached = (key[2] & 2) != 0;
    int result;
    float *from, *to, a[4], b[4], c[4], *s, *t, *src, *hi;
    u32 cell_a, cell_b;
    u8 part_a, part_b;

    if (cached && func_0018D180(map, key, &result) != 0)
        return result;
    from = (float *)PS2_PTR(key[0]);
    to = (float *)PS2_PTR(key[1]);
    cell_a = map_cell(map, (u8)((int)from[0] / 5000), (u8)((int)from[1] / 5000));
    if (cell_a == 0)
        return 0;
    cell_b = map_cell(map, (u8)((int)to[0] / 5000), (u8)((int)to[1] / 5000));
    if (cell_b == 0)
        return 0;
    part_a = *((u8 *)PS2_PTR(*(u32 *)PS2_PTR(cell_a)) + 9);
    part_b = *((u8 *)PS2_PTR(*(u32 *)PS2_PTR(cell_b)) + 9);

    a[0] = from[0] - *(float *)(map + part_a * 0x10 + 0x78);
    a[1] = 0.0f;
    a[2] = from[1] - *(float *)(map + part_a * 0x10 + 0x7C);
    a[3] = 1.0f;
    a[1] = func_001934E0(part_a);
    b[0] = to[0] - *(float *)(map + part_b * 0x10 + 0x78);
    b[1] = 0.0f;
    b[2] = to[1] - *(float *)(map + part_b * 0x10 + 0x7C);
    b[3] = 1.0f;
    b[1] = func_001934E0(part_b);

    if (part_a == part_b) {
        s = a;
        t = b;
    } else {
        if (part_b < part_a) {
            src = b;                        /* b raised to a's height */
            hi = a;
            s = a;
            t = c;
        } else {
            src = a;                        /* a raised to b's height */
            hi = b;
            s = c;
            t = b;
        }
        c[0] = src[0];
        c[1] = src[1];
        c[2] = src[2];
        c[3] = src[3];
        c[1] = hi[1];
        if (func_001F2B70((u8 *)c) <= hi[1])
            return 0;
    }

    {
        float d2 = dist_xz2(t, s);

        if (d2 < 0.010000001f)
            return 1;
        if ((key[2] & 1) == 0) {
            result = func_001F4580(s, t);
        } else {
            float d = sqrtf(d2);
            float rest = d - *(float *)&key[3];

            if (rest < 0.1f) {
                result = func_001F3CF0(s, t);
            } else {
                float mid[4];
                int k;

                for (k = 0; k < 4; k++)
                    mid[k] = s[k] + (t[k] - s[k]) * (rest / d);
                result = func_001F4580(s, mid) != 0 && func_001F3CF0(mid, t) != 0;
            }
        }
    }
    if (cached)
        func_0018D2E0(map, key, result);
    return result;
}

/* Sets a 4-byte rectangle (x0, z0, x1, z1). */
static u8 *rect4(u8 *r, u8 x0, u8 z0, u8 x1, u8 z1)
{
    r[0] = x0;
    r[1] = z0;
    r[2] = x1;
    r[3] = z1;
    return r;
}

#define LR(o) ((u8 *)PS2_PTR(0x004251F8 + (o)))   /* rectangles 0x4251F8, 0x425200, 0x425208 */

/* 0x00191570, 0x2BC bytes. The hand-made layer rules of another castle map (see func_00191830)
 * for bank `bank`, eye on layer `layer` at cell `c`: returns the layers shown (bit per layer,
 * 0x40 the bottom, 0x80 fogged) and opens cells of the layer grids (0x005BF440 + bank * 0x98D0,
 * 0x1E90 bytes per layer) by the rectangles the cell is in. */
int func_00191570(int bank, int layer, u8 *c)
{
    u8 *grid = (u8 *)PS2_PTR(0x005BF440) + bank * 0x98D0, r[4], q[4];
    int on = 0;

    if (layer >= 1) {
        if (func_00191330(LR(0x10), c) != 0) {
            on |= 1;
            func_00191450(grid, LR(0));
            func_00191450(grid, LR(8));
        } else if (func_00191330(LR(0), c) != 0) {
            on |= 1;
            func_00191450(grid, LR(0));
        } else if (func_00191330(LR(8), c) != 0) {
            on |= 1;
            func_00191450(grid, LR(8));
        }
        return on & 0xFF;
    }
    on = 0x40;
    if (func_00191330(rect4(r, 0x4B, 0x6E, 0x6E, 0x8C), c) == 0 &&
        func_00191330(rect4(q, 0x50, 0x5B, 0x6E, 0x6E), c) == 0) {
        on |= 0x80;
    } else if (func_00191330(rect4(r, 0x6E, 0x6E, 0x78, 0x78), c) != 0) {
        on |= 0x80;
    }
    func_001914F0(grid, rect4(r, 0x41, 0x64, 0x5A, 0x81), rect4(q, 0x5A, 0x6E, 0x73, 0x81), c);
    func_001914F0(grid, rect4(r, 0x46, 0x5A, 0x50, 0x6E), rect4(q, 0x50, 0x5A, 0x5A, 0x6E), c);
    grid += 0x1E90;
    if (func_00191330(LR(0), c) != 0) {
        on |= 2;
        func_00191450(grid, LR(0));
        func_00191450(grid, LR(0x10));
    } else if (func_00191330(LR(8), c) != 0) {
        on |= 2;
        func_00191450(grid, LR(8));
        func_00191450(grid, LR(0x10));
    }
    return on & 0xFF;
}
