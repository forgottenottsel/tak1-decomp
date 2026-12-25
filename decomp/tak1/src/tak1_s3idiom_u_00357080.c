#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern void av1_fn_00358d70(u8 *a0, s32 a1, u8 *a2);
extern s32 av1_fn_0034f470(u8 *a0, u8 *a1);

ps2_bool8 func_00357080(register u8 *a0, s32 a1) {
    u8 buf[0x20];
    s32 r;
    av1_fn_00358d70(a0, a1, buf);
    r = av1_fn_0034f470(a0 + 0xca4, buf);
    return (ps2_bool8)(r != 0);
}
