#include "ps2_types.h"

extern s32 av1_s9w8s6_fn_0035b7a8(void);
extern s32 av1_s9w8s6_fn_0035b888(s32 a0, s32 a1);
extern s32 av1_s9w8s6_g_0042cf8c[];
extern s32 av1_s9w8s6_g_0042cf90[];
extern s32 av1_s9w8s6_g_0044dc70[];
extern s32 av1_s9w8s6_gp_0042be04;
extern u16 av1_s9w8s6_g_003e74f0[];
extern u8 av1_s9w8s6_g_003e7550[];
extern u8 av1_s9w8s6_g_003e78a8[];
extern u8 av1_s9w8s6_g_003e78d8[];
extern u8 av1_s9w8s6_g_0041acb8[];
extern u8 av1_s9w8s6_g_0041acd0[];
extern u8 av1_s9w8s6_g_0041acf0[];
extern u8 av1_s9w8s6_g_0041ad10[];
extern u8 av1_s9w8s6_g_0041ad30[];
extern u8 av1_s9w8s6_g_0044d780[];
extern u8 av1_s9w8s6_g_0044d810[];
extern void av1_s9w8s6_fn_0035ac40(s32 a0);
extern void av1_s9w8s6_fn_0035acc8(void);
extern void av1_s9w8s6_fn_0035aef8(s16 a0);
extern void av1_s9w8s6_fn_0035af98(s32 a0);
extern void av1_s9w8s6_fn_0035faa0(s32 idx, u32 val);
extern void av1_s9w8s6_fn_0035fbc0(s32 a0, s16 a1, s16 a2);
extern void av1_s9w8s6_fn_00362138(void);
extern void av1_s9w8s6_fn_003621d8(void);
extern void av1_s9w8s6_fn_0038d258(const char *fmt, ...);

s32 av1_s9w8s6_0035b178(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 sp20;
    u32 sp24;
    s32 sp28;

    sp28 = 0;
    av1_s9w8s6_fn_00362138();
    if (a1 == 0x80) {
        a1 = av1_s9w8s6_fn_0035b7a8();
    } else if (a1 == 0x81) {
        while (1) {
            a1 = av1_s9w8s6_fn_0035b888(sp28, av1_s9w8s6_gp_0042be04 - 1);
            if (a1 != -1 && av1_s9w8s6_g_003e7550[a1] == 1) {
                break;
            }
            sp28 = a1 + 1;
            if (sp28 == av1_s9w8s6_gp_0042be04) {
                sp28 = -1;
                break;
            }
        }
    } else if (a1 == 0x82) {
        while (1) {
            a1 = av1_s9w8s6_fn_0035b888(sp28, av1_s9w8s6_gp_0042be04 - 1);
            if (a1 != -1 && av1_s9w8s6_g_003e7550[a1] == 0) {
                break;
            }
            sp28 = a1 + 1;
            if (sp28 == av1_s9w8s6_gp_0042be04) {
                sp28 = -1;
                break;
            }
        }
    }
    if (a1 < 0) {
        av1_s9w8s6_fn_0038d258((const char *)av1_s9w8s6_g_0041acb8);
        av1_s9w8s6_fn_0038d258((const char *)av1_s9w8s6_g_0041acd0);
        av1_s9w8s6_fn_003621d8();
        return -1;
    }
    if (a1 >= av1_s9w8s6_gp_0042be04) {
        av1_s9w8s6_fn_0038d258((const char *)av1_s9w8s6_g_0041acf0);
        av1_s9w8s6_fn_0038d258((const char *)av1_s9w8s6_g_0041ad10, a1);
        av1_s9w8s6_fn_0038d258((const char *)av1_s9w8s6_g_0041ad30);
        av1_s9w8s6_fn_003621d8();
        return -1;
    }
    av1_s9w8s6_g_0044d780[a1] = 2;
    av1_s9w8s6_g_003e74f0[a1] = 0x8080U;
    av1_s9w8s6_g_0044d810[a1] = 0;
    sp24 = (u32)a2 & 0xffff0000U;
    a2 &= 0xffff;
    if (a2 < 0 || a2 >= 0x30) {
        av1_s9w8s6_fn_003621d8();
        return -1;
    }
    if (a6 == 1 || a6 == 0) {
        av1_s9w8s6_g_003e78a8[a2] = 3;
        av1_s9w8s6_fn_0035faa0(a2, sp24);
        av1_s9w8s6_fn_0035fbc0(a2, (s16)a3, (s16)a4);
        a3 = av1_s9w8s6_g_0042cf8c[0];
        a4 = av1_s9w8s6_g_0042cf90[0];
    }
    av1_s9w8s6_g_003e78d8[a2] = (u8)a1;
    sp20 = a7;
    sp20 += a8 << 8;
    a2 += a1 << 8;
    if (a6 == 0x7e) {
        av1_s9w8s6_g_0044dc70[a1] = 0;
    }
    av1_s9w8s6_fn_0035ac40(1);
    av1_s9w8s6_fn_0035af98(a0);
    av1_s9w8s6_fn_0035aef8((s16)a2);
    av1_s9w8s6_fn_0035aef8((s16)a3);
    av1_s9w8s6_fn_0035aef8((s16)a4);
    av1_s9w8s6_fn_0035aef8((s16)a5);
    av1_s9w8s6_fn_0035aef8((s16)a6);
    av1_s9w8s6_fn_0035aef8((s16)sp20);
    av1_s9w8s6_fn_0035acc8();
    av1_s9w8s6_fn_003621d8();
    return a1;
}
