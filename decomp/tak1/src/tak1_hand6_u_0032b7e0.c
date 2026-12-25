#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(const ps2_u128 *v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    d = *v;
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

/* Unit vector from one point to the other. */
void func_0032B7E0(s32 a0, ps2_u128 *a1, ps2_u128 *out) {
    f32 len;
    ps2_u128 d;
    ps2_u128 from;
    d = *a1;
    from = *(ps2_u128 *)PS2_PTR(a0 + 0x40);
    PS2_VU0J_V3(sub, xyzw, d, d, from);
    *out = d;
    PS2_FPU_MTC1(len, vec_len(&d));
    *out = vec_scale(d, 1.0f / len);
}
