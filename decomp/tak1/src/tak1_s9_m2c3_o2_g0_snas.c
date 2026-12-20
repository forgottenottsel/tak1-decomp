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

extern s32 av1_m2c_g_00440df8;
extern u8 av1_m2c_g_00440dec[];
extern void av1_m2c_fn_0021f030(void *a0, void *a1);
extern void av1_m2c_fn_0021f078(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_m2c_fn_002aac90(s32 a0);

void av1_m2c_002a3328(void) {
    s32 *var_s0;
    void *temp_v0;

    var_s0 = OPENTAK_I2P(s32 *, av1_m2c_g_00440df8);
    if (var_s0 != NULL) {
        do {
            av1_m2c_fn_002aac90(OPENTAK_P2I(s32, var_s0));
            var_s0 = OPENTAK_I2P(s32 *, *var_s0);
        } while (var_s0 != NULL);
    }
    av1_m2c_fn_0021f030(av1_m2c_g_00440dec, 0);
    temp_v0 = OPENTAK_ADDR(av1_m2c_g_00440dec) - 0xDC;
    av1_m2c_fn_0021f078(OPENTAK_P2I(s32, OPENTAK_ADDR(av1_m2c_g_00440dec)), (*(s32 *)((u8 *)(temp_v0) + (0xD8))), (*(s32 *)((u8 *)(temp_v0) + (8))), 0x90);
    av1_m2c_fn_0021f030(av1_m2c_g_00440dec + 0xC, 0);
}
