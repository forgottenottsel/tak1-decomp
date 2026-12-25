#include "ps2_types.h"

extern f32 func_0033f728(void);
extern f32 func_0033f760(void);
extern u8 *g_0042a8fc;
extern void func_001144e8(u8 *a0);
extern void func_0033f5a8(u8 *a0, u8 *a1);
extern void func_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void func_00340270(u8 *self, f32 x, f32 y);
extern void func_003402e0(u8 *a0, f32 f0, f32 f1);
extern void func_00340348(u8 *self, f32 a, f32 b);
extern void func_003403f0(u8 *p, s32 v);
extern void func_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void func_00340fc8(u8 *self, s8 a1);
extern void func_00345770(u8 *p0, f32 f0);
extern void func_003457c8(u8 *a0, f32 f0);
extern void func_003457e8(u8 *p0, f32 f0);
extern void func_00345800(u8 *p0, f32 f0);
extern void func_00345810(u8 *p0, f32 f0);
extern void func_00345820(u8 *a0, f32 f0, f32 f1);

typedef s32 (*FnGetId)(u8 *);
typedef u8 *(*FnGetObj)(u8 *, s32);

void func_001194F8(u8 *self) {
    u8 *p0;
    u8 *p1;
    s32 id;
    f32 w;
    f32 h;
    u8 *obj;

    func_001144e8(self);

    p0 = self + 0x49c90;
    func_0033f5a8(self, p0);
    p1 = self + 0x49e40;
    func_0033f5a8(self, p1);

    id = (*(FnGetId *)(*(u8 **)(self + 0x1a0) + 0x35c))(
        self + *(s16 *)(*(u8 **)(self + 0x1a0) + 0x358));
    func_0033f838(p0, id, 0x12345678, 0, 1, 1);

    w = func_0033f728();
    h = func_0033f760();
    func_00340348(p0, w, h);
    func_003404c8(p0, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003403f0(p0, -150);

    func_00340270(p1, 0.5f, 0.5f);
    func_00345770(p1, 34.0f);
    func_003457c8(p1, -4.0f);
    func_003457e8(p1, -8.0f);
    func_003402e0(p1, 0.5f, 0.5f);

    func_00345820(p1, func_0033f728() * 0.85f, func_0033f760() * 0.85f);

    func_00345800(p1, func_0033f728() * 0.85f);
    func_00345810(p1, 0.5f);
    func_00340fc8(p1, 0);

    *(u8 *)(self + 0x4a040) = 0;

    obj = (*(FnGetObj *)(*(u8 **)g_0042a8fc + 0x2c))(
        g_0042a8fc + *(s16 *)(*(u8 **)g_0042a8fc + 0x28), 0);
    *(u8 *)(obj + 0x6d) = 1;
}
