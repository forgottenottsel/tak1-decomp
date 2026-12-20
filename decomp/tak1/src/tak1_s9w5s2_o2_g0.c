#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern f32 av1_s9w5s2_fn_0033f728(void);
extern s32 av1_s9w5s2_fn_0028c110(u8 *a0, s32 a1, s32 a2);
extern s32 av1_s9w5s2_fn_0033b338(u8 *a0, f32 f1, f32 f2, f32 f3, f32 f4);
extern s32 av1_s9w5s2_fn_0033bfb8(u8 *a0, u8 *a1);
extern s32 av1_s9w5s2_fn_0033bfd8(u8 *a0, f32 f1, f32 f2, f32 f3, f32 f4);
extern s32 av1_s9w5s2_fn_003403b0(u8 *a0, f32 f1, f32 f2);
extern u8 av1_s9w5s2_g_001169e0[];
extern u8 av1_s9w5s2_g_003efe70[];
extern u8 av1_s9w5s2_g_003f0138[];
extern u8 av1_s9w5s2_g_00420da8[];
extern u8 av1_s9w5s2_g_00420db0[];
extern u8 av1_s9w5s2_g_00420db8[];
extern u8 av1_s9w5s2_g_00420f10[];
extern u8 av1_s9w5s2_g_00420f20[];
extern u8 av1_s9w5s2_g_00420f28[];
extern void av1_s9w5s2_fn_00334750(u8 *a0, f32 f12, f32 f13);
extern void av1_s9w5s2_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w5s2_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w5s2_fn_00335e88(u8 *a0, s32 a1, u8 *a2, s32 a3, s32 a4);
extern void av1_s9w5s2_fn_00336040(u8 *self, f32 a, f32 b, f32 c);
extern void av1_s9w5s2_fn_003360c8(u8 *self, s32 idx, f32 a, f32 b, f32 c);
extern void av1_s9w5s2_fn_003362c0(u8 *a0, s32 a1, f32 f0, f32 f1);
extern void av1_s9w5s2_fn_0033a948(u8 *self);
extern void av1_s9w5s2_fn_0033a9f0(u8 *self, s32 flag);
extern void av1_s9w5s2_fn_0033aaa8(u8 *a0, s32 a1, f32 f12);
extern void av1_s9w5s2_fn_0033b0f8(u8 *a0, s32 a1, f32 f12);
extern void av1_s9w5s2_fn_0033b310(u8 *self, u8 *a1);
extern void av1_s9w5s2_fn_0033b358(u8 *a0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s2_fn_0033b3b0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s9w5s2_fn_0033bc00(u8 *a0, u8 *a1, s32 a2);
extern void av1_s9w5s2_fn_0033bdf0(u8 *a0, s32 a1);
extern void av1_s9w5s2_fn_0033bf80(u8 *a0, f32 f0, f32 f1, f32 f2);
extern void av1_s9w5s2_fn_0033bff8(u8 *a0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s2_fn_0033c050(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s9w5s2_fn_0033c080(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s2_fn_0033c310(u8 *a0, u8 *a1, u8 *a2);
extern void av1_s9w5s2_fn_0033c328(u8 *self, s32 key);
extern void av1_s9w5s2_fn_0033c630(u8 *arg0, s32 arg1);
extern void av1_s9w5s2_fn_0033d6d0(u8 *a0, s32 a1);
extern void av1_s9w5s2_fn_0033d6f0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s2_fn_0033d730(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s2_fn_0033d750(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s9w5s2_fn_0033f238(u8 *a0);
extern void av1_s9w5s2_fn_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s9w5s2_fn_003402f0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s2_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_s9w5s2_fn_003403f0(u8 *p, s32 v);
extern void av1_s9w5s2_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s2_fn_00345800(f32 *p0, f32 f0);

void av1_s9w5s2_00114620(u8 *arg0) {
    s32 s3;
    u8 *s1;
    u8 *s2;

    s3 = av1_s9w5s2_fn_0028c110(av1_s9w5s2_g_003efe70, 0, 0);
    s1 = arg0 + 0x3E570;
    av1_s9w5s2_fn_0033f838(s1, s3, 9, 0, 1, 1);
    av1_s9w5s2_fn_003403b0(s1, 80.0f, 48.0f);
    av1_s9w5s2_fn_0033bfb8(s1, av1_s9w5s2_g_003f0138);
    av1_s9w5s2_fn_00345800((f32 *)(arg0 + 0x44670), av1_s9w5s2_fn_0033f728() * 0.6f);
    av1_s9w5s2_fn_0033bff8(s1, 32.0f, -4.0f, 0.5f);
    av1_s9w5s2_fn_0033c050(s1, 1, 0xFF, 2, 2);
    av1_s9w5s2_fn_0033c630(s1, 1);
    av1_s9w5s2_fn_0033bfd8(s1, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_s9w5s2_fn_0033b310(s1, av1_s9w5s2_g_00420f10);
    av1_s9w5s2_fn_0033b338(s1, 0.82f, 0.48f, 0.14f, 1.0f);
    av1_s9w5s2_fn_0033b358(s1, 48.0f, -4.0f, 0.5f);
    av1_s9w5s2_fn_0033b3b0(s1, 1, 0xFF, 2, 2);
    av1_s9w5s2_fn_0033bf80(s1, 42.0f, -4.0f, 0.0f);
    av1_s9w5s2_fn_003404c8(s1, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_s9w5s2_fn_0033bc00(s1, av1_s9w5s2_g_00420f20, 0x203);
    av1_s9w5s2_fn_0033bc00(s1, av1_s9w5s2_g_00420f28, 0x204);
    av1_s9w5s2_fn_0033c328(s1, 0x204);
    av1_s9w5s2_fn_0033aaa8(s1, 0, 0.75f);
    av1_s9w5s2_fn_0033a9f0(s1, 1);
    av1_s9w5s2_fn_0033bdf0(s1, 0x204);
    av1_s9w5s2_fn_0033c310(s1, av1_s9w5s2_g_001169e0, arg0);
    av1_s9w5s2_fn_0033c080(s1, 8.0f, 8.0f, 0.0f, 48.0f);
    s2 = arg0 + 0x44870;
    av1_s9w5s2_fn_00335e88(s2, 0, av1_s9w5s2_g_00420da8, s3, 0x1E);
    av1_s9w5s2_fn_00335e88(s2, 1, av1_s9w5s2_g_00420db0, s3, 0x17);
    av1_s9w5s2_fn_00335e88(s2, 2, av1_s9w5s2_g_00420db8, s3, 0x16);
    av1_s9w5s2_fn_00336040(s2, 32.0f, -4.0f, 0.0f);
    av1_s9w5s2_fn_003362c0(s2, 0, 0.8f, 0.8f);
    av1_s9w5s2_fn_003360c8(s2, 0, 40.0f, -4.0f, 0.0f);
}
void av1_s9w5s2_001151c8(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s0;
    u8 *vt;
    s32 res;

    s0 = arg0 + 0x1B0;
    av1_s9w5s2_fn_0033b0f8(arg0 + 0x6A30, 0, 0.2f);
    vt = *(u8 **)(arg0 + 0x1A0);
    res = (*(s32 (**)(void *))(vt + 0x35C))(arg0 + *(s16 *)(vt + 0x358));
    av1_s9w5s2_fn_0033f838(s0, res, 9, 0, 1, 1);
    av1_s9w5s2_fn_00340348(s0, av1_s9w5s2_fn_0033f728() * 0.5f, av1_s9w5s2_fn_0033f728() * 0.45f);
    av1_s9w5s2_fn_0033d750(s0, 1, 0xFF, 2, 2);
    av1_s9w5s2_fn_0033b358(s0, 56.0f, -4.0f, 0.5f);
    av1_s9w5s2_fn_0033b338(s0, 0.82f, 0.48f, 0.14f, 1.0f);
    av1_s9w5s2_fn_0033b3b0(s0, 1, 0xFF, 2, 2);
    av1_s9w5s2_fn_0033b310(s0, OPENTAK_I2P(void *, arg1));
    av1_s9w5s2_fn_003404c8(arg0 + 0x3310, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_s9w5s2_fn_0033d6d0(s0, arg2);
    av1_s9w5s2_fn_0033d6f0(s0, 30.0f, -4.0f);
    av1_s9w5s2_fn_0033d730(s0, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_s9w5s2_fn_00340348(s0, av1_s9w5s2_fn_0033f728() * 0.5f, av1_s9w5s2_fn_0033f728() * 0.45f);
    av1_s9w5s2_fn_003404c8(s0, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_s9w5s2_fn_003402f0(arg0 + 0x62B0, 0.0f, 20.0f);
    av1_s9w5s2_fn_003403f0(s0, 0x6000);
    av1_s9w5s2_fn_0033aaa8(s0, 0, 0.75f);
}
void av1_s9w5s2_0033a1e0(u8 *arg0, s32 arg1, f32 fparg0) {
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f25;
    u8 *temp_v0;

    *(s8 *)(arg0 + 0x6F74) = 1;
    av1_s9w5s2_fn_0033f238(*(u8 **)(arg0 + 0x190));
    if (arg1 == 0) {
        av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x190) + 0x124, 1);
        temp_f25 = fparg0 * 0.8f;
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x124, 0.0f, 0.0f);
        temp_f22 = fparg0 * 0.4f;
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x124, temp_f22, 1.3f);
        temp_f21 = fparg0 * 0.6f;
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x124, temp_f21, 0.9f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x124, temp_f25, 1.05f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x124, fparg0, 1.0f);
        av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x190) + 0x124, 0);
        av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x190) + 0xF4, 1);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0xF4, 0.0f, 0.0f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0xF4, temp_f22, 0.8f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0xF4, temp_f21, 1.1f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0xF4, temp_f25, 0.95f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0xF4, fparg0, 1.0f);
        av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x190) + 0xF4, 0);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x304, 0.0f, 0.0f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x304, fparg0 * 0.2f, 1.0f);
        av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x190) + 0x304, 0);
        av1_s9w5s2_fn_00334b58(*(u8 **)(arg0 + 0x190) + 0x214, 1);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x214, 0.0f, 180.0f);
        av1_s9w5s2_fn_00334750(*(u8 **)(arg0 + 0x190) + 0x214, fparg0 * 0.5f, 0.0f);
        av1_s9w5s2_fn_00334bb8(*(u8 **)(arg0 + 0x190) + 0x214, 0);
    }
    temp_v0 = *(u8 **)(arg0 + 0x10);
    (*(void (**)(void *))(temp_v0 + 0x124))(arg0 + *(s16 *)(temp_v0 + 0x120));
}
void av1_s9w5s2_0033b8e0(u8 *arg0) {
    av1_s9w5s2_fn_0033a948(arg0);
    (*(void (**)(void *))(*(u8 **)(arg0 + 0x1A0) + 0x38C))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x388));
    (*(void (**)(void *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x84))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x80), 320.0f, 256.0f);
    (*(void (**)(void *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0xE4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0xE0), 0.5f, 0.5f);
    if (*(u8 **)(arg0 + 0) == NULL) {
        (*(void (**)(void *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0xB4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0xB0), 0.5f, 0.5f);
    } else {
        (*(void (**)(void *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0xA4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0xA0), *(f32 *)(*(u8 **)(arg0 + 0) + 0x2C) * 0.5f, *(f32 *)(*(u8 **)(arg0 + 0) + 0x30) * 0.5f);
    }
    (*(void (**)(void *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x104))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x100), 0.0f, 0.0f, 0.7f, 0.4f);
    av1_s9w5s2_fn_003404c8(arg0 + 0x3160, 1.0f, 1.0f, 0.6f, 1.0f);
    (*(void (**)(void *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x344))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x340), 1.0f, 1.0f, 0.6f, 1.0f);
    (*(void (**)(void *, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x34C))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x348), 75.0f, 0.0f, 0.5f);
    (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(arg0 + 0x1A0) + 0x354))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x350), 1, 0xFF, 2, 2);
    (*(void (**)(void *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x3CC))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3C8), 1.0f, 0.75f, 0.3f, 1.0f);
    (*(void (**)(void *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x3D4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3D0), 1.0f, 1.0f, 1.0f, 1.0f);
    (*(void (**)(void *, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x3DC))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3D8), 1.0f, 1.0f);
    (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(arg0 + 0x1A0) + 0x3E4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3E0), 1, 0xFF, 2, 2);
    (*(void (**)(void *, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x3EC))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3E8), 28.0f, -4.0f, 0.0f);
    (*(void (**)(void *, f32))(*(u8 **)(arg0 + 0x1A0) + 0x3F4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3F0), 0.5f);
    (*(void (**)(void *, s32))(*(u8 **)(arg0 + 0x1A0) + 0x3FC))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x3F8), 2);
    (*(void (**)(void *, f32, f32, f32, f32))(*(u8 **)(arg0 + 0x1A0) + 0x424))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x420), 0.0f, 0.0f, 0.0f, 0.0f);
    (*(void (**)(void *))(*(u8 **)(arg0 + 0x1A0) + 0x43C))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x438));
    (*(void (**)(void *, s32))(*(u8 **)(arg0 + 0x1A0) + 0x4B4))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x4B0), 1);
    (*(void (**)(void *, f32))(*(u8 **)(arg0 + 0x1A0) + 0x4BC))(arg0 + *(s16 *)(*(u8 **)(arg0 + 0x1A0) + 0x4B8), 0.0f);
}
