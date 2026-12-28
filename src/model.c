/*
 * model.c - motion curves, tm3 textures and 3D models (original source file unknown; 0x00147780-
 * 0x001508E4, after font.c).
 *
 * Decompiled by reading the original machine code (Ghidra + R5900 extension, checked against the
 * disassembly). Unknown functions and globals keep neutral names (func_/g_ + address); comments
 * with a question mark are hypotheses.
 *
 * - Motion curves (docs/formats/MOTION.md): each track is a word (node in bits 0-7, component in
 *   bits 8-12, key size in bits 13-15, key count from bit 18) followed by its keys. A key size of
 *   0 means the value 0, 1 a constant, more a list of cubic segments (end time, a, b, c, d:
 *   v = a s^3 + b s^2 + c s + d). Components 3-5 are a node's translation; components 9-16 are
 *   the camera's (the "atypical" motions are camera motions).
 * - tm3 textures (docs/formats/TM3.md): GS upload packets, patched with the GS buffers given,
 *   then sent by DMA "ref" tags.
 * - Models (docs/formats/PS2MODEL.md): a file whose offsets are turned into pointers, its parts
 *   (VIF packets for VU1) patched with the texture's base, and sent with a VU1 header chosen by
 *   the part's kind.
 */

#define SW2E_FILE_MODEL_C
#ifndef SW2E_PC
#pragma always_inline on            /* the vector helpers are inlined whatever their size */
#endif
#define SW2E_ASM_OUT_LAST
#include "sw2e_mem.h"
#include "sw2e_asm.h"
#include "sw2e_protos.h"
#include "sw2e_pc.h"
#ifdef SW2E_PC
void sw2e_bad_model(unsigned int m, unsigned int parts, unsigned int count, void *caller); /* (port) */
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;

float fabsf(float x);
float sqrtf(float x);

#define g_70000158 PS2_GETP(u32 *, 0x70000158)         /* the DMA chain's write cursor */
#define g_70000158_SET(v) PS2_SETP(0x70000158, v)

/* A motion being played (camera). */
/* A flag byte: the original tests its bits as signed one-bit fields (LSB first). */
typedef struct {
    signed char f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1;
} Bits8;

typedef struct {
    SW2E_PFIELD(u32 *) motion; /* header: +4 tracks, +8 frames, +0xC the tracks */
} MotionState;

/* A tm3 texture once set up (0x9C bytes). */
typedef struct {
    SW2E_PFIELD(u8 *) tfile;
    SW2E_PFIELD(u8 *) tdata; /* +4 file + 0x20: the picture's upload packet */
    u16 qwc;                 /* +8 */
    u16 frames;              /* +0xA palettes */
    short width;             /* +0xC */
    short height;
    SW2E_PFIELD(u8 *) palette[16]; /* +0x10 each palette's upload packet */
    u32 palette_qwc[16];     /* +0x50 */
    u64 tex0;                /* +0x90 */
    u8 a, b;                 /* +0x98 */
    u8 pad[2];
} Tm3;

/* A part of a model (16 bytes). */
typedef struct {
    u32 kind;
    u32 qwc;                 /* its VIF packets */
    SW2E_PFIELD(u32 *) pdata;
    SW2E_PFIELD(u8 *) header; /* the VU1 header to send first (2 quadwords) */
} ModelPart;

/* A model (0x30 bytes). */
typedef struct {
    u64 tex0;                /* the texture (its base patched into the parts) */
    SW2E_PFIELD(u32 *) file; /* +8 */
    SW2E_PFIELD(ModelPart *) parts; /* +0xC */
    u32 pad;
    u32 count;               /* +0x14 parts */
    SW2E_PFIELD(u32 *) nodes_trs; /* +0x18 each node's 9 floats (translation, ?, rotation?) */
    SW2E_PFIELD(int *) parents; /* +0x1C each node's parent (-1: none) */
    SW2E_PFIELD(Tm3 *) texture; /* +0x20 */
    u16 a;                   /* +0x24 */
    u16 node_count;          /* +0x26 nodes */
    u8 range[6];             /* +0x28 node ranges (first, count): other modes, then mode 0's
                              * two (see func_00149730) */
    u8 flag2e;               /* +0x2E the texture's base and alpha are sent to VU1 */
    u8 alpha;                /* +0x2F */
} Model;

extern u8 g_004062F0[];                  /* the VU1 header for parts of kind 4 */
extern u8 g_00406310[];                  /* the VU1 header for the others */

void func_00148700(u32 *p);
void func_001485C0(u8 *list, int n, int other);
void func_00148660(u8 *list);
void func_001486A0(u8 *o);
void func_00147780(void *node);
void func_001477A0(void *p);

/* 0x00147780, 0x20 bytes, matching. Clears a node (0x70 bytes). */
void func_00147780(void *node)
{
    func_001185E0(node, 0x70, 0);
}

/* 0x001477A0, 0x20 bytes, matching. */
void func_001477A0(void *p)
{
    func_001185E0(p, 0x10, 0);
}

/* 0x001477C0, 0x20 bytes, matching. */
void func_001477C0(void *p)
{
    func_001185E0(p, 0x20, 0);
}

/* A track's value at time `t` (`p` on its first key). */
static inline float track_value(const float *p, u32 size, float t)
{
    int n;
    const float *k;
    float prev, s, s2;

    if (size == 0)
        return 0.0f;
    if (size == 1)
        return *p;
    n = 0;
    prev = 0.0f;
    if (*p <= t) {
        k = p;
        do {
            n += size;
            prev = *k;
            k += size;
        } while (*k <= t);
    }
    k = p + n;
    s = (t - prev) / (*k - prev);
    s2 = s * s;
    return k[4] + (k[1] * (s * s2) + k[2] * s2 + s * k[3]);
}

/* A node of a skeleton being drawn (0x70 bytes). */
typedef struct Node {
    float pos[4];            /* translation, w = 1 */
    float rot[4];            /* +0x10 rotation, w = 0 */
    float matrix[4][4];      /* +0x20 local matrix (VU0 micro subroutine 0x50) */
    SW2E_PFIELD(struct Node *) parent; /* +0x60 */
    SW2E_PFIELD(float **) slot; /* +0x64 where its matrices go */
    u8 dirty;                /* +0x68 */
    u8 index;
    u8 pad[6];
} Node;

/* Sets component `comp` of a node (0-2 rotation, 3-5 translation) and marks it changed. */
static inline void node_set(Node *n, u32 comp, float v)
{
    n->dirty = 1;
    switch (comp) {
    case 0: n->rot[0] = v; break;
    case 1: n->rot[1] = v; break;
    case 2: n->rot[2] = v; break;
    case 3: n->pos[0] = v; break;
    case 4: n->pos[1] = v; break;
    case 5: n->pos[2] = v; break;
    }
}

/* 0x001477E0, 0x198 bytes. Starts a camera motion: the root node's translation at time 0. */
void func_001477E0(u32 *motion, u32 *out)
{
    const float *p = (const float *)(motion + 3);
    Node root[1];
    u32 i;

    out[0] = (u32)PS2_ADDR(motion);
    for (i = 0; i < motion[1]; i++) {
        u32 w = *(const u32 *)p;
        const float *k = p + 1;
        u32 node, size, count;

        size = w >> 13 & 7;
        node = w & 0xFF;
        count = w >> 18 & 0x3FFF;

        if (node == 0) {
            u32 comp = w >> 8 & 0x1F;

            node_set(&root[node], comp, track_value(k, size, 0.0f));
        }
        p = k + size * count;
    }
    v4_copy(out + 4, root[0].pos);
    ((float *)out)[7] = 1.0f;
}

/* 0x00147980, 0x34 bytes, matching. Frees a camera motion. */
void func_00147980(u32 *state)
{
    func_00102EC0((void *)PS2_PTR(state[0]));
    state[0] = 0;
    func_001477C0(state);
}

/* 0x001479C0, 0x8 bytes, matching. */
void func_001479C0(u32 *motion, MotionState *s)
{
    SW2E_PSET(s->motion, motion);
}

/* Sets part `comp` (9-16) of a camera: eye, target, field of view (half), roll. */
static inline void camera_part(float *out, u32 comp, float v)
{
    switch (comp) {
    case 9: out[0] = v; break;
    case 10: out[1] = v; break;
    case 11: out[2] = v; break;
    case 12: out[3] = v; break;
    case 13: out[4] = v; break;
    case 14: out[5] = v; break;
    case 15: out[6] = v * 0.5f; break;
    case 16: out[7] = v; break;
    }
}

/* 0x001479D0, 0x1D4 bytes, matching. The camera at time `t` (while the motion lasts): components 9-16
 * into out[0-7] (component 15 halved: an angle?). */
void func_001479D0(float t, MotionState *s, float *out)
{
    u32 *m = SW2E_PGET(u32 *, s->motion);
    const float *p = (const float *)(m + 3);
    u32 i;

    if ((float)(int)m[2] <= t)
        return;
    func_001185E0((unsigned char *)(out), 0x20, 0);
    for (i = 0; i < m[1]; i++) {
        u32 count;
        const float *k;
        u32 size;
        u32 comp;
        u32 w = *(const u32 *)p;

        comp = w >> 8 & 0x1F;
        size = w >> 13 & 7;
        count = w >> 18 & 0x3FFF;
        k = p + 1;
        camera_part(out, comp, track_value(k, size, t));
        p = k + size * count;
    }
}

/* 0x00147BB0, 0x1C bytes, matching. */
void func_00147BB0(void *p)
{
    func_00118850(p, 0x10);
}

/* An expression record (three PS2 addresses: file, header, data) read as pointers. */
#ifdef SW2E_PC
#define XP(f, i) ((u8 *)PS2_PTR(((u32 *)(f))[i]))
#else
#define XP(f, i) ((f)[i])
#endif

/* 0x00147BD0, 0x18 bytes, matching. A file with a 0x20-byte header: its start twice, then its data. */
void func_00147BD0(u8 *file, u8 **out)
{
#ifdef SW2E_PC
    /* the record holds three 4-byte PS2 addresses */
    ((u32 *)out)[0] = PS2_ADDR(file);
    ((u32 *)out)[1] = PS2_ADDR(file);
    ((u32 *)out)[2] = PS2_ADDR(file + 0x20);
#else
    out[0] = file;
    out[1] = file;
    out[2] = out[0] + 0x20;
#endif
}

