#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d098(s32);
extern s32 av1_fn_0028ba78(s32);
extern s32 av1_fn_0028baa0(void);
extern s32 av1_fn_0028bc20(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 av1_fn_0028be20(s32, s32);

s32 func_0028C380(s32 a0, s32 a1) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 a3_1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 t0 = 0;
s32 t1_1 = 0;
s32 t2_1 = 0;
s32 t3_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
int c19 = 0;
ps2_u128 stk_[1];
(void)a0_1;
(void)a1_1;
(void)a2_1;
(void)a3_1;
(void)s0;
(void)s1;
(void)s2;
(void)t0;
(void)t1_1;
(void)t2_1;
(void)t3_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v0_3;
(void)a0;
(void)a1;
s1 = a0;
s2 = a1;
a0_1 = 12;
v0 = av1_fn_0028ba78(a0_1);
{ int c9 = (0 == 0);
s0 = v0;
if (c9) goto L_0028c3bc; }
do {
s0 = (av1_fn_0028baa0());
L_0028c3bc:;
{ int c15 = (s0 == 0);
a0_1 = s0 + 17;
if (c15) goto L_0028c3dc; }
a1 = s1;
c19 = ((av1_fn_0028be20(a0_1, a1)) != 0);
a0_1 = s0;
} while (c19);
{ int c21 = (0 == 0);
t0 = s2;
if (c21) goto L_0028c3e4; }
L_0028c3dc:;
{ int c23 = (0 == 0);
v0_3 = 0;
if (c23) goto L_0028c404; }
L_0028c3e4:;
v0 = av1_fn_0028bc20(a0_1, (0 | 0xfffe), (0), (0), t0, (0), (0), (PS2_ADDR(((u8 *)stk_))));
v0_3 = *(s32 *)PS2_PTR(PS2_ADDR(((u8 *)stk_) + 0));
L_0028c404:;
return v0_3;
return 0;
}
