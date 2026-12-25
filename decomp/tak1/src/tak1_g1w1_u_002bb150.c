#include "ps2_types.h"
#include "ps2_vu0_mmi.h"



s32 func_002BB150(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a3 = 0;
s32 a3_1 = 0;
s32 t0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_10 = 0;
s32 v0_11 = 0;
s32 v0_12 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v0_7 = 0;
s32 v0_8 = 0;
s32 v0_9 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
s32 v1_3 = 0;
s32 v1_4 = 0;
(void)a0_1;
(void)a3;
(void)a3_1;
(void)t0;
(void)v0;
(void)v0_1;
(void)v0_10;
(void)v0_11;
(void)v0_12;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v0_7;
(void)v0_8;
(void)v0_9;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)v1_3;
(void)v1_4;
(void)a0;
(void)a1;
(void)a2;
v0 = a1 << 2;
v0_1 = a0 + v0;
a3 = *(s32 *)PS2_PTR(v0_1 + 240);
if (a3 != 0) {
v0_3 = *(s32 *)PS2_PTR(a3 + 28);
v1 = *(s32 *)PS2_PTR(v0_3 + 56);
if (v1 != 0) {
v0_2 = *(s32 *)PS2_PTR(a2 + 0);
*(s32 *)PS2_PTR(a2 + 0) = v0_2 + 4;
}
}
v0_2 = *(s32 *)PS2_PTR(a2 + 0);
t0 = v0_2 + 4;
v0_5 = *(s32 *)PS2_PTR(v0_2 + 0);
*(s32 *)PS2_PTR(a2 + 0) = t0;
a3_1 = *(s32 *)PS2_PTR(a3 + 20);
{ int c16 = (a3_1 < 0);
v1_1 = v0_5 + -1;
if (c16) goto L_002bb1a0; }
v0_6 = a3_1 < v0_5;
if (v0_6 != 0) v1_1 = a3_1;
L_002bb1a0:;
v0_7 = a1 << 2;
v1_2 = v1_1 << 2;
v0_8 = a0 + v0_7;
v1_3 = v1_2 + t0;
v0_9 = *(s32 *)PS2_PTR(v0_8 + 240);
{ int c25 = (v0_9 == 0);
a0_1 = *(s32 *)PS2_PTR(v1_3 + 0);
if (c25) goto L_002bb1cc; }
v0_10 = *(s32 *)PS2_PTR(v0_9 + 28);
v1_4 = *(s32 *)PS2_PTR(v0_10 + 32);
{ int c29 = (0 == 0);
v0_11 = v1_4 + a0_1;
if (c29) goto L_002bb1d0; }
L_002bb1cc:;
v0_11 = a0_1;
L_002bb1d0:;
*(s32 *)PS2_PTR(a2 + 0) = v0_11;
v0_12 = 0;
return v0_12;
}
