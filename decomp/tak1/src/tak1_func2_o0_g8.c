#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00427e90;
extern s32 av1_gp_00427e98;
extern s32 av1_gp_00427e9c;
extern u64 av1_fn_00391d30();
extern u64 av1_g_0042cb48[2];
extern u8 *av1_gp_00427f1c;
extern u8 av1_gp_00427e8c;

s32 func_0021FF30(void) {
    s32 count;
    s32 stamp;
    register s32 *p;

    if (av1_gp_00427e8c != 0) {
        return av1_gp_00427e90;
    }
    count = 0;
    stamp = av1_gp_00427e9c;
    p = &stamp;
    count = *p;
    if ((u32)count < (u32)av1_gp_00427e9c) {
        (*(s32 *)(av1_gp_00427f1c + 4)) += 1;
    }
    av1_gp_00427e9c = count;
    *(s32 *)av1_gp_00427f1c = count;
    av1_gp_00427e98 = (s32)av1_fn_00391d30(av1_g_0042cb48[0], 0x48000ULL);
    return av1_gp_00427e98;
}
