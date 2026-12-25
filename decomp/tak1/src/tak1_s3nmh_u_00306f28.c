#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *ctx, s32 idx);
extern s32 av1_fn_002bdf98(void *a0, s32 a1, s32 a2);

void func_00306F28(u8 *a0, s32 a1) {
    ps2_u128 v;
    f32 w = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 y, x;
    u8 *obj;
    u8 *vt;
    s16 adj;
    s32 (*fn)(u8 *, f32, void *, u8 *);
#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    PS2_VU0J_SETI_K(z, v, z);
    y = av1_fn_002be0f8(a0, a1);
    PS2_VU0J_SETI_K(y, v, y);
    x = av1_fn_002be0f8(a0, a1);
    obj = *(u8 **)(a0 + 0xc8);
    PS2_VU0J_SETI_K(x, v, x);
    vt = *(u8 **)(obj + 0x30);
    adj = *(s16 *)(vt + 0x200);
    fn = *(s32 (**)(u8 *, f32, void *, u8 *))(vt + 0x204);
    if (fn(obj + adj, w, &v, obj) != 0) {
        av1_fn_002bdf98(a0, a1, 1);
    } else {
        av1_fn_002bdf98(a0, a1, 0);
    }
}
