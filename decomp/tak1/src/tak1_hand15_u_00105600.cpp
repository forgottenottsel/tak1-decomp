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
typedef ps2_u128 (*ScaleFn)(const void *vector, Scalar by);

extern "C" {
extern f32 av1_fn_00104df8(const void *self);                          /* the number as f32 */
extern ps2_u128 av1_fn_00105690(void *self, f32 value);                /* sets the number */
extern void av1_fn_00105768(void);                                 /* ScaleFn: vector times number */
}

/* Vector divided by a number. */
extern "C" ps2_u128 func_00105600(IN_REG const ps2_u128 *self, IN_REG Scalar by) {
    av1_fn_00105690(&by, 1.0f / av1_fn_00104df8(&by));
    ps2_u128 result = ((ScaleFn)av1_fn_00105768)(self, by);
    return result;
}
