#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0032a2a0(s32 a0, f32 v, f32 b, f32 c, s32 a1);
extern void av1_fn_0032a3b0(s32 a0, f32 v, f32 b, f32 c, s32 a1);
extern void av1_fn_0032a4c8(s32 a0, f32 v, f32 b, f32 c, s32 a1);

void func_0032A5E0(s32 a0, s32 a1, s32 a2, f32 b, f32 c) {
    f32 v;
    PS2_MMI_W0_F(v, PS2_LQ(PS2_PTR(a1)));
    av1_fn_0032a2a0(a0, v, b, c, a2);
    PS2_MMI_PROT3W_W1_NV(v, PS2_LQ(PS2_PTR(a1)));
    av1_fn_0032a3b0(a0, v, b, c, a2);
    PS2_MMI_PEXTUW_Z_W2_NV(v, PS2_LQ(PS2_PTR(a1)));
    av1_fn_0032a4c8(a0, v, b, c, a2);
}
