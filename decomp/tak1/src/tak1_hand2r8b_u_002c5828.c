#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c5780(void *self, ps2_u128 a1, void *a2);

s32 func_002C5828(u8 *self, ps2_u128 a1) {
    s32 i;
    s32 m = 5;
    for (i = 0; i < *(s32 *)(self + 0x38); i++) {
        void *p = PS2_PTR(((s32 *)(self + 0x3c))[i]);
        if (p != 0) {
            s32 r = av1_fn_002c5780(self, a1, p);
            if (r < m) {
                m = r;
            }
        }
    }
    return m;
}
