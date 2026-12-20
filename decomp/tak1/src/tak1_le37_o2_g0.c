#include "ps2_vu0_mmi.h"

s32 func_00376918(s32 a0) {
s32 a0_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
u8 v1_1 = 0;
(void)a0_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)v1_1;
(void)a0;
v0 = a0 & 0xff;
v1 = (s32)((u32)v0 >> 4);
a0_1 = 6;
v1_1 = v1 * a0_1;
v0_1 = v0 - v1_1;
v0_2 = v0_1 & 0xff;
return v0_2;
return 0;
}
