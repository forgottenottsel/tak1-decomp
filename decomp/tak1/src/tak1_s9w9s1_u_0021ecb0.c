#include "ps2_types.h"

extern void *av1_s9w9s1_fn_0021d5a0(void *a0);

struct av1_s9w9s1_st_ecb {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1[0x10];
    s32 f2c;
};

void av1_s9w9s1_0021ecb0(void *arg0, s32 *arg1, s32 *arg2) {
    struct av1_s9w9s1_st_ecb *spC;

    spC = (struct av1_s9w9s1_st_ecb *)av1_s9w9s1_fn_0021d5a0(arg0);
    if (spC != NULL && spC->f2c != 0x7fffffff) {
        if (arg1 != NULL) {
            *arg1 = spC->f2c;
        }
        if (arg2 != NULL) {
            *arg2 = spC->f18 - spC->f2c;
        }
    } else {
        if (arg1 != NULL) {
            *arg1 = 0;
        }
        if (arg2 != NULL) {
            *arg2 = 0;
        }
    }
}
