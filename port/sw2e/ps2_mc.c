/*
 * ps2_mc.c - Sony's memory card library (libmc: sceMc...) for the PC build.
 *
 * The card in port 0 is made of the platform's save folders (upp_platform save_*): one
 * memory-card style folder per save ("BESLES-54624-------0"), the game's own files in it
 * (icon.sys, icon.ico, the data file). Port 1 has no card. Generic for PS2 games.
 *
 * Files are read whole when opened and kept in memory; a file written to is stored when it is
 * closed (or flushed): save_begin(folder) + save_write(file) + save_end(1). save_begin starts
 * from a copy of the folder's files, so each file is replaced on its own, and a crash leaves
 * either the old file or the new one.
 *
 * Option sw2e.memcard=false: no card in either port (every request answers -11), as before the
 * save folders existed (the scripted test runs answer that start-up message).
 *
 * The game passes names and buffers as native pointers here (StateSave.c's request runner
 * 0x0022D9C0 converts its PS2 addresses).
 */
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "upp.h"

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

/* sceMcInit: 0 = ok */
int func_00141348(void)
{
    return 0;
}

/* ---- the card ---- */

#define MC_NO_CARD (-11)            /* in the range the game reads as "no card" (status 0), see func_0022D7C0 */
#define MC_NOT_FOUND (-4)
#define MC_CLUSTERS 8000            /* an 8 MB card: free space in 1 KB clusters */
#define MC_MAX_FILES 8
#define MC_CREAT 0x200
#define MC_TRUNC 0x400

static int card_on(int port)
{
    static int on = -1;

    if (on < 0)
        on = P->option_bool("sw2e.memcard", 1) && P->save_list != 0;
    return on && port == 0;
}

typedef struct {
    int used;
    char folder[64];
    char file[64];
    unsigned char *data;
    size_t size, cap, pos;
    int dirty;
} McFile;

static McFile g_files[MC_MAX_FILES];
static char g_made[16][64];          /* folders made by Mkdir (the store may list empty ones or not) */
static int g_new_card = 1;           /* the first GetInfo answers "a new card" (-1), as the library does */

/* "/FOLDER/FILE", "FOLDER/FILE" or "FOLDER" -> its parts; 0 = a name too long */
static int split(const char *name, char *folder, char *file)
{
    const char *s = name, *slash;
    size_t n;

    while (*s == '/')
        s++;
    slash = strchr(s, '/');
    n = slash ? (size_t)(slash - s) : strlen(s);
    if (n == 0 || n >= 64)
        return 0;
    memcpy(folder, s, n);
    folder[n] = 0;
    file[0] = 0;
    if (slash) {
        s = slash + 1;
        n = strlen(s);
        if (n >= 64)
            return 0;
        memcpy(file, s, n + 1);
    }
    return 1;
}

static int folder_exists(const char *folder)
{
    upp_save_info list[64];
    int i, n;

    for (i = 0; i < 16; i++)
        if (strcmp(g_made[i], folder) == 0)
            return 1;
    n = P->save_list(list, 64);
    for (i = 0; i < n && i < 64; i++)
        if (strcmp(list[i].folder, folder) == 0)
            return 1;
    return 0;
}

/* PS2 wildcards: '?' one character, '*' any run */
static int match(const char *p, const char *s)
{
    if (*p == 0)
        return *s == 0;
    if (*p == '*')
        return match(p + 1, s) || (*s && match(p, s + 1));
    if (*s && (*p == '?' || *p == *s))
        return match(p + 1, s + 1);
    return 0;
}

static int store(McFile *f)
{
    int ok;

    if (!f->dirty)
        return 0;
    ok = P->save_begin(f->folder);
    if (ok)
        ok = P->save_write(f->file, f->data ? (const void *)f->data : (const void *)"", f->size);
    if (P->save_end(ok) == 0)
        ok = 0;
    f->dirty = 0;
    return ok ? 0 : -5;
}

/* ---- requests: like the real library, a request only starts the command; sceMcSync gives
 * its result ---- */

static int g_cmd;                    /* the command under way (0: none) */
static int g_result;

static int start(int cmd, int result)
{
    if (g_cmd != 0)
        return -0xC8;                /* busy */
    g_cmd = cmd;
    g_result = result;
    return 0;
}

