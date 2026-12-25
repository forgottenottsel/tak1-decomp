/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Queue {
    s32 thread;
    s32 active;
    void *servers;
    void *first;
    void *last;
    struct Queue *next; /* 0x14 */
} Queue;

typedef struct {
    u8 pad00[0x28];
    Queue *queues;
} Rpc;

extern u8 av1_g_0045c180[]; /* state of remote calls */
#define RPC ((Rpc *)(void *)av1_g_0045c180)
extern s32 av1_fn_00390218(void); /* interrupts off */
extern void av1_fn_00390260(void); /* and on */

/* Sets up a queue of remote calls that a thread will serve. */
void func_0038E2C8(void *arg, s32 thread) {
    Queue *queue = (Queue *)arg;
    Queue *first, *last;

    av1_fn_00390218();
    queue->thread = thread;
    queue->active = 0;
    queue->servers = 0;
    queue->first = 0;
    queue->last = 0;
    queue->next = 0;
    if ((first = RPC->queues) == 0) {
        RPC->queues = queue;
    } else {
        last = first;
        while (last->next) last = last->next;
        last->next = queue;
    }
    av1_fn_00390260();
}
