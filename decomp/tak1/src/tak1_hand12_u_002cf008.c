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

static __inline__ f32 get_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 get_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }

static __inline__ u8 inside_z(const Rect *box, f32 z) {
    u8 inside = 0;
    if (box->min_z <= z && z <= box->max_z) inside = 1;
    return inside;
}

static __inline__ u8 inside_x(const Rect *box, f32 x) {
    u8 inside = 0;
    if (box->min_x <= x && x <= box->max_x) inside = 1;
    return inside;
}

/* Clips a segment that crosses the whole box from one corner to the other. It enters through the high x or the low z side,
 * whichever is crossed later (returns 0 if that point misses the box), and leaves through the low x or the high z side,
 * whichever is crossed earlier. */
s32 func_002CF008(const Rect *box, ps2_u128 start, ps2_u128 end, ps2_u128 *out_start, ps2_u128 *out_end) {
    Vec3 d;
    f32 tx, tz, leave_x, leave_z;
    u8 through_z;
    u8 inside;

    to_vec3(&d, vec_sub(end, start));
    tx = minus_x(box->max_x, start) / d.x;
    tz = minus_z(box->min_z, start) / d.z;
    if (tx > tz) {
        *out_start = pack(box->max_x, plus_y(d.y * tx, start), plus_z(d.z * tx, start));
        through_z = 0;
    } else {
        *out_start = pack(x_plus(start, d.x * tz), plus_y(d.y * tz, start), box->min_z);
        through_z = 1;
    }
    if (through_z == 0) inside = inside_z(box, get_z(*out_start));
    else inside = inside_x(box, get_x(*out_start));
    if (!inside) return 0;
    leave_x = minus_x(box->min_x, start) / d.x;
    leave_z = minus_z(box->max_z, start) / d.z;
    if (leave_x < leave_z) *out_end = pack(box->min_x, plus_y(d.y * leave_x, start), plus_z(d.z * leave_x, start));
    else *out_end = pack(x_plus(start, d.x * leave_z), plus_y(d.y * leave_z, start), box->max_z);
    return 1;
}
