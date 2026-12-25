#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif
s32 av1_s9w11s4_fn_00218490(s32 a0, s32 a1, u8 a2, s32 a3);
s32 av1_s9w11s4_fn_0021a658(s32 a0);
s32 av1_s9w11s4_fn_0021a6b0(s32 a0);
s32 av1_s9w11s4_fn_0021b4b8(s32 a0, void *a1, s32 a2);

struct av1_s_219888 {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 av1_s9w11s4_00219888(struct av1_s_219888 *a0, s32 a1, u8 a2) {
    a0->f8 = av1_s9w11s4_fn_00218490(0, a1, a2, 0);
    if (a0->f8 != 0) {
        a0->f0 = 2;
    } else {
        if (av1_s9w11s4_fn_0021b4b8(av1_s9w11s4_fn_0021a658(a1), &a0->f8, 2) == 0 &&
            av1_s9w11s4_fn_0021b4b8(av1_s9w11s4_fn_0021a6b0(a1), &a0->f8, 2) == 0) {
            return 0;
        }
        a0->f0 = 1;
    }
    return 1;
}
#ifdef __cplusplus
}
#endif
