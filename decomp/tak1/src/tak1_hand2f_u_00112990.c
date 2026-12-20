#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010ff98(s32 a0);
extern u32 av1_g_0043f9ac[];
extern u8 av1_gp_0042ca68;
extern s32 av1_gp_00421628;
extern u8 av1_g_00420e88[];
extern s32 av1_fn_00287fe0(s32 a0, s32 a1, f32 f12, f32 f13);
extern void av1_fn_003404c8(s32 a0, f32 f12, f32 f13, f32 f14, f32 f15);
extern f32 av1_gp_0042ca64;
extern s32 av1_fn_0010ffc0(s32 a0);

void func_00112990(s32 a0) {
    s32 h = av1_fn_0010ff98(a0 + 0x10);
    f32 dt = (f32)av1_g_0043f9ac[0] * 0.001f;
    if (h != 0) {
        if (av1_gp_0042ca68 == 0) av1_fn_00287fe0(PS2_ADDR(av1_g_00420e88), 0, 1.0f, 0.0f);
        if (*(s32 *)PS2_PTR(av1_gp_00421628 + 0xac) > 0)
            av1_fn_003404c8(h + 0x560, 1.0f, 1.0f, 1.0f, 0.0f);
    }
    if (av1_gp_0042ca64 > 0.0f) {
        av1_gp_0042ca68 = 1;
        av1_gp_0042ca64 = av1_gp_0042ca64 - dt;
    } else {
        s32 pmf;
        s32 self;
        av1_gp_0042ca68 = 0;
        pmf = *(s32 *)PS2_PTR(a0 + 8) + 0x150;
        self = a0 + *(s16 *)PS2_PTR(pmf);
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(pmf + 4))(self, av1_fn_0010ffc0(a0 + 0x10));
    }
}
