#include "ps2_types.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc-2.95.3-136 (-O2 -G8 -fno-common -fno-schedule-insns).
 */

extern const char av1_s8gc_ro_003e0a40[];
extern u8 *av1_s8gc_g_00422d38;
extern void av1_s8gc_c_00151a38_vppp(void *a0, const char *a1, void *a2);

void av1_s8gc_00143e38(void *a0) {
    const char *s = av1_s8gc_ro_003e0a40;
    void *g = av1_s8gc_g_00422d38;
    av1_s8gc_c_00151a38_vppp(a0, s, g);
}
