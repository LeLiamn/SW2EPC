/*
 * libmc_vu0_pad.c - libmc (memory card RPC client), libvu0 (VU0 vector and matrix helpers),
 * libgcc double compares and libpad (pad RPC client, frame buffers, actuators).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 */

#define SW2E_FILE_LIBMC_VU0_PAD_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* EE kernel calls (syscall stubs). */
int func_00127DF0(int sema);                                /* DeleteSema */
int func_00127E00(int sema);                                /* SignalSema */
int func_00127E10(int sema);                                /* iSignalSema */
int func_00127E20(int sema);                                /* WaitSema */
int func_00127E30(int sema);                                /* PollSema */
void func_00128060(int mode);                               /* FlushCache */
int func_00128180(int id);                                  /* sceSifDmaStat */
u32 func_001281A0(void *dma, int n);                        /* sceSifSetDma */

/* Other Sony library / newlib functions this code calls. */
void func_0011EB80(void *dst, const void *src, int n);      /* memcpy */
void func_0011ED38(void *p, int c, int n);                  /* memset */
u32 func_00120A40(const char *s);                           /* strlen */
void func_00120B78(char *to, const char *from, int n);      /* strncpy */
int func_00125400(u64 a, u64 b);                            /* __cmpdf2 */
float sqrtf(float x);
void func_001286D8(void *start, void *end);                 /* SyncDCache */
int func_0012AAC8(const char *fmt, ...);                    /* scePrintf */
void func_0012AF28(u32 cmd, void (*handler)(void *, void *), void *data);   /* sceSifAddCmdHandler */
void func_0012AFA0(u32 cmd);                                /* sceSifRemoveCmdHandler */
void func_0012B2F0(void *addr, int size);                   /* data cache write-back of a range */
int func_0012BB48(void *client, u32 rpc_id, int mode);      /* sceSifBindRpc */
int func_0012BD28(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                  void (*end_func)(void *), void *end_param);   /* sceSifCallRpc */
int func_00131EA0(void);                                    /* DI (returns 1 if interrupts were on) */
void func_00131EF0(void);                                   /* EI */
void func_001415C8(void *param);                            /* libmc: RPC end callback (signals the done semaphore?) */
void func_00141A58(void *param);                            /* libmc: sceMcRead end callback (copies the unaligned ends?) */
void func_00141E60(void *param);                            /* libmc: sceMcGetInfo end callback (stores the results?) */
int func_00171DB0(void);                                    /* libpad: padman module version (major << 8 | minor) */
void func_00171E80(int a);                                  /* libpad: called by scePadEnd first (scePadEnd helper?) */

/* our own functions, in address order */
int func_00141570(void);
int func_00141698(int level);
int func_00141758(int port, int slot, const char *name, int mode);
int func_00141880(int port, int slot, const char *name);
int func_001418B8(int fd);
int func_00141978(int fd, int offset, int origin);
int func_00141B08(int fd, void *buffer, int size);
int func_00141C20(int fd, const void *buffer, int size);
int func_00141D98(int mode, int *cmd, int *result);
int func_00141EB8(int port, int slot, int *type, int *free, int *format);
int func_00142038(void);
int func_001420A8(int port, int slot, const char *name, u32 mode, int maxent, void *table);
void func_001421F8(char *to);
int func_001423C8(int port, int slot);
int func_00142498(int port, int slot, const char *name);
int func_001425B8(int fd);
int func_00142678(int port, int slot, const char *name, const u64 *info, u32 valid);
int func_00142848(int port, int slot, const char *name, const char *new_name);
int func_001429A0(int port, int slot);
int func_00142A70(int port, int slot, const char *path);
void func_00142BB0(float m0[4][4], float m1[4][4], float m2[4][4]);
void func_00142BF8(float *v0, const float *v1, const float *v2);
void func_00142C40(float *v0, const float *v1);
void func_00142C80(float m0[4][4], float m1[4][4]);
void func_00142CC8(float m0[4][4], float m1[4][4]);
void func_00142DE8(float *v0, const float *v1, float s);
void func_00142E00(float m0[4][4], float m1[4][4], const float *tv);
void func_00142E30(float *v0, const float *v1);
void func_00142EA8(float m[4][4]);
void func_00142ED0(float t, int negative, float *x, float *y);
void func_00142F48(float m0[4][4], float m1[4][4], float rz);
void func_00142FF0(float m0[4][4], float m1[4][4], float rx);
void func_00143098(float m0[4][4], float m1[4][4], float ry);
void func_00143140(float m0[4][4], float m1[4][4], const float *rot);
void func_001431B8(float m[4][4], const float *p, const float *zd, const float *yd);
void func_00143268(float m[4][4], const float *l0, const float *l1, const float *l2);
void func_00143328(float m[4][4], const float *c0, const float *c1, const float *c2, const float *a);
void func_00143390(float m[4][4], float scrz, float ax, float ay, float cx, float cy, float zmin,
                   float zmax, float nearz, float farz);
void func_001436C8(float *to, const float *from);
int func_001438D0(u64 a, u64 b);
int func_001438F0(u64 a, u64 b);
int func_00143920(u64 a, u64 b);
int func_00143940(u64 a, u64 b);
int func_001708A8(int mode);
void func_001709F8(void *packet, void *arg);
int func_00170A40(void);
int func_00170B38(void);
int func_00170BE8(int port, int slot);
int func_00170D00(int port, int slot, u8 *buffer);
int func_00170EE8(int port, int slot);
u8 *func_00170FA0(int port, int slot, u8 *copy);
int func_00171150(int port, int slot, u8 *data);
int func_001711C8(int port, int slot);
int func_00171278(int port, int slot, int state);
int func_00171330(int port, int slot);
int func_00171728(int port, int slot, int offs, int lock);
int func_001717E0(int port, int slot, u8 *data);

