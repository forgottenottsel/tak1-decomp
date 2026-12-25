#include "ps2_types.h"
#include "ps2_vu0_mmi.h"



void func_002D13C0(s32 a0, ps2_u128 a1, s32 a2, f32 f12) {
s32 a1_1 = 0;
ps2_u128 q2;
ps2_u128 q3;
ps2_u128 q5;
#if !defined(__mips__)
q2 = PS2_U128_ZERO;
q3 = PS2_U128_ZERO;
#endif
(void)a1_1;
(void)q2;
(void)q3;
(void)q5;
(void)a0;
(void)a1;
(void)a2;
(void)f12;
q5 = a1;
PS2_MMI_ZERO_NV(q3);
*(ps2_u128 *)PS2_PTR(a0 + 16) = q5;
a1_1 = 1;
*(ps2_u128 *)PS2_PTR(a0 + 64) = q3;
q2 = *(ps2_u128 *)PS2_PTR(a2 + 0);
*(f32 *)PS2_PTR(a0 + 48) = f12;
*(ps2_u128 *)PS2_PTR(a0 + 32) = q2;
*(s8 *)PS2_PTR(a0 + 0) = a1_1;
*(s8 *)PS2_PTR(a0 + 1) = 0;
*(s32 *)PS2_PTR(a0 + 52) = 0;
*(s8 *)PS2_PTR(a0 + 2) = 0;
return;
}
