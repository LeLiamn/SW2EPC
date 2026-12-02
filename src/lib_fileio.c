/*
 * lib_fileio.c - libkernl file I/O client: the EE side of the IOP file system RPC (sceRead,
 * sceWrite, sceIoctl, sceIoctl2, sceRemove, sceMkdir, sceRmdir, sceFormat, sceAdddrv, sceDeldrv,
 * sceDopen, sceDclose, sceDread, sceGetstat, sceChstat, sceRename, sceChdir, sceSync, sceMount,
 * sceUmount, sceLseek64, sceDevctl, sceSymlink).
 *
 * Sony SDK / newlib library code linked into the executable, decompiled by reading the original
 * machine code (Ghidra + R5900 extension, checked against the disassembly). Built for the PS2
 * only: the PC port replaces these libraries (port/sw2e/).
 *
 * Every call fills the request buffer at 0x565E00 (+0 semaphore the IOP signals when done,
 * negated for a no-wait call; +4 EE address of the result; +8 result size; +0xC.. parameters),
 * sends it with sceSifCallRpc to the client at 0x567500 (reply word at 0x566A40, read uncached),
 * then waits on the semaphore. EE file descriptors index a table of 32 x 0x10-byte entries at
 * 0x567300 (+0 IOP descriptor, +4 open mode: 0x8000 = no-wait, 0x20000000 = buffer needs no cache
 * write-back; 0 = free).
 */

#define SW2E_FILE_LIB_FILEIO_C
#define SW2E_PS2_ONLY
#include "sw2e_mem.h"
#include "sw2e_protos.h"

#ifndef SW2E_PC

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

/* Library state. */
#define IO_ASYNC_SEMAS ((volatile int *)0x00403AD8) /* 32 semaphores of pending no-wait calls (-1 = free) */
#define IO_REPLY_INDEX (*(volatile int *)0x00403B58) /* index of the current 0x440-byte reply area? */
#define IO_READY (*(volatile int *)0x00403B5C)      /* library initialised */
#define IO_CALL_SEMA (*(volatile int *)0x00403B64)  /* one RPC at a time (func_0012CB40 / func_0012CB70) */
#define IO_FD_SEMA (*(volatile int *)0x00403B68)    /* descriptor table lock */
#define IO_ASYNC_SEMA (*(volatile int *)0x00403B6C) /* lock of IO_ASYNC_SEMAS */

#define IO_IOCTL_ARG (*(void *volatile *)0x00565DC8) /* last sceIoctl argument */
#define IO_REQ ((volatile u8 *)0x00565E00)          /* request buffer */
#define IO_REQ_W(off) (*(volatile int *)(IO_REQ + (off)))
#define IO_REQ_B(off) (IO_REQ[(off)])
#define IO_REPLY ((void *)0x00566A40)               /* sceSifCallRpc receive buffer */
#define IO_REPLY_UNCACHED (*(volatile int *)0x20566A40)
#define IO_FD_TABLE 0x00567300
#define IO_CLIENT ((void *)0x00567500)              /* SifRpcClientData */

#define IO_NOWAIT 0x8000
#define IO_NOCACHE 0x20000000

#define IO_ERR_BADF (-9)
#define IO_ERR_RPC (-11)
#define IO_ERR_RANGE (-7)
#define IO_ERR_INVAL (-22)
#define IO_ERR_NOFD (-19)

/* Semaphore parameters for CreateSema (ee_sema_t). */
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    const char *option;
} IoSemaParam;

/* EE file descriptor entry (0x567300 + fd * 0x10). */
typedef struct {
    int iop_fd;
    u32 mode;
    int pad[2];
} IoFd;