/* sceMcGetInfo(port, slot, type, free, format) */
int func_00141EB8(int port, int slot, int *type, int *free_, int *format)
{
    upp_save_info list[64];
    long long used = 0;
    int i, n, r;

    (void)slot;
    if (!card_on(port)) {
        if (type)
            *type = 0;
        if (free_)
            *free_ = 0;
        if (format)
            *format = 0;
        return start(1, MC_NO_CARD);
    }
    n = P->save_list(list, 64);
    for (i = 0; i < n && i < 64; i++)
        used += 2 + (long long)((list[i].size + 1023) / 1024);   /* a folder entry + its files */
    if (type)
        *type = 2;                   /* a PS2 card */
    if (free_)
        *free_ = used >= MC_CLUSTERS ? 0 : (int)(MC_CLUSTERS - used);
    if (format)
        *format = 1;
    r = g_new_card ? -1 : 0;
    g_new_card = 0;
    return start(1, r);
}

/* sceMcOpen(port, slot, name, mode): a descriptor */
int func_00141758(int port, int slot, const char *name, int mode)
{
    char folder[64], file[64];
    McFile *f = 0;
    long long size;
    int i;

    (void)slot;
    if (!card_on(port))
        return start(2, MC_NO_CARD);
    if (!name || !split(name, folder, file) || file[0] == 0 || !folder_exists(folder))
        return start(2, MC_NOT_FOUND);
    for (i = 0; i < MC_MAX_FILES; i++)
        if (!g_files[i].used) {
            f = &g_files[i];
            break;
        }
    if (!f)
        return start(2, -7);         /* too many open files */
    size = P->save_read(folder, file, 0, 0);
    if (size < 0 && !(mode & MC_CREAT))
        return start(2, MC_NOT_FOUND);
    memset(f, 0, sizeof(*f));
    strcpy(f->folder, folder);
    strcpy(f->file, file);
    if (size > 0 && !(mode & MC_TRUNC)) {
        f->data = malloc((size_t)size);
        if (!f->data)
            return start(2, -5);
        f->size = f->cap = (size_t)P->save_read(folder, file, f->data, (size_t)size);
    }
    f->dirty = size < 0 || (mode & MC_TRUNC) != 0;     /* a created or emptied file is stored at close */
    f->used = 1;
    return start(2, i);
}

/* sceMcMkdir(port, slot, name) */
int func_00141880(int port, int slot, const char *name)
{
    char folder[64], file[64];
    int i, ok;

    (void)slot;
    if (!card_on(port))
        return start(0xB, MC_NO_CARD);
    if (!name || !split(name, folder, file) || file[0] != 0)
        return start(0xB, MC_NOT_FOUND);
    if (folder_exists(folder))
        return start(0xB, MC_NOT_FOUND);         /* the library's "exists" answer */
    ok = P->save_begin(folder);
    if (P->save_end(ok) == 0)
        ok = 0;
    if (!ok)
        return start(0xB, -5);
    for (i = 0; i < 16; i++)
        if (g_made[i][0] == 0) {
            strcpy(g_made[i], folder);
            break;
        }
    return start(0xB, 0);
}

static McFile *fd_file(int fd)
{
    if (fd < 0 || fd >= MC_MAX_FILES || !g_files[fd].used)
        return 0;
    return &g_files[fd];
}

/* sceMcClose(fd) */
int func_001418B8(int fd)
{
    McFile *f = fd_file(fd);
    int r;

    if (!f)
        return start(3, MC_NO_CARD);
    r = store(f);
    free(f->data);
    memset(f, 0, sizeof(*f));
    return start(3, r);
}

/* sceMcSeek(fd, offset, origin): the new position */
int func_00141978(int fd, int offset, int origin)
{
    McFile *f = fd_file(fd);
    long long pos;

    if (!f)
        return start(4, MC_NO_CARD);
    pos = origin == 0 ? offset : origin == 1 ? (long long)f->pos + offset : (long long)f->size + offset;
    if (pos < 0)
        pos = 0;
    f->pos = (size_t)pos;
    return start(4, (int)pos);
}

/* sceMcRead(fd, buffer, size): bytes read */
int func_00141B08(int fd, void *buffer, int size)
{
    McFile *f = fd_file(fd);
    size_t n;

    if (!f || size < 0)
        return start(5, MC_NO_CARD);
    n = f->pos < f->size ? f->size - f->pos : 0;
    if (n > (size_t)size)
        n = (size_t)size;
    if (n)
        memcpy(buffer, f->data + f->pos, n);
    f->pos += n;
    return start(5, (int)n);
}

