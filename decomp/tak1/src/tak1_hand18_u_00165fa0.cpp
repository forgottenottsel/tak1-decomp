#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x270];
    ps2_u128 rotation;  /* 0x2c0 */
} Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;

extern "C" {
extern f32 av1_g_0042b840;           /* pi */
extern f32 av1_g_0042b844;           /* 2 pi */
extern f32 av1_g_0042b848;           /* pi / 2 */
extern s32 av1_fn_002be098(void *script, s32 args);
extern void av1_fn_002bdfe0(void *script, s32 args, f32 value);
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

/* Sine and cosine from the VU0 program at 0xd0. */
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}

/* Turn from the way the actor faces to the way to the target. */
static __inline__ f32 turn_to(const Actor *actor, const Actor *target) {
    ps2_u128 way = vec_sub(target->position, actor->position);
    return wrap_angle(av1_fn_0037cdc8(lane_x(way), lane_z(way)) - lane_y(actor->rotation));
}

/* Script op: returns the x and z of the point one unit to the side of the caller, on the side the target is on. */
extern "C" void func_00165FA0(Script *script, s32 args) {
    const Actor *target = (const Actor *)PS2_PTR(av1_fn_002be098(script, args));
    const Actor *self = (const Actor *)PS2_PTR(script->actor);
    f32 turn = turn_to(self, target);
    f32 side = av1_g_0042b848;
    f32 sine, cosine;
    if (turn < 0.0f) side = -side;
    side += lane_y(self->rotation);
    sine_cosine(side, &sine, &cosine);
    f32 x = sine + lane_x(self->position);
    f32 z = cosine + lane_z(self->position);
    av1_fn_002bdfe0(script, args, x);
    av1_fn_002bdfe0(script, args, z);
}
