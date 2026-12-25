#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x, y, z, w;
} Row;

typedef struct {
    Row x_axis, y_axis, z_axis;
    Row position;
} Matrix;

extern void av1_fn_00240070(s32 pair, ps2_u128 center, ps2_u128 half, s32 other, s32 first_side);

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Rows of a matrix. */
static __inline__ ps2_u128 matrix_x(const Matrix *m) { return vec_make(m->x_axis.x, m->x_axis.y, m->x_axis.z); }
static __inline__ ps2_u128 matrix_y(const Matrix *m) { return vec_make(m->y_axis.x, m->y_axis.y, m->y_axis.z); }
static __inline__ ps2_u128 matrix_z(const Matrix *m) { return vec_make(m->z_axis.x, m->z_axis.y, m->z_axis.z); }
static __inline__ ps2_u128 matrix_position(const Matrix *m) { return vec_make(m->position.x, m->position.y, m->position.z); }

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* A lane of a vector, moved to x. */
static __inline__ ps2_u128 lane_y(ps2_u128 v) { ps2_u128 r; PS2_VU0J_VBC_VF0(add, y, x, r, v); return r; }
static __inline__ ps2_u128 lane_z(ps2_u128 v) { ps2_u128 r; PS2_VU0J_VBC_VF0(add, z, x, r, v); return r; }

static __inline__ ps2_u128 vec_scale(ps2_u128 v, ps2_u128 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v, by); return r; }

/* Tests the twelve edges of a turned box, each given by its middle and half its length, against the other box of the pair. */
void func_0023FD98(s32 pair, const Matrix *box, ps2_u128 size, s32 other, s32 first_side) {
    ps2_u128 x, y, z, center;
    ps2_u128 above, below, right, left;

    x = vec_scale(matrix_x(box), size);
    y = vec_scale(matrix_y(box), lane_y(size));
    z = vec_scale(matrix_z(box), lane_z(size));
    center = matrix_position(box);
    above = vec_add(center, y);
    av1_fn_00240070(pair, vec_add(above, z), x, other, first_side);
    av1_fn_00240070(pair, vec_sub(above, z), x, other, first_side);
    below = vec_sub(center, y);
    av1_fn_00240070(pair, vec_add(below, z), x, other, first_side);
    av1_fn_00240070(pair, vec_sub(below, z), x, other, first_side);
    right = vec_add(center, x);
    av1_fn_00240070(pair, vec_add(right, z), y, other, first_side);
    av1_fn_00240070(pair, vec_sub(right, z), y, other, first_side);
    av1_fn_00240070(pair, vec_add(right, y), z, other, first_side);
    av1_fn_00240070(pair, vec_sub(right, y), z, other, first_side);
    left = vec_sub(center, x);
    av1_fn_00240070(pair, vec_add(left, z), y, other, first_side);
    av1_fn_00240070(pair, vec_sub(left, z), y, other, first_side);
    av1_fn_00240070(pair, vec_add(left, y), z, other, first_side);
    av1_fn_00240070(pair, vec_sub(left, y), z, other, first_side);
}
