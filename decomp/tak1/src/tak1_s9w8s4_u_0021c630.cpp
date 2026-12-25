#include "ps2_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w8s4_fn_0021be50(void *, s32 *);
extern s32 av1_s9w8s4_fn_0021c630(void *, s32, s32 *, s32 *, s32 *);
extern s32 av1_s9w8s4_gp_00427e0c;
extern u32 av1_s9w8s4_fn_00221680(void *);
extern u8 av1_s9w8s4_g_0043f9a0[];

struct Av1Async {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad15[3];
    s32 f18;
    s32 f1C;
};

s32 av1_s9w8s4_0021c630(void *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    struct Av1Async *sp14;
    u32 sp18;
    u32 sp1C;

    sp14 = (struct Av1Async *)arg0;
    if (sp14->f18 == 0) {
        sp14->f1C = av1_s9w8s4_gp_00427e0c = 0xB;
        if (arg4 != NULL) {
            *arg4 = av1_s9w8s4_gp_00427e0c;
        }
        return 1;
    }
    if (sp14->f14 == 0) {
        if (arg2 != NULL) {
            *arg2 = sp14->fC;
        }
        if (arg3 != NULL) {
            *arg3 = sp14->f10;
        }
        if (arg4 != NULL) {
            *arg4 = sp14->f1C;
        }
        sp14->f18 = 0;
        return 1;
    }
    if (arg1 == 0) {
        if (av1_s9w8s4_fn_0021be50(sp14, arg3) != 0) {
            return av1_s9w8s4_fn_0021c630(arg0, arg1, arg2, arg3, arg4);
        } else {
            if (arg4 != NULL) {
                *arg4 = sp14->f1C;
            }
            return 0;
        }
    } else if (arg1 < 0) {
        while (av1_s9w8s4_fn_0021be50(sp14, (s32 *)NULL) == 0) {
        }
        return av1_s9w8s4_fn_0021c630(arg0, arg1, arg2, arg3, arg4);
    } else {
        sp18 = av1_s9w8s4_fn_00221680(av1_s9w8s4_g_0043f9a0);
        sp1C = sp18 + arg1;
        while (av1_s9w8s4_fn_0021be50(sp14, (s32 *)NULL) == 0) {
            if (sp1C < av1_s9w8s4_fn_00221680(av1_s9w8s4_g_0043f9a0)) {
            }
        }
        return av1_s9w8s4_fn_0021c630(arg0, arg1, arg2, arg3, arg4);
    }
}

#ifdef __cplusplus
}
#endif
