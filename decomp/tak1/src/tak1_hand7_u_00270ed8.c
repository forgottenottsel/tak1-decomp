#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_002126d0(f32 x);
extern void av1_fn_002b28c0(s32 sprite, s32 prim, s32 mask, s32 offset, s32 a, s32 b, void *colors);
extern u32 av1_fn_002b2c90(s32 sprite);
extern u32 av1_fn_002b2cd8(s32 sprite);

typedef struct { u8 r, g, b, a; } Color_270ed8;

typedef struct {
    u8 pad_00[0x44];
    s32 sprite;
    f32 fade_start;         /* fraction of the run at which the fade begins */
} Fader_270ed8;

/* Hides the sprite before its fade starts; afterwards shows it in grey with an alpha that grows to 255 at the end of the run. */
void func_00270ED8(Fader_270ed8 *self, f32 elapsed, f32 fraction) {
    Color_270ed8 corners[4];
    u32 alpha;

    if (elapsed < 0.0f || fraction < self->fade_start) {
        av1_fn_002b2cd8(self->sprite);
        return;
    }
    corners[0].r = 0x7f;
    corners[0].g = 0x7f;
    corners[0].b = 0x7f;
    alpha = av1_fn_002126d0((fraction - self->fade_start) / (1.0f - self->fade_start) * 255.0f);
    corners[0].a = alpha < 256 ? alpha : 255;
    corners[1] = corners[0];
    corners[2] = corners[0];
    corners[3] = corners[0];
    av1_fn_002b2c90(self->sprite);
    av1_fn_002b28c0(self->sprite, 0x46, 0x8000, 0x120, 0, 0, corners);
}
