/*
 * mpeg2.c - an MPEG-2 video decoder (ISO/IEC 13818-2 main profile) for the PC port: 4:2:0, frame
 * pictures (frame or field prediction, dual prime, frame or field DCT), I / P / B pictures, both
 * intra VLC tables, both scans, linear and non-linear quantiser scales. Field pictures are not
 * used by the disc's movies and are skipped. Written from the standard, for this project.
 */
#include "mpeg2.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- bits ---- */

typedef struct {
    const unsigned char *p;
    size_t bit;
} Bits;

/* n = 1..24 */
static unsigned peek(const Bits *b, int n)
{
    const unsigned char *q = b->p + (b->bit >> 3);
    unsigned v = ((unsigned)q[0] << 24) | ((unsigned)q[1] << 16) | ((unsigned)q[2] << 8) | q[3];

    v <<= b->bit & 7;
    return v >> (32 - n);
}

static void skip(Bits *b, int n) { b->bit += (size_t)n; }

static unsigned get(Bits *b, int n)
{
    unsigned v = peek(b, n);

    b->bit += (size_t)n;
    return v;
}

static unsigned get1(Bits *b) { return get(b, 1); }

/* ---- variable-length codes ---- */

typedef struct {
    short val;
    unsigned char len;
} Vlc;

typedef struct {
    Vlc *t;
    int bits;
} VlcTab;

typedef struct {
    const char *code;
    short val;
} Code;

static int g_vlc_collisions;

static void vlc_build(VlcTab *T, int bits, const Code *c, int n)
{
    int i;

    T->bits = bits;
    T->t = (Vlc *)calloc((size_t)1 << bits, sizeof(Vlc));
    for (i = 0; i < n; i++) {
        int len = (int)strlen(c[i].code), k;
        unsigned v = 0;

        for (k = 0; k < len; k++)
            v = (v << 1) | (unsigned)(c[i].code[k] - '0');
        v <<= bits - len;
        for (k = 0; k < 1 << (bits - len); k++) {
            if (T->t[v + (unsigned)k].len)
                g_vlc_collisions++;
            T->t[v + (unsigned)k].val = c[i].val;
            T->t[v + (unsigned)k].len = (unsigned char)len;
        }
    }
}

/* The value, or -1000 for a code not in the table. */
static int vlc_get(Bits *b, const VlcTab *T)
{
    const Vlc *e = &T->t[peek(b, T->bits)];

    if (!e->len)
        return -1000;
    skip(b, e->len);
    return e->val;
}

/* macroblock_type flags */
enum { MB_INTRA = 1, MB_PATTERN = 2, MB_BACK = 4, MB_FWD = 8, MB_QUANT = 16 };

static const Code c_mba[] = {   /* B.1 */
    {"1",1},{"011",2},{"010",3},{"0011",4},{"0010",5},{"00011",6},{"00010",7},{"0000111",8},
    {"0000110",9},{"00001011",10},{"00001010",11},{"00001001",12},{"00001000",13},{"00000111",14},
    {"00000110",15},{"0000010111",16},{"0000010110",17},{"0000010101",18},{"0000010100",19},
    {"0000010011",20},{"0000010010",21},{"00000100011",22},{"00000100010",23},{"00000100001",24},
    {"00000100000",25},{"00000011111",26},{"00000011110",27},{"00000011101",28},{"00000011100",29},
    {"00000011011",30},{"00000011010",31},{"00000011001",32},{"00000011000",33},
};
static const Code c_mbi[] = { {"1",MB_INTRA},{"01",MB_INTRA|MB_QUANT} };   /* B.2 */
static const Code c_mbp[] = {   /* B.3 */
    {"1",MB_FWD|MB_PATTERN},{"01",MB_PATTERN},{"001",MB_FWD},{"00011",MB_INTRA},
    {"00010",MB_FWD|MB_PATTERN|MB_QUANT},{"00001",MB_PATTERN|MB_QUANT},{"000001",MB_INTRA|MB_QUANT},
};
static const Code c_mbb[] = {   /* B.4 */
    {"10",MB_FWD|MB_BACK},{"11",MB_FWD|MB_BACK|MB_PATTERN},{"010",MB_BACK},{"011",MB_BACK|MB_PATTERN},
    {"0010",MB_FWD},{"0011",MB_FWD|MB_PATTERN},{"00011",MB_INTRA},
    {"00010",MB_FWD|MB_BACK|MB_PATTERN|MB_QUANT},{"000011",MB_FWD|MB_PATTERN|MB_QUANT},
    {"000010",MB_BACK|MB_PATTERN|MB_QUANT},{"000001",MB_INTRA|MB_QUANT},
};
static const Code c_cbp[] = {   /* B.9 */
    {"111",60},{"1101",4},{"1100",8},{"1011",16},{"1010",32},{"10011",12},{"10010",48},{"10001",20},
    {"10000",40},{"01111",28},{"01110",44},{"01101",52},{"01100",56},{"01011",1},{"01010",61},
    {"01001",2},{"01000",62},{"001111",24},{"001110",36},{"001101",3},{"001100",63},{"0010111",5},
    {"0010110",9},{"0010101",17},{"0010100",33},{"0010011",6},{"0010010",10},{"0010001",18},
    {"0010000",34},{"00011111",7},{"00011110",11},{"00011101",19},{"00011100",35},{"00011011",13},
    {"00011010",49},{"00011001",21},{"00011000",41},{"00010111",14},{"00010110",50},{"00010101",22},
    {"00010100",42},{"00010011",15},{"00010010",51},{"00010001",23},{"00010000",43},{"00001111",25},
    {"00001110",37},{"00001101",26},{"00001100",38},{"00001011",29},{"00001010",45},{"00001001",53},
    {"00001000",57},{"00000111",30},{"00000110",46},{"00000101",54},{"00000100",58},{"000000111",31},
    {"000000110",47},{"000000101",55},{"000000100",59},{"000000011",27},{"000000010",39},
    {"000000001",0},
};
static const Code c_mv[] = {    /* B.10, magnitudes (a sign bit follows non-zero codes) */
    {"1",0},{"01",1},{"001",2},{"0001",3},{"000011",4},{"0000101",5},{"0000100",6},{"0000011",7},
    {"000001011",8},{"000001010",9},{"000001001",10},{"0000010001",11},{"0000010000",12},
    {"0000001111",13},{"0000001110",14},{"0000001101",15},{"0000001100",16},
};
static const Code c_dmv[] = { {"0",0},{"10",1},{"11",-1} };   /* B.11 */
static const Code c_dcl[] = {   /* B.12 */
    {"100",0},{"00",1},{"01",2},{"101",3},{"110",4},{"1110",5},{"11110",6},{"111110",7},
    {"1111110",8},{"11111110",9},{"111111110",10},{"111111111",11},
};
static const Code c_dcc[] = {   /* B.13 */
    {"00",0},{"01",1},{"10",2},{"110",3},{"1110",4},{"11110",5},{"111110",6},{"1111110",7},
    {"11111110",8},{"111111110",9},{"1111111110",10},{"1111111111",11},
};

