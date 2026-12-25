/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 command[4];
    s32 state;
    s32 packet;      /* 0x14: address of the packet at the caller */
    s32 number;
    s32 client;      /* 0x1c */
    u32 function;    /* 0x20: number of the server, or the command this answers */
    s32 server;      /* 0x24: address of the server found */
    s32 buffer;
    s32 cancel_buffer;
    s32 pad30[4];
} Packet;

typedef struct {
    s32 id;
    s32 function;
    s32 buffer; /* 0x08 */
    s32 pad0c[2];
    s32 cancel_buffer; /* 0x14 */
} Server;

#define ANSWER 0x80000008U
#define BIND 0x80000009U

extern void *av1_fn_0038dc40(void *rpc);             /* a packet for an answer */
extern void *av1_fn_0038ddc8(u32 id, void *rpc);     /* finds a server */
extern s32 av1_fn_0038d798(u32 command, void *packet, s32 size, s32 from, s32 to, s32 n);

/* Answers a request to find a server, inside the interrupt. */
void func_0038DE18(void *arg, void *rpc) {
    Packet *request = (Packet *)arg;
    Packet *answer = (Packet *)av1_fn_0038dc40(rpc);
    Server *server;
    s32 packet = request->packet;
    s32 client = request->client;

    answer->client = client;
    answer->packet = packet;
    answer->function = BIND;
    server = (Server *)av1_fn_0038ddc8(request->function, rpc);
    if (server == 0) {
        answer->server = 0;
        answer->buffer = 0;
        answer->cancel_buffer = 0;
    } else {
        answer->server = PS2_ADDR(server);
        answer->buffer = server->buffer;
        answer->cancel_buffer = server->cancel_buffer;
    }
    av1_fn_0038d798(ANSWER, answer, sizeof(Packet), 0, 0, 0);
}
