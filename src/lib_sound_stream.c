/*
 * lib_sound_stream.c - the EE client of the IOP sound stream driver: command packets packed bit by
 * bit (voice start / move / stop, two-channel starts, stream areas) and the SIF RPC calls of the
 * stream client (start, pair start, stop, pause / resume, status, channel modes, raw commands).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * Every call checks its arguments first and answers a negative error code: -0x29..-0x2F (bad
 * field of a 14-byte packet), -0x32 (channel beyond the open channel count), -0x33 (bad
 * argument), -0x35 (client not opened), -0x36 (no stream area known for the channel), -0x39
 * (start beyond the stream area). Positions are signed 14-bit values (-0x3FFE..0x3FFE?) packed
 * as a sign bit + magnitude. The RPC calls lock the client semaphore (func_0010CFC8: wait when
 * mode & 1, else poll), wait for the previous call (func_00113EE8), fill the shared buffer
 * 0x004011C0 and call the IOP (func_00113E38(mode, command)).
 */

#define SW2E_FILE_LIB_SOUND_STREAM_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Start parameters of one stream channel (func_00111A88), 0x28 bytes. */
typedef struct {
    u32 area0;          /* 0x00, 0 = keep the channel's last value (table 0x00560F20 +0) */
    u32 area1;          /* 0x04, (+4) */
    u32 area2;          /* 0x08, (+8), limit of start in mode 2? */
    u32 area3;          /* 0x0C, (+0xC), limit of start in mode 1? */
    u32 start;          /* 0x10, must be >= 0 as an int */
    int length;         /* 0x14, > 0 */
    u8 mode;            /* 0x18, 1 or 2 */
    u8 pad19[3];
    int x;              /* 0x1C, signed 14-bit (pan / position?) */
    int y;              /* 0x20, signed 14-bit */
    u8 flag;            /* 0x24, 0 or 1 (loop?) */
    u8 pad25[3];
} StreamStart;

/* A copy run when an RPC call ends (func_00112388). */
typedef struct {
    void *src;          /* 0x00 */
    void *dst;          /* 0x04, 0 = nothing pending */
    int size;           /* 0x08 */
} StreamCopy;

extern int g_0045CC48;              /* (small data) client semaphore */
extern int g_0045CC4C;              /* (small data) 1 = client opened, -1 = closed */
extern int g_0045CC50;              /* (small data) number of open channels (1..4) */
extern char g_0045CC54;             /* (small data) 1 = stream paused (func_00113440) */
extern StreamCopy g_00401180;
extern int g_004011C0[0x80];        /* RPC send / receive buffer (0x200 bytes) */
extern u32 g_00560F20[4][4];        /* last stream area of each channel */

int SignalSema(int sema);           /* syscall 0x42 */
int DeleteSema(int sema);           /* syscall 0x41 */

int func_0010CFC8(int sema, int mode);                      /* lock: wait (mode & 1) or poll */
void func_0010DBE8(u8 *buf, int index, int shift, int bits, u32 value);   /* sets a bit field */
u32 func_0010DBD0(int value, int shift, int bits);          /* (value >> shift) & mask(bits) */
int func_00113E38(int mode, int command);                   /* SIF RPC call of the client */
int func_00113EE8(int mode);                                /* waits for / polls the last call */
u32 func_001141C8(int value, int shift, int bits);          /* (value >> shift) & mask(bits) */
void func_001141E0(u8 *buf, int index, int shift, int bits, u32 value);   /* sets a bit field */
void *func_0011EB80(void *to, const void *from, int n);     /* memcpy */
void *func_0011ED38(void *p, int c, int n);                 /* memset */

#define CLIENT_SEMA     g_0045CC48
#define CLIENT_STATE    g_0045CC4C
#define CHANNELS        g_0045CC50
#define RPC             g_004011C0

/* A signed 14-bit value (sign + magnitude) is valid when -0x3FFF < v < 0x3FFF. */
#define POS_OK(v)       ((u32)((v) + 0x3FFF) < 0x7FFF)

/* Bit field writers of the two packet families. */
#define PUTA(i, sh, n, v)   func_0010DBE8(buf, (i), (sh), (n), (v))
#define GETA(v, sh, n)      func_0010DBD0((v), (sh), (n))
#define PUT(i, sh, n, v)    func_001141E0(buf, (i), (sh), (n), (v))
#define GET(v, sh, n)       func_001141C8((v), (sh), (n))

