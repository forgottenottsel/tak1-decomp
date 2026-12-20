#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
#endif
#endif

void av1_m2c_00334aa0(void *arg0, f32 fparg0) {
    f32 var_f0;
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg0) + (0x20)));
    if (temp_v0 != NULL) {
        var_f0 = (*(f32 *)((u8 *)(temp_v0) + (8)));
        do {
            var_f0 *= fparg0;
        } while (temp_v0 != NULL);
        (*(f32 *)((u8 *)(temp_v0) + (8))) = var_f0;
    }
}
s32 av1_m2c_0038e288(void *arg0) {
    void *temp_a1;

    temp_a1 = (*(void **)((u8 *)(arg0) + (0)));
    if ((temp_a1 == NULL) || ((*(s32 *)((u8 *)(arg0) + (4))) != (*(s32 *)((u8 *)(temp_a1) + (0x18)))) || !((*(s32 *)((u8 *)(temp_a1) + (0x10))) & 1)) {
        return 0;
    }
    return 1;
}
s32 av1_m2c_001f19c0(void *arg0) {
    s32 temp_a1;

    temp_a1 = (*(s32 *)((u8 *)(arg0) + (0x314)));
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0x320))) {
        return 0;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0x510))) {
        return 1;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0x650))) {
        return 2;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0x870))) {
        return 3;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0x958))) {
        return 4;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0xA40))) {
        return 5;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0xB60))) {
        return 6;
    }
    if (temp_a1 == OPENTAK_P2I(s32, (((u8 *)arg0) + 0xC5C))) {
        return 7;
    }
    if (temp_a1 != OPENTAK_P2I(s32, (((u8 *)arg0) + 0xDD4))) {
        return ((temp_a1 ^ OPENTAK_P2I(s32, (((u8 *)arg0) + 0xED4))) != 0) ? 0 : 9;
    }
    return 8;
}
