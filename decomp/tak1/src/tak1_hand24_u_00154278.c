#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union { ps2_u128 row[4]; f32 cell[4][4]; } Matrix;
typedef struct { u8 pad00[0x10]; Matrix world; } Object;

extern u8 av1_g_0042cf10[];
extern u8 av1_g_00444350[];
extern const char av1_g_00422228[]; /* "strength" */
extern const char av1_g_00422280[]; /* "lifetime" */
extern const char av1_g_004222e8[]; /* "velocity" */
extern const char av1_g_004222f8[]; /* "radius" */
extern const char av1_g_00422300[]; /* "delay" */
extern const char av1_g_00423130[]; /* "unsupported_key" */
extern s32 av1_fn_0030bb68(void *event);
extern s32 av1_fn_002c4db0(void *scene, s32 name, s32 kind);
extern f32 av1_fn_0030ba78(void *event, const char *key, const char *fallback);
extern void av1_fn_002a0020(const void *pos, const void *velocity, const void *push, s32 flags, f32 radius, f32 delay, f32 lifetime, f32 spread);

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, k, v, k);
    return k;
}
static __inline__ void transform_point(ps2_u128 *out, const Matrix *m, ps2_u128 p) {
    PS2_VU0J_MATMUL_POINT_H(*out, p, m->row[0], m->row[1], m->row[2], m->row[3]);
}
static __inline__ void matrix_set_position(Matrix *m, ps2_u128 pos) {
    PS2_MMI_SW_W0(&m->cell[3][0], pos);
    m->cell[3][1] = lane_y(pos);
    m->cell[3][2] = lane_z(pos);
}

/* Event: throws a blast from the named object along its front axis. */
void func_00154278(void) {
    s32 name = av1_fn_0030bb68(av1_g_0042cf10);
    Object *object;
    f32 velocity;
    f32 strength;
    f32 radius;
    f32 delay;
    f32 lifetime;
    ps2_u128 pos;
    ps2_u128 throw;
    ps2_u128 push;
    ps2_u128 front;
    if (!name) return;
    object = PS2_PTR(av1_fn_002c4db0(av1_g_00444350, name, 0));
    if (!object) return;
    velocity = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004222e8, av1_g_00423130);
    strength = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422228, av1_g_00423130);
    radius = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004222f8, av1_g_00423130);
    delay = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422300, av1_g_00423130);
    lifetime = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422280, av1_g_00423130);
    transform_point(&pos, &object->world, vec_zero());
    matrix_set_position(&object->world, vec_zero());
    front = vec_make(0.0f, 0.0f, 1.0f);
    transform_point(&throw, &object->world, vec_scaled(front, velocity));
    transform_point(&push, &object->world, vec_scaled(front, strength));
    av1_fn_002a0020(&pos, &throw, &push, 0, radius, delay, lifetime, 0.0f);
}
