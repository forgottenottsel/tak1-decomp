#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0033f838(s32, s32, s32, s32, s32, s32);

s32 func_001DD8A8(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)a0_1;
(void)a0_2;
(void)a1;
(void)a2;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)a0;
v0 = 1;
a1 = PS2_ADDR(stk);
v1 = *(s32 *)PS2_PTR(a0 + 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = v0;
a2 = *(s32 *)PS2_PTR(v1 + 1008);
v0_1 = *(s32 *)PS2_PTR(a2 + 4);
a0_1 = *(s16 *)PS2_PTR(v0_1 + 8);
v1 = *(s32 *)PS2_PTR(v0_1 + 12);
a0_2 = a2 + a0_1;
v0_2 = PS2_CALLFN(s32, (s32, s32, s32), v1)(a0_2, a1, a2);
return v0_2;
return 0;
}
void func_0033C520(s32 a0, s32 a1, s32 a2, s32 a3) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 a2_2 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 t0_1 = 0;
s32 t1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v1 = 0;
(void)a0_1;
(void)a0_2;
(void)a1_1;
(void)a2_1;
(void)a2_2;
(void)s0;
(void)s1;
(void)t0_1;
(void)t1_1;
(void)v0;
(void)v0_1;
(void)v1;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
s0 = a3;
s1 = a2;
a2_1 = *(s32 *)PS2_PTR(a0 + 416);
v1 = *(s16 *)PS2_PTR(a2_1 + 1168);
v0 = *(s32 *)PS2_PTR(a2_1 + 1172);
a0_1 = a0 + v1;
v0_1 = PS2_CALLFN(s32, (s32, s32, s32), v0)(a0_1, a1, a2_1);
{ int c11 = (v0_1 == 0);
a0_2 = v0_1 + 544;
if (c11) goto L_0033c56c; }
a1_1 = s1;
a2_2 = s0;
a3 = 0;
t0_1 = 1;
t1_1 = 1;
v0 = av1_fn_0033f838(a0_2, a1_1, a2_2, a3, t0_1, t1_1);
L_0033c56c:;
return;
}
