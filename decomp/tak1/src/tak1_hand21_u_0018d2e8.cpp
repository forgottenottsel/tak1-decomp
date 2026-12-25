#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

typedef struct { u32 colors[12]; } Palette;

extern "C" {
extern s32 av1_g_0042820c;       /* the camera */
extern s32 av1_g_0042cb10;       /* address of the "skip" flag's pointer */
extern s32 av1_g_0042cdf0;      /* random number state */
extern const u8 av1_g_003f9d50[]; /* twelve lightning colours */
}

extern "C" {
extern void av1_fn_00226b80(s32 list, s32 kind);
extern void av1_fn_002753a0(s32 a0, s32 a1, f32 brightness, s32 a2);
extern void av1_fn_00275c50(u32 color);
extern void av1_fn_0020c658(void *shake, s32 a1, f32 f0, f32 f1);
extern s32 av1_fn_00275d00(f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, s32 channel, s32 a1, s32 a2, s32 a3, void *shake);
extern void av1_fn_00227370(s32 camera, f32 x, f32 y, f32 z);
extern s32 av1_fn_0018ce58(u32 *color, f32 *brightness, u32 new_color, u8 *skip, f32 new_brightness, f32 seconds);
extern void av1_fn_0018d2c8(s32 on);
extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);
extern s32 av1_fn_002c5ea0(void *random, s32 count);
extern void av1_fn_0021f800(s32 frames);
extern void av1_fn_00275f48(s32 effect);
extern void av1_fn_002757c8(void);
extern void av1_fn_0021f948(void);
}

struct Buffer {
    s32 data;
    s32 size;
    Buffer() { data = 0; }
};
/* How a bolt shakes: `kind` with its size and speed. */
struct Shake {
    s32 kind;
    f32 size, speed;
    Buffer buffer;
    Shake(s32 kind_, f32 size_, f32 speed_) { av1_fn_0020c658(this, kind_, size_, speed_); }
};

/* Lightning storm script: flashes the screen, flickers a random number of times, then cycles colours until skipped. */
extern "C" void func_0018D2E8(void) {
    s32 list = av1_g_0042820c + 0x74;
    Palette palette = *(const Palette *)(const void *)av1_g_003f9d50;
    u32 color;
    f32 brightness;
    u32 next;
    u8 *skip;
    s32 first, second;
    s32 i;

    av1_fn_00226b80(list, 13);
    av1_fn_00226b80(list, 10);
    skip = (u8 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_0042cb10));
    color = 0x80808080U;
    brightness = 0.6f;
    av1_fn_002753a0(20, 20, 0.6f, 0);
    av1_fn_00275c50(color);
    first = av1_fn_00275d00(0.5f, 0.5f, 0.4f, 0.0f, 0.0f, 0.0f, 0, 1, 1, 0, PS2_NEW Shake(1, 3.0f, 0.015f));
    second = av1_fn_00275d00(0.5f, 0.5f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, 1, 0, PS2_NEW Shake(1, 2.5f, 0.017f));
    av1_fn_00227370(av1_g_0042820c, 1.5f, 0.2f, 20.0f);

    av1_fn_0018ce58(&color, &brightness, 0x8080ffffU, 0, 1.0f, 0.0f);
    av1_fn_0018d2c8(1);
    av1_fn_0021f800(av1_fn_002c5ee0(&av1_g_0042cdf0, 25, 32));
    av1_fn_0018d2c8(0);
    av1_fn_0018ce58(&color, &brightness, 0x80f060e0U, 0, 0.6f, 0.2f);
    av1_fn_0021f800(av1_fn_002c5ee0(&av1_g_0042cdf0, 7, 10));

    for (i = 0; i < av1_fn_002c5ee0(&av1_g_0042cdf0, 2, 3); i++) {
        av1_fn_0018ce58(&color, &brightness, 0x8070efefU, 0, 0.9f, 0.0f);
        av1_fn_0018d2c8(1);
        av1_fn_0021f800(av1_fn_002c5ee0(&av1_g_0042cdf0, 2, 6));
        av1_fn_0018d2c8(0);
        av1_fn_0018ce58(&color, &brightness, 0x80f060e0U, 0, 0.6f, 0.0f);
    }

    av1_fn_0018ce58(&color, &brightness, 0x8070efefU, 0, 0.9f, 0.0f);
    next = 0x80f060e0U;
    av1_fn_0018d2c8(1);
    av1_fn_0021f800(av1_fn_002c5ee0(&av1_g_0042cdf0, 2, 5));
    av1_fn_0018d2c8(0);
    do {
        av1_fn_0021f800(1);
        if (av1_fn_0018ce58(&color, &brightness, next, skip, 0.6f, 2.0f)) {
            next = palette.colors[av1_fn_002c5ea0(&av1_g_0042cdf0, 11)];
        }
    } while (!*skip);

    av1_fn_0018ce58(&color, &brightness, 0x80808080U, 0, 0.0f, 3.0f);
    av1_fn_00275f48(first);
    av1_fn_00275f48(second);
    av1_fn_002757c8();
    av1_fn_0021f948();
}
