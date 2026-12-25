#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 sin, cos;
} SinCos;

typedef union {
    ps2_u128 row[4];
    f32 m[4][4];
} Matrix;

enum { CORNERS = 12, HALF_TURN = 6 };

extern const f32 av1_gp_0042b840; /* pi */
extern const f32 av1_g_0042b848; /* half pi */
extern u8 av1_g_00436870[]; /* twelve points on a circle of radius 1 */

extern void av1_fn_003340c8(const void *matrix, const void *points, void *out, s32 count);
extern void av1_fn_00251538(const ps2_u128 *from, const ps2_u128 *to, s32 color);

/* Sine and cosine from the VU0 microprogram at 0xd0. */
static __inline__ void sin_cos(SinCos *out, f32 angle) {
    PS2_VU0J_MICRO2(out->sin, out->cos, 0xd0, angle);
}

static __inline__ void matrix_rotate_x(Matrix *to, f32 angle) {
    SinCos a;
    sin_cos(&a, angle);
    to->m[0][0] = 1.0f;
    to->m[0][1] = 0.0f;
    to->m[0][2] = 0.0f;
    to->m[0][3] = 0.0f;
    to->m[1][0] = 0.0f;
    to->m[1][1] = a.cos;
    to->m[1][2] = a.sin;
    to->m[1][3] = 0.0f;
    to->m[2][0] = 0.0f;
    to->m[2][1] = -a.sin;
    to->m[2][2] = a.cos;
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}

static __inline__ void matrix_rotate_y(Matrix *to, f32 angle) {
    SinCos a;
    sin_cos(&a, angle);
    to->m[0][0] = a.cos;
    to->m[0][1] = 0.0f;
    to->m[0][2] = -a.sin;
    to->m[0][3] = 0.0f;
    to->m[1][0] = 0.0f;
    to->m[1][1] = 1.0f;
    to->m[1][2] = 0.0f;
    to->m[1][3] = 0.0f;
    to->m[2][0] = a.sin;
    to->m[2][1] = 0.0f;
    to->m[2][2] = a.cos;
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}

static __inline__ void matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b) {
    ps2_u128 x = a->row[0], y = a->row[1], z = a->row[2], w = a->row[3];
    ps2_u128 bx = b->row[0], by = b->row[1], bz = b->row[2], bw = b->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(x, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(y, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(z, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(w, bx, by, bz, bw);
    out->row[0] = x;
    out->row[1] = y;
    out->row[2] = z;
    out->row[3] = w;
}

static __inline__ void matrix_scale(Matrix *to, f32 by) {
    Matrix scale;
    scale.m[0][0] = by;
    scale.m[0][1] = 0.0f;
    scale.m[0][2] = 0.0f;
    scale.m[0][3] = 0.0f;
    scale.m[1][0] = 0.0f;
    scale.m[1][1] = by;
    scale.m[1][2] = 0.0f;
    scale.m[1][3] = 0.0f;
    scale.m[2][0] = 0.0f;
    scale.m[2][1] = 0.0f;
    scale.m[2][2] = by;
    scale.m[2][3] = 0.0f;
    scale.m[3][0] = 0.0f;
    scale.m[3][1] = 0.0f;
    scale.m[3][2] = 0.0f;
    scale.m[3][3] = 1.0f;
    matrix_multiply(to, to, &scale);
}

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void matrix_move(Matrix *to, ps2_u128 position) {
    PS2_MMI_SW_W0(&to->m[3][0], position);
    to->m[3][1] = vec_y(position);
    to->m[3][2] = vec_z(position);
}

/* A new point is left as it is. */
static __inline__ void point_construct(ps2_u128 *point) { (void)point; }

/* Draws a wire sphere: six circles through the poles and one around the middle. */
void func_002517A0(const ps2_u128 *center, s32 color, f32 radius) {
    Matrix placed;
    ps2_u128 points[CORNERS];
    s32 circle, n;
    u32 i;

    for (n = CORNERS - 1; n != -1; n--) point_construct(&points[n]);
    for (circle = 0; circle < HALF_TURN + 1; circle++) {
        switch (circle) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            matrix_rotate_y(&placed, av1_gp_0042b840 * (f32)circle * (1.0f / HALF_TURN));
            break;
        case HALF_TURN:
            matrix_rotate_x(&placed, av1_g_0042b848);
            break;
        }
        matrix_scale(&placed, radius);
        matrix_move(&placed, *center);
        av1_fn_003340c8(&placed, av1_g_00436870, points, CORNERS);
        for (i = 0; i < CORNERS - 1; i++) av1_fn_00251538(&points[i], &points[i + 1], color);
        av1_fn_00251538(&points[i], &points[0], color);
    }
}
