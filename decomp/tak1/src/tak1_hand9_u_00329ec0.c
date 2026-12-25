#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern s32 av1_fn_003293c0(s32 self, f32 heading, f32 speed, f32 limit, f32 delay);

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;

static __inline__ f32 delta_x(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d; f32 f;
    PS2_VU0J_VBC(sub, x, x, d, a, b);
    PS2_MMI_W0_F(f, d);
    return f;
}
static __inline__ f32 delta_z(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d; f32 f;
    PS2_VU0J_VBC(sub, z, z, d, a, b);
    PS2_MMI_PEXTUW_Z_W2_NV(f, d);
    return f;
}

/* Turn away from a point: heads along the direction from it to the actor. */
void func_00329EC0(Actor *self, const ps2_u128 *point, f32 speed, f32 limit) {
    av1_fn_003293c0(PS2_ADDR(self), av1_fn_0037cdc8(delta_x(self->position, *point), delta_z(self->position, *point)), speed, limit, 0.0f);
}
