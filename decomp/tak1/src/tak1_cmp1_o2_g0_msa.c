#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002af1c8(s32);
extern s32 av1_fn_003303b0(s32, s32);
extern s32 av1_fn_003307b8(s32, s32);
extern s32 av1_fn_00330ba8(s32, s32, s32);
extern s32 av1_fn_00331230(s32, s32);
extern s32 av1_fn_0033f680(s32);
extern s32 av1_fn_0036d838(s32, s32, s32, s32);
extern s32 av1_fn_00394d68(s32, s32, f32);

s32 func_002DA400(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 s0 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)v0;
(void)v1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)s0;
(void)a0;
(void)a1;
s0 = a0;
v0 = *(u8 *)PS2_PTR(s0 + 110);
{ int c5 = (v0 == 0);
t1 = a1;
if (c5) goto L_002da428; }
v0 = *(u8 *)PS2_PTR(s0 + 17532);
{ int c8 = (v0 != 0);
if (c8) { v0 = *(s32 *)PS2_PTR(s0 + 17536); goto L_002da430; } }
L_002da428:;
{ int c10 = (0 == 0);
v0 = 0;
if (c10) goto L_002da4b8; }
L_002da430:;
{ int c12 = (v0 != 0);
v0 = 0;
if (c12) goto L_002da4b8; }
a1 = *(s32 *)PS2_PTR(s0 + 17528);
a0 = 272;
v1 = *(s32 *)PS2_PTR(s0 + 17524);
a2 = 1088;
v0 = (s32)0x440000U;
v0 = v0 + 22720;
a0 = t1 >> 8;
a0 = a0 & 0x1;
a1 = a1 + v0;
v1 = v1 + a1;
a3 = v1 + 256;
a1 = *(u8 *)PS2_PTR(v1 + 256);
t0 = *(u8 *)PS2_PTR(a3 + 1);
*(s8 *)PS2_PTR(v1 + 256) = a0;
a2 = a1;
*(s8 *)PS2_PTR(a3 + 1) = t1;
*(s8 *)PS2_PTR(PS2_ADDR(stk + 0)) = a1;
v0 = *(u8 *)PS2_PTR(v1 + 256);
{ int c34 = (v0 != a2);
*(s8 *)PS2_PTR(PS2_ADDR(stk + 1)) = t0;
if (c34) goto L_002da4a0; }
v1 = t1 & 0xff;
v0 = t0 & 0xff;
{ int c38 = (v1 == v0);
v0 = 1;
if (c38) goto L_002da4b8; }
L_002da4a0:;
a0 = *(s32 *)PS2_PTR(s0 + 17524);
a2 = a3;
a1 = *(s32 *)PS2_PTR(s0 + 17528);
v0 = av1_fn_0036d838(a0, a1, a2, a3);
*(s32 *)PS2_PTR(s0 + 17536) = 0;
v0 = 1;
L_002da4b8:;
return v0;
return 0;
}
void func_00330A60(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
s32 s6 = 0;
s32 s7 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)v0;
(void)v1;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)s6;
(void)s7;
(void)a0;
(void)a1;
(void)a2;
s1 = a0;
s3 = a1;
s2 = a2;
a0 = s3;
{ int c14 = (s2 == 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = s3;
if (c14) goto L_00330b78; }
v0 = (s32)0x420000U;
s7 = 60;
s6 = v0 + -5975;
s5 = 47;
s4 = 63;
a1 = *(u8 *)PS2_PTR(a0 + 0);
L_00330ab8:;
v1 = a1 + s6;
v0 = *(u8 *)PS2_PTR(v1 + 0);
v0 = v0 & 0x8;
{ int c25 = (v0 == 0);
v0 = a0 + 1;
if (c25) goto L_00330ad4; }
{ int c27 = (0 == 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = v0;
if (c27) goto L_00330b64; }
L_00330ad4:;
{ int c29 = (a1 != s7);
if (c29) goto L_00330b30; }
v0 = *(u8 *)PS2_PTR(a0 + 1);
{ int c32 = (v0 != s5);
if (c32) goto L_00330af0; }
{ int c34 = (0 == 0);
v0 = a0 - s3;
if (c34) goto L_00330b7c; }
L_00330af0:;
{ int c36 = (v0 != s4);
if (c36) { a0 = s1; goto L_00330b14; } }
a1 = a0 - s3;
a1 = s2 - a1;
v0 = av1_fn_003307b8(a0, a1);
v1 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
v1 = v1 + v0;
{ int c43 = (0 == 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = v1;
if (c43) goto L_00330b64; }
L_00330b14:;
a1 = PS2_ADDR(stk);
a2 = s2;
v0 = av1_fn_00330ba8(a0, a1, a2);
v1 = *(u8 *)PS2_PTR(s1 + 4);
v1 = v1 | 0x1;
{ int c50 = (0 == 0);
*(s8 *)PS2_PTR(s1 + 4) = v1;
if (c50) goto L_00330b64; }
L_00330b30:;
a1 = s2;
v0 = av1_fn_003303b0(a0, a1);
s0 = v0;
a0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
a1 = s0;
v0 = av1_fn_00331230(a0, a1);
v1 = *(u8 *)PS2_PTR(s1 + 4);
a0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
v1 = v1 | 0x2;
*(s32 *)PS2_PTR(s1 + 8) = v0;
a0 = a0 + s0;
*(s8 *)PS2_PTR(s1 + 4) = v1;
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = a0;
L_00330b64:;
a0 = *(s32 *)PS2_PTR(PS2_ADDR(stk + 0));
v0 = a0 - s3;
v0 = (u32)v0 < (u32)s2;
{ int c68 = (v0 != 0);
if (c68) { a1 = *(u8 *)PS2_PTR(a0 + 0); goto L_00330ab8; } }
L_00330b78:;
v0 = 0;
L_00330b7c:;
return;
}
