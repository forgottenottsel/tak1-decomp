#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

/* a . b, in the x lane. */
static __inline__ ps2_u128 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 d;
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(r, one, acc, d);
    return r;
}

static __inline__ f32 as_float(ps2_u128 x) {
    f32 f;
    PS2_VU0J_QMFC2(f, x);
    return f;
}

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    s32 bits;
    PS2_FPU_MFC1(bits, __builtin_sqrtf(as_float(vec_dot(v, v))));
    return bits;
}

static __inline__ f32 vec_length(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return len;
}

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;  /* 0x40 */
} Actor;

extern void av1_fn_00227370(s32 self, f32 a, f32 b, f32 c);

/* Applies an effect at full strength inside `near`, fading to nothing at `far`. */
void func_002273C0(const Actor *self, ps2_u128 at, f32 time, f32 x, f32 y, f32 near, f32 far) {
    f32 d = vec_length(vec_sub(at, self->position));
    if (d < near) {
        av1_fn_00227370(PS2_ADDR(self), time, x, y);
    } else if (d < far) {
        f32 part = (far - d) / (far - near);
        av1_fn_00227370(PS2_ADDR(self), time, x * part, y * part);
    }
}
