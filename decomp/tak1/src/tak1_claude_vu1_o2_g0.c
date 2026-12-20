#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c03d0(void);

s32 func_001E8138(s32 a0, s32 a1) {
s32 v0 = 0;
(void)v0;
v0 = *(s32 *)PS2_PTR(a0 + 4056);
PS2_VU0_LQC2(vf1, 0, a1);
PS2_VU0_QMTC2(vf2, v0);
PS2_VU0_VBC(mul, x, xyzw, vf1, vf1, vf2);
PS2_VU0_SQC2(vf1, 4272, a0);
return v0;
}
s32 func_002C0FC8(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
s32 s1 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)s1;
s0 = a0;
s1 = a1;
v0 = av1_fn_002c03d0();
v1 = *(s32 *)PS2_PTR(s0 + 216);
PS2_VU0_LQC2(vf4, 48, v0);
PS2_VU0_LQC2(vf6, 48, v1);
PS2_VU0_LQC2(vf7, 16, v1);
PS2_VU0_LQC2(vf8, 32, v1);
PS2_VU0_LQC2(vf5, 0, v1);
PS2_VU0_LQC2(vf3, 0, v0);
PS2_VU0_LQC2(vf2, 16, v0);
PS2_VU0_LQC2(vf1, 32, v0);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf5);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf5);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf5);
PS2_VU0_VBC(madd, w, xyzw, vf5, vf4, vf5);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf7);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf7);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf7);
PS2_VU0_VBC(madd, w, xyzw, vf7, vf4, vf7);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf8);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf8);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf8);
PS2_VU0_VBC(madd, w, xyzw, vf8, vf4, vf8);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf6);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf6);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf6);
PS2_VU0_VBC(madd, w, xyzw, vf6, vf4, vf6);
PS2_VU0_SQC2(vf6, 48, s1);
PS2_VU0_SQC2(vf5, 0, s1);
PS2_VU0_SQC2(vf7, 16, s1);
PS2_VU0_SQC2(vf8, 32, s1);
return v0;
}
s32 func_00303348(s32 a0) {
s32 v0 = 0;
(void)v0;
v0 = *(s32 *)PS2_PTR(a0 + 200);
PS2_VU0_LQC2(vf1, 688, v0);
PS2_VU0_LQC2(vf2, 1040, v0);
PS2_VU0_VBC(add, y, y, vf1, vf0, vf2);
PS2_VU0_SQC2(vf1, 688, v0);
return v0;
}
void func_0037C760(s32 a0, s32 a1, s32 a2) {
PS2_VU0_LQC2(vf4, 0, a1);
PS2_VU0_LQC2(vf5, 16, a1);
PS2_VU0_LQC2(vf6, 32, a1);
PS2_VU0_LQC2(vf7, 48, a1);
PS2_VU0_LQC2(vf8, 0, a2);
PS2_VU0_ABC(mul, x, xyzw, vf4, vf8);
PS2_VU0_ABC(madd, y, xyzw, vf5, vf8);
PS2_VU0_ABC(madd, z, xyzw, vf6, vf8);
PS2_VU0_VBC(madd, w, xyzw, vf9, vf7, vf8);
PS2_VU0_SQC2(vf9, 0, a0);
return;
}
