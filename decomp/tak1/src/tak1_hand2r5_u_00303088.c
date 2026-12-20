#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_00303088(s32 a0, s32 a1) {
    s32 p = *(s32 *)PS2_PTR(a0 + 0xc8);
    f32 v;
    PS2_MMI_W0_F(v, PS2_LQ(PS2_PTR(p + 0x2c0)));
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, PS2_LQ(PS2_PTR(p + 0x2c0)));
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, PS2_LQ(PS2_PTR(p + 0x2c0)));
    av1_fn_002bdfe0(a0, a1, v);
}