/* ---- libmc ---------------------------------------------------------------------------- */

/* The RPC client of the memory card server (SifRpcClientData_t, 0x28 bytes); +0x24 = server
 * (non-zero once bound). */
#define MC_CLIENT ((void *)0x0056B500)
#define MC_BOUND (*(int *)0x0056B524)
/* Pointers kept by sceMcGetInfo for its end callback. */
#define MC_INFO_TYPE (*(int **)0x0056B528)
#define MC_INFO_FREE (*(int **)0x0056B52C)
#define MC_INFO_FORMAT (*(int **)0x0056B530)
/* sceMcTblGetDir-sized buffer (0x40 bytes) sent by sceMcSetFileInfo / sceMcRename. */
#define MC_FILE_INFO ((u64 *)0x0056B540)
/* Small command block (0x30 bytes): [0] fd, [1] port, [2] slot, [3] size / flag, [4] offset /
 * flag, [5] origin / head size / flag, [6] buffer, [7] work area; bytes 0x20-0x2F = first
 * unaligned bytes of a write. */
#define MC_CMD ((int *)0x0056B580)
#define MC_CMD_HEAD ((u8 *)0x0056B5A0)
/* Name command block (0x414 bytes): [0] port, [1] slot, [2] mode / flags, [3] max entries,
 * [4] table / info buffer, then the name (0x400 bytes). */
#define MC_NAME_CMD ((int *)0x0056B5B0)
#define MC_NAME ((char *)0x0056B5C4)
/* Work area (0xC0 bytes) for read ends / card info. */
#define MC_WORK ((void *)0x0056BA00)
/* Uncached view of the string the server leaves in the work area at 0x0056BAC0. */
#define MC_WORK_STRING ((const char *)0x2056BAC0)
/* The server's answer (4 bytes). */
#define MC_RESULT (*(int *)0x0056CAC0)
#define MC_RESULT_BUF ((void *)0x0056CAC0)

#define MC_LAST_CMD (*(int *)0x00405370)   /* command under way (0 = none) */
#define MC_LOCK (*(int *)0x00405374)       /* semaphore: one command at a time (-1 = not set up) */
#define MC_DONE (*(int *)0x00405378)       /* semaphore: signalled by the end callbacks */

#define MC_ERR_NOT_BOUND (-100)
#define MC_ERR_BUSY (-200)
#define MC_ERR_NAME (-210)
#define MC_ERR_RPC (-91)

/* 0x00141570, 0x58 bytes. sceMcEnd: waits for the command under way, then deletes the two
 * semaphores. */
int func_00141570(void)
{
    if (MC_LOCK >= 0) {
        func_00141D98(0, 0, 0);
        func_00127DF0(MC_LOCK);
        MC_LOCK = -1;
        func_00127DF0(MC_DONE);
    }
    return 1;
}

/* 0x00141698, 0xC0 bytes. sceMcChangeThreadPriority: synchronous call 0x15, answers the
 * server's result. */
