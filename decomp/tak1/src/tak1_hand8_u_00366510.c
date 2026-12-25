#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002cfe48(s32 count, void *points, ps2_u128 from, s32 a3, s32 a4);
extern ps2_u128 av1_fn_00366640(s32 path, s32 max, void *points, void *count);

/* Tests a path of up to 20 points against a target. Returns 1 if the test reports 3. */
s32 func_00366510(s32 path, s32 a1, s32 a2) {
    ps2_u128 points[20];
    s32 count;
    ps2_u128 from;
    s32 i;
    if (path == 0) return 0;
    for (i = 19; i != -1; i--) {
    }
    from = av1_fn_00366640(path, 20, points, &count);
    return av1_fn_002cfe48(count, points, from, a1, a2) == 3;
}
