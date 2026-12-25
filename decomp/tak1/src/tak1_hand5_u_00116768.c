#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003f0308[];
extern u8 av1_g_00420fb8[];
extern s32 av1_g_00421628;
extern s32 av1_g_0042a8f8;
extern void av1_fn_0021f800(s32 a0);
extern u32 av1_g_0043f9ac;
extern void av1_fn_0020d410(s32 p, s32 v);
extern s32 av1_fn_0020d3f0(s32 a0, s32 a1);
extern void av1_fn_0033b0f8(s32 arg0, s32 arg1, f32 fparg0);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define B(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define OVT(o, s) W(W(o, 0x1a0), (s) + 4)
#define OAD(o, s) ((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (s)))
#define MVT(m, s) W(W(m, 8), (s) + 4)
#define MAD(m, s) ((m) + *(s16 *)PS2_PTR(W(m, 8) + (s)))

void func_00116768(s32 o) {
    s32 r;
    s32 i;
    f32 t;
    PS2_CALLFN(void, (s32, u8 *, u8 *), OVT(o, 0x390))(OAD(o, 0x390), av1_g_00420fb8, av1_g_003f0308);
    B(av1_g_00421628, 0xfc) = 1;
    {
        s32 m = av1_g_0042a8f8;
        r = PS2_CALLFN(s32, (s32, s32), MVT(m, 0x10))(MAD(m, 0x10), 0);
    }
    if (r != 0) {
        PS2_CALLFN(void, (s32, s32), OVT(o, 0x368))(OAD(o, 0x368), r);
        return;
    }
    t = 0.0f;
    while (r == 0) {
        av1_fn_0021f800(0);
        t += (f32)av1_g_0043f9ac * 0.001f;
        if (t > 4.0f) break;
        {
            s32 m = av1_g_0042a8f8;
            r = PS2_CALLFN(s32, (s32, s32), MVT(m, 0x38))(MAD(m, 0x38), 0);
        }
    }
    {
        s32 s = W(av1_g_00421628, 0x51e0);
        av1_fn_0020d410(s, 0);
        for (i = 0; i < 3; i++) av1_fn_0020d3f0(s, i);
    }
    if (r == 0) {
        s32 s = W(av1_g_00421628, 0x51e0);
        av1_fn_0020d410(s, 0);
        for (i = 0; i < 3; i++) av1_fn_0020d3f0(s, i);
        B(s, 0x4c) = 0;
        {
            s32 m = av1_g_0042a8f8;
            r = PS2_CALLFN(s32, (s32), MVT(m, 0x80))(MAD(m, 0x80));
        }
    }
    B(av1_g_00421628, 0xfc) = 0;
    av1_fn_0033b0f8(o + 0x1b0, 0, 0.2f);
    av1_fn_0033b0f8(o + 0x6a30, 0, 0.2f);
    if (r != 0) PS2_CALLFN(void, (s32, s32), OVT(o, 0x378))(OAD(o, 0x378), r);
    else PS2_CALLFN(void, (s32), OVT(o, 0x328))(OAD(o, 0x328));
}
