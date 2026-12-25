#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00353838(s32);
extern s32 av1_fn_00353770(s32);

s32 func_003526D8(s32 a0, s32 a1, s32 a2) {
s32 at = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f2 = 0.0f;
f32 f20 = 0.0f;
(void)at;
(void)s0;
(void)s1;
(void)v0;
(void)f0;
(void)f1;
(void)f2;
(void)f20;
(void)a0;
(void)a1;
(void)a2;
s0 = a1;
s1 = a2;
a0 = s0;
f0 = av1_fn_00353838(a0);
f20 = f0;
a0 = s1;
f0 = av1_fn_00353838(a0);
f2 = f0;
at = (s32)0x33d60000U;
at = at | 0xbf95;
f1 = 1.00000001e-07f;
f0 = f20 - f2;
v0 = 1;
PS2_FPU_ABS_S(f0, f0);
if (!(f0 < f1)) { v0 = 0; goto L_00352734; }
L_00352734:;
{ int c23 = (v0 == 0);
if (c23) goto L_00352758; }
a0 = s0;
v0 = av1_fn_00353770(a0);
s0 = v0;
a0 = s1;
v0 = av1_fn_00353770(a0);
{ int c30 = (0 == 0);
v0 = (u32)s0 < (u32)v0;
if (c30) goto L_0035276c; }
L_00352758:;
{ int c34 = ((f20 < f2));
v0 = 1;
if (c34) goto L_0035276c; }
v0 = 0;
L_0035276c:;
return v0;
return 0;
}
