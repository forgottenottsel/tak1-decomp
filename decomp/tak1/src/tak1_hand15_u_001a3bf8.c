#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001a4da0(s32 path);

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ f32 length_squared(ps2_u128 v) { return dot(v, v); }

/* Is the point closer than the radius to the object's current path point? */
s32 func_001A3BF8(s32 object, ps2_u128 point, f32 radius) {
    const ps2_u128 *target = (const ps2_u128 *)PS2_PTR(av1_fn_001a4da0(object + 0x4b0));
    return length_squared(minus(*target, point)) < radius * radius;
}