/* Kernel syscall stubs and other library functions (not in sw2e_protos.h). */
int func_00127DE0(IoSemaParam *param);  /* CreateSema (syscall 0x40) */
int func_00127DF0(int sema);            /* DeleteSema (syscall 0x41) */
int func_00127E00(int sema);            /* SignalSema (syscall 0x42) */
int func_00127E20(int sema);            /* WaitSema (syscall 0x44) */
void func_0011EB80(void *dst, const void *src, int n); /* memcpy */
void func_0012B2F0(const void *addr, int size); /* D-cache write-back + invalidate of a range */
int func_0012C5D0(void *client, int fno, int mode, volatile void *send, int ssize, void *recv,
                  int rsize, void *end, void *end_arg, int no_retry); /* sceSifCallRpc, retried */
IoFd *func_0012C6C0(int fd);            /* descriptor entry, 0 when fd >= 32 */
IoFd *func_0012C548(void);              /* takes a free descriptor entry (mode 0x10000000), or 0 */
int func_0012CB40(void);                /* takes IO_CALL_SEMA (callers pass the function number in a0) */
void func_0012CB70(void);               /* gives IO_CALL_SEMA back */
void func_0012CC68(void);               /* initialises the library */

#define IO_LOCK(fno) func_0012CB40()

/* This packet. */
int func_0012D7B0(int fd, void *buf, int size);
int func_0012DA20(int fd, const void *buf, int size);
int func_0012DCE0(int fd, int cmd, void *arg);
int func_0012E068(int fd, int cmd, const void *arg, u32 arglen, void *buf, u32 buflen);
int func_0012E250(const char *path, int fno);
int func_0012E400(const char *path);
int func_0012E420(const char *path, int mode);
int func_0012E5D8(const char *path);
int func_0012E5F8(const char *dev, const char *blockdev, const void *arg, int arglen);
int func_0012E878(void *driver);
int func_0012E9A8(const char *name);
int func_0012E9C8(const char *path);
int func_0012EA90(int fd);
int func_0012EBF8(int fd, void *dirent);
int func_0012ED50(const char *path, void *stat);
int func_0012EF08(const char *path, const void *stat, u32 mask);
int func_0012F158(const char *oldpath, const char *newpath);
int func_0012F360(const char *path);
int func_0012F380(const char *dev, int flag);
int func_0012F530(const char *fsname, const char *devname, int flag, const void *arg, int arglen);
int func_0012F7B0(const char *fsname);
long long func_0012F7D0(int fd, long long offset, int whence);
int func_0012FA10(const char *name, int cmd, const void *arg, u32 arglen, void *buf, u32 buflen);
int func_0012FCB8(const char *oldpath, const char *newpath);

/* Creates the completion semaphore of a call (max 1, starts at 0, named in the option field). */
static int io_new_sema(const char *name)
{
    IoSemaParam param;

    param.count = 0; /* left unset by the original */
    param.max_count = 1;
    param.init_count = 0;
    param.option = name;
    return func_00127DE0(&param);
}

/* Copies a path into the request at off: returns its length, or 0x400 when it does not fit
 * (the caller then terminates it). */
static int io_copy_path(int off, const char *path)
{
    int i = 0;

    IO_REQ_B(off) = path[0];
    if (IO_REQ_B(off) != 0) {
        for (i = 1; i < 0x400; i++) {
            char c = path[i];

            IO_REQ_B(off + i) = c;
            if (c == 0)
                break;
        }
    }
    return i;
}

/* No-wait call: records the request's semaphore in the pending list and negates it in the
 * request (the IOP then signals it without the caller waiting). */
static void io_queue_async(void)
{
    int i;

    func_00127E20(IO_ASYNC_SEMA);
    if (IO_ASYNC_SEMAS[0] == -1) {
        IO_ASYNC_SEMAS[0] = IO_REQ_W(0);
        IO_REQ_W(0) = -IO_REQ_W(0);
    } else {
        for (i = 1; i < 0x20; i++) {
            if (IO_ASYNC_SEMAS[i] == -1) {
                IO_ASYNC_SEMAS[i] = IO_REQ_W(0);
                IO_REQ_W(0) = -IO_REQ_W(0);
                break;
            }
        }
    }
    func_00127E00(IO_ASYNC_SEMA);
}

/* Sends the request (function fno, ssize bytes), releases the call lock and waits for the IOP:
 * returns *result, or -11 when the RPC failed. */
