#include "ps2_types.h"

s32 av1_g50_003307b8(const u8 *buf, u32 len) {
    const u8 *p = buf + 2;
    while ((u32)(p - buf) < len) {
        if (p[0] == 0x3f && p[1] == 0x3e) {
            p += 2;
            return (s32)(p - buf);
        }
        p++;
    }
    return 0;
}
s32 av1_g50_00343320(const s8 *a, const s8 *b) {
    s32 i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) {
            return 0;
        }
        i++;
    }
    if (a[i] - b[i] > 0) {
        return -1;
    }
    return 0;
}
