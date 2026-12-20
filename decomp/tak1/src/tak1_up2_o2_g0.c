#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0013fed0(void);
extern s32 av1_fn_0013fed8(s32);

void func_0013FF28(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)a0;
(void)a1;
(void)a2;
s2 = a0;
s3 = a1;
v0 = *(s32 *)PS2_PTR(s2 + 14620);
{ int c10 = (v0 == 0);
s4 = a2;
if (c10) goto L_0013ff80; }
s0 = *(s32 *)PS2_PTR(v0 + 24);
s1 = *(s16 *)PS2_PTR(s0 + 32);
s0 = s0 + 32;
{ s32 t16 = v0 + s1; s1 = t16; }
v0 = av1_fn_0013fed0();
v1 = *(s32 *)PS2_PTR(s0 + 4);
{ s32 t18 = s3 + v0; a1 = t18; }
a0 = s1;
a2 = s4;
v0 = PS2_CALLFN(s32, (s32, s32, s32), v1)(a0, a1, a2);
L_0013ff80:;
a0 = s2;
v0 = av1_fn_0013fed8(a0);
return;
}
