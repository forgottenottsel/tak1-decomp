#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G8 -snas -fno-schedule-insns -fno-common).
 */

typedef struct {
    s32 f0; /* const void * */
    s32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} Av1S8GcG8Ns4095A0;

extern Av1S8GcG8Ns4095A0 av1_s8gc_ro_004095a0[];
extern u32 av1_s8gc_g_0042c670;

extern s32 av1_s8gc_c_00385298_ipp(const void *, const void *);

u32 *av1_s8gc_00152578(u32 *a0, const void *a1) {
    s32 i;
    for (i = 0; i < 249; i++) {
        if (av1_s8gc_c_00385298_ipp(PS2_PTR(av1_s8gc_ro_004095a0[i].f0), a1) == 0) {
            *a0 = av1_s8gc_ro_004095a0[i].fc;
            return a0;
        }
    }
    *a0 = av1_s8gc_g_0042c670;
    return a0;
}
