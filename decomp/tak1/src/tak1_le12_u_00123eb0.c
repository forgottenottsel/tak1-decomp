#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00123e90(s32);
extern s32 av1_fn_00380c84(s32, s32, s32);

void func_00123EB0(s32 a0, s32 a1, s32 a2) {
typedef struct { u8 b[4]; } blk4_1;
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 a2_1 = 0;
s32 a2_2 = 0;
s32 a2_3 = 0;
s32 s0 = 0;
s32 v0 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)a2_1;
(void)a2_2;
(void)a2_3;
(void)s0;
(void)v0;
(void)a0;
(void)a1;
(void)a2;
{ int c3 = (a2 == 0);
s0 = a0;
if (c3) goto L_00123ef0; }
*(blk4_1 *)PS2_PTR(a1 + 0) = *(blk4_1 *)PS2_PTR(s0 + 8);
a0_1 = a1 + 4;
a2_1 = *(s32 *)PS2_PTR(s0 + 8);
a1 = s0 + 12;
a2_2 = a2_1 << 6;
v0 = av1_fn_00380c84(a0_1, a1, a2_2);
{ int c14 = (0 == 0);
if (c14) goto L_00123f14; }
L_00123ef0:;
*(blk4_1 *)PS2_PTR(s0 + 8) = *(blk4_1 *)PS2_PTR(a1 + 0);
a1 = a1 + 4;
a0_2 = s0 + 12;
a2_3 = *(s32 *)PS2_PTR(s0 + 8);
a2_2 = a2_3 << 6;
v0 = av1_fn_00380c84(a0_2, a1, a2_2);
L_00123f14:;
a0_3 = s0;
v0 = av1_fn_00123e90(a0_3);
return;
}
