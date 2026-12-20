#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0024d540(s32, s32);
extern u8 av1_g_00437330[];

void func_001AFE90(s32 a0, f32 f12, f32 f13) {
s32 at = 0;
s32 at_1 = 0;
s32 at_2 = 0;
s32 at_3 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f2 = 0.0f;
(void)at;
(void)at_1;
(void)at_2;
(void)at_3;
(void)v0;
(void)v0_1;
(void)f0;
(void)f1;
(void)f2;
(void)a0;
(void)f12;
(void)f13;
v0 = *(u8 *)PS2_PTR(a0 + 344);
{ int c1 = (v0 != 0);
v0_1 = 1;
if (c1) goto L_001afed8; }
at = (s32)0x3f330000U;
at_1 = at | 0x3333;
f1 = 0.699999988f;
at_2 = (s32)0xbe990000U;
at_3 = at_2 | 0x999a;
f0 = -0.300000012f;
f1 = f12 + f1;
f2 = *(f32 *)PS2_PTR(a0 + 320);
f0 = f12 + f0;
*(f32 *)PS2_PTR(a0 + 332) = f13;
*(f32 *)PS2_PTR(a0 + 336) = f2;
*(s8 *)PS2_PTR(a0 + 344) = v0_1;
*(f32 *)PS2_PTR(a0 + 324) = f0;
*(f32 *)PS2_PTR(a0 + 316) = f1;
*(f32 *)PS2_PTR(a0 + 320) = f12;
L_001afed8:;
return;
}
s32 func_0024D928(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
(void)a2;
v0 = 12;
v1 = 84;
a1 = a1 * v0;
a0 = a0 * v1;
v0 = (s32)0x430000U;
v0 = PS2_ADDR(av1_g_00437330);
a1 = a1 + v0;
a0 = a0 + a1;
*(s32 *)PS2_PTR(a0 + 0) = a2;
*(s32 *)PS2_PTR(a0 + 4) = 0;
v0 = av1_fn_0024d540(a0, a1);
return v0;
return 0;
}
