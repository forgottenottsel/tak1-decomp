#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(void);
extern s32 av1_fn_002bdfe0(s32 a0, s32 a1, f32 v);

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
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

void func_00302170(s32 a0, s32 a1) {
    s32 obj = av1_fn_002be098();
    f32 dist;
    PS2_FPU_MTC1(dist, vec_dist((ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 200) + 0x40), (ps2_u128 *)PS2_PTR(obj + 0x40)));
    av1_fn_002bdfe0(a0, a1, dist);
}
