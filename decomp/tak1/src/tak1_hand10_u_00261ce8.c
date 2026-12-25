#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002841a0(void *grid, s32 column, s32 row);
extern void av1_fn_00332ea8(s32 body, void *bounds);

typedef struct {
    u8 pad_00[0x48];
    s32 flags; /* 1: fixed in place */
    u8 pad_4c[0xa0];
    f32 stiffness;
} Point;

typedef struct {
    u8 pad_000[0x50];
    u8 bounds[0x40];
    s32 body;
    u8 pad_094[4];
    s32 columns;
    s32 rows;
    f32 mass;
    u8 pad_0a4[0x2f4];
    u8 is_active;
    u8 pad_399[3];
    f32 damping;
} Cloth;

static __inline__ f32 clamp01(f32 x) {
    PS2_FPU_MAX_S(x, x, 0.0f);
    PS2_FPU_MIN_S(x, x, 1.0f);
    return x;
}

/* Gives every free point of a cloth its stiffness and sets how fast the cloth comes to rest. */
void func_00261CE8(Cloth *cloth, f32 stiffness, f32 drag) {
    f32 square;
    s32 row;
    s32 column;

    cloth->is_active = 1;
    stiffness /= cloth->mass;
    square = stiffness * stiffness;
    for (row = 0; row < cloth->rows; row++) {
        for (column = 0; column < cloth->columns; column++) {
            Point *point = (Point *)PS2_PTR(av1_fn_002841a0(cloth, column, row));
            if (!(point->flags & 1)) point->stiffness = square;
        }
    }
    cloth->damping = 1.0f - clamp01(drag);
    if (cloth->body) av1_fn_00332ea8(cloth->body + 0x10, cloth->bounds);
}
