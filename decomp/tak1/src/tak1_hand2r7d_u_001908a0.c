#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c8b0;
extern void av1_fn_00324b80(u8 *a0, s32 *a1);
extern s32 av1_g_0042ad48;
extern u8 av1_g_004001c0[];
extern u8 av1_g_004001e0[];
extern u8 av1_g_00400288[];

u8 *func_001908A0(u8 *arg0) {
    s32 v;

    av1_fn_00324b80(arg0, &av1_g_0042c8b0);
    v = av1_g_0042ad48;
    *(u8 **)(arg0 + 0x218) = av1_g_004001c0;
    *(u8 **)(arg0 + 0x1F0) = av1_g_004001e0;
    *(u8 **)(arg0 + 0x30) = av1_g_00400288;
    *(s32 *)(arg0 + 0x180) = v;
    *(s32 *)(arg0 + 0x4A0) = 0;
    return arg0;
}
