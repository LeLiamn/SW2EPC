/*
 * duel_frames.c - the duel sequences (the duel state at 0x007315E0, run by 0x001F2240 / drawn by
 * 0x001F23A0): their cameras, the units' places, and the start, frame and drawing of each kind.
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 */

#define SW2E_FILE_DUEL_FRAMES_C
#include "sw2e_mem.h"
#define SW2E_ASM_OUT_LAST
#include "sw2e_asm.h"
#ifndef SW2E_PC       /* the original callers here see these otherwise */
#define func_0020F1D0 old_0020F1D0
#define func_00254080 old_00254080
#define func_002540A0 old_002540A0
#define func_00254470 old_00254470
#define func_00254550 old_00254550
#define func_00254580 old_00254580
#define func_00258050 old_00258050
#define func_003E2640 old_003E2640
#define func_002576A0 old_002576A0
#define SW2E_OWN_PROTO_func_00164440
#define SW2E_OWN_PROTO_func_001C8620
#endif
#define func_00254330 old_00254330
#include "sw2e_protos.h"
#undef func_00254330
#ifndef SW2E_PC
#undef func_0020F1D0
#undef func_00254080
#undef func_002540A0
#undef func_00254470
#undef func_00254550
#undef func_00254580
#undef func_00258050
#undef func_003E2640
#undef func_002576A0
int func_003E2640(unsigned char *);
void func_001C8620(unsigned char *o, int id, unsigned char *cam, float *place, unsigned int flags);
#define FX_PLACE(p) ((float *)(p))
void func_00164440(int *follower, float step, float speed);
#define FOLLOW(f, step, speed) func_00164440(f, step, speed)
void func_0020F1D0(float *view, float *quad, float a, float b, unsigned long long blend);
/* Only this file's callers see these on the PS2: they keep registers across the calls. */
static unsigned char *func_00254080(int k);
static int func_002540A0(void);
static void func_00254470(unsigned char *cam, float *src, unsigned char *mat, unsigned char *pos);
static int func_00254550(int param_1);
static void func_00254580(int param_1, int param_2);
static void func_00258050(unsigned char *o);
#define SCREEN_QUAD(view, quad, a, b, blend) func_0020F1D0(view, quad, a, b, blend)
#else
#define FX_PLACE(p) ((int)PS2_ADDR(p))
#define FOLLOW(f, step, speed) func_00164440(step, speed, f)
#define SCREEN_QUAD(view, quad, a, b, blend) func_0020F1D0(a, b, view, quad, blend)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef unsigned long long u64;

#ifndef SW2E_PC
void func_002576A0(u8 *u, float *view, void *rect, u8 *cam, int half, int side);
#endif

/* Own functions used before their definition. */
void func_00257B20(u8 *s);
void func_00257CD0(u8 *o);
u8 *func_002582D0(u8 *o);
void func_00258310(u8 *o, u8 *cam);
void func_002586E0(u8 *o, u8 *cam);

float fabsf(float x);
void func_0017AA80(u8 *cam, int b);
float func_00136C88(float x);                 /* sinf */
float func_00136AB0(float x);                 /* cosf */

#define PI_F 3.1415927f
#define TWO_PI_F 6.2831855f

/* A sequence object `s`: +0 kind, +4 camera place index (set to the unit being placed), +8 step,
 * +0xC / +0x10 the two units' timers, +0x1C / +0x20 times, +0x24 / +0x28 the two units' phases,
 * +0x34 camera place index, +0x38 four unit addresses, +0x48 the camera place file, +0x5C a float
 * per unit, +0x6C restart bits, +0x6D busy, +0x70 a motion, +0x90 / +0xC0 two views,
 * +0x150 / +0x270 / +0x5D0 effect slots. */
typedef struct {
    u8 _0[0x24];
    int phase[4];
    u8 _34[4];
    ps2ptr unit[4];
    u8 _48[0x14];
    float time[4];
    u8 _6C[0xE4];
    u8 effect[2][0x120];
} Seq;
#define SEQ_UNIT(s, i) ((u8 *)PS2_PTR(*(u32 *)((s) + 0x38 + (i) * 4)))
#define SEQ_INT(s, o) (*(int *)((s) + (o)))
#define SEQ_F32(s, o) (*(float *)((s) + (o)))
#define SPAD_D60 (*(int *)PS2_PTR(0x70000D60))
#define SETTINGS_F60 (*(u32 *)PS2_PTR(0x00669F60))
#define CAM_5B4BC0 ((u8 *)PS2_PTR(0x005B4BC0))
#define CUR_VIEW (*(u32 *)PS2_PTR(0x0045D2C0))      /* the camera the effects use */
#define GP_INT(a) (*(int *)PS2_PTR(a))
#ifndef SW2E_PC
#define CAMERA_K(k) func_00254080(k)
#else
#define CAMERA_K(k) func_00254080(k)
#endif

/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;
#define BIT(o, off, n) (((Bits8 *)((u8 *)(o) + (off)))->f##n)
#define SP_CURSOR (*(ps2ptr *)PS2_PTR(0x70000158))   /* the packet write cursor */
#ifndef SW2E_PC
#define DMA_PUT(v) (*(*(u32 **)PS2_PTR(0x70000158))++ = (v))
#else
#define DMA_PUT(v) (*(u32 *)PS2_PTR(SP_CURSOR) = (v), SP_CURSOR += 4)
#endif
typedef struct {
    float x, y;
} ScreenPoint;
extern float g_00574D90[4];              /* the shadows' colour (w: alpha) */
extern unsigned long long g_0040C618[2]; /* a blending mode (GS ALPHA) */
extern int g_0045CE10, g_0045CE14, g_0045CE18, g_0045CE1C;   /* (small data) */
extern int g_0045CDF4, g_0045CDF8, g_0045CDFC, g_0045D524;   /* (small data) */
extern u32 g_0045D2C0;                   /* (small data) the camera the effects use */
extern u8 g_005B4BC0[2][0x240], g_0076ECA0[], g_0076EE60[], g_00410AD0[];

#define VIEW_EYE(k) (g_005B4BC0[k] + 0x1C0)          /* the same point of player k's camera */
#define EYE ((u8 *)PS2_PTR(g_0045D2C0) + 0x1C0)     /* the point the camera in use looks from */
typedef struct {
    ps2ptr a, b;
} EffectPair;
extern EffectPair g_0072C750[2];         /* the lasting effects of each side */
extern u8 g_0072CEB0[2][0x120];          /* the start effect of each side */
extern int g_0045CC80;                   /* (small data) */

extern int g_005B49E0[2][0x3C];
extern u8 g_00669D60[];                  /* the settings */
#define PLAYER_OFFICER(k) (*(u32 *)(g_00669D60 + (k) * 0x48 + 0x88))
extern u32 g_00669F60[];                 /* setting bits */
extern int g_00425F30[];                 /* an effect per officer slot */
extern const u8 g_00425FA0[];                  /* per officer: whether it shows at the units */
extern u8 g_00574DE0[][0x630];           /* the units */
extern float g_0076EC60[8];              /* the saved camera place */
#define CAM0(o) (*(float *)&g_005B4BC0[0][o])

#define VEC_ZERO PS2_PTR(0x700000C0)
#define U(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(float *)((u8 *)(p) + (o)))
#define P(p, o) ((u8 *)PS2_PTR(U(p, o)))
#define SP_RANDOM (*(u32 *)PS2_PTR(0x7000015C))
extern u8 g_0076EEE0[];                  /* the cameras of the duel views (0x240 bytes each) */
extern u8 g_005B4D80[0x68];              /* camera 0's places (+0x1C0) */
extern u8 g_00410A80[], g_00410AC0[];    /* the views' start places and sizes */
extern int g_0045D374;                   /* (small data) */

/* A camera place: a point, a second one and an angle (0x20 bytes). */
typedef struct {
    float to[3];
    float at[3];
    float _18;
    float angle;
} Place;
extern Place g_0076EC40;

/* A ray / way test record (func_001F3930, func_001F2EF0). */
typedef struct {
    u32 from;                /* +0x00 PS2 address of the start point */
    u32 to;                  /* +0x04 PS2 address of the end point */
    u32 who;                 /* +0x08 PS2 address of the unit (0: none) */
    float radius;            /* +0x0C */
    float range;             /* +0x10 */
    u32 unknown_14;
    u32 result;              /* +0x18 low byte: hit */
    u32 unknown_1c[9];
} WayTest;

/* An angle brought back into [-pi, pi]. */
static inline float wrap_angle(float a)
{
    return PI_F < a ? a - TWO_PI_F : -PI_F >= a ? TWO_PI_F + a : a;
}

#ifndef SW2E_PC
static inline float f_abs(float a)
{
    float r;

    asm {
        .set noreorder
        abs.s r, a
        .set reorder
    }
    return r;
}
#else
#define f_abs(a) fabsf(a)
#endif


static inline float smaller(float a, float b)
{
    if (a > b)
        return b;
    return a;
}
static inline float larger(float a, float b)
{
    if (a > b)
        return a;
    return b;
}

/* The camera places of a side (0x140 bytes). */
typedef struct {
    Place near[4];
    Place start[3];
    Place place[3];
} SidePlaces;
extern SidePlaces g_0076E9C0[2];

/* 0x00254080, 0x1C bytes, matching. The camera of duel view `k`. */
u8 *func_00254080(int k)
{
    return g_0076EEE0 + k * 0x240;
}

/* 0x002540A0, 0xC bytes, matching. The camera of the closing effect. */
int func_002540A0(void)
{
    return PS2_ADDR(g_0076EE60);
}

/* 0x00254330, 0x134 bytes, matching. Puts camera `cam`'s two points (+0x1C0 eye?, +0x1D0 target?) into
 * the space of matrix `mat` placed at `pos` (the inverse of 0x00254470): out[0..2] and out[3..5],
 * then the camera's +0x224 and +0x220 into out[6] and out[7]. */
static void func_00254330(u8 *out, u8 *cam, u8 *mat, u8 *pos)
{
    float *o = (float *)out;
    float inv[4][4], v[4];

    m4_inverse(inv, mat);
    v4_sub(v, cam + 0x1C0, pos);
    m4_apply(v, inv, v);
    o[0] = v[0];
    o[1] = v[1];
    o[2] = v[2];
    v4_sub(v, cam + 0x1D0, pos);
    m4_apply(v, inv, v);
    o[3] = v[0];
    o[4] = v[1];
    o[5] = v[2];
    o[6] = F(cam, 0x224);
    o[7] = F(cam, 0x220);
}

/* 0x00254470, 0xE0 bytes, matching. Places camera `cam`'s two points from `src` (0: the one at
 * 0x0076EC40) given in the space of matrix `mat` at `pos`: +0x1C0 and +0x1D0 = mat x point
 * (no translation) + pos, then +0x224 = src[6] and +0x220 = src[7]. */
void func_00254470(u8 *cam, float *src, u8 *mat, u8 *pos)
{
    float v[4];

    if (src == 0)
        src = (float *)&g_0076EC40;
    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = 0.0f;
    m4_apply(v, mat, v);
    v4_add(cam + 0x1C0, v, pos);
    v[0] = src[3];
    v[1] = src[4];
    v[2] = src[5];
    v[3] = 0.0f;
    m4_apply(v, mat, v);
    v4_add(cam + 0x1D0, v, pos);
    F(cam, 0x224) = src[6];
    F(cam, 0x220) = src[7];
}

