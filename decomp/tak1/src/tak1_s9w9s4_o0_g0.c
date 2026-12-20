#include "ps2_types.h"

extern void av1_s9w9s4_fn_0035df18(s32 a0);
extern void av1_s9w9s4_fn_0035df78(s32 a0);
extern void av1_s9w9s4_fn_003609a0(s32 a0);
extern void av1_s9w9s4_fn_00360a00(s32 a0);

s32 av1_s9w9s4_00358aa8(register s32 arg0, s32 arg1, u8 arg2, u8 arg3) {
    (void)arg0;
    if (arg1 == 0xFFFF) {
        return 0;
    }
    if (arg2 != 0) {
        av1_s9w9s4_fn_0035df18(arg1);
    } else {
        av1_s9w9s4_fn_0035df78(arg1);
    }
    if (arg3 != 0) {
        av1_s9w9s4_fn_00360a00(arg1);
    } else {
        av1_s9w9s4_fn_003609a0(arg1);
    }
    return 1;
}
