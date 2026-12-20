#include "ps2_vu0_mmi.h"

void func_001AE030(s32 a0, s32 a1, s32 a2) {
s32 v0;
f32 f0;
PS2_VU0_LQC2(vf3, 0, a1);
PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
PS2_VU0_LQC2(vf1, 0, a2);
PS2_VU0_V3(sub, xyzw, vf1, vf1, vf3);
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf2, vf2, vf1);
PS2_VU0_QMFC2(v0, vf2);
f0 = __builtin_sqrtf(((union { s32 i; f32 f; }){v0}).f);
PS2_VU0_QMTC2(vf1, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_VBC(sub, x, x, vf1, vf0, vf1);
PS2_VU0_QMFC2(v0, vf1);
*(volatile s32 *)PS2_PTR(a0 + 272) = v0;
}
