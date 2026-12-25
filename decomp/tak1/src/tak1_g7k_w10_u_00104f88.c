#include "ps2_types.h"

#include "ps2_vu0_mmi.h"
extern ps2_u128 func_00105300(ps2_u128 *a0, ps2_u128 a1);
extern ps2_u128 func_00105230(ps2_u128 *a0);
ps2_u128 func_00104F88(register ps2_u128 *a0, ps2_u128 a1) {
    ps2_u128 res;
    ps2_u128 tmp;
    (void)(*(volatile ps2_u128 *)&a1);
    tmp = func_00105300(a0, __extension__ ({ register ps2_u128 _x = a1; _x; }));
    res = func_00105230(&tmp);
    return res;
}
