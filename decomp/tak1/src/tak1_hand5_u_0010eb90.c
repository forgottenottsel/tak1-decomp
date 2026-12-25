#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct H2C4 { u8 r, g, b, a; } H2C4;

extern f32 av1_fn_0033f728(void);
extern s32 av1_fn_00343d20(s32 a0, s32 a1);
extern s32 av1_g_00434934[];
extern u8 av1_g_00420c50[];
extern u8 av1_g_00420c60[];
extern u8 av1_g_00421634;
extern u8 av1_g_00421635;
extern u8 av1_g_0043f9a0[];
extern void av1_fn_0010efb8(s32 a0);
extern void av1_fn_0010f190(s32 a0);
extern void av1_fn_002503c8(void);
extern void av1_fn_002503f0(s32 a0);
extern s32 av1_fn_00335120(s32 a0);
extern void av1_fn_0033f718(f32 f12, f32 f13);
extern void av1_fn_0033fcd8(s32 a0);
extern void av1_fn_00340270(s32 a0, f32 x, f32 y);
extern void av1_fn_003402e0(s32 a0, f32 x, f32 y);
extern void av1_fn_003403f0(s32 a0, s32 v);
extern void av1_fn_00345770(s32 a0, f32 f12);
extern void av1_fn_003457c8(s32 a0, f32 f12);
extern void av1_fn_003457e8(s32 a0, f32 f12);
extern void av1_fn_00345800(s32 a0, f32 f12);
extern void av1_fn_00345810(s32 a0, f32 f12);

s32 func_0010EB90(s32 o) {
    H2C4 c;
    av1_fn_00335120(PS2_ADDR(av1_g_00420c50));
    *(s32 *)PS2_PTR(o + 0xc) = 0;
    *(u8 *)PS2_PTR(o + 0x17) = 0xff;
    *(u8 *)PS2_PTR(o + 0x14) = 0;
    *(u8 *)PS2_PTR(o + 0x15) = 0;
    *(u8 *)PS2_PTR(o + 0x16) = 0;
    { c = *(H2C4 *)PS2_PTR(o + 0x14); PS2_CALLFN(void, (H2C4), PS2_ADDR(av1_fn_002503c8))(c); }
    av1_fn_002503f0(1);
    if (!av1_g_00421634 && !av1_g_00421635) {
        f32 h = 0.5f;
        s32 s = o + 0x20;
        s32 t;
        av1_fn_0033f718(640.0f, 480.0f);
        av1_fn_003402e0(s, h, h);
        av1_fn_00340270(s, h, h);
        av1_fn_00345800(s, av1_fn_0033f728() * 0.8f);
        av1_fn_00343d20(s, PS2_ADDR(av1_g_00420c60));
        av1_fn_00345770(s, 31.0f);
        av1_fn_003457c8(s, -4.0f);
        av1_fn_003457e8(s, -8.0f);
        av1_fn_00345810(s, h);
        av1_fn_003403f0(s, 5);
        av1_fn_0033fcd8(s);
        t = PS2_ADDR(av1_g_0043f9a0);
        *(s32 *)PS2_PTR(t + 0x8) = 0;
        *(s32 *)PS2_PTR(t + 0x14) = 0;
        *(s32 *)PS2_PTR(t) = 0;
        *(s32 *)PS2_PTR(t + 0x18) = 0;
        *(f32 *)PS2_PTR(t + 0x1c) = 0.017f;
        *(s32 *)PS2_PTR(t + 0x20) = 0;
        *(s32 *)PS2_PTR(t + 0x24) = 0;
        *(s32 *)PS2_PTR(t + 0x2c) = 0;
        *(s32 *)PS2_PTR(t + 0x10) = 0x11;
        *(f32 *)PS2_PTR(t + 0x28) = 0.017f;
        *(s32 *)PS2_PTR(t + 0x30) = 0;
        *(s32 *)PS2_PTR(t + 0x3c) = 3;
        if (av1_g_00434934[0] == -1) {
            av1_fn_0010efb8(o);
        } else {
            *(s32 *)PS2_PTR(o + 0xfa0) = 2;
            av1_fn_0010f190(o);
        }
    } else {
        *(s32 *)PS2_PTR(o + 0xfa0) = 2;
        av1_fn_0010f190(o);
    }
    return 1;
}
