#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;
typedef struct { f32 sine, cosine; } SineCosine;
typedef struct {
    u8 pad00[0x10];
    ps2_u128 position;  /* 0x10 */
    f32 pitch;          /* 0x20: degrees */
    f32 turn;           /* 0x24: degrees */
} View;

extern f32 av1_g_0042b860; /* degrees to radians */
extern u8 av1_g_700023d0[];
extern void av1_fn_002269d0(const void *from, const void *to, void *out, s32 a3);

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* m = m * by */
static __inline__ void multiply_by(Matrix *m, const Matrix *by) {
    ps2_u128 *p = (ps2_u128 *)(void *)m;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)by;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    p[0] = a0;
    p[1] = a1;
    p[2] = a2;
    p[3] = a3;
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

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
/* A point turned and moved by a matrix. */
static __inline__ ps2_u128 transform_point(const Matrix *m, ps2_u128 v) {
    const ps2_u128 *row = (const ps2_u128 *)(const void *)m;
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, v, row[0], row[1], row[2], row[3]);
    return r;
}

static __inline__ void rotate_y(Matrix *m, f32 angle) { Matrix step; set_rotation_y(&step, angle); multiply_by(m, &step); }

/* Sets up a view from its position towards the point one unit ahead of it. */
void func_00228BF0(const View *self, s32 a1) {
    Matrix m;
    ps2_u128 ahead;
    set_rotation_x(&m, self->pitch * av1_g_0042b860);
    rotate_y(&m, self->turn * av1_g_0042b860);
    ahead = transform_point(&m, vec_make(0.0f, 0.0f, 1.0f));
    ahead = vec_add(ahead, self->position);
    av1_fn_002269d0(&self->position, &ahead, av1_g_700023d0, a1);
}
