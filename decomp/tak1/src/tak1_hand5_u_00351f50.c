#include "ps2_types.h"
#include "ps2_vu0_mmi.h"



void func_00351F50(s32 a0, s32 a1, f32 f12) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1_1 = 0;
s32 a2 = 0;
s32 at = 0;
s32 at_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f20 = 0.0f;
(void)a0_1;
(void)a0_2;
(void)a1_1;
(void)a2;
(void)at;
(void)at_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)f0;
(void)f1;
(void)f20;
(void)a0;
(void)a1;
(void)f12;
s0 = a0;
s1 = a1;
v0 = *(s32 *)PS2_PTR(s0 + 236);
{ int c8 = (s1 != v0);
f20 = f12;
if (c8) goto L_00351fac; }
f0 = *(f32 *)PS2_PTR(s0 + 240);
v0_1 = 1;
at = (s32)0x33d60000U;
at_1 = at | 0xbf95;
f1 = 1.00000001e-07f;
f0 = f20 - f0;
PS2_FPU_ABS_S(f0, f0);
if (!(f0 < f1)) { v0_1 = 0; goto L_00351fa4; }
L_00351fa4:;
if (v0_1 != 0) {  goto L_00351fd8; }
L_00351fac:;
a2 = *(s32 *)PS2_PTR(s0 + 32);
a1_1 = s1;
f12 = f20;
v1 = *(s32 *)PS2_PTR(a2 + 32);
a0_1 = *(s16 *)PS2_PTR(v1 + 248);
v0_2 = *(s32 *)PS2_PTR(v1 + 252);
a0_2 = a2 + a0_1;
v0 = PS2_CALLFN(s32, (s32, s32, s32, f32), v0_2)(a0_2, a1_1, a2, f12);
*(f32 *)PS2_PTR(s0 + 240) = f20;
*(s32 *)PS2_PTR(s0 + 236) = s1;
L_00351fd8:;
return;
}
