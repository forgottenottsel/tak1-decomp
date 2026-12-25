#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* These are inline C++ methods that retail emitted out of line, unoptimised: parameters stay in registers. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

extern "C" {
extern void av1_fn_00104e38(void *self);                  /* empty vector constructor */
extern void av1_fn_00105200(void *self, ps2_u128 value);  /* sets the vector */
extern ps2_u128 av1_fn_00105538(const void *self);        /* copy of the vector */
}

/* x + y + z of a vector, in lane x. */
extern "C" ps2_u128 func_00105230(IN_REG const ps2_u128 *self) {
    ps2_u128 one;
    ps2_u128 sum;
    ps2_u128 v = *self;
    PS2_VU0J_ADDAY_S(sum, v);
    PS2_VU0J_ONE(one);
    PS2_VU0J_MADDZ_S(sum, one, sum, v);
    ps2_u128 total;
    av1_fn_00104e38(&total);
    av1_fn_00105200(&total, sum);
    ps2_u128 result = av1_fn_00105538(&total);
    return result;
}