int func_00112170(void);
void func_00112388(void);

/* Stores a 32-bit value at an unaligned packet address (little endian). */
static void put32(u8 *p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

/* 0x001110E0, 0x4F8 bytes. Builds the 14-byte "voice start" packet (command 0xB) of the library at
   0x0010Dxxx: voice, priority?, volume (7 bits), 11-bit sound number, four signed 14-bit positions
   and a pitch (0x800..0x2000, or 0xB50..0x14B0 with bit 0x4000 set). Returns 14 or an error. */
int func_001110E0(u8 *buf, u8 voice, u8 b, u8 volume, u32 sound, int x0, int y0, int x1, int y1,
                  u32 pitch)
{
    int i;

    if (voice >= 0x10) return -0x29;
    if (b >= 0xF) return -0x2A;
    if (volume & 0x80) return -0x2B;
    if (sound >= 0x800) return -0x2D;
    if (!POS_OK(x0)) return -0x2E;
    if (!POS_OK(y0) || !POS_OK(x1) || !POS_OK(y1)) return -0x2E;
    if ((pitch & 0x4000) == 0) {
        if ((pitch & ~0x4000) - 0x800 > 0x1800) return -0x2F;
    } else {
        if ((pitch & ~0x4000) - 0xB50 > 0x960) return -0x2F;
    }

    for (i = 13; i >= 0; i--)
        buf[i] = 0;

    PUTA(0, 4, 4, 0xB);
    PUTA(0, 0, 4, voice);
    PUTA(1, 4, 4, b);
    PUTA(1, 0, 4, GETA(volume, 3, 4));
    PUTA(2, 5, 3, GETA(volume, 0, 3));
    PUTA(2, 0, 5, GETA(sound, 6, 5));
    PUTA(3, 2, 6, GETA(sound, 0, 6));
    if (x0 < 0) {
        x0 = -x0;
        PUTA(3, 1, 1, 1);
    }
    PUTA(3, 0, 1, GETA(x0, 13, 1));
    PUTA(4, 0, 8, GETA(x0, 5, 8));
    PUTA(5, 3, 5, GETA(x0, 0, 5));
    if (y0 < 0) {
        y0 = -y0;
        PUTA(5, 2, 1, 1);
    }
    PUTA(5, 0, 2, GETA(y0, 12, 2));
    PUTA(6, 0, 8, GETA(y0, 4, 8));
    PUTA(7, 4, 4, GETA(y0, 0, 4));
    PUTA(7, 0, 4, GETA(pitch, 11, 4));
    PUTA(8, 0, 8, GETA(pitch, 3, 8));
    PUTA(9, 5, 3, GETA(pitch, 0, 3));
    if (x1 < 0) {
        x1 = -x1;
        PUTA(10, 6, 1, 1);
    }
    PUTA(10, 0, 6, GETA(x1, 8, 6));
    PUTA(11, 0, 8, GETA(x1, 0, 8));
    if (y1 < 0) {
        y1 = -y1;
        PUTA(12, 6, 1, 1);
    }
    PUTA(12, 0, 6, GETA(y1, 8, 6));
    PUTA(13, 0, 8, GETA(y1, 0, 8));
    return 14;
}

/* 0x001115D8, 0x4B0 bytes. Same packet as func_001110E0 without a pitch: the pitch field gets
   0x7FFF and bit 4 of byte 9 is set (default pitch?). Returns 14 or an error. */
int func_001115D8(u8 *buf, u8 voice, u8 b, u8 volume, u32 sound, int x0, int y0, int x1, int y1)
{
    int i;

    if (voice >= 0x10) return -0x29;
    if (b >= 0xF) return -0x2A;
    if (volume & 0x80) return -0x2B;
    if (sound >= 0x800) return -0x2D;
    if (!POS_OK(x0)) return -0x2E;
    if (!POS_OK(y0) || !POS_OK(x1) || !POS_OK(y1)) return -0x2E;

    for (i = 13; i >= 0; i--)
        buf[i] = 0;

    PUTA(0, 4, 4, 0xB);
    PUTA(0, 0, 4, voice);
    PUTA(1, 4, 4, b);
    PUTA(1, 0, 4, GETA(volume, 3, 4));
    PUTA(2, 5, 3, GETA(volume, 0, 3));
    PUTA(2, 0, 5, GETA(sound, 6, 5));
    PUTA(3, 2, 6, GETA(sound, 0, 6));
    if (x0 < 0) {
        x0 = -x0;
        PUTA(3, 1, 1, 1);
    }
    PUTA(3, 0, 1, GETA(x0, 13, 1));
    PUTA(4, 0, 8, GETA(x0, 5, 8));
    PUTA(5, 3, 5, GETA(x0, 0, 5));
    if (y0 < 0) {
        y0 = -y0;
        PUTA(5, 2, 1, 1);
    }
    PUTA(5, 0, 2, GETA(y0, 12, 2));
    PUTA(6, 0, 8, GETA(y0, 4, 8));
    PUTA(7, 4, 4, GETA(y0, 0, 4));
    PUTA(9, 4, 1, 1);
    PUTA(7, 0, 4, GETA(0x7FFF, 11, 4));
    PUTA(8, 0, 8, GETA(0x7FFF, 3, 8));
    PUTA(9, 5, 3, GETA(0x7FFF, 0, 3));
    if (x1 < 0) {
        x1 = -x1;
        PUTA(10, 6, 1, 1);
    }
    PUTA(10, 0, 6, GETA(x1, 8, 6));
    PUTA(11, 0, 8, GETA(x1, 0, 8));
    if (y1 < 0) {
        y1 = -y1;
        PUTA(12, 6, 1, 1);
    }
    PUTA(12, 0, 6, GETA(y1, 8, 6));
    PUTA(13, 0, 8, GETA(y1, 0, 8));
    return 14;
}

/* Fills the four area words of a channel: a zero word takes the channel's last value (error
   -0x36 if that is zero too), a non-zero word becomes the channel's new value. */
static int take_area(u32 ch, u32 *a0, u32 *a1, u32 *a2, u32 *a3)
{
    u32 *t = g_00560F20[ch];

    if (*a0 == 0) {
        *a0 = t[0];
        if (*a0 == 0) return -0x36;
    } else {
        t[0] = *a0;
    }
    if (*a1 == 0) {
        *a1 = t[1];
        if (*a1 == 0) return -0x36;
    } else {
        t[1] = *a1;
    }
    if (*a2 == 0) {
        *a2 = t[2];
        if (*a2 == 0) return -0x36;
    } else {
        t[2] = *a2;
    }
    if (*a3 == 0) {
        *a3 = t[3];
        if (*a3 == 0) return -0x36;
    } else {
        t[3] = *a3;
    }
    return 0;
}

/* 0x00111A88, 0x458 bytes. Starts two stream channels together (RPC 0x12): ch0 with the
   parameters at p0, ch1 with those at p1 (both checked like func_00111EF0, zero area words taken
   from the channel's last values). Returns the RPC result or an error. */
int func_00111A88(int mode, u32 ch0, StreamStart *p0, u32 ch1, StreamStart *p1)
{
    StreamStart s[2];
    u32 chs[2];
    int k;
    int r;

    s[0] = *p0;
    s[1] = *p1;
    chs[0] = ch0;
    chs[1] = ch1;

    for (k = 0; k < 2; k++) {
        StreamStart *q = &s[k];
        u32 ch = chs[k];

        if (CLIENT_STATE != 1) return -0x35;
        if (ch > 3) return -0x33;
        if ((int)ch > CHANNELS - 1) return -0x32;
        if ((int)q->start < 0) return -0x33;
        if (q->length < 1) return -0x33;
        if ((u8)(q->mode - 1) > 1) return -0x33;
        if (!POS_OK(q->x)) return -0x33;
        if (!POS_OK(q->y)) return -0x33;
        if (q->flag > 1) return -0x33;
        r = take_area(ch, &q->area0, &q->area1, &q->area2, &q->area3);
        if (r != 0) return r;
        if (q->mode == 2 && q->area2 < q->start) return -0x39;
        if (q->mode == 1 && q->area3 < q->start) return -0x39;
    }

    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        RPC[0] = ch0;
        RPC[1] = g_00560F20[ch0][1];
        RPC[2] = g_00560F20[ch0][0];
        RPC[3] = g_00560F20[ch0][3];
        RPC[4] = g_00560F20[ch0][2];
        RPC[5] = s[0].start;
        RPC[6] = s[0].length;
        RPC[7] = s[0].mode;
        RPC[8] = s[0].x;
        RPC[9] = s[0].y;
        RPC[10] = (signed char)s[0].flag;
        RPC[11] = ch1;
        RPC[12] = g_00560F20[ch1][1];
        RPC[13] = g_00560F20[ch1][0];
        RPC[14] = g_00560F20[ch1][3];
        RPC[15] = g_00560F20[ch1][2];
        RPC[16] = s[1].start;
        RPC[17] = s[1].length;
        RPC[18] = s[1].mode;
        RPC[19] = s[1].x;
        RPC[20] = s[1].y;
        RPC[21] = (signed char)s[1].flag;
        r = func_00113E38(mode, 0x12);
    }
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x00111EF0, 0x27C bytes. Starts one stream channel (RPC 0x11): stream area words (zero = the
   channel's last value), start, length, mode 1/2, two signed 14-bit values and a 0/1 flag.
   Returns the RPC result or an error. */
int func_00111EF0(int mode, u32 ch, u32 area0, u32 area1, u32 area2, u32 area3, u32 start,
                  int length, u8 smode, int x, int y, u8 flag)
{
    int r;

    if (CLIENT_STATE != 1) return -0x35;
    if (ch >= 4) return -0x33;
    if ((int)ch > CHANNELS - 1) return -0x32;
    if ((int)start < 0) return -0x33;
    if (length <= 0 || (u8)(smode - 1) >= 2 || !POS_OK(x) || !POS_OK(y) || flag >= 2)
        return -0x33;
    r = take_area(ch, &area0, &area1, &area2, &area3);
    if (r != 0) return r;
    if (smode == 2 && area2 < start) return -0x39;
    if (smode == 1 && area3 < start) return -0x39;

    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        RPC[0] = ch;
        RPC[1] = area1;
        RPC[2] = area0;
        RPC[3] = area3;
        RPC[4] = area2;
        RPC[5] = start;
        RPC[6] = length;
        RPC[7] = smode;
        RPC[8] = x;
        RPC[9] = y;
        RPC[10] = (signed char)flag;
        r = func_00113E38(mode, 0x11);
    }
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x00112170, 0x40 bytes. Closes the client: waits for the semaphore and the last call, deletes
   the semaphore and marks the client closed. Returns 0. */
int func_00112170(void)
{
    func_0010CFC8(CLIENT_SEMA, 1);
    func_00113EE8(1);
    DeleteSema(CLIENT_SEMA);
    CLIENT_STATE = -1;
    CLIENT_SEMA = -1;
    return 0;
}

/* 0x001121B0, 0x1D4 bytes. Moves two channels at once (RPC 9): for each, two signed 14-bit
   values, a 0/1 flag and a mode 1/2. Returns the RPC result or an error. */
int func_001121B0(int mode, u32 ch0, int x0, int y0, u8 flag0, signed char m0, u32 ch1, int x1,
                  int y1, u8 flag1, signed char m1)
{
    int r;

    if (ch0 >= 4 || ch1 >= 4 || !POS_OK(x0) || !POS_OK(x1) || !POS_OK(y0) || !POS_OK(y1)
        || flag0 >= 2 || flag1 >= 2 || (u32)(m0 - 1) >= 2 || (u32)(m1 - 1) >= 2)
        return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch0 > CHANNELS - 1 || (int)ch1 > CHANNELS - 1) return -0x32;

    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        RPC[0] = ch0;
        RPC[1] = x0;
        RPC[2] = y0;
        RPC[3] = (signed char)flag0;
        RPC[4] = m0;
        RPC[5] = ch1;
        RPC[6] = x1;
        RPC[7] = y1;
        RPC[8] = (signed char)flag1;
        RPC[9] = m1;
        r = func_00113E38(mode, 9);
    }
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x00112388, 0x40 bytes. End-of-call callback of the RPC client (passed by func_00113E38 when a
   copy is pending): copies the received data and clears the pending copy. */
void func_00112388(void)
{
    if (g_00401180.dst != 0) {
        func_0011EB80(g_00401180.dst, g_00401180.src, g_00401180.size);
        g_00401180.dst = 0;
    }
}

/* 0x001123C8, 0x1A0 bytes. Builds the 18-byte "stream area" packet (command 7): channel, a 0/1
   value, a 6-bit value below 0x18 and four words (the second > 0x500F, the fourth > 0xFFF), and
   remembers the words as the channel's stream area. Returns 18 or an error. */
int func_001123C8(u8 *buf, u32 ch, u32 a, u32 b, u32 area0, u32 area1, u32 area2, u32 area3)
{
    if (ch >= 4 || a >= 2 || b >= 0x18 || area1 < 0x5010) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;
    if (area3 < 0x1000) return -0x33;

    func_0011ED38(buf, 0, 0x12);
    PUT(0, 4, 4, 7);
    PUT(0, 2, 2, ch);
    PUT(0, 0, 2, a);
    PUT(1, 2, 6, b);
    put32(buf + 2, area0);
    put32(buf + 6, area1);
    put32(buf + 10, area2);
    put32(buf + 14, area3);
    g_00560F20[ch][1] = area1;
    g_00560F20[ch][0] = area0;
    g_00560F20[ch][2] = area2;
    g_00560F20[ch][3] = area3;
    return 0x12;
}

/* 0x00112568, 0x1B0 bytes. Builds the 9-byte "stream start" packet (command 8): channel, mode
   1/2, start and length (start checked against the channel's stream area). The third argument
   is not used; a, b, c only have to be >= 0 and flag must not be 1. Returns 9 or an error. */
int func_00112568(u8 *buf, u32 ch, int unused, int a, int b, int c, int start, int length,
                  u8 smode, u8 flag)
{
    (void)unused;

    if (ch >= 4 || a < 0 || b < 0 || c < 0 || start < 0 || length <= 0) return -0x33;
    if ((int)ch > CHANNELS - 1) return -0x32;
    if (flag == 1) return -0x33;
    if ((u8)(smode - 1) >= 2) return -0x33;
    if (smode == 2 && g_00560F20[ch][0] == 0) return -0x32;
    if (CLIENT_STATE != 1) return -0x35;
    if (smode == 2 && (int)g_00560F20[ch][2] < start) return -0x39;
    if (smode == 1 && (int)g_00560F20[ch][3] < start) return -0x39;

    func_0011ED38(buf, 0, 9);
    PUT(0, 4, 4, 8);
    PUT(0, 2, 2, ch);
    PUT(0, 0, 2, smode);
    put32(buf + 1, start);
    put32(buf + 5, length);
    return 9;
}

/* 0x00112718, 0x29C bytes. Builds the 5-byte "move" packet (command 1): channel, two signed
   14-bit values, a 0/1 flag and a mode 1/2. Returns 5 or an error. */
int func_00112718(u8 *buf, u32 ch, int x, int y, u8 flag, signed char m)
{
    if (ch >= 4 || !POS_OK(x) || !POS_OK(y) || flag >= 2 || (u32)(m - 1) >= 2) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;

    func_0011ED38(buf, 0, 5);
    PUT(0, 4, 4, 1);
    PUT(0, 2, 2, ch);
    if (x < 0) {
        x = -x;
        PUT(0, 1, 1, 1);
    }
    PUT(0, 0, 1, GET(x, 13, 1));
    PUT(1, 0, 8, GET(x, 5, 9));
    PUT(2, 3, 5, GET(x, 0, 5));
    if (y < 0) {
        y = -y;
        PUT(2, 2, 1, 1);
    }
    PUT(2, 0, 2, GET(y, 12, 2));
    PUT(3, 0, 8, GET(y, 4, 8));
    PUT(4, 4, 4, GET(y, 0, 4));
    PUT(4, 3, 1, GET(flag, 0, 1));
    PUT(4, 1, 2, GET(m, 0, 2));
    return 5;
}

/* 0x001129B8, 0x4AC bytes. Builds the 10-byte "move two channels" packet (command 9): for each
   channel two signed 14-bit values, a 0/1 flag and a mode 1/2. Returns 10 or an error. */
int func_001129B8(u8 *buf, u32 ch0, int x0, int y0, u8 flag0, signed char m0, u32 ch1, int x1,
                  int y1, u8 flag1, signed char m1)
{
    if (ch0 >= 4 || ch1 >= 4 || !POS_OK(x0) || !POS_OK(x1) || !POS_OK(y0) || !POS_OK(y1)
        || flag0 >= 2 || flag1 >= 2 || (u32)(m0 - 1) >= 2 || (u32)(m1 - 1) >= 2)
        return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch0 > CHANNELS - 1 || (int)ch1 > CHANNELS - 1) return -0x32;

    func_0011ED38(buf, 0, 10);
    PUT(0, 4, 4, 9);
    PUT(0, 2, 2, ch0);
    if (x0 < 0) {
        x0 = -x0;
        PUT(0, 1, 1, 1);
    }
    PUT(0, 0, 1, GET(x0, 13, 1));
    PUT(1, 0, 8, GET(x0, 5, 9));
    PUT(2, 3, 5, GET(x0, 0, 5));
    if (y0 < 0) {
        y0 = -y0;
        PUT(2, 2, 1, 1);
    }
    PUT(2, 0, 2, GET(y0, 12, 2));
    PUT(3, 0, 8, GET(y0, 4, 8));
    PUT(4, 4, 4, GET(y0, 0, 4));
    PUT(4, 3, 1, GET(flag0, 0, 1));
    PUT(4, 1, 2, GET(m0, 0, 2));
    PUT(5, 6, 2, ch1);
    if (x1 < 0) {
        x1 = -x1;
        PUT(5, 5, 1, 1);
    }
    PUT(5, 0, 5, GET(x1, 9, 5));
    PUT(6, 0, 8, GET(x1, 1, 8));
    PUT(7, 7, 1, GET(x1, 0, 1));
    if (y1 < 0) {
        y1 = -y1;
        PUT(7, 6, 1, 1);
    }
    PUT(7, 0, 6, GET(y1, 8, 6));
    PUT(8, 0, 8, GET(y1, 0, 8));
    PUT(9, 7, 1, GET(flag1, 0, 1));
    PUT(9, 5, 2, GET(m1, 0, 2));
    return 10;
}