int func_00141698(int level)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[1] = level;
    if (func_0012BD28(MC_CLIENT, 0x15, 0, MC_CMD, 0x30, MC_RESULT_BUF, 4, 0, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    func_00127E00(MC_LOCK);
    return MC_RESULT;
}

/* 0x00141758, 0x128 bytes. sceMcOpen: starts call 2 (open `name` on port/slot with `mode`);
 * the result comes through sceMcSync. */
int func_00141758(int port, int slot, const char *name, int mode)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    if (name == 0 || *name == '\0') {
        func_00127E00(MC_LOCK);
        return MC_ERR_NAME;
    }
    func_00120B78(MC_NAME, name, 0x3FF);
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[2] = mode;
    MC_NAME_CMD[1] = slot;
    MC_NAME[0x3FF] = 0;
    if (func_0012BD28(MC_CLIENT, 2, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 2;
    return 0;
}

/* 0x00141880, 0x34 bytes. sceMcMkdir: an open with mode 0x40, recorded as command 0x0B. */
int func_00141880(int port, int slot, const char *name)
{
    int r = func_00141758(port, slot, name, 0x40);

    if (r == 0)
        MC_LAST_CMD = 0xB;
    return r;
}

/* 0x001418B8, 0xBC bytes. sceMcClose: starts call 3 on `fd`. */
int func_001418B8(int fd)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[0] = fd;
    if (func_0012BD28(MC_CLIENT, 3, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 3;
    return 0;
}

/* 0x00141978, 0xE0 bytes. sceMcSeek: starts call 4 (fd, offset, origin). */
int func_00141978(int fd, int offset, int origin)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[0] = fd;
    MC_CMD[4] = offset;
    MC_CMD[5] = origin;
    if (func_0012BD28(MC_CLIENT, 4, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 4;
    return 0;
}

/* 0x00141B08, 0x114 bytes. sceMcRead: starts call 5 reading `size` bytes of `fd` into
 * `buffer`; the buffer and the work area are written back from the data cache first, and the
 * end callback gets the work area. */
int func_00141B08(int fd, void *buffer, int size)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[0] = fd;
    MC_CMD[6] = (int)buffer;
    MC_CMD[3] = size;
    MC_CMD[7] = (int)MC_WORK;
    func_0012B2F0(buffer, size);
    func_0012B2F0(MC_WORK, 0xC0);
    if (func_0012BD28(MC_CLIENT, 5, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_00141A58, MC_WORK) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 5;
    return 0;
}

/* 0x00141C20, 0x178 bytes. sceMcWrite: starts call 6 writing `size` bytes of `buffer` to `fd`.
 * The bytes before the first 16-byte boundary (all of them when size <= 16) travel inside the
 * command block; the rest is read by the server from memory after a cache flush. */
int func_00141C20(int fd, const void *buffer, int size)
{
    const u8 *b = (const u8 *)buffer;
    u32 i;

    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[0] = fd;
    if (size < 17) {
        MC_CMD[5] = size;
        MC_CMD[6] = 0;
        MC_CMD[3] = 0;
    } else {
        u32 head = (((u32)b - 1) & 0xFFFFFFF0) - ((u32)b - 0x10);   /* 1..16 bytes to the boundary */

        MC_CMD[6] = (int)(b + head);
        MC_CMD[3] = size - head;
        MC_CMD[5] = head;
    }
    for (i = 0; i < (u32)MC_CMD[5]; i++)
        MC_CMD_HEAD[i] = b[i];
    func_00128060(0);
    if (func_0012BD28(MC_CLIENT, 6, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 6;
    return 0;
}

/* 0x00141D98, 0x0C4 bytes. sceMcSync: mode 0 waits for the command under way, otherwise only
 * polls. Gives the command number and, once it is over, the server's result; answers 1 when
 * over, 0 while running, -1 when no command was started. */
int func_00141D98(int mode, int *cmd, int *result)
{
    int busy;
    int done;

    if (MC_LAST_CMD == 0)
        return -1;
    busy = func_00127E30(MC_DONE) < 0;
    if (mode == 0 && busy) {
        busy = 0;
        func_00127E20(MC_DONE);
    }
    done = !busy;
    if (cmd != 0)
        *cmd = MC_LAST_CMD;
    if (done) {
        MC_LAST_CMD = 0;
        if (result != 0)
            *result = MC_RESULT;
        func_00127E00(MC_LOCK);
    }
    return done;
}

/* 0x00141EB8, 0x17C bytes. sceMcGetInfo: starts call 1 asking for the card type, free space
 * and format of port/slot; the wanted answers are flagged and their pointers kept for the end
 * callback. */
int func_00141EB8(int port, int slot, int *type, int *free, int *format)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[7] = (int)MC_WORK;
    MC_CMD[5] = type != 0;
    MC_CMD[4] = free != 0;
    MC_CMD[3] = format != 0;
    MC_INFO_TYPE = type;
    MC_INFO_FREE = free;
    MC_INFO_FORMAT = format;
    MC_CMD[1] = port;
    MC_CMD[2] = slot;
    func_0012B2F0(MC_WORK, 0xC0);
    if (func_0012BD28(MC_CLIENT, 1, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_00141E60, MC_WORK) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 1;
    return 0;
}

/* 0x00142038, 0x70 bytes. sceMcUdCheckNewCard? (from its error message): synchronous call 0x35
 * without the lock; answers the server's result. */
int func_00142038(void)
{
    if (func_0012BD28(MC_CLIENT, 0x35, 0, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_0012AAC8("sceMcUdCheckNewCard RPC faild\n");
        return MC_ERR_RPC;
    }
    return MC_RESULT;
}

/* 0x001420A8, 0x14C bytes. sceMcGetDir: starts call 0x0D listing up to `maxent` entries of
 * `name` into `table` (0x40 bytes each, written back from the cache first). */
int func_001420A8(int port, int slot, const char *name, u32 mode, int maxent, void *table)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    if (name == 0 || *name == '\0') {
        func_00127E00(MC_LOCK);
        return MC_ERR_NAME;
    }
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[1] = slot;
    MC_NAME_CMD[2] = mode;
    MC_NAME_CMD[3] = maxent;
    MC_NAME_CMD[4] = (int)table;
    func_00120B78(MC_NAME, name, 0x3FF);
    MC_NAME[0x3FF] = 0;
    if (maxent >= 0)
        func_0012B2F0(table, maxent << 6);
    if (func_0012BD28(MC_CLIENT, 0xD, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0xD;
    return 0;
}

/* 0x001421F8, 0x8C bytes. RPC end callback (interrupt side): copies the string the server left
 * in the work area (uncached, at most 0x3FF characters) to `to`, then signals the done
 * semaphore. */
void func_001421F8(char *to)
{
    u32 n;

    if (to != 0) {
        if (func_00120A40(MC_WORK_STRING) < 0x400)
            n = func_00120A40(MC_WORK_STRING);
        else
            n = 0x3FF;
        func_0011EB80(to, MC_WORK_STRING, n);
        to[n] = 0;
    }
    func_00127E10(MC_DONE);
}

/* 0x001423C8, 0xCC bytes. sceMcFormat: starts call 0x10 on port/slot. */
int func_001423C8(int port, int slot)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[1] = port;
    MC_CMD[2] = slot;
    if (func_0012BD28(MC_CLIENT, 0x10, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0x10;
    return 0;
}

/* 0x00142498, 0x11C bytes. sceMcDelete: starts call 0x0F deleting `name`. */
int func_00142498(int port, int slot, const char *name)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    if (name == 0 || *name == '\0') {
        func_00127E00(MC_LOCK);
        return MC_ERR_NAME;
    }
    func_00120B78(MC_NAME, name, 0x3FF);
    MC_NAME[0x3FF] = 0;
    MC_NAME_CMD[2] = 0;
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[1] = slot;
    if (func_0012BD28(MC_CLIENT, 0xF, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0xF;
    return 0;
}

/* 0x001425B8, 0xBC bytes. sceMcFlush: starts call 0x0A on `fd`. */
int func_001425B8(int fd)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[0] = fd;
    if (func_0012BD28(MC_CLIENT, 0xA, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0xA;
    return 0;
}

/* 0x00142678, 0x1CC bytes. sceMcSetFileInfo: starts call 0x0E setting the parts of `info`
 * (a 0x40-byte directory entry) chosen by `valid` (3 bits) on `name`. */
int func_00142678(int port, int slot, const char *name, const u64 *info, u32 valid)
{
    int i;

    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    if (name == 0 || *name == '\0') {
        func_00127E00(MC_LOCK);
        return MC_ERR_NAME;
    }
    MC_NAME_CMD[2] = valid & 7;
    for (i = 0; i < 8; i++)
        MC_FILE_INFO[i] = info[i];
    MC_NAME_CMD[4] = (int)MC_FILE_INFO;
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[1] = slot;
    func_00120B78(MC_NAME, name, 0x3FF);
    MC_NAME[0x3FF] = 0;
    func_00128060(0);
    if (func_0012BD28(MC_CLIENT, 0xE, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0xE;
    return 0;
}

/* 0x00142848, 0x158 bytes. sceMcRename: a set-file-info call (0x0E) with only the name flag
 * (0x10) and `new_name` in the entry's name field (+0x20, 0x20 bytes); recorded as command
 * 0x13. */
int func_00142848(int port, int slot, const char *name, const char *new_name)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    if (name == 0 || *name == '\0' || new_name == 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_NAME;
    }
    MC_NAME_CMD[2] = 0x10;
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[1] = slot;
    func_00120B78(MC_NAME, name, 0x3FF);
    MC_NAME[0x3FF] = 0;
    func_00120B78((char *)MC_FILE_INFO + 0x20, new_name, 0x20);
    MC_NAME_CMD[4] = (int)MC_FILE_INFO;
    func_00128060(0);
    if (func_0012BD28(MC_CLIENT, 0xE, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0x13;
    return 0;
}

/* 0x001429A0, 0xCC bytes. sceMcUnformat: starts call 0x11 on port/slot. */
int func_001429A0(int port, int slot)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    MC_CMD[1] = port;
    MC_CMD[2] = slot;
    if (func_0012BD28(MC_CLIENT, 0x11, 1, MC_CMD, 0x30, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0x11;
    return 0;
}

/* 0x00142A70, 0x10C bytes. sceMcGetEntSpace: starts call 0x12 asking the free entries of
 * directory `path`. */
int func_00142A70(int port, int slot, const char *path)
{
    if (MC_BOUND == 0)
        return MC_ERR_NOT_BOUND;
    if (func_00127E30(MC_LOCK) < 0)
        return MC_ERR_BUSY;
    if (path == 0 || *path == '\0') {
        func_00127E00(MC_LOCK);
        return MC_ERR_NAME;
    }
    MC_NAME_CMD[0] = port;
    MC_NAME_CMD[1] = slot;
    func_00120B78(MC_NAME, path, 0x3FF);
    MC_NAME[0x3FF] = 0;
    if (func_0012BD28(MC_CLIENT, 0x12, 1, MC_NAME_CMD, 0x414, MC_RESULT_BUF, 4, func_001415C8, 0) != 0) {
        func_00127E00(MC_LOCK);
        return MC_ERR_RPC;
    }
    MC_LAST_CMD = 0x12;
    return 0;
}

/* ---- libvu0 (row vectors, matrices as 4 rows of 4 floats) --------------------------------- */

/* 0x00142BB0, 0x44 bytes. sceVu0MulMatrix: each row of m0 = m1's rows weighted by the matching
 * row of m2 (m0[i] = m2[i].x * m1[0] + m2[i].y * m1[1] + m2[i].z * m1[2] + m2[i].w * m1[3]);
 * m1 is read whole first, m2 row by row, so m0 may be m1 or m2. */
void func_00142BB0(float m0[4][4], float m1[4][4], float m2[4][4])
{
    float a[4][4];
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            a[i][k] = m1[i][k];
    for (i = 0; i < 4; i++) {
        float x = m2[i][0], y = m2[i][1], z = m2[i][2], w = m2[i][3];

        for (k = 0; k < 4; k++)
            m0[i][k] = a[0][k] * x + a[1][k] * y + a[2][k] * z + a[3][k] * w;
    }
}

/* 0x00142BF8, 0x1C bytes. sceVu0OuterProduct: v0 = v1 x v2, w = 0. */
void func_00142BF8(float *v0, const float *v1, const float *v2)
{
    float x = v1[1] * v2[2] - v2[1] * v1[2];
    float y = v1[2] * v2[0] - v2[2] * v1[0];
    float z = v1[0] * v2[1] - v2[0] * v1[1];

    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
    v0[3] = 0.0f;
}

/* 0x00142C40, 0x3C bytes. sceVu0Normalize: v0 = v1's xyz divided by its length, w = 0. */
void func_00142C40(float *v0, const float *v1)
{
    float x = v1[0], y = v1[1], z = v1[2];
    float q = 1.0f / SW2E_NZ(sqrtf(x * x + y * y + z * z));

    v0[0] = x * q;
    v0[1] = y * q;
    v0[2] = z * q;
    v0[3] = 0.0f;
}

/* 0x00142C80, 0x44 bytes. sceVu0TransposeMatrix: m0 = m1 transposed (m0 may be m1). */
void func_00142C80(float m0[4][4], float m1[4][4])
{
    float t[4][4];
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            t[i][k] = m1[k][i];
    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m0[i][k] = t[i][k];
}

/* 0x00142CC8, 0x6C bytes. sceVu0InversMatrix: inverse of a rotation + translation matrix: the
 * 3 x 3 part transposed (w column 0), translation = -(rows of m1 . m1's translation), w of the
 * last row kept. */
void func_00142CC8(float m0[4][4], float m1[4][4])
{
    float r[3][3];
    float p[4];
    int i, k;

    for (k = 0; k < 4; k++)
        p[k] = m1[3][k];
    for (i = 0; i < 3; i++)
        for (k = 0; k < 3; k++)
            r[i][k] = m1[k][i];
    for (i = 0; i < 3; i++) {
        m0[i][0] = r[i][0];
        m0[i][1] = r[i][1];
        m0[i][2] = r[i][2];
        m0[i][3] = 0.0f;
    }
    for (k = 0; k < 3; k++)
        m0[3][k] = 0.0f - (r[0][k] * p[0] + r[1][k] * p[1] + r[2][k] * p[2]);
    m0[3][3] = p[3];
}

/* 0x00142DE8, 0x18 bytes. sceVu0ScaleVector: v0 = v1 * s (all four components). */
void func_00142DE8(float *v0, const float *v1, float s)
{
    v0[0] = v1[0] * s;
    v0[1] = v1[1] * s;
    v0[2] = v1[2] * s;
    v0[3] = v1[3] * s;
}

/* 0x00142E00, 0x2C bytes. sceVu0TransMatrix: m0 = m1 with tv's xyz added to its translation
 * row (w kept). */
void func_00142E00(float m0[4][4], float m1[4][4], const float *tv)
{
    float t0 = m1[3][0] + tv[0], t1 = m1[3][1] + tv[1], t2 = m1[3][2] + tv[2], t3 = m1[3][3];
    int i, k;

    for (i = 0; i < 3; i++)
        for (k = 0; k < 4; k++)
            m0[i][k] = m1[i][k];
    m0[3][0] = t0;
    m0[3][1] = t1;
    m0[3][2] = t2;
    m0[3][3] = t3;
}

/* 0x00142E30, 0x0C bytes. sceVu0CopyVector: copies the 16 bytes of a vector. */
void func_00142E30(float *v0, const float *v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
}

/* 0x00142EA8, 0x28 bytes. sceVu0UnitMatrix. */
void func_00142EA8(float m[4][4])
{
    int i, k;

    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            m[i][k] = i == k ? 1.0f : 0.0f;
}

/* 0x00142ED0, 0x74 bytes. _sceVu0ecossin (internal, register interface: t in vf6.x, the sign
 * flag in a3, the result in vf4): y = sin(t) by the odd polynomial of the constants at
 * 0x00405390, x = sqrt(1 - y * y), negated when `negative`. The rotation helpers pass
 * t = pi/2 - angle (or angle + pi/2 with the flag for negative angles), giving
 * x = sin(angle), y = cos(angle). Written here with C outputs instead of VU0 registers. */
void func_00142ED0(float t, int negative, float *x, float *y)
{
    const float *k = (const float *)0x00405390;   /* t^9, t^7, t^5, t^3 factors */
    float t2 = t * t;
    float t3 = t * t2, t5 = t3 * t2, t7 = t5 * t2, t9 = t7 * t2;
    float s = t;
    float c;

    s = s + k[3] * t3;
    s = s + k[2] * t5;
    s = s + k[1] * t7;
    s = s + k[0] * t9;
    c = sqrtf(1.0f - s * s);
    *y = s;
    *x = negative ? 0.0f - c : 0.0f + c;
}

/* sin and cos of `angle` the way the rotation matrices get them (valid for |angle| <= pi). */
static void vu0_sincos(float angle, float *s, float *c)
{
    const float half_pi = 1.57079637f;

    if (angle < 0.0f)
        func_00142ED0(angle + half_pi, 1, s, c);
    else
        func_00142ED0(half_pi - angle, 0, s, c);
}

/* 0x00142F48, 0xA4 bytes. sceVu0RotMatrixZ: m0 = m1 turned by rz about Z (rotation rows
 * (c, s, 0, 0), (-s, c, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1) applied to each row of m1). */
void func_00142F48(float m0[4][4], float m1[4][4], float rz)
{
    float r[4][4];
    float s, c;

    vu0_sincos(rz, &s, &c);
    func_00142EA8(r);
    r[0][0] = c;
    r[0][1] = s;
    r[1][0] = 0.0f - s;
    r[1][1] = c;
    func_00142BB0(m0, r, m1);
}

/* 0x00142FF0, 0xA8 bytes. sceVu0RotMatrixX: m0 = m1 turned by rx about X (rows (1, 0, 0, 0),
 * (0, c, s, 0), (0, -s, c, 0), (0, 0, 0, 1)). */
void func_00142FF0(float m0[4][4], float m1[4][4], float rx)
{
    float r[4][4];
    float s, c;

    vu0_sincos(rx, &s, &c);
    func_00142EA8(r);
    r[1][1] = c;
    r[1][2] = s;
    r[2][1] = 0.0f - s;
    r[2][2] = c;
    func_00142BB0(m0, r, m1);
}

/* 0x00143098, 0xA8 bytes. sceVu0RotMatrixY: m0 = m1 turned by ry about Y (rows (c, 0, -s, 0),
 * (0, 1, 0, 0), (s, 0, c, 0), (0, 0, 0, 1)). */
void func_00143098(float m0[4][4], float m1[4][4], float ry)
{
    float r[4][4];
    float s, c;

    vu0_sincos(ry, &s, &c);
    func_00142EA8(r);
    r[0][0] = c;
    r[0][2] = 0.0f - s;
    r[2][0] = s;
    r[2][2] = c;
    func_00142BB0(m0, r, m1);
}

/* 0x00143140, 0x50 bytes. sceVu0RotMatrix: turns m1 about Z, then Y, then X by rot (x, y, z). */
void func_00143140(float m0[4][4], float m1[4][4], const float *rot)
{
    func_00142F48(m0, m1, rot[2]);
    func_00143098(m0, m0, rot[1]);
    func_00142FF0(m0, m0, rot[0]);
}

/* 0x001431B8, 0xB0 bytes. sceVu0CameraMatrix: the world-to-camera matrix of a camera at p
 * looking along zd with up direction yd. */
void func_001431B8(float m[4][4], const float *p, const float *zd, const float *yd)
{
    float w[4][4];
    float xd[4];

    func_00142EA8(w);
    func_00142BF8(xd, yd, zd);
    func_00142C40(w[0], xd);
    func_00142C40(w[2], zd);
    func_00142BF8(w[1], w[2], w[0]);
    func_00142E00(w, w, p);
    func_00142CC8(m, w);
}

/* 0x00143268, 0xC0 bytes. sceVu0NormalLightMatrix: the three light directions reversed and
 * normalised as the first three rows, (0, 0, 0, 1) last, the whole transposed. */
void func_00143268(float m[4][4], const float *l0, const float *l1, const float *l2)
{
    float t[4];

    func_00142DE8(t, l0, -1.0f);
    func_00142C40(m[0], t);
    func_00142DE8(t, l1, -1.0f);
    func_00142C40(m[1], t);
    func_00142DE8(t, l2, -1.0f);
    func_00142C40(m[2], t);
    m[3][0] = 0.0f;
    m[3][3] = 1.0f;
    m[3][2] = 0.0f;
    m[3][1] = 0.0f;
    func_00142C80(m, m);
}

/* 0x00143328, 0x68 bytes. sceVu0LightColorMatrix: the three light colours and the ambient colour
 * as the four rows. */
void func_00143328(float m[4][4], const float *c0, const float *c1, const float *c2, const float *a)
{
    func_00142E30(m[0], c0);
    func_00142E30(m[1], c1);
    func_00142E30(m[2], c2);
    func_00142E30(m[3], a);
}

/* 0x00143390, 0x104 bytes. sceVu0ViewScreenMatrix: the projection matrix (screen distance
 * scrz, aspect ax/ay, centre cx/cy, depth range zmin..zmax for nearz..farz); farz is the stack
 * argument. */
void func_00143390(float m[4][4], float scrz, float ax, float ay, float cx, float cy, float zmin,
                   float zmax, float nearz, float farz)
{
    float az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    float cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    float t[4][4];

    func_00142EA8(m);
    m[1][1] = scrz;
    m[0][0] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[2][3] = 1.0f;
    m[3][2] = 1.0f;
    func_00142EA8(t);
    t[0][0] = ax;
    t[1][1] = ay;
    t[2][2] = az;
    t[3][0] = cx;
    t[3][1] = cy;
    t[3][2] = cz;
    func_00142BB0(m, t, m);
}

/* 0x001436C8, 0x1C bytes. Copies x, y, z of a vector. */
void func_001436C8(float *to, const float *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* ---- libgcc double compares (soft float, doubles as 64-bit words) ------------------------ */

/* 0x001438D0, 0x20 bytes, matching. a < b. */
int func_001438D0(u64 a, u64 b)
{
    return func_00125400(a, b) < 0;
}

/* 0x001438F0, 0x24 bytes, matching. a <= b. */
int func_001438F0(u64 a, u64 b)
{
    return !(func_00125400(a, b) > 0);
}

/* 0x00143920, 0x20 bytes, matching. a > b. */
int func_00143920(u64 a, u64 b)
{
    return func_00125400(a, b) > 0;
}

/* 0x00143940, 0x24 bytes, matching. a >= b. */
int func_00143940(u64 a, u64 b)
{
    return !(func_00125400(a, b) < 0);
}

/* ---- libpad -------------------------------------------------------------------------------- */

/* One opened port/slot (0x1C bytes, 4 slots per port, 0x70 per port). */
typedef struct {
    u8 *buffer;      /* +0x00 the caller's two 0x80-byte frames (64-byte aligned) */
    u32 *request;    /* +0x04 request block sent to the IOP by DMA (0x20 bytes) */
    u32 iop_addr;    /* +0x08 IOP address of the two request slots */
    int dma_id;      /* +0x0C last DMA transfer id (0 = none) */
    int open;        /* +0x10 */
    int unk14;       /* +0x14 */
    int unk18;       /* +0x18 */
} PadSlot;

typedef struct {
    void *src;
    u32 dest;
    int size;
    int attr;
} PadDma;            /* sceSifDmaData */

#define PAD_SLOT(port, slot) ((PadSlot *)(0x00574B10 + (port) * 0x70 + (slot) * 0x1C))
#define PAD_REQUESTS 0x00574C00            /* request blocks: + port * 0x80 + slot * 0x20 */
#define PAD_CLIENT0 ((void *)0x00574AC0)   /* RPC client of padman 0x80000100 */
#define PAD_CLIENT1 ((void *)0x00574AE8)   /* RPC client of padman 0x80000101 */
#define PAD_BOUND0 (*(int *)0x00574AE4)
#define PAD_BOUND1 (*(int *)0x00574B0C)
#define PAD_CMD ((int *)0x00574D00)        /* RPC buffer (0x80 bytes, sent and received) */
#define PAD_GP (*(u32 *)0x00574D80)        /* gp for the interrupt callback */
#define PAD_INIT (*(int *)0x00406690)
#define PAD_DEBUG (*(int *)0x00406694)     /* print errors */
#define PAD_CALLBACK (*(void (**)(int))0x00406698)
#define PAD_MODE (*(int *)0x0040669C)      /* word sent with the init command */

/* Frame fields (0x80 bytes each, two per slot). */
#define FRAME_COUNT(f) (*(int *)((f) + 0x58))
#define FRAME_SIZE(f) (*(int *)((f) + 0x60))
#define FRAME_STATE(f) ((f)[0x70])
#define FRAME_REQ_STATE(f) ((f)[0x71])
#define FRAME_OK(f) ((f)[0x72])

static u32 pad_read_gp(void)
{
    u32 gp;

    __asm__ volatile("move %0, $gp" : "=r"(gp));
    return gp;
}

static void pad_write_gp(u32 gp)
{
    __asm__ volatile("move $gp, %0" : : "r"(gp));
}

static int pad_call(void)
{
    return func_0012BD28(PAD_CLIENT0, 1, 0, PAD_CMD, 0x80, PAD_CMD, 0x80, 0, 0);
}

/* 0x001708A8, 0x14C bytes. scePadInit: binds the two padman RPC servers (retrying after a busy
 * wait), checks padman's version is 4.x (prints both versions otherwise and fails), then sets
 * the library up. */
int func_001708A8(int mode)
{
    int r;
    int i;

    (void)mode;
    if (PAD_INIT == 0) {
        for (;;) {
            func_0012BB48(PAD_CLIENT0, 0x80000100, 0);
            if (PAD_BOUND0 != 0)
                break;
            for (i = 0x10000; i != -1; i--)
                __asm__ volatile("nop");
        }
        for (;;) {
            func_0012BB48(PAD_CLIENT1, 0x80000101, 0);
            if (PAD_BOUND1 != 0)
                break;
            for (i = 0x10000; i != -1; i--)
                __asm__ volatile("nop");
        }
        {
            int ver = func_00171DB0();

            if ((ver >> 8) != 4) {
                if (PAD_DEBUG != 0) {
                    func_0012AAC8("libpad: Module version mismatch ");
                    func_0012AAC8("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, ver >> 8, ver & 0xFF);
                }
                return 0;
            }
        }
    }
    r = func_00170A40();
    PAD_INIT = 1;
    return r;
}

/* 0x001709F8, 0x48 bytes. SIF command handler 0x80000019: calls the pad callback with the
 * packet's word 3 (under the gp saved for it), then re-enables interrupts. */
void func_001709F8(void *packet, void *arg)
{
    void (*cb)(int) = PAD_CALLBACK;

    (void)arg;
    if (cb != 0) {
        u32 gp = pad_read_gp();

        pad_write_gp(PAD_GP);
        cb(((int *)packet)[3]);
        pad_write_gp(gp);
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}

/* 0x00170A40, 0xF4 bytes. Library set-up: slots of ports 0-1 closed, init command (0x10) sent
 * with the mode word, callback cleared and the SIF handler installed; answers the server's
 * result. */
int func_00170A40(void)
{
    int i;
    int di;

    for (i = 3; i >= 0; i--) {
        PadSlot *a = PAD_SLOT(0, 3 - i);
        PadSlot *b = PAD_SLOT(1, 3 - i);

        a->open = 0;
        a->unk18 = 0;
        a->unk14 = 0;
        b->open = 0;
        b->unk18 = 0;
        b->unk14 = 0;
    }
    PAD_CMD[4] = 0;
    PAD_CMD[0] = 0x10;
    PAD_CMD[5] = PAD_MODE;
    if (pad_call() < 0)
        return 0;
    PAD_CALLBACK = 0;
    di = func_00131EA0();
    func_0012AF28(0x80000019, func_001709F8, 0);
    if (di == 1)
        func_00131EF0();
    return PAD_CMD[3];
}

/* 0x00170B38, 0xAC bytes. scePadEnd: end command (0x0F), SIF handler removed; the library is
 * marked closed when the server answers 1. */
int func_00170B38(void)
{
    int r;

    if (PAD_INIT == 0)
        return 1;
    func_00171E80(0);
    PAD_CMD[0] = 0xF;
    if (pad_call() < 0)
        return 0;
    func_0012AFA0(0x80000019);
    r = PAD_CMD[3];
    if (r == 1)
        PAD_INIT = 0;
    PAD_MODE = 0;
    return r;
}

/* 0x00170BE8, 0x114 bytes. Sends a slot's request block to the IOP by DMA (alternating between
 * its two IOP slots by the block's counter), when the previous transfer is over; 1 if sent. */
int func_00170BE8(int port, int slot)
{
    PadSlot *e = PAD_SLOT(port, slot);
    u32 *req = e->request;

    if (e->dma_id == 0 || func_00128180(e->dma_id) < 0) {
        u32 n = req[0] + 1;
        u32 dest = PAD_SLOT(port, slot)->iop_addr + (n & 1) * 0x20;
        PadDma dma;
        u32 id;

        req[0] = n;
        func_001286D8(req, (u8 *)req + 0x1F);
        dma.src = req;
        dma.dest = dest;
        dma.size = 0x20;
        dma.attr = 0;
        id = func_001281A0(&dma, 1);
        if (id != 0) {
            PAD_SLOT(port, slot)->dma_id = id;
            return 1;
        }
    }
    if (PAD_DEBUG != 0)
        func_0012AAC8("libpad: sceSifSetDma faild\n");
    return 0;
}

/* 0x00170D00, 0x1E4 bytes. scePadPortOpen: `buffer` (64-byte aligned, two 0x80-byte frames) is
 * reset and given to padman (command 1); the slot keeps its buffer, request block and IOP
 * address. Answers the server's result, 0 on errors. */
int func_00170D00(int port, int slot, u8 *buffer)
{
    PadSlot *e;
    u8 *f;
    u32 *req;
    int iop;
    int i;

    if (((u32)buffer & 0x3F) != 0) {
        if (PAD_DEBUG != 0)
            func_0012AAC8("libpad: buffer addr is not 64 byte align. %08x\n", buffer);
        return 0;
    }
    if (PAD_SLOT(port, slot)->open == 1) {
        if (PAD_DEBUG != 0)
            func_0012AAC8("libpad: pad port is already open [%d][%d]\n", port, slot);
        return 0;
    }
    f = buffer;
    for (i = 1; i >= 0; i--) {
        FRAME_COUNT(f) = 0;
        FRAME_STATE(f) = 5;
        FRAME_REQ_STATE(f) = 2;
        f[0x67] = 0;
        func_0011ED38(f, 0xFF, 0x20);
        FRAME_SIZE(f) = 0;
        f += 0x80;
    }
    PAD_CMD[0] = 1;
    PAD_CMD[1] = port;
    PAD_CMD[2] = slot;
    PAD_CMD[4] = (int)buffer;
    if (pad_call() < 0)
        return 0;
    e = PAD_SLOT(port, slot);
    req = (u32 *)(PAD_REQUESTS + port * 0x80 + slot * 0x20);
    iop = PAD_CMD[5];
    e->open = 1;
    req[0] = 0;
    e->dma_id = 0;
    e->iop_addr = iop;
    e->buffer = buffer;
    e->request = req;
    return PAD_CMD[3];
}

/* 0x00170EE8, 0xB8 bytes. scePadPortClose: close command (0x0E) for an open slot. */
int func_00170EE8(int port, int slot)
{
    PadSlot *e = PAD_SLOT(port, slot);

    if (e->open == 0)
        return 0;
    PAD_CMD[0] = 0xE;
    PAD_CMD[1] = port;
    PAD_CMD[2] = slot;
    PAD_CMD[4] = 1;
    if (pad_call() < 0)
        return 0;
    e->open = 0;
    return PAD_CMD[3];
}

/* 0x00170FA0, 0x158 bytes. The newer of a slot's two frames (by their counters), with
 * interrupts off and the cache synced; copied to `copy` (0x80 bytes) when given. */
u8 *func_00170FA0(int port, int slot, u8 *copy)
{
    int di = func_00131EA0();
    u8 *buf = PAD_SLOT(port, slot)->buffer;
    int newer;

    func_001286D8(buf, buf + 0xFF);
    newer = FRAME_COUNT(buf) < FRAME_COUNT(buf + 0x80);
    if (copy != 0) {
        const u8 *from = buf + newer * 0x80;
        int i;

        for (i = 0; i < 0x80; i++)
            copy[i] = from[i];
    }
    if (di == 1)
        func_00131EF0();
    return buf + newer * 0x80;
}

/* 0x00171150, 0x74 bytes. scePadRead: copies the newest frame's data (its size at +0x60) to
 * `data`; answers the size (0 when the slot is closed). */
int func_00171150(int port, int slot, u8 *data)
{
    u8 f[0x80];

    if (PAD_SLOT(port, slot)->open == 0)
        return 0;
    func_00170FA0(port, slot, f);
    func_0011EB80(data, f, FRAME_SIZE(f));
    return FRAME_SIZE(f);
}

/* 0x001711C8, 0x78 bytes. scePadGetState: the newest frame's state; stable (6) while a request
 * is busy (2) reads as 5; 99 when the slot is closed. */
int func_001711C8(int port, int slot)
{
    u8 f[0x80];

    if (PAD_SLOT(port, slot)->open == 0)
        return 0x63;
    func_00170FA0(port, slot, f);
    if (FRAME_STATE(f) == 6 && FRAME_REQ_STATE(f) == 2)
        return 5;
    return FRAME_STATE(f);
}

/* 0x00171278, 0xB4 bytes. scePadSetReqState: writes the request state of the newest frame (and
 * writes it back from the cache). */
int func_00171278(int port, int slot, int state)
{
    int di;
    u8 *f;

    if (PAD_SLOT(port, slot)->open == 0)
        return 0;
    di = func_00131EA0();
    f = func_00170FA0(port, slot, 0);
    FRAME_REQ_STATE(f) = (u8)state;
    func_001286D8(f, f + 0x7F);
    if (di == 1)
        func_00131EF0();
    return 1;
}

/* 0x00171330, 0x58 bytes. scePadGetReqState: the newest frame's request state (0 when closed). */
int func_00171330(int port, int slot)
{
    if (PAD_SLOT(port, slot)->open == 0)
        return 0;
    return FRAME_REQ_STATE(func_00170FA0(port, slot, 0));
}

/* 0x00171728, 0xB4 bytes. scePadSetMainMode: command 6 (mode offset, lock); when accepted the
 * request state becomes busy (2). Answers the server's result. */
int func_00171728(int port, int slot, int offs, int lock)
{
    int r;

    PAD_CMD[3] = offs;
    PAD_CMD[4] = lock;
    PAD_CMD[0] = 6;
    PAD_CMD[1] = port;
    PAD_CMD[2] = slot;
    if (pad_call() < 0)
        return 0;
    r = PAD_CMD[5];
    if (r == 1) {
        func_00171278(port, slot, 2);
        r = PAD_CMD[5];
    }
    return r;
}

/* 0x001717E0, 0xC8 bytes. scePadSetActDirect: when the newest frame allows it (+0x72 == 1),
 * puts the 6 actuator bytes into the request block and sends it; 1 if sent. */
int func_001717E0(int port, int slot, u8 *data)
{
    u8 f[0x80];
    u32 *req;
    int i;

    func_00170FA0(port, slot, f);
    if (FRAME_OK(f) != 1)
        return 0;
    req = PAD_SLOT(port, slot)->request;
    for (i = 0; i < 6; i++)
        ((u8 *)req)[0xC + i] = data[i];
    req[1] = 1;
    req[2] = 6;
    return func_00170BE8(port, slot) == 1;
}

#endif /* SW2E_PC */
