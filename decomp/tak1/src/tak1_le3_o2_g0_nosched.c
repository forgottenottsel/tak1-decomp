#include "ps2_vu0_mmi.h"

s32 func_0036F9F8(s32 a0, s32 a1, s32 a2, s32 a3) {
s32 a1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
(void)a1_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)v1_1;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
v0 = *(s32 *)PS2_PTR(a0 + 64);
a1_1 = a1 << 3;
v1 = v0 + 12;
v0_1 = v0 + a1_1;
v1_1 = v1 + a1_1;
*(s32 *)PS2_PTR(v0_1 + 16) = a3;
v0_2 = *(s32 *)PS2_PTR(v1_1 + 0);
*(s32 *)PS2_PTR(v1_1 + 0) = a2;
return v0_2;
return 0;
}
