#include "ps2_types.h"

extern f32 av1_fn_00271a88(void *self, f32 x, f32 y);
extern f32 func_00341120(const void *p0);
extern f32 func_00341128(const void *p0);
extern f32 func_00345778(void *self);
extern f32 func_00347f08(void *self);
extern f32 func_00347f50(void *self);
extern f32 func_00347f98(void *a0);
extern s32 func_00346330(void *a0);
extern void *av1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0021d098(void *a0);
extern void av1_fn_00271410(void *a0);
extern void func_0033fcd8(void *a0);
extern void func_00340248(void *a0, f32 f0, f32 f1);
extern void func_003402e0(void *a0, f32 f0, f32 f1);
extern void func_00340348(void *self, f32 a, f32 b);
extern void func_00345770(void *p0, f32 f0);

void func_00268F78(u8 *a0, s32 a1, f32 a2) {
    u8 buf[0x4050];
    f32 x;
    f32 min_v;
    f32 max_v;
    f32 step;
    f32 span;
    f32 mid;
    f32 inv;
    s32 i;

    if (*(void **)a0 != 0) {
        av1_fn_0021d098(*(void **)a0);
    }
    x = 0.0f;
    *(void **)a0 = av1_fn_0021ca78(a1 * 4, 16, 0);
    max_v = -1.0f;
    av1_fn_00271410(buf);
    min_v = 1.0f;
    *(f32 *)(a0 + 4) = (f32)(a1 - 1);
    step = a2 / (f32)(a1 - 1);
    for (i = 0; i < a1; i++) {
        f32 v;
        (*(f32 **)a0)[i] = av1_fn_00271a88(buf, x, a2);
        v = (*(f32 **)a0)[i];
        if (v > max_v) {
            max_v = v;
        }
        if (v < min_v) {
            min_v = v;
        }
        x += step;
    }
    span = max_v - min_v;
    mid = min_v + span * 0.5f;
    inv = 2.0f / span;
    for (i = 0; i < a1; i++) {
        (*(f32 **)a0)[i] = ((*(f32 **)a0)[i] - mid) * inv;
    }
}
void func_00339D20(void *a0) {
    u8 *self = (u8 *)a0;
    f32 w;
    f32 h;
    f32 y0;
    f32 avail;
    f32 step;
    f32 sz;
    f32 start_y;
    s32 count;
    u8 *item;
    s32 i;

    w = func_00341120(self + 0x3170);
    h = func_00341128(self + 0x3170);
    func_00340348(self + 0x1d0, w, h);
    func_00346330(self + 0x1d0);
    func_00347f08(self + 0x3170);
    func_00347f50(self + 0x3170);
    y0 = func_00347f98(self + 0x3170);
    func_00341120(self + 0x3170);
    avail = func_00341128(self + 0x3170) - y0 * 0.66f - y0;

    {
        s32 *vt = *(s32 **)(self + 0x10);
        s32 off = *(s16 *)(vt + 0x1e);
        s32 (*fn)(void *) = *(s32 (**)(void *))(vt + 0x1f);
        count = fn(self + off);
    }

    step = avail / (f32)count;
    sz = step * 1.2f;
    start_y = y0 + step * 0.5f;
    if (sz < 35.0f) {
        sz = 35.0f;
    }

    if (func_00345778(self + 0x5f00) * 0.75f < sz) {
        sz = func_00345778(self + 0x5f00) * 0.75f;
    }

    {
        s32 *vt = *(s32 **)(self + 0x10);
        s32 off = *(s16 *)(vt + 0x18);
        u8 *(*fn)(void *) = *(u8 *(**)(void *))(vt + 0x19);
        item = fn(self + off);
    }

    for (i = 0; i < count; i++) {
        u8 *sub = item + 0x20;
        func_00345770(sub, sz);
        func_003402e0(sub, 0.5f, 0.5f);
        func_00340248(sub, func_00341120(self + 0x3170) * 0.5f, start_y + step * (f32)i);
        {
            s32 *vt = *(s32 **)(item + 0x10);
            s32 off = *(s16 *)(vt + 0x14);
            u8 *(*fn)(void *) = *(u8 *(**)(void *))(vt + 0x15);
            item = fn(item + off);
        }
    }

    func_0033fcd8(self + 0x20);
}
