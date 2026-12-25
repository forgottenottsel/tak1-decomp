#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0xfd8]; f32 speed; u8 padfdc[0xd4]; ps2_u128 direction; } Slide;

static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}

static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 q = *v; PS2_VU0J_SETI_K(y, q, y); *v = q; }
static __inline__ ps2_u128 vec_one(void) { ps2_u128 q; PS2_VU0J_ONE(q); return q; }

/* a.b, in lane x. */
static __inline__ ps2_u128 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 sum = vec_one(), product;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, product, a, b);
    PS2_VU0J_ADDAY_H(acc, product);
    PS2_VU0J_MADDZ_H(sum, sum, acc, product);
    return sum;
}

/* dot(a, b) over x and z only, negated. */
static __inline__ ps2_u128 minus_dot_xz(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r = from_f32(0.0f), x, z;
    PS2_VU0J_VBC(mul, x, x, x, a, b);
    PS2_VU0J_VBC(mul, z, z, z, a, b);
    PS2_VU0J_VBC(sub, x, x, r, r, x);
    PS2_VU0J_VBC(sub, z, x, r, r, z);
    return r;
}

/* The length of a vector, as the bits of the number. */
static __inline__ s32 length_bits(ps2_u128 v) {
    f32 r;
    s32 bits;
    r = lane_x(dot(v, v));
    PS2_FPU_SQRT_S(r, r);
    PS2_FPU_MFC1(bits, r);
    return bits;
}

static __inline__ f32 vec_length(ps2_u128 v) { f32 r; PS2_FPU_MTC1(r, length_bits(v)); return r; }
static __inline__ void store_zero(ps2_u128 *v) { ps2_u128 zero; PS2_MMI_ZERO_NV(zero); *v = zero; }
static __inline__ void vec_scale(ps2_u128 *v, ps2_u128 k) { PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k); }
static __inline__ ps2_u128 mul_x(ps2_u128 a, ps2_u128 b) { PS2_VU0J_VBC(mul, x, x, a, a, b); return a; }
static __inline__ ps2_u128 add_x(ps2_u128 a, ps2_u128 b) { PS2_VU0J_VBC(add, x, x, a, a, b); return a; }

/* Scales the direction to the weighted mean of the old speed and the push along it. */
static __inline__ void set_speed(Slide *self, const ps2_u128 *push, f32 speed_weight, f32 push_weight) {
    f32 total = speed_weight + push_weight;

    if (!division_overflows(1.0f, total)) {
        vec_scale(&self->direction, mul_x(from_f32(1.0f / total), add_x(from_f32(speed_weight * self->speed), mul_x(from_f32(push_weight), dot(*push, self->direction)))));
    } else {
        store_zero(&self->direction);
    }
}

/* Points the slide along the slope below it and sets its speed to a weighted mean of the old speed and the push. */
void func_001E7CB8(Slide *self, const ps2_u128 *heading, const ps2_u128 *normal, const ps2_u128 *push, f32 speed_weight, f32 push_weight) {
    self->direction = *heading;
    set_y(&self->direction, lane_x(minus_dot_xz(self->direction, *normal)) / lane_y(*normal));
    vec_scale(&self->direction, from_f32(1.0f / vec_length(self->direction)));
    set_speed(self, push, speed_weight, push_weight);
}
