#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0037cdc8(f32, f32);

s32 func_00197BB0(s32 a0, s32 a1) {
s32 v0 = 0;
ps2_u128 q2;
f32 f12 = 0.0f;
f32 f13 = 0.0f;
PS2_VU0_TOK(vtok);
#if !defined(__mips__)
q2 = PS2_U128_ZERO;
#endif
(void)vtok;
(void)v0;
(void)q2;
(void)f12;
(void)f13;
(void)a0;
(void)a1;
{ int c1 = (a1 == 0);
if (c1) goto L_00197bec; }
PS2_VU0_LQC2_TM(vtok, vf1, 1312, a0);
PS2_VU0_LQC2_TM(vtok, vf2, 1296, a0);
PS2_VU0_VBC_T(vtok, sub, z, z, vf3, vf2, vf1);
PS2_VU0_VBC_T(vtok, sub, y, y, vf2, vf2, vf1);
PS2_VU0_VBC_T(vtok, sub, z, x, vf3, vf0, vf3);
PS2_VU0_QMFC2_T(vtok, q2, vf2);
PS2_MMI_PROT3W(q2, q2);
PS2_MMI_W0_F(f12, q2);
PS2_VU0_QMFC2_T(vtok, v0, vf3);
f13 = ((union { s32 i; f32 f; }){v0}).f;
{ int c13 = (0 == 0);
if (c13) goto L_00197c14; }
L_00197bec:;
PS2_VU0_LQC2_TM(vtok, vf1, 1264, a0);
PS2_VU0_LQC2_TM(vtok, vf2, 1280, a0);
PS2_VU0_VBC_T(vtok, sub, y, y, vf3, vf2, vf1);
PS2_VU0_VBC_T(vtok, sub, z, z, vf2, vf2, vf1);
PS2_VU0_VBC_T(vtok, sub, y, x, vf3, vf0, vf3);
PS2_VU0_QMFC2_T(vtok, q2, vf2);
PS2_MMI_PEXTUW_Z_W2(q2, q2);
PS2_MMI_W0_F(f13, q2);
PS2_VU0_QMFC2_T(vtok, v0, vf3);
f12 = ((union { s32 i; f32 f; }){v0}).f;
L_00197c14:;
v0 = ((s32 (*)(f32, f32))av1_fn_0037cdc8)(f12, f13);
return v0;
return 0;
}
