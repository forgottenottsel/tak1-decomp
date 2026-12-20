#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c6828(s32, s32);
extern s32 av1_fn_00380ef8();
extern u8 av1_g_0042b070[];
extern u8 av1_g_0042b078[];

s32 func_002FDD50(s32 a0) {
    s8 buf[112];
    s32 i;
    *(u64 *)buf = *(u64 *)av1_g_0042b070;
    av1_fn_00380ef8(PS2_ADDR(buf));
    for (i = 0; buf[i] != 0; i++) {
        if (buf[i] == 46) {
            buf[i] = 0;
            break;
        }
    }
    av1_fn_00380ef8(PS2_ADDR(buf), PS2_ADDR(av1_g_0042b078));
    av1_fn_002c6828(*(s32 *)PS2_PTR(a0), PS2_ADDR(buf));
    return 1;
}
