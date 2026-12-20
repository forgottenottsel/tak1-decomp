#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022d6c0(s32 a0);

s32 av1_g50_0022db08(s32 a0) {
    if ((*(u32 *)PS2_PTR(a0) & 1) != 0) {
        return 0;
    }
    {
        s32 v = av1_fn_0022d6c0(a0);
        if (*(u8 *)PS2_PTR(a0 + 0x40) != 0) {
            *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x44)) = (s16)v;
        } else if (v < 0) {
            *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x44)) = (s16)-((-v) & 0x7fff);
        } else {
            *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x44)) = (s16)(v & 0x7fff);
        }
    }
    return 1;
}
