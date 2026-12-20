#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00202380(s32, s32);

s32 func_001D8110(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
ps2_u128 q2 = PS2_U128_ZERO;
f32 f0 = 0.0f;
(void)v0;
(void)v1;
(void)a1;
(void)q2;
(void)f0;
a1 = 0;
f0 = *(f32 *)PS2_PTR(a0 + 228);
PS2_MMI_PEXTLW(q2, f0, a1);
v1 = *(s32 *)PS2_PTR(a0 + 156);
PS2_MMI_PEXTLW(q2, a1, q2);
*(ps2_u128 *)PS2_PTR(v1 + 1312) = q2;
a0 = *(s32 *)PS2_PTR(a0 + 156);
v0 = av1_fn_00202380(a0, a1);
return v0;
}
