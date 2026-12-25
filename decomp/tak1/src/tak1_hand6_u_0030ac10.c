#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 d);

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

/* Reads the x, y and z of a vector operand and passes its length on. */
void func_0030AC10(s32 a0, s32 a1) {
    ps2_u128 s[2];
    ps2_u128 v;
    f32 f;
    f32 len;
#if !defined(__mips__)
    s[0] = PS2_U128_ZERO;
    s[1] = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(a0, a1);
    v = s[0]; PS2_VU0J_SETI_K(x, v, f); s[1] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[1]; PS2_VU0J_SETI_K(y, v, f); s[1] = v;
    f = av1_fn_002be0f8(a0, a1);
    {
        ps2_u128 a = s[1];
        PS2_VU0J_SETI_K(z, a, f);
        PS2_FPU_MTC1(len, vec_len(&a));
    }
    av1_fn_002bdfe0(a0, a1, len);
}
