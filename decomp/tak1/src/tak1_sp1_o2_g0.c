#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380e38(s32, s32, s32);

s32 func_00123278(s32 a0) {
s32 a0_1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 v0 = 0;
(void)a0_1;
(void)a1;
(void)a2;
(void)v0;
(void)a0;
v0 = a0;
a1 = 0;
a0_1 = v0 + 12;
a2 = 20480;
*(s32 *)PS2_PTR(v0 + 0) = 0;
*(s32 *)PS2_PTR(v0 + 4) = 0;
*(s32 *)PS2_PTR(v0 + 8) = 0;
v0 = av1_fn_00380e38(a0_1, a1, a2);
return v0;
return 0;
}
