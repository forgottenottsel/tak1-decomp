#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern u8 *av1_fn_0021d5a0(s32 a0);

typedef struct {
    u8 pad[0x1c];
    u32 bit0 : 1;
} S21ebe0;

ps2_bool8 func_0021EBE0(s32 a0) {
    S21ebe0 *p = (S21ebe0 *)av1_fn_0021d5a0(a0);
    if (p != NULL) {
        return (ps2_bool8)p->bit0;
    }
    return PS2_BOOL8_FALSE;
}
