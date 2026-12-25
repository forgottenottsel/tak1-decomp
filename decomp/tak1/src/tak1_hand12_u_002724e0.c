#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[3][3]; } Mat3;

typedef struct {
    u8 pad00[0x1c];
    Mat3 inverse_inertia;  /* 0x1c */
} Mass;

typedef struct {
    s32 pad00;
    s32 mass;              /* 0x04 */
    u8 pad08[0x38];
    Mat3 rotation;         /* 0x40 */
    u8 pad64[0x1c];
    ps2_u128 spin;         /* 0x80 */
    u8 pad90[0x60];
    u8 asleep;             /* 0xf0 */
} Body;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void mat3_transpose(Mat3 *out, const Mat3 *in) {
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = in->m[1][0];
    out->m[0][2] = in->m[2][0];
    out->m[1][0] = in->m[0][1];
    out->m[1][1] = in->m[1][1];
    out->m[1][2] = in->m[2][1];
    out->m[2][0] = in->m[0][2];
    out->m[2][1] = in->m[1][2];
    out->m[2][2] = in->m[2][2];
}

static __inline__ Mat3 mat3_mul(const Mat3 *a, const Mat3 *b) {
    Mat3 r;
    r.m[0][0] = a->m[0][0] * b->m[0][0] + a->m[0][1] * b->m[1][0] + a->m[0][2] * b->m[2][0];
    r.m[0][1] = a->m[0][0] * b->m[0][1] + a->m[0][1] * b->m[1][1] + a->m[0][2] * b->m[2][1];
    r.m[0][2] = a->m[0][0] * b->m[0][2] + a->m[0][1] * b->m[1][2] + a->m[0][2] * b->m[2][2];
    r.m[1][0] = a->m[1][0] * b->m[0][0] + a->m[1][1] * b->m[1][0] + a->m[1][2] * b->m[2][0];
    r.m[1][1] = a->m[1][0] * b->m[0][1] + a->m[1][1] * b->m[1][1] + a->m[1][2] * b->m[2][1];
    r.m[1][2] = a->m[1][0] * b->m[0][2] + a->m[1][1] * b->m[1][2] + a->m[1][2] * b->m[2][2];
    r.m[2][0] = a->m[2][0] * b->m[0][0] + a->m[2][1] * b->m[1][0] + a->m[2][2] * b->m[2][0];
    r.m[2][1] = a->m[2][0] * b->m[0][1] + a->m[2][1] * b->m[1][1] + a->m[2][2] * b->m[2][1];
    r.m[2][2] = a->m[2][0] * b->m[0][2] + a->m[2][1] * b->m[1][2] + a->m[2][2] * b->m[2][2];
    return r;
}

static __inline__ ps2_u128 vec_rotate(ps2_u128 v, const Mat3 *m) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec3(x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0],
                x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1],
                x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
}

/* Adds an angular impulse to a body's spin, through its inverse inertia turned to world space, and wakes it. */
void func_002724E0(Body *self, ps2_u128 impulse) {
    Mat3 inverse;
    Mat3 world, local;
    ps2_u128 change;
    mat3_transpose(&inverse, &self->rotation);
    local = mat3_mul(&inverse, &((const Mass *)PS2_PTR(self->mass))->inverse_inertia);
    world = mat3_mul(&local, &self->rotation);
    change = vec_rotate(impulse, &world);
    PS2_VU0J_V3(add, xyzw, self->spin, self->spin, change);
    self->asleep = 0;
}
