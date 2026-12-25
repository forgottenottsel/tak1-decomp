#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x20];
    s32 base;
    u8 pad_24[0x14];
    s32 wide_ops;
} Code_2b9d40;

/* Script thread: +8 stack pointer, +0xa current event, +0xc program counter, +0x1c code block, +0x30 value stack. */
typedef struct {
    u8 pad_00[8];
    s8 sp;
    u8 pad_09;
    s16 event;
    s32 pc;
    s32 wait;
    u8 pad_14[8];
    s32 code;
    u8 pad_20[0x10];
    s32 stack;
} Thread_2b9d40;

typedef struct {
    u8 pad_000[0xf0];
    s32 threads[6];
} Object_2b9d40;

typedef union {
    s32 word;
    u8 bytes[4];
} Value_2b9d40;

#define THREAD(self, idx) ((Thread_2b9d40 *)PS2_PTR((self)->threads[idx]))
#define CODE(thread) ((Code_2b9d40 *)PS2_PTR((thread)->code))

static __inline__ Value_2b9d40 *thread_pop(Thread_2b9d40 *thread) {
    return (Value_2b9d40 *)PS2_PTR(thread->sp-- * 4 + thread->stack);
}

/* Address of an offset into a thread's code; without a thread the offset is already an address. */
static __inline__ s32 code_address(Thread_2b9d40 *thread, s32 offset) {
    if (thread != 0) {
        return CODE(thread)->base + offset;
    }
    return offset;
}

/* Script jump: pops an event id and restarts the thread at that event's handler from the code's jump table. */
s32 func_002B9D40(Object_2b9d40 *self, s32 idx, s32 *pc) {
    Thread_2b9d40 *thread = THREAD(self, idx);
    Value_2b9d40 *value;
    s32 event, entry;

    if (thread != 0 && CODE(thread)->wide_ops != 0) {
        *pc += 4;
    }
    value = thread_pop(thread);
    event = value->word;
    entry = *(s32 *)PS2_PTR(code_address(THREAD(self, idx), value->bytes[1] * 4));
    thread = THREAD(self, idx);
    thread->pc = code_address(thread, entry);
    THREAD(self, idx)->wait = 0;
    THREAD(self, idx)->event = event;
    return 0;
}
