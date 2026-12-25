#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002269d0(const ps2_u128 *from, const ps2_u128 *to, const ps2_u128 *up, void *view);

typedef struct {
    f32 m[3][3];
} Matrix3;

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;   /* 0x40 */
    Matrix3 rotation;    /* 0x50 */
} Mount;

typedef struct {
    u8 pad_00[0x10];
    s32 mount;           /* 0x10: Mount */
    u8 pad_14[0xc];
    ps2_u128 offset;     /* 0x20: in the mount's space */
    Matrix3 rotation;    /* 0x30: relative to the mount */
} MountedCamera;

static __inline__ void copy(Matrix3 *out, const Matrix3 *in) {
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = in->m[0][1];
    out->m[0][2] = in->m[0][2];
    out->m[1][0] = in->m[1][0];
    out->m[1][1] = in->m[1][1];
    out->m[1][2] = in->m[1][2];
    out->m[2][0] = in->m[2][0];
    out->m[2][1] = in->m[2][1];
    out->m[2][2] = in->m[2][2];
}

#define CELL(r, c) (a->m[r][0] * b->m[0][c] + a->m[r][1] * b->m[1][c] + a->m[r][2] * b->m[2][c])

static __inline__ Matrix3 multiply(const Matrix3 *a, const Matrix3 *b) {
    Matrix3 r;
    r.m[0][0] = CELL(0, 0);
    r.m[0][1] = CELL(0, 1);
    r.m[0][2] = CELL(0, 2);
    r.m[1][0] = CELL(1, 0);
    r.m[1][1] = CELL(1, 1);
    r.m[1][2] = CELL(1, 2);
    r.m[2][0] = CELL(2, 0);
    r.m[2][1] = CELL(2, 1);
    r.m[2][2] = CELL(2, 2);
    return r;
}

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

static __inline__ void vec_add_to(ps2_u128 *a, ps2_u128 b) {
    PS2_VU0J_V3(add, xyzw, *a, *a, b);
}

/* m applied to v */
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec3(x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0], x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1],
                x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2]);
}

/* Sets a view from a camera that is fixed to a moving mount. */
void func_001B1010(const MountedCamera *self, void *view) {
    const Mount *mount = (const Mount *)PS2_PTR(self->mount);
    Matrix3 rotation;
    ps2_u128 position;
    ps2_u128 target, up;
    position = mount->position;
    rotation = mount->rotation;
    vec_add_to(&position, rotate(&rotation, self->offset));
    {
        Matrix3 t = multiply(&rotation, &self->rotation);
        copy(&rotation, &t);
    }
    up = vec3(rotation.m[1][0], rotation.m[1][1], rotation.m[1][2]);
    target = vec3(rotation.m[2][0], rotation.m[2][1], rotation.m[2][2]);
    vec_add_to(&target, position);
    av1_fn_002269d0(&position, &target, &up, view);
}
