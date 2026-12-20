#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002bdfe0(s32, s32, f32);
extern s32 av1_fn_002be098(void);

void func_0015F698(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
(void)a0_1;
(void)a1_1;
(void)s0;
(void)s1;
(void)v0;
(void)f0;
(void)f12;
(void)a0;
(void)a1;
s0 = a0;
s1 = a1;
v0 = av1_fn_002be098();
f0 = *(f32 *)PS2_PTR(v0 + 668);
a0_1 = s0;
f12 = *(f32 *)PS2_PTR(v0 + 664);
f12 = f12 / f0;
a1_1 = s1;
v0 = av1_fn_002bdfe0(a0_1, a1_1, f12);
return;
}
