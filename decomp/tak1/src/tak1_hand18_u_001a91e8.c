#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 v; } Flag;

extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern f32 av1_gp_0042b840; /* pi */
extern f32 av1_gp_0042b844; /* two pi */
extern f32 av1_gp_0042b864; /* radians to degrees */

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ f32 minus_x(ps2_u128 v, f32 x) {
    ps2_u128 k;
    f32 r;
    PS2_VU0J_QMTC2(k, x);
    PS2_VU0J_VBC(sub, x, x, v, v, k);
    PS2_VU0J_QMFC2(r, v);
    return r;
}
static __inline__ f32 minus_z(ps2_u128 v, f32 z) {
    ps2_u128 k;
    ps2_u128 d;
    f32 r;
    PS2_VU0J_QMTC2(k, z);
    PS2_VU0J_VBC(sub, x, z, d, v, k);
    PS2_VU0J_VBC_VF0(add, z, x, d, d);
    PS2_VU0J_QMFC2(r, d);
    return r;
}
static __inline__ Flag is_at(const ps2_u128 *p, f32 x, f32 z) {
    ps2_u128 v = *p;
    Flag same;
    same.v = lane_x(v) == x && lane_z(v) == z;
    return same;
}
/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_gp_0042b840) a += av1_gp_0042b844;
    while (a > av1_gp_0042b840) a -= av1_gp_0042b844;
    return a;
}

/* Heading in degrees from a point on the ground to a position; 0 when they coincide. */
s32 func_001A91E8(const ps2_u128 *position, f32 *degrees, f32 x, f32 z) {
    if (is_at(position, x, z).v) return 0;
    *degrees = wrap_angle(av1_fn_0037cdc8(minus_x(*position, x), minus_z(*position, z)) + av1_gp_0042b840) * av1_gp_0042b864;
    return 1;
}
