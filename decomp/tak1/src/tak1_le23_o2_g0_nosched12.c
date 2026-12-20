#include "ps2_vu0_mmi.h"

f32 func_0032B8B0(s32 a0, s32 a1) {
s32 v0 = 0;
f32 f0 = 0.0f;
(void)v0;
(void)f0;
(void)a0;
(void)a1;
PS2_VU0_LQC2(vf3, 64, a0);
PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
PS2_VU0_LQC2(vf1, 0, a1);
PS2_VU0_V3(sub, xyzw, vf1, vf1, vf3);
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf2, vf2, vf1);
PS2_VU0_QMFC2(v0, vf2);
f0 = ((union { s32 i; f32 f; }){v0}).f;
return f0;
return 0.0f;
}
