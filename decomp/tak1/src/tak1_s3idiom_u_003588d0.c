#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_0035d9e8(s32 a0);

ps2_bool8 func_003588D0(register s32 a0, s32 a1) {
    s32 r;
    (void)a0;
    if (a1 == 0xffff) {
        return PS2_BOOL8_FALSE;
    }
    r = av1_fn_0035d9e8(a1);
    return (ps2_bool8)(r != 0);
}
