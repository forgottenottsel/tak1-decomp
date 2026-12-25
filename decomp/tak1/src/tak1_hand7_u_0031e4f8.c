#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern s32 av1_fn_0031e248(s32 self, s32 a, s32 b, ps2_u128 *out, f32 *dist);

/* Heading from this object's position to the predicted target point; returns whether the lead time is positive. */
s32 func_0031E4F8(s32 self, s32 a, s32 b, f32 *heading, f32 *dist) {
    ps2_u128 target;
    ps2_u128 to;
    ps2_u128 pos;
    ps2_u128 dz;
    f32 x;
    f32 z;

    av1_fn_0031e248(self, a, b, &target, dist);
    to = PS2_LQ(&target);
    pos = PS2_LQ(PS2_PTR(self + 0x40));
    PS2_VU0J_VBC(sub, z, z, dz, to, pos);
    PS2_VU0J_VBC(sub, x, x, to, to, pos);
    PS2_MMI_W0_F(x, to);
    PS2_MMI_PEXTUW_Z_W2(z, dz);
    *heading = av1_fn_0037cdc8(x, z);
    return 0.0f < *dist;
}
