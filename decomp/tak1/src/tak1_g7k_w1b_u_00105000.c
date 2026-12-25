#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern ps2_u128 func_001053A8(s32 a0);
extern void func_00105428(s32 a0, ps2_u128 a1);

ps2_u128 func_00105000(register s32 a0) {
    ps2_u128 r = func_001053A8(a0);
    func_00105428(a0, __extension__ ({ register ps2_u128 _x = r; _x; }));
    return r;
}
