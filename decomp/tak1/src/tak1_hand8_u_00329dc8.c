#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x40]; ps2_u128 position; } Actor;

extern f32 av1_fn_0037cdc8(f32 x, f32 z);
extern void av1_fn_003290d8(void *actor, f32 angle, f32 speed, f32 limit);

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 sub_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, x, x, r, a, b); return r; }
static __inline__ ps2_u128 sub_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, z, z, r, a, b); return r; }

/* Turns the actor to face away from a point (heading on the ground plane). */
void func_00329DC8(Actor *self, const ps2_u128 *point, f32 speed, f32 limit) {
    ps2_u128 from = *point;
    ps2_u128 to = self->position;

    av1_fn_003290d8(self, av1_fn_0037cdc8(lane_x(sub_x(to, from)), lane_z(sub_z(to, from))), speed, limit);
}
