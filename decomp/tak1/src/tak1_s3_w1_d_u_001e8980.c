#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001E8980(u8 **a0, const u8 *a1, const ps2_u128 *a2, u8 *a3) {
    ps2_u128 z = PS2_U128_ZERO;
    ps2_u128 q = *a2;
    *(ps2_u128 *)(*a0 + 0x80) = q;
    PS2_VU0_LQC2_M(vf1, 0, a1);
    PS2_VU0_LQC2_M(vf2, 0x1040, a0);
    PS2_VU0_V3(sub, xyzw, vf1, vf1, vf2);
    PS2_VU0_SQC2_M(vf1, 0, a3);
    *(ps2_u128 *)((u8 *)a0 + 0x10b0) = z;
}
