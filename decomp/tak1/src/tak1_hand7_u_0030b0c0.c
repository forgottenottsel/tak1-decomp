#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);
extern s32 av1_fn_002be098(s32 ctx, s32 idx);
extern void av1_fn_00285628(ps2_u128 pos, s32 target, f32 amount);

/* `*out` = `*in` with one lane replaced. */
#define DEFINE_WITH_LANE(lane)                                                                   \
    static __inline__ void with_##lane(ps2_u128 *out, const ps2_u128 *in, f32 value) {           \
        ps2_u128 v = *in;                                                                        \
        PS2_VU0J_SETI_K(lane, v, value);                                                         \
        *out = v;                                                                                \
    }
DEFINE_WITH_LANE(x)
DEFINE_WITH_LANE(y)
DEFINE_WITH_LANE(z)

/* Script call: reads a position (three numbers), an amount and a target, and passes them on. */
void func_0030B0C0(s32 ctx, s32 idx) {
    ps2_u128 v[4];
    f32 amount;
    s32 target;
#if !defined(__mips__)
    v[0] = PS2_U128_ZERO;
#endif
    with_x(&v[1], &v[0], av1_fn_002be0f8(ctx, idx));
    with_y(&v[2], &v[1], av1_fn_002be0f8(ctx, idx));
    with_z(&v[3], &v[2], av1_fn_002be0f8(ctx, idx));
    amount = av1_fn_002be0f8(ctx, idx);
    target = av1_fn_002be098(ctx, idx);
    av1_fn_00285628(v[3], target, amount);
}
