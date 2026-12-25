#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern ps2_u128 func_00105590(ps2_u128 *a0);
extern f32 func_00104DF8(void *a0);
extern f32 func_00105498(f32 f12);
extern void func_001054E8(void *a0, f32 f12);

ps2_u128 func_001053A8(register ps2_u128 *a0) {
    ps2_u128 res;
    ps2_u128 tmp;
    tmp = func_00105590(a0);
    func_001054E8(&res, func_00105498(func_00104DF8(&tmp)));
    return res;
}