/* 0x00147BF0, 0xC bytes, matching. */
u32 func_00147BF0(u8 **f)
{
    return *(u32 *)(XP(f, 1) + 0xC);
}

/* 0x00147C00, 0x50 bytes, matching. One of three counts of the header (0-2); other values return
 * nothing defined (as in the original). */
u32 func_00147C00(u8 **f, int which)
{
    switch (which) {
    case 0:
        return *(u16 *)(XP(f, 1) + 0x10);
    case 1:
        return *(u16 *)(XP(f, 1) + 0x12);
    case 2:
        return *(u16 *)(XP(f, 1) + 0x14);
    }
}

/* 0x00147C50, 0x74 bytes, matching. Where list `which` starts (records of 3 bytes after the data). */
u8 *func_00147C50(u8 **f, int which)
{
    u8 *p = 0;

    switch (which) {
    case 0:
        p = XP(f, 2);
        break;
    case 1:
        p = XP(f, 2) + *(u16 *)(XP(f, 1) + 0x10) * 3;
        break;
    case 2:
        p = XP(f, 2) + (*(u16 *)(XP(f, 1) + 0x10) + *(u16 *)(XP(f, 1) + 0x12)) * 3;
        break;
    }
    return p;
}

/* 0x00147CD0, 0x50 bytes, matching. One of three bytes of the header (0-2; nothing defined for others,
 * as in the original). */
u32 func_00147CD0(u8 **f, int which)
{
    switch (which) {
    case 0:
        return XP(f, 1)[0x1C];
    case 1:
        return XP(f, 1)[0x1D];
    case 2:
        return XP(f, 1)[0x1E];
    }
}

/* 0x00147D20, 0xC bytes, matching. */
void func_00147D20(u32 *p)
{
    p[0] = 0;
    p[1] = 0;
}

/* The GS buffer width (in 64-pixel units) of a picture `w` pixels wide. */
static inline int buffer_width(short w)
{
    return (w + 0x3F) / 64;
}

/* 0x00147D30, 0x208 bytes, matching. Sets a tm3 texture up for GS buffers `tbp` (pixels, 8-bit) and `cbp`
 * (palettes); its TEX0 value. */
u64 func_00147D30(u32 *file, Tm3 *t, u32 tbp, u32 cbp)
{
    int i, tw, th;
    u32 n;
    int stride;
    u64 *tag;
    int w;

    SW2E_PSET(t->tfile, (u8 *)file);
    t->width = file[1];
    t->height = file[2];
    t->qwc = file[3];
    t->frames = file[4];
    t->a = file[5];
    t->b = file[6];
    SW2E_PSET(t->tdata, SW2E_PGET(u8 *, t->tfile) + 0x20);
    stride = file[7];
    tag = (u64 *)(SW2E_PGET(u8 *, t->tdata) + 0x30);
    *tag = (u64)tbp << 32 | (u64)(long long)((t->width + 0x3F) / 64) << 48
                               | (u64)0x13 << 56;
    for (i = 0; i < t->frames; i++) {
        t->palette_qwc[i] = stride;
        SW2E_PSET(t->palette[i], SW2E_PGET(u8 *, t->tdata) + (t->qwc + t->palette_qwc[i] * i) * 16);
        tag = (u64 *)(SW2E_PGET(u8 *, t->palette[i]) + 0x20);
        *tag = (u64)cbp << 32 | (u64)1 << 48;
    }
    for (; i < 16; i++) {
        SW2E_PSET(t->palette[i], 0);
        t->palette_qwc[i] = 0;
    }
    tw = 0;
    w = t->width;
    for (n = w - 1; n != 0; n >>= 1)
        tw++;
    th = 0;
    for (n = t->height - 1; n != 0; n >>= 1)
        th++;
    t->tex0 = (u64)tbp | (u64)(long long)buffer_width(w) << 14 | (u64)0x13 << 20
              | (u64)(long long)tw << 26 | (u64)(long long)th << 30 | (u64)1 << 34 | (u64)cbp << 37
              | (u64)2 << 61;
    return t->tex0;
}

/* 0x00147F40, 0x30 bytes, matching. Frees a tm3 texture's file. */
void func_00147F40(u32 *t)
{
    func_00102EC0((void *)PS2_PTR(t[0]));
    func_00147D20(t);
}

/* Writes a "ref" DMA tag into the chain (VIF NOPs). */
static inline void send_ref(u32 qwc, u32 addr)
{
    u32 *d = g_70000158;

    d[0] = qwc | 0x30000000;
    d[1] = addr;
    d[2] = 0;
    d[3] = 0;
    g_70000158_SET(d + 4);
}

/* The same, the last two words written one at a time through the cursor (the original's
 * reloads of it). */
static inline void send_ref_w(u32 qwc, u32 addr)
{
#ifndef SW2E_PC
    u32 *d = g_70000158;
    u32 **cur = (u32 **)0x70000158;

    d[0] = qwc | 0x30000000;
    d[1] = addr;
    *cur = d + 2;
    *(*cur)++ = 0;
    *(*cur)++ = 0;
#else
    send_ref(qwc, addr);
#endif
}

/* Writes a TEXFLUSH into the chain. */
static inline void send_texflush(void)
{
    u32 *d = g_70000158;

    d[0] = 0x10000002;
    d[1] = 0;
    d[2] = 0;
    d[3] = 0x50000002;
    d[4] = 0x8001;
    d[5] = 0x10000000;
    d[6] = 0xE;
    d[7] = 0;
    d[8] = 0;
    d[9] = 0;
    d[10] = 0x3F;
    d[11] = 0;
    g_70000158_SET(d + 12);
}

/* The same in the original's form: the tag through the cursor, then the A+D quadwords. */
static inline void send_texflush_w(void)
{
#ifndef SW2E_PC
    u32 **cur = (u32 **)0x70000158;
    u64 *q;
    u32 *d = *cur;

    d[0] = 0x10000002;
    d[1] = 0;
    *cur = d + 2;
    *(*cur)++ = 0;
    *(*cur)++ = 0x50000002;
    q = (u64 *)*cur;
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    q[2] = 0;
    q[3] = 0x3F;
    *cur = (u32 *)(q + 4);
#else
    send_texflush();
#endif
}

/* 0x00147F70, 0xFC bytes, matching. Sends palette `frame` and the pixels of a tm3 texture, then a
 * TEXFLUSH. */
void func_00147F70(Tm3 *t, int frame)
{
    send_ref_w(t->palette_qwc[0], (u32)PS2_ADDR(SW2E_PGET(u8 *, t->palette[frame])));
    send_ref_w(t->qwc, (u32)PS2_ADDR(SW2E_PGET(u8 *, t->tdata)));
    send_texflush_w();
}

/* 0x00148070, 0xC0 bytes, matching. Sends palette `frame` only, then a TEXFLUSH. */
void func_00148070(Tm3 *t, int frame)
{
    send_ref_w(t->palette_qwc[0], (u32)PS2_ADDR(SW2E_PGET(u8 *, t->palette[frame])));
    send_texflush_w();
}

/* 0x00148130, 0x20 bytes, matching. Clears a model. */
void func_00148130(Model *m)
{
    func_001185E0((unsigned char *)(m), 0x30, 0);
}

/* 0x00148150, 0x19C bytes, matching. Sets a model's parts up: the file's offsets become pointers, each
 * part's packets get the texture's base, and each part its VU1 header. */
void func_00148150(Model *m)
{
    u32 *f = SW2E_PGET(u32 *, m->file);
    ModelPart *part;
    u32 *list;
    u32 *q;
    u32 *p;
    u32 i;

    f[1] += (u32)PS2_ADDR(f);
    list = (u32 *)PS2_PTR(f[2] + (u32)PS2_ADDR(f));
    f[2] = (u32)PS2_ADDR(list);
    m->count = list[0];
    SW2E_PSET(m->parts, (ModelPart *)func_00102DB0(0x10, m->count << 4));
    p = list + 4;
    part = SW2E_PGET(ModelPart *, m->parts);
    for (i = 0; i < m->count; i++, part++) {
        part->kind = p[0];
        part->qwc = p[1];
        SW2E_PSET(part->pdata, p + 4);
        p += p[2] * 4;
        if (part->qwc != 0) {
            int words = 0;

            q = SW2E_PGET(u32 *, part->pdata);

            do {
                int n = *q >> 16 & 0xFF;
                int size;

                q[10] += (int)(m->tex0 >> 32 & 0x7FFE0);
                size = n * 4 + 2;
                q += size;
                words += size;
            } while ((words + 3) / 4 < part->qwc);
        }
    }
    part = SW2E_PGET(ModelPart *, m->parts);
    for (i = 0; i < m->count; i++, part++) {
        if (part->qwc != 0) {
            if ((SW2E_PGET(u32 *, part->pdata)[0xE] >> 15 & 7) == 4)
                SW2E_PSET(part->header, g_004062F0);
            else
                SW2E_PSET(part->header, g_00406310);
        }
    }
}

/* 0x001482F0, 0x78 bytes, matching. Sets a model up from its file, for texture `tex0`. */
void func_001482F0(u32 *file, Model *m, u64 tex0)
{
    u32 *h, *f, *p;

    SW2E_PSET(m->file, file);
    m->tex0 = tex0;
    f = SW2E_PGET(u32 *, m->file);
    h = (u32 *)((u8 *)f + (f[1] & ~3));
    p = h + 1;
    m->a = h[0] >> 16;
    m->node_count = h[0];
    SW2E_PSET(m->parents, (int *)p);
    SW2E_PSET(m->nodes_trs, (u32 *)((int *)p + m->node_count) + m->node_count);
    func_00148150(m);
    f[3] = 1;
}

/* 0x00148370, 0x40 bytes, matching. Frees a model and its file. */
void func_00148370(Model *m)
{
    func_00102EC0((unsigned char *)(SW2E_PGET(ModelPart *, m->parts)));
    SW2E_PSET(m->parts, 0);
    func_00102EC0((unsigned char *)(SW2E_PGET(u32 *, m->file)));
    SW2E_PSET(m->file, 0);
    func_00148130(m);
}

/* 0x001483B0, 0x34 bytes, matching. Frees a model (its file kept). */
void func_001483B0(Model *m)
{
    func_00102EC0((unsigned char *)(SW2E_PGET(ModelPart *, m->parts)));
    SW2E_PSET(m->parts, 0);
    func_00148130(m);
}

