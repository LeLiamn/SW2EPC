/*
 * lib_ksni_msg.c - IOP sound driver client (Koei sound driver, SIF RPC server 0x4B534E49 "INSK"):
 * message encoders that pack note/control messages into byte buffers, and the RPC calls that send
 * the same requests straight to the IOP through the argument block at 0x00400D40.
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIB_KSNI_MSG_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* EE kernel semaphore parameters. */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} EeSema;

/* ---------------------------------------------------------------------------------------------
 * Globals
 * ------------------------------------------------------------------------------------------ */

extern int g_00400D40[];        /* RPC argument / answer block (0x440 bytes) */
extern u8 g_00560ED0[];         /* sceSifClientData of the 0x4B534E49 server (+0x24 server) */
extern int g_0045CC44;          /* (small data) lock semaphore of this client */

#define SIF_SERVE(cd) (*(u32 *)((cd) + 0x24))

/* ---------------------------------------------------------------------------------------------
 * Callees outside the packet
 * ------------------------------------------------------------------------------------------ */

int CreateSema(EeSema *p);                                 /* syscall 0x40 (0x00127DE0) */
int SignalSema(int sema);                                  /* syscall 0x42 (0x00127E00) */
void FlushCache(int mode);                                 /* syscall 0x64 (0x00128060) */
int func_0010DBD0(int value, int shift, int width);        /* (value >> shift) & ((1 << width) - 1) */
void func_0010DBE8(u8 *buf, int byte, int shift, int width, int value); /* bit field insert */
int func_0010CFC8(int sema, int mode);                     /* lock: wait (mode & 1) or poll */
int func_0010D808(int mode);                               /* waits/polls until the client is idle */
int func_0010D758(int mode, int fno);                      /* sends g_00400D40 as request fno */
int func_0012BB48(void *cd, u32 server, int mode);         /* sceSifBindRpc */
int func_0011FF40(const char *fmt, ...);                   /* printf */

/* ---------------------------------------------------------------------------------------------
 * Argument checks shared by the encoders and the calls
 * ------------------------------------------------------------------------------------------ */

/* A signed 14-bit value: -0x3FFF..0x3FFF. */
#define IN_S14(v) ((u32)((v) + 0x3FFF) < 0x7FFF)

/* A pitch/rate word: bit 0x4000 selects the range 0xB50..0x14B0, else 0x800..0x2000. */
static int pitch_ok(u32 p)
{
    if ((p & 0x4000) != 0)
        return (p & ~0x4000) - 0xB50 <= 0x960;
    return (p & ~0x4000) - 0x800 <= 0x1800;
}

/* Encodes the common head of a note message: kind, port, bank, program (7 bits), key (11 bits)
 * over bytes 0..3 (bits 2..7 of byte 3). */
static void put_head(u8 *to, int kind, u8 port, u8 bank, u8 prog, u32 key)
{
    func_0010DBE8(to, 0, 4, 4, kind);
    func_0010DBE8(to, 0, 0, 4, port);
    func_0010DBE8(to, 1, 4, 4, bank);
    func_0010DBE8(to, 1, 0, 4, func_0010DBD0(prog, 3, 4));
    func_0010DBE8(to, 2, 5, 3, func_0010DBD0(prog, 0, 3));
    func_0010DBE8(to, 2, 0, 5, func_0010DBD0(key, 6, 5));
    func_0010DBE8(to, 3, 2, 6, func_0010DBD0(key, 0, 6));
}

/* ---------------------------------------------------------------------------------------------
 * Message encoders (return the message size, or a negative error)
 * ------------------------------------------------------------------------------------------ */

/* 0x0010EB20, 0x390 bytes. Encodes message kind 9 (10 bytes): port < 16, bank < 15, program
 * < 0x80, key < 0x800, two signed 14-bit values a and b (sign bit + magnitude), the last 11-bit
 * field left 0. Returns 10, or -41/-42/-43/-45/-46 for a bad argument. */
