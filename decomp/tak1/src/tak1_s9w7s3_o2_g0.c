#include "ps2_vu0_mmi.h"

extern const char *av1_s9w7s3_fn_002f4958(u8 *a0, s32 a1);
extern const char *av1_s9w7s3_fn_002f4998(u8 *a0, s32 a1);
extern f32 av1_s9w7s3_fn_00341120(const f32 *p0);
extern s32 av1_s9w7s3_fn_00322a90(void);
extern s32 av1_s9w7s3_fn_0033bc00(u8 *, s32, s32);
extern s32 av1_s9w7s3_fn_0033bfb8(u8 *a0, s32 a1);
extern s32 av1_s9w7s3_fn_0033bfd8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 av1_s9w7s3_fn_00381438(const char *s);
extern s32 av1_s9w7s3_fn_00382258(s32, u8 *, ...);
extern u8 av1_s9w7s3_g_0040e5a8[];
extern u8 av1_s9w7s3_g_0040e5d8[];
extern void *av1_s9w7s3_fn_0021d208(s32);
extern void av1_s9w7s3_fn_0033aaa8(u8 *, s32, f32);
extern void av1_s9w7s3_fn_0033b310(u8 *self, s32 a1);
extern void av1_s9w7s3_fn_0033bd40(u8 *self);
extern void av1_s9w7s3_fn_0033bdf0(u8 *a0, s32 a1);
extern void av1_s9w7s3_fn_0033bff8(u8 *a0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w7s3_fn_0033c310(u8 *a0, s32 a1, s32 a2);
extern void av1_s9w7s3_fn_0033c328(u8 *self, s32 key);
extern void av1_s9w7s3_fn_00345800(f32 *p0, f32 f0);
extern void av1_s9w7s3_fn_0038131c(char *dst, const char *src);

void av1_s9w7s3_0012a908(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    u8 *temp_s1;
    f32 f0;

    f0 = 0.75f;
    temp_s1 = arg0 + 0x1DB30;
    av1_s9w7s3_fn_0033bd40(temp_s1);
    av1_s9w7s3_fn_0033b310(temp_s1, arg1);
    av1_s9w7s3_fn_0033bfb8(temp_s1, arg2);
    av1_s9w7s3_fn_0033bc00(temp_s1, arg3, arg5);
    av1_s9w7s3_fn_0033bc00(temp_s1, arg4, arg6);
    av1_s9w7s3_fn_0033c328(temp_s1, arg5);
    av1_s9w7s3_fn_0033aaa8(temp_s1, 0, f0);
    av1_s9w7s3_fn_0033bdf0(temp_s1, arg6);
    av1_s9w7s3_fn_0033bfd8(temp_s1, 1.0f, f0, 0.3f, 1.0f);
    av1_s9w7s3_fn_0033bff8(temp_s1, 30.0f, -4.0f, 0.5f);
    av1_s9w7s3_fn_00345800((f32 *)(arg0 + 0x23C30), av1_s9w7s3_fn_00341120((const f32 *)temp_s1) - 40.0f);
    av1_s9w7s3_fn_0033c310(temp_s1, arg7, (arg8 == 0) ? (s32)(size_t)arg0 : arg8);
}
s32 av1_s9w7s3_0022e968(void *arg0, s32 arg1) {
    f32 m[12];

    if ((*(s32 *)((u8 *)(arg0) + 0)) & 1) {
        return 0;
    }
    if ((av1_s9w7s3_fn_00382258(arg1, av1_s9w7s3_g_0040e5a8,
            &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8]) != 9) &&
        (av1_s9w7s3_fn_00382258(arg1, av1_s9w7s3_g_0040e5d8,
            &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8]) != 9)) {
        return 0;
    }
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0) = m[0];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 4) = m[1];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 8) = m[2];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xC) = m[3];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0x10) = m[4];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0x14) = m[5];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0x18) = m[6];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0x1C) = m[7];
    *(f32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0x20) = m[8];
    return 1;
}
void av1_s9w7s3_00267550(void *arg0) {
    char **temp_s0;
    char **temp_s0_2;
    s32 temp_a0;
    s32 temp_s1;
    s32 temp_s1_2;
    const char *temp_v0;
    const char *temp_v0_2;
    s32 var_s4;
    u8 *temp_v1;
    u8 *sub;
    u8 *temp_v0_3;

    var_s4 = 0;
    temp_v1 = *(u8 **)((u8 *)(arg0) + 0);
    temp_a0 = *(s32 *)(temp_v1 + 0x18);
    *(s32 *)((u8 *)(arg0) + 0x14) = temp_a0;
    *(s32 *)((u8 *)(arg0) + 0x18) = *(s32 *)(temp_v1 + 0x1C);
    *(void **)((u8 *)(arg0) + 0x1C) = av1_s9w7s3_fn_0021d208(temp_a0 * 4);
    *(void **)((u8 *)(arg0) + 0x20) = av1_s9w7s3_fn_0021d208(*(s32 *)((u8 *)(arg0) + 0x18) * 4);
    if (*(s32 *)((u8 *)(arg0) + 0x14) > 0) {
        do {
            temp_v0 = av1_s9w7s3_fn_002f4958(*(u8 **)((u8 *)(arg0) + 0), var_s4);
            if (temp_v0 != NULL) {
                temp_s1 = var_s4 * 4;
                temp_s0 = (char **)((size_t)temp_s1 + (size_t)*(void **)((u8 *)(arg0) + 0x1C));
                *temp_s0 = (char *)av1_s9w7s3_fn_0021d208(av1_s9w7s3_fn_00381438(temp_v0) + 1);
                av1_s9w7s3_fn_0038131c((*(char ***)((u8 *)(arg0) + 0x1C))[var_s4], temp_v0);
            }
            var_s4 += 1;
        } while (var_s4 < *(s32 *)((u8 *)(arg0) + 0x14));
    }
    var_s4 = 0;
    sub = (u8 *)(arg0) + 0xC;
    if (*(s32 *)((u8 *)(arg0) + 0x18) > 0) {
        do {
            temp_v0_2 = av1_s9w7s3_fn_002f4998(*(u8 **)((u8 *)(arg0) + 0), var_s4);
            if (temp_v0_2 != NULL) {
                temp_s1_2 = var_s4 * 4;
                temp_s0_2 = (char **)((size_t)temp_s1_2 + (size_t)*(void **)((u8 *)(arg0) + 0x20));
                *temp_s0_2 = (char *)av1_s9w7s3_fn_0021d208(av1_s9w7s3_fn_00381438(temp_v0_2) + 1);
                av1_s9w7s3_fn_0038131c((*(char ***)((u8 *)(arg0) + 0x20))[var_s4], temp_v0_2);
            }
            var_s4 += 1;
        } while (var_s4 < *(s32 *)((u8 *)(arg0) + 0x18));
    }
    temp_v0_3 = *(u8 **)((u8 *)(arg0) + 0xC);
    *(s32 *)((u8 *)(arg0) + 0x10) = 0;
    ((void (*)(void *))(size_t)(*(u32 *)(temp_v0_3 + 0x5C)))(sub + *(s16 *)(temp_v0_3 + 0x58));
}
void av1_s9w7s3_00322a98(void *arg0, void *arg1, s32 arg2) {
    if (arg2 != 0) {
        *(f32 *)((u8 *)(arg1) + 0) = *(f32 *)((u8 *)(arg0) + 0x10);
        *(f32 *)((u8 *)(arg1) + 4) = *(f32 *)((u8 *)(arg0) + 0x14);
        *(f32 *)((u8 *)(arg1) + 8) = *(f32 *)((u8 *)(arg0) + 0x18);
        *(f32 *)((u8 *)(arg1) + 0xC) = *(f32 *)((u8 *)(arg0) + 0x1C);
        *(f32 *)((u8 *)(arg1) + 0x10) = *(f32 *)((u8 *)(arg0) + 0x20);
        *(f32 *)((u8 *)(arg1) + 0x14) = *(f32 *)((u8 *)(arg0) + 0x24);
        *(f32 *)((u8 *)(arg1) + 0x18) = *(f32 *)((u8 *)(arg0) + 0x28);
        *(ps2_s128 *)((u8 *)(arg1) + 0x20) = *(ps2_s128 *)((u8 *)(arg0) + 0x30);
        *(ps2_s128 *)((u8 *)(arg1) + 0x30) = *(ps2_s128 *)((u8 *)(arg0) + 0x40);
        *(ps2_s128 *)((u8 *)(arg1) + 0x40) = *(ps2_s128 *)((u8 *)(arg0) + 0x50);
        *(f32 *)((u8 *)(arg1) + 0x50) = *(f32 *)((u8 *)(arg0) + 0x60);
        *(f32 *)((u8 *)(arg1) + 0x54) = *(f32 *)((u8 *)(arg0) + 0x64);
        *(f32 *)((u8 *)(arg1) + 0x58) = *(f32 *)((u8 *)(arg0) + 0x68);
        *(f32 *)((u8 *)(arg1) + 0x5C) = *(f32 *)((u8 *)(arg0) + 0x6C);
        *(s32 *)((u8 *)(arg1) + 0x60) = *(s32 *)((u8 *)(arg0) + 0x70);
        *(u8 *)((u8 *)(arg1) + 0x64) = *(u8 *)((u8 *)(arg0) + 0x74);
        *(u8 *)((u8 *)(arg1) + 0x65) = *(u8 *)((u8 *)(arg0) + 0x75);
        *(u8 *)((u8 *)(arg1) + 0x66) = *(u8 *)((u8 *)(arg0) + 0x76);
        *(u8 *)((u8 *)(arg1) + 0x67) = *(u8 *)((u8 *)(arg0) + 0x77);
        *(u8 *)((u8 *)(arg1) + 0x68) = *(u8 *)((u8 *)(arg0) + 0x78);
        *(u8 *)((u8 *)(arg1) + 0x69) = *(u8 *)((u8 *)(arg0) + 0x79);
        *(u8 *)((u8 *)(arg1) + 0x6A) = *(u8 *)((u8 *)(arg0) + 0x7A);
    } else {
        *(f32 *)((u8 *)(arg0) + 0x10) = *(f32 *)((u8 *)(arg1) + 0);
        *(f32 *)((u8 *)(arg0) + 0x14) = *(f32 *)((u8 *)(arg1) + 4);
        *(f32 *)((u8 *)(arg0) + 0x18) = *(f32 *)((u8 *)(arg1) + 8);
        *(f32 *)((u8 *)(arg0) + 0x1C) = *(f32 *)((u8 *)(arg1) + 0xC);
        *(f32 *)((u8 *)(arg0) + 0x20) = *(f32 *)((u8 *)(arg1) + 0x10);
        *(f32 *)((u8 *)(arg0) + 0x24) = *(f32 *)((u8 *)(arg1) + 0x14);
        *(f32 *)((u8 *)(arg0) + 0x28) = *(f32 *)((u8 *)(arg1) + 0x18);
        *(ps2_s128 *)((u8 *)(arg0) + 0x30) = *(ps2_s128 *)((u8 *)(arg1) + 0x20);
        *(ps2_s128 *)((u8 *)(arg0) + 0x40) = *(ps2_s128 *)((u8 *)(arg1) + 0x30);
        *(ps2_s128 *)((u8 *)(arg0) + 0x50) = *(ps2_s128 *)((u8 *)(arg1) + 0x40);
        *(f32 *)((u8 *)(arg0) + 0x60) = *(f32 *)((u8 *)(arg1) + 0x50);
        *(f32 *)((u8 *)(arg0) + 0x64) = *(f32 *)((u8 *)(arg1) + 0x54);
        *(f32 *)((u8 *)(arg0) + 0x68) = *(f32 *)((u8 *)(arg1) + 0x58);
        *(f32 *)((u8 *)(arg0) + 0x6C) = *(f32 *)((u8 *)(arg1) + 0x5C);
        *(s32 *)((u8 *)(arg0) + 0x70) = *(s32 *)((u8 *)(arg1) + 0x60);
        *(u8 *)((u8 *)(arg0) + 0x74) = *(u8 *)((u8 *)(arg1) + 0x64);
        *(u8 *)((u8 *)(arg0) + 0x75) = *(u8 *)((u8 *)(arg1) + 0x65);
        *(u8 *)((u8 *)(arg0) + 0x76) = *(u8 *)((u8 *)(arg1) + 0x66);
        *(u8 *)((u8 *)(arg0) + 0x77) = *(u8 *)((u8 *)(arg1) + 0x67);
        *(u8 *)((u8 *)(arg0) + 0x78) = *(u8 *)((u8 *)(arg1) + 0x68);
        *(u8 *)((u8 *)(arg0) + 0x79) = *(u8 *)((u8 *)(arg1) + 0x69);
        *(u8 *)((u8 *)(arg0) + 0x7A) = *(u8 *)((u8 *)(arg1) + 0x6A);
    }
    av1_s9w7s3_fn_00322a90();
}