/* 0x001483F0, 0x24 bytes, matching. Sets a model's node ranges. */
void func_001483F0(Model *m, u8 a, u8 b, u8 c, u8 d, u8 e, u8 f)
{
    m->range[0] = a;
    m->range[1] = b;
    m->range[2] = c;
    m->range[3] = d;
    m->range[4] = e;
    m->range[5] = f;
    m->alpha = 100;
}

/* 0x00148420, 0x40 bytes, matching. Gives a model its description (`info`, kept at +0x20): the node
 * ranges from its bytes 0x90-0x95, the byte at +0x99. */
void func_00148420(Model *m, u8 *info)
{
    SW2E_PSET(m->texture, (Tm3 *)info);
    m->range[0] = info[0x90];
    m->range[1] = info[0x91];
    m->range[2] = info[0x92];
    m->range[3] = info[0x93];
    m->range[4] = info[0x94];
    m->range[5] = info[0x95];
    m->alpha = info[0x99];
}

/* 0x00148460, 0x80 bytes, matching. Sends a model's parts. */
void func_00148460(Model *m)
{
    u32 i;
    ModelPart *part;

#ifdef SW2E_PC
    /* A rare battle-start crash (1 run in 5, Kanto invasion) read 0x50000002 (a VIF DIRECT word)
     * as this part list: the model was not a live one. The PS2 would send garbage for a frame;
     * here it would be fatal, so the port logs it and the model is skipped. */
    if ((u32)m->parts >= 0x02000000) {
        sw2e_bad_model(PS2_ADDR(m), (u32)m->parts, m->count, __builtin_return_address(0));
        return;
    }
#endif
    part = SW2E_PGET(ModelPart *, m->parts);

    for (i = 0; i < m->count; i++, part++) {
        if (part->qwc != 0)
            send_ref_w(part->qwc, (u32)PS2_ADDR(SW2E_PGET(u32 *, part->pdata)));
    }
}

/* 0x001484E0, 0xB8 bytes, matching. Sends a model's parts, each after its VU1 header. */
void func_001484E0(Model *m)
{
    u32 i;
    ModelPart *part = SW2E_PGET(ModelPart *, m->parts);

    for (i = 0; i < m->count; i++, part++) {
        if (part->qwc != 0) {
            send_ref_w(2, (u32)PS2_ADDR(SW2E_PGET(u8 *, part->header)));
            send_ref_w(part->qwc, (u32)PS2_ADDR(SW2E_PGET(u32 *, part->pdata)));
        }
    }
}

/* 0x001485A0, 0x20 bytes, matching. */
void func_001485A0(void *p)
{
    func_001185E0(p, 0x10, 0);
}

/* 0x001485C0, 0x98 bytes, matching. Sets up a list of `n` 32-byte transforms (zero, w = 1.0), from the
 * game's heap or (`other`) from func_0020EC50. */
void func_001485C0(u8 *list, int n, int other)
{
    u32 *p;
    int i;

    list[0xC] = n;
    if (other != 0) {
        PS2_STOREP(void *, (list + 8), func_0020EC50(n << 5));
        list[0xF] = 1;
    } else {
        PS2_STOREP(void *, (list + 8), func_00102D30(n << 5));
        list[0xF] = 0;
    }
    p = PS2_LOADP(u32 *, (list + 8));
    for (i = 0; i < list[0xC]; i++, p += 8) {
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        ((float *)p)[7] = 1.0f;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
    }
}

/* 0x00148660, 0x38 bytes, matching. Frees the list. */
void func_00148660(u8 *list)
{
    func_00102EC0(PS2_LOADP(void *, (list + 8)));
    func_001185E0(list, 0x10, 0);
}

/* 0x001486A0, 0x60 bytes, matching. Clears an object (0x220 bytes) with a unit matrix at +0x1A0. */
void func_001486A0(u8 *o)
{
    func_001485A0(o + 0x210);
    func_001185E0(o, 0x220, 0);
    m4_unit(o + 0x1A0);
}

/* 0x00148700, 0x8C bytes, matching. Sets up two VU1 packets (0xD0 bytes each): a TEX0_1 write and an
 * UNPACK of 9 quadwords. */
void func_00148700(u32 *p)
{
    int i;

    for (i = 0; i < 2; i++, p += 0x34) {
        p[0] = 0x11000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0x50000002;
        *(u64 *)(p + 4) = 0x1000000000008001;
        *(u64 *)(p + 6) = 0xE;
        *(u64 *)(p + 8) = 0;
        *(u64 *)(p + 10) = 6;
        p[12] = 0;
        p[13] = 0;
        p[14] = 0;
        p[15] = 0x6C09000B;
        p[0x30] = 0;
        p[0x31] = 0;
        p[0x32] = 0;
        p[0x33] = 0x80;
    }
}

/* An object drawn with a skeleton (0x220 bytes). */
typedef struct {
    u32 packets[2][0x34];    /* +0x000 the VU1 packets (lights at +0x40 / +0x80 of each) */
    float world[4][4];       /* +0x1A0 */
    SW2E_PFIELD(u8 *) matrices[2]; /* +0x1E0 two matrices per node, per frame */
    SW2E_PFIELD(Model *) model; /* +0x1E8 */
    SW2E_PFIELD(Model *) model2; /* +0x1EC */
    SW2E_PFIELD(Node *) nodes; /* +0x1F0 */
    SW2E_PFIELD(Node *) nodes2; /* +0x1F4 */
    SW2E_PFIELD(float **) slots; /* +0x1F8 (16 bytes per node) */
    u32 pad;
    u8 count;                /* +0x200 nodes */
    u8 a;
    u8 b;                    /* +0x202 kept when cleared */
    u8 c;
    u32 d;                   /* +0x204 */
    SW2E_PFIELD(Node *) e; /* +0x208 */
    union {
        u8 all;
        Bits8 b;             /* the original tests the bits as signed one-bit fields */
    } flags;                 /* +0x20C */
    u8 pad2[3];
    u8 transforms[0x10];     /* +0x210 */
} Actor;

void func_00143268(void *m, void *a, void *b, void *c);           /* sceVu0NormalLightMatrix? */
void func_00143328(void *m, void *a, void *b, void *c, void *d);  /* sceVu0LightColorMatrix? */

/* Takes a node's rotation and translation from its 9 floats (rotation, ?, translation). */
#define NODE_TRS(n, trs)                                                \
    do {                                                                \
        (n)->rot[0] = ((float *)(trs))[0];                              \
        (n)->rot[1] = ((float *)(trs))[1];                              \
        (n)->rot[2] = ((float *)(trs))[2];                              \
        (n)->rot[3] = 0.0f;                                             \
        (n)->pos[0] = ((float *)(trs))[6];                              \
        (n)->pos[1] = ((float *)(trs))[7];                              \
        (n)->pos[2] = ((float *)(trs))[8];                              \
        (n)->pos[3] = 1.0f;                                             \
    } while (0)

/* 0x00148790, 0x258 bytes, matching. Builds an object's nodes from its model (and the second node list
 * from `m2`). */
void func_00148790(Actor *a, Model *m, Model *m2)
{
    int i;
    Node *n = SW2E_PGET(Node *, a->nodes);
    u32 *trs = SW2E_PGET(u32 *, m->nodes_trs);
    int *parent = SW2E_PGET(int *, m->parents);

    for (i = 0; i < m->node_count; parent++, trs += 9, i++, n++) {
        func_00147780(n);
        NODE_TRS(n, trs);
        m4_rot_pos(n->matrix, n->rot, n->pos);
        n->index = i;
        SW2E_PSET(n->parent, *parent == -1 ? 0 : &SW2E_PGET(Node *, a->nodes)[*parent]);
        SW2E_PSET(n->slot, (float **)((u8 *)SW2E_PGET(float **, a->slots) + i * 0x10));
        n->dirty = 1;
    }
    if (m2 != 0 && (n = SW2E_PGET(Node *, a->nodes2)) != 0) {
        trs = SW2E_PGET(u32 *, m2->nodes_trs);
        parent = SW2E_PGET(int *, m2->parents);
        for (i = 0; i < m2->node_count; parent++, trs += 9, i++, n++) {
            func_00147780(n);
            NODE_TRS(n, trs);
            m4_rot_pos(n->matrix, n->rot, n->pos);
            n->index = i;
            SW2E_PSET(n->parent, *parent == -1 ? 0 : &SW2E_PGET(Node *, a->nodes2)[*parent]);
            SW2E_PSET(n->slot, (float **)((u8 *)SW2E_PGET(float **, a->slots) + i * 0x10));
            n->dirty = 1;
        }
    }
}

/* 0x001489F0, 0xC0 bytes, matching. Rebuilds the local matrices of nodes `first` (+0x2C of `m`) to
 * first + count (+0x2D). */
void func_001489F0(Actor *a, Model *m)
{
    u8 first = m->range[4];
    Node *n = &SW2E_PGET(Node *, a->nodes)[first];
    u32 *trs = SW2E_PGET(u32 *, m->nodes_trs) + first * 9;
    int i;

    for (i = 0; i < m->range[5]; trs += 9, n++, i++) {
        NODE_TRS(n, trs);
        m4_rot_pos(n->matrix, n->rot, n->pos);
        n->dirty = 1;
    }
}

/* 0x00148AB0, 0xAC bytes, matching. Sets `count` nodes up without a model: unit matrices, no parent. */
void func_00148AB0(Actor *a, u32 count)
{
    u32 i;
    Node *n = SW2E_PGET(Node *, a->nodes);

    for (i = 0; i < count; i++, n++) {
        func_00147780(n);
        m4_unit(n->matrix);
        n->index = i;
        SW2E_PSET(n->parent, 0);
        SW2E_PSET(n->slot, (float **)((u8 *)SW2E_PGET(float **, a->slots) + i * 0x10));
        n->dirty = 1;
    }
}

#pragma push
#pragma opt_unroll_loops on
/* 0x00148B60, 0x650 bytes, matching. Resets the translation of nodes `first` to `last` from the model.
 * When there is a second model and node list, the same is done a second time on the first list
 * (as in the original). The original loops are unrolled by 8. */
