#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0023e978(s32, s32);
extern s32 av1_fn_00364420(s32, s32);

void func_002DE790(s32 a0) {
s32 a0_1 = 0;
s32 a0_10 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a0_6 = 0;
s32 a0_7 = 0;
s32 a0_8 = 0;
s32 a0_9 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v0_7 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
(void)a0_1;
(void)a0_10;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a0_6;
(void)a0_7;
(void)a0_8;
(void)a0_9;
(void)a1;
(void)a1_1;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v0_7;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)a0;
s0 = *(s32 *)PS2_PTR(a0 + 184);
{ int c4 = (s0 == 0);
if (c4) {  goto L_002de824; } }
v1 = *(s32 *)PS2_PTR(s0 + 0);
a0_1 = *(s16 *)PS2_PTR(v1 + 136);
v0_1 = *(s32 *)PS2_PTR(v1 + 140);
a0_2 = s0 + a0_1;
v0_2 = PS2_CALLFN(s32, (s32), v0_1)(a0_2);
{ int c11 = (v0_2 == 0);
v1_1 = *(s32 *)PS2_PTR(s0 + 0);
if (c11) goto L_002de7e8; }
a0_3 = *(s16 *)PS2_PTR(v1_1 + 136);
v0_3 = *(s32 *)PS2_PTR(v1_1 + 140);
a0_4 = s0 + a0_3;
v0_4 = PS2_CALLFN(s32, (s32), v0_3)(a0_4);
a0_5 = v0_4;
a1 = 1;
v0 = av1_fn_00364420(a0_5, a1);
{ int c20 = (0 == 0);
if (c20) goto L_002de824; }
L_002de7e8:;
a0_6 = *(s16 *)PS2_PTR(v1_1 + 120);
v0_5 = *(s32 *)PS2_PTR(v1_1 + 124);
a0_7 = s0 + a0_6;
v0 = PS2_CALLFN(s32, (s32), v0_5)(a0_7);
{ int c26 = (v0 == 0);
if (c26) {  goto L_002de824; } }
v1_2 = *(s32 *)PS2_PTR(s0 + 0);
a0_8 = *(s16 *)PS2_PTR(v1_2 + 120);
v0_6 = *(s32 *)PS2_PTR(v1_2 + 124);
a0_9 = s0 + a0_8;
v0_7 = PS2_CALLFN(s32, (s32), v0_6)(a0_9);
a0_10 = v0_7;
a1_1 = 0;
v0 = av1_fn_0023e978(a0_10, a1_1);
L_002de824:;
return;
}
