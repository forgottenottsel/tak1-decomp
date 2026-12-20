#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00151690(s32 a0, s32 a1);
extern u8 av1_g_0042ce90[];

f32 func_001C66E0(s32 a0) {
    s32 p = av1_fn_00151690(a0 + 0x40, 1);
    f32 y;
    if (p != 0) return *(f32 *)PS2_PTR(*(s32 *)PS2_PTR(p) + 0x54);
    PS2_MMI_PROT3W_W1_NV(y, PS2_LQ(av1_g_0042ce90));
    return y;
}
