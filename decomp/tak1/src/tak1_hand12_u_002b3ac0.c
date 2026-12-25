#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441408[]; /* Manager */
extern s16 av1_fn_002b3798(s32 cell);
extern s16 av1_fn_002b37d0(s32 cell);
extern const void *av1_fn_00253ce8(s32 file);
extern s32 av1_fn_002b2448(void *view);
extern s32 av1_fn_002b2640(u16 texture, s32 layer, s32 order, s32 mode, const void *corners, const void *uvs, const void *colours,
                           s32 cell);
extern u16 av1_fn_002b36b0(s32 cell);
extern void av1_fn_002b3868(void *uvs, s32 cell);
extern void av1_fn_002b3a18(void *corners, s32 cell, f32 x, f32 y, f32 width, f32 height);

typedef struct {
    u8 pad_00[0xe];
    u16 extra;       /* 0x0e: cells that follow and belong to the same picture */
} Cell;

typedef struct {
    u8 pad_00[0x28];
    s32 cells;       /* 0x28: file */
} Manager;

typedef struct {
    f32 u, v;
} TexCoord;

#define MANAGER ((Manager *)(void *)av1_g_00441408)

typedef struct {
    u8 r, g, b, a;
} Colour;

static __inline__ void construct(s32 count) {
    for (count--; count != -1; count--) {
    }
}

/* Draws a picture with all its cells. Returns the last one drawn. */
s32 func_002B3AC0(void *view, s32 cell, u16 layer, u16 order, f32 x, f32 y, f32 scale_x, f32 scale_y, u32 rgb, u8 alpha) {
    ps2_u128 corners[4];
    TexCoord uvs[4];
    Colour colours[4];
    s32 drawn;
    s32 left;
    s32 i;
    construct(4);
    construct(4);
    av1_fn_002b2448(view);
    left = ((const Cell *)av1_fn_00253ce8(MANAGER->cells))[cell].extra;
    do {
        f32 dx, dy;
        for (i = 0; i < 4; i++) {
            colours[i].r = (u8)((rgb & 0xff0000) >> 16);
            colours[i].g = (u8)((rgb & 0xff00) >> 8);
            colours[i].b = (u8)(rgb & 0xff);
            colours[i].a = alpha;
        }
        dx = (f32)av1_fn_002b3798(cell) * scale_x;
        dy = (f32)av1_fn_002b37d0(cell) * scale_y;
        av1_fn_002b3a18(corners, cell, x + dx, y + dy, scale_x, scale_y);
        av1_fn_002b3868(uvs, cell);
        drawn = av1_fn_002b2640(av1_fn_002b36b0(cell), layer, order, 0x100, corners, uvs, colours, cell);
        cell++;
    } while (--left >= 0);
    return drawn;
}
