/* Terrain: painting a layer by height. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 size;     /* 0x00: cells along each side */
    u8 pad04[12];
    f32 spacing;  /* 0x10: distance between cells */
    s32 cells;    /* 0x14: address of one byte for each cell */
} Grid;
typedef struct {
    u8 pad000[0x1a4];
    Grid shade;       /* 0x1a4 */
    u8 pad1bc[0x24];
    u8 heights[4];    /* 0x1e0 */
} Terrain;

extern f32 av1_fn_00104688(void *heights, f32 x, f32 y); /* height at a point */

static __inline__ u8 cell(const Grid *grid, s32 x, s32 y) { return ((u8 *)PS2_PTR(grid->cells))[y * grid->size + x]; }
static __inline__ void set_cell(Grid *grid, s32 x, s32 y, u8 value) {
    ((u8 *)PS2_PTR(grid->cells))[y * grid->size + x] = value;
}

/* Fades the layer in between two heights: cells below the first are cleared, cells above the second are kept. */
void func_00278C68(Terrain *terrain, f32 low, f32 high) {
    f32 range = high - low;
    f32 scale = 1.0f / range;
    s32 x, y;

    for (x = 0; x < terrain->shade.size; x++) {
        for (y = 0; y < terrain->shade.size; y++) {
            f32 above = av1_fn_00104688(terrain->heights, (f32)x * terrain->shade.spacing, (f32)y * terrain->shade.spacing) - low;
            u8 value;

            if (above < 0.0f) value = 0;
            else if (above > range) continue;
            else value = (u8)(s32)((f32)cell(&terrain->shade, x, y) * (above * scale));
            set_cell(&terrain->shade, x, y, value);
        }
    }
}
