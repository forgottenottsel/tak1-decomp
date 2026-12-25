#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x; f32 y; } Vec2;
typedef struct { u8 pad0[8]; f32 width; f32 height; } Viewport;
extern s32 av1_fn_0010e3d0(void *viewport, f32 x, f32 y);

/* Converts a 0..1 screen point to centred view coordinates and passes it on. */
s32 func_0010E920(Viewport *self, const Vec2 *point) {
    return av1_fn_0010e3d0(self,
                           ((self->width + self->width) / self->width + 1.0f) * (point->x - 0.5f) * 0.5f,
                           ((self->height + self->height) / self->height + 1.0f) * (point->y - 0.5f) * 0.5f);
}
