#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w11s1_fn_0021bd18(s32, s32);
extern s32 av1_s9w11s1_fn_0036b1b0(s32);
extern s32 av1_s9w11s1_fn_0036b7d8(s32, s32, void *, void *);
extern s32 av1_s9w11s1_fn_0036b9b8(void);
extern s32 av1_s9w11s1_fn_00380c84(s32, void *, s32);
extern s32 av1_s9w11s1_gp_00427e0c;
extern u8 av1_s9w11s1_g_0042cb20[];
extern u8 av1_s9w11s1_g_00435d40[];

struct s_0021be50 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad15[3];
    s32 f18;
    s32 f1C;
    u8 pad20[0x2C];
    s32 f4C;
    s32 f50;
    s32 f54;
};

s32 av1_s9w11s1_0021be50(struct s_0021be50 *a0, s32 *a1) {
    struct s_0021be50 *sp8;
#if !defined(__mips__)
    s32 spC = 0;
#else
    s32 spC;
#endif
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;

    sp8 = a0;
    switch (sp8->f18) {
    case 1:
        spC = 2;
        break;
    case 3:
        spC = 9;
        break;
    case 2:
        spC = 3;
        break;
    }
    if (sp8->f14 == 0) {
        return 1;
    }
    if (a1 != NULL) {
        *a1 = 0;
    }
    if (av1_s9w11s1_fn_0036b1b0(1) == 1) {
        return 0;
    }
    sp8->f14 = 0U;
    sp10 = av1_s9w11s1_fn_0036b9b8();
    if (sp10 != 0) {
        sp8->f1C = av1_s9w11s1_gp_00427e0c = av1_s9w11s1_fn_0021bd18(sp10, spC);
        return 1;
    }
    if (sp8->f18 == 2) {
        if (sp8->f50 != 0) {
            sp14 = sp8->f50;
            sp18 = sp8->f54;
            sp1C = sp8->f4C;
            sp8->f50 = 0;
            if (av1_s9w11s1_fn_0036b7d8(sp1C, 1, av1_s9w11s1_g_00435d40, av1_s9w11s1_g_0042cb20) == 0) {
                sp8->f1C = av1_s9w11s1_gp_00427e0c = av1_s9w11s1_fn_0021bd18(av1_s9w11s1_fn_0036b9b8(), spC);
            }
            av1_s9w11s1_fn_0036b1b0(0);
            av1_s9w11s1_fn_00380c84(sp18, av1_s9w11s1_g_00435d40, sp14);
        }
        sp8->f4 = sp8->f4 + sp8->f10;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
