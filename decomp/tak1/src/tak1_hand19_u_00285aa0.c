#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 colour); /* draws a line */
extern void av1_fn_002855e8(ps2_u128 at, s32 colour, f32 size);       /* draws a point */

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 n, r;
    PS2_VU0J_QMTC2(n, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, n);
    return r;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

/* Draws a ray: a line of the given length, with a point at its end. */
void func_00285AA0(ps2_u128 from, ps2_u128 direction, s32 colour, f32 length) {
    ps2_u128 to = vec_add(from, vec_scale(direction, length));

    av1_fn_002855b0(from, to, colour);
    av1_fn_002855e8(to, colour, 0.05f);
}
