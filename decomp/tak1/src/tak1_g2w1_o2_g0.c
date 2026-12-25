#include "ps2_types.h"

extern void av1_fn_001a4f18(u8 *a0, f32 f12);
extern void av1_fn_00334618(void *p, const void *v);
extern void av1_fn_00334fa0(void *p, const void *v);

void func_00209010(u8 *a0, f32 f12, f32 f13) {
    u8 *p = *(u8 **)(a0 + 8);
    u8 *q;
    if (((u8)(*(u64 *)(p + 8) >> 1)) & 1) {
        f12 = -f12;
    }
    q = *(u8 **)(p + 0xc);
    if (q != 0) {
        av1_fn_001a4f18(q + 0x4b0, f12);
    }
    *(f32 *)(*(u8 **)(a0 + 8) + 0x30) = f13;
}
void func_0033E658(u8 *dst, const u8 *src) {
    s32 i;
    const u8 *s9; u8 *d9;
    const u8 *s8; u8 *d8;
    const u8 *s7; u8 *d7;
    const u8 *s6; u8 *d6;
    const u8 *s5; u8 *d5;
    const u8 *s4; u8 *d4;
    const u8 *s3; u8 *d3;
    const u8 *s2; u8 *d2;
    const u8 *s1; u8 *d1;
    const u8 *s0; u8 *d0;
    if (src == 0) return;
    s0 = src + 0x70; d0 = dst + 0x3c4;
    s9 = src + 0xf4; d9 = dst + 0x9f4;
    s8 = src + 0xf0; d8 = dst + 0x9c4;
    s7 = src + 0x8c; d7 = dst + 0x514;
    s6 = src + 0x88; d6 = dst + 0x4e4;
    s5 = src + 0x84; d5 = dst + 0x4b4;
    s4 = src + 0x80; d4 = dst + 0x484;
    s3 = src + 0x7c; d3 = dst + 0x454;
    s2 = src + 0x78; d2 = dst + 0x424;
    s1 = src + 0x74; d1 = dst + 0x3f4;
    av1_fn_00334fa0(dst, src + 0x18);
    av1_fn_00334618(dst + 0x34, src + 0x24);
    av1_fn_00334618(dst + 0x64, src + 0x28);
    av1_fn_00334618(dst + 0x94, src + 0x2c);
    av1_fn_00334618(dst + 0xc4, src + 0x30);
    av1_fn_00334618(dst + 0xf4, src + 0x34);
    av1_fn_00334618(dst + 0x124, src + 0x38);
    av1_fn_00334618(dst + 0x244, src + 0x50);
    av1_fn_00334618(dst + 0x274, src + 0x54);
    av1_fn_00334618(dst + 0x2a4, src + 0x58);
    av1_fn_00334618(dst + 0x2d4, src + 0x5c);
    av1_fn_00334618(dst + 0x304, src + 0x60);
    av1_fn_00334618(dst + 0x334, src + 0x64);
    av1_fn_00334618(dst + 0x364, src + 0x68);
    av1_fn_00334618(dst + 0x394, src + 0x6c);
    av1_fn_00334618(dst + 0x214, src + 0x4c);
    av1_fn_00334618(dst + 0x154, src + 0x3c);
    av1_fn_00334618(dst + 0x184, src + 0x40);
    av1_fn_00334618(dst + 0x1b4, src + 0x44);
    av1_fn_00334618(dst + 0x1e4, src + 0x48);
    for (i = 0; i < 4; i++) {
        av1_fn_00334618(d0, s0);
        av1_fn_00334618(d1, s1);
        av1_fn_00334618(d2, s2);
        av1_fn_00334618(d3, s3);
        av1_fn_00334618(d4, s4);
        av1_fn_00334618(d5, s5);
        av1_fn_00334618(d6, s6);
        av1_fn_00334618(d7, s7);
        av1_fn_00334618(d8, s8);
        av1_fn_00334618(d9, s9);
        s0 += 0x20; s1 += 0x20; s2 += 0x20; s3 += 0x20; s4 += 0x20;
        s5 += 0x20; s6 += 0x20; s7 += 0x20; s8 += 0x8; s9 += 0x8;
        d9 += 0x60; d8 += 0x60; d7 += 0x180; d6 += 0x180; d5 += 0x180;
        d4 += 0x180; d3 += 0x180; d2 += 0x180; d1 += 0x180; d0 += 0x180;
    }
}
