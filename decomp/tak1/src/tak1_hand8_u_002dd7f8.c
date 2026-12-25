#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 r, g, b;
} Color_2dd7f8;

typedef struct {
    u8 pad_000[0x10c];
    f32 min_luma;
    u8 pad_110[4];
    Color_2dd7f8 color;
    u8 pad_120[4];
    f32 luma;
    u8 luma_dirty;
    u8 pad_129[0x23];
    Color_2dd7f8 clamped;
    u8 clamped_dirty;
} Light_2dd7f8;

static __inline__ f32 abs_f32(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

static __inline__ s32 is_zero(f32 x) {
    return abs_f32(x) < 1e-07f;
}

static __inline__ f32 safe_div(f32 a, f32 b) {
    s32 zero = is_zero(b);
    return (zero & 0xff) ? 0.0f : a / b;
}

/* Copies a light's colour, scaled up where needed so that its luminance reaches the minimum. */
void func_002DD7F8(Light_2dd7f8 *self) {
    f32 luma;

    self->clamped = self->color;
    luma = self->color.r * 0.299f + self->color.g * 0.587f + self->color.b * 0.114f;
    if (luma < self->min_luma) {
        f32 scale = safe_div(self->min_luma, luma);
        f32 r = self->clamped.r * scale;
        f32 g = self->clamped.g * scale;
        f32 b = self->clamped.b * scale;

        self->clamped.r = r;
        self->clamped.g = g;
        self->clamped.b = b;
        luma = self->min_luma;
    }
    self->luma = luma;
    self->clamped_dirty = 0;
    self->luma_dirty = 0;
}
