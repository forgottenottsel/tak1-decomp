#include "ps2_types.h"

s32 av1_m2c_003302f0(f32 fparg0, f32 fparg1, f32 fparg2) {
    s32 var_v0;

    var_v0 = 0;
    if (((fparg0 <= fparg1) && (fparg2 <= fparg0)) || ((fparg1 <= fparg0) && (fparg0 <= fparg2))) {
        var_v0 = 1;
    }
    return var_v0;
}
