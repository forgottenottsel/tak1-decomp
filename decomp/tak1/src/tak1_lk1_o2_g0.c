#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003811d0(s32, s32);

s32 func_00331358(s32 a0, s32 a1) {
s32 s0 = 0;
s32 s1 = 0;
s32 v0 = 0;
int c16 = 0;
(void)s0;
(void)s1;
(void)v0;
(void)a0;
(void)a1;
v0 = *(s32 *)PS2_PTR(a0 + 12);
s1 = a1;
if (v0 == 0) goto L_003313a0;
s0 = v0;
a0 = *(s32 *)PS2_PTR(s0 + 0);
do {
a1 = s1;
v0 = av1_fn_003811d0(a0, a1);
{ int c12 = (v0 != 0);
if (c12) { s0 = *(s32 *)PS2_PTR(s0 + 24); goto L_00331398; } }
v0 = s0;
if (0 == 0) goto L_003313a4;
L_00331398:;
c16 = (s0 != 0);
if (!c16) break;
a0 = *(s32 *)PS2_PTR(s0 + 0);
} while (1);
L_003313a0:;
v0 = 0;
L_003313a4:;
return v0;
return 0;
}
