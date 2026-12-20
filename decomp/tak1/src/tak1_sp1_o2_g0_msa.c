#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002eea88(s32, s32);
extern u8 av1_g_0042c6e8[];

void func_001D6418(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
s32 v1_3 = 0;
s32 v1_4 = 0;
s32 v1_5 = 0;
ps2_u128 stk_[2]; u8 *stk = (u8 *)stk_;
(void)a0_1;
(void)a0_2;
(void)a1;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)v1_3;
(void)v1_4;
(void)v1_5;
(void)a0;
a1 = 0;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 156);
v1 = *(s32 *)PS2_PTR(v0 + 896);
*(s32 *)PS2_PTR(v1 + 1508) = 0;
v0_1 = *(s32 *)PS2_PTR(s0 + 156);
v1_1 = (s32)0x430000U;
v1_2 = *(s32 *)PS2_PTR(PS2_ADDR(av1_g_0042c6e8));
a0_1 = *(s32 *)PS2_PTR(v0_1 + 896);
v1_3 = ~(0 | v1_2);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 16)) = v1_3;
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = v1_3;
v0_2 = *(s32 *)PS2_PTR(a0_1 + 16);
v0_3 = v0_2 & v1_3;
*(s32 *)PS2_PTR(a0_1 + 16) = v0_3;
v1_4 = *(s32 *)PS2_PTR(s0 + 156);
*(s32 *)PS2_PTR(v1_4 + 896) = 0;
a0_2 = *(s32 *)PS2_PTR(s0 + 0);
v0 = av1_fn_002eea88(a0_2, a1);
v1_5 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(v1_5 + 40) = 0;
return;
}
