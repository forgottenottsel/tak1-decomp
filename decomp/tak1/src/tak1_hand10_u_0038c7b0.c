/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The text console of the development host, reached through a socket. */
typedef struct {
    volatile s32 socket;
    volatile s32 send_left; /* 0x04: bytes of the packet still to send */
    s32 received;           /* 0x08: bytes of the packet received so far */
    s32 sending;            /* 0x0c */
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
extern void *av1_g_0045a3e8[]; /* its ring */
extern void av1_fn_0038c488(void *ring); /* steps past the byte just read */

/* Reads a line typed at the console, or n bytes when it is longer; returns its length. */
s32 func_0038C7B0(char *to, s32 n) {
    s32 i = 0;

    while (i < n) {
        while (((Ring *)av1_g_0045a3e8[0])->count == 0) {
        }
        to[i] = (char)*((u8 *)PS2_PTR(((Ring *)PS2_PTR(TTY->ring))->read_at));
        av1_fn_0038c488(PS2_PTR(TTY->ring));
        if (to[i] == '\n' || to[i] == '\r') return i + 1;
        i++;
    }
    return i;
}