void func_00148B60(Actor *a, int first, int last)
{
    int i;

    for (i = first; i <= last; i++) {
        Node *n = &SW2E_PGET(Node *, a->nodes)[i];
        float *trs = (float *)SW2E_PGET(u32 *, SW2E_PGET(Model *, a->model)->nodes_trs) + i * 9;

        n->pos[0] = trs[6];
        n->pos[1] = trs[7];
        n->pos[2] = trs[8];
        n->pos[3] = 1.0f;
    }
    if (SW2E_PGET(Model *, a->model2) != 0 && SW2E_PGET(Node *, a->nodes2) != 0) {
        for (i = first; i <= last; i++) {
            Node *n = &SW2E_PGET(Node *, a->nodes)[i];
            float *trs = (float *)SW2E_PGET(u32 *, SW2E_PGET(Model *, a->model)->nodes_trs) + i * 9;

            n->pos[0] = trs[6];
            n->pos[1] = trs[7];
            n->pos[2] = trs[8];
            n->pos[3] = 1.0f;
        }
    }
}
#pragma pop

/* Writes a unit matrix. */

/* 0x001491B0, 0xF0 bytes, matching. Gives each node its two matrices (unit) in each frame's buffer (a
 * quadword skipped after the first 64 nodes). */
void func_001491B0(Actor *a)
{
    u8 *slot = (u8 *)SW2E_PGET(u8 *, a->slots);   /* 16 bytes per node: two matrix addresses */
    float *m0 = (float *)(SW2E_PGET(u8 *, a->matrices[0]) + 0x10);
    float *m1 = (float *)(SW2E_PGET(u8 *, a->matrices[1]) + 0x10);
    int i;

    for (i = 0; i < a->count; i++, m0 += 16, m1 += 16, slot += 0x10) {
        if (i == 0x40) {
            m0 += 4;
            m1 += 4;
        }
        func_001477A0(slot);
        m4_unit(m0);
        m4_unit(m1);
        PS2_STOREP(float *, slot, m0);
        PS2_STOREP(float *, slot + 4, m1);
    }
}

/* 0x001492A0, 0x10C bytes, matching. Sets an object up for model `m` with `count` nodes and `n`
 * transforms. */
void func_001492A0(Actor *a, Model *m, u8 count, int n)
{
    int f;

    SW2E_PSET(a->model, m);
    SW2E_PSET(a->model2, 0);
    a->count = count;
    func_00148700(a->packets[0]);
    SW2E_PSET(a->slots, (float **)(func_00102DB0(0x10, a->count << 4)));
    SW2E_PSET(a->nodes, (Node *)(func_00102DB0(0x10, a->count * 0x70)));
    SW2E_PSET(a->nodes2, 0);
    for (f = 0; f < 2; f++) {
        SW2E_PSET(a->matrices[f], func_00102DB0(0x10, a->count * 0x40 + 0x20));
        func_001185E0(SW2E_PGET(u8 *, a->matrices[f]), a->count * 0x40 + 0x20, 0);
    }
    func_001491B0(a);
    if (m != 0)
        func_00148790(a, m, 0);
    a->c = 0;
    func_001485C0(a->transforms, n, 0);
    a->d = 0;
}

/* 0x001493B0, 0x13C bytes, matching. The same with a second model (`count2` nodes for it). */
void func_001493B0(Actor *a, Model *m, Model *m2, u8 count, int count2, int n)
{
    int f;

    SW2E_PSET(a->model, m);
    SW2E_PSET(a->model2, m2);
    a->count = count;
    func_00148700(a->packets[0]);
    SW2E_PSET(a->slots, (float **)(func_00102DB0(0x10, a->count << 4)));
    SW2E_PSET(a->nodes, (Node *)(func_00102DB0(0x10, a->count * 0x70)));
    if (count2 != 0)
        SW2E_PSET(a->nodes2, (Node *)(func_00102DB0(0x10, count2 * 0x70)));
    else
        SW2E_PSET(a->nodes2, 0);
    for (f = 0; f < 2; f++) {
        SW2E_PSET(a->matrices[f], func_00102DB0(0x10, a->count * 0x40 + 0x20));
        func_001185E0(SW2E_PGET(u8 *, a->matrices[f]), a->count * 0x40 + 0x20, 0);
    }
    func_001491B0(a);
    if (m != 0)
        func_00148790(a, m, m2);
    a->c = 0;
    func_001485C0(a->transforms, n, 0);
    a->d = 0;
}

/* 0x001494F0, 0x9C bytes, matching. Frees an object's buffers and clears it (+0x202 kept). */
void func_001494F0(Actor *a)
{
    int f;
    u8 keep;

    func_00148660(a->transforms);
    func_00102EC0((unsigned char *)(SW2E_PGET(float **, a->slots)));
    SW2E_PSET(a->slots, 0);
    func_00102EC0((unsigned char *)(SW2E_PGET(Node *, a->nodes)));
    SW2E_PSET(a->nodes, 0);
    if (SW2E_PGET(Node *, a->nodes2) != 0) {
        func_00102EC0((unsigned char *)(SW2E_PGET(Node *, a->nodes2)));
        SW2E_PSET(a->nodes2, 0);
    }
    for (f = 0; f < 2; f++) {
        func_00102EC0(SW2E_PGET(u8 *, a->matrices[f]));
        SW2E_PSET(a->matrices[f], 0);
    }
    keep = a->b;
    func_001486A0((u8 *)a);
    a->b = keep;
}

/* 0x00149590, 0x8C bytes, matching. Sets the lights of both packets: directions `dir`, colours `colour`,
 * ambient `ambient`. */
void func_00149590(Actor *a, u8 *dir, u8 *colour, void *ambient)
{
    int i;

    for (i = 0; i < 2; i++) {
        u8 *p = (u8 *)a + i * 0xD0;

        func_00143268(p + 0x40, dir, dir + 0x10, dir + 0x20);
        func_00143328(p + 0x80, colour, colour + 0x10, colour + 0x20, ambient);
    }
}

/* 0x00149620, 0xF4 bytes, matching. Changes an object's models; the nodes are rebuilt when the node count
 * or the presence of the second model changes, or when there is no second model. */
void func_00149620(Actor *a, Model *m, Model *m2)
{
    int rebuild = 0;
    Model *old = SW2E_PGET(Model *, a->model);
    Model *old2 = SW2E_PGET(Model *, a->model2);

    SW2E_PSET(a->model, m);
    SW2E_PSET(a->model2, m2);
    if ((old2 != 0 && m2 == 0) || (m2 != 0 && old2 == 0))
        rebuild = 1;
    if (old == 0)
        rebuild = 1;
    else if (m->node_count != old->node_count)
        rebuild = 1;
    if (m != 0) {
        if (m2 == 0)
            a->flags.b.f1 = 0;
        if (rebuild)
            func_00148790(a, m, m2);
        else if (m2 == 0)
            func_00148790(a, m, m2);
        SW2E_PSET(a->e, SW2E_PGET(Node *, a->nodes));
    }
    a->d = 0;
    a->flags.b.f3 = 0;
}

/* 0x00149720, 0x8 bytes, matching. */
void func_00149720(Actor *a)
{
    a->d = 0;
}

void func_0014E6F0(Actor *a, float base[4][4], float world[4][4], int frame);

/* A node's matrix for frame `frame`, and whether it is up to date (the byte after the two
 * matrix pointers). */
typedef float (*Mat4p)[4];
typedef float (*Vec4p)[4];
#define NODE_WORLD(n, frame) PS2_LOADP(Mat4p, (u8 *)SW2E_PGET(u8 *, (n)->slot) + (frame) * 4)
#define NODE_DONE(n)         (((u8 *)SW2E_PGET(u8 *, (n)->slot))[8])

/* Brings a node's matrix up to date: its ancestors not yet done are done first, from the root
 * (the root's matrix is `base` times its local one, the others their parent's times theirs). */
static inline void node_world(Node *n, float (*base)[4], int frame)
{
    Node *chain[40];
    int top, done;

    top = 0;
    while (n != 0) {
        chain[top] = n;
        top++;
        n = SW2E_PGET(struct Node *, n->parent);
    }
    done = 0;
    top--;
    while (top >= 0) {
        if (NODE_DONE(chain[top]) == 0)
            break;
        done++;
        top--;
    }
    if (done == 0) {
        m4_mul_u(NODE_WORLD(chain[top], frame), base, chain[top]->matrix);
        NODE_DONE(chain[top]) = 1;
        top--;
    }
    while (top >= 0) {
        Node *p = chain[top], *q = chain[top + 1];

        m4_mul_u(NODE_WORLD(p, frame), NODE_WORLD(q, frame), p->matrix);
        NODE_DONE(chain[top]) = 1;
        top--;
    }
}

#ifndef SW2E_PC
/* m4_mul with another order of its arguments (it decides the registers). */
static inline void m4_mul_to(const void *a, void *out, const void *b)
{
    asm {
        .set noreorder
        lqc2 vf4, 0(a)
        lqc2 vf5, 16(a)
        lqc2 vf6, 32(a)
        lqc2 vf7, 48(a)
        addi $7, $0, 4
    @loop:
        lqc2 vf8, 0(b)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        sqc2 vf9, 0(out)
        addi $7, $7, -1
        addi b, b, 16
        addi out, out, 16
        bne $0, $7, @loop
        vnop
        .set reorder
    }
}
#else
#define m4_mul_to(a, out, b) m4_mul(out, a, b)
#endif

/* 0x00149730, 0x3C58 bytes, matching. Brings the matrices of an object's nodes up to date for frame `frame`
 * (the chain walk of node_world is inlined for each node, hence the size).
 *
 * The base matrix is the object's world matrix times the rotation at 0x70000080 (set up by
 * func_001181E0), or the matrix of the node it is attached to (+0x1FC, node +0x201). Mode 0
 * does the body's nodes (the arms' unless the second model is in use, the fingers for models of
 * more than 26 nodes), node 11, the model's ranges (+0x2C/+0x2D, then +0x2A/+0x2B, the latter by
 * func_0014E6F0 in some states); mode 1 eight fixed nodes; modes above 2 the range +0x28/+0x29;
 * mode 2 nothing. */