/* 0x00112E68, 0x90 bytes. Builds the 1-byte "stop" packet (command 2) of a channel. Returns 1 or
   an error. */
int func_00112E68(u8 *buf, u32 ch)
{
    if (ch >= 4) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;

    buf[0] = 0;
    PUT(0, 4, 4, 2);
    PUT(0, 2, 2, ch);
    return 1;
}

/* 0x00112EF8, 0x20C bytes. Builds the 5-byte command 3 packet: channel and two signed 14-bit
   values (a move without flag and mode?). Returns 5 or an error. */
int func_00112EF8(u8 *buf, u32 ch, int x, int y)
{
    if (ch >= 4 || !POS_OK(x) || !POS_OK(y)) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;

    func_0011ED38(buf, 0, 5);
    PUT(0, 4, 4, 3);
    PUT(0, 2, 2, ch);
    if (x < 0) {
        x = -x;
        PUT(0, 1, 1, 1);
    }
    PUT(0, 0, 1, GET(x, 13, 1));
    PUT(1, 0, 8, GET(x, 5, 9));
    PUT(2, 3, 5, GET(x, 0, 5));
    if (y < 0) {
        y = -y;
        PUT(2, 2, 1, 1);
    }
    PUT(2, 0, 2, GET(y, 12, 2));
    PUT(3, 0, 8, GET(y, 4, 8));
    PUT(4, 4, 4, GET(y, 0, 4));
    return 5;
}

