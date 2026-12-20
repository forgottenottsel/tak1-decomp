#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0022af58(s32, s32);
extern s32 av1_gp_004283ac;
extern s32 av1_g_004283ac[];
extern void av1_fn_0022a950(s32, s32);

void func_001C5CC0(s32 a0) {
    if (*(s32 *)PS2_PTR(a0) != 0) {
        av1_fn_0022af58(av1_gp_004283ac, *(s32 *)PS2_PTR(a0));
        av1_fn_0022a950(av1_g_004283ac[0], *(s32 *)PS2_PTR(a0));
    }
    if (*(u8 *)PS2_PTR(a0 + 4) != 0) {
        *(s32 *)PS2_PTR(a0 + 68) = a0 + 28;
    } else {
        *(s32 *)PS2_PTR(a0 + 68) = a0 + 48;
    }
    *(s32 *)PS2_PTR(a0 + 116) = a0 + 112;
}
