#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0031eca8(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                            f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, s32 s0);
extern void av1_fn_003215f0(s32 a0);

void func_0031EC20(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                   f32 f12, f32 f13, f32 f14, u8 b0, u8 b1) {
    ps2_u128 q = PS2_LQ(PS2_PTR(a1 + 0x40));
    f32 x;
    f32 z;
    PS2_MMI_W0_F(x, q);
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    av1_fn_0031eca8(a0, a2, a3, t0, t1, t2, t3, b0, x, z, f12, f13, f14, b1);
    *(s32 *)PS2_PTR(a0 + 8) = a1;
    av1_fn_003215f0(a0);
}
