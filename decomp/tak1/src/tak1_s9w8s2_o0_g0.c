#include "ps2_types.h"

extern s32 *av1_s9w8s2_fn_00221988(u8 *a0);
extern s32 av1_s9w8s2_fn_0021d098(s32 a0);
extern s32 av1_s9w8s2_fn_002218b0(u8 *a0);
extern s32 av1_s9w8s2_fn_002218f0(u8 *a0, s32 *a1);
extern s32 av1_s9w8s2_fn_002219c0(u8 *a0, s32 *a1);
extern s32 av1_s9w8s2_g_0042cb10;
extern u8 av1_s9w8s2_g_0042cae0[];
extern u8 av1_s9w8s2_g_0042caf0[];
extern u8 av1_s9w8s2_g_0042cb00[];

void av1_s9w8s2_0021f4f0(void) {
    s32 *sp0;

    while (av1_s9w8s2_fn_002218b0(av1_s9w8s2_g_0042cae0) == 0) {
        sp0 = av1_s9w8s2_fn_00221988(av1_s9w8s2_g_0042cae0);
        av1_s9w8s2_fn_0021d098(*sp0);
        *sp0 = 0;
        av1_s9w8s2_fn_002219c0(av1_s9w8s2_g_0042cae0, sp0);
        av1_s9w8s2_fn_002218f0(av1_s9w8s2_g_0042caf0, sp0);
    }
    while (av1_s9w8s2_fn_002218b0(av1_s9w8s2_g_0042cb00) == 0) {
        sp0 = av1_s9w8s2_fn_00221988(av1_s9w8s2_g_0042cb00);
        av1_s9w8s2_fn_0021d098(*sp0);
        *sp0 = 0;
        av1_s9w8s2_fn_002219c0(av1_s9w8s2_g_0042cb00, sp0);
        av1_s9w8s2_fn_002218f0(av1_s9w8s2_g_0042caf0, sp0);
    }
    av1_s9w8s2_g_0042cb10 = 0;
}
