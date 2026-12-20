#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d9cc8(void *a0, s32 a1, s32 a2, s32 *out);
extern s32 av1_fn_002d9dc8(void *a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_002d9f78(void *self, s32 idx, s32 a2);

s32 func_002DA050(void *a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    s32 idx;
    s32 r = av1_fn_002d9cc8(a0, a1, a2, &idx);
    if (r != 0) {
        return r;
    }
    r = av1_fn_002d9dc8(a0, a1, idx, a3, t0);
    if (r != 0) {
        return r;
    }
    return av1_fn_002d9f78(a0, a1, idx);
}
