/* Built with -fno-regmove, judged from the code: retail copies the offset before its height is set.
 * It matches only with that flag. The nearest functions known to break under it, 0x203a00 and 0x22de50, lie outside this file. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_002274a8(void *out, const void *forward);
}
typedef struct { f32 m[3][3]; } Matrix3;
typedef struct {
    u8 pad00[0x20];
    ps2_u128 offset; /* 0x20 */
} View;

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 xz;
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(v, y, xz);
    return v;
}
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}
static __inline__ void set_identity(Matrix3 *r) {
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f;
}
static __inline__ const Matrix3 *set_rotation_x(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;
    return r;
}
/* m = m * by */
static __inline__ void multiply_by(Matrix3 *m, const Matrix3 *by) {
    Matrix3 product;
    product.m[0][0] = m->m[0][0] * by->m[0][0] + m->m[0][1] * by->m[1][0] + m->m[0][2] * by->m[2][0];
    product.m[0][1] = m->m[0][0] * by->m[0][1] + m->m[0][1] * by->m[1][1] + m->m[0][2] * by->m[2][1];
    product.m[0][2] = m->m[0][0] * by->m[0][2] + m->m[0][1] * by->m[1][2] + m->m[0][2] * by->m[2][2];
    product.m[1][0] = m->m[1][0] * by->m[0][0] + m->m[1][1] * by->m[1][0] + m->m[1][2] * by->m[2][0];
    product.m[1][1] = m->m[1][0] * by->m[0][1] + m->m[1][1] * by->m[1][1] + m->m[1][2] * by->m[2][1];
    product.m[1][2] = m->m[1][0] * by->m[0][2] + m->m[1][1] * by->m[1][2] + m->m[1][2] * by->m[2][2];
    product.m[2][0] = m->m[2][0] * by->m[0][0] + m->m[2][1] * by->m[1][0] + m->m[2][2] * by->m[2][0];
    product.m[2][1] = m->m[2][0] * by->m[0][1] + m->m[2][1] * by->m[1][1] + m->m[2][2] * by->m[2][1];
    product.m[2][2] = m->m[2][0] * by->m[0][2] + m->m[2][1] * by->m[1][2] + m->m[2][2] * by->m[2][2];
    m->m[0][0] = product.m[0][0]; m->m[0][1] = product.m[0][1]; m->m[0][2] = product.m[0][2];
    m->m[1][0] = product.m[1][0]; m->m[1][1] = product.m[1][1]; m->m[1][2] = product.m[1][2];
    m->m[2][0] = product.m[2][0]; m->m[2][1] = product.m[2][1]; m->m[2][2] = product.m[2][2];
}
static __inline__ void rotate_x(Matrix3 *m, f32 angle) { Matrix3 step; multiply_by(m, set_rotation_x(&step, angle)); }
static __inline__ ps2_u128 turned(ps2_u128 v, const Matrix3 *m) {
    return vec_make(lane_x(v) * m->m[0][0] + lane_y(v) * m->m[1][0] + lane_z(v) * m->m[2][0],
                    lane_x(v) * m->m[0][1] + lane_y(v) * m->m[1][1] + lane_z(v) * m->m[2][1],
                    lane_x(v) * m->m[0][2] + lane_y(v) * m->m[1][2] + lane_z(v) * m->m[2][2]);
}

static __inline__ f32 clamped(f32 v, f32 low, f32 high) {
    PS2_FPU_MAX_S(v, v, low);
    PS2_FPU_MIN_S(v, v, high);
    return v;
}
static __inline__ ps2_u128 negated(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }

/* Turns a view up or down about its own side axis; it never looks further down than -0.6 or up than 0.7. */
extern "C" void func_002280B0(View *self, f32 angle) {
    Matrix3 facing;
    Matrix3 m;
    ps2_u128 back = negated(self->offset);
    ps2_u128 offset;
    av1_fn_002274a8(&facing, &back);
    set_identity(&m);
    rotate_x(&m, angle);
    offset = turned(turned(vec_make(0.0f, 0.0f, -1.0f), &m), &facing);
    self->offset = with_y(offset, clamped(lane_y(offset), -0.6f, 0.7f));
}
