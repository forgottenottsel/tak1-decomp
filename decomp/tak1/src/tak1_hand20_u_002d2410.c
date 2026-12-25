#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_002d1fc0(f32 *matrix, s32 *order, f32 *sign, f32 *scratch, s32 n, f32 limit);
extern void av1_fn_002d2278(const f32 *matrix, const s32 *order, f32 *b, f32 *scratch, s32 n);

/* Solves matrix * x = b; b becomes x. Tells whether there is a solution; a pivot below `limit` counts as none. */
s32 func_002D2410(f32 *matrix, f32 *b, s32 *order, f32 *scratch, s32 n, f32 limit) {
    f32 sign;

    if (av1_fn_002d1fc0(matrix, order, &sign, scratch, n, limit)) {
        av1_fn_002d2278(matrix, order, b, scratch, n);
        return 1;
    }
    return 0;
}
