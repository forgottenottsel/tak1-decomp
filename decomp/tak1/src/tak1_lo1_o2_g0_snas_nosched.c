#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002ac058(s32);
extern u8 av1_g_004413d8[];

void func_002AC0C0(void) {
s32 a0 = 0;
s32 s0 = 0;
s32 v0 = 0;
s32 v1 = 0;
int c13 = 0;
(void)a0;
(void)s0;
(void)v0;
(void)v1;
v0 = (s32)0x440000U;
v0 = PS2_ADDR(av1_g_004413d8);
v1 = *(s32 *)PS2_PTR(v0 + 16);
s0 = v0;
if (v1 == 0) goto L_002ac0fc;
do {
v0 = *(s32 *)PS2_PTR(s0 + 16);
a0 = *(s32 *)PS2_PTR(v0 + 200);
v0 = av1_fn_002ac058(a0);
v0 = *(s32 *)PS2_PTR(s0 + 16);
c13 = (v0 != 0);
} while (c13);
L_002ac0fc:;
return;
}
