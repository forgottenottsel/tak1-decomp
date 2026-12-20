#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_gp_0042c2c4;

s32 func_00377948(s32 key) {
    s32 n;

    for (n = av1_gp_0042c2c4; n != 0; n = *(s32 *)PS2_PTR(n)) {
        if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(n + 4)) == key) {
            break;
        }
    }
    return n;
}
