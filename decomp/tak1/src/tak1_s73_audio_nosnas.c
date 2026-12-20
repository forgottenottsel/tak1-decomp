#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 Audio Unit (-G0 -fno-common):
 * ee-gcc-2.95.3-136 -O2 -G0 -fno-common
 */

/* 0x003528d0 (36 B): float comparison if enabled */
s32 av1_s73as_003528d0(void *a0, void *a1, f32 a, s32 check, f32 b)
{
    (void)a0;
    (void)a1;
    if (check == 0) {
        return 1;
    }
    if (b < a) {
        return 1;
    }
    return 0;
}
