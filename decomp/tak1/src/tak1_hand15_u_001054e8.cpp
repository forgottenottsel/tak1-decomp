#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* These are inline C++ methods that retail emitted out of line, unoptimised: parameters stay in registers. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

/* Sets a number kept in a vector register from an f32. */
extern "C" ps2_u128 *func_001054E8(IN_REG ps2_u128 *self, IN_REG f32 value) {
    ps2_u128 bits;
    PS2_FPU_MFC1_Q(bits, value);
    *self = bits;
    return self;
}
