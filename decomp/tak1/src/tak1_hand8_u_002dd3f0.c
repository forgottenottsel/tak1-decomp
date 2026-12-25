#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002dd390(s32 self);

typedef struct Tint_2dd3f0 {
    s32 pad000[66];
    s32 mode;       /* 0x108 */
    s32 pad10c;
    u16 packed;     /* 0x110 */
    u16 pad112;
    f32 r;          /* 0x114 */
    f32 g;          /* 0x118 */
    f32 b;          /* 0x11c */
} Tint_2dd3f0;

#define MODE_NONE 0
#define MODE_PACKED 1
#define MODE_FLOAT 2

static __inline__ f32 f_min(f32 a, f32 b) {
    return b < a ? b : a;
}

/* Converts a colour between 5:6:5 and float storage when its mode changes. */
void func_002DD3F0(Tint_2dd3f0 *self, s32 mode) {
    switch (mode) {
    case MODE_NONE:
        break;
    case MODE_PACKED:
        if (self->mode == MODE_NONE) {
            av1_fn_002dd390(PS2_ADDR(self));
        } else if (self->mode == MODE_FLOAT) {
            f32 r = f_min(self->r, 1.0f);
            f32 g = f_min(self->g, 1.0f);
            f32 b = f_min(self->b, 1.0f);
            self->r = r;
            self->g = g;
            self->b = b;
            self->packed = ((s32)(r * 31.0f) & 31) | (((s32)(g * 63.0f) & 63) << 5) | (((s32)(b * 31.0f) & 31) << 11);
        }
        break;
    case MODE_FLOAT:
        if (self->mode == MODE_NONE) {
            av1_fn_002dd390(PS2_ADDR(self));
        } else if (self->mode == MODE_PACKED) {
            self->r = (f32)(self->packed & 31) * (1.0f / 31.0f);
            self->g = (f32)((self->packed >> 5) & 63) * (1.0f / 63.0f);
            self->b = (f32)(self->packed >> 11) * (1.0f / 31.0f);
        }
        break;
    }
    self->mode = mode;
}
