#include "ps2_types.h"

s32 func_002F47B8(u8 *o, s32 i, s32 j) {
    s32 n;
    if (i < 0 || i >= (n = *(s32 *)(o + 0x1c)) || j < 0 || j >= n) {
        return -1;
    }
    i = (*(s32 **)(o + 0x20))[i];
    j = (*(s32 **)(o + 0x20))[j];
    if (j < i) {
        s32 t = i;
        i = j;
        j = t;
    }
    if (i < *(s32 *)(o + 0x18)) {
        return j + ((i * (n * 2 - i - 1)) >> 1);
    }
    return -1;
}
