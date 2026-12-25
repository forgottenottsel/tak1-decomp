/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The text console of the development host, reached through a socket. */
typedef struct {
    volatile s32 socket;
    volatile s32 send_left; /* 0x04: bytes of the packet still to send */
    s32 received;           /* 0x08: bytes of the packet received so far */
    volatile s32 sending;            /* 0x0c */
    s32 send_at;            /* 0x10: the next byte to send */
    s32 receive_at;         /* 0x14: the packet being received */
    s32 ring;             /* 0x18: holds typed text */
} Tty;

typedef struct {
    u16 size; /* of the packet, header included */
    u16 reserved;
    u16 protocol;
    s8 from;
    s8 to;
    s32 node;
    u8 text[1]; /* 0x0c */
} Packet;

typedef struct {
    s32 size;
    volatile s32 count; /* bytes held */
    s32 read_at; /* u8 * */
    s32 write_at; /* u8 * */
} Ring;

extern u8 av1_g_0045a3d0[]; /* the console */
#define TTY ((Tty *)(void *)av1_g_0045a3d0)
extern u8 av1_g_0045a400[]; /* the packet to send */
extern s32 av1_fn_00390218(void); /* interrupts off */
extern void av1_fn_00390260(void); /* and on */
extern s32 av1_fn_003905f0(s32 socket, s8 to);
extern void av1_fn_00390620(s32 socket); /* lets the driver go on */

#define UNCACHED 0x20000000
#define HEADER 12
#define MOST_TEXT 256

/* Sends text to the console and waits until it is gone; returns how much of it was taken. */
s32 func_0038C660(const char *text, s32 n) {
    Packet *packet;
    char *to;
    s32 size = 0;
    s32 taken = 0;

    if (TTY->sending) return -1;
    av1_fn_00390218();
    TTY->sending = 1;
    packet = (Packet *)PS2_PTR(PS2_ADDR(av1_g_0045a400) | UNCACHED);
    TTY->send_at = PS2_ADDR((u8 *)packet);
    to = (char *)packet->text;
    while (--n != -1) {
        if (*text == '\n') { /* becomes CR LF */
            *to++ = '\r';
            if (++size >= MOST_TEXT) break;
        }
        *to++ = *text++;
        size++;
        taken++;
        if (size >= MOST_TEXT) break;
    }
    TTY->send_left = size + HEADER;
    packet->size = (u16)TTY->send_left;
    if (av1_fn_003905f0(TTY->socket, packet->to) < 0) {
        TTY->sending = 0;
        av1_fn_00390260();
        return -1;
    }
    while (TTY->sending) av1_fn_00390620(TTY->socket);
    av1_fn_00390260();
    return taken;
}
