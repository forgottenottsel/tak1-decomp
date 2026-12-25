#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern void *av1_fn_002be150(void *ctx_p, s32 slot, u8 *out_is_t4);
extern void av1_fn_0021d348(void *a0);
extern s32 av1_fn_002ef988(void *a0, void *a1, void *a2);

void func_003027E0(u8 *a0, s32 a1) {
    u8 flag;
    ps2_u128 v;
    void *res;
    ps2_u128 *vp;
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 y, x;
    vp = &v;
#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    PS2_VU0J_SETI_K(z, *vp, z);
    y = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(y, *vp, y);
    x = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(x, *vp, x);
    res = av1_fn_002be150(a0, a1, &flag);
    av1_fn_002ef988(*(void **)(a0 + 0xc8), res, vp);
    if (flag != 0 && res != 0) {
        av1_fn_0021d348(res);
    }
}
