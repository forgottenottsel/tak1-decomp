#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w9s5_gp_00427e0c;

s32 av1_s9w9s5_0021bba0(s32 a0, s32 a1, void *a2) {
    struct av1_s9w9s5_0021bba0_s {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fc;
        s32 f10;
        u8 f14;
        u8 pad15[3];
        s32 f18;
        s32 f1c;
    };
    struct av1_s9w9s5_0021bba0_s *p;

    p = (struct av1_s9w9s5_0021bba0_s *)a2;
    if (p->f14 != 0) {
        p->f1c = av1_s9w9s5_gp_00427e0c = 12;
        return 0;
    }
    av1_s9w9s5_gp_00427e0c = 0;
    p->f14 = 1;
    p->f18 = 3;
    p->f1c = 0;
    p->fc = a0;
    p->f10 = a1;
    return 0;
}

#ifdef __cplusplus
}
#endif