void func_00149730(Actor *a, char mode, int frame)
{
    float base[4][4];
    char second = a->flags.b.f1;
    float (*attached)[4] = 0;
    Model *m = second ? SW2E_PGET(Model *, a->model2) : SW2E_PGET(Model *, a->model);
    Node *nodes, *n;
    int i;

    n = SW2E_PGET(Node *, a->e);
    if (second) {
        if (n != SW2E_PGET(Node *, a->nodes2))
            return;
    } else {
        if (n != SW2E_PGET(Node *, a->nodes))
            return;
    }
    for (i = 0; i < m->node_count; i++, n++)
        NODE_DONE(n) = 0;
    if (PS2_LOADP(Actor *, (u8 *)a + 0x1FC) != 0) {
        attached = NODE_WORLD(&SW2E_PGET(Node *, PS2_LOADP(Actor *, (u8 *)a + 0x1FC)->e)[a->a], frame);
        m4_copy(base, attached);
    } else {
        m4_mul_to(a->world, base, PS2_PTR(0x70000080));
    }
    nodes = SW2E_PGET(Node *, a->e);
    if ((u8)mode == 0) {
        node_world(&nodes[6], base, frame);
        node_world(&nodes[7], base, frame);
        node_world(&nodes[20], base, frame);
        node_world(&nodes[21], base, frame);
        if (!a->flags.b.f1) {
            node_world(&nodes[24], base, frame);
            node_world(&nodes[25], base, frame);
            node_world(&nodes[22], base, frame);
            node_world(&nodes[23], base, frame);
            if (m->range[1] > 0x1A) {
                node_world(&nodes[33], base, frame);
                node_world(&nodes[27], base, frame);
                node_world(&nodes[37], base, frame);
                node_world(&nodes[31], base, frame);
                node_world(&nodes[35], base, frame);
                node_world(&nodes[29], base, frame);
                node_world(&nodes[43], base, frame);
                node_world(&nodes[39], base, frame);
                node_world(&nodes[45], base, frame);
                node_world(&nodes[41], base, frame);
            }
        }
        node_world(&nodes[11], base, frame);
        if (m->range[5]) {
            n = SW2E_PGET(Node *, a->e);
            n += m->range[4];
            for (i = 0; i < m->range[5]; i++, n++)
                node_world(n, base, frame);
        }
        if (m->range[3]) {
            if (a->flags.b.f2 && !a->flags.b.f1 && a->d > 1) {
                if (attached != 0) {
                    float t[4][4];

                    m4_mul(t, attached, PS2_PTR(0x70000080));
                    func_0014E6F0(a, base, t, frame);
                } else {
                    func_0014E6F0(a, base, a->world, frame);
                }
            } else {
                n = SW2E_PGET(Node *, a->e);
                n += m->range[2];
                for (i = 0; i < m->range[3]; i++, n++)
                    node_world(n, base, frame);
            }
        }
    } else if ((u8)mode == 1) {
        node_world(&nodes[8], base, frame);
        node_world(&nodes[10], base, frame);
        node_world(&nodes[11], base, frame);
        node_world(&nodes[9], base, frame);
        node_world(&nodes[14], base, frame);
        node_world(&nodes[17], base, frame);
        node_world(&nodes[1], base, frame);
        node_world(&nodes[2], base, frame);
    } else if ((u8)mode != 2) {
        n = &nodes[m->range[0]];
        for (i = 0; i < m->range[1]; i++, n++)
            node_world(n, base, frame);
    }
    if (a->d != (u32)-1)
        a->d++;
}

#define g_70000150 (*(int *)PS2_PTR(0x70000150))          /* frame index: 0 or 1 */

#define PI     3.1415927f
#define TWO_PI 6.2831855f

/* An angle brought back into (-pi, pi]. */
#define WRAP(a) ((a) > PI ? (a) - TWO_PI : (a) <= -PI ? (a) + TWO_PI : (a))

float vu0_angle(float x, float z);               /* VU0 micro subroutine 0x30 (atan2?) */
void vu0_sincos(float a, float *s, float *c);    /* VU0 micro subroutine 0x20 */
void func_001436C8(float *to, const float *from);   /* copies x, y, z */

/* The model in use: the second one when `second`. */
static inline Model *actor_model(Actor *a, char second)
{
    return second ? SW2E_PGET(Model *, a->model2) : SW2E_PGET(Model *, a->model);
}

/* The node list and model in use (the second ones when flag 2 is set and they exist). */
#define ACTOR_MODEL(a) ((a)->flags.b.f1 ? SW2E_PGET(Model *, (a)->model2) : SW2E_PGET(Model *, (a)->model))

/* 0x0014D390, 0x20 bytes, matching. Brings the matrices up to date for this frame. */
void func_0014D390(Actor *a, char mode)
{
    func_00149730(a, mode, g_70000150);
}

/* Copies the last frame's matrix of the nodes of range `r` (first, count) into this frame's. */
#define KEEP_MATRICES(a, m, r)                                              \
    n = SW2E_PGET(Node *, (a)->e);                                          \
    n += (m)->range[r];                                                     \
    for (i = 0; i < (m)->range[(r) + 1]; i++, n++)                          \
        m4_copy(NODE_WORLD(n, frame), NODE_WORLD(n, last))

/* 0x0014D3B0, 0x1A8 bytes, matching. Keeps last frame's matrices for the model's ranges (the second range
 * of mode 0 only with the first model). */
void func_0014D3B0(Actor *a)
{
    int frame = g_70000150, last = frame ^ 1;
    Model *m = ACTOR_MODEL(a);
    Node *n;
    int i;

    KEEP_MATRICES(a, m, 0);
    KEEP_MATRICES(a, m, 4);
    if (!a->flags.b.f1) {
        KEEP_MATRICES(a, m, 2);
    }
}

void func_0014D6C0(Actor *a);

/* 0x0014D560, 0x154 bytes, matching. Settles an object (without a second node list): local matrices
 * rebuilt, both frames' matrices computed, then `n` more updates, each frame in turn (for the
 * swing nodes); flags 2 and 4 put back. */
void func_0014D560(Actor *a, char mode, int n)
{
    int i;
    int frame = g_70000150;
    int f1 = a->flags.b.f1, f2 = a->flags.b.f2;

    if (SW2E_PGET(Node *, a->nodes2) == 0) {
        a->flags.b.f1 = 0;
        func_0014D6C0(a);
        a->d = 0;
        func_00149730(a, mode, frame ^ 1);
        a->d = 0;
        func_00149730(a, mode, frame);
        a->flags.b.f2 = 1;
        for (i = 0; i < n; i++) {
            frame ^= 1;
            func_00149730(a, mode, frame);
        }
        a->flags.b.f1 = (char)f1;
        a->flags.b.f2 = (char)f2;
    }
}

/* 0x0014D6C0, 0x120 bytes, matching. Rebuilds the local matrices of the changed nodes: the first
 * range[1] nodes of the list, then the range range[4] / range[5]. */
void func_0014D6C0(Actor *a)
{
    Model *m = ACTOR_MODEL(a);
    Node *n, *e;
    int i, k;

    if (a->flags.b.f1 && (n = SW2E_PGET(Node *, a->nodes2)) != 0) {
        SW2E_PSET(a->e, n);
    } else {
        n = SW2E_PGET(Node *, a->nodes);
        SW2E_PSET(a->e, n);
    }
    for (i = 0; i < m->range[1]; i++, n++) {
        if (n->dirty) {
            n->dirty = 0;
            m4_rot_pos(n->matrix, n->rot, n->pos);
        }
    }
    n = SW2E_PGET(Node *, a->e);
    n += m->range[4];
    for (i = 0; i < m->range[5]; i++, n++) {
        if (n->dirty) {
            n->dirty = 0;
            m4_rot_pos(n->matrix, n->rot, n->pos);
        }
    }
}

/* The nodes in use: the second list when `second` and there is one. */
static inline Node *actor_nodes(Actor *a, char second)
{
    if (second && SW2E_PGET(Node *, a->nodes2) != 0)
        return SW2E_PGET(Node *, a->nodes2);
    return SW2E_PGET(Node *, a->nodes);
}

static inline Node *actor_nodes_now(Actor *a)
{
    if (a->flags.b.f1 && SW2E_PGET(Node *, a->nodes2) != 0)
        return SW2E_PGET(Node *, a->nodes2);
    return SW2E_PGET(Node *, a->nodes);
}

/* 0x0014D7E0, 0x1C0 bytes. Applies a motion at time `t` to nodes `first` to `last`. */
void func_0014D7E0(float t, Actor *a, MotionState *s, u32 first, u32 last)
{
    Node *list;
    u32 *m;
    const float *p;
    u32 i;
    int second;

    if (s == 0)
        return;
    second = a->flags.b.f1;
    list = actor_nodes(a, second);
    m = SW2E_PGET(u32 *, s->motion);
    p = (const float *)(m + 3);
    for (i = 0; i < m[1]; i++) {
        u32 w = *(const u32 *)p++;
        u32 node = w & 0xFF, size = w >> 13 & 7, count = w >> 18 & 0x3FFF;

        if (first <= node && node <= last)
            node_set(&list[node], w >> 8 & 0x1F, track_value(p, size, t));
        p += size * count;
    }
}

/* 0x0014D9A0, 0x40 bytes, matching. The same for all the model's nodes. */
void func_0014D9A0(float t, Actor *a, MotionState *s)
{
    func_0014D7E0(t, a, s, 0, ACTOR_MODEL(a)->a);
}

/* 0x0014D9E0, 0x5D8 bytes. Applies a blend of three poses of a face motion to the face's nodes
 * (from node 47: part 0 nodes 0-7, part 1 nodes 8-13, part 2 nodes 14-15): v1 at `t1` is blended
 * towards v2 (`t2`, weight `w2`) and towards v3 (`t3`, `w3`), and the two by `w` (angles kept in
 * (-pi, pi]). With `single`, the pose at `t1` only. */
