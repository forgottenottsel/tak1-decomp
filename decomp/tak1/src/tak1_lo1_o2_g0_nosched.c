#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32);

s32 func_00258208(s32 a0, s32 a1) {
s32 a2 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a2;
(void)s0;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
s0 = a0;
*(s32 *)PS2_PTR(s0 + 12) = a1;
a0 = 184;
v0 = av1_fn_0021d158(a0);
v1 = v0;
*(s32 *)PS2_PTR(s0 + 20) = v1;
v0 = 0;
if (v1 == 0) goto L_00258288;
v0 = *(s32 *)PS2_PTR(s0 + 12);
a1 = 0;
*(s8 *)PS2_PTR(v1 + 140) = 0;
a2 = -1;
*(s32 *)PS2_PTR(v1 + 4) = v0;
*(s32 *)PS2_PTR(v1 + 104) = 0;
*(s32 *)PS2_PTR(v1 + 24) = 0;
*(s32 *)PS2_PTR(v1 + 28) = 0;
*(s32 *)PS2_PTR(v1 + 8) = 0;
*(s32 *)PS2_PTR(v1 + 32) = 0;
*(s32 *)PS2_PTR(v1 + 68) = 0;
*(s32 *)PS2_PTR(v1 + 44) = 0;
do {
v0 = *(s32 *)PS2_PTR(s0 + 20);
v1 = a1 << 1;
a1 = a1 + 1;
v0 = v0 + v1;
a0 = a1 < 8;
*(s16 *)PS2_PTR(v0 + 108) = a2;
} while (a0 != 0);
v0 = 1;
L_00258288:;
return v0;
return 0;
}
