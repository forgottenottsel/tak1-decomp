#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001f7f20(void);
extern s32 av1_fn_002880b0(s32, s32, s32, s32);
extern s32 av1_fn_00288340(s32);
extern s32 av1_fn_00288480(s32);
extern s32 av1_fn_002bf9a0(s32, f32);
extern s32 av1_fn_002c0900(s32, s32, s32);
extern u8 av1_g_00423d68[];
extern u8 av1_g_00426e38[];

void func_001F5710(s32 a0) {
s32 at = 0;
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
f32 f12 = 0.0f;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)at;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)s0;
(void)f12;
(void)a0;
a2 = (s32)0x420000U;
a2 = PS2_ADDR(av1_g_00423d68);
s0 = a0;
a1 = PS2_ADDR(stk);
v1 = *(s32 *)PS2_PTR(s0 + 0);
v0 = *(s32 *)PS2_PTR(v1 + 164);
a0 = *(s32 *)PS2_PTR(v0 + 12);
v0 = av1_fn_002c0900(a0, a1, a2);
v1 = *(s32 *)PS2_PTR(s0 + 220);
v1 = v1 & 0x8;
{ int c13 = (v1 != 0);
if (c13) goto L_001f5770; }
at = (s32)0x3e4c0000U;
at = at | 0xcccd;
f12 = 0.200000003f;
a0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
v0 = av1_fn_002bf9a0(a0, f12);
v0 = *(s32 *)PS2_PTR(s0 + 220);
v0 = v0 | 0x8;
{ int c22 = (0 == 0);
*(s32 *)PS2_PTR(s0 + 220) = v0;
if (c22) goto L_001f5794; }
L_001f5770:;
at = (s32)0x3f800000U;
f12 = 1.0f;
a0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
v0 = av1_fn_002bf9a0(a0, f12);
v1 = *(s32 *)PS2_PTR(s0 + 220);
v0 = (s32)0xffff0000U;
v0 = v0 | 0xfff7;
v1 = v1 & v0;
*(s32 *)PS2_PTR(s0 + 220) = v1;
L_001f5794:;
return;
}
void func_001F6508(s32 a0) {
s32 v0 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
(void)v0;
(void)a1;
(void)a2;
(void)a3;
(void)s0;
(void)s1;
(void)s2;
(void)a0;
s1 = a0;
v0 = av1_fn_001f7f20();
s2 = v0;
v0 = *(s32 *)PS2_PTR(s1 + 144);
{ int c9 = (s2 == v0);
if (c9) goto L_001f6574; }
a0 = *(s32 *)PS2_PTR(s1 + 240);
v0 = av1_fn_00288340(a0);
{ int c13 = (v0 != 0);
if (c13) { *(s32 *)PS2_PTR(s1 + 144) = s2; goto L_001f6570; } }
s0 = s1 + 240;
a0 = s0;
v0 = av1_fn_00288480(a0);
a1 = *(s32 *)PS2_PTR(s1 + 0);
a0 = (s32)0x420000U;
a0 = PS2_ADDR(av1_g_00426e38);
a3 = s0;
a2 = a1 + 128;
a1 = a1 + 64;
v0 = av1_fn_002880b0(a0, a1, a2, a3);
*(s32 *)PS2_PTR(s1 + 144) = s2;
L_001f6570:;
L_001f6574:;
return;
}
