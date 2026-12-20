#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002b8758(s32, s32, s32, s32);
extern s32 av1_fn_002b88a8(s32, s32, s32);
extern s32 av1_fn_003535e0();
extern s32 av1_fn_00381908(s32, s32, s32);
extern u8 av1_g_0041a1e0[];

s32 func_001236E0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
s1 = a2;
s2 = a3;
v1 = *(s32 *)PS2_PTR(a0 + 8);
v0 = v1 < 320;
s3 = t0;
if (v0 == 0) goto L_00123750;
s0 = v1 << 6;
v0 = v1 + 1;
s0 = s0 + 12;
*(s32 *)PS2_PTR(a0 + 8) = v0;
{ s32 t_33 = a0 + s0; s0 = t_33; }
a2 = 24;
a0 = s0;
v0 = av1_fn_00381908(a0, a1, a2);
a1 = s1;
a0 = s0 + 24;
a2 = 32;
v0 = av1_fn_00381908(a0, a1, a2);
*(s32 *)PS2_PTR(s0 + 56) = s2;
*(s32 *)PS2_PTR(s0 + 60) = s3;
v0 = s0;
if (0 == 0) goto L_00123754;
L_00123750:;
v0 = 0;
L_00123754:;
return v0;
return 0;
}
s32 func_002DCCF0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 v0 = 0;
(void)s0;
(void)s1;
(void)s2;
(void)v0;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
v0 = a2;
a2 = a1 & 0xffff;
s0 = a0;
s1 = t0;
s2 = a3;
a3 = v0;
a1 = s1;
a0 = *(s32 *)PS2_PTR(s0 + 164);
v0 = av1_fn_002b8758(a0, a1, a2, a3);
v0 = *(u8 *)PS2_PTR(s0 + 180);
if (v0 == 0) {  goto L_002dcd68; }
{ int c17 = (s2 == 0);
v0 = s1 << 2;
if (c17) goto L_002dcd64; }
a0 = *(s32 *)PS2_PTR(s0 + 164);
{ s32 t_35 = a0 + v0; v0 = t_35; }
v0 = *(s32 *)PS2_PTR(v0 + 240);
{ int c22 = (v0 == 0);
if (c22) goto L_002dcd68; }
v0 = *(s32 *)PS2_PTR(v0 + 12);
{ int c25 = (v0 == 0);
a1 = s1;
if (c25) goto L_002dcd68; }
a2 = 1;
v0 = av1_fn_002b88a8(a0, a1, a2);
L_002dcd64:;
L_002dcd68:;
v0 = 1;
return v0;
return 0;
}
s32 func_003534D8(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 at = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
f32 f0 = 0.0f;
(void)a0_1;
(void)at;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)f0;
(void)a0;
(void)a1;
(void)a2;
at = (s32)0x3f800000U;
f0 = 1.0f;
v0 = (s32)0x420000U;
s0 = a0;
*(s32 *)PS2_PTR(s0 + 28) = 0;
v0_1 = PS2_ADDR(av1_g_0041a1e0);
*(s32 *)PS2_PTR(s0 + 8) = 0;
*(s32 *)PS2_PTR(s0 + 44) = 0;
*(s32 *)PS2_PTR(s0 + 52) = 0;
*(s32 *)PS2_PTR(s0 + 60) = 0;
*(s8 *)PS2_PTR(s0 + 64) = 0;
*(s32 *)PS2_PTR(s0 + 0) = a1;
*(s32 *)PS2_PTR(s0 + 4) = a2;
*(f32 *)PS2_PTR(s0 + 40) = f0;
*(f32 *)PS2_PTR(s0 + 48) = f0;
*(f32 *)PS2_PTR(s0 + 56) = f0;
*(s32 *)PS2_PTR(s0 + 80) = v0_1;
v0_2 = av1_fn_003535e0();
v0_3 = v0_2 ^ 0x1;
a0_1 = s0;
*(s8 *)PS2_PTR(s0 + 12) = v0_3;
v0_4 = av1_fn_003535e0(a0_1);
*(s8 *)PS2_PTR(s0 + 13) = v0_4;
v0_5 = 1000;
*(s32 *)PS2_PTR(s0 + 24) = 0;
*(s32 *)PS2_PTR(s0 + 16) = v0_5;
v0_6 = s0;
*(s32 *)PS2_PTR(s0 + 68) = 0;
*(s32 *)PS2_PTR(s0 + 32) = 0;
*(s32 *)PS2_PTR(s0 + 76) = 0;
*(s32 *)PS2_PTR(s0 + 72) = 0;
return v0_6;
return 0;
}
