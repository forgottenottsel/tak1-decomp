/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Requests that interrupt code left for the thread below; only 512 fit. */
typedef struct {
    s32 next; /* position of the next request to serve */
    s32 end;
    struct {
        u8 action;
        u8 thread;
    } request[512];
} Queue;

enum { WAKE, ROTATE, SUSPEND };

extern s32 av1_g_00459eb0[];                     /* semaphore: one count per request */
extern s32 av1_fn_0038b4a0(s32 sema);            /* waits for it */
extern s32 av1_fn_0038b390(s32 thread);
extern s32 av1_fn_0038b310(s32 thread);
extern s32 av1_fn_0038b3d0(s32 thread);
extern void av1_fn_0038d220(const char *fmt, ...); /* printf */
extern const char av1_g_0041f640[];

/* Thread that makes the kernel calls interrupt code may not make itself. */
void func_0038C138(void *arg) {
    Queue *queue = (Queue *)arg;
    s32 i;

    for (;;) {
        av1_fn_0038b4a0(av1_g_00459eb0[0]);
        i = queue->next & 511;
        queue->next = i + 1;
        switch (queue->request[i].action) {
        case WAKE:
            av1_fn_0038b390(queue->request[i].thread);
            break;
        case ROTATE:
            av1_fn_0038b310(queue->request[i].thread);
            break;
        case SUSPEND:
            av1_fn_0038b3d0(queue->request[i].thread);
            break;
        default:
            av1_fn_0038d220(av1_g_0041f640);
            break;
        }
    }
}
