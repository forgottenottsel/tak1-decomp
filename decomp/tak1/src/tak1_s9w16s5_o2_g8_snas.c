#include "ps2_types.h"

extern s32 av1_s9w16s5_g_0042ad4c;
extern u8 av1_s9w16s5_g_00415838[];
extern u8 av1_s9w16s5_g_00415900[];
extern u8 av1_s9w16s5_g_00415920[];
extern u8 av1_s9w16s5_g_004159c8[];
extern void av1_s9w16s5_fn_00321740(u8 *a0);
extern void av1_s9w16s5_fn_00324b80(void);

u8 * av1_s9w16s5_0030bc98(u8 *arg0) {
    s32 v;

    av1_s9w16s5_fn_00324b80();
    av1_s9w16s5_fn_00321740(arg0 + 0x4A0);
    v = av1_s9w16s5_g_0042ad4c;
    *(u8 **)(arg0 + 0x218) = av1_s9w16s5_g_00415900;
    *(u8 **)(arg0 + 0x1F0) = av1_s9w16s5_g_00415920;
    *(u8 **)(arg0 + 0x51C) = av1_s9w16s5_g_00415838;
    *(u8 **)(arg0 + 0x30) = av1_s9w16s5_g_004159c8;
    *(s32 *)(arg0 + 0x180) = v;
    *(s8 *)(arg0 + 0x521) = 0;
    return arg0;
}
