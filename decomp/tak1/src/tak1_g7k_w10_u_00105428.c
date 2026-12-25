#include "ps2_types.h"

#include "ps2_vu0_mmi.h"
extern ps2_u128 func_00105600(ps2_u128 *a0, ps2_u128 a1);
ps2_u128 func_00105428(register ps2_u128 *a0, ps2_u128 a1) {
    ps2_u128 r;
    (void)(*(volatile ps2_u128 *)&a1);
    r = func_00105600(a0, __extension__ ({ register ps2_u128 _x = a1; _x; }));
    *a0 = r;
    return *a0;
}
