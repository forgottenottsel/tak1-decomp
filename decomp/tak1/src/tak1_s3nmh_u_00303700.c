#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern void av1_fn_00329d50(void *a0, void *a1, f32 f0, f32 f1);

void func_00303700(u8 *a0, s32 a1) {
    ps2_u128 v;
    f32 w = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 y, x;
#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    PS2_VU0J_SETI_K(z, v, z);
    y = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(y, v, y);
    x = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(x, v, x);
    av1_fn_00329d50(*(void **)(a0 + 0xc8), &v, w, 0.0f);
}
