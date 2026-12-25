#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b390(u8 *a0, s32 a1, s32 a2, s32 a3);

s32 func_0010C6E0(u8 *a0) {
    ps2_u128 q;
    if (av1_fn_0010b390(a0, 0x18, -1, -1)) {
        q = PS2_LQ(a0 + 0x70);
        PS2_VU0J_SETI_K(x, q, *(f32 *)(a0 + 0x158));
        *(ps2_u128 *)(a0 + 0x70) = q;
        if (av1_fn_0010b390(a0, 0x19, -1, -1)) {
            q = PS2_LQ(a0 + 0x70);
            PS2_VU0J_SETI_K(y, q, *(f32 *)(a0 + 0x158));
            *(ps2_u128 *)(a0 + 0x70) = q;
            if (av1_fn_0010b390(a0, 0x1a, -1, -1)) {
                q = PS2_LQ(a0 + 0x70);
                PS2_VU0J_SETI_K(z, q, *(f32 *)(a0 + 0x158));
                *(ps2_u128 *)(a0 + 0x70) = q;
                return 1;
            }
        }
    }
    return 0;
}
