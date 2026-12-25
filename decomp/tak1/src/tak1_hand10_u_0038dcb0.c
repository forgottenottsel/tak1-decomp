/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The caller of remote functions. */
typedef struct {
    void *packet;
    s32 number;
    s32 sema; /* 0x08: the thread that waits for the answer, -1 for none */
    s32 pad0c[2];
    s32 buffer; /* 0x14 */
    s32 cancel_buffer;
    void (*done)(void *arg); /* 0x1c */
    void *done_arg;
    s32 server; /* 0x24 */
} Client;

/* The answer to a remote call. */
typedef struct {
    s32 command[7];
    Client *client; /* 0x1c */
    u32 answered;   /* 0x20: the command this is the answer to */
    s32 server;
    s32 buffer;
    s32 cancel_buffer;
} Answer;

#define BIND 0x80000009U
#define CALL 0x8000000aU
#define READ 0x8000000cU

extern void av1_fn_0038b490(s32 sema);     /* wakes who waits for it */
extern void av1_fn_0038dc20(void *packet); /* gives it back to the pool */

/* Handles the answer to a remote call, inside the interrupt. */
void func_0038DCB0(void *arg) {
    Answer *answer = (Answer *)arg;
    Client *client;

    switch (answer->answered) {
    case CALL:
        if (answer->client->done) answer->client->done(answer->client->done_arg);
        break;
    case BIND:
        answer->client->server = answer->server;
        answer->client->buffer = answer->buffer;
        answer->client->cancel_buffer = answer->cancel_buffer;
        break;
    case READ:
        break;
    }
    client = answer->client;
    if (client->sema >= 0) av1_fn_0038b490(client->sema);
    av1_fn_0038dc20(client->packet);
    client->packet = 0;
}
