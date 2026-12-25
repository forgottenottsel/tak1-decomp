#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003334d8(void *m, ps2_u128 direction, s32 forward, s32 up, s32 fixed);

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    f32 length;
    s32 bits;
    one = ones();
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(one, one, acc, d);
    length = lane_x(one);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

/* The number those bits stand for: as_float leaves them in the main register, to_float moves them to the FPU. */
static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}
static __inline__ f32 to_float(s32 bits) {
    f32 f;
    PS2_FPU_MTC1(f, bits);
    return f;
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
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 factor) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* Gives v length 1; returns 0 and leaves it alone if it is too short for that. */
static __inline__ u8 try_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);

    if (division_overflows(1.0f, as_float(length))) return 0;
    *v = scaled(*v, 1.0f / to_float(length));
    return 1;
}
static __inline__ void mtx_identity(ps2_u128 *m) {
    ps2_u128 x;
    ps2_u128 y;
    ps2_u128 z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_SQC2_VF0(48, m);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    m[2] = z;
    PS2_VU0J_V2(mr32, xyzw, x, y);
    m[1] = y;
    m[0] = x;
}

/* Builds the matrix whose axis `forward` (0 to 2) points along a direction; the identity (and 0) if that is too short. */
s32 func_003333D0(ps2_u128 *m, ps2_u128 direction, s32 forward, s32 up, s32 fixed) {
    ps2_u128 n = direction;
    s32 r;
    if (try_normalize(&n)) {
        r = av1_fn_003334d8(m, n, forward, up, fixed);
    } else {
        mtx_identity(m);
        r = 0;
    }
    return r;
}
