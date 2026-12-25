#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern f32 av1_fn_0032b8b0(void *a0, void *a1);
extern void av1_fn_002bdfe0(void *a0, s32 a1, f32 f0);

void func_00304308(u8 *a0, s32 a1) {
    ps2_u128 v;
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 y;
    f32 x;
#if !defined(__mips__)
    v = (ps2_u128){0};
#endif
    PS2_VU0J_SETI_K(z, v, z);
    y = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(y, v, y);
    x = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(x, v, x);
    av1_fn_002bdfe0(a0, a1, av1_fn_0032b8b0(*(void **)(a0 + 0xc8), &v));
}
