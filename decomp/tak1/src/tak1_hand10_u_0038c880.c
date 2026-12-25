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
    u8 *volatile receive_at;         /* 0x14: the packet being received */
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
extern u8 av1_g_0045a540[]; /* the packet to receive */
extern void av1_fn_0038b6e0(s32 a);
extern s32 av1_fn_003905a0(u16 protocol, void *arg, void (*handler)(s32 event, s32 n, void *arg)); /* opens a socket */
extern void av1_fn_0038c4c8(s32 event, s32 n, void *arg);
extern void *av1_fn_0038c420(s32 size); /* makes a ring */

#define UNCACHED 0x20000000
#define PROTOCOL 0x210 /* console text */
#define RING_SIZE 256

/* Opens the text console; returns 0 when there is no host. */
s32 func_0038C880(void) {
    Packet *packet;

    av1_fn_0038b6e0(0);
    TTY->socket = av1_fn_003905a0(PROTOCOL, TTY, av1_fn_0038c4c8);
    if (TTY->socket < 0) return 0;
    TTY->sending = 0;
    TTY->send_left = 0;
    TTY->received = 0;
    TTY->receive_at = (u8 *)PS2_PTR(PS2_ADDR(av1_g_0045a540) | UNCACHED);
    packet = (Packet *)PS2_PTR(PS2_ADDR(av1_g_0045a400) | UNCACHED);
    TTY->send_at = PS2_ADDR((u8 *)packet);
    packet->reserved = 0;
    packet->protocol = PROTOCOL;
    packet->from = 'E'; /* this processor */
    packet->to = 'H';   /* the host */
    packet->node = 0;
    TTY->ring = PS2_ADDR(av1_fn_0038c420(RING_SIZE));
    return 1;
}
