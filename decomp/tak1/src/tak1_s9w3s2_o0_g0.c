#include "ps2_types.h"

extern s32 av1_s9w3s2_fn_0038b270(s32 a0);
extern s32 av1_s9w3s2_fn_0038b2b0(s32 a0);
extern s32 av1_s9w3s2_fn_0038e430(u8 *a0, u8 *a1);
extern s32 av1_s9w3s2_g_0042cf98;
extern s32 av1_s9w3s2_g_0044ddfc;
extern u8 av1_s9w3s2_g_0041bd48[];
extern u8 av1_s9w3s2_g_0041bd70[];
extern u8 av1_s9w3s2_g_0041bd88[];
extern u8 av1_s9w3s2_g_0041bda8[];
extern u8 av1_s9w3s2_g_0041bdc0[];
extern u8 av1_s9w3s2_g_0044de18[];
extern u8 av1_s9w3s2_g_0044de30[];
extern void av1_s9w3s2_fn_0035da78(s32 a0);
extern void av1_s9w3s2_fn_00360408(s32 a0);
extern void av1_s9w3s2_fn_00362138(void);
extern void av1_s9w3s2_fn_003621d8(void);
extern void av1_s9w3s2_fn_0038d258(const char *fmt, ...);

s32 av1_s9w3s2_003605b0(void) {
    s32 sp0;
    s32 sp4;

    if (av1_s9w3s2_g_0044ddfc == 1) {
        av1_s9w3s2_fn_00362138();
        av1_s9w3s2_fn_00360408(0);
        av1_s9w3s2_fn_0035da78(0);
        sp4 = av1_s9w3s2_fn_0038e430(av1_s9w3s2_g_0044de30, av1_s9w3s2_g_0044de18);
        if (sp4 == 0) {
            av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bd48);
            av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bd70);
            av1_s9w3s2_fn_003621d8();
            return -1;
        }
        sp0 = av1_s9w3s2_fn_0038b2b0(av1_s9w3s2_g_0042cf98);
        if (sp0 == -1) {
            av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bd48);
            av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bd88);
            av1_s9w3s2_fn_003621d8();
            return -1;
        }
        sp0 = av1_s9w3s2_fn_0038b270(av1_s9w3s2_g_0042cf98);
        if (sp0 == -1) {
            av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bd48);
            av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bda8);
            av1_s9w3s2_fn_003621d8();
            return -1;
        }
        av1_s9w3s2_g_0044ddfc = 0;
        av1_s9w3s2_fn_003621d8();
        return 0;
    } else {
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bd48);
        av1_s9w3s2_fn_0038d258((const char *)av1_s9w3s2_g_0041bdc0);
        return -1;
    }
}
