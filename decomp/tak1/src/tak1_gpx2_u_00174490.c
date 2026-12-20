#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void);
extern s32 av1_fn_0013dc50(s32, s32);
extern s32 av1_fn_0034df28(s32, f32);
extern u8 av1_g_0042b988[];
extern s32 av1_g_00421f38;

s32 func_00174490(void) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a1_1 = 0;
s32 at = 0;
s32 v0 = 0;
s32 v0_2 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f12 = 0.0f;
int fcc = 0;
(void)fcc;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a1_1;
(void)at;
(void)v0;
(void)v0_2;
(void)f0;
(void)f1;
(void)f12;
f0 = av1_fn_002be0f8();
at = (s32)0x40700000U;
f1 = 3.75f;
if ((f1 < f0)) { fcc = f1 < f0; f0 = f1; goto L_001744bc; }
L_001744bc:;
a0_1 = (s32)0x430000U;
a0_2 = *(s32 *)PS2_PTR(PS2_ADDR(av1_g_0042b988));
f12 = f0;
v0 = av1_fn_0034df28(a0_2, f12);
a0_3 = av1_g_00421f38;
a1_1 = 0;
v0_2 = av1_fn_0013dc50(a0_3, a1_1);
return v0_2;
return 0;
}
