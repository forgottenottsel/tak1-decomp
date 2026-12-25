#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x90]; ps2_u128 spin; u8 pad0a0[0x2e4]; f32 heading; } Body;
typedef struct { s32 body; u8 pad004[0xfc4]; f32 rate; f32 goal; f32 damping; } State;

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) { ps2_u128 v; PS2_MMI_PEXTLW_NV(v, z, x); PS2_MMI_PEXTLW_NV(v, y, v); return v; }
static __inline__ u32 exponent(f32 f) { union { f32 f; u32 u; } b; b.f = f; return (b.u >> 23) & 0xff; }
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ f32 angle_between(f32 to, f32 from) {
    f32 angle = to - from;
    if (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    else if (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ f32 angle_wrapped(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ f32 turned(f32 heading, ps2_u128 spin, f32 time) {
    ps2_u128 k, h, r;
    f32 result;
    PS2_VU0J_QMTC2(k, time);
    PS2_VU0J_QMTC2(h, heading);
    PS2_VU0J_VBC(mul, y, x, k, k, spin);
    PS2_VU0J_VBC(add, x, x, r, h, k);
    PS2_VU0J_QMFC2(result, r);
    return result;
}

/* Turns the body towards its goal heading like a damped spring: finds its spin and the new heading. */
void func_001E7888(State *self, f32 time, f32 heading, f32 spin, f32 mass, f32 drag) {
    f32 angle = angle_between(self->goal, heading);
    f32 force, weight;
    f32 double_drag = drag + drag;
    f32 step = self->rate * time;
    weight = mass * mass + double_drag * mass * step + step * step;
    force = (double_drag * self->damping * step + spin * mass) * mass + angle * step * self->rate;
    if (division_overflows(force, weight)) {
        ps2_u128 zero;
        PS2_MMI_ZERO_NV(zero);
        BODY(self)->spin = zero;
    } else {
        BODY(self)->spin = vector(0.0f, force / weight, 0.0f);
    }
    BODY(self)->heading = angle_wrapped(turned(heading, BODY(self)->spin, step));
}