int func_0010EB20(u8 *to, u8 port, u8 bank, u8 prog, u32 key, int a, int b)
{
    int i;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b))
        return -0x2E;

    for (i = 9; i >= 0; i--)
        to[i] = 0;
    put_head(to, 9, port, bank, prog, key);
    if (a < 0) {
        a = -a;
        func_0010DBE8(to, 3, 1, 1, 1);
    }
    func_0010DBE8(to, 3, 0, 1, func_0010DBD0(a, 13, 1));
    func_0010DBE8(to, 4, 0, 8, func_0010DBD0(a, 5, 8));
    func_0010DBE8(to, 5, 3, 5, func_0010DBD0(a, 0, 5));
    if (b < 0) {
        b = -b;
        func_0010DBE8(to, 5, 2, 1, 1);
    }
    func_0010DBE8(to, 5, 0, 2, func_0010DBD0(b, 12, 2));
    func_0010DBE8(to, 6, 0, 8, func_0010DBD0(b, 4, 8));
    func_0010DBE8(to, 7, 4, 4, func_0010DBD0(b, 0, 4));
    func_0010DBE8(to, 7, 0, 4, func_0010DBD0(0, 11, 4));
    func_0010DBE8(to, 8, 0, 8, func_0010DBD0(0, 3, 8));
    func_0010DBE8(to, 9, 5, 3, func_0010DBD0(0, 0, 3));
    func_0010DBE8(to, 9, 4, 4, 0);
    return 10;
}

/* 0x0010EEB0, 0x338 bytes. Encodes message kind 9 (10 bytes) with a and b left 0 and only the
 * last field set: c in -0x960..0x960 (sign in bit 4 of byte 9, 11-bit magnitude). Returns 10, or
 * -41/-42/-43/-45/-47 for a bad argument. */
int func_0010EEB0(u8 *to, u8 port, u8 bank, u8 prog, u32 key, int c)
{
    int i;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if ((u32)(c + 0x960) > 0x12C0)
        return -0x2F;

    for (i = 9; i >= 0; i--)
        to[i] = 0;
    put_head(to, 9, port, bank, prog, key);
    func_0010DBE8(to, 3, 0, 1, func_0010DBD0(0, 13, 1));
    func_0010DBE8(to, 4, 0, 8, func_0010DBD0(0, 5, 8));
    func_0010DBE8(to, 5, 3, 5, func_0010DBD0(0, 0, 5));
    func_0010DBE8(to, 5, 0, 2, func_0010DBD0(0, 12, 2));
    func_0010DBE8(to, 6, 0, 8, func_0010DBD0(0, 4, 8));
    func_0010DBE8(to, 7, 4, 4, func_0010DBD0(0, 0, 4));
    if (c < 0) {
        c = -c;
        func_0010DBE8(to, 9, 4, 1, 1);
    }
    func_0010DBE8(to, 7, 0, 4, func_0010DBD0(c, 11, 4));
    func_0010DBE8(to, 8, 0, 8, func_0010DBD0(c, 3, 8));
    func_0010DBE8(to, 9, 5, 3, func_0010DBD0(c, 0, 3));
    return 10;
}

/* 0x0010F1E8, 0x190 bytes. Encodes message kind 2 (4 bytes: port, bank, program, key; key off?).
 * Returns 4, or -41/-42/-43/-45 for a bad argument. */
int func_0010F1E8(u8 *to, u8 port, u8 bank, u8 prog, u32 key)
{
    int i;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    for (i = 3; i >= 0; i--)
        to[i] = 0;
    put_head(to, 2, port, bank, prog, key);
    return 4;
}

/* 0x0010F378, 0x190 bytes. Encodes message kind 3 (4 bytes, same fields as kind 2). Returns 4,
 * or -41/-42/-43/-45 for a bad argument. */
int func_0010F378(u8 *to, u8 port, u8 bank, u8 prog, u32 key)
{
    int i;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    for (i = 3; i >= 0; i--)
        to[i] = 0;
    put_head(to, 3, port, bank, prog, key);
    return 4;
}

/* 0x0010F508, 0xA0 bytes. Encodes message kind 5 (2 bytes: port, channel < 16). Returns 2, or
 * -41/-42. */
int func_0010F508(u8 *to, u8 port, u8 channel)
{
    if (port >= 0x10)
        return -0x29;
    if (channel >= 0x10)
        return -0x2A;
    to[1] = 0;
    to[0] = 0;
    func_0010DBE8(to, 0, 4, 4, 5);
    func_0010DBE8(to, 0, 0, 4, port);
    func_0010DBE8(to, 1, 4, 4, channel);
    return 2;
}

/* 0x0010F5A8, 0xA0 bytes. Encodes message kind 6 (2 bytes: port, value < 16). Returns 2, or
 * -41/-42. */
int func_0010F5A8(u8 *to, u8 port, u8 value)
{
    if (port >= 0x10)
        return -0x29;
    if (value >= 0x10)
        return -0x2A;
    to[1] = 0;
    to[0] = 0;
    func_0010DBE8(to, 0, 4, 4, 6);
    func_0010DBE8(to, 0, 0, 4, port);
    func_0010DBE8(to, 1, 4, 4, value);
    return 2;
}

