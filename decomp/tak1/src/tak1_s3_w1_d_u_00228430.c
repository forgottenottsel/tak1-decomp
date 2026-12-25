#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002269d0(u8 *a0, ps2_u128 *a1, u8 *a2, s32 a3);

void func_00228430(u8 *a0, s32 a1) {
    ps2_u128 v1 = PS2_LQ(a0 + 0x10);
    ps2_u128 v2 = PS2_LQ(a0 + 0x20);
    ps2_u128 tmp;
    PS2_VU0J_V3(add, xyzw, tmp, v1, v2);
    av1_fn_002269d0(a0 + 0x10, &tmp, a0 + 0x30, a1);
}
