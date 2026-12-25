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
} Gremlin_189b80;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
} Object_189b80;

extern const char av1_g_003f9b90[]; /* "strong_gremlin_spray" */
extern s32 av1_gp_00421f38;
extern s32 av1_fn_00136bf8(s32 world, ps2_u128 position, f32 *distance);
extern void av1_fn_00158420(s32 self, s32 a);
extern void av1_fn_00158448(s32 self, s32 a);
extern void av1_fn_00158560(s32 self);
extern void av1_fn_00189ad8(s32 self, s32 a);
extern s32 av1_fn_002a8b38(s32 effect);
extern void av1_fn_002de9f0(void *sound, const char *name);
extern void av1_fn_003281e8(s32 self, f32 height);
extern void av1_fn_00329e40(s32 self, const ps2_u128 *target, f32 speed, f32 height);

static __inline__ f32 lane_x_189b80(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y_189b80(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z_189b80(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }

static __inline__ ps2_u128 vec_189b80(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 plus_189b80(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 minus_189b80(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 length_189b80(ps2_u128 v) {
    ps2_u128 one, squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(one, squares);
    PS2_VU0J_QMFC2(length, one);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ f32 as_float_189b80(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }

static __inline__ u32 exponent_189b80(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 division_overflows_189b80(f32 n, f32 d) {
    u32 e = exponent_189b80(d);
    if (e != 0) return !(exponent_189b80(n) < e + 0x7f);
    return 1;
}

static __inline__ void scale_189b80(ps2_u128 *v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}

static __inline__ void normalize_189b80(ps2_u128 *v) {
    s32 length = length_189b80(*v);
    if (!division_overflows_189b80(1.0f, as_float_189b80(length))) scale_189b80(v, 1.0f / as_float_189b80(length));
}

static __inline__ void set_y_189b80(ps2_u128 *v, f32 y) {
    ps2_u128 r = *v;
    PS2_VU0J_SETI_K(y, r, y);
    *v = r;
}

static __inline__ f32 twice_z_189b80(ps2_u128 v) {
    ps2_u128 q;
    f32 r;
    PS2_VU0J_QMTC2(q, 2.0f);
    PS2_VU0J_VBC(mul, z, x, q, q, v);
    PS2_MMI_W0_F(r, q);
    return r;
}

static __inline__ ps2_u128 rotate_189b80(const f32 *m, ps2_u128 v) {
    f32 x = lane_x_189b80(v), y = lane_y_189b80(v), z = lane_z_189b80(v);
    return vec_189b80(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* A strong gremlin starts its spray: aims at the nearest player, grows by 30 percent and moves the spray's origin along. */
void func_00189B80(s32 object) {
    Gremlin_189b80 *self = (Gremlin_189b80 *)PS2_PTR(object);
    ps2_u128 up, aim;
    const Object_189b80 *player;
    f32 distance, height, growth;

    if (self->kind != 3 || self->armed) return;
    /* up = (0, 0.7, 0) */
    PS2_MMI_PEXTLW_NV(up, 0.0f, 0.0f);
    PS2_MMI_PEXTLW_NV(up, 0.7f, up);
    player = (const Object_189b80 *)PS2_PTR(av1_fn_00136bf8(av1_gp_00421f38, self->position, &distance));
    aim = minus_189b80(player->position, self->position);
    set_y_189b80(&aim, 0.0f);
    normalize_189b80(&aim);
    scale_189b80(&aim, 4.8f);
    self->throwDelay = 20.0f;
    av1_fn_00189ad8(object, 0);
    self->throwVelocity = aim;
    self->throwFrom = plus_189b80(self->position, up);
    av1_fn_00158560(object);
    av1_fn_00158420(object, 0x37);
    av1_fn_00158448(object, 1);
    av1_fn_002a8b38(self->effect);
    self->leashed = 1;
    height = twice_z_189b80(self->extent);
    growth = height * 1.3f - height;
    av1_fn_003281e8(object, height + growth);
    self->sprayOffset = plus_189b80(self->sprayOffset, vec_189b80(0.0f, 0.0f, growth));
    self->sprayOrigin = plus_189b80(rotate_189b80(self->rotation, self->sprayOffset), self->position);
    av1_fn_00329e40(object, &player->position, self->chaseSpeed, 0.0f);
    av1_fn_002de9f0(self->sound, av1_g_003f9b90);
}
