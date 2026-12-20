#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c28c8(s32);
extern s32 av1_g_00421f38;

void func_001B93C0(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v1 = 0;
(void)a0_1;
(void)s0;
(void)s1;
(void)v0;
(void)v0_1;
(void)v0_3;
(void)v0_4;
(void)v1;
(void)a0;
(void)a1;
v1 = av1_g_00421f38;
s0 = a0;
v0 = *(u8 *)PS2_PTR(v1 + 14609);
{ int c7 = (v0 != 0);
s1 = a1;
if (c7) goto L_001b9428; }
a0_1 = *(s32 *)PS2_PTR(s0 + 816);
{ int c10 = (a0_1 == 0);
if (c10) {  goto L_001b942c; } }
v0_1 = *(u8 *)PS2_PTR(a0_1 + 8);
{ int c13 = (v0_1 == 0);
if (c13) goto L_001b9410; }
{ int c15 = (s1 != 0);
if (c15) goto L_001b9410; }
v0 = av1_fn_001c28c8(a0_1);
a0_1 = *(s32 *)PS2_PTR(s0 + 816);
L_001b9410:;
{ int c20 = (s1 == 0);
v0_3 = 0;
if (c20) goto L_001b9420; }
v0_4 = *(s32 *)PS2_PTR(a0_1 + 4);
v0_3 = (u32)0 < (u32)v0_4;
L_001b9420:;
*(s8 *)PS2_PTR(a0_1 + 8) = v0_3;
*(s8 *)PS2_PTR(a0_1 + 9) = v0_3;
L_001b9428:;
L_001b942c:;
return;
}
