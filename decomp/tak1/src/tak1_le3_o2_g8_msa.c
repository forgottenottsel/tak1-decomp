#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042cdd8;
extern u8 av1_g_0042cdd4[];

void func_00298DA0(s32 a0, s32 a1, s32 a2) {
s32 at = 0;
(void)at;
(void)a0;
(void)a1;
(void)a2;
at = (s32)0x430000U;
*(s32 *)PS2_PTR(PS2_ADDR(av1_g_0042cdd4)) = a1;
av1_g_0042cdd8 = a2;
return;
}
