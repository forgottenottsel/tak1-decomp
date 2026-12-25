#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

ps2_bool8 func_00221BB8(register u8 *a0, register u8 *a1) {
    return (ps2_bool8)(*(s32 *)(a0 + 0x14) > *(s32 *)(a1 + 0x14));
}
