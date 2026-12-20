#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Sony SDK split unit: ee-gcc-2.96 -O2 -G8 -fno-common */

#if defined(__mips__)
#define AV1_S72AS_REG32_V(addr) (*(volatile u32 *)(addr))
#else
extern volatile u32 av1_s72as_mmio_dummy;
#define AV1_S72AS_REG32_V(addr) (*((void)(addr), &av1_s72as_mmio_dummy))
#endif

/* 0x0036cc80 (20 B) */
void av1_s72as_0036cc80(void) {
    AV1_S72AS_REG32_V(0x10003000U) = 1U;
}
