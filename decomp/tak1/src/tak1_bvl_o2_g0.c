#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0038131c(s32, s32);
extern u8 av1_g_004374b0[];

s32 func_00254890(s32 a0) {
s32 a1 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a1;
(void)v0;
(void)v1;
(void)a0;
v0 = (s32)0x430000U;
a1 = a0;
v0 = PS2_ADDR(av1_g_004374b0);
v1 = 1;
*(s16 *)PS2_PTR(v0 + 50) = v1;
a0 = v0 + 14;
v0 = av1_fn_0038131c(a0, a1);
return v0;
return 0;
}
void func_003224A0(s32 a0, s32 a1, f32 f12) {
ps2_u128 q2 = PS2_U128_ZERO;
f32 f0 = 0.0f;
(void)q2;
(void)f0;
(void)a0;
(void)a1;
(void)f12;
f0 = *(f32 *)PS2_PTR(a0 + 32);
PS2_VU0_LQC2(vf3, 0, a1);
f0 = f0 * f12;
PS2_VU0_LQC2(vf2, 64, a0);
PS2_VU0_QMTC2(vf1, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_VBC(mul, x, xyzw, vf3, vf3, vf1);
PS2_VU0_V3(add, xyzw, vf2, vf2, vf3);
PS2_VU0_SQC2(vf2, 64, a0);
PS2_VU0_QMFC2(q2, vf2);
return;
}
