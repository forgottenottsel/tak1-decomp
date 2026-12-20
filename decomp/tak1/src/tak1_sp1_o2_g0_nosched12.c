#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00206bd0(s32);

void func_00206BD8(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
s32 v1_2 = 0;
s32 v1_3 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v1;
(void)v1_1;
(void)v1_2;
(void)v1_3;
(void)a0;
(void)a1;
(void)a2;
{ int c3 = (a2 == 0);
s0 = a0;
if (c3) goto L_00206c08; }
v1 = *(u8 *)PS2_PTR(s0 + 220);
v0 = *(u8 *)PS2_PTR(a1 + 0);
v1_1 = v1 & 0x1;
v0_1 = v0 & 0xfe;
v0_2 = v0_1 | v1_1;
{ int c10 = (0 == 0);
*(s8 *)PS2_PTR(a1 + 0) = v0_2;
if (c10) goto L_00206c38; }
L_00206c08:;
v1_2 = *(u8 *)PS2_PTR(a1 + 0);
a0_1 = -2;
v0_3 = *(s32 *)PS2_PTR(s0 + 220);
v1_3 = v1_2 & 0x1;
a1 = *(s32 *)PS2_PTR(s0 + 4);
v0_4 = v0_3 & a0_1;
v0_5 = v0_4 | v1_3;
*(s32 *)PS2_PTR(s0 + 220) = v0_5;
a0_2 = *(s16 *)PS2_PTR(a1 + 48);
v0_6 = *(s32 *)PS2_PTR(a1 + 52);
a0_3 = s0 + a0_2;
v0 = PS2_CALLFN(s32, (s32, s32), v0_6)(a0_3, a1);
L_00206c38:;
a0_4 = s0;
v0 = av1_fn_00206bd0(a0_4);
return;
}
