#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    f32 rotation[9]; /* 0x050 */
    u8 pad074[0x50];
    u8 sound[0x10]; /* 0x0c4 */
    u8 pad0d4[0x1cc];
    ps2_u128 sprayOrigin; /* 0x2a0 */
    ps2_u128 sprayOffset; /* 0x2b0 */
    u8 pad2c0[0x150];
    ps2_u128 extent; /* 0x410 */
    u8 pad420[0x3a8];
    s32 kind; /* 0x7c8 */
    u8 pad7cc[0x28];
    f32 throwDelay; /* 0x7f4 */
    u8 pad7f8[0x11];
    u8 armed; /* 0x809 */
    u8 pad80a[0x22];
    f32 chaseSpeed; /* 0x82c */
    u8 pad830[0x90];
    ps2_u128 throwVelocity; /* 0x8c0 */
    ps2_u128 throwFrom; /* 0x8d0 */
    s32 effect; /* 0x8e0 */
    u8 pad8e4[0xc];
    u8 leashed; /* 0x8f0 */
} Gremlin_189e88;

extern const char av1_g_003f9b90[]; /* "strong_gremlin_spray" */
extern void av1_fn_002a8ba0(s32 effect);
extern void av1_fn_002deb50(void *sound, const char *name);
extern void av1_fn_003281e8(s32 self, f32 height);

static __inline__ f32 lane_x_189e88(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y_189e88(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z_189e88(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }

static __inline__ ps2_u128 vec_189e88(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 plus_189e88(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ f32 twice_z_189e88(ps2_u128 v) {
    ps2_u128 q;
    f32 r;
    PS2_VU0J_QMTC2(q, 2.0f);
    PS2_VU0J_VBC(mul, z, x, q, q, v);
    PS2_MMI_W0_F(r, q);
    return r;
}

static __inline__ ps2_u128 rotate_189e88(const f32 *m, ps2_u128 v) {
    f32 x = lane_x_189e88(v), y = lane_y_189e88(v), z = lane_z_189e88(v);
    return vec_189e88(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* A strong gremlin stops its spray: shrinks back to its normal size, moves the spray's origin back and stops the sound. */
void func_00189E88(s32 object) {
    Gremlin_189e88 *self = (Gremlin_189e88 *)PS2_PTR(object);
    f32 height, growth;

    if (self->kind != 3 || self->armed || !self->leashed) return;
    height = twice_z_189e88(self->extent);
    growth = height * (1.0f / 1.3f) - height;
    av1_fn_003281e8(object, height + growth);
    self->sprayOffset = plus_189e88(self->sprayOffset, vec_189e88(0.0f, 0.0f, growth));
    self->sprayOrigin = plus_189e88(rotate_189e88(self->rotation, self->sprayOffset), self->position);
    av1_fn_002a8ba0(self->effect);
    self->throwDelay = 2.0f;
    self->leashed = 0;
    av1_fn_002deb50(self->sound, av1_g_003f9b90);
}
