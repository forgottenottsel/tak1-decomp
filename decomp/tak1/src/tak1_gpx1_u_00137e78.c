#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001238f8(s32, s32);
extern s32 av1_fn_00136e80(s32, s32);
extern s32 av1_fn_00137fd8(s32, s32);
extern s32 av1_fn_00250410(s32);
extern s32 av1_fn_00274de8(s32, s32);
extern s32 av1_fn_002a0158(void);
extern s32 av1_fn_002a0980(void);
extern s32 av1_fn_002ae118(s32);
extern s32 av1_fn_002b0990(s32);
extern s32 av1_fn_002b09e8(s32);
extern u8 av1_g_00421a58[];
extern u8 av1_g_00421bf0[];
extern s32 av1_g_00421628;

void func_00137E78(s32 a0, s32 a1, s32 a2) {
s32 a0_1 = 0;
s32 a0_10 = 0;
s32 a0_11 = 0;
s32 a0_12 = 0;
s32 a0_13 = 0;
s32 a0_14 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a0_4 = 0;
s32 a0_5 = 0;
s32 a0_6 = 0;
s32 a0_7 = 0;
s32 a0_8 = 0;
s32 a0_9 = 0;
s32 a1_1 = 0;
s32 a1_2 = 0;
s32 a1_3 = 0;
s32 a1_4 = 0;
s32 a1_5 = 0;
s32 a1_6 = 0;
s32 at = 0;
s32 s0 = 0;
s32 s0_1 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_11 = 0;
s32 v0_14 = 0;
s32 v0_16 = 0;
s32 v0_18 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v0_7 = 0;
s32 v0_8 = 0;
s32 v0_9 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
(void)a0_1;
(void)a0_10;
(void)a0_11;
(void)a0_12;
(void)a0_13;
(void)a0_14;
(void)a0_2;
(void)a0_3;
(void)a0_4;
(void)a0_5;
(void)a0_6;
(void)a0_7;
(void)a0_8;
(void)a0_9;
(void)a1_1;
(void)a1_2;
(void)a1_3;
(void)a1_4;
(void)a1_5;
(void)a1_6;
(void)at;
(void)s0;
(void)s0_1;
(void)s1;
(void)v0;
(void)v0_1;
(void)v0_11;
(void)v0_14;
(void)v0_16;
(void)v0_18;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v0_7;
(void)v0_8;
(void)v0_9;
(void)v1;
(void)f0;
(void)a0;
(void)a1;
(void)a2;
v0 = (s32)0x40000U;
v0_1 = v0 | 0x29;
s1 = a0;
{ int c6 = (a1 == v0_1);
if (c6) goto L_00137f54; }
v0_2 = (u32)v0_1 < (u32)a1;
{ int c9 = (v0_2 != 0);
v0_3 = (s32)0x40000U;
if (c9) goto L_00137eb8; }
v0_3 = v0_3 | 0x5;
{ int c12 = (a1 == v0_3);
if (c12) goto L_00137f40; }
{ int c14 = (0 == 0);
if (c14) goto L_00137fc8; }
L_00137eb8:;
v0_4 = v0_3 | 0x45;
{ int c17 = (a1 == v0_4);
v0_5 = (s32)0xc0000U;
if (c17) goto L_00137f34; }
v0_6 = v0_5 | 0x44;
{ int c20 = (a1 != v0_6);
if (c20) goto L_00137fc4; }
v0_7 = *(s32 *)PS2_PTR(s1 + 540);
a0_1 = 12;
v1 = *(s32 *)PS2_PTR(v0_7 + 4);
if (v1 != a0_1) { a0_2 = s1; goto L_00137f24; }
a0_3 = av1_g_00421628;
a1_1 = (s32)0x420000U;
a1_2 = PS2_ADDR(av1_g_00421a58);
a0_4 = a0_3 + 260;
v0_8 = av1_fn_001238f8(a0_4, a1_2);
a0_5 = av1_g_00421628;
a1_3 = (s32)0x420000U;
s0 = v0_8;
a1_4 = PS2_ADDR(av1_g_00421bf0);
a0_6 = a0_5 + 260;
v0_9 = av1_fn_001238f8(a0_6, a1_4);
if (s0 == 0) { a0_2 = s1; goto L_00137f24; }
{ int c40 = (v0_9 == 0);
if (c40) goto L_00137fc4; }
a0_2 = s1;
L_00137f24:;
a1_5 = 1;
v0 = av1_fn_00136e80(a0_2, a1_5);
{ int c45 = (0 == 0);
if (c45) goto L_00137fc4; }
L_00137f34:;
v0_11 = 1;
{ int c48 = (0 == 0);
*(s8 *)PS2_PTR(s1 + 40) = v0_11;
if (c48) goto L_00137fc0; }
L_00137f40:;
a0 = s1;
a1 = a2;
v0 = av1_fn_00137fd8(a0, a1);
{ int c53 = (0 == 0);
if (c53) goto L_00137fc4; }
L_00137f54:;
v0 = av1_fn_002a0158();
a0_7 = *(s32 *)PS2_PTR(s1 + 6608);
v0_14 = 624;
a1_6 = 1;
a0_8 = a0_7 * v0_14;
a0_9 = a0_8 + 5360;
a0_10 = s1 + a0_9;
v0 = av1_fn_00274de8(a0_10, a1_6);
a0_11 = *(s32 *)PS2_PTR(s1 + 576);
v0_16 = av1_fn_002ae118(a0_11);
a0_12 = v0_16 + 16;
v0 = av1_fn_00250410(a0_12);
v0_18 = av1_fn_002a0980();
s0_1 = v0_18;
{ int c71 = (s0_1 == 0);
if (c71) goto L_00137fb0; }
a0_13 = *(s32 *)PS2_PTR(s1 + 6616);
v0 = av1_fn_002b09e8(a0_13);
*(s32 *)PS2_PTR(s1 + 6616) = s0_1;
a0_14 = s0_1;
v0 = av1_fn_002b0990(a0_14);
L_00137fb0:;
at = (s32)0x41700000U;
f0 = 15.0f;
*(f32 *)PS2_PTR(s1 + 6852) = f0;
L_00137fc0:;
L_00137fc4:;
L_00137fc8:;
return;
}
