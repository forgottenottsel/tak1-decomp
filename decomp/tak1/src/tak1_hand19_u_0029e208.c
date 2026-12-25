#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0;
    u8 kind;
    u16 flags;
    s32 handle;
    u8 pad8[4];
    Vec3 position; /* 0x0c */
    u8 pad18[0xc];
    f32 unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    u8 group;      /* 0x40 */
} Emitter;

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

/* Creates an emitter of the second kind at `*position`. Returns its handle, or 0 when none is free. */
s32 func_0029E208(const ps2_u128 *position, u16 flags, u8 group, u16 id, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    Emitter *emitter = av1_fn_0029d6a8(id);

    if (emitter == 0) return 0;
    emitter->kind = 2;
    emitter->flags = flags | (emitter->flags | 0x31);
    emitter->position = vec_from_quad(*position);
    emitter->unk24 = a;
    emitter->unk28 = b;
    emitter->unk2c = c;
    emitter->unk30 = d;
    emitter->unk34 = e;
    emitter->unk3c = g;
    emitter->unk38 = f;
    emitter->group = group;
    if (f != 0.0f && !(group & 4)) {
        emitter->group |= 2;
    }
    return emitter->handle;
}
