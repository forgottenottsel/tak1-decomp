#include "ps2_types.h"

extern s32 av1_s9w6s6_fn_0021d158(s32);
extern s32 av1_s9w6s6_fn_0034c0e8(s32 *, s32);
extern s32 av1_s9w6s6_fn_0034fca8(s32, u8 *, u32, s32, s32 *);
extern s32 av1_s9w6s6_fn_00358090(u8 *a0, s32 a1);
extern s32 av1_s9w6s6_fn_00358290(u8 *, s32, s32, s32);
extern s32 av1_s9w6s6_fn_00359838(s32 *, s32, s32);
extern s32 av1_s9w6s6_g_0042b9a4;
extern s32 av1_s9w6s6_g_0042b9a8;
extern s32 av1_s9w6s6_g_0042b9ac;
extern u32 av1_s9w6s6_fn_00358468(u8 *a0, s32 a1);
extern void av1_s9w6s6_fn_0034fdd8(u32 val);
extern void av1_s9w6s6_fn_00358218(u8 *self, s32 *a1);
extern void av1_s9w6s6_fn_003598b0(s32 *self, s32 a1);

s32 av1_s9w6s6_00356e98(register u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 spC;
    s32 sp10;
    u32 sp14;
    s32 sp20[4];
    s32 sp30;
    register s32 ret;

    (void)arg1;
    spC = arg2;
    arg3 -= 0x30;
    arg2 += 0x30;
    sp10 = av1_s9w6s6_fn_00358090(arg0, arg3);
    if (sp10 == 0) {
        av1_s9w6s6_fn_0034fdd8(7U);
        return 0;
    }
    if (av1_s9w6s6_fn_00358290(arg0, arg2, arg3, sp10) == 0) {
        av1_s9w6s6_fn_00358218(arg0, &sp10);
        av1_s9w6s6_fn_0034fdd8(0xAU);
        return 0;
    }
    sp14 = av1_s9w6s6_fn_00358468(arg0, sp10);
    if (sp14 == 0xFFFFFFFFU) {
        av1_s9w6s6_fn_00358218(arg0, &sp10);
        av1_s9w6s6_fn_0034fdd8(0xAU);
        return 0;
    }
    av1_s9w6s6_fn_00359838(sp20, av1_s9w6s6_g_0042b9a4 | av1_s9w6s6_g_0042b9a8 | av1_s9w6s6_g_0042b9ac, 0xAC44);
    av1_s9w6s6_fn_0034c0e8(sp20, spC);
    sp30 = av1_s9w6s6_fn_0034fca8(av1_s9w6s6_fn_0021d158(0x24), arg0, sp14, arg3, sp20);
    ret = sp30;
    av1_s9w6s6_fn_003598b0(sp20, 2);
    return ret;
}
