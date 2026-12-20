#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c830;
extern void av1_fn_00324b80(u8 *a0, s32 *a1);
extern void av1_fn_00321740(u8 *a0);
extern s32 av1_g_0042ad4c;
extern u8 av1_g_00415900[];
extern u8 av1_g_00415920[];
extern u8 av1_g_00415838[];
extern u8 av1_g_004159c8[];

u8 *func_0030BC20(u8 *arg0) {
    s32 v;

    av1_fn_00324b80(arg0, &av1_g_0042c830);
    av1_fn_00321740(arg0 + 0x4A0);
    v = av1_g_0042ad4c;
    *(u8 **)(arg0 + 0x218) = av1_g_00415900;
    *(u8 **)(arg0 + 0x1F0) = av1_g_00415920;
    *(u8 **)(arg0 + 0x51C) = av1_g_00415838;
    *(u8 **)(arg0 + 0x30) = av1_g_004159c8;
    *(s32 *)(arg0 + 0x180) = v;
    *(s8 *)(arg0 + 0x521) = 0;
    return arg0;
}
