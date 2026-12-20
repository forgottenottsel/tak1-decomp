#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>

static inline s32 av1_s72as_rd_s32_sdk_ns1(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Sony SDK split unit: ee-gcc -O2 -G8 -fno-common -fno-schedule-insns */

extern u8 av1_s72as_0045d580[64];
extern s32 av1_s72as_003eb554[4];
extern s32 av1_s72as_0038dec8_ext(void *p, u32 a1, s32 a2);

/* 0x0038f9b8 (136 B) */
s32 av1_s72as_0038f9b8(void) {
#if !defined(__mips__)
    u8 *ctx = av1_s72as_0045d580;
    u32 steps = 0U;
    while (steps++ < 4096U) {
        if (av1_s72as_0038dec8_ext(ctx, 0x80000003U, 0) < 0) {
            return -1;
        }
        if (av1_s72as_rd_s32_sdk_ns1(ctx, 0x24) != 0) {
            av1_s72as_003eb554[0] = 0;
            return 0;
        }
    }
    return 0;
#else
    s32 i;
    while (1) {
        if (av1_s72as_0038dec8_ext(av1_s72as_0045d580, 0x80000003U, 0) < 0) {
            return -1;
        }
        if (*(s32 *)(av1_s72as_0045d580 + 0x24) != 0) {
            break;
        }
        i = 0x100000;
        do {
            --i;
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
        } while (i != -1);
    }
    av1_s72as_003eb554[0] = 0;
    return 0;
#endif
}
