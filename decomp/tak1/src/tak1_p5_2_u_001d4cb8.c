#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_fn_001afe88(s32 p0);
extern f32 av1_fn_001afee0(s32 p0);
extern f32 av1_fn_001afef0(s32 p0);
extern f32 av1_g_0042632c[];
extern s32 av1_g_0042820c;
extern void av1_fn_001afe90(s32 a0, f32 f12, f32 f13);
extern void av1_fn_001afee8(s32 p0, f32 f0);
extern void av1_fn_001afef8(s32 p0, f32 f0);
extern s32 av1_fn_00226b80(s32 a0, s32 a1);

static __inline__ void MARK(s32 a0, s32 v) {
    *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x417c) * 240 + av1_g_0042820c + 0x88) = v;
}

void func_001D4CB8(s32 a0, s32 a1) {
    f32 z;
    f32 k;
    s32 r;
    if (a1 != 0 && (*(u32 *)PS2_PTR(a0 + 0x16c) >> 1 & 1) == 0) {
        {
            MARK(a0, 1);
            r = av1_fn_00226b80(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x3e3c) + 0x74, 10);
            *(f32 *)PS2_PTR(a0 + 0x144) = av1_fn_001afe88(r);
            *(f32 *)PS2_PTR(a0 + 0x148) = av1_fn_001afee0(r);
            z = av1_fn_001afef0(r);
            k = av1_g_0042632c[0];
            *(f32 *)PS2_PTR(a0 + 0x14c) = z;
            av1_fn_001afe90(r, -5.0f, k);
            av1_fn_001afee8(r, 3.0f);
            MARK(a0, 0);
            *(u32 *)PS2_PTR(a0 + 0x16c) |= 2;
        }
    } else if ((*(u32 *)PS2_PTR(a0 + 0x16c) >> 1 & 1) != 0 && a1 == 0) {
        MARK(a0, 1);
        r = av1_fn_00226b80(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0) + 0x3e3c) + 0x74, 10);
        av1_fn_001afe90(r, *(f32 *)PS2_PTR(a0 + 0x144), av1_g_0042632c[0]);
        av1_fn_001afee8(r, *(f32 *)PS2_PTR(a0 + 0x148));
        av1_fn_001afef8(r, *(f32 *)PS2_PTR(a0 + 0x14c));
        MARK(a0, 0);
        *(s32 *)PS2_PTR(a0 + 0x16c) &= ~2;
    }
}
