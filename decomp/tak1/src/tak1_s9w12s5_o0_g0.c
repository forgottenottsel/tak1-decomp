#include "ps2_types.h"

extern s32 av1_s9w12s5_fn_00221988(void *a0);
extern void av1_s9w12s5_fn_002219c0(void *a0, s32 a1);

s32 av1_s9w12s5_00220f38(register s32 *arg0) {
    return *arg0;
}
void av1_s9w12s5_00221a50(register void *arg0) {
    while (av1_s9w12s5_fn_00221988(arg0) != 0) {
        av1_s9w12s5_fn_002219c0(arg0, av1_s9w12s5_fn_00221988(arg0));
    }
}
