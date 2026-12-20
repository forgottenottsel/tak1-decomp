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

extern s32 av1_m2c_g_0042d2c8;
extern s32 av1_m2c_gp_0042d2c4;

void av1_m2c_0033fe48(void *arg0) {
    if ((*(u8 *)((u8 *)(arg0) + (0x19C))) == 0) {
        if (av1_m2c_gp_0042d2c4 == OPENTAK_P2I(s32, NULL)) {
            av1_m2c_gp_0042d2c4 = OPENTAK_P2I(s32, arg0);
        }
        if (av1_m2c_g_0042d2c8 != OPENTAK_P2I(s32, NULL)) {
            (*(void **)(OPENTAK_I2P(u8 *, (av1_m2c_g_0042d2c8)) + (0x194))) = arg0;
        }
        av1_m2c_g_0042d2c8 = OPENTAK_P2I(s32, arg0);
        (*(u8 *)((u8 *)(arg0) + (0x19C))) = 1U;
        (*(s32 *)((u8 *)(arg0) + (0x194))) = 0;
    }
}
