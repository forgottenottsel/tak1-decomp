#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0025c840(s32);
extern s32 av1_fn_0025c9a0(s32);
extern s32 av1_fn_0025cb48(s32);

s32 func_0025CB78(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a0_3 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_6 = 0;
s32 v1 = 0;
(void)a0_1;
(void)a0_2;
(void)a0_3;
(void)s0;
(void)s1;
(void)s1_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_6;
(void)v1;
(void)a0;
s0 = a0 & 0xffff;
a0_1 = s0;
v0 = av1_fn_0025c840(a0_1);
s1 = v0;
a0_2 = s0;
v0_1 = av1_fn_0025c9a0(a0_2);
s1_1 = s1 * v0_1;
a0_3 = s0;
v0_2 = av1_fn_0025cb48(a0_3);
v1 = v0_2;
switch ((u32)v1) { case 0: case 1: goto L_0025cbd4; case 2: case 10: goto L_0025cbdc; case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: goto L_0025cbe8; case 20: goto L_0025cbe4; default: goto L_0025cbe8; }
L_0025cbd4:;
{ int c23 = (0 == 0);
s1_1 = s1_1 << 2;
if (c23) goto L_0025cbe8; }
L_0025cbdc:;
{ int c25 = (0 == 0);
s1_1 = s1_1 << 1;
if (c25) goto L_0025cbe8; }
L_0025cbe4:;
s1_1 = (s32)((u32)s1_1 >> 1);
L_0025cbe8:;
v0_6 = s1_1;
return v0_6;
return 0;
}
