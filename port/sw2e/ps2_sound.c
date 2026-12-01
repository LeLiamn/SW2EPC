/*
 * ps2_sound.c - the sound driver calls (Sony's sd_call / SIF RPC to the IOP sound driver) for the
 * PC build.
 *
 * On the PS2 the sound runs on the IOP: the game sends commands (voices, volumes, reverb,
 * streams) through these calls. The port will decode the SPU2 ADPCM data and mix it at 48 kHz on
 * the PC (platform->audio_push, UPP milestone 2). Until then every call succeeds and plays
 * nothing: status words read 0 (idle), so the game never waits on them, except the music stream,
 * which reads as playing from its start to its stop.
 * Names after the PS2 addresses; the game's own wrappers are in src/sound_stream.c and
 * src/sound_cmd.c.
 */
#include <stdlib.h>
#include <string.h>
#include "upp.h"
#include "upp/media/stream.h"
#include <pthread.h>
#include <unistd.h>

extern const upp_platform *sw2e_platform;

static void silent(void)
{
    static int said;

    if (!said++)
        sw2e_platform->log(2, "sound: driver calls accepted, nothing played yet");
}

int func_0010D090(int a) { (void)a; silent(); return 0; }                         /* driver start (RPC bind) */
int func_0010D860(int core, void *settings, int a, int b) { (void)core; (void)settings; (void)a; (void)b; return 0; }
void func_0010DA50(int core, void *reverb) { (void)core; (void)reverb; }        /* reverb */
void func_0010C3A0(int core, int a) { (void)core; (void)a; }
void func_0010D5E0(int core, int mode) { (void)core; (void)mode; }
/* The music stream. The game starts it with the LINKDATA.ANS entry's offset (in 0x800-byte
 * units) and stops it; it counts as playing from its start to its stop (scene 0x09 waits for
 * its music before the menu). The music is played by upp_media's ADPCM stream player: each
 * entry has a 0x800-byte header (rate, channels, interleave, frames, loop frame) before its
 * SPU ADPCM data. A thread of its own (not a game thread: it reads the disc, which a vblank
 * callback must not) renders it ahead of the sound output. */
static int stream_playing;
static volatile int music_request = -1;   /* the offset to start (sectors), or -2 to stop */
static upp_adpcm_stream *music;
static uint64_t music_base;
static int music_thread_on;
static uint64_t music_sent, music_t0;   /* frames pushed since the music started, and when */

static size_t music_read(void *user, uint64_t offset, void *to, size_t bytes)
{
    int64_t n;

    (void)user;
    n = sw2e_platform->disc_read_file("LINKDATA.ANS", music_base + 0x800 + offset, to, bytes);
    return n < 0 ? 0 : (size_t)n;
}

static void music_open(uint32_t sector)
{
    uint32_t h[6];
    upp_adpcm_stream_desc d;

    if (music) {
        upp_adpcm_stream_close(music);
        music = 0;
    }
    music_base = (uint64_t)sector * 0x800;
    if (sw2e_platform->disc_read_file("LINKDATA.ANS", music_base, h, sizeof(h)) != (int64_t)sizeof(h)
        || h[0] != 0x800 || h[2] < 1 || h[2] > 2) {
        sw2e_platform->log(1, "music: no stream header at sector %u", sector);
        return;
    }
    memset(&d, 0, sizeof(d));
    d.channels = (int)h[2];
    d.rate = (int)h[1];
    d.interleave = h[3];
    d.frames = h[4];
    d.loop_frame = h[5] < h[4] ? (int64_t)h[5] : -1;
    music = upp_adpcm_stream_open(&d, 48000, music_read, 0);
    if (music)
        upp_adpcm_stream_set_volume(music, 0.7f, 0.7f, 0);
    sw2e_platform->log(2, "music: sector %u, %d Hz, %d channels, %u frames, loop %d: %s", sector,
                       d.rate, d.channels, d.frames, (int)d.loop_frame, music ? "playing" : "refused");
}