#define RL(r, l) ((short)(((r) << 8) | (l)))
#define DCT_EOB  ((short)-1)
#define DCT_ESC  ((short)-2)

static const Code c_b14[] = {   /* B.14 (a sign bit follows; "1s" first coefficient apart) */
    {"10",DCT_EOB},{"000001",DCT_ESC},
    {"11",RL(0,1)},{"011",RL(1,1)},{"0100",RL(0,2)},{"0101",RL(2,1)},{"00101",RL(0,3)},
    {"00111",RL(3,1)},{"00110",RL(4,1)},{"000110",RL(1,2)},{"000111",RL(5,1)},{"000101",RL(6,1)},
    {"000100",RL(7,1)},{"0000110",RL(0,4)},{"0000100",RL(2,2)},{"0000111",RL(8,1)},
    {"0000101",RL(9,1)},{"00100110",RL(0,5)},{"00100001",RL(0,6)},{"00100101",RL(1,3)},
    {"00100100",RL(3,2)},{"00100111",RL(10,1)},{"00100011",RL(11,1)},{"00100010",RL(12,1)},
    {"00100000",RL(13,1)},{"0000001010",RL(0,7)},{"0000001100",RL(1,4)},{"0000001011",RL(2,3)},
    {"0000001111",RL(4,2)},{"0000001001",RL(5,2)},{"0000001110",RL(14,1)},{"0000001101",RL(15,1)},
    {"0000001000",RL(16,1)},
    {"000000011101",RL(0,8)},{"000000011000",RL(0,9)},{"000000010011",RL(0,10)},
    {"000000010000",RL(0,11)},{"000000011011",RL(1,5)},{"000000010100",RL(2,4)},
    {"000000011100",RL(3,3)},{"000000010010",RL(4,3)},{"000000011110",RL(6,2)},
    {"000000010101",RL(7,2)},{"000000010001",RL(8,2)},{"000000011111",RL(17,1)},
    {"000000011010",RL(18,1)},{"000000011001",RL(19,1)},{"000000010111",RL(20,1)},
    {"000000010110",RL(21,1)},
    {"0000000011010",RL(0,12)},{"0000000011001",RL(0,13)},{"0000000011000",RL(0,14)},
    {"0000000010111",RL(0,15)},{"0000000010110",RL(1,6)},{"0000000010101",RL(1,7)},
    {"0000000010100",RL(2,5)},{"0000000010011",RL(3,4)},{"0000000010010",RL(5,3)},
    {"0000000010001",RL(9,2)},{"0000000010000",RL(10,2)},{"0000000011111",RL(22,1)},
    {"0000000011110",RL(23,1)},{"0000000011101",RL(24,1)},{"0000000011100",RL(25,1)},
    {"0000000011011",RL(26,1)},
    {"00000000011111",RL(0,16)},{"00000000011110",RL(0,17)},{"00000000011101",RL(0,18)},
    {"00000000011100",RL(0,19)},{"00000000011011",RL(0,20)},{"00000000011010",RL(0,21)},
    {"00000000011001",RL(0,22)},{"00000000011000",RL(0,23)},{"00000000010111",RL(0,24)},
    {"00000000010110",RL(0,25)},{"00000000010101",RL(0,26)},{"00000000010100",RL(0,27)},
    {"00000000010011",RL(0,28)},{"00000000010010",RL(0,29)},{"00000000010001",RL(0,30)},
    {"00000000010000",RL(0,31)},
    {"000000000011000",RL(0,32)},{"000000000010111",RL(0,33)},{"000000000010110",RL(0,34)},
    {"000000000010101",RL(0,35)},{"000000000010100",RL(0,36)},{"000000000010011",RL(0,37)},
    {"000000000010010",RL(0,38)},{"000000000010001",RL(0,39)},{"000000000010000",RL(0,40)},
    {"000000000011111",RL(1,8)},{"000000000011110",RL(1,9)},{"000000000011101",RL(1,10)},
    {"000000000011100",RL(1,11)},{"000000000011011",RL(1,12)},{"000000000011010",RL(1,13)},
    {"000000000011001",RL(1,14)},
    {"0000000000010011",RL(1,15)},{"0000000000010010",RL(1,16)},{"0000000000010001",RL(1,17)},
    {"0000000000010000",RL(1,18)},{"0000000000010100",RL(6,3)},{"0000000000011010",RL(11,2)},
    {"0000000000011001",RL(12,2)},{"0000000000011000",RL(13,2)},{"0000000000010111",RL(14,2)},
    {"0000000000010110",RL(15,2)},{"0000000000010101",RL(16,2)},{"0000000000011111",RL(27,1)},
    {"0000000000011110",RL(28,1)},{"0000000000011101",RL(29,1)},{"0000000000011100",RL(30,1)},
    {"0000000000011011",RL(31,1)},
};
static const Code c_b15[] = {   /* B.15, the codes of up to 10 bits; longer ones are B.14's */
    {"0110",DCT_EOB},{"000001",DCT_ESC},
    {"10",RL(0,1)},{"110",RL(0,2)},{"0111",RL(0,3)},{"11100",RL(0,4)},{"11101",RL(0,5)},
    {"000101",RL(0,6)},{"000100",RL(0,7)},{"1111011",RL(0,8)},{"1111100",RL(0,9)},
    {"00100011",RL(0,10)},{"00100010",RL(0,11)},{"11111010",RL(0,12)},{"11111011",RL(0,13)},
    {"11111110",RL(0,14)},{"11111111",RL(0,15)},
    {"010",RL(1,1)},{"00110",RL(1,2)},{"1111001",RL(1,3)},{"00100111",RL(1,4)},{"00100000",RL(1,5)},
    {"00101",RL(2,1)},{"0000111",RL(2,2)},{"11111100",RL(2,3)},{"0000001100",RL(2,4)},
    {"00111",RL(3,1)},{"00100110",RL(3,2)},
    {"000110",RL(4,1)},{"11111101",RL(4,2)},
    {"000111",RL(5,1)},{"000000100",RL(5,2)},
    {"0000110",RL(6,1)},{"0000100",RL(7,1)},{"0000101",RL(8,1)},{"1111000",RL(9,1)},
    {"1111010",RL(10,1)},{"00100001",RL(11,1)},{"00100101",RL(12,1)},{"00100100",RL(13,1)},
    {"000000101",RL(14,1)},{"000000111",RL(15,1)},{"0000001101",RL(16,1)},
};

