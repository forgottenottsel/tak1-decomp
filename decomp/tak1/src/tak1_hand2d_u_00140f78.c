#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00140518(s32 a0);
extern s32 av1_g_00434930[];
extern s32 av1_fn_00140670(s32 a0, s32 a1);
extern void av1_fn_001406e8(s32 a0, s32 val);
extern s32 av1_gp_00421f38;
extern void av1_fn_00140720(s32 a0, f32 val);
extern s32 av1_fn_00140578(s32 a0);
extern void av1_fn_00140840(s32 a0, s32 a1);
extern void av1_fn_00140a80(s32 a0);

void func_00140F78(s32 a0) {
    s32 idx;
    av1_fn_00140518(a0);
    idx = av1_fn_00140670(a0, av1_g_00434930[1]);
    if (idx != -1) {
        s32 g;
        s32 p;
        *(s32 *)PS2_PTR(a0 + 0x20) = *(s32 *)PS2_PTR(a0 + 0x2c) + idx * 0xb0;
        av1_fn_001406e8(a0, av1_g_00434930[1]);
        g = av1_gp_00421f38;
        p = *(s32 *)PS2_PTR(g + 0x254) != 0 ? *(s32 *)PS2_PTR(g + 0x24c) : 0;
        av1_fn_00140720(a0, *(f32 *)PS2_PTR(p + 0x298) / *(f32 *)PS2_PTR(p + 0x29c));
        *(u8 *)PS2_PTR(a0 + 0x48) = 1;
        av1_fn_00140840(a0, av1_fn_00140578(a0));
        av1_fn_00140a80(a0);
    }
    av1_fn_00140518(a0);
}
