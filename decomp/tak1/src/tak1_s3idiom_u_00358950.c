#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_0035bc50(s32 a0, s32 a1);

ps2_bool8 func_00358950(register s32 a0, s32 a1, s32 a2) {
    s32 r;
    (void)a0;
    if (a1 == 0xffff) {
        return PS2_BOOL8_FALSE;
    }
    r = av1_fn_0035bc50(a1, a2);
    return (ps2_bool8)(r >= 0);
}
