#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

void func_0033DDC8(f32 unused, f32 x, s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s1;
    void *temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    (void)unused;
    temp_a1 = arg1 << 9;
    temp_s0 = OPENTAK_I2P(void *, (temp_a1 + arg0 + 0x6100));
    temp_a1_2 = temp_a1 + 0x6100;
    temp_v1 = (*(void **)((u8 *)(temp_s0) + (0x1A0)));
    temp_s1 = arg0 + temp_a1_2;
    (*(s32 (**)(s32, s32))((u8 *)(temp_v1) + (0x3AC)))(temp_s1 + (*(s16 *)((u8 *)(temp_v1) + (0x3A8))), temp_a1_2);
    temp_v1_2 = (*(void **)((u8 *)(temp_s0) + (0x1A0)));
    (*(s32 (**)(s32, f32))((u8 *)(temp_v1_2) + (0x3BC)))(temp_s1 + (*(s16 *)((u8 *)(temp_v1_2) + (0x3B8))), x);
}
