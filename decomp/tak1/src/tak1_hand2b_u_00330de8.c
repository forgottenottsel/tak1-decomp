#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042b7f4[];
extern s32 av1_g_0042b7f8[];
extern s32 av1_g_0042cf20[];
extern s32 av1_g_0042cf24[];
extern s32 av1_gp_0042b7f0;
extern s32 av1_gp_0042b7fc;
extern s32 av1_gp_0042cf20;
extern s32 av1_gp_0042cf24;
extern u8 av1_gp_0042b800;
extern s32 av1_fn_00330ba8(s32, s32, s32);
extern void av1_fn_00331060(void);
extern s32 av1_fn_003310b8(s32);
extern void av1_fn_00331528(s32);

s32 func_00330DE8(s32 a0, s32 a1, s32 a2) {
    s32 buf[4];
    s32 v, s;
    av1_g_0042b7f4[0] = PS2_ADDR(&av1_gp_0042b7f0);
    av1_g_0042b7f8[0] = PS2_ADDR(&av1_gp_0042b7f0);
    buf[0] = a0;
    av1_gp_0042b800 = a2;
    av1_gp_0042b7f0 = 0;
    av1_gp_0042cf24 = 0;
    av1_fn_00331060();
    v = av1_g_0042cf24[0];
    if (v == 0) return 0;
    av1_gp_0042cf20 = v;
    av1_gp_0042b7fc = av1_fn_003310b8(512);
    s = av1_fn_00330ba8(0, PS2_ADDR(buf), a1);
    if (s != 0) {
        *(u8 *)PS2_PTR(s + 4) |= 0x40;
        *(s32 *)PS2_PTR(s + 16) = av1_g_0042cf20[0];
    } else {
        av1_fn_00331528(av1_gp_0042cf20);
    }
    return s;
}
