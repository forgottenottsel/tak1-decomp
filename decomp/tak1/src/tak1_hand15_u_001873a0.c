#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity; /* 0x080 */
    u8 pad090[0x14];
    s32 animator; /* 0x0a4 */
    u8 pad0a8[0x720];
    s32 kind; /* 0x7c8 */
    f32 playerDistance; /* 0x7cc */
    u8 pad7d0[0x5c];
    f32 chaseSpeed; /* 0x82c */
    u8 pad830[0xc0];
    u8 leashed; /* 0x8f0 */
} Gremlin;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
} Player;

extern void av1_fn_001847e8(s32 self, s32 state);
extern void av1_fn_00185ef8(s32 self);
extern void av1_fn_0018a2d0(s32 self);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern s32 av1_fn_002be8c8(s32 animator, s32 layer);
extern void av1_fn_00329e40(s32 self, const ps2_u128 *target, f32 speed, f32 height);

static __inline__ void set_minus(ps2_u128 *r, const ps2_u128 *a, const ps2_u128 *b) { PS2_VU0J_V3(sub, xyzw, *r, *a, *b); }

/* Dot product. */
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, b, a);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_FPU_SQRT_S(length, dot(v, v));
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 division_overflows(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return 1;
}

static __inline__ void scale(ps2_u128 *v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}

static __inline__ void normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) scale(v, 1.0f / as_float(length));
}

/* Cosine between the flight and the way to the player: below zero once the gremlin has passed them. */
static __inline__ f32 heading(const Gremlin *self, const Player *player) {
    ps2_u128 way = self->velocity, towards;

    set_minus(&towards, &player->position, &self->position);
    normalize(&towards);
    normalize(&way);
    return dot(towards, way);
}

/* Leap step: ends the state when its animation is over, explodes next to the player, otherwise turns to them. */
void func_001873A0(s32 object) {
    const Gremlin *self = (const Gremlin *)PS2_PTR(object);
    const Player *player = (const Player *)PS2_PTR(av1_fn_001c1950(self->position));

    if ((s16)av1_fn_002be8c8(self->animator, 0) != 0x800 && (s16)av1_fn_002be8c8(self->animator, 0) != 0x1a00) {
        av1_fn_001847e8(object, -1);
    }
    if ((u32)self->kind < 2) av1_fn_00185ef8(object);
    if (self->kind == 1 && ((self->playerDistance < 1.5f && heading(self, player) < 0.0f) || self->playerDistance < 0.75f)) {
        av1_fn_0018a2d0(object);
    } else if (!self->leashed) {
        av1_fn_00329e40(object, &player->position, self->chaseSpeed, 0.0f);
    }
}
