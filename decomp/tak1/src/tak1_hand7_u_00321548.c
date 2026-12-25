#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Distance between two points on the ground (x and z), returned as float bits. */
static __inline__ s32 vec_dist_xz(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 d;
    f32 sq;
    f32 r;
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    PS2_MMI_W0_F(sq, d);
    PS2_FPU_SQRT_S(r, sq);
    return ((union { f32 f; s32 i; }){r}).i;
}

/* Virtual bounds() of the object at obj. */
static __inline__ s32 bounds_(s32 obj) {
    s32 vt = *(s32 *)PS2_PTR(obj);
    return PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 124))(obj + *(s16 *)PS2_PTR(vt + 120), obj);
}

/* How close the actor is to a point, counting the size of its bounds, capped at 4. */
f32 func_00321548(s32 a0, ps2_u128 *to, f32 base) {
    f32 d;
    PS2_FPU_MTC1(d, vec_dist_xz((ps2_u128 *)PS2_PTR(a0 + 0x40), to));
    d += *(f32 *)PS2_PTR(bounds_(a0 + 0x1f0) + 24) * 1.25f;
    d -= base;
    if (d > 4.0f) d = 4.0f;
    return d;
}
