#include "ps2_types.h"

extern f32 av1_g_0042d2bc;
extern f32 av1_g_0042d2c0;
extern u8 av1_g_0045f590[];
extern u8 av1_g_0045f5d0[];

void func_002735F0(s32 a0, f32 f12) {
    s32 i;
    f32 *fp;
    s16 *sp;
    f32 inv = 1.0f / 15.0f;

    av1_g_0042d2c0 = f12;
    av1_g_0042d2bc = 1.0f / (f12 * inv);

    fp = (f32 *)av1_g_0045f590;
    for (i = 0; i < 16; i++) {
        fp[i] = (f32)i * inv * (f32)a0;
    }

    sp = (s16 *)av1_g_0045f5d0;
    for (i = 31; i >= 0; i--) {
        sp[i] = (s16)i;
    }
}
