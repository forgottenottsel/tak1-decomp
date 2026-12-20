#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00420f04;

void func_00116DB0(s32 a0) {
s32 a1 = 0;
s32 a1_1 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
(void)a1;
(void)a1_1;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)a0;
v0 = av1_g_00420f04;
a1 = (s32)0x40000U;
if (v0 == 0) goto L_00116de4;
a1_1 = a1 | 0x8000;
v1 = v0 + a1_1;
do {
v0_1 = *(s32 *)PS2_PTR(v1 + 7288);
{ int c7 = (v0_1 == a0);
if (c7) { *(s32 *)PS2_PTR(v1 + 7288) = 0; goto L_00116dd4; } }
L_00116dd4:;
v0_2 = *(s32 *)PS2_PTR(v1 + 7280);
v1 = v0_2 + a1_1;
} while (v0_2 != 0);
L_00116de4:;
return;
}
