#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38;
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_0016CD70(s32 a0, s32 a1) {
    ps2_u128 q = PS2_LQ(PS2_PTR(av1_gp_00421f38 + 0x1b30));
    f32 v;
    PS2_MMI_PEXTUW_Z_W2_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_W0_F(v, q);
    av1_fn_002bdfe0(a0, a1, v);
}
