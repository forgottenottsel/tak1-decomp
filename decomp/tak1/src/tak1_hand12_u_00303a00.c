#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x40]; ps2_u128 position; u8 pad50[0x270]; ps2_u128 facing; } Actor;
typedef struct { u8 pad0[0xc8]; s32 self; } Script;

extern void av1_fn_002bdfe0(void *script, s32 args, f32 result);
extern f32 av1_fn_002be0f8(void *script, s32 args); /* the next number argument */
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (av1_g_0042b840 < a) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
/* Angle on the ground from one point to another. */
static __inline__ f32 direction_to(ps2_u128 from, ps2_u128 to) {
    ps2_u128 dx, dz;
    f32 x, z;
    PS2_VU0J_VBC(sub, x, x, dx, to, from);
    PS2_VU0J_VBC(sub, z, z, dz, to, from);
    PS2_MMI_PEXTUW_Z_W2_NV(z, dz);
    PS2_VU0J_QMFC2(x, dx);
    return av1_fn_0037cdc8(x, z);
}

static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }

/* Script function: how far the caller must turn to face the point given as z, y, x. */
void func_00303A00(Script *script, s32 args) {
    ps2_u128 point;
    const Actor *self;

#if !defined(__mips__)
    point = PS2_U128_ZERO; /* the w lane is never set or used */
#endif
    point = with_z(point, av1_fn_002be0f8(script, args));
    point = with_y(point, av1_fn_002be0f8(script, args));
    point = with_x(point, av1_fn_002be0f8(script, args));
    self = (const Actor *)PS2_PTR(script->self);
    av1_fn_002bdfe0(script, args, wrap_angle(direction_to(self->position, point) - lane_y(self->facing)));
}
