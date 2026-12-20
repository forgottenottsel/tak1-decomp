#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Renderer (-O2 -G8 -fno-common -fno-schedule-insns). */

extern u32 av1_s8rn_gp_00428ad0;
extern void *av1_s8rn_gp_00428ad4;
extern void av1_s8rn_c_003949b0_vv(void);

void av1_s8rn_0025cf78(void) {
    typedef struct {
        u64 a;
        u64 b;
    } EntryCF78;
    EntryCF78 *arr;
    if (av1_s8rn_gp_00428ad0 == 0x20U) {
        av1_s8rn_c_003949b0_vv();
    }
    arr = (EntryCF78 *)av1_s8rn_gp_00428ad4;
    arr[av1_s8rn_gp_00428ad0].b = 0x4aULL;
    arr[av1_s8rn_gp_00428ad0].a = 0ULL;
    av1_s8rn_gp_00428ad0++;
}
