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

extern f32 av1_fn_002c5f90(u8 *rng, f32 lo, f32 hi);
extern u8 av1_g_0042cdf0[];

static __inline__ s32 faster_than(const ps2_u128 *v, f32 limit) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return limit < len ? 1 : 0;
}

static __inline__ f32 rand_spread(f32 s) {
    return av1_fn_002c5f90(av1_g_0042cdf0, -s, s);
}

/* Picks the next angle at random, from a different range when the owner moves fast. */
void func_001FFF30(s32 a0) {
    if ((u8)faster_than((ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 128), *(f32 *)PS2_PTR(a0 + 344))) {
        *(f32 *)PS2_PTR(a0 + 164) = *(f32 *)PS2_PTR(a0 + 336) + rand_spread(*(f32 *)PS2_PTR(a0 + 340));
    } else {
        *(f32 *)PS2_PTR(a0 + 164) = *(f32 *)PS2_PTR(a0 + 328) + rand_spread(*(f32 *)PS2_PTR(a0 + 332));
    }
}
