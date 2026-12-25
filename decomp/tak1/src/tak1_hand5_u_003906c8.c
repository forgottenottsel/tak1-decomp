#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0038b890(s32, s32);

/* Issue request 16 with `value` as its one-word parameter block. */
s32 func_003906C8(s32 value) {
    return av1_fn_0038b890(16, PS2_ADDR(&value));
}
