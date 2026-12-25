/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Queue;

/* Answers a call; returns the address of the reply. */
typedef void *(*Function)(s32 number, void *data, s32 size);

typedef struct Server {
    s32 id;
    Function function;
    u8 *buffer;
    s32 pad0c;
    Function cancel_function; /* 0x10 */
    u8 *cancel_buffer;
    u8 pad18[0x20];
    void *next;   /* 0x38: in the same queue */
    void *linked; /* 0x3c: with a call waiting */
    struct Queue *queue;   /* 0x40 */
} Server;

typedef struct Queue {
    s32 thread;
    s32 active;
    void *servers; /* 0x08 */
} Queue;

extern s32 av1_fn_00390218(void); /* interrupts off */
extern void av1_fn_00390260(void); /* and on */

/* Adds a server, which answers the remote calls to one number, to a queue. */
void func_0038E360(void *arg, s32 id, Function function, u8 *buffer, Function cancel_function, u8 *cancel_buffer, void *to) {
    Server *server = (Server *)arg;
    Queue *queue = (Queue *)to;
    Server *first, *last;

    av1_fn_00390218();
    server->linked = 0;
    server->next = 0;
    server->id = id;
    server->function = function;
    server->buffer = buffer;
    server->cancel_function = cancel_function;
    server->cancel_buffer = cancel_buffer;
    server->queue = queue;
    if ((first = (Server *)queue->servers) == 0) {
        queue->servers = server;
    } else {
        last = first;
        while (last->next) last = (Server *)last->next;
        last->next = server;
    }
    av1_fn_00390260();
}
