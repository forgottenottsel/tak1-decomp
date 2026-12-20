#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001a3d18(s32);
extern s32 av1_fn_001a4cf0(s32);
extern s32 av1_fn_001c8f28(s32, s32, s32);
extern s32 av1_fn_001f9218(s32, s32, s32);
extern s32 av1_fn_0021d158(s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_002bdf98(s32, s32, s32);
extern s32 av1_fn_002bf9a0(s32, f32);
extern s32 av1_fn_002c0900(s32, s32, s32);
extern s32 av1_fn_002eea88(s32, s32);
extern s32 av1_fn_002eeab8(s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern s32 av1_fn_0038b890(s32, s32);

void func_0017EB90(s32 a0, s32 a1) {
s32 v0 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
(void)v0;
(void)a2;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
s2 = a0;
s3 = a1;
a0 = 20;
s1 = 8;
v0 = av1_fn_0021d158(a0);
s0 = v0;
a0 = 32;
v0 = av1_fn_0021d208(a0);
*(s32 *)PS2_PTR(s0 + 0) = v0;
a0 = s2;
*(s32 *)PS2_PTR(s0 + 12) = s1;
a1 = s3;
a2 = s0;
*(s32 *)PS2_PTR(s0 + 8) = s1;
*(s32 *)PS2_PTR(s0 + 4) = 0;
*(s8 *)PS2_PTR(s0 + 16) = 0;
*(s8 *)PS2_PTR(s0 + 17) = 0;
v0 = av1_fn_002bdf98(a0, a1, a2);
return;
}
