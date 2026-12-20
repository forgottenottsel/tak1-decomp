#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b390(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_001b0ad8(u32 self, void *a1);

s32 func_0010C2F0(u8 *o) {
    s32 r;

    if (av1_fn_0010b390(o, 12, -1, -1) == 0) {
        return 0;
    }
    r = 0;
    if (*(s32 *)(o + 0x18) == 4) {
        r = av1_fn_001b0ad8(*(u32 *)(o + 0x30), o + 0x15c);
    }
    return r != 0;
}
