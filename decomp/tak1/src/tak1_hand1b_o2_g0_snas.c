#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c6828(s32, s32);
extern s32 av1_fn_00380ef8();
extern u8 av1_g_0042b070[];
extern u8 av1_g_0042b078[];

s32 func_00188F80(u8 *a0) {
    s32 found = 0;
    s32 i;
    for (i = 0; i < 6; i++) {
        if (*(a0 + i + 2059) == 0) {
            found = 1;
            break;
        }
    }
    return found ^ 1;
}
