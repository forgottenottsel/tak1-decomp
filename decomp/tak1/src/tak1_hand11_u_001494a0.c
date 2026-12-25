#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x24]; f32 now; } Clock;
typedef struct { u8 pad0[0x24]; f32 interval; } Settings;
typedef struct { u8 pad0[0x2c]; s32 particles; } Level;
typedef struct {
    u8 pad0[0x40]; ps2_u128 pos; u8 pad50[0x30]; ps2_u128 speed; u8 pad90[0x3a0]; f32 since; u8 pad434[8]; s32 settings;
    u8 pad440[0x90]; ps2_u128 last_speed; u8 pad4e0[0x84]; u8 finished;
} Actor;

extern s32 av1_gp_00421f38;
extern u8 av1_g_0042cdf0[8];
extern u8 av1_g_0043f9a0[];
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_0014b388(void *self);
extern s32 av1_fn_0014df00(s32 particles, s32 kind, ps2_u128 pos, ps2_u128 speed, ps2_u128 turn, void *owner, f32 life);

#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
#define SPREAD() av1_fn_002c5f90(av1_g_0042cdf0, -0.25f, 0.25f)

/* Drops a particle behind the actor whenever the next one is due. */
void func_001494A0(Actor *self, f32 *next) {
    ps2_u128 still = vec_zero();
    f32 now;
    if (self->since - 1.0f < CLOCK->now) av1_fn_0014b388(self);
    if (self->finished) return;
    now = CLOCK->now;
    if (!(*next < now)) return;
    if (*next == 0.0f) {
        *next = now + 0.1f;
    } else {
        ps2_u128 speed = self->speed;
        ps2_u128 pos = self->pos;
        f32 x;
        f32 y;
        f32 z;
        self->last_speed = speed;
        x = SPREAD();
        y = SPREAD();
        z = SPREAD();
        av1_fn_0014df00(((Level *)PS2_PTR(av1_gp_00421f38))->particles, 0, vec_add(pos, vec_make(x, y, z)), vec_scaled(speed, 0.6f), still, self, 0.0f);
        *next = now + ((Settings *)PS2_PTR(self->settings))->interval;
    }
}
