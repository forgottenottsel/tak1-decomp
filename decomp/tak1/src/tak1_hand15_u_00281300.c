#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b848; /* half pi */

typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;

typedef struct {
    u8 pad000[0x15c];
    f32 width;          /* 0x15c */
    f32 height;         /* 0x160 */
    u8 pad164[0xac];
    Matrix view;        /* 0x210 */
} Emitter;

typedef struct {
    Matrix matrix;      /* 0x00 */
    u8 pad40[0xc];
    s32 emitter;        /* 0x4c */
    ps2_u128 position;  /* 0x50 */
    ps2_u128 offset;    /* 0x60 */
    f32 angle;          /* 0x70 */
    u8 pad74[0xc];
    f32 scale;          /* 0x80 */
} Particle;

typedef struct { f32 sine, cosine; } SineCosine;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
static __inline__ ps2_u128 vec_negated(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }

/* A point turned and moved by a matrix. */
static __inline__ ps2_u128 transform_point(const Matrix *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0] + m->m[3][0],
                    x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1] + m->m[3][1],
                    x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2] + m->m[3][2]);
}

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* Identity: each row is the one below it rotated by a lane, from vf0 = (0,0,0,1). */
static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_SQC2(x, 0, m);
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

static __inline__ void set_scale(Matrix *r, f32 x, f32 y, f32 z) {
    r->m[0][0] = x;    r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = y;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = z;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}

static __inline__ void set_translation(Matrix *r, ps2_u128 by, f32 y, f32 z) {
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    PS2_MMI_SW_W0(&r->m[3][0], by);
    r->m[3][1] = y;
    r->m[3][2] = z;
    r->m[3][3] = 1.0f;
}

static __inline__ void rotate_x(Matrix *m, f32 angle) { Matrix step; set_rotation_x(&step, angle); multiply_by(m, &step); }
static __inline__ void rotate_y(Matrix *m, f32 angle) { Matrix step; set_rotation_y(&step, angle); multiply_by(m, &step); }
static __inline__ void scale(Matrix *m, f32 x, f32 y, f32 z) { Matrix step; set_scale(&step, x, y, z); multiply_by(m, &step); }
static __inline__ void translate(Matrix *m, ps2_u128 by) { Matrix step; set_translation(&step, by, vec_y(by), vec_z(by)); multiply_by(m, &step); }

static __inline__ void copy(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0];
    to->m[3][1] = from->m[3][1];
    to->m[3][2] = from->m[3][2];
    to->m[3][3] = from->m[3][3];
}

/* Works out how a particle's texture is laid on the ground: seen from its emitter, sized, turned and moved. */
void func_00281300(Particle *self) {
    const Emitter *emitter = (const Emitter *)PS2_PTR(self->emitter);
    Matrix m;
    f32 grown;
    if (self->emitter == 0) return;
    set_identity(&m);
    rotate_x(&m, av1_g_0042b848);
    translate(&m, vec_negated(transform_point(&emitter->view, self->position)));
    scale(&m, emitter->width, 1.0f, emitter->height);
    grown = 1.0f / self->scale;
    scale(&m, grown, grown, grown);
    rotate_y(&m, self->angle);
    translate(&m, self->offset);
    rotate_x(&m, -av1_g_0042b848);
    copy(&self->matrix, &m);
}
