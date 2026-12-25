#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_002268e8(const void *right, const void *up, const void *back, const void *position, void *view);
}

static inline void scale(ps2_u128 *v, f32 by) {
    ps2_u128 r = *v;
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, r, k);
    *v = r;
}

/* a . b, in the x lane. */
static inline ps2_u128 along(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, total;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(total, one, acc, products);
    return total;
}
static inline f32 lane_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static inline f32 length_squared(ps2_u128 v) { return lane_x(along(v, v)); }
/* Length of a vector, as the bits of a float. */
static inline s32 length_bits(ps2_u128 v) {
    f32 length = length_squared(v);
    s32 bits;
    length = __builtin_sqrtf(length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static inline f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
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
static inline void normalise(ps2_u128 *v) {
    s32 length = length_bits(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        scale(v, 1.0f / as_float(length));
    }
}

static inline void subtract(ps2_u128 *v, ps2_u128 by) { ps2_u128 r = *v; PS2_VU0J_V3(sub, xyzw, r, r, by); *v = r; }
/* A vector times the x lane of another. */
static inline ps2_u128 scaled_q(ps2_u128 v, ps2_u128 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v, by); return r; }
static inline ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    ps2_u128 r;
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}

/* Length of a vector. */
static inline f32 length(ps2_u128 v) { f32 f; PS2_FPU_MTC1(f, length_bits(v)); return f; }
/* Sets a view up at one point, looking at another. */
extern "C" void func_002269D0(const ps2_u128 *from, const ps2_u128 *to, const ps2_u128 *upward, void *view) {
    ps2_u128 up, right, back;

    back = *from;
    subtract(&back, *to);
    scale(&back, 1.0f / length(back));
    up = *upward;
    subtract(&up, scaled_q(back, along(up, back)));
    normalise(&up);
    right = cross(up, back);
    av1_fn_002268e8(&right, &up, &back, from, view);
}
