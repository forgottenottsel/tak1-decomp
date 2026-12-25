#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002c07c8(s32 object, s32 matrix);

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct {
    s32 object;
    u8 pad_04[0xc];
    Matrix matrix;      /* 0x10 */
} Spinner;

typedef struct { f32 sine, cosine; } SineCosine;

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

static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void post_multiply(Matrix *m, const Matrix *by) {
    Matrix moved;
    Matrix product;
    multiply(&product, m, by);
    copy_rows(&moved, &product);
    copy(m, &moved);
}

/* Places the object at the matrix, turned about its own z axis. */
void func_0030B700(const Spinner *self, f32 angle) {
    if (self->object != 0) {
        Matrix turn;
        const Matrix *own = &self->matrix;
        set_rotation_z(&turn, angle);
        post_multiply(&turn, own);
        av1_fn_002c07c8(self->object, PS2_ADDR(&turn));
    }
}
