#include "ps2_types.h"

extern s32 av1_fn_0038ba28(u32 mode, const char *fmt, s32 len);
extern s32 av1_g_003eacc8;
extern s32 av1_g_003eacd0;
extern u8 *av1_g_003eaccc;
extern u8 *av1_g_003eacd4;
extern u8 av1_g_004599b0[];
extern u8 av1_g_00459a30[];

u32 func_00387EB8(u32 a0, const u8 *a1, u32 a2, s32 a3) {
    u32 i;
    s32 res;

    if (a3 == 1) {
        res = av1_fn_0038ba28(a0, (const char *)av1_g_004599b0, av1_g_003eacc8);
        av1_g_003eacc8 = 0;
        av1_g_003eaccc = av1_g_004599b0;
        return (u32)res;
    }

    for (i = 0; i < a2; i++) {
        *av1_g_003eaccc = a1[i];
        av1_g_003eaccc++;
        av1_g_003eacc8++;
        if (av1_g_003eacc8 > 0x7f) {
            res = av1_fn_0038ba28(a0, (const char *)av1_g_004599b0, av1_g_003eacc8);
            av1_g_003eaccc = av1_g_004599b0;
            av1_g_003eacc8 = 0;
            if (res == 0) {
                return 0;
            }
        }
    }
    return i;
}
u32 func_00388DB8(u32 a0, const u8 *a1, u32 a2, s32 a3) {
    u32 i;
    s32 res;

    if (a3 == 1) {
        res = av1_fn_0038ba28(a0, (const char *)av1_g_00459a30, av1_g_003eacd0);
        av1_g_003eacd0 = 0;
        av1_g_003eacd4 = av1_g_00459a30;
        return (u32)res;
    }

    for (i = 0; i < a2; i++) {
        *av1_g_003eacd4 = a1[i];
        av1_g_003eacd4++;
        av1_g_003eacd0++;
        if (av1_g_003eacd0 > 0x7f) {
            res = av1_fn_0038ba28(a0, (const char *)av1_g_00459a30, av1_g_003eacd0);
            av1_g_003eacd4 = av1_g_00459a30;
            av1_g_003eacd0 = 0;
            if (res == 0) {
                return 0;
            }
        }
    }
    return i;
}
