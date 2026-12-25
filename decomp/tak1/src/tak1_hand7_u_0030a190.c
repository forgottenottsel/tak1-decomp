#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

/* Component of a - s along z, and along x. */
static __inline__ f32 vec_z_minus(ps2_u128 a, f32 s) {
    ps2_u128 q;
    ps2_u128 r;
    s32 b;
    f32 f;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(sub, x, z, r, a, q);
    PS2_VU0J_VBC_VF0(add, z, x, r, r);
    PS2_VU0J_QMFC2(b, r);
    PS2_FPU_MTC1(f, b);
    return f;
}

static __inline__ f32 vec_x_minus(ps2_u128 a, f32 s) {
    ps2_u128 q;
    ps2_u128 r;
    s32 b;
    f32 f;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(sub, x, x, r, a, q);
    PS2_VU0J_QMFC2(b, r);
    PS2_FPU_MTC1(f, b);
    return f;
}

/* Script op: moves a ground point (read as z, x) to the given distance from itself, towards the actor. */
void func_0030A190(s32 a0, s32 a1) {
    f32 want = av1_fn_002be0f8(a0, a1);
    f32 z = av1_fn_002be0f8(a0, a1);
    f32 x = av1_fn_002be0f8(a0, a1);
    if (want == 0.0f) {
        av1_fn_002bdfe0(a0, a1, x);
        av1_fn_002bdfe0(a0, a1, z);
    } else {
        ps2_u128 pos = *(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 200) + 64);
        f32 dz = vec_z_minus(pos, z);
        f32 dx = vec_x_minus(pos, x);
        f32 len;
        PS2_FPU_SQRT_S(len, dx * dx + dz * dz);
        if (len == 0.0f) {
            dz = want;
            len = want;
        }
        len = want / len;
        dx *= len;
        dz *= len;
        av1_fn_002bdfe0(a0, a1, x + dx);
        av1_fn_002bdfe0(a0, a1, z + dz);
    }
}
