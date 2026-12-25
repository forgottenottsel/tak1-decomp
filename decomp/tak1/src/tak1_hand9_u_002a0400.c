#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x10]; s32 flags; Vec3 direction; u8 pad20[0x30]; s32 handle; u8 pad54[0x2c]; } Light;

#define LIGHT_UNIT_DIRECTION 4

extern void *av1_g_0044130c;

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ Vec3 set_vec(Vec3 *v, ps2_u128 q) {
    PS2_MMI_SW_W0(&v->x, q);
    v->y = lane_y(q);
    v->z = lane_z(q);
    return *v;
}

static __inline__ void vec_set(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
static __inline__ f32 vec_length(const Vec3 *v) {
    Vec3 squares;
    const Vec3 *sq = &squares;
    f32 r;
    vec_set(&squares, v->x * v->x, v->y * v->y, v->z * v->z);
    PS2_FPU_SQRT_S(r, sq->x + sq->y + sq->z);
    return r;
}
static __inline__ Vec3 vec_scale(Vec3 *v, f32 s) {
    Vec3 r;
    vec_set(&r, v->x * s, v->y * s, v->z * s);
    *v = r;
    return *v;
}
static __inline__ void vec_normalize(Vec3 *v) {
    f32 length = vec_length(v);
    vec_scale(v, 1.0f / length);
}

/* Sets the direction of the light a handle names. Returns 0 when the handle is stale. */
s32 func_002A0400(s32 handle, const ps2_u128 *direction) {
    Light *light = &((Light *)av1_g_0044130c)[handle & 0xffff];

    if (light->handle != handle) return 0;
    set_vec(&light->direction, *direction);
    if (light->flags & LIGHT_UNIT_DIRECTION) vec_normalize(&light->direction);
    return 1;
}
