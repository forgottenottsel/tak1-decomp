#include "ps2_vu0_mmi.h"

void func_001AFF08(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
ps2_u128 q2 = PS2_U128_ZERO;
(void)v0;
(void)v1;
(void)q2;
v1 = *(s32 *)PS2_PTR(a0 + 16);
v0 = *(s32 *)PS2_PTR(a0 + 356);
PS2_VU0_LQC2(vf2, 64, v1);
PS2_VU0_QMTC2(vf1, v0);
PS2_VU0_VBC(add, y, x, vf1, vf1, vf2);
PS2_VU0_V2(move, xyzw, vf3, vf2);
PS2_VU0_VBC(add, x, y, vf3, vf0, vf1);
PS2_VU0_SQC2(vf3, 176, a0);
q2 = *(ps2_u128 *)PS2_PTR(v1 + 64);
*(ps2_u128 *)PS2_PTR(a0 + 160) = q2;
return;
}