void func_0014D9E0(float t1, float w, float t2, float t3, float w2, float w3, Actor *a,
                   MotionState *s, int part, int single)
{
    u32 first, last, i;
    Node *face;
    u32 *m;
    const float *p;

    if (s == 0)
        return;
    if (part == 2) {
        first = 0xE;
        last = 0xF;
    } else if (part == 1) {
        first = 8;
        last = 0xD;
    } else if (part == 0) {
        first = 0;
        last = 7;
    } else {
        first = 0;
        last = 0;
    }
    face = SW2E_PGET(Node *, a->nodes) == 0 ? 0 : (Node *)((u8 *)SW2E_PGET(Node *, a->nodes) + 0x1490);
    m = SW2E_PGET(u32 *, s->motion);
    p = (const float *)(m + 3);
    for (i = 0; i < m[1]; i++) {
        u32 w0 = *(const u32 *)p++;
        u32 node = w0 & 0xFF;
        u32 comp = w0 >> 8 & 0x1F;
        u32 size = w0 >> 13 & 7;

        if (single == 0) {
            float v1 = track_value(p, size, t1);
            float v2 = track_value(p, size, t2);
            float v3 = track_value(p, size, t3);
            float v;

            if (comp < 3) {
                float b2 = v1 * (1.0f - w2) + v2 * w2;
                float b3;

                b2 = WRAP(b2);
                b3 = v1 * (1.0f - w3) + v3 * w3;
                b3 = WRAP(b3);
                v = b2 * (1.0f - w) + b3 * w;
                v = WRAP(v);
            } else {
                v = (v1 * (1.0f - w2) + v2 * w2) * (1.0f - w) + (v1 * (1.0f - w3) + v3 * w3) * w;
            }
            if (first <= node && node <= last)
                node_set(&face[node], comp, v);
        } else if (first <= node && node <= last) {
            node_set(&face[node], comp, track_value(p, size, t1));
        }
        p += size * (w0 >> 18);
    }
}

u32 func_00147C00(u8 **f, int which);
u8 *func_00147C50(u8 **f, int which);
u32 func_00147CD0(u8 **f, int which);

/* 0x0014DFC0, 0x3BC bytes, matching. Plays part `part` of a face expression at time `t`: the
 * expression's keys (pose, weight 0-127, frames) are blended in turn from the part's base pose.
 * (When `t` is before the end of the first key, the start time is not set by the original.) */
void func_0014DFC0(float t, Actor *a, MotionState *s, u8 **expr, int part)
{
    int base;
    u32 count;
    u8 *cur;
    u8 *next;
    float w;
    u8 *key;
    int at;
    int start;
    float k;
    float w1;
    float w2;
    float f1;
    float f2;
    u32 i;

#ifdef SW2E_PC
    start = 0; /* not set by the original in the first case below */
#endif
    cur = 0;
    next = 0;
    key = func_00147C50(expr, part);
    base = func_00147CD0(expr, part);
    count = func_00147C00(expr, part);
    if (count == 0)
        return;
    if (count == 1) {
        float v;

        w = (float)(u32)key[1] / 127.0f;
        w = 1.0f > w ? w : 1.0f;
        v = (float)base * (1.0f - w) + (float)(u32)key[0] * w;
        func_0014D9E0((float)base, 1.0f, v, v, w, w, a, s, part, 0);
    } else {
        if (key[2] >= (int)t) {
            cur = key;
            next = key + 3;
        } else {
            at = 0;
            start = 0;
            for (i = 0; i < count - 1; i++) {
                cur = key;
                start = at;
                next = key + 3;
                at += key[5];
                if ((float)at >= t)
                    break;
                key = next;
            }
        }
        w1 = (float)(u32)cur[1] / 127.0f;
        w2 = (float)(u32)next[1] / 127.0f;
        f1 = (float)(u32)cur[0];
        f2 = (float)(u32)next[0];
        k = (t - (float)start) / (float)(u32)next[2];
        k = 1.0f > k ? k : 1.0f;
        k = 0.0f > k ? 0.0f : k;
        func_0014D9E0((float)base, k, f1, f2, w1, w2, a, s, part, 0);
    }
}

/* A transition of an object (+0x210). */
typedef struct {
    float time, length;
    SW2E_PFIELD(Vec4p) pose;  /* per node: rotation, translation */
    u8 pad;
    u8 height;               /* the root keeps this frame's height */
    u8 all;                  /* the root's whole position is this frame's */
} Transition;

/* The angle `a` brought back to -PI..PI. */
#define TURN(a) (PI < (a) ? (a) - TWO_PI : -PI >= (a) ? TWO_PI + (a) : (a))

/* The other way round of the angles `rot`: the same turn, by the opposite rotations. */
static inline void rot_other(float *out, const float *rot)
{
    out[0] = PI + rot[0];
    out[1] = PI - rot[1];
    out[2] = PI + rot[2];
    out[0] = TURN(out[0]);
    out[1] = TURN(out[1]);
    out[2] = TURN(out[2]);
}

#ifndef SW2E_PC
/* The absolute value of a float. */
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

static inline float f_dist(float a, float b)
{
    return f_abs(a - b);
}

/* How far apart two rotations are. */
static inline float rot_distance(const float *a, const float *b)
{
    return f_dist(a[2], b[2]) + (f_dist(a[0], b[0]) + f_dist(a[1], b[1]));
}

/* 0x0014E380, 0x370 bytes. A transition: the changed nodes are blended back from the pose saved
 * at +0x218 (1 - time / length, +0x210 / +0x214), rotations by the shorter way round; the root
 * keeps the saved height only (or this frame's height, or all of its position: +0x21D,
 * +0x21E). */
void func_0014E380(Actor *a)
{
    char second = a->flags.b.f1;
    Model *m = actor_model(a, second);
    Transition *t = (Transition *)a->transforms;
    float k = 1.0f - t->time / t->length;
    Node *n = actor_nodes(a, second);
    float (*saved)[4] = SW2E_PGET(Vec4p, t->pose);
    int i;

    if (t->all) {
        v4_copy(saved[1], n->pos);
    } else if (t->height) {
        saved[1][0] = 0.0f;
        saved[1][1] = actor_nodes_now(a)->pos[1];
        saved[1][2] = 0.0f;
        saved[1][3] = 1.0f;
    } else {
        saved[1][0] = 0.0f;
        saved[1][1] = saved[1][1];
        saved[1][2] = 0.0f;
        saved[1][3] = 1.0f;
    }
    for (i = 0; i < m->range[1]; i++, n++, saved += 2) {
        if (n->dirty) {
            float from[4], best[4], near;
            float d;

            v3_lerp(n->pos, n->pos, saved[1], k);
            v4_copy(from, saved[0]);
            near = rot_distance(n->rot, from);
            rot_other(best, from);
            if (!(rot_distance(n->rot, best) <= near))
                v4_copy(best, from);
            d = n->rot[0] - best[0];
            d = TURN(d);
            n->rot[0] = best[0] + d * k;
            d = n->rot[1] - best[1];
            d = TURN(d);
            n->rot[1] = best[1] + d * k;
            d = n->rot[2] - best[2];
            d = TURN(d);
            n->rot[2] = best[2] + d * k;
        }
    }
}

/* A swing node's description (32 bytes, from the model's description at +0x20). */
typedef struct {
    float a[4];
    float limit;             /* +0x10 */
    float min;               /* +0x14 the distance kept from the body */
    float length;            /* +0x18 */
    float drop;              /* +0x1C */
} Swing;

typedef union {                          /* a vector and its views */
#ifndef SW2E_PC
    float f[4] __attribute__((aligned(16)));
#else
    float f[4];
#endif
    struct { float x, y, z, w; } s;
    struct { float r, g, b, a; } c;
} Row;

extern Row g_00406330;                   /* the forward vector */

#ifndef SW2E_PC
/* f_angle with its first argument evaluated last. */
static inline float f_angle_x(float x, float z)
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
#define f_angle_x(x, z) f_angle(x, z)
#endif

/* 0x0014E6F0, 0x9D0 bytes, matching. The swing nodes (range[2] / range[3], a skirt?): each keeps last
 * frame's position, hangs at its length from its point on its parent (+0 of its description) and
 * is pushed out of the body by its kind (0-4: by the side, front, back or between the legs, nodes
 * 4 and 5), then kept within its limit. `base` is the root's base matrix, `world` the object's. */
void func_0014E6F0(Actor *a, float base[4][4], float world[4][4], int frame)
{
    float rel[4];                        /* the place kept, then from the root, then the push */
    float parent[4], target[4], dir[4], step[4];
    Row fwd;
    const char *kinds;
    int last;
    Swing *sw;
    Node *n;
    float yaw;
    int i;
    Node *nodes;
    Model *m = ACTOR_MODEL(a);

    fwd = g_00406330;
    m4_apply(fwd.f, world, fwd.f);
    yaw = f_angle_x(fwd.f[0], fwd.f[2]);
    if (SW2E_PGET(Tm3 *, m->texture) == 0)
        return;
    n = SW2E_PGET(Node *, a->e);
    n += m->range[2];
    for (i = 0, last = frame ^ 1; i < m->range[3]; i++, n++) {
        float (*at)[4] = NODE_WORLD(n, last);

        v4_copy(rel, at[3]);
        node_world(n, base, frame);
        at = NODE_WORLD(n, frame);
        v4_copy(at[3], rel);
    }
    nodes = SW2E_PGET(Node *, a->e);
    n = &nodes[m->range[2]];
    sw = (Swing *)SW2E_PGET(Tm3 *, m->texture);
    kinds = (const char *)sw + 0x8C;
    for (i = 0; i < m->range[3]; i++, sw++, n++) {
        float (*cur)[4] = NODE_WORLD(n, frame);
        float (*pm)[4] = NODE_WORLD(&nodes[SW2E_PGET(struct Node *, n->parent)->index], frame);
        float limit, len;
        int kind;

        m4_apply(parent, pm, sw->a);
        v4_div(parent, parent, parent[3]);
        v4_sub(dir, parent, cur[3]);
        v4_normal(dir, dir);
        v4_scale(step, dir, sw->length);
        step[1] += sw->drop;
        v4_add(target, step, cur[3]);
        kind = kinds[i];
        if (kind < 5) {
            Node *nodes = SW2E_PGET(Node *, a->e);
            float sn, cs, d, ang = yaw;
#ifndef SW2E_PC
            float spare[4];              /* (never used, but it has its place in the frame) */
#endif
            float rx, rz;

            if (SW2E_PGET(struct Node *, n->parent)->index == 1)
                ang = yaw + nodes[1].rot[0];
            else if (SW2E_PGET(struct Node *, n->parent)->index == 9)
                ang = yaw - nodes[8].rot[0];
            ang = 0.0f + ang - TWO_PI * (float)(int)(ang / TWO_PI);
            ang = TURN(ang);
            v4_sub(rel, target, NODE_WORLD(&nodes[0], frame)[3]);
            f_sincos(-ang, &sn, &cs);
#ifndef SW2E_PC
            if (0)
                spare[0] = 0.0f;
#endif
            rx = rel[0] * cs + rel[2] * sn;
            rz = -rel[0] * sn + rel[2] * cs;
            rel[0] = rel[1] = rel[2] = 0.0f;
            switch (kind) {
            case 0:
                if (rx < sw->min) {
                    d = sw->min - rx;
                    f_sincos(ang, &sn, &cs);
                    rel[0] = d * cs;
                    rel[2] = -d * sn;
                }
                break;
            case 1:
                if (-rx < sw->min) {
                    d = -sw->min - rx;
                    f_sincos(ang, &sn, &cs);
                    rel[0] = d * cs;
                    rel[2] = -d * sn;
                }
                break;
            case 2: {
                float l4[4], l5[4];
                float d4, d5;
                Mat4p foot;

                v4_copy(l4, NODE_WORLD(&nodes[4], frame)[3]);
                foot = NODE_WORLD(&nodes[5], frame);
                v4_copy(l5, foot[3]);
                d4 = v_distxz(l4, NODE_WORLD(&nodes[0], frame)[3]);
                d5 = v_distxz(l5, NODE_WORLD(&nodes[0], frame)[3]);
                d = f_max(f_max(d4, d5), sw->min);
                if (rz < d) {
                    d = d - rz;
                    f_sincos(ang, &sn, &cs);
                    rel[0] = d * sn;
                    rel[2] = d * cs;
                }
                d = f_min(l4[1], l5[1]) - 8.0f;
                if (target[1] > d)
                    rel[1] = d - target[1];
                break;
            }
            case 3:
                if (-rz < sw->min) {
                    d = -sw->min - rz;
                    f_sincos(ang, &sn, &cs);
                    rel[0] = d * sn;
                    rel[2] = d * cs;
                }
                break;
            case 4:
                if (rz < sw->min) {
                    d = sw->min - rz;
                    f_sincos(ang, &sn, &cs);
                    rel[0] = d * sn;
                    rel[2] = d * cs;
                }
                break;
            }
            target[0] += rel[0];
            target[1] += rel[1];
            target[2] += rel[2];
        }
        limit = 0.0f + sw->limit - 0.5f * v_distxz(target, parent);
        v4_sub(step, target, parent);
        len = SW2E_NZ(v_sqrt(0.0f + step[0] * step[0] + step[1] * step[1] + step[2] * step[2]));
        if (len > limit) {
            target[0] = parent[0] + limit * step[0] / len;
            target[1] = parent[1] + limit * step[1] / len;
            target[2] = parent[2] + limit * step[2] / len;
        }
        func_001436C8(cur[3], target);
    }
}

