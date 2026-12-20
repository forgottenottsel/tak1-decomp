#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct S_272c58 {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    ps2_u128 q10;
    u8 pad20[0x10];
    s32 f30;
    f32 f34;
};

struct S_272c58 *func_00272C58(struct S_272c58 *self, s32 a1) {
    f32 k;

    self->q10 = PS2_U128_ZERO;
    k = 0.125f;
    self->f0 = a1;
    self->f34 = k;
    self++;
    self--;
    self->f4 = 0;
    self->f30 = 0;
    return self;
}
