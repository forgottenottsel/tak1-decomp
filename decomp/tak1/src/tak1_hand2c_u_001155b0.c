#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421f38[];
extern s32 av1_gp_00421628;
extern void av1_fn_00138808(s32 a0, s32 a1, s32 a2);
extern void av1_fn_001401e0(s32 a0, s32 a1);

void func_001155B0(void) {
    s32 g = av1_g_00421f38[0];
    switch (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38[0] + 0x21c) + 0x20)) {
    case 5: {
        s32 o = *(s32 *)PS2_PTR(g + 0x38d8);
        s32 vt = *(s32 *)PS2_PTR(o + 0x1a0);
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 0x3a4))(o + *(s16 *)PS2_PTR(vt + 0x3a0));
        break;
    }
    case 1:
    case 3:
        if (*(u8 *)PS2_PTR(g + 0x38d5) != 0) {
            *(s32 *)PS2_PTR(av1_gp_00421628 + 0xec) = 2;
            av1_fn_00138808(g, -1, 0);
        } else {
            av1_fn_001401e0(g, 1);
        }
        break;
    }
}
