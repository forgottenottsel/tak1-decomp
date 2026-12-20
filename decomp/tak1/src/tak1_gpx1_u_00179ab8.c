#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d2b8(s32);
extern s32 av1_fn_002b2da0(s32);
extern s32 av1_g_00424098;

void func_00179AB8(void) {
s32 a0 = 0;
s32 a0_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 v0 = 0;
int c15 = 0;
(void)a0;
(void)a0_1;
(void)s0;
(void)s1;
(void)s2;
(void)v0;
s2 = av1_g_00424098;
{ int c5 = (s2 == 0);
if (c5) goto L_00179b08; }
s0 = s2 + 52;
s1 = 1;
a0 = *(s32 *)PS2_PTR(s0 + 0);
do {
s1 = s1 + -1;
a0 = *(s32 *)PS2_PTR(s0 + 0);
s0 = s0 + 4;
v0 = av1_fn_002b2da0(a0);
c15 = (s1 >= 0);
if (!c15) break;
} while (1);
a0_1 = s2;
v0 = av1_fn_0021d2b8(a0_1);
av1_g_00424098 = 0;
L_00179b08:;
return;
}
