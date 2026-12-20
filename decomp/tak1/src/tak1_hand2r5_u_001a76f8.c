#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_001A76F8(s32 a0) {
    f32 y;
    *(u8 *)PS2_PTR(a0 + 0x75) = 1;
    PS2_MMI_PROT3W_W1_NV(y, PS2_LQ(PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x10) + 0x80)));
    *(s32 *)PS2_PTR(a0 + 0x78) = 0;
    *(f32 *)PS2_PTR(a0 + 0x7c) = y;
}
