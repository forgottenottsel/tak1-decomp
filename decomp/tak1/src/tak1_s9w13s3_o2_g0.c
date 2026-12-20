#include "ps2_types.h"

extern u8 av1_s9w13s3_g_003fb8a0[];
extern u8 av1_s9w13s3_g_00407388[];
extern u8 av1_s9w13s3_g_00425808[];
extern void * av1_s9w13s3_fn_00335de0(u8 *a0);
extern void * av1_s9w13s3_fn_0033b5d0(u8 *a0);
extern void * av1_s9w13s3_fn_00343a58(u8 *a0);
extern void av1_s9w13s3_fn_001b9458(void *p, void *v);
extern void av1_s9w13s3_fn_001be1d8(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s9w13s3_fn_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s9w13s3_fn_001f4060(void *self, void *a1);
extern void av1_s9w13s3_fn_001f40b0(void *self, void *a1);
extern void av1_s9w13s3_fn_0033f5a8(u8 *a0, u8 *a1);

void * av1_s9w13s3_001138d8(void *arg0) {
    u8 *p = (u8 *)arg0;
    u8 *s5 = p + 0x1c0;
    u8 *s4;
    u8 *s3;
    u8 *s1;
    u8 *s0;

    av1_s9w13s3_fn_0033b5d0(p);
    *(u8 **)(p + 0x1a0) = av1_s9w13s3_g_00407388;
    s4 = p + 0xb340;
    av1_s9w13s3_fn_00343a58(s4);
    s3 = p + 0xb540;
    av1_s9w13s3_fn_0033b5d0(s3);
    s1 = p + 0x16880;
    av1_s9w13s3_fn_0033b5d0(s1);
    s0 = p + 0x21bc0;
    av1_s9w13s3_fn_00335de0(s0);
    av1_s9w13s3_fn_0033f5a8(s5, s4);
    av1_s9w13s3_fn_0033f5a8(s5, s3);
    av1_s9w13s3_fn_0033f5a8(s5, s1);
    av1_s9w13s3_fn_0033f5a8(p + 0x16a40, s0);
    return arg0;
}
void av1_s9w13s3_001e0b80(void *arg0) {
    u8 *p = (u8 *)arg0;
    u8 *sub;

    av1_s9w13s3_fn_001be1d8(*(void **)p, av1_s9w13s3_g_003fb8a0, 1, 0);
    av1_s9w13s3_fn_001be1d8(*(void **)p, av1_s9w13s3_g_00425808, 1, 0);
    av1_s9w13s3_fn_001b9458(*(void **)p, p + 8);
    av1_s9w13s3_fn_001c19a0(*(void **)p, 0x200, 0, 0, 0, 1);
    sub = *(u8 **)(p + 0x9c);
    av1_s9w13s3_fn_001f4060(sub + 0xe8, sub + 0x180);
    sub = *(u8 **)(p + 0x9c);
    av1_s9w13s3_fn_001f40b0(sub + 0xe8, sub + 0x2a0);
}
void av1_s9w13s3_002fb070(void *arg0, f32 *arg1, f32 *arg2, OpenTakVec4 *arg3, f32 *arg4, OpenTakVec4 *arg5, OpenTakVec4 *arg6) {
    u8 *p = (u8 *)arg0;
    f32 *s1 = (f32 *)(p + 0x208);
    f32 *s2 = (f32 *)(p + 0x2a0);

    *arg1 = *(f32 *)(p + 0x200);
    arg2[0] = s1[0];
    arg2[1] = s1[1];
    arg2[2] = s1[2];
    arg2[3] = s1[3];
    arg2[4] = s1[4];
    arg2[5] = s1[5];
    arg2[6] = s1[6];
    arg2[7] = s1[7];
    arg2[8] = s1[8];
    *arg3 = *(OpenTakVec4 *)(p + 0x290);
    arg4[0] = s2[0];
    arg4[1] = s2[1];
    arg4[2] = s2[2];
    arg4[3] = s2[3];
    arg4[4] = s2[4];
    arg4[5] = s2[5];
    arg4[6] = s2[6];
    arg4[7] = s2[7];
    arg4[8] = s2[8];
    *arg5 = *(OpenTakVec4 *)(p + 0x2d0);
    *arg6 = *(OpenTakVec4 *)(p + 0x2e0);
}
