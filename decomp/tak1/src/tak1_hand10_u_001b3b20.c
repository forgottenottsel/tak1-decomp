#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9c4[]; /* current time */

typedef struct {
    ps2_u128 from;
    ps2_u128 to;
    f32 duration;    /* 0x20 */
    f32 start;       /* 0x24 */
    u8 pad_28[8];
} Blend;

typedef struct {
    u8 pad_000[0x20];
    ps2_u128 target; /* 0x020 */
    ps2_u128 pos;    /* 0x030 */
    u8 pad_040[0xc0];
    Blend pos_blend;    /* 0x100 */
    Blend target_blend; /* 0x130 */
} Camera;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

static __inline__ s32 nearly_zero(f32 v) {
    s32 r = 1;
    f32 a;
    PS2_FPU_ABS_S(a, v);
    if (!(a < 1e-7f)) {
        r = 0;
    }
    return r;
}

/* How far a blend has come, from 0 to 1. */
static __inline__ f32 progress(const f32 *duration, const f32 *start) {
    f32 t = 1.0f;
    u8 still = nearly_zero(*duration);
    if (!still) {
        f32 low;
        t = (av1_g_0043f9c4[0] - *start) / *duration;
        PS2_FPU_MAX_S(low, t, 0.0f);
        PS2_FPU_MIN_S(t, low, 1.0f);
    }
    return t;
}

/* From one point to another, starting and ending slowly (3 t^2 - 2 t^3). */
static __inline__ ps2_u128 ease(ps2_u128 from, ps2_u128 to, f32 t) {
    f32 k = 3.0f - 2.0f * t;
    f32 x = lane_x(from);
    f32 y = lane_y(from);
    f32 z = lane_z(from);
    return vector(x + (lane_x(to) - x) * k * t * t, y + (lane_y(to) - y) * k * t * t, z + (lane_z(to) - z) * k * t * t);
}

#define BLEND(b) ease((b).from, (b).to, progress(&(b).duration, &(b).start))
void func_001B3B20(Camera *self) {
    ps2_u128 pos = BLEND(self->pos_blend);
    ps2_u128 target = BLEND(self->target_blend);
    self->pos = pos;
    self->target = target;
}