static const unsigned char g_zigzag[64] = {
    0,1,8,16,9,2,3,10,17,24,32,25,18,11,4,5,12,19,26,33,40,48,41,34,27,20,13,6,7,14,21,28,
    35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63,
};
static const unsigned char g_alternate[64] = {
    0,8,16,24,1,9,2,10,17,25,32,40,48,56,57,49,41,33,26,18,3,11,4,12,19,27,34,42,50,58,35,43,
    51,59,20,28,5,13,6,14,21,29,36,44,52,60,37,45,53,61,22,30,7,15,23,31,38,46,54,62,39,47,55,63,
};
static const unsigned char g_default_intra[64] = {    /* natural order */
    8,16,19,22,26,27,29,34, 16,16,22,24,27,29,34,37, 19,22,26,27,29,34,34,38, 22,22,26,27,29,34,37,40,
    22,26,27,29,32,35,40,48, 26,27,29,32,35,40,48,58, 26,27,29,34,38,46,56,69, 27,29,35,38,46,56,69,83,
};
static const unsigned char g_qscale_nonlinear[32] = {
    0,1,2,3,4,5,6,7,8,10,12,14,16,18,20,22,24,28,32,36,40,44,48,52,56,64,72,80,88,96,104,112,
};

static VlcTab T_mba, T_mbi, T_mbp, T_mbb, T_cbp, T_mv, T_dmv, T_dcl, T_dcc, T_b14, T_b15;
static double g_idct[8][8];     /* [x][u] = C(u) / 2 * cos((2x + 1) u pi / 16) */
static int g_tables;

static void build_tables(void)
{
    static Code b15[sizeof(c_b14) / sizeof(c_b14[0]) + sizeof(c_b15) / sizeof(c_b15[0])];
    int i, n = 0, x, u;

    if (g_tables)
        return;
    g_tables = 1;
    vlc_build(&T_mba, 11, c_mba, (int)(sizeof(c_mba) / sizeof(c_mba[0])));
    vlc_build(&T_mbi, 2, c_mbi, 2);
    vlc_build(&T_mbp, 6, c_mbp, (int)(sizeof(c_mbp) / sizeof(c_mbp[0])));
    vlc_build(&T_mbb, 6, c_mbb, (int)(sizeof(c_mbb) / sizeof(c_mbb[0])));
    vlc_build(&T_cbp, 9, c_cbp, (int)(sizeof(c_cbp) / sizeof(c_cbp[0])));
    vlc_build(&T_mv, 10, c_mv, (int)(sizeof(c_mv) / sizeof(c_mv[0])));
    vlc_build(&T_dmv, 2, c_dmv, 3);
    vlc_build(&T_dcl, 9, c_dcl, (int)(sizeof(c_dcl) / sizeof(c_dcl[0])));
    vlc_build(&T_dcc, 10, c_dcc, (int)(sizeof(c_dcc) / sizeof(c_dcc[0])));
    vlc_build(&T_b14, 16, c_b14, (int)(sizeof(c_b14) / sizeof(c_b14[0])));
    for (i = 0; i < (int)(sizeof(c_b15) / sizeof(c_b15[0])); i++)
        b15[n++] = c_b15[i];
    for (i = 0; i < (int)(sizeof(c_b14) / sizeof(c_b14[0])); i++)
        if (strlen(c_b14[i].code) >= 12) {
            int j, dup = 0;

            for (j = 0; j < (int)(sizeof(c_b15) / sizeof(c_b15[0])); j++)
                if (c_b15[j].val == c_b14[i].val)
                    dup = 1;
            if (!dup)
                b15[n++] = c_b14[i];
        }
    vlc_build(&T_b15, 16, b15, n);
    for (x = 0; x < 8; x++)
        for (u = 0; u < 8; u++)
            g_idct[x][u] = (u == 0 ? sqrt(0.5) : 1.0) / 2.0 * cos((2 * x + 1) * u * 3.14159265358979323846 / 16.0);
}

int mpeg2_table_collisions(void)
{
    build_tables();
    return g_vlc_collisions;
}

/* ---- the decoder ---- */

typedef struct {
    unsigned char *y, *cb, *cr;
} Frame;

