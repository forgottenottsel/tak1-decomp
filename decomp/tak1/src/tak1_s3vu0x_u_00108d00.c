#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b550(s32);
extern s32 av1_fn_002710e0(s32, s32, s32);
extern u8 av1_g_00437778[];

void func_00108D00(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 v0 = 0;
ps2_u128 vf_1;
f32 f0 = 0.0f;
#if !defined(__mips__)
vf_1 = PS2_U128_ZERO;
#endif
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a1;
(void)a2;
(void)s0;
(void)v0;
(void)vf_1;
(void)f0;
(void)a0;
f0 = 0.0f;
a1 = 1;
s0 = a0;
a0_1 = (s32)0x430000U;
vf_1 = PS2_LQ(PS2_PTR(s0 + 112));
a2 = s0 + 112;
PS2_VU0J_SETI_K(x, vf_1, ((union { f32 f; s32 i; }){f0}).i);
a0_2 = PS2_ADDR(av1_g_00437778);
PS2_VU0J_SQC2(vf_1, 112, s0);
v0 = av1_fn_002710e0(a0_2, a1, a2);
a0_3 = s0;
v0 = av1_fn_0010b550(a0_3);
return;
}
