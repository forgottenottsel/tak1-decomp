#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define MOST_STEPS 20
#define ARRIVED 3

extern ps2_u128 av1_fn_00366640(void *path, s32 most, ps2_u128 *steps, s32 *count);
extern s32 av1_fn_002d0588(s32 count, ps2_u128 *steps, ps2_u128 from, ps2_u128 to, s32 a, s32 b);

/* Whether a path leads to a place. */
s32 func_003665A0(void *path, ps2_u128 to, s32 a, s32 b) {
    ps2_u128 steps[MOST_STEPS];
    ps2_u128 from;
    s32 count;
    s32 i;

    if (!path) return 0;
    for (i = MOST_STEPS - 1; i != -1; i--) { /* the constructor of a step does nothing */
    }
    from = av1_fn_00366640(path, MOST_STEPS, steps, &count);
    return av1_fn_002d0588(count, steps, from, to, a, b) == ARRIVED;
}
