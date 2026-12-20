#include "ps2_types.h"

extern s32 av1_s9w9s5_fn_00218ae0(s32);
extern s32 av1_s9w9s5_fn_0021c630(void *, s32, s32 *, s32 *, s32 *);
extern s32 av1_s9w9s5_fn_00221558(void *);

s32 av1_s9w9s5_0021b170(register void *a0, s32 a1, s32 *a2, s32 *a3, s32 *a4) {
    struct av1_s9w9s5_0021b170_s {
        s32 f0;
        s32 f4;
    };

    if (av1_s9w9s5_fn_00221558(a0) != 0) {
        return av1_s9w9s5_fn_0021c630(
            (void *)(size_t)av1_s9w9s5_fn_00218ae0(((struct av1_s9w9s5_0021b170_s *)a0)->f4),
            a1, a2, a3, a4);
    } else {
        return av1_s9w9s5_fn_0021c630(
            (void *)(size_t)((struct av1_s9w9s5_0021b170_s *)a0)->f4,
            a1, a2, a3, a4);
    }
}
