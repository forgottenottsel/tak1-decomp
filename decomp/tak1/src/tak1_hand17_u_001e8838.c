#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x80]; ps2_u128 velocity; u8 pad090[0x290]; f32 gravity; u8 pad324[0xac]; ps2_u128 start_velocity; } Body;
typedef struct { s32 body; u8 pad0004[0x10ac]; ps2_u128 push; } State;

#define BODY(self) ((Body *)PS2_PTR((self)->body))

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) { ps2_u128 v; PS2_MMI_PEXTLW_NV(v, z, x); PS2_MMI_PEXTLW_NV(v, y, v); return v; }
static __inline__ f32 y_plus(ps2_u128 v, f32 by) { ps2_u128 k; f32 y; PS2_VU0J_QMTC2(k, by); PS2_VU0J_VBC(add, y, x, k, k, v); PS2_VU0J_QMFC2(y, k); return y; }
static __inline__ f32 y_plus_times(ps2_u128 v, f32 by, f32 factor) {
    ps2_u128 k, t;
    f32 y;
    PS2_VU0J_QMTC2(t, factor);
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(add, y, x, k, k, v);
    PS2_VU0J_VBC(mul, x, x, k, k, t);
    PS2_VU0J_QMFC2(y, k);
    return y;
}

/* Lets a body fall for some time: sets its velocity and tells how far it moves. */
void func_001E8838(State *self, ps2_u128 *way, f32 time) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    BODY(self)->velocity = vector(0.0f, y_plus(BODY(self)->start_velocity, -BODY(self)->gravity * time), 0.0f);
    *way = vector(0.0f, y_plus_times(BODY(self)->start_velocity, BODY(self)->gravity * (time * -0.5f), time), 0.0f);
    self->push = zero;
}
