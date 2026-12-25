#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 pad0[8];
    s8 depth;
    u8 pad9[0x13];
    s32 owner; /* u8 * */
    u8 pad20[0x10];
    s32 stack; /* u32 * */
} Node;

typedef struct { u16 count; u8 pad2[18]; } Slot;
typedef struct { u8 pad0[0xf0]; s32 nodes[6]; Slot slots[1]; } Pool;

extern s32 av1_fn_002c1950(void *slot);

/* Pops one (limit, slot index) pair off a node's stack if the slot is active and past its limit; else rewinds the cursor. */
s32 func_002BD368(Pool *self, s32 index, s32 *cursor) {
    Node *node = (Node *)PS2_PTR(self->nodes[index]);
    s32 extra = 0;
    u32 limit;
    s32 slot;

    if (node != 0 && *(s32 *)(((u8 *)PS2_PTR(node->owner)) + 0x38) != 0) {
        extra = 1;
        *cursor += 4;
    }
    slot = (s32)((u32 *)PS2_PTR(node->stack))[node->depth];
    limit = ((u32 *)PS2_PTR(node->stack))[node->depth - 1];
    if (av1_fn_002c1950(&self->slots[slot]) != 0) {
        if ((f32)self->slots[slot].count >= (f32)limit * 10.000001f) {
            node->depth -= 2;
            return 0;
        }
    }
    *cursor -= 4;
    if (extra) {
        *cursor -= 4;
    }
    return 1;
}
