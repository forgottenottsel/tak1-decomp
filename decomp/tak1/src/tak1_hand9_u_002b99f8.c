#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002b9680(s32 self, s32 a, s32 b, s32 flags);
extern void av1_fn_002c1998(s32 queue, u16 id);

typedef struct { u8 pad00[0x38]; s32 wide_ops; } Code;

/* Script thread: 0x08 stack pointer, 0x1c code block, 0x30 value stack. */
typedef struct {
    u8 pad00[8];
    s8 sp;
    u8 pad09[0x13];
    s32 code;
    u8 pad20[0x10];
    s32 stack;
} Thread;

typedef struct {
    u8 pad000[0xf0];
    s32 threads[6];
    u8 queues[4][0x14];  /* 0x108 */
} Object;

static __inline__ s32 thread_pop(Thread *thread) {
    return *(s32 *)PS2_PTR(thread->sp-- * 4 + thread->stack);
}

/* Script op: pops an id and three arguments, starts the action, and queues the id in the queue its flags select. */
s32 func_002B99F8(Object *self, s32 idx, s32 *pc) {
    Thread *thread = (Thread *)PS2_PTR(self->threads[idx]);
    s32 id, flags, a, b, queue;

    if (thread != 0 && ((Code *)PS2_PTR(thread->code))->wide_ops != 0) {
        *pc += 4;
    }
    id = thread_pop(thread);
    flags = thread_pop(thread);
    b = thread_pop(thread);
    a = thread_pop(thread);
    switch ((u32)flags & 0x30100U) {
    case 0:
    default: queue = 0; break;
    case 0x100: queue = 1; break;
    case 0x10000: queue = 2; break;
    case 0x20000: queue = 3; break;
    }
    av1_fn_002b9680(PS2_ADDR(self), a, b, flags);
    av1_fn_002c1998(PS2_ADDR(self->queues[queue]), (u16)id);
    return 0;
}
