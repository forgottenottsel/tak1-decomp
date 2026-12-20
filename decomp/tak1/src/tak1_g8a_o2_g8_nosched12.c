#include "ps2_vu0_mmi.h"

extern s32 av1_g_00429094;
extern s32 av1_g_00429098;
extern u8 av1_g_0042cc80[];

void func_00271CF0(s32 a0) {
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v1;
(void)v1_1;
(void)a0;
v0 = av1_g_00429094;
v1 = (s32)0x430000U;
v1_1 = PS2_ADDR(av1_g_0042cc80);
PS2_VU0_QMTC2(vf5, v0);
PS2_VU0_LQC2(vf2, 112, a0);
v0_1 = av1_g_00429098;
PS2_VU0_VBC(mul, x, xyzw, vf2, vf2, vf5);
PS2_VU0_QMTC2(vf6, v0_1);
PS2_VU0_LQC2(vf1, 224, a0);
PS2_VU0_LQC2(vf3, 16, a0);
PS2_VU0_VBC(mul, x, xyzw, vf1, vf1, vf6);
PS2_VU0_LQC2(vf4, 32, a0);
PS2_VU0_V3(add, xyzw, vf2, vf3, vf2);
PS2_VU0_V3(add, xyzw, vf1, vf4, vf1);
PS2_VU0_SQC2(vf2, 144, a0);
PS2_VU0_SQC2(vf1, 160, a0);
v0_2 = *(s32 *)PS2_PTR(a0 + 4);
v0_3 = *(s32 *)PS2_PTR(v0_2 + 20);
PS2_VU0_QMTC2(vf3, v0_3);
PS2_VU0_LQC2(vf1, 0, v1_1);
PS2_VU0_VBC(mul, x, xyzw, vf1, vf1, vf3);
PS2_VU0_V3(add, xyzw, vf2, vf2, vf1);
PS2_VU0_SQC2(vf2, 144, a0);
return;
}
