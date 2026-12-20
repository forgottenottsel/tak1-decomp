#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421628;
extern u8 av1_g_003f0258[];
extern u8 av1_g_00420fa8[];
extern s32 av1_gp_0042a8f8;
extern u8 av1_g_0043f9a0[];
extern void av1_fn_0021f800(s32 a0);
extern s32 av1_fn_0033c3e0(s32 a0);
extern void av1_fn_0020d418(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_00141180(s32 a0);
extern void av1_fn_0033b0f8(s32 a0, s32 a1, f32 f);
extern void av1_fn_0033bca8(s32 a0, s32 key);
extern void av1_fn_0033aaa8(s32 a0, s32 a1, f32 f);

void func_00116548(s32 a0) {
    f32 t = 0.0f;
    s32 r;
    s32 s;
    *(u8 *)PS2_PTR(av1_gp_00421628 + 0xfc) = 1;
    {
        s32 vt = *(s32 *)PS2_PTR(a0 + 0x1a0);
        PS2_CALLFN(void, (s32, const char *, s32), *(s32 *)PS2_PTR(vt + 0x394))(
            a0 + *(s16 *)PS2_PTR(vt + 0x390), (const char *)av1_g_00420fa8, PS2_ADDR(av1_g_003f0258));
    }
    {
        s32 o = av1_gp_0042a8f8;
        s32 vt = *(s32 *)PS2_PTR(o + 8);
        r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10), 0);
    }
    s = PS2_ADDR(av1_g_0043f9a0);
    while (r == 0) {
        av1_fn_0021f800(0);
        t += (f32)*(u32 *)PS2_PTR(s + 0xc) * 0.001f;
        if (t > 2.75f) break;
        {
            s32 o = av1_gp_0042a8f8;
            s32 vt = *(s32 *)PS2_PTR(o + 8);
            r = PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x44))(o + *(s16 *)PS2_PTR(vt + 0x40));
        }
    }
    s = *(s32 *)PS2_PTR(av1_gp_00421628 + 0x51e0);
    if (r == 0) {
        av1_fn_0020d418(s, av1_fn_0033c3e0(a0 + 0x23b30) - 0x210, 1);
        r = av1_fn_00141180(*(s32 *)PS2_PTR(av1_gp_00421628 + 0x51e0));
        *(u8 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421628 + 0x51e0) + 0x4c) = 0;
    }
    *(u8 *)PS2_PTR(av1_gp_00421628 + 0xfc) = 0;
    if (r != 0) {
        s32 vt = *(s32 *)PS2_PTR(a0 + 0x1a0);
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vt + 0x37c))(a0 + *(s16 *)PS2_PTR(vt + 0x378), r);
    } else {
        s32 vt;
        av1_fn_0033b0f8(a0 + 0x1b0, 0, 0.2f);
        av1_fn_0033bca8(a0 + 0x23b30, 0x213);
        vt = *(s32 *)PS2_PTR(a0 + 0x1a0);
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 0x3ac))(a0 + *(s16 *)PS2_PTR(vt + 0x3a8));
        av1_fn_0033aaa8(a0 + 0x185f0, 0, 0.75f);
    }
}
