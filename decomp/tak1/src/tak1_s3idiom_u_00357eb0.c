#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_0035ef20(u32 a0, u8 *a1);
extern u8 av1_fn_00357d80(s32 a0);

ps2_bool8 func_00357EB0(s32 a0) {
    u8 buf[0x50];
    s32 r;
    u8 ok;
    (void)a0;
    r = av1_fn_0035ef20(0, buf);
    (void)r;
    ok = av1_fn_00357d80(1);
    if (!ok) {
        return PS2_BOOL8_TRUE;
    }
    return (ps2_bool8)(buf[8] == 1);
}
