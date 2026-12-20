#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0033f760(void);
extern s32 av1_fn_00340258(s32, s32, s32);
extern s32 av1_g_00421628;

void func_00128238(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a0_6 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 at = 0;
s32 at_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_8 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
s32 v1_3 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f20 = 0.0f;
ps2_u128 stk_[1];
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a0_6;
(void)a1;
(void)a1_1;
(void)a2_1;
(void)at;
(void)at_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_8;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)v1_3;
(void)f0;
(void)f1;
(void)f20;
(void)a0;
a1 = av1_g_00421628;
v1 = *(s32 *)PS2_PTR(a1 + 20956);
v0 = *(s32 *)PS2_PTR(v1 + 44);
v0_1 = v0 >> 11;
v0_2 = v0_1 & 0x1;
{ int c10 = (v0_2 != 0);
s0 = a0;
if (c10) goto L_001282f4; }
v0_3 = (s32)0x70000U;
s1 = s0 + v0_3;
v1_1 = *(u8 *)PS2_PTR(s1 + 31449);
{ int c15 = (v1_1 != 0);
if (c15) goto L_00128298; }
v0_4 = *(s32 *)PS2_PTR(s0 + 416);
a0_1 = *(s16 *)PS2_PTR(v0_4 + 944);
v1_2 = *(s32 *)PS2_PTR(v0_4 + 948);
a0 = s0 + a0_1;
PS2_CALLFN(void, (s32), v1_2)(a0);
{ int c22 = (0 == 0);
if (c22) goto L_001282f8; }
L_00128298:;
f0 = av1_fn_0033f760();
at = (s32)0xbe4c0000U;
at_1 = at | 0xcccd;
f1 = -0.200000003f;
a0_2 = (s32)0x20000U;
a0_3 = a0_2 | 0x93f0;
a1_1 = PS2_ADDR(((u8 *)stk_));
f20 = f0 * f1;
a0_4 = s0 + a0_3;
a2_1 = PS2_ADDR(((u8 *)stk_) + 4);
v0 = av1_fn_00340258(a0_4, a1_1, a2_1);
f0 = *(f32 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 4));
if (!(f0 == f20)) {  goto L_001282f8; }
*(s8 *)PS2_PTR(s1 + 31449) = 0;
v0_8 = *(s32 *)PS2_PTR(s0 + 416);
a0_5 = *(s16 *)PS2_PTR(v0_8 + 944);
v1_3 = *(s32 *)PS2_PTR(v0_8 + 948);
a0_6 = s0 + a0_5;
PS2_CALLFN(void, (s32), v1_3)(a0_6);
L_001282f4:;
L_001282f8:;
return;
}