struct Mpeg2 {
    Mpeg2Output out;
    void *user;
    unsigned char *buf;
    size_t len, cap;
    /* sequence */
    int width, height, mb_w, mb_h, aw, ah;      /* aw/ah: the allocated (macroblock) size */
    unsigned char intra_q[64], inter_q[64];     /* natural order */
    int have_seq;
    /* picture */
    int type, fcode[2][2], dc_prec, structure, tff, fpfd, concealment, q_type, intra_vlc, alt_scan;
    int pic_header, in_picture;
    Frame frame[3];
    int fwd, bwd, cur, bwd_shown;
    int number;
    /* slice / macroblock */
    int qscale, dc_pred[3], pmv[2][2][2], mv[2][2][2], sel[2][2], dmv[2];
    int prev_dirs, prev_mtype;
    int err;
};

Mpeg2 *mpeg2_new(Mpeg2Output out, void *user)
{
    Mpeg2 *d = (Mpeg2 *)calloc(1, sizeof(Mpeg2));

    build_tables();
    d->out = out;
    d->user = user;
    d->fwd = d->bwd = -1;
    d->bwd_shown = 1;
    return d;
}

void mpeg2_free(Mpeg2 *d)
{
    int i;

    if (!d)
        return;
    for (i = 0; i < 3; i++)
        free(d->frame[i].y);
    free(d->buf);
    free(d);
}

static void output(Mpeg2 *d, int k)
{
    Mpeg2Frame f;

    f.width = d->width;
    f.height = d->height;
    f.y = d->frame[k].y;
    f.cb = d->frame[k].cb;
    f.cr = d->frame[k].cr;
    f.y_stride = d->aw;
    f.c_stride = d->aw / 2;
    f.number = d->number++;
    if (d->out)
        d->out(d->user, &f);
}

static void alloc_frames(Mpeg2 *d)
{
    int i;

    for (i = 0; i < 3; i++) {
        size_t ys = (size_t)d->aw * (size_t)d->ah;
        unsigned char *p = (unsigned char *)realloc(d->frame[i].y, ys + ys / 2);

        memset(p, 16, ys);
        memset(p + ys, 128, ys / 2);
        d->frame[i].y = p;
        d->frame[i].cb = p + ys;
        d->frame[i].cr = p + ys + ys / 4;
    }
    d->fwd = d->bwd = -1;
    d->bwd_shown = 1;
}

static void sequence_header(Mpeg2 *d, Bits *b)
{
    int w = (int)get(b, 12), h = (int)get(b, 12), i;

    skip(b, 4 + 4 + 18 + 1 + 10 + 1);   /* aspect, rate, bit rate, marker, vbv, constrained */
    if (get1(b)) {
        for (i = 0; i < 64; i++)
            d->intra_q[g_zigzag[i]] = (unsigned char)get(b, 8);
    } else {
        memcpy(d->intra_q, g_default_intra, 64);
    }
    if (get1(b)) {
        for (i = 0; i < 64; i++)
            d->inter_q[g_zigzag[i]] = (unsigned char)get(b, 8);
    } else {
        memset(d->inter_q, 16, 64);
    }
    if (!d->have_seq || w != d->width || h != d->height) {
        d->width = w;
        d->height = h;
        d->mb_w = (w + 15) / 16;
        d->mb_h = 2 * ((h + 31) / 32);   /* allows interlaced frames; enough for progressive too */
        d->aw = d->mb_w * 16;
        d->ah = d->mb_h * 16;
        alloc_frames(d);
        d->have_seq = 1;
    }
}

static void extension(Mpeg2 *d, Bits *b)
{
    int id = (int)get(b, 4), i;

    if (id == 8) {      /* picture coding extension */
        d->fcode[0][0] = (int)get(b, 4);
        d->fcode[0][1] = (int)get(b, 4);
        d->fcode[1][0] = (int)get(b, 4);
        d->fcode[1][1] = (int)get(b, 4);
        d->dc_prec = (int)get(b, 2);
        d->structure = (int)get(b, 2);
        d->tff = (int)get1(b);
        d->fpfd = (int)get1(b);
        d->concealment = (int)get1(b);
        d->q_type = (int)get1(b);
        d->intra_vlc = (int)get1(b);
        d->alt_scan = (int)get1(b);
    } else if (id == 3) {   /* quant matrix extension */
        if (get1(b))
            for (i = 0; i < 64; i++)
                d->intra_q[g_zigzag[i]] = (unsigned char)get(b, 8);
        if (get1(b))
            for (i = 0; i < 64; i++)
                d->inter_q[g_zigzag[i]] = (unsigned char)get(b, 8);
    }
}

static void finish_picture(Mpeg2 *d)
{
    if (!d->in_picture)
        return;
    d->in_picture = 0;
    if (d->type == 3) {
        output(d, d->cur);
    } else {
        if (d->bwd >= 0 && !d->bwd_shown)
            output(d, d->bwd);
        d->fwd = d->bwd;
        d->bwd = d->cur;
        d->bwd_shown = 0;
    }
}

/* The end of a sequence: the picture being decoded and the last reference are output. */
static void drain(Mpeg2 *d)
{
    finish_picture(d);
    if (d->bwd >= 0 && !d->bwd_shown) {
        output(d, d->bwd);
        d->bwd_shown = 1;
    }
}

static void picture_header(Mpeg2 *d, Bits *b)
{
    finish_picture(d);
    skip(b, 10);
    d->type = (int)get(b, 3);
    skip(b, 16);
    /* MPEG-1 defaults; MPEG-2 streams overwrite them in the coding extension */
    d->fcode[0][0] = d->fcode[0][1] = d->fcode[1][0] = d->fcode[1][1] = 15;
    if (d->type == 2 || d->type == 3) {
        skip(b, 1);
        d->fcode[0][0] = d->fcode[0][1] = (int)get(b, 3);
    }
    if (d->type == 3) {
        skip(b, 1);
        d->fcode[1][0] = d->fcode[1][1] = (int)get(b, 3);
    }
    d->dc_prec = 0;
    d->structure = 3;
    d->fpfd = 1;
    d->concealment = 0;
    d->q_type = 0;
    d->intra_vlc = 0;
    d->alt_scan = 0;
    d->pic_header = 1;
}

