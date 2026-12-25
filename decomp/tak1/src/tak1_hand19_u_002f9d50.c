#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union {
    ps2_u128 q;
    f32 f[4];
} Vector;

typedef struct {
    f32 m[9];
} Matrix3;

typedef struct {
    u8 unk0[0x40];
    Vector position;
    Matrix3 rotation;
    u8 unk74[0xc];
    Vector velocity;
    Vector spin;
    u8 unka0[0x1b0];
    Vector center;
    Matrix3 body_rotation;
    u8 unk284[0xc];
    Vector body_position;
    Matrix3 start_rotation;
    u8 unk2c4[0xc];
    Vector body_velocity;
    Vector body_spin;
    u8 unk2f0[0x60];
    Vector part_position;
    Matrix3 part_rotation;
    u8 unk384[0xc];
    Vector part_offset;
    Matrix3 part_turn;
} Vehicle;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 rotate(const Matrix3 *by, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * by->m[0] + y * by->m[3] + z * by->m[6], x * by->m[1] + y * by->m[4] + z * by->m[7],
                    x * by->m[2] + y * by->m[5] + z * by->m[8]);
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 out; PS2_VU0J_V3(add, xyzw, out, a, b); return out; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 out; PS2_VU0J_V3(sub, xyzw, out, a, b); return out; }

static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    ps2_u128 out;
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(out, b, a, acc);
    return out;
}

/* out = a turned round (rows and columns swapped), times b. */
static __inline__ void matrix_transpose_multiply(Matrix3 *out, const Vehicle *self, const Matrix3 *b) {
    out->m[0] = self->body_rotation.m[0] * b->m[0] + self->body_rotation.m[3] * b->m[3] + self->body_rotation.m[6] * b->m[6];
    out->m[1] = self->body_rotation.m[0] * b->m[1] + self->body_rotation.m[3] * b->m[4] + self->body_rotation.m[6] * b->m[7];
    out->m[2] = self->body_rotation.m[0] * b->m[2] + self->body_rotation.m[3] * b->m[5] + self->body_rotation.m[6] * b->m[8];
    out->m[3] = self->body_rotation.m[1] * b->m[0] + self->body_rotation.m[4] * b->m[3] + self->body_rotation.m[7] * b->m[6];
    out->m[4] = self->body_rotation.m[1] * b->m[1] + self->body_rotation.m[4] * b->m[4] + self->body_rotation.m[7] * b->m[7];
    out->m[5] = self->body_rotation.m[1] * b->m[2] + self->body_rotation.m[4] * b->m[5] + self->body_rotation.m[7] * b->m[8];
    out->m[6] = self->body_rotation.m[2] * b->m[0] + self->body_rotation.m[5] * b->m[3] + self->body_rotation.m[8] * b->m[6];
    out->m[7] = self->body_rotation.m[2] * b->m[1] + self->body_rotation.m[5] * b->m[4] + self->body_rotation.m[8] * b->m[7];
    out->m[8] = self->body_rotation.m[2] * b->m[2] + self->body_rotation.m[5] * b->m[5] + self->body_rotation.m[8] * b->m[8];
}

static __inline__ Matrix3 matrix_multiply(const Matrix3 *a, const Matrix3 *b) {
    Matrix3 out;
    out.m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[3] + a->m[2] * b->m[6];
    out.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[4] + a->m[2] * b->m[7];
    out.m[2] = a->m[0] * b->m[2] + a->m[1] * b->m[5] + a->m[2] * b->m[8];
    out.m[3] = a->m[3] * b->m[0] + a->m[4] * b->m[3] + a->m[5] * b->m[6];
    out.m[4] = a->m[3] * b->m[1] + a->m[4] * b->m[4] + a->m[5] * b->m[7];
    out.m[5] = a->m[3] * b->m[2] + a->m[4] * b->m[5] + a->m[5] * b->m[8];
    out.m[6] = a->m[6] * b->m[0] + a->m[7] * b->m[3] + a->m[8] * b->m[6];
    out.m[7] = a->m[6] * b->m[1] + a->m[7] * b->m[4] + a->m[8] * b->m[7];
    out.m[8] = a->m[6] * b->m[2] + a->m[7] * b->m[5] + a->m[8] * b->m[8];
    return out;
}

static __inline__ void matrix_set(Matrix3 *to, const Matrix3 *from) {
    to->m[0] = from->m[0];
    to->m[1] = from->m[1];
    to->m[2] = from->m[2];
    to->m[3] = from->m[3];
    to->m[4] = from->m[4];
    to->m[5] = from->m[5];
    to->m[6] = from->m[6];
    to->m[7] = from->m[7];
    to->m[8] = from->m[8];
}

/* Works out where the object is and how it moves from its physics body, and from that the place of the part on it. */
void func_002F9D50(Vehicle *self) {
    Matrix3 turned;

    matrix_transpose_multiply(&self->rotation, self, &self->start_rotation);
    self->position.q = vec_sub(self->body_position.q, rotate(&self->rotation, self->center.q));
    self->spin.q = rotate(&self->body_rotation, self->body_spin.q);
    self->velocity.q = vec_sub(self->body_velocity.q, rotate(&self->rotation, vec_cross(self->spin.q, self->center.q)));
    self->part_position.q = vec_add(self->position.q, rotate(&self->rotation, self->part_offset.q));
    turned = matrix_multiply(&self->part_turn, &self->rotation);
    matrix_set(&self->part_rotation, &turned);
}
