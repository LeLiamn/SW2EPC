/*
 * ps2_pad.c - Sony's pad library (libpad: pad...) for the PC build, on platform->pad_read().
 *
 * A pad the platform reports as connected is "stable" at once, already in DualShock 2 mode with
 * pressures (0x79): the game's set-up steps (analog mode locked, pressure mode, actuators)
 * succeed at the first try. padRead fills the 32-byte report in the PS2 format:
 *   [0] 0 = ok, [1] 0x79 (analog, pressure), [2..3] buttons, active low (PS2 bit order),
 *   [4] right X, [5] right Y, [6] left X, [7] left Y, [8..19] the 12 pressures.
 * Generic for PS2 games.
 */
#include <stdlib.h>
#include <string.h>
#include "upp.h"

extern const upp_platform *sw2e_platform;
#define P sw2e_platform

enum { PAD_STATE_DISCONN = 0, PAD_STATE_STABLE = 6 };
enum { PAD_RSTAT_COMPLETE = 0 };

/* ---- scripted input (debugging, runs without a window) ----
 * --opt sw2e.input=FRAME:BUTTON[+BUTTON...],... presses the buttons on pad 1 for 6 frames from
 * that frame (the runtime's frame count), e.g. "600:left,700:cross,900:start". With the option
 * set, pad 1 is connected even without a window. --opt sw2e.input_hold=N holds each press N
 * frames instead (for screens where the game runs slower than the display and misses short
 * presses). */
static const struct { const char *name; unsigned short bit; } g_names[] = {
    { "select", UPP_BTN_SELECT }, { "l3", UPP_BTN_L3 }, { "r3", UPP_BTN_R3 }, { "start", UPP_BTN_START },
    { "up", UPP_BTN_UP }, { "right", UPP_BTN_RIGHT }, { "down", UPP_BTN_DOWN }, { "left", UPP_BTN_LEFT },
    { "l2", UPP_BTN_L2 }, { "r2", UPP_BTN_R2 }, { "l1", UPP_BTN_L1 }, { "r1", UPP_BTN_R1 },
    { "triangle", UPP_BTN_TRIANGLE }, { "circle", UPP_BTN_CIRCLE }, { "cross", UPP_BTN_CROSS },
    { "square", UPP_BTN_SQUARE },
};

static unsigned short scripted(int *active)
{
    static const char *script;
    static int read, hold = 6;
    unsigned long long now;
    unsigned short held = 0;
    const char *s;

    if (!read) {
        read = 1;
        script = P->option_string("sw2e.input", "");
        hold = (int)P->option_number("sw2e.input_hold", 6);
        if (hold < 1)
            hold = 1;
        if (script && *script)
            P->log(2, "pad: scripted input \"%s\"", script);
    }
    *active = script && *script;
    if (!*active)
        return 0;
    now = P->frame_count();
    for (s = script; *s; ) {
        unsigned long long f = 0;
        unsigned short bits = 0;

        while (*s >= '0' && *s <= '9')
            f = f * 10 + (unsigned long long)(*s++ - '0');
        if (*s == ':')
            s++;
        for (;;) {
            size_t i, n = 0;

            while (s[n] && s[n] != '+' && s[n] != ',')
                n++;
            for (i = 0; i < sizeof(g_names) / sizeof(g_names[0]); i++)
                if (strlen(g_names[i].name) == n && strncmp(s, g_names[i].name, n) == 0)
                    bits |= g_names[i].bit;
            s += n;
            if (*s != '+')
                break;
            s++;
        }
        if (now >= f && now < f + (unsigned long long)hold)
            held |= bits;
        if (*s == ',')
            s++;
    }
    return held;
}

/* The buttons named in `s` (n characters, "cross" or "up+cross"). */
static unsigned short button_bits(const char *s, size_t n)
{
    unsigned short bits = 0;

    while (n > 0) {
        size_t i, k = 0;

        while (k < n && s[k] != '+')
            k++;
        for (i = 0; i < sizeof(g_names) / sizeof(g_names[0]); i++)
            if (strlen(g_names[i].name) == k && strncmp(s, g_names[i].name, k) == 0)
                bits |= g_names[i].bit;
        s += k;
        n -= k;
        if (n > 0) {
            s++;
            n--;
        }
    }
    return bits;
}

/* --opt sw2e.input_on=RULE;RULE... (debugging): RULE = ADDR=VALUE[&ADDR=VALUE...]:BUTTONS,...
 * with hex PS2 addresses of 32-bit game words (ADDR.b: a byte) and decimal values; ADDR>VALUE,
 * ADDR<VALUE and ADDR!VALUE (not equal) compare instead of matching. While a rule's words all hold
 * * their values, its buttons are pressed in turn (each for sw2e.input_on_hold frames, default
 * sw2e.input_hold, then released
 * as long), instead of the frame-timed script. The first matching rule wins. */
