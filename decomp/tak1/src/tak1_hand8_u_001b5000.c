#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 y, f32 x);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Sets the target point and speed; the heading points at the target, or stays the actor's own when that is within 1 unit. */
void func_001B5000(s32 self, const ps2_u128 *target, f32 speed) {
    s32 actor;
    f32 dx;
    f32 dz;

    PS2_SQ(PS2_PTR(self + 0x100), *target);
    F32_AT(self, 0x110) = speed;
    actor = S32_AT(self, 0);
    {
        ps2_u128 to = *target;
        ps2_u128 from = PS2_LQ(PS2_PTR(actor + 0x40));
        ps2_u128 x;
        ps2_u128 z;
        PS2_VU0J_VBC(sub, x, x, x, to, from);
        PS2_VU0J_VBC(sub, z, z, z, to, from);
        dx = vec_x(x);
        dz = vec_z(z);
    }
    if (dx * dx + dz * dz > 1.0f) {
        F32_AT(self, 0x114) = av1_fn_0037cdc8(dx, dz);
    } else {
        F32_AT(self, 0x114) = F32_AT(actor, 0x384);
    }
}
