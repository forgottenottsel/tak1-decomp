#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x20]; f32 drag; } Surface;
typedef struct {
    u8 pad00[8];
    s32 surface;        /* 0x08: Surface */
    u8 pad0c[0x594];
    f32 rest_squared;   /* 0x5a0: below this speed (squared) a standing body stays put */
    f32 stop_squared;   /* 0x5a4: below this speed (squared) every body stops */
} Body;
#define SURFACE(self) ((const Surface *)PS2_PTR((self)->surface))

static inline ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static inline f32 length_squared(ps2_u128 v) {
    ps2_u128 one, products, total;
    f32 f;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, v, v);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(total, one, acc, products);
    PS2_VU0J_QMFC2(f, total);
    return f;
}
static inline f32 square_root(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }
static inline u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static inline bool division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}

/* Slows a sliding body by drag that grows with the square of its speed: gives the new velocity and the way covered in
 * `time`. False when the body is too slow to go on. */
extern "C" s32 func_00203018(const Body *self, ps2_u128 velocity, ps2_u128 *way, ps2_u128 *new_velocity, s32 slides, f32 time) {
    f32 speed = length_squared(velocity);
    f32 loss;
    f32 kept;
    ps2_u128 slowed;

    if (speed < self->stop_squared || (!slides && speed < self->rest_squared)) return 0;
    loss = square_root(speed) * SURFACE(self)->drag * time;
    kept = square_root(loss + 0.25f) - 0.5f;
    if (division_overflows(kept, loss)) return 0;
    slowed = scaled(velocity, kept / loss);
    *new_velocity = slowed;
    *way = scaled(slowed, time);
    return 1;
}
