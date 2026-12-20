#include "ps2_types.h"

extern s32 av1_s9w11s1_fn_00218a00(s32 a0);
extern s32 av1_s9w11s1_fn_0021b7d0(s32 a0);
extern s32 av1_s9w11s1_fn_00221558(void *a0);

struct s_0021aee0 {
    s32 f0;
    s32 f4;
};

s32 av1_s9w11s1_0021aee0(register struct s_0021aee0 *a0) {
    if (av1_s9w11s1_fn_00221558(a0) != 0) {
        return av1_s9w11s1_fn_00218a00(a0->f4);
    } else {
        return av1_s9w11s1_fn_0021b7d0(a0->f4);
    }
}
