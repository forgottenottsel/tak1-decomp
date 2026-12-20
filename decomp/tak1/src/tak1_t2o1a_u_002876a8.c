#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(void);

s32 func_002876A8(s32 a0) {
s32 a0_1 = 0;
s32 a1_1 = 0;
s32 a2_1 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v1 = 0;
int c15 = 0;
(void)a0_1;
(void)a1_1;
(void)a2_1;
(void)s0;
(void)v0;
(void)v0_1;
(void)v1;
(void)a0;
s0 = a0;
v0 = av1_fn_00381438();
a2_1 = 92;
a1_1 = 46;
a0_1 = v0 + s0;
v0_1 = v0 + -1;
do {
{ int c10 = (v0_1 <= 0);
a0_1 = a0_1 + -1;
if (c10) goto L_002876f0; }
v1 = *(s8 *)PS2_PTR(a0_1 + 0);
{ int c13 = (v1 == a2_1);
if (c13) goto L_002876f4; }
c15 = (v1 != a1_1);
if (!c15) break;
v0_1 = v0_1 + -1;
} while (1);
*(s8 *)PS2_PTR(a0_1 + 0) = 0;
L_002876f0:;
L_002876f4:;
return v0_1;
return 0;
}
