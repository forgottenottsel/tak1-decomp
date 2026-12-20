#include "ps2_types.h"

extern s32 av1_s9w8s5_fn_00218490(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_s9w8s5_fn_00218500(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w8s5_fn_00218a00(s32 a0);
extern s32 av1_s9w8s5_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w8s5_g_0044ddf8;
extern s32 av1_s9w8s5_g_0044ddfc;
extern s32 av1_s9w8s5_g_0044de00;
extern u8 av1_s9w8s5_g_0041bcf0[];
extern u8 av1_s9w8s5_g_0041bd10[];
extern u8 av1_s9w8s5_g_0041bd30[];
extern void av1_s9w8s5_fn_00218a68(s32 a0);
extern void av1_s9w8s5_fn_0021d098(s32 a0);
extern void av1_s9w8s5_fn_00220980(s32 a0);
extern void av1_s9w8s5_fn_00220ae0(u32 a0);
extern void av1_s9w8s5_fn_00221478(s32 a0);
extern void av1_s9w8s5_fn_0035ac40(s32 a0);
extern void av1_s9w8s5_fn_0035acc8(void);
extern void av1_s9w8s5_fn_0035aef8(s32 a0);
extern void av1_s9w8s5_fn_0038d258(const char *fmt, ...);

s32 av1_s9w8s5_0021a890(s32 a0, s32 *a1, s32 a2) {
    s32 spC;
    s32 sp10;
    s32 sp14;

    av1_s9w8s5_fn_00220980(0x10);
    spC = av1_s9w8s5_fn_00218490(0, a0, 0, 0);
    if (spC == 0) {
        if (a1 != NULL) {
            *a1 = 0;
        }
        av1_s9w8s5_fn_00221478(a2);
        av1_s9w8s5_fn_00220ae0(0x10U);
        return 0;
    }
    if (a1 == NULL) {
        a1 = &sp10;
    }
    *a1 = av1_s9w8s5_fn_00218a00(spC);
    if (*a1 <= 0) {
        av1_s9w8s5_fn_00218a68(spC);
        av1_s9w8s5_fn_00221478(a2);
        av1_s9w8s5_fn_00220ae0(0x10U);
        return 0;
    }
    sp14 = av1_s9w8s5_fn_0021ca78(*a1, 0x40, 0);
    if (sp14 == 0) {
        av1_s9w8s5_fn_00218a68(spC);
        av1_s9w8s5_fn_00220ae0(0x10U);
        return 0;
    }
    if (av1_s9w8s5_fn_00218500(sp14, *a1, spC) != *a1) {
        av1_s9w8s5_fn_0021d098(sp14);
        av1_s9w8s5_fn_00218a68(spC);
        av1_s9w8s5_fn_00221478(a2);
        av1_s9w8s5_fn_00220ae0(0x10U);
        return 0;
    }
    av1_s9w8s5_fn_00218a68(spC);
    av1_s9w8s5_fn_00220ae0(0x10U);
    return sp14;
}
s32 av1_s9w8s5_00360408(s32 a0) {
    if (a0 == 0 || a0 == 1 || a0 == 7 || a0 == 6) {
        if (av1_s9w8s5_g_0044ddfc == 1) {
            av1_s9w8s5_g_0044de00 = a0;
            av1_s9w8s5_fn_0035ac40(0x51);
            av1_s9w8s5_fn_0035aef8(1);
            av1_s9w8s5_fn_0035aef8((s16)a0);
            av1_s9w8s5_fn_0035acc8();
            if (a0 != 7 && a0 != 6) {
                av1_s9w8s5_g_0044ddf8 = 4;
            }
            return 0;
        } else {
            av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041bcf0);
            av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041bd10);
            return -1;
        }
    }
    if (a0 != 2 && a0 != 3 && a0 != 4) {
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041bcf0);
        av1_s9w8s5_fn_0038d258((const char *)av1_s9w8s5_g_0041bd30, a0);
        return -1;
    }
    av1_s9w8s5_g_0044ddf8 = a0;
    return 0;
}
