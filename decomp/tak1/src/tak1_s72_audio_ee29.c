#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Audio split unit:
 * ee-gcc -O2 -G0 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections
 */

#if defined(__mips__)
static __inline__ f32 av1_s72as_fmax_ee29(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
static __inline__ f32 av1_s72as_fmin_ee29(f32 a, f32 b) {
    f32 res;
    __asm__("min.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}
#else
static inline f32 av1_s72as_fmax_ee29(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s72as_fmin_ee29(f32 a, f32 b) { return (a < b) ? a : b; }
static inline f32 av1_s72as_rd_f32_ee29(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) {
        memcpy(&v, (const u8 *)base + off, sizeof(v));
    }
    return v;
}
#endif

/* 0x00362f98 (44 B) */
f32 av1_s72as_00362f98(const u8 *self, f32 x) {
#if !defined(__mips__)
    f32 d;
    if (self == NULL) {
        return 0.0f;
    }
    d = av1_s72as_rd_f32_ee29(self, 0x10);
    return 1.0f - av1_s72as_fmin_ee29(av1_s72as_fmax_ee29(x / d, 0.0f), 1.0f);
#else
    return 1.0f - av1_s72as_fmin_ee29(av1_s72as_fmax_ee29(x / *(const f32 *)(self + 0x10), 0.0f), 1.0f);
#endif
}

/* 0x00362fc8 (44 B) */
f32 av1_s72as_00362fc8(const u8 *self, f32 x) {
#if !defined(__mips__)
    f32 d;
    if (self == NULL) {
        return 0.0f;
    }
    d = av1_s72as_rd_f32_ee29(self, 0x10);
    return av1_s72as_fmin_ee29(av1_s72as_fmax_ee29(x / d, 0.0f), 1.0f);
#else
    return av1_s72as_fmin_ee29(av1_s72as_fmax_ee29(x / *(const f32 *)(self + 0x10), 0.0f), 1.0f);
#endif
}

/* 0x003561c8 (80 B) */
f32 av1_s72as_003561c8(f32 x, f32 a, f32 b) {
    if (x <= a) {
        return 1.0f;
    }
    return av1_s72as_fmin_ee29(av1_s72as_fmax_ee29(1.0f - ((x - a) / (b - a)), 0.0f), 1.0f);
}
