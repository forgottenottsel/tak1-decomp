#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x80]; ps2_u128 velocity; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Script;

extern f32 av1_fn_002be0f8(void *self, void *context);
extern s32 av1_fn_002be098(void *self, void *context);
extern void av1_fn_0030c1d8(void *body, const void *place, const void *velocity, const void *end_velocity, f32 seconds);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

/* Script function: moves the body smoothly to a place, starting at rest or as fast as it moves now. */
void func_00305E70(Script *self, void *context) {
    Body *body = (Body *)PS2_PTR(self->body);
    f32 x = av1_fn_002be0f8(self, context);
    f32 y = av1_fn_002be0f8(self, context);
    f32 z = av1_fn_002be0f8(self, context);
    struct { ps2_u128 end_velocity, place, velocity; } move;
    f32 seconds;

    move.place = vector(x, y, z);
    seconds = av1_fn_002be0f8(self, context);
    if (av1_fn_002be098(self, context)) move.velocity = zero();
    else move.velocity = body->velocity;
    move.end_velocity = zero();
    av1_fn_0030c1d8(body, &move.place, &move.velocity, &move.end_velocity, seconds);
}
