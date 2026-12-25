#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860; /* degrees to radians */
extern f32 av1_fn_0037cb40(f32 angle); /* tanf */

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;  /* 0x40 */
    f32 rotation[9];    /* 0x50 */
} Object;

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 abs_f(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1_V(r, 0xb0, angle); return r; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 q = *v; PS2_VU0J_SETI_K(y, q, y); *v = q; }

static __inline__ ps2_u128 vec_mul(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(mul, xyzw, r, a, b); return r; }
/* x + y + z */
static __inline__ f32 vec_sum(ps2_u128 d) {
    ps2_u128 one, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) { return vec_sum(vec_mul(a, b)); }

/* Whether v leans away from a unit direction by more than an angle in degrees. */
static __inline__ s32 is_outside(ps2_u128 v, ps2_u128 direction, f32 length, f32 angle) {
    s32 outside = 1;
    ps2_u128 product = vec_mul(v, direction);
    if (!(length * cosine(radians(angle)) > vec_sum(product))) outside = 0;
    return outside;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    f32 length = vec_dot(v, v);
    s32 bits;
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

/* A number as the game's own class keeps it. */
typedef struct { ps2_u128 q; } Number;
static __inline__ Number number(f32 f) { Number n; PS2_FPU_MFC1_Q(n.q, f); return n; }
static __inline__ f32 value(Number n) { f32 f; PS2_MMI_W0_F(f, n.q); return f; }

/* Length of a vector without its height. */
static __inline__ Number vec_length_flat(ps2_u128 v) {
    ps2_u128 squares;
    f32 length;
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_VBCK(add, z, x, squares, squares, squares);
    PS2_VU0J_QMFC2(length, squares);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}

static __inline__ void vec_scale(ps2_u128 *v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}

/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

static __inline__ ps2_u128 forward_of(const f32 *rotation) { return vec_make(rotation[6], rotation[7], rotation[8]); }

/* Whether an object sees a point: near enough, not too far above or below, and within its angles of view (in degrees). */
s32 func_0031E008(const Object *self, const ps2_u128 *point, f32 across, f32 upwards, f32 range, f32 reach) {
    ps2_u128 forward = forward_of(self->rotation);
    ps2_u128 offset;
    f32 height, distance;

    set_y(&forward, 0.0f);
    vec_normalize(&forward);
    offset = vec_sub(*point, self->position);
    height = abs_f(lane_y(offset));
    set_y(&offset, 0.0f);
    if (height > reach) return 0;
    distance = value(vec_length_flat(offset));
    if (distance > range) return 0;
    if (distance * av1_fn_0037cb40(radians(upwards * 0.5f)) < height) return 0;
    return !is_outside(offset, forward, distance, across * 0.5f);
}
