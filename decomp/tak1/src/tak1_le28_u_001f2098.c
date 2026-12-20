#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c2b60(s32);
extern u8 av1_g_00403bd0[];
extern u8 av1_g_00403cc0[];
extern u8 av1_g_00426c90[];

s32 func_001F2098(s32 a0, s32 a1, s32 a2) {
typedef struct OPENTAK_MAY_ALIAS { s32 w[2]; } blk8_4;
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a3_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_3 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
ps2_u128 stk_[1];
(void)a0_1;
(void)a0_2;
(void)a3_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)v0_3;
(void)v1;
(void)v1_1;
(void)a0;
(void)a1;
(void)a2;
v0 = (s32)0x400000U;
v0_1 = PS2_ADDR(av1_g_00403bd0);
s0 = a0;
s1 = a2;
*(s32 *)PS2_PTR(s0 + 0) = a1;
a0_1 = s0 + 8;
*(s32 *)PS2_PTR(s0 + 4) = v0_1;
v0 = av1_fn_001c2b60(a0_1);
a0_2 = (s32)0x420000U;
v1 = (s32)0x400000U;
a3_1 = PS2_ADDR(av1_g_00426c90);
*(blk8_4 *)(((u8 *)stk_) + 0) = *(blk8_4 *)PS2_PTR(a3_1 + 0);
v1_1 = PS2_ADDR(av1_g_00403cc0);
*(s32 *)PS2_PTR(s0 + 156) = s1;
v0_3 = s0;
*(s32 *)PS2_PTR(s0 + 160) = v1_1;
*(s32 *)PS2_PTR(s0 + 164) = s0;
*(blk8_4 *)PS2_PTR(s0 + 168) = *(blk8_4 *)(((u8 *)stk_) + 0);
return v0_3;
return 0;
}
