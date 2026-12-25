#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 min, max; } Box;
typedef struct { ps2_u128 row[4]; } Matrix;

extern void av1_fn_00289478(void *box);                  /* empties a box */
extern void av1_fn_002894c0(void *box, ps2_u128 point);  /* makes a box take in a point */

static __inline__ ps2_u128 load(const Vec3 *from) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED_SEP(v, from);
    return v;
}
static __inline__ void set_x(ps2_u128 *v, f32 x) { PS2_VU0J_SETI_K(x, *v, x); }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void set_z(ps2_u128 *v, f32 z) { PS2_VU0J_SETI_K(z, *v, z); }
static __inline__ ps2_u128 transform_point(const Matrix *m, ps2_u128 p) {
    ps2_u128 v;
    PS2_VU0J_MATMUL_POINT_H(v, p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return v;
}

/* Makes `out` the box around another box after a transform, by taking in its corners.
 * The game takes in two of them twice, and never the two with the greatest y and the smallest z. */
void func_00289908(const Box *box, Box *out, const Matrix *matrix) {
    const Vec3 *min = &box->min, *max = &box->max;
    ps2_u128 corner;

    av1_fn_00289478(out);
    corner = load(min);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_z(&corner, max->z);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_y(&corner, min->y);
    set_z(&corner, max->z);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_y(&corner, max->y);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_x(&corner, max->x);
    set_y(&corner, min->y);
    set_z(&corner, min->z);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_z(&corner, max->z);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_y(&corner, min->y);
    set_z(&corner, max->z);
    av1_fn_002894c0(out, transform_point(matrix, corner));
    set_y(&corner, max->y);
    av1_fn_002894c0(out, transform_point(matrix, corner));
}
