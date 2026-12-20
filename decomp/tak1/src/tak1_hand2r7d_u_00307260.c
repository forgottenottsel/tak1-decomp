#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_0031e4f8(s32 a0, ps2_u128 *a1, ps2_u128 *a2, f32 *a3, f32 *a4, f32 f12);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f12);

static __inline__ ps2_u128 pk(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

typedef struct {
    ps2_u128 q0;
    ps2_u128 q1;
    f32 r0;
    f32 r1;
} L_307260;

void func_00307260(s32 a0, s32 a1) {
    s32 o = *(s32 *)PS2_PTR(a0 + 0xc8);
    f32 x = av1_fn_002be0f8(a0, a1);
    f32 y = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    L_307260 l;
    ps2_u128 *p1;
    f32 w;
    l.q0 = pk(x, y, z);
    x = av1_fn_002be0f8(a0, a1);
    y = av1_fn_002be0f8(a0, a1);
    z = av1_fn_002be0f8(a0, a1);
    p1 = &l.q1;
    *p1 = pk(x, y, z);
    w = av1_fn_002be0f8(a0, a1);
    av1_fn_0031e4f8(o, &l.q0, p1, &l.r0, &l.r1, w);
    av1_fn_002bdfe0(a0, a1, l.r1);
    av1_fn_002bdfe0(a0, a1, l.r0);
}
