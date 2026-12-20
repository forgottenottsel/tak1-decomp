#include "ps2_types.h"

extern void *(*av1_s9w9s5_gp_00427e40)(s32, s32);
extern void *av1_s9w9s5_fn_0021d6e0(void *, s32, s32, s32);
extern void av1_s9w9s5_fn_0021e470(void *, void *);
extern void av1_s9w9s5_fn_0021e4f8(void *, void *);

void *av1_s9w9s5_0021da80(void *a0, s32 a1, s32 a2) {
    struct av1_s9w9s5_0021da80_s {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fc;
    };
    struct av1_s9w9s5_0021da80_s *v0;
    void *v1;

    v0 = (struct av1_s9w9s5_0021da80_s *)av1_s9w9s5_gp_00427e40(
        ((struct av1_s9w9s5_0021da80_s *)a0)->f8, a1);
    if (v0 == NULL) {
        return NULL;
    }
    v1 = av1_s9w9s5_fn_0021d6e0(a0, v0->f4, a1, a2);
    if (v0->fc == a1) {
        av1_s9w9s5_fn_0021e470(&((struct av1_s9w9s5_0021da80_s *)a0)->f8, v0);
        av1_s9w9s5_fn_0021e4f8(&((struct av1_s9w9s5_0021da80_s *)a0)->f4, v0);
    } else {
        v0->f4 = v0->f4 + a1;
        v0->fc = v0->fc - a1;
    }
    av1_s9w9s5_fn_0021e4f8(&((struct av1_s9w9s5_0021da80_s *)a0)->fc, v1);
    return v1;
}
