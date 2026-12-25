#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* 0x329d50: turns something towards a point. */

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;  /* 0x40 */
} Object;

extern f32 av1_fn_0037cdc8(f32 x, f32 z); /* atan2 */
extern void av1_fn_003290d8(void *self, f32 angle, f32 a, f32 b);

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 difference_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, x, x, r, a, b); return r; }
static __inline__ ps2_u128 difference_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, z, z, r, a, b); return r; }

/* The angle is that of the point as seen from the object. */
void func_00329D50(Object *self, const ps2_u128 *point, f32 a, f32 b) {
    av1_fn_003290d8(self, av1_fn_0037cdc8(lane_x(difference_x(*point, self->position)), lane_z(difference_z(*point, self->position))), a, b);
}
