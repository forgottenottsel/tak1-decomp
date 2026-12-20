#include "ps2_vu0_mmi.h"

s32 func_0034D390(s32 a0, s32 a1) {
s32 a2 = 0;
s32 a3 = 0;
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
int fcc = 0;
(void)fcc;
(void)a2;
(void)a3;
(void)v0;
(void)v1;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
v0 = *(s32 *)PS2_PTR(a0 + 16);
PS2_VU0_QMTC2(vf3, a1);
PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
a2 = *(s32 *)PS2_PTR(a0 + 12);
PS2_VU0_LQC2(vf1, 16, v0);
a1 = 1;
PS2_VU0_V3(sub, xyzw, vf1, vf3, vf1);
a3 = 0;
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
v1 = a1 < a2;
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf1, vf2, vf1);
PS2_VU0_QMFC2(v0, vf1);
f1 = ((union { s32 i; f32 f; }){v0}).f;
if (v1 == 0) { v1 = a0 + 20; goto L_0034d41c; }
v1 = a0 + 20;
L_0034d3d0:;
v0 = *(s32 *)PS2_PTR(v1 + 0);
PS2_VU0_LQC2(vf1, 16, v0);
PS2_VU0_V3(sub, xyzw, vf1, vf3, vf1);
PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
PS2_VU0_ABC(add, y, x, vf1, vf1);
PS2_VU0_VBC(madd, z, x, vf1, vf2, vf1);
PS2_VU0_QMFC2(v0, vf1);
f0 = ((union { s32 i; f32 f; }){v0}).f;
if (f0 < f1) { f1 = f0; a3 = a1; }
a1 = a1 + 1;
v0 = a1 < a2;
v1 = v1 + 4;
if (v0 != 0) goto L_0034d3d0;
L_0034d41c:;
v1 = a3 << 2;
{ s32 t_58 = a0 + v1; v1 = t_58; }
v0 = *(s32 *)PS2_PTR(v1 + 16);
return v0;
return 0;
}
