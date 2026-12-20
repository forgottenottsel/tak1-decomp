#include "ps2_vu0_mmi.h"

void func_00226860(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
s32 at = 0;
f32 f0 = 0.0f;
(void)at;
(void)f0;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
at = (s32)0xbf800000U;
f0 = -1.0f;
PS2_VU0_LQC2(vf5, 0, a3);
PS2_VU0_QMTC2(vf2, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_LQC2(vf1, 0, a0);
PS2_VU0_VBC(mul, x, xyzw, vf5, vf5, vf2);
PS2_VU0_LQC2(vf4, 0, t0);
PS2_VU0_VBC(mul, y, y, vf3, vf1, vf5);
PS2_VU0_VBC(mul, x, x, vf2, vf1, vf5);
PS2_VU0_VBC(add, y, x, vf2, vf2, vf3);
PS2_VU0_VBC(mul, z, z, vf1, vf1, vf5);
PS2_VU0_VBC(add, z, x, vf2, vf2, vf1);
PS2_VU0_VBC(add, x, x, vf4, vf0, vf2);
PS2_VU0_SQC2(vf4, 0, t0);
PS2_VU0_LQC2(vf1, 0, a1);
PS2_VU0_VBC(mul, y, y, vf3, vf1, vf5);
PS2_VU0_VBC(mul, x, x, vf2, vf1, vf5);
PS2_VU0_VBC(add, y, x, vf2, vf2, vf3);
PS2_VU0_VBC(mul, z, z, vf1, vf1, vf5);
PS2_VU0_VBC(add, z, x, vf2, vf2, vf1);
PS2_VU0_VBC(add, x, y, vf4, vf0, vf2);
PS2_VU0_SQC2(vf4, 0, t0);
PS2_VU0_LQC2(vf1, 0, a2);
PS2_VU0_VBC(mul, x, x, vf2, vf1, vf5);
PS2_VU0_VBC(mul, y, y, vf3, vf1, vf5);
PS2_VU0_VBC(add, y, x, vf2, vf2, vf3);
PS2_VU0_VBC(mul, z, z, vf1, vf1, vf5);
PS2_VU0_VBC(add, z, x, vf2, vf2, vf1);
PS2_VU0_VBC(add, x, z, vf4, vf0, vf2);
PS2_VU0_SQC2(vf4, 0, t0);
return;
}