/* 0x00254550, 0x30 bytes, matching. The number of units of a sequence. */
int func_00254550(int param_1)
{
    int iVar1;
    u32 uVar2;

    iVar1 = 0;
    uVar2 = 0;
    do {
        if (*(int *)PS2_PTR((param_1 + 0x38)) != 0) {
            iVar1 = iVar1 + 1;
        }
        uVar2 = uVar2 + 1;
        param_1 = param_1 + 4;
    } while (uVar2 < 4);
    return iVar1;
}

/* 0x00254580, 0x40 bytes, matching. Takes unit `param_2` out of a sequence. */
void func_00254580(int param_1, int param_2)
{
    int iVar1;

    if ((u32)param_2 < 3) {
        iVar1 = param_1 + param_2 * 4;
        do {
            if ((u32)param_2 < 3) {
                *(u32 *)PS2_PTR((iVar1 + 0x38)) = *(u32 *)PS2_PTR((iVar1 + 0x3C));
            }
            param_2 = param_2 + 1;
            iVar1 = iVar1 + 4;
        } while ((u32)param_2 < 3);
    }
    *(u32 *)PS2_PTR((param_1 + 0x44)) = 0;
}

/* 0x00254610, 0x270 bytes, matching. Turns unit `u` to face angle `a` (+0x54, also +0x238; flag 0x27C
 * bit 0 cleared) about its point +0x90, moving its position +0x40 by the same turn, then sets
 * both on the ground (query at +0xD0; +0x94 = ground + 0x84) and copies them to +0xB0 / +0xA0. */
void func_00254610(float a, u8 *u)
{
    float d, s, c, x, z, cx, cz, dx, dz, ground;

    d = a - F(u, 0x54);
    F(u, 0x238) = wrap_angle(a);
    BIT(u, 0x27C, 0) = 0;
    F(u, 0x54) = wrap_angle(a);
    cz = F(u, 0x98);
    cx = F(u, 0x90);
    x = F(u, 0x40);
    z = F(u, 0x48);
    s = f_sin(wrap_angle(d));
    c = f_cos(wrap_angle(d));
    dx = x - cx;
    dz = z - cz;
    F(u, 0x40) = c * dx + s * dz;
    F(u, 0x48) = c * dz - s * dx;
    F(u, 0x40) += cx;
    F(u, 0x48) += cz;
    U(u, 0xD0) = PS2_ADDR(u + 0x90);
    func_001F2BF0(u + 0xD0);
    ground = F(u, 0xE0);
    F(u, 0x44) = ground;
    F(u, 0x94) = ground + F(u, 0x84);
    v4_copy(u + 0xB0, u + 0x90);
    v4_copy(u + 0xA0, u + 0x40);
}

/* 0x00254880, 0x1D4 bytes, matching. Scores a camera place `b` looking at `a` (higher is better, as an
 * unsigned number): -1 - (1..32 random); minus 100000 when the way from a to b is blocked
 * (0x001F3930) or when the ground along it (four steps from b) rises more than 50 above a's. */
int func_00254880(u8 *a, u8 *b)
{
    WayTest t;
    float p[4], d[4], top, h, low;
    int n;

    SP_RANDOM = SP_RANDOM * 0x41C64E6D + 0x3039;
    n = ((SP_RANDOM >> 16) & 0x1F) + 1;
    t.to = PS2_ADDR(b);
    t.from = PS2_ADDR(a);
    t.who = 0;
    t.radius = 30.0f;
    t.range = 0.0f;
    func_001F3930((u8 *)&t);
    if ((u8)t.result != 0)
        n += 100000;
    top = func_001F2B70(a);
    v4_sub(d, a, b);
    v4_scale(d, d, 0.25f);
    v4_copy(p, b);
    h = func_001F2B70((u8 *)p);
    low = smaller(top, h);
    v4_add(p, p, d);
    h = func_001F2B70((u8 *)p);
    low = smaller(low, h);
    v4_add(p, p, d);
    h = func_001F2B70((u8 *)p);
    low = smaller(low, h);
    v4_add(p, p, d);
    h = func_001F2B70((u8 *)p);
    low = smaller(low, h);
    if (50.0f < top - low)
        n += 100000;
    return -1 - n;
}

/* The angle of direction (x, z) (f_angle with its arguments taken in the default order). */
#ifndef SW2E_PC
static inline float f_heading(float x, float z)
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
#define f_heading(x, z) f_angle(x, z)
#endif

/* 0x00254A60, 0x200 bytes, matching. Pushes unit `b` away from unit `a` until their circles (record +0x114
 * +0x88) just touch, when the way there is free (0x001F2EF0); then turns `a` toward `b` and `b`
 * the other way (0x00254610). Returns 1 when moved. */
int func_00254A60(u8 *a, u8 *b)
{
    float d[4];
    float r;
    float to[4];
    float turn;
    float ra;
    float rb;
    WayTest t;

    rb = F(P(b, 0x114), 0x88);
    ra = F(P(a, 0x114), 0x88);
    r = ra + rb;
    v4_sub(d, a + 0x90, b + 0x90);
    v4_normal(to, d);
    v4_scale(to, to, -r);
    v4_add(d, d, to);
    v4_add(to, d, b + 0x90);
    t.to = PS2_ADDR(to);
    t.from = PS2_ADDR(a + 0x90);
    t.who = PS2_ADDR(b);
    t.radius = F(P(b, 0x114), 0x88);
    t.range = F(P(b, 0x114), 0x84) - 50.0f;
    func_001F2EF0((u8 *)&t);
    if ((u8)t.result != 0)
        return 0;
    v4_add(b + 0x90, b + 0x90, d);
    v4_add(b + 0x40, b + 0x40, d);
    turn = f_heading(d[0], d[2]) - F(a, 0x54);
    if (!(turn <= PI_F))
        turn -= TWO_PI_F;
    else if (turn < -PI_F)
        turn += TWO_PI_F;
    func_00254610(F(a, 0x54) + turn, a);
    func_00254610(F(a, 0x54) + PI_F, b);
    return 1;
}

/* The kind byte (+0x1C) of unit `u`'s record (+0x110), 0x6A without one. */
static inline u8 kind_byte(u8 *u)
{
    if (U(u, 0x110) != 0)
        return P(u, 0x110)[0x1C];
    return 0x6A;
}

/* How near the duel camera may come to units `a` and `b` (further for the large kinds). */
static inline float least_range(u8 *a, u8 *b)
{
    if (kind_byte(a) == 0x0B || kind_byte(b) == 0x0B || kind_byte(a) == 0x14 ||
        kind_byte(b) == 0x14 || kind_byte(b) == 0x22)
        return 380.0f;
    return 260.0f;
}

/* 0x00254C60, 0x6AC bytes, matching. Places duel camera `cam` for sequence `o` (units +0x38 and +0x3C):
 * tries six places on a circle about the two units' middle (45-degree steps, its radius from the
 * view angle 0.9 x cam +0x224 and the units' distance, at least 260, or 380 when either is of
 * kind 0x0B / 0x14 or the second of kind 0x22), 65 above the ground, and keeps the best scored
 * (0x00254880, minus 33 for each unit whose way is blocked, minus 100000 more when the second
 * unit is a player's or the height differs by more than 170). Without a good place the camera
 * takes the default points at 0x0076EC60; else it looks at the middle, raised by the units'
 * heights. */
void func_00254C60(u8 *o, u8 *cam)
{
    u8 *a = P(o, 0x38);
    u8 *b = P(o, 0x3C);
    float d[4], mid[4], p[4], best_p[4];
    WayTest w;
    float span, fov, low_r, ang, t, r, s, c, x, z;
    u32 best = 0, score;
    int i;

    func_0017A920(cam);
    v4_add(mid, a + 0x90, b + 0x90);
    v4_scale(mid, mid, 0.5f);
    v4_sub(d, b + 0x90, mid);
    span = 2.0f * v_distxz(d, VEC_ZERO);
    d[1] = 0.0f;
    low_r = least_range(a, b);
    fov = 0.9f * F(cam, 0x224);

    for (i = 0; i < 6; i++) {
        if (i < 3)
            ang = 0.7853982f * (float)(i + 1);
        else
            ang = 0.0f + PI_F - 0.7853982f * (float)(i + 2);
        t = f_abs(ang);
        if (1.5707964f < t)
            t = t - fov;
        else
            t = PI_F - fov - t;
        r = 0.5f * (span * f_sin(t)) / f_sin(fov);
        r = larger(r, low_r);
        v4_normal(p, d);
        v4_scale(p, p, r);
        ang = wrap_angle(ang);
        c = f_cos(ang);
        s = f_sin(ang);
        x = p[0];
        z = p[2];
        p[0] = c * x + s * z;
        p[2] = c * z - s * x;
        v4_add(p, p, mid);
        p[1] = func_001F2B70((u8 *)p) - 65.0f;
        score = func_00254880((u8 *)mid, (u8 *)p);

        w.to = PS2_ADDR(p);
        w.from = PS2_ADDR(a + 0x90);
        w.who = 0;
        w.radius = 30.0f;
        w.range = 0.0f;
        func_001F3930((u8 *)&w);
        if ((u8)w.result != 0) {
            score -= 0x21;
            if (b[0x14E] >= 2)
                score -= 100000;
        }
        w.to = PS2_ADDR(p);
        w.from = PS2_ADDR(b + 0x90);
        w.who = 0;
        w.radius = 30.0f;
        w.range = 0.0f;
        func_001F3930((u8 *)&w);
        if ((u8)w.result != 0)
            score -= 0x21;
        if (170.0f < f_abs(mid[1] - p[1]))
            score -= 100000;
        if (score > best) {
            best = score;
            v4_copy(best_p, p);
        }
    }

    if (best < 0xFFFE795F) {
        float *def = g_0076EC60;

        F(cam, 0x1C0) = def[0];
        F(cam, 0x1C4) = def[1];
        F(cam, 0x1C8) = def[2];
        F(cam, 0x1CC) = 1.0f;
        F(cam, 0x1D0) = def[3];
        F(cam, 0x1D4) = def[4];
        F(cam, 0x1D8) = def[5];
        F(cam, 0x1DC) = 1.0f;
        return;
    }
    if (U(a, 0x11C) != 0 && U(b, 0x11C) != 0) {
        if (func_002545C0(a) > func_002545C0(b))
            t = func_002545C0(a);
        else
            t = func_002545C0(b);
        mid[1] = 0.0f + mid[1] - 2.5f * (t - 40.0f);
    } else {
        t = larger(F(P(a, 0x114), 0x84), F(P(b, 0x114), 0x84));
        mid[1] = 0.0f + mid[1] - 0.5f * (t - 170.0f);
    }
    v4_copy(cam + 0x1D0, mid);
    v4_copy(cam + 0x1C0, best_p);
}

/* 0x00255310, 0x120 bytes, matching. For object a (+0 kind, +0x38 its unit): of the three
 * vectors (0x20 bytes apart, from +0xE0 for kind 1 else +0x80 of the unit's side record), the
 * one func_00254880 scores highest after func_00254470; 2 when no score reaches 0xFFFE795F. */
int func_00255310(int *a)
{
    u8 work[0x240];
    u32 best = 0;
    u32 pick = 0;
    u32 k;
    u8 *o;
    int off;
    u8 *m;

    o = (u8 *)PS2_PTR(a[0xE]);
    func_0017A920(work);
    k = 0;
    off = 0;
    do {
        u32 v;

        if (*a == 1)
            m = off + ((u8 *)g_0076E9C0 + o[0x14E] * 0x140) + 0xE0;
        else
            m = off + ((u8 *)g_0076E9C0 + o[0x14E] * 0x140) + 0x80;
        func_00254470(work, (float *)m, o, o + 0x40);
        v = func_00254880(o + 0xB0, work + 0x1C0);
        if (best < v) {
            best = v;
            pick = k;
        }
        k++;
        off += 0x20;
    } while (k < 3);
    if (best < 0xFFFE795F)
        pick = 2;
    return pick;
}