/* 0x00113108, 0x90 bytes. Builds the 1-byte command 4 packet of a channel. Unlike the others it
   answers 0 (not an error) when the channel is not open or the client is closed. */
int func_00113108(u8 *buf, u32 ch)
{
    if (ch >= 4) return -0x33;
    if ((int)ch > CHANNELS - 1) return 0;
    if (CLIENT_STATE != 1) return 0;

    buf[0] = 0;
    PUT(0, 4, 4, 4);
    PUT(0, 2, 2, ch);
    return 1;
}

/* 0x00113198, 0x90 bytes. Builds the 1-byte command 5 packet of a channel. Returns 1 or an
   error. */
int func_00113198(u8 *buf, u32 ch)
{
    if (ch >= 4) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;

    buf[0] = 0;
    PUT(0, 4, 4, 5);
    PUT(0, 2, 2, ch);
    return 1;
}

/* 0x00113228, 0x44 bytes. Builds the 1-byte command 6 packet (all channels). Returns 1 or -0x35. */
int func_00113228(u8 *buf)
{
    if (CLIENT_STATE != 1) return -0x35;

    buf[0] = 0;
    PUT(0, 4, 4, 6);
    return 1;
}

/* 0x00113270, 0x16C bytes. Sends a raw command block (RPC 0xF): the buffer gets the size and a
   copy of src, and the whole 0x200-byte answer is copied to dst. Returns the RPC result. */
