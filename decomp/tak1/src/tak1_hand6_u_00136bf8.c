#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Distance between two points, returned as float bits. */
static __inline__ s32 vec_dist(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(dot, d);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

/* Finds the object in the list that is nearest to `pos`; returns it and stores its distance. */
s32 func_00136BF8(s32 a0, ps2_u128 pos, f32 *out) {
    f32 best = 1.0e12f;
    s32 nearest = 0;
    s32 i;
    for (i = 0; i < *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x21c) + 0x10); i++) {
        s32 obj = *(s32 *)PS2_PTR(a0 + 0x24c + i * 4);
        s32 bits = vec_dist((ps2_u128 *)PS2_PTR(obj + 0x40), &pos);
        f32 d;
        PS2_FPU_MTC1(d, bits);
        if (d < best) {
            best = d;
            nearest = obj;
        }
    }
    *out = best;
    return nearest;
}
