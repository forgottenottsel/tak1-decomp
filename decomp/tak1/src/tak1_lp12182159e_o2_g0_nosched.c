#include "ps2_vu0_mmi.h"

void func_002293F8(s32 a0, s32 a1) {
s32 at = 0;
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
(void)at;
(void)v0;
(void)v1;
(void)f0;
(void)a0;
(void)a1;
v0 = *(s32 *)PS2_PTR(a0 + 16);
v1 = *(s32 *)PS2_PTR(a0 + 20);
PS2_VU0_LQC2(vf2, 64, v0);
if (v1 == 0) goto L_00229410;
PS2_VU0_LQC2(vf1, 64, v1);
if (0 == 0) goto L_00229414;
L_00229410:;
PS2_VU0_LQC2(vf1, 32, a0);
L_00229414:;
at = (s32)0x3f000000U;
f0 = 0.5f;
PS2_VU0_V3(add, xyzw, vf2, vf2, vf1);
PS2_VU0_QMTC2(vf1, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_VBC(mul, x, xyzw, vf2, vf2, vf1);
PS2_VU0_SQC2(vf2, 0, a1);
a0 = *(s32 *)PS2_PTR(a0 + 64);
PS2_VU0_QMTC2(vf1, a0);
PS2_VU0_VBC(add, y, x, vf1, vf1, vf2);
PS2_VU0_VBC(add, x, y, vf2, vf0, vf1);
PS2_VU0_SQC2(vf2, 0, a1);
return;
}
