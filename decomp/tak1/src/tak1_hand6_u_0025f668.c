#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022b5c0(s32 ctx, s32 a1, s32 id, s32 dst, s32 a4, s32 a5, s32 a6, s32 a7, f32 scale);
extern void av1_fn_0022bbe8(s32 ctx, s32 a1, s32 id, s32 dst, s32 a4, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_0025f808(s32 a0, s32 a1, void *name, void *buf);
extern u8 av1_g_00428eb8[];
extern u8 av1_g_00428ec0[];
extern u8 av1_g_00428ec8[];
extern s32 av1_g_004283ac;

void func_0025F668(s32 a0, s32 a1, s32 a2, s32 a3) {
    u8 buf[64];
    s32 id;
    {
        s32 ctx = av1_g_004283ac;
        id = av1_fn_0025f808(a0, a2, av1_g_00428eb8, buf);
        av1_fn_0022b5c0(ctx, a1, id, a3, 0, 0, -1, 0, 1.0f);
    }
    {
        s32 ctx = av1_g_004283ac;
        id = av1_fn_0025f808(a0, a2, av1_g_00428ec0, buf);
        av1_fn_0022b5c0(ctx, a1, id, a3 + 4, 0, 0, -1, 0, 1.0f);
    }
    {
        s32 ctx = av1_g_004283ac;
        id = av1_fn_0025f808(a0, a2, av1_g_00428ec8, buf);
        av1_fn_0022bbe8(ctx, a1, id, a3 + 8, 31, 0, -1, 0);
    }
}
