#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421f38;
extern s32 av1_g_0042a8fc;
extern u8 av1_g_0043f9a0[];
extern void av1_fn_001b93c0(s32 a0, s32 a1);
extern void av1_fn_0021d098(s32 a0);
extern void av1_fn_002d6900(s32 a0);
extern void av1_fn_0033b0f8(s32 a0, s32 a1, f32 f12);

void func_0012D270(s32 o) {
    s32 i;
    s32 p;
    s32 t;
    av1_fn_0033b0f8(o + 0x780e0, 0, 0.2f);
    *(u8 *)PS2_PTR(o + 0x77add) = 0;
    i = 0;
    if (i < *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x21c) + 0x10)) do {
        s32 g = av1_g_00421f38;
        s32 e;
        s32 m;
        if ((u32)i < *(u32 *)PS2_PTR(g + 0x254)) e = *(s32 *)PS2_PTR(g + (i << 2) + 0x24c);
        else e = 0;
        av1_fn_001b93c0(e, 1);
        m = av1_g_0042a8fc;
        {
            s32 vt = *(s32 *)PS2_PTR(m);
            s32 r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x2c))(m + *(s16 *)PS2_PTR(vt + 0x28), i++);
            av1_fn_002d6900(r);
        }
    } while (i < *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x21c) + 0x10));
    p = o + 0x80000;
    if (*(s32 *)PS2_PTR(p + 0x7e0)) {
        av1_fn_0021d098(*(s32 *)PS2_PTR(p + 0x7e0));
        *(s32 *)PS2_PTR(p + 0x7e0) = 0;
    }
    t = PS2_ADDR(av1_g_0043f9a0);
    switch (*(s32 *)PS2_PTR(t + 0x3c)) {
    case 0:
        *(f32 *)PS2_PTR(t + 0x28) = 0.017f;
        goto set3;
    case 1: {
        s32 n = *(s32 *)PS2_PTR(t + 0x40);
        if (n > 0) {
            do { f32 v = *(volatile f32 *)PS2_PTR(t + 0x28); *(f32 *)PS2_PTR(t + 0x28) = v + v; } while (--n);
        }
        *(s32 *)PS2_PTR(t + 0x3c) = 3;
        break;
    }
    case 2: {
        s32 n = *(s32 *)PS2_PTR(t + 0x40);
        if (n > 0) {
            f32 h = 0.5f;
            f32 f = *(f32 *)PS2_PTR(t + 0x28);
            do { f = f * h; } while (--n);
            *(f32 *)PS2_PTR(t + 0x28) = f;
        }
    set3:
        *(s32 *)PS2_PTR(t + 0x3c) = 3;
        break;
    }
    default:
        *(s32 *)PS2_PTR(t + 0x3c) = 3;
        break;
    }
    {
        s32 g = av1_g_00421f38;
        *(f32 *)PS2_PTR(g + 0x274) = 1.0f;
        *(f32 *)PS2_PTR(g + 0x26c) = 1.0f;
    }
}
