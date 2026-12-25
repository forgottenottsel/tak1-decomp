#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x40]; ps2_u128 position; Vec3 axes[3]; u8 pad74[0x2cc]; ps2_u128 from_local;
    ps2_u128 from; ps2_u128 to; ps2_u128 to_local;
} Link;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
/* v times the 3x3 matrix whose rows are m[0..2]. */
static __inline__ ps2_u128 rotate(const Vec3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * m[0].x + y * m[1].x + z * m[2].x, x * m[0].y + y * m[1].y + z * m[2].y,
                  x * m[0].z + y * m[1].z + z * m[2].z);
}

/* Moves both end points of the link from the body's space into the world. */
void func_001BA438(Link *self) {
    ps2_u128 v = rotate(self->axes, self->from_local);

    PS2_VU0J_V3(add, xyzw, self->from, v, self->position);
    v = rotate(self->axes, self->to_local);
    PS2_VU0J_V3(add, xyzw, self->to, v, self->position);
}
