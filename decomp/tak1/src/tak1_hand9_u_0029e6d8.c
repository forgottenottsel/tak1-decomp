#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0; u8 kind; u16 flags; s32 handle; u8 pad8[4]; s32 source; /* const ps2_u128 * */ Vec3 position; u8 pad1c[0xc];
    f32 radius; f32 radius_squared; f32 strength; u8 group;
} Emitter;

#define EMITTER_ACTIVE 2

extern void *av1_fn_0029d6a8(s32 id);

static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ void set_vec(Vec3 *v, ps2_u128 q) {
    PS2_MMI_SW_W0(&v->x, q);
    v->y = lane_y(q);
    v->z = lane_z(q);
}

static __inline__ Vec3 vec_from_quad(ps2_u128 q) {
    Vec3 v;
    set_vec(&v, q);
    return v;
}

/* Creates a sphere emitter at `*position`. Returns its handle, or 0 when none is free. */
s32 func_0029E6D8(const ps2_u128 *position, u16 flags, u8 group, u16 id, f32 radius, f32 strength) {
    Emitter *emitter = av1_fn_0029d6a8(id);

    if (emitter == 0) return 0;
    emitter->kind = 5;
    emitter->flags = flags | (emitter->flags | EMITTER_ACTIVE);
    emitter->source = PS2_ADDR(position);
    emitter->radius = radius;
    emitter->radius_squared = radius * radius;
    emitter->strength = strength;
    if (emitter->flags != 0) emitter->position = vec_from_quad(*position);
    emitter->group = group;
    return emitter->handle;
}
