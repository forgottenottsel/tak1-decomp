#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}
static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, product, total;
    PS2_VU0J_ACC(acc);
    f32 result;
    PS2_VU0J_V3(mul, xyzw, product, a, b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_H(acc, product);
    PS2_VU0J_MADDZ_H(total, one, acc, product);
    PS2_VU0J_QMFC2(result, total);
    return result;
}

/* A vector of three numbers, not quad aligned. */
struct Vector3 {
    f32 x, y, z;

    ps2_u128 load() const { ps2_u128 q; PS2_MMI_LOAD_UNALIGNED(q, this); return q; }
    /* Returns the new value, which retail copies although nobody reads it. */
    Vector3 set(ps2_u128 q) {
        PS2_MMI_SW_W0(&x, q);
        y = lane_y(q);
        z = lane_z(q);
        return *this;
    }
};

/* Turns a direction into its reflection about a unit normal. */
extern "C" void func_002A7540(Vector3 *direction, ps2_u128 normal) {
    ps2_u128 back = scale(direction->load(), -1.0f);
    direction->set(sub(scale(normal, 2.0f * dot(normal, back)), back));
}
