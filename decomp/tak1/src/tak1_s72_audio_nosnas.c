#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>

static inline void av1_s72as_wr_u32_nosnas(void *base, s32 off, u32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}

static inline void av1_s72as_wr_f32_nosnas(void *base, s32 off, f32 val) {
    if (base != NULL) {
        memcpy((u8 *)base + off, &val, sizeof(val));
    }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.2 Audio split unit:
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common (without -snas)
 */

#if defined(__mips__)
typedef unsigned int Av1S72AsU128Nosnas __attribute__((mode(TI)));
#else
__extension__ typedef unsigned __int128 Av1S72AsU128Nosnas;
#endif

typedef struct Av1S72AsDstSub {
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
} Av1S72AsDstSub;

/* 0x00364a38 (48 B) */
s32 av1_s72as_00364a38(const u8 *src, u8 *dst) {
    Av1S72AsU128Nosnas v;
#if !defined(__mips__)
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    if (src == NULL || dst == NULL) {
        return 0;
    }
    memcpy(&v, src + 0x70, sizeof(v));
    memcpy(&f0, (const u8 *)&v, sizeof(f0));
    memcpy(&f1, (const u8 *)&v + 4, sizeof(f1));
    av1_s72as_wr_u32_nosnas(dst, 0, 0U);
    av1_s72as_wr_f32_nosnas(dst, 4, f0);
    av1_s72as_wr_f32_nosnas(dst, 8, f1);
    av1_s72as_wr_f32_nosnas(dst, 12, f0);
    av1_s72as_wr_f32_nosnas(dst, 16, f1);
    return 1;
#else
    u32 hi;
    f32 fx;
    f32 fy;
    Av1S72AsDstSub *sub;
    *(u32 *)(dst + 0) = 0U;
    v = *(const Av1S72AsU128Nosnas *)(src + 0x70);
    __asm__("pextuw %0, $0, %3\n\tmtc1 %3, %1\n\tmtc1 %0, %2"
            : "=&r"(hi), "=f"(fx), "=f"(fy)
            : "r"(v));
    sub = (Av1S72AsDstSub *)(dst + 4);
    *(f32 *)(dst + 4) = fx;
    sub->f1 = fy;
    sub->f2 = fx;
    sub->f3 = fy;
    return 1;
#endif
}
