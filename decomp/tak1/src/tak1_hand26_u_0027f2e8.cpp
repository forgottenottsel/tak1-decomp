#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x290];
    ps2_u128 scale; /* 0x290: across, height, along */
    f32 rate;       /* 0x2a0 */
} Waves;

extern "C" {
extern f32 av1_fn_002718f8(s32 table, f32 x, f32 y);
extern s32 av1_g_0043b820[];
}

/* A number in lane x of a vector, and back. */
static inline ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static inline f32 lane_x(ps2_u128 n) { f32 f; PS2_MMI_W0_F(f, n); return f; }
static inline ps2_u128 times_x(ps2_u128 n, const ps2_u128 &v) { PS2_VU0J_VBC(mul, x, x, n, n, v); return n; }
static inline ps2_u128 times_y(ps2_u128 n, const ps2_u128 &v) { PS2_VU0J_VBC(mul, y, x, n, n, v); return n; }
static inline ps2_u128 times_z(ps2_u128 n, const ps2_u128 &v) { PS2_VU0J_VBC(mul, z, x, n, n, v); return n; }
static inline ps2_u128 plus(ps2_u128 n, const ps2_u128 &by) { PS2_VU0J_VBC(add, x, x, n, n, by); return n; }

/* Height of the waves at (x, z) and time t: two noise lookups multiplied together. */
extern "C" f32 func_0027F2E8(const Waves *self, f32 t, f32 x, f32 z) {
    s32 noise = PS2_ADDR(av1_g_0043b820);
    f32 across = av1_fn_002718f8(noise, t * self->rate, lane_x(times_x(from_f32(x), self->scale)));
    f32 along = av1_fn_002718f8(noise, t * self->rate, lane_x(plus(times_z(from_f32(z), self->scale), from_f32(100.0f))));
    return lane_x(times_y(from_f32(across * along), self->scale));
}
