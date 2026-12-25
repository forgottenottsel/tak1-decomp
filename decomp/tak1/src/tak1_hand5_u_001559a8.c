#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_00155f08(s32 a0, void *a1);
extern void av1_fn_0032d6e8(s32 a0, f32 t);

void func_001559A8(s32 a0, f32 t) {
    ps2_u128 q;
    u8 c;
    c = *(u8 *)PS2_PTR(a0 + 0x5e8);
    PS2_MMI_ZERO_NV(q);
    if (c != 0) {
        if (*(f32 *)PS2_PTR(a0 + 0x5f4) <= 0.0f) {
            av1_fn_00155f08(a0, &q);
        } else {
            *(f32 *)PS2_PTR(a0 + 0x5f4) = *(f32 *)PS2_PTR(a0 + 0x5f4) - t;
        }
    }
    av1_fn_0032d6e8(a0, t);
}
