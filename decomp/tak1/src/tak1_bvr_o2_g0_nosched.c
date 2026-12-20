#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002eea88(s32, s32);

void func_0030F088(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a0_1;
(void)a0_2;
(void)a1_1;
(void)a1_2;
(void)s0;
(void)v0;
(void)v0_1;
(void)v1;
(void)v1_1;
(void)a0;
(void)a1;
s0 = a0;
*(s32 *)PS2_PTR(s0 + 1512) = a1;
*(s32 *)PS2_PTR(a1 + 1508) = s0;
a1_1 = *(s32 *)PS2_PTR(s0 + 1512);
v0 = av1_fn_002eea88(a0, a1_1);
v1 = *(s32 *)PS2_PTR(s0 + 1512);
a1_2 = *(s32 *)PS2_PTR(v1 + 184);
{ int c10 = (a1_2 == 0);
*(s32 *)PS2_PTR(s0 + 988) = a1_2;
if (c10) goto L_0030f0d4; }
v1_1 = *(s32 *)PS2_PTR(a1_2 + 0);
a0_1 = *(s16 *)PS2_PTR(v1_1 + 48);
v0_1 = *(s32 *)PS2_PTR(v1_1 + 52);
a0_2 = a1_2 + a0_1;
v0 = PS2_CALLFN(s32, (s32, s32), v0_1)(a0_2, a1_2);
{ int c17 = (0 == 0);
*(s32 *)PS2_PTR(s0 + 40) = v0;
if (c17) goto L_0030f0d8; }
L_0030f0d4:;
*(s32 *)PS2_PTR(s0 + 40) = 0;
L_0030f0d8:;
return;
}
s32 func_00337018(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a0_1;
(void)a0_2;
(void)a1_1;
(void)a1_2;
(void)a2;
(void)v0;
(void)v0_1;
(void)v1;
(void)v1_1;
(void)a0;
(void)a1;
v0 = 12;
a1_1 = a1 * v0;
v1 = a1_1 + a0;
a2 = *(s32 *)PS2_PTR(v1 + 32);
a1_2 = a1_1 + 24;
a0_1 = a0 + a1_2;
v1_1 = *(s16 *)PS2_PTR(a2 + 72);
v0_1 = *(s32 *)PS2_PTR(a2 + 76);
a0_2 = a0_1 + v1_1;
v0 = PS2_CALLFN(s32, (s32, s32, s32), v0_1)(a0_2, a1_2, a2);
return v0;
return 0;
}