int func_00113270(int mode, u32 size, const void *src, void *dst)
{
    int r;
    u32 *from;
    u32 *to;

    if (CLIENT_STATE != 1) return -0x35;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        func_0011ED38(RPC, 0, 0x200);
        RPC[0] = size;
        func_0011EB80(&RPC[1], src, size);
        r = func_00113E38(mode, 0xF);
        /* the original has an aligned and an unaligned copy loop (8 bytes at a time) */
        from = (u32 *)RPC;
        to = (u32 *)dst;
        while (from != (u32 *)&RPC[0x80]) {
            to[0] = from[0];
            to[1] = from[1];
            to[2] = from[2];
            to[3] = from[3];
            to[4] = from[4];
            to[5] = from[5];
            to[6] = from[6];
            to[7] = from[7];
            from += 8;
            to += 8;
        }
    }
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x001133E0, 0x5C bytes. Reads the first word of the RPC buffer (result of the last call) once
   the client is free; waits for the last call only when (mode & 3) == 1. Returns that word or
   the lock / wait error. */
int func_001133E0(int mode)
{
    int r;

    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8((mode & 3) == 1);
    if (r == 0)
        r = RPC[0];
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x00113440, 0x90 bytes. Pauses the streams (RPC 0xD) unless already paused. Returns the RPC
   result, or 0 when the client is closed or already paused. */
int func_00113440(int mode)
{
    int r;

    if (CLIENT_STATE != 1)
        return 0;
    if (g_0045CC54 != 0)
        return 0;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0)
        r = func_00113E38(mode, 0xD);
    SignalSema(CLIENT_SEMA);
    g_0045CC54 = 1;
    return r;
}

