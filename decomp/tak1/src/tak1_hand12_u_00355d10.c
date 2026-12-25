#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00355af8(void *self, ps2_u128 position, ps2_u128 end_speed, f32 time);
extern f32 av1_fn_00355ba0(void *self, ps2_u128 start_speed, ps2_u128 position, f32 time);
extern f32 av1_fn_00355c50(void *self, ps2_u128 start_speed, ps2_u128 position, ps2_u128 end_speed, f32 time);

static __inline__ f32 length_squared(ps2_u128 v) {
    f32 f;
    ps2_u128 one, r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, r, v, v);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_T(acc, r);
    PS2_VU0J_MADDZK_T(r, one, acc, r);
    PS2_MMI_W0_F(f, r);
    return f;
}

static __inline__ f32 magnitude(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

static __inline__ s32 is_zero(ps2_u128 v) {
    return magnitude(length_squared(v)) < 1e-7f;
}

f32 func_00355D10(void *self, ps2_u128 start_speed, ps2_u128 position, ps2_u128 end_speed, f32 time) {
    u8 from_rest = is_zero(start_speed);
    u8 to_rest = is_zero(end_speed);

    if (from_rest) {
        if (to_rest) return time;
        return av1_fn_00355af8(self, position, end_speed, time);
    }
    if (to_rest) return av1_fn_00355ba0(self, start_speed, position, time);
    return av1_fn_00355c50(self, start_speed, position, end_speed, time);
}
