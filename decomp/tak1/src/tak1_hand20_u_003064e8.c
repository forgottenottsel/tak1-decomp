#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 pad00[4];
    s32 timer;          /* 0x04 */
    u8 pad08[8];
    f32 elapsed;        /* 0x10 */
} State;

typedef struct { u8 pad000[0x4a0]; State state; } Owner;
typedef struct { u8 pad00[0xc8]; s32 owner; } Node;

extern f32 av1_fn_002d27d0(s32 timer);
extern void av1_fn_002bdfe0(void *self, void *context, f32 value);

/* Gives how far the owner's animation has come, 0 to 1, to the node. */
void func_003064E8(Node *self, void *context) {
    const State *state = &((const Owner *)PS2_PTR(self->owner))->state;
    f32 progress = state->elapsed / av1_fn_002d27d0(state->timer);
    av1_fn_002bdfe0(self, context, progress);
}
