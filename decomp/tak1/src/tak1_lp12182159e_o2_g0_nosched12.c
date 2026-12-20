#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d2b8(s32);

void func_0034E1D8(s32 a0) {
s32 a0_1 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_6 = 0;
s32 v0_7 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
(void)a0_1;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_6;
(void)v0_7;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)a0;
v0 = *(s32 *)PS2_PTR(a0 + 160);
s0 = a0 + 160;
if (v0 == 0) goto L_0034e250;
L_0034e1f0:;
a0_1 = *(s32 *)PS2_PTR(s0 + 0);
v1 = *(s32 *)PS2_PTR(s0 + 4);
v0_1 = *(s32 *)PS2_PTR(a0_1 + 112);
*(s32 *)PS2_PTR(s0 + 0) = v0_1;
if (v1 != a0_1) goto L_0034e210;
v0_2 = *(s32 *)PS2_PTR(a0_1 + 108);
*(s32 *)PS2_PTR(s0 + 4) = v0_2;
if (0 == 0) goto L_0034e21c;
L_0034e210:;
v1_1 = *(s32 *)PS2_PTR(a0_1 + 112);
v0_3 = *(s32 *)PS2_PTR(a0_1 + 108);
*(s32 *)PS2_PTR(v1_1 + 108) = v0_3;
L_0034e21c:;
v0_4 = *(u8 *)PS2_PTR(s0 + 8);
{ int c18 = (v0_4 == 0);
if (c18) { *(s32 *)PS2_PTR(a0_1 + 112) = 0; goto L_0034e238; } }
v0 = av1_fn_0021d2b8(a0_1);
v0_6 = *(s32 *)PS2_PTR(s0 + 12);
if (0 == 0) goto L_0034e240;
L_0034e238:;
*(s32 *)PS2_PTR(a0_1 + 108) = 0;
v0_6 = *(s32 *)PS2_PTR(s0 + 12);
L_0034e240:;
v1_2 = *(s32 *)PS2_PTR(s0 + 0);
v0_7 = v0_6 + -1;
*(s32 *)PS2_PTR(s0 + 12) = v0_7;
if (v1_2 != 0) goto L_0034e1f0;
L_0034e250:;
return;
}
