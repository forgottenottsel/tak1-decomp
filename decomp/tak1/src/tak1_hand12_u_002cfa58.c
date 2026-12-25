#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

/* A box seen from above. */
typedef struct { f32 min_x, min_z, max_x, max_z; } Rect;

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

static __inline__ void to_vec3(Vec3 *out, ps2_u128 v) {
    f32 x, y, z;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }

static __inline__ ps2_u128 pack(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Distance of a coordinate from the same lane of a point, and the coordinate at an offset from it. */
static __inline__ f32 minus_x(f32 a, ps2_u128 point) { ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, x, x, r, v, point); return lane_x(r); }
static __inline__ f32 minus_z(f32 a, ps2_u128 point) { ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, z, x, r, v, point); return lane_x(r); }
static __inline__ f32 plus_y(f32 a, ps2_u128 point) { f32 f; ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(add, y, x, r, v, point); PS2_VU0J_QMFC2(f, r); return f; }
static __inline__ f32 x_plus(ps2_u128 point, f32 a) { f32 f; ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(add, x, x, r, point, v); PS2_VU0J_QMFC2(f, r); return f; }
static __inline__ f32 plus_z(f32 a, ps2_u128 point) { f32 f; ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(add, z, x, r, v, point); PS2_VU0J_QMFC2(f, r); return f; }

/* Clips a segment to the box: a segment that starts inside and ends beyond the high x and high z sides: the earlier crossing is the exit. */
s32 func_002CFA58(const Rect *box, ps2_u128 start, ps2_u128 end, ps2_u128 *out_start, ps2_u128 *out_end) {
    Vec3 d;
    f32 tx, tz;

    *out_start = start;
    to_vec3(&d, vec_sub(end, start));
    tx = minus_x(box->max_x, start) / d.x;
    tz = minus_z(box->max_z, start) / d.z;
    if (tx < tz) *out_end = pack(box->max_x, plus_y(d.y * tx, start), plus_z(d.z * tx, start));
    else *out_end = pack(x_plus(start, d.x * tz), plus_y(d.y * tz, start), box->max_z);
    return 1;
}
