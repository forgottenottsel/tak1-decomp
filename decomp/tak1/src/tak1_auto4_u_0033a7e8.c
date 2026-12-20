#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define VCALL0_0033A7E8(o, off) \
    PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x10) + (off) + 4))( \
        (o) + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x10) + (off)))

s32 func_0033A7E8(s32 a0, s32 a1) {
    s32 p;
    for (p = VCALL0_0033A7E8(a0, 0x60); p != 0; p = VCALL0_0033A7E8(p, 0x50)) {
        if (a1 == *(s32 *)PS2_PTR(p + 0x14)) {
            return p;
        }
    }
    return 0;
}
