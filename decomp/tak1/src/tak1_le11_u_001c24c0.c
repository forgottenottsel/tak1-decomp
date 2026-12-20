#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c2540(s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 av1_g_00425df0[];

s32 func_001C24C0(s32 a0) {
typedef struct { s32 w[3]; } blk12_4;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 t2 = 0;
s32 t3 = 0;
s32 t6 = 0;
s32 v0 = 0;
s32 v0_1 = 0;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)t2;
(void)t3;
(void)t6;
(void)v0;
(void)v0_1;
(void)a0;
v0 = (s32)0x420000U;
a1 = PS2_ADDR(stk);
a2 = 3;
a3 = a0 + 17376;
t0 = 20;
t1 = 3;
t2 = 1540;
t6 = PS2_ADDR(av1_g_00425df0);
*(blk12_4 *)(stk + 0) = *(blk12_4 *)PS2_PTR(t6 + 0);
t3 = 1;
v0_1 = av1_fn_001c2540(a0, a1, a2, a3, t0, t1, t2, t3);
return v0_1;
return 0;
}
