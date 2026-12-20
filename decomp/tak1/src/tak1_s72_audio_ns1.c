#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <string.h>

static inline void av1_s72as_wr_u32_ns1(void *base, s32 off, u32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}

static inline void av1_s72as_wr_f32_ns1(void *base, s32 off, f32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Audio split unit:
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common -fno-schedule-insns -snas
 */

/* 0x00362bd0 (40 B) */
void av1_s72as_00362bd0(u8 *self) {
    f32 one = 1.0f;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
    self[0x00] = 0U;
    av1_s72as_wr_f32_ns1(self, 0x30, one);
    self[0x20] = 0U;
    av1_s72as_wr_f32_ns1(self, 0x24, one);
    av1_s72as_wr_u32_ns1(self, 0x2c, 0U);
    av1_s72as_wr_u32_ns1(self, 0x28, 0U);
    av1_s72as_wr_f32_ns1(self, 0x34, one);
#else
    self[0x00] = 0U;
    *(f32 *)(self + 0x30) = one;
    self[0x20] = 0U;
    *(f32 *)(self + 0x24) = one;
    *(u32 *)(self + 0x2c) = 0U;
    *(u32 *)(self + 0x28) = 0U;
    *(f32 *)(self + 0x34) = one;
#endif
}
