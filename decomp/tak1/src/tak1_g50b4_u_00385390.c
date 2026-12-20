#include "ps2_types.h"

extern u8 av1_g_0041e8a9[];

static __inline__ s32 to_lower(s32 c) {
    return (av1_g_0041e8a9[c] & 1) ? (c + 0x20) : c;
}

s32 av1_g50_00385390(const s8 *a0, const s8 *a1, u32 a2) {
    if (a2 == 0) {
        return 0;
    }
    while (--a2 != 0xffffffffu) {
        if (to_lower(*a0) != to_lower(*a1) || a2 == 0 || *a0 == 0 || *a1 == 0) {
            break;
        }
        a0++;
        a1++;
    }
    return to_lower(*(const u8 *)a0) - to_lower(*(const u8 *)a1);
}
