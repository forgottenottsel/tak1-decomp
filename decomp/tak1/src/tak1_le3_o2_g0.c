#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002ae3e8(s32, s32, s32);
extern s32 av1_fn_002ae948(s32, s32);
extern s32 av1_fn_002bfd28(s32, s32);
extern s32 av1_fn_002c03d0(s32);

void func_0026D1F8(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
(void)a0_1;
(void)a1_1;
(void)a2_1;
(void)s0;
(void)s1;
(void)s2;
(void)v0;
(void)v0_1;
(void)a0;
(void)a1;
(void)a2;
a0 = a1;
s1 = 0;
s2 = a2;
{ int c7 = (s2 <= 0);
if (c7) goto L_0026d240; }
s0 = a0;
L_0026d220:;
a0_1 = s0;
a1_1 = 0;
a2_1 = 0;
s1 = s1 + 1;
v0 = av1_fn_002ae3e8(a0_1, a1_1, a2_1);
v0_1 = s1 < s2;
{ int c16 = (v0_1 != 0);
s0 = s0 + 544;
if (c16) goto L_0026d220; }
L_0026d240:;
return;
}
void func_0026D258(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
(void)a0_1;
(void)a1_1;
(void)s0;
(void)s1;
(void)s2;
(void)v0;
(void)v0_1;
(void)a0;
(void)a1;
(void)a2;
a0 = a1;
s1 = 0;
s2 = a2;
{ int c7 = (s2 <= 0);
if (c7) goto L_0026d29c; }
s0 = a0;
L_0026d280:;
a0_1 = s0;
a1_1 = 0;
v0 = av1_fn_002ae948(a0_1, a1_1);
s1 = s1 + 1;
v0_1 = s1 < s2;
{ int c15 = (v0_1 != 0);
s0 = s0 + 544;
if (c15) goto L_0026d280; }
L_0026d29c:;
return;
}
void func_002C0BF8(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v1 = 0;
(void)a0_1;
(void)a1_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)v1;
(void)a0;
(void)a1;
(void)a2;
a1_1 = a1 & 0xff;
s1 = a2;
v0 = av1_fn_002bfd28(a0, a1_1);
s0 = v0;
{ int c8 = (s0 == 0);
if (c8) {  goto L_002c0ca0; } }
a0_1 = s0;
v0_1 = av1_fn_002c03d0(a0_1);
v1 = *(s32 *)PS2_PTR(s0 + 216);
PS2_VU0_LQC2(vf4, 48, v0_1);
PS2_VU0_LQC2(vf6, 48, v1);
PS2_VU0_LQC2(vf7, 16, v1);
PS2_VU0_LQC2(vf8, 32, v1);
PS2_VU0_LQC2(vf5, 0, v1);
PS2_VU0_LQC2(vf3, 0, v0_1);
PS2_VU0_LQC2(vf2, 16, v0_1);
PS2_VU0_LQC2(vf1, 32, v0_1);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf5);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf5);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf5);
PS2_VU0_VBC(madd, w, xyzw, vf5, vf4, vf5);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf7);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf7);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf7);
PS2_VU0_VBC(madd, w, xyzw, vf7, vf4, vf7);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf8);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf8);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf8);
PS2_VU0_VBC(madd, w, xyzw, vf8, vf4, vf8);
PS2_VU0_ABC(mul, x, xyzw, vf3, vf6);
PS2_VU0_ABC(madd, y, xyzw, vf2, vf6);
PS2_VU0_ABC(madd, z, xyzw, vf1, vf6);
PS2_VU0_VBC(madd, w, xyzw, vf6, vf4, vf6);
PS2_VU0_SQC2(vf6, 48, s1);
PS2_VU0_SQC2(vf5, 0, s1);
PS2_VU0_SQC2(vf7, 16, s1);
PS2_VU0_SQC2(vf8, 32, s1);
L_002c0ca0:;
return;
}
