#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_002be098(s32 a0, s32 a1);

void func_0017CA98(s32 a0, s32 a1) {
f32 x = av1_fn_002be0f8(a0, a1);
f32 y = av1_fn_002be0f8(a0, a1);
f32 z = av1_fn_002be0f8(a0, a1);
s32 p = av1_fn_002be098(a0, a1);
ps2_u128 q;
PS2_MMI_PEXTLW_NV(q, x, z);
PS2_MMI_PEXTLW_NV(q, y, q);
*(ps2_u128 *)PS2_PTR(p + 128) = q;
}
