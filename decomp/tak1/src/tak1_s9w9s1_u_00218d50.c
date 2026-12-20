#include "ps2_types.h"

extern void av1_s9w9s1_fn_002199a0(void *a0);
extern void av1_s9w9s1_fn_0021d098(s32 a0);

struct av1_s9w9s1_st_218d50 {
    u8 pad[0x18];
    s32 f18;
    s32 f1c;
    s32 f20;
};

void av1_s9w9s1_00218d50(struct av1_s9w9s1_st_218d50 *arg0) {
    if (arg0 == NULL) {
        return;
    }
    if (arg0->f1c == 0) {
        if (arg0->f18 != 0) {
            av1_s9w9s1_fn_0021d098(arg0->f18);
            arg0->f18 = 0;
        }
    } else {
        if (arg0->f1c != 0) {
            if (arg0->f20 != 0) {
                av1_s9w9s1_fn_0021d098(arg0->f20);
            }
            arg0->f20 = 0;
            arg0->f1c = 0;
        }
        arg0->f18 = 0;
    }
    av1_s9w9s1_fn_002199a0(arg0);
}
