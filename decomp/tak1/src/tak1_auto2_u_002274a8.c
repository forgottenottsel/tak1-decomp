#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002274e0(s32 a0, ps2_u128 a1, ps2_u128 a2);

void func_002274A8(s32 a0, u8 *a1) {
    ps2_u128 q;
    ps2_u128 q0;
    f32 z = 0.0f;
    f32 one = 1.0f;
    PS2_MMI_PEXTLW_NV(q0, z, z);
    PS2_MMI_PEXTLW_NV(q, one, q0);
    av1_fn_002274e0(a0, PS2_LQ(a1), q);
}