/* ---- motion compensation ---- */

/* Predicts a w x h block at (x, y) of a plane (sw x sh, stride ss) moved by a half-pel vector;
 * avg: averages with what dst holds. */
static void mc(unsigned char *dst, int ds, const unsigned char *src, int ss, int sw, int sh,
               int x, int y, int w, int h, int mvx, int mvy, int avg)
{
    int sx = x + (mvx >> 1), sy = y + (mvy >> 1), hx = mvx & 1, hy = mvy & 1, i, j;
    int inside = sx >= 0 && sy >= 0 && sx + w + hx <= sw && sy + h + hy <= sh;

    for (j = 0; j < h; j++) {
        unsigned char *o = dst + j * ds;

        for (i = 0; i < w; i++) {
            int a, bb, c, e, v;

            if (inside) {
                const unsigned char *s = src + (sy + j) * ss + sx + i;

                a = s[0];
                bb = s[hx];
                c = s[hy * ss];
                e = s[hy * ss + hx];
            } else {
#define PIX(px, py) src[((py) < 0 ? 0 : (py) >= sh ? sh - 1 : (py)) * ss + ((px) < 0 ? 0 : (px) >= sw ? sw - 1 : (px))]
                a = PIX(sx + i, sy + j);
                bb = PIX(sx + i + hx, sy + j);
                c = PIX(sx + i, sy + j + hy);
                e = PIX(sx + i + hx, sy + j + hy);
#undef PIX
            }
            if (hx && hy)
                v = (a + bb + c + e + 2) >> 2;
            else if (hx)
                v = (a + bb + 1) >> 1;
            else if (hy)
                v = (a + c + 1) >> 1;
            else
                v = a;
            o[i] = (unsigned char)(avg ? (o[i] + v + 1) >> 1 : v);
        }
    }
}

/* A field (parity p) of the current macroblock from field `fs` of `ref`: luma 16x8, chroma 8x4. */
static void mc_field(Mpeg2 *d, const Frame *ref, int mbx, int mby, int p, int fs, int vx, int vy, int avg)
{
    const Frame *c = &d->frame[d->cur];
    int ys = d->aw, cs = d->aw / 2;

    mc(c->y + (mby * 16 + p) * ys + mbx * 16, ys * 2, ref->y + fs * ys, ys * 2, d->aw, d->ah / 2,
       mbx * 16, mby * 8, 16, 8, vx, vy, avg);
    mc(c->cb + (mby * 8 + p) * cs + mbx * 8, cs * 2, ref->cb + fs * cs, cs * 2, d->aw / 2, d->ah / 4,
       mbx * 8, mby * 4, 8, 4, vx / 2, vy / 2, avg);
    mc(c->cr + (mby * 8 + p) * cs + mbx * 8, cs * 2, ref->cr + fs * cs, cs * 2, d->aw / 2, d->ah / 4,
       mbx * 8, mby * 4, 8, 4, vx / 2, vy / 2, avg);
}

static void mc_frame(Mpeg2 *d, const Frame *ref, int mbx, int mby, int vx, int vy, int avg)
{
    const Frame *c = &d->frame[d->cur];
    int ys = d->aw, cs = d->aw / 2;

    mc(c->y + mby * 16 * ys + mbx * 16, ys, ref->y, ys, d->aw, d->ah, mbx * 16, mby * 16, 16, 16, vx, vy, avg);
    mc(c->cb + mby * 8 * cs + mbx * 8, cs, ref->cb, cs, d->aw / 2, d->ah / 2, mbx * 8, mby * 8, 8, 8,
       vx / 2, vy / 2, avg);
    mc(c->cr + mby * 8 * cs + mbx * 8, cs, ref->cr, cs, d->aw / 2, d->ah / 2, mbx * 8, mby * 8, 8, 8,
       vx / 2, vy / 2, avg);
}

static const Frame *reference(Mpeg2 *d, int s)
{
    static Frame none;
    int k = d->type == 3 && s == 0 ? (d->fwd >= 0 ? d->fwd : d->bwd) : d->bwd;

    if (k < 0)
        return d->frame[d->cur].y ? &d->frame[d->cur] : &none;
    return &d->frame[k];
}

/* motion types (frame pictures) */
enum { MT_FIELD = 1, MT_FRAME = 2, MT_DUAL = 3 };

static void predict(Mpeg2 *d, int mbx, int mby, int dirs, int mtype)
{
    int s, avg = 0, p;

    for (s = 0; s < 2; s++) {
        const Frame *ref;

        if (!(dirs & (s == 0 ? MB_FWD : MB_BACK)))
            continue;
        ref = reference(d, s);
        if (mtype == MT_FRAME) {
            mc_frame(d, ref, mbx, mby, d->mv[0][s][0], d->mv[0][s][1], avg);
        } else if (mtype == MT_FIELD) {
            mc_field(d, ref, mbx, mby, 0, d->sel[0][s], d->mv[0][s][0], d->mv[0][s][1], avg);
            mc_field(d, ref, mbx, mby, 1, d->sel[1][s], d->mv[1][s][0], d->mv[1][s][1], avg);
        } else {
            /* dual prime: each field averages its same-parity prediction with one from the other
             * parity, with a scaled vector */
            int mx = d->mv[0][s][0], my = d->mv[0][s][1], m = d->tff ? 1 : 3;

            for (p = 0; p < 2; p++) {
                int mm = p == 0 ? m : 4 - m;
                int ox = ((mx * mm + (mx > 0)) >> 1) + d->dmv[0];
                int oy = ((my * mm + (my > 0)) >> 1) + d->dmv[1] + (p == 0 ? -1 : 1);

                mc_field(d, ref, mbx, mby, p, p, mx, my, 0);
                mc_field(d, ref, mbx, mby, p, 1 - p, ox, oy, 1);
            }
        }
        avg = 1;
    }
}

