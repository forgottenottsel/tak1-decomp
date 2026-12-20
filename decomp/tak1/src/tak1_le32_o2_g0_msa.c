#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022d0d0(s32, s32, s32);
extern s32 av1_fn_0022f660(s32);
extern s32 av1_fn_00286768(s32);
extern u8 av1_g_004285bc[];

s32 func_0022AD68(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 a2_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
int c3 = 0;
int c14 = 0;
ps2_u128 stk_[32];
(void)c3;
(void)c14;
(void)a0_1;
(void)a2_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)a0;
(void)a1;
v0 = (s32)0x430000U;
if (!(((*(s32 *)PS2_PTR(PS2_ADDR(av1_g_004285bc))) == 0))) {
a0 = a1;
v0_2 = av1_fn_0022f660(a0);
{ int c7 = (0 == 0);
if (c7) goto L_0022adbc; }
}
{ int c10 = ((*(s8 *)PS2_PTR(a1 + 0)) == 0);
if (c10) { a1 = *(s32 *)PS2_PTR(a0 + 16); goto L_0022ada8; } }
a2_1 = PS2_ADDR(((u8 *)stk_));
v0 = av1_fn_0022d0d0(a0, a1, a2_1);
if (!((0 == 0))) {
L_0022ada8:;
a2_1 = PS2_ADDR(((u8 *)stk_));
v0 = av1_fn_0022d0d0(a0, a1, a2_1);
}
v0_2 = av1_fn_00286768((PS2_ADDR(((u8 *)stk_))));
L_0022adbc:;
return v0_2;
return 0;
}