/* Writes a DMA tag (or any quadword) into the chain. */
static inline void dma_put(u32 a, u32 b, u32 c, u32 d)
{
    u32 *p = g_70000158;

    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    g_70000158_SET(p + 4);
}

/* The same as dma_put, the last two words written one at a time through the cursor (the
 * original's reloads of it). */
static inline void dma_put_w(u32 a, u32 b, u32 c, u32 d)
{
#ifndef SW2E_PC
    u32 *p = g_70000158;
    u32 **cur = (u32 **)0x70000158;

    p[0] = a;
    p[1] = b;
    *cur = p + 2;
    *(*cur)++ = c;
    *(*cur)++ = d;
#else
    dma_put(a, b, c, d);
#endif
}

/* Copies a matrix / a vector into the chain. */
#define DMA_MATRIX(from) (m4_copy(g_70000158, from), (void)(g_70000158_SET(g_70000158 + 16)))
#define DMA_VECTOR(from) (v4_copy(g_70000158, from), (void)(g_70000158_SET(g_70000158 + 4)))

/* 0x0014F0C0, 0x1C bytes, matching. Draws an object, opaque. */
void func_0014F0E0(Actor *a, u32 alpha);

void func_0014F0C0(Actor *a)
{
    func_0014F0E0(a, 0x80);
}

/* The same as dma_put, every word written through the cursor (`b` evaluated between them). */
#ifndef SW2E_PC
#define DMA_CUR (*(u32 **)0x70000158)
#define DMA_PUT_EACH(a, b, c, d) \
    (*DMA_CUR++ = (a), *DMA_CUR++ = (b), *DMA_CUR++ = (c), *DMA_CUR++ = (d))
#else
#define DMA_PUT_EACH(a, b, c, d) dma_put(a, b, c, d)
#endif

/* A REF tag: `qwc` quadwords at `at`, the last two words written one at a time. */
static inline void dma_ref_w(u32 at, u32 qwc)
{
#ifndef SW2E_PC
    u32 *p = g_70000158;
    u32 **cur = (u32 **)0x70000158;

    p[0] = qwc | 0x30000000;
    p[1] = at;
    *cur = p + 2;
    *(*cur)++ = 0;
    *(*cur)++ = 0;
#else
    dma_put(qwc | 0x30000000, at, 0, 0);
#endif
}

/* The same as actor_begin, the cursor's last words written one at a time. */
static inline void actor_begin_w(Actor *a, u32 alpha, char second)
{
    u32 *packet = a->packets[g_70000150];
    Model *m = actor_model(a, second);
    u32 n;
    u32 qwc;
    u32 *buf;
    u32 at = 0x14;

    packet[0xCC / 4] = alpha;
    *(u64 *)(packet + 8) = m->tex0;
    packet[0xC8 / 4] = m->a;
    buf = (u32 *)SW2E_PGET(u8 *, a->matrices[g_70000150]);
    *buf++ = 0;
    *buf++ = 0;
    *buf++ = 0;
    n = m->a * 4;
    qwc = n + 1;
    if (n > 0x100) {
        at += 0x100;
        qwc++;
        *buf = 0x6C000014;
        buf += 0x401;
        *buf++ = 0;
        *buf++ = 0;
        *buf++ = 0;
    }
    *buf = at | (n & 0xFF) << 16 | 0x6C000000;
    dma_put_w(0x3000000D, (u32)PS2_ADDR(packet), 0, 0);
    dma_ref_w((u32)PS2_ADDR(SW2E_PGET(u8 *, a->matrices[g_70000150])), qwc);
}

/* 0x0014F0E0, 0x268 bytes, matching. Draws an object with alpha `alpha`: its packet and matrices, the
 * texture's base and alpha for the models that use them (+0x2E), then the model's parts. */
void func_0014F0E0(Actor *a, u32 alpha)
{
    char second = a->flags.b.f1;
    Model *m = actor_model(a, second);

    actor_begin_w(a, alpha & 0xFF, second);
    if (m->flag2e != 0) {
        dma_put_w(0x10000001, 0, 0, 0x6C010013);
        DMA_PUT_EACH(0, (u32)(m->tex0 >> 32 & 0x7FFE0), 0, alpha & 0xFF);
    } else {
        dma_put_w(0x10000000, 0, 0, 0x14000000);
    }
    func_00148460(m);
}

/* 0x0014F350, 0x158 bytes, matching. The matrix projecting onto the plane `plane` (normal, distance)
 * along `light`: a planar shadow. */
static void func_0014F350(float *out, const float *light, const float *plane)
{
    float zero = 0.0f;
    float d = v_dot(plane, light);
    float inv = 1.0f / SW2E_NZ(d);
    out[0] = inv * (d - plane[0] * light[0]);
    out[1] = light[1] * (inv * -plane[0]);
    out[2] = light[2] * (inv * -plane[0]);
    out[3] = zero;
    out[4] = light[0] * (inv * -plane[1]);
    out[5] = inv * (d - plane[1] * light[1]);
    out[6] = light[2] * (inv * -plane[1]);
    out[7] = zero;
    out[8] = light[0] * (inv * -plane[2]);
    out[9] = light[1] * (inv * -plane[2]);
    out[10] = inv * (d - plane[2] * light[2]);
    out[11] = zero;
    out[12] = light[0] * (inv * plane[3]);
    out[13] = light[1] * (inv * plane[3]);
    out[14] = light[2] * (inv * plane[3]);
    out[15] = 1.0f;
}

/* The plane through `point` with normal `normal`. */
static inline void plane_through(float *plane, const float *normal, const float *point)
{
    float x = normal[0] * point[0], y = normal[1] * point[1], z = normal[2] * point[2];

    v4_copy(plane, normal);
    plane[3] = z + (x + y);
}

/* 0x0014F4B0, 0x354 bytes, matching. Draws an object's shadow on the plane through `point` with normal
 * `normal`, along `light`, in colour `colour` (RGBA; its alpha for the packet). */
void func_0014F4B0(Actor *a, const float *light, const float *normal, const float *point,
                   const u8 *colour)
{
    float shadow[4][4], plane[4];
    char second = a->flags.b.f1;
    Model *m = actor_model(a, second);
    u32 alpha = colour[3];

    actor_begin_w(a, alpha & 0xFF, second);
    plane_through(plane, normal, point);
    func_0014F350((float *)shadow, light, plane);
    dma_put_w(0x10000005, 0, 0, 0x6C05000B);
    DMA_MATRIX(shadow);
    DMA_PUT_EACH(colour[0], colour[1], colour[2], colour[3]);
    if (m->flag2e != 0) {
        dma_put_w(0x10000001, 0, 0, 0x6C010013);
        DMA_PUT_EACH(0, 0, 0, colour[3]);
    } else {
        dma_put_w(0x10000000, 0, 0, 0x14000000);
    }
    func_001484E0(m);
}

/* 0x0014F810, 0x34 bytes, matching. A node's matrix for this frame. */
float (*func_0014F810(Actor *a, u32 node))[4]
{
    Node *e = &SW2E_PGET(Node *, a->e)[node & 0xFF];

    return NODE_WORLD(e, g_70000150);
}

/* 0x0014F850, 0x54 bytes, matching. Clears a simple object (0x170 bytes) with a unit matrix at +0x120. */
void func_0014F850(u8 *o)
{
    func_001185E0(o, 0x170, 0);
    m4_unit(o + 0x120);
}

/* 0x0014F8B0, 0x94 bytes, matching. Sets a simple object up for model `m`: two VU1 packets (0x90 bytes
 * each: TEX0_1, then an UNPACK of 5 quadwords), opaque. */
void func_0014F8B0(u32 *o, Model *m)
{
    int i;

    o[0x58] = (u32)PS2_ADDR(m);
    ((u8 *)o)[0x164] = 0x80;
    for (i = 0; i < 2; i++, o += 0x24) {
        o[0] = 0x11000000;
        o[1] = 0;
        o[2] = 0;
        o[3] = 0x50000002;
        *(u64 *)(o + 4) = 0x1000000000008001;
        *(u64 *)(o + 6) = 0xE;
        *(u64 *)(o + 8) = 0;
        *(u64 *)(o + 10) = 6;
        o[0xC] = 0;
        o[0xD] = 0;
        o[0xE] = 0;
        o[0xF] = 0x6C050013;
        o[0x10] = 0;
        o[0x11] = 0;
        o[0x12] = 0;
        o[0x13] = 0x80;
    }
}

