#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001943b8(s32);
extern u8 av1_g_0043f9a0[];
extern s32 av1_gp_00424b48;
extern s32 av1_gp_00424b4c;

void func_00193C90(void) {
s32 a0 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v1 = 0;
(void)a0;
(void)s0;
(void)v0;
(void)v0_1;
(void)v1;
v0 = (s32)0x440000U;
v1 = av1_gp_00424b4c;
v0_1 = *(s32 *)PS2_PTR(PS2_ADDR(av1_g_0043f9a0));
{ int c5 = (v0_1 == v1);
if (c5) goto L_00193cd4; }
s0 = av1_gp_00424b48;
{ int c8 = (s0 == 0);
av1_gp_00424b4c = v0_1;
if (c8) goto L_00193cd4; }
L_00193cb8:;
a0 = s0;
v0 = av1_fn_001943b8(a0);
s0 = *(s32 *)PS2_PTR(s0 + 4);
{ int c15 = (s0 != 0);
if (c15) goto L_00193cb8; }
L_00193cd4:;
return;
}
