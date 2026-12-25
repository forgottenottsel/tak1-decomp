#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0x40]; ps2_u128 position; Vec3 axes[3]; } Body;
typedef struct { u8 pad00[0x20]; ps2_u128 eye; ps2_u128 target; u8 pad40[0xa8]; s32 body; } Camera;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
/* v times the 3x3 matrix whose rows are m[0..2]. */
static __inline__ ps2_u128 rotate(const Vec3 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0].x + y * m[1].x + z * m[2].x, x * m[0].y + y * m[1].y + z * m[2].y,
                    x * m[0].z + y * m[1].z + z * m[2].z);
}

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}
static __inline__ void raise(ps2_u128 *v, f32 amount) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, amount);
    PS2_VU0J_VBC(add, y, x, y, y, *v);
    PS2_VU0J_VBCK_VF0(add, x, y, *v, y);
}

/* Puts the eye just above the followed body and aims at a point ahead of it. */
void func_001B3A28(Camera *self) {
    const Body *body = (const Body *)PS2_PTR(self->body);
    if (body != 0) {
        self->eye = body->position;
        raise(&self->eye, 0.65f);
        self->target = vec_make(0.0f, 0.0f, 1.25f);
        self->target = add(rotate(body->axes, self->target), self->eye);
    }
}
