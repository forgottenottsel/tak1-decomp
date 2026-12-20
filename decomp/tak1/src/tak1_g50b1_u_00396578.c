#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00440f30[];
extern void av1_fn_00396fe8(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);

static __inline__ s32 get_stat_396578(void) {
    return av1_g_00440f30[0x34 / 4];
}

void av1_g50_00396578(s32 a0, s32 a1, s32 a2) {
    s32 rem = a1;
    while (rem > 0) {
        s32 chunk;
        PS2_MMI_PMINW_NV(chunk, 0x800, rem);
        av1_fn_00396fe8(a0, 0x40, chunk, a2, 2);
        rem -= chunk;
        a2 += chunk << 7;
        a0 += (s32)((u32)(chunk << 7) >> 8);
    }
    if (get_stat_396578() != 0) {
        *(s32 *)PS2_PTR(get_stat_396578() + 0x940) += 1;
        if (get_stat_396578() != 0) {
            *(s32 *)PS2_PTR(get_stat_396578() + 0x944) += a1 << 7;
        }
    }
}
