#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x10];
    u8 use_height;
} Metric_2d27e8;

/* One lane of a vector as a float. */
static __inline__ f32 lane_x(ps2_u128 v) { f32 r; PS2_VU0J_QMFC2(r, v); return r; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 r; PS2_MMI_PROT3W_W1_NV(r, v); return r; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 r; PS2_MMI_PEXTUW_Z_W2_NV(r, v); return r; }

/* a - b in x, y and z, rebuilt lane by lane. */
static __inline__ ps2_u128 vec_sub(const ps2_u128 *pa, const ps2_u128 *pb) {
    ps2_u128 a = *pa, b = *pb;
    ps2_u128 r, dx, dy, dz;
    f32 x, y, z;

    PS2_VU0J_VBC(sub, x, x, dx, a, b);
    x = lane_x(dx);
    PS2_VU0J_VBC(sub, y, y, dy, a, b);
    y = lane_y(dy);
    PS2_VU0J_VBC(sub, z, z, dz, a, b);
    z = lane_z(dz);
    PS2_MMI_PEXTLW_NV(r, z, x);
    PS2_MMI_PEXTLW_NV(r, y, r);
    return r;
}

static __inline__ f32 dot3(ps2_u128 v) {
    ps2_u128 xx, yy;
    f32 r;

    PS2_VU0J_VBC(mul, x, x, xx, v, v);
    PS2_VU0J_VBC(mul, y, y, yy, v, v);
    PS2_VU0J_VBCK(add, y, x, xx, xx, yy);
    PS2_VU0J_VBCK(mul, z, z, v, v, v);
    PS2_VU0J_VBCK(add, z, x, xx, xx, v);
    PS2_VU0J_QMFC2(r, xx);
    return r;
}

/* Squared distance between two points, ignoring height unless the metric uses it. */
f32 func_002D27E8(Metric_2d27e8 *self, const ps2_u128 *from, const ps2_u128 *to) {
    ps2_u128 d = vec_sub(to, from);

    if (!self->use_height) {
        PS2_VU0J_SETI_K(y, d, 0.0f);
    }
    return dot3(d);
}
