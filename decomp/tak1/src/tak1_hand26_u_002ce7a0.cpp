#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 kind;
    f32 height; /* 0x04 */
} Plane;

typedef struct {
    f32 x, y, z;
} Vec3;

static inline f32 vec_x(const ps2_u128 &v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(const ps2_u128 &v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(const ps2_u128 &v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* The low lane, where the sums of the vector unit end up. */
static inline f32 low_lane(const ps2_u128 &v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }

static inline ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
/* from.x + d and from.y + d */
static inline f32 plus_x(const ps2_u128 &v, f32 d) {
    ps2_u128 r;
    PS2_VU0J_QMTC2(r, d);
    PS2_VU0J_VBC(add, x, x, r, v, r);
    return low_lane(r);
}
static inline f32 plus_y(const ps2_u128 &v, f32 d) {
    ps2_u128 r;
    PS2_VU0J_QMTC2(r, d);
    PS2_VU0J_VBC(add, y, x, r, r, v);
    return low_lane(r);
}

/* Where the line from `from` to `to` crosses the horizontal plane; also returns the end point. */
extern "C" s32 func_002CE7A0(const Plane *plane, ps2_u128 from, ps2_u128 to, ps2_u128 *hit, ps2_u128 *end) {
    ps2_u128 delta, rise;
    Vec3 step;
    f32 t;
    f32 x, y;

    PS2_VU0J_V3(sub, xyzw, delta, to, from);
    step.x = vec_x(delta);
    step.y = vec_y(delta);
    step.z = vec_z(delta);
    PS2_VU0J_QMTC2(rise, plane->height);
    PS2_VU0J_VBC(sub, z, x, rise, rise, from);
    PS2_MMI_W0_F(t, rise);
    t /= step.z;
    x = step.x * t;
    y = step.y * t;
    *hit = vec3(plus_x(from, x), plus_y(from, y), plane->height);
    *end = to;
    return 1;
}
