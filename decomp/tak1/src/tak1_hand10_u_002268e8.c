#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[4][4]; } Matrix4;

extern void av1_fn_00226860(const void *right, const void *up, const void *front, const void *eye, void *moved);

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }

static __inline__ void matrix_set(Matrix4 *out, ps2_u128 right, ps2_u128 up, ps2_u128 front, ps2_u128 moved) {
    f32 right_y = lane_y(right);
    f32 up_y = lane_y(up);
    f32 front_y = lane_y(front);
    f32 right_z = lane_z(right);
    f32 up_z = lane_z(up);
    f32 front_z = lane_z(front);
    f32 moved_y = lane_y(moved);
    f32 moved_z = lane_z(moved);
    PS2_MMI_SW_W0(&out->m[0][0], right);
    PS2_MMI_SW_W0(&out->m[0][1], up);
    PS2_MMI_SW_W0(&out->m[0][2], front);
    out->m[0][3] = 0.0f;
    out->m[1][0] = right_y;
    out->m[1][1] = up_y;
    out->m[1][2] = front_y;
    out->m[1][3] = 0.0f;
    out->m[2][0] = right_z;
    out->m[2][1] = up_z;
    out->m[2][2] = front_z;
    out->m[2][3] = 0.0f;
    PS2_MMI_SW_W0(&out->m[3][0], moved);
    out->m[3][1] = moved_y;
    out->m[3][2] = moved_z;
    out->m[3][3] = 1.0f;
}

/* Builds the view matrix of a camera from its axes and its position. */
void func_002268E8(const ps2_u128 *right, const ps2_u128 *up, const ps2_u128 *front, const ps2_u128 *eye, Matrix4 *out) {
    ps2_u128 moved;
    av1_fn_00226860(right, up, front, eye, &moved);
    matrix_set(out, *right, *up, *front, moved);
}
