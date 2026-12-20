#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_002FF1B8(s32 a0, s32 a1) {
s32 zero = 0;
ps2_u128 t;
ps2_u128 q;
s32 p;
f32 x;
f32 y;
f32 z;
PS2_MMI_PEXTLW_NV(t, zero, zero);
PS2_MMI_PEXTLW_NV(q, zero, t);
p = av1_fn_002be098(a0, a1);
if (p != 0) q = *(ps2_u128 *)PS2_PTR(p + 64);
PS2_MMI_W0_F(x, q);
av1_fn_002bdfe0(a0, a1, x);
PS2_MMI_PROT3W_W1_NV(y, q);
av1_fn_002bdfe0(a0, a1, y);
PS2_MMI_PEXTUW_Z_W2_NV(z, q);
av1_fn_002bdfe0(a0, a1, z);
}
