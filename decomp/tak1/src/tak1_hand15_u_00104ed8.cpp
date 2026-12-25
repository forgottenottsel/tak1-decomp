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
}

/* Cross product. */
extern "C" ps2_u128 func_00104ED8(IN_REG const ps2_u128 *self, IN_REG ps2_u128 other) {
    ps2_u128 cross;
    ps2_u128 a = *self;
    ps2_u128 b = other;
    PS2_VU0J_OPMULA_S(cross, a, b);
    PS2_VU0J_OPMSUB_S(cross, b, a, cross);
    ps2_u128 result;
    av1_fn_00104e38(&result);
    av1_fn_00105200(&result, cross);
    return result;
}
