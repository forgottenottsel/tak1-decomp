#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0010b550(void *self);
typedef struct { u8 pad00[0x50]; ps2_u128 position, angles, scale; } Pose;
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) { ps2_u128 v; PS2_MMI_PEXTLW_NV(v, z, x); PS2_MMI_PEXTLW_NV(v, y, v); return v; }
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
/* Puts a pose back to the origin: no position, no turn, scale 1. */
void func_00108E70(Pose *self) {
    self->position = zero();
    self->angles = zero();
    self->scale = vector(1.0f, 1.0f, 1.0f);
    av1_fn_0010b550(self);
}