/* Copies a camera's places (position, target, two angles) to the duel's own record. */
#define CORNER_COPY(d, s) \
    do { \
        *(float *)((d) + 0x00) = *(float *)((s) + 0x00); \
        *(float *)((d) + 0x04) = *(float *)((s) + 0x04); \
        *(float *)((d) + 0x08) = *(float *)((s) + 0x08); \
        *(float *)((d) + 0x0C) = *(float *)((s) + 0x10); \
        *(float *)((d) + 0x10) = *(float *)((s) + 0x14); \
        *(float *)((d) + 0x14) = *(float *)((s) + 0x18); \
        *(float *)((d) + 0x18) = *(float *)((s) + 0x64); \
        *(float *)((d) + 0x1C) = *(float *)((s) + 0x60); \
    } while (0)
extern u8 g_0076EC60_b[0x40];
#define SAVED_CAM g_0076EC60_b
#ifdef SW2E_PC
#define GAUGE_SET(d, i) \
    func_0020EFB0(((float *)g_00410AC0)[i], (float *)(d), (float *)PS2_PTR(0x410A80 + (i) * 0x10))
#else
#define GAUGE_SET(d, i) \
    func_0020EFB0((float *)(d), ((float (*)[4])g_00410A80)[i], ((float *)g_00410AC0)[i])
#endif

/* 0x002554B0, 0x11C bytes, matching. Starts a duel frame of one unit: the camera's places are saved
 * (0x0076EC60) and brought into the unit's space (0x0076EC40), the view is set. */
void func_002554B0(u8 *param_1)
{
    u8 *unit = SEQ_UNIT(param_1, 0);
#ifndef SW2E_PC
    void func_0020EFB0(float *, float *, float);
#endif

    func_00255430(PS2_ADDR(param_1));
    *(float *)(param_1 + 0x20) = 95.0f;
    func_0017A920(CAMERA_K(0));
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    func_00254330((u8 *)&g_0076EC40, g_005B4BC0[0], unit, unit + 0x40);
    GAUGE_SET(param_1 + 0x90, *(int *)(param_1 + 4));
    g_0045D374 = 1;
}

/* ---- the battle sequence of two players (0x00259740) ---- */

/* A running sequence: +0 kind, +4 player being run (0/1), +8 frame time, +0xC the players' step
 * timers, +0x24 their steps, +0x38 four unit addresses, +0x5C a float per unit, +0x6C steps to
 * restart (bit per slot), +0x6D busy, +0x90 / +0xC0 two views, +0x150 / +0x270 / +0x5D0 effect
 * slots. */
#define SEQ_BIT(k) (1 << (k))
typedef struct PairSeq {
    int kind;
    int idx;
    float dt;
    float timer[4];
    float t1C;
    float t20;
    int step[4];
    int place;
    ps2ptr unit[4];
    int f48;
    float f4C[4];
    float dist[4];
    u8 restart;
    u8 busy;
    u8 pad6E[0x22];
    u8 view0[0x30];
    u8 view1[0x90];
    u8 fx0[0x120];
    u8 fx1[0x360];
    u8 fx2[0x120];
} PairSeq;

typedef struct { float v[10][8]; } PlaceSet;         /* 0x140 bytes */
typedef struct { u8 b[0x1C0]; u8 eye[0x80]; } SeqCam;    /* 0x240 bytes */
typedef struct { u8 b[0x120]; } FxSlot;
typedef struct { int w[0x3C]; } FollowCam;            /* 0xF0 bytes */
typedef struct { u8 b[0x630]; } SeqUnit;
typedef struct {
    signed char f0 : 1;
    signed char f1 : 1;
    signed char f2 : 1;
    signed char f3 : 1;
    signed char f4 : 1;
    signed char f5 : 1;
    signed char f6 : 1;
    signed char f7 : 1;
} SFlags8;

extern PlaceSet g_0076E9C0_s[];          /* the players' camera places */
extern SeqCam g_005B4BC0_s[];            /* the cameras */
extern float g_00410AD0_s[][4];          /* the effects' places */
extern FxSlot g_0072CEB0_s[];
extern FollowCam g_005B49E0_s[];
extern SeqUnit g_00574DE0_s[];           /* the units */
extern u32 g_00669F60_s[4];              /* settings flags */
extern u32 g_0072C750_s[][2];            /* the players' lasting marks */
extern float g_0076EC60_f[4];
extern float g_0076EC64_f[4];
extern float g_0076EC68_f[4];
extern float g_0076EC6C_f[4];
extern float g_0076EC70_f[4];
extern float g_0076EC74_f[4];
extern float g_0076EC78_f[4];
extern float g_0076EC7C_f[4];
extern float g_005B4D80_f[4];
extern float g_005B4D84_f[4];
extern float g_005B4D88_f[4];
extern float g_005B4D8C_f[4];
extern float g_005B4D90_f[4];
extern float g_005B4D94_f[4];
extern float g_005B4D98_f[4];
extern float g_005B4D9C_f[4];
extern float g_005B4DE0_f[4];
extern float g_005B4DE4_f[4];
#define EFFECT_CAM EYE
#define SP_LAYER (*(int *)PS2_PTR(0x70000D60))      /* (scratchpad) the effect layer */

#define FOLLOW_CAM(cam, dt, a) FOLLOW(cam, dt, a)

/* The camera back to its saved place (0x0076EC60 -> 0x005B4D80..). */
static inline void restore_camera(void)
{
    CAM0(0x1C0) = g_0076EC60[0];
    CAM0(0x1C4) = g_0076EC60[1];
    CAM0(0x1C8) = g_0076EC60[2];
    CAM0(0x1CC) = 1.0f;
    CAM0(0x1D0) = g_0076EC60[3];
    CAM0(0x1D4) = g_0076EC60[4];
    CAM0(0x1D8) = g_0076EC60[5];
    CAM0(0x1DC) = 1.0f;
    CAM0(0x224) = g_0076EC60[6];
    CAM0(0x220) = g_0076EC60[7];
}

/* The lasting effects of unit `u`'s side (two words) for the lead unit's kind `kind`: two 0x168
 * effects for kind 2, one 0x167 for kind 1. */
static inline void side_effects(u8 *u, int kind, u32 flag)
{
    if (kind == 2) {
        SPAD_D60 = 9;
        g_0072C750[u[0x14E]].a = PS2_ADDR(func_001C8340(0x168, EYE, 0, flag | 0x325));
        g_0072C750[u[0x14E]].b = PS2_ADDR(func_001C8340(0x168, EYE, 0, flag | 0x325));
    } else if (kind == 1) {
        SPAD_D60 = 9;
        g_0072C750[u[0x14E]].a = PS2_ADDR(func_001C8340(0x167, EYE, 0, flag | 0x325));
        g_0072C750[u[0x14E]].b = 0;
    }
}

/* The shadow colour (0x00574D90, alpha 255) to VU1: a DMA tag and a VIF UNPACK of one quadword
 * at the scratchpad write cursor (0x70000158). */
static inline void shadow_colour_packet(void)
{
    u32 *p = PS2_LOADP(u32 *, PS2_PTR(0x70000158));

    p[0] = 0x10000001;
    p[1] = 0;
    PS2_STOREP(u32 *, PS2_PTR(0x70000158), p + 2);
    DMA_PUT(0);
    DMA_PUT(0x6C010001);                 /* VIF UNPACK V4-32, 1 to 1 */
    g_00574D90[3] = 255.0f;
    v4_ftoi4(PS2_LOADP(u32 *, PS2_PTR(0x70000158)), g_00574D90);
    SP_CURSOR += 0x10;
}

/* The corners of the whole screen (512 x 448). */
static inline void full_screen(float *corners)
{
    ScreenPoint *q = (ScreenPoint *)corners;

    q[0].x = 0.0f;
    q[0].y = 0.0f;
    q[1].x = 512.0f;
    q[1].y = 0.0f;
    q[2].x = 0.0f;
    q[2].y = 448.0f;
    q[3].x = 512.0f;
    q[3].y = 448.0f;
}

/* The middle of unit `u`'s nodes 7 and 6 (their positions at +0x30). */
static inline void node_middle(float *out, u8 *u)
{
    float *a = func_0016A170(u, 7);
    float *b = func_0016A170(u, 6);

    v4_sub(out, b + 12, a + 12);
    v4_scale(out, out, 0.5f);
    v4_add(out, out, a + 12);
}

/* The officer slot of officer `k`, else 0. */
static inline int officer_slot(u32 k)
{
    return k < 0x1A ? func_0019A5A0(func_002F27D0(k)) : 0;
}

/* Camera place `slot` of the place file (+0x48: +4 offset of the 0x140-byte officer blocks),
 * entry +4 (0x20 bytes each). */
static inline float *seq_place(u8 *s, int slot)
{
    u8 *base = PS2_LOADP(u8 *, s + 0x48);

    return (float *)(base + *(int *)(base + 4) + slot * 0x140 + SEQ_INT(s, 4) * 0x20);
}

/* (a byte passed on: the original converts both choices) */
static inline u8 same_byte(u8 k)
{
    return k;
}

/* The kind byte (+0x1C) of unit `u`'s record (+0x110), 0x6A without one. */
static inline u8 unit_kind(u8 *u)
{
    u8 *r = PS2_LOADP(u8 *, u + 0x110);
    u8 k;

    k = r != 0 ? same_byte(r[0x1C]) : same_byte(0x6A);
    return k;
}

/* (the same as an int: the original has both) */
static inline int unit_kind_2(u8 *u)
{
    u8 *r = PS2_LOADP(u8 *, u + 0x110);

    return (u8)(r != 0 ? r[0x1C] : 0x6A);
}

/* The camera place of the second unit `o`: by its player's officer for players (side < 2), by
 * its record's kind otherwise (kinds 0x1A-0x23, 0x26, 0x2A in a second table of 0x40-byte blocks
 * at place file +0x10). */
static inline float *other_place(u8 *s, u8 *o)
{
    u8 *base;
    u8 k;

    if (o[0x14E] < 2)
        return seq_place(s, officer_slot(PLAYER_OFFICER(o[0x14E])));
    if ((int)unit_kind(o) >= 0 && (int)unit_kind(o) < 0x1A)
        return seq_place(s, officer_slot(unit_kind(o)));
    k = unit_kind(o);
    if (k >= 0x1A && k < 0x24)
        k = k - 0x1A;
    else if (k == 0x26)
        k = 10;
    else if (k == 0x2A)
        k = 11;
    base = PS2_LOADP(u8 *, s + 0x48);
    return (float *)(base + *(int *)(base + 0x10) + k * 0x40 + SEQ_INT(s, 4) * 0x20);
}

/* The camera follower of side `k`. */
static inline int *follower_of(int k)
{
    return g_005B49E0[k];
}

/* The effect of officer `k`'s slot (0x00425F30). */
static inline int officer_effect(int k)
{
    int slot;

    if (k >= 0 && k < 0x1A)
        slot = func_0019A5A0(func_002F27D0(k));
    else
        slot = 0;
    return g_00425F30[slot];
}


static inline Place *near_of(int side, int k)
{
    return &g_0076E9C0[side].near[k];
}
/* Place `k` of a side. */
static inline Place *place_of(SidePlaces *side, int k)
{
    return &side->place[k];
}

/* Whether time `t` is before the last frame of motion `mo` (+8: its frames). */
static inline int before_end(float t, u8 *mo)
{
    return t <= (float)(u32)(*(int *)(mo + 8) - 1);
}

