#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d2b8(s32);
extern s32 av1_fn_002be150(s32, s32, s32);
extern s32 av1_fn_0032bad0(s32, s32);

void func_00304878(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 s1 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)v0;
(void)v1;
(void)a2;
(void)s0;
(void)s1;
a2 = PS2_ADDR(stk);
s0 = a0;
v0 = av1_fn_002be150(a0, a1, a2);
s1 = v0;
a0 = *(s32 *)PS2_PTR(s0 + 200);
a1 = s1;
v0 = av1_fn_0032bad0(a0, a1);
v1 = *(u8 *)PS2_PTR(PS2_ADDR(stk + 0));
{ int c12 = (v1 == 0);
if (c12) goto L_003048bc; }
a0 = s1;
v0 = av1_fn_0021d2b8(a0);
L_003048bc:;
return;
}
