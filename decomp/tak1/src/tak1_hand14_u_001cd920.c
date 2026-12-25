#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860; /* degrees to radians */

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct { u8 pad_00[0x50]; f32 axes[3][3]; } Frame;

typedef struct {
    s32 frame;          /* Frame */
    u8 pad_0004[0x1054];
    f32 tilt[3];        /* 0x1058, degrees about x, y and z */
} Walker;

typedef struct { f32 sine, cosine; } SineCosine;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}

static __inline__ void copy_rows(Matrix *to, const Matrix *from) {
    ps2_u128 *t = (ps2_u128 *)(void *)to;
    const ps2_u128 *f = (const ps2_u128 *)(const void *)from;
    t[0] = f[0];
    t[1] = f[1];
    t[2] = f[2];
    t[3] = f[3];
}

static __inline__ void copy(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0]; to->m[0][1] = from->m[0][1]; to->m[0][2] = from->m[0][2]; to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0]; to->m[1][1] = from->m[1][1]; to->m[1][2] = from->m[1][2]; to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0]; to->m[2][1] = from->m[2][1]; to->m[2][2] = from->m[2][2]; to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0]; to->m[3][1] = from->m[3][1]; to->m[3][2] = from->m[3][2]; to->m[3][3] = from->m[3][3];
}

static __inline__ void pre_multiply(Matrix *m, const Matrix *by) {
    Matrix moved;
    Matrix product;
    multiply(&product, by, m);
    copy_rows(&moved, &product);
    copy(m, &moved);
}

static __inline__ void set_rotation_x(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;    r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void set_rotation_y(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;   r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

/* A 3x3 rotation as a 4x4 matrix without translation. */
static __inline__ void from_axes(Matrix *m, const f32 *axes) {
    m->m[0][0] = axes[0]; m->m[0][1] = axes[1]; m->m[0][2] = axes[2]; m->m[0][3] = 0.0f;
    m->m[1][0] = axes[3]; m->m[1][1] = axes[4]; m->m[1][2] = axes[5]; m->m[1][3] = 0.0f;
    m->m[2][0] = axes[6]; m->m[2][1] = axes[7]; m->m[2][2] = axes[8]; m->m[2][3] = 0.0f;
    m->m[3][0] = 0.0f;    m->m[3][1] = 0.0f;    m->m[3][2] = 0.0f;    m->m[3][3] = 1.0f;
}

/* The walker's orientation with its tilt applied. */
void func_001CD920(const Walker *self, Matrix *out) {
    Matrix turn;
    ps2_u128 angles = vec_make(self->tilt[0] * av1_g_0042b860, self->tilt[1] * av1_g_0042b860,
                               self->tilt[2] * av1_g_0042b860);
    from_axes(out, ((const Frame *)PS2_PTR(self->frame))->axes[0]);
    set_rotation_x(&turn, vec_x(angles));
    pre_multiply(out, &turn);
    set_rotation_z(&turn, vec_z(angles));
    pre_multiply(out, &turn);
    set_rotation_y(&turn, vec_y(angles));
    pre_multiply(out, &turn);
}