static int io_call_wait(int fno, int ssize, int sema, int *result)
{
    int ok;

    if (func_0012C5D0(IO_CLIENT, fno, 0, IO_REQ, ssize, IO_REPLY, 4, 0, 0, 0) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return IO_ERR_RPC;
    }
    ok = IO_REPLY_UNCACHED;
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return IO_ERR_RPC;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result[0];
}

/* Index of a descriptor entry. */
static int io_fd_index(IoFd *e)
{
    return ((u8 *)e - (u8 *)IO_FD_TABLE) >> 4;
}

/* 0x0012D7B0, 0x26C bytes. sceRead: reads size bytes of descriptor fd into buf (RPC 2). A no-wait
 * descriptor returns 0 at once; otherwise returns the IOP result (-9 bad descriptor, -11 RPC
 * failure). */
int func_0012D7B0(int fd, void *buf, int size)
{
    IoFd *e;
    u32 mode;
    int async;
    int sema;
    int ok;
    int result[4];

    e = func_0012C6C0(fd);
    IO_LOCK(2);
    if (IO_READY == 0 || e == 0 || (mode = e->mode) == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    IO_REQ_W(0xC) = e->iop_fd;
    IO_REQ_W(0x1C) = io_fd_index(e);
    async = mode & IO_NOWAIT;
    *(void **)(IO_REQ + 0x10) = buf;
    IO_REQ_W(0x14) = size;
    sema = io_new_sema("SceStdioReadSema");
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    if (async != 0)
        io_queue_async();
    if ((mode & IO_NOCACHE) == 0)
        func_0012B2F0(buf, size);
    func_0012B2F0((void *)IO_REQ, 0x20);
    if (func_0012C5D0(IO_CLIENT, 2, 0, IO_REQ, 0x20, IO_REPLY, 4, 0, 0, async) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return IO_ERR_RPC;
    }
    ok = IO_REPLY_UNCACHED;
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return IO_ERR_RPC;
    }
    if (async != 0) {
        func_00127DF0(sema);
        return 0;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result[0];
}

/* 0x0012DA20, 0x2C0 bytes. sceWrite: writes size bytes of buf to descriptor fd (RPC 3). The bytes
 * before the first 16-byte boundary of buf travel inside the request (+0x18 count, +0x1C data,
 * read uncached); the IOP DMAs the rest. Same results as sceRead. */
int func_0012DA20(int fd, const void *buf, int size)
{
    IoFd *e;
    u32 mode;
    u32 addr;
    int async;
    int sema;
    int head;
    int i;
    int ok;
    int result[4];

    e = func_0012C6C0(fd);
    IO_LOCK(3);
    if (IO_READY == 0 || e == 0 || (mode = e->mode) == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    addr = PS2_ADDR(buf);
    IO_REQ_W(0xC) = e->iop_fd;
    IO_REQ_W(0x2C) = io_fd_index(e);
    async = mode & IO_NOWAIT;
    IO_REQ_W(0x14) = size;
    IO_REQ_W(0x10) = addr;
    sema = io_new_sema("SceStdioWriteSema");
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    if (async != 0)
        io_queue_async();
    if ((addr & 0xF) == 0)
        head = 0;
    else
        head = (addr & ~0xF) - (addr - 0x10);
    if (size < head)
        head = size;
    if ((mode & IO_NOCACHE) == 0)
        func_0012B2F0(buf, size);
    IO_REQ_W(0x18) = head;
    for (i = 0; i < head; i++)
        IO_REQ_B(0x1C + i) = ((volatile u8 *)PS2_PTR(addr | 0x20000000))[i];
    if (func_0012C5D0(IO_CLIENT, 3, 0, IO_REQ, 0x30, IO_REPLY, 4, 0, 0, async) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return IO_ERR_RPC;
    }
    ok = IO_REPLY_UNCACHED;
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return IO_ERR_RPC;
    }
    if (async != 0) {
        func_00127DF0(sema);
        return 0;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result[0];
}

/* 0x0012DCE0, 0x388 bytes. sceIoctl: cmd 1 = are no-wait calls pending (*arg = 1/0), cmd 2/3 =
 * 32/64-bit value of the current reply area; other commands go to the IOP (RPC 5) with 0x400
 * bytes copied from arg. */
int func_0012DCE0(int fd, int cmd, void *arg)
{
    IoFd *e;
    int sema;
    int i;
    int result[4];

    e = func_0012C6C0(fd);
    IO_LOCK(5);
    IO_IOCTL_ARG = arg;
    if (IO_READY == 0)
        func_0012CC68();
    if (e == 0 || e->mode == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    IO_REQ_W(0x414) = 0;
    IO_REQ_W(0x418) = 0;
    if (cmd == 2) {
        *(u32 *)arg = *(volatile u32 *)PS2_PTR((IO_REPLY_INDEX * 0x440 + 0x566A90) | 0x20000000);
    } else if (cmd == 1) {
        func_00127E20(IO_ASYNC_SEMA);
        i = 0;
        if (IO_ASYNC_SEMAS[0] == -1) {
            for (i = 1; i < 0x20; i++) {
                if (IO_ASYNC_SEMAS[i] != -1)
                    break;
            }
        }
        if (i == 0x20)
            *(int *)IO_IOCTL_ARG = 0;
        else
            *(int *)IO_IOCTL_ARG = 1;
        func_00127E00(IO_ASYNC_SEMA);
    } else if (cmd == 3) {
        *(u64 *)arg = *(volatile u64 *)PS2_PTR((IO_REPLY_INDEX * 0x440 + 0x566A90) | 0x20000000);
    } else {
        IO_REQ_W(0xC) = e->iop_fd;
        IO_REQ_W(0x10) = cmd;
        if (arg == 0) {
            IO_REQ_W(0x41C) = 0;
        } else {
            IO_REQ_W(0x41C) = 0x400;
            for (i = 0; i < 0x400; i++)
                IO_REQ_B(0x14 + i) = ((u8 *)arg)[i];
        }
        sema = io_new_sema("SceStdioIoctlSema");
        IO_REQ_W(8) = 4;
        *(int **)(IO_REQ + 4) = result;
        IO_REQ_W(0) = sema;
        func_0012B2F0((void *)IO_REQ, 0x420);
        return io_call_wait(5, 0x420, sema, result);
    }
    func_0012CB70();
    return 0;
}

/* 0x0012E068, 0x1E8 bytes. sceIoctl2: IOP ioctl with arglen bytes of input (copied into the
 * request) and an output buffer of buflen bytes (RPC 0x1A); both at most 0x400 (else -22). */
int func_0012E068(int fd, int cmd, const void *arg, u32 arglen, void *buf, u32 buflen)
{
    IoFd *e;
    int sema;
    int result[4];

    e = func_0012C6C0(fd);
    IO_LOCK(0x1A);
    if (IO_READY == 0)
        func_0012CC68();
    if (e == 0 || e->mode == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        func_0012CB70();
        return IO_ERR_INVAL;
    }
    if (arg == 0)
        IO_REQ_W(0x41C) = 0;
    else
        func_0011EB80((void *)(IO_REQ + 0x14), arg, arglen);
    IO_REQ_W(0xC) = e->iop_fd;
    IO_REQ_W(0x10) = cmd;
    IO_REQ_W(0x41C) = arglen;
    sema = io_new_sema("SceStdioIoctl2Sema");
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0x418) = buflen;
    IO_REQ_W(8) = 4;
    IO_REQ_W(0) = sema;
    *(void **)(IO_REQ + 0x414) = buf;
    func_0012B2F0((void *)IO_REQ, 0x420);
    return io_call_wait(0x1A, 0x420, sema, result);
}

/* 0x0012E250, 0x1B0 bytes. Common call taking one path (at +0xC, at most 0x3FF characters) for
 * IOP function fno (remove 6, rmdir 8, dopen 9, deldrv 0x10, chdir 0x12, umount 0x15). */
int func_0012E250(const char *path, int fno)
{
    int len;
    int sema;
    int result[4];

    IO_LOCK(fno);
    if (IO_READY == 0)
        func_0012CC68();
    len = io_copy_path(0xC, path);
    if (len == 0x400) {
        IO_REQ_B(0x40B) = 0;
        len = 0x3FF;
    }
    sema = io_new_sema("SceStdioCCodeSema");
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    return io_call_wait(fno, len + 0xD, sema, result);
}

/* 0x0012E400, 0x1C bytes, matching. sceRemove: deletes a file. */
int func_0012E400(const char *path)
{
    return func_0012E250(path, 6);
}

/* 0x0012E420, 0x1B8 bytes. sceMkdir: creates directory path with mode (RPC 7). */
int func_0012E420(const char *path, int mode)
{
    int len;
    int sema;
    int result[4];

    IO_LOCK(7);
    if (IO_READY == 0)
        func_0012CC68();
    len = io_copy_path(0x10, path);
    if (len == 0x400) {
        IO_REQ_B(0x40F) = 0;
        len = 0x3FF;
    }
    IO_REQ_W(0xC) = mode;
    sema = io_new_sema("SceStdioMkdirSema");
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    return io_call_wait(7, len + 0x11, sema, result);
}

/* 0x0012E5D8, 0x1C bytes, matching. sceRmdir: deletes a directory. */
int func_0012E5D8(const char *path)
{
    return func_0012E250(path, 8);
}

/* 0x0012E5F8, 0x280 bytes. sceFormat: formats device dev on block device blockdev (may be 0)
 * with arglen bytes of arguments (RPC 0xE; more than 0x400 bytes -> -7). */
int func_0012E5F8(const char *dev, const char *blockdev, const void *arg, int arglen)
{
    int i;
    int sema;
    int result[4];

    IO_LOCK(0xE);
    if (IO_READY == 0)
        func_0012CC68();
    if (io_copy_path(0xC, dev) == 0x400)
        IO_REQ_B(0x40B) = 0;
    if (blockdev == 0) {
        IO_REQ_B(0x40C) = 0;
    } else if (io_copy_path(0x40C, blockdev) == 0x400) {
        IO_REQ_B(0x80B) = 0;
    }
    if (arglen > 0x400) {
        func_0012CB70();
        return IO_ERR_RANGE;
    }
    for (i = 0; i < arglen; i++)
        IO_REQ_B(0x80C + i) = ((const u8 *)arg)[i];
    IO_REQ_W(0xC0C) = arglen;
    sema = io_new_sema("SceStdioFormatSema");
    IO_REQ_W(8) = 4;
    IO_REQ_W(0) = sema;
    *(int **)(IO_REQ + 4) = result;
    func_0012B2F0((void *)IO_REQ, 0xC10);
    return io_call_wait(0xE, 0xC10, sema, result);
}

/* 0x0012E878, 0x12C bytes. sceAdddrv: adds an IOP device driver (RPC 0xF; driver = its address). */
int func_0012E878(void *driver)
{
    int sema;
    int result[4];

    IO_LOCK(0xF);
    if (IO_READY == 0)
        func_0012CC68();
    *(void **)(IO_REQ + 0xC) = driver;
    sema = io_new_sema("SceStdioAddDrvSema");
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    return io_call_wait(0xF, 0x10, sema, result);
}

/* 0x0012E9A8, 0x1C bytes, matching. sceDeldrv: removes an IOP device driver by name. */
int func_0012E9A8(const char *name)
{
    return func_0012E250(name, 0x10);
}

/* 0x0012E9C8, 0xC8 bytes. sceDopen: opens a directory; returns the EE descriptor, -19 when the
 * table is full, or the IOP error (the entry is freed again). */
int func_0012E9C8(const char *path)
{
    IoFd *e;
    int r;

    IO_LOCK(9);
    if (IO_READY == 0)
        func_0012CC68();
    func_0012CB70();
    e = func_0012C548();
    if (e == 0)
        return IO_ERR_NOFD;
    r = func_0012E250(path, 9);
    if (r < 0) {
        func_00127E20(IO_FD_SEMA);
        e->mode = 0;
    } else {
        func_00127E20(IO_FD_SEMA);
        e->iop_fd = r;
        r = io_fd_index(e);
    }
    func_00127E00(IO_FD_SEMA);
    return r;
}

/* 0x0012EA90, 0x164 bytes. sceDclose: closes a directory (RPC 0xA) and frees the entry once the
 * request is sent; returns 0 or a negative error. */
int func_0012EA90(int fd)
{
    IoFd *e;
    int sema;
    int ok;
    int result[4];

    e = func_0012C6C0(fd);
    IO_LOCK(0xA);
    if (IO_READY == 0 || e == 0 || e->mode == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    IO_REQ_W(0xC) = e->iop_fd;
    sema = io_new_sema("SceStdioDcloseSema");
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    if (func_0012C5D0(IO_CLIENT, 0xA, 0, IO_REQ, 0x14, IO_REPLY, 4, 0, 0, 0) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return IO_ERR_RPC;
    }
    e->mode = 0;
    ok = IO_REPLY_UNCACHED;
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return IO_ERR_RPC;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    if (result[0] >= 0)
        result[0] = 0;
    return result[0];
}

/* 0x0012EBF8, 0x154 bytes. sceDread: reads the next directory entry into dirent (RPC 0xB). */
int func_0012EBF8(int fd, void *dirent)
{
    IoFd *e;
    int sema;
    int ok;
    int result[4];

    e = func_0012C6C0(fd);
    IO_LOCK(0xB);
    if (IO_READY == 0 || e == 0 || e->mode == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    IO_REQ_W(0xC) = e->iop_fd;
    *(void **)(IO_REQ + 0x10) = dirent;
    sema = io_new_sema("SceStdioDreadSema");
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    if (func_0012C5D0(IO_CLIENT, 0xB, 0, IO_REQ, 0x20, IO_REPLY, 4, 0, 0, 0) < 0) {
        func_00127E20(sema); /* original waits here instead of deleting the semaphore */
        func_0012CB70();
        return IO_ERR_RPC;
    }
    ok = IO_REPLY_UNCACHED;
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return IO_ERR_RPC;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result[0];
}

/* 0x0012ED50, 0x1B4 bytes. sceGetstat: the IOP writes the status of path into stat (RPC 0xC). */
int func_0012ED50(const char *path, void *stat)
{
    int len;
    int sema;
    int result[4];

    IO_LOCK(0xC);
    if (IO_READY == 0)
        func_0012CC68();
    len = io_copy_path(0x10, path);
    if (len == 0x400) {
        IO_REQ_B(0x40F) = 0;
        len = 0x3FF;
    }
    *(void **)(IO_REQ + 0xC) = stat;
    sema = io_new_sema("SceStdioGetstatSema");
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    return io_call_wait(0xC, len + 0x11, sema, result);
}

/* 0x0012EF08, 0x24C bytes. sceChstat: changes the status fields of path selected by mask from the
 * 64-byte stat (RPC 0xD; stat at +0x10, path at +0x50). */
int func_0012EF08(const char *path, const void *stat, u32 mask)
{
    int len;
    int i;
    int sema;
    int result[4];

    IO_LOCK(0xD);
    if (IO_READY == 0)
        func_0012CC68();
    len = io_copy_path(0x50, path);
    if (len == 0x400) {
        IO_REQ_B(0x44F) = 0;
        len = 0x3FF;
    }
    for (i = 0; i < 0x40; i++)
        IO_REQ_B(0x10 + i) = ((const u8 *)stat)[i];
    IO_REQ_W(0xC) = mask;
    sema = io_new_sema("SceStdioChstatSema");
    IO_REQ_W(8) = 4;
    IO_REQ_W(0) = sema;
    *(int **)(IO_REQ + 4) = result;
    func_0012B2F0((void *)IO_REQ, 0x450);
    return io_call_wait(0xD, len + 0x51, sema, result);
}

/* 0x0012F158, 0x208 bytes. sceRename: renames oldpath to newpath (RPC 0x11). */
int func_0012F158(const char *oldpath, const char *newpath)
{
    int sema;
    int result[4];

    IO_LOCK(0x11);
    if (IO_READY == 0)
        func_0012CC68();
    if (io_copy_path(0xC, oldpath) == 0x400)
        IO_REQ_B(0x40B) = 0;
    if (io_copy_path(0x40C, newpath) == 0x400)
        IO_REQ_B(0x80B) = 0;
    sema = io_new_sema("SceStdioRenameSema");
    IO_REQ_W(8) = 4;
    IO_REQ_W(0) = sema;
    *(int **)(IO_REQ + 4) = result;
    func_0012B2F0((void *)IO_REQ, 0x80C);
    return io_call_wait(0x11, 0x80C, sema, result);
}

/* 0x0012F360, 0x1C bytes, matching. sceChdir: changes the IOP current directory. */
int func_0012F360(const char *path)
{
    return func_0012E250(path, 0x12);
}

/* 0x0012F380, 0x1AC bytes. sceSync: flushes device dev (RPC 0x13; flag at +0x10, name at +0x14). */
int func_0012F380(const char *dev, int flag)
{
    int sema;
    int result[4];

    IO_LOCK(0x13);
    if (IO_READY == 0)
        func_0012CC68();
    if (io_copy_path(0x14, dev) == 0x400)
        IO_REQ_B(0x413) = 0;
    IO_REQ_W(0x10) = flag;
    sema = io_new_sema("SceStdioSyncSema");
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    return io_call_wait(0x13, 0x414, sema, result);
}

/* 0x0012F530, 0x280 bytes. sceMount: mounts block device devname as file system fsname with flag
 * and arglen bytes of arguments (RPC 0x14; more than 0x400 bytes -> -7). */
int func_0012F530(const char *fsname, const char *devname, int flag, const void *arg, int arglen)
{
    int i;
    int sema;
    int result[4];

    IO_LOCK(0x14);
    if (IO_READY == 0)
        func_0012CC68();
    if (io_copy_path(0xC, fsname) == 0x400)
        IO_REQ_B(0x40B) = 0;
    if (io_copy_path(0x40C, devname) == 0x400)
        IO_REQ_B(0x80B) = 0;
    if (arglen > 0x400) {
        func_0012CB70();
        return IO_ERR_RANGE;
    }
    for (i = 0; i < arglen; i++)
        IO_REQ_B(0x80C + i) = ((const u8 *)arg)[i];
    IO_REQ_W(0xC0C) = flag;
    IO_REQ_W(0xC10) = arglen;
    sema = io_new_sema("SceStdioMountSema");
    IO_REQ_W(8) = 4;
    IO_REQ_W(0) = sema;
    *(int **)(IO_REQ + 4) = result;
    func_0012B2F0((void *)IO_REQ, 0xC14);
    return io_call_wait(0x14, 0xC14, sema, result);
}

/* 0x0012F7B0, 0x1C bytes, matching. sceUmount: unmounts a file system. */
int func_0012F7B0(const char *fsname)
{
    return func_0012E250(fsname, 0x15);
}

/* 0x0012F7D0, 0x23C bytes. sceLseek64: moves the position of descriptor fd (RPC 0x16, 64-bit
 * offset at +0x10, whence +0x18, 8-byte result). A no-wait descriptor returns 0 at once. */
long long func_0012F7D0(int fd, long long offset, int whence)
{
    IoFd *e;
    u32 mode;
    int async;
    int sema;
    int ok;
    long long result[2];

    e = func_0012C6C0(fd);
    IO_LOCK(0x16);
    if (IO_READY == 0 || e == 0 || (mode = e->mode) == 0) {
        func_0012CB70();
        return IO_ERR_BADF;
    }
    IO_REQ_W(0xC) = e->iop_fd;
    *(volatile long long *)(IO_REQ + 0x10) = offset;
    IO_REQ_W(0x18) = whence;
    IO_REQ_W(0x1C) = io_fd_index(e);
    async = mode & IO_NOWAIT;
    sema = io_new_sema("SceStdioLseek64Sema");
    IO_REQ_W(8) = 8;
    *(long long **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    if (async != 0)
        io_queue_async();
    if (func_0012C5D0(IO_CLIENT, 0x16, 0, IO_REQ, 0x20, IO_REPLY, 4, 0, 0, async) < 0) {
        func_00127DF0(sema);
        func_0012CB70();
        return IO_ERR_RPC;
    }
    ok = IO_REPLY_UNCACHED;
    func_0012CB70();
    if (ok == 0) {
        func_00127DF0(sema);
        return IO_ERR_RPC;
    }
    if (async != 0) {
        func_00127DF0(sema);
        return 0;
    }
    func_00127E20(sema);
    func_00127DF0(sema);
    return result[0];
}

/* 0x0012FA10, 0x2A8 bytes. sceDevctl: device control on name with arglen bytes of input and a
 * buflen-byte output buffer (RPC 0x17; both at most 0x400, else -22). Command 0x4601 (arg = {?,
 * count +4, buffer +8, unit size +0xC}) is sent as RPC 0x1C after writing back the buffer; a zero
 * count returns 0 at once, a zero unit size -22. */
int func_0012FA10(const char *name, int cmd, const void *arg, u32 arglen, void *buf, u32 buflen)
{
    u32 i;
    int fno;
    int sema;
    int result[4];

    IO_LOCK(0x17);
    if (IO_READY == 0)
        func_0012CC68();
    if (io_copy_path(0xC, name) == 0x400)
        IO_REQ_B(0x40B) = 0;
    if (arglen > 0x400 || buflen > 0x400) {
        func_0012CB70();
        return IO_ERR_INVAL;
    }
    if (cmd == 0x4601) {
        if (*(const int *)((const u8 *)arg + 4) == 0) {
            func_0012CB70();
            return 0;
        }
        if (*(const int *)((const u8 *)arg + 0xC) == 0) {
            func_0012CB70();
            return IO_ERR_INVAL;
        }
    }
    for (i = 0; i < arglen; i++)
        IO_REQ_B(0x40C + i) = ((const u8 *)arg)[i];
    IO_REQ_W(0x810) = arglen;
    IO_REQ_W(0x80C) = cmd;
    sema = io_new_sema("SceStdioDevctlSema");
    IO_REQ_W(0x818) = buflen;
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    IO_REQ_W(0) = sema;
    *(void **)(IO_REQ + 0x814) = buf;
    if (cmd == 0x4601) {
        fno = 0x1C;
        func_0012B2F0(PS2_PTR(*(const u32 *)((const u8 *)arg + 8)),
                      *(const int *)((const u8 *)arg + 4) * *(const int *)((const u8 *)arg + 0xC));
    } else {
        fno = 0x17;
    }
    func_0012B2F0((void *)IO_REQ, 0x81C);
    return io_call_wait(fno, 0x81C, sema, result);
}

/* 0x0012FCB8, 0x1F8 bytes. sceSymlink: makes newpath a symbolic link to oldpath (RPC 0x18; the
 * original takes the call lock with function number 0x11). */
int func_0012FCB8(const char *oldpath, const char *newpath)
{
    int sema;
    int result[4];

    IO_LOCK(0x11);
    if (IO_READY == 0)
        func_0012CC68();
    if (io_copy_path(0xC, oldpath) == 0x400)
        IO_REQ_B(0x40B) = 0;
    if (io_copy_path(0x40C, newpath) == 0x400)
        IO_REQ_B(0x80B) = 0;
    sema = io_new_sema("SceStdioSymlinkSema");
    IO_REQ_W(0) = sema;
    IO_REQ_W(8) = 4;
    *(int **)(IO_REQ + 4) = result;
    return io_call_wait(0x18, 0x80C, sema, result);
}

#endif /* SW2E_PC */
