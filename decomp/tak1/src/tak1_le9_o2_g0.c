#include "ps2_vu0_mmi.h"

s32 func_001C2BB0(s32 a0, s32 a1) {
s32 a2 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a2;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
*(s32 *)PS2_PTR(a0 + 0) = a1;
a2 = 10;
*(s32 *)PS2_PTR(a0 + 4) = 0;
v1 = a0 + 132;
v0 = a0 + 16;
a1 = 9;
L_001c2bc8:;
*(s8 *)PS2_PTR(v0 + -8) = 0;
a1 = a1 + -1;
*(s32 *)PS2_PTR(v0 + -4) = 0;
*(s32 *)PS2_PTR(v0 + 0) = 0;
*(s32 *)PS2_PTR(v1 + 0) = a2;
v0 = v0 + 12;
{ int c12 = (a1 >= 0);
v1 = v1 + 4;
if (c12) goto L_001c2bc8; }
*(s32 *)PS2_PTR(a0 + 128) = 0;
v0 = a0;
return v0;
return 0;
}
