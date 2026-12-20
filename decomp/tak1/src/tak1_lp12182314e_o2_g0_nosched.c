#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001e5fb0(s32);
extern s32 av1_fn_001e71c8(s32);
extern u8 av1_g_00420b08[];

void func_00108088(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
(void)v0;
(void)v1;
(void)f0;
(void)a0;
(void)a1;
v0 = (s32)0x420000U;
v1 = -1;
f0 = *(f32 *)PS2_PTR(PS2_ADDR(av1_g_00420b08));
*(s32 *)PS2_PTR(a0 + 16) = v1;
*(f32 *)PS2_PTR(a0 + 224) = f0;
*(s32 *)PS2_PTR(a0 + 32) = 0;
*(s32 *)PS2_PTR(a0 + 4) = 0;
*(s32 *)PS2_PTR(a0 + 24) = 0;
*(s32 *)PS2_PTR(a0 + 12) = v1;
*(s32 *)PS2_PTR(a0 + 20) = 0;
*(s32 *)PS2_PTR(a0 + 28) = 0;
if (a1 != 0) goto L_001080c8;
v1 = *(s32 *)PS2_PTR(a0 + 228);
v0 = v1 & 0x80;
if (v0 != 0) { v0 = v1 & 0x180; goto L_001080d4; }
v0 = v1 & 0x180;
L_001080c8:;
*(s32 *)PS2_PTR(a0 + 228) = 0;
*(s32 *)PS2_PTR(a0 + 452) = 0;
return;
L_001080d4:;
*(s32 *)PS2_PTR(a0 + 228) = v0;
return;
}
void func_00205090(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 at = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v0_5 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
(void)a0_1;
(void)a0_2;
(void)at;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)v0_5;
(void)v1;
(void)v1_1;
(void)f0;
(void)f1;
(void)a0;
s0 = a0;
v1 = *(s32 *)PS2_PTR(s0 + 0);
v0 = *(s32 *)PS2_PTR(v1 + 660);
v0_1 = v0 < 3;
v0_2 = v0_1 ^ 0x1;
if (v0_2 == 0) { v0_3 = *(u8 *)PS2_PTR(s0 + 452); goto L_002050c4; }
a0_1 = *(s32 *)PS2_PTR(s0 + 156);
v0 = av1_fn_001e5fb0(a0_1);
v0_3 = *(u8 *)PS2_PTR(s0 + 452);
L_002050c4:;
if (v0_3 == 0) {  goto L_00205104; }
v0_5 = *(s32 *)PS2_PTR(s0 + 156);
f0 = *(f32 *)PS2_PTR(s0 + 288);
at = (s32)0x3f800000U;
f1 = 1.0f;
*(f32 *)PS2_PTR(v0_5 + 4044) = f0;
*(f32 *)PS2_PTR(v0_5 + 4040) = f1;
*(s32 *)PS2_PTR(v0_5 + 4036) = 0;
*(s32 *)PS2_PTR(v0_5 + 4048) = 0;
v1_1 = *(s32 *)PS2_PTR(s0 + 156);
*(s32 *)PS2_PTR(v1_1 + 4056) = 0;
*(s32 *)PS2_PTR(v1_1 + 4052) = 0;
a0_2 = *(s32 *)PS2_PTR(s0 + 156);
v0 = av1_fn_001e71c8(a0_2);
L_00205104:;
return;
}
