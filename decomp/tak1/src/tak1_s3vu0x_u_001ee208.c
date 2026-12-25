#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32, s32);

void func_001EE208(s32 a0) {
s32 a0_1 = 0;
s32 a1 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_2 = 0;
ps2_u128 vf_1;
f32 f0 = 0.0f;
#if !defined(__mips__)
vf_1 = PS2_U128_ZERO;
#endif
(void)a0_1;
(void)a1;
(void)s0;
(void)v0;
(void)v0_2;
(void)vf_1;
(void)f0;
(void)a0;
a1 = 0;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 0);
a0_1 = *(s32 *)PS2_PTR(v0 + 164);
f0 = av1_fn_002be0f8(a0_1, a1);
v0_2 = *(s32 *)PS2_PTR(s0 + 0);
vf_1 = PS2_LQ(PS2_PTR(v0_2 + 128));
PS2_VU0J_SETI_K(y, vf_1, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0J_SQC2(vf_1, 128, v0_2);
return;
}
