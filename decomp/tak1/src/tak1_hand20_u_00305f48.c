#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x80]; ps2_u128 velocity; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Script;

extern f32 av1_fn_002be0f8(void *self, void *context);
extern s32 av1_fn_002be098(void *self, void *context);
extern void av1_fn_0030c1d8(void *body, const void *place, const void *velocity, const void *end_velocity, f32 seconds);

static __inline__ void set_x(ps2_u128 *to, f32 x) {
    ps2_u128 v = *to;
    PS2_VU0J_SETI_K(x, v, x);
    *to = v;
}
static __inline__ void set_y(ps2_u128 *to, f32 y) {
    ps2_u128 v = *to;
    PS2_VU0J_SETI_K(y, v, y);
    *to = v;
}
static __inline__ void set_z(ps2_u128 *to, f32 z) {
    ps2_u128 v = *to;
    PS2_VU0J_SETI_K(z, v, z);
    *to = v;
}
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

/* Script function: moves the body smoothly to a place, starting at rest or as fast as it moves now. */
void func_00305F48(Script *self, void *context) {
    Body *body = (Body *)PS2_PTR(self->body);
    ps2_u128 place, velocity, end_velocity;
    f32 seconds;

#if !defined(__mips__)
    place = end_velocity = PS2_U128_ZERO;
#endif
    set_x(&place, av1_fn_002be0f8(self, context));
    set_y(&place, av1_fn_002be0f8(self, context));
    set_z(&place, av1_fn_002be0f8(self, context));
    set_x(&end_velocity, av1_fn_002be0f8(self, context));
    set_y(&end_velocity, av1_fn_002be0f8(self, context));
    set_z(&end_velocity, av1_fn_002be0f8(self, context));
    seconds = av1_fn_002be0f8(self, context);
    if (av1_fn_002be098(self, context)) velocity = zero();
    else velocity = body->velocity;
    av1_fn_0030c1d8(body, &place, &velocity, &end_velocity, seconds);
}
