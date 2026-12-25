#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);
extern s32 av1_fn_002be098(s32 a0, s32 a1);

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    f32 len;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(len, one);
    PS2_FPU_SQRT_S(len, len);
    PS2_FPU_MFC1(bits, len);
    return bits;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ ps2_u128 vec_normal(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return vec_scale(v, 1.0f / len);
}

/* Returns a vector to the script, lane by lane. */
static __inline__ void put_vec(s32 a0, s32 a1, ps2_u128 v) {
    f32 x;
    f32 y;
    f32 z;
    PS2_MMI_W0_F(x, v);
    av1_fn_002bdfe0(a0, a1, x);
    PS2_MMI_PROT3W_W1_NV(y, v);
    av1_fn_002bdfe0(a0, a1, y);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    av1_fn_002bdfe0(a0, a1, z);
}

/* Forward axis: the z column of the 3x4 matrix at m. */
static __inline__ ps2_u128 mtx_forward(const f32 *m) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, m[8], m[6]);
    PS2_MMI_PEXTLW_NV(v, m[7], v);
    return v;
}

/* Script op: a given actor's forward direction times a length read from the script. */
void func_003096B8(s32 a0, s32 a1) {
    s32 actor = av1_fn_002be098(a0, a1);
    f32 dist = av1_fn_002be0f8(a0, a1);
    ps2_u128 dir = mtx_forward((f32 *)PS2_PTR(actor + 80));
    put_vec(a0, a1, vec_scale(vec_normal(dir), dist));
}
