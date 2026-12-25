#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a2980(void);
extern void av1_fn_002b5280(s32, s32);
extern u8 av1_g_00441550[];

void func_002B44F0(s32 a0) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_10 = 0;
s32 v0_11 = 0;
s32 v0_12 = 0;
s32 v0_14 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v0_7 = 0;
s32 v0_8 = 0;
s32 v0_9 = 0;
s32 v1 = 0;
(void)a0_1;
(void)a1_1;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)v0;
(void)v0_1;
(void)v0_10;
(void)v0_11;
(void)v0_12;
(void)v0_14;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v0_7;
(void)v0_8;
(void)v0_9;
(void)v1;
(void)a0;
s3 = a0;
s4 = -1;
{ int c9 = (s3 == 0);
if (c9) goto L_002b4534; }
v0 = av1_fn_002a2980();
s4 = v0;
if (s4 == 3) goto L_002b45e4;
L_002b4534:;
v0_2 = (s32)0x440000U;
v0_3 = PS2_ADDR(av1_g_00441550);
v1 = *(s32 *)PS2_PTR(v0_3 + 40);
s2 = *(s32 *)PS2_PTR(v1 + 0);
s5 = v0_3;
if (s2 == 0) goto L_002b45e0;
s0 = s2;
do {
s2 = *(s32 *)PS2_PTR(s2 + 4);
if (s3 == 0) goto L_002b4564;
v0_4 = *(s32 *)PS2_PTR(s0 + 12);
{ int c27 = (v0_4 != s4);
if (c27) goto L_002b45d8; }
L_002b4564:;
s1 = *(s32 *)PS2_PTR(s5 + 40);
v0_5 = *(s32 *)PS2_PTR(s1 + 0);
{ int c31 = (v0_5 != s0);
if (c31) { v1 = *(s32 *)PS2_PTR(s0 + 0); goto L_002b4580; } }
v0_6 = *(s32 *)PS2_PTR(s0 + 4);
*(s32 *)PS2_PTR(s1 + 0) = v0_6;
if (0 == 0) goto L_002b4588;
L_002b4580:;
v0_7 = *(s32 *)PS2_PTR(s0 + 4);
*(s32 *)PS2_PTR(v1 + 4) = v0_7;
L_002b4588:;
v0_8 = *(s32 *)PS2_PTR(s1 + 4);
{ int c39 = (v0_8 != s0);
if (c39) { v1 = *(s32 *)PS2_PTR(s0 + 4); goto L_002b45a0; } }
v0_9 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(s1 + 4) = v0_9;
if (0 == 0) goto L_002b45a8;
L_002b45a0:;
v0_10 = *(s32 *)PS2_PTR(s0 + 0);
*(s32 *)PS2_PTR(v1 + 0) = v0_10;
L_002b45a8:;
*(s32 *)PS2_PTR(s0 + 0) = 0;
*(s32 *)PS2_PTR(s0 + 4) = 0;
v0_11 = *(s32 *)PS2_PTR(s1 + 12);
v0_12 = v0_11 + -1;
*(s32 *)PS2_PTR(s1 + 12) = v0_12;
if (s0 == 0) goto L_002b45d8;
a0_1 = s0;
a1_1 = 2;
av1_fn_002b5280(a0_1, a1_1);
v0_14 = *(s32 *)PS2_PTR(s1 + 16);
*(s32 *)PS2_PTR(s0 + 0) = v0_14;
*(s32 *)PS2_PTR(s1 + 16) = s0;
L_002b45d8:;
s0 = s2;
} while (s2 != 0);
L_002b45e0:;
L_002b45e4:;
return;
}
