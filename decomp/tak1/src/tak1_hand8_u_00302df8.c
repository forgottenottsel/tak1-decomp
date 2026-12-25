#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *self, s32 index);

typedef struct { u8 pad_00[0x80]; ps2_u128 velocity; } Body;
typedef struct { u8 pad_00[0xc8]; s32 body; } Actor;

/* Set the body's velocity from three values asked one after the other. */
void func_00302DF8(Actor *self, s32 index) {
    Body *body = (Body *)PS2_PTR(self->body);
    PS2_VU0J_SETI_K(z, body->velocity, av1_fn_002be0f8(self, index));
    PS2_VU0J_SETI_K(y, body->velocity, av1_fn_002be0f8(self, index));
    PS2_VU0J_SETI_K(x, body->velocity, av1_fn_002be0f8(self, index));
}
