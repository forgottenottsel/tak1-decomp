#include "ps2_types.h"

s32 func_00299CC0(u32 mask) {
    s32 found = 0;
    u16 ones = 0;
    u16 res = 0;
    u16 i;
    for (i = 0; i < 32; i++) {
        if (!(mask & 1)) {
            if (!found) {
                res = ones;
                found = 1;
            }
        } else {
            ones++;
            if (found) {
                res = i + 1;
            }
        }
        mask >>= 1;
    }
    return res;
}
