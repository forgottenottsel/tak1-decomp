#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002f49d8(s32);

void func_002FDC80(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)a0_1;
(void)a0_2;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v1;
(void)v1_1;
(void)f0;
(void)f1;
(void)a0;
s0 = a0;
a0_1 = *(s32 *)PS2_PTR(s0 + 0);
v0 = av1_fn_002f49d8(a0_1);
v1 = v0;
{ int c7 = (v1 < 0);
v0_1 = 12;
if (c7) goto L_002fdcc8; }
a0_2 = *(s32 *)PS2_PTR(s0 + 44);
v0_2 = v1 * v0_1;
v0_3 = v0_2 + a0_2;
v1_1 = *(s32 *)PS2_PTR(v0_3 + 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = v1_1;
f0 = *(f32 *)PS2_PTR(v0_3 + 4);
*(f32 *)PS2_PTR(PS2_ADDR(stk + 4)) = f0;
f1 = *(f32 *)PS2_PTR(v0_3 + 8);
*(f32 *)PS2_PTR(PS2_ADDR(stk + 8)) = f1;
L_002fdcc8:;
return;
}
