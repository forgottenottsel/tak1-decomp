#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003376c0(void);
extern s32 av1_g_00428ae8;
extern s32 av1_g_0042b8e8;
extern u8 av1_g_00417a20[];
extern u8 av1_g_00436f30[];

s32 func_00257D70(s32 a0) {
s32 a0_1 = 0;
s32 a1 = 0;
s32 a1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
(void)a0_1;
(void)a1;
(void)a1_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)a0;
v1 = PS2_ADDR(&av1_g_00428ae8);
a1 = a0 << 2;
v0 = 192;
a1_1 = a1 + v1;
a0_1 = a0 * v0;
v1_1 = (s32)0x430000U;
v0_1 = *(s32 *)PS2_PTR(a1_1 + 0);
v1_2 = PS2_ADDR(av1_g_00436f30);
v0_2 = v0_1 << 6;
v0_3 = v0_2 + v1_2;
v0_4 = a0_1 + v0_3;
return v0_4;
return 0;
}
s32 func_00338B38(s32 a0) {
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)a0;
v0 = (s32)0x410000U;
v0_1 = PS2_ADDR(av1_g_00417a20);
v1 = av1_g_0042b8e8;
{ int c5 = (v1 != a0);
*(s32 *)PS2_PTR(a0 + 16) = v0_1;
if (c5) goto L_00338b58; }
av1_g_0042b8e8 = 0;
L_00338b58:;
v0_2 = av1_fn_003376c0();
return v0_2;
return 0;
}
