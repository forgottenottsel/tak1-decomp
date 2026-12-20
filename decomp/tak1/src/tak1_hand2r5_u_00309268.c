#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

void func_00309268(s32 a0, s32 a1) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, PS2_LQ(PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xc8) + 0x2c0)));
    av1_fn_002bdfe0(a0, a1, y);
}
