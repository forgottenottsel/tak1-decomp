#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_00307380(s32 a0, s32 a1) {
    s32 o = *(s32 *)PS2_PTR(a0 + 200);
    f32 t = av1_fn_002be0f8();
    s32 vt = *(s32 *)PS2_PTR(o + 48) + 488;
    ps2_u128 v = PS2_CALLFN(ps2_u128, (s32, f32), *(s32 *)PS2_PTR(vt + 4))(o + *(s16 *)PS2_PTR(vt), t);
    f32 x;
    f32 y;
    f32 z;
    PS2_MMI_W0_F(x, v);
    av1_fn_002bdfe0(a0, a1, x);
    PS2_MMI_PROT3W_W1_NV(y, v);
    av1_fn_002bdfe0(a0, a1, y);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    av1_fn_002bdfe0(a0, a1, z);
}