/* ---- motion vectors ---- */

static int mv_component(Mpeg2 *d, Bits *b, int fcode, int pred)
{
    int code = vlc_get(b, &T_mv), rsize = fcode - 1, f = 1 << rsize, delta, v;

    if (code == -1000) {
        d->err = 1;
        return pred;
    }
    if (code && get1(b))
        code = -code;
    if (f == 1 || code == 0) {
        delta = code;
    } else {
        delta = ((code < 0 ? -code : code) - 1) * f + (int)get(b, rsize) + 1;
        if (code < 0)
            delta = -delta;
    }
    v = pred + delta;
    if (v < -16 * f)
        v += 32 * f;
    else if (v > 16 * f - 1)
        v -= 32 * f;
    return v;
}

static void motion_vectors(Mpeg2 *d, Bits *b, int s, int mtype)
{
    int r;

    if (mtype == MT_FRAME) {
        d->mv[0][s][0] = d->pmv[0][s][0] = mv_component(d, b, d->fcode[s][0], d->pmv[0][s][0]);
        d->mv[0][s][1] = d->pmv[0][s][1] = mv_component(d, b, d->fcode[s][1], d->pmv[0][s][1]);
        d->pmv[1][s][0] = d->pmv[0][s][0];
        d->pmv[1][s][1] = d->pmv[0][s][1];
    } else if (mtype == MT_FIELD) {
        for (r = 0; r < 2; r++) {
            d->sel[r][s] = (int)get1(b);
            d->mv[r][s][0] = d->pmv[r][s][0] = mv_component(d, b, d->fcode[s][0], d->pmv[r][s][0]);
            d->mv[r][s][1] = mv_component(d, b, d->fcode[s][1], d->pmv[r][s][1] >> 1);
            d->pmv[r][s][1] = d->mv[r][s][1] * 2;
        }
    } else {
        int dm;

        d->mv[0][s][0] = mv_component(d, b, d->fcode[s][0], d->pmv[0][s][0]);
        dm = vlc_get(b, &T_dmv);
        d->dmv[0] = dm == -1000 ? 0 : dm;
        d->mv[0][s][1] = mv_component(d, b, d->fcode[s][1], d->pmv[0][s][1] >> 1);
        dm = vlc_get(b, &T_dmv);
        d->dmv[1] = dm == -1000 ? 0 : dm;
        d->pmv[0][s][0] = d->pmv[1][s][0] = d->mv[0][s][0];
        d->pmv[0][s][1] = d->pmv[1][s][1] = d->mv[0][s][1] * 2;
    }
}

/* ---- blocks ---- */

static void idct_put(const int *F, unsigned char *dst, int stride, int add)
{
    double t[64];
    int u, v, x, y;

    for (v = 0; v < 8; v++) {
        const int *row = F + v * 8;
        int nz = 0;

        for (u = 0; u < 8; u++)
            nz |= row[u];
        for (x = 0; x < 8; x++) {
            double s = 0;

            if (nz)
                for (u = 0; u < 8; u++)
                    s += g_idct[x][u] * row[u];
            t[v * 8 + x] = s;
        }
    }
    for (x = 0; x < 8; x++)
        for (y = 0; y < 8; y++) {
            double s = 0;
            int r;

            for (v = 0; v < 8; v++)
                s += g_idct[y][v] * t[v * 8 + x];
            r = (int)floor(s + 0.5);
            if (r < -256)
                r = -256;
            else if (r > 255)
                r = 255;
            if (add)
                r += dst[y * stride + x];
            dst[y * stride + x] = (unsigned char)(r < 0 ? 0 : r > 255 ? 255 : r);
        }
}

/* Reads one block's coefficients and dequantises them. 0 on a bad code. */
static int read_block(Mpeg2 *d, Bits *b, int intra, int cc, int *F)
{
    const unsigned char *scan = d->alt_scan ? g_alternate : g_zigzag;
    const unsigned char *W = intra ? d->intra_q : d->inter_q;
    const VlcTab *T = intra && d->intra_vlc ? &T_b15 : &T_b14;
    int i = -1, sum = 0, first = 1;

    memset(F, 0, 64 * sizeof(int));
    if (intra) {
        int size = vlc_get(b, cc ? &T_dcc : &T_dcl), diff = 0;

        if (size < 0)
            return 0;
        if (size) {
            diff = (int)get(b, size);
            if (!(diff >> (size - 1)))
                diff -= (1 << size) - 1;
        }
        d->dc_pred[cc] += diff;
        F[0] = d->dc_pred[cc] * (8 >> d->dc_prec);
        sum = F[0];
        i = 0;
        first = 0;
    }
    for (;;) {
        int run, level, val, j;

        if (first && peek(b, 1)) {
            skip(b, 1);
            run = 0;
            level = get1(b) ? -1 : 1;
        } else {
            const Vlc *e = &T->t[peek(b, 16)];

            if (!e->len)
                return 0;
            skip(b, e->len);
            if (e->val == DCT_EOB)
                break;
            if (e->val == DCT_ESC) {
                run = (int)get(b, 6);
                level = (int)get(b, 12);
                if (level & 0x800)
                    level -= 0x1000;
                if (level == 0 || level == -2048)
                    return 0;
            } else {
                run = e->val >> 8;
                level = e->val & 0xFF;
                if (get1(b))
                    level = -level;
            }
        }
        first = 0;
        i += run + 1;
        if (i > 63)
            return 0;
        j = scan[i];
        if (intra)
            val = (level * 2 * W[j] * d->qscale) / 32;
        else
            val = ((2 * level + (level > 0 ? 1 : -1)) * W[j] * d->qscale) / 32;
        if (val > 2047)
            val = 2047;
        else if (val < -2048)
            val = -2048;
        F[j] = val;
        sum += val;
    }
    if (!(sum & 1))
        F[63] ^= 1;
    return 1;
}

