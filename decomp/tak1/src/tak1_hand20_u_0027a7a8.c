#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A round wave that spreads out from a point and dies away. */
typedef struct {
    u8 pad_00[0x1c];
    f32 start;          /* 0x1c */
    f32 now;            /* 0x20 */
    u8 pad_24[8];
    f32 x, z;           /* 0x2c */
    f32 rise;           /* 0x34: seconds until it is at full height */
    f32 hold;           /* 0x38: seconds it stays there */
    f32 fall;           /* 0x3c: seconds until it is gone */
    f32 speed;          /* 0x40 */
    u8 pad_44[4];
    f32 width;          /* 0x48 */
    f32 frequency;      /* 0x4c */
    f32 height;         /* 0x50 */
    f32 phase_end;      /* 0x54 */
    f32 phase_scale;    /* 0x58: one over phase_end */
} Ripple;

static __inline__ f32 f32_sqrt(f32 x) { f32 r; PS2_FPU_SQRT_S(r, x); return r; }
static __inline__ f32 f32_abs(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

/* How high the wave is at a point. */
f32 func_0027A7A8(const Ripple *self, f32 y, f32 x, f32 z) {
    f32 age = self->now - self->start;
    f32 dx = x - self->x;
    f32 dz = z - self->z;
    f32 phase = (f32_sqrt(dx * dx + dz * dz) - self->speed * age + self->width) * self->frequency;
    f32 height;

    (void)y;
    if (phase < 0.0f || phase > self->phase_end) return 0.0f;
    height = cosine(phase) * (1.0f - f32_abs(2.0f * (phase * self->phase_scale) - 1.0f)) * self->height;
    if (age < self->rise) return height * (age / self->rise);
    age -= self->rise;
    if (age < self->hold) return height;
    age -= self->hold;
    age -= self->fall;
    return height * (age / -self->fall);
}
