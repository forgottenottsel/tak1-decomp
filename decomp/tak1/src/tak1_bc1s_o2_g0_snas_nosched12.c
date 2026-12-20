#include "ps2_vu0_mmi.h"

s32 func_00268218(s32 a0, s32 a1, s32 a2, s32 a3) {
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
u8 v0_3 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
int fcc = 0;
(void)fcc;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v1;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
f1 = 0.0f;
f0 = *(f32 *)PS2_PTR(a2 + 356);
if (!(f0 == f1)) { v0 = *(s32 *)PS2_PTR(a2 + 272); goto L_0026823c; }
*(f32 *)PS2_PTR(a3 + 0) = f1;
v0_1 = 1;
return v0_1;
L_0026823c:;
PS2_VU0_VBC(max, w, xyzw, vf6, vf0, vf0);
PS2_VU0_LQC2(vf7, 48, a1);
v1 = 1;
PS2_VU0_LQC2(vf5, 0, v0);
PS2_VU0_LQC2(vf4, 0, a1);
PS2_VU0_LQC2(vf3, 16, a1);
PS2_VU0_LQC2(vf2, 32, a1);
PS2_VU0_ABC(mul, x, xyzw, vf4, vf5);
PS2_VU0_ABC(madd, y, xyzw, vf3, vf5);
PS2_VU0_ABC(madd, z, xyzw, vf2, vf5);
PS2_VU0_VBC(madd, w, xyzw, vf1, vf7, vf0);
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf6, vf6, vf1);
PS2_VU0_QMFC2(v0_2, vf6);
fcc = f0 == f1;
f1 = ((union { s32 i; f32 f; }){v0_2}).f;
*(f32 *)PS2_PTR(a3 + 0) = f1;
f0 = *(f32 *)PS2_PTR(a2 + 356);
if (!(f1 < f0)) { v1 = 0; goto L_00268298; }
L_00268298:;
v0_3 = v1;
return v0_3;
return 0;
}
