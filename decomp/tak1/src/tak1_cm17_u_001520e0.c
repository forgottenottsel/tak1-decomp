#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_g_0042c6a8;
extern u32 av1_g_0042c6f0;
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
extern u8 av1_g_00421c18[];
extern u8 av1_g_00423018[];
extern s32 av1_fn_001237a0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_fn_00123970(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_002be530(s32 a0, s32 a1, u8 *a2);

typedef union { u32 v; ps2_u128 q; } F2;



void func_001520E0(s32 o) {
    switch (*(s32 *)PS2_PTR(o + 0x560)) {
    case 4:
        if (av1_fn_002be530(*(s32 *)PS2_PTR(o + 0xa4), 3, av1_g_00423018)) return;
        {
            s32 str = PS2_ADDR(av1_g_00421c18);
            s32 b;
            if (av1_fn_00123970(av1_gp_00421628 + 0x104, str,
                                *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(o + 0xa4) + 0x94) + 0x20,
                                *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421f38 + 0x21c) + 4), 0, 7))
                return;
            b = *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421f38 + 0x21c) + 4);
            av1_fn_001237a0(av1_gp_00421628 + 0x104, str,
                            *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(o + 0xa4) + 0x94) + 0x20, b, b ? 0 : 2);
        }
        break;
    case 2: {
        F2 c, r;
        u32 x = *(u32 *)PS2_PTR(o + 0x10);
        u32 m = av1_g_0042c6f0 | av1_g_0042c6a8;
        r.v = m;
        *(u32 *)PS2_PTR(o + 0x10) = x | m;
        c.v = m;
        (void)c;
        (void)r;
        break;
    }
    }
}