/* Every 10 ms: takes the start / stop asked, then keeps about 0.15 s of music queued. */
static void music_pump(void)
{
    int16_t buf[2 * 1024];
    int r = music_request;

    if (r != -1) {
        music_request = -1;
        if (r == -2) {
            if (music)
                upp_adpcm_stream_close(music);
            music = 0;
        } else {
            music_open((uint32_t)r);
        }
        music_sent = 0;
    }
    if (!music) {
        music_sent = 0;
        return;
    }
    {
        uint64_t now = sw2e_platform->ticks_us();

        if (music_sent == 0)
            music_t0 = now;
        /* never ahead of the clock by more than 0.15 s, even when the output takes all */
        while (sw2e_platform->audio_queued() < 7200
               && music_sent < (now - music_t0) * 48 / 1000 + 7200) {
            size_t n = upp_adpcm_stream_render(music, buf, 1024);

            if (n == 0)
                break;
            sw2e_platform->audio_push(buf, n, 48000);
            music_sent += n;
            if (n < 1024)
                break;
        }
    }
}

static void *music_thread(void *arg)
{
    (void)arg;
    for (;;) {
        music_pump();
        usleep(10000);
    }
    return 0;
}

static void music_start(uint32_t sector)
{
    if (sw2e_platform->option_bool("sw2e.music", 1) == 0)
        return;
    if (!music_thread_on) {
        pthread_t th;

        music_thread_on = 1;
        if (pthread_create(&th, 0, music_thread, 0) == 0)
            pthread_detach(th);
    }
    music_request = (int)sector;
}

