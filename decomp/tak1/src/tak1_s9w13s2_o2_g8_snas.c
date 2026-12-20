#include "ps2_types.h"

extern f32 av1_s9w13s2_fn_001afe88(void *p0);
extern f32 av1_s9w13s2_fn_001afee0(void *p0);
extern f32 av1_s9w13s2_fn_001afef0(void *p0);
extern s32 av1_s9w13s2_g_0042c670;
extern s32 av1_s9w13s2_g_0042c6c8;
extern u8 *av1_s9w13s2_g_0042820c;
extern u8 av1_s9w13s2_g_004143e8[];
extern u8 av1_s9w13s2_g_004144b8[];
extern u8 av1_s9w13s2_g_00426398[];
extern u8 av1_s9w13s2_g_0042639c[];
extern void *av1_s9w13s2_fn_00226b80(void *a0, s32 a1);
extern void av1_s9w13s2_fn_001afe90(void *a0, f32 f0, f32 f1);
extern void av1_s9w13s2_fn_001afee8(void *p0, f32 f0);
extern void av1_s9w13s2_fn_001afef8(void *p0, f32 f0);
extern void av1_s9w13s2_fn_002dc3d0(void *a0);
extern void av1_s9w13s2_fn_002de880(void *a0);

void av1_s9w13s2_001d6770(void *arg0) {
    void *tmp;
    f32 f;
    f32 g;

    *(av1_s9w13s2_g_0042820c + *(s32 *)(*(u8 **)arg0 + 0x417c) * 0xf0 + 0x88) = 1;
    tmp = av1_s9w13s2_fn_00226b80(*(u8 **)(*(u8 **)arg0 + 0x3e3c) + 0x74, 10);
    *(f32 *)((u8 *)arg0 + 0x134) = av1_s9w13s2_fn_001afe88(tmp);
    *(f32 *)((u8 *)arg0 + 0x138) = av1_s9w13s2_fn_001afee0(tmp);
    f = av1_s9w13s2_fn_001afef0(tmp);
    g = *(f32 *)av1_s9w13s2_g_00426398;
    *(f32 *)((u8 *)arg0 + 0x13c) = f;
    av1_s9w13s2_fn_001afe90(tmp, -2.5f, g);
    av1_s9w13s2_fn_001afee8(tmp, 0.35f);
    av1_s9w13s2_fn_001afef8(tmp, 0.35f);
    *(av1_s9w13s2_g_0042820c + *(s32 *)(*(u8 **)arg0 + 0x417c) * 0xf0 + 0x88) = 1;
}
void av1_s9w13s2_001d6868(void *arg0) {
    void *tmp;

    *(av1_s9w13s2_g_0042820c + *(s32 *)(*(u8 **)arg0 + 0x417c) * 0xf0 + 0x88) = 1;
    tmp = av1_s9w13s2_fn_00226b80(*(u8 **)(*(u8 **)arg0 + 0x3e3c) + 0x74, 10);
    av1_s9w13s2_fn_001afe90(tmp, *(f32 *)((u8 *)arg0 + 0x134), *(f32 *)av1_s9w13s2_g_0042639c);
    av1_s9w13s2_fn_001afee8(tmp, *(f32 *)((u8 *)arg0 + 0x138));
    av1_s9w13s2_fn_001afef8(tmp, *(f32 *)((u8 *)arg0 + 0x13c));
    *(av1_s9w13s2_g_0042820c + *(s32 *)(*(u8 **)arg0 + 0x417c) * 0xf0 + 0x88) = 0;
}
void * av1_s9w13s2_002dc1e8(void *arg0, void *arg1) {
    s32 val;

    *(u8 **)((u8 *)arg0 + 0x30) = av1_s9w13s2_g_004144b8;
    *(s32 *)((u8 *)arg0 + 0x0) = *(s32 *)((u8 *)arg1 + 0x0);
    *(s32 *)((u8 *)arg0 + 0x4) = *(s32 *)((u8 *)arg1 + 0x4);
    *(s32 *)((u8 *)arg0 + 0x8) = *(s32 *)((u8 *)arg1 + 0x8);
    *(s32 *)((u8 *)arg0 + 0xC) = *(s32 *)((u8 *)arg1 + 0xC);
    *(s32 *)((u8 *)arg0 + 0x10) = 0;
    *(s32 *)((u8 *)arg0 + 0x14) = 0;
    *(s32 *)((u8 *)arg0 + 0x18) = 0;
    *(s32 *)((u8 *)arg0 + 0x1C) = 0;
    *(s32 *)((u8 *)arg0 + 0x20) = 0;
    *(s32 *)((u8 *)arg0 + 0x10) = av1_s9w13s2_g_0042c670;
    *(s32 *)((u8 *)arg0 + 0x14) = av1_s9w13s2_g_0042c6c8;
    *(s32 *)((u8 *)arg0 + 0x18) = av1_s9w13s2_g_0042c670;
    *(s32 *)((u8 *)arg0 + 0x1C) = av1_s9w13s2_g_0042c670;
    val = av1_s9w13s2_g_0042c670;
    *(s32 *)((u8 *)arg0 + 0x28) = 0;
    *(s32 *)((u8 *)arg0 + 0x2C) = 0;
    *(s32 *)((u8 *)arg0 + 0x24) = 1;
    *(u8 **)((u8 *)arg0 + 0x30) = av1_s9w13s2_g_004143e8;
    *(s32 *)((u8 *)arg0 + 0x20) = val;
    av1_s9w13s2_fn_002de880((u8 *)arg0 + 0xC4);
    av1_s9w13s2_fn_002de880((u8 *)arg0 + 0xE4);
    av1_s9w13s2_fn_002dc3d0(arg0);
    return arg0;
}
