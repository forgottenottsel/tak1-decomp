#include "ps2_types.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G0 -mno-split-addresses -fno-common -snas).
 */

#if defined(__mips__)
#define AV1_S8MNOS_RD_PTR(base, off) (*(u8 *const *)((const u8 *)(base) + (off)))
#else
#include <string.h>

u8 *av1_s8gc_ptr32_read(const void *base, s32 off);

#define AV1_S8MNOS_RD_PTR(base, off) av1_s8gc_ptr32_read((base), (off))
#endif

extern u8 *av1_s8gc_g_00421f38;
extern void av1_s8gc_c_0012d460_vp(void *);

void av1_s8gc_00124220(u8 *a0, s32 a1, f32 f1, u32 a2) {
    (void)a1;
    if (a0[0xc0] == 0U) {
        u8 *g = av1_s8gc_g_00421f38;
        *(u32 *)(a0 + 0xb8) = 0xbU;
        av1_s8gc_c_0012d460_vp(AV1_S8MNOS_RD_PTR(g, 0x38d8));
        *(f32 *)(a0 + 0xbc) = f1;
        a0[0xc0] = (u8)a2;
    }
}
