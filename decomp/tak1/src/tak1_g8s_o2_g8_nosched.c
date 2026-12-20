#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00337630(void);
extern s32 av1_g_0042a8f8;
extern s32 av1_g_0042b8e8;
extern u8 av1_g_00417a20[];

void func_00140518(s32 a0) {
s32 a0_1 = 0;
s32 a0_2 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_2 = 0;
s32 v0_3 = 0;
s32 v1 = 0;
(void)a0_1;
(void)a0_2;
(void)a1;
(void)a2;
(void)s0;
(void)v0;
(void)v0_2;
(void)v0_3;
(void)v1;
(void)a0;
s0 = a0;
a1 = *(s32 *)PS2_PTR(s0 + 24);
{ int c5 = (a1 == 0);
if (c5) goto L_0014054c; }
v1 = *(s32 *)PS2_PTR(av1_g_0042a8f8 + 8);
v0 = *(s32 *)PS2_PTR(v1 + 164);
v0 = PS2_CALLFN(s32, (s32, s32, s32), v0)((av1_g_0042a8f8 + (*(s16 *)PS2_PTR(v1 + 160))), a1, av1_g_0042a8f8);
*(s32 *)PS2_PTR(s0 + 24) = 0;
L_0014054c:;
if ((*(s32 *)PS2_PTR(s0 + 32)) != 0) { *(s32 *)PS2_PTR(s0 + 32) = 0; goto L_00140558; }
L_00140558:;
if ((*(s32 *)PS2_PTR(s0 + 28)) != 0) { *(s32 *)PS2_PTR(s0 + 28) = 0; goto L_00140564; }
L_00140564:;
*(s32 *)PS2_PTR(s0 + 36) = 0;
return;
}
s32 func_00338A98(s32 a0) {
s32 at = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
f32 f0 = 0.0f;
(void)at;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)v1_1;
(void)f0;
(void)a0;
s0 = a0;
v0 = av1_fn_00337630();
v1 = (s32)0x410000U;
v1_1 = PS2_ADDR(av1_g_00417a20);
{ int c8 = ((av1_g_0042b8e8) != 0);
*(s32 *)PS2_PTR(s0 + 16) = v1_1;
if (c8) goto L_00338ac4; }
av1_g_0042b8e8 = s0;
L_00338ac4:;
at = (s32)0x3f800000U;
v1_1 = -1;
*(s32 *)PS2_PTR(s0 + 1224) = v1_1;
*(f32 *)PS2_PTR(s0 + 1156) = (1.0f);
*(s8 *)PS2_PTR(s0 + 192) = 0;
*(s32 *)PS2_PTR(s0 + 1152) = 0;
*(s32 *)PS2_PTR(s0 + 1160) = 0;
*(s32 *)PS2_PTR(s0 + 1164) = 0;
*(s32 *)PS2_PTR(s0 + 1172) = 0;
*(s32 *)PS2_PTR(s0 + 1180) = 0;
*(s32 *)PS2_PTR(s0 + 1188) = 0;
*(s32 *)PS2_PTR(s0 + 1196) = 0;
*(s32 *)PS2_PTR(s0 + 1204) = 0;
*(s32 *)PS2_PTR(s0 + 1212) = 0;
*(s32 *)PS2_PTR(s0 + 1220) = 0;
*(s32 *)PS2_PTR(s0 + 1168) = v1_1;
*(s32 *)PS2_PTR(s0 + 1176) = v1_1;
*(s32 *)PS2_PTR(s0 + 1184) = v1_1;
*(s32 *)PS2_PTR(s0 + 1192) = v1_1;
*(s32 *)PS2_PTR(s0 + 1200) = v1_1;
*(s32 *)PS2_PTR(s0 + 1208) = v1_1;
*(s32 *)PS2_PTR(s0 + 1216) = v1_1;
return (s0);
return 0;
}
