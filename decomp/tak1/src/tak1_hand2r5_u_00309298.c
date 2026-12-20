#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_00309298(s32 a0, s32 a1) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, PS2_LQ(PS2_PTR(av1_fn_002be098(a0, a1) + 0x2c0)));
    av1_fn_002bdfe0(a0, a1, y);
}
