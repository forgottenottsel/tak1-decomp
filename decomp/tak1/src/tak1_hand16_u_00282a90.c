#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern s32 av1_fn_00380e38(s32 dst, s32 value, s32 size);

typedef struct {
    s32 points;     /* 0x00: cells + 1 */
    s32 cells;      /* 0x04 */
    s32 count;      /* 0x08: points squared */
    f32 inv_points; /* 0x0c */
    f32 inv_cells;  /* 0x10 */
    s32 data;       /* 0x14 */
} Grid;

static __inline__ f32 inverse(s32 n) { return 1.0f / (f32)n; }

/* Sets up a square grid of 2^shift cells a side and allocates its points, filling them when asked. */
void func_00282A90(Grid *grid, s32 shift, s32 elem_size, s32 fill, s32 value) {
    s32 cells = 1 << shift;
    s32 points = cells + 1;

    grid->inv_cells = inverse(cells);
    grid->inv_points = inverse(points);
    grid->points = points;
    grid->count = points * points;
    grid->cells = cells;
    grid->data = av1_fn_0021ca78(elem_size * grid->count, 16, 0);
    if (fill) av1_fn_00380e38(grid->data, value, elem_size * grid->count);
}
