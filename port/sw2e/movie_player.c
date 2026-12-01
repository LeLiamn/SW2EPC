/*
 * movie_player.c - the movie player (PSS: MPEG-2 program stream), in place of the one linked in
 * the PS2 executable (0x00107578-0x0010B2xx, which streams the disc, decodes with the IPU and
 * plays the sound on the IOP). Same interface: the game fills the parameter block at 0x00400C78
 * (sizes, frames per picture, callbacks: begin, end, sound header, stop test, frame, vblank) and
 * calls func_00107578 with the movie's first sector and size (movie.c).
 *
 * Per picture, as the original does: the picture goes into the drawing buffer (the one the
 * vblank callback does not show), the frame callback draws over it (subtitles), then after
 * `frames per picture` vblanks the buffer flag at 0x00400CD0 flips and the vblank callback shows
 * it. The stop test runs once per picture (> 0: stop, that value is the result). The sound
 * sub-stream 0xA1 (SShd / SSbd, SPU ADPCM, 48 kHz stereo, 0x20-byte interleave) goes to the
 * platform's audio; the AC-3 sub-stream 0x90 is not played.
 *
 * --opt sw2e.skip_movies=true (or the launcher option qol.skip_intro_movies) plays nothing: each movie
 * ends at once.
 */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "upp.h"
#include "sw2e_mem.h"
#include "upp/media/mpeg2.h"
#include "upp/media/pss.h"

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

int func_00126558(int mode);                           /* sceGsSyncV (ps2_gs.c) */
void sw2e_gs_send(const void *data, size_t qwords);
void sw2e_gs_priv(unsigned int reg, unsigned long long value);

/* the parameter block (movie.c, g_00400C78) */
#define PARAM(off) ((unsigned char *)PS2_PTR(0x00400C78 + (off)))
#define PARAM_U32(off) (*(unsigned int *)PARAM(off))
#define FRAMES_PER_PICTURE (*PARAM(0x1F))
#define CB_BEGIN  0x24
#define CB_END    0x28
#define CB_HEADER 0x2C
#define CB_STOP   0x30
#define CB_FRAME  0x34
#define CB_VBLANK 0x38
#define OPEN_TIME 0x54          /* what func_00107628 / func_00107670 give (ms?) */
#define FIELD     0x58          /* the buffer flag */

/* the movie's double buffer (movie.c, g_00562830): drawing environment i's FRAME register */
#define DRAW_FRAME(i) (*(unsigned long long *)PS2_PTR(0x00562880 + (i) * 0xF0 + 0x10))

#define OUT_W 640
#define OUT_H 512
#define PIXEL_QW (OUT_W * OUT_H / 4)
#define CHUNK_QW 0x7FFF
#define CHUNKS ((PIXEL_QW + CHUNK_QW - 1) / CHUNK_QW)
#define AUDIO_AHEAD 24000       /* frames of sound kept queued in the platform (0.5 s) */

typedef struct {
    Mpeg2 *dec;
    unsigned long long *packet;     /* the GS upload: A+D header, then IMAGE chunks */
    unsigned char *rgba;
    int pictures, result, stopped;
    int full;                       /* whole buffers sent so far (the black bands, once each) */
    /* sound */
    upp_ss_sound ss;                /* the SShd / SSbd sub-stream (upp_media) */
    int sheader, rate;              /* the header given to the game */
    short *pcm;                     /* decoded, not pushed yet (stereo frames) */
    size_t plen, pcap;
} Player;

static void *call(unsigned int off)
{
    unsigned int f = PARAM_U32(off);

    return f ? PS2_FUNC(f) : NULL;
}

/* ---- sound ---- */

static const int g_coef[5][2] = { {0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60} };

static int audio_queued(void)
{
    if (P->size < (uint32_t)(offsetof(upp_platform, audio_queued) + sizeof(void *)) || !P->audio_queued)
        return 0;
    return P->audio_queued();
}

static void pcm_flush(Player *p)
{
    size_t n = p->plen;
    int q = audio_queued();

    if (q >= AUDIO_AHEAD || n == 0)
        return;
    if (n > (size_t)(AUDIO_AHEAD - q))
        n = (size_t)(AUDIO_AHEAD - q);
    P->audio_push(p->pcm, n, p->rate);
    memmove(p->pcm, p->pcm + n * 2, (p->plen - n) * 2 * sizeof(short));
    p->plen -= n;
}

