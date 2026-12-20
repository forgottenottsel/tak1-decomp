#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a27b8(s32, s32, s32);
extern s32 av1_fn_002b4798(s32, s32, s32, s32, f32);

s32 func_002B4728(s32 a0, s32 a1, s32 a2, f32 f12) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a2_1 = 0;
s32 a2_2 = 0;
s32 a3_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
f32 f0 = 0.0f;
f32 f20 = 0.0f;
f32 f12_1 = 0.0f;
f32 f20_1 = 0.0f;
ps2_u128 stk_[1];
(void)a0_1;
(void)a1_1;
(void)a1_2;
(void)a2_1;
(void)a2_2;
(void)a3_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)f0;
(void)f20;
(void)a0;
(void)a1;
(void)a2;
(void)f12;
(void)f12_1;
(void)f20_1;
s0 = a1;
s1 = a2;
f20_1 = f12;
a1_1 = PS2_ADDR(((u8 *)stk_));
a2_1 = PS2_ADDR(((u8 *)stk_) + 4);
v0 = av1_fn_002a27b8(a0, a1_1, a2_1);
if (v0 == 0) { a1_2 = *(s32 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 4)); goto L_002b4778; }
a1_2 = *(s32 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 4));
a2_2 = s0;
a0_1 = *(s32 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 0));
a3_1 = s1;
f12_1 = f20_1;
v0_1 = av1_fn_002b4798(a0_1, a1_2, a2_2, a3_1, f12_1);
{ int c18 = (0 == 0);
if (c18) goto L_002b4780; }
L_002b4778:;
v0_1 = 0;
L_002b4780:;
return v0_1;
return 0;
}
