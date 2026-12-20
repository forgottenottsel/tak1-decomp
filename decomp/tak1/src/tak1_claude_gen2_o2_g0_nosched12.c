#include "ps2_vu0_mmi.h"

s32 func_00302C28(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
(void)v0;
(void)v1;
(void)a1;
a1 = *(s32 *)PS2_PTR(a0 + 200);
v1 = (s32)0x430000U;
v1 = *(s32 *)PS2_PTR(v1 + -21172);
v0 = *(s32 *)PS2_PTR(a1 + 384);
v1 = ~(0 | v1);
a0 = (s32)0x430000U;
a0 = *(s32 *)PS2_PTR(a0 + -21176);
v0 = v0 & v1;
v0 = v0 | a0;
*(s32 *)PS2_PTR(a1 + 384) = v0;
return v0;
}
s32 func_00302C58(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
(void)v0;
(void)v1;
(void)a1;
a1 = *(s32 *)PS2_PTR(a0 + 200);
v1 = (s32)0x430000U;
v1 = *(s32 *)PS2_PTR(v1 + -21176);
v0 = *(s32 *)PS2_PTR(a1 + 384);
v1 = ~(0 | v1);
a0 = (s32)0x430000U;
a0 = *(s32 *)PS2_PTR(a0 + -21172);
v0 = v0 & v1;
v0 = v0 | a0;
*(s32 *)PS2_PTR(a1 + 384) = v0;
return v0;
}
void func_00377A48(s32 a0, s32 a1, s32 a2) {
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f2 = 0.0f;
f32 f3 = 0.0f;
(void)f0;
(void)f1;
(void)f2;
(void)f3;
f3 = *(f32 *)PS2_PTR(a2 + 8);
f1 = *(f32 *)PS2_PTR(a1 + 8);
f2 = *(f32 *)PS2_PTR(a1 + 4);
f0 = *(f32 *)PS2_PTR(a2 + 4);
f2 = f2 * f3;
f0 = f0 * f1;
f2 = f2 - f0;
*(f32 *)PS2_PTR(a0 + 0) = f2;
f3 = *(f32 *)PS2_PTR(a1 + 8);
f2 = *(f32 *)PS2_PTR(a2 + 8);
f1 = *(f32 *)PS2_PTR(a2 + 0);
f0 = *(f32 *)PS2_PTR(a1 + 0);
f1 = f1 * f3;
f0 = f0 * f2;
f1 = f1 - f0;
*(f32 *)PS2_PTR(a0 + 4) = f1;
f2 = *(f32 *)PS2_PTR(a2 + 0);
f1 = *(f32 *)PS2_PTR(a1 + 4);
f0 = *(f32 *)PS2_PTR(a1 + 0);
f3 = *(f32 *)PS2_PTR(a2 + 4);
f2 = f2 * f1;
*(s32 *)PS2_PTR(a0 + 12) = 0;
f0 = f0 * f3;
f0 = f0 - f2;
*(f32 *)PS2_PTR(a0 + 8) = f0;
return;
}
