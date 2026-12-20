#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00329f40(s32 a0, f32 v);
extern void av1_fn_00329fd0(s32 a0, f32 v);
extern void av1_fn_0032a060(s32 a0, f32 v);

void func_0032A0F0(s32 a0, s32 a1) {
    f32 v;
    PS2_MMI_W0_F(v, PS2_LQ(PS2_PTR(a1)));
    av1_fn_00329f40(a0, v);
    PS2_MMI_PROT3W_W1_NV(v, PS2_LQ(PS2_PTR(a1)));
    av1_fn_00329fd0(a0, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, PS2_LQ(PS2_PTR(a1)));
    av1_fn_0032a060(a0, v);
}
