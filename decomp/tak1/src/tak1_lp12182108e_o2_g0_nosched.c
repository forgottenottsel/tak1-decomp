#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(s32, s32, s32, s32, s32, s32);

void func_001DC488(s32 a0) {
s32 a0_1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 s0 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 v0 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
f32 f0 = 0.0f;
(void)a0_1;
(void)a1;
(void)a2;
(void)a3;
(void)s0;
(void)t0;
(void)t1;
(void)v0;
(void)v1;
(void)v1_1;
(void)f0;
(void)a0;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 156);
v1 = *(u8 *)PS2_PTR(v0 + 4076);
{ int c6 = (v1 == 0);
a1 = 768;
if (c6) goto L_001dc4d4; }
a0_1 = *(s32 *)PS2_PTR(s0 + 0);
a2 = 0;
a3 = 0;
t0 = 0;
t1 = 1;
v0 = av1_fn_001c19a0(a0_1, a1, a2, a3, t0, t1);
v1_1 = *(s32 *)PS2_PTR(s0 + 156);
f0 = *(f32 *)PS2_PTR(v1_1 + 756);
*(f32 *)PS2_PTR(s0 + 232) = f0;
*(f32 *)PS2_PTR(s0 + 224) = f0;
*(f32 *)PS2_PTR(s0 + 228) = f0;
L_001dc4d4:;
return;
}