static int conditional(unsigned short *held)
{
    static const char *rules;
    static int read, hold = 6;
    extern unsigned char *sw2e_ram;
    unsigned long long now;
    const char *r;

    if (!read) {
        read = 1;
        rules = P->option_string("sw2e.input_on", "");
        hold = (int)P->option_number("sw2e.input_on_hold", P->option_number("sw2e.input_hold", 6));
        if (hold < 1)
            hold = 1;
    }
    if (!rules || !*rules || !sw2e_ram)
        return 0;
    now = P->frame_count();
    for (r = rules; *r; ) {
        const char *end = strchr(r, ';'), *colon;
        int match = 1;

        if (!end)
            end = r + strlen(r);
        colon = memchr(r, ':', (size_t)(end - r));
        if (colon) {
            const char *c = r;

            while (c < colon) {
                char *e;
                unsigned long a = strtoul(c, &e, 16);
                long v = 0, w;
                int byte = 0;
                char op = '=';

                if (e[0] == '.' && e[1] == 'b') {          /* ADDR.b: an unsigned byte */
                    byte = 1;
                    e += 2;
                }
                if (*e == '=' || *e == '>' || *e == '<' || *e == '!') {
                    op = *e;
                    v = strtol(e + 1, &e, 10);
                }
                if (a + 4 > 0x02000000ul) {
                    match = 0;
                } else {
                    w = byte ? (long)sw2e_ram[a] : (long)*(const int *)(sw2e_ram + a);
                    if (op == '=' ? w != v : op == '>' ? w <= v : op == '<' ? w >= v : w == v)
                        match = 0;
                }
                c = *e == '&' ? e + 1 : colon;
            }
            if (match) {
                const char *b = colon + 1;
                size_t count = 1, k, pick;
                const char *q;

                for (q = b; q < end; q++)
                    if (*q == ',')
                        count++;
                pick = (size_t)(now / (unsigned long long)(2 * hold)) % count;
                for (k = 0; k < pick; k++)
                    b = strchr(b, ',') + 1;
                q = memchr(b, ',', (size_t)(end - b));
                *held = now % (unsigned long long)(2 * hold) < (unsigned long long)hold
                            ? button_bits(b, (size_t)((q ? q : end) - b)) : 0;
                return 1;
            }
        }
        r = *end ? end + 1 : end;
    }
    return 0;
}

/* The platform's pad, with the scripted buttons on pad 1. */
static void read_pad(int port, upp_pad *p)
{
    int active;
    unsigned short held = scripted(&active), cond;

    if (port == 0 && conditional(&cond)) {
        held = cond;
        active = 1;
    }

    P->pad_read(port, p);
    if (port == 0 && active) {
        if (!p->connected) {
            memset(p, 0, sizeof(*p));
            p->connected = 1;
            p->lx = p->ly = p->rx = p->ry = 0x80;
        }
        p->buttons |= held;
        if (P->option_number("sw2e.input_stick", 0) != 0) {
            /* scripted directions also push the left stick (the battle moves with the stick) */
            if (held & UPP_BTN_UP)
                p->ly = 0x00;
            else if (held & UPP_BTN_DOWN)
                p->ly = 0xFF;
            if (held & UPP_BTN_LEFT)
                p->lx = 0x00;
            else if (held & UPP_BTN_RIGHT)
                p->lx = 0xFF;
        }
    }
}

static int connected(int port)
{
    upp_pad p;

    if (port < 0 || port > 1)
        return 0;
    read_pad(port, &p);
    return p.connected;
}

int func_001708A8(int a) { (void)a; return 1; }                     /* padInit */
void func_00171E18(int a) { (void)a; }                              /* (after padInit) */
int func_00170B38(void) { return 1; }                               /* padEnd */
int func_00170D00(int port, int slot, unsigned char *buffer) { (void)port; (void)slot; (void)buffer; return 1; }   /* padPortOpen */
int func_00170EE8(int port, int slot) { (void)port; (void)slot; return 1; }      /* padPortClose */

/* padGetState(port, slot) */
int func_001711C8(int port, int slot)
{
    (void)slot;
    return connected(port) ? PAD_STATE_STABLE : PAD_STATE_DISCONN;
}

int func_00171330(int port, int slot) { (void)port; (void)slot; return PAD_RSTAT_COMPLETE; }   /* padGetReqState */
int func_00171728(int port, int slot, int mode, int lock) { (void)port; (void)slot; (void)mode; (void)lock; return 1; }   /* padSetMainMode */
int func_00171AE0(int port, int slot) { (void)port; (void)slot; return 1; }      /* padInfoPressMode: supported */
int func_00171B60(int port, int slot) { (void)port; (void)slot; return 1; }      /* padEnterPressMode */
int func_001718A8(int port, int slot, unsigned char *align) { (void)port; (void)slot; (void)align; return 1; }   /* padSetActAlign */

/* padSetActDirect(port, slot, levels): motor 0 (small, on/off) and motor 1 (big, 0-255) */
int func_001717E0(int port, int slot, unsigned char *levels)
{
    (void)slot;
    P->pad_rumble(port, levels[0] != 0, levels[1]);
    return 1;
}

/* padRead(port, slot, data): the 32-byte report; its size, or 0 without a pad */
int func_00171150(int port, int slot, unsigned char *data)
{
    upp_pad p;
    unsigned int raw;

    (void)slot;
    memset(data, 0, 32);
    if (port < 0 || port > 1)
        return 0;
    read_pad(port, &p);
    if (!p.connected)
        return 0;
    raw = ~(unsigned int)p.buttons & 0xFFFF;
    data[0] = 0;
    data[1] = 0x79;
    data[2] = raw & 0xFF;
    data[3] = raw >> 8;
    data[4] = p.rx;
    data[5] = p.ry;
    data[6] = p.lx;
    data[7] = p.ly;
    memcpy(data + 8, p.pressure, 12);
    return 32;
}