static void reset_dc(Mpeg2 *d)
{
    d->dc_pred[0] = d->dc_pred[1] = d->dc_pred[2] = 1 << (7 + d->dc_prec);
}

static void set_qscale(Mpeg2 *d, int code)
{
    d->qscale = d->q_type ? g_qscale_nonlinear[code] : code * 2;
}

static void skipped_mb(Mpeg2 *d, int mba)
{
    int mbx = mba % d->mb_w, mby = mba / d->mb_w;

    reset_dc(d);
    if (d->type == 2) {
        memset(d->pmv, 0, sizeof(d->pmv));
        memset(d->mv, 0, sizeof(d->mv));
        predict(d, mbx, mby, MB_FWD, MT_FRAME);
    } else {
        predict(d, mbx, mby, d->prev_dirs, d->prev_mtype);
    }
}

static void decode_mb(Mpeg2 *d, Bits *b, int mba)
{
    int mbx = mba % d->mb_w, mby = mba / d->mb_w;
    const VlcTab *T = d->type == 1 ? &T_mbi : d->type == 2 ? &T_mbp : &T_mbb;
    int type = vlc_get(b, T), mtype = MT_FRAME, dct_field = 0, cbp, i, intra;
    const Frame *c = &d->frame[d->cur];
    int F[64];

    if (type < 0) {
        d->err = 1;
        return;
    }
    if ((type & (MB_FWD | MB_BACK)) && !d->fpfd)
        mtype = (int)get(b, 2);
    if (!d->fpfd && (type & (MB_INTRA | MB_PATTERN)))
        dct_field = (int)get1(b);
    if (type & MB_QUANT)
        set_qscale(d, (int)get(b, 5));
    intra = type & MB_INTRA;
    if (intra) {
        if (d->concealment) {
            motion_vectors(d, b, 0, MT_FRAME);
            skip(b, 1);
        } else {
            memset(d->pmv, 0, sizeof(d->pmv));
        }
    } else {
        reset_dc(d);
        if (type & MB_FWD)
            motion_vectors(d, b, 0, mtype);
        if (type & MB_BACK)
            motion_vectors(d, b, 1, mtype);
        if (d->type == 2 && !(type & MB_FWD)) {
            memset(d->pmv, 0, sizeof(d->pmv));
            memset(d->mv, 0, sizeof(d->mv));
            mtype = MT_FRAME;
            type |= MB_FWD;
        }
    }
    if (d->err)
        return;
    if (intra) {
        cbp = 0x3F;
    } else if (type & MB_PATTERN) {
        cbp = vlc_get(b, &T_cbp);
        if (cbp < 0) {
            d->err = 1;
            return;
        }
    } else {
        cbp = 0;
    }
    if (!intra) {
        predict(d, mbx, mby, type & (MB_FWD | MB_BACK), mtype);
        d->prev_dirs = type & (MB_FWD | MB_BACK);
        d->prev_mtype = mtype;
    }
    for (i = 0; i < 6; i++) {
        unsigned char *dst;
        int stride;

        if (!(cbp & (32 >> i)))
            continue;
        if (!read_block(d, b, intra, i < 4 ? 0 : i - 3, F)) {
            d->err = 1;
            return;
        }
        if (i < 4) {
            stride = d->aw;
            if (dct_field) {
                dst = c->y + (mby * 16 + (i >> 1)) * stride + mbx * 16 + (i & 1) * 8;
                stride *= 2;
            } else {
                dst = c->y + (mby * 16 + (i >> 1) * 8) * stride + mbx * 16 + (i & 1) * 8;
            }
        } else {
            stride = d->aw / 2;
            dst = (i == 4 ? c->cb : c->cr) + mby * 8 * stride + mbx * 8;
        }
        idct_put(F, dst, stride, !intra);
    }
}

static void slice(Mpeg2 *d, const unsigned char *p, int code)
{
    Bits b;
    int mby = code - 1, mba, first = 1;

    if (!d->have_seq || !d->pic_header || d->structure != 3 || mby >= d->mb_h)
        return;
    if (!d->in_picture) {
        int k;

        if (d->type == 3 && d->bwd < 0)
            return;         /* a B picture without its references (an open GOP's start) */
        if (d->type != 1 && d->bwd < 0)
            return;
        for (k = 0; k < 3; k++)
            if (k != d->fwd && k != d->bwd)
                break;
        d->cur = k;
        d->in_picture = 1;
    }
    b.p = p;
    b.bit = 0;
    set_qscale(d, (int)get(&b, 5));
    if (get1(&b)) {
        skip(&b, 8);
        while (get1(&b))
            skip(&b, 8);
    }
    reset_dc(d);
    memset(d->pmv, 0, sizeof(d->pmv));
    d->err = 0;
    mba = mby * d->mb_w - 1;
    for (;;) {
        int inc = 0, v, k;

        for (;;) {
            unsigned e = peek(&b, 11);

            if (e == 0x08) {
                inc += 33;
                skip(&b, 11);
            } else if (e == 0x0F) {
                skip(&b, 11);
            } else {
                break;
            }
        }
        v = vlc_get(&b, &T_mba);
        if (v < 0)
            return;
        inc += v;
        if (first) {
            mba += inc;
            first = 0;
        } else {
            for (k = 1; k < inc && mba + k < d->mb_w * d->mb_h; k++)
                skipped_mb(d, mba + k);
            mba += inc;
        }
        if (mba >= d->mb_w * d->mb_h)
            return;
        decode_mb(d, &b, mba);
        if (d->err)
            return;
        if (peek(&b, 23) == 0)
            return;
    }
}

/* One start code unit: p points at the byte after 00 00 01. */
static void unit(Mpeg2 *d, const unsigned char *p)
{
    Bits b;
    int code = p[0];

    b.p = p + 1;
    b.bit = 0;
    if (code == 0x00)
        picture_header(d, &b);
    else if (code >= 0x01 && code <= 0xAF)
        slice(d, p + 1, code);
    else if (code == 0xB3)
        sequence_header(d, &b);
    else if (code == 0xB5)
        extension(d, &b);
    else if (code == 0xB7)
        drain(d);
}