int func_0010C170(int port)                                                     /* stream stop */
{
    (void)port;
    stream_playing = 0;
    if (music_thread_on)
        music_request = -2;
    return 0;
}
int func_0010C4D0(int port) { (void)port; return 0; }                           /* stream status update */
unsigned int func_0010C538(void) { return stream_playing ? 1u : 0u; }           /* stream status: bit 0 playing */
void func_0010C420(void) {}
void func_0010C478(int port) { (void)port; }
int func_0010C2F8(int port, int volume, int a, int b) { (void)port; (void)volume; (void)a; (void)b; return 0; }   /* volume */
void func_0010BD90(int port) { (void)port; }
int func_0010C060(int port, int a, int b, int c, int volume, int d, int e, int start)
{
    (void)port; (void)a; (void)c; (void)volume; (void)d; (void)e; (void)start;
    stream_playing = 1;
    music_start((uint32_t)b);
    return 0;
}
int func_0010C278(int port, int c) { (void)port; (void)c; return 0; }
int func_0010FA38(int core, unsigned int *voices) { (void)core; (void)voices; return 0; }
int func_0010BDF0(int port, int a, int b, int c) { (void)port; (void)a; (void)b; (void)c; return 0; }
int func_0010BEF0(int port, int a, int b, int c, int d, int e, int f)
{
    (void)port; (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 0;
}

/* ---- the sound command encoders: build the driver's command bytes (kept exact, so the port's
 * own sound player can read the same stream later) ---- */

/* 0x0010DBD0: `width` bits of `v` from bit `shift` */
static unsigned int get_bits(unsigned int v, int shift, int width)
{
    return ((int)v >> shift) & ((1u << width) - 1);
}

/* 0x0010DBE8: puts `width` bits of `v` at bit `shift` of byte `at` of `to` */
static void put_bits(unsigned char *to, int at, int shift, int width, unsigned int v)
{
    unsigned char mask;

    if (shift == 0 && width == 8) {
        to[at] = (unsigned char)v;
        return;
    }
    mask = (unsigned char)((1u << width) - 1);
    to[at] = (unsigned char)((to[at] & ~(mask << shift)) | ((v & mask) << shift));
}

/* 0x0010F648: the channel volume command (0x7n, volume 0-128); its size, or an error */
int func_0010F648(unsigned char *to, unsigned char channel, unsigned int volume)
{
    if (channel >= 0x10)
        return -0x29;
    if (volume >= 0x81)
        return -0x2E;
    to[1] = 0;
    to[0] = 0;
    put_bits(to, 0, 4, 4, 7);
    put_bits(to, 0, 0, 4, channel);
    put_bits(to, 1, 0, 8, get_bits(volume, 0, 8));
    return 2;
}

/* 0x0010F798 / 0x0010F840: two per-channel settings sent to the sound driver at once (channel
 * 0-15, value under 0x80 / 0x31); 0 or an error. Kept for the port's sound player: nothing to
 * send on the PC yet. */
int func_0010F798(int port, unsigned char channel, unsigned int value)
{
    (void)port;
    if (channel >= 0x10)
        return -0x29;
    if (value >= 0x80)
        return -0x28;
    return 0;
}

int func_0010F840(int port, unsigned char channel, unsigned int value)
{
    (void)port;
    if (channel >= 0x10)
        return -0x29;
    if (value >= 0x31)
        return -0x28;
    return 0;
}

/* ---- more of the sound library (sd_call.c and the stream / 3D sound parts) ----
 * Requests to the IOP sound driver: accepted at once. The port's own sound player will act on
 * them later; the encoders below keep the command sizes exact. */

/* 0x00107578 (the movie player), 0x00107628 and 0x00107670: movie_player.c */
int func_0010B268(int id) { (void)id; return 0; }         /* drops a stream request */
int func_0010B6E0(int port, unsigned int source, int offset, unsigned int to, unsigned int count)
{ (void)port; (void)source; (void)offset; (void)to; (void)count; return 1; }   /* disc read into IOP memory */
int func_0010B7B8(int port, unsigned int source, int offset, unsigned int to, unsigned int count)
{ (void)port; (void)source; (void)offset; (void)to; (void)count; return 1; }   /* a read through the driver */
int func_0010BE98(int port) { (void)port; return 0; }     /* driver command 0x93 */

/* 0x0010C570: how full the driver's stream buffer is, in percent (and its size / fill) */
unsigned int func_0010C570(unsigned int *size, int *fill)
{
    if (size)
        *size = 0;
    if (fill)
        *fill = 0;
    return 100;
}

int func_0010DAF8(int port, unsigned int size, const void *data)   /* sends a data block (0x17) */
{
    (void)port; (void)data;
    return size < 0x439 ? 0 : -0x28;
}

/* 0x0010DC40 / 0x0010E018: the two note commands (10 bytes); the exact bit layout comes with the
 * sound player (the bytes are cleared, the size is right). */
int func_0010DC40(unsigned char *to, unsigned char ch, int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    if (ch >= 0x10)
        return -0x29;
    memset(to, 0, 10);
    return 10;
}

int func_0010E018(unsigned char *to, unsigned char ch, int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    if (ch >= 0x10)
        return -0x29;
    memset(to, 0, 10);
    return 10;
}

/* 0x0010F1E8: a 4-byte channel command (0x2n) */
int func_0010F1E8(unsigned char *to, unsigned char ch, unsigned char a, unsigned char b, unsigned int c)
{
    if (ch >= 0x10)
        return -0x29;
    if (a >= 0x0F)
        return -0x2A;
    if (b & 0x80)
        return -0x2B;
    if (c >= 0x800)
        return -0x2D;
    memset(to, 0, 4);
    put_bits(to, 0, 4, 4, 2);
    put_bits(to, 0, 0, 4, ch);
    put_bits(to, 1, 4, 4, a);
    put_bits(to, 1, 0, 4, get_bits(b, 3, 4));
    put_bits(to, 2, 5, 3, get_bits(b, 0, 3));
    put_bits(to, 2, 0, 5, get_bits(c, 6, 5));
    put_bits(to, 3, 2, 6, get_bits(c, 0, 6));
    return 4;
}

/* 0x0010F5A8: a 2-byte channel command (0x6n) */
int func_0010F5A8(unsigned char *to, unsigned char ch, unsigned char v)
{
    if (ch >= 0x10)
        return -0x29;
    if (v >= 0x10)
        return -0x2A;
    to[1] = 0;
    to[0] = 0;
    put_bits(to, 0, 4, 4, 6);
    put_bits(to, 0, 0, 4, ch);
    put_bits(to, 1, 4, 4, v);
    return 2;
}

/* 0x0010F6F8: the 1-byte command 0x80 */
int func_0010F6F8(unsigned char *to)
{
    to[0] = 0;
    put_bits(to, 0, 4, 4, 8);
    return 1;
}

int func_001101B8(int port, unsigned char ch, unsigned char v)     /* a channel setting (sent at once) */
{
    (void)port;
    if (ch >= 0x10)
        return -0x29;
    if (v >= 0x0F)
        return -0x2A;
    return 0;
}

/* the stream player's requests (0x00113560-0x00113D70) */
int func_00113560(int port, unsigned int n) { (void)port; return n < 4 ? 0 : -0x33; }
int func_001136E0(int port) { (void)port; return 0; }
int func_00113760(int port, unsigned int n) { (void)port; return n < 4 ? 0 : -0x33; }
int func_00113810(int port, unsigned int n, int a, int b, int c, int d)
{ (void)port; (void)a; (void)b; (void)c; (void)d; return n < 4 ? 0 : -0x33; }
int func_00113940(int port, unsigned int n, int a, unsigned int b, unsigned int c, unsigned int d,
                  unsigned int e, unsigned int f, int g, int h)
{ (void)port; (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h; return n < 4 ? 0 : -0x33; }
int func_00113B88(int port, unsigned int n, int a, int b, int c, unsigned int d, unsigned int e, int f)
{ (void)port; (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; return n < 4 ? 0 : -0x33; }
int func_00113D70(int port, int n) { (void)port; return (unsigned int)(n - 1) < 4 ? 0 : -0x33; }

/* 0x00114240 / 0x00114410 / 0x00114890: default 3D sound parameters */
static void put_words(void *to, int at, const unsigned int *v, int n)
{
    memcpy((unsigned char *)to + at, v, (size_t)n * 4);
}

void func_00114240(void *p)
{
    static const unsigned int v[20] = {
        0, 0, 0, 0x3F800000, 0, 0, 0x3F800000, 0, 0, 0xBF800000, 0, 0, 0, 0, 0, 0,
        0x3F800000, 0x3F800000, 0x3F800000, 0x43AA0000,
    };
    put_words(p, 0x40, v, 20);
}

void func_00114410(void *p)
{
    static const unsigned int v[18] = {
        0, 0, 0, 0x3F800000, 0, 0, 0, 0, 0x3F800000, 0x4E6E6B28, 0x3F800000, 0x3F800000,
        0x3F800000, 0x3F3504F3, 0x3F3504F3, 0x3F800000, 0, 0,
    };
    put_words(p, 0, v, 18);
}

void func_00114890(void *p)
{
    static const unsigned int v[11] = { 0, 0, 0, 0, 0, 0x1000, 0x3F3504F3, 0x3F3504F3, 0x1000, 0, 0 };
    put_words(p, 0, v, 11);
}

#include <stdio.h>

/* save states (save_state.c): the music playing starts again from its beginning */
void sw2e_st_raw(FILE *f, int save, void *p, size_t n);
void sw2e_sound_state(FILE *f, int save)
{
    int playing = stream_playing, on = music != 0;
    unsigned int sector = (unsigned int)(music_base / 0x800);

    sw2e_st_raw(f, save, &playing, sizeof(playing));
    sw2e_st_raw(f, save, &on, sizeof(on));
    sw2e_st_raw(f, save, &sector, sizeof(sector));
    if (!save) {
        stream_playing = playing;
        if (on)
            music_start(sector);
    }
}
