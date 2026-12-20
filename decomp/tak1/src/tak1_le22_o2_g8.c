#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ac64;

s32 func_00323D68(s32 a0, s32 a1) {
s32 a2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_4 = 0;
s32 v0_5 = 0;
s32 v0_6 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a2;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_4;
(void)v0_5;
(void)v0_6;
(void)v1;
(void)v1_1;
(void)a0;
(void)a1;
v0 = *(s32 *)PS2_PTR(a0 + 1680);
v0_1 = v0 & 0x1;
v1 = a0 + 1184;
if (v0_1 == 0) goto L_00323db0;
*(s32 *)PS2_PTR(a0 + 1696) = a1;
a2 = *(s32 *)PS2_PTR(a0 + 1688);
a1 = av1_g_0042ac64;
if (a2 < 0) goto L_00323da8;
v0_2 = *(s32 *)PS2_PTR(v1 + 8);
v0_3 = a2 < v0_2;
if (v0_3 == 0) goto L_00323da8;
v1_1 = *(s32 *)PS2_PTR(v1 + 84);
v0_5 = a2 * (144);
v0_6 = v0_5 + v1_1;
*(s32 *)PS2_PTR(v0_6 + 4) = a1;
L_00323da8:;
v0_1 = 1;
*(s32 *)PS2_PTR(a0 + 1684) = v0_1;
L_00323db0:;
return v0_1;
return 0;
}
