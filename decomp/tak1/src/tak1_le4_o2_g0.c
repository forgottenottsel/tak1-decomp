#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002bdfe0(f32);

s32 func_00303218(s32 a0) {
s32 at = 0;
s32 v0 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
(void)at;
(void)v0;
(void)f0;
(void)f12;
(void)a0;
at = (s32)0x40000000U;
f0 = 2.0f;
v0 = *(s32 *)PS2_PTR(a0 + 200);
PS2_VU0_QMTC2(vf2, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_LQC2(vf1, 1040, v0);
PS2_VU0_VBC(mul, x, x, vf1, vf1, vf2);
PS2_VU0_QMFC2(v0, vf1);
f12 = ((union { s32 i; f32 f; }){v0}).f;
v0 = av1_fn_002bdfe0(f12);
return v0;
return 0;
}
s32 func_00303258(s32 a0) {
s32 at = 0;
s32 v0 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
(void)at;
(void)v0;
(void)f0;
(void)f12;
(void)a0;
at = (s32)0x40000000U;
f0 = 2.0f;
v0 = *(s32 *)PS2_PTR(a0 + 200);
PS2_VU0_QMTC2(vf2, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_LQC2(vf1, 1040, v0);
PS2_VU0_VBC(mul, y, x, vf2, vf2, vf1);
PS2_VU0_QMFC2(v0, vf2);
f12 = ((union { s32 i; f32 f; }){v0}).f;
v0 = av1_fn_002bdfe0(f12);
return v0;
return 0;
}
s32 func_00303298(s32 a0) {
s32 at = 0;
s32 v0 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
(void)at;
(void)v0;
(void)f0;
(void)f12;
(void)a0;
at = (s32)0x40000000U;
f0 = 2.0f;
v0 = *(s32 *)PS2_PTR(a0 + 200);
PS2_VU0_QMTC2(vf2, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0_LQC2(vf1, 1040, v0);
PS2_VU0_VBC(mul, z, x, vf2, vf2, vf1);
PS2_VU0_QMFC2(v0, vf2);
f12 = ((union { s32 i; f32 f; }){v0}).f;
v0 = av1_fn_002bdfe0(f12);
return v0;
return 0;
}
