#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An animated vector: `value` moves to `target`. */
typedef struct {
    u8 pad000[0x27b];
    bool active;      /* 0x27b */
    bool accelerates; /* 0x27c */
    u8 mode;          /* 0x27d */
    u8 pad27e[0x72];
    ps2_u128 value;  /* 0x2f0 */
    ps2_u128 unit;   /* 0x300 */
    ps2_u128 target; /* 0x310 */
    ps2_u128 rate;   /* 0x320 */
    ps2_u128 accel;  /* 0x330 */
} Channel;

static inline f32 vec_x(ps2_u128 v) {
    f32 x;
    PS2_MMI_W0_F(x, v);
    return x;
}

static inline f32 vec_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

static inline f32 vec_z(ps2_u128 v) {
    f32 z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return z;
}

static inline void set_x(ps2_u128 *v, f32 x) {
    ps2_u128 t = *v;
    PS2_VU0J_SETI_K(x, t, x);
    *v = t;
}

static inline bool is_equal(f32 a, f32 b) { return a == b; }

static inline bool is_nonzero(ps2_u128 v) {
    return vec_x(v) != 0.0f || vec_y(v) != 0.0f || vec_z(v) != 0.0f;
}

static inline ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static inline ps2_u128 minus_x(ps2_u128 n, ps2_u128 v) { PS2_VU0J_VBC(sub, x, x, n, n, v); return n; }

/* Starts moving the x channel towards `scale` units over `time`; does nothing if it is already there. */
extern "C" void func_0032A2A0(Channel *self, s32 mode, f32 scale, f32 time, f32 spin) {
    f32 target = scale * vec_x(self->unit);

    if (!is_equal(vec_x(self->value), target)) {
        f32 change;
        bool moves;

        set_x(&self->accel, spin);
        set_x(&self->target, target);
        moves = is_nonzero(self->accel);
        change = vec_x(minus_x(from_f32(target), self->value));
        self->mode = (u8)mode;
        self->accelerates = moves;
        self->active = true;
        set_x(&self->rate, change / time);
    }
}
