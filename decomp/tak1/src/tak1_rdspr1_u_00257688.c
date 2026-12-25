#include "ps2_types.h"

extern u32 av1_fn_002126d0(f32 f12);
extern u8 av1_g_003e5700[];
extern u8 av1_g_00437170[];
extern u8 av1_gp_00428afb;
extern void av1_fn_003772d0(void *a0);

typedef struct {
    u8 pad00[0x94];
    u32 w;
    u32 h;
} ScrInfo;

typedef struct {
    f32 m[16];
} Mat4;

void func_00257688(u32 x, u32 y, u32 w, u32 h) {
    u32 halfScrW;
    u32 halfScrH;
    u32 halfW;
    u32 halfH;

    halfScrW = av1_fn_002126d0((f32)((ScrInfo *)av1_g_003e5700)->w * 0.5f);
    halfScrH = av1_fn_002126d0((f32)((ScrInfo *)av1_g_003e5700)->h * 0.5f);
    halfW = av1_fn_002126d0((f32)w * 0.5f);
    halfH = av1_fn_002126d0((f32)h * 0.5f);

    ((Mat4 *)av1_g_00437170)->m[0] = (f32)halfW;
    ((Mat4 *)av1_g_00437170)->m[5] = (f32)halfH;
    ((Mat4 *)av1_g_00437170)->m[12] = ((f32)x + 2048.0f - (f32)halfScrW) + (f32)halfW;
    ((Mat4 *)av1_g_00437170)->m[13] = ((f32)y + 2048.0f - (f32)halfScrH) + (f32)halfH;
    av1_fn_003772d0(av1_g_00437170);
    av1_gp_00428afb = 1u;
}
