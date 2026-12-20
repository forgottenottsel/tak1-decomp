#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042b988;
extern void av1_fn_003492e8(s32, s32);
extern s32 av1_fn_00349910(s32, f32);
extern void av1_fn_00349968(s32, f32);
extern f32 av1_fn_00349948(s32);
extern void av1_fn_003499a8(s32, f32);
extern s32 av1_fn_00349a88(s32, s32);
extern s32 av1_gp_00421628;
extern s32 av1_gp_0042a8fc;
extern s32 av1_gp_00421f38;
extern void av1_fn_003493a0(s32, s32);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

void func_0011C268(s32 a0) {
    s32 m;
    s32 x;
    av1_fn_003492e8(av1_gp_0042b988, 1);
    {
        s32 vt = W(a0, 0x1a0);
        PS2_CALLFN(void, (s32, s32, f32), W(vt, 0x334))(a0 + *(s16 *)PS2_PTR(vt + 0x330), 0, 0.2f);
    }
    a0 += 0x18000;
    av1_fn_00349910(av1_gp_0042b988, *(f32 *)PS2_PTR(a0 + 0x3274));
    av1_fn_00349968(av1_gp_0042b988, *(f32 *)PS2_PTR(a0 + 0x3278));
    m = av1_gp_0042b988;
    av1_fn_003499a8(m, av1_fn_00349948(m) * 0.75f);
    av1_fn_00349a88(av1_gp_0042b988, W(a0, 0x3284));
    *(u8 *)PS2_PTR(av1_gp_00421628 + 0xf9) = *(u8 *)PS2_PTR(a0 + 0x3272);
    {
        s32 o = av1_gp_0042a8fc;
        s32 vt = W(o, 0);
        x = PS2_CALLFN(s32, (s32, s32), W(vt, 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28), 0);
    }
    *(u8 *)PS2_PTR(x + 0x6e) = *(u8 *)PS2_PTR(a0 + 0x3272);
    if (*(u8 *)PS2_PTR(av1_gp_00421628 + 0xb9)) {
        av1_fn_003493a0(av1_gp_0042b988, 1);
        {
            s32 g = av1_gp_00421628;
            s32 h = av1_gp_00421f38;
            s32 o;
            s32 vt;
            W(g, 0xac) = 0;
            o = W(h, 0x38c8);
            vt = W(o, 8);
            PS2_CALLFN(void, (s32), W(vt, 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10));
        }
    } else {
        s32 o = W(av1_gp_00421f38, 0x38d8);
        s32 vt = W(o, 0x1a0);
        PS2_CALLFN(void, (s32), W(vt, 0x3a4))(o + *(s16 *)PS2_PTR(vt + 0x3a0));
    }
}
