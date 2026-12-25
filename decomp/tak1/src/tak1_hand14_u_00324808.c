#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042cf28;       /* the largest float */
extern f32 av1_fn_0037d1a8(f32 x);

typedef struct {
    f32 f00;             /* 0x00 */
    f32 limit;           /* 0x04 */
    f32 half_gain;       /* 0x08 */
    f32 start;           /* 0x0c */
} Curve;

static __inline__ f32 square_root(f32 x) {
    f32 r;
    PS2_FPU_SQRT_S(r, x);
    return r;
}

static __inline__ f32 magnitude(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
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

/* Natural logarithm of num / den. */
static __inline__ f32 log_ratio(f32 num, f32 den) {
    if (division_overflows(num, den)) {
        return av1_gp_0042cf28;
    }
    return av1_fn_0037d1a8(num / den);
}

static __inline__ f32 inverse_tanh(f32 x) {
    f32 rest = 1.0f - x * x;
    if (rest <= 0.0f) {
        return av1_gp_0042cf28;
    }
    return log_ratio(1.0f + x, square_root(rest));
}

/* Sets up a curve that levels off at limit and starts at value. */
s32 func_00324808(Curve *self, f32 limit, f32 gain, f32 value) {
    if (limit <= magnitude(value) || gain < 0.0f) {
        return 0;
    }
    self->limit = limit;
    self->half_gain = gain * 0.5f;
    self->start = inverse_tanh(value / limit);
    return 1;
}
