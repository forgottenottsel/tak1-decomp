#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003663d0(s32 a0, f32 x0, f32 y0, f32 x1, f32 y1);

static __inline__ u8 id_364af8(u8 b) { return b; }

s32 func_00364AF8(s32 a0, s32 a1) {
    s32 hit = 0;
    ps2_u128 q = PS2_LQ(PS2_PTR(a0 + 0x10));
    f32 x;
    f32 z;
    f32 *r = (f32 *)PS2_PTR(a1);
    PS2_MMI_W0_F(x, q);
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    if (id_364af8(r[0] <= x && x <= r[2] && r[1] <= z && z <= r[3])
        || av1_fn_003663d0(a0, r[0], r[1], r[2], r[1])
        || av1_fn_003663d0(a0, r[2], r[1], r[2], r[3])
        || av1_fn_003663d0(a0, r[2], r[3], r[0], r[3])
        || av1_fn_003663d0(a0, r[0], r[3], r[0], r[1])) {
        hit = 1;
    }
    return hit;
}
