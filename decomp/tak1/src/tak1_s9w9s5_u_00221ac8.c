#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w9s5_fn_002218f0(void *, s32);
extern s32 av1_s9w9s5_fn_00221bb8(void *, s32);
extern void av1_s9w9s5_fn_00221c00(void *, s32);
extern void av1_s9w9s5_fn_00221c98(void *, void *, s32);

void av1_s9w9s5_00221ac8(register void **a0, register s32 a1) {
    struct av1_s9w9s5_00221ac8_node {
        s32 f0;
        s32 f4;
        s32 next;
    };
    void *cur;

    if (*a0 == NULL) {
        av1_s9w9s5_fn_002218f0(a0, a1);
        return;
    }
    cur = *a0;
    while (cur != NULL && av1_s9w9s5_fn_00221bb8(cur, a1) != 0) {
        cur = PS2_PTR(((struct av1_s9w9s5_00221ac8_node *)cur)->next);
    }
    if (cur == NULL) {
        av1_s9w9s5_fn_00221c00(a0, a1);
        return;
    }
    av1_s9w9s5_fn_00221c98(a0, cur, a1);
}
