#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 script, s32 ctx);
extern f32 av1_fn_002be0f8(s32 script, s32 ctx);
extern void av1_fn_001584a8(s32 self, void *goal, s32 mode, f32 speed);

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;  /* 0x40 */
    f32 rotation[9];    /* 0x50 */
} Object;

typedef struct {
    u8 pad_00[0xc8];
    s32 object;         /* 0xc8: the Object it runs for */
} Script;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* Third row of a 3x3 matrix: the forward direction. */
static __inline__ ps2_u128 mat3_forward(const f32 *m) { return vec_make(m[6], m[7], m[8]); }

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 f) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, f);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}

static __inline__ void set_y(ps2_u128 *v, f32 f) { ps2_u128 r = *v; PS2_VU0J_SETI_K(y, r, f); *v = r; }

typedef struct { ps2_u128 q; } Vector;
typedef union {
    f32 f;
    u32 u;
} FloatBits;

static __inline__ u32 float_exponent(f32 f) {
    FloatBits b;
    b.f = f;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 is_bad_division(f32 n, f32 d) {
    u32 e = float_exponent(d);
    if (e != 0) return !(float_exponent(n) < e + 0x7f);
    return 1;
}

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }

/* Length of a vector, as float bits. */
static __inline__ s32 vec_length_bits(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 squares;
    s32 bits;
    f32 f;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_T(acc, squares);
    PS2_VU0J_MADDZK_T(one, one, acc, squares);
    PS2_VU0J_QMFC2(f, one);
    PS2_FPU_SQRT_S(f, f);
    PS2_FPU_MFC1(bits, f);
    return bits;
}

/* Scales a vector to length 1; returns 0 when it is too short. */
static __inline__ u8 vec_normalize(ps2_u128 *v) {
    s32 length = vec_length_bits(*v);
    if (is_bad_division(1.0f, as_float(length))) return 0;
    *v = vec_scale(*v, 1.0f / as_float(length));
    return 1;
}

static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}

/* Script function: sends the object to a point 50 units ahead, turned to one side by an amount. */
void func_00166EB0(s32 script, s32 ctx) {
    s32 self = ((const Script *)PS2_PTR(script))->object;
    const Object *object = (const Object *)PS2_PTR(self);
    s32 side = av1_fn_002be098(script, ctx);
    f32 amount = av1_fn_002be0f8(script, ctx);
    f32 speed = av1_fn_002be0f8(script, ctx);
    Vector up = {vec_make(0.0f, 1.0f, 0.0f)};
    ps2_u128 position = object->position;
    ps2_u128 direction = mat3_forward(object->rotation);
    ps2_u128 goal;

    set_y(&direction, 0.0f);
    vec_normalize(&direction);
    direction = vec_add(direction, vec_scale(vec_scale(vec_cross(direction, up.q), amount), (f32)side));
    goal = vec_add(position, vec_scale(direction, 50.0f));
    av1_fn_001584a8(self, &goal, 0, speed);
}
