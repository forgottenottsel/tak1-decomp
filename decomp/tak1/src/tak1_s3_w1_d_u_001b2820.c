#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00404328[];

struct S_1b2820 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 vt; /* u8 * */
    ps2_u128 q10;
    s32 f20;
};

struct S_1b2820 *func_001B2820(struct S_1b2820 *self) {
    ps2_u128 z;
    PS2_MMI_ZERO_NV(z);
    self->vt = PS2_ADDR(av1_g_00404328);
    self->q10 = z;
    self->f8 = 6;
    self->f0 = 0;
    self->f4 = 0;
    self->f20 = 0;
    return self;
}
