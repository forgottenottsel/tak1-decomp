#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w9s5_fn_00218a00(s32);
extern s32 av1_s9w9s5_fn_0021b7d0(s32);

s32 av1_s9w9s5_00219a70(void *a0) {
    struct av1_s9w9s5_00219a70_s {
        u32 flag : 1;
        s32 f4;
        s32 f8;
    };

    if ((u8)(((struct av1_s9w9s5_00219a70_s *)a0)->flag) != 0) {
        return av1_s9w9s5_fn_0021b7d0(((struct av1_s9w9s5_00219a70_s *)a0)->f8);
    } else {
        return av1_s9w9s5_fn_00218a00(((struct av1_s9w9s5_00219a70_s *)a0)->f8);
    }
}

#ifdef __cplusplus
}
#endif
