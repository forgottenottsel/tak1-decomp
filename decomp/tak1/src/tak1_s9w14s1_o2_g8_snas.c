#include "ps2_types.h"

extern f32 av1_s9w14s1_fn_00349948(u8 *a0);
extern s32 av1_s9w14s1_fn_00287bc8(u8 *a0, s32 a1, s32 a2);
extern s32 av1_s9w14s1_fn_00288540(void);
extern s32 av1_s9w14s1_fn_00349910(u8 *a0, f32 v);
extern s32 av1_s9w14s1_fn_00349ac0(u8 *a0, s32 a1);
extern s32 av1_s9w14s1_fn_0034a130(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern s32 av1_s9w14s1_fn_0034a668(u8 *a0, u8 *a1, s32 a2);
extern s32 av1_s9w14s1_fn_0034b000(u8 *a0, u8 *a1, u8 *a2);
extern s32 av1_s9w14s1_fn_003821d0(u8 *a0, u8 *a1, char *a2);
extern s32 av1_s9w14s1_fn_00385298(char *a0, u8 *a1);
extern s32 av1_s9w14s1_g_0042820c;
extern u8 *av1_s9w14s1_fn_00350020(s32 a0);
extern u8 *av1_s9w14s1_g_0042b988;
extern u8 *av1_s9w14s1_gp_0042b988;
extern u8 av1_s9w14s1_g_003ded38[];
extern u8 av1_s9w14s1_g_004221b0[];
extern u8 av1_s9w14s1_g_00422358[];
extern u8 av1_s9w14s1_g_00422368[];
extern u8 av1_s9w14s1_g_00422378[];
extern u8 av1_s9w14s1_g_00422380[];
extern void av1_s9w14s1_fn_00349968(u8 *self, f32 v);
extern void av1_s9w14s1_fn_003499a8(u8 *a0, f32 f12);
extern void av1_s9w14s1_fn_0038131c(char *dst, const char *src);

void av1_s9w14s1_0011bd28(u8 *arg0) {
    if ((*(s32 (**)(u8 *))(*(u8 **)(arg0 + 0x1a0) + 0x35c))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x358)) != 0) {
        (*(void (**)(u8 *))(*(u8 **)(arg0 + 0x1a0) + 0x50c))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x508));
        if ((*(s32 (**)(u8 *))(*(u8 **)(arg0 + 0x1a0) + 0x35c))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1a0) + 0x358)) != 0) {
            u8 *g;
            av1_s9w14s1_fn_00349910(av1_s9w14s1_gp_0042b988, *(f32 *)(arg0 + 0x1b27c));
            av1_s9w14s1_fn_00349968(av1_s9w14s1_gp_0042b988, *(f32 *)(arg0 + 0x1b280));
            g = av1_s9w14s1_gp_0042b988;
            av1_s9w14s1_fn_003499a8(g, av1_s9w14s1_fn_00349948(g) * 0.75f);
        }
    }
}
s32 av1_s9w14s1_0013d8a0(u8 *arg0) {
    u8 sp[0x80];
    char sp80[0x80];
    s32 temp_v0;
    u8 *temp_s1;

    av1_s9w14s1_fn_0038131c(sp80, *(const char **)(av1_s9w14s1_g_003ded38 + (*(s32 *)(*(u8 **)(arg0 + 0x21c) + 4)) * 0x1c));
    if (av1_s9w14s1_fn_00385298(sp80, av1_s9w14s1_g_004221b0) != 0) {
        av1_s9w14s1_fn_003821d0(sp, av1_s9w14s1_g_00422358, sp80);
    }
    av1_s9w14s1_fn_00287bc8(sp, 0x19, 0x10);
    temp_s1 = av1_s9w14s1_g_0042b988;
    av1_s9w14s1_fn_0034a668(temp_s1, av1_s9w14s1_g_00422368, av1_s9w14s1_fn_00288540());
    av1_s9w14s1_fn_0034a130(av1_s9w14s1_g_0042b988, av1_s9w14s1_g_00422378, 4, 3);
    temp_v0 = av1_s9w14s1_fn_0034b000(av1_s9w14s1_g_0042b988, av1_s9w14s1_g_00422380, av1_s9w14s1_g_00422378);
    *(s32 *)(arg0 + 0x38f0) = temp_v0;
    {
        u8 *p = av1_s9w14s1_fn_00350020(temp_v0);
        u8 *a0 = av1_s9w14s1_g_0042b988;
        s32 a1 = av1_s9w14s1_g_0042820c;
        *(f32 *)(p + 8) = 40.0f;
        av1_s9w14s1_fn_00349ac0(a0, a1);
    }
    if (*(s32 *)(*(u8 **)(arg0 + 0x21c) + 0x10) == 2) {
        av1_s9w14s1_fn_00349ac0(av1_s9w14s1_g_0042b988, av1_s9w14s1_g_0042820c + 0xf0);
    }
    return 1;
}
