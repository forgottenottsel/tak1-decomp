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

void av1_m2c_001d3540(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v0 = OPENTAK_I2P(void *, (*(s32 *)((u8 *)(arg0) + (0))) + 0x2A8);
    temp_v1 = OPENTAK_I2P(void *, (*(s32 *)((u8 *)(arg0) + (0x9C))) + 0xE8);
    (*(f32 *)((u8 *)(arg0) + (0x15C))) = (f32) ((*(f32 *)((u8 *)(temp_v0) + (0x78))) / (*(f32 *)((u8 *)(temp_v1) + (0x218))));
    (*(f32 *)((u8 *)(arg0) + (0x160))) = (f32) ((*(f32 *)((u8 *)(temp_v0) + (0x78))) / (*(f32 *)((u8 *)(temp_v1) + (0x21C))));
}