/* 0x001134D0, 0x8C bytes. Resumes paused streams (RPC 0xE). Returns the RPC result, or 0 when the
   client is closed or not paused. */
int func_001134D0(int mode)
{
    int r;

    if (CLIENT_STATE != 1)
        return 0;
    if (g_0045CC54 != 1)
        return 0;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0)
        r = func_00113E38(mode, 0xE);
    SignalSema(CLIENT_SEMA);
    g_0045CC54 = 0;
    return r;
}

/* 0x00113560, 0x0A4 bytes. Asks a channel's status (RPC 4) and returns the answer masked with
   0xF0F; 0 when the channel is not open or the client is closed, -0x33 for a bad channel. */
int func_00113560(int mode, u32 ch)
{
    int r;

    if (ch >= 4) return -0x33;
    if ((int)ch > CHANNELS - 1) return 0;
    if (CLIENT_STATE != 1) return 0;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    if (func_00113EE8(mode) == 0) {
        RPC[0] = ch;
        func_00113E38(mode, 4);
    }
    SignalSema(CLIENT_SEMA);
    return RPC[0] & 0xF0F;
}

/* 0x00113608, 0x0D4 bytes. Sets a channel's mode 1 or 2 (RPC 0xC). Returns the RPC result or an
   error. */
int func_00113608(int mode, u32 ch, signed char m)
{
    int r;

    if (ch >= 4 || (u32)(m - 1) >= 2) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        RPC[0] = ch;
        RPC[1] = m;
        r = func_00113E38(mode, 0xC);
    }
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x001136E0, 0x7C bytes. Stops all channels (RPC 6). Returns the RPC result or -0x35. */
int func_001136E0(int mode)
{
    int r;

    if (CLIENT_STATE != 1) return -0x35;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0)
        r = func_00113E38(mode, 6);
    SignalSema(CLIENT_SEMA);
    return r;
}

/* 0x00113760, 0x0AC bytes. Stops one channel (RPC 2). Returns the RPC result or an error. */
int func_00113760(int mode, u32 ch)
{
    int r;

    if (ch >= 4) return -0x33;
    if (CLIENT_STATE != 1) return -0x35;
    if ((int)ch > CHANNELS - 1) return -0x32;
    r = func_0010CFC8(CLIENT_SEMA, mode);
    if (r != 0)
        return r;
    r = func_00113EE8(mode);
    if (r == 0) {
        RPC[0] = ch;
        r = func_00113E38(mode, 2);
    }
    SignalSema(CLIENT_SEMA);
    return r;
}

#endif /* SW2E_PC */
