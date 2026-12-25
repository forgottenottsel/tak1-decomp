#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002b9680(void *machine, s32 a, s32 b, s32 mask);

typedef struct {
    u8 pad_00[0x38];
    s32 has_line;    /* 0x38 */
} Code;

typedef struct {
    u8 pad_00[8];
    s8 top;          /* 0x08 */
    u8 pad_09[0x13];
    s32 code;        /* 0x1c: Code */
    u8 pad_20[0x10];
    s32 values;      /* 0x30 */
    s32 types;       /* 0x34 */
} Thread;

typedef struct {
    u8 pad_000[0xf0];
    s32 threads[34];     /* 0x0f0: Thread */
    s32 first[4];        /* 0x178 */
    s32 mask[4];         /* 0x188 */
    s32 second[4];       /* 0x198 */
} Machine;

static __inline__ Thread *next_op(Machine *m, s32 thread, s32 *pc) {
    Thread *t = (Thread *)PS2_PTR(m->threads[thread]);
    if (t != 0 && ((Code *)PS2_PTR(t->code))->has_line != 0) {
        *pc += 4;
    }
    return t;
}

static __inline__ s32 pop(Thread *t) {
    return ((s32 *)PS2_PTR(t->values))[t->top--];
}

static __inline__ s32 mask_slot(u32 mask) {
    switch (mask & 0x30100) {
    case 0x100:
        return 1;
    case 0x10000:
        return 2;
    case 0x20000:
        return 3;
    case 0:
    default:
        return 0;
    }
}

/* Script operation: sets the pair of values for the kind of key that a mask selects. */
s32 func_002B9568(Machine *m, s32 thread, s32 *pc) {
    Thread *t = next_op(m, thread, pc);
    s32 mask = pop(t);
    s32 second = pop(t);
    s32 first = pop(t);
    s32 slot;
    slot = mask_slot((u32)mask);
    m->first[slot] = first;
    m->second[slot] = second;
    m->mask[slot] = mask;
    av1_fn_002b9680(m, first, second, mask);
    return 0;
}
