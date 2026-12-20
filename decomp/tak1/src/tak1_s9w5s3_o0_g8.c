#include "ps2_types.h"

extern u32 av1_s9w5s3_gp_0042be04;
extern u8 av1_s9w5s3_g_003e78a8[];
extern u8 av1_s9w5s3_g_0041b2e0[];
extern u8 av1_s9w5s3_g_0041b308[];
extern u8 av1_s9w5s3_g_0041b340[];
extern u8 av1_s9w5s3_g_0041b368[];
extern u8 av1_s9w5s3_g_0041b390[];
extern u8 av1_s9w5s3_g_0042cf8c[];
extern u8 av1_s9w5s3_g_0042cf90[];
extern u8 av1_s9w5s3_g_0044d780[];
extern void av1_s9w5s3_fn_0035ac40(s32 a0);
extern void av1_s9w5s3_fn_0035acc8(void);
extern void av1_s9w5s3_fn_0035aef8(s32 a0);
extern void av1_s9w5s3_fn_0035af98(s32 a0);
extern void av1_s9w5s3_fn_0035faa0(s32 idx, u32 val);
extern void av1_s9w5s3_fn_0035fbc0(s32 a0, s16 a1, s16 a2);
extern void av1_s9w5s3_fn_00362138(void);
extern void av1_s9w5s3_fn_003621d8(void);
extern void av1_s9w5s3_fn_0038d258(u8 *fmt, ...);

void av1_s9w5s3_0035e6b0(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u32 val;

    val = arg2 & 0xFFFF0000U;
    arg2 &= 0xFFFFU;
    if (arg0 >= av1_s9w5s3_gp_0042be04) {
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b340);
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b2e0, arg0, av1_s9w5s3_gp_0042be04 - 1);
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b308);
        return;
    }
    if (arg1 >= 0x30U) {
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b340);
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b368, arg1);
        return;
    }
    if (arg2 >= 0x30U) {
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b340);
        av1_s9w5s3_fn_0038d258(av1_s9w5s3_g_0041b390, arg2);
        return;
    }
    av1_s9w5s3_fn_00362138();
    av1_s9w5s3_g_0044d780[arg0] = 2;
    av1_s9w5s3_g_003e78a8[arg2] = 3;
    av1_s9w5s3_fn_0035faa0((s32)arg2, val);
    av1_s9w5s3_fn_0035fbc0((s32)arg2, (s16)arg4, (s16)arg5);
    av1_s9w5s3_fn_0035ac40(0x2C);
    av1_s9w5s3_fn_0035aef8((s16)(((u16)arg0 << 8) | (u16)arg1));
    av1_s9w5s3_fn_0035aef8((s16)arg2);
    av1_s9w5s3_fn_0035aef8((s16)arg3);
    av1_s9w5s3_fn_0035aef8(*(s16 *)av1_s9w5s3_g_0042cf8c);
    av1_s9w5s3_fn_0035aef8(*(s16 *)av1_s9w5s3_g_0042cf90);
    av1_s9w5s3_fn_0035af98(arg6);
    av1_s9w5s3_fn_0035acc8();
    av1_s9w5s3_fn_003621d8();
}
