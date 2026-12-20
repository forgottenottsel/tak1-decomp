#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003398b0(s32);

#define VCALL0_0033C478(o, off) \
    PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x10) + (off) + 4))( \
        (o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x10) + (off)))

s32 func_0033C478(s32 a0, s32 a1) {
    s32 p;
    for (p = av1_fn_003398b0(a0 + 0xb2b0); p != 0; p = VCALL0_0033C478(p, 0x50)) {
        if (VCALL0_0033C478(p, 0xa0) == a1) {
            return p;
        }
    }
    return 0;
}
