#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441344[];

void func_002A06A0(void) {
typedef struct { s32 w[3]; } blk12_4;
s32 a3 = 0;
s32 v0 = 0;
s32 v1 = 0;
(void)a3;
(void)v0;
(void)v1;
v1 = (s32)0x440000U;
v0 = PS2_ADDR(av1_g_00441344);
a3 = PS2_ADDR(av1_g_00441344);
*(blk12_4 *)PS2_PTR(a3 + 0) = *(blk12_4 *)PS2_PTR(v0 + -12);
return;
}
