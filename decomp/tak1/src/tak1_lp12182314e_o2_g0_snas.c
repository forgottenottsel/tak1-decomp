#include "ps2_vu0_mmi.h"

s32 func_00364C20(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
(void)v0;
(void)v1;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
PS2_VU0_LQC2(vf2, 16, a0);
PS2_VU0_VBC(max, w, xyzw, vf3, vf0, vf0);
PS2_VU0_QMTC2(vf4, a1);
f1 = *(f32 *)PS2_PTR(a0 + 32);
PS2_VU0_V3(sub, xyzw, vf1, vf4, vf2);
v0 = 1;
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
f1 = f1 * f1;
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf3, vf3, vf1);
PS2_VU0_QMFC2(v1, vf3);
f0 = ((union { s32 i; f32 f; }){v1}).f;
if (!(f0 < f1)) { v0 = 0; goto L_00364c64; }
L_00364c64:;
return v0;
return 0;
}
