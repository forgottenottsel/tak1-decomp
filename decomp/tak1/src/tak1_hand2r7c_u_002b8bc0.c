#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84[];

s32 func_002B8BC0(u32 a0) {
    s32 p = *(s32 *)PS2_PTR(av1_g_0042ad84[0] + 0x14);
    while (p != 0) {
        if (*(u32 *)PS2_PTR(p) == a0) {
            return 1;
        }
        if (p != 0) {
            p = *(s32 *)PS2_PTR(p + 0x14);
        } else {
            p = *(s32 *)PS2_PTR(av1_g_0042ad84[0] + 0x14);
        }
    }
    return 0;
}
