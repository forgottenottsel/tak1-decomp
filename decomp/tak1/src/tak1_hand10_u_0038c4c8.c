/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The text console of the development host, reached through a socket. */
typedef struct {
    volatile s32 socket;
    volatile s32 send_left; /* 0x04: bytes of the packet still to send */
    volatile s32 received;  /* 0x08: bytes of the packet received so far */
    volatile s32 sending;            /* 0x0c */
    u8 *send_at;            /* 0x10: the next byte to send */
    u8 *receive_at;         /* 0x14: the packet being received */
    void *ring;             /* 0x18: holds typed text */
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
    u8 *read_at;
    u8 *write_at;
} Ring;

extern void av1_fn_0038d220(const char *fmt, ...);               /* printf */
extern s32 av1_fn_00390648(s32 socket, void *at, u16 n);      /* receives */
extern s32 av1_fn_00390680(s32 socket, void *at, u16 n);      /* sends */
extern void av1_fn_0038c448(void *ring);                         /* steps past the byte just written */
extern const char av1_g_0041f668[];
extern const char av1_g_0041f690[]; /* "TTY: receive error" */
extern const char av1_g_0041f6a8[];
extern const char av1_g_0041f6c0[];

#define PACKET_ROOM 0x140
#define HEADER 12

enum { RECEIVE = 1, RECEIVE_MORE, SEND, SENT };

/* Called by the socket driver when the console can go on. */
void func_0038C4C8(s32 event, s32 n, void *arg) {
    Tty *tty = (Tty *)arg;
    Packet *packet;
    s32 sent;

    switch (event) {
    case RECEIVE:
    case RECEIVE_MORE:
        if (n != 0) {
            if ((u32)(tty->received + n) > PACKET_ROOM) av1_fn_0038d220(av1_g_0041f668);
            n = av1_fn_00390648(tty->socket, tty->receive_at + tty->received, (u16)n);
            if (n < 0) av1_fn_0038d220(av1_g_0041f690);
            tty->received += n;
        } else { /* the packet is complete */
            packet = (Packet *)(void *)tty->receive_at;
            for (n = HEADER; n < packet->size; n++) {
                *((Ring *)tty->ring)->write_at = tty->receive_at[n];
                av1_fn_0038c448(tty->ring);
            }
            tty->received = 0;
        }
        break;
    case SEND:
        sent = av1_fn_00390680(tty->socket, tty->send_at, (u16)tty->send_left);
        if (sent < 0) {
            av1_fn_0038d220(av1_g_0041f6a8, sent);
            tty->sending = 0;
        } else {
            tty->send_at += sent;
            tty->send_left -= sent;
        }
        break;
    case SENT:
        if (tty->send_left != 0) av1_fn_0038d220(av1_g_0041f6c0, tty->send_left);
        tty->sending = 0;
        break;
    }
}
