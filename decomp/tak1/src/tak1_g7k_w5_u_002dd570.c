#include "ps2_types.h"

extern void av1_fn_002dd7f8(void *a0);

typedef struct {
    f32 r;
    f32 g;
    f32 b;
} RgbF32;

void func_002DD570(u8 *self, u16 color) {
    if (color != *(u16 *)(self + 0x110) && color != 0xf81f) {
        RgbF32 c;
        *(u16 *)(self + 0x110) = color;
        c.r = (f32)(color & 0x1f) * 0.032258064f;
        c.g = (f32)((color >> 5) & 0x3f) * 0.015873017f;
        c.b = (f32)(color >> 11) * 0.032258064f;

        if (c.r < 0.0f) {
            c.r = 0.0f;
        } else if (c.r > 0.8f) {
            c.r = 1.0f;
        } else {
            c.r *= 1.25f;
        }

        if (c.g < 0.0f) {
            c.g = 0.0f;
        } else if (c.g > 0.8f) {
            c.g = 1.0f;
        } else {
            c.g *= 1.25f;
        }

        if (c.b < 0.0f) {
            c.b = 0.0f;
        } else if (c.b > 0.8f) {
            c.b = 1.0f;
        } else {
            c.b *= 1.25f;
        }

        *(RgbF32 *)(self + 0x114) = c;
        av1_fn_002dd7f8(self);
    }
}
