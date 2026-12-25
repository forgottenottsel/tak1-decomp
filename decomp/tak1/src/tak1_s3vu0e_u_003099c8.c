#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32, s32);
extern s32 av1_fn_0021d348(s32);
extern s32 av1_fn_0028ffc8(s32, s32, s32, s32);
extern s32 av1_fn_002be098(void);
extern s32 av1_fn_002be150(s32, s32, s32);
extern s32 av1_fn_002c0900(s32, s32, s32);
extern u8 av1_g_00440c20[];

void func_003099C8(s32 a0, s32 a1) {
s32 a2 = 0;
s32 a3 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 v0 = 0;
ps2_u128 vf_1;
f32 f0 = 0.0f;
ps2_u128 stk_[3];
#if !defined(__mips__)
vf_1 = PS2_U128_ZERO;
#endif
(void)a2;
(void)a3;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)v0;
(void)vf_1;
(void)f0;
(void)a0;
(void)a1;
s0 = a0;
s1 = a1;
v0 = av1_fn_002be098();
a2 = PS2_ADDR(((u8 *)stk_));
s2 = v0;
a0 = s0;
a1 = s1;
v0 = av1_fn_002be150(a0, a1, a2);
s4 = v0;
a0 = s0;
a1 = s1;
f0 = av1_fn_002be0f8(a0, a1);
vf_1 = PS2_LQ(((u8 *)stk_) + 16);
s3 = PS2_ADDR(((u8 *)stk_) + 16);
a0 = s0;
PS2_VU0J_SETI_K(x, vf_1, ((union { f32 f; s32 i; }){f0}).i);
a1 = s1;
PS2_VU0J_SQC2(vf_1, 16, ((u8 *)stk_));
f0 = av1_fn_002be0f8(a0, a1);
vf_1 = PS2_LQ(((u8 *)stk_) + 16);
a0 = s0;
a1 = s1;
PS2_VU0J_SETI_K(y, vf_1, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0J_SQC2(vf_1, 16, ((u8 *)stk_));
f0 = av1_fn_002be0f8(a0, a1);
vf_1 = PS2_LQ(((u8 *)stk_) + 16);
a1 = PS2_ADDR(((u8 *)stk_) + 32);
a2 = s4;
PS2_VU0J_SETI_K(z, vf_1, ((union { f32 f; s32 i; }){f0}).i);
PS2_VU0J_SQC2(vf_1, 16, ((u8 *)stk_));
v0 = *(s32 *)PS2_PTR(s2 + 164);
a0 = *(s32 *)PS2_PTR(v0 + 12);
v0 = av1_fn_002c0900(a0, a1, a2);
a0 = (s32)0x440000U;
a2 = *(s32 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 32));
a0 = PS2_ADDR(av1_g_00440c20);
a1 = s2;
a3 = s3;
v0 = av1_fn_0028ffc8(a0, a1, a2, a3);
v0 = *(u8 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 0));
{ int c56 = (v0 == 0);
if (c56) goto L_00309ac4; }
{ int c58 = (s4 == 0);
if (c58) goto L_00309ac8; }
a0 = s4;
v0 = av1_fn_0021d348(a0);
L_00309ac4:;
L_00309ac8:;
return;
}
