#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 arg);
extern void av1_fn_002bdfe0(s32 script, s32 arg, f32 v);

typedef union { f32 f; u32 u; } FloatBits;

static __inline__ u32 float_exponent(f32 x) {
    FloatBits b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 divide_overflows(f32 n, f32 d) {
    u32 e = float_exponent(d);
    if (e != 0) return !(float_exponent(n) < e + 0x7f);
    return 1;
}

/* The number that a register holds the bits of. */
static __inline__ f32 from_bits(s32 bits) {
    f32 value;
    PS2_BITS_F32(value, bits);
    return value;
}

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(const ps2_u128 *v) {
    ps2_u128 one;
    ps2_u128 d;
    f32 sq;
    s32 bits;
    PS2_VU0J_ONE(one);
    d = *v;
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_MADDZK(one, d);
    PS2_VU0J_QMFC2(sq, one);
    PS2_FPU_MFC1(bits, __builtin_sqrtf(sq));
    return bits;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ void set_x(ps2_u128 *v, f32 f) {
    ps2_u128 q = *v;
    PS2_VU0J_SETI_K(x, q, f);
    *v = q;
}
static __inline__ void set_y(ps2_u128 *v, f32 f) {
    ps2_u128 q = *v;
    PS2_VU0J_SETI_K(y, q, f);
    *v = q;
}
static __inline__ void set_z(ps2_u128 *v, f32 f) {
    ps2_u128 q = *v;
    PS2_VU0J_SETI_K(z, q, f);
    *v = q;
}

/* Scales a vector to length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_len(v);
    if (!divide_overflows(1.0f, from_bits(length))) {
        *v = vec_scale(*v, 1.0f / from_bits(length));
    }
}

static __inline__ f32 vec_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ f32 vec_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }

/* Script command: pops x, y and z, normalises the vector and pushes z, y and x back. */
void func_0030AE60(s32 script, s32 arg) {
    ps2_u128 vec;
#if !defined(__mips__)
    vec = PS2_U128_ZERO;
#endif
    set_x(&vec, av1_fn_002be0f8(script, arg));
    set_y(&vec, av1_fn_002be0f8(script, arg));
    set_z(&vec, av1_fn_002be0f8(script, arg));
    vec_normalize(&vec);
    av1_fn_002bdfe0(script, arg, vec_z(vec));
    av1_fn_002bdfe0(script, arg, vec_y(vec));
    av1_fn_002bdfe0(script, arg, vec_x(vec));
}
