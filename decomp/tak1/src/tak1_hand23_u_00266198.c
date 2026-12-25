/* Water: ripples on a grid of cells. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0xe0];
    f32 height;     /* 0xe0 */
    f32 step;       /* 0xe4: height change of one frame */
    f32 speed;      /* 0xe8 */
    f32 stiffness;  /* 0xec */
} Cell;
typedef struct {
    u8 pad000[0x94];
    s32 cells;      /* 0x094: address of width * depth cells */
    s32 width;      /* 0x098 */
    s32 depth;      /* 0x09c */
    u8 pad0a0[0x2fc];
    f32 damping;    /* 0x39c */
} Water;

extern f32 av1_g_0043f9bc[];/* seconds in this frame */

static __inline__ Cell *cell_at(const Water *water, s32 x, s32 z) {
    return &((Cell *)PS2_PTR(water->cells))[z * water->width + x];
}
/* The height of a neighbour, counting it; 0 when it is off the grid. */
static __inline__ f32 neighbour(const Water *water, s32 x, s32 z, f32 *count) {
    if (x < 0 || x >= water->width || z < 0 || z >= water->depth) return 0.0f;
    *count += 1.0f;
    return cell_at(water, x, z)->height;
}

/* Moves the water on by one frame: every cell is pulled towards its eight neighbours, then all heights change. */
void func_00266198(Water *water) {
    f32 seconds = av1_g_0043f9bc[0];
    s32 x, z;

    for (z = 0; z < water->depth; z++) {
        for (x = 0; x < water->width; x++) {
            Cell *cell = cell_at(water, x, z);
            f32 count = 0.0f;
            f32 sum = neighbour(water, x - 2, z, &count) + neighbour(water, x, z - 2, &count)
                      + neighbour(water, x + 2, z, &count) + neighbour(water, x, z + 2, &count)
                      + neighbour(water, x - 1, z, &count) + neighbour(water, x, z - 1, &count)
                      + neighbour(water, x + 1, z, &count) + neighbour(water, x, z + 1, &count);

            cell->speed += sum - count * cell->height;
            cell->speed *= water->damping;
            cell->step = cell->speed * seconds;
        }
    }
    for (z = 0; z < water->depth; z++) {
        for (x = 0; x < water->width; x++) {
            Cell *cell = cell_at(water, x, z);

            cell->height += cell->stiffness * cell->speed * seconds;
        }
    }
}
