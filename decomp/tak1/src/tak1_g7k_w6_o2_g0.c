#include "ps2_types.h"

extern const char av1_g_003f1fc0[];
extern const char av1_g_003f1fe0[];
extern const char av1_g_003f1ff8[];
extern const char av1_g_003f2010[];
extern const char av1_g_003f2038[];
extern const char av1_g_003f2058[];
extern const char av1_g_003f2078[];
extern const char av1_g_003f2098[];
extern const char av1_g_003f20b8[];
extern const char av1_g_003f20d8[];
extern const char av1_g_003f2100[];
extern const char av1_g_003f2128[];
extern const char av1_g_003f2150[];
extern const char av1_g_003f2170[];
extern const char av1_g_003f2198[];
extern const char av1_g_003f21b0[];
extern const char av1_g_003f21d0[];
extern const char av1_g_003f21f0[];
extern const char av1_g_003f2210[];
extern const char av1_g_003f2230[];
extern const char av1_g_003f2250[];
extern const char av1_g_003f2270[];
extern const char av1_g_003f2290[];
extern const char av1_g_003f22b0[];
extern const char av1_g_00422398[];
extern const char av1_g_004223a0[];
extern const char av1_g_004223a8[];
extern const char av1_g_004223b8[];
extern const char av1_g_004223c8[];
extern const char av1_g_004223d0[];
extern const char av1_g_004223e0[];
extern const char av1_g_004223f0[];
extern const char av1_g_00422400[];
extern const char av1_g_00422410[];
extern const char av1_g_00422420[];
extern const char av1_g_00422430[];
extern f32 av1_fn_0033f728(void);
extern s32 av1_fn_0028c110(const char *a0, s32 a1, s32 a2);
extern s32 av1_fn_002c4b80(u8 *a0, const char *a1, s32 a2);
extern u8 av1_g_00444350[];
extern void av1_fn_00286fa8(const char *a0, s32 a1, s32 a2);
extern void av1_fn_0033aaa8(u8 *arg0, s32 arg1, f32 fparg0);
extern void av1_fn_0033b0f8(u8 *arg0, s32 arg1, f32 fparg0);
extern void av1_fn_0033b310(u8 *self, s32 a1);
extern void av1_fn_0033b338(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0033b358(u8 *a0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0033b3b0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_0033d6d0(u8 *a0, s32 a1);
extern void av1_fn_0033d6f0(u8 *a0, f32 f0, f32 f1);
extern void av1_fn_0033d730(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0033d750(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_fn_003402f0(u8 *a0, f32 f0, f32 f1);
extern void av1_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_fn_003403f0(u8 *p, s32 v);
extern void av1_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);

void func_001151C8(u8 *self, s32 a1, s32 a2) {
    u8 *part = self + 0x1b0;
    u8 *vtbl;
    s32 id;

    av1_fn_0033b0f8(self + 0x6a30, 0, 0.2f);
    vtbl = *(u8 **)(self + 0x1a0);
    id = (__extension__ (s32 (*)(u8 *))(*(void **)(vtbl + 0x35c)))(self + *((s16 *)(vtbl + 0x358)));
    av1_fn_0033f838(part, id, 9, 0, 1, 1);

    av1_fn_00340348(part, av1_fn_0033f728() * 0.5f, av1_fn_0033f728() * 0.45f);
    av1_fn_0033d750(part, 1, 0xff, 2, 2);
    av1_fn_0033b358(part, 56.0f, -4.0f, 0.5f);
    av1_fn_0033b338(part, 0.82f, 0.48f, 0.14f, 1.0f);
    av1_fn_0033b3b0(part, 1, 0xff, 2, 2);
    av1_fn_0033b310(part, a1);
    av1_fn_003404c8(self + 0x3310, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_0033d6d0(part, a2);
    av1_fn_0033d6f0(part, 30.0f, -4.0f);
    av1_fn_0033d730(part, 1.0f, 0.75f, 0.3f, 1.0f);
    av1_fn_00340348(part, av1_fn_0033f728() * 0.5f, av1_fn_0033f728() * 0.45f);
    av1_fn_003404c8(part, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_fn_003402f0(self + 0x62b0, 0.0f, 20.0f);
    av1_fn_003403f0(part, 0x6000);
    av1_fn_0033aaa8(part, 0, 0.75f);
}
void func_0013E358(u8 *a0) {
    s32 load = 0;
    const char *pinz = av1_g_00422398;
    const char *needlz = av1_g_004223a0;

    switch (*(s32 *)(*(u8 **)(a0 + 0x21c) + 4)) {
    case 0xf:
    case 0x2e:
        av1_fn_0028c110(av1_g_003f1fc0, 0, 0);
        av1_fn_0028c110(av1_g_003f1fe0, 0, 0);
        av1_fn_0028c110(av1_g_003f1ff8, 0, 0);
        av1_fn_0028c110(av1_g_003f2010, 0, 0);
        av1_fn_0028c110(av1_g_003f2038, 0, 0);
        av1_fn_0028c110(av1_g_003f2058, 0, 0);
        load = 1;
        break;
    case 8:
        av1_fn_0028c110(av1_g_003f2078, 0, 0);
        av1_fn_0028c110(av1_g_003f2098, 0, 0);
        av1_fn_0028c110(av1_g_003f20b8, 0, 0);
        av1_fn_0028c110(av1_g_003f20d8, 0, 0);
        av1_fn_0028c110(av1_g_003f2100, 0, 0);
        av1_fn_0028c110(av1_g_003f2128, 0, 0);
        load = 1;
        needlz = av1_g_004223a8;
        break;
    case 0xc:
    case 0x2d:
        av1_fn_0028c110(av1_g_003f2150, 0, 0);
        av1_fn_0028c110(av1_g_003f1fe0, 0, 0);
        av1_fn_0028c110(av1_g_003f1ff8, 0, 0);
        av1_fn_0028c110(av1_g_003f2170, 0, 0);
        av1_fn_0028c110(av1_g_003f2038, 0, 0);
        av1_fn_0028c110(av1_g_003f2058, 0, 0);
        av1_fn_00286fa8(av1_g_003f2198, 0, 0);
        av1_fn_00286fa8(av1_g_003f21b0, 0, 0);
        load = 1;
        break;
    case 0xb:
        av1_fn_002c4b80(av1_g_00444350, av1_g_004223b8, 0);
        av1_fn_002c4b80(av1_g_00444350, av1_g_004223c8, 0);
        av1_fn_0028c110(av1_g_003f21d0, 0, 0);
        av1_fn_0028c110(av1_g_003f21f0, 0, 0);
        av1_fn_0028c110(av1_g_003f2210, 0, 0);
        av1_fn_0028c110(av1_g_003f2230, 0, 0);
        av1_fn_0028c110(av1_g_003f2250, 0, 0);
        av1_fn_0028c110(av1_g_003f2270, 0, 0);
        av1_fn_0028c110(av1_g_003f2290, 0, 0);
        av1_fn_0028c110(av1_g_003f22b0, 0, 0);
        av1_fn_00286fa8(av1_g_004223d0, 0, 0);
        load = 1;
        break;
    }

    if (load) {
        av1_fn_002c4b80(av1_g_00444350, pinz, 0);
        av1_fn_00286fa8(av1_g_004223e0, 0, 0);
        av1_fn_00286fa8(av1_g_004223f0, 0, 0);
        av1_fn_00286fa8(av1_g_00422400, 0, 0);
        av1_fn_00286fa8(av1_g_00422410, 0, 0);
        av1_fn_00286fa8(av1_g_00422420, 0, 0);
        av1_fn_002c4b80(av1_g_00444350, needlz, 0);
        av1_fn_00286fa8(av1_g_00422430, 0, 0);
    }
}
