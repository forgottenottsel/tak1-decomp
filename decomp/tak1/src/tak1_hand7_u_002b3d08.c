#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern void av1_fn_002b3998(s32 mtx);
extern s32 av1_fn_002b2640(s32 id, s32 a, s32 b, s32 flags, s32 mtx, s32 t1, s32 colors, u32 mask);

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Rgba;

/* The empty element constructor that C++ runs over a local Rgba[count]. */
#define CONSTRUCT_ARRAY(count) \
    { \
        s32 left_ = (count) - 1; \
        while (--left_ != -1) \
            ; \
    }

/* Draws a quad with the identity matrix and one colour (0xRRGGBB plus alpha) on all four corners. */
void func_002B3D08(u16 a, u16 b, u32 rgb, u8 alpha) {
    f32 mtx[16];
    Rgba corner[4];
    s32 i;
    CONSTRUCT_ARRAY(4)
    for (i = 0; i < 4; i++) {
        corner[i].r = (rgb & 0xff0000) >> 16;
        corner[i].g = (rgb & 0xff00) >> 8;
        corner[i].b = rgb;
        corner[i].a = alpha;
    }
    av1_fn_002b3998(PS2_ADDR(mtx));
    av1_fn_002b2640(0x12345678, a, b, 0x100, PS2_ADDR(mtx), 0, PS2_ADDR(corner), 0xffffffffU);
}
