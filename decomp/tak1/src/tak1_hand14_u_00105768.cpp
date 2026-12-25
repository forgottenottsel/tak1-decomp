#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* These are inline C++ methods that retail emitted out of line, unoptimised: parameters stay in registers. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

/* A number kept in a vector register. */
struct Scalar { ps2_u128 q; };

extern "C" {
extern void av1_fn_00104e38(void *self);                  /* empty vector constructor */
extern void av1_fn_00105200(void *self, ps2_u128 value);  /* sets the vector */
}

/* Vector times a number. */
extern "C" ps2_u128 func_00105768(IN_REG const ps2_u128 *self, IN_REG Scalar by) {
    ps2_u128 scaled;
    ps2_u128 v = *self;
    Scalar factor = by;
    ps2_u128 k = factor.q;
    PS2_VU0J_VBC(mul, x, xyzw, scaled, v, k);
    ps2_u128 result;
    av1_fn_00104e38(&result);
    av1_fn_00105200(&result, scaled);
    return result;
}
