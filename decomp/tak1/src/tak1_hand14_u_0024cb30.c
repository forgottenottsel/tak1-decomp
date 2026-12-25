#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042cf28; /* largest float: never */

/* A cube around a centre. */
typedef struct {
    f32 center[3]; /* 0x00 */
    f32 half_size; /* 0x0c */
} Cube;

typedef struct {
    u8 value;
} Flag;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_NV(v, v); PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(v, v); PS2_MMI_W0_F(f, v); return f; }

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

/* Distance of a coordinate from the same lane of a point. */
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ f32 minus_x(f32 a, ps2_u128 point) { ps2_u128 v; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, x, x, v, v, point); return lane_x(v); }
static __inline__ f32 minus_y(f32 a, ps2_u128 point) { ps2_u128 v; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, y, x, v, v, point); return lane_x(v); }
static __inline__ f32 minus_z(f32 a, ps2_u128 point) { ps2_u128 v; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, z, x, v, v, point); return lane_x(v); }

static __inline__ f32 f32_min(f32 a, f32 b) { PS2_FPU_MIN_S(a, a, b); return a; }
static __inline__ Flag is_zero(f32 f) { Flag flag; flag.value = __builtin_fabsf(f) < 1e-7f; return flag; }

/* The part of a segment after which it reaches a side; never when it runs along that side. */
static __inline__ f32 time_x(f32 side, ps2_u128 start, ps2_u128 step) {
    f32 speed;
    PS2_MMI_W0_F(speed, step);
    if (is_zero(speed).value) return av1_gp_0042cf28;
    return minus_x(side, start) / speed;
}

static __inline__ f32 time_y(f32 side, ps2_u128 start, ps2_u128 step) {
    f32 speed;
    PS2_MMI_PROT3W_W1_NV(speed, step);
    if (is_zero(speed).value) return av1_gp_0042cf28;
    return minus_y(side, start) / speed;
}

static __inline__ f32 time_z(f32 side, ps2_u128 start, ps2_u128 step) {
    f32 speed;
    PS2_MMI_PEXTUW_Z_W2_NV(speed, step);
    if (is_zero(speed).value) return av1_gp_0042cf28;
    return minus_z(side, start) / speed;
}

/* After which part of a segment that starts in a cube, grown by a radius, it leaves the cube. */
f32 func_0024CB30(const Cube *cube, ps2_u128 start, ps2_u128 end, f32 radius) {
    f32 size = cube->half_size + radius;
    ps2_u128 step = vec_sub(end, start);
    f32 side_x = vec_x(step) > 0.0f ? cube->center[0] + size : cube->center[0] - size;
    f32 side_y = vec_y(step) > 0.0f ? cube->center[1] + size : cube->center[1] - size;
    f32 side_z = vec_z(step) > 0.0f ? cube->center[2] + size : cube->center[2] - size;
    f32 leave_x = time_x(side_x, start, step);
    f32 leave_y = time_y(side_y, start, step);
    f32 leave_z = time_z(side_z, start, step);

    return f32_min(f32_min(leave_x, leave_y), leave_z);
}
