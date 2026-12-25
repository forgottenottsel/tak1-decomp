#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void av1_s9w12s5_fn_002194c0(s32 a0);

s32 av1_s9w12s5_00218a68(s32 arg0) {
    s32 p;

    p = arg0;
    if (p == 0) {
        return 0;
    }
    av1_s9w12s5_fn_002194c0(p);
    return 1;
}

#ifdef __cplusplus
}
#endif
