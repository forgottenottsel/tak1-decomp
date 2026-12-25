#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

/* Raises a vector's y. */
static __inline__ ps2_u128 add_y(ps2_u128 v, f32 f) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, f);
    PS2_VU0J_VBCK(add, y, x, y, y, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}

/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;
    f32 rotation[9];
} Object;

typedef struct {
    u8 pad_00[0x10];
    s32 object;
    s32 pad_14[3];
    ps2_u128 from;
    ps2_u128 to;
} Probe;

/* Sets a probe from half a unit above its object to two units behind it. */
void func_001B2A98(Probe *self) {
    const Object *object = (const Object *)PS2_PTR(self->object);

    self->from = object->position;
    self->to = vec_make(0.0f, 0.0f, -2.0f);
    self->from = add_y(self->from, 0.5f);
    self->to = vec_add(rotate(object->rotation, self->to), self->from);
}
