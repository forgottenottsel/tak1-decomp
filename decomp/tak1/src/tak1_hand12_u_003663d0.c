#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0000[0x10]; ps2_u128 center; f32 radius; } Cylinder;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 minus_x(f32 a, ps2_u128 point) { ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, x, x, r, v, point); return lane_x(r); }
static __inline__ f32 minus_z(f32 a, ps2_u128 point) { ps2_u128 v, r; PS2_VU0J_QMTC2(v, a); PS2_VU0J_VBC(sub, z, x, r, v, point); return lane_x(r); }

/* Does the segment from (x0, z0) to (x1, z1) touch the cylinder, seen from above? Solves a t^2 + 2 b t + c = 0 for 0 <= t <= 1. */
s32 func_003663D0(const Cylinder *self, f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 px = minus_x(x0, self->center);
    f32 pz = minus_z(z0, self->center);
    f32 dx = x1 - x0;
    f32 dz = z1 - z0;
    f32 a = dx * dx + dz * dz;
    f32 b = px * dx + pz * dz;
    f32 c = px * px + pz * pz - self->radius * self->radius;
    f32 b_squared = b * b;
    f32 disc = b_squared - a * c;
    f32 end;
    s32 hit;

    if (disc < 0.0f) return 0;
    if (b >= 0.0f) return b_squared <= disc;
    end = a + b;
    hit = 0;
    if (end >= 0.0f || end * end <= disc) hit = 1;
    return hit;
}
