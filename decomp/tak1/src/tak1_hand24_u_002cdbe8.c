#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size);

/* Allocates an array and fills it with zeros. */
s32 func_002CDBE8(void *user, s32 count, s32 item_size) {
    s32 size = count * item_size;
    s32 block;

    (void)user;
    block = av1_fn_0021ca78(size, 16, 0);
    av1_fn_00380e38(PS2_PTR(block), 0, (u32)size);
    return block;
}
