#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;

extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 color); /* draws a line */

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 transform_point(ps2_u128 p, const Matrix *m) {
    ps2_u128 r0 = m->row[0], r1 = m->row[1], r2 = m->row[2], r3 = m->row[3], r;
    PS2_VU0J_MATMUL_POINT(r, p, r0, r1, r2, r3);
    return r;
}
/* What the C++ compiler leaves of an array of objects with an empty constructor. */
static __inline__ void construct(s32 count) {
    s32 i;
    for (i = count - 1; i != -1; i--) {
    }
}

/* Draws the twelve edges of the box from `low` to `high`, placed by a matrix. */
void func_002858D0(ps2_u128 low, ps2_u128 high, const Matrix *placement, s32 color) {
    ps2_u128 corners[8];
    f32 x0, y0, z0, x1, y1, z1;
    s32 i;

    construct(8);
    x0 = lane_x(low);
    y0 = lane_y(low);
    z0 = lane_z(low);
    x1 = lane_x(high);
    y1 = lane_y(high);
    z1 = lane_z(high);
    corners[0] = vector(x0, y0, z0);
    corners[1] = vector(x1, y0, z0);
    corners[2] = vector(x0, y1, z0);
    corners[3] = vector(x1, y1, z0);
    corners[4] = vector(x0, y0, z1);
    corners[5] = vector(x1, y0, z1);
    corners[6] = vector(x0, y1, z1);
    corners[7] = vector(x1, y1, z1);
    for (i = 0; i < 8; i++) corners[i] = transform_point(corners[i], placement);
    av1_fn_002855b0(corners[0], corners[1], color);
    av1_fn_002855b0(corners[1], corners[3], color);
    av1_fn_002855b0(corners[3], corners[2], color);
    av1_fn_002855b0(corners[2], corners[0], color);
    av1_fn_002855b0(corners[4], corners[5], color);
    av1_fn_002855b0(corners[5], corners[7], color);
    av1_fn_002855b0(corners[7], corners[6], color);
    av1_fn_002855b0(corners[6], corners[4], color);
    av1_fn_002855b0(corners[0], corners[4], color);
    av1_fn_002855b0(corners[1], corners[5], color);
    av1_fn_002855b0(corners[2], corners[6], color);
    av1_fn_002855b0(corners[3], corners[7], color);
}
