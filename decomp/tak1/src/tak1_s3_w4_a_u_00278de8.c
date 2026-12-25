#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 w;
    s32 h;
    u8 pad[0xc];
    s32 buf; /* u8 * */
} Grid;

typedef struct {
    u8 pad[0x1a4];
    Grid grid;
} Obj;

static inline void grid_set(Grid *g, s32 idx, u8 val) {
    ((u8 *)PS2_PTR(g->buf))[idx] = val;
}

void func_00278DE8(Obj *a0, u32 a1) {
    s32 i;
    for (i = 0; i < a0->grid.w; i++) {
        if (a1 & 4) {
            grid_set(&a0->grid, i * a0->grid.w, 0);
        }
        if (a1 & 1) {
            grid_set(&a0->grid, i, 0);
        }
        if (a1 & 8) {
            grid_set(&a0->grid, a0->grid.h + i * a0->grid.w, 0);
        }
        if (a1 & 2) {
            grid_set(&a0->grid, a0->grid.h * a0->grid.w + i, 0);
        }
    }
}
