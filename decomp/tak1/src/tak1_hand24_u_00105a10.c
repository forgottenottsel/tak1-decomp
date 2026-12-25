#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 basis[12]; f32 x, y, z, w; } Matrix;
typedef struct { u8 pad00[0x10]; Matrix matrix; } Object;
typedef struct { u8 pad000[0xa4]; s32 object; u8 pad0a8[0x4bc]; f32 time; f32 frequency; f32 amplitude; } Bobber;

/* Sine by the VU0 microprogram at 0x88: angle in vf1.x, result in vf2.x. */
static __inline__ f32 vu_sin(f32 angle) {
    f32 s;
    PS2_VU0J_MICRO1(s, 0x88, angle);
    return s;
}
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void add_x(ps2_u128 *v, f32 amount) {
    ps2_u128 x;
    PS2_VU0J_QMTC2(x, amount);
    PS2_VU0J_VBC(add, x, x, x, *v, x);
    PS2_VU0J_VBCK_VF0(add, x, x, *v, x);
}
static __inline__ void add_y(ps2_u128 *v, f32 amount) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, amount);
    PS2_VU0J_VBC(add, y, x, y, y, *v);
    PS2_VU0J_VBCK_VF0(add, x, y, *v, y);
}
static __inline__ ps2_u128 matrix_position(const Matrix *m) { return vec_make(m->x, m->y, m->z); }
static __inline__ void matrix_set_position(Matrix *m, ps2_u128 v) {
    PS2_MMI_SW_W0(&m->x, v);
    m->y = vec_y(v);
    m->z = vec_z(v);
}

/* Shakes the object: adds one sine wave to its height and a slower, smaller one to its x position. */
void func_00105A10(const Bobber *self) {
    Matrix *m = &((Object *)PS2_PTR(self->object))->matrix;
    f32 dy = self->amplitude * vu_sin(self->frequency * self->time);
    f32 dx = self->amplitude * (vu_sin(self->frequency * (self->time * 0.6f)) * 0.35f);
    ps2_u128 position = matrix_position(m);
    add_y(&position, dy);
    add_x(&position, dx);
    matrix_set_position(m, position);
}
