#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002d27d0(s32 path);
extern ps2_u128 av1_fn_001c8ad0(s32 path, f32 distance);

/* Sum of the xyz lanes of a product. */
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 sum;
    ps2_u128 p;
    f32 f;
    PS2_VU0J_V3(mul, xyzw, p, a, b);
    PS2_VU0J_ONE(sum);
    PS2_VU0J_ADDAY_MADDZK(sum, p);
    PS2_VU0J_QMFC2(f, sum);
    return f;
}

/* True when dir points towards the end of the path that distance has run past. */
s32 func_001C8B88(s32 path, ps2_u128 dir, f32 distance) {
    s32 result = 0;

    if (distance < 0.0f || distance > av1_fn_002d27d0(path)) {
        ps2_u128 tangent = av1_fn_001c8ad0(path, distance);

        if (distance < 0.0f) PS2_VU0J_V3_VF0(sub, xyzw, tangent, tangent);
        if (dot(dir, tangent) > 0.0f) result = 1;
    }
    return result;
}
