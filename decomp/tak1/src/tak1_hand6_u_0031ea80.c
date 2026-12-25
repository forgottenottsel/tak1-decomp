#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002dc8b8(f32 v);

/* Distance between two points on the ground (x and z), returned as float bits. */
static __inline__ s32 vec_dist_xz(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 d;
    s32 dot;
    f32 sq;
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    PS2_VU0J_QMFC2(dot, d);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

void func_0031EA80(s32 a0) {
    f32 dist;
    PS2_FPU_MTC1(dist, vec_dist_xz((ps2_u128 *)PS2_PTR(a0 + 0x40), (ps2_u128 *)PS2_PTR(a0 + 0x5a0)));
    if (dist > 30.0f) av1_fn_002dc8b8(0.0f);
}
