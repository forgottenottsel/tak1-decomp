#include "ps2_types.h"

extern f32 av1_fn_00349948(s32 a0);
extern s32 av1_fn_003688d0(void *a0, u8 a1, f32 f12);
extern s32 av1_gp_0042b988;
extern u8 av1_gp_0042c1f4;
extern void *av1_fn_0021d158(s32 a0);
extern void *av1_fn_00368800(void *p0);
extern void av1_fn_0034b4c0(s32 a0);
extern void av1_fn_00368818(void *self, u32 flags);

s32 func_00368230(void **a0) {
    f32 f;

    av1_fn_0034b4c0(av1_gp_0042b988);
    *a0 = av1_fn_00368800(av1_fn_0021d158(12));
    if (*a0 == 0) {
        return 0;
    }
    f = av1_fn_00349948(av1_gp_0042b988);
    if (av1_fn_003688d0(*a0, av1_gp_0042c1f4, f) == 0) {
        if (*a0 != 0) {
            av1_fn_00368818(*a0, 3);
        }
        *a0 = 0;
        return 0;
    }
    return 1;
}