static size_t find_start(const unsigned char *p, size_t from, size_t len)
{
    size_t i;

    for (i = from; i + 3 <= len; i++)
        if (p[i] == 0 && p[i + 1] == 0 && p[i + 2] == 1)
            return i;
    return (size_t)-1;
}

static void run_units(Mpeg2 *d, int last)
{
    size_t pos = 0;

    for (;;) {
        size_t s = find_start(d->buf, pos, d->len), e;

        if (s == (size_t)-1) {
            pos = d->len > 3 ? d->len - 3 : 0;
            break;
        }
        if (s + 4 > d->len) {
            pos = s;
            break;
        }
        e = find_start(d->buf, s + 4, d->len);
        if (e == (size_t)-1) {
            if (!last) {
                pos = s;
                break;
            }
            e = d->len;
        }
        unit(d, d->buf + s + 3);
        pos = e;
        if (e == d->len)
            break;
    }
    memmove(d->buf, d->buf + pos, d->len - pos);
    d->len -= pos;
}

void mpeg2_push(Mpeg2 *d, const unsigned char *data, size_t size)
{
    if (d->len + size + 16 > d->cap) {
        d->cap = (d->len + size + 16) * 2;
        d->buf = (unsigned char *)realloc(d->buf, d->cap);
    }
    memcpy(d->buf + d->len, data, size);
    d->len += size;
    memset(d->buf + d->len, 0, 16);
    run_units(d, 0);
}

void mpeg2_flush(Mpeg2 *d)
{
    if (d->len) {
        if (d->len + 16 > d->cap) {
            d->cap = d->len + 16;
            d->buf = (unsigned char *)realloc(d->buf, d->cap);
        }
        memset(d->buf + d->len, 0, 16);
        run_units(d, 1);
        d->len = 0;
    }
    drain(d);
}

/* ---- IPU pictures ----
 * What the PS2's IPU decodes with its IDEC command: a flags byte (bits 0-1 DC precision, 2 a
 * dct_type bit per macroblock, 4 alternate scan, 5 intra VLC table, 6 non-linear q scale, 7
 * MPEG-1 blocks), then intra macroblocks one after the other, without slices (address increment
 * "1" before each but the first), quantiser scale code 1 at the start, the default intra matrix
 * (what sceIpuInit loads). */
int mpeg2_ipu_decode(const unsigned char *data, size_t size, int mb_w, int mb_h,
                     unsigned char *y, unsigned char *cb, unsigned char *cr)
{
    Mpeg2 d;
    Bits b;
    unsigned char *copy = (unsigned char *)calloc(size + 16, 1);
    int flags, dtd, n, total = mb_w * mb_h, F[64];

    build_tables();
    memcpy(copy, data, size);
    memset(&d, 0, sizeof(d));
    flags = copy[0];
    d.dc_prec = flags & 3;
    dtd = (flags >> 2) & 1;
    d.alt_scan = (flags >> 4) & 1;
    d.intra_vlc = (flags >> 5) & 1;
    d.q_type = (flags >> 6) & 1;
    memcpy(d.intra_q, g_default_intra, 64);
    set_qscale(&d, 1);
    reset_dc(&d);
    b.p = copy;
    b.bit = 8;
    for (n = 0; n < total && !(flags & 0x80); n++) {
        int mbx = n % mb_w, mby = n / mb_w, type, field = 0, i;

        if (n && vlc_get(&b, &T_mba) != 1)
            break;
        type = vlc_get(&b, &T_mbi);
        if (type < 0)
            break;
        if (dtd)
            field = (int)get1(&b);
        if (type & MB_QUANT)
            set_qscale(&d, (int)get(&b, 5));
        for (i = 0; i < 6; i++) {
            unsigned char *dst;
            int stride;

            if (!read_block(&d, &b, 1, i < 4 ? 0 : i - 3, F))
                break;
            if (i < 4) {
                stride = mb_w * 16;
                if (field) {
                    dst = y + (mby * 16 + (i >> 1)) * stride + mbx * 16 + (i & 1) * 8;
                    stride *= 2;
                } else {
                    dst = y + (mby * 16 + (i >> 1) * 8) * stride + mbx * 16 + (i & 1) * 8;
                }
            } else {
                stride = mb_w * 8;
                dst = (i == 4 ? cb : cr) + mby * 8 * stride + mbx * 8;
            }
            idct_put(F, dst, stride, 0);
        }
        if (i < 6)
            break;
        if (b.bit > (size + 4) * 8)
            break;
    }
    free(copy);
    return n;
}

void mpeg2_to_rgba(const Mpeg2Frame *f, unsigned char *rgba, int stride)
{
    int x, y;

    for (y = 0; y < f->height; y++) {
        const unsigned char *Y = f->y + y * f->y_stride;
        const unsigned char *U = f->cb + (y >> 1) * f->c_stride, *V = f->cr + (y >> 1) * f->c_stride;
        unsigned char *o = rgba + (size_t)y * (size_t)stride;

        for (x = 0; x < f->width; x++) {
            int l = (Y[x] - 16) * 76309, u = U[x >> 1] - 128, v = V[x >> 1] - 128;
            int r = (l + 104597 * v + 32768) >> 16;
            int g = (l - 25675 * u - 53279 * v + 32768) >> 16;
            int bl = (l + 132201 * u + 32768) >> 16;

            o[0] = (unsigned char)(r < 0 ? 0 : r > 255 ? 255 : r);
            o[1] = (unsigned char)(g < 0 ? 0 : g > 255 ? 255 : g);
            o[2] = (unsigned char)(bl < 0 ? 0 : bl > 255 ? 255 : bl);
            o[3] = 0x80;
            o += 4;
        }
    }
}
