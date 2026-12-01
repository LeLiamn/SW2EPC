/*
 * small_missing.c - small functions the generator left out because their callers declare them in
 * different ways (pointer or int results, missing arguments): getters of fixed objects, field
 * setters and wrappers. Written by hand from the machine code; the callers were brought in line.
 */

#define SW2E_FILE_SMALL_MISSING_C
#include "sw2e_mem.h"
#include "sw2e_protos.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 g_00747930[];                 /* Empire relations state (reward cards) */
extern u8 g_007A219C[], g_007A21B0[], g_007A21C4[], g_007A21D8[], g_007A21EC[], g_007A2200[];
extern u8 g_007A2214[], g_007A2228[], g_007A223C[], g_007A2264[], g_007A2278[], g_007A228C[];
extern u8 g_007A22A0[];                 /* window animation records, 0x14 bytes each */
extern u8 g_00772674[], g_00772678[];
extern u8 g_005BBF18[];                 /* battle text files: [0] system, [1] scenario */
extern int g_0045D2F0;                  /* ($gp -0x7900) */

/* 0x0017E060, 0x1C bytes. Plays a music track once. */
void func_0017E060(int track)
{
    func_0017DF30(track, 1);
}

/* 0x0021A630, 0xC bytes. */
u8 *func_0021A630(void)
{
    return g_00747930;
}

/* 0x0022A000, 0xC bytes. */
void func_0022A000(u32 *o, int v)
{
    o[0] = v;
    o[2] = 0;
}

/* 0x0022A1F0, 0x10 bytes. */
void func_0022A1F0(u8 *o, int a, int b, int c)
{
    *(int *)(o + 4) = a;
    *(int *)(o + 8) = b;
    *(int *)(o + 0xC) = c;
}

/* 0x0022CD70, 0x28 bytes. */
int func_0022CD70(u8 *a, u8 *b)
{
    return func_0022C690(g_0045D2F0, PS2_ADDR(a), (unsigned long long *)b);
}

/* 0x0022F450, 0x54 bytes. Text number `text` of the scenario text file, into `to`. */
void func_0022F450(char *to, u16 text)
{
    u8 *file = PS2_PTR(*(u32 *)(g_005BBF18 + 4));

    if (text < *(u32 *)file)
        func_0022F120(g_005BBF18, (u8 *)to, file + ((u32 *)(file + 4))[text], 0, 0);
}

/* 0x0022F4B0, 0x54 bytes. The same from the system text file. */
void func_0022F4B0(char *to, u16 text)
{
    u8 *file = PS2_PTR(*(u32 *)g_005BBF18);

    if (text < *(u32 *)file)
        func_0022F120(g_005BBF18, (u8 *)to, file + ((u32 *)(file + 4))[text], 0, 0);
}

/* 0x002454E0, 0x24 bytes. A unit hit by a fire attack: burning (flag 8), 500 frames. */
void func_002454E0(u8 *u, u8 *hit)
{
    (void)hit;
    u[0x19E] = (u[0x19E] & ~8) | 8;
    *(u16 *)(u + 0x15E) = 500;
}

/* 0x00245510, 0xC bytes. A unit hit by a stunning attack: 500 frames. */
void func_00245510(u8 *u, u8 *hit)
{
    (void)hit;
    *(u16 *)(u + 0x192) = 500;
}

/* 0x002872B0, 0x24 bytes. */
void func_002872B0(void)
{
    g_00772674[0] = 0;
    g_00772674[1] = 0;
    g_00772674[2] = 0;
    *(int *)g_00772678 = 0;
}

/* 0x0029D200, 0xC bytes. */
u32 func_0029D200(u8 *state, u32 i)
{
    return state[i + 0xD];
}

/* 0x002A85C0, 0x8 bytes. */
int func_002A85C0(int officer)
{
    (void)officer;
    return 0;
}

/* 0x002D6F80, 0x8 bytes. */
int func_002D6F80(u16 a, u16 b)
{
    (void)a;
    (void)b;
    return 0;
}

/* 0x002D6F90, 0x8 bytes. */
int func_002D6F90(u16 a, u8 *o, u8 *pos, int side, u32 f)
{
    (void)a;
    (void)o;
    (void)pos;
    (void)side;
    (void)f;
    return 0;
}

/* 0x002EE530-0x002EE600: the window animation records. */
u8 *func_002EE530(void) { return g_007A22A0; }
u8 *func_002EE540(void) { return g_007A219C; }
u8 *func_002EE550(void) { return g_007A21B0; }
u8 *func_002EE560(void) { return g_007A21C4; }
u8 *func_002EE570(void) { return g_007A21D8; }
u8 *func_002EE580(void) { return g_007A21EC; }
u8 *func_002EE590(void) { return g_007A2200; }
u8 *func_002EE5A0(void) { return g_007A2214; }
u8 *func_002EE5B0(void) { return g_007A2228; }
u8 *func_002EE5C0(void) { return g_007A223C; }
u8 *func_002EE5D0(void) { return g_007A228C; }
u8 *func_002EE5F0(void) { return g_007A2264; }
u8 *func_002EE600(void) { return g_007A2278; }

/* 0x00380E80, 0x24 bytes. Draws a picture at full strength. */
void func_00380E80(int pic, int o, int x, int y)
{
    func_00380EB0(1.0f, pic, o, x, y, 0);
}