/* sceMcWrite(fd, buffer, size): bytes written */
int func_00141C20(int fd, const void *buffer, int size)
{
    McFile *f = fd_file(fd);
    size_t end;

    if (!f || size < 0)
        return start(6, MC_NO_CARD);
    end = f->pos + (size_t)size;
    if (end > f->cap) {
        size_t cap = f->cap ? f->cap : 0x4000;
        unsigned char *d;

        while (cap < end)
            cap *= 2;
        d = realloc(f->data, cap);
        if (!d)
            return start(6, -5);
        f->data = d;
        f->cap = cap;
    }
    if (f->pos > f->size)
        memset(f->data + f->size, 0, f->pos - f->size);
    memcpy(f->data + f->pos, buffer, (size_t)size);
    f->pos = end;
    if (end > f->size)
        f->size = end;
    f->dirty = 1;
    return start(6, size);
}

/* the 64-byte sceMcTblGetDir entry */
typedef struct {
    unsigned char create[8], modify[8];
    unsigned int size;
    unsigned short attr, reserve1;
    unsigned int reserve2, pda;
    char name[32];
} McDirEntry;

static void mc_time(unsigned char *t, long long when)
{
    time_t w = (time_t)when + 9 * 3600;           /* the card keeps Japan time */
    struct tm *g = gmtime(&w);

    memset(t, 0, 8);
    if (!g)
        return;
    t[1] = (unsigned char)g->tm_sec;
    t[2] = (unsigned char)g->tm_min;
    t[3] = (unsigned char)g->tm_hour;
    t[4] = (unsigned char)g->tm_mday;
    t[5] = (unsigned char)(g->tm_mon + 1);
    t[6] = (unsigned char)((g->tm_year + 1900) & 0xFF);
    t[7] = (unsigned char)((g->tm_year + 1900) >> 8);
}

static void dir_entry(McDirEntry *e, const char *name, unsigned int size, int dir, long long mtime)
{
    memset(e, 0, sizeof(*e));
    mc_time(e->create, mtime);
    mc_time(e->modify, mtime);
    e->size = size;
    e->attr = dir ? 0x8427 : 0x8497;
    strncpy(e->name, name, 31);
}

/* sceMcGetDir(port, slot, name, mode, max, table): how many entries match. Folder patterns
 * ("/BESLES-54624-------?") list the saves; "FOLDER/pattern" lists the files the game writes
 * (icon.sys, icon.ico and the file named after the folder). */
int func_001420A8(int port, int slot, const char *name, unsigned int mode, int max, void *table)
{
    upp_save_info list[64];
    char folder[64], file[64];
    McDirEntry *out = table;
    int i, n, k = 0;

    (void)slot;
    (void)mode;
    if (!card_on(port))
        return start(0xD, MC_NO_CARD);
    if (!name || !split(name, folder, file))
        return start(0xD, 0);
    n = P->save_list(list, 64);
    if (file[0] == 0) {
        for (i = 0; i < n && i < 64 && k < max; i++)
            if (match(folder, list[i].folder))
                dir_entry(&out[k++], list[i].folder, 0, 1, list[i].mtime);
        for (i = 0; i < 16 && k < max; i++) {
            int j, listed = 0;

            for (j = 0; j < n && j < 64; j++)
                listed |= strcmp(list[j].folder, g_made[i]) == 0;
            if (g_made[i][0] && !listed && match(folder, g_made[i]))
                dir_entry(&out[k++], g_made[i], 0, 1, (long long)time(0));
        }
    } else {
        const char *names[3] = { "icon.sys", "icon.ico", folder };
        long long mtime = (long long)time(0);

        for (i = 0; i < n && i < 64; i++)
            if (strcmp(list[i].folder, folder) == 0)
                mtime = list[i].mtime;
        for (i = 0; i < 3 && k < max; i++) {
            long long size = P->save_read(folder, names[i], 0, 0);

            if (size >= 0 && match(file, names[i]))
                dir_entry(&out[k++], names[i], (unsigned int)size, 0, mtime);
        }
    }
    return start(0xD, k);
}

/* sceMcFormat(port, slot): the card is always formatted; nothing is erased */
int func_001423C8(int port, int slot)
{
    (void)slot;
    return start(0x10, card_on(port) ? 0 : MC_NO_CARD);
}

/* sceMcFlush(fd) */
int func_001425B8(int fd)
{
    McFile *f = fd_file(fd);

    if (!f)
        return start(0xA, MC_NO_CARD);
    return start(0xA, store(f));
}

/* sceMcSync(mode, cmd, result): 1 = the command is over, -1 = none under way */
int func_00141D98(int mode, int *cmd, int *result)
{
    (void)mode;
    if (g_cmd == 0)
        return -1;
    if (cmd)
        *cmd = g_cmd;
    if (result)
        *result = g_result;
    g_cmd = 0;
    return 1;
}
