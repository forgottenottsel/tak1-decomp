#include "ps2_types.h"

s32 func_0021DCE8(s32 a0, s32 a1) {
    u32 r = (a0 + 0xf) & 0xfffffff0U;
    r = (r - 0x10U) + ((u64)a1);
    return (s32)r;
}
