#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union {
    ps2_u128 q;
    f32 f[4];
} Vector;

/* A 3x3 rotation, copied number by number. */
struct Matrix3 {
    f32 m[9];
    void set(const Matrix3 &from) {
        m[0] = from.m[0];
        m[1] = from.m[1];
        m[2] = from.m[2];
        m[3] = from.m[3];
        m[4] = from.m[4];
        m[5] = from.m[5];
        m[6] = from.m[6];
        m[7] = from.m[7];
        m[8] = from.m[8];
    }
};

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

static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    ps2_u128 out;
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(out, b, a, acc);
    return out;
}

/* One turn followed by another. */
static inline Matrix3 operator*(const Matrix3 &a, const Matrix3 &b) {
    Matrix3 out;
    out.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    out.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    out.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    out.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    out.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    out.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    out.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    out.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    out.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
    return out;
}

/* The turn the other way round. */
static __inline__ ps2_u128 rotate_back(const Matrix3 *by, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * by->m[0] + y * by->m[1] + z * by->m[2], x * by->m[3] + y * by->m[4] + z * by->m[5],
                    x * by->m[6] + y * by->m[7] + z * by->m[8]);
}

/* Moves the physics body, and the part on it, to where the object is and gives it the object's movement. */
extern "C" void func_002F9668(Vehicle *self) {
    self->body_position.q = vec_add(self->position.q, rotate(&self->rotation, self->center.q));
    self->start_rotation.set(self->body_rotation * self->rotation);
    self->body_velocity.q = vec_add(self->velocity.q, rotate(&self->rotation, vec_cross(self->spin.q, self->center.q)));
    self->body_spin.q = rotate_back(&self->body_rotation, self->spin.q);
    self->part_position.q = vec_add(self->position.q, rotate(&self->rotation, self->part_offset.q));
    self->part_rotation.set(self->part_turn * self->rotation);
}
