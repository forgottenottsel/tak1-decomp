#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0xc0]; ps2_u128 scale; u8 padd0[0x14]; f32 wobble; f32 phase; f32 height; } Pool;

extern f32 av1_gp_0042b844;

static __inline__ f32 sine(f32 x) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, x);
    return r;
}
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ f32 square_root(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }

/* Lets the pool's wobble die down, and swings its height while keeping the volume constant. */
void func_0014D658(Pool *self, f32 dt) {
    f32 step = dt * 0.2f;

    if (self->wobble > 0.0f) {
        self->wobble = self->wobble - step;
        if (self->wobble < 0.0f) self->wobble = 0.0f;
    } else if (self->wobble < 0.0f) {
        self->wobble = self->wobble + step;
        if (self->wobble > 0.0f) self->wobble = 0.0f;
    }
    if (self->wobble != 0.0f) {
        ps2_u128 v;
        ps2_u128 r;
        f32 side;
        self->phase += av1_gp_0042b844 * dt;
        v = self->scale;
        PS2_VU0J_SETI_K(z, v, self->height + self->wobble * sine(self->phase));
        self->scale = v;
        side = square_root(1.0f / lane_z(v));
        PS2_VU0J_SETI_K(x, v, side);
        PS2_VU0J_V2(move, xyzw, r, v);
        PS2_VU0J_VBCK_VF0(add, x, y, r, v);
        self->scale = r;
    }
}