/* upp_ss_push's output: decoded stereo frames, pushed later at the platform's pace. */
static void pcm_out(void *user, const int16_t *stereo, size_t frames)
{
    Player *p = (Player *)user;

    if (p->plen + frames > p->pcap) {
        p->pcap = (p->plen + frames) * 2;
        p->pcm = (short *)realloc(p->pcm, p->pcap * 2 * sizeof(short));
    }
    memcpy(p->pcm + p->plen * 2, stereo, frames * 2 * sizeof(short));
    p->plen += frames;
}

/* The demuxer's sound: sub-streams 0xA0-0xAF are SPU ADPCM (the AC-3 ones, 0x90.., are not
 * played). The game sees the SShd header once it is read, as the original player shows it. */
static void sound_bytes(void *user, int sub, const unsigned char *d, size_t n)
{
    Player *p = (Player *)user;

    if ((sub & 0xF0) != 0xA0 || p->sheader < 0)
        return;
    if (upp_ss_push(&p->ss, d, n, pcm_out, p) < 0) {
        if (!p->sheader)
            P->log(1, "movie: sound not playable (header %08X, %d channels), no sound",
                   p->ss.header[2], p->ss.channels);
        p->sheader = -1;
        return;
    }
    if (p->ss.state == 1 && !p->sheader) {
        void (*on_header)(unsigned int *) = (void (*)(unsigned int *))call(CB_HEADER);
        unsigned int h[8];

        memcpy(h, p->ss.header, sizeof(h));
        if (on_header)
            on_header(h);
        p->rate = p->ss.rate;
        p->sheader = 1;
    }
}

static void video_bytes(void *user, const unsigned char *d, size_t n)
{
    mpeg2_push(((Player *)user)->dec, d, n);
}

/* ---- pictures ---- */

static void picture(void *user, const Mpeg2Frame *f)
{
    Player *p = (Player *)user;
    unsigned char *field = PARAM(FIELD);
    unsigned long long frame = DRAW_FRAME(*field & 1);
    int fbp = (int)(frame & 0x1FF), fbw = (int)((frame >> 16) & 0x3F), h = f->height, w = f->width;
    int y0 = h < OUT_H ? (OUT_H - h) / 2 : 0, i, k, n, top, rows, qw;
    unsigned long long *q = p->packet;
    void (*on_frame)(int) = (void (*)(int))call(CB_FRAME);
    void (*on_vblank)(int) = (void (*)(int))call(CB_VBLANK);
    int (*stop)(void) = (int (*)(void))call(CB_STOP);

    if (p->stopped)
        return;
    if (h > OUT_H)
        h = OUT_H;
    if (w > OUT_W)
        w = OUT_W;
    /* the picture, centred, into the drawing buffer */
    memset(p->rgba, 0, (size_t)OUT_W * OUT_H * 4);
    for (i = 0; i < OUT_W * OUT_H; i++)
        p->rgba[i * 4 + 3] = 0x80;
    {
        Mpeg2Frame c = *f;

        c.width = w;
        c.height = h;
        mpeg2_to_rgba(&c, p->rgba + (size_t)y0 * OUT_W * 4 + (size_t)(OUT_W - w) / 2 * 4, OUT_W * 4);
    }
    q[0] = 4 | (1ull << 60);
    q[1] = 0x0E;
    q[2] = ((unsigned long long)(fbp * 32) << 32) | ((unsigned long long)(fbw ? fbw : OUT_W / 64) << 48);
    q[3] = 0x50;                        /* BITBLTBUF, PSMCT32 */
    /* the first picture of each buffer goes whole (black bands), the others only their rows */
    top = p->full < 2 ? 0 : y0;
    rows = p->full < 2 ? OUT_H : h;
    qw = OUT_W * rows / 4;
    p->full++;
    q[4] = (unsigned long long)top << 48;
    q[5] = 0x51;                        /* TRXPOS */
    q[6] = OUT_W | ((unsigned long long)rows << 32);
    q[7] = 0x52;                        /* TRXREG */
    q[8] = 0;
    q[9] = 0x53;                        /* TRXDIR: host to local */
    q += 10;
    for (k = 0; k < qw; k += n) {
        n = qw - k < CHUNK_QW ? qw - k : CHUNK_QW;
        q[0] = (unsigned long long)n | (k + n == qw ? 0x8000ull : 0) | (2ull << 58);
        q[1] = 0;
        memcpy(q + 2, p->rgba + (size_t)top * OUT_W * 4 + (size_t)k * 16, (size_t)n * 16);
        q += 2 + (size_t)n * 2;
    }
    sw2e_gs_send(p->packet, (size_t)(q - p->packet) / 2);
    if (on_frame)
        on_frame(p->pictures);
    p->pictures++;
    pcm_flush(p);
    /* shown after its vblanks */
    for (k = FRAMES_PER_PICTURE ? FRAMES_PER_PICTURE : 2; k > 0; k--) {
        func_00126558(0);
        pcm_flush(p);
    }
    *field ^= 1;
    if (on_vblank) {
        on_vblank(*field);
        /* the callback writes DISPFB1 / DISPLAY1 itself (one line lower for the other field) */
        sw2e_gs_priv(UPP_GS_DISPFB1, *(unsigned long long *)PS2_PTR(0x12000070));
        sw2e_gs_priv(UPP_GS_DISPLAY1, *(unsigned long long *)PS2_PTR(0x12000080));
    }
    if (stop) {
        int r = stop();

        if (r > 0) {
            p->stopped = 1;
            p->result = r;
        }
    }
}