/* 0x0010F648, 0xB0 bytes. Encodes message kind 7 (2 bytes: port, volume 0..0x80). Returns 2, or
 * -41/-46. */
int func_0010F648(u8 *to, u8 port, u32 volume)
{
    if (port >= 0x10)
        return -0x29;
    if (volume > 0x80)
        return -0x2E;
    to[1] = 0;
    to[0] = 0;
    func_0010DBE8(to, 0, 4, 4, 7);
    func_0010DBE8(to, 0, 0, 4, port);
    func_0010DBE8(to, 1, 0, 8, func_0010DBD0(volume, 0, 8));
    return 2;
}

/* 0x0010F6F8, 0x30 bytes. Encodes message kind 8 (1 byte, no argument). Returns 1. */
int func_0010F6F8(u8 *to)
{
    to[0] = 0;
    func_0010DBE8(to, 0, 4, 4, 8);
    return 1;
}

/* ---------------------------------------------------------------------------------------------
 * RPC calls: check the arguments, take the lock (mode bit 0 = wait), wait for the client, fill
 * g_00400D40 and send request fno. Return the answer (0 = done), or a negative error.
 * ------------------------------------------------------------------------------------------ */

/* 0x0010F728, 0x6C bytes. Sends request 8 without arguments. */
int func_0010F728(int mode)
{
    int r;

    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0)
        r = func_0010D758(mode, 8);
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010F798, 0xA8 bytes. Sends request 0x16 (channel < 16, value < 0x80). Returns -41/-40 for a
 * bad argument. */
int func_0010F798(int mode, u8 channel, u32 value)
{
    int r;

    if (channel >= 0x10)
        return -0x29;
    if (value >= 0x80)
        return -0x28;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[1] = value;
        g_00400D40[0] = channel;
        r = func_0010D758(mode, 0x16);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010F840, 0xA8 bytes. Sends request 0x15 (channel < 16, value 0..0x30). Returns -41/-40 for
 * a bad argument. */
int func_0010F840(int mode, u8 channel, u32 value)
{
    int r;

    if (channel >= 0x10)
        return -0x29;
    if (value > 0x30)
        return -0x28;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[1] = value;
        g_00400D40[0] = channel;
        r = func_0010D758(mode, 0x15);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010F8E8, 0xA8 bytes. Sends request 7 (port < 16, volume 0..0x80; the RPC form of message
 * kind 7). Returns -41/-46 for a bad argument. */
int func_0010F8E8(int mode, u8 port, u32 volume)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (volume > 0x80)
        return -0x2E;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[1] = volume;
        g_00400D40[0] = port;
        r = func_0010D758(mode, 7);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010F990, 0xA8 bytes. Sends request 0x14 (port < 16, value < 16). Returns -41/-42 for a bad
 * argument. */
int func_0010F990(int mode, u8 port, u8 value)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (value >= 0x10)
        return -0x2A;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[0] = port;
        g_00400D40[1] = value;
        r = func_0010D758(mode, 0x14);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010FA38, 0x8C bytes. Sends request 0x12 with two words copied from pair[0..1] (voice
 * masks?). */
int func_0010FA38(int mode, u32 *pair)
{
    int r;

    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[0] = pair[0];
        g_00400D40[1] = pair[1];
        r = func_0010D758(mode, 0x12);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010FAC8, 0xEC bytes. Binds the 0x560ED0 client to server 0x4B534E49, retrying with a short
 * busy wait until the server answers (a failed bind prints a message and hangs), then creates the
 * lock semaphore (max 1, initial 1) and flushes the data cache. Returns 0. */
int func_0010FAC8(void)
{
    EeSema s;
    volatile int i;

    for (;;) {
        if (func_0012BB48(g_00560ED0, 0x4B534E49, 0) < 0) {
            func_0011FF40((const char *)0x00422460);
            for (;;) {
            }
        }
        if (SIF_SERVE(g_00560ED0) != 0)
            break;
        for (i = 0xFFFF - 4; i != -1; i -= 4) {
        }
    }
    s.max_count = 1;
    s.init_count = 1;
    s.option = 0;
    g_0045CC44 = CreateSema(&s);
    FlushCache(0);
    return 0;
}

/* 0x0010FBB8, 0x178 bytes. Sends request 4 (note on?): port < 16, bank < 15, program < 0x80,
 * key < 0x800, signed 14-bit a and b, pitch word. Returns -41/-42/-43/-45/-46/-47 for a bad
 * argument. */
int func_0010FBB8(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b, u32 pitch)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b))
        return -0x2E;
    if (!pitch_ok(pitch))
        return -0x2F;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        g_00400D40[6] = pitch;
        r = func_0010D758(mode, 4);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010FD30, 0x120 bytes. Request 4 like func_0010FBB8 with the pitch word set to -0x7FFF
 * (keep the current pitch?). */
int func_0010FD30(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b))
        return -0x2E;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[6] = -0x7FFF;
        g_00400D40[3] = key;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        r = func_0010D758(mode, 4);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010FE50, 0x11C bytes. Sends request 9 (RPC form of message kind 9): signed 14-bit a and b,
 * last value 0. */
