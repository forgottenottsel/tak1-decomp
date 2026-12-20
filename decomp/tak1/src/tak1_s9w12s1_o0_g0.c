#include "ps2_types.h"

extern s32 av1_s9w12s1_fn_00221378(s32 a0, s32 a1);
extern s32 av1_s9w12s1_fn_00359e08(s32 a0, s32 a1);

s32 av1_s9w12s1_002218b0(register s32 *a0) {
    return *a0 == 0;
}
s32 av1_s9w12s1_00221988(register s32 *a0) {
    return *a0;
}
s32 av1_s9w12s1_00359738(register s32 a0, register s32 a1, register s32 a2) {
    return av1_s9w12s1_fn_00221378(av1_s9w12s1_fn_00359e08(a0, a1), a2);
}