/* ---- the program stream (demuxed by upp_media) ---- */

static int play(unsigned int lsn, unsigned int size)
{
    enum { READ_SECTORS = 64 };
    Player p;
    upp_pss_sink sink;
    unsigned char *buf = (unsigned char *)malloc(READ_SECTORS * 2048 * 2);
    size_t have = 0;
    unsigned int done = 0;

    memset(&p, 0, sizeof(p));
    p.dec = mpeg2_new(picture, &p);
    p.packet = (unsigned long long *)malloc((10 + CHUNKS * 2 + PIXEL_QW * 2) * sizeof(unsigned long long));
    p.rgba = (unsigned char *)malloc((size_t)OUT_W * OUT_H * 4);
    p.rate = 48000;
    upp_ss_init(&p.ss);
    sink.video = video_bytes;
    sink.audio = sound_bytes;
    sink.user = &p;
    while (done < size && !p.stopped) {
        unsigned int n = (size - done + 2047) / 2048, used;

        if (n > READ_SECTORS)
            n = READ_SECTORS;
        if (!P->disc_read_sectors(lsn + done / 2048, n, buf + have)) {
            P->log(1, "movie: disc read failed at sector %u", lsn + done / 2048);
            break;
        }
        used = n * 2048 < size - done ? n * 2048 : size - done;
        done += used;
        have += used;
        used = (unsigned int)upp_pss_demux(buf, have, done >= size, &sink);
        memmove(buf, buf + used, have - used);
        have -= used;
    }
    if (!p.stopped)
        mpeg2_flush(p.dec);
    while (!p.stopped && p.plen) {      /* the end of the sound */
        pcm_flush(&p);
        if (p.plen)
            func_00126558(0);
    }
    P->log(2, "movie: %d pictures%s", p.pictures, p.stopped ? " (stopped)" : "");
    mpeg2_free(p.dec);
    free(p.packet);
    free(p.rgba);
    upp_ss_free(&p.ss);
    free(p.pcm);
    free(buf);
    return p.result;
}

/* 0x00107578: plays the movie at disc sector `data` (an address on the PS2 side: the sector
 * number), `size` bytes. 0 at the end, the stop test's value when stopped. */
int func_00107578(void *data, unsigned int size, int a, int *b)
{
    void (*begin)(void) = (void (*)(void))call(CB_BEGIN);
    void (*end)(int) = (void (*)(int))call(CB_END);
    int r;

    (void)a;
    (void)b;
    if (P->option_bool("sw2e.skip_movies", P->option_bool("qol.skip_intro_movies", 0)))
        return 0;                       /* debugging: as if each movie had been watched */
    if (begin)
        begin();
    r = play(PS2_ADDR(data), size);
    if (end)
        end(r);
    return r;
}

/* 0x00107628 / 0x00107670: open and close the player's timer, both giving the block's time
 * (0x00400CCC); -1 when already open / not open. */
static int g_open;

int func_00107628(void)
{
    if (g_open)
        return -1;
    g_open = 1;
    return (int)PARAM_U32(OPEN_TIME);
}

int func_00107670(void)
{
    if (!g_open)
        return -1;
    g_open = 0;
    return (int)PARAM_U32(OPEN_TIME);
}
