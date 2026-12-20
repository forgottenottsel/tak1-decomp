#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380e38(s32, s32, s32);

void func_002752E8(s32 a0, s32 a1, s32 a2) {
typedef struct OPENTAK_MAY_ALIAS { s32 w[3]; } blk12_4;
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
s32 v1 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
(void)s0;
(void)s1;
(void)v0;
(void)v1;
(void)f0;
(void)f1;
(void)a0;
(void)a1;
(void)a2;
s0 = a2;
s1 = a1;
a0 = s0;
a1 = 0;
a2 = 64;
v0 = av1_fn_00380e38(a0, a1, a2);
v1 = *(u8 *)PS2_PTR(s1 + 0);
if (v1 == 0) { v0 = *(u8 *)PS2_PTR(s1 + 1); goto L_0027532c; }
v0 = *(s32 *)PS2_PTR(s0 + 0);
v0 = v0 | 0x1;
*(s32 *)PS2_PTR(s0 + 0) = v0;
v0 = *(u8 *)PS2_PTR(s1 + 1);
L_0027532c:;
if (v0 == 0) { v0 = *(s32 *)PS2_PTR(s0 + 0); goto L_0027533c; }
v0 = *(s32 *)PS2_PTR(s0 + 0);
v0 = v0 | 0x4;
if (0 == 0) goto L_00275340;
L_0027533c:;
v0 = v0 | 0x2;
L_00275340:;
*(s32 *)PS2_PTR(s0 + 0) = v0;
*(blk12_4 *)PS2_PTR(s0 + 4) = *(blk12_4 *)PS2_PTR(s1 + 4);
{
f32 *q;
*(f32 *)PS2_PTR(s0 + 16) = *(f32 *)PS2_PTR(s1 + 28);
*(f32 *)PS2_PTR(s0 + 20) = *(f32 *)PS2_PTR(s1 + 32);
q = (f32 *)PS2_PTR(s1 + 16);
*(f32 *)PS2_PTR(s0 + 24) = q[0];
*(f32 *)PS2_PTR(s0 + 28) = q[1];
*(f32 *)PS2_PTR(s0 + 32) = q[2];
}
return;
}