int func_0010FE50(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b))
        return -0x2E;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[6] = 0;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        r = func_0010D758(mode, 9);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x0010FF70, 0x144 bytes. Request 4 like func_0010FBB8 with a and b set to -0x7FFF (keep the
 * current values?) and only the pitch word given. */
int func_0010FF70(int mode, u8 port, u8 bank, u8 prog, u32 key, u32 pitch)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!pitch_ok(pitch))
        return -0x2F;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[5] = -0x7FFF;
        g_00400D40[4] = -0x7FFF;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[6] = pitch;
        r = func_0010D758(mode, 4);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x001100B8, 0x100 bytes. Sends request 9 with a and b 0 and the last value c in
 * -0x960..0x960 (RPC form of func_0010EEB0). */
int func_001100B8(int mode, u8 port, u8 bank, u8 prog, u32 key, int c)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if ((u32)(c + 0x960) > 0x12C0)
        return -0x2F;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[4] = 0;
        g_00400D40[5] = 0;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[6] = c;
        r = func_0010D758(mode, 9);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x001101B8, 0xC8 bytes. Sends request 0x13: IOP address of sound data, port < 16, slot < 15,
 * size (sets a bank/program from IOP memory?). Returns -41/-42 for a bad argument. */
int func_001101B8(int mode, u32 address, u8 port, u8 slot, u32 size)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (slot >= 0xF)
        return -0x2A;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[0] = address;
        g_00400D40[1] = port;
        g_00400D40[2] = slot;
        g_00400D40[3] = size;
        r = func_0010D758(mode, 0x13);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x00110280, 0xA8 bytes. Sends request 5 (RPC form of message kind 5: port, channel < 16). */
int func_00110280(int mode, u8 port, u8 channel)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (channel >= 0x10)
        return -0x2A;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[0] = port;
        g_00400D40[1] = channel;
        r = func_0010D758(mode, 5);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x00110328, 0xA8 bytes. Sends request 6 (RPC form of message kind 6: port, value < 16). */
int func_00110328(int mode, u8 port, u8 value)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (value >= 0x10)
        return -0x2A;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[0] = port;
        g_00400D40[1] = value;
        r = func_0010D758(mode, 6);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x001103D0, 0xE0 bytes. Sends request 2 (RPC form of message kind 2: port, bank, program,
 * key). */
int func_001103D0(int mode, u8 port, u8 bank, u8 prog, u32 key)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        r = func_0010D758(mode, 2);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x001104B0, 0xE0 bytes. Sends request 3 (RPC form of message kind 3: port, bank, program,
 * key). */
int func_001104B0(int mode, u8 port, u8 bank, u8 prog, u32 key)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        r = func_0010D758(mode, 3);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x00110590, 0x180 bytes. Sends request 1: port, bank, program, key, signed 14-bit a and b,
 * pitch word, two further words 0. */
int func_00110590(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b, u32 pitch)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b))
        return -0x2E;
    if (!pitch_ok(pitch))
        return -0x2F;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[8] = 0;
        g_00400D40[7] = 0;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        g_00400D40[6] = pitch;
        r = func_0010D758(mode, 1);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x00110710, 0x1C0 bytes. Sends request 10: port, bank, program, key, four signed 14-bit
 * values a b c d, pitch word (10th argument, on the stack with d), two further words 0. */
int func_00110710(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b, int c, int d,
                  u32 pitch)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b) || !IN_S14(c) || !IN_S14(d))
        return -0x2E;
    if (!pitch_ok(pitch))
        return -0x2F;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[3] = key;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        g_00400D40[6] = pitch;
        g_00400D40[7] = c;
        g_00400D40[10] = 0;
        g_00400D40[8] = d;
        g_00400D40[9] = 0;
        r = func_0010D758(mode, 10);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x001108D0, 0x1B8 bytes. Sends request 11 (RPC form of message kind 10): port, bank, program,
 * key, four signed 14-bit values a b c d, pitch word. */
