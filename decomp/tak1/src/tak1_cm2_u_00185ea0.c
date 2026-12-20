#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 *av1_gp_00421628;
extern void av1_fn_0030ed78(s32 a0);

void func_00185EA0(s32 a0) {
    s32 o = *(s32 *)(av1_gp_00421628 + 0x51dc);
    s32 f = *(s16 *)PS2_PTR(o + 0x2e);
    if ((f & 1) == 0) av1_fn_0030ed78(a0);
}
