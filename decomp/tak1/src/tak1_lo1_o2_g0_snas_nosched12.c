#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0026df48(s32, s32, s32);

s32 func_0026DE18(s32 a0, s32 a1) {
s32 a2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_5 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
(void)a2;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_5;
(void)v1;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
v0 = *(s32 *)PS2_PTR(a0 + 672);
a2 = 0;
if (v0 <= 0) goto L_0026de94;
PS2_VU0_VBC(max, w, xyzw, vf3, vf0, vf0);
v1 = a0 + 32;
do {
v0_1 = *(s32 *)PS2_PTR(v1 + 0);
PS2_VU0_LQC2(vf2, 0, a1);
PS2_VU0_LQC2(vf1, 64, v0_1);
PS2_VU0_V3(sub, xyzw, vf1, vf1, vf2);
f1 = *(f32 *)PS2_PTR(a1 + 16);
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf1, vf3, vf1);
PS2_VU0_QMFC2(v0_2, vf1);
f0 = ((union { s32 i; f32 f; }){v0_2}).f;
if (!(f0 < f1)) { v0_3 = *(s32 *)PS2_PTR(a0 + 672); goto L_0026de84; }
v0 = av1_fn_0026df48(a0, a1, a2);
v0_3 = 1;
if (0 == 0) goto L_0026de98;
L_0026de84:;
a2 = a2 + 1;
v0_5 = a2 < v0_3;
v1 = v1 + 80;
} while (v0_5 != 0);
L_0026de94:;
v0_3 = 0;
L_0026de98:;
return v0_3;
return 0;
}