/* 0x0014F950, 0x1C bytes, matching. */
void func_0014F950(u8 *o)
{
    func_0014F850(o);
}

/* Fills a simple object's packet for this frame: texture, its base, a node count (+0x165) and
 * alpha (+0x164), its matrix; then sends it. */
#define SIMPLE_BEGIN(o)                                                             \
    {                                                                               \
        u8 *p = o + g_70000150 * 0x90;                                              \
                                                                                    \
        *(u64 *)(p + 0x20) = PS2_LOADP(Model *, (o + 0x160))->tex0;                 \
        *(u32 *)(p + 0x44) = PS2_LOADP(Model *, (o + 0x160))->tex0 >> 32 & 0x7FFE0; \
        *(u32 *)(p + 0x48) = o[0x165] << 2;                                         \
        *(u32 *)(p + 0x4C) = o[0x164];                                              \
        m4_copy(p + 0x50, o + 0x120);                                               \
        dma_put_w(0x30000009, (u32)PS2_ADDR(p), 0, 0);                              \
    }

/* 0x0014F970, 0xD8 bytes, matching. Draws a simple object. */
void func_0014F970(u8 *o)
{
    SIMPLE_BEGIN(o);
    func_00148460(PS2_LOADP(Model *, (o + 0x160)));
}

/* 0x0014FA50, 0xD8 bytes, matching. The same, each part after its VU1 header. */
void func_0014FA50(u8 *o)
{
    SIMPLE_BEGIN(o);
    func_001484E0(PS2_LOADP(Model *, (o + 0x160)));
}

/* 0x0014FB30, 0x104 bytes, matching. Sends the lights (directions, colours and ambient) to VU1. */
void func_0014FB30(u8 *dir, u8 *colour, void *ambient)
{
    float l[16], c[16];

    func_00143268(l, dir, dir + 0x10, dir + 0x20);
    func_00143328(c, colour, colour + 0x10, colour + 0x20, ambient);
    dma_put_w(0x10000008, 0, 0, 0x6C08000B);
    DMA_MATRIX(l);
    DMA_MATRIX(c);
}

/* 0x0014FC40, 0x60 bytes, matching. Sends one quadword to VU1 address 0x12. */
void func_0014FC40(const u32 *v)
{
    dma_put_w(0x10000001, 0, 0, 0x6C010012);
    DMA_VECTOR(v);
}

/* 0x0014FCA0, 0x8 bytes, matching. */
void func_0014FCA0(u8 *o, Model *m)
{
    PS2_STOREP(Model *, (o + 0x160), m);
}

extern u32 g_00406340[];                 /* a VU1 set-up packet (4 quadwords) */
extern struct {
    u32 a, b, c;             /* 0x0056CCD0 */
    float d;                 /* 0x0056CCDC */
} g_0056CCD0;
extern u8 g_0041FD00[], g_0041EC00[], g_00420E00[], g_00421F10[];   /* VU1 microprograms (MPG packets) */
#ifndef SW2E_PC
extern u8 g_0041FC58[], g_00420DE8[];   /* their ends */
#endif

/* 0x0014FCB0, 0x148 bytes. Sends a camera to VU1: the set-up packet, the fog / depth settings
 * (the camera's +0x210 scaled by 65525), its position (+0x1C0) and its matrix (+0x100). */
void func_0014FCB0(u8 *cam)
{
    dma_put_w(0x30000004, (u32)PS2_ADDR(g_00406340), 0x13000000, 0);
    g_0056CCD0.d = 65525.0f * *(float *)(cam + 0x210);
    dma_put_w(0x10000001, 0, 0, 0x6C010000);
    DMA_VECTOR(&g_0056CCD0);
    dma_put_w(0x10000005, 0, 0, 0x6C050002);
    DMA_VECTOR(cam + 0x1C0);
    DMA_MATRIX(cam + 0x100);
}

/* 0x0014FE00, 0xA8 bytes, matching. Loads the VU1 microprogram at 0x0041FD00 and starts it. */
void func_0014FE00(void)
{
#ifdef SW2E_PC
    dma_put(0x3000010F, (u32)PS2_ADDR(g_0041FD00), 0x0300023C, 0x0200008B);
    dma_put(0x10000000, 0, 0, 0x1500000C);
#else   /* the size from the microprogram's end (0x0041FD00 + 0x10E8) */
    dma_put_w((((u32)(g_00420DE8 - g_0041FD00) + 0xF) >> 4) | 0x30000000, (u32)g_0041FD00,
              0x0300023C, 0x0200008B);
    dma_put_w(0x10000000, 0, 0, 0x1500000C);
#endif
}

/* 0x0014FEB0, 0xA8 bytes, matching. Loads the VU1 microprogram at 0x0041EC00 and starts it. */
void func_0014FEB0(void)
{
#ifdef SW2E_PC
    dma_put(0x30000106, (u32)PS2_ADDR(g_0041EC00), 0x0300023C, 0x0200008B);
    dma_put(0x10000000, 0, 0, 0x1500000C);
#else   /* the size from the microprogram's end (0x0041EC00 + 0x1058) */
    dma_put_w((((u32)(g_0041FC58 - g_0041EC00) + 0xF) >> 4) | 0x30000000, (u32)g_0041EC00,
              0x0300023C, 0x0200008B);
    dma_put_w(0x10000000, 0, 0, 0x1500000C);
#endif
}

/* 0x0014FF60, 0x178 bytes, matching. Sends a camera's two matrices (+0xC0 to VU1 address 3, +0x80 to 7),
 * then loads the microprogram at 0x00420E00 and starts it. */
void func_0014FF60(u8 *cam)
{
    dma_put_w(0x10000004, 0, 0, 0x6C040003);
    DMA_MATRIX(cam + 0xC0);
    dma_put_w(0x10000004, 0, 0, 0x6C040007);
    DMA_MATRIX(cam + 0x80);
#ifdef SW2E_PC
    dma_put(0x30000111, (u32)PS2_ADDR(g_00420E00), 0x0300023C, 0x0200008B);
#else
    dma_put_w((((u32)(g_00421F10 - g_00420E00) + 0xF) >> 4) | 0x30000000, (u32)g_00420E00,
              0x0300023C, 0x0200008B);
#endif
    dma_put_w(0x10000000, 0, 0, 0x1500000C);
}

/* Sends three GS register writes: TEST_1 `test`, ALPHA_1 = 0x44, ZBUF_1 (the game's Z buffer). */
static inline void gs_test_alpha_zbuf(u64 test)
{
    u64 *q;

    dma_put_w(0x10000004, 0, 0, 0x50000004);
    q = (u64 *)g_70000158;
    q[0] = 0x1000000000008003;
    q[1] = 0xE;
    q[2] = test;
    q[3] = 0x47;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = (u64)(u32)func_00100FE0() | 0x3A000000;
    q[7] = 0x4E;
    g_70000158_SET((u32 *)(q + 8));
}

/* 0x001500E0, 0xD8 bytes, matching. The depth and alpha tests, the alpha reference being `ref`. */
void func_001500E0(u32 ref)
{
    gs_test_alpha_zbuf((u64)(ref & 0xFF) << 4 | 0x5000B);
}

/* 0x001501C0, 0xCC bytes, matching. The same with the alpha test off. */
void func_001501C0(void)
{
    gs_test_alpha_zbuf(0x5C00D);
}

/* The absolute value; the code before and after it stays on its side (inline assembly in the
 * original). */
#ifndef SW2E_PC
static inline float f_abs_kept(float a)
{
    float r = fabsf(a);

    asm {
        .set noreorder
        .set reorder
    }
    return r;
}
#else
#define f_abs_kept(a) fabsf(a)
#endif

/* A direction's code relative to the camera's yaw (+0x54): eight sectors, 0x10000000 /
 * 0x20000000 for the two sides, 0x04000000 / 0x08000000 for the two ends; 0 for a vertical
 * direction. */
static inline u32 camera_direction(u8 *cam, const float *dir)
{
    float a, yaw, x;
    u32 code;
    u32 none;                            /* always 0 */

    x = dir[0];
    code = 0;
    none = code;
    yaw = *(float *)(cam + 0x54);
    if (f_abs_kept(x) > 0.0001f || f_abs_kept(dir[2]) > 0.0001f) {
        a = f_angle_x(dir[0], dir[2]) - yaw;
        if (a > PI)
            a -= TWO_PI;
        else if (a < -PI)
            a += TWO_PI;
        if (-2.7576203f < a && -1.9896754f >= a) {
            code |= 0x08000000;
            code |= 0x10000000;
        } else if (-1.9896754f < a && -1.1519173f > a) {
            code |= 0x10000000;
        } else if (-1.1519173f <= a && -0.38397247f > a) {
            code |= 0x04000000;
            code |= 0x10000000;
        } else if (-0.38397247f <= a && 0.38397247f >= a) {
            code |= 0x04000000;
        } else if (0.38397247f < a && 1.1519173f >= a) {
            code |= 0x04000000;
            code |= 0x20000000;
        } else if (1.1519173f < a && 1.9896754f > a) {
            code |= 0x20000000;
        } else if (1.9896754f <= a && 2.7576203f > a) {
            code |= 0x08000000;
            code |= 0x20000000;
        } else {
            code |= 0x08000000;
        }
    }
    return none | code;
}

/* 0x00150290, 0x320 bytes, matching. Sets a camera's light direction: its code relative to the camera
 * (with `flags`) at +0x13C, the direction normalised at +0x1D0. */
void func_00150290(u8 *cam, const float *dir, u32 flags)
{
    *(u32 *)(cam + 0x13C) = flags | camera_direction(cam, dir);
    v4_normal(cam + 0x1D0, dir);
}

/* 0x001505B0, 0x334 bytes, matching. The same, keeping the flags already there. */
void func_001505B0(u8 *cam, const float *dir)
{
    *(u32 *)(cam + 0x13C) &= 0x3FFFFFF;
    *(u32 *)(cam + 0x13C) |= camera_direction(cam, dir);
    v4_normal(cam + 0x1D0, dir);
}
