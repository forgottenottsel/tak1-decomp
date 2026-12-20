#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00376710(void);
extern s32 av1_fn_0038b510(s32);
extern u8 av1_g_003e99c0[];

s32 func_00376760(void) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_4 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)a0_1;
(void)a0_2;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_4;
(void)v1;
(void)v1_1;
v0 = av1_fn_00376710();
{ int c4 = (v0 == 0);
v0_1 = (s32)0x3f0000U;
if (c4) goto L_00376780; }
{ int c6 = (0 == 0);
v0_2 = *(s16 *)PS2_PTR(PS2_ADDR(av1_g_003e99c0));
if (c6) goto L_003767a0; }
L_00376780:;
a0_1 = PS2_ADDR(stk);
v0 = av1_fn_0038b510(a0_1);
v0_4 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
a0_2 = 540;
v1 = (s32)((u32)v0_4 >> 13);
v0_2 = v0_4 >> 21;
v1_1 = v1 & 0x7;
if (v1_1 == 0) v0_2 = a0_2;
L_003767a0:;
return v0_2;
return 0;
}
