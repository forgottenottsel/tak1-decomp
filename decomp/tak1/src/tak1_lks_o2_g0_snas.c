#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a05c0(s32);
extern s32 av1_fn_002b2da0(s32);
extern u8 av1_g_00441308[];
extern u8 av1_g_00441408[];

s32 func_002A0640(void) {
s32 a0 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
int c15 = 0;
(void)a0;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)v1_1;
v0 = (s32)0x440000U;
v0_1 = PS2_ADDR(av1_g_00441308);
v1 = *(s32 *)PS2_PTR(v0_1 + 20);
if (v1 == 0) { s0 = v0_1; goto L_002a0684; }
s0 = v0_1;
v0_2 = *(s32 *)PS2_PTR(s0 + 20);
do {
v0_2 = *(s32 *)PS2_PTR(s0 + 20);
a0 = *(s32 *)PS2_PTR(v0_2 + 80);
v0_1 = av1_fn_002a05c0(a0);
v1_1 = *(s32 *)PS2_PTR(s0 + 20);
c15 = (v1_1 != 0);
if (!c15) break;
} while (1);
L_002a0684:;
return v0_1;
return 0;
}
s32 func_002B2E78(void) {
s32 a0 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
s32 v0_2 = 0;
s32 v1 = 0;
s32 v1_1 = 0;
int c15 = 0;
(void)a0;
(void)s0;
(void)v0;
(void)v0_1;
(void)v0_2;
(void)v1;
(void)v1_1;
v0 = (s32)0x440000U;
v0_1 = PS2_ADDR(av1_g_00441408);
v1 = *(s32 *)PS2_PTR(v0_1 + 24);
if (v1 == 0) { s0 = v0_1; goto L_002b2ebc; }
s0 = v0_1;
v0_2 = *(s32 *)PS2_PTR(s0 + 24);
do {
v0_2 = *(s32 *)PS2_PTR(s0 + 24);
a0 = *(s32 *)PS2_PTR(v0_2 + 24);
v0_1 = av1_fn_002b2da0(a0);
v1_1 = *(s32 *)PS2_PTR(s0 + 24);
c15 = (v1_1 != 0);
if (!c15) break;
} while (1);
L_002b2ebc:;
return v0_1;
return 0;
}
