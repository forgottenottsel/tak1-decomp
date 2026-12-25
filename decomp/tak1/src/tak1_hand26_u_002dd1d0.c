#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern ps2_u128 av1_fn_002dce70(void *self, u8 which);        /* the place of a part */
extern ps2_u128 av1_fn_002dcea8(void *self, ps2_u128 position); /* turns a place on the object into one in the world */

static __inline__ ps2_u128 plus(ps2_u128 a, ps2_u128 b) {
    ps2_u128 sum;
    PS2_VU0J_V3(add, xyzw, sum, a, b);
    return sum;
}

/* Gives where in the world a point at an offset from one of the object's parts is. */
ps2_u128 func_002DD1D0(void *self, u8 which, ps2_u128 offset) {
    return av1_fn_002dcea8(self, plus(av1_fn_002dce70(self, which), offset));
}
