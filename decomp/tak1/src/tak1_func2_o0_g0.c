#include "ps2_vu0_mmi.h"

union Q_104df8 {
    ps2_u128 q;
    f32 f;
};

f32 func_00104DF8(register union Q_104df8 *v) {
    union Q_104df8 t;

    t.q = v->q;
    return t.f;
}
