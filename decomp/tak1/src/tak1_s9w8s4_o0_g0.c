#include "ps2_types.h"

extern s32 av1_s9w8s4_fn_0021d098(u8 *);
extern s32 av1_s9w8s4_fn_00357d80(s32);
extern s32 av1_s9w8s4_fn_0035ed10(u8 *, u32, u32, s32);
extern s32 av1_s9w8s4_fn_00380c84(u8 *, s32, u32);
extern u32 av1_s9w8s4_fn_00359a50(void *a0, u32 a1);
extern u32 av1_s9w8s4_fn_0038fa40(u32 val);
extern u8 *av1_s9w8s4_fn_0021ca78(u32, s32, s32);
extern void av1_s9w8s4_fn_0034fdd8(u32 val);
extern void av1_s9w8s4_fn_0035f648(u32 a0, s32 a1, u32 a2);
extern void av1_s9w8s4_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_s9w8s4_fn_0038fb28(u32);

s32 av1_s9w8s4_00358290(register void *arg0, s32 arg1, u32 arg2, s32 arg3) {
    u32 spC;
    u8 *sp10;
    u32 sp14;
    s32 sp18;

    spC = av1_s9w8s4_fn_00359a50(arg0, arg2);
    sp10 = av1_s9w8s4_fn_0021ca78(spC, 0x40, 0);
    if (sp10 == NULL) {
        av1_s9w8s4_fn_0034fdd8(8U);
        return 0;
    }
    av1_s9w8s4_fn_00380c84(sp10, arg1, arg2);
    if (spC != arg2) {
        av1_s9w8s4_fn_00380e38(sp10 + arg2, 0, spC - arg2);
    }
    sp14 = av1_s9w8s4_fn_0038fa40(spC);
    if (sp14 == 0) {
        av1_s9w8s4_fn_0021d098(sp10);
        av1_s9w8s4_fn_0034fdd8(9U);
        return 0;
    }
    sp18 = av1_s9w8s4_fn_0035ed10(sp10, sp14, spC, 1);
    if (sp18 != 0) {
        av1_s9w8s4_fn_0038fb28(sp14);
        av1_s9w8s4_fn_0021d098(sp10);
        av1_s9w8s4_fn_0034fdd8(0xAU);
        return 0;
    }
    av1_s9w8s4_fn_0035f648(sp14, arg3, spC);
    while (av1_s9w8s4_fn_00357d80(1) == 0) {
    }
    av1_s9w8s4_fn_0038fb28(sp14);
    av1_s9w8s4_fn_0021d098(sp10);
    return 1;
}