/* The first unit's next phase, its timer back to 0. */
static inline void next_phase(u8 *s)
{
    SEQ_INT(s, 0x24)++;
    SEQ_F32(s, 0xC) = 0.0f;
}

/* The second unit's next phase, its timer back to 0. */
static inline void next_phase_2(u8 *s)
{
    SEQ_INT(s, 0x28)++;
    SEQ_F32(s, 0x10) = 0.0f;
}

/* 0x00255620, 0x4D8 bytes, matching. One frame of duel kind 0 (one unit, `s` the duel state): before
 * phase 4 the two cameras are placed; phases 0-5 show the start effect (by the unit's kind
 * +0x182), wait 25, show the place effect, run the view 55 frames (unit slowed to 3/55), then put
 * the camera back and give the unit its end effects, and finally follow it (0x00164440). Returns
 * 1. */
int func_00255620(u8 *s)
{
    int kind, fx_a, fx_b, fx_end;
    u8 *lead = SEQ_UNIT(s, 0);
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    float step;

    if (*(u32 *)(s + 0x24) < 4) {
        func_00254470(CAMERA_K(0), (float *)near_of(lead[0x14E], SEQ_INT(s, 4)), lead,
                      lead + 0x40);
        func_00254470(g_005B4BC0[0], (float *)&g_0076E9C0[lead[0x14E]].start[SEQ_INT(s, 0x34)], lead,
                      lead + 0x40);
    }

    step = SEQ_F32(s, 8);
    kind = lead[0x182];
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
    if (BIT(lead, 0x19D, 5))
        fx_b = 0x164;

    switch (*(u32 *)(s + 0x24)) {
    case 0:
        SPAD_D60 = 5;
        func_001C8620(g_0072CEB0[lead[0x14E]], fx_a, EYE, 0, flag | 0x324);
        s[0x6D] = 1;
        next_phase(s);
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 2:
        SPAD_D60 = 7;
        func_001C8620(s + 0x150, fx_b, EYE, FX_PLACE(g_00410AD0 + SEQ_INT(s, 4) * 0x10), flag | 0x221);
        next_phase(s);
        break;
    case 3:
        step *= 3.0f / 55.0f;
        func_0020EFF0(SEQ_F32(s, 8), s + 0x90);
        if (55.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 4:
        restore_camera();
        s[0x6D] = 0;
        g_0045CC80 = 8;
        SPAD_D60 = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        side_effects(lead, kind, flag);
        next_phase(s);
        break;
    case 5:
        FOLLOW(g_005B49E0[0], SEQ_F32(s, 8), 50.0f);
        break;
    }

    func_00150290(lead, (const float *)PS2_PTR(0x700000C0), 0);
    func_0015EE10(step, 1.0f, lead);
    func_0020F040((float *)(s + 0x90), CAMERA_K(0), 0, 0);
    func_001C8A00();
    return 1;
}

/* 0x00255B00, 0x1FC bytes, matching. Draws duel kind 0 (unless in phase 5): the screen quads of the
 * current camera place (place file +8 offset, 0x60 bytes per place: up to three quads by the
 * flags 0x0045CDF4..0x0045CDFC, the second and third blended by the word at 0x0040C618) and a
 * full-screen one (flag 0x0045D524), then the shadow colour and the unit in the shadow pass. */
void func_00255B00(u8 *s)
{
    u8 *lead = SEQ_UNIT(s, 0);
    unsigned long long blend = g_0040C618[0];
    float *view = (float *)(s + 0x90);

    if (SEQ_INT(s, 0x24) != 5) {
        u8 *base = (u8 *)PS2_PTR(*(u32 *)(s + 0x48));
        float *quads = (float *)(base + *(int *)(base + 8) + SEQ_INT(s, 4) * 0x60);

        func_0020F130();
        if (g_0045CDF4 != 0)
            SCREEN_QUAD(view, quads, 0.0f, 0.0f, 0);
        if (g_0045CDF8 != 0)
            SCREEN_QUAD(view, quads + 8, 0.03125f, 1.0f, blend);
        if (g_0045CDFC != 0)
            SCREEN_QUAD(view, quads + 16, 0.03125f, 1.0f, blend);
        if (g_0045D524 != 0) {
            float full[8];

            full_screen(full);
            SCREEN_QUAD(view, full, 0.0f, 1.0f, 0);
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
}

/* 0x00255D00, 0xF8 bytes, matching. Starts a duel frame of kind 3: the view through the camera motion of the
 * place file (+0x48, block +0xC), the camera's places saved (0x0076EC60) and brought into the
 * unit's space (0x0076EC40). */
void func_00255D00(u8 *param_1)
{
    u8 *unit = SEQ_UNIT(param_1, 0);
    u8 *file;

    func_00255430(PS2_ADDR(param_1));
    *(float *)(param_1 + 0x20) = 70.0f;
    func_001477C0(param_1 + 0x70);
    file = PS2_LOADP(u8 *, param_1 + 0x48);
    func_001479C0((u32 *)(file + *(int *)(file + 0xC)), param_1 + 0x70);
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    func_00254330((u8 *)&g_0076EC40, g_005B4BC0[0], unit, unit + 0x40);
    g_0045D374 = 3;
}

/* 0x00255E00, 0x9C bytes, matching. Ends a duel frame of kind 3: the camera back to its saved place. */
void func_00255E00(int param_1)
{
    g_0045D374 = 0;
    restore_camera();
}

/* 0x00255EA0, 0x45C bytes, matching. One frame of duel kind 1: the camera (0x005B4BC0) is placed from the
 * duel state's place (+0x34, the 8-float record at 0x0076E9C0 + side * 0x140 + 0xE0), moved
 * while the motion (+0x70) lasts by its components 3-5 turned by the record's angle (word 7)
 * through the view matrix; phase 0 shows the unit's effect (at its node middle or position when
 * the unit has nodes, 0x001C7F30, else on the camera 0x001C8340) and skips to phase 2; phase 1
 * waits 10, phase 2 holds the unit 50 frames. Returns 1. */
int func_00255EA0(u8 *s)
{
    float mid[4] __attribute__((aligned(16)));
    Place pos;
    float key[8];
    float m[4][4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    u8 *lead = SEQ_UNIT(s, 0);
    float step = SEQ_F32(s, 8);
    u32 flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    Place *from = place_of(&g_0076E9C0[lead[0x14E]], SEQ_INT(s, 0x34));
    u8 *eye;

    if (from != 0) {
        pos = *from;
    } else {                            /* (never) */
        pos.to[0] = g_0076EC40.to[0];
        pos.to[1] = g_0076EC40.to[1];
        pos.to[2] = g_0076EC40.to[2];
        pos.at[0] = g_0076EC40.at[0];
        pos.at[1] = g_0076EC40.at[1];
        pos.at[2] = g_0076EC40.at[2];
        pos._18 = g_0076EC40._18;
        pos.angle = g_0076EC40.angle;
    }
    if (before_end(SEQ_F32(s, 0x1C), PS2_LOADP(u8 *, s + 0x70))) {
        func_001479D0(SEQ_F32(s, 0x1C), s + 0x70, key);
        v[0] = key[3];
        v[1] = key[4];
        v[2] = key[5];
        v[3] = 0.0f;
        m4_turn_z(m, PS2_PTR(0x70000000), pos.angle);
        m4_apply(v, m, v);
        pos.at[0] += v[0];
        pos.at[1] += v[1];
        pos.at[2] += v[2];
    }
    func_00254470(g_005B4BC0[0], (float *)&pos, lead, lead + 0x40);

    switch (SEQ_INT(s, 0x24)) {
    case 0:
        s[0x6D] = 1;
        step = 0.0f;
        SPAD_D60 = 0;
        if (func_003E23E0(lead) != 0) {
            if (*(u32 *)(lead + 0x11C) != 0)
                node_middle(mid, lead);
            else
                v4_copy(mid, lead + 0x40);
            if (func_003E2510(lead) != 0)
                flag |= 8;
            SPAD_D60 = 9;
            func_001C7F30(func_003E2390(lead), mid, 0, flag | 0x220);
        } else {
            SPAD_D60 = 9;
            eye = (u8 *)PS2_PTR(g_0045D2C0) + 0x1C0;
            func_001C8340(func_003E2390(lead), eye, 0, flag | 0x228);
        }
        next_phase(s);                  /* (two steps on: phase 1 is skipped) */
        next_phase(s);
        break;
    case 1:
        if (10.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 2:
        step = 0.0f;
        if (50.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 3:
        break;
    }

    func_00150290(lead, (const float *)PS2_PTR(0x700000C0), 0);
    func_0015EE10(step, 1.0f, lead);
    func_001C8A00();
    return 1;
}

/* 0x00256310, 0x26C bytes, matching. Starts a duel frame: the two screen corners are copied to the duel's
 * record (0x0076EC60), the four gauges read their officers' life, the two bars are set. */
typedef struct { u8 b[0x400]; } Corners;
extern Corners g_005B4E00;
void func_00256310(u8 *param_1)
{
    int i;
    u8 *d;
    u8 *s;
#ifndef SW2E_PC
    void func_0020EFB0(float *, float *, float);
#endif

    func_00255430(PS2_ADDR(param_1));
    func_002EB210();
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    *(float *)(param_1 + 0x20) = 500.0f;
    *(int *)(param_1 + 0x28) = 8;
    *(int *)(param_1 + 0x2C) = 8;
    *(int *)(param_1 + 0x30) = 8;
    for (i = 0; i < 2; i++)
        func_0017A920(CAMERA_K(i));
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    s = (u8 *)&g_005B4E00;
    d = SAVED_CAM + 0x20;
    CORNER_COPY(d, s + 0x1C0);
    for (i = 0; i < 4; i++) {
        int o = ((int *)param_1)[i + 14];
        if (o != 0)
            *(float *)(param_1 + i * 4 + 0x4C) = *(float *)((u8 *)PS2_PTR(o) + 0x54);
        *(int *)(param_1 + i * 4 + 0x5C) = 0;
    }
    *(u32 *)(param_1 + 4) = 0;
    GAUGE_SET(param_1 + 0x90, *(u32 *)(param_1 + 4));
    *(u32 *)(param_1 + 4) = 1;
    GAUGE_SET(param_1 + 0xC0, *(u32 *)(param_1 + 4));
    g_0045D374 = 1;
}

/* 0x00256620, 0x107C bytes, matching. One frame of duel kind 2 (two units, `s` the duel state): before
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
    u8 *lead = SEQ_UNIT(s, 0), *other = SEQ_UNIT(s, 1), *u;
    int officer = PLAYER_OFFICER(lead[0x14E]);
    float step_a, step_b, guard_step;
    float c[4];
    int kind, fx_end, k, id, glow_id;
    u32 flag, i;

    if (*(u32 *)(s + 0x24) < 5) {
        SEQ_INT(s, 4) = 0;
        func_00254470(CAMERA_K(0), seq_place(s, officer_slot(officer)), lead, lead + 0x40);
        SEQ_INT(s, 4) = 1;
        func_00254470(CAMERA_K(1), other_place(s, other), other, other + 0x40);
    }

    id = 0x164;
    glow_id = 0x145;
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
            ((Seq *)s)->phase[k] = 0;
            s[0x6C] &= (u8)~(1 << k);
        }
    }

    /* ---- the lead unit ---- */
    SEQ_INT(s, 4) = 0;
    flag = lead[0x14E] == 0 ? 0x40 : 0x80;
    switch (*(u32 *)(s + 0x24)) {
    case 0:
        next_phase(s);
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 2:
        if (other[0x14E] < 2) {
            SP_LAYER = 7;
            func_001C8620(s + 0x150, id, g_005B4BC0_s[lead[0x14E]].eye,
                          FX_PLACE(g_00410AD0_s[((PairSeq *)s)->idx]), flag | 0x221);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[lead[0x14E]].b, glow_id, g_005B4BC0_s[lead[0x14E]].eye, 0, flag | 0x324);
        } else {
            SP_LAYER = 7;
            func_001C8620(s + 0x150, id, g_005B4BC0_s[0].eye,
                          FX_PLACE(g_00410AD0_s[((PairSeq *)s)->idx]), 0x261);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[0].b, glow_id, g_005B4BC0_s[0].eye, 0, 0x364);
        }
        next_phase(s);
        break;
    case 3:
        step_a *= 3.0f / 55.0f;
        func_0020EFF0(SEQ_F32(s, 8), s + 0x90);
        if (55.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 4:
        step_a = 0.0f;
        if (SEQ_INT(s, 0x28) == 4) {
            u8 *first = SEQ_UNIT(s, 0);

            if (first != 0) {
                for (k = 0; k < 4u; k++) {
                    u = (u8 *)PS2_PTR(((Seq *)s)->unit[k]);
                    if (u != 0) {
                        ((Seq *)s)->time[k] = func_002545C0(u);
                        if (u != first)
                            func_00254A60(first, u);
                    }
                }
            }
            func_00254C60(s, g_005B4BC0[0]);
            s[0x6D] = 1;
            if (g_00425FA0[officer] != 0) {
                node_middle(c, lead);
                SP_LAYER = 9;
                func_001C7F30(officer_effect(officer), c, 0, 0x220);
                node_middle(c, other);
                func_001C7F30(officer_effect(officer), c, 0, 0x220);
            } else {
                SP_LAYER = 9;
                func_001C8340(officer_effect(officer), g_005B4BC0_s[0].eye, 0, 0x228);
            }
            next_phase(s);
        } else if (25.0f <= SEQ_F32(s, 0xC) && SEQ_INT(s, 0x28) == 8) {
            BIT(lead, 0x19D, 5) = 0;
            /* (two steps on: phase 5 is skipped) */
            next_phase(s);
            next_phase(s);
        }
        break;
    case 5:
        step_a = 0.0f;
        if (60.0f <= SEQ_F32(s, 0xC))
            next_phase(s);
        break;
    case 6:
        SEQ_F32(s, 0x20) = SEQ_F32(s, 0x1C) + 15.0f;
        if (g_00669F60[0] & 2)
            func_0017AA80(g_005B4BC0[0], 0);
        else
            func_0017A920(g_005B4BC0[0]);
        restore_camera();
        s[0x6D] = 0;
        g_0045CC80 = 8;
        func_00254610(SEQ_F32(s, 0x4C), lead);
        SP_LAYER = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        side_effects(lead, kind, flag);
        next_phase(s);
        g_00669F60[0] &= ~0x200;
        break;
    case 7:
        FOLLOW(follower_of(lead[0x14E]), SEQ_F32(s, 8), 50.0f);
        break;
    }

    /* ---- the second unit ---- */
    SEQ_INT(s, 4) = 1;
    flag = other[0x14E] == 0 ? 0x40 : 0x80;
    switch (*(u32 *)(s + 0x28)) {
    case 0:
        next_phase_2(s);
        break;
    case 1:
        if (25.0f <= SEQ_F32(s, 0x10))
            next_phase_2(s);
        break;
    case 2:
        if (other[0x14E] < 2) {
            SP_LAYER = 7;
            func_001C8620(((PairSeq *)s)->fx1, id, g_005B4BC0_s[other[0x14E]].eye,
                          FX_PLACE(g_00410AD0_s[((PairSeq *)s)->idx]), flag | 0x221);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[other[0x14E]].b, glow_id, g_005B4BC0_s[other[0x14E]].eye, 0, flag | 0x324);
        } else {
            SP_LAYER = 7;
            func_001C8620(((PairSeq *)s)->fx1, id, g_005B4BC0_s[0].eye,
                          FX_PLACE(g_00410AD0_s[((PairSeq *)s)->idx]), 0x2A1);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[1].b, glow_id, g_005B4BC0_s[0].eye, 0, 0x3A4);
        }
        next_phase_2(s);
        break;
    case 3:
        step_b *= 3.0f / 55.0f;
        func_0020EFF0(SEQ_F32(s, 8), s + 0xC0);
        if (SEQ_F32(s, 0xE0) <= 0.0f)
            g_00669F60[0] |= 0x200;
        if (55.0f <= SEQ_F32(s, 0x10))
            next_phase_2(s);
        break;
    case 4:
        step_b = 0.0f;
        next_phase_2(s);
        break;
    case 5:
        step_b = 0.0f;
        if (60.0f <= SEQ_F32(s, 0x10))
            next_phase_2(s);
        break;
    case 6:
        SP_LAYER = 0;
        func_001C8780(fx_end, (int)PS2_ADDR(other), 10, flag | 0x208);
        func_00253300(4, other);
        if (other[0x14E] < 2)
            side_effects(other, kind, flag);
        func_00254610(SEQ_F32(s, 0x50), other);
        next_phase_2(s);
        break;
    case 7:
        if (other[0x14E] < 2)
            FOLLOW(follower_of(other[0x14E]), SEQ_F32(s, 8), 50.0f);
        break;
    default:
        step_b = 0.0f;
        break;
    }

    /* ---- the units ---- */
    for (i = 0; i < 4; i++) {
        u8 *u = (u8 *)PS2_PTR(((Seq *)s)->unit[i]);
        if (u != 0) {
            func_00150290(u, (const float *)PS2_PTR(0x700000C0), 0);
            if (i != 0 && u[0x14E] < 2) {
                func_00177530(u[0x14E]);
                *(u32 *)(u + 0x13C) &= 4;
            }
            func_0015EE10(step_a, 1.0f, u);
        }
    }

    /* the bodyguards (units 0x89 + side * 3 + k) of a unit of kind 4 */
    if (unit_kind_2(lead) == 4) {
        guard_step = step_a;
        u = lead;
    } else if (unit_kind_2(other) == 4) {
        guard_step = step_b;
        u = other;
    } else {
        u = 0;
    }
    if (u != 0) {
        for (k = 0; k < 3; k++) {
            u8 *b = g_00574DE0[k + (u[0x14E] * 3 + 0x89)];

            if (b != 0 && BIT(b, 0x198, 1) && b[0x15A] == 3)
                func_0015EE10(guard_step, 1.0f, b);
        }
    }

    func_0020F040((float *)(s + 0x90), CAMERA_K(0), lead[0x14E], 1);
    func_0020F040((float *)(s + 0xC0), CAMERA_K(1), other[0x14E], 1);
    func_001C8A00();
    return 1;
}

/* Draws unit `u` (seen by `view` / camera `cam`) in a half of the screen (`rect`). */
#ifdef SW2E_PC
#define DRAW_HALF(u, view, rect, cam, half, side)                                              \
    func_002576A0((int)PS2_ADDR(u), (int)PS2_ADDR(view), (int)PS2_ADDR(rect), (int)PS2_ADDR(cam), half, side)
#else
#define DRAW_HALF(u, view, rect, cam, half, side) func_002576A0(u, view, rect, cam, half, side)
#endif

/* The order a half is drawn in: the lead unit's half first. */
typedef enum { HALF_LEAD, HALF_OTHER, HALF_ALONE = 4 } HalfOrder;

/* Whether the sequence `s` (phase `phase`) shows its waiting phases 5-6: the second unit's for
 * kinds 2 and 4, the lead's for kind 3. */
static inline int is_waiting(u8 *s, u32 phase)
{
    int waiting;

    switch (SEQ_INT(s, 0)) {
    case 2:
        waiting = SEQ_INT(s, 0x28) == 5 || SEQ_INT(s, 0x28) == 6;
        break;
    case 3:
        waiting = phase == 5 || phase == 6;
        break;
    case 4:
        waiting = SEQ_INT(s, 0x28) == 5 || SEQ_INT(s, 0x28) == 6;
        break;
    default:
        waiting = 0;
        break;
    }
    return waiting;
}

/* The corners of the half of the screen between the lines `top` and `bottom`. */
static inline void set_half(float *corners, float top, float bottom)
{
    ScreenPoint *q = (ScreenPoint *)corners;

    q[0].x = 0.0f;
    q[0].y = top;
    q[1].x = 512.0f;
    q[1].y = top;
    q[2].x = 0.0f;
    q[2].y = bottom;
    q[3].x = 512.0f;
    q[3].y = bottom;
}

/* 0x002577C0, 0x358 bytes, matching. Draws duel kind 2 split screen (before phase 6, and not while the
 * sequence's waiting phases 5-6 run: the second unit's for kinds 2 and 4, the lead's for kind 3):
 * the top half (flag 0x0045CE10) for the unit on side 0 and the bottom half (flag 0x0045CE14,
 * camera 0x005B4E00 for two players) for side 1, each by 0x002576A0; with a computer second unit
 * both halves use the camera 0x005B4BC0 and the extra passes 0x001C95C0 (0, 2) / (1, 3) by the
 * flags 0x0045CE18 / 0x0045CE1C. */
void func_002577C0(u8 *s)
{
    u32 phase = *(u32 *)(s + 0x24);
    u8 *u = SEQ_UNIT(s, 0), *lead = u, *other = SEQ_UNIT(s, 1), *u2, *cam;
    float *view;
    float rect[8];

    if (phase >= 6 || is_waiting(s, phase))
        return;
    if (g_0045CE10 != 0) {
        if (lead[0x14E] == 0) {
            view = (float *)(s + 0x90);
            cam = CAMERA_K(0);
        } else {
            u = other;
            view = (float *)(s + 0xC0);
            cam = CAMERA_K(1);
        }
        shadow_colour_packet();
        set_half(rect, 0.0f, 224.0f);
        g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
        if (other[0x14E] < 2)
            DRAW_HALF(u, view, rect, cam, 0, lead[0x14E] == 0 ? HALF_LEAD : HALF_OTHER);
        else
            DRAW_HALF(u, view, rect, cam, 0, HALF_ALONE);
    }
    if (g_0045CE14 != 0) {
        if (lead[0x14E] == 1) {
            u2 = lead;
            view = (float *)(s + 0x90);
            cam = CAMERA_K(0);
        } else {
            u2 = other;
            view = (float *)(s + 0xC0);
            cam = CAMERA_K(1);
        }
        set_half(rect, 224.0f, 448.0f);
        if (other[0x14E] < 2) {
            g_0045D2C0 = PS2_ADDR(g_005B4BC0[1]);
            DRAW_HALF(u2, view, rect, cam, 1, lead[0x14E] == 1 ? HALF_LEAD : HALF_OTHER);
        } else {
            g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
            DRAW_HALF(u2, view, rect, cam, 1, HALF_ALONE);
        }
    }
    if (other[0x14E] >= 2) {
        g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
        if (g_0045CE18 != 0)
            func_001C95C0(0, 2);
        if (g_0045CE1C != 0)
            func_001C95C0(1, 3);
    }
}

/* 0x00257B20, 0x1A8 bytes, matching. Draws a full-screen cut-in (used by duel kinds 3 and 4): the plain
 * screen quad, the effect slot +0x5D0 with its place (+0x6C0 = 0x0076EE60, +0x6C4 = 0x00410AD0)
 * on the camera 0x0076ECA0, then the shadow colour and every unit that has nodes in the shadow
 * pass (flag bit 3 of +0x198 cleared). */
void func_00257B20(u8 *s)
{
    u8 *u, *fx;
    u32 i;
    float spare[8], off[4], rect[8];
    float *unused = spare;              /* (the original keeps this room and never uses it) */

    full_screen(rect);
    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 0.0f;
    off[3] = 0.0f;
    func_0020F130();
    SCREEN_QUAD(off, rect, 0.0f, 0.0f, 0);
    func_0020F190();
    fx = s + 0x5D0;
    *(u32 *)(fx + 0xF0) = PS2_ADDR(g_0076EE60);
    *(u32 *)(fx + 0xF4) = PS2_ADDR(g_00410AD0);
    g_0045D2C0 = PS2_ADDR(g_0076ECA0);
    func_001CAF50(fx);
    shadow_colour_packet();
    func_0014FCB0(g_005B4BC0[0]);
    func_0014FE00();
    func_001500E0(100);
    for (i = 0; i < 4; i++) {
        u = SEQ_UNIT(s, i);
        if (u != 0 && *(u32 *)(u + 0x11C) != 0) {
            BIT(u, 0x198, 3) = 0;
            func_00147F70(PS2_PTR(*(u32 *)(u + 0x130)), u[0x14F]);
            func_001698D0(u, 0);
        }
    }
}

extern u8 g_0076E940[][0x20];          /* the camera offsets of 0x002582D0 */
extern float g_0045D528;               /* degrees the opening camera has turned */
#define RAND_SEED SP_RANDOM                            /* the LCG random seed */
#define VIEW_MTX ((float *)PS2_PTR(0x70000000))        /* (scratchpad) a 4 x 4 matrix (the view?) */

/* The duel's actor k (0..3), or 0. */
#define DUEL_ACTOR(o, k) ((u8 *)PS2_PTR(((ps2ptr *)((o) + 0x38))[k]))

#define RANDOM() ((RAND_SEED = RAND_SEED * 0x41C64E6D + 0x3039) >> 16 & 0xFFFF)

/* No player actor: the original reads address 0x90, in the PS2's low memory. */
#ifdef SW2E_PC
#define PICKED_OR_LOW_RAM(p) ((p) = (p) != 0 ? (p) : (u8 *)PS2_PTR(0))
#else
#define PICKED_OR_LOW_RAM(p) ((void)0)
#endif

/* The record of the move test 0x001F2EF0 (PS2 addresses; `hit`: something is in the way). */
typedef struct {
    u32 from, to, unit;
    float radius, height;
    u32 _14;
    u8 hit;
    u8 _19[0x27];
} MoveTest;

/* 0x00257CD0, 0x37C bytes, matching. Places the duel's actors in a ring: their mean position, then actor k
 * moved 80 units from it at angle k * 360 / n degrees (n = actors present), when the move test
 * (0x001F2EF0) is clear, and turned to face along that angle. As in the original, the second loop
 * runs over the first n slots only. */
void func_00257CD0(u8 *o)
{
    float mean[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float to[4], dir[4], d[4];
    MoveTest rec;
    u8 *u;
    float step, radius, angle, diff;
    u32 i, n;

    n = 0;
    for (i = 0; i < 4; i++) {
        u = DUEL_ACTOR(o, i);
        if (u != 0) {
            n++;
            v4_add(mean, mean, u + 0x90);
        }
    }
    if (n == 0)
        return;
    v4_scale(mean, mean, 1.0f / (float)n);
    radius = 80.0f;
    step = (PI_F * (360.0f / (float)n)) / 180.0f;
    for (i = 0; i < n; i++) {
        u = DUEL_ACTOR(o, i);
        if (u == 0)
            continue;
        angle = step * (float)i;
        dir[0] = func_00136C88(angle);
        dir[1] = 0.0f;
        dir[2] = func_00136AB0(angle);
        dir[3] = 0.0f;
        v4_scale(dir, dir, radius);
        v4_add(to, mean, dir);
        rec.from = PS2_ADDR(u + 0x90);
        rec.to = PS2_ADDR(to);
        rec.unit = PS2_ADDR(u);
        rec.radius = *(float *)((u8 *)PS2_PTR(*(u32 *)(u + 0x114)) + 0x88);
        rec.height = *(float *)((u8 *)PS2_PTR(*(u32 *)(u + 0x114)) + 0x84) - 50.0f;
        func_001F2EF0((u8 *)&rec);
        if (rec.hit != 0)
            continue;
        v4_sub(d, to, u + 0x90);
        v4_add(u + 0x90, u + 0x90, d);
        v4_add(u + 0x40, u + 0x40, d);
        diff = f_heading(dir[0], dir[2]) - *(float *)(u + 0x54);
        if (diff > PI_F)
            diff -= TWO_PI_F;
        else if (diff < -PI_F)
            diff += TWO_PI_F;
        func_00254610(*(float *)(u + 0x54) + diff, u);
    }
}

/* 0x00258050, 0x68 bytes, matching. Keeps the places of the sequence's units: +0x40 at +0xB70, +0x90 at
 * +0xBB0, +0x50 at +0xBF0. */
void func_00258050(u8 *o)
{
    int k;

    for (k = 0; k < 4; k++) {
        u8 *u = PS2_LOADP(u8 *, o + k * 4 + 0x38);

        if (u != 0) {
            u8 *d = o + k * 0x10;

            v4_copy(d + 0xB70, u + 0x40);
            v4_copy(d + 0xBB0, u + 0x90);
            v4_copy(d + 0xBF0, u + 0x50);
        }
    }
}

/* 0x002582D0, 0x3C bytes, matching. The camera offsets (two vectors: eye, target) for the duel's actor
 * count and its first actor's kind (+0x14E): table 0x0076E940, rows of 0x20 bytes. */
u8 *func_002582D0(u8 *o)
{
    u8 *lead = DUEL_ACTOR(o, 0);
    int n = func_00254550((int)PS2_ADDR(o)) - 3;

    return g_0076E940[n + lead[0x14E] * 2];
}

/* One chance in two. */
static inline int one_in_two(void)
{
    return RANDOM() % 100 < 50 ? 1 : 0;
}

/* The angle `a` brought back between -pi and pi. */
static inline float view_angle(float a)
{
    if (PI_F < a)
        return a - TWO_PI_F;
    if (!(-PI_F < a))
        return TWO_PI_F + a;
    return a;
}

/* The original's loop is laid out as one that calls something, but no call is left in it: some code
 * the compiler removed (a check of the debug build?). */
#define DEAD_CALL() do { if (0) func_0014FE00(); } while (0)

/* 0x00258310, 0x3D0 bytes, matching. Sets the duel's opening camera: target the actors' mean position,
 * eye 300 units out from it toward one of the player actors (+0x14E below 2, picked at random),
 * turned 90 degrees either way when there are two actors, both at that actor's height - 20, plus
 * the offsets of 0x002582D0; then the camera matrices (0x0017A920) and the turn counter reset. */
void func_00258310(u8 *o, u8 *cam)
{
    ps2ptr actors[4];                   /* (only written) */
    float mean[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float d[4], eye[4], at[4];
    u8 *offs;
    float deg, a, s, c, x;
    u8 *u;
    u32 i, n;
    u8 *pick;

    n = 0;
    pick = 0;
    for (i = 0; i < 4; i++) {
        u = DUEL_ACTOR(o, i);
        actors[i] = PS2_ADDR(u);
        if (u != 0) {
            v4_add(mean, mean, u + 0x90);
            n++;
            if (u[0x14E] < 2 && (pick == 0 || one_in_two()))
                pick = u;
            DEAD_CALL();
        }
    }
    if (n != 0)
        v4_scale(mean, mean, 1.0f / (float)n);
    PICKED_OR_LOW_RAM(pick);
    v4_sub(d, pick + 0x90, mean);
    d[1] = 0.0f;
    v4_normal(d, d);
    if (n == 2)
        deg = one_in_two() ? 90.0f : -90.0f;
    else if (n == 3)
        deg = 0.0f;
    else
        deg = 0.0f;
    a = (PI_F * deg) / 180.0f;
    a = view_angle(a);
    c = f_cos(a);
    s = f_sin(a);
    x = d[0];
    d[0] = c * x + s * d[2];
    d[2] = c * d[2] - s * x;
    v4_scale(d, d, 300.0f);
    v4_copy(at, mean);
    at[1] = *(float *)(pick + 0x94);
    at[1] += -20.0f;
    v4_add(eye, mean, d);
    eye[1] = at[1];
    offs = func_002582D0(o);
    v4_add(eye, eye, offs);
    v4_add(at, at, offs + 0x10);
    func_0017A920(cam);
    v4_copy(cam + 0x1D0, at);
    v4_copy(cam + 0x1C0, eye);
    g_0045D528 = 0.0f;
}

/* 0x002586E0, 0x238 bytes, matching. Turns the duel's opening camera: while the sequence runs (+8 > 0) with
 * 3 or more actors, the eye (+0x1C0) turns 4 degrees a frame about the Y axis of the scratchpad
 * matrix moved to the target (+0x1D0), slowing down over the last 30 of 360 degrees. The
 * matrix inverse is the original's transpose of the rotation rows plus the turned-back
 * translation (orthonormal rows assumed). */
void func_002586E0(u8 *o, u8 *cam)
{
    float p[4], at[4], m[4][4], inv[4][4];
    float step;

    if (*(float *)(o + 8) > 0.0f && (u32)func_00254550((int)PS2_ADDR(o)) > 2) {
        step = 4.0f;
        if (g_0045D528 < 360.0f) {
            if (!(g_0045D528 < 330.0f))
                step *= (360.0f - g_0045D528) / 30.0f;
            v4_copy(p, cam + 0x1C0);
            v4_copy(at, cam + 0x1D0);
            m4_move(m, VIEW_MTX, at);
            m4_inverse(m, m);
            m4_turn_y(inv, m, (PI_F * step) / 180.0f);
            m4_apply(p, inv, p);
            m4_move(m, VIEW_MTX, at);
            m4_apply(p, m, p);
            v4_copy(cam + 0x1C0, p);
            g_0045D528 += step;
        }
    }
}

/* 0x00258920, 0x120 bytes, matching. Starts a duel frame of a cut-in: the camera's places are saved
 * (0x0076EC60) and brought into the unit's space (0x0076EC40), the view is set. */
void func_00258920(u8 *param_1)
{
    u8 *unit = SEQ_UNIT(param_1, 0);
#ifndef SW2E_PC
    void func_0020EFB0(float *, float *, float);
#endif

    func_00255430(PS2_ADDR(param_1));
    *(float *)(param_1 + 0x20) = 500.0f;
    func_002EB210();
    func_0017A920(CAMERA_K(0));
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    func_00254330((u8 *)&g_0076EC40, g_005B4BC0[0], unit, unit + 0x40);
    GAUGE_SET(param_1 + 0x90, *(int *)(param_1 + 4));
    g_0045D374 = 1;
}

/* The end effect of a unit of kind `kind` (+0x182). */
static inline int seq_effect(int kind)
{
    if (kind == 2)
        return 0x15E;
    if (kind == 1)
        return 0x159;
    return 0x154;
}

/* Player `k`'s next step. */
static inline void next_step(PairSeq *s, int k)
{
    s->step[k]++;
    s->timer[k] = 0.0f;
}

/* The kind byte of unit `u` (+0x110 record, +0x1C), 0x6A without a record. */
static inline u8 kind_of(u8 *u)
{
    return *(ps2ptr *)(u + 0x110) != 0 ? ((u8 *)PS2_PTR(*(ps2ptr *)(u + 0x110)))[0x1C] : 0x6A;
}

/* The two marks of a player's unit `u` of kind `kind` (2: two, 1: one). */
static inline void put_marks(u8 *u, int kind, u32 flags)
{
    if (kind == 2) {
        SP_LAYER = 9;
        flags |= 0x325;
        g_0072C750_s[u[0x14E]][0] = PS2_ADDR(func_001C8340(0x168, EFFECT_CAM, 0, flags));
        g_0072C750_s[u[0x14E]][1] = PS2_ADDR(func_001C8340(0x168, EFFECT_CAM, 0, flags));
    } else if (kind == 1) {
        SP_LAYER = 9;
        g_0072C750_s[u[0x14E]][0] = PS2_ADDR(func_001C8340(0x167, EFFECT_CAM, 0, flags | 0x325));
        g_0072C750_s[u[0x14E]][1] = 0;
    }
}

/* Bit 5 of +0x19D. */
static inline void set_19D_5(u8 *u, int v)
{
    ((SFlags8 *)(u + 0x19D))->f5 = v;
}

typedef struct { float v[4]; } FloatQuad;
extern FloatQuad g_00410B10_q[];         /* the effect ids by number of units (whole numbers) */

/* How many units take part. */
static inline int units_in(PairSeq *s)
{
    u32 i;
    int n = 0;

    for (i = 0; i < 4; i++) {
        if (s->unit[i] != 0)
            n++;
    }
    return n;
}

/* 0x00258AC0, 0x764 bytes, matching. One frame of a sequence object `s` (+4 / +0x34 camera place
 * indices, +8 step, +0xC timer, +0x1C / +0x20 times, +0x24 phase, +0x38 four unit pointers,
 * +0x5C a float per unit, +0x6D busy, +0x90 a second camera?, +0x150 / +0x5D0 effect slots?):
 * phases 0-7 show an effect, wait, place the camera and the units (phase 4, by how many units
 * take part), then end by putting the camera back and giving the side's units their effects
 * (by the lead unit's kind +0x182). Each frame the units are updated (0x0015EE10, with the step
 * frozen in phases 4-5 and slowed in phase 3). Returns 1. */
int func_00258AC0(u8 *o)
{
    PairSeq *s = (PairSeq *)o;
    u32 k; int start;
    u8 *lead = (u8 *)PS2_PTR(s->unit[0]);
    int id, effect;
    u8 *first, *u;
    float dt;
    int kind, n;
    u32 flag;
    int ids[4];
    u32 j;

    n = lead[0x14E];
    flag = n == 0 ? 0x40 : 0x80;
    if ((u32)s->step[0] < 5) {
        func_00254470(CAMERA_K(0), (float *)PS2_PTR(s->idx * 0x20 + (int)PS2_ADDR(g_0076E9C0_s[n].v)), lead, lead + 0x40);
        func_0017A920(g_005B4BC0_s[0].b);
        func_00254470(g_005B4BC0_s[0].b, (g_0076E9C0_s[lead[0x14E]].v[s->place] + 32), lead, lead + 0x40);
        func_0017AC50(g_005B4BC0_s[0].b);
    }
    kind = lead[0x182];
    dt = s->dt;
    if (kind == 2) {
        start = 0x15C;
        effect = 0x15E;
    } else if (kind == 1) {
        start = 0x157;
        effect = 0x159;
    } else {
        start = 0x152;
        effect = 0x154;
    }
    if (func_003E2640(lead) != 0)
        start++;
    /* the effect by the number of units taking part (0x164, 0x164, 0x165, 0x166) */
    *(FloatQuad *)ids = g_00410B10_q[0];
    id = ids[units_in(s) - 1];

    switch (s->step[0]) {
    case 0:
        SP_LAYER = 5;
        func_001C8620(g_0072CEB0_s[lead[0x14E]].b, start, g_005B4BC0_s[0].eye, 0, 0x324);
        s->busy = 1;
        if (g_00669F60_s[0] & 2)
            g_00669F60_s[0] |= 0x200;
        next_step(s, 0);
        break;
    case 1:
        if (25.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 2:
        SP_LAYER = 7;
        func_001C8620(s->fx0, id, (u8 *)PS2_PTR(func_002540A0()), FX_PLACE(g_00410AD0_s[s->idx]), 0x221);
        next_step(s, 0);
        break;
    case 3:
        dt *= 0.054545455f;              /* 3 / 55 */
        func_0020EFF0(s->dt, s->view0);
        if (55.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 4:
        dt = 0.0f;
        func_00258050(o);
        first = (u8 *)PS2_PTR(s->unit[0]);
        if (func_00254550((int)PS2_ADDR(o)) == 2) {
            if (first != 0) {
                for (j = 0; j < 4; j++) {
                    u = (u8 *)PS2_PTR(s->unit[j]);
                    if (u != 0) {
                        s->dist[j] = func_002545C0(u);
                        if (u != first)
                            func_00254A60(first, u);
                    }
                }
            }
            func_00254C60(o, g_005B4BC0_s[0].b);
        } else {
            func_00257CD0(o);
            func_00258310(o, g_005B4BC0_s[0].b);
        }
        s->busy = 1;
        SP_LAYER = 7;
        func_001C8620(s->fx2, id, (u8 *)PS2_PTR(func_002540A0()), FX_PLACE(g_00410AD0_s[0]), 0x221);
        next_step(s, 0);
        if (func_00254550((int)PS2_ADDR(o)) == 2)
            s->timer[0] = 60.0f;
        break;
    case 5:
        dt = 0.0f;
        func_002586E0(o, g_005B4BC0_s[0].b);
        if (120.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 6:
        s->t20 = 15.0f + s->t1C;
        if (g_00669F60_s[0] & 2)
            func_0017AA80(g_005B4BC0_s[0].b, 0);
        else
            func_0017A920(g_005B4BC0_s[0].b);
        g_005B4D80_f[0] = g_0076EC60_f[0];
        g_005B4D84_f[0] = g_0076EC64_f[0];
        g_005B4D88_f[0] = g_0076EC68_f[0];
        g_005B4D8C_f[0] = 1.0f;
        g_005B4D90_f[0] = g_0076EC6C_f[0];
        g_005B4D94_f[0] = g_0076EC70_f[0];
        g_005B4D98_f[0] = g_0076EC74_f[0];
        g_005B4D9C_f[0] = 1.0f;
        g_005B4DE4_f[0] = g_0076EC78_f[0];
        g_005B4DE0_f[0] = g_0076EC7C_f[0];
        s->busy = 0;
        g_0045CC80 = 8;
        SP_LAYER = 0;
        func_001C8780(effect, (int)PS2_ADDR(lead), 10, flag | 0x208);
        func_00253300(4, lead);
        put_marks(lead, kind, flag);
        func_002580C0(o);
        next_step(s, 0);
        break;
    case 7:
        if (g_00669F60_s[0] & 2)
            g_00669F60_s[0] |= 0x200;
        FOLLOW_CAM(g_005B49E0_s[0].w, s->dt, 50.0f);
        break;
    }

    for (k = 0; k < 4; k++) {
        u8 *u = (u8 *)PS2_PTR(s->unit[k]);
        if (u != 0) {
            func_00150290(u, (const float *)PS2_PTR(0x700000C0), 0);
            if (k != 0 && u[0x14E] < 2) {
                func_00177530(u[0x14E]);
                *(u32 *)(u + 0x13C) &= 4;
            }
            func_0015EE10(dt, 1.0f, u);
        }
    }
    func_0020F040((float *)s->view0, CAMERA_K(0), 0, 0);
    func_001C8A00();
    return 1;
}

/* 0x00259230, 0x1C4 bytes, matching. Draws a duel view (state +0x24): state 5 by 0x00257B20; states 0-4
 * the frame's three boxes of record +4 (0x60 bytes each, in the file +0x48) at the duel position
 * (+0x90), the drawing set 0x0076ECA0 with the object +0x150, the shadow colour, then the first
 * actor's model drawn with camera 0 (shadow pass 0x0014FCB0 .. 0x001500E0, 0x00147F70,
 * 0x001698D0). */
void func_00259230(int *d)
{
    u8 *s = (u8 *)d;
    u32 state = *(u32 *)(s + 0x24);
    u8 *lead = (u8 *)PS2_PTR(*(u32 *)(s + 0x38));
    unsigned long long blend = g_0040C618[0];
    float *view = (float *)(s + 0x90);

    if (state == 5) {
        func_00257B20(s);
    } else if (state < 6 && state != 5) {
        u8 *file = (u8 *)PS2_PTR(*(u32 *)(s + 0x48));
        float *quads = (float *)(file + *(int *)(file + 8) + *(int *)(s + 4) * 0x60);

        func_0020F130();
        SCREEN_QUAD(view, quads, 0.0f, 0.0f, 0);
        SCREEN_QUAD(view, quads + 8, 0.03125f, 1.0f, blend);
        SCREEN_QUAD(view, quads + 16, 0.03125f, 1.0f, blend);
        func_0020F190();
        g_0045D2C0 = PS2_ADDR(g_0076ECA0);
        func_001CAF50(s + 0x150);
        shadow_colour_packet();
        func_0014FCB0(CAMERA_K(0));
        func_0014FE00();
        func_001500E0(100);
        func_00147F70(PS2_PTR(*(u32 *)(lead + 0x130)), lead[0x14F]);
        func_001698D0(lead, 0);
    }
}

/* 0x00259400, 0x26C bytes, matching. The same for the other duel mode. */
void func_00259400(u8 *param_1)
{
    int i;
    u8 *d;
    u8 *s;
#ifndef SW2E_PC
    void func_0020EFB0(float *, float *, float);
#endif

    func_00255430(PS2_ADDR(param_1));
    func_002EB210();
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    *(float *)(param_1 + 0x20) = 500.0f;
    *(int *)(param_1 + 0x28) = 8;
    *(int *)(param_1 + 0x2C) = 8;
    *(int *)(param_1 + 0x30) = 8;
    for (i = 0; i < 2; i++)
        func_0017A920(CAMERA_K(i));
    CORNER_COPY(SAVED_CAM, g_005B4D80);
    s = (u8 *)&g_005B4E00;
    d = SAVED_CAM + 0x20;
    CORNER_COPY(d, s + 0x1C0);
    for (i = 0; i < 4; i++) {
        int o = ((int *)param_1)[i + 14];
        if (o != 0)
            *(float *)(param_1 + i * 4 + 0x4C) = *(float *)((u8 *)PS2_PTR(o) + 0x54);
        *(int *)(param_1 + i * 4 + 0x5C) = 0;
    }
    *(u32 *)(param_1 + 4) = 0;
    GAUGE_SET(param_1 + 0x90, *(u32 *)(param_1 + 4));
    *(u32 *)(param_1 + 4) = 1;
    GAUGE_SET(param_1 + 0xC0, *(u32 *)(param_1 + 4));
    g_0045D374 = 1;
}

/* 0x00259740, 0xE10 bytes, matching. One frame of a sequence shown for two players (a duel or joint
 * special attack?): each player runs its own step machine (+0x24 for the first, +0x28 for the
 * second: wait, effects 0x221/0x324, camera move, unit gathering, end), then every unit, and the
 * bodyguards of the player whose unit kind is 4, get their frame (func_0015EE10) with a time
 * scaled by the step. Returns 1. */
int func_00259740(u8 *o)
{
    float dt1;
    float dt2;
    float dt_guards;
    int kind;
    int effect;
    u8 *u;
    int id;
    int k;
    u32 j;
    int q;
    u8 *lead;
    u8 *un;
    int m;
    int n;
    int flag;
    u32 flags;
    u8 *first;
    PairSeq *s = (PairSeq *)o;
    int ids[4] = {0x164, 0x164, 0x165, 0x166};
    u8 *u1 = (u8 *)PS2_PTR(s->unit[0]);
    u8 *u2 = (u8 *)PS2_PTR(s->unit[1]);

    if ((u32)s->step[0] < 5) {
        s->idx = 0;
        func_00254470(CAMERA_K(0), g_0076E9C0_s[u1[0x14E]].v[s->idx], u1, u1 + 0x40);
        s->idx = 1;
        func_00254470(CAMERA_K(1), g_0076E9C0_s[u2[0x14E]].v[s->idx], u2, u2 + 0x40);
    }
    dt1 = s->dt;
    dt2 = dt1;
    kind = u1[0x182];
    effect = seq_effect(kind);
    id = ids[func_00254550((int)PS2_ADDR(o)) - 1];
    for (k = 0; k < 4; k++) {
        if (s->restart & SEQ_BIT(k)) {
            s->step[k] = 0;
            s->restart &= (u8)~SEQ_BIT(k);
        }
    }

    /* The first player. */
    s->idx = 0;
    n = u1[0x14E];
    flags = n == 0 ? 0x40 : 0x80;
    switch (s->step[0]) {
    case 0:
        next_step(s, 0);
        break;
    case 1:
        if (25.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 2:
        /* (the original tests the second player's number here) */
        if (u2[0x14E] < 2) {
            SP_LAYER = 7;
            func_001C8620(s->fx0, id, g_005B4BC0_s[u1[0x14E]].eye, FX_PLACE(g_00410AD0_s[s->idx]), flags | 0x221);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[u1[0x14E]].b, 0x145, g_005B4BC0_s[u1[0x14E]].eye, 0, flags | 0x324);
        } else {
            SP_LAYER = 7;
            func_001C8620(s->fx0, id, g_005B4BC0_s[0].eye, FX_PLACE(g_00410AD0_s[s->idx]), 0x261);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[0].b, 0x145, g_005B4BC0_s[0].eye, 0, 0x364);
        }
        next_step(s, 0);
        break;
    case 3:
        dt1 *= 0.054545455f;             /* 3 / 55 */
        func_0020EFF0(s->dt, s->view0);
        if (55.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 4:
        dt1 = 0.0f;
        flag = 0;
        if (s->step[1] == 4) {
            flag = 1;
        } else if (25.0f <= s->timer[0] && s->step[1] == 8) {
            if ((u32)func_00254550((int)PS2_ADDR(o)) > 2) {
                func_00254580((int)PS2_ADDR(o), 1);
                flag = 1;
            }
        } else {
            break;
        }
        if (flag) {
            func_00258050(o);
            first = (u8 *)PS2_PTR(s->unit[0]);
            if (func_00254550((int)PS2_ADDR(o)) == 2) {
                if (first != 0) {
                    for (j = 0; j < 4; j++) {
                        u = (u8 *)PS2_PTR(s->unit[j]);
                        if (u != 0) {
                            s->dist[j] = func_002545C0(u);
                            if (u != first)
                                func_00254A60(first, u);
                        }
                    }
                }
                func_00254C60(o, g_005B4BC0_s[0].b);
            } else {
                func_00257CD0(o);
                func_00258310(o, g_005B4BC0_s[0].b);
            }
            s->busy = 1;
            id = ids[func_00254550((int)PS2_ADDR(o)) - 1];
            SP_LAYER = 7;
            func_001C8620(s->fx2, id, (u8 *)PS2_PTR(func_002540A0()), FX_PLACE(g_00410AD0_s[0]), 0x221);
            next_step(s, 0);
            if (func_00254550((int)PS2_ADDR(o)) == 2)
                s->timer[0] = 60.0f;
        } else {
            set_19D_5(u1, 0);
            func_00258050(o);
            next_step(s, 0);
            next_step(s, 0);
        }
        break;
    case 5:
        dt1 = 0.0f;
        func_002586E0(o, g_005B4BC0_s[0].b);
        if (120.0f <= s->timer[0])
            next_step(s, 0);
        break;
    case 6:
        s->t20 = 15.0f + s->t1C;
        if (g_00669F60_s[0] & 2)
            func_0017AA80(g_005B4BC0_s[0].b, 0);
        else
            func_0017A920(g_005B4BC0_s[0].b);
        g_005B4D80_f[0] = g_0076EC60_f[0];
        g_005B4D84_f[0] = g_0076EC64_f[0];
        g_005B4D88_f[0] = g_0076EC68_f[0];
        g_005B4D8C_f[0] = 1.0f;
        g_005B4D90_f[0] = g_0076EC6C_f[0];
        g_005B4D94_f[0] = g_0076EC70_f[0];
        g_005B4D98_f[0] = g_0076EC74_f[0];
        g_005B4D9C_f[0] = 1.0f;
        g_005B4DE4_f[0] = g_0076EC78_f[0];
        g_005B4DE0_f[0] = g_0076EC7C_f[0];
        s->busy = 0;
        g_0045CC80 = 8;
        func_00254610(s->f4C[0], u1);
        SP_LAYER = 0;
        func_001C8780(effect, (int)PS2_ADDR(u1), 10, flags | 0x208);
        func_00253300(4, u1);
        put_marks(u1, kind, flags);
        func_002580C0(o);
        next_step(s, 0);
        g_00669F60_s[0] &= ~0x200;
        break;
    case 7:
        FOLLOW_CAM(g_005B49E0_s[n].w, s->dt, 50.0f);
        break;
    }

    /* The second player. */
    s->idx = 1;
    n = u2[0x14E];
    flags = n == 0 ? 0x40 : 0x80;
    switch (s->step[1]) {
    case 0:
        next_step(s, 1);
        break;
    case 1:
        if (25.0f <= s->timer[1])
            next_step(s, 1);
        break;
    case 2:
        if (n < 2) {
            SP_LAYER = 7;
            func_001C8620(s->fx1, id, g_005B4BC0_s[u2[0x14E]].eye, FX_PLACE(g_00410AD0_s[s->idx]), flags | 0x221);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[u2[0x14E]].b, 0x145, g_005B4BC0_s[u2[0x14E]].eye, 0, flags | 0x324);
        } else {
            SP_LAYER = 7;
            func_001C8620(s->fx1, id, g_005B4BC0_s[0].eye, FX_PLACE(g_00410AD0_s[s->idx]), 0x2A1);
            SP_LAYER = 8;
            func_001C8620(g_0072CEB0_s[1].b, 0x145, g_005B4BC0_s[0].eye, 0, 0x3A4);
        }
        next_step(s, 1);
        break;
    case 3:
        dt2 *= 0.054545455f;
        func_0020EFF0(s->dt, s->view1);
        if (*(float *)(s->view1 + 0x20) <= 0.0f)
            g_00669F60_s[0] |= 0x200;
        if (55.0f <= s->timer[1])
            next_step(s, 1);
        break;
    case 4:
        dt2 = 0.0f;
        next_step(s, 1);
        if (func_00254550((int)PS2_ADDR(o)) == 2)
            s->timer[1] = 60.0f;
        break;
    case 5:
        dt2 = 0.0f;
        if (120.0f <= s->timer[1]) {
            s->step[1]++;
            s->timer[1] = dt2;
        }
        break;
    case 6:
        SP_LAYER = 0;
        func_001C8780(effect, (int)PS2_ADDR(u2), 10, flags | 0x208);
        func_00253300(4, u2);
        if (u2[0x14E] < 2)
            put_marks(u2, kind, flags);  /* (the first player's unit kind) */
        func_00254610(s->f4C[1], u2);
        next_step(s, 1);
        break;
    case 7:
        if (n < 2)
            FOLLOW_CAM(g_005B49E0_s[n].w, s->dt, 50.0f);
        break;
    default:
        dt2 = 0.0f;
        break;
    }

    /* Every unit's frame; the second one runs on the second player's time. */
    for (k = 0; k < 4; k++) {
        un = (u8 *)PS2_PTR(s->unit[k]);
        if (un != 0) {
            func_00150290(un, (const float *)PS2_PTR(0x700000C0), 0);
            if (k != 0 && un[0x14E] < 2) {
                func_00177530(un[0x14E]);
                *(u32 *)(un + 0x13C) &= 4;
            }
            if (k == 1)
                func_0015EE10(dt2, 1.0f, un);
            else
                func_0015EE10(dt1, 1.0f, un);
        }
    }

    /* The bodyguards of the player whose unit kind is 4. */
    if (kind_of(u1) == 4) {
        dt_guards = dt1;
        lead = u1;
    } else if (kind_of(u2) == 4) {
        dt_guards = dt2;
        lead = u2;
    } else {
        lead = 0;
    }
    if (lead != 0) {
        for (q = 0; q < 3; q++) {
            u8 *g = g_00574DE0_s[q + (lead[0x14E] * 3 + 0x89)].b;

            if (g != 0 && ((SFlags8 *)(g + 0x198))->f1 && g[0x15A] == 3)
                func_0015EE10(dt_guards, 1.0f, g);
        }
    }

    func_0020F040((float *)s->view0, CAMERA_K(0), u1[0x14E], 1);
    func_0020F040((float *)s->view1, CAMERA_K(1), u2[0x14E], 1);
    func_001C8A00();
    return 1;
}

/* 0x0025A550, 0x340 bytes, matching. Draws the split-screen duel views (state +0x24; state 5 by
 * 0x00257B20): unless the duel kind (+0) is in its closing step (kinds 2 / 4: step +0x28 is 5 or
 * 6; kind 3: state 5 or 6), the shadow colour, then the top half (0, 0)-(512, 224) and the bottom
 * half (0, 224)-(512, 448) drawn by 0x002576A0, each from one actor's camera and position
 * (+0x90 for camera 0, +0xC0 for camera 1, by the first actor's kind +0x14E), with drawing sets
 * 0x005B4BC0 / 0x005B4E00; when the second actor is not a player (+0x14E 2 or more) both views
 * get 0x001C95C0 last. */
void func_0025A550(int *d)
{
    u8 *s = (u8 *)d;
    u32 phase = *(u32 *)(s + 0x24);
    u8 *u = SEQ_UNIT(s, 0), *lead = u, *other = SEQ_UNIT(s, 1), *u2, *cam;
    float *view;
    float rect[8];

    if (phase == 5) {
        func_00257B20(s);
        return;
    }
    if (phase >= 6 || is_waiting(s, phase))
        return;

    /* the top half */
    if (lead[0x14E] == 0) {
        view = (float *)(s + 0x90);
        cam = CAMERA_K(0);
    } else {
        u = other;
        view = (float *)(s + 0xC0);
        cam = CAMERA_K(1);
    }
    shadow_colour_packet();
    set_half(rect, 0.0f, 224.0f);
    g_0045D2C0 = PS2_ADDR(g_005B4BC0_s[0].b);
    if (other[0x14E] < 2)
        DRAW_HALF(u, view, rect, cam, 0, lead[0x14E] == 0 ? HALF_LEAD : HALF_OTHER);
    else
        DRAW_HALF(u, view, rect, cam, 0, HALF_ALONE);

    /* the bottom half */
    if (lead[0x14E] == 1) {
        u2 = lead;
        view = (float *)(s + 0x90);
        cam = CAMERA_K(0);
    } else {
        u2 = other;
        view = (float *)(s + 0xC0);
        cam = CAMERA_K(1);
    }
    set_half(rect, 224.0f, 448.0f);
    if (other[0x14E] < 2) {
        g_0045D2C0 = PS2_ADDR(g_005B4BC0[1]);
        DRAW_HALF(u2, view, rect, cam, 1, lead[0x14E] == 1 ? HALF_LEAD : HALF_OTHER);
    } else {
        g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
        DRAW_HALF(u2, view, rect, cam, 1, HALF_ALONE);
    }

    if (other[0x14E] >= 2) {
        g_0045D2C0 = PS2_ADDR(g_005B4BC0[0]);
        func_001C95C0(0, 2);
        func_001C95C0(1, 3);
    }
}
