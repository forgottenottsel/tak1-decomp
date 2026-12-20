#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_00178D38(s32 a0, s32 a1) {
s32 p = av1_fn_002be098(a0, a1);
f32 z;
f32 y;
f32 x;
av1_fn_002bdfe0(a0, a1, *(f32 *)PS2_PTR(p + 4));
av1_fn_002bdfe0(a0, a1, *(f32 *)PS2_PTR(p + 0));
PS2_MMI_PEXTUW_Z_W2_NV(z, *(ps2_u128 *)PS2_PTR(p + 16));
av1_fn_002bdfe0(a0, a1, z);
PS2_MMI_PROT3W_W1_NV(y, *(ps2_u128 *)PS2_PTR(p + 16));
av1_fn_002bdfe0(a0, a1, y);
PS2_MMI_W0_F(x, *(ps2_u128 *)PS2_PTR(p + 16));
av1_fn_002bdfe0(a0, a1, x);
}
