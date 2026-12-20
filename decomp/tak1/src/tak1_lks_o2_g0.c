#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00396578(s32, s32, s32);

s32 func_00394920(s32 a0, s32 a1) {
s32 a2 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v1 = 0;
int c25 = 0;
(void)a2;
(void)s0;
(void)v0;
(void)v1;
(void)a0;
(void)a1;
v1 = 36;
a1 = a1 * v1;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 72);
a0 = a1 + v0;
a2 = *(s32 *)PS2_PTR(a0 + 12);
{ int c9 = (a2 == 0);
if (c9) {  goto L_00394990; } }
a1 = *(s32 *)PS2_PTR(a0 + 4);
a0 = *(s32 *)PS2_PTR(a0 + 0);
v0 = av1_fn_00396578(a0, a1, a2);
v0 = *(s32 *)PS2_PTR(s0 + 72);
a0 = *(s32 *)PS2_PTR(v0 + 24);
{ int c16 = (a0 == 0);
if (c16) goto L_00394990; }
v1 = 0 | 0xffff;
v0 = *(s32 *)PS2_PTR(a0 + 16);
do {
v0 = *(s32 *)PS2_PTR(a0 + 16);
*(s32 *)PS2_PTR(v0 + 8) = v1;
a0 = *(s32 *)PS2_PTR(a0 + 4);
c25 = (a0 != 0);
if (!c25) break;
} while (1);
L_00394990:;
return v0;
return 0;
}
