#include "ps2_types.h"

extern void av1_fn_00370020(void *a0);

s32 func_0036FFA8(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x40);
    s32 ret = 0;
    if (*(s32 *)(p + 4) != 0 && *(s32 *)(p + 8) != 0) {
        av1_fn_00370020(p);
        *(s32 *)(a0 + 8) = *(s32 *)(p + 0x118) - *(s32 *)(p + 0xac);
        *(s32 *)(p + 4) = 0;
        ret = 1;
    }
    return ret;
}
