#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void av1_s9w9s4_fn_00218a68(s32 a0);
extern void av1_s9w9s4_fn_0021b658(s32 a0);

struct s9w9s4_2199a0_arg {
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
        } b;
    } flags;
    s32 f4;
    s32 f8;
};

s32 av1_s9w9s4_002199a0(struct s9w9s4_2199a0_arg *arg0) {
    if ((u8)arg0->flags.b.bit0) {
        if (arg0->f8 != 0) {
            av1_s9w9s4_fn_0021b658(arg0->f8);
        }
        arg0->f8 = 0;
    } else if (arg0->flags.raw & 2) {
        av1_s9w9s4_fn_00218a68(arg0->f8);
        arg0->f8 = 0;
    } else {
        arg0->f8 = 0;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
