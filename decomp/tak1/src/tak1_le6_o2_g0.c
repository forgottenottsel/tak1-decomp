#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001a3d18(s32);
extern s32 av1_fn_001a4cf0(s32);
extern s32 av1_fn_002eea88(s32, s32);
extern s32 av1_fn_002eeab8(s32);

void func_002083B8(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a1_1 = 0;
s32 at = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
f32 f0 = 0.0f;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a1_1;
(void)at;
(void)s0;
(void)s1;
(void)v0;
(void)v0_2;
(void)v0_3;
(void)f0;
(void)a0;
s1 = a0;
a0_1 = *(s32 *)PS2_PTR(s1 + 12);
{ int c6 = (a0_1 == 0);
if (c6) goto L_00208434; }
s0 = *(s32 *)PS2_PTR(s1 + 0);
a0_2 = a0_1 + 1200;
v0 = av1_fn_001a4cf0(a0_2);
PS2_VU0_LQC2(vf2, 0, v0);
PS2_VU0_LQC2(vf1, 128, s0);
PS2_VU0_V3(add, xyzw, vf1, vf1, vf2);
PS2_VU0_SQC2(vf1, 128, s0);
a0_3 = *(s32 *)PS2_PTR(s1 + 12);
v0 = av1_fn_001a3d18(a0_3);
a0_4 = *(s32 *)PS2_PTR(s1 + 0);
v0_2 = *(s32 *)PS2_PTR(s1 + 12);
at = (s32)0x3f000000U;
f0 = 0.5f;
*(s32 *)PS2_PTR(s1 + 16) = v0_2;
*(f32 *)PS2_PTR(s1 + 20) = f0;
v0_3 = av1_fn_002eeab8(a0_4);
{ int c24 = (v0_3 == 0);
if (c24) { *(s32 *)PS2_PTR(s1 + 12) = 0; goto L_00208430; } }
a0_5 = *(s32 *)PS2_PTR(s1 + 0);
a1_1 = 0;
v0 = av1_fn_002eea88(a0_5, a1_1);
*(s32 *)PS2_PTR(s1 + 12) = 0;
L_00208430:;
L_00208434:;
return;
}
