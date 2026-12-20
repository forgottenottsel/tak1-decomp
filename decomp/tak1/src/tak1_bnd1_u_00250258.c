#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_003e57a8[];
extern void av1_fn_00220010(void);

void func_00250258(void) {
    s32 fn;
    av1_fn_00220010();
    fn = av1_g_003e57a8[0];
    if (fn != 0) {
        PS2_CALLFN(void, (void), fn)();
    }
}
