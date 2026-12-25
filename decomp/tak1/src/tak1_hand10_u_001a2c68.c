#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002a8b38(s32 effect);
extern void av1_fn_002a8ba0(s32 effect);

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[3][3];
} Matrix3;

typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;       /* 0x040 */
    Matrix3 rotation;        /* 0x050 */
    u8 pad_074[0x24c];
    ps2_u128 velocity;       /* 0x2c0 */
    u8 pad_2d0[0x3ec];
    s32 right_effect;        /* 0x6bc */
    s32 left_effect;         /* 0x6c0 */
    u8 pad_6c4[0x20];
    Vec3 up;                 /* 0x6e4 */
    Vec3 back;               /* 0x6f0 */
    Vec3 forward;            /* 0x6fc */
    Vec3 point_a;            /* 0x708 */
    Vec3 point_b;            /* 0x714 */
    ps2_u128 offset_a;       /* 0x720: in the object's space */
    ps2_u128 offset_b;       /* 0x730 */
} Trail;

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_F(f, v);
    return f;
}

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 f;
    PS2_MMI_PROT3W_W1_NV(f, v);
    return f;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(f, v);
    return f;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* m applied to v */
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec3(x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0], x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1],
                x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
}

/* Stores the first three lanes of a vector and returns what was stored. */
static __inline__ Vec3 vec3_set(Vec3 *out, ps2_u128 v) {
    PS2_MMI_SW_W0(&out->x, v);
    out->y = vec_y(v);
    out->z = vec_z(v);
    return *out;
}

static __inline__ void set_point(Vec3 *out, ps2_u128 v) {
    vec3_set(out, v);
}

static __inline__ void vec3_negate(Vec3 *out, const Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    Vec3 r;
    r.x = -x;
    r.y = -y;
    r.z = -z;
    *out = r;
}

static __inline__ ps2_u128 to_world(const Trail *self, const ps2_u128 *offset) {
    return vec_add(self->position, rotate(&self->rotation, *offset));
}

/* The matrix's second and third axes */
static __inline__ ps2_u128 axis_y(const Matrix3 *m) {
    return vec3(m->m[1][0], m->m[1][1], m->m[1][2]);
}

static __inline__ ps2_u128 axis_z(const Matrix3 *m) {
    return vec3(m->m[2][0], m->m[2][1], m->m[2][2]);
}

/* Shows the effect for the side that the object moves to and updates where the effects are attached. */
void func_001A2C68(Trail *self) {
    if (vec_x(self->velocity) > 0.0f) {
        if (self->right_effect != 0) {
            av1_fn_002a8ba0(self->right_effect);
        }
        if (self->left_effect != 0) {
            av1_fn_002a8b38(self->left_effect);
        }
    } else {
        if (self->left_effect != 0) {
            av1_fn_002a8ba0(self->left_effect);
        }
        if (self->right_effect != 0) {
            av1_fn_002a8b38(self->right_effect);
        }
    }
    set_point(&self->point_a, to_world(self, &self->offset_a));
    set_point(&self->point_b, to_world(self, &self->offset_b));
    set_point(&self->up, axis_y(&self->rotation));
    set_point(&self->forward, axis_z(&self->rotation));
    vec3_negate(&self->back, &self->forward);
}
