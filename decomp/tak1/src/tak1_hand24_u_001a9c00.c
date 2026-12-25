#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860; /* degrees to radians */
extern f32 av1_gp_00425688;
extern void av1_fn_001acec8(s32 self, s32 target, s32 out, f32 distance);

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct { ps2_u128 v; } Vector;

typedef struct { f32 sine, cosine; } SineCosine;

typedef struct {
    u8 pad_000[0x14];
    s32 flags;           /* 0x014 */
    u8 pad_018[0x28];
    ps2_u128 position;   /* 0x040 */
    u8 pad_050[0x40];
    Vector offset;       /* 0x090 */
    u8 pad_0a0[0x84];
    f32 heading;         /* 0x124: degrees */
    u8 pad_128[0x18];
    f32 radius;          /* 0x140 */
} Camera;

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

/* Rotation about z, then x, then y. */
static __inline__ void set_rotation(Matrix *r, ps2_u128 angles) {
    Matrix x, y, z, tilt;
    set_rotation_x(&x, vec_x(angles));
    set_rotation_y(&y, vec_y(angles));
    set_rotation_z(&z, vec_z(angles));
    multiply(&tilt, &x, &z);
    multiply(r, &y, &tilt);
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, sum;
    f32 length;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_ADDAY_H(acc, v);
    PS2_VU0J_MADDZ_H(sum, one, acc, v);
    PS2_VU0J_QMFC2(length, sum);
    return length;
}

static __inline__ ps2_u128 transform(const Matrix *m, ps2_u128 v) {
    const ps2_u128 *q = (const ps2_u128 *)(const void *)m;
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT_H(r, v, q[0], q[1], q[2], q[3]);
    return r;
}

/* v.y = height + a.y + b.y */
static __inline__ void vec_set_height(Vector *p, f32 height, const Vector *a, const Vector *b) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, height);
    PS2_VU0J_VBC(add, y, x, y, y, a->v);
    PS2_VU0J_VBC(add, y, x, y, y, b->v);
    PS2_VU0J_VBCK_VF0(add, x, y, p->v, y);
}

static __inline__ void vec_add_x(Vector *p, ps2_u128 d) {
    PS2_VU0J_VBCK(add, x, x, d, p->v, d);
    PS2_VU0J_VBCK_VF0(add, x, x, p->v, d);
}

static __inline__ void vec_add_z(Vector *p, ps2_u128 d) {
    PS2_VU0J_VBCK(add, z, z, d, p->v, d);
    PS2_VU0J_VBCK_VF0(add, z, z, p->v, d);
}

/* Square of the distance between two points. */
static __inline__ f32 distance_squared(ps2_u128 b, ps2_u128 a) {
    return length_squared(vec_sub(a, b));
}

/* Place of a camera that follows a target, turned by the pitch and the heading; it moves up when the target is close. */
void func_001A9C00(Camera *self, const Vector *target, Vector *out, s32 keep, f32 distance, f32 heading, f32 height, f32 reach) {
    Matrix turn;
    ps2_u128 angles, arm;
    if (self->radius * self->radius * 0.7f > distance_squared(target->v, self->position) &&
        (self->flags & 0x01180200) == 0) {
        self->flags |= 0x00400000;
        height = 0.8f;
    } else {
        self->flags &= ~0x00400000;
    }
    arm = vec_make(0.0f, height, distance);
    angles = vec_make(0.0f, (heading + self->heading) * av1_g_0042b860, 0.0f);
    set_rotation(&turn, angles);
    out->v = transform(&turn, arm);
    out->v = vec_add(out->v, target->v);
    vec_set_height(out, height, target, &self->offset);
    if (av1_gp_00425688 == 0.0f && keep == 0) {
        av1_fn_001acec8(PS2_ADDR(self), PS2_ADDR(target), PS2_ADDR(out), reach);
        vec_add_x(out, self->offset.v);
        vec_add_z(out, self->offset.v);
    }
}
