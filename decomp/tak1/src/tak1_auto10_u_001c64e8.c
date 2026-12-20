#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_001515b0(void *a0, s32 a1);
extern void av1_fn_00151640(void *a0, s32 a1);

void func_001C64E8(u8 *self, u16 id)
{
    switch (id) {
    case 26:
        av1_fn_001515b0(self + 0x40, 0);
        break;
    case 8:
    case 21:
        av1_fn_001515b0(self + 0x40, 0);
        av1_fn_001515b0(self + 0x40, 2);
        av1_fn_00151640(self + 0x40, 0);
        av1_fn_00151640(self + 0x40, 2);
        break;
    case 3:
        av1_fn_001515b0(self + 0x40, 3);
        break;
    case 4:
        break;
    }
}
