#include "ps2_types.h"

extern s32 av1_s9w9s4_fn_00218848(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w9s4_fn_0021b6b0(s32 a0, s32 a1);
extern s32 av1_s9w9s4_fn_00221558(void *a0);

struct s9w9s4_21af68_obj {
    s32 f0;
    s32 f4;
};

s32 av1_s9w9s4_0021af68(register struct s9w9s4_21af68_obj *arg0, s32 arg1) {
    if (av1_s9w9s4_fn_00221558(arg0) != 0) {
        return av1_s9w9s4_fn_00218848(arg0->f4, arg1, 2);
    } else {
        return av1_s9w9s4_fn_0021b6b0(arg0->f4, arg1);
    }
}
