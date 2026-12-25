#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

extern s32 av1_fn_002be150(s32 a0, s32 a1, u8 *flag);
extern void av1_fn_002dea20(s32 a0, s32 a1, ps2_u128 *a2);
extern void av1_fn_0021d348(s32 a0);

void func_00308908(s32 a0, s32 a1) {
    u8 flag;
    ps2_u128 q;
    ps2_u128 *qp;
    s32 o = *(s32 *)PS2_PTR(a0 + 0xc8);
    s32 k = av1_fn_002be150(a0, a1, &flag);
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    qp = &q;
    q = pk(x, y, z);
    if (k != -1) {
        av1_fn_002dea20(o + 0xc4, k, qp);
    }
    if (flag && k != 0) {
        av1_fn_0021d348(k);
    }
}