int func_001108D0(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b, int c, int d,
                  u32 pitch)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b) || !IN_S14(c) || !IN_S14(d))
        return -0x2E;
    if (!pitch_ok(pitch))
        return -0x2F;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[8] = d;
        g_00400D40[3] = key;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        g_00400D40[6] = pitch;
        g_00400D40[7] = c;
        r = func_0010D758(mode, 0xB);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x00110A88, 0x160 bytes. Request 11 like func_001108D0 with the pitch word set to -0x7FFF
 * (keep the current pitch?). */
int func_00110A88(int mode, u8 port, u8 bank, u8 prog, u32 key, int a, int b, int c, int d)
{
    int r;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b) || !IN_S14(c) || !IN_S14(d))
        return -0x2E;
    r = func_0010CFC8(g_0045CC44, mode);
    if (r != 0)
        return r;
    r = func_0010D808(mode);
    if (r == 0) {
        g_00400D40[3] = key;
        g_00400D40[6] = -0x7FFF;
        g_00400D40[0] = port;
        g_00400D40[1] = bank;
        g_00400D40[2] = prog;
        g_00400D40[4] = a;
        g_00400D40[5] = b;
        g_00400D40[7] = c;
        g_00400D40[8] = d;
        r = func_0010D758(mode, 0xB);
    }
    SignalSema(g_0045CC44);
    return r;
}

/* 0x00110BE8, 0x4F8 bytes. Encodes message kind 10 (14 bytes): head as kind 9, signed 14-bit a
 * and b, the low 15 bits of the pitch word in bytes 7..9 (4 + 8 + 3 bits), then signed 14-bit c
 * and d (sign bit + 14-bit magnitude in bytes 10..13). Returns 14, or -41/-42/-43/-45/-46/-47 for a bad argument. */
int func_00110BE8(u8 *to, u8 port, u8 bank, u8 prog, u32 key, int a, int b, int c, int d,
                  u32 pitch)
{
    int i;

    if (port >= 0x10)
        return -0x29;
    if (bank >= 0xF)
        return -0x2A;
    if (prog & 0x80)
        return -0x2B;
    if (key >= 0x800)
        return -0x2D;
    if (!IN_S14(a) || !IN_S14(b) || !IN_S14(c) || !IN_S14(d))
        return -0x2E;
    if (!pitch_ok(pitch))
        return -0x2F;

    for (i = 13; i >= 0; i--)
        to[i] = 0;
    put_head(to, 10, port, bank, prog, key);
    if (a < 0) {
        a = -a;
        func_0010DBE8(to, 3, 1, 1, 1);
    }
    func_0010DBE8(to, 3, 0, 1, func_0010DBD0(a, 13, 1));
    func_0010DBE8(to, 4, 0, 8, func_0010DBD0(a, 5, 8));
    func_0010DBE8(to, 5, 3, 5, func_0010DBD0(a, 0, 5));
    if (b < 0) {
        b = -b;
        func_0010DBE8(to, 5, 2, 1, 1);
    }
    func_0010DBE8(to, 5, 0, 2, func_0010DBD0(b, 12, 2));
    func_0010DBE8(to, 6, 0, 8, func_0010DBD0(b, 4, 8));
    func_0010DBE8(to, 7, 4, 4, func_0010DBD0(b, 0, 4));
    func_0010DBE8(to, 7, 0, 4, func_0010DBD0(pitch, 11, 4));
    func_0010DBE8(to, 8, 0, 8, func_0010DBD0(pitch, 3, 8));
    func_0010DBE8(to, 9, 5, 3, func_0010DBD0(pitch, 0, 3));
    if (c < 0) {
        c = -c;
        func_0010DBE8(to, 10, 6, 1, 1);
    }
    func_0010DBE8(to, 10, 0, 6, func_0010DBD0(c, 8, 6));
    func_0010DBE8(to, 11, 0, 8, func_0010DBD0(c, 0, 8));
    if (d < 0) {
        d = -d;
        func_0010DBE8(to, 12, 6, 1, 1);
    }
    func_0010DBE8(to, 12, 0, 6, func_0010DBD0(d, 8, 6));
    func_0010DBE8(to, 13, 0, 8, func_0010DBD0(d, 0, 8));
    return 14;
}

#endif /* SW2E_PC */
