#include "ps2_types.h"

extern s16 av1_s9w8s4_gp_0042be30;
extern s32 av1_s9w8s4_fn_0035ac40(s32);
extern s32 av1_s9w8s4_fn_0035acc8(void);
extern s32 av1_s9w8s4_fn_0035aef8(s16);
extern s32 av1_s9w8s4_fn_0035da78(s32);
extern s32 av1_s9w8s4_fn_00360d98(void);
extern s32 av1_s9w8s4_g_003e7880[];
extern s32 av1_s9w8s4_g_0042bdcc[4];
extern s32 av1_s9w8s4_gp_0042bdc8;
extern s32 av1_s9w8s4_gp_0042bdd0[2];
extern s32 av1_s9w8s4_gp_0042bdd8[2];
extern s32 av1_s9w8s4_gp_0042bde0[2];
extern s32 av1_s9w8s4_gp_0042be54;
extern s32 av1_s9w8s4_gp_0042be58;
extern s8 av1_s9w8s4_gp_0042be08;
extern u16 av1_s9w8s4_g_0044b280[];
extern u16 av1_s9w8s4_g_0044c280[];
extern u32 av1_s9w8s4_gp_0042bd48;
extern u32 av1_s9w8s4_gp_0042be50;
extern u8 av1_s9w8s4_g_0041ab28[];
extern u8 av1_s9w8s4_g_0041ab48[];
extern u8 av1_s9w8s4_g_0041ab88[];
extern u8 av1_s9w8s4_g_0041aba0[];
extern u8 av1_s9w8s4_g_0041abd8[];
extern u8 av1_s9w8s4_g_0041ac08[];
extern u8 av1_s9w8s4_g_0041b170[];
extern u8 av1_s9w8s4_g_0041b188[];
extern u8 av1_s9w8s4_g_0041b1a8[];
extern void av1_s9w8s4_fn_00362138(void);
extern void av1_s9w8s4_fn_003621d8(void);
extern void av1_s9w8s4_fn_0038d258(const char *fmt, ...);

void av1_s9w8s4_0035acc8(void) {
    s32 sp0;
    s32 sp4;

    if (av1_s9w8s4_gp_0042be54 == -1) {
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041ab28);
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041ab48);
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041ab88);
        return;
    }
    if ((av1_s9w8s4_gp_0042bd48 + av1_s9w8s4_gp_0042be50 + 3) >= 0x400U) {
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041aba0);
        av1_s9w8s4_gp_0042be08 = 1;
        sp4 = av1_s9w8s4_fn_00360d98();
        while (sp4 == 1) {
            sp4 = av1_s9w8s4_fn_00360d98();
        }
        sp0 = av1_s9w8s4_fn_0035da78(0);
        av1_s9w8s4_gp_0042be08 = 0;
        if (sp0 == -1) {
            av1_s9w8s4_gp_0042be30 = 1;
            av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041abd8);
            return;
        } else {
            av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041ac08);
        }
    }
    av1_s9w8s4_gp_0042be30 = 0;
    av1_s9w8s4_g_0044b280[av1_s9w8s4_gp_0042bd48 + 2] = (u16)av1_s9w8s4_gp_0042be54;
    av1_s9w8s4_g_0044b280[av1_s9w8s4_gp_0042bd48 + 3] = (u16)av1_s9w8s4_gp_0042be50;
    for (sp0 = 0; (u32)sp0 < av1_s9w8s4_gp_0042be50; sp0++) {
        av1_s9w8s4_g_0044b280[av1_s9w8s4_gp_0042bd48 + sp0 + 4] = av1_s9w8s4_g_0044c280[sp0];
    }
    av1_s9w8s4_gp_0042bd48 += 2;
    av1_s9w8s4_gp_0042bd48 += av1_s9w8s4_gp_0042be50;
    av1_s9w8s4_gp_0042be58 += 1;
    av1_s9w8s4_gp_0042be50 = 0;
    av1_s9w8s4_gp_0042be54 = -1;
}
s32 av1_s9w8s4_0035dc18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp18;

    if ((arg0 >= 2) || (arg0 < 0)) {
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041b170);
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041b188, arg0);
        return -1;
    } else if (arg1 >= 0xA) {
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041b170);
        av1_s9w8s4_fn_0038d258((const char *)av1_s9w8s4_g_0041b1a8, arg1);
        return -1;
    }
    av1_s9w8s4_fn_00362138();
    sp18 = 1 - arg0;
    if (av1_s9w8s4_gp_0042bdd0[sp18] == 0) {
        av1_s9w8s4_gp_0042bdd8[arg0] = av1_s9w8s4_gp_0042bdc8;
    } else if (av1_s9w8s4_gp_0042bdd8[sp18] == av1_s9w8s4_gp_0042bdc8) {
        av1_s9w8s4_gp_0042bdd8[arg0] = av1_s9w8s4_g_0042bdcc[0];
    } else {
        av1_s9w8s4_gp_0042bdd8[arg0] = av1_s9w8s4_gp_0042bdc8;
    }
    av1_s9w8s4_gp_0042bdd0[arg0] = arg1;
    av1_s9w8s4_gp_0042bde0[arg0] = av1_s9w8s4_g_003e7880[arg1];
    av1_s9w8s4_fn_0035ac40(0x13);
    av1_s9w8s4_fn_0035aef8((s16)arg0);
    av1_s9w8s4_fn_0035aef8((s16)arg1);
    av1_s9w8s4_fn_0035aef8((s16)arg2);
    av1_s9w8s4_fn_0035aef8((s16)arg3);
    av1_s9w8s4_fn_0035aef8((s16)arg4);
    av1_s9w8s4_fn_0035aef8((s16)arg5);
    av1_s9w8s4_fn_0035acc8();
    av1_s9w8s4_fn_003621d8();
    return 0;
}
