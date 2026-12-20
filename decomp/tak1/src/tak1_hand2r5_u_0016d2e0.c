#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042820c;
extern s32 av1_fn_00226b80(s32 a0, s32 a1);
extern ps2_u128 av1_fn_001b3d58(s32 a0);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_0016D2E0(s32 a0, s32 a1) {
    ps2_u128 q = av1_fn_001b3d58(av1_fn_00226b80(av1_g_0042820c + 0x74, 0xd));
    f32 v;
    PS2_MMI_W0_F(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PROT3W_W1_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
    PS2_MMI_PEXTUW_Z_W2_NV(v, q);
    av1_fn_002bdfe0(a0, a1, v);
}
