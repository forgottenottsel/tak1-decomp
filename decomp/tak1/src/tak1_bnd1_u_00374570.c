#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern u32 av1_fn_00373e48(u8 *d, s32 n);
extern void av1_fn_00373d58(u8 *d, u32 cmd);

void func_00374570(u8 *d) {
    while (av1_fn_00373e48(d, 1) != 0) {
        av1_fn_00373d58(d, 8);
    }
}
