#include "ps2_types.h"

extern void av1_s9w9s5_fn_0021d2b8(void *);
extern void av1_s9w9s5_fn_00221128(void *, s32);
extern s32 av1_s9w9s5_fn_002218b0(void *);
extern s32 av1_s9w9s5_fn_00221988(void *);

void av1_s9w9s5_002211f0(register void *a0, register s32 a1) {
    struct av1_s9w9s5_002211f0_s {
        s32 f0;
        s32 f4;
        u8 f8;
    };

    if (((struct av1_s9w9s5_002211f0_s *)a0)->f8 != 0) {
        while (av1_s9w9s5_fn_002218b0(a0) == 0) {
            av1_s9w9s5_fn_00221128(a0, av1_s9w9s5_fn_00221988(a0));
        }
    }
    if ((a1 & 1) != 0) {
        av1_s9w9s5_fn_0021d2b8(a0);
        return;
    }
}
